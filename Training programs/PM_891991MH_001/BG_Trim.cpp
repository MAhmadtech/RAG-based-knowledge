#include	"includes.h"

// Test Function: bg_Trim
ETS_PRGFLOW_FUNC bg_Trim( int DSIndex, LPCTSTR TestLabel )
{
	int _DSIndex = DSIndex;
	char* testName = ConvertTestLabeltoChar(TestLabel);

	CPP_TT_LOGGING_v2(1, 1, _DSIndex,testName); //start TestTime Logging
    //////////////////////////////////////
    // Update test numbering information
    SetTestNumber( TestNmbr[DSIndex] );
    SetSubTestNumber( SubTestNmbr[DSIndex] );

	if( stop_on_break )
		lwait(1 );

	double		pre_trim_bg [ NUM_SITES ],			// holds pre-trim band gap voltage from testmode
				post_trim_bg [ NUM_SITES ],			// holds prost-trim band gap voltage from testmode
				//sim_bg_delta [ 3 ][ NUM_SITES ],	// holds the change resulting from each of 3 trim bits
				sim_bg[ NUM_SITES ],								// holds simulated BG for calc in for_each_site loop
				trim_bg_sim [ NUM_SITES ],			// selected simulated BG 
				//calc_del [ NUM_SITES ],				// holds dela each of 16 calculated trim states
				bg_target = 1.20,
				trim_error[ NUM_SITES ],
				vbb,
				vreg = 9.0;


	int			site,
				tst_cnt,
				trim_code[ NUM_SITES] ,
				n, o, p,q,
				MinSite_BG,
				MaxSite_BG;

				

	RESULTS_STR results[NUM_SITES], results2[NUM_SITES],BG_PRE[NUM_SITES] ;
	Min_Site_BG = 999 ,
	Max_Site_BG = 0;
	/******************** Power Up and Measure Pre-Trim Band Gap **********************/
	vbb =	VBB_HI;		//set to a level where Vreg is in Buck mode and CP is off
	//vbb = VBB_MAX;
	cbitclose(	C51_QMS_MUX	);			
	cbitclose(	C7_2p2UF_to_BLEEDER_or_VBB,
				C11_2p2UF_to_BLEEDER_or_VREG);

	gprclosek(	GPK19_APU44_FLT_APU32 ); //disconnect DPU from SAL to avoid loading

	lwait(3 MS);	// Let things settle, was 1


	sp100setcapload( SPU3_UP4_VBB_S1_GP, SP_FV, vbb, SP_100V, SP_500MA, 2 );
	//sp100setcapload( SPU3_UP4_VBB_S1_GP, SP_FV, vbb, SP_100V, SP_100MA, 2 );

	///////////////////////////////////////////
	//	                         H H H
	//	                         A B C  R
	//	                       E |L|L|L S
	//                         N |A|B|C T
	dpinforce("ParallelPins", "- ------ 1", 5.0, DIG_LO, MS_ALL );	
	lwait(2 MS );

	FOR_EACH_SITE( site )
	{
		payload[site] = VRG_8V | VPT_PHASE_DEFAULT /*| VIO_setting*/;	//set VIO to CAS level
	}
	serial_write( CONFIG_6, payload, CUSTOMER_WRITE, MCU_NOANALOG );
	
	qmsset		( QMS0_GP, QMS_2V, QMS_100KHZ );
	qmsadcmode(QMS0_GP, QMS_ADC_OFF );
	lwait(1 MS); 

	apu12set(APU15_VREG_CP1_GP,  APU12_FV, vreg, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );

	apu12set( APU16_SAL_CS2P_GP , APU12_FI, 0, APU12_3p6V, APU12_1MA, PIN_TO_VI );
	lwait(2 MS); 
	apu12set( APU16_SAL_CS2P_GP , APU12_OFF, 0, APU_10V, APU_10MA, PIN_TO_VI );

	/*********************** Use testmode to measure BandGap on SAL  *********************/

	cbitopen( C1_APU_to_STR_SDI_SCK_or_CS1M_CS2M_CP2 );
	lwait(3 MS);

	apu12set( APU20_SDI_CS2M_GP , APU12_FV, V_TM, APU_10V, APU12_100MA, PIN_TO_VI );
	lwait(2 MS);

	apu12set( APU20_SDI_CS2M_GP , APU12_FV, 0, APU_10V, APU_10MA, PIN_TO_VI );
	lwait(2 MS); 

	apu12set( APU20_SDI_CS2M_GP , APU12_OFF, 0, APU_10V, APU_10MA, PIN_TO_VI );
	lwait(2 MS); 


	cbitclose( C1_APU_to_STR_SDI_SCK_or_CS1M_CS2M_CP2 );
	lwait(3 MS);

	Test_Mode_Key();	// unlock the test mode registers
	lwait(2 MS);
	//FOR_EACH_SITE( site )
	//{
	//	payload[site] = tm_tocp_disable;	//turn the CP off			
	//}
	//serial_write( TM_R1, payload, TEST_WRITE );

	FOR_EACH_SITE( site )
	{
		payload[site] = en_ATB;	//ATB Enable		
	}
	serial_write( TM_R27, payload, TEST_WRITE );

	FOR_EACH_SITE( site )
	{
		payload[site] = tm_bandgap;	//mux out the BG on SAL
	}
	serial_write( TM_R28, payload, TEST_WRITE );

	lwait(20 MS);

//	qmsmv( QMS0_GP, QMS_HIPREC, 1000, 5.0 );		 //measure the pre trim bandgap
//	groupgetresults ( results, NUM_SITES );

	qmsmv( QMS0_GP, QMS_HIPREC, 200, 5.0 );		 //measure the pre trim bandgap
	groupgetresults ( results, NUM_SITES );
	groupgetresults ( BG_PRE, NUM_SITES );

	msLogResultAll (DSIndex++, results );
	if(fastBin()) return( msSiteStat( MS_ALL ) );
	
	FOR_EACH_SITE(site)
	{
		final_bandgap[site] = results[site].value; //fill the final bandgap voltage here too because in some flows this is the final reading.
		pre_trim_bg[site] = results[site].value;
		if(results[site].value > 1.3||results[site].value < 1.1)
		{
			pre_trim_bg[site] = 0.0;	// too far off to try
		}
	}


	////////////////////////////////////////////////////////////////////////////////////////////
	///////////////////     Lessons Learned: Site RTM - Site Shift Alarm     ///////////////////
	////////////////////////////////////////////////////////////////////////////////////////////

	if( (location==PACKAGETEST && temperature==HOT && limits==FT_LIMITS) ||
		force_trim_pass )
	{
		FOR_EACH_SITE(site)
			{
				if ( BG_PRE[site].value < 1.26 && BG_PRE[site].value > 1.152 )
				{
				
						if(site == 0) arr_BG [0][q1] = BG_PRE[0].value;
						if(site == 1) arr_BG [1][q2] = BG_PRE[1].value; 
						if(site == 2) arr_BG [2][q3] = BG_PRE[2].value; 
						if(site == 3) arr_BG [3][q4] = BG_PRE[3].value; 

						iteration_BG[site]++;
						
							if(site == 0) q1++;
							if(site == 1) q2++;
							if(site == 2) q3++;
							if(site == 3) q4++;
							
						if (iteration_BG[site] > loopSiteRTM)
							{
									if(site == 0)
									{for (n= 0; n<loopSiteRTM; n++)
									{
 									step_val_BG[0].value += arr_BG[0][n]; //init BG_PRE Room, for math of shift site, retest every 200
									ave_step_BG[0].value = step_val_BG[0].value/loopSiteRTM; //average BG_PRE Room, for math of shift site, retest every 200
									}}
					
									if(site == 1)
									{for (o= 0; o<loopSiteRTM; o++)
									{
									step_val_BG[1].value += arr_BG[1][o]; //init BG_PRE Room, for math of shift site, retest every 200
									ave_step_BG[1].value = step_val_BG[1].value/loopSiteRTM; //average BG_PRE Room, for math of shift site, retest every 200
									}}
			
									if(site == 2)
									{for (p= 0; p<loopSiteRTM; p++)
									{
									step_val_BG[2].value += arr_BG[2][p]; //init BG_PRE Room, for math of shift site, retest every 200
									ave_step_BG[2].value = step_val_BG[2].value/loopSiteRTM; //average BG_PRE Room, for math of shift site, retest every 200
									}}

									if(site == 3)
									{for (q= 0; q<loopSiteRTM; q++)
									{
									step_val_BG[3].value += arr_BG[3][q]; //init BG_PRE Room, for math of shift site, retest every 200
									ave_step_BG[3].value = step_val_BG[3].value/loopSiteRTM; //average BG_PRE Room, for math of shift site, retest every 200
									}}
				
									if (q1 == loopSiteRTM) q1 = 0;
									if (q2 == loopSiteRTM) q2 = 0;
									if (q3 == loopSiteRTM) q3 = 0;
									if (q4 == loopSiteRTM) q4 = 0;


									if(ave_step_BG[site].value < Min_Site_BG)
										{
										Min_Site_BG = ave_step_BG[site].value;
										if (site == 0) MinSite_BG = 1;
										if (site == 1) MinSite_BG = 2;
										if (site == 2) MinSite_BG = 3;
										if (site == 3) MinSite_BG = 4;
						
										}
									if(ave_step_BG[site].value > Max_Site_BG)
										{
										Max_Site_BG = ave_step_BG[site].value;
										if (site == 0) MaxSite_BG = 1;
										if (site == 1) MaxSite_BG = 2;
										if (site == 2) MaxSite_BG = 3;
										if (site == 3) MaxSite_BG = 4;
					
								}
		
							Shift_Site_BG = (Max_Site_BG - Min_Site_BG);

							if(site ==0)	step_val_BG[0].value = 0;
							if(site ==1)	step_val_BG[1].value = 0;
							if(site ==2)	step_val_BG[2].value = 0;
							if(site ==3)	step_val_BG[3].value = 0;
						}
					}

					if (Shift_Site_BG > 0.0174 ) 
					{
						etsMessageBox("CALL THE ATTENTION OF TPE/MPE!!! SITE TO SITE SHIFT HAS BEEN DETECTED [BG_PRE], Please perform setup validation [e.g Contact/Tester Resource Diag/Cal]. Thank you!",MB_OK);
					}
		}
	}
	
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

	if( (location==PACKAGETEST	// Trim at Package test,
	&& temperature==HOT 		// trim at hot temp,
	&& limits==FT_LIMITS) ||	// trim only in package test.
	( location == PROBETEST )  ||	
	( force_trim_pass) ) 	
	{
		
		/***************** measure 3 simulated trim states.  Use test mode for trim **************/
		/***************** mux out Band Gap to SAL for all measurements **************/
		bg_target=1.206;
		
		FOR_EACH_SITE( site )
		{
			if( part_data[site].CAS_num == 20222 || part_data[site].CAS_num == 20226 )
				payload[site] = 0x002;	//data to program	//5.0V IO
			else
				payload[site] = 0x000;	//data to program	//3.3V IO
		}
		serial_write( TM_R6, payload, TEST_WRITE );

		///******************** Trim Simulation Result and Delta for each Bit **********************/
	
		//for( tst_cnt = 0; tst_cnt < 3; tst_cnt++)
		//{

		//	switch(tst_cnt)
		//	{
		//	case 0:
		//		FOR_EACH_SITE( site )
		//		{
		//			payload[site] = BG_LSB;		//LSB	
		//		}
		//		serial_write( TM_R4, payload, TEST_WRITE );
		//	break;

		//	case 1:
		//		FOR_EACH_SITE( site )
		//		{
		//			payload[site] = BG_2SB;		//2SB	
		//		}
		//		serial_write( TM_R4, payload, TEST_WRITE );
		//	break;

		//	case 2:
		//		FOR_EACH_SITE( site )
		//		{
		//			payload[site] = BG_MSB;		//MSB	
		//		}
		//		serial_write( TM_R4, payload, TEST_WRITE );
		//	break;

		//	}

		//	lwait(2 MS);
		//	qmsmv( QMS0_GP, QMS_HIPREC, 210, 6.0 );
		//	groupgetresults ( results, NUM_SITES );

		//	FOR_EACH_SITE(site)			
		//	{
		//		if(results[site].value > 2||results[site].value < 0)
		//			results[site].value = 0;

		//		sim_bg = results[site].value;
		//		sim_bg_delta[tst_cnt][ site ] = sim_bg - pre_trim_bg[site];
		//		msLogResult(site, DSIndex, 1000*(sim_bg - pre_trim_bg[site]));
		//		msLogResult(site, DSIndex+1, sim_bg);
		//	}
		//	DSIndex+=2;
		//	SetSubTestNumber( SubTestNmbr[DSIndex] );
		//} // end for tst_cnt 3 bits
		//if(fastBin()) return( msSiteStat( MS_ALL ) );
		
		DSIndex+= 6;
		SetSubTestNumber(SubTestNmbr[DSIndex]);

		//FOR_EACH_SITE( site )
		//{
		//	if( location == PROBETEST )
		//	{							//	pretrim				Percentage Weight
		//		sim_bg_delta[0][site]	=	pre_trim_bg[site] * -0.00456;	
		//		sim_bg_delta[1][site]	=	pre_trim_bg[site] * -0.00891;
		//		sim_bg_delta[2][site]	=	pre_trim_bg[site] * -0.01780;

		//	}
		//	else
		//	{
		//								//	pretrim				Percentage Weight
		//		sim_bg_delta[0][site]	=	pre_trim_bg[site] * -0.00656;	
		//		sim_bg_delta[1][site]	=	pre_trim_bg[site] * -0.01283;
		//		sim_bg_delta[2][site]	=	pre_trim_bg[site] * -0.02576;
		//	}
		//}


		/******************** Trim Calculation for each state and pick best trim code **********************/
		FOR_EACH_SITE(site)
			trim_error[site] = 99;

		FOR_EACH_SITE( site )
		{
			payload[site] = trim_bypass0;	//Enable trim simulations		
		}
		serial_write( TM_R10, payload, TEST_WRITE );
	
		for(tst_cnt = 0; tst_cnt < 8; tst_cnt++)
		{

			FOR_EACH_SITE(site)
			{
				payload[site] = (tst_cnt & 0x0001)<<8;
			}
			serial_write( TM_R4, payload, TEST_WRITE );

			FOR_EACH_SITE(site)
			{
				payload[site] = (tst_cnt & 0x0006);
			}
			serial_write( TM_R5, payload, TEST_WRITE );

			lwait(2 MS );
			qmsmv( QMS0_GP, QMS_HIPREC, 105, 5.0 );		 //measure the pre trim bandgap
			groupgetresults ( results, NUM_SITES );

			FOR_EACH_SITE(site)
			{
				sim_bg[site] = results[site].value;
				if(fabs(sim_bg[site] - bg_target) < trim_error[site])
				{
					trim_error[site] = fabs(sim_bg[site] - bg_target);
					trim_code[site] = tst_cnt;
					trim_bg_sim[site] = sim_bg[site];
				}
				msLogResult(site, DSIndex, sim_bg[site]);
				if(tst_cnt == 7)
				{
					if( trim_code[site] < 8 )
					{
						msLogResult(site, DSIndex+1, trim_code[site]);
						msLogResult(site, DSIndex+2, trim_bg_sim[site]);
					}
					else
					{
						msLogResult(site, DSIndex+1, -9);
						msLogResult(site, DSIndex+2, -9);
					}
				}
			}

			DSIndex++;		// for sim_bg
			if(tst_cnt == 7)
				DSIndex+=2;	// for trim_code, trim_BG
			SetSubTestNumber( SubTestNmbr[DSIndex] );
		}// end for(int tst_cnt = 0; tst_cnt < 8; tst_cnt++) 

		/*********************** "Sim" the Choosen Code, we will programm the EEPROM after all trim is complete **********************/
		if(fastBin()) return( msSiteStat( MS_ALL ) );

		FOR_EACH_SITE( site )
		{
			if( trim_code[site] < 8 )
			{
				part_data[site].VBG_code = trim_code[site]*-1;
				part_data[site].VBG_trim = trim_code[site];
				part_data[site].VBG_DSCAN = trim_code[site] + 1;
			}
			else
			{
				part_data[site].VBG_code = -9;	//exclude the use of code 7 to allow sim during DSCAN
				part_data[site].VBG_trim = -9;
				part_data[site].VBG_DSCAN = 0;
			}

			payload[site] = (part_data[site].VBG_trim & 0x0001)<<8;	//shift left by 1 to account for parity bit
		}
		serial_write( TM_R4, payload, TEST_WRITE );

		FOR_EACH_SITE(site)
		{
			payload[site] = (part_data[site].VBG_trim & 0x0006);
		}
		serial_write( TM_R5, payload, TEST_WRITE );

		/*********************** Use testmode to measure BandGap on SAL  *********************/
		lwait(2 MS );
		qmsmv( QMS0_GP, QMS_HIPREC, 210, 6.0 );
		groupgetresults ( results, NUM_SITES );

		FOR_EACH_SITE(site)
		{
			if(results[site].value > 2||results[site].value < 0)
			{
				results[site].value = -9;
			}
			msLogResult (site, DSIndex, results[site].value );
			post_trim_bg[site] = results[site].value;
			final_bandgap[site] = results[site].value;	//update the final bandgap reading
			msLogResult (site, (DSIndex + 1), (results[site].value - trim_bg_sim[site])*1E3 );
			msLogResult (site, (DSIndex + 2), (results[site].value - bg_target)*1E3 );
		}
		DSIndex+=3;
	}
	else
	{
		DSIndex+=19;
		SetSubTestNumber(SubTestNmbr[DSIndex]);
	}

	/////////////////////////////////////////////////////////////////
	//	VPUMP
	/////////////////////////////////////////////////////////////////

	FOR_EACH_SITE( site )
	{
		payload[site] = 0x0;	//un-mux out the BG on SAL		
	}
	serial_write( TM_R28, payload, TEST_WRITE );
	
	FOR_EACH_SITE( site )
	{
		payload[site] = tm_vpump;	//Enable the TMUX on SAL		
	}
	serial_write( TM_R28, payload, TEST_WRITE );
	
	lwait(2 MS );
	qmsmv( QMS0_GP, QMS_HIPREC, 210, 6.0 );
	groupgetresults ( results, NUM_SITES );
	msScaleDataAll( 10, results, NUM_SITES );
	msLogResultAll (DSIndex++, results );
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	/////////////////////////////////////////////////////////////////
	// Measure the internal Supply Voltages
	/////////////////////////////////////////////////////////////////
	FOR_EACH_SITE( site )
	{
		payload[site] = 0x0;	//un-mux out the BG on SAL		
	}
	serial_write( TM_R28, payload, TEST_WRITE );
	
	FOR_EACH_SITE( site )
	{
		payload[site] = tm_vpos;	//Enable the TMUX on SAL		
	}
	serial_write( TM_R28, payload, TEST_WRITE );
	

	lwait(2 MS );//was2
	qmsmv( QMS0_GP, QMS_HIPREC, 210, 6.0 );//was 210
	groupgetresults ( results, NUM_SITES );
	groupgetresults ( results, NUM_SITES );
	msScaleDataAll( 2, results, NUM_SITES );
	msLogResultAll (DSIndex++, results );
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	FOR_EACH_SITE( site )
	{
		payload[site] = tm_vposd;	//Enable the TMUX on SAL		
	}
	serial_write( TM_R28, payload, TEST_WRITE );	

	lwait(2 MS );
	qmsmv( QMS0_GP, QMS_HIPREC, 210, 6.0 );
	groupgetresults ( results, NUM_SITES );
	msScaleDataAll( 2, results, NUM_SITES );
	msLogResultAll (DSIndex++, results );
	if(fastBin()) return( msSiteStat( MS_ALL ) );
	
	if( cas == A891991_5_JP || cas == A891991_5_EV )
	{
		DSIndex++;
		SetSubTestNumber(SubTestNmbr[DSIndex]);

		cbitopen( C1_APU_to_STR_SDI_SCK_or_CS1M_CS2M_CP2 );
		lwait(3 MS);
		apu12set( APU17_STR_CS1M_GP , APU12_FI, 0, APU_10V, APU_1MA, PIN_TO_VI );
		apu12mv( APU17_STR_CS1M_GP, 21, 11 );
		groupgetresults ( results, NUM_SITES );
		msLogResultAll (DSIndex++, results );
		if(fastBin()) return( msSiteStat( MS_ALL ) );

		apu12set( APU17_STR_CS1M_GP , APU12_OFF, 0, APU_10V, APU_1MA, PIN_TO_VI );
		cbitclose( C1_APU_to_STR_SDI_SCK_or_CS1M_CS2M_CP2 );
		lwait(3 MS);
	}

	if( cas == A891991_3_JP || cas == A891991_3_EV )
	{
		msLogResultAll (DSIndex++, results );
		SetSubTestNumber(SubTestNmbr[DSIndex]);

		DSIndex+=2 ;
	}

	//if(fastBin()) return( msSiteStat( MS_ALL ) );

	if( cas == A891991_5_JP || cas == A891991_5_EV )
	{
		vbb=VBB_MIN;
		sp100setcapload( SPU3_UP4_VBB_S1_GP, SP_FV, vbb, SP_100V, SP_100MA, 2 );
		
		cbitopen( C1_APU_to_STR_SDI_SCK_or_CS1M_CS2M_CP2 );
		lwait(3 MS);
		apu12set( APU17_STR_CS1M_GP , APU12_FI, 0, APU_10V, APU_1MA, PIN_TO_VI );
		apu12mv( APU17_STR_CS1M_GP, 21, 11 );
		groupgetresults ( results2, NUM_SITES );

		apu12set( APU17_STR_CS1M_GP , APU12_OFF, 0, APU_10V, APU_1MA, PIN_TO_VI );
		cbitclose( C1_APU_to_STR_SDI_SCK_or_CS1M_CS2M_CP2 );
		lwait(3 MS);

		FOR_EACH_SITE( site )
		{
			results2[site].value = (VBB_MIN - results2[site].value)*1E3; //Difference from VBB to regulator output in mV
		}

		msLogResultAll (DSIndex++, results2 );
		//SetSubTestNumber(SubTestNmbr[DSIndex]);
		if(fastBin()) return( msSiteStat( MS_ALL ) );
	}

	////////////////////////////////////////////////////////////////////////////////////////////
	///////////////////     Lessons Learned: Site RTM - Site Shift Alarm  Logging   ///////////////////
	////////////////////////////////////////////////////////////////////////////////////////////
	if( (location==PACKAGETEST && temperature==HOT && limits==FT_LIMITS) ||
		force_trim_pass )
	{
		SetSubTestNumber( SubTestNmbr[DSIndex] );
		FOR_EACH_SITE(site)
		{
			if (iteration_BG[site] > loopSiteRTM)
			{
				msLogResult(site, DSIndex  , ave_step_BG[site].value );
				msLogResult(site, DSIndex+1  , Min_Site_BG);
				msLogResult(site, DSIndex+2  , Max_Site_BG);
				msLogResult(site, DSIndex+3 , Shift_Site_BG);
				msLogResult(site, DSIndex+4 , MaxSite_BG);
				msLogResult(site, DSIndex+5 , MinSite_BG);
			}	
		}
	}

	////////////////////////////////////////////////////////////////////////////////////////////



	///////////////////////////////////////////
	//	                         H H H
	//	                         A B C  R
	//	                       E |L|L|L S
	//                         N |A|B|C T
	dpinforce("ParallelPins", "- ------ 0", DIG_HI, DIG_LO, MS_ALL );
	lwait(2 MS);
	
	apu12set(APU15_VREG_CP1_GP,  APU12_FV, 0.0, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );
	apu12set(APU15_VREG_CP1_GP,  APU12_OFF, vreg, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );
	lwait(2 MS );

	gpropenk(	GPK19_APU44_FLT_APU32 ); //return to default setting
	lwait(3 MS);
	apu12set( APU16_SAL_CS2P_GP , APU12_OFF, 0, APU_10V, APU_10MA, PIN_TO_VI );

	sp100setcapload( SPU3_UP4_VBB_S1_GP, SP_FV, 0.0, SP_100V, SP_100MA, 2 );

	lwait(1 MS );

	sp100setcapload( SPU3_UP4_VBB_S1_GP, SP_FV, VBB_NOM, SP_100V, SP_100MA, 2 );

	qmsset		( QMS0_GP, QMS_OFF, QMS_100KHZ );
	cbitopen(	C51_QMS_MUX	);		
	lwait(3 MS);

	CPP_TT_LOGGING_v2(1, 0, _DSIndex, testName); //stop TestTime Logging
	delete[] testName; testName = NULL; // Good practice to prevent dangling pointers.

	return( msSiteStat( MS_ALL ) ); // Return w/status
} // END_ETS_PRGFLOW_FUNC


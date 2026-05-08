#include	"includes.h"
// Test Function: Osc_Trim
ETS_PRGFLOW_FUNC Osc_Trim( int DSIndex, LPCTSTR TestLabel )
{

	int _DSIndex = DSIndex;
	char* testName = ConvertTestLabeltoChar(TestLabel);

	CPP_TT_LOGGING_v2(1, 1, _DSIndex,testName); //start TestTime Logging

    //////////////////////////////////////
    // Update test numbering information
    SetTestNumber( TestNmbr[DSIndex] );
    SetSubTestNumber( SubTestNmbr[DSIndex] );

	if (0)        //GetUserSwitch(GP5) )
	{
		lwait(1000 MS);
	}

	if( stop_on_break )
		lwait(1 );

	double		pre_trim_freq [ NUM_SITES ],		// holds pre-trim 62.5 KHz frequency
				pre_trim_period [ NUM_SITES ],		// holds pre-trim 62.5 KHz frequency
				//sim_freq_delta [ 5 ][ NUM_SITES ],	// holds the change resulting from each of 4 trim bits & all 4
				//sim_period_delta [ 5 ][ NUM_SITES ],	// holds the change resulting from each of 4 trim bits & all 4
				sim_freq [ NUM_SITES ],				// holds freq resulting from each of 16 trim sim states
				trim_freq_sim [ NUM_SITES ],		// holds freq resulting from selected trim sim state
				//sim_del [ NUM_SITES ],				// holds dela each of 16 trim sim states
				freq_target,						// static trim target in MHz
				trim_error[ NUM_SITES ];


	int			tst_cnt,
				index = -1,
				site, 
				trim_code[ NUM_SITES ], 
				simulating=0,
				n, o, p ,q,
				MinSite_Osc,
				MaxSite_Osc;

	RESULTS_STR results[NUM_SITES],Osc_Pre [ NUM_SITES ];
	Min_Site_Osc = 999 ,
	Max_Site_Osc = 0;

	freq_target = 2.43; //hot target (room target was 2.5);

	cbitclose(	C0_APU_to_DIAG_or_CS1P ); 

	cbitclose(	C7_2p2UF_to_BLEEDER_or_VBB,
				C11_2p2UF_to_BLEEDER_or_VREG);

	lwait(3 MS );
	sp100setcapload( SPU3_UP4_VBB_S1_GP, SP_FV, VBB_HI, SP_100V, SP_100MA, 2 );
	
	/******************** Power Up and Measure Pre-Trim Osc Frequency **********************/

	cbitclose( C34_SDO_to_QMS_DPIN_or_DPIN_via_BUFFER ); 
	lwait(3 MS);

	if(location == PACKAGETEST)
	{
		cbitclose( C44_DPIN_to_GHx_GLx_CSAMP_or_SAL_SBL_SCL );
		gprclosek( GPK17_DPU13_SAL_COMP );
		lwait(3 MS);

		///////////////////////////////////////////
		//	                         H H H
		//	                         A B C  R
		//	                       E |L|L|L S
		//                         N |A|B|C T
		dpinforce("ParallelPins", "- ------ 1", 5.0, DIG_LO, MS_ALL );	
		dpinforce("DP13_GHX", "1", 1.5, DIG_LO, MS_ALL );
		lwait(3 MS );
	}
	else if(location == PROBETEST)
	{
		apu12set( APU0_RESET_CS1O_GP, APU12_FV, 3.3, APU12_10V, APU12_1MA); //Use APU to wake device
		dpinforce("DP12_RST", "1", 1.5, DIG_LO, MS_ALL );
	}
	lwait(1 MS );


	FOR_EACH_SITE( site )
	{
		payload[site] = VRG_8V | VPT_PHASE_DEFAULT /*| VIO_setting*/;	//set VIO to CAS level
	}
	serial_write( CONFIG_6, payload, CUSTOMER_WRITE, MCU_NOANALOG );

	//Testmode Access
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

	FOR_EACH_SITE( site )
	{
		payload[site] = MUX_OSC_REF | SDO_EN | MUX_ON_SDO;	//mux out the PLL on SDO
	}
	serial_write( TM_R0, payload, TEST_WRITE );

	Read_Serial( TM_R0 );

	/*********************** DPin 4 on SDO get pre-trim frequency of 2.5 MHz clock  *********************/

	// number of cycles to average
	int num_cycles=1000;

	// qtmu in timer mode, software armed
	qtmumode( QTMU_GP, QTMU_TIMER, QTMU_ARMOUTOFF );

	// set receiver pin comparator thresholds
	dpinrcvset(DP4_SDO, DPIN_RCV_IO, 1.5, 1.0, MS_ALL );

	qtmustart( QTMU_GP, DP4_SDO, QTMU_RCVH, QTMU_POS, 0, 100 , 0.0 );
	qtmustop( QTMU_GP, DP4_SDO, QTMU_RCVH, QTMU_POS, num_cycles, 100 );
	
	//////////////////////////////////////////////////////////////////////////
	// Simulating trim
	//////////////////////////////////////////////////////////////////////////
	if( (location==PACKAGETEST	// Trim at Package test,
	&& temperature==HOT 		// trim at hot temp,
	&& limits==FT_LIMITS) ||	// trim only in package test.
	( location == PROBETEST ) ||		
	( force_trim_pass) ) 	
	{
		FOR_EACH_SITE( site )
		{
			payload[site] = part_data[site].VBG_trim<<1;	//sim the bandgap in case it has an effect
		}
		serial_write( TM_R4, payload, TEST_WRITE );
		lwait(1 MS);
		
		lwait( 500 );

		qtmuarm( QTMU_GP, "AUTO", 1, QTMU_EDGE, QTMU_POS );
		lwait( 100 );// 1 MS ??

		qtmumt( QTMU_GP, QTMU_READFREQ, 1000 );
		groupgetresults ( results, NUM_SITES );
		groupgetresults ( Osc_Pre, NUM_SITES );
		
		FOR_EACH_SITE(site)
		{
			if ((results[site].value == FLT_MAX) || (results[site].value < 0))
			{
				results[site].value = 0;
			}
			pre_trim_freq[site] = results[site].value;
			pre_trim_period[site] = 1/pre_trim_freq[site];
		}
		msLogResultAll (DSIndex++, results );
		if (fastBin()) return( msSiteStat( MS_ALL ) );	
	
		FOR_EACH_SITE( site )
		{
			payload[site] = trim_bypass0;	 //Enable trim simulations		
		}
		serial_write( TM_R10, payload, TEST_WRITE );

		lwait(1 MS);
		
		DSIndex+= 10;
		SetSubTestNumber(SubTestNmbr[DSIndex]);

	////////////////////////////////////////////////////////////////////////////////////////////
	///////////////////     Lessons Learned: Site RTM - Site Shift Alarm    ///////////////////
	////////////////////////////////////////////////////////////////////////////////////////////
	if( (location==PACKAGETEST && temperature==HOT && limits==FT_LIMITS) ||
		force_trim_pass ) 	
	{
		FOR_EACH_SITE(site)
			{
				if ( Osc_Pre[site].value < 3.2 && Osc_Pre[site].value > 1.55 )// 
				{
						if(site == 0) arr_Osc [0][t1] = Osc_Pre[0].value;
						if(site == 1) arr_Osc [1][t2] = Osc_Pre[1].value; 
						if(site == 2) arr_Osc [2][t3] = Osc_Pre[2].value; 
						if(site == 3) arr_Osc [3][t4] = Osc_Pre[3].value; 

						iteration_Osc[site]++;
						
							if(site == 0) t1++;
							if(site == 1) t2++;
							if(site == 2) t3++;
							if(site == 3) t4++;
							
						if (iteration_Osc[site] > loopSiteRTM)
								{
								if(site == 0)
								{for (n= 0; n<loopSiteRTM; n++)
								{
								step_val_Osc [0].value += arr_Osc [0][n]; //init OSC_PRE Room, for math of shift site, retest every 200
								ave_step_Osc [0] .value = step_val_Osc [0].value/loopSiteRTM; //average OSC_PRE Room, for math of shift site, retest every 200
								}}
				
								if(site == 1)
								{for (o= 0; o<loopSiteRTM; o++)
								{
								step_val_Osc[1].value += arr_Osc[1][o]; //init OSC_PRE Room, for math of shift site, retest every 200
								ave_step_Osc [1].value = step_val_Osc [1].value/loopSiteRTM; //average OSC_PRE Room, for math of shift site, retest every 200
								}}

								if(site == 2)
								{for (p= 0; p<loopSiteRTM; p++)
								{
								step_val_Osc [2].value += arr_Osc [2][p]; //init OSC_PRE Room, for math of shift site, retest every 200
								ave_step_Osc [2].value = step_val_Osc [2].value/loopSiteRTM; //average OSC_PRE Room, for math of shift site, retest every 200
								}}

								if(site == 3)
								{for (q= 0; q<loopSiteRTM; q++)
								{
								step_val_Osc [3].value += arr_Osc [3][q]; //init OSC_PRE Room, for math of shift site, retest every 200
								ave_step_Osc [3].value = step_val_Osc[3].value/loopSiteRTM; //average OSC_PRE Room, for math of shift site, retest every 200
								}}
			
								if (t1 == loopSiteRTM) t1 = 0;
								if (t2 == loopSiteRTM) t2 = 0;
								if (t3 == loopSiteRTM) t3 = 0;
								if (t4 == loopSiteRTM) t4 = 0;


							if(ave_step_Osc [site].value < Min_Site_Osc )
								{
								Min_Site_Osc = ave_step_Osc [site].value;
								if (site == 0) MinSite_Osc  = 1;
								if (site == 1) MinSite_Osc  = 2;
								if (site == 2) MinSite_Osc  = 3;
								if (site == 3) MinSite_Osc  = 4;
				
								}
							if(ave_step_Osc [site].value > Max_Site_Osc )
								{
								Max_Site_Osc  = ave_step_Osc [site].value;
								if (site == 0) MaxSite_Osc  = 1;
								if (site == 1) MaxSite_Osc  = 2;
								if (site == 2) MaxSite_Osc  = 3;
								if (site == 3) MaxSite_Osc  = 4;
					
								}
		
							Shift_Site_Osc  = (Max_Site_Osc  - Min_Site_Osc );

							if(site ==0)	step_val_Osc [0].value = 0;
							if(site ==1)	step_val_Osc [1].value = 0;
							if(site ==2)	step_val_Osc [2].value = 0;
							if(site ==3)	step_val_Osc [3].value = 0;
						}
						

					if (Shift_Site_Osc > 5 ) // 4.5mV per perfomance on bad contact socket validation
					{
						etsMessageBox("CALL THE ATTENTION OF TPE/MPE!!! SITE TO SITE SHIFT HAS BEEN DETECTED [OSC_PRE], Please perform setup validation [e.g Contact/Tester Resource Diag/Cal]. Thank you!",MB_OK);
					}
				}


			}	
		}

		/******************** Trim Calculation for each state and pick best trim code **********************/
		FOR_EACH_SITE(site)
			trim_error[site] = 99;
		
		for(tst_cnt = 64; tst_cnt < 96; tst_cnt++)
		{
			FOR_EACH_SITE(site)
			{
				payload[site] = tst_cnt<<1 | (part_data[site].VBG_trim & 0x0001)<<8;
			}
			serial_write( TM_R4, payload, TEST_WRITE );

			FOR_EACH_SITE(site)
			{
				payload[site] = (part_data[site].VBG_trim & 0x0006);
			}
			serial_write( TM_R5, payload, TEST_WRITE );

			lwait( 1 MS );

			qtmuarm( QTMU_GP, "AUTO", 1, QTMU_EDGE, QTMU_POS );
			lwait( 100 );

			qtmumt( QTMU_GP, QTMU_READFREQ, 1000 );
			groupgetresults ( results, NUM_SITES );

			FOR_EACH_SITE(site)
			{
				sim_freq[site] = results[site].value;
				if(fabs(sim_freq[site] - freq_target) < trim_error[site])
				{
					trim_error[site] = fabs(sim_freq[site] - freq_target);
					trim_code[site] = tst_cnt;
					trim_freq_sim[site] = sim_freq[site];
				}
				msLogResult(site, DSIndex, sim_freq[site]);
				if(tst_cnt == 95)
				{
					if( trim_code[site] < 95 )
					{
						msLogResult(site, DSIndex+1, trim_code[site]);
						msLogResult(site, DSIndex+2, trim_freq_sim[site]);
					}
					else
					{
						msLogResult(site, DSIndex+1, -9);
						msLogResult(site, DSIndex+2, -9);
					}
				}
			}

			DSIndex++;
			if(tst_cnt == 95) DSIndex+=2;
			SetSubTestNumber( SubTestNmbr[DSIndex] );
			if (fastBin()) return( msSiteStat( MS_ALL ) );	

		}// end for(int tst_cnt = 0; tst_cnt < 16; tst_cnt++) 
		
		/*********************** "Sim" the Choosen Code, we will programm the EEPROM after all trim is complete **********************/
		if(fastBin()) return( msSiteStat( MS_ALL ) );

		FOR_EACH_SITE( site )
		{
			if( trim_code[site] < 95 )
			{
				part_data[site].OSC_code = trim_code[site];
				part_data[site].OSC_trim = trim_code[site];
				part_data[site].OSC_DSCAN = trim_code[site] + 1;
			}
			else
			{
				part_data[site].OSC_code = -9;
				part_data[site].OSC_trim = -9;
				part_data[site].OSC_DSCAN = 0;
			}

			payload[site] = part_data[site].OSC_code<<1 | part_data[site].VBG_trim<<8;	//shift left account for parity bit
		}
		serial_write( TM_R4, payload, TEST_WRITE );

		qtmumode( QTMU_GP, QTMU_TIMER, QTMU_ARMOUTOFF );
		qtmustart( QTMU_GP, DP4_SDO, QTMU_RCVH, QTMU_POS, 0, 100 , 0.0 );
		qtmustop( QTMU_GP, DP4_SDO, QTMU_RCVH, QTMU_POS, num_cycles, 100 );
	} 	// end if simulating or trimming
	else	// skipped sim & trim
	{
		if( location != PROBETEST )
		{
			DSIndex+=45;
			SetSubTestNumber( SubTestNmbr[DSIndex] );
		}
	}

	/////////////////////////////////////////////////////
	//	 Measure Post-Trim Osc Frequency on OSC 
	/////////////////////////////////////////////////////
	qtmuarm( QTMU_GP, "AUTO", 1, QTMU_EDGE, QTMU_POS );
	lwait( 100 );

	qtmumt( QTMU_GP, QTMU_READFREQ, 1000 );	// 1 MS is enough for < 1000/1.5 MHz
	groupgetresults ( results, NUM_SITES );

	qtmuarm( QTMU_GP, "OFF", 1, QTMU_EDGE, QTMU_POS );
	dpinrcvset(DP4_SDO, DPIN_OFF, 1.5, 1.0, MS_ALL );

	FOR_EACH_SITE(site)
	{
		if(results[site].value == FLT_MAX||results[site].value < 0)
		{
			results[site].value = 0;
		}
		msLogResult (site, DSIndex, results[site].value );
		if( location != PROBETEST )
		{
			if (simulating)
				msLogResult (site, (DSIndex + 1), 1E3*(results[site].value - trim_freq_sim[site]));
			msLogResult (site, (DSIndex + 2), 1E3*(results[site].value - freq_target));
		}
	}
	DSIndex+=3;
	SetSubTestNumber( SubTestNmbr[DSIndex] );
	if (fastBin()) return( msSiteStat( MS_ALL ) );	
	
	/*if( location == PROBETEST )
	{
		DSIndex+=45;
		SetSubTestNumber( SubTestNmbr[DSIndex] );
	}*/
	
	if( 0/*location != PROBETEST*/ )
	{
		////measure 20MHz signal/////////////
		/*if( cas == A891991_3 )*/
			dpinrcvset(DP4_SDO, DPIN_RCV_IO, 1.5, 1.0, MS_ALL );	
		/*else
			dpinrcvset(DP4_SDO, DPIN_RCV_IO, 2.5, 1.9, MS_ALL );	*/

		qtmustart( QTMU_GP, DP4_SDO, QTMU_RCVL, QTMU_NEG, 0, 10 , 0.0 );
		qtmustop( QTMU_GP, DP4_SDO, QTMU_RCVL, QTMU_NEG, num_cycles, 10 );

		FOR_EACH_SITE( site )
		{
			payload[site] = MUX_PLL | SDO_EN | MUX_ON_SDO;	//SDO set to osc 20MHz
		}
		serial_write( TM_R0, payload, TEST_WRITE );   
		lwait(1000 );

		qtmuarm( QTMU_GP, "AUTO", 1, QTMU_EDGE, QTMU_POS );
		lwait(100 );

		qtmumt( QTMU_GP, QTMU_READFREQ, 1000 );	// 1 MS is enough for < 1000/1.5 MHz
		groupgetresults ( results, NUM_SITES );

		qtmuarm( QTMU_GP, "OFF", 1, QTMU_EDGE, QTMU_POS );
		dpinrcvset(DP4_SDO, DPIN_OFF, 1.5, 1.0, MS_ALL );

		msLogResultAll( DSIndex++, results);
		if (fastBin()) return( msSiteStat( MS_ALL ) );	

		FOR_EACH_SITE( site )
		{
			results[site].value = 1000/results[site].value; //convert to ns
			msLogResult( site, DSIndex, results[site].value );
		}
		DSIndex++;

		FOR_EACH_SITE( site )
		{
			payload[site] = 0x0;	//SDO set to osc 2.5MHz PLL
		}
		serial_write( TM_R0, payload, TEST_WRITE );     
	}
	else
	{
		DSIndex+=1;
		SetSubTestNumber(SubTestNmbr[DSIndex]);

		FOR_EACH_SITE( site )
		{
			results[site].value = 1000/(results[site].value*8); //scale to 20MHz equiv then convert to ns
			msLogResult( site, DSIndex, results[site].value );
		}
		DSIndex++;
		
	}

	////measure 2.5MHz PLL signal/////////////////
	dpinrcvset(DP4_SDO, DPIN_RCV_IO, 1.5, 1.0, MS_ALL );
	qtmustart( QTMU_GP, DP4_SDO, QTMU_RCVH, QTMU_POS, 0, 50 , 0.0 );
	qtmustop( QTMU_GP, DP4_SDO, QTMU_RCVH, QTMU_POS, num_cycles, 50 );
	FOR_EACH_SITE( site )
	{
		payload[site] = MUX_VCO | SDO_EN | MUX_ON_SDO;	//SDO set to osc 2.5MHz PLL
	}
	serial_write( TM_R0, payload, TEST_WRITE );     
	lwait(1000 );

	qtmuarm( QTMU_GP, "AUTO", 1, QTMU_EDGE, QTMU_POS );
	lwait(100 );

	qtmumt( QTMU_GP, QTMU_READFREQ, 2000 );	// 1 MS is enough for < 1000/1.5 MHz
	qtmuarm( QTMU_GP, "OFF", 1, QTMU_EDGE, QTMU_POS );
	qtmumode( QTMU_GP, QTMU_OFF, QTMU_ARMOUTOFF );

	groupgetresults ( results, NUM_SITES );
	msLogResultAll( DSIndex++, results);

	FOR_EACH_SITE(site)
	{
		OSC_internal_clk_period[site] = 1E6 * results[site].value;
	}
	if (fastBin()) return( msSiteStat( MS_ALL ) );	

	qtmuarm( QTMU_GP, "OFF", 1, QTMU_EDGE, QTMU_POS );
	qtmumode( QTMU_GP, QTMU_OFF, QTMU_ARMOUTOFF );

	dpinrcvset(DP4_SDO, DPIN_OFF, 1.5, 1.0, MS_ALL );

	//cleanup

	if( location == PACKAGETEST)
	{
		///////////////////////////////////////////
		//	                         H H H
		//	                         A B C  R
		//	                       E |L|L|L S
		//                         N |A|B|C T
		dpinforce("ParallelPins", "- ------ 0", DIG_HI, DIG_LO, MS_ALL ); 
		lwait(2 MS);
		dpinforce("DP13_GHX", "-", 2.5, DIG_LO, MS_ALL );
		cbitopen(	C44_DPIN_to_GHx_GLx_CSAMP_or_SAL_SBL_SCL );

		gpropenk(	GPK17_DPU13_SAL_COMP );
		lwait(3 MS);
	}
	else if(location == PROBETEST)
	{
		apu12set( APU0_RESET_CS1O_GP, APU12_FV, 0, APU12_10V, APU12_1MA); //Use APU to wake device
		apu12set( APU0_RESET_CS1O_GP, APU12_OFF, 0, APU12_10V, APU12_1MA); //Use APU to wake device
		dpinforce("DP12_RST", "-", 1.5, DIG_LO, MS_ALL );
	}

	cbitopen( C34_SDO_to_QMS_DPIN_or_DPIN_via_BUFFER );
	lwait(3 MS );

	sp100setcapload( SPU3_UP4_VBB_S1_GP, SP_FV, 20, SP_100V, SP_100MA, 2 );
	lwait(2 MS);
	sp100setcapload( SPU3_UP4_VBB_S1_GP, SP_FV, 10, SP_100V, SP_100MA, 2 );
	lwait(2 MS);
	sp100setcapload( SPU3_UP4_VBB_S1_GP, SP_FV, 0, SP_100V, SP_100MA, 2 );
	lwait(3 MS);
	sp100setcapload( SPU3_UP4_VBB_S1_GP, SP_OFF, 0, SP_100V, SP_100MA, 2 );
	lwait(1 MS);

	////////////////////////////////////////////////////////////////////////////////////////////
	///////////////////     Lessons Learned: Site RTM - Site Shift Alarm  Logging   ///////////////////
	////////////////////////////////////////////////////////////////////////////////////////////

	if( (location==PACKAGETEST && temperature==HOT && limits==FT_LIMITS) ||
		force_trim_pass) 	
	{
		SetSubTestNumber( SubTestNmbr[DSIndex] );
		FOR_EACH_SITE(site)
		{

			if (iteration_Osc[site] > loopSiteRTM)
			{
				msLogResult(site, DSIndex  , ave_step_Osc[site].value );
				msLogResult(site, DSIndex+1  , Min_Site_Osc);
				msLogResult(site, DSIndex+2  , Max_Site_Osc);
				msLogResult(site, DSIndex+3 , Shift_Site_Osc);
				msLogResult(site, DSIndex+4 , MaxSite_Osc);
				msLogResult(site, DSIndex+5 , MinSite_Osc);
			}	
	
		}
	}

	////////////////////////////////////////////////////////////////////////////////////////////

	CPP_TT_LOGGING_v2(1, 0, _DSIndex, testName); //stop TestTime Logging
	delete[] testName; testName = NULL; // Good practice to prevent dangling pointers.

	return( msSiteStat( MS_ALL ) ); // Return w/status
} // END_ETS_PRGFLOW_FUNC

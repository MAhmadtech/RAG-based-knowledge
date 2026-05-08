#include	"includes.h"

// Test Function: Ibias_Trim
ETS_PRGFLOW_FUNC Ibias_Trim( int DSIndex, LPCTSTR TestLabel )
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

	double		//pre_trim_Ibias [ NUM_SITES ],			// holds pre-trim band gap voltage from testmode
				//post_trim_Ibias [ NUM_SITES ],			// holds prost-trim band gap voltage from testmode
				//Ibias_delta [ 3 ][ NUM_SITES ],	// holds the change resulting from each of 3 trim bits
				sim_Ibias[NUM_SITES],								// holds simulated BG for calc in for_each_site loop
				trim_Ibias [ NUM_SITES ],			// selected simulated BG 
				//calc_del [ NUM_SITES ],				// holds dela each of 16 calculated trim states
				Ibias_target = 5,
				trim_error[ NUM_SITES ],
				vbb,
				vreg = 9.0;
		

	int			site,
				tst_cnt,
				trim_code[ NUM_SITES ],
				n, o, p ,q,
				MinSite_Ibias,
				MaxSite_Ibias;

	RESULTS_STR results[NUM_SITES], /*results2[NUM_SITES],*/ Ibias_Pre [ NUM_SITES ];
	Min_Site_Ibias = 999 ,
	Max_Site_Ibias = 0;

	/******************** Power Up and Measure Pre-Trim Ibias **********************/
	//vbb =	VBB_HI;		//set to a level where Vreg is in Buck mode and CP is off
	vbb = VBB_MAX;
	cbitclose(	C7_2p2UF_to_BLEEDER_or_VBB,
				C11_2p2UF_to_BLEEDER_or_VREG);

	cbitopen(	C35_APU_to_SAL_or_CS2P );
	lwait(3 MS);	// Let things settle

	sp100setcapload( SPU3_UP4_VBB_S1_GP, SP_FV, vbb, SP_100V, SP_100MA, 2 );
	lwait(1 MS);
 
	///////////////////////////////////////////
	//	                         H H H
	//	                         A B C  R
	//	                       E |L|L|L S
	//                         N |A|B|C T
	dpinforce("ParallelPins", "- ------ 1", 5.0, DIG_LO, MS_ALL );	
	lwait(1 MS );

	FOR_EACH_SITE( site )
	{
		payload[site] = VRG_8V | VPT_PHASE_DEFAULT /*| VIO_setting*/;	//set VIO to CAS level
	}
	serial_write( CONFIG_6, payload, CUSTOMER_WRITE, MCU_NOANALOG );
     
	/*********************** Use testmode to measure Ibias on SAL  *********************/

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
		payload[site] = tm_ibias;	//mux out the Ibias on SAL
	}
	serial_write( TM_R28, payload, TEST_WRITE );

	FOR_EACH_SITE( site )
	{
		payload[site] = en_ATB;	//ATB Enable		
	}
	serial_write( TM_R27, payload, TEST_WRITE );
	lwait(1 MS);

	FOR_EACH_SITE( site )
	{
		payload[site] = trim_bypass0;	//Enable trim simulations		
	}
	serial_write( TM_R10, payload, TEST_WRITE );

	FOR_EACH_SITE( site )
	{
		payload[site] = (part_data[site].VBG_trim * 0x0001)<<8;	//sim the bandgap in case it has an effect
	}
	serial_write( TM_R4, payload, TEST_WRITE );

	FOR_EACH_SITE(site)
	{
		payload[site] = (part_data[site].VBG_trim & 0x0006);
	}
	serial_write( TM_R5, payload, TEST_WRITE );
	lwait(1 MS);
	
	//meaure pre-trim Ibias
	apu12set( APU16_SAL_CS2P_GP, APU12_FV, 0, APU_10V, APU12_10UA, PIN_TO_VI);
	lwait(3 MS);

	apu12mi( APU16_SAL_CS2P_GP, APU12_MI_1X, 100, 13.0 );
	groupgetresults ( results, NUM_SITES );
	groupgetresults ( Ibias_Pre, NUM_SITES );
	msScaleDataAll( -1E3, results, NUM_SITES );
	msScaleDataAll( -1E3, Ibias_Pre, NUM_SITES );
	msLogResultAll (DSIndex++, results );

	if(fastBin()) return( msSiteStat( MS_ALL ) );

	////////////////////////////////////////////////////////////////////////////////////////////
	///////////////////     Lessons Learned: Site RTM - Site Shift Alarm     ///////////////////
	////////////////////////////////////////////////////////////////////////////////////////////
	if( (location==PACKAGETEST && temperature==HOT && limits==FT_LIMITS) ||
		force_trim_pass ) 	
	{
		FOR_EACH_SITE(site)
			{
				if ( Ibias_Pre[site].value < 6.25 &&Ibias_Pre[site].value > 3.75 )// 
				{
						if(site == 0) arr_Ibias [0][r1] = Ibias_Pre[0].value;
						if(site == 1) arr_Ibias [1][r2] = Ibias_Pre[1].value; 
						if(site == 2) arr_Ibias [2][r3] = Ibias_Pre[2].value; 
						if(site == 3) arr_Ibias [3][r4] = Ibias_Pre[3].value; 

						iteration_Ibias[site]++;
						
							if(site == 0) r1++;
							if(site == 1) r2++;
							if(site == 2) r3++;
							if(site == 3) r4++;
							
						if (iteration_Ibias[site] > loopSiteRTM)
								{
								if(site == 0)
								{for (n= 0; n<loopSiteRTM; n++)
								{
								step_val_Ibias [0].value += arr_Ibias [0][n]; //init Ibias_PRE Room, for math of shift site, retest every 200
								ave_step_Ibias [0] .value = step_val_Ibias [0].value/loopSiteRTM; //average Ibias_PRE Room, for math of shift site, retest every 200
								}}
				
								if(site == 1)
								{for (o= 0; o<loopSiteRTM; o++)
								{
								step_val_Ibias [1].value += arr_Ibias [1][o]; //init Ibias_PRE Room, for math of shift site, retest every 200
								ave_step_Ibias [1].value = step_val_Ibias [1].value/loopSiteRTM; //average Ibias_PRE Room, for math of shift site, retest every 200
								}}

								if(site == 2)
								{for (p= 0; p<loopSiteRTM; p++)
								{
								step_val_Ibias [2].value += arr_Ibias [2][p]; //init Ibias_PRE Room, for math of shift site, retest every 200
								ave_step_Ibias [2].value = step_val_Ibias [2].value/loopSiteRTM; //average Ibias_PRE Room, for math of shift site, retest every 200
								}}

								if(site == 3)
								{for (q= 0; q<loopSiteRTM; q++)
								{
								step_val_Ibias [3].value += arr_Ibias [3][q]; //init Ibias_PRE Room, for math of shift site, retest every 200
								ave_step_Ibias [3].value = step_val_Ibias [3].value/loopSiteRTM; //average Ibias_PRE Room, for math of shift site, retest every 200
								}}
			
								if (r1 == loopSiteRTM) r1 = 0;
								if (r2 == loopSiteRTM) r2 = 0;
								if (r3 == loopSiteRTM) r3 = 0;
								if (r4 == loopSiteRTM) r4 = 0;


							if(ave_step_Ibias [site].value < Min_Site_Ibias )
								{
								Min_Site_Ibias  = ave_step_Ibias [site].value;
								if (site == 0) MinSite_Ibias  = 1;
								if (site == 1) MinSite_Ibias  = 2;
								if (site == 2) MinSite_Ibias  = 3;
								if (site == 3) MinSite_Ibias  = 4;
				
								}
							if(ave_step_Ibias [site].value > Max_Site_Ibias )
								{
								Max_Site_Ibias  = ave_step_Ibias [site].value;
								if (site == 0) MaxSite_Ibias  = 1;
								if (site == 1) MaxSite_Ibias  = 2;
								if (site == 2) MaxSite_Ibias  = 3;
								if (site == 3) MaxSite_Ibias  = 4;
					
								}
		
							Shift_Site_Ibias  = (Max_Site_Ibias  - Min_Site_Ibias );

							if(site ==0)	step_val_Ibias [0].value = 0;
							if(site ==1)	step_val_Ibias [1].value = 0;
							if(site ==2)	step_val_Ibias [2].value = 0;
							if(site ==3)	step_val_Ibias [3].value = 0;
						}
						

					if (Shift_Site_Ibias > 0.1 ) 
					{
						etsMessageBox("CALL THE ATTENTION OF TPE/MPE!!! SITE TO SITE SHIFT HAS BEEN DETECTED [IBIAS_PRE], Please perform setup validation [e.g Contact/Tester Resource Diag/Cal]. Thank you!",MB_OK);
					}
				}


			}	
		}
	///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

	
	//////////////////////////////////////////////////////////////////////////
	// Simulating trim
	//////////////////////////////////////////////////////////////////////////
	if( (location==PACKAGETEST	// Trim at Package test,
	&& temperature==HOT 		// trim at hot temp,
	&& limits==FT_LIMITS) ||	// trim only in package test.
	( location == PROBETEST ) ||		
	( force_trim_pass ) ) 	
	{
		FOR_EACH_SITE( site )
		{
			if( part_data[site].CAS_num == 20222 || part_data[site].CAS_num == 20226 )
				payload[site] = 0x002;	//data to program	//5.0V IO
			else
				payload[site] = 0x000;	//data to program	//3.3V IO
		}
		serial_write( TM_R6, payload, TEST_WRITE );		

		FOR_EACH_SITE(site)
			trim_error[site] = 99;

		for(tst_cnt = 0; tst_cnt < 16; tst_cnt++)
		{

			FOR_EACH_SITE( site )
			{
				payload[site] = (part_data[site].VBG_trim * 0x0001)<<8;	//sim the bandgap in case it has an effect
			}
			serial_write( TM_R4, payload, TEST_WRITE );

			FOR_EACH_SITE(site)
			{
				payload[site] = tst_cnt<<3 | (part_data[site].VBG_trim & 0x0006);
			}
			serial_write( TM_R5, payload, TEST_WRITE );

			lwait(3 MS);
			apu12mi( APU16_SAL_CS2P_GP, APU12_MI_1X, 100, 13.0 );
			groupgetresults ( results, NUM_SITES );
			msScaleDataAll( -1E3, results, NUM_SITES );

			FOR_EACH_SITE(site)
			{
				sim_Ibias[site] = results[site].value;
				if(fabs(sim_Ibias[site] - Ibias_target) < trim_error[site])
				{
					trim_error[site] = fabs(sim_Ibias[site] - Ibias_target);
					trim_code[site] = tst_cnt;
					trim_Ibias[site] = sim_Ibias[site];
				}
				msLogResult(site, DSIndex, sim_Ibias[site]);
				if(tst_cnt == 15)
				{
					if( trim_code[site] < 15 )
					{
						msLogResult(site, DSIndex+1, trim_code[site]);
						msLogResult(site, DSIndex+2, trim_Ibias[site]);
					}
					else
					{
						msLogResult(site, DSIndex+1, -9);
						msLogResult(site, DSIndex+2, -9);
					}
				}
			}

			DSIndex++;		// for sim_Ibias
			if(tst_cnt == 15)
				DSIndex+=2;	// for trim_code, trim_BG
			SetSubTestNumber( SubTestNmbr[DSIndex] );
		}

		FOR_EACH_SITE( site )
		{
			if( trim_code[site] < 15 )
			{
				part_data[site].bias_code = trim_code[site]*-1;
				part_data[site].bias_trim = trim_code[site];
				//part_data[site].VBG_DSCAN = trim_code[site] + 1;
			}
			else
			{
				part_data[site].bias_code = -9;	//exclude the use of code 7 to allow sim during DSCAN
				part_data[site].bias_trim = -9;
				//part_data[site].VfBG_DSCAN = 0;
			}

			payload[site] = part_data[site].bias_trim <<3;	//shift left by 1 to account for parity bit
		}
		serial_write( TM_R5, payload, TEST_WRITE );

		lwait(3 MS);

		apu12mi( APU16_SAL_CS2P_GP, APU12_MI_1X, 100, 13.0 );
		groupgetresults ( results, NUM_SITES );
		msScaleDataAll( -1E3, results, NUM_SITES );
		msLogResultAll (DSIndex++, results );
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

			if (iteration_Ibias[site] > loopSiteRTM)
			{
				msLogResult(site, DSIndex  , ave_step_Ibias[site].value );
				msLogResult(site, DSIndex+1  , Min_Site_Ibias);
				msLogResult(site, DSIndex+2  , Max_Site_Ibias);
				msLogResult(site, DSIndex+3 , Shift_Site_Ibias);
				msLogResult(site, DSIndex+4 , MaxSite_Ibias);
				msLogResult(site, DSIndex+5 , MinSite_Ibias);
			}	
		}
	}

	////////////////////////////////////////////////////////////////////////////////////////////
	apu12set( APU16_SAL_CS2P_GP, APU12_OFF, 0, APU_10V, APU12_10UA, PIN_TO_VI);

	///////////////////////////////////////////
	//	                         H H H
	//	                         A B C  R
	//	                       E |L|L|L S
	//                         N |A|B|C T
	dpinforce("ParallelPins", "- ------ 0", 5.0, DIG_LO, MS_ALL );
	lwait(2 MS);
     
	sp100setcapload( SPU3_UP4_VBB_S1_GP, SP_FV, 30, SP_100V, SP_100MA, 2 );
	lwait(2 MS);
	sp100setcapload( SPU3_UP4_VBB_S1_GP, SP_FV, 20, SP_100V, SP_100MA, 2 );
	lwait(2 MS);
	sp100setcapload( SPU3_UP4_VBB_S1_GP, SP_FV, 10, SP_100V, SP_100MA, 2 );
	lwait(2 MS);
	sp100setcapload( SPU3_UP4_VBB_S1_GP, SP_FV, 0, SP_100V, SP_100MA, 2 );
	lwait(3 MS);
	sp100setcapload( SPU3_UP4_VBB_S1_GP, SP_OFF, 0, SP_100V, SP_100MA, 2 );
	lwait(1 MS);

	CPP_TT_LOGGING_v2(1, 0, _DSIndex, testName); //stop TestTime Logging
	delete[] testName; testName = NULL; // Good practice to prevent dangling pointers.

    return( msSiteStat( MS_ALL ) ); // Return w/status
} // END_ETS_PRGFLOW_FUNC

#include	"includes.h"

// Test Function: Input_Logic_V
ETS_PRGFLOW_FUNC Input_Logic_V( int DSIndex, LPCTSTR TestLabel )
{

	int _DSIndex = DSIndex;
	char* testName = ConvertTestLabeltoChar(TestLabel);

	SetTestNumber( TestNmbr[DSIndex] );
    SetSubTestNumber( SubTestNmbr[DSIndex] );

	if (0)        //GetUserSwitch(GP5) )
	{
		lwait(1000 MS);
	}

	if( stop_on_break )
		lwait(1 );

	if( location == PROBETEST && probe_pass == POSTBAKE )
		return		( msSiteStat( MS_ALL ) );

	if( (location == PACKAGETEST && temperature == ROOM && limits == FT_LIMITS) && !force_trim_pass  )
		return		( msSiteStat( MS_ALL ) );

	CPP_TT_LOGGING_v2(1, 1, _DSIndex,testName); //start TestTime Logging
	
	int		tst_cnt, 
			site,
			size, 
			apu_number[] = {	APU0_RESET_CS1O_GP,		
								APU1_EN_CS2O_GP,		
								APU2_GHA_HA_GP,			
								APU3_GLA_LA_GP,			
								APU4_GHB_HB_GP,			
								APU5_GLB_LB_GP,			
								APU6_GHC_HC_GP,			
								APU7_GLC_LC_GP,			
								APU17_STR_CS1M_GP,		
								APU19_SCK_CP2_GP,		
								APU20_SDI_CS2M_GP,
								APU9_DIAG_CS1P_GP},

			apu_LSSx[] = {		APU12_LSSA_EPAD_GP,	
								APU13_LSSB_AGND_GP,		
								APU14_LSSC_GP };

	char	*title[] = {	"RESETn Threshold", 
							"EN  Threshold", 
							"HA Threshold", 
							"LA Threshold", 
							"HB Threshold", 
							"LB Threshold", 
							"HC Threshold", 
							"LC Threshold", 
							"STRn Threshold", 
							"SCK Threshold",
							"SDI Threshold",
							"not used"	};
	
	char	*title_warn[] = {	"RESETn OVI Threshold", 
								"EN  OVI Threshold", 
								"HA OVI Threshold", 
								"LA OVI Threshold", 
								"HB OVI Threshold", 
								"LB OVI Threshold", 
								"HC OVI Threshold", 
								"LC OVI Threshold",
								"not used",
								"not used",
								"not used",
								"DIAG OVI Threshold"	};

	char	*title_LSS[] = {	"LSSA Open Threshold", 
								"LSSA Open Threshold", 
								"LSSA Open Threshold" };

	char	*awg_pattern[] = {	LOGIC_THRESH,
								LOGIC_THRESH_5V };

	char	*logic_lvl_awg,
			*logic_lvl_seq;
	double	*logic_lvl_data;
	unsigned long int	test_mode[] = {	MUX_RESETN,	
										MUX_EN,	
										MUX_HA,
										MUX_LA,
									  	MUX_HB,	
										MUX_LB,
									  	MUX_HC,			
										MUX_LC,			
									  	MUX_STRn,		
									  	MUX_SCK,			
									  	MUX_SDI,
										0x0	};		//not used
									  	

	unsigned long int	test_mode_OV[] = {	MUX_RESETN_OV,		
											MUX_EN_OV,	
											MUX_HA_OV,	
											MUX_LA_OV,	
											MUX_HB_OV,				
											MUX_LB_OV,
											MUX_HC_OV,							
											MUX_LC_OV,
											0x0,	//not used
											0x0,	//not used
											0x0,	//not used
											MUX_DIAG_OV	};

	unsigned long int	test_mode_LSS[] = {	MUX_LSSA_DISC,	
											MUX_LSSB_DISC,
											MUX_LSSC_DISC };

	double	vreg = 8.0,
		    vbb = VBB_NOM;

	double	Hyst[NUM_SITES];

	RESULTS_STR		Rise_Thrsh[NUM_SITES],
					Fall_Thrsh[NUM_SITES];

	ACCUMULATOR_STR accum[NUM_SITES];

	/*if( location == PACKAGETEST )
	{*/

	cbitclose(	C10_CSxM_to_AGND_or_APU);

	cbitclose(	C26_BUFFER_OUTPUT_MUX,
				C28_20X_DIVIDER_to_P_or_BYPASSED,
				C36_BUFFER_OUTPUT_MUX,
				C1_APU_to_STR_SDI_SCK_or_CS1M_CS2M_CP2,
				C26_BUFFER_OUTPUT_MUX);	
	lwait(3 MS);

	if( (location == PROBETEST) ) 
	{
		cbitopen(	C10_CSxM_to_AGND_or_APU );
		lwait(3 MS);
	}
	
	cbitclose(	C4_APU_to_SDO_or_CS3P,
				C31_AMP_INPUTS_to_GND_DIV_or_APU,
				C0_APU_to_DIAG_or_CS1P );
	lwait(3 MS);
	cbitopen(	C51_QMS_MUX );
	cbitclose(	C7_2p2UF_to_BLEEDER_or_VBB,
				C11_2p2UF_to_BLEEDER_or_VREG);
	lwait(3 MS );

	vbb = VBB_HI;
	sp100set( SPU3_UP4_VBB_S1_GP, SP_FV, vbb, SP_100V, SP_100MA );
	//apu12set(APU15_VREG_CP1_GP,  APU12_FV, vreg, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );

	///////////////////////////////////////////
	//	                         H H H
	//	                         A B C  R
	//	                       E |L|L|L S
	//                         N |A|B|C T
	dpinforce("ParallelPins", "- ------ 1", 5.0, DIG_LO, MS_ALL );	// Wake 

	lwait(3 MS );

	FOR_EACH_SITE( site )
	{
		payload[site] = VRG_8V | VPT_PHASE_DEFAULT /*| VIO_setting*/;	//set VIO to CAS level
	}
	serial_write( CONFIG_6, payload, CUSTOMER_WRITE );

	mask_all_faults();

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

	// Using QMS on SDO (testmode out)
	qmsset		( QMS0_GP, QMS_10V, QMS_400KHZ );
	qmsadcmode	( QMS0_GP, QMS_ADC16 );

	//dpinforce("DP15_CSAMP_SDO2", "0", 2.5, 0.0, MS_ALL );
	lwait(1 MS);

	cbitopen(	C31_AMP_INPUTS_to_GND_DIV_or_APU ); 

	cbitopen( C0_APU_to_DIAG_or_CS1P );
	lwait(3 MS);

	for(tst_cnt = 1; tst_cnt < 12; tst_cnt++)	//all inputs + DIAG
	{
		if( tst_cnt == 1 )
		{
			DSIndex+=10;
			SetSubTestNumber(SubTestNmbr[DSIndex]);
		}

		//Order for testing...
		//APU0_RESET_CS1O_GP
		//APU1_EN_CS2O_GP	
		//APU2_GHA_HA_GP		
		//APU3_GLA_LA_GP		
		//APU4_GHB_HB_GP		
		//APU5_GLB_LB_GP		
		//APU6_GHC_HC_GP		
		//APU7_GLC_LC_GP		
		//APU17_STR_CS1M_GP
		//APU19_SCK_CP2_GP
		//APU20_SDI_CS2M_GP
		//APU9_DIAG_CS1P_GP

		if( tst_cnt < 11 )	//diag only has an OV threshold
		{
			FOR_EACH_SITE( site )
			{
				payload[site] = SDO_EN | MUX_ON_SDO | test_mode[tst_cnt];
			}
			serial_write( TM_R0, payload, TEST_WRITE );

			if( tst_cnt == 0 )	
			{

				FOR_EACH_SITE( site )
				{
					payload[site] = tm_forceon;
				}
				serial_write( TM_R26, payload, TEST_WRITE );


				FOR_EACH_SITE( site )
				{
					payload[site] = 0x0000; // DISABLE_SLEEP removed; tm_gvs3
				}
				serial_write( TM_R30, payload, TEST_WRITE );

				///////////////////////////////////////////
				//	                         H H H
				//	                         A B C  R
				//	                       E |L|L|L S
				//                         N |A|B|C T
				dpinforce("ParallelPins", "- ------ -", DIG_HI, DIG_LO, MS_ALL );	// tristate reset
			}

			if( tst_cnt >7 && tst_cnt < 11 )
			{

				///////////////////////////////////////////
				//					   S S
				//                     C D
				//                     K O	      
				//	                  S|S|     
				//	                  T|D|     
				//                    R|I|     
				dpinforce("SPIPins", "----", DIG_HI, DIG_LO, MS_ALL );	// tristate

			}

			if( tst_cnt == 8 || tst_cnt == 10)	//STR & SDI
			{
				cbitopen( C1_APU_to_STR_SDI_SCK_or_CS1M_CS2M_CP2 );
			}
			else if ( tst_cnt == 9 ) //SCK
			{
				cbitopen( C1_APU_to_STR_SDI_SCK_or_CS1M_CS2M_CP2 );
			}

			lwait(3 MS );

			mcuconnect	( MCU_CH0, "GROUP%d GROUP%d", apu_number[tst_cnt], QMS0_GP );

			apu12set(apu_number[tst_cnt], APU12_FVAWG, LOGIC_THRESH_Data[0], APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
			apu12awgselect( apu_number[tst_cnt], awg_pattern[cas % 2] );

			//if( tst_cnt == 0 )	//only need to do this once...
				namearray		( awg_pattern[cas % 2], NAMEARRAY_APU12AWG, apu_number[tst_cnt], 1 );
			
			mcurun		( LOGIC_THRESH_SEQ ,MCU_NODIGITAL );
			namearray	( LOGIC_THRESH_CAPT, NAMEARRAY_QMS_DSP, QMS0_GP, 1 );				
			
			if (which_plots[V_IN_PLOTS])
			{
				dsp_dsptohost(LOGIC_THRESH_CAPT, LOGIC_THRESH_CAPT, 1, LOGIC_THRESH_PTS );
				
				plotoverlaytitles(  title[tst_cnt], "Time" );

				plotoverlay( LOGIC_THRESH_CAPT, ADD_OVERLAY );
				plotoverlay( awg_pattern[cas % 2], SHOW_OVERLAY );
			}// end if (which_plots[V_IN_PLOTS])
			
			dspwhereat		(LOGIC_THRESH_CAPT, 1, LOGIC_THRESH_PTS/2, 1.5);
			groupgetresults	(Rise_Thrsh, NUM_SITES);

			//////////////////// Rise_Thrsh //////////////
			FOR_EACH_SITE(site)
			{	
				if(Rise_Thrsh[site].value < 2 || Rise_Thrsh[site].value > LOGIC_THRESH_PTS/2)
					Rise_Thrsh[site].value = 1;

				accum[site].start = (int)Rise_Thrsh[site].value;
				accum[site].stop  = accum[site].start;
			}

			groupsetaccumulator(accum, NUM_SITES);
			average(awg_pattern[cas % 2],USE_ACCUM, USE_ACCUM);
			groupgetresults(Rise_Thrsh, NUM_SITES);
			
			if( cas == A891991_3_JP || cas == A891991_3_EV )
			{
				msLogResultAll(DSIndex++, Rise_Thrsh );
				SetSubTestNumber(SubTestNmbr[++DSIndex]);	//skip 5V test
			}
			else
			{
				SetSubTestNumber(SubTestNmbr[++DSIndex]);	//skip 3.3V test
				msLogResultAll(DSIndex++, Rise_Thrsh );
			}

			if(fastBin()) return( msSiteStat( MS_ALL ) );

			//////////////////// Fall_Thrsh //////////////

			dspwhereat		(LOGIC_THRESH_CAPT, LOGIC_THRESH_PTS/2, LOGIC_THRESH_PTS, 1.5);
			groupgetresults	(Fall_Thrsh, NUM_SITES);

			FOR_EACH_SITE(site)
			{	
				if( Fall_Thrsh[site].value < LOGIC_THRESH_PTS/2 || Fall_Thrsh[site].value > LOGIC_THRESH_PTS)
						Fall_Thrsh[site].value = 1;

				accum[site].start = (int)Fall_Thrsh[site].value;
				accum[site].stop  = accum[site].start;

			}

			groupsetaccumulator(accum, NUM_SITES);
			average(awg_pattern[cas % 2],USE_ACCUM, USE_ACCUM);
			groupgetresults(Fall_Thrsh, NUM_SITES);

			if( cas == A891991_3_JP || cas == A891991_3_EV )
			{
				msLogResultAll(DSIndex++, Fall_Thrsh );
				SetSubTestNumber(SubTestNmbr[++DSIndex]);	//skip 5V test
			}
			else
			{
				SetSubTestNumber(SubTestNmbr[++DSIndex]);	//skip 3.3V test
				msLogResultAll(DSIndex++, Fall_Thrsh );
			}
			if(fastBin()) return( msSiteStat( MS_ALL ) );

			FOR_EACH_SITE(site)
			{
				Hyst[site] = 1e3*(Rise_Thrsh[site].value - Fall_Thrsh[site].value);
			}

			if( cas == A891991_3_JP || cas == A891991_3_EV )
			{
				msScaleDataAll( 100.0/3.3, Rise_Thrsh, NUM_SITES );
				msScaleDataAll( 100.0/3.3, Fall_Thrsh, NUM_SITES );
			}
			else
			{
				msScaleDataAll( 100.0/5.0, Rise_Thrsh, NUM_SITES );
				msScaleDataAll( 100.0/5.0, Fall_Thrsh, NUM_SITES );
			}
			
			msLogResultAll(DSIndex++, Rise_Thrsh );
			msLogResultAll(DSIndex++, Fall_Thrsh );

			///////////////////// Hysteresis //////////////////

			FOR_EACH_SITE(site)
			{
				msLogResult(site, DSIndex, Hyst[site]);
			}
			DSIndex++;
			SetSubTestNumber( SubTestNmbr[DSIndex] );
			if(fastBin()) return( msSiteStat( MS_ALL ) );
		}

		
		if( tst_cnt < 8 || tst_cnt==11 )	//OV Warn Thresholds on highV pins
		{
			//Order for testing...
			//APU0_RESET_CS1O_GP
			//APU1_EN_CS2O_GP	
			//APU2_GHA_HA_GP		
			//APU3_GLA_LA_GP		
			//APU4_GHB_HB_GP		
			//APU5_GLB_LB_GP		
			//APU6_GHC_HC_GP		
			//APU7_GLC_LC_GP
			//APU9_DIAG_CS1P_GP

			FOR_EACH_SITE( site )
			{
				payload[site] = SDO_EN | MUX_ON_SDO | test_mode_OV[tst_cnt];
			}
			serial_write( TM_R0, payload, TEST_WRITE );

			if( tst_cnt != 11 )
			{
				apu12set(apu_number[tst_cnt], APU12_FVAWG, LOGIC_THRESH_WARN_Data[0], APU12_30V, APU12_10MA);
				apu12awgselect( apu_number[tst_cnt], LOGIC_THRESH_WARN );
			}
			else	//workaround to reset DIAG at HOT
			{
				///////////////////////////////////////////
				//	                         H H H
				//	                         A B C  R
				//	                       E |L|L|L S
				//                         N |A|B|C T
				dpinforce("ParallelPins", "- ------ 0", DIG_HI, DIG_LO, MS_ALL );	// Wake 

				sp100setcapload( SPU3_UP4_VBB_S1_GP, SP_FV, 0.0, SP_100V, SP_100MA, 2 );

				
				//sp100set( SPU3_UP4_VBB_S1_GP, SP_FV, vbb, SP_100V, SP_100MA );//orig

				sp100setcapload( SPU3_UP4_VBB_S1_GP, SP_FV, vbb, SP_100V, SP_100MA, 10 ); //coach improve 80.101       4.500      V      6.600      8.900 FAIL  Input_Logic_VWarn_DIAG_Rise

				///////////////////////////////////////////
				//	                         H H H
				//	                         A B C  R
				//	                       E |L|L|L S
				//                         N |A|B|C T
				dpinforce("ParallelPins", "- ------ 1", DIG_HI, DIG_LO, MS_ALL );	// Wake 

				lwait(3 MS );
				
				mask_all_faults();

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
					payload[site] = SDO_EN | MUX_ON_SDO | test_mode_OV[tst_cnt];
				}
				serial_write( TM_R0, payload, TEST_WRITE );

				mcuconnect	( MCU_CH0, "GROUP%d GROUP%d", apu_number[tst_cnt], QMS0_GP );

				//apu12set(apu_number[tst_cnt], APU12_FVAWG, LOGIC_THRESH_WARN_DIAG_Data[0], APU12_30V, APU12_1MA, APU12_PIN_TO_VI );
				//apu12awgselect( apu_number[tst_cnt], LOGIC_THRESH_WARN_DIAG );
				
				apu12set(apu_number[tst_cnt], APU12_FVAWG, LOGIC_THRESH_WARN_Data[0], APU12_30V, APU12_10MA);
				apu12awgselect( apu_number[tst_cnt], LOGIC_THRESH_WARN );

			}

			//if( tst_cnt == 0 )	//only need to do this once...
				namearray		( LOGIC_THRESH_WARN, NAMEARRAY_APU12AWG, apu_number[tst_cnt], 1 );
			//else if ( tst_cnt == 11 )
			//	namearray		( LOGIC_THRESH_WARN_DIAG, NAMEARRAY_APU12AWG, apu_number[tst_cnt], 1 );
					

			mcurun		( LOGIC_THRESH_WARN_SEQ ,MCU_NODIGITAL );
			namearray	( LOGIC_THRESH_WARN_CAPT, NAMEARRAY_QMS_DSP, QMS0_GP, 1 );				
		
			if (which_plots[V_IN_PLOTS])
			//if ( tst_cnt == 11 ) 
			{			
				dsp_dsptohost(LOGIC_THRESH_WARN_CAPT, LOGIC_THRESH_WARN_CAPT, 1, LOGIC_THRESH_WARN_PTS );
				
				plotoverlaytitles(  title_warn[tst_cnt], "Time" );

				plotoverlay( LOGIC_THRESH_WARN_CAPT, ADD_OVERLAY );
				//if( tst_cnt != 11 )
					plotoverlay( LOGIC_THRESH_WARN, SHOW_OVERLAY );
				//else
				//	plotoverlay( LOGIC_THRESH_WARN_DIAG, SHOW_OVERLAY );
			}// end if (which_plots[V_IN_PLOTS])
		
			dspwhereat		(LOGIC_THRESH_WARN_CAPT, 1, LOGIC_THRESH_WARN_PTS, 1.5);
			groupgetresults	(Rise_Thrsh, NUM_SITES);

			//////////////////// Rise_Thrsh //////////////
			FOR_EACH_SITE(site)
			{	
				if(Rise_Thrsh[site].value < 2 || Rise_Thrsh[site].value > LOGIC_THRESH_WARN_PTS)
					Rise_Thrsh[site].value = 1;

				accum[site].start = (int)Rise_Thrsh[site].value;
				accum[site].stop  = accum[site].start;
			}

			groupsetaccumulator(accum, NUM_SITES);
			//if( tst_cnt != 11 )
				average(LOGIC_THRESH_WARN,USE_ACCUM, USE_ACCUM);
			//else
			//	average(LOGIC_THRESH_WARN_DIAG,USE_ACCUM, USE_ACCUM);
			groupgetresults(Rise_Thrsh, NUM_SITES);
			msLogResultAll(DSIndex++, Rise_Thrsh );
			if(fastBin()) return( msSiteStat( MS_ALL ) );

			////////////////////// Fall_Thrsh //////////////

			//dspwhereat		(LOGIC_THRESH_WARN_CAPT, LOGIC_THRESH_WARN_PTS/2, LOGIC_THRESH_WARN_PTS, 1.5);
			//groupgetresults	(Fall_Thrsh, NUM_SITES);

			//FOR_EACH_SITE(site)
			//{	
			//	if( Fall_Thrsh[site].value < LOGIC_THRESH_WARN_PTS/2 || Fall_Thrsh[site].value > LOGIC_THRESH_WARN_PTS)
			//			Fall_Thrsh[site].value = AWG_STEP_IN_V/2;

			//	accum[site].start = (int)Fall_Thrsh[site].value;
			//	accum[site].stop  = accum[site].start;

			//}

			//groupsetaccumulator(accum, NUM_SITES);
			////if( tst_cnt != 11 )
			//	average(LOGIC_THRESH_WARN,USE_ACCUM, USE_ACCUM);
			////else
			////	average(LOGIC_THRESH_WARN_DIAG,USE_ACCUM, USE_ACCUM);
			//groupgetresults(Fall_Thrsh, NUM_SITES);
			//msLogResultAll(DSIndex++, Fall_Thrsh );
			//if(fastBin()) return( msSiteStat( MS_ALL ) );

			/////////////////////// Hysteresis //////////////////

			//FOR_EACH_SITE(site)
			//{
			//	Hyst[site] = 1e3*(Rise_Thrsh[site].value - Fall_Thrsh[site].value);
			//	msLogResult(site, DSIndex, Hyst[site]);
			//}
			//DSIndex++;
			DSIndex+=2;
			SetSubTestNumber( SubTestNmbr[DSIndex] );
			if(fastBin()) return( msSiteStat( MS_ALL ) );

			//if( tst_cnt != 11 )
				apu12set(apu_number[tst_cnt], APU12_FV, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
			//else
			//	apu12set(apu_number[tst_cnt], APU12_FV, 0.0, APU12_30V, APU12_1MA, APU12_PIN_TO_VI );

		}

		apu12set(apu_number[tst_cnt], APU12_OFF, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
		
		if( tst_cnt == 0 )
		{
			///////////////////////////////////////////
			//	                         H H H
			//	                         A B C  R
			//	                       E |L|L|L S
			//                         N |A|B|C T
			dpinforce("ParallelPins", "- ------ 1", DIG_HI, DIG_LO, MS_ALL );
			lwait(3 MS );
		}

		if( tst_cnt == 8 || tst_cnt == 10)	//STR & SDI
		{
			cbitclose( C1_APU_to_STR_SDI_SCK_or_CS1M_CS2M_CP2 );
			lwait(3 MS );
		}
		else if ( tst_cnt == 9 ) //SCK
		{
			cbitclose( C1_APU_to_STR_SDI_SCK_or_CS1M_CS2M_CP2 );
			lwait(3 MS );
		}

		mcuconnect	( MCU_CHLOFF, "GROUP%d GROUP%d", apu_number[tst_cnt], QMS0_GP );

	}
	
 
	cbitclose( C1_APU_to_STR_SDI_SCK_or_CS1M_CS2M_CP2 );

	cbitclose(	C4_APU_to_SDO_or_CS3P,
				C47_APU_to_SCK_or_CP2,
				C0_APU_to_DIAG_or_CS1P );		// disconnect APUs to SPI

	lwait(3 MS);
	
	vbb = VBB_NOM;
	sp100setcapload( SPU3_UP4_VBB_S1_GP, SP_FV, vbb, SP_100V, SP_100MA, 2 );
	
	////////////////////////////////////////////////
	///////// Lss Threshold Testing /////////////
	////////////////////////////////////////////////
	apu12set(APU_LSSX_GP, APU12_FV, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	lwait(1 MS );
	cbitopen( C58_LSSx_to_PGND );
	lwait(3 MS );

	for(tst_cnt = 0; tst_cnt < 3; tst_cnt++)	//A, B, C
	{
		FOR_EACH_SITE( site )
		{
			payload[site] = SDO_EN | MUX_ON_SDO | test_mode_LSS[tst_cnt];
		}
		serial_write( TM_R0, payload, TEST_WRITE );

		mcuconnect	( MCU_CH0, "GROUP%d GROUP%d", QMS0_GP, apu_LSSx[tst_cnt]);

		///////////////////////////////////////////
		//	                         H H H
		//	                         A B C  R
		//	                       E |L|L|L S
		//                         N |A|B|C T
		dpinforce("ParallelPins", "1 ------ 1", DIG_HI, DIG_LO, MS_ALL );

		apu12set(apu_LSSx[tst_cnt], APU12_FV, 4.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
		apu12mi( apu_LSSx[tst_cnt], APU12_MI_1X, 21, 10 );
		groupgetresults( Rise_Thrsh, NUM_SITES );	//verification current
		msScaleDataAll(1E3, Rise_Thrsh, NUM_SITES);
		msLogResultAll(DSIndex++, Rise_Thrsh, NUM_SITES);
		if(fastBin()) return( msSiteStat( MS_ALL ) );

		apu12set(apu_LSSx[tst_cnt], APU12_FVAWG, LSS_OPEN_Data[0], APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
		apu12awgselect( apu_LSSx[tst_cnt], LSS_OPEN );	

		if(tst_cnt==0)
			namearray( LSS_OPEN, NAMEARRAY_APU12AWG, apu_LSSx[tst_cnt], 1 );
		
		mcurun		( LSS_OPEN_SEQ ,MCU_NODIGITAL,1);
		
		namearray	( LSS_OPEN_CAPT, NAMEARRAY_QMS_DSP, QMS0_GP, 1 );		
		
		if (which_plots[V_IN_PLOTS])
		{
			dsp_dsptohost(LSS_OPEN_CAPT, LSS_OPEN_CAPT, 1, LSS_OPEN_PTS );
			plotoverlaytitles(  title_LSS[tst_cnt], "Time" );
			plotoverlay( LSS_OPEN_CAPT, ADD_OVERLAY );
			plotoverlay( LSS_OPEN, SHOW_OVERLAY );
		}// end if (which_plots[V_IN_PLOTS])

		//////////////////// LSS_Rise_Thrsh ///////////////////
		dspwhereat		(LSS_OPEN_CAPT, 1, LSS_OPEN_PTS/2, 1.5);
		groupgetresults	(Rise_Thrsh, NUM_SITES);
		FOR_EACH_SITE(site)
		{	
			if(Rise_Thrsh[site].value < 2 || Rise_Thrsh[site].value > LSS_OPEN_PTS/2)
				Rise_Thrsh[site].value = 1;

			accum[site].start = (int)Rise_Thrsh[site].value;
			accum[site].stop  = accum[site].start;
		}

		groupsetaccumulator(accum, NUM_SITES);
		average(LSS_OPEN,USE_ACCUM, USE_ACCUM);
		groupgetresults(Rise_Thrsh, NUM_SITES);
		msLogResultAll(DSIndex++, Rise_Thrsh, NUM_SITES);
		if(fastBin()) return( msSiteStat( MS_ALL ) );


		///////////////////// Fall_Thrsh ///////////////////
		dspwhereat		(LSS_OPEN_CAPT, LSS_OPEN_PTS/2, LSS_OPEN_PTS, 1.5);
		groupgetresults	(Fall_Thrsh, NUM_SITES);
		FOR_EACH_SITE(site)
		{	
			if(Fall_Thrsh[site].value < LSS_OPEN_PTS/2 || Fall_Thrsh[site].value > LSS_OPEN_PTS)
				Fall_Thrsh[site].value = LSS_OPEN_PTS/2;

			accum[site].start = (int)Fall_Thrsh[site].value;
			accum[site].stop  = accum[site].start;

		}

		groupsetaccumulator(accum, NUM_SITES);
		average(LSS_OPEN,USE_ACCUM, USE_ACCUM);
		groupgetresults(Fall_Thrsh, NUM_SITES);
		msLogResultAll(DSIndex++, Fall_Thrsh, NUM_SITES);
		if(fastBin()) return( msSiteStat( MS_ALL ) );

		///////////////LSSA_Hysteresis /////////////////
		FOR_EACH_SITE(site)
		{
			Hyst[site] = 1e3*(Rise_Thrsh[site].value - Fall_Thrsh[site].value);
			msLogResult(site, DSIndex, Hyst[site]);
		}
		DSIndex++;
		if(fastBin()) return( msSiteStat( MS_ALL ) );

		mcuconnect	( MCU_CHLOFF, "GROUP%d GROUP%d", QMS0_GP, apu_LSSx[tst_cnt]);
		apu12set(apu_LSSx[tst_cnt], APU12_FV, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );

	}
	apu12set(APU_LSSX_GP, APU12_FV, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	lwait(1 MS );
	cbitclose( C58_LSSx_to_PGND );
	lwait(3 MS );
	apu12set(APU_LSSX_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );

	/////////////////////////////////////////////////////////////////////////////////////////////
	// Reset LV Threshold
	/////////////////////////////////////////////////////////////////////////////////////////////

	if( temperature == HOT )
	{
		logic_lvl_awg = LOGIC_THRESH_LV_HOT;
		logic_lvl_data = LOGIC_THRESH_LV_HOT_Data;
		logic_lvl_seq = LOGIC_LV_HOT_SEQ;
		size = (sizeof(LOGIC_THRESH_LV_HOT_Data)/sizeof(double));
	}
	else if( temperature == ROOM )
	{
		logic_lvl_awg = LOGIC_THRESH_LV;
		logic_lvl_data = LOGIC_THRESH_LV_Data;
		logic_lvl_seq = LOGIC_LV_SEQ;
		size = (sizeof(LOGIC_THRESH_LV_Data)/sizeof(double));
	}
	else if( temperature == COLD )
	{
		logic_lvl_awg = LOGIC_THRESH_LV_COLD;
		logic_lvl_data = LOGIC_THRESH_LV_COLD_Data;
		logic_lvl_seq = LOGIC_LV_COLD_SEQ;
		size = (sizeof(LOGIC_THRESH_LV_COLD_Data)/sizeof(double));
	}

	cbitopen( C7_2p2UF_to_BLEEDER_or_VBB );
	lwait(3 MS);
	mcuconnect	( MCU_CH0, "GROUP%d GROUP%d", APU0_RESET_CS1O_GP, SPU3_UP4_VBB_S1_GP );

	sp100set( SPU3_UP4_VBB_S1_GP, SP_FV, vbb, SP_100V, SP_10MA );
	sp100adcmode( SPU3_UP4_VBB_S1_GP , SP_MV_OFF, SP_MI_1X, 1 );
	dspmode( SPU3_UP4_VBB_S1_GP, DSP_SP100, SP100_ION );
	//apu12set(APU15_VREG_CP1_GP,  APU12_OFF, vreg, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );

	///////////////////////////////////////////
	//	                         H H H
	//	                         A B C  R
	//	                       E |L|L|L S
	//                         N |A|B|C T
	dpinforce("ParallelPins", "- ------ -", DIG_HI, DIG_LO, MS_ALL );	// tristate reset
	lwait(3 MS);

	apu12set(APU0_RESET_CS1O_GP, APU12_FVAWG, logic_lvl_data[0], APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	apu12awgselect( APU0_RESET_CS1O_GP, logic_lvl_awg );

	lwait(7 MS );
	
	namearray		( logic_lvl_awg, NAMEARRAY_APU12AWG, APU0_RESET_CS1O_GP, 1 );
			
	mcurun		( logic_lvl_seq ,MCU_NODIGITAL );
	namearray	( "ResetLV_Capt", NAMEARRAY_SP100_IADC_DSP, SPU3_UP4_VBB_S1_GP, 1 );				


	if (which_plots[V_IN_PLOTS])  
	{
		dsp_dsptohost("ResetLV_Capt", "ResetLV_Capt", 1, size );
		
		plotoverlaytitles(  "Reset LV Threshold", "Time" );

		plotoverlay( "ResetLV_Capt", ADD_OVERLAY );
		plotoverlay( logic_lvl_awg, SHOW_OVERLAY );
	}// end if (which_plots[V_IN_PLOTS])
	
	if ( temperature == HOT) dspwhereat		("ResetLV_Capt", 1, size/2, 5);			//Coach 06/04/18 Improve Resetn_Sleep_Threshold_Rise
	else dspwhereat		("ResetLV_Capt", 1, size/2, 5.5);		//original
	
	
	groupgetresults	(Rise_Thrsh, NUM_SITES);

	//////////////////// Rise_Thrsh //////////////
	FOR_EACH_SITE(site)
	{	
		if(Rise_Thrsh[site].value < 2 || Rise_Thrsh[site].value > (size/2))
			Rise_Thrsh[site].value = 2;

		accum[site].start = (int)Rise_Thrsh[site].value-1;
		accum[site].stop  = accum[site].start;
	}

	groupsetaccumulator(accum, NUM_SITES);
	average(logic_lvl_awg,USE_ACCUM, USE_ACCUM);
	groupgetresults(Rise_Thrsh, NUM_SITES);
	msLogResultAll(DSIndex++, Rise_Thrsh );
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	sp100adcmode( SPU3_UP4_VBB_S1_GP , SP_MV_OFF, SP_MI_OFF, 1 );
	dspmode( SPU3_UP4_VBB_S1_GP, DSP_SP100, SP100_OFF );

	//////////////////// Fall_Thrsh //////////////

	if ( temperature == HOT) dspwhereat		("ResetLV_Capt", (size/2), size, 5);
	if ( temperature == COLD) dspwhereat		("ResetLV_Capt", (size/2+10), size, 5);
	else dspwhereat		("ResetLV_Capt", (size/2), size, 10);
	groupgetresults	(Fall_Thrsh, NUM_SITES);

	FOR_EACH_SITE(site)
	{	
		if( Fall_Thrsh[site].value < (size/2+1) || Fall_Thrsh[site].value > size)
				Fall_Thrsh[site].value = AWG_STEP_IN_V/2;

		accum[site].start = (int)Fall_Thrsh[site].value-1;
		accum[site].stop  = accum[site].start;

	}

	groupsetaccumulator(accum, NUM_SITES);
	average(logic_lvl_awg,USE_ACCUM, USE_ACCUM);
	groupgetresults(Fall_Thrsh, NUM_SITES);
	msLogResultAll(DSIndex++, Fall_Thrsh );
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	///////////////////// Hysteresis //////////////////

	FOR_EACH_SITE(site)
	{
		Hyst[site] = 1e3*(Rise_Thrsh[site].value - Fall_Thrsh[site].value);
		msLogResult(site, DSIndex, Hyst[site]);
	}
	DSIndex++;
	SetSubTestNumber( SubTestNmbr[DSIndex] );
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	mcuconnect	( MCU_CHLOFF, "GROUP%d GROUP%d", APU0_RESET_CS1O_GP, SPU3_UP4_VBB_S1_GP );
	apu12set(APU0_RESET_CS1O_GP, APU12_OFF, logic_lvl_data[0], APU12_10V, APU12_1MA, APU12_PIN_TO_VI );

	////////////////////////////////////////////////////
	//Resetn OV
	////////////////////////////////////////////////////
	mcuconnect	( MCU_CH0, "GROUP%d GROUP%d", APU0_RESET_CS1O_GP, QMS0_GP );

	sp100set( SPU3_UP4_VBB_S1_GP, SP_FV, vbb, SP_100V, SP_100MA );
	//apu12set(APU15_VREG_CP1_GP,  APU12_FV, vreg, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );

	///////////////////////////////////////////
	//	                         H H H
	//	                         A B C  R
	//	                       E |L|L|L S
	//                         N |A|B|C T
	dpinforce("ParallelPins", "- ------ 1", 5.0, DIG_LO, MS_ALL );	// Wake 

	lwait(3 MS );

	FOR_EACH_SITE( site )
	{
		payload[site] = VRG_8V | VPT_PHASE_DEFAULT /*| VIO_setting*/;	//set VIO to CAS level
	}
	serial_write( CONFIG_6, payload, CUSTOMER_WRITE );

	mask_all_faults();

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
		payload[site] = SDO_EN | MUX_ON_SDO | MUX_RESETN_OV;
	}
	serial_write( TM_R0, payload, TEST_WRITE );


	FOR_EACH_SITE( site )
	{
		payload[site] = tm_forceon;
	}
	serial_write( TM_R26, payload, TEST_WRITE );


	FOR_EACH_SITE( site )
	{
		payload[site] = 0x0000; // DISABLE_SLEEP removed; tm_gvs3
	}
	serial_write( TM_R30, payload, TEST_WRITE );

	///////////////////////////////////////////
	//	                         H H H
	//	                         A B C  R
	//	                       E |L|L|L S
	//                         N |A|B|C T
	dpinforce("ParallelPins", "- ------ -", DIG_HI, DIG_LO, MS_ALL );	// tristate reset

	apu12set(APU0_RESET_CS1O_GP, APU12_FVAWG, LOGIC_THRESH_WARN_Data[0], APU12_30V, APU12_10MA);
	apu12awgselect( APU0_RESET_CS1O_GP, LOGIC_THRESH_WARN );

	namearray		( LOGIC_THRESH_WARN, NAMEARRAY_APU12AWG, APU0_RESET_CS1O_GP, 1 );
	//else if ( tst_cnt == 11 )
	//	namearray		( LOGIC_THRESH_WARN_DIAG, NAMEARRAY_APU12AWG, apu_number[tst_cnt], 1 );
			

	mcurun		( LOGIC_THRESH_WARN_SEQ ,MCU_NODIGITAL );
	namearray	( LOGIC_THRESH_WARN_CAPT, NAMEARRAY_QMS_DSP, QMS0_GP, 1 );				

	if (which_plots[V_IN_PLOTS])
	//if ( tst_cnt == 11 ) 
	{			
		dsp_dsptohost(LOGIC_THRESH_WARN_CAPT, LOGIC_THRESH_WARN_CAPT, 1, LOGIC_THRESH_WARN_PTS );
		
		plotoverlaytitles(  "RESETn OVI Threshold", "Time" );

		plotoverlay( LOGIC_THRESH_WARN_CAPT, ADD_OVERLAY );
		//if( tst_cnt != 11 )
			plotoverlay( LOGIC_THRESH_WARN, SHOW_OVERLAY );
		//else
		//	plotoverlay( LOGIC_THRESH_WARN_DIAG, SHOW_OVERLAY );
	}// end if (which_plots[V_IN_PLOTS])

	dspwhereat		(LOGIC_THRESH_WARN_CAPT, 1, LOGIC_THRESH_WARN_PTS, 1.5);
	groupgetresults	(Rise_Thrsh, NUM_SITES);

	//////////////////// Rise_Thrsh //////////////
	FOR_EACH_SITE(site)
	{	
		if(Rise_Thrsh[site].value < 2 || Rise_Thrsh[site].value > LOGIC_THRESH_WARN_PTS)
			Rise_Thrsh[site].value = 1;

		accum[site].start = (int)Rise_Thrsh[site].value;
		accum[site].stop  = accum[site].start;
	}

	groupsetaccumulator(accum, NUM_SITES);
	//if( tst_cnt != 11 )
		average(LOGIC_THRESH_WARN,USE_ACCUM, USE_ACCUM);
	//else
	//	average(LOGIC_THRESH_WARN_DIAG,USE_ACCUM, USE_ACCUM);
	groupgetresults(Rise_Thrsh, NUM_SITES);
	msLogResultAll(DSIndex++, Rise_Thrsh );
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	apu12set(APU0_RESET_CS1O_GP, APU12_FV, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	apu12set(APU0_RESET_CS1O_GP, APU12_OFF, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	lwait(1 MS );

	mcuconnect	( MCU_CHLOFF, "GROUP%d GROUP%d", APU0_RESET_CS1O_GP, QMS0_GP );


// cleanup

	qmsset		( QMS0_GP, QMS_OFF, QMS_400KHZ );
	qmsadcmode	( QMS0_GP, QMS_ADC_OFF );

	dpinforce("DP15_CSAMP_SDO2", "0", 2.5, 0.0, MS_ALL );
	
	///////////////////////////////////////////
	//	                         H H H
	//	                         A B C  R
	//	                       E |L|L|L S
	//                         N |A|B|C T
	dpinforce("ParallelPins", "- ------ -", DIG_HI, DIG_LO, MS_ALL );	

	cbitclose( C1_APU_to_STR_SDI_SCK_or_CS1M_CS2M_CP2 );

	cbitclose(	C4_APU_to_SDO_or_CS3P,
				C47_APU_to_SCK_or_CP2,
				C10_CSxM_to_AGND_or_APU);	
	lwait(3 MS);

	vbb = 0.0;
	sp100set( SPU3_UP4_VBB_S1_GP, SP_FV, vbb, SP_100V, SP_100MA );
	//apu12set(APU15_VREG_CP1_GP,  APU12_OFF, vreg, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );
	lwait(2 MS );

	cbitopen(	C7_2p2UF_to_BLEEDER_or_VBB,
				C11_2p2UF_to_BLEEDER_or_VREG);
	
	lwait(3 MS );
	vbb = VBB_HI;
	sp100set( SPU3_UP4_VBB_S1_GP, SP_FV, vbb, SP_100V, SP_100MA );

	CPP_TT_LOGGING_v2(1, 0, _DSIndex, testName); //stop TestTime Logging
	delete[] testName; testName = NULL; // Good practice to prevent dangling pointers.

	return( msSiteStat( MS_ALL ) );

} // END_ETS_PRGFLOW_FUNC


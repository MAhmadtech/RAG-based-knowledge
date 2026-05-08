#include	"includes.h"

// Test Function: STB_STG
ETS_PRGFLOW_FUNC STB_STG( int DSIndex, LPCTSTR TestLabel )
{
	int _DSIndex = DSIndex;
	char* testName = ConvertTestLabeltoChar(TestLabel);
   
	//////////////////////////////////////
    // Update test numbering information
	SetTestNumber( TestNmbr[DSIndex] );
    SetSubTestNumber( SubTestNmbr[DSIndex] );

	if (0)        //GetUserSwitch(GP5) )
	{
		lwait(1000 MS);
	}

	if( location == PROBETEST  && probe_pass == POSTBAKE )
		return( msSiteStat( MS_ALL ) );

	if( location == PACKAGETEST && temperature == ROOM && limits == FT_LIMITS && !force_trim_pass )
		return		( msSiteStat( MS_ALL ) );


	if( stop_on_break )
		lwait(1 );
	CPP_TT_LOGGING_v2(1, 1, _DSIndex,testName); //start TestTime Logging

	double	reading	= 0.0,
			vbb		= VBB_MIN,
			vrg		= 14.0,
			level	= 14/4,
			target,
			vbrg,
			max_vbrg	= 55.0,
			vboost		= 12.0,
			vdrain		= 16.0,
			vreg		= 12.0,
			Hyst[NUM_SITES],
			//first_last_time[NUM_SITES],
			vbb_levels[] = { 8.9, 8.5, 8.0, 7.5, 7.0, 6.5, 6.0, 5.5, 5.0, 4.5 },
			diag_DC[NUM_SITES],
			vambient_diag[] = { 1221.285, 1221.285, 1221.285, 1221.285},
			v0C_diag[] = { 1310.146, 1310.146, 1310.146, 1310.146 };

	int		step		= 1,
			temp_gap,
			vcm,
			phase,
			site,
			VT_setting,
			//VPT_setting,
			dss_divider,
			vbb_step,
			size, 
			i,
			faults[NUM_SITES];
			//polarity,
			//idx,
			//first_idx,
			//last_idx,
			//vbb_level,
			//polarity_nontest;

	char	*ph[] = {"A","B","C"},
			*stg_threshold_awg_name[] = 
			{	PHASE_STG_AWG_0V,
				PHASE_STG_AWG_N1V,
				PHASE_STG_AWG_N1P2V,
				PHASE_STG_AWG_N2p5V,
				PHASE_STG_AWG_N3V
			},
			*stb_threshold_awg_name[] = 
			{	PHASE_STB_AWG_0V,
				PHASE_STB_AWG_1V,
				PHASE_STB_AWG_1P2V,
				PHASE_STB_AWG_3V
			},
			awg_name[50],
			psq[10],
			*phase_xtalk_awg_name[] = 
			{   "PH_XT_8p9V_Rise",
				"PH_XT_8p9V_Fall",
				"PH_XT_8p5V_Rise",
				"PH_XT_8p5V_Fall",
				"PH_XT_8p0V_Rise",
				"PH_XT_8p0V_Fall",
				"PH_XT_7p5V_Rise",
				"PH_XT_7p5V_Fall",
				"PH_XT_7p0V_Rise",
				"PH_XT_7p0V_Fall",
				"PH_XT_6p5V_Rise",
				"PH_XT_6p5V_Fall",
				"PH_XT_6p0V_Rise",
				"PH_XT_6p0V_Fall",
				"PH_XT_5p5V_Rise",
				"PH_XT_5p5V_Fall",
				"PH_XT_5p0V_Rise",
				"PH_XT_5p0V_Fall",
				"PH_XT_4p5V_Rise",
				"PH_XT_4p5V_Fall"
			};

	int		num_fails;   

	//INT64  pArray[NUM_SITES][3][1000]; 

	//bool	first, last;
	
	PHASE_MONITOR_THRES_STRUCT	PhaseMonitorThres[NUM_SITES];
	
	ACCUMULATOR_STR accum[NUM_SITES],
					apu_force_val_ISU[NUM_SITES*3],
					apu_force_val_ISD[NUM_SITES*3];
	RESULTS_STR	index[NUM_SITES],
				stgthreshold[NUM_SITES],
				stbthreshold[NUM_SITES],
				risethreshold[NUM_SITES],
				fallthreshold[NUM_SITES], 
				//GHX_MI_pre[NUM_SITES*3],
				//GLX_MI_pre[NUM_SITES*3],
				//GHX_MI_post[NUM_SITES*3],
				//GLX_MI_post[NUM_SITES*3],
				Sx_current[NUM_SITES*3],
				diag_results_period[NUM_SITES],
				diag_results_pulse_width[NUM_SITES],
				Diag_temp_results[NUM_SITES],
				diag_temp_slope[NUM_SITES];
	RESULTS_STR results[NUM_SITES];

	DPIN_FAILSTR FailData[25];
	
	gprclosem (	GPM_MPU_to_GND_or_DIFF_GP );
	lwait(3 MS );
	gprclosek ( GPK_SPU2_to_GND_or_DIFF_GP );			// float SPU2 
	lwait(3 MS );
	cbitclose(	C40_DIAG_to_APU_QMS_or_DPIN,	//use DPIN for capture since there is no pullup
				C38_MPUHL_QMS_to_MTX );
	lwait(3 MS );
	cbitopen(	C57_Sx_to_PGND,
				C36_BUFFER_OUTPUT_MUX,
				31);
	lwait(3 MS );
	cbitclose(	C12_VBRG_to_VBB_or_MTX1	);
	lwait(3 MS );

	cbitclose( C11_2p2UF_to_BLEEDER_or_VREG );
	lwait(3 MS );

	maton(MTX_SPU0H_GP,MTX1_VBRG_GP, FALSE );				// VBRG is ref point for STG
	maton(MTX_SPU0H_GP,MTX3_MPU88A_L_DIF_HCM_GP, FALSE );	// LSSx via HCM is ref point for STB
	maton(MTX_SPU2L_GP,MTX3_MPU88A_L_DIF_HCM_GP, FALSE );
	maton(MTX_SPU2H_GP,MTX2_MPU88A_H_HCM_GP, FALSE );

	//apu12set(APU15_VREG_CP1_GP, APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );	//Orig
	apu12set(APU15_VREG_CP1_GP, APU12_FV, 13, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );	//Coach 05/17/18 Improve VBRG
	sp100setcapload(SPU3_UP4_VBB_S1_GP, SP_FV, 0.0, SP_100V, SP_100MA, 2 );
	lwait(1 MS );

	sp100set(SPU3_UP4_VBB_S1_GP, SP_OFF, 0.0, SP_100V, SP_500MA );

	cbitclose( C7_2p2UF_to_BLEEDER_or_VBB );
	lwait(3 MS );
	///////////////////////////////////////////
	//	                         H H H
	//	                         A B C  R
	//	                       E |L|L|L S
	//                         N |A|B|C T
	dpinforce("ParallelPins", "1 000000 1", DIG_HI, DIG_LO, MS_ALL );	// Wake 

	sp100set(SPU0_MTX_VBRG_UP1_CA_GP, SP_FV, vbb, SP_100V, SP_100MA);	// VBRG
	sp100set(SPU3_UP4_VBB_S1_GP, SP_FV, vbb, SP_30V, SP_10MA );
	//apu12set(APU15_VREG_CP1_GP, APU12_FV, vreg, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

	lwait(7 MS );
	///////////////////////////////////////////////////////////////////////////////
	// At each common mode voltage, test each phase Sx STG threshold, 3 vt settings
	///////////////////////////////////////////////////////////////////////////////
	dpinviset( DP0_DIAG , DPIN_LOAD, DIG_HI, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//this is a 2kOhm pullup to 3.3V

	hcmuxon( MPU_HCM3_GP, HCMxA_Relay, HCMUX_RESET_ON, HCMUX_WAIT_ON );	// SC spu2h
	sp100set(SPU2_MTX_VREG_UP3_CC_GP, SP_FVAWG, 0.0, SP_10V, SP_20MA );
	//sp100awgselect(SPU2_MTX_VREG_UP3_CC_GP, PHASE_STG_AWG_0V, 1, 0, AWG_STEP_STB_STG_SX , 0 );
	namearray( PHASE_STG_AWG_0V, NAMEARRAY_SP100_AWG, SPU2_MTX_VREG_UP3_CC_GP, 1 );
	
	for	(vcm = 0; vcm<3 ;vcm++)
	{
		switch (vcm)
		{
			////////////////////////////////////////////////////////
			// Set the common mode voltage
			case 0:	
					vbrg = 4.5;	
					vbb = 4.5;
					sp100setcapload(SPU0_MTX_VBRG_UP1_CA_GP, SP_FV, vbrg, SP_100V, SP_100MA, 2);
					sp100set(SPU3_UP4_VBB_S1_GP, SP_FV, vbb, SP_100V, SP_500MA );
					break;
			case 1:	
					vbrg = 5.5;	
					vbb = 5.5;
					sp100setcapload(SPU0_MTX_VBRG_UP1_CA_GP, SP_FV, vbrg, SP_100V, SP_100MA, 2);
					sp100set(SPU3_UP4_VBB_S1_GP, SP_FV, vbb, SP_100V, SP_500MA );
					break;
			case 2:	
					vbrg = 50.0;
					vbb = 50.0;
					sp100setcapload(SPU0_MTX_VBRG_UP1_CA_GP, SP_FV, vbrg, SP_100V, SP_100MA, 2);
					sp100set(SPU3_UP4_VBB_S1_GP, SP_FV, vbb, SP_100V, SP_500MA );
					break;
		}	// end switch(vcm)

		for	(phase = 0; phase<3 ;phase++)
		{

			/////////////////////////////////////////////
			//	                         H H H
			//	                         A B C  R
			//	                       E |L|L|L S
			//                         N |A|B|C T
			dpinforce("ParallelPins", "0 000000 0", DIG_HI, DIG_LO, MS_ALL );	// Sleep
			//sp100set(SPU3_UP4_VBB_S1_GP, SP_FV, 0.0, SP_100V, SP_100MA );
			lwait(1 MS );

			hcmuxoff( MPU_HCM3_GP, HCMUX_FS_ALL, HCMUX_WAIT_OFF );
			//sp100set(SPU3_UP4_VBB_S1_GP, SP_FV, vbb, SP_100V, SP_100MA );

			switch (phase)
			{
				case 0:
						hcmuxon( MPU_HCM3_GP, HCMxA_Relay, HCMUX_RESET_OFF, HCMUX_WAIT_ON );	// SA spu2h
						break; 
				case 1:		
						hcmuxon( MPU_HCM3_GP, HCMxB_Relay, HCMUX_RESET_OFF, HCMUX_WAIT_ON );	// SB spu2h
						break; 
				case 2:	
						hcmuxon( MPU_HCM3_GP, HCMxC_Relay, HCMUX_RESET_OFF, HCMUX_WAIT_ON );	// SC spu2h
						break; 
			}	// end switch(phase)

			lwait(1 MS );
			sp100set(SPU2_MTX_VREG_UP3_CC_GP, SP_FV, 0.0, SP_10V, SP_20MA );

			//////////////////////////////////////////
			//	                         H H H
			//	                         A B C  R
			//	                       E |L|L|L S
			//                         N |A|B|C T
			dpinforce("ParallelPins", "0 000000 1", DIG_HI, DIG_LO, MS_ALL );	// Wake 

			lwait(1 MS );

			mask_all_faults();

			switch (phase)
			{
				case 0:
						FOR_EACH_SITE( site )
						{
							payload[site] = 0x37A;	//Mask all Faults except VDS on GHA				
						}
						serial_write( MASK_1, payload, CUSTOMER_WRITE );
						lwait(500 );
						///////////////////////////////////////////
						//	                         H H H
						//	                         A B C  R
						//	                       E |L|L|L S
						//                         N |A|B|C T
						//dpinforce("ParallelPins", "1 100000 1", DIG_HI, DIG_LO, MS_ALL );	// Wake 
						break; 
				case 1:		
						FOR_EACH_SITE( site )
						{
							payload[site] = 0x36E;	//Mask all Faults except VDS on GHB				
						}
						serial_write( MASK_1, payload, CUSTOMER_WRITE );
						lwait(500);
						///////////////////////////////////////////
						//	                         H H H
						//	                         A B C  R
						//	                       E |L|L|L S
						//                         N |A|B|C T
						//dpinforce("ParallelPins", "1 001000 1", DIG_HI, DIG_LO, MS_ALL );	// Wake 
						break; 
				case 2:	
						FOR_EACH_SITE( site )
						{
							payload[site] = 0x33E;	//Mask all Faults except VDS on GHC				
						}
						serial_write( MASK_1, payload, CUSTOMER_WRITE );
						lwait(500 );
						///////////////////////////////////////////
						//	                         H H H
						//	                         A B C  R
						//	                       E |L|L|L S
						//                         N |A|B|C T
						//dpinforce("ParallelPins", "1 000010 1", DIG_HI, DIG_LO, MS_ALL );	// Wake 
						break; 
			}	// end switch(phase)

			for (VT_setting = 0; VT_setting<5; VT_setting++)
			{
				if( (vcm == 0 && (VT_setting == 0 || VT_setting == 3 )) || (vcm == 1 && VT_setting == 4) || (vcm == 2 && (VT_setting == 1 || VT_setting == 2 )) )
				{
				
					//////////////////////////////////////////
					//	                         H H H
					//	                         A B C  R
					//	                       E |L|L|L S
					//                         N |A|B|C T
					dpinforce("ParallelPins", "0 000000 1", DIG_HI, DIG_LO, MS_ALL );	// Wake 
					sp100set(SPU2_MTX_VREG_UP3_CC_GP, SP_FV, 0.0, SP_10V, SP_20MA );

					lwait(1 MS );
					Read_Serial( DIAG_1 );	//clear fault


					// Turn off Charge Pump to improve %R&R
					disable_TopOff_Charge_Pump();

					switch (phase)
					{
						case 0:

								///////////////////////////////////////////
								//	                         H H H
								//	                         A B C  R
								//	                       E |L|L|L S
								//                         N |A|B|C T
								dpinforce("ParallelPins", "1 100000 1", DIG_HI, DIG_LO, MS_ALL );	// Wake 
								break; 
						case 1:		
								///////////////////////////////////////////
								//	                         H H H
								//	                         A B C  R
								//	                       E |L|L|L S
								//                         N |A|B|C T
								dpinforce("ParallelPins", "1 001000 1", DIG_HI, DIG_LO, MS_ALL );	// Wake 
								break; 
						case 2:	
								///////////////////////////////////////////
								//	                         H H H
								//	                         A B C  R
								//	                       E |L|L|L S
								//                         N |A|B|C T
								dpinforce("ParallelPins", "1 000010 1", DIG_HI, DIG_LO, MS_ALL );	// Wake
								break; 
					}	// end switch(phase)

					switch (VT_setting)
					{
						case 0:			
							target = 400.0;//for aca and n=50mv
							FOR_EACH_SITE( site )
							{
								payload[site] = 0x10;			
							}
							serial_write( CONFIG_4, payload, CUSTOMER_WRITE );
							sp100set(SPU2_MTX_VREG_UP3_CC_GP, SP_FVAWG, PHASE_STG_AWG_0V_Data[0], SP_10V, SP_20MA );
							break; 
						case 1:		
							target = 1000.0;//for aca and n=50mv
							FOR_EACH_SITE( site )
							{
								payload[site] = 0x28;			
							}
							serial_write( CONFIG_4, payload, CUSTOMER_WRITE );
							sp100set(SPU2_MTX_VREG_UP3_CC_GP, SP_FVAWG, PHASE_STG_AWG_N1V_Data[0], SP_10V, SP_20MA );
							break; 
						case 2:		
							target = 1200.0;//for aca and n=50mv
							FOR_EACH_SITE( site )
							{
								payload[site] = 0x30;			
							}
							serial_write( CONFIG_4, payload, CUSTOMER_WRITE );
							sp100set(SPU2_MTX_VREG_UP3_CC_GP, SP_FVAWG, PHASE_STG_AWG_N1P2V_Data[0], SP_10V, SP_20MA );
							break; 
						case 3:		
							target = 2500.0;//for aca and n=50mv
							FOR_EACH_SITE( site )
							{
								payload[site] = 0x64;			
							}
							serial_write( CONFIG_4, payload, CUSTOMER_WRITE );
							sp100setcapload(SPU2_MTX_VREG_UP3_CC_GP, SP_FVAWG, PHASE_STG_AWG_N2p5V_Data[0], SP_10V, SP_20MA, 2 );
							break; 
						case 4:			
							target =3150.0;
							FOR_EACH_SITE( site )
							{
								payload[site] = 0x7E;			
							}
							serial_write( CONFIG_4, payload, CUSTOMER_WRITE );
							sp100setcapload(SPU2_MTX_VREG_UP3_CC_GP, SP_FVAWG, PHASE_STG_AWG_N3V_Data[0], SP_10V, SP_20MA, 2 );
							break; 
							
					}	// end switch(VT_setting)
			
					lwait(1 MS );
					
					sp100awgselect(SPU2_MTX_VREG_UP3_CC_GP, stg_threshold_awg_name[VT_setting] );
					namearray( stg_threshold_awg_name[VT_setting], NAMEARRAY_SP100_AWG, SPU2_MTX_VREG_UP3_CC_GP, 1 );

					if ( temperature == COLD )	//run slow at cold due to repeatability issues
					{
						mcumode( MCU_CH0, MCU_CLK, int(MASTER_CLOCK_FREQ_50MHZ / 20000), MCU_CLKA, MCU_TRIGNORMAL, 0.0 );
						dss_divider = (int)(MASTER_CLOCK_FREQ_50MHZ/(20000));	//to match the analog frequency
					}
					else
					{
						mcumode( MCU_CH0, MCU_CLK, int(MASTER_CLOCK_FREQ_50MHZ / 50000), MCU_CLKA, MCU_TRIGNORMAL, 0.0 );
						dss_divider = (int)(MASTER_CLOCK_FREQ_50MHZ/(50000));	//to match the analog frequency
					}

					mcuconnect	(MCU_CH0, "GROUP%d", SPU2_MTX_VREG_UP3_CC_GP);
					dpinperiod( dss_divider );
					lwait( 1 MS );
					mcurun	( STB_STG_SEQ ,"STG_STB",1);                   //response of fault STG on SA
	
					////////////////////////////////////////////////////////////
					//	Plot the results in RAIDE
					////////////////////////////////////////////////////////////
					/*if (which_plots[STG_STB_PLOTS])	need to convert DPIN data into array and create workarea to plot
					{
						//dsp_dsptohost(STG_Resp, STG_Resp, 1 , AWG_STEP_STB_STG_SX );
						sprintf				( buff, "STG Threshold %c level %d VBRG %dV", *ph[phase], VT_setting, int(vbrg));	
						plotoverlaytitles	( buff, "Time");
						plotoverlay			( stg_threshold_awg_name[VT_setting], ADD_OVERLAY);
						plotoverlay			( STG_Resp, SHOW_OVERLAY );
					}*/
					mcuconnect	(MCU_CHLOFF, "GROUP%d", SPU2_MTX_VREG_UP3_CC_GP);
					
					////////////////////////////////////////////////////////////
					//	Find trip point
					////////////////////////////////////////////////////////////
					
					FOR_EACH_SITE(site)
					{
						dpingetfaildata( DP0_DIAG, FailData, 1, site );

						if( FailData[0].fail_step > AWG_STEP_STB_STG_SX ||FailData[0].fail_step < 1 )	//data is always in position 0
						{
							accum[site].start = 1; 
							accum[site].stop = 1;
						}
						else
						{
							accum[site].start = FailData[0].fail_step;	//data is always in position 0
							accum[site].stop = FailData[0].fail_step;
						}
					}

					dss_divider = (int)(MASTER_CLOCK_FREQ_50MHZ/(FREQ_10MHZ));	//to match the analog frequency
					dpinperiod( dss_divider );

					////////////////////////////////////////////////////////////
					//	Get the AWG value at trip point, scale to mV and datalog
					////////////////////////////////////////////////////////////
					groupsetaccumulator(accum, NUM_SITES);
					average(stg_threshold_awg_name[VT_setting], USE_ACCUM, USE_ACCUM);
					groupgetresults(stgthreshold, NUM_SITES);
					msScaleDataAll( -1, stgthreshold, NUM_SITES );		//positive volts for datalog
					msLogResultAll(DSIndex++, stgthreshold, NUM_SITES);
					msScaleDataAll( 1000, stgthreshold, NUM_SITES );	//mV for offset

					////////////////////////////////////////////////////////////
					//	Datalog offset from VDSTH
					////////////////////////////////////////////////////////////
					FOR_EACH_SITE(site)
					{
						reading = stgthreshold[site].value - target;
						msLogResult( site, DSIndex, reading);
					}
					DSIndex++;
					if(fastBin()) return( msSiteStat( MS_ALL ) );
					
				}
				else
				{
					DSIndex+=2; 
					SetSubTestNumber(SubTestNmbr[DSIndex]);
				}	
			}	//end for(VTsetting)

			///////////////////////////////////////////
			//	                         H H H
			//	                         A B C  R
			//	                       E |L|L|L S
			//                         N |A|B|C T
			dpinforce("ParallelPins", "1 000000 1", DIG_HI, DIG_LO, MS_ALL );
			lwait(1 MS );
			sp100set(SPU2_MTX_VREG_UP3_CC_GP, SP_OFF, 0.0, SP_10V, SP_20MA );
			lwait(1 MS );
		}	// end for(phase)
	}	// end for(vcm)

	sp100setcapload(SPU2_MTX_VREG_UP3_CC_GP, SP_OFF, PHASE_STG_AWG_N3V_Data[0], SP_10V, SP_20MA, 2 );
	hcmuxoff( MPU_HCM3_GP, HCMUX_FS_ALL, HCMUX_WAIT_OFF );
	mcumode( MCU_CH0, MCU_CLK, int(MASTER_CLOCK_FREQ_50MHZ / 100000), MCU_CLKA, MCU_TRIGNORMAL, 0.0 );
	//hcmuxoff( HCMUX_ALL, HCMUX_FS_ALL, HCMUX_WAIT_OFF );
	

	cbitopen( C51_QMS_MUX ); //QMS0 to SDO
	lwait( 3 MS);
	
	sp100set	(SPU3_UP4_VBB_S1_GP, SP_FV, VBB_NOM, SP_100V, SP_100MA );
	sp100set	(SPU0_MTX_VBRG_UP1_CA_GP, SP_FV, VBB_NOM, SP_100V, SP_100MA);	// VBRG

	mcuconnect	(MCU_CH0, "GROUP%d GROUP%d", SPU0_MTX_VBRG_UP1_CA_GP , QMS0_GP);
	mcumode( MCU_CH0, MCU_CLK, int(MASTER_CLOCK_FREQ_50MHZ / 30000), MCU_CLKA, MCU_TRIGNORMAL, 0.0 );//VBRG_DISCONNECT site 1 offset


	qmsset		( QMS0_GP, QMS_5V, QMS_400KHZ );
	qmsadcmode	( QMS0_GP, QMS_ADC16 );

	cbitclose(	C0_APU_to_DIAG_or_CS1P );
	cbitopen(	C10_CSxM_to_AGND_or_APU ); 
	lwait(3 MS);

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
		payload[site] = SDO_EN | MUX_ON_SDO | MUX_VBRG_DISC;
	}
	serial_write( TM_R0, payload, TEST_WRITE );	

	// START OF VBRG Disconnect
	for( vbb_step=0; vbb_step<3; vbb_step++ )
	{
		switch( vbb_step )
		{
		case 0:
			/*vbb		= VBB_MIN;
			vbrg	= VBB_MIN;
			sprintf( awg_name, VBRG_7V );
			size = (sizeof(VBRG_7V_Data)/sizeof(double));*/
			vbb		= VBB_NOM;
			vbrg	= VBB_NOM;
			sprintf( awg_name, VBRG_12V );
			size = (sizeof(VBRG_12V_Data)/sizeof(double));
			
			FOR_EACH_SITE( site )
			{
				payload[site] = 0x000;	//VTB 01 4V threshold	
			}
			serial_write( CONFIG_4, payload, CUSTOMER_WRITE );

			break;
		case 1:
			vbb		= VBB_NOM;
			vbrg	= VBB_NOM;
			sprintf( awg_name, VBRG_12V );
			size = (sizeof(VBRG_12V_Data)/sizeof(double));

			FOR_EACH_SITE( site )
			{
				payload[site] = 0x100;	//VTB 10 6V threshold	
			}
			serial_write( CONFIG_4, payload, CUSTOMER_WRITE );

			break;
		case 2:
			vbb		= VBB_HI;
			vbrg	= VBB_HI;
			sprintf( awg_name, VBRG_28V );
			size = (sizeof(VBRG_28V_Data)/sizeof(double));

			FOR_EACH_SITE( site )
			{
				payload[site] = 0x200;	//VTB 10 6V threshold	
			}
			serial_write( CONFIG_4, payload, CUSTOMER_WRITE );

			break;
		}

		sp100set	(SPU3_UP4_VBB_S1_GP, SP_FV, vbb, SP_100V, SP_100MA );
		sp100set	(SPU0_MTX_VBRG_UP1_CA_GP, SP_FVAWG, vbrg, SP_100V, SP_100MA);	// VBRG
		sp100awgselect(SPU0_MTX_VBRG_UP1_CA_GP, awg_name );

		namearray( awg_name, NAMEARRAY_SP100_AWG, SPU0_MTX_VBRG_UP1_CA_GP, 1 );

		lwait( 100);
		mcurun	( VBRG_SEQ ,MCU_NODIGITAL,1);

		////////////////////////////////////////////////////////////
		//	Transfer the results
		////////////////////////////////////////////////////////////
		namearray	( VBRG_CAP, NAMEARRAY_QMS_DSP, QMS0_GP, 1 );	

		////////////////////////////////////////////////////////////
		//	Plot the results in RAIDE
		////////////////////////////////////////////////////////////
		if (which_plots[OPENLOAD_PLOTS])
		{
			dsp_dsptohost(VBRG_CAP, VBRG_CAP, 1 , size );
			/*if (vbb_step == 0 )
				sprintf				( buff, "VBRG Disconnect VBB=5.5V");	
			else if (vbb_step == 1 )*/
			if (vbb_step < 2 )
				sprintf				( buff, "VBRG Disconnect VBB=12V");	
			else
				sprintf				( buff, "VBRG Disconnect VBB=28V");	

			plotoverlaytitles	( buff, "Time");
			plotoverlay			( awg_name, ADD_OVERLAY);
			plotoverlay			( VBRG_CAP, SHOW_OVERLAY );
		}
			
		////////////////////////////////////////////////////////////
		//	Find Rising trip point
		////////////////////////////////////////////////////////////
		double value = 0.2;// the place where FAULT changes state.   no fault on this 
		dspwhereat ( VBRG_CAP, 1, size/2, value);
//sync();
		groupgetresults	(index, NUM_SITES);

		FOR_EACH_SITE(site)
		{
			if(index[site].value == FLT_MAX||index[site].value == 0)
			{
				index[site].value = 1; 
			}
			accum[site].start = (int)index[site].value;
			accum[site].stop = (int)index[site].value;
		}
		////////////////////////////////////////////////////////////
		//	Get the AWG value at trip point, scale to mV and datalog
		////////////////////////////////////////////////////////////
		groupsetaccumulator(accum, NUM_SITES);
		average(awg_name, USE_ACCUM, USE_ACCUM);
		groupgetresults(risethreshold, NUM_SITES);
		FOR_EACH_SITE( site )
		{
			risethreshold[site].value = vbb - risethreshold[site].value;	//spec is defined as VBB-VBRG
		}
		msLogResultAll(DSIndex++, risethreshold, NUM_SITES);// Vreg falling threshold voltage out DIAG 
		if(fastBin()) return( msSiteStat( MS_ALL ) );
		
		////////////////////////////////////////////////////////////
		//	Find Falling trip point
		////////////////////////////////////////////////////////////
		value = 2.8;
		dspwhereat		(VBRG_CAP, size, size/2, value);
		groupgetresults	(index, NUM_SITES);
		FOR_EACH_SITE(site)
		{	
			if(index[site].value == FLT_MAX||index[site].value == 0)
			{
				index[site].value = 1; 
			}
			accum[site].start = (int)index[site].value;
			accum[site].stop  = accum[site].start;

		}
	
		groupsetaccumulator(accum, NUM_SITES);
		average(awg_name,USE_ACCUM, USE_ACCUM);
		groupgetresults(fallthreshold, NUM_SITES);
		FOR_EACH_SITE( site )	
		{
			fallthreshold[site].value = vbb - fallthreshold[site].value;	//spec is defined as VBB-VBRG
		}
		msLogResultAll(DSIndex++, fallthreshold, NUM_SITES);
		if(fastBin()) return( msSiteStat( MS_ALL ) );

		///////////////////// VBRG_Comparator_Hysteresis //////////////////

		FOR_EACH_SITE(site)
		{
			Hyst[site] = 1e3*(risethreshold[site].value - fallthreshold[site].value);
			msLogResult(site, DSIndex, Hyst[site]);
		}
		DSIndex++;
	    SetSubTestNumber( SubTestNmbr[DSIndex] );
		if(fastBin()) return( msSiteStat( MS_ALL ) );
	}	// end for(level)

	mcuconnect	(MCU_CHLOFF, "GROUP%d GROUP%d", SPU0_MTX_VBRG_UP1_CA_GP , QMS0_GP);
	mcumode( MCU_CH0, MCU_CLK, int(MASTER_CLOCK_FREQ_50MHZ / 100000), MCU_CLKA, MCU_TRIGNORMAL, 0.0 ); //VBRG_DISCONNECT SITE 1 OFFSET

	DSIndex+=24;
	SetSubTestNumber(SubTestNmbr[DSIndex]);

	//now reset for STB
	///////////////////////////////////////////
	//	                         H H H
	//	                         A B C  R
	//	                       E |L|L|L S
	//                         N |A|B|C T
	dpinforce("ParallelPins", "0 000000 0", DIG_HI, DIG_LO, MS_ALL );	// Sleep
	lwait(2 MS);
	vbb		= VBB_MIN;
	vbrg	= 7.0;
	sp100set	(SPU2_MTX_VREG_UP3_CC_GP, SP_FV, 0.0, SP_10V, SP_20MA);		// Sx
	sp100set	(SPU0_MTX_VBRG_UP1_CA_GP, SP_FV, 0.0, SP_100V, SP_100MA);	// VBRG
	sp100setcapload	(SPU3_UP4_VBB_S1_GP, SP_FV, 0.0, SP_100V, SP_100MA, 2 );
	lwait( 2 MS );
	//sp100set	(SPU3_UP4_VBB_S1_GP, SP_FV, vbb, SP_100V, SP_100MA );
	sp100set	(SPU2_MTX_VREG_UP3_CC_GP, SP_OFF, 0.0, SP_10V, SP_10MA);		// Sx
	sp100set	(SPU0_MTX_VBRG_UP1_CA_GP, SP_OFF, 0.0, SP_100V, SP_100MA);	// VBRG
	hcmuxon( MPU_HCM3_GP, HCMxA_Relay, HCMUX_RESET_ON, HCMUX_WAIT_ON );	// SA spu2h
	gprclosem(	GPM_HCM15_to_H_only_or_H_and_L_GP );
	lwait(3 MS);

	cbitopen(	C5_APU_to_HA_LA_or_GHA_GLA,
				C52_APU_to_HB_LB_or_GHB_GLB,
				C53_APU_to_HC_LC_or_GHC_GLC,
				C57_Sx_to_PGND );
	cbitclose( C58_LSSx_to_PGND );
	lwait(3 MS);
	maton(MTX_SPU0H_GP,MTX3_MPU88A_L_DIF_HCM_GP, FALSE );	


	cbitopen( C12_VBRG_to_VBB_or_MTX1 );			// VBRG back to VBB

	lwait(3 MS);
	//sp100set	(SPU0_MTX_VBRG_UP1_CA_GP, SP_FVAWG, 0.0, SP_10V, SP_20MA);	//Sx
	//apu12set( APU12_LSSA_EPAD_GP, APU12_FV, 0, APU12_30V, APU12_1MA, APU12_PIN_TO_VI ); //Short AGND to PGND
	
	for	(vcm = 0; vcm<2 ;vcm++)
	{
		switch (vcm)
		{
			////////////////////////////////////////////////////////
			// Set the common mode voltage
			case 0:	
					vbrg = 4.5;	
					vbb = 4.5;
					//sp100setcapload(SPU0_MTX_VBRG_UP1_CA_GP, SP_FV, vbrg, SP_100V, SP_100MA, 2);
					sp100set(SPU3_UP4_VBB_S1_GP, SP_FV, vbb, SP_100V, SP_500MA );
					break;
			case 1:	
					vbrg = 50.0;
					vbb = 50.0;
					//sp100setcapload(SPU0_MTX_VBRG_UP1_CA_GP, SP_FV, vbrg, SP_100V, SP_100MA, 2);
					sp100setcapload(SPU3_UP4_VBB_S1_GP, SP_FV, vbrg, SP_100V, SP_500MA, 10);
					//sp100set(SPU3_UP4_VBB_S1_GP, SP_FV, vbb, SP_100V, SP_500MA );
					break;
		}	// end switch(vcm)
		
		lwait(7 MS );

		for	(phase = 0; phase<3 ;phase++)
		{
			//////////////////////////////////////////
			//	                         H H H
			//	                         A B C  R
			//	                       E |L|L|L S
			//                         N |A|B|C T
			dpinforce("ParallelPins", "0 000000 1", DIG_HI, DIG_LO, MS_ALL );	// Wake 

			//lwait(1 MS );

			lwait(2 MS ); 


			FOR_EACH_SITE( site )
			{
				payload[site] = AOL_INACTIVE | DOO_INACTIVE;
			}
			serial_write( CONFIG_5, payload, CUSTOMER_WRITE );

			mask_all_faults();
			
			switch (phase)
			{
				case 0:	
					FOR_EACH_SITE( site )
					{
						payload[site] = 0x37C;	//Mask all Faults except VDS on GLA				
					}
					serial_write( MASK_1, payload, CUSTOMER_WRITE );
					hcmuxon( MPU_HCM3_GP, HCMxA_Relay, HCMUX_RESET_ON, HCMUX_WAIT_ON );	// SA spu2h
					break; 
				case 1:
					FOR_EACH_SITE( site )
					{
						payload[site] = 0x374;	//Mask all Faults except VDS on GLB				
					}
					serial_write( MASK_1, payload, CUSTOMER_WRITE );
					hcmuxon( MPU_HCM3_GP, HCMxB_Relay, HCMUX_RESET_ON, HCMUX_WAIT_ON );	// SB spu0h
					break; 

				case 2:	
					FOR_EACH_SITE( site )
					{
						payload[site] = 0x354;	//Mask all Faults except VDS on GLC				
					}
					serial_write( MASK_1, payload, CUSTOMER_WRITE );
					hcmuxon( MPU_HCM3_GP, HCMxC_Relay, HCMUX_RESET_ON, HCMUX_WAIT_ON );	// SC spu0h
					break; 
			}	// end switch(phase)

			lwait(1 MS );

			for (VT_setting = 0; VT_setting<4; VT_setting++)
			{
				if( (vcm == 0 && (VT_setting == 0 || VT_setting == 2 )) || (vcm == 1 && (VT_setting == 1 || VT_setting == 3 )) )
				{
					/////////////////////////////////////////
					//	                         H H H
					//	                         A B C  R
					//	                       E |L|L|L S
					//                         N |A|B|C T
					dpinforce("ParallelPins", "0 000000 1", DIG_HI, DIG_LO, MS_ALL );	// Wake 
					sp100set(SPU0_MTX_VBRG_UP1_CA_GP, SP_FVAWG, 0.0, SP_10V, SP_20MA );

					lwait(1 MS );
					Read_Serial( DIAG_1 );	//clear fault
					//Read_Serial( STATUS );	//clear fault

					switch (VT_setting)
					{
						case 0:		
								target = 400.0;//for aca and n=50mv
								FOR_EACH_SITE( site )
								{
									payload[site] = 0x10;			
								}
								serial_write( CONFIG_3, payload, CUSTOMER_WRITE );
								sp100set(SPU2_MTX_VREG_UP3_CC_GP, SP_FVAWG, PHASE_STB_AWG_0V_Data[0], SP_10V, SP_20MA );
						break;  

						case 1:		
								target = 1000.0;//for aca and n=50mv
								FOR_EACH_SITE( site )
								{
									payload[site] = 0x28;			
								}
								serial_write( CONFIG_3, payload, CUSTOMER_WRITE );
								sp100set(SPU2_MTX_VREG_UP3_CC_GP, SP_FVAWG, PHASE_STB_AWG_1V_Data[0], SP_10V, SP_20MA );
						break;  
						
						case 2:		
								target = 1200.0;//for aca and n=50mv
								FOR_EACH_SITE( site )
								{
									payload[site] = 0x30;			
								}
								serial_write( CONFIG_3, payload, CUSTOMER_WRITE );
								sp100set(SPU2_MTX_VREG_UP3_CC_GP, SP_FVAWG, PHASE_STB_AWG_1P2V_Data[0], SP_10V, SP_20MA );
						break;  
						
						case 3:			
								target =3150.0;
								FOR_EACH_SITE( site )
								{
									payload[site] = 0x7E;			
								}
								serial_write( CONFIG_3, payload, CUSTOMER_WRITE );
								sp100set(SPU2_MTX_VREG_UP3_CC_GP, SP_FVAWG, PHASE_STB_AWG_3V_Data[0], SP_10V, SP_20MA );
						break; 

					}	// end switch(VT_setting)

					switch (phase)
					{
						case 0:	
							///////////////////////////////////////////
							//	                         H H H
							//	                         A B C  R
							//	                       E |L|L|L S
							//                         N |A|B|C T
							dpinforce("ParallelPins", "1 010000 1", DIG_HI, DIG_LO, MS_ALL );	// Wake 
							break; 
						case 1:
							
							///////////////////////////////////////////
							//	                         H H H
							//	                         A B C  R
							//	                       E |L|L|L S
							//                         N |A|B|C T
							dpinforce("ParallelPins", "1 000100 1", DIG_HI, DIG_LO, MS_ALL );	// Wake 
							break; 

						case 2:	
						
							///////////////////////////////////////////
							//	                         H H H
							//	                         A B C  R
							//	                       E |L|L|L S
							//                         N |A|B|C T
							dpinforce("ParallelPins", "1 000001 1", DIG_HI, DIG_LO, MS_ALL );	// Wake 
							break; 
					}	// end switch(phase)

					lwait(1 MS );
					
					sp100awgselect(SPU0_MTX_VBRG_UP1_CA_GP, stb_threshold_awg_name[VT_setting] );
					namearray( stb_threshold_awg_name[VT_setting], NAMEARRAY_SP100_AWG, SPU0_MTX_VBRG_UP1_CA_GP, 1 );
					
					mcuconnect	(MCU_CH0, "GROUP%d", SPU0_MTX_VBRG_UP1_CA_GP);
					dss_divider = (int)(MASTER_CLOCK_FREQ_50MHZ/(100000));	//to match the analog frequency
					dpinperiod( dss_divider );
					lwait( 1 MS );
					mcurun	( STB_STG_SEQ ,"STG_STB",1);                   //response of fault STG on SA

					dss_divider = (int)(MASTER_CLOCK_FREQ_50MHZ/(FREQ_10MHZ));	//to match the analog frequency
					dpinperiod( dss_divider );

					////////////////////////////////////////////////////////////
					//	Plot the results in RAIDE
					////////////////////////////////////////////////////////////
					/*if (which_plots[STG_STB_PLOTS])
					{
					//	dsp_dsptohost(STG_Resp, STG_Resp, 1 , AWG_STEP_STB_STG_SX );
						sprintf				( buff, "STB Threshold %c level %d", *ph[phase], VT_setting);	
						plotoverlaytitles	( buff, "Time");
						plotoverlay			( stb_threshold_awg_name[VT_setting], ADD_OVERLAY);
						plotoverlay			( STG_Resp, SHOW_OVERLAY );
					}*/
					mcuconnect	(MCU_CHLOFF, "GROUP%d", SPU0_MTX_VBRG_UP1_CA_GP);
					////////////////////////////////////////////////////////////
					//	Find trip point
					////////////////////////////////////////////////////////////
					FOR_EACH_SITE(site)
					{
						dpingetfaildata( DP0_DIAG, FailData, 1, site );

						if( FailData[0].fail_step > AWG_STEP_STB_STG_SX ||FailData[0].fail_step < 1 )	//data is always in position 0
						{
							accum[site].start = 1; 
							accum[site].stop = 1;
						}
						else
						{
							accum[site].start = FailData[0].fail_step;	//data is always in position 0
							accum[site].stop = FailData[0].fail_step;
						}
					}

					////////////////////////////////////////////////////////////
					//	Get the AWG value at trip point, scale to mV and datalog
					////////////////////////////////////////////////////////////
					groupsetaccumulator(accum, NUM_SITES);
					average(stb_threshold_awg_name[VT_setting], USE_ACCUM, USE_ACCUM);
					groupgetresults(stbthreshold, NUM_SITES);
					msLogResultAll(DSIndex++, stbthreshold, NUM_SITES); //V for datalog
					msScaleDataAll( 1000, stbthreshold, NUM_SITES );	//mV for offset

					////////////////////////////////////////////////////////////
					//	Datalog offset from VDSTH
					////////////////////////////////////////////////////////////
					FOR_EACH_SITE(site)
					{
						reading = stbthreshold[site].value - target;
						msLogResult( site, DSIndex, reading);
					}
					DSIndex++;
					if(fastBin()) return( msSiteStat( MS_ALL ) );
				}
				else
				{
					DSIndex+=2;
					SetSubTestNumber(SubTestNmbr[DSIndex]);
				}

			}	//end for(VTsetting)

				///////////////////////////////////////////
			//	                         H H H
			//	                         A B C  R
			//	                       E |L|L|L S
			//                         N |A|B|C T
			dpinforce("ParallelPins", "1 000000 1", DIG_HI, DIG_LO, MS_ALL );
			lwait(1 MS );
			sp100set(SPU2_MTX_VREG_UP3_CC_GP, SP_OFF, 0.0, SP_10V, SP_20MA );
		

		}	// end for(phase)
	}
	sp100set	(SPU0_MTX_VBRG_UP1_CA_GP, SP_OFF, 0.0, SP_10V, SP_20MA);	//Sx
	hcmuxoff( MPU_HCM3_GP, HCMUX_FS_ALL, HCMUX_WAIT_OFF );
	//apu12set( APU12_LSSA_EPAD_GP, APU12_OFF, 0, APU12_30V, APU12_1MA, APU12_PIN_TO_VI );

	// START OF PHASE MONITORING 
	vbb		= 13.5;
	vbrg	= 13.5;
	sp100set	(SPU0_MTX_VBRG_UP1_CA_GP, SP_FV, 0.0, SP_10V, SP_20MA);	//Sx
	sp100set	(SPU3_UP4_VBB_S1_GP, SP_FV, vbb, SP_100V, SP_100MA );
	sp100set	(SPU0_MTX_VBRG_UP1_CA_GP, SP_OFF, 0.0, SP_10V, SP_20MA);	//Sx

	cbitopen( C51_QMS_MUX ); //QMS0 to SDO
	lwait( 3 MS);

	sp100set	(SPU0_MTX_VBRG_UP1_CA_GP, SP_FVAWG, 0.0, SP_30V, SP_100MA);	//Sx
	mcuconnect	(MCU_CH0, "GROUP%d GROUP%d", SPU0_MTX_VBRG_UP1_CA_GP , QMS0_GP);

	qmsset		( QMS0_GP, QMS_5V, QMS_400KHZ );
	qmsadcmode	( QMS0_GP, QMS_ADC16 );

	cbitclose(	C0_APU_to_DIAG_or_CS1P,
				C2_APU_to_Sx );
	cbitopen(	C10_CSxM_to_AGND_or_APU ); 
	lwait(3 MS );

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
	
	for	(phase = 0; phase<3 ;phase++)
	{
		switch (phase)
		{
		case 0:	
				FOR_EACH_SITE( site )
				{
					payload[site] = SDO_EN | MUX_ON_SDO | MUX_PHA_STATE;
				}
				serial_write( TM_R0, payload, TEST_WRITE );	
				// Spike Analysis -  17 Feb 2026
				// SA negative referenced to CA 
				// Connect SA pin to GND before connecting HCMUX
				cbitclose( C57_Sx_to_PGND );
				lwait( 2 MS );
				hcmuxon( MPU_HCM3_GP, HCMxA_Relay, HCMUX_RESET_ON, HCMUX_WAIT_ON );	// SA spu2h
				cbitopen( C57_Sx_to_PGND );
				lwait( 2 MS );
				apu12set( APU10_CA_SA_GP , APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
				break; 
		case 1:
				FOR_EACH_SITE( site )
				{
					payload[site] = SDO_EN | MUX_ON_SDO | MUX_PHB_STATE;
				}
				serial_write( TM_R0, payload, TEST_WRITE );	
				// Spike Analysis -  17 Feb 2026
				// SB negative referenced to CB 
				// Connect SB pin to GND before connecting HCMUX
				hcmuxon( MPU_HCM3_GP, HCMxB_Relay, HCMUX_RESET_ON, HCMUX_WAIT_ON );	// SB spu0h
				cbitopen( C57_Sx_to_PGND );
				lwait( 2 MS );
				apu12set( APU11_CB_SB_GP , APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
				break; 
		case 2:
				FOR_EACH_SITE( site )
				{
					payload[site] = SDO_EN | MUX_ON_SDO | MUX_PHC_STATE;
				}
				serial_write( TM_R0, payload, TEST_WRITE );	
				// Spike Analysis -  17 Feb 2026
				// SC negative referenced to CC 
				// Connect SC pin to GND before connecting HCMUX
				hcmuxon( MPU_HCM3_GP, HCMxC_Relay, HCMUX_RESET_ON, HCMUX_WAIT_ON );	// SB spu0h
				apu12set( APU22_CC_SC_GP , APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
				cbitopen( C57_Sx_to_PGND );
				lwait( 2 MS );
				break; 
		
		}	// end for(phase)
		lwait(2 MS );

		sp100set	(SPU0_MTX_VBRG_UP1_CA_GP, SP_FVAWG, 0.0, SP_30V, SP_100MA);	//Sx
		sp100awgselect(SPU0_MTX_VBRG_UP1_CA_GP, PM_VPT100000 );
		size = (sizeof(PM_VPT100000_Data)/sizeof(double));
		if (phase==0)
			namearray( PM_VPT100000, NAMEARRAY_SP100_AWG, SPU0_MTX_VBRG_UP1_CA_GP, 1 );

		
		lwait( 10 MS );//ADDED 10ms
		mcurun	( PHASE_MON_SEQ ,MCU_NODIGITAL,1);                   //response of fault PHASE DISCONNECT on SA

		////////////////////////////////////////////////////////////
		//	Transfer the results
		////////////////////////////////////////////////////////////
		namearray	( Phase_Mon_Resp, NAMEARRAY_QMS_DSP, QMS0_GP, 1 );	

		////////////////////////////////////////////////////////////
		//	Plot the results in RAIDE
		////////////////////////////////////////////////////////////
		if ( which_plots[OPENLOAD_PLOTS])
		{
			dsp_dsptohost(Phase_Mon_Resp, Phase_Mon_Resp, 1 , (sizeof(PM_VPT100000_Data)/sizeof(double)) );
			sprintf				( buff, "Phase_monitor", *ph[phase]);	
			plotoverlaytitles	( buff, "Time");
			plotoverlay			( PM_VPT100000, ADD_OVERLAY);
			plotoverlay			( Phase_Mon_Resp, SHOW_OVERLAY );
		}
		
		////////////////////////////////////////////////////////////
		//	Find rise threshold
		////////////////////////////////////////////////////////////
		double value = 0.75;//0.05;// the place where FAULT changes state.   no fault on this 
		dspwhereat ( Phase_Mon_Resp, 1, size/2, value);

		groupgetresults	(index, NUM_SITES);

		FOR_EACH_SITE(site)
		{
			if(index[site].value == FLT_MAX||index[site].value == 0)
			{
				index[site].value = 1; 
			}
			accum[site].start = (int)index[site].value;
			accum[site].stop = (int)index[site].value;
		}
		////////////////////////////////////////////////////////////
		//	Get the AWG value at trip point, scale to mV and datalog
		////////////////////////////////////////////////////////////
		groupsetaccumulator(accum, NUM_SITES);
		average(PM_VPT100000, USE_ACCUM, USE_ACCUM);

		groupgetresults(risethreshold, NUM_SITES);
		msLogResultAll(DSIndex++, risethreshold, NUM_SITES);

		msScaleDataAll( 100/vbrg, risethreshold, NUM_SITES );
		msLogResultAll(DSIndex++, risethreshold, NUM_SITES);	//datalog in percent


		if(fastBin()) return( msSiteStat( MS_ALL ) );

		////////////////////////////////////////////////////////////
		//	Find fall threshold
		////////////////////////////////////////////////////////////

		dspwhereat(Phase_Mon_Resp, size/2, size-1, value);

		groupgetresults	(index, NUM_SITES);

		FOR_EACH_SITE(site)
		{
			if(index[site].value == FLT_MAX||index[site].value == 0)
			{
				index[site].value = 1; 
			}
			accum[site].start = (int)index[site].value;
			accum[site].stop = (int)index[site].value;
		}
		groupsetaccumulator(accum, NUM_SITES);
		average(PM_VPT100000, USE_ACCUM, USE_ACCUM);
		groupgetresults(fallthreshold, NUM_SITES);
		msLogResultAll(DSIndex++, fallthreshold, NUM_SITES);
		msScaleDataAll( 100/vbrg, fallthreshold, NUM_SITES );
		msLogResultAll(DSIndex++, fallthreshold, NUM_SITES);	//datalog in percent
		if(fastBin()) return( msSiteStat( MS_ALL ) );
		FOR_EACH_SITE(site)
		{
			msLogResult(site, DSIndex, (risethreshold[site].value - fallthreshold[site].value)*(vbrg/100));// hyst
		}
		DSIndex++;
		if(fastBin()) return( msSiteStat( MS_ALL ) );

		switch (phase)
		{
			case 0:	
				apu12set( APU10_CA_SA_GP , APU12_FV, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
				break; 
			case 1:
				apu12set( APU11_CB_SB_GP , APU12_FV, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
				break; 
			case 2:
				apu12set( APU22_CC_SC_GP, APU12_FV, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
				break; 
		
		}	// end for(phase)

	     hcmuxoff( MPU_HCM3_GP, HCMxA_Relay, HCMUX_WAIT_ON );	
		 lwait(100 );
		 hcmuxoff( MPU_HCM3_GP, HCMxB_Relay, HCMUX_WAIT_ON );	
		 lwait(100 );
		 hcmuxoff( MPU_HCM3_GP, HCMxC_Relay, HCMUX_WAIT_ON );		// SB spu0h
	}	// end for(phase)

	/////////Phase Disconnect - High Side Pull Down//////////
	for	(phase = 0; phase<3 ;phase++)
	{	
		switch (phase)
		{
		case 0:	
				FOR_EACH_SITE( site )
				{
					payload[site] = SDO_EN | MUX_ON_SDO | MUX_VDS_UV_AHI;
				}
				serial_write( TM_R0, payload, TEST_WRITE );	
				hcmuxon( MPU_HCM3_GP, HCMxA_Relay, HCMUX_RESET_ON, HCMUX_WAIT_ON );	// SA spu2h
				apu12set( APU10_CA_SA_GP , APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
				break; 
		case 1:
				FOR_EACH_SITE( site )
				{
					payload[site] = SDO_EN | MUX_ON_SDO | MUX_VDS_UV_BHI;
				}
				serial_write( TM_R0, payload, TEST_WRITE );	
				hcmuxon( MPU_HCM3_GP, HCMxB_Relay, HCMUX_RESET_ON, HCMUX_WAIT_ON );	// SB spu0h
				apu12set( APU11_CB_SB_GP , APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
				break; 
		case 2:
				FOR_EACH_SITE( site )
				{
					payload[site] = SDO_EN | MUX_ON_SDO | MUX_VDS_UV_CHI;
				}
				serial_write( TM_R0, payload, TEST_WRITE );	
				hcmuxon( MPU_HCM3_GP, HCMxC_Relay, HCMUX_RESET_ON, HCMUX_WAIT_ON );	// SB spu0h
				apu12set( APU22_CC_SC_GP , APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
				break; 
		
		}	// end of switch(phase)

		sp100set	(SPU0_MTX_VBRG_UP1_CA_GP, SP_FVAWG, 0.0, SP_30V, SP_100MA);	//Sx
		sp100awgselect(SPU0_MTX_VBRG_UP1_CA_GP, PM_VPT56 );
		size = (sizeof(PM_VPT100000_Data)/sizeof(double));
		if (phase==0)
			namearray( PM_VPT56, NAMEARRAY_SP100_AWG, SPU0_MTX_VBRG_UP1_CA_GP, 1 );
		
		lwait( 10 MS );//ADDED 10ms
		mcurun	( PHASE_MON_SEQ ,MCU_NODIGITAL,1);     
		namearray	( Phase_Mon_Resp, NAMEARRAY_QMS_DSP, QMS0_GP, 1 );
		
		if ( which_plots[OPENLOAD_PLOTS])
		{
			dsp_dsptohost(Phase_Mon_Resp, Phase_Mon_Resp, 1 , (sizeof(PM_VPT100000_Data)/sizeof(double)) );
			sprintf				( buff, "Phase_monitor", *ph[phase]);	
			plotoverlaytitles	( buff, "Time");
			plotoverlay			( PM_VPT56, ADD_OVERLAY);
			plotoverlay			( Phase_Mon_Resp, SHOW_OVERLAY );
		}

		double value = 0.75;//0.05;// the place where FAULT changes state.   no fault on this 
		dspwhereat ( Phase_Mon_Resp, 1, size, value);

		groupgetresults	(index, NUM_SITES);

		FOR_EACH_SITE(site)
		{
			if(index[site].value == FLT_MAX||index[site].value == 0)
			{
				index[site].value = 1; 
			}
			accum[site].start = (int)index[site].value;
			accum[site].stop = (int)index[site].value;
		}

		groupsetaccumulator(accum, NUM_SITES);
		average(PM_VPT56, USE_ACCUM, USE_ACCUM);

		groupgetresults(risethreshold, NUM_SITES);
		msLogResultAll(DSIndex++, risethreshold, NUM_SITES);

		FOR_EACH_SITE( site )
		{
			apu_force_val_ISD[site*3 + phase].value1 = risethreshold[site].value;
		}

		if(fastBin()) return( msSiteStat( MS_ALL ) );

		switch (phase)
		{
			case 0:	
				apu12set( APU10_CA_SA_GP , APU12_FV, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
				break; 
			case 1:
				apu12set( APU11_CB_SB_GP , APU12_FV, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
				break; 
			case 2:
				apu12set( APU22_CC_SC_GP, APU12_FV, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
				break; 
		
		}	// end switch(phase)

		FOR_EACH_SITE( site )
		{
			switch (phase)
			{
			case 0:
				PhaseMonitorThres[site].SA_rising = risethreshold[site].value;
				PhaseMonitorThres[site].SA_falling = fallthreshold[site].value;
				break;
			case 1:
				PhaseMonitorThres[site].SB_rising = risethreshold[site].value;
				PhaseMonitorThres[site].SB_falling = fallthreshold[site].value;
				break;
			case 2:
				PhaseMonitorThres[site].SC_rising = risethreshold[site].value;
				PhaseMonitorThres[site].SC_falling = fallthreshold[site].value;
				break;
			}
		}

	     hcmuxoff( MPU_HCM3_GP, HCMxA_Relay, HCMUX_WAIT_ON );	
		 lwait(100 );
		 hcmuxoff( MPU_HCM3_GP, HCMxB_Relay, HCMUX_WAIT_ON );	
		 lwait(100 );
		 hcmuxoff( MPU_HCM3_GP, HCMxC_Relay, HCMUX_WAIT_ON );		// SB spu0h
	} // end of for(phase)


	/////////Phase Disconnect - Low Side Pull Up//////////
	for	(phase = 0; phase<3 ;phase++)
	{	
		switch (phase)
		{
		case 0:	
				FOR_EACH_SITE( site )
				{
					payload[site] = SDO_EN | MUX_ON_SDO | MUX_VDS_UV_ALO;
				}
				serial_write( TM_R0, payload, TEST_WRITE );	
				hcmuxon( MPU_HCM3_GP, HCMxA_Relay, HCMUX_RESET_ON, HCMUX_WAIT_ON );	// SA spu2h
				apu12set( APU10_CA_SA_GP , APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
				break; 
		case 1:
				FOR_EACH_SITE( site )
				{
					payload[site] = SDO_EN | MUX_ON_SDO | MUX_VDS_UV_BLO;
				}
				serial_write( TM_R0, payload, TEST_WRITE );	
				hcmuxon( MPU_HCM3_GP, HCMxB_Relay, HCMUX_RESET_ON, HCMUX_WAIT_ON );	// SB spu0h
				apu12set( APU11_CB_SB_GP , APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
				break; 
		case 2:
				FOR_EACH_SITE( site )
				{
					payload[site] = SDO_EN | MUX_ON_SDO | MUX_VDS_UV_CLO;
				}
				serial_write( TM_R0, payload, TEST_WRITE );	
				hcmuxon( MPU_HCM3_GP, HCMxC_Relay, HCMUX_RESET_ON, HCMUX_WAIT_ON );	// SB spu0h
				apu12set( APU22_CC_SC_GP , APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
				break; 
		
		}	// end of switch(phase)

		sp100set	(SPU0_MTX_VBRG_UP1_CA_GP, SP_FVAWG, 0.0, SP_30V, SP_100MA);	//Sx
		sp100awgselect(SPU0_MTX_VBRG_UP1_CA_GP, PM_VPT8 );
		size = (sizeof(PM_VPT100000_Data)/sizeof(double));
		if (phase==0)
			namearray( PM_VPT8, NAMEARRAY_SP100_AWG, SPU0_MTX_VBRG_UP1_CA_GP, 1 );
		
		lwait( 10 MS );//ADDED 10ms
		mcurun	( PHASE_MON_SEQ ,MCU_NODIGITAL,1);     
		namearray	( Phase_Mon_Resp, NAMEARRAY_QMS_DSP, QMS0_GP, 1 );
		
		if ( which_plots[OPENLOAD_PLOTS])
		{
			dsp_dsptohost(Phase_Mon_Resp, Phase_Mon_Resp, 1 , (sizeof(PM_VPT100000_Data)/sizeof(double)) );
			sprintf				( buff, "Phase_monitor", *ph[phase]);	
			plotoverlaytitles	( buff, "Time");
			plotoverlay			( PM_VPT8, ADD_OVERLAY);
			plotoverlay			( Phase_Mon_Resp, SHOW_OVERLAY );
		}

		double value = 0.75;//0.05;// the place where FAULT changes state.   no fault on this 
		dspwhereat ( Phase_Mon_Resp, 1, size, value);

		groupgetresults	(index, NUM_SITES);

		FOR_EACH_SITE(site)
		{
			if(index[site].value == FLT_MAX||index[site].value == 0)
			{
				index[site].value = 1; 
			}
			accum[site].start = (int)index[site].value;
			accum[site].stop = (int)index[site].value;
		}

		groupsetaccumulator(accum, NUM_SITES);
		average(PM_VPT8, USE_ACCUM, USE_ACCUM);

		groupgetresults(risethreshold, NUM_SITES);
		msLogResultAll(DSIndex++, risethreshold, NUM_SITES);

		FOR_EACH_SITE( site )
		{
			apu_force_val_ISU[site*3 + phase].value1 = risethreshold[site].value;
		}

		if(fastBin()) return( msSiteStat( MS_ALL ) );

		switch (phase)
		{
			case 0:	
				apu12set( APU10_CA_SA_GP , APU12_FV, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
				break; 
			case 1:
				apu12set( APU11_CB_SB_GP , APU12_FV, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
				break; 
			case 2:
				apu12set( APU22_CC_SC_GP, APU12_FV, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
				break; 
		
		}	// end switch(phase)

	     hcmuxoff( MPU_HCM3_GP, HCMxA_Relay, HCMUX_WAIT_ON );	
		 lwait(100 );
		 hcmuxoff( MPU_HCM3_GP, HCMxB_Relay, HCMUX_WAIT_ON );	
		 lwait(100 );
		 hcmuxoff( MPU_HCM3_GP, HCMxC_Relay, HCMUX_WAIT_ON );		// SB spu0h
	} // end of for(phase)

	//DSIndex+=3;
	//SetSubTestNumber( SubTestNmbr[DSIndex] );

	/////////////////////////////////////
	
	sp100set	(SPU0_MTX_VBRG_UP1_CA_GP, SP_OFF, 0.0, SP_30V, SP_100MA);	//Sx

	///////////////////////////////////////////
	//	                         H H H
	//	                         A B C  R
	//	                       E |L|L|L S
	//                         N |A|B|C T
	dpinforce("ParallelPins", "0 000000 0", DIG_HI, DIG_LO, MS_ALL );
	lwait(2 MS);

	sp100setcapload	(SPU3_UP4_VBB_S1_GP, SP_FV, 0.0, SP_100V, SP_100MA, 2 );
	//apu12set(APU15_VREG_CP1_GP, APU12_FV, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

	meas_Vds_qual_time( DSIndex );

	cbitclose(	C2_APU_to_Sx,
				C7_2p2UF_to_BLEEDER_or_VBB,
				C11_2p2UF_to_BLEEDER_or_VREG);
	lwait(3 MS );

	sp100set	(SPU3_UP4_VBB_S1_GP, SP_FV, 13.5, SP_100V, SP_100MA );
	//apu12set(APU15_VREG_CP1_GP, APU12_FV, vreg, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

	FOR_EACH_SITE( site )
	{
		payload[site] = 0x040 /*| VIO_setting*/;	//default setting
	}
	serial_write( CONFIG_6, payload, CUSTOMER_WRITE );	//for YPH and YPL settings
	
	//apu12set( APU_Sx_GP , APU12_FV, 1.6, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );	//Orig
	apu12set( APU_Sx_GP , APU12_FV, 1.6, APU12_30V, APU12_10MA, APU12_PIN_TO_VI ); //Coach 05/17/18 Improve VBRG
	
	apu12set( APU15_VREG_CP1_GP, APU12_FV, 5.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	lwait(2 MS);
	apu12set( APU15_VREG_CP1_GP, APU12_FV, 0.5, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	lwait(2 MS);	
	apu12set(APU15_VREG_CP1_GP, APU12_OFF, 13, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );	//Coach 05/17/18 Improve VBRG

	//YPH YPL currents
	//////////////////////////////////////////
	//	                         H H H
	//	                         A B C  R
	//	                       E |L|L|L S
	//                         N |A|B|C T
	dpinforce("ParallelPins", "1 000000 1", DIG_HI, DIG_LO, MS_ALL );	// Wake 

	mask_all_faults();

	
	//////////////////////////////////////////
	//	                         H H H
	//	                         A B C  R
	//	                       E |L|L|L S
	//                         N |A|B|C T
	dpinforce("ParallelPins", "1 010101 1", DIG_HI, DIG_LO, MS_ALL );	// Wake 

	FOR_EACH_SITE( site )
	{					//set YPL	set YO1 and YO2
		payload[site] = 0x100	|	0x006;	
	}
	serial_write( VERIFY_COMMAND_1, payload, CUSTOMER_WRITE );	
	//lwait(3 MS );

	apu12mi( APU_Sx_GP, APU12_MI_1X, 21, 10 );	//ISU
	groupgetresults( Sx_current, NUM_SITES*3 );

	for(i=0;i<3;i++)
		msLogResultAll( DSIndex++, Sx_current, NUM_SITES*3, i, 3 );

	groupsetaccumulator( apu_force_val_ISU, NUM_SITES*3 );	//use threshold value from above
	//apu12set( APU_Sx_GP , APU12_FV, USE_ACCUM, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );	//Orig
	apu12set( APU_Sx_GP , APU12_FV, USE_ACCUM, APU12_30V, APU12_10MA, APU12_PIN_TO_VI ); //Coach 05/17/18 Improve VBRG
	
	lwait(1 MS );

	apu12mi( APU_Sx_GP, APU12_MI_1X, 21, 10 );	//ISU
	groupgetresults( Sx_current, NUM_SITES*3 );

	for(i=0;i<3;i++)
		msLogResultAll( DSIndex++, Sx_current, NUM_SITES*3, i, 3 );

	if(fastBin()) return( msSiteStat( MS_ALL ) );

	///////////////////////////////////////////
	//	                         H H H
	//	                         A B C  R
	//	                       E |L|L|L S
	//                         N |A|B|C T
	dpinforce("ParallelPins", "0 000000 0", DIG_HI, DIG_LO, MS_ALL );
	lwait(2 MS);

	sp100setcapload( SPU3_UP4_VBB_S1_GP, SP_FV, 1.0, SP_100V, SP_100MA, 1.0 );//de-spike	
	lwait(1 MS );
	sp100setcapload	(SPU3_UP4_VBB_S1_GP, SP_FV, 0.0, SP_100V, SP_100MA, 2 );
	
	lwait(1 MS );

	cbitclose( C34_SDO_to_QMS_DPIN_or_DPIN_via_BUFFER );
	lwait(3 MS );
	vbb = VBB_NOM;
	sp100set	(SPU3_UP4_VBB_S1_GP, SP_FV, 13.5, SP_100V, SP_100MA );

	//YPH YPL currents

	//////////////////////////////////////////
	//	                         H H H
	//	                         A B C  R
	//	                       E |L|L|L S
	//                         N |A|B|C T
	dpinforce("ParallelPins", "1 000000 1", DIG_HI, DIG_LO, MS_ALL );	// Wake 

	//apu12set( APU_Sx_GP , APU12_FV, 11.8, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );
		
	//////////////////////////////////////////
	//	                         H H H
	//	                         A B C  R
	//	                       E |L|L|L S
	//                         N |A|B|C T
	dpinforce("ParallelPins", "1 101010 1", DIG_HI, DIG_LO, MS_ALL );	// Wake 
	
	FOR_EACH_SITE( site )
	{					//set YPH	set YO1 and YO2
		payload[site] = 0x200	|	0x006;	
	}
	serial_write( VERIFY_COMMAND_1, payload, CUSTOMER_WRITE );	
	lwait(3 MS );

	apu12mi( APU_Sx_GP, APU12_MI_1X, 21, 10 );
	groupgetresults( Sx_current, NUM_SITES*3 );	//ISD

	for(i=0;i<3;i++)
		msLogResultAll( DSIndex++, Sx_current, NUM_SITES*3, i, 3 );

	if(fastBin()) return( msSiteStat( MS_ALL ) );

	groupsetaccumulator( apu_force_val_ISD, NUM_SITES*3 );	//use threshold value from above
	apu12set( APU_Sx_GP , APU12_FV, USE_ACCUM, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );
	lwait(2 MS );

	apu12mi( APU_Sx_GP, APU12_MI_1X, 21, 10 );
	groupgetresults( Sx_current, NUM_SITES*3 );	//ISD

	for(i=0;i<3;i++)
		msLogResultAll( DSIndex++, Sx_current, NUM_SITES*3, i, 3 );
	

	FOR_EACH_SITE( site )
	{
		payload[site] = 0x000;	//clear
	}
	serial_write( VERIFY_COMMAND_1, payload, CUSTOMER_WRITE );


	mcuconnect	(MCU_CHLOFF, "GROUP%d GROUP%d", SPU0_MTX_VBRG_UP1_CA_GP , QMS0_GP);
	sp100set	(SPU3_UP4_VBB_S1_GP, SP_FV, vbb, SP_100V, SP_100MA );
		
	sp100set	(SPU0_MTX_VBRG_UP1_CA_GP, SP_OFF, 0.0, SP_10V, SP_20MA);	//Sx

	//////////////////////////////////////////////
	// DIAG pulse period and duty cycle
	//////////////////////////////////////////////
	cbitclose(	C10_CSxM_to_AGND_or_APU);

	if(location == PROBETEST)
	{
		cbitopen( C34_SDO_to_QMS_DPIN_or_DPIN_via_BUFFER );
	}
	lwait(3 MS);

	sp100set	(SPU3_UP4_VBB_S1_GP, SP_FV, 12, SP_100V, SP_100MA );
	//////////////////////////////////////////
	//	                         H H H
	//	                         A B C  R
	//	                       E |L|L|L S
	//                         N |A|B|C T
	dpinforce("ParallelPins", "1 000000 1", DIG_HI, DIG_LO, MS_ALL );	// Wake

	// Should be faulted here....
	FOR_EACH_SITE( site )
	{
		payload[site] = 0x100;	
	}
	serial_write( CONTROL, payload, CUSTOMER_WRITE );
	lwait(7 MS );

	FOR_EACH_SITE( site )
	{
		payload[site] = 0x000;	
	}
	serial_write( MASK_1, payload, CUSTOMER_WRITE );

	//////////////////////////////////////////
	//	                         H H H
	//	                         A B C  R
	//	                       E |L|L|L S
	//                         N |A|B|C T
	dpinforce("ParallelPins", "1 000010 1", DIG_HI, DIG_LO, MS_ALL );	// Pull HC high to fault

	qtmumode( QTMU_GP, QTMU_TIMER, QTMU_ARMOUTOFF );

	if( cas == A891991_5_JP || cas == A891991_5_EV )
		dpinrcvset	( DP0_DIAG, DPIN_RCV_IO, 4.3, 1.0, MS_ALL );
	else
		dpinrcvset	( DP0_DIAG, DPIN_RCV_IO, 3.0, 0.5, MS_ALL );
	qtmustart	( QTMU_GP, DP0_DIAG, QTMU_RCVH, QTMU_POS, 0, 10000, 0.0 );
	qtmustop	( QTMU_GP, DP0_DIAG, QTMU_RCVH, QTMU_POS, 1, 10000, 0.0 );

	qtmuarm		( QTMU_GP, "AUTO", 1, QTMU_EDGE, QTMU_POS );
	lwait( 4 MS);

	qtmumt		( QTMU_GP, QTMU_READTIME, 200000 , -1, -1, 1 );
	groupgetresults( diag_results_period, NUM_SITES );
	msScaleDataAll( 1E-6, diag_results_period, NUM_SITES );

	// DIAG_output_period
	msLogResultAll(DSIndex++, diag_results_period );
	if(fastBin()) return( msSiteStat( MS_ALL ) );


	qtmustart	( QTMU_GP, DP0_DIAG, QTMU_RCVH, QTMU_POS, 0, QTMU_NOFILTER, 0.0 );
	qtmustop	( QTMU_GP, DP0_DIAG, QTMU_RCVL, QTMU_NEG, 0, QTMU_NOFILTER, 0.0 );

	qtmuarm		( QTMU_GP, "AUTO", 1, QTMU_EDGE, QTMU_POS );
	lwait( 4 MS);

	qtmumt		( QTMU_GP, QTMU_READTIME, 200000 , -1, -1, 1 );
	groupgetresults( diag_results_pulse_width, NUM_SITES );
	msScaleDataAll( 1E-6, diag_results_pulse_width, NUM_SITES );

	// Calculate the duty cycle in faulted mode
	FOR_EACH_SITE( site )
	{
		// DIAG_output_duty_cycle_faulted
		diag_DC[site] = (diag_results_pulse_width[site].value/diag_results_period[site].value)*100;
		msLogResult( site, DSIndex, diag_DC[site] );
	}
	SetSubTestNumber( SubTestNmbr[++DSIndex] );
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	//////////////////////////////////////////
	//	                         H H H
	//	                         A B C  R
	//	                       E |L|L|L S
	//                         N |A|B|C T
	dpinforce("ParallelPins", "1 000000 1", DIG_HI, DIG_LO, MS_ALL );
	lwait(100 );
	mask_all_faults();

	Read_Serial( DIAG_0 );
	Read_Serial( DIAG_1 );
	Read_Serial( DIAG_2 );
	Read_Serial( STATUS );
	Read_Serial( STATUS );

	FOR_EACH_SITE( site )
	{
		payload[site] = 0x100;	
	}
	serial_write( CONTROL, payload, CUSTOMER_WRITE );

	FOR_EACH_SITE( site )
	{
		payload[site] = 0x080;	
	}
	serial_write( CONFIG_5, payload, CUSTOMER_WRITE );
	lwait(2 MS);

	lwait(7 MS );

	qtmuarm		( QTMU_GP, "AUTO", 1, QTMU_EDGE, QTMU_POS );

	qtmumt		( QTMU_GP, QTMU_READTIME, 300000 , -1, -1, 1 );
	groupgetresults( diag_results_pulse_width, NUM_SITES );
	msScaleDataAll( 1E-6, diag_results_pulse_width, NUM_SITES );

	// Calculate the duty cycle in faulted mode
	FOR_EACH_SITE( site )
	{
		// DIAG_output_duty_cycle_no_fault
		diag_DC[site] = (diag_results_pulse_width[site].value/diag_results_period[site].value)*100;
		msLogResult( site, DSIndex, diag_DC[site] );
	}
	SetSubTestNumber( SubTestNmbr[++DSIndex] );
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	//Diag Clock division ratio

	//////////////////////////////////////////
	//	                         H H H
	//	                         A B C  R
	//	                       E |L|L|L S
	//                         N |A|B|C T
	dpinforce("ParallelPins", "1 000000 1", DIG_HI, DIG_LO, MS_ALL );
	lwait(100 );


	FOR_EACH_SITE( site )
	{
		payload[site] = 0x300;	
	}
	serial_write( CONTROL, payload, CUSTOMER_WRITE );

	qtmustart	( QTMU_GP, DP0_DIAG, QTMU_RCVH, QTMU_POS, 0, 10000, 0.0 );
	qtmustop	( QTMU_GP, DP0_DIAG, QTMU_RCVH, QTMU_POS, 1, 10000, 0.0 );

	qtmuarm( QTMU_GP, "AUTO", 1, QTMU_EDGE, QTMU_POS );
	lwait( 100 );

	qtmumt( QTMU_GP, QTMU_READFREQ, 600000 , -1, -1, 1 );	// 1 MS is enough for < 1000/1.5 MHz
	groupgetresults ( results, NUM_SITES );
	msScaleDataAll( 1000, results, NUM_SITES );	
	qtmuarm( QTMU_GP, "OFF", 1, QTMU_EDGE, QTMU_POS );
	dpinrcvset(DP0_DIAG, DPIN_OFF, 1.5, 1.0, MS_ALL );

	FOR_EACH_SITE(site)
	{
		results[site].value = (1E6 * 20) / results[site].value;
	}
	msLogResultAll( DSIndex++, results);
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	cbitopen( 40 );
	lwait(3 MS);

	//////////////////////////////////////////
	//	                         H H H
	//	                         A B C  R
	//	                       E |L|L|L S
	//                         N |A|B|C T
	dpinforce("ParallelPins", "1 000000 1", DIG_HI, DIG_LO, MS_ALL );
	lwait(100 );

	qmsset		( QMS2_GP, QMS_5V, QMS_100KHZ );

	FOR_EACH_SITE( site )
	{
		payload[site] = 0x200;	
	}
	serial_write( CONTROL, payload, CUSTOMER_WRITE );

	if(0)			//if( GetUserSwitch(GP2) )
	{
		qmsmv( QMS2_GP, QMS_PREC, 21, 5 );
		groupgetresults(Diag_temp_results, NUM_SITES);
		msScaleDataAll( 1E3, Diag_temp_results, NUM_SITES);
		msLogResultAll( DSIndex++, Diag_temp_results, NUM_SITES);	
		FOR_EACH_SITE(site)
		{
			v0C_diag[site] = Diag_temp_results[site].value;
		}
		DSIndex+=1;
		SetSubTestNumber( SubTestNmbr[DSIndex] );
	}
	else if( GetUserSwitch(GP3))
	{
		DSIndex+=1;
		SetSubTestNumber( SubTestNmbr[DSIndex] );

		qmsmv( QMS2_GP, QMS_PREC, 21, 5 );
		groupgetresults(Diag_temp_results, NUM_SITES);
		msScaleDataAll( 1E3, Diag_temp_results, NUM_SITES);
		msLogResultAll( DSIndex++, Diag_temp_results, NUM_SITES);
		FOR_EACH_SITE(site)
		{
			vambient_diag[site] = Diag_temp_results[site].value;
		}
	} 
	else 
	{
		DSIndex+=2;
		SetSubTestNumber( SubTestNmbr[DSIndex] );
	}

	if(temperature == HOT)
	{
		temp_gap = 150;
	} else if(temperature == ROOM)
	{
		temp_gap = 25;
	} else {
		temp_gap = 40;
	}

	FOR_EACH_SITE(site)
	{
		diag_temp_slope[site].value = (vambient_diag[site] - v0C_diag[site]) / temp_gap;
		msLogResult(site, DSIndex, diag_temp_slope[site].value);
	}
	DSIndex+=1;

	DSIndex+=2;
	SetSubTestNumber( SubTestNmbr[DSIndex] );

	//////////////////////////////////////////
	//	                         H H H
	//	                         A B C  R
	//	                       E |L|L|L S
	//                         N |A|B|C T
	dpinforce("ParallelPins", "1 000000 1", DIG_HI, DIG_LO, MS_ALL );	// Wake
	apu12set( APU_Sx_GP , APU12_FV, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	qmsset( QMS2_GP, QMS_OFF, QMS_100KHZ );
	cbitclose(	C40_DIAG_to_APU_QMS_or_DPIN,
				C34_SDO_to_QMS_DPIN_or_DPIN_via_BUFFER);
	cbitopen( C10_CSxM_to_AGND_or_APU );
	lwait(3 MS);


	/////////////////////////////////////////////////////////////////////////////////
	// Offline Verifications
	/////////////////////////////////////////////////////////////////////////////////
	if(location == PACKAGETEST)
	{
		dpinforce("DP13_GHX", "1", 2.5, DIG_LO, MS_ALL );
		cbitclose( C44_DPIN_to_GHx_GLx_CSAMP_or_SAL_SBL_SCL );
		gprclosek( GPK17_DPU13_SAL_COMP );
		lwait(3 MS);

		FOR_EACH_SITE( site )
		{
			payload[site] = 0x0;	//clear Mask
		}
		serial_write( MASK_0, payload, CUSTOMER_WRITE );
		serial_write( MASK_1, payload, CUSTOMER_WRITE );
		serial_write( MASK_2, payload, CUSTOMER_WRITE );

		Read_Serial( DIAG_0 );
		Read_Serial( DIAG_1 );
		Read_Serial( DIAG_2 );
		Read_Serial( STATUS );

		FOR_EACH_SITE( site )
		{
			payload[site] = 0x080;	//set YOC to test OC comparator
		}
		serial_write( VERIFY_COMMAND_1, payload, CUSTOMER_WRITE );

		lwait(1 MS );		//was 10mS

		Read_Serial( DIAG_2 );

		FOR_EACH_SITE( site )
		{
			part_data[site].register_readback = part_data[site].register_readback & 0xE; //AND with E to get only the OCL bits

			if( part_data[site].register_readback == 0xE )
				msLogResult( site, DSIndex, 1 );	//log passing value
			else
				msLogResult( site, DSIndex, 0 );
		}
		DSIndex++;
		if(fastBin()) return( msSiteStat( MS_ALL ) );

		FOR_EACH_SITE( site )
		{
			payload[site] = 0x000;	//clear
		}
		serial_write( VERIFY_COMMAND_1, payload, CUSTOMER_WRITE );

		FOR_EACH_SITE( site )
		{
			payload[site] = 0x200;	//YTW
		}
		serial_write( VERIFY_COMMAND_2, payload, CUSTOMER_WRITE );
		lwait(1 MS );

		Read_Serial( STATUS );

		FOR_EACH_SITE( site )
		{
			part_data[site].register_readback = part_data[site].register_readback & 0x200; //AND with 200 to get only the TW bit

			if( part_data[site].register_readback == 0x0200 )
				msLogResult( site, DSIndex, 1 );	//log passing value
			else
				msLogResult( site, DSIndex, 0 );
		}
		DSIndex++;
		if(fastBin()) return( msSiteStat( MS_ALL ) );

		FOR_EACH_SITE( site )
		{
			payload[site] = 0x0;	//clear Mask
		}
		serial_write( VERIFY_COMMAND_2, payload, CUSTOMER_WRITE );
		serial_write( MASK_0, payload, CUSTOMER_WRITE );
		serial_write( MASK_1, payload, CUSTOMER_WRITE );
		serial_write( MASK_2, payload, CUSTOMER_WRITE );

		Read_Serial( DIAG_0 );
		Read_Serial( DIAG_1 );
		Read_Serial( DIAG_2 );
		Read_Serial( STATUS );

		FOR_EACH_SITE( site )
		{
			payload[site] = 0x100;	//YOT
		}
		serial_write( VERIFY_COMMAND_2, payload, CUSTOMER_WRITE );
		lwait(1 MS );

		Read_Serial( STATUS );

		FOR_EACH_SITE( site )
		{
			part_data[site].register_readback = part_data[site].register_readback & 0x400; //AND with 400 to get only the OT bit

			if( part_data[site].register_readback == 0x400 )
				msLogResult( site, DSIndex, 1 );	//log passing value
			else
				msLogResult( site, DSIndex, 0 );
		}
		DSIndex++;
		if(fastBin()) return( msSiteStat( MS_ALL ) );

		FOR_EACH_SITE( site )
		{
			payload[site] = 0x000;	//Clear
		}
		serial_write( VERIFY_COMMAND_2, payload, CUSTOMER_WRITE );

		Read_Serial( DIAG_0 );
		Read_Serial( DIAG_1 );
		Read_Serial( DIAG_2 );
		Read_Serial( STATUS );

		FOR_EACH_SITE( site )
		{
			payload[site] = 0x004;	//YSU
		}
		serial_write( VERIFY_COMMAND_0, payload, CUSTOMER_WRITE );
		lwait(1 MS );

		Read_Serial( DIAG_2 );

		FOR_EACH_SITE( site )
		{
			part_data[site].register_readback = part_data[site].register_readback & 0x010; //AND with 10 to get only the VSU bit

			if( part_data[site].register_readback == 0x010 )
				msLogResult( site, DSIndex, 1 );	//log passing value
			else
				msLogResult( site, DSIndex, 0 );
		}
		DSIndex++;
		if(fastBin()) return( msSiteStat( MS_ALL ) );

		FOR_EACH_SITE( site )
		{
			payload[site] = 0x008;	//YSO
		}
		serial_write( VERIFY_COMMAND_0, payload, CUSTOMER_WRITE );
		lwait(1 MS );

		Read_Serial( DIAG_2 );

		FOR_EACH_SITE( site )
		{
			part_data[site].register_readback = part_data[site].register_readback & 0x020; //AND with 40 to get only the VSO bit

			if( part_data[site].register_readback == 0x020 )
				msLogResult( site, DSIndex, 1 );	//log passing value
			else
				msLogResult( site, DSIndex, 0 );
		}
		DSIndex++;
		if(fastBin()) return( msSiteStat( MS_ALL ) );

		FOR_EACH_SITE( site )
		{
			payload[site] = 0x040;	//YRU
		}
		serial_write( VERIFY_COMMAND_0, payload, CUSTOMER_WRITE );
		lwait(1 MS );

		Read_Serial( DIAG_1 );

		FOR_EACH_SITE( site )
		{
			part_data[site].register_readback = part_data[site].register_readback & 0x080; //AND with 80 to get only the VRU bit

			if( part_data[site].register_readback == 0x080 )
				msLogResult( site, DSIndex, 1 );	//log passing value
			else
				msLogResult( site, DSIndex, 0 );
		}
		DSIndex++;
		if(fastBin()) return( msSiteStat( MS_ALL ) );
		
		FOR_EACH_SITE( site )
		{
			payload[site] = 0x080;	//YRO
		}
		serial_write( VERIFY_COMMAND_0, payload, CUSTOMER_WRITE );
		lwait(1 MS );

		Read_Serial( DIAG_1 );

		FOR_EACH_SITE( site )
		{
			part_data[site].register_readback = part_data[site].register_readback & 0x100; //AND with 100 to get only the VRO bit

			if( part_data[site].register_readback == 0x0100 )
				msLogResult( site, DSIndex, 1 );	//log passing value
			else
				msLogResult( site, DSIndex, 0 );
		}
		DSIndex++;
		if(fastBin()) return( msSiteStat( MS_ALL ) );

		///////Verify that a fault can be reset
		FOR_EACH_SITE( site )
		{
			payload[site] = 0x000;	//YRO
		}
		serial_write( VERIFY_COMMAND_0, payload, CUSTOMER_WRITE );

		if( temperature == HOT )
		{
			FOR_EACH_SITE( site )
			{
				payload[site] = 0x040;	//mask TW
			}
			serial_write( MASK_2, payload, CUSTOMER_WRITE );
		}

		FOR_EACH_SITE( site )
		{
			payload[site] = 0x090;	//DOO=1 Offstate OL off, OLT3=1 (default)	turn off open load so there are no faults
		}
		serial_write( CONFIG_5, payload, CUSTOMER_WRITE );
		//lwait(1 MS );
		lwait(3 MS ); 
		Read_Serial( DIAG_0 );	//clear any faults
		Read_Serial( DIAG_1 );
		Read_Serial( DIAG_2 );
		Read_Serial( STATUS );
		//lwait(1 MS );
		lwait(3 MS ); 

		Read_Serial( DIAG_0 );	//read them back
		FOR_EACH_SITE( site )
		{
			faults[site] = part_data[site].register_readback; 
		}
		lwait(3 MS ); 
		Read_Serial( DIAG_1 );
		FOR_EACH_SITE( site )
		{
			faults[site] += part_data[site].register_readback; 
		}
		lwait(3 MS ); 
		Read_Serial( DIAG_2 );

		
		FOR_EACH_SITE( site )
		{
			faults[site] += part_data[site].register_readback; 
			if( faults[site] == 0 )
				msLogResult( site, DSIndex, 0 );	//log passing value
			else
				msLogResult( site, DSIndex, 1 );
		}
			
		
		DSIndex++;
		if(fastBin()) return( msSiteStat( MS_ALL ) );

		///////////////////////////////////////////
		//	                         H H H
		//	                         A B C  R
		//	                       E |L|L|L S
		//                         N |A|B|C T
		dpinforce("ParallelPins", "0 000000 0", DIG_HI, DIG_LO, MS_ALL );	
		lwait(2 MS);

		sp100setcapload( SPU3_UP4_VBB_S1_GP, SP_FV, 1.0, SP_100V, SP_100MA, 1.0 );//de-spike	
		lwait(1 MS );
		sp100setcapload	(SPU3_UP4_VBB_S1_GP, SP_FV, 0.0, SP_100V, SP_100MA, 2 );
		cbitclose( C57_Sx_to_PGND );
		lwait(3 MS );

		sp100set	(SPU3_UP4_VBB_S1_GP, SP_FV, vbb, SP_100V, SP_100MA );

		//////////////////////////////////////////
		//	                         H H H
		//	                         A B C  R
		//	                       E |L|L|L S
		//                         N |A|B|C T
		dpinforce("ParallelPins", "1 000000 1", DIG_HI, DIG_LO, MS_ALL );	// Wake 

		lwait(2 MS );

		mask_all_faults();

		FOR_EACH_SITE( site )
		{
			payload[site] = 0x000;	//Mask all Faults
		}
		serial_write( MASK_0, payload, CUSTOMER_WRITE );
		lwait(1 MS );


		//////////////////////////////////////////
		//	                         H H H
		//	                         A B C  R
		//	                       E |L|L|L S
		//                         N |A|B|C T
		dpinforce("ParallelPins", "1 101010 1", DIG_HI, DIG_LO, MS_ALL );	// Wake 

		FOR_EACH_SITE( site )
		{
			payload[site] = 0x002;	//YGU
		}
		serial_write( VERIFY_COMMAND_0, payload, CUSTOMER_WRITE );
		lwait(1 MS );

		Read_Serial( DIAG_0 );

		FOR_EACH_SITE( site )
		{
			faults[site] = part_data[site].register_readback & 0x02A; //AND with 02A to get only the VGS UV bits for H drivers
		}

		FOR_EACH_SITE( site )
		{
			payload[site] = 0x0;	//clear Mask
		}
		serial_write( VERIFY_COMMAND_0, payload, CUSTOMER_WRITE );

		Read_Serial( DIAG_0 );	//clear the fault

		//////////////////////////////////////////
		//	                         H H H
		//	                         A B C  R
		//	                       E |L|L|L S
		//                         N |A|B|C T
		dpinforce("ParallelPins", "1 010101 1", DIG_HI, DIG_LO, MS_ALL );	// Wake 

		lwait(1 MS );

		FOR_EACH_SITE( site )
		{
			payload[site] = 0x002;	//YGU
		}
		serial_write( VERIFY_COMMAND_0, payload, CUSTOMER_WRITE );
		lwait(1 MS );

		Read_Serial( DIAG_0 );

		
		lwait(1 MS );
		dpinforce("ParallelPins", "1 000000 1", DIG_HI, DIG_LO, MS_ALL );	// Wake 

		FOR_EACH_SITE( site )
		{
			payload[site] = 0x0;	//clear Mask
		}
		serial_write( VERIFY_COMMAND_0, payload, CUSTOMER_WRITE );
		serial_write( MASK_0, payload, CUSTOMER_WRITE );
		serial_write( MASK_1, payload, CUSTOMER_WRITE );
		serial_write( MASK_2, payload, CUSTOMER_WRITE );

		FOR_EACH_SITE( site )
		{
			faults[site] += part_data[site].register_readback & 0x015; //AND with 015 to get only the VGS UV bits for L drivers

			//part_data[site].register_readback = part_data[site].register_readback & 0x03F; //AND with 03F to get only the VGS UV bits

			if( faults[site] /*part_data[site].register_readback*/ == 0x03F )
				msLogResult( site, DSIndex, 1 );	//log passing value
			else
				msLogResult( site, DSIndex, 0 );
		}
		DSIndex++;
		if(fastBin()) return( msSiteStat( MS_ALL ) );

		///////////////////////////////////////////
		//	                         H H H
		//	                         A B C  R
		//	                       E |L|L|L S
		//                         N |A|B|C T
		dpinforce("ParallelPins", "0 000000 0", DIG_HI, DIG_LO, MS_ALL );
		lwait(2 MS);

		sp100setcapload( SPU3_UP4_VBB_S1_GP, SP_FV, 1.0, SP_100V, SP_100MA, 1.0 );//de-spike	
		lwait(1 MS );
		sp100setcapload	(SPU3_UP4_VBB_S1_GP, SP_FV, 0.0, SP_100V, SP_100MA, 1 );
		lwait(1 MS );

		sp100set	(SPU3_UP4_VBB_S1_GP, SP_FV, vbb, SP_100V, SP_100MA );

		//////////////////////////////////////////
		//	                         H H H
		//	                         A B C  R
		//	                       E |L|L|L S
		//                         N |A|B|C T
		dpinforce("ParallelPins", "1 000000 1", DIG_HI, DIG_LO, MS_ALL );	// Wake 
		lwait(1 MS );

		FOR_EACH_SITE( site )
		{
			payload[site] = 0x0;	//clear Mask
		}
		serial_write( MASK_0, payload, CUSTOMER_WRITE );
		serial_write( MASK_1, payload, CUSTOMER_WRITE );
		serial_write( MASK_2, payload, CUSTOMER_WRITE );

		Read_Serial( DIAG_0 );
		Read_Serial( DIAG_1 );
		Read_Serial( DIAG_2 );
		Read_Serial( STATUS );

		FOR_EACH_SITE( site )
		{
			payload[site] = 0x010;	//YLO
		}
		serial_write( VERIFY_COMMAND_0, payload, CUSTOMER_WRITE );
		lwait(1 MS );	//was 5mS

		Read_Serial( STATUS );

		FOR_EACH_SITE( site )
		{
			part_data[site].register_readback = part_data[site].register_readback & 0x0080; //AND with 0080 to get only the VLO bit

			if( part_data[site].register_readback == 0x0080 )
				msLogResult( site, DSIndex, 1 );	//log passing value
			else
				msLogResult( site, DSIndex, 0 );
		}
		DSIndex++;
		if(fastBin()) return( msSiteStat( MS_ALL ) );
		
		///////////////////////////////////////////
		//	                         H H H
		//	                         A B C  R
		//	                       E |L|L|L S
		//                         N |A|B|C T
		dpinforce("ParallelPins", "0 000000 0", DIG_HI, DIG_LO, MS_ALL );	
		lwait(2 MS);

		
		sp100setcapload( SPU3_UP4_VBB_S1_GP, SP_FV, 1.0, SP_100V, SP_100MA, 1.0 );//de-spike	
		lwait(1 MS );
		sp100setcapload	(SPU3_UP4_VBB_S1_GP, SP_FV, 0.0, SP_100V, SP_100MA, 1 );
		lwait(1 MS );

		sp100set	(SPU3_UP4_VBB_S1_GP, SP_FV, vbb, SP_100V, SP_100MA );

		//////////////////////////////////////////
		//	                         H H H
		//	                         A B C  R
		//	                       E |L|L|L S
		//                         N |A|B|C T
		dpinforce("ParallelPins", "1 000000 1", DIG_HI, DIG_LO, MS_ALL );	// Wake 

		lwait(1 MS );

		//FOR_EACH_SITE( site )
		//{
		//	payload[site] = 0x0;	//Set ESF = 0
		//}
		//serial_write( CONTROL, payload, CUSTOMER_WRITE );

		FOR_EACH_SITE( site )
		{
			payload[site] = 0x0 /*0x16F*/;	//Set FVBU = 0
		}
		serial_write( SOF_0, payload, CUSTOMER_WRITE );
		serial_write( SOF_1, payload, CUSTOMER_WRITE );

		mask_all_faults();

		FOR_EACH_SITE( site )
		{
			payload[site] = 0x37E;	//Mask all Faults except Booststrap UV
		}
		serial_write( MASK_2, payload, CUSTOMER_WRITE );
		lwait(1 MS );

		//////////////////////////////////////////
		//	                         H H H
		//	                         A B C  R
		//	                       E |L|L|L S
		//                         N |A|B|C T
		dpinforce("ParallelPins", "1 101010 1", DIG_HI, DIG_LO, MS_ALL );	// Wake 

		FOR_EACH_SITE( site )
		{
			payload[site] = 0x020;	//YBU
		}
		serial_write( VERIFY_COMMAND_0, payload, CUSTOMER_WRITE );
		lwait(3 MS );

		Read_Serial( DIAG_2 );
		Read_Serial( DIAG_2 );	//need to read twice??

		FOR_EACH_SITE( site )
		{
			part_data[site].register_readback = part_data[site].register_readback & 0x1C0; //AND with 1C to get only the Vx bits

			if( part_data[site].register_readback == 0x1C0 )
				msLogResult( site, DSIndex, 1 );	//log passing value
			else
				msLogResult( site, DSIndex, 0 );
		}
		DSIndex++;
		if(fastBin()) return( msSiteStat( MS_ALL ) );

		lwait(1 MS );
		dpinforce("ParallelPins", "1 000000 1", DIG_HI, DIG_LO, MS_ALL );	// Wake 

		FOR_EACH_SITE( site )
		{
			payload[site] = 0x0;	//clear Mask
		}
		serial_write( VERIFY_COMMAND_0, payload, CUSTOMER_WRITE );
		serial_write( MASK_0, payload, CUSTOMER_WRITE );
		serial_write( MASK_1, payload, CUSTOMER_WRITE );
		serial_write( MASK_2, payload, CUSTOMER_WRITE );

		/////////////////////////////////////////////
		////	                         H H H
		////	                         A B C  R
		////	                       E |L|L|L S
		////                         N |A|B|C T
		dpinforce("ParallelPins", "0 000000 0", DIG_HI, DIG_LO, MS_ALL );	
		lwait(2 MS);

		sp100setcapload( SPU3_UP4_VBB_S1_GP, SP_FV, 1.0, SP_100V, SP_100MA, 1.0 );//de-spike	
		lwait(1 MS );
		sp100setcapload	(SPU3_UP4_VBB_S1_GP, SP_FV, 0.0, SP_100V, SP_100MA, 1 );
		cbitopen( C57_Sx_to_PGND );
		lwait(3 MS );

		sp100set	(SPU3_UP4_VBB_S1_GP, SP_FV, vbb, SP_100V, SP_100MA );

		//////////////////////////////////////////
		//	                         H H H
		//	                         A B C  R
		//	                       E |L|L|L S
		//                         N |A|B|C T
		dpinforce("ParallelPins", "1 000000 1", DIG_HI, DIG_LO, MS_ALL );	// Wake 

		lwait(1 MS );
		
		//FOR_EACH_SITE( site )
		//{
		//	payload[site] = 0x0;	//Set ESF = 0
		//}
		//serial_write( CONTROL, payload, CUSTOMER_WRITE );

		FOR_EACH_SITE( site )
		{
			payload[site] = 0x0 /*0x16F*/;
		}
		serial_write( SOF_0, payload, CUSTOMER_WRITE );
		serial_write( SOF_1, payload, CUSTOMER_WRITE );

		FOR_EACH_SITE( site )
		{
			payload[site] = 0x0;	//Set Dead Time =0 
		}
		serial_write( CONFIG_0, payload, CUSTOMER_WRITE );

		mask_all_faults();

		FOR_EACH_SITE( site )
		{
			payload[site] = 0x380;	//Mask all Faults except VDS				
		}
		serial_write( MASK_1, payload, CUSTOMER_WRITE );
		lwait(1 MS );

		Read_Serial( DIAG_0 );
		Read_Serial( DIAG_1 );
		Read_Serial( DIAG_2 );
		Read_Serial( STATUS );

		lwait(1 MS );
		//////////////////////////////////////////
		//	                         H H H
		//	                         A B C  R
		//	                       E |L|L|L S
		//                         N |A|B|C T
		dpinforce("ParallelPins", "1 101010 1", DIG_HI, DIG_LO, MS_ALL );	// Wake 
		apu12set( APU_Sx_GP , APU12_FV, vbb, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );

		lwait(3 MS );

		Read_Serial( DIAG_1 );
		
		FOR_EACH_SITE( site )
		{
			payload[site] = 0x100;	//YDO
		}
		serial_write( VERIFY_COMMAND_0, payload, CUSTOMER_WRITE );
		lwait(1 MS );	//was 5mS
		apu12set( APU_Sx_GP , APU12_FV, 0.0, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );	//cause VDS Fault
		lwait(1 MS );	//was 5mS
		Read_Serial( DIAG_1 );
		Read_Serial( DIAG_1 );

		FOR_EACH_SITE( site )
		{
			payload[site] = 0x000;	//YDO
		}
		serial_write( VERIFY_COMMAND_0, payload, CUSTOMER_WRITE );
		lwait(1 MS );	//was 5mS

		FOR_EACH_SITE( site )
		{
			faults[site] = part_data[site].register_readback & 0x02A; //AND with 02A to get only the VDS bits for H drivers
		}
		dpinforce("ParallelPins", "1 000000 1", DIG_HI, DIG_LO, MS_ALL );	// Wake 
		Read_Serial( DIAG_1 );

		//////////////////////////////////////////
		//	                         H H H
		//	                         A B C  R
		//	                       E |L|L|L S
		//                         N |A|B|C T
		dpinforce("ParallelPins", "1 010101 1", DIG_HI, DIG_LO, MS_ALL );	// Wake 
		lwait(1 MS );	//was 5mS
		
		Read_Serial( DIAG_1 );
		
		FOR_EACH_SITE( site )
		{
			payload[site] = 0x100;	//YDO
		}
		serial_write( VERIFY_COMMAND_0, payload, CUSTOMER_WRITE );
		lwait(1 MS );	//was 5mS
		apu12set( APU_Sx_GP , APU12_FV, vbb, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );	//cause VDS Fault
		lwait(1 MS );	//was 5mS
		Read_Serial( DIAG_1 );
		Read_Serial( DIAG_1 );

		FOR_EACH_SITE( site )
		{
			payload[site] = 0x000;	//YDO
		}
		serial_write( VERIFY_COMMAND_0, payload, CUSTOMER_WRITE );
		
		lwait(1 MS );	//was 5mS
		dpinforce("ParallelPins", "1 000000 1", DIG_HI, DIG_LO, MS_ALL );	// Wake 

		FOR_EACH_SITE( site )
		{
			faults[site] += part_data[site].register_readback & 0x015; //AND with 015 to get only the VDS bits for L drivers

			//part_data[site].register_readback = part_data[site].register_readback & 0x03F; //AND with 03F to get only the VDS bits
			
			if( faults[site] /*part_data[site].register_readback*/ == 0x03F )
				msLogResult( site, DSIndex, 1 );	//log passing value
			else
				msLogResult( site, DSIndex, 0 );
		}
		DSIndex++;
		if(fastBin()) return( msSiteStat( MS_ALL ) );
		apu12set( APU_Sx_GP , APU12_OFF, 0.0, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );	//cause VDS Fault

		FOR_EACH_SITE( site )
		{
			payload[site] = 0x0;
		}
		serial_write( MASK_0, payload, CUSTOMER_WRITE );
		serial_write( MASK_1, payload, CUSTOMER_WRITE );
		serial_write( MASK_2, payload, CUSTOMER_WRITE );
		dpinforce("ParallelPins", "0 000000 1", DIG_HI, DIG_LO, MS_ALL );	// Wake 

		FOR_EACH_SITE( site )
		{
			payload[site] = 0x040; //YLU
		}
		serial_write( VERIFY_COMMAND_1, payload, CUSTOMER_WRITE );
		lwait(1 MS );

		Read_Serial( STATUS );
		Read_Serial( STATUS );

		FOR_EACH_SITE( site )
		{
			part_data[site].register_readback = part_data[site].register_readback & 0x010; //AND with 10 to get only the VLU bit

			if( part_data[site].register_readback == 0x010 )
				msLogResult( site, DSIndex, 1 );	//log passing value
			else
				msLogResult( site, DSIndex, 0 );
		}
		DSIndex++;
		if(fastBin()) return( msSiteStat( MS_ALL ) );

		FOR_EACH_SITE( site )
		{
			payload[site] = 0x000; //YLU
		}
		serial_write( VERIFY_COMMAND_1, payload, CUSTOMER_WRITE );
		
		Read_Serial( DIAG_0 );
		Read_Serial( DIAG_1 );
		Read_Serial( DIAG_2 );
		Read_Serial( STATUS );

		FOR_EACH_SITE( site )
		{
			payload[site] = 0x080; //YBR
		}
		serial_write( VERIFY_COMMAND_2, payload, CUSTOMER_WRITE );
		lwait(1 MS );

		Read_Serial( DIAG_1 );

		FOR_EACH_SITE( site )
		{
			part_data[site].register_readback = part_data[site].register_readback & 0x040; //AND with 40 to get only the VBR bit

			if( part_data[site].register_readback == 0x040 )
				msLogResult( site, DSIndex, 1 );	//log passing value
			else
				msLogResult( site, DSIndex, 0 );
		}
		DSIndex++;
		if(fastBin()) return( msSiteStat( MS_ALL ) );

		FOR_EACH_SITE( site )
		{
			payload[site] = 0x040; //YLS
		}
		serial_write( VERIFY_COMMAND_2, payload, CUSTOMER_WRITE );
		lwait(1 MS );

		Read_Serial( DIAG_0 );

		FOR_EACH_SITE( site )
		{
			part_data[site].register_readback = part_data[site].register_readback & 0x1C0; //AND with 1C to get only the LxD bits

			if( part_data[site].register_readback == 0x1C0 )
				msLogResult( site, DSIndex, 1 );	//log passing value
			else
				msLogResult( site, DSIndex, 0 );
		}
		DSIndex++;
		if(fastBin()) return( msSiteStat( MS_ALL ) );
	}
	else if(location == PROBETEST)
	{
		DSIndex+=15;
		SetSubTestNumber( SubTestNmbr[DSIndex] );
	}

	
		
	/////////////////////////////////////////////////////////////////////////////////
	// SPI Timing Parameters
	/////////////////////////////////////////////////////////////////////////////////

	if(location == PACKAGETEST)
	{ 
		cbitclose( C44_DPIN_to_GHx_GLx_CSAMP_or_SAL_SBL_SCL );
		gprclosek( GPK17_DPU13_SAL_COMP );
		lwait(3 MS);
		dpinforce("DP13_GHX", "1", 2.5, DIG_LO, MS_ALL );
	}
	else if(location == PROBETEST)
	{	
		apu12set( APU0_RESET_CS1O_GP, APU12_FV, 3.3, APU12_10V, APU12_1MA); //Use APU to wake device
		dpinforce("DP12_RST", "1", 1.5, DIG_LO, MS_ALL );
	}

	//Run the worst case timing, this is paramters A,B,C,D,E,J,K
	//currently F and H are loosened due to buffer delay and capactive charging effects
	mcurun( MCU_NOANALOG, "SPI_Timing", 1 );

	FOR_EACH_SITE(site)
	{
		num_fails = dpingetfaildata( DP4_SDO, FailData, 1, site );
		msLogResult( site, DSIndex, num_fails );
	}
	DSIndex++;
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	
	//dpinrcvset(DP1_STR, DPIN_RCV_IO, 3.3*0.9, 3.3*0.1, MS_ALL );
	dpinrcvset(DP4_SDO, DPIN_RCV_IO, DIG_HI*0.7, DIG_HI*0.1, MS_ALL );
	dpinrcvset(DP2_SCK, DPIN_RCV_IO, DIG_HI*0.5, DIG_HI*0.1, MS_ALL );
	qtmumode( QTMU_GP, QTMU_TIMER, QTMU_ARMOUTOFF );
	
	//Timing H rising
	qtmustart(	QTMU_GP, DP2_SCK, QTMU_RCVH, QTMU_NEG, 0, QTMU_NOFILTER, 0.0 );
	qtmustop(	QTMU_GP, DP4_SDO, QTMU_RCVH, QTMU_POS, 0, QTMU_NOFILTER, 0.0 );

	FOR_EACH_SITE( site )
	{
		sprintf( psq, "PSQ%d", site );
		qtmuarm( site, psq, 1, QTMU_EDGE, QTMU_POS );
	}

	mcurun(MCU_NOANALOG, "SPI_Timing_H_I" );

	qtmumt( QTMU_GP, QTMU_READTIME, 100, -1, -1, 1 );

	groupgetresults( results, NUM_SITES );

	//offset of buffer and site offset
	FOR_EACH_SITE( site )
	{
		if( cas == A891991_5_EV )
		{
			switch(site)
			{
				case 0:
					results[site].value-=30;
					break;

				case 1:
					results[site].value-=25;
					break;

				case 2:
					results[site].value-=25;
					break;

				case 3:
					results[site].value-=30;
					break;
			}
		}
		else if( cas == A891991_5_JP )
		{
			switch(site)
			{
				case 0:
					results[site].value-=20;
					break;

				case 1:
					results[site].value-=25; //10nS offset needed as seen during JP validation works
					break;

				case 2:
					results[site].value-=15;
					break;

				case 3:
					results[site].value-=20;
					break;
			}
		}

		else
		{
			switch(site)
			{
				case 0:
					results[site].value-=40;
					break;

				case 1:
					results[site].value-=35;
					break;

				case 2:
					results[site].value-=35;
					break;

				case 3:
					results[site].value-=40;
					break;
			}
		}
	}
	FOR_EACH_SITE(site) etsprintf("S%d %d\.%d %s %.6f\n", site + 1, TestNmbr[DSIndex],  SubTestNmbr[DSIndex], DLogDesc[DSIndex] , results[site].value );
	msLogResultAll( DSIndex++, results );
	if(fastBin()) return( msSiteStat( MS_ALL ) );
	
	//Timing I rising
	qtmustart(	QTMU_GP, DP2_SCK, QTMU_RCVH, QTMU_NEG, 0, QTMU_NOFILTER, 0.0 );
	qtmustop(	QTMU_GP, DP4_SDO, QTMU_RCVL, QTMU_POS, 0, QTMU_NOFILTER, 0.0 );

	FOR_EACH_SITE( site )
	{
		sprintf( psq, "PSQ%d", site );
		qtmuarm( site, psq, 1, QTMU_EDGE, QTMU_POS );
	}

	mcurun(MCU_NOANALOG, "SPI_Timing_H_I" );

	qtmumt( QTMU_GP, QTMU_READTIME, 100, -1, -1, 1 );
	groupgetresults( results, NUM_SITES );

	//offset of buffer and site offset
	FOR_EACH_SITE( site )
	{
		if( cas == A891991_5_EV )
		{
			switch(site)
			{
				case 0:
					results[site].value-=25;
					break;

				case 1:
					results[site].value-=20;
					break;

				case 2:
					results[site].value-=20;
					break;

				case 3:
					results[site].value-=25;
					break;
			}
		}
		else if( cas == A891991_5_JP )
		{
			switch(site)
			{
				case 0:
					results[site].value-=15;
					break;

				case 1:
					results[site].value-=20; //10nS offset needed as seen during JP validation works
					break;

				case 2:
					results[site].value-=10;
					break;

				case 3:
					results[site].value-=15;
					break;
			}
		}
		else
		{
			switch(site)
			{
				case 0:
					results[site].value-=35;
					break;

				case 1:
					results[site].value-=30;
					break;

				case 2:
					results[site].value-=30;
					break;

				case 3:
					results[site].value-=35;
					break;
			}
		}
	}
	
	FOR_EACH_SITE(site) etsprintf("S%d %d\.%d %s %.6f\n", site + 1, TestNmbr[DSIndex],  SubTestNmbr[DSIndex], DLogDesc[DSIndex] , results[site].value );
	msLogResultAll( DSIndex++, results );
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	dpinrcvset(DP4_SDO, DPIN_RCV_IO, DIG_HI*0.7, DIG_HI*0.3, MS_ALL );
	dpinrcvset(DP2_SCK, DPIN_RCV_IO, DIG_HI*0.5, DIG_HI*0.1, MS_ALL );

	//Timing H falling
	qtmustart(	QTMU_GP, DP2_SCK, QTMU_RCVH, QTMU_NEG, 0, QTMU_NOFILTER, 0.0 );
	qtmustop(	QTMU_GP, DP4_SDO, QTMU_RCVL, QTMU_NEG, 0, QTMU_NOFILTER, 0.0 );

	FOR_EACH_SITE( site )
	{
		sprintf( psq, "PSQ%d", site );
		qtmuarm( site, psq, 1, QTMU_EDGE, QTMU_POS );
	}

	mcurun(MCU_NOANALOG, "SPI_Timing_H_I_2" );

	qtmumt( QTMU_GP, QTMU_READTIME, 100, -1, -1, 1 );
	groupgetresults( results, NUM_SITES );

	//offset of buffer and site offset
	FOR_EACH_SITE( site )
	{
		if( cas == A891991_5_EV )
		{
			switch(site)
			{
				case 0:
					results[site].value-=35;
					break;

				case 1:
					results[site].value-=30;
					break;

				case 2:
					results[site].value-=30;
					break;

				case 3:
					results[site].value-=35;
					break;
			}
		}
		else if( cas == A891991_5_JP )
		{
			switch(site)
			{
				case 0:
					results[site].value-=25;
					break;

				case 1:
					results[site].value-=30; //10nS offset needed as seen during JP validation works
					break;

				case 2:
					results[site].value-=20;
					break;

				case 3:
					results[site].value-=25;
					break;
			}
		}
		else
		{
			switch(site)
			{
				case 0:
					results[site].value-=35;
					break;

				case 1:
					results[site].value-=30;
					break;

				case 2:
					results[site].value-=30;
					break;

				case 3:
					results[site].value-=35;
					break;
			}
		}
	}
	
	FOR_EACH_SITE(site) etsprintf("S%d %d\.%d %s %.6f\n", site + 1, TestNmbr[DSIndex],  SubTestNmbr[DSIndex], DLogDesc[DSIndex] , results[site].value );
	msLogResultAll( DSIndex++, results );
	if(fastBin()) return( msSiteStat( MS_ALL ) );
	
	//Timing I falling
	qtmustart(	QTMU_GP, DP2_SCK, QTMU_RCVH, QTMU_NEG, 0, QTMU_NOFILTER, 0.0 );
	qtmustop(	QTMU_GP, DP4_SDO, QTMU_RCVH, QTMU_NEG, 0, QTMU_NOFILTER, 0.0 );

	FOR_EACH_SITE( site )
	{
		sprintf( psq, "PSQ%d", site );
		qtmuarm( site, psq, 1, QTMU_EDGE, QTMU_POS );
	}

	mcurun(MCU_NOANALOG, "SPI_Timing_H_I_2" );

	qtmumt( QTMU_GP, QTMU_READTIME, 100, -1, -1, 1 );
	groupgetresults( results, NUM_SITES );

	//offset of buffer and site offset
	FOR_EACH_SITE( site )
	{
		if( cas == A891991_5_EV )
		{
			switch(site)
			{
				case 0:
					results[site].value-=25;
					break;

				case 1:
					results[site].value-=20;
					break;

				case 2:
					results[site].value-=22;
					break;

				case 3:
					results[site].value-=27;
					break;
			}
		}
		else if( cas == A891991_5_JP )
		{
			switch(site)
			{
				case 0:
					results[site].value-=15;
					break;

				case 1:
					results[site].value-=20; //10nS offset needed as seen during JP validation works
					break;

				case 2:
					results[site].value-=12;
					break;

				case 3:
					results[site].value-=17;
					break;
			}
		}
		else
		{
			switch(site)
			{
				case 0:
					results[site].value-=25;
					break;

				case 1:
					results[site].value-=20;
					break;

				case 2:
					results[site].value-=22;
					break;

				case 3:
					results[site].value-=27;
					break;
			}
		}

	}

	FOR_EACH_SITE(site) etsprintf("S%d %d\.%d %s %.6f\n", site + 1, TestNmbr[DSIndex],  SubTestNmbr[DSIndex], DLogDesc[DSIndex] , results[site].value );
	msLogResultAll( DSIndex++, results );
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	cbitopen(	C34_SDO_to_QMS_DPIN_or_DPIN_via_BUFFER );
	lwait(3 MS);

	if(location == PACKAGETEST)
	{ 
		cbitopen( C44_DPIN_to_GHx_GLx_CSAMP_or_SAL_SBL_SCL );
		lwait(3 MS);
		gpropenk( GPK17_DPU13_SAL_COMP );
		lwait(3 MS);
		dpinforce("DP13_GHX", "-", 2.5, DIG_LO, MS_ALL );
	}
	else if(location == PROBETEST)
	{	
		apu12set( APU0_RESET_CS1O_GP, APU12_FV, 0.0, APU12_10V, APU12_1MA); //Use APU to wake device
		apu12set( APU0_RESET_CS1O_GP, APU12_OFF, 0.0, APU12_10V, APU12_1MA); //Use APU to wake device
		dpinforce("DP12_RST", "-", 1.5, DIG_LO, MS_ALL );
	}

	/////////////////////////////////////////////////////////////////////////////////
	// Phase Settling
	/////////////////////////////////////////////////////////////////////////////////

	//////////////////////////////////////////
	//	                         H H H
	//	                         A B C  R
	//	                       E |L|L|L S
	//                         N |A|B|C T
	dpinforce("ParallelPins", "0 000000 0", DIG_HI, DIG_LO, MS_ALL );	// Sleep
	lwait(2 MS );	

	sp100setcapload( SPU3_UP4_VBB_S1_GP, SP_FV, 0.0, SP_100V, SP_100MA, 1.0 );	
	
	cbitclose(	C44_DPIN_to_GHx_GLx_CSAMP_or_SAL_SBL_SCL );	//DPIN to SxL
	gpropenm(	GPM_HCM15_to_H_only_or_H_and_L_GP );	
	gpropenk ( GPK_SPU2_to_GND_or_DIFF_GP );
	lwait(3 MS);


	matoff(MTX_SPU0H_GP,MTX1_VBRG_GP, FALSE );	
	matoff(MTX_SPU0H_GP,MTX3_MPU88A_L_DIF_HCM_GP, FALSE );
	matoff(MTX_SPU2L_GP,MTX3_MPU88A_L_DIF_HCM_GP, FALSE );
	matoff(MTX_SPU2H_GP,MTX2_MPU88A_H_HCM_GP, FALSE );

	//maton( MTX_SPU0H_GP, MTX1_VBRG_GP, FALSE );			//SPU0 to VBRG
	maton( MTX_SPU2H_GP, MTX2_MPU88A_H_HCM_GP, FALSE );	//SP2 to HCM
	lwait(1 MS );
	apu12set( APU_Sx_GP, APU12_FV, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );

	if( location == PACKAGETEST )
	{
		// Perform phase delay testing 
		PhasePropDelayTests( DSIndex, PhaseMonitorThres );
	}
	else if(location == PROBETEST)
	{
		DSIndex+=6;
		SetSubTestNumber( SubTestNmbr[DSIndex] );
	}
	//sp100set( SPU3_UP4_VBB_S1_GP, SP_FV, vbb_levels[0], SP_100V, SP_100MA );
	////sp100set( SPU0_MTX_VBRG_UP1_CA_GP, SP_FV, 4.5, SP_100V, SP_100MA );

	////////////////////////////////////////////
	////	                         H H H
	////	                         A B C  R
	////	                       E |L|L|L S
	////                         N |A|B|C T
	//dpinforce("ParallelPins", "1 000000 1", DIG_HI, DIG_LO, MS_ALL );	// Awake
	//lwait(1 MS );		

	////dspmode( SPU2_MTX_VREG_UP3_CC_GP, DSP_SP100, SP100_ON );

	//FOR_EACH_SITE( site )
	//{
	//	payload[site] = 0x040;		//32d shifted by 1 for Parity
	//}
	//serial_write( CONFIG_6, payload, CUSTOMER_WRITE );	

	//mcumode	(MCU_CH0, MCU_CLK, 2, MCU_CLKPSQ0, MCU_TRIGNORMAL, 0.0 );
	//mcuconnect( MCU_CH0,"GROUP%d", SPU2_MTX_VREG_UP3_CC_GP );
	////dpinperiod( (int)(MASTER_CLOCK_FREQ_50MHZ/(FREQ_5MHZ)) );
	//dpinperiod( 1 );//50MHz

	//DSIndex+= 60;
	//SetSubTestNumber( SubTestNmbr[DSIndex] );
	//
	////for( vbb_level = 5; vbb_level < 8/*10*/; vbb_level++ ) // This is the trim down coveage.
	//	for( vbb_level = 5; vbb_level < 10; vbb_level++ ) // This is the trim down coveage.
	//{
	//	sp100set( SPU3_UP4_VBB_S1_GP, SP_FV, vbb_levels[vbb_level], SP_100V, SP_100MA );

	//	
	//	if(vbb_level == 7)	//TTR Skip Datalogs for removed tests
	//	{
	//		DSIndex+=4;
	//		SetSubTestNumber( SubTestNmbr[DSIndex] );
	//	}
	//	
	//	if(vbb_level == 8)
	//	{
	//		vbb_level++;
	//		DSIndex+=16;
	//		SetSubTestNumber( SubTestNmbr[DSIndex] );
	//	}
	//	if(vbb_level == 9)	//TTR Skip Datalogs for removed tests
	//	{
	//		DSIndex+=8;
	//		SetSubTestNumber( SubTestNmbr[DSIndex] );
	//	}
	//
	//	for	(phase = 0; phase<3; phase++)
	//	{

	//		for( polarity_nontest=0; polarity_nontest<2; polarity_nontest++ )
	//		{
	//			if((vbb_level == 7) && (phase < 1))	//TTR Only test BC Rise/Fall, A High/Low at VBB = 5.5V
	//				{
	//					phase = 1;
	//				}
	//			if((vbb_level == 9) && (phase < 1))	//TTR Only test AC Rise/Fall, B High/Low at VBB = 4.5V
	//				{
	//					phase = 2;
	//				}

	//			switch (phase)
	//			{
	//				case 0:
	//						hcmuxon( MPU_HCM3_GP, HCMxA_Relay, HCMUX_RESET_ON, HCMUX_WAIT_OFF );	// SA spu2h
	//						hcmuxon( MPU_HCM3_GP, HCMxB_Relay, HCMUX_RESET_OFF, HCMUX_WAIT_OFF );	// SB spu2h
	//						apu12set( APU10_CA_SA_GP, APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	//						apu12set( APU11_CB_SB_GP, APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );

	//						if( polarity_nontest == 0 )
	//							apu12set( APU22_CC_SC_GP, APU12_FV, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	//						else
	//							apu12set( APU22_CC_SC_GP, APU12_FV, vbb_levels[vbb_level], APU12_10V, APU12_100MA, APU12_PIN_TO_VI );

	//						if((vbb_level == 5) && (polarity_nontest > 0))	//TTR Only test AB Rise/Fall, C High/Low at VBB = 6.5V
	//						{
	//							phase = 3;
	//						}


	//						break; 
	//				case 1:		
	//						hcmuxon( MPU_HCM3_GP, HCMxB_Relay, HCMUX_RESET_ON, HCMUX_WAIT_OFF );	// SB spu2h
	//						hcmuxon( MPU_HCM3_GP, HCMxC_Relay, HCMUX_RESET_OFF, HCMUX_WAIT_OFF );	// SC spu2h
	//						apu12set( APU11_CB_SB_GP, APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	//						apu12set( APU22_CC_SC_GP, APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );

	//						if( polarity_nontest == 0 )
	//							apu12set( APU10_CA_SA_GP, APU12_FV, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	//						else
	//							apu12set( APU10_CA_SA_GP, APU12_FV, vbb_levels[vbb_level], APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	//						
	//						if((vbb_level == 7) && (polarity_nontest > 0))	//TTR Only test BC Rise/Fall, A High/Low at VBB = 5.5V
	//						{
	//							phase = 3;
	//						}

	//						break; 
	//				case 2:	
	//						hcmuxon( MPU_HCM3_GP, HCMxA_Relay, HCMUX_RESET_ON, HCMUX_WAIT_OFF );	// SA spu2h
	//						hcmuxon( MPU_HCM3_GP, HCMxC_Relay, HCMUX_RESET_OFF, HCMUX_WAIT_OFF );	// SC spu2h
	//						apu12set( APU10_CA_SA_GP, APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	//						apu12set( APU22_CC_SC_GP, APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );

	//						if( polarity_nontest == 0 )
	//							apu12set( APU11_CB_SB_GP, APU12_FV, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	//						else
	//							apu12set( APU11_CB_SB_GP, APU12_FV, vbb_levels[vbb_level], APU12_10V, APU12_100MA, APU12_PIN_TO_VI );

	//						break; 
	//			}	// end switch(phase)
	//			
	//			for( polarity=0; polarity<2; polarity++ )
	//			{
	//			
	//				mcuconnect( MCU_CH0,"GROUP%d", SPU2_MTX_VREG_UP3_CC_GP );
	//	
	//				if( polarity == 0 )
	//					sp100set( SPU2_MTX_VREG_UP3_CC_GP, SP_DRV_16BIT_AWG, 0.0, SP_30V, SP_100MA );
	//				else
	//					sp100set( SPU2_MTX_VREG_UP3_CC_GP, SP_DRV_16BIT_AWG, vbb_levels[vbb_level], SP_30V, SP_100MA );

	//				sp100awgselect( SPU2_MTX_VREG_UP3_CC_GP, phase_xtalk_awg_name[vbb_level*2+polarity] );

	//				
	//				lwait(1 MS );

	//				mcurun( MCU_NOANALOG, "Phase_XTalk", 1 );

	//				
	//				FOR_EACH_SITE( site )
	//				{
	//					dpingetcapturedata(DP13_GHX, DPIN_CAPTDATA , 1000, pArray[site][0], site );
	//					dpingetcapturedata(DP14_GLX_SBL, DPIN_CAPTDATA , 1000, pArray[site][1], site );
	//					dpingetcapturedata(DP15_CSAMP_SDO2, DPIN_CAPTDATA , 1000, pArray[site][2], site );

	//					//find first transition on phase we are testing
	//					first = false; 
	//					idx=0;

	//					while( !first && idx<750 )
	//					{
	//						if( pArray[site][phase][idx] != pArray[site][phase][0] )
	//						{
	//							first = true;
	//							first_idx = idx;
	//						}
	//						else
	//							idx++;

	//					}
	//				
	//					//find last transition on any phase
	//					last = false; 
	//					idx=999;

	//					while( !last && idx>first_idx )
	//					{
	//						if( pArray[site][0][idx] != pArray[site][0][99] || pArray[site][1][idx] != pArray[site][1][99] || pArray[site][2][idx] != pArray[site][2][99] )
	//						{
	//							last = true;
	//							last_idx = idx;
	//						}
	//						else
	//							idx--;
	//					}

	//					if( last )	//there was a distrub
	//					{
	//						first_last_time[site] = (last_idx - first_idx )*0.02;		//last point of 'disturb' minus the first switch point, times the clock rate (20ns)

	//						if( first_last_time[site] < 0 )
	//							first_last_time[site] *= -1;
	//						else if( first_last_time[site] > 15 ) //these are oscillating
	//							first_last_time[site] = 99;


	//					}
	//					else		//else no disturb present
	//					{
	//						first_last_time[site] = 0;
	//						
	//					}
	//				}

	//				//if( polarity == 1 )
	//				//{
	//				//	sp100set( SPU2_MTX_VREG_UP3_CC_GP, SP_OFF, 0.0, SP_30V, SP_100MA );
	//				//	sp100adcmode( SPU2_MTX_VREG_UP3_CC_GP, SP_MV_OFF, SP_MI_OFF, 1 );
	//				//}
	//		
	//				mcuconnect( MCU_CHLOFF,"GROUP%d", SPU2_MTX_VREG_UP3_CC_GP );

	//				FOR_EACH_SITE( site )
	//				{
	//					msLogResult( site, DSIndex, first_last_time[site] );
	//				}
	//				DSIndex++;
	//				if(fastBin()) return( msSiteStat( MS_ALL ) );

	//			}//end of for( polarity

	//			switch (phase)
	//			{
	//				case 0:
	//						hcmuxoff( MPU_HCM3_GP, HCMxA_Relay, HCMUX_WAIT_ON );//hcmuxoff
	//						hcmuxoff( MPU_HCM3_GP, HCMxB_Relay, HCMUX_WAIT_ON );//hcmuxoff
	//						apu12set( APU10_CA_SA_GP, APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	//						apu12set( APU11_CB_SB_GP, APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	//						apu12set( APU22_CC_SC_GP, APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	//						break; 
	//				case 1:		
	//						hcmuxoff( MPU_HCM3_GP, HCMxB_Relay, HCMUX_WAIT_ON );//hcmuxoff
	//						hcmuxoff( MPU_HCM3_GP, HCMxC_Relay, HCMUX_WAIT_ON );//hcmuxoff
	//						apu12set( APU10_CA_SA_GP, APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	//						apu12set( APU11_CB_SB_GP, APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	//						apu12set( APU22_CC_SC_GP, APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	//						break; 
	//				case 2:	
	//						hcmuxoff( MPU_HCM3_GP, HCMxA_Relay, HCMUX_WAIT_ON );//hcmuxoff
	//						hcmuxoff( MPU_HCM3_GP, HCMxC_Relay, HCMUX_WAIT_ON );//hcmuxoff
	//						apu12set( APU10_CA_SA_GP, APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	//						apu12set( APU11_CB_SB_GP, APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	//						apu12set( APU22_CC_SC_GP, APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	//						break; 

	//			}	// end switch(phase)
	//		}
	//			
	//	}//end of for(phase

	//

	//if(vbb_level == 5)	//TTR Skip Datalogs for removed tests
	//	{
	//		DSIndex+=8;
	//	}
	//	SetSubTestNumber( SubTestNmbr[DSIndex] );

	//}

	//DSIndex += 72;	//TTR Skip texts for VBB = 8.9, 8.5, 7.5, 7.0, 6.5
	//SetSubTestNumber( SubTestNmbr[DSIndex] );
	//
	//for( vbb_level = 6; vbb_level < 10; vbb_level++ )
	//	{
	//	sp100set( SPU3_UP4_VBB_S1_GP, SP_FV, vbb_levels[vbb_level], SP_100V, SP_100MA );

	//	
	//	for	(phase = 0; phase<3; phase++)
	//	{

	//		for( polarity_nontest=0; polarity_nontest<2; polarity_nontest++ )
	//		{

	//			switch (phase)
	//			{
	//				case 0:
	//						hcmuxon( MPU_HCM3_GP, HCMxA_Relay, HCMUX_RESET_ON, HCMUX_WAIT_OFF );	// SA spu2h, OFF
	//						apu12set( APU10_CA_SA_GP, APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );

	//						if( polarity_nontest == 0 )
	//						{
	//							apu12set( APU22_CC_SC_GP, APU12_FV, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	//							apu12set( APU11_CB_SB_GP, APU12_FV, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );

	//						}
	//						else
	//						{
	//							apu12set( APU22_CC_SC_GP, APU12_FV, vbb_levels[vbb_level], APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	//							apu12set( APU11_CB_SB_GP, APU12_FV, vbb_levels[vbb_level], APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	//						}
	//						break; 
	//				case 1:		
	//						hcmuxon( MPU_HCM3_GP, HCMxB_Relay, HCMUX_RESET_ON, HCMUX_WAIT_OFF );	// SB spu2h, OFF
	//						apu12set( APU11_CB_SB_GP, APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );


	//						if( polarity_nontest == 0 )
	//						{
	//							apu12set( APU22_CC_SC_GP, APU12_FV, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	//							apu12set( APU10_CA_SA_GP, APU12_FV, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );

	//						}
	//						else
	//						{
	//							apu12set( APU22_CC_SC_GP, APU12_FV, vbb_levels[vbb_level], APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	//							apu12set( APU10_CA_SA_GP, APU12_FV, vbb_levels[vbb_level], APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	//						}
	//						break; 
	//				case 2:	
	//						hcmuxon( MPU_HCM3_GP, HCMxC_Relay, HCMUX_RESET_ON, HCMUX_WAIT_OFF );	// SC spu2h//OFF
	//						apu12set( APU22_CC_SC_GP, APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );

	//						if( polarity_nontest == 0 )
	//						{
	//							apu12set( APU11_CB_SB_GP, APU12_FV, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	//							apu12set( APU10_CA_SA_GP, APU12_FV, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );

	//						}
	//						else
	//						{
	//							apu12set( APU11_CB_SB_GP, APU12_FV, vbb_levels[vbb_level], APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	//							apu12set( APU10_CA_SA_GP, APU12_FV, vbb_levels[vbb_level], APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	//						}
	//						break; 
	//			}	// end switch(phase)
	//			
	//			for( polarity=0; polarity<2; polarity++ )
	//			{
	//				
	//				mcuconnect( MCU_CH0,"GROUP%d", SPU2_MTX_VREG_UP3_CC_GP );
	//				
	//				if( polarity == 0 )
	//					sp100set( SPU2_MTX_VREG_UP3_CC_GP, SP_DRV_16BIT_AWG, 0.0, SP_30V, SP_100MA );
	//				else
	//					sp100set( SPU2_MTX_VREG_UP3_CC_GP, SP_DRV_16BIT_AWG, vbb_levels[vbb_level], SP_30V, SP_100MA );

	//				sp100awgselect( SPU2_MTX_VREG_UP3_CC_GP, phase_xtalk_awg_name[vbb_level*2+polarity] );	

	//				lwait(1 MS );

	//				mcurun( MCU_NOANALOG, "Phase_XTalk", 1 );

	//				FOR_EACH_SITE( site )
	//				{
	//					dpingetcapturedata(DP13_GHX, DPIN_CAPTDATA , 1000, pArray[site][0], site );
	//					dpingetcapturedata(DP14_GLX_SBL, DPIN_CAPTDATA , 1000, pArray[site][1], site );
	//					dpingetcapturedata(DP15_CSAMP_SDO2, DPIN_CAPTDATA , 1000, pArray[site][2], site );

	//					//find first transition on phase we are testing
	//					first = false; 
	//					idx=0;

	//					while( !first && idx<750 )
	//					{
	//						if( pArray[site][phase][idx] != pArray[site][phase][0] )
	//						{
	//							first = true;
	//							first_idx = idx;
	//						}
	//						else
	//							idx++;

	//					}
	//				
	//					//find last transition on any phase
	//					last = false; 
	//					idx=999;

	//					while( !last && idx>first_idx )
	//					{
	//						if( pArray[site][0][idx] != pArray[site][0][99] || pArray[site][1][idx] != pArray[site][1][99] || pArray[site][2][idx] != pArray[site][2][99] )
	//						{
	//							last = true;
	//							last_idx = idx;
	//						}
	//						else
	//							idx--;
	//					}

	//					if( last )	//there was a distrub
	//					{
	//						first_last_time[site] = (last_idx - first_idx )*0.02;		//last point of 'disturb' minus the first switch point, times the clock rate (20ns)

	//						if( first_last_time[site] < 0 )
	//							first_last_time[site] *= -1;
	//						else if( first_last_time[site] > 15 ) //these are oscillating
	//							first_last_time[site] = 99;
	//						
	//					}
	//					else		//else no disturb present
	//					{
	//						first_last_time[site] = 0;
	//						
	//					}
	//				}

	//				//if( polarity == 1)
	//				//{
	//				//	sp100set( SPU2_MTX_VREG_UP3_CC_GP, SP_OFF, 0.0, SP_30V, SP_100MA );
	//				//	sp100adcmode( SPU2_MTX_VREG_UP3_CC_GP, SP_MV_OFF, SP_MI_OFF, 1 );
	//				//}
	//		
	//				//mcuconnect( MCU_CHLOFF,"GROUP%d, GROUP%d", SPU2_MTX_VREG_UP3_CC_GP, QMS2_GP );
	//				mcuconnect( MCU_CHLOFF,"GROUP%d", SPU2_MTX_VREG_UP3_CC_GP );

	//				FOR_EACH_SITE( site )
	//				{
	//					msLogResult( site, DSIndex, first_last_time[site] );
	//				}
	//				DSIndex++;
	//				if(fastBin()) return( msSiteStat( MS_ALL ) );

	//			}//end of for( polarity

	//			switch (phase)
	//			{
	//				case 0:
	//						hcmuxoff( MPU_HCM3_GP, HCMxA_Relay, HCMUX_WAIT_ON );
	//						apu12set( APU10_CA_SA_GP, APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	//						apu12set( APU11_CB_SB_GP, APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	//						apu12set( APU22_CC_SC_GP, APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	//						break; 
	//				case 1:		
	//						hcmuxoff( MPU_HCM3_GP, HCMxB_Relay, HCMUX_WAIT_ON );
	//						apu12set( APU10_CA_SA_GP, APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	//						apu12set( APU11_CB_SB_GP, APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	//						apu12set( APU22_CC_SC_GP, APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	//						break; 
	//				case 2:	
	//						hcmuxoff( MPU_HCM3_GP, HCMxC_Relay, HCMUX_WAIT_ON );
	//						apu12set( APU10_CA_SA_GP, APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	//						apu12set( APU11_CB_SB_GP, APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	//						apu12set( APU22_CC_SC_GP, APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	//						break; 

	//			}	// end switch(phase)
	//		}
	//	}//end of for(phase
	//			if(vbb_level == 6)
	//				vbb_level = 10;
	//	
	//		DSIndex+= 34;
	//			SetSubTestNumber(SubTestNmbr[DSIndex]);
	//}

	dspmode( SPU2_MTX_VREG_UP3_CC_GP, DSP_SP100, SP100_OFF );
	mcumode( MCU_CH0, MCU_CLK, int(MASTER_CLOCK_FREQ_50MHZ / 100000), MCU_CLKA, MCU_TRIGNORMAL, 0.0 );
	dpinperiod( (int)(MASTER_CLOCK_FREQ_50MHZ/(FREQ_10MHZ)) );
	sp100set( SPU2_MTX_VREG_UP3_CC_GP, SP_OFF, 0.0, SP_30V, SP_100MA );

	sp100set( SPU3_UP4_VBB_S1_GP, SP_FV, 0.0, SP_100V, SP_100MA );
	//sp100set( SPU0_MTX_VBRG_UP1_CA_GP, SP_FV, 0.0, SP_100V, SP_100MA );
	lwait(1 MS );
	sp100set( SPU3_UP4_VBB_S1_GP, SP_OFF, 0.0, SP_100V, SP_100MA );
	//sp100set( SPU0_MTX_VBRG_UP1_CA_GP, SP_OFF, 0.0, SP_100V, SP_100MA );
	
	cbitopen(	C20_QMS_MUX,
				C21_QMS_MUX,
				C44_DPIN_to_GHx_GLx_CSAMP_or_SAL_SBL_SCL );	//DPIN to SxL
	lwait(3 MS);
	/*qmspedestal	( QMS2_GP, QMS_PED_OFF, 1.95, QMS_0p9X );
	qmsadcmode	( QMS2_GP, QMS_ADC_OFF );
	qmsset		( QMS2_GP, QMS_OFF, QMS_4MHZ);*/

	/////////////////////////////////////////////////////////////////////////////////
	// cleanup
	/////////////////////////////////////////////////////////////////////////////////
	
	mcuconnect( MCU_CHLOFF, "GROUP%d", SPU2_MTX_VREG_UP3_CC_GP );

	qmsset		( QMS0_GP, QMS_OFF, QMS_400KHZ );
	qmsadcmode	( QMS0_GP, QMS_ADC_OFF );

	gpropenm (	GPM_MPU_to_GND_or_DIFF_GP );
	gpropenk ( GPK_SPU2_to_GND_or_DIFF_GP );			// float SPU2 
	lwait(3 MS);

	cbitopen(	C40_DIAG_to_APU_QMS_or_DPIN, 
				C38_MPUHL_QMS_to_MTX );
	cbitclose(	C57_Sx_to_PGND );
	cbitopen( C34_SDO_to_QMS_DPIN_or_DPIN_via_BUFFER );
	lwait(3 MS);
	
	matoff(MTX_SPU0H_GP,MTX1_VBRG_GP, FALSE );				// VBRG is ref point for STG
	matoff(MTX_SPU0H_GP,MTX3_MPU88A_L_DIF_HCM_GP, FALSE );	// LSSx via HCM is ref point for STB
	matoff(MTX_SPU2L_GP,MTX3_MPU88A_L_DIF_HCM_GP, FALSE );
	matoff(MTX_SPU2H_GP,MTX2_MPU88A_H_HCM_GP, FALSE );
	
	///////////////////////////////////////////
	//	                         H H H
	//	                         A B C  R
	//	                       E |L|L|L S
	//                         N |A|B|C T
	dpinforce("ParallelPins", "0 000000 0", DIG_HI, DIG_LO, MS_ALL );	// Wake 
	lwait(2 MS);

	sp100setcapload( SPU3_UP4_VBB_S1_GP, SP_FV, 1.0, SP_100V, SP_100MA, 1.0 );//de-spike	
	lwait(1 MS );
	sp100setcapload(SPU3_UP4_VBB_S1_GP, SP_FV, 0.0, SP_100V, SP_100MA, 2 );
	//apu12set(APU15_VREG_CP1_GP, APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	apu12set( APU_Sx_GP, APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );


	lwait(1 MS );
	cbitopen( 	C2_APU_to_Sx,
				C57_Sx_to_PGND,
				C7_2p2UF_to_BLEEDER_or_VBB,
				C11_2p2UF_to_BLEEDER_or_VREG);
	lwait(3 MS );
	//apu12set(APU15_VREG_CP1_GP, APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	sp100set(SPU3_UP4_VBB_S1_GP, SP_FV, vbb, SP_100V, SP_500MA );

	hcmuxoff( HCMUX_ALL, HCMUX_FS_ALL, HCMUX_WAIT_OFF );
	dpinviset( DP0_DIAG , DPIN_OFF, 3.3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	

	CPP_TT_LOGGING_v2(1, 0, _DSIndex, testName); //stop TestTime Logging
	delete[] testName; testName = NULL; // Good practice to prevent dangling pointers.

    return( msSiteStat( MS_ALL ) ); // Return w/status
} // END_ETS_PRGFLOW_FUNC

int	PhasePropDelayTests( int &DSIndex, PHASE_MONITOR_THRES_STRUCT data_struct[] )
{
	int				phase,
					site;

	double			vbb,
					rcv_lo,
					rcv_hi,
					DPIN_divider=0.5,
					//delay_slope,
					delay_total;

	RESULTS_STR		results_rising[3][NUM_SITES],
					results_falling[3][NUM_SITES];					
			
	// Connect the SA pin to SPU2 via MTX	
	hcmuxon(	MPU_HCM3_GP, HCMxA_Relay, HCMUX_RESET_ON, HCMUX_WAIT_OFF );		// HCM to SA
	lwait(3 MS );//lwait(1 MS );

	for( phase=0; phase<3; phase++ )
	{
		for( site=0; site<NUM_SITES; site++ )
		{
			SPU_slope_cal_data[site][phase].Vbblo=12.5;
			SPU_slope_cal_data[site][phase].Vbbhi=20.0;		// Not performed at this voltage...yet
		}
	}

	dpinviset( DP0_DIAG, DPIN_OFF, 0, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//this is a 2kOhm pullup to 3.3V
	dpinforce( DP15_CSAMP_SDO2, "-", DIG_HI, DIG_LO, MS_ALL );
	dpinforce( DP14_GLX_SBL, "-", DIG_HI, DIG_LO, MS_ALL );


	// Power up Vbb
	vbb=SPU_slope_cal_data[MS_SITE1][0].Vbblo;
	sp100set( SPU3_UP4_VBB_S1_GP, SP_FV, vbb, SP_100V, SP_100MA);	
	
	//////////////////////////////////////////
	//	                         H H H
	//	                         A B C  R
	//	                       E |L|L|L S
	//                         N |A|B|C T
	dpinforce("ParallelPins", "0 000000 1", DIG_HI, DIG_LO, MS_ALL );
	dpinforce( DP0_DIAG, "0", DIG_HI, DIG_LO, MS_ALL );	// Out of Sleep
	lwait(2 MS );	

	// Set dpin period to 100kHz
	dpinperiod( (int)(MASTER_CLOCK_FREQ_50MHZ/(100000)) );

	///////////////////////////////////////////////
	// SA rising threshold Vbb=12.5V
	///////////////////////////////////////////////
	phase=0;
	
	// Drive DIAG low to start
	dpinforce( DP0_DIAG, "0", DIG_HI, DIG_LO, MS_ALL );
	
	// Make sure SAL is low!!!
	sp100set( SPU2_MTX_VREG_UP3_CC_GP, SP_DRV_18BIT_AWG, 0, SP_30V, SP_1A );
	lwait(100 );

	// Load up the AWG pattern
	sp100set( SPU2_MTX_VREG_UP3_CC_GP, SP_DRV_18BIT_AWG, SX_DELAY_AWG_RISE_VBBLO_AWG_Data[0], SP_30V, SP_1A );
	sp100awgselect( SPU2_MTX_VREG_UP3_CC_GP, SX_DELAY_AWG_RISE_VBBLO_AWG );	
	
	// Setup the QTMU and levels
	qtmumode( QTMU_GP, QTMU_TIMER, QTMU_ARMOUTOFF );


	if( cas == A891991_3_JP || cas == A891991_3_EV )
	{
		rcv_lo = 0.5; //SPU_slope_cal_data[MS_SITE1][phase].DIAG_start_thres;				// should be the same for all sites
		rcv_hi = 1.5;
	}
	else
	{
		rcv_lo = 0.5; //SPU_slope_cal_data[MS_SITE1][phase].DIAG_start_thres;				// should be the same for all sites
		rcv_hi = 4.2;
	}

	dpinrcvset( DP0_DIAG, DPIN_RCV_IO, rcv_hi, rcv_lo, MS_ALL );	
	rcv_lo = 0.1;
	rcv_hi = 2.0;
	dpinrcvset( DP13_GHX, DPIN_RCV_IO, rcv_hi, rcv_lo, MS_ALL );				// SAL is relayed to GHx DPIN

	// May need to adjust filters...
	qtmustart( QTMU_GP, DP0_DIAG, QTMU_RCVH, QTMU_POS, 0, 50 , 0.0 );
	qtmustop( QTMU_GP, DP13_GHX, QTMU_RCVL, QTMU_POS, 0, 50 , 0.0 );
	qtmuarm( QTMU_GP, "AUTO", 1, QTMU_EDGE, QTMU_POS );

	// connect the clock channel
	mcuconnect( MCU_CH0, "GROUP%d", SPU2_MTX_VREG_UP3_CC_GP );
	lwait(4 MS );

	mcurun( PHASE_PROP_VBB_LO_SEQ, "Phase_Prop_Delay_trig", 1 );
	
	qtmumt( QTMU_GP, QTMU_READTIME, 1000 );
	groupgetresults( results_rising[0], NUM_SITES );
	
	// Dump the reuslts into the data structure and calculate the rise time
	FOR_EACH_SITE( site )
	{

		delay_total = SPU_slope_cal_data[site][phase].rising_trig_delay_Vbblo;

		// Offset the measured prop delay
		results_rising[0][site].value=results_rising[0][site].value-delay_total;

		//// Offset the measured prop delay
		//results_rising[0][site].value=results_rising[0][site].value-600;
	}
	msScaleDataAll( 1E-3, results_rising[0], NUM_SITES );	// Convert to uS

	///////////////////////////////////////////////
	// SA falling threshold Vbb=12.5V
	///////////////////////////////////////////////
	
	// Drive DIAG low to start
	dpinforce( DP0_DIAG, "0", DIG_HI, DIG_LO, MS_ALL );

	// Make sure SAL is high!!!
	sp100set( SPU2_MTX_VREG_UP3_CC_GP, SP_DRV_18BIT_AWG, vbb, SP_30V, SP_1A );
	lwait(100 );

	// Load up the AWG pattern
	sp100set( SPU2_MTX_VREG_UP3_CC_GP, SP_DRV_18BIT_AWG, SX_DELAY_AWG_FALL_VBBLO_AWG_Data[0], SP_30V, SP_1A );
	sp100awgselect( SPU2_MTX_VREG_UP3_CC_GP, SX_DELAY_AWG_FALL_VBBLO_AWG );	

	// May need to adjust filters...
	qtmustop( QTMU_GP, DP13_GHX, QTMU_RCVH, QTMU_NEG, 0, 50 , 0.0 );
	qtmuarm( QTMU_GP, "AUTO", 1, QTMU_EDGE, QTMU_POS );

	mcurun( PHASE_PROP_VBB_LO_SEQ, "Phase_Prop_Delay_trig", 1 );
	
	qtmumt( QTMU_GP, QTMU_READTIME, 1000 );
	groupgetresults( results_falling[0], NUM_SITES );

	// Dump the reuslts into the data structure and calculate the rise time
	FOR_EACH_SITE( site )
	{

		delay_total = SPU_slope_cal_data[site][phase].falling_trig_delay_Vbblo;

		// Offset the measured prop delay
		results_falling[0][site].value=results_falling[0][site].value-delay_total;
	}
	msScaleDataAll( 1E-3, results_falling[0], NUM_SITES );		// Convert to uS

	mcuconnect( MCU_CH0, "GROUP%d", SPU2_MTX_VREG_UP3_CC_GP );

	sp100set( SPU2_MTX_VREG_UP3_CC_GP, SP_OFF, 0, SP_30V, SP_1A );

	// Datalog the rising and falling threshold
	// PhasePropDelay_SA_rising_Vbb12p5
	msLogResultAll( DSIndex++, results_rising[0], NUM_SITES );

	// PhasePropDelay_SA_falling_Vbb12p5
	msLogResultAll( DSIndex++, results_falling[0], NUM_SITES );
	if (fastBin()) return( msSiteStat( MS_ALL ) );

	///////////////////////////////////////////////
	// SB falling threshold Vbb=12.5V
	///////////////////////////////////////////////
	phase=1;

	gprclosek( 18 );
	lwait(3 MS);

	hcmuxoff(	MPU_HCM3_GP, HCMxA_Relay, HCMUX_WAIT_OFF);						// HCM to SA
	hcmuxon(	MPU_HCM3_GP, HCMxB_Relay, HCMUX_RESET_ON, HCMUX_WAIT_OFF );		// HCM to SB
	lwait(1 MS );

	// Drive DIAG low to start
	dpinforce( DP0_DIAG, "0", DIG_HI, DIG_LO, MS_ALL );

	// Make sure SBL is high!!!
	sp100set( SPU2_MTX_VREG_UP3_CC_GP, SP_DRV_18BIT_AWG, vbb, SP_30V, SP_1A );
	lwait(100 );

	// Load up the AWG pattern
	sp100set( SPU2_MTX_VREG_UP3_CC_GP, SP_DRV_18BIT_AWG, SX_DELAY_AWG_FALL_VBBLO_AWG_Data[0], SP_30V, SP_1A );
	sp100awgselect( SPU2_MTX_VREG_UP3_CC_GP, SX_DELAY_AWG_FALL_VBBLO_AWG );	

	// Drive DIAG low to start
	dpinforce( DP0_DIAG, "0", DIG_HI, DIG_LO, MS_ALL );

	rcv_lo = 0.5;
	rcv_hi = 2.5;
	dpinrcvset( DP14_GLX_SBL, DPIN_RCV_IO, rcv_hi, rcv_lo, MS_ALL );	// SBL is relayed to GHx DPIN

	// May need to adjust filters...
	qtmustop( QTMU_GP, DP14_GLX_SBL, QTMU_RCVH, QTMU_NEG, 0, 10 , 0.0 );
	qtmuarm( QTMU_GP, "AUTO", 1, QTMU_EDGE, QTMU_POS );

	// connect the clock channel
	mcuconnect( MCU_CH0, "GROUP%d", SPU2_MTX_VREG_UP3_CC_GP );
	lwait(4 MS );

	mcurun( PHASE_PROP_VBB_LO_SEQ, "Phase_Prop_Delay_trig", 1 );
	
	qtmumt( QTMU_GP, QTMU_READTIME, 1000 );
	groupgetresults( results_falling[1], NUM_SITES );

	// Dump the reuslts into the data structure and calculate the rise time
	FOR_EACH_SITE( site )
	{

		delay_total = SPU_slope_cal_data[site][phase].falling_trig_delay_Vbblo; //Room Delay

		// Offset the measured prop delay
		results_falling[1][site].value=results_falling[1][site].value-delay_total;
	}
	msScaleDataAll( 1E-3, results_falling[1], NUM_SITES );		// Convert to uS

	///////////////////////////////////////////////
	// SB rising threshold Vbb=12.5V
	///////////////////////////////////////////////

	// Drive DIAG low to start
	dpinforce( DP0_DIAG, "0", DIG_HI, DIG_LO, MS_ALL );

	// Make sure SBL is low!!!
	sp100set( SPU2_MTX_VREG_UP3_CC_GP, SP_DRV_18BIT_AWG, 0, SP_30V, SP_1A );
	lwait(100 );

	// Load up the AWG pattern
	sp100set( SPU2_MTX_VREG_UP3_CC_GP, SP_DRV_18BIT_AWG, SX_DELAY_AWG_RISE_VBBLO_AWG_Data[0], SP_30V, SP_1A );
	sp100awgselect( SPU2_MTX_VREG_UP3_CC_GP, SX_DELAY_AWG_RISE_VBBLO_AWG );	

	rcv_lo = 0.5;
	rcv_hi = 2.0;
	dpinrcvset( DP14_GLX_SBL, DPIN_RCV_IO, rcv_hi, rcv_lo, MS_ALL );	// SBL is relayed to GHx DPIN

	// May need to adjust filters...
	qtmustop( QTMU_GP, DP14_GLX_SBL, QTMU_RCVL, QTMU_POS, 0, 50 , 0.0 );
	qtmuarm( QTMU_GP, "AUTO", 1, QTMU_EDGE, QTMU_POS );

	// connect the clock channel
	mcuconnect( MCU_CH0, "GROUP%d", SPU2_MTX_VREG_UP3_CC_GP );
	lwait(4 MS );

	mcurun( PHASE_PROP_VBB_LO_SEQ, "Phase_Prop_Delay_trig", 1 );
	
	qtmumt( QTMU_GP, QTMU_READTIME, 1000 );
	groupgetresults( results_rising[1], NUM_SITES );
	
	// Dump the reuslts into the data structure and calculate the rise time
	FOR_EACH_SITE( site )
	{

		delay_total = SPU_slope_cal_data[site][phase].rising_trig_delay_Vbblo;
		
		// Offset the measured prop delay
		results_rising[1][site].value=results_rising[1][site].value-delay_total;
	}
	msScaleDataAll( 1E-3, results_rising[1], NUM_SITES );	// Convert to uS

	mcuconnect( MCU_CH0, "GROUP%d", SPU2_MTX_VREG_UP3_CC_GP );

	sp100set( SPU2_MTX_VREG_UP3_CC_GP, SP_OFF, 0, SP_30V, SP_1A );

	// PhasePropDelay_SB_falling_Vbb12p5
	msLogResultAll( DSIndex++, results_falling[1], NUM_SITES );

	// PhasePropDelay_SB_rising_Vbb12p5
	msLogResultAll( DSIndex++, results_rising[1], NUM_SITES );
	if (fastBin()) return( msSiteStat( MS_ALL ) );

	gpropenk( 18 );
	lwait(3 MS);

	///////////////////////////////////////////////
	// SC rising threshold Vbb=12.5V
	///////////////////////////////////////////////
	phase=2;

	hcmuxoff(	MPU_HCM3_GP, HCMxB_Relay, HCMUX_WAIT_OFF);						// HCM to SB
	hcmuxon(	MPU_HCM3_GP, HCMxC_Relay, HCMUX_RESET_ON, HCMUX_WAIT_OFF );		// HCM to SC
	lwait(1 MS );

	// Drive DIAG low to start
	dpinforce( DP0_DIAG, "0", DIG_HI, DIG_LO, MS_ALL );

	// Make sure SCL is low!!!
	sp100set( SPU2_MTX_VREG_UP3_CC_GP, SP_DRV_18BIT_AWG, 0, SP_30V, SP_1A );
	lwait(100 );

	// Load up the AWG pattern
	sp100set( SPU2_MTX_VREG_UP3_CC_GP, SP_DRV_18BIT_AWG, SX_DELAY_AWG_RISE_VBBLO_AWG_Data[0], SP_30V, SP_1A );
	sp100awgselect( SPU2_MTX_VREG_UP3_CC_GP, SX_DELAY_AWG_RISE_VBBLO_AWG );	

	rcv_lo = 0.5;
	rcv_hi = 2.0;
	dpinrcvset( DP15_CSAMP_SDO2, DPIN_RCV_IO, rcv_hi, rcv_lo, MS_ALL );	// SCL is relayed to DPIN15

	// May need to adjust filters...
	qtmustop( QTMU_GP, DP15_CSAMP_SDO2, QTMU_RCVL, QTMU_POS, 0, 50 , 0.0 );
	qtmuarm( QTMU_GP, "AUTO", 1, QTMU_EDGE, QTMU_POS );

	// connect the clock channel
	mcuconnect( MCU_CH0, "GROUP%d", SPU2_MTX_VREG_UP3_CC_GP );
	lwait(4 MS );

	mcurun( PHASE_PROP_VBB_LO_SEQ, "Phase_Prop_Delay_trig", 1 );
	
	qtmumt( QTMU_GP, QTMU_READTIME, 1000 );
	groupgetresults( results_rising[2], NUM_SITES );
	
	// Dump the reuslts into the data structure and calculate the rise time
	FOR_EACH_SITE( site )
	{

		delay_total = SPU_slope_cal_data[site][phase].rising_trig_delay_Vbblo;

		// Offset the measured prop delay
		results_rising[2][site].value=results_rising[2][site].value-delay_total;
	}
	msScaleDataAll( 1E-3, results_rising[2], NUM_SITES );	// Convert to uS

	///////////////////////////////////////////////
	// SC falling threshold Vbb=12.5V
	///////////////////////////////////////////////

	// Drive DIAG low to start
	dpinforce( DP0_DIAG, "0", DIG_HI, DIG_LO, MS_ALL );

	// Make sure SCL is high!!!
	sp100set( SPU2_MTX_VREG_UP3_CC_GP, SP_DRV_18BIT_AWG, vbb, SP_30V, SP_1A );
	lwait(100 );

	// Load up the AWG pattern
	sp100set( SPU2_MTX_VREG_UP3_CC_GP, SP_DRV_18BIT_AWG, SX_DELAY_AWG_FALL_VBBLO_AWG_Data[0], SP_30V, SP_1A );
	sp100awgselect( SPU2_MTX_VREG_UP3_CC_GP, SX_DELAY_AWG_FALL_VBBLO_AWG );	

	// Drive DIAG low to start
	dpinforce( DP0_DIAG, "0", DIG_HI, DIG_LO, MS_ALL );

	// May need to adjust filters...
	qtmustop( QTMU_GP, DP15_CSAMP_SDO2, QTMU_RCVH, QTMU_NEG, 0, 50 , 0.0 );
	qtmuarm( QTMU_GP, "AUTO", 1, QTMU_EDGE, QTMU_POS );

	// connect the clock channel
	mcuconnect( MCU_CH0, "GROUP%d", SPU2_MTX_VREG_UP3_CC_GP );
	lwait(4 MS );

	mcurun( PHASE_PROP_VBB_LO_SEQ, "Phase_Prop_Delay_trig", 1 );
	
	qtmumt( QTMU_GP, QTMU_READTIME, 1000 );
	groupgetresults( results_falling[2], NUM_SITES );

	// Dump the reuslts into the data structure and calculate the rise time
	FOR_EACH_SITE( site )
	{

		delay_total = SPU_slope_cal_data[site][phase].falling_trig_delay_Vbblo;

		// Offset the measured prop delay
		results_falling[2][site].value=results_falling[2][site].value-delay_total;
	}
	msScaleDataAll( 1E-3, results_falling[2], NUM_SITES );		// Convert to uS


	mcuconnect( MCU_CH0, "GROUP%d", SPU2_MTX_VREG_UP3_CC_GP );

	sp100set( SPU2_MTX_VREG_UP3_CC_GP, SP_OFF, 0, SP_30V, SP_1A );

	qtmumode( QTMU_GP, QTMU_OFF, QTMU_ARMOUTOFF );
	lwait(100 );

	hcmuxoff(	MPU_HCM3_GP, HCMxC_Relay, HCMUX_WAIT_OFF);						// HCM to SC

	// PhasePropDelay_SC_rising_Vbb12p5
	msLogResultAll( DSIndex++, results_rising[2], NUM_SITES );

	// PhasePropDelay_SC_falling_Vbb12p5
	msLogResultAll( DSIndex++, results_falling[2], NUM_SITES );
	if (fastBin()) return( msSiteStat( MS_ALL ) );

	dpinperiod( (int)(MASTER_CLOCK_FREQ_50MHZ/(FREQ_10MHZ)) );

	dpinforce( DP0_DIAG, "-", DIG_HI, DIG_LO, MS_ALL );
	dpinforce( DP15_CSAMP_SDO2, "0", 2.5, 0, MS_ALL );

	return SUCCESS;
}




int	meas_Vds_qual_time( int &DSIndex )
{
	int					phase,
						site;

	double				vbb,
						//vbrg,
						gate_hi,
						gate_lo;

	char				*qtmu_start_chan[]	= {	DP13_GHX, DP14_GLX_SBL, DP13_GHX, DP14_GLX_SBL, DP13_GHX, DP14_GLX_SBL }; 

	RESULTS_STR			Vds_qual_time[NUM_SITES];

	///////////////////////////////////////////
	//	                         H H H
	//	                         A B C  R
	//	                       E |L|L|L S
	//                         N |A|B|C T
	//dpinforce("ParallelPins", "1 000000 0", DIG_HI, DIG_LO, MS_ALL );	// Wake 
	dpinforce( DP14_GLX_SBL, "-", DIG_HI, DIG_LO, MS_ALL );
	
	cbitclose(	C28_20X_DIVIDER_to_P_or_BYPASSED,
				C2_APU_to_Sx );
	lwait(3 MS );

	// Drop Vreg to Vbb
	apu12set(APU15_VREG_CP1_GP, APU12_FV, 12, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	// Reduce Vbb
	vbb=VBB_NOM;
	sp100set( SPU3_UP4_VBB_S1_GP, SP_FV, vbb, SP_100V, SP_100MA );
	//vbrg=vbb;
	//sp100set( SPU2_MTX_VREG_UP3_CC_GP, SP_FV, vbrg, SP_100V, SP_100MA );
	lwait(3 MS );

	apu12set( APU10_CA_SA_GP, APU12_OFF, 0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );		// SB
	apu12set( APU22_CC_SC_GP, APU12_FV, 0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );		// SC

	qtmumode( QTMU_GP, QTMU_TIMER, QTMU_ARMOUTOFF );
	lwait(2 MS );

	//dpinrcvset	( DP0_DIAG, DPIN_RCV_IO, 4.5, 0.5, MS_ALL );
	gate_hi = 3.2;
	gate_lo = 0.8;
	dpinrcvset( DP13_GHX , DPIN_RCV_IO, gate_hi, gate_lo, MS_ALL );
	dpinrcvset( DP14_GLX_SBL , DPIN_RCV_IO, gate_hi, gate_lo, MS_ALL );

	dpinperiod( (int)(MASTER_CLOCK_FREQ_50MHZ/(FREQ_1MHZ)));

	///////////////////////////////////////////
	//	                         H H H
	//	                         A B C  R
	//	                       E |L|L|L S
	//                         N |A|B|C T
	dpinforce("ParallelPins", "1 000000 1", DIG_HI, DIG_LO, MS_ALL );	// Wake 
	lwait(4 MS );

	// *****  VDS qualify time for high side drive ****
	mask_all_faults();
	
	for	(phase = 0; phase<3 ;phase++)
	{
		// Set Vds threshold to min value
		FOR_EACH_SITE( site )
		{
			payload[site] = 0x30;		//	this should be the default value = 24*50mV = 1.2V
		}
		serial_write( CONFIG_4, payload, CUSTOMER_WRITE );

		// CASE here select for phase	
		switch (phase)
		{
			case 0:	
				hcmuxon( MPU_HCM3_GP, HCMxA_Relay, HCMUX_RESET_ON, HCMUX_WAIT_ON );				// SA spu2h
				cbitclose(  C41_GHX_to_HCM_or_DPIN,
							C46_GLX_to_HCM_or_DPIN,
							C14_K15_to_NC_GHB_or_GHA_GHC,
							C16_K17_to_NC_GLB_or_GLA_GLC );
				lwait(3 MS );//lwait(1 MS );

				FOR_EACH_SITE( site )
				{
					payload[site] = 0x37A;	//Mask all Faults except VDS on GHA				
				}
				serial_write( MASK_1, payload, CUSTOMER_WRITE );
				break; 
			case 1:		
				hcmuxoff( MPU_HCM3_GP, HCMxA_Relay, HCMUX_WAIT_OFF);				// SA spu2h
				cbitopen(	C14_K15_to_NC_GHB_or_GHA_GHC,
							C16_K17_to_NC_GLB_or_GLA_GLC );
				cbitclose(	C17_NC_GLB_or_GLA_GLC_to_DPIN,
							C15_NC_GHB_or_GHA_GHC_to_DPIN );
				lwait(3 MS );
				// Set SA to GND, turn off resource to SB
				apu12set( APU10_CA_SA_GP, APU12_FV, 0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );		// SA
				apu12set( APU11_CB_SB_GP, APU12_OFF, 0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );		// SB					
				hcmuxon( MPU_HCM3_GP, HCMxB_Relay, HCMUX_RESET_ON, HCMUX_WAIT_ON );				// SB spu2h
				lwait(1 MS );

				FOR_EACH_SITE( site )
				{
					payload[site] = 0x36E;	//Mask all Faults except VDS on GHB				
				}
				serial_write( MASK_1, payload, CUSTOMER_WRITE );
				break; 
			case 2:	
				hcmuxoff( MPU_HCM3_GP, HCMxB_Relay, HCMUX_WAIT_OFF);				// SB spu2h

				apu12set( APU11_CB_SB_GP, APU12_FV, 0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );		// SB
				apu12set( APU22_CC_SC_GP, APU12_OFF, 0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );		// SC
				hcmuxon( MPU_HCM3_GP, HCMxC_Relay, HCMUX_RESET_ON, HCMUX_WAIT_ON );	// SC spu2h
				cbitclose(	C14_K15_to_NC_GHB_or_GHA_GHC,
							C16_K17_to_NC_GLB_or_GLA_GLC );
				lwait(3 MS );//lwait(1 MS );

				FOR_EACH_SITE( site )
				{
					payload[site] = 0x33E;	//Mask all Faults except VDS on GHC				
				}
				serial_write( MASK_1, payload, CUSTOMER_WRITE );
			break; 
		}	// end switch(phase)

		Read_Serial( DIAG_0 );
		Read_Serial( DIAG_1 );
		Read_Serial( DIAG_2 );
		Read_Serial( STATUS );

		lwait(100 );	
	
		// Set SPU above the VDS threshold
		sp100set( SPU0_MTX_VBRG_UP1_CA_GP, SP_FV, 0, SP_100V, SP_100MA );
		lwait(100 );	

		qtmustart	( QTMU_GP, qtmu_start_chan[phase*2], QTMU_RCVL, QTMU_POS, 0, 800, 0.0 );
		qtmustop	( QTMU_GP, qtmu_start_chan[phase*2], QTMU_RCVH, QTMU_NEG, 0, 500, 0.0 );

		qtmuarm		( QTMU_GP, "AUTO", 1, QTMU_EDGE, QTMU_POS );
		lwait( 4 MS);
		
		// CASE here
		switch (phase)
		{
			case 0:
					///////////////////////////////////////////
					//	                         H H H
					//	                         A B C  R
					//	                       E |L|L|L xS
					//                         N |A|B|C T
					dpinforce("ParallelPins", "1 100000 1", DIG_HI, DIG_LO, MS_ALL );	
					break; 
			case 1:		
					///////////////////////////////////////////
					//	                         H H H
					//	                         A B C  R
					//	                       E |L|L|L S
					//                         N |A|B|C T
					dpinforce("ParallelPins", "1 001000 1", DIG_HI, DIG_LO, MS_ALL );	
					break; 
			case 2:	
					///////////////////////////////////////////
					//	                         H H H
					//	                         A B C  R
					//	                       E |L|L|L S
					//                         N |A|B|C T
					dpinforce("ParallelPins", "1 000010 1", DIG_HI, DIG_LO, MS_ALL );	
					break; 
		}	// end switch(phase)

		qtmumt		( QTMU_GP, QTMU_READTIME, 2000 , -1, -1, 1 );
		groupgetresults( Vds_qual_time, NUM_SITES );
		msScaleDataAll( 1E-3, Vds_qual_time, NUM_SITES );	// in uS

		// VDS_fault_qual_time_GH<x>
		msLogResultAll(DSIndex++, Vds_qual_time, NUM_SITES);
		if(fastBin()) return( msSiteStat( MS_ALL ) );

		///////////////////////////////////////////
		//	                         H H H
		//	                         A B C  R
		//	                       E |L|L|L S
		//                         N |A|B|C T
		dpinforce("ParallelPins", "1 000000 1", DIG_HI, DIG_LO, MS_ALL );
		lwait(1 MS );
		sp100set( SPU0_MTX_VBRG_UP1_CA_GP, SP_OFF, 0.0, SP_10V, SP_20MA );
		lwait(1 MS );

		// *****  VDS qualify time for low side drive ****

		// Set Vds threshold to min value
		FOR_EACH_SITE( site )
		{
			payload[site] = (0x1 << 1);			
		}
		serial_write( CONFIG_3, payload, CUSTOMER_WRITE );

		// Mask all other faults
		switch (phase)
		{
			case 0:	
				FOR_EACH_SITE( site )
				{
					payload[site] = 0x37C;	//Mask all Faults except VDS on GLA				
				}
				serial_write( MASK_1, payload, CUSTOMER_WRITE );
				break; 
			case 1:
				FOR_EACH_SITE( site )
				{
					payload[site] = 0x374;	//Mask all Faults except VDS on GLB				
				}
				serial_write( MASK_1, payload, CUSTOMER_WRITE );
				break; 
			case 2:	
				FOR_EACH_SITE( site )
				{
					payload[site] = 0x354;	//Mask all Faults except VDS on GLC				
				}
				serial_write( MASK_1, payload, CUSTOMER_WRITE );
				break; 
		}	// end switch(phase)
		lwait(1 MS );

		Read_Serial( DIAG_0 );
		Read_Serial( DIAG_1 );
		Read_Serial( DIAG_2 );
		Read_Serial( STATUS );
	
		// Set SPU above the VDS threshold
		sp100set(SPU0_MTX_VBRG_UP1_CA_GP, SP_FV, 2.0, SP_100V, SP_10MA );

		qtmustart	( QTMU_GP, qtmu_start_chan[phase*2+1], QTMU_RCVL, QTMU_POS, 0, 800, 0.0 );
		qtmustop	( QTMU_GP, qtmu_start_chan[phase*2+1], QTMU_RCVH, QTMU_NEG, 0, 500, 0.0 );
		qtmuarm		( QTMU_GP, "AUTO", 1, QTMU_EDGE, QTMU_POS );
		lwait( 4 MS);
		
		// CASE here
		switch (phase)
		{
			case 0:
					///////////////////////////////////////////
					//	                         H H H
					//	                         A B C  R
					//	                       E |L|L|L S
					//                         N |A|B|C T
					dpinforce("ParallelPins", "1 010000 1", DIG_HI, DIG_LO, MS_ALL );	
					break; 
			case 1:		
					///////////////////////////////////////////
					//	                         H H H
					//	                         A B C  R
					//	                       E |L|L|L S
					//                         N |A|B|C T
					dpinforce("ParallelPins", "1 000100 1", DIG_HI, DIG_LO, MS_ALL );	
					break; 
			case 2:	
					///////////////////////////////////////////
					//	                         H H H
					//	                         A B C  R
					//	                       E |L|L|L S
					//                         N |A|B|C T
					dpinforce("ParallelPins", "1 000001 1", DIG_HI, DIG_LO, MS_ALL );	
					break; 
		}	// end switch(phase)

		qtmumt		( QTMU_GP, QTMU_READTIME, 200 , -1, -1, 1 );
		groupgetresults( Vds_qual_time, NUM_SITES );
		msScaleDataAll( 1E-3, Vds_qual_time, NUM_SITES );	// in uS

		// VDS_fault_qual_time_GL<x>
		msLogResultAll(DSIndex++, Vds_qual_time, NUM_SITES);
		if(fastBin()) return( msSiteStat( MS_ALL ) );

		///////////////////////////////////////////
		//	                         H H H
		//	                         A B C  R
		//	                       E |L|L|L S
		//                         N |A|B|C T
		dpinforce("ParallelPins", "1 000000 1", DIG_HI, DIG_LO, MS_ALL );
		lwait(1 MS );
		sp100set( SPU0_MTX_VBRG_UP1_CA_GP, SP_OFF, 0.0, SP_10V, SP_20MA );
		lwait(1 MS );

	}	// end of 	for	(phase = 0; phase<3 ;phase++)

	apu12set( APU10_CA_SA_GP, APU12_OFF, 0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );		// SB
	apu12set( APU11_CB_SB_GP, APU12_OFF, 0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );		// SB

	hcmuxoff( MPU_HCM3_GP, HCMxC_Relay, HCMUX_WAIT_OFF);	// SC spu2h
	cbitopen(	C2_APU_to_Sx,
				C41_GHX_to_HCM_or_DPIN,
				C46_GLX_to_HCM_or_DPIN,
				C14_K15_to_NC_GHB_or_GHA_GHC,
				C16_K17_to_NC_GLB_or_GLA_GLC,
				C17_NC_GLB_or_GLA_GLC_to_DPIN,
				C28_20X_DIVIDER_to_P_or_BYPASSED,
				C15_NC_GHB_or_GHA_GHC_to_DPIN );
	lwait(3 MS );
	qtmumode( QTMU_GP, QTMU_OFF, QTMU_ARMOUTOFF );

	return 1;
}

void disable_TopOff_Charge_Pump()
{
	int site;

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
		payload[site] = tm_tocp_disable;	//turn the CP off			
	}
	serial_write( TM_R1, payload, TEST_WRITE );
	lwait(1 MS);
}
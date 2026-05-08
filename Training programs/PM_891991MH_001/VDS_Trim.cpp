#include	"includes.h"

// Test Function: VDS_Trim
ETS_PRGFLOW_FUNC VDS_Trim( int DSIndex, LPCTSTR TestLabel )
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

	if( location == PACKAGETEST && temperature == COLD && limits == FT_LIMITS )
		return		( msSiteStat( MS_ALL ) );

	if( location == PACKAGETEST && temperature == ROOM && limits == CI_LIMITS )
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
			vreg		= 12.0;

	int		step		= 1,
			//temp_gap,
			//vcm,
			phase,
			site,
			//VT_setting,
			//VPT_setting,
			dss_divider,
			//vbb_step,
			//size, 
			//i,
			//faults[NUM_SITES], 
			//polarity,
			//idx,
			//first_idx,
			//last_idx,
			//vbb_level,
			//polarity_nontest,
			vds_trm;
			//vdsthx_code[NUM_SITES][3],
			//vdstlx_code[NUM_SITES][3];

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
			};
			//awg_name[50],
			//psq[10];

	//int		num_fails;   

	//INT64  pArray[NUM_SITES][3][1000]; 

	//bool	first, last;
	
	//PHASE_MONITOR_THRES_STRUCT	PhaseMonitorThres[NUM_SITES];
	
	ACCUMULATOR_STR accum[NUM_SITES];
					//apu_force_val_ISU[NUM_SITES*3];
					//apu_force_val_ISD[NUM_SITES*3];
	RESULTS_STR	//index[NUM_SITES],
				stgthreshold[NUM_SITES];
				//stbthreshold[NUM_SITES],
				//risethreshold[NUM_SITES],
				//fallthreshold[NUM_SITES], 
				//GHX_MI_pre[NUM_SITES*3],
				//GLX_MI_pre[NUM_SITES*3],
				//GHX_MI_post[NUM_SITES*3],
				//GLX_MI_post[NUM_SITES*3],
				//Sx_current[NUM_SITES*3],
				//diag_results_period[NUM_SITES],
				//diag_results_pulse_width[NUM_SITES],
				//Diag_temp_results[NUM_SITES];
				//diag_temp_slope[NUM_SITES];
	//RESULTS_STR results[NUM_SITES];

	DPIN_FAILSTR FailData[25];
	//apu12set(APU15_VREG_CP1_GP, APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );	//Orig
	apu12set(APU15_VREG_CP1_GP, APU12_FV, 15, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );	//Coach 05/17/18 Improve VBRG
	sp100setcapload(SPU3_UP4_VBB_S1_GP, SP_FV, 0.0, SP_100V, SP_100MA, 2 );
	lwait(1 MS );

	sp100set(SPU3_UP4_VBB_S1_GP, SP_OFF, 0.0, SP_100V, SP_500MA );
	gprclosem (	GPM_MPU_to_GND_or_DIFF_GP );
	gprclosek ( GPK_SPU2_to_GND_or_DIFF_GP );			// float SPU2 
	lwait(3 MS);

	cbitclose(	C40_DIAG_to_APU_QMS_or_DPIN,	//use DPIN for capture since there is no pullup
				C38_MPUHL_QMS_to_MTX );
	lwait(3 MS);			
	cbitopen(	C57_Sx_to_PGND,
				C36_BUFFER_OUTPUT_MUX,
				31);
	cbitclose(	C12_VBRG_to_VBB_or_MTX1	);

	cbitclose( C7_2p2UF_to_BLEEDER_or_VBB, C11_2p2UF_to_BLEEDER_or_VREG );
	lwait(3 MS);

	hcmuxoff( MPU_HCM1_GP, HCMUX_FS_ALL, HCMUX_WAIT_OFF );	// CA

	maton(MTX_SPU0H_GP,MTX1_VBRG_GP, FALSE );				// VBRG is ref point for STG
	maton(MTX_SPU0H_GP,MTX3_MPU88A_L_DIF_HCM_GP, FALSE );	// LSSx via HCM is ref point for STB
	maton(MTX_SPU2L_GP,MTX3_MPU88A_L_DIF_HCM_GP, FALSE );
	maton(MTX_SPU2H_GP,MTX2_MPU88A_H_HCM_GP, FALSE );

	sp100set(SPU0_MTX_VBRG_UP1_CA_GP, SP_FV, vbb, SP_100V, SP_100MA);	// VBRG
	sp100set(SPU3_UP4_VBB_S1_GP, SP_FV, vbb, SP_100V, SP_500MA );

	lwait(2 MS);
	
	///////////////////////////////////////////
	//	                         H H H
	//	                         A B C  R
	//	                       E |L|L|L S
	//                         N |A|B|C T
	dpinforce("ParallelPins", "1 000000 1", DIG_HI, DIG_LO, MS_ALL );	// Wake
	dpinforce("DP13_GHX", "1", 2.5, DIG_LO, MS_ALL );

	Read_Serial( DIAG_1 );	//clear fault
	Read_Serial( STATUS );	//clear fault

	//apu12set(APU15_VREG_CP1_GP, APU12_FV, vreg, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	///////////////////////////////////////////////////////////////////////////////
	// At each common mode voltage, test each phase Sx STG threshold, 3 vt settings
	///////////////////////////////////////////////////////////////////////////////
	dpinviset( DP0_DIAG , DPIN_LOAD, DIG_HI, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//this is a 2kOhm pullup to 3.3V
	//dpinlevel( DP0_DIAG, NULL, DIG_HI, DIG_LO, RCV_HI, RCV_LO, MS_ALL );

	vbrg = 10;
	vbb = 10;
	sp100setcapload(SPU0_MTX_VBRG_UP1_CA_GP, SP_FV, vbrg, SP_100V, SP_100MA, 2);
	sp100set(SPU3_UP4_VBB_S1_GP, SP_FV, vbb, SP_100V, SP_500MA );
	lwait(7 MS);
	hcmuxon( MPU_HCM3_GP, HCMxA_Relay, HCMUX_RESET_ON, HCMUX_WAIT_ON );	// SC spu2h
	sp100set(SPU2_MTX_VREG_UP3_CC_GP, SP_FVAWG, 0.0, SP_10V, SP_20MA );
	//sp100awgselect(SPU2_MTX_VREG_UP3_CC_GP, PHASE_STG_AWG_0V, 1, 0, AWG_STEP_STB_STG_SX , 0 );
	//namearray( PHASE_STG_AWG_N1P2V, NAMEARRAY_SP100_AWG, SPU2_MTX_VREG_UP3_CC_GP, 1 );

	//lwait(500 MS );	

	for	(phase = 0; phase<3 ;phase++)
	{

		hcmuxoff( MPU_HCM3_GP, HCMUX_FS_ALL, HCMUX_WAIT_OFF );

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

		//////////////////////////////////////////
		//	                         H H H
		//	                         A B C  R
		//	                       E |L|L|L S
		//                         N |A|B|C T
		dpinforce("ParallelPins", "1 000000 1", DIG_HI, DIG_LO, MS_ALL );	// Wake 
		sp100set(SPU2_MTX_VREG_UP3_CC_GP, SP_FV, 0.5, SP_10V, SP_20MA );

		lwait(1 MS );
		Read_Serial( DIAG_1 );	//clear fault
		Read_Serial( STATUS );	//clear fault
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
					dpinforce("ParallelPins", "1 100000 1", DIG_HI, DIG_LO, MS_ALL );	// Wake 
					Read_Serial( DIAG_1 );
					Read_Serial( STATUS );	//clear fault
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
					dpinforce("ParallelPins", "1 001000 1", DIG_HI, DIG_LO, MS_ALL );	// Wake 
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
					dpinforce("ParallelPins", "1 000010 1", DIG_HI, DIG_LO, MS_ALL );	// Wake 
					break; 
		}	// end switch(phase)

		target = 1200.0;//for aca and n=50mv
		FOR_EACH_SITE( site )
		{
			payload[site] = 0x30;			
		}
		serial_write( CONFIG_4, payload, CUSTOMER_WRITE );
		sp100set(SPU2_MTX_VREG_UP3_CC_GP, SP_FVAWG, PHASE_STG_AWG_N1P2V_Data[0], SP_10V, SP_20MA );

		lwait(1 MS );
		
		sp100awgselect(SPU2_MTX_VREG_UP3_CC_GP, PHASE_STG_AWG_N1P2V );
		namearray( PHASE_STG_AWG_N1P2V, NAMEARRAY_SP100_AWG, SPU2_MTX_VREG_UP3_CC_GP, 1 );
		
		mcuconnect	(MCU_CH0, "GROUP%d", SPU2_MTX_VREG_UP3_CC_GP);
		dss_divider = (int)(MASTER_CLOCK_FREQ_50MHZ/(100000));	//to match the analog frequency
		dpinperiod( dss_divider );
		lwait( 1 MS );
		mcurun	( STB_STG_SEQ ,"STG_STB",1);                   //response of fault STG on SA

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
		average(PHASE_STG_AWG_N1P2V, USE_ACCUM, USE_ACCUM);
		groupgetresults(stgthreshold, NUM_SITES);
		msScaleDataAll( -1, stgthreshold, NUM_SITES );		//positive volts for datalog
		msLogResultAll(DSIndex++, stgthreshold, NUM_SITES);
		msScaleDataAll( 1000, stgthreshold, NUM_SITES );	//mV for offset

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

////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////Trim Starts Here////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////

	//*********************** Use testmode *********************//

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

	//cbitclose(	C51_QMS_MUX	);			

	//FOR_EACH_SITE( site )
	//{
	//	payload[site] = en_ATB;	//ATB Enable		
	//}
	//serial_write( TM_R27, payload, TEST_WRITE );

	//FOR_EACH_SITE( site )
	//{
	//	payload[site] = tm_bandgap;	//mux out the BG on SAL
	//}
	//serial_write( TM_R28, payload, TEST_WRITE );

	//qmsset		( QMS0_GP, QMS_2V, QMS_100KHZ );

	FOR_EACH_SITE( site )
	{
		payload[site] = trim_bypass2;	//Enable trim simulations		
	}
	serial_write( TM_R10, payload, TEST_WRITE );

	for (phase = 0; phase<3 ;phase++)
	{
		hcmuxoff( MPU_HCM3_GP, HCMUX_FS_ALL, HCMUX_WAIT_OFF );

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

		for (vds_trm = 0; vds_trm<16; vds_trm++)
		{

			//////////////////////////////////////////
			//	                         H H H
			//	                         A B C  R
			//	                       E |L|L|L S
			//                         N |A|B|C T
			dpinforce("ParallelPins", "1 000000 1", DIG_HI, DIG_LO, MS_ALL );	// Wake 
			sp100set(SPU2_MTX_VREG_UP3_CC_GP, SP_FV, 0.5, SP_10V, SP_20MA );
			lwait(1 MS);

			Read_Serial( DIAG_1 );	//clear fault	
			mask_all_faults();

			lwait(2 MS);

			switch (phase)
			{
				case 0:
						FOR_EACH_SITE( site )
						{
							payload[site] = 0x37A;	//Mask all Faults except VDS on GHA				
						}
						serial_write( MASK_1, payload, CUSTOMER_WRITE );

						FOR_EACH_SITE( site )
						{
							payload[site] = MUX_VDS_UV_AHI | SDO_EN | MUX_ON_SDO;	
						}
						serial_write( TM_R0, payload, TEST_WRITE );

						lwait(2 MS );
						///////////////////////////////////////////
						//	                         H H H
						//	                         A B C  R
						//	                       E |L|L|L S
						//                         N |A|B|C T
						dpinforce("ParallelPins", "1 100000 1", DIG_HI, DIG_LO, MS_ALL );	// Wake

						FOR_EACH_SITE( site )
						{
							payload[site] = 6 << 1;					
						}
						serial_write( TM_R4, payload, CUSTOMER_WRITE );
						lwait(7 MS);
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
						dpinforce("ParallelPins", "1 001000 1", DIG_HI, DIG_LO, MS_ALL );	// Wake

						FOR_EACH_SITE( site )
						{
							payload[site] = vds_trm << 1;
						}
						serial_write( TM_R5, payload, CUSTOMER_WRITE );
				break;

				case 2:
						FOR_EACH_SITE( site )
						{
							payload[site] = vds_trm << 1;
						}
						serial_write( TM_R6, payload, CUSTOMER_WRITE );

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
						dpinforce("ParallelPins", "1 000010 1", DIG_HI, DIG_LO, MS_ALL );	// Wake
				break;
			}
			target = 1200.0;//for aca and n=50mv
			FOR_EACH_SITE( site )
			{
				payload[site] = 0x30;			
			}
			serial_write( CONFIG_4, payload, CUSTOMER_WRITE );
			sp100set(SPU2_MTX_VREG_UP3_CC_GP, SP_FVAWG, PHASE_STG_AWG_N1P2V_Data[0], SP_10V, SP_20MA );
			
			lwait(1 MS );
			
			sp100awgselect(SPU2_MTX_VREG_UP3_CC_GP, PHASE_STG_AWG_N1P2V );
			namearray( PHASE_STG_AWG_N1P2V, NAMEARRAY_SP100_AWG, SPU2_MTX_VREG_UP3_CC_GP, 1 );
			
			mcuconnect	(MCU_CH0, "GROUP%d", SPU2_MTX_VREG_UP3_CC_GP);
			dss_divider = (int)(MASTER_CLOCK_FREQ_50MHZ/(100000));	//to match the analog frequency
			dpinperiod( dss_divider );
			lwait( 1 MS );
			mcurun	( STB_STG_SEQ ,"STG_STB",1);                   //response of fault STG on SA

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
			average(PHASE_STG_AWG_N1P2V, USE_ACCUM, USE_ACCUM);
			groupgetresults(stgthreshold, NUM_SITES);
			msScaleDataAll( -1, stgthreshold, NUM_SITES );		//positive volts for datalog
			msLogResultAll(DSIndex++, stgthreshold, NUM_SITES);
			msScaleDataAll( 1000, stgthreshold, NUM_SITES );	//mV for offset
			
		}
		
	}	// end for(phase)

	sp100setcapload(SPU2_MTX_VREG_UP3_CC_GP, SP_OFF, PHASE_STG_AWG_N3V_Data[0], SP_10V, SP_20MA, 2 );
	hcmuxoff( MPU_HCM3_GP, HCMUX_FS_ALL, HCMUX_WAIT_OFF );
	//hcmuxoff( HCMUX_ALL, HCMUX_FS_ALL, HCMUX_WAIT_OFF );

	////now reset for STB
	/////////////////////////////////////////////
	////	                         H H H
	////	                         A B C  R
	////	                       E |L|L|L S
	////                         N |A|B|C T
	//dpinforce("ParallelPins", "0 000000 0", DIG_HI, DIG_LO, MS_ALL );	// Sleep
	//vbb		= VBB_MIN;
	//vbrg	= 7.0;
	//sp100set	(SPU2_MTX_VREG_UP3_CC_GP, SP_FV, 0.0, SP_10V, SP_20MA);		// Sx
	//sp100set	(SPU0_MTX_VBRG_UP1_CA_GP, SP_FV, 0.0, SP_100V, SP_100MA);	// VBRG
	//sp100setcapload	(SPU3_UP4_VBB_S1_GP, SP_FV, 0.0, SP_100V, SP_100MA, 2 );
	//lwait( 2 MS );
	////sp100set	(SPU3_UP4_VBB_S1_GP, SP_FV, vbb, SP_100V, SP_100MA );
	//sp100set	(SPU2_MTX_VREG_UP3_CC_GP, SP_OFF, 0.0, SP_10V, SP_10MA);		// Sx
	//sp100set	(SPU0_MTX_VBRG_UP1_CA_GP, SP_OFF, 0.0, SP_100V, SP_100MA);	// VBRG
	//hcmuxon( MPU_HCM3_GP, HCMxA_Relay, HCMUX_RESET_ON, HCMUX_WAIT_ON );	// SA spu2h
	//gprclosem(	GPM_HCM15_to_H_only_or_H_and_L_GP );	

	//cbitopen(	C5_APU_to_HA_LA_or_GHA_GLA,
	//			C52_APU_to_HB_LB_or_GHB_GLB,
	//			C53_APU_to_HC_LC_or_GHC_GLC,
	//			C57_Sx_to_PGND );
	//cbitclose( C58_LSSx_to_PGND );
	//maton(MTX_SPU0H_GP,MTX3_MPU88A_L_DIF_HCM_GP, FALSE );	


	//
	///*if( location == PACKAGETEST )*/
	//	cbitopen( C12_VBRG_to_VBB_or_MTX1 );			// VBRG back to VBB
	////else
	////	cbitclose( C12_VBRG_to_VBB_or_MTX1 );			// VBRG back to VBB

	//lwait( 3 MS);
	////sp100set	(SPU0_MTX_VBRG_UP1_CA_GP, SP_FVAWG, 0.0, SP_10V, SP_20MA);	//Sx
	////apu12set( APU12_LSSA_EPAD_GP, APU12_FV, 0, APU12_30V, APU12_1MA, APU12_PIN_TO_VI ); //Short AGND to PGND

	//vbrg = 50.0;
	//vbb = 50.0;
	////sp100setcapload(SPU0_MTX_VBRG_UP1_CA_GP, SP_FV, vbrg, SP_100V, SP_100MA, 2);
	//sp100set(SPU3_UP4_VBB_S1_GP, SP_FV, vbb, SP_100V, SP_500MA );
	//	
	//lwait(7 MS );

	//for	(phase = 0; phase<3 ;phase++)
	//{
	//	//////////////////////////////////////////
	//	//	                         H H H
	//	//	                         A B C  R
	//	//	                       E |L|L|L S
	//	//                         N |A|B|C T
	//	dpinforce("ParallelPins", "0 000000 1", DIG_HI, DIG_LO, MS_ALL );	// Wake 

	//	//lwait(1 MS );

	//	lwait(7 MS ); 


	//	FOR_EACH_SITE( site )
	//	{
	//		payload[site] = AOL_INACTIVE | DOO_INACTIVE;
	//	}
	//	serial_write( CONFIG_5, payload, CUSTOMER_WRITE );

	//	mask_all_faults();
	//	
	//	switch (phase)
	//	{
	//		case 0:	
	//			FOR_EACH_SITE( site )
	//			{
	//				payload[site] = 0x37C;	//Mask all Faults except VDS on GLA				
	//			}
	//			serial_write( MASK_1, payload, CUSTOMER_WRITE );
	//			hcmuxon( MPU_HCM3_GP, HCMxA_Relay, HCMUX_RESET_ON, HCMUX_WAIT_ON );	// SA spu2h
	//			break; 
	//		case 1:
	//			FOR_EACH_SITE( site )
	//			{
	//				payload[site] = 0x374;	//Mask all Faults except VDS on GLB				
	//			}
	//			serial_write( MASK_1, payload, CUSTOMER_WRITE );
	//			hcmuxon( MPU_HCM3_GP, HCMxB_Relay, HCMUX_RESET_ON, HCMUX_WAIT_ON );	// SB spu0h
	//			break; 

	//		case 2:	
	//			FOR_EACH_SITE( site )
	//			{
	//				payload[site] = 0x354;	//Mask all Faults except VDS on GLC				
	//			}
	//			serial_write( MASK_1, payload, CUSTOMER_WRITE );
	//			hcmuxon( MPU_HCM3_GP, HCMxC_Relay, HCMUX_RESET_ON, HCMUX_WAIT_ON );	// SC spu0h
	//			break; 
	//	}	// end switch(phase)

	//	lwait(1 MS );

	//	/////////////////////////////////////////
	//	//	                         H H H
	//	//	                         A B C  R
	//	//	                       E |L|L|L S
	//	//                         N |A|B|C T
	//	dpinforce("ParallelPins", "0 000000 1", DIG_HI, DIG_LO, MS_ALL );	// Wake 
	//	sp100set(SPU0_MTX_VBRG_UP1_CA_GP, SP_FVAWG, 0.0, SP_10V, SP_20MA );

	//	lwait(1 MS );
	//	Read_Serial( DIAG_1 );	//clear fault
	//	//Read_Serial( STATUS );	//clear fault 
	//		
	//	target = 1200.0;//for aca and n=50mv
	//	FOR_EACH_SITE( site )
	//	{
	//		payload[site] = 0x30;			
	//	}
	//	serial_write( CONFIG_3, payload, CUSTOMER_WRITE );
	//	sp100set(SPU2_MTX_VREG_UP3_CC_GP, SP_FVAWG, PHASE_STB_AWG_1P2V_Data[0], SP_10V, SP_20MA );

	//	switch (phase)
	//	{
	//		case 0:	
	//			///////////////////////////////////////////
	//			//	                         H H H
	//			//	                         A B C  R
	//			//	                       E |L|L|L S
	//			//                         N |A|B|C T
	//			dpinforce("ParallelPins", "1 010000 1", DIG_HI, DIG_LO, MS_ALL );	// Wake 
	//			break; 
	//		case 1:
	//			
	//			///////////////////////////////////////////
	//			//	                         H H H
	//			//	                         A B C  R
	//			//	                       E |L|L|L S
	//			//                         N |A|B|C T
	//			dpinforce("ParallelPins", "1 000100 1", DIG_HI, DIG_LO, MS_ALL );	// Wake 
	//			break; 

	//		case 2:	
	//		
	//			///////////////////////////////////////////
	//			//	                         H H H
	//			//	                         A B C  R
	//			//	                       E |L|L|L S
	//			//                         N |A|B|C T
	//			dpinforce("ParallelPins", "1 000001 1", DIG_HI, DIG_LO, MS_ALL );	// Wake 
	//			break; 
	//	}	// end switch(phase)

	//	lwait(1 MS );
	//	
	//	sp100awgselect(SPU0_MTX_VBRG_UP1_CA_GP, PHASE_STB_AWG_1P2V);
	//	namearray( PHASE_STB_AWG_1P2V, NAMEARRAY_SP100_AWG, SPU0_MTX_VBRG_UP1_CA_GP, 1 );
	//	
	//	mcuconnect	(MCU_CH0, "GROUP%d", SPU0_MTX_VBRG_UP1_CA_GP);
	//	dss_divider = (int)(MASTER_CLOCK_FREQ_50MHZ/(100000));	//to match the analog frequency
	//	dpinperiod( dss_divider );
	//	lwait( 1 MS );
	//	mcurun	( STB_STG_SEQ ,"STG_STB",1);                   //response of fault STG on SA

	//	dss_divider = (int)(MASTER_CLOCK_FREQ_50MHZ/(FREQ_10MHZ));	//to match the analog frequency
	//	dpinperiod( dss_divider );

	//	mcuconnect	(MCU_CHLOFF, "GROUP%d", SPU0_MTX_VBRG_UP1_CA_GP);
	//	////////////////////////////////////////////////////////////
	//	//	Find trip point
	//	////////////////////////////////////////////////////////////
	//	FOR_EACH_SITE(site)
	//	{
	//		dpingetfaildata( DP0_DIAG, FailData, 1, site );

	//		if( FailData[0].fail_step > AWG_STEP_STB_STG_SX ||FailData[0].fail_step < 1 )	//data is always in position 0
	//		{
	//			accum[site].start = 1; 
	//			accum[site].stop = 1;
	//		}
	//		else
	//		{
	//			accum[site].start = FailData[0].fail_step;	//data is always in position 0
	//			accum[site].stop = FailData[0].fail_step;
	//		}
	//	}

	//	////////////////////////////////////////////////////////////
	//	//	Get the AWG value at trip point, scale to mV and datalog
	//	////////////////////////////////////////////////////////////
	//	groupsetaccumulator(accum, NUM_SITES);
	//	average(PHASE_STB_AWG_1P2V, USE_ACCUM, USE_ACCUM);
	//	groupgetresults(stbthreshold, NUM_SITES);
	//	msLogResultAll(DSIndex++, stbthreshold, NUM_SITES); //V for datalog
	//	msScaleDataAll( 1000, stbthreshold, NUM_SITES );	//mV for offset

	//	////////////////////////////////////////////////////////////
	//	//	Datalog offset from VDSTH
	//	////////////////////////////////////////////////////////////
	//	FOR_EACH_SITE(site)
	//	{
	//		reading = stbthreshold[site].value - target;
	//		msLogResult( site, DSIndex, reading);
	//	}
	//	DSIndex++;
	//	if(fastBin()) return( msSiteStat( MS_ALL ) );

	//		///////////////////////////////////////////
	//	//	                         H H H
	//	//	                         A B C  R
	//	//	                       E |L|L|L S
	//	//                         N |A|B|C T
	//	dpinforce("ParallelPins", "1 000000 1", DIG_HI, DIG_LO, MS_ALL );
	//	lwait(1 MS );
	//	sp100set(SPU2_MTX_VREG_UP3_CC_GP, SP_OFF, 0.0, SP_10V, SP_20MA );
	//

	//}	// end for(phase)

	//sp100set	(SPU0_MTX_VBRG_UP1_CA_GP, SP_OFF, 0.0, SP_10V, SP_20MA);	//Sx
	//hcmuxoff( MPU_HCM3_GP, HCMUX_FS_ALL, HCMUX_WAIT_OFF );
	////apu12set( APU12_LSSA_EPAD_GP, APU12_OFF, 0, APU12_30V, APU12_1MA, APU12_PIN_TO_VI );

	/////////////////////////////////////////////////////////////////////////////////
	// cleanup
	/////////////////////////////////////////////////////////////////////////////////
	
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

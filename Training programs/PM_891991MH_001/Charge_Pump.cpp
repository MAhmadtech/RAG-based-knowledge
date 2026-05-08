#include	"includes.h"

// Test Function: Charge pump via test mode  (not conventional charge pump tests)
ETS_PRGFLOW_FUNC ChargePump( int DSIndex, LPCTSTR TestLabel )
{
	int _DSIndex = DSIndex;
	char* testName = ConvertTestLabeltoChar(TestLabel);
	
	if( location == PROBETEST && probe_pass == POSTBAKE )
		return		( msSiteStat( MS_ALL ) );

	if( location == PACKAGETEST && temperature == ROOM && limits == FT_LIMITS && !force_trim_pass )
		return		( msSiteStat( MS_ALL ) );

	CPP_TT_LOGGING_v2(1, 1, _DSIndex,testName); //start TestTime Logging

	int site;

	RESULTS_STR	SW_Ron[NUM_SITES], SW_ILim[NUM_SITES];

    SetTestNumber( TestNmbr[DSIndex] );
    SetSubTestNumber( SubTestNmbr[DSIndex] );

	if (0)        //GetUserSwitch(GP5) )
	{
		lwait(1000 MS);
	}
	
	if( stop_on_break )
		lwait(1 );


	if(0)
	{
		///////////////////////////////////////////
		//	                         H H H
		//	                         A B C  R
		//	                       E |L|L|L S
		//                         N |A|B|C T
		dpinforce("ParallelPins", "- ------ 0", DIG_HI, DIG_LO, MS_ALL );	// Sleep 

		hcmuxoff( HCMUX_ALL, HCMUX_FS_ALL, HCMUX_RESET_ON); //VREG

		sp100setcapload( SPU3_UP4_VBB_S1_GP, SP_FV, 0.0, SP_100V, SP_100MA, 2 );
		lwait(1 MS );

		cbitclose(	C7_2p2UF_to_BLEEDER_or_VBB,		// 2.2 uf cap on VBB, VREG
					C11_2p2UF_to_BLEEDER_or_VREG,
					C31_AMP_INPUTS_to_GND_DIV_or_APU,
					C0_APU_to_DIAG_or_CS1P,
					C38_MPUHL_QMS_to_MTX);			//MPU\QMS to MTX
		cbitopen(	C10_CSxM_to_AGND_or_APU );
		lwait(3 MS);

		gprclosem (	GPM_MPU_to_GND_or_DIFF_GP,			// Float MPU\HCM lines
					GPM_HCM13_to_H_only_or_H_and_L_GP,
					GPM_HCM15_to_H_only_or_H_and_L_GP );		
		gprclosek(  GPK_SPU2_to_GND_or_DIFF_GP );			// float SPU2
		lwait(3 MS);

		maton( MTX_SPU2H_GP, MTX2_MPU88A_H_HCM_GP, FALSE );
		maton( MTX_SPU2L_GP, MTX3_MPU88A_L_DIF_HCM_GP, FALSE );
		lwait(2 MS);

		sp100set( SPU3_UP4_VBB_S1_GP, SP_FV, VBB_NOM, SP_30V, SP_100MA );
		apu12set( APU15_VREG_CP1_GP , APU12_FV, 12, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
		///////////////////////////////////////////
		//	                         H H H
		//	                         A B C  R
		//	                       E |L|L|L S
		//                         N |A|B|C T
		dpinforce("ParallelPins", "- ------ 1", DIG_HI, DIG_LO, MS_ALL );	// Wake 
		lwait(2 MS);


		//Testmode Access
		cbitopen(	C1_APU_to_STR_SDI_SCK_or_CS1M_CS2M_CP2 );
		lwait(3 MS);

		apu12set( APU20_SDI_CS2M_GP , APU12_FV, V_TM, APU_10V, APU_10MA, PIN_TO_VI );
		lwait(1 MS);

		apu12set( APU20_SDI_CS2M_GP , APU12_FV, 0, APU_10V, APU_10MA, PIN_TO_VI );
		lwait(1 MS); 
		
		apu12set( APU20_SDI_CS2M_GP , APU12_OFF, 0, APU_10V, APU_10MA, PIN_TO_VI );

		cbitclose( C1_APU_to_STR_SDI_SCK_or_CS1M_CS2M_CP2 );
		lwait(3 MS);

		Test_Mode_Key();	// unlock the test mode registers

		///////////////////////////////////////////////////////////////////////////////
		// SWB Resistance
		///////////////////////////////////////////////////////////////////////////////
		
		FOR_EACH_SITE( site )
		{
			payload[site] = VREG_CP_OFF;
		}
		serial_write( TM_R3, payload, TEST_WRITE );
		lwait(1 MS );

		sp100set( SPU3_UP4_VBB_S1_GP, SP_FV, 5.5, SP_30V, SP_100MA );
		apu12set( APU15_VREG_CP1_GP , APU12_FV, 7.5, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

		lwait(1 MS );

		hcmuxon( MPU_HCM3_GP, HCMxD_Relay, HCMUX_RESET_ON, HCMUX_WAIT_ON ); //VREG
		if( location == PACKAGETEST )
			hcmuxon( MPUH_HCM2_GP, HCMxD_Relay, HCMUX_RESET_ON, HCMUX_WAIT_ON ); //CP2	-- Note CP1 and CP2 are backwards on the Testboard
		else
			hcmuxon( MPUH_HCM0_GP, HCMxD_Relay, HCMUX_RESET_ON, HCMUX_WAIT_ON ); //CP2	-- Note CP1 and CP2 are backwards on the Testboard


		lwait(1 MS );

		FOR_EACH_SITE( site )
		{
			payload[site] = tm_bb_com_force0 | tm_bb_com_force1;
		}
		serial_write( TM_R3, payload, TEST_WRITE );

		lwait(1 MS );
		
		sp100set( SPU2_MTX_VREG_UP3_CC_GP, SP_FI, 10, SP_10V, SP_20MA );	//force 10mA
		lwait(1 MS );
		sp100mv( SPU2_MTX_VREG_UP3_CC_GP , SP_MV_1X, SP_MI_1X, 21, 5 );
		groupgetresults( SW_Ron, NUM_SITES );
		sp100set( SPU2_MTX_VREG_UP3_CC_GP, SP_OFF, 10, SP_10V, SP_20MA );	//force 10mA
		msScaleDataAll( 1/0.01, SW_Ron, NUM_SITES );
		
		msLogResultAll( DSIndex++, SW_Ron );
		if fastBin() return msSiteStat( MS_ALL );

		FOR_EACH_SITE( site )
		{
			payload[site] = VREG_CP_OFF;
		}
		serial_write( TM_R3, payload, TEST_WRITE );
		lwait(1 MS );

		hcmuxoff( MPU_HCM3_GP, HCMxD_Relay, HCMUX_WAIT_ON ); //VREG
		hcmuxoff( MPUH_HCM2_GP, HCMxD_Relay, HCMUX_WAIT_ON ); //CP2

		lwait(1 MS );

		///////////////////////////////////////////////////////////////////////////////
		// SWE Resistance
		///////////////////////////////////////////////////////////////////////////////
		
		if( location == PACKAGETEST )
			hcmuxon( MPUH_HCM0_GP, HCMxD_Relay, HCMUX_RESET_ON, HCMUX_WAIT_ON ); //CP1	-- Note CP1 and CP2 are backwards on the Testboard
		else
			hcmuxon( MPUH_HCM2_GP, HCMxD_Relay, HCMUX_RESET_ON, HCMUX_WAIT_ON ); //CP1	-- Note CP1 and CP2 are backwards on the Testboard

		gpropenk(  GPK_SPU2_to_GND_or_DIFF_GP );		// ground SPU2

		lwait(3 MS );

		FOR_EACH_SITE( site )
		{
			payload[site] = tm_bb_com_force2;
		}
		serial_write( TM_R3, payload, TEST_WRITE );

		lwait(1 MS );
		
		//sp100set( SPU2_MTX_VREG_UP3_CC_GP, SP_FI, 10, SP_10V, SP_20MA );	//force 10mA orig
		sp100set( SPU2_MTX_VREG_UP3_CC_GP, SP_FI, 20, SP_10V, SP_20MA );	//force 10mA Coach change to 20 mA
		lwait(1 MS );
		sp100mv( SPU2_MTX_VREG_UP3_CC_GP , SP_MV_1X, SP_MI_1X, 21, 5 );
		groupgetresults( SW_Ron, NUM_SITES );
		//sp100set( SPU2_MTX_VREG_UP3_CC_GP, SP_OFF, 10, SP_10V, SP_20MA );	//force 10mA orig
		//msScaleDataAll( 1/0.01, SW_Ron, NUM_SITES );//orig
		sp100set( SPU2_MTX_VREG_UP3_CC_GP, SP_OFF, 20, SP_10V, SP_20MA );	//force 10mA Coach 
		msScaleDataAll( 1/0.02, SW_Ron, NUM_SITES );						//Coach 
		
		msLogResultAll( DSIndex++, SW_Ron );
		if fastBin() return msSiteStat( MS_ALL );

		FOR_EACH_SITE( site )
		{
			payload[site] = VREG_CP_OFF;
		}
		serial_write( TM_R3, payload, TEST_WRITE );
		lwait(1 MS );

		gprclosek(  GPK_SPU2_to_GND_or_DIFF_GP );		// float SPU2
		lwait(3 MS);
		hcmuxoff( MPUH_HCM0_GP, HCMxD_Relay, HCMUX_WAIT_ON ); //CP2

		lwait(1 MS );	

		///////////////////////////////////////////////////////////////////////////////
		// SWA+SWC Resistance
		///////////////////////////////////////////////////////////////////////////////
		
		hcmuxon( MPU_HCM1_GP, HCMxD_Relay, HCMUX_RESET_ON, HCMUX_WAIT_ON ); //VBB
		if( location == PACKAGETEST )
			hcmuxon( MPUH_HCM0_GP, HCMxD_Relay, HCMUX_RESET_ON, HCMUX_WAIT_ON ); //CP1	-- Note CP1 and CP2 are backwards on the Testboard
		else
			hcmuxon( MPUH_HCM2_GP, HCMxD_Relay, HCMUX_RESET_ON, HCMUX_WAIT_ON ); //CP1	-- Note CP1 and CP2 are backwards on the Testboard

		lwait(1 MS );

		FOR_EACH_SITE( site )
		{
			payload[site] = tm_bb_com_force0;
		}
		serial_write( TM_R3, payload, TEST_WRITE );

		lwait(1 MS );
		
		sp100set( SPU2_MTX_VREG_UP3_CC_GP, SP_FI, 10, SP_10V, SP_20MA );	//force 10mA
		lwait(1 MS );
		sp100mv( SPU2_MTX_VREG_UP3_CC_GP , SP_MV_1X, SP_MI_1X, 21, 5 );
		groupgetresults( SW_Ron, NUM_SITES );
		sp100set( SPU2_MTX_VREG_UP3_CC_GP, SP_OFF, 10, SP_10V, SP_20MA );	//force 10mA
		msScaleDataAll( 1/0.01, SW_Ron, NUM_SITES );
		
		msLogResultAll( DSIndex++, SW_Ron );
		if fastBin() return msSiteStat( MS_ALL );

		///////////////////////////////////////////////////////////////////////////////
		// SWA+SWC Saturation
		///////////////////////////////////////////////////////////////////////////////
		sp100set( SPU2_MTX_VREG_UP3_CC_GP, SP_FI, 50, SP_10V, SP_200MA );	//force 50mA
		lwait(1 MS );
		sp100mv( SPU2_MTX_VREG_UP3_CC_GP , SP_MV_1X, SP_MI_1X, 21, 5 );
		groupgetresults( SW_Ron, NUM_SITES );
		sp100set( SPU2_MTX_VREG_UP3_CC_GP, SP_OFF, 10, SP_10V, SP_20MA );	//force 50mA

		msLogResultAll( DSIndex++, SW_Ron );
		if fastBin() return msSiteStat( MS_ALL );

		FOR_EACH_SITE( site )
		{
			payload[site] = VREG_CP_OFF;
		}
		serial_write( TM_R3, payload, TEST_WRITE );
		lwait(1 MS );

		hcmuxoff( MPU_HCM1_GP, HCMxD_Relay, HCMUX_WAIT_ON ); //VREG
		hcmuxoff( MPUH_HCM0_GP, HCMxD_Relay, HCMUX_WAIT_ON ); //CP2

		lwait(1 MS );

		///////////////////////////////////////////////////////////////////////////////
		// SWA+SWD Resistance
		///////////////////////////////////////////////////////////////////////////////
		
		hcmuxon( MPU_HCM1_GP, HCMxD_Relay, HCMUX_RESET_ON, HCMUX_WAIT_ON ); //VBB
		if( location == PACKAGETEST )
			hcmuxon( MPUH_HCM2_GP, HCMxD_Relay, HCMUX_RESET_ON, HCMUX_WAIT_ON ); //CP2	-- Note CP1 and CP2 are backwards on the Testboard
		else
			hcmuxon( MPUH_HCM0_GP, HCMxD_Relay, HCMUX_RESET_ON, HCMUX_WAIT_ON ); //CP2	-- Note CP1 and CP2 are backwards on the Testboard


		lwait(1 MS );

		FOR_EACH_SITE( site )
		{
			payload[site] = tm_bb_com_force1;
		}
		serial_write( TM_R3, payload, TEST_WRITE );

		lwait(1 MS );
		
		sp100set( SPU2_MTX_VREG_UP3_CC_GP, SP_FI, 10, SP_10V, SP_20MA );	//force 10mA
		lwait(1 MS );
		sp100mv( SPU2_MTX_VREG_UP3_CC_GP , SP_MV_1X, SP_MI_1X, 21, 5 );
		groupgetresults( SW_Ron, NUM_SITES );
		sp100set( SPU2_MTX_VREG_UP3_CC_GP, SP_OFF, 10, SP_10V, SP_20MA );	//force 10mA
		msScaleDataAll( 1/0.01, SW_Ron, NUM_SITES );
		
		msLogResultAll( DSIndex++, SW_Ron );
		if fastBin() return msSiteStat( MS_ALL );


		///////////////////////////////////////////////////////////////////////////////
		// SWA Current Limit
		///////////////////////////////////////////////////////////////////////////////
		
		sp100set( SPU3_UP4_VBB_S1_GP, SP_FV, 12, SP_30V, SP_100MA );
		apu12set( APU15_VREG_CP1_GP , APU12_FV, 12, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
		
		sp100set( SPU2_MTX_VREG_UP3_CC_GP, SP_FVAWG, 0.0, SP_10V, SP_2A );
		sp100awgselect( SPU2_MTX_VREG_UP3_CC_GP, "SWA_ILim" );
		sp100adcmode( SPU2_MTX_VREG_UP3_CC_GP, SP_MV_OFF, SP_MI_1X, 1 );

		mcuconnect( MCLK_CH0, "GROUP%d", SPU2_MTX_VREG_UP3_CC_GP );
		dspmode( SPU2_MTX_VREG_UP3_CC_GP , DSP_SP100, SP100_ION );

		lwait(1 MS );
		mcurun( "SWA_ILim_SEQ", MCU_NODIGITAL );
		
		namearray( "SWA_ILIM_CAPT", NAMEARRAY_SP100_IADC_DSP, SPU2_MTX_VREG_UP3_CC_GP, 1 );

		dspaverage( "SWA_ILIM_CAPT", 80, 100 );
		groupgetresults( SW_ILim, NUM_SITES);

		dspmode( SPU2_MTX_VREG_UP3_CC_GP , DSP_SP100, SP100_OFF );
		mcuconnect( MCLK_CHLOFF,  "GROUP%d", SPU2_MTX_VREG_UP3_CC_GP );
		sp100adcmode( SPU2_MTX_VREG_UP3_CC_GP, SP_MV_OFF, SP_MI_OFF, 1 );
		sp100set( SPU2_MTX_VREG_UP3_CC_GP, SP_OFF, 0.0, SP_10V, SP_2A );

		msLogResultAll( DSIndex++, SW_ILim );
		if fastBin() return msSiteStat( MS_ALL );

		FOR_EACH_SITE( site )
		{
			payload[site] = VREG_CP_OFF;
		}
		serial_write( TM_R3, payload, TEST_WRITE );
		lwait(1 MS );

		hcmuxoff( MPU_HCM1_GP, HCMxD_Relay, HCMUX_WAIT_ON ); //VREG
		hcmuxoff( MPUH_HCM2_GP, HCMxD_Relay, HCMUX_WAIT_ON ); //CP2

		lwait(1 MS );	

	}

	///////////////////////////////////////////////////////////////////////////////
	// Cleanup
	///////////////////////////////////////////////////////////////////////////////

	apu12set( APU15_VREG_CP1_GP , APU12_OFF, 7.5, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

	///////////////////////////////////////////
	//	                         H H H
	//	                         A B C  R
	//	                       E |L|L|L S
	//                         N |A|B|C T
	dpinforce("ParallelPins", "- ------ 0", DIG_HI, DIG_LO, MS_ALL );	// Sleep 

	sp100setcapload( SPU3_UP4_VBB_S1_GP, SP_FV, 0.0, SP_100V, SP_100MA, 2 );
	lwait(1 MS );
	sp100setcapload( SPU3_UP4_VBB_S1_GP, SP_OFF, 0.0, SP_100V, SP_100MA, 2 );
	
	cbitopen(	C7_2p2UF_to_BLEEDER_or_VBB,		// 2.2 uf cap on VBB, VREG
				C11_2p2UF_to_BLEEDER_or_VREG,
				C31_AMP_INPUTS_to_GND_DIV_or_APU,
				C0_APU_to_DIAG_or_CS1P,
				C38_MPUHL_QMS_to_MTX);			//MPU\QMS to MTX
	cbitclose(	C10_CSxM_to_AGND_or_APU );
	lwait(3 MS);

	gpropenm (	GPM_MPU_to_GND_or_DIFF_GP,			// Float MPU\HCM lines
				GPM_HCM13_to_H_only_or_H_and_L_GP,
				GPM_HCM15_to_H_only_or_H_and_L_GP );		
	gpropenk(  GPK_SPU2_to_GND_or_DIFF_GP );			// float SPU2
	lwait(3 MS);
	
	matoff( MTX_SPU2H_GP, MTX2_MPU88A_H_HCM_GP, FALSE );
	matoff( MTX_SPU2L_GP, MTX3_MPU88A_L_DIF_HCM_GP, FALSE );

	lwait(2 MS);

	CPP_TT_LOGGING_v2(1, 0, _DSIndex, testName); //stop TestTime Logging
	delete[] testName; testName = NULL; // Good practice to prevent dangling pointers.

	return( msSiteStat( MS_ALL ) );
} // END_ETS_PRGFLOW_FUNC

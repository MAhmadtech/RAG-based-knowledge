#include	"includes.h"

// Test Function: Gate_RDSON
ETS_PRGFLOW_FUNC Gate_RDSON( int DSIndex, LPCTSTR TestLabel )
{

	int _DSIndex = DSIndex;
	char* testName = ConvertTestLabeltoChar(TestLabel);

	SetTestNumber( TestNmbr[DSIndex] );
    SetSubTestNumber( SubTestNmbr[DSIndex] );

	if( location == PROBETEST  && probe_pass == POSTBAKE )
		return( msSiteStat( MS_ALL ) );

	if( location == PACKAGETEST && temperature == ROOM && limits == FT_LIMITS  && !force_trim_pass )
		return		( msSiteStat( MS_ALL ) );

	CPP_TT_LOGGING_v2(1, 1, _DSIndex,testName); //start TestTime Logging

	if (0)        //GetUserSwitch(GP5) )
	{
		lwait(1000 MS);
	}

	if( stop_on_break )
		lwait(1 );
		
	int				GLx_output,
					GHx_output,
					site,
					Ref_SPU = SPU0_MTX_VBRG_UP1_CA_GP,
					Gate_SPU = SPU2_MTX_VREG_UP3_CC_GP;

	double			vbb			= VBB_NOM,
					vreg		= 12.0,	// was 13.0V
					i_max = 150,		// mA, spec condition
					//rdson[NUM_SITES],
					pulldown;

	/*char			*rdson_resp[11],
					*ph[] = {"A","B","C"},
					*up_dn[] = {"up","down"};*/

	RESULTS_STR results[NUM_SITES], results3[3*NUM_SITES]/*, results4[3*NUM_SITES]*/;

	cbitclose(	C49_HCM_to_SX_or_LSSX,
				C11_2p2UF_to_BLEEDER_or_VREG,
				C2_APU_to_Sx);
	lwait(3 MS);

	gprclosem (	GPM_MPU_to_GND_or_DIFF_GP,			// Float MPU\HCM lines
				GPM_HCM15_to_H_only_or_H_and_L_GP,
				GPM_HCM13_to_H_only_or_H_and_L_GP );		
	gprclosek(  GPK_SPU2_to_GND_or_DIFF_GP,			// float SPU2
				GPK_QMS2_to_GND_or_DIFF_GP );		// float QMS2
	lwait(3 MS);

	cbitclose(	C38_MPUHL_QMS_to_MTX,	//MPU\QMS to MTX
				C20_QMS_MUX,		//QMS2 to MTX
				C21_QMS_MUX,		//QMS2 to MTX
				C5_APU_to_HA_LA_or_GHA_GLA,
				C52_APU_to_HB_LB_or_GHB_GLB,
				C53_APU_to_HC_LC_or_GHC_GLC );

	cbitclose( C10_CSxM_to_AGND_or_APU );

	lwait(3 MS );

	maton(MTX_SPU0H_GP,MTX3_MPU88A_L_DIF_HCM_GP, FALSE );
	maton(MTX_SPU2L_GP,MTX3_MPU88A_L_DIF_HCM_GP, FALSE );
	maton(MTX_SPU2H_GP,MTX2_MPU88A_H_HCM_GP, FALSE );

	lwait(3 MS);	// for CBIT relays

	sp100set( SPU3_UP4_VBB_S1_GP, SP_FV, vbb, SP_100V, SP_100MA );
	lwait( 2 MS );

	dpinforce("DP15_CSAMP_SDO2", "0", 2.5, 0.0, MS_ALL );

	apu12set( APU_Sx_GP, APU12_FV, 0.0, APU12_10V, APU12_200MA, APU12_PIN_TO_VI );	//optorelay to ground is not strong enough to hold Sx at ground
	apu12set( APU_LSSX_GP, APU12_FV, 0.0, APU12_10V, APU12_200MA, APU12_PIN_TO_VI );	//optorelay to ground is not strong enough to hold LSSx at ground
	apu12set( APU15_VREG_CP1_GP, APU12_FV, vreg, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
		
	///////////////////////////////////////////
	//	                         H H H
	//	                         A B C  R
	//	                       E |L|L|L S
	//                         N |A|B|C T
	dpinforce("ParallelPins", "0 000000 1", DIG_HI, DIG_LO, MS_ALL );	// Wake 
	lwait(2 MS);
	mcuconnect	(MCU_CH0, "GROUP%d, GROUP%d",Gate_SPU, QMS2_GP );
	mcuconnect	(MCU_CH1, "HCMUX" );

	sp100set(Gate_SPU, SP_FIAWG, 0.0, SP_10V, SP_200MA );
	lwait(3 MS);
	qmsset		( QMS2_GP, QMS_5V, QMS_100KHZ );
	qmsadcmode	( QMS2_GP, QMS_ADC16 );

	sp100awgselect(Gate_SPU, RDSON_HCM_AWG1 );
	//namearray( RDSON_POS_AWG, NAMEARRAY_SP100_AWG, Gate_SPU, 1 );

	hcmuxacpselect( "PATTERN1ACP" , 0, 0, 0 );
	FOR_EACH_SITE( site )
	{
		payload[site] = VRG_11V /*| VIO_setting*/ | VPT_PHASE_DEFAULT;
	}
	serial_write( CONFIG_6, payload, CUSTOMER_WRITE );

	mask_all_faults();
	
	FOR_EACH_SITE( site )
	{
		payload[site] = 0x0;
	}
	serial_write( SOF_0, payload, CUSTOMER_WRITE );
	serial_write( SOF_1, payload, CUSTOMER_WRITE );
	
	///////////////////////////////////////////
	//	                         H H H
	//	                         A B C  R
	//	                       E |L|L|L S
	//                         N |A|B|C T
	dpinforce("ParallelPins", "1 000000 1", DIG_HI, DIG_LO, MS_ALL );	// Wake 
	lwait(3 MS);

	mcurun( RDSON_HCM_SEQ, "Rdson1" );
	
	namearray( "Rdson1 Capt", NAMEARRAY_QMS_DSP, QMS2_GP, 1 );
		
	hcmuxacpselect( "PATTERN2ACP" , 0, 0, 0 );
	sp100awgselect(Gate_SPU, RDSON_HCM_AWG2 );
	sp100set(Gate_SPU, SP_FIAWG, 0.0, SP_10V, SP_200MA );
	hcmuxacpselect( "PATTERN2ACP" , 0, 0, 0 );

	///////////////////////////////////////////
	//	                         H H H
	//	                         A B C  R
	//	                       E |L|L|L S
	//                         N |A|B|C T
	dpinforce("ParallelPins", "1 000000 1", DIG_HI, DIG_LO, MS_ALL );	// Wake 
	lwait(2 MS);
	cbitopen( C49_HCM_to_SX_or_LSSX );
	lwait(3 MS);
	
	mcurun( RDSON_HCM_SEQ, "Rdson2" );
	lwait(7 MS);
	mcurun( RDSON_HCM_SEQ, "Rdson2" );
	namearray( "Rdson2 Capt", NAMEARRAY_QMS_DSP, QMS2_GP, 1 );
	
	mcuconnect	(MCU_CHLOFF, "GROUP%d, GROUP%d",Gate_SPU, QMS2_GP );
	mcuconnect	(MCU_CHLOFF, "HCMUX" );

	//Read_Serial( STATUS );

	for( GLx_output = 0; GLx_output < 3; GLx_output++) 
	{
		dspaverage( "Rdson1 Capt", 104+GLx_output*200, 110+GLx_output*200 );
		groupgetresults( results, NUM_SITES);
		msScaleDataAll(1e3, results, NUM_SITES );
		if( location == PROBETEST )
			msOffsetDataAll(-0.525, results, NUM_SITES );	//offset added probe resistance for non-kelvin
		msLogResultAll( DSIndex++, results );	//Output V
		if(fastBin()) return( msSiteStat( MS_ALL ) );
		
		dspaverage( "Rdson1 Capt", 161+GLx_output*200, 175+GLx_output*200 );
		groupgetresults( results, NUM_SITES);
		msScaleDataAll( 1E3/i_max, results, NUM_SITES );
		if( location == PROBETEST )
			msOffsetDataAll(-0.525, results, NUM_SITES );	//offset added probe resistance for non-kelvin
		msLogResultAll( DSIndex++, results );	//Rdson
		if(fastBin()) return( msSiteStat( MS_ALL ) );
		
	}
	
	for( GLx_output = 0; GLx_output < 3; GLx_output++) 
	{
		dspaverage( "Rdson2 Capt", 104+GLx_output*200, 110+GLx_output*200 );
		groupgetresults( results, NUM_SITES);
		msScaleDataAll(1e3, results, NUM_SITES );
		if( location == PROBETEST )
			msOffsetDataAll(-0.525, results, NUM_SITES );	//offset added probe resistance for non-kelvin
		msLogResultAll( DSIndex++, results );	//Output V
		if(fastBin()) return( msSiteStat( MS_ALL ) );
		
		dspaverage( "Rdson2 Capt", 161+GLx_output*200, 175+GLx_output*200 );
		groupgetresults( results, NUM_SITES);
		msScaleDataAll( -1E3/i_max, results, NUM_SITES );
		if( location == PROBETEST )
			msOffsetDataAll(-0.525, results, NUM_SITES );	//offset added probe resistance for non-kelvin
		msLogResultAll( DSIndex++, results );	//Rdson
		if(fastBin()) return( msSiteStat( MS_ALL ) );
		
	}
	
	for( GHx_output = 0; GHx_output < 3; GHx_output++) 
	{
		dspaverage( "Rdson2 Capt", 704+GHx_output*200, 710+GHx_output*200 );
		groupgetresults( results, NUM_SITES);
		msScaleDataAll(1e3, results, NUM_SITES );
		if( location == PROBETEST )
			msOffsetDataAll(-0.525, results, NUM_SITES );	//offset added probe resistance for non-kelvin
		msLogResultAll( DSIndex++, results );	//Output V
		if(fastBin()) return( msSiteStat( MS_ALL ) );
		
		dspaverage( "Rdson2 Capt", 761+GHx_output*200, 775+GHx_output*200 );
		groupgetresults( results, NUM_SITES);
		msScaleDataAll( 1E3/i_max, results, NUM_SITES );
		if( location == PROBETEST )
			msOffsetDataAll(-0.525, results, NUM_SITES );	//offset added probe resistance for non-kelvin
		msLogResultAll( DSIndex++, results );	//Rdson
		if(fastBin()) return( msSiteStat( MS_ALL ) );
		
	}
	
	for( GHx_output = 0; GHx_output < 3; GHx_output++) 
	{
		dspaverage( "Rdson1 Capt", 704+GHx_output*200, 710+GHx_output*200 );
		groupgetresults( results, NUM_SITES);
		msScaleDataAll(1e3, results, NUM_SITES );
		if( location == PROBETEST )
			msOffsetDataAll(-0.525, results, NUM_SITES );	//offset added probe resistance for non-kelvin
		msLogResultAll( DSIndex++, results );	//Output V
		if(fastBin()) return( msSiteStat( MS_ALL ) );
		
		dspaverage( "Rdson1 Capt", 761+GHx_output*200, 775+GHx_output*200 );
		groupgetresults( results, NUM_SITES);
		msScaleDataAll( -1E3/i_max, results, NUM_SITES );
		if( location == PROBETEST )
			msOffsetDataAll(-0.525, results, NUM_SITES );	//offset added probe resistance for non-kelvin
		msLogResultAll( DSIndex++, results );	//Rdson
		if(fastBin()) return( msSiteStat( MS_ALL ) );

	}
	
	///////////////////////////////////////////
	//	                         H H H
	//	                         A B C  R
	//	                       E |L|L|L S
	//                         N |A|B|C T
	dpinforce("ParallelPins", "0 000000 0", DIG_HI, DIG_LO, MS_ALL );	// Sleep
	lwait(2 MS);
	sp100set(Gate_SPU,SP_OFF, 0.0, SP_10V, SP_200MA );
	//apu12set( APU15_VREG_CP1_GP, APU12_OFF, vreg, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	

	///////////////////////////////////////
	// Passive Pulldown done at VBB=0
	sp100set( SPU3_UP4_VBB_S1_GP, SP_FV, 0.0, SP_100V, SP_100MA );
	apu12set(APU15_VREG_CP1_GP, APU12_FV, 0.5, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );	// VREG
	lwait(2 MS);
	//apu12set( APU_Sx_GP, APU12_OFF, 0.0, APU12_10V, APU12_200MA, APU12_PIN_TO_VI );	//optorelay to ground is not strong enough to hold Sx at ground
	//apu12set( APU_LSSX_GP, APU12_OFF, 0.0, APU12_10V, APU12_200MA, APU12_PIN_TO_VI );	//optorelay to ground is not strong enough to hold LSSx at ground

	sp100set( SPU3_UP4_VBB_S1_GP, SP_OFF, 0.0, SP_100V, SP_100MA );
	apu12set(APU15_VREG_CP1_GP, APU12_OFF, 0.0, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );	// VREG
	////////////////////////////////////////////////////////
	// Discharge Cx to 0
	////////////////////////////////////////////////////////
	hcmuxoff(MPUH_HCM0_GP, HCMxC_Relay, HCMUX_WAIT_ON );					// GHC
	hcmuxon( MPU_HCM1_GP, HCMxA_Relay, HCMUX_RESET_OFF, HCMUX_WAIT_ON );	// CA
	hcmuxon( MPU_HCM1_GP, HCMxB_Relay, HCMUX_RESET_OFF, HCMUX_WAIT_ON );	// CB
	hcmuxon( MPU_HCM1_GP, HCMxC_Relay, HCMUX_RESET_OFF, HCMUX_WAIT_ON );	// CC
	
	sp100set(Ref_SPU,SP_FV, 0.0, SP_10V, SP_20MA );
	lwait(2 MS);//added wait time.
	sp100set(Ref_SPU,SP_OFF, 0.0, SP_10V, SP_20MA );
	
	gpropenm (	GPM_MPU_to_GND_or_DIFF_GP,			// Float MPU\HCM lines
				GPM_HCM15_to_H_only_or_H_and_L_GP,
				GPM_HCM13_to_H_only_or_H_and_L_GP );		
	gpropenk(	GPK_SPU2_to_GND_or_DIFF_GP,			// float SPU2
				GPK_QMS2_to_GND_or_DIFF_GP );		// float QMS2
	lwait(3 MS);
	cbitopen(	C49_HCM_to_SX_or_LSSX,
				C38_MPUHL_QMS_to_MTX,	//MPU\QMS to MTX
				C20_QMS_MUX,		//QMS2 to MTX
				C21_QMS_MUX );		//QMS2 to MTX
	lwait(3 MS);

	hcmuxoff( HCMUX_ALL, HCMUX_FS_ALL, HCMUX_WAIT_OFF );

	matoff(MTX_SPU0H_GP,MTX3_MPU88A_L_DIF_HCM_GP, FALSE );
	matoff(MTX_SPU2L_GP,MTX3_MPU88A_L_DIF_HCM_GP, FALSE );
	matoff(MTX_SPU2H_GP,MTX2_MPU88A_H_HCM_GP, FALSE );

	mcuconnect	(MCU_CHLOFF, "GROUP%d, GROUP%d",Gate_SPU, QMS2_GP );

	qmsset		( QMS2_GP, QMS_OFF, QMS_100KHZ );
	qmsadcmode	( QMS2_GP, QMS_ADC_OFF );


	////////////////////////////////////////////////////
	// setup passive pulldown
	////////////////////////////////////////////////////

	hcmuxon( MPU_HCM1_GP, HCMxA_Relay, HCMUX_RESET_OFF, HCMUX_WAIT_OFF );	// CA
	hcmuxon( MPU_HCM1_GP, HCMxB_Relay, HCMUX_RESET_OFF, HCMUX_WAIT_OFF );	// CB
	hcmuxon( MPU_HCM1_GP, HCMxC_Relay, HCMUX_RESET_OFF, HCMUX_WAIT_ON );	// CC
	hcmuxon( MPU_HCM3_GP, HCMxD_Relay, HCMUX_RESET_OFF, HCMUX_WAIT_ON );	// Vreg
	cbitclose( C38_MPUHL_QMS_to_MTX );	//MPU to MTX
	lwait(3 MS);
	maton(MTX_SPU2H_GP,MTX2_MPU88A_H_HCM_GP, FALSE );	//SPU to MPUH line
	lwait(2 MS );

	sp100set( SPU2_MTX_VREG_UP3_CC_GP, SP_FV, 0.0, SP_10V, SP_20MA );
	
	DSIndex+=3;
	SetSubTestNumber( SubTestNmbr[DSIndex] );
	if (fastBin()) return( msSiteStat( MS_ALL ) );

	FOR_EACH_SITE(site)
	{
	
		switch(site)//start switch
		{
			case 0:
			sp100set( spu_mtx_vreg[site], SP_FV, 1.6, SP_10V, SP_20MA );
			lwait(1 MS);
			apu12set( APU_GHX_GP_S1, APU12_FI, 0.5, APU12_10V, APU12_1MA , APU12_PIN_TO_VI );
			sp100set( spu_mtx_vreg[site], SP_OFF, 1.6, SP_10V, SP_20MA );
			//apu12set( APU_GHX_GP, APU12_FI, 0.5, APU12_10V, APU12_1MA , APU12_PIN_TO_VI );
			lwait(1 MS);	
			//apu12mv( APU_GHX_GP_S1, 42, 13.0 );
			if ( temperature == HOT ) apu12mv( APU_GHX_GP_S1, 20, 10.0 );	//Coach 05/31/18 improve GHx passive pulldown
			else apu12mv( APU_GHX_GP_S1, 42, 13.0 );
			groupgetresults(results3, 3*NUM_SITES);
			for(GHx_output = 0; GHx_output < 3; GHx_output++)
			{
				pulldown = (results3[GHx_output].value) / (0.5) ;
				msLogResult(site, (DSIndex + GHx_output), pulldown);
			}
			apu12set( APU_GHX_GP_S1, APU12_FV, 0.0, APU12_10V, APU12_1MA , APU12_PIN_TO_VI );
			apu12set( APU_GHX_GP_S1, APU12_OFF, 0.0, APU12_10V, APU12_1MA , APU12_PIN_TO_VI );
			break;
		case 1:
			sp100set( spu_mtx_vreg[site], SP_FV, 1.6, SP_10V, SP_20MA );
			lwait(1 MS);
			apu12set( APU_GHX_GP_S2, APU12_FI, 0.5, APU12_10V, APU12_1MA , APU12_PIN_TO_VI );
			sp100set( spu_mtx_vreg[site], SP_OFF, 1.6, SP_10V, SP_20MA );
			//apu12set( APU_GHX_GP, APU12_FI, 0.5, APU12_10V, APU12_1MA , APU12_PIN_TO_VI );
			lwait(1 MS);	
			//apu12mv( APU_GHX_GP_S2, 42, 13.0 );
			if ( temperature == HOT ) apu12mv( APU_GHX_GP_S2, 20, 10.0 );	//Coach 05/31/18 improve GHx passive pulldown
			else apu12mv( APU_GHX_GP_S2, 42, 13.0 );
			groupgetresults(results3, 3*NUM_SITES);
			for(GHx_output = 0; GHx_output < 3; GHx_output++)
			{
				pulldown = (results3[GHx_output].value) / (0.5) ;
				msLogResult(site, (DSIndex + GHx_output), pulldown);
			}
			apu12set( APU_GHX_GP_S2, APU12_FV, 0.0, APU12_10V, APU12_1MA , APU12_PIN_TO_VI );
			apu12set( APU_GHX_GP_S2, APU12_OFF, 0.0, APU12_10V, APU12_1MA , APU12_PIN_TO_VI );
			break;
		case 2:
			sp100set( spu_mtx_vreg[site], SP_FV, 1.6, SP_10V, SP_20MA );
			lwait(1 MS);
			apu12set( APU_GHX_GP_S3, APU12_FI, 0.5, APU12_10V, APU12_1MA , APU12_PIN_TO_VI );
			sp100set( spu_mtx_vreg[site], SP_OFF, 1.6, SP_10V, SP_20MA );
			//apu12set( APU_GHX_GP, APU12_FI, 0.5, APU12_10V, APU12_1MA , APU12_PIN_TO_VI );
			lwait(1 MS);	
			//apu12mv( APU_GHX_GP_S3, 42, 13.0 );
			if ( temperature == HOT )apu12mv( APU_GHX_GP_S3, 20, 10.0 );	//Coach 05/31/18 improve GHx passive pulldown
			else apu12mv( APU_GHX_GP_S3, 42, 13.0 );
			groupgetresults(results3, 3*NUM_SITES);
			for(GHx_output = 0; GHx_output < 3; GHx_output++)
			{
				pulldown = (results3[GHx_output].value) / (0.5) ;
				msLogResult(site, (DSIndex + GHx_output), pulldown);
			}
			apu12set( APU_GHX_GP_S3, APU12_FV, 0.0, APU12_10V, APU12_1MA , APU12_PIN_TO_VI );
			apu12set( APU_GHX_GP_S3, APU12_OFF, 0.0, APU12_10V, APU12_1MA , APU12_PIN_TO_VI );
			break;
		case 3:
			sp100set( spu_mtx_vreg[site], SP_FV, 1.6, SP_10V, SP_20MA );
			lwait(1 MS);
			apu12set( APU_GHX_GP_S4, APU12_FI, 0.5, APU12_10V, APU12_1MA , APU12_PIN_TO_VI );
			sp100set( spu_mtx_vreg[site], SP_OFF, 1.6, SP_10V, SP_20MA );
			//apu12set( APU_GHX_GP, APU12_FI, 0.5, APU12_10V, APU12_1MA , APU12_PIN_TO_VI );
			lwait(1 MS);	
			//apu12mv( APU_GHX_GP_S4, 42, 13.0 );
			if ( temperature == HOT ) apu12mv( APU_GHX_GP_S4, 20, 10.0 );	//Coach 05/31/18 improve GHx passive pulldown
			else apu12mv( APU_GHX_GP_S4, 42, 13.0 );
			groupgetresults(results3, 3*NUM_SITES);
			for(GHx_output = 0; GHx_output < 3; GHx_output++)
			{
				pulldown = (results3[GHx_output].value) / (0.5) ;
				msLogResult(site, (DSIndex + GHx_output), pulldown);
			}
			apu12set( APU_GHX_GP_S4, APU12_FV, 0.0, APU12_10V, APU12_1MA , APU12_PIN_TO_VI );
			apu12set( APU_GHX_GP_S4, APU12_OFF, 0.0, APU12_10V, APU12_1MA , APU12_PIN_TO_VI );
			break;
		}//end switch
	} //end coach
	DSIndex+=3;
	SetSubTestNumber( SubTestNmbr[DSIndex] );
	if (fastBin()) return( msSiteStat( MS_ALL ) );

	DSIndex+=3;
	SetSubTestNumber( SubTestNmbr[DSIndex] );

	FOR_EACH_SITE(site)
	{
	
		switch(site)//start switch
		{
		case 0:
			sp100set( spu_mtx_vreg[site], SP_FV, 1.6, SP_10V, SP_20MA );
			lwait(1 MS);
			apu12set( APU_GLX_GP_S1, APU12_FI, 0.5, APU12_10V, APU12_1MA , APU12_PIN_TO_VI );
			sp100set( spu_mtx_vreg[site], SP_OFF, 1.6, SP_10V, SP_20MA );
			lwait(1 MS);	
			//apu12mv( APU_GLX_GP_S1, 42, 13.0 );
			if ( temperature == HOT ) apu12mv( APU_GLX_GP_S1, 20, 10.0 );	//Coach 05/31/18 improve GLx passive pulldown
			else apu12mv( APU_GLX_GP_S1, 42, 13.0 );
			groupgetresults(results3, 3*NUM_SITES);
			for(GHx_output = 0; GHx_output < 3; GHx_output++)
			{
				pulldown = (results3[GHx_output].value) / (0.5) ;
				msLogResult(site, (DSIndex + GHx_output), pulldown);
			}
			apu12set( APU_GLX_GP_S1, APU12_FV, 0.0, APU12_10V, APU12_1MA , APU12_PIN_TO_VI );
			apu12set( APU_GLX_GP_S1, APU12_OFF, 0.0, APU12_10V, APU12_1MA , APU12_PIN_TO_VI );
			break;
		case 1:
			sp100set( spu_mtx_vreg[site], SP_FV, 1.6, SP_10V, SP_20MA );
			lwait(1 MS);
			apu12set( APU_GLX_GP_S2, APU12_FI, 0.5, APU12_10V, APU12_1MA , APU12_PIN_TO_VI );
			sp100set( spu_mtx_vreg[site], SP_OFF, 1.6, SP_10V, SP_20MA );
			lwait(1 MS);	
			//apu12mv( APU_GLX_GP_S2, 42, 13.0 );
			if ( temperature == HOT )apu12mv( APU_GLX_GP_S2, 20, 10.0 );	//Coach 05/31/18 improve GLx passive pulldown
			else apu12mv( APU_GLX_GP_S2, 42, 13.0 );
			groupgetresults(results3, 3*NUM_SITES);
			for(GHx_output = 0; GHx_output < 3; GHx_output++)
			{
				pulldown = (results3[GHx_output].value) / (0.5) ;
				msLogResult(site, (DSIndex + GHx_output), pulldown);
			}
			apu12set( APU_GLX_GP_S2, APU12_FV, 0.0, APU12_10V, APU12_1MA , APU12_PIN_TO_VI );
			apu12set( APU_GLX_GP_S2, APU12_OFF, 0.0, APU12_10V, APU12_1MA , APU12_PIN_TO_VI );
			break;
		case 2:
			sp100set( spu_mtx_vreg[site], SP_FV, 1.6, SP_10V, SP_20MA );
			lwait(1 MS);
			apu12set( APU_GLX_GP_S3, APU12_FI, 0.5, APU12_10V, APU12_1MA , APU12_PIN_TO_VI );
			sp100set( spu_mtx_vreg[site], SP_OFF, 1.6, SP_10V, SP_20MA );
			lwait(1 MS);	
			//apu12mv( APU_GLX_GP_S3, 42, 13.0 );
			if ( temperature == HOT )apu12mv( APU_GLX_GP_S3, 20, 10.0 );	//Coach 05/31/18 improve GLx passive pulldown
			else apu12mv( APU_GLX_GP_S3, 42, 13.0 );
			groupgetresults(results3, 3*NUM_SITES);
			for(GHx_output = 0; GHx_output < 3; GHx_output++)
			{
				pulldown = (results3[GHx_output].value) / (0.5) ;
				msLogResult(site, (DSIndex + GHx_output), pulldown);
			}
			apu12set( APU_GLX_GP_S3, APU12_FV, 0.0, APU12_10V, APU12_1MA , APU12_PIN_TO_VI );
			apu12set( APU_GLX_GP_S3, APU12_OFF, 0.0, APU12_10V, APU12_1MA , APU12_PIN_TO_VI );
			break;
		case 3:
			sp100set( spu_mtx_vreg[site], SP_FV, 1.6, SP_10V, SP_20MA );
			lwait(1 MS);
			apu12set( APU_GLX_GP_S4, APU12_FI, 0.5, APU12_10V, APU12_1MA , APU12_PIN_TO_VI );
			sp100set( spu_mtx_vreg[site], SP_OFF, 1.6, SP_10V, SP_20MA );
			//apu12set( APU_GHX_GP, APU12_FI, 0.5, APU12_10V, APU12_1MA , APU12_PIN_TO_VI );
			lwait(1 MS);	
			//apu12mv( APU_GLX_GP_S4, 42, 13.0 );
			if ( temperature == HOT ) apu12mv( APU_GLX_GP_S4, 20, 10.0 );	//Coach 05/31/18 improve GLx passive pulldown
			else apu12mv( APU_GLX_GP_S4, 42, 13.0 );
			groupgetresults(results3, 3*NUM_SITES);
			for(GHx_output = 0; GHx_output < 3; GHx_output++)
			{
				pulldown = (results3[GHx_output].value) / (0.5) ;
				msLogResult(site, (DSIndex + GHx_output), pulldown);
			}
			apu12set( APU_GLX_GP_S4, APU12_FV, 0.0, APU12_10V, APU12_1MA , APU12_PIN_TO_VI );
			apu12set( APU_GLX_GP_S4, APU12_OFF, 0.0, APU12_10V, APU12_1MA , APU12_PIN_TO_VI );
			break;
		}//end switch
	} //end coach
	
	DSIndex+=3;
	SetSubTestNumber( SubTestNmbr[DSIndex] );


	sp100set( SPU2_MTX_VREG_UP3_CC_GP, SP_OFF, 0.0, SP_10V, SP_20MA );

	sp100set( SPU3_UP4_VBB_S1_GP, SP_FV, vbb, SP_100V, SP_100MA );

	apu12set( APU_Sx_GP, APU12_OFF, 0.0, APU12_10V, APU12_200MA, APU12_PIN_TO_VI );	//optorelay to ground is not strong enough to hold Sx at ground
	apu12set( APU_LSSX_GP, APU12_OFF, 0.0, APU12_10V, APU12_200MA, APU12_PIN_TO_VI );	//optorelay to ground is not strong enough to hold LSSx at ground

	cbitopen(	C5_APU_to_HA_LA_or_GHA_GLA,
				C52_APU_to_HB_LB_or_GHB_GLB,
				C53_APU_to_HC_LC_or_GHC_GLC,
				C11_2p2UF_to_BLEEDER_or_VREG,
				C2_APU_to_Sx,
				C38_MPUHL_QMS_to_MTX);
	lwait(3 MS);

	hcmuxoff( MPU_HCM1_GP, HCMxA_Relay, HCMUX_WAIT_OFF );	// CA
	hcmuxoff( MPU_HCM1_GP, HCMxB_Relay, HCMUX_WAIT_OFF );	// CB
	hcmuxoff( MPU_HCM1_GP, HCMxC_Relay, HCMUX_WAIT_ON );	// CC
	hcmuxoff( MPU_HCM3_GP, HCMxD_Relay, HCMUX_WAIT_ON );	// Vreg

	matoff(MTX_SPU2H_GP,MTX2_MPU88A_H_HCM_GP, FALSE );	//SPU to MPUH line
	//lwait(3 MS);

	CPP_TT_LOGGING_v2(1, 0, _DSIndex, testName); //stop TestTime Logging
	delete[] testName; testName = NULL; // Good practice to prevent dangling pointers.

	return		( msSiteStat( MS_ALL ) );
} // END_ETS_PRGFLOW_FUNC

	//gprclosem(	GPM_UP4_SPU_GP);			// SPU3H to VBB
	//cbitclose(	C57_Sx_to_PGND,				//Sx to gnd
	//				C58_LSSx_to_PGND,			//LSSx to gnd
	//				C1_APU_to_STR_SDI_SCK_or_CS1M_CS2M_CP2,
	//				C4_APU_to_SDO_or_CS3P,
	//				C47_APU_to_SCK_or_CP2,		// disconnect APUs from SPI
	//				C28_20X_DIVIDER_to_P_or_BYPASSED,	//P and M tied
	//				C10_CSxM_to_AGND_or_APU,			//M grounded
	//				C9_APU_to_CP1_or_VREG);


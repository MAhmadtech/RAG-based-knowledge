#include	"includes.h"

void	VCP_Stress( int &dsIdx );
void	Vreg_Stress( int &dsIdx );

// Test Function: Gate_Stress
ETS_PRGFLOW_FUNC Gate_Stress( int DSIndex, LPCTSTR TestLabel )
{
	SetTestNumber( TestNmbr[DSIndex] );
	SetSubTestNumber( SubTestNmbr[DSIndex] );

	if( !StressEnabled )
		return msSiteStat( MS_ALL );	//skip SHOVE testing

	enum drivers { highSide, lowSide };
	
	MLOCAL int MatConfig[] =
	{
		  SPUA_H_MATIN_GP, VBB_MTX_MAT_GP,		//SPU 0H to VBB
		  SPUC_H_MATIN_GP, VCP_MTX_MAT_GP,		//SPU 2H to VCP
		  SPUC_L_MATIN_GP, VBB_MTX_MAT_GP,		//SPU 2L to VBB
		  MAT_LIST_TERMINATE
	};

	
	MLOCAL int SPU2H_MPU_Vreg[] =
	{
		SPUC_H_MATIN_GP, MPUH_QMS_MTX_MAT_GP,	// connect SPU to Vreg
		MAT_LIST_TERMINATE
	};

	int	VBB_spu = SPU_A_GP,
		VCP_spu = SPU_C_GP,
		VREG_spu = SPU_D_GP,
		i, site, driver,
		HCMUX_CX_MPU_SPU[]= {	MPUX_1_HCM_GP, HCM_CA_OR_SA_F_RELAY,	// force lines only; sense lines are connected at Vreg.
								MPUX_1_HCM_GP, HCM_CB_OR_SB_F_RELAY,
								MPUX_1_HCM_GP, HCM_CC_OR_SC_F_RELAY,
								MPUX_3_HCM_GP, HCM_VREG_F_RELAY	},
		HCMUX_CX_MPU_SPU_pairs = sizeof(HCMUX_CX_MPU_SPU) / (2*sizeof(HCMUX_CX_MPU_SPU[0]));
	
	double			delta[NUM_SITES][3][2][2]; //[A, B, or C][GL or GH][Up or Down]
	
	RESULTS_STR		GHU_pre[NUM_SITES*3],
					GHU_post[NUM_SITES*3],
					GLU_pre[NUM_SITES*3],
					GLU_post[NUM_SITES*3],
					GHD_pre[NUM_SITES*3],
					GHD_post[NUM_SITES*3],
					GLD_pre[NUM_SITES*3],
					GLD_post[NUM_SITES*3],
					Gxy_status_HSpu[NUM_SITES*6],
					Gxy_status_LSpu[NUM_SITES*6],
					Gxy_status_HSLSpd[NUM_SITES*6];

	/*if( temperature == HOT )
		setSPIHalfSpeed();*/
	
		/////////////////////////////////////
	// Setup for VCP and Vreg Stresses
	/////////////////////////////////////
	if( product == A491061 )
		dpinforce( "Enable", "0", DIG_HI, DIG_LO, MS_ALL );
	else
		apu12set( RESETN_APU_GP, APU12_FV, DIG_LO, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );

	apu12set(VREG_APU_GP, APU12_OFF, 15.5, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	apu12setcapload( VBB_APU_GP, APU12_FV, 0.0, APU12_30V, APU12_100MA, Tramp( VBB_EEPROM, 12, 2.3), APU12_PIN_TO_VI );
	if( product == A491061 )
	{
		apu12set( VIO_APU_GP, APU12_FV, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
		apu12set( OOR_APU_GP, APU12_FV, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	}
	
	lwait( 1 MS );
	apu12setcapload( VBB_APU_GP, APU12_FV, 0.0, APU12_30V, APU12_100MA, Tramp( VBB_EEPROM, 12, 2.3), APU12_PIN_TO_VI );
	lwait( 1 MS );

	apu12set( VBB_APU_GP, APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

	//Disconnect APU from Vbb
	gpropenm( GPM5_APU11_DISC_UP2_GP );
	//SPU 0 to VBB via MTX0
	//SPU 2 to VCP via MTX1, Low side to VBB via MTX0
	matonl( MatConfig , FALSE );

	//SPU to Vreg via UP4 
	//Float SPU
	gprclosem( GPM_UP4_SPUD_GP );
	gprclosek( GPK_SPUCTOGNDORDIFF_GP );

	//MPU to CA, CB, and CC via HCMux
	hcmuxon( MPUX_1_HCM_GP, HCM_CA_OR_SA_RELAY, HCMUX_RESET_OFF, HCMUX_WAIT_OFF );		//force and sense connected at CA
	hcmuxon( MPUX_1_HCM_GP, HCM_CB_OR_SB_F_RELAY, HCMUX_RESET_OFF, HCMUX_WAIT_OFF );	//force only connected to CB
	hcmuxon( MPUX_1_HCM_GP, HCM_CC_OR_SC_F_RELAY, HCMUX_RESET_OFF, HCMUX_WAIT_OFF );	//force only connected to CC

	//MPU to CP5 via HCM
/*	hcmuxon(MPUX_1_HCM_GP, HCM_CP5_RELAY,  HCMUX_RESET_OFF, HCMUX_WAIT_OFF ); */

	//APU to CP6 and CP2 via CBit 41
	//APU to CP4 and CP1 via CBit 36
	//APU to CP3 and CP5 via CBit 40
	cbitclose( C36_APUTO_CSXP_OR_CP4_CP1_TSTPNT_GP, C40_APUTOCSXM_OR_CP3_SB_CP5_GP, C41_APUTOCSXO_OR_CP2_CP6_SC_GP);

	sp100set( VBB_spu, SP_FV, 12, SP_100V, SP_500MA  );
	sp100set( VREG_spu, SP_FV, 15.5, SP_30V, SP_100MA  );
	
	dpinforce( "STRn", "1",3.3, 0.0, MS_ALL );			//per GA 11/30/17 hold STRn hi through power-up before test mode, prevent false frame
	
	if( product == A491061 )
	{
		apu12set( VIO_APU_GP, APU12_FV, VIO_MIN, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
		apu12set( OOR_APU_GP, APU12_FV, 3.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
		dpinforce( "Enable", "1", DIG_HI, DIG_LO, MS_ALL );
	}
	
	if( product == A491071_5 || product == A491071_3 || product == A491071 )
	{
	
		apu12set( RESETN_APU_GP, APU12_FV, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
		apu12set( POK_APU_GP, APU12_FV, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
		dpinforce( "Enable", "0", DIG_HI, DIG_LO, MS_ALL );

		cbitopen( C52_PROBEC_GP );
		gprclosem( GPM10_APU22_DISC_UP3_GP, GPM26_APU46_DISC_UP7_GP );
		lwait( 5 MS );
		apu12set( RESETN_APU_GP, APU12_FV, DIG_HI, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
		apu12set( POK_APU_GP, APU12_FV, 2.9, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
		dpinforce( "Enable", "1", DIG_HI, DIG_LO, MS_ALL );
	}



	lwait( 1 MS );
	Test_Mode_Key();	// unlock the test mode registers

	sp100set( VBB_spu, SP_FV, 10, SP_100V, SP_500MA  );
	sp100set( VREG_spu, SP_FV, 13, SP_30V, SP_100MA  );
	sp100set( VCP_spu, SP_FV, 9.5, SP_30V, SP_100MA );	// SPU floats on VBB; VCP is at 19.5 V relative to ground
	mpuset( MPU_MPU_GP, MPU_FV_LO_CHAN, MPU_40V_4MA, 19.5, 0.004, -0.004 );	//Bring Cx pins to same voltage as VCP so no current flows through SWxH switches

	VCP_Stress( DSIndex );
	if(fastBin()) return( msSiteStat( MS_ALL ) );
	
	sp100set( VBB_spu, SP_FV, 12, SP_100V, SP_500MA  );
	sp100set( VREG_spu, SP_FV, 12, SP_30V, SP_100MA  );
	sp100set( VCP_spu, SP_OFF, 9.5, SP_30V, SP_100MA );

	Vreg_Stress( DSIndex );
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	mpuset( MPU_MPU_GP, MPU_FV_LO_CHAN, MPU_40V_4MA, 0.0, 0.004, -0.004 );
	sp100set( VBB_spu, SP_FV, 0.0, SP_100V, SP_500MA  );
	sp100set( VREG_spu, SP_FV, 0.0, SP_30V, SP_100MA  );
	sp100set( VCP_spu, SP_FV, 0.0, SP_30V, SP_100MA );
	lwait( 5 MS );

	mpuset( MPU_MPU_GP, MPU_OFF, MPU_40V_4MA, 0.0, 0.004, -0.004 );

	sp100set( VBB_spu, SP_OFF, 12, SP_100V, SP_500MA  );
	sp100set( VREG_spu, SP_OFF, 12, SP_30V, SP_100MA  );
	sp100set( VCP_spu, SP_OFF, 9.5, SP_30V, SP_100MA );

	if( product == A491061 )
		apu12set( VIO_APU_GP, APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );

	lwait( 1 MS );
	matoffl( MatConfig , FALSE );

	gpropenm( GPM_UP4_SPUD_GP );
	gpropenk( GPK_SPUBTOGNDORDIFF_GP );

	hcmuxoff(MPUX_1_HCM_GP, HCM_CA_OR_SA_RELAY,  HCMUX_WAIT_OFF);
	hcmuxoff(MPUX_1_HCM_GP, HCM_CB_OR_SB_F_RELAY,  HCMUX_WAIT_OFF);
	hcmuxoff(MPUX_1_HCM_GP, HCM_CC_OR_SC_F_RELAY,  HCMUX_WAIT_OFF);

	cbitopen( C36_APUTO_CSXP_OR_CP4_CP1_TSTPNT_GP, C40_APUTOCSXM_OR_CP3_SB_CP5_GP, C41_APUTOCSXO_OR_CP2_CP6_SC_GP );
	cbitclose( C24_APUDISC_OR_SX_GP, C1_VREGCPCAPTODISCHARGE_OR_VREGCP_GP, C2_VCPCPCAPTODISCHARGE_OR_VCPCP_GP, C40_APUTOCSXM_OR_CP3_SB_CP5_GP, C41_APUTOCSXO_OR_CP2_CP6_SC_GP );

	gprclosem( GPM5_APU11_DISC_UP2_GP );
	lwait( 3 MS );

	apu12setcapload( VBB_APU_GP, APU12_FV, VBB_NOM, APU12_30V, APU12_100MA, Tramp( VBB_NOM, 12, 2.3), APU12_PIN_TO_VI );
	apu12set(VREG_APU_GP, APU12_FV, 15.5, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	if( product == A491061 )
	{
		apu12set( VIO_APU_GP, APU12_FV, VIO_MIN, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
		apu12set( OOR_APU_GP, APU12_FV, 3.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	}

// return( msSiteStat( MS_ALL ) ); // Return w/status
	//////////////////////////////////////
	// Power-up the DUT
	//////////////////////////////////////
	if( product == A491061 )
		dpinforce( "Enable", "1", DIG_HI, DIG_LO, MS_ALL );
	
	if( product == A491071_5 || product == A491071_3 || product == A491071 )
	{
	
		apu12set( RESETN_APU_GP, APU12_FV, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
		apu12set( POK_APU_GP, APU12_FV, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
		dpinforce( "Enable", "0", DIG_HI, DIG_LO, MS_ALL );

		cbitopen( C52_PROBEC_GP );
		gprclosem( GPM10_APU22_DISC_UP3_GP, GPM26_APU46_DISC_UP7_GP );
		lwait( 5 MS );
		apu12set( RESETN_APU_GP, APU12_FV, DIG_HI, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
		apu12set( POK_APU_GP, APU12_FV, DIG_HI, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
		dpinforce( "Enable", "1", DIG_HI, DIG_LO, MS_ALL );
	}

	lwait( 1 MS );
	Test_Mode_Key();	// unlock the test mode registers

	hcmuxonl( HCMUX_CX_MPU_SPU, HCMUX_CX_MPU_SPU_pairs, HCMUX_WAIT_OFF);	//connect Vreg to Cx by connecting to the MPU via the HCMux. MPU is disconnected at the mux
	
	Disable_QnA_WD();

	custMap.Mask0.frame.fields.content = 0xFFF;	//mask all faults
	custMap.Mask1.frame.fields.content = 0xFFF; //mask all faults
	custMap.Mask2.frame.fields.content = 0xFFF; //mask all faults
	custMap.SOFault0.frame.fields.content = 0;	//do not stop on fault
	custMap.SOFault1.frame.fields.content = 0;	//do not stop on fault
	custMap.config7.bcom.THF = 0;
	custMap.config7.bcom.THR = 0;
	custMap.config8.bcom.IHF1 = 0;
	custMap.config8.bcom.IHR1 = 0;
	custMap.config9.bcom.IHF2 = 0;
	custMap.config9.bcom.IHR2 = 0;
	custMap.config10.bcom.TLF = 0;
	custMap.config10.bcom.TLR = 0;
	custMap.config3.bcom.VTL = 0;
	custMap.config4.bcom.VTH = 0;

	serial.write( custMap.Mask0 );
	serial.write( custMap.Mask1 );
	serial.write( custMap.Mask2 );
	serial.write( custMap.SOFault0 );
	serial.write( custMap.SOFault1 );
	serial.write( custMap.config7 );
	serial.write( custMap.config8 );
	serial.write( custMap.config9 );
	serial.write( custMap.config10 );
	serial.write( custMap.config3 );
	serial.write( custMap.config4 );

	serial.run();
	lwait( 2 MS );
	
//	apu12set(VREG_APU_GP, APU12_FV, 4.2, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

	////////////////////////////////////////////////////////////////////////////////////////////
	//Pre-Measurement on Sx and LSSx
	////////////////////////////////////////////////////////////////////////////////////////////

	apu12set( SXPINS_GP, APU12_FV, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );		//optorelay to ground is not strong enough to hold Sx at ground
	apu12set( LSSXPINS_GP, APU12_FV, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );		//optorelay to ground is not strong enough to hold LSSx at ground
	apu12set( APU_GXY_GP, APU12_FI, 0.0, APU12_30V, APU12_1MA, APU12_PIN_TO_VI );		//monitor outputs

	lwait( 2 MSEC );

	cbitopen( C57_GNDDISC_OR_SX_GP,
			  C59_GNDDISC_OR_LSSX_GP);
	lwait( 1 MSEC );
	
	///////////////////////////////////////////
	//	                           H H H
	//	                           A B C 
	//	                           |L|L|L
	//                             |A|B|C
	dpinforce("GATE_CONTROL_ALL", "000000", DIG_HI, DIG_LO, MS_ALL );
	lwait(2 MSEC);

	tmMap.b_chp.b.tm_chp_cs = 1;		//turn off VCP
	tmMap.b_chp.b.tm_chp_ps = 6;
	serial.write( tmMap.b_chp );

	tmMap.t3_chp0.b.tm_t3_com = 7;		//turn off Vreg
	serial.write( tmMap.t3_chp0 );
	serial.run();

	apu12set(VREG_APU_GP, APU12_FV, 4.2, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	lwait( 15 MS );

	for( driver = highSide; driver <= lowSide; driver++ )
	{
		if ( driver == highSide )
		{
			///////////////////////////////////////////
			//	                           H H H
			//	                           A B C 
			//	                           |L|L|L
			//                             |A|B|C
			dpinforce("GATE_CONTROL_ALL", "101010", DIG_HI, DIG_LO, MS_ALL );
			lwait(10 MSEC);
			apu12mi( SXPINS_GP , APU12_MI_1X, 21, 10 );
			groupgetresults( GHU_pre, NUM_SITES*3 );
			msScaleDataAll( 1E3, GHU_pre, NUM_SITES*3 );
		}
		else
		{
			///////////////////////////////////////////
			//	                           H H H
			//	                           A B C 
			//	                           |L|L|L
			//                             |A|B|C
			dpinforce("GATE_CONTROL_ALL", "010101", DIG_HI, DIG_LO, MS_ALL );
			lwait(10 MSEC);
			apu12mi( LSSXPINS_GP, APU12_MI_1X, 21, 10 );
			groupgetresults( GLU_pre, NUM_SITES*3 );
			msScaleDataAll( 1E3, GLU_pre, NUM_SITES*3 );
		}

		apu12set(VREG_APU_GP, APU12_FV, 7.2, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
		
		tmMap.ext_test0.b.tm_gdstress = 1;
		serial.write( tmMap.ext_test0 );
		serial.run();

		lwait( 100 MS ); //stress time per PEG
		tmMap.ext_test0.b.tm_gdstress = 0;
		serial.write( tmMap.ext_test0 );
		serial.run();

		apu12set(VREG_APU_GP, APU12_FV, 4.2, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
		lwait( 15 MS );

		if ( driver == highSide )
		{
			apu12mi( SXPINS_GP , APU12_MI_1X, 21, 10 );
			groupgetresults( GHU_post, NUM_SITES*3 );
			msScaleDataAll( 1E3, GHU_post, NUM_SITES*3 );

			apu12mv( APU_GXY_GP, 10, 10 );
			groupgetresults( Gxy_status_HSpu, NUM_SITES*6 );
		}
		else
		{
			apu12mi( LSSXPINS_GP, APU12_MI_1X, 21, 10 );
			groupgetresults( GLU_post, NUM_SITES*3 );
			msScaleDataAll( 1E3, GLU_post, NUM_SITES*3 );

			apu12mv( APU_GXY_GP, 10, 10 );
			groupgetresults( Gxy_status_LSpu, NUM_SITES*6 );
		}
	}

	///////////////////////////////////////////
	//	                           H H H
	//	                           A B C 
	//	                           |L|L|L
	//                             |A|B|C
	dpinforce("GATE_CONTROL_ALL", "------", DIG_HI, DIG_LO, MS_ALL );
	lwait(2 MSEC);
/*
	apu12set( SXPINS_GP, APU12_FV, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );	//optorelay to ground is not strong enough to hold Sx at ground
	apu12set( LSSXPINS_GP, APU12_FV, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );	//optorelay to ground is not strong enough to hold LSSx at ground
	lwait (2 MS);
*/
	apu12set(VREG_APU_GP, APU12_FV, 7.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	lwait( 15 MS );

	apu12mi( SXPINS_GP , APU12_MI_1X, 21, 10 );
	groupgetresults( GHD_pre, NUM_SITES*3 );
	msScaleDataAll( 1E3, GHD_pre, NUM_SITES*3 );

	apu12mi( LSSXPINS_GP, APU12_MI_1X, 21, 10 );
	groupgetresults( GLD_pre, NUM_SITES*3 );
	msScaleDataAll( 1E3, GLD_pre, NUM_SITES*3 );

	apu12set(VREG_APU_GP, APU12_FV, 11.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

	tmMap.ext_test0.b.tm_gdstress = 1;
	serial.write( tmMap.ext_test0 );
	serial.run();

	lwait( 100 MS ); //stress time per PEG
	tmMap.ext_test0.b.tm_gdstress = 0;
	serial.write( tmMap.ext_test0 );
	serial.run();

	apu12set(VREG_APU_GP, APU12_FV, 7.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	lwait( 15 MSEC ); 

	apu12mi( SXPINS_GP , APU12_MI_1X, 21, 10 );
	groupgetresults( GHD_post, NUM_SITES*3 );
	msScaleDataAll( 1E3, GHD_post, NUM_SITES*3 );

	apu12mi( LSSXPINS_GP, APU12_MI_1X, 21, 10 );
	groupgetresults( GLD_post, NUM_SITES*3 );
	msScaleDataAll( 1E3, GLD_post, NUM_SITES*3 );

	apu12mv( APU_GXY_GP, 10, 10 );
	groupgetresults( Gxy_status_HSLSpd, NUM_SITES*6 );

	///////////////////////////////////////////////////////////////////////////////////////////////
	//	Datalogging
	///////////////////////////////////////////////////////////////////////////////////////////////

	// GS_GHA_Pullup_PreStress
	// GS_GHB_Pullup_PreStress
	// GS_GHC_Pullup_PreStress
	for(i=0;i<3;i++)
		msLogResultAll( DSIndex++, GHU_pre, NUM_SITES*3, i, 3 );
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	// GS_GLA_Pullup_PreStress
	// GS_GLB_Pullup_PreStress
	// GS_GLC_Pullup_PreStress
 	for(i=0;i<3;i++)
		msLogResultAll( DSIndex++, GLU_pre, NUM_SITES*3, i, 3 );
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	// GS_GHA_Pulldown_PreStress
	// GS_GHB_Pulldown_PreStress
	// GS_GHC_Pulldown_PreStress
	for(i=0;i<3;i++)
		msLogResultAll( DSIndex++, GHD_pre, NUM_SITES*3, i, 3 );
	if(fastBin()) return( msSiteStat( MS_ALL ) );
	
	// GS_GLA_Pulldown_PreStress
	// GS_GLB_Pulldown_PreStress
	// GS_GLC_Pulldown_PreStress
	for(i=0;i<3;i++)
		msLogResultAll( DSIndex++, GLD_pre, NUM_SITES*3, i, 3 );	
	if(fastBin()) return( msSiteStat( MS_ALL ) );


	// GS_GHA_Pullup_PostStress
	// GS_GHB_Pullup_PostStress
	// GS_GHC_Pullup_PostStress
	for(i=0;i<3;i++)
		msLogResultAll( DSIndex++, GHU_post, NUM_SITES*3, i, 3 );
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	// GS_GLA_Pullup_PostStress
	// GS_GLB_Pullup_PostStress
	// GS_GLC_Pullup_PostStress
	for(i=0;i<3;i++)
		msLogResultAll( DSIndex++, GLU_post, NUM_SITES*3, i, 3 );
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	// GS_GHA_Pulldown_PostStress
	// GS_GHB_Pulldown_PostStress
	// GS_GHC_Pulldown_PostStress
	for(i=0;i<3;i++)
		msLogResultAll( DSIndex++, GHD_post, NUM_SITES*3, i, 3 );
	if(fastBin()) return( msSiteStat( MS_ALL ) );
	
	// GS_GLA_Pulldown_PostStress
	// GS_GLB_Pulldown_PostStress
	// GS_GLC_Pulldown_PostStress
	for(i=0;i<3;i++)
		msLogResultAll( DSIndex++, GLD_post, NUM_SITES*3, i, 3 );	
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	FOR_EACH_SITE( site )
	{
		//delta[3][2][2]; //[A, B, or C][GL or GH][Up or Down]

		for( i=0; i<3; i++ )
		{
			delta[site][i][0][0] =	GLU_post[site*3+i].value - GLU_pre[site*3+i].value;		//GL Pullup
			delta[site][i][0][1] =	GLD_post[site*3+i].value - GLD_pre[site*3+i].value;		//GL Pulldown
			delta[site][i][1][0] =	GHU_post[site*3+i].value - GHU_pre[site*3+i].value;		//GH Pullup
			delta[site][i][1][1] =	GHD_post[site*3+i].value - GHD_pre[site*3+i].value;		//GH Pulldown
		}
	}

	FOR_EACH_SITE( site )
	{
		for( i=0; i<3; i++ )
		{
			// GS_GLA_Pullup_DeltaPrePost
			// GS_GLB_Pullup_DeltaPrePost
			// GS_GLC_Pullup_DeltaPrePost
			msLogResult( site,	DSIndex+i*4, delta[site][i][0][0] );	//GL Pullup
			// GS_GLA_Pulldown_DeltaPrePost
			// GS_GLB_Pulldown_DeltaPrePost
			// GS_GLC_Pulldown_DeltaPrePost
			msLogResult( site,  DSIndex+i*4+1, delta[site][i][0][1] );	//GL Pulldown
			// GS_GHA_Pullup_DeltaPrePost
			// GS_GHB_Pullup_DeltaPrePost
			// GS_GHC_Pullup_DeltaPrePost
			msLogResult( site,  DSIndex+i*4+2, delta[site][i][1][0] );	//GH Pullup
			// GS_GHA_Pulldown_DeltaPrePost
			// GS_GHB_Pulldown_DeltaPrePost
			// GS_GHC_Pulldown_DeltaPrePost	
			msLogResult( site,  DSIndex+i*4+3, delta[site][i][1][1] );	//GH Pulldown
		}

	}
	DSIndex+=12;
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	for( i=0; i<(NUM_SITES*6); i++ )
	{
		if( Gxy_status_HSpu[i].site >= 0 && Gxy_status_HSpu[i].site < NUM_SITES )
			if( !msSiteStat( Gxy_status_HSpu[i].site ) )
				Gxy_status_HSpu[i].site = -2;
		
		if( Gxy_status_LSpu[i].site >= 0 && Gxy_status_LSpu[i].site < NUM_SITES )
			if( !msSiteStat( Gxy_status_LSpu[i].site ) )
				Gxy_status_LSpu[i].site = -2;
		
		if( Gxy_status_HSLSpd[i].site >= 0 && Gxy_status_HSLSpd[i].site < NUM_SITES )
			if( !msSiteStat( Gxy_status_HSLSpd[i].site ) )
				Gxy_status_HSLSpd[i].site = -2;
	}
	

	for( i=0; i<6; i++ )
		msLogResultAll( DSIndex++, Gxy_status_HSpu, 6*NUM_SITES, i, 6 );

	if(fastBin()) return( msSiteStat( MS_ALL ) );

	for( i=0; i<6; i++ )
		msLogResultAll( DSIndex++, Gxy_status_LSpu, 6*NUM_SITES, i, 6 );

	if(fastBin()) return( msSiteStat( MS_ALL ) );

	for( i=0; i<6; i++ )
		msLogResultAll( DSIndex++, Gxy_status_HSLSpd, 6*NUM_SITES, i, 6 );

	if(fastBin()) return( msSiteStat( MS_ALL ) );


	//Cleanup
	apu12set( APU_GXY_GP, APU12_OFF, 0.0, APU12_30V, APU12_1MA, APU12_PIN_TO_VI );		//monitor outputs

	apu12set(VREG_APU_GP, APU12_OFF, 15.5, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	apu12setcapload( VBB_APU_GP, APU12_FV, 0.0, APU12_30V, APU12_100MA, Tramp( VBB_EEPROM, 12, 2.3), APU12_PIN_TO_VI );
	if( product == A491061 )
		apu12set( VIO_APU_GP, APU12_FV, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );

	apu12set( SXPINS_GP, APU12_OFF, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );	//optorelay to ground is not strong enough to hold Sx at ground
	apu12set( LSSXPINS_GP, APU12_OFF, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );	//optorelay to ground is not strong enough to hold LSSx at ground

	cbitclose( C36_APUTO_CSXP_OR_CP4_CP1_TSTPNT_GP, C57_GNDDISC_OR_SX_GP, C59_GNDDISC_OR_LSSX_GP );
	cbitopen( C24_APUDISC_OR_SX_GP, C40_APUTOCSXM_OR_CP3_SB_CP5_GP, C41_APUTOCSXO_OR_CP2_CP6_SC_GP );
	hcmuxoffl( HCMUX_CX_MPU_SPU, HCMUX_CX_MPU_SPU_pairs, HCMUX_WAIT_OFF);	//connect MPU to Cx
	
	if( (product == A491071_5 || product == A491071_3 || product == A491071) && location == PROBETEST )
		cbitopen( C52_PROBEC_GP );	
	lwait( 1 MS );
	
	apu12setcapload( VBB_APU_GP, APU12_FV, VBB_NOM, APU12_30V, APU12_100MA, Tramp( VBB_EEPROM, 12, 2.3), APU12_PIN_TO_VI );
	apu12set(VREG_APU_GP, APU12_FV, 15.5, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	if( product == A491061 )
		apu12set( VIO_APU_GP, APU12_FV, VIO_MIN, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );

	if( product == A491061 )
			dpinforce( "Enable", "1", DIG_HI, DIG_LO, MS_ALL );
	else
	{
		apu12set( RESETN_APU_GP, APU12_FV, DIG_HI, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	}

	lwait( 1 MS );
	Test_Mode_Key();	// unlock the test mode registers
	
	//if( temperature == HOT )
	//	setSPIDefaultSpeed();

    return( msSiteStat( MS_ALL ) ); // Return w/status
} // END_ETS_PRGFLOW_FUNC

void VCP_Stress( int &dsIdx )
{
	int			site,
				VCP_spu = SPU_C_GP;

	RESULTS_STR	results_1A[NUM_SITES],
				results_1B[NUM_SITES],
				results_1C[NUM_SITES],
				results_1D[NUM_SITES],
				results_1E[NUM_SITES],
				results_2A[NUM_SITES],
				results_2B[NUM_SITES],
				results_2C[NUM_SITES],
				results_2D[NUM_SITES],
				results_3A[NUM_SITES],
				results_3B[NUM_SITES];


	///////////////////////////////////////
	// Test 1
	///////////////////////////////////////

	//switch out Vreg and charge pump capacitors.
	cbitopen( C1_VREGCPCAPTODISCHARGE_OR_VREGCP_GP, C2_VCPCPCAPTODISCHARGE_OR_VCPCP_GP );

	tmMap.b_chp.b.tm_chp_cs = 1;
	tmMap.b_chp.b.tm_chp_ps = 6;
	serial.write( tmMap.b_chp );
	serial.run();
	lwait( 5 MS );
	
	apu12set( CP6_APU_GP, APU12_FV, 13, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	apu12set( CP5_APU_GP, APU12_FV, 0.05, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );
	lwait( 1 MS );

	apu12mi( CP5_APU_GP, APU12_MI_1X, 21, 13.0 );
	groupgetresults( results_1A, NUM_SITES );
	msLogResultAll( dsIdx++, results_1A );
	if(fastBin()) return;

	// Datalog CP SW1L Ron
	FOR_EACH_SITE( site )
	{
		msLogResult( site, dsIdx, 50.0/results_1A[site].value);	// results_1A has been converted to mA, so voltage must be in mV.
	}
	dsIdx++;
	if(fastBin()) return;

	apu12set( CP5_APU_GP, APU12_FV, 10.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	lwait( 1 MS );

	apu12mi( CP5_APU_GP, APU12_MI_1X, 21, 13.0 );
	groupgetresults( results_1B, NUM_SITES );
	msLogResultAll( dsIdx++, results_1B );
	if(fastBin()) return;	

	apu12set( CP5_APU_GP, APU12_FV, 0.0, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );	
	lwait( 1 MS );
/*	mpuset( MPU_MPU_GP, MPU_FV_LO_CHAN, MPU_10V_40MA, 0, 0.04, -0.04 );*/
/*	mpuset( MPU_MPU_GP, MPU_FV_LO_CHAN, MPU_10V_400UA, 0, 0.0004, -0.0004 );	*/
	lwait(100 MS );

	apu12mi( CP5_APU_GP, APU12_MI_10X, 21, 13.0 );
	groupgetresults( results_1C, NUM_SITES );
	msScaleDataAll( -1E3, results_1C, NUM_SITES ); //to uA, defined as current out of the pin
	msLogResultAll( dsIdx++, results_1C );
	if(fastBin()) return;

	tmMap.b_chp.b.tm_chp_shove = 1;
	serial.write( tmMap.b_chp );
	serial.run();
	lwait( 1 MS );

	apu12set( CP5_APU_GP, APU12_FV, 10.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );	
	lwait( 100 MS );	//SHOVE TIME

	apu12set( CP5_APU_GP, APU12_FV, 0.0, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );	
	lwait( 100 MS );	//SHOVE TIME

	tmMap.b_chp.b.tm_chp_shove = 0;
	serial.write( tmMap.b_chp );
	serial.run();
	lwait( 1 MS );

	apu12set( CP5_APU_GP, APU12_FV, 10.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );	
	lwait( 1 MS );

	apu12mi( CP5_APU_GP, APU12_MI_1X, 21, 13.0 );
	groupgetresults( results_1D, NUM_SITES );
	msLogResultAll( dsIdx++, results_1D );
	if(fastBin()) return;

	apu12set( CP5_APU_GP, APU12_FV, 0.0, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );	
	lwait( 100 MS );

	apu12mi( CP5_APU_GP, APU12_MI_10X, 21, 13.0 );
	groupgetresults( results_1E, NUM_SITES );
	msScaleDataAll( -1E3, results_1E, NUM_SITES ); //to uA, defined as current out of the pin
	msLogResultAll( dsIdx++, results_1E );
	if(fastBin()) return;
	
	FOR_EACH_SITE( site )
	{
		msLogResult( site,dsIdx, results_1B[site].value - results_1D[site].value);
		msLogResult( site,dsIdx+1, results_1C[site].value - results_1E[site].value);
	}
	dsIdx+=2;

	///////////////////////////////////////
	// Test 2
	///////////////////////////////////////

	//switch in Vreg and charge pump capacitors.
	cbitclose( C1_VREGCPCAPTODISCHARGE_OR_VREGCP_GP, C2_VCPCPCAPTODISCHARGE_OR_VCPCP_GP );

	tmMap.b_chp.b.tm_chp_cs = 1;
	tmMap.b_chp.b.tm_chp_ps = 3;
	serial.write( tmMap.b_chp );
	serial.run();
	lwait( 2 MS );

	//apu12set( CP6_APU_GP, APU12_FV, 13, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	apu12set( CP6_APU_GP, APU12_FV, 19.5, APU12_30V, APU12_100MA, APU12_PIN_TO_VI ); //change per DE 12Feb20
	apu12set( CP5_APU_GP, APU12_FV, 10.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );	
	lwait( 250 MS );

	apu12mi( CP6_APU_GP , APU12_MI_10X, 21, 13.0 );
	groupgetresults( results_2A, NUM_SITES );
	msScaleDataAll( 1E3, results_2A, NUM_SITES ); //to uA
	msLogResultAll( dsIdx++, results_2A );
	if(fastBin()) return;

	apu12set( CP5_APU_GP, APU12_FV, 9.95, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );	
	lwait( 1 MS );
	
	apu12mi( CP5_APU_GP , APU12_MI_10X, 21, 13.0 );
	groupgetresults( results_2B, NUM_SITES );
	msScaleDataAll( -1.0, results_2B, NUM_SITES ); //to mA; defined as current out of pin
	msLogResultAll( dsIdx++, results_2B );
	if(fastBin()) return;
	
	FOR_EACH_SITE( site )
	{
		msLogResult( site, dsIdx, 50.0/results_2B[site].value);	// results have already been scaled. Need to scale voltage the same way
	}
	dsIdx++;

	apu12set( CP5_APU_GP, APU12_FV, 0.0, APU12_3p6V, APU12_200MA, APU12_PIN_TO_VI );	
	lwait( 10 MS );
	
	apu12mi( CP5_APU_GP , APU12_MI_1X, 21, 13.0 );
	groupgetresults( results_2C, NUM_SITES );
	msScaleDataAll( -1.0, results_2C, NUM_SITES ); //to mA; defined as current coming out of the pin
	msLogResultAll( dsIdx++, results_2C );
	if(fastBin()) return;

	tmMap.b_chp.b.tm_chp_shove = 1;
	serial.write( tmMap.b_chp );
	serial.run();
	lwait( 1 MS );

	apu12set( CP5_APU_GP, APU12_FV, 10.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );	
	lwait( 100 MS ); //SHOVE TIME

	tmMap.b_chp.b.tm_chp_shove = 0;
	serial.write( tmMap.b_chp );
	serial.run();
	lwait( 2 MS );

	apu12set( CP5_APU_GP, APU12_FV, 10.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	lwait( 250 MSEC );

	apu12mi( CP6_APU_GP , APU12_MI_10X, 21, 13.0 );
	groupgetresults( results_2D, NUM_SITES );
	msScaleDataAll( 1E3, results_2D, NUM_SITES ); //to uA
	msLogResultAll( dsIdx++, results_2D );
	if(fastBin()) return;

	FOR_EACH_SITE( site )
	{
		msLogResult( site,dsIdx, results_2A[site].value - results_2D[site].value);
	}
	dsIdx++;

	///////////////////////////////////////
	// Test 3
	///////////////////////////////////////
	tmMap.b_chp.b.tm_chp_cs = 1;
	tmMap.b_chp.b.tm_chp_ps = 5;
	serial.write( tmMap.b_chp );
	serial.run();
	lwait( 1 MS );

	apu12set( CP5_APU_GP, APU12_FV, 10.0, APU12_30V, APU12_1MA, APU12_PIN_TO_VI );
	apu12set( CP6_APU_GP, APU12_FV, 19.5, APU12_30V, APU12_1MA, APU12_PIN_TO_VI );

	lwait( 50 MSEC );

	sp100mi( VCP_spu , SP_MV_1X, SP_MI_10X, 21, 13.0 );
	groupgetresults( results_3A, NUM_SITES );
	msScaleDataAll( 1E3, results_3A, NUM_SITES ); //to uA
	msLogResultAll( dsIdx++, results_3A );
	if(fastBin()) return;

	tmMap.b_chp.b.tm_chp_shove = 1;
	serial.write( tmMap.b_chp );
	serial.run();

	lwait( 100 MS ); //SHOVE TIME

	tmMap.b_chp.b.tm_chp_shove = 0;
	serial.write( tmMap.b_chp );
	serial.run();
	lwait( 50 MS );

	sp100mi( VCP_spu , SP_MV_1X, SP_MI_10X, 21, 13.0 );
	groupgetresults( results_3B, NUM_SITES );
	msScaleDataAll( 1E3, results_3B, NUM_SITES ); //to uA
	msLogResultAll( dsIdx++, results_3B );
	if(fastBin()) return;

	FOR_EACH_SITE( site )
	{
		msLogResult( site,dsIdx, results_3A[site].value - results_3B[site].value);
	}
	dsIdx++;
	if(fastBin()) return;

	apu12set( CP6_APU_GP, APU12_OFF, 13, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	apu12set( CP5_APU_GP, APU12_OFF, 10.0, APU12_30V, APU12_1MA, APU12_PIN_TO_VI );

}
void Vreg_Stress( int &dsIdx )
{
	enum switches {	
					normalOperation	= 0x0,
					swa_swb			= 0x1,
					swa_swc			= 0x2,
					swd_swe			= 0x3,
					swc_swf			= 0x4,
					swg				= 0x5,
					swh				= 0x6,
					allOff			= 0x7
				};


	int ilimhalve_n;

	int site,
		VREG_spu = SPU_D_GP;

	RESULTS_STR	results_1A[NUM_SITES],
				results_1B[NUM_SITES],
				results_1C[NUM_SITES],
				results_1D[NUM_SITES],
				results_2A[NUM_SITES],
				results_2B[NUM_SITES],
				results_3A[NUM_SITES],
				results_3B[NUM_SITES],
				results_4A[NUM_SITES],
				results_4B[NUM_SITES],
				results_5A[NUM_SITES],
				results_5B[NUM_SITES],
				results_6A[NUM_SITES],
				results_6B[NUM_SITES],
				results_7A[NUM_SITES],
				results_7B[NUM_SITES];


	ilimhalve_n = 0x8;	// set ILIMHALVE to 0 whenever tm_t3_com<2:0> is non-zero.

	///////////////////////////////////////
	// Case - SWD,E
	///////////////////////////////////////
	tmMap.t3_chp0.b.tm_t3_com = ilimhalve_n | allOff;
	serial.write( tmMap.t3_chp0 );
	serial.run();

	apu12set( CP2_APU_GP, APU12_FV, 12, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	apu12set( CP4_APU_GP, APU12_FV, 12, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	apu12set( CP1_APU_GP, APU12_FV, 0.5, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	apu12set( CP3_APU_GP, APU12_FV, 0.5, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	
	tmMap.t3_chp1.b.tm_t3_mir = 4;
	tmMap.t3_chp0.b.tm_t3_com = ilimhalve_n | swd_swe;
	serial.write( tmMap.t3_chp1 );
	serial.write( tmMap.t3_chp0 );
	serial.run();
	lwait( 1 MS );

	apu12mi( CP1_APU_GP , APU12_MI_1X, 21, 13.0 );
	groupgetresults( results_1A, NUM_SITES );
	msScaleDataAll( -1E3, results_1A, NUM_SITES ); //to uA; defined as current out of pin
	msLogResultAll( dsIdx++, results_1A );
	if(fastBin()) return;

	apu12mi( CP3_APU_GP , APU12_MI_1X, 21, 13.0 );
	groupgetresults( results_1B, NUM_SITES );
	msScaleDataAll( -1E3, results_1B, NUM_SITES ); //to uA; defined as current out of pin
	msLogResultAll( dsIdx++, results_1B );
	if(fastBin()) return;

	tmMap.t3_chp1.b.tm_t3_mir = 0;
	tmMap.t3_chp0.b.tm_t3_com = ilimhalve_n | allOff;
	serial.write( tmMap.t3_chp0 );
	serial.write( tmMap.t3_chp1 );
	serial.run();

	apu12set( CP2_APU_GP, APU12_FV, 12, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	apu12set( CP4_APU_GP, APU12_FV, 12, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	apu12set( CP1_APU_GP, APU12_FV, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	apu12set( CP3_APU_GP, APU12_FV, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

	tmMap.t3_chp1.b.tm_t3_mir = 0;
	tmMap.t3_chp0.b.tm_t3_com = ilimhalve_n | swd_swe;
	serial.write( tmMap.t3_chp1 );
	serial.write( tmMap.t3_chp0 );
	tmMap.t3_chp1.b.tm_t3_shove = 4;
	serial.write( tmMap.t3_chp1 );
	serial.run();

	lwait( 100 MS ); //SHOVE TIME

	tmMap.t3_chp1.b.tm_t3_shove = 0;
	tmMap.t3_chp0.b.tm_t3_com = ilimhalve_n | allOff;
	serial.write( tmMap.t3_chp1 );
	serial.write( tmMap.t3_chp0 );
	serial.run();

	apu12set( CP2_APU_GP,  APU12_FV, 12, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	apu12set( CP4_APU_GP,  APU12_FV, 12, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	apu12set( CP1_APU_GP,  APU12_FV, 0.5, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	apu12set( CP3_APU_GP,  APU12_FV, 0.5, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

	tmMap.t3_chp1.b.tm_t3_mir = 4;
	tmMap.t3_chp0.b.tm_t3_com = ilimhalve_n | swd_swe;
	serial.write( tmMap.t3_chp1 );
	serial.write( tmMap.t3_chp0 );
	serial.run();
	lwait( 1 MS );

	apu12mi( CP1_APU_GP , APU12_MI_1X, 21, 13.0 );
	groupgetresults( results_1C, NUM_SITES );
	msScaleDataAll( -1E3, results_1C, NUM_SITES ); //to uA; defined as current out of pin
	msLogResultAll( dsIdx++, results_1C );
	if(fastBin()) return;

	apu12mi( CP3_APU_GP , APU12_MI_1X, 21, 13.0 );
	groupgetresults( results_1D, NUM_SITES );
	msScaleDataAll( -1E3, results_1D, NUM_SITES ); //to uA; defined as current out of pin
	msLogResultAll( dsIdx++, results_1D );
	if(fastBin()) return;

	FOR_EACH_SITE( site )
	{
		msLogResult( site,dsIdx, results_1A[site].value - results_1C[site].value);
		msLogResult( site,dsIdx+1, results_1B[site].value - results_1D[site].value);
	}
	dsIdx+=2;
	if(fastBin()) return;

	tmMap.t3_chp1.b.tm_t3_mir = 0;
	tmMap.t3_chp0.b.tm_t3_com = ilimhalve_n | allOff;
	serial.write( tmMap.t3_chp0 );
	serial.write( tmMap.t3_chp1 );
	serial.run();

	///////////////////////////////////////
	// Case - SWH
	///////////////////////////////////////

	apu12set( CP2_APU_GP,  APU12_FV, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	apu12set( CP4_APU_GP,  APU12_FV, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	apu12set( CP1_APU_GP,  APU12_FV, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	apu12set( CP3_APU_GP,  APU12_FV, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	
	tmMap.t3_chp1.b.tm_t3_mir = 0x7;
	tmMap.t3_chp0.b.tm_t3_com = ilimhalve_n | swh;
	serial.write( tmMap.t3_chp1 );
	serial.write( tmMap.t3_chp0 );
	serial.run();
	lwait( 30 MS );

	apu12mi( CP4_APU_GP , APU12_MI_1X, 21, 13.0 );
	groupgetresults( results_2A, NUM_SITES );
	msScaleDataAll( -1E3, results_2A, NUM_SITES ); //to uA; defined as current out of pin
	msLogResultAll( dsIdx++, results_2A );
	if(fastBin()) return;
	
	tmMap.t3_chp1.b.tm_t3_mir = 0x00;
	tmMap.t3_chp0.b.tm_t3_com = ilimhalve_n | allOff;
	serial.write( tmMap.t3_chp0 );
	serial.write( tmMap.t3_chp1 );
	serial.run();

	apu12set( CP2_APU_GP,  APU12_FV, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	apu12set( CP4_APU_GP,  APU12_FV, 12, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	apu12set( CP1_APU_GP,  APU12_FV, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	apu12set( CP3_APU_GP,  APU12_FV, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

	tmMap.t3_chp0.b.tm_t3_com = ilimhalve_n | swh;
	serial.write( tmMap.t3_chp0 );
	tmMap.t3_chp1.b.tm_t3_shove = 0x7;
	serial.write( tmMap.t3_chp1 );
	serial.run();

	lwait( 100 MS ); //SHOVE TIME

	tmMap.t3_chp1.b.tm_t3_shove = 0;
	serial.write( tmMap.t3_chp1 );
	tmMap.t3_chp0.b.tm_t3_com = ilimhalve_n | allOff;
	serial.write( tmMap.t3_chp0 );
	serial.run();

	apu12set( CP4_APU_GP, APU12_FV, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

	tmMap.t3_chp1.b.tm_t3_mir = 7;
	tmMap.t3_chp0.b.tm_t3_com = ilimhalve_n | swh;
	serial.write( tmMap.t3_chp1 );
	serial.write( tmMap.t3_chp0 );
	serial.run();
	lwait( 1 MS );

	apu12mi( CP4_APU_GP , APU12_MI_1X, 21, 13.0 );
	groupgetresults( results_2B, NUM_SITES );
	msScaleDataAll( -1E3, results_2B, NUM_SITES ); //to uA; defined as current out of pin
	msLogResultAll( dsIdx++, results_2B );
	if(fastBin()) return;

	FOR_EACH_SITE( site )
	{
		msLogResult( site,dsIdx, results_2A[site].value - results_2B[site].value);
	}
	dsIdx++;
	if(fastBin()) return;

	tmMap.t3_chp1.b.tm_t3_mir = 0;
	tmMap.t3_chp0.b.tm_t3_com = ilimhalve_n | allOff;
	serial.write( tmMap.t3_chp0 );
	serial.write( tmMap.t3_chp1 );
	serial.run();

	///////////////////////////////////////
	// Case - SWG
	///////////////////////////////////////
	apu12set( CP2_APU_GP,  APU12_FV, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	apu12set( CP4_APU_GP,  APU12_FV, 12.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	apu12set( CP1_APU_GP,  APU12_FV, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	apu12set( CP3_APU_GP,  APU12_FV, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

	tmMap.t3_chp1.b.tm_t3_mir = 6;
	tmMap.t3_chp0.b.tm_t3_com = ilimhalve_n | swg;
	serial.write( tmMap.t3_chp1 );
	serial.write( tmMap.t3_chp0 );
	serial.run();
	lwait( 40 MS );

	apu12mi( CP2_APU_GP , APU12_MI_1X, 21, 13.0 );
	groupgetresults( results_3A, NUM_SITES );
	msScaleDataAll( -1E3, results_3A, NUM_SITES ); //to uA; defined as current out of pin
	msLogResultAll( dsIdx++, results_3A );
	if(fastBin()) return;
	
	tmMap.t3_chp1.b.tm_t3_mir = 0;
	tmMap.t3_chp0.b.tm_t3_com = ilimhalve_n | allOff;
	serial.write( tmMap.t3_chp0 );
	serial.write( tmMap.t3_chp1 );
	serial.run();

	apu12set( CP2_APU_GP,  APU12_FV, 12, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

	tmMap.t3_chp1.b.tm_t3_mir = 0;
	tmMap.t3_chp0.b.tm_t3_com = ilimhalve_n | swg;
	serial.write( tmMap.t3_chp1 );
	serial.write( tmMap.t3_chp0 );
	tmMap.t3_chp1.b.tm_t3_shove = 6;
	serial.write( tmMap.t3_chp1 );
	serial.run();

	lwait( 100 MS ); //SHOVE TIME

	tmMap.t3_chp1.b.tm_t3_shove = 0;
	serial.write( tmMap.t3_chp1 );
	serial.run();

	tmMap.t3_chp1.b.tm_t3_mir = 0;
	tmMap.t3_chp0.b.tm_t3_com = ilimhalve_n | allOff;
	serial.write( tmMap.t3_chp1 );
	serial.write( tmMap.t3_chp0 );
	serial.run();

	apu12set( CP2_APU_GP,  APU12_FV, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

	tmMap.t3_chp1.b.tm_t3_mir = 6;
	tmMap.t3_chp0.b.tm_t3_com = ilimhalve_n | swg;
	serial.write( tmMap.t3_chp1 );
	serial.write( tmMap.t3_chp0 );
	serial.run();
	lwait( 1 MS );

	apu12mi( CP2_APU_GP , APU12_MI_1X, 21, 13.0 );
	groupgetresults( results_3B, NUM_SITES );
	msScaleDataAll( -1E3, results_3B, NUM_SITES ); //to uA; defined as current out of pin
	msLogResultAll( dsIdx++, results_3B );
	if(fastBin()) return;

	FOR_EACH_SITE( site )
	{
		msLogResult( site,dsIdx, results_3A[site].value - results_3B[site].value);
	}
	dsIdx++;
	if(fastBin()) return;

	tmMap.t3_chp1.b.tm_t3_mir = 0;
	tmMap.t3_chp0.b.tm_t3_com = ilimhalve_n | allOff;
	serial.write( tmMap.t3_chp0 );
	serial.write( tmMap.t3_chp1 );
	serial.run();

	///////////////////////////////////////
	// Case - SWB
	///////////////////////////////////////

	apu12set( CP2_APU_GP,  APU12_FV, 12.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	apu12set( CP4_APU_GP,  APU12_FV, 12.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	apu12set( CP1_APU_GP,  APU12_FV, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	apu12set( CP3_APU_GP,  APU12_FV, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

	tmMap.t3_chp1.b.tm_t3_mir = 2;
	tmMap.t3_chp0.b.tm_t3_com = ilimhalve_n | swa_swb;
	serial.write( tmMap.t3_chp1 );
	serial.write( tmMap.t3_chp0 );
	serial.run();
	lwait( 20 MS );

	apu12mi( CP3_APU_GP , APU12_MI_1X, 21, 13.0 );
	groupgetresults( results_4A, NUM_SITES );
	msScaleDataAll( -1E3, results_4A, NUM_SITES ); //to uA; defined as current out of pin
	msLogResultAll( dsIdx++, results_4A );
	if(fastBin()) return;

	tmMap.t3_chp1.b.tm_t3_mir = 0;
	tmMap.t3_chp0.b.tm_t3_com = ilimhalve_n | allOff;
	serial.write( tmMap.t3_chp0 );
	serial.write( tmMap.t3_chp1 );
	serial.run();

	apu12set( CP2_APU_GP,  APU12_FV, 12, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	apu12set( CP4_APU_GP,  APU12_FV, 12, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	apu12set( CP3_APU_GP,  APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	apu12set( CP1_APU_GP,  APU12_FV, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

	tmMap.t3_chp1.b.tm_t3_mir = 0;
	tmMap.t3_chp0.b.tm_t3_com = ilimhalve_n | swa_swb;
	serial.write( tmMap.t3_chp1 );
	serial.write( tmMap.t3_chp0 );
	tmMap.t3_chp1.b.tm_t3_shove = 2;
	serial.write( tmMap.t3_chp1 );
	serial.run();

	lwait( 100 MS ); //SHOVE TIME

	tmMap.t3_chp1.b.tm_t3_shove = 0;
	serial.write( tmMap.t3_chp1 );
	serial.run();

	tmMap.t3_chp1.b.tm_t3_mir = 0;
	tmMap.t3_chp0.b.tm_t3_com = ilimhalve_n | allOff;
	serial.write( tmMap.t3_chp1 );
	serial.write( tmMap.t3_chp0 );
	serial.run();

	apu12set( CP3_APU_GP,  APU12_FV, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

	tmMap.t3_chp1.b.tm_t3_mir = 2;
	tmMap.t3_chp0.b.tm_t3_com = ilimhalve_n | swa_swb;
	serial.write( tmMap.t3_chp1 );
	serial.write( tmMap.t3_chp0 );
	serial.run();
	lwait( 1 MS );

	apu12mi( CP3_APU_GP , APU12_MI_1X, 21, 13.0 );
	groupgetresults( results_4B, NUM_SITES );
	msScaleDataAll( -1E3, results_4B, NUM_SITES ); //to uA; defined as current out of pin
	msLogResultAll( dsIdx++, results_4B );
	if(fastBin()) return;

	FOR_EACH_SITE( site )
	{
		msLogResult( site,dsIdx, results_4A[site].value - results_4B[site].value);
	}
	dsIdx++;
	if(fastBin()) return;

	tmMap.t3_chp1.b.tm_t3_mir = 0;
	tmMap.t3_chp0.b.tm_t3_com = ilimhalve_n | allOff;
	serial.write( tmMap.t3_chp0 );
	serial.write( tmMap.t3_chp1 );
	serial.run();

	///////////////////////////////////////
	// Case - SWC
	///////////////////////////////////////

	apu12set( CP2_APU_GP,  APU12_FV, 12, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	apu12set( CP4_APU_GP,  APU12_FV, 12, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	apu12set( CP1_APU_GP,  APU12_FV, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	apu12set( CP3_APU_GP,  APU12_FV, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

	tmMap.t3_chp1.b.tm_t3_mir = 3;
	tmMap.t3_chp0.b.tm_t3_com = ilimhalve_n | swa_swc;
	serial.write( tmMap.t3_chp1 );
	serial.write( tmMap.t3_chp0 );
	serial.run();
	lwait( 20 MS );

	apu12mi( CP1_APU_GP , APU12_MI_1X, 21, 13.0 );
	groupgetresults( results_5A, NUM_SITES );
	msScaleDataAll( -1E3, results_5A, NUM_SITES ); //to uA; defined as current out of pin
	msLogResultAll( dsIdx++, results_5A );
	if(fastBin()) return;

	tmMap.t3_chp1.b.tm_t3_mir = 0;
	tmMap.t3_chp0.b.tm_t3_com = ilimhalve_n | allOff;
	serial.write( tmMap.t3_chp0 );
	serial.write( tmMap.t3_chp1 );
	serial.run();

	apu12set( CP2_APU_GP,  APU12_FV, 12, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	apu12set( CP4_APU_GP,  APU12_FV, 12, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	apu12set( CP1_APU_GP,  APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	apu12set( CP3_APU_GP,  APU12_FV, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

	tmMap.t3_chp1.b.tm_t3_mir = 0;
	tmMap.t3_chp0.b.tm_t3_com = ilimhalve_n | swa_swc;
	serial.write( tmMap.t3_chp1 );
	serial.write( tmMap.t3_chp0 );
	tmMap.t3_chp1.b.tm_t3_shove = 3;
	serial.write( tmMap.t3_chp1 );
	serial.run();

	lwait( 100 MS ); //SHOVE TIME

	tmMap.t3_chp1.b.tm_t3_shove = 0;
	serial.write( tmMap.t3_chp1 );
	serial.run();

	tmMap.t3_chp1.b.tm_t3_mir = 0;
	tmMap.t3_chp0.b.tm_t3_com = ilimhalve_n | allOff;
	serial.write( tmMap.t3_chp1 );
	serial.write( tmMap.t3_chp0 );
	serial.run();

	apu12set( CP1_APU_GP,  APU12_FV, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

	tmMap.t3_chp1.b.tm_t3_mir = 3;
	tmMap.t3_chp0.b.tm_t3_com = ilimhalve_n | swa_swc;
	serial.write( tmMap.t3_chp1 );
	serial.write( tmMap.t3_chp0 );
	serial.run();
	lwait( 1 MS );

	apu12mi( CP1_APU_GP , APU12_MI_1X, 21, 13.0 );
	groupgetresults( results_5B, NUM_SITES );
	msScaleDataAll( -1E3, results_5B, NUM_SITES ); //to uA; defined as current out of pin
	msLogResultAll( dsIdx++, results_5B );
	if(fastBin()) return;

	FOR_EACH_SITE( site )
	{
		msLogResult( site,dsIdx, results_5A[site].value - results_5B[site].value);
	}
	dsIdx++;
	if(fastBin()) return;

	tmMap.t3_chp1.b.tm_t3_mir = 0;
	tmMap.t3_chp0.b.tm_t3_com = ilimhalve_n | allOff;
	serial.write( tmMap.t3_chp1 );
	serial.write( tmMap.t3_chp0 );
	serial.run();

	///////////////////////////////////////
	// Case - SWF
	///////////////////////////////////////

	apu12set( CP2_APU_GP,  APU12_FV, 12, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	apu12set( CP4_APU_GP,  APU12_FV, 12, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	apu12set( CP1_APU_GP,  APU12_FV, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	apu12set( CP3_APU_GP,  APU12_FV, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

	tmMap.t3_chp1.b.tm_t3_mir = 5;
	tmMap.t3_chp0.b.tm_t3_com = ilimhalve_n | swc_swf;
	serial.write( tmMap.t3_chp1 );
	serial.write( tmMap.t3_chp0 );
	serial.run();
	lwait( 35 MS );

	apu12mi( CP1_APU_GP , APU12_MI_1X, 21, 13.0 );
	groupgetresults( results_6A, NUM_SITES );
	msScaleDataAll( -1E3, results_6A, NUM_SITES ); //to uA; defined as current out of pin
	msLogResultAll( dsIdx++, results_6A );
	if(fastBin()) return;

	tmMap.t3_chp1.b.tm_t3_mir = 0;
	tmMap.t3_chp0.b.tm_t3_com = ilimhalve_n | allOff;
	serial.write( tmMap.t3_chp0 );
	serial.write( tmMap.t3_chp1 );
	serial.run();

	apu12set( CP2_APU_GP,  APU12_FV, 12, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	apu12set( CP4_APU_GP,  APU12_FV, 12, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	apu12set( CP1_APU_GP,  APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	apu12set( CP3_APU_GP,  APU12_FV, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

	tmMap.t3_chp1.b.tm_t3_mir = 0;
	tmMap.t3_chp0.b.tm_t3_com = ilimhalve_n | swc_swf;
	serial.write( tmMap.t3_chp1 );
	serial.write( tmMap.t3_chp0 );
	tmMap.t3_chp1.b.tm_t3_shove = 5;
	serial.write( tmMap.t3_chp1 );
	serial.run();

	lwait( 100 MS ); //SHOVE TIME

	tmMap.t3_chp1.b.tm_t3_shove = 0;
	serial.write( tmMap.t3_chp1 );
	serial.run();

	tmMap.t3_chp1.b.tm_t3_mir = 0;
	tmMap.t3_chp0.b.tm_t3_com = ilimhalve_n | allOff;
	serial.write( tmMap.t3_chp1 );
	serial.write( tmMap.t3_chp0 );
	serial.run();

	apu12set( CP1_APU_GP,  APU12_FV, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

	tmMap.t3_chp1.b.tm_t3_mir = 5;
	tmMap.t3_chp0.b.tm_t3_com = ilimhalve_n | swc_swf;
	serial.write( tmMap.t3_chp1 );
	serial.write( tmMap.t3_chp0 );
	serial.run();
	lwait( 1 MS );

	apu12mi( CP1_APU_GP , APU12_MI_1X, 21, 13.0 );
	groupgetresults( results_6B, NUM_SITES );
	msScaleDataAll( -1E3, results_6B, NUM_SITES ); //to uA; defined as current out of pin
	msLogResultAll( dsIdx++, results_6B );
	if(fastBin()) return;

	FOR_EACH_SITE( site )
	{
		msLogResult( site,dsIdx, results_6A[site].value - results_6B[site].value);
	}
	dsIdx++;
	if(fastBin()) return;

	tmMap.t3_chp1.b.tm_t3_mir = 0;
	tmMap.t3_chp0.b.tm_t3_com = ilimhalve_n | allOff;
	serial.write( tmMap.t3_chp0 );
	serial.write( tmMap.t3_chp1 );
	serial.run();

	///////////////////////////////////////
	// Case - SWA
	///////////////////////////////////////

	apu12set( CP2_APU_GP,  APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	apu12set( CP4_APU_GP,  APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	apu12set( CP1_APU_GP,  APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	apu12set( CP3_APU_GP,  APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	sp100set( VREG_spu, SP_FV, 0, SP_30V, SP_100MA  );

	tmMap.t3_chp0.b.tm_t3_com = ilimhalve_n | allOff;
	serial.write( tmMap.t3_chp0 );
	tmMap.t3_chp1.b.tm_t3_mir = 1;
	serial.write( tmMap.t3_chp1 );
	serial.run();
	lwait( 50 MS );

	sp100mi( VREG_spu, SP_MV_1X, SP_MI_10X, 21, 13.0 );
	groupgetresults( results_7A, NUM_SITES );
	msScaleDataAll( -1E3, results_7A, NUM_SITES ); //to uA; defined as current out of pin
	msLogResultAll( dsIdx++, results_7A );
	if(fastBin()) return;

	tmMap.t3_chp1.b.tm_t3_mir = 0;
	serial.write( tmMap.t3_chp1 );
	serial.run();

	sp100set( VREG_spu, SP_OFF, 12, SP_30V, SP_100MA  );

	tmMap.t3_chp1.b.tm_t3_shove = 1;
	serial.write( tmMap.t3_chp1 );
	serial.run();

	lwait( 100 MS ); //SHOVE TIME

	tmMap.t3_chp1.b.tm_t3_shove = 0;
	serial.write( tmMap.t3_chp1 );
	serial.run();

	sp100set( VREG_spu, SP_FV, 0, SP_30V, SP_100MA  );
	
	tmMap.t3_chp1.b.tm_t3_mir = 1;
	serial.write( tmMap.t3_chp1 );
	serial.run();
	lwait( 1 MS );

	sp100mi( VREG_spu, SP_MV_1X, SP_MI_10X, 21, 13.0 );
	groupgetresults( results_7B, NUM_SITES );
	msScaleDataAll( -1E3, results_7B, NUM_SITES ); //to uA; defined as current out of pin
	msLogResultAll( dsIdx++, results_7B );
	if(fastBin()) return;	

	FOR_EACH_SITE( site )
	{
		msLogResult( site,dsIdx, results_7A[site].value - results_7B[site].value);
	}
	dsIdx++;
	if(fastBin()) return;

	tmMap.t3_chp1.b.tm_t3_mir = 0;
	serial.write( tmMap.t3_chp1 );
	serial.run();



}
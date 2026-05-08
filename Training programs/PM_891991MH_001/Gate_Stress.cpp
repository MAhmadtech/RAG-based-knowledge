#include	"includes.h"

// Test Function: Gate_Stress
ETS_PRGFLOW_FUNC Gate_Stress( int DSIndex, LPCTSTR TestLabel )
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

	RESULTS_STR		GHU_pre[NUM_SITES*3],
					GHU_post[NUM_SITES*3],
					GLU_pre[NUM_SITES*3],
					GLU_post[NUM_SITES*3],
					GHD_pre[NUM_SITES*3],
					GHD_post[NUM_SITES*3],
					GLD_pre[NUM_SITES*3],
					GLD_post[NUM_SITES*3];

	double			delta[NUM_SITES][3][2][2]; //[A, B, or C][GL or GH][Up or Down]

	int				i, site;
	
	if( ((location == PROBETEST		&& probe_pass == PREBAKE	) ||
		(location == PACKAGETEST	&& temperature != HOT		) ||
		(location == PACKAGETEST	&& limits == CI_LIMITS		)) &&
		!force_trim_pass )
			return		( msSiteStat( MS_ALL ) );	//skip SHOVE testing

	//if( limits == CI_LIMITS )	//never run in CI
	//	return( msSiteStat( MS_ALL ) ); // Return w/status
	//
	//if( location == PROBETEST && probe_pass == POSTBAKE )
	//	return		( msSiteStat( MS_ALL ) );

    ///////////////////////////////////////////
	//	                         H H H
	//	                         A B C  R
	//	                       E |L|L|L S
	//                         N |A|B|C T
	dpinforce("ParallelPins", "- ------ 0", DIG_HI, DIG_LO, MS_ALL );	// Sleep 

	sp100setcapload( SPU3_UP4_VBB_S1_GP, SP_FV, 0.0, SP_100V, SP_100MA, 2 );
	lwait(1 MS );

	////////////////////////////////////////////////////////////////////////////////////////////
	//Connect a single SPU to Vreg, CA, CB, and CC
	////////////////////////////////////////////////////////////////////////////////////////////
	maton( MTX_SPU2H_GP, MTX0_VREG_GP , FALSE );		//SPU2 to Vreg
	maton( MTX_SPU2H_GP, MTX2_MPU88A_H_HCM_GP, FALSE );	//SPU2 to MPU (use for connection to Cx pins)
	cbitclose(	C38_MPUHL_QMS_to_MTX,					//MTX to HCM via MPU lines	(use for connection to Cx pins)
				C11_2p2UF_to_BLEEDER_or_VREG,
				C2_APU_to_Sx); 
	lwait(3 MS);
	hcmuxon( MPU_HCM1_GP, HCMxA_Relay, HCMUX_RESET_ON, HCMUX_WAIT_OFF );		// CA
	hcmuxon( MPU_HCM1_GP, HCMxB_Relay, HCMUX_RESET_OFF, HCMUX_WAIT_OFF );		// CB	
	hcmuxon( MPU_HCM1_GP, HCMxC_Relay, HCMUX_RESET_OFF, HCMUX_WAIT_ON );		// CC
	////////////////////////////////////////////////////////////////////////////////////////////

	sp100set( SPU3_UP4_VBB_S1_GP, SP_FV, VBB_NOM, SP_100V, SP_100MA );
	sp100set( SPU2_MTX_VREG_UP3_CC_GP, SP_FI, 0.0, SP_30V, SP_100MA );

	///////////////////////////////////////////
	//	                         H H H
	//	                         A B C  R
	//	                       E |L|L|L S
	//                         N |A|B|C T
	dpinforce("ParallelPins", "- ------ 1", DIG_HI, DIG_LO, MS_ALL );	// Wake 
	lwait(2 MS);
  
	//FOR_EACH_SITE( site )
	//{
	//	payload[site] = 0x7E;	//Mask all Faults
	//}
	//serial_write( 0x19, payload, CUSTOMER_WRITE );

	//FOR_EACH_SITE( site )
	//{
	//	payload[site] = 0x37E;	//Mask all Faults					
	//}
	//serial_write( 0x1A, payload, CUSTOMER_WRITE );

	//FOR_EACH_SITE( site )
	//{
	//	payload[site] = 0x3C0;	//Mask all Faults					
	//}
	//serial_write( 0x1B, payload, CUSTOMER_WRITE );
	mask_all_faults();
	
	FOR_EACH_SITE( site )
	{
		payload[site] = 0x000;			
	}
	serial_write( CONFIG_3, payload, CUSTOMER_WRITE );

	FOR_EACH_SITE( site )
	{
		payload[site] = 0x000;			
	}
	serial_write( CONFIG_4, payload, CUSTOMER_WRITE );

	sp100set( SPU2_MTX_VREG_UP3_CC_GP, SP_FV, 4.2, SP_30V, SP_100MA );	//per design spec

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

	////////////////////////////////////////////////////////////////////////////////////////////
	//Pre-Measurement on Sx and LSSx
	////////////////////////////////////////////////////////////////////////////////////////////

	//apu12set( APU_Sx_GP, APU12_FI, 0.0, APU12_10V, APU12_200MA, APU12_PIN_TO_VI );	//optorelay to ground is not strong enough to hold Sx at ground
	//apu12set( APU_LSSX_GP, APU12_FI, 0.0, APU12_10V, APU12_200MA, APU12_PIN_TO_VI );	//optorelay to ground is not strong enough to hold LSSx at ground
	
	apu12set( APU_Sx_GP, APU12_FV, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );	//optorelay to ground is not strong enough to hold Sx at ground
	apu12set( APU_LSSX_GP, APU12_FV, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );	//optorelay to ground is not strong enough to hold LSSx at ground
	
	lwait(2 MS);

	cbitopen( C57_Sx_to_PGND,
			  C58_LSSx_to_PGND);

	lwait(3 MS );
	
	///////////////////////////////////////////
	//	                         H H H
	//	                         A B C  R
	//	                       E |L|L|L S
	//                         N |A|B|C T
	dpinforce("ParallelPins", "- 111111 1", DIG_HI, DIG_LO, MS_ALL );	// Wake - Don't turn enable on, using TM instead
	lwait(2 MS);

	apu12mi( APU_Sx_GP , APU12_MI_1X, 21, 10 );
	groupgetresults( GHU_pre, NUM_SITES*3 );
	msScaleDataAll( 1E3, GHU_pre, NUM_SITES*3 );

	apu12mi( APU_LSSX_GP, APU12_MI_1X, 21, 10 );
	groupgetresults( GLU_pre, NUM_SITES*3 );
	msScaleDataAll( 1E3, GLU_pre, NUM_SITES*3 );

	sp100set( SPU2_MTX_VREG_UP3_CC_GP, SP_FV, 7.2, SP_30V, SP_100MA );	//per design spec

	FOR_EACH_SITE( site )
	{
		payload[site] = tm_driver_H_gate_stress;			
	}
	serial_write( TM_R25, payload, TEST_WRITE );

	FOR_EACH_SITE( site )
	{
		payload[site] = DIS_BOOT_CHARGE;			
	}
	serial_write( TM_R26, payload, TEST_WRITE );

	lwait(50 MS ); //stress time per PEG

	sp100set( SPU2_MTX_VREG_UP3_CC_GP, SP_FV, 4.2, SP_30V, SP_100MA );	//per design spec
	
	lwait(1 MS );

	apu12mi( APU_Sx_GP , APU12_MI_1X, 21, 10 );
	groupgetresults( GHU_post, NUM_SITES*3 );
	msScaleDataAll( 1E3, GHU_post, NUM_SITES*3 );

	apu12mi( APU_LSSX_GP, APU12_MI_1X, 21, 10 );
	groupgetresults( GLU_post, NUM_SITES*3 );
	msScaleDataAll( 1E3, GLU_post, NUM_SITES*3 );

	//////////////////////////////////////////
	//	                         H H H
	//	                         A B C  R
	//	                       E |L|L|L S
	//                         N |A|B|C T
	dpinforce("ParallelPins", "- ------ 1", DIG_HI, DIG_LO, MS_ALL );	// Wake 
	lwait(2 MS);

	apu12set( APU_Sx_GP, APU12_FV, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );	//optorelay to ground is not strong enough to hold Sx at ground
	apu12set( APU_LSSX_GP, APU12_FV, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );	//optorelay to ground is not strong enough to hold LSSx at ground
	
	lwait(2 MS);

	cbitopen( C57_Sx_to_PGND,
			  C58_LSSx_to_PGND);

	lwait(3 MS );

	FOR_EACH_SITE( site )
	{
		payload[site] = tm_driver_L_gate_stress;			
	}
	serial_write( TM_R25, payload, TEST_WRITE );

	FOR_EACH_SITE( site )
	{
		payload[site] = DIS_BOOT_CHARGE;			
	}
	serial_write( TM_R26, payload, TEST_WRITE );

	lwait(1 MS );

	sp100set( SPU2_MTX_VREG_UP3_CC_GP, SP_FV, 7.0, SP_30V, SP_100MA );	//per design spec

	lwait(1 MS );

	apu12mi( APU_Sx_GP , APU12_MI_1X, 21, 10 );
	groupgetresults( GHD_pre, NUM_SITES*3 );
	msScaleDataAll( 1E3, GHD_pre, NUM_SITES*3 );

	apu12mi( APU_LSSX_GP, APU12_MI_1X, 21, 10 );
	groupgetresults( GLD_pre, NUM_SITES*3 );
	msScaleDataAll( 1E3, GLD_pre, NUM_SITES*3 );

	sp100set( SPU2_MTX_VREG_UP3_CC_GP, SP_FV, 11.0, SP_30V, SP_100MA );	//per design spec
	lwait(50 MS ); //stress time per PEG

	sp100set( SPU2_MTX_VREG_UP3_CC_GP, SP_FV, 7.0, SP_30V, SP_100MA );	//per design spec
	lwait(1 MS ); 

	apu12mi( APU_Sx_GP , APU12_MI_1X, 21, 10 );
	groupgetresults( GHD_post, NUM_SITES*3 );
	msScaleDataAll( 1E3, GHD_post, NUM_SITES*3 );

	apu12mi( APU_LSSX_GP, APU12_MI_1X, 21, 10 );
	groupgetresults( GLD_post, NUM_SITES*3 );
	msScaleDataAll( 1E3, GLD_post, NUM_SITES*3 );

	///////////////////////////////////////////////////////////////////////////////////////////////
	//	Datalogging
	///////////////////////////////////////////////////////////////////////////////////////////////

	for(i=0;i<3;i++)
		msLogResultAll( DSIndex++, GHU_pre, NUM_SITES*3, i, 3 );
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	for(i=0;i<3;i++)
		msLogResultAll( DSIndex++, GLU_pre, NUM_SITES*3, i, 3 );
	if(fastBin()) return( msSiteStat( MS_ALL ) );
	
	for(i=0;i<3;i++)
		msLogResultAll( DSIndex++, GHD_pre, NUM_SITES*3, i, 3 );
	if(fastBin()) return( msSiteStat( MS_ALL ) );
	
	for(i=0;i<3;i++)
		msLogResultAll( DSIndex++, GLD_pre, NUM_SITES*3, i, 3 );	
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	for(i=0;i<3;i++)
		msLogResultAll( DSIndex++, GHU_post, NUM_SITES*3, i, 3 );
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	for(i=0;i<3;i++)
		msLogResultAll( DSIndex++, GLU_post, NUM_SITES*3, i, 3 );
	if(fastBin()) return( msSiteStat( MS_ALL ) );
	
	for(i=0;i<3;i++)
		msLogResultAll( DSIndex++, GHD_post, NUM_SITES*3, i, 3 );
	if(fastBin()) return( msSiteStat( MS_ALL ) );
	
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
			msLogResult( site,	DSIndex+i*4, delta[site][i][0][0] );	//GL Pullup
			msLogResult( site,  DSIndex+i*4+1, delta[site][i][0][1] );	//GL Pulldown
			msLogResult( site,  DSIndex+i*4+2, delta[site][i][1][0] );	//GH Pullup
			msLogResult( site,  DSIndex+i*4+3, delta[site][i][1][1] );	//GH Pulldown
		}

	}

	//Cleanup

	///////////////////////////////////////////
	//	                         H H H
	//	                         A B C  R
	//	                       E |L|L|L S
	//                         N |A|B|C T
	dpinforce("ParallelPins", "- ------ 0", DIG_HI, DIG_LO, MS_ALL );	// Sleep 

	sp100setcapload( SPU3_UP4_VBB_S1_GP, SP_FV, 0.0, SP_100V, SP_100MA, 2 );
	lwait(1 MS );
	sp100set( SPU2_MTX_VREG_UP3_CC_GP, SP_OFF, 0.0, SP_30V, SP_100MA );

	////////////////////////////////////////////////////////////////////////////////////////////
	//Disconnect a single SPU to Vreg, CA, CB, and CC
	////////////////////////////////////////////////////////////////////////////////////////////
	matoff( MTX_SPU2H_GP, MTX0_VREG_GP , FALSE );			//SPU2 to Vreg
	matoff( MTX_SPU2H_GP, MTX2_MPU88A_H_HCM_GP, FALSE );	//SPU2 to MPU (use for connection to Cx pins)
	cbitopen(	C38_MPUHL_QMS_to_MTX,						//MTX to HCM via MPU lines	(use for connection to Cx pins)	
				C11_2p2UF_to_BLEEDER_or_VREG,
				C2_APU_to_Sx);
	lwait(3 MS);
	hcmuxoff( MPU_HCM1_GP, HCMUX_FS_ALL, HCMUX_RESET_ON);		// Cx
	////////////////////////////////////////////////////////////////////////////////////////////
	cbitclose( C57_Sx_to_PGND,
				C58_LSSx_to_PGND);
	lwait(3 MS);
	apu12set( APU_Sx_GP, APU12_OFF, 0.0, APU12_10V, APU12_200MA, APU12_PIN_TO_VI );	//optorelay to ground is not strong enough to hold Sx at ground
	apu12set( APU_LSSX_GP, APU12_OFF, 0.0, APU12_10V, APU12_200MA, APU12_PIN_TO_VI );	//optorelay to ground is not strong enough to hold LSSx at ground
	
	CPP_TT_LOGGING_v2(1, 0, _DSIndex, testName); //stop TestTime Logging
	delete[] testName; testName = NULL; // Good practice to prevent dangling pointers.

    return( msSiteStat( MS_ALL ) ); // Return w/status
} // END_ETS_PRGFLOW_FUNC

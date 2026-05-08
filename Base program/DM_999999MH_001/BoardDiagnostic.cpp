
#include	"includes.h"

char	*LBC_site_description[]=  { "SITE 1",	"SITE 2",	"SITE 3" , "SITE 4",   "SITE 5" ,  "SITE 6" ,  "SITE 7" ,  "SITE 8" ,   "SITE 9"  , "SITE 10" ,
									"SITE 11",  "SITE 12" , "SITE 13", "SITE 14" , "SITE 15" , "SITE 16" , "SITE 17" , "SITE 18"  , "SITE 19" , "SITE 20" ,
									"SITE 21",  "SITE 22" , "SITE 23", "SITE 24" , "SITE 25" , "SITE 26" , "SITE 27" , "SITE 28"  , "SITE 29" , "SITE 30" ,
									"SITE 31",  "SITE 32" , "SITE 33", "SITE 34" , "SITE 35" , "SITE 36" , "SITE 37" , "SITE 38"  , "SITE 39" , "SITE 40" };

//Declare BoardDiag class; this needs to be declared as bc
BoardDiagnostic bc;

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//																																								  //
//													LBC SOT																										  //
//																																								  //
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

int BoardDiagnostic::BoardDiagnostic_SOT(int bc_SOT)
{
	if (bc_SOT == 'T' || bc_SOT == F1_KEY || bc_SOT == F2_KEY || bc_SOT == F3_KEY || bc_SOT == F4_KEY || bc_SOT == F5_KEY|| bc_SOT == 'R')
		{
			bc.BoardDignostic();
			bc_SOT = 0;
		}
return bc_SOT;
}
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//																																								  //
//													LBC Init																									  //
//																																								  //
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

void BoardDiagnostic::BoardDiagnostic_Init()
{
	//BoardDiagnostic bc;

	//initialize LBCStatus
	for (bc.site=0;bc.site<NUM_SITES;bc.site++)
	{
			bc.LBCStatus[bc.site] = true;
			bc.SiteSwitches[bc.site] = YES;
			bc.allSites[bc.site] = YES;
	}

	bc.LBC = PopupSwitchDialog("Board Diagnostic",LBC_site_description,bc.SiteSwitches ,sizeof(bc.SiteSwitches)/sizeof(BOOL), "Select Sites to Run");

	if (bc.LBC)
	{
		SetTestSwitches( STOP_ON_FAIL,0);

		////////////////////////////////////////////////////////////////
		//     Set Active Site based from User Inputs                 //
		////////////////////////////////////////////////////////////////
		for( int i = 1; i<=NUM_SITES; i++)
			msSetSites(i,bc.SiteSwitches);


		etsprintf("\n Running Board Diagnostics...\n");
		etsprintf("\n TestNumber      Site       Results     Units     LLimit      ULimit    Status     Description\n");
	}

return;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//																																								  //
//													LBC Complete																								  //
//																																								  //
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

void BoardDiagnostic::BoardDiagnostic_Complete(bool SiteStatus[NUM_SITES])
{
	char LBC_PassFail[5];
	int	LBC_site;


	/////////////////////////////////////////////////////////////////
	//                 Board Diag Result Message window            //
	/////////////////////////////////////////////////////////////////
	if (!SiteStatus[0] || !SiteStatus[1] ||!SiteStatus[2] ||!SiteStatus[3] )
	{
		etsprintf("\n Board Diagnostic FAIL!\n");
		FOR_EACH_SITE( LBC_site )
		{
			strcpy(LBC_PassFail,"PASS");
			if (!SiteStatus[LBC_site])
				strcpy(LBC_PassFail,"FAIL");

			etsprintf("\n SITE  %d : %s",LBC_site+1,LBC_PassFail );
		}
		etsMessageBox( "Board Diagnostic FAIL! See Logs for details.", MB_OK );
	}
	else
	{
		etsprintf("\n Board Diagnostic PASS!\n");
		FOR_EACH_SITE( LBC_site )
		{
			strcpy(LBC_PassFail,"PASS");
			if (!SiteStatus[LBC_site])
				strcpy(LBC_PassFail,"FAIL");

			etsprintf("\n SITE  %d : %s",LBC_site+1,LBC_PassFail );
		}
		etsMessageBox( "Board Diagnostic PASS!", MB_OK );
	}

	SetTestSwitches( 0, STOP_ON_FAIL);
	////////////////////////////////////////////////////////////////
	//              Set All Sites Active                          //
	////////////////////////////////////////////////////////////////
	for( int i = 1; i<=NUM_SITES; i++)
		msSetSites(i,bc.allSites);

	etsprintf("\n Board Diagnostics ENABLED! Press Test key to run...\n");

return;
}


////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//																																								  //
//													LBC Datalog all sites																						  //
//																																								  //
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
bool BoardDiagnostic::LBC_LogResultsAll(double LBCTestNumber, const char LBCDescription[], double LBC_LL, double LBC_UL, const char LBC_Unit[], RESULTS_STR *LBC_results, bool LBC_SiteStat[NUM_SITES])
{
	char PassFail[5];
	int	LBC_site;
	
	
	FOR_EACH_SITE( LBC_site )
	{
		strcpy(PassFail,"PASS");
		if ((LBC_results[LBC_site].value < LBC_LL)||(LBC_results[LBC_site].value > LBC_UL))
		{
			strcpy(PassFail,"FAIL");
			LBC_SiteStat[LBC_site] = false;
		}

		etsprintf("\n %13.3f %9d %13.4f     %3s%13.4f%13.4f     %s     %s",LBCTestNumber, LBC_site+1, LBC_results[LBC_site].value,LBC_Unit, LBC_LL, LBC_UL, PassFail, LBCDescription );
	}

	return LBC_SiteStat; 
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//																																								  //
//														LBC Datalog 1 site																						  //												
//																																								  //
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
bool BoardDiagnostic::LBC_LogResults(double LBCTestNumber, const char LBCDescription[], double LBC_LL, double LBC_UL, const char LBC_Unit[], double LBC_results, int LBC_site,bool LBC_SiteStat[NUM_SITES])
{
	char PassFail[5];
	
	

	strcpy(PassFail,"PASS");
	if ((LBC_results< LBC_LL)||(LBC_results > LBC_UL))
	{
		strcpy(PassFail,"FAIL");
		LBC_SiteStat[LBC_site]= false;
	}

	etsprintf("\n %13.3f %9d %13.4f     %3s%13.4f%13.4f     %s     %s",LBCTestNumber, LBC_site+1, LBC_results,LBC_Unit, LBC_LL, LBC_UL, PassFail, LBCDescription );
	
	return LBC_SiteStat; 
}

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//																																									   //
//                                              Board Diagnostic Function																							   //
//																																									   //
//																																									   //
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

void BoardDiagnostic::BoardDignostic()
{

	///////////////////////////////////////////////////////////////////
	////                 Board Diag initialization		             //
	///////////////////////////////////////////////////////////////////

	bc.BoardDiagnostic_Init();
	
	/////////////////////////////////////////////////////////////////
	//                Add LBC Tests Here!                          //
	/////////////////////////////////////////////////////////////////

	RESULTS_STR		LBC_results[NUM_SITES];
	double dUpperClamp = 0.110;
	double dLowerClamp = 0.090;
	//double result;
	RESULTS_STR V1[NUM_SITES],
				V2[NUM_SITES];

	//Actual Tests Page 1 
	//Relays connected to VBB
	//Tests 1.xxx tests are relay tests
	//		2.xxx tests are cap tests
	//		3.xxx tests are resistor tests

	cbitclose(	//CBIT_36_Connect_VBB1_to_22uF_Cap_Disconnect_VBB1_From_VBB2, 						
				//CBIT_51_Connect_SPU_to_VBB2_and_SPU_to_LSS2_and_APU_to_OUTA,
				//CBIT_52_Connect_APU_to_VBB2_and_QMS_to_LSS2_and_APU_to_OUTB,
				//CBIT_53_Connect_QMS_to_VBB2_and_APU_to_OUTC,
				CBIT_54_Connect_SPU_to_VBB);

	gprclosek(	GPK7_Connect_SPU_to_VBB1 );

	//sp100set( VBB1_SPU_GP, SP_FV, 0.1, SP_30V, SP_100MA ); //Set SPU1 to 0.1mA to check xR1
	//sp100set( VBB_VREG_SPU_GP, SP_FI, 0.0, SP_30V, SP_100MA );
	//lwait	( 10 MSEC );
	//sp100mv	( VBB_VREG_SPU_GP , SP_MV_1X, SP_MI_1X, 10, 13.0 );	//Make sure that SPU1 and SPU2 are both connected to VBB1
	//groupgetresults( LBC_results, NUM_SITES );
	//bc.LBC_LogResultsAll( 3.000,	"xKK7A_xK36_and_xR1",	0.085,		0.115,	"V",	LBC_results, bc.LBCStatus );
	//sp100set( VBB1_SPU_GP, SP_OFF, 0.0, SP_30V, SP_100MA );	
	////gpropenk(	GPK7_Connect_SPU_to_VBB1 ); //connect VBB1 back to VBB2

	sp100set( VBB_VREG_SPU_GP, SP_FI, 0.0, SP_30V, SP_100MA );
	sp100set( VBB1_SPU_GP, SP_FV, 0.1, SP_30V, SP_100MA ); //Set SPU1 to 100mV will verify GPK7 and CBIT 54 are closed
	lwait	( 5 MSEC );
	sp100mv	( VBB_VREG_SPU_GP , SP_MV_1X, SP_MI_1X, 10, 13.0 );				//Measure SPU1 with SPU2, will verify CBIT 54 Should measure 0.1V
	groupgetresults( LBC_results, NUM_SITES );
	bc.LBC_LogResultsAll( 1.000,	"xKK7A_and_xK54",	0.095,		0.105,	"V",	LBC_results, bc.LBCStatus );
	sp100set( VBB_VREG_SPU_GP, SP_OFF, 0.0, SP_30V, SP_100MA );

//if(0)
//{
//	sp100set( VBB1_SPU_GP, SP_FV, 0.0, SP_30V, SP_100MA ); 
//	sp100set( VBB1_SPU_GP, SP_OFF, 0.0, SP_30V, SP_100MA ); 
//	sp100set( VBB_VREG_SPU_GP, SP_OFF, 0.0, SP_30V, SP_100MA );
//}

	cbitopen(CBIT_54_Connect_SPU_to_VBB);
	cbitclose(CBIT_51_Connect_SPU_to_VBB2_and_SPU_to_LSS2_and_APU_to_OUTA);
	lwait(5 MSEC);
	sp100set( CX_LSS_VBB2_OUTX_SPU_GP, SP_FI, 0.0, SP_30V, SP_100MA );
	sp100mv	( CX_LSS_VBB2_OUTX_SPU_GP , SP_MV_1X, SP_MI_1X, 10, 13.0 );	//Measure SPU1 with SPU3, will verify CBIT51 Should measure 0.1V	
	groupgetresults( LBC_results, NUM_SITES );
	bc.LBC_LogResultsAll( 1.001,	"xKK7A_and_xK51A",	0.095,		0.105,	"V",	LBC_results, bc.LBCStatus );
	sp100set( CX_LSS_VBB2_OUTX_SPU_GP, SP_OFF, 0.0, SP_30V, SP_100MA );

	apu12set( SENP_OUTC_APU12_GP, APU12_FI, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	apu12mv( VBB2_NFLT_FG_APU23_GP, 10, 13.0);							//Measure SPU1 with APU23, will verify CBIT52 Should measure 0.1V
	groupgetresults( LBC_results, NUM_SITES );
	bc.LBC_LogResultsAll( 1.002,	"xKK7A_and_xK52",	0.095,		0.105,	"V",	LBC_results, bc.LBCStatus );
	apu12set( SENP_OUTC_APU12_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	
	qmsset( QMSB_GP, QMS_0p5V, QMS_10KHZ );
	qmsmv( QMSB_GP, QMS_PREC, 10, 13.0 );									//Measure SPU1 with QMS2, will verify CBIT53 Should measure 0.1V	
	groupgetresults( LBC_results, NUM_SITES );
	bc.LBC_LogResultsAll( 1.003,	"xKK7A_and_xK53A",	0.095,		0.105,	"V",	LBC_results, bc.LBCStatus );
	qmsset( QMSB_GP, QMS_OFF, QMS_10KHZ );

	hcmuxon( MPUH_HCM12_GP, HCMxA_Relay, HCMUX_RESET_ON, HCMUX_WAIT_OFF );	//Measure SPU1 with the MPU through HCMA
	mpuset( MPU_GP, MPU_FI_HI_CHAN, MPU_10V_4MA, 0.0, dUpperClamp, dLowerClamp );
	mpumv( MPU_GP, 16, 10.0 );
	groupgetresults( LBC_results, NUM_SITES );
	bc.LBC_LogResultsAll( 1.004,	"xKK7A_and_MPUxA",	0.095,		0.105,	"V",	LBC_results, bc.LBCStatus );
	mpuset( MPU_GP, MPU_OFF, MPU_10V_4MA, 0.0, dUpperClamp, dLowerClamp );
	hcmuxoff( MPUH_HCM12_GP, HCMxA_Relay, HCMUX_WAIT_OFF );

	hcmuxon( MPUH_HCM12_GP, HCMxC_Relay, HCMUX_RESET_ON, HCMUX_WAIT_OFF );	//Measure SPU1 with the MPU through HCMC
	mpuset( MPU_GP, MPU_FI_HI_CHAN, MPU_10V_4MA, 0.0, dUpperClamp, dLowerClamp );
	mpumv( MPU_GP, 16, 10.0 );
	groupgetresults( LBC_results, NUM_SITES );
	bc.LBC_LogResultsAll( 1.005,	"xKK7A_and_MPUxC",	0.095,		0.105,	"V",	LBC_results, bc.LBCStatus );
	mpuset( MPU_GP, MPU_OFF, MPU_10V_4MA, 0.0, dUpperClamp, dLowerClamp );
	hcmuxoff( MPUH_HCM12_GP, HCMxC_Relay, HCMUX_WAIT_OFF );

	cbitopen(	CBIT_52_Connect_APU_to_VBB2_and_QMS_to_LSS2_and_APU_to_OUTB,
				CBIT_53_Connect_QMS_to_VBB2_and_APU_to_OUTC,
				CBIT_54_Connect_SPU_to_VBB);

	sp100set( VBB1_SPU_GP, SP_FV, 0.0, SP_10V, SP_20MA );
	cbitclose(	CBIT_36_Connect_VBB1_to_22uF_Cap_Disconnect_VBB1_From_VBB2 ); //Disconnect VBB1 from VBB2
	
	sp100set( CX_LSS_VBB2_OUTX_SPU_GP, SP_FI, 0.1, SP_30V, SP_100MA ); //Set SPU3 to 0.1mA to check xR2
	lwait	( 5 MSEC );
	sp100mv	( CX_LSS_VBB2_OUTX_SPU_GP , SP_MV_1X, SP_MI_1X, 10, 13.0 );	//Measure xR2, V = 0.1mA * 10KOhms = 1V
	groupgetresults( LBC_results, NUM_SITES );
	bc.LBC_LogResultsAll( 3.001,	"xK51A_xK36_and_xR2",	0.095,		0.105,	"V",	LBC_results, bc.LBCStatus );
	sp100set( CX_LSS_VBB2_OUTX_SPU_GP, SP_OFF, 0.0, SP_30V, SP_100MA );	

	cbitopen(	CBIT_51_Connect_SPU_to_VBB2_and_SPU_to_LSS2_and_APU_to_OUTA,
				CBIT_36_Connect_VBB1_to_22uF_Cap_Disconnect_VBB1_From_VBB2 ); //Reconnect VBB1 to VBB2				

	lwait( 5 MSEC ); //Give the caps enough time to discharged
	cbitclose(	CBIT_36_Connect_VBB1_to_22uF_Cap_Disconnect_VBB1_From_VBB2 ); //Connect the 22uF cap to the two 0.1uF caps
	sp100set( VBB1_SPU_GP, SP_FI, 0.01, SP_10V, SP_20UA );
	sp100mv( VBB1_SPU_GP, SP_MV_1X, SP_MI_1X, 500, 13 ); //measure the cap as it charges
	
	namearray( "VBB_Caps_1_To_3", NAMEARRAY_SP100_VADC, VBB1_SPU_GP, 1 );
	sp100set( VBB1_SPU_GP, SP_FV, 0.0, SP_10V, SP_20MA );
	lwait( 5 MSEC );
	sp100set(	VBB1_SPU_GP, SP_OFF, 0, SP_10V, SP_20MA ); //Turn off SPU1
	cbitopen(	CBIT_36_Connect_VBB1_to_22uF_Cap_Disconnect_VBB1_From_VBB2 );  //Disconnect the 20uF cap from VBB
	gpropenk(	GPK7_Connect_SPU_to_VBB1 );	//disconnect SPU1 from VBB

	average( "VBB_Caps_1_To_3", 100, 100 );
	groupgetresults( V1, NUM_SITES );
	average( "VBB_Caps_1_To_3", 400, 400 );
	groupgetresults( V2, NUM_SITES );

	FOR_EACH_SITE( bc.site )
		LBC_results[bc.site].value = (0.01e-3 * (((400-100) * 13e-6)/(V2[bc.site].value - V1[bc.site].value)))*1e6;

	bc.LBC_LogResultsAll( 2.000, "xC1_xC2_and_xC3", 19.0 , 25, "uF", LBC_results, bc.LBCStatus); // all of the caps should be collectively 22.2uF


	//LSS Relays connected to LSS
	cbitclose(	CBIT_5_SPU_to_LSS1, 								
				CBIT_51_Connect_SPU_to_VBB2_and_SPU_to_LSS2_and_APU_to_OUTA,
				CBIT_52_Connect_APU_to_VBB2_and_QMS_to_LSS2_and_APU_to_OUTB );
	cbitopen(	CBIT_0_LSS1_and_LSS2_FTG ); // By default LSS is connected to GND

	cbitclose(	CBIT_37_Disconnect_LSS1_from_LSS_2 );
	
	sp100set( CX_LSS_VBB2_OUTX_SPU_GP, SP_FI, 0.1, SP_30V, SP_100MA ); //Set SPU3 to 0.1mA to check xR3
	lwait	( 5 MSEC );
	sp100mv	( CX_LSS_VBB2_OUTX_SPU_GP , SP_MV_1X, SP_MI_1X, 10, 13.0 );	//Measure xR3, V = 0.1mA * 10KOhms = 1V
	groupgetresults( LBC_results, NUM_SITES );
	bc.LBC_LogResultsAll( 3.002,	"xK5_xK37_and_xR3",	0.095,		0.105,	"V",	LBC_results, bc.LBCStatus );
	sp100set( CX_LSS_VBB2_OUTX_SPU_GP, SP_OFF, 0.0, SP_30V, SP_100MA );		

	sp100set( VBB_VREG_SPU_GP, SP_FI, 0.1, SP_30V, SP_100MA ); //Set SPU3 to 0.1mA to check xR3
	lwait	( 5 MSEC );
	sp100mv	( VBB_VREG_SPU_GP , SP_MV_1X, SP_MI_1X, 10, 13.0 );	//Measure xR4, V = 0.1mA * 10KOhms = 1V
	groupgetresults( LBC_results, NUM_SITES );
	bc.LBC_LogResultsAll( 3.003,	"xK51B_xK37_and_xR4",	0.095,		0.105,	"V",	LBC_results, bc.LBCStatus );
	sp100set( VBB_VREG_SPU_GP, SP_OFF, 0.0, SP_30V, SP_100MA );		

	cbitopen(	CBIT_37_Disconnect_LSS1_from_LSS_2 );

	sp100set( VBB_VREG_SPU_GP, SP_FV, 0.1, SP_30V, SP_100MA ); //Set SPU2 to 100mV will verify that CBIT 51 is closed
	lwait	( 1 MSEC );
	sp100set( CX_LSS_VBB2_OUTX_SPU_GP, SP_FI, 0.0, SP_30V, SP_100MA );
	sp100mv	( CX_LSS_VBB2_OUTX_SPU_GP , SP_MV_1X, SP_MI_1X, 10, 13.0 );	//Measure SPU2 with SPU3, will verify CBIT5 Should measure 0.1V	
	groupgetresults( LBC_results, NUM_SITES );
	bc.LBC_LogResultsAll( 1.006,	"xK51B_and_xK5",	0.095,		0.105,	"V",	LBC_results, bc.LBCStatus );
	sp100set( CX_LSS_VBB2_OUTX_SPU_GP, SP_OFF, 0.0, SP_30V, SP_100MA );

	qmsset( QMSB_GP, QMS_0p5V, QMS_10KHZ );
	qmsmv( QMSB_GP, QMS_PREC, 10, 13.0 );									//Measure SPU2 with QMSx, will verify CBIT53 Should measure 0.1V	
	groupgetresults( LBC_results, NUM_SITES );
	bc.LBC_LogResultsAll( 1.007,	"xK51_and_xK52B",	0.095,		0.105,	"V",	LBC_results, bc.LBCStatus );
	qmsset( QMSB_GP, QMS_OFF, QMS_10KHZ );

	hcmuxon( MPUH_HCM12_GP, HCMxB_Relay, HCMUX_RESET_ON, HCMUX_WAIT_OFF );	//Measure SPU2 with the MPU through HCMB
	mpuset( MPU_GP, MPU_FI_HI_CHAN, MPU_10V_4MA, 0.0, dUpperClamp, dLowerClamp );
	mpumv( MPU_GP, 16, 10.0 );
	groupgetresults( LBC_results, NUM_SITES );
	bc.LBC_LogResultsAll( 1.008,	"xK51_and_MPUxB",	0.095,		0.105,	"V",	LBC_results, bc.LBCStatus );
	mpuset( MPU_GP, MPU_OFF, MPU_10V_4MA, 0.0, dUpperClamp, dLowerClamp );
	hcmuxoff( MPUH_HCM12_GP, HCMxA_Relay, HCMUX_WAIT_OFF );

	hcmuxon( MPUH_HCM12_GP, HCMxD_Relay, HCMUX_RESET_ON, HCMUX_WAIT_OFF );	//Measure SPU2 with the MPU through HCMD
	mpuset( MPU_GP, MPU_FI_HI_CHAN, MPU_10V_4MA, 0.0, dUpperClamp, dLowerClamp );
	mpumv( MPU_GP, 16, 10.0 );
	groupgetresults( LBC_results, NUM_SITES );
	bc.LBC_LogResultsAll( 1.009,	"xK51_and_MPUxD",	0.095,		0.105,	"V",	LBC_results, bc.LBCStatus );
	mpuset( MPU_GP, MPU_OFF, MPU_10V_4MA, 0.0, dUpperClamp, dLowerClamp );
	hcmuxoff( MPUH_HCM12_GP, HCMxC_Relay, HCMUX_WAIT_OFF );

	cbitopen(	CBIT_5_SPU_to_LSS1, 								
				CBIT_51_Connect_SPU_to_VBB2_and_SPU_to_LSS2_and_APU_to_OUTA,
				CBIT_52_Connect_APU_to_VBB2_and_QMS_to_LSS2_and_APU_to_OUTB );
	cbitclose(	CBIT_0_LSS1_and_LSS2_FTG ); // By default LSS is connected to GND

	//CX Relayx
	cbitclose(	CBIT_34_Connect_APUs_to_CA_CB_and_CC ); //going to measure the resistors first

	apu12set( CA_APU17_GP, APU12_FI, 0.1, APU12_10V, APU12_10MA, APU12_PIN_TO_VI ); //Set APU17 to 0.1mA to check xR5
	lwait	( 1 MSEC );
	apu12mv( CA_APU17_GP, 10, 13.0); //Measure xR5, V = 0.1mA * 10KOhms = 1V
	groupgetresults( LBC_results, NUM_SITES );
	bc.LBC_LogResultsAll( 3.004,	"xK34A_and_xR5",	0.095,		0.105,	"V",	LBC_results, bc.LBCStatus );
	apu12set( CA_APU17_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );

	apu12set( CB_APU18_GP, APU12_FI, 0.1, APU12_10V, APU12_10MA, APU12_PIN_TO_VI ); //Set APU18 to 0.1mA to check xR6
	lwait	( 1 MSEC );
	apu12mv( CB_APU18_GP, 10, 13.0); //Measure xR6, V = 0.1mA * 10KOhms = 1V
	groupgetresults( LBC_results, NUM_SITES );
	bc.LBC_LogResultsAll( 3.005,	"xK34B_and_xR6",	0.095,		0.105,	"V",	LBC_results, bc.LBCStatus );
	apu12set( CB_APU18_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );

	apu12set( CC_UNCONNECT_APU19_GP, APU12_FI, 0.1, APU12_10V, APU12_10MA, APU12_PIN_TO_VI ); //Set APU19 to 0.1mA to check xR7
	lwait	( 1 MSEC );
	apu12mv( CC_UNCONNECT_APU19_GP, 10, 13.0); //Measure xR7, V = 0.1mA * 10KOhms = 1V
	groupgetresults( LBC_results, NUM_SITES );
	bc.LBC_LogResultsAll( 3.006,	"xK34C_and_xR7",	0.095,		0.105,	"V",	LBC_results, bc.LBCStatus );
	apu12set( CC_UNCONNECT_APU19_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );

	cbitclose(	CBIT_9_SPU_to_CA,
				CBIT_10_SPU_to_CB,
				CBIT_11_SPU_to_CC );
				

	sp100set( CX_LSS_VBB2_OUTX_SPU_GP, SP_FV, 0.1, SP_30V, SP_100MA ); //Set SPU3 to 100mV will verify that CBIT 9, 10, and 11 are closed
	apu12set( CA_APU17_GP, APU12_FI, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	lwait	( 5 MSEC );
	apu12mv( CA_APU17_GP, 10, 13.0);
	groupgetresults( LBC_results, NUM_SITES );
	bc.LBC_LogResultsAll( 1.010,	"xK34A_and_xK9",	0.095,		0.105,	"V",	LBC_results, bc.LBCStatus );
	apu12set( CA_APU17_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );	

	apu12set( CB_APU18_GP, APU12_FI, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	lwait( 1 MSEC );
	apu12mv( CB_APU18_GP, 10, 13.0);
	groupgetresults( LBC_results, NUM_SITES );
	bc.LBC_LogResultsAll( 1.011,	"xK34B_and_xK10",	0.095,		0.105,	"V",	LBC_results, bc.LBCStatus );
	apu12set( CB_APU18_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );	

	apu12set( CC_UNCONNECT_APU19_GP, APU12_FI, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	lwait( 1 MSEC );
	apu12mv( CC_UNCONNECT_APU19_GP, 10, 13.0);
	groupgetresults( LBC_results, NUM_SITES );
	bc.LBC_LogResultsAll( 1.012,	"xK34C_and_xK11",	0.095,		0.105,	"V",	LBC_results, bc.LBCStatus );
	apu12set( CC_UNCONNECT_APU19_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );

	sp100set( CX_LSS_VBB2_OUTX_SPU_GP, SP_OFF, 0.0, SP_30V, SP_100MA ); //turn off the SPU
	lwait( 1 MSEC );
	cbitopen(	CBIT_34_Connect_APUs_to_CA_CB_and_CC );

	apu12set( CA_APU17_GP, APU12_FV, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI ); //Discharge the caps
	apu12set( CB_APU18_GP, APU12_FV, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	apu12set( CC_UNCONNECT_APU19_GP, APU12_FV, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	lwait ( 5 MSEC );

	apu12set( CA_APU17_GP, APU12_FI, 0.01, APU12_10V, APU12_10MA, APU12_PIN_TO_VI ); //Provide current to the cap
	apu12mv( CA_APU17_GP, 500, 13.0);
	namearray( "CA_CAP", NAMEARRAY_SP100_VADC, CA_APU17_GP, 1 );
	apu12set( CA_APU17_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	lwait( 3 MSEC );

	average( "CA_CAP", 100, 100 );
	groupgetresults( V1, NUM_SITES );
	average( "CA_CAP", 400, 400 );
	groupgetresults( V2, NUM_SITES );

	FOR_EACH_SITE( bc.site )
		LBC_results[bc.site].value = (0.01e-3 * (((400-100) * 13e-6)/(V2[bc.site].value - V1[bc.site].value)))*1e6;

	bc.LBC_LogResultsAll( 2.001, "xC4", 0.19 , 0.25, "uF", LBC_results, bc.LBCStatus); // the cap should be about 0.22uF
	
	apu12set( CB_APU18_GP, APU12_FI, 0.01, APU12_10V, APU12_10MA, APU12_PIN_TO_VI ); //Provide current to the cap
	apu12mv( CB_APU18_GP, 500, 13.0);
	namearray( "CB_CAP", NAMEARRAY_SP100_VADC, CB_APU18_GP, 1 );
	apu12set( CB_APU18_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	lwait( 3 MSEC );

	average( "CB_CAP", 100, 100 );
	groupgetresults( V1, NUM_SITES );
	average( "CB_CAP", 400, 400 );
	groupgetresults( V2, NUM_SITES );

	FOR_EACH_SITE( bc.site )
		LBC_results[bc.site].value = (0.01e-3 * (((400-100) * 13e-6)/(V2[bc.site].value - V1[bc.site].value)))*1e6;

	bc.LBC_LogResultsAll( 2.002, "xC5", 0.19 , 0.25, "uF", LBC_results, bc.LBCStatus); // the cap should be about 0.22uF

	apu12set( CC_UNCONNECT_APU19_GP, APU12_FI, 0.01, APU12_10V, APU12_10MA, APU12_PIN_TO_VI ); //Provide current to the cap
	apu12mv( CC_UNCONNECT_APU19_GP, 500, 13.0);
	namearray( "CC_CAP", NAMEARRAY_SP100_VADC, CC_UNCONNECT_APU19_GP, 1 );
	apu12set( CC_UNCONNECT_APU19_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	lwait( 3 MSEC );

	average( "CC_CAP", 100, 100 );
	groupgetresults( V1, NUM_SITES );
	average( "CC_CAP", 400, 400 );
	groupgetresults( V2, NUM_SITES );

	FOR_EACH_SITE( bc.site )
		LBC_results[bc.site].value = (0.01e-3 * (((400-100) * 13e-6)/(V2[bc.site].value - V1[bc.site].value)))*1e6;

	bc.LBC_LogResultsAll( 2.003, "xC6", 0.19 , 0.25, "uF", LBC_results, bc.LBCStatus); // the cap should be about 0.22uF

	cbitopen(	CBIT_9_SPU_to_CA,
				CBIT_10_SPU_to_CB,
				CBIT_11_SPU_to_CC );

	//MTXI0 = Input Matrix 0,4,8,12
	//MTXO2	= Output Matrix 2,6,10,14

	//MTXI2 = Input Matrix 2,6,10,14
	//MTXO3	= Output Matrix 3,7,11,15

	maton(MTXI0_GP, MTXO2_GP, TRUE);
	maton(MTXI2_GP, MTXO3_GP, TRUE);

	sp100set( SA_SPUA_GP, SP_FI, 0.1, SP_30V, SP_100MA ); //Set SPU0 to 0.1mA to check xR6
	lwait	( 5 MSEC );
	sp100mv	( SA_SPUA_GP , SP_MV_1X, SP_MI_1X, 10, 13.0 );	//Measure xR6, V = 0.1mA * 10KOhms = 1V
	groupgetresults( LBC_results, NUM_SITES );
	bc.LBC_LogResultsAll( 1.013,	"MTX_Test_and_xR6",	0.095,		0.105,	"V",	LBC_results, bc.LBCStatus );
	sp100set( SA_SPUA_GP, SP_OFF, 0.0, SP_30V, SP_100MA );		

	sp100set( VBB_VREG_SPU_GP, SP_FI, 0.1, SP_30V, SP_100MA ); //Set SPU2 to 0.1mA to check xR7
	lwait	( 5 MSEC );
	sp100mv	( VBB_VREG_SPU_GP , SP_MV_1X, SP_MI_1X, 10, 13.0 );	//Measure xR7, V = 0.1mA * 10KOhms = 1V
	groupgetresults( LBC_results, NUM_SITES );
	bc.LBC_LogResultsAll( 1.014,	"MTX_Test_and_xR7",	0.095,		0.105,	"V",	LBC_results, bc.LBCStatus );
	sp100set( VBB_VREG_SPU_GP, SP_OFF, 0.0, SP_30V, SP_100MA );	

	matoff(MTXI0_GP, MTXO2_GP, TRUE);
	matoff(MTXI2_GP, MTXO3_GP, TRUE);

	// VREF

	cbitclose(	CBIT_27_Connect_VREF_and_VREG_to_DPINs );
	dpinviset( "VREF", DPIN_FV, 0.1, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );

	apu12set( VREF_APU0_GP, APU12_FI, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI ); // Set the current to 0mA to measure the voltage from the DPIN
	lwait( 1 MSEC );
	apu12mv( VREF_APU0_GP, 10, 13.0);
	groupgetresults( LBC_results, NUM_SITES );
	bc.LBC_LogResultsAll( 1.015,	"1K27A",	0.095,		0.105,	"V",	LBC_results, bc.LBCStatus );
	apu12set( VREF_APU0_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	dpinviset( "VREF", DPIN_OFF, 0.0, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );
	cbitopen(	CBIT_27_Connect_VREF_and_VREG_to_DPINs );

	apu12set( VREF_APU0_GP, APU12_FI, 0.1, APU12_10V, APU12_10MA, APU12_PIN_TO_VI ); //Set APU0 to 0.1mA to check xR8
	lwait	( 5 MSEC );
	apu12mv( VREF_APU0_GP, 10, 13.0); //Measure xR8, V = 0.1mA * 10KOhms = 1V
	groupgetresults( LBC_results, NUM_SITES );
	bc.LBC_LogResultsAll( 3.007,	"xR8",	0.095,		0.105,	"V",	LBC_results, bc.LBCStatus );
	apu12set( VREF_APU0_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );

	cbitclose(	CBIT_49_Connect_VREF_and_VREG_to_GND );
	apu12set( CA_APU17_GP, APU12_FV, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI ); //Discharge the caps
	lwait( 5 MSEC );

	apu12set( VREF_APU0_GP, APU12_FI, 0.01, APU12_10V, APU12_10MA, APU12_PIN_TO_VI ); //Provide current to the cap
	apu12mv( VREF_APU0_GP, 500, 13.0);
	namearray( "VREF_CAPS", NAMEARRAY_SP100_VADC, VREF_APU0_GP, 1 );
	apu12set( VREF_APU0_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	lwait( 3 MSEC );
	cbitopen(	CBIT_49_Connect_VREF_and_VREG_to_GND );

	average( "VREF_CAPS", 100, 100 );
	groupgetresults( V1, NUM_SITES );
	average( "VREF_CAPS", 400, 400 );
	groupgetresults( V2, NUM_SITES );

	FOR_EACH_SITE( bc.site )
		LBC_results[bc.site].value = (0.01e-3 * (((400-100) * 13e-6)/(V2[bc.site].value - V1[bc.site].value)))*1e6;

	bc.LBC_LogResultsAll( 2.004, "xK49_xC47_and_xC7", 2.15 , 2.33, "uF", LBC_results, bc.LBCStatus); // the cap should be about 2.23uF

	// VREG

	cbitclose(	CBIT_27_Connect_VREF_and_VREG_to_DPINs,
				CBIT_35_Connect_SPU_to_VREG );
	dpinviset( "VREG", DPIN_FV, 0.1, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );

	apu12set( VREG_APU1_GP, APU12_FI, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	lwait( 1 MSEC );
	apu12mv( VREG_APU1_GP, 10, 13.0);
	groupgetresults( LBC_results, NUM_SITES );
	bc.LBC_LogResultsAll( 1.016,	"xk27B",	0.095,		0.105,	"V",	LBC_results, bc.LBCStatus );
	apu12set( VREG_APU1_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );	

	sp100set( VBB_VREG_SPU_GP, SP_FI, 0.0, SP_30V, SP_100MA );
	sp100mv	( VBB_VREG_SPU_GP , SP_MV_1X, SP_MI_1X, 10, 13.0 );	//Measure DPIN with SPU2, will verify CBIT5 Should measure 0.1V	
	groupgetresults( LBC_results, NUM_SITES );
	bc.LBC_LogResultsAll( 1.017,	"xK35_and_xK27",	0.095,		0.105,	"V",	LBC_results, bc.LBCStatus );
	sp100set( VBB_VREG_SPU_GP, SP_OFF, 0.0, SP_30V, SP_100MA );

	dpinviset( "VREG", DPIN_OFF, 0.0, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );

	cbitopen(	CBIT_27_Connect_VREF_and_VREG_to_DPINs,
				CBIT_35_Connect_SPU_to_VREG );

	apu12set( VREG_APU1_GP, APU12_FI, 0.1, APU12_10V, APU12_10MA, APU12_PIN_TO_VI ); //Set APU0 to 0.1mA to check xR9
	lwait( 1 MSEC );
	apu12mv( VREG_APU1_GP, 10, 13.0);	//Measure xR9, V = 0.1mA * 10KOhms = 1V
	groupgetresults( LBC_results, NUM_SITES );
	bc.LBC_LogResultsAll( 3.008,	"xR9",	0.095,		0.105,	"V",	LBC_results, bc.LBCStatus );
	apu12set( VREG_APU1_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );	

	cbitclose(	CBIT_49_Connect_VREF_and_VREG_to_GND );
	apu12set( CA_APU17_GP, APU12_FV, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI ); //Discharge the caps
	lwait( 5 MSEC );

	apu12set( VREG_APU1_GP, APU12_FI, 0.01, APU12_10V, APU12_10MA, APU12_PIN_TO_VI ); //Provide current to the cap
	apu12mv( VREG_APU1_GP, 500, 13.0);
	namearray( "VREG_CAPS", NAMEARRAY_SP100_VADC, VREG_APU1_GP, 1 );
	apu12set( VREG_APU1_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	lwait( 3 MSEC );
	cbitopen(	CBIT_49_Connect_VREF_and_VREG_to_GND );

	average( "VREG_CAPS", 100, 100 );
	groupgetresults( V1, NUM_SITES );
	average( "VREG_CAPS", 400, 400 );
	groupgetresults( V2, NUM_SITES );

	FOR_EACH_SITE( bc.site )
		LBC_results[bc.site].value = (0.01e-3 * (((400-100) * 13e-6)/(V2[bc.site].value - V1[bc.site].value)))*1e6;

	bc.LBC_LogResultsAll( 2.005, "xC8_xK49B_and_xC31", 2.15 , 2.33, "uF", LBC_results, bc.LBCStatus); // the cap should be about 2.23uF

	//Page 2
	//xNCX

	cbitclose(	CBIT_24_Connect_QMS_to_NC2, 
				CBIT_22_Connect_QMS_to_NC1 );
	//xNC2
	apu12set( NC2_APU8_GP, APU12_FI, 0.1, APU12_10V, APU12_10MA, APU12_PIN_TO_VI ); //Set the current going into xNC2 to be 0.1mA
	lwait( 1 MSEC );
	apu12mv( NC2_APU8_GP, 500, 13.0);
	groupgetresults( LBC_results, NUM_SITES );
	bc.LBC_LogResultsAll( 3.009,	"xR16_xK23",	0.95,		1.05,	"V",	LBC_results, bc.LBCStatus ); //Should be about 1V, V = 0.1mA * 10KOhms

	qmsset( QMSB_GP, QMS_0p5V, QMS_10KHZ );
	qmsmv( QMSB_GP, QMS_PREC, 10, 13.0 );									//Measure APU8 with QMS2, will verify CBIT24 Should measure about 1V
	groupgetresults( LBC_results, NUM_SITES );
	bc.LBC_LogResultsAll( 1.018,	"xK24_and_APU",	0.95,		1.05,	"V",	LBC_results, bc.LBCStatus );
	qmsset( QMSB_GP, QMS_OFF, QMS_10KHZ );

	apu12set( NC2_APU8_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );	

	cbitopen(	CBIT_24_Connect_QMS_to_NC2 );
	cbitclose(	CBIT_20_Connect_QMS_to_NC0 );

	//xNC1
	apu12set( NC1_APU7_GP, APU12_FI, 0.1, APU12_10V, APU12_10MA, APU12_PIN_TO_VI ); //Set the current going into xNC1 to be 0.1mA
	lwait( 1 MSEC );
	apu12mv( NC1_APU7_GP, 500, 13.0);
	groupgetresults( LBC_results, NUM_SITES );
	bc.LBC_LogResultsAll( 3.010,	"xR17_xK21",	0.95,		1.05,	"V",	LBC_results, bc.LBCStatus ); //Should be about 1V, V = 0.1mA * 10KOhms

	qmsset( QMSA_GP, QMS_0p5V, QMS_10KHZ );
	qmsmv( QMSA_GP, QMS_PREC, 10, 13.0 );									//Measure APU9 with QMSA, will verify CBIT22 Should measure about 1V
	groupgetresults( LBC_results, NUM_SITES );
	bc.LBC_LogResultsAll( 1.019,	"xK22",	0.95,		1.05,	"V",	LBC_results, bc.LBCStatus );
	qmsset( QMSA_GP, QMS_OFF, QMS_10KHZ );

	apu12set( NC1_APU7_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );	

	//xNC0
	apu12set( NC0_APU6_GP, APU12_FI, 0.1, APU12_10V, APU12_10MA, APU12_PIN_TO_VI ); //Set the voltage going into xNC1 to be 0.1mA
	lwait( 1 MSEC );
	apu12mv( NC0_APU6_GP, 500, 13.0);
	groupgetresults( LBC_results, NUM_SITES );
	bc.LBC_LogResultsAll( 3.011,	"xR17_xK19",	0.95,		1.05,	"V",	LBC_results, bc.LBCStatus ); //Should be about 1V, V = 0.1mA * 10KOhms

	qmsset( QMSB_GP, QMS_0p5V, QMS_10KHZ );
	qmsmv( QMSB_GP, QMS_PREC, 10, 13.0 );									//Measure APU9 with QMSA, will verify CBIT22 Should measure about 1V
	groupgetresults( LBC_results, NUM_SITES );
	bc.LBC_LogResultsAll( 1.020,	"xK20",	0.95,		1.05,	"V",	LBC_results, bc.LBCStatus );
	qmsset( QMSB_GP, QMS_OFF, QMS_10KHZ );

	apu12set( NC0_APU6_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );

	cbitopen(	CBIT_22_Connect_QMS_to_NC1, 
				CBIT_20_Connect_QMS_to_NC0 );

	//SENN SENP
	cbitclose(	CBIT_62_Connect_APU_to_SENN_and_APU_to_SENP, 
				CBIT_12_Disconnect_SENP_and_SENN_from_DPINs_and_connect_to_other_resources );

	//SENN
	apu12set( SENN_APU13_GP, APU12_FI, 0.1, APU12_10V, APU12_10MA, APU12_PIN_TO_VI ); //Set the current going into SENN, should be 0.1mA
	lwait( 1 MSEC );
	apu12mv( SENN_APU13_GP, 500, 13.0);
	groupgetresults( LBC_results, NUM_SITES );
	bc.LBC_LogResultsAll( 3.011,	"xK62B_xK12B_and_xR20",	0.95,		1.05,	"V",	LBC_results, bc.LBCStatus ); //Should be about 1V, V = 0.1mA * 10KOhms
	apu12set( SENN_APU13_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );

	//SENP	
	apu12set( SENP_OUTC_APU12_GP, APU12_FI, 0.1, APU12_10V, APU12_10MA, APU12_PIN_TO_VI ); //Set the current going into SENN, should be 0.1mA
	lwait( 1 MSEC );
	apu12mv( SENP_OUTC_APU12_GP, 500, 13.0);
	groupgetresults( LBC_results, NUM_SITES );
	bc.LBC_LogResultsAll( 3.012,	"xK62A_xK12A_and_1R19",	0.95,		1.05,	"V",	LBC_results, bc.LBCStatus ); //Should be about 1V, V = 0.1mA * 10KOhms
	apu12set( SENP_OUTC_APU12_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );

	maton(MTXI0_GP, MTXO2_GP, TRUE);
	maton(MTXI2_GP, MTXO1_GP, TRUE);

	sp100set( SA_SPUA_GP, SP_FI, 0.1, SP_30V, SP_100MA ); //Set SPU0 to 0.1mA to check xR19
	lwait	( 5 MSEC );
	sp100mv	( SA_SPUA_GP , SP_MV_1X, SP_MI_1X, 10, 13.0 );	//Measure xR7, V = 0.1mA * 10KOhms = 1V
	groupgetresults( LBC_results, NUM_SITES );
	bc.LBC_LogResultsAll( 1.021,	"MTX_Test_and_xR7",	0.095,		0.105,	"V",	LBC_results, bc.LBCStatus );
	sp100set( SA_SPUA_GP, SP_OFF, 0.0, SP_30V, SP_100MA );	

	sp100set( VBB_VREG_SPU_GP, SP_FI, 0.1, SP_30V, SP_100MA ); //Set SPU2 to 0.1mA to check xR20
	lwait	( 5 MSEC );
	sp100mv	( VBB_VREG_SPU_GP , SP_MV_1X, SP_MI_1X, 10, 13.0 );	//Measure xR19, V = 0.1mA * 10KOhms = 1V
	groupgetresults( LBC_results, NUM_SITES );
	bc.LBC_LogResultsAll( 1.022,	"MTX_Test_and_xR6",	0.095,		0.105,	"V",	LBC_results, bc.LBCStatus );
	sp100set( VBB_VREG_SPU_GP, SP_OFF, 0.0, SP_30V, SP_100MA );		

	matoff(MTXI0_GP, MTXO0_GP, TRUE);
	matoff(MTXI2_GP, MTXO1_GP, TRUE);

	cbitclose(	CBIT_33_Connect_a_100Ohm_resistor_between_SENP_and_SENN, 
				CBIT_7_GND_to_SENN_Need_to_close_CBIT_12_as_Well );
	cbitopen(	CBIT_12_Disconnect_SENP_and_SENN_from_DPINs_and_connect_to_other_resources );

	apu12set( SENP_OUTC_APU12_GP, APU12_FI, 1.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI ); //Send 1mA of current into 1R30
	lwait( 1 MSEC );
	apu12mv( SENP_OUTC_APU12_GP, 500, 13.0);
	groupgetresults( LBC_results, NUM_SITES );
	bc.LBC_LogResultsAll( 3.013,	"xK62A_xR30_xK33_and_xK7",	0.095,		0.105,	"V",	LBC_results, bc.LBCStatus ); //Should be about 0.1V, V = 1.0mA * 100 Ohms
	apu12set( SENP_OUTC_APU12_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	lwait( 1 MSEC );

	cbitopen(	CBIT_62_Connect_APU_to_SENN_and_APU_to_SENP );
	cbitclose(	CBIT_48_Connect_APU_To_OP_AMP_Loop_And_connect_SPU_to_OUTA, 
				CBIT_28_Disconnect_OP_AMP_Loop_and_connect_to_SENP_and_SENN );

	apu12set( LSCOMPIN_APU20_GP, APU12_FI, 1.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI ); //Send 1mA of current into 1R30 and 1R24
	lwait( 1 MSEC );
	apu12mv( LSCOMPIN_APU20_GP, 500, 13.0);
	groupgetresults( LBC_results, NUM_SITES );
	bc.LBC_LogResultsAll( 3.014,	"xK48A_xK28B_xR24_xK33_and_xR30",	0.195,		0.205,	"V",	LBC_results, bc.LBCStatus ); //Should be about 0.2V, V = 1.0mA * 200 Ohms
	apu12set( LSCOMPIN_APU20_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	lwait( 1 MSEC );	

	cbitopen(	CBIT_48_Connect_APU_To_OP_AMP_Loop_And_connect_SPU_to_OUTA, 
				CBIT_28_Disconnect_OP_AMP_Loop_and_connect_to_SENP_and_SENN );

	cbitclose(	CBIT_19_Connect_NC0BUF_to_NC0_and_Disconnect_APU_and_Connect_QMS_to_nFLT_if_CBIT_16_is_on,
				CBIT_28_Disconnect_OP_AMP_Loop_and_connect_to_SENP_and_SENN,
				CBIT_56_Connect_APU_to_lower_input_of_OP_AMP_loop,
				CBIT_55_Connect_QMS_to_OP_AMP_Loop );

	apu12set( SENP_OUTC_APU12_GP, APU12_FV, 0.01, APU12_10V, APU12_10MA, APU12_PIN_TO_VI ); //Send 10mV into the op amp circuit, DO NOT PAUSE HERE!
	qmsset( QMSA_GP, QMS_0p5V, QMS_10KHZ );
	qmsmv( QMSA_GP, QMS_PREC, 10, 13.0 );									//Measure APU with QMSA, will verify CBITS 19, 28, 55 and 56 are working
	groupgetresults( LBC_results, NUM_SITES );
	bc.LBC_LogResultsAll( 1.023,	"xK24_and_APU",	0.2,		1.00,	"V",	LBC_results, bc.LBCStatus ); //Need to verify with simulation but I believe the voltage will run away here. make sure not to leave the output on
	qmsset( QMSB_GP, QMS_OFF, QMS_10KHZ );

	apu12set( SENP_OUTC_APU12_GP, APU12_FV, 0.00, APU12_10V, APU12_10MA, APU12_PIN_TO_VI ); //Force the ciruit back down to 0V, END of do not pause
	apu12set( SENP_OUTC_APU12_GP, APU12_OFF, 0.00, APU12_10V, APU12_10MA, APU12_PIN_TO_VI ); //Turn off APU
				
	cbitopen(	CBIT_19_Connect_NC0BUF_to_NC0_and_Disconnect_APU_and_Connect_QMS_to_nFLT_if_CBIT_16_is_on,
				CBIT_28_Disconnect_OP_AMP_Loop_and_connect_to_SENP_and_SENN,
				CBIT_56_Connect_APU_to_lower_input_of_OP_AMP_loop,
				CBIT_55_Connect_QMS_to_OP_AMP_Loop );

	//Page 3
	//xOUTA

	cbitclose(	CBIT_8_Disconnect_OUTX_from_buffers_to_use_other_resources,
				CBIT_29_Connect_QMS_to_OUTA );
	gprclosek(	GPK4_Connect_APU_to_OUTA );

	lwait( 1 MSEC );
	apu12set( OUTA_APU14_GP, APU12_FI, 0.1, APU12_10V, APU12_10MA, APU12_PIN_TO_VI ); //Set the current going into OUTA, to be 0.1mA
	lwait( 1 MSEC );
	apu12mv( OUTA_APU14_GP, 500, 13.0);
	groupgetresults( LBC_results, NUM_SITES );
	bc.LBC_LogResultsAll( 3.015,	"xK8A, xKK4, and xR31",	0.95,		1.05,	"V",	LBC_results, bc.LBCStatus ); //Should be about 1V, V = 0.1mA * 10KOhms
	apu12set( OUTA_APU14_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );

	qmsset( QMSB_GP, QMS_0p5V, QMS_10KHZ );
	qmsmv( QMSB_GP, QMS_PREC, 10, 13.0 );									//Measure APU14 with QMSB, will verify CBIT29 and GPK4 Should measure about 1V
	groupgetresults( LBC_results, NUM_SITES );
	bc.LBC_LogResultsAll( 1.024,	"xK29",	0.95,		1.05,	"V",	LBC_results, bc.LBCStatus );
	qmsset( QMSB_GP, QMS_OFF, QMS_10KHZ );

	cbitopen(	CBIT_29_Connect_QMS_to_OUTA );
	gpropenk(	GPK4_Connect_APU_to_OUTA );

	cbitclose(	CBIT_2_SPU_to_OUTA );
	sp100set( CX_LSS_VBB2_OUTX_SPU_GP, SP_FI, 0.1, SP_30V, SP_100MA );
	lwait( 1 MSEC );
	sp100mv	( CX_LSS_VBB2_OUTX_SPU_GP , SP_MV_1X, SP_MI_1X, 10, 13.0 );	//Measure voltage through xR31 with SPU3
	groupgetresults( LBC_results, NUM_SITES );
	bc.LBC_LogResultsAll( 1.025,	"xK2",	0.95,		1.05,	"V",	LBC_results, bc.LBCStatus );

	sp100set( CX_LSS_VBB2_OUTX_SPU_GP, SP_FV, 0.1, SP_30V, SP_100MA );

	hcmuxon( MPU_HCM13_GP, HCMxA_Relay, HCMUX_RESET_ON, HCMUX_WAIT_OFF );	//Measure SPU3 with the MPU through HCMA
	mpuset( MPU_GP, MPU_FI_HI_CHAN, MPU_10V_4MA, 0.0, dUpperClamp, dLowerClamp );
	mpumv( MPU_GP, 16, 10.0 );
	groupgetresults( LBC_results, NUM_SITES );
	bc.LBC_LogResultsAll( 1.026,	"HCMA_MPU",	0.095,		0.105,	"V",	LBC_results, bc.LBCStatus );
	mpuset( MPU_GP, MPU_OFF, MPU_10V_4MA, 0.0, dUpperClamp, dLowerClamp );
	hcmuxoff( MPU_HCM13_GP, HCMxA_Relay, HCMUX_WAIT_OFF );

	sp100set( CX_LSS_VBB2_OUTX_SPU_GP, SP_OFF, 0.0, SP_30V, SP_100MA );
	lwait( 1 MSEC );
	cbitopen(	CBIT_2_SPU_to_OUTA );

	cbitclose(	CBIT_51_Connect_SPU_to_VBB2_and_SPU_to_LSS2_and_APU_to_OUTA );
	apu12set( MOSI_OUTA_APU10_GP, APU12_FV, 0.00, APU12_10V, APU12_10MA, APU12_PIN_TO_VI ); //Discharge to the cap
	lwait( 5 MSEC ); //Discharge cap
	
	apu12set( MOSI_OUTA_APU10_GP, APU12_FI, 0.01, APU12_10V, APU12_10MA, APU12_PIN_TO_VI ); //Provide current to the cap
	apu12mv( MOSI_OUTA_APU10_GP, 500, 13.0);
	namearray( "OUTA_CAP", NAMEARRAY_SP100_VADC, MOSI_OUTA_APU10_GP, 1 );
	apu12set( MOSI_OUTA_APU10_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	lwait( 1 MSEC );

	average( "OUTA_CAP", 100, 100 );
	groupgetresults( V1, NUM_SITES );
	average( "OUTA_CAP", 400, 400 );
	groupgetresults( V2, NUM_SITES );

	FOR_EACH_SITE( bc.site )
		LBC_results[bc.site].value = (0.01e-3 * (((400-100) * 13e-6)/(V2[bc.site].value - V1[bc.site].value)))*1e6;

	bc.LBC_LogResultsAll( 2.006, "xC44", 0.110 , 0.090, "uF", LBC_results, bc.LBCStatus); // the cap should be about 100nF

	apu12set( MOSI_OUTA_APU10_GP, APU12_FI, 0.1, APU12_10V, APU12_10MA, APU12_PIN_TO_VI ); //Send 1mA of current into 1R34, 1R35, amd 1R37
	lwait( 2 MSEC );
	apu12mv( MOSI_OUTA_APU10_GP, 500, 13.0);
	groupgetresults( LBC_results, NUM_SITES );
	bc.LBC_LogResultsAll( 3.015,	"xR34, xR35, and xR37",	0.650,		0.714,	"V",	LBC_results, bc.LBCStatus ); //Should be about 0.682V, V = 0.1mA * 6820 Ohms
	apu12set( MOSI_OUTA_APU10_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	lwait( 1 MSEC );

	cbitopen(	CBIT_51_Connect_SPU_to_VBB2_and_SPU_to_LSS2_and_APU_to_OUTA );

	//xOUTB

	cbitclose(	CBIT_30_Connect_QMS_to_OUTB );
	gprclosek(	GPK5_Connect_APU_to_OUTB );

	lwait( 1 MSEC );
	apu12set( OUTB_APU15_GP, APU12_FI, 0.1, APU12_10V, APU12_10MA, APU12_PIN_TO_VI ); //Set the current going into OUTB, to be 0.1mA
	lwait( 1 MSEC );
	apu12mv( OUTB_APU15_GP, 500, 13.0);
	groupgetresults( LBC_results, NUM_SITES );
	bc.LBC_LogResultsAll( 3.016,	"xK8B, xKK5, and xR32",	0.95,		1.05,	"V",	LBC_results, bc.LBCStatus ); //Should be about 1V, V = 0.1mA * 10KOhms
	apu12set( OUTB_APU15_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );

	qmsset( QMSB_GP, QMS_0p5V, QMS_10KHZ );
	qmsmv( QMSB_GP, QMS_PREC, 10, 13.0 );									//Measure APU15 with QMSB, will verify CBIT30 and GPK5 Should measure about 1V
	groupgetresults( LBC_results, NUM_SITES );
	bc.LBC_LogResultsAll( 1.027,	"xK30",	0.95,		1.05,	"V",	LBC_results, bc.LBCStatus );
	qmsset( QMSB_GP, QMS_OFF, QMS_10KHZ );

	cbitopen(	CBIT_30_Connect_QMS_to_OUTB );
	gpropenk(	GPK5_Connect_APU_to_OUTB );

	cbitclose(	CBIT_3_SPU_to_OUTB );
	sp100set( CX_LSS_VBB2_OUTX_SPU_GP, SP_FI, 0.1, SP_30V, SP_100MA );
	lwait( 1 MSEC );
	sp100mv	( CX_LSS_VBB2_OUTX_SPU_GP , SP_MV_1X, SP_MI_1X, 10, 13.0 );	//Measure voltage through xR32 with SPU3
	groupgetresults( LBC_results, NUM_SITES );
	bc.LBC_LogResultsAll( 1.028,	"xK3",	0.95,		1.05,	"V",	LBC_results, bc.LBCStatus );

	sp100set( CX_LSS_VBB2_OUTX_SPU_GP, SP_FV, 0.1, SP_30V, SP_100MA );

	hcmuxon( MPU_HCM13_GP, HCMxB_Relay, HCMUX_RESET_ON, HCMUX_WAIT_OFF );	//Measure SPU2 with the MPU through HCMB
	mpuset( MPU_GP, MPU_FI_HI_CHAN, MPU_10V_4MA, 0.0, dUpperClamp, dLowerClamp );
	mpumv( MPU_GP, 16, 10.0 );
	groupgetresults( LBC_results, NUM_SITES );
	bc.LBC_LogResultsAll( 1.029,	"HCMB_MPU",	0.095,		0.105,	"V",	LBC_results, bc.LBCStatus );
	mpuset( MPU_GP, MPU_OFF, MPU_10V_4MA, 0.0, dUpperClamp, dLowerClamp );
	hcmuxoff( MPU_HCM13_GP, HCMxB_Relay, HCMUX_WAIT_OFF );

	sp100set( CX_LSS_VBB2_OUTX_SPU_GP, SP_OFF, 0.0, SP_30V, SP_100MA );
	lwait( 1 MSEC );
	cbitopen(	CBIT_3_SPU_to_OUTB );

	cbitclose(	CBIT_52_Connect_APU_to_VBB2_and_QMS_to_LSS2_and_APU_to_OUTB );
	apu12set( ROSC_APU5_GP, APU12_FV, 0.00, APU12_10V, APU12_10MA, APU12_PIN_TO_VI ); //Discharge the cap
	lwait( 5 MSEC ); //Discharge cap
	
	apu12set( ROSC_APU5_GP, APU12_FI, 0.01, APU12_10V, APU12_10MA, APU12_PIN_TO_VI ); //Provide current to the cap
	apu12mv( ROSC_APU5_GP, 500, 13.0);
	namearray( "OUTB_CAP", NAMEARRAY_SP100_VADC, ROSC_APU5_GP, 1 );
	apu12set( ROSC_APU5_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	lwait( 1 MSEC );

	average( "OUTB_CAP", 100, 100 );
	groupgetresults( V1, NUM_SITES );
	average( "OUTB_CAP", 400, 400 );
	groupgetresults( V2, NUM_SITES );

	FOR_EACH_SITE( bc.site )
		LBC_results[bc.site].value = (0.01e-3 * (((400-100) * 13e-6)/(V2[bc.site].value - V1[bc.site].value)))*1e6;

	bc.LBC_LogResultsAll( 2.007, "xC45", 0.110 , 0.090, "uF", LBC_results, bc.LBCStatus); // the cap should be about 100nF

	apu12set( ROSC_APU5_GP, APU12_FI, 0.1, APU12_10V, APU12_10MA, APU12_PIN_TO_VI ); //Send 1mA of current into xR39, xR40, and xR42
	lwait( 2 MSEC );
	apu12mv( ROSC_APU5_GP, 500, 13.0);
	groupgetresults( LBC_results, NUM_SITES );
	bc.LBC_LogResultsAll( 3.011,	"xR39, xR40, and xR42",	0.650,		0.714,	"V",	LBC_results, bc.LBCStatus ); //Should be about 0.682V, V = 0.1mA * 6820 Ohms
	apu12set( ROSC_APU5_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	lwait( 1 MSEC );

	cbitopen(	CBIT_52_Connect_APU_to_VBB2_and_QMS_to_LSS2_and_APU_to_OUTB );

	//xOUTC

	cbitclose(	CBIT_31_Connect_QMS_to_OUTC );
	gprclosek(	GPK6_Connect_APU_to_OUTC );

	lwait( 1 MSEC );
	apu12set( OUTC_APU16_GP, APU12_FI, 0.1, APU12_10V, APU12_10MA, APU12_PIN_TO_VI ); //Set the current going into OUTA, to be 0.1mA
	lwait( 1 MSEC );
	apu12mv( OUTC_APU16_GP, 500, 13.0);
	groupgetresults( LBC_results, NUM_SITES );
	bc.LBC_LogResultsAll( 3.012,	"xK8C, xKK6, and xR33",	0.95,		1.05,	"V",	LBC_results, bc.LBCStatus ); //Should be about 1V, V = 0.1mA * 10KOhms
	apu12set( OUTC_APU16_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );

	qmsset( QMSB_GP, QMS_0p5V, QMS_10KHZ );
	qmsmv( QMSB_GP, QMS_PREC, 10, 13.0 );									//Measure APU16 with QMSB, will verify CBIT 44 and GPK6 Should measure about 1V
	groupgetresults( LBC_results, NUM_SITES );
	bc.LBC_LogResultsAll( 1.030,	"xK31",	0.95,		1.05,	"V",	LBC_results, bc.LBCStatus );
	qmsset( QMSB_GP, QMS_OFF, QMS_10KHZ );

	cbitopen(	CBIT_31_Connect_QMS_to_OUTC );
	gpropenk(	GPK6_Connect_APU_to_OUTC );

	cbitclose(	CBIT_4_SPU_to_OUTC );
	sp100set( CX_LSS_VBB2_OUTX_SPU_GP, SP_FI, 0.1, SP_30V, SP_100MA );
	lwait( 1 MSEC );
	sp100mv	( CX_LSS_VBB2_OUTX_SPU_GP , SP_MV_1X, SP_MI_1X, 10, 13.0 );	//Measure voltage through xR33 with SPU3
	groupgetresults( LBC_results, NUM_SITES );
	bc.LBC_LogResultsAll( 1.031,	"xK4",	0.95,		1.05,	"V",	LBC_results, bc.LBCStatus );

	sp100set( CX_LSS_VBB2_OUTX_SPU_GP, SP_FV, 0.1, SP_30V, SP_100MA );

	hcmuxon( MPU_HCM13_GP, HCMxC_Relay, HCMUX_RESET_ON, HCMUX_WAIT_OFF );	//Measure SPU2 with the MPU through HCMC
	mpuset( MPU_GP, MPU_FI_HI_CHAN, MPU_10V_4MA, 0.0, dUpperClamp, dLowerClamp );
	mpumv( MPU_GP, 16, 10.0 );
	groupgetresults( LBC_results, NUM_SITES );
	bc.LBC_LogResultsAll( 1.032,	"HCMC_MPU",	0.095,		0.105,	"V",	LBC_results, bc.LBCStatus );
	mpuset( MPU_GP, MPU_OFF, MPU_10V_4MA, 0.0, dUpperClamp, dLowerClamp );
	hcmuxoff( MPU_HCM13_GP, HCMxC_Relay, HCMUX_WAIT_OFF );

	sp100set( CX_LSS_VBB2_OUTX_SPU_GP, SP_OFF, 0.0, SP_30V, SP_100MA );
	lwait( 1 MSEC );
	cbitopen(	CBIT_4_SPU_to_OUTC );

	cbitclose(	CBIT_53_Connect_QMS_to_VBB2_and_APU_to_OUTC );
	apu12set( SENP_OUTC_APU12_GP, APU12_FV, 0.00, APU12_10V, APU12_10MA, APU12_PIN_TO_VI ); //Provide current to the cap
	lwait( 5 MSEC ); //Discharge cap
	
	apu12set( SENP_OUTC_APU12_GP, APU12_FI, 0.01, APU12_10V, APU12_10MA, APU12_PIN_TO_VI ); //Provide current to the cap
	apu12mv( SENP_OUTC_APU12_GP, 500, 13.0);
	namearray( "OUTC_CAP", NAMEARRAY_SP100_VADC, SENP_OUTC_APU12_GP, 1 );
	apu12set( SENP_OUTC_APU12_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	lwait( 1 MSEC );

	average( "OUTC_CAP", 100, 100 );
	groupgetresults( V1, NUM_SITES );
	average( "OUTC_CAP", 400, 400 );
	groupgetresults( V2, NUM_SITES );

	FOR_EACH_SITE( bc.site )
		LBC_results[bc.site].value = (0.01e-3 * (((400-100) * 13e-6)/(V2[bc.site].value - V1[bc.site].value)))*1e6;

	bc.LBC_LogResultsAll( 2.008, "xC46", 0.110 , 0.090, "uF", LBC_results, bc.LBCStatus); // the cap should be about 100nF

	apu12set( SENP_OUTC_APU12_GP, APU12_FI, 0.1, APU12_10V, APU12_10MA, APU12_PIN_TO_VI ); //Send 1mA of current into 1R28
	lwait( 2 MSEC );
	apu12mv( SENP_OUTC_APU12_GP, 500, 13.0);
	groupgetresults( LBC_results, NUM_SITES );
	bc.LBC_LogResultsAll( 3.014,	"xR44, xR45, xR47",	0.650,		0.714,	"V",	LBC_results, bc.LBCStatus ); //Should be about 0.682V, V = 0.1mA * 6820 Ohms
	apu12set( SENP_OUTC_APU12_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	lwait( 1 MSEC );

	cbitopen(	CBIT_52_Connect_APU_to_VBB2_and_QMS_to_LSS2_and_APU_to_OUTB );
				

	//Low side SPU2 tests OUTA
	
	cbitclose(	CBIT_42_Connect_SPU_to_OUTA, 							//connect the low side of the SPU to the OUTA section
				CBIT_54_Connect_SPU_to_VBB );							//Connect SPU to VBB to check that the spu is actually floating on the APU
	gprclosek(	GPK25_SPUL2_30_to_GND_or_DIF, 							//disconnect low side of the SPU from GND
				GPK4_Connect_APU_to_OUTA, 								//connect APU to OUTA to act as the new refrence gnd for the SPU
				CBIT_7_GND_to_SENN_Need_to_close_CBIT_12_as_Well );		//connect SPU to VBB to measure the out voltage of the floating SPU

	apu12set( OUTA_APU14_GP, APU12_FV, 0.5, APU12_10V, APU12_10MA, APU12_PIN_TO_VI ); //Set the voltage that will be the new base of the SPULO to be 0.5V

	sp100set( VBB_VREG_SPU_GP, SP_FV, 0.5, SP_30V, SP_100MA ); //Will set the voltage coming out of SPU2 to be 0.5V + the raised 0.5V gnd to be around 1V
	lwait( 1 MSEC );
	sp100set( VBB1_SPU_GP, SP_FI, 0.0, SP_30V, SP_100MA ); //Force 0.0mA of current to measure the voltage
	sp100mv	( VBB1_SPU_GP , SP_MV_1X, SP_MI_1X, 10, 13.0 );	//Measure voltage on the floating SPU2 on OUTA, should be about 1V
	groupgetresults( LBC_results, NUM_SITES );
	bc.LBC_LogResultsAll( 1.033,	"xK42_KK25A",	0.95,		1.05,	"V",	LBC_results, bc.LBCStatus );
	sp100set( VBB1_SPU_GP, SP_OFF, 0.0, SP_30V, SP_100MA );
	sp100set( VBB_VREG_SPU_GP, SP_OFF, 0.0, SP_30V, SP_100MA );
	apu12set( OUTA_APU14_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI ); //Turn off APU14 group

	gpropenk(	GPK4_Connect_APU_to_OUTA );
	cbitopen(	CBIT_42_Connect_SPU_to_OUTA );

	//Low side SPU2 tests OUTB

	cbitclose(	CBIT_43_Connect_SPU_to_OUTB ); //connect low side of SPU2 to outb
	gprclosek(	GPK5_Connect_APU_to_OUTB ); //connect APU15 to be the base ground reference for OUTB
	
	apu12set( OUTB_APU15_GP, APU12_FV, 0.5, APU12_10V, APU12_10MA, APU12_PIN_TO_VI ); //Set the voltage that will be the new base of the SPULO to be 0.5V
	sp100set( VBB_VREG_SPU_GP, SP_FV, 0.5, SP_30V, SP_100MA ); //Will set the voltage coming out of SPU2 to be 0.5V + the raised 0.5V gnd to be around 1V
	lwait( 1 MSEC );

	sp100set( VBB1_SPU_GP, SP_FI, 0.0, SP_30V, SP_100MA ); //Force 0.0mA of current to measure the voltage
	sp100mv	( VBB1_SPU_GP , SP_MV_1X, SP_MI_1X, 10, 13.0 );	//Measure voltage on the floating SPU2 on OUTB, should be about 1V
	groupgetresults( LBC_results, NUM_SITES );
	bc.LBC_LogResultsAll( 1.034,	"xK43_KK25A",	0.95,		1.05,	"V",	LBC_results, bc.LBCStatus );
	sp100set( VBB1_SPU_GP, SP_OFF, 0.0, SP_30V, SP_100MA );
	sp100set( VBB_VREG_SPU_GP, SP_OFF, 0.0, SP_30V, SP_100MA );
	apu12set( OUTB_APU15_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI ); //Turn off APU15 group

	gpropenk(	GPK5_Connect_APU_to_OUTB );
	cbitopen(	CBIT_43_Connect_SPU_to_OUTB );

	//Low side SPU2 tests OUTC

	cbitclose(	CBIT_44_Connect_SPU_to_OUTC ); //connect low side of SPU2 to outc
	gprclosek(	GPK6_Connect_APU_to_OUTC ); //connect APU16 to be the base ground reference for OUTC

	apu12set( OUTC_APU16_GP, APU12_FV, 0.5, APU12_10V, APU12_10MA, APU12_PIN_TO_VI ); //Set the voltage that will be the new base of the SPULO to be 0.5V
	sp100set( VBB_VREG_SPU_GP, SP_FV, 0.5, SP_30V, SP_100MA ); //Will set the voltage coming out of SPU2 to be 0.5V + the raised 0.5V gnd to be around 1V
	lwait( 1 MSEC );

	sp100set( VBB1_SPU_GP, SP_FI, 0.0, SP_30V, SP_100MA ); //Force 0.0mA of current to measure the voltage
	sp100mv	( VBB1_SPU_GP , SP_MV_1X, SP_MI_1X, 10, 13.0 );	//Measure voltage on the floating SPU2 on OUTC, should be about 1V
	groupgetresults( LBC_results, NUM_SITES );
	bc.LBC_LogResultsAll( 1.035,	"xK44_KK25A",	0.95,		1.05,	"V",	LBC_results, bc.LBCStatus );
	sp100set( VBB1_SPU_GP, SP_OFF, 0.0, SP_30V, SP_100MA );
	sp100set( VBB_VREG_SPU_GP, SP_OFF, 0.0, SP_30V, SP_100MA );
	apu12set( OUTC_APU16_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI ); //Turn off APU16 group

	gpropenk(	GPK6_Connect_APU_to_OUTC,
				GPK25_SPUL2_30_to_GND_or_DIF ,
				CBIT_7_GND_to_SENN_Need_to_close_CBIT_12_as_Well );
	cbitopen(	CBIT_43_Connect_SPU_to_OUTB,
				CBIT_54_Connect_SPU_to_VBB );
	
	//Low side SPU3 tests OUTA
	cbitclose(	CBIT_48_Connect_APU_To_OP_AMP_Loop_And_connect_SPU_to_OUTA, 		//connect the low side of the SPU to the OUTA section
				CBIT_51_Connect_SPU_to_VBB2_and_SPU_to_LSS2_and_APU_to_OUTA,		//Connect SPU to VBB to check that the spu is actually floating on the APU
				CBIT_52_Connect_APU_to_VBB2_and_QMS_to_LSS2_and_APU_to_OUTB );		//Connect APU to SPU to measure the floating SPU
	gprclosek(	GPK26_SPUL3_31_to_GND_or_DIF, 										//disconnect low side of the SPU from GND
				GPK4_Connect_APU_to_OUTA, 											//connect APU to OUTA to act as the new refrence gnd for the SPU
				CBIT_7_GND_to_SENN_Need_to_close_CBIT_12_as_Well );					//connect SPU to VBB to measure the out voltage of the floating SPU

	apu12set( OUTA_APU14_GP, APU12_FV, 0.5, APU12_10V, APU12_10MA, APU12_PIN_TO_VI ); //Set the voltage that will be the new base of the SPULO to be 0.5V
	sp100set( CX_LSS_VBB2_OUTX_SPU_GP, SP_FV, 0.5, SP_30V, SP_100MA ); //Will set the voltage coming out of SPU3 to be 0.5V + the raised 0.5V gnd to be around 1V
	lwait( 1 MSEC );

	apu12set( VBB2_NFLT_FG_APU23_GP, APU12_FI, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI ); //Force 0.0mA of current to measure the voltage
	apu12mv( VBB2_NFLT_FG_APU23_GP, 500, 13.0);	//Measure voltage on the floating SPU3 on OUTA, should be about 1V
	groupgetresults( LBC_results, NUM_SITES );
	bc.LBC_LogResultsAll( 1.036,	"xK48B_KK26A",	0.95,		1.05,	"V",	LBC_results, bc.LBCStatus );
	apu12set( VBB2_NFLT_FG_APU23_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	sp100set( CX_LSS_VBB2_OUTX_SPU_GP, SP_OFF, 0.0, SP_30V, SP_100MA );
	apu12set( OUTA_APU14_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI ); //Turn off APU14 group

	cbitopen(	CBIT_48_Connect_APU_To_OP_AMP_Loop_And_connect_SPU_to_OUTA ); //disconnect low side of SPU3 from outa
	gpropenk(	GPK4_Connect_APU_to_OUTA ); //disconnect APU14 from the base ground of outa

	//Low side SPU3 tests OUTB

	cbitclose(	CBIT_13_Connect_SPULS_to_OUTB_Need_to_close_cbit_8_first ); //connect low side of SPU3 to outb
	gprclosek(	GPK5_Connect_APU_to_OUTB ); //connect APU15 to be the base ground reference for OUTB

	apu12set( OUTB_APU15_GP, APU12_FV, 0.5, APU12_10V, APU12_10MA, APU12_PIN_TO_VI ); //Set the voltage that will be the new base of the SPULO to be 0.5V
	sp100set( CX_LSS_VBB2_OUTX_SPU_GP, SP_FV, 0.5, SP_30V, SP_100MA ); //Will set the voltage coming out of SPU3 to be 0.5V + the raised 0.5V gnd to be around 1V
	lwait( 1 MSEC );

	apu12set( VBB2_NFLT_FG_APU23_GP, APU12_FI, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI ); //Force 0.0mA of current to measure the voltage
	apu12mv( VBB2_NFLT_FG_APU23_GP, 500, 13.0);	//Measure voltage on the floating SPU3 on OUTB, should be about 1V
	groupgetresults( LBC_results, NUM_SITES );
	bc.LBC_LogResultsAll( 1.037,	"xK13_KK26A",	0.95,		1.05,	"V",	LBC_results, bc.LBCStatus );
	apu12set( VBB2_NFLT_FG_APU23_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	sp100set( CX_LSS_VBB2_OUTX_SPU_GP, SP_OFF, 0.0, SP_30V, SP_100MA );
	apu12set( OUTB_APU15_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI ); //Turn off APU15 group

	cbitopen(	CBIT_13_Connect_SPULS_to_OUTB_Need_to_close_cbit_8_first ); //disconnect low side of SPU3 from outb
	gpropenk(	GPK5_Connect_APU_to_OUTB ); //disconnect APU15 from the base ground of outb

	//Low side SPU3 tests OUTC

	cbitclose(	CBIT_14_Connect_SPULS_to_OUTC_Need_to_close_cbit_8_first ); //connect low side of SPU3 to outc
	gprclosek(	GPK6_Connect_APU_to_OUTC ); //connect APU16 to be the base ground reference for OUTC

	apu12set( OUTC_APU16_GP, APU12_FV, 0.5, APU12_10V, APU12_10MA, APU12_PIN_TO_VI ); //Set the voltage that will be the new base of the SPULO to be 0.5V
	sp100set( CX_LSS_VBB2_OUTX_SPU_GP, SP_FV, 0.5, SP_30V, SP_100MA ); //Will set the voltage coming out of SPU3 to be 0.5V + the raised 0.5V gnd to be around 1V
	lwait( 1 MSEC );

	apu12set( VBB2_NFLT_FG_APU23_GP, APU12_FI, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI ); //Force 0.0mA of current to measure the voltage
	apu12mv( VBB2_NFLT_FG_APU23_GP, 500, 13.0);	//Measure voltage on the floating SPU3 on OUTB, should be about 1V
	groupgetresults( LBC_results, NUM_SITES );
	bc.LBC_LogResultsAll( 1.038,	"xK14_KK26A",	0.95,		1.05,	"V",	LBC_results, bc.LBCStatus );
	apu12set( VBB2_NFLT_FG_APU23_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	sp100set( CX_LSS_VBB2_OUTX_SPU_GP, SP_OFF, 0.0, SP_30V, SP_100MA );
	apu12set( OUTC_APU16_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI ); //Turn off APU16 group

	cbitopen(	CBIT_14_Connect_SPULS_to_OUTC_Need_to_close_cbit_8_first,		//disconnect low side of SPU3 from outb
				CBIT_51_Connect_SPU_to_VBB2_and_SPU_to_LSS2_and_APU_to_OUTA,
				CBIT_52_Connect_APU_to_VBB2_and_QMS_to_LSS2_and_APU_to_OUTB );
	gpropenk(	GPK6_Connect_APU_to_OUTC ); //disconnect APU15 from the base ground of outb


	cbitclose(	CBIT_48_Connect_APU_To_OP_AMP_Loop_And_connect_SPU_to_OUTA, 		//connect the low side of the SPU to the OUTA section
				CBIT_51_Connect_SPU_to_VBB2_and_SPU_to_LSS2_and_APU_to_OUTA,		//Connect SPU to VBB to check that the spu is actually floating on the APU
				CBIT_52_Connect_APU_to_VBB2_and_QMS_to_LSS2_and_APU_to_OUTB );		//Connect APU to SPU to measure the floating SPU
	gprclosek(	GPK26_SPUL3_31_to_GND_or_DIF, 										//disconnect low side of the SPU from GND
				GPK4_Connect_APU_to_OUTA, 											//connect APU to OUTA to act as the new refrence gnd for the SPU
				CBIT_7_GND_to_SENN_Need_to_close_CBIT_12_as_Well );					//connect SPU to VBB to measure the out voltage of the floating SPU


	cbitopen( CBIT_8_Disconnect_OUTX_from_buffers_to_use_other_resources );

	//Page 4
	//xUNC

	cbitclose(	CBIT_38_Connect_APU_to_Unconnected_Pins_to_check_for_shorts );
	lwait( 1 MSEC );
	apu12set( CC_UNCONNECT_APU19_GP, APU12_FI, 0.1, APU12_10V, APU12_10MA, APU12_PIN_TO_VI ); //Set the current going into xUNC, to be 0.1mA
	lwait( 1 MSEC );
	apu12mv( CC_UNCONNECT_APU19_GP, 500, 13.0);
	groupgetresults( LBC_results, NUM_SITES );
	bc.LBC_LogResultsAll( 3.015,	"xR93, xR94, xR95, xR96 and xK38",	3.95,		4.05,	"V",	LBC_results, bc.LBCStatus ); //Should be about 1V, V = 0.1mA * 40KOhms
	apu12set( CC_UNCONNECT_APU19_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	cbitopen(	CBIT_38_Connect_APU_to_Unconnected_Pins_to_check_for_shorts );

	//xMOSI
	gprclosem(	GPM1_Connect_SPU_to_MOSI );
	sp100set( SA_SPUA_GP, SP_FI, 0.1, SP_30V, SP_100MA );				//Force 0.1mA on SPU0 to MOSI
	sp100mv	( SA_SPUA_GP , SP_MV_1X, SP_MI_1X, 10, 13.0 );				//Measure xR54 with SPU0,	V = 1V, 0.1mA * 10KOhms
	groupgetresults( LBC_results, NUM_SITES );
	bc.LBC_LogResultsAll( 1.039,	"xKM1, xR54",	0.95,		1.05,	"V",	LBC_results, bc.LBCStatus );
	sp100set( SA_SPUA_GP, SP_OFF, 0.0, SP_30V, SP_100MA );

	sp100set( SA_SPUA_GP, SP_FV, 0.1, SP_30V, SP_100MA );	//Force 0.1V on SPU0
	dpinviset( "MOSI", DPIN_FI, 0.0, DPIN_8V, DPIN_32MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL ); // Force 0mA on the same node above to measure the voltage with the DPIN
	lwait ( 5 MSEC );
	dpinmv( "OUTA", 16, 13.0, MS_ALL );
	groupgetresults( LBC_results, NUM_SITES );

	sp100set( SA_SPUA_GP, SP_OFF, 0.0, SP_30V, SP_100MA );	 // Turn off the SPU
	dpinviset( "MOSI", DPIN_OFF, 0.0, DPIN_8V, DPIN_32MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL ); //Turn off the DPIN

	bc.LBC_LogResultsAll( 1.040,	"DPIN_xK26",	0.085,		0.115,	"V",	LBC_results, bc.LBCStatus ); //Should be about 0.1V
	gpropenm(	GPM1_Connect_SPU_to_MOSI );
	
	cbitclose(	CBIT_26_Connect_APU_to_MOSI_and_disconnect_DPIN );

	apu12set( MOSI_OUTA_APU10_GP, APU12_FI, 0.1, APU12_10V, APU12_10MA, APU12_PIN_TO_VI ); //Set the current going into xR54 to be 0.1mA
	lwait( 1 MSEC );
	apu12mv( MOSI_OUTA_APU10_GP, 500, 13.0);
	groupgetresults( LBC_results, NUM_SITES );
	bc.LBC_LogResultsAll( 1.041,	"APU_xK26",	0.95,		1.05,	"V",	LBC_results, bc.LBCStatus ); //Should be about 1V, V = 0.1mA * 10KOhms
	apu12set( MOSI_OUTA_APU10_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	cbitopen(	CBIT_26_Connect_APU_to_MOSI_and_disconnect_DPIN );


	//xCS
	gprclosem(	GPM2_Connect_SPU_to_CS );
	sp100set( VBB1_SPU_GP, SP_FI, 0.1, SP_30V, SP_100MA );				//Force 0.1mA on SPU0 to CS
	sp100mv	( VBB1_SPU_GP , SP_MV_1X, SP_MI_1X, 10, 13.0 );				//Measure xR53 with SPU1,	V = 1V, 0.1mA * 10KOhms
	groupgetresults( LBC_results, NUM_SITES );
	bc.LBC_LogResultsAll( 1.042,	"xKM2, xR53",	0.95,		1.05,	"V",	LBC_results, bc.LBCStatus );
	sp100set( VBB1_SPU_GP, SP_OFF, 0.0, SP_30V, SP_100MA );

	sp100set( VBB1_SPU_GP, SP_FV, 0.1, SP_30V, SP_100MA );	//Force 0.1V on SPU0
	dpinviset( "CS", DPIN_FI, 0.0, DPIN_8V, DPIN_32MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL ); // Force 0mA on the same node above to measure the voltage with the DPIN
	lwait ( 5 MSEC );
	dpinmv( "CS", 16, 13.0, MS_ALL );
	groupgetresults( LBC_results, NUM_SITES );

	sp100set( VBB1_SPU_GP, SP_OFF, 0.0, SP_30V, SP_100MA );	 // Turn off the SPU
	dpinviset( "CS", DPIN_OFF, 0.0, DPIN_8V, DPIN_32MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL ); //Turn off the DPIN

	bc.LBC_LogResultsAll( 1.043,	"DPIN_xK25",	0.085,		0.115,	"V",	LBC_results, bc.LBCStatus ); //Should be about 0.1V
	gpropenm(	GPM2_Connect_SPU_to_CS );
	
	cbitclose(	CBIT_25_Connect_APU_to_CS_and_disconnect_DPIN );

	apu12set( CS_APU9_GP, APU12_FI, 0.1, APU12_10V, APU12_10MA, APU12_PIN_TO_VI ); //Set the current going into xR54 to be 0.1mA
	lwait( 1 MSEC );
	apu12mv( CS_APU9_GP, 500, 13.0);
	groupgetresults( LBC_results, NUM_SITES );
	bc.LBC_LogResultsAll( 1.044,	"APU_xK26",	0.95,		1.05,	"V",	LBC_results, bc.LBCStatus ); //Should be about 1V, V = 0.1mA * 10KOhms
	apu12set( CS_APU9_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	cbitopen(	CBIT_25_Connect_APU_to_CS_and_disconnect_DPIN );

	//xROSC
	cbitclose(	CBIT_17_Connect_25K_Resistor_to_1ROSC );
	dpinviset( "ROSC", DPIN_FI, 0.1, DPIN_8V, DPIN_32MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL ); // Force 0.1mA into xR65 and xR53, I believe these should be in parallel so the measured voltage should be less than 1V
	lwait ( 5 MSEC );
	dpinmv( "ROSC", 16, 13.0, MS_ALL );	// Should measure about 2.5V. 0.1mA * 25KOhms
	groupgetresults( LBC_results, NUM_SITES );
	dpinviset( "ROSC", DPIN_OFF, 0.0, DPIN_8V, DPIN_32MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL ); //Turn off the DPIN

	bc.LBC_LogResultsAll( 1.045,	"DPIN_xK17, xR65",	2.475,		2.525,	"V",	LBC_results, bc.LBCStatus ); 
	cbitopen(	CBIT_17_Connect_25K_Resistor_to_1ROSC );
	
	cbitclose(	CBIT_18_Connect_APU_to_ROSC_and_disconnect_DPIN );
	apu12set( ROSC_APU5_GP, APU12_FI, 0.1, APU12_10V, APU12_10MA, APU12_PIN_TO_VI ); //Set the current going into xR52 to be 0.1mA
	lwait( 1 MSEC );
	apu12mv( ROSC_APU5_GP, 500, 13.0);
	groupgetresults( LBC_results, NUM_SITES );
	bc.LBC_LogResultsAll( 1.046,	"APU_xR52",	0.95,		1.05,	"V",	LBC_results, bc.LBCStatus ); //Should be about 1V, V = 0.1mA * 10KOhms
	apu12set( ROSC_APU5_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	cbitopen(	CBIT_18_Connect_APU_to_ROSC_and_disconnect_DPIN );

	//nFLT
	gprclosem(	GPM3_Connect_SPU_to_nFLT );
	cbitclose(	CBIT_16_Connect_APU_to_nFLT_and_disconnect_nFLTBUF );		//Make it so just the SPU is connected
	sp100set( VBB_VREG_SPU_GP, SP_FI, 0.1, SP_30V, SP_100MA );				//Force 0.1mA on SPU2 to nFLT
	sp100mv	( VBB_VREG_SPU_GP , SP_MV_1X, SP_MI_1X, 10, 13.0 );				//Measure xR51 with SPU2,	V = 1V, 0.1mA * 10KOhms
	groupgetresults( LBC_results, NUM_SITES );
	bc.LBC_LogResultsAll( 1.047,	"xKM3, xR51",	0.95,		1.05,	"V",	LBC_results, bc.LBCStatus );
	sp100set( VBB_VREG_SPU_GP, SP_OFF, 0.0, SP_30V, SP_100MA );
	cbitopen(	CBIT_16_Connect_APU_to_nFLT_and_disconnect_nFLTBUF );		//Set it back to default

	cbitclose(	CBIT_15_Connect_APU_to_FG_and_disconnect_FGBUF ); //Make sure that the voltage isn't going to go into FG
	sp100set( VBB_VREG_SPU_GP, SP_FV, 0.1, SP_30V, SP_100MA );	//Force 0.1V on SPU2
	dpinviset( "nFLT", DPIN_FI, 0.0, DPIN_8V, DPIN_32MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL ); // Force 0mA on the same node above to measure the voltage with the DPIN
	lwait ( 5 MSEC ); //This is also coming through a the buffer xnFLTBUF_I50
	dpinmv( "nFLT", 16, 13.0, MS_ALL );
	groupgetresults( LBC_results, NUM_SITES );

	sp100set( VBB_VREG_SPU_GP, SP_OFF, 0.0, SP_30V, SP_100MA );	 // Turn off the SPU
	dpinviset( "nFLT", DPIN_OFF, 0.0, DPIN_8V, DPIN_32MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL ); //Turn off the DPIN
	cbitopen(	CBIT_15_Connect_APU_to_FG_and_disconnect_FGBUF ); //Set it back to default

	bc.LBC_LogResultsAll( 1.048,	"DPIN_xR51",	0.085,		0.115,	"V",	LBC_results, bc.LBCStatus ); //Should be about 0.1V

	gpropenm(	GPM3_Connect_SPU_to_nFLT ); //disconnect SPU2 from nFLT
	cbitclose(	CBIT_16_Connect_APU_to_nFLT_and_disconnect_nFLTBUF ); //Connect APU to xnFLT

	apu12set( nFLT_APU4_GP, APU12_FI, 0.1, APU12_10V, APU12_10MA, APU12_PIN_TO_VI ); //Set the current going into xR54 to be 0.1mA
	lwait( 1 MSEC );
	apu12mv( nFLT_APU4_GP, 500, 13.0);
	groupgetresults( LBC_results, NUM_SITES );
	bc.LBC_LogResultsAll( 1.049,	"APU_xR51",	0.95,		1.05,	"V",	LBC_results, bc.LBCStatus ); //Should be about 1V, V = 0.1mA * 10KOhms
	apu12set( nFLT_APU4_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );

	cbitclose(	CBIT_19_Connect_NC0BUF_to_NC0_and_Disconnect_APU_and_Connect_QMS_to_nFLT_if_CBIT_16_is_on ); //Connect QMS to nFLT
	apu12set( nFLT_APU4_GP, APU12_FV, 1.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	qmsset( QMSA_GP, QMS_0p5V, QMS_10KHZ );
	qmsmv( QMSA_GP, QMS_PREC, 10, 13.0 );									//Measure APU9 with QMSA, will verify CBIT22 Should measure about 1V
	groupgetresults( LBC_results, NUM_SITES );
	bc.LBC_LogResultsAll( 1.050,	"xK19",	0.95,		1.05,	"V",	LBC_results, bc.LBCStatus );
	qmsset( QMSA_GP, QMS_OFF, QMS_10KHZ );		
	
	cbitclose(	CBIT_15_Connect_APU_to_FG_and_disconnect_FGBUF, //disconnect APU23 from FG and connect apu3 to FG
				CBIT_60_Connect_APU_to_FG_and_or_nFLT );		//Connect APU to nFLT DPIN
	gprclosem(	GPM3_Connect_SPU_to_nFLT );

	apu12set( VBB2_NFLT_FG_APU23_GP, APU12_FV, 1.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI ); //Force APU23 group to be 1V
	sp100set( VBB_VREG_SPU_GP, SP_FI, 0.0, SP_30V, SP_100MA );	//force 0 current to measure the voltage with VBB
	sp100mv	( VBB_VREG_SPU_GP , SP_MV_1X, SP_MI_1X, 10, 13.0 ); //measure the voltage
	groupgetresults( LBC_results, NUM_SITES );
	bc.LBC_LogResultsAll( 1.051,	"xK60_xK16_and_xKM3",	0.95,		1.05,	"V",	LBC_results, bc.LBCStatus );
	apu12set( VBB2_NFLT_FG_APU23_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI ); //Force APU23 group to be 1V
	sp100set( VBB_VREG_SPU_GP, SP_OFF, 0.0, SP_30V, SP_100MA );

	cbitopen(	CBIT_60_Connect_APU_to_FG_and_or_nFLT,			//Connect APU to nFLT DPIN
				CBIT_15_Connect_APU_to_FG_and_disconnect_FGBUF );
	gpropenm(	GPM3_Connect_SPU_to_nFLT );

	//xFG

	
	cbitclose(	CBIT_16_Connect_APU_to_nFLT_and_disconnect_nFLTBUF ); //Make sure that the voltage isn't going to go into nFLT
	gprclosem(	GPM4_Connect_SPU_to_FG ); //Connect SPU3 to FG
	sp100set( CX_LSS_VBB2_OUTX_SPU_GP, SP_FV, 0.1, SP_30V, SP_100MA );	//Force 0.1V on SPU3
	dpinviset( "FG", DPIN_FI, 0.0, DPIN_8V, DPIN_32MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL ); // Force 0mA on the same node above to measure the voltage with the DPIN
	lwait ( 5 MSEC ); //This is also coming through a the buffer xnFLTBUF_I50
	dpinmv( "nFLT", 16, 13.0, MS_ALL );
	groupgetresults( LBC_results, NUM_SITES );

	sp100set( CX_LSS_VBB2_OUTX_SPU_GP, SP_OFF, 0.0, SP_30V, SP_100MA );	 // Turn off the SPU
	dpinviset( "FG", DPIN_OFF, 0.0, DPIN_8V, DPIN_32MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL ); //Turn off the DPIN
	cbitopen(	CBIT_16_Connect_APU_to_nFLT_and_disconnect_nFLTBUF ); //Set it back to default

	bc.LBC_LogResultsAll( 1.052,	"xKM4_DPIN",	0.085,		0.115,	"V",	LBC_results, bc.LBCStatus ); //Should be about 0.1V

	cbitopen(	CBIT_16_Connect_APU_to_nFLT_and_disconnect_nFLTBUF );
	cbitclose(	CBIT_15_Connect_APU_to_FG_and_disconnect_FGBUF ); //Connect APU3 to FG

	apu12set( FG_APU3_GP, APU12_FI, 0.1, APU12_10V, APU12_10MA, APU12_PIN_TO_VI ); //Set the current going into xR54 to be 0.1mA
	lwait( 1 MSEC );
	apu12mv( FG_APU3_GP, 500, 13.0);
	groupgetresults( LBC_results, NUM_SITES );
	bc.LBC_LogResultsAll( 1.053,	"APU_xK15",	0.95,		1.05,	"V",	LBC_results, bc.LBCStatus ); //Should be about 1V, V = 0.1mA * 10KOhms
	apu12set( FG_APU3_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	cbitopen( CBIT_15_Connect_APU_to_FG_and_disconnect_FGBUF );

	gpropenm(	GPM4_Connect_SPU_to_FG ); //Connect SPU to FG
	sp100set( CX_LSS_VBB2_OUTX_SPU_GP, SP_OFF, 0.0, SP_30V, SP_100MA );
	gpropenm( GPM4_Connect_SPU_to_FG );

	//xPWM

	gprclosem( GPM5_Connect_MPU_to_PWM );	
	mpuset( MPU_GP, MPU_FV_HI_CHAN, MPU_10V_4MA, 1.0, dUpperClamp, dLowerClamp ); //force 1V to PWM
	mpumi( MPU_GP, 16, 10.0 ); //measure current through xR49
	groupgetresults( LBC_results, NUM_SITES );
	bc.LBC_LogResultsAll( 1.054,	"xKM5, xR49",	0.095,		0.105,	"mA",	LBC_results, bc.LBCStatus ); //Should be about 0.1mA

	dpinviset( "PWM", DPIN_FI, 0.0, DPIN_8V, DPIN_32MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL ); // Force 0mA on the same node above to measure the voltage with the FG DPIN
	lwait ( 5 MSEC );
	dpinmv( "PWM", 16, 13.0, MS_ALL );
	groupgetresults( LBC_results, NUM_SITES );
	bc.LBC_LogResultsAll( 1.055,	"PWM_DPIN",	0.95,		1.05,	"V",	LBC_results, bc.LBCStatus ); //Should be about 1V, V = 0.1mA * 10KOhms
	dpinviset( "PWM", DPIN_OFF, 0.0, DPIN_8V, DPIN_32MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL ); //Turn off the DPIN
	mpuset( MPU_GP, MPU_OFF, MPU_10V_4MA, 0.0, dUpperClamp, dLowerClamp );

	gpropenm( GPM5_Connect_MPU_to_PWM );
	cbitclose(	CBIT_41_Connect_APU_to_PWM ); //Connect APU to PWM
	apu12set( PWM_APU2_GP, APU12_FI, 0.1, APU12_10V, APU12_10MA, APU12_PIN_TO_VI ); //Set the current going into xR52 to be 0.1mA
	lwait( 1 MSEC );
	apu12mv( PWM_APU2_GP, 500, 13.0);
	groupgetresults( LBC_results, NUM_SITES );
	bc.LBC_LogResultsAll( 1.056,	"APU_xR49",	0.95,		1.05,	"V",	LBC_results, bc.LBCStatus ); //Should be about 1V, V = 0.1mA * 10KOhms
	apu12set( PWM_APU2_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );	
	
	//OP AMP
	cbitclose(	CBIT_39_Connect_SPUs_to_input_buffers_and_QMS_to_the_buffers,  //Connect SPU to the OP AMP input
				CBIT_40_Connect_QMS_to_output_of_the_differential_OP_AMP, 
				CBIT_34_Connect_APUs_to_CA_CB_and_CC ); //Connect the APU to the MTX for the low side of the SPU
	gprclosek(	GPK22_SPUL0_26_to_GND_or_DIF ); //disconnect the Low side of the SPU from ground

	maton(MTXI1_GP, MTXO2_GP, TRUE); //Going to force the low side of the SPU to be connected to the APU on page 1

	apu12set( CB_APU18_GP, APU12_FV, 0.5, APU12_10V, APU12_10MA, APU12_PIN_TO_VI ); //Float the low side of SPU0 to 0.5V

	sp100set( SA_SPUA_GP, SP_FV, 0.5, SP_30V, SP_100MA ); //Force SPU OP AMP input to be 1V from the 0.5 being forced on the high side and the 0.5 from the floating low side
	lwait( 1 MSEC );
	qmsset( QMSB_GP, QMS_2V, QMS_10KHZ );
	qmsmv( QMSB_GP, QMS_PREC, 10, 13.0 );		//Measure OP AMP output with QMSB, will verify CBIT39, CBIT40, and  Should measure about 1V
	groupgetresults( LBC_results, NUM_SITES );
	bc.LBC_LogResultsAll( 1.057,	"KK22A_xK39B_and_xK40",	0.95,		1.05,	"V",	LBC_results, bc.LBCStatus ); //The output of the OP AMP circuit should be about 1V
	qmsset( QMSB_GP, QMS_OFF, QMS_10KHZ );		

	cbitopen(	CBIT_40_Connect_QMS_to_output_of_the_differential_OP_AMP );
	cbitclose(	CBIT_47_Connect_output_of_differential_OP_AMP_to_PWM,
				CBIT_41_Connect_APU_to_PWM );
	gprclosem(	GPM5_Connect_MPU_to_PWM );

	mpuset( MPU_GP, MPU_FI_HI_CHAN, MPU_10V_4MA, 0.0, dUpperClamp, dLowerClamp ); //Force 0 current to measure the voltage coming out of the OPAMP
	mpumv( MPU_GP, 16, 10.0 ); //measure voltage from the output of the opamp
	groupgetresults( LBC_results, NUM_SITES );
	bc.LBC_LogResultsAll( 1.058,	"xK39, xK47, xK41, xKM5",	0.95,		1.05,	"V",	LBC_results, bc.LBCStatus );
	mpuset( MPU_GP, MPU_OFF, MPU_10V_4MA, 0.0, dUpperClamp, dLowerClamp );

	sp100set( SA_SPUA_GP, SP_OFF, 0.0, SP_30V, SP_100MA );
	apu12set( CB_APU18_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI ); //Turn off the APU

	matoff(MTXI1_GP, MTXO2_GP, TRUE);
	gpropenk(	GPK22_SPUL0_26_to_GND_or_DIF ); //disconnect the Low side of the SPU from ground
	cbitopen(	CBIT_39_Connect_SPUs_to_input_buffers_and_QMS_to_the_buffers,  //Connect SPU to the OP AMP input
				CBIT_40_Connect_QMS_to_output_of_the_differential_OP_AMP, 
				CBIT_34_Connect_APUs_to_CA_CB_and_CC ); //Connect the APU to the MTX for the low side of the SPU

	//Page 5
	//CAPS
	apu12set( LSCOMPIN_OUTB_APU11_GP, APU12_FV, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI ); // empty the voltage out of the caps
	lwait( 5 MSEC ); //Give the caps enough time to discharged
	apu12set( LSCOMPIN_OUTB_APU11_GP, APU12_FI, 0.01, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	apu12mv( LSCOMPIN_OUTB_APU11_GP, 500, 13.0);
	namearray( "xC42", NAMEARRAY_SP100_VADC, LSCOMPIN_OUTB_APU11_GP, 1 );	
	apu12set( LSCOMPIN_OUTB_APU11_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );

	average( "xC42", 100, 100 );
	groupgetresults( V1, NUM_SITES );
	average( "xC42", 400, 400 );
	groupgetresults( V2, NUM_SITES );

	FOR_EACH_SITE( bc.site )
		LBC_results[bc.site].value = (0.01e-3 * (((400-100) * 13e-6)/(V2[bc.site].value - V1[bc.site].value)))*1e6;

	bc.LBC_LogResultsAll( 2.009, "xC42_APU", 0.085 , 0.115, "uF", LBC_results, bc.LBCStatus); // all of the caps should be collectively 100nF

	apu12set( LOOP_APU21_GP, APU12_FV, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI ); //Set the current going into xR54 to be 0.1mA
	lwait( 5 MSEC ); //Give the caps enough time to discharged
	apu12set( LOOP_APU21_GP, APU12_FI, 0.01, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	apu12mv( LOOP_APU21_GP, 500, 13.0);
	namearray( "xC43", NAMEARRAY_SP100_VADC, LSCOMPIN_OUTB_APU11_GP, 1 );	
	apu12set( LOOP_APU21_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );

	average( "xC43", 100, 100 );
	groupgetresults( V1, NUM_SITES );
	average( "xC43", 400, 400 );
	groupgetresults( V2, NUM_SITES );

	FOR_EACH_SITE( bc.site )
		LBC_results[bc.site].value = (0.01e-3 * (((400-100) * 13e-6)/(V2[bc.site].value - V1[bc.site].value)))*1e6;

	bc.LBC_LogResultsAll( 2.009, "xC43_APU", 0.085 , 0.115, "uF", LBC_results, bc.LBCStatus); // all of the caps should be collectively 100nF

	//GP Relays
	//OUTA
	gprclosek(	GPK1_GPBUF_FGBUF_OUTXBUF ); //Set the GPBUF to come out of OUTABUF
	cbitclose(	CBIT_8_Disconnect_OUTX_from_buffers_to_use_other_resources,
				CBIT_51_Connect_SPU_to_VBB2_and_SPU_to_LSS2_and_APU_to_OUTA );

	//From page 3
	apu12set( MOSI_OUTA_APU10_GP, APU12_FV, 1.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI ); //Send 1V through 1R34 and 1R35 to be measured by the DPIN
	dpinviset( "GPBUF", DPIN_FI, 0.0, DPIN_8V, DPIN_32MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );
	lwait ( 5 MSEC );
	dpinmv( "GPBUF", 16, 13.0, MS_ALL );
	dpinviset( "GPBUF", DPIN_OFF, 0.0, DPIN_8V, DPIN_32MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );
	groupgetresults( LBC_results, NUM_SITES );
	bc.LBC_LogResultsAll( 1.059,	"OUTA_xkk1, xKK2",	0.95,		1.05,	"V",	LBC_results, bc.LBCStatus ); //Should be about 1V, V = 0.1mA * 10KOhms
	apu12set( MOSI_OUTA_APU10_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI ); //Turn APU back off

	//OUTB
	cbitopen(	CBIT_51_Connect_SPU_to_VBB2_and_SPU_to_LSS2_and_APU_to_OUTA ); //Disconnect from APU from OUTA
	cbitclose(	CBIT_52_Connect_APU_to_VBB2_and_QMS_to_LSS2_and_APU_to_OUTB ); //Connect APU to OUTB to check DPIN
	gprclosek(	GPK2_GPBUF_OUTABUF_OUTXBUF ); //Set the GPBUF to go to OUTB or OUTC BUF

	apu12set( ROSC_APU5_GP, APU12_FV, 1.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI ); //Send 1V through 1R39 and 1R40 to be measured by the DPIN
	dpinviset( "GPBUF", DPIN_FI, 0.0, DPIN_8V, DPIN_32MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );
	lwait ( 5 MSEC );
	dpinmv( "GPBUF", 16, 13.0, MS_ALL );
	dpinviset( "GPBUF", DPIN_OFF, 0.0, DPIN_8V, DPIN_32MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );
	groupgetresults( LBC_results, NUM_SITES );
	bc.LBC_LogResultsAll( 1.060,	"OUTB_xkk1, xKK2, xKK3",	0.95,		1.05,	"V",	LBC_results, bc.LBCStatus ); //Should be about 1V, V = 0.1mA * 10KOhms	
	apu12set( ROSC_APU5_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI ); //Turn APU back off

	cbitopen(	CBIT_52_Connect_APU_to_VBB2_and_QMS_to_LSS2_and_APU_to_OUTB ); //Disconnect APU to OUTB
	//OUTC

	cbitclose(	CBIT_53_Connect_QMS_to_VBB2_and_APU_to_OUTC ); //Connect APU to OUTC to check DPIN
	gprclosek(	GPK3_GPBUF_OUTBBUF_OUTCBUF ); //Set the GPBUF to come out of OUTCBUF

	apu12set( SENP_OUTC_APU12_GP, APU12_FV, 1.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI ); //Send 1V through 1R44 and 1R45 to be measured by the DPIN
	dpinviset( "GPBUF", DPIN_FI, 0.0, DPIN_8V, DPIN_32MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );
	lwait ( 5 MSEC );
	dpinmv( "GPBUF", 16, 13.0, MS_ALL );
	dpinviset( "GPBUF", DPIN_OFF, 0.0, DPIN_8V, DPIN_32MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );
	groupgetresults( LBC_results, NUM_SITES );
	bc.LBC_LogResultsAll( 1.061,	"OUTC_xkk1, xKK2, xKK3",	0.95,		1.05,	"V",	LBC_results, bc.LBCStatus ); //Should be about 1V, V = 0.1mA * 10KOhms	
	apu12set( SENP_OUTC_APU12_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI ); //Turn APU back off

	cbitopen(	CBIT_53_Connect_QMS_to_VBB2_and_APU_to_OUTC ); //Connect APU to OUTC to check DPIN
	gpropenk(	GPK1_GPBUF_FGBUF_OUTXBUF,
				GPK2_GPBUF_OUTABUF_OUTXBUF,
				GPK3_GPBUF_OUTBBUF_OUTCBUF ); //Set the GPBUF to come out of OUTCBUF

	////test1
	//FOR_EACH_SITE( bc.site )
	//	LBC_results[bc.site].value = 8;
	//lwait(1);
	////datalog all sites
	////                 Test#    Description			LLimit		ULimit	Unit	Results
	//bc.LBC_LogResultsAll(	1.000,	"LBC_Kxxx_Kyyy_Rzzz",	5.05,		10.05,	"V",	LBC_results, bc.LBCStatus);

	////test2
	//FOR_EACH_SITE( bc.site )
	//	LBC_results[bc.site].value = 4.7;
	////datalog all sites
	////                 Test#    Description			LLimit		ULimit	Unit	Results
	//bc.LBC_LogResultsAll(	2.000,	"LBC_Kxxx_Czzz",	2.05,		5.05,	"uF",	LBC_results, bc.LBCStatus);


	////test3
	//FOR_EACH_SITE( bc.site )
	//{
	//	result = 2.5;
	//	//datalog 1 site at a time
	//	//                 Test#    Description			LLimit	ULimit	UnitResults  site
	//	bc.LBC_LogResults(	2.001,	"LBC_Kzzz_APUzzz_Rxyz",	2.05,		5.05,	"ohm",	result, bc.site, bc.LBCStatus);
	//}



	/////////////////////////////////////////////////////////////////
	//                   End of Tests                              //
	/////////////////////////////////////////////////////////////////

	///////////////////////////////////////////////////////////////////
	////                 Board Diag Result Message window            //
	///////////////////////////////////////////////////////////////////
	
	bc.BoardDiagnostic_Complete(bc.LBCStatus);


	return;
}


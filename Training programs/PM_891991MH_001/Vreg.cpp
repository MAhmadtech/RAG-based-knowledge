#include	"includes.h"

// Test Function: Vreg
ETS_PRGFLOW_FUNC Vreg( int DSIndex, LPCTSTR TestLabel )
{
	int _DSIndex = DSIndex;
	char* testName = ConvertTestLabeltoChar(TestLabel);

	if( location == PROBETEST && probe_pass == POSTBAKE )
		return		( msSiteStat( MS_ALL ) );

	if( location == PACKAGETEST && temperature == ROOM && limits == FT_LIMITS  && !force_trim_pass )
		return		( msSiteStat( MS_ALL ) );

	CPP_TT_LOGGING_v2(1, 1, _DSIndex,testName); //start TestTime Logging

    SetTestNumber( TestNmbr[DSIndex] );
    SetSubTestNumber( SubTestNmbr[DSIndex] );
	
	if (0)        //GetUserSwitch(GP5) )
	{
		lwait(1000 MS);
	}

	if( stop_on_break )
		lwait(1 );
	
	//int doubler_vbbs = 2;
	//int vbb_idx;
	int	site, i;
	double	vbb = 4.5;
	int	start[] = { 79,		//Vrg=1,	VBB=4.5,	Vreg=0mA
					179,	//						Vreg=-15mA
					284,	//			VBB=6.0,	Vreg=0mA
					384,	//						Vreg=-15mA
					484,	//						Vreg=-20mA
					594,	//			VBB=7.5,	Vreg=0mA
					694,	//						Vreg=-20mA
					794,	//						Vreg=-23mA
					904,	//			VBB=9.0,	Vreg=0mA
					1004,	//						Vreg=-23mA
					1104,	//						Vreg=-33mA
					1224,	//			VBB=12.0,	Vreg=0mA
					1324,	//						Vreg=-33mA
					1464,	//			VBB=50.0,	Vreg=0mA
					1564,	//						Vreg=-33mA
					1779,	//Vrg=0,	VBB=4.5,	Vreg=0mA
					1879,	//						Vreg=-15mA
					1984,	//			VBB=6.0,	Vreg=0mA
					2084,	//						Vreg=-15mA
					2184,	//						Vreg=-20mA
					2294,	//			VBB=7.5,	Vreg=0mA
					2394,	//						Vreg=-20mA
					2494,	//						Vreg=-30mA
					2604,	//			VBB=8.5,	Vreg=0mA
					2704,	//						Vreg=-30mA
					2804,	//						Vreg=-35mA
					2924,	//			VBB=12.0,	Vreg=0mA
					3024,	//						Vreg=-35mA
					3164,	//			VBB=50.0,	Vreg=0mA
					3264 };	//						Vreg=-35mA
	int	stop[] =  { 100,	//Vrg=1,	VBB=4.5,	Vreg=0mA
					200,	//						Vreg=-15mA
					305,	//			VBB=6.0,	Vreg=0mA
					405,	//						Vreg=-15mA
					505,	//						Vreg=-20mA
					615,	//			VBB=7.5,	Vreg=0mA
					715,	//						Vreg=-20mA
					815,	//						Vreg=-23mA
					925,	//			VBB=9.0,	Vreg=0mA
					1025,	//						Vreg=-23mA
					1125,	//						Vreg=-33mA
					1245,	//			VBB=12.0,	Vreg=0mA
					1345,	//						Vreg=-33mA
					1485,	//			VBB=50.0,	Vreg=0mA
					1585,	//						Vreg=-33mA
					1800,	//Vrg=0,	VBB=4.5,	Vreg=0mA
					1900,	//						Vreg=-15mA
					2005,	//			VBB=6.0,	Vreg=0mA
					2105,	//						Vreg=-15mA
					2205,	//						Vreg=-20mA
					2315,	//			VBB=7.5,	Vreg=0mA
					2415,	//						Vreg=-20mA
					2515,	//						Vreg=-30mA
					2625,	//			VBB=8.5,	Vreg=0mA
					2725,	//						Vreg=-30mA
					2825,	//						Vreg=-35mA
					2945,	//			VBB=12.0,	Vreg=0mA
					3045,	//						Vreg=-35mA
					3185,	//			VBB=50.0,	Vreg=0mA
					3285 };	//						Vreg=-35mA	
	int	skip[] = {  1, 0, 1, 0, 2, 1, 0, 2, 1, 0, 2, 1, 0, 4, 0, 
					1, 0, 1, 0, 2, 1, 0, 2, 1, 0, 2, 1, 0, 4, 0 };   //datalogs to skip
	RESULTS_STR	results[NUM_SITES], max_current[NUM_SITES];
	
	/*double lowest_voltage[2][2];
	double mid_low_voltage[2][2];
	double mid_high_voltage[2][2];
	double highest_voltage[2][4];*/

//	double current[2][4];

	//RESULTS_STR /*ibb[NUM_SITES],*/
	//			lowest_vreg_results_noload[2][NUM_SITES],
	//			lowest_vreg_results_load[2][NUM_SITES],
	//			mid_low_voltage_vreg_results_noload[2][NUM_SITES],
	//			mid_low_voltage_vreg_results_load[2][NUM_SITES],
	//			mid_high_voltage_vreg_results_noload[2][NUM_SITES],
	//			mid_high_voltage_vreg_results_load[3][NUM_SITES],
	//			highest_voltage_vreg_results_noload[4][NUM_SITES],
	//			highest_voltage_vreg_results_load[4][NUM_SITES];

	
	/*lowest_voltage[0][0]	=	5.5;
	lowest_voltage[0][1]	=	6.0;
	lowest_voltage[1][0]	=	5.5;
	lowest_voltage[1][1]	=	6.0;

	mid_low_voltage[0][0]	=	6.0;
	mid_low_voltage[0][1]	=	7.5;
	mid_low_voltage[1][0]	=	6.0;
	mid_low_voltage[1][1]	=	7.5;

	mid_high_voltage[0][0]	=	7.5;
	mid_high_voltage[0][1]	=	9.5;
	mid_high_voltage[1][0]	=	7.5;
	mid_high_voltage[1][1]	=	8.5;

	highest_voltage[0][0]	=	9.0;
	highest_voltage[0][1]	=	12.0;
	highest_voltage[0][2]	=	15.0;
	highest_voltage[0][3]	=	50.0;

	highest_voltage[1][0]	=	8.5;
	highest_voltage[1][1]	=	12.0;
	highest_voltage[1][2]	=	15.0;
	highest_voltage[1][3]	=	50.0;*/

	//if(location == PROBETEST )	//reduce current for probe testing, probe is not kelvin
	//{
	//	current[0][0] = -8;	
	//	current[0][1] = -13;
	//	current[0][2] = -15;
	//	current[0][3] = -15;

	//	current[1][0] = -8;
	//	current[1][1] = -13;
	//	current[1][2] = -15;
	//	current[1][3] = -15;
	//}
	//else
	//{
	/*	current[0][0] = -5;	
		current[0][1] = -13;
		current[0][2] = -23;
		current[0][3] = -33;
				
		current[1][0] = -8;
		current[1][1] = -13;
		current[1][2] = -30;
		current[1][3] = -35;*/
	/*}*/

	///////////////////////////////////////////
	//	                         H H H
	//	                         A B C  R
	//	                       E |L|L|L S
	//                         N |A|B|C T
	dpinforce("ParallelPins", "- ------ 0", DIG_HI, DIG_LO, MS_ALL );	// Sleep 

	sp100setcapload( SPU3_UP4_VBB_S1_GP, SP_FV, 0.0, SP_100V, SP_100MA, 2 );
	lwait(1 MS );

	cbitclose(	C7_2p2UF_to_BLEEDER_or_VBB,		// 2.2 uf cap on VBB, VREG
				C11_2p2UF_to_BLEEDER_or_VREG );
	cbitopen(	C10_CSxM_to_AGND_or_APU );
	lwait(3 MS);

	maton( MTX_SPU2H_GP,MTX0_VREG_GP , FALSE );

	lwait(2 MS);

	sp100set( SPU3_UP4_VBB_S1_GP, SP_FVAWG, vbb, SP_100V, SP_500MA );
	sp100set( SPU2_MTX_VREG_UP3_CC_GP, SP_FIAWG, 0.0, SP_30V, SP_100MA );
	
	sp100awgselect( SPU3_UP4_VBB_S1_GP, VREG_VBB_AWG );
	sp100awgselect( SPU2_MTX_VREG_UP3_CC_GP, VREG_LOAD_AWG );
	dspmode( SPU2_MTX_VREG_UP3_CC_GP, DSP_SP100, SP100_VON );
	sp100adcmode( SPU2_MTX_VREG_UP3_CC_GP , SP_MV_1X, SP_MI_OFF,1 );
	
	mcuconnect( MCU_CH0, "GROUP%d, GROUP%d", SPU3_UP4_VBB_S1_GP, SPU2_MTX_VREG_UP3_CC_GP );
	
	///////////////////////////////////////////
	//	                         H H H
	//	                         A B C  R
	//	                       E |L|L|L S
	//                         N |A|B|C T
	dpinforce("ParallelPins", "- ------ 1", DIG_HI, DIG_LO, MS_ALL );	// Wake 
	lwait(2 MS);
	
	FOR_EACH_SITE( site )
	{
		payload[site] = VRG_11V | VPT_PHASE_DEFAULT /*| VIO_setting*/;
	}
	serial_write( CONFIG_6, payload, CUSTOMER_WRITE );
	
	lwait(2 MS);

	/////*if(cas == A891991_3 )*/
	////	mcurun( VREG_SEQ, "Vreg_Load" );
	/////*else
	////	mcurun( VREG_SEQ, "Vreg_Load_5V" );*/

	////
	////namearray( "Vreg_Data", NAMEARRAY_SP100_VADC_DSP, SPU2_MTX_VREG_UP3_CC_GP, 1 );
	////
	////for( i=0; i<30; i++ )
	////{
	////	if( skip[i]!=0 )
	////	{
	////		DSIndex+=skip[i];
	////		SetSubTestNumber(SubTestNmbr[DSIndex]);
	////	}
	////	
	////	dspaverage( "Vreg_Data", start[i], stop[i] );
	////	groupgetresults( results, NUM_SITES );
	////	msLogResultAll( DSIndex++, results );
	////	if(fastBin()) return( msSiteStat( MS_ALL ) );
	////}


	mcurun( VREG_SEQ, MCU_NODIGITAL, 1  );
	namearray( "Vreg_Data", NAMEARRAY_SP100_VADC_DSP, SPU2_MTX_VREG_UP3_CC_GP, 1 );
	
	for( i=0; i<15; i++ )
	{
		if( skip[i]!=0 )
		{
			DSIndex+=skip[i];
			SetSubTestNumber(SubTestNmbr[DSIndex]);
		}
		
		dspaverage( "Vreg_Data", start[i], stop[i] );
		groupgetresults( results, NUM_SITES );
		msLogResultAll( DSIndex++, results );
	}
	
	FOR_EACH_SITE( site )
	{
		payload[site] = VRG_8V | VPT_PHASE_DEFAULT /*| VIO_setting*/;
	}
	serial_write( CONFIG_6, payload, CUSTOMER_WRITE );
	
	lwait(5 MS);
	mcurun( VREG_SEQ, MCU_NODIGITAL, 1  );
	namearray( "Vreg_Data", NAMEARRAY_SP100_VADC_DSP, SPU2_MTX_VREG_UP3_CC_GP, 1 );

	for( i=0; i<15; i++ )
	{
		if( skip[i]!=0 )
		{
			DSIndex+=skip[i];
			SetSubTestNumber(SubTestNmbr[DSIndex]);
		}
		
		dspaverage( "Vreg_Data", start[i], stop[i] );
		groupgetresults( results, NUM_SITES );
		msLogResultAll( DSIndex++, results );
		
	}
	if(fastBin()) return( msSiteStat( MS_ALL ) );
	mcuconnect( MCU_CHLOFF, "GROUP%d, GROUP%d", SPU3_UP4_VBB_S1_GP, SPU2_MTX_VREG_UP3_CC_GP );

	////FOR_EACH_SITE( site )
	////{
	////	payload[site] = VRG_8V | VPT_PHASE_DEFAULT/* | VIO_setting*/;
	////}
	////serial_write( CONFIG_6, payload, CUSTOMER_WRITE );

	////lwait(7 MS );

	sp100setcapload( SPU3_UP4_VBB_S1_GP, SP_FV, VBB_MIN, SP_100V, SP_500MA, 5 );	//4.5V
	lwait(10 MS );
	sp100set( SPU2_MTX_VREG_UP3_CC_GP, SP_FV, 7.6, SP_30V, SP_100MA );
	lwait(1 MS );
	sp100mi( SPU2_MTX_VREG_UP3_CC_GP, SP_MV_1X, SP_MI_1X, 21, 13.0 );
	groupgetresults( max_current, NUM_SITES );
	sp100set( SPU2_MTX_VREG_UP3_CC_GP, SP_STANDBY, 7.5, SP_30V, SP_100MA );
	lwait(1 MS );
	msLogResultAll( DSIndex++, max_current );

	if( GetUserSwitch(GP2))	//char only
	{
		sp100setcapload( SPU3_UP4_VBB_S1_GP, SP_FV, 6.0, SP_100V, SP_500MA, 5 );	//6V
		lwait(1 MS );
		sp100set( SPU2_MTX_VREG_UP3_CC_GP, SP_FV, 7.6, SP_30V, SP_100MA );
		lwait(1 MS );
		sp100mi( SPU2_MTX_VREG_UP3_CC_GP, SP_MV_1X, SP_MI_1X, 21, 13.0 );
		groupgetresults( max_current, NUM_SITES );
		sp100set( SPU2_MTX_VREG_UP3_CC_GP, SP_STANDBY, 7.5, SP_30V, SP_100MA );
		lwait(1 MS );
		msLogResultAll( DSIndex++, max_current );

		sp100setcapload( SPU3_UP4_VBB_S1_GP, SP_FV, 7.5, SP_100V, SP_500MA, 5 );	//7.5V
		lwait(1 MS );
		sp100set( SPU2_MTX_VREG_UP3_CC_GP, SP_FV, 7.6, SP_30V, SP_100MA );
		lwait(1 MS );
		sp100mi( SPU2_MTX_VREG_UP3_CC_GP, SP_MV_1X, SP_MI_1X, 21, 13.0 );
		groupgetresults( max_current, NUM_SITES );
		sp100set( SPU2_MTX_VREG_UP3_CC_GP, SP_STANDBY, 7.5, SP_30V, SP_100MA );
		lwait(1 MS );
		msLogResultAll( DSIndex++, max_current );

		sp100setcapload( SPU3_UP4_VBB_S1_GP, SP_FV, 8.5, SP_100V, SP_500MA, 5 );	//8.5V
		lwait(1 MS );
		sp100set( SPU2_MTX_VREG_UP3_CC_GP, SP_FV, 7.6, SP_30V, SP_100MA );
		lwait(1 MS );
		sp100mi( SPU2_MTX_VREG_UP3_CC_GP, SP_MV_1X, SP_MI_1X, 21, 13.0 );
		groupgetresults( max_current, NUM_SITES );
		sp100set( SPU2_MTX_VREG_UP3_CC_GP, SP_STANDBY, 7.5, SP_30V, SP_100MA );
		lwait(1 MS );
		msLogResultAll( DSIndex++, max_current );
	}
	else
	{
		DSIndex+=3;
		SetSubTestNumber( SubTestNmbr[DSIndex] );
	}


	sp100setcapload( SPU3_UP4_VBB_S1_GP, SP_FV, 12, SP_100V, SP_500MA, 5 );	//4.5V
	lwait(3 MS );
	sp100set( SPU2_MTX_VREG_UP3_CC_GP, SP_FV, 7.6, SP_30V, SP_100MA );
	lwait(1 MS );
	sp100mi( SPU2_MTX_VREG_UP3_CC_GP, SP_MV_1X, SP_MI_1X, 21, 13.0 );
	groupgetresults( max_current, NUM_SITES );
	sp100set( SPU2_MTX_VREG_UP3_CC_GP, SP_STANDBY, 7.5, SP_30V, SP_100MA );
	lwait(1 MS );
	msLogResultAll( DSIndex++, max_current );

	if( GetUserSwitch(GP2))	//char only
	{
		sp100setcapload( SPU3_UP4_VBB_S1_GP, SP_FV, 15, SP_100V, SP_500MA, 5 );	//4.5V
		lwait(1 MS );
		sp100set( SPU2_MTX_VREG_UP3_CC_GP, SP_FV, 7.6, SP_30V, SP_100MA );
		lwait(1 MS );
		sp100mi( SPU2_MTX_VREG_UP3_CC_GP, SP_MV_1X, SP_MI_1X, 21, 13.0 );
		groupgetresults( max_current, NUM_SITES );
		sp100set( SPU2_MTX_VREG_UP3_CC_GP, SP_STANDBY, 7.5, SP_30V, SP_100MA );
		lwait(1 MS );
		msLogResultAll( DSIndex++, max_current );
	}
	else
	{
		DSIndex++;
		SetSubTestNumber( SubTestNmbr[DSIndex] );
	}

	FOR_EACH_SITE( site )
	{
		payload[site] = VRG_11V | VPT_PHASE_DEFAULT /*| VIO_setting*/;
	}
	serial_write( CONFIG_6, payload, CUSTOMER_WRITE );

	lwait(7 MS );

	sp100setcapload( SPU3_UP4_VBB_S1_GP, SP_FV, VBB_MIN, SP_100V, SP_500MA, 5 );	//4.5V
	lwait(7 MS );
	sp100set( SPU2_MTX_VREG_UP3_CC_GP, SP_FV, 7.6, SP_30V, SP_100MA );
	lwait(1 MS );
	sp100mi( SPU2_MTX_VREG_UP3_CC_GP, SP_MV_1X, SP_MI_1X, 21, 13.0 );
	groupgetresults( max_current, NUM_SITES );
	sp100set( SPU2_MTX_VREG_UP3_CC_GP, SP_STANDBY, 7.5, SP_30V, SP_100MA );
	lwait(1 MS );
	msLogResultAll( DSIndex++, max_current );

	if( GetUserSwitch(GP2))	//char only
	{
		sp100setcapload( SPU3_UP4_VBB_S1_GP, SP_FV, 6.0, SP_100V, SP_500MA, 5 );	//4.5V
		lwait(1 MS );
		sp100set( SPU2_MTX_VREG_UP3_CC_GP, SP_FV, 8.0, SP_30V, SP_100MA );
		lwait(1 MS );
		sp100mi( SPU2_MTX_VREG_UP3_CC_GP, SP_MV_1X, SP_MI_1X, 21, 13.0 );
		groupgetresults( max_current, NUM_SITES );
		sp100set( SPU2_MTX_VREG_UP3_CC_GP, SP_STANDBY, 7.5, SP_30V, SP_100MA );
		lwait(1 MS );
		msLogResultAll( DSIndex++, max_current );

		sp100setcapload( SPU3_UP4_VBB_S1_GP, SP_FV, 7.5, SP_100V, SP_500MA, 5 );	//4.5V
		lwait(1 MS );
		sp100set( SPU2_MTX_VREG_UP3_CC_GP, SP_FV, 9.1, SP_30V, SP_100MA );
		lwait(1 MS );
		sp100mi( SPU2_MTX_VREG_UP3_CC_GP, SP_MV_1X, SP_MI_1X, 21, 13.0 );
		groupgetresults( max_current, NUM_SITES );
		sp100set( SPU2_MTX_VREG_UP3_CC_GP, SP_STANDBY, 7.5, SP_30V, SP_100MA );
		lwait(1 MS );
		msLogResultAll( DSIndex++, max_current );

		sp100setcapload( SPU3_UP4_VBB_S1_GP, SP_FV, 9.0, SP_100V, SP_500MA, 5 );	//4.5V
		lwait(1 MS );
		sp100set( SPU2_MTX_VREG_UP3_CC_GP, SP_FV, 9.1, SP_30V, SP_100MA );
		lwait(1 MS );
		sp100mi( SPU2_MTX_VREG_UP3_CC_GP, SP_MV_1X, SP_MI_1X, 21, 13.0 );
		groupgetresults( max_current, NUM_SITES );
		sp100set( SPU2_MTX_VREG_UP3_CC_GP, SP_STANDBY, 7.5, SP_30V, SP_100MA );
		lwait(1 MS );
		msLogResultAll( DSIndex++, max_current );
	}
	else
	{
		DSIndex+=3;
		SetSubTestNumber( SubTestNmbr[DSIndex] );
	}

	sp100setcapload( SPU3_UP4_VBB_S1_GP, SP_FV, 12, SP_100V, SP_500MA, 5 );	//4.5V
	lwait(1 MS );
	sp100set( SPU2_MTX_VREG_UP3_CC_GP, SP_FV, 9.1, SP_30V, SP_100MA );
	lwait(1 MS );
	sp100mi( SPU2_MTX_VREG_UP3_CC_GP, SP_MV_1X, SP_MI_1X, 21, 13.0 );
	groupgetresults( max_current, NUM_SITES );
	sp100set( SPU2_MTX_VREG_UP3_CC_GP, SP_STANDBY, 7.5, SP_30V, SP_100MA );
	lwait(1 MS );
	msLogResultAll( DSIndex++, max_current );

	if( GetUserSwitch(GP2))	//char only
	{
		sp100setcapload( SPU3_UP4_VBB_S1_GP, SP_FV, 15, SP_100V, SP_500MA, 5 );	//4.5V
		lwait(1 MS );
		sp100set( SPU2_MTX_VREG_UP3_CC_GP, SP_FV, 9.1, SP_30V, SP_100MA );
		lwait(1 MS );
		sp100mi( SPU2_MTX_VREG_UP3_CC_GP, SP_MV_1X, SP_MI_1X, 21, 13.0 );
		groupgetresults( max_current, NUM_SITES );
		sp100set( SPU2_MTX_VREG_UP3_CC_GP, SP_STANDBY, 7.5, SP_30V, SP_100MA );
		lwait(1 MS );
		msLogResultAll( DSIndex++, max_current );	
	}
	else
	{
		DSIndex++;
		SetSubTestNumber( SubTestNmbr[DSIndex] );
	}

	sp100adcmode( SPU2_MTX_VREG_UP3_CC_GP, SP_MV_OFF, SP_MI_OFF,1 );
	dspmode( SPU2_MTX_VREG_UP3_CC_GP, DSP_SP100, SP100_OFF );

	///////////////////////////////////////////
	//	                         H H H
	//	                         A B C  R
	//	                       E |L|L|L S
	//                         N |A|B|C T
	dpinforce("ParallelPins", "- ------ 0", DIG_HI, DIG_LO, MS_ALL );	// Wake 

	sp100setcapload( SPU3_UP4_VBB_S1_GP, SP_FV, 0.0, SP_100V, SP_500MA, 3 );
	lwait(10 MS);// DO NOT REDUCE
	sp100set( SPU2_MTX_VREG_UP3_CC_GP, SP_FV, 1.0, SP_30V, SP_100MA );
	lwait(1 MS);// discharge the caps 
	sp100set( SPU2_MTX_VREG_UP3_CC_GP, SP_FV, 0.0, SP_30V, SP_100MA );
	lwait(1 MS);// discharge the caps 
	sp100set( SPU2_MTX_VREG_UP3_CC_GP, SP_OFF, 0.0, SP_30V, SP_100MA );
	

// Clean up
	
	cbitopen(	C7_2p2UF_to_BLEEDER_or_VBB,		// 2.2 uf cap on VBB, VREG
				C11_2p2UF_to_BLEEDER_or_VREG );
	matoff( MTX_SPU2H_GP,MTX0_VREG_GP , FALSE );
		
	lwait(3 MS );
	sp100set( SPU3_UP4_VBB_S1_GP, SP_FV, VBB_MIN, SP_100V, SP_100MA );

	CPP_TT_LOGGING_v2(1, 0, _DSIndex, testName); //stop TestTime Logging
	delete[] testName; testName = NULL; // Good practice to prevent dangling pointers.

	return( msSiteStat( MS_ALL ) );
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
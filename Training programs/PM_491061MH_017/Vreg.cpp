#include	"includes.h"

// TTR/GRR Notes:
//
//	1)	Check all measurements for stability; perhaps delay sampling if needed, captureing only 30 of the 50 points?
//	2)	Speed-up/slow-down the AWG clock for TTR vs GRR
//	3)	Check for spikes!  Scope showed some short rising VBB voltages at the end (could be from OnTestCompletion())
//	4)	Debug 'Which_Plot' (not done for short-term goal of getting 10 samples out next week)
//	5)	Debug/try DSP and compare test-time

#define		USE_DSP		FALSE
#define		TTR			FALSE

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//	Supply & Reference: Regulators/Vreg functional...
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//																																	VBB 	Vreg	VCP 	VIO 	OOR 	Test Mode(s)			Stimulus									  Monitor
//	DATASHEET PARAMETER		   SYMBOL	TEST CONDITIONS					MIN	TYP	MAX	UNITS		Test Name					Type	Level	level	level	level	level	used					Pin			Stimulous Description				Pin		Monitor Output
//	-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//	VREG Output voltage			VREG														Vreg_10mA_VBB4p5V				CAS		4.5				float	3		3		n\a						VBB\Vreg	AWG VBB and Vreg Current			Vreg	Measure Voltage	
//										5.5V<VBB<=7.5V, IVREG=0 to 32mA	11	13	14.5	V	Vreg_32mA_VBB5p5V				CAS		5.5																														
//										VBB>7.5V, IVREG=40mA			11	13	14.5	V	Vreg_40mA_VBB7p5V				CAS		7.5										
//																							Vreg_40mA_VBB12V				CAS		12										
//																							Vreg_40mA_VBB50V				CAS		50										
//	-- 49106 ----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//	VCP Voltage					VCP		VCP=VVCP-VBB, ICP=15mA, 		9.5	 -	15.2	V	VCP_15mA_VBB4p5V				LL		4.5   	15.5			3		3		n\a						VCP			AWG VBB and VCP Current				VCP		Measure Voltage	
//										VREG>=11V											VCP_15mA_VBB5p5V				CAS		5.5																														
//																							VCP_15mA_VBB12V					CAS		12										
//																							VCP_15mA_VBB50V					CAS		50										
//	-- 49107 ----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//	VCP Voltage					VCP		VCP=VVCP-VBRG, ICP=14mA,		9.5	 -	15.2	V	VCP_14mA_VBB4p5V				LL		4.5   	15.5			3		3		n\a						VCP			AWG VBB and VCP Current				VCP		Measure Voltage	
//										VREG>=11V											VCP_14mA_VBB5p5V				CAS		5.5																														
//																							VCP_14mA_VBB12V					CAS		12										
//																							VCP_14mA_VBB50V					CAS		50										
//	-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

//	Potential for this module?
//	-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
//	Core logic supply voltage	VDD		VIO >= 3V						2.5	 -	3.3		V	VPOSD_Core_Voltage_VIO3V		CAS		12		float	float	3		3		tm_vposa_atb 			SPI			Write Testmode for VPOSA and VPOSD	SDO		Measure Voltage for VPOSA and VPOSD	
//																							VPOSD_Core_Voltage_VIO5p5V														tm_vposd_atb

// New names for this module's use of the configurable resources...
//	(static so the array-names can be reused in other modules)
static namesetEntry_t	names106[] = 
{
	{ NAME_SP100,	SPU_C_SPU_GP,	"Vcp"		},
	{ NAME_SP100,	VREG_SPU_GP,	"Vreg"		},
	{ NAME_SP100,	SPU_A_SPU_GP,	"Ibb"		},
	{ NAME_SP100,	VBB_SPU_GP,		"Vbb"		},
	{ NAME_APU12,	VIO_APU_GP,		"Vio"		},
	{ NAME_APU12,	OOR_APU_GP,		"Voor"		},
	{ NAME_APU12,	ENABLE_APU_GP,	"ENABLE"	}
};

static namesetEntry_t	names107[] = 
{
	{ NAME_SP100,	SPU_C_SPU_GP,	"Vcp"		},
	{ NAME_SP100,	VREG_SPU_GP,	"Vreg"		},
	{ NAME_SP100,	SPU_A_SPU_GP,	"Ibb"		},
	{ NAME_SP100,	VBB_SPU_GP,		"Vbb"		},
	{ NAME_APU12,	RESETN_APU_GP,	"RESETn"	},
	{ NAME_APU12,	ENABLE_APU_GP,	"ENABLE"	}
};

//----------------------------------------------------------------------------------------------------------//	//-------------------------------------------------------------------------------------------------	//
//								C o m b i n a t i o n   S t a t e s											//	//								R e s o u r c e   A s s i g n m e n t								//
//----------------------------------------------------------------------------------------------------------//	//-------------------------------------------------------------------------------------------------	//
//	VBB		VIO	*	VOOR *	VREG 	 VCP	VBRG ^	CS1M/P	EN/RESETn	Measurement/Datalog		  '106 '107	//	//		Pin			Type		Group ID						Comment/Usage						//
//	===		===		====	====    =====	====	======	=========	========================== ===	===	//	//		=======		=======		===========================		=========================			//
//	4.5		 3		 3		 0 mA	  -		4.5		  -			H		Vreg line/load-reg,  0mA	X	 X	//	//		VBB			SPU-B & A	VBB_SPU_GP + 					VBB or VBB/VBRG named SPUx_POWER	//	
//	4.5		 3		 3		10 mA	  -		4.5		  -			H		Vreg line/load-reg, 10mA	X	 X	//	//		VBRG		[VBB]		-								'106 close xK49	(49107 only)		//
//	5.5		 3		 3		32 mA	  -		5.5		  -			H		Vreg line/load-reg, 32mA	X	 X 	//	//		VIO			APU			VIO_APU_GP															//
//	7.5	     3		 3		40 mA	  -		7.5		  -			H		Vreg line/load-reg, 40mA	X	 X 	//	//		VCP			SPU-C		SPU_C_SPU_GP					Differential from VBB/VBRG to VCP	//
//	 12		 3		 3		40 mA	  -		 12		  -			H		Vreg line/load-reg, 40mA	X	 X	//	//		VREG		SPU-D		VREG_SPU_GP															//
//	 50		 3		 3		40 mA	  -		 50		  -			H		Vreg line/load-reg, 40mA	X	 X	//	//		RESETn		APU			RESETN_DIGQTMU_GP				Wake mode		(49107 only)		//
//= = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = //	//		CS1M/P		APU			CS1M_APU_GP/CS1P_APU_GP			VOOR			(49106 only)		//
//	 50		 3		 3		15.5	15 mA	 50		  -			H		Vcp line/load-reg, 15mA		X	 	//	//		SDO			QMS/DIG		SDO_QMS_GP						TM output		(49106 only)		//
//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - //	//		VOOR		APU			OOR_APU_GP						VOOR			(49106 only)		//
//	 50		 3		 3		15.5	14 mA	 50		  -			H		Vcp line/load-reg, 14mA			 X 	//	//		EN			APU			ENABLE_DIGQTMU_GP				Wake mode		(49106 only)		//
//= = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = //	//		SCK			DIG			SCK_DIGQTMU_GP					TM write		(49106 only)		//
//	 12		 3		 3		15.5	15 mA	 12		  -			H		Vcp line/load-reg, 15mA		X	 	//	//		STRn		DIG			STRN_DIGQTMU_GP					TM write		(49106 only)		//
//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - //	//-------------------------------------------------------------------------------------------------	//
//	 12		 3		 3		15.5	14 mA	 12		  -			H		Vcp line/load-reg, 14mA			 X 	//
//= = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = //
//	5.5		 3		 3		15.5	15 mA	5.5		  -			H		Vcp line/load-reg, 15mA		X	 	//
//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - //
//	5.5		 3		 3		15.5	14 mA	5.5		  -			H		Vcp line/load-reg, 14mA			 X 	//
//= = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = //
//	4.5		 3		 3		15.5	15 mA	4.5		  -			H		Vcp line/load-reg, 15mA	 	X	 	//
//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - //
//	4.5		 3		 3		15.5	14 mA	4.5		  -			H		Vcp line/load-reg, 14mA	 		 X 	//
//----------------------------------------------------------------------------------------------------------//
//						* 49106 only			 ^ 49107 only (close CB49)
//

// Test Function: Vreg
ETS_PRGFLOW_FUNC Vreg( int DSIndex, LPCTSTR TestLabel )
{
	int				startPt, endPt;
	SPU_TYPE		VCP_spu = SPU_C_GP;
	RESULTS_STR		Vreg[NUM_SITES];

	if( location == PROBETEST && probe_pass != PREBAKE )
		return( msSiteStat( MS_ALL ) );   

	SetTestNumber( TestNmbr[DSIndex] );

	///////////////////////////////////////////////////////////
	// Entry...
	///////////////////////////////////////////////////////////
	// "Default" state...
	//
	//	* VBB powered by APU @ 12V,   100mA
	//	* VIO	 "        "  @  3V,   100mA		(49106 only)
	//	* OOR	 "        "  @  3V,   100mA		(49106 only)
	//	* VREG   "        "  @ 14.5V, 100mA
	//	* VCP					open
	//	* RESET/POK		  "  @  0V
	//	* VBR tied to			VBB				(49107 only)
	//	* SDO					DPIN, buffered
	//	* SDI/SCK/STRn			DPIN, "Z"
	//  * ENA					DPIN, "Z"
	//  * Hx/Lx					DPIN, "Z"
	//	* DIAG					open
	//	* Sx, LSSx to			GND
	//	* Cx					open
	//	* GHx/GLx				open
	//	* CPx					open
	//	* SxL					open			(49107 only)
	//	* CSxO					open			(49106 only)
	//	* CSxM/CSxP to			GND & shorted	(49106 only)
	//
	// Closed:	xK0, xK1, xK2, xK6, xK16, xK18, xK19, xK20, xK38, xK49, xK57, xK59, xK60, xK63
	//			(all other CBITs open)

	if( product == A491061 )								// Name the resources we're going to be using
		namesetl( names106, _countof(names106) );
	else
		namesetl( names107, _countof(names107) );

	if( product == A491061 )									// 49107 uses RESETn & 49106 uses ENABLE to signal "power-up asleep" mode
		dpinforce( "Enable", "0", DIG_HI, DIG_LO, MS_ALL );
	else
		apu12set( RESETN_APU_GP, APU12_FV, DIG_LO, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );	
	
	apu12set( VREG_APU_GP, APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	if( product == A491061 )
		apu12setcapload( AUX_POWER_106_GP, APU12_FV, 0.0, APU12_10V, APU12_100MA, Tramp( VIO_MIN, 100.0, 0.1), APU12_PIN_TO_VI );
	apu12setcapload( VBB_APU_GP, APU12_FV, 0.0, APU12_30V, APU12_100MA, Tramp( VBB_NOM, 100.0, 2.3 ), APU12_PIN_TO_VI );
	apu12set( VBB_APU_GP, APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

	//Break the connection between Vbb & Vreg and the APUs
	gpropenm( GPM_UP2_APU_GP,
			  GPM_UP4_APU_GP );
	
	// Float SPU-C so it can connect differentially between VBB/VBRG and VCP
	gprclosek( GPK_SPUCTOGNDORDIFF_GP );

	//Connect SPU to Vbb & Vreg
	gprclosem( GPM_UP2_SPUB_GP,
			   GPM_UP4_SPUD_GP );


	if( product == A491061 )									// 49107 uses RESETn & 49106 uses ENABLE to signal "power-up asleep" mode
		dpinforce( "Enable", "1", DIG_HI, DIG_LO, MS_ALL );
	else
		apu12set( RESETN_APU_GP, APU12_FV, DIG_HI, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );	

	static int connections[] =
	{ 
		SPUA_H_MATIN_GP, VBRG_MTX_MAT_GP,						// SPU-A to support VBB/VBRG with extra current
		SPUC_L_MATIN_GP, VBRG_MTX_MAT_GP,						// SPU-C differential from VBB/VBRG...
		SPUC_H_MATIN_GP, VCP_MTX_MAT_GP,						//  ...to VCP
		MAT_LIST_TERMINATE
	};


	DWELL_MARK																									// VREG into 2.2uF cap ~ 5ms to awaken, according to datasheet
	matonl( connections, false );
	mcuconnect( MCU_CH0, "GROUP%d GROUP%d GROUP%d", VREG_SPU_GP, VBB_SPU_GP, VCP_spu );
	DWELL_UNTIL( 3 MSEC );

	sp100set( VBB_SPU_GP, SP_FVAWG, 0.0, SP_100V, SP_100MA );	// We need >100mA on VBB...
	sp100set( SPU_A_SPU_GP, SP_FI, 80.0, SP_100V, SP_100MA );	//  ...so support VBB_SPU_GP with an extra 80mA of backup current
	sp100setcapload( VBB_SPU_GP, SP_FVAWG, VBB_MIN, SP_100V, SP_100MA, Tramp( VBB_MIN, 180.0, 2.3 ) );
	sp100awgselect( VBB_SPU_GP,	Vreg_VBB, 1, 1, 716, 0 );

	if( product == A491061 )
		apu12setcapload( AUX_POWER_106_GP, APU12_FV, VIO_MIN, APU12_10V, APU12_100MA, Tramp( VIO_MIN, 100.0, 0.1), APU12_PIN_TO_VI );

	sp100set( VREG_SPU_GP, SP_FIAWG, 0.0, SP_30V, SP_100MA );
	sp100awgselect( VREG_SPU_GP, Vreg_VREG, 1, 1, 716, 0 );

	sp100set( VCP_spu, SP_FIAWG, 0.0, SP_100V, SP_100MA );
	sp100awgselect( VCP_spu, ( product == A491061 ) ? Vreg_VCP_106 : Vreg_VCP_107, 1, 1, 716, 0 );

	custMap.reset();
	tmMap.reset();

	Test_Mode_Key();


#if defined(USE_DSP) && USE_DSP > 0
	dspmode( VREG_SPU_GP, DSP_SP100, SP100_VON );
	dspmode( VCP_spu, DSP_SP100, SP100_VON );
#endif

	mcutimeout( 1 /*6 M*/ SEC);
	mcumode( MCU_CH0, MCU_CLK, 25000, MCU_CLKA, MCU_TRIGNORMAL, 0 );
	mcurun( Vreg_SEQ );
	mcutimeout( 1 SEC);

#if defined(USE_DSP) && USE_DSP > 0
	namearray( "Vreg_Ln/LdReg", NAMEARRAY_SP100_VADC_DSP, VREG_SPU_GP, 1 );
	namearray( "Vcp_Ln/LdReg", NAMEARRAY_SP100_VADC_DSP, VCP_spu, 1 );
#else
//	sp100mvaccum( VREG_SPU_GP, -1 );
//	sp100mvaccum( VCP_spu, -1 );
	namearray( "Vreg_Ln/LdReg", NAMEARRAY_SP100_VADC, VREG_SPU_GP, -1 );
	namearray( "Vcp_Ln/LdReg", NAMEARRAY_SP100_VADC, VCP_spu, -1 );
#endif

	if( drv.Which_Plot( PLOT_VREG ) )
	{
		// VREG
		namearray( "VREG_AWG", NAMEARRAY_SP100_AWG, VREG_SPU_GP, 1 );
		namearray( "VBB_AWG", NAMEARRAY_SP100_AWG, VBB_SPU_GP, 1 );
		namearray( "VCP_AWG", NAMEARRAY_SP100_AWG, VCP_spu, 1 );

		duplicate( "VREG_AWG", "VREG", 1, VREG_MEAS_POINTS );
		duplicate( "VBB_AWG", "VBB", 1, VREG_MEAS_POINTS );
		plotoverlay( "VREG", ADD_OVERLAY );
		plotoverlay( "VBB", SHOW_OVERLAY );

		// VCP
		if( product == A491061 )
		{
			duplicate( "VCP_AWG", "VCP", VREG_MEAS_POINTS+1, VREG_MEAS_POINTS+VCP_MEAS_POINTS_106 );
			duplicate( "VBB_AWG", "VBB", VREG_MEAS_POINTS+1, VREG_MEAS_POINTS+VCP_MEAS_POINTS_106 );
		}
		else
		{
			duplicate( "VCP_AWG", "VCP", VREG_MEAS_POINTS+1, VREG_MEAS_POINTS+VCP_MEAS_POINTS_107 );
			duplicate( "VBB_AWG", "VBB", VREG_MEAS_POINTS+1, VREG_MEAS_POINTS+VCP_MEAS_POINTS_107 );
		}
		plotoverlay( "VCP", ADD_OVERLAY );
		plotoverlay( "VBB", SHOW_OVERLAY );
	}

	// Cleanup...

	//Return to default state.
	sp100set( VREG_SPU_GP, SP_OFF, 0.0, SP_30V, SP_100MA );
	sp100set( VCP_spu, SP_OFF, 0.0, SP_100V, SP_100MA );

	if( product == A491061 )									// 49107 uses RESETn & 49106 uses ENABLE to signal "power-up asleep" mode
		dpinforce( "Enable", "0", DIG_HI, DIG_LO, MS_ALL );
	else
	{
		dpinforce( "Enable", "0", DIG_HI, DIG_LO, MS_ALL );
		apu12set( RESETN_APU_GP, APU12_FV, DIG_LO, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );	
	}

	//Power down Vbb
	sp100setcapload( VBB_SPU_GP, SP_FV, 0, SP_100V, SP_100MA, Tramp( VBB_MIN, 180.0, 2.3 ) );
	lwait( 5 MSEC );
	sp100set( SPU_A_SPU_GP, SP_OFF, 0, SP_100V, SP_100MA );
	sp100set( VBB_SPU_GP, SP_OFF, 0, SP_100V, SP_100MA );

	// Get SPU-C off of VBB/VBRG-to-VCP
	matoffl( connections, false );

	//Disconnect Vbb from SPU
	gpropenm( GPM_UP2_SPUB_GP,
			  GPM_UP4_SPUD_GP );

	// Re-GND SPU-C
	gpropenk( GPK_SPUCTOGNDORDIFF_GP );

	//Connect Vbb to APU
	gprclosem( GPM_UP2_APU_GP,
			   GPM_UP4_APU_GP );

	///cleanup for Hot Test
	if( !(product == A491061) )
		gprclosem(			GPM_UP3_APU_GP );	

	cbitclose( C18_DPINDISC_OR_ENABLE_GP );
	cbitopen( C19_APUTOGHA_OR_HA_GP, C20_APUTOGLB_OR_LB_GP );
	//end cleanup

	lwait( T_MIXED_BOTH );

	//Power up VBB
	apu12setcapload( VBB_APU_GP, APU12_FV, VBB_NOM, APU12_30V, APU12_100MA, Tramp( VBB_NOM, 100.0, 2.3 ), APU12_PIN_TO_VI );
	lwait( 1 MS );
	//Set ENABLE/Resetn
	if( product == A491061 )									// 49107 uses RESETn & 49106 uses ENABLE to signal "power-up asleep" mode
		dpinforce( "Enable", "1", DIG_HI, DIG_LO, MS_ALL );
	else
		apu12set( RESETN_APU_GP, APU12_FV, DIG_HI, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );	

	//enter test mode
	custMap.reset();
	tmMap.reset();

	Test_Mode_Key();

	// Vreg Line/Load Regulation...
	SetSubTestNumber( SubTestNmbr[DSIndex] );					// Vreg Line/LoadReg, VBB=4.5V, Iload = 0mA
	startPt = 1, endPt = startPt + VBB4p5_VREG0 - 1;
#if !defined(TTR) || TTR < 1 
	average( "Vreg_Ln/LdReg", startPt, endPt );
	groupgetresults( Vreg, NUM_SITES );
	msLogResultAll( DSIndex, Vreg );
#endif

	SetSubTestNumber( SubTestNmbr[++DSIndex] );					// Vreg Line/LoadReg, VBB=4.5V, Iload = 10mA
	startPt = endPt + 1, endPt = startPt + VBB4p5_VREGm10 - 1;
	average( "Vreg_Ln/LdReg", startPt, endPt );
	groupgetresults( Vreg, NUM_SITES );
	msLogResultAll( DSIndex, Vreg );

	SetSubTestNumber( SubTestNmbr[++DSIndex] );					// Vreg Line/LoadReg, VBB=5.5V, Iload = 32mA
	startPt = endPt + 1, endPt = startPt + VBB5p5_VREGm32 - 1;
	average( "Vreg_Ln/LdReg", startPt, endPt );
	groupgetresults( Vreg, NUM_SITES );
	msLogResultAll( DSIndex, Vreg );

	SetSubTestNumber( SubTestNmbr[++DSIndex] );					// Vreg Line/LoadReg, VBB=7.5V, Iload = 50mA
	startPt = endPt + 1, endPt = startPt + VBB7p5_VREGm50 - 1;
	average( "Vreg_Ln/LdReg", startPt, endPt );
	groupgetresults( Vreg, NUM_SITES );
	msLogResultAll( DSIndex, Vreg );

	SetSubTestNumber( SubTestNmbr[++DSIndex] );					// Vreg Line/LoadReg, VBB=12V, Iload = 50mA
	startPt = endPt + 1, endPt = startPt + VBB12_VREGm50 - 1;
	average( "Vreg_Ln/LdReg", startPt, endPt );
	groupgetresults( Vreg, NUM_SITES );
	msLogResultAll( DSIndex, Vreg );

	SetSubTestNumber( SubTestNmbr[++DSIndex] );					// Vreg Line/LoadReg, VBB=50V, Iload = 50mA
	startPt = endPt + 1, endPt = startPt + VBB50_VREGm50 - 1;
	average( "Vreg_Ln/LdReg", startPt, endPt );
	groupgetresults( Vreg, NUM_SITES );
	msLogResultAll( DSIndex, Vreg );

	// Vcp Load Regulation...
	if( product != A491061 ) ++DSIndex;

	SetSubTestNumber( SubTestNmbr[++DSIndex] );					// Vcp Line/LoadReg, VBB=50V, Iload = 14/15mA
	startPt = 1, endPt = startPt + ( (product == A491061)? VBB50_VCPm15 : VBB50_VCPm14 ) - 1;
	average( "Vcp_Ln/LdReg", startPt, endPt );
	groupgetresults( Vreg, NUM_SITES );
	msLogResultAll( DSIndex, Vreg );

	SetSubTestNumber( SubTestNmbr[DSIndex+=2] );				// Vcp Line/LoadReg, VBB=15V, Iload = 14/15mA
	startPt = endPt + 1, endPt = startPt + ( (product == A491061)? VBB12_VCPm15 : VBB12_VCPm14 ) - 1;
	average( "Vcp_Ln/LdReg", startPt, endPt );
	groupgetresults( Vreg, NUM_SITES );
	msLogResultAll( DSIndex, Vreg );

	SetSubTestNumber( SubTestNmbr[DSIndex+=2] );				// Vcp Line/LoadReg, VBB=5.5V, Iload = 14/15mA
	startPt = endPt + 1, endPt = startPt + ( (product == A491061)? VBB5p5_VCPm15 : VBB5p5_VCPm14 ) - 1;
	average( "Vcp_Ln/LdReg", startPt, endPt );
	groupgetresults( Vreg, NUM_SITES );
	msLogResultAll( DSIndex, Vreg );

	SetSubTestNumber( SubTestNmbr[DSIndex+=2] );				// Vcp Line/LoadReg, VBB=4.5V, Iload = 14/15mA
	startPt = endPt + 1, endPt = startPt + ( (product == A491061)? VBB4p5_VCPm15 : VBB4p5_VCPm14 ) - 1;
	average( "Vcp_Ln/LdReg", startPt, endPt );
	groupgetresults( Vreg, NUM_SITES );
	msLogResultAll( DSIndex, Vreg );
	
//	//////////////////////////////
//	// Leave default relays closed
//	//////////////////////////////
	mcuconnect( MCU_CHLOFF, "GROUP%d GROUP%d GROUP%d", VREG_SPU_GP, VBB_SPU_GP, VCP_spu );
	mcumode( MCU_CH0, MCU_CLK, 500, MCU_CLKA, MCU_TRIGNORMAL, 0 );

#if defined(USE_DSP) && USE_DSP > 0
	dspmode( VREG_SPU_GP, DSP_SP100, SP100_OFF );
	dspmode( VCP_spu, DSP_SP100, SP100_OFF );
#endif

	return( msSiteStat( MS_ALL ) );
} // END_ETS_PRGFLOW_FUNC

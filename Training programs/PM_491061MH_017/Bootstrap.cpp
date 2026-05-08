#include	"includes.h"

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//	Supply & Reference: Bootstrap...
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//																																	VBB 	Vreg	VCP 	VIO 	OOR 	Test Mode(s)			Stimulus									  Monitor
//	DATASHEET PARAMETER		   SYMBOL	TEST CONDITIONS					MIN	TYP	MAX	UNITS		Test Name					Type	Level	level	level	level	level	used					Pin			Stimulous Description				Pin		Monitor Output
//	-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//	Bootstrap diode 		  VfBOOT	ID = 10mA						0.4	 0.7  1		V	Boot_Vf_10mA_CA					CAS		12		15.5	15.5	3		3		n\a						Cx			AWG currents on Cx					Cx		Measure Voltage	
//	forward voltage																			Boot_Vf_10mA_CB					CAS												
//																							Boot_Vf_10mA_CC					CAS												
//										ID = 100mA						1.5	 2.2 2.8	V	Boot_Vf_100mA_CA				CAS												
//																							Boot_Vf_100mA_CB				CAS												
//																							Boot_Vf_100mA_CC				CAS												
//	-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//	Bootstrap diode resistance	R		Rd(100mA) = (VfBOOT(150mA)							Boot_Vf_50mA_CA					Calc												
//								 d		  – VfBOOT(50mA)) / 100mA							Boot_Vf_50mA_CB					Calc												
//																							Boot_Vf_50mA_CC					Calc												
//																							Boot_Vf_150mA_CA				Calc												
//																							Boot_Vf_150mA_CB				Calc												
//																							Boot_Vf_150mA_CC				Calc												
//																		 6	 11	  24   ohm	Boot_Rd_CA						CAS												
//																		 "	  "	   "	"	Boot_Rd_CB						CAS												
//																		 "	  "	   "	"	Boot_Rd_CC						CAS												
//	-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//	Bootstrap diode current    IDBOOT									250	500	750		mA	Boot_iLimit_CA					CAS		12		15.5	15.5	3		3		n\a						Cx			AWG Voltage on Cx\Vreg				Cx		Monitor for current clamp	
//		limit																				Boot_iLimit_CB					CAS												
//																							Boot_iLimit_CC					CAS												
//	-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

// New names for this module's use of the configurable resources...
//	(static so the array-names can be reused in other modules)
static namesetEntry_t	names106[] = 
{
	{ NAME_SP100,	SPU_A_SPU_GP,	"Vcp"		},
	{ NAME_SP100,	SPU_C_SPU_GP,	"Vdboot"	},
	{ NAME_SP100,	SPU_D_SPU_GP,	"Vreg"		},
	{ NAME_APU12,	VBB_APU_GP,		"Vbb"		},
	{ NAME_APU12,	VIO_APU_GP,		"Vio"		},
	{ NAME_APU12,	OOR_APU_GP,		"Voor"		},
	{ NAME_APU12,	SA_APU_GP,		"SA"		},
	{ NAME_APU12,	SB_APU_GP,		"SB"		},
	{ NAME_APU12,	SC_APU_GP,		"SC"		}
};

static namesetEntry_t	names107[] = 
{
	{ NAME_SP100,	SPU_A_SPU_GP,	"Vcp"		},
	{ NAME_SP100,	SPU_C_SPU_GP,	"Vdboot"	},
	{ NAME_SP100,	SPU_D_SPU_GP,	"Vreg"		},
	{ NAME_APU12,	VBB_APU_GP,		"Vbb"		},
	{ NAME_APU12,	RESETN_APU_GP,	"RESETn"	},
	{ NAME_APU12,	SA_APU_GP,		"SA"		},
	{ NAME_APU12,	SB_APU_GP,		"SB"		},
	{ NAME_APU12,	SC_APU_GP,		"SC"		}
};

//----------------------------------------------------------------------------------------------------------//	//-------------------------------------------------------------------------------------------------	//
//								C o m b i n a t i o n   S t a t e s											//	//								R e s o u r c e   A s s i g n m e n t								//
//----------------------------------------------------------------------------------------------------------//	//-------------------------------------------------------------------------------------------------	//
//	VBB		VIO	*	VOOR *	VREG 	 VCP	VBRG ^	CS1M/P	EN/RESETn	Measurement/Datalog		  '106 '107	//	//		Pin			Type		Group ID						Comment/Usage						//
//	===		===		====	====    =====	====	======	=========	========================== ===	===	//	//		=======		=======		===========================		=========================			//
//	 12		 3		 3		15.5	15.5	 12		  -			H		Boot_Vf_10mA, A, B & C		X	 X	//	//		VBB			APU			VBB_SPU_GP						VBB									//	
//	 12		 3		 3		15.5	15.5	 12		  -			H		Boot_Vf_50mA, A, B & C		X	 X	//	//		VBRG		[VBB]		-								close xK49							//
//	 12		 3		 3		15.5	15.5	 12		  -			H		Boot_Vf_100mA, A, B & C 	X	 X 	//	//		VIO			APU			VIO_APU_GP										(49106 only)		//
//	 12	     3		 3		15.5	15.5	 12		  -			H		Boot_Vf_150mA, A, B & C		X	 X 	//	//		VCP			SPU-																			//
//	 12		 3		 3		15.5	15.5	 12		  -			H		Rd, A, B & C				X	 X	//	//		VREG		APU			VREG_APU_GP															//
//= = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = //	//		Cx			SPU-C		SPU_C_SPU_GP					float from VREG; MUX to CA, CB & CC	//
//= = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = //	//		RESETn		APU			RESETN_DIGQTMU_GP				Wake mode		(49107 only)		//
//	 50		 3		 3		15.5	15 mA	 50		  -			H		Vcp line/load-reg, 15mA		X	 	//	//		CS1M/P		APU			CS1M_APU_GP/CS1P_APU_GP			VOOR			(49106 only)		//
//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - //	//		SDO			QMS/DIG		SDO_QMS_GP						TM output		(49106 only)		//
//	 50		 3		 3		15.5	14 mA	 50		  -			H		Vcp line/load-reg, 14mA			 X 	//	//		VOOR		APU			OOR_APU_GP						VOOR			(49106 only)		//
//= = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = //	//		EN			APU			ENABLE_DIGQTMU_GP				Wake mode		(49106 only)		//
//	 12		 3		 3		15.5	15 mA	 12		  -			H		Vcp line/load-reg, 15mA		X	 	//	//		SCK			DIG			SCK_DIGQTMU_GP					TM write		(49106 only)		//
//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - //	//		STRn		DIG			STRN_DIGQTMU_GP					TM write		(49106 only)		//
//	 12		 3		 3		15.5	14 mA	 12		  -			H		Vcp line/load-reg, 14mA			 X 	//	//-------------------------------------------------------------------------------------------------	//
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

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//	Supply & Reference: Static Load Resistance/Vdrop...
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//																																	VBB 	Vreg	VCP 	VIO 	OOR 	Test Mode(s)			Stimulus									  Monitor
//	DATASHEET PARAMETER		   SYMBOL	TEST CONDITIONS					MIN	TYP	MAX	UNITS		Test Name					Type	Level	level	level	level	level	used					Pin			Stimulous Description				Pin		Monitor Output
//	-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//	High-Side control 			V		VHIGH=VVCP-VCX, IHIGH=5mA		-	 -	300		mV	Boot_to_VCP_5mA_drop_10mA_CA	iCAS	12		15.5	15.5	3		3		n\a						Hx, SPI		Set VCP Charging Mode, and Hx on	Cx		Measure Current and Voltage drop	
//	 voltage drop				 HIGH														Boot_to_VCP_5mA_drop_10mA_CB	iCAS												
//																							Boot_to_VCP_5mA_drop_10mA_CC	iCAS												
//																							Boot_to_VCP_10mA_Actual_I_CA	iCAS												
//																							Boot_to_VCP_10mA_Actual_I_CB	iCAS												
//																							Boot_to_VCP_10mA_Actual_I_CC	iCAS												
//																							Boot_to_VCP_5mA_drop_5mA_CA		CAS		
//																							Boot_to_VCP_5mA_drop_5mA_CB		CAS												
//																							Boot_to_VCP_5mA_drop_5mA_CC		CAS												
//																							Boot_to_VCP_5mA_Actual_I_CA		iCAS												
//																							Boot_to_VCP_5mA_Actual_I_CB		iCAS												
//																							Boot_to_VCP_5mA_Actual_I_CC		iCAS												
//																							Boot_to_VCP_200uA_drop_200uA_CA	iCAS												
//																							Boot_to_VCP_200uA_drop_200uA_CB	iCAS												
//																							Boot_to_VCP_200uA_drop_200uA_CC	iCAS												
//																							Boot_to_VCP_200uA_Actual_I_CA	iCAS												
//																							Boot_to_VCP_200uA_Actual_I_CB	iCAS												
//																							Boot_to_VCP_200uA_Actual_I_CC	iCAS												
//																							Boot_to_VCP_200uA_drop_100uA_CA	iCAS												
//																							Boot_to_VCP_200uA_drop_100uA_CB	iCAS												
//																							Boot_to_VCP_200uA_drop_100uA_CC	iCAS												
//																							Boot_to_VCP_100uA_Actual_I_CA	iCAS												
//																							Boot_to_VCP_100uA_Actual_I_CB	iCAS												
//																							Boot_to_VCP_100uA_Actual_I_CC	iCAS												
//	-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//																															iCAS = Implied CAS
//																															LL = Lessons Learned

enum CbootOutput_e { CA = 0, CB, CC, NUM_PHASES };

inline CbootOutput_e operator++( CbootOutput_e& Cboot )			// prefix operator
{
		 if( Cboot == CA )			Cboot = CB;
	else if( Cboot == CB )			Cboot = CC;
	else if( Cboot == CC )			Cboot = NUM_PHASES;
	else if( Cboot == NUM_PHASES ) Cboot = NUM_PHASES;		// "stick" at the end of the list
	return( Cboot );
}
inline CbootOutput_e operator++( CbootOutput_e& Cboot, int )	// postfix operator
{
		 if( Cboot == CA )			Cboot = CB;
	else if( Cboot == CB )			Cboot = CC;
	else if( Cboot == CC )			Cboot = NUM_PHASES;
	else if( Cboot == NUM_PHASES ) Cboot = NUM_PHASES;		// "stick" at the end of the list
	return( Cboot );
}

inline CbootOutput_e operator--( CbootOutput_e& Cboot )			// prefix operator
{
		 if( Cboot == NUM_PHASES )	Cboot = CC;
	else if( Cboot == CC )			Cboot = CB;
	else if( Cboot == CB )			Cboot = CA;
	else if( Cboot == CA )			Cboot = CA;					// "stick" at the start of the list
	return( Cboot );
}
inline CbootOutput_e operator--( CbootOutput_e& Cboot, int )	// postfix operator
{
		 if( Cboot == NUM_PHASES )	Cboot = CC;
	else if( Cboot == CC )			Cboot = CB;
	else if( Cboot == CB )			Cboot = CA;
	else if( Cboot == CA )			Cboot = CA;					// "stick" at the start of the list
	return( Cboot );
}

// Test Function: Bootstrap
ETS_PRGFLOW_FUNC Bootstrap( int DSIndex, LPCTSTR TestLabel )
{
	SPU_TYPE	Vboot_SPU = SPU_C_GP,
				Vcp_SPU =	SPU_A_GP;

	double		Vbb	= VBB_NOM,
				Vreg = VREG_VQUIET,
				Vcp	= VCP_VQUIET;		// must be high enough so I-limit AWG
	int			site, DSIndex_base;		//  doesn't drag things too far below GND		 
						
	RESULTS_STR Vdboot10ma[NUM_SITES],
				Vdboot50ma[NUM_SITES],
				Vdboot100ma[NUM_SITES],
				Vdboot150ma[NUM_SITES],
				Rdboot[NUM_SITES],
				Ilim_13v[NUM_SITES];

	int			start, stop;
	char		*data_name;

//	if( location == PACKAGETEST && temperature == COLD && limits == FT_LIMITS)	// cold FT for 4964-1 cold retrim
//		return( msSiteStat( MS_ALL ) ); // Return w/status
	
//	if( (location == PROBETEST ) && (probe_pass == POSTBAKE))
////	return( msSiteStat( MS_ALL ) );

	if( location == PROBETEST && probe_pass != PREBAKE )
		return( msSiteStat( MS_ALL ) );

	SetTestNumber( TestNmbr[DSIndex] );

	//----------------------------------------------------
	//		 ___           _      _                 
	//		| _ ) ___  ___| |_ __| |_ _ _ __ _ _ __ 
	//		| _ \/ _ \/ _ \  _(_-<  _| '_/ _` | '_ \
	//		|___/\___/\___/\__/__/\__|_| \__,_| .__/
	//										  |_|   
	//----------------------------------------------------

	if( product == A491061 )									// Name the resources we're going to be using
		namesetl( names106, _countof(names106) );
	else
		namesetl( names107, _countof(names107) );
	
	gprclosem( GPM_UP4_APU_GP,									// Drive VREG with the UP4 APU (should be closed already)
			   GPM_UP2_APU_GP,									// Drive VBB with the UP2 APU (should be closed already)
			   GPM_HCM13TOH_ONLYORH_AND_L_GP,					// Float the Cx quadrant of the HCM on the Low side (of SPUC)
			   GPM_MPUTOGNDORDIFF_GP );

	if( product == A491061 )
		gprclosem( GPM_UP1_APU_GP,								// Drive OOR with the UP1 APU (should be closed already)
				   GPM_UP3_APU_GP );							// Drive VIO with the UP3 APU (should be closed already)
		
	gprclosek( GPK_SPUCTOGNDORDIFF_GP,							// float SPUC
			   GPK_QMS2TOGNDORDIFF_GP );						// float QMSB

	cbitclose( CAPACITORDISCONNECTS_GP,							// Vbb, Vreg & Vcp caps "in" (should be closed already)
			   C5_MTXDISC_OR_MPU_HCM_GP,						// SPU (MPU-lines) & QMS to MTX
			   C32_QMSTOMUX_OR_MTX_GP/*,*/							// QMS across Vdiode (SPUC)
			   /*C49_VBRGTOVBB_OR_DISC_GP */);						// Vbb connected to Vbrg (should be closed already)
			   
	
	cbitopen( C49_VBRGTOVBB_OR_DISC_GP );
	
	if( location == PROBETEST )
	{
		cbitopen( C52_PROBEC_GP );	//APU to SB
		if( product == A491071_5 || product == A491071_3 || product == A491071 )
			cbitopen( C38_CSXP_CSXM_DISC_OR_COMMON_GP );
	}

	static int connections[] =
	{ 
		SPUC_H_MATIN_GP, MPUH_QMS_MTX_MAT_GP,					// SPUC (and QMS) to Vreg (via HCMUX "D")
		SPUC_L_MATIN_GP, MPUL_QMS_MTX_MAT_GP,					//  and Cx (via HCMUX "B")
		MAT_LIST_TERMINATE
	};
	matonl( connections, TRUE );

	hcmuxon( MPUX_3_HCM_GP, HCM_VREG_RELAY, HCMUX_RESET_ON, HCMUX_WAIT_ON );				// get high-side of SPU-C/QMS onto VREG
	hcmuxon( MPUX_1_HCM_GP, HCM_CA_OR_SA_RELAY, HCMUX_RESET_ON, HCMUX_WAIT_ON );			// get F/S to CA for SPU-C to force current into

//	
//	if (Offline)												// why? [SBK]
		alarmset( ALARM_OVERRANGE, OFF );
//
	apu12set( VBB_APU_GP, APU12_FV, Vbb, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );			// (should be done already)

	//----------------------------------------------------------------------
	// set up the spu to force a current AWG and digitize voltage
	//----------------------------------------------------------------------

	apu12set( VREG_APU_GP, APU12_FV, Vreg, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );		// (should be done already)
	sp100set( Vboot_SPU, SP_FIAWG, 0.0, SP_10V, SP_200MA );									// turn on spu to force current AWG -- was -10.0, but 1st point is 0.0, so I changed this [SBK]
	sp100awgselect( Vboot_SPU, Diode_R_I_AWG, 1, 1, AWG_STEP_D, 0 );
	sp100filter( Vboot_SPU, SP_VFILTER_300KHZ, SP_IFILTER_300KHZ, SP_ACFILTER_1KHZ_OFF);

	qmsset( QMSB_QMS_GP, QMS_5V, QMS_100KHZ );
	qmsadcmode( QMSB_QMS_GP, QMS_ADC16 );
	lwait( 1 MSEC );

	mcuconnect( MCLK_CH0, "GROUP%d, GROUP%d", Vboot_SPU, QMSB_QMS_GP );
	mcutimeout( 1 SEC);
	mcumode( MCU_CH0, MCU_CLK, 25000, MCU_CLKA, MCU_TRIGNORMAL, 0 );

	//----------------------------------------------------------------------
	// Determine the bootstrap diode forward voltages and their impedances
	//----------------------------------------------------------------------
	CbootOutput_e Cx;

	for( Cx = CA; Cx < NUM_PHASES; ++Cx )
	{
		DSIndex_base = DSIndex + Cx;
		switch( Cx )
		{
			case CA:				
				hcmuxon( MPUX_1_HCM_GP, HCM_CA_OR_SA_RELAY, HCMUX_RESET_ON, HCMUX_WAIT_ON );			
				plotoverlaytitles( "Bootstrap Vforward A", "Time" );
				data_name = Diode_V_OUTA;
				break;

			case CB:		   
				hcmuxon( MPUX_1_HCM_GP, HCM_CB_OR_SB_RELAY, HCMUX_RESET_ON, HCMUX_WAIT_ON );
				plotoverlaytitles( "Bootstrap Vforward B", "Time" );                                                                                    
				data_name = Diode_V_OUTB;
				break;	

			case CC:				  
				hcmuxon( MPUX_1_HCM_GP, HCM_CC_OR_SC_RELAY, HCMUX_RESET_ON, HCMUX_WAIT_ON );
				plotoverlaytitles( "Bootstrap Vforward C", "Time" );
				data_name = Diode_V_OUTC;
				break;
		}
		mcurun( Diode_I_SEQ, MCU_NODIGITAL, 1 );
		sp100set( Vboot_SPU, SP_FIAWG, 0.0, SP_10V, SP_200MA );

		namearray( data_name, NAMEARRAY_QMS_DSP, QMSB_QMS_GP, 1 );
		if( drv.Which_Plot( PLOT_BOOTSTRAP) )
		{
			namearray( Diode_R_I_AWG, NAMEARRAY_SP100_AWG, Vboot_SPU, 1 );
			plotoverlay( Diode_R_I_AWG, ADD_OVERLAY );
			dsp_dsptohost( data_name, data_name, 1, AWG_STEP_D );
			plotoverlay( data_name, SHOW_OVERLAY );
		}

		SetSubTestNumber( SubTestNmbr[DSIndex_base] );			// T240.0-2: Boot_Vf_10mA_CA, Boot_Vf_10mA_CB, Boot_Vf_10mA_CC
		start = 0 + 5;
		stop = (int)(AWG_STEP_D / 4.0);
		dspaverage( data_name, start, stop );
		groupgetresults( Vdboot10ma, NUM_SITES );
		msLogResultAll( DSIndex_base, Vdboot10ma, NUM_SITES );
		if(fastBin()) return( msSiteStat( MS_ALL ) );

		DSIndex_base += 3;
		SetSubTestNumber( SubTestNmbr[DSIndex_base] );			// T240.3-5: Boot_Vf_100mA_CA, Boot_Vf_100mA_CB, Boot_Vf_100mA_CC
		start = (int)(AWG_STEP_D / 4.0) + 5;
		stop = (int)(AWG_STEP_D / 2.0);
		dspaverage( data_name, start, stop );
		groupgetresults( Vdboot50ma, NUM_SITES );
		msLogResultAll( DSIndex_base, Vdboot50ma, NUM_SITES );
		if(fastBin()) return( msSiteStat( MS_ALL ) );

		DSIndex_base += 3;
		SetSubTestNumber( SubTestNmbr[DSIndex_base] );			// T240.6-8 Boot_Vf_50mA_CA, Boot_Vf_50mA_CB, Boot_Vf_50mA_CC
		start = (int)(AWG_STEP_D / 2.0) + 5;
		stop = (int)(AWG_STEP_D * 3.0/4.0);
		dspaverage( data_name, start, stop );
		groupgetresults( Vdboot100ma, NUM_SITES );
		msLogResultAll( DSIndex_base, Vdboot100ma, NUM_SITES );
		if(fastBin()) return( msSiteStat( MS_ALL ) );

		DSIndex_base += 3;
		SetSubTestNumber( SubTestNmbr[DSIndex_base] );			// T240.9-11: Boot_Vf_150mA_CA, Boot_Vf_150mA_CB, Boot_Vf_150mA_CC
		start = (int)(AWG_STEP_D * 3.0/4.0) + 5;
		stop = AWG_STEP_D - 1;
		dspaverage( data_name, start, stop );
		groupgetresults( Vdboot150ma, NUM_SITES );
		msLogResultAll( DSIndex_base, Vdboot150ma, NUM_SITES );
		if(fastBin()) return( msSiteStat( MS_ALL ) );

		DSIndex_base += 3;
		SetSubTestNumber( SubTestNmbr[DSIndex_base] );			// T240.12-14: Boot_Rd_CA, Boot_Rd_CB, Boot_Rd_CC
		FOR_EACH_SITE(site)
		{
			Rdboot[site].value = ( Vdboot150ma[site].value - Vdboot50ma[site].value ) / 100e-3;
			msLogResult( site, DSIndex_base, Rdboot[site].value );
		}
		if fastBin() return msSiteStat( MS_ALL );	
	}	// end Cx loop
	DSIndex += 15;

	if( location != PROBETEST )
	{
		//----------------------------------------------------------------------
		// Determine the bootstrap diode current limit
		// set up the SPU to force a Voltage AWG and digitize current
		//----------------------------------------------------------------------
		sp100set( Vboot_SPU, SP_FVAWG, 0.0, SP_30V, SP_1A );	// spu force voltage AWG
		sp100awgselect( Vboot_SPU, Diode_Lim_V_AWG, 1, 1 );
		sp100adcmode( Vboot_SPU, SP_MV_OFF, SP_MI_1X, 1 );
		dspmode( Vboot_SPU, DSP_SP100, SP100_ION );

		for( Cx = CA; Cx < NUM_PHASES; ++Cx )
		{
			switch (Cx)
			{
				case CA:				
					hcmuxon( MPUX_1_HCM_GP, HCM_CA_OR_SA_RELAY, HCMUX_RESET_ON, HCMUX_WAIT_ON );			
					plotoverlaytitles( "Bootstrap Current Limit A", "Time" );
					data_name = Diode_I_OUTA;
					break;

				case CB:		
					hcmuxon( MPUX_1_HCM_GP, HCM_CB_OR_SB_RELAY, HCMUX_RESET_ON, HCMUX_WAIT_ON );
					plotoverlaytitles( "Bootstrap Current Limit B", "Time" );
					data_name = Diode_I_OUTB;
					break;

				case CC:				  
					hcmuxon( MPUX_1_HCM_GP, HCM_CC_OR_SC_RELAY, HCMUX_RESET_ON, HCMUX_WAIT_ON );
					plotoverlaytitles( "Bootstrap Current Limit C", "Time" );
					data_name = Diode_I_OUTC;
					break;
			}
			mcurun( Diode_V_SEQ, MCU_NODIGITAL, 1 );

			namearray( data_name, NAMEARRAY_SP100_IADC_DSP, Vboot_SPU, 1 );
			if( drv.Which_Plot( PLOT_BOOTSTRAP ) )
			{
				namearray( Diode_Lim_V_AWG, NAMEARRAY_SP100_AWG, Vboot_SPU, 1 );
				plotoverlay( Diode_Lim_V_AWG, ADD_OVERLAY );
				dsp_dsptohost( data_name, data_name, 1, AWG_STEP_DV );
				plotoverlay( data_name, SHOW_OVERLAY );
			} 

			start = 30;
			stop = AWG_STEP_DV - 10;							// V goes back down starting after 10 before end
			dspaverage( data_name, start, stop );
			groupgetresults( Ilim_13v, NUM_SITES );

			SetSubTestNumber( SubTestNmbr[DSIndex] );			// T240.15-17: Boot_iLim_CA, Boot_iLim_CB, Boot_iLim_CC
			msLogResultAll( DSIndex++, Ilim_13v, NUM_SITES );
			if fastBin() return msSiteStat( MS_ALL );	
		}	// end Cx loop
	}
	else
	{	
		DSIndex+=3;
		SetSubTestNumber(SubTestNmbr[DSIndex]);
	}

	//----------------------------------------------------
	//		__   __ 
	//		\ \ / /_ _ __ 
	//		 \ V / _| '_ \
	//		  \_/\__| .__/
	//		        |_|   
	//----------------------------------------------------

	RESULTS_STR i200uAresults1[NUM_PHASES][NUM_SITES], v200uAresults1[NUM_PHASES][NUM_SITES], 
				i200uAresults2[NUM_PHASES][NUM_SITES], v200uAresults2[NUM_PHASES][NUM_SITES], 
				i5mAresults1[NUM_PHASES][NUM_SITES],   v5mAresults1[NUM_PHASES][NUM_SITES],
				i5mAresults2[NUM_PHASES][NUM_SITES],   v5mAresults2[NUM_PHASES][NUM_SITES];
	double Iload_lo1 = 0.100, Iload_lo2 = 0.200, Iload_hi1 = 5.0, Iload_hi2 = 10.0; //mA

	sp100set( Vboot_SPU, SP_STANDBY, 0.0, SP_30V, SP_1A );
	hcmuxoff( MPUX_3_HCM_GP, HCM_VREG_RELAY, HCMUX_WAIT_OFF );	// get high-side of SPU-C/QMS off VREG
	hcmuxoff( MPUX_1_HCM_GP, HCM_GLC_RELAY, HCMUX_WAIT_OFF );
	hcmuxon(  MPUH_0_HCM_GP, HCM_VCP_RELAY,  HCMUX_WAIT_OFF );	// get high-side of SPU-C/QMS on VCP

								//	+--HA
								//	|+--LA
								//	||+--HB
								//	|||+--LB
								//	||||+--HC
								//	|||||+--LC
								//	||||||
								//	vvvvvv
	dpinforce( "GATE_CONTROL_ALL", "000000" );

	custMap.Mask0.frame.fields.content = custMap.Mask1.frame.fields.content = custMap.Mask2.frame.fields.content = 0x1FF;
	custMap.SOFault0.frame.fields.content = custMap.SOFault1.frame.fields.content = 0;

	if( product == A491061 )
		dpinforce( "Enable", "1", DIG_HI, DIG_LO, MS_ALL );
	else
	{
		apu12set( RESETN_APU_GP, APU12_FV, 2.9, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
		apu12set( POK_APU_GP, APU12_FV, 2.9, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
		dpinforce( "Enable", "1", DIG_HI, DIG_LO, MS_ALL );

		custMap.config6.b7.VLR = 0;
		serial.write (custMap.config6);
		serial.run();
	}

	Disable_QnA_WD();

	serial.write( custMap.Mask0 );
	serial.write( custMap.Mask1 );
	serial.write( custMap.Mask2 );
	serial.write( custMap.SOFault0 );
	serial.write( custMap.SOFault1 );
	
	custMap.config5.bcom.CPM = 1;								// 200uA mode...
	serial.write( custMap.config5 );
	
	serial.run( );

	// Get Sx off of GND and elevated to VBB voltage
	cbitopen(  C57_GNDDISC_OR_SX_GP );
	cbitclose( C24_APUDISC_OR_SX_GP,
			   C40_APUTOCSXM_OR_CP3_SB_CP5_GP,
			   C41_APUTOCSXO_OR_CP2_CP6_SC_GP
			 );
	lwait( T_RELAY_BOTH );

	apu12set( SXPINS_GP, APU12_FV, Vbb, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );

	for( Cx = CA; Cx < NUM_PHASES; ++Cx )
	{
		switch (Cx)
		{
			case CA:				
				hcmuxon( MPUX_1_HCM_GP, HCM_CA_OR_SA_RELAY, HCMUX_RESET_ON, HCMUX_WAIT_ON );		
				sp100set( Vboot_SPU, SP_FI, 0.0, SP_30V, SP_1MA );
										//	  +--HA
										//	  |+--HB
										//	  ||+--HC
										//	  |||
										//	  vvv
				dpinforce( "GATE_CONTROL_H"	,"100" );
				break;

			case CB:		
				hcmuxon( MPUX_1_HCM_GP, HCM_CB_OR_SB_RELAY, HCMUX_RESET_ON, HCMUX_WAIT_ON );
				sp100set( Vboot_SPU, SP_FI, 0.0, SP_30V, SP_1MA );
										//	  +--HA
										//	  |+--HB
										//	  ||+--HC
										//	  |||
										//	  vvv
				dpinforce( "GATE_CONTROL_H"	,"010" );
				break;

			case CC:				  
				hcmuxon( MPUX_1_HCM_GP, HCM_CC_OR_SC_RELAY, HCMUX_RESET_ON, HCMUX_WAIT_ON );
				sp100set( Vboot_SPU, SP_FI, 0.0, SP_30V, SP_1MA );
										//	  +--HA
										//	  |+--HB
										//	  ||+--HC
										//	  |||
										//	  vvv
				dpinforce( "GATE_CONTROL_H"	,"001" );
				break;
		}
	
		custMap.config5.bcom.CPM = 1;								// 200uA mode...
		serial.write( custMap.config5 );
		serial.run( );
		lwait( 2 MSEC );

		sp100set( Vboot_SPU, SP_FI, Iload_lo1, SP_30V, SP_1MA );	// ...in-range force
		qmsset( QMSB_QMS_GP, QMS_5V, QMS_100KHZ );
		lwait( 2 MSEC );
		sp100mi( Vboot_SPU, SP_MV_1X, SP_MI_1X, 20, 13.0 );
		groupgetresults( i200uAresults1[Cx], NUM_SITES );
		qmsmv( QMSB_QMS_GP, QMS_HIPREC, 40, 13.0 );
		groupgetresults( v200uAresults1[Cx], NUM_SITES );
		msScaleDataAll( 1000.0, v200uAresults1[Cx], NUM_SITES );	// volts -> mV
		if( fastBin() ) return msSiteStat( MS_ALL );

		sp100set( Vboot_SPU, SP_FI, Iload_lo2, SP_30V, SP_10MA );	// ...out of range force
		qmsset( QMSB_QMS_GP, QMS_20V, QMS_100KHZ );
		lwait( 2 MSEC );
		sp100mi( Vboot_SPU, SP_MV_1X, SP_MI_1X, 20, 13.0 );
		groupgetresults( i200uAresults2[Cx], NUM_SITES );
		qmsmv( QMSB_QMS_GP, QMS_HIPREC, 40, 13.0 );
		groupgetresults( v200uAresults2[Cx], NUM_SITES );
//		msScaleDataAll( 1000.0, v200uAresults2[Cx], NUM_SITES );	// volts -> mV
		if( fastBin() ) return msSiteStat( MS_ALL );

		custMap.config5.bcom.CPM = 2;								// 5mA mode...
		serial.write( custMap.config5 );
		serial.run( );
		lwait( 2 MSEC );

		sp100set( Vboot_SPU, SP_FI, Iload_hi1, SP_30V, SP_10MA );	// ...in-range force
		qmsset( QMSB_QMS_GP, QMS_5V, QMS_100KHZ );
		lwait( 2 MSEC );
		sp100mi( Vboot_SPU, SP_MV_1X, SP_MI_1X, 20, 13.0 );
		groupgetresults( i5mAresults1[Cx], NUM_SITES );
		qmsmv( QMSB_QMS_GP, QMS_HIPREC, 40, 13.0 );
		groupgetresults( v5mAresults1[Cx], NUM_SITES );
		msScaleDataAll( 1000.0, v5mAresults1[Cx], NUM_SITES );		// volts -> mV
		if( fastBin() ) return msSiteStat( MS_ALL );

		sp100set( Vboot_SPU, SP_FI, Iload_hi2, SP_30V, SP_100MA );	// ...out of range force
		qmsset( QMSB_QMS_GP, QMS_20V, QMS_100KHZ );
		lwait( 2 MSEC );
		sp100mi( Vboot_SPU, SP_MV_1X, SP_MI_1X, 20, 13.0 );
		groupgetresults( i5mAresults2[Cx], NUM_SITES );
		qmsmv( QMSB_QMS_GP, QMS_HIPREC, 40, 13.0 );
		groupgetresults( v5mAresults2[Cx], NUM_SITES );
//		msScaleDataAll( 1000.0, v5mAresults2[Cx], NUM_SITES );		// volts -> mV
		if( fastBin() ) return msSiteStat( MS_ALL );

		sp100set( Vboot_SPU, SP_STANDBY, 0, SP_30V, SP_1MA );
	}

	

	//----------------------------------------------------------------------
	// Cleanup and leave
	//----------------------------------------------------------------------
	mcuconnect( MCU_CHLOFF, "GROUP%d, GROUP%d", Vboot_SPU, QMSB_QMS_GP );
	mcumode( MCU_CH0, MCU_CLK, 500, MCU_CLKA, MCU_TRIGNORMAL, 0 );

	sp100filter( Vboot_SPU, SP_VFILTER_19KHZ, SP_IFILTER_19KHZ, SP_ACFILTER_1KHZ_OFF );
	sp100set( Vboot_SPU, SP_OFF, 0, SP_10V, SP_200MA );	
	sp100set( Vcp_SPU, SP_OFF, 0, SP_30V, SP_100MA );
	sp100adcmode( Vboot_SPU, SP_MV_OFF, SP_MI_OFF, 1 );

	apu12set( VREG_APU_GP, APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );		// (shouldn't be done!)
	apu12set( SXPINS_GP, APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

	qmsadcmode( QMSB_QMS_GP, QMS_ADC_OFF );
	qmsset( QMSB_QMS_GP, QMS_OFF, QMS_100KHZ );

	gpropenm( GPM_HCM13TOH_ONLYORH_AND_L_GP,					// un-float the Cx quadrant of the HCM on the Low side (of SPUC)
			  GPM_MPUTOGNDORDIFF_GP );							// un-float the MPU "bus"
		
	gpropenk( GPK_SPUCTOGNDORDIFF_GP,							// un-float SPUC
			  GPK_QMS2TOGNDORDIFF_GP );							// un-float QMSB

	cbitopen(  C5_MTXDISC_OR_MPU_HCM_GP,						// SPU (MPU-lines) & QMS to MTX
			   C32_QMSTOMUX_OR_MTX_GP,							// QMS across Vdiode (SPUC)
			   C24_APUDISC_OR_SX_GP,							// Get Sx pins off of APU and back to GND
			   C40_APUTOCSXM_OR_CP3_SB_CP5_GP,
			   C41_APUTOCSXO_OR_CP2_CP6_SC_GP, // );
			   C49_VBRGTOVBB_OR_DISC_GP ); 						// (shouldn't be done!)
	cbitclose( C57_GNDDISC_OR_SX_GP );
 					
	matoffl( connections, FALSE );

	hcmuxoff( MPUH_0_HCM_GP, HCM_VCP_RELAY,		 HCMUX_WAIT_OFF );
	hcmuxoff( MPUX_1_HCM_GP, HCM_CC_OR_SC_RELAY, HCMUX_WAIT_OFF );
	hcmuxoff( MPUX_3_HCM_GP, HCM_VREG_RELAY,	 HCMUX_WAIT_OFF );

	dspmode( Vboot_SPU, DSP_SP100, SP100_OFF );

	if( product == A491071_5 || product == A491071_3 || product == A491071 )
	{
		apu12set( RESETN_APU_GP, APU12_FV, DIG_HI, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
		apu12set( POK_APU_GP, APU12_FV, DIG_LO, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
		dpinforce( "Enable", "0", DIG_HI, DIG_LO, MS_ALL );
	}

	if( location == PROBETEST )
	{
		cbitclose( C52_PROBEC_GP );	//APU to SB
		if( product == A491071_5 || product == A491071_3 || product == A491071 )
			cbitclose( C38_CSXP_CSXM_DISC_OR_COMMON_GP );
	}
	
	for( Cx = CA; Cx < NUM_PHASES; ++Cx )
		FOR_EACH_SITE( site )
		{
			SetSubTestNumber( SubTestNmbr[DSIndex+Cx+(0*3)] );
			msLogResult( site, DSIndex+Cx+(0*3), v200uAresults1[Cx][site].value );

			SetSubTestNumber( SubTestNmbr[DSIndex+Cx+(1*3)] );
			msLogResult( site, DSIndex+Cx+(1*3), i200uAresults1[Cx][site].value );

			SetSubTestNumber( SubTestNmbr[DSIndex+Cx+(2*3)] );
			msLogResult( site, DSIndex+Cx+(2*3), v200uAresults2[Cx][site].value );

			SetSubTestNumber( SubTestNmbr[DSIndex+Cx+(3*3)] );
			msLogResult( site, DSIndex+Cx+(3*3), i200uAresults2[Cx][site].value );

			SetSubTestNumber( SubTestNmbr[DSIndex+Cx+(4*3)] );
			msLogResult( site, DSIndex+Cx+(4*3), v5mAresults1[Cx][site].value );

			SetSubTestNumber( SubTestNmbr[DSIndex+Cx+(5*3)] );
			msLogResult( site, DSIndex+Cx+(5*3), i5mAresults1[Cx][site].value );

			SetSubTestNumber( SubTestNmbr[DSIndex+Cx+(6*3)] );
			msLogResult( site, DSIndex+Cx+(6*3), v5mAresults2[Cx][site].value );

			SetSubTestNumber( SubTestNmbr[DSIndex+Cx+(7*3)] );
			msLogResult( site, DSIndex+Cx+(7*3), i5mAresults2[Cx][site].value );
		}
	DSIndex += ( 8 * NUM_PHASES );
		
//	if (Offline)
		alarmset( ALARM_OVERRANGE, ON );

	lwait( T_RELAY_BOTH );
	return( msSiteStat( MS_ALL ) );
} // END_ETS_PRGFLOW_FUNC

// Test Function: BootcapOK
ETS_PRGFLOW_FUNC BootcapOK( int DSIndex, LPCTSTR TestLabel )
{
	enum	direction { rising = 0, falling };

	CbootOutput_e phase;

	RESULTS_STR	bootcapTripPoint[NUM_SITES];

	char	*cCurrentArray[]	= { "ICA", "ICB", "ICC" }, 
			*cCurrentderiv[]	= { "ICAdt", "ICBdt", "ICCdt" };

	peaktype_e		peak_type[] = { PEAK_LO, PEAK_HI };

	int	site, direction;

	double	voltageAtTripPoint;

	if( location == PROBETEST && probe_pass != PREBAKE )
		return( msSiteStat( MS_ALL ) );

    //////////////////////////////////////
    // Update test numbering information
    SetTestNumber( TestNmbr[DSIndex] );
    SetSubTestNumber( SubTestNmbr[DSIndex] );
     
    /////////////////////////
    // Make connections
    //     SAMPLE: hvmatonl( VinConnections );

	// Connect APUs to Sx pins; float SPUs on Sx and connect them to Cx pins
	cbitclose( C24_APUDISC_OR_SX_GP, C25_SPUDISC_OR_VBRG_SX_GP, C26_SPUTOVBRG_OR_SX_GP, C27_SPUDISC_OR_CX_SX_GP/*, C28_SPUTOCX_OR_SX_GP,*/, C40_APUTOCSXM_OR_CP3_SB_CP5_GP, C41_APUTOCSXO_OR_CP2_CP6_SC_GP );
	cbitopen( C57_GNDDISC_OR_SX_GP, C19_APUTOSA_OR_ENABLE_GP );
	gprclosek( GPK23_SPUBL_GND_SPUBDIF_GP, GPK25_SPUCL_GND_SPUCLDIF_GP, GPK26_SPUDL_GND_SPUDLDIF_GP );

    lwait( T_RELAY_CLOSE );

	if( product == A491061 )
	{
		dpinforce( "Enable", "1", DIG_HI, DIG_LO, MS_ALL );
	}
	else
	{
		apu12set( RESETN_APU_GP, APU12_FV, DIG_HI, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	}
	lwait( 5 MS );
	Test_Mode_Key();

	Disable_QnA_WD();

	custMap.Mask0.frame.fields.content = 0xFFF;	//mask all faults
	custMap.Mask1.frame.fields.content = 0xFFF; //mask all faults
	custMap.Mask2.frame.fields.content = 0xFFF; //mask all faults
	custMap.SOFault0.frame.fields.content = 0;	//do not stop on fault
	custMap.SOFault1.frame.fields.content = 0;	//do not stop on fault
	custMap.config5.bcom.CPM = 0;

	serial.write( custMap.Mask0 );
	serial.write( custMap.Mask1 );
	serial.write( custMap.Mask2 );
	serial.write( custMap.SOFault0 );
	serial.write( custMap.SOFault1 );
	serial.write( custMap.config5 );
	serial.run();

	//////////////////////////////////////
	//	                           H H H
	//	                           A B C
	//	                           |L|L|L
	//							   |A|B|C
	//dpinforce("GATE_CONTROL_ALL", "101010", DIG_HI, DIG_LO, MS_ALL );
	lwait( 2 MS );

    /////////////////////////
    // Apply test condition
    //     SAMPLE: fssset( GP_FSS, FSS_FV, Force[DSIndex], FSS_100MA, FSS_NOCLAMP, FSS_NOCLAMP );

	// Sx set to Vbb; Cx set to 12 V
	apu12set( SXPINS_GP, APU12_FV, VBB_NOM-1, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );	//Ativoot : fixed repeatability issue: Change VBB=11V
	sp100set( CA_SPU_GP, SP_FVAWG, bootcapOK.dAWGArray[0], SP_30V, SP_100MA );
	sp100set( CB_SPU_GP, SP_FVAWG, bootcapOK.dAWGArray[0], SP_30V, SP_100MA );
	sp100set( CC_SPU_GP, SP_FVAWG, bootcapOK.dAWGArray[0], SP_30V, SP_100MA );

	sp100awgselect(CA_SPU_GP, bootcapOK.cAwgName, 1, 1, bootcapOK.iTotalNumPts, 0 );
	sp100awgselect(CB_SPU_GP, bootcapOK.cAwgName, 1, 1, bootcapOK.iTotalNumPts, 0 );
	sp100awgselect(CC_SPU_GP, bootcapOK.cAwgName, 1, 1, bootcapOK.iTotalNumPts, 0 );

	sp100adcmode(CA_SPU_GP, SP_MV_OFF, SP_MI_1X, 1 );
	sp100adcmode(CB_SPU_GP, SP_MV_OFF, SP_MI_1X, 1 );
	sp100adcmode(CC_SPU_GP, SP_MV_OFF, SP_MI_1X, 1 );

	dspmode( CA_SPU_GP, DSP_SP100, SP100_ION );
	dspmode( CB_SPU_GP, DSP_SP100, SP100_ION );
	dspmode( CC_SPU_GP, DSP_SP100, SP100_ION );

	mcuconnect( MCU_CH0, "GROUP%d GROUP%d GROUP%d", CA_SPU_GP, CB_SPU_GP, CC_SPU_GP );
     
    /////////////////////////
    // Take measurements
    //     SAMPLE: fssmi( GP_FSS, 50, 300 );

	mcurun( bootcapOK.cSeq ,MCU_NODIGITAL );

	namearray( cCurrentArray[CA], NAMEARRAY_SP100_IADC_DSP, CA_SPU_GP, 1 );
	namearray( cCurrentArray[CB], NAMEARRAY_SP100_IADC_DSP, CB_SPU_GP, 1 );
	namearray( cCurrentArray[CC], NAMEARRAY_SP100_IADC_DSP, CC_SPU_GP, 1 );


	/////////////////////////////////
	// Clean up the hardware

	mcuconnect( MCU_CHLOFF, "GROUP%d GROUP%d GROUP%d", CA_SPU_GP, CB_SPU_GP, CC_SPU_GP );

	dspmode( CA_SPU_GP, DSP_SP100, SP100_OFF );
	dspmode( CB_SPU_GP, DSP_SP100, SP100_OFF );
	dspmode( CC_SPU_GP, DSP_SP100, SP100_OFF );
	
	sp100adcmode(CA_SPU_GP, SP_MV_OFF, SP_MI_OFF, 1 );
	sp100adcmode(CB_SPU_GP, SP_MV_OFF, SP_MI_OFF, 1 );
	sp100adcmode(CC_SPU_GP, SP_MV_OFF, SP_MI_OFF, 1 );	

	sp100set( CA_SPU_GP, SP_OFF, 0.0, SP_100V, SP_100MA );
	sp100set( CB_SPU_GP, SP_OFF, 0.0, SP_100V, SP_100MA );
	sp100set( CC_SPU_GP, SP_OFF, 0.0, SP_100V, SP_100MA );

	apu12set( SXPINS_GP, APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

	cbitopen( C24_APUDISC_OR_SX_GP, C25_SPUDISC_OR_VBRG_SX_GP, C26_SPUTOVBRG_OR_SX_GP, C27_SPUDISC_OR_CX_SX_GP/*, C28_SPUTOCX_OR_SX_GP,*/, C40_APUTOCSXM_OR_CP3_SB_CP5_GP, C41_APUTOCSXO_OR_CP2_CP6_SC_GP );
	cbitclose( C57_GNDDISC_OR_SX_GP, C19_APUTOSA_OR_ENABLE_GP );	
	gpropenk( GPK23_SPUBL_GND_SPUBDIF_GP, GPK25_SPUCL_GND_SPUCLDIF_GP, GPK26_SPUDL_GND_SPUDLDIF_GP );
	

	/////////////////////////////
	// Find the trip points

	for( phase = CA; phase < NUM_PHASES; phase++ )
	{
		dspduplicate( cCurrentArray[phase], cCurrentderiv[phase], 2, bootcapOK.iTotalNumPts );
		dspsubtract( cCurrentArray[phase], cCurrentderiv[phase], cCurrentderiv[phase], 1, bootcapOK.iTotalNumPts-1);
		
		for( direction = rising; direction <= falling; direction++ )
		{
			int stop = bootcapOK.iSegmentStopPt[direction]-1, 
				start = bootcapOK.iSegmentStartPt[direction]+/*25*/ 30;	//Ativoot : fixed repeatability issue

			Results(dsppeakat( cCurrentderiv[phase], start, stop, peak_type[direction]), bootcapTripPoint, NUM_SITES, 1.0, 14.0);

			
			FOR_EACH_SITE(site)
			{
				if ( (bootcapTripPoint[site].value >= start) && (bootcapTripPoint[site].value <= stop) )
					voltageAtTripPoint = bootcapOK.AWGLoopUp (bootcapTripPoint[site].value - 5 );
				else
					voltageAtTripPoint = -99.0;

				msLogResult( site, DSIndex, voltageAtTripPoint );
			}
			SetSubTestNumber( SubTestNmbr[++DSIndex] );
		}
	}
	
     
    return( msSiteStat( MS_ALL ) ); // Return w/status
} // END_ETS_PRGFLOW_FUNC

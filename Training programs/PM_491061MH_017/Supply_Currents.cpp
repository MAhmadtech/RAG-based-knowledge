#include		"includes.h"

//	TTR Idea
//
//	- Added VOOR & VBRG testing here as well
//	* Use pattern-based test techniques

enum
{
	VBB_RESULTS = 0,		// 49106 just has VBB current measurements, but...
	VBRG_RESULTS,			// 49107 has VBRG current measurements too
	POWER_PINS				// Count of power-pin measurements
};

enum
{							// VBB & VBRG currents...
	VBB_4p5V = 0,			//	sleep & wake
	VBB_12V,				//	sleep & wake
	VBB_35V,				//	sleep
	VBB_50V,				//	sleep & wake
	IBB_MEASUREMENTS
};

enum
{							// OOR currents...
	VOOR_3V = 0,			//	(wake)
	VOOR_5p5V,				//	(wake)
	IOOR_MEASUREMENTS
};

enum
{							// VOOR ratio voltages...
	AOOR_3V = 0,
	AOOR_3p5V,
	AOOR_4V,
	AOOR_4p5V,
	AOOR_5V,
	AOOR_5p5V,
	AOOR_MEASUREMENTS
};

enum passNum_e
{
	UNINITD_PASS	= 0,
	PRE_PASS		= 1,	// used as DSIndex incrementer...
	POST_PASS		= 2
} passNum = UNINITD_PASS;

enum
{
	CS_Gain_7p5		=0,
	CS_Gain_10,
	CS_Gain_12p5,
	CS_Gain_15,
	CS_Gain_17p5,
	CS_Gain_20,
	CS_Gain_22p5,
	CS_Gain_25
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//	Supply & Reference: VBB functional operating range & VIO functional operating range
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//																																VBB 	Vreg	VCP 	VIO 	OOR 	Test Mode(s)			Stimulus									  Monitor
//	DATASHEET PARAMETER		   SYMBOL	TEST CONDITIONS					MIN	TYP	MAX	UNITS		Test Name				Type	Level	level	level	level	level	used					Pin			Stimulous Description				Pin		Monitor Output
//	---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//	VBB quiescent current		IBBQ	ENABLE-high, VBB=12V,			  -	 10	 17	  mA		Supply_IVBB_12V_Wake	CAS		 12		float	float	  3		  3		n\a						VBB, EN		Hold EN high, force VBB				VBB		Measure Current
//										All gate drive outputs low.		  "	  "	  "	   "		Supply_IVBB_4p5V_Wake	LL		4.5
//																		  "	  "	  "	   "		Supply_IVBB_50V_Wake	LL		 50
//	                        ---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//								IBBS	ENABLE < 300mV, sleep mode,		  -	  -	 10	  uA		Supply_IVBB_35V_Sleep	CAS		 35		float	float	  3		  3		n\a						VBB, EN		Hold EN low, force VBB				VBB		Measure Current
//										VBB < 35V						  "	  "	  "	   "		Supply_IVBB_4p5V_Sleep	LL		4.5
//																		  "	  "	  "	   "		Supply_IVBB_50V_Sleep	LL		 50
//	---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//	VIO Quiescent Current		IIOQ	Active State					  -	  -	 20   mA		Supply_VIO_3V_Wake		CAS		 12		float	float	  3		  3		n\a						VIO			Hold EN high,						VIO		Measure Current
//																		  "	  "	  "	   "		Supply_VIO_5p5V_Wake	CAS								 5.5													force VIO = 3 and 5.5
//	                        ---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//								IIOS	Sleep State,  ENABLE < 300mV,	  -	  -  10	  uA		Supply_VIO_3V_Sleep		CAS		 12		float	float	  3		  3		n\a						VIO			Hold EN high,						VIO		Measure Current
//										SDI < 300mV, 					  "	  "	  "	   "		Supply_VIO_5p5V_Sleep	CAS								 5.5													force VIO = 3 and 5.5
//										SCK < 300mV, STRn = VIO
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//	Current Sense Amplifiers: Output Offset Reference
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//	Output Offset Reference 	IOOR	All CSxO outputs unloaded		  -	  -	  3	  mA		Supply_iVOOR_3V			CAS		12		15.5	15.5	  3		  3		n\a						VOOR		Force VOOR to 3V and 5.5V			VOOR	Measure Current
//	Input Current														  "	  "	  "	   "		Supply_iVOOR_5p5V		CAS										5.5
//	Output Offset Ratio			AOO										1.99  2	2.01 VOOR/VOOS	VOOS_RATIO_VOOR3V		CAS		12		15.5	15.5	  3		  3		tm_cs_atb[2:0] = "111"	VOOR\SPI	Set VOOR, TM to output VOOR to ATB	SDO		Measure VOOS and calculate ratio
//																		  "	  "	  "		"		VOOS_RATIO_VOOR4p25V	CAS									   4.25		tm_cs_atb[2:0] = "111"	VOOR\SPI	Set VOOR. TM to output VOOR to ATB	SDO		Measure VOOS and calculate ratio
//																		  "	  "	  "		"		VOOS_RATIO_VOOR5p5V		CAS										5.5		n\a						VOOR\		Set VOOR, set CS1M and CS1P to 0V	CS1O	Measure CS1O, assume this is VOOR
//																																																CS1M\CS1P
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
static namesetEntry_t	names106[] = 
{
	{ NAME_SP100,	VCP_SPU_GP,		"Vcp"			},
	{ NAME_SP100,	VREG_SPU_GP,	"Vreg"			},
	{ NAME_SP100,	VBB_SPU_GP,		"Vbb/Vbrg"		},
	{ NAME_APU12,	VBB_APU_GP,		"Vbb/Vbrg"		},
	{ NAME_APU12,	VIO_APU_GP,		"Vio"			},
	{ NAME_APU12,	OOR_APU_GP,		"Voor"			},
	{ NAME_APU12,	ENABLE_APU_GP,	"ENABLE"		},
	{ NAME_QMS,		SDO_QMS_GP,		"OOR divider"	}
};

static namesetEntry_t	names107[] =
{
	{ NAME_SP100,	SPU_C_SPU_GP,	"Vcp"		},
	{ NAME_SP100,	VREG_SPU_GP,	"Vreg"		},
	{ NAME_SP100,	VBB_SPU_GP,		"Vbb"		},
	{ NAME_SP100,	SPU_C_GP,		"Vbrg"		},
	{ NAME_APU12,	RESETN_APU_GP,	"RESETn"	}
};

//-----------------------------------------------------------
// Results cache for pre-stress supply current measurements
//
	RESULTS_STR	preIBB_sleep_4p5V	[POWER_PINS * NUM_SITES];
	RESULTS_STR	preIBB_sleep_12V	[POWER_PINS * NUM_SITES];
	RESULTS_STR	preIBB_sleep_28V	[POWER_PINS * NUM_SITES];
	RESULTS_STR	preIBB_sleep_35V	[POWER_PINS * NUM_SITES];
	RESULTS_STR	preIBB_sleep_50V	[POWER_PINS * NUM_SITES];
	RESULTS_STR	preIBB_wake_4p5V	[POWER_PINS * NUM_SITES];
	RESULTS_STR	preIBB_wake_12V		[POWER_PINS * NUM_SITES];
	RESULTS_STR	preIBB_wake_35V		[POWER_PINS * NUM_SITES];
	RESULTS_STR	preIBB_wake_50V		[POWER_PINS * NUM_SITES];
	RESULTS_STR	preIIO_sleep_3V					 [NUM_SITES];
	RESULTS_STR	preIIO_sleep_5p5V				 [NUM_SITES];
	RESULTS_STR	preIIO_wake_3V					 [NUM_SITES];
	RESULTS_STR	preIIO_wake_5p5V				 [NUM_SITES];
	RESULTS_STR	preIOOR_3V						 [NUM_SITES];
	RESULTS_STR	preIOOR_5p5V					 [NUM_SITES];
	RESULTS_STR	preVOOR_3V						 [NUM_SITES];
	RESULTS_STR	preVOOR_4p25V					 [NUM_SITES];
	RESULTS_STR	preVOOR_5p5V					 [NUM_SITES];

// Test Function: Supply_Currents
ETS_PRGFLOW_FUNC Supply_Currents( int DSIndex, LPCTSTR TestLabel )
{
	RESULTS_STR	postIBB_sleep_4p5V	[POWER_PINS * NUM_SITES],	*IBB_sleep_4p5V	;
	RESULTS_STR	postIBB_sleep_12V	[POWER_PINS * NUM_SITES],	*IBB_sleep_12V	;
	RESULTS_STR	postIBB_sleep_28V	[POWER_PINS * NUM_SITES],	*IBB_sleep_28V	;
	RESULTS_STR	postIBB_sleep_35V	[POWER_PINS * NUM_SITES],	*IBB_sleep_35V	;
	RESULTS_STR	postIBB_sleep_50V	[POWER_PINS * NUM_SITES],	*IBB_sleep_50V	;
	RESULTS_STR	postIBB_wake_4p5V	[POWER_PINS * NUM_SITES],	*IBB_wake_4p5V	;
	RESULTS_STR	postIBB_wake_12V	[POWER_PINS * NUM_SITES],	*IBB_wake_12V	;
	RESULTS_STR	postIBB_wake_35V	[POWER_PINS * NUM_SITES],	*IBB_wake_35V	;
	RESULTS_STR	postIBB_wake_50V	[POWER_PINS * NUM_SITES],	*IBB_wake_50V	;
	RESULTS_STR	postIIO_sleep_3V				 [NUM_SITES],	*IIO_sleep_3V	;
	RESULTS_STR	postIIO_sleep_5p5V				 [NUM_SITES],	*IIO_sleep_5p5V	;
	RESULTS_STR	postIIO_wake_3V					 [NUM_SITES],	*IIO_wake_3V	;	
	RESULTS_STR	postIIO_wake_5p5V				 [NUM_SITES],	*IIO_wake_5p5V	;
	RESULTS_STR	postIOOR_3V						 [NUM_SITES],	*IOOR_3V		;	
	RESULTS_STR	postIOOR_5p5V					 [NUM_SITES],	*IOOR_5p5V		;
/*	RESULTS_STR	postVOOR_3V						 [NUM_SITES],	*VOOR_3V		;	
	RESULTS_STR	postVOOR_4p25V					 [NUM_SITES],	*VOOR_4p25V		;
	RESULTS_STR	postVOOR_5p5V					 [NUM_SITES],	*VOOR_5p5V		;
*/

	RESULTS_STR VOOR_3p0V[NUM_SITES],
				VOOR_3p5V[NUM_SITES],
				VOOR_4p0V[NUM_SITES],
				VOOR_4p5V[NUM_SITES],
				VOOR_5p0V[NUM_SITES],
				VOOR_5p5V[NUM_SITES];

	RESULTS_STR VOOS_3p0V[NUM_SITES],
				VOOS_3p5V[NUM_SITES],
				VOOS_4p0V[NUM_SITES],
				VOOS_4p5V[NUM_SITES],
				VOOS_5p0V[NUM_SITES],
				VOOS_5p5V[NUM_SITES];



	int			site;
	char		buf[BUFSIZ];

	static int	SPUx_POWER = -1,							// Choose group associated with the DUT-type (VBB for both, VBRG for '107 only)
				powerRsrcCnt = 0;							// Sets whether power-supply currents are 1 or 2 measurements (VBB for both, VBRG for '107 only)

	double		AOO_ratio[NUM_SITES];

	double		OOR_Voltage[]	= { 3.0, 3.5, 4.0, 4.5, 5.0, 5.5 };

	switch( TestNmbr[DSIndex] )
	{
	case SUPPLY_CURRENTS:
		cbitopen( C0_VBBCAPTODISCHARGE_OR_VBB_GP, C1_VREGCPCAPTODISCHARGE_OR_VREGCP_GP, C2_VCPCPCAPTODISCHARGE_OR_VCPCP_GP );

		memset( preIBB_sleep_4p5V,	 0x0, sizeof(preIBB_sleep_4p5V	) );	// don't use old data as real data!
		memset( preIBB_sleep_12V,	 0x0, sizeof(preIBB_sleep_12V	) );
		memset( preIBB_sleep_28V,	 0x0, sizeof(preIBB_sleep_28V	) );
		memset( preIBB_sleep_35V,	 0x0, sizeof(preIBB_sleep_35V	) );
		memset( preIBB_sleep_50V,	 0x0, sizeof(preIBB_sleep_50V	) );
		memset( preIBB_wake_4p5V,	 0x0, sizeof(preIBB_wake_4p5V	) );
		memset( preIBB_wake_12V,	 0x0, sizeof(preIBB_wake_12V	) );
		memset( preIBB_wake_35V,	 0x0, sizeof(preIBB_wake_35V	) );
		memset( preIBB_wake_50V,	 0x0, sizeof(preIBB_wake_50V	) );
		memset( preIIO_sleep_3V,	 0x0, sizeof(preIIO_sleep_3V	) );
		memset( preIIO_sleep_5p5V,	 0x0, sizeof(preIIO_sleep_5p5V	) );
		memset( preIIO_wake_3V,		 0x0, sizeof(preIIO_wake_3V		) );
		memset( preIIO_wake_5p5V,	 0x0, sizeof(preIIO_wake_5p5V	) );
		memset( preIOOR_3V,			 0x0, sizeof(preIOOR_3V			) );
		memset( preIOOR_5p5V,		 0x0, sizeof(preIOOR_5p5V		) );
		memset( preVOOR_3V,			 0x0, sizeof(preVOOR_3V			) );
		memset( preVOOR_4p25V,		 0x0, sizeof(preVOOR_4p25V		) );
		memset( preVOOR_5p5V,		 0x0, sizeof(preVOOR_5p5V		) );

		passNum			= PRE_PASS;
		IBB_sleep_4p5V	= preIBB_sleep_4p5V;				// point at the "pre" data-repository so that it's here when we return for delta calculations
		IBB_sleep_12V	= preIBB_sleep_12V;
		IBB_sleep_28V	= preIBB_sleep_28V;
		IBB_sleep_35V	= preIBB_sleep_35V;
		IBB_sleep_50V	= preIBB_sleep_50V;
		IBB_wake_4p5V	= preIBB_wake_4p5V;
		IBB_wake_12V	= preIBB_wake_12V;
		IBB_wake_35V	= preIBB_wake_35V;
		IBB_wake_50V	= preIBB_wake_50V;
		IIO_sleep_3V	= preIIO_sleep_3V;
		IIO_sleep_5p5V	= preIIO_sleep_5p5V;
		IIO_wake_3V		= preIIO_wake_3V;
		IIO_wake_5p5V	= preIIO_wake_5p5V;
		IOOR_3V			= preIOOR_3V;
		IOOR_5p5V		= preIOOR_5p5V;
/*		VOOR_3V			= preVOOR_3V;
		VOOR_4p25V		= preVOOR_4p25V;
		VOOR_5p5V		= preVOOR_5p5V;
*/
		break;

	case SUPPLY_CURRENTS2:
		if( !StressEnabled )
			return msSiteStat( MS_ALL );					// skipped SHOVE testing, so no post-stress supply-deltas to test (the 2nd time in)

		passNum			= POST_PASS;
		IBB_sleep_4p5V	= postIBB_sleep_4p5V;				// point at the "post" data-repository so that it's here when we return for delta calculations
		IBB_sleep_12V	= postIBB_sleep_12V;
		IBB_sleep_28V	= postIBB_sleep_28V;
		IBB_sleep_35V	= postIBB_sleep_35V;
		IBB_sleep_50V	= postIBB_sleep_50V;
		IBB_wake_4p5V	= postIBB_wake_4p5V;
		IBB_wake_12V	= postIBB_wake_12V;
		IBB_wake_35V	= postIBB_wake_35V;
		IBB_wake_50V	= postIBB_wake_50V;
		IIO_sleep_3V	= postIIO_sleep_3V;
		IIO_sleep_5p5V	= postIIO_sleep_5p5V;
		IIO_wake_3V		= postIIO_wake_3V;
		IIO_wake_5p5V	= postIIO_wake_5p5V;
		IOOR_3V			= postIOOR_3V;
		IOOR_5p5V		= postIOOR_5p5V;
/*		VOOR_3V			= postVOOR_3V;
		VOOR_4p25V		= postVOOR_4p25V;
		VOOR_5p5V		= postVOOR_5p5V;
*/

		// DUTs are in powered-up/default state; need to power-down for re-setup for VBB @50V (w/SPU), etc.
		if( product == A491061 )							// 49107 uses RESETn & 49106 uses ENABLE to signal "power-up asleep" mode
			dpinforce( "Enable", "0", DIG_HI, DIG_LO, MS_ALL );
		else
			apu12set( RESETN_APU_GP, APU12_FV, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );	

		apu12set( VREG_APU_GP, APU12_FV, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
		apu12set( VBB_APU_GP, APU12_FV, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

		lwait( 1 MSEC );			// Discharge capacitors.

		if( product == A491061 )
		{
			apu12set( VIO_APU_GP, APU12_OFF, 0.0, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );
			apu12set( OOR_APU_GP, APU12_OFF, 0.0, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );
		}
		apu12set( VREG_APU_GP, APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
		apu12set( VBB_APU_GP, APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

		dpindisconnect( MS_ALL, NULL );

		cbita_open( 0xFFFF );
		cbitb_open( 0xFFFF );
		cbitc_open( 0xFFFF );
		cbitd_open( 0x7FFF );		// leave C63_GPR_EN closed

		if( product == A491071_5 || product == A491071_3 || product == A491071 )
			cbitclose(  C50_PROBEA_GP,	
					    C51_PROBEB_GP,	
					    C52_PROBEC_GP );	
				    
		gprclear( );

		hcmuxclr();		
		
		matsiteclr( MS_ALL );
		break;
	
	default:
		sprintf( buf, "\"%s\" was called with an unexpected test-number [%d]", __FUNCTION__, TestNmbr[DSIndex] ); 
		etswarning( buf );
		return msSiteStat( MS_ALL );						// not a known supply-current test
	}

	SetTestNumber( TestNmbr[DSIndex] );

	alarmset( ALARM_OVERRANGE, OFF );

	//----------------------------------------------------------------------------------------------------------//	//-------------------------------------------------------------------------------------------------	//
	//								C o m b i n a t i o n   S t a t e s											//	//								R e s o u r c e   A s s i g n m e n t								//
	//----------------------------------------------------------------------------------------------------------//	//-------------------------------------------------------------------------------------------------	//
	//	VBB		VIO	*	VOOR *	VREG	VCP		VBRG ^	CS1M/P	EN/RESETn	Measurement/Datalog		  '106 '107	//	//		Pin			Type		Group ID						Comment/Usage						//
	//	===		===		====	====   =====	====	======	=========	========================== ===	===	//	//		=======		=======		===========================		=========================			//
	//	4.5		 3		 3		  -		 -		4.5		  -			L		Imeas VBB (sleep)			X	 X	//	//		VBB			SPU-B		VBB_SPU_GP						VBB or VBB/VBRG named SPUx_POWER	//	
	//	4.5		 3		 3		  -		 -		4.5		  -			L		Imeas VBRG (sleep)		 		 X	//	//		VBRG		SPU-C/MAT	VBRG_SPU_GP						'106 close xK49	(49107 only)		//
	//	 12		 3		 3		  -		 -		 12		  -			L		Imeas VIO (sleep)			X	  	//	//		VIO			APU			VIO_APU_GP															//
	//	 12	    5.5		 3		  -		 -		 12		  -			L		Imeas VIO (sleep)			X	  	//	//		VCP			SPU-A		VCP_SPU_GP															//
	//	 35		 3		 3		  -		 -		 35		  -			L		Imeas VBB (sleep)			X	 X	//	//		VREG		SPU-D		VREG_SPU_GP															//
	//	 35		 3		 3		  -		 -		 35		  -			L		Imeas VBRG (sleep)		 		 X	//	//		RESETn		APU			RESETN_DIGQTMU_GP				Sleep mode		(49107 only)		//
	//	 50		 3		 3		  -		 -		 50		  -			L		Imeas VBB (sleep)			X	 X	//	//		CS1M/P		APU			CS1M_APU_GP/CS1P_APU_GP			VOOR			(49106 only)		//
	//	 50		 3		 3		  -		 -		 50		  -			L		Imeas VBRG (sleep)		 		 X	//	//		SDO			QMS/DIG		SDO_QMS_GP						TM output		(49106 only)		//
	//	4.5		 3		 3		  -		 -		4.5		  -			H		Imeas VBB (wake)			X	 X	//	//		VOOR		APU			OOR_APU_GP						VOOR			(49106 only)		//
	//	4.5		 3		 3		  -		 -		4.5		  -			H		Imeas VBRG (wake)		 		 X	//	//		EN			APU			ENABLE_DIGQTMU_GP				Sleep mode		(49106 only)		//
	//	 12		 3		 3		  -		 -		 12		  -			H		Imeas VIO (wake)			X	  	//	//		SCK			DIG			SCK_DIGQTMU_GP					TM write		(49106 only)		//
	//	 12		 3		 3		  -		 -		 12		  -			H		Imeas VBRG (wake)		 		 X	//	//		STRn		DIG			STRN_DIGQTMU_GP					TM write		(49106 only)		//
	//	 12	    5.5		 3		  -		 -		 12		  -			H		Imeas VIO (wake)			X	  	//	//-------------------------------------------------------------------------------------------------	//
	//	 50		 3		 3		  -		 -		 50		  -			H		Imeas VBB (wake)			X	 X	//			
	//	 50		 3		 3		  -		 -		 50		  -			H		Imeas VBRG (wake)			X	 X	//
	//	 12		 3		 3		15.5	15.5	 12		  -			H		Imeas VOOR, Vmeas SDO (ATB) X		//		
	//	 12		 3	    4.25	15.5	15.5	 12		  -			H		Imeas VOOR, Vmeas SDO (ATB) X		//		
	//	 12		 3	    5.5		15.5	15.5	 12		  -			H		Imeas VOOR					X		//		
	//	 12		 3	    5.5		15.5	15.5	 12		  0			H		Vmeas CS1O					X		//		
	//----------------------------------------------------------------------------------------------------------//
	//						* 49106 only			 ^ 49107 only

	switch( product )
	{
	case A491061:
		namesetl( names106, _countof(names106) );

		if( !powerRsrcCnt )
		{
			powerRsrcCnt = VBB_RESULTS+1;					// Just VBB to Imeasure
			SPUx_POWER = SPUX_POWER_106_GP;					// ...and the group we'll use just has VBB SPUs in it
		}
		cbitclose(	C18_DPINDISC_OR_HX_LX_GP,				// C19	- APU to EN
					C60_GNDDISC_OR_CSXM_GP					// C60	- CSM to GND
		);				
		gprclosem( GPM_UP3_APU_GP,							// APU to VIO					UP3
				   GPM_UP1_APU_GP,							// APU to VOOR					UP1
				   GPM_UP4_SPUD_GP							// SPU-D to VREG				UP4
				   
		);
		maton( SPUA_H_MATIN_GP, VCP_MTX_MAT_GP, false );	// SPU-A to VCP
		goto common;

	case A491071:
	case A491071_5:
	case A491071_3:
		namesetl( names107, _countof(names107) );
		if( !powerRsrcCnt )
		{
			powerRsrcCnt = VBRG_RESULTS+1;					// VBB and VBRG to Imeasure
			SPUx_POWER = SPUX_POWER_107_GP;					// ...and the group we'll use has VBB & VBRG SPUs in it (interleaved -- per-site)
		}
		cbitclose( C49_VBRGTOVBB_OR_DISC_GP );				// C49	- VBRG to VBB (N/C -- actuate to open connection)
		gprclosem( GPM_UP1_APU_GP );						// APU to RESETn				UP1
		maton( SPUC_H_MATIN_GP, VBRG_MTX_MAT_GP, false );	// SPU-C to VBRG
	common:
		cbitclose( C6_DPINTOGXYDIV_OR_DIRECT_GP,			// C6   - DPIN Bypass Gxy for TDR
				   C16_SDOTODPIN_OR_BUFFER_GP,				// C16	- SDO to Buffer or D3
				   C19_APUTOSA_OR_ENABLE_GP,				// C19	- APU to EN
				   C38_CSXP_CSXM_DISC_OR_COMMON_GP,			// C38	- M \ P Common
				   C57_GNDDISC_OR_SX_GP,					// C57	- S to GND
				   C59_GNDDISC_OR_LSSX_GP					// C59	- LSS to GND
		);
		gprclosem( GPM_UP2_SPUB_GP );						// SPU-B to VBB					UP2
		break;
	}
	lwait( T_MIXED_CLOSE );

	// "Set / Wait / Measure" approach...
	//
	//************************//
	// Power Up in Sleep mode //
	//************************//
	sp100clamp( SPUx_POWER, SP_NOCLAMP, SP_NOCLAMP, SP_NOCLAMP, SP_NOCLAMP );	//turn the clamps off, seems to be an EFMEA issue on some failure mode

	if( product == A491061 )								// 49107 uses RESETn & 49106 uses ENABLE to signal "power-up asleep" mode
		dpinforce( "Enable", "0", DIG_HI, DIG_LO, MS_ALL );
	else
		apu12set( RESETN_APU_GP, APU12_FV, DIG_LO, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );	

	sp100setcapload( SPUx_POWER, SP_FV, VBB_MIN, SP_100V, SP_1MA, 5*Tramp(VBB_MIN, 1.1, 0.1) );				// VBB	- SPU forcing 4.5 (from 0V) @1mA into 0.1uF
	if( product == A491061 )
		apu12set( AUX_POWER_106_GP, APU12_FV, VIO_MIN, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );				// VIO & OOR  - APU forcing  3V @100mA

	custMap.reset();										// power-up: clear/initialize the shadow-registers
	tmMap.reset();
	lwait( 10 MS );
	SetSubTestNumber( SubTestNmbr[DSIndex] );				// T0: Supply_IVBB_4p5V_Sleep
	sp100mi( SPUx_POWER, SP_MV_1X, SP_MI_100X, 10, 2 );													// 50mS is LCD of 100 & 120 Hz; TTR: reduce precision in favor of time [SBK]
	groupgetresults( IBB_sleep_4p5V, NUM_SITES * powerRsrcCnt );
	msScaleDataAll( 1e3, IBB_sleep_4p5V, NUM_SITES * powerRsrcCnt );	// to uA from mA
	if( passNum == POST_PASS )
	{
		msLogResultAll( DSIndex, IBB_sleep_4p5V, NUM_SITES * powerRsrcCnt, VBB_RESULTS, powerRsrcCnt );
		FOR_EACH_SITE(site)									// log the delta: post - pre
			IBB_sleep_4p5V[site*POWER_PINS+VBB_RESULTS].value -= preIBB_sleep_4p5V[site*POWER_PINS+VBB_RESULTS].value;			
//			IBB_sleep_4p5V[site].value -= preIBB_sleep_4p5V[site].value;	//AMCT fixed incorrect data arrays
		SetSubTestNumber( SubTestNmbr[++DSIndex] );			// T50: Supply_IVBB_4p5V_Sleep_Delta
	}
	msLogResultAll( DSIndex, IBB_sleep_4p5V, NUM_SITES * powerRsrcCnt, VBB_RESULTS, powerRsrcCnt );

	SetSubTestNumber( SubTestNmbr[++DSIndex] );				// T700: Supply_IVBRG_4p5V_Sleep
	if( product == A491071_5 || product == A491071_3 || product == A491071 )
	{
		if( passNum == POST_PASS )
		{
			msLogResultAll( DSIndex, IBB_sleep_4p5V, NUM_SITES * powerRsrcCnt, VBRG_RESULTS, powerRsrcCnt );
			FOR_EACH_SITE(site)								// log the delta: post - pre
				IBB_sleep_4p5V[site*POWER_PINS+VBRG_RESULTS].value -= preIBB_sleep_4p5V[site*POWER_PINS+VBRG_RESULTS].value;	
			SetSubTestNumber( SubTestNmbr[++DSIndex] );		// T750: Supply_IVBRG_4p5V_Sleep_Delta
		}
		msLogResultAll( DSIndex, IBB_sleep_4p5V, NUM_SITES * powerRsrcCnt, VBRG_RESULTS, powerRsrcCnt );
	}
	sp100setcapload( SPUx_POWER, SP_FV, VBB_NOM, SP_100V, SP_1MA, 5*Tramp(VBB_NOM - VBB_MIN, 1.1, 0.1) );		// VBB	- SPU forcing 12V (from 4.5V) @1mA into 0.1uF
	
	if( product == A491061 )
	{
		lwait( 25 MS );//AMTC is none of wait//
		
		DSIndex += passNum;
		SetSubTestNumber( SubTestNmbr[DSIndex] );			// T600: Supply_VIO_3V_Sleep
		apu12mi( VIO_APU_GP, APU12_MI_1X, 100, 10.0 );
		groupgetresults( IIO_sleep_3V, NUM_SITES );
		msScaleDataAll( 1e3, IIO_sleep_3V, NUM_SITES );		// to uA from mA
		if( passNum == POST_PASS )
		{
			msLogResultAll( DSIndex, IIO_sleep_3V );
			FOR_EACH_SITE(site)								// log the delta: post - pre
				IIO_sleep_3V[site].value -= preIIO_sleep_3V[site].value;
			SetSubTestNumber( SubTestNmbr[++DSIndex] );		// T650: Supply_VIO_3V_Sleep_Delta
		}
		msLogResultAll( DSIndex, IIO_sleep_3V );

		apu12setcapload( VIO_APU_GP, APU12_FV, VIO_MAX, APU12_10V, APU12_1MA, 3, APU12_PIN_TO_VI );			// VIO	- APU forcing  5.5V @1mA
		lwait( 25 MSEC );lwait( 2 MS );//AMTC //

		SetSubTestNumber( SubTestNmbr[++DSIndex] );			// T601: Supply_VIO_5p5V_Sleep
		//	apu12mi( VIO_APU_GP, APU12_MI_1X, 100, 10.0 );
		apu12mi( VIO_APU_GP, APU12_MI_10X, 100, 10.0 );//AMTC
		groupgetresults( IIO_sleep_5p5V, NUM_SITES );
		msScaleDataAll( 1e3, IIO_sleep_5p5V, NUM_SITES );	// to uA from mA
		if( passNum == POST_PASS )
		{
			msLogResultAll( DSIndex, IIO_sleep_5p5V );
			FOR_EACH_SITE(site)								// log the delta: post - pre
				IIO_sleep_5p5V[site].value -= preIIO_sleep_5p5V[site].value;
			SetSubTestNumber( SubTestNmbr[++DSIndex] );		// T651: Supply_VIO_5p5V_Sleep_Delta
		}
		msLogResultAll( DSIndex, IIO_sleep_5p5V );

		apu12setcapload( VIO_APU_GP, APU12_FV, VIO_MIN, APU12_10V, APU12_1MA, 3, APU12_PIN_TO_VI );			// VIO	- APU forcing  5.5V @1mA
	}
	else
		DSIndex += (passNum * 2);


	sp100setcapload( SPUx_POWER, SP_FV, VBB_NOM+(VBB_EEPROM - VBB_NOM)/2, SP_100V, SP_1MA, 5*Tramp(VBB_SLEEP_HI - VBB_NOM, 1.1, 0.1) );
	sp100setcapload( SPUx_POWER, SP_FV, VBB_EEPROM, SP_100V, SP_1MA, 5*Tramp(VBB_SLEEP_HI - VBB_NOM, 1.1, 0.1) );
	lwait( 2 MSEC );

	SetSubTestNumber( SubTestNmbr[++DSIndex] );				// T1: Supply_IVBB_28V_Sleep
	sp100mi( SPUx_POWER, SP_MV_1X, SP_MI_10X, 10, 2 );													// VBB	- SPU forcing 12V (from 12V) @1mA into 0.1uF
	groupgetresults( IBB_sleep_28V, NUM_SITES * powerRsrcCnt );
	msScaleDataAll( 1e3, IBB_sleep_28V, NUM_SITES * powerRsrcCnt );	// to uA from mA
	if( passNum == POST_PASS )
	{
		msLogResultAll( DSIndex, IBB_sleep_28V, NUM_SITES * powerRsrcCnt, VBB_RESULTS, powerRsrcCnt );
		FOR_EACH_SITE(site)									// log the delta: post - pre
			IBB_sleep_28V[site*powerRsrcCnt+VBB_RESULTS].value -= preIBB_sleep_28V[site*powerRsrcCnt+VBB_RESULTS].value;			
		SetSubTestNumber( SubTestNmbr[++DSIndex] );			// T51: Supply_IVBB_35V_Sleep_delta
	}
	msLogResultAll( DSIndex, IBB_sleep_28V, NUM_SITES * powerRsrcCnt, VBB_RESULTS, powerRsrcCnt );

	SetSubTestNumber( SubTestNmbr[++DSIndex] );				// T701: Supply_IVBRG_28V_Sleep
	if( product == A491071_5 || product == A491071_3 || product == A491071 )
	{
		if( passNum == POST_PASS )
		{
			msLogResultAll( DSIndex, IBB_sleep_28V, NUM_SITES * powerRsrcCnt, VBRG_RESULTS, powerRsrcCnt );
			FOR_EACH_SITE(site)								// log the delta: post - pre
				IBB_sleep_28V[site*POWER_PINS+VBRG_RESULTS].value -= preIBB_sleep_28V[site*POWER_PINS+VBRG_RESULTS].value;		
			SetSubTestNumber( SubTestNmbr[++DSIndex] );		// T751: Supply_IVBRG_328_Sleep_delta
		}
		msLogResultAll( DSIndex, IBB_sleep_28V, NUM_SITES * powerRsrcCnt, VBRG_RESULTS, powerRsrcCnt );
	}
	else if( passNum == POST_PASS )
		++DSIndex;

	sp100setcapload( SPUx_POWER, SP_FV, VBB_EEPROM+(VBB_SLEEP_HI - VBB_EEPROM)/2, SP_100V, SP_1MA, 5*Tramp(VBB_SLEEP_HI - VBB_NOM, 1.1, 0.1) );
	sp100setcapload( SPUx_POWER, SP_FV, VBB_SLEEP_HI, SP_100V, SP_1MA, 5*Tramp(VBB_SLEEP_HI - VBB_NOM, 1.1, 0.1) );
	lwait( 2 MSEC );

	SetSubTestNumber( SubTestNmbr[++DSIndex] );				// T1: Supply_IVBB_35V_Sleep
	sp100mi( SPUx_POWER, SP_MV_1X, SP_MI_10X, 10, 2 );													// VBB	- SPU forcing 35V (from 12V) @1mA into 0.1uF
//	sp100mi( SPUx_POWER, SP_MV_1X, SP_MI_10X, 200, 5 );//DEBUG_SAY
	groupgetresults( IBB_sleep_35V, NUM_SITES * powerRsrcCnt );
	msScaleDataAll( 1e3, IBB_sleep_35V, NUM_SITES * powerRsrcCnt );	// to uA from mA
	if( passNum == POST_PASS )
	{
		msLogResultAll( DSIndex, IBB_sleep_35V, NUM_SITES * powerRsrcCnt, VBB_RESULTS, powerRsrcCnt );
		FOR_EACH_SITE(site)									// log the delta: post - pre
			IBB_sleep_35V[site*powerRsrcCnt+VBB_RESULTS].value -= preIBB_sleep_35V[site*powerRsrcCnt+VBB_RESULTS].value;			
		SetSubTestNumber( SubTestNmbr[++DSIndex] );			// T51: Supply_IVBB_35V_Sleep_delta
	}
	msLogResultAll( DSIndex, IBB_sleep_35V, NUM_SITES * powerRsrcCnt, VBB_RESULTS, powerRsrcCnt );

	SetSubTestNumber( SubTestNmbr[++DSIndex] );				// T701: Supply_IVBRG_35V_Sleep
	if( product == A491071_5 || product == A491071_3 || product == A491071 )
	{
		if( passNum == POST_PASS )
		{
			msLogResultAll( DSIndex, IBB_sleep_35V, NUM_SITES * powerRsrcCnt, VBRG_RESULTS, powerRsrcCnt );
			FOR_EACH_SITE(site)								// log the delta: post - pre
				IBB_sleep_35V[site*POWER_PINS+VBRG_RESULTS].value -= preIBB_sleep_35V[site*POWER_PINS+VBRG_RESULTS].value;		
			SetSubTestNumber( SubTestNmbr[++DSIndex] );		// T751: Supply_IVBRG_35V_Sleep_delta
		}
		msLogResultAll( DSIndex, IBB_sleep_35V, NUM_SITES * powerRsrcCnt, VBRG_RESULTS, powerRsrcCnt );
	}
	else if( passNum == POST_PASS )
		++DSIndex;

	sp100setcapload( SPUx_POWER, SP_FV, VBB_MAX, SP_100V, SP_1MA, 5*Tramp(VBB_MAX - VBB_SLEEP_HI, 1.1, 0.1) );
	lwait( 2 MSEC );

	++DSIndex;
	SetSubTestNumber( SubTestNmbr[DSIndex] );				// T2: Supply_IVBB_50V_Sleep
	
	if( temperature == COLD )
		sp100mi( SPUx_POWER, SP_MV_1X, SP_MI_1X, 10, 2 );														// VBB	- SPU forcing 50V (from 35V) @100mA into 0.1uF
	else
		sp100mi( SPUx_POWER, SP_MV_1X, SP_MI_10X, 10, 2 );														// VBB	- SPU forcing 50V (from 35V) @100mA into 0.1uF

	groupgetresults( IBB_sleep_50V, NUM_SITES * powerRsrcCnt );
	msScaleDataAll( 1e3, IBB_sleep_50V, NUM_SITES * powerRsrcCnt );	// to uA from mA
	if( passNum == POST_PASS )
	{
		msLogResultAll( DSIndex, IBB_sleep_50V, NUM_SITES * powerRsrcCnt, VBB_RESULTS, powerRsrcCnt );
		if(fastBin()) return( msSiteStat( MS_ALL ) );

		FOR_EACH_SITE(site)									// log the delta: post - pre
		{
			//AMTC fixed log issue
			if( product == A491071_5 || product == A491071_3 || product == A491071 )	//AMCT fixed Mar 30, 20
				IBB_sleep_50V[site*POWER_PINS+VBB_RESULTS].value -= preIBB_sleep_50V[site*POWER_PINS+VBB_RESULTS].value;	
			else	//AMCT fixed Mar 30, 20
				IBB_sleep_50V[site].value -= preIBB_sleep_50V[site].value;	//AMCT fixed incorrect data arrays	
		}
		SetSubTestNumber( SubTestNmbr[++DSIndex] );			// T52: Supply_IVBB_50V_Sleep_delta
	}
	msLogResultAll( DSIndex, IBB_sleep_50V, NUM_SITES * powerRsrcCnt, VBB_RESULTS, powerRsrcCnt );

	SetSubTestNumber( SubTestNmbr[++DSIndex] );				// T702: Supply_IVBRG_50V_Sleep
	if( product == A491071_5 || product == A491071_3 || product == A491071 )
	{
		if( passNum == POST_PASS )
		{
			msLogResultAll( DSIndex, IBB_sleep_50V, NUM_SITES * powerRsrcCnt, VBRG_RESULTS, powerRsrcCnt );
			FOR_EACH_SITE(site)								// log the delta: post - pre
				IBB_sleep_50V[site*POWER_PINS+VBRG_RESULTS].value -= preIBB_sleep_50V[site*POWER_PINS+VBRG_RESULTS].value;		
			SetSubTestNumber( SubTestNmbr[++DSIndex] );		// T752: Supply_IVBRG_50V_Sleep_delta
		}
		msLogResultAll( DSIndex, IBB_sleep_50V, NUM_SITES * powerRsrcCnt, VBRG_RESULTS, powerRsrcCnt );
	}
	else
		apu12set( AUX_POWER_106_GP, APU12_STANDBY, VIO_MIN, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );			// prepare for Cbypass caps to be switched in
	
	sp100setcapload( SPUx_POWER, SP_FV, 0.0, SP_100V, SP_100MA, Tramp( VBB_MAX, 100, 0.1) );						// VBB	- SPU forcing 0V (from 50V) @100mA into 0.1uF

	sp100set( SPUx_POWER, SP_STANDBY, VBB_MAX, SP_100V, SP_100MA );												// Range-change

	if( fastBin() ) return msSiteStat( MS_ALL );			// Did a sleep test fail?  If so, bail out.

	//************************//
	// Wake Up				  //
	//************************//

	cbitclose( CAPACITORDISCONNECTS_GP );					// C0, C1, C2	- VBB, Vreg\CP & VCP\CP Capacitors [Open until after sleep currents are measured, then Closed]
	lwait( T_RELAY_CLOSE );

	sp100clamp( SPUx_POWER, SP_NOCLAMP, SP_NOCLAMP, 70, 50 );
	sp100setcapload( SPUx_POWER, SP_FV, VBB_MIN, SP_100V, SP_500MA, Tramp( VBB_MIN, 500, 2.3) );				// VBB	- SPU forcing 4.5V @100mA into 2.2uF + 0.1uF
	if( product == A491061 )
		apu12set( AUX_POWER_106_GP, APU12_FV, VIO_MIN, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	lwait( 2 MSEC );	

	// VREG into 2.2uF cap ~ 5ms to awaken, according to datasheet
	if( product == A491061 )								// 49107 uses RESETn & 49106 uses ENABLE to signal "power-up asleep" mode
		dpinforce( "Enable", "1", DIG_HI, DIG_LO, MS_ALL );
	else
		apu12set( RESETN_APU_GP, APU12_FV, DIG_HI, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );	
	lwait( 20 MSEC );	

	if( product == A491071_5 || product == A491071_3 || product == A491071 ) ++DSIndex;						// T3: Supply_IVBB_4p5V_Wake_107 (get past the '106 spec)
	DSIndex += passNum;
	SetSubTestNumber( SubTestNmbr[DSIndex] );				// T3: Supply_IVBB_4p5V_Wake_106
	sp100mi( SPUx_POWER, SP_MV_1X, SP_MI_10X, 100, 10.0 );														// VBB	- SPU forcing 35V (from 12V) @100mA into 0.1uF
	groupgetresults( IBB_wake_35V, NUM_SITES * powerRsrcCnt );

	RESULTS_STR IBB_wake_delta [POWER_PINS * NUM_SITES];

	groupgetresults( IBB_wake_delta, NUM_SITES * powerRsrcCnt );
	if( passNum == POST_PASS )
	{
		FOR_EACH_SITE(site)									// log the delta: post - pre
		{
			IBB_wake_delta[site*powerRsrcCnt+VBB_RESULTS].value -= preIBB_wake_35V[site*powerRsrcCnt+VBB_RESULTS].value;
/*			if( product == A491071 )
				IBB_wake_delta[site*POWER_PINS+VBB_RESULTS].value -= preIBB_wake_35V[site*POWER_PINS+VBB_RESULTS].value;				
			else
				IBB_wake_delta[site].value -= preIBB_wake_35V[site].value;	
*/
		}

		msLogResultAll( DSIndex, IBB_wake_35V, NUM_SITES * powerRsrcCnt, VBB_RESULTS, powerRsrcCnt );	
		SetSubTestNumber( SubTestNmbr[++DSIndex] );			// T53: Supply_IVBB_4p5V_Wake_Delta
	}
	msLogResultAll( DSIndex, IBB_wake_delta, NUM_SITES * powerRsrcCnt, VBB_RESULTS, powerRsrcCnt );	
	if( product == A491061 ) DSIndex += passNum;			//  (get past the '107 spec)

	SetSubTestNumber( SubTestNmbr[++DSIndex] );				// T703: Supply_IVBRG_4p5V_Wake
	if( product == A491071_5 || product == A491071_3 || product == A491071 )
	{
		if( passNum == POST_PASS )
		{
			msLogResultAll( DSIndex, IBB_wake_35V, NUM_SITES * powerRsrcCnt, VBRG_RESULTS, powerRsrcCnt );
			FOR_EACH_SITE(site)	
				IBB_wake_35V[site*POWER_PINS+VBRG_RESULTS].value -= preIBB_wake_35V[site*POWER_PINS+VBRG_RESULTS].value;	// log the delta: post - pre
					
			SetSubTestNumber( SubTestNmbr[++DSIndex] );		// T753: Supply_IVBRG_4p5V_Wake_Delta
		}
		msLogResultAll( DSIndex, IBB_wake_35V, NUM_SITES * powerRsrcCnt, VBRG_RESULTS, powerRsrcCnt );
	}

	sp100setcapload( SPUx_POWER, SP_FV, VBB_NOM, SP_100V, SP_500MA, Tramp( VBB_NOM - VBB_MIN, 500, 2.3) );		// VBB	- SPU forcing 12V (from 4.5V) @100mA into 2.2uF + 0.1uF
	lwait(2 MSEC);

	if( product == A491071_5 || product == A491071_3 || product == A491071 ) ++DSIndex;						// T4: Supply_IVBB_12V_Wake_107 (get past the '106 spec)
	DSIndex += passNum;
	SetSubTestNumber( SubTestNmbr[DSIndex] );				// T4: Supply_IVBB_12V_Wake_106
	sp100mi( SPUx_POWER, SP_MV_1X, SP_MI_10X, 10, 2.0 );
	groupgetresults( IBB_wake_12V, NUM_SITES * powerRsrcCnt );
	if( passNum == POST_PASS )
	{
		msLogResultAll( DSIndex, IBB_wake_12V, NUM_SITES * powerRsrcCnt, VBB_RESULTS, powerRsrcCnt );	
		FOR_EACH_SITE(site)		
		{
			IBB_wake_12V[site*powerRsrcCnt+VBB_RESULTS].value -= preIBB_wake_12V[site*powerRsrcCnt+VBB_RESULTS].value;
/*			if( product == A491071 )
				IBB_wake_12V[site*POWER_PINS+VBB_RESULTS].value -= preIBB_wake_12V[site*POWER_PINS+VBB_RESULTS].value;					
			else
				IBB_wake_12V[site].value -= preIBB_wake_12V[site].value;	
*/	
		}// log the delta: post - pre
							
		SetSubTestNumber( SubTestNmbr[++DSIndex] );			// T54: Supply_IVBB_12V_Wake_Delta
	}
	msLogResultAll( DSIndex, IBB_wake_12V, NUM_SITES * powerRsrcCnt, VBB_RESULTS, powerRsrcCnt );	

	if( product == A491071_5 || product == A491071_3 || product == A491071 )
	{
		SetSubTestNumber( SubTestNmbr[++DSIndex] );			// T704: Supply_IVBRG_12V_Wake
		if( passNum == POST_PASS )
		{
			msLogResultAll( DSIndex, IBB_wake_12V, NUM_SITES * powerRsrcCnt, VBRG_RESULTS, powerRsrcCnt );
			FOR_EACH_SITE(site)								// log the delta: post - pre
				IBB_wake_12V[site*POWER_PINS+VBRG_RESULTS].value -= preIBB_wake_12V[site*POWER_PINS+VBRG_RESULTS].value;		
			SetSubTestNumber( SubTestNmbr[++DSIndex] );		// T754: Supply_IVBRG_12V_Wake_Delta
		}
		msLogResultAll( DSIndex, IBB_wake_12V, NUM_SITES * powerRsrcCnt, VBRG_RESULTS, powerRsrcCnt );
		DSIndex += ((passNum == PRE_PASS)? 2:5);
	}
	else // product == A491061
	{
		DSIndex += (passNum * 2);
		SetSubTestNumber( SubTestNmbr[++DSIndex] );			// T604: Supply_VIO_3V_Wake
		apu12mi( VIO_APU_GP, APU12_MI_10X, 10, 10.0 );															// VIO	- APU forcing  3V @100mA
		groupgetresults( IIO_wake_3V, NUM_SITES );
		if( passNum == POST_PASS )
		{
			msLogResultAll( DSIndex, IIO_wake_3V );	
			FOR_EACH_SITE(site)								// log the delta: post - pre
				IIO_wake_3V[site].value -= preIIO_wake_3V[site].value;
			SetSubTestNumber( SubTestNmbr[++DSIndex] );		// T654: Supply_IVBRG_4p5V_Sleep
		}
		msLogResultAll( DSIndex, IIO_wake_3V );	

		apu12set( VIO_APU_GP, APU12_FV, VIO_MAX, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );						// VIO	- APU forcing  5.5V @100mA

		SetSubTestNumber( SubTestNmbr[++DSIndex] );			// T605: Supply_VIO_5p5V_Wake
		apu12mi( VIO_APU_GP, APU12_MI_10X, 10, 10.0 );
		groupgetresults( IIO_wake_5p5V, NUM_SITES );
		if( passNum == POST_PASS )
		{
			msLogResultAll( DSIndex, IIO_wake_5p5V );	
			FOR_EACH_SITE(site)								// log the delta: post - pre
				IIO_wake_5p5V[site].value -= preIIO_wake_5p5V[site].value;
			SetSubTestNumber( SubTestNmbr[++DSIndex] );		// T655: Supply_VIO_5p5V_Wake_Delta
		}
		msLogResultAll( DSIndex, IIO_wake_5p5V );	

		apu12set( VIO_APU_GP, APU12_FV, VIO_MIN, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );						// VIO	- APU forcing  5.5V @100mA
	}

	sp100setcapload( SPUx_POWER, SP_FV, VBB_MAX, SP_100V, SP_500MA, Tramp( VBB_MAX - VBB_NOM, 500, 2.3) );		// VBB	- SPU forcing 50V (from 12V) @100mA into 2.2uF + 0.1uF
	lwait (2 MS); // to allow the current to settle
	if( product == A491071_5 || product == A491071_3 || product == A491071 ) ++DSIndex;						// T5: Supply_IVBB_50V_Wake_107 (get past the '106 spec)
	SetSubTestNumber( SubTestNmbr[++DSIndex] );				// T5: Supply_IVBB_50V_Wake_106
	sp100mi( SPUx_POWER, SP_MV_1X, SP_MI_1X, 10, 2.0 );
	groupgetresults( IBB_wake_50V, NUM_SITES * powerRsrcCnt );
	if( passNum == POST_PASS )
	{
		msLogResultAll( DSIndex, IBB_wake_50V, NUM_SITES * powerRsrcCnt, VBB_RESULTS, powerRsrcCnt );	
		FOR_EACH_SITE(site)									// log the delta: post - pre
//AMTC fixed log issue
			if( product == A491071_5 || product == A491071_3 || product == A491071 )	//AMCT fixed Mar 30, 20
			IBB_wake_50V[site*POWER_PINS+VBB_RESULTS].value -= preIBB_wake_50V[site*POWER_PINS+VBB_RESULTS].value;				
				else	//AMCT fixed Mar 30, 20
			IBB_wake_50V[site].value -= preIBB_wake_50V[site].value;;	//AMCT fixed incorrect data arrays				
		SetSubTestNumber( SubTestNmbr[++DSIndex] );			// T55: Supply_IVBB_50V_Wake_Delta
	}
	msLogResultAll( DSIndex, IBB_wake_50V, NUM_SITES * powerRsrcCnt, VBB_RESULTS, powerRsrcCnt );	
	if( product == A491061 ) DSIndex += passNum;			//  (get past the '107 spec)

	SetSubTestNumber( SubTestNmbr[++DSIndex] );				// T705: Supply_IVBRG_50V_Wake
	if( product == A491071_5 || product == A491071_3 || product == A491071 )
	{
		if( passNum == POST_PASS )
		{
			msLogResultAll( DSIndex, IBB_wake_50V, NUM_SITES * powerRsrcCnt, VBRG_RESULTS, powerRsrcCnt );
			FOR_EACH_SITE(site)								// log the delta: post - pre
				IBB_wake_50V[site*POWER_PINS+VBRG_RESULTS].value -= preIBB_wake_50V[site*POWER_PINS+VBRG_RESULTS].value;		
			SetSubTestNumber( SubTestNmbr[++DSIndex] );		// T755: Supply_IVBRG_50V_Wake_Delta
		}
		msLogResultAll( DSIndex, IBB_wake_50V, NUM_SITES * powerRsrcCnt, VBRG_RESULTS, powerRsrcCnt );
	}

	// Transition from VBB powered by SPU to APU (default inter-function "pass-off" state includes APU-powered VBB @12V)...
	// Temporarily powering  down VIO to avoid glitching STRn on powereup.
	// Leaving EN/RESETn and VOOR powered; should be ok and should start the DUT awake upon power-up

	if( product == A491061 )
		apu12set( VIO_APU_GP, APU12_FV, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
	else
		apu12set( RESETN_APU_GP, APU12_FV, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );	

	sp100setcapload( SPUx_POWER, SP_FV, 0.0, SP_100V, SP_500MA, 5*Tramp( VBB_MAX, 500, 2.3) );					// VBB	- SPU forcing 0V (from 50V) @100mA into 2.2uF + 0.1uF
	sp100set( SPUx_POWER, SP_OFF, 0, SP_100V, SP_100MA );
	sp100clamp( SPUx_POWER, SP_NOCLAMP, SP_NOCLAMP, SP_NOCLAMP, SP_NOCLAMP );

	gprclosem( GPM_UP2_APU_GP );
	gpropenm( GPM_UP2_SPUB_GP );
	cbitopen( C49_VBRGTOVBB_OR_DISC_GP );					// connect VBB to VBRG (this relay is not on the '106 PIB)
	lwait( T_MIXED_OPEN_CLOSE );

	apu12setcapload( VBB_APU_GP, APU12_FV, VBB_NOM, APU12_30V, APU12_100MA, Tramp( VBB_MAX, 100, 2.3), APU12_PIN_TO_VI );
	dpinforce( "SPI_BUS", "1ZZ-", DIG_HI, DIG_LO );
	if( product == A491061 )
		apu12set( VIO_APU_GP, APU12_FV, VIO_MAX, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	else
		apu12set( RESETN_APU_GP, APU12_FV, DIG_HI, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );	

	custMap.reset();
	tmMap.reset();											// power-up: clear/initialize the shadow-registers
	if( fastBin() ) return msSiteStat( MS_ALL );			// Did a wake test fail?  If so, bail out.

	Test_Mode_Key();										// Prepare for test-mode access

	//************************//
	// VOOS Ratios			  //
	//************************//

	if(product == A491061 )
	{							
		//cbitclose( C48_SDODISC_OR_QMS_GP, C34_QMSDISC_OR_SDO_GP );
		//cbitopen(C16_SDOTODPIN_OR_BUFFER_GP);
		//lwait( T_MIXED_OPEN_CLOSE );
		//qmsset( SDO_QMS_GP, QMS_5V, QMS_400KHZ );

		//sp100setcapload( VREG_SPU_GP, SP_FV, VREG_VQUIET, SP_30V, SP_100MA, Tramp( VREG_VQUIET, 100, 2.3) );
		//sp100setcapload( VCP_SPU_GP, SP_FV, VREG_VQUIET, SP_30V, SP_100MA, Tramp( VREG_VQUIET, 100, 2.3) );

		//tmMap.ext_test1.b.tm_cs_atb = 0x7;																		// current-sense analog test-bus = 111b
		//tmMap.ext_test1.b.tm_en_atb = true;
		//serial.write( tmMap.ext_test1 );
		//serial.run();

		//DSIndex += passNum;
		//SetSubTestNumber( SubTestNmbr[DSIndex] );			// T606: Supply_iVOOR_3V
		//apu12mi( OOR_APU_GP, APU12_MI_1X, 10, 10.0 );
		//groupgetresults( IOOR_3V, NUM_SITES );
		//if( passNum == POST_PASS )
		//{
		//	msLogResultAll( DSIndex, IOOR_3V );									
		//	FOR_EACH_SITE(site)								// log the delta: post - pre
		//		IOOR_3V[site].value -= preIOOR_3V[site].value;
		//	SetSubTestNumber( SubTestNmbr[++DSIndex] );		
		//}
		//msLogResultAll( DSIndex, IOOR_3V );									

		//qmsmv( SDO_QMS_GP, QMS_HIPREC, 10, 5.0 );
		//groupgetresults( VOOR_3V, NUM_SITES );
		//FOR_EACH_SITE( site )								// need this measurement for another test!
		//{
		//	VOOR_3V[site].value = dsc == AA ? VOOR_3V[site].value : VOOR_3V[site].value*2.0;
		//	VOOS_value[site][0] = VOOR_3V[site].value*1E3;		
		//}

		//apu12set( OOR_APU_GP, APU12_FV, VOOR_MID, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );					// OOR	- APU forcing  4.5V @100mA

		//qmsmv( SDO_QMS_GP, QMS_HIPREC, 10, 5.0 );
		//groupgetresults( VOOR_4p25V, NUM_SITES );
		//FOR_EACH_SITE( site )
		//	VOOR_4p25V[site].value = dsc == AA ? VOOR_4p25V[site].value : VOOR_4p25V[site].value*2.0;

		//apu12set( OOR_APU_GP, APU12_FV, VOOR_MAX, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );					// OOR	- APU forcing  5.5V @100mA
	
		//SetSubTestNumber( SubTestNmbr[++DSIndex] );			// T607: Supply_iVOOR_5p5V
		//apu12mi( OOR_APU_GP, APU12_MI_1X, 10, 10.0 );
		//groupgetresults( IOOR_5p5V, NUM_SITES );
		//if( passNum == POST_PASS )
		//{
		//	msLogResultAll( DSIndex, IOOR_5p5V );															
		//	FOR_EACH_SITE(site)								// log the delta: post - pre
		//		IOOR_5p5V[site].value -= preIOOR_5p5V[site].value;
		//	SetSubTestNumber( SubTestNmbr[++DSIndex] );		// T657: Supply_IVBRG_4p5V_Sleep
		//}
		//msLogResultAll( DSIndex, IOOR_5p5V );															

		//qmsmv( SDO_QMS_GP, QMS_HIPREC, 10, 5.0 );
		//groupgetresults( VOOR_5p5V, NUM_SITES );
		//FOR_EACH_SITE( site )								// need this measurement for another test!
		//{
		//	VOOR_5p5V[site].value = dsc == AA ? VOOR_5p5V[site].value : VOOR_5p5V[site].value*2.0;
		//	VOOS_value[site][1] = VOOR_5p5V[site].value*1E3;	
		//}

		//if( passNum == PRE_PASS )							// (ratios only logged upon pres-stress run)	
		//{
		//	int site;
		//	SetSubTestNumber( SubTestNmbr[++DSIndex] );		// T608: VOOS_RATIO_VOOR3V
		//	FOR_EACH_SITE( site )
		//		VOOR_3V[site].value = VOOR_MIN / VOOR_3V[site].value;
		//	msLogResultAll( DSIndex, VOOR_3V, NUM_SITES );											

		//	SetSubTestNumber( SubTestNmbr[++DSIndex] );		// T609: VOOS_RATIO_VOOR4p25
		//	FOR_EACH_SITE( site )
		//		VOOR_4p25V[site].value = VOOR_MID / VOOR_4p25V[site].value;
		//	msLogResultAll( DSIndex, VOOR_4p25V, NUM_SITES );										

		//	SetSubTestNumber( SubTestNmbr[++DSIndex] );		// T610: VOOS_RATIO_VOOR5p5V
		//	FOR_EACH_SITE( site )
		//		VOOR_5p5V[site].value = VOOR_MAX / VOOR_5p5V[site].value;
		//	msLogResultAll( DSIndex, VOOR_5p5V, NUM_SITES );	
		//}
		//tmMap.ext_test1.b.tm_cs_atb = 0x0;																		// current-sense analog test-bus = 000b
		//tmMap.ext_test1.b.tm_en_atb = 0;
		//serial.write( tmMap.ext_test1 );
		//serial.run();

		// Connect QMS0 to the VOOS pin in order to measure the VOOS voltage.
		gprclosem( GPM_UP1_QMSA_GP );
		gprclosek( GPK_SPUATOGNDORDIFF_GP );
		maton(SPUA_L_MATIN_GP, VBB_MTX_MAT_GP, FALSE );
		lwait( 3 MSEC );

		sp100setcapload( VREG_SPU_GP, SP_FV, VREG_VQUIET, SP_30V, SP_100MA, 1.5*Tramp( VREG_VQUIET, 100, 2.3) );
		sp100setcapload( VCP_SPU_GP, SP_FV, VREG_VQUIET, SP_30V, SP_100MA, Tramp( VREG_VQUIET, 100, 2.3) );
		lwait( 5 MS );

		qmsset( QMSB_QMS_GP, QMS_5V, QMS_400KHZ );
		qmsset( QMSA_QMS_GP, QMS_10V, QMS_400KHZ );

		DSIndex += passNum == 1 ? 1 : 2;
		SetSubTestNumber( SubTestNmbr[DSIndex] );

			// loop for each amplifier.
		for ( unsigned int amplifier = 0; amplifier < 3; amplifier++ )
		{
			if ( passNum == PRE_PASS )
			{
				switch ( amplifier )
				{
				case 0 : 
					cbitclose( C35_QMSDISC_CS2_OR_CS1_CS3_GP );	//QMS2 to CS1O
					custMap.config14.b6.S1G = CS_Gain_12p5;
					custMap.config14.b6.S2G = custMap.config14.b6.S3G = CS_Gain_25;
					break;
				case 1 :
					cbitopen( C35_QMSDISC_CS2_OR_CS1_CS3_GP );
					cbitclose( C33_QMSTOMUX_OR_CS2O_CS3O_GP );
					custMap.config14.b6.S2G = CS_Gain_12p5;
					custMap.config14.b6.S1G = custMap.config14.b6.S3G = CS_Gain_25;
					break;
				case 2 : 
					cbitopen( C35_QMSDISC_CS2_OR_CS1_CS3_GP );
					custMap.config14.b6.S3G = CS_Gain_12p5;
					custMap.config14.b6.S2G = custMap.config14.b6.S1G = CS_Gain_25;
					break;
				}
			

				serial.write( custMap.config14 );
				serial.run();
				

				lwait( T_RELAY_CLOSE );
			}

			// loop for each value of VOOR
			for ( unsigned int voorIndex = 0; voorIndex < AOOR_MEASUREMENTS; voorIndex++ )
			{
				apu12set( OOR_APU_GP, APU12_FV, OOR_Voltage[voorIndex], APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
				lwait( 5 MS );

				if ( amplifier == 0 )
				{
					if ( passNum == PRE_PASS )
					{
						qmsmv( QMSA_QMS_GP, QMS_HIPREC, 10, 5.0 );

						switch ( voorIndex )
						{
						case AOOR_3V	:	groupgetresults( VOOR_3p0V, NUM_SITES ); msLogResultAll( DSIndex++, VOOR_3p0V ); break;
						case AOOR_3p5V	:	groupgetresults( VOOR_3p5V, NUM_SITES ); msLogResultAll( DSIndex++, VOOR_3p5V ); break;
						case AOOR_4V	:	groupgetresults( VOOR_4p0V, NUM_SITES ); msLogResultAll( DSIndex++, VOOR_4p0V ); break;
						case AOOR_4p5V	:	groupgetresults( VOOR_4p5V, NUM_SITES ); msLogResultAll( DSIndex++, VOOR_4p5V ); break;
						case AOOR_5V	:	groupgetresults( VOOR_5p0V, NUM_SITES ); msLogResultAll( DSIndex++, VOOR_5p0V ); break;
						case AOOR_5p5V	:	groupgetresults( VOOR_5p5V, NUM_SITES ); msLogResultAll( DSIndex++, VOOR_5p5V ); break;
						}
					}
					
					if ( voorIndex == AOOR_3V )	// measure OOR current
					{
						//SetSubTestNumber( SubTestNmbr[DSIndex] );			// T606: Supply_iVOOR_3V
						apu12mi( OOR_APU_GP, APU12_MI_1X, 10, 10.0 );
						groupgetresults( IOOR_3V, NUM_SITES );
						if( passNum == POST_PASS )
						{
							msLogResultAll( DSIndex++, IOOR_3V );									
							FOR_EACH_SITE(site)								// log the delta: post - pre
								IOOR_3V[site].value -= preIOOR_3V[site].value;
							//SetSubTestNumber( SubTestNmbr[++DSIndex] );		
						}
						msLogResultAll( DSIndex++, IOOR_3V );										
					}

					if ( voorIndex == AOOR_5p5V  )
					{
						//SetSubTestNumber( SubTestNmbr[++DSIndex] );			// T607: Supply_iVOOR_5p5V
						apu12mi( OOR_APU_GP, APU12_MI_1X, 10, 10.0 );
						groupgetresults( IOOR_5p5V, NUM_SITES );
						if( passNum == POST_PASS )
						{
							msLogResultAll( DSIndex++, IOOR_5p5V );															
							FOR_EACH_SITE(site)								// log the delta: post - pre
								IOOR_5p5V[site].value -= preIOOR_5p5V[site].value;
							//SetSubTestNumber( SubTestNmbr[++DSIndex] );		// T657: Supply_IVBRG_4p5V_Sleep
						}
						msLogResultAll( DSIndex++, IOOR_5p5V );															
					}
				}

				if( passNum == PRE_PASS )
				{
					qmsmv( QMSB_QMS_GP, QMS_HIPREC, 10, 5.0 );

					switch ( voorIndex )
					{
					case AOOR_3V	:	groupgetresults( VOOS_3p0V, NUM_SITES ); msLogResultAll( DSIndex++, VOOS_3p0V ); break;
					case AOOR_3p5V	:	groupgetresults( VOOS_3p5V, NUM_SITES ); msLogResultAll( DSIndex++, VOOS_3p5V ); break;
					case AOOR_4V	:	groupgetresults( VOOS_4p0V, NUM_SITES ); msLogResultAll( DSIndex++, VOOS_4p0V ); break;
					case AOOR_4p5V	:	groupgetresults( VOOS_4p5V, NUM_SITES ); msLogResultAll( DSIndex++, VOOS_4p5V ); break;
					case AOOR_5V	:	groupgetresults( VOOS_5p0V, NUM_SITES ); msLogResultAll( DSIndex++, VOOS_5p0V ); break;
					case AOOR_5p5V	:	groupgetresults( VOOS_5p5V, NUM_SITES ); msLogResultAll( DSIndex++, VOOS_5p5V ); break;
					}	
				}
			}

			if( passNum == PRE_PASS )							// (ratios only logged upon pres-stress run)	
			{
				//DSIndex+=4;
				//SetSubTestNumber(SubTestNmbr[DSIndex]);

				FOR_EACH_SITE( site )
				{
					AOO_ratio[site] = (VOOR_5p5V[site].value - VOOR_3p0V[site].value) / (VOOS_5p5V[site].value - VOOS_3p0V[site].value);

					VOOS_value[site][0] = VOOR_3p0V[site].value / AOO_ratio[site];
					VOOS_value[site][1] = VOOR_5p5V[site].value / AOO_ratio[site];
				}
				
				FOR_EACH_SITE( site )
				{
					msLogResult( site, DSIndex, AOO_ratio[site] );
				}
				DSIndex++;
				//SetSubTestNumber(SubTestNmbr[DSIndex]);

			}

		}

		custMap.config14.b6.S2G = custMap.config14.b6.S1G = CS_Gain_25;
		serial.write( custMap.config14 );
		serial.run();

		qmsset( QMSB_QMS_GP, QMS_OFF, QMS_400KHZ );
		qmsset( QMSA_QMS_GP, QMS_OFF, QMS_400KHZ );

		gpropenm( GPM_UP1_QMSA_GP );

		cbitopen( C35_QMSDISC_CS2_OR_CS1_CS3_GP, C33_QMSTOMUX_OR_CS2O_CS3O_GP );

	}

	///////////////////////////////////////////////////////////
	// Cleanup
	///////////////////////////////////////////////////////////
	// Get into the "default" state...
	//
	//	* VBB powered by APU @ 12V,   100mA
	//	* VIO	 "        "  @  3V,   100mA		(49106 only)
	//	* OOR	 "        "  @  3V,   100mA		(49106 only)
	//	* VREG   "        "  @ 14.5V, 100mA
	//	* VCP					open
	//	* RESET/POK		  "  @  0V
	//	* VBR tied to			VBB				(49107 only)
	//	* SDO					DPIN, buffered
	//	* STRn/SCK/SDI			DPIN, "Z"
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
	qmsset( QMSB_QMS_GP, QMS_OFF, QMS_10KHZ );


	if( product == A491061 )
		apu12set( OOR_APU_GP, APU12_FV, VOOR_MIN, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	sp100set( VREG_SPU_GP, SP_OFF, 0, SP_30V, SP_100MA );
	sp100set( VCP_SPU_GP, SP_OFF, 0, SP_30V, SP_10MA );
	dpinforce( "SPI_BUS", "ZZZ-", DIG_HI, DIG_LO );			// STRn, SCK, SDI, SDO
	dpinforce( "GATE_CONTROL_ALL", "ZZ ZZ ZZ", DIG_HI, DIG_LO );	// GHZ, GLZ, GHB, GLB, GHC, GLC
	if( product == A491061 )									// 49107 uses RESETn & 49106 uses ENABLE to signal "power-up asleep" mode
		dpinforce( "Enable", "Z", DIG_HI, DIG_LO, MS_ALL );
	else
	{
		apu12set( RESETN_APU_GP, APU12_FV, DIG_HI, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );	
		matoff( SPUC_H_MATIN_GP, VBRG_MTX_MAT_GP, false );
	}

	matoff( SPUA_H_MATIN_GP, VCP_MTX_MAT_GP, false );
	gpropenm(  GPM_UP4_SPUD_GP );
	gprclosem( GPM_UP4_APU_GP );
	gpropenk( GPK_SPUATOGNDORDIFF_GP );
	matoff(SPUA_L_MATIN_GP, VBB_MTX_MAT_GP, FALSE );

	lwait( T_RELAY_OPEN_CLOSE );

	apu12set( VREG_APU_GP, APU12_FV, 14.5, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	if( product == A491061 )
		apu12setcapload( VIO_APU_GP, APU12_FV, VIO_MIN, APU12_10V, APU12_100MA, 2, APU12_PIN_TO_VI );

	cbitclose( C20_APUTOGLC_OR_LC_GP,						// C20  - APU to LB, HC, LC or xx
			   C16_SDOTODPIN_OR_BUFFER_GP);					// C16	- SDO Digital Buffer in circuit.	
	
	cbitopen( C48_SDODISC_OR_QMS_GP,						// C48  - SDO QMS Disconnect 
			  C34_QMSDISC_OR_SDO_GP,						// C34  - SDO to QMS
			  C49_VBRGTOVBB_OR_DISC_GP,					// C49	- VBRG to VBB (re-connect)
			  C35_QMSDISC_CS2_OR_CS1_CS3_GP );
	lwait( T_MIXED_OPEN_CLOSE );

	alarmset( ALARM_OVERRANGE, ON );

	return( msSiteStat( MS_ALL ) ); // Return w/status   End of Bias Current
} // END_ETS_PRGFLOW_FUNC


//	Check for the RESETn race-condition issue; power the DUT with RESETn pulled high & see if you can get into test-mode
//	and/or access the EEPROM

// Test Function: RESETn_Checker
ETS_PRGFLOW_FUNC RESETn_Checker( int DSIndex, LPCTSTR TestLabel )
{
	int site;
	double bg_target;
	RESULTS_STR results[NUM_SITES];

//    if( product != A491071 )				// NEEDS DEBUG to be able to "force" a bad power-up reliably
	    return( msSiteStat( MS_ALL ) );

	//////////////////////////////////////
    // Update test numbering information
    SetTestNumber( TestNmbr[DSIndex] );
    SetSubTestNumber( SubTestNmbr[DSIndex] );

	// Power-down
	apu12set( RESETN_APU_GP,		APU12_FV, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	lwait( 1 MSEC );
	apu12set( VREG_APU_GP,			APU12_FI, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	apu12setcapload( VBB_APU_GP,	APU12_FV, 0.0, APU12_30V, APU12_100MA, Tramp(VBB_NOM, 108.0, 2.3), APU12_PIN_TO_VI );
	lwait( 1 MSEC );
	apu12set( VREG_APU_GP,			APU12_FV, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	lwait( 1 MSEC );
	apu12set( VBB_APU_GP,			APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	apu12set( VREG_APU_GP,			APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

	cbitclose( C48_SDODISC_OR_QMS_GP, C34_QMSDISC_OR_SDO_GP );
	cbitopen( C16_SDOTODPIN_OR_BUFFER_GP ); //remove Digital Buffer)
	
	qmsset( SDO_QMS_GP, QMS_2V, QMS_100KHZ );
	dpinforce( "SPI_BUS", "1ZZ-", DIG_HI, DIG_LO );

	// Power up the '107 with RESETn pulled-up, then see if we can unlock TEST-MODE (expecting not to be able to do so)
	apu12set( RESETN_APU_GP,		APU12_FV, DIG_HI, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	apu12setcapload( VBB_APU_GP,	APU12_FV, VBB_NOM, APU12_30V, APU12_100MA, Tramp(VBB_NOM, 108.0, 2.3), APU12_PIN_TO_VI );
	lwait( 2 MSEC );
	apu12set( VREG_APU_GP,			APU12_FV, 14.5, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	custMap.reset();
	tmMap.reset();											// power-up: clear/initialize the shadow-registers

	Test_Mode_Key();										// Prepare for test-mode access

	tmMap.ext_test1.b.tm_en_atb = true;
	serial.write( tmMap.ext_test1 );
	tmMap.ext_test0.b.tm_bg = 1;
	serial.write( tmMap.ext_test0 );
	serial.run();

	if ( temperature==HOT )
		bg_target=1.203;
	else
		bg_target=1.205;	// room trim

	qmsmv( SDO_QMS_GP, QMS_HIPREC, 210, 6.0 );
	groupgetresults ( results, NUM_SITES );
	FOR_EACH_SITE(site)
	{
		if( results[site].value > (bg_target + 0.2) )	
			msLogResult( site, DSIndex, 1 );				// wasn't in BG range -- as expected
		else if( results[site].value > (bg_target - 0.2) )
			msLogResult( site, DSIndex, 0 );				// unexpectedly was a valid BG reading
		else
			msLogResult( site, DSIndex, 9 );				// unexpectedly was neither VBG or VIO
	}

	// Power-down
	apu12set( RESETN_APU_GP,		APU12_FV, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	lwait( 1 MSEC );
	apu12set( VREG_APU_GP,			APU12_FI, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	apu12setcapload( VBB_APU_GP,	APU12_FV, 0.0, APU12_30V, APU12_100MA, Tramp(VBB_NOM, 108.0, 2.3), APU12_PIN_TO_VI );
	lwait( 1 MSEC );
	apu12set( VREG_APU_GP,			APU12_FV, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	lwait( 1 MSEC );
	apu12set( VBB_APU_GP,			APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	apu12set( VREG_APU_GP,			APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

	// Now power up the '107 with RESETn pulled-down, then raise RESETn, then see if we can unlock TEST-MODE (expecting now to be able to do so)
    SetSubTestNumber( SubTestNmbr[++DSIndex] );
	apu12set( RESETN_APU_GP,		APU12_FV, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	apu12setcapload( VBB_APU_GP,	APU12_FV, VBB_NOM, APU12_30V, APU12_100MA, Tramp(VBB_NOM, 108.0, 2.3), APU12_PIN_TO_VI );
	lwait( 2 MSEC );
	apu12set( VREG_APU_GP,			APU12_FV, 14.5, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	apu12set( RESETN_APU_GP,		APU12_FV, DIG_HI, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );

	custMap.reset();
	tmMap.reset();											// power-up: clear/initialize the shadow-registers

	Test_Mode_Key();										// Prepare for test-mode access

	tmMap.ext_test1.b.tm_en_atb = true;
	serial.write( tmMap.ext_test1 );
	tmMap.ext_test0.b.tm_bg = true;
	serial.write( tmMap.ext_test0 );
	serial.run();

	qmsmv( SDO_QMS_GP, QMS_HIPREC, 210, 6.0 );
	groupgetresults ( results, NUM_SITES );

	tmMap.ext_test1.b.tm_en_atb = false;
	serial.write( tmMap.ext_test1 );
	tmMap.ext_test0.b.tm_bg = false;
	serial.write( tmMap.ext_test0 );
	serial.run();


	FOR_EACH_SITE(site)
	{
		if( results[site].value > (bg_target + 0.2) )	
			msLogResult( site, DSIndex, 0 );				// wasn't in VIO range -- as expected
		else if( results[site].value > (bg_target - 0.2) )
			msLogResult( site, DSIndex, 1 );				// was a valid BG reading
		else
			msLogResult( site, DSIndex, 9 );				// unexpectedly was neither VBG or VIO
	}
     
    return( msSiteStat( MS_ALL ) ); // Return w/status
} // END_ETS_PRGFLOW_FUNC

// Test Function: HTOL_Sim
ETS_PRGFLOW_FUNC HTOL_Sim( int DSIndex, LPCTSTR TestLabel )
{

	RESULTS_STR	results[NUM_SITES];


    //////////////////////////////////////
    // Update test numbering information
    SetTestNumber( TestNmbr[DSIndex] );
    SetSubTestNumber( SubTestNmbr[DSIndex] );
     
    /////////////////////////
    // Make connections
    //     SAMPLE: hvmatonl( VinConnections );
	
	// APU to VREG
	gprclosem( GPM_UP4_APU_GP, GPM_UP3_APU_GP, GPM_UP1_APU_GP );
	gprclosek( GPK_SPUATOGNDORDIFF_GP );
	hcmuxon( MPUH_2_HCM_GP, HCM_VBB_RELAY, HCMUX_RESET_ON, HCMUX_WAIT_OFF );
	maton( SPUA_H_MATIN_GP, VCP_MTX_MAT_GP, false );
	maton(  SPUA_L_MATIN_GP, VBB_MTX_MAT_GP, FALSE );
	cbitclose( C13_APUDISC_OR_DIAG_GP, C19_APUTOGHB_OR_HB_GP, C18_DPINDISC_OR_HX_LX_GP, C20_APUTOGLB_OR_LB_GP, C37_CSXPTOAPU_OR_DIV_GP, C59_GNDDISC_OR_LSSX_GP,
				C23_HCMTOCX_OR_SX_GP );
	hcmuxon( MPUX_1_HCM_GP, HCM_CC_OR_SC_F_RELAY, HCMUX_RESET_ON, HCMUX_WAIT_OFF );
	hcmuxon( MPUX_1_HCM_GP, HCM_CB_OR_SB_F_RELAY, HCMUX_RESET_OFF, HCMUX_WAIT_OFF );
	hcmuxon( MPUX_1_HCM_GP, HCM_CA_OR_SA_F_RELAY, HCMUX_RESET_OFF, HCMUX_WAIT_OFF );

	lwait( 5 MSEC );

	apu12set(  VREG_APU_GP, APU12_FV, 0.0, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );

	// MPU to VBB
	
	mpuset( VBB_MPU_GP, MPU_FV_LO_CHAN, MPU_120V_40MA, 0.0, 0.04, -0.04 );

	// SPU from Vbb to Vcp

	sp100set( VCP_SPU_GP, SP_FV, 0.0, SP_100V, SP_100MA );

	// DIAG to float

	// ENABLE to VIO
	apu12set(  ENABLE_APU_GP, APU12_FV, 0.0, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );

	// HA to ground
	dpinviset( "HA", DPIN_FV, 0.0, DPIN_8V, DPIN_32MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );

	// LA to VIO
	apu12set(  LA_APU_GP, APU12_FV, 0.0, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );

	// HB to ground
	dpinviset( "HA", DPIN_FV, 0.0, DPIN_8V, DPIN_32MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );

	// LB to VIO
	apu12set(  LB_APU_GP, APU12_FV, 0.0, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );

	// HC to VIO
	apu12set(  HC_APU_GP, APU12_FV, 0.0, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );

	// LC to ground
	dpinviset( "LC", DPIN_FV, 0.0, DPIN_8V, DPIN_32MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );

	// SDO pullup to 5.5 V
	dpinviset( "SDO", DPIN_LOAD, 0.0, DPIN_8V, DPIN_32UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );

	// SDI to ground
	dpinforce( "SDI", "0", 5.5, 0.0, MS_ALL );

	// SCK to ground
	dpinforce( "SCK", "0", 5.5, 0.0, MS_ALL );

	// STRn to VIO
	dpinforce( "STRn", "0", 5.5, 0.0, MS_ALL );

	// Vio to 5.5V
	apu12set(  VIO_APU_GP, APU12_FV, 0.0, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );

	// OOR to Vio
	apu12set(  OOR_APU_GP, APU12_FV, 0.0, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );

	// CS1P to Ground

	// CS1M to 0.5V
	apu12set(  CS1M_APU_GP, APU12_FV, 0.0, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );

	// CS2P to 0.5V
	apu12set(  CS2P_APU_GP, APU12_FV, 0.0, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );

	// CS2M to ground
	apu12set(  CS2M_APU_GP, APU12_FV, 0.0, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );

	// CS3P to ground
	
	// CS3M to 0.5V
	apu12set(  CS3M_APU_GP, APU12_FV, 0.0, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );

	// LSSx to ground

	// SC to VBB
	

	// SB to VBB
	

	// SA to VBB
	
	lwait( 5 MSEC );



     
    /////////////////////////
    // Apply test condition
    //     SAMPLE: fssset( GP_FSS, FSS_FV, Force[DSIndex], FSS_100MA, FSS_NOCLAMP, FSS_NOCLAMP );

	// Bias device.
	mpuset( VBB_MPU_GP, MPU_FV_LO_CHAN, MPU_120V_40MA, 50.0, 0.04, -0.04 );
	apu12set(  VREG_APU_GP, APU12_FV, 14.5, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );
	apu12set(  VIO_APU_GP, APU12_FV, 5.5, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );
	sp100set( VCP_SPU_GP, SP_FV, 15.5, SP_100V, SP_100MA );

	apu12set(  ENABLE_APU_GP, APU12_FV, 5.5, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );
	apu12set(  LA_APU_GP, APU12_FV, 5.5, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );
	apu12set(  LB_APU_GP, APU12_FV, 5.5, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );
	apu12set(  HC_APU_GP, APU12_FV, 5.5, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );
	dpinviset( "SDO", DPIN_LOAD, 5.5, DPIN_8V, DPIN_32UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );
	dpinforce( "STRn", "1", 5.5, 0.0, MS_ALL );
	apu12set(  OOR_APU_GP, APU12_FV, 5.5, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );
	apu12set(  CS1M_APU_GP, APU12_FV, 0.5, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );
	apu12set(  CS2P_APU_GP, APU12_FV, 5.0, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );
	apu12set(  CS3M_APU_GP, APU12_FV, 0.5, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );
     
    /////////////////////////
    // Take measurements
    //     SAMPLE: fssmi( GP_FSS, 50, 300 );
	mpumi( VBB_MPU_GP, 4000, 13.0 );
	groupgetresults( results, NUM_SITES );
	msScaleDataAll(  1000, results, NUM_SITES );
	msLogResultAll( DSIndex++ , results, NUM_SITES, 0, 1 );

	apu12mi( VREG_APU_GP, APU12_MI_1X, 4000, 13.0 );
	groupgetresults( results, NUM_SITES );
	msLogResultAll( DSIndex++ , results, NUM_SITES, 0, 1 );

	apu12mi( VIO_APU_GP, APU12_MI_1X, 4000, 13.0 );
	groupgetresults( results, NUM_SITES );
	msLogResultAll( DSIndex++ , results, NUM_SITES, 0, 1 );

	sp100mi( VCP_SPU_GP, SP_MV_1X, SP_MI_1X, 4000, 13.0 );
	groupgetresults( results, NUM_SITES );
	msLogResultAll( DSIndex++ , results, NUM_SITES, 0, 1 );




	
     
    /////////////////////////
    // Log the results
    //msLogResultAll( DSIndex );
     
    /////////////////////////
    // Clean Up Code
    //     SAMPLE: fssset( GP_FSS, FSS_OFF, 0.0, FSS_100MA, FSS_NOCLAMP, FSS_NOCLAMP );
    //             hvmatclr();

	apu12set(  ENABLE_APU_GP, APU12_FV, 0.0, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );
	apu12set(  LA_APU_GP, APU12_FV, 0.0, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );
	apu12set(  LB_APU_GP, APU12_FV, 0.0, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );
	apu12set(  HC_APU_GP, APU12_FV, 0.0, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );
	dpinviset( "SDO", DPIN_LOAD, 0.0, DPIN_8V, DPIN_32UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );
	dpinforce( "STRn", "0", 5.5, 0.0, MS_ALL );
	apu12set(  CS1M_APU_GP, APU12_FV, 0.0, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );
	apu12set(  CS2P_APU_GP, APU12_FV, 0.0, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );
	apu12set(  CS3M_APU_GP, APU12_FV, 0.0, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );
	apu12set(  OOR_APU_GP, APU12_FV, 0.0, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );


	sp100set( VCP_SPU_GP, SP_OFF, 0, SP_100V, SP_100MA );
	apu12set(  VIO_APU_GP, APU12_OFF, 0.0, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );
	apu12set(  VREG_APU_GP, APU12_OFF, 0.0, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );
	mpuset( VBB_MPU_GP, MPU_FV_LO_CHAN, MPU_120V_40MA, 0.0, 0.04, -0.04 );

	lwait( 1 MSEC );

	apu12set(  CS3M_APU_GP, APU12_OFF, 0.0, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );
	apu12set(  CS2M_APU_GP, APU12_OFF, 0.0, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );
	apu12set(  CS2P_APU_GP, APU12_OFF, 0.0, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );
	apu12set(  CS1M_APU_GP, APU12_OFF, 0.0, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );
	apu12set(  VIO_APU_GP, APU12_OFF, 0.0, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );

	dpinforce( "STRn", "Z", 5.5, 0.0, MS_ALL );
	dpinforce( "SDI", "Z", 5.5, 0.0, MS_ALL );
	dpinviset( "SDO", DPIN_OFF, 0.0, DPIN_8V, DPIN_32UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );
	dpinviset( "LC", DPIN_OFF, 0.0, DPIN_8V, DPIN_32MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );
	apu12set(  HC_APU_GP, APU12_OFF, 0.0, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );
	apu12set(  LB_APU_GP, APU12_OFF, 0.0, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );
	dpinviset( "HA", DPIN_OFF, 0.0, DPIN_8V, DPIN_32MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );
	apu12set(  LA_APU_GP, APU12_OFF, 0.0, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );
	dpinviset( "HA", DPIN_OFF, 0.0, DPIN_8V, DPIN_32MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );
	apu12set(  ENABLE_APU_GP, APU12_OFF, 0.0, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );
	apu12set( DIAG_APU_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	apu12set(  OOR_APU_GP, APU12_OFF, 0.0, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );

	mpuset( VBB_MPU_GP, MPU_OFF, MPU_120V_40MA, 0.0, 0.04, -0.04 );
	
	
  	gpropenm( GPM_UP4_APU_GP, GPM_UP2_SPUB_GP, GPM_UP3_APU_GP );
	gpropenk( GPK_SPUATOGNDORDIFF_GP );
	hcmuxoff( MPUH_2_HCM_GP, HCM_VBB_RELAY,  HCMUX_WAIT_OFF );
	matoff( SPUA_H_MATIN_GP, VCP_MTX_MAT_GP, false );
	matoff(  SPUA_L_MATIN_GP, VBB_MTX_MAT_GP, FALSE );
	cbitopen( C4_APUREFTOGND_OR_MPU_GP, C13_APUDISC_OR_DIAG_GP, C19_APUTOGHB_OR_HB_GP, C18_DPINDISC_OR_HX_LX_GP, C20_APUTOGLB_OR_LB_GP, C37_CSXPTOAPU_OR_DIV_GP, C59_GNDDISC_OR_LSSX_GP,
				C23_HCMTOCX_OR_SX_GP );
	hcmuxoff( MPUX_1_HCM_GP, HCM_CC_OR_SC_F_RELAY,  HCMUX_WAIT_OFF );
	hcmuxoff( MPUX_1_HCM_GP, HCM_CB_OR_SB_F_RELAY,  HCMUX_WAIT_OFF );
	hcmuxoff( MPUX_1_HCM_GP, HCM_CA_OR_SA_F_RELAY,  HCMUX_WAIT_OFF );







    return( msSiteStat( MS_ALL ) ); // Return w/status
} // END_ETS_PRGFLOW_FUNC

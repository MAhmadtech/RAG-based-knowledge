//////////////////////////////////////////////////////////////////////////////
// CPM_491061MH_017:
// See PM_491061MH_017.cpp for the implementation of this class
//
#define	PRODUCT_ROOT	"49106"
//
// ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
//																				D E V I C E   P I N - O U T S
// ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
// ============================================================================================================================================================================================ //
//																			,d8  ad88888ba      88    ,a8888a,      ad8888ba,																	//
//																		  ,d888 d8"     "88   ,d88  ,8P"'  `"Y8,   8P'    "Y8																	//
//																		,d8" 88 8P       88 888888 ,8P        Y8, d8           																	//
//																	  ,d8"   88 Y8,    ,d88     88 88          88 88,dd888bb,  																	//
//																	,d8"     88  "PPPPPP"88     88 88          88 88P'    `8b  																	//
//																	8888888888888        8P     88 `8b        d8' 88       d8  																	//
//																			 88 8b,    a8P      88  `8ba,  ,ad8'  88a     a8P  																	//
//																			 88 `"Y8888P'       88    "Y8888P"     "Y88888P"					 												//
// ============================================================================================================================================================================================ //
//
//	                   L         L         					+-----------------------------------------------------------------------------------------------------------------------------------+
//	                 G S G     G S G    					|														Terminal List 																|
//	             S C L S H S C L S H S C      				+-----------------------------------------------------------+-----------------------------------------------------------------------+
//				 A A A A B B B B B C C C      				|  Terminal										   Pin		|  Terminal													   Pin		|
//															|	 Name			Terminal Description			No		|	 Name				  Terminal Description					No		|
//				 | | | | | | | | | | | |					+-----------------------------------------------------------+-----------------------------------------------------------------------+
//			    _o_o_o_o_o_o_o_o_o_o_o_o_					|	CA			Bootstrap Capacitor Phase A			47		|	GND			Ground											 2		|
//			   /                         \					|	CB			Bootstrap Capacitor Phase B			42		|	GLB			Low-side Gate Drive Phase B						41		|
//		GHA	--o|  1					   36 |o-- GLC			|	CC			Bootstrap Capacitor Phase C			37		|	GLC			Low-side Gate Drive Phase C						36		|
//		GND	--o|						  |o-- LSSC			|	CP1			Pump Capacitor						 7		|	HA			Control Input A High Side						14		|
//	   VREG	--o|						  |o-- CS30			|	CP2			Pump Capacitor						 6		|	HB			Control Input B High Side						16		|
//		CP4	--o|						  |o-- CS3M			|	CP3			Pump Capacitor						 5		|	HC			Control Input C High Side						18		|
//		CP3	--o|		AMT 49106 1		  |o-- CS3P			|	CP4			Pump Capacitor						 4		|	LA			Control Input A Low Side						15		|
//		CP2	--o|		48L QFP (JP)	  |o-- CS20			|	CP5			VCP Charge Pump Capacitor			 9		|	LB			Control Input B Low Side						17		|
//		CP1	--o|						  |o-- CS2M			|	CP6			VCP Charge Pump Capacitor			10		|	LC			Control Input C Low Side						19		|
//		VBB	--o|						  |o-- CS2P			|	CS1M		Current Sense Amp 1 -Input			27		|	LSSA		Low-side Source Phase A							45		|
//		CP5	--o|						  |o-- CS10			|	CS1O		Current Sense Amp 1 Output			28		|	LSSB		Low-side Source Phase B							40		|
//		CP6	--o|						  |o-- CS1M			|	CS1P		Current Sense Amp 1 +Input			26		|	LSSC		Low-side Source Phase C							35		|
//		VCP	--o|						  |o-- CS1P			|	CS2M		Current Sense Amp 2 -Input			30		|	SA			Motor Connection Phase A						48		|
//	   DIAG	--o| 12					   25 |o-- OOR			|	CS2O		Current Sense Amp 2 Output			31		|	SB			Motor Connection Phase B						43		|
//			   \_ _ _ _ _ _ _ _ _ _ _ _ _/					|	CS2P		Current Sense Amp 2 +Input			29		|	SC			Load Connection Phase C							38		|
//			     o o o o o o o o o o o o					|	CS3M		Current Sense Amp 3 -Input			33		|	SCK			Serial Clock Input								22		|
//				 | | | | | | | | | | | |					|	CS3O		Current Sense Amp 3 Output			34		|	SDI			Serial Data Input								21		|
//															|	CS3P		Current Sense Amp 3 +Input			32		|	SDO			Serial Data output								20		|
//			 	 E H L H L H L S S S S V					|	DIAG		Programmable diagnostic output		12		|	STRn		Serial Strobe (chip select) Input				23		|
//	             N A A B B C C D D C T I					|	ENABLE		Direct Output Activity Control		13		|	VBB			Main Power Supply								 8		|
//				 A             O I K R O					|	GHA			High-side Gate Drive Phase A		 1		|	VCP			VCP charge pump terminal						11		|
//									 n						|	GHB			High-side Gate Drive Phase B		44		|	VIO			Digital I/O Supply Input						24		|
//											 				|	GHC			High-side Gate Drive Phase C		39		|	OOR			Current Sense Amplifier’s Bias Voltage Input	25		|
//															|	GLA			Low-side Gate Drive Phase A			46		|	VREG		VREG charge pump terminal						 3		|
//															|	PAD			Connect to Ground					Pad		|																		|
//															+-----------------------------------------------------------+-----------------------------------------------------------------------+

// ============================================================================================================================================================================================ //
//																			,d8  ad88888ba      88    ,a8888a,  888888888888																	//
//																		  ,d888 d8"     "88   ,d88  ,8P"'  `"Y8,        ,8P'																	//
//																		,d8" 88 8P       88 888888 ,8P        Y8,      d8"    																	//
//																	  ,d8"   88 Y8,    ,d88     88 88          88    ,8P'     																	//
//																	,d8"     88  "PPPPPP"88     88 88          88   d8"       																	//
//																	8888888888888        8P     88 `8b        d8' ,8P'        																	//
//																			 88 8b,    a8P      88  `8ba,  ,ad8' d8"          																	//
//																			 88 `"Y8888P'       88    "Y8888P"  8P'           																	//
// ============================================================================================================================================================================================ //
//
//	                   L         L         					+-----------------------------------------------------------------------------------------------------------------------------------+
//	                 G S G     G S G    					|														Terminal List 																|
//	             S C L S H S C L S H S C      				+-----------------------------------------------------------+-----------------------------------------------------------------------+
//				 A A A A B B B B B C C C      				|  Terminal										   Pin		|  Terminal													   Pin		|
//															|	 Name			Terminal Description			No		|	 Name				  Terminal Description					No		|
//				 | | | | | | | | | | | |					+-----------------------------------------------------------+-----------------------------------------------------------------------+
//			    _o_o_o_o_o_o_o_o_o_o_o_o__					|	CA			Bootstrap Capacitor Phase A			47		|	GND			Ground											 2		|
//			   | /                        |					|	CB			Bootstrap Capacitor Phase B			42		|	GLB			Low-side Gate Drive Phase B						41		|
//		GHA	--o|/ 1					   36 |o-- GLC			|	CC			Bootstrap Capacitor Phase C			37		|	GLC			Low-side Gate Drive Phase C						36		|
//		GND	--o|						  |o-- LSSC			|	CP1			Pump Capacitor						 7		|	HA			Control Input A High Side						14		|
//	   VREG	--o|						  |o-- NC  			|	CP2			Pump Capacitor						 6		|	HB			Control Input B High Side						16		|
//		CP4	--o|						  |o-- NC  			|	CP3			Pump Capacitor						 5		|	HC			Control Input C High Side						18		|
//		CP3	--o|		AMT 49107 1		  |o-- NC  			|	CP4			Pump Capacitor						 4		|	LA			Control Input A Low Side						15		|
//		CP2	--o|		48L QFN (EV)	  |o-- NC  			|	CP5			VCP Charge Pump Capacitor			10 *	|	LB			Control Input B Low Side						17		|
//		CP1	--o|						  |o-- SCL 			|	CP6			VCP Charge Pump Capacitor			11 *	|	LC			Control Input C Low Side						19		|
//	   VBRG	--o|						  |o-- SBL 			| *	POK			Power OK Input						27		|	LSSA		Low-side Source Phase A							45		|
//		VBB	--o|						  |o-- SAL 			| *	SAL			Phase A logic output				28		|	LSSB		Low-side Source Phase B							40		|
//		CP5	--o|						  |o-- POK 			| *	RESETn		Standby Mode Control				26		|	LSSC		Low-side Source Phase C							35		|
//		CP6	--o|						  |o-- RESETn		| *	SCL			Phase C logic output				30		|	SA			Motor Connection Phase A						48		|
//	    VCP	--o| 12					   25 |o-- ENA			| *	NC			No connect; connect to GND			31		|	SB			Motor Connection Phase B						43		|
//			   |_ _ _ _ _ _ _ _ _ _ _ _ __|					| *	SBL			Phase B logic output				29		|	SC			Load Connection Phase C							38		|
//			     o o o o o o o o o o o o					| *	NC  		No connect; connect to GND			33		|	SCK			Serial Clock Input								22		|
//				 | | | | | | | | | | | |					| *	NC  		No connect; connect to GND			34		|	SDI			Serial Data Input								21		|
//															| *	NC  		No connect; connect to GND			32		|	SDO			Serial Data output								20		|
//			 	 D H L H L H L S S S S N					|	DIAG		Programmable diagnostic output		13 *	|	STRn		Serial Strobe (chip select) Input				23		|
//	             I A A B B C C D D C T C					|	ENABLE		Direct Output Activity Control		25 *	|	VBB			Main Power Supply								 9 *	|
//				 A             O I K R  					|	GHA			High-side Gate Drive Phase A		 1		|	VCP			VCP charge pump terminal						12 *	|
//				 G					 n						|	GHB			High-side Gate Drive Phase B		44		| *	NC			No connect; connect to GND						24		|
//											 				|	GHC			High-side Gate Drive Phase C		39		|	OOR			Current Sense Amplifier’s Bias Voltage Input	25		|
//															|	GLA			Low-side Gate Drive Phase A			46		|	VREG		VREG charge pump terminal						 3		|
//															|	PAD			Connect to Ground					Pad		|																		|
//															+-----------------------------------------------------------+-----------------------------------------------------------------------+

//----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------//
//																	 ___       __           _ _     ___      _																					//
//																	|   \ ___ / _|__ _ _  _| | |_  / __| ___| |_ _  _ _ __ 																		//
//																	| |) / -_)  _/ _` | || | |  _| \__ \/ -_)  _| || | '_ \																		//
//																	|___/\___|_| \__,_|\_,_|_|\__| |___/\___|\__|\_,_| .__/																		//
//																													 |_|   																		//
//----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------//
//	This is the state the DUTs & hardware are assumed to be in between test-function modules (source-files).  Be sure to leave each test module in this state upon exiting your tests.
//
//				+-------------------+---------------------------+				+-------+-------------------------------+-----------------------------------------------------------+
//				| Pin (49106)		|		Description			|				| Cbits	|Description					|							State							|
//				+-------------------+---------------------------+				+-------+-------------------------------+-----------------------------------------------------------+
//				| VBB				| APU forcing 12V - 100mA	|				| 0		| VBB Capacitor					| Open until after sleep currents are measured, then Closed	|
//				| VIO				| APU forcing 3V - 100mA	|				| 1		| Vreg\CP Capacitors			| Open until after sleep currents are measured, then Closed	|
//				| OOR				| APU forcing 3V - 100mA	|				| 2		| VCP\CP Capacitors				| Open until after sleep currents are measured, then Closed	|
//				| VCP				| Open						|				| 3		| EPAD to Ground or APU			| Open														|
//				| CPx				| Open						|				| 4		| APU floating on MPU			| Open														|
//				| Vreg				| APU forcing 14.5V - 100mA	|				| 5		| MTX to MPU\HCM				| Open														|
//				| STRn \ SCK \ SDI	| DPIN tristated			|				| 6		| DPIN Bypass Gxy for TDR		| Closed													|
//				| DIAG				| Open						|				| 7		| DPIN GH Mux					| Open														|
//				| SDO				| DPIN hooked up via buffer	|				| 8		| DPIN GH Mux					| Open														|
//				| Enable \ Hx \ Lx	| DPIN connected, tristate	|				| 9		| DPIN GL Mux					| Open														|
//				| Sx, LSSx			| Opto relay to GND			|				| 10	| DPIN GL Mux					| Open														|
//				| Cx				| Open						|				| 11	| APU to STR, SCK, SDI			| Open														|
//				| GHx \ GLx			| Open						|				| 12	| DPIN or APU to DIAG			| Open														|
//				| CSxP \ CSxM		| Opto to ground and relay  |				| 13	| APU to DIAG					| Open														|
//				|					| shorting (nK60x \ nk38x)	|				| 14	| APU to SDO					| Open														|
//				| CSxO				| Open						|				| 15	| DPIN to SDO BUFF IN TDR		| Open														|
//				+-------------------+---------------------------+				| 16	| SDO to Buffer or D3			| Closed													|
//																				| 17	| SDO to Buffer or QMS			| Open														|
//				+-------------------+---------------------------+				| 18	| Input DPIN Disconnect			| Closed													|
//				| Pin (49107		|							|				| 19	| APU to EN, HA, LA, HB or xx	| Closed													|
//				| differences)		|		Description			|				| 20	| APU to LB, HC, LC or xx		| Closed													|
//				+-------------------+---------------------------+				| 21	| GH to HCM or DPIN				| Open														|
//				|VBRG				| Tied to VBB via nK49		|				| 22	| GL to HCM or DPIN				| Open														|
//				|VIO \ OOR			| Do not exist				|				| 23	| HCM to C or S					| Open														|
//				|RESET \ POR		| APU connected forcing 0V	|				| 24	| APU to S						| Open														|
//				|SAL \ SBL \ SCL	| Open						|				| 25	| SPU to out					| Open														|
//				|CSxM \ CSxP \ CSxO	| Do not exist				|				| 26	| SPU to out					| Open														|
//				+-------------------+---------------------------+				| 27	| SPU to out					| Open														|
//																				| 28	| SPU to out					| Open														|
//																				| 29	| QMS							| Open														|
//																				| 30	| QMS							| Open														|
//																				| 31	| QMS							| Open														|
//																				| 32	| QMS							| Open														|
//																				| 33	| QMS							| Open														|
//																				| 34	| QMS							| Open														|
//																				| 35	| QMS							| Open														|
//																				| 36	| APU to P						| Open														|
//																				| 37	| APU Div on P					| Open														|
//																				| 38	| M \ P Common					| Closed													|
//																				| 39	| Snubber						| Open														|
//																				| 40	| APU to M						| Open														|
//																				| 41	| APU to O						| Open														|
//																				| 42	| Buff on O						| Open														|
//																				| 43	| CS Buffer to Div				| Open														|
//																				| 44	| CS Buffer Mux					| Open														|
//																				| 45	| CS Buffer Mux					| Open														|
//																				| 46	| D15 Mux						| Open														|
//																				| 47	| D15 Mux						| Open														|
//																				| 48	| SDO QMS Disconnect			| Open														|
//																				| 49	| VBRG to VBB					| Closed													|
//																				| 50	| 49107 Probe A					| Set by Product in Probe Only								|
//																				| 51	| 49107 Probe B					| Set by Product in Probe Only								|
//																				| 52	| 49107 Probe C					| Set by Product in Probe Only								|
//																				| 53	| Spare							| Open														|
//																				| 54	| Spare							| Open														|
//																				| 55	| Spare							| Open														|
//																				| 56	| Cap to GH						| Open														|
//																				| 57	| S to GND						| Closed													|
//																				| 58	| Cap to GL						| Open														|
//																				| 59	| LSS to GND					| Closed													|
//																				| 60	| CSM to GND					| Closed													|
//																				| 61	| 								| Open														|
//																				| 62	| DUT Free Clock (removed)		| Open														|
//																				| 63	| GPM Enable					| Closed													|
//																				+-------+-------------------------------+-----------------------------------------------------------+
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

#ifndef DO_TDR
 #pragma message( "Program is being built *without* TDR/empty-socket requirement." )
#endif

#ifdef METER_PROGRAM
 #pragma message( "Program is being built with per-function \"lwait()\" accumulator and datalog and serial-I/O counters" )
#endif

typedef enum
		{
			A491061							= 1,
			A491071,
			A491071_5,
			A491071_3,
		}	PRODUCT;

typedef enum
		{
			AA								= 1,
			BA,
			DA
		}	DSC;

typedef enum
		{
			FT_LIMITS						= 1,
			CI_LIMITS
		}	TESTLIMITS;

typedef enum
		{
			PREBAKE							= 1,
			POSTBAKE1,
			POSTBAKE2
		}	PROBE_PASS;

typedef enum
		{
			ROOM							= 1,
			COLD,
			HOT
		}	TEMPER;

typedef enum
		{
			CAS10495							= 10495,	// 491061TJP	- JP48
//			CASxxxxx,										// 491061VEV	- VEV (EV-48 7x7)

			CAS10161							= 10161,	// 491071VEV	- VEV (EV-48 7x7) - obsolete, left in for backwards compatibility
			CAS11528							= 11528,	// 491071VEV-5	- VEV (EV-48 7x7)
			CAS11529							= 11529		// 491071VEV-3	- VEV (EV-48 7x7)
		} CAS;

typedef enum 
		{
			OM106_VBB = 0,
			OM106_VREG,
			OM106_VCP,
			OM106_VIO,
			OM106_OOR,
			OM106_CP1,
			OM106_CP2,
			OM106_CP3,
			OM106_CP4,
			OM106_GHA,
			OM106_CP5,
			OM106_GLB,
			OM106_LSSA,
			OM106_ENABLE,
			OM106_LA,
			OM106_LB,
			OM106_LC,
			OM106_SDI,
			OM106_STRn,
			OM106_CC,
			OM106_CA,
			OM106_CP6,
			OM106_DIAG,
			OM106_GLC,
			OM106_SC,
			OM106_LSSB,
			OM106_GHB,
			OM106_GLA,
			OM106_SA,
			OM106_HA,
			OM106_HB,
			OM106_HC,
			OM106_SDO,
			OM106_SCK,
			OM106_CB,
			OM106_CS1M,
			OM106_CS2P,
			OM106_CS2O,
			OM106_CS3M,
			OM106_LSSC,
			OM106_GHC,
			OM106_SB,
			OM106_CS1P,
			OM106_CS1O,
			OM106_CS2M,
			OM106_CS3P,
			OM106_CS3O,
			OM106_GHA_gl,
			OM106_GHB_gl,
			OM106_GHC_gl,
			OM106_GLA_gl,
			OM106_GLB_gl,
			OM106_GLC_gl,
			OM106_GHA_CA,
			OM106_GHB_CB,
			OM106_GHC_CC,
			OM106_GLA_Vreg,
			OM106_GLB_Vreg,
			OM106_GLC_Vreg,
			NUM_PINS_106
		} A491061_PINS;

typedef enum 
		{
			OM107_VBB = 0,
			OM107_VREG,
			OM107_VCP,
			OM107_VBRG,
			OM107_CP1,
			OM107_CP2,
			OM107_CP3,
			OM107_CP4,
			OM107_GHA,
			OM107_CP6,
			OM107_DIAG,
			OM107_POK,
			OM107_LSSC,
			OM107_GHC,
			OM107_GLB,
			OM107_LSSA,
			OM107_LA,
			OM107_LB,
			OM107_LC,
			OM107_SDI,
			OM107_STRn,
			OM107_ENABLE,
			OM107_CC,
			OM107_CA,
			OM107_CP5,
			OM107_RESETn,
			OM107_GLC,
			OM107_SC,
			OM107_LSSB,
			OM107_GHB,
			OM107_GLA,
			OM107_SA,
			OM107_HA,
			OM107_HB,
			OM107_HC,
			OM107_SDO,
			OM107_SCK,
			OM107_SAL,
			OM107_SCL,
			OM107_SB,
			OM107_SBL,
			OM107_CB,
			OM107_GHA_gl,
			OM107_GHB_gl,
			OM107_GHC_gl,
			OM107_GLA_gl,
			OM107_GLB_gl,
			OM107_GLC_gl,
			OM107_GHA_CA,
			OM107_GHB_CB,
			OM107_GHC_CC,
			OM107_GLA_Vreg,
			OM107_GLB_Vreg,
			OM107_GLC_Vreg,
			NUM_PINS_107
		} A491071_PINS;

typedef struct
{
      double pre;
      double pst;
      
      double getdelta()
      {
            return( pst-pre );
      }

} OM_PREPOST;

typedef struct
{
      OM_PREPOST  neg;
      OM_PREPOST  pos;
} OM_POSNEG;

typedef struct
{
      OM_POSNEG   Pins[NUM_PINS_106];

      void  reset()
      {
            for( int i=0; i<NUM_PINS_106; i++ )
            {
                  Pins[i].neg.pre  = 9999;
                  Pins[i].neg.pst = -9999;
                  Pins[i].pos.pre  = 9999;
                  Pins[i].pos.pst = -9999;
            }
      }

} OM_491061;

typedef struct
{
      OM_POSNEG   Pins[NUM_PINS_107];

      void  reset()
      {
            for( int i=0; i<NUM_PINS_107; i++ )
            {
                  Pins[i].neg.pre  = 9999;
                  Pins[i].neg.pst = -9999;
                  Pins[i].pos.pre  = 9999;
                  Pins[i].pos.pst = -9999;
            }
      }

} OM_491071;

//	NOTE:	This must be in a group named " Datasheet Array Size " *including* the leading and trailing space!
//
//{{AFX_DEFINE_ACE_GROUP( Datasheet Array Size )
#define DSSIZE 5355
//}}AFX_DEFINE_ACE_GROUP
//{{AFX_ETS_FUNCTION_PROTOTYPES
ETS_PRGFLOW_FUNC InitTest( int DSIndex, LPCTSTR TestLabel );
ETS_PRGFLOW_FUNC Continuity( int DSIndex, LPCTSTR TestLabel );
ETS_PRGFLOW_FUNC Supply_Currents( int DSIndex, LPCTSTR TestLabel );
ETS_PRGFLOW_FUNC In_Logic_Cur( int DSIndex, LPCTSTR TestLabel );
ETS_PRGFLOW_FUNC SPI_BUS( int DSIndex, LPCTSTR TestLabel );
ETS_PRGFLOW_FUNC EEPROM_program( int DSIndex, LPCTSTR TestLabel );
ETS_PRGFLOW_FUNC Phase_Current( int DSIndex, LPCTSTR TestLabel );
ETS_PRGFLOW_FUNC Input_Logic_V( int DSIndex, LPCTSTR TestLabel );
ETS_PRGFLOW_FUNC bg_Trim( int DSIndex, LPCTSTR TestLabel );
ETS_PRGFLOW_FUNC Osc_Trim( int DSIndex, LPCTSTR TestLabel );
ETS_PRGFLOW_FUNC TSD( int DSIndex, LPCTSTR TestLabel );
ETS_PRGFLOW_FUNC EEPROM_Program_values( int DSIndex, LPCTSTR TestLabel );
ETS_PRGFLOW_FUNC Scan( int DSIndex, LPCTSTR TestLabel );
ETS_PRGFLOW_FUNC Gate_Stress( int DSIndex, LPCTSTR TestLabel );
ETS_PRGFLOW_FUNC CS_DC( int DSIndex, LPCTSTR TestLabel );
ETS_PRGFLOW_FUNC CS_Trans( int DSIndex, LPCTSTR TestLabel );
ETS_PRGFLOW_FUNC Vreg( int DSIndex, LPCTSTR TestLabel );
ETS_PRGFLOW_FUNC Bootstrap( int DSIndex, LPCTSTR TestLabel );
ETS_PRGFLOW_FUNC Gate_RDSON( int DSIndex, LPCTSTR TestLabel );
ETS_PRGFLOW_FUNC Gate_Slew_Currents( int DSIndex, LPCTSTR TestLabel );
ETS_PRGFLOW_FUNC UV( int DSIndex, LPCTSTR TestLabel );
ETS_PRGFLOW_FUNC GateUV( int DSIndex, LPCTSTR TestLabel );
ETS_PRGFLOW_FUNC STB_STG( int DSIndex, LPCTSTR TestLabel );
ETS_PRGFLOW_FUNC Gate_Timing( int DSIndex, LPCTSTR TestLabel );
ETS_PRGFLOW_FUNC PreBake_Check( int DSIndex, LPCTSTR TestLabel );
ETS_PRGFLOW_FUNC CS_VOCT( int DSIndex, LPCTSTR TestLabel );
ETS_PRGFLOW_FUNC PostContinuity( int DSIndex, LPCTSTR TestLabel );
ETS_PRGFLOW_FUNC CSTrim( int DSIndex, LPCTSTR TestLabel );
ETS_PRGFLOW_FUNC RESETn_Checker( int DSIndex, LPCTSTR TestLabel );
ETS_PRGFLOW_FUNC SPI_Timing( int DSIndex, LPCTSTR TestLabel );
ETS_PRGFLOW_FUNC vpos_tests( int DSIndex, LPCTSTR TestLabel );
ETS_PRGFLOW_FUNC WatchDog( int DSIndex, LPCTSTR TestLabel );
ETS_PRGFLOW_FUNC BootcapOK( int DSIndex, LPCTSTR TestLabel );
ETS_PRGFLOW_FUNC VGS_Qual_Time( int DSIndex, LPCTSTR TestLabel );
ETS_PRGFLOW_FUNC Sleep_Function( int DSIndex, LPCTSTR TestLabel );
ETS_PRGFLOW_FUNC OfflineDiags( int DSIndex, LPCTSTR TestLabel );
ETS_PRGFLOW_FUNC ContinuityLeakage( int DSIndex, LPCTSTR TestLabel );
ETS_PRGFLOW_FUNC Testtime( int DSIndex, LPCTSTR TestLabel );
ETS_PRGFLOW_FUNC HTOL_Sim( int DSIndex, LPCTSTR TestLabel );
//}}AFX_ETS_FUNCTION_PROTOTYPES

class CPM_491061MH_017 : public CTestMain
{
public:
    CPM_491061MH_017(PRG_FLOW *UserFlow) : CTestMain(UserFlow) {};
   ~CPM_491061MH_017(){};

//////////////////////////////////////////////////////////////////////////////
// Overridable Functions
//
//  To eliminate the need for any of these functions,
//  Remove their defination below, as well as the corresponding
//  Function body in the PM_491061MH_017.cpp file
//
    virtual BOOL  UserInit();                   // Called when user starts Application Program
    virtual BOOL  UserExit();                   // Called when user quits Application Program
    virtual BOOL  OnTestStartup();              // Called Before Program Flow Structure Execution
    virtual BOOL  OnTestCompletion();           // Called After Program Flow Structure Execution
    virtual BOOL  OnTestInit();                 // Called before 'GO / QUIT' buttons Displayed
    virtual BOOL  OnTestExit();                 // Called after 'QUIT' button pressed
    virtual BOOL  OnLogData();                  // Called during Datalogging
    virtual BOOL  OnFailSite(int site);         // Called during the msFailSite() utility
    virtual int   OnSot(int SotValue);          // Called while waiting for Start Of Test signal
    virtual BOOL  OnUtilError(int errnum);      // Called by the Utilities when an ETS Util Error occurs
    virtual BOOL  OnInterlock(ULONG intlocks);  // Called during the interlock check...
};

#define fastBin()	( GetTestMainVariable( STOP_ON_FAIL ) && msSiteStat( MS_ALL ) )

// For multisite
#define FOR_EACH_SITE(s)\
          for((s)=MS_SITE1;(s) < (NUM_SITES);(s)++)\
            if(msSiteStat((s)))

//{{AFX_ETS_PRODUCT_DATASHEET_VARIABLES
EXTERN_PDS_VARIABLE( EXTERN_PDS_INT, TestNmbr, "Test Number" );
EXTERN_PDS_VARIABLE( EXTERN_PDS_INT, SubTestNmbr, "Subtest Number" );
EXTERN_PDS_VARIABLE( EXTERN_PDS_CHAR, DLogDesc, "Datalog Description" );
EXTERN_PDS_VARIABLE( EXTERN_PDS_DOUBLE, Room_Pr_LoLim, "Room_Probe_Low_Limit" );
EXTERN_PDS_VARIABLE( EXTERN_PDS_DOUBLE, Room_Pr_HiLim, "Room_Probe_High_Limit" );
EXTERN_PDS_VARIABLE( EXTERN_PDS_DOUBLE, Cold_Pr_LoLim, "Cold_Probe_Low_Limit" );
EXTERN_PDS_VARIABLE( EXTERN_PDS_DOUBLE, Cold_Pr_HiLim, "Cold_Probe_High_Limit" );
EXTERN_PDS_VARIABLE( EXTERN_PDS_DOUBLE, Room_FT_LoLim, "Room_FT_Low_Limit" );
EXTERN_PDS_VARIABLE( EXTERN_PDS_DOUBLE, Room_FT_HiLim, "Room_FT_High_Limit" );
EXTERN_PDS_VARIABLE( EXTERN_PDS_DOUBLE, Room_CI_LoLim, "Room_CI_Low_Limit" );
EXTERN_PDS_VARIABLE( EXTERN_PDS_DOUBLE, Room_CI_HiLim, "Room_CI_High_Limit" );
EXTERN_PDS_VARIABLE( EXTERN_PDS_DOUBLE, Hot_FT_LoLim, "Hot_FT_Low_Limit" );
EXTERN_PDS_VARIABLE( EXTERN_PDS_DOUBLE, Hot_FT_HiLim, "Hot_FT_High_Limit" );
EXTERN_PDS_VARIABLE( EXTERN_PDS_DOUBLE, Hot_CI_LoLim, "Hot_CI_Low_Limit" );
EXTERN_PDS_VARIABLE( EXTERN_PDS_DOUBLE, Hot_CI_HiLim, "Hot_CI_High_Limit" );
EXTERN_PDS_VARIABLE( EXTERN_PDS_DOUBLE, Cold_FT_LoLim, "Cold_FT_Low_Limit" );
EXTERN_PDS_VARIABLE( EXTERN_PDS_DOUBLE, Cold_FT_HiLim, "Cold_FT_High_Limit" );
EXTERN_PDS_VARIABLE( EXTERN_PDS_DOUBLE, Cold_CI_LoLim, "Cold_CI_Low_Limit" );
EXTERN_PDS_VARIABLE( EXTERN_PDS_DOUBLE, Cold_CI_HiLim, "Cold_CI_High_Limit" );
EXTERN_PDS_VARIABLE( EXTERN_PDS_DOUBLE, DFormat, "Data Format" );
EXTERN_PDS_VARIABLE( EXTERN_PDS_CHAR, Units, "Units" );
EXTERN_PDS_VARIABLE( EXTERN_PDS_CHAR, LoFBin, "Low Fail Bin" );
EXTERN_PDS_VARIABLE( EXTERN_PDS_CHAR, HiFBin, "High Fail Bin" );
EXTERN_PDS_VARIABLE( EXTERN_PDS_CHAR, Comment, "Comment" );
//}}AFX_ETS_PRODUCT_DATASHEET_VARIABLES

//------------------------------------------------------------------------------------------------------------------
//	From the schematics (TED-2752, 2753 & 2873)
//	===========================================
//	OMRON_G6K_2F_12V: CBITS 0 - 55				xK0,  xK1,  xK2,  xK3,  xK4,  xK5,  xK6,  xK7,  xK8,  xK9,
//					and ALL GPR Relays;			xK10, xK11, xK12, xK13, xK14, xK15, xK16, xK17, xK18, xK19,
//												xK20, xK21, xK22, xK23, xK24, xK25, xK26, xK27, xK28, xK29,
//												xK30, xK31, xK32, xK33, xK34, xK35, xK36, xK37, xK38, xK39,
//												xK40, xK41, xK42, xK43, xK44, xK45, xK46, xK47, xK48,[xK49,
//	(probe: xK49 - xK51)						xK50, xK51],xK52, xK53, xK54, xK55
//
//	PHOTO_MOS_SWITCH_W_RES: CBITS 56 - 60		xK56,xK57,xK58,xK59,xK60
//
//------------------------------------------------------------------------------------------------------------------


//////////////////////////////////////////////////////////////////////////////
//
// ACE Define Block
//
// ETS AceWizard generated define blocks
//
//{{AFX_DEFINE_ACE_GROUP(Miscellaneous Defines)
#define		NUM_SITES						4
#define		LOG_COORDS						YES				// Statement turns on the X<Y cord in the ETS datalog
															// Appropriate lwait()s to use following close/open commands
															//	regardless of CBIT or GPK/GPM.  Use these definitions, and
#define		T_RELAY_CLOSE					(3 MSEC)		// 	we can do "wholesale" changes to the program based upon
#define		T_RELAY_OPEN					(3 MSEC)		//  actual relay settling time.
#define		T_RELAY_OPEN_CLOSE				T_RELAY_BOTH	// Use one of these "BOTH" definitions if the command is	
#define		T_RELAY_CLOSE_OPEN				T_RELAY_BOTH	//	opening and/or closing OMRONs simultaneously	
#define		T_RELAY_BOTH					(max(T_RELAY_CLOSE,T_RELAY_OPEN))
														
#define		T_OPTO_CLOSE					(3 MSEC)	
#define		T_OPTO_OPEN						(3 MSEC)
#define		T_OPTO_OPEN_CLOSE				T_OPTO_BOTH		// Use one of these "BOTH" definitions if the command is
#define		T_OPTO_CLOSE_OPEN				T_OPTO_BOTH		//	opening and/or closing OPTOs simultaneously
#define		T_OPTO_BOTH						(max(T_OPTO_CLOSE,T_OPTO_OPEN))
													
#define		T_MIXED_CLOSE					(max(T_RELAY_CLOSE,T_OPTO_CLOSE))
#define		T_MIXED_OPEN					(max(T_RELAY_OPEN,T_OPTO_OPEN))
#define		T_MIXED_OPEN_CLOSE				T_MIXED_BOTH	// Use one of these "MIXED" definitions if the command is
#define		T_MIXED_CLOSE_OPEN				T_MIXED_BOTH	//	opening and/or closing both types simultaneously
#define		T_MIXED_BOTH					(max(T_MIXED_CLOSE,T_MIXED_OPEN))

// Master-clock/resource frequencies...
#define		FREQ_100KHZ						100000			// 100 KHz
#define		MASTER_CLOCK_FREQ_50MHZ			50000000		// 50 MHz
#define		MASTER_CLOCK_FREQ_25MHZ			25000000		// 25 MHz
#define		MASTER_CLOCK_FREQ_20MHZ			20000000		// 25 MHz
#define		FREQ_500HZ						500				// 500 Hz
#define		FREQ_50KHZ						50000			// 5 KHz
#define		FREQ_10KHZ						10000			// 10 KHz
#define		FREQ_500KHZ						500000			// 500 KHz
#define		FREQ_1MHZ						1000000			// 1 MHz
#define		FREQ_2p5MHZ						2500000			// 2.5 MHz
#define		FREQ_5MHZ						5000000			// 5 MHz
#define		FREQ_10MHZ						10000000		// 10 MHz
#define 	DIVIDER_100KHZ					long(MASTER_CLOCK_FREQ_50MHZ / (100 KHZ))

// Units multipliers
#define 	MHZ		 						* 1000000		// Megahertz conversion
#define 	KHZ		 						* 1000			// Kilohertz conversion
#define 	HZ		 						* 1				// Hertz conversion
#define		MS								* 1000			// Microsecond conversion from ms
#define		SEC								* 1000000L		// Microsecond conversion from sec
#define		MSEC							* 1000			// Microsecond conversion from ms
#define		USEC							* 1				// Microsecond conversion from us
#define		NSEC							* 1E9			// Nanosecond conversion from second
#define		mV								* 1E-3			// Conversion from volts to mV
#define		mA								* 1000			// Conversion from amps to mA
#define		uA								* 1000000		// Conversion from amps to microamps
#define		uF								* 1E-6			// microfarads
#define		KOhm							* 1000			// KOhms

// Time-metric & time-delay helpers...
#define		DWELL_TAG						2
#define		DWELL_MARK						mark(DWELL_TAG);
#define		DWELL_UNTIL(t)					{for(;ltime(DWELL_TAG) < ((unsigned long)t););}	// dwell-time in usec

#define		T_ELAPSED_TAG					1
#define		T_ELAPSED_COMMENT(c)			etsprintf("Telapsed -> %s\n", ((c)?(c):"") );
#define		T_ELAPSED_MARK					mark(T_ELAPSED_TAG);
#define		T_ELAPSED_TIME(d)				etsprintf("Telapsed = %g-mS    %s\n", (double)ltime(T_ELAPSED_TAG)/1000.0, ((d)?(d):"") );

#define		ALARM							2
#define		ERROR_COLOR						RGB(255, 150, 100)
#define		WARNING_COLOR					YEL
#define		TEXT_COLOR						I_WHT

enum  plotIDs_e
{
	PLOT_SUPPLY_CURRENTS = 0,
	PLOT_BOOTSTRAP,
	PLOT_VREG,
	PLOT_INPUT_THRESHOLDS,
	PLOT_UNDERVOLTAGE,
	PLOT_GATE_THRESHOLDS,
	PLOT_TSD,
	PLOT_RDSON,
	PLOT_REGISTER,
	PLOT_CHARGE_PUMP,
	PLOT_INPUT_LEAKAGE,
	PLOT_OSCILLATOR_TRIM,
	PLOT_ISLEW_CURRENT,
	PLOT_STB_STG_THRESHOLDS,

// Device-specific graphs...
	PLOT_106_SENSE_AMPS,

	NUM_PLOTS,
};
#define	MAX_PLOTS	16	// maximum number of plot choices (max PopupSwitchDialog() entry count)

// Some helpful function-name replacements...
#define		strmatch(a,b)					!strcmp((a),(b))
#define		strnmatch(a,b,n)				!strncmp((a),(b),(n))
#define		strimatch(a,b)					!stricmp((a),(b))
#define		strnimatch(a,b,n)				!strnicmp((a),(b),(n))

#define		inbetween(l,r,h)				((l)<(r)  && (r)<(h))
#define		inrange(l,r,h)					((l)<=(r) && (r)<=(h))

#ifdef METER_PROGRAM
 #define	lwait(d)						reportWaitTimes(false, false, (d))
 #define	apu12mv(p,c,d)					reportAPUmeasV(false, false, (p), (c), (d))
 #define	apu12mi(p,g,c,d)				reportAPUmeasI(false, false, (p), (g), (c), (d))
 #define	sp100mv(p,v,i,c,d)				reportSPUmeasV(false, false, (p), (v), (i), (c), (d))
 #define	sp100mi(p,v,i,c,d)				reportSPUmeasI(false, false, (p), (v), (i), (c), (d))
 #define	mpumv(p,c,d)					reportMPUmeasV(false, false, (p), (c), (d))
 #define	mpumi(p,c,d)					reportMPUmeasI(false, false, (p), (c), (d))
 #define	qmsmv(p,m,c,d)					reportQMSmeasV(false, false, (p), (m), (c), (d))
 #define	dpinmv(p,c,d,s)					reportDPINmeasV(false, false, (p), (c), (d), (s))
 #define	dpinmi(p,c,d,s)					reportDPINmeasI(false, false, (p), (c), (d), (s))
#endif
//}}AFX_DEFINE_ACE_GROUP

//{{AFX_DEFINE_ACE_GROUP(GP Switches)
// GP Switch uses...
#define		GP1								 GP1
#define		FORCE_SIM						 GP2
#define		FORCE_TRIM						 GP3
#define		CLEAR_EEPROM					 GP4
#define		GP5								 GP5
#define		PLOT_GRAPHS						 GP6
#define		SPI_MONITORS					 GP7
#define		GP8								 GP8
#define		SET_FAKE_XY_IN_FT				 GP9
#define		PROBE_GRnR						GP10
//}}AFX_DEFINE_ACE_GROUP

//{{AFX_DEFINE_ACE_GROUP(Device Parameters)
#define		VBB_MIN_DIG_CORE				 3.4
#define		VBB_MIN							 4.5
#define		VBB_VREG_LO						 5.5
#define		VBB_VREG_HI						 7.5
#define		VBB_NOM							12.0
#define		VBB_EEPROM						28.0
#define		VBB_SLEEP_HI					35.0
#define		VBB_MAX							50.0

#define		VREG_VQUIET						15.5
#define		VREG_NOM						14.5
#define		VCP_VQUIET						15.5

#define		VIO_MIN							 3.0
#define		VIO_MAX							 5.5

#define		VOOR_MIN						 3.0
#define		VOOR_NOM						 3.3
#define		VOOR_MID						 4.25
#define		VOOR_MAX						 5.5

#define		DIG_HI							 3.3
#define		DIG_LO							 0.0
#define		DIG_HI_5V						 5.0
#define		DIG_HI_5p5V						 5.5
#define		TM_HI							 7.0				// testmode activation on SDI

#define		RCV_HI							(DIG_HI - 0.4)
#define		RCV_LO							 0.4
#define		RCV_HI_5V						(DIG_HI_5V - 0.4)
#define		RCV_HI_5p5V						(DIG_HI_5p5V - 0.4)
//}}AFX_DEFINE_ACE_GROUP

// --------- Not in an ACE define group --------

#define		DPIN0							0
#define		DPIN1							1
#define		DPIN2							2
#define		DPIN3							3
#define		DPIN4							4
#define		DPIN5							5
#define		DPIN6							6
#define		DPIN7							7
#define		DPIN8							8
#define		DPIN9							9
#define		DPIN10							10
#define		DPIN11							11
#define		DPIN12							12
#define		DPIN13							13
#define		DPIN14							14
#define		DPIN15							15
#define		DPIN16							16
#define		DPIN17							17
#define		DPIN18							18
#define		DPIN19							19
#define		DPIN20							20
#define		DPIN21							21
#define		DPIN22							22
#define		DPIN23							23
#define		DPIN24							24
#define		DPIN25							25
#define		DPIN26							26
#define		DPIN27							27
#define		DPIN28							28
#define		DPIN29							29
#define		DPIN30							30
#define		DPIN31							31

#define		DPIN32							32
#define		DPIN33							33
#define		DPIN34							34
#define		DPIN35							35
#define		DPIN36							36
#define		DPIN37							37
#define		DPIN38							38
#define		DPIN39							39
#define		DPIN40							40
#define		DPIN41							41
#define		DPIN42							42
#define		DPIN43							43
#define		DPIN44							44
#define		DPIN45							45
#define		DPIN46							46
#define		DPIN47							47
#define		DPIN48							48
#define		DPIN49							49
#define		DPIN50							50
#define		DPIN51							51
#define		DPIN52							52
#define		DPIN53							53
#define		DPIN54							54
#define		DPIN55							55
#define		DPIN56							56
#define		DPIN57							57
#define		DPIN58							58
#define		DPIN59							59
#define		DPIN60							60
#define		DPIN61							61
#define		DPIN62							62
#define		DPIN63							63

#define		QTMU0							0
#define		QTMU1							1
#define		QTMU2							2
#define		QTMU3							3

// Not in an AFX Define Group...
//
#define S1_APU_0		0
#define S1_APU_1		1
#define S1_APU_2		2
#define S1_APU_3		3
#define S1_APU_4		4
#define S1_APU_5		5
#define S1_APU_6		6
#define S1_APU_7		7
#define S1_APU_8		8
#define S1_APU_9		9
#define S1_APU_10		10
#define S1_APU_11		11
#define S1_APU_12		12
#define S1_APU_13		13
#define S1_APU_14		14
#define S1_APU_15		15
#define S1_APU_16		16
#define S1_APU_17		17
#define S1_APU_18		18
#define S1_APU_19		19
#define S1_APU_20		20
#define S1_APU_21		21
#define S1_APU_22		22
#define S1_APU_23		23

#define S2_APU_24		24
#define S2_APU_25		25
#define S2_APU_26		26
#define S2_APU_27		27
#define S2_APU_28		28
#define S2_APU_29		29
#define S2_APU_30		30
#define S2_APU_31		31
#define S2_APU_32		32
#define S2_APU_33		33
#define S2_APU_34		34
#define S2_APU_35		35
#define S2_APU_36		36
#define S2_APU_37		37
#define S2_APU_38		38
#define S2_APU_39		39
#define S2_APU_40		40
#define S2_APU_41		41
#define S2_APU_42		42
#define S2_APU_43		43
#define S2_APU_44		44
#define S2_APU_45		45
#define S2_APU_46		46
#define S2_APU_47		47

#define S3_APU_48		48
#define S3_APU_49		49
#define S3_APU_50		50
#define S3_APU_51		51
#define S3_APU_52		52
#define S3_APU_53		53
#define S3_APU_54		54
#define S3_APU_55		55
#define S3_APU_56		56
#define S3_APU_57		57
#define S3_APU_58		58
#define S3_APU_59		59
#define S3_APU_60		60
#define S3_APU_61		61
#define S3_APU_62		62
#define S3_APU_63		63
#define S3_APU_64		64
#define S3_APU_65		65
#define S3_APU_66		66
#define S3_APU_67		67
#define S3_APU_68		68
#define S3_APU_69		69
#define S3_APU_70		70
#define S3_APU_71		71

#define S4_APU_72		72
#define S4_APU_73		73
#define S4_APU_74		74
#define S4_APU_75		75
#define S4_APU_76		76
#define S4_APU_77		77
#define S4_APU_78		78
#define S4_APU_79		79
#define S4_APU_80		80
#define S4_APU_81		81
#define S4_APU_82		82
#define S4_APU_83		83
#define S4_APU_84		84
#define S4_APU_85		85
#define S4_APU_86		86
#define S4_APU_87		87
#define S4_APU_88		88
#define S4_APU_89		89
#define S4_APU_90		90
#define S4_APU_91		91
#define S4_APU_92		92
#define S4_APU_93		93
#define S4_APU_94		94
#define S4_APU_95		95

#define	S1_SPU_0		0
#define	S1_SPU_1		1
#define	S1_SPU_2		2
#define	S1_SPU_3		3

#define	S2_SPU_8		8
#define	S2_SPU_9		9
#define	S2_SPU_10		10
#define	S2_SPU_11		11

#define	S3_SPU_26		26
#define	S3_SPU_27		27
#define	S3_SPU_30		30
#define	S3_SPU_31		31

#define	S4_SPU_36		36
#define	S4_SPU_37		37
#define	S4_SPU_38		38
#define	S4_SPU_39		39


// ********************** HCM	***********************
//{{AFX_DEFINE_ACE_GROUP(HCM Block)
#define		S2_HCM0							0
#define		S2_HCM1							1
#define		S2_HCM2							2
#define		S2_HCM3							3
#define		S3_HCM4							4
#define		S3_HCM5							5
#define		S3_HCM6							6
#define		S3_HCM7							7
#define		S4_HCM8							8
#define		S4_HCM9							9
#define		S4_HCM10						10
#define		S4_HCM11						11
#define		S1_HCM12						12
#define		S1_HCM13						13
#define		S1_HCM14						14
#define		S1_HCM15						15
//}}AFX_DEFINE_ACE_GROUP

//{{AFX_DEFINE_ACE_GROUP(CBITS)
#define		C63_GPR_EN						63
//}}AFX_DEFINE_ACE_GROUP

//{{AFX_DEFINE_ACE_GROUP(HCM Relays)
#define		HCMxA_Relay						0
#define		HCMxB_Relay						1
#define		HCMxC_Relay						2
#define		HCMxD_Relay						3

#define		HCMxA_F_Relay					4
#define		HCMxB_F_Relay					5
#define		HCMxC_F_Relay					6
#define		HCMxD_F_Relay					7

#define		HCMxA_S_Relay					8
#define		HCMxB_S_Relay					9
#define		HCMxC_S_Relay					10
#define		HCMxD_S_Relay					11

//}}AFX_DEFINE_ACE_GROUP

//{{AFX_DEFINE_ACE_GROUP(HCM-A Pins)
//
// HCMUX 'A' ( S1:12, S2:0, S3:4, S4:8 ) 
#define		HCM_GHA_RELAY					HCMxA_Relay		// CB21 needs to be open; else DPIN to GHA (HCMUX open)
#define		HCM_GHB_RELAY					HCMxB_Relay		// CB21 needs to be open; else DPIN to GHB (HCMUX open) 
#define		HCM_GHC_RELAY					HCMxC_Relay		// CB21 needs to be open; else DPIN to GHC (HCMUX open)
#define		HCM_VCP_RELAY					HCMxD_Relay		// (direct-connect to device pin)
//
//}}AFX_DEFINE_ACE_GROUP

//{{AFX_DEFINE_ACE_GROUP(HCM-B Pins)
//
// HCMUX 'B' ( S1:13, S2:1, S3:5, S4:9 ) 
#define		HCM_CA_OR_SA_RELAY				HCMxA_Relay		// CB23 MUXs to CA (open) or SA (closed)
#define		HCM_CA_OR_SA_F_RELAY			HCMxA_F_Relay
#define		HCM_CB_OR_SB_RELAY				HCMxB_Relay		// CB23 MUXs to CB (open) or SB (closed)
#define		HCM_CB_OR_SB_F_RELAY			HCMxB_F_Relay
#define		HCM_CC_OR_SC_RELAY				HCMxC_Relay		// CB23 MUXs to CC (open) or SC (closed)
#define		HCM_CC_OR_SC_F_RELAY			HCMxC_F_Relay
#define		HCM_CP5_RELAY					HCMxD_Relay		// (direct-connect to device pin)
//
//}}AFX_DEFINE_ACE_GROUP

//{{AFX_DEFINE_ACE_GROUP(HCM-C Pins)
//
// HCMUX 'C' ( S1:14, S220, S3:6, S4:10 ) 
#define		HCM_GLA_RELAY					HCMxA_Relay		// CB22 needs to be open; else DPIN to GLA (HCMUX open)
#define		HCM_GLB_RELAY					HCMxB_Relay		// CB22 needs to be open; else DPIN to GLB (HCMUX open)
#define		HCM_GLC_RELAY					HCMxC_Relay		// CB22 needs to be open; else DPIN to GLC (HCMUX open)
#define		HCM_VBB_RELAY					HCMxD_Relay		// (direct-connect to device pin)
//
//}}AFX_DEFINE_ACE_GROUP

//{{AFX_DEFINE_ACE_GROUP(HCM-D Pins)
//
// HCMUX 'D' ( S1:15, S2:3, S3:7, S4:11 ) 
#define		HCM_LSSA_RELAY					HCMxA_Relay		// CB59 can GND this pin too (direct-connect to device pin)
#define		HCM_LSSB_RELAY					HCMxB_Relay		// CB59 can GND this pin too (direct-connect to device pin)
#define		HCM_LSSC_RELAY					HCMxC_Relay		// CB59 can GND this pin too (direct-connect to device pin)
#define		HCM_VREG_RELAY					HCMxD_Relay		// (direct-connect to device pin)
#define		HCM_VREG_F_RELAY				HCMxD_F_Relay
//
//}}AFX_DEFINE_ACE_GROUP

//{{AFX_DEFINE_ACE_GROUP(AWG and VEC)
#define		VDS_0p45V_LSA_AWG				"VDS 0.45V LSA"
#define		VDS_1p00V_LSA_AWG				"VDS 1.00V LSA"
#define		VDS_1p20V_LSA_AWG				"VDS 1.20V LSA"
#define		VDS_2p10V_LSA_AWG				"VDS 2.10V LSA"
#define		VDS_3p15V_LSA_AWG				"VDS 3.15V LSA"

#define		VDS_0p45V_HSA_AWG				"VDS 0.45V HSA"
#define		VDS_1p00V_HSA_AWG				"VDS 1.00V HSA"
#define		VDS_1p20V_HSA_AWG				"VDS 1.20V HSA"
#define		VDS_2p10V_HSA_AWG				"VDS 2.10V HSA"
#define		VDS_3p15V_HSA_AWG				"VDS 3.15V HSA"
#define		VDS_MaxThreshA_AWG				"VDS Max HSA"

#define		VDS_0p45V_LSB_AWG				"VDS 0.45V LSB"
#define		VDS_1p00V_LSB_AWG				"VDS 1.00V LSB"
#define		VDS_1p20V_LSB_AWG				"VDS 1.20V LSB"
#define		VDS_2p10V_LSB_AWG				"VDS 2.10V LSB"
#define		VDS_3p15V_LSB_AWG				"VDS 3.15V LSB"

#define		VDS_0p45V_HSB_AWG				"VDS 0.45V HSB"
#define		VDS_1p00V_HSB_AWG				"VDS 1.00V HSB"
#define		VDS_1p20V_HSB_AWG				"VDS 1.20V HSB"
#define		VDS_2p10V_HSB_AWG				"VDS 2.10V HSB"
#define		VDS_3p15V_HSB_AWG				"VDS 3.15V HSB"
#define		VDS_MaxThreshB_AWG				"VDS Max HSB"

#define		VDS_0p45V_LSC_AWG				"VDS 0.45V LSC"
#define		VDS_1p00V_LSC_AWG				"VDS 1.00V LSC"
#define		VDS_1p20V_LSC_AWG				"VDS 1.20V LSC"
#define		VDS_2p10V_LSC_AWG				"VDS 2.10V LSC"
#define		VDS_3p15V_LSC_AWG				"VDS 3.15V LSC"

#define		VDS_0p45V_HSC_AWG				"VDS 0.45V HSC"
#define		VDS_1p00V_HSC_AWG				"VDS 1.00V HSC"
#define		VDS_1p20V_HSC_AWG				"VDS 1.20V HSC"
#define		VDS_2p10V_HSC_AWG				"VDS 2.10V HSC"
#define		VDS_3p15V_HSC_AWG				"VDS 3.15V HSC"
#define		VDS_MaxThreshC_AWG				"VDS Max HSC"

#define		VDS_0p45V_LS_AWG				"VDS 0.45V LS"
#define		VDS_1p00V_LS_AWG				"VDS 1.00V LS"
#define		VDS_1p20V_LS_AWG				"VDS 1.20V LS"
#define		VDS_2p10V_LS_AWG				"VDS 2.10V LS"
#define		VDS_3p15V_LS_AWG				"VDS 3.15V LS"

#define		VDS_0p45V_HS_AWG				"VDS 0.45V HS"
#define		VDS_1p00V_HS_AWG				"VDS 1.00V HS"
#define		VDS_1p20V_HS_AWG				"VDS 1.20V HS"
#define		VDS_2p10V_HS_AWG				"VDS 2.10V HS"
#define		VDS_3p15V_HS_AWG				"VDS 3.15V HS"
#define		VDS_MaxThresh_AWG				"VDS Max HS"

#define		OL_OFFSTATE_SA_AWG				"OL OFF SA AWG"
#define		OL_OFFSTATE_SC_AWG				"OL OFF SC AWG"

#define		PHASE_COMPA_AWG					"PH A AWG"
#define		PHASE_COMPB_AWG					"PH B AWG"
#define		PHASE_COMPC_AWG					"PH C AWG"

#define		SENSE_DIFF_PTS					100				// Number of samples to digitize for differential transient
#define 	SENSE_DIFF_SEQ 					"DIFF_SEQ"			// Use for differential transient sequences
#define		DIFF_OUT						"Diff OUT"
#define		DIFF_OUT_AVG					"Diff OUT AVG"

#define		VPP_SEQ							"VPP_SEQ"

#define		VBRG_SEQ						"VBRG_SEQ"

// VREG.CPP definitions...
#define		Vreg_SEQ						"Vreg_SEQ"
#define		Vreg_VREG						"Vreg_VREG"		
#define		Vreg_VBB						"Vreg_VBB"		
#define		Vreg_VCP_106					"Vreg_VCP_106"
#define		Vreg_VCP_107					"Vreg_VCP_107"

// BOOTSTRAP.CPP definitions...
#define		Diode_I_SEQ						"Diode_I_SEQ"
#define		Diode_V_SEQ						"Diode_V_SEQ"
#define		Diode_R_I_AWG					"Diode_R_I_AWG"
#define		Diode_Lim_V_AWG					"Diode_Lim_V_AWG"
#define		AWG_STEP_D						(_countof(Diode_R_I_AWG_Data))		//120		// Used for the Boot Diode voltage measurements.  Keep this number divisible by 4
#define		AWG_STEP_DV						(_countof(Diode_Lim_V_AWG_Data))	// 50		// Used for the Boot Diode Current Limit measurements.
#define		Diode_V_OUTA					"Diode_V_OUTA"
#define		Diode_V_OUTB					"Diode_V_OUTB"
#define		Diode_V_OUTC					"Diode_V_OUTC"
#define		Diode_I_OUTA					"Diode_I_OUTA"
#define		Diode_I_OUTB					"Diode_I_OUTB"
#define		Diode_I_OUTC					"Diode_I_OUTC"

// Islew definitions
#define		ISLEW_SEQ						"ISLEW_SEQ"
#define		ISLEW_ACP						"ISLEW_ACP"
#define		ISLEW_AWG						"ISLEQ_AWG"
#define		ISLEW_CAPT						"ISLEW_CAPT"

// Timine
#define		WakeUpTimeSEQ					"WakeUpTimeSeq"

// Rdson definitions
#define		RDSON_SEQ						"RDSON_SEQ"	
#define		RDSON_HCM_SEQ					"RDSON HCM SEQ"
#define		RDSON_POS_AWG					"RDSon AWG Pos"
#define		RDSON_NEG_AWG					"RDSon AWG Neg"
#define		RDSON_SRC_AWG					"RDSON_SRC_AWG"
#define		RDSON_SNK_AWG					"RDSON_SNK_AWG"
#define		RDSON_HCM_AWG1					"RDSon HCM 1"
#define		RDSON_HCM_AWG2					"RDSon HCM 2"

#define		RDSON_HCM_SINGLE_SEQ			"RDSON SING SEQ"

// RDSON workspace names 15 chars max
#define		RDSON_RESP						"ROn V"

#define		RDSON_GLA_POS_V					"GLA pull down V"
#define		RDSON_GLB_POS_V					"GLB pull down V"
#define		RDSON_GLC_POS_V					"GLC pull down V"

#define		RDSON_GHA_POS_V					"GHA pull down V"
#define		RDSON_GHB_POS_V					"GHB pull down V"
#define		RDSON_GHC_POS_V					"GHC pull down V"

#define		RDSON_GLA_NEG_V					"GLA pull up V"
#define		RDSON_GLB_NEG_V					"GLB pull up V"
#define		RDSON_GLC_NEG_V					"GLC pull up V"

#define		RDSON_GHA_NEG_V					"GHA pull up V"
#define		RDSON_GHB_NEG_V					"GHB pull up V"
#define		RDSON_GHC_NEG_V					"GHC pull up V"

#define		RDSON_GLA_POS_I					"GLA pull down I"
#define		RDSON_GLB_POS_I					"GLB pull down I"
#define		RDSON_GLC_POS_I					"GLC pull down I"

#define		RDSON_GHA_POS_I					"GHA pull down I"
#define		RDSON_GHB_POS_I					"GHB pull down I"
#define		RDSON_GHC_POS_I					"GHC pull down I"

#define		RDSON_GLA_NEG_I					"GLA pull up I"
#define		RDSON_GLB_NEG_I					"GLB pull up I"
#define		RDSON_GLC_NEG_I					"GLC pull up I"

#define		RDSON_GHA_NEG_I					"GHA pull up I"
#define		RDSON_GHB_NEG_I					"GHB pull up I"
#define		RDSON_GHC_NEG_I					"GHC pull up I"

#define		RDSON_RESP0						"GLA Ron V"
#define		RDSON_RESP1						"GLB Ron V"
#define		RDSON_RESP2						"GLC Ron V"
#define		RDSON_RESP3						"GHA Ron V"
#define		RDSON_RESP4						"GHB Ron V"
#define		RDSON_RESP5						"GHC Ron V"

#define		RDSON_RESPI0					"GLA Ron I"
#define		RDSON_RESPI1					"GLB Ron I"
#define		RDSON_RESPI2					"GLC Ron I"
#define		RDSON_RESPI3					"GHA Ron I"
#define		RDSON_RESPI4					"GHB Ron I"
#define		RDSON_RESPI5					"GHC Ron I"
#define		RDSON_SEG1						20
#define		RDSON_SEG2						45
#define		RDSON_SEG3						10
#define		RDSON_SEG_TOTAL					(sizeof(RDSON_POS_AWG_Data)/sizeof(double))
#define		RDSON_POS_VALUE1				0
#define		RDSON_POS_VALUE2				150
#define		RDSON_POS_VALUE3				0
#define		RDSON_NEG_VALUE1				0
#define		RDSON_NEG_VALUE2				-150
#define		RDSON_NEG_VALUE3				0

//Open Load \ OverCurretn
#define		OL_OC_AWG						"OLandOC AWG"
#define		OL_OC_CAPT_CSO					"OLandOC CSO"

//LSS Disconnect
#define		LSSA_AWG						"LSSA AWG"
#define		LSSB_AWG						"LSSB AWG"
#define		LSSC_AWG						"LSSC AWG"

//VBRG Disconnect
#define		VBRG_6V_AWG						"VBRG_6V_AWG"
#define		VBRG_7V_AWG						"VBRG_7V_AWG"
#define		VBRG_8V_AWG						"VBRG_8V_AWG"
#define		VBRG_9V_AWG						"VBRG_9V_AWG"

//

// Sizes of Vreg regions
//
#define		VBB4p5_VREG0		50	// Common to both: VREG load-regulation regions
#define		VBB4p5_VREGm10		50
   #define	VBB4p5_to_5p5		 3	// (Vbb transition points)
#define		VBB5p5_VREGm32		50
   #define	VBB5p5_to_7p5		 5	// (Vbb transition points)
#define		VBB7p5_VREGm50		50
   #define	VBB7p5_to_12		11	// (Vbb transition points)
#define		VBB12_VREGm50		50
   #define	VBB12_to_50			88	// (Vbb transition points)
#define		VBB50_VREGm50		50
//
#define		VBB50_VCPm15		50	// '106: VCP load-regulation regions
  #define	VBB50_to_12			88	// (Vbb transition points)
#define		VBB12_VCPm15		50
  #define	VBB12_to_5p5		15	// (Vbb transition points)
#define		VBB5p5_VCPm15		50
  #define	VBB5p5_to_4p5		 3	// (Vbb transition points)
#define		VBB4p5_VCPm15		50  
  #define	VBB4p5_to_0			11	// (Vbb transition points)
//
#define		VBB50_VCPm14		50	// '107: VCP load-regulation regions
//#define	VBB50_to_12			88	// (Vbb transition points)
#define		VBB12_VCPm14		50
//#define	VBB12_to_5p5		15	// (Vbb transition points)
#define		VBB5p5_VCPm14		50
//#define	VBB5p5_to_4p5		 3	// (Vbb transition points)
#define		VBB4p5_VCPm14		50
//#define	VBB4p5_to_0			11	// (Vbb transition points)
//
#define VREG_MEAS_POINTS	( VBB4p5_VREG0 + VBB4p5_VREGm10 + VBB5p5_VREGm32 + VBB7p5_VREGm50 + VBB12_VREGm50 + VBB50_VREGm50 )
#define VCP_MEAS_POINTS_106	( VBB50_VCPm15 + VBB12_VCPm15 + VBB5p5_VCPm15 + VBB4p5_VCPm15 )
#define VCP_MEAS_POINTS_107	( VBB50_VCPm14 + VBB12_VCPm14 + VBB5p5_VCPm14 + VBB4p5_VCPm14 )

//}}AFX_DEFINE_ACE_GROUP


//{{AFX_DEFINE_ACE_GROUP(Test Function IDs)
#define	INITIALIZE						1
#define	CONTINUITY						10
#define	SUPPLY_CURRENTS					20
#define	INPUT_LOGIC_CURRENT				30
#define	SPI_BUS_SPEC					35
#define	EEPROM_PROGRAM					40
#define	PHASE_CURRENT					50
#define	INPUT_LOGIC_VOLTAGE_THRESHOLDS	60		
#define	BG_TRIM							70
#define	OSC_TRIM						80
#define	STB_STG_FAULTS					85
#define	TEMP_SHUT_DOWN					90
#define	GATE_SLEW_CURRENTS				100	

#define	EEPROM_PROGRAM_VALUES			140		
#define	SCAN_PRE						150
#define	GATE_STRESS						160
#define	SCAN							170
#define	SUPPLY_CURRENTS2				180
#define	CS_DCS							200
#define	CS_TRANS						205	
#define	CS_OVER_CURRENT_THRESH			210
#define	VREG							230
#define	BOOTSTRAP						240
#define	GATE_RDSON						250
	
#define	UNDER_VOLTAGE					270	
#define	GATEUV							280
#define	GATE_DRIVER_TIMING				300	
#define	QUALIFY_TIME					350
#define	PREBAKE_CHECK					700	
#define	POST_CONTINUITY					999
//}}AFX_DEFINE_ACE_GROUP


//{{AFX_DEFINE_ACE_GROUP(Constant String Defines )

//}}AFX_DEFINE_ACE_GROUP

/**************************************************************
*                                                             *
*             Pinmap File Header                              *
*             Auto-generated by PinmapGenerator.xlsm v1.1     *
*                                                             *
***************************************************************/


//{{AFX_DEFINE_ACE_GROUP(qtmu resource defines)
#define DIGQTMU0	0
#define DIGQTMU1	1
#define DIGQTMU2	2
#define DIGQTMU3	3
//}}AFX_DEFINE_ACE_GROUP

//{{AFX_DEFINE_ACE_GROUP(qtmu_direct_a resource defines)
//}}AFX_DEFINE_ACE_GROUP

//{{AFX_DEFINE_ACE_GROUP(qtmu_direct_b resource defines)
//}}AFX_DEFINE_ACE_GROUP

//{{AFX_DEFINE_ACE_GROUP(cbit64 resource defines)
#define USRBIT0	0
#define USRBIT1	1
#define USRBIT2	2
#define USRBIT3	3
#define USRBIT4	4
#define USRBIT5	5
#define USRBIT6	6
#define USRBIT7	7
#define USRBIT8	8
#define USRBIT9	9
#define USRBIT10	10
#define USRBIT11	11
#define USRBIT12	12
#define USRBIT13	13
#define USRBIT14	14
#define USRBIT15	15
#define USRBIT16	16
#define USRBIT17	17
#define USRBIT18	18
#define USRBIT19	19
#define USRBIT20	20
#define USRBIT21	21
#define USRBIT22	22
#define USRBIT23	23
#define USRBIT24	24
#define USRBIT25	25
#define USRBIT26	26
#define USRBIT27	27
#define USRBIT28	28
#define USRBIT29	29
#define USRBIT30	30
#define USRBIT31	31
#define USRBIT32	32
#define USRBIT33	33
#define USRBIT34	34
#define USRBIT35	35
#define USRBIT36	36
#define USRBIT37	37
#define USRBIT38	38
#define USRBIT39	39
#define USRBIT40	40
#define USRBIT41	41
#define USRBIT42	42
#define USRBIT43	43
#define USRBIT44	44
#define USRBIT45	45
#define USRBIT46	46
#define USRBIT47	47
#define USRBIT48	48
#define USRBIT49	49
#define USRBIT50	50
#define USRBIT51	51
#define USRBIT52	52
#define USRBIT56	56
#define USRBIT57	57
#define USRBIT58	58
#define USRBIT59	59
#define USRBIT60	60
#define USRBIT63	63
//}}AFX_DEFINE_ACE_GROUP

//{{AFX_DEFINE_ACE_GROUP(spu-100-dsp resource defines)
#define SPU0	0
#define SPU1	1
#define SPU2	2
#define SPU3	3
#define SPU8	8
#define SPU9	9
#define SPU10	10
#define SPU11	11
#define SPU26	26
#define SPU27	27
#define SPU30	30
#define SPU31	31
#define SPU36	36
#define SPU37	37
#define SPU38	38
#define SPU39	39
//}}AFX_DEFINE_ACE_GROUP

//{{AFX_DEFINE_ACE_GROUP(mat8x8 resource defines)
#define MAT0	0
#define MAT1	1
#define MAT2	2
#define MAT3	3
#define MAT4	4
#define MAT5	5
#define MAT6	6
#define MAT7	7
#define MAT8	8
#define MAT9	9
#define MAT10	10
#define MAT11	11
#define MAT12	12
#define MAT13	13
#define MAT14	14
#define MAT15	15
//}}AFX_DEFINE_ACE_GROUP

//{{AFX_DEFINE_ACE_GROUP(mat_input resource defines)
#define MATIN0	0
#define MATIN1	1
#define MATIN2	2
#define MATIN3	3
#define MATIN4	4
#define MATIN5	5
#define MATIN6	6
#define MATIN7	7
#define MATIN8	8
#define MATIN9	9
#define MATIN10	10
#define MATIN11	11
#define MATIN12	12
#define MATIN13	13
#define MATIN14	14
#define MATIN15	15
//}}AFX_DEFINE_ACE_GROUP

//{{AFX_DEFINE_ACE_GROUP(apu-12 resource defines)
#define APU0	0
#define APU1	1
#define APU2	2
#define APU3	3
#define APU4	4
#define APU5	5
#define APU6	6
#define APU7	7
#define APU8	8
#define APU9	9
#define APU10	10
#define APU11	11
#define APU12	12
#define APU13	13
#define APU14	14
#define APU15	15
#define APU17	17
#define APU18	18
#define APU19	19
#define APU20	20
#define APU21	21
#define APU22	22
#define APU23	23
#define APU24	24
#define APU25	25
#define APU26	26
#define APU27	27
#define APU28	28
#define APU29	29
#define APU30	30
#define APU31	31
#define APU32	32
#define APU33	33
#define APU34	34
#define APU35	35
#define APU48	48
#define APU49	49
#define APU50	50
#define APU51	51
#define APU52	52
#define APU53	53
#define APU54	54
#define APU55	55
#define APU56	56
#define APU57	57
#define APU58	58
#define APU59	59
#define APU60	60
#define APU61	61
#define APU62	62
#define APU63	63
#define APU65	65
#define APU66	66
#define APU67	67
#define APU68	68
#define APU69	69
#define APU70	70
#define APU71	71
#define APU36	36
#define APU37	37
#define APU38	38
#define APU39	39
#define APU41	41
#define APU42	42
#define APU43	43
#define APU44	44
#define APU45	45
#define APU46	46
#define APU47	47
#define APU72	72
#define APU73	73
#define APU74	74
#define APU75	75
#define APU76	76
#define APU77	77
#define APU78	78
#define APU79	79
#define APU80	80
#define APU81	81
#define APU82	82
#define APU83	83
#define APU84	84
#define APU85	85
#define APU86	86
#define APU87	87
#define APU89	89
#define APU90	90
#define APU91	91
#define APU92	92
#define APU93	93
#define APU94	94
#define APU95	95
//}}AFX_DEFINE_ACE_GROUP

//{{AFX_DEFINE_ACE_GROUP(qms resource defines)
#define QMS0	0
#define QMS1	1
#define QMS2	2
#define QMS3	3
#define QMS4	4
#define QMS5	5
#define QMS6	6
#define QMS7	7
//}}AFX_DEFINE_ACE_GROUP

//{{AFX_DEFINE_ACE_GROUP(hcmux resource defines)
#define HCM0	0
#define HCM1	1
#define HCM2	2
#define HCM3	3
#define HCM4	4
#define HCM5	5
#define HCM6	6
#define HCM7	7
#define HCM8	8
#define HCM9	9
#define HCM10	10
#define HCM11	11
#define HCM12	12
#define HCM13	13
#define HCM14	14
#define HCM15	15
//}}AFX_DEFINE_ACE_GROUP

//{{AFX_DEFINE_ACE_GROUP(mpu resource defines)
#define MPU88	88
#define MPU89	89
#define MPU90	90
#define MPU91	91
//}}AFX_DEFINE_ACE_GROUP

//{{AFX_DEFINE_ACE_GROUP(gpk resource defines)
#define GPK21	21
#define GPK22	22
#define GPK23	23
#define GPK24	24
#define GPK25	25
#define GPK26	26
#define GPK27	27
#define GPK28	28
#define GPK29	29
#define GPK30	30
#define GPK31	31
#define GPK32	32
//}}AFX_DEFINE_ACE_GROUP

//{{AFX_DEFINE_ACE_GROUP(gpm resource defines)
#define GPM1	1
#define GPM2	2
#define GPM3	3
#define GPM4	4
#define GPM5	5
#define GPM6	6
#define GPM7	7
#define GPM8	8
#define GPM9	9
#define GPM10	10
#define GPM11	11
#define GPM12	12
#define GPM13	13
#define GPM14	14
#define GPM15	15
#define GPM16	16
#define GPM17	17
#define GPM18	18
#define GPM19	19
#define GPM20	20
#define GPM21	21
#define GPM22	22
#define GPM25	25
#define GPM26	26
#define GPM27	27
#define GPM28	28
#define GPM29	29
#define GPM30	30
#define GPM31	31
#define GPM32	32
//}}AFX_DEFINE_ACE_GROUP


//{{AFX_DEFINE_ACE_GROUP(Site 1 defines)
#define GHA_APU_S1	APU4
#define VREG_APU_S1	APU23
#define VREG_SPU_S1	SPU3
#define CP4_APU_S1	APU12
#define CP3_APU_S1	APU13
#define CP2_APU_S1	APU14
#define CP1_APU_S1	APU15
#define VBB_APU_S1	APU11
#define VBB_SPU_S1	SPU1
#define VBB_MPU_S1	MPU88
#define VBRG_SPU_S1	SPU2
#define CP5_APU_S1	APU20
#define CP6_APU_S1	APU18
#define VCP_SPU_S1	SPU0
#define VCP_MPU_S1	MPU88
#define DIAG_APU_S1	APU11
#define ENABLE_APU_S1	APU3
#define HA_APU_S1	APU4
#define LA_APU_S1	APU5
#define HB_APU_S1	APU6
#define LB_APU_S1	APU7
#define HC_APU_S1	APU8
#define LC_APU_S1	APU9
#define STRN_APU_S1	APU0
#define SCK_APU_S1	APU1
#define SDI_APU_S1	APU2
#define SDO_APU_S1	APU19
#define SDO_QMS_S1	QMS0
#define VIO_APU_S1	APU22
#define VIO_SPU_S1	SPU2
#define NC_APU_S1	APU18
#define OOR_APU_S1	APU10
#define OOR_SPU_S1	SPU0
#define ENABLE_PAD_SPU_S1	SPU0
#define OOR_ENABLE_APU_S1	APU10
#define CS1P_APU_S1	APU12
#define CS1P_QMS_S1	QMS0
#define RESETN_APU_S1	APU10
#define CS1P_RESET_APU_S1	APU12
#define CS1M_APU_S1	APU13
#define CS1M_QMS_S1	QMS0
#define POK_APU_S1	APU22
#define POK_SPU_S1	SPU2
#define CS1M_POK_APU_S1	APU13
#define CS1O_APU_S1	APU14
#define CS1O_QMS_S1	QMS2
#define CS1O_SAL_APU_S1	APU14
#define SAL_APU_S1	APU14
#define CS2P_APU_S1	APU15
#define CS2P_QMS_S1	QMS0
#define SBL_APU_S1	APU15
#define CS2P_SBL_APU_S1	APU15
#define CS2M_APU_S1	APU17
#define CS2M_QMS_S1	QMS0
#define SCL_APU_S1	APU17
#define CS2M_SCL_APU_S1	APU17
#define CS2O_APU_S1	APU18
#define CS2O_QMS_S1	QMS2
#define CS3P_APU_S1	APU19
#define CS3P_QMS_S1	QMS0
#define CS3M_APU_S1	APU20
#define CS3M_QMS_S1	QMS0
#define CS3O_APU_S1	APU21
#define CS3O_QMS_S1	QMS2
#define LSSC_APU_S1	APU2
#define GLC_APU_S1	APU9
#define CC_SPU_S1	SPU3
#define SC_APU_S1	APU21
#define GHC_APU_S1	APU8
#define LSSB_APU_S1	APU1
#define GLB_APU_S1	APU7
#define CB_SPU_S1	SPU2
#define SB_APU_S1	APU17
#define GHB_APU_S1	APU6
#define LSSA_APU_S1	APU0
#define GLA_APU_S1	APU5
#define CA_SPU_S1	SPU1
#define SA_APU_S1	APU3
#define PAD_APU_S1	APU19
#define PGND_APU_S1	APU19
#define KGND_APU_S1	APU19
#define C0_VBBCAPTODISCHARGE_OR_VBB_USRBIT_S1	USRBIT0
#define C1_VREGCPCAPTODISCHARGE_OR_VREGCP_USRBIT_S1	USRBIT1
#define C2_VCPCPCAPTODISCHARGE_OR_VCPCP_USRBIT_S1	USRBIT2
#define C3_EPADTOGND_OR_APU_USRBIT_S1	USRBIT3
#define C4_APUREFTOGND_OR_MPU_USRBIT_S1	USRBIT4
#define C5_MTXDISC_OR_MPU_HCM_USRBIT_S1	USRBIT5
#define C6_DPINTOGXYDIV_OR_DIRECT_USRBIT_S1	USRBIT6
#define C7_DPINMUXTOSDO_GHB_OR_GHA_GHC_USRBIT_S1	USRBIT7
#define C8_DPINMUXTOSDO_GHA_OR_GHB_GHC_USRBIT_S1	USRBIT8
#define C9_DPINMUXTOGLB_OR_GLA_GLC_USRBIT_S1	USRBIT9
#define C10_DPINMUXTOGLA_OR_GLB_GLC_USRBIT_S1	USRBIT10
#define C11_APUTOLSSX_OR_SPI_IN_USRBIT_S1	USRBIT11
#define C12_DIAGTOAPU_OR_DPIN_USRBIT_S1	USRBIT12
#define C13_APUDISC_OR_DIAG_USRBIT_S1	USRBIT13
#define C14_APUTOEPAD_OR_SDO_USRBIT_S1	USRBIT14
#define C15_SDOBUFFINTOSDO_OR_DPIN_USRBIT_S1	USRBIT15
#define C16_SDOTODPIN_OR_BUFFER_USRBIT_S1	USRBIT16
#define C17_SDOTOQMS_OR_BUFFER_USRBIT_S1	USRBIT17
#define C18_DPINDISC_OR_HX_LX_USRBIT_S1	USRBIT18
#define C18_DPINDISC_OR_ENABLE_USRBIT_S1	USRBIT18
#define C19_APUTOSA_OR_ENABLE_USRBIT_S1	USRBIT19
#define C19_APUTOGHA_OR_HA_USRBIT_S1	USRBIT19
#define C19_APUTOGLA_OR_LA_USRBIT_S1	USRBIT19
#define C19_APUTOGHB_OR_HB_USRBIT_S1	USRBIT19
#define C20_APUTOGLB_OR_LB_USRBIT_S1	USRBIT20
#define C20_APUTOGHC_TO_HC_USRBIT_S1	USRBIT20
#define C20_APUTOGLC_OR_LC_USRBIT_S1	USRBIT20
#define C21_GHXTOAPU_HCM_OR_DPIN_USRBIT_S1	USRBIT21
#define C22_GLXTOAPU_HCM_OR_DPIN_USRBIT_S1	USRBIT22
#define C23_HCMTOCX_OR_SX_USRBIT_S1	USRBIT23
#define C24_APUDISC_OR_SX_USRBIT_S1	USRBIT24
#define C25_SPUDISC_OR_VBRG_SX_USRBIT_S1	USRBIT25
#define C26_SPUTOVBRG_OR_SX_USRBIT_S1	USRBIT26
#define C27_SPUDISC_OR_CX_SX_USRBIT_S1	USRBIT27
#define C28_SPUTOCX_OR_SX_USRBIT_S1	USRBIT28
#define C29_QMSTOMUX_OR_CS3_USRBIT_S1	USRBIT29
#define C30_QMSTOMUX_OR_CS2_USRBIT_S1	USRBIT30
#define C31_QMSTOMUX_OR_CS1_USRBIT_S1	USRBIT31
#define C32_QMSTOMUX_OR_MTX_USRBIT_S1	USRBIT32
#define C33_QMSTOMUX_OR_CS2O_CS3O_USRBIT_S1	USRBIT33
#define C34_QMSDISC_OR_SDO_USRBIT_S1	USRBIT34
#define C35_QMSDISC_CS2_OR_CS1_CS3_USRBIT_S1	USRBIT35
#define C36_APUTO_CSXP_OR_CP4_CP1_TSTPNT_USRBIT_S1	USRBIT36
#define C37_CSXPTOAPU_OR_DIV_USRBIT_S1	USRBIT37
#define C38_CSXP_CSXM_DISC_OR_COMMON_USRBIT_S1	USRBIT38
#define C39_CSXDISC_OR_SNUBBER_USRBIT_S1	USRBIT39
#define C40_APUTOCSXM_OR_CP3_SB_CP5_USRBIT_S1	USRBIT40
#define C41_APUTOCSXO_OR_CP2_CP6_SC_USRBIT_S1	USRBIT41
#define C42_CSXOTOQMS_OR_BUFFER_USRBIT_S1	USRBIT42
#define C43_CSXPMUXTOBUFFER_OR_DIV_USRBIT_S1	USRBIT43
#define C44_CSBUFFERTOCS1_OR_CS2_CS3_USRBIT_S1	USRBIT44
#define C45_CSBUFFERTOCS2_OR_CS1_CS3_USRBIT_S1	USRBIT45
#define C46_DPINTOTPROP_CS1O_OR_CS2O_CS3O_USRBIT_S1	USRBIT46
#define C47_DPINTOTPROP_CS2O_OR_CS1O_CS3O_USRBIT_S1	USRBIT47
#define C48_SDODISC_OR_QMS_USRBIT_S1	USRBIT48
#define C49_VBRGTOVBB_OR_DISC_USRBIT_S1	USRBIT49
#define C50_PROBEA_USRBIT_S1	USRBIT50
#define C51_PROBEB_USRBIT_S1	USRBIT51
#define C52_PROBEC_USRBIT_S1	USRBIT52
#define C56_CAPDISC_OR_GHX_USRBIT_S1	USRBIT56
#define C57_GNDDISC_OR_SX_USRBIT_S1	USRBIT57
#define C58_CAPDISC_OR_GLX_USRBIT_S1	USRBIT58
#define C59_GNDDISC_OR_LSSX_USRBIT_S1	USRBIT59
#define C60_GNDDISC_OR_CSXM_USRBIT_S1	USRBIT60
#define C63_GPMDISABLE_ENABLE_USRBIT_S1	USRBIT63
#define MPU_MPU_S1	MPU88
#define SPU_A_SPU_S1	SPU0
#define SPU_B_SPU_S1	SPU1
#define SPU_C_SPU_S1	SPU2
#define SPU_D_SPU_S1	SPU3
#define SPUA_H_MATIN_S1	MATIN0
#define SPUA_L_MATIN_S1	MATIN1
#define SPUC_H_MATIN_S1	MATIN2
#define SPUC_L_MATIN_S1	MATIN3
#define VBB_MTX_MAT_S1	MAT0
#define VBRG_MTX_MAT_S1	MAT0
#define VCP_MTX_MAT_S1	MAT1
#define MPUH_QMS_MTX_MAT_S1	MAT2
#define MPUL_QMS_MTX_MAT_S1	MAT3
#define MPUH_0_HCM_S1	HCM12
#define MPUX_1_HCM_S1	HCM13
#define MPUH_2_HCM_S1	HCM14
#define MPUX_3_HCM_S1	HCM15
#define GPK21_QMS0L_GND_QMS0LDIF_GPK_S1	GPK21
#define GPK27_QMS1L_GND_QMS1LDIF_GPK_S1	GPK27
#define GPK22_SPUAL_GND_SPUALDIF_GPK_S1	GPK22
#define GPK28_SPUAL_GND_SPUALDIF_GPK_S1	GPK28
#define GPK23_SPUBL_GND_SPUBDIF_GPK_S1	GPK23
#define GPK29_SPUBL_GND_SPUBDIF_GPK_S1	GPK29
#define GPK25_SPUCL_GND_SPUCLDIF_GPK_S1	GPK25
#define GPK31_SPUCL_GND_SPUCLDIF_GPK_S1	GPK31
#define GPK24_QMS2L_GND_QMS2LDIF_GPK_S1	GPK24
#define GPK30_QMS3L_GND_QMS3LDIF_GPK_S1	GPK30
#define GPK26_SPUDL_GND_SPUDLDIF_GPK_S1	GPK26
#define GPK32_SPUDL_GND_SPUDLDIF_GPK_S1	GPK32
#define GPM1_QMS0_DISC_UP1_GPM_S1	GPM1
#define GPM17_QMS1_DISC_UP5_GPM_S1	GPM17
#define GPM2_APU10_DISC_UP1_GPM_S1	GPM2
#define GPM18_APU34_DISC_UP5_GPM_S1	GPM18
#define GPM3_SPUA_DISC_UP1_GPM_S1	GPM3
#define GPM19_SPUA_DISC_UP5_GPM_S1	GPM19
#define GPM4_QMS0_DISC_UP2_GPM_S1	GPM4
#define GPM20_QMS1_DISC_UP2_GPM_S1	GPM20
#define GPM5_APU11_DISC_UP2_GPM_S1	GPM5
#define GPM21_APU35_DISC_UP6_GPM_S1	GPM21
#define GPM6_SPUB_DISC_UP2_GPM_S1	GPM6
#define GPM22_SPUB_DISC_UP6_GPM_S1	GPM22
#define GPM7_HCM12_HCM13_MPU88H_OR_MPU88L_GPM_S1	GPM7
#define GPM15_HCM0_HCM1_MPU89H_OR_MPU89L_GPM_S1	GPM15
#define GPM8_HCM14_HCM15_MPU88H_OR_MPU88L_GPM_S1	GPM8
#define GPM16_HCM2_HCM3_MPU89H_OR_MPU89L_GPM_S1	GPM16
#define GPM9_QMS2_DISC_UP3_GPM_S1	GPM9
#define GPM25_QMS3_DISC_UP7_GPM_S1	GPM25
#define GPM10_APU22_DISC_UP3_GPM_S1	GPM10
#define GPM26_APU46_DISC_UP7_GPM_S1	GPM26
#define GPM11_SPUC_DISC_UP3_GPM_S1	GPM11
#define GPM27_SPUC_DISC_UP7_GPM_S1	GPM27
#define GPM12_QMS2_DISC_UP4_GPM_S1	GPM12
#define GPM28_QMS3_DISC_UP8_GPM_S1	GPM28
#define GPM13_APU23_DISC_UP4_GPM_S1	GPM13
#define GPM29_APU47_DISC_UP8_GPM_S1	GPM29
#define GPM14_SPUD_DISC_UP4_GPM_S1	GPM14
#define GPM30_SPUD_DISC_UP8_GPM_S1	GPM30
#define GPM31_MPU88AL_PGND_MPU88ALDIF_GPM_S1	GPM31
#define GPM32_MPU89BL_PGND_MPU89BLDIF_GPM_S1	GPM32
#define QMSA_QMS_S1	QMS0
#define QMSB_QMS_S1	QMS2
#define DIG_QTMU_DIGQTMU_S1	DIGQTMU0
//}}AFX_DEFINE_ACE_GROUP

//{{AFX_DEFINE_ACE_GROUP(Site 2 defines)
#define GHA_APU_S2	APU28
#define VREG_APU_S2	APU47
#define VREG_SPU_S2	SPU11
#define CP4_APU_S2	APU36
#define CP3_APU_S2	APU37
#define CP2_APU_S2	APU38
#define CP1_APU_S2	APU39
#define VBB_APU_S2	APU35
#define VBB_SPU_S2	SPU9
#define VBB_MPU_S2	MPU89
#define VBRG_SPU_S2	SPU10
#define CP5_APU_S2	APU44
#define CP6_APU_S2	APU42
#define VCP_SPU_S2	SPU8
#define VCP_MPU_S2	MPU89
#define DIAG_APU_S2	APU35
#define ENABLE_APU_S2	APU27
#define HA_APU_S2	APU28
#define LA_APU_S2	APU29
#define HB_APU_S2	APU30
#define LB_APU_S2	APU31
#define HC_APU_S2	APU32
#define LC_APU_S2	APU33
#define STRN_APU_S2	APU24
#define SCK_APU_S2	APU25
#define SDI_APU_S2	APU26
#define SDO_APU_S2	APU43
#define SDO_QMS_S2	QMS1
#define VIO_APU_S2	APU46
#define VIO_SPU_S2	SPU10
#define NC_APU_S2	APU42
#define OOR_APU_S2	APU34
#define OOR_SPU_S2	SPU8
#define ENABLE_PAD_SPU_S2	SPU8
#define OOR_ENABLE_APU_S2	APU34
#define CS1P_APU_S2	APU36
#define CS1P_QMS_S2	QMS1
#define RESETN_APU_S2	APU34
#define CS1P_RESET_APU_S2	APU36
#define CS1M_APU_S2	APU37
#define CS1M_QMS_S2	QMS1
#define POK_APU_S2	APU46
#define POK_SPU_S2	SPU10
#define CS1M_POK_APU_S2	APU37
#define CS1O_APU_S2	APU38
#define CS1O_QMS_S2	QMS3
#define CS1O_SAL_APU_S2	APU38
#define SAL_APU_S2	APU38
#define CS2P_APU_S2	APU39
#define CS2P_QMS_S2	QMS1
#define SBL_APU_S2	APU39
#define CS2P_SBL_APU_S2	APU39
#define CS2M_APU_S2	APU41
#define CS2M_QMS_S2	QMS1
#define SCL_APU_S2	APU41
#define CS2M_SCL_APU_S2	APU41
#define CS2O_APU_S2	APU42
#define CS2O_QMS_S2	QMS3
#define CS3P_APU_S2	APU43
#define CS3P_QMS_S2	QMS1
#define CS3M_APU_S2	APU44
#define CS3M_QMS_S2	QMS1
#define CS3O_APU_S2	APU45
#define CS3O_QMS_S2	QMS3
#define LSSC_APU_S2	APU26
#define GLC_APU_S2	APU33
#define CC_SPU_S2	SPU11
#define SC_APU_S2	APU45
#define GHC_APU_S2	APU32
#define LSSB_APU_S2	APU25
#define GLB_APU_S2	APU31
#define CB_SPU_S2	SPU10
#define SB_APU_S2	APU41
#define GHB_APU_S2	APU30
#define LSSA_APU_S2	APU24
#define GLA_APU_S2	APU29
#define CA_SPU_S2	SPU9
#define SA_APU_S2	APU27
#define PAD_APU_S2	APU43
#define PGND_APU_S2	APU43
#define KGND_APU_S2	APU43
#define C0_VBBCAPTODISCHARGE_OR_VBB_USRBIT_S2	USRBIT0
#define C1_VREGCPCAPTODISCHARGE_OR_VREGCP_USRBIT_S2	USRBIT1
#define C2_VCPCPCAPTODISCHARGE_OR_VCPCP_USRBIT_S2	USRBIT2
#define C3_EPADTOGND_OR_APU_USRBIT_S2	USRBIT3
#define C4_APUREFTOGND_OR_MPU_USRBIT_S2	USRBIT4
#define C5_MTXDISC_OR_MPU_HCM_USRBIT_S2	USRBIT5
#define C6_DPINTOGXYDIV_OR_DIRECT_USRBIT_S2	USRBIT6
#define C7_DPINMUXTOSDO_GHB_OR_GHA_GHC_USRBIT_S2	USRBIT7
#define C8_DPINMUXTOSDO_GHA_OR_GHB_GHC_USRBIT_S2	USRBIT8
#define C9_DPINMUXTOGLB_OR_GLA_GLC_USRBIT_S2	USRBIT9
#define C10_DPINMUXTOGLA_OR_GLB_GLC_USRBIT_S2	USRBIT10
#define C11_APUTOLSSX_OR_SPI_IN_USRBIT_S2	USRBIT11
#define C12_DIAGTOAPU_OR_DPIN_USRBIT_S2	USRBIT12
#define C13_APUDISC_OR_DIAG_USRBIT_S2	USRBIT13
#define C14_APUTOEPAD_OR_SDO_USRBIT_S2	USRBIT14
#define C15_SDOBUFFINTOSDO_OR_DPIN_USRBIT_S2	USRBIT15
#define C16_SDOTODPIN_OR_BUFFER_USRBIT_S2	USRBIT16
#define C17_SDOTOQMS_OR_BUFFER_USRBIT_S2	USRBIT17
#define C18_DPINDISC_OR_HX_LX_USRBIT_S2	USRBIT18
#define C18_DPINDISC_OR_ENABLE_USRBIT_S2	USRBIT18
#define C19_APUTOSA_OR_ENABLE_USRBIT_S2	USRBIT19
#define C19_APUTOGHA_OR_HA_USRBIT_S2	USRBIT19
#define C19_APUTOGLA_OR_LA_USRBIT_S2	USRBIT19
#define C19_APUTOGHB_OR_HB_USRBIT_S2	USRBIT19
#define C20_APUTOGLB_OR_LB_USRBIT_S2	USRBIT20
#define C20_APUTOGHC_TO_HC_USRBIT_S2	USRBIT20
#define C20_APUTOGLC_OR_LC_USRBIT_S2	USRBIT20
#define C21_GHXTOAPU_HCM_OR_DPIN_USRBIT_S2	USRBIT21
#define C22_GLXTOAPU_HCM_OR_DPIN_USRBIT_S2	USRBIT22
#define C23_HCMTOCX_OR_SX_USRBIT_S2	USRBIT23
#define C24_APUDISC_OR_SX_USRBIT_S2	USRBIT24
#define C25_SPUDISC_OR_VBRG_SX_USRBIT_S2	USRBIT25
#define C26_SPUTOVBRG_OR_SX_USRBIT_S2	USRBIT26
#define C27_SPUDISC_OR_CX_SX_USRBIT_S2	USRBIT27
#define C28_SPUTOCX_OR_SX_USRBIT_S2	USRBIT28
#define C29_QMSTOMUX_OR_CS3_USRBIT_S2	USRBIT29
#define C30_QMSTOMUX_OR_CS2_USRBIT_S2	USRBIT30
#define C31_QMSTOMUX_OR_CS1_USRBIT_S2	USRBIT31
#define C32_QMSTOMUX_OR_MTX_USRBIT_S2	USRBIT32
#define C33_QMSTOMUX_OR_CS2O_CS3O_USRBIT_S2	USRBIT33
#define C34_QMSDISC_OR_SDO_USRBIT_S2	USRBIT34
#define C35_QMSDISC_CS2_OR_CS1_CS3_USRBIT_S2	USRBIT35
#define C36_APUTO_CSXP_OR_CP4_CP1_TSTPNT_USRBIT_S2	USRBIT36
#define C37_CSXPTOAPU_OR_DIV_USRBIT_S2	USRBIT37
#define C38_CSXP_CSXM_DISC_OR_COMMON_USRBIT_S2	USRBIT38
#define C39_CSXDISC_OR_SNUBBER_USRBIT_S2	USRBIT39
#define C40_APUTOCSXM_OR_CP3_SB_CP5_USRBIT_S2	USRBIT40
#define C41_APUTOCSXO_OR_CP2_CP6_SC_USRBIT_S2	USRBIT41
#define C42_CSXOTOQMS_OR_BUFFER_USRBIT_S2	USRBIT42
#define C43_CSXPMUXTOBUFFER_OR_DIV_USRBIT_S2	USRBIT43
#define C44_CSBUFFERTOCS1_OR_CS2_CS3_USRBIT_S2	USRBIT44
#define C45_CSBUFFERTOCS2_OR_CS1_CS3_USRBIT_S2	USRBIT45
#define C46_DPINTOTPROP_CS1O_OR_CS2O_CS3O_USRBIT_S2	USRBIT46
#define C47_DPINTOTPROP_CS2O_OR_CS1O_CS3O_USRBIT_S2	USRBIT47
#define C48_SDODISC_OR_QMS_USRBIT_S2	USRBIT48
#define C49_VBRGTOVBB_OR_DISC_USRBIT_S2	USRBIT49
#define C50_PROBEA_USRBIT_S2	USRBIT50
#define C51_PROBEB_USRBIT_S2	USRBIT51
#define C52_PROBEC_USRBIT_S2	USRBIT52
#define C56_CAPDISC_OR_GHX_USRBIT_S2	USRBIT56
#define C57_GNDDISC_OR_SX_USRBIT_S2	USRBIT57
#define C58_CAPDISC_OR_GLX_USRBIT_S2	USRBIT58
#define C59_GNDDISC_OR_LSSX_USRBIT_S2	USRBIT59
#define C60_GNDDISC_OR_CSXM_USRBIT_S2	USRBIT60
#define C63_GPMDISABLE_ENABLE_USRBIT_S2	USRBIT63
#define MPU_MPU_S2	MPU89
#define SPU_A_SPU_S2	SPU8
#define SPU_B_SPU_S2	SPU9
#define SPU_C_SPU_S2	SPU10
#define SPU_D_SPU_S2	SPU11
#define SPUA_H_MATIN_S2	MATIN4
#define SPUA_L_MATIN_S2	MATIN5
#define SPUC_H_MATIN_S2	MATIN6
#define SPUC_L_MATIN_S2	MATIN7
#define VBB_MTX_MAT_S2	MAT4
#define VBRG_MTX_MAT_S2	MAT4
#define VCP_MTX_MAT_S2	MAT5
#define MPUH_QMS_MTX_MAT_S2	MAT6
#define MPUL_QMS_MTX_MAT_S2	MAT7
#define MPUH_0_HCM_S2	HCM0
#define MPUX_1_HCM_S2	HCM1
#define MPUH_2_HCM_S2	HCM2
#define MPUX_3_HCM_S2	HCM3
#define GPK21_QMS0L_GND_QMS0LDIF_GPK_S2	GPK21
#define GPK27_QMS1L_GND_QMS1LDIF_GPK_S2	GPK27
#define GPK22_SPUAL_GND_SPUALDIF_GPK_S2	GPK22
#define GPK28_SPUAL_GND_SPUALDIF_GPK_S2	GPK28
#define GPK23_SPUBL_GND_SPUBDIF_GPK_S2	GPK23
#define GPK29_SPUBL_GND_SPUBDIF_GPK_S2	GPK29
#define GPK25_SPUCL_GND_SPUCLDIF_GPK_S2	GPK25
#define GPK31_SPUCL_GND_SPUCLDIF_GPK_S2	GPK31
#define GPK24_QMS2L_GND_QMS2LDIF_GPK_S2	GPK24
#define GPK30_QMS3L_GND_QMS3LDIF_GPK_S2	GPK30
#define GPK26_SPUDL_GND_SPUDLDIF_GPK_S2	GPK26
#define GPK32_SPUDL_GND_SPUDLDIF_GPK_S2	GPK32
#define GPM1_QMS0_DISC_UP1_GPM_S2	GPM1
#define GPM17_QMS1_DISC_UP5_GPM_S2	GPM17
#define GPM2_APU10_DISC_UP1_GPM_S2	GPM2
#define GPM18_APU34_DISC_UP5_GPM_S2	GPM18
#define GPM3_SPUA_DISC_UP1_GPM_S2	GPM3
#define GPM19_SPUA_DISC_UP5_GPM_S2	GPM19
#define GPM4_QMS0_DISC_UP2_GPM_S2	GPM4
#define GPM20_QMS1_DISC_UP2_GPM_S2	GPM20
#define GPM5_APU11_DISC_UP2_GPM_S2	GPM5
#define GPM21_APU35_DISC_UP6_GPM_S2	GPM21
#define GPM6_SPUB_DISC_UP2_GPM_S2	GPM6
#define GPM22_SPUB_DISC_UP6_GPM_S2	GPM22
#define GPM7_HCM12_HCM13_MPU88H_OR_MPU88L_GPM_S2	GPM7
#define GPM15_HCM0_HCM1_MPU89H_OR_MPU89L_GPM_S2	GPM15
#define GPM8_HCM14_HCM15_MPU88H_OR_MPU88L_GPM_S2	GPM8
#define GPM16_HCM2_HCM3_MPU89H_OR_MPU89L_GPM_S2	GPM16
#define GPM9_QMS2_DISC_UP3_GPM_S2	GPM9
#define GPM25_QMS3_DISC_UP7_GPM_S2	GPM25
#define GPM10_APU22_DISC_UP3_GPM_S2	GPM10
#define GPM26_APU46_DISC_UP7_GPM_S2	GPM26
#define GPM11_SPUC_DISC_UP3_GPM_S2	GPM11
#define GPM27_SPUC_DISC_UP7_GPM_S2	GPM27
#define GPM12_QMS2_DISC_UP4_GPM_S2	GPM12
#define GPM28_QMS3_DISC_UP8_GPM_S2	GPM28
#define GPM13_APU23_DISC_UP4_GPM_S2	GPM13
#define GPM29_APU47_DISC_UP8_GPM_S2	GPM29
#define GPM14_SPUD_DISC_UP4_GPM_S2	GPM14
#define GPM30_SPUD_DISC_UP8_GPM_S2	GPM30
#define GPM31_MPU88AL_PGND_MPU88ALDIF_GPM_S2	GPM31
#define GPM32_MPU89BL_PGND_MPU89BLDIF_GPM_S2	GPM32
#define QMSA_QMS_S2	QMS1
#define QMSB_QMS_S2	QMS3
#define DIG_QTMU_DIGQTMU_S2	DIGQTMU1
//}}AFX_DEFINE_ACE_GROUP

//{{AFX_DEFINE_ACE_GROUP(Site 3 defines)
#define GHA_APU_S3	APU52
#define VREG_APU_S3	APU71
#define VREG_SPU_S3	SPU31
#define CP4_APU_S3	APU60
#define CP3_APU_S3	APU61
#define CP2_APU_S3	APU62
#define CP1_APU_S3	APU63
#define VBB_APU_S3	APU59
#define VBB_SPU_S3	SPU27
#define VBB_MPU_S3	MPU90
#define VBRG_SPU_S3	SPU30
#define CP5_APU_S3	APU68
#define CP6_APU_S3	APU66
#define VCP_SPU_S3	SPU26
#define VCP_MPU_S3	MPU90
#define DIAG_APU_S3	APU59
#define ENABLE_APU_S3	APU51
#define HA_APU_S3	APU52
#define LA_APU_S3	APU53
#define HB_APU_S3	APU54
#define LB_APU_S3	APU55
#define HC_APU_S3	APU56
#define LC_APU_S3	APU57
#define STRN_APU_S3	APU48
#define SCK_APU_S3	APU49
#define SDI_APU_S3	APU50
#define SDO_APU_S3	APU67
#define SDO_QMS_S3	QMS4
#define VIO_APU_S3	APU70
#define VIO_SPU_S3	SPU30
#define NC_APU_S3	APU66
#define OOR_APU_S3	APU58
#define OOR_SPU_S3	SPU26
#define ENABLE_PAD_SPU_S3	SPU26
#define OOR_ENABLE_APU_S3	APU58
#define CS1P_APU_S3	APU60
#define CS1P_QMS_S3	QMS4
#define RESETN_APU_S3	APU58
#define CS1P_RESET_APU_S3	APU60
#define CS1M_APU_S3	APU61
#define CS1M_QMS_S3	QMS4
#define POK_APU_S3	APU70
#define POK_SPU_S3	SPU30
#define CS1M_POK_APU_S3	APU61
#define CS1O_APU_S3	APU62
#define CS1O_QMS_S3	QMS6
#define CS1O_SAL_APU_S3	APU62
#define SAL_APU_S3	APU62
#define CS2P_APU_S3	APU63
#define CS2P_QMS_S3	QMS4
#define SBL_APU_S3	APU63
#define CS2P_SBL_APU_S3	APU63
#define CS2M_APU_S3	APU65
#define CS2M_QMS_S3	QMS4
#define SCL_APU_S3	APU65
#define CS2M_SCL_APU_S3	APU65
#define CS2O_APU_S3	APU66
#define CS2O_QMS_S3	QMS6
#define CS3P_APU_S3	APU67
#define CS3P_QMS_S3	QMS4
#define CS3M_APU_S3	APU68
#define CS3M_QMS_S3	QMS4
#define CS3O_APU_S3	APU69
#define CS3O_QMS_S3	QMS6
#define LSSC_APU_S3	APU50
#define GLC_APU_S3	APU57
#define CC_SPU_S3	SPU31
#define SC_APU_S3	APU69
#define GHC_APU_S3	APU56
#define LSSB_APU_S3	APU49
#define GLB_APU_S3	APU55
#define CB_SPU_S3	SPU30
#define SB_APU_S3	APU65
#define GHB_APU_S3	APU54
#define LSSA_APU_S3	APU48
#define GLA_APU_S3	APU53
#define CA_SPU_S3	SPU27
#define SA_APU_S3	APU51
#define PAD_APU_S3	APU67
#define PGND_APU_S3	APU67
#define KGND_APU_S3	APU67
#define C0_VBBCAPTODISCHARGE_OR_VBB_USRBIT_S3	USRBIT0
#define C1_VREGCPCAPTODISCHARGE_OR_VREGCP_USRBIT_S3	USRBIT1
#define C2_VCPCPCAPTODISCHARGE_OR_VCPCP_USRBIT_S3	USRBIT2
#define C3_EPADTOGND_OR_APU_USRBIT_S3	USRBIT3
#define C4_APUREFTOGND_OR_MPU_USRBIT_S3	USRBIT4
#define C5_MTXDISC_OR_MPU_HCM_USRBIT_S3	USRBIT5
#define C6_DPINTOGXYDIV_OR_DIRECT_USRBIT_S3	USRBIT6
#define C7_DPINMUXTOSDO_GHB_OR_GHA_GHC_USRBIT_S3	USRBIT7
#define C8_DPINMUXTOSDO_GHA_OR_GHB_GHC_USRBIT_S3	USRBIT8
#define C9_DPINMUXTOGLB_OR_GLA_GLC_USRBIT_S3	USRBIT9
#define C10_DPINMUXTOGLA_OR_GLB_GLC_USRBIT_S3	USRBIT10
#define C11_APUTOLSSX_OR_SPI_IN_USRBIT_S3	USRBIT11
#define C12_DIAGTOAPU_OR_DPIN_USRBIT_S3	USRBIT12
#define C13_APUDISC_OR_DIAG_USRBIT_S3	USRBIT13
#define C14_APUTOEPAD_OR_SDO_USRBIT_S3	USRBIT14
#define C15_SDOBUFFINTOSDO_OR_DPIN_USRBIT_S3	USRBIT15
#define C16_SDOTODPIN_OR_BUFFER_USRBIT_S3	USRBIT16
#define C17_SDOTOQMS_OR_BUFFER_USRBIT_S3	USRBIT17
#define C18_DPINDISC_OR_HX_LX_USRBIT_S3	USRBIT18
#define C18_DPINDISC_OR_ENABLE_USRBIT_S3	USRBIT18
#define C19_APUTOSA_OR_ENABLE_USRBIT_S3	USRBIT19
#define C19_APUTOGHA_OR_HA_USRBIT_S3	USRBIT19
#define C19_APUTOGLA_OR_LA_USRBIT_S3	USRBIT19
#define C19_APUTOGHB_OR_HB_USRBIT_S3	USRBIT19
#define C20_APUTOGLB_OR_LB_USRBIT_S3	USRBIT20
#define C20_APUTOGHC_TO_HC_USRBIT_S3	USRBIT20
#define C20_APUTOGLC_OR_LC_USRBIT_S3	USRBIT20
#define C21_GHXTOAPU_HCM_OR_DPIN_USRBIT_S3	USRBIT21
#define C22_GLXTOAPU_HCM_OR_DPIN_USRBIT_S3	USRBIT22
#define C23_HCMTOCX_OR_SX_USRBIT_S3	USRBIT23
#define C24_APUDISC_OR_SX_USRBIT_S3	USRBIT24
#define C25_SPUDISC_OR_VBRG_SX_USRBIT_S3	USRBIT25
#define C26_SPUTOVBRG_OR_SX_USRBIT_S3	USRBIT26
#define C27_SPUDISC_OR_CX_SX_USRBIT_S3	USRBIT27
#define C28_SPUTOCX_OR_SX_USRBIT_S3	USRBIT28
#define C29_QMSTOMUX_OR_CS3_USRBIT_S3	USRBIT29
#define C30_QMSTOMUX_OR_CS2_USRBIT_S3	USRBIT30
#define C31_QMSTOMUX_OR_CS1_USRBIT_S3	USRBIT31
#define C32_QMSTOMUX_OR_MTX_USRBIT_S3	USRBIT32
#define C33_QMSTOMUX_OR_CS2O_CS3O_USRBIT_S3	USRBIT33
#define C34_QMSDISC_OR_SDO_USRBIT_S3	USRBIT34
#define C35_QMSDISC_CS2_OR_CS1_CS3_USRBIT_S3	USRBIT35
#define C36_APUTO_CSXP_OR_CP4_CP1_TSTPNT_USRBIT_S3	USRBIT36
#define C37_CSXPTOAPU_OR_DIV_USRBIT_S3	USRBIT37
#define C38_CSXP_CSXM_DISC_OR_COMMON_USRBIT_S3	USRBIT38
#define C39_CSXDISC_OR_SNUBBER_USRBIT_S3	USRBIT39
#define C40_APUTOCSXM_OR_CP3_SB_CP5_USRBIT_S3	USRBIT40
#define C41_APUTOCSXO_OR_CP2_CP6_SC_USRBIT_S3	USRBIT41
#define C42_CSXOTOQMS_OR_BUFFER_USRBIT_S3	USRBIT42
#define C43_CSXPMUXTOBUFFER_OR_DIV_USRBIT_S3	USRBIT43
#define C44_CSBUFFERTOCS1_OR_CS2_CS3_USRBIT_S3	USRBIT44
#define C45_CSBUFFERTOCS2_OR_CS1_CS3_USRBIT_S3	USRBIT45
#define C46_DPINTOTPROP_CS1O_OR_CS2O_CS3O_USRBIT_S3	USRBIT46
#define C47_DPINTOTPROP_CS2O_OR_CS1O_CS3O_USRBIT_S3	USRBIT47
#define C48_SDODISC_OR_QMS_USRBIT_S3	USRBIT48
#define C49_VBRGTOVBB_OR_DISC_USRBIT_S3	USRBIT49
#define C50_PROBEA_USRBIT_S3	USRBIT50
#define C51_PROBEB_USRBIT_S3	USRBIT51
#define C52_PROBEC_USRBIT_S3	USRBIT52
#define C56_CAPDISC_OR_GHX_USRBIT_S3	USRBIT56
#define C57_GNDDISC_OR_SX_USRBIT_S3	USRBIT57
#define C58_CAPDISC_OR_GLX_USRBIT_S3	USRBIT58
#define C59_GNDDISC_OR_LSSX_USRBIT_S3	USRBIT59
#define C60_GNDDISC_OR_CSXM_USRBIT_S3	USRBIT60
#define C63_GPMDISABLE_ENABLE_USRBIT_S3	USRBIT63
#define MPU_MPU_S3	MPU90
#define SPU_A_SPU_S3	SPU26
#define SPU_B_SPU_S3	SPU27
#define SPU_C_SPU_S3	SPU30
#define SPU_D_SPU_S3	SPU31
#define SPUA_H_MATIN_S3	MATIN8
#define SPUA_L_MATIN_S3	MATIN9
#define SPUC_H_MATIN_S3	MATIN10
#define SPUC_L_MATIN_S3	MATIN11
#define VBB_MTX_MAT_S3	MAT8
#define VBRG_MTX_MAT_S3	MAT8
#define VCP_MTX_MAT_S3	MAT9
#define MPUH_QMS_MTX_MAT_S3	MAT10
#define MPUL_QMS_MTX_MAT_S3	MAT11
#define MPUH_0_HCM_S3	HCM4
#define MPUX_1_HCM_S3	HCM5
#define MPUH_2_HCM_S3	HCM6
#define MPUX_3_HCM_S3	HCM7
#define GPK21_QMS0L_GND_QMS0LDIF_GPK_S3	GPK21
#define GPK27_QMS1L_GND_QMS1LDIF_GPK_S3	GPK27
#define GPK22_SPUAL_GND_SPUALDIF_GPK_S3	GPK22
#define GPK28_SPUAL_GND_SPUALDIF_GPK_S3	GPK28
#define GPK23_SPUBL_GND_SPUBDIF_GPK_S3	GPK23
#define GPK29_SPUBL_GND_SPUBDIF_GPK_S3	GPK29
#define GPK25_SPUCL_GND_SPUCLDIF_GPK_S3	GPK25
#define GPK31_SPUCL_GND_SPUCLDIF_GPK_S3	GPK31
#define GPK24_QMS2L_GND_QMS2LDIF_GPK_S3	GPK24
#define GPK30_QMS3L_GND_QMS3LDIF_GPK_S3	GPK30
#define GPK26_SPUDL_GND_SPUDLDIF_GPK_S3	GPK26
#define GPK32_SPUDL_GND_SPUDLDIF_GPK_S3	GPK32
#define GPM1_QMS0_DISC_UP1_GPM_S3	GPM1
#define GPM17_QMS1_DISC_UP5_GPM_S3	GPM17
#define GPM2_APU10_DISC_UP1_GPM_S3	GPM2
#define GPM18_APU34_DISC_UP5_GPM_S3	GPM18
#define GPM3_SPUA_DISC_UP1_GPM_S3	GPM3
#define GPM19_SPUA_DISC_UP5_GPM_S3	GPM19
#define GPM4_QMS0_DISC_UP2_GPM_S3	GPM4
#define GPM20_QMS1_DISC_UP2_GPM_S3	GPM20
#define GPM5_APU11_DISC_UP2_GPM_S3	GPM5
#define GPM21_APU35_DISC_UP6_GPM_S3	GPM21
#define GPM6_SPUB_DISC_UP2_GPM_S3	GPM6
#define GPM22_SPUB_DISC_UP6_GPM_S3	GPM22
#define GPM7_HCM12_HCM13_MPU88H_OR_MPU88L_GPM_S3	GPM7
#define GPM15_HCM0_HCM1_MPU89H_OR_MPU89L_GPM_S3	GPM15
#define GPM8_HCM14_HCM15_MPU88H_OR_MPU88L_GPM_S3	GPM8
#define GPM16_HCM2_HCM3_MPU89H_OR_MPU89L_GPM_S3	GPM16
#define GPM9_QMS2_DISC_UP3_GPM_S3	GPM9
#define GPM25_QMS3_DISC_UP7_GPM_S3	GPM25
#define GPM10_APU22_DISC_UP3_GPM_S3	GPM10
#define GPM26_APU46_DISC_UP7_GPM_S3	GPM26
#define GPM11_SPUC_DISC_UP3_GPM_S3	GPM11
#define GPM27_SPUC_DISC_UP7_GPM_S3	GPM27
#define GPM12_QMS2_DISC_UP4_GPM_S3	GPM12
#define GPM28_QMS3_DISC_UP8_GPM_S3	GPM28
#define GPM13_APU23_DISC_UP4_GPM_S3	GPM13
#define GPM29_APU47_DISC_UP8_GPM_S3	GPM29
#define GPM14_SPUD_DISC_UP4_GPM_S3	GPM14
#define GPM30_SPUD_DISC_UP8_GPM_S3	GPM30
#define GPM31_MPU88AL_PGND_MPU88ALDIF_GPM_S3	GPM31
#define GPM32_MPU89BL_PGND_MPU89BLDIF_GPM_S3	GPM32
#define QMSA_QMS_S3	QMS4
#define QMSB_QMS_S3	QMS6
#define DIG_QTMU_DIGQTMU_S3	DIGQTMU2
//}}AFX_DEFINE_ACE_GROUP

//{{AFX_DEFINE_ACE_GROUP(Site 4 defines)
#define GHA_APU_S4	APU76
#define VREG_APU_S4	APU95
#define VREG_SPU_S4	SPU39
#define CP4_APU_S4	APU84
#define CP3_APU_S4	APU85
#define CP2_APU_S4	APU86
#define CP1_APU_S4	APU87
#define VBB_APU_S4	APU83
#define VBB_SPU_S4	SPU37
#define VBB_MPU_S4	MPU91
#define VBRG_SPU_S4	SPU38
#define CP5_APU_S4	APU92
#define CP6_APU_S4	APU90
#define VCP_SPU_S4	SPU36
#define VCP_MPU_S4	MPU91
#define DIAG_APU_S4	APU83
#define ENABLE_APU_S4	APU75
#define HA_APU_S4	APU76
#define LA_APU_S4	APU77
#define HB_APU_S4	APU78
#define LB_APU_S4	APU79
#define HC_APU_S4	APU80
#define LC_APU_S4	APU81
#define STRN_APU_S4	APU72
#define SCK_APU_S4	APU73
#define SDI_APU_S4	APU74
#define SDO_APU_S4	APU91
#define SDO_QMS_S4	QMS5
#define VIO_APU_S4	APU94
#define VIO_SPU_S4	SPU38
#define NC_APU_S4	APU90
#define OOR_APU_S4	APU82
#define OOR_SPU_S4	SPU36
#define ENABLE_PAD_SPU_S4	SPU36
#define OOR_ENABLE_APU_S4	APU82
#define CS1P_APU_S4	APU84
#define CS1P_QMS_S4	QMS5
#define RESETN_APU_S4	APU82
#define CS1P_RESET_APU_S4	APU84
#define CS1M_APU_S4	APU85
#define CS1M_QMS_S4	QMS5
#define POK_APU_S4	APU94
#define POK_SPU_S4	SPU38
#define CS1M_POK_APU_S4	APU85
#define CS1O_APU_S4	APU86
#define CS1O_QMS_S4	QMS7
#define CS1O_SAL_APU_S4	APU86
#define SAL_APU_S4	APU86
#define CS2P_APU_S4	APU87
#define CS2P_QMS_S4	QMS5
#define SBL_APU_S4	APU87
#define CS2P_SBL_APU_S4	APU87
#define CS2M_APU_S4	APU89
#define CS2M_QMS_S4	QMS5
#define SCL_APU_S4	APU89
#define CS2M_SCL_APU_S4	APU89
#define CS2O_APU_S4	APU90
#define CS2O_QMS_S4	QMS7
#define CS3P_APU_S4	APU91
#define CS3P_QMS_S4	QMS5
#define CS3M_APU_S4	APU92
#define CS3M_QMS_S4	QMS5
#define CS3O_APU_S4	APU93
#define CS3O_QMS_S4	QMS7
#define LSSC_APU_S4	APU74
#define GLC_APU_S4	APU81
#define CC_SPU_S4	SPU39
#define SC_APU_S4	APU93
#define GHC_APU_S4	APU80
#define LSSB_APU_S4	APU73
#define GLB_APU_S4	APU79
#define CB_SPU_S4	SPU38
#define SB_APU_S4	APU89
#define GHB_APU_S4	APU78
#define LSSA_APU_S4	APU72
#define GLA_APU_S4	APU77
#define CA_SPU_S4	SPU37
#define SA_APU_S4	APU75
#define PAD_APU_S4	APU91
#define PGND_APU_S4	APU91
#define KGND_APU_S4	APU91
#define C0_VBBCAPTODISCHARGE_OR_VBB_USRBIT_S4	USRBIT0
#define C1_VREGCPCAPTODISCHARGE_OR_VREGCP_USRBIT_S4	USRBIT1
#define C2_VCPCPCAPTODISCHARGE_OR_VCPCP_USRBIT_S4	USRBIT2
#define C3_EPADTOGND_OR_APU_USRBIT_S4	USRBIT3
#define C4_APUREFTOGND_OR_MPU_USRBIT_S4	USRBIT4
#define C5_MTXDISC_OR_MPU_HCM_USRBIT_S4	USRBIT5
#define C6_DPINTOGXYDIV_OR_DIRECT_USRBIT_S4	USRBIT6
#define C7_DPINMUXTOSDO_GHB_OR_GHA_GHC_USRBIT_S4	USRBIT7
#define C8_DPINMUXTOSDO_GHA_OR_GHB_GHC_USRBIT_S4	USRBIT8
#define C9_DPINMUXTOGLB_OR_GLA_GLC_USRBIT_S4	USRBIT9
#define C10_DPINMUXTOGLA_OR_GLB_GLC_USRBIT_S4	USRBIT10
#define C11_APUTOLSSX_OR_SPI_IN_USRBIT_S4	USRBIT11
#define C12_DIAGTOAPU_OR_DPIN_USRBIT_S4	USRBIT12
#define C13_APUDISC_OR_DIAG_USRBIT_S4	USRBIT13
#define C14_APUTOEPAD_OR_SDO_USRBIT_S4	USRBIT14
#define C15_SDOBUFFINTOSDO_OR_DPIN_USRBIT_S4	USRBIT15
#define C16_SDOTODPIN_OR_BUFFER_USRBIT_S4	USRBIT16
#define C17_SDOTOQMS_OR_BUFFER_USRBIT_S4	USRBIT17
#define C18_DPINDISC_OR_HX_LX_USRBIT_S4	USRBIT18
#define C18_DPINDISC_OR_ENABLE_USRBIT_S4	USRBIT18
#define C19_APUTOSA_OR_ENABLE_USRBIT_S4	USRBIT19
#define C19_APUTOGHA_OR_HA_USRBIT_S4	USRBIT19
#define C19_APUTOGLA_OR_LA_USRBIT_S4	USRBIT19
#define C19_APUTOGHB_OR_HB_USRBIT_S4	USRBIT19
#define C20_APUTOGLB_OR_LB_USRBIT_S4	USRBIT20
#define C20_APUTOGHC_TO_HC_USRBIT_S4	USRBIT20
#define C20_APUTOGLC_OR_LC_USRBIT_S4	USRBIT20
#define C21_GHXTOAPU_HCM_OR_DPIN_USRBIT_S4	USRBIT21
#define C22_GLXTOAPU_HCM_OR_DPIN_USRBIT_S4	USRBIT22
#define C23_HCMTOCX_OR_SX_USRBIT_S4	USRBIT23
#define C24_APUDISC_OR_SX_USRBIT_S4	USRBIT24
#define C25_SPUDISC_OR_VBRG_SX_USRBIT_S4	USRBIT25
#define C26_SPUTOVBRG_OR_SX_USRBIT_S4	USRBIT26
#define C27_SPUDISC_OR_CX_SX_USRBIT_S4	USRBIT27
#define C28_SPUTOCX_OR_SX_USRBIT_S4	USRBIT28
#define C29_QMSTOMUX_OR_CS3_USRBIT_S4	USRBIT29
#define C30_QMSTOMUX_OR_CS2_USRBIT_S4	USRBIT30
#define C31_QMSTOMUX_OR_CS1_USRBIT_S4	USRBIT31
#define C32_QMSTOMUX_OR_MTX_USRBIT_S4	USRBIT32
#define C33_QMSTOMUX_OR_CS2O_CS3O_USRBIT_S4	USRBIT33
#define C34_QMSDISC_OR_SDO_USRBIT_S4	USRBIT34
#define C35_QMSDISC_CS2_OR_CS1_CS3_USRBIT_S4	USRBIT35
#define C36_APUTO_CSXP_OR_CP4_CP1_TSTPNT_USRBIT_S4	USRBIT36
#define C37_CSXPTOAPU_OR_DIV_USRBIT_S4	USRBIT37
#define C38_CSXP_CSXM_DISC_OR_COMMON_USRBIT_S4	USRBIT38
#define C39_CSXDISC_OR_SNUBBER_USRBIT_S4	USRBIT39
#define C40_APUTOCSXM_OR_CP3_SB_CP5_USRBIT_S4	USRBIT40
#define C41_APUTOCSXO_OR_CP2_CP6_SC_USRBIT_S4	USRBIT41
#define C42_CSXOTOQMS_OR_BUFFER_USRBIT_S4	USRBIT42
#define C43_CSXPMUXTOBUFFER_OR_DIV_USRBIT_S4	USRBIT43
#define C44_CSBUFFERTOCS1_OR_CS2_CS3_USRBIT_S4	USRBIT44
#define C45_CSBUFFERTOCS2_OR_CS1_CS3_USRBIT_S4	USRBIT45
#define C46_DPINTOTPROP_CS1O_OR_CS2O_CS3O_USRBIT_S4	USRBIT46
#define C47_DPINTOTPROP_CS2O_OR_CS1O_CS3O_USRBIT_S4	USRBIT47
#define C48_SDODISC_OR_QMS_USRBIT_S4	USRBIT48
#define C49_VBRGTOVBB_OR_DISC_USRBIT_S4	USRBIT49
#define C50_PROBEA_USRBIT_S4	USRBIT50
#define C51_PROBEB_USRBIT_S4	USRBIT51
#define C52_PROBEC_USRBIT_S4	USRBIT52
#define C56_CAPDISC_OR_GHX_USRBIT_S4	USRBIT56
#define C57_GNDDISC_OR_SX_USRBIT_S4	USRBIT57
#define C58_CAPDISC_OR_GLX_USRBIT_S4	USRBIT58
#define C59_GNDDISC_OR_LSSX_USRBIT_S4	USRBIT59
#define C60_GNDDISC_OR_CSXM_USRBIT_S4	USRBIT60
#define C63_GPMDISABLE_ENABLE_USRBIT_S4	USRBIT63
#define MPU_MPU_S4	MPU91
#define SPU_A_SPU_S4	SPU36
#define SPU_B_SPU_S4	SPU37
#define SPU_C_SPU_S4	SPU38
#define SPU_D_SPU_S4	SPU39
#define SPUA_H_MATIN_S4	MATIN12
#define SPUA_L_MATIN_S4	MATIN13
#define SPUC_H_MATIN_S4	MATIN14
#define SPUC_L_MATIN_S4	MATIN15
#define VBB_MTX_MAT_S4	MAT12
#define VBRG_MTX_MAT_S4	MAT12
#define VCP_MTX_MAT_S4	MAT13
#define MPUH_QMS_MTX_MAT_S4	MAT14
#define MPUL_QMS_MTX_MAT_S4	MAT15
#define MPUH_0_HCM_S4	HCM8
#define MPUX_1_HCM_S4	HCM9
#define MPUH_2_HCM_S4	HCM10
#define MPUX_3_HCM_S4	HCM11
#define GPK21_QMS0L_GND_QMS0LDIF_GPK_S4	GPK21
#define GPK27_QMS1L_GND_QMS1LDIF_GPK_S4	GPK27
#define GPK22_SPUAL_GND_SPUALDIF_GPK_S4	GPK22
#define GPK28_SPUAL_GND_SPUALDIF_GPK_S4	GPK28
#define GPK23_SPUBL_GND_SPUBDIF_GPK_S4	GPK23
#define GPK29_SPUBL_GND_SPUBDIF_GPK_S4	GPK29
#define GPK25_SPUCL_GND_SPUCLDIF_GPK_S4	GPK25
#define GPK31_SPUCL_GND_SPUCLDIF_GPK_S4	GPK31
#define GPK24_QMS2L_GND_QMS2LDIF_GPK_S4	GPK24
#define GPK30_QMS3L_GND_QMS3LDIF_GPK_S4	GPK30
#define GPK26_SPUDL_GND_SPUDLDIF_GPK_S4	GPK26
#define GPK32_SPUDL_GND_SPUDLDIF_GPK_S4	GPK32
#define GPM1_QMS0_DISC_UP1_GPM_S4	GPM1
#define GPM17_QMS1_DISC_UP5_GPM_S4	GPM17
#define GPM2_APU10_DISC_UP1_GPM_S4	GPM2
#define GPM18_APU34_DISC_UP5_GPM_S4	GPM18
#define GPM3_SPUA_DISC_UP1_GPM_S4	GPM3
#define GPM19_SPUA_DISC_UP5_GPM_S4	GPM19
#define GPM4_QMS0_DISC_UP2_GPM_S4	GPM4
#define GPM20_QMS1_DISC_UP2_GPM_S4	GPM20
#define GPM5_APU11_DISC_UP2_GPM_S4	GPM5
#define GPM21_APU35_DISC_UP6_GPM_S4	GPM21
#define GPM6_SPUB_DISC_UP2_GPM_S4	GPM6
#define GPM22_SPUB_DISC_UP6_GPM_S4	GPM22
#define GPM7_HCM12_HCM13_MPU88H_OR_MPU88L_GPM_S4	GPM7
#define GPM15_HCM0_HCM1_MPU89H_OR_MPU89L_GPM_S4	GPM15
#define GPM8_HCM14_HCM15_MPU88H_OR_MPU88L_GPM_S4	GPM8
#define GPM16_HCM2_HCM3_MPU89H_OR_MPU89L_GPM_S4	GPM16
#define GPM9_QMS2_DISC_UP3_GPM_S4	GPM9
#define GPM25_QMS3_DISC_UP7_GPM_S4	GPM25
#define GPM10_APU22_DISC_UP3_GPM_S4	GPM10
#define GPM26_APU46_DISC_UP7_GPM_S4	GPM26
#define GPM11_SPUC_DISC_UP3_GPM_S4	GPM11
#define GPM27_SPUC_DISC_UP7_GPM_S4	GPM27
#define GPM12_QMS2_DISC_UP4_GPM_S4	GPM12
#define GPM28_QMS3_DISC_UP8_GPM_S4	GPM28
#define GPM13_APU23_DISC_UP4_GPM_S4	GPM13
#define GPM29_APU47_DISC_UP8_GPM_S4	GPM29
#define GPM14_SPUD_DISC_UP4_GPM_S4	GPM14
#define GPM30_SPUD_DISC_UP8_GPM_S4	GPM30
#define GPM31_MPU88AL_PGND_MPU88ALDIF_GPM_S4	GPM31
#define GPM32_MPU89BL_PGND_MPU89BLDIF_GPM_S4	GPM32
#define QMSA_QMS_S4	QMS5
#define QMSB_QMS_S4	QMS7
#define DIG_QTMU_DIGQTMU_S4	DIGQTMU3
//}}AFX_DEFINE_ACE_GROUP

//{{AFX_DEFINE_ACE_GROUP(Bootstrap)
#define CA_SPU_GP	278
#define CB_SPU_GP	277
#define CC_SPU_GP	276
//}}AFX_DEFINE_ACE_GROUP

//{{AFX_DEFINE_ACE_GROUP(CBits)
#define C0_VBBCAPTODISCHARGE_OR_VBB_GP	0
#define C1_VREGCPCAPTODISCHARGE_OR_VREGCP_GP	1
#define C2_VCPCPCAPTODISCHARGE_OR_VCPCP_GP	2
#define C3_EPADTOGND_OR_APU_GP	3
#define C4_APUREFTOGND_OR_MPU_GP	4
#define C5_MTXDISC_OR_MPU_HCM_GP	5
#define C6_DPINTOGXYDIV_OR_DIRECT_GP	6
#define C7_DPINMUXTOSDO_GHB_OR_GHA_GHC_GP	7
#define C8_DPINMUXTOSDO_GHA_OR_GHB_GHC_GP	8
#define C9_DPINMUXTOGLB_OR_GLA_GLC_GP	9
#define C10_DPINMUXTOGLA_OR_GLB_GLC_GP	10
#define C11_APUTOLSSX_OR_SPI_IN_GP	11
#define C12_DIAGTOAPU_OR_DPIN_GP	12
#define C13_APUDISC_OR_DIAG_GP	13
#define C14_APUTOEPAD_OR_SDO_GP	14
#define C15_SDOBUFFINTOSDO_OR_DPIN_GP	15
#define C16_SDOTODPIN_OR_BUFFER_GP	16
#define C17_SDOTOQMS_OR_BUFFER_GP	17
#define C18_DPINDISC_OR_HX_LX_GP	18
#define C18_DPINDISC_OR_ENABLE_GP	18
#define C19_APUTOSA_OR_ENABLE_GP	19
#define C19_APUTOGHA_OR_HA_GP	19
#define C19_APUTOGLA_OR_LA_GP	19
#define C19_APUTOGHB_OR_HB_GP	19
#define C20_APUTOGLB_OR_LB_GP	20
#define C20_APUTOGHC_TO_HC_GP	20
#define C20_APUTOGLC_OR_LC_GP	20
#define C21_GHXTOAPU_HCM_OR_DPIN_GP	21
#define C22_GLXTOAPU_HCM_OR_DPIN_GP	22
#define C23_HCMTOCX_OR_SX_GP	23
#define C24_APUDISC_OR_SX_GP	24
#define C25_SPUDISC_OR_VBRG_SX_GP	25
#define C26_SPUTOVBRG_OR_SX_GP	26
#define C27_SPUDISC_OR_CX_SX_GP	27
#define C28_SPUTOCX_OR_SX_GP	28
#define C29_QMSTOMUX_OR_CS3_GP	29
#define C30_QMSTOMUX_OR_CS2_GP	30
#define C31_QMSTOMUX_OR_CS1_GP	31
#define C32_QMSTOMUX_OR_MTX_GP	32
#define C33_QMSTOMUX_OR_CS2O_CS3O_GP	33
#define C34_QMSDISC_OR_SDO_GP	34
#define C35_QMSDISC_CS2_OR_CS1_CS3_GP	35
#define C36_APUTO_CSXP_OR_CP4_CP1_TSTPNT_GP	36
#define C37_CSXPTOAPU_OR_DIV_GP	37
#define C38_CSXP_CSXM_DISC_OR_COMMON_GP	38
#define C39_CSXDISC_OR_SNUBBER_GP	39
#define C40_APUTOCSXM_OR_CP3_SB_CP5_GP	40
#define C41_APUTOCSXO_OR_CP2_CP6_SC_GP	41
#define C42_CSXOTOQMS_OR_BUFFER_GP	42
#define C43_CSXPMUXTOBUFFER_OR_DIV_GP	43
#define C44_CSBUFFERTOCS1_OR_CS2_CS3_GP	44
#define C45_CSBUFFERTOCS2_OR_CS1_CS3_GP	45
#define C46_DPINTOTPROP_CS1O_OR_CS2O_CS3O_GP	46
#define C47_DPINTOTPROP_CS2O_OR_CS1O_CS3O_GP	47
#define C48_SDODISC_OR_QMS_GP	48
#define C49_VBRGTOVBB_OR_DISC_GP	49
#define C50_PROBEA_GP	50
#define C51_PROBEB_GP	51
#define C52_PROBEC_GP	52
#define C56_CAPDISC_OR_GHX_GP	56
#define C57_GNDDISC_OR_SX_GP	57
#define C58_CAPDISC_OR_GLX_GP	58
#define C59_GNDDISC_OR_LSSX_GP	59
#define C60_GNDDISC_OR_CSXM_GP	60
#define C63_GPMDISABLE_ENABLE_GP	63
//}}AFX_DEFINE_ACE_GROUP

//{{AFX_DEFINE_ACE_GROUP(ChargePump)
#define CP1_APU_GP	1029
#define CP2_APU_GP	1028
#define CP3_APU_GP	1027
#define CP4_APU_GP	1026
#define CP5_APU_GP	1031
#define CP6_APU_GP	1032
//}}AFX_DEFINE_ACE_GROUP

//{{AFX_DEFINE_ACE_GROUP(CurrentSense)
#define CS1M_APU_GP	1052
#define CS1M_QMS_GP	267
#define CS1O_APU_GP	1055
#define CS1O_QMS_GP	269
#define CS1P_APU_GP	1049
#define CS1P_QMS_GP	266
#define CS2M_APU_GP	1061
#define CS2M_QMS_GP	271
#define CS2O_APU_GP	1064
#define CS2O_QMS_GP	272
#define CS2P_APU_GP	1058
#define CS2P_QMS_GP	270
#define CS3M_APU_GP	1066
#define CS3M_QMS_GP	274
#define CS3O_APU_GP	1067
#define CS3O_QMS_GP	275
#define CS3P_APU_GP	1065
#define CS3P_QMS_GP	273
//}}AFX_DEFINE_ACE_GROUP

//{{AFX_DEFINE_ACE_GROUP(DIAG)
#define DIAG_APU_GP	1033
//}}AFX_DEFINE_ACE_GROUP

//{{AFX_DEFINE_ACE_GROUP(DIGQTMU)
#define DIG_QTMU_DIGQTMU_GP	295
//}}AFX_DEFINE_ACE_GROUP

//{{AFX_DEFINE_ACE_GROUP(DriveIn)
#define CS1M_POK_APU_GP	1054
#define CS1P_RESET_APU_GP	1051
#define ENABLE_APU_GP	1034
#define ENABLE_PAD_SPU_GP	265
#define HA_APU_GP	1035
#define HB_APU_GP	1037
#define HC_APU_GP	1039
#define LA_APU_GP	1036
#define LB_APU_GP	1038
#define LC_APU_GP	1040
#define POK_APU_GP	1053
#define POK_SPU_GP	268
#define RESETN_APU_GP	1050
//}}AFX_DEFINE_ACE_GROUP

//{{AFX_DEFINE_ACE_GROUP(DriveOut)
#define GHA_APU_GP	1024
#define GHB_APU_GP	1075
#define GHC_APU_GP	1071
#define GLA_APU_GP	1077
#define GLB_APU_GP	1073
#define GLC_APU_GP	1069
#define LSSA_APU_GP	1076
#define LSSB_APU_GP	1072
#define LSSC_APU_GP	1068
#define OOR_ENABLE_APU_GP	1048
#define SA_APU_GP	1078
#define SB_APU_GP	1074
#define SC_APU_GP	1070
//}}AFX_DEFINE_ACE_GROUP

//{{AFX_DEFINE_ACE_GROUP(EPAD)
#define NC_APU_GP	1046
#define PAD_APU_GP	1079
//}}AFX_DEFINE_ACE_GROUP

//{{AFX_DEFINE_ACE_GROUP(GPKRelays)
#define GPK21_QMS0L_GND_QMS0LDIF_GP	21
#define GPK22_SPUAL_GND_SPUALDIF_GP	22
#define GPK23_SPUBL_GND_SPUBDIF_GP	23
#define GPK24_QMS2L_GND_QMS2LDIF_GP	24
#define GPK25_SPUCL_GND_SPUCLDIF_GP	25
#define GPK26_SPUDL_GND_SPUDLDIF_GP	26
#define GPK27_QMS1L_GND_QMS1LDIF_GP	27
#define GPK28_SPUAL_GND_SPUALDIF_GP	28
#define GPK29_SPUBL_GND_SPUBDIF_GP	29
#define GPK30_QMS3L_GND_QMS3LDIF_GP	30
#define GPK31_SPUCL_GND_SPUCLDIF_GP	31
#define GPK32_SPUDL_GND_SPUDLDIF_GP	32
//}}AFX_DEFINE_ACE_GROUP

//{{AFX_DEFINE_ACE_GROUP(GPMRelays)
#define GPM1_QMS0_DISC_UP1_GP	1
#define GPM2_APU10_DISC_UP1_GP	2
#define GPM3_SPUA_DISC_UP1_GP	3
#define GPM4_QMS0_DISC_UP2_GP	4
#define GPM5_APU11_DISC_UP2_GP	5
#define GPM6_SPUB_DISC_UP2_GP	6
#define GPM7_HCM12_HCM13_MPU88H_OR_MPU88L_GP	7
#define GPM8_HCM14_HCM15_MPU88H_OR_MPU88L_GP	8
#define GPM9_QMS2_DISC_UP3_GP	9
#define GPM10_APU22_DISC_UP3_GP	10
#define GPM11_SPUC_DISC_UP3_GP	11
#define GPM12_QMS2_DISC_UP4_GP	12
#define GPM13_APU23_DISC_UP4_GP	13
#define GPM14_SPUD_DISC_UP4_GP	14
#define GPM15_HCM0_HCM1_MPU89H_OR_MPU89L_GP	15
#define GPM16_HCM2_HCM3_MPU89H_OR_MPU89L_GP	16
#define GPM17_QMS1_DISC_UP5_GP	17
#define GPM18_APU34_DISC_UP5_GP	18
#define GPM19_SPUA_DISC_UP5_GP	19
#define GPM20_QMS1_DISC_UP2_GP	20
#define GPM21_APU35_DISC_UP6_GP	21
#define GPM22_SPUB_DISC_UP6_GP	22
#define GPM25_QMS3_DISC_UP7_GP	25
#define GPM26_APU46_DISC_UP7_GP	26
#define GPM27_SPUC_DISC_UP7_GP	27
#define GPM28_QMS3_DISC_UP8_GP	28
#define GPM29_APU47_DISC_UP8_GP	29
#define GPM30_SPUD_DISC_UP8_GP	30
#define GPM31_MPU88AL_PGND_MPU88ALDIF_GP	31
#define GPM32_MPU89BL_PGND_MPU89BLDIF_GP	32
//}}AFX_DEFINE_ACE_GROUP

//{{AFX_DEFINE_ACE_GROUP(Ground)
#define KGND_APU_GP	1081
#define PGND_APU_GP	1080
//}}AFX_DEFINE_ACE_GROUP

//{{AFX_DEFINE_ACE_GROUP(HCMux)
#define MPUH_0_HCM_GP	1082
#define MPUH_2_HCM_GP	1084
#define MPUX_1_HCM_GP	1083
#define MPUX_3_HCM_GP	1085
//}}AFX_DEFINE_ACE_GROUP

//{{AFX_DEFINE_ACE_GROUP(Matrix)
#define MPUH_QMS_MTX_MAT_GP	291
#define MPUL_QMS_MTX_MAT_GP	292
#define SPUA_H_MATIN_GP	284
#define SPUA_L_MATIN_GP	285
#define SPUC_H_MATIN_GP	286
#define SPUC_L_MATIN_GP	287
#define VBB_MTX_MAT_GP	288
#define VBRG_MTX_MAT_GP	289
#define VCP_MTX_MAT_GP	290
//}}AFX_DEFINE_ACE_GROUP

//{{AFX_DEFINE_ACE_GROUP(Meters)
#define QMSA_QMS_GP	293
#define QMSB_QMS_GP	294
//}}AFX_DEFINE_ACE_GROUP

//{{AFX_DEFINE_ACE_GROUP(PhaseLogic)
#define CS1O_SAL_APU_GP	1056
#define CS2M_SCL_APU_GP	1063
#define CS2P_SBL_APU_GP	1060
#define SAL_APU_GP	1057
#define SBL_APU_GP	1059
#define SCL_APU_GP	1062
//}}AFX_DEFINE_ACE_GROUP

//{{AFX_DEFINE_ACE_GROUP(Power)
#define OOR_APU_GP	1047
#define OOR_SPU_GP	264
#define VBB_APU_GP	1030
#define VBB_MPU_GP	258
#define VBB_SPU_GP	257
#define VBRG_SPU_GP	259
#define VCP_MPU_GP	261
#define VCP_SPU_GP	260
#define VIO_APU_GP	1045
#define VIO_SPU_GP	263
#define VREG_APU_GP	1025
#define VREG_SPU_GP	256
//}}AFX_DEFINE_ACE_GROUP

//{{AFX_DEFINE_ACE_GROUP(SPI)
#define SCK_APU_GP	1042
#define SDI_APU_GP	1043
#define SDO_APU_GP	1044
#define SDO_QMS_GP	262
#define STRN_APU_GP	1041
//}}AFX_DEFINE_ACE_GROUP

//{{AFX_DEFINE_ACE_GROUP(Sources)
#define MPU_MPU_GP	279
#define SPU_A_SPU_GP	280
#define SPU_B_SPU_GP	281
#define SPU_C_SPU_GP	282
#define SPU_D_SPU_GP	283
//}}AFX_DEFINE_ACE_GROUP

//{{AFX_DEFINE_ACE_GROUP(user defined groups)
#define CONTFI1APUTEST_06_GP	1086
#define CONTFI1SPUTEST_06_GP	296
#define CONTFI2APUTEST_06_GP	1087
#define CONTFI2SPUFORCE_GP	297
#define CONTFI1APUTEST_07_GP	1088
#define CONTFISPUTEST_07_GP	298
#define CONTFI2APUTEST_07_GP	1089
#define CONTFI2SPUFORCE_07_GP	299
#define CONTFI2SPUTEST_GP	300
#define CONTFI1APUTEST_06_PR_GP	1090
#define CONTFI2APUTEST_06_PR_GP	1091
#define CONTFI1APUTEST_07_PR_GP	1092
#define CONTFI2APUTEST_07_PR_GP	1093
#define GHXPINS_GP	1094
#define GLXPINS_GP	1095
#define CXPINS_GP	301
#define SXPINS_GP	1096
#define LSSXPINS_GP	1097
#define GPK_QMS0TOGNDORDIFF_GP	GPK21_QMS0L_GND_QMS0LDIF_GPK_S1, GPK27_QMS1L_GND_QMS1LDIF_GPK_S1
#define GPK_SPUATOGNDORDIFF_GP	GPK22_SPUAL_GND_SPUALDIF_GPK_S1, GPK28_SPUAL_GND_SPUALDIF_GPK_S1
#define GPK_SPUBTOGNDORDIFF_GP	GPK23_SPUBL_GND_SPUBDIF_GPK_S1, GPK29_SPUBL_GND_SPUBDIF_GPK_S1
#define GPK_SPUCTOGNDORDIFF_GP	GPK25_SPUCL_GND_SPUCLDIF_GPK_S1, GPK31_SPUCL_GND_SPUCLDIF_GPK_S1
#define GPK_QMS2TOGNDORDIFF_GP	GPK24_QMS2L_GND_QMS2LDIF_GPK_S1, GPK30_QMS3L_GND_QMS3LDIF_GPK_S1
#define GPK_SPUDTOGNDORDIFF_GP	GPK26_SPUDL_GND_SPUDLDIF_GPK_S1, GPK32_SPUDL_GND_SPUDLDIF_GPK_S1
#define GPM_UP1_QMSA_GP	GPM1_QMS0_DISC_UP1_GPM_S1, GPM17_QMS1_DISC_UP5_GPM_S1
#define GPM_UP1_APU_GP	GPM2_APU10_DISC_UP1_GPM_S1, GPM18_APU34_DISC_UP5_GPM_S1
#define GPM_UP1_SPUA_GP	GPM3_SPUA_DISC_UP1_GPM_S1, GPM19_SPUA_DISC_UP5_GPM_S1
#define GPM_UP2_QMSA_GP	GPM4_QMS0_DISC_UP2_GPM_S1, GPM20_QMS1_DISC_UP2_GPM_S1
#define GPM_UP2_APU_GP	GPM5_APU11_DISC_UP2_GPM_S1, GPM21_APU35_DISC_UP6_GPM_S1
#define GPM_UP2_SPUB_GP	GPM6_SPUB_DISC_UP2_GPM_S1, GPM22_SPUB_DISC_UP6_GPM_S1
#define GPM_HCM13TOH_ONLYORH_AND_L_GP	GPM7_HCM12_HCM13_MPU88H_OR_MPU88L_GPM_S1, GPM15_HCM0_HCM1_MPU89H_OR_MPU89L_GPM_S1
#define GPM_HCM15TOH_ONLYORH_AND_L_GP	GPM8_HCM14_HCM15_MPU88H_OR_MPU88L_GPM_S1, GPM16_HCM2_HCM3_MPU89H_OR_MPU89L_GPM_S1
#define GPM_UP3_QMSB_GP	GPM9_QMS2_DISC_UP3_GPM_S1, GPM25_QMS3_DISC_UP7_GPM_S1
#define GPM_UP3_APU_GP	GPM10_APU22_DISC_UP3_GPM_S1, GPM26_APU46_DISC_UP7_GPM_S1
#define GPM_UP3_SPUC_GP	GPM11_SPUC_DISC_UP3_GPM_S1, GPM27_SPUC_DISC_UP7_GPM_S1
#define GPM_UP4_QMSB_GP	GPM12_QMS2_DISC_UP4_GPM_S1, GPM28_QMS3_DISC_UP8_GPM_S1
#define GPM_UP4_APU_GP	GPM13_APU23_DISC_UP4_GPM_S1, GPM29_APU47_DISC_UP8_GPM_S1
#define GPM_UP4_SPUD_GP	GPM14_SPUD_DISC_UP4_GPM_S1, GPM30_SPUD_DISC_UP8_GPM_S1
#define GPM_MPUTOGNDORDIFF_GP	GPM31_MPU88AL_PGND_MPU88ALDIF_GPM_S1, GPM32_MPU89BL_PGND_MPU89BLDIF_GPM_S1
#define CAPACITORDISCONNECTS_GP	C0_VBBCAPTODISCHARGE_OR_VBB_USRBIT_S1, C1_VREGCPCAPTODISCHARGE_OR_VREGCP_USRBIT_S1, C2_VCPCPCAPTODISCHARGE_OR_VCPCP_USRBIT_S1
#define SPUX_POWER_106_GP	302
#define SPUX_POWER_107_GP	303
#define AUX_POWER_106_GP	1098
#define CSPINPUTS_DRIVE_GP	1099
#define CSMINPUTS_DRIVE_GP	1100
#define SPI_APU_GP	1101
#define HXLXEN_APU_GP	1102
#define LOGICI_APU_GP	1103
#define APU_GXY_GP	1104
#define CSO_OUTPUTS_GP	1105
#define FV1_ODD_APU_06_GP	1106
#define FV1_EVEN_APU_06_GP	1107
#define FV1_ODD_SPU_06_GP	304
#define FV2_STATIC_APU_06_GP	1108
#define FV2_ODD_APU_06_GP	1109
#define FV2_EVEN_APU_06_GP	1110
#define FV1_ODD_APU_07_GP	1111
#define FV1_EVEN_APU_07_GP	1112
#define FV1_ODD_SPU_07_GP	305
#define FV1_EVEN_SPU_07_GP	306
#define FV2_ODD_APU_07_GP	1113
#define FV2_EVEN_APU_07_GP	1114
#define FV2_STATIC_APU_07_GP	1115
#define FV1_ODD_APU_06_PR_GP	1116
#define FV1_EVEN_APU_06_PR_GP	1117
#define FV1_ODD_SPU_06_PR_GP	307
#define FV1_EVEN_SPU_06_PR_GP	308
#define FV2_ODD_APU_06_PR_GP	1118
#define FV2_EVEN_APU_06_PR_GP	1119
#define FV2_STATIC_APU_06_PR_GP	1120
#define FV3_STATIC_APU_06_PR_GP	1121
#define GXX_PINS_GP	1122
#define SXL_PINS_GP	1123
#define FV1_ODD_APU_06_OM_GP	1124
#define FV1_EVEN_APU_06_OM_GP	1125
#define FV1_ODD_SPU_06_OM_GP	309
#define FV2_STATIC_APU_06_OM_GP	1126
#define FV2_ODD_APU_06_OM_GP	1127
#define FV2_EVEN_APU_06_OM_GP	1128
#define FV1_ODD_APU_07_OM_GP	1129
#define FV1_EVEN_APU_07_OM_GP	1130
#define FV1_ODD_SPU_07_OM_GP	310
#define FV2_ODD_APU_07_OM_GP	1131
#define FV2_EVEN_APU_07_OM_GP	1132
#define FV2_STATIC_APU_07_OM_GP	1133
//}}AFX_DEFINE_ACE_GROUP

#define LAST_APU_GROUP	1133
#define LAST_NONAPU_GROUP	310


// End of PinmapGenerator Code
//--------------------------------------

typedef enum
{
	SPU_A_GP = SPU_A_SPU_GP,	// Explicitly set
	SPU_B_GP = SPU_B_SPU_GP,	//  all of these,
	SPU_C_GP = SPU_C_SPU_GP,	//   in case they aren't 
	SPU_D_GP = SPU_D_SPU_GP		//    contiguously defined.

}	SPU_TYPE;

//	Use an array of these and pass the name to "namesetl()" to name "MUX-able" resources for how they are being used by your
//	test-functions
typedef struct
{
	int		rsrcType, rsrc_or_grpID;
	char	*pRootName;
} namesetEntry_t;

#pragma warning(disable : 4101 4010 )
// \
#include "PM_491061MH_017_Awg.h"


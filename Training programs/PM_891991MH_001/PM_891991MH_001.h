//////////////////////////////////////////////////////////////////////////////
// CPM_891991MH_001:
// See PM_891991MH_001.cpp for the implementation of this class
//

//{{AFX_DEFINE_ACE_GROUP( Datasheet Array Size )
#define DSSIZE 7486
//}}AFX_DEFINE_ACE_GROUP
//{{AFX_ETS_FUNCTION_PROTOTYPES
ETS_PRGFLOW_FUNC Bootstrap( int DSIndex, LPCTSTR TestLabel );
ETS_PRGFLOW_FUNC bg_Trim( int DSIndex, LPCTSTR TestLabel );
ETS_PRGFLOW_FUNC Continuity( int DSIndex, LPCTSTR TestLabel );
ETS_PRGFLOW_FUNC ChargePump( int DSIndex, LPCTSTR TestLabel );
ETS_PRGFLOW_FUNC Gate_RDSON( int DSIndex, LPCTSTR TestLabel );
ETS_PRGFLOW_FUNC Gate_Timing( int DSIndex, LPCTSTR TestLabel );
ETS_PRGFLOW_FUNC In_Logic_Cur( int DSIndex, LPCTSTR TestLabel );
ETS_PRGFLOW_FUNC Input_Logic_V( int DSIndex, LPCTSTR TestLabel );
ETS_PRGFLOW_FUNC Osc_Trim( int DSIndex, LPCTSTR TestLabel );
ETS_PRGFLOW_FUNC Phase_Current( int DSIndex, LPCTSTR TestLabel );
ETS_PRGFLOW_FUNC Scan( int DSIndex, LPCTSTR TestLabel );
ETS_PRGFLOW_FUNC STB_STG( int DSIndex, LPCTSTR TestLabel );
ETS_PRGFLOW_FUNC Supply_Currents( int DSIndex, LPCTSTR TestLabel );
ETS_PRGFLOW_FUNC TSD( int DSIndex, LPCTSTR TestLabel );
ETS_PRGFLOW_FUNC UV( int DSIndex, LPCTSTR TestLabel );
ETS_PRGFLOW_FUNC Vreg( int DSIndex, LPCTSTR TestLabel );
ETS_PRGFLOW_FUNC CS_DC( int DSIndex, LPCTSTR TestLabel );
ETS_PRGFLOW_FUNC CS_Trans( int DSIndex, LPCTSTR TestLabel );
ETS_PRGFLOW_FUNC EEPROM_program( int DSIndex, LPCTSTR TestLabel );
ETS_PRGFLOW_FUNC EEPROM_Program_values( int DSIndex, LPCTSTR TestLabel );
ETS_PRGFLOW_FUNC CS_Trim( int DSIndex, LPCTSTR TestLabel );
ETS_PRGFLOW_FUNC OutLogic( int DSIndex, LPCTSTR TestLabel );
ETS_PRGFLOW_FUNC GateUV( int DSIndex, LPCTSTR TestLabel );
ETS_PRGFLOW_FUNC OpenLoad( int DSIndex, LPCTSTR TestLabel );
ETS_PRGFLOW_FUNC Gate_Stress( int DSIndex, LPCTSTR TestLabel );
ETS_PRGFLOW_FUNC PreBake_Check( int DSIndex, LPCTSTR TestLabel );
ETS_PRGFLOW_FUNC Gate_Slew_Currents( int DSIndex, LPCTSTR TestLabel );
ETS_PRGFLOW_FUNC EE_Hot( int DSIndex, LPCTSTR TestLabel );
ETS_PRGFLOW_FUNC Supply_Gate_post( int DSIndex, LPCTSTR TestLabel );
ETS_PRGFLOW_FUNC VDS_Trim( int DSIndex, LPCTSTR TestLabel );
ETS_PRGFLOW_FUNC Ibias_Trim( int DSIndex, LPCTSTR TestLabel );
ETS_PRGFLOW_FUNC Gate_Currents( int DSIndex, LPCTSTR TestLabel );
//}}AFX_ETS_FUNCTION_PROTOTYPES

class CPM_891991MH_001 : public CTestMain
{
public:
    CPM_891991MH_001(PRG_FLOW *UserFlow) : CTestMain(UserFlow) {};
    ~CPM_891991MH_001(){};

//////////////////////////////////////////////////////////////////////////////
// Overridable Functions
//
//  To eliminate the need for any of these functions,
//  Remove their defination below, as well as the corresponding
//  Function body in the PM_891991MH_001.cpp file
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

//// For FTL only
//#define FTL_FOR_EACH_SITE(s)\
//          for((s)=MS_SITE1;(s) < (FTL_NUM_SITES);(s)++)\
//            if(msSiteStat((s)))

//{{AFX_ETS_PRODUCT_DATASHEET_VARIABLES
EXTERN_PDS_VARIABLE( EXTERN_PDS_INT, TestNmbr, "Test Number" );
EXTERN_PDS_VARIABLE( EXTERN_PDS_INT, SubTestNmbr, "Subtest Number" );
EXTERN_PDS_VARIABLE( EXTERN_PDS_CHAR, DLogDesc, "Datalog Description" );
EXTERN_PDS_VARIABLE( EXTERN_PDS_CHAR, TestCacheMap, "TestCacheMap" );
EXTERN_PDS_VARIABLE( EXTERN_PDS_CHAR, Basis, "Basis" );
EXTERN_PDS_VARIABLE( EXTERN_PDS_DOUBLE, Room_Probe_LoLim, "Rm_Prb_LL" );
EXTERN_PDS_VARIABLE( EXTERN_PDS_DOUBLE, Room_Probe_HiLim, "Rm_Prb_UL" );
EXTERN_PDS_VARIABLE( EXTERN_PDS_DOUBLE, Cold_Probe_LoLim, "Cold_Prb_LL" );
EXTERN_PDS_VARIABLE( EXTERN_PDS_DOUBLE, Cold_Probe_HiLim, "Cold_Prb_UL" );
EXTERN_PDS_VARIABLE( EXTERN_PDS_DOUBLE, Room_FT_LoLim, "Rm_FT_LL" );
EXTERN_PDS_VARIABLE( EXTERN_PDS_DOUBLE, Room_FT_HiLim, "Rm_FT_UL" );
EXTERN_PDS_VARIABLE( EXTERN_PDS_DOUBLE, Room_CI_LoLim, "Rm_CI_LL" );
EXTERN_PDS_VARIABLE( EXTERN_PDS_DOUBLE, Room_CI_HiLim, "Rm_CI_UL" );
EXTERN_PDS_VARIABLE( EXTERN_PDS_DOUBLE, Hot_FT_LoLim, "Hot_FT_LL" );
EXTERN_PDS_VARIABLE( EXTERN_PDS_DOUBLE, Hot_FT_HiLim, "Hot_FT_UL" );
EXTERN_PDS_VARIABLE( EXTERN_PDS_DOUBLE, Hot_CI_LoLim, "Hot_CI_LL" );
EXTERN_PDS_VARIABLE( EXTERN_PDS_DOUBLE, Hot_CI_HiLim, "Hot_CI_UL" );
EXTERN_PDS_VARIABLE( EXTERN_PDS_DOUBLE, Cold_FT_LoLim, "Cld_FT_LL" );
EXTERN_PDS_VARIABLE( EXTERN_PDS_DOUBLE, Cold_FT_HiLim, "Cld_FT_UL" );
EXTERN_PDS_VARIABLE( EXTERN_PDS_DOUBLE, Cold_CI_LoLim, "Cld_CI_LL" );
EXTERN_PDS_VARIABLE( EXTERN_PDS_DOUBLE, Cold_CI_HiLim, "Cld_CI_UL" );
EXTERN_PDS_VARIABLE( EXTERN_PDS_DOUBLE, DFormat, "Data Format" );
EXTERN_PDS_VARIABLE( EXTERN_PDS_CHAR, Units, "Units" );
EXTERN_PDS_VARIABLE( EXTERN_PDS_CHAR, LoFBin, "Low Fail Bin" );
EXTERN_PDS_VARIABLE( EXTERN_PDS_CHAR, HiFBin, "High Fail Bin" );
EXTERN_PDS_VARIABLE( EXTERN_PDS_CHAR, Comment, "Comment" );
//}}AFX_ETS_PRODUCT_DATASHEET_VARIABLES

//////////////////////////////////////////////////////////////////////////////
//
// ACE Define Block
//
// ETS AceWizard generated define blocks
//
//{{AFX_DEFINE_ACE_GROUP( Miscellaneous Defines )
#define		NUM_SITES						4
//#define		FTL_NUM_SITES					2				// Temporary - set to NUM_SITES when vertical card is fully populated

// These parameters define the dimension of the test matrix in main.h
//From 4918TTR for Outlier testing 8/28/2019
#define			NUM_TEST_BLOCKS		33	// see above	
#define			NUM_TEST_TEMP		5

#define		LOG_COORDS						YES				// Statement turns on the X<Y cord in the ETS datalog

#define		ALARM							2			
#define		MASTER_CLOCK_FREQ_50MHZ			50000000		// 50 MHz
#define		MASTER_CLOCK_FREQ_25MHZ			25000000		// 25 MHz
#define		FREQ_1MHZ						1000000			// 1 MHz
#define		FREQ_2MHZ						2000000			// 2 MHz
#define		FREQ_2p5MHZ						2500000			// 2.5 MHz
#define		FREQ_4MHZ						4000000			// 4 MHz
#define		FREQ_5MHZ						5000000			// 5 MHz
#define		FREQ_10MHZ						10000000		// 10 MHz
#define 	MHZ		 						* 1000000			// Megahertz conversion
#define 	KHZ		 						* 1000			// Kilohertz conversion
#define 	HZ		 						* 1				// Hertz conversion
#define		MS								* 1000			// Microsecond conversion from ms
#define		SEC								* 1000000L		// Microsecond conversion from ms
#define		MS							* 1000			// Microsecond conversion from ms
#define		NSEC							* 1E9			// Nanosecond conversion from second
#define		mV								* 1E-3			// Conversion from volts to mV
#define		mA								* 1000			// Conversion from amps to mA
#define		uA								* 1000000			// Conversion from amps to microamps
#define		uF								* 1E-6			// microfarads
#define		KOhm							* 1000			// KOhms
														
#define		SUPPLY_PLOTS					0				// The position for Supply Plots
#define		BOOTSTRAP_PLOTS					1				// The position for Bootstrap Plots
#define		VREG_PLOTS						2				// The position for Vreg Plots
#define		BEMF_PLOTS						3				// The position for BEMF Plots
#define		V_IN_PLOTS						4				// The position for the input voltage threshold plots
#define		UV_PLOTS						5				// The position for all the Fault threshold Plots
#define		OPENLOAD_PLOTS					6				// The position for the Bridge Short plots
#define		TSD_PLOTS						7				// The position for the TSD plots
#define		SENSE_PLOTS						8				// The position for the Sense Amp AC Plots
#define		RDSON_PLOTS						9
#define		REGISTER_PLOTS					10
#define		CHARGEPUMP_PLOTS				11				// The individual switches rdson that comprise chargepumpt
#define		I_IN_PLOTS						12				// The position for the input current leakage plots
#define		OSC_TRM_PLOTS					13				// The position for the oscillator trim plots
#define		BG_TRM_PLOTS					14				// The position for the band gap trim plots

//			NOTE:Update MAX_PLOTS when adding another plot define
#define		MAX_PLOTS						15				// The total number of plot choices

#define 	DIVIDER_100KHZ					long(MASTER_CLOCK_FREQ_50MHZ / (100 KHZ)) 

#define		FTL_LENGTH						60

typedef enum
		{	
			A891991_3_JP							= 0,
			A891991_5_JP,
			A891991_3_EV,
			A891991_5_EV,
		}	CAS;

typedef enum
		{	
			FT_LIMITS						= 0,
			CI_LIMITS
		}	TESTLIMITS;
typedef enum
		{	
			PREBAKE							= 0,
			POSTBAKE
		}	PROBE_PASS;

typedef enum
		{	
			CANTILEVELER_2508				= 0,
			DIRECTDOCK_2637
		}	PROBE_HARDWARE_OPTION;


typedef enum
		{	
			ROOM							= 0,
			COLD,
			HOT,
			
		}	TEMPER;																				

////////////////////////////////////////////////////////////////////////////////////////////////////////////
//From 4918TTR for Outlier Testing 8/28/2019
typedef enum
		{	
			type_FIMV							= 0,
			type_FVMI_neg,
			type_FVMI_pos,
			
		}	CONTACT_TEST_TYPE;

// Temperature enumeration define - declared in the global_vars.h
typedef enum{	
				PROBE_ROOM = 0,
				PROBE_COLD,
				FT_HOT,
				FT_COLD,
				CI_PASS

			}	TEST_LOC_TEMP;

// Test Block enumeration
typedef enum {	TTR_EXCLUDE = 0,								// 0	EXCLUDE									
				TTR_CONTINUITY,									// 1	CONTINUITY
				TTR_SUPPLY_CURRENT,								// 2	SUPPLY_CURRENT
				TTR_EEPROM_PROGRAM,								// 3	EEPROM_PROGRAM
				TTR_EEPROM_PROGRAM_HOT,							// 4	EEPROM_PROGRAM_HOT
				TTR_IN_LOGIC_CURRENT,							// 5	IN_LOGIC_CURRENT
				TTR_PHASE_CURRENT,								// 6	PHASE_CURRENT
				TTR_BG_TRIM,									// 7	BG_TRIM
				TTR_TSD,										// 8	TSD
				TTR_CS_TRIM,									// 9	CS_TRIM
				TTR_EEPROM_PROGRAM_VALUES,						// 10	EEPROM_PROGRAM_VALUES
				TTR_IN_LOGIC_V,									// 11	IN_LOGIC_V
				TTR_SCAN_PRE,									// 12	SCAN_PRE
				TTR_GATE_STRESS,								// 13	GATE_STRESS
				TTR_SCAN,										// 14	SCAN
				TTR_OUT_LOGIC,									// 15	OUT_LOGIC
				TTR_CS_DC,										// 16	CS_DC
				TTR_CS_TRANS,									// 17	CS_TRANS
				TTR_CHARGE_PUMP,								// 18	CHARGE_PUMP
				TTR_VREG,										// 19	VREG
				TTR_BOOT_STRAP,									// 20	BOOT_STRAP
				TTR_GATE_SLEW_CURRENTS,							// 21	GATE_SLEW_CURRENTS
				TTR_UV,											// 22	UV
				TTR_GATE_UV,									// 23	GATE_UV
				TTR_STB_STG_FAULTS,								// 24	STB_STG_FAULTS
				TTR_OPEN_LOAD,									// 25	OPEN_LOAD
				TTR_GATE_TIMING,								// 26	GATE_TIMING
				TTR_SUPPLY_GATE,								// 27	SUPPLY_GATE
				TTR_POST_CONT,									// 28	POST_CONT
				TTR_FINAL_CONT,									// 29	FINAL_CONT
				TTR_OSCTRIM,									// 30	TTR_OSCTRIM
				Extra,											// 31	Extra
				TTR_Gate_RDSON		}	TESTBLOCK;				// 32	TTR_GATE_RDSON	

struct CONTACT_PIN_DATA
{
		double  FIMV;
		double	FVMI_negV;
		double	FVMI_posV;
};
//////////////////////////////////////////////////////////////////////////////////////////////////////////////

#define		GATEA							0
#define		GATEB							1
#define		GATEC							2

#define		NUM_DRIVERS						6

#define		VBB_MIN_OPERATE					3.40
#define		VBB_MIN							4.5
#define		VBB_NOM							12.0
#define		VBB_HI							28.0
#define		VBB_HI_SLEEP					35.0	
#define		VBB_EEPROM						30.0
#define		VBB_MAX							50.0

#define		DIG_HI							get_dig_hi()
#define		DIG_LO							get_dig_lo()
#define		RCV_HI							get_rcv_hi()
#define		RCV_LO							get_rcv_lo()

#define		DIG_HI_5						5.0
#define		DIG_LO_5						0.0
#define		RCV_HI_5						3.85
#define		RCV_LO_5						1.65

#define		DIG_HI_3						3.3
#define		DIG_LO_3						0.0
#define		RCV_HI_3						2.3
#define		RCV_LO_3						1.2

//}}AFX_DEFINE_ACE_GROUP
#define		APU0							0
#define		APU1							1
#define		APU2							2
#define		APU3							3
#define		APU4							4
#define		APU5							5
#define		APU6							6
#define		APU7							7
#define		APU8							8
#define		APU9							9
#define		APU10							10
#define		APU11							11
											
#define		APU12							12
#define		APU13							13
#define		APU14							14
#define		APU15							15
#define		APU16							16
#define		APU17							17
#define		APU18							18
#define		APU19							19
#define		APU20							20
#define		APU21							21
#define		APU22							22
#define		APU23							23
											
#define		APU24							24
#define		APU25							25
#define		APU26							26
#define		APU27							27
#define		APU28							28
#define		APU29							29
#define		APU30							30
#define		APU31							31
#define		APU32							32
#define		APU33							33
#define		APU34							34
#define		APU35							35
											
#define		APU36							36
#define		APU37							37
#define		APU38							38
#define		APU39							39
#define		APU40							40
#define		APU41							41
#define		APU42							42
#define		APU43							43
#define		APU44							44
#define		APU45							45
#define		APU46							46
#define		APU47							47
											
#define		APU48							48
#define		APU49							49
#define		APU50							50
#define		APU51							51
#define		APU52							52
#define		APU53							53
#define		APU54							54
#define		APU55							55
#define		APU56							56
#define		APU57							57
#define		APU58							58
#define		APU59							59
											
#define		APU60							60
#define		APU61							61
#define		APU62							62
#define		APU63							63
#define		APU64							64
#define		APU65							65
#define		APU66							66
#define		APU67							67
#define		APU68							68
#define		APU69							69
#define		APU70							70
#define		APU71							71
											
#define		APU72							72
#define		APU73							73
#define		APU74							74
#define		APU75							75
#define		APU76							76
#define		APU77							77
#define		APU78							78
#define		APU79							79
#define		APU80							80
#define		APU81							81
#define		APU82							82
#define		APU83							83
											
#define		APU84							84
#define		APU85							85
#define		APU86							86
#define		APU87							87
#define		APU88							88
#define		APU89							89
#define		APU90							90
#define		APU91							91
#define		APU92							92
#define		APU93							93
#define		APU94							94
#define		APU95							95
											
#define		MPU88							88
#define		MPU89							89
#define		MPU90							90
#define		MPU91							91
											
#define		SPU0							0
#define		SPU1							1
#define		SPU2							2
#define		SPU3							3	
#define		SPU8							8
#define		SPU9							9
#define		SPU10							10	
#define		SPU11							11
#define		SPU26							26
#define		SPU27							27
#define		SPU30							30
#define		SPU31							31
#define		SPU36							36
#define		SPU37							37
#define		SPU38							38
#define		SPU39							39
											
											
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
											
											
#define		MTX0							0		
#define		MTX1							1		
#define		MTX2							2		
#define		MTX3							3		
#define		MTX4							4		
#define		MTX5							5		
#define		MTX6							6		
#define		MTX7							7		
											
#define		MTX8							8		
#define		MTX9							9		
#define		MTX10							10		
#define		MTX11							11		
#define		MTX12							12		
#define		MTX13							13		
#define		MTX14							14		
#define		MTX15							15		
											
											
											
#define		QMS0							0
#define		QMS1							1
#define		QMS2							2
#define		QMS3							3
#define		QMS4							4
#define		QMS5							5
#define		QMS6							6
#define		QMS7							7
											
#define		QTMU0							0
#define		QTMU1							1
#define		QTMU2							2
#define		QTMU3							3
											
#define		CBIT_0							0
#define		CBIT_1							1
#define		CBIT_2							2
#define		CBIT_3							3
#define		CBIT_4							4
#define		CBIT_5							5
#define		CBIT_6							6
#define		CBIT_7							7
#define		CBIT_8							8
#define		CBIT_9							9
#define		CBIT_10							10
#define		CBIT_11							11
#define		CBIT_12							12
#define		CBIT_13							13
#define		CBIT_14							14
#define		CBIT_15							15
#define		CBIT_16							16
#define		CBIT_17							17
#define		CBIT_18							18
#define		CBIT_19							19
#define		CBIT_20							20
#define		CBIT_21							21
#define		CBIT_22							22
#define		CBIT_23							23
#define		CBIT_24							24
#define		CBIT_25							25
#define		CBIT_26							26
#define		CBIT_27							27
#define		CBIT_28							28
#define		CBIT_29							29
#define		CBIT_30							30
#define		CBIT_31							31
#define		CBIT_32							32
#define		CBIT_33							33
#define		CBIT_34							34
#define		CBIT_35							35
#define		CBIT_36							36
#define		CBIT_37							37
#define		CBIT_38							38
#define		CBIT_39							39
#define		CBIT_40							40
#define		CBIT_41							41
#define		CBIT_42							42
#define		CBIT_43							43
#define		CBIT_44							44
#define		CBIT_45							45
#define		CBIT_46							46
#define		CBIT_47							47
#define		CBIT_48							48
#define		CBIT_49							49
#define		CBIT_50							50
#define		CBIT_51							51
#define		CBIT_52							52
#define		CBIT_53							53
#define		CBIT_54							54
#define		CBIT_55							55
#define		CBIT_56							56
#define		CBIT_57							57
#define		CBIT_58							58
#define		CBIT_59							59
#define		CBIT_60							60
#define		CBIT_61							61
#define		CBIT_62							62
#define		CBIT_63							63
											
#define		GPM1							1
#define		GPM2							2
#define		GPM3							3
#define		GPM4							4
#define		GPM5							5
#define		GPM6							6
#define		GPM7							7
#define		GPM8							8
#define		GPM9							9
#define		GPM10							10
#define		GPM11							11
#define		GPM12							12
#define		GPM13							13
#define		GPM14							14
#define		GPM15							15
#define		GPM16							16
#define		GPM17							17
#define		GPM18							18
#define		GPM19							19
#define		GPM20							20
#define		GPM21							21
#define		GPM22							22
#define		GPM23							23
#define		GPM24							24
#define		GPM25							25
#define		GPM26							26
#define		GPM27							27
#define		GPM28							28
#define		GPM29							29
#define		GPM30							30
#define		GPM31							31
#define		GPM32							32
											
#define		GPK1							1
#define		GPK2							2
#define		GPK3							3
#define		GPK4							4
#define		GPK5							5
#define		GPK6							6
#define		GPK7							7
#define		GPK8							8
#define		GPK9							9
#define		GPK10							10
#define		GPK11							11
#define		GPK12							12
#define		GPK13							13
#define		GPK14							14
#define		GPK15							15
#define		GPK16							16
#define		GPK17							17
#define		GPK18							18
#define		GPK19							19
#define		GPK20							20
#define		GPK21							21
#define		GPK22							22
#define		GPK23							23
#define		GPK24							24
#define		GPK25							25
#define		GPK26							26
#define		GPK27							27
#define		GPK28							28
#define		GPK29							29
#define		GPK30							30
#define		GPK31							31
#define		GPK32							32

// ********************** HCM	***********************
//{{AFX_DEFINE_ACE_GROUP( HCM Block )
#define		HCM0							0
#define		HCM1							1
#define		HCM2							2
#define		HCM3							3
#define		HCM4							4
#define		HCM5							5
#define		HCM6							6
#define		HCM7							7
#define		HCM8							8
#define		HCM9							9
#define		HCM10							10
#define		HCM11							11
#define		HCM12							12
#define		HCM13							13
#define		HCM14							14
#define		HCM15							15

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


//{{AFX_DEFINE_ACE_GROUP( HCM Relays )
#define		HCMxA_Relay						0
#define		HCMxB_Relay						1
#define		HCMxC_Relay						2
#define		HCMxD_Relay						3

#define		HCMxA_F_Relay					4
#define		HCMxB_F_Relay					5
#define		HCMxC_F_Relay					6
#define		HCMxD_F_Relay					7
//}}AFX_DEFINE_ACE_GROUP


//{{AFX_DEFINE_ACE_GROUP( APU )
#define		APU0_RESET_CS1O_GP			1100
#define		APU1_EN_CS2O_GP				1101
#define		APU2_GHA_HA_GP				1102
#define		APU3_GLA_LA_GP				1103
#define		APU4_GHB_HB_GP				1104		
#define		APU5_GLB_LB_GP				1105
#define		APU6_GHC_HC_GP				1106
#define		APU7_GLC_LC_GP				1107
#define		APU8_SBL_CS3O_GP			1108
#define		APU9_DIAG_CS1P_GP			1109
#define		APU10_CA_SA_GP				1110
#define		APU11_CB_SB_GP				1111
#define		APU12_LSSA_EPAD_GP			1112
#define		APU13_LSSB_AGND_GP			1113
#define		APU14_LSSC_GP				1114
#define		APU15_VREG_CP1_GP			1115
#define		APU16_SAL_CS2P_GP			1116
#define		APU17_STR_CS1M_GP			1117
#define		APU18_SCL_CS3M_GP			1118			
#define		APU19_SCK_CP2_GP			1119			
#define		APU20_SDI_CS2M_GP			1120
#define		APU21_SDO_CS3P_GP			1121			
#define		APU22_CC_SC_GP				1122
#define		APU23_VBB_VOOS_GP			1123

#define		APU_CONT_EVEN_GP			1124
#define		APU_CONT_ODD_GP				1125			
#define		APU_CONT_ALL_GP				1126			
#define		APU_I_LGC_GP				1127
#define		APU_I_LGC_50V_GP			1128
#define		APU_GHX_GP					1129
#define		APU_GLX_GP					1130
#define		APU_LSSX_GP					1134
#define		APU_CSxP_GP					1136
#define		APU_CSxM_GP					1137
#define		APU_CSxO_GP					1141
#define		APU_CONT_ALL_LV_GP			1142
#define		APU_CONT_ALL_HV_GP			1143
#define		APU_OUT_LGC_VOL_GP			1144
#define		APU_OUT_VOH_GP				1145
#define		APU_Sx_GP					1146
#define		APU_OUT_LGC_LKG_GP			1147
#define		APU_SxL_GP					1148
#define		APU_TEMP_SENSOR_GP			1149

//Coach 05/17/18 Use for FOR_EACH_SITE
#define APU_GHX_GP_S1			1150
#define APU_GHX_GP_S2			1151
#define APU_GHX_GP_S3			1152
#define APU_GHX_GP_S4			1153
#define APU_GLX_GP_S1			1154
#define APU_GLX_GP_S2			1155
#define APU_GLX_GP_S3			1156
#define APU_GLX_GP_S4			1157
//From 4918TTR for Outlier testing 8/28/2019
#define	APU_CONT_FLOAT_HV_GP			1158
#define APU_CONT_DIAG_HV_GP				1159

//}}AFX_DEFINE_ACE_GROUP					

//{{AFX_DEFINE_ACE_GROUP( GPR Groups )
//#define		GPM_UP1_QMS_GP						1500
//#define		GPM_UP1_APU_GP						1501
#define		GPM_UP1_SPU_GP						1502
//#define		GPM_UP2_QMS_GP						1503
//#define		GPM_UP2_APU_GP						1504
#define		GPM_UP2_SPU_GP						1505
//#define		GPM_UP3_QMS_GP						1506
//#define		GPM_UP3_APU_GP						1507	
#define		GPM_UP3_SPU_GP						1508
//#define		GPM_UP4_QMS_GP						1509
#define		GPM_UP4_APU_GP						1510
#define		GPM_UP4_SPU_GP						1511
#define		GPM_MPU_to_GND_or_DIFF_GP			1512
#define		GPK_SPU2_to_GND_or_DIFF_GP			1513
#define		GPK_QMS2_to_GND_or_DIFF_GP			1514
#define		GPK_QMS0_to_GND_or_DIFF_GP			1515
#define		GPM_HCM13_to_H_only_or_H_and_L_GP	1516
#define		GPM_HCM15_to_H_only_or_H_and_L_GP	1517
//}}AFX_DEFINE_ACE_GROUP	

//{{AFX_DEFINE_ACE_GROUP( MPU )	
#define		MPU_GP							400		// For High Current Matrix use
//}}AFX_DEFINE_ACE_GROUP						
											
//{{AFX_DEFINE_ACE_GROUP( SPU )					
#define		SPU_CONT_EVEN_GP				500
#define		SPU_CONT_ODD_GP					501	
#define		SPU_CONT_ALL_GP					502

#define		SPU0_MTX_VBRG_UP1_CA_GP			503			
#define		SPU1_UP2_CB_GP					504			
#define		SPU2_MTX_VREG_UP3_CC_GP			505			
#define		SPU3_UP4_VBB_S1_GP				506			
#define		SPU_MTX_GP						507			
#define		SPU_CX_GP						508			


//}}AFX_DEFINE_ACE_GROUP		

//{{AFX_DEFINE_ACE_GROUP( HCM Groups )												

#define		MPUL_HCM_GP						1026
#define		MPUH_HCM0_GP					1027
#define		MPU_HCM1_GP						1028
#define		MPUH_HCM2_GP					1029
#define		MPU_HCM3_GP						1030
//}}AFX_DEFINE_ACE_GROUP					

//{{AFX_DEFINE_ACE_GROUP( DPIN )
#define		ALL_PINS		"ALL_PINS"
#define		ALLPins			"ALLPins"
#define		OddPins			"OddPins"
#define		EvenPins		"EvenPins"
#define		SPIPins			"SPIPins"
#define		LGC_DRV			"LGC_DRV"
#define		LGC_RCV			"LGC_RCV"
#define		ParallelPins	"ParallelPins"
#define		IDDQPins		"IDDQPins"
#define		No_SxL			"No_SxL"

//4911
#define		DP0_DIAG		"DP0_DIAG"
#define		DP1_STR			"DP1_STR"
#define		DP2_SCK			"DP2_SCK"
#define		DP3_SDI			"DP3_SDI"
#define		DP4_SDO			"DP4_SDO"
#define		DP5_EN			"DP5_EN"
#define		DP6_HA			"DP6_HA"
#define		DP7_LA			"DP7_LA"
#define		DP8_HB			"DP8_HB"
#define		DP9_LB			"DP9_LB"
#define		DP10_HC			"DP10_HC"
#define		DP11_LC			"DP11_LC"
#define		DP12_RST		"DP12_RST"
#define		DP13_GHX		"DP13_GHX"
#define		DP14_GLX_SBL		"DP14_GLX_SBL"
#define		DP15_CSAMP_SDO2		"DP15_CSAMP_SDO2"

#define		DP13_SAL		DP13_GHX	
#define		DP14_SBL		DP14_GLX_SBL	
#define		DP15_SCL		DP15_CSAMP_SDO2	


//}}AFX_DEFINE_ACE_GROUP


//{{AFX_DEFINE_ACE_GROUP( MATRIX IN )
#define		MTX_SPU0H_GP			900
#define		MTX_SPU0L_GP			901
#define		MTX_SPU2H_GP			902
#define		MTX_SPU2L_GP			903
//}}AFX_DEFINE_ACE_GROUP

//{{AFX_DEFINE_ACE_GROUP( MATRIX OUT )
#define		MTX0_VREG_GP				600		
#define		MTX1_VBRG_GP				601		
#define		MTX2_MPU88A_H_HCM_GP		602		
#define		MTX3_MPU88A_L_DIF_HCM_GP	603		

//}}AFX_DEFINE_ACE_GROUP					

//{{AFX_DEFINE_ACE_GROUP( QMS )				
#define		QMS0_GP					700	
#define		QMS2_GP					701	
#define		QMSall_GP				702	
//}}AFX_DEFINE_ACE_GROUP		
			
//{{AFX_DEFINE_ACE_GROUP( QTMU )
#define		QTMU_GP					750				
//}}AFX_DEFINE_ACE_GROUP					

//{{AFX_DEFINE_ACE_GROUP( CBITS )	
// 4910	cbit names: default connection 1st, after "_or_" is called (closed) connection.
//	After "_also_" is 2nd pole.
#define		C0_APU_to_DIAG_or_CS1P										CBIT_0

//#define		C1_APU_to_STR_SDI_or_CS1M_CS2M								CBIT_1	//DUT
#define		C1_APU_to_STR_SDI_SCK_or_CS1M_CS2M_CP2						CBIT_1	//Probe & PIB but Probe is inverted

#define		C2_APU_to_Sx												CBIT_2
#define		C3_APU0to11LFS_to_AGND_DGS_or_MPUHFS						CBIT_3
#define		C4_APU_to_SDO_or_CS3P										CBIT_4
#define		C5_APU_to_HA_LA_or_GHA_GLA									CBIT_5

//#define		C6_APU_to_RESET_or_CS1O										CBIT_6	//DUT
#define		C6_APU_to_RESET_or_CS1O_and_APU_to_EN_or_CS2O				CBIT_6	//Probe & PIB

#define		C7_2p2UF_to_BLEEDER_or_VBB									CBIT_7

//#define		C8_APU_to_CSxO												CBIT_8	//DUT_CARD
#define		C8_DPIN_to_RESET_EN											CBIT_8	//Probe & PIB

#define		C9_APU_to_CP1_or_VREG										CBIT_9
#define		C10_CSxM_to_AGND_or_APU										CBIT_10
#define		C11_2p2UF_to_BLEEDER_or_VREG								CBIT_11
#define		C12_VBRG_to_VBB_or_MTX1										CBIT_12

#define		C13_APU_to_LSSA_or_EPAD										CBIT_13	//DUT & PIB

#define		C14_K15_to_NC_GHB_or_GHA_GHC								CBIT_14
#define		C15_NC_GHB_or_GHA_GHC_to_DPIN								CBIT_15
#define		C16_K17_to_NC_GLB_or_GLA_GLC								CBIT_16
#define		C17_NC_GLB_or_GLA_GLC_to_DPIN								CBIT_17

//#define		C18_DPIN_CSIN_MUX											CBIT_18	//DUT only 
//#define		C19_DPIN_CSIN_MUX											CBIT_19	//DUT only
#define		C18_CS1M_CS2M_to_NC_or_DGS									CBIT_18	//PIB only
#define		C19_CS3M_to_NC_or_DGS										CBIT_19	//PIB only

#define		C20_QMS_MUX													CBIT_20
#define		C21_QMS_MUX													CBIT_21

//#define		C22_APU_to_EN_or_CS2O										CBIT_22	//DUT
#define		C22_DPIN_to_HA_LA											CBIT_22	//Probe & PIB

#define		C23_DPIN_to_K28_or_DIVIDER									CBIT_23	//DUT & PIB
#define		C24_QMS_MUX													CBIT_24 
#define		C25_APU_to_CS1M_or_BUFFER									CBIT_25	//DUT & PIB
#define		C26_BUFFER_OUTPUT_MUX										CBIT_26	//DUT & PIB
#define		C27_QMSH_L_to_MUX_or_CS3									CBIT_27
#define		C28_20X_DIVIDER_to_P_or_BYPASSED							CBIT_28	//DUT & PIB
#define		C29_QMSH_L_to_MUX_or_CS1									CBIT_29
//#define		C30_DPIN_CSO_MUX											CBIT_30	//DUT only
#define		C31_AMP_INPUTS_to_GND_DIV_or_APU							CBIT_31
#define		C32_QMSH_L_to_MUX_or_CS2									CBIT_32
//#define		C33_DPIN_to_HA_or_CSO										CBIT_33	//DUT only
//#define		C34_BUFFER_10MHz_or_2MHz_FILTER								CBIT_34	//DUT only

#define		C34_SDO_to_QMS_DPIN_or_DPIN_via_BUFFER						CBIT_34	//PIB & vertical card only

#define		C35_APU_to_SAL_or_CS2P										CBIT_35
#define		C36_BUFFER_OUTPUT_MUX										CBIT_36	//DUT only & PIB
#define		C37_APU_to_SBL_or_CS3O										CBIT_37	
#define		C38_MPUHL_QMS_to_MTX										CBIT_38
#define		C39_APU_to_SCL_or_CS3M										CBIT_39
#define		C40_DIAG_to_APU_QMS_or_DPIN									CBIT_40
#define		C41_GHX_to_HCM_or_DPIN										CBIT_41
#define		C42_APU_to_NC_VOOS											CBIT_42 //DUT and Probe only
#define		C43_DPIN_CSO_MUX											CBIT_43	//DUT only
#define		C44_DPIN_to_GHx_GLx_CSAMP_or_SAL_SBL_SCL					CBIT_44

//#define		C45___to__or_												CBIT_45	//DUT only
#define		C45_DPIN_to_HB_LB											CBIT_45 //Probe & PIB

#define		C46_GLX_to_HCM_or_DPIN										CBIT_46
#define		C47_APU_to_SCK_or_CP2										CBIT_47	//But also needs C1

//#define		C48__to__or_												CBIT_48	//DUT only
#define		C48_DPIN_to_HC_LC											CBIT_48 //Probe

#define		C49_HCM_to_SX_or_LSSX										CBIT_49
//#define		C50___to__or_												CBIT_50 //DUT only
#define		C51_QMS_MUX													CBIT_51
#define		C52_APU_to_HB_LB_or_GHB_GLB									CBIT_52
#define		C53_APU_to_HC_LC_or_GHC_GLC									CBIT_53
#define		C54_APU_to_LSSB_or_AGND										CBIT_54
#define		C55_DGS_to_AGND_or_PGND										CBIT_55 //DUT & PIB
//#define		C56_DPIN_to_RESET_EN_HA_LA									CBIT_56 //DUT only, replaced by 8, 22 on Probe card & PIB
#define		C57_Sx_to_PGND												CBIT_57
#define		C58_LSSx_to_PGND											CBIT_58
#define		C59_GHx_to_CAP												CBIT_59
#define		C60_GLx_to_CAP												CBIT_60
//#define		C61_DPIN_to_HB_LB_HC_LC										CBIT_61	//DUT only, replaced by 45, 48 on Probe card & PIB



//}}AFX_DEFINE_ACE_GROUP


//{{AFX_DEFINE_ACE_GROUP( GPMS )
//used in 84-0359 PIB
#define		GPM1_XAPU0_APU0_OR_SENSOR_1U2			GPM1
#define		GPM2_XAPU1_APU1_OR_SENSOR_1U3			GPM2
//#define		GPM1_UP1_UP9_FLT_OR_QMS0H_QMS4H			GPM1
//#define		GPM2_UP1_UP9_FLT_OR_APU10_APU58			GPM2
#define		GPM3_UP1_UP9_FLT_OR_SPU0H_SPU26H		GPM3
//#define		GPM4_UP2_UP10_FLT_OR_QMS0H_QMS4H		GPM4
//#define		GPM5_UP2_UP10_FLT_OR_APU11_APU59		GPM5
#define		GPM6_UP2_UP10_FLT_OR_SPU1H_SPU27H		GPM6
#define		GPM7_HCM12_HCM13_MPU88H_OR_MPU88L		GPM7
#define		GPM8_HCM14_HCM15_MPU88H_OR_MPU88L		GPM8
#define		GPM9_XAPU24_APU24_OR_SENSOR_2U2			GPM9
#define		GPM10_XAPU25_APU25_OR_SENSOR_2U3		GPM10
//#define		GPM9_UP3_UP11_FLT_OR_QMS2H_QMS6H		GPM9
//#define		GPM10_UP3_UP11_FLT_OR_APU22_APU70		GPM10
#define		GPM11_UP3_UP11_FLT_OR_SPU2H_SPU30H		GPM11
//#define		GPM12_UP4_UP12_FLT_OR_QMS2H_QMS6H		GPM12
#define		GPM13_UP4_UP12_FLT_OR_APU23_APU71		GPM13
#define		GPM14_UP4_UP12_FLT_OR_SPU3H_SPU31H		GPM14
#define		GPM15_HCM0_HCM1_MPU89H_OR_MPU89L		GPM15
#define		GPM16_HCM2_HCM3_MPU89H_OR_MPU89L		GPM16
#define		GPM17_XAPU48_APU48_OR_SENSOR_3U2		GPM17
#define		GPM18_XAPU49_APU49_OR_SENSOR_3U3		GPM18
//#define		GPM17_UP5_UP13_FLT_OR_QMS1H_QMS5H		GPM17
//#define		GPM18_UP5_UP13_FLT_OR_APU34_APU82		GPM18
#define		GPM19_UP5_UP13_FLT_OR_SPU8H_SPU36H		GPM19
//#define		GPM20_UP6_UP14_FLT_OR_QMS1H_QMS5H		GPM20
//#define		GPM21_UP6_UP14_FLT_OR_APU35_APU83		GPM21
#define		GPM22_UP6_UP14_FLT_OR_SPU9H_SPU37H		GPM22
#define		GPM25_XAPU72_APU72_OR_SENSOR_3U2		GPM25
#define		GPM26_XAPU73_APU73_OR_SENSOR_3U3		GPM26
//#define		GPM25_UP7_UP15_FLT_OR_QMS3H_QMS7H		GPM25
//#define		GPM26_UP7_UP15_FLT_OR_APU46_APU94		GPM26
#define		GPM27_UP7_UP15_FLT_OR_SPU10H_SPU38H		GPM27
//#define		GPM28_UP8_UP16_FLT_OR_QMS3H_QMS7H		GPM28
#define		GPM29_UP8_UP16_FLT_OR_APU47_APU95		GPM29
#define		GPM30_UP8_UP16_FLT_OR_SPU11H_SPU39H		GPM30
#define		GPM31_MPU88AL_PGND_MPU88ALDIF			GPM31
#define		GPM32_MPU89BL_PGND_MPU89BLDIF			GPM32

//}}AFX_DEFINE_ACE_GROUP	

//{{AFX_DEFINE_ACE_GROUP( GPKS )
//#define		GPK1_APU8_FLT_SPU1H			GPK1
#define			GPK2_D12_RST_COMP			GPK2
//#define		GPK3_APU20_FLT_SPU3H		GPK3
//#define		GPK4_APU21_FLT_SPU3L		GPK4
//#define		GPK5_APU8S_FLT_QMS0H		GPK5
//#define		GPK6_APU9S_FLT_QMS0L		GPK6
//#define		GPK7_APU20S_FLT_QMS2H		GPK7
//#define		GPK8_APU21S_FLT_QMS2L		GPK8
//#define		GPK9_APU20_FLT_APU8			GPK9
//#define		GPK10_APU21_FLT_APU9		GPK10
//#define		GPK11_APU32_FLT_SPU9H		GPK11
//#define		GPK12_APU33_FLT_SPU9L		GPK12
//#define		GPK13_APU44_FLT_SPU11H		GPK13
//#define		GPK14_APU45_FLT_SPU11L		GPK14
//#define		GPK15_APU32S_FLT_QMS1H		GPK15
//#define		GPK16_APU33S_FLT_QMS1L		GPK16
#define			GPK17_DPU13_SAL_COMP		GPK17
#define			GPK18_APU45S_FLT_QMS3L		GPK18
#define			GPK19_APU44_FLT_APU32		GPK19
//#define		GPK20_APU45_FLT_APU33		GPK20
#define			GPK21_QMS0L_GND_QMS0LDIF	GPK21
//#define		GPK22_SPU0L_GND_SPU0LDIF	GPK22
//#define		GPK23_SPU1L_GND_SPU1LDIF	GPK23
#define			GPK24_QMS2L_GND_QMS2LDIF	GPK24
#define			GPK25_SPU2L_GND_SPU2LDIF	GPK25
#define			GPK26_SPU3L_GND_SPU3LDIF	GPK26
#define			GPK27_QMS1L_GND_QMS1LDIF	GPK27
//#define		GPK28_SPU8L_GND_SPU8LDIF	GPK28
//#define		GPK29_SPU9L_GND_SPU9LDIF	GPK29
#define			GPK30_QMS3L_GND_QMS3LDIF	GPK30
#define			GPK31_SPU10L_GND_SPU10LDIF	GPK31
//#define		GPK32_SPU11L_GND_SPU11LDIF	GPK32
//}}AFX_DEFINE_ACE_GROUP	


#define STG_GHA			0
#define STG_GHB			1
#define STB_GLA			2
#define STB_GLB			3
#define UVLO_VREG		4
#define UVLO_CA			5
#define UVLO_CB			6


//{{AFX_DEFINE_ACE_GROUP( Driver Inputs )



/*										 1111 1100 0000 0000
										 5432 1098 7654 3210
										 -------------------
										 NNNN GGGG FFBS PPPR
										 AAAA LHLH LLLR HWWS
										 ---- BBAA RDO- SLHT */
#define		RESET_STATE					"xxxx xxxx xxxx xxx0"
#define		RESET_HIGH					"xxxx xxxx xxxx xxx1"

#define		HI_DRIVERS					"xxxx xxxx xxx1 101x"
#define		LO_DRIVERS					"xxxx xxxx xxx1 x10x"
#define		AHI_BLO_PWM					"xxxx xxxx xxx1 111x"
#define		ALO_BHI_PWM					"xxxx xxxx xxx1 110x"
#define		AHI_BLO_PWML				"xxxx xxxx xxx1 111x"
#define		ALO_BHI_PWML				"xxxx xxxx xxx1 101x"
#define		AHI_BLO_PHASE				"xxxx xxxx xxx1 111x"
#define		ALO_BHI_PHASE				"xxxx xxxx xxx1 011x"

#define		AHI_BHI_SR					"xxxx xxxx xxx1 101x" //line 2
#define		AHI_BLO_SR					"xxxx xxxx xxx0 101x" //line 5
#define		ALO_BLO_SR2					"xxxx xxxx xxx1 110x" //line 1
#define		AHI_BLO_SR2					"xxxx xxxx xxx0 110x" //line 3
#define		SD_LOW_RECT					"xxxx xxxx xxx0 010x" //line 4

#define		SD_HIGH_BRK					"xxxx xxxx xxx1 001x" //line 2
#define		SD_HIGH_CIRC				"xxxx xxxx xxx0 001x" //line 6

//}}AFX_DEFINE_ACE_GROUP
#define 	SENSE_DIFF_SEQ 		"DIFF_SEQ"			// Use for differential transient sequences
#define		OVLO_SEQ 			"OVLO_SEQ"
#define 	DSS_SEQ 			"DSS_SEQ" 			// Use for all digital sequences
#define		VBAT_PS_SEQ			"VBAT_PS_SEQ"		// Used for the IDD current measurements
#define		DIODE_V_SEQ			"DIODE_V_SEQ"		// Used for the boot diode voltage measurements
#define		DIODE_I_SEQ			"DIODE_I_SEQ"		// Used for the boot diode current measurements
#define		IREG_SEQ			"IREG_SEQ"			// Use for the Line and load regulator patterns
#define 	VREG_SS_SEQ 		"VREG_SS_SEQ" 		// Use for Vboost Voltage limit thresholds
#define 	IBOOST_SEQ 			"IBOOST_SEQ" 		// Use for Vboost CURRENT limit thresholds
#define		Input_V_SEQ			"Input_V_SEQ"		// Use for the gate input voltage thesholds
#define		VDD_SEQ				"VDD_SEQ"			// Use for the VDD undervoltage lockout test
#define		VBAT_UV_SEQ			"VBAT_UV_SEQ"		// Use this for the VBAT undervoltages tests
#define		VRG0_UV_SEQ			"VRG0_UV_SEQ"		// Use this for the VREG undervoltages tests
#define		VRG1_UV_SEQ			"VRG1_UV_SEQ"		// Use this for the VREG undervoltages tests
#define		BEMF_SEQ			"BEMF_UV_SEQ"		// Use this for the BEMF tests
#define		STB_STG_SEQ			"STB_STG_SEQ"		// Use this sequence for the STG/STB tests when Vdsth is set to 0.5V
#define		VDRAIN_SEQ			"VDRAIN_SEQ"		// This is the sequence for the VDrain / open bridge fault circuit
#define		TSD_SEQ				"TSD_SEQ"			// This is the sequence for the tsd circuit
#define		SIN1MHZ_SEQ			"SIN1MHZ_SEQ"		// This is for the 1 MHz AC signal from DPIN31 
#define		SIN800KHZ_SEQ		"SIN800KHZ_SEQ"		// This is for the 800 kHz AC signal from DPIN31 
#define		SIN300KHZ_SEQ		"SIN300KHZ_SEQ"		// This is for the 300 kHz AC signal from DPIN31 
#define		VBOOST_FINE_SEQ		"VBOOST_FINE_SEQ"	//Use for Vboost Voltage limit thresholds; fine
#define		V5_LINELOAD_SEQ		"V5_LINELOAD_SEQ"
#define		V5_OCL_SEQ			"V5_OCL_SEQ"		
#define		RDSON_SEQ			"RDSON_SEQ"	
#define		GATEUV_SEQ			"GATEUV_SEQ"
#define		OL_OFF_SEQ			"OL_OFF_SEQ"
#define		OL_ON_SEQ			"OL_ON_SEQ"
#define		VBRG_SEQ			"VBRG_SEQ"
#define		OCL_SEQ				"OCL_SEQ"			
#define		VREG_SHUTDOWN		"VREG_SHUTDOWN"	
#define		VREG_OverV_SEQ		"VREG_SEQ"
#define		REG_SEQ				"REG_SEQ"			
#define		CP_SEQ				"CP_SEQ"			
#define		OSC_SEQ				"OSC_SEQ"			
#define		TOPOFF_ILIM_SEQ		"TOPOFF_ILIM_SEQ"	
#define		RDEAD_SEQ			"RDEAD_SEQ"		
#define		BOOT_MANAGE_SEQ		"BOOT_MANAGE_SEQ"	
#define		CHARGEPUMP_SEQ		"CHARGEPUMP_SEQ"		
#define		CHARGEPUMP_SRC_SEQ	"CHARGEPUMP_SRC_SEQ"
#define		SWA_TRIODE_SEQ		"SWA_TRIODE_SEQ"
#define		CSP_SEQ				"CSP_SEQ"
#define		REF_SEQ				"REF_SEQ"
#define		VBB_CAP_SEQ			"VBB_CAP_SEQ"
#define	    OVERI_SEQ           "OVERI_SEQ"//USED FOR OVERCURRENT THRESHOLD
#define		VPP_SEQ				"VPP_SEQ"
#define		DEBUG_SEG			"DEBUG_SEQ"
#define		VREG_SEQ			"VREG SEQ"
#define		RDSON_HCM_SEQ		"RDSON HCM SEQ"
#define		SUP_SEQ				"SUP SEQ"
#define		SUP_WAKE_SEQ		"SUP WAKE SEQ"
#define		VDD3F_UV_Seq		"VBB3F UV SEQ"
#define		VDD3R_UV_Seq		"VBB3R UV SEQ"
#define		VDDUV_3V_Seq		"VDDUV 3V SEQ"
#define		VDD5F_UV_Seq		"VBB5F UV SEQ"
#define		VDD5R_UV_Seq		"VBB5R UV SEQ"
#define		PHASE_HYST_SEQ			"PHASE MON HYS"
#define		PHASE_PROP_VBB_LO_SEQ	"PHASE_PROP_VBB_LO_SEQ"
#define		PHASE_PROP_VBB_HI_SEQ	"PHASE_PROP_VBB_HI_SEQ"
#define		VGS_FLT_QUAL_TIME_SEQ	"VGS_FLT_QUAL_TIME_SEQ"

///3922 add'l
#define		VBB_UV_SEQ			"VBBUVSEQ"			// Use for the Vbb undervoltage lockout test
#define		VBB_OV_SEQ			"VBBOVSEQ"	
#define		VBB_POR_SEQ			"VBBPORSEQ"

#define    CSAMP_SEQ            "CSAMP_SEQ"         //FROM 4962 CODE
#define    PHASE_MON_SEQ        "PHASE_MON_SEQ"
//{{AFX_DEFINE_ACE_GROUP( AWG and VEC)
#define		BOOT_MANAGE_START				12.5
#define		BOOT_MANAGE_STOP				5
#define		BOOT_MAN_PTS					50
#define		BOOT_MNG						"Boot_Mng"
//3922
#define		VREG_OV_SEQ			"VREG_OV_SEQ"
#define		BOOT_UV_SEQ			"BOOT_UV_SEQ"
#define		BOOT_OV_SEQ			"BOOT_OV_SEQ"
#define		VBB_POR_SEQ_RISE	"VBB_POR_SEQ_RISE"
// APU AWG PATTERNS							
// FSS AWG PATTERNS							
// MPU AWG PATTERNS							
#define		AWG_STEP_IBAT					1000			// Used for the IBAT current measurements.  Keep this number divisible by 4
#define		AWG_STEP_D						(sizeof(DIODE_R_I_AWG_Data)/sizeof(double)) //120				// Used for the Boot Diode voltage measurements.  Keep this number divisible by 4
//#define		AWG_STEP_D						240				// Used for the Boot Diode voltage measurements.  Keep this number divisible by 4
#define		AWG_STEP_DV						(sizeof(DIODE_LIM_V_AWG_Data)/sizeof(double)) //50				// Used for the Boot Diode Current Limit measurements.  Keep this number divisible by 3
#define		AWG_STEP_IREG					250				// Use for the VREG load and line regulation tests. Keep this number divisible by 8
#define		AWG_STEP_VBOOST					170				// Use this for the Coarse Voltage control loop in the vboost regulator
#define		AWG_STEP_VBOOST_FINE			1000			// Use this for the Fine Voltage control loop in the vboost regulator
#define		AWG_STEP_IBOOST					100			// Use this for the current control loop in the vboost regulator
#define		AWG_STEP_IN_V					800				// Number of steps needed for the input voltage hysteresis ramp
#define		AWG_STEP_VDD					500				// Number of steps needed for the VDD undervoltage lockout ramps
#define		AWG_STEP_VBB					500				// Number of steps needed for the VBB undervoltage lockout ramps
#define		AWG_STEP_VBAT_UV				410				// The number of steps to used for the Vbat under voltage test
#define		AWG_STEP_VREG_UV				410				// The number of steps to used for the VREG under voltage test
#define		AWG_STEP_VREG_OverV				400				// The number of steps to used for the VREG under voltage test
//#define		AWG_STEP_STB_STG_SX				500				// This constant is the number of steps in the phase pin STB/STG ramps
#define		AWG_STEP_STB_STG_SX				315				// Smaller ramp for each level of 4910
#define		AWG_STEP_STB_STG_ON				12				// This is the number of steps used for the inputs and VBAT in the STB/STG test
#define		AWG_STEP_OFF_DIAG_FO_FB			4000			// The number of steps to used for the Off State Diagnotic FO and FB tests
//#define		AWG_STEP_BEMF					300	
#define		AWG_STEP_BEMF					150			// also cut range /2 to keep same step size

#define		VBB_UV_START					6.0
#define		VBB_UV_STOP						3.7//before POR  this is really VBB UVLO
/////
#define		VDD_UV_START					4.0
#define		VDD_UV_STOP						3.6//before POR  this is really VBB UVLO
#define		V3_UV_START						4.0
#define		V3_UV_STOP						2.3//before POR  this is really VBB UVLO

#define		VDRAIN_AWG_SEG1					100
#define		VDRAIN_AWG_SEG2					10
#define		VDRAIN_AWG_SETTLE				50
#define		VDRAIN_AWG_SEG3					100
#define		VDRAIN_AWG_SEG4					10
#define		VDRAIN_AWG_SEG5					100
#define		VDRAIN_AWG_SEG6					10
//3922
#define     AWG_STEP_VREG_OV				500

#define		AWG_STEP_CSP					400

#define		AWG_STEP_REF					400

#define		AWG_VBB_CAP_SEG1				5
#define		AWG_VBB_CAP_SEG2				100
#define		AWG_VBB_CAP_STEPS					105	//	AWG_VBB_CAP_SEG1+AWG_VBB_CAP_SEG2

#define		CSP_LO_CM_START					-0.03
#define		CSP_LO_CM_STOP					0.25

#define		CSP_ZEROi_START					-0.10
#define		CSP_ZEROi_STOP					0.10

#define		CSP_HI_CM_START					0.77
#define		CSP_HI_CM_STOP					1.05

#define		REF_3V_START					2.3
#define		REF_3V_STOP						3.2

#define		REF_5p5V_START					4.8
#define		REF_5p5V_STOP					5.7

#define		DGTH_VDMN_RS_STRT					0.8
#define		DGTH_VDMN_RS_STOP					2.2
#define		DGTH_VDMN_RS_STEP					((DGTH_VDMN_RS_STOP - DGTH_VDMN_RS_STRT) / (AWG_STEP_IN_V/4))

#define		DGTH_VDMN_FL_STRT					2.2
#define		DGTH_VDMN_FL_STOP					0.8
#define		DGTH_VDMN_FL_STEP					((DGTH_VDMN_FL_STOP - DGTH_VDMN_FL_STRT) / (AWG_STEP_IN_V/4))

#define		DGTH_VDMX_RS_STRT					1.5
#define		DGTH_VDMX_RS_STOP					4.0
#define		DGTH_VDMX_RS_STEP					((DGTH_VDMX_RS_STOP - DGTH_VDMX_RS_STRT) / (AWG_STEP_IN_V/4))

#define		DGTH_VDMX_FL_STRT					4.0
#define		DGTH_VDMX_FL_STOP					1.5
#define		DGTH_VDMX_FL_STEP					((DGTH_VDMX_FL_STOP - DGTH_VDMX_FL_STRT) / (AWG_STEP_IN_V/4))

#define		TSD_START						1.2
#define		TSD_STOP						0.2

#define		VDRAIN_AWG_VBB_LEVEL1			5.5
#define		VDRAIN_AWG_VBB_LEVEL2			12
#define		VDRAIN_AWG_VBB_LEVEL3			50

#define		VDRAIN_AWG_VDRAIN_LEVEL1		0
#define		VDRAIN_AWG_VDRAIN_LEVEL2		50

#define		VBB_CAP_TEST_A					4E-4	// 400 uA / 5 uF = 80 mV/MS

#define		AWG_STEP_VDRAIN					VDRAIN_AWG_SEG1+VDRAIN_AWG_SEG2+VDRAIN_AWG_SEG3+VDRAIN_AWG_SEG4+VDRAIN_AWG_SEG5+VDRAIN_AWG_SEG6+2*(VDRAIN_AWG_SETTLE)			// This is the number of steps used in the Vdrain fault test
#define		AWG_STEP_VDRAIN_VBAT			20				// This is the number of steps needed from the VBAT pin in the Vdrain Fault test
#define		AWG_STEP_TSD					(sizeof(TSD_AWG_Data)/sizeof(double))			// This is the number of steps used in the TSD ramp
#define		AWG_STEP_DIFF_AMP				20				// Use this for the number of steps in the sense amp diff test inputs
#define		DIG_1MHZ						2048			// Number of samples to digitize for 1 MHz sine
#define		DIG_800KHZ						1024			// Number of samples to digitize for 800 KHz sine
#define		DIG_300KHZ						2048			// Number of samples to digitize for 300 kHz sine
#define		SENSE_DIFF_PTS					100				// Number of samples to digitize for differential transient


//}}AFX_DEFINE_ACE_GROUP

//{{AFX_DEFINE_ACE_GROUP( Constant String Defines )
//VDD_SLEW
//#define		VDD_SLEW_AWG					"VDD SLEW AWG"	// VDD SLEW AWG to check VREG
//#define		VDD_SLEW_OUT					"VDD SLEW CAP"	// VDD SLEW AWG to check VREG
#define		BOOT_MANAGE						"BOOT_MANAGE"	// VDD SLEW AWG to check VREG
//#define		VREG_CHECK						"VREG CHECK"	// CHECK VREG
// Power Supply currents
//#define		VDD_PS_AWG						"VDD PS AWG"	// The VDD AWG for IDD
//#define		VBOOST_VDD_PS_AWG				"VBOOST VDD AWG"// The VBoost AWG for IDD

//#define		VBAT_PS_AWG						"VBB PS AWG"	// The Power supply current measurement voltage AWG for VBAT
//#define		IDD_PS_OUT						"IDD PS OUT"	// The digitized power supply current output for VDD
//#define		IBAT_PS_OUT						"IBB PS OUT"	// The digitizde power supply current output for VBAT
//#define		VREG_PUP_CAPT					"Vreg volt"
//#define		V5_PUP_CAPT						"V5 voltage"

#define		RDEAD_CURRENT					"Rdead cur"
#define		RDEAD_AWG						"RDEAD_AWG"
#define		RDEAD_PTS						300
#define		RDEAD_START						1.2
#define		RDEAD_STOP						0.0
#define		CS_NUM_LVLS						11

// Charge Pump
#define		OSC_PTS							4000
#define		OSC_CAPT						"OSC capture"

// Charge Pump
#define		CP_PTS							50
#define		CP1_CAPT						"CP1 capture"
#define		CP2_CAPT						"CP2 capture"

// Phase prop delay
#define		SX_DELAY_AWG_RISE_VBBLO_AWG		"SxPropRiseLoAWG"
#define		SX_DELAY_AWG_FALL_VBBLO_AWG		"SxPropFallLoAWG"

#define		SX_DELAY_AWG_RISE_VBBHI_AWG		"SxPropRiseHiAWG"
#define		SX_DELAY_AWG_FALL_VBBHI_AWG		"SxPropFallHiAWG"

// VGS fault qual time AWG
#define		VGS_FAULT_QUAL_TIME_AWG			"VgsFltTimeAWG"

// Bootstrap Stuff	

#define		TOPOFF_PTS						200
#define		TOPOFF1_START					14
#define		TOPOFF1_STOP					50
#define		TOPOFF2_START					14
#define		TOPOFF2_STOP					4
#define		TOPOFF_ILIM_AWG1				"Topoff Ilimit1"
#define		TPOFF_VSC_CPTA					"TPOFF_VSC_CPTA"
#define		TPOFF_VSC_CPTB					"TPOFF_VSC_CPTB"
#define		TOPOFF_ILIM_AWG2				"Topoff Ilimit2"
#define		TPOFF_IC_CPTA					"TPOFF_IC_CPTA"
#define		TPOFF_IC_CPTB					"TPOFF_IC_CPTB"

						
#define		DIODE_I_AWG						"DIODE_I_AWG"	// The boot strap diode current AWG

#define		DIODE_R_I_AWG					"DIODE_R_I_AWG"	// The boot strap diode current AWG
#define		DIODE_V_OUTA					"DIODE_V_OUTA"// The boot strap diode output voltage
#define		DIODE_V_OUTB					"DIODE_V_OUTB"// The boot strap diode output voltage
#define		DIODE_V_OUTC					"DIODE_V_OUTB"// The boot strap diode output voltage

#define		DIODE_V_AWG						"DIODE_V_AWG"// The boot strap diode Voltage AWG

#define		DIODE_LIM_V_AWG						"DIODE_LIM_V_AWG"// The boot strap diode Voltage AWG
#define		DIODE_I_OUTA					"DIODE_I_OUTA"	// The boot strap diode output Current
#define		DIODE_I_OUTB					"DIODE_I_OUTB"	// The boot strap diode output Current
#define		DIODE_I_OUTC					"DIODE_I_OUTB"	// The boot strap diode output Current

#define		RDSON_POS_AWG					"RDSon AWG Pos"
#define		RDSON_NEG_AWG					"RDSon AWG Neg"

#define		RDSON_SRC_AWG					"RDSON_SRC_AWG"
#define		RDSON_SNK_AWG					"RDSON_SNK_AWG"

#define		RDSON_HCM_AWG1					"RDSon HCM 1"
#define		RDSON_HCM_AWG2					"RDSon HCM 2"

#define		SUP_AWG							"SUP AWG SLP"
#define		SUP_WAKE_AWG					"SUP AWG WAKE"

#define		VDD3F_UV						"VDDUV 3V FALL"
#define		VDD3F_UV_COLD					"VDDUV 3V FALLCD"
#define		VDD3F_UV_HOT					"VDDUV 3V FALLHT"
#define		VDD5F_UV						"VDDUV 5V FALL"

#define		VDD3R_UV						"VDDUV 3V RISE"
#define		VDD3R_UV_COLD					"VDDUV 3V RISECD"
#define		VDD3R_UV_HOT					"VDDUV 3V RISEHT"
#define		VDD5R_UV						"VDDUV 5V RISE"

#define		VDDUV_3V						"VDDUV_3V"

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


//#define		RDSON_SEG1						100
#define		RDSON_SEG1						20
//#define		RDSON_SEG2						200
#define		RDSON_SEG2						70
//#define		RDSON_SEG3						100
#define		RDSON_SEG3						10

//#define		RDSON_SEG4						60
//#define		RDSON_SEG5						10
//#define		RDSON_SEG_TOTAL					400 /*RDSON_SEG1+RDSON_SEG2+RDSON_SEG3*/
#define		RDSON_SEG_TOTAL					(sizeof(RDSON_POS_AWG_Data)/sizeof(double)) /*RDSON_SEG1+RDSON_SEG2+RDSON_SEG3*/

/*#define		RDSON_POS_VALUE1				0
#define		RDSON_POS_VALUE2				1
#define		RDSON_POS_VALUE3				100
*/
#define		RDSON_POS_VALUE1				0
#define		RDSON_POS_VALUE2				150
#define		RDSON_POS_VALUE3				0
#define		RDSON_NEG_VALUE1				0
#define		RDSON_NEG_VALUE2				-150
#define		RDSON_NEG_VALUE3				0

#define		GATE_UV_AWG						"GATE_UV_AWG"
#define		GATE_UV_CAP						"GATE_UV_CAP"
#define		GATE_UV_PTS						(sizeof(GATE_UV_AWG_Data)/sizeof(double))

//charge pump current source AWG
#define		CPUMP_SRC_AWG					"CPUMP_SRC_AWG"

//charge pump SWA_TRIODE comparator AWG
#define		SWA_TRIODE_AWG					"SWA_TRIODE_AWG"

//following is chargepump switch
#define		CPUMPSW_POS_AWG					"CPUMPSW_POS_AWG"
#define		CPUMPSW_NEG_AWG					"CPUMPSW_NEG_AWG"
#define		VREG_OverV_AWG					"VREG_OverV_AWG"

#define     CPUMPSW_RESPA                   "SWA Ron V"
#define     CPUMPSW_RESPB                   "SWB Ron V"
#define     CPUMPSW_RESPC                   "SWC Ron V"
#define     CPUMPSW_RESPD                   "SWD Ron V"
#define     CPUMPSW_RESPE                   "SWE Ron V"

#define     CPUMPSW_RESPIA                   "SWA Ron I"
#define     CPUMPSW_RESPIB                   "SWB Ron I"
#define     CPUMPSW_RESPIC                   "SWC Ron I"
#define     CPUMPSW_RESPID                   "SWD Ron I"
#define     CPUMPSW_RESPIE                   "SWE Ron I"

#define 	SWA_TRIODE_Resp					"SWA_TRIODE"

#define 	VREG_OverV_Resp					"VREG_OverV"
#define 	Phase_Mon_Resp					"Phase_Mon_Resp"
#define		VBRG_CAP						"VBRG CAP"
#define		CPUMPSW_POS_VALUE1				0
#define		CPUMPSW_POS_VALUE2				22
#define		CPUMPSW_POS_VALUE3				0

#define		CPUMPSW_NEG_VALUE1				0
//#define	CPUMPSW_NEG_VALUE2				-1*CPUMPSW_POS_VALUE2	// that's a literal definition, gets calculated each time it's used, badly after /
#define		CPUMPSW_NEG_VALUE2				-40
#define		CPUMPSW_NEG_VALUE3				0
#define		CPUMPSW_SEG1						100
#define		CPUMPSW_SEG2						200
#define		CPUMPSW_SEG3						100

#define		CPUMPSW_SEG_TOTAL					400 /*RDSON_SEG1+RDSON_SEG2+RDSON_SEG3*/


//#define		OCL_HISOURCE_AWG				"OCL HISource"
//#define		OCL_LOSOURCE_AWG				"OCL LOSource"
//#define		OCL_SINK_AWG					"OCL Sink"
#define		OCL_CAPT						"OCL capt"

#define		OCL_SEG1						150
#define		OCL_SEG2						10
#define		OCL_TOTAL						OCL_SEG1+OCL_SEG2

#define		OCL_HISOURCE_START				14-1.8
#define		OCL_HISOURCE_STOP				14-12

#define		OCL_LOSOURCE_START				-1.8
#define		OCL_LOSOURCE_STOP				-10		

#define		OCL_SINK_START					1
#define		OCL_SINK_STOP					8		

#define		BOOT_OV_AWG						"BOOT_OV_AWG"

#define		BOOT_UV_AWG						"BOOT_UV_AWG"
#define		BOOT_UV_START					11.0
#define		BOOT_UV_STOP					6.0

// Vreg										
#define		VREG_VBOOST_AWG					"BOOST VREG AWG"// The vboost ramp while measuring  Vreg
#define		IREG_AWG_4MA					"IREG_AWG_4MA"// The Vreg current ramp while measuring  Vreg
#define		IREG_AWG_5MA					"IREG_AWG_5MA"// The Vreg current ramp while measuring  Vreg
#define		IREG_AWG_6MA					"IREG_AWG_6MA"// The Vreg current ramp while measuring  Vreg
#define		IREG_AWG_8MA					"IREG_AWG_8MA"// The Vreg current ramp while measuring  Vreg
#define		VREG_OUT						"Vreg Out"		// The Digitize output for the Vreg pin
#define		IBB_IN							"IBB In"	// The Digitized output for the Vboost pin.


#define		VREG_SS_RAMP					"Vreg Start"
#define		VREG_SS_PTS					    100
#define		VREG_ON_SS_PTS				    20
#define		VREG_OFF_SS_PTS				    280

#define		VREG_SHUTDOWN_PTS				20
#define		VREG_SHUT						"Vreg turn off"
//3922
#define		VREG_OV_START                   21
#define		VREG_OV_STOP					17
//V5
#define		V5_LINELOAD						"V5 LineLoad"
#define		V5_LINELOAD_PTS					300
#define		V5_START						0.0
#define		V5_STOP							-2
#define		V5_OUT							"V5 Voltage"

#define		V5_OCL_PTS						200
#define		V5_OCL_START					4.6
#define		V5_OCL_STOP						0.0	
#define		V5_OCL							"V5 OCL"
#define		V5_OCL_CAPT						"V5 current"

#define		V5_UV_AWG						"V5_UV_AWG"
#define		V5_UV_START						3.2
#define		V5_UV_STOP						2.2

// Vboost Limits							
#define		VBOOST_AWG						"Vboost AWG"
#define		IBOOST_AWG						"Iboost AWG"
#define		VBOOST_IN						"Vboost Input"
#define		IBOOST_IN						"Iboost Input"
#define		BOOSTD_OUT						"BoostD Output"
#define		VBOOST_FINE_AWG					"Vboost Fine AWG"
#define		VBOOST_IN_FINE					"Vboost In Fine" 
#define		BOOSTD_OUT_FINE					"BoostD Fine Out"


// Gate input voltage threshold				
#define		DTH_H_VDMN_AWG					"DTH_H_VDMN_AWG"
#define		DTH_L_VDMN_AWG					"DTH_L_VDMN_AWG"
#define		DTH_VDMN_AWG					"DTH_VDMN_AWG"
#define		DTH_RS_VDMN_AWG					"DTH_RS_VDMN_AWG"
#define		DTH_H_VDMX_AWG					"DTH_H_VDMX_AWG"
#define		DTH_L_VDMX_AWG					"DTH_L_VDMX_AWG"
#define		DTH_VDMX_AWG					"DTH_VDMX_AWG"
#define		DTH_RS_VDMX_AWG					"DTH_RS_VDMX_AWG"
#define		GATE_AHI_OUT					"GATE AHI OUTPUT"
#define		GATE_BHI_OUT					"GATE BHI OUTPUT"
#define		GATE_CHI_OUT					"GATE CHI OUTPUT"
#define		GATE_ALO_OUT					"GATE ALO OUTPUT"
#define		GATE_BLO_OUT					"GATE BLO OUTPUT"
#define		GATE_CLO_OUT					"GATE CLO OUTPUT"
#define		GATE_EN_OUT						"GATE ENABLE OUT"
#define		LOGIC_THRESH_MAX				"Logic_Thresh_Mx"
#define		LOGIC_THRESH_TEST_MODE			"Logic_Thresh_TM"	
#define		TestModeVoltage					"TestModeVoltage"
#define		TestModeCurrent					"TestModeCurrent"
#define		LSSA_DISC						"Lssa_Thresh_Disc"
#define		V5_RESP							"V5 Resp"
#define		DGTH_StimH						"DGTH_StimH"
#define		DGTH_StimL						"DGTH_StimL"
#define		DGTH_RespA						"DGTH_RespA"
#define		DGTH_RespB						"DGTH_RespB"
#define		DGTH_RespRST					"DGTH_RespRST"
#define		UV_Resp							"UV_Resp"
#define		OV_Resp							"OV_Resp"
#define	    STG_Resp						"STG_Resp"

//3922DISCONNECT
#define	    DISC_Resp						"DISC_Resp"
#define	   OverI			 		 		"OverI"
#define	   OverI_Resp						"OverI_Resp"
// Defines for 4937 Input Logic Voltage Thresholds
#define		STRN_THRESH						"STRn_Thresh"
#define		STRN_THRESH_Regions				"STRn_Thresh_Regions"
#define		STRN_LOGIC_THRESH				"STRn_Logic_Thresh"
#define		STRN_LOGIC_THRESH_Regions		"STRn_Logic_Thresh_Regions"
#define		SCK_LOGIC_THRESH				"SCK_Logic_Thresh"
#define		SCK_LOGIC_THRESH_Regions		"SCK_Logic_Thresh_Regions"
#define		SDI_LOGIC_THRESH				"SDI_Logic_Thresh"
#define		SDI_LOGIC_THRESH_Regions		"SDI_Logic_Thresh_Regions"
#define		PWM_LOGIC_THRESH				"PWM_Logic_Thresh"
#define		PWM_LOGIC_THRESH_Regions		"PWM_Logic_Thresh_Regions"
#define		PWML_LOGIC_THRESH				"PWML_Logic_Thresh"
#define		PWML_LOGIC_THRESH_Regions		"PWML_Logic_Thresh_Regions"
#define		RESETN_LOGIC_THRESH				"RESETn_Logic_Thresh"
#define		RESETN_LOGIC_THRESH_Regions		"RESETn_Logic_Thresh_Regions"
#define		CS_Resp							"CS_Resp"
#define		REF_Resp						"REF Response"

//registers

#define		REG_PTS							160
#define		SEG_SIZE						(REG_PTS/16)
#define		REGISTER_CLOCK					"register clk"
#define		REGISTER_READ					"register out"

// Gate output RDSON						
#define		VDSON_OUT						"Gate OUT RDSON"
#define		VDSON_SOURCE_AWG				"Gate SOURCE AWG"
#define		VDSON_SINK_AWG	    			"Gate SINK AWG"
#define 	RDSON_SOURCE_TITLE				"6611 RDS SOURCE"
#define 	RDSON_SINK_TITLE				"6611 RDS SINK"

// Gate Pulse Current						
#define		DRIVER_AWG						"Driver AWG"
#define		INPUT_SOURCE_AWG				"In Source AWG"
#define		DRIVER_SINK_AWG					"Drive Sink AWG"
#define		INPUT_SINK_AWG					"Input Sink AWG"
#define		GATE_OUTPUT						"Gate Output"
#define		GATE_OUTPUT1					"Gate Out Plot"
#define		DIGITAL_IN						"Digital Input"
#define		DRIVER_I						"Driver I"

// VDD Undervoltage lockout	//OVLO				
#define		VDD_UV_AWG						"VDD UV AWG"
#define		V3_UV_AWG						"V3 UV AWG"
#define		VBB_UV_AWG						"VBB UV AWG"
#define		VBB_OV_AWG						"VBB OV AWG"
#define		VBB_POR_AWG						"VBB POR AWG"
#define		VBB_POR_AWG_RISE				"VBB POR AWG RISE"
#define		VBB_POR5_AWG					"VBB POR5 AWG"
#define		VDD_FAULT_AWG					"Vdd Fault AWG"
#define		VDD_RETURN_AWG					"Vdd Return AWG"
#define		VDD_INPUT_V						"Vdd In Voltage"
#define		FAULT_OUT						"Fault Output"
#define		VDDUV_RESETN_MI					"VDDUV RESETn MI"
//#define		VBBUV_RESETN_MI					"VBBUV RESETn MI"
#define     VDDUVLO_RES                     "VDDUVLO_RES"
#define     VBBUVLO_RES                     "VBBUVLO_RES"
#define     VBB_POR							"VBB_POR"
#define		AR1_OUT							"AR1 Output"
#define     VBBOVLO_RES                     "VBBOVLO_RES"
#define     VBB_I_POR	                    "VBB_I_POR"
#define     VBBUV_RESETN_MI                 "VBBUV_RESETN_MI"
#define		VDDUV_RES						"VDDUV_RES"
//3922 for vregov not chargepump
#define		VREG_OV_AWG						"VREG_OV_AWG"

// VBAT/VIGN Overvoltage tests				
#define		VBAT_3935_OV					"Vbat 3935 AWG"
#define		VBAT_6611_OV					"Vbat 6611 AWG"
#define		OVSET_3935_OV					"OVSET OV AWG"
#define		OVSET_3935_I					"OVSET I"
#define		VBAT_OV_OUTPUT					"VBAT OV OUTPUT"

// VBAT Undervoltage tests					
#define		VBAT_UV_AWG						"VBAT UV AWG"
#define		VBAT_UV_OUTPUT					"VBAT UV CURRENT"
#define		V5_CAPT							"V5 Voltage"

// VREG Undervoltage tests					
#define		VRG0_UV_AWG						"VRG0 UV AWG"
#define		VRG1_UV_AWG						"VRG1 UV AWG"
#define		VRUV_VReg_MI					"VRUV_VReg_MI"
#define		VRUV_SDO_MV						"VRUV_SDO_MV"

#define		V5UV_FLT_MI						"VRUV_FLT_MI"
#define		V5UV_V5_MI						"VRUV_VReg_MI"
#define		CXUV_FLT_MI						"CXUV_FLT_MI"
#define		CXUV_GHX_MI						"CXUV_GHX_MI"
#define		CXUV_SDO_MV						"CXUV_SDO"
#define		CXOV_SDO_MV						"CXOV_SDO"

// STB/STG tests							
#define		PHASE_STB_AWG_P1V				"STB AWG p1V"
#define		PHASE_STB_AWG_1V				"STB AWG 1V"
#define		PHASE_STB_AWG_1P2V				"STB AWG 1P2V"
#define		PHASE_STB_AWG_3V				"STB AWG 3V"
#define		PHASE_STB_AWG_0V				"STB AWG 0V"

#define		PHASE_STG_AWG_0V				"STG AWG 0V"
#define		PHASE_STG_AWG_N1V				"STG AWG -1V"
#define		PHASE_STG_AWG_N1P2V				"STG AWG -1p2V"
#define		PHASE_STG_AWG_N2p5V				"STG AWG -2p5V"
#define		PHASE_STG_AWG_N3V				"STG AWG -3V"

#define		PHASE_STB_G_OUT					"Phase STB/G OUT"
#define		VBAT_STB_G_AWG					"Vbat  STB/G AWG"
#define		VDSTH_STB_G_AWG					"Vdsth STB/G AWG"
#define		VDSTH_DISABLE_AWG				"Vdsth disable"
//NEW PHASE MONITOR
#define		PM_VPT100000					"PM_VPT100000"
#define		PM_VPT010101					"PM_VPT010101"
#define		PM_VPT101010					"PM_VPT101010"
#define		PM_VPT56						"PM_VPT56"
#define		PM_VPT8							"PM_VPT8"

#define		VBRG_7V							"VBRG DIS 7V"
#define		VBRG_12V						"VBRG DIS 12V"
#define		VBRG_28V						"VBRG DIS 28V"

//Vreg
#define		VREG_VBB_AWG					"VREG VBB"
#define		VREG_LOAD_AWG					"VREG LOAD"

// Current Sense tests
#define		CSP_AWG_250MV					"CSP Ramp"
#define		CSP_AWG_1V						"CSP Ramp offset"
#define		CSP_AWG_0V						"CSP 0 crossing"
#define		REF_AWG_3V						"REF thru VDD=3.0V"
#define		REF_AWG_5p5V					"REF thru VDD=5.5V"

// Off State Diag/Fault tests				
#define		OFF_DIAG_FG_AWG					"Off Diag FG AWG"
#define		OFF_DIAG_FO_FB_AWG				"Off FO FB AWG"
#define		DIAG_FG_VDD_AWG					"Diag FG Vdd AWG"
#define		DIAG_FO_FB_VDD_AWG				"FO FB Vdd AWG"
#define		OFF_DIAG_FG_ADC					"Off Diag FG ADC" //FG capture
#define		OFF_DIAG_FO_ADC					"Off Diag FO ADC" //FO capture
#define		OFF_DIAG_FB_ADC					"Off Diag FB ADC" //FB capture
#define		OFF_DIAG_FG_TITLE				"Off Diag VSTG"
#define		OFF_DIAG_FO_FB_TITLE			"Diag VOLx VSTB"
#define		OFF_DIAG_FG_START				1.100
#define		OFF_DIAG_FG_STOP				0.600
#define		OFF_DIAG_FO_FB_START			1.500
#define		OFF_DIAG_FO_FB_STOP				6.500
#define		OFF_STATE_DIAG_STEP				0.005			// Set step = to 5mV

// Vdrain / Open bridge fault test			
#define		VDSTH_OPEN_AWG					"Vdsth AWG"
#define		VDRAIN_OPEN_AWG					"Vdrain AWG"
#define		VDRAIN_OPEN_VBAT_AWG			"Vdrain Vbat AWG"
#define		VDRAIN_OPEN_CUR_OUT				"Vdrain CUR Out"
#define		VDRAIN_OPEN_FAULT_OUT			"Vdrain Fault"
#define		VDRAIN_IBB						"Vbb Current"

// TSD test									
#define		TSD_AWG							"TSD AWG"
#define		TWARN_AWG						"TWARN AWG"
#define		TSD_FAULT_OUT					"TSD FAULT OUT"
#define		TSD_OUT							"TSD OUTPUT"

//Open Load
#define		OL_AWG							"OLAWG"
#define		OL_ON_AWG						"OL On AWG"
#define		OL_CAPT							"OpenLoad_Capt"
#define		OL_CAPT_CS						"OL_CS_Capt"
#define		OL_CAPT_CSO						"OL_CSO_Capt"

#define		OC_AWG_90MV						"OC_AWG_90MV"
#define		OC_AWG_270MV					"OC_AWG_270MV"
#define		OC_AWG_480MV					"OC_AWG_480MV"

// Sense Amp Diff Input Test				
#define		CSN_AWG							"CSN AWG"
#define		CSP_AWG							"CSP AWG"
#define		CSP_CAP							"CSP CAP"
#define		DIFF_OUT						"Diff OUT"
#define		DIFF_OUT_AVG					"Diff OUT AVG"
#define		DIFF_OUT1						"Diff OUT1"		// Used for plotting only
#define		CSOUT_OUT						"CSOUT OUTPUT"

// Sense Amp input sweep					
#define		SENSE_AWG						"Sense AWG"
#define		CSP_IN							"CSP Input"
#define		CSP1_IN							"CSP1 Input"   // For plotting qms
#define		CSOUT_OUT1						"CSOUT SWEEP"
#define		Z_AWG							"Z AWG"
#define		CS_OUT							"CSOUT OUTPUT"
#define 	CSCMP_SEQ 			9			// current sense amp
#define		VBB_CAP_AWG						"VBB C99 AWG"
#define		VBB_CAP_V						"VBB C99 V"
#define		OVLO_AWG						"OVLO_AWG"
// VDD 1 MHz rejection						
#define		RIPPLE_QMS2						"HF ripple"			// digitized voltage in QMS
#define		CSOUT_RIPPLE					"CSOUT ripple"
#define		VDD1MHZ_QMSP					"VDD 1MHz"			// transferred to host for plotting
#define		CSOUT_VDD1MHZP					"CSOUT 1MHz VDD"
#define		INPUTSPECTRUM2					"Input Spectrum2"	// spectrum magnitude in V^2
#define		CSOUTSPECTRUM2					"CSOUT_Spectrum2"
#define		INPUTSPECTRUM					"Input_Spectrum"	// spectrum magnitude in V
#define		CSOUTSPECTRUM					"CSOUT_Spectrum"
#define		INPUTSPECTRUMdB					"Input S dB"		// spectrum magnitude in dB
#define		CSOUTSPECTRUMdB					"CSOUT S dB"
#define		VDDSPECTRUMP					"VDD Spectrum"		// dB, transferred to host for plotting
#define		CSOUTSPECTRUMP					"CSOUT Spectrum"

// CMR 800 kHz rejection					
#define		CM_QMSP							"CM signal"	    	// transferred to host for plotting
#define		CSOUT_CM_P						"CSOUT CM"
#define		CMSPECTRUMP						"CM Spectrum"		// dB, transferred to host for plotting
#define		CSOUTS_CMP						"CSOUT S CM"

// CSP frequency response					
#define		DIFF_QMSP						"CSP signal"	   	// transferred to host for plotting
#define		CSOUT_DIFF_P					"CSOUT DIFF"
#define		DIFFSPECTRUMP					"CSP Spectrum"		// dB, transferred to host for plotting
#define		CSOUTS_DIFFP					"CSOUT Spectrum"

// VREG 300 kHz rejection					
#define		VREG_QMSP						"VREG ripple"		// transferred to host for plotting
#define		CSOUT_VREG_P					"CSOUT VREG"
#define		VREGSPECTRUMP					"VREG Spectrum"		// dB, transferred to host for plotting
#define		CSOUTS_VREGP					"CSOUT S VREG"

// General Sense Amp Defines
#define		SENSEAMP_NOM_GAIN				19.1
#define		SENSEAMP_NOM_OFFSET				0.25
#define		SENSEAMP_NOM_PROP_DELAY			135		// Typical DUT prop delay from midpoint of input to midpoint of output step.	

// Defines and globals for Sense Amp Slew Rate and Recovery Time Tests
#define		SENSE_DIFF_RECOVERY				0
#define		SENSE_COMM_RECOVERY				1
#define		SENSE_SLEW						2
#define		SENSE_SETTLING					3

// Slew Rate and Diff Recovery
//#define		SENSE_DIFF_RECOVERY_SEG1		5
//#define		SENSE_DIFF_RECOVERY_SEG2		1
//#define		SENSE_DIFF_RECOVERY_SEG3		1

//#define		SENSE_DIFF_RECOVERY_POINTS		(SENSE_DIFF_RECOVERY_SEG1 + SENSE_DIFF_RECOVERY_SEG2 + SENSE_DIFF_RECOVERY_SEG3)

#define		SENSE_DIFF_RECOVERY_LO			0.0
#define		SENSE_DIFF_RECOVERY_HI			0.25
#define		SENSE_DIFF_RECOVERY_TPROP		168

#define		SENSE_COMM_RECOVERY_LO			0.0
#define		SENSE_COMM_RECOVERY_HI			4.1

#define		SENSE_SLEW_LO					0.0
#define		SENSE_SLEW_HI					0.2

#define		SENSE_SETTLING_LO					0.0396
#define		SENSE_SETTLING_HI					0.0924
#define		SENSE_SETTLING_RISING_TPROP		120
#define		SENSE_SETTLING_FALLING_TPROP	80

// AWG pattern strings for Sense Amp Recovery Time Tests
#define		SENSE_DIFF_RECOVERY_TITLE		"Sense Amp Differential Recovery Time Test"
#define		SENSE_DIFF_RECOVERY_AWG			"SensDRecovAWG"
#define		SENSE_DIFF_RECOVERY_CAP			"SensDRecovCAP"

#define		SENSE_COMM_RECOVERY_TITLE		"Sense Amp Common Mode Recovery Time Test"
#define		SENSE_COMM_RECOVERY_AWG			"SensCRecovAWG"
#define		SENSE_COMM_RECOVERY_CAP			"SensCRecovCAP"

#define		SENSE_SLEW_TITLE				"Sense Amp Slew Rate Test"
#define		SENSE_SLEW_AWG					"SensSlewAWG"
#define		SENSE_SLEW_CAP					"SensSlewCAP"

#define		SENSE_SETTLING_TITLE			"Sense Amp Settling Time and Overshoot Tests"
#define		SENSE_SETTLING_AWG				"SensSettleAWG"
#define		SENSE_SETTLING_CAP				"SensSettleCAP"

// Defines for Mixed Signal Viewer Plotting - assign page number as needed
#define		SENSE_DIFF_RECOVERY_TIME_PLOT	15
#define		SENSE_COMM_RECOVERY_TIME_PLOT	15
#define		SENSE_SLEW_PLOT					15
#define		SENSE_SETTLING_PLOT				15

//#define		SENSE_DIFF_RECOVERY_WCU_GATEON_POINTS	3
//#define		SENSE_DIFF_RECOVERY_WCU_GATEOFF_POINTS	(SENSE_DIFF_RECOVERY_POINTS - SENSE_DIFF_RECOVERY_WCU_GATEON_POINTS)
#define		SENSE_DIFF_RECOVERY_WCU_CLOCK			200.0		// MHz
#define		SENSE_DIFF_RECOVERY_AWG_CLOCK			0.2
#define		SENSE_DIFF_RECOVERY_WCU_POINTS			((SENSE_DIFF_RECOVERY_WCU_CLOCK/SENSE_DIFF_RECOVERY_AWG_CLOCK)*SENSE_DIFF_RECOVERY_WCU_GATEON_POINTS)	

// AWG pattern strings for Sense Amp Squarewave Tests
#define		SENSE_SQUARE_TITLE				"Sense Amp Squarewave Test"
//#define		SENSE_SQUARE_AWG			"SensDRecovAWG"
#define		SENSE_SQUARE_WCUCAP				"SensSquareCAP"

// THIS IS HERE JUST TO GET CODE TO COMPILE FOR NOW
#define		SENSE_SQUARE_WCU_POINTS			2
#define		SENSE_SQUARE					1 // sequence

#define		DIFF_WCU_CLOCK					1
#define		SENSE_SQUARE_SEQ				1
#define		SENSE_SQUARE_WCU_GATEOFF_POINTS	1
#define		CM_WCU_CLOCK					100.0

//NEW SENSE FOR 3922
#define 	CSAMP_STEPS			550			// current sense amp
//////////////////////////////////////////////////////////////////////
// COPOSC threshold test		
//////////////////////////////////////////////////////////////////////
#define		COPOSC_VDD_AWG					"Coposc VDD AWG"
#define		COPDLY_AWG						"Copdly VAWG"
#define		COPOSC_IDD						"Coposc Idd"
#define		COPDLY_I						"Copdly Iin"
#define		COPCLK_VOUT						"Copclk Vout"
#define		COPOSC_TITLE					"Coposc Thresh"
#define		COPDLY_TITLE					"Copdly FreeRun"
#define		COPDLY_ADC						"Copdly FreeRun"
#define		COPDLY_IDEAL					"Copdly Ideal"

// Make certain the total # of awg points is divisible by 25
// which is the least common denominator for this goofy AWG shape
// (ie. 1K or 2K pts works nice)
#define		COPOSC_seg1						(			   (AWG_STEP_COPOSC/5)/5)	// flat		= 1/25 of total pts @ lo vdd
#define		COPOSC_seg2						(COPOSC_seg1 + (AWG_STEP_COPOSC/5))		// ramp up	= 1/5  of total pts @ lo vdd
#define		COPOSC_seg3						(COPOSC_seg2 + (AWG_STEP_COPOSC/5)/5)	// flat		= 1/25 of total pts @ lo vdd
#define		COPOSC_seg4						(COPOSC_seg3 + (AWG_STEP_COPOSC/5))		// ramp down= 1/5  of total pts @ lo vdd
#define		COPOSC_seg5						(COPOSC_seg4 + (AWG_STEP_COPOSC/5)/5)	// flat		= 1/25 of total pts @ l/h vdd
#define		COPOSC_seg6						(COPOSC_seg5 + (AWG_STEP_COPOSC/5))		// ramp up	= 1/5  of total pts @ hi vdd
#define		COPOSC_seg7						(COPOSC_seg6 + (AWG_STEP_COPOSC/5)/5)	// flat		= 1/25 of total pts @ hi vdd
#define		COPOSC_seg8						(COPOSC_seg7 + (AWG_STEP_COPOSC/5))		// ramp down= 1/5  of total pts @ hi vdd
#define		COPOSC_seg9						(COPOSC_seg8 + (AWG_STEP_COPOSC/5)/5)	// flat		= 1/25 of total pts @ hi vdd

//////////////////////////////////////////////////////////////////////
// Sample and Hold Buffer Tests
//////////////////////////////////////////////////////////////////////
#define		HOLD							0
#define		TRACK							1

#define		MIN_SUPPLY						0
#define		MAX_SUPPLY						1
#define		NUM_SH_SUPPLY					2
#define		NUM_VBB_LEVELS					5

#define		NUM_BRIDGES						2

// Defines and globals for Sample and Hold Threshold Tests
/*#define	SH_THRESH_SEG1					1
#define		SH_THRESH_SEG2					1	
#define		SH_THRESH_SEG3					200	
#define		SH_THRESH_SEG4					400	

#define		SH_THRESH_POINTS				(SH_THRESH_SEG1 + SH_THRESH_SEG2 + SH_THRESH_SEG3 + SH_THRESH_SEG4)
#define		SH_THRESH_ISENSE_LO				0.05
#define		SH_THRESH_ISENSE_HI				0.150
#define		SH_THRESH_VFB_SAMPLE_LO_RISING	0.7
#define		SH_THRESH_VFB_SAMPLE_LO_FALLING	0.8
#define		SH_THRESH_VFB_SAMPLE_HI_RISING	2.0
#define		SH_THRESH_VFB_SAMPLE_HI_FALLING	2.1
*/
/*
#define		SH_THRESH_SEG1					20
#define		SH_THRESH_SEG2					200
#define		SH_THRESH_SEG3					20
#define		SH_THRESH_SEG4					200	
#define		SH_THRESH_SEG5					20
*/
//#define		SH_THRESH_POINTS				(SH_THRESH_SEG1+SH_THRESH_SEG2+SH_THRESH_SEG3+SH_THRESH_SEG4+SH_THRESH_SEG5)
#define		SH_THRESH_ISENSE_LO				0.05
#define		SH_THRESH_ISENSE_HI				0.15
#define		SH_THRESH_VFB_SAMPLE_LO_RISING	0.8
#define		SH_THRESH_VFB_SAMPLE_LO_FALLING	0.7
#define		SH_THRESH_VFB_SAMPLE_HI_RISING	2.1
#define		SH_THRESH_VFB_SAMPLE_HI_FALLING	2.0

#define		SH_THRESH_QMS_SAMPLING_MULTIPLIER	20	// FSS and APU at 100KHz, QMS at 3MHz

// AWG pattern strings for Sample and Hold Threshold Tests
#define		SH_THRESH_TITLE					"Sample and Hold Threshold Tests"
#define		SH_THRESH_VFBSAMPLEAWG			"ShVfbThrAWG"
#define		SH_THRESH_SENSEAWG				"ShSenseThrAWG"
#define		SH_THRESH_QMSCAP				"ShThreshCAP"

#define		SH_THRESHOLDS_PLOT				12

// Defines and globals for Sample and Hold Buffer Acquisition Time Tests
#define		SH_TSAMPLE_SEG1					1
#define		SH_TSAMPLE_SEG2					1	
#define		SH_TSAMPLE_SEG3					5 // Allow for APU settling	
#define		SH_TSAMPLE_SEG4					1	

//#define		SH_TSAMPLE_POINTS				(SH_TSAMPLE_SEG1 + SH_TSAMPLE_SEG2 + SH_TSAMPLE_SEG3 + SH_TSAMPLE_SEG4)
#define		SH_TSAMPLE_ISENSE_LO			0.118
#define		SH_TSAMPLE_ISENSE_HI			0.144
#define		SH_TSAMPLE_VFB_LO				2.25
#define		SH_TSAMPLE_VFB_HI				2.75

// Sample and Hold Buffer Offset
#define		SH_OFFSET_TITLE					"SH BUF OFFSET"
#define		SH_OFFSET_VDD_AWG				"SH BUF VDD AWG"
#define		SH_OFFSET_CSP_AWG				"SH BUF CSP AWG"
#define		SH_OFFSET_QMS_CAP				"SH BUF QMS CAP"
//#define		SH_OFFSET_AWG_STEP_CSP			17								// CSP APU for SH Buf Offset
//#define		SH_OFFSET_AWG_STEP_QMS			50*SH_OFFSET_AWG_STEP_CSP+50	// QMS Capture for SH Buf Offset

// AWG pattern strings for Sample and Hold Buffer Acquisition Time Tests
#define		SH_TSAMPLE_TITLE				"Sample and Hold Buffer Acquisition Time Test"
#define		SH_TSAMPLE_AWG					"ShTsampleAWG"
#define		SH_TSAMPLE_WCUCAP				"ShTsWCUCAP"
#define		SH_TSAMPLE_VFBCAP				"ShTsVFBCAP"

#define		SH_ACQUISITION_TIME_PLOT		11

//#define		SH_TSAMPLE_WCU_GATEON_POINTS	2
//#define		SH_TSAMPLE_WCU_GATEOFF_POINTS	(SH_TSAMPLE_POINTS - SH_TSAMPLE_WCU_GATEON_POINTS)
#define		SH_TSAMPLE_WCU_POINTS			2000	
#define		SH_TSAMPLE_WCU_CLOCK			100.0		// MHz

// Defines and globals for Sample and Hold Buffer Droop Tests
//#define	SH_QMSCLOCK_TO_DSSCLOCK_RATIO		20
#define		SH_VECTOR_POINTS				12
//#define		SH_DROOP_POINTS					(SH_QMSCLOCK_TO_DSSCLOCK_RATIO*SH_VECTOR_POINTS)

// AWG pattern strings for Sample and Hold Buffer Droop Tests
#define		SH_DROOP_TITLE					"Sample and Hold Buffer Droop Test"
#define		SH_DROOP_CAP					"ShDroopCAP"

#define		SH_DROOP_PLOT					13

// Defines and globals for Sample and Hold Buffer Arpeture Time Tests
//#define		SH_TARPETURE_POINTS				1

#define		SH_ARPETURE_TIME_PLOT			14

//Logic Thresholds
#define		LOGIC_THRESH					"LogicThresh"
#define		LOGIC_THRESH_5V					"LogicThresh5V"
#define		LOGIC_THRESH_LV					"LogicThreshLV"
#define		LOGIC_THRESH_LV_HOT				"LogicThreshLVHOT"
#define		LOGIC_THRESH_LV_COLD			"LogicThreshLVCOLD"
#define		LOGIC_THRESH_PTS				(sizeof(LOGIC_THRESH_Data)/sizeof(double))
#define		LOGIC_THRESH_SEQ				"LogicThshSeq"
#define		LOGIC_LV_SEQ					"LogicLVSeq"
#define		LOGIC_LV_HOT_SEQ				"LogicLVHOTSeq"
#define		LOGIC_LV_COLD_SEQ				"LogicLVCOLDSeq"
#define		LOGIC_THRESH_CAPT				"LogicThshCap"

#define		LOGIC_THRESH_WARN				"LogicWarn"
#define		LOGIC_THRESH_WARN_DIAG			"LogicWarnDIAG"
#define		LOGIC_THRESH_WARN_PTS			(sizeof(LOGIC_THRESH_WARN_Data)/sizeof(double))
#define		LOGIC_THRESH_WARN_SEQ			"LogicWarnSeq"
#define		LOGIC_THRESH_WARN_CAPT			"LogicWarnCap"

#define		LSS_OPEN						"LSSopen"
#define		LSS_OPEN_PTS					(sizeof(LSS_OPEN_Data)/sizeof(double))
#define		LSS_OPEN_SEQ					"LSSopenSeq"
#define		LSS_OPEN_CAPT					"LSSopenCap"

// Sense Amp offset calibration time
#define		CSENSE1_OFFSET_CAP				"CSEN1OffCalCap"
#define		CSENSE2_OFFSET_CAP				"CSEN2OffCalCap"
#define		CSENSE3_OFFSET_CAP				"CSEN3OffCalCap"

#define		CSENSE_OFFSET_CAP_100uS_PTS		500
#define		CSENSE_OFFSET_CAP_FINAL_PTS		50
#define		CSENSE_OFFSET_CAP_PTS			CSENSE_OFFSET_CAP_100uS_PTS+CSENSE_OFFSET_CAP_FINAL_PTS
	
// Gate Peak Pullup/Pulldown or max current tests
#define		PEAKI_NUM_CAP_PTS				95		// was 345

struct LINEARITY_DATA
{
	double	m;
	double	b;
	double	max_error;
};

struct	PHASE_MONITOR_THRES_STRUCT
{
	double	SA_rising;
	double	SA_falling;
	double	SB_rising;
	double	SB_falling;
	double	SC_rising;
	double	SC_falling;
};

struct SPU_to_PHASE_SLOPE_DATA_STRUCT
{
	// This structure is setup to calcuate the slope of SPU at 2 different 
	// Vbb levels. Note due to the divider on the DPIN input we can't really
	// test above Vbb=20V. Remember the phase pin voltage thresholds are 
	// fixed at 60.6% and 38.5% of Vbb. The DPINs cannot go above ~7V
	// We may or may not test at 2 different Vbb levels...

	double Vbblo;
	double Vbbhi;
		
	double  DIAG_start_thres;

	double	rising_start_Vbbhi;
	double	rising_stop_Vbbhi;
	double  rising_slope_Vbbhi;			// in V/vS
	double	rising_trig_delay_Vbbhi;	// in nS
	double  rising_trig_delay_Vbbhi_Vstop;

	double	falling_start_Vbbhi;
	double	falling_stop_Vbbhi;
	double  falling_slope_Vbbhi;		// in V/nS
	double	falling_trig_delay_Vbbhi;	// in nS
	double  falling_trig_delay_Vbbhi_Vstop;

	double	rising_start_Vbblo;
	double	rising_stop_Vbblo;
	double  rising_slope_Vbblo;			// in V/uS
	double	rising_trig_delay_Vbblo;	// in nS
	double  rising_trig_delay_Vbblo_Vstop;

	double	falling_start_Vbblo;
	double	falling_stop_Vbblo;
	double  falling_slope_Vbblo;		// in V/uS
	double	falling_trig_delay_Vbblo;	// in nS
	double  falling_trig_delay_Vbblo_Vstop;

};
//}}AFX_DEFINE_ACE_GROUP

#define	TRIM_IDX		2
#define	DEAD_TARGET		940		//nS

#define	NUM_GATES		4

#define	GATE_LO			0
#define GATE_HI			1

#define MEASURE_PRE		0
#define MEASURE_SIM		1
#define MEASURE_POST	2

#define	NO_ABS			FALSE

#define LSB				0
#define MSB				1

#define SIM				2
#define ZAP				3
#define FUSE_OFF		4

#define GAGE_SWITCH		GP9								// Define whatever switch you want to, GP1-GP10 
#define TrialCount		3
#define DeviceCount		30

#define	PULLUP_V		5.5
#define NUM_PHASES		3

#define SUPPLY_CURRENTS		0
#define BOOT				1
#define CHARGEPUMP			2
#define	V5REG				3
#define VREG_BLOCK			4
#define LOGIC_CURRENTS		5
#define LOGIC_THRESH_BLOCK	6
#define RDSON				7
#define TIMING				8
#define PHASE_CURRENT		9
#define VBAT_UV_BLOCK		10
#define UV_BLOCK			11
#define STG_STB				12
#define VDRAIN				13
#define TSD_BLOCK			14

//#define INPUT_CUR_COUNT	 11
#define INPUT_CUR_COUNT	 9 //ama for 3922only

//#define INPUT_CUR_COUNT	 3		// take out the Reset pin, (It is not part of the 4937 datasheet spec.)
#define INPUT_CUR_NOPWM_COUNT	 2		// take out the Reset pin, pwm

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

#pragma warning(disable : 4010 )
// \
#include "PM_891991MH_001_Awg.h"

#define		loopSiteRTM		50	//200 - recommended monitoring frequency

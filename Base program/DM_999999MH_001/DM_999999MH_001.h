
#ifdef METER_PROGRAM
 #pragma message( "Program is being built with per-function \"lwait()\" accumulator and datalog and serial-I/O counters" )
#endif


typedef enum
		{
			A999999							= 1,   
		}	PRODUCT;

typedef enum
		{
			AA								= 1,
			AB,
			AC,
			AD,
			BA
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
			CAS11660							= 11660,	//89333 - 5x5 (ET)
			CAS11693							= 11693,	//89336 - 5x5 (ET)
			CAS11694							= 11694,	//89333 - 4x4 (EC)
			CAS11726							= 11726,	//89336 - 5x5 (ET)
			CAS11727							= 11727		//89336 - 5x5 (ET)
		} CAS;

typedef enum
		{
			INTEGRITY							= 0,
			STATIC_SCAN,
			DYNAMIC_SCAN,
			IDDQ_PRE,
			IDDQ_POST							
		} SCAN_PATTERN_ENUM;


typedef enum
		{
			CONTACT_TESTS							= 1,	
			PRE_CHECK,
			SUPPLY_CURRENT,
			LOGIC_IO_TESTS,
			TRIM_SIMS,
			EE_CHECK,
			TRIM_VALIDATE,
			CHARGE_PUMP_TESTS,
			INTERNAL_REG_TESTS,
			SCAN_TESTS,
			RAM_Verification,
			GATE_DRIVE_TESTS,
			GATE_TIMING_TESTS,
			GATE_UV_TESTS,
			TSD_TESTS,
			RDSON_TESTS,
			VSENSE_TESTS,
			ADC_CHECK_TESTS,
			BEMF_THRESHOLD_TESTS,
			OVER_CURRENT_PROTECTION_TESTS,
			BODY_DIODE_MONITOR_TESTS,
			POWER_LOSS_BRAKE,
			//LOGIC_INPUT_THRESHOLDS,
			POST_CONTACT_TESTS
		} ACTIVE_TEST_FUNC;

typedef enum
		{
			CPU_RAM_CHECK	= 0,
			PDSP_RAM_CHECK	= 1,
			CPU_ROM_CHECK	= 2,
			PDSP_ROM_CHECK	= 3
		} RAM_ROM_CHECKS;


//////////////////////////////////////////////////////////////////////////////
// CDM_999999MH_001:
// See DM_999999MH_001.cpp for the implementation of this class
//
//{{AFX_DEFINE_ACE_GROUP( Datasheet Array Size )
#define DSSIZE 3212
//}}AFX_DEFINE_ACE_GROUP
//{{AFX_ETS_FUNCTION_PROTOTYPES
ETS_PRGFLOW_FUNC VL2_Thresholds_Measurement( int DSIndex, LPCTSTR TestLabel );

ETS_PRGFLOW_FUNC VL1_Thresholds_Measurement( int DSIndex, LPCTSTR TestLabel );

ETS_PRGFLOW_FUNC new_test_1( int DSIndex, LPCTSTR TestLabel );
ETS_PRGFLOW_FUNC new_test_2( int DSIndex, LPCTSTR TestLabel );

ETS_PRGFLOW_FUNC InitTest( int DSIndex, LPCTSTR TestLabel );
ETS_PRGFLOW_FUNC Continuity( int DSIndex, LPCTSTR TestLabel );
ETS_PRGFLOW_FUNC Logic_InputI_OutputV( int DSIndex, LPCTSTR TestLabel );
ETS_PRGFLOW_FUNC Scan( int DSIndex, LPCTSTR TestLabel );
ETS_PRGFLOW_FUNC GateDrive( int DSIndex, LPCTSTR TestLabel );
ETS_PRGFLOW_FUNC GateTiming( int DSIndex, LPCTSTR TestLabel );
ETS_PRGFLOW_FUNC Gate_Stress( int DSIndex, LPCTSTR TestLabel );
ETS_PRGFLOW_FUNC TSD_TW_OT( int DSIndex, LPCTSTR TestLabel );
ETS_PRGFLOW_FUNC EE_Check( int DSIndex, LPCTSTR TestLabel );
ETS_PRGFLOW_FUNC EE_Program( int DSIndex, LPCTSTR TestLabel );
ETS_PRGFLOW_FUNC ADC_Check( int DSIndex, LPCTSTR TestLabel );
ETS_PRGFLOW_FUNC BEMF_Thresh( int DSIndex, LPCTSTR TestLabel );
ETS_PRGFLOW_FUNC RDSon( int DSIndex, LPCTSTR TestLabel );
ETS_PRGFLOW_FUNC VDS_Thresh( int DSIndex, LPCTSTR TestLabel );
ETS_PRGFLOW_FUNC VREG_UVLO( int DSIndex, LPCTSTR TestLabel );
ETS_PRGFLOW_FUNC Trim_Sim( int DSIndex, LPCTSTR TestLabel );
ETS_PRGFLOW_FUNC Supply_Currents( int DSIndex, LPCTSTR TestLabel );
ETS_PRGFLOW_FUNC Trim_Validate( int DSIndex, LPCTSTR TestLabel );
ETS_PRGFLOW_FUNC PreCheck( int DSIndex, LPCTSTR TestLabel );
ETS_PRGFLOW_FUNC PLB( int DSIndex, LPCTSTR TestLabel );
ETS_PRGFLOW_FUNC IPD_DAC( int DSIndex, LPCTSTR TestLabel );
ETS_PRGFLOW_FUNC Sense_Amp( int DSIndex, LPCTSTR TestLabel );
ETS_PRGFLOW_FUNC RAM_ROM_Verf( int DSIndex, LPCTSTR TestLabel );
ETS_PRGFLOW_FUNC SPI_Timing( int DSIndex, LPCTSTR TestLabel );
ETS_PRGFLOW_FUNC I2C_Timing( int DSIndex, LPCTSTR TestLabel );
//}}AFX_ETS_FUNCTION_PROTOTYPES

class CDM_999999MH_001 : public CTestMain
{
public:
    CDM_999999MH_001(PRG_FLOW *UserFlow) : CTestMain(UserFlow) {};
    ~CDM_999999MH_001(){};

//////////////////////////////////////////////////////////////////////////////
// Overridable Functions
//
//  To eliminate the need for any of these functions,
//  Remove their declaration below, as well as the corresponding
//  Function body in the DM_999999MH_001.cpp file
//
    virtual BOOL  UserInit();                   // Called when user starts Application Program
    virtual BOOL  UserExit();                   // Called when user quits Application Program
    virtual BOOL  OnTestStartup();              // Called Before Program Flow Structure Execution
    virtual BOOL  OnTestCompletion();           // Called After Program Flow Structure Execution
    virtual BOOL  OnTestInit();                 // Called before 'GO / QUIT' buttons Displayed
    virtual BOOL  OnTestExit();                 // Called after 'QUIT' button pressed
    virtual BOOL  OnLogData();                  // Called during Data logging
    virtual BOOL  OnFailSite(int site);         // Called during the msFailSite() utility
    virtual int   OnSot(int SotValue);          // Called while waiting for Start Of Test signal
    virtual BOOL  OnUtilError(int errnum);      // Called by the Utilities when an ETS Util Error occurs
    virtual BOOL  OnInterlock(ULONG intlocks);  // Called during the interlock check...
};

//////////////////////////////////////////////////////////////////////////////
//
// ACE Define Block
//
// ETS AceWizard generated define blocks
//
//{{AFX_DEFINE_ACE_GROUP( Unite multipliers )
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
//}}AFX_DEFINE_ACE_GROUP

//{{AFX_DEFINE_ACE_GROUP( Miscellaneous Defines )
															// Appropriate lwait()s to use following close/open commands
															//	regardless of CBIT or GPK/GPM.  Use these definitions, and
#define		T_RELAY_CLOSE					(3 MSEC)		// 	we can do "wholesale" changes to the program based upon
#define		T_RELAY_OPEN					(3 MSEC)		//  actual relay settling time.
#define		T_RELAY_OPEN_CLOSE				T_RELAY_BOTH	// Use one of these "BOTH" definitions if the command is	
#define		T_RELAY_CLOSE_OPEN				T_RELAY_BOTH	//	opening and/or closing OMRONs simultaneously	

#define		T_RELAY_BOTH					(max(T_RELAY_CLOSE,T_RELAY_OPEN))
#define FOR_EACH_SITE(s) \
                for ( (s) = MS_SITE1; (s) < (NUM_SITES); (s)++ ) \
                    if ( msSiteStat( (s) ) )
//}}AFX_DEFINE_ACE_GROUP

#define fastBin()	( GetTestMainVariable( STOP_ON_FAIL ) && msSiteStat( MS_ALL ) )

//{{AFX_DEFINE_ACE_GROUP(Device Parameters)
#define		VBB_NOM							48.0			// Nominal VBB voltage
#define		VBB_MAX							90.0			// Max VBB voltage
#define		VBB_MIN_ENABLED					4.0				// Min VBB enabled operating voltage
#define		VBB_MIN_DISABLED				4.5				// Min VBB disabled operating voltage

#define		DIG_HI_1p8						1.8				// Digital input voltage for 89333/6
#define		DIG_HI_3						3.0				// Digital input voltage for 89510-3
#define		DIG_HI_5						5.0				// Digital input voltage for 89510-5

#define		DIG_LO							0.0				// Digital input voltage for 89333/6

#define		RCV_HI_1p8						1.6				// Digital output voltage for 89333/6
#define		RCV_HI_3						3.1				// Digital output voltage for 89510-3
#define		RCV_HI_5						4.8				// Digital output voltage for 89510-5
#define		RCV_LO_1p8						0.5				// Digital output voltage for 89333/6
#define		RCV_LO_3						0.1				// Digital output voltage for 89510-3
#define		RCV_LO_5						0.1				// Digital output voltage for 89510-5

#define		TM_HI							7.0				// testmode activation on SDI
//}}AFX_DEFINE_ACE_GROUP

#define NUM_SITES 4

//{{AFX_ETS_PRODUCT_DATASHEET_VARIABLES
EXTERN_PDS_VARIABLE( EXTERN_PDS_INT, TestNmbr, "Test Number" );
EXTERN_PDS_VARIABLE( EXTERN_PDS_INT, SubTestNmbr, "Subtest Number" );
EXTERN_PDS_VARIABLE( EXTERN_PDS_CHAR, DLogDesc, "Datalog Description" );
EXTERN_PDS_VARIABLE( EXTERN_PDS_DOUBLE, Hot_Pr_LoLim, "Hot_Probe_Low_Limit" );
EXTERN_PDS_VARIABLE( EXTERN_PDS_DOUBLE, Hot_Pr_HiLim, "Hot_Probe_High_Limit" );
EXTERN_PDS_VARIABLE( EXTERN_PDS_DOUBLE, Room_Pr_LoLim, "Room_Probe_Low_Limit" );
EXTERN_PDS_VARIABLE( EXTERN_PDS_DOUBLE, Room_Pr_HiLim, "Room_Probe_High_Limit" );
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
EXTERN_PDS_VARIABLE( EXTERN_PDS_DOUBLE, HiLim, "High Limit" );
EXTERN_PDS_VARIABLE( EXTERN_PDS_DOUBLE, LoLim, "Low Limit" );
EXTERN_PDS_VARIABLE( EXTERN_PDS_DOUBLE, DFormat, "Data Format" );
EXTERN_PDS_VARIABLE( EXTERN_PDS_CHAR, Units, "Units" );
EXTERN_PDS_VARIABLE( EXTERN_PDS_CHAR, LoFBin, "Low Fail Bin" );
EXTERN_PDS_VARIABLE( EXTERN_PDS_CHAR, HiFBin, "High Fail Bin" );
//}}AFX_ETS_PRODUCT_DATASHEET_VARIABLES

// ********************** HCM	***********************
//{{AFX_DEFINE_ACE_GROUP(HCM Block)
#define		S4_HCM8							8
#define		S4_HCM9							9
#define		S4_HCM10						10
#define		S4_HCM11						11
#define		S3_HCM4							4
#define		S3_HCM5							5
#define		S3_HCM6							6
#define		S3_HCM7							7
#define		S2_HCM0							0
#define		S2_HCM1							1
#define		S2_HCM2							2
#define		S2_HCM3							3
#define		S1_HCM12						12
#define		S1_HCM13						13
#define		S1_HCM14						14
#define		S1_HCM15						15
//#define		S2_HCM1							0
//#define		S2_HCM2							1
//#define		S2_HCM3							2
//#define		S2_HCM4							3
//#define		S3_HCM1							4
//#define		S3_HCM2							5
//#define		S3_HCM3							6
//#define		S3_HCM4							7
//#define		S4_HCM1							8
//#define		S4_HCM2							9
//#define		S4_HCM3							10
//#define		S4_HCM4							11
//#define		S1_HCM1							12
//#define		S1_HCM2							13
//#define		S1_HCM3							14
//#define		S1_HCM4							15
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


/**************************************************************
*                                                             *
*             Pinmap File Header                              *
*             Auto-generated by PinmapGenerator.xlsm v1.1     *
*                                                             *
***************************************************************/


//#define USRBIT0								0
//#define USRBIT1								1
//#define USRBIT2								2
//#define USRBIT3								3
//#define USRBIT4								4
//#define USRBIT5								5
//#define USRBIT6								6
//#define USRBIT7								7
//#define USRBIT8								8
//#define USRBIT9								9
//#define USRBIT10							10
//#define USRBIT11							11
//#define USRBIT12							12
//#define USRBIT13							13
//#define USRBIT14							14
//#define USRBIT15							15
//#define USRBIT16							16
//#define USRBIT17							17
//#define USRBIT18							18
//#define USRBIT19							19
//#define USRBIT20							20
//#define USRBIT21							21
//#define USRBIT22							22
//#define USRBIT23							23
//#define USRBIT24							24
//#define USRBIT25							25
//#define USRBIT26							26
//#define USRBIT27							27
//#define USRBIT28							28
//#define USRBIT29							29
//#define USRBIT30							30
//#define USRBIT31							31
//#define USRBIT32							32
//#define USRBIT33							33
//#define USRBIT34							34
//#define USRBIT35							35
//#define USRBIT36							36
//#define USRBIT37							37
//#define USRBIT38							38
//#define USRBIT39							39
//#define USRBIT40							40
//#define USRBIT41							41
//#define USRBIT42							42
//#define USRBIT43							43
//#define USRBIT44							44
//#define USRBIT45							45
//#define USRBIT46							46
//#define USRBIT47							47
//#define USRBIT48							48
//#define USRBIT49							49
//#define USRBIT51							51
//#define USRBIT52							52
//#define USRBIT53							53
//#define USRBIT54							54
//#define USRBIT55							55
//#define USRBIT63							63


#define SPU0								0
#define SPU1								1
#define SPU2								2
#define	SPU3								3
#define SPU8								8
#define SPU9								9
#define SPU10								10
#define SPU11								11
#define SPU26								26
#define SPU27								27
#define SPU30								30
#define SPU31								31
#define SPU36								36
#define SPU37								37
#define SPU38								38
#define SPU39								39

//{{AFX_DEFINE_ACE_GROUP(mat8x8 resource defines)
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

//}}AFX_DEFINE_ACE_GROUP

//{{AFX_DEFINE_ACE_GROUP(mat_input resource defines)
#define MATIN0								0
#define MATIN1								1
#define MATIN2								2
#define MATIN3								3
#define MATIN4								4
#define MATIN5								5
#define MATIN6								6
#define MATIN7								7
#define MATIN8								8
#define MATIN9								9
#define MATIN10								10
#define MATIN11								11
#define MATIN12								12
#define MATIN13								13
#define MATIN14								14
#define MATIN15								15
//}}AFX_DEFINE_ACE_GROUP

#define APU0                0
#define APU1                1
#define APU2                2
#define APU3                3
#define APU4                4
#define APU5                5
#define APU6                6
#define APU7                7
#define APU8                8
#define APU9                9
#define APU10                10
#define APU11                11
#define APU12                12
#define APU13                13
#define APU14                14
#define APU15                15
#define APU16                16
#define APU17                17
#define APU18                18
#define APU19                19
#define APU20                20
#define APU21                21
#define APU22                22
#define APU23                23
#define APU24                24
#define APU25                25
#define APU26                26
#define APU27                27
#define APU28                28
#define APU29                29
#define APU30                30
#define APU31                31
#define APU32                32
#define APU33                33
#define APU34                34
#define APU35                35
#define APU36                36
#define APU37                37
#define APU38                38
#define APU39                39
#define APU40                40
#define APU41                41
#define APU42                42
#define APU43                43
#define APU44                44
#define APU45                45
#define APU46                46
#define APU47                47
#define APU48                48
#define APU49                49
#define APU50                50
#define APU51                51
#define APU52                52
#define APU53                53
#define APU54                54
#define APU55                55
#define APU56                56
#define APU57                57
#define APU58                58
#define APU59                59
#define APU60                60
#define APU61                61
#define APU62                62
#define APU63                63
#define APU64                64
#define APU65                65
#define APU66                66
#define APU67                67
#define APU68                68
#define APU69                69
#define APU70                70
#define APU71                71
#define APU72                72
#define APU73                73
#define APU74                74
#define APU75                75
#define APU76                76
#define APU77                77
#define APU78                78
#define APU79                79
#define APU80                80
#define APU81                81
#define APU82                82
#define APU83                83
#define APU84                84
#define APU85                85
#define APU86                86
#define APU87                87
#define APU88                88
#define APU89                89
#define APU90                90
#define APU91                91
#define APU92                92
#define APU93                93
#define APU94                94
#define APU95                95

#define QMS0								0
#define QMS1								1
#define QMS2								2
#define QMS3								3
#define QMS4								4
#define QMS5								5
#define QMS6								6
#define QMS7								7

#define HCM0								0
#define HCM1								1
#define HCM2								2
#define HCM3								3
#define HCM4								4
#define HCM5								5
#define HCM6								6
#define HCM7								7
#define HCM8								8
#define HCM9								9
#define HCM10								10
#define HCM11								11
#define HCM12								12
#define HCM13								13
#define HCM14								14
#define HCM15								15

#define MPU88								88
#define MPU89								89
#define MPU90								90
#define MPU91								91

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

//{{AFX_DEFINE_ACE_GROUP(CBIT defines)
#define CBIT_0_LSS1_and_LSS2_FTG																				0  
#define CBIT_1_SPUHS_to_OP_AMP_BUFFER_Input																		1  
#define CBIT_2_SPU_to_OUTA																						2  
#define CBIT_3_SPU_to_OUTB																						3  
#define CBIT_4_SPU_to_OUTC																						4
#define CBIT_5_SPU_to_LSS1																						5
#define CBIT_6_Connect_to_comparator_and_disconnect_DPIN_from_GPBUF												6  
#define CBIT_7_GND_to_SENN_Need_to_close_CBIT_12_as_Well														7  
#define CBIT_8_Disconnect_OUTX_from_buffers_to_use_other_resources												8  
#define CBIT_9_SPU_to_CA																						9  
#define CBIT_10_SPU_to_CB																						10 
#define CBIT_11_SPU_to_CC																						11 
#define CBIT_12_Disconnect_SENP_and_SENN_from_DPINs_and_connect_to_other_resources								12 
#define CBIT_13_Connect_SPULS_to_OUTB_Need_to_close_cbit_8_first												13
#define CBIT_14_Connect_SPULS_to_OUTC_Need_to_close_cbit_8_first												14
#define CBIT_15_Connect_APU_to_FG_and_disconnect_FGBUF															15
#define CBIT_16_Connect_APU_to_nFLT_and_disconnect_nFLTBUF														16
#define CBIT_17_Connect_25K_Resistor_to_1ROSC																	17 
#define CBIT_18_Connect_APU_to_ROSC_and_disconnect_DPIN															18 
#define CBIT_19_Connect_NC0BUF_to_NC0_and_Disconnect_APU_and_Connect_QMS_to_nFLT_if_CBIT_16_is_on				19 
#define CBIT_20_Connect_QMS_to_NC0																				20
#define CBIT_21_Connect_NC1Buffer_to_NC1_and_disconnect_APU														21 
#define CBIT_22_Connect_QMS_to_NC1																				22 
#define CBIT_23_Connect_NC2Buffer_to_NC2_and_disconnect_APU														23 
#define CBIT_24_Connect_QMS_to_NC2																				24 
#define CBIT_25_Connect_APU_to_CS_and_disconnect_DPIN															25 
#define CBIT_26_Connect_APU_to_MOSI_and_disconnect_DPIN															26 
#define CBIT_27_Connect_VREF_and_VREG_to_DPINs																	27 
#define CBIT_28_Disconnect_OP_AMP_Loop_and_connect_to_SENP_and_SENN												28 
#define CBIT_29_Connect_QMS_to_OUTA																				29 
#define CBIT_30_Connect_QMS_to_OUTB																				30 
#define CBIT_31_Connect_QMS_to_OUTC																				31 
#define CBIT_32_Connect_to_comparator_and_disconnect_DPIN_from_nFLTBUF											32
#define CBIT_33_Connect_a_100Ohm_resistor_between_SENP_and_SENN													33 
#define CBIT_34_Connect_APUs_to_CA_CB_and_CC																	34 
#define CBIT_35_Connect_SPU_to_VREG																				35
#define CBIT_36_Connect_VBB1_to_22uF_Cap_Disconnect_VBB1_From_VBB2												36 
#define CBIT_37_Disconnect_LSS1_from_LSS_2																		37
#define CBIT_38_Connect_APU_to_Unconnected_Pins_to_check_for_shorts												38 
#define CBIT_39_Connect_SPUs_to_input_buffers_and_QMS_to_the_buffers											39 
#define CBIT_40_Connect_QMS_to_output_of_the_differential_OP_AMP												40 
#define CBIT_41_Connect_APU_to_PWM																				41
#define CBIT_42_Connect_SPU_to_OUTA																				42
#define CBIT_43_Connect_SPU_to_OUTB																				43
#define CBIT_44_Connect_SPU_to_OUTC																				44 
#define CBIT_45_Connect_to_comparator_and_disconnect_DPIN_from_NC0BUF											45
#define CBIT_46_Connect_to_comparator_and_disconnect_DPIN_from_NC1BUF											46 
#define CBIT_47_Connect_output_of_differential_OP_AMP_to_PWM													47 
#define CBIT_48_Connect_APU_To_OP_AMP_Loop_And_connect_SPU_to_OUTA												48 
#define CBIT_49_Connect_VREF_and_VREG_to_GND																	49 
#define CBIT_50_Connect_to_comparator_and_disconnect_DPIN_from_NC2BUF											50 
#define CBIT_51_Connect_SPU_to_VBB2_and_SPU_to_LSS2_and_APU_to_OUTA												51 
#define CBIT_52_Connect_APU_to_VBB2_and_QMS_to_LSS2_and_APU_to_OUTB												52 
#define CBIT_53_Connect_QMS_to_VBB2_and_APU_to_OUTC																53 
#define CBIT_54_Connect_SPU_to_VBB																				54 
#define CBIT_55_Connect_QMS_to_OP_AMP_Loop																		55 
#define CBIT_56_Connect_APU_to_lower_input_of_OP_AMP_loop														56
#define CBIT_57_Connect_to_comparator_and_disconnect_DPIN_from_OUTABUF											57
#define CBIT_58_Connect_to_comparator_and_disconnect_DPIN_from_OUTBBUF											58
#define CBIT_59_Connect_to_comparator_and_disconnect_DPIN_from_OUTCBUF											59
#define CBIT_60_Connect_APU_to_FG_and_or_nFLT																	60
#define CBIT_61_Spare_Relay																						61
#define CBIT_62_Connect_APU_to_SENN_and_APU_to_SENP																62
#define CBIT_63_GPR_EN_GP_K63																					63
//}}AFX_DEFINE_ACE_GROUP

//{{AFX_DEFINE_ACE_GROUP( GPM Defines )
#define		GPM1_Connect_SPU_to_MOSI									GPM1
#define		GPM2_Connect_SPU_to_CS										GPM2
#define		GPM3_Connect_SPU_to_nFLT									GPM3
#define		GPM4_Connect_SPU_to_FG										GPM4
#define		GPM5_Connect_MPU_to_PWM										GPM5
#define		GPM6_Unused													GPM6
#define		GPM7_Unused													GPM7
#define		GPM8_Unused													GPM8
#define		GPM9_Unused													GPM9
#define		GPM10_Unused												GPM10
#define		GPM11_Unused												GPM11
#define		GPM12_Unused												GPM12
#define		GPM13_Unused												GPM13
#define		GPM14_Unused												GPM14
#define		GPM15_Unused												GPM15
#define		GPM16_Unused												GPM16
#define		GPM17_Unused												GPM17
#define		GPM18_Unused												GPM18
#define		GPM19_Unused												GPM19
#define		GPM20_Unused												GPM20
#define		GPM21_Unused												GPM21
#define		GPM22_Unused												GPM22
#define		GPM23_Unused												GPM23
#define		GPM24_Unused												GPM24
#define		GPM25_Unused												GPM25
#define		GPM26_Unused												GPM26
#define		GPM27_Unused												GPM27
#define		GPM28_Unused												GPM28
#define		GPM29_Unused												GPM29
#define		GPM30_Unused												GPM30
#define		GPM31_Unused												GPM31
#define		GPM32_Unused												GPM32
//}}AFX_DEFINE_ACE_GROUP	

//{{AFX_DEFINE_ACE_GROUP( GPK Defines )
#define		GPK1_GPBUF_FGBUF_OUTXBUF									GPK1
#define		GPK2_GPBUF_OUTABUF_OUTXBUF									GPK2	
#define		GPK3_GPBUF_OUTBBUF_OUTCBUF									GPK3
#define		GPK4_Connect_APU_to_OUTA									GPK4 
#define		GPK5_Connect_APU_to_OUTB									GPK5 
#define		GPK6_Connect_APU_to_OUTC									GPK6 
#define		GPK7_Connect_SPU_to_VBB1									GPK7 
#define		GPK8_Unused													GPK8 //Unused Currently
#define		GPK9_Unused													GPK9 //Unused Currently
#define		GPK10_Unused												GPK10 //Unused Currently
#define		GPK11_Unused												GPK11 //Unused Currently
#define		GPK12_Unused												GPK12 //Unused Currently
#define		GPK13_Unused												GPK13 //Unused Currently
#define		GPK14_Unused												GPK14 //Unused Currently
#define		GPK15_MPU88_90_HIGHSIDE_HCM13_5_LOWSIDE_HCM13_5				GPK15
#define		GPK16_MPU88_90_HIGHSIDE_HCM15_7_LOWSIDE_HCM15_7				GPK16
#define		GPK17_MPU89_91_HIGHSIDE_HCM1_8_LOWSIDE_HCM1_8				GPK17
#define		GPK18_MPU89_91_HIGHSIDE_HCM3_11_LOWSIDE_HCM3_11				GPK18	
#define		GPK19_MPUL88_90_to_GND_or_DIF								GPK19
#define		GPK20_MPUL89_91_to_GND_or_DIF								GPK20
#define		GPK21_QMSL0_4_to_GND_or_DIF									GPK21
#define		GPK22_SPUL0_26_to_GND_or_DIF								GPK22
#define		GPK23_SPUL1_27_to_GND_or_DIF								GPK23
#define		GPK24_QMSL2_6_to_GND_or_DIF									GPK24
#define		GPK25_SPUL2_30_to_GND_or_DIF								GPK25
#define		GPK26_SPUL3_31_to_GND_or_DIF								GPK26
#define		GPK27_QMSL1_5_to_GND_or_DIF									GPK27
#define		GPK28_SPUL8_36_to_GND_or_DIF								GPK28
#define		GPK29_SPUL9_37_to_GND_or_DIF								GPK29
#define		GPK30_QMSL3_7_to_GND_or_DIF									GPK30
#define		GPK31_SPUL10_38_to_GND_or_DIF								GPK31
#define		GPK32_SPUL11_39_to_GND_or_DIF								GPK32
//}}AFX_DEFINE_ACE_GROUP	

//{{AFX_DEFINE_ACE_GROUP(Site 1 defines)
#define VREF_APU0_S1													APU0
#define VREG_APU1_S1													APU1
#define PWM_APU2_S1														APU2
#define FG_APU3_S1														APU3
#define nFLT_APU4_S1													APU4
#define ROSC_APU5_S1													APU5
#define NC0_APU6_S1														APU6
#define NC1_APU7_S1														APU7
#define NC2_APU8_S1														APU8
#define CS_APU9_S1														APU9
#define MOSI_OUTA_APU10_S1												APU10
#define LSCOMPIN_OUTB_APU11_S1											APU11
#define SENP_OUTC_APU12_S1												APU12
#define SENN_APU13_S1													APU13
#define OUTA_APU14_S1													APU14
#define OUTB_APU15_S1													APU15
#define OUTC_APU16_S1													APU16
#define CA_APU17_S1														APU17
#define CB_APU18_S1														APU18
#define CC_UNCONNECT_APU19_S1											APU19
#define LSCOMPIN_APU20_S1												APU20
#define LOOP_APU21_S1													APU21
#define LOOPLS_APU22_S1													APU22
#define VBB2_NFLT_FG_APU23_S1											APU23

#define MOSI_SPU0_S1													SPU0
#define OPAMP_Inputs_SPU0_S1											SPU0
#define SENP_SPU0_S1													SPU0 //MTX0
#define SENN_SPU0_S1													SPU0 //MTX1
#define CS_SPU1_S1														SPU1
#define VBB1_SPU1_S1													SPU1
#define VBB2_SPU2_S1													SPU2
#define LSS2_SPU2_S1													SPU2
#define VREG_SPU2_S1													SPU2
#define nFLT_SPU2_S1													SPU2
#define CB_SPU2_S1														SPU2 //MTX2
#define CC_SPU2_S1														SPU2 //MTX3
#define FG_SPU3_S1														SPU3
#define OUTA_SPU3_S1													SPU3
#define OUTB_SPU3_S1													SPU3
#define OUTC_SPU3_S1													SPU3
#define GLC_SPU3_S1														SPU3
#define CA_SPU3_S1														SPU3
#define CB_SPU3_S1														SPU3
#define CC_SPU3_S1														SPU3
#define VBB2_SPU3_S1													SPU3
#define LSS1_SPU3_S1													SPU3

#define MPU_S1															MPU88

#define	QMSA_S1															QMS0
#define	QMSB_S1															QMS2

// MTX in
#define		MTXI0_S1													MTX0
#define		MTXI1_S1													MTX1
#define		MTXI2_S1													MTX2
#define		MTXI3_S1													MTX3
// MTX out	
#define		MTXO0_S1													MTX0	
#define		MTXO1_S1													MTX1	
#define		MTXO2_S1													MTX2	
#define		MTXO3_S1													MTX3	

//}}AFX_DEFINE_ACE_GROUP

//{{AFX_DEFINE_ACE_GROUP(Site 2 defines)		
#define VREF_APU0_S2													APU24
#define VREG_APU1_S2													APU25
#define PWM_APU2_S2														APU26
#define FG_APU3_S2														APU27
#define nFLT_APU4_S2													APU28
#define ROSC_APU5_S2													APU29
#define NC0_APU6_S2														APU30
#define NC1_APU7_S2														APU31
#define NC2_APU8_S2														APU32
#define CS_APU9_S2														APU33
#define MOSI_OUTA_APU10_S2												APU34
#define LSCOMPIN_OUTB_APU11_S2											APU35
#define SENP_OUTC_APU12_S2												APU36
#define SENN_APU13_S2													APU37
#define OUTA_APU14_S2													APU38
#define OUTB_APU15_S2													APU39
#define OUTC_APU16_S2													APU40
#define CA_APU17_S2														APU41
#define CB_APU18_S2														APU42
#define CC_UNCONNECT_APU19_S2											APU43
#define LSCOMPIN_APU20_S2												APU44
#define LOOP_APU21_S2													APU45
#define LOOPLS_APU22_S2													APU46
#define VBB2_NFLT_FG_APU23_S2											APU47

#define MOSI_SPU8_S2													SPU8
#define OPAMP_Inputs_SPU8_S2											SPU8
#define SENP_SPU8_S2													SPU8 //MTX0
#define SENN_SPU8_S2													SPU8 //MTX1
#define CS_SPU9_S2														SPU9
#define VBB1_SPU9_S2													SPU9
#define VBB2_SPU10_S2													SPU10
#define LSS2_SPU10_S2													SPU10
#define VREG_SPU10_S2													SPU10
#define nFLT_SPU10_S2													SPU10
#define CB_SPU10_S2														SPU10 //MTX2
#define CC_SPU10_S2														SPU10 //MTX3
#define FG_SPU11_S2														SPU11
#define OUTA_SPU11_S2													SPU11
#define OUTB_SPU11_S2													SPU11
#define OUTC_SPU11_S2													SPU11
#define GLC_SPU11_S2													SPU11
#define CA_SPU11_S2														SPU11
#define CB_SPU11_S2														SPU11
#define CC_SPU11_S2														SPU11
#define VBB2_SPU11_S2													SPU11
#define LSS1_SPU11_S2													SPU11

#define MPU_S2															MPU89

#define	QMSA_S2															QMS1
#define	QMSB_S2															QMS3

// MTX in
#define		MTXI0_S2													MTX4
#define		MTXI1_S2													MTX5
#define		MTXI2_S2													MTX6
#define		MTXI3_S2													MTX7
// MTX out	
#define		MTXO0_S2													MTX4	
#define		MTXO1_S2													MTX5	
#define		MTXO2_S2													MTX6	
#define		MTXO3_S2													MTX7	


//}}AFX_DEFINE_ACE_GROUP

//{{AFX_DEFINE_ACE_GROUP(Site 3 defines)        
#define VREF_APU0_S3													APU48
#define VREG_APU1_S3													APU49
#define PWM_APU2_S3														APU50
#define FG_APU3_S3														APU51
#define nFLT_APU4_S3													APU52
#define ROSC_APU5_S3													APU53
#define NC0_APU6_S3														APU54
#define NC1_APU7_S3														APU55
#define NC2_APU8_S3														APU56
#define CS_APU9_S3														APU57
#define MOSI_OUTA_APU10_S3												APU58
#define LSCOMPIN_OUTB_APU11_S3											APU59
#define SENP_OUTC_APU12_S3												APU60
#define SENN_APU13_S3													APU61
#define OUTA_APU14_S3													APU62
#define OUTB_APU15_S3													APU63
#define OUTC_APU16_S3													APU64
#define CA_APU17_S3														APU65
#define CB_APU18_S3														APU66
#define CC_UNCONNECT_APU19_S3											APU67
#define LSCOMPIN_APU20_S3												APU68
#define LOOP_APU21_S3													APU69
#define LOOPLS_APU22_S3													APU70
#define VBB2_NFLT_FG_APU23_S3											APU71

#define MOSI_SPU26_S3													SPU26
#define OPAMP_Inputs_SPU26_S3											SPU26
#define SENP_SPU26_S3													SPU26 //MTX0
#define SENN_SPU26_S3													SPU26 //MTX1
#define CS_SPU27_S3														SPU27
#define VBB1_SPU27_S3													SPU27
#define VBB2_SPU30_S3													SPU30
#define LSS2_SPU30_S3													SPU30
#define VREG_SPU30_S3													SPU30
#define nFLT_SPU30_S3													SPU30
#define CB_SPU30_S3														SPU30 //MTX2
#define CC_SPU30_S3														SPU30 //MTX3
#define FG_SPU31_S3														SPU31
#define OUTA_SPU31_S3													SPU31
#define OUTB_SPU31_S3													SPU31
#define OUTC_SPU31_S3													SPU31
#define GLC_SPU31_S3													SPU31
#define CA_SPU31_S3														SPU31
#define CB_SPU31_S3														SPU31
#define CC_SPU31_S3														SPU31
#define VBB2_SPU31_S3													SPU31
#define LSS1_SPU31_S3													SPU31

#define MPU_S3															MPU90


#define	QMSA_S3															QMS4
#define	QMSB_S3															QMS6

// MTX in
#define		MTXI0_S3													MTX8
#define		MTXI1_S3													MTX9
#define		MTXI2_S3													MTX10
#define		MTXI3_S3													MTX11
// MTX out	
#define		MTXO0_S3													MTX8	
#define		MTXO1_S3													MTX9	
#define		MTXO2_S3													MTX10	
#define		MTXO3_S3													MTX11	


//}}AFX_DEFINE_ACE_GROUP

//{{AFX_DEFINE_ACE_GROUP(Site 4 defines)        
#define VREF_APU0_S4													APU72
#define VREG_APU1_S4													APU73
#define PWM_APU2_S4														APU74
#define FG_APU3_S4														APU75
#define nFLT_APU4_S4													APU76
#define ROSC_APU5_S4													APU77
#define NC0_APU6_S4														APU78
#define NC1_APU7_S4														APU79
#define NC2_APU8_S4														APU80
#define CS_APU9_S4														APU81
#define MOSI_OUTA_APU10_S4												APU82
#define LSCOMPIN_OUTB_APU11_S4											APU83
#define SENP_OUTC_APU12_S4												APU84
#define SENN_APU13_S4													APU85
#define OUTA_APU14_S4													APU86
#define OUTB_APU15_S4													APU87
#define OUTC_APU16_S4													APU88
#define CA_APU17_S4														APU89
#define CB_APU18_S4														APU90
#define CC_UNCONNECT_APU19_S4											APU91
#define LSCOMPIN_APU20_S4												APU92
#define LOOP_APU21_S4													APU93
#define LOOPLS_APU22_S4													APU94
#define VBB2_NFLT_FG_APU23_S4											APU95

#define MOSI_SPU36_S4													SPU36
#define OPAMP_Inputs_SPU36_S4											SPU36
#define SENP_SPU36_S4													SPU36 //MTX0
#define SENN_SPU36_S4													SPU36 //MTX1
#define CS_SPU37_S4														SPU37
#define VBB1_SPU37_S4													SPU37
#define VBB2_SPU38_S4													SPU38
#define LSS2_SPU38_S4													SPU38
#define VREG_SPU38_S4													SPU38
#define nFLT_SPU38_S4													SPU38
#define CB_SPU38_S4														SPU38 //MTX2
#define CC_SPU38_S4														SPU38 //MTX3
#define FG_SPU39_S4														SPU39
#define OUTA_SPU39_S4													SPU39
#define OUTB_SPU39_S4													SPU39
#define OUTC_SPU39_S4													SPU39
#define GLC_SPU39_S4													SPU39
#define CA_SPU39_S4														SPU39
#define CB_SPU39_S4														SPU39
#define CC_SPU39_S4														SPU39
#define VBB2_SPU39_S4													SPU39
#define LSS1_SPU39_S4													SPU39

#define MPU_S4															MPU91

#define	QMSA_S4															QMS5
#define	QMSB_S4															QMS7

// MTX in
#define		MTXI0_S4													MTX12
#define		MTXI1_S4													MTX13
#define		MTXI2_S4													MTX14
#define		MTXI3_S4													MTX15
// MTX out
#define		MTXO0_S4													MTX12
#define		MTXO1_S4													MTX13
#define		MTXO2_S4													MTX14	
#define		MTXO3_S4													MTX15	

//}}AFX_DEFINE_ACE_GROUP


//{{AFX_DEFINE_ACE_GROUP(resource group defines)
#define VREF_APU0_GP													1024  //set for probe
#define VREG_APU1_GP													1025  //set for probe
#define PWM_APU2_GP														1026  //set for probe
#define FG_APU3_GP														1027  //set for probe
#define nFLT_APU4_GP													1028  //set for probe
#define ROSC_APU5_GP													1029  //set for probe
#define NC0_APU6_GP														1030  //set for probe
#define NC1_APU7_GP														1031  //set for probe
#define NC2_APU8_GP														1032  //set for probe
#define CS_APU9_GP														1033  //set for probe
#define MOSI_OUTA_APU10_GP												1034  //set for probe
#define LSCOMPIN_OUTB_APU11_GP											1035  //set for probe
#define SENP_OUTC_APU12_GP												1036  //set for probe
#define SENN_APU13_GP													1037  //set for probe
#define OUTA_APU14_GP													1038  //set for probe
#define OUTB_APU15_GP													1039  //set for probe
#define OUTC_APU16_GP													1040  //set for probe
#define CA_APU17_GP														1041  //set for probe
#define CB_APU18_GP														1042  //set for probe
#define CC_UNCONNECT_APU19_GP											1043  //set for probe
#define LSCOMPIN_APU20_GP												1044  //set for probe
#define LOOP_APU21_GP													1045  //set for probe
#define LOOPLS_APU22_GP													1046  //set for probe
#define VBB2_NFLT_FG_APU23_GP											1047  //set for probe

#define MOSI_SPU0_GP													SPU0
#define OPAMP_Inputs_SPU0_GP											SPU0
#define SENP_SPU0_GP													SPU0 //MTX0
#define SENN_SPU0_GP													SPU0 //MTX1
#define CS_SPU1_GP														SPU1
#define VBB1_SPU1_GP													SPU1
#define VBB2_SPU2_GP													SPU2
#define LSS2_SPU2_GP													SPU2
#define VREG_SPU2_GP													SPU2
#define nFLT_SPU2_GP													SPU2
#define CB_SPU2_GP														SPU2 //MTX2
#define CC_SPU2_GP														SPU2 //MTX3
#define FG_SPU3_GP														SPU3
#define OUTA_SPU3_GP													SPU3
#define OUTB_SPU3_GP													SPU3
#define OUTC_SPU3_GP													SPU3
#define GLC_SPU3_GP														SPU3
#define CA_SPU3_GP														SPU3
#define CB_SPU3_GP														SPU3
#define CC_SPU3_GP														SPU3
#define VBB2_SPU3_GP													SPU3
#define LSGP_SPU3_GP													SPU3						

#define	GHx_APU_GP								1072
#define	GLx_APU_GP								1073
#define	Gxx_APU_GP								1074
#define	Sx_APU_GP								1075
#define	Cx_APU_GP								1076

#define	LOGIC_IN_APU_GP							1077
#define LOGIC_OUT_APU_GP						1078
#define	LOGIC_All_APU_GP						1079
#define	LOGIC_PWM_SENN_nFLT_APU_GP				1080



#define SA_SPUA_GP								1048 //SPU0
#define VBB1_SPU_GP								1049 //SPU1
#define VBB_VREG_SPU_GP							1050 //SPU2
#define CX_LSS_VBB2_OUTX_SPU_GP					1051 //SPU3

// The MPU group
#define MPU_GP									1100
	
// QMS Groups
#define	QMSA_GP									700	
#define	QMSB_GP									701	

#define	nFLT_QMSB_GP							702	

#define	QMSall_GP								703	

// The QTMU group
#define	QTMU_GP									750				

// Contact groups
#define	CONTACT_APU								1101
#define	CONTACT_EVEN_APU						1102
#define	CONTACT_ODD_APU							1103
#define	CONTACT_Sx								1104
#define	CONTACT_GHx								1114

// Resource groups
#define	APU_Gx_GP								1105
#define	APU_Sx_GP								1106
#define	LOGIC_INPUT_APU_GP						1107
#define	LOGIC_INOUT_APU_GP						1108
#define SX_SPU_GP								1109
#define OUTX_APU_GP								1110

//  MATRIX IN
#define	MTXI0_GP								900
#define	MTXI1_GP								901
#define	MTXI2_GP								902
#define	MTXI3_GP								903

//  MATRIX OUT
#define	MTXO0_GP								600		
#define	MTXO1_GP								601		
#define	MTXO2_GP								602		
#define	MTXO3_GP								603		

// HCM Groups											
#define	MPUH_HCM12_GP							1225
#define	MPU_HCM13_GP							1226
#define	MPUH_HCM14_GP							1227
#define	MPU_HCM15_GP							1228
//}}AFX_DEFINE_ACE_GROUP

#define	CONT_APU_GP_EVEN_CNT					10
#define	CONT_APU_GP_ODD_CNT						12
#define	CONT_SPU_GP_EVEN_CNT					2
#define	NUM_MTX_SPUS							2


//{{AFX_DEFINE_ACE_GROUP(GP Switches)
// GP Switch uses...
#define		Enable_Shove					GP1
#define		Force_Trim						GP2
#define		Force_EE_Break_In				GP3
#define		New_DUT_ID						GP4
#define		EnableBoardDiags				GP5
#define		PLOT_GRAPHS						GP6
#define		CHARACTERIZATION				GP7
#define		FORCE_SIM						GP8
#define		SET_FAKE_METADATA_FT			GP9
#define		PROBE_GRnR						GP10
//}}AFX_DEFINE_ACE_GROUP


// Master-clock/resource frequencies...
#define		FREQ_100KHZ						100000			// 100 KHz
#define		FREQ_200KHZ						200000			// 200 KHz
#define		MASTER_CLOCK_FREQ_50MHZ			50000000		// 50 MHz
#define		MASTER_CLOCK_FREQ_25MHZ			25000000		// 25 MHz
#define		MASTER_CLOCK_FREQ_20MHZ			20000000		// 20 MHz
#define		FREQ_500HZ						500				// 500 Hz
#define		FREQ_50KHZ						50000			// 50 KHz
#define		FREQ_10KHZ						10000			// 10 KHz
#define		FREQ_100KHZ						100000			// 100 KHz
#define		FREQ_400KHZ						400000			// 400 KHz
#define		FREQ_500KHZ						500000			// 500 KHz
#define		FREQ_1MHZ						1000000			// 1 MHz
#define		FREQ_2p5MHZ						2500000			// 2.5 MHz
#define		FREQ_5MHZ						5000000			// 5 MHz
#define		FREQ_7p5MHZ						7500000			// 7.5 MHz
#define		FREQ_10MHZ						10000000		// 10 MHz
#define		FREQ_11MHZ						11000000		// 11 MHz
#define		FREQ_11p5MHZ					11500000		// 11.5 MHz
#define		FREQ_12MHZ						12000000		// 12 MHz
#define		FREQ_12p5MHZ					12500000		// 12.5 MHz
#define		FREQ_15MHZ						15000000		// 15 MHz
#define		FREQ_50MHz						50000000		// 50 MHz
#define 	DIVIDER_100KHZ					long(MASTER_CLOCK_FREQ_50MHZ / (100 KHZ))
#define 	DIVIDER_200KHZ					long(MASTER_CLOCK_FREQ_50MHZ / (200 KHZ))

#define		ERROR_COLOR						RGB(255, 150, 100)
#define		WARNING_COLOR				YEL
#define		TEXT_COLOR					I_WHT

enum	plotIDs_e
{
	PLACEHOLDER = 0,

	NUM_PLOTS,
};

#define	MAX_PLOTS	16	// maximum number of plot choices (max PopupSwitchDialog() entry count)

// Some helpful function-name replacements...
#define		strimatch(a,b)				!_stricmp((a),(b))

#define		inrange(l,r,h)					((l)<=(r) && (r)<=(h))

//Powerdown Ramp to avoid spikes on RDSON
//
	#define		Ramp_Powerdown_AWG					"Ramp_Powerdown_AWG"
	#define		Ramp_Powerdown_10V_AWG				"Ramp_Powerdown_10V_AWG"
	#define		Ramp_Powerdown_100V_AWG				"Ramp_Powerdown_100V_AWG"

	#define		Ramp_Powerdown_SEQ					"Ramp_Powerdown_SEQ"
	#define		Ramp_Powerdown_10V_SEQ				"Ramp_Powerdown_10V_SEQ"
	#define		Ramp_Powerdown_100V_SEQ				"Ramp_Powerdown_100V_SEQ"

//Raise Voltage from 12V to 38V to try and stop VREG from railing
	#define		Ramp_Voltage_12V_to_38V_AWG			"Ramp_Voltage_12V_to_38V_AWG"

	#define		Ramp_Voltage_12V_to_38V_SEQ			"Ramp_Voltage_12V_to_38V_SEQ"

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Test Function defines for AWG and captured data
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//
//TRIM SIMS
	#define		TSD_Ramp_AWG					"TSD_Ramp_AWG"

	#define		TSD_Ramp_SEQ					"TSD_Ramp_SEQ"

//SUPPLY_CURRENTS

	// Sleep Enter and Exit Tests
	#define		Sleep_Enter_AWG			"Sleep_Enter_AWG"
	#define		Sleep_Exit_AWG			"Sleep_Exit_AWG"

	#define		Sleep_Enter_SEQ			"Sleep_Enter_SEQ"
	#define		Sleep_Exit_SEQ			"Sleep_Exit_SEQ"

	// VPOS Tests
	#define		VPOS_RAMP_UP_AWG				"VPOS_RAMP_UP_AWG"
	#define		VPOS_RAMP_DOWN_AWG				"VPOS_RAMP_DOWN_AWG"

	#define		VPOS_RAMP_UP_SEQ				"VPOS_RAMP_UP_SEQ"
	#define		VPOS_RAMP_DOWN_SEQ				"VPOS_RAMP_DOWN_SEQ"

	// Startup Test
	#define		Powerup_AWG						"Powerup_AWG"
	#define		Powerup_SEQ						"Powerup_SEQ"

	// VREF Ramp
	#define		VREF_Ramp_AWG						"VREF_Ramp_AWG"
	#define		VREF_Ramp_SEQ						"VREF_Ramp_SEQ"

	// VBB OverVoltage
	#define		OverVoltage_19_AWG				"OverVoltage_19_AWG"
	#define		OverVoltage_28_AWG				"OverVoltage_28_AWG"
	#define		OverVoltage_32_AWG				"OverVoltage_32_AWG"
	#define		OverVoltage_36_AWG				"OverVoltage_36_AWG"

	#define		OverVoltage_19_SEQ				"OverVoltage_19_SEQ"
	#define		OverVoltage_28_SEQ				"OverVoltage_28_SEQ"
	#define		OverVoltage_32_SEQ				"OverVoltage_32_SEQ"
	#define		OverVoltage_36_SEQ				"OverVoltage_36_SEQ"

	//VBB UnderVoltage
	#define		UnderVoltage_4p1V_FALL_AWG		"UnderVoltage_4p1V_FALL_AWG"
	#define		UnderVoltage_4p1V_RISE_AWG		"UnderVoltage_4p1V_RISE_AWG"
	#define		UnderVoltage_7p2V_FALL_AWG		"UnderVoltage_7p2V_FALL_AWG"
	#define		UnderVoltage_7p2V_RISE_AWG		"UnderVoltage_7p2V_RISE_AWG"

	#define		UnderVoltage_4p1V_FALL_SEQ		"UnderVoltage_4p1V_FALL_SEQ"
	#define		UnderVoltage_4p1V_RISE_SEQ		"UnderVoltage_4p1V_RISE_SEQ"
	#define		UnderVoltage_7p2V_FALL_SEQ		"UnderVoltage_7p2V_FALL_SEQ"
	#define		UnderVoltage_7p2V_RISE_SEQ		"UnderVoltage_7p2V_RISE_SEQ"

	//VREG UnderVoltage
	#define		VREG_UnderVoltage_4p5V_AWG		"VREG_UnderVoltage_4p5V_AWG"
	#define		VREG_UnderVoltage_AWG			"VREG_UnderVoltage_AWG"
	#define		VREG_UnderVoltage_Rise_AWG		"VREG_UnderVoltage_Rise_AWG"

	#define		VREG_UnderVoltage_4p5V_SEQ		"VREG_UnderVoltage_4p5V_SEQ"
	#define		VREG_UnderVoltage_SEQ			"VREG_UnderVoltage_SEQ"
	#define		VREG_UnderVoltage_Rise_SEQ		"VREG_UnderVoltage_Rise_SEQ"

	//VREF UnderVoltage
	#define		VREF_UnderVoltage_AWG			"VREF_UnderVoltage_AWG"
	#define		VREF_UnderVoltage_RISE_AWG		"VREF_UnderVoltage_RISE_AWG"

	#define		VREF_UnderVoltage_SEQ			"VREF_UnderVoltage_SEQ"
	#define		VREF_UnderVoltage_RISE_SEQ		"VREF_UnderVoltage_RISE_SEQ"

	//VREF UnderVoltage
	#define		Bootstrap_UnderVoltage_AWG		"Bootstrap_UnderVoltage_AWG"

	#define		Bootstrap_UnderVoltage_SEQ		"Bootstrap_UnderVoltage_SEQ"

	//VREG Debug
	#define		VREG_Current_Load_AWG			"VREG_Current_Load_AWG"
	#define		VREG_Voltage_AWG				"VREG_Voltage_AWG"

	#define		VREG_Voltage_SEQ				"VREG_Voltage_SEQ"
	#define		VREG_Current_Load_SEQ			"VREG_Current_Load_SEQ"

	//V3p3_UV
	#define		V3p3_UV_VBB_RAMP_AWG			"V3p3_UV_VBB_RAMP_AWG"
	#define		V3p3_UV_VBB_RAMP_NEW_AWG		"V3p3_UV_VBB_RAMP_NEW_AWG"

	#define		V3p3_UV_VBB_RAMP_SEQ			"V3p3_UV_VBB_RAMP_SEQ"
	#define		V3p3_UV_VBB_RAMP_NEW_SEQ		"V3p3_UV_VBB_RAMP_NEW_SEQ"

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//
//	BEMF

	#define		BEMF_5V_AWG						"BEMF_5V_AWG"
	#define		BEMF_6p5V_AWG					"BEMF_6p5V_AWG"
	#define		BEMF_20V_AWG					"BEMF_20V_AWG"

	#define		BEMF_5V_SEQ						"BEMF_5V_SEQ"
	#define		BEMF_6p5V_SEQ					"BEMF_6p5V_SEQ"
	#define		BEMF_20V_SEQ					"BEMF_20V_SEQ"

	#define		BEMF_5V_PROP_DELAY_AWG			"BEMF_5V_PROP_DELAY_AWG"
	#define		BEMF_6p5V_PROP_DELAY_AWG		"BEMF_6p5V_PROP_DELAY_AWG"
	#define		BEMF_20V_PROP_DELAY_AWG			"BEMF_20V_PROP_DELAY_AWG"

	#define		BEMF_5V_PROP_DELAY_SEQ			"BEMF_5V_PROP_DELAY_SEQ"
	#define		BEMF_6p5V_PROP_DELAY_SEQ		"BEMF_6p5V_PROP_DELAY_SEQ"
	#define		BEMF_20V_PROP_DELAY_SEQ			"BEMF_20V_PROP_DELAY_SEQ"

	#define		BEMF_5V_PROP_DELAY_SPU_RISE_AWG			"BEMF_5V_PROP_DELAY_SPU_RISE_AWG"
	#define		BEMF_6p5V_PROP_DELAY_SPU_RISE_AWG		"BEMF_6p5V_PROP_DELAY_SPU_RISE_AWG"
	#define		BEMF_20V_PROP_DELAY_SPU_RISE_AWG		"BEMF_20V_PROP_DELAY_SPU_RISE_AWG"
	#define		BEMF_5V_PROP_DELAY_SPU_FALL_AWG			"BEMF_5V_PROP_DELAY_SPU_FALL_AWG"
	#define		BEMF_6p5V_PROP_DELAY_SPU_FALL_AWG		"BEMF_6p5V_PROP_DELAY_SPU_FALL_AWG"
	#define		BEMF_20V_PROP_DELAY_SPU_FALL_AWG		"BEMF_20V_PROP_DELAY_SPU_FALL_AWG"

	#define		BEMF_5V_PROP_DELAY_SPU_RISE_SEQ			"BEMF_5V_PROP_DELAY_SPU_RISE_SEQ"
	#define		BEMF_6p5V_PROP_DELAY_SPU_RISE_SEQ		"BEMF_6p5V_PROP_DELAY_SPU_RISE_SEQ"
	#define		BEMF_20V_PROP_DELAY_SPU_RISE_SEQ		"BEMF_20V_PROP_DELAY_SPU_RISE_SEQ"
	#define		BEMF_5V_PROP_DELAY_SPU_FALL_SEQ			"BEMF_5V_PROP_DELAY_SPU_FALL_SEQ"
	#define		BEMF_6p5V_PROP_DELAY_SPU_FALL_SEQ		"BEMF_6p5V_PROP_DELAY_SPU_FALL_SEQ"
	#define		BEMF_20V_PROP_DELAY_SPU_FALL_SEQ		"BEMF_20V_PROP_DELAY_SPU_FALL_SEQ"

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//
//	RDSON

//	MPU 1.5A step function
	#define		MPU_0p25_Ramp_AWG				"MPU_0p25_Ramp_AWG"
	#define		MPU_n0p25_Ramp_AWG				"MPU_n0p25_Ramp_AWG"
	#define		MPU_1p5_Ramp_AWG				"MPU_1p5_Ramp_AWG"
	#define		MPU_n1p5_Ramp_AWG				"MPU_n1p5_Ramp_AWG"

	#define		MPU_0p25_Ramp_SEQ				"MPU_0p25_Ramp_SEQ"
	#define		MPU_n0p25_Ramp_SEQ				"MPU_n0p25_Ramp_SEQ"
	#define		MPU_1p5_Ramp_SEQ				"MPU_1p5_Ramp_SEQ"
	#define		MPU_n1p5_Ramp_SEQ				"MPU_n1p5_Ramp_SEQ"

	#define		RDSON_1p5_Ramp_AWG				"RDSON_1p5_Ramp_AWG"
	#define		RDSON_n1p5_Ramp_AWG				"RDSON_n1p5_Ramp_AWG"

	#define		RDSON_1p5_Ramp_SEQ				"RDSON_1p5_Ramp_SEQ"
	#define		RDSON_n1p5_Ramp_SEQ				"RDSON_n1p5_Ramp_SEQ"


///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//
//	VDS

	#define		VDS_Thresh_3A_Ramp_AWG			"VDS_Thresh_3A_Ramp_AWG"
	#define		VDS_Thresh_4A_Cold_Ramp_AWG		"VDS_Thresh_4A_Cold_Ramp_AWG"

	#define		VDS_Thresh_3A_Ramp_SEQ			"VDS_Thresh_3A_Ramp_SEQ"
	#define		VDS_Thresh_4A_Cold_Ramp_SEQ		"VDS_Thresh_4A_Cold_Ramp_SEQ"

//	Blanking

	#define		VDS_Blank_3A_Step_AWG			"VDS_Blank_3A_Step_AWG"
	#define		VDS_Blank_n1A_Step_AWG			"VDS_Blank_n1A_Step_AWG"

	#define		VDS_Blank_3A_Step_SEQ			"VDS_Blank_3A_Step_SEQ"
	#define		VDS_Blank_n1A_Step_SEQ			"VDS_Blank_n1A_Step_SEQ"

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//Logic thresholds AWGs
	#define		nFLT_CURRENT_LIM_AWG		"nFLT_CURRENT_LIM_AWG"
	#define		FG_CURRENT_LIM_AWG			"FG_CURRENT_LIM_AWG"
	#define		FG_LOGIC_THRESH_AWG			"FG_LOGIC_THRESH_AWG"
	#define		PWM_LOGIC_THRESH_AWG		"PWM_LOGIC_THRESH_AWG"
	#define		PWM_WAKE_THRESH_AWG			"PWM_WAKE_THRESH_AWG"
	#define		MOSI_LOGIC_THRESH_AWG		"MOSI_LOGIC_THRESH_AWG"
	#define		CS_LOGIC_THRESH_AWG			"CS_LOGIC_THRESH_AWG"

	#define		nFLT_CURRENT_LIM_SEQ		"nFLT_CURRENT_LIM_SEQ"
	#define		FG_CURRENT_LIM_SEQ			"FG_CURRENT_LIM_SEQ"
	#define		FG_LOGIC_THRESH_SEQ			"FG_LOGIC_THRESH_SEQ"
	#define		PWM_LOGIC_THRESH_SEQ		"PWM_LOGIC_THRESH_SEQ"
	#define		PWM_WAKE_THRESH_SEQ			"PWM_WAKE_THRESH_SEQ"
	#define		MOSI_LOGIC_THRESH_SEQ		"MOSI_LOGIC_THRESH_SEQ"	
	#define		CS_LOGIC_THRESH_SEQ			"CS_LOGIC_THRESH_SEQ"

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//Logic thresholds AWGs
	#define		Analog_Speed_Ramp_AWG		"Analog_Speed_Ramp_AWG"

	#define		Analog_Speed_Ramp_SEQ		"Analog_Speed_Ramp_SEQ"	

// Charge Pump Tests
#define		CPUMP_VBB_LOAD_LINE_REG_AWG		"CPmp_LL_Vbb_AWG"
#define		CPUMP_VCP_LOAD_LINE_REG_AWG		"CPmp_LL_Vcp_AWG"
#define		CPUMP_LOAD_LINE_REG_VCP_CAP		"CPmp_LL_Vcp_Cap"

#define		CPUMP_LL_SEQ					"CPmpLLSeq"

#define		CPUMP_UVLO_AWG					"CPmpUVLOAWG"
#define		CPUMP_UVLO_CAP					"CPumpUVLOCap"
#define		CPUMP_UVLO_SEQ					"CPumpUVLOSeq"

#define		CPUMP_OVLO_AWG					"CPmpOVLOAWG"
#define		CPUMP_OVLO_CAP					"CPumpOVLOCap"
#define		CPUMP_OVLO_SEQ					"CPumpOVLOSeq"

// Supply UVLO Tests
#define		VBB_UVLO_AWG					"Vbb_UVLO_AWG"
#define		VBB_UVLO_IBB_CAP				"VbbUVCapIbb"
#define		VBB_UVLO_DTB_CAP				"VbbUVCapDTB"

//#define		VBB_UVLO_SEQ					"VbbUVLOSeq"

// Scan / Iddq
#define		IDDQ_MAX_MEASUREMENTS			30
#define		IDDQ_PRE_SHOVE_MEASUREMENTS		10
#define		IDDQ_POINTS_PER_MEASUREMENT		5

// Gate Drive Tests
#define		GATEDRIVE_RDSON_VOL_AWG			"GateLoRonAWG"
#define		GATEDRIVE_RDSON_VOL_CAP			"GateLoRonCap"
#define		GATEDRIVE_OUT_LO_SEQ			"GateLoSeq"

#define		GATEDRIVE_PULSE_I_CAP_PTS		500		// Sample rate=5MHz (200nS*400pts = 80uS)
#define		GATEDRIVE_PULSE_I_SEQ			"GateIPulseSeq"
#define		GATEDRIVE_PULSE_I_CAP			"GateIPulseCap"
#define		GATEDRIVE_PULSE_I_TIMING_CAP	"GateIPulseTCap"

#define		GATEDRIVE_OUT_HI_SPU_AWG		"GateHiSPUAWG"
#define		GATEDRIVE_OUT_SX_NUM_STEPS		6
#define		GATEDRIVE_OUT_PTS_PER_STEP		40
#define		GATEDRIVE_OUT_PTS_MEAS_PER_STEP	20
#define		GATEDRIVE_OUT_HI_VBB_AWG		"GateHiVbbAWG"

#define		GATEDRIVE_OUT_HI_SEQ			"GateHiSeq"
#define		GATEDRIVE_OUT_HI_VOLTAGE_CAP	"GateHiVCap"

#define		GATEDRIVE_STATIC_LOAD_AWG		"GateStatLdAWG"
#define		GATEDRIVE_STATIC_SX_AWG			"GateStatLdAWG"
#define		GATEDRIVE_STATIC_LOAD_CAP		"GateStatLdCap"
#define		GATEDRIVE_STATIC_LOAD_SEQ		"GateStatLdSeq"

// Gate Drive VGS UV
#define		GATEDRIVE_VGS_UV_AWG			"GateVGSUVAWG"
#define		GATEDRIVE_VGS_UV_CAP			"GateVGSUVCap"
#define		GATEDRIVE_VGS_UV_SEQ			"GateVGSUVSeq"
	
// Over Current Protection
#define		OVER_CURRENT_OCP_THRES_AWG		"OCPthresAWG"
#define		OVER_CURRENT_OCP_THRES_CAP		"OCPthresCap"
#define		OVER_CURRENT_OCP_THRES_SEQ		"OCPthresSeq"

#define		OVER_CURRENT_OCN_THRES_AWG		"OCNthresAWG"
#define		OVER_CURRENT_OCN_THRES_CAP		"OCNthresCap"
#define		OVER_CURRENT_OCN_THRES_SEQ		"OCNthresSeq"

#define		OVER_CURRENT_NUM_MEAS_SETPOINTS	10
#define		OVER_CURRENT_NUM_MEAS_PER_RAMP	100

#define		OVER_CURRENT_INPUT_OPEN_THRES	"OCInOpenAWG"
#define		OVER_CURRENT_INPUT_OPEN_CAP		"OCInOpenCap"
#define		OVER_CURRENT_INPUT_OPEN_SEQ		"OCInOpenSeq"

// Body Diode Conduciton Monitors
#define		VBRG_COMP_POS_AWG_VMCFG0		"VbrgCmpAWGPos0"
#define		VBRG_COMP_POS_AWG_CAP_VMCFG0	"VbrgCmpAWGCapP0"
#define		VBRG_COMP_POS_SWIN_CAP_VMCFG0	"VbrgCmpSWINCpP0"

#define		VBRG_COMP_POS_AWG_VMCFG1		"VbrgCmpAWGPos1"
#define		VBRG_COMP_POS_AWG_CAP_VMCFG1	"VbrgCmpAWGCapP1"
#define		VBRG_COMP_POS_SWIN_CAP_VMCFG1	"VbrgCmpSWINCpP1"
#define		VBRG_COMP_POS_SEQ				"VbrgCmpAWGseq"

#define		VBRG_COMPARATOR_NEG_AWG			"VbrgCompAWGNeg"
#define		VBRG_COMPARATOR_NEG_AWG_CAP		"VbrgCompAWGCap"
#define		VBRG_COMPARATOR_NEG_SWIN_CAP	"VbrgCompSWINCap"
#define		VBRG_COMPARATOR_NEG_SEQ			"VbrgCompAWGSeq"

#define		VBRG_COMPARATOR_POS_DELAY_AWG	"VbrgCmpDelAWGP"
#define		VBRG_COMP_POS_DELAY_IN_CAP		"VbgCmpDelCapPI"
#define		VBRG_COMP_POS_DELAY_OUT_CAP		"VbgCmpDelCapPO"
#define		VBRG_COMPARATOR_POS_DELAY_SEQ	"VbgCmpDelCapPosSeq"
#define		VBRG_COM_POS_DELAY_NUM_CAP_PTS	500

#define		VBRG_COMPARATOR_NEG_DELAY_AWG	"VbrgCmpDelAWGN"
#define		VBRG_COMP_NEG_DELAY_IN_CAP		"VbgCmpDelCapNI"
#define		VBRG_COMP_NEG_DELAY_OUT_CAP		"VbgCmpDelCapNO"
#define		VBRG_COMPARATOR_NEG_DELAY_SEQ	"VbgCmpDelCapNegSeq"
#define		VBRG_COM_NEG_DELAY_NUM_CAP_PTS	500

#define		BD_ACC_HS_175mV_AWG				"BDAccHS175mVAWG"
#define		BD_ACC_HS_250mV_AWG				"BDAccHS250mVAWG"
#define		BD_ACC_HS_400mV_AWG				"BDAccHS400mVAWG"
#define		BD_ACC_HS_SEQ					"BDHSSeq"
#define		BD_ACC_HS_CAP_IN				"BDHSCapIn"
#define		BD_ACC_HS_CAP_OUT				"BDHSCapOut"

#define		BD_HS_FILT_TIME_RISE_AWG		"BDHSFiltRiseAWG"
#define		BD_HS_FILT_TIME_FALL_AWG		"BDHSFiltFallAWG"
#define		BD_HS_FILT_TIME_1uS_SEQ			"BDHSFilt1uSSeq"
#define		BD_HS_FILT_TIME_100uS_SEQ		"BDHSFilt100uSSeq"
#define		BD_HS_FILT_TIME_1uS_CAP_PTS		300			// 10MHz clock
#define		BD_HS_FILT_TIME_100uS_CAP_PTS	400			// 2.5MHz clock
#define		BD_HS_FILT_TIME_CAP_IN			"BDHSFiltCapIn"
#define		BD_HS_FILT_TIME_CAP_OUT			"BDHSFiltCapOut"


#define		BD_ACC_LS_175mV_AWG				"BDAccLS175mVAWG"
#define		BD_ACC_LS_250mV_AWG				"BDAccLS250mVAWG"
#define		BD_ACC_LS_400mV_AWG				"BDAccLS400mVAWG"
#define		BD_ACC_LS_SEQ					"BDLSSeq"
#define		BD_ACC_LS_CAP_IN				"BDLSCapIn"
#define		BD_ACC_LS_CAP_OUT				"BDLSCapOut"


#define		BD_LS_FILT_TIME_RISE_AWG		"BDLSFiltRiseAWG"
#define		BD_LS_FILT_TIME_FALL_AWG		"BDLSFiltFallAWG"
#define		BD_LS_FILT_TIME_1uS_SEQ			"BDLSFilt1uSSeq"
#define		BD_LS_FILT_TIME_100uS_SEQ		"BDLSFilt100uSSeq"
#define		BD_LS_FILT_TIME_1uS_CAP_PTS		300			// 10MHz clock
#define		BD_LS_FILT_TIME_100uS_CAP_PTS	400			// 2.5MHz clock
#define		BD_LS_FILT_TIME_CAP_IN			"BDLSFiltCapIn"
#define		BD_LS_FILT_TIME_CAP_OUT			"BDLSFiltCapOut"

// Logic Input threshold & Sleep / Wake Thresholds
#define		LOGIC_IN_THRES_AWG				"LogicInThresAWG"
#define		LOGIC_IN_THRES_CAP				"LogicInThresCap"
#define		LOGIC_IN_THRES_SEQ				"LogicInThresSeq"

#define		SLEEP_THRES_AWG					"SleepThresAWG"
#define		SLEEP_THRES_CAP					"SleepThresCap"
#define		SLEEP_THRES_SEQ					"SleepThresSeq"

// AJ AWG and SEQ defines
// VREF UVLO
#define		VREF_UVLO_AWG				"VREF_UVLO_AWG"
#define		VREF_UVLO_SEQ				"VREF_UVLO_SEQ"

// THERMAL SHUTDOWN
#define		TSD_OT_AWG					"TSD_OT_AWG"
#define		TSD_OT_SEQ					"TSD_OT_SEQ"

// STANDBY THRESHOLD
#define		STBY_THOLD_AWG				"STBY_THOLD_AWG"
#define		STBY_THOLD_SEQ				"STBY_THOLD_SEQ"

// VBB UVLO THRESHOLDS
#define		VBB_UVLO_00_AWG				"VBB_UVLO_00_AWG"
#define		VBB_UVLO_01_AWG				"VBB_UVLO_01_AWG"
#define		VBB_UVLO_10_AWG				"VBB_UVLO_10_AWG"
#define		VBB_UVLO_11_AWG				"VBB_UVLO_11_AWG"
#define		VBB_UVLO_SEQ				"VBB_UVLO_SEQ"

// VBB OV THRESHOLDS
#define		VBB_OV_000_AWG				"VBB_OV_000_AWG"
#define		VBB_OV_001_AWG				"VBB_OV_001_AWG"
#define		VBB_OV_010_AWG				"VBB_OV_010_AWG"
#define		VBB_OV_011_AWG				"VBB_OV_011_AWG"
#define		VBB_OV_100_AWG				"VBB_OV_100_AWG"
#define		VBB_OV_101_AWG				"VBB_OV_101_AWG"
#define		VBB_OV_110_AWG				"VBB_OV_110_AWG"
#define		VBB_OV_111_AWG				"VBB_OV_111_AWG"
#define		VBB_OV_000_SEQ				"VBB_OV_000_SEQ"
#define		VBB_OV_001_SEQ				"VBB_OV_001_SEQ"
#define		VBB_OV_010_SEQ				"VBB_OV_010_SEQ"
#define		VBB_OV_011_SEQ				"VBB_OV_011_SEQ"
#define		VBB_OV_100_SEQ				"VBB_OV_100_SEQ"
#define		VBB_OV_101_SEQ				"VBB_OV_101_SEQ"
#define		VBB_OV_110_SEQ				"VBB_OV_110_SEQ"
#define		VBB_OV_111_SEQ				"VBB_OV_111_SEQ"

// VBB EEPROM THRESHOLDS
#define		VBB_EEPROM_AWG				"VBB_EEPROM_AWG"
#define		VBB_EEPROM_SEQ				"VBB_EEPROM_SEQ"

// VREG THRESHOLDS, VREG3.3V, VREG5V, VREGPLL
#define		VREG_THOLD_AWG				"VREG_THOLD_AWG"
#define		VREG_THOLD_SEQ				"VREG_THOLD_SEQ"

// BEMF Thresholds
#define		BEMF_9_THOLD_AWG			"BEMF_9_THOLD_AWG"
#define		BEMF_19_THOLD_AWG			"BEMF_19_THOLD_AWG"
#define		BEMF_29_THOLD_AWG			"BEMF_29_THOLD_AWG"
#define		BEMF_39_THOLD_AWG			"BEMF_39_THOLD_AWG"
#define		BEMF_49_THOLD_AWG			"BEMF_49_THOLD_AWG"
#define		BEMF_59_THOLD_AWG			"BEMF_59_THOLD_AWG"
#define		BEMF_69_THOLD_AWG			"BEMF_69_THOLD_AWG"
#define		BEMF_79_THOLD_AWG			"BEMF_79_THOLD_AWG"
#define		BEMF_THOLD_SEQ				"BEMF_THOLD_SEQ"

//BEMF Prop Delay
#define		BEMF_PropDelay_SEQ			"BEMF_PropDelay_AWG"

//IPD_COMP_OUT
#define		IPD_COMP_OUT_SEQ			"IPD_COMP_OUT_SEQ"
#define		IPD_COMP_OUT				"IPD_COMP_OUT"

//VFB OCP
#define		VFB_OCP_SEQ					"VFB_OCP_AWG"

// POWER LOSS BRAKE, VBB THOLDS
#define		PLB_VBB_THOLD_AWG			"PLB_VBB_THOLD_AWG"
#define		PLB_VBB_STARTUP_OK_AWG		"PLB_VBB_STARTUP_OK_AWG"
#define		PLB_VBB_BOOST_OK_AWG		"PLB_VBB_BOOST_OK_AWG"
#define		PLB_VBB_SEQ					"PLB_VBB_SEQ"

//VDS Threshold
#define		VDS_THOLD_AWG				"VDS_THOLD_AWG"
#define		VDS_THOLD_LOW_AWG			"VDS_THOLD_LOW_AWG"
#define		VDS_THOLD_SEQ				"VDS_THOLD_SEQ"

//Power On
#define		VBB_POWER_ON_AWG_SEQ		"VBB_POWER_ON_AWG_SEQ"
#define		VIN_POWER_ON_AWG_SEQ		"VIN_POWER_ON_AWG_SEQ"

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// General Data Structure defines
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////

struct CONTACT_FUNC_SWITCHES
{
	bool		FI_test_EN;
	bool		FV_pos_test_EN;
	bool		FV_neg_test_EN;
	bool		datalog_results;
};

struct CONTACT_LEAK_PIN_STRUCT
{
	double		FI_results;
	double		FV_neg_results;
	double		FV_pos_results;
};

struct GATE_DATA_STRUCT
{
	double		Gx_n100mV_Sx_GND;	
	double		Gx_100mV_Sx_GND;
	double		Gx_n100mV_Vcp_GND;	
	double		Gx_100mV_Vcp_GND;	
};

struct CONTACT_LEAK_STRUCT
{
	CONTACT_LEAK_PIN_STRUCT  CP2;
	CONTACT_LEAK_PIN_STRUCT  VBB;
	CONTACT_LEAK_PIN_STRUCT  CP3;
	CONTACT_LEAK_PIN_STRUCT  CP1;
	CONTACT_LEAK_PIN_STRUCT  CSM;
	CONTACT_LEAK_PIN_STRUCT  CSP;
	CONTACT_LEAK_PIN_STRUCT  CSN;
	CONTACT_LEAK_PIN_STRUCT  SCK;
	CONTACT_LEAK_PIN_STRUCT  MOSI;
	CONTACT_LEAK_PIN_STRUCT  MISO;
	CONTACT_LEAK_PIN_STRUCT  DIAG;
	CONTACT_LEAK_PIN_STRUCT  SWOUT;
	CONTACT_LEAK_PIN_STRUCT  SWIN;
	CONTACT_LEAK_PIN_STRUCT  LSS;
	CONTACT_LEAK_PIN_STRUCT  nFLT;
	CONTACT_LEAK_PIN_STRUCT  GW;
	CONTACT_LEAK_PIN_STRUCT  SV;
	CONTACT_LEAK_PIN_STRUCT  GV;
	CONTACT_LEAK_PIN_STRUCT  SU;
	CONTACT_LEAK_PIN_STRUCT  GU;
	CONTACT_LEAK_PIN_STRUCT  VBRG;
	CONTACT_LEAK_PIN_STRUCT  SBRG;
	CONTACT_LEAK_PIN_STRUCT  GBRG;
	CONTACT_LEAK_PIN_STRUCT  GREV;
	CONTACT_LEAK_PIN_STRUCT  SREV;
	CONTACT_LEAK_PIN_STRUCT  VCP;
	CONTACT_LEAK_PIN_STRUCT  CP4;

	GATE_DATA_STRUCT		GBRG_gate_leak;
	GATE_DATA_STRUCT		GREV_gate_leak;
	GATE_DATA_STRUCT		GU_gate_leak;
	GATE_DATA_STRUCT		GV_gate_leak;
	GATE_DATA_STRUCT		GW_gate_leak;

	double					EPAD;
};

struct GATE_VOUT_MEAS
{
	double	GREV_hi;
	double	GREV_lo;
	double	GBRG_hi;
	double	GBRG_lo;
	double	GU_hi;
	double	GU_lo;
	double	GV_hi;
	double	GV_lo;
	double	GW_hi;
	double	GW_lo;

};

struct BD_CONDUCT_SETTINGS
{
	bool		BD_175mV;
	bool		BD_250mV;
	bool		BD_325mV;
	bool		BD_400mV;
	bool		BD_475mV;
	bool		BD_550mV;
	bool		BD_625mV;
	bool		BD_700mV;
};

struct GATE_OUTPUT_VOL
{
	double		Vbb48V_Sx0V;
	double		Vbb4p5V_Sx4p5V;
	double		Vbb6V_Sx6V;
	double		Vbb9V_Sx9V;
	double		Vbb48V_Sx48V;
	double		Vbb85V_Sx85V;
	double		hold_current;
};


struct	VBRG_COMP_THRES
{
	double		pos_thres_VMCFG0;
	double		pos_thres_VMCFG1;
	double		neg_thres;
};

struct EE_Data
{
	unsigned long int	Register_data[40];
	unsigned long int	Register_data_compare[40]; //Load the default EEPROM values (Systems should provide this) here. Then can compare the read-back values to the defualt EEPROM values that should be there
	
	unsigned long int	ECC_data[40];
	unsigned long int	ECC_data_compare[40]; //Load the default EEPROM ECC values expected here. Then can compare the read-back values to the defualt EEPROM values that should be there

	unsigned long int	RCO_trim;	
	int					RCO_code;

	unsigned long int	RINT_trim;	
	int					RINT_code;

	unsigned long int	VREF_trim;	
	int					VREF_code;

	unsigned long int	PLL_N_trim;	
	int					PLL_N_code;

	unsigned long int	IREF_trim;	
	int					IREF_code;

	unsigned long int	VBG_trim;	
	int					VBG_code;

	unsigned long int	TSD_trim;	
	int					TSD_code;

	unsigned long int	pll_range_trim;	
	int					pll_range_code;

	unsigned long int	csa_trim;	
	int					csa_code;

	unsigned long int	vreg_ocp_trim;	
	int					vreg_ocp_code;

	unsigned long int	CAS_num;

	unsigned long int	register_readback;
	unsigned int		readParityBit;
	unsigned int		oddParityCheck;

	unsigned long int	test_operation_code;
	unsigned long int	test_insertion_count;
	unsigned long int	EEPROM_revision;

	unsigned long int	probe_lot_number;
	unsigned long int	probe_wafer_number;
	unsigned long int	probe_x_loc;
	unsigned long int	probe_y_loc;
	unsigned long int	previously_passed_read_ones;	// 2nd pass probe, confirmed this die previously passed PostBake_Read_1s
	unsigned long int	previously_passed_read_zeros;	// 3rd pass probe, confirmed this die previously passed PostBake_Read_0s
	unsigned long int	EEtest;

	unsigned long int	test_year;
	unsigned long int	test_month;
	unsigned long int	test_day;
	unsigned long int	test_hour;
	unsigned long int	test_minute;
	unsigned long int	test_second;

	unsigned long int	DUT_ID;

	unsigned int		Skip_SFSM_ROM;
	unsigned int		Tie_ROM_CE_High;

};

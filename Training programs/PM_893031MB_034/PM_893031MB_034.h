//////////////////////////////////////////////////////////////////////////////
// CPM_893031MB_034:
// See PM_893031MB_034.cpp for the implementation of this class
//

#define	FTL_length_893031		15
//{{AFX_DEFINE_ACE_GROUP( Datasheet Array Size )
#define DSSIZE 2154
//}}AFX_DEFINE_ACE_GROUP
//{{AFX_ETS_FUNCTION_PROTOTYPES
ETS_PRGFLOW_FUNC Contact( int DSIndex, LPCTSTR TestLabel );
ETS_PRGFLOW_FUNC UVLO( int DSIndex, LPCTSTR TestLabel );
ETS_PRGFLOW_FUNC BEMF( int DSIndex, LPCTSTR TestLabel );
ETS_PRGFLOW_FUNC RDSon( int DSIndex, LPCTSTR TestLabel );
ETS_PRGFLOW_FUNC TSD( int DSIndex, LPCTSTR TestLabel );
ETS_PRGFLOW_FUNC VDS_Monitor( int DSIndex, LPCTSTR TestLabel );
ETS_PRGFLOW_FUNC EE_Check( int DSIndex, LPCTSTR TestLabel );
ETS_PRGFLOW_FUNC EE_Program( int DSIndex, LPCTSTR TestLabel );
ETS_PRGFLOW_FUNC Charge_Pump( int DSIndex, LPCTSTR TestLabel );
ETS_PRGFLOW_FUNC SCAN( int DSIndex, LPCTSTR TestLabel );
ETS_PRGFLOW_FUNC Dead_Time( int DSIndex, LPCTSTR TestLabel );
ETS_PRGFLOW_FUNC Trim_IBias( int DSIndex, LPCTSTR TestLabel );
ETS_PRGFLOW_FUNC Trim_PLL( int DSIndex, LPCTSTR TestLabel );
ETS_PRGFLOW_FUNC Trim_BG( int DSIndex, LPCTSTR TestLabel );
ETS_PRGFLOW_FUNC Vbb_comps( int DSIndex, LPCTSTR TestLabel );
ETS_PRGFLOW_FUNC OCL_IPD( int DSIndex, LPCTSTR TestLabel );
ETS_PRGFLOW_FUNC TestTimes( int DSIndex, LPCTSTR TestLabel );
ETS_PRGFLOW_FUNC Logic_thresholds( int DSIndex, LPCTSTR TestLabel );
//}}AFX_ETS_FUNCTION_PROTOTYPES

class CPM_893031MB_034 : public CTestMain
{
public:
    CPM_893031MB_034(PRG_FLOW *UserFlow) : CTestMain(UserFlow) {};
    ~CPM_893031MB_034(){};

//////////////////////////////////////////////////////////////////////////////
// Overridable Functions
//
//  To eliminate the need for any of these functions,
//  Remove their defination below, as well as the corresponding
//  Function body in the PM_893031MB_034.cpp file
//
    virtual BOOL  UserInit();								// Called when user starts Application Program
    virtual BOOL  UserExit();								// Called when user quits Application Program
    virtual BOOL  OnTestStartup();							// Called Before Program Flow Structure Execution
    virtual BOOL  OnTestCompletion();						// Called After Program Flow Structure Execution
    virtual BOOL  OnTestInit();								// Called before 'GO / QUIT' buttons Displayed
    virtual BOOL  OnTestExit();								// Called after 'QUIT' button pressed
    virtual BOOL  OnLogData();								// Called during Datalogging
    virtual BOOL  OnFailSite(int site);						// Called during the msFailSite() utility
    virtual int   OnSot(int SotValue);						// Called while waiting for Start Of Test signal
    virtual BOOL  OnUtilError(int errnum);					// Called by the Utilities when an ETS Util Error occurs
    virtual BOOL  OnInterlock(ULONG intlocks);				// Called during the interlock check...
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
EXTERN_PDS_VARIABLE( EXTERN_PDS_CHAR, TestType, "Test Type" );
EXTERN_PDS_VARIABLE( EXTERN_PDS_CHAR, Symbol, "Symbol" );
EXTERN_PDS_VARIABLE( EXTERN_PDS_DOUBLE, PRB_n40_Lo, "PRB_n40_Lo" );
EXTERN_PDS_VARIABLE( EXTERN_PDS_DOUBLE, PRB_n40_Hi, "PRB_n40_Hi" );
EXTERN_PDS_VARIABLE( EXTERN_PDS_DOUBLE, PRB_25_Lo, "PRB_25_Lo" );
EXTERN_PDS_VARIABLE( EXTERN_PDS_DOUBLE, PRB_25_Hi, "PRB_25_Hi" );
EXTERN_PDS_VARIABLE( EXTERN_PDS_DOUBLE, FT_n40_Lo, "FT_n40_Lo" );
EXTERN_PDS_VARIABLE( EXTERN_PDS_DOUBLE, FT_n40_Hi, "FT_n40_Hi" );
EXTERN_PDS_VARIABLE( EXTERN_PDS_DOUBLE, CI_n40_Lo, "CI_n40_Lo" );
EXTERN_PDS_VARIABLE( EXTERN_PDS_DOUBLE, CI_n40_Hi, "CI_n40_Hi" );
EXTERN_PDS_VARIABLE( EXTERN_PDS_DOUBLE, Eng_0_Lo, "Eng_0_Lo" );
EXTERN_PDS_VARIABLE( EXTERN_PDS_DOUBLE, Eng_0_Hi, "Eng_0_Hi" );
EXTERN_PDS_VARIABLE( EXTERN_PDS_DOUBLE, FT_25_Lo, "FT_25_Lo" );
EXTERN_PDS_VARIABLE( EXTERN_PDS_DOUBLE, FT_25_Hi, "FT_25_Hi" );
EXTERN_PDS_VARIABLE( EXTERN_PDS_DOUBLE, CI_25_Lo, "CI_25_Lo" );
EXTERN_PDS_VARIABLE( EXTERN_PDS_DOUBLE, CI_25_Hi, "CI_25_Hi" );
EXTERN_PDS_VARIABLE( EXTERN_PDS_DOUBLE, FT_125_Lo, "FT_125_Lo" );
EXTERN_PDS_VARIABLE( EXTERN_PDS_DOUBLE, FT_125_Hi, "FT_125_Hi" );
EXTERN_PDS_VARIABLE( EXTERN_PDS_DOUBLE, CI_125_Lo, "CI_125_Lo" );
EXTERN_PDS_VARIABLE( EXTERN_PDS_DOUBLE, CI_125_Hi, "CI_125_Hi" );
EXTERN_PDS_VARIABLE( EXTERN_PDS_DOUBLE, Eng_150_Lo, "Eng_150_Lo" );
EXTERN_PDS_VARIABLE( EXTERN_PDS_DOUBLE, Eng_150_Hi, "Eng_150_Hi" );
EXTERN_PDS_VARIABLE( EXTERN_PDS_DOUBLE, DFormat, "Data Format" );
EXTERN_PDS_VARIABLE( EXTERN_PDS_CHAR, Units, "Units" );
EXTERN_PDS_VARIABLE( EXTERN_PDS_CHAR, LoFBin, "Low Fail Bin" );
EXTERN_PDS_VARIABLE( EXTERN_PDS_CHAR, HiFBin, "High Fail Bin" );
//}}AFX_ETS_PRODUCT_DATASHEET_VARIABLES

//////////////////////////////////////////////////////////////////////////////
//
// ACE Define Block
//
// ETS AceWizard generated define blocks
//
//{{AFX_DEFINE_ACE_GROUP( Miscellaneous Defines )
#define		NUM_SITES						4

#define 	MHZ		 						* 1E6			// Megahertz conversion
#define 	KHZ		 						* 1E3			// Kilohertz conversion
#define 	HZ		 						* 1				// Hertz conversion
#define		MS								* 1000			// Microsecond conversion from ms
#define		SEC								* 1000000L		// Microsecond conversion from ms
#define		MSEC							* 1000			// Microsecond conversion from ms
#define		mV								* 1E-3			// Conversion from volts to mV
#define		mA								* 1E3			// Conversion from amps to mA
#define		uA								* 1E6			// Conversion from amps to microamps
#define		uF								* 1E-6			// microfarads
#define		KOhm							* 1E3			// KOhms

#define		DUT_TED							"762645"		// Rasco Quad Site

#define		FIRSTPASS						1		
#define		SECONDPASS						2
														
//{{AFX_DEFINE_ACE_GROUP( Clock Dividers )				
#define		MASTER_CLOCK_FREQ_20MHZ							double(20.0)					// 20 MHz
#define		MASTER_CLOCK_FREQ_10MHZ							double(10.0)					// 10 MHz 
#define		MASTER_CLOCK_FREQ_15MHZ							double(15.0)					// 15 MHz 
															
#define		DEFAULT_MASTER_CLOCK_FREQ						double(20.0)					//20 MHz	//MASTER_CLOCK_FREQ_20MHZ 
#define		DEFAULT_CLOCK_FREQ								double(0.1)						// 100KHz	200
#define		DEFAULT_DSS_FREQ								double(0.8)						// 800KHz	25	 (800k = hi limit of I2C clock frequency spec)
#define		LOW_SPD_DSS_FREQ								double(0.004)					// 3KHz     6667 (3k = lo limit of I2C clock frequency spec)
#define		DEFAULT_DSS_DIVIDER								long(DEFAULT_MASTER_CLOCK_FREQ / DEFAULT_DSS_FREQ) // 800KHz from 20MHz master		20(M)/0.8 = 25  > 20M/25=800k, so 2 vector lines of CLK high = 400kHz clock speed, upper I2C spec.
#define		LOW_SPD_DSS_DIVIDER								6667							//long(DEFAULT_MASTER_CLOCK_FREQ / LOW_SPD_DSS_FREQ)
															
#define		MCLK_CH0_DEFAULT_DIVIDER						long(DEFAULT_MASTER_CLOCK_FREQ / DEFAULT_CLOCK_FREQ) // 100KHz from 10MHz master
#define		MCLK_CH1_DEFAULT_DIVIDER						long(DEFAULT_MASTER_CLOCK_FREQ / DEFAULT_CLOCK_FREQ) // 100KHz from 10MHz master
#define		MCLK_CH2_DEFAULT_DIVIDER						long(DEFAULT_MASTER_CLOCK_FREQ / DEFAULT_CLOCK_FREQ) // 100KHz from 10MHz master
#define		MCLK_CH3_DEFAULT_DIVIDER						long(DEFAULT_MASTER_CLOCK_FREQ / DEFAULT_CLOCK_FREQ) // 100KHz from 10MHz master
#define		MCLK_CH4_DEFAULT_DIVIDER						long(DEFAULT_MASTER_CLOCK_FREQ / DEFAULT_CLOCK_FREQ) // 100KHz from 10MHz master
#define		MCLK_CH5_DEFAULT_DIVIDER						long(DEFAULT_MASTER_CLOCK_FREQ / DEFAULT_CLOCK_FREQ) // 100KHz from 10MHz master
#define		MCLK_CH6_DEFAULT_DIVIDER						long(DEFAULT_MASTER_CLOCK_FREQ / DEFAULT_CLOCK_FREQ) // 100KHz from 10MHz master
#define		MCLK_CH7_DEFAULT_DIVIDER						long(DEFAULT_MASTER_CLOCK_FREQ / DEFAULT_CLOCK_FREQ) // 100KHz from 10MHz master
															
#define		DIVIDER_10MHZ_FROM_10MHZ_MASTER					long(MASTER_CLOCK_FREQ_10MHZ / 10.0)	// 10MHz from 10MHz master
#define		DIVIDER_6MHZ_FROM_10MHZ_MASTER					long(MASTER_CLOCK_FREQ_10MHZ / 6.0)		// 10MHz from 10MHz master
#define		DIVIDER_5MHZ_FROM_10MHZ_MASTER					long(MASTER_CLOCK_FREQ_10MHZ / 5.0)		// 1MHz from 10MHz master
#define		DIVIDER_4MHZ_FROM_10MHZ_MASTER					long(MASTER_CLOCK_FREQ_10MHZ / 4.0)		// 10MHz from 10MHz master
#define		DIVIDER_2MHZ_FROM_10MHZ_MASTER					long(MASTER_CLOCK_FREQ_10MHZ / 2.0)		// 2MHz from 10MHz master
#define		DIVIDER_1p67MHZ_FROM_10MHZ_MASTER				long(MASTER_CLOCK_FREQ_10MHZ / 1.66)	// 1.67MHz from 10MHz master
#define		DIVIDER_1MHZ_FROM_10MHZ_MASTER					long(MASTER_CLOCK_FREQ_10MHZ / 1.0)		// 1MHz from 10MHz master
#define		DIVIDER_526KHZ_FROM_10MHZ_MASTER				long(MASTER_CLOCK_FREQ_10MHZ / 0.526315)// 526KHz (1.9uS) from 10MHz master
#define		DIVIDER_500KHZ_FROM_10MHZ_MASTER				long(MASTER_CLOCK_FREQ_10MHZ / 0.5)		// 500KHz from 10MHz master
#define		DIVIDER_400KHZ_FROM_10MHZ_MASTER				long(MASTER_CLOCK_FREQ_10MHZ / 0.4)		// 400KHz from 10MHz master
#define		DIVIDER_300KHZ_FROM_10MHZ_MASTER				long(MASTER_CLOCK_FREQ_10MHZ / 0.3)		// 300KHz from 10MHz master
#define		DIVIDER_200KHZ_FROM_10MHZ_MASTER				long(MASTER_CLOCK_FREQ_10MHZ / 0.2)		// 200KHz from 10MHz master
#define		DIVIDER_100KHZ_FROM_10MHZ_MASTER				long(MASTER_CLOCK_FREQ_10MHZ / 0.1)		// 100KHz from 10MHz master
#define		DIVIDER_75KHZ_FROM_10MHZ_MASTER					long(MASTER_CLOCK_FREQ_10MHZ / 0.075)	// 75KHz from 10MHz master
#define		DIVIDER_50KHZ_FROM_10MHZ_MASTER					long(MASTER_CLOCK_FREQ_10MHZ / 0.05)	// 50KHz from 10MHz master
#define		DIVIDER_40KHZ_FROM_10MHZ_MASTER					long(MASTER_CLOCK_FREQ_10MHZ / 0.04)	// 40KHz from 10MHz master
#define		DIVIDER_30KHZ_FROM_10MHZ_MASTER					long(MASTER_CLOCK_FREQ_10MHZ / 0.03)	// 30KHz from 10MHz master
#define		DIVIDER_25KHZ_FROM_10MHZ_MASTER					long(MASTER_CLOCK_FREQ_10MHZ / 0.025)	// 25KHz from 10MHz master
#define		DIVIDER_20KHZ_FROM_10MHZ_MASTER					long(MASTER_CLOCK_FREQ_10MHZ / 0.02)	// 20KHz from 10MHz master
#define		DIVIDER_15KHZ_FROM_10MHZ_MASTER					long(MASTER_CLOCK_FREQ_10MHZ / 0.015)	// 15KHz from 10MHz master
#define		DIVIDER_10KHZ_FROM_10MHZ_MASTER					long(MASTER_CLOCK_FREQ_10MHZ / 0.01)	// 10KHz from 10MHz master
#define		DIVIDER_9KHZ_FROM_10MHZ_MASTER					long(MASTER_CLOCK_FREQ_10MHZ / 0.009)	// 9KHz from 10MHz master
#define		DIVIDER_8KHZ_FROM_10MHZ_MASTER					long(MASTER_CLOCK_FREQ_10MHZ / 0.008)	// 8KHz from 10MHz master
#define		DIVIDER_7KHZ_FROM_10MHZ_MASTER					long(MASTER_CLOCK_FREQ_10MHZ / 0.007)	// 7KHz from 10MHz master
#define		DIVIDER_6KHZ_FROM_10MHZ_MASTER					long(MASTER_CLOCK_FREQ_10MHZ / 0.006)	// 6KHz from 10MHz master
#define		DIVIDER_5KHZ_FROM_10MHZ_MASTER					long(MASTER_CLOCK_FREQ_10MHZ / 0.005)	// 5KHz from 10MHz master
#define		DIVIDER_4p2KHZ_FROM_10MHZ_MASTER				long(MASTER_CLOCK_FREQ_10MHZ / 0.0042); // 4.2kHz from 10MHz master
#define		DIVIDER_4KHZ_FROM_10MHZ_MASTER					long(MASTER_CLOCK_FREQ_10MHZ / 0.004)	// 4KHz from 10MHz master
#define		DIVIDER_2p5KHZ_FROM_10MHZ_MASTER				long(MASTER_CLOCK_FREQ_10MHZ / 0.0025)	// 2.5KHz from 10MHz master
#define		DIVIDER_2KHZ_FROM_10MHZ_MASTER					long(MASTER_CLOCK_FREQ_10MHZ / 0.002)	// 2KHz from 10MHz master
#define		DIVIDER_1KHZ_FROM_10MHZ_MASTER					long(MASTER_CLOCK_FREQ_10MHZ / 0.001)	// 1KHz from 10MHz master
#define		DIVIDER_500HZ_FROM_10MHZ_MASTER					long(MASTER_CLOCK_FREQ_10MHZ / 0.0005)	// 500Hz from 10MHz master
#define		DIVIDER_310HZ_FROM_10MHZ_MASTER					long(MASTER_CLOCK_FREQ_10MHZ / 0.00041)	// 310Hz from 10MHz master

#define		DIVIDER_10MHZ_FROM_20MHZ_MASTER					long(MASTER_CLOCK_FREQ_20MHZ / 10.0)	// 10MHz from 20MHz master
#define		DIVIDER_6MHZ_FROM_20MHZ_MASTER					long(MASTER_CLOCK_FREQ_20MHZ / 6.0)		// 6MHz from 20MHz master
#define		DIVIDER_5MHZ_FROM_20MHZ_MASTER					long(MASTER_CLOCK_FREQ_20MHZ / 5.0)		// 5MHz from 20MHz master
#define		DIVIDER_4MHZ_FROM_20MHZ_MASTER					long(MASTER_CLOCK_FREQ_20MHZ / 4.0)		// 4MHz from 20MHz master
#define		DIVIDER_2MHZ_FROM_20MHZ_MASTER					long(MASTER_CLOCK_FREQ_20MHZ / 2.0)		// 2MHz from 20MHz master
#define		DIVIDER_1p67MHZ_FROM_20MHZ_MASTER				long(MASTER_CLOCK_FREQ_20MHZ / 1.66)	// 1.67MHz from 20MHz master
#define		DIVIDER_1MHZ_FROM_20MHZ_MASTER					long(MASTER_CLOCK_FREQ_20MHZ / 1.0)		// 1MHz from 20MHz master
#define		DIVIDER_526KHZ_FROM_20MHZ_MASTER				long(MASTER_CLOCK_FREQ_20MHZ / 0.526315)// 526KHz (1.9uS) from 20MHz master
#define		DIVIDER_500KHZ_FROM_20MHZ_MASTER				long(MASTER_CLOCK_FREQ_20MHZ / 0.5)		// 500KHz from 20MHz master
#define		DIVIDER_400KHZ_FROM_20MHZ_MASTER				long(MASTER_CLOCK_FREQ_20MHZ / 0.4)		// 400KHz from 20MHz master
#define		DIVIDER_300KHZ_FROM_20MHZ_MASTER				long(MASTER_CLOCK_FREQ_20MHZ / 0.3)		// 300KHz from 20MHz master
#define		DIVIDER_200KHZ_FROM_20MHZ_MASTER				long(MASTER_CLOCK_FREQ_20MHZ / 0.2)		// 200KHz from 20MHz master
#define		DIVIDER_100KHZ_FROM_20MHZ_MASTER				long(MASTER_CLOCK_FREQ_20MHZ / 0.1)		// 100KHz from 20MHz master
#define		DIVIDER_75KHZ_FROM_20MHZ_MASTER					long(MASTER_CLOCK_FREQ_20MHZ / 0.075)	// 75KHz from 20MHz master
#define		DIVIDER_50KHZ_FROM_20MHZ_MASTER					long(MASTER_CLOCK_FREQ_20MHZ / 0.05)	// 50KHz from 20MHz master
#define		DIVIDER_40KHZ_FROM_20MHZ_MASTER					long(MASTER_CLOCK_FREQ_20MHZ / 0.04)	// 40KHz from 20MHz master
#define		DIVIDER_30KHZ_FROM_20MHZ_MASTER					long(MASTER_CLOCK_FREQ_20MHZ / 0.03)	// 30KHz from 20MHz master
#define		DIVIDER_25KHZ_FROM_20MHZ_MASTER					long(MASTER_CLOCK_FREQ_20MHZ / 0.025)	// 25KHz from 20MHz master
#define		DIVIDER_20KHZ_FROM_20MHZ_MASTER					long(MASTER_CLOCK_FREQ_20MHZ / 0.02)	// 20KHz from 20MHz master
#define		DIVIDER_15KHZ_FROM_20MHZ_MASTER					long(MASTER_CLOCK_FREQ_20MHZ / 0.015)	// 15KHz from 20MHz master
#define		DIVIDER_10KHZ_FROM_20MHZ_MASTER					long(MASTER_CLOCK_FREQ_20MHZ / 0.01)	// 10KHz from 20MHz master
#define		DIVIDER_9KHZ_FROM_20MHZ_MASTER					long(MASTER_CLOCK_FREQ_20MHZ / 0.009)	// 9KHz from 20MHz master
#define		DIVIDER_8KHZ_FROM_20MHZ_MASTER					long(MASTER_CLOCK_FREQ_20MHZ / 0.008)	// 8KHz from 20MHz master
#define		DIVIDER_7KHZ_FROM_20MHZ_MASTER					long(MASTER_CLOCK_FREQ_20MHZ / 0.007)	// 7KHz from 20MHz master
#define		DIVIDER_6KHZ_FROM_20MHZ_MASTER					long(MASTER_CLOCK_FREQ_20MHZ / 0.006)	// 6KHz from 20MHz master
#define		DIVIDER_5KHZ_FROM_20MHZ_MASTER					long(MASTER_CLOCK_FREQ_20MHZ / 0.005)	// 5KHz from 20MHz master
#define		DIVIDER_4KHZ_FROM_20MHZ_MASTER					long(MASTER_CLOCK_FREQ_20MHZ / 0.004)	// 2KHz from 20MHz master
#define		DIVIDER_2p5KHZ_FROM_20MHZ_MASTER				long(MASTER_CLOCK_FREQ_20MHZ / 0.0025)	// 2.5KHz from 20MHz master
#define		DIVIDER_2KHZ_FROM_20MHZ_MASTER					long(MASTER_CLOCK_FREQ_20MHZ / 0.002)	// 2KHz from 20MHz master
#define		DIVIDER_1KHZ_FROM_20MHZ_MASTER					long(MASTER_CLOCK_FREQ_20MHZ / 0.001)	// 1KHz from 20MHz master
#define		DIVIDER_500HZ_FROM_20MHZ_MASTER					long(MASTER_CLOCK_FREQ_20MHZ / 0.0005)	// 500Hz from 20MHz master
#define		DIVIDER_310HZ_FROM_20MHZ_MASTER					long(MASTER_CLOCK_FREQ_20MHZ / 0.00041)	// 310Hz from 20MHz master
//}}AFX_DEFINE_ACE_GROUP								

#define		LP_DUT_TED				"2872"
#define		QS_PRB_TED				"3057"
#define		ET_DUT_TED				"2959"

#define NUM_PLOTS				11

typedef enum
		{	
			A89303							= 1
		}	PRODUCT;

typedef enum
		{	
			FT_LIMITS						= 1,
			CI_LIMITS,
			ENG_LIMITS,
			PRB_LIMITS
        }	TESTLIMITS;
typedef enum
		{	
			PREBAKE							= 1,
			POSTBAKE
		}	PROBE_PASS;

typedef enum
		{	
			LP_20	= 1,
			ET_32
		}	PACKAGE;

typedef enum
		{	
			COLD_N40							= 1,
			ROOM,
			HOT_125,
			COLD_0,
			HOT_150
		}	TEMPER;

typedef enum
		{	
			CAS_11276							= 1,
			CAS_11278,
			CAS_11885,
			CAS_12119
		}	CAS;

typedef enum
		{
			DSS_SEQ							= 1,
			VBB_UVLO_SEQ,			//2
			VREG_UVLO_SEQ,			//3
			VREG_OVLO_SEQ,			//4
			BEMF_SEQ,				//5			
			ZERO_VBB_SEQ,			//6
			RDSON_SEQ,				//7
			TSD_SEQ,				//8
			VBB_CL_SEQ,				//9
			VDS_LOW_1_SEQ,			//10
			VDS_HIGH_SEQ,			//11
			IDDQ_SEQ,				//12
			PWM_SEQ,				//13
			FG_SEQ,					//14
			CP_SEQ,					//15
			CPTIME_SEQ,				//16
			VCPCLAMP_SEQ,			//17
			ADC_SEQ,				//18
			STRTUP_SEQ,				//19
			OUT_M_PAT_CAP_SEQ,		//20
			OUT_STARTUP_FUNC_SEQ,	//21
			OCL_SEQ,				//22
			DUTY_SEQ,				//23
			FIRST15IQ_SEQ,			//24
			VCP_UVLO_SEQ,			//25
			VBB_OVLO_19V_SEQ,		//26
			VBB_OVLO_40V_SEQ,		//27
			VREG_LL_SEQ,			//28
			VBB_IBB_SEQ,			//29
			WAKE_SEQ,				//30
			VDS_VOCL_SEQ,			//31
			BEMF40V_SEQ,			//32
			OCL_TRIP_SEQ,			//33
			VREF_OCL_SEQ,			//34
			VBB_8V_UVLO_SEQ,		//35
			VBBRAMP_SEQ,			//36
			VDS_OCLSEL_SEQ,			//37
			PRE_SHOVE_SEQ,			//38
			BEMF_5p5V_0MV_SEQ,		//39
			BEMF_5p5V_200MV_SEQ,	//40
			BEMF_5p5V_50MV_SEQ,		//41
			BEMF_5p5V_300MV_SEQ,	//42
			BEMF_5p5V_550MV_SEQ,	//43
			BEMF_40V_0MV_SEQ,		//44
			BEMF_40V_200MV_SEQ,		//45
			BEMF_40V_50MV_SEQ,		//46
			BEMF_40V_300MV_SEQ,		//47
			BEMF_40V_550MV_SEQ,		//48
			VBB_COMP_SEQ,			//49
			LOGIC_THRESHOLD_SEQ,	//50
			LOGIC_ILIMIT_SEQ		//51
			}		SEQUENCES;		
#define		NUM_SEQ					52

typedef enum
{
			DSS_NORM						=	1,			// Tag 1
			WRITE_2BYTE,						// 2
			WRITE_3BYTE,						// 3
			READ_2BYTE,							// 4
			READ_3BYTE,							// 5
			DCONOFF,							// 6
			FG_low,								// 7
			IDDQ,								// 8
			READ_ALL_20_CHECKERBOARD,			// 9
			READ_ALL_20_REVERSECHECKERBOARD,	// 10
			READ_ALL_20_HIGH,					//11
			READ_ALL_20_LOW,					//12
			READ_ALL_32_EE_REGISTERS,			//13
			PRESHOVE,							//14
			SHOVE,								//15
			SPD_ZERO,							//16
			SPD_ONE,							//17
			WRITE_SPECIAL						//18
}		 	TAGS;											// number of vector tags to load
#define		NUM_TAGS						18

typedef enum
{
			READ_16 = 0,
			COMPARE_CHECKERBOARD,
			COMPARE_REVERSE_CHECKERBOARD,
			COMPARE_HIGH,
			COMPARE_LOW
}			EE_TYPE;

typedef enum
		{	
			DAC1							= 1,
			DAC2,
			DAC4,
			DAC8,
			DAC16,
			DAC_FULLSCALE,
			DAC_LS
		}	OCL_DAC;

#define		NUM_DRIVERS						6
#define		ROOM_FT_TRIM_GP1				0x001
#define		VBB_MIN							5.5
#define		VBB_MAX							40.0
#define		VBB_NOM							12.0
#define		VCP_NOM							7.3
#define		LGC_OUT_MAX						6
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


// Site 1 on ETS300B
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
// Site 2 on ETS300B
#define		APU12						12
#define		APU13						13
#define		APU14						14
#define		APU15						15
#define		APU16						16
#define		APU17						17
#define		APU18						18
#define		APU19						19
#define		APU20						20
#define		APU21						21
#define		APU22						22
#define		APU23						23
// Site 3 on ETS300B						
#define		APU24						24
#define		APU25						25
#define		APU26						26
#define		APU27						27
#define		APU28						28
#define		APU29						29
#define		APU30						30
#define		APU31						31
#define		APU32						32
#define		APU33						33
#define		APU34						34
#define		APU35						35
// Site 4 on ETS300B						
#define		APU36						36
#define		APU37						37
#define		APU38						38
#define		APU39						39
#define		APU40						40
#define		APU41						41
#define		APU42						42
#define		APU43						43
#define		APU44						44
#define		APU45						45
#define		APU46						46
#define		APU47						47
											
// Site 1 on ETS300B
#define		SPU0							0
#define		SPU1							1
// Site 2 on ETS300B						
#define		SPU2							2
#define		SPU3							3	
// Site 3 on ETS300B						
#define		SPU36							36
#define		SPU37							37
// Site 4 on ETS300B						
#define		SPU38							38
#define		SPU39							39

// Site 1 on ETS300B
#define		MPU10							10
// Site 2 on ETS300B						
#define		MPU16							16
// Site 3 on ETS300B						
#define		MPU26							26
// Site 4 on ETS300B						
#define		MPU32							32

// Site 1 on ETS300B						
#define		QMS0							0
#define		QMS2							2
// Site 2 on ETS300B						
#define		QMS1							1
// Site 3 on ETS300B						
// Site 4 on ETS300B						
#define		QMS3							3
// Site 5 on ETS300B						
#define		QMS4							4
// Site 6 on ETS300B						
#define		QMS5							5
// Site 7 on ETS300B						
#define		QMS6							6
// Site 8 on ETS300B						
#define		QMS7							7
				
#define 	QMS0_S1				0		//QMS0
#define 	QMS1_S1				2		//QMS2
#define 	QMS0_S2				1		//QMS0
#define 	QMS1_S2				3		//QMS2
#define 	QMS0_S3				4		//QMS0
#define 	QMS1_S3				6		//QMS2
#define 	QMS0_S4				5		//QMS0
#define 	QMS1_S4				7		//QMS2


// Site 1 on ETS300B
#define		DCHAN0							0
#define		DCHAN1							1
#define		DCHAN2							2
#define		DCHAN3							3
#define		DCHAN4							4
#define		DCHAN5							5
#define		DCHAN6							6
#define		DCHAN7							7
// Site 2 on ETS300B						
#define		DCHAN8							8	
#define		DCHAN9							9
#define		DCHAN10							10	
#define		DCHAN11							11
#define		DCHAN12							12
#define		DCHAN13							13	
#define		DCHAN14							14
#define		DCHAN15							15
// Site 3 on ETS300B						
#define		DCHAN16							16
#define		DCHAN17							17	
#define		DCHAN18							18
#define		DCHAN19							19
#define		DCHAN20							20
#define		DCHAN21							21
#define		DCHAN22							22
#define		DCHAN23							23
// Site 4 on ETS300B						
#define		DCHAN24							24	
#define		DCHAN25							25
#define		DCHAN26							26
#define		DCHAN27							27
#define		DCHAN28							28
#define		DCHAN29							29
#define		DCHAN30							30	
#define		DCHAN31							31

//{{AFX_DEFINE_ACE_GROUP( RESOURCES )			
//VBB2, FF2 = APU0
//PWM = APU1
//LSS1, OUTC = APU2
//OUTB, LSS2, FF1 = APU3
//EPAD, OUTA = APU4
//FG = APU5
//- = APU6
//VBB1, CP2 = APU7
//CTAP = APU8
//CP1 = APU9
//- = APU10
//VCP = APU11

#define 	S1_VBB2_APU				APU0
#define 	S2_VBB2_APU				APU12
#define 	S3_VBB2_APU				APU24
#define 	S4_VBB2_APU				APU36

#define 	S1_FF2_APU				APU0
#define 	S2_FF2_APU				APU12
#define 	S3_FF2_APU				APU24
#define 	S4_FF2_APU				APU36

#define 	S1_PWM_APU				APU1
#define 	S2_PWM_APU				APU13
#define 	S3_PWM_APU				APU25
#define 	S4_PWM_APU				APU37

#define 	S1_LSS1_APU				APU2
#define 	S2_LSS1_APU				APU14
#define 	S3_LSS1_APU				APU26
#define 	S4_LSS1_APU				APU38

#define 	S1_OUTC_APU				APU2
#define 	S2_OUTC_APU				APU14
#define 	S3_OUTC_APU				APU26
#define 	S4_OUTC_APU				APU38

#define 	S1_OUTB_APU				APU3
#define 	S2_OUTB_APU				APU15
#define 	S3_OUTB_APU				APU27
#define 	S4_OUTB_APU				APU39

#define 	S1_LSS2_APU				APU3
#define 	S2_LSS2_APU				APU15
#define 	S3_LSS2_APU				APU27
#define 	S4_LSS2_APU				APU39

#define 	S1_FF1_APU				APU3
#define 	S2_FF1_APU				APU15
#define 	S3_FF1_APU				APU27
#define 	S4_FF1_APU				APU39

#define 	S1_EPAD_APU				APU4
#define 	S2_EPAD_APU				APU16
#define 	S3_EPAD_APU				APU28
#define 	S4_EPAD_APU				APU40

#define 	S1_OUTA_APU				APU4
#define 	S2_OUTA_APU				APU16
#define 	S3_OUTA_APU				APU28
#define 	S4_OUTA_APU				APU40

#define 	S1_FG_APU				APU5
#define 	S2_FG_APU				APU17
#define 	S3_FG_APU				APU29
#define 	S4_FG_APU				APU41

#define 	S1_OUTA2_APU			APU6
#define 	S2_OUTA2_APU			APU18
#define 	S3_OUTA2_APU			APU30
#define 	S4_OUTA2_APU			APU42


#define 	S1_VBB1_APU				APU7
#define 	S2_VBB1_APU				APU19
#define 	S3_VBB1_APU				APU31
#define 	S4_VBB1_APU				APU43

#define 	S1_CP2_APU				APU7
#define 	S2_CP2_APU				APU19
#define 	S3_CP2_APU				APU31
#define 	S4_CP2_APU				APU43


#define 	S1_CTAP_APU				APU8
#define 	S2_CTAP_APU				APU20
#define 	S3_CTAP_APU				APU32
#define 	S4_CTAP_APU				APU44

#define 	S1_OUTB2_APU			APU8
#define 	S2_OUTB2_APU			APU20
#define 	S3_OUTB2_APU			APU32
#define 	S4_OUTB2_APU			APU44


#define 	S1_CP1_APU				APU9
#define 	S2_CP1_APU				APU21
#define 	S3_CP1_APU				APU33
#define 	S4_CP1_APU				APU45

#define 	S1_OUTC2_APU			APU9
#define 	S2_OUTC2_APU			APU21
#define 	S3_OUTC2_APU			APU33
#define 	S4_OUTC2_APU			APU45

#define 	S1_PULLUP_APU			APU10
#define 	S2_PULLUP_APU			APU22
#define 	S3_PULLUP_APU			APU34
#define 	S4_PULLUP_APU			APU46


#define 	S1_VCP_APU				APU11
#define 	S2_VCP_APU				APU23
#define 	S3_VCP_APU				APU35
#define 	S4_VCP_APU				APU47








#define		GP_CONTACT1			1100
#define		GP_CONTACT2			1101
#define		GP_CONTACT_EVEN		1102
#define		GP_CONTACT_ODD		1103
#define		GP_OUT_APU			1104

#define		GP_VBB_SPU			1105
#define		GP_CTAP_SPU			1106
#define		GP_OUT_SPU			1107
#define		GP_VBB2_SPU			1107
#define		GP_OUT2_SPU			1108
#define		GP_SPU0				1107

#define		GP_QMS				1109	// OUTx, FG, SPD, DIR
#define		GP_OUT_QMS			1109
#define		GP_TEST_QMS			1109

#define		GP_VCP_SPU			1110
#define		GP_PU_SPU			1110

#define		GP_LSS_MPU			1111
#define		GP_VBB_MPU			1111
#define		GP_PU_MPU			1111
#define		GP_VCP_MPU			1111
#define		GP_OUT_MPU			1111

#define		GP_RD_QMS			1114	// RD, OUTxBuff, CPx, Vref, Vbb
#define		GP_FF1_QMS			1114
#define		GP_FF2_QMS			1114
#define		GP_VBB_QMS			1114

#define		GP_QMS2				1115
#define		GP_CP1_QMS			1115
#define		GP_CP2_QMS			1115
#define		GP_CTAP_QMS			1115

#define		GP_OUT_AB_APU		1116


#define		GP_OUTC_APU			2000
#define		GP_PWM_APU			2001
#define		GP_VBB_APU			2002
#define		GP_CTAP_APU			2003
#define		GP_OUTB_APU			2004
#define		GP_LSS2_APU			2004
#define		GP_OUTA_APU			2005
#define		GP_EPAD_APU			2006
#define		GP_FG_APU			2007
#define		GP_VCP_APU			2008
#define		GP_NC_APU			2009
#define		GP_CP1_APU			2010
//#define		GP_VREF_PREBIAS_APU 2010
#define		GP_CP2_APU			2011
#define		GP_VBB1_APU			2011
#define		GP_FF1_APU			2012
#define		GP_HSGATE_APU		2013
#define		GP_PU_APU			2014
////#define		GP_OUTA3_APU		2015
////#define		GP_OUTB3_APU		2016
////#define		GP_OUTC3_APU		2017
#define		GP_LSS_APU			2018
#define		GP_FF2_APU			2021
////#define		GP_OUTTRISTATE_APU	2022
#define		GP_LGC_OUT_APU		2023
#define		GP_LGC_IN_APU		2024
#define		GP_FF1_AND_FF2_APU	2025

#define		GP_OUTA2_APU		2026
#define		GP_OUTB2_APU		2027
#define		GP_OUTC2_APU		2028

//}}AFX_DEFINE_ACE_GROUP
//{{AFX_DEFINE_ACE_GROUP( MOAAB bits )	

//5947 CBIT defines
#define		FF1_TO_PULLUP						CBIT_0
#define		OUTA_TO_BUFFER						CBIT_2
#define		FG_TO_PULLUP						CBIT_3
#define		FG_TO_BUFFER						CBIT_4
#define		OUTC_TO_BUFFER						CBIT_6
#define		FF2_TO_PULLUP						CBIT_7
#define		PAD_TO_PIN11						CBIT_8
#define		VBB_TO_CAP							CBIT_9
#define		CP1_TO_VBB							CBIT_10
#define		LSS1_TO_LOPIN0						CBIT_11
#define		OUTB_TO_BUFFER						CBIT_13
#define		SPARE_CBIT14_K14					CBIT_14
#define		SITE_CHECK_K15						CBIT_15
#define		LSS2_TO_LOPIN5						CBIT_18
#define		OUTA_TO_PIN16						CBIT_19
#define		OUTB_TO_PIN23						CBIT_20
#define		OUTC_TO_PIN26						CBIT_21
#define		PWM_TO_BUFFER						CBIT_22
#define		OUTA_IN_TO_BUFFER					CBIT_23
#define		FF2_IN_TO_BUFFER					CBIT_24
#define		FF1_TO_BUFFER						CBIT_25
#define		FF2_TO_BUFFER						CBIT_27
#define		VBB1_TO_VBB2						CBIT_28
#define		VBB1_TO_VBB2						CBIT_28
#define		FG_PWM_REMOVE_FORCE					CBIT_32
#define		FF2_REMOVE_FORCE					CBIT_33
#define		FF1_REMOVE_FORCE					CBIT_34
#define		OUTA_REMOVE_FORCE					CBIT_35
#define		OUTB_REMOVE_FORCE					CBIT_36
#define		OUTB_IN_TO_BUFFER					CBIT_38


//opens
#define		VBB2_MPU_o			PIN0_MPU_o
#define		VBB2_SPU_o			PIN0_SPU_o
#define		VBB2_APU_o			PIN0_APU_o
#define		VBB2_BUS_o			PIN0_BUS_o
#define		VBB2_DCHAN_o		PIN0_DCHAN_o
#define		VBB2_QMS_o			PIN0_QMS_o

#define		OUTA_LOAD_MPU_o		PIN1_MPU_o
#define		OUTA_LOAD_SPU_o		PIN1_SPU_o
#define		OUTA_LOAD_APU_o		PIN1_APU_o
#define		OUTA_LOAD_BUS_o		PIN1_BUS_o
#define		OUTA_LOAD_DCHAN_o	PIN1_DCHAN_o
#define		OUTA_LOAD_QMS_o		PIN1_QMS_o

#define		FF2_MPU_o			PIN2_MPU_o
#define		FF2_SPU_o			PIN2_SPU_o
#define		FF2_APU_o			PIN2_APU_o
#define		FF2_BUS_o			PIN2_BUS_o
#define		FF2_DCHAN_o			PIN2_DCHAN_o
#define		FF2_QMS_o			PIN2_QMS_o

#define		OUTB_LOAD_MPU_o		PIN4_MPU_o
#define		OUTB_LOAD_SPU_o		PIN4_SPU_o
#define		OUTB_LOAD_APU_o		PIN4_APU_o
#define		OUTB_LOAD_BUS_o		PIN4_BUS_o
#define		OUTB_LOAD_DCHAN_o	PIN4_DCHAN_o
#define		OUTB_LOAD_QMS_o		PIN4_QMS_o

#define		PWM_MPU_o		PIN5_MPU_o
#define		PWM_SPU_o		PIN5_SPU_o
#define		PWM_APU_o		PIN5_APU_o
#define		PWM_BUS_o		PIN5_BUS_o
#define		PWM_DCHAN_o		PIN5_DCHAN_o
#define		PWM_QMS_o		PIN5_QMS_o

#define		LSS1_MPU_o		PIN6_MPU_o
#define		LSS1_SPU_o		PIN6_SPU_o
#define		LSS1_APU_o		PIN6_APU_o
#define		LSS1_BUS_o		PIN6_BUS_o
#define		LSS1_DCHAN_o	PIN6_DCHAN_o
#define		LSS1_QMS_o		PIN6_QMS_o

#define		OUTC_MPU_o		PIN7_MPU_o
#define		OUTC_SPU_o		PIN7_SPU_o
#define		OUTC_APU_o		PIN7_APU_o
#define		OUTC_BUS_o		PIN7_BUS_o
#define		OUTC_DCHAN_o	PIN7_DCHAN_o
#define		OUTC_QMS_o		PIN7_QMS_o

#define		OUTB_MPU_o		PIN8_MPU_o
#define		OUTB_SPU_o		PIN8_SPU_o
#define		OUTB_APU_o		PIN8_APU_o
#define		OUTB_BUS_o		PIN8_BUS_o
#define		OUTB_DCHAN_o	PIN8_DCHAN_o
#define		OUTB_QMS_o		PIN8_QMS_o

#define		LSS2_MPU_o		PIN9_MPU_o
#define		LSS2_SPU_o		PIN9_SPU_o
#define		LSS2_APU_o		PIN9_APU_o
#define		LSS2_BUS_o		PIN9_BUS_o
#define		LSS2_DCHAN_o	PIN9_DCHAN_o
#define		LSS2_QMS_o		PIN9_QMS_o

#define		FF1_MPU_o		PIN10_MPU_o
#define		FF1_SPU_o		PIN10_SPU_o
#define		FF1_APU_o		PIN10_APU_o
#define		FF1_BUS_o		PIN10_BUS_o
#define		FF1_DCHAN_o		PIN10_DCHAN_o
#define		FF1_QMS_o		PIN10_QMS_o

#define		EPAD_MPU_o		PIN11_MPU_o
#define		EPAD_SPU_o		PIN11_SPU_o
#define		EPAD_APU_o		PIN11_APU_o
#define		EPAD_BUS_o		PIN11_BUS_o
#define		EPAD_DCHAN_o	PIN11_DCHAN_o
#define		EPAD_QMS_o		PIN11_QMS_o

#define		OUTA_MPU_o		PIN13_MPU_o
#define		OUTA_SPU_o		PIN13_SPU_o
#define		OUTA_APU_o		PIN13_APU_o
#define		OUTA_BUS_o		PIN13_BUS_o
#define		OUTA_DCHAN_o	PIN13_DCHAN_o
#define		OUTA_QMS_o		PIN13_QMS_o

#define		OUTC_LOAD_MPU_o		PIN14_MPU_o
#define		OUTC_LOAD_SPU_o		PIN14_SPU_o
#define		OUTC_LOAD_APU_o		PIN14_APU_o
#define		OUTC_LOAD_BUS_o		PIN14_BUS_o
#define		OUTC_LOAD_DCHAN_o	PIN14_DCHAN_o
#define		OUTC_LOAD_QMS_o		PIN14_QMS_o


#define		FG_MPU_o		PIN15_MPU_o
#define		FG_SPU_o		PIN15_SPU_o
#define		FG_APU_o		PIN15_APU_o
#define		FG_BUS_o		PIN15_BUS_o
#define		FG_DCHAN_o		PIN15_DCHAN_o
#define		FG_QMS_o		PIN15_QMS_o


#define		OUTA2_MPU_o		PIN16_MPU_o
#define		OUTA2_SPU_o		PIN16_SPU_o
#define		OUTA2_APU_o		PIN16_APU_o
#define		OUTA2_BUS_o		PIN16_BUS_o
#define		OUTA2_DCHAN_o	PIN16_DCHAN_o
#define		OUTA2_QMS_o		PIN16_QMS_o

#define		OUTA_BUFFER_MPU_o			PIN18_MPU_o
#define		OUTA_BUFFER_SPU_o			PIN18_SPU_o
#define		OUTA_BUFFER_APU_o			PIN18_APU_o
#define		OUTA_BUFFER_BUS_o			PIN18_BUS_o
#define		OUTA_BUFFER_DCHAN_o			PIN18_DCHAN_o
#define		OUTA_BUFFER_QMS_o			PIN18_QMS_o

#define		VBB1_MPU_o		PIN19_MPU_o
#define		VBB1_SPU_o		PIN19_SPU_o
#define		VBB1_APU_o		PIN19_APU_o
#define		VBB1_BUS_o		PIN19_BUS_o
#define		VBB1_DCHAN_o	PIN19_DCHAN_o
#define		VBB1_QMS_o		PIN19_QMS_o

#define		CP2_MPU_o		PIN20_MPU_o
#define		CP2_SPU_o		PIN20_SPU_o
#define		CP2_APU_o		PIN20_APU_o
#define		CP2_BUS_o		PIN20_BUS_o
#define		CP2_DCHAN_o		PIN20_DCHAN_o
#define		CP2_QMS_o		PIN20_QMS_o

#define		OUTB_BUFFER_MPU_o			PIN21_MPU_o
#define		OUTB_BUFFER_SPU_o			PIN21_SPU_o
#define		OUTB_BUFFER_APU_o			PIN21_APU_o
#define		OUTB_BUFFER_BUS_o			PIN21_BUS_o
#define		OUTB_BUFFER_DCHAN_o			PIN21_DCHAN_o
#define		OUTB_BUFFER_QMS_o			PIN21_QMS_o

#define		CTAP_MPU_o		PIN22_MPU_o
#define		CTAP_SPU_o		PIN22_SPU_o
#define		CTAP_APU_o		PIN22_APU_o
#define		CTAP_BUS_o		PIN22_BUS_o
#define		CTAP_DCHAN_o	PIN22_DCHAN_o
#define		CTAP_QMS_o		PIN22_QMS_o

#define		OUTB2_MPU_o		PIN23_MPU_o
#define		OUTB2_SPU_o		PIN23_SPU_o
#define		OUTB2_APU_o		PIN23_APU_o
#define		OUTB2_BUS_o		PIN23_BUS_o
#define		OUTB2_DCHAN_o	PIN23_DCHAN_o
#define		OUTB2_QMS_o		PIN23_QMS_o

#define		CP1_MPU_o		PIN25_MPU_o
#define		CP1_SPU_o		PIN25_SPU_o
#define		CP1_APU_o		PIN25_APU_o
#define		CP1_BUS_o		PIN25_BUS_o
#define		CP1_DCHAN_o		PIN25_DCHAN_o
#define		CP1_QMS_o		PIN25_QMS_o

#define		OUTC2_MPU_o		PIN26_MPU_o
#define		OUTC2_SPU_o		PIN26_SPU_o
#define		OUTC2_APU_o		PIN26_APU_o
#define		OUTC2_BUS_o		PIN26_BUS_o
#define		OUTC2_DCHAN_o	PIN26_DCHAN_o
#define		OUTC2_QMS_o		PIN26_QMS_o

#define		OUTC_BUFFER_MPU_o			PIN27_MPU_o
#define		OUTC_BUFFER_SPU_o			PIN27_SPU_o
#define		OUTC_BUFFER_APU_o			PIN27_APU_o
#define		OUTC_BUFFER_BUS_o			PIN27_BUS_o
#define		OUTC_BUFFER_DCHAN_o			PIN27_DCHAN_o
#define		OUTC_BUFFER_QMS_o			PIN27_QMS_o


#define		PULLUP_MPU_o	PIN29_MPU_o
#define		PULLUP_SPU_o	PIN29_SPU_o
#define		PULLUP_APU_o	PIN29_APU_o
#define		PULLUP_BUS_o	PIN29_BUS_o
#define		PULLUP_DCHAN_o	PIN29_DCHAN_o
#define		PULLUP_QMS_o	PIN29_QMS_o

#define		VCP_MPU_o		PIN30_MPU_o
#define		VCP_SPU_o		PIN30_SPU_o
#define		VCP_APU_o		PIN30_APU_o
#define		VCP_BUS_o		PIN30_BUS_o
#define		VCP_DCHAN_o		PIN30_DCHAN_o
#define		VCP_QMS_o		PIN30_QMS_o




//closes
#define		VBB2_MPU_c			PIN0_MPU_c
#define		VBB2_SPU_c			PIN0_SPU_c
#define		VBB2_APU_c			PIN0_APU_c
#define		VBB2_BUS_c			PIN0_BUS_c
#define		VBB2_DCHAN_c		PIN0_DCHAN_c
#define		VBB2_QMS_c			PIN0_QMS_c

#define		OUTA_LOAD_MPU_c		PIN1_MPU_c
#define		OUTA_LOAD_SPU_c		PIN1_SPU_c
#define		OUTA_LOAD_APU_c		PIN1_APU_c
#define		OUTA_LOAD_BUS_c		PIN1_BUS_c
#define		OUTA_LOAD_DCHAN_c	PIN1_DCHAN_c
#define		OUTA_LOAD_QMS_c		PIN1_QMS_c

#define		FF2_MPU_c			PIN2_MPU_c
#define		FF2_SPU_c			PIN2_SPU_c
#define		FF2_APU_c			PIN2_APU_c
#define		FF2_BUS_c			PIN2_BUS_c
#define		FF2_DCHAN_c			PIN2_DCHAN_c
#define		FF2_QMS_c			PIN2_QMS_c

#define		OUTB_LOAD_MPU_c		PIN4_MPU_c
#define		OUTB_LOAD_SPU_c		PIN4_SPU_c
#define		OUTB_LOAD_APU_c		PIN4_APU_c
#define		OUTB_LOAD_BUS_c		PIN4_BUS_c
#define		OUTB_LOAD_DCHAN_c	PIN4_DCHAN_c
#define		OUTB_LOAD_QMS_c		PIN4_QMS_c

#define		PWM_MPU_c		PIN5_MPU_c
#define		PWM_SPU_c		PIN5_SPU_c
#define		PWM_APU_c		PIN5_APU_c
#define		PWM_BUS_c		PIN5_BUS_c
#define		PWM_DCHAN_c		PIN5_DCHAN_c
#define		PWM_QMS_c		PIN5_QMS_c

#define		LSS1_MPU_c		PIN6_MPU_c
#define		LSS1_SPU_c		PIN6_SPU_c
#define		LSS1_APU_c		PIN6_APU_c
#define		LSS1_BUS_c		PIN6_BUS_c
#define		LSS1_DCHAN_c	PIN6_DCHAN_c
#define		LSS1_QMS_c		PIN6_QMS_c

#define		OUTC_MPU_c		PIN7_MPU_c
#define		OUTC_SPU_c		PIN7_SPU_c
#define		OUTC_APU_c		PIN7_APU_c
#define		OUTC_BUS_c		PIN7_BUS_c
#define		OUTC_DCHAN_c	PIN7_DCHAN_c
#define		OUTC_QMS_c		PIN7_QMS_c

#define		OUTB_MPU_c		PIN8_MPU_c
#define		OUTB_SPU_c		PIN8_SPU_c
#define		OUTB_APU_c		PIN8_APU_c
#define		OUTB_BUS_c		PIN8_BUS_c
#define		OUTB_DCHAN_c	PIN8_DCHAN_c
#define		OUTB_QMS_c		PIN8_QMS_c

#define		LSS2_MPU_c		PIN9_MPU_c
#define		LSS2_SPU_c		PIN9_SPU_c
#define		LSS2_APU_c		PIN9_APU_c
#define		LSS2_BUS_c		PIN9_BUS_c
#define		LSS2_DCHAN_c	PIN9_DCHAN_c
#define		LSS2_QMS_c		PIN9_QMS_c

#define		FF1_MPU_c		PIN10_MPU_c
#define		FF1_SPU_c		PIN10_SPU_c
#define		FF1_APU_c		PIN10_APU_c
#define		FF1_BUS_c		PIN10_BUS_c
#define		FF1_DCHAN_c		PIN10_DCHAN_c
#define		FF1_QMS_c		PIN10_QMS_c

#define		EPAD_MPU_c		PIN11_MPU_c
#define		EPAD_SPU_c		PIN11_SPU_c
#define		EPAD_APU_c		PIN11_APU_c
#define		EPAD_BUS_c		PIN11_BUS_c
#define		EPAD_DCHAN_c	PIN11_DCHAN_c
#define		EPAD_QMS_c		PIN11_QMS_c

#define		OUTA_MPU_c		PIN13_MPU_c
#define		OUTA_SPU_c		PIN13_SPU_c
#define		OUTA_APU_c		PIN13_APU_c
#define		OUTA_BUS_c		PIN13_BUS_c
#define		OUTA_DCHAN_c	PIN13_DCHAN_c
#define		OUTA_QMS_c		PIN13_QMS_c

#define		OUTC_LOAD_MPU_c		PIN14_MPU_c
#define		OUTC_LOAD_SPU_c		PIN14_SPU_c
#define		OUTC_LOAD_APU_c		PIN14_APU_c
#define		OUTC_LOAD_BUS_c		PIN14_BUS_c
#define		OUTC_LOAD_DCHAN_c	PIN14_DCHAN_c
#define		OUTC_LOAD_QMS_c		PIN14_QMS_c


#define		FG_MPU_c		PIN15_MPU_c
#define		FG_SPU_c		PIN15_SPU_c
#define		FG_APU_c		PIN15_APU_c
#define		FG_BUS_c		PIN15_BUS_c
#define		FG_DCHAN_c		PIN15_DCHAN_c
#define		FG_QMS_c		PIN15_QMS_c


#define		OUTA2_MPU_c		PIN16_MPU_c
#define		OUTA2_SPU_c		PIN16_SPU_c
#define		OUTA2_APU_c		PIN16_APU_c
#define		OUTA2_BUS_c		PIN16_BUS_c
#define		OUTA2_DCHAN_c	PIN16_DCHAN_c
#define		OUTA2_QMS_c		PIN16_QMS_c

#define		OUTA_BUFFER_MPU_c			PIN18_MPU_c
#define		OUTA_BUFFER_SPU_c			PIN18_SPU_c
#define		OUTA_BUFFER_APU_c			PIN18_APU_c
#define		OUTA_BUFFER_BUS_c			PIN18_BUS_c
#define		OUTA_BUFFER_DCHAN_c			PIN18_DCHAN_c
#define		OUTA_BUFFER_QMS_c			PIN18_QMS_c

#define		VBB1_MPU_c		PIN19_MPU_c
#define		VBB1_SPU_c		PIN19_SPU_c
#define		VBB1_APU_c		PIN19_APU_c
#define		VBB1_BUS_c		PIN19_BUS_c
#define		VBB1_DCHAN_c	PIN19_DCHAN_c
#define		VBB1_QMS_c		PIN19_QMS_c

#define		CP2_MPU_c		PIN20_MPU_c
#define		CP2_SPU_c		PIN20_SPU_c
#define		CP2_APU_c		PIN20_APU_c
#define		CP2_BUS_c		PIN20_BUS_c
#define		CP2_DCHAN_c		PIN20_DCHAN_c
#define		CP2_QMS_c		PIN20_QMS_c

#define		OUTB_BUFFER_MPU_c			PIN21_MPU_c
#define		OUTB_BUFFER_SPU_c			PIN21_SPU_c
#define		OUTB_BUFFER_APU_c			PIN21_APU_c
#define		OUTB_BUFFER_BUS_c			PIN21_BUS_c
#define		OUTB_BUFFER_DCHAN_c			PIN21_DCHAN_c
#define		OUTB_BUFFER_QMS_c			PIN21_QMS_c


#define		CTAP_MPU_c		PIN22_MPU_c
#define		CTAP_SPU_c		PIN22_SPU_c
#define		CTAP_APU_c		PIN22_APU_c
#define		CTAP_BUS_c		PIN22_BUS_c
#define		CTAP_DCHAN_c	PIN22_DCHAN_c
#define		CTAP_QMS_c		PIN22_QMS_c

#define		OUTB2_MPU_c		PIN23_MPU_c
#define		OUTB2_SPU_c		PIN23_SPU_c
#define		OUTB2_APU_c		PIN23_APU_c
#define		OUTB2_BUS_c		PIN23_BUS_c
#define		OUTB2_DCHAN_c	PIN23_DCHAN_c
#define		OUTB2_QMS_c		PIN23_QMS_c

#define		CP1_MPU_c		PIN25_MPU_c
#define		CP1_SPU_c		PIN25_SPU_c
#define		CP1_APU_c		PIN25_APU_c
#define		CP1_BUS_c		PIN25_BUS_c
#define		CP1_DCHAN_c		PIN25_DCHAN_c
#define		CP1_QMS_c		PIN25_QMS_c

#define		OUTC2_MPU_c		PIN26_MPU_c
#define		OUTC2_SPU_c		PIN26_SPU_c
#define		OUTC2_APU_c		PIN26_APU_c
#define		OUTC2_BUS_c		PIN26_BUS_c
#define		OUTC2_DCHAN_c	PIN26_DCHAN_c
#define		OUTC2_QMS_c		PIN26_QMS_c

#define		OUTC_BUFFER_MPU_c			PIN27_MPU_c
#define		OUTC_BUFFER_SPU_c			PIN27_SPU_c
#define		OUTC_BUFFER_APU_c			PIN27_APU_c
#define		OUTC_BUFFER_BUS_c			PIN27_BUS_c
#define		OUTC_BUFFER_DCHAN_c			PIN27_DCHAN_c
#define		OUTC_BUFFER_QMS_c			PIN27_QMS_c

#define		PULLUP_MPU_c	PIN29_MPU_c
#define		PULLUP_SPU_c	PIN29_SPU_c
#define		PULLUP_APU_c	PIN29_APU_c
#define		PULLUP_BUS_c	PIN29_BUS_c
#define		PULLUP_DCHAN_c	PIN29_DCHAN_c
#define		PULLUP_QMS_c	PIN29_QMS_c

#define		VCP_MPU_c		PIN30_MPU_c
#define		VCP_SPU_c		PIN30_SPU_c
#define		VCP_APU_c		PIN30_APU_c
#define		VCP_BUS_c		PIN30_BUS_c
#define		VCP_DCHAN_c		PIN30_DCHAN_c
#define		VCP_QMS_c		PIN30_QMS_c

#define		NC_MPU_c		PIN30_MPU_c
#define		NC_SPU_c		PIN30_SPU_c
#define		NC_APU_c		PIN30_APU_c
#define		NC_BUS_c		PIN30_BUS_c
#define		NC_DCHAN_c		PIN30_DCHAN_c
#define		NC_QMS_c		PIN30_QMS_c


#define		LSS1_SPU_LO_c			LO_PIN0_SPU_c					
#define		LSS1_MPU_LO_c			LO_PIN0_MPU_c
#define		LSS1_APU_LO_c			LO_PIN0_APU_c
#define		LSS1_QMS_LO_c			LO_PIN0_QMS_c

#define		LSS2_SPU_LO_c			LO_PIN5_SPU_c					
#define		LSS2_MPU_LO_c			LO_PIN5_MPU_c
#define		LSS2_APU_LO_c			LO_PIN5_APU_c
#define		LSS2_QMS_LO_c			LO_PIN5_QMS_c

#define		VBB1_SPU_LO_c			LO_PIN2_SPU_c					
#define		VBB1_MPU_LO_c			LO_PIN2_MPU_c
#define		VBB1_APU_LO_c			LO_PIN2_APU_c
#define		VBB1_QMS_LO_c			LO_PIN2_QMS_c

#define		VBB2_SPU_LO_c			LO_PIN3_SPU_c					
#define		VBB2_MPU_LO_c			LO_PIN3_MPU_c
#define		VBB2_APU_LO_c			LO_PIN3_APU_c
#define		VBB2_QMS_LO_c			LO_PIN3_QMS_c


#define		LSS1_SPU_LO_o			LO_PIN0_SPU_o					
#define		LSS1_MPU_LO_o			LO_PIN0_MPU_o
#define		LSS1_APU_LO_o			LO_PIN0_APU_o
#define		LSS1_QMS_LO_o			LO_PIN0_QMS_o

#define		LSS2_SPU_LO_o			LO_PIN5_SPU_o					
#define		LSS2_MPU_LO_o			LO_PIN5_MPU_o
#define		LSS2_APU_LO_o			LO_PIN5_APU_o
#define		LSS2_QMS_LO_o			LO_PIN5_QMS_o

#define		VBB1_SPU_LO_o			LO_PIN2_SPU_o					
#define		VBB1_MPU_LO_o			LO_PIN2_MPU_o
#define		VBB1_APU_LO_o			LO_PIN2_APU_o
#define		VBB1_QMS_LO_o			LO_PIN2_QMS_o

#define		VBB2_SPU_LO_o			LO_PIN3_SPU_o					
#define		VBB2_MPU_LO_o			LO_PIN3_MPU_o
#define		VBB2_APU_LO_o			LO_PIN3_APU_o
#define		VBB2_QMS_LO_o			LO_PIN3_QMS_o



//}}AFX_DEFINE_ACE_GROUP															

#define	NUM_LOGIC_OUTPUTS			4
#define	NUM_LOGIC_INPUTS			2
#define	SLEW_TRIMS					16
#define	NUM_MOTOR_TERMINALS			3
#define	OUT_A						0
#define	OUT_B						1
#define	OUT_C						2
#define	SLEW_IDX_80NS				0
#define	SLEW_IDX_160NS				1
#define	SLEW_IDX_240NS				2
#define	SLEW_IDX_320NS				3
#define	TRM_MAX						5.10							
#define	TRM_MIN						2.0
#define	UNTRM_MAX					0.70
#define	UNTRM_MIN					0.3

#define	outA	0
#define	outB	1
#define	outC	2

#define	BG_LSB						-0.0059		 // from hot sim  ratio to pretrim value
#define	BG_2SB						-0.0116
#define	BG_MSB						 0.0235

#define	SB5							5
#define	SB4							4
#define	SB3							3
#define	SB2							2
#define	SB1							1
#define	PRETRIM						0

#define	IBIAS_SIMS					16
#define	BG_SIMS						32
#define	HS_VDS_SIMS					16
#define	LS_VDS_SIMS					16
#define	HS_SLEW_SIMS				16
#define	LS_SLEW_SIMS				16

/////////Defines for ADA  5931
#define	VDS_MSB						 -0.64		// A w/100mOhm
#define	VDS_4SB						 0.32			//  
#define	VDS_3SB						 0.16
#define	VDS_2SB						 0.08
#define	VDS_LSB						 0.04

/////////Defines for ADA  5931  as voltage 10may16		es    outB
#define	VDS_MSB_V_ES						 -0.088		// V
#define	VDS_4SB_V_ES						 0.048			 
#define	VDS_3SB_V_ES						 0.024
#define	VDS_2SB_V_ES						 0.012
#define	VDS_LSB_V_ES						 0.006

/////////Defines for ADA  5931  as voltage 10may16		  
#define	VDS_MSB_V_LP						 -0.0906		// V  outB
#define	VDS_4SB_V_LP						 0.0483			 
#define	VDS_3SB_V_LP						 0.0242
#define	VDS_2SB_V_LP						 0.0121
#define	VDS_LSB_V_LP						 0.006

#define	PULLUP_VOLTAGE				3.5				//???  can go to vbb max 18V  VREF is 2.8V typ

//{{AFX_DEFINE_ACE_GROUP( AWG Patterns )			

#define		OCP_DAC1_2			"OCP DAC 1 2"
#define		OCP_DAC4_8			"OCP DAC 4 8"
#define		OCP_DAC16_31		"OCP DAC 16 31"
#define		OCP_LS				"OCP LS"

#define		OCP_1_2_PTS			(sizeof(OCP_DAC1_2_Data)/sizeof(double))
#define		OCP_4_8_PTS			(sizeof(OCP_DAC4_8_Data)/sizeof(double))
#define		OCP_16_31_PTS		(sizeof(OCP_DAC16_31_Data)/sizeof(double))
#define		OCP_LS_PTS			(sizeof(OCP_LS_Data)/sizeof(double))

#define		OCP_QMS				"OCP QMS"
#define		OCP_CURRENT			"OCP Current"

#define		VCP_UVLO_AWG		"VCP UVLO AWG"
#define		VCP_UVLO_PTS		(sizeof(VCP_UVLO_AWG_Data)/sizeof(double))
#define		VCP_AWG_CAP			"VCP AWG CAP"
#define		VCP_DRVON_CAP		"VCP DRVON"
#define		VCP_UVLO_CAPT		"VCP_UVLO_MV"

#define		VREG_LINE_REG_AWG	"LINE REG AWG"
#define		VREG_LOAD_REG_AWG	"LOAD REG AWG"
#define		VREG_LLREG_MV		"VREF LL MV"
#define		VREG_LLREG_PTS		(sizeof(VREG_LINE_REG_AWG_Data)/sizeof(double))

#define		VREG_UVLO			"VREG UVLO AWG"
#define		UVLO_CLK_RATIO		4	//qms takes data at 10x speed of apu awg
#define		VREG_UVLO_QMS_PTS	UVLO_CLK_RATIO*(sizeof(VREG_UVLO_Data)/sizeof(double))	
#define		VREG_UVLO_PTS		(sizeof(VREG_UVLO_Data)/sizeof(double))
#define		VREG_UVLO_NFLT		"VREG OK CAPT"
#define		VREG_UVLO_IBB		"VREG_UVLO_IBB"		
#define		VREG_UVLO_IVREG		"VREG_UVLO_IVREG"
#define		VREG_UVLO_IVCP		"VREG_UVLO_IVCP"

#define		VREG_OCL_AWG		"VREG OCL AWG"
#define		VREG_OCL_MI			"VREG OCL MI"
#define		VBB_SWEEP_AWG		"VBB SWEEP AWG"
#define		VBB_SWEEP_PTS		(sizeof(VBB_SWEEP_AWG_Data)/sizeof(double))
#define		VBB_SWEEP_CAPT		"VBB SWEEP MV"

#define		VCP_HS_GATESCREEN_AWG	"VCP HS GS AWG"
#define		GATESCREEN_OUTX_MI		"OUTPUT MI"
#define		VCP_HS_GATESCREEN_PTS	(sizeof(VCP_HS_GATESCREEN_AWG_Data)/sizeof(double))

#define		IQSTR_AWG			"IQSTR_AWG_AWG"
#define		NC_AWG				"NC_AWG"
#define		VREG_OVLO			"VREG OVLO AWG"
#define		VREG_OVLO_PTS		(sizeof(VREG_OVLO_Data)/sizeof(double))
#define		VREG_CL				"VREG CL AWG"
#define		VREG_CL_PTS			(sizeof(VREG_CL_Data)/sizeof(double))
#define		VREG_CL_CAPT		"VREG V CAPT"

#define		VREG_FV_CL			"VRG FV_CL AWG"
#define		VREG_FV_CL_PTS		(sizeof(VREG_FV_CL_Data)/sizeof(double))
#define		VREG_FV_CL_CAPT		"FV_CL CAPT"

#define		VBB_8V_UVLO			"VBBUVLO 8V AWG"
#define		VBB_UVLO_8V_PTS		(sizeof(VBB_8V_UVLO_Data)/sizeof(double))
#define		VBB_UVLO			"VBB UVLO AWG"
#define		VBB_UVLO_PTS		(sizeof(VBB_UVLO_Data)/sizeof(double))
#define		VBB_CAPT			"VBB OK CAPT"
#define		VBB_OK_CAPT			"VBB OK CAPTR"
#define		IBB_CAPT			"IBB OK CAPT"
#define		FF1_CAPT			"FF1 CAPT"
#define		FF2_CAPT			"FF2 CAPT"
#define		FG_CAPT				"FG CAPT"
#define		VBB_UVLO_CAPT		"VBB_UVLO_MV"
#define		QMS_DATA			"QMS_DATA"

#define		VBB_OVLO_19V_AWG	"OVLO 20V AWG"
#define		VBB_OVLO_40V_AWG	"OVLO 40V AWG"
#define		VBB_OVLO_19V_PTS	(sizeof(SPU_OVLO_19V_AWG_Data)/sizeof(double))
#define		VBB_OVLO_40V_PTS	(sizeof(SPU_OVLO_40V_AWG_Data)/sizeof(double))
#define		VBB_OVLO_19V_CAPT	"OVLO 20V CAPT"
#define		VBB_OVLO_MV_CAPT	"OVLO_VBB_MV"

#define		WAKE_THRESH_AWG		"WAKE UP AWG"
#define		WAKE_THRESH_PTS		(sizeof(WAKE_THRESH_AWG_Data)/sizeof(double))
#define		WAKE_THRESH_CAPT	"IBB CAPT"

#define		SPU_OVLO_19V_AWG	"SPU OVLO 20V"
#define		SPU_OVLO_40V_AWG	"SPU OVLO 40V"
#define		VBB_OVLO_40V_CAPT	"OVLO 40V CAPT"

#define		VBB_IBB_AWG			"IBB AWG"
#define		VBB_IBB_PTS			(sizeof(VBB_IBB_AWG_Data)/sizeof(double))
#define		IBB_DSP_CAPT		"IBB CAPT"
#define		VBB_QMS_CAPT		"VBB QMS CAPT"

#define		WAKE_AWG			"WAKE AWG"
#define		WAKE_PTS			(sizeof(WAKE_AWG_Data)/sizeof(double))
#define		WAKE_CAPT			"WAKE CAPT VREG"

#define		WAKE_DELAY_PTS		200
#define		WAKE_DELAY_CAPT		"WAKE DELAY"

#define		BEMF_FILTER_PTS		201
#define		BEMF_DELAY_CAPT		"BEMF DELAY"

#define		BEMF_AWG			"BMF AWG"
#define		BEMF_RISE_AWG		"BMF AWG RISE"
#define		BEMF_TWENTY_AWG		"BMF 20 FALL"
#define		BEMF_PTS			(sizeof(BEMF_5p5V_FALL_AWG_Data)/sizeof(double))
#define		BEMF_CAPT			"BMF CMP OUT"
#define		BEMF_CAPT2			"BMF CMP OUT2"
#define		BEMF_TWTYRISE_AWG	"BMF 20 RISE"

#define		BEMF_CM6V_FALL_AWG	"BMF CM6V F"
#define		BEMF_CM6V_RISE_AWG	"BMF CM6V R"
#define		BEMF_40V_FALL_AWG	"BMF 40V FL"
#define		BEMF_40V_RISE_AWG	"BMF 40V RE"
#define		BEMF_40V_FALL_PTS	(sizeof(BEMF_40V_FALL_AWG_Data)/sizeof(double))
#define		BEMF_40V_RISE_PTS	(sizeof(BEMF_40V_RISE_AWG_Data)/sizeof(double))
#define		BEMF_12V_FALL_AWG	"BMF 12V FL"
#define		BEMF_12V_RISE_AWG	"BMF 12V RS"
#define		BEMF_12V_FALL_PTS	(sizeof(BEMF_12V_FALL_AWG_Data)/sizeof(double))
#define		BEMF_12V_RISE_PTS	(sizeof(BEMF_12V_RISE_AWG_Data)/sizeof(double))
#define		BEMF_5p5V_FALL_AWG	"BMF 4V FLL"
#define		BEMF_5p5V_RISE_AWG	"BMF 4V RIS"
#define		BEMF_CM4V_FALL_AWG	"BMF CM4V F"
#define		BEMF_CM4V_RISE_AWG	"BMF CM4V R"
#define		BEMF_5p5V_FALL_PTS	(sizeof(BEMF_5p5V_FALL_AWG_Data)/sizeof(double))
#define		BEMF_5p5V_RISE_PTS	(sizeof(BEMF_5p5V_RISE_AWG_Data)/sizeof(double))
#define		BEMF_MV				"BMF AWG MV"

#define 	BEMF_40V_FALL_0mV_AWG		"BMF40 0mV Fall"
#define 	BEMF_40V_RISE_0mV_AWG		"BMF40 0mV Rise"
#define 	BEMF_40V_FALL_200mV_AWG		"BMF40 200mV Fall"
#define 	BEMF_40V_RISE_200mV_AWG		"BMF40 200mV Rise"
#define		BEMF_40V_RISE_50mV_AWG		"BMF40 50mV Rise"
#define		BEMF_40V_FALL_50mV_AWG		"BMF40 50mV Fall"
#define		BEMF_40V_RISE_300mV_AWG		"BMF40 300mV Rise"
#define		BEMF_40V_FALL_300mV_AWG		"BMF40 300mV Fall"
#define 	BEMF_40V_FALL_550mV_AWG		"BMF40 550mV Fall"
#define 	BEMF_40V_RISE_550mV_AWG		"BMF40 550mV Rise"

#define 	BEMF_5p5V_FALL_0mV_AWG		"BMF5p5 0mV Fall"
#define 	BEMF_5p5V_RISE_0mV_AWG		"BMF5p5 0mV Rise"
#define 	BEMF_5p5V_FALL_200mV_AWG	"BMF5p5 200mV Fall"
#define 	BEMF_5p5V_RISE_200mV_AWG	"BMF5p5 200mV Rise"
#define		BEMF_5p5V_RISE_50mV_AWG		"BMF5p5 50mV Rise"
#define		BEMF_5p5V_FALL_50mV_AWG		"BMF5p5 50mV Fall"
#define		BEMF_5p5V_RISE_300mV_AWG	"BMF5p5 300mV Rise"
#define		BEMF_5p5V_FALL_300mV_AWG	"BMF5p5 300mV Fall"
#define 	BEMF_5p5V_FALL_550mV_AWG	"BMF5p5 550mV Fall"
#define 	BEMF_5p5V_RISE_550mV_AWG	"BMF5p5 550mV Rise"


#define 	SPU_VREG_AWG		"SPU_VREG_AWG"
#define 	SPU_VREG2_AWG		"SPU_VREG2_AWG"
#define 	SPU_VREG7_AWG		"SPU_VREG7_AWG"

#define		ZERO_VBB_AWG		"ZERO VBB AWG"
#define		ZERO_VBB_PTS		(sizeof(ZERO_VBB_AWG_Data)/sizeof(double))
#define		ZERO_VBB_CAPT		"ZERO VBB COMP"
#define		ZERO_VBB_AWG_CAPT	"ZERO VBB AWG"
#define		ZERO_VBB_HOT_AWG	"ZERO VBB HOT AWG"

#define		VBB_COMP_CAPT			"VBB COMP CAPT"
#define		VBB_COMP_AWG_CAPT		"VBB COMPV"
#define		VBB_5P5V_10PCT_AWG		"VBB 5P5V 10PCT AWG"
#define		VBB_5P5V_10PCT_PTS		(sizeof(VBB_5P5V_10PCT_AWG_Data)/sizeof(double))
//#define		VBB_5P5V_10PCT_CAPT		"VBB 5P5V 10PCT AWG COMP"
#define		VBB_5P5V_10PCT_AWG_CAPT	"VBB 5P5V 10PCT AWG"

#define		VBB_5P5V_90PCT_AWG		"VBB 5P5V 90PCT AWG"
#define		VBB_5P5V_90PCT_PTS		(sizeof(VBB_5P5V_90PCT_AWG_Data)/sizeof(double))
//#define		VBB_5P5V_90PCT_CAPT		"VBB 5P5V 10PCT AWG COMP"
#define		VBB_5P5V_90PCT_AWG_CAPT	"VBB 5P5V 90PCT AWG"

#define		VBB_40V_10PCT_AWG		"VBB 40V 10PCT AWG"
#define		VBB_40V_10PCT_PTS		(sizeof(VBB_40V_10PCT_AWG_Data)/sizeof(double))
//#define		VBB_40V_10PCT_CAPT		"VBB 40V 10PCT AWG COMP"
#define		VBB_40V_10PCT_AWG_CAPT	"VBB 40V 10PCT AWG"

#define		VBB_40V_90PCT_AWG		"VBB 40V 90PCT AWG"
#define		VBB_40V_90PCT_PTS		(sizeof(VBB_40V_90PCT_AWG_Data)/sizeof(double))
//#define		VBB_40V_90PCT_CAPT		"VBB 40V 10PCT AWG COMP"
#define		VBB_40V_90PCT_AWG_CAPT	"VBB 40V 90PCT AWG"



#define		RDSON_SRC_AWG		"RDSON SRC AWG"
#define		RDSON_SNK_AWG		"RDSON SNK AWG"
#define		RDSON_SRC_AWG_100mA		"RDSON SRC AWG 100mA"
#define		RDSON_SNK_AWG_100mA		"RDSON SNK AWG 100mA"
#define		RDSON_PTS			(sizeof(RDSON_SRC_AWG_Data)/sizeof(double))
#define		RDSON_CAPT			"RDSON CAPT"
#define		RDSON_SPU_CAPT		"RDSON_SP_MV"
#define		FLY_SRC_AWG			"Fly SRC AWG"
#define		FLY_SNK_AWG			"Fly SNK AWG"
#define		FLY_PTS				(sizeof(FLY_SRC_AWG_Data)/sizeof(double))
#define		FLY_CAPT			"Flyback CAPT"
#define		FLY_IBB_CAPT		"Flyback IBB CAPT"
#define		RON_SNK_AWG			"RON_SNK_AWG"
#define		NUM_OUTPUTS			3
#define		RDSON_VBB_LEVELS	3

#define		TSD_AWG				"TSD AWG"
#define		TSD_PTS				(sizeof(TSD_AWG_Data)/sizeof(double))
#define		TSD_I_CAPT			"TSD Current"
#define		TSD_V_CAPT			"TSD Voltage"
#define		TSD_RESP_CAPT		"TSD SIG FG"

#define		LOGIC_THRESHOLD_AWG				"LOGIC THRESHOLD AWG"
#define		LOGIC_THRESHOLD_PTS				(sizeof(LOGIC_THRESHOLD_AWG_Data)/sizeof(double))

#define		LOGIC_ILIMIT_AWG				"LOGIC ILIMIT AWG"
#define		LOGIC_ILIMIT_PTS				(sizeof(LOGIC_ILIMIT_AWG_Data)/sizeof(double))


#define		EE_CP_CHECK			"EE CP Pulse"

#define		CTAP_R_MEAS_AWG_PTS	(sizeof(VDS_LOW_1A_Data)/sizeof(double))

#define		VDS_HIGH_1			"VDS High 1"
#define		VDS_LOW_1			"VDS Low 1"
#define		VDS_LOW_1_PTS		(sizeof(VDS_LOW_1_Data)/sizeof(double))
#define		VDS_HIGH_1_PTS		(sizeof(VDS_HIGH_1_Data)/sizeof(double))
#define		VDS_HIGH			"VDS HIGH"
#define		VDS_HIGH_VBBMIN		"VDS HIGH VBB MIN"
#define		VDS_HIGH_VBBMAX		"VDS HIGH VBB MAX"
#define		VDS_HIGH_PTS		(sizeof(VDS_HIGH_1_Data)/sizeof(double))
//#define		VDS_HIGH_1_PTS		(sizeof(VDS_HIGH_1_Data)/sizeof(double))
#define		VDS_CAPT			"VDS Capture"
#define		VDS_AWG_MV			"Meas AWG V"
#define		VDS_AWG_MV_DUP		"Meas AWG V Dup"
#define		VDS_AWG_MV_SLOPE	"Meas AWG Slope"


#define		OCL_TMVDS_AWG		"OCL_VDS_Awg"
#define		OCL_TMVDS_AWG2		"OCL_VDS_Awg2"
#define		OCL_TMVDS_AWG3		"OCL_VDS_Awg3"
#define		OCL_TMVDS_PTS		(sizeof(OCL_TMVDS_AWG_Data)/sizeof(double))
#define		OCL_TMVDS_CAPT		"Resp_Capt"
#define		OCL_TMVDS_MV		"SPU_awg_MV"


#define		ADC_AWG				"ADC_AWG"
#define		ADC_AWG_PTS			(22*34)

#define		OCL_SRC_AWG			"OCL Src AWG"
#define		OCL_SNK_AWG			"OCL Snk AWG"
#define		OCL_AWG_PTS			(sizeof(OCL_SNK_AWG_Data)/sizeof(double))
#define		OCL_I_CAPT			"OCL I CAPT"
#define		OCL_V_CAPT			"OCL V CAPT"

#define		VOCL_P5MA_AWG		"VOCL 500mA"
#define		VOCL_1A_AWG			"VOCL 1000mA"
#define		VOCL_1P5A_AWG		"VOCL 1500mA"
#define		VOCL_2A_AWG			"VOCL 2000mA"
#define		VOCL_PTS			(sizeof(VOCL_P5MA_AWG_Data)/sizeof(double))
#define		VOCL_CAPT			"VOCL CAPT"
#define		VOCL_VDS_CAPT		"VDS CAPT"
#define		VOCL_MI_CAPT		"MPU MI CAPT"

#define		VOCL_7LEVEL_AWG		"VOCL 7levels"
#define		VOCL_7LVL_PTS		(sizeof(VOCL_7LEVEL_AWG_Data)/sizeof(double))
#define		VOCL_4LEVEL_AWG		"VOCL 4levels"
#define		VOCL_4LVL_PTS		(sizeof(VOCL_4LEVEL_AWG_Data)/sizeof(double))

#define		OCL_TRIP_AWG		"OCL TRIP AWG"
#define		OCL_TRIP_PTS		(sizeof(OCL_TRIP_AWG_Data)/sizeof(double))
#define		OCL_TRIP_MI_CAPT	"OUTPUT MI"
#define		OCL_TRIP_VDS_CAPT	"VDS MV"
#define		OCL_COMP_CAPT		"OCL COMP CAPT"
#define		TEST_MUX_VOCL_REF	"VOCL_REF"
#define		TEST_MUX_VTSD		"VTSD"
#define		TEST_MUX_VOCL		"VOCL"

#define		IDDQ_PTS			87*5
#define		IDDQ_DATA			"IDDQ Data"

#define		DUTY_PTS			(sizeof(DUTY_AWG_Data)/sizeof(double))
#define		DUTY_CAP			"DUTY CAP"
#define		DUTY_AWG			"DUTY AWG"

#define		PWM_AWG				"PWM AWG"
#define		PWM_PTS				(sizeof(PWM_AWG_Data)/sizeof(double))
#define		PWM_CAPT			"PWM CAPT"

#define		FG_OC_AWG			"FG OC AWG"
#define		FG_PTS				(sizeof(FG_OC_AWG_Data)/sizeof(double))
#define		FG_OC_CAPT			"FG OC CAPT"

#define		ADC_INT_CAPT		"ADC INT OP"
#define		ADC_INT_PTS			200				// at 75kHz digitize=5msec

#define		STRTUP_PTS			1500				// at 50kHz digitize for 30msec = 1500 pts
#define		STRTUP_CAPT			"STRTUP CAPT"

#define		OUT_M_PAT_CAP_PTS		2500
#define		OUTA_M_PAT_CAP			"OutAMPatCap"
#define		OUTA_M_PAT_CAP_AVG		"OutAMPatCapAvg"
#define		OUTB_M_PAT_CAP			"OutBMPatCap"
#define		OUTB_M_PAT_CAP_AVG		"OutBMPatCapAvg"
#define		OUTB_M_PAT_HOST_COPY	"OutBMPatHost"	
#define		OUTB_M_PAT_QMS_COPY		"OutBMPatQMS"	
#define		OUT_AB_SINE_AVG			"OutABSineAvg"

#define		OUTB2_M_PAT_CAP			"OutB2MPatCap"
#define		OUTB2_M_PAT_CAP_AVG		"OutB2MPatCapAvg"
#define		OUTC_M_PAT_CAP			"OutCMPatCap"
#define		OUTC_M_PAT_CAP_AVG		"OutCMPatCapAvg"
#define		OUTC_M_PAT_HOST_COPY	"OutC2MPatHost"	
#define		OUTC_M_PAT_SPU_COPY		"OutC2MPatSPU"	
#define		OUT_BC_SINE_AVG			"OutBCSineAvg"

// New adjustable sine datalog for M-pattern
#define		NUM_SINE_PTS_DATALOG			100
#define		SIN_SAMPLE_DIVIDER				10
#define		PLOT_OPTION_NONE				0
#define		PLOT_OPTION_SINE_AB				1
#define		PLOT_OPTION_SINE_BC				2

#define		STRTUP_CAPT			"STRTUP CAPT"		//
#define		IBB_SU_CAPT			"IBB_SU_CAPT"
#define		IREF_SU_CAPT		"IREF_SU_CAPT"
#define		VBB_SU_CAPT			"VBB_SU_CAPT"
#define		VREF_SU_CAPT		"VREF_SU_CAPT"
#define		VBB_SU_AWG			"VBB_SU_AWG"
#define		VREF_SU_AWG			"VREF_SU_AWG"

#define		VBBRAMP_AWG			"VBBRAMP_AWG"
#define		VBBRAMP_PTS			(sizeof(VBBRAMP_AWG_Data)/sizeof(double))	

#define		VBBRAMPCI_AWG		"VBBRAMPCI_AWG"
#define		VBBRAMPFST_AWG		"VBBRAMPFST_AWG"
#define		VBBRAMPFST4_AWG		"VBBRAMPFST4_AWG"
#define		VBBRAMP49_AWG		"VBBRAMP49_AWG"
#define		VBBRAMPCI49_AWG		"VBBRAMPCI49_AWG"
#define		VBBRAMP45_AWG		"VBBRAMP45_AWG"
#define		VBBRAMPCI45_AWG		"VBBRAMPCI45_AWG"
#define		VREFRAMP24_AWG		"VREFRAMP24_AWG"

#define		STRTUP_PTS			1500				// at 50kHz digitize for 30msec = 1500 pts
#define		STRTUP_CAPT			"STRTUP CAPT"


typedef struct 
{
  double	Vbb;									// Pattern max voltage
  double	nominal_val[NUM_SINE_PTS_DATALOG+10];		// sine nominal value array
  double	limit_range;							// Limit range defined as % of Vbb
  double	capt_freq;								// digitizer sample rate
  double	data_capt_freq;							// divided down from digitizer capt rate
  double	meas_osc_freq;
  double	nominal_osc_freq;
  double	UL[NUM_SINE_PTS_DATALOG+10];				// uppper limit
  double	LL[NUM_SINE_PTS_DATALOG+10];				// uppper limit

} SINELIMITDATA;

// Mahalanobis distance
#define		SLOPE_ARRAY_SIZE				500
#define		SLOPE_CALC_MIN_PTS				50
#define		SLOPE_INIT_VALUE				1.7

typedef struct 
{
	int				device_cnt;
	int				dist_array_cnt;
	double			osc_freq_array[SLOPE_ARRAY_SIZE];
	double			delta_Ibb_array[SLOPE_ARRAY_SIZE];
	double			mahal_dist_array[SLOPE_ARRAY_SIZE];
	double			calc_slope;
	double			calc_std_dev;
	double			delta_Ibb[NUM_SITES];
	double			osc_freq[NUM_SITES];
	double			malah_dist[NUM_SITES];
	double			mahal_dist_std_dev[NUM_SITES];

} MAHALDATA;	

#define		STARTUP_PTS_DELAY_B		58000
#define		STARTUP_PTS_DELAY_A_C	(28000*2)		// 2X clock rate
#define		STARTUP_CAP_PTS			1500		

//}}AFX_DEFINE_ACE_GROUP

#define		EEPROM_REGs				16

struct EE_data 
{
	unsigned long int	Register_data[EEPROM_REGs];  
	unsigned long int	Register_data_compare[EEPROM_REGs];		// 5931 was 24

	unsigned long int	VBG_trim;
	int					VBG_code;

	unsigned long int	PLL_trim;
	int					PLL_code;

	unsigned long int	Ibias_trim;
	int					Ibias_code;

	unsigned long int	TSD_trim;
	int					TSD_code;

	unsigned long int	Iocl_gain_trim;
	int					Iocl_gain_code;

	unsigned long int	HS_Vds_sensor_trim;
	int					HS_Vds_sensor_code;

	unsigned long int	LS_Vds_sensor_trim;
	int					LS_Vds_sensor_code;

	unsigned long int	HS_slew_trim;
	int					HS_slew_code;

	unsigned long int	LS_slew_trim;
	int					LS_slew_code;


	unsigned long int	serial_counter;
	int					serial_counter_int;

	unsigned long int	X_loc_EE;
	int					x_loc_int;

	unsigned long int	Y_loc_EE;
	int					y_loc_int;

	unsigned long int	Reg9;
	unsigned long int	Reg10;
	unsigned long int	Reg11;
	unsigned long int	Reg12;
	unsigned long int	Reg13;
	unsigned long int	Reg14;
	unsigned long int	Reg15;


	unsigned long int	wafer_reg0;		// factory wafer#	11:6
	unsigned long int	wafer_reg1;		//  y 15:8 x 7:0 coordinates
	unsigned long int	wafer_reg2;		// (3-7 digits of)factory probe lot#   15:0
	unsigned long int	wafer_reg3;		// binary last operation  post-bake, finalH  ~ is there a standard decoding?????
	unsigned long int	wafer_reg4;		// CAS encoded decimal to hex for standard  or Chris Algerithm encoding for custom
	unsigned long int	wafer_reg5;		// spare1
	unsigned long int	wafer_reg6;		// spare2
	unsigned long int	wafer_reg7;		// spare3

	int					wafer_number;
	int					eeprom_rev;		// int or unsigned long int????
	int					probe_lot;
	int					ptest;
	int					etest;
	int					test_inserts;
	int					last_op;
	unsigned long int	CAS_num;		
	int					cas_num_int;
};

struct OUTPUT_TIMING
{
	double HSon[SLEW_TRIMS][NUM_SITES];
	double HSoff[SLEW_TRIMS][NUM_SITES];
	double LSon[SLEW_TRIMS][NUM_SITES];
	double LSoff[SLEW_TRIMS][NUM_SITES];

	double HSon_trimmed[NUM_MOTOR_TERMINALS][NUM_SITES];
	double HSoff_trimmed[NUM_MOTOR_TERMINALS][NUM_SITES];
	double LSon_trimmed[NUM_MOTOR_TERMINALS][NUM_SITES];
	double LSoff_trimmed[NUM_MOTOR_TERMINALS][NUM_SITES];

	double Tdelay_HSon[NUM_MOTOR_TERMINALS][NUM_SITES];
	double Tdelay_HSoff[NUM_MOTOR_TERMINALS][NUM_SITES];
	double Tdelay_LSon[NUM_MOTOR_TERMINALS][NUM_SITES];
	double Tdelay_LSoff[NUM_MOTOR_TERMINALS][NUM_SITES];

	double Tdead_HSoff_LSon_A[NUM_SITES];
	double Tdead_LSoff_HSon_A[NUM_SITES];
	double Tdead_HSoff_LSon_B[NUM_SITES];
	double Tdead_LSoff_HSon_B[NUM_SITES];
	double Tdead_HSoff_LSon_C[NUM_SITES];
	double Tdead_LSoff_HSon_C[NUM_SITES];


	double HSon_trimmed_code8[NUM_MOTOR_TERMINALS][NUM_SITES];
	double HSoff_trimmed_code8[NUM_MOTOR_TERMINALS][NUM_SITES];
	double LSon_trimmed_code8[NUM_MOTOR_TERMINALS][NUM_SITES];
	double LSoff_trimmed_code8[NUM_MOTOR_TERMINALS][NUM_SITES];
	double HSon_trimmed_code7[NUM_MOTOR_TERMINALS][NUM_SITES];
	double HSoff_trimmed_code7[NUM_MOTOR_TERMINALS][NUM_SITES];
	double LSon_trimmed_code7[NUM_MOTOR_TERMINALS][NUM_SITES];
	double LSoff_trimmed_code7[NUM_MOTOR_TERMINALS][NUM_SITES];	

};


struct VREF_REGULATION
{

	double	MinNomLineReg_MinLoad[NUM_SITES];
	double	MinNomLineReg_MaxLoad[NUM_SITES];
	
	double	MaxNomLineReg_MinLoad[NUM_SITES];
	double	MaxNomLineReg_MaxLoad[NUM_SITES];

	double	MaxMinLineReg_MinLoad[NUM_SITES];
	double	MaxMinLineReg_MaxLoad[NUM_SITES];

	double	LoadReg_MinLine[NUM_SITES];
	double	LoadReg_NomLine[NUM_SITES];
	double	LoadReg_MaxLine[NUM_SITES];
	
	double	VbbMin_MinLoad[NUM_SITES];
	double	VbbMin_MaxLoad[NUM_SITES];
	double	VbbNom_MinLoad[NUM_SITES];
	double	VbbNom_MaxLoad[NUM_SITES];
	double	VbbMax_MinLoad[NUM_SITES];
	double	VbbMax_MaxLoad[NUM_SITES];

};

#define		CP1FreqCap							"CP1FreqCap"
#define		CP2FreqCap							"CP2FreqCap"
#define		VCPClampCap							"VCPClampCap"
#define		CPOK_PTS							(sizeof(CPOK_AWG_Data)/sizeof(double))
#define		CPUVOK_PTS							(sizeof(CPOKLO_AWG_Data)/sizeof(double))
#define		CPCAPOK_PTS							(sizeof(CPCAPOK_AWG_Data)/sizeof(double))
#define		CPTIME_PTS							1000
#define		VCPCLAMP_PTS						(sizeof(VCPCLAMP_AWG_Data)/sizeof(double))
#define		VCPClampCap							"VCPClampCap"
#define		VCP_Clamp_Plot_Title				"VCP_Clamp_Plot_Title"
#define		VCP_CLAMP_START						10	
#define		VCP_CLAMP_STOP						32	
#define		CPOK_AWG							"CPOK_AWG"
#define		CPOKLO_AWG							"CPOKLO_AWG"
#define		CPCAPOK_AWG							"CPCAPOK_AWG"
#define		VCPCLAMP_AWG						"VCPCLAMP_AWG"
#define		CPOK_ENOUT_CAP						"CPOK_ENOUT_CAP"
#define		CPOK_VCP_V							"CPOK_VCP_V"
#define		CPOK_VCP_I							"CPOK_VCP_I"
#define		ICPREG_LOAD_200UA				-0.2		// -200uA of Current
#define		ICPREG_LOAD_500UA				-0.5		// -500uA of Current
#define		ICPREG_LOAD_1MA					-1.0		// -2mA
#define		FF1_PU_V						1.67

//FPGA scan constants				
//AAA
////#define		SCAN_FILE			"893031-A.DAT"
////#define		SCAN_START			1	//vector cycle - from layout file
////#define		SCAN_STOP			2	//vector cycle - from layout file
////#define		SCAN_FAIL_START		3	//vector cycle - from layout file
////#define		SCAN_FAIL_STOP		4	//vector cycle - from layout file
////#define		DYNAMIC_START		5
////#define		DYNAMIC_STOP		1232    
////#define		LOGIC_START			1233	//vector cycle - from layout file
////#define		LOGIC_STOP			1316	//vector cycle - from layout file
////#define		IDDQ_START			1317	//vector cycle - from layout file
////#define		IDDQ_STOP			1476	//vector cycle - from layout file   70
////#define		IDDQ_TAG			8	//next available tag number
////#define		IDDQ_VEC_COUNT		160	//Number of IDDQ vectors - from layout file
////#define		IDDQ_FLOP_COUNT		1425 //Number of scan flops - from signals file or layout file ???
////#define		IDDQ_MEAS_DLY		100	//Number of Mclk cycles to wait for Iddq to settle  was120		// 500 timeout
////#define		IDDQ_SAMPLES		5	//Number of samples to take for current measurement (mclk cycles)
////#define		IDDQ_DIG_PERIOD		1	//Period of DSS in us, min period is 1us
////#define		IDDQ_ANA_PERIOD		10	//period of ADC in us
////#define		IDDQ_SHIFT_PERIOD	0.2	//period of scan vector shift clock in us.  This is a double (i.e. it can be less than 1us)  
////#define		PreSHOVE_IDDQ_STOP	615
////#define		IDDQ_FIFTEEN_PTS	15
////#define		IDDQ_VECS_RAN		150 //the number of iddq vecs that we choose to run, not the entire set


//ABA
#define		SCAN_FILE			"893031AB.DAT"
#define		SCAN_START			1	//vector cycle - from layout file
#define		SCAN_STOP			2	//vector cycle - from layout file
#define		SCAN_FAIL_START		3	//vector cycle - from layout file
#define		SCAN_FAIL_STOP		4	//vector cycle - from layout file
#define		DYNAMIC_START		5
#define		DYNAMIC_STOP		1216    
#define		LOGIC_START			1217	//vector cycle - from layout file
#define		LOGIC_STOP			1318	//vector cycle - from layout file
#define		IDDQ_START			1319	//vector cycle - from layout file
#define		IDDQ_STOP			1474	//vector cycle - from layout file   70
#define		IDDQ_TAG			8	//next available tag number
#define		IDDQ_VEC_COUNT		156	//Number of IDDQ vectors - from layout file
#define		IDDQ_FLOP_COUNT		1425 //Number of scan flops - from signals file or layout file ???
#define		IDDQ_MEAS_DLY		100	//Number of Mclk cycles to wait for Iddq to settle  was120		// 500 timeout
#define		IDDQ_SAMPLES		5	//Number of samples to take for current measurement (mclk cycles)
#define		IDDQ_DIG_PERIOD		1	//Period of DSS in us, min period is 1us
#define		IDDQ_ANA_PERIOD		10	//period of ADC in us
#define		IDDQ_SHIFT_PERIOD	0.2	//period of scan vector shift clock in us.  This is a double (i.e. it can be less than 1us)  
#define		PreSHOVE_IDDQ_STOP	615
#define		IDDQ_FIFTEEN_PTS	15
#define		IDDQ_VECS_RAN		150 //the number of iddq vecs that we choose to run, not the entire set


//#include "PM_893031MB_034_Awg.h"		// must comment out after modifying AWGs else compile errors galore!!!!!!!!!!!!!!!!!!!!!!!!!!

struct LINEARITY_DATA
{
                double  m;
                double  b;
                double  max_error;
};


#include "PM_893031MB_034_Awg.h"


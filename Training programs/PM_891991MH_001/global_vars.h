
char		buff[50];
char		oneon[5];

//AllegroDriver_104	drv(NUM_SITES);
//AllegroDriver_106	drv(NUM_SITES);
AllegroDriver_115	drv(NUM_SITES);


////DISABLE DATACACHE FOR OFFLINE WORK//////////
#if defined DATACACHE_ENABLED
cDataCache			tdc;
#endif

CAS			cas;

TEMPER		temperature;
TESTLIMITS limits;

TEST_FLOOR	location;
HANDLER		Handler2Use;
PROBE_PASS	probe_pass;

//From 4918TTR for Outlier testing 8/28/2019
TEST_LOC_TEMP	test_location_temp;

EEPROM_INSTANT_STAT EEPROM_FT;
EEPROM_INSTANT_STAT EEPROM_PRB;
EEPROM_INSTANT_STAT EEPROM_UPIB;

PROBE_HARDWARE_OPTION	PrbHardSelect;

unsigned long int	payload[NUM_SITES];
//unsigned long int	VIO_setting;

serial_data_struct		part_data[NUM_SITES];

double		Tocp[NUM_SITES][3];

bool		sync_trig = FALSE;
bool		Power_Mode = FALSE;
bool		Post_Cont = FALSE;
bool		Post_Sup = FALSE;
bool		Post_Scan = FALSE;

double		delta_SHOVE[NUM_SITES][10];

// EEPROM Global Variables
int			Offline;
int			Eagle_SN;
int			dut_sn;
int			AppsBoard_SN;
int			DibBoard_SN;
int			DutCard_SN;
int			ProbeCard_SN;
double		V_TM;

int SOF_state = FALSE;

//-------------------------------------------- Auto Insertion Counter -----------------------------------------
    class cAIC objAIC;
//-------------------------------------------- Auto Insertion Counter -----------------------------------------
int			fuses_have_been_measured;
int			datalog_every_fuse;
int			TestModeEnabled;
int			fuse_map[ NUM_SITES ];
int			trim_state[ NUM_SITES ];	// 0=no trim bits blown, TTB[15..0]=0.  1=bit(s) blown but no lock, 2=TTB8 locked
int			disable_state[ NUM_SITES ]; // 0=!TTB7, not disabled. 1=TTB7, disabled. 2=TTB9, reenabled (whether TTB7 or not) 

int			PostContinuity;
int			faults[ NUM_SITES ];
int			fuses[ NUM_SITES ];
int			CPump_src_total;
int			SWA_TRIODE_AWG_total;
int			VBBOV_AWG_total;

int			which_plots[MAX_PLOTS];
int			site;
int			Online;

double		vboost_rising_thresh;
double		OnTestCompletion_time = 0.06;
double		low_thresh [ NUM_SITES ];			// nominal 0.625V
double		hi_thresh [ NUM_SITES ];			// nominal 1.52V
double		fuse_thresh [ NUM_SITES ];			// weighted mean of hi & low thresholds, nominal 1.0V 4960, 0.77 4910
double		final_bandgap[NUM_SITES];

bool		gate_peakI_active[NUM_SITES];
bool		master_test_bypass=false;					// MUST be set to false for production - use for blind assemblies or testing with drift spec
bool		force_trim_pass=false;						// MUST be set to false for production - used to run trim pass at any temperature or limits

struct LINEARITY_DATA linearity;

SPU_to_PHASE_SLOPE_DATA_STRUCT	SPU_slope_cal_data[NUM_SITES][3];

MLOCAL int      isHndlr = NO;					       // Successful-mount flag
BOOL disable_testing = FALSE;

double input_v		[AWG_STEP_IN_V];
double ghx_in_v		[AWG_STEP_IN_V];				
double glx_in_v		[AWG_STEP_IN_V];				

double input_v_max		[AWG_STEP_IN_V];
double input_v_tm		[AWG_STEP_IN_V];


double phase_stbstg		[AWG_STEP_STB_STG_SX];			

double phase_stbstgn	[AWG_STEP_STB_STG_SX];			
double tsd				[AWG_STEP_TSD];					// TSD_APU			APU 28			29

double vdsth_open		[AWG_STEP_VDRAIN];				// VDSTH_APU		APU 24			29

double Topoff_ILim		[TOPOFF_PTS];

double Rdead_current	[RDEAD_PTS];

// spu
double vreg_uv			[AWG_STEP_VREG_UV];				// VREG_spu			

double ireg				[AWG_STEP_IREG];				// VREG_FSS			FSS 36

double vboot			[AWG_STEP_DV];					// GP_BOOT_FSS		FSS 37, 38, 39

double vboot_uv			[AWG_STEP_VREG_UV];

double bemf_fall		[AWG_STEP_BEMF];
double bemf_rise		[AWG_STEP_BEMF];

double iboot			[AWG_STEP_D + 4];					// FSS_38			FSS 38

double vreg_ss			[VREG_SS_PTS];

double vdd_uv			[AWG_STEP_VDD];
double v3_uv			[AWG_STEP_VDD];
double vbb_uv			[AWG_STEP_VBB];
double v5lineload		[V5_LINELOAD_PTS];
double v5_ocl			[V5_OCL_PTS];
//double RDSON_SRC_AWG_Data		[RDSON_SEG_TOTAL];
//double RDSON_SNK_AWG_Data		[RDSON_SEG_TOTAL];
double RDSon_pos		[RDSON_SEG_TOTAL];
double RDSon_neg		[RDSON_SEG_TOTAL];
double CPump_pos		[CPUMPSW_SEG_TOTAL];
double CPump_neg		[CPUMPSW_SEG_TOTAL];


double vbat_uv			[AWG_STEP_VBAT_UV];				// VBAT_MPU			MPU 10


double vdrain			[AWG_STEP_VDRAIN];				// VDRAIN_MPU		MPU 16

double vdrain_vbb		[AWG_STEP_VDRAIN];
double Boot_manage_awg	[BOOT_MAN_PTS];

double csp_ramp_lo_cm	[AWG_STEP_CSP];
double csp_ramp_hi_cm	[AWG_STEP_CSP];
double csp_ramp_zeroi	[AWG_STEP_CSP];

double ref_ramp_3v		[AWG_STEP_REF];
double ref_ramp_5p5v	[AWG_STEP_REF];

double vbb_cap_ramp		[AWG_VBB_CAP_STEPS];

double	cs_gain_10x[NUM_SITES][3];
double	cs_offset_error_1p25V[NUM_SITES][3];
double	VOOS_offset_1p25V[NUM_SITES];

bool	stop_on_break;

double	ibb_sleep_pre[NUM_SITES][5];
double	ibrg_sleep_pre[NUM_SITES][5];
double	ibb_wake_pre[NUM_SITES][5];
double	ibrg_wake_pre[NUM_SITES][5];
double	ivrg_wake_pre[NUM_SITES];

double	ibb_sleep_post[NUM_SITES][5];
double	ibrg_sleep_post[NUM_SITES][5];
double	ibb_wake_post[NUM_SITES][5];
double	ibrg_wake_post[NUM_SITES][5];
double	ivrg_wake_post[NUM_SITES];

RESULTS_STR	LSSx_pre[NUM_SITES*3];
RESULTS_STR	Sx_pre[NUM_SITES*3];

RESULTS_STR	LSSx_post[NUM_SITES*3];
RESULTS_STR	Sx_post[NUM_SITES*3];

RESULTS_STR	IDDq_Pre[NUM_SITES*10];

//Coach 05/17/18 Use for FOR_EACH_SITE
int spu_mtx_vreg[4] = {SPU2,  SPU10,  SPU30,  SPU38};

// **** New contact tests ****
//From 4918TTR for Outlier testing 8/28/2019
CONTACT_PIN_DATA	cont_pre_VBB[NUM_SITES];
CONTACT_PIN_DATA	cont_post_VBB[NUM_SITES];
CONTACT_PIN_DATA	cont_pre_VBRG[NUM_SITES];
CONTACT_PIN_DATA	cont_post_VBRG[NUM_SITES];
CONTACT_PIN_DATA	cont_pre_CA[NUM_SITES];
CONTACT_PIN_DATA	cont_post_CA[NUM_SITES];
CONTACT_PIN_DATA	cont_pre_CB[NUM_SITES];
CONTACT_PIN_DATA	cont_post_CB[NUM_SITES];
CONTACT_PIN_DATA	cont_pre_CC[NUM_SITES];
CONTACT_PIN_DATA	cont_post_CC[NUM_SITES];
CONTACT_PIN_DATA	cont_pre_CS1O[NUM_SITES];
CONTACT_PIN_DATA	cont_post_CS1O[NUM_SITES];
CONTACT_PIN_DATA	cont_pre_CS3O[NUM_SITES];
CONTACT_PIN_DATA	cont_post_CS3O[NUM_SITES];
CONTACT_PIN_DATA	cont_pre_CS1P[NUM_SITES];
CONTACT_PIN_DATA	cont_post_CS1P[NUM_SITES];
CONTACT_PIN_DATA	cont_pre_CP1[NUM_SITES];
CONTACT_PIN_DATA	cont_post_CP1[NUM_SITES];
CONTACT_PIN_DATA	cont_pre_CS3M[NUM_SITES];
CONTACT_PIN_DATA	cont_post_CS3M[NUM_SITES];
CONTACT_PIN_DATA	cont_pre_CS2M[NUM_SITES];
CONTACT_PIN_DATA	cont_post_CS2M[NUM_SITES];
CONTACT_PIN_DATA	cont_pre_CS3P[NUM_SITES];
CONTACT_PIN_DATA	cont_post_CS3P[NUM_SITES];
CONTACT_PIN_DATA	cont_pre_CS2O[NUM_SITES];
CONTACT_PIN_DATA	cont_post_CS2O[NUM_SITES];
CONTACT_PIN_DATA	cont_pre_CS2P[NUM_SITES];
CONTACT_PIN_DATA	cont_post_CS2P[NUM_SITES];
CONTACT_PIN_DATA	cont_pre_CS1M[NUM_SITES];
CONTACT_PIN_DATA	cont_post_CS1M[NUM_SITES];
CONTACT_PIN_DATA	cont_pre_CP2[NUM_SITES];
CONTACT_PIN_DATA	cont_post_CP2[NUM_SITES];
CONTACT_PIN_DATA	cont_pre_VOOS[NUM_SITES];
CONTACT_PIN_DATA	cont_post_VOOS[NUM_SITES];
CONTACT_PIN_DATA	cont_pre_GLA[NUM_SITES];
CONTACT_PIN_DATA	cont_post_GLA[NUM_SITES];
CONTACT_PIN_DATA	cont_pre_GHB[NUM_SITES];
CONTACT_PIN_DATA	cont_post_GHB[NUM_SITES];
CONTACT_PIN_DATA	cont_pre_GLC[NUM_SITES];
CONTACT_PIN_DATA	cont_post_GLC[NUM_SITES];
CONTACT_PIN_DATA	cont_pre_SA[NUM_SITES];
CONTACT_PIN_DATA	cont_post_SA[NUM_SITES];
CONTACT_PIN_DATA	cont_pre_LSSB[NUM_SITES];
CONTACT_PIN_DATA	cont_post_LSSB[NUM_SITES];
CONTACT_PIN_DATA	cont_pre_SC[NUM_SITES];
CONTACT_PIN_DATA	cont_post_SC[NUM_SITES];
CONTACT_PIN_DATA	cont_pre_GHA[NUM_SITES];
CONTACT_PIN_DATA	cont_post_GHA[NUM_SITES];
CONTACT_PIN_DATA	cont_pre_GLB[NUM_SITES];
CONTACT_PIN_DATA	cont_post_GLB[NUM_SITES];
CONTACT_PIN_DATA	cont_pre_GHC[NUM_SITES];
CONTACT_PIN_DATA	cont_post_GHC[NUM_SITES];
CONTACT_PIN_DATA	cont_pre_SB[NUM_SITES];
CONTACT_PIN_DATA	cont_post_SB[NUM_SITES];
CONTACT_PIN_DATA	cont_pre_LSSA[NUM_SITES];
CONTACT_PIN_DATA	cont_post_LSSA[NUM_SITES];
CONTACT_PIN_DATA	cont_pre_LSSC[NUM_SITES];
CONTACT_PIN_DATA	cont_post_LSSC[NUM_SITES];
CONTACT_PIN_DATA	cont_pre_Vreg[NUM_SITES];
CONTACT_PIN_DATA	cont_post_Vreg[NUM_SITES];
CONTACT_PIN_DATA	cont_pre_DIAG[NUM_SITES];
CONTACT_PIN_DATA	cont_post_DIAG[NUM_SITES];
CONTACT_PIN_DATA	cont_pre_STR[NUM_SITES];
CONTACT_PIN_DATA	cont_post_STR[NUM_SITES];
CONTACT_PIN_DATA	cont_pre_SCK[NUM_SITES];
CONTACT_PIN_DATA	cont_post_SCK[NUM_SITES];
CONTACT_PIN_DATA	cont_pre_SDI[NUM_SITES];
CONTACT_PIN_DATA	cont_post_SDI[NUM_SITES];
CONTACT_PIN_DATA	cont_pre_SDO[NUM_SITES];
CONTACT_PIN_DATA	cont_post_SDO[NUM_SITES];
CONTACT_PIN_DATA	cont_pre_EN[NUM_SITES];
CONTACT_PIN_DATA	cont_post_EN[NUM_SITES];
CONTACT_PIN_DATA	cont_pre_HA[NUM_SITES];
CONTACT_PIN_DATA	cont_post_HA[NUM_SITES];
CONTACT_PIN_DATA	cont_pre_LA[NUM_SITES];
CONTACT_PIN_DATA	cont_post_LA[NUM_SITES];
CONTACT_PIN_DATA	cont_pre_HB[NUM_SITES];
CONTACT_PIN_DATA	cont_post_HB[NUM_SITES];
CONTACT_PIN_DATA	cont_pre_LB[NUM_SITES];
CONTACT_PIN_DATA	cont_post_LB[NUM_SITES];
CONTACT_PIN_DATA	cont_pre_HC[NUM_SITES];
CONTACT_PIN_DATA	cont_post_HC[NUM_SITES];
CONTACT_PIN_DATA	cont_pre_LC[NUM_SITES];
CONTACT_PIN_DATA	cont_post_LC[NUM_SITES];
CONTACT_PIN_DATA	cont_pre_RESET[NUM_SITES];
CONTACT_PIN_DATA	cont_post_RESET[NUM_SITES];
CONTACT_PIN_DATA	cont_pre_SAL[NUM_SITES];
CONTACT_PIN_DATA	cont_post_SAL[NUM_SITES];
CONTACT_PIN_DATA	cont_pre_SBL[NUM_SITES];
CONTACT_PIN_DATA	cont_post_SBL[NUM_SITES];
CONTACT_PIN_DATA	cont_pre_SCL[NUM_SITES];
CONTACT_PIN_DATA	cont_post_SCL[NUM_SITES];

double	OSC_internal_clk_period[NUM_SITES];

//From 4918TTR for Outlier testing 8/28/2019
int Test_Coverage_Matrix[NUM_TEST_BLOCKS][NUM_TEST_TEMP] = 
//			P	P	F	F	C			
//			R	R	T	T	I		
//			O	O	H	C	P
//			B	B	O	O	A
//			E	E	T	L	S	
//			R	C		D	S
//			O	O	
//			O	L
//			M	D

// Assign 1 to exclude tests
// Assign 0 to include tests 
		
	{	{	1,	1,	1,	1,	0},	//0		// 0	EXCLUDE	Assign 1 to exclude tests from all test passes ,not used
		{	0,	1,	1,	1,	0},	//1	 	// 1	CONTINUITY 
		{	1,	1,	1,	1,	0},	//1	 	// 2	SUPPLY_CURRENT
		{	1,	1,	1,	1,	0},	//0	 	// 3	EEPROM_PROGRAM
		{	1,	1,	1,	1,	0},	//0	 	// 4	EEPROM_PROGRAM_HOT
		{	1,	0,	0,	1,	0},	//1	 	// 5	IN_LOGIC_CURRENT
		{	1,	1,	1,	1,	0},	//1	 	// 6	PHASE_CURRENT
		{	1,	1,	1,	1,	0},	//1	 	// 7	BG_TRIM
		{	1,	1,	0,	1,	0},	//1		// 8	TSD
		{	1,	1,	1,	1,	0},	//0		// 9	CS_TRIM
		{	1,	0,	1,	1,	0},	//0		// 10	EEPROM_PROGRAM_VALUES
		{	1,	1,	1,	1,	0},	//1		// 11	IN_LOGIC_V
		{	1,	1,	1,	1,	0},	//0		// 12	SCAN_PRE
		{	1,	1,	1,	1,	0},	//0		// 13	GATE_STRESS
		{	1,	1,	1,	1,	0},	//0		// 14	SCAN
		{	1,	1,	1,	1,	0},	//1		// 15	OUT_LOGIC
		{	1,	1,	1,	1,	0},	//0		// 16	CS_DC
		{	1,	1,	1,	1,	0},	//0		// 17	CS_TRANS
		{	1,	1,	1,	1,	1},	//0		// 18	CHARGE_PUMP
		{	1,	1,	1,	1,	1},	//1		// 19	VREG
		{	1,	1,	1,	1,	0},	//0		// 20	BOOT_STRAP
		{	1,	1,	1,	1,	0},	//0		// 21	GATE_SLEW_CURRENTS
		{	1,	1,	1,	1,	0},	//0		// 22	UV
		{	1,	1,	1,	1,	0},	//0		// 23	GATE_UV
		{	1,	1,	1,	1,	0},	//0		// 24	STB_STG_FAULTS
		{	1,	1,	1,	1,	0},	//0		// 25	OPEN_LOAD
		{	1,	0,	0,	1,	0},	//0		// 26	GATE_TIMING
		{	1,	1,	1,	1,	0},	//0		// 27	SUPPLY_GATE
		{	1,	1,	1,	1,	0},	//1		// 28	POST_CONT
		{	1,	1,	1,	1,	0},	//0		// 29	FINAL_CONT
		{	1,	1,	1,	1,	0},	//1		// 30	OSCTRIM
		{	1,	1,	1,	1,	0},	//0		// 31	Extra
		{	1,	1,	1,	1,	1}};//0		// 32	Gate_RDSON

//ADDED FOR BG TRIMMING SITE SHIFT RTM -RLM 

RESULTS_STR step_val_BG[NUM_SITES]; 
RESULTS_STR ave_step_BG[NUM_SITES]; 

int q1,q2,q3,q4;
double arr_BG [NUM_SITES][loopSiteRTM];
double Shift_Site_BG;
double Max_Site_BG;
double Min_Site_BG;
int iteration_BG[NUM_SITES] = {1,1,1,1};

//ADDED FOR IBIAS TRIMMING SITE SHIFT RTM -RLM 

RESULTS_STR step_val_Ibias[NUM_SITES]; 
RESULTS_STR ave_step_Ibias[NUM_SITES]; 

double arr_Ibias [NUM_SITES][loopSiteRTM];
double Shift_Site_Ibias;
double Max_Site_Ibias;
double Min_Site_Ibias;
int iteration_Ibias[NUM_SITES] = {1,1,1,1};
int r1,r2,r3,r4;

//ADDED FOR OSC TRIMMING SITE SHIFT RTM -RLM 

RESULTS_STR step_val_Osc[NUM_SITES]; 
RESULTS_STR ave_step_Osc[NUM_SITES]; 

double arr_Osc [NUM_SITES][loopSiteRTM];
double Shift_Site_Osc;
double Max_Site_Osc;
double Min_Site_Osc;
int iteration_Osc[NUM_SITES] = {1,1,1,1};
int t1,t2,t3,t4;

//ADDED FOR TSD TRIMMING SITE SHIFT RTM -RLM 

RESULTS_STR step_val_TSD[NUM_SITES]; 
RESULTS_STR ave_step_TSD[NUM_SITES]; 

double arr_TSD [NUM_SITES][loopSiteRTM];
double Shift_Site_TSD;
double Max_Site_TSD;
double Min_Site_TSD;
int iteration_TSD[NUM_SITES] = {1,1,1,1};
int u1,u2,u3,u4;

//ADDED FOR CS TRIMMING SITE SHIFT RTM -RLM 

RESULTS_STR step_val_CS[NUM_SITES]; 
RESULTS_STR ave_step_CS[NUM_SITES]; 

double arr_CS [NUM_SITES][loopSiteRTM];
double Shift_Site_CS;
double Max_Site_CS;
double Min_Site_CS;
int iteration_CS[NUM_SITES] = {1,1,1,1};
int v1,v2,v3,v4;


//cpp TT global variables
RESULTS_STR		Overall_TestTime[NUM_SITES];
double				cpp_subtest_TT_results[20];
int					num_subtest_TTs;
void				boardcheck();

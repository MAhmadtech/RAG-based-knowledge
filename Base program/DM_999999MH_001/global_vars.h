Driver_115	drv(NUM_SITES);

PRODUCT				product;
DSC					dsc;
LONG				prodCode;
CAS					cas;
TEMPER				temperature;
TESTLIMITS			limits;

TEST_FLOOR			location;
HANDLER				Handler2Use;
PROBE_PASS			probe_pass;

bool				trim_pass = false;
bool				GUI_programmed_pass = false;
//bool				TrimLockOut = true;

EE_Data				part_data[NUM_SITES];

trim0				ms_prod_track_0[NUM_SITES];
trim1				ms_prod_track_1[NUM_SITES];
trim2				ms_prod_track_2[NUM_SITES];
trim3				ms_dut_id_cfg[NUM_SITES];
testmode4			ms_trim_cfg0[NUM_SITES]; 
testmode5			ms_trim_cfg1[NUM_SITES];
testmode6			ms_dig_cfg_trim[NUM_SITES];
trim7				ms_factory_cfg[NUM_SITES];


//testmode224			check_EE_status[NUM_SITES];

unsigned int		temp_read_result[NUM_SITES];
unsigned int		spi_temp_read_result[NUM_SITES];

int					gage_exec_cnt;

int 				TED_Match_flag;

cDataCache			tdc;

int					gSecurityLvl = 0;



char				*DatalogDescript[DSSIZE];
char				*DatalogUnits[DSSIZE];
double				DatalogFormat[DSSIZE];
char				*LowFailBin[DSSIZE];
char				*HighFailBin[DSSIZE];
char				*FTL_desc[42];
char				*FTL_units[42];


//Continuity Global Variable
RESULTS_STR contact_group_odd_fvmi_neg_PRE[NUM_SITES*11],
			contact_lss_odd_fvmi_neg_PRE[NUM_SITES],
			contact_group_odd_fvmi_pos_PRE[NUM_SITES*11],
			contact_lss_odd_fvmi_pos_PRE[NUM_SITES],
			contact_group_even_fvmi_neg_PRE[NUM_SITES*10],
			contact_group_even_fvmi_pos_PRE[NUM_SITES*10];

// EEPROM Global Variables
int					Offline;
int					Eagle_SN;
int					AppsBoard_SN;
int					DibBoard_SN;
int					DutCard_SN;
int					ProbeCard_SN;

// Array of function pointers
unsigned long (*getContentFunctions[])(void) = {
		getContentEE1_Reg0,  getContentEE1_Reg1,  getContentEE1_Reg2,  getContentEE1_Reg3,
		getContentEE1_Reg4,  getContentEE1_Reg5,  getContentEE1_Reg6,  getContentEE1_Reg7,
		getContentEE1_Reg8,  getContentEE1_Reg9,  getContentEE1_Reg10, getContentEE1_Reg11,
		getContentEE1_Reg12, getContentEE1_Reg13, getContentEE1_Reg14, getContentEE1_Reg15,
		getContentEE1_Reg16, getContentEE1_Reg17, getContentEE1_Reg18, getContentEE1_Reg19,
		getContentEE1_Reg20, getContentEE1_Reg21, getContentEE1_Reg22, getContentEE1_Reg23,
		getContentEE1_Reg24, getContentEE1_Reg25, getContentEE1_Reg26, getContentEE1_Reg27,
		getContentEE1_Reg28, getContentEE1_Reg29, getContentEE1_Reg30, getContentEE1_Reg31};

int		getContentFunctionsSize = sizeof(getContentFunctions) / sizeof(getContentFunctions[0]);

EEPROM_INSTANT_STAT EEPROM_PIB;
EEPROM_INSTANT_STAT EEPROM_PRB;
EEPROM_INSTANT_STAT EEPROM_UPIB;
bool				HW_Change;
bool				HW_first;

//LBC: Declare BoardDiag class
BoardDiagnostic		diag;

UTILSTAT_STR		utilInfo;
MSINFO				msinfo;

bool				gUsingTDR = false;			// assume TDR usage is disable unless enabled in PDF and passes TDR-measurements

bool				StressEnabled = false;		// Stress tests at probe/postbake1 & FT/HOT (warmest temps per location)
bool				Post_Cont = false;
bool				Post_Sup  = false;
bool				Post_Scan = false;

double				LimitLo[DSSIZE];
double				LimitHi[DSSIZE];

ACTIVE_TEST_FUNC	test_block;	
RAM_ROM_CHECKS		bist_select;

CUserRegs			userMap;					// Global register image for all user registers using I2C
CUserRegs_SPI		userspiMap;					// Global register image for all user registers using SPI

//SPI_Page			page;

CTrimRegs			trimMap;					// Global register image for all trim registers
CEERegs				eeMap;						// Global register image for all EE registers

CTestmodeRegs		tmMap;						// Global register image for all testmode registers
CTestmodeRegs_SPI	tmspiMap;					// Global register image for all testmode registers

CSerialIO			serial;						// Global serial-IO instantiation for I2C reads/writes
CSerialIO_SPI		serial_spi;					// Global serial-IO instantiation for SPI reads/writes

double				digInHiV;
double				digInLoV;

// Gate Output Voltage global used across test block
GATE_OUTPUT_VOL		meas_gate_Voltage[5][NUM_SITES];		// There are 5 gates on 4 sites

CONTACT_LEAK_STRUCT			results_data_struct,
							post_results_data_struct,
							delta_data_struct;

// Used for setting SPU resource using FOR_EACH_SITE (CANNOT use accumulator with SPU)
int					SPU_list_A[] = { SPU0,  SPU8,  SPU26,  SPU36 };
int					SPU_list_B[] = { SPU1,  SPU9,  SPU27,  SPU37 };
int					SPU_list_C[] = { SPU2,  SPU10,  SPU30,  SPU38 };
int					SPU_list_D[] = { SPU3,  SPU11,  SPU31,  SPU39 };

int					QMSA_list[] = { QMS0,	QMS1,	QMS4,	QMS5 };
int					QMSB_list[] = { QMS2,	QMS3,	QMS6,	QMS7 };

int					MPU_list[] = { MPU88, MPU89, MPU90, MPU91 };

int					QTMU_list[] = { QTMU0, QTMU1, QTMU2, QTMU3 };


// SHOVE target DAC value
int					SHOVE_vpos_DAC[NUM_SITES];

//ADC
double				VREFP[NUM_SITES]; //positive reference for PIB DAC
double				VREFN[NUM_SITES]; //negative reference for PIB DAC
double				DACOUT_0p5_error[NUM_SITES]; //low data point for PIB DAC error compensation
double				DACOUT_4p5_error[NUM_SITES]; //high data point for PIB DAC error compensation
double				DAC_VOUT[NUM_SITES];
int					DAC_CODE_IN[NUM_SITES];
double				comp_DAC_VOUT[NUM_SITES];
bool				EN_DAC_COMP;



//MISC
double				my_timer = 0;
RESULTS_STR			post_trim_BG[NUM_SITES];
RESULTS_STR			post_trim_CSA_0V[NUM_SITES];
unsigned long int	dut_id[NUM_SITES];
bool				TM_FGRD_pullup;  //Change to FALSE when running a device that has ECC errors that enable internal FGRD pull-up. For proper ECC (production) keep this as TRUE


//cpp TT global variables
double				cpp_subtest_TT_results[20];
int					num_subtest_TTs;

//// HCM defines
//int	FloatSPU_Vbb_Vcp[]= {				HCM_CP2_CP4_SREV_VCP_GP, HCMxD_Relay,
//										HCM_VBB_CP3_LSS_GREV_GP,  HCMxA_Relay };
//int	FloatSPU_Vbb_Vcp_pairs =			sizeof(FloatSPU_Vbb_Vcp) / (2*sizeof(FloatSPU_Vbb_Vcp[0]));
//
//int	FloatSPU_SREV_GREV[]= {				HCM_CP2_CP4_SREV_VCP_GP, HCMxC_Relay,
//										HCM_VBB_CP3_LSS_GREV_GP, HCMxD_Relay };
//int	FloatSPU_SREV_GREV_pairs =			sizeof(FloatSPU_SREV_GREV) / (2*sizeof(FloatSPU_SREV_GREV[0]));
//
//int	FloatSPU_SBRG_GBRG[]= {				HCM_Sx_SBRG_GP, HCMxD_Relay,
//										HCM_Gx_GBRG_GP, HCMxD_Relay };
//int	FloatSPU_SBRG_GBRG_pairs =			sizeof(FloatSPU_SBRG_GBRG) / (2*sizeof(FloatSPU_SBRG_GBRG[0]));
//
//int	FloatSPU_SU_GU[]= {					HCM_Sx_SBRG_GP, HCMxC_Relay,
//										HCM_Gx_GBRG_GP, HCMxC_Relay };
//int	FloatSPU_SU_GU_pairs =				sizeof(FloatSPU_SU_GU) / (2*sizeof(FloatSPU_SU_GU[0]));
//
//int	FloatSPU_SV_GV[]= {					HCM_Sx_SBRG_GP, HCMxB_Relay,
//										HCM_Gx_GBRG_GP, HCMxB_Relay };
//int	FloatSPU_SV_GV_pairs =				sizeof(FloatSPU_SV_GV) / (2*sizeof(FloatSPU_SV_GV[0]));
//
//int	FloatSPU_SW_GW[]= {					HCM_Sx_SBRG_GP, HCMxA_Relay,
//										HCM_Gx_GBRG_GP, HCMxA_Relay };
//int	FloatSPU_SW_GW_pairs =				sizeof(FloatSPU_SW_GW) / (2*sizeof(FloatSPU_SW_GW[0]));
//
//int FloatSPU_SU_LSS[]= {				HCM_Sx_SBRG_GP, HCMxC_Relay,
//										HCM_VBB_CP3_LSS_GREV_GP, HCMxC_Relay };
//int	FloatSPU_SU_LSS_pairs =				sizeof(FloatSPU_SU_LSS) / (2*sizeof(FloatSPU_SU_LSS[0]));
//
//int FloatSPU_SW_LSS[]= {				HCM_Sx_SBRG_GP, HCMxA_Relay,
//										HCM_VBB_CP3_LSS_GREV_GP, HCMxC_Relay };
//int	FloatSPU_SW_LSS_pairs =				sizeof(FloatSPU_SW_LSS) / (2*sizeof(FloatSPU_SW_LSS[0]));


//==========================================================================================================================================
//
//	 888888ba                    oo            dP							888888ba           .8888b                   dP   dP            
//	 88    `8b                                 88							88    `8b          88   "                   88   88            
//	 88aaaa8P' .d8888b. .d8888b. dP .d8888b. d8888P .d8888b. 88d888b.		88     88 .d8888b. 88aaa  .d8888b. dP    dP 88 d8888P .d8888b.	
//	 88   `8b. 88ooood8 88'  `88 88 Y8ooooo.   88   88ooood8 88'  `88		88     88 88ooood8 88     88'  `88 88    88 88   88   Y8ooooo. 
//	 88     88 88.  ... 88.  .88 88       88   88   88.  ... 88				88    .8P 88.  ... 88     88.  .88 88.  .88 88   88         88 
//	 dP     dP `88888P' `8888P88 dP `88888P'   dP   `88888P' dP				8888888P  `88888P' dP     `88888P8 `88888P' dP   dP   `88888P' 
//	                         .88											
//	                     d8888P												
//==========================================================================================================================================
//
//	NOTES:
//
//	Creation:
//	  *	Need 2 separate tables -- one for 49106 and one for 49107
//	  * Combine all associated CAS's in each table (for the particular device, of course)
//	  * For optimum speed, do not specify registers whose value is 0x000; however, you might leave a "placeholder" commented-out
//		in case a non-zero default is ever specified (and then uncomment it, of course)
//
//	Operation:
//	  *	Table associated with user-entry ('106 or '107) is automatically sorted upon first use
//		  *	...by CAS, then by register-type (CUSTOMER vs. TEST), then by address/register-number
//	  * Sorted table is (binary) searched for matching CAS + register-type + address
//		  *	...if a match is not found in the table when the <reset()> method is called, the default value of 0x000 is returned
//		  * ...if there is an error in the PRODUCT, an ETS Fatal-error message is issued & 0xFFFF is returned
//
//==========================================================================================================================================
//
registerDefaults regDefs_cas11660[] =
{ //	CAS	   CUSTOMER/TEST   Register Number		Value
  //  -------  --------------  -------------------  -----

	{ CAS11660, USER_WRITE, EE0_REG_0,			0},
	{ CAS11660, USER_WRITE, EE0_REG_1,			0},
	{ CAS11660, USER_WRITE, EE0_REG_2,			0},
	{ CAS11660, USER_WRITE, EE0_REG_3,			0},
	{ CAS11660, USER_WRITE, EE1_REG_0,			1},
	{ CAS11660, USER_WRITE, EE1_REG_1,			2},
	{ CAS11660, USER_WRITE, EE1_REG_2,			3},
	{ CAS11660, USER_WRITE, EE1_REG_3,			4},
	{ CAS11660, USER_WRITE, EE1_REG_4,			5},
	{ CAS11660, USER_WRITE, EE1_REG_5,			6},
	{ CAS11660, USER_WRITE, EE1_REG_6,			7},
	{ CAS11660, USER_WRITE, EE1_REG_7,			8},
	{ CAS11660, USER_WRITE, EE1_REG_8,			9},
	{ CAS11660, USER_WRITE, EE1_REG_9,			10},
	{ CAS11660, USER_WRITE, EE1_REG_10,			11},
	{ CAS11660, USER_WRITE, EE1_REG_11,			12},
	{ CAS11660, USER_WRITE, EE1_REG_12,			13},
	{ CAS11660, USER_WRITE, EE1_REG_13,			14},
	{ CAS11660, USER_WRITE, EE1_REG_14,			15},
	{ CAS11660, USER_WRITE, EE1_REG_15,			16},
	{ CAS11660, USER_WRITE, EE1_REG_16,			17},
	{ CAS11660, USER_WRITE, EE1_REG_17,			18},
	{ CAS11660, USER_WRITE, EE1_REG_18,			19},
	{ CAS11660, USER_WRITE, EE1_REG_19,			20},
	{ CAS11660, USER_WRITE, EE1_REG_20,			21},
	{ CAS11660, USER_WRITE, EE1_REG_21,			22},
	{ CAS11660, USER_WRITE, EE1_REG_22,			23},
	{ CAS11660, USER_WRITE, EE1_REG_23,			24},
	{ CAS11660, USER_WRITE, EE1_REG_24,			25},
	{ CAS11660, USER_WRITE, EE1_REG_25,			26},
	{ CAS11660, USER_WRITE, EE1_REG_26,			27},
	{ CAS11660, USER_WRITE, EE1_REG_27,			28},
	{ CAS11660, USER_WRITE, EE1_REG_28,			29},
	{ CAS11660, USER_WRITE, EE1_REG_29,			30},
	{ CAS11660, USER_WRITE, EE1_REG_30,			31},
	{ CAS11660, USER_WRITE, EE1_REG_31,			32}	
	
};
const size_t regDefsCnt_cas11660 = _countof( regDefs_cas11660 );


registerDefaults regDefs_cas11694[] =
{ //	CAS	   CUSTOMER/TEST   Register Number		Value
  //  -------  --------------  -------------------  -----

	{ CAS11694, USER_WRITE, EE0_REG_0,				0},
	{ CAS11694, USER_WRITE, EE0_REG_1,				0},
	{ CAS11694, USER_WRITE, EE0_REG_2,				0},
	{ CAS11694, USER_WRITE, EE0_REG_3,				0},
	{ CAS11694, USER_WRITE, EE1_REG_0,			0xF8D045B7},
	{ CAS11694, USER_WRITE, EE1_REG_1,			0x11DFFA6C},
	{ CAS11694, USER_WRITE, EE1_REG_2,			0x43601102},
	{ CAS11694, USER_WRITE, EE1_REG_3,			0xAEDF8255},
	{ CAS11694, USER_WRITE, EE1_REG_4,			0x93FD1C72},
	{ CAS11694, USER_WRITE, EE1_REG_5,			0x010057ED},
	{ CAS11694, USER_WRITE, EE1_REG_6,			0x028C0981},
	{ CAS11694, USER_WRITE, EE1_REG_7,			0x010019C5},
	{ CAS11694, USER_WRITE, EE1_REG_8,			0x85F88C20},
	{ CAS11694, USER_WRITE, EE1_REG_9,			0x01604FC0},
	{ CAS11694, USER_WRITE, EE1_REG_10,			0xE0005024},
	{ CAS11694, USER_WRITE, EE1_REG_11,			0x095D4835},
	{ CAS11694, USER_WRITE, EE1_REG_12,			0x02020000},
	{ CAS11694, USER_WRITE, EE1_REG_13,			0x8C4C0004},
	{ CAS11694, USER_WRITE, EE1_REG_14,			0x00008E10},
	{ CAS11694, USER_WRITE, EE1_REG_15,			0x354A15AE},
	{ CAS11694, USER_WRITE, EE1_REG_16,			0x00000100},
	{ CAS11694, USER_WRITE, EE1_REG_17,			0x0103B921},
	{ CAS11694, USER_WRITE, EE1_REG_18,			0x01C2001D},
	{ CAS11694, USER_WRITE, EE1_REG_19,			0x00800051},
	{ CAS11694, USER_WRITE, EE1_REG_20,			0x00110000},
	{ CAS11694, USER_WRITE, EE1_REG_21,			0xFF08A199},
	{ CAS11694, USER_WRITE, EE1_REG_22,			0x08CE006D},
	{ CAS11694, USER_WRITE, EE1_REG_23,			0x7FFF04F4},
	{ CAS11694, USER_WRITE, EE1_REG_24,			0x00000000},
	{ CAS11694, USER_WRITE, EE1_REG_25,			0x00000000},
	{ CAS11694, USER_WRITE, EE1_REG_26,			0x00000000},
	{ CAS11694, USER_WRITE, EE1_REG_27,			0x00000000},
	{ CAS11694, USER_WRITE, EE1_REG_28,			0x4D5B0660},
	{ CAS11694, USER_WRITE, EE1_REG_29,			0x00000000},
	{ CAS11694, USER_WRITE, EE1_REG_30,			0x00000000},
	{ CAS11694, USER_WRITE, EE1_REG_31,			0x00000000}	
	
};
const size_t regDefsCnt_cas11694 = _countof( regDefs_cas11694 );

registerDefaults regDefs_cas11693[] =
{ //	CAS	   CUSTOMER/TEST   Register Number		Value
  //  -------  --------------  -------------------  -----

	{ CAS11693, USER_WRITE, EE0_REG_0,				0},
	{ CAS11693, USER_WRITE, EE0_REG_1,				0},
	{ CAS11693, USER_WRITE, EE0_REG_2,				0},
	{ CAS11693, USER_WRITE, EE0_REG_3,				0}
	
};
const size_t regDefsCnt_cas11693 = _countof( regDefs_cas11693 );


registerDefaults regDefs_cas11726[] =
{ //	CAS	   CUSTOMER/TEST   Register Number		Value
  //  -------  --------------  -------------------  -----

	{ CAS11726, USER_WRITE, EE0_REG_0,				0},
	{ CAS11726, USER_WRITE, EE0_REG_1,				0},
	{ CAS11726, USER_WRITE, EE0_REG_2,				0},
	{ CAS11726, USER_WRITE, EE0_REG_3,				0}
	
};
const size_t regDefsCnt_cas11726 = _countof( regDefs_cas11726 );


registerDefaults regDefs_cas11727[] =
{ //	CAS	   CUSTOMER/TEST   Register Number		Value
  //  -------  --------------  -------------------  -----

	{ CAS11727, USER_WRITE, EE0_REG_0,				0},
	{ CAS11727, USER_WRITE, EE0_REG_1,				0},
	{ CAS11727, USER_WRITE, EE0_REG_2,				0},
	{ CAS11727, USER_WRITE, EE0_REG_3,				0}
	
};
const size_t regDefsCnt_cas11727 = _countof( regDefs_cas11727 );



extern Driver_115	drv;				// Declare the handler driver class.

extern PRODUCT				product;
extern DSC					dsc;
extern LONG					prodCode;
extern CAS					cas;
extern TEMPER				temperature;
extern TESTLIMITS			limits;

extern TEST_FLOOR			location;
extern HANDLER				Handler2Use;
extern PROBE_PASS			probe_pass;

//extern bool					TrimLockOut;
extern bool					trim_pass;
extern bool					GUI_programmed_pass;
extern EE_Data				part_data[NUM_SITES];

extern trim0				ms_prod_track_0[NUM_SITES];
extern trim1				ms_prod_track_1[NUM_SITES]; 
extern trim2				ms_prod_track_2[NUM_SITES];
extern trim3				ms_dut_id_cfg[NUM_SITES];
extern testmode4			ms_trim_cfg0[NUM_SITES]; 
extern testmode5			ms_trim_cfg1[NUM_SITES];
extern testmode6			ms_dig_cfg_trim[NUM_SITES];
extern trim7				ms_factory_cfg[NUM_SITES];

extern unsigned int			temp_read_result[NUM_SITES];
extern unsigned int			spi_temp_read_result[NUM_SITES];

extern int 					TED_Match_flag;

extern cDataCache			tdc;

extern int					gage_exec_cnt;
extern int					gSecurityLvl;


extern double				*LowerLimit;
extern double				*UpperLimit;
extern char					*DatalogDescript[DSSIZE];
extern char					*DatalogUnits[DSSIZE];
extern double				DatalogFormat[DSSIZE];
extern	char				*FTL_desc[42];
extern	char				*FTL_units[42];

//Continuity Global Variable
extern RESULTS_STR	contact_group_odd_fvmi_neg_PRE[NUM_SITES*11],
					contact_lss_odd_fvmi_neg_PRE[NUM_SITES],
					contact_group_odd_fvmi_pos_PRE[NUM_SITES*11],
					contact_lss_odd_fvmi_pos_PRE[NUM_SITES],
					contact_group_even_fvmi_neg_PRE[NUM_SITES*10],
					contact_group_even_fvmi_pos_PRE[NUM_SITES*10];


// EEPROM Global Variables
extern int					Offline;
extern int					Eagle_SN;
extern int					AppsBoard_SN;
extern int					DibBoard_SN;
extern int					DutCard_SN;
extern int					ProbeCard_SN;

extern unsigned long (*getContentFunctions[])(void);

extern int		getContentFunctionsSize;

//ADC
extern double				VREFP[NUM_SITES]; //positive reference for PIB DAC
extern double				VREFN[NUM_SITES]; //negative reference for PIB DAC
extern double				DACOUT_0p5_error[NUM_SITES]; //low data point for PIB DAC error compensation
extern double				DACOUT_4p5_error[NUM_SITES]; //high data point for PIB DAC error compensation
extern double				DAC_VOUT[NUM_SITES];
extern int					DAC_CODE_IN[NUM_SITES];
extern double				comp_DAC_VOUT[NUM_SITES];
extern bool					EN_DAC_COMP;



//MISC
extern double				my_timer;
extern RESULTS_STR			post_trim_BG[NUM_SITES];
extern RESULTS_STR			post_trim_CSA_0V[NUM_SITES];
extern unsigned long int	dut_id[NUM_SITES];
extern bool					TM_FGRD_pullup;

//cpp TT global variables
extern double				cpp_subtest_TT_results[20];
extern int					num_subtest_TTs;


extern UTILSTAT_STR			utilInfo;
extern MSINFO				msinfo;

extern EEPROM_INSTANT_STAT EEPROM_PIB;
extern EEPROM_INSTANT_STAT EEPROM_PRB;
extern EEPROM_INSTANT_STAT EEPROM_UPIB;
extern bool HW_Change;
extern bool HW_first;

extern bool					gUsingTDR;			// assume TDR usage is disabled unless enabled in PDF and passes TDR-measurements

extern bool					StressEnabled;		// Stress tests at probe/postbake1 & FT/HOT (warmest temps per location)
extern bool					Post_Cont;
extern bool					Post_Sup;
extern bool					Post_Scan;

extern double				LimitLo[DSSIZE];
extern double				LimitHi[DSSIZE];

extern ACTIVE_TEST_FUNC		test_block;
extern RAM_ROM_CHECKS		bist_select;

extern CUserRegs			userMap;			// Global register image for all user registers
extern CUserRegs_SPI		userspiMap;			// Global register image for all user spi registers

extern CTrimRegs			trimMap;			// Global register image for all trim registers
extern CEERegs				eeMap;				// Global register image for all EE registers

extern CTestmodeRegs		tmMap;				// Global register image for all testmode registers
extern CTestmodeRegs_SPI	tmspiMap;			// Global register image for all testmode spi registers

extern CSerialIO			serial;				// Global serial-IO instantiation for I2C reads/writes
extern CSerialIO_SPI		serial_spi;			// Global serial-IO instantiation for SPI reads/writes

extern double				digInHiV;
extern double				digInLoV;


extern						registerDefaults	regDefs_cas11660[], regDefs_cas11694[], regDefs_cas11693[], regDefs_cas11726[], regDefs_cas11727[];
extern const size_t			regDefsCnt_cas11660, regDefsCnt_cas11694, regDefsCnt_cas11693, regDefsCnt_cas11726, regDefsCnt_cas11727;

extern GATE_OUTPUT_VOL		meas_gate_Voltage[5][NUM_SITES];		// There are 5 gates on 4 site

extern struct CONTACT_LEAK_STRUCT	results_data_struct,
									post_results_data_struct,
									delta_data_struct;

extern int					SPU_list_A[];
extern int					SPU_list_B[];
extern int					SPU_list_C[];
extern int					SPU_list_D[];

extern int					QMSA_list[];
extern int					QMSB_list[];
extern int					MPU_list[];

extern int					QTMU_list[];

extern int					SHOVE_vpos_DAC[NUM_SITES];

extern int	FloatSPU_SREV_GREV[];
extern int	FloatSPU_SREV_GREV_pairs;	
extern int	FloatSPU_SBRG_GBRG[];	
extern int	FloatSPU_SBRG_GBRG_pairs;	
extern int	FloatSPU_SU_GU[];		
extern int	FloatSPU_SU_GU_pairs;	
extern int	FloatSPU_SV_GV[];			
extern int	FloatSPU_SV_GV_pairs;	
extern int	FloatSPU_SW_GW[];			
extern int	FloatSPU_SW_GW_pairs;	
extern int	FloatSPU_Vbb_Vcp[];
extern int	FloatSPU_Vbb_Vcp_pairs;
extern int	FloatSPU_SU_LSS[];	
extern int	FloatSPU_SU_LSS_pairs;
extern int	FloatSPU_SW_LSS[];	
extern int	FloatSPU_SW_LSS_pairs;



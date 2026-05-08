// Housekeeping / init
char	*Operator_Dialog_and_Pds_Init( void ); // Defined in Misc_functions
bool	checkForTDR( char *pDir, char *pSDOcorrection ); //- Defined in TDRsupport.cpp
void	FTL_and_EEPROM_setup( void ); // Defined in  Misc_functions
BOOL	Get_Hardware_SN(bool first_check);

void	Initialize_Hardware( void ); //- defined in Misc_Functions
void	Setup_Clks( void ); //- defined in mclk_setup.cpp
void	Setup_Dpin( void ); //- defined in mclk_setup.cpp
void	RAIDE_names( void ); //- defined in ss_namearray.cpp
void	User_Switch_Init( void ); //- defined in Misc_Functions.cpp
void	Vecload( void ); //- defined in mclk_setup.cpp
void	Load_seq( void ); //- defined in AWG_patterns.cpp
void	Load_AWG( void ); //- defined in AWG_patterns.cpp
void	Test_Mode_Key_SPI(); //Enter testmode using SPI

void	ms_groupset( void); //- defined in resource_groups.cpp
 
int		shutdown( int site );

bool	output_cap_calibration( ); // Defined in Misc_Functions

unsigned long CRCChecksum( unsigned long, bool );	// Defined in serial.cpp

// Misc functions
void	mask_all_faults();
void	set_status_reg();
void	Test_Mode_Unlock();
void	Ramp_Powerdown_10V();
void	Ramp_Powerdown_30V();
void	Ramp_Powerdown_100V();
void	Read_All_SHADOW_DATA();
void	Read_All_EEPROM_DATA();
void	Read_All_EEPROM_WORD();
void	Clear_NVM_Registers();
void	Write_NVM_Registers( unsigned long NVM_WRITE[32] ); 
unsigned long int EE_Check_Data( int expect_even, int expect_odd, int site );
unsigned long int EE_Check_Word( int expect_even, int expect_odd, int site );
unsigned int		secdedCalc(unsigned int ee_word, unsigned int ee_addr, unsigned int EE_Sector);
void	eeWrite(unsigned int address, unsigned long *pwData);
void	Create_UniqueID();
void	Read_UniqueID( int );
void	SET_PIB_DAC_VOUT(double DAC_VOUT[4]);
void	WRITE_RAW_PIB_DAC_CODE(int DAC_CODE[4]);
void	PIB_DAC_UNLOCK();
void	PIB_DAC_LOCK();
void	ADC_Convert_and_Read(); 
void	CPP_TT_LOGGING(int subtest_code, int overall_code, int ds_index); // CPP_TT_LOGGING(int subtest_code, int overall_code, int ds_index) See funtion for notes on operation.

//Function inclusions 
unsigned long getContentEE1_Reg0(); 
unsigned long getContentEE1_Reg1(); 
unsigned long getContentEE1_Reg2(); 
unsigned long getContentEE1_Reg3(); 
unsigned long getContentEE1_Reg4(); 
unsigned long getContentEE1_Reg5(); 
unsigned long getContentEE1_Reg6(); 
unsigned long getContentEE1_Reg7(); 
unsigned long getContentEE1_Reg8(); 
unsigned long getContentEE1_Reg9(); 
unsigned long getContentEE1_Reg10(); 
unsigned long getContentEE1_Reg11(); 
unsigned long getContentEE1_Reg12(); 
unsigned long getContentEE1_Reg13(); 
unsigned long getContentEE1_Reg14(); 
unsigned long getContentEE1_Reg15(); 
unsigned long getContentEE1_Reg16(); 
unsigned long getContentEE1_Reg17(); 
unsigned long getContentEE1_Reg18(); 
unsigned long getContentEE1_Reg19(); 
unsigned long getContentEE1_Reg20(); 
unsigned long getContentEE1_Reg21(); 
unsigned long getContentEE1_Reg22(); 
unsigned long getContentEE1_Reg23(); 
unsigned long getContentEE1_Reg24(); 
unsigned long getContentEE1_Reg25(); 
unsigned long getContentEE1_Reg26(); 
unsigned long getContentEE1_Reg27(); 
unsigned long getContentEE1_Reg28(); 
unsigned long getContentEE1_Reg29(); 
unsigned long getContentEE1_Reg30(); 
unsigned long getContentEE1_Reg31(); 

// Contact tests
int 	Cont_Epad( CONTACT_LEAK_STRUCT results_data_struct[] );
int 	Cont_SBRG_SREV( CONTACT_LEAK_STRUCT results_data_struct[], CONTACT_FUNC_SWITCHES test_flow );
int 	Cont_Odd_APU_and_MPU_GP( CONTACT_LEAK_STRUCT results_data_struct[], CONTACT_FUNC_SWITCHES test_flow );
int 	Cont_Even_APU_and_SPU_GP( CONTACT_LEAK_STRUCT results_data_struct[], CONTACT_FUNC_SWITCHES test_flow );
int 	Gate_Leakage( CONTACT_LEAK_STRUCT results_data_struct[], CONTACT_FUNC_SWITCHES test_flow );
int		Datlog_contact_tests( int &DSIndex, CONTACT_LEAK_STRUCT results_data_struct[], CONTACT_FUNC_SWITCHES test_flow );
int		DLog_results_no_bin( int DSIdx, int site, double result, int pass_fail[] );

// Supply and Phase Currents
int		MeasureSleepCurrents( int &DSIndex, double dig_hi, double dig_lo );
int		MeasureSupplyCurrentsCPumpForced( int &DSIndex, double dig_hi, double dig_lo );
int		meas_Ibb_Icp_Ibrg( int &DSIndex, unsigned long wait_delay );
int		meas_Supply_and_Phase_Currents(int &DSIndex, double dig_hi, double dig_lo );
int		meas_Ibb_Ibrg(int &DSIndex, unsigned long wait_delay );
int		meas_ISx_ILss(int &DSIndex, unsigned long wait_delay );
int		meas_ISrev_ISbrg(int &DSIndex, unsigned long wait_delay );

// Logic Input Current
int		meas_logic_input_current( int &DSIndex, double logic_hi, double logic_lo );
int		meas_logic_neg_clamp( int &DSIndex, double clampI );
int		meas_logic_output_V( int &DSIndex, double logic_hi, double logic_lo );

// Charge Pump Tests
int		meas_CPump_Load_Line_Reg( int &DSIndex, double dig_hi, double dig_lo );
int		meas_CPump_UVLO_OVLO( int &DSIndex, double dig_hi, double dig_lo );
int		meas_Vcp_UV_filter_Startup_Blank( int &DSIndex, double dig_hi, double dig_lo );

// UVLO
int		meas_Vbb_UVLO( int &DSIndex, double logic_hi, double logic_lo );

// Internal Regulators
int		meas_BG( int &DSIndex );
int		meas_VPOSA( int &DSIndex );
int		meas_VPOSD( int &DSIndex );
int		meas_internal_clock_freq( int &DSIndex, double dig_hi, double dig_lo );

// Scan
int		Scan_Integrity( int &DSIndex, double dig_hi,  double dig_lo, bool Integrity_fail_log );
int		Scan_Static( int &DSIndex, double dig_hi,  double dig_lo, bool Static_fail_log );
int		Scan_Dynamic( int &DSIndex, double dig_hi,  double dig_lo, bool Dynamic_fail_log );
int		Scan_Iddq( int &DSIndex, double dig_hi,  double dig_lo, SCAN_PATTERN_ENUM scan_pat_select );
int		meas_Iddq( int &DSIndex, SCAN_PATTERN_ENUM pattern, double series_R_actual[], RESULTS_STR Iddq_Ref_Vol[] );
void	CreateVectorFailLog( DPIN_FAILSTR_EX pFailData[], int numfails, char *test_type, char *pin_name, char *device_num, int DPIN_board );

// Gate Drive Test
int		meas_GateDrive_Passive_PD( int &DSIndex );
int		meas_GateDrive_Rdson( int &DSIndex, double dig_hi, double dig_lo );
int		meas_GateDrive_Pulse_I( int &DSIndex, double dig_hi, double dig_lo );
int		meas_GateDrive_OutHighVoltage( int &DSIndex, double dig_hi, double dig_lo );

//// Gate Drive Timing
//int		meas_Gate_Rise_Fall_Time( int &DSIndex, double dig_hi, double dig_lo, GATE_VOUT_MEAS dpin_vout[] );
//int		meas_Gate_Prop_Delay( int &DSIndex, double dig_hi, double dig_lo, GATE_VOUT_MEAS dpin_vout[] );

// Gate VGS UV tests
int		meas_VGS_UVLO_thres( int &DSIndex, double dig_hi, double dig_lo );
int		meas_VGS_UV_filter( int &DSIndex, double dig_hi, double dig_lo );

// TSD tests
int		meas_TSD_TW_threshold( int &DSIndex, RESULTS_STR stackV[] );
int 	TW_check_flags( int &DSIndex );
int		meas_TSD_OT_threshold( int &DSIndex, RESULTS_STR stackV[] );

// VBat Tests
int		meas_Vbat_leakage( int &DSIndex );
int		meas_Vbat_Rdson_range( int &DSIndex );

// Over Current Protection
int		meas_CSN_CSP_input_current( int &DSIndex );
int		meas_OCP_OCN_thres( int &DSIndex, double dig_hi, double dig_lo );
int		find_OC_trip_value( int &DSIndex, char* cap_data_input, char* cap_data_output, char* plot_title );
int		meas_Input_Open_Thres( int &DSIndex );
int		meas_comparator_delay( int &DSIndex, double dig_hi, double dig_lo );

// Body Diode Conduction Monitors
//int		meas_Vbrg_Comp_Thresholds( int &DSIndex, double dig_hi, double dig_lo, VBRG_COMP_THRES Vthres_measured[] );
//int		find_Vbrg_threshold( int &DSIndex, char* data_cap_in, char* data_cap_out, char* plot_title, int num_pts, VBRG_COMP_THRES Vthres_measured[] );
//int		meas_Vbrg_Comp_Delay( int &DSIndex,  VBRG_COMP_THRES Vthres_measured[] );
int		BD_HS_thres( int &DSIndex );
//int		meas_BD_HS_thres( int &DSIndex, int DTB_output, char* output_desc, BD_CONDUCT_SETTINGS test_select );
int		BD_HS_Filter_Time( int &DSIndex );
int		meas_HS_filter_time( int &DSIndex, char* output_desc, bool filter_100uS );	
int		BD_LS_thres( int &DSIndex );
//int		meas_BD_LS_thres( int &DSIndex, int DTB_output, char* output_desc, BD_CONDUCT_SETTINGS test_select );
int		BD_LS_Filter_Time( int &DSIndex );
int		meas_LS_filter_time( int &DSIndex, char* output_desc, bool filter_100uS );	

// Logic Threshold and Sleep/Wake threshold
int	meas_logic_threshold( int &DSIndex, int pin_APU, double dig_hi, double dig_lo, bool sleep_thres=false );
int	meas_Sleep_Wake_delay( int &SDIndex,  double dig_hi, double dig_lo );
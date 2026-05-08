void	RAIDE_names							();
void	Operator_Dialog_and_Pds_Init		();
void	ms_groupset							();
//void	ms_groupset_dual					();
BOOL	Get_Hardware_SN						(bool first_check);
void	FTL_continuity						();
int		Temp_Sensor_Chk						(int &);

void	Plot_Options_Init					();
int		Plot_Options						();
void	Plot_Options_Cleared				();

void	Vecload								();
void	Setup_Dpin							();

void	Load_seq							();
void	Load_AWG							();

void	Initialize_Hardware					();
void	Power_Up							(int);
void	Power_Down							(int);

void    set_alarms							();
void	Cont								();

double	find_greatest_Prop_match			(double [], int [], bool = true);
double	Force_Fuse							(int , int , int , double = (5 MS));
int		Check_Gate_States					(double [], double [], int = GATE_LO);
int		Measure_Fuses						(int &);
int		Zap_Fuse							( char *zap_word, int site );// not used for AA DSC

void load_serial( unsigned long int payload [], char* analog_seq, bool Initial_Write );
void mask_all_faults();
void serial_write( unsigned long int reg_address, unsigned long int payload [], bool Testmode, char* analog_seq = MCU_NOANALOG, bool Initial_Write = false );
void EE_Program( unsigned long int reg_address, unsigned long int payload [] );
void EE_Block_Program( unsigned long int mode, unsigned long int payload [] );
void EE_Erase( unsigned long int reg_address );
void EE_Block_Erase( unsigned long int mode );
void Read_Serial( unsigned long int address  );
void Read_Serialx4x16( );
void Read_Serialx4( );
void read_serial_all(  );

void Test_Mode_Key();
void disable_TopOff_Charge_Pump();


void	CS_exit_testmode();
void	CS_setup_testmode( int csamp, double vin );

void	append_data_to_file( double	offset_array[NUM_SITES][3][64] );
void	burn_Serial( int &dsIdx );
void	get_data_from_file( double offset_error_from_hot[3][64], int site /*, int SN*/ );

void	CreateVectorFailLog( DPIN_FAILSTR_EX pFailData[], int numfails, char *test_type, char *pin_name, char *device_num, int DPIN_board);

void	send_data_to_database(double offset_array[NUM_SITES][3][64], double gain[NUM_SITES][3]);
void	get_data_from_database(double offset_array[NUM_SITES][3][64], double gain[NUM_SITES][3]);

void	tdc_get_data_from_database(double offset_array[NUM_SITES][3][64], double gain[NUM_SITES][3], double Voos[NUM_SITES] );
//void	tdc_get_data_from_database(double offset_array[NUM_SITES][3][64], double gain[NUM_SITES][3], double Voos[NUM_SITES] );//changed offset array from '36' to '64'
void	Create_UniqueID();
void	Read_UniqueID();

double	get_dig_hi();
double	get_dig_lo();
double	get_rcv_hi();
double	get_rcv_lo();

int		meas_open_load_timeout( int &DSIndex );
int		PhasePropDelayTests( int &DSIndex, PHASE_MONITOR_THRES_STRUCT data_struct[] );
int		PhasePropDelaySPUCal( void );

//CS_DC
int	SenseAmpOffsetCalibrationTime( int &DsIndex );
int	meas_calibration_time( int &DSIndex, char *data_name );

//VDS fault qual time
int	meas_Vds_qual_time( int &DSIndex );

//VGS fault qual time
int meas_VGS_fault_qual_time( int &DSIndex );
int	VGS_UV_testmode_reset( void );

//From 4918TTR for Outlier testing 8/28/2019
int		store_contact_data( CONTACT_TEST_TYPE type, CONTACT_PIN_DATA data_struct[], RESULTS_STR	results[] );
int		store_contact_data_SPU_CONT_ALL( RESULTS_STR results[] );
int		store_contact_data_APU_CONT_ALL_LV( RESULTS_STR results[] );
int		store_contact_data_APU_CONT_ALL_HV( RESULTS_STR results[] );
int		store_contact_data_DPU_CONT_ALL( RESULTS_STR results[] );
int		store_contact_data_APU_CONT_ODD( RESULTS_STR results[] );
int		store_contact_data_DPU_CONT_ODD( RESULTS_STR results[] );
int		store_contact_data_APU_CONT_EVEN( RESULTS_STR results[] );
int		store_contact_data_DPU_CONT_EVEN( RESULTS_STR results[] );
int		store_contact_data_SPU_CONT_ALL_POS_FV( RESULTS_STR results[] );
int		store_contact_data_APU_GLx_LSSx_HV( RESULTS_STR GLx_results[], RESULTS_STR LSSx_results[] );
int		store_contact_data_APU_CONT_HV_FLOAT( RESULTS_STR results[], RESULTS_STR resultsDIAG[] );
int		store_contact_data_SPI_HV( RESULTS_STR SPI_HV_leak[] );
int		store_contact_data_APU_SxL_HV( RESULTS_STR SxL_HV_leak[] );
int		store_contact_data_CSAmp_HV( RESULTS_STR CSM_HV_leak[], RESULTS_STR CSP_HV_leak[], RESULTS_STR CSO_HV_leak[] );
int		store_contact_data_APU_GHx_Sx_ALL( RESULTS_STR results_GHx[], RESULTS_STR results_Sx[] );
int		store_contact_data_Cx_FV( RESULTS_STR results[] );

int		meas_HV_leak_CPx( int &DSIndex, double cp1_V, double cp2_V );	
int		meas_HV_leak_GHx_Sx( int &DSIndex, double Vforce );
//int		meas_HV_leak_Sx( int &DSIndex, double Vforce );
int		meas_HV_leak_Vbb_Vreg( int &DSIndex, double Vbb_leak_pos, double Vreg_leak_pos );
int		meas_HV_leak_APU_float( int &DSIndex, double LogicIn_HV_pos, double Diag_HV_pos );
int		meas_HV_leak_GLx_LSSx( int &DSIndex, double GLx_HV_pos, double LSSx_pos );
int		meas_HV_SPI_DPIN( int &DSIndex, double Vforce/*, double SDO_Vforce*/ );
int		meas_HV_leak_SxL( int &DSIndex, double Vforce );
int		meas_HV_leak_CSAmp( int &DSIndex, double VforceCSM, double VforceCSP, double VforceCSO );

int		Delta_Leak_Test(int &DSIndex, CONTACT_TEST_TYPE type, CONTACT_PIN_DATA pre_struct[], CONTACT_PIN_DATA post_struct[]);

void	ConvertRascoTempString(char* input, double* returnResult, int size);// For RTTM
void	CPP_TT_LOGGING(int subtest_code, int overall_code, int ds_index); // CPP_TT_LOGGING(int subtest_code, int overall_code, int ds_index) See funtion for notes on operation.

void Read_Serial_TM (unsigned long int address);

//Datalogging Test Time per Block v2
void	CPP_TT_LOGGING_v2(int subtest_code, int overall_code, int ds_index, char *_testName);
char* ConvertTestLabeltoChar(LPCTSTR lpcStr);
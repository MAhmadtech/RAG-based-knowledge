void	RAIDE_names					( );
void	ms_groupset					( );
void	Mclksetup					(char * iddq_seq );
void	Setup_DSS					( );
void	Load_AWG					( );
void	Operator_Dialog_and_Pds_Init( );
void	DssTiming					( double mclk_freq, unsigned long dss_divider);

void load_serial( unsigned long int payload [], int size, int seq=1 );	// write to serial register
void serial_write( unsigned long int reg_address, unsigned long int payload [], int size, int seq=1 );	// write to serial register

int		Plot_Options_Init();
int		Plot_Options();
int		Plot_Options_Clear();

void	Clear_Alarms				();

void EE_Program( unsigned long int reg_address, unsigned long int payload [], int size, int seq=1 );
void EE_Block_Program( unsigned long int mode, unsigned long int payload [], int size, int seq=1 );
void EE_Erase( unsigned long int reg_address, int seq=1 );
void EE_Block_Erase( unsigned long int mode, int size, int seq=1 );
void Read_Serial( unsigned long int address , int size );
void read_serial_all( EE_TYPE type );
double round(double value);

void		checkerboard( int &ds_idx, unsigned long int even_data, unsigned long int odd_data );
void		EE_wc( int &ds_idx, unsigned long int data );
void		EE_verify( int &ds_idx, unsigned long int data, unsigned long int margin );
void		read_die_info( int &ds_idx );
void		read_probe_info( int &ds_idx );
unsigned long int	add_ham( unsigned long int data );
int			lot_letters_to_int( char letter[] );
unsigned long int	array_to_int( unsigned long int digital_output[32], int start, int end );
void		EE_verify_CI( int &ds_idx );
void		set_programming(  );

void	prog_clocks	(double, int, int, long);
void	Cpump_Timing(int &DSIndex);
void	Cpump_LoadLineRegulation(double vbb );
void	CpumpRegulationMeasurements(int &DSIndex);
void	Cpump_CP1ILimit(int &DSIndex);
void	Cpump_CPOK(int &DSIndex, int setup, int level, int cleanup, int read_reg );
void	cpump_clamp( int &DSIndex );

void	SlewMeas( int s1_dchan, short phase, short slew, double vbb_val);
void	SlewMeas_atmu( int s1_dchan, short phase, short slew, double vbb_val);
void	ToutpdMeas( int s1_dchan, short phase, double vbb_val );
void	ScanSetup( int scan_type);
void	prepareRESULTS_STR( int count, int num_sites, RESULTS_STR *pStr, ...  );

// BEMF procedures
void	SPI_setup( int bemf_tm_sel, int bemf_hyst_sel);
void	SPI_setup_BEMF_TM_only ( int bemf_tm_sel);
void	RAIDEplot( char* dataname1, char* dataname2, int awg_pts );
//void	RAIDEplot1( char* dataname1, char* dataname2, int awg_pts );
void	RAIDEplot1( char* dataname1, char* dataname2, int awg_pts, char* text, char* out );
void	VDS_RAIDE_plot( char* dataname1, char* dataname2, int awg_pts, const char* title );

// OCL SEL VDS Thresh procedures
void	OCL_VDS_Thresh(int output, char* title);

// M pattern testing
int		meas_OSC_max				( int &DSIndex, double osc_freq[] );
int		ComputeCycleLimits			( SINELIMITDATA data[] );
int		free_run_powerup			( int &DSIndex, double vbb, SINELIMITDATA data_limits[] );
int		find_zero_crossing			( char* dataname, double start_pt[] );
int		datalog_M_pattern_result	( int &DSIndex, double start_pt[], char* dataname, double site_pass_fail[], SINELIMITDATA data_lim[], int plotoption );

int		ziegler_binout				( int &DSIndex );
int		first_active_site			( void	);
int		FPGA_unit_ID				( void	);

// Mahalanobis Distance
int		calc_mahalanobis_dist		( int &DSIndex, double delta_Ibb[], double osc_freq[] );
void	initialize_mahal_data		( void	);

void	FTL_continuity				();

void    linear_fit                  (int n, double *x_ptr, double *y_ptr);
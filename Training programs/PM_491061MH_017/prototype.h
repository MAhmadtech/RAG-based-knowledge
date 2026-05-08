// Housekeeping / init
char	*Operator_Dialog_and_Pds_Init( void );
bool	checkForTDR( char *pDir, char *pSDOcorrection );
void	FTL_continuity( void );
int		FTL_and_EEPROM_setup( void );
int		contact_FT( int &DSIndex );
int		contact_Probe( int &DSIndex );
void	Datalog_TED( int &DSIndex );
BOOL	Get_Hardware_SN(bool first_check);
void	Measure_Diode( int &DSIndex );

void	Initialize_Hardware( void );
void	Setup_Clks( void );
void	Setup_Dpin( void );
void	RAIDE_names( void );
void	Plot_Options_Init( void );
void	Vecload( void );
void	Load_seq( void );
void	Load_AWG( void );

void	ms_groupset( void);

double	Tramp( double dV_V, double I_ma, double Cbypass_uF );

enum	serialAccess_e { ACCESS_READ, ACCESS_WRITE, ACCESS_QUEUER, ACCESS_QUEUEW, ACCESS_TESTMODE, ACCESS_NONE };
void	reportSerialAccess( serialAccess_e Rd_Wr, bool finalReport, bool initialize );

void	CreateVectorFailLog( DPIN_FAILSTR_EX pFailData[], int numfails, char *test_type, char *pin_name, char *device_num, int DPIN_board );
void	Test_Mode_Key();

int		shutdown( int site );

int		namesetl( namesetEntry_t *pNamesetEntries, int entryCnt, bool saveAndRestoreEntry = false );	// save and restore not implemented yet
void	Read_All_EEPROM( int &DSIndex, bool dlog, bool debug = false );
void	eepromQuickRead( int &DSIndex, bool dlog, bool debug = false );
unsigned long int Check_Data( int expect_even, int expect_odd, int site );

double Results(double first_site_result, 
			   RESULTS_STR multisite_results[]/*[NUM_SITES]*/, 
			   int num_results, 
			   double scale_value, 
			   double offline_result);

void Disable_QnA_WD();

void SPISpec2DigitalEdge( LPCTSTR strobePin,  LPCTSTR clockPin, LPCTSTR dataInPin, LPCTSTR dataOutPin, LPCTSTR label, LPCTSTR tsName, double tSckh, double tSckl, double tSdih, double tStld, double tStlg, double tSdis, double tSdov, double tSdoe, double tSdod );
void setSPITiming( LPCTSTR strobePin, LPCTSTR clockPin, LPCTSTR dataInPin, LPCTSTR dataOutPin, LPCTSTR label, LPCTSTR tsName, LPCTSTR tSckhName, LPCTSTR tScklName, LPCTSTR tSdihName, LPCTSTR tStldName, LPCTSTR tStlgName, LPCTSTR tSdisName, LPCTSTR tSdovName,
					LPCTSTR tSdoeName, LPCTSTR tSdodName );
int	 spare_spi_timing(int DSIndex, LPCTSTR TestLabel );

void ftlContact();

// Immediate window / Dbg_Function prototypes...
void help(void);
int r_tmap( int regNo );	// read testmode register/image map
int r_tm( int regNo );		// read testmode register directly
int r_cmap( int regNo );	// read customer register/image map
int r_cust( int regNo );	// read customer register directly
int w_tm( int regNo );		// write testmode register directly
int w_cust( int regNo );	// write customer register directly

void setSPIHalfSpeed();
void setSPIDefaultSpeed();

bool output_cap_calibration( );
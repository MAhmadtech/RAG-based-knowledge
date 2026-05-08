#include	"includes.h"
#include	"global_vars.h"

//////////////////////////////////////////////////////////////////////////////
// CPM_893031MB_034
//
// The following declaration registers the test program with the test TestMain
// DLL. The value passed into the declaration specifies the Program Flow
// structure for the application. Passing in a value of ProductDatasheetFlow
// will direct the TestMain DLL to use the flow in the project's datasheet
// file.

CPM_893031MB_034 theApp(ProductDatasheetFlow);

//{{AFX_ETS_PRODUCT_DATASHEET_VARIABLES
DECLARE_PDS_VARIABLE( PDS_INT, TestNmbr, "Test Number" );
DECLARE_PDS_VARIABLE( PDS_INT, SubTestNmbr, "Subtest Number" );
DECLARE_PDS_VARIABLE( PDS_CHAR, DLogDesc, "Datalog Description" );
DECLARE_PDS_VARIABLE( PDS_CHAR, TestType, "Test Type" );
DECLARE_PDS_VARIABLE( PDS_CHAR, Symbol, "Symbol" );
DECLARE_PDS_VARIABLE( PDS_CHAR, Units, "Units" );
DECLARE_PDS_VARIABLE( PDS_DOUBLE, PRB_n40_Lo, "PRB_n40_Lo" );
DECLARE_PDS_VARIABLE( PDS_DOUBLE, PRB_n40_Hi, "PRB_n40_Hi" );
DECLARE_PDS_VARIABLE( PDS_DOUBLE, PRB_25_Lo, "PRB_25_Lo" );
DECLARE_PDS_VARIABLE( PDS_DOUBLE, PRB_25_Hi, "PRB_25_Hi" );
DECLARE_PDS_VARIABLE( PDS_DOUBLE, FT_n40_Lo, "FT_n40_Lo" );
DECLARE_PDS_VARIABLE( PDS_DOUBLE, FT_n40_Hi, "FT_n40_Hi" );
DECLARE_PDS_VARIABLE( PDS_DOUBLE, CI_n40_Lo, "CI_n40_Lo" );
DECLARE_PDS_VARIABLE( PDS_DOUBLE, CI_n40_Hi, "CI_n40_Hi" );
DECLARE_PDS_VARIABLE( PDS_DOUBLE, FT_25_Lo, "FT_25_Lo" );
DECLARE_PDS_VARIABLE( PDS_DOUBLE, FT_25_Hi, "FT_25_Hi" );
DECLARE_PDS_VARIABLE( PDS_DOUBLE, CI_25_Lo, "CI_25_Lo" );
DECLARE_PDS_VARIABLE( PDS_DOUBLE, CI_25_Hi, "CI_25_Hi" );
DECLARE_PDS_VARIABLE( PDS_DOUBLE, FT_125_Lo, "FT_125_Lo" );
DECLARE_PDS_VARIABLE( PDS_DOUBLE, FT_125_Hi, "FT_125_Hi" );
DECLARE_PDS_VARIABLE( PDS_DOUBLE, CI_125_Lo, "CI_125_Lo" );
DECLARE_PDS_VARIABLE( PDS_DOUBLE, CI_125_Hi, "CI_125_Hi" );
DECLARE_PDS_VARIABLE( PDS_DOUBLE, Eng_150_Lo, "Eng_150_Lo" );
DECLARE_PDS_VARIABLE( PDS_DOUBLE, Eng_150_Hi, "Eng_150_Hi" );
DECLARE_PDS_VARIABLE( PDS_DOUBLE, DFormat, "Data Format" );
DECLARE_PDS_VARIABLE( PDS_CHAR, LoFBin, "Low Fail Bin" );
DECLARE_PDS_VARIABLE( PDS_CHAR, HiFBin, "High Fail Bin" );
//}}AFX_ETS_PRODUCT_DATASHEET_VARIABLES
//////////////////////////////////////////////////////////////////////////////
//																			//
//	The UserInit() function is called by the 'TestMain' module one time		//
//	near the beginning of test execution, after all Global variables and	//
//	Global Switches have been initialized.									//
//																			//
//////////////////////////////////////////////////////////////////////////////

/*Coach Add ODOMETER*/ 

char APP_SN[5];				
char DUT_SN[5];


BOOL CPM_893031MB_034::UserInit( void )
{

	//-------------------------------------------- Auto Insertion Counter -----------------------------------------
	objAIC.onUserInit(); 
	//-------------------------------------------- Auto Insertion Counter -----------------------------------------

//	int	verify;
	test_count = 0;
	
	alarmset( ALARM_ALL, TRUE );
	alarmset( ALARM_TEMPERATURE, OFF );

	RAIDE_names();					// Initialize RAIDE
	Operator_Dialog_and_Pds_Init();	// Ask the operator a bunch of questions

	// Reset the plot options
	Plot_Options_Init();

	mbits.Initialize(mbits_mode);

	i2cmode( I2C_130KHZ );
	atmu.ATMUInit();
	i2cmode( I2C_466KHZ );

	mclkset(DEFAULT_MASTER_CLOCK_FREQ);
	mclkmode(MCLK_CH0, MCLK_CLOCK, MCLK_CH0_DEFAULT_DIVIDER, 0.0);	// 100KHz
	mclkmode(MCLK_CH1, MCLK_CLOCK, MCLK_CH1_DEFAULT_DIVIDER, 0.0);	// 100KHz
	mclkmode(MCLK_CH2, MCLK_CLOCK, MCLK_CH2_DEFAULT_DIVIDER, 0.0);	// 100KHz
	mclkmode(MCLK_CH3, MCLK_CLOCK, MCLK_CH3_DEFAULT_DIVIDER, 0.0);	// 100KHz
	mclkmode(MCLK_CH4, MCLK_CLOCK, MCLK_CH4_DEFAULT_DIVIDER, 0.0);	// 100KHz
	mclkmode(MCLK_CH5, MCLK_CLOCK, MCLK_CH5_DEFAULT_DIVIDER, 0.0);	// 100KHz

	/************************************- Load Master Clock Sequences for MCLK_CH0 -***************************************/
		
	mclksequence(MCLK_CH0, "1 ON");							

	mbits.set( SCAN_VIH_PS0_c );

	mbits.get_eprom( DUT_TED, 1, 0 );
	/*Coach add ODOMETER*/ 
	//drv.Immediate_EEPROM_Reset(TRUE,TRUE,"NA","NA");
	
	//Retrieve serial number for MOABB
	std::string APPSBOARDSN;
	std::stringstream out;
	out << mbits.eeprom_get_SN(MB_EEPROM);
	APPSBOARDSN = out.str();
	string tmp = APPSBOARDSN;
	strcpy(APP_SN,tmp.c_str());
	
	//Retrieve serial number for DUT
	std::string DUTSBOARDSN;
	std::stringstream out1;
	out1 << mbits.eeprom_get_SN(DUT_S1_EEPROM);
	DUTSBOARDSN = out1.str();
	string tmp1 = DUTSBOARDSN;
	strcpy(DUT_SN,tmp1.c_str()); 



    

	int TMint;
	TMint = GetTestMainVariable( SECURITY_LVL );
	if( (TMint != 2) && (!mbits.Check_SiteV() ))
		return FALSE;

	//==========JMV Enable Cable Swap check ================

	if (!mbits.Check_SiteV())
		return FALSE;
	

	ms_groupset();					// Assign the groups
	//Mclksetup();
	bool		CreateTagSeqMode = true;
	int			on_line;
	char		buff[100];
	char		iddq_seq_string[6000] = { "1 ON" };//max size should be around 3000, padding it a bit...
		
	on_line = utilstat(NULL, 0);

	i2cmode( I2C_130KHZ );
	scan_rev = mbits.FPGAGetScanCardRev();
	i2cmode( I2C_466KHZ );

	// We're on a tester...	
	if( on_line )
	{
		if(scan_rev >= 'E')
		{
			scan_rev = 'E';
			sprintf(buff, SCAN_FILE);
			if(int junk = mbits.FPGAScanLoad(buff) != SUCCESS) 
			{
				sprintf(buff, "Error loading FPGA scan file, The program will now abort!");
				etsMessageBox(buff,MB_OK);
				return FALSE;
			}
			//mbits.FPGAScanCreateIddqTagAndSequence( char fname[30],	char tag[4],	int Dper,			int Mper,			int Sper,			int Schain,			int Meas,		int Settle,		int Vcount,		&iddq_seq_string[0]);
			//mbits.FPGAScanCreateIddqTagAndSequence( "iddq_tag",		IDDQ_TAG,		IDDQ_DIG_PERIOD,	IDDQ_ANA_PERIOD,	IDDQ_SHIFT_PERIOD,	IDDQ_FLOP_COUNT,	IDDQ_SAMPLES,	IDDQ_MEAS_DLY,	IDDQ_VEC_COUNT, &iddq_seq_string[0]);
			
			if (0)	//(CreateTagSeqMode )
				mbits.FPGAScanCreateIddqTagAndSequence( "iddq_tag", IDDQ_TAG, IDDQ_DIG_PERIOD, IDDQ_ANA_PERIOD, IDDQ_SHIFT_PERIOD, IDDQ_FLOP_COUNT, IDDQ_SAMPLES, IDDQ_MEAS_DLY, IDDQ_VEC_COUNT, &iddq_seq_string[0]);
			// Set up master clock and dividers and load sequences
			Mclksetup(&iddq_seq_string[0]);
		}
		else
		{
			etsprintf("Failed to load scan correctly, wrong scan card revision, exiting!\n");
			return FALSE;
		}
	}
	// ...or sitting in office
	else
	{
		if (CreateTagSeqMode )
			mbits.FPGAScanCreateIddqTagAndSequence( "iddq_tag", IDDQ_TAG, IDDQ_DIG_PERIOD, IDDQ_ANA_PERIOD, IDDQ_SHIFT_PERIOD, IDDQ_FLOP_COUNT, IDDQ_SAMPLES, IDDQ_MEAS_DLY, IDDQ_VEC_COUNT, &iddq_seq_string[0]);
		Mclksetup(&iddq_seq_string[0]);
	}
	SetOperatorInstruction( 1, instructions);
	SetOperatorInstruction( 2, " ");

	Setup_DSS();					// Level and Timeset
	Load_AWG();						// Load the mclkseqs and all the AWG arrays

	SetTestMainVariable(DLOG_UPDATE, 1);
	SetTestMainVariable(STOP_ON_FAIL, TRUE);


	SetUserSwitches( (UINT)-1, 0 );

	//dspmode( GP_VBB_SPU, DSP_SP100, SP100_ON );

	apu12connectbanks( GP_CONTACT1, FALSE, FALSE, FALSE );
	
	int	valid[]	= {1,1,1,1};
	msSetSites(NUM_SITES, valid );
	
//ET - Mandatory commands
	SetSerialNumber("1");                           //start serial at 1
	SetTestSwitches(0, AUTO_INC);                   //turns on auto increment
	SetTestSwitches(1, STOP_ON_FAIL);               //turns off stop on fail
	SetDlogSwitches(1,DLOGETS);                     //turns on ets datalogging
	SetDlogSwitches(1,DLOGSTDF);                    //turns on stdf datalogging
	SetTestMainVariable(DLOGD, TRUE);			    //turns on datalog to disk
	SetTestMainVariable(SUMD, TRUE);			    //turns on summary information
	SetTestMainVariable(HISTOD, TRUE);              //turns on stats and histo on summary info
	SetTestMainVariable(DATALOGSELECT, 0);			//defaults to'long' data output mode
	SetTestMainVariable(REALTIMEBIN, TRUE);         //enables real time bin display
	SetTestMainVariable(BIN_DISPLAY, BIN_INFO_OFF);	//sets sublot site yield info
	SetTestMainVariable(HIGHYIELD_WARNING, 98);     //sets high yield warning to 98%. depends on product yield
	SetTestMainVariable(LOWYIELD_WARNING, 95);      //sets high yield warning to 98%. depends on product yield
	SetTestMainVariable(PFORNO, DLOG_LONG);         //sets to datalogging to all tests
	
	//if (limits == PROBELIMITS) SetTestMainVariable(DLOG_UPDATE, 23);
	if (limits == FT_LIMITS) SetTestMainVariable(DLOG_UPDATE, 1);
	if (limits == CI_LIMITS) SetTestMainVariable(DLOG_UPDATE, 1);

	SetGlobalSwitchName( GP1, "Trim Pass");
	SetTestMainVariable( GP1, FALSE );

	SetGlobalSwitchName( GP2, "Serialize Parts" );
	SetTestMainVariable( GP2, FALSE );	

	SetGlobalSwitchName( GP3, "Characterization" );
	SetTestMainVariable( GP3, FALSE );	

	SetGlobalSwitchName( GP4, "Run Sims" );
	SetTestMainVariable( GP4, FALSE );	

	SetGlobalSwitchName( GP5, "Use Loop Delay (use GPI2)" );
	SetTestMainVariable( GP5, FALSE );	

	if (limits == FT_LIMITS &&  temperature == HOT_125) 
	{
		SetTestMainVariable(GP1, TRUE);
		SetTestMainVariable(GP4, TRUE);
	}


//ET - Mandatory commands	
	

//ET - correct ETS Summary error
char LotNumber_SublotNumber [50];
#pragma region /*Set the datalog Summary filename*/
	sprintf(LotNumber_SublotNumber, "%s_%s", GetTestMainVariable(LOT_NUMBER), GetTestMainVariable(SUBLOT_NUMBER));
	LogSetFileName(LotNumber_SublotNumber, TRUE);
#pragma endregion /*Set the datalog Summary filename*/


	//-------------------------------------------- Auto Insertion Counter -----------------------------------------
	objAIC.onUserInitEnd(GP10); // Replace GP# for the assigned switch
	//-------------------------------------------- Auto Insertion Counter -----------------------------------------


	return TRUE;							// Returning FALSE will abort Loading of Test program and exit Test Executive.
}

//////////////////////////////////////////////////////////////////////////////
//																			//
//	The UserExit() function is called by the 'TestMain' module one time		//
//	near the end of test execution, before the Global variables and			//
//	Global Switches are saved.												//
//																			//
//////////////////////////////////////////////////////////////////////////////
BOOL CPM_893031MB_034::UserExit( void )
{
	drv.Immediate_EEPROM_Close_File();
	
	drv.Close();

	return TRUE;
}

//////////////////////////////////////////////////////////////////////////////
//																			//
//	The OnTestInit() function is called before the display of the Test		//
//	Main Menu to reinitialize the DUT and/or reinitialize any program		//
//	variables that might need to be reset.	This function will be invoked	//
//	prior to calling the first function in the progflow structure.			//
//																			//
//////////////////////////////////////////////////////////////////////////////
BOOL CPM_893031MB_034::OnTestInit( void )
{
	//////////////////////////////////////////////////////////////////////////
	// Returning FALSE will abort Entry into the Test/Quit prompt, and
	// return to Main Menu
	//
	drv.Reset();
	mbits.set(I2C_OE_ON);
	
	if(GetUserSwitch( GP6 ))
		Plot_Options();
	else
		Plot_Options_Clear();

	mbits.Clear_All();

	mbits.get_eprom( DUT_TED, 1, 0 );		// 4? like below
	//mbits.get_eprom( "762433", 4, 0 );

	if(GetUserSwitch( GP2 ))
	{
		serialization = 1;
		serial_counter = 0;
	}
	else
		serialization = 0;

	//5950 stuff
	//if(location == PROBETEST)
	//	mbits.get_eprom_short("762615",1,0);
	//if(location == PACKAGETEST && package == LP_20)
	//	mbits.get_eprom_short("762610",1,0);
	//if(location == PACKAGETEST && package == EU_16)
	//	mbits.get_eprom_short("762618",4,0);

	// ATMU variables
	atmu_counter = 0;

	dspfreedata_all();
	freedata_all();
	
	//-------------------------------------------- Auto Insertion Counter -----------------------------------------
	// ”location” may vary from program to program e.g. “test_location”.
	int rtn = objAIC.onOnTestInit(location,  PROBETEST, GP10); // Replace GP# for the assigned switch
	if ( rtn == false )
		return rtn;
	else
	//-------------------------------------------- Auto Insertion Counter -----------------------------------------


	return TRUE;
}

//////////////////////////////////////////////////////////////////////////////
//																			//
//	The OnTestExit() function is called after the the selection of the		//
//	Quit button from the "Test", "Quit" Buttons Screen to reinitialize any	//
//	program variables or system resources that need to be "cleaned-up".		//
//	This function will be invoked regardless of the pass/fail status of		//
//	the DUT.																//
//																			//
//////////////////////////////////////////////////////////////////////////////
BOOL CPM_893031MB_034::OnTestExit( void )
{
	//-------------------------------------------- Auto Insertion Counter -----------------------------------------
	// ”location” may vary from program to program e.g. “test_location”.
	objAIC.onTestExit(location, PROBETEST, GP10); // Replace GP# for the assigned switch
	//-------------------------------------------- Auto Insertion Counter -----------------------------------------

	mbits.set(	I2C_OE_OFF,
				_MPU_GNDB_o);

	return TRUE;
}

//////////////////////////////////////////////////////////////////////////////
//																			//
//	The OnTestStartup() function is called before each test-run to			//
//	initialize any program variables or system resources that might need to //
//	be reset each time the test is run as opposed to only at the time of	//
//	program entry as in the OnTestInit() routine. This function will be		//
//	invoked prior to calling the first function in the progflow structure.	//
//																			//
//////////////////////////////////////////////////////////////////////////////
BOOL CPM_893031MB_034::OnTestStartup( void )
{
	//lwait(100 MSEC);
	 //-------------------------------------------- Auto Insertion Counter -----------------------------------------
	 // ”location” may vary from program to program e.g. “test_location”.
	objAIC.onOnTestStartup(location,PROBETEST,GP10); // Replace GP# for the assigned switch
	//-------------------------------------------- Auto Insertion Counter -----------------------------------------

	if(GetUserSwitch( GP2 ))		
		serial_counter++;

	if(GetUserSwitch( GP3 ))
		characterization=1;
	else
		characterization=0;

	i2cmode( I2C_466KHZ );

	/*if(location == PACKAGETEST)
		drv.Immediate_Add_EEPROM("2061", DutCard_SN_char, "OI", "DUT Card", MS_ALL );
	else 
		drv.Immediate_Add_EEPROM("2059", DutCard_SN_char, "OI", "Probe Card", MS_ALL );*/  //Coach add more for ET_32
	
	drv.StartTimer();
	
	dpsset( DPS_PS0, 3.3 );

	PostContinuity = FALSE;

	mclkset				( DEFAULT_MASTER_CLOCK_FREQ); 			// 20MHz				
	DssTiming			( DEFAULT_MASTER_CLOCK_FREQ, 
						  DEFAULT_DSS_DIVIDER);					// set up the TG's to 300kHz ???????

	mclkmode(MCLK_CH0, MCLK_CLOCK, MCLK_CH0_DEFAULT_DIVIDER, 0.0);	// 100KHz
	
	//initialize the mbits, to allow recovery if the test head power was shut off....
	//mbits.Initialize(mbits_mode)
	mbits.Clear_All();
	mbits.set( _MPU_GNDB_c );	//disconnect the MPU from site B, opening the short from Site A to Site B ground

	//Coach ADD ODOMETER
	int site;
	if (location == PACKAGETEST)
	FOR_EACH_SITE(site)
	{
		drv.Immediate_Add_EEPROM("850582",APP_SN,"F","APPSBOARD", site);
		if (package == LP_20)drv.Immediate_Add_EEPROM("TED-0002872",DUT_SN,"OI","DUT", site);
		if (package == ET_32)drv.Immediate_Add_EEPROM("TED-0002959",DUT_SN,"OI","DUT", site);
	}
	

	//int site;
	////////FOR_EACH_SITE(site)
	////////	{
	////////		drv.Immediate_Add_EEPROM("850582",APP_SN,"F","APPSBOARD", site);
	////////		if (package == LP_20 && location == PACKAGETEST) drv.Immediate_Add_EEPROM("TED0002061",DUT_SN,"OI","DUT", site);
	////////		else if (package == ET_32 && location == PACKAGETEST) drv.Immediate_Add_EEPROM("TED0002230",DUT_SN,"OI","DUT", site);
	////////		else drv.Immediate_Add_EEPROM("2059", DutCard_SN_char, "OI", "Probe Card", MS_ALL );	
	////////}

	//////////////////////////////////////////////////////////////////////////
	// Returning FALSE will abort Program flow execution and return to
	// Test/Quit prompt.
	//

	return TRUE;
}

//////////////////////////////////////////////////////////////////////////////
//																			//
//	The OnTestCompletion() function is called after each test-run to		//
//	re-initialize any program variables or system resources that might need //
//	to be reset after each test suite is run This function will be invoked	//
//	after to calling the last function in the progflow structure.			//
//																			//
//////////////////////////////////////////////////////////////////////////////
BOOL CPM_893031MB_034::OnTestCompletion( void )
{
	unsigned long delay;

	tmuxstart	( 1, 2.0, TMU_POS );		//park on unused channel
	tmuxstop	( 1, 2.0, TMU_POS, 100 );	//park on unused channel
	tmuset		( TMU_OFF, 0, TMU_POS, 0, TMU_1US, 200 );

	cbita_open( 0xffff );
	cbitb_open( 0xffff );
	cbitc_open( 0xffff );
	cbitd_open( 0xffff );
	mbits.Clear_All();

	
	/////////////////////////////////////////////////////////////////////////		
	//										  ____D3_FG		
	//										 | ___D2_OUTC	
	//										 || __D1_SPD			
	//					 					 ||| _D0_OUTB				
	//					 					 ||||
	dssforce	( DRV0_15,   "---- ---- ---- ----" );		
	dssforce	( DRV16_31,  "---- ---- ---- ----" );		

	tgtiming(DSS_RCV, TGRCV0_3, TG_OFF, NULL);
	tgtiming(DSS_RCV, TGRCV4_7, TG_OFF, NULL);
	tgtiming(DSS_RCV, TGRCV8_11, TG_OFF, NULL);
	tgtiming(DSS_RCV, TGRCV12_15, TG_OFF, NULL);
	tgtiming(DSS_RCV, TGRCV16_19, TG_OFF, NULL);
	tgtiming(DSS_RCV, TGRCV20_23, TG_OFF, NULL);
	tgtiming(DSS_RCV, TGRCV24_27, TG_OFF, NULL);
	tgtiming(DSS_RCV, TGRCV28_31, TG_OFF, NULL);

	drv.Bin();

	// When choosing to measure repeatability by looping in socket
	// wait to cool down part
	if( GetUserSwitch(GP5) )///if looping 
	{
		///etsprintf("%ld loops to complete\n", loopsToGo);

		delay = GetTestMainVariable(GPI2);
		///etsprintf("Waiting %ld sec to cool down part\n", delay);
		lwait(delay SEC);
	}

//	lwait( 3000 MS );	//loop test only, comment this out once done

	return TRUE;
}

//////////////////////////////////////////////////////////////////////////////
//																			//
//	The OnLogData() function is called During a call to the LogData(),		//
//	msLogData() and msLogDataAll() functions.								//
//																			//
//////////////////////////////////////////////////////////////////////////////
BOOL CPM_893031MB_034::OnLogData( void )
{
	int PassFail;

	UTILSTAT_STR		 testerInfo;
	online=utilstat(&testerInfo,sizeof(UTILSTAT_STR));

	if ((PassFail = GetTestMainVariable(PASSFAIL)) == 2)
	{
		int			alarm_status,
					alarm_stat_bool,
					alarm_pin_num	= 99,
					alarm_boardID,
					alarm_mode		=	0,		// Don't clear the alarm
					alarm_str_size	=	8,
					idx;
		ALARM_STR	alarms[8];
	
		char		alarm_message[250],
					alarm_message2[250];

		// Check the number of alarms present - this code will handle up to alarm_str_size alarms
		alarm_status = alarmstat(alarm_mode, alarms, alarm_str_size);
    
		// Get each alarm and print it to the screen
		for(idx=0; idx<alarm_status; idx++) 
		{
			// Determine why the resource alarmed...
			if (alarm_stat_bool = alarms[idx].alarm & ALARM_OSCDETECT)
				sprintf(alarm_message, "OSC Detect Alarm ");
			else if (alarm_stat_bool = alarms[idx].alarm & ALARM_KELVINLO)
				sprintf(alarm_message, "Low Kelvin Alarm ");
			else if (alarm_stat_bool = alarms[idx].alarm & ALARM_KELVINHI)
				sprintf(alarm_message, "High Kelvin Alarm ");
			else if (alarm_stat_bool = alarms[idx].alarm & ALARM_HARDILO)
				sprintf(alarm_message, "Hard Current Low Alarm ");
			else if (alarm_stat_bool = alarms[idx].alarm & ALARM_HARDIHI)
				sprintf(alarm_message, "Hard Current High Alarm ");
			else if (alarm_stat_bool = alarms[idx].alarm & ALARM_CLAMPLO)
				sprintf(alarm_message, "Low Clamp Alarm ");
			else if (alarm_stat_bool = alarms[idx].alarm & ALARM_CLAMPHI)
				sprintf(alarm_message, "High Clamp Alarm ");
			else if (alarm_stat_bool = alarms[idx].alarm & ALARM_SOALO)
				sprintf(alarm_message, "Safe Operating Area Low Alarm ");
			else if (alarm_stat_bool = alarms[idx].alarm & ALARM_SOAHI)
				sprintf(alarm_message, "Safe Operating Area High Alarm ");
			else if (alarm_stat_bool = alarms[idx].alarm & ALARM_FATALERRBIT)
				sprintf(alarm_message, "Fatal Error Alarm ");
			else if (alarm_stat_bool = alarms[idx].alarm & ALARM_MCUTIMEOUT)
				sprintf(alarm_message, "MCU Timeout Alarm ");
			else if (alarm_stat_bool = alarms[idx].alarm & ALARM_PINMISSING)
				sprintf(alarm_message, "Pin Missing Alarm ");
			else if (alarm_stat_bool = alarms[idx].alarm & ALARM_TIMEBASEUNLOCKED)
				sprintf(alarm_message, "Time Base Unlocked ");
			else if (alarm_stat_bool = alarms[idx].alarm & ALARM_HEATSINKTEMP)
				sprintf(alarm_message, "Heat Sink Temperature Alarm ");
			else if (alarm_stat_bool = alarms[idx].alarm & ALARM_AMBIENTTEMP)
				sprintf(alarm_message, "Ambient Temperature Alarm ");
			else if (alarm_stat_bool = alarms[idx].alarm & ALARM_CAPDROOP)
				sprintf(alarm_message, "Cap Droop Alarm ");
			else if (alarm_stat_bool = alarms[idx].alarm & ALARM_OVERRANGELO)
				sprintf(alarm_message, "Low Over Range Alarm ");
			else if (alarm_stat_bool = alarms[idx].alarm & ALARM_OVERRANGEHI)
				sprintf(alarm_message, "High Over Range Alarm ");
			else if (alarm_stat_bool = alarms[idx].alarm & ALARM_VOUTERR)
				sprintf(alarm_message, "High Over Range Alarm ");
			else if (alarm_stat_bool = alarms[idx].alarm & ALARM_RCVMIDBAND)		// No idea what this is
				sprintf(alarm_message, "RCVMIDBAND Alarm ");
			else if (alarm_stat_bool = alarms[idx].alarm & ALARM_RCVBADSTATE)		// No idea what this is
				sprintf(alarm_message, "RCVBADSTATE Alarm ");
			else if (alarm_stat_bool = alarms[idx].alarm & ALARM_OVERVOLTAGE)
				sprintf(alarm_message, "Over Voltage Alarm ");
			else if (alarm_stat_bool = alarms[idx].alarm & ALARM_OVIPLUS)
				sprintf(alarm_message, "Over Current Plus Alarm ");
			else if (alarm_stat_bool = alarms[idx].alarm & ALARM_OVINEG)
				sprintf(alarm_message, "Over Current Neg Alarm ");
			else if (alarm_stat_bool = alarms[idx].alarm & ALARM_INTERLOCKBIT)
				sprintf(alarm_message, "Interlock Alarm ");

			// Determine which board alarmed...
			alarm_boardID=alarms[idx].boardID;
			switch (alarm_boardID)
			{
				case 160:
					strcat(alarm_message, "on Resource: SPU ");
					break;
				case 149:
					strcat(alarm_message, "on Resource: APU ");
					break;
				case 210:
					strcat(alarm_message, "on Resource: APU-12 ");
					break;
				case 125:
					strcat(alarm_message, "on Resource: QMS ");
					break;
				case 150:
					strcat(alarm_message, "on Resource: MPU ");
					break;
				case -1:
					strcat(alarm_message, "on Resource: Utility Error - ");
					break;
				default:
					sprintf(alarm_message2, "on Resource: UNKNOWN (%d)", alarm_boardID);
					strcat(alarm_message, alarm_message2);
					break;
			}

			// This is the pin number
			alarm_pin_num=alarms[idx].num;
			sprintf(alarm_message2, "%d", alarm_pin_num);
			strcat(alarm_message, alarm_message2);

			sprintf(alarm_message2, " T%d.%d\n", GetTestMainVariable( TEST_NUMBER ), GetTestMainVariable( SUBTEST_NUMBER ) );
			strcat(alarm_message, alarm_message2);

//			GetTestMainVariable( TEST_NUMBER )
//			GetTestMainVariable( SUBTEST_NUMBER )
			
			// Now dump the message to the screen
			etsSetTextColor(RGB(255, 0, 0));
			etsprintf("%s", alarm_message);
			etsSetTextColor(RGB(255, 255, 255));
			PostAlarm("ALARM");
		}
		
		//////////////////////////////////////////////////////////////////////
		// An alarm condition is present.  To determine what alarm(s) are
		// present, break on this line of code in the debugger, switch
		// to Raide and call alarmstat(0);
		//
		PostAlarm("ALARM");
	}
	else if (PassFail)
		PostAlarm("FAIL");
	else
		PostAlarm("    ");

	return TRUE;
}

//////////////////////////////////////////////////////////////////////////////
//																			//
//	The OnFailSite() function is called During a call to the msFailSite()	//
//	to enable the user to turn off and invalidate a particular site			//
//																			//
//////////////////////////////////////////////////////////////////////////////
BOOL CPM_893031MB_034::OnFailSite(int site )
{

	qmsset		( QMS_A_map[site], QMS_OFF, QMS_10KHZ );
	qmspedestal	( QMS_A_map[site], QMS_PED_OFF, 0.0, QMS_0p9X );
	qmsadcmode	( QMS_A_map[site], QMS_ADC_OFF );
	qmsset		( QMS_B_map[site], QMS_OFF, QMS_10KHZ );
	qmspedestal	( QMS_B_map[site], QMS_PED_OFF, 0.0, QMS_0p9X );
	qmsadcmode	( QMS_B_map[site], QMS_ADC_OFF );

	mpuset		(MPU_map[site], MPU_OFF, MPU_10V_4A, 0.0, 2, -0.1 );
	mpuadcmode	(MPU_map[site], MPU_OFF, 1 );							


	apu12set	( OUTA_APU_map[site], APU12_OFF, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	apu12set	( OUTB_APU_map[site], APU12_OFF, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	apu12set	( OUTC_APU_map[site], APU12_OFF, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	apu12set	( FG_APU_map[site], APU12_OFF, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	apu12set	( PWM_APU_map[site], APU12_OFF, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	apu12set	( VBB1_APU_map[site], APU12_OFF, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	apu12set	( VBB2_APU_map[site], APU12_OFF, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	apu12set	( CTAP_APU_map[site], APU12_OFF, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	apu12set	( VCP_APU_map[site], APU12_OFF, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	apu12set	( LSS_APU_map[site], APU12_OFF, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	apu12set	( FF1_APU_map[site], APU12_OFF, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	apu12set	( FF2_APU_map[site], APU12_OFF, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	apu12set	( CP1_APU_map[site], APU12_OFF, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	apu12set	( PULLUP_APU_map[site], APU12_OFF, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );

	apu12adcmode( OUTA_APU_map[site], APU12_ADC_OFF, 1 );
	apu12adcmode( OUTB_APU_map[site], APU12_ADC_OFF, 1 );
	apu12adcmode( OUTC_APU_map[site], APU12_ADC_OFF, 1 );
	apu12adcmode( FG_APU_map[site], APU12_ADC_OFF, 1 );
	apu12adcmode( PWM_APU_map[site], APU12_ADC_OFF, 1 );
	apu12adcmode( VBB1_APU_map[site], APU12_ADC_OFF, 1 );
	apu12adcmode( VBB2_APU_map[site], APU12_ADC_OFF, 1 );
	apu12adcmode( CTAP_APU_map[site], APU12_ADC_OFF, 1 );
	apu12adcmode( VCP_APU_map[site], APU12_ADC_OFF, 1 );

	apu12setwhereat( OUTA_APU_map[site], -1, -1, 0.0, APU12_BELOW_THRESH, -1, -1, 0.0, APU12_BELOW_THRESH );
	apu12setwhereat( OUTB_APU_map[site], -1, -1, 0.0, APU12_BELOW_THRESH, -1, -1, 0.0, APU12_BELOW_THRESH );
	apu12setwhereat( OUTC_APU_map[site], -1, -1, 0.0, APU12_BELOW_THRESH, -1, -1, 0.0, APU12_BELOW_THRESH );
	apu12setwhereat( FG_APU_map[site], -1, -1, 0.0, APU12_BELOW_THRESH, -1, -1, 0.0, APU12_BELOW_THRESH );
	apu12setwhereat( PWM_APU_map[site], -1, -1, 0.0, APU12_BELOW_THRESH, -1, -1, 0.0, APU12_BELOW_THRESH );
	apu12setwhereat( VBB1_APU_map[site], -1, -1, 0.0, APU12_BELOW_THRESH, -1, -1, 0.0, APU12_BELOW_THRESH );
	apu12setwhereat( VBB2_APU_map[site], -1, -1, 0.0, APU12_BELOW_THRESH, -1, -1, 0.0, APU12_BELOW_THRESH );
	apu12setwhereat( CTAP_APU_map[site], -1, -1, 0.0, APU12_BELOW_THRESH, -1, -1, 0.0, APU12_BELOW_THRESH );
	apu12setwhereat( VCP_APU_map[site], -1, -1, 0.0, APU12_BELOW_THRESH, -1, -1, 0.0, APU12_BELOW_THRESH );

	if( vbbmpu )
	{
		apu12set( CTAP_APU_map[site], APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
		sp100set( SPU_A_map[site], SP_OFF, 0.0, SP_30V, SP_100MA );
		sp100set( SPU_B_map[site], SP_FV, 0.0, SP_30V, SP_100MA );
		lwait( 1 MS );
		sp100set( SPU_B_map[site], SP_OFF, 0.0, SP_30V, SP_100MA );
	}
	else
	{
		sp100set( SPU_A_map[site], SP_OFF, 0.0, SP_30V, SP_100MA );
		sp100set( SPU_B_map[site], SP_OFF, 0.0, SP_30V, SP_100MA );

		apu12setcapload( VBB1_APU_map[site], APU12_FV, 0.0, APU12_30V, APU12_100MA, 4, APU12_PIN_TO_VI );
		apu12setcapload( VBB2_APU_map[site], APU12_FV, 0.0, APU12_30V, APU12_100MA, 4, APU12_PIN_TO_VI );
		lwait( 1 MS );
		apu12set( VBB1_APU_map[site], APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
		apu12set( VBB2_APU_map[site], APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

	}

	apu12adcmode( VBB1_APU_map[site], APU12_ADC_OFF, 1 );
	apu12setwhereat( VBB1_APU_map[site], -1, -1, 0.0, APU12_BELOW_THRESH, -1, -1, 0.0, APU12_BELOW_THRESH );
	apu12adcmode( VBB2_APU_map[site], APU12_ADC_OFF, 1 );
	apu12setwhereat( VBB2_APU_map[site], -1, -1, 0.0, APU12_BELOW_THRESH, -1, -1, 0.0, APU12_BELOW_THRESH );
	


	sp100adcmode( SPU_A_map[site],  SP_MV_OFF, SP_MI_OFF, 1 );
	sp100clamp( SPU_A_map[site], SP_NOCLAMP, SP_NOCLAMP, SP_NOCLAMP, SP_NOCLAMP );
	sp100filter( SPU_A_map[site], SP_VFILTER_19KHZ, SP_IFILTER_19KHZ, SP_ACFILTER_1KHZ_OFF );
	sp100adcmode( SPU_B_map[site],  SP_MV_OFF, SP_MI_OFF, 1 );
	sp100clamp( SPU_B_map[site], SP_NOCLAMP, SP_NOCLAMP, SP_NOCLAMP, SP_NOCLAMP );
	sp100filter( SPU_B_map[site], SP_VFILTER_19KHZ, SP_IFILTER_19KHZ, SP_ACFILTER_1KHZ_OFF );

	return TRUE;
}

//////////////////////////////////////////////////////////////////////////////
//																			//
//	The OnSot() function is called while waiting for a valid SOT			//
//	signal either from the Operator Box, Handler, or user interface.		//
//	SotValue containes the SOT event.										//
//																			//
//	-2	=	Handler signaled SOT											//
//	-1	=	Operator Box SOT switch Pressed									//
//	'T' =	Key Board 'T'/ or Test Button Pressed							//
//	'Q' =	Key Board 'Q'/ or Quit Button Pressed							//
//	F1_KEY - F5_KEY	= special Test Key/Button Pressed						//
//	F6_KEY - F10_KEY = Datalog Mode/Binning Summary State					//
//						Change requested									//
//																			//
//	The SotValue is the virtual key code of the key							//
//	hit on the keyboard (NOT ASCII CODE). When trapping specific			//
//	key hits, use the windows defines for the virtual key codes. These		//
//	defines are: (alpha codes A thru Z)	VK_A, VK_B, ..., VK_Z				//
//				(numeric codes 0 thru 9) VK_0, VK_1, ..., VK_9				//
//				(function key codes F1 - F12) F1_KEY, F2_KEY, ..., F12_KEY	//
//																			//
//	Upon return from this function, the TestMain Framework will take action //
//	on the SotValue.														//
//																			//
//////////////////////////////////////////////////////////////////////////////
int CPM_893031MB_034::OnSot(int SotValue)
{
	SotValue =  drv.GetSot(SotValue);

	return(SotValue);
}

//////////////////////////////////////////////////////////////////////////////
//																			//
//	The OnUtilError function is called in response to an ETS Utility		//
//	error. The ETS Utility Error Number is passed in to the user so			//
//	certain errors can be trapped.											//
//																			//
//	Returning TRUE will pass the error into the ETS Message Handler			//
//	program, and returning FALSE will direct the Message Handler to ignore	//
//	the error.																//
//																			//
//////////////////////////////////////////////////////////////////////////////
BOOL CPM_893031MB_034::OnUtilError(int errnum)
{
	return TRUE;
}

//////////////////////////////////////////////////////////////////////////////
//																			//
//	This function will automatically be called each time the interlock is	//
//	check by the Test Executive. The interlock is checked before each DUT	//
//	tested, before the call to the user's OnTestStartup() routine. The		//
//	intlocks parameter passed in is a bitmapped value containing the state	//
//	of all interlocks in the ETS Test head.									//
//																			//
//	Returning TRUE will pass the interlock check. Returing FALSE will fail	//
//	the interlock check. If the intlocks variable is non-zero the return	//
//	value has no effect. If the interlock check fails, the DUT will not be	//
//	tested.																	//
//																			//
//////////////////////////////////////////////////////////////////////////////
BOOL CPM_893031MB_034::OnInterlock(ULONG intlocks)
{
	return TRUE;
}

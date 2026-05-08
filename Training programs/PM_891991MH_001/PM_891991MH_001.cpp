#include	"includes.h"
#include	"global_vars.h"


//////////////////////////////////////////////////////////////////////////////
// CPM_891991MH_001
//
// The following declaration registers the test program with the test TestMain
// DLL. The value passed into the declaration specifies the Program Flow
// structure for the application. Passing in a value of ProductDatasheetFlow
// will direct the TestMain DLL to use the flow in the project's datasheet
// file.

CPM_891991MH_001 theApp(ProductDatasheetFlow);

//{{AFX_ETS_PRODUCT_DATASHEET_VARIABLES
DECLARE_PDS_VARIABLE( PDS_INT, TestNmbr, "Test Number" );
DECLARE_PDS_VARIABLE( PDS_INT, SubTestNmbr, "Subtest Number" );
DECLARE_PDS_VARIABLE( PDS_CHAR, DLogDesc, "Datalog Description" );
DECLARE_PDS_VARIABLE( PDS_CHAR, TestCacheMap, "TestCacheMap" );
DECLARE_PDS_VARIABLE( PDS_CHAR, Basis, "Basis" );
DECLARE_PDS_VARIABLE( PDS_DOUBLE, Room_Probe_LoLim, "Rm_Prb_LL" );
DECLARE_PDS_VARIABLE( PDS_DOUBLE, Room_Probe_HiLim, "Rm_Prb_UL" );
DECLARE_PDS_VARIABLE( PDS_DOUBLE, Cold_Probe_LoLim, "Cold_Prb_LL" );
DECLARE_PDS_VARIABLE( PDS_DOUBLE, Cold_Probe_HiLim, "Cold_Prb_UL" );
DECLARE_PDS_VARIABLE( PDS_DOUBLE, Room_FT_LoLim, "Rm_FT_LL" );
DECLARE_PDS_VARIABLE( PDS_DOUBLE, Room_FT_HiLim, "Rm_FT_UL" );
DECLARE_PDS_VARIABLE( PDS_DOUBLE, Room_CI_LoLim, "Rm_CI_LL" );
DECLARE_PDS_VARIABLE( PDS_DOUBLE, Room_CI_HiLim, "Rm_CI_UL" );
DECLARE_PDS_VARIABLE( PDS_DOUBLE, Hot_FT_LoLim, "Hot_FT_LL" );
DECLARE_PDS_VARIABLE( PDS_DOUBLE, Hot_FT_HiLim, "Hot_FT_UL" );
DECLARE_PDS_VARIABLE( PDS_DOUBLE, Hot_CI_LoLim, "Hot_CI_LL" );
DECLARE_PDS_VARIABLE( PDS_DOUBLE, Hot_CI_HiLim, "Hot_CI_UL" );
DECLARE_PDS_VARIABLE( PDS_DOUBLE, Cold_FT_LoLim, "Cld_FT_LL" );
DECLARE_PDS_VARIABLE( PDS_DOUBLE, Cold_FT_HiLim, "Cld_FT_UL" );
DECLARE_PDS_VARIABLE( PDS_DOUBLE, Cold_CI_LoLim, "Cld_CI_LL" );
DECLARE_PDS_VARIABLE( PDS_DOUBLE, Cold_CI_HiLim, "Cld_CI_UL" );
DECLARE_PDS_VARIABLE( PDS_DOUBLE, DFormat, "Data Format" );
DECLARE_PDS_VARIABLE( PDS_CHAR, Units, "Units" );
DECLARE_PDS_VARIABLE( PDS_CHAR, LoFBin, "Low Fail Bin" );
DECLARE_PDS_VARIABLE( PDS_CHAR, HiFBin, "High Fail Bin" );
DECLARE_PDS_VARIABLE( PDS_CHAR, Comment, "Comment" );
//}}AFX_ETS_PRODUCT_DATASHEET_VARIABLES
/****************************************************************************
*																			*
*							Main-support functions							*
*																			*
*****************************************************************************/


//////////////////////////////////////////////////////////////////////////////
//																			//
//	The UserInit() function is called by the 'TestMain' module one time		//
//	near the beginning of test execution, after all Global variables and	//
//	Global Switches have been initialized.									//
//																			//
//////////////////////////////////////////////////////////////////////////////
BOOL CPM_891991MH_001::UserInit( void )
{
	
	
	UTILSTAT_STR	testerInfo;
	Online = utilstat( &testerInfo, sizeof(UTILSTAT_STR) );

//-------------------------------------------- Auto Insertion Counter -----------------------------------------
    objAIC.onUserInit(); 
//-------------------------------------------- Auto Insertion Counter -----------------------------------------

	char buffer[20], message[1000];
	int i, code;


	alarmset( ALARM_ALL, TRUE );
	
	Operator_Dialog_and_Pds_Init();	// Ask the operator a bunch of questions

	RAIDE_names();					// Initialize RAIDE

	Plot_Options_Init();			// Reset the plots

	Vecload();						// Load the vector file
	Setup_Dpin();					// Level and Timeset for DPins

	ms_groupset();					// Assign the groups

	Load_seq();
	Load_AWG();						// Load the mclkseqs and all the AWG arrays

	Initialize_Hardware();			// Clear GPR mux...

	SetTestMainVariable(DLOG_UPDATE, 1);
	
	int on, off;
	// Turn off ask for serial number+
	// Turn off test timing
	// Turn off debug mode alarms
	// Send alarms to alarm bin
	off = ASK_FOR_SERIAL | TEST_TIMING | ALARM_DEBUG_MODE | ALARMS_TO_FAILBIN;
	// Auto Increment the Serial Number
	// Default on Stop-On-Fail
	// Default on pass-fail output

	on = AUTO_INC | STOP_ON_FAIL | PASSFAILSWITCH;

	//SetTestSwitches(off, on);
	SetTestMainVariable(PFORNO,DLOG_NONE);
	//SetDlogSwitches( DLOGETS | SUMD, DLOGD | DLOGSTDF );
	
	 //Hardcoded Settings
		SetSerialNumber("1");                            //start serial at 1
        SetTestSwitches(0, AUTO_INC);                    //turns on auto increment
        SetTestSwitches(0, STOP_ON_FAIL);                //turns on stop on fail
        SetDlogSwitches(1,DLOGSTDF);                     //turns on stdf datalogging
        SetTestMainVariable(REALTIMEBIN, TRUE);          //enables real time bin display
        SetTestMainVariable(BIN_DISPLAY, 3);             //sets sublot site yield info
        SetTestMainVariable(HIGHYIELD_WARNING, 98);      //sets high yield warning to 98%. depends on product yield
        SetTestMainVariable(LOWYIELD_WARNING, 95);       //sets high yield warning to 98%. depends on product yield
        SetTestMainVariable(SUM_LOG_COUNT,0);            //write only to summary after datalog file is closed
        //SetTestMainVariable(PFORNO, DLOG_NONE);          //turns off datalog to screen
		SetTestMainVariable(PFORNO, DLOG_LONG);          //turns off datalog to screen
        SetTestMainVariable(DLOGD, 1);                   //turns off eagle log files
        SetTestMainVariable(DATALOGSELECT, 0);           // DATALOG_SELECT=0 - Set datalogging to all tests
		SetTestMainVariable(AUTOPRINT_MODE,AP_BINTEST_FAILURES);

		SetTestMainVariable(DLOG_UPDATE, 1);

	SetSerialNumber ( "1" );

	for( i = 0; i<NUM_SITES; i++ )
	{
		// Set the DUT serial number to 1
		sprintf( buffer, "%d", i+1 );
		msSetSerialNumber( i, buffer );
	}

	dspmode( SPU0_MTX_VBRG_UP1_CA_GP, DSP_SP100, SP100_OFF );
	dspmode( SPU1_UP2_CB_GP, DSP_SP100, SP100_OFF );
	dspmode( SPU2_MTX_VREG_UP3_CC_GP, DSP_SP100, SP100_OFF );
	dspmode( SPU3_UP4_VBB_S1_GP, DSP_SP100, SP100_OFF );

LPCTSTR	LotNumber_lpctstr; //edwin
		int		format_error, format_check;
		char	Fab[] = "~", 
				Test[] = "~", 
				split1[] = "~", 
				split2[] = "~",
				remain[] = "~~~~~~~~~~~~~~~~~~~~~~~~~";

		char	*Fab_ptr = Fab, 
				*Test_ptr = Test, 
				*split1_ptr = split1, 
				*split2_ptr = split2,
				*remain_ptr = remain;

		unsigned long int	LotNumber;



	
	LotNumber_lpctstr = GetTestMainVariable( LOT_NUMBER );
			format_error = sscanf( LotNumber_lpctstr, "%d %c %c %c %c %s", &LotNumber, Fab_ptr, Test_ptr, split1_ptr, split2_ptr, remain );
			if( limits == CI_LIMITS )
				format_check = format_error - 6;	//format is <Lot><Assembly><Test><Split><Split><Qx> for 6 elements
			else
				format_check = format_error - 5;	//format is <Lot><Assembly><Test><Split><Split> for 5 elements
			
format_check = 0;

			if( format_check != 0 )
			{
				sprintf( message, "The Lot Number is not in the correct format \n Please reload the program and check the lot number \n If this error persists \n Contact your supervisor and the MPE assigned to this project"  );
				etsMessageBox( message, MB_OK );
				return FALSE;
			}

#if defined DATACACHE_ENABLED

	static char	dlot_name[36], sublot_name[36];
	char *Description[] = {"Lot name", "Sublot name" };
	char* Strings[] = {dlot_name, sublot_name}; 

std::string Dev = drv.Get_Entry("ALG_DEVICE");
if (Dev == "") //skip these lines of code whenever APL is run -gsy
{
	if( (temperature == HOT && limits == FT_LIMITS) || (limits == FT_LIMITS && temperature == ROOM) || (temperature == COLD) )
	{
		int retValue = PopupStringDialog("Please enter the lot and sublot name", Description, Strings, sizeof(Strings)/sizeof(char *), "The lot name must have the format 1234567xxxx to use DataCache" );
		LPCTSTR dlot_name = GetTestMainVariable(LOT_NUMBER);
		LPCTSTR sublot_name = GetTestMainVariable(SUBLOT_NUMBER);
		SetLotNumber( dlot_name );
		SetSublotNumber( sublot_name );
	}
}
	if( location == PACKAGETEST && temperature == HOT && limits == FT_LIMITS )
		SetTestMainVariable(GP7,TRUE);
	else
		SetTestMainVariable(GP7,FALSE);

	if( location == PACKAGETEST && temperature == HOT && limits == FT_LIMITS )	//run at CI too for customer returns //remove as instructed
	{
		//Set the PROT_CODE field of the STDF to the letter C
		//this tells the ignition system to collect the datalogs marked in the TestCacheMap field of the PDS
		STDF_MIR MyMIR;
		LogMIR(STDF_CLEAR, &MyMIR);
		MyMIR.prot_cod = 'C';
		LogMIR(STDF_SET, & MyMIR, MIR_PROT_COD);
	}
	else if ( (temperature == ROOM) || (temperature == COLD) )	//run at Cold FT and CI
	{
		tdc.SetCacheLotNumber( GetTestMainVariable( LOT_NUMBER ));
		code = tdc.GetDBStatusCode();
		if( code != 0 )
		{
			sprintf( message, "The TestDataCache DB did not load correctly \n Please reload the program and check the lot number \n If this error persists \n Contact your supervisor and the MPE assigned to this project \n Code=%d", tdc.GetDBStatusCode()  );

			etsMessageBox( message, MB_OK );

			if ( Online )
				return FALSE; //if Offline this will proceed
			else
				return TRUE; //Offline debug
		  }
	}
  #endif

	/*if( location == PACKAGETEST && temperature == HOT && limits == FT_LIMITS )	// add for blind build
	{
	SetTestMainVariable ( GP8, 1 );
	SetTestMainVariable ( GP4, 1 );
	}


	else
	{
	SetTestMainVariable ( GP8, 0 );
	SetTestMainVariable ( GP4, 0 );
	}*/

	qmsinit(-1);
	//Online = utilstat( &testerInfo, sizeof(UTILSTAT_STR) ); //transferred to start portion of UserInit

	PhasePropDelaySPUCal();
	drv.Immediate_EEPROM_Read ("0003967", "PIB") ;//Hardware_ID_Return_SN( PIB_ID, O) ;


//-------------------------------------------- Auto Insertion Counter -----------------------------------------
    objAIC.onUserInitEnd(GP10); // Replace GP# for the assigned switch
//-------------------------------------------- Auto Insertion Counter -----------------------------------------

	return TRUE;
}


//////////////////////////////////////////////////////////////////////////////
//																			//
//	The UserExit() function is called by the 'TestMain' module one time		//
//	near the end of test execution, before the Global variables and			//
//	Global Switches are saved.												//
//																			//
//////////////////////////////////////////////////////////////////////////////
BOOL CPM_891991MH_001::UserExit( void )
{

	drv.Immediate_EEPROM_Close_File();
	//////////////////////////////////////////////////////
	// Handler Driver required function call
	//////////////////////////////////////////////////////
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
BOOL CPM_891991MH_001::OnTestInit( void )
{
	//////////////////////////////////////////////////////////////////////////
	// Returning FALSE will abort Entry into the Test/Quit prompt, and
	// return to Main Menu
	//

	drv.Reset();

	if(GetUserSwitch( GP6 ))
		Plot_Options();
	else
		Plot_Options_Cleared();


//-------------------------------------------- Auto Insertion Counter -----------------------------------------
    // ”location” may vary from program to program e.g. “test_location”.
    int rtn = objAIC.onOnTestInit(location,  PACKAGETEST, GP10 ); // Replace GP# for the assigned switch
    if (!Online) rtn = true; // offline debug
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
BOOL CPM_891991MH_001::OnTestExit( void )
{
	//-------------------------------------------- Auto Insertion Counter -----------------------------------------
    // ”location” may vary from program to program e.g. “test_location”.
    objAIC.onTestExit(location, PACKAGETEST, GP10); // Replace GP# for the assigned switch
    //-------------------------------------------- Auto Insertion Counter -----------------------------------------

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
BOOL CPM_891991MH_001::OnTestStartup( void )
{
	//-------------------------------------------- Auto Insertion Counter -----------------------------------------
    // ”location” may vary from program to program e.g. “test_location”.
    objAIC.onOnTestStartup(location,PACKAGETEST,GP10); // Replace GP# for the assigned switch
    //-------------------------------------------- Auto Insertion Counter -----------------------------------------

	//lwait(5000 MS);
	drv.StartTimer();

	gprclear();
	cbitclose(63);//enable gpr's

	PostContinuity = FALSE;

	dspfreedata_all();  // Enable DSP free data for avoid QMS alarm.

	if ( GetUserSwitch(GP5) )
	{
		lwait(3000 MS);
	}

	//////////////////////////////////////////////////////////////////////////
	// Returning FALSE will abort Program flow execution and return to
	// Test/Quit prompt.
	//
	
	for( int site=0; site<NUM_SITES; site++ )
		gate_peakI_active[site]=false;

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
BOOL CPM_891991MH_001::OnTestCompletion( void )
{
	int			i;
	bool		bit_flag = FALSE;
	Post_Cont = FALSE;
	Post_Sup  = FALSE;
	Post_Scan = FALSE;
	qmsset		( -1, QMS_OFF, QMS_400KHZ );
    matsiteclr( -1);
	hcmuxclr();
	gprclear();
	cbita_open( 0xffff );
	cbitb_open( 0xffff );
	cbitc_open( 0xffff );
	cbitd_open( 0xffff );
	drv.Bin();
	Get_Hardware_SN(FALSE);
	cbitclose(63);//enable gpr's
	lwait(3 MS);
	// Set the rest of the clock channels to the default 1 MHz
	for( i=MCU_CH0; i<=MCU_CH15; i++)
		mcumode( i, MCU_CLK, int(MASTER_CLOCK_FREQ_50MHZ / 1000000), MCU_CLKA, MCU_TRIGNORMAL, 0.0 );

	// ch0 100KHz for AWG Patterns
	mcumode( MCU_CH0, MCU_CLK, int(MASTER_CLOCK_FREQ_50MHZ / 100000), MCU_CLKA, MCU_TRIGNORMAL, 0.0 );
	// ch1 100KHz for HCM Patterns 1kHz
	mcumode( MCU_CH1, MCU_CLK, 50000, MCU_CLKB, MCU_TRIGNORMAL, 0.0 );
	// ch8 10MHz for CS transients
	mcumode( MCU_CH8, MCU_CLK, int(MASTER_CLOCK_FREQ_50MHZ / FREQ_10MHZ), MCU_CLKA, MCU_TRIGNORMAL, 0.0 );

	mcuconnect( MCU_CH0, "OFF", 0 );
	mcuconnect( MCU_CH1, "OFF", 0 );

	dpinrcvset(DP12_RST, DPIN_OFF, 1.5, 1.0, DPIN_IGNORE_SITES );
	dpinrcvset(DP14_GLX_SBL, DPIN_OFF, 1.5, 1.0, DPIN_IGNORE_SITES );
	dpinrcvset(DP0_DIAG, DPIN_OFF, 1.5, 1.0, DPIN_IGNORE_SITES );
	dpinrcvset(DP13_GHX, DPIN_OFF, 1.5, 1.0, DPIN_IGNORE_SITES );
	dpinrcvset(DP4_SDO, DPIN_OFF, 1.5, 1.0, DPIN_IGNORE_SITES );
	dpinrcvset(DP6_HA, DPIN_OFF, 1.5, 1.0, DPIN_IGNORE_SITES );
	dpinrcvset(DP7_LA, DPIN_OFF, 1.5, 1.0, DPIN_IGNORE_SITES );
	dpinrcvset(DP8_HB, DPIN_OFF, 1.5, 1.0, DPIN_IGNORE_SITES );
	dpinrcvset(DP9_LB, DPIN_OFF, 1.5, 1.0, DPIN_IGNORE_SITES );
	dpinrcvset(DP10_HC, DPIN_OFF, 1.5, 1.0, DPIN_IGNORE_SITES );
	dpinrcvset(DP11_LC, DPIN_OFF, 1.5, 1.0, DPIN_IGNORE_SITES );
	dpinrcvset(DP5_EN, DPIN_OFF, 1.5, 1.0, DPIN_IGNORE_SITES );

	qtmuarm( QTMU_GP, "OFF", 1, QTMU_EDGE, QTMU_POS );
	qtmumode( QTMU_GP, QTMU_OFF, QTMU_ARMOUTOFF );

	sp100clamp( SPU3_UP4_VBB_S1_GP , SP_NOCLAMP, SP_NOCLAMP, SP_NOCLAMP, SP_NOCLAMP );

	hcmuxoff( HCMUX_ALL, HCMUX_FS_ALL, HCMUX_WAIT_OFF );

	lwait(10 MS);
	drv.Immediate_EEPROM_Read("0003967", "PIB");

	return TRUE;
}


//////////////////////////////////////////////////////////////////////////////
//																			//
//	The OnLogData() function is called During a call to the LogData(),		//
//	msLogData() and msLogDataAll() functions.								//
//																			//
//////////////////////////////////////////////////////////////////////////////
BOOL CPM_891991MH_001::OnLogData( void )
{
	int PassFail;

	if ((PassFail = GetTestMainVariable(PASSFAIL)) == 2)
	{
		int			alarm_status,
					alarm_stat_bool,
					alarm_pin_num = 99,
					alarm_boardID,
					alarm_mode		=	0,		// Don't clear the alarm
					alarm_str_size	=	8,
					idx;
		ALARM_STR	alarms[8];
	
		char		alarm_message[200],
					alarm_message2[200];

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

			// Determine which board alarmed...
			alarm_boardID=alarms[idx].boardID;
			switch (alarm_boardID)
			{
			//	case 123:
			//		strcat(alarm_message, "on Resource: FSS ");
			//		break;
				case 160:
					strcat(alarm_message, "on Resource: SPU ");
					break;
				case 149:
					strcat(alarm_message, "on Resource: APU ");
					break;
				case 210:
					strcat(alarm_message, "on Resource: APU-12 ");
					break;
	//			case 19:
	//				strcat(alarm_message, "on Resource: QMS ");
	//				break;
	//			case 21:
	//				strcat(alarm_message, "on Resource: WCU ");
	//				break;
				case 150:
					strcat(alarm_message, "on Resource: MPU ");
					break;
				case 200:
					strcat(alarm_message, "on Resource: DPU-16 ");
					break;
				default:
					strcat(alarm_message, "on Resource: UNKNOWN");
					break;
			}

			// This is the pin number
			alarm_pin_num=alarms[idx].num;
			if (alarm_pin_num==0)
				int foo=0;
			sprintf(alarm_message2, "%d\n", alarm_pin_num);
			strcat(alarm_message, alarm_message2);
	
			// Now dump the message to the screen
			etsSetTextColor(RGB(255, 150, 100));
			etsprintf("%s", alarm_message);
			etsSetTextColor(RGB(255, 255, 255));		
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
BOOL CPM_891991MH_001::OnFailSite( int site )
{
	int j;

	int MPU_list[NUM_SITES] = { MPU88, MPU89, MPU90, MPU91 };

	int	SPU_list_A[NUM_SITES] = { SPU0,  SPU8,  SPU26,  SPU36 };
	int	SPU_list_B[NUM_SITES] = { SPU1,  SPU9,  SPU27,  SPU37 };
	int	SPU_list_C[NUM_SITES] = { SPU2,  SPU10,  SPU30,  SPU38 };
	int	SPU_list_D[NUM_SITES] = {  SPU3,  SPU11,  SPU31,  SPU39 };

	int Vcc_89500[NUM_SITES] = { APU22, APU46, APU70, APU94 };

	int	HCMUX_list_A[NUM_SITES] = { HCM12, HCM0, HCM4, HCM8 };
	int	HCMUX_list_B[NUM_SITES] = { HCM13, HCM1, HCM5, HCM9 };
	int	HCMUX_list_C[NUM_SITES] = { HCM14, HCM2, HCM6, HCM10 };
	int	HCMUX_list_D[NUM_SITES] = { HCM15, HCM3, HCM7, HCM11 };
	
	int QMS_list_A[NUM_SITES] = { QMS0, QMS1, QMS4, QMS5 };
	int QMS_list_B[NUM_SITES] = { QMS2, QMS3, QMS6, QMS7 };

	dpinviset( "ALLPins", DPIN_OFF, 0.0 , DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, site );
	
	// Powerdown routine for 
	if( gate_peakI_active[site] )
	{
		dpinforce( "FETDrvIn", "00", DIG_HI, DIG_LO , site );  // Shorting circuit tri-stated

		///////////////////////////////////////////
		//	                         H H H
		//	                         A B C  R
		//	                       E |L|L|L S
		//                         N |A|B|C T
		dpinforce("ParallelPins", "0 000000 1", 5.0, DIG_LO, site );	// All gates low
		lwait(1 MS );

		// Disconnect the clock channel 
		// Remember these Site 1&2 and 3&4 are share clock channel - cannot disconnect if other site is active
		if( (site==MS_SITE1 && !msSiteStat( MS_SITE2 )) || 
			(site==MS_SITE2 && !msSiteStat( MS_SITE1 )) || 
			(site==MS_SITE3 && !msSiteStat( MS_SITE4 )) || 
			(site==MS_SITE4 && !msSiteStat( MS_SITE1 )) ) 
			mcuconnect	( MCU_CHLOFF,  "QMS%d", QMS_list_A[site]  );

		// Turn off QMS (only 1 used)
		qmsadcmode( QMS_list_A[site], QMS_ADC_OFF);
		qmsadcmode( QMS_list_B[site], QMS_ADC_OFF);
		qmsset( QMS_list_A[site], QMS_OFF, QMS_4MHZ );
		qmsset( QMS_list_B[site], QMS_OFF, QMS_4MHZ );

		// Cx (GHx testing) or Vreg (GLx testing) off
		sp100set( SPU_list_A[site], SP_OFF, 0, SP_30V, SP_1A );
		sp100set( SPU_list_B[site], SP_OFF, 0, SP_30V, SP_1A );
		sp100set( SPU_list_C[site], SP_OFF, 0, SP_30V, SP_1A );
		
		// MPU off - this Drain of xQ1 in shorting circuit
		// Discharge caps
		mpuset( MPU_list[site], MPU_FV_HI_CHAN, MPU_40V_40A, 0.0, 1.0, -1.0 );
		lwait( 5 MS );
		mpuset( MPU_list[site], MPU_OFF, MPU_40V_40A, 0.0, 1.0, -1.0 );
	
		// Powerdown 89500 gate driver
		apu12set( Vcc_89500[site], APU12_FV, 0, APU12_30V, APU12_1MA, APU12_PIN_TO_VI);
		apu12set( Vcc_89500[site], APU12_OFF, 0, APU12_30V, APU12_1MA, APU12_PIN_TO_VI );

		// Disconnect the HCM
		hcmuxoff( HCMUX_list_A[site], HCMUX_FS_ALL, HCMUX_WAIT_OFF );
		hcmuxoff( HCMUX_list_B[site], HCMUX_FS_ALL, HCMUX_WAIT_OFF );
		hcmuxoff( HCMUX_list_C[site], HCMUX_FS_ALL, HCMUX_WAIT_OFF );
		hcmuxoff( HCMUX_list_D[site], HCMUX_FS_ALL, HCMUX_WAIT_OFF );
		lwait( 3 MS );

		///////////////////////////////////////////
		//	                         H H H
		//	                         A B C  R
		//	                       E |L|L|L S
		//                         N |A|B|C T
		dpinforce("ParallelPins", "0 000000 0", 5.0, DIG_LO, site );	// Sleep

		// Powerdown Vbb
		sp100set( SPU_list_D[site], SP_FV, 0, SP_100V, SP_500MA);	
		lwait( 5 MS );
		sp100set( SPU_list_D[site], SP_OFF, 0, SP_100V, SP_500MA);	

		// Remaining APUs
		for(j = 0; j < 24; j++)
			apu12set((site*24)+j,  APU12_OFF, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );

		// Tri-state all DPINs
		dpinforce("ALLPins", "-R", DIG_HI, DIG_LO, site );
	}
	else
	{	
		dpinforce("ALLPins", "-R", DIG_HI, DIG_LO, site );
	
		if(site == MS_SITE1)
		{
			for(j = 0; j < 24; j++)
				apu12set(j,  APU12_OFF, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );

			sp100set( 3, SP_FV, 0.0, SP_10V, SP_20MA );
			lwait(3 MS);
			sp100set( 0, SP_OFF, 0.0,  SP_10V, SP_2MA );
			sp100set( 1, SP_OFF, 0.0,  SP_10V, SP_2MA );
			sp100set( 2, SP_OFF, 0.0,  SP_10V, SP_2MA );
			sp100set( 3, SP_OFF, 0.0,  SP_10V, SP_2MA );
			mpuset( 88, MPU_OFF, MPU_10V_40MA, 0.0, 0.04, -0.04 );


			qmsset( 0, QMS_OFF, QMS_10KHZ );
			qmsset( 2, QMS_OFF, QMS_10KHZ );
			qmspedestal ( 0, QMS_PED_OFF, 1.90, QMS_0p9X );
			qmspedestal ( 2, QMS_PED_OFF, 1.90, QMS_0p9X );

			hcmuxoff( 12, HCMUX_FS_ALL, HCMUX_WAIT_OFF );
			hcmuxoff( 13, HCMUX_FS_ALL, HCMUX_WAIT_OFF );
			hcmuxoff( 14, HCMUX_FS_ALL, HCMUX_WAIT_OFF );
			hcmuxoff( 15, HCMUX_FS_ALL, HCMUX_WAIT_OFF );
			
			qtmuarm( QTMU0, "OFF", 1, QTMU_EDGE, QTMU_POS );
			qtmumode( QTMU0, QTMU_OFF, QTMU_ARMOUTOFF );

			sp100clamp( SPU2, 100, 100, 100, 100 ); //Full 10V, but limit to 500mA
			
		}

		if(site == MS_SITE2)
		{
			for(j = 24; j < 48; j++)
				apu12set(j,  APU12_OFF, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );

			sp100set( 11, SP_FV, 0.0, SP_10V, SP_20MA );
			lwait(3 MS);
			sp100set( 8, SP_OFF, 0.0,  SP_10V, SP_2MA );
			sp100set( 9, SP_OFF, 0.0,  SP_10V, SP_2MA );
			sp100set( 10, SP_OFF, 0.0,  SP_10V, SP_2MA );
			sp100set( 11, SP_OFF, 0.0,  SP_10V, SP_2MA );
			mpuset( 89, MPU_OFF, MPU_10V_40MA, 0.0, 0.04, -0.04 );
		
			qmsset( 1, QMS_OFF, QMS_10KHZ );
			qmsset( 3, QMS_OFF, QMS_10KHZ );
			qmspedestal ( 1, QMS_PED_OFF, 1.90, QMS_0p9X );
			qmspedestal ( 3, QMS_PED_OFF, 1.90, QMS_0p9X );

			hcmuxoff( 0, HCMUX_FS_ALL, HCMUX_WAIT_OFF );
			hcmuxoff( 1, HCMUX_FS_ALL, HCMUX_WAIT_OFF );
			hcmuxoff( 2, HCMUX_FS_ALL, HCMUX_WAIT_OFF );
			hcmuxoff( 3, HCMUX_FS_ALL, HCMUX_WAIT_OFF );

			qtmuarm( QTMU1, "OFF", 1, QTMU_EDGE, QTMU_POS );
			qtmumode( QTMU1, QTMU_OFF, QTMU_ARMOUTOFF );

			sp100clamp( SPU10, 100, 100, 100, 100 ); //Full 10V, but limit to 500mA

		}

		if(site == MS_SITE3)
		{
			for(j = 48; j < 72; j++)
				apu12set(j,  APU12_OFF, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );

			sp100set( 31, SP_FV, 0.0, SP_10V, SP_20MA );
			lwait(3 MS);
			sp100set( 26, SP_OFF, 0.0,  SP_10V, SP_2MA );
			sp100set( 27, SP_OFF, 0.0,  SP_10V, SP_2MA );
			sp100set( 30, SP_OFF, 0.0,  SP_10V, SP_2MA );
			sp100set( 31, SP_OFF, 0.0,  SP_10V, SP_2MA );
			mpuset( 90, MPU_OFF, MPU_10V_40MA, 0.0, 0.04, -0.04 );
		
			qmsset( 4, QMS_OFF, QMS_10KHZ );
			qmsset( 6, QMS_OFF, QMS_10KHZ );
			qmspedestal ( 4, QMS_PED_OFF, 1.90, QMS_0p9X );
			qmspedestal ( 6, QMS_PED_OFF, 1.90, QMS_0p9X );
		
			hcmuxoff( 4, HCMUX_FS_ALL, HCMUX_WAIT_OFF );
			hcmuxoff( 5, HCMUX_FS_ALL, HCMUX_WAIT_OFF );
			hcmuxoff( 6, HCMUX_FS_ALL, HCMUX_WAIT_OFF );
			hcmuxoff( 7, HCMUX_FS_ALL, HCMUX_WAIT_OFF );

			qtmuarm( QTMU2, "OFF", 1, QTMU_EDGE, QTMU_POS );
			qtmumode( QTMU2, QTMU_OFF, QTMU_ARMOUTOFF );

			sp100clamp( SPU30, 100, 100, 100, 100 ); //Full 10V, but limit to 500mA

		}

		if(site == MS_SITE4)
		{
			for(j = 72; j < 96; j++)
				apu12set(j,  APU12_OFF, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );

			sp100set( 39, SP_FV, 0.0, SP_10V, SP_20MA );
			lwait(3 MS);
			sp100set( 36, SP_OFF, 0.0,  SP_10V, SP_2MA );
			sp100set( 37, SP_OFF, 0.0,  SP_10V, SP_2MA );
			sp100set( 38, SP_OFF, 0.0,  SP_10V, SP_2MA );
			sp100set( 39, SP_OFF, 0.0,  SP_10V, SP_2MA );
			mpuset( 91, MPU_OFF, MPU_10V_40MA, 0.0, 0.04, -0.04 );
		
			qmsset( 5, QMS_OFF, QMS_10KHZ );
			qmsset( 7, QMS_OFF, QMS_10KHZ );
			qmspedestal ( 5, QMS_PED_OFF, 1.90, QMS_0p9X );
			qmspedestal ( 7, QMS_PED_OFF, 1.90, QMS_0p9X );

			hcmuxoff( 8, HCMUX_FS_ALL, HCMUX_WAIT_OFF );
			hcmuxoff( 9, HCMUX_FS_ALL, HCMUX_WAIT_OFF );
			hcmuxoff( 10, HCMUX_FS_ALL, HCMUX_WAIT_OFF );
			hcmuxoff( 11, HCMUX_FS_ALL, HCMUX_WAIT_OFF );

			qtmuarm( QTMU3, "OFF", 1, QTMU_EDGE, QTMU_POS );
			qtmumode( QTMU3, QTMU_OFF, QTMU_ARMOUTOFF );

			
			sp100clamp( SPU38, 100, 100, 100, 100 ); //Full 10V, but limit to 500mA
		}
	}

	matsiteclr( site );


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
int CPM_891991MH_001::OnSot(int SotValue)
{
	
	SotValue =  drv.GetSot(SotValue);
	if(etskbhit())
	{
		if (etsgetch() == VK_B)
			boardcheck();
	}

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
BOOL CPM_891991MH_001::OnUtilError(int errnum)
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
BOOL CPM_891991MH_001::OnInterlock(ULONG intlocks)
{
	return TRUE;
}

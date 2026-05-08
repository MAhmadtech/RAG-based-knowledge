#include	"includes.h"
#include	"global_vars.h"



/* The following was created by the Eagle shell - not sure if it is needed. Some of it is included in includes.h

#define WIN32_LEAN_AND_MEAN             // Exclude rarely-used stuff from Windows headers

#include <windows.h>
#include <stdlib.h>
#include <stdio.h>
#include <float.h>
#include <math.h>

#include "port500d.h"   
#include "cdef500d.h"
#include "util.h"
#include "gpib500d.h"
#include "config.h"
#include "testmain.h"
#include "DM_999999MH_001.h"
*/

/*****************************************************************************
*                                                                            *
*                         Miscellaneous (Module) #defines                    *
*                                                                            *
*****************************************************************************/

/*****************************************************************************
*                                                                            *
*                            Local (module) variables                        *
*                                                                            *
*****************************************************************************/

//////////////////////////////////////////////////////////////////////////////
//                                                                          //
//  NOTE: The Program Flow is a structure that defines the flow of the      //
//        test program. It is defined in the "\ets\inc\testmain.h" file.    //
//                                                                          //
//////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////
// CDM_999999MH_001
//
// The following declaration registers the test program with the test TestMain
// DLL. The value passed into the declaration specifies the Program Flow
// structure for the application. Passing in a value of ProductDatasheetFlow
// will direct the TestMain DLL to use the flow in the project's datasheet
// file.
//
CDM_999999MH_001 theApp(ProductDatasheetFlow);

//{{AFX_ETS_PRODUCT_DATASHEET_VARIABLES
DECLARE_PDS_VARIABLE( PDS_INT, TestNmbr, "Test Number" );
DECLARE_PDS_VARIABLE( PDS_INT, SubTestNmbr, "Subtest Number" );
DECLARE_PDS_VARIABLE( PDS_CHAR, DLogDesc, "Datalog Description" );
DECLARE_PDS_VARIABLE( PDS_CHAR, TestCacheMap, "TestCachMap" );
DECLARE_PDS_VARIABLE( PDS_CHAR, TestType, "Test Type" );
DECLARE_PDS_VARIABLE( PDS_CHAR, Units, "Units" );
DECLARE_PDS_VARIABLE( PDS_DOUBLE, DFormat, "Data Format" );
DECLARE_PDS_VARIABLE( PDS_DOUBLE, Hot_Pr_LoLim, "Hot_Prb_LL" );
DECLARE_PDS_VARIABLE( PDS_DOUBLE, Hot_Pr_HiLim, "Hot_Prb_UL" );
DECLARE_PDS_VARIABLE( PDS_DOUBLE, Room_Pr_LoLim, "Rm_Prb_LL" );
DECLARE_PDS_VARIABLE( PDS_DOUBLE, Room_Pr_HiLim, "Rm_Prb_UL" );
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
DECLARE_PDS_VARIABLE( PDS_CHAR, LoFBin, "Low Fail Bin" );
DECLARE_PDS_VARIABLE( PDS_CHAR, HiFBin, "High Fail Bin" );
DECLARE_PDS_VARIABLE( PDS_CHAR, Comment, "Comment" );
//}}AFX_ETS_PRODUCT_DATASHEET_VARIABLES
/*****************************************************************************
*                                                                            *
*                           Main-support functions                           *
*                                                                            *
*****************************************************************************/

//////////////////////////////////////////////////////////////////////////////
//                                                                          //
//  The UserInit() function is called by the 'TestMain' module one time     //
//  near the beginning of test execution, after all Global variables and    //
//  Global Switches have been initialized.                                  //
//                                                                          //
//////////////////////////////////////////////////////////////////////////////

BOOL CDM_999999MH_001::UserInit( void )
{
 	int retStat = TRUE;

	try
	{
		char buf[BUFSIZ]/*, *pStrg*/;
		char *pChoices;
		//char *pDir;
		int i;
		//bool flag;
		
		gage_exec_cnt = 0;

		alarmset( ALARM_ALL, TRUE );

		gSecurityLvl = GetTestMainVariable( SECURITY_LVL );

		// Ask the operator a bunch of questions; get the choices in a string suitable for the Operator Insturction line
		pChoices = Operator_Dialog_and_Pds_Init();
		RAIDE_names();					// Initialize RAIDE
		Offline = !utilstat( &utilInfo, sizeof(UTILSTAT_STR) );
		msstat( &msinfo );

		gage_exec_cnt = 0;	// initialize for GR&R

	#if defined( SUPPORT_MULTI_PDS_FILES ) && SUPPORT_MULTI_PDS_FILES > 0
		char *pROOTname, *pDUTcode;

		// Load the appropriate datasheet
		pStrg = (char *)GetTestMainVariable( DS_FILE );
		if( !pStrg ) throw "Failed to obtain DS_FILE value";

		strcpy( buf, pStrg );							// get a local copy of the path
		pROOTname = strrchr( buf, '\\' );				// find the last '\' in the path to the file (e.g. "C:\ets\apps\DM_491061MH_003\DM_491061MH_003.pds")
		if( !pROOTname ) pROOTname = buf;				// if it's not htere, assume we got just the filename without the path

		pDUTcode = strstr( pROOTname, PRODUCT_ROOT );	// find the project name in the root-name of the PDS file
		if( !pDUTcode ) throw "Cannot find product root-name \"49106\" in the name of the Program Datasheet variable";
	#endif

		// For vertical probe card FTL routine
		//FTL_and_EEPROM_setup(); //do I need this here? - JV
		//drv.Initialize();   //do I need this here? - JV

		User_Switch_Init();				// Default the User Switches
		Vecload();						// Load the vector file
		Setup_Dpin();					// Level and Timeset for DPins
		ms_groupset();					// Assign the groups

		Load_AWG();						// Load the mclkseqs and all the AWG arrays
		Load_seq();

		Initialize_Hardware();			// Clear GPR mux...
		SetTestMainVariable(DLOG_UPDATE, 1);
		SetTestMainVariable(AUTO_INC, TRUE);

		// LBC:
		// MR: adding hooks for LBC Routine
		// Add delay between test executions for loop testing
		SetGlobalSwitchName( EnableBoardDiags, "Enable Board Diags" );
		SetTestMainVariable( EnableBoardDiags, FALSE );

		if (location == PACKAGETEST )
		{
		// Datalog summary # fix        //Added mandatory into UserInit()
			char LotNumber_SublotNumber [100];
			#pragma region
			sprintf_s (LotNumber_SublotNumber, "%s_%s", GetTestMainVariable(LOT_NUMBER), GetTestMainVariable (SUBLOT_NUMBER));
			LogSetFileName (LotNumber_SublotNumber, TRUE);
			#pragma endregion

		//Hardcoded Settings			//Added mandotory into UserInit()
			SetSerialNumber("1");                            //start serial at 1
			SetTestSwitches(0, AUTO_INC);                    //turns on auto increment
			SetTestSwitches(0, STOP_ON_FAIL);                //turns on stop on fail
			SetDlogSwitches(1,DLOGSTDF);                     //turns on stdf datalogging
			SetTestMainVariable(REALTIMEBIN, TRUE);          //enables real time bin display
			SetTestMainVariable(BIN_DISPLAY, 3);             //sets sublot site yield info
			SetTestMainVariable(HIGHYIELD_WARNING, 98);      //sets high yield warning to 98%. depends on product yield
			SetTestMainVariable(LOWYIELD_WARNING, 95);       //sets high yield warning to 98%. depends on product yield

			SetTestMainVariable(SUM_LOG_COUNT,0);            //write only to summary after datalog file is closed
			//SetTestMainVariable(PFORNO, DLOG_NONE);        //turns off datalog to screen
			SetTestMainVariable(DLOGD, 1);				     //turns off eagle log files
			SetTestMainVariable(DATALOGSELECT, 0);           // DATALOG_SELECT=0 - Set datalogging to all tests

			SetTestMainVariable(DLOG_UPDATE, 1);
	   }

		SetTestMainVariable( STOP_ON_FAIL, (Offline)? FALSE : TRUE);

		for( i = 0; i < NUM_SITES; i++ )
		{
			// Set the DUT serial number to 1
			sprintf_s( buf, "%d", i+1 );
			msSetSerialNumber( i, buf );
		}


		////-------------------------------------------------------------------------------------------------------------------------
		//// Digital TDR path-length system usage and control
		////
		////	PDS global variables are used to control the use and application of TDR correction factors as follows:
		////
		////		TDRenable:		True|Yes, False|No		Enables use of TDR system; if diabled, no TDR user-interface is used
		////						[Default: false]		and the SPI_BUS function uses nominal timing used everywhere else in the
		////												test program
		////
		////		TDRdirectory:	{pathname|%EnvVAR%}		Directory to be used for modification of TDR factor-file in order to apply
		////						[Default: %TEMP%]		per-site SDO-buffer propagation-delay factors, and to invert driver-channel
		////												TDR path-times (as a work-around to a 2009A_85 utility bug)
		////
		////		TDR_SDOdelay:	MIN|Minimum{;##}		Controls how the SDO-buffer propagation delay is to be applied to the TDR
		////						MAX|Maximum{;##}		factors. TDR can only be applied to open-circuit pins, yet the SDO pin must
		////						AVG|Average{;##}		be buffered in order to drive the path to the tester during testing.  So we
		////						{numeric value}			use the TDR system to determine the path to the SDO pin (open-socket), then
		////												we determine the propagation-delay through each site's SDO buffer and add
		////						[Default: AVG;10]		the Tprop-delay of the buffer as an offset.  The SDO buffer propagation
		////												delay is captured as a MIN, MAX and AVG of 10 measurments (by default) --
		////												so the value MIN, MAX and AVG value can be used as the offset to add to each
		////												site's path from the tester, through the SDO-buffer, to the SDO pin of the
		////												device. The semi-colon/integer value token is optional; if specified, it
		////												overrides the default measurement-count of 10.
		////
		////												If a numeric value is supplied instead of the keywords discussed above, the
		////												value specified is added to all test-site's SDO-buffer TDR correction factors.
		////												Specify zero to disable any SDO-buffer correction (not recommended).
		////
		//pStrg = (char *)DScomment( "TDRenable" );
		//if( strimatch( pStrg, "true" ) || strimatch( pStrg, "yes" ) )
		//{
		//	pStrg = (char *)DScomment( "TDRdirectory" );
		//	if( !pStrg )
		//	{
		//		etsSetTextColor( WARNING_COLOR );
		//		etsprintf( "\nNo entry found for \'TDRdirectory\' in PDS global variable block ... assuming %%TEMP%%\n" );
		//		etsSetTextColor( TEXT_COLOR );
		//		pStrg = "%TEMP%";
		//	}

		//	if( *pStrg == '%' && *(pStrg+strlen(pStrg)-1) == '%' )
		//	{
		//		*(pStrg++ + strlen(pStrg)-1) = '\0';	// strip off any leading & trailing %'s
		//		pDir = getenv( pStrg );					// check if it's an environment reference (like %TEMP%)
		//	}

		//	if( !pDir )
		//		pDir = pStrg;

		//	pStrg = (char *)DScomment( "TDR_SDOdelay" );
		//	gUsingTDR = checkForTDR( pDir, pStrg );
		//	Setup_Clks();								// Reset CLKs, since dpintdr() just changed things

		//	if( gUsingTDR )
		//		dpintdrselect( "TDR_3p3V" );
		//}

		//else
		//{
		//	gUsingTDR = false;
		//	if( !strimatch( pStrg, "false" ) && !strimatch( pStrg, "no" ) )
		//	{
		//		etsSetTextColor( WARNING_COLOR );
		//		etsprintf( "\nUnrecognized entry for \'TDRenable\' in PDS global variable block...\n"
		//					 "  TDRenable ... %s\n"
		//					 "Expected values: True, Yes, False, or No (no quotes, case-insensitive)\n", pStrg );
		//		etsSetTextColor( TEXT_COLOR );
		//	}
		//}

		/////////////////////////////////////////////////////////////////////////////
		// setup for sorting datalog statements when writing results to screen/disk
		//
		// Datalogging sorting modes:
		//      NO_SORT
		//      BY_TESTNUMBER (default setting)
		//      BY_PROGFLOW_NOSORT
		//      BY_PROGFLOW
		//
		SetDlogSort( BY_PROGFLOW_NOSORT );

		SetOperatorInstruction( 1, pChoices );	// restore the choices made in the Operator Instruction line

//
// Setp all the RAIDE names for test instruments
//
		
		
		/*if( !gUsingTDR && (gSecurityLvl == 0) && (location == PACKAGETEST))
			throw "TDR must be run (with open-sockets) in Operator level";*/

		///////////////////////////////////////////////////////////////////////////
		////	DataCache setup
		///////////////////////////////////////////////////////////////////////////
		//char				message[1000];
		//LPCTSTR				LotNumber_lpctstr, modecode;
		//int					format_error, format_check, code;
		//char				Fab[] = "~", Test[] = "~", split1[] = "~", split2[] = "~",remain[] = "~~~~~~~~~~~~~~~~~~~~~~~~~";
		//unsigned long int	LotNumber;

		//LotNumber_lpctstr = GetTestMainVariable( LOT_NUMBER );

		//modecode = GetTestMainVariable( TEST_MODE_CODE );

		//if( modecode[0] == 'D' )	//D means development, aka 'F5'
		//{
		//	char *Description[] = {"Lot Num"};
		//	static char String[36];
		//	strcpy_s( String, ( limits == FT_LIMITS )? "1234567ABCD" : "1234567ABCDQC" );

		//	char* Strings[] = {String};
		//	int retValue;
		//	
		//	retValue = PopupStringDialog("Enter the Lot Number", Description, Strings, sizeof(Strings)/sizeof(char *), "FT=1234567ABCD, CI=1234567ABCDQC" );

		//	if( retValue == IDOK )
		//	{
		//		LotNumber_lpctstr = String;		
		//		SetTestMainVariable( LOT_NUMBER, LotNumber_lpctstr );
		//	}
		//}


		//format_error = sscanf_s( LotNumber_lpctstr, "%d %c %c %c %c %s", 
		//	&LotNumber, 
		//	Fab, sizeof(Fab), 
		//	Test, sizeof(Test),
		//	split1, sizeof(split1),
		//	split2, sizeof(split2),
		//	remain, sizeof(remain) );

		//if( location == PACKAGETEST && limits == CI_LIMITS )
		//	format_check = format_error - 6;	//format is <Lot><Assembly><Test><Split><Split><Qx> for 6 elements
		//else	//FT and Probe
		//	format_check = format_error - 5;	//format is <Lot><Assembly><Test><Split><Split> for 5 elements

		//if( format_check != 0 && !Offline ) 
		//{
		//	sprintf_s( message, "The Lot Number is not in the correct format \n Please reload the program and check the lot number \n If this error persists \n Contact your supervisor and the MPE assigned to this project"  );
		//	etsMessageBox( message, MB_OK );
		//	throw message;
		//}

		// Determine (once) if this run needs stress-tests enabled, with SHOVE, gate-stress, post Supply-Currents testing, etc.

		if( (location == PROBETEST   &&	 probe_pass == POSTBAKE1) ||
			(location == PACKAGETEST && temperature == HOT && limits == FT_LIMITS) )
		{
				StressEnabled = true;									// enabled for probe/postbake1 and FT/HOT
				//////////////////////////remember to make this TRUE!!! ////////////////////////////////////////////
		}
		else
				StressEnabled = false;


		//if( location == PROBETEST && temperature == HOT )
		//{
		//	//Set the PROT_CODE field of the STDF to the letter C
		//	//this tells the ignition system to collect the datalogs marked in the TestCacheMap field of the PDS
		//	STDF_MIR MyMIR;
		//	LogMIR(STDF_CLEAR, &MyMIR);
		//	MyMIR.prot_cod = 'C';
		//	LogMIR(STDF_SET, & MyMIR, MIR_PROT_COD);
		//}
		//else if (location == PACKAGETEST && temperature == COLD )	//run at Cold FT and CI
		//{
		//	tdc.SetCacheLotNumber( LotNumber_lpctstr );
		//	code = tdc.GetDBStatusCode();
		//	if( code != 0 )
		//	{
		//		sprintf_s( message, " The TestDataCache DB did not load correctly \n Please reload the program and check the lot number \n If this error persists \n Contact your supervisor and the MPE assigned to this project \n Code=%d", tdc.GetDBStatusCode()  );
		//		etsMessageBox( message, MB_OK );
		//		throw message;
		//	}
		//}

		if( location == PACKAGETEST )
		{
			//flag = output_cap_calibration( );	
			//if( flag == false )
			//{
			//		sprintf_s( message, "Output Calibration Failed "  );
			//		etsMessageBox( message, MB_OK );
			//		throw message;
			//}
		}

		


	} // end of try

	catch( char *pErrStrg )
	{
		etsfatalerror( pErrStrg );				// Post the information in the ETS MessageHandler and bail out
		retStat = FALSE;
	}

	return retStat;
}


//////////////////////////////////////////////////////////////////////////////
//                                                                          //
//  The UserExit() function is called by the 'TestMain' module one time     //
//  near the end of test execution, before the Global variables and         //
//  Global Switches are saved.                                              //
//                                                                          //
//////////////////////////////////////////////////////////////////////////////

BOOL CDM_999999MH_001::UserExit( void )
{
	// Odometer driver call
	drv.Immediate_EEPROM_Close_File();
	// Handler Driver required function call
	drv.Close();

    return TRUE;
}

//////////////////////////////////////////////////////////////////////////////
//                                                                          //
//  The OnTestInit() function is called before the display of the Test      //
//  Main Menu to reinitialize the DUT and/or reinitialize any program       //
//  variables that might need to be reset.  This function will be invoked   //
//  prior to calling the first function in the progflow structure.          //
//                                                                          //
//////////////////////////////////////////////////////////////////////////////

BOOL CDM_999999MH_001::OnTestInit( void )
{
	static char *Description[] =
	{
		"Placeholder",
		/* Add plot items here (in quotes) up to 16 total */
	};

	static char **pDesc = NULL;
	static int descCnt = 0;

	if( !pDesc )
	{
		pDesc = Description; descCnt = _countof( Description );
	}

	if( descCnt > MAX_PLOTS )
	{
		etswarning( "Too many plotting choices have been specified; truncating to MAX_PLOTS count" );
		descCnt = MAX_PLOTS;
	}

	drv.Reset();
	if( GetUserSwitch( PLOT_GRAPHS ) )
		drv.Plot_Options( pDesc, descCnt );
	else
		drv.Plot_Options_Clear();

	//if( GetUserSwitch( SPI_MONITORS ) )
	//{
	//	serial.CRCMonitor( true );
	//	serial.serialErrMonitor( false );		// 7/15/2019: It appears that the SE bit is set a lot!  Need this check disabled until further study
	//}
	//else
	//{
	//	serial.CRCMonitor( false );
	//	serial.serialErrMonitor( false );
	//}

	//etsMessageBox("Need to reset register maps in OnTestInit! !", MB_OK);

	userMap.reset();										// clear/initialize the shadow-registers
	userspiMap.reset();

	trimMap.reset();
	eeMap.reset();
	tmMap.reset();


    //////////////////////////////////////////////////////////////////////////
    // Returning FALSE will abort Entry into the Test/Quit prompt, and
    // return to Main Menu
    //

	// LBC:
	// MR: for Board Diagnostics	
	diag.BoardDiags = GetUserSwitch( EnableBoardDiags );
	if( diag.BoardDiags )
		etsprintf( "\n Board Diagnostics ENABLED! Press Test key to run...\n" );

    return TRUE;
}

//////////////////////////////////////////////////////////////////////////////
//                                                                          //
//  The OnTestExit() function is called after the the selection of the      //
//  Quit button from the "Test", "Quit" Buttons Screen to reinitialize any  //
//  program variables or system resources that need to be "cleaned-up".     //
//  This function will be invoked regardless of the pass/fail status of     //
//  the DUT.                                                                //
//                                                                          //
//////////////////////////////////////////////////////////////////////////////

BOOL CDM_999999MH_001::OnTestExit( void )
{
    return TRUE;
}

//////////////////////////////////////////////////////////////////////////////
//                                                                          //
//  The OnTestStartup() function is called before each test-run to          //
//  initialize any program variables or system resources that might need to //
//  be reset each time the test is run as opposed to only at the time of    //
//  program entry as in the OnTestInit() routine. This function will be     //
//  invoked prior to calling the first function in the progflow structure.  //
//                                                                          //
//////////////////////////////////////////////////////////////////////////////

BOOL CDM_999999MH_001::OnTestStartup( void )
{
    etsprintf( "DUT Socket Power ON\r" );

	Post_Cont = Post_Sup = Post_Scan = false;

	drv.StartTimer();

	gprclear();

	userMap.reset();
	userspiMap.reset();

	trimMap.reset();
	eeMap.reset();
	tmMap.reset();

	Get_Hardware_SN( false );

	// May not neeed this...
	//Initialize_Hardware();

	//lwait( 2000 MS );	//For loop 

#ifdef METER_PROGRAM
	reportWaitTimes( false, true, 0 );
	reportMeasureTimes( false, true );
	reportNumberDatalogs( false, true );
	reportSerialAccess( ACCESS_NONE, false, true );	// R/W, Report, Init
#endif

	//////////////////////////////////////////////////////////////////////////
	// Returning FALSE will abort Program flow execution and return to
	// Test/Quit prompt.
	//


    //////////////////////////////////////////////////////////////////////////
    // Returning FALSE will abort Program flow execution and return to
    // Test/Quit prompt.
    //
    return TRUE;
}

//////////////////////////////////////////////////////////////////////////////
//                                                                          //
//  The OnTestCompletion() function is called after each test-run to        //
//  re-initialize any program variables or system resources that might need //
//  to be reset after each test suite is run This function will be invoked  //
//  after to calling the last function in the progflow structure.           //
//                                                                          //
//////////////////////////////////////////////////////////////////////////////

BOOL CDM_999999MH_001::OnTestCompletion( void )
{
	Post_Cont = Post_Sup = Post_Scan = false;

	qmsset( 0, QMS_OFF, QMS_10KHZ );
	qmsset( 1, QMS_OFF, QMS_10KHZ );
	qmsset( 2, QMS_OFF, QMS_10KHZ );
	qmsset( 3, QMS_OFF, QMS_10KHZ );

	int check = configcheck( CONFIG_APU12_PIN, 48 );	// if the first APU is there, assume the site has resources
		
	if( check != 0 )
	{
		qmsset( 4, QMS_OFF, QMS_10KHZ );
		qmsset( 5, QMS_OFF, QMS_10KHZ );
		qmsset( 6, QMS_OFF, QMS_10KHZ );
		qmsset( 7, QMS_OFF, QMS_10KHZ );
	}

	SetTestNumber( 999 );		// Indicate end-of-test as test/subtest portion in case "shutdown()" needs it
	SetSubTestNumber( 999 );
	shutdown( MS_ALL );			// Use all-resource groups (that are still enabled) for "normal" shutdown
	
	// Set the DPIN clock back to 10MHz
	dpinperiod((int)(MASTER_CLOCK_FREQ_50MHZ/(FREQ_10MHZ))); //50KHz

	if( GetUserSwitch( PROBE_GRnR ) )	//for Probe GRNR
	{
		gage_exec_cnt++;
		if( gage_exec_cnt%3==0 )
		{	
			drv.Bin();
			if(Handler2Use == TALOS2)
               lwait( 100 MSEC);

		}	
	}
	else
	{
		drv.Bin();
		if(Handler2Use == TALOS2)
               lwait( 100 MSEC);
	}	

#ifdef METER_PROGRAM
	reportWaitTimes( true, false, 0 );
	reportMeasureTimes( true, false);
	reportNumberDatalogs( true, false );
	reportSerialAccess( ACCESS_NONE, true );	// R/W, Report, Init
#endif

    // etsprintf( "DUT Socket Power OFF\n" );

    return TRUE;
}

//////////////////////////////////////////////////////////////////////////////
//                                                                          //
//  The OnLogData() function is called During a call to the LogData(),      //
//  msLogData() and msLogDataAll() functions.                               //
//                                                                          //
//////////////////////////////////////////////////////////////////////////////

BOOL CDM_999999MH_001::OnLogData( void )
{
	int PassFail;
	int tnum = SetTestNumber(-1), sbtnum = SetSubTestNumber(-1);

	if ((PassFail = GetTestMainVariable(PASSFAIL)) == 2)
	{
		int			alarm_status = 0,
					alarm_stat_bool,
					alarm_pin_num = 99,
					alarm_boardID,
					alarm_mode		=	0,		// Don't clear the alarm
					alarm_str_size	=	8,
					idx;
		ALARM_STR	alarms[8];

		char		alarm_message[BUFSIZ],
					alarm_message2[BUFSIZ];

		// Check the number of alarms present - this code will handle up to alarm_str_size alarms
		if( drv.is_online )
			alarm_status = alarmstat(alarm_mode, alarms, alarm_str_size);

		// Get each alarm and print it to the screen
		for(idx=0; idx<alarm_status; idx++)
		{
			// Determine why the resource alarmed...
			if (alarm_stat_bool = alarms[idx].alarm & ALARM_OSCDETECT)
				sprintf_s(alarm_message, "T%d.%d: OSC Detect Alarm ", tnum, sbtnum );
			else if (alarm_stat_bool = alarms[idx].alarm & ALARM_KELVINLO)
				sprintf_s(alarm_message, "T%d.%d: Low Kelvin Alarm ", tnum, sbtnum );
			else if (alarm_stat_bool = alarms[idx].alarm & ALARM_KELVINHI)
				sprintf_s(alarm_message, "T%d.%d: High Kelvin Alarm ", tnum, sbtnum );
			else if (alarm_stat_bool = alarms[idx].alarm & ALARM_HARDILO)
				sprintf_s(alarm_message, "T%d.%d: Hard Current Low Alarm ", tnum, sbtnum );
			else if (alarm_stat_bool = alarms[idx].alarm & ALARM_HARDIHI)
				sprintf_s(alarm_message, "T%d.%d: Hard Current High Alarm ", tnum, sbtnum );
			else if (alarm_stat_bool = alarms[idx].alarm & ALARM_CLAMPLO)
				sprintf_s(alarm_message, "T%d.%d: Low Clamp Alarm ", tnum, sbtnum );
			else if (alarm_stat_bool = alarms[idx].alarm & ALARM_CLAMPHI)
				sprintf_s(alarm_message, "T%d.%d: High Clamp Alarm ", tnum, sbtnum );
			else if (alarm_stat_bool = alarms[idx].alarm & ALARM_SOALO)
				sprintf_s(alarm_message, "T%d.%d: Safe Operating Area Low Alarm ", tnum, sbtnum );
			else if (alarm_stat_bool = alarms[idx].alarm & ALARM_SOAHI)
				sprintf_s(alarm_message, "T%d.%d: Safe Operating Area High Alarm ", tnum, sbtnum );
			else if (alarm_stat_bool = alarms[idx].alarm & ALARM_FATALERRBIT)
				sprintf_s(alarm_message, "T%d.%d: Fatal Error Alarm ", tnum, sbtnum );
			else if (alarm_stat_bool = alarms[idx].alarm & ALARM_MCUTIMEOUT)
				sprintf_s(alarm_message, "T%d.%d: MCU Timeout Alarm ", tnum, sbtnum );
			else if (alarm_stat_bool = alarms[idx].alarm & ALARM_HEATSINKTEMP)
				sprintf_s(alarm_message, "T%d.%d: Heat Sink Temperature Alarm ", tnum, sbtnum );
			else if (alarm_stat_bool = alarms[idx].alarm & ALARM_AMBIENTTEMP)
				sprintf_s(alarm_message, "T%d.%d: Ambient Temperature Alarm ", tnum, sbtnum );
			else if (alarm_stat_bool = alarms[idx].alarm & ALARM_CAPDROOP)
				sprintf_s(alarm_message, "T%d.%d: Cap Droop Alarm ", tnum, sbtnum );
			else if (alarm_stat_bool = alarms[idx].alarm & ALARM_OVERRANGELO)
				sprintf_s(alarm_message, "T%d.%d: Low Over Range Alarm ", tnum, sbtnum );
			else if (alarm_stat_bool = alarms[idx].alarm & ALARM_OVERRANGEHI)
				sprintf_s(alarm_message, "T%d.%d: High Over Range Alarm ", tnum, sbtnum );
			else if (alarm_stat_bool = alarms[idx].alarm & ALARM_VOUTERR)
				sprintf_s(alarm_message, "T%d.%d: High Over Range Alarm ", tnum, sbtnum );
			else if (alarm_stat_bool = alarms[idx].alarm & ALARM_RCVMIDBAND)		// No idea what this is
				sprintf_s(alarm_message, "T%d.%d: RCVMIDBAND Alarm ", tnum, sbtnum );
			else if (alarm_stat_bool = alarms[idx].alarm & ALARM_RCVBADSTATE)		// No idea what this is
				sprintf_s(alarm_message, "T%d.%d: RCVBADSTATE Alarm ", tnum, sbtnum );
			else if (alarm_stat_bool = alarms[idx].alarm & ALARM_OVERVOLTAGE)
				sprintf_s(alarm_message, "T%d.%d: Over Voltage Alarm ", tnum, sbtnum );

			// Determine which board alarmed...
			alarm_boardID=alarms[idx].boardID;
			switch (alarm_boardID)
			{
			//	case 123:
			//		strcat(alarm_message, "on Resource: FSS ");
			//		break;
			//	case 19:
			//		strcat(alarm_message, "on Resource: QMS ");
			//		break;
			//	case 21:
			//		strcat(alarm_message, "on Resource: WCU ");
			//		break;
				case 160:
					strcat_s(alarm_message, "on Resource: SPU " );
					break;
				case 149:
					strcat_s(alarm_message, "on Resource: APU " );
					break;
				case 210:
					strcat_s(alarm_message, "on Resource: APU-12 " );
					break;
				case 125:
					strcat_s(alarm_message, "on Resource: QMS " );
					break;
				case 150:
					strcat_s(alarm_message, "on Resource: MPU " );
					break;
				case 200:
					strcat_s(alarm_message, "on Resource: DPU-16 " );
					break;
				default:
					strcat_s(alarm_message, "on Resource: UNKNOWN");
					break;
			}

			// This is the pin number
			alarm_pin_num=alarms[idx].num;
			if (alarm_pin_num==0)
				int foo=0;
			sprintf_s(alarm_message2, "%d\n", alarm_pin_num);
			strcat_s(alarm_message, alarm_message2);

			// Now dump the message to the screen
			etsSetTextColor( ERROR_COLOR );
			etsprintf("%s", alarm_message);
			etsSetTextColor( TEXT_COLOR );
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

#ifdef METER_PROGRAM
	reportNumberDatalogs(false, false);
#endif

    return TRUE;
}

//////////////////////////////////////////////////////////////////////////////
//                                                                          //
//  The OnFailSite() function is called During a call to the msFailSite()   //
//  to enable the user to turn off and invalidate a particular site         //
//                                                                          //
//////////////////////////////////////////////////////////////////////////////

BOOL CDM_999999MH_001::OnFailSite( int site )
{
    return shutdown( site );
}

//////////////////////////////////////////////////////////////////////////////
//                                                                          //
//  The OnSot() function is called while waiting for a valid SOT            //
//  signal either from the Operator Box, Handler, or user interface.        //
//  SotValue contains the SOT event.                                        //
//                                                                          //
//    -2  =   Handler signaled SOT                                          //
//    -1  =   Operator Box SOT switch Pressed                               //
//    'T' =   Key Board 'T'/ or Test Button Pressed                         //
//    'Q' =   Key Board 'Q'/ or Quit Button Pressed                         //
//    F1_KEY - F5_KEY  = special Test Key/Button Pressed                    //
//    F6_KEY - F10_KEY = Datalog Mode/Binning Summary State                 //
//                       Change requested                                   //
//                                                                          //
//  The SotValue is the virtual key code of the key                         //
//  hit on the keyboard (NOT ASCII CODE). When trapping specific            //
//  key hits, use the windows defines for the virtual key codes. These      //
//  defines are: (alpha codes A thru Z)   VK_A, VK_B, ..., VK_Z             //
//               (numeric codes 0 thru 9) VK_0, VK_1, ..., VK_9             //
//               (function key codes F1 - F12) F1_KEY, F2_KEY, ..., F12_KEY //
//                                                                          //
//  Upon return from this function, the TestMain Framework will take action //
//  on the SotValue.                                                        //
//                                                                          //
//////////////////////////////////////////////////////////////////////////////

int CDM_999999MH_001::OnSot(int SotValue)
{
	//LBC:
	if( !diag.BoardDiags )
		SotValue =  drv.GetSot(SotValue);
	else
		SotValue = diag.BoardDiagnostic_SOT(SotValue);

    return SotValue;
}

//////////////////////////////////////////////////////////////////////////////
//                                                                          //
//  The OnUtilError function is called in response to an ETS Utility        //
//  error. The ETS Utility Error Number is passed in to the user so         //
//  certain errors can be trapped.                                          //
//                                                                          //
//  Returning TRUE will pass the error into the ETS Message Handler         //
//  program, and returning FALSE will direct the Message Handler to ignore  //
//  the error.                                                              //
//                                                                          //
//////////////////////////////////////////////////////////////////////////////

BOOL CDM_999999MH_001::OnUtilError(int errnum)
{
	int ignoreList[] = {1627};	// 1627 = TDR file not found or invalid


	for( int i = 0; i < _countof(ignoreList); ++i )
		if( errnum == ignoreList[i] )
			return FALSE;

	char err[BUFSIZ];
	unsigned int tno = GetTestMainVariable( TEST_NUMBER ), sbtno = GetTestMainVariable( SUBTEST_NUMBER );

	get_err_msg( errnum, err, sizeof(err) );
	etsSetTextColor( ERROR_COLOR );
	if( tno == 1 && sbtno == 0 )
		etsprintf( "UTIL ERROR trapped prior to ProgFlow:\n%s\n", err );
	else
		etsprintf( "UTIL ERROR trapped after:\nT%d.%d: %s\n", tno, sbtno, err );
	etsSetTextColor( TEXT_COLOR );

    return TRUE;
}

//////////////////////////////////////////////////////////////////////////////
//                                                                          //
//  This function will automatically be called each time the interlock is   //
//  check by the Test Executive. The interlock is checked before each DUT   //
//  tested, before the call to the user's OnTestStartup() routine. The      //
//  intlocks parameter passed in is a bitmapped value containing the state  //
//  of all interlocks in the ETS Test head.                                 //
//                                                                          //
//  Returning TRUE will pass the interlock check. Returning FALSE will fail  //
//  the interlock check. If the intlocks variable is non-zero the return    //
//  value has no effect. If the interlock check fails, the DUT will not be  //
//  tested.                                                                 //
//                                                                          //
//////////////////////////////////////////////////////////////////////////////

BOOL CDM_999999MH_001::OnInterlock(ULONG intlocks)
{
    return TRUE;
}

/*****************************************************************************
*                                                                            *
*                          Local (module) functions                          *
*                   User Specific Application Code Follows                   *
*                                                                            *
*****************************************************************************/

//////////////////////////////////////////////////////////////////////////////
//                                                                          //
// ---------------------------[ Test Functions ]--------------------------- //
// The functions defined here are the building-blocks of the test program.  //
// Executed as ordered by the Program Flow structure array, each returns a  //
// status of SUCCESS (0) or FAILURE (-1) to indicate to the summary system  //
// whether the DUT passed each test (as controlled by the 'STOP_ON_FAIL'    //
// global switch).                                                          //
//                                                                          //
// Any (floating-point) data that is to be recorded by the datalog system   //
// is logged to, in calling-sequence order, via LogData() or msLogData()    //
// (for multisite applications) function calls.                             //
//                                                                          //
//  The function 'etsprintf()' is used to write to the TestMain Console     //
//  window. the syntax of etsprintf() is identical to C's printf(). This    //
//  function should be used if wanting to print to screen inside of test    //
//  program.                                                                //
//                                                                          //
//////////////////////////////////////////////////////////////////////////////

// Test Function: UserTest
//ETS_PRGFLOW_FUNC UserTest( int DSIndex, LPCTSTR TestLabel )
//{
//    etsprintf("This is the User's Test\n");
//    return SUCCESS;
//} // END_ETS_PRGFLOW_FUNC

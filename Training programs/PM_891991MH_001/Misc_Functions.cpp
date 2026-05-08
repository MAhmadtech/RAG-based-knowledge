#include	"includes.h"

/*==========================================================================
FUNCTION:		Operator_Dialog_and_Pds_Init()
				
DESCRIPTION		run the operator pop up panels and load the pds datasheet

CREATED: 		09/19/02, L. Ziegler	
				
STATUS: 		
===========================================================================*/
void Operator_Dialog_and_Pds_Init()
{
	location = drv.SelectTestFloor(PACKAGETEST,true);
	std::string Dev = drv.Get_Entry("ALG_DEVICE");

	char	instructions[60];
	//char	*dut_option[]			= { "949181" };
	char	*dut_option[]			= { "891991" };
	char	*temp_option[]			= { "25", "-42", "152"};
	char	*temp_option_prb[]		= { "25", "-40"};
	//char	*ft_limits[]			= { "Final Test Limits", "CI Limits"};
	char	*ft_limits[]			= { "6400 HOT TEST 1ST PASS", "6405 CI-INLINE HOT TEST 1ST PASS", "6200 AMBIENT 1ST PASS", "6205 CI-INLINE AMBIENT 1ST PASS", "6600 COLD TEST 1ST PASS - Safe Launch", "6600 COLD TEST 1ST PASS"};
	char	*probe_options[]		= { "Pre-Bake", "Post-Bake" };
	char	*cas_option[]			= { "JPA20225", "JPA20222", "EVG20227", "EVG20226" };		 // 891991 JP CAS
	BOOL	retry		= FALSE;
	int		retval;
	char	message[350], temp[100];
	HANDLER		mask[4];
	data_packet	configuration_data;
	
	//LOG HEADER
	char	TestPhase[1000];
	char /*prodMode[100],prodFlow[100], dscMode[100],testMode[100], */ tempMode[100],  locMode[100], casMode[100];

	//FTL
	bool	FTL_mask[FTL_LENGTH];
	int		dl_skip=9;
	char	*FTL_desc[FTL_LENGTH];
	char	*FTL_units[FTL_LENGTH];	
	double	FTL_UL[FTL_LENGTH];
	double	FTL_LL[FTL_LENGTH];
	
	int Integers[] = {0}, 
	CAS_list[] = { 	20225, 20222, 20227, 20226 }; //EV only CASs on this line only. 
										  
	int		ProductCheck=0,
			CAS_Num=0;

	char	*InputDescription[] = {"CAS Number ="};
	BOOL	CAS_retry = FALSE;



	SetTestMainVariable		( CONVERTUNITS, FALSE);
	SetDlogSort				( BY_PROGFLOW	);
	
	do
	{
		/////////////////////////////////////////////////////////////////////////////
		//	LOCATION
		/////////////////////////////////////////////////////////////////////////////
		//location = drv.SelectTestFloor();

		if( location == PROBETEST )
		{
			mask[0] = HANDTEST;
			mask[1] = TELP8GPIB;

			configuration_data = drv.Configure_popups(	dut_option,			sizeof(dut_option)/sizeof(char*),
														NULL,				0,
														NULL,				0,
														NULL,				0,
														mask,				2,
														temp_option_prb,	sizeof(temp_option_prb) / sizeof(char*),
														probe_options,		sizeof(probe_options) / sizeof(char*) );

			Handler2Use = configuration_data.Select_Handler_Option;
			probe_pass = (PROBE_PASS) configuration_data.Select_Operation_Option;
			//probe_pass = (PROBE_PASS) configuration_data.Select_Pass_Option;	//AD103
			temperature = (TEMPER) configuration_data.Select_Temp_Option;
			limits = FT_LIMITS;
			cas = A891991_3_JP;

			if( probe_pass == POSTBAKE && temperature == COLD)
				temperature = ROOM;	//override temperature if the wrong one was choosen at post bake
		}
		
		if (location == PACKAGETEST)
		{
			mask[0] = HANDTEST;
			mask[1] = RASCO2000;
			mask[2] = MT9510;
			//mask[3] = TALOS1;
			//mask[2] = RASCO2000TTL;	//Remove TTL.
			
			configuration_data = drv.Configure_popups(	dut_option,			sizeof(dut_option)/sizeof(char*),
														NULL,				0,
														cas_option,			sizeof(cas_option)/sizeof(char*),
														NULL,				0,
														mask,				3,	//3, //Remove TTL.	
														temp_option,		sizeof(temp_option) / sizeof(char*),
														ft_limits,			sizeof(ft_limits) / sizeof(char*) );

			temperature = (TEMPER) configuration_data.Select_Temp_Option;
			limits	= (TESTLIMITS) configuration_data.Select_Operation_Option;
			//limits	= (TESTLIMITS) configuration_data.Select_Pass_Option; //AD103
			Handler2Use = configuration_data.Select_Handler_Option;
			cas = (CAS) configuration_data.Select_CAS_Option;
		}

		//if(Dev=="")
		//{
		//CAS_Num = PopupIntegerDialog("Re-Entry of CAS Number", InputDescription, Integers, 1, "Please refer to latest Setup Sheet for CAS Number" );
		//
		//if(CAS_list[cas] == Integers[0])
		//	{
		//		CAS_retry = FALSE;
		//	}
		//	else
		//	{
		//		char device_message[200];
		//		sprintf( device_message, "Cas Entry incorrect.\nCas Selected to Test = %i\nCas Entered to Test = %i", CAS_list[cas], Integers[0]);
		//		etsMessageBox( device_message, MB_OK );
		//		CAS_retry = TRUE;
		//	}

		//}
		/*if( cas == A891991_3 )
			VIO_setting = VIO_3p3V;
		else
			VIO_setting = VIO_5p0V;*/

		if (limits == 2 || limits == 4)
			limits = FT_LIMITS;
		else if (limits == 3 || limits == 5)
			limits = CI_LIMITS;

		if( cas == A891991_3_JP )
			sprintf( message, "CAS = 20225 - 891991-3" );
		else if( cas == A891991_5_JP )
			sprintf( message, "CAS = 20222 - 891991-5" );
		else if( cas == A891991_3_EV )
			sprintf( message, "CAS = 20227 - 891991-3" );
		else if( cas == A891991_5_EV )
			sprintf( message, "CAS = 20226 - 891991-5" );
		else
			sprintf( message, "CAS = ????" );

		sprintf_s( casMode, message);		
		strcat_s( message, "\n");	

		if( temperature == COLD )
			sprintf( temp, "Temperature = Cold -40C" );
		else if ( temperature == HOT )
			sprintf( temp, "Temperature = Hot 152" );
		else 
			sprintf( temp, "Temperature = Ambient" );

		sprintf_s( tempMode, temp);
		strcat_s( temp, "\n");	
		strcat_s( message, temp);	

		if ( limits == FT_LIMITS )
			sprintf( temp, "Limits = FT Limits" );
		else 
			sprintf( temp, "Limits = CI Limits" );

		sprintf_s( locMode, temp);
		strcat_s( temp, "\n");	
		strcat_s( message, temp);	

		//if( location == PROBETEST )
		//	sprintf( temp, "Location = Probe \n" );
		//else
		//{
			if( cas == A891991_3_JP || cas == A891991_5_JP)
				sprintf( temp, "Location = Package \nPackage = 48-JP \n" );
			else
				sprintf( temp, "Location = Package \nPackage = 48-EV \n" );
		//}	
		strcat_s( message, temp);	

		if( Handler2Use == RASCO2000)//MT9510 )
			sprintf( temp, "Handler = RASCO2000 \n" );//MT9510
		else if( Handler2Use == MT9510 )
			sprintf( temp, "Handler = MT9510 \n");
//		else if ( Handler2Use == RASCO2000TTL )
//			sprintf( temp, "Handler = RASCO2000TTL \n" );	//Remove TTL
		else if ( Handler2Use == TELP8GPIB )
			sprintf( temp, "Handler = TelP8\\Precio GPIB \n" );
		else 
			sprintf( temp, "Handler = Handsocket \n" );

		strcat_s( message, temp);
		sprintf_s( temp, "\n Is this correct? \n" );

		strcat_s( message, temp);	

		if(Dev=="")
		{

		retval = etsMessageBox( message, MB_YESNO );
		}
		else
		{
		retval=IDYES;
		}
		if( retval == IDYES )
			retry = FALSE;
		else
			retry = TRUE;
		}
		while( retry /*|| CAS_retry*/);
		
	/////////////////////////////////////////////////////////////////////////////
	//	TEMPERATURE
	/////////////////////////////////////////////////////////////////////////////

	//if( location == PROBETEST )
	//{
	//	if( temperature == ROOM )
	//	{
	//		msLogResultInit	( TestNmbr, SubTestNmbr, DLogDesc, DFormat, Room_Probe_LoLim,		Room_Probe_HiLim,	Units, LoFBin, HiFBin );
	//		sprintf( instructions, "Ambient Probe " );
	//	}
	//	else
	//	{
	//		msLogResultInit	( TestNmbr, SubTestNmbr, DLogDesc, DFormat, Cold_Probe_LoLim,		Cold_Probe_HiLim,	Units, LoFBin, HiFBin );
	//		sprintf( instructions, "Cold Probe " );
	//	}
	//}
	//else
	//{
		if(limits != CI_LIMITS)
		{
			if (temperature == ROOM)
				msLogResultInit	( TestNmbr, SubTestNmbr, DLogDesc, DFormat, Room_FT_LoLim,		Room_FT_HiLim,		Units, LoFBin, HiFBin );				
			else if (temperature == HOT	 )
				msLogResultInit	( TestNmbr, SubTestNmbr, DLogDesc, DFormat, Hot_FT_LoLim,		Hot_FT_HiLim,		Units, LoFBin, HiFBin );
			else if (temperature == COLD ) 
				msLogResultInit	( TestNmbr, SubTestNmbr, DLogDesc, DFormat, Cold_FT_LoLim,		Cold_FT_HiLim,		Units, LoFBin, HiFBin );
		}
		// Limits = CI Limits
		else
		{
			if (temperature == ROOM ) 
				msLogResultInit	( TestNmbr, SubTestNmbr, DLogDesc, DFormat, Room_CI_LoLim,		Room_CI_HiLim,		Units, LoFBin, HiFBin );
			else if (temperature == HOT  ) 
				msLogResultInit	( TestNmbr, SubTestNmbr, DLogDesc, DFormat, Hot_CI_LoLim,		Hot_CI_HiLim,		Units, LoFBin, HiFBin );
			else if (temperature == COLD ) 
				msLogResultInit	( TestNmbr, SubTestNmbr, DLogDesc, DFormat, Cold_CI_LoLim,		Cold_CI_HiLim,		Units, LoFBin, HiFBin );
		}
//	}
	
	
	if( cas == A891991_3_JP || cas == A891991_3_EV )
		sprintf( instructions, "891991-3" );
	else if( cas == A891991_5_JP || cas == A891991_5_EV )
		sprintf( instructions, "891991-5" );
	else
		sprintf( instructions, "????" );
	

	if( location == PROBETEST )
		strcat( instructions, "     Probe ");
	else if( cas == A891991_5_JP || cas == A891991_3_JP )
		strcat( instructions, "     48-JP ");
	else if( cas == A891991_5_EV || cas == A891991_3_EV )
		strcat( instructions, "     48-EV ");

	if( temperature == COLD )
		strcat( instructions, "     COLD ");		
	else if ( temperature == HOT )
		strcat( instructions, "     HOT ");		
	else 
		strcat( instructions, "     AMBIENT ");	

	if ( limits == FT_LIMITS && location == PACKAGETEST )
		strcat( instructions, "     FT Limits" );
	else if ( limits == CI_LIMITS && location == PACKAGETEST )
		strcat( instructions, "     CI Limits" );

	if( temperature == HOT )
	{
		V_TM = 7.8;
	}
	else 
	{
		V_TM = 7.0;
	}

	// Added FTL code for Hot or Cold probe or whatever we're doing this week....
	if( location==PROBETEST )
	{
		for(int i = 0; i < FTL_LENGTH; i++)
		{
			FTL_desc[i] = DLogDesc[i];
			FTL_units[i] = Units[i];
			if	(temperature == COLD)
			{
				FTL_LL[i] = Cold_Probe_LoLim[i];
				FTL_UL[i] = Cold_Probe_HiLim[i];
			}
			else
			{
				FTL_LL[i] = Room_Probe_LoLim[i];
				FTL_UL[i] = Room_Probe_HiLim[i];
			}
			
			// Skip some tests....
			switch( i )
			{
				case 0:		//Hardware EEPROM testing
				case 1:		//Hardware EEPROM testing
				case 2:		//Hardware EEPROM testing
				case 3:		//Hardware EEPROM testing
				case 4:		//Hardware EEPROM testing
				case 5:		//Hardware EEPROM testing
				case 6:		//Hardware EEPROM testing
				case 7:		//Hardware EEPROM testing
				case 9:
				case 8:		//Hardware EEPROM testing
				case 10:	//OS_PRE_49_EPAD_FI
				case 12:	//OS_PRE_7_VBB_FV
				case 14:	//OS_PRE_8_VBRG_FV
				case 15:
					FTL_mask[i]=false;
					break;
				case 11:	//OS_PRE_7_VBB_FI
				default:
					FTL_mask[i]=true;
					break;
			}
		}
		drv.Initialize_FTL(FTL_desc, FTL_UL, FTL_LL, FTL_units, FTL_mask, /*FTL_*/NUM_SITES, FTL_LENGTH, FTL_continuity, EEPROM_PRB.readback_TED, EEPROM_PRB.readback_SN_num_char, PRINT_ALL ); 
	}
	//// ... FTL stuff

	drv.Initialize();

	drv.Immediate_EEPROM_Reset( FALSE, TRUE, "891991", "NA" );
	Get_Hardware_SN(TRUE);
	
	SetOperatorInstruction( 1, instructions);

	//LOG HEADER
	sprintf( TestPhase, "%s, %s, %s", casMode, locMode, tempMode);
	LogHeader(TestPhase);
	SetTestMainVariable( PC_STEP, TestPhase );

}	// End of Operator_Dialog_and_Pds_Init()


/*===========================================================================
FUNCTION:		Initialize_Hardware()

DESCRIPTION:	Setup at job load time

CREATED:		29 Aug 2011 DKatz

STATUS:			complete
===========================================================================*/
void Initialize_Hardware()
{
	qmsset		( -1, QMS_OFF, QMS_400KHZ );
    matsiteclr( -1);
	hcmuxclr();
	cbita_open( 0xffff );
	cbitb_open( 0xffff );
	cbitc_open( 0xffff );
	cbitd_open( 0xffff );
	cbitclose(63);
	gprclear();
}	// End of Initialize_Hardware()


/*==========================================================================
FUNCTION:		Get_Hardware_SN()
				
DESCRIPTION		The purpose of this function is setup the Allegrodriver to 
				read the serial numbers for the probe card, DIB and MT9510
				DUT card. NOTE: This function can only be called after the 
				test location and handler is chosen.

CREATED: 		06/8/04, J. Butland
				
STATUS: 		
===========================================================================*/
BOOL Get_Hardware_SN(bool first_check)
{

	if (location==PROBETEST)
	{
		EEPROM_UPIB = drv.Immediate_EEPROM_Read( "840793", "UPIB_TED", -1, first_check, -1 );	
		EEPROM_PRB = drv.Immediate_EEPROM_Read( "0004018", "PRB_TED", -1, first_check, 1 );
	}
	else
	{
		if( cas == A891991_3_EV || cas == A891991_5_EV )
			EEPROM_FT = drv.Immediate_EEPROM_Read( "0004233", "PIB_TED", -1, first_check, -1 );		//4918 EV
		else
			EEPROM_FT = drv.Immediate_EEPROM_Read( "0003967", "PIB_TED", -1, first_check, -1 );		//4918JP
	}

	return TRUE;
}


/*===========================================================================
FUNCTION:		Plot_Options_Init()

DESCRIPTION:	

CREATED:		

STATUS:		
===========================================================================*/
void Plot_Options_Init() 
{
	SetGlobalSwitchName		( GP1, "Hot Trim Only");
	SetGlobalSwitchName		( GP2, "Characterization");				//SetGlobalSwitchName		( GP2, "Get Diag 0C Voltage");
	SetGlobalSwitchName		( GP3, "Get Diag 25C Voltage");
	SetGlobalSwitchName		( GP4, "Create Unique ID");
	SetGlobalSwitchName		( GP5, "Loop Delay" );
	SetGlobalSwitchName		( GP6, "Plot Graphs" );
	SetGlobalSwitchName		( GP7, "AVC" );
	SetGlobalSwitchName		( GP8, "Blind Build" );
	SetGlobalSwitchName		( GP9, "Hot and Room Trim");
	SetGlobalSwitchName		( GP10, "Auto Insertion Counter");
	for( int idx = 0; idx < MAX_PLOTS; idx++)							// initialize the plots array
		which_plots[idx] = OFF;
}


/*===========================================================================
FUNCTION:		plot_options()

DESCRIPTION:	Allows user to display selected plots. When adding a new 
				menu item see the sections designated "next item here"

CREATED:		05/23/01, N. Rosselli, D. Sedzikowski
Revisions:		11/02/01, SAC
					- Change name to follow this project's naming convention (Changed caps).
					- Changed the Bool to int, TRUE to HAPPY. Again to follow this project's conventions 
					- Added the ability to turn off or unselect the plots 

STATUS:			Complete
===========================================================================*/
int Plot_Options() 
{
	int retval;

	char *Description[] =	 {	"Supply Currents",
								"Bootstrap",
								"Vreg",
								"BEMF comparators",
								"Input Thresholds",
								"Undervoltage",
								"Open Load",
								"TSD",
								"Sense Amps",
								"RDSon",
								"Register",
								"Charge Pump",
								"Input Leakage",
								"Oscillator trim",
								"Bandgap trim"
								/*
								"next item here"*/};

	retval = PopupSwitchDialog(	"PLOTTING OPTIONS",
								Description,
								which_plots,
								MAX_PLOTS,
								"Please select the desired plotting option(s).");

	while (retval == IDCANCEL) 
	{	// The user closed the dialog window by using the system button in the 
		// upper right corner of the window.  The array of booleans does not get 
		// updated unless the OK button is hit.

		retval = PopupSwitchDialog(	"PLOTTING OPTIONS",
									Description,
									which_plots,
									MAX_PLOTS,
									"Must exit using OK button" );
	}	// End of while (ret...

//	if (which_plots[V_IN_PLOTS])
//		In_Thresh_PlotOptions();
//	if (which_plots[GD_Plots])
//		GateDrive_PlotOptions();
//	if (which_plots[UVLO_Plots])
//		VbbUVLOPlotOptions();
//	if (which_plots[VREG5_UVLO_Plots])
//		Vreg5UVLOPlotOptions();
//	if (which_plots[Charge_Pump_Plots])
//		CPumpPlotOptions();

	return retval;
}

/*===========================================================================
FUNCTION:		Plot_Options_Cleared()

DESCRIPTION:	This function clears all the plot function flags.	
				This funtions called when the GP1 switch is uncheck

CREATED:		11/02/01, SAC
Revisions:

STATUS:			Complete
===========================================================================*/
void Plot_Options_Cleared()
{
	for( int idx = 0; idx < MAX_PLOTS; idx++)
		which_plots[idx] = OFF;
}


/*==========================================================================
FUNCTION:			set_alarms()
				
DESCRIPTION:		Sets up the alarms
===========================================================================*/
void set_alarms()
{
	alarmset( ALARM_ALL, ON );
	alarmset( ALARM_TEMPERATURE, OFF );	// keep APU12 temperature alarm off 
}



/************************************************************************
*	This function will take three double values, find the min and max	*
*	and return the differnce between them								*
*																		*
*************************************************************************/
double T_Diff(double A, double B, double C)
{
	double min, max;

	if (A > B)				// Is A greater than B
	{
		if (A > C )			// Yes!! Then is A greater than C
		{
			if (B < C )		// Yes!! Then is B less than C
			{
				max = A ;	// Yes!! Therefore, the highest number is A and the lowest number is B
				min = B ;		
			}
			else			// Nooo!! B is not less than C and A is still larger than B
			{
				max = A ;	// Therefore, A is the highest and C is the lowest
				min = C ;
			}
		}
		else				// No, C is greater than A
		{
			max = C ;		// and since A is greater than B, C is the maximum number 
			min = B;		// and B is the lowest number.
		}
	}
	else					// B is greater than A
	{
		if (B > C)			// Is B greater than C
		{
			if (A < C)		// Yes!! Then is A less than C
			{
				max = B ;	// Yes!!  Then B is the largest number
				min = A ;	// and A is the smallest number
			}
			else			// NO! A is greater than C and B is the greatest of all
			{
				max = B ;	// So, B the grand and C is bland
				min = C ;
			}
		}
		else				// No Way!!  C is bigger than B and B is bigger than A
		{
			max = C ;		// In conclusion, using nothing but the facts, it could be surmised, without a shadow of a doubt, in the grandest of all things, with the luster and bluster of all things bald and hairy, it is shown that it can only be
			min = A ;		// C is the biggest and A is the tiniest!!
		}
	}

	return (max - min);		// Subtract and return
}

void FTL_continuity()
{
	int				i,site;
	int				FTL_index = 0,		// pointer in FTL routine
					dlog_index = 0;		// pointer for datasheet
	double			icont		= -1.0,	
					r_dpin		= 0.0499; // K ohms to multiply by mA
	RESULTS_STR		//AGND_results[NUM_SITES], 
					VBB_results[NUM_SITES], 
					VBRG_results[NUM_SITES],
					APU_ALL_LV_results[NUM_SITES*12],
					APU_ALL_HV_results[NUM_SITES*12],
					SPU_ALL_results[NUM_SITES*3],
					APU_SxL_ALL_results[NUM_SITES*3],
					DPU_ALL_results[NUM_SITES*13],
					MPU_results[NUM_SITES],
					SDO_results[NUM_SITES];

	alarmset( ALARM_CLAMP, OFF );
	alarmset( ALARM_OVERRANGE, OFF );
	alarmset( ALARM_KELVIN, OFF );
	alarmset( ALARM_TEMPERATURE, OFF );

	apu12kelvinmode( -1, APU12_KELVIN_ON );

	cbitclose( C12_VBRG_to_VBB_or_MTX1 );	//remove VBRG from VBB

	//Check PAD and AGND first

	//cbitclose(	C54_APU_to_LSSB_or_AGND,
	//			C55_DGS_to_AGND_or_PGND);

	dlog_index+=11;
	
	lwait(3 MS );
	
	//apu12set( APU13_LSSB_AGND_GP, APU12_FI, icont, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	//lwait(3 MS );

	//apu12mv( APU13_LSSB_AGND_GP, 21, 11 );
	//groupgetresults( AGND_results, NUM_SITES );
	//msScaleDataAll( 1E3, AGND_results, NUM_SITES );

	///*FTL_*/FOR_EACH_SITE( site )
	//	AGND_results[site].value= -600;
	//
	///*FTL_*/FOR_EACH_SITE(site)
	//	drv.compare( AGND_results[site].value, FTL_index, site, DLogDesc[dlog_index] );
	//FTL_index++;
	//dlog_index+=2;	

	//apu12set( APU13_LSSB_AGND_GP, APU12_FV, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	//apu12set( APU13_LSSB_AGND_GP, APU12_OFF, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );

	cbitopen(	C54_APU_to_LSSB_or_AGND,
				C55_DGS_to_AGND_or_PGND);

	//check contact on VBB with APU
	gprclosem( GPM_UP4_APU_GP );
	lwait(3 MS );

	apu12set( APU23_VBB_VOOS_GP, APU12_FI, icont, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	lwait(3 MS );
	
	apu12mv( APU23_VBB_VOOS_GP, 21, 11 );
	groupgetresults( VBB_results, NUM_SITES );
	/*FTL_*/FOR_EACH_SITE(site)
		drv.compare( VBB_results[site].value, FTL_index, site, DLogDesc[dlog_index] );
	FTL_index++;
	dlog_index+=2;		// skip OS_PRE_7_VBB_FV 

	apu12set( APU23_VBB_VOOS_GP, APU12_FV, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	lwait(3 MS );

	//Run VBRG contact with VBB (APU) ground
	cbitclose( C12_VBRG_to_VBB_or_MTX1 );
	lwait(3 MS);

	maton( MTX_SPU0H_GP, MTX1_VBRG_GP, FALSE );

	lwait(2 MS );
	sp100set( SPU0_MTX_VBRG_UP1_CA_GP, SP_FI, icont, SP_10V, SP_2MA );
	
	lwait(7 MS );
	sp100mv(SPU0_MTX_VBRG_UP1_CA_GP , SP_MV_1X, SP_MI_1X, 21, 11 );
	groupgetresults( VBRG_results, NUM_SITES );
	
	/*FTL_*/FOR_EACH_SITE(site)
		drv.compare( VBRG_results[site].value, FTL_index, site, DLogDesc[dlog_index] );
	FTL_index++;
	dlog_index+=3;		// skip OS_PRE_8_VBRG_FV 

	sp100set( SPU0_MTX_VBRG_UP1_CA_GP, SP_FV, 0.0, SP_10V, SP_2MA );
	lwait(3 MS );

	//Then, tie VBB to VBRG on SPU and force 0V
	sp100set( SPU0_MTX_VBRG_UP1_CA_GP, SP_OFF, 0.0, SP_10V, SP_2MA );
	apu12set( APU23_VBB_VOOS_GP, APU12_OFF, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	
	cbitopen( C12_VBRG_to_VBB_or_MTX1 );
	lwait(3 MS);

	matoff( MTX_SPU0H_GP, MTX1_VBRG_GP, FALSE );
	gpropenm( GPM_UP4_APU_GP );
	lwait(3 MS );
	gprclosem( GPM_UP4_SPU_GP );
	lwait(3 MS );

	sp100set( SPU3_UP4_VBB_S1_GP, SP_FV, 0.0, SP_10V, SP_200MA );

	//Run Contact on other pins (-1mA)

	cbitclose(	C1_APU_to_STR_SDI_SCK_or_CS1M_CS2M_CP2 );

	cbitclose(	C48_DPIN_to_HC_LC,
				C45_DPIN_to_HB_LB,
				C22_DPIN_to_HA_LA,
				C8_DPIN_to_RESET_EN,
				C6_APU_to_RESET_or_CS1O_and_APU_to_EN_or_CS2O,
				C0_APU_to_DIAG_or_CS1P,
				C2_APU_to_Sx,
				C4_APU_to_SDO_or_CS3P,
				C5_APU_to_HA_LA_or_GHA_GLA,
				C31_AMP_INPUTS_to_GND_DIV_or_APU,
				C35_APU_to_SAL_or_CS2P );
	lwait(3 MS);
	cbitclose(	C37_APU_to_SBL_or_CS3O,
				C39_APU_to_SCL_or_CS3M,
				C40_DIAG_to_APU_QMS_or_DPIN,
				C42_APU_to_NC_VOOS,
				C44_DPIN_to_GHx_GLx_CSAMP_or_SAL_SBL_SCL,
				C47_APU_to_SCK_or_CP2,
				C52_APU_to_HB_LB_or_GHB_GLB,
				C53_APU_to_HC_LC_or_GHC_GLC );
	lwait(3 MS);
	gprclosem(	GPM_UP1_SPU_GP,
				GPM_UP2_SPU_GP,
				GPM_UP3_SPU_GP );
	hcmuxon( MPU_HCM3_GP, HCMxD_Relay , HCMUX_RESET_ON, HCMUX_WAIT_OFF );
	lwait(3 MS );
	
	dpinviset( "No_SxL", DPIN_FI, icont, DPIN_10V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );
	apu12set( APU_CONT_ALL_LV_GP, APU12_FI, icont, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	apu12set( APU_CONT_ALL_HV_GP, APU12_FI, -0.26, APU12_30V, APU12_1MA, APU12_PIN_TO_VI );
	sp100set( SPU_CONT_ALL_GP, SP_FI, icont, SP_10V, SP_2MA );
	mpuset( MPU_GP, MPU_FI_LO_CHAN, MPU_10V_4MA, icont/1E3, 5, -5 );
	lwait(3 MS );
	
	sp100mv(SPU_CONT_ALL_GP , SP_MV_1X, SP_MI_1X, 21, 11 );
	groupgetresults( SPU_ALL_results, NUM_SITES*3 );
	for(i=0;i<3;i++)
	{
		/*FTL_*/FOR_EACH_SITE(site)
			drv.compare( SPU_ALL_results[i+(site*3)].value, FTL_index, site, DLogDesc[dlog_index] );
		FTL_index++;
		dlog_index++;
	}

	//CS1O,		CS3O,		CS1P,		CP1,		CS3M,		CS2M,		CS3P,		CS2O,		CS2P,		CS1M,		CP2,		VOOS,	
	apu12mv( APU_CONT_ALL_LV_GP, 21, 11 );
	groupgetresults( APU_ALL_LV_results, NUM_SITES*12 );
	for(i=0;i<12;i++)
	{
		/*FTL_*/FOR_EACH_SITE(site)
			drv.compare( APU_ALL_LV_results[i+(site*12)].value, FTL_index, site, DLogDesc[dlog_index] );
		FTL_index++;
		dlog_index++;
	}

	apu12mv( APU_CONT_ALL_HV_GP, 21, 11 );
	groupgetresults( APU_ALL_HV_results, NUM_SITES*12 );
	for(i=0;i<12;i++)
	{
		/*FTL_*/FOR_EACH_SITE(site)
			drv.compare( APU_ALL_HV_results[i+(site*12)].value, FTL_index, site, DLogDesc[dlog_index] );
		FTL_index++;
		dlog_index++;	
	}

	mpumv( MPU_GP, 21, 11 );
	groupgetresults( MPU_results, NUM_SITES );
	/*FTL_*/FOR_EACH_SITE(site)
		drv.compare( MPU_results[site].value, FTL_index, site, DLogDesc[dlog_index] );
	FTL_index++;
	dlog_index++;	

	dpinmv( "No_SxL", 21, 13.0, MS_ALL );
	groupgetresults( DPU_ALL_results, NUM_SITES*13 );
	/*FTL_*/FOR_EACH_SITE( site )
	{
		for(i=0;i<13;i++)
			DPU_ALL_results[i*NUM_SITES+site].value -= icont*r_dpin;
	}

	//test SDO separately
	apu12set( APU_CONT_ALL_LV_GP, APU12_OFF, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	cbitopen( C4_APU_to_SDO_or_CS3P );
	lwait(3 MS );
	
	apu12set( APU21_SDO_CS3P_GP , APU12_FI, icont, APU12_10V, APU12_1MA);
	lwait(2 MS );
	apu12mv( APU21_SDO_CS3P_GP, 21, 11 );
	groupgetresults( SDO_results, NUM_SITES);

	apu12set( APU21_SDO_CS3P_GP, APU12_OFF, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	
	FOR_EACH_SITE(site)
	{
		DPU_ALL_results[16+site].value = SDO_results[site].value;
	}

	for(i=0;i<13;i++)
	{
		/*FTL_*/FOR_EACH_SITE(site)
			drv.compare( DPU_ALL_results[(i*NUM_SITES)+site].value, FTL_index, site, DLogDesc[dlog_index] );
		FTL_index++;
		dlog_index++;	
	}
	
	apu12set( APU_CONT_ALL_LV_GP, APU12_OFF, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	apu12set( APU_CONT_ALL_HV_GP, APU12_OFF, 0.0, APU12_30V, APU12_1MA, APU12_PIN_TO_VI );
	sp100set( SPU_CONT_ALL_GP, SP_OFF, 0.0, SP_10V, SP_2MA );
	sp100set( SPU3_UP4_VBB_S1_GP, SP_OFF, 0.0, SP_10V, SP_20MA );
	dpinviset( "No_SxL", DPIN_OFF, 0.0, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );
	mpuset( MPU_GP, MPU_OFF, MPU_10V_4MA, 0.0, 0.004, -0.004 );

	////////////////////////////////////////////////////////
	// SxL Pins
	////////////////////////////////////////////////////////

	cbitopen(	C35_APU_to_SAL_or_CS2P,
				C37_APU_to_SBL_or_CS3O,
				C39_APU_to_SCL_or_CS3M );
	lwait(3 MS);

	apu12set( APU_SxL_GP, APU12_FI, icont, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	lwait(3 MS );
	
	//SAL,		SBL,		SCL,	
	apu12mv( APU_SxL_GP, 21, 11 );
	groupgetresults( APU_SxL_ALL_results, NUM_SITES*3 );

	// OS_PRE_24_SAL_FI
	// OS_PRE_25_SBL_FI
	// OS_PRE_26_SCL_FI
	for(i=0;i<3;i++)
	{
		/*FTL_*/FOR_EACH_SITE(site)
			drv.compare( APU_SxL_ALL_results[i+(site*3)].value, FTL_index, site, DLogDesc[dlog_index] );
		FTL_index++;
		dlog_index++;	
	}

	apu12set( APU_SxL_GP, APU12_OFF, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	
	cbitclose(	C35_APU_to_SAL_or_CS2P,
				C37_APU_to_SBL_or_CS3O,
				C39_APU_to_SCL_or_CS3M );
	lwait(3 MS);

	cbitopen(	C48_DPIN_to_HC_LC,
				C45_DPIN_to_HB_LB,
				C22_DPIN_to_HA_LA,
				C8_DPIN_to_RESET_EN,
				C6_APU_to_RESET_or_CS1O_and_APU_to_EN_or_CS2O,
				C0_APU_to_DIAG_or_CS1P,
				C2_APU_to_Sx,
				C4_APU_to_SDO_or_CS3P,
				C5_APU_to_HA_LA_or_GHA_GLA,
				C31_AMP_INPUTS_to_GND_DIV_or_APU,
				C35_APU_to_SAL_or_CS2P );
	lwait(3 MS);
	cbitopen(	C1_APU_to_STR_SDI_SCK_or_CS1M_CS2M_CP2,
				C37_APU_to_SBL_or_CS3O,
				C39_APU_to_SCL_or_CS3M,
				C40_DIAG_to_APU_QMS_or_DPIN,
				C42_APU_to_NC_VOOS,
				C44_DPIN_to_GHx_GLx_CSAMP_or_SAL_SBL_SCL,
				C47_APU_to_SCK_or_CP2,
				C52_APU_to_HB_LB_or_GHB_GLB,
				C53_APU_to_HC_LC_or_GHC_GLC );
	lwait(3 MS);
	gpropenm(	GPM_UP1_SPU_GP,
				GPM_UP2_SPU_GP,
				GPM_UP3_SPU_GP );
	lwait(3 MS);
	hcmuxoff( MPU_HCM3_GP, HCMxD_Relay , HCMUX_WAIT_OFF);

	apu12kelvinmode( -1, APU12_KELVIN_OFF );

}


double	get_dig_hi()
{
	if( cas == A891991_3_JP || cas == A891991_3_EV )
		return( DIG_HI_3 );
	else
		return( DIG_HI_5 );
}
double	get_dig_lo()
{
	if( cas == A891991_3_JP || cas == A891991_3_EV )
		return( DIG_LO_3 );
	else
		return( DIG_LO_5 );
}
double	get_rcv_hi()
{
	if( cas == A891991_3_JP || cas == A891991_3_EV )
		return( RCV_HI_3 );
	else
		return( RCV_HI_5 );
}
double	get_rcv_lo()
{
	if( cas == A891991_3_JP || cas == A891991_3_EV )
		return( RCV_LO_3 );
	else
		return( RCV_LO_5 );
}

int PhasePropDelaySPUCal( void )
{
	bool			debug_mode=true;
	bool			fail_flag=false;
	int				phase,
					loop_idx,
					site,
					site_count;

	int				SPU_list[NUM_SITES] = { SPU2, SPU10, SPU30, SPU38 },
					QMTU_list[NUM_SITES] = { QTMU0, QTMU1, QTMU2, QTMU3 };

	int				HCM_SA_dual[] = {	S1_HCM15, HCMUX_F_0, S2_HCM3, HCMUX_F_0 };
	int				HCM_SA_dual_pairs = sizeof(HCM_SA_dual)/(2*sizeof(HCM_SA_dual[0]));

	int				HCM_SB_dual[] = {	S1_HCM15, HCMUX_F_1, S2_HCM3, HCMUX_F_1 };
	int				HCM_SB_dual_pairs = sizeof(HCM_SB_dual)/(2*sizeof(HCM_SB_dual[0]));

	int				HCM_SC_dual[] = {	S1_HCM15, HCMUX_F_2, S2_HCM3, HCMUX_F_2 };
	int				HCM_SC_dual_pairs = sizeof(HCM_SC_dual)/(2*sizeof(HCM_SC_dual[0]));

	int				HCM_SA_quad[] = {	S1_HCM15, HCMUX_F_0, S2_HCM3, HCMUX_F_0, S3_HCM7, HCMUX_F_0, S4_HCM11, HCMUX_F_0 };
	int				HCM_SA_quad_pairs = sizeof(HCM_SA_quad)/(2*sizeof(HCM_SA_quad[0]));

	int				HCM_SB_quad[] = {	S1_HCM15, HCMUX_F_1, S2_HCM3, HCMUX_F_1, S3_HCM7, HCMUX_F_1, S4_HCM11, HCMUX_F_1 };
	int				HCM_SB_quad_pairs = sizeof(HCM_SB_quad)/(2*sizeof(HCM_SB_quad[0]));

	int				HCM_SC_quad[] = {	S1_HCM15, HCMUX_F_2, S2_HCM3, HCMUX_F_2, S3_HCM7, HCMUX_F_2, S4_HCM11, HCMUX_F_2 };
	int				HCM_SC_quad_pairs = sizeof(HCM_SC_quad)/(2*sizeof(HCM_SC_quad[0]));

	MLOCAL int		MTX_SPU_to_MPU_dual[] = {	MTX2, MTX2,	MTX6, MTX6,	MAT_LIST_TERMINATE };

	MLOCAL int		MTX_SPU_to_MPU_quad[] = {	MTX2, MTX2, MTX6, MTX6,	MTX10, MTX10, MTX14, MTX14,	MAT_LIST_TERMINATE };

	char			*DPIN_list_SA[] = { "IO13", "IO29", "IO45", "IO61" },
					*DPIN_list_SB_SC[] = { "IO14", "IO30", "IO46", "IO62" },
					*DPIN_DIAG_list[] = { "IO0", "IO16", "IO32", "IO48" };

	char			**DPIN_list_ptr;
	char			*phase_list_name[] = { "A", "B", "C" };
	
	double			DPIN_divider=0.5,
					rcv_hi,
					rcv_lo,
					delta_V;

	double			//results_fall_hi[NUM_SITES],
					//results_rise_hi[NUM_SITES],
					results_fall_lo[NUM_SITES],
					results_rise_lo[NUM_SITES];

	// These are the limits for the calibration... if it fails, the code will
	// post a message to the screen.
	double			rise_time_LL = 50.0,
					rise_time_UL = 900.0, 
					fall_time_LL = 50.0 , 
					fall_time_UL = 900.0, 
					prop_delay_LL = 1000.0,
					prop_delay_UL = 7000.0;

	LPCTSTR			StationID;

	StationID = GetTestMainVariable(STATION_ID);

	// Need to check for ETS34C (half system) for the number of available sites
	if( (strcmp( StationID, "EAGLE61" )==0) ||
		(strcmp( StationID, "EAGLE73" )==0)	||
		(strcmp( StationID, "EAGLE329" )==0) ||
		(strcmp( StationID, "EAGLE424" )==0) )
		site_count=2;
	else
		site_count=4;

	// Initialize the variable
	// NOTE: These are the QMTU trip thresholds at the output (not at the divider)
	// The DPIN will see Sx / 2
	for( phase=0; phase<3; phase++ )
	{
		for( loop_idx=0; loop_idx<site_count; loop_idx++ )
		{
			SPU_slope_cal_data[loop_idx][phase].Vbbhi=20.0;
			SPU_slope_cal_data[loop_idx][phase].Vbblo=12.5;

			SPU_slope_cal_data[loop_idx][phase].rising_start_Vbblo=6.88;
			SPU_slope_cal_data[loop_idx][phase].rising_stop_Vbblo=8.25;

			SPU_slope_cal_data[loop_idx][phase].rising_start_Vbbhi=11.0;
			SPU_slope_cal_data[loop_idx][phase].rising_stop_Vbbhi=13.2;

			SPU_slope_cal_data[loop_idx][phase].falling_start_Vbblo=5.38;
			SPU_slope_cal_data[loop_idx][phase].falling_stop_Vbblo=4.25;

			SPU_slope_cal_data[loop_idx][phase].falling_start_Vbbhi=8.6;
			SPU_slope_cal_data[loop_idx][phase].falling_stop_Vbbhi=6.8;
		}
	}

	// Connect the SPU to the Sx pin via the HCM and MTX
	cbitopen(	C49_HCM_to_SX_or_LSSX,
				C14_K15_to_NC_GHB_or_GHA_GHC,	
				C15_NC_GHB_or_GHA_GHC_to_DPIN,
				C44_DPIN_to_GHx_GLx_CSAMP_or_SAL_SBL_SCL );
	lwait(3 MS);
	gpropenm(	GPM8_HCM14_HCM15_MPU88H_OR_MPU88L,
				GPM16_HCM2_HCM3_MPU89H_OR_MPU89L,
				GPM31_MPU88AL_PGND_MPU88ALDIF,
				GPM32_MPU89BL_PGND_MPU89BLDIF );
	lwait(3 MS);
	cbitclose(	50,
				C38_MPUHL_QMS_to_MTX );
	lwait(3 MS);
	if( site_count== 2 )
	{
		matonl(		MTX_SPU_to_MPU_dual, TRUE );
		hcmuxonl(	HCM_SA_dual, HCM_SA_dual_pairs, HCMUX_WAIT_ON);
	}
	else
	{
		matonl(		MTX_SPU_to_MPU_quad, TRUE );
		hcmuxonl(	HCM_SA_quad, HCM_SA_quad_pairs, HCMUX_WAIT_ON);
	}
	//maton(		MTX_SPU2H_GP, MTX2_MPU88A_H_HCM_GP, FALSE );	//	MPUH to SPU
	//hcmuxon(	MPU_HCM3_GP, HCMxA_Relay, HCMUX_RESET_ON, HCMUX_WAIT_OFF );		// HCM to SA
	lwait(1 MS );

	////////////////////////////////////////////
	// Test Conditions:
	// Vbb low
	// Rising and Falling slope on Sx
	////////////////////////////////////////////

	// Setup the receiver level for the DIAG pins - is this needed? Set in vector pattern?
	//rcv_hi = 2.0;
	//rcv_lo = 0.8;
	//dpinrcvset( DP0_DIAG, DPIN_RCV_IO, rcv_hi, rcv_lo, MS_ALL );	

	// Set dpin period to 100kHz
	dpinperiod( (int)(MASTER_CLOCK_FREQ_50MHZ/(100000)) );

	if( debug_mode )
	{	
		etsprintf("\n\n  ****** Phase (Sx) to SxL prop delay calibration   ******\n");
		etsprintf("  ****** Number of sites available on tester = %d   ******\n", site_count);
	}

	for( phase=0; phase<3; phase++ )
	{
		switch( phase )
		{		
			case 0:
				DPIN_list_ptr = DPIN_list_SA;
			break;
			case 1:
				if( site_count== 2 )
				{
					hcmuxoffl(	HCM_SA_dual, HCM_SA_dual_pairs, HCMUX_WAIT_ON);
					hcmuxonl(	HCM_SB_dual, HCM_SB_dual_pairs, HCMUX_WAIT_ON);
				}
				else
				{
					hcmuxoffl(	HCM_SA_quad, HCM_SA_quad_pairs, HCMUX_WAIT_ON);
					hcmuxonl(	HCM_SB_quad, HCM_SB_quad_pairs, HCMUX_WAIT_ON);
				}
				//hcmuxoff(	MPU_HCM3_GP, HCMxA_Relay, HCMUX_WAIT_OFF);						// HCM to SA
				//hcmuxon(	MPU_HCM3_GP, HCMxB_Relay, HCMUX_RESET_ON, HCMUX_WAIT_OFF );		// HCM to SB
				DPIN_list_ptr = DPIN_list_SB_SC;
			break;
			case 2:
				if( site_count== 2 )
				{
					hcmuxoffl(	HCM_SB_dual, HCM_SB_dual_pairs, HCMUX_WAIT_ON);
					hcmuxonl(	HCM_SC_dual, HCM_SC_dual_pairs, HCMUX_WAIT_ON);
				}
				else
				{
					hcmuxoffl(	HCM_SB_quad, HCM_SB_quad_pairs, HCMUX_WAIT_ON);
					hcmuxonl(	HCM_SC_quad, HCM_SC_quad_pairs, HCMUX_WAIT_ON);
				}
				//hcmuxoff(	MPU_HCM3_GP, HCMxB_Relay, HCMUX_WAIT_OFF);						// HCM to SB
				//hcmuxon(	MPU_HCM3_GP, HCMxC_Relay, HCMUX_RESET_ON, HCMUX_WAIT_OFF );		// HCM to SB
				cbitopen(	50 );
				cbitclose(	33 );
				lwait(3 MS );
				DPIN_list_ptr = DPIN_list_SB_SC;
			break;

		}

		for( site=0; site<site_count; site++ )
		{
			dpinforce(  DPIN_DIAG_list[site], "0", DIG_HI, DIG_LO, MS_ALL );

			// Load up the AWG pattern
			sp100set( SPU_list[site], SP_DRV_18BIT_AWG, SX_DELAY_AWG_RISE_VBBLO_AWG_Data[0], SP_30V, SP_1A );
			sp100awgselect( SPU_list[site], SX_DELAY_AWG_RISE_VBBLO_AWG );	
			
			// Setup the QTMU and levels
			qtmumode( QMTU_list[site], QTMU_TIMER, QTMU_ARMOUTOFF );

			rcv_lo = SPU_slope_cal_data[MS_SITE1][phase].rising_start_Vbblo*DPIN_divider;
			rcv_hi = SPU_slope_cal_data[MS_SITE1][phase].rising_stop_Vbblo*DPIN_divider;
			dpinrcvset( DPIN_list_ptr[site], DPIN_RCV_IO, rcv_hi, rcv_lo, site );	

			// VBB low,	Rising slope & trigger delay
			// 1. Measure the slope			

			// May need to adjust filters...
			qtmustart( QMTU_list[site], DPIN_list_ptr[site], QTMU_RCVL, QTMU_POS, 0, 50 , 0.0 );
			qtmustop( QMTU_list[site], DPIN_list_ptr[site], QTMU_RCVH, QTMU_POS, 0, 50 , 0.0 );
			qtmuarm( QMTU_list[site], "AUTO", 1, QTMU_EDGE, QTMU_POS );

			// connect the clock channel
			mcuconnect( MCU_CH0, "SP100_%d", SPU_list[site] );
			lwait(4 MS );

			mcurun( PHASE_PROP_VBB_LO_SEQ, MCU_NODIGITAL, 1 );
	
			results_rise_lo[site]=qtmumt( QMTU_list[site], QTMU_READTIME, 1000 );

			// Dump the reuslts into the data structure and calculate the rise time
			delta_V=rcv_hi-rcv_lo;
			SPU_slope_cal_data[site][phase].rising_slope_Vbblo = delta_V/results_rise_lo[site];		// V/nS

			if( debug_mode )
				etsprintf("\nSite %d S%s rise time = %3.1f nS, slope=%3.6f V/nS", site+1, phase_list_name[phase], results_rise_lo[site], SPU_slope_cal_data[site][phase].rising_slope_Vbblo   );

			// 2. Measure the prop delay from DIAG pin to ramp start	 		
			sp100set( SPU_list[site], SP_DRV_18BIT_AWG, SX_DELAY_AWG_RISE_VBBLO_AWG_Data[0], SP_30V, SP_1A );

			dpinforce( DPIN_DIAG_list[site], "0", DIG_HI, DIG_LO, MS_ALL );

			// Using the low threshold only
			rcv_lo = SPU_slope_cal_data[site][phase].DIAG_start_thres = 0.8;
			rcv_hi  = 2.0;
			dpinrcvset( DPIN_DIAG_list[site], DPIN_RCV_IO, rcv_hi, rcv_lo, site );	
			rcv_lo = SPU_slope_cal_data[site][phase].rising_trig_delay_Vbblo_Vstop = 4.2;
			rcv_hi = 5.0;
			dpinrcvset( DPIN_list_ptr[site], DPIN_RCV_IO, rcv_hi, rcv_lo, site );	
			
			qtmustart( QMTU_list[site], DPIN_DIAG_list[site], QTMU_RCVL, QTMU_POS, 0, 50 , 0.0 );
			qtmustop( QMTU_list[site], DPIN_list_ptr[site], QTMU_RCVL, QTMU_POS, 0, 50 , 0.0 );
			qtmuarm( QMTU_list[site], "AUTO", 1, QTMU_EDGE, QTMU_POS );
			lwait(4 MS );
	
 			mcurun( PHASE_PROP_VBB_LO_SEQ, "Phase_Prop_Delay_trig", 1 );

			SPU_slope_cal_data[site][phase].rising_trig_delay_Vbblo=qtmumt( QMTU_list[site], QTMU_READTIME, 1000 );

			if( debug_mode )
				etsprintf("\nSite %d DIAG to S%s rising prop delay = %4.1f nS", site+1, phase_list_name[phase], SPU_slope_cal_data[site][phase].rising_trig_delay_Vbblo   );

			// Check to make sure the calibration works...
			if( (results_rise_lo[site]<rise_time_LL) || (results_rise_lo[site]>rise_time_UL) )
			{
				etsprintf("\n      !!!! Site %d S%s rise time fails calibration limits LL = %4.1f = nS UL = %4.1f nS", site+1, phase_list_name[phase], rise_time_LL, rise_time_UL   );
				fail_flag=true;
			}
			if( (SPU_slope_cal_data[site][phase].rising_trig_delay_Vbblo<prop_delay_LL) || (SPU_slope_cal_data[site][phase].rising_trig_delay_Vbblo>prop_delay_UL) )
			{
				etsprintf("\n      !!!! Site %d S%s rising prop delay fails calibration limits LL = %4.1f = nS UL = %4.1f nS", site+1, phase_list_name[phase], prop_delay_LL, prop_delay_UL   );
				fail_flag=true;
			}
						
			// VBB low,	Falling slope
			// 1. Measure the slope			

			// Load up the AWG pattern
			sp100set( SPU_list[site], SP_DRV_18BIT_AWG, SX_DELAY_AWG_FALL_VBBLO_AWG_Data[0], SP_30V, SP_1A );
			sp100awgselect( SPU_list[site], SX_DELAY_AWG_FALL_VBBLO_AWG );	

			rcv_hi = SPU_slope_cal_data[MS_SITE1][phase].falling_start_Vbblo*DPIN_divider;
			rcv_lo = SPU_slope_cal_data[MS_SITE1][phase].falling_stop_Vbblo*DPIN_divider;
			dpinrcvset(  DPIN_list_ptr[site], DPIN_RCV_IO, rcv_hi, rcv_lo, site );	

			// May need to adjust filters...
			qtmustart( QMTU_list[site],  DPIN_list_ptr[site], QTMU_RCVH, QTMU_NEG, 0, 50 , 0.0 );
			qtmustop( QMTU_list[site],  DPIN_list_ptr[site], QTMU_RCVL, QTMU_NEG, 0, 50 , 0.0 );
			qtmuarm( QMTU_list[site], "AUTO", 1, QTMU_EDGE, QTMU_POS );
			lwait(4 MS );

			mcurun( PHASE_PROP_VBB_LO_SEQ, MCU_NODIGITAL, 1 );
	
			results_fall_lo[site]=qtmumt( QMTU_list[site], QTMU_READTIME, 1000 );
			
			// Dump the reuslts into the data structure and calculate the rise time
			delta_V=rcv_hi-rcv_lo;
			SPU_slope_cal_data[site][phase].falling_slope_Vbblo = delta_V/results_fall_lo[site];		// V/nS

			if( debug_mode )
				etsprintf("\nSite %d S%s fall time = %3.1f nS, slope=%3.6f V/nS", site+1, phase_list_name[phase], results_fall_lo[site], SPU_slope_cal_data[site][phase].falling_slope_Vbblo   );

			// 2. Measure the prop delay from DIAG pin to ramp start	 		
			sp100set( SPU_list[site], SP_DRV_18BIT_AWG, SX_DELAY_AWG_FALL_VBBLO_AWG_Data[0], SP_30V, SP_1A );

			dpinforce(  DPIN_DIAG_list[site], "0", DIG_HI, DIG_LO, MS_ALL );

			// Using the low threshold only
			rcv_lo = SPU_slope_cal_data[site][phase].falling_trig_delay_Vbblo_Vstop = 6.0*DPIN_divider;
			rcv_hi = 6.0;
			dpinrcvset( DPIN_list_ptr[site], DPIN_RCV_IO, rcv_hi, rcv_lo, site );	
			qtmustart( QMTU_list[site], DPIN_DIAG_list[site], QTMU_RCVL, QTMU_POS, 0, 50 , 0.0 );
			qtmustop( QMTU_list[site], DPIN_list_ptr[site], QTMU_RCVL, QTMU_NEG, 0, 50 , 0.0 );
			qtmuarm( QMTU_list[site], "AUTO", 1, QTMU_EDGE, QTMU_POS );
			lwait(4 MS );
	
			mcurun( PHASE_PROP_VBB_LO_SEQ, "Phase_Prop_Delay_trig", 1 );

			SPU_slope_cal_data[site][phase].falling_trig_delay_Vbblo=qtmumt( QMTU_list[site], QTMU_READTIME, 1000 );

			if( debug_mode )
				etsprintf("\nSite %d DIAG to S%s falling prop delay = %4.1f nS", site+1, phase_list_name[phase], SPU_slope_cal_data[site][phase].falling_trig_delay_Vbblo   );

			// Check to make sure the calibration works...
			if( (results_fall_lo[site]<fall_time_LL) || (results_fall_lo[site]>fall_time_UL) )
			{
				etsprintf("\n      !!!! Site %d S%s fall time fails calibration limits LL = %4.1f = nS UL = %4.1f nS", site+1, phase_list_name[phase], fall_time_LL, fall_time_UL   );
				fail_flag=true;
			}

			if( (SPU_slope_cal_data[site][phase].falling_trig_delay_Vbblo<prop_delay_LL) || (SPU_slope_cal_data[site][phase].falling_trig_delay_Vbblo>prop_delay_UL) )
			{
				etsprintf("\n      !!!! Site %d S%s falling prop delay fails calibration limits LL = %4.1f = nS UL = %4.1f nS", site+1, phase_list_name[phase], prop_delay_LL, prop_delay_UL   );
				fail_flag=true;
			}

			// VBB high, Rising slope
			// 1. Measure the slope			

			//// Load up the AWG pattern
			//sp100set( SPU_list[site], SP_DRV_18BIT_AWG, SX_DELAY_AWG_RISE_VBBHI_AWG_Data[0], SP_30V, SP_1A );
			//sp100awgselect( SPU_list[site], SX_DELAY_AWG_RISE_VBBHI_AWG );	

			//rcv_lo = SPU_slope_cal_data[MS_SITE1][phase].rising_start_Vbbhi*DPIN_divider;
			//rcv_hi = SPU_slope_cal_data[MS_SITE1][phase].rising_stop_Vbbhi*DPIN_divider;
			//dpinrcvset(  DPIN_list_ptr[site], DPIN_RCV_IO, rcv_hi, rcv_lo, MS_ALL );	

			//// May need to adjust filters...
			//qtmustart( QMTU_list[site], DPIN_list_ptr[site], QTMU_RCVL, QTMU_POS, 0, 50 , 0.0 );
			//qtmustop( QMTU_list[site], DPIN_list_ptr[site], QTMU_RCVH, QTMU_POS, 0, 50 , 0.0 );
			//qtmuarm( QMTU_list[site], "AUTO", 1, QTMU_EDGE, QTMU_POS );
			//lwait(4 MS );

			//mcurun( PHASE_PROP_VBB_HI_SEQ, MCU_NODIGITAL, 1 );
	
			//results_rise_hi[site]=qtmumt( QMTU_list[site], QTMU_READTIME, 1000 );
		
			//// Dump the reuslts into the data structure and calculate the rise time
			//delta_V=rcv_hi-rcv_lo;
			//SPU_slope_cal_data[site][phase].rising_slope_Vbbhi = delta_V/results_rise_hi[site];		// V/nS
			//
			//// 2. Measure the prop delay from DIAG pin to ramp start	 		
			//sp100set( SPU_list[site], SP_DRV_18BIT_AWG, SX_DELAY_AWG_RISE_VBBHI_AWG_Data[0], SP_30V, SP_1A );

			//dpinforce(  DPIN_DIAG_list[site], "0", DIG_HI, DIG_LO, MS_ALL );

			//// Using the low threshold only
			//rcv_lo = SPU_slope_cal_data[site][phase].rising_trig_delay_Vbbhi_Vstop = 10.0*DPIN_divider;
			//rcv_hi = 6.5;
			//dpinrcvset( DPIN_list_ptr[site], DPIN_RCV_IO, rcv_hi, rcv_lo, site );	
			//qtmustart( QMTU_list[site], DPIN_DIAG_list[site], QTMU_RCVL, QTMU_POS, 0, 50 , 0.0 );
			//qtmustop( QMTU_list[site], DPIN_list_ptr[site], QTMU_RCVL, QTMU_POS, 0, 50 , 0.0 );
			//qtmuarm( QMTU_list[site], "AUTO", 1, QTMU_EDGE, QTMU_POS );
			//lwait(4 MS );
	
			//mcurun( PHASE_PROP_VBB_LO_SEQ, "Phase_Prop_Delay_trig", 1 );

			//SPU_slope_cal_data[site][phase].rising_trig_delay_Vbbhi=qtmumt( QMTU_list[site], QTMU_READTIME, 1000 );

			//// VBB high, Falling slope
			//// 1. Measure the slope			

			//// Load up the AWG pattern
			//sp100set( SPU_list[site], SP_DRV_18BIT_AWG, SX_DELAY_AWG_FALL_VBBHI_AWG_Data[0], SP_30V, SP_1A );
			//sp100awgselect( SPU_list[site], SX_DELAY_AWG_FALL_VBBHI_AWG );	

			//rcv_hi = SPU_slope_cal_data[MS_SITE1][phase].falling_start_Vbbhi*DPIN_divider;
			//rcv_lo = SPU_slope_cal_data[MS_SITE1][phase].falling_stop_Vbbhi*DPIN_divider;
			//dpinrcvset( DPIN_list_ptr[site], DPIN_RCV_IO, rcv_hi, rcv_lo, MS_ALL );	
			//dpinrcvset( DPIN_list_ptr[site], DPIN_RCV_IO, rcv_hi, rcv_lo, MS_ALL );	

			//// May need to adjust filters...
			//qtmustart( QMTU_list[site], DPIN_list_ptr[site], QTMU_RCVH, QTMU_NEG, 0, 50 , 0.0 );
			//qtmustop( QMTU_list[site], DPIN_list_ptr[site], QTMU_RCVL, QTMU_NEG, 0, 50 , 0.0 );
			//qtmuarm( QMTU_list[site], "AUTO", 1, QTMU_EDGE, QTMU_POS );
			//lwait(4 MS );

			//mcurun( PHASE_PROP_VBB_HI_SEQ, MCU_NODIGITAL, 1 );
			//
			//results_fall_hi[site]=qtmumt( QTMU0, QTMU_READTIME, 1000 );

			//// Dump the reuslts into the data structure and calculate the rise time
			//delta_V=rcv_hi-rcv_lo;
			//SPU_slope_cal_data[site][phase].falling_slope_Vbbhi = delta_V/results_fall_hi[site];		// V/nS

			//// 2. Measure the prop delay from DIAG pin to ramp start	 		
			//sp100set( SPU_list[site], SP_DRV_18BIT_AWG, SX_DELAY_AWG_FALL_VBBHI_AWG_Data[0], SP_30V, SP_1A );

			//dpinforce(  DPIN_DIAG_list[site], "0", DIG_HI, DIG_LO, MS_ALL );

			//// Using the low threshold only
			//rcv_lo = SPU_slope_cal_data[site][phase].falling_trig_delay_Vbbhi_Vstop = 9.5*DPIN_divider;
			//rcv_hi = 6.0;
			//dpinrcvset( DPIN_list_ptr[site], DPIN_RCV_IO, rcv_hi, rcv_lo, site );	
			//qtmustart( QMTU_list[site], DPIN_DIAG_list[site], QTMU_RCVL, QTMU_POS, 0, 50 , 0.0 );
			//qtmustop( QMTU_list[site], DPIN_list_ptr[site], QTMU_RCVL, QTMU_NEG, 0, 50 , 0.0 );
			//qtmuarm( QMTU_list[site], "AUTO", 1, QTMU_EDGE, QTMU_POS );
			//lwait(4 MS );
	
			//mcurun( PHASE_PROP_VBB_LO_SEQ, "Phase_Prop_Delay_trig", 1 );

			//SPU_slope_cal_data[site][phase].falling_trig_delay_Vbbhi=qtmumt( QMTU_list[site], QTMU_READTIME, 1000 );

			dpinforce(  DPIN_DIAG_list[site], "-", DIG_HI, DIG_LO, MS_ALL );
			dpinrcvset( DPIN_list_ptr[site], DPIN_OFF, DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL );	

			sp100set( SPU_list[site], SP_OFF, 0, SP_30V, SP_1A );
	
			// disconnect the clock channel
			mcuconnect( MCU_CHLOFF, "SP100_%d", SPU_list[site] );

			// Setup the QTMU and levels
			qtmumode( QMTU_list[site], QTMU_OFF, QTMU_ARMOUTOFF );

		}
	}

	dpinforce(  DP0_DIAG, "-", DIG_HI, DIG_LO, MS_ALL );


	// Set dpin period to 100kHz
	dpinperiod( (int)(MASTER_CLOCK_FREQ_50MHZ/(FREQ_10MHZ)) );

	cbitopen(	33,
				C38_MPUHL_QMS_to_MTX );
	lwait(3 MS);
	if( site_count== 2 )
	{
		hcmuxoffl(	HCM_SC_dual, HCM_SC_dual_pairs, HCMUX_WAIT_ON);
		matoffl(	MTX_SPU_to_MPU_dual, TRUE );
	}
	else
	{
		hcmuxoffl(	HCM_SC_quad, HCM_SC_quad_pairs, HCMUX_WAIT_ON);
		matoffl(	MTX_SPU_to_MPU_quad, TRUE );
	}
	//hcmuxoff(	MPU_HCM3_GP, HCMxC_Relay, HCMUX_WAIT_OFF);		// HCM to SC
	//matoff(		MTX_SPU2H_GP, MTX2_MPU88A_H_HCM_GP,  FALSE );		//	MPUH to SPU
	lwait(1 MS );

	if( fail_flag )
	{
		etsprintf("\n\n ****** Phase (Sx) to SxL prop calibration FAILS  ****** \n " );
		etsprintf("The following tests may fail: PhasePropDelay_S<x>_rising_Vbb12p5 and/or PhasePropDelay_S<x>_rising_Vbb12p5\n "  );
	}

	return SUCCESS;
}


void Create_UniqueID()
{
/*
	*	Write Minute & Second (5959) to Lot number, Hour to Wafer (24)
	*	Writing Month,Day,Year is tricky since there are only 16 bits  
*/

	unsigned long int				site;
	unsigned long int				int_year;
	unsigned long int				int_month;
	unsigned long int				int_day;
	unsigned long int				int_hour;
	unsigned long int				int_minute;
	unsigned long int				int_seconds;
	unsigned long int				datestamp;
	long int						y2k_year_correction;

	char							year[4];
	char							month[4];
	char							day[4];
	char							sec[4];
	char							min[4];
	char							hour[4];
	
	time_t							lt;
	tm								*time_ptr;

	lt = time(NULL);
	time_ptr = localtime(&lt);															

	y2k_year_correction = time_ptr->tm_year - 100;										// years from 1900

	if (y2k_year_correction < 10)	sprintf(year, "%s%d", "0", y2k_year_correction);
	else							sprintf(year, "%d",	y2k_year_correction);
	if (time_ptr->tm_mon+1 < 10)	sprintf(month, "%s%d", "0", time_ptr->tm_mon+1);	// months since Jan, 0-11
	else							sprintf(month, "%d",	time_ptr->tm_mon+1);
	if (time_ptr->tm_mday < 10)		sprintf(day, "%s%d", "0", time_ptr->tm_mday);		// day of the month, 1-31
	else							sprintf(day, "%d",	time_ptr->tm_mday);
	
	sprintf(sec, "%d",	time_ptr->tm_sec);
	sprintf(min, "%d",	time_ptr->tm_min);
	sprintf(hour, "%d",	time_ptr->tm_hour);
	
	int_year = atoi( year );
	int_month = atoi( month );
	int_day = atoi( day );
	int_hour = atoi( hour );
	int_minute = atoi( min );
	int_seconds = atoi( sec );

	//Turn the mm/dd/yy into a single Hex 
	int_month = int_month * 1000;
	int_day = int_day*10;
	if( int_year >10 )
		int_year = (int_year-20);		// Use only the last digit of the year, so 2020 will be 0
	else
		int_year = (int_year-10);		// Use only the last digit of the year, so 2018 will be 8

	// This will store the actual time and date into the EEPROM to be used as a unique identifier for 
	// material that is not probed (no XY coordinates)
	FOR_EACH_SITE(site)
	{
		datestamp = int_year + int_month + int_day;	
		if( datestamp>=65536 )
			etsprintf( "\nError in creating the datestamp to be used for unique ID. Number must be <65535\n");

		part_data[site].test_datestamp = datestamp;
		part_data[site].test_hour = int_hour;
		if( int_hour>63 )
			etsprintf( "\nError in retrieving test hour to be used for unique ID. Number must be <64\n");
		part_data[site].test_minute = int_minute;
		if( int_minute>63 )
			etsprintf( "\nError in retrieving test minute to be used for unique ID. Number must be <64\n");
		part_data[site].test_second = int_seconds;
		if( int_seconds>63 )
			etsprintf( "\nError in retrieving test second to be used for unique ID. Number must be <64\n");

		// This is the first EE revision
		part_data[site].ee_revision = 1;

		// Reset the number of test passes to 0
		part_data[site].itest = 0;

		//Rev 1 of EEPROM Data  ---- RST
		if( location == PROBETEST )
			part_data[site].ptest = 2;	//2 is Post Bake Probe
		else if( temperature == ROOM  )
			part_data[site].ptest = 3; //3 is ROOM FT
		else if( temperature == HOT  )
			part_data[site].ptest = 3; //4 is Hot FT
		else 
			part_data[site].ptest = 3; //5 is Cold FT
	}
 
	return;
}

void ConvertRascoTempString(char* input, double* returnResult, int size)
 {
	std::string test;
	int start= 0, stop = 0, iterator = 0;
	std::string inputString = input;

	while(stop != -1  || stop < (int)inputString.length()|| iterator < size )
	{
		stop = (int)inputString.find(",", start);
		test = inputString.substr(start,stop - start);
		start= stop + 1;
		returnResult[iterator] = atof(test.c_str());
		++iterator;
	}
 }

/*============================================================================================================================================
FUNCTION:			CPP_TT_LOGGING(int subtest_code, int overall_code, int ds_index)
				
DESCRIPTION:		This function measures and logs individual cpp subtest test times (TT) and overall cpp test times in each 
					test label, or cpp file. 
					Inputs are the subtest/overall timer function codes and the DSIndex index for logging at the end of the cpp file.
					Subtest timer function codes:
						1: Reset subtest timer (uses timer tag 6)
						0: Capture a subtest time. This does not log anything to the PDS 
								- The subtest timer is automatically reset here. No need to manually reset unless you want to. 
								- Make sure to set the overall_cpp code to anything BUT a 0 or 1 if you are NOT at the end of the cpp file; 
								  otherwise, you will trigger a full reset or trigger the end of overall cpp sequence. 
					Overall timer function codes:
						1: Reset overall timer (uses timer tag 7). Use only at beginning of cpp file.
						0: Capture overall time and log ALL results starting at the DSIndex passed into function. Subtest times logged 
						   in captured order, followed by overall cpp TT. 
					Notes:
						1) No need to update DSIndex in parent function as all logging should be completed at the end of each test label.
						2) Again, make sure to set the overall_cpp code to anything BUT a 0 or 1 if you are NOT at the end of the cpp file; 
						   otherwise, you will trigger a full reset or trigger the end of overall cpp sequence. 
						3) Make sure to start the timers at the beginning of the cpp file with: CPP_TT_LOGGING(1, 1, DSIndex);
						4) The DSIndex is only used when you set overall_code to 0. This triggers the end of the cpp file sequence.
============================================================================================================================================*/
void CPP_TT_LOGGING(int subtest_code, int overall_code, int ds_index)
{
	int		site, Idx;
	double	cpp_subtest_TT = 0,		// Uses timer 6 in CPP_TT_LOGGING function in Misc_Functions.cpp
			overall_cpp_TT = 0;		// Uses timer 7 in CPP_TT_LOGGING function in Misc_Functions.cpp
			
	
	if(subtest_code == 1) // Reset the cpp subtest timer
	{
		mark(6);	// Restart subtest timer using timer mark 6
	}
	else if(subtest_code == 0) // Capture subtest time
	{
		cpp_subtest_TT = ltime(6);									// Capture subtest TT from mark 6
		cpp_subtest_TT = cpp_subtest_TT * 0.000001;					// Convert from ms to Sec
		cpp_subtest_TT_results[num_subtest_TTs] = cpp_subtest_TT;	// Add subtest TT to doubles array (currently set to max of 20 measurements allowed).															
		num_subtest_TTs++;											// Increment number of subtest TT measurements 
		mark(6);													// Restart cpp subtest timer using timer mark 6
	}
	
	
	if(overall_code == 1) // Reset the overall cpp timer
	{
		num_subtest_TTs = 0;	// Reset number of subtest TT measurements
		mark(5);				// Reset overall timer using timer mark 7
	}
	else if(overall_code == 0)	// Capture overall cpp time and log all results
	{
		overall_cpp_TT = ltime(5);					// Capture overall TT from mark 7
		overall_cpp_TT = overall_cpp_TT * 0.000001;	// Convert from us to ms to Sec

			FOR_EACH_SITE(site)
			{
				Overall_TestTime[site].value = Overall_TestTime[site].value + overall_cpp_TT;
			}

		for (Idx = 0; Idx < num_subtest_TTs; Idx++) // Log all subtest TT results
		{
			FOR_EACH_SITE(site)
			{
				msLogResult( site, ds_index+Idx, cpp_subtest_TT_results[Idx]);
			}
		}


		FOR_EACH_SITE(site) // Log overall TT to last log in test label
		{
			msLogResult(site, ds_index+num_subtest_TTs, overall_cpp_TT);
		}
	}

	return;
}

void CPP_TT_LOGGING_v2(int subtest_code, int overall_code, int ds_index, char *_testName)
{

	int		site, Idx;
	double	cpp_subtest_TT = 0,		// Uses timer 6 in CPP_TT_LOGGING function in Misc_Functions.cpp
			overall_cpp_TT = 0;		// Uses timer 7 in CPP_TT_LOGGING function in Misc_Functions.cpp
//	char *_testName;

	if(subtest_code == 1) // Reset the cpp subtest timer
	{
		mark(6);	// Restart subtest timer using timer mark 6
	}
	else if(subtest_code == 0) // Capture subtest time
	{
		cpp_subtest_TT = ltime(6);									// Capture subtest TT from mark 6
		cpp_subtest_TT = cpp_subtest_TT * 0.000001;					// Convert from ms to Sec
		cpp_subtest_TT_results[num_subtest_TTs] = cpp_subtest_TT;	// Add subtest TT to doubles array (currently set to max of 20 measurements allowed).															
		num_subtest_TTs++;											// Increment number of subtest TT measurements 
		mark(6);													// Restart cpp subtest timer using timer mark 6
	}


	
	if(overall_code == 1) // Reset the overall cpp timer
	{
		num_subtest_TTs = 0;	// Reset number of subtest TT measurements
		mark(5);				// Reset overall timer using timer mark 7
	}
	else if(overall_code == 0)	// Capture overall cpp time and log all results
	{
		overall_cpp_TT = ltime(5);					// Capture overall TT from mark 7
		overall_cpp_TT = overall_cpp_TT * 0.000001;	// Convert from us to ms to Sec

			FOR_EACH_SITE(site)
			{
				Overall_TestTime[site].value = Overall_TestTime[site].value + overall_cpp_TT;
			}

		for (Idx = 0; Idx < num_subtest_TTs; Idx++) // Log all subtest TT results
		{
			FOR_EACH_SITE(site)
			{
				//msLogResult( site, ds_index+Idx, cpp_subtest_TT_results[Idx]);
			}
		}

		SetTestNumber( TestNmbr[ds_index] );
		SetSubTestNumber( 9999 );


		FOR_EACH_SITE(site) // Log overall TT to last log in test label
		{
		
			msLogData( site, _testName , 5.3, 0, 999, overall_cpp_TT, "sec" );

		}
	}

	return;
}

char* ConvertTestLabeltoChar(LPCTSTR lpcStr) 
{
    if (!lpcStr) {
        return NULL; // Handle null input gracefully
    }

    // Assuming a non-UNICODE build where LPCTSTR is const char*
    const char* inputStr = lpcStr;

    // 1. Calculate the total required length for the new string:
    // length of "TT_" + length of the input string + 1 for the null terminator
    size_t prefixLen = strlen("TT_");
    size_t inputLen = strlen(inputStr);
    size_t totalLen = prefixLen + inputLen + 1;

    // 2. Allocate a single buffer of the correct size on the heap.
    char* combinedBuffer = new char[totalLen];

    // 3. Safely create the new string using a secure function.
    // sprintf_s is the Microsoft-specific secure version.
#ifdef _MSC_VER
    sprintf_s(combinedBuffer, totalLen, "TT_%s", inputStr);
#else
    // snprintf is the standard C++ equivalent.
    snprintf(combinedBuffer, totalLen, "TT_%s", inputStr);
#endif

    // The intermediate 'charBuffer' is no longer needed, fixing a memory leak.
    return combinedBuffer; // Return the newly allocated and copied string
}


static int datalog(int testsite,
                   const char* description,
                   double result,
				   const char* unit,
                   double expected,
                   double tolerance)
{
    const int site_display = testsite + 1;

    const int fail =
        (result < (expected - expected * tolerance)) ||
        (result > (expected + expected * tolerance));

	etsprintf("S%02d P/F:", site_display);

	if(fail)
		etsSetTextColor(RGB(255,0,0)); //red
	else
		etsSetTextColor(RGB(0,255,0)); //green

	etsprintf("%s    ", fail ? "FAIL" : "PASS");

	etsSetTextColor(RGB(255,255,255));//revert to white

	etsprintf("ACT: %.3f    EXP: %.3f    UNIT: %s    TOL: %.3f%%    %s\n",
                     result,
                     expected,
					 unit,
                     tolerance * 100,
					 description);
	return fail ? 0 : 1;
}


void boardcheck()
{
	int site = 0;
	
	//20260216 JSF
	//WORK IN PROGRESS, ACTIVELY UPDATING AS TIME PERMITS
		
	//msSetSites for intentionally setting all sites active is not working for this implementation, will opt for STOP_ON_FAIL flag toggling
	/*int initial_sitestat[NUM_SITES];
	int brdchk_sitestat[NUM_SITES];
	int test[NUM_SITES];
	for (int i = 0; i < NUM_SITES; ++i)
	{
		brdchk_sitestat[i] = 1;
		initial_sitestat[i] = msSiteStat(i);
	}
	msSetSites(NUM_SITES, brdchk_sitestat);
	for (int i = 0; i < NUM_SITES; ++i)
	{
		test[i] = msSiteStat(i);
	}*/
	SetTestMainVariable(STOP_ON_FAIL, 0);
	dspfreedata_all();
	freedata_all();
	ALARM_STR alarms[8]; //experiment with logging alarms later on
	alarmstat(0, alarms, 8);
	alarmstat(2, alarms, 8);

	//Original test solution had these masked (alarming!) but I'll preserve that for now
	//Turn on for the meantime for board check
	alarmset( ALARM_CLAMP, ON );
	alarmset( ALARM_OVERRANGE, ON );
	alarmset( ALARM_KELVIN, ON );

	etsprintf("\nBOARD CHECK START\n");
//------------------------------------------VBB START--------------------------------------------
	etsprintf("VBB\n");
	//Turn off relevant instruments
	mpuset( MPU_GP, MPU_OFF, MPU_10V_4MA, 0.0, 0.0, 0.0 );
	//Explicitly turn off all resources in this pin group
	// SPU3_UP4_VBB_S1_GP SPU3,  SPU11,  SPU31,  SPU39);
	sp100set( SPU3, SP_OFF, 0.0, SP_10V, SP_2MA );
	sp100set( SPU11, SP_OFF, 0.0, SP_10V, SP_2MA );
	sp100set( SPU31, SP_OFF, 0.0, SP_10V, SP_2MA );
	sp100set( SPU39, SP_OFF, 0.0, SP_10V, SP_2MA );
	sp100set( SPU3_UP4_VBB_S1_GP, SP_OFF, 0.0, SP_10V, SP_2MA );
	apu12set( APU23_VBB_VOOS_GP, APU12_OFF, 0.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
	lwait(1 MS);

	//Check if 10KOhm terminating resistor is present
	//Connect APU23 to UP4
	gprclosem(GPM13_UP4_UP12_FLT_OR_APU23_APU71); lwait(3 MS);
	gprclosem(GPM29_UP8_UP16_FLT_OR_APU47_APU95); lwait(3 MS);

	apu12set( APU23_VBB_VOOS_GP, APU12_FV, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	lwait(5 MS);
	//Saturate capacitor at 3V, then measure current through 150KOhm kelvin resistor
	apu12set( APU23_VBB_VOOS_GP, APU12_FV, 3.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	apu12kelvinmode(APU23_VBB_VOOS_GP, APU12_KELVIN_ON ); //need to operate in kelvin mode to connect kelvin load across SH line and APU lowside
	lwait(20 MS);
	apu12mi( APU23_VBB_VOOS_GP, APU12_MI_1X, 400 , 13.0 );
	RESULTS_STR r55_rescheck[NUM_SITES];
	groupgetresults(r55_rescheck, NUM_SITES);
	msScaleDataAll(1e3, r55_rescheck, NUM_SITES);//convert to uA
	//namearray( "test", NAMEARRAY_APUADC, APU23_VBB_VOOS_GP, -1 );

	//Display results
	FOR_EACH_SITE(site)
		datalog(site, \
		site == 0 ?	"APU23_FV=3_MI_KELVIN-MODE_KM13A-C_1R55" :	\
		site == 1 ?	"APU47_FV=3_MI_KELVIN-MODE_KM29A-C_2R55" :	\
		site == 2 ?	"APU71_FV=3_MI_KELVIN-MODE_KM11B-C_3R55" :	\
					"APU95_FV=3_MI_KELVIN-MODE_KM29B-C_4R55"	\
		, \
		r55_rescheck[site].value, "uA", 20, 0.2);

	//cleanup
	apu12set( APU23_VBB_VOOS_GP, APU12_FV, 0.0, APU12_30V, APU12_1MA, APU12_PIN_TO_VI );
	lwait(5 MS);
	apu12set( APU23_VBB_VOOS_GP, APU12_OFF, 0.0, APU12_30V, APU12_1MA, APU12_PIN_TO_VI );
	lwait(5 MS);
	gpropenm(GPM13_UP4_UP12_FLT_OR_APU23_APU71); lwait(3 MS);
	gpropenm(GPM29_UP8_UP16_FLT_OR_APU47_APU95); lwait(3 MS);
	apu12kelvinmode(APU23_VBB_VOOS_GP, APU12_KELVIN_OFF );

	//UPDATE: Doesn't work, sense lines are connected to each other. Bus line is not a single line, it has provisions for F/S lines separately
	//Do the same as above, but experiment with adjacent APU in same bank to try and capture the actual terminating resistor value
	//Using adjacent pin in bank: APU22_CC_SC_GP
	//Check if 10KOhm terminating resistor is present
	//Connect APU23 to UP4
	gprclosem(GPM13_UP4_UP12_FLT_OR_APU23_APU71); lwait(3 MS);
	gprclosem(GPM29_UP8_UP16_FLT_OR_APU47_APU95); lwait(3 MS);

	apu12set( APU22_CC_SC_GP, APU12_FI, 0.0, APU12_10V, APU12_1MA, APU12_BUSA_TO_VI );
	lwait(1 MS);
	apu12set( APU23_VBB_VOOS_GP, APU12_FV, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI_AND_BUSA );
	lwait(5 MS);
	//Saturate capacitor at 3V, then measure current through 150KOhm kelvin resistor
	apu12set( APU23_VBB_VOOS_GP, APU12_FV, 3.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI_AND_BUSA );
	apu12kelvinmode(APU23_VBB_VOOS_GP, APU12_KELVIN_ON ); //need to operate in kelvin mode to connect kelvin load across SH line and APU lowside
	lwait(20 MS);
	apu12mi( APU23_VBB_VOOS_GP, APU12_MI_1X, 400 , 13.0 );
	RESULTS_STR r55_rescheck_i[NUM_SITES];
	groupgetresults(r55_rescheck_i, NUM_SITES);
	msScaleDataAll(1e3, r55_rescheck_i, NUM_SITES);//convert to uA
	//namearray( "test", NAMEARRAY_APUADC, APU23_VBB_VOOS_GP, -1 );

	apu12mv( APU22_CC_SC_GP, 400, 13 );
	RESULTS_STR r55_rescheck_v[NUM_SITES];
	groupgetresults(r55_rescheck_v, NUM_SITES);

	//Display results
	FOR_EACH_SITE(site)
		datalog(site, \
		site == 0 ?	"APU23_FV=3_MI_KELVIN-MODE_PIN_TO_VI_AND_BUSA_KM13A-C_1R55_APU23_FI=0_BUSA_TO_VI" :	\
		site == 1 ?	"APU47_FV=3_MI_KELVIN-MODE_PIN_TO_VI_AND_BUSA_KM29A-C_2R55_APU23_FI=0_BUSA_TO_VI" :	\
		site == 2 ?	"APU71_FV=3_MI_KELVIN-MODE_PIN_TO_VI_AND_BUSA_KM11B-C_3R55_APU23_FI=0_BUSA_TO_VI" :	\
					"APU95_FV=3_MI_KELVIN-MODE_PIN_TO_VI_AND_BUSA_KM29B-C_4R55_APU23_FI=0_BUSA_TO_VI"	\
		, \
		r55_rescheck_i[site].value, "uA", 20, 0.2);

	//Display results
	FOR_EACH_SITE(site)
		datalog(site, \
		site == 0 ?	"APU23_FV=3_KELVIN-MODE_PIN_TO_VI_AND_BUSA_KM13A-C_1R55_APU23_FI=0_MV_BUSA_TO_VI" :	\
		site == 1 ?	"APU47_FV=3_KELVIN-MODE_PIN_TO_VI_AND_BUSA_KM29A-C_2R55_APU23_FI=0_MV_BUSA_TO_VI" :	\
		site == 2 ?	"APU71_FV=3_KELVIN-MODE_PIN_TO_VI_AND_BUSA_KM11B-C_3R55_APU23_FI=0_MV_BUSA_TO_VI" :	\
					"APU95_FV=3_KELVIN-MODE_PIN_TO_VI_AND_BUSA_KM29B-C_4R55_APU23_FI=0_MV_BUSA_TO_VI"	\
		, \
		r55_rescheck_v[site].value, "V", 3, 0.2);

	//cleanup
	apu12set( APU23_VBB_VOOS_GP, APU12_FV, 0.0, APU12_30V, APU12_1MA, APU12_PIN_TO_VI_AND_BUSA );
	lwait(5 MS);
	apu12set( APU23_VBB_VOOS_GP, APU12_OFF, 0.0, APU12_30V, APU12_1MA, APU12_PIN_TO_VI_AND_BUSA );
	apu12set( APU23_VBB_VOOS_GP, APU12_OFF, 0.0, APU12_30V, APU12_1MA, APU12_PIN_TO_VI );
	lwait(5 MS);
	apu12set( APU22_CC_SC_GP, APU12_OFF, 0.0, APU12_10V, APU12_1MA, APU12_BUSA_TO_VI );
	apu12set( APU22_CC_SC_GP, APU12_OFF, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	lwait(1 MS);
	gpropenm(GPM13_UP4_UP12_FLT_OR_APU23_APU71); lwait(3 MS);
	gpropenm(GPM29_UP8_UP16_FLT_OR_APU47_APU95); lwait(3 MS);
	apu12kelvinmode(APU23_VBB_VOOS_GP, APU12_KELVIN_OFF );
	
	//Using site 1 for node/net/refdes references, let's check the path between provisions at UP4 and HCM13D
	//Connect SPU3 to UP4
	gprclosem(GPM14_UP4_UP12_FLT_OR_SPU3H_SPU31H); lwait(3 MS);
	gprclosem(GPM30_UP8_UP16_FLT_OR_SPU11H_SPU39H); lwait(3 MS);

	//Ensure that APU23 is not connected to UP4 for the meantime
	gpropenm(GPM13_UP4_UP12_FLT_OR_APU23_APU71); lwait(3 MS);
	
	//Ensure that MTX2 is not connected to MPU_88A high side
	cbitopen(C38_MPUHL_QMS_to_MTX); lwait(3 MS);
	
	//Ensure that the high side of MPU_88A high side is connected to the HCM13 input
	gpropenm(GPM7_HCM12_HCM13_MPU88H_OR_MPU88L); lwait(3 MS);
	
	//Ensure that the MPU_88A high side and low side are not shorted through HCM14 & HCM15 provisions
	gpropenm(GPM8_HCM14_HCM15_MPU88H_OR_MPU88L); lwait(3 MS);
	
	//Connect HCM13 input to HCM13D
	hcmuxon( MPU_HCM1_GP, HCMxD_Relay , HCMUX_RESET_ON, HCMUX_WAIT_ON );
	
	//Ensure that MPU_88A low side connection remains connected to GND
	gpropenm(GPM31_MPU88AL_PGND_MPU88ALDIF); lwait(3 MS);
	gpropenm(GPM32_MPU89BL_PGND_MPU89BLDIF); lwait(3 MS);

	//Turn on MPU_88A in preparation for voltage measurements from UP4 node  
	mpuset( MPU_GP, MPU_FI_HI_CHAN, MPU_10V_4MA, 0.0, 2, -2 );
	lwait(500);

	//Force 1V using SPU3
	sp100set( SPU3_UP4_VBB_S1_GP, SP_FV, 1, SP_10V, SP_2MA );
	lwait(1 MS);

	//Measure voltage at UP4 node using MPU_88A
	RESULTS_STR spu3_fv1_mpu88_mv[NUM_SITES];
	mpumv( MPU_GP, 4000, 13.0 );
	groupgetresults( spu3_fv1_mpu88_mv, NUM_SITES );

	//Discharge node and turn off SPU
	sp100set( SPU3_UP4_VBB_S1_GP, SP_FV, 0, SP_10V, SP_2MA );
	lwait(10 MS);
	sp100set( SPU3_UP4_VBB_S1_GP, SP_OFF, 0.0, SP_10V, SP_2MA );

	//Display results
	FOR_EACH_SITE(site)
		datalog(site, \
		site == 0 ?	"SPU3_FV=1_KM14A-C_MPU_88A_MV_KM7AB-O_HCM13D" :	\
		site == 1 ?	"SPU11_FV=1_KM30A-C_MPU_89B_MV_KM15AB-O_HCM1D" :	\
		site == 2 ?	"SPU31_FV=1_KM14B-C_MPU_90C_MV_KM7CD-O_HCM5D" :	\
					"SPU39_FV=1_KM30B-C_MPU_91D_MV_KM15CD-O_HCM9D"	\
		, \
		spu3_fv1_mpu88_mv[site].value, "V", 1, 0.2);

	//Disconnect SPU3 from UP4
	gpropenm(GPM14_UP4_UP12_FLT_OR_SPU3H_SPU31H); lwait(3 MS);
	gpropenm(GPM30_UP8_UP16_FLT_OR_SPU11H_SPU39H); lwait(3 MS);

	//Connect APU23 to UP4
	gprclosem(GPM13_UP4_UP12_FLT_OR_APU23_APU71); lwait(3 MS);
	gprclosem(GPM29_UP8_UP16_FLT_OR_APU47_APU95); lwait(3 MS);

	//Force 1V using APU23
	apu12set( APU23_VBB_VOOS_GP, APU12_FV, 1, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
	lwait(1 MS);

	//Measure voltage at UP4 node using MPU_88A
	RESULTS_STR apu23_fv1_mpu88_mv[NUM_SITES];
	mpumv( MPU_GP, 4000, 13.0 );
	groupgetresults( apu23_fv1_mpu88_mv, NUM_SITES );

	//Discharge node and turn off APU
	apu12set( APU23_VBB_VOOS_GP, APU12_FV, 0.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
	lwait(10 MS);
	apu12set( APU23_VBB_VOOS_GP, APU12_OFF, 0.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );

	//Display results
	FOR_EACH_SITE(site)
		datalog(site, \
		site == 0 ?	"APU23_FV=1_KM13A-C_MPU_88A_MV_KM7AB-O_HCM13D" :	\
		site == 1 ?	"APU47_FV=1_KM29A-C_MPU_89B_MV_KM15AB-O_HCM1D" :	\
		site == 2 ?	"APU71_FV=1_KM11B-C_MPU_90C_MV_KM7CD-O_HCM5D" :	\
					"APU95_FV=1_KM29B-C_MPU_91D_MV_KM15CD-O_HCM9D"	\
		, \
		apu23_fv1_mpu88_mv[site].value, "V", 1, 0.2);

	//cleanup
	mpuset( MPU_GP, MPU_OFF, MPU_10V_4MA, 0.0, 0.0, 0.0 );
	gpropenm(GPM13_UP4_UP12_FLT_OR_APU23_APU71); lwait(3 MS);
	gpropenm(GPM29_UP8_UP16_FLT_OR_APU47_APU95); lwait(3 MS);
	hcmuxoff( MPU_HCM1_GP, HCMxD_Relay , HCMUX_RESET_ON);

	//APU23 to SPU3 connection
	gprclosem(GPM13_UP4_UP12_FLT_OR_APU23_APU71); lwait(3 MS);
	gprclosem(GPM30_UP8_UP16_FLT_OR_SPU11H_SPU39H); lwait(3 MS);
	gprclosem(GPM14_UP4_UP12_FLT_OR_SPU3H_SPU31H); lwait(3 MS);
	gprclosem(GPM29_UP8_UP16_FLT_OR_APU47_APU95); lwait(3 MS);
	sp100set( SPU3_UP4_VBB_S1_GP, SP_FI, 0, SP_10V, SP_2MA );
	lwait(1 MS);
	apu12set( APU23_VBB_VOOS_GP, APU12_FV, 1.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
	lwait(1 MS);
	
	//Measure voltage at UP4 node using SPU3
	RESULTS_STR apu23_fv1_spu3_mv[NUM_SITES];
	sp100mv( SPU3_UP4_VBB_S1_GP, SP_MV_1X, SP_MI_1X , 400, 13.0 );
	groupgetresults( apu23_fv1_spu3_mv, NUM_SITES );

	//Discharge node and turn off APU & SPU
	apu12set( APU23_VBB_VOOS_GP, APU12_FV, 0.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
	lwait(10 MS);
	apu12set( APU23_VBB_VOOS_GP, APU12_OFF, 0.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
	sp100set( SPU3_UP4_VBB_S1_GP, SP_FV, 0, SP_10V, SP_2MA );

	//Display results
	FOR_EACH_SITE(site)
		datalog(site, \
		site == 0 ?	"APU23_FV=1_KM13A-C_SPU3_MV_KM14A-C" :	\
		site == 1 ?	"APU47_FV=1_KM29A-C_SPU11_MV_KM30A-C" :	\
		site == 2 ?	"APU71_FV=1_KM11B-C_SPU31_MV_KM13B-C" :	\
					"APU95_FV=1_KM29B-C_SPU39_MV_KM30B-C"	\
		, \
		apu23_fv1_spu3_mv[site].value, "V", 1, 0.2);

	//cleanup
	gpropenm(GPM13_UP4_UP12_FLT_OR_APU23_APU71); lwait(3 MS);
	gpropenm(GPM30_UP8_UP16_FLT_OR_SPU11H_SPU39H); lwait(3 MS);
	gpropenm(GPM14_UP4_UP12_FLT_OR_SPU3H_SPU31H); lwait(3 MS);
	gpropenm(GPM29_UP8_UP16_FLT_OR_APU47_APU95); lwait(3 MS);
	sp100set( SPU3_UP4_VBB_S1_GP, SP_OFF, 0, SP_10V, SP_2MA );
	
	//Let's check the value of 1C2 (~100nF) here
	//Using APU23
	gprclosem(GPM13_UP4_UP12_FLT_OR_APU23_APU71); lwait(3 MS);
	gprclosem(GPM29_UP8_UP16_FLT_OR_APU47_APU95); lwait(3 MS);
	
	//Source 100uA and get the voltage measurments after approximately 5mS. Use C = I * (dt / dv) to get a rough estimate of the line capacitance
	apu12set( APU23_VBB_VOOS_GP, APU12_FI, 0.1, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	apu12mv( APU23_VBB_VOOS_GP, 400, 13.0 );
	apu12set( APU23_VBB_VOOS_GP, APU12_FV, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI ); //discharge node after
	lwait(10 MS);
	RESULTS_STR apu23_fi100u_xc1[NUM_SITES];
	groupgetresults( apu23_fi100u_xc1, NUM_SITES );
	namearray( "apu23_fi100u_xc1", NAMEARRAY_APUADC, APU23_VBB_VOOS_GP, -1 );
	average( "apu23_fi100u_xc1", 385, 385 ); //~5.005mS
	groupgetresults( apu23_fi100u_xc1, NUM_SITES );//repurpose results structure

	FOR_EACH_SITE(site)
		apu23_fi100u_xc1[site].value = 0.0001 * (0.005005 / apu23_fi100u_xc1[site].value);

	msScaleDataAll(1e9, apu23_fi100u_xc1, NUM_SITES);//convert to nF

	//Display results
	FOR_EACH_SITE(site)
		datalog(site, \
		site == 0 ?	"APU23_FI=100u_5ms_KM13A-C_1C2" :	\
		site == 1 ?	"APU47_FI=100u_5ms_KM29A-C_2C2" :	\
		site == 2 ?	"APU71_FI=100u_5ms_KM11B-C_3C2" :	\
					"APU95_FI=100u_5ms_KM29B-C_4C2"		\
		, \
		apu23_fi100u_xc1[site].value, "nF", 100, 0.2);
	
	//Let's check the value of 1C1 || 1C2 (2.2 uF + 100nF) here
	//Connect 1C1
	cbitclose(C7_2p2UF_to_BLEEDER_or_VBB); lwait(3 MS);
	
	//Source 1mA and get the voltage measurments after approximately 5mS. Use C = I * (dt / dv) to get a rough estimate of the line capacitance
	apu12set( APU23_VBB_VOOS_GP, APU12_FI, 1, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	apu12mv( APU23_VBB_VOOS_GP, 400, 13.0 );
	apu12set( APU23_VBB_VOOS_GP, APU12_FV, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI ); //discharge node after
	lwait(10 MS);
	RESULTS_STR apu23_fi1m_xc1_xc2[NUM_SITES];
	groupgetresults( apu23_fi1m_xc1_xc2, NUM_SITES );
	namearray( "apu23_fi1m_xc1_xc2", NAMEARRAY_APUADC, APU23_VBB_VOOS_GP, -1 );
	average( "apu23_fi1m_xc1_xc2", 385, 385 ); //~5.005mS
	groupgetresults( apu23_fi1m_xc1_xc2, NUM_SITES );//repurpose results structure

	FOR_EACH_SITE(site)
		apu23_fi1m_xc1_xc2[site].value = 0.001 * (0.005005 / apu23_fi1m_xc1_xc2[site].value);

	msScaleDataAll(1e6, apu23_fi1m_xc1_xc2, NUM_SITES);//convert to uF

	//Display results
	FOR_EACH_SITE(site)
		datalog(site, \
		site == 0 ?	"APU23_FI=1m_5ms_KM13A-C_1C1||1C2_1K7-C" :	\
		site == 1 ?	"APU47_FI=1m_5ms_KM29A-C_2C1||2C2_2K7-C" :	\
		site == 2 ?	"APU71_FI=1m_5ms_KM11B-C_3C1||3C2_3K7-C" :	\
					"APU95_FI=1m_5ms_KM29B-C_4C1||4C2_4K7-C"	\
		, \
		apu23_fi1m_xc1_xc2[site].value, "uF", 2.3, 0.2);
	
	//cleanup
	cbitopen(C7_2p2UF_to_BLEEDER_or_VBB); lwait(3 MS);
	apu12set( APU23_VBB_VOOS_GP, APU12_OFF, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	gpropenm(GPM13_UP4_UP12_FLT_OR_APU23_APU71); lwait(3 MS);
	gpropenm(GPM29_UP8_UP16_FLT_OR_APU47_APU95); lwait(3 MS);
//------------------------------------------VBB END--------------------------------------------

//------------------------------------------VREG START--------------------------------------------
	etsprintf("VREG\n");
	//Using site 1 for node/net/refdes references, let's check the path between provisions at MTX0 and HCM15D 
	//Turn off relevant instruments
	mpuset( MPU_GP, MPU_OFF, MPU_10V_4MA, 0.0, 0.0, 0.0 );
	sp100set( SPU2_MTX_VREG_UP3_CC_GP, SP_OFF, 0.0, SP_10V, SP_2MA );
	apu12set( APU15_VREG_CP1_GP, APU12_OFF, 0.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
	lwait(1 MS);

	//Ensure that MTX2 is not connected to MPU_88A high side
	cbitopen(C38_MPUHL_QMS_to_MTX); lwait(3 MS);

	//Ensure that the MPU_88A high side and low side are not shorted through HCM12 & HCM13 provisions
	gpropenm(GPM7_HCM12_HCM13_MPU88H_OR_MPU88L); lwait(3 MS);

	//Ensure that the high side of MPU_88A high side is connected to the HCM15 input
	gpropenm(GPM8_HCM14_HCM15_MPU88H_OR_MPU88L); lwait(3 MS);

	//Connect HCM15 input to HCM15D
	hcmuxon( MPU_HCM3_GP, HCMxD_Relay , HCMUX_RESET_ON, HCMUX_WAIT_ON );
	
	//Ensure that MPU_88A low side connection remains connected to GND
	gpropenm(GPM31_MPU88AL_PGND_MPU88ALDIF); lwait(3 MS);
	gpropenm(GPM32_MPU89BL_PGND_MPU89BLDIF); lwait(3 MS);

	//Turn on MPU_88A in preparation for voltage measurements from MTX0 node  
	mpuset( MPU_GP, MPU_FI_HI_CHAN, MPU_10V_4MA, 0.0, 2, -2 );
	lwait(500);

	//Connect SPU2 to MTX0
	maton( MTX_SPU2H_GP, MTX0_VREG_GP, TRUE );

	//Ensure that the SPU2 low side remains connected to GND
	gpropenk( GPK_SPU2_to_GND_or_DIFF_GP ); lwait(3 MS);

	//Force 1V using SPU2
	sp100set( SPU2_MTX_VREG_UP3_CC_GP, SP_FV, 1.0, SP_10V, SP_2MA );

	//Measure voltage at UP4 MTX0 using MPU_88A
	RESULTS_STR spu2_fv1_mpu88_mv[NUM_SITES];
	mpumv( MPU_GP, 4000, 13.0 );
	groupgetresults( spu2_fv1_mpu88_mv, NUM_SITES );

	//Discharge node and turn off SPU
	sp100set( SPU2_MTX_VREG_UP3_CC_GP, SP_FV, 0.0, SP_10V, SP_2MA );
	lwait(10 MS);
	sp100set( SPU2_MTX_VREG_UP3_CC_GP, SP_OFF, 0.0, SP_10V, SP_2MA );

	//Display results
	FOR_EACH_SITE(site)
		datalog(site, \
		site == 0 ?	"SPU2_FV=1_MTX2-MTX0_MPU_88A_MV_KM8AB-O_HCM15D" :	\
		site == 1 ?	"SPU10_FV=1_MTX6-MTX4_MPU_89B_MV_KM16AB-O_HCM3D" :	\
		site == 2 ?	"SPU30_FV=1_MTX10-MTX8_MPU_90C_MV_KM8CD-O_HCM7D" :	\
					"SPU38_FV=1_MTX14-MTX12_MPU_91D_MV_KM16CD-O_HCM11D"	\
		, \
		spu2_fv1_mpu88_mv[site].value, "V", 1, 0.2);

	//Disonnect SPU2 from MTX0
	matoff( MTX_SPU2H_GP, MTX0_VREG_GP, TRUE );

	//Connect APU15 to MTX0
	cbitclose(C9_APU_to_CP1_or_VREG); lwait(3 MS);

	//Force 1V using APU15
	apu12set( APU15_VREG_CP1_GP, APU12_FV, 1.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );

	//Measure voltage at UP4 MTX0 using MPU_88A
	RESULTS_STR apu15_fv1_mpu88_mv[NUM_SITES];
	mpumv( MPU_GP, 4000, 13.0 );
	groupgetresults( apu15_fv1_mpu88_mv, NUM_SITES );

	//Discharge node and turn off APU
	apu12set( APU15_VREG_CP1_GP, APU12_FV, 0.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
	lwait(10 MS);
	apu12set( APU15_VREG_CP1_GP, APU12_OFF, 0.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );

	//Display results
	FOR_EACH_SITE(site)
		datalog(site, \
		site == 0 ?	"APU15_FV=1_1K9-C_MPU_88A_MV_KM8AB-O_HCM15D-C" :	\
		site == 1 ?	"APU39_FV=1_2K9-C_MPU_89B_MV_KM16AB-O_HCM3D-C" :	\
		site == 2 ?	"APU63_FV=1_3K9-C_MPU_90C_MV_KM8CD-O_HCM7D-C" :		\
					"APU87_FV=1_4K9-C_MPU_91D_MV_KM16CD-O_HCM11D-C"		\
		, \
		apu15_fv1_mpu88_mv[site].value, "V", 1, 0.2);
	
	//cleanup
	mpuset( MPU_GP, MPU_OFF, MPU_10V_4MA, 0.0, 0.0, 0.0 );
	cbitopen(C9_APU_to_CP1_or_VREG); lwait(3 MS);
	hcmuxoff( MPU_HCM3_GP, HCMxD_Relay , HCMUX_RESET_ON);

	//Let's check the value of 1C4 (~100nF) here
	//Using APU15
	cbitclose(C9_APU_to_CP1_or_VREG); lwait(3 MS);
	
	//Source 100uA and get the voltage measurments after approximately 5mS. Use C = I * (dt / dv) to get a rough estimate of the line capacitance
	apu12set( APU15_VREG_CP1_GP, APU12_FI, 0.1, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	apu12mv( APU15_VREG_CP1_GP, 400, 13.0 );
	apu12set( APU15_VREG_CP1_GP, APU12_FV, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI ); //discharge node after
	lwait(10 MS);
	RESULTS_STR apu15_fi100u_xc4[NUM_SITES];
	groupgetresults( apu15_fi100u_xc4, NUM_SITES );
	namearray( "apu15_fi100u_xc4", NAMEARRAY_APUADC, APU15_VREG_CP1_GP, -1 );
	average( "apu15_fi100u_xc4", 385, 385 ); //~5.005mS
	groupgetresults( apu15_fi100u_xc4, NUM_SITES );//repurpose results structure

	FOR_EACH_SITE(site)
		apu15_fi100u_xc4[site].value = 0.0001 * (0.005005 / apu15_fi100u_xc4[site].value);

	msScaleDataAll(1e9, apu15_fi100u_xc4, NUM_SITES);//convert to nF

	//Display results
	FOR_EACH_SITE(site)
		datalog(site, \
		site == 0 ?	"APU15_FI=100u_5ms_1K9-C_1C4" :	\
		site == 1 ?	"APU39_FI=100u_5ms_2K9-C_2C4" :	\
		site == 2 ?	"APU63_FI=100u_5ms_3K9-C_3C4" :	\
					"APU87_FI=100u_5ms_4K9-C_4C4"	\
		, \
		apu15_fi100u_xc4[site].value, "nF", 100, 0.2);
	
	//Let's check the value of 1C4 || 1C5 (100nF + 2.2uF) here
	//Connect 1C5
	cbitclose(C11_2p2UF_to_BLEEDER_or_VREG); lwait(3 MS);
	
	//Source 1mA and get the voltage measurments after approximately 5mS. Use C = I * (dt / dv) to get a rough estimate of the line capacitance
	apu12set( APU15_VREG_CP1_GP, APU12_FI, 1, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	apu12mv( APU15_VREG_CP1_GP, 400, 13.0 );
	apu12set( APU15_VREG_CP1_GP, APU12_FV, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI ); //discharge node after
	lwait(10 MS);
	RESULTS_STR apu15_fi1m_xc4_xc5[NUM_SITES];
	groupgetresults( apu15_fi1m_xc4_xc5, NUM_SITES );
	namearray( "apu15_fi1m_xc4_xc5", NAMEARRAY_APUADC, APU15_VREG_CP1_GP, -1 );
	average( "apu15_fi1m_xc4_xc5", 385, 385 ); //~5.005mS
	groupgetresults( apu15_fi1m_xc4_xc5, NUM_SITES );//repurpose results structure

	FOR_EACH_SITE(site)
		apu15_fi1m_xc4_xc5[site].value = 0.001 * (0.005005 / apu15_fi1m_xc4_xc5[site].value);

	msScaleDataAll(1e6, apu15_fi1m_xc4_xc5, NUM_SITES);//convert to uF

	//Display results
	FOR_EACH_SITE(site)
		datalog(site, \
		site == 0 ?	"APU15_FI=1m_5ms_1K9-C_1C4||1C5_1K11-C" :	\
		site == 1 ?	"APU49_FI=1m_5ms_2K9-C_2C4||2C5_2K11-C" :	\
		site == 2 ?	"APU63_FI=1m_5ms_3K9-C_3C4||3C5_3K11-C" :	\
					"APU87_FI=1m_5ms_4K9-C_4C4||4C5_4K11-C"		\
		, \
		apu15_fi1m_xc4_xc5[site].value, "uF", 2.3, 0.2);
	
	//cleanup
	cbitopen(C11_2p2UF_to_BLEEDER_or_VREG); lwait(3 MS);
	apu12set( APU15_VREG_CP1_GP, APU12_OFF, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	cbitopen(C9_APU_to_CP1_or_VREG); lwait(3 MS);
//------------------------------------------VREG END--------------------------------------------

//------------------------------------------VBRG START--------------------------------------------
	etsprintf("VBRG\n");
	//Turn off relevant resources first
	sp100set( SPU0_MTX_VBRG_UP1_CA_GP, SP_OFF, 0.0, SP_10V, SP_2MA );
	
	//The only provision we have for VBRG pin is SPU0 routed through MTX0-MTX1 and K12
	//Idea here is to force 5V in DRV mode then measure voltage
	//In normal FV operation, for some reason, in a forced fail state (K12 intentionally open)
	//When forcing 5V, the remote sense reads 5V (with expected kelvin alarms)
	//When operating in DRV mode, and leaving K12 intentionally open, we have a consistent fail mode
	//Fail mode in DRV mode shows voltage measurements reading considerably less than what we are forcing
	//Passing results with K12 actuated returns what the forcing voltage is
	//Hence why we use DRV mode for this particular board diagnostics

	//Isolate SPU0
	gpropenm(GPM_UP1_SPU_GP); lwait(3 MS);

	//Connect SPU0 and set to driver mode
	maton(MTX_SPU0H_GP, MTX1_VBRG_GP, TRUE); lwait(3 MS);

	//Connect MTX1 output to VBRG
	cbitclose(C12_VBRG_to_VBB_or_MTX1); lwait(3 MS);
	
	//Force 5V and measure current
	sp100set( SPU0_MTX_VBRG_UP1_CA_GP, SP_DRV_18BIT, 0.0, SP_10V, SP_2MA );
	//sp100set( SPU0_MTX_VBRG_UP1_CA_GP, SP_FV, 5, SP_10V, SP_2MA );
	sp100set( SPU0_MTX_VBRG_UP1_CA_GP, SP_DRV_18BIT, 5, SP_10V, SP_2MA );
	lwait(1 MS);
	sp100mv( SPU0_MTX_VBRG_UP1_CA_GP, SP_MV_1X, SP_MI_1X , 400, 13.0 );
	RESULTS_STR spu0_drv_fv5_spu0_mv[NUM_SITES];
	groupgetresults( spu0_drv_fv5_spu0_mv, NUM_SITES );
	sp100set( SPU0_MTX_VBRG_UP1_CA_GP, SP_DRV_18BIT, 0.0, SP_10V, SP_2MA );
	lwait(2 MS);
	sp100set( SPU0_MTX_VBRG_UP1_CA_GP, SP_OFF, 0.0, SP_10V, SP_2MA );
	
	//Display results
	FOR_EACH_SITE(site)
		datalog(site, \
		site == 0 ?	"SPU0_FV=5_DRV18_MV_KM3A-O_MTX0-MTX1_1K12-C" :	\
		site == 1 ?	"SPU8_FV=5_DRV18_MV_KM19A-O_MTX4-MTX8_2K12-C" :	\
		site == 2 ?	"SPU26_FV=5_DRV18_MV_KM3B-O_MTX8-MTX9_3K12-C" :	\
					"SPU36_FV=5_DRV18_MV_KM19B-O_MTX12-MTX13_4K12-C"	\
		, \
		spu0_drv_fv5_spu0_mv[site].value, "V", 5.0, 0.1);

	//cleanup
	cbitopen(C12_VBRG_to_VBB_or_MTX1); lwait(3 MS);
	matoff(MTX_SPU0H_GP, MTX1_VBRG_GP, TRUE); lwait(3 MS);
//------------------------------------------VBRG END--------------------------------------------


//------------------------------------------CP1 & CP2 START--------------------------------------------
	etsprintf("CP1\n");
	//Turn off relevant instruments
	mpuset( MPU_GP, MPU_OFF, MPU_10V_4MA, 0.0, 0.0, 0.0 );
	apu12set( APU15_VREG_CP1_GP, APU12_OFF, 0.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
	apu12set( APU19_SCK_CP2_GP, APU12_OFF, 0.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
	lwait(1 MS);
	
	//Ensure that APU15 remains connected to net provision connecting to CP1
	cbitopen(C9_APU_to_CP1_or_VREG); lwait(3 MS);

	//Connect APU15 to CP1 by toggling K47
	cbitclose(C47_APU_to_SCK_or_CP2); lwait(3 MS);
	
	//Ensure that the MPU_88A high side and low side are not shorted through HCM12 & HCM13 provisions
	gpropenm(GPM7_HCM12_HCM13_MPU88H_OR_MPU88L); lwait(3 MS);

	//Ensure that the high side of MPU_88A high side is connected to the HCM14 input
	gpropenm(GPM8_HCM14_HCM15_MPU88H_OR_MPU88L); lwait(3 MS);

	//Connect HCM14 input to HCM14D
	hcmuxon( MPUH_HCM2_GP, HCMxD_Relay , HCMUX_RESET_ON, HCMUX_WAIT_ON );
	
	//Ensure that MPU_88A low side connection remains connected to GND
	gpropenm(GPM31_MPU88AL_PGND_MPU88ALDIF); lwait(3 MS);
	gpropenm(GPM32_MPU89BL_PGND_MPU89BLDIF); lwait(3 MS);

	//Turn on MPU_88A in preparation for voltage measurements from CP1 node  
	mpuset( MPU_GP, MPU_FI_HI_CHAN, MPU_10V_4MA, 0.0, 2, -2 );
	lwait(500);

	//Force 1V using APU15
	apu12set( APU15_VREG_CP1_GP, APU12_FV, 1.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );

	//Measure voltage at CP1 using MPU_88A
	//RESULTS_STR apu15_fv1_mpu88_mv[NUM_SITES]; Existing results structure, repurpose here
	mpumv( MPU_GP, 4000, 13.0 );
	groupgetresults( apu15_fv1_mpu88_mv, NUM_SITES );

	//Discharge node and turn off APU
	apu12set( APU15_VREG_CP1_GP, APU12_FV, 0.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
	lwait(10 MS);
	apu12set( APU15_VREG_CP1_GP, APU12_OFF, 0.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );

	//Display results
	FOR_EACH_SITE(site)
		datalog(site, \
		site == 0 ?	"APU15_FV=1_1K9-O_1K46-C_MPU_88A_MV_KM8AB-O_HCM14D" :	\
		site == 1 ?	"APU39_FV=1_2K9-O_2K46-C_MPU_89B_MV_KM16AB-O_HCM2D" :	\
		site == 2 ?	"APU63_FV=1_3K9-O_3K46-C_MPU_90C_MV_KM8CD-O_HCM6D" :	\
					"APU87_FV=1_4K9-O_4K46-C_MPU_91D_MV_KM16CD-O_HCM10D"	\
		, \
		apu15_fv1_mpu88_mv[site].value, "V", 1, 0.2);
	
	//cleanup
	mpuset( MPU_GP, MPU_OFF, MPU_10V_4MA, 0.0, 0.0, 0.0 );
	cbitopen(C47_APU_to_SCK_or_CP2); lwait(3 MS);
	hcmuxoff( MPUH_HCM2_GP, HCMxD_Relay , HCMUX_RESET_ON);

	//Check using SPU inplace of MPU
	//Connect APU15 to CP1 by toggling K47
	cbitclose(C47_APU_to_SCK_or_CP2); lwait(3 MS);

	//Connect SPU0 to MTX2 
	maton(MTX_SPU0H_GP, MTX2_MPU88A_H_HCM_GP, TRUE);

	//Connect MTX2 to MPU88A
	cbitclose(C38_MPUHL_QMS_to_MTX); lwait(3 MS);

	//Ensure that the MPU_88A high side and low side are not shorted through HCM12 & HCM13 provisions
	gpropenm(GPM7_HCM12_HCM13_MPU88H_OR_MPU88L); lwait(3 MS);

	//Ensure that the high side of MPU_88A high side is connected to the HCM14 input
	gpropenm(GPM8_HCM14_HCM15_MPU88H_OR_MPU88L); lwait(3 MS);

	//Connect HCM14 input to HCM14D
	hcmuxon( MPUH_HCM2_GP, HCMxD_Relay , HCMUX_RESET_ON, HCMUX_WAIT_ON );
	
	//Ensure that MPU_88A low side connection remains connected to GND
	gpropenm(GPM31_MPU88AL_PGND_MPU88ALDIF); lwait(3 MS);
	gpropenm(GPM32_MPU89BL_PGND_MPU89BLDIF); lwait(3 MS);
	
	//Turn on SPU0 in preparation for voltage measurements from CP1 node
	sp100set( SPU0_MTX_VBRG_UP1_CA_GP, SP_FI, 0.0, SP_10V, SP_2MA );

	//Force 1V using APU15
	apu12set( APU15_VREG_CP1_GP, APU12_FV, 1.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );

	//Measure voltage at CP1 using SPU0
	RESULTS_STR apu15_fv1_spu0_mv[NUM_SITES];
	sp100mv( SPU0_MTX_VBRG_UP1_CA_GP, SP_MV_1X, SP_MI_1X , 4000, 13.0 );
	groupgetresults( apu15_fv1_spu0_mv, NUM_SITES );

	//Discharge node and turn off APU
	apu12set( APU15_VREG_CP1_GP, APU12_FV, 0.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
	lwait(10 MS);
	apu12set( APU15_VREG_CP1_GP, APU12_OFF, 0.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );

	//Display results
	FOR_EACH_SITE(site)
		datalog(site, \
		site == 0 ?	"APU15_FV=1_1K9-O_1K46-C_SPU0_MV_MAT0-MAT2_1K38A-C_KM8AB-O_HCM14D" :	\
		site == 1 ?	"APU39_FV=1_2K9-O_2K46-C_SPU8_MV_MAT4-MAT6_2K38A-C_KM16AB-O_HCM2D" :	\
		site == 2 ?	"APU63_FV=1_3K9-O_3K46-C_SPU26_MV_MAT8-MAT10_3K38A-C_KM8CD-O_HCM6D" :	\
					"APU87_FV=1_4K9-O_4K46-C_SPU36_MV_MAT12-MAT14_4K38A-C_KM16CD-O_HCM10D"	\
		, \
		apu15_fv1_spu0_mv[site].value, "V", 1, 0.2);

	//Check SPU V/I using it as stimuli for 1V
	sp100set( SPU0_MTX_VBRG_UP1_CA_GP, SP_OFF, 0.0, SP_10V, SP_2MA );
	apu12set( APU15_VREG_CP1_GP, APU12_FI, 0.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );

	//Force 1V using SPU0
	sp100set( SPU0_MTX_VBRG_UP1_CA_GP, SP_FV, 1.0, SP_10V, SP_2MA );

	//Measure voltage at CP1 using APU15
	RESULTS_STR spu0_fv1_apu15_mv[NUM_SITES];
	apu12mv( APU15_VREG_CP1_GP, 4000, 13.0 );
	groupgetresults( spu0_fv1_apu15_mv, NUM_SITES );

	//Discharge node and turn off SPU0
	sp100set( SPU0_MTX_VBRG_UP1_CA_GP, SP_FV, 0.0, SP_10V, SP_2MA );
	lwait(10 MS);
	sp100set( SPU0_MTX_VBRG_UP1_CA_GP, SP_OFF, 1.0, SP_10V, SP_2MA );

	//Display results
	FOR_EACH_SITE(site)
		datalog(site, \
		site == 0 ?	"SPU0_FV=1_MAT0-MAT2_1K38A-C_KM8AB-O_HCM14D_APU15_MV_1K9-O_1K46-C" :	\
		site == 1 ?	"SPU8_FV=1_MAT4-MAT6_2K38A-C_KM16AB-O_HCM2D_APU39_MV_2K9-O_2K46-C" :	\
		site == 2 ?	"SPU26_FV=1_MAT8-MAT10_3K38A-C_KM8CD-O_HCM6D_APU63_MV_3K9-O_3K46-C" :	\
					"SPU36_FV=1_MAT12-MAT14_4K38A-C_KM16CD-O_HCM10D_APU87_MV_4K9-O_4K46-C"	\
		, \
		spu0_fv1_apu15_mv[site].value, "V", 1, 0.2);
	
	//cleanup
	apu12set( APU15_VREG_CP1_GP, APU12_OFF, 0.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
	cbitopen(C47_APU_to_SCK_or_CP2); lwait(3 MS);
	hcmuxoff( MPUH_HCM2_GP, HCMxD_Relay , HCMUX_RESET_ON);
	matoff(MTX_SPU0H_GP, MTX2_MPU88A_H_HCM_GP, TRUE);
	cbitopen(C38_MPUHL_QMS_to_MTX); lwait(3 MS);

	//Check C3 (~0.47F)
	//Ensure that APU15 remains connected to net provision connecting to CP1
	cbitopen(C9_APU_to_CP1_or_VREG); lwait(3 MS);

	//Connect APU15 to CP1 by toggling K47
	cbitclose(C47_APU_to_SCK_or_CP2); lwait(3 MS);

	//Connect APU19 to CP2
	cbitclose(C1_APU_to_STR_SDI_SCK_or_CS1M_CS2M_CP2); lwait(3 MS);
	cbitclose(C47_APU_to_SCK_or_CP2); lwait(3 MS);
	hcmuxoff( MPUH_HCM0_GP, HCMxD_Relay , HCMUX_RESET_ON); //Ensure HCM12 is disconnected

	//Ground CP2 node
	apu12set( APU19_SCK_CP2_GP, APU12_FV, 0.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );

	//Source 500uA and get the voltage measurments after approximately 5mS. Use C = I * (dt / dv) to get a rough estimate of the line capacitance
	apu12set( APU15_VREG_CP1_GP, APU12_FI, 0.5, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	apu12mv( APU15_VREG_CP1_GP, 400, 13.0 );
	apu12set( APU15_VREG_CP1_GP, APU12_FV, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI ); //discharge node after
	lwait(10 MS);
	RESULTS_STR apu15_fi500u_xc3[NUM_SITES];
	groupgetresults( apu15_fi500u_xc3, NUM_SITES );
	namearray( "apu15_fi500u_xc3", NAMEARRAY_APUADC, APU15_VREG_CP1_GP, -1 );
	average( "apu15_fi500u_xc3", 385, 385 ); //~5.005mS
	groupgetresults( apu15_fi500u_xc3, NUM_SITES );//repurpose results structure

	FOR_EACH_SITE(site)
		apu15_fi500u_xc3[site].value = 0.0005 * (0.005005 / apu15_fi500u_xc3[site].value);

	msScaleDataAll(1e9, apu15_fi500u_xc3, NUM_SITES);//convert to nF

	//Display results
	FOR_EACH_SITE(site)
		datalog(site, \
		site == 0 ?	"APU15_FI=500u_5ms_1K9-O_1K46-C_1C3_APU19_MV_1K1-C_1K47-C" :	\
		site == 1 ?	"APU39_FI=500u_5ms_2K9-O_1K46-C_2C3_APU43_MV_2K1-C_2K47-C" :	\
		site == 2 ?	"APU63_FI=500u_5ms_3K9-O_1K46-C_3C3_APU67_MV_3K1-C_3K47-C" :	\
					"APU87_FI=500u_5ms_4K9-O_1K46-C_4C3_APU91_MV_4K1-C_4K47-C"		\
		, \
		apu15_fi500u_xc3[site].value, "nF", 470, 0.2);
	
	//cleanup
	apu12set( APU15_VREG_CP1_GP, APU12_OFF, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	apu12set( APU19_SCK_CP2_GP, APU12_OFF, 0.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
	cbitopen(C1_APU_to_STR_SDI_SCK_or_CS1M_CS2M_CP2); lwait(3 MS);
	cbitopen(C47_APU_to_SCK_or_CP2); lwait(3 MS);
	apu12set( APU15_VREG_CP1_GP, APU12_OFF, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	apu12set( APU19_SCK_CP2_GP, APU12_OFF, 0.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );

	//CP2
	etsprintf("CP2\n");

	//Connect APU19 to CP2
	cbitclose(C1_APU_to_STR_SDI_SCK_or_CS1M_CS2M_CP2); lwait(3 MS);
	cbitclose(C47_APU_to_SCK_or_CP2); lwait(3 MS);
	
	//Ensure that the MPU_88A high side and low side are not shorted through HCM14 & HCM15 provisions
	gpropenm(GPM8_HCM14_HCM15_MPU88H_OR_MPU88L); lwait(3 MS);

	//Ensure that the high side of MPU_88A high side is connected to the HCM12 input
	gpropenm(GPM7_HCM12_HCM13_MPU88H_OR_MPU88L); lwait(3 MS);

	//Connect HCM12 input to HCM12D
	hcmuxon( MPUH_HCM0_GP, HCMxD_Relay , HCMUX_RESET_ON, HCMUX_WAIT_ON );
	
	//Ensure that MPU_88A low side connection remains connected to GND
	gpropenm(GPM31_MPU88AL_PGND_MPU88ALDIF); lwait(3 MS);
	gpropenm(GPM32_MPU89BL_PGND_MPU89BLDIF); lwait(3 MS);

	//Turn on MPU_88A in preparation for voltage measurements from CP1 node  
	mpuset( MPU_GP, MPU_FI_HI_CHAN, MPU_10V_4MA, 0.0, 2, -2 );
	lwait(500);

	//Force 1V using APU19
	apu12set( APU19_SCK_CP2_GP, APU12_FV, 1.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );

	//Measure voltage at CP2 using MPU_88A
	RESULTS_STR apu19_fv1_mpu88_mv[NUM_SITES];
	mpumv( MPU_GP, 4000, 13.0 );
	groupgetresults( apu19_fv1_mpu88_mv, NUM_SITES );

	//Discharge node and turn off APU
	apu12set( APU19_SCK_CP2_GP, APU12_FV, 0.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
	lwait(10 MS);
	apu12set( APU19_SCK_CP2_GP, APU12_OFF, 0.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );

	//Display results
	FOR_EACH_SITE(site)
		datalog(site, \
		site == 0 ?	"APU19_FV=1_1K1-C_1K47-C_MPU_88A_MV_KM7AB-O_HCM12D-C" :	\
		site == 1 ?	"APU43_FV=1_2K1-C_2K47-C_MPU_89B_MV_KM15AB-O_HCM0D-C" :	\
		site == 2 ?	"APU67_FV=1_3K1-C_3K47-C_MPU_90C_MV_KM7CD-O_HCM4D-C" :	\
					"APU91_FV=1_4K1-C_4K47-C_MPU_91D_MV_KM15CD-O_HCM8D-C"	\
		, \
		apu19_fv1_mpu88_mv[site].value, "V", 1, 0.2);
	
	//cleanup
	mpuset( MPU_GP, MPU_OFF, MPU_10V_4MA, 0.0, 0.0, 0.0 );
	cbitopen(C1_APU_to_STR_SDI_SCK_or_CS1M_CS2M_CP2); lwait(3 MS);
	cbitopen(C47_APU_to_SCK_or_CP2); lwait(3 MS);
	hcmuxoff( MPUH_HCM0_GP, HCMxD_Relay , HCMUX_RESET_ON);	
//------------------------------------------CP1 & CP2 END--------------------------------------------

//------------------------------------------GHB START--------------------------------------------


//------------------------------------------GHB END--------------------------------------------

//------------------------------------------Cx/Sx BOOTSTRAP CAPACITOR START--------------------------------------------
	etsprintf("Cx/Sx BOOTSTRAP CAPACITOR\n");
	//ground Sx node
	cbitclose(C2_APU_to_Sx);
	lwait(3 MS);
	
	//connect SPU to Cx
	gprclosem(GPM_UP1_SPU_GP);
	gprclosem(GPM_UP2_SPU_GP);
	gprclosem(GPM_UP3_SPU_GP);
	lwait(3 MS);

	//discharge
	apu12set( APU10_CA_SA_GP, APU12_FV, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	apu12set( APU11_CB_SB_GP, APU12_FV, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	apu12set( APU22_CC_SC_GP, APU12_FV, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	sp100set( SPU0_MTX_VBRG_UP1_CA_GP, SP_FV, 0.0, SP_10V, SP_2MA );
	sp100set( SPU1_UP2_CB_GP, SP_FV, 0.0, SP_10V, SP_2MA );
	sp100set( SPU2_MTX_VREG_UP3_CC_GP, SP_FV, 0.0, SP_10V, SP_2MA );
	lwait(15 MS);

	//Source 100uA and get the voltage measurments after approximately 5mS. Use C = I * (dt / dv) to get a rough estimate of the line capacitance
	sp100set( SPU0_MTX_VBRG_UP1_CA_GP, SP_FI, 0.1, SP_10V, SP_2MA );
	sp100mv( SPU0_MTX_VBRG_UP1_CA_GP, SP_MV_1X, SP_MI_1X, 400, 13.0 );
	sp100set( SPU0_MTX_VBRG_UP1_CA_GP, SP_FV, 0.0, SP_10V, SP_2MA ); //discharge node after
	lwait(10 MS);
	RESULTS_STR spu0_fi100u_xc6[NUM_SITES];
	groupgetresults( spu0_fi100u_xc6, NUM_SITES );
	namearray( "spu0_fi100u_xc6", NAMEARRAY_SP100_VADC, SPU0_MTX_VBRG_UP1_CA_GP, -1 );
	average( "spu0_fi100u_xc6", 385, 385 ); //~5.005mS
	groupgetresults( spu0_fi100u_xc6, NUM_SITES );//repurpose results structure

	//Source 100uA and get the voltage measurments after approximately 5mS. Use C = I * (dt / dv) to get a rough estimate of the line capacitance
	sp100set( SPU1_UP2_CB_GP, SP_FI, 0.1, SP_10V, SP_2MA );
	sp100mv( SPU1_UP2_CB_GP, SP_MV_1X, SP_MI_1X, 400, 13.0 );
	sp100set( SPU1_UP2_CB_GP, SP_FV, 0.0, SP_10V, SP_2MA ); //discharge node after
	lwait(10 MS);
	RESULTS_STR spu1_fi100u_xc6[NUM_SITES];
	groupgetresults( spu1_fi100u_xc6, NUM_SITES );
	namearray( "spu1_fi100u_xc6", NAMEARRAY_SP100_VADC, SPU1_UP2_CB_GP, -1 );
	average( "spu1_fi100u_xc6", 385, 385 ); //~5.005mS
	groupgetresults( spu1_fi100u_xc6, NUM_SITES );//repurpose results structure

	//Source 100uA and get the voltage measurments after approximately 5mS. Use C = I * (dt / dv) to get a rough estimate of the line capacitance
	sp100set( SPU2_MTX_VREG_UP3_CC_GP, SP_FI, 0.1, SP_10V, SP_2MA );
	sp100mv( SPU2_MTX_VREG_UP3_CC_GP, SP_MV_1X, SP_MI_1X, 400, 13.0 );
	sp100set( SPU2_MTX_VREG_UP3_CC_GP, SP_FV, 0.0, SP_10V, SP_2MA ); //discharge node after
	lwait(10 MS);
	RESULTS_STR spu2_fi100u_xc6[NUM_SITES];
	groupgetresults( spu2_fi100u_xc6, NUM_SITES );
	namearray( "spu2_fi100u_xc6", NAMEARRAY_SP100_VADC, SPU2_MTX_VREG_UP3_CC_GP, -1 );
	average( "spu2_fi100u_xc6", 385, 385 ); //~5.005mS
	groupgetresults( spu2_fi100u_xc6, NUM_SITES );//repurpose results structure

	FOR_EACH_SITE(site)
	{
		spu0_fi100u_xc6[site].value = 0.0001 * (0.005005 / spu0_fi100u_xc6[site].value);
		spu1_fi100u_xc6[site].value = 0.0001 * (0.005005 / spu1_fi100u_xc6[site].value);
		spu2_fi100u_xc6[site].value = 0.0001 * (0.005005 / spu2_fi100u_xc6[site].value);
	}

	msScaleDataAll(1e9, spu0_fi100u_xc6, NUM_SITES);//convert to nF
	msScaleDataAll(1e9, spu1_fi100u_xc6, NUM_SITES);//convert to nF
	msScaleDataAll(1e9, spu2_fi100u_xc6, NUM_SITES);//convert to nF

	//Display results
	FOR_EACH_SITE(site)
		datalog(site, \
		site == 0 ?	"SPU0_FI=100u_5ms_KM3-C_1C6_APU10_FV=0_1K2A-C" :	\
		site == 1 ?	"SPU8_FI=100u_5ms_KM19-C_2C6_APU34_FV=0_2K2A-C" :	\
		site == 2 ?	"SPU26_FI=100u_5ms_KM3-C_3C6_APU58_FV=0_3K2A-C" :	\
					"SPU36_FI=100u_5ms_KM19-C_4C6_APU82_FV=0_4K2A-C"		\
		, \
		spu0_fi100u_xc6[site].value, "nF", 68, 0.2);

	//Display results
	FOR_EACH_SITE(site)
		datalog(site, \
		site == 0 ?	"SPU1_FI=100u_5ms_KM3-C_1C6_APU11_FV=0_1K2A-C" :	\
		site == 1 ?	"SPU9_FI=100u_5ms_KM19-C_2C6_APU35_FV=0_2K2A-C" :	\
		site == 2 ?	"SPU27_FI=100u_5ms_KM3-C_3C6_APU59_FV=0_3K2A-C" :	\
					"SPU37_FI=100u_5ms_KM19-C_4C6_APU83_FV=0_4K2A-C"		\
		, \
		spu1_fi100u_xc6[site].value, "nF", 68, 0.2);

	//Display results
	FOR_EACH_SITE(site)
		datalog(site, \
		site == 0 ?	"SPU2_FI=100u_5ms_KM3-C_1C6_APU22_FV=0_1K2A-C" :	\
		site == 1 ?	"SPU10_FI=100u_5ms_KM19-C_2C6_APU46_FV=0_2K2A-C" :	\
		site == 2 ?	"SPU30_FI=100u_5ms_KM3-C_3C6_APU70_FV=0_3K2A-C" :	\
					"SPU38_FI=100u_5ms_KM19-C_4C6_APU94_FV=0_4K2A-C"		\
		, \
		spu2_fi100u_xc6[site].value, "nF", 68, 0.2);
	
	//cleanup
	apu12set( APU10_CA_SA_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	apu12set( APU11_CB_SB_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	apu12set( APU22_CC_SC_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	sp100set( SPU0_MTX_VBRG_UP1_CA_GP, SP_OFF, 0.0, SP_10V, SP_2MA );
	sp100set( SPU1_UP2_CB_GP, SP_OFF, 0.0, SP_10V, SP_2MA );
	sp100set( SPU2_MTX_VREG_UP3_CC_GP, SP_OFF, 0.0, SP_10V, SP_2MA );
	gpropenm(GPM_UP1_SPU_GP);
	gpropenm(GPM_UP2_SPU_GP);
	gpropenm(GPM_UP3_SPU_GP);
	cbitopen(C2_APU_to_Sx);
	lwait(3 MS);
//------------------------------------------Cx/Sx BOOTSTRAP CAPACITOR END--------------------------------------------


	//msSetSites(NUM_SITES, initial_sitestat);
	SetTestMainVariable(STOP_ON_FAIL, 1);
	etsprintf("BOARD CHECK END\n");

	//Revert alarm mask states
	alarmset( ALARM_CLAMP, OFF );
	alarmset( ALARM_OVERRANGE, OFF );
	alarmset( ALARM_KELVIN, OFF );
	return;
}

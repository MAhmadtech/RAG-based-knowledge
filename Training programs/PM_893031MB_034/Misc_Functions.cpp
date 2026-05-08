#include	"includes.h"

char	*FTL_desc[FTL_length_893031];
/*=========================================================================
FUNCTION:		Operator_Dialog_and_Pds_Init()
				
DESCRIPTION		run the operator pop up panels and load the pds datasheet

CREATED: 		09/19/02, L. Ziegler	
				
STATUS: 		
===========================================================================*/
void Operator_Dialog_and_Pds_Init()
{
	location = (TEST_FLOOR) drv.SelectTestFloor(PACKAGETEST, true);

	////char	*dut_option[]		= { "89303" };
	char	*dut_option[]		= { "893031" };
	////char	*temp_option[]		= { "Cold (-40°C)", "Room", "Hot (125°C)", "Eng Cold (0°C)", "Eng Hot (150°C)" };
	char	*temp_option[]		= { "-42", "25", "127", "Eng Cold (0°C)", "Eng Hot (150°C)" };
	////char	*temp_option_prb[]	= { "Cold (-40C)", "Room"};
	char	*temp_option_prb[]	= { "-42", "25"};
	////char	*ft_limits[]		= { "Final Test Limits", "CI Limits"};	
	////char	*ft_limits[]		= { "6400 HOT TEST 1ST PASS", "6500 HOT TEST 2ND PASS", "6600 COLD TEST 1ST PASS", "6605 COLD INLINE CI", "6206 AMBIENT CI ADD TEMP"};
	char	*ft_limits[]		= { "6400 HOT TEST 1ST PASS","6405 CI-INLINE HOT TEST 1ST PASS","6200 AMBIENT 1ST PASS","6205 CI-INLINE AMBIENT 1ST PASS","6606 CI COLD PASS - ADD TEMP"}; //aaranches
	char	*probe_options[]	= { "Pre-Bake", "Post-Bake" };
	////char	*package_options[]	= { "LP-20", "ET-32"};
	char	*package_options[]	= { "LP", "ET"};
	//char	*package_options[]	= { "LP-20"};
	char	*CAS_options[]		= { "11276","11278", "11885", "12119"};

	std::string dev = drv.Get_Entry("ALG_DEVICE");//JMV DEBUG
	BOOL	retry		= FALSE;
	int		retval;
	char	message[350], temp[100];
	HANDLER		mask[4];
	data_packet	configuration_data;

	int		site,
			ProductCheck=0,
			CAS_Num=0;
	//int		Integers[] = {8470},
	int		Integers[] = {0},
			CAS_list[] = {11276,11278,11885,12119};
	char	*InputDescription[] = {"CAS Check Code"};
	BOOL	CAS_retry = FALSE;

	SetTestMainVariable		( CONVERTUNITS, FALSE);
	SetDlogSort				( BY_PROGFLOW	);
	do
	{
	bool again = true;
	do
	{
		/////////////////////////////////////////////////////////////////////////////
		//	LOCATION
		/////////////////////////////////////////////////////////////////////////////
		//location = PACKAGETEST;	
		////location = (TEST_FLOOR) drv.SelectTestFloor();


		if(location == PACKAGETEST)
		{
			mask[0] = HANDTEST;
		//	mask[1] = RASCO2000TTL;
			mask[1] = RASCO2000;

			configuration_data = drv.Configure_popups(	dut_option,			sizeof(dut_option)/sizeof(char*),
														package_options,	sizeof(package_options)/sizeof(char*),
														CAS_options,		sizeof(CAS_options)/sizeof(char*), 
														NULL,				0,
														mask,				2,
														temp_option,		sizeof(temp_option) / sizeof(char*),
														ft_limits,			sizeof(ft_limits) / sizeof(char*) );

			////configuration_data = drv.Configure_popups(	dut_option,			sizeof(dut_option)/sizeof(char*),
			////											package_options,	sizeof(package_options)/sizeof(char*),
			////											CAS_options,		sizeof(CAS_options)/sizeof(char*), 
			////											NULL,				0,
			////											mask,				3,
			////											temp_option,		1,
			////											ft_limits,			1 );

			limits	= (TESTLIMITS) (configuration_data.Select_Operation_Option+1);

		}
		else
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
			limits = PRB_LIMITS;
			probepass = (PROBE_PASS) (configuration_data.Select_Operation_Option+1);

		}
	
		product = (PRODUCT) (configuration_data.Select_Product_Option+1);
		temperature = (TEMPER) (configuration_data.Select_Temp_Option+1);
		//temperature = ROOM;
		//limits	= (TESTLIMITS) (configuration_data.Select_Operation_Option+1);

		////if (temperature == COLD_0 || temperature == HOT_150)
		////	limits = ENG_LIMITS;

		//limits = FT_LIMITS;
		Handler2Use = configuration_data.Select_Handler_Option;
		package = (PACKAGE) (configuration_data.Select_Package_Option+1);

		cas_selected = (CAS) (configuration_data.Select_CAS_Option+1);

		drv.Initialize();

		if (limits == 1 || limits == 3) //if FT LIMITS aranches
		{
			limits = FT_LIMITS;
		}
		else //otherwise CI Limits
		{
			limits = CI_LIMITS;
		}
		
		if (temperature == COLD_0 || temperature == HOT_150)
			limits = ENG_LIMITS;
		

		//cas_selected =  (CAS) 1;

		//////int i;
		//////if(cas_selected==CAS_153)
		//////{
		//////	i = 0;
		//////}
		//////if(cas_selected==CAS_10516)
		//////{
		//////	i = 1;
		//////}
		//////if(cas_selected==CAS_1039)
		//////{
		//////	i = 2;
		//////}
		//////if(cas_selected==CAS_1052)
		//////{
		//////	i = 3;
		//////}

		if (temperature == COLD_0)
		{
			char device_message1[200];
			sprintf( device_message1, "You've chosen 0°C, a non-production temperature.\n  Limits will be shown as Eng Limits.");
			etsMessageBox( device_message1, MB_OK );
		}
		if (temperature == HOT_150)
		{
			char device_message1[200];
			sprintf( device_message1, "You've chosen 150°C, a non-production temperature.\n  Limits will be shown as Eng Limits.");
			etsMessageBox( device_message1, MB_OK );
		}
	//////////////////////////////////////////////////////////////////////////////////////////////




//if (verCAS_Product(CAS_Selection,CASSelection, Device_Selection, ProdSelection )== false)
//bool verCAS_Product(int cas_to_test,char * Cas [],int Device_Selection, char * Product [])
//bool verCAS_Product(int cas_to_test,char * Cas [],int Initial_Device_Selection, char * Product []) //mucd 03/01/2014
//bool verCAS_Product(int cas_to_test,char * Cas[],char Device_Selection, char * Product []) //mucd 03/01/2014
//{
	char *casop2[]		=	{ "XX", "XXX", "XXXX", "XXXXX"};
	char *product2		=	{"89303"};
	


	static char sProduct1[8],
				sCAS[4];
	//char	headerCAS[25], headerProduct[25];
	//int		retValue;
	char	*inCAS_Product[]		=	{ sProduct1, sCAS };
	char	*sDescription[]			=	{ "Please enter Device", "Please enter CAS"};


		//////retValue		= PopupStringDialog("Device and CAS verification", 
		//////								sDescription, 
		//////								inCAS_Product, 
		//////								sizeof(inCAS_Product)/sizeof (char *), 
		//////								"If you do not know the appropriate value to enter, please consult your Production Supervisor." );


	////// if (strcmp(inCAS_Product[0],product2) == 0)
	//////{
	//////	if (strcmp(inCAS_Product[1],casop2[i]) == 0)
	//////	 {
	//////		 again = false;
	//////	 }
	//////}

	 again = false;

	}while (again);

		if( product == A89303 )									
			sprintf( message, "Product = 893031 \n" );
		else
			sprintf( message, "Product = ???? \n" );

		if( location == PROBETEST )
		{
			if (probepass == PREBAKE) 
				sprintf( temp, "Location = Probe \nPass = Pre-bake \n" );
			else if (probepass == POSTBAKE) 
				sprintf( temp, "Location = Probe \nPass = Post-bake \n" );
		}
		else
		{
			if( package == LP_20 )
				sprintf( temp, "Location = Package \n Package = LP_20 \n" );
			else if ( package == ET_32 )
				sprintf( temp, "Location = Package \n Package = ET_32 \n" );
		}
		strcat( message, temp);

		if( Handler2Use == RASCO2000 )
			sprintf( temp, "Handler = Rasco GPIB \n" );
		//else if ( Handler2Use == RASCO2000TTL )
			//sprintf( temp, "Handler = Rasco \n" ); //remove TTL eldelacruz 10.14.20
		else if ( Handler2Use == HANDTEST )
			sprintf( temp, "Handler = Handsocket \n" );
		else
			sprintf( temp, "Prober = GPIB \n" );

		strcat( message, temp);

		if( temperature == COLD_N40 )
			sprintf( temp, "Temperature = Cold -40°C \n" );
		else if ( temperature == HOT_125 )
			sprintf( temp, "Temperature = Hot 125°C \n" );
		else if ( temperature == HOT_150 )
			sprintf( temp, "Temperature = Hot 150°C \n" );
		else if ( temperature == COLD_0 )
			sprintf( temp, "Temperature = Cold 0°C \n" );
		else 
			sprintf( temp, "Temperature = Ambient \n" );

		strcat( message, temp);

		if ( limits == FT_LIMITS )
			sprintf( temp, "Limits = FT Limits \n" );
		else if ( limits == CI_LIMITS )
			sprintf( temp, "Limits = CI Limits \n" );
		else if ( limits == ENG_LIMITS )
			sprintf( temp, "Limits = Eng Limits \n" );
		else if( location == PROBETEST )
			sprintf( temp, "Limits = Probe Limits \n" );
		strcat( message, temp);											

		if( cas_selected == CAS_11276 )
			sprintf( temp, "CAS = 11276 \n" );
		else if ( cas_selected == CAS_11278 )
			sprintf( temp, "CAS = 11278 \n" );
		else if ( cas_selected == CAS_11885 )
			sprintf( temp, "CAS = 11885 \n" );
		else if ( cas_selected == CAS_12119 )
			sprintf( temp, "CAS = 12119 \n" );
		else
			sprintf( temp, "CAS = NA \n" );

		strcat( message, temp);

		sprintf( temp, "\n Is this correct? \n" );

		strcat( message, temp);
		if (dev =="")
		{
			retval = etsMessageBox( message, MB_YESNO );

			if( retval == IDYES )
				retry = FALSE;
			else
				retry = TRUE;
		}
	}
	while( retry || CAS_retry);
		
	//Description of 'mbits.get_eprom'
	//function reads all 26 EEPROMS on the MOAAB cage and 
	//DUT cards and stores them in a MOAAB_EEPROM_STRUCT. 
	//This function should be located in UserInit()
	
	bool  correct_TED;

	if(( location == PACKAGETEST) && ((cas_selected == CAS_11278)||(cas_selected == CAS_11885)||(cas_selected == CAS_12119))) //include new cass 11885 & 12119
	{	
		mbits.get_eprom( LP_DUT_TED, 1, 0 );
		DutCard_SN = mbits.eeprom_get_SN(DUT_RASCO_EEPROM);
		_itoa(DutCard_SN, DutCard_SN_char, 10);
		correct_TED = mbits.eeprom_ted_match(DUT_RASCO_EEPROM);

		//Initialize the Odometer files and begin to keep track of the info.	
		drv.Immediate_Add_EEPROM("2872", DutCard_SN_char, "OI", "Dut Card", MS_ALL );
	}
	else if(( location == PACKAGETEST) && (cas_selected == CAS_11276))
	{	
		mbits.get_eprom( ET_DUT_TED, 1, 0 );
		DutCard_SN = mbits.eeprom_get_SN(DUT_RASCO_EEPROM);
		_itoa(DutCard_SN, DutCard_SN_char, 10);
		correct_TED = mbits.eeprom_ted_match(DUT_RASCO_EEPROM);

		//Initialize the Odometer files and begin to keep track of the info.	
		drv.Immediate_Add_EEPROM("2959", DutCard_SN_char, "OI", "Dut Card", MS_ALL );
	}
	else	//probe
	{
		mbits.get_eprom( QS_PRB_TED, 1, 0 );
		DutCard_SN = mbits.eeprom_get_SN(DUT_RASCO_EEPROM);
		_itoa(DutCard_SN, DutCard_SN_char, 10);
		correct_TED = mbits.eeprom_ted_match(DUT_RASCO_EEPROM);

		//Initialize the Odometer files and begin to keep track of the info.	
		drv.Immediate_Add_EEPROM("3057", DutCard_SN_char, "OI", "Probe Card", MS_ALL );

	}
	drv.Immediate_EEPROM_Reset(FALSE, TRUE, drv.selection_data.Product, "NA");

	/////////////////////////////////////////////////////////////////////////////
	//	TEMPERATURE
	/////////////////////////////////////////////////////////////////////////////


	mbits_mode = 0; //used for initial startup, mode: 0 = quad site, 1 = pure octal site, 2 = half octal site, 3 = dual site

	if(limits == FT_LIMITS)
	{
		if(temperature == ROOM )
		{
			msLogResultInit	( TestNmbr, SubTestNmbr, DLogDesc, DFormat, FT_25_Lo,	FT_25_Hi,  Units, LoFBin, HiFBin );
			sprintf( instructions, "+25C FT " );
		}
		else if (temperature == HOT_125 )
		{
			msLogResultInit	( TestNmbr, SubTestNmbr, DLogDesc, DFormat, FT_125_Lo,	FT_125_Hi, Units, LoFBin, HiFBin );
			sprintf( instructions, "+125C FT " );
		}
		else if (temperature == HOT_150 )
		{
			msLogResultInit	( TestNmbr, SubTestNmbr, DLogDesc, DFormat, Eng_150_Lo,	Eng_150_Hi, Units, LoFBin, HiFBin );
			sprintf( instructions, "+150C Eng Limits " );
		}
		else if (temperature == COLD_N40)
		{
			msLogResultInit	( TestNmbr, SubTestNmbr, DLogDesc, DFormat, FT_n40_Lo,	FT_n40_Hi, Units, LoFBin, HiFBin );
			sprintf( instructions, "-40C FT " );
		}
		////else if (temperature == COLD_0 )
		////{
		////	msLogResultInit	( TestNmbr, SubTestNmbr, DLogDesc, DFormat, Eng_0_Lo,	Eng_0_Hi, Units, LoFBin, HiFBin );
		////	sprintf( instructions, "0C Eng Limits " );
		////}
	}
	// Limits = CI Limits
	else if(limits == CI_LIMITS)
	{
		if	(temperature == ROOM )
		{
			msLogResultInit	( TestNmbr, SubTestNmbr, DLogDesc, DFormat, CI_25_Lo,	CI_25_Hi,  Units, LoFBin, HiFBin );
			sprintf( instructions, "+25C CI " );
		}
		else if (temperature == HOT_125 )
		{
			msLogResultInit	( TestNmbr, SubTestNmbr, DLogDesc, DFormat, CI_125_Lo,	CI_125_Hi, Units, LoFBin, HiFBin );
			sprintf( instructions, "+125C CI " );
		}
		else if (temperature == HOT_150 )
		{
			msLogResultInit	( TestNmbr, SubTestNmbr, DLogDesc, DFormat, Eng_150_Lo,	Eng_150_Hi, Units, LoFBin, HiFBin );
			sprintf( instructions, "+150C Eng Limits " );
		}
		else if (temperature == COLD_N40 )
		{
			msLogResultInit	( TestNmbr, SubTestNmbr, DLogDesc, DFormat, CI_n40_Lo,	CI_n40_Hi, Units, LoFBin, HiFBin );
			sprintf( instructions, "-40C CI " );
		}
		////else if (temperature == COLD_0 )
		////{
		////	msLogResultInit	( TestNmbr, SubTestNmbr, DLogDesc, DFormat, Eng_0_Lo,	Eng_0_Hi, Units, LoFBin, HiFBin );
		////	sprintf( instructions, "0C Eng Limits " );
		////}
	}
	else if (temperature == HOT_150 )
	{
		msLogResultInit	( TestNmbr, SubTestNmbr, DLogDesc, DFormat, Eng_150_Lo,	Eng_150_Hi, Units, LoFBin, HiFBin );
		sprintf( instructions, "+150C Eng Limits " );
	}
	else
	{
		if	(temperature == ROOM )
		{
			msLogResultInit	( TestNmbr, SubTestNmbr, DLogDesc, DFormat, PRB_25_Lo,	PRB_25_Hi, Units, LoFBin, HiFBin );
			sprintf( instructions, "+25C PRB " );
		}
		else if (temperature == COLD_N40 )
		{
			msLogResultInit	( TestNmbr, SubTestNmbr, DLogDesc, DFormat, PRB_n40_Lo,	PRB_n40_Hi, Units, LoFBin, HiFBin );
			sprintf( instructions, "-40C PRB " );
		}
	}
	
	if( product == A89303 )
		strcat( instructions, "893031 ");
	else
		strcat( instructions, "???? ");

	if( package == LP_20 )
		strcat( instructions, "LP-20 ");
	else if (package == ET_32)
		strcat( instructions, "ET-32 ");
	else
	{	//strcat( instructions, "Wafer ");
			if (probepass == PREBAKE) 
				strcat( instructions, "PRE-BAKE " );
			else if (probepass == POSTBAKE) 
				strcat( instructions, "POST-BAKE " );
	}


	if( cas_selected == CAS_11276 )								
		strcat( instructions, "CAS = 11276 \n" );
	else if ( cas_selected == CAS_11278 )
		strcat( instructions, "CAS = 11278 \n" );
	else if ( cas_selected == CAS_11885 )
		strcat( instructions, "CAS = 11885 \n" );
	else if ( cas_selected == CAS_12119 )
		strcat( instructions, "CAS = 12119 \n" );
	else
		strcat( instructions, "CAS = NA \n" );


	if(location == PROBETEST && Handler2Use != HANDTEST)
	{
			int indexOffset = 52; 
			int k;	
			//char	*FTL_desc[FTL_length_4480];
			char	*FTL_units[FTL_length_893031];	
			double	FTL_UL[FTL_length_893031], FTL_LL[FTL_length_893031];
			int j=0;

			for(int i = 0; i < FTL_length_893031; i++)
			{
				
					k = i + indexOffset;
					FTL_desc[j] = DLogDesc[k];
					FTL_units[j] = Units[k];
					if	(temperature == COLD_N40)
					{
						FTL_LL[j] = PRB_n40_Lo[k];
						FTL_UL[j] = PRB_n40_Hi[k];
					}
					else
					{
						FTL_LL[j] = PRB_25_Lo[k];
						FTL_UL[j] = PRB_25_Hi[k];
					}
					j++;
				
			}
			drv.Initialize_FTL(FTL_desc, FTL_UL, FTL_LL, FTL_units, NUM_SITES, FTL_length_893031, FTL_continuity, "0003057"," 01", PRINT_ALL );
	}	


	////drv.Initialize();

//===========================***JMV- CAS CHECK CODE ***==================================
int CASattempts = 0;			
reenter:
if(dev=="")
{
			
			char PW_string1[36] = "";
			char BI_confirm[17] = "ABCDEF1234567890";
			char *entered_PW[] = {PW_string1};
		
			if(cas_selected==1) 
			{
				strcpy(BI_confirm, "I7F4LOI42N6KCTXL");// CAS11276

			}	
			else if(cas_selected==2) 
			{
				strcpy(BI_confirm, "FC753VNCYQY258TT");// CAS11278

			}	

			else if(cas_selected==3) 
			{
				strcpy(BI_confirm, "JL729FKXUWR413RY");// CAS11885
			}

			else if(cas_selected==4) 
			{
				strcpy(BI_confirm, "KL729FKXUWR413RY");// CAS12119

			}	
			CAS_Num = PopupStringDialog("Re-Entry of CAS Check Code", InputDescription, entered_PW, 1, "Please refer to latest Setup Sheet for CAS Check Code" );
		
	////////////// CAS Check Code revert back to original CAS ////////////////////////////////////////////
////// Get CAS Check Code from operator then return to Original CAS for program further used ///////
			if ((strcmp(BI_confirm, PW_string1) == 0) && (cas_selected== 1))
			{
				Integers[0]= 11276;  LogHeader("Program Selected CAS : 11276");
			}
			else if((strcmp(BI_confirm, PW_string1) == 0) && (cas_selected==2))
			{
				Integers[0]= 11278;  LogHeader("Program Selected CAS : 11278");
			}
			else if((strcmp(BI_confirm, PW_string1) == 0) && (cas_selected==3))
			{
				Integers[0]= 11885;  LogHeader("Program Selected CAS : 11885");
			}
			else if((strcmp(BI_confirm, PW_string1) == 0) && (cas_selected==4))
			{
				Integers[0]= 12119;  LogHeader("Program Selected CAS : 12119");
			}
			
			else
			{
				Integers[0]= 0;// No CAS hard code to "0"

			}

if (dev== "")
	{
	if(CAS_list[(int)cas_selected-1] != Integers[0])
			{
				if(CASattempts < 1) //allows 2 unsuccessful attempts only
				{

					char device_message[200];
					sprintf( device_message, "Device Entry incorrect.\nPlease check if you enter the correct password", CAS_list[cas_selected], Integers[0]);
					etsMessageBox( device_message, MB_OK );
					++CASattempts;
					goto reenter;
				}
				else
				{
				etsMessageBox("CAS Verification did not match selected CAS!!..Call the attention of Product Engineer. \n\n  Program will now exit.", MB_OK | MB_ICONSTOP);
				exit(EXIT_FAILURE);   // Abort Run of xx.DLL and exit TestExecutive
				}
			}
	}
}
//===========================***END CAS CHECK CODE ***==================================
	SetOperatorInstruction( 1, instructions);

	FOR_EACH_SITE( site )
	{
		eeprom_data[site].CAS_num = CAS_to_program[cas_selected];
	}

}	// End of Operator_Dialog_and_Pds_Init()
/*======================================================================================
FUNCTION:		Clear_Alarms()
				
DESCRIPTION		Clears all alarms 
========================================================================================*/
void Clear_Alarms() 
{

	const int	alarm_mode		= 1,
				alarm_str_size	= 8;
	ALARM_STR	alarms[alarm_str_size];

	alarmstat( alarm_mode, alarms, alarm_str_size );

}
/*==========================================================================
FUNCTION:		round()
				
DESCRIPTION		Round off a double precision number.
				
CREATED: 		10/12/01, N. Rosselli	
				
STATUS: 		Complete
===========================================================================*/
double round(double value)
{			
	double	rounding_error,
			rounded_value;

	rounding_error = fmod(value, 1.0);
	if (rounding_error >= 0.5) rounded_value = (int)ceil(value);	
	else rounded_value = (int)floor(value);

	return rounded_value;

} // end of roundoff()


/*==========================================================================
FUNCTION:			prog_clocks()
				
DESCRIPTION:		Programs master clock, analog and digital dividers with
					one call.
					
CREATED:			N. Rosselli
				
STATUS:				Complete.
===========================================================================*/
void prog_clocks(double desired_mclk_freq, int clock_channel, int clock_mode, long clk_divider)
{
	mclkset		(desired_mclk_freq);
	mclkmode	(clock_channel, clock_mode, clk_divider, 0.0);
}	// End of prog_clocks()


/*==========================================================================
FUNCTION:		set_programming()
				
DESCRIPTION		Sets customer programming of EEPROM array
				
===========================================================================*/
void set_programming(  )
{
	int site;

	switch( cas_selected )
	{
		case 0:
			FOR_EACH_SITE( site )
			{  
				eeprom_data[site].Register_data[0]	= 0x0000;	//(eeprom_data[site].wafer_number << 6 | eeprom_data[site].eeprom_rev |eeprom_data[site].test_inserts << 12);	//15:12 test insertions, 11:6 wafer, 5:0 eeprom_rev		//5931 was (eeprom_data[site].X_loc_EE | eeprom_data[site].Y_loc_EE)	;  //probe data  
				eeprom_data[site].Register_data[1]	= 0x0000;	//(eeprom_data[site].X_loc_EE | eeprom_data[site].Y_loc_EE);	//15:8 y die loc, 7:0 x die loc
				eeprom_data[site].Register_data[2]	= 0x0000;	//(eeprom_data[site].probe_lot);//15:0 wafer lot num (3-7th characters)
				eeprom_data[site].Register_data[3]	= 0x0000;	//(eeprom_data[site].last_op << 12 );	//skipped	//15:12 last operation, 11:9 post-bake P/F	
				eeprom_data[site].Register_data[4]	= 0x0099;	//(eeprom_data[site].cas_num_int );//0x2116;	//CAS for customer code  8470 = x2116
				eeprom_data[site].Register_data[5]	= serial_counter;
				eeprom_data[site].Register_data[6]	= 0x0000;	//skipped	//spare bits for DPE and/or future use
				eeprom_data[site].Register_data[7]	= (eeprom_data[site].HS_Vds_sensor_trim | eeprom_data[site].LS_Vds_sensor_trim | eeprom_data[site].HS_slew_trim | eeprom_data[site].LS_slew_trim );
				eeprom_data[site].Register_data[8]	= eeprom_data[site].TSD_trim;	
				eeprom_data[site].Register_data[9]	= 0x0000;	
				eeprom_data[site].Register_data[10] = 0x0000;	
				eeprom_data[site].Register_data[11] = 0x0000;	
				eeprom_data[site].Register_data[12] = 0x0000;	
				eeprom_data[site].Register_data[13] = 0x0000;	
				eeprom_data[site].Register_data[14] = 0x0000;	
				eeprom_data[site].Register_data[15] = (eeprom_data[site].VBG_trim | eeprom_data[site].PLL_trim | eeprom_data[site].Ibias_trim) ;
			}
			break;
		case CAS_11276:
			FOR_EACH_SITE( site )
			{  
				/*
				if(temperature == COLD_N40)
					eeprom_data[site].ptest = 10;
				else if(temperature == ROOM)
					eeprom_data[site].ptest = 8;
				else if(temperature == HOT_125)
					eeprom_data[site].ptest = 9;
				else
					eeprom_data[site].ptest = 0;
				*/
				if(temperature == COLD_N40)
					//eeprom_data[site].ptest = 10;
					eeprom_data[site].ptest = 9;
				else if(temperature == ROOM)
					//eeprom_data[site].ptest = 8;
					eeprom_data[site].ptest = 9;
				else if(temperature == HOT_125)
					eeprom_data[site].ptest = 9;
				else
					eeprom_data[site].ptest = 0;

				//if(GetUserSwitch( GP1 ) && eeprom_data[site].test_inserts<15)
					//eeprom_data[site].test_inserts++;

				eeprom_data[site].Register_data[0]	= (eeprom_data[site].wafer_number << 6 | eeprom_data[site].eeprom_rev |eeprom_data[site].test_inserts << 12);	//15:12 test insertions, 11:6 wafer, 5:0 eeprom_rev		//5931 was (eeprom_data[site].X_loc_EE | eeprom_data[site].Y_loc_EE)	;  //probe data  
				eeprom_data[site].Register_data[1]	= (eeprom_data[site].X_loc_EE | eeprom_data[site].Y_loc_EE);	//15:8 y die loc, 7:0 x die loc
				eeprom_data[site].Register_data[2]	= (eeprom_data[site].probe_lot);//15:0 wafer lot num (3-7th characters)
				eeprom_data[site].Register_data[3]	= (eeprom_data[site].ptest << 12 | eeprom_data[site].etest << 9);
				eeprom_data[site].Register_data[4]	= 0x2C0C;	//(eeprom_data[site].cas_num_int );//0x2C0C;	//CAS for customer code 11278 = x2C0C
				eeprom_data[site].Register_data[5]	= eeprom_data[site].serial_counter;
				eeprom_data[site].Register_data[6]	= 0x0000;	//skipped	//spare bits for DPE and/or future use
				eeprom_data[site].Register_data[7]	= (eeprom_data[site].HS_Vds_sensor_trim | eeprom_data[site].LS_Vds_sensor_trim | eeprom_data[site].HS_slew_trim | eeprom_data[site].LS_slew_trim );
				eeprom_data[site].Register_data[8]	= eeprom_data[site].TSD_trim;	
				eeprom_data[site].Register_data[9]	= 0x005C;	
				eeprom_data[site].Register_data[10] = 0x480C;	
				eeprom_data[site].Register_data[11] = 0x0001;	
				eeprom_data[site].Register_data[12] = 0x002A;	
				eeprom_data[site].Register_data[13] = 0xFC4B;	
				eeprom_data[site].Register_data[14] = 0x148D;	
				eeprom_data[site].Register_data[15] = (eeprom_data[site].VBG_trim | eeprom_data[site].PLL_trim | eeprom_data[site].Ibias_trim) ;
			}
			break;
		case CAS_11278:
			FOR_EACH_SITE( site )
			{  
				if(temperature == COLD_N40)
					//eeprom_data[site].ptest = 10;
					eeprom_data[site].ptest = 9;
				else if(temperature == ROOM)
					//eeprom_data[site].ptest = 8;
					eeprom_data[site].ptest = 9;
				else if(temperature == HOT_125)
					eeprom_data[site].ptest = 9;
				else
					eeprom_data[site].ptest = 0;

				//if(GetUserSwitch( GP1 )&& eeprom_data[site].test_inserts<15)
					//eeprom_data[site].test_inserts++;

				eeprom_data[site].Register_data[0]	= (eeprom_data[site].wafer_number << 6 | eeprom_data[site].eeprom_rev |eeprom_data[site].test_inserts << 12);	//15:12 test insertions, 11:6 wafer, 5:0 eeprom_rev		//5931 was (eeprom_data[site].X_loc_EE | eeprom_data[site].Y_loc_EE)	;  //probe data  
				eeprom_data[site].Register_data[1]	= (eeprom_data[site].X_loc_EE | eeprom_data[site].Y_loc_EE);	//15:8 y die loc, 7:0 x die loc
				eeprom_data[site].Register_data[2]	= (eeprom_data[site].probe_lot);//15:0 wafer lot num (3-7th characters)
				eeprom_data[site].Register_data[3]	= (eeprom_data[site].ptest << 12 | eeprom_data[site].etest << 9);
				eeprom_data[site].Register_data[4]	= 0x2C0E;	//(eeprom_data[site].cas_num_int );//0x2C0E;	//CAS for customer code 11278 = x2C0E
				eeprom_data[site].Register_data[5]	= eeprom_data[site].serial_counter;
				eeprom_data[site].Register_data[6]	= 0x0000;	//skipped	//spare bits for DPE and/or future use
				eeprom_data[site].Register_data[7]	= (eeprom_data[site].HS_Vds_sensor_trim | eeprom_data[site].LS_Vds_sensor_trim | eeprom_data[site].HS_slew_trim | eeprom_data[site].LS_slew_trim );
				eeprom_data[site].Register_data[8]	= eeprom_data[site].TSD_trim;	
				eeprom_data[site].Register_data[9]	= 0x005C;	
				eeprom_data[site].Register_data[10] = 0x480C;	
				eeprom_data[site].Register_data[11] = 0x0001;	
				eeprom_data[site].Register_data[12] = 0x002A;	
				eeprom_data[site].Register_data[13] = 0xFC4B;	
				eeprom_data[site].Register_data[14] = 0x148D;	
				eeprom_data[site].Register_data[15] = (eeprom_data[site].VBG_trim | eeprom_data[site].PLL_trim | eeprom_data[site].Ibias_trim) ;
			}
			break;
		case CAS_11885:
			FOR_EACH_SITE( site )
			{  
				if(temperature == COLD_N40)
					//eeprom_data[site].ptest = 10;
					eeprom_data[site].ptest = 9;
				else if(temperature == ROOM)
					//eeprom_data[site].ptest = 8;
					eeprom_data[site].ptest = 9;
				else if(temperature == HOT_125)
					eeprom_data[site].ptest = 9;
				else
					eeprom_data[site].ptest = 0;

				//if(GetUserSwitch( GP1 )&& eeprom_data[site].test_inserts<15)
					//eeprom_data[site].test_inserts++;

				eeprom_data[site].Register_data[0]	= (eeprom_data[site].wafer_number << 6 | eeprom_data[site].eeprom_rev |eeprom_data[site].test_inserts << 12);	//15:12 test insertions, 11:6 wafer, 5:0 eeprom_rev		//5931 was (eeprom_data[site].X_loc_EE | eeprom_data[site].Y_loc_EE)	;  //probe data  
				eeprom_data[site].Register_data[1]	= (eeprom_data[site].X_loc_EE | eeprom_data[site].Y_loc_EE);	//15:8 y die loc, 7:0 x die loc
				eeprom_data[site].Register_data[2]	= (eeprom_data[site].probe_lot);//15:0 wafer lot num (3-7th characters)
				eeprom_data[site].Register_data[3]	= (eeprom_data[site].ptest << 12 | eeprom_data[site].etest << 9);
				eeprom_data[site].Register_data[4]	= 0x2E6D;	//(eeprom_data[site].cas_num_int );//0x2C0E;	//CAS for customer code 11885 = x2E6D
				eeprom_data[site].Register_data[5]	= eeprom_data[site].serial_counter;
				eeprom_data[site].Register_data[6]	= 0x0000;	//skipped	//spare bits for DPE and/or future use
				eeprom_data[site].Register_data[7]	= (eeprom_data[site].HS_Vds_sensor_trim | eeprom_data[site].LS_Vds_sensor_trim | eeprom_data[site].HS_slew_trim | eeprom_data[site].LS_slew_trim );
				eeprom_data[site].Register_data[8]	= eeprom_data[site].TSD_trim;	
				eeprom_data[site].Register_data[9]	= 0x005D;	
				eeprom_data[site].Register_data[10] = 0x080D; //previously 0x480D	
				eeprom_data[site].Register_data[11] = 0x0001;	
				eeprom_data[site].Register_data[12] = 0x0005;	
				eeprom_data[site].Register_data[13] = 0xFC4B;	
				eeprom_data[site].Register_data[14] = 0x158D;	//previously 0x148D
				eeprom_data[site].Register_data[15] = (eeprom_data[site].VBG_trim | eeprom_data[site].PLL_trim | eeprom_data[site].Ibias_trim) ;
			}
			break;

	case CAS_12119:
			FOR_EACH_SITE( site )
			{  
				if(temperature == COLD_N40)
					//eeprom_data[site].ptest = 10;
					eeprom_data[site].ptest = 9;
				else if(temperature == ROOM)
					//eeprom_data[site].ptest = 8;
					eeprom_data[site].ptest = 9;
				else if(temperature == HOT_125)
					eeprom_data[site].ptest = 9;
				else
					eeprom_data[site].ptest = 0;

				//if(GetUserSwitch( GP1 )&& eeprom_data[site].test_inserts<15)
					//eeprom_data[site].test_inserts++;

				eeprom_data[site].Register_data[0]	= (eeprom_data[site].wafer_number << 6 | eeprom_data[site].eeprom_rev |eeprom_data[site].test_inserts << 12);	//15:12 test insertions, 11:6 wafer, 5:0 eeprom_rev		//5931 was (eeprom_data[site].X_loc_EE | eeprom_data[site].Y_loc_EE)	;  //probe data  
				eeprom_data[site].Register_data[1]	= (eeprom_data[site].X_loc_EE | eeprom_data[site].Y_loc_EE);	//15:8 y die loc, 7:0 x die loc
				eeprom_data[site].Register_data[2]	= (eeprom_data[site].probe_lot);//15:0 wafer lot num (3-7th characters)
				eeprom_data[site].Register_data[3]	= (eeprom_data[site].ptest << 12 | eeprom_data[site].etest << 9);
				eeprom_data[site].Register_data[4]	= 0x2F57;	//(eeprom_data[site].cas_num_int );//0x2F57;	//CAS for customer code 12119= x2F57
				eeprom_data[site].Register_data[5]	= eeprom_data[site].serial_counter;
				eeprom_data[site].Register_data[6]	= 0x0000;	//skipped	//spare bits for DPE and/or future use
				eeprom_data[site].Register_data[7]	= (eeprom_data[site].HS_Vds_sensor_trim | eeprom_data[site].LS_Vds_sensor_trim | eeprom_data[site].HS_slew_trim | eeprom_data[site].LS_slew_trim );
				eeprom_data[site].Register_data[8]	= eeprom_data[site].TSD_trim;	
				eeprom_data[site].Register_data[9]	= 0x0055; //jsangabriel_15Mar2022
				eeprom_data[site].Register_data[10] = 0x080D; //jsangabriel_15Mar2022	
				eeprom_data[site].Register_data[11] = 0x0001;	
				eeprom_data[site].Register_data[12] = 0x0005;	
				eeprom_data[site].Register_data[13] = 0xFC4B;	
				eeprom_data[site].Register_data[14] = 0x148D; //jsangabriel_15Mar2022	
				eeprom_data[site].Register_data[15] = (eeprom_data[site].VBG_trim | eeprom_data[site].PLL_trim | eeprom_data[site].Ibias_trim) ;
			}
			break;
	}
}

/*==========================================================================
FUNCTION:		prepareRESULTS_STR()
				
DESCRIPTION: initializes results structures for calculated results	

===========================================================================*/
void prepareRESULTS_STR( int count, int num_sites, RESULTS_STR *pStr, ...  )
{
	RESULTS_STR *pResults;
	int site;
	va_list marker;

	va_start( marker, num_sites );
	while( count-- )
	{
		pResults = va_arg( marker, RESULTS_STR *);
		for( site = 0; site < num_sites; ++site )
		{
			pResults[site].site    = ( msSiteStat( site ) ) ? site : -2;
			pResults[site].resource = 0;
			pResults[site].value	= 0.0;
			pResults[site].PassFail = SUCCESS;
		}
	}
	va_end( marker );
}

/*===========================================================================
FUNCTION:		plot_options()

DESCRIPTION:	Allows user to display selected plots. When adding a new 
				menu item see the sections designated "next item here"
===========================================================================*/
int Plot_Options() 
{
	int retval	= SUCCESS;

	retval = PopupSwitchDialog(	"PLOTTING OPTIONS",
								PlotDescription,
								which_plots,
								NUM_PLOTS,
								"Please select the desired plotting option(s).");

	while (retval == IDCANCEL) 
	{	// The user closed the dialog window by using the system button in the 
		// upper right corner of the window.  The array of booleans does not get 
		// updated unless the OK button is hit.

		retval = PopupSwitchDialog(	"PLOTTING OPTIONS",
									PlotDescription,
									which_plots,
									NUM_PLOTS,
									"Must exit using OK button" );
	}	// End of while (ret...

	return retval;
}
/*===========================================================================
FUNCTION:		plot_options_clear()

DESCRIPTION:	This function clears all the plot function flags.	
				This funtions called when the GP1 switch is uncheck
===========================================================================*/
int Plot_Options_Clear()
{
	int	flag = TRUE;
	for( int idx = 0; idx < NUM_PLOTS; idx++)
		which_plots[idx] = OFF;

	return flag;
}
	/*===========================================================================
FUNCTION:		Plot_Options_Init()	
===========================================================================*/
int Plot_Options_Init() 
{
	SetGlobalSwitchName( GP6 , "Plot Graphs" );		
	SetTestMainVariable( GP6, FALSE );	
	
	for( int idx = 0; idx < NUM_PLOTS; idx++)							// initialize the plots array
		which_plots[idx] = OFF;

	return TRUE;
}


/*==========================================================================
FUNCTION:                         linear_fit()
                                                                
DESCRIPTION                     Generates the coefficients for a linear curve fit by the 
                                                                method of least squares. Also computes the .......
                                                                
CREATED:                            4/17/99, N. Rosselli         
                                                                
STATUS:                               Complete
===========================================================================*/
void linear_fit(int n, double *x_ptr, double *y_ptr) 
{
                extern struct LINEARITY_DATA linearity;
                register int i;
                int debug=0;
                double sum_x=0.0, sum_y=0.0, sum_xy=0.0, sum_x_squared=0.0, *x_ptr_init=x_ptr, *y_ptr_init=y_ptr;

                /*------------------------*/
                /* calculate coefficients */
                /*------------------------*/

                for (i=0; i<n; i++) 
                {
                                sum_xy += ((*x_ptr)*(*y_ptr));
                                sum_x += *x_ptr;
                                sum_y += *y_ptr;
                                sum_x_squared += (*x_ptr)*(*x_ptr);
                                x_ptr++;              
                                y_ptr++;

                } /* end of for (i... */

                linearity.m = n*sum_xy - sum_x*sum_y;
                linearity.m /= (n*sum_x_squared - sum_x*sum_x);

                linearity.b = sum_y/n;
                linearity.b = linearity.b - (linearity.m *(sum_x/n));

} // end of linear_fit()


/////////////////////////////////////////////
// function Cont, copy of Continuity for FTL 
/////////////////////////////////////////////
void FTL_continuity()
{

	alarmset( ALARM_OVERRANGE, OFF );

	RESULTS_STR		contact_lss1_vbb1_fimv[NUM_SITES*2],
					contact_lss2_vbb2_fimv[NUM_SITES*2],
					contact_out_fimv[NUM_SITES*3],
					contact_cp1_fimv[NUM_SITES],
					contact_even_fimv[NUM_SITES*4],
					contact_odd_fimv[NUM_SITES*3];

	int				idx, site;

	int		FTL_index = 0,
			dlog_index = 0;

	vbbmpu	= false;
	

	//////////////////////
	//LSS & VBB fimv, fvmi
	//per datasheet pin diagrams, 
	//should ground OUTx & CP1 while checking VBB 
	//////////////////////
	mbits.set(	//GP_CONTACT1
				VBB1_APU_c,	
				LSS1_APU_c,

				OUTA_BUS_c,	
				OUTB_BUS_c,
				OUTC_BUS_c,
				CP1_BUS_c,

				//look for shorts on 2 adjacent pins
				VCP_BUS_c,	
				NC_BUS_c,

				//look for shorts to exposed pad
				EPAD_BUS_c,	
				
				//bring buses to ground
				BUS1A_GND_c,		
				BUS2A_GND_c,
				BUS1B_GND_c,
				BUS2B_GND_c					
				);
	cbitclose (LSS1_TO_LOPIN0, LSS2_TO_LOPIN5);
	lwait ( 2 MSEC );

	apu12set( GP_CONTACT1,	APU12_FI, -2,	APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
	lwait( 1 MSEC );
	apu12kelvinmode(GP_CONTACT1, APU12_KELVIN_ON);
	apu12mv( GP_CONTACT1, 21, 10.0);
	groupgetresults( contact_lss1_vbb1_fimv, NUM_SITES*2);


	////for ( idx = 0; idx < 2; idx++)	// Log Results
	////{
	////	FOR_EACH_SITE(site)
	////	{
	////		drv.compare (contact_lss1_vbb1_fimv[idx+2*site].value, FTL_index, site, FTL_desc[dlog_index]);
	////	}
	////	FTL_index++;
	////	dlog_index++;
	////}

	//skip over 2 fvmi tests
	dlog_index+=2;
	FTL_index+=2;

	apu12set( GP_CONTACT1,	APU12_OFF, 0.0,	APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
	apu12kelvinmode(GP_CONTACT1, APU12_KELVIN_ON);

	mbits.set(	//GP_CONTACT1
				VBB1_APU_o,	
				LSS1_APU_o,

				VBB2_APU_c,	
				LSS2_APU_c
			
				);
	lwait ( 2 MSEC );

	apu12set( GP_CONTACT2,	APU12_FI, -2,	APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
	lwait( 1 MSEC );
	apu12kelvinmode(GP_CONTACT2, APU12_KELVIN_ON);
	apu12mv( GP_CONTACT2, 21, 10.0);
	groupgetresults( contact_lss2_vbb2_fimv, NUM_SITES*2);

	////for ( idx = 0; idx < 2; idx++)	// Log Results
	////{
	////	FOR_EACH_SITE(site)
	////	{
	////		drv.compare (contact_lss2_vbb2_fimv[idx+2*site].value, FTL_index, site, FTL_desc[dlog_index]);
	////	}
	////	FTL_index++;
	////	dlog_index++;
	////}

	dlog_index+=2;
	FTL_index+=2;

	apu12set( GP_CONTACT2,	APU12_OFF, 0.0,	APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
	apu12kelvinmode(GP_CONTACT2, APU12_KELVIN_OFF);
	/////////////////
	//OUTx fimv, fvmi
	//per datasheet pin diagrams, 
	//should ground LSS while checking OUTx
	/////////////////
	mbits.set(		
				VBB2_APU_o,	
				LSS2_APU_o,
		
				//take OUTx from ground
				OUTA_BUS_o,	
				OUTB_BUS_o,
				OUTC_BUS_o,
				//OUTx to APUs
				OUTA_APU_c,	
				OUTB_APU_c,
				OUTC_APU_c,
				
				VBB1_BUS_c,	
				LSS1_BUS_c,
				VBB2_BUS_c,	
				LSS2_BUS_c,

				CTAP_BUS_c
				// EVEN pins  to ground
				//CP1_BUS_c,	
				//VCP_BUS_c,
				////NFLT_PIN17_BUS_c,
				////FG_BUS_c
				
				//PAD already grounded
				//PAD_PIN11_BUS_c,	

				//NC_PIN31_BUS_c,
				);
	cbitopen (LSS1_TO_LOPIN0, LSS2_TO_LOPIN5);
	lwait ( 2 MSEC );
	
	//apu12set( GP_OUTC_APU,	APU12_FV, 0.0,	APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );	//ground OUTC, since it is adjacent to OUTB
	//lwait ( 500 );
	apu12set( GP_OUT_APU, APU12_FI, -2,	APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
	lwait( 1 MSEC );
	apu12kelvinmode(GP_OUT_APU, APU12_KELVIN_ON);
	apu12mv( GP_OUT_APU, 21, 10.0);
	groupgetresults( contact_out_fimv, NUM_SITES*3);

	////for ( idx = 0; idx < 3; idx++)	// Log Results
	////{
	////	FOR_EACH_SITE(site)
	////	{
	////		drv.compare (contact_out_fimv[idx+3*site].value, FTL_index, site, FTL_desc[dlog_index]);
	////	}
	////	FTL_index++;
	////	dlog_index++;
	////}

	//skip over 3 fvmi tests
	FTL_index+=3;
	dlog_index+=3;

	//////////////////////
	//ODD pin fimv, fvmi
	//CP1, FF2, FG, CTAP
	//////////////////////
	apu12set( GP_OUT_APU,	APU12_OFF, 0.0,	APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );	
	apu12kelvinmode(GP_OUT_APU, APU12_KELVIN_OFF);
	//apu12set( GP_OUTC_APU,		APU12_OFF, 0.0,	APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
	lwait ( 500 );
	mbits.set(	// OUTx back to ground
				CTAP_BUS_o,
				CP1_BUS_o,
				VCP_BUS_o,

				OUTA_BUS_c,	
				OUTB_BUS_c,
				OUTC_BUS_c,
				// OUTx from APUs
				OUTA_APU_o,	
				OUTB_APU_o,
				OUTC_APU_o,
				
				VBB1_BUS_o,	
				LSS1_BUS_o,
				VBB2_BUS_o,	
				LSS2_BUS_o,
				// EVEN pins (already) to ground 
				//CP1_BUS_c,
				//VCP_BUS_c,
				//NFLT_PIN17_BUS_c,
				//FG_BUS_c,
				CP2_BUS_c,
				PWM_BUS_c,
				FF1_BUS_c,
				VCP_BUS_c,

				// ODD pins to APUs
				CP1_APU_c,
				FF2_APU_c,
				FG_APU_c,
				CTAP_APU_c);

	lwait ( 2 MSEC );


	apu12set( GP_CONTACT_ODD,	APU12_FI, -2,	APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
	apu12set( GP_CP1_APU,	APU12_FI, -2,	APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
	lwait( 1 MSEC );
	apu12kelvinmode(GP_CONTACT_ODD, APU12_KELVIN_ON);
	apu12mv( GP_CONTACT_ODD, 21, 10);
	groupgetresults( contact_odd_fimv, NUM_SITES*3);
	apu12kelvinmode(GP_CP1_APU, APU12_KELVIN_ON);
	apu12mv( GP_CP1_APU, 21, 10);
	groupgetresults( contact_cp1_fimv, NUM_SITES);

	
	drv.compare(contact_cp1_fimv, FTL_index++, FTL_desc[dlog_index++]);

	for ( idx = 0; idx < 3; idx++)	// Log Results
	{
		FOR_EACH_SITE(site)
		{
			drv.compare (contact_odd_fimv[idx+3*site].value, FTL_index, site, FTL_desc[dlog_index]);
		}
		FTL_index++;
		dlog_index++;
	}

	//skip over 4 fvmi tests
	//dlog_index+=4;

	/////////////////////
	//EVEN pin fimv, fvmi
	//CP2, PWM, FF1, VCP
	/////////////////////
	apu12set( GP_CONTACT_ODD,	APU12_OFF, 0.0,	APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
	apu12kelvinmode(GP_CONTACT_ODD, APU12_KELVIN_OFF);
	apu12set( GP_CP1_APU,	APU12_OFF, -2,	APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
	apu12kelvinmode(GP_CP1_APU, APU12_KELVIN_OFF);

	mbits.set(	//VBB_MPU_o,
				//VBB_BUS_c,

				//ODD pins from APUs
				CP1_APU_o,
				FF2_APU_o,
				FG_APU_o,
				CTAP_APU_o,

				//OUTx from buses
				//OUTA_BUS_o,	
				//OUTB_BUS_o,
				//OUTC_BUS_o,

				// EVEN pins to APUs
				CP2_BUS_o,
				PWM_BUS_o,
				FF1_BUS_o,
				VCP_BUS_o,

				CP2_APU_c,
				PWM_APU_c,
				FF1_APU_c,
				VCP_APU_c,

				// ODD pins to GND
				CP1_BUS_c,
				FF2_BUS_c,
				FG_BUS_c,
				CTAP_BUS_c);
				
	lwait ( 2 MSEC );

	apu12set( GP_CONTACT_EVEN,	APU12_FI, -2,	APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
	lwait( 1 MSEC );
	apu12kelvinmode(GP_CONTACT_EVEN, APU12_KELVIN_ON);
	apu12mv( GP_CONTACT_EVEN, 21, 10.0 );
	groupgetresults( contact_even_fimv, NUM_SITES*4);
	
	for ( idx = 0; idx < 4; idx++)	// Log Results
	{
		FOR_EACH_SITE(site)
		{
			drv.compare (contact_even_fimv[idx+4*site].value, FTL_index, site, FTL_desc[dlog_index]);
		}
		FTL_index++;
		dlog_index++;
	}

	//skip over 4 fvmi tests
	//dlog_index+=4;

	////////////
	//Clean Up
	///////////
	apu12set( GP_CONTACT_EVEN,	APU12_OFF, 0.0,	APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
	apu12kelvinmode(GP_CONTACT_EVEN, APU12_KELVIN_OFF);

	mbits.set(	
				// OUTx from ground
				OUTA_BUS_o,	
				OUTB_BUS_o,
				OUTC_BUS_o,
					
				// EVEN pins from APUs  
				CP2_APU_o,
				PWM_APU_o,
				FF1_APU_o,
				VCP_APU_o,

				// ODD pins from ground				
				CP1_BUS_o,
				FF2_BUS_o,
				FG_BUS_o,
				CTAP_BUS_o,

				//buses back from ground
				BUS1A_GND_o,		
				BUS2A_GND_o,
				BUS1B_GND_o,
				BUS2B_GND_o
				);
	lwait(2 MSEC);

	Clear_Alarms();
	alarmset( ALARM_ALL, ON );

}

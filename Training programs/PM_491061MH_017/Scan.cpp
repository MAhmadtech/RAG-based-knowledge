#include	"includes.h"	
#include	"Scan.h"	

// Test Function: Scan
ETS_PRGFLOW_FUNC Scan( int DSIndex, LPCTSTR TestLabel )
{
	if( noScan ) return msSiteStat( MS_ALL );

	if( location == PROBETEST && probe_pass == POSTBAKE2 ) 
		return msSiteStat( MS_ALL );

	SetTestNumber( TestNmbr[DSIndex] );
	SetSubTestNumber( SubTestNmbr[DSIndex] );

	DPIN_FAILSTR	FailData[5];
	RESULTS_STR		Offset[NUM_SITES], Verify[NUM_SITES];
	RESULTS_STR		IDDQavgs[IDDQ_MAX_MEASUREMENTS+2][NUM_SITES];			// store all the average results since they are used twice -- 1st for averaging, then for delta-means


	int				scan_divider, dss_divider, i, j, site, num_fails, r_select, start, stop, num_runs, num_meas, enable_shove_delta;
	static int		QMS_list[] = { 0, 1, 4, 5 };

	char			*sequence[] = { "SCAN_INTEGRITY_1MHZ",			//this order aligns with the for loop below...
									"SCAN_INTEGRITY_20MHZ",
									"SCAN_IDDQ_1MHZ_PRESHOVE",
									"SCAN_IDDQ_1MHZ_NOREAD",
									"SCAN_DYNAMIC_1MHZ",
									"SCAN_DYNAMIC_20MHZ",
									"SCAN_STATIC_1MHZ",
									"SCAN_IDDQ_1MHZ" },
					data_name[75];

	double			resistor, leakage[NUM_SITES][IDDQ_MAX_MEASUREMENTS], average_iddq[NUM_SITES], reference[NUM_SITES], cal[NUM_SITES], vreg=15.5;

	double			scanVio		= 4.0,
					shoveVio	= 5.5;

	if( product == A491071_5 || product == A491071_3 || product == A491071 )
	{
		scanVio = 3.3;
		shoveVio = 5.0;	
	}
		
//	if( temperature == HOT )
//			setSPIHalfSpeed();
	
	if( !StressEnabled )
	{
		if( !Post_Scan )
		{
			Post_Scan = TRUE;
			return( msSiteStat( MS_ALL ) );	//skip SHOVE testing
		}
		enable_shove_delta = 0;
	}
	else
		enable_shove_delta = 1;

	switch( temperature )
	{
		case  HOT:
			r_select = 7;	resistor =  2E3;	break;	
		case ROOM:
			r_select = 3;	resistor = 250E3;	break;
		case COLD:
			r_select = 2;	resistor = 900E3;	break;
		
	}
	
	apu12set(VREG_APU_GP, APU12_OFF, vreg, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );
	apu12setcapload( VBB_APU_GP, APU12_FV, 0.0, APU12_30V, APU12_100MA, Tramp( VBB_NOM, 100, 2.3), APU12_PIN_TO_VI );
	if( product == A491061 )
		apu12set( VIO_APU_GP, APU12_FV, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );

	cbitopen(	C19_APUTOGLA_OR_LA_GP,		//disconnect APU from inputs
				C20_APUTOGLB_OR_LB_GP);		//disconnect APU from inputs
	cbitclose(	C17_SDOTOQMS_OR_BUFFER_GP,	//SDO to BUFFER\QMS
				C48_SDODISC_OR_QMS_GP,		//SDO to BUFFER
				C34_QMSDISC_OR_SDO_GP,		//QMS to SDO
				C18_DPINDISC_OR_ENABLE_GP	//connect DPIN to LA for IDDq
				); 
	lwait( 2 MS );

	dpinforce( "STRn", "1", DIG_HI, DIG_LO, MS_ALL );
	qmsset(SDO_QMS_GP, QMS_2V, QMS_400KHZ );
	qmspedestal( SDO_QMS_GP, QMS_PED_ON, 1.9, QMS_0p9X );	//-0.1V to 3.9V Range of QMS

	apu12setcapload( VBB_APU_GP, APU12_FV, VBB_NOM, APU12_30V, APU12_100MA, Tramp( VBB_NOM, 100, 2.3), APU12_PIN_TO_VI );
	if( product == A491061 )
		apu12set( VIO_APU_GP, APU12_FV, scanVio, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	apu12setcapload( VREG_APU_GP, APU12_FV, vreg, APU12_30V, APU12_100MA, 1.5*Tramp( vreg, 100, 2.3), APU12_PIN_TO_VI );

	lwait( 1 MS );

	//////////////////////////////////////
	// Power-up the DUT
	if( product == A491061 )
		dpinforce( "Enable", "1", scanVio, DIG_LO, MS_ALL );
	else
		apu12set( RESETN_APU_GP, APU12_FV, scanVio, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	
	////////////////////////////////////////////////////////
	// Set the target frequency from Cadence
	Test_Mode_Key();	// unlock the test mode registers

	if( location == PROBETEST && probe_pass == PREBAKE)
		num_runs = STATIC;
	else	
		num_runs = IDDQ_FULL;

	if( !Post_Scan )
		num_runs = SHOVE_TEST;

	dpinviset( "GHx", DPIN_LOAD, scanVio*0.5, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Reference for SDO Buffer, 500 Ohm R pullup to Voltage source

	for( i = INTEGRITY1; i <= num_runs; ++i )
	{
		scan_divider = (int)(MASTER_CLOCK_FREQ_50MHZ/(FREQ_5MHZ));

		if( Post_Scan )
		{
			if( i == IDDQ_10VEC )
				i = DYNAMIC1;	//don't run PRESHOVE at Post_Scan
		}

		if( i == SHOVE_TEST )
		{
			if( product == A491061 )
				apu12set( VIO_APU_GP, APU12_FV, shoveVio, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );

			if( product == A491061 )
				custMap.config6.b6.VLM = 1;	//5V mode
			else
				custMap.config6.b7.VLR = 1; //5V mode
			serial.write( custMap.config6 );
			serial.run();

		}

				
		tmMap.dft_test0.b.scan_mode					= 1;

		if( i == DYNAMIC1 || i== DYNAMIC2 )
		{
			tmMap.dft_test0.b.scan_dly_mode			= 1;
			tmMap.dft_test1.b.tm_vpos				= 7;	//lower the VPOS voltage by 1 step
			tmMap.ext_test2.b.tm_pll_mult			= 10;	//speed up the PLL by 25%
		}
		else
		{
			tmMap.dft_test0.b.scan_dly_mode			= 0;
			tmMap.dft_test1.b.tm_vpos				= 0;
			tmMap.ext_test2.b.tm_pll_mult			= 8;	//Normal
			tmMap.ext_test2.b.tm_pll_strobe			= 1;

			if( i == SHOVE_TEST )
				tmMap.dft_test1.b.tm_vpos			= 11;	//4.99V	- Need VIO to be at 5.5V for 49106 or VBB > 5.5V for 49107
		}
		
		if( i == INTEGRITY2 || i == DYNAMIC2 )
			tmMap.dft_test0.b.scan_stop_clk_slow	= 1;
		else
			tmMap.dft_test0.b.scan_stop_clk_slow	= 0;
		
		if( i == IDDQ_10VEC || i == IDDQ_FULL )
		{
			tmMap.dft_test0.b.scan_iddq_mode			= 1;
			tmMap.dft_test0.b.tm_iddq_sense				= r_select;
			tmMap.dft_test0.b.tm_osc_disable			= 1;
			tmMap.dft_test0.b.tm_pll_disable			= 1;
		}
		else
		{
			tmMap.dft_test0.b.scan_iddq_mode			= 0;
			tmMap.dft_test0.b.tm_iddq_sense				= 0;
		}

		serial.write( tmMap.dft_test1 );
		serial.write( tmMap.ext_test2 );
		serial.write( tmMap.dft_test0 );
		serial.run();

		if( i == IDDQ_10VEC || i == IDDQ_FULL )
		{
			qmsadcmode( SDO_QMS_GP, QMS_ADC12 );	// for PSQ
			mcumode	(MCU_CH2, MCU_CLK, 2, MCU_CLKPSQ0, MCU_TRIGNORMAL, 0.0 );
			mcuconnect( MCU_CH2, "GROUP%d", SDO_QMS_GP );	//QMS 0\1 are on same clk channel
			dpinviset( "SCK", DPIN_LOAD, scanVio, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup to get clock high IDDq

		}
		

		if( /*dsc==AA && (i== STATIC ||*/ i == IDDQ_10VEC || i == IDDQ_FULL/*)*/ )
		{
			scan_divider = (int)(MASTER_CLOCK_FREQ_50MHZ/(/*temperature == HOT ? (FREQ_500KHZ) : (*/FREQ_1MHZ/*)*/));
			mcutimeout( 5 SEC );
		}

		dpinperiod( scan_divider );
		mcurun( MCU_NOANALOG, sequence[i-1], 1 );

		/*if( temperature == HOT )
			setSPIHalfSpeed();
		else
			setSPIDefaultSpeed();*/

		scan_divider = (int)(MASTER_CLOCK_FREQ_50MHZ/(FREQ_5MHZ));
		dpinperiod( scan_divider );
		
		if( i == SHOVE_TEST )
		{
			if( product == A491061 )
				apu12set( VIO_APU_GP, APU12_FV, scanVio, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );

			if( product == A491061 )
				custMap.config6.b6.VLM = 0;	//3V mode
			else
				custMap.config6.b7.VLR = 0; //3V mode
			serial.write( custMap.config6 );
			serial.run();

		}

		FOR_EACH_SITE( site )
		{
			if( 1 ) // run-time (not debug)
			{
				num_fails = dpingetfaildata( "SDO", FailData, 5, site );
				if( num_fails == 0 )
					msLogResult( site, DSIndex, num_fails );
				else
					msLogResult( site, DSIndex, FailData[0].fail_step );
			}
			else
			{
				DPIN_FAILSTR_EX	*Scan_FAIL = new DPIN_FAILSTR_EX[0x2000];	//Allocate space dynamically to ensure there is enough memory!
																			//0x2000 is 8192, or 8K, which is the fail vector depth
				num_fails = dpingetfaildataex( "SDO", Scan_FAIL, 0x2000, site );			
				if( num_fails > 0 )
				{
					if( temperature == HOT )
						sprintf( data_name, "%s_%s", sequence[i-1], "Hot" );
					else if( temperature == COLD )
						sprintf( data_name, "%s_%s", sequence[i-1], "Cold" );
					else
						sprintf( data_name, "%s_%s", sequence[i-1], "Room" );

					CreateVectorFailLog( Scan_FAIL, num_fails, data_name, "SDO", "491061", 0 );	//always 49106 (database name)

				}
				
				msLogResult( site, DSIndex, num_fails );
				delete [] Scan_FAIL;
			}
		}

		DSIndex++;  
		SetSubTestNumber( SubTestNmbr[DSIndex] );
		if(fastBin()) return( msSiteStat( MS_ALL ) );

		if( i == IDDQ_10VEC || i == IDDQ_FULL )	//IDDq
		{
			namearray( "IDDq", NAMEARRAY_QMS_DSP, SDO_QMS_GP, 1 );

			//-------Ativoot: Fixed SCAN_IDDq_Calibration_V fail every first running ------//
			bool again=false;
			if( i == IDDQ_FULL )
				num_meas = IDDQ_MEASUREMENTS;
			else	//IDDQ_10VEC
				num_meas = 10;
			dsp_dsptohost( "IDDq", "IDDq", 1, (num_meas+2)*IDDQ_POINTS_PER_MEASUREMENT );	//add two more for reference and calibration
			average( "IDDq", 1, 3 );
			groupgetresults( Offset, NUM_SITES );
			FOR_EACH_SITE( site )
			{
				if((Offset[site].value < LimitLo[DSIndex])||(Offset[site].value > LimitHi[DSIndex]))
				{
					again=true;
				}
			}
			if(again == true)	//Rerun MCU
			{
				mcurun( MCU_NOANALOG, sequence[i-1], 1 );
				namearray( "IDDq", NAMEARRAY_QMS_DSP, SDO_QMS_GP, 1 );
			}
			//---------------Ativoot: Add end ------------------------------//

			qmsadcmode( SDO_QMS_GP, QMS_ADC_OFF );	// for PSQ
			mcumode( MCU_CH2, MCU_CLK, 2, MCU_CLKPSQ0, MCU_TRIGNORMAL, 0.0 );
			mcuconnect( MCU_CHLOFF, "GROUP%d", SDO_QMS_GP );
			lwait(3 MSEC); //Ativoot
			dpinviset("SCK", DPIN_OFF, 3.3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );

			//namearray( "IDDq", NAMEARRAY_QMS_DSP, SDO_QMS_GP, 1 );
			
			if( i == IDDQ_FULL )
				num_meas = IDDQ_MEASUREMENTS;
			else	//IDDQ_10VEC
				num_meas = 10;

			dsp_dsptohost( "IDDq", "IDDq", 1, (num_meas+2)*IDDQ_POINTS_PER_MEASUREMENT );	//add two more for reference and calibration

			average( "IDDq", 1, 3 );
			groupgetresults( Offset, NUM_SITES );
			msLogResultAll( DSIndex++, Offset );

			//average( "IDDq", (num_meas+2)*IDDQ_POINTS_PER_MEASUREMENT-2, (num_meas+2)*IDDQ_POINTS_PER_MEASUREMENT );	//last three points
			average( "IDDq", 7, 9 );	//3rd group
			groupgetresults( Verify, NUM_SITES );
			msLogResultAll( DSIndex++, Verify );

			FOR_EACH_SITE( site )
			{
				//if( (Offset[site].value - Verify[site].value) > 0.02 )		//IR drop should be 40mV
				if( (Offset[site].value - Verify[site].value) > 0.01 )		//IR drop should be 40mV
					msLogResult( site, DSIndex, 0 );
				else
					msLogResult( site, DSIndex, 1 );

				reference[site] = Offset[site].value;
				cal[site] = Verify[site].value;

			}
			DSIndex++;
			SetSubTestNumber( SubTestNmbr[DSIndex] );
			if(fastBin()) return( msSiteStat( MS_ALL ) );

			for( j = 1; j < num_meas+1; ++j )	//offset by 1 since reference is in 1st position and already measured
			{
				if( j ==1 )
				{
					start = j*IDDQ_POINTS_PER_MEASUREMENT + 1;
					stop = (j+1) * IDDQ_POINTS_PER_MEASUREMENT;
				}
				else		//skip the calibration level
				{
					start = (j+1)*IDDQ_POINTS_PER_MEASUREMENT + 1;
					stop = (j+2) * IDDQ_POINTS_PER_MEASUREMENT;
				}

				if( !Offline )
					average( "IDDq", start, stop );

				groupgetresults( IDDQavgs[j], NUM_SITES );
				msLogResultAll( DSIndex++, IDDQavgs[j] );
				if(fastBin()) return( msSiteStat( MS_ALL ) );
				
				FOR_EACH_SITE( site )
				{
					if(j==1)
						average_iddq[site] = 0;
	
					//leakage = ((Offset[site].value - IDDQavgs[j][site].value) / resistor) * 1E9;	//make nA
					leakage[site][j-1] = 20E-6 * (2E3/resistor) * ( (reference[site] - IDDQavgs[j][site].value ) / ( IDDQavgs[1][site].value - cal[site]) );
					leakage[site][j-1]*= 1E9;
					msLogResult( site, DSIndex, leakage[site][j-1] );
					average_iddq[site] += leakage[site][j-1];

					if( i == IDDQ_FULL && j <= 10 )
						delta_SHOVE[site][j-1] -= leakage[site][j-1];
					else if( i == IDDQ_10VEC )
						delta_SHOVE[site][j-1] = leakage[site][j-1];
				}
				DSIndex++;			
				SetSubTestNumber( SubTestNmbr[DSIndex] );
			}

			if( i == IDDQ_FULL && dsc == AA )
			{
				DSIndex+=22;
				SetSubTestNumber( SubTestNmbr[DSIndex] );

			}

			FOR_EACH_SITE( site )
				average_iddq[site] /= num_meas;

			for( j = 1; j < num_meas+1; ++j )		//offset by 1 since reference is in 1st position and already measured
			{
				start = j*IDDQ_POINTS_PER_MEASUREMENT + 1;
				stop = (j+1) * IDDQ_POINTS_PER_MEASUREMENT;

				if( j == num_meas - 1 )
					stop -= 1;

				FOR_EACH_SITE( site )
				{
					leakage[site][j-1]-= average_iddq[site];
					msLogResult( site, DSIndex, leakage[site][j-1] );
				}
				DSIndex++;
				SetSubTestNumber( SubTestNmbr[DSIndex] );
				if(fastBin()) return( msSiteStat( MS_ALL ) );
			}

			if( i == IDDQ_FULL && dsc == AA )
			{
				DSIndex+=11;
				SetSubTestNumber( SubTestNmbr[DSIndex] );

			}

			if( i == IDDQ_FULL && enable_shove_delta == 1 )
			{
				for( j = 0; j < 10; ++j )
				{
					FOR_EACH_SITE( site )
						msLogResult( site, DSIndex, delta_SHOVE[site][j] );
					DSIndex++;
					SetSubTestNumber( SubTestNmbr[DSIndex] );
				}
			}

			mcuconnect( MCU_CHLOFF, "GROUP%d", SDO_QMS_GP );
		}

		mcutimeout( 1 SEC );
	
		//////////////////////////////////////
		// Power-cycle the DUT

		apu12set(VREG_APU_GP, APU12_OFF, vreg, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
		apu12setcapload( VBB_APU_GP, APU12_FV, 0.0, APU12_30V, APU12_100MA, Tramp( VBB_NOM, 100, 2.3), APU12_PIN_TO_VI );
		if( product == A491061 )
			apu12set( VIO_APU_GP, APU12_FV, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );


		if( product == A491061 )
			dpinforce( "Enable", "0", DIG_HI, DIG_LO, MS_ALL );
		else
			apu12set( RESETN_APU_GP, APU12_FV, DIG_LO, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
		
		lwait( 10 MS );

		apu12setcapload( VBB_APU_GP, APU12_FV, VBB_NOM, APU12_30V, APU12_100MA, Tramp( VBB_NOM, 100, 2.3), APU12_PIN_TO_VI );

		if( product == A491061 )
		{
			apu12set( VIO_APU_GP, APU12_FV, scanVio, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
			dpinforce( "Enable", "1", DIG_HI, DIG_LO, MS_ALL );
		}
		else
			apu12set( RESETN_APU_GP, APU12_FV, DIG_HI, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );

		apu12setcapload( VREG_APU_GP, APU12_FV, vreg, APU12_30V, APU12_100MA, 1.5*Tramp( vreg, 100, 2.3), APU12_PIN_TO_VI );

		lwait( 10 MS );

		Test_Mode_Key();	// unlock the test mode registers

		tmMap.reset();

		lwait( 10 MS );

	}

	//////////////////////////////////////
	// Power-down the DUT
	if( product == A491061 )
		dpinforce( "Enable", "0", DIG_HI, DIG_LO, MS_ALL );
	else
		apu12set( RESETN_APU_GP, APU12_FV, DIG_LO, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	
	lwait( 10 MS );

	dpinviset( "GHx", DPIN_OFF, DIG_HI*.5, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Reference for SDO Buffer, 500 Ohm R pullup to Voltage source

	qmsset		( SDO_QMS_GP, QMS_OFF, QMS_100KHZ );
	qmspedestal	( SDO_QMS_GP, QMS_PED_OFF, 1.9, QMS_0p9X );	//-0.1V to 3.9V Range of QMS
	qmsadcmode	( SDO_QMS_GP, QMS_ADC_OFF );
	lwait( 1 MSEC );	// Let things settle
				 
	cbitopen(	C19_APUTOGLA_OR_LA_GP,			//disconnect APU from inputs
				C20_APUTOGLB_OR_LB_GP,			//disconnect APU from inputs
				C17_SDOTOQMS_OR_BUFFER_GP,		//SDO to BUFFER\QMS
				C48_SDODISC_OR_QMS_GP,			//SDO to BUFFER
				C34_QMSDISC_OR_SDO_GP			//QMS to SDO
					); 
	lwait( 2 MS );

	dpinforce( "STRn", "Z", DIG_HI, DIG_LO, MS_ALL );

	apu12set(VREG_APU_GP, APU12_FV, 14.5, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );
	apu12set( VIO_APU_GP, APU12_FV, VIO_MIN, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );

	if( Post_Scan == TRUE )
		Post_Scan = FALSE;
	else
		Post_Scan = TRUE;

	//set back to default for next block
	tmMap.reset();

//	if( temperature == HOT )
//		setSPIDefaultSpeed();
	
	return( msSiteStat( MS_ALL ) ); // Return w/status
} // END_ETS_PRGFLOW_FUNC

// Creates a text file that design can use to pinpoint failures
// Function parameters:	DPIN fail structure, number of failures, test type (Logic scan, integrity,...), SDO pin name, device number, DPIN board number
void	CreateVectorFailLog( DPIN_FAILSTR_EX pFailData[], int numfails, char *test_type, char *pin_name, char *device_num, int DPIN_board )
{
	long int		y2k_year_correction;
	int				actual_val;
	int				loop_idx;
	int				position;
	char			datestamp[10];
	char			DataFile[100];
	char			temp_buff[50];
	char			year[4];
	char			month[4];
	char			day[4];
	char			open_message[100];
	char			file_entry[300];
	char			temp[2];

	temp[0] = '\0';	//initialize
	temp[1] = '\0';	//set the null

	ofstream		myfile;

	time_t			lt;
	tm				*time_ptr;

	lt = time( NULL );
	time_ptr = localtime( &lt );															

	y2k_year_correction = time_ptr->tm_year - 100;											// years from 1900

	if( y2k_year_correction < 10 )	sprintf( year, "%s%d", "0", y2k_year_correction );
	else							sprintf( year, "%d",	y2k_year_correction );
	if( time_ptr->tm_mon+1 < 10 )	sprintf( month, "%s%d", "0", time_ptr->tm_mon + 1 );	// months since Jan, 0-11
	else							sprintf( month, "%d",	time_ptr->tm_mon + 1 );
	if( time_ptr->tm_mday < 10 )	sprintf( day, "%s%d", "0", time_ptr->tm_mday );			// day of the month, 1-31
	else							sprintf( day, "%d",	time_ptr->tm_mday );
	
	// Store the time and date
	sprintf(datestamp, "_%s_%s_%s", month, day, year );

	// Create the data file name
	sprintf( temp_buff, test_type ); 
	// Store in default location...
	sprintf( DataFile, "U:\\Users\\rtrotte\\491061\\SCAN\\ate_files\\testerfails_%s%s%s", test_type, datestamp,".txt" );

	// Open a new file for writing
	myfile.open( DataFile );

	// Check to make sure file is open, otherwise exit out
	if( !myfile.is_open() ) 
	{
		sprintf( open_message, "Error opening text file %s in default directory location (or program run location).", DataFile );
		etsMessageBox( open_message, MB_OK );
		return;
	}
	// Start dumping fail data into file - limit to size of array - we don't want to create infinite loop....
	if( numfails< 0x28004 )
	{
		for( loop_idx=0; loop_idx<numfails; loop_idx++ )
		{
			// Check the value - if expected low, then it should be high and vice versa
			if( (pFailData[loop_idx].expect[DPIN_board]) > 0 )
				actual_val=0;
			else
				actual_val=1;

			temp[0] = pFailData[loop_idx].label[0];

			if( temp[0] < '0' || temp[0] > '9' )
			{
				for( position=1; position<50; position++ )	//loop for 50 times, this should be more than enough space...
				{
					pFailData[loop_idx].label[position-1] = pFailData[loop_idx].label[position];
				}
			}

			for( position=0; position<50; position++ )	//loop for 50 times, this should be more than enough space...
			{
				temp[0] = pFailData[loop_idx].label[position];

				if( strcmp( temp, "_" )==0 )
					pFailData[loop_idx].label[position] = '.';
			}

			// Create the line item entry, then send it to file
			sprintf(file_entry, "Chip %s Pad %s Pattern %s offset %d Value %d\n", device_num, pin_name,  pFailData[loop_idx].label, pFailData[loop_idx].label_offset, actual_val );	//in converter 1.6.1-1 the offset was changed so subtract 1 to match up
			myfile << file_entry;
		}
	}
	// Close the file
	myfile.close();

	return;
}

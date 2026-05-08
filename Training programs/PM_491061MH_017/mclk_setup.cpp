#include	"includes.h"

bool noScan = false; // to help with debug throughput, if not running SCAN, skip loading the SCAN vector file

/*==========================================================================
FUNCTION:		Vecload()
				
DESCRIPTION		run the operator dequeue up panels and load the pds datasheet

CREATED: 		09/19/02, L. Ziegler	
				
STATUS: 		
===========================================================================*/
void Vecload()
{
	char vecFile[MAX_PATH], *pEnd;
	strcpy( vecFile, GetTestMainVariable(VEC_FILE) );
	
	if( gSecurityLvl > 0 )
	{
		//int yesNo = etsMessageBox( "Running Scan?", MB_YESNO );
		int yesNo = IDYES;

		switch( yesNo )
		{
		case IDNO: 
			assert( (pEnd = strstr(vecFile, ".evd")) != NULL );
			*pEnd = '\0';
			strcat( vecFile, "_NOSCAN.evd" );
			noScan = true; 
			break;

		case IDYES:

			if( dsc == AA )
			{
				assert( (pEnd = strstr(vecFile, ".evd")) != NULL );
				*pEnd = '\0';
				strcat( vecFile, "_AA.evd" );
			}


		default:
			noScan = false;
			break;
		}
	}

	if ( dpinvecload( vecFile ) )
		etsMessageBox("Could Not Initialize Vector File !!", MB_OK | MB_ICONSTOP);
}	// End of Vecload()


/*==========================================================================
FUNCTION:		Setup_Dpin()
				
DESCRIPTION		The purpose of this function is to load the vector file
				and setup all the associated timing

CREATED: 		10/31/06, Joe Butland
				
===========================================================================*/
void Setup_Clks()
{
	int clock_channel;

	// set the master clock 
	mcuset(MCU_MAIN, 25.0);

	// Set the rest of the clock channels to the default 1 MHz
	for( clock_channel = MCU_CH0; clock_channel <= MCU_CH15; ++clock_channel )
		mcumode( clock_channel, MCU_CLK, int(MASTER_CLOCK_FREQ_50MHZ / FREQ_1MHZ), MCU_CLKA, MCU_TRIGNORMAL, 0.0 );

	// ch0 100KHz for AWG Patterns
	mcumode( MCU_CH0, MCU_CLK, int(MASTER_CLOCK_FREQ_50MHZ / FREQ_100KHZ), MCU_CLKA, MCU_TRIGNORMAL, 0.0 );
	// ch1 100KHz for AWG Patterns
	mcumode( MCU_CH1, MCU_CLK, int(MASTER_CLOCK_FREQ_50MHZ / FREQ_100KHZ), MCU_CLKA, MCU_TRIGNORMAL, 0.0 );
	// ch2 PSQ0 clock for AWG patterns
	mcumode( MCU_CH2, MCU_CLK, 2, MCU_CLKPSQ0, MCU_TRIGNORMAL, 0.0 );
	// ch3 PSQ1 clock for digitizing.
	mcumode( MCU_CH3, MCU_CLK, 2, MCU_CLKPSQ1, MCU_TRIGNORMAL, 0.0 );
	// ch4 PSQ2 clock for digitizing.
	mcumode( MCU_CH4, MCU_CLK, 2, MCU_CLKPSQ2, MCU_TRIGNORMAL, 0.0 );
	// ch5 HCM Pattern clock 0.5kHz
	mcumode( MCU_CH5, MCU_CLK, 50000, MCU_CLKB, MCU_TRIGNORMAL, 0.0 );

	// ch8 10MHz for CS transients
	mcumode( MCU_CH8, MCU_CLK, int(MASTER_CLOCK_FREQ_50MHZ / FREQ_10MHZ), MCU_CLKA, MCU_TRIGNORMAL, 0.0 );
	// Use the MAIN Freq source to clock the Digital
	mcuclksource( MCU_CLKA, MCU_50MHZ );		
	mcuclksource( MCU_CLKB, MCU_MAIN );
}

void Setup_Dpin()
{

	double	vbb = VBB_NOM,
			vreg = 14.5,
			dpin_freq = 1.0,
			Vin_hi = DIG_HI,								
			Vin_lo = DIG_LO,										
			Vout_hi = RCV_HI,										
			Vout_lo = RCV_LO,
			TMin_hi = TM_HI;
	
	int		dss_divider = MASTER_CLOCK_FREQ_50MHZ/FREQ_1MHZ;  

	Setup_Clks();

	/////////////////////////////////////////////////////////////////////////////
	//	Serial Write \ Read for Misc Functions
	/////////////////////////////////////////////////////////////////////////////

	// Setup to default frequency of the digital clocks
	dss_divider = (int)(MASTER_CLOCK_FREQ_50MHZ/(FREQ_10MHZ));
	dpinperiod( dss_divider );

	//-----------------
	// Backstop timing and levels for unspecified vector sets (like all of the "queuedIO_##" labels
	dpintimeset( "STRn",	NULL,	NULL,  DPIN_TS_NORMAL,	DPIN_NF, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "SCK",		NULL,	NULL,  DPIN_TS_NORMAL,	DPIN_RO, 15,				 65,				 DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "SDI",		NULL,	NULL,  DPIN_TS_NORMAL,	DPIN_NF, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	//dpintimeset( "SDO",		NULL,	NULL,  DPIN_TS_NORMAL,	DPIN_NR, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, 75,				 DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "SDO",		NULL,	NULL,  DPIN_TS_NORMAL,	DPIN_NR, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, 100,				 DPIN_IGNORE_TIMING, MS_ALL );
	//dpintimeset( "SDO",		NULL,	NULL,  DPIN_TS_NORMAL,	DPIN_NR, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, 98,DPIN_IGNORE_TIMING, MS_ALL );//amtc

	dpinlevel(   "STRn",	NULL,	Vin_hi, Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpinlevel(   "SCK",		NULL,	Vin_hi, Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpinlevel(   "SDI",		NULL,	Vin_hi, Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpinlevel(   "SDO",		NULL,	Vin_hi, Vin_lo, 3.0,	 1.5,     MS_ALL );

	const int numberLabels = 100;

	for ( int labelNumber = 1; labelNumber <= numberLabels; labelNumber++ )
	{
		char label[20];
		char suffix[4];

		itoa( labelNumber, suffix, 10 );
		strcpy( label, "queuedIO_");
		strcat(label, suffix);

		dpintimeset( "STRn",	label,	"DefaultTimesetIn",  DPIN_TS_NORMAL,	DPIN_NF, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
		dpintimeset( "SCK",		label,	"DefaultTimesetIn",  DPIN_TS_NORMAL,	DPIN_RO, 15,				 65,				 DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
		dpintimeset( "SDI",		label,	"DefaultTimesetIn",  DPIN_TS_NORMAL,	DPIN_NF, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
		dpintimeset( "SDO",		label,	"DefaultTimesetOut",  DPIN_TS_NORMAL,	DPIN_NR, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, 75,				 DPIN_IGNORE_TIMING, MS_ALL );

		dpinlevel(   "STRn",	label,	Vin_hi, Vin_lo, Vout_hi, Vout_lo, MS_ALL );
		dpinlevel(   "SCK",		label,	Vin_hi, Vin_lo, Vout_hi, Vout_lo, MS_ALL );
		dpinlevel(   "SDI",		label,	Vin_hi, Vin_lo, Vout_hi, Vout_lo, MS_ALL );
		dpinlevel(   "SDO",		label,	Vin_hi, Vin_lo, 3.0,	 1.5,     MS_ALL );
	}

	const int numberQAWD = 24;

	for (labelNumber = 0; labelNumber < numberQAWD; labelNumber++ )
	{
		char label[20];
		char suffix[4];

		itoa( labelNumber, suffix, 10 );
		strcpy( label, "QAWD_");
		strcat(label, suffix);

		dpintimeset( "STRn",	label,	"DefaultTimesetIn",  DPIN_TS_NORMAL,	DPIN_NF, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
		dpintimeset( "SCK",		label,	"DefaultTimesetIn",  DPIN_TS_NORMAL,	DPIN_RO, 15,				 65,				 DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
		dpintimeset( "SDI",		label,	"DefaultTimesetIn",  DPIN_TS_NORMAL,	DPIN_NF, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
		dpintimeset( "SDO",		label,	"DefaultTimesetOut",  DPIN_TS_NORMAL,	DPIN_NR, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, 75,				 DPIN_IGNORE_TIMING, MS_ALL );

		dpinlevel(   "STRn",	label,	Vin_hi, Vin_lo, Vout_hi, Vout_lo, MS_ALL );
		dpinlevel(   "SCK",		label,	Vin_hi, Vin_lo, Vout_hi, Vout_lo, MS_ALL );
		dpinlevel(   "SDI",		label,	Vin_hi, Vin_lo, Vout_hi, Vout_lo, MS_ALL );
		dpinlevel(   "SDO",		label,	Vin_hi, Vin_lo, 3.0,	 1.5,     MS_ALL );
	}


	//-----------------
	// "Twc_queuedIO_##"
	dpintimeset( "STRn",	"Twc_queuedIO", "DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "SCK",		"Twc_queuedIO", "DefaultTimesetIn", DPIN_TS_PCNT, DPIN_RO, 15,					65,					DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "SDI",		"Twc_queuedIO", "DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpinlevel(   "STRn",	"Twc_queuedIO", Vin_hi, Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpinlevel(   "SCK",		"Twc_queuedIO", Vin_hi, Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpinlevel(   "SDI",		"Twc_queuedIO", Vin_hi, Vin_lo, Vout_hi, Vout_lo, MS_ALL );

	const int numberTWCLabels = 40;

	for ( int labelNumber = 1; labelNumber <= numberTWCLabels; labelNumber++ )
	{
		char label[20];
		char suffix[4];

		itoa( labelNumber, suffix, 10 );
		strcpy( label, "Twc_queuedIO_");
		strcat(label, suffix);

		dpintimeset( "STRn",	label,	"DefaultTimesetIn",  DPIN_TS_NORMAL,	DPIN_NF, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
		dpintimeset( "SCK",		label,	"DefaultTimesetIn",  DPIN_TS_PCNT,		DPIN_RO, 15,				 65,				 DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
		dpintimeset( "SDI",		label,	"DefaultTimesetIn",  DPIN_TS_NORMAL,	DPIN_NF, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
		dpintimeset( "SDO",		label,	"DefaultTimesetOut",  DPIN_TS_PCNT,		DPIN_NR, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, 75,				 DPIN_IGNORE_TIMING, MS_ALL );

		dpinlevel(   "STRn",	label,	Vin_hi, Vin_lo, Vout_hi, Vout_lo, MS_ALL );
		dpinlevel(   "SCK",		label,	Vin_hi, Vin_lo, Vout_hi, Vout_lo, MS_ALL );
		dpinlevel(   "SDI",		label,	Vin_hi, Vin_lo, Vout_hi, Vout_lo, MS_ALL );
		dpinlevel(   "SDO",		label,	Vin_hi, Vin_lo, 3.0,	 1.5,     MS_ALL );
	}

	//-----------------
	// "load_serial_16"
	dpintimeset( "STRn",	"load_serial_16", "DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "SCK",		"load_serial_16", "DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_RO, 15,					65,					DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "SDI",		"load_serial_16", "DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpinlevel(   "STRn",	"load_serial_16", Vin_hi, Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpinlevel(   "SCK",		"load_serial_16", Vin_hi, Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpinlevel(   "SDI",		"load_serial_16", Vin_hi, Vin_lo, Vout_hi, Vout_lo, MS_ALL );

	//-----------------
	// "load_serial_16_Twc"
	dpintimeset( "STRn",	"load_serial_16_Twc", "DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "SCK",		"load_serial_16_Twc", "DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_RO, 15,					65,					DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "SDI",		"load_serial_16_Twc", "DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpinlevel(   "STRn",	"load_serial_16_Twc", Vin_hi, Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpinlevel(   "SCK",		"load_serial_16_Twc", Vin_hi, Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpinlevel(   "SDI",		"load_serial_16_Twc", Vin_hi, Vin_lo, Vout_hi, Vout_lo, MS_ALL );

	//-----------------
	// "read_serial_16"
	dpintimeset( "STRn",	"read_serial_16",	"DefaultTimesetIn",  DPIN_TS_NORMAL,	DPIN_NF, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "SCK",		"read_serial_16",	"DefaultTimesetIn",  DPIN_TS_NORMAL,	DPIN_RO, 15,				 65,				 DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "SDI",		"read_serial_16",	"DefaultTimesetIn",  DPIN_TS_NORMAL,	DPIN_NF, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "SDO",		"read_serial_16",	"DefaultTimesetOut", DPIN_TS_NORMAL,	DPIN_NR, 75,				 DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );

	dpinlevel(   "STRn",	"read_serial_16",	Vin_hi, Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpinlevel(   "SCK",		"read_serial_16",	Vin_hi, Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpinlevel(   "SDI",		"read_serial_16",	Vin_hi, Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpinlevel(   "SDO",		"read_serial_16",	Vin_hi, Vin_lo, 3.0,	1.5, MS_ALL );	

	//-----------------
	// "read_serial_16_Twc"
	dpintimeset( "STRn",	"read_serial_16_Twc",	"DefaultTimesetIn",  DPIN_TS_NORMAL,	DPIN_NF, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "SCK",		"read_serial_16_Twc",	"DefaultTimesetIn",  DPIN_TS_NORMAL,	DPIN_RO, 15,				 65,				 DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "SDI",		"read_serial_16_Twc",	"DefaultTimesetIn",  DPIN_TS_NORMAL,	DPIN_NF, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "SDO",		"read_serial_16_Twc",	"DefaultTimesetOut", DPIN_TS_NORMAL,	DPIN_NR, 75,				 DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );

	dpinlevel(   "STRn",	"read_serial_16_Twc",	Vin_hi, Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpinlevel(   "SCK",		"read_serial_16_Twc",	Vin_hi, Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpinlevel(   "SDI",		"read_serial_16_Twc",	Vin_hi, Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpinlevel(   "SDO",		"read_serial_16_Twc",	Vin_hi, Vin_lo, 3.0,	1.5, MS_ALL );	

	//-----------------
	// "read_status_16"
	dpintimeset( "STRn",	"read_status_16",	"DefaultTimesetIn",  DPIN_TS_NORMAL,	DPIN_NF, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "SCK",		"read_status_16",	"DefaultTimesetIn",  DPIN_TS_NORMAL,	DPIN_RO, 15,				 65,				 DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "SDI",		"read_status_16",	"DefaultTimesetIn",  DPIN_TS_NORMAL,	DPIN_NF, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "SDO",		"read_status_16",	"DefaultTimesetOut", DPIN_TS_NORMAL,	DPIN_NR, 75,				 DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );

	dpinlevel(   "STRn",	"read_status_16",	Vin_hi, Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpinlevel(   "SCK",		"read_status_16",	Vin_hi, Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpinlevel(   "SDI",		"read_status_16",	Vin_hi, Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpinlevel(   "SDO",		"read_status_16",	Vin_hi, Vin_lo, 3.0,	1.5, MS_ALL );	


	//-----------------
	// "TestModeKey"
	dpintimeset( "STRn",	"TestModeKey",	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "SCK",		"TestModeKey",	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_RO, 15,					65,				DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "SDI",		"TestModeKey",	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "SDO",		"TestModeKey",	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpinlevel(	 "STRn",	"TestModeKey",	Vin_hi,  Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpinlevel(	 "SCK",		"TestModeKey",	Vin_hi,  Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpinlevel(   "SDI",		"TestModeKey",	TMin_hi, Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpinlevel(   "SDO",		"TestModeKey",	Vin_hi,  Vin_lo, Vout_hi, Vout_lo, MS_ALL );

	//-----------------
	// "VDS_HS_Monitor"
	dpintimeset( "STRn",	"VDS_HS_Monitor",	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "SCK",		"VDS_HS_Monitor",	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_RO, 15,					65,				DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "SDI",		"VDS_HS_Monitor",	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "SDO",		"VDS_HS_Monitor",	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpinlevel(	 "STRn",	"VDS_HS_Monitor",	Vin_hi,  Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpinlevel(	 "SCK",		"VDS_HS_Monitor",	Vin_hi,  Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpinlevel(   "SDI",		"VDS_HS_Monitor",	Vin_hi, Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpinlevel(   "SDO",		"VDS_HS_Monitor",	Vin_hi,  Vin_lo, Vout_hi, Vout_lo, MS_ALL );

	//-----------------
	// "VDS_LS_Monitor"
	dpintimeset( "STRn",	"VDS_LS_Monitor",	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "SCK",		"VDS_LS_Monitor",	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_RO, 15,					65,				DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "SDI",		"VDS_LS_Monitor",	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "SDO",		"VDS_LS_Monitor",	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpinlevel(	 "STRn",	"VDS_LS_Monitor",	Vin_hi,  Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpinlevel(	 "SCK",		"VDS_LS_Monitor",	Vin_hi,  Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpinlevel(   "SDI",		"VDS_LS_Monitor",	Vin_hi, Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpinlevel(   "SDO",		"VDS_LS_Monitor",	Vin_hi,  Vin_lo, Vout_hi, Vout_lo, MS_ALL );

	//-----------------
	// "OLandOC"
	dpintimeset( "STRn",	"OLandOC",	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "SCK",		"OLandOC",	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_RO, 15,					65,				DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "SDI",		"OLandOC",	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "SDO",		"OLandOC",	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpinlevel(	 "STRn",	"OLandOC",	Vin_hi,  Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpinlevel(	 "SCK",		"OLandOC",	Vin_hi,  Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpinlevel(   "SDI",		"OLandOC",	Vin_hi, Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpinlevel(   "SDO",		"OLandOC",	Vin_hi,  Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	
	//-----------------
	// "Sense_1_calibration_time"
	dpintimeset( "STRn",	"Sense_1_calibration_time",	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "SCK",		"Sense_1_calibration_time",	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_RO, 15,					65,				DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "SDI",		"Sense_1_calibration_time",	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpinlevel(	 "STRn",	"Sense_1_calibration_time",	Vin_hi,  Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpinlevel(	 "SCK",		"Sense_1_calibration_time",	Vin_hi,  Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpinlevel(   "SDI",		"Sense_1_calibration_time",	Vin_hi, Vin_lo, Vout_hi, Vout_lo, MS_ALL );

	//-----------------
	// "Sense_2_calibration_time"
	dpintimeset( "STRn",	"Sense_2_calibration_time",	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "SCK",		"Sense_2_calibration_time",	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_RO, 15,					65,				DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "SDI",		"Sense_2_calibration_time",	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpinlevel(	 "STRn",	"Sense_2_calibration_time",	Vin_hi,  Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpinlevel(	 "SCK",		"Sense_2_calibration_time",	Vin_hi,  Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpinlevel(   "SDI",		"Sense_2_calibration_time",	Vin_hi, Vin_lo, Vout_hi, Vout_lo, MS_ALL );

	//-----------------
	// "Sense_3_calibration_time"
	dpintimeset( "STRn",	"Sense_3_calibration_time",	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "SCK",		"Sense_3_calibration_time",	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_RO, 15,					65,				DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "SDI",		"Sense_3_calibration_time",	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpinlevel(	 "STRn",	"Sense_3_calibration_time",	Vin_hi,  Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpinlevel(	 "SCK",		"Sense_3_calibration_time",	Vin_hi,  Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpinlevel(   "SDI",		"Sense_3_calibration_time",	Vin_hi, Vin_lo, Vout_hi, Vout_lo, MS_ALL );

	//-----------------
	// "OL_OffState"
	dpintimeset( "STRn",	"OL_OffState",	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "SCK",		"OL_OffState",	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_RO, 15,					65,				DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "SDI",		"OL_OffState",	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "SDO",		"OL_OffState",	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpinlevel(	 "STRn",	"OL_OffState",	Vin_hi,  Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpinlevel(	 "SCK",		"OL_OffState",	Vin_hi,  Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpinlevel(   "SDI",		"OL_OffState",	Vin_hi, Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpinlevel(   "SDO",		"OL_OffState",	Vin_hi,  Vin_lo, Vout_hi, Vout_lo, MS_ALL );

	//-----------------
	// "Islew_GLA"
	dpintimeset( "LA",		"Islew_GLA",	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpinlevel(	 "LA",		"Islew_GLA",	Vin_hi,  Vin_lo, Vout_hi, Vout_lo, MS_ALL );

	//-----------------
	// "Islew_All"
	dpintimeset( "LA",		"Islew_All",	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpinlevel(	 "LA",		"Islew_All",	Vin_hi,  Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpintimeset( "LB",		"Islew_All",	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpinlevel(	 "LB",		"Islew_All",	Vin_hi,  Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpintimeset( "LC",		"Islew_All",	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpinlevel(	 "LC",		"Islew_All",	Vin_hi,  Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpintimeset( "HA",		"Islew_All",	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpinlevel(	 "HA",		"Islew_All",	Vin_hi,  Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpintimeset( "HB",		"Islew_All",	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpinlevel(	 "HB",		"Islew_All",	Vin_hi,  Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpintimeset( "HC",		"Islew_All",	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpinlevel(	 "HC",		"Islew_All",	Vin_hi,  Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	
	//-----------------
	// "Islew_Current"
	dpintimeset( "LA",		"Islew_Current",	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpinlevel(	 "LA",		"Islew_Current",	Vin_hi,  Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpintimeset( "LB",		"Islew_Current",	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpinlevel(	 "LB",		"Islew_Current",	Vin_hi,  Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpintimeset( "LC",		"Islew_Current",	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpinlevel(	 "LC",		"Islew_Current",	Vin_hi,  Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpintimeset( "HA",		"Islew_Current",	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpinlevel(	 "HA",		"Islew_Current",	Vin_hi,  Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpintimeset( "HB",		"Islew_Current",	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpinlevel(	 "HB",		"Islew_Current",	Vin_hi,  Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpintimeset( "HC",		"Islew_Current",	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpinlevel(	 "HC",		"Islew_Current",	Vin_hi,  Vin_lo, Vout_hi, Vout_lo, MS_ALL );


	//-----------------
	// "Hx_Logic_Threshold"
	dpintimeset( "STRn",	"Hx_Logic_Threshold",	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "SCK",		"Hx_Logic_Threshold",	"DefaultTimesetIn", DPIN_TS_NORMAL,	DPIN_RO, 15,					65,					DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "SDI",		"Hx_Logic_Threshold",	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "SDO",		"Hx_Logic_Threshold",	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpinlevel(	 "STRn",	"Hx_Logic_Threshold",	Vin_hi,  Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpinlevel(	 "SCK",		"Hx_Logic_Threshold",	Vin_hi,  Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpinlevel(   "SDI",		"Hx_Logic_Threshold",	Vin_hi, Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpinlevel(   "SDO",		"Hx_Logic_Threshold",	Vin_hi,  Vin_lo, Vout_hi, Vout_lo, MS_ALL );

	dpintimeset( "STRn",	"Hx_Logic_Threshold_107",	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "SCK",		"Hx_Logic_Threshold_107",	"DefaultTimesetIn", DPIN_TS_NORMAL,	DPIN_RO, 15,					65,					DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "SDI",		"Hx_Logic_Threshold_107",	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "SDO",		"Hx_Logic_Threshold_107",	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpinlevel(	 "STRn",	"Hx_Logic_Threshold_107",	Vin_hi,  Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpinlevel(	 "SCK",		"Hx_Logic_Threshold_107",	Vin_hi,  Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpinlevel(   "SDI",		"Hx_Logic_Threshold_107",	Vin_hi, Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpinlevel(   "SDO",		"Hx_Logic_Threshold_107",	Vin_hi,  Vin_lo, Vout_hi, Vout_lo, MS_ALL );


	//-----------------
	// "Lx_Logic_Threshold"
	dpintimeset( "STRn",	"Lx_Logic_Threshold",	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "SCK",		"Lx_Logic_Threshold",	"DefaultTimesetIn", DPIN_TS_NORMAL,	DPIN_RO, 15,					65,					DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "SDI",		"Lx_Logic_Threshold",	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "SDO",		"Lx_Logic_Threshold",	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpinlevel(	 "STRn",	"Lx_Logic_Threshold",	Vin_hi,  Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpinlevel(	 "SCK",		"Lx_Logic_Threshold",	Vin_hi,  Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpinlevel(   "SDI",		"Lx_Logic_Threshold",	Vin_hi, Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpinlevel(   "SDO",		"Lx_Logic_Threshold",	Vin_hi,  Vin_lo, Vout_hi, Vout_lo, MS_ALL );

	dpintimeset( "STRn",	"Lx_Logic_Threshold_107",	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "SCK",		"Lx_Logic_Threshold_107",	"DefaultTimesetIn", DPIN_TS_NORMAL,	DPIN_RO, 15,					65,					DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "SDI",		"Lx_Logic_Threshold_107",	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "SDO",		"Lx_Logic_Threshold_107",	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpinlevel(	 "STRn",	"Lx_Logic_Threshold_107",	Vin_hi,  Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpinlevel(	 "SCK",		"Lx_Logic_Threshold_107",	Vin_hi,  Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpinlevel(   "SDI",		"Lx_Logic_Threshold_107",	Vin_hi, Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpinlevel(   "SDO",		"Lx_Logic_Threshold_107",	Vin_hi,  Vin_lo, Vout_hi, Vout_lo, MS_ALL );



	//-----------------
	// "SPI_Logic_Threshold"
	dpintimeset( "STRn",	"SPI_Logic_Threshold",	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "SCK",		"SPI_Logic_Threshold",	"DefaultTimesetIn", DPIN_TS_NORMAL,	DPIN_RO, 15,					65,					DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "SDI",		"SPI_Logic_Threshold",	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "SDO",		"SPI_Logic_Threshold",	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpinlevel(	 "STRn",	"SPI_Logic_Threshold",	Vin_hi,  Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpinlevel(	 "SCK",		"SPI_Logic_Threshold",	Vin_hi,  Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpinlevel(   "SDI",		"SPI_Logic_Threshold",	Vin_hi, Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpinlevel(   "SDO",		"SPI_Logic_Threshold",	Vin_hi,  Vin_lo, Vout_hi, Vout_lo, MS_ALL );


	//-----------------
	// "ERP_Logic_Threshold"
	dpintimeset( "STRn",	"ERP_Logic_Threshold",	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "SCK",		"ERP_Logic_Threshold",	"DefaultTimesetIn", DPIN_TS_NORMAL,	DPIN_RO, 15,					65,					DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "SDI",		"ERP_Logic_Threshold",	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "SDO",		"ERP_Logic_Threshold",	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpinlevel(	 "STRn",	"ERP_Logic_Threshold",	Vin_hi,  Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpinlevel(	 "SCK",		"ERP_Logic_Threshold",	Vin_hi,  Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpinlevel(   "SDI",		"ERP_Logic_Threshold",	Vin_hi, Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpinlevel(   "SDO",		"ERP_Logic_Threshold",	Vin_hi,  Vin_lo, Vout_hi, Vout_lo, MS_ALL );

	//-----------------
	// "PHA|B|C_Rise" & "PHA|B|C_Fall"
	dpintimeset( "HA",	"PHA_Rise",	"DefaultTimesetIn", DPIN_TS_NORMAL,		DPIN_NF,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "HA",	"PHA_Fall",	"DefaultTimesetIn", DPIN_TS_NORMAL,		DPIN_NF,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpinlevel(   "HA",	"PHA_Rise",	Vin_hi, Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpinlevel(   "HA",	"PHA_Fall",	Vin_hi, Vin_lo, Vout_hi, Vout_lo, MS_ALL );

	dpintimeset( "HB",	"PHB_Rise",	"DefaultTimesetIn", DPIN_TS_NORMAL,		DPIN_NF,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "HB",	"PHB_Fall",	"DefaultTimesetIn", DPIN_TS_NORMAL,		DPIN_NF,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpinlevel(   "HB",	"PHB_Rise",	Vin_hi, Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpinlevel(   "HB",	"PHB_Fall",	Vin_hi, Vin_lo, Vout_hi, Vout_lo, MS_ALL );

	dpintimeset( "HC",	"PHC_Rise",	"DefaultTimesetIn", DPIN_TS_NORMAL,		DPIN_NF,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "HC",	"PHC_Fall",	"DefaultTimesetIn", DPIN_TS_NORMAL,		DPIN_NF,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpinlevel(   "HC",	"PHC_Rise",	Vin_hi, Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpinlevel(   "HC",	"PHC_Fall",	Vin_hi, Vin_lo, Vout_hi, Vout_lo, MS_ALL );

	dpintimeset( "LA",	"PLA_Rise",	"DefaultTimesetIn", DPIN_TS_NORMAL,		DPIN_NF,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "LA",	"PLA_Fall",	"DefaultTimesetIn", DPIN_TS_NORMAL,		DPIN_NF,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpinlevel(   "LA",	"PLA_Rise",	Vin_hi, Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpinlevel(   "LA",	"PLA_Fall",	Vin_hi, Vin_lo, Vout_hi, Vout_lo, MS_ALL );
				 
	dpintimeset( "LB",	"PLB_Rise",	"DefaultTimesetIn", DPIN_TS_NORMAL,		DPIN_NF,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "LB",	"PLB_Fall",	"DefaultTimesetIn", DPIN_TS_NORMAL,		DPIN_NF,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpinlevel(   "LB",	"PLB_Rise",	Vin_hi, Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpinlevel(   "LB",	"PLB_Fall",	Vin_hi, Vin_lo, Vout_hi, Vout_lo, MS_ALL );
				 
	dpintimeset( "LC",	"PLC_Rise",	"DefaultTimesetIn", DPIN_TS_NORMAL,		DPIN_NF,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "LC",	"PLC_Fall",	"DefaultTimesetIn", DPIN_TS_NORMAL,		DPIN_NF,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpinlevel(   "LC",	"PLC_Rise",	Vin_hi, Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpinlevel(   "LC",	"PLC_Fall",	Vin_hi, Vin_lo, Vout_hi, Vout_lo, MS_ALL );

	dpintimeset( "GHx",	"PHA_Rise",	"DefaultTimesetOut", DPIN_TS_NORMAL, DPIN_NR, 75*10, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "GHx",	"PHA_Fall",	"DefaultTimesetOut", DPIN_TS_NORMAL, DPIN_NR, 75*10, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpinlevel(   "GHx",	"PHA_Rise",	Vin_hi, Vin_lo, 0.75*(vreg/2.0), 0.15*(vreg/2.0), MS_ALL );
	dpinlevel(   "GHx",	"PHA_Fall",	Vin_hi, Vin_lo, 0.75*(vreg/2.0), 0.15*(vreg/2.0), MS_ALL );
	
	dpintimeset( "GHx",	"PHB_Rise",	"DefaultTimesetOut", DPIN_TS_NORMAL, DPIN_NR, 75*10, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "GHx",	"PHB_Fall",	"DefaultTimesetOut", DPIN_TS_NORMAL, DPIN_NR, 75*10, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpinlevel(   "GHx",	"PHB_Rise",	Vin_hi, Vin_lo, 0.75*(vreg/2.0), 0.15*(vreg/2.0), MS_ALL );
	dpinlevel(   "GHx",	"PHB_Fall",	Vin_hi, Vin_lo, 0.75*(vreg/2.0), 0.15*(vreg/2.0), MS_ALL );

	dpintimeset( "GHx",	"PHC_Rise",	"DefaultTimesetOut", DPIN_TS_NORMAL, DPIN_NR, 75*10, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "GHx",	"PHC_Fall",	"DefaultTimesetOut", DPIN_TS_NORMAL, DPIN_NR, 75*10, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpinlevel(   "GHx",	"PHC_Rise",	Vin_hi, Vin_lo, 0.75*(vreg/2.0), 0.15*(vreg/2.0), MS_ALL );
	dpinlevel(   "GHx",	"PHC_Fall",	Vin_hi, Vin_lo, 0.75*(vreg/2.0), 0.15*(vreg/2.0), MS_ALL );

	dpintimeset( "GLx",	"PLA_Rise",	"DefaultTimesetOut", DPIN_TS_NORMAL, DPIN_NR, 75*10, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "GLx",	"PLA_Fall",	"DefaultTimesetOut", DPIN_TS_NORMAL, DPIN_NR, 75*10, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpinlevel(   "GLx",	"PLA_Rise",	Vin_hi, Vin_lo, 0.75*(vreg/2.0), 0.15*(vreg/2.0), MS_ALL );
	dpinlevel(   "GLx",	"PLA_Fall",	Vin_hi, Vin_lo, 0.75*(vreg/2.0), 0.15*(vreg/2.0), MS_ALL );
	
	dpintimeset( "GLx",	"PLB_Rise",	"DefaultTimesetOut", DPIN_TS_NORMAL, DPIN_NR, 75*10, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "GLx",	"PLB_Fall",	"DefaultTimesetOut", DPIN_TS_NORMAL, DPIN_NR, 75*10, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpinlevel(   "GLx",	"PLB_Rise",	Vin_hi, Vin_lo, 0.75*(vreg/2.0), 0.15*(vreg/2.0), MS_ALL );
	dpinlevel(   "GLx",	"PLB_Fall",	Vin_hi, Vin_lo, 0.75*(vreg/2.0), 0.15*(vreg/2.0), MS_ALL );

	dpintimeset( "GLx",	"PLC_Rise",	"DefaultTimesetOut", DPIN_TS_NORMAL, DPIN_NR, 75*10, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "GLx",	"PLC_Fall",	"DefaultTimesetOut", DPIN_TS_NORMAL, DPIN_NR, 75*10, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpinlevel(   "GLx",	"PLC_Rise",	Vin_hi, Vin_lo, 0.75*(vreg/2.0), 0.15*(vreg/2.0), MS_ALL );
	dpinlevel(   "GLx",	"PLC_Fall",	Vin_hi, Vin_lo, 0.75*(vreg/2.0), 0.15*(vreg/2.0), MS_ALL );

	char *Idead_pat[]	= {	"DT_GHAoff_GLAon", "DT_GLAoff_GHAon", "DT_GHBoff_GLBon", "DT_GLBoff_GHBon", "DT_GHCoff_GLCon", "DT_GLCoff_GHCon"  };

	int idx;

	for( idx=0; idx<6; idx++ )
	{
		// Dead time tests
		dpintimeset( "HA",	Idead_pat[idx],	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
		dpintimeset( "LA",	Idead_pat[idx],	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
		dpintimeset( "HB",	Idead_pat[idx],	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
		dpintimeset( "LB",	Idead_pat[idx],	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
		dpintimeset( "HC",	Idead_pat[idx],	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
		dpintimeset( "LC",	Idead_pat[idx],	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );

		dpinlevel (	 "HA",	Idead_pat[idx],	DIG_HI, DIG_LO, RCV_HI, RCV_LO, MS_ALL );	// Set the digital drive levels & receiver thresholds
		dpinlevel (	 "LA",	Idead_pat[idx],	DIG_HI, DIG_LO, RCV_HI, RCV_LO, MS_ALL );	// Set the digital drive levels & receiver thresholds
		dpinlevel (	 "HB",	Idead_pat[idx],	DIG_HI, DIG_LO, RCV_HI, RCV_LO, MS_ALL );	// Set the digital drive levels & receiver thresholds
		dpinlevel (	 "LB",	Idead_pat[idx],	DIG_HI, DIG_LO, RCV_HI, RCV_LO, MS_ALL );	// Set the digital drive levels & receiver thresholds
		dpinlevel (	 "HC",	Idead_pat[idx],	DIG_HI, DIG_LO, RCV_HI, RCV_LO, MS_ALL );	// Set the digital drive levels & receiver thresholds
		dpinlevel (	 "LC",	Idead_pat[idx],	DIG_HI, DIG_LO, RCV_HI, RCV_LO, MS_ALL );	// Set the digital drive levels & receiver thresholds
	}

	char *QualTime_pat[]	= {	"Vgs_QualTime_GHA", "Vgs_QualTime_GHB", "Vgs_QualTime_GHC", "Vgs_QualTime_GLA", "Vgs_QualTime_GLB", "Vgs_QualTime_GLC"  };

	for( idx=0; idx<6; idx++ )
	{
		// Dead time tests
		dpintimeset( "HA",	QualTime_pat[idx],	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
		dpintimeset( "LA",	QualTime_pat[idx],	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
		dpintimeset( "HB",	QualTime_pat[idx],	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
		dpintimeset( "LB",	QualTime_pat[idx],	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
		dpintimeset( "HC",	QualTime_pat[idx],	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
		dpintimeset( "LC",	QualTime_pat[idx],	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );

		dpinlevel (	 "HA",	QualTime_pat[idx],	DIG_HI, DIG_LO, RCV_HI, RCV_LO, MS_ALL );	// Set the digital drive levels & receiver thresholds
		dpinlevel (	 "LA",	QualTime_pat[idx],	DIG_HI, DIG_LO, RCV_HI, RCV_LO, MS_ALL );	// Set the digital drive levels & receiver thresholds
		dpinlevel (	 "HB",	QualTime_pat[idx],	DIG_HI, DIG_LO, RCV_HI, RCV_LO, MS_ALL );	// Set the digital drive levels & receiver thresholds
		dpinlevel (	 "LB",	QualTime_pat[idx],	DIG_HI, DIG_LO, RCV_HI, RCV_LO, MS_ALL );	// Set the digital drive levels & receiver thresholds
		dpinlevel (	 "HC",	QualTime_pat[idx],	DIG_HI, DIG_LO, RCV_HI, RCV_LO, MS_ALL );	// Set the digital drive levels & receiver thresholds
		dpinlevel (	 "LC",	QualTime_pat[idx],	DIG_HI, DIG_LO, RCV_HI, RCV_LO, MS_ALL );	// Set the digital drive levels & receiver thresholds
	}


	//-----------------
	// "Rdson"
	dpintimeset( "HA",	"Rdson1",	"DefaultTimesetIn", DPIN_TS_NORMAL,		DPIN_NF,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "LA",	"Rdson1",	"DefaultTimesetIn", DPIN_TS_NORMAL,		DPIN_NF,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "HB",	"Rdson1",	"DefaultTimesetIn", DPIN_TS_NORMAL,		DPIN_NF,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "LB",	"Rdson1",	"DefaultTimesetIn", DPIN_TS_NORMAL,		DPIN_NF,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "HC",	"Rdson1",	"DefaultTimesetIn", DPIN_TS_NORMAL,		DPIN_NF,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "LC",	"Rdson1",	"DefaultTimesetIn", DPIN_TS_NORMAL,		DPIN_NF,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpinlevel(   "HA",	"Rdson1",	Vin_hi, Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpinlevel(   "LA",	"Rdson1",	Vin_hi, Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpinlevel(   "HB",	"Rdson1",	Vin_hi, Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpinlevel(   "LB",	"Rdson1",	Vin_hi, Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpinlevel(   "HC",	"Rdson1",	Vin_hi, Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpinlevel(   "LC",	"Rdson1",	Vin_hi, Vin_lo, Vout_hi, Vout_lo, MS_ALL );

	dpintimeset( "HA",	"Rdson2",	"DefaultTimesetIn", DPIN_TS_NORMAL,		DPIN_NF,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "LA",	"Rdson2",	"DefaultTimesetIn", DPIN_TS_NORMAL,		DPIN_NF,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "HB",	"Rdson2",	"DefaultTimesetIn", DPIN_TS_NORMAL,		DPIN_NF,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "LB",	"Rdson2",	"DefaultTimesetIn", DPIN_TS_NORMAL,		DPIN_NF,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "HC",	"Rdson2",	"DefaultTimesetIn", DPIN_TS_NORMAL,		DPIN_NF,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "LC",	"Rdson2",	"DefaultTimesetIn", DPIN_TS_NORMAL,		DPIN_NF,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpinlevel(   "HA",	"Rdson2",	Vin_hi, Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpinlevel(   "LA",	"Rdson2",	Vin_hi, Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpinlevel(   "HB",	"Rdson2",	Vin_hi, Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpinlevel(   "LB",	"Rdson2",	Vin_hi, Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpinlevel(   "HC",	"Rdson2",	Vin_hi, Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpinlevel(   "LC",	"Rdson2",	Vin_hi, Vin_lo, Vout_hi, Vout_lo, MS_ALL );

	dpintimeset( "HA",	"RdsonWithEN_Rdson1",	"DefaultTimesetIn", DPIN_TS_NORMAL,		DPIN_NF,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "LA",	"RdsonWithEN_Rdson1",	"DefaultTimesetIn", DPIN_TS_NORMAL,		DPIN_NF,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "HB",	"RdsonWithEN_Rdson1",	"DefaultTimesetIn", DPIN_TS_NORMAL,		DPIN_NF,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "LB",	"RdsonWithEN_Rdson1",	"DefaultTimesetIn", DPIN_TS_NORMAL,		DPIN_NF,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "HC",	"RdsonWithEN_Rdson1",	"DefaultTimesetIn", DPIN_TS_NORMAL,		DPIN_NF,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "LC",	"RdsonWithEN_Rdson1",	"DefaultTimesetIn", DPIN_TS_NORMAL,		DPIN_NF,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "Enable","RdsonWithEN_Rdson1",	"DefaultTimesetIn", DPIN_TS_NORMAL,		DPIN_NF,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpinlevel(   "HA",	"RdsonWithEN_Rdson1",	Vin_hi, Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpinlevel(   "LA",	"RdsonWithEN_Rdson1",	Vin_hi, Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpinlevel(   "HB",	"RdsonWithEN_Rdson1",	Vin_hi, Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpinlevel(   "LB",	"RdsonWithEN_Rdson1",	Vin_hi, Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpinlevel(   "HC",	"RdsonWithEN_Rdson1",	Vin_hi, Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpinlevel(   "LC",	"RdsonWithEN_Rdson1",	Vin_hi, Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpinlevel(   "Enable","RdsonWithEN_Rdson1",	Vin_hi, Vin_lo, Vout_hi, Vout_lo, MS_ALL );

	dpintimeset( "HA",	"RdsonWithEN_Rdson2",	"DefaultTimesetIn", DPIN_TS_NORMAL,		DPIN_NF,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "LA",	"RdsonWithEN_Rdson2",	"DefaultTimesetIn", DPIN_TS_NORMAL,		DPIN_NF,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "HB",	"RdsonWithEN_Rdson2",	"DefaultTimesetIn", DPIN_TS_NORMAL,		DPIN_NF,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "LB",	"RdsonWithEN_Rdson2",	"DefaultTimesetIn", DPIN_TS_NORMAL,		DPIN_NF,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "HC",	"RdsonWithEN_Rdson2",	"DefaultTimesetIn", DPIN_TS_NORMAL,		DPIN_NF,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "LC",	"RdsonWithEN_Rdson2",	"DefaultTimesetIn", DPIN_TS_NORMAL,		DPIN_NF,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "Enable","RdsonWithEN_Rdson2",	"DefaultTimesetIn", DPIN_TS_NORMAL,		DPIN_NF,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpinlevel(   "HA",	"RdsonWithEN_Rdson2",	Vin_hi, Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpinlevel(   "LA",	"RdsonWithEN_Rdson2",	Vin_hi, Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpinlevel(   "HB",	"RdsonWithEN_Rdson2",	Vin_hi, Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpinlevel(   "LB",	"RdsonWithEN_Rdson2",	Vin_hi, Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpinlevel(   "HC",	"RdsonWithEN_Rdson2",	Vin_hi, Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpinlevel(   "LC",	"RdsonWithEN_Rdson2",	Vin_hi, Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpinlevel(   "Enable","RdsonWithEN_Rdson2",	Vin_hi, Vin_lo, Vout_hi, Vout_lo, MS_ALL );

	//-----------------
	// CS Transients
	dpintimeset( "CSin", "Diff recovery",	"DefaultTimesetIn", DPIN_TS_PCNT, DPIN_NF, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpinlevel("CSin", "Diff recovery"	, 1.25, 0.0, DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL );	// Set the digital drive levels

	dpintimeset( "CSin", "Diff rise",	"DefaultTimesetIn", DPIN_TS_PCNT, DPIN_NF, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpinlevel("CSin", "Diff rise"	, 0.3, 0.0, DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL );	// Set the digital drive levels

	dpintimeset( "CSin", "Diff fall",	"DefaultTimesetIn", DPIN_TS_PCNT, DPIN_NF, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpinlevel("CSin", "Diff fall"	, 0.3, 0.0, DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL );	// Set the digital drive levels

	dpintimeset( "CSin", "CM recovery",	"DefaultTimesetIn", DPIN_TS_PCNT, DPIN_NF, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpinlevel("CSin", "CM recovery"	, 0.25, -1, DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL );	// Set the digital drive levels

	dpintimeset( "CSin", "Slew rise",	"DefaultTimesetIn", DPIN_TS_PCNT, DPIN_NF, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpinlevel("CSin", "Slew rise"	, 0.875, 0.0, DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL );	// Set the digital drive levels

	dpintimeset( "CSin", "Slew fall",	"DefaultTimesetIn", DPIN_TS_PCNT, DPIN_NF, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpinlevel("CSin", "Slew fall"	, 0.875, 0.0, DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL );	// Set the digital drive levels

	//-----------------
	// "Wake_Shutdown_Timing"
	dpintimeset( "STRn",	"Wake_Shutdown_Timing_49106",	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "SCK",		"Wake_Shutdown_Timing_49106",	"DefaultTimesetIn", DPIN_TS_NORMAL,	DPIN_RO, 15,					65,					DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "SDI",		"Wake_Shutdown_Timing_49106",	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "Enable",	"Wake_Shutdown_Timing_49106",	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "CSin",	"Wake_Shutdown_Timing_49106",	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "SDO",		"Wake_Shutdown_Timing_49106",	"DefaultTimesetOut", DPIN_TS_NORMAL,	DPIN_NR, 75,				 DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "DIAG",	"Wake_Shutdown_Timing_49106",	"DefaultTimesetOut", DPIN_TS_NORMAL,	DPIN_NR, 75,				 DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );

	dpinlevel(	 "STRn",	"Wake_Shutdown_Timing_49106",	Vin_hi,  Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpinlevel(	 "SCK",		"Wake_Shutdown_Timing_49106",	Vin_hi,  Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpinlevel(   "SDI",		"Wake_Shutdown_Timing_49106",	Vin_hi, Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpinlevel(   "Enable",	"Wake_Shutdown_Timing_49106",	Vin_hi, Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpinlevel(   "CSin",	"Wake_Shutdown_Timing_49106",	Vin_hi, Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpinlevel(   "SDO",		"Wake_Shutdown_Timing_49106",	Vin_hi,  Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpinlevel(   "DIAG",	"Wake_Shutdown_Timing_49106",	Vin_hi,  Vin_lo, 2.0, 1.0, MS_ALL );

	dpintimeset( "STRn",	"Wake_Shutdown_Timing_49107",	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "SCK",		"Wake_Shutdown_Timing_49107",	"DefaultTimesetIn", DPIN_TS_NORMAL,	DPIN_RO, 15,					65,					DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "SDI",		"Wake_Shutdown_Timing_49107",	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "Enable",	"Wake_Shutdown_Timing_49107",	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "CSin",	"Wake_Shutdown_Timing_49107",	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "SDO",		"Wake_Shutdown_Timing_49107",	"DefaultTimesetOut", DPIN_TS_NORMAL,	DPIN_NR, 75,				 DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "DIAG",	"Wake_Shutdown_Timing_49107",	"DefaultTimesetOut", DPIN_TS_NORMAL,	DPIN_NR, 75,				 DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );

	dpinlevel(	 "STRn",	"Wake_Shutdown_Timing_49107",	Vin_hi,  Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpinlevel(	 "SCK",		"Wake_Shutdown_Timing_49107",	Vin_hi,  Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpinlevel(   "SDI",		"Wake_Shutdown_Timing_49107",	Vin_hi, Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpinlevel(   "Enable",	"Wake_Shutdown_Timing_49107",	Vin_hi, Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpinlevel(   "CSin",	"Wake_Shutdown_Timing_49107",	Vin_hi, Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpinlevel(   "SDO",		"Wake_Shutdown_Timing_49107",	Vin_hi,  Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpinlevel(   "DIAG",	"Wake_Shutdown_Timing_49107",	Vin_hi,  Vin_lo, 2.0, 1.0, MS_ALL );

	dpintimeset( "STRn",	"VPT_levels",	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "SCK",		"VPT_levels",	"DefaultTimesetIn", DPIN_TS_NORMAL,	DPIN_RO, 15,					65,					DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "SDI",		"VPT_levels",	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );

	dpinlevel(	 "STRn",	"VPT_levels",	Vin_hi,  Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpinlevel(	 "SCK",		"VPT_levels",	Vin_hi,  Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpinlevel(   "SDI",		"VPT_levels",	Vin_hi, Vin_lo, Vout_hi, Vout_lo, MS_ALL );	

	
	dpinlevel(   "Enable",	"WakeupTime",	Vin_hi, Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpinlevel(   "CSin",	"WakeupTime",	Vin_hi, Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpintimeset( "Enable",	"WakeupTime",	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "CSin",	"WakeupTime",	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );

// SPI Timing - Functional Pattern to check SPI minimum timing  parameters
	const double	Tsckh = 50,
					Tsckl = 50,
					clkFall = 0,
					Tsdis = 15,
					Tsdih = 10,
					Tsdov = 40,
					Tstlg = 30,
					bufferDelay = 20,
					vectorOffset = 30,
					vectorOffset2 = 60;

	dpintimeset( "STRn", "SPI_Timing", "TS_IN_1", DPIN_TS_NORMAL, DPIN_NR, clkFall, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "STRn", "SPI_Timing", "TS_IN_2", DPIN_TS_NORMAL, DPIN_NR, clkFall+vectorOffset+Tstlg-Tsckh, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "STRn", "SPI_Timing", "TS_IN_3", DPIN_TS_NORMAL, DPIN_NR, clkFall+vectorOffset2, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "SCK", "SPI_Timing", "TS_IN_1", DPIN_TS_NORMAL, DPIN_RO, clkFall, clkFall+Tsckl, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "SCK", "SPI_Timing", "TS_IN_2", DPIN_TS_NORMAL, DPIN_RO, clkFall+vectorOffset, clkFall+Tsckl+vectorOffset, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "SCK", "SPI_Timing", "TS_IN_3", DPIN_TS_NORMAL, DPIN_RO, clkFall+vectorOffset2, clkFall+Tsckl+vectorOffset2, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "SDI", "SPI_Timing", "TS_IN_1", DPIN_TS_NORMAL, DPIN_CS, clkFall+Tsckl-Tsdis, clkFall+Tsckl+Tsdih, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "SDI", "SPI_Timing", "TS_IN_2", DPIN_TS_NORMAL, DPIN_CS, clkFall+Tsckl-Tsdis+vectorOffset, clkFall+Tsckl+Tsdih+vectorOffset, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "SDI", "SPI_Timing", "TS_IN_3", DPIN_TS_NORMAL, DPIN_CS, clkFall+Tsckl-Tsdis+vectorOffset2, clkFall+Tsckl+Tsdih+vectorOffset2, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
//	dpintimeset( "SDO", "SPI_Timing", "TS_OUT_1", DPIN_TS_NORMAL, DPIN_NR, clkFall+Tsdov+(temperature==HOT ? 4 : 0)+(gUsingTDR ? 0 : bufferDelay), DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
//	dpintimeset( "SDO", "SPI_Timing", "TS_OUT_2", DPIN_TS_NORMAL, DPIN_NR, clkFall+Tsdov+(temperature==HOT ? 4 : 0)+(gUsingTDR ? 0 : bufferDelay)+vectorOffset2, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "SDO", "SPI_Timing", "TS_OUT_1", DPIN_TS_NORMAL, DPIN_NR, clkFall+Tsdov+(temperature==HOT ? 15 : 0)+(gUsingTDR ? 0 : bufferDelay), DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "SDO", "SPI_Timing", "TS_OUT_2", DPIN_TS_NORMAL, DPIN_NR, clkFall+Tsdov+(temperature==HOT ? 15 : 0)+(gUsingTDR ? 0 : bufferDelay)+vectorOffset2, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
/*
	// SPI Timing - Functional Pattern to check SPI minimum timing  parammeters
	dpintimeset( "STRn", "SPI_Timing", "TS_IN_1", DPIN_TS_NORMAL, DPIN_NR, 4, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "SCK", "SPI_Timing", "TS_IN_1", DPIN_TS_NORMAL, DPIN_RO, 24, 74, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "SCK", "SPI_Timing", "TS_IN_2", DPIN_TS_NORMAL, DPIN_RO, 4, 54, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "SDI", "SPI_Timing", "TS_IN_1", DPIN_TS_NORMAL, DPIN_CS, 59, 84, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "SDI", "SPI_Timing", "TS_IN_2", DPIN_TS_NORMAL, DPIN_CS, 69, 94, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	if( temperature==HOT )
	{
		dpintimeset( "SDO", "SPI_Timing", "TS_OUT_1", DPIN_TS_NORMAL, DPIN_NR, 104, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
		dpintimeset( "SDO", "SPI_Timing", "TS_OUT_2", DPIN_TS_NORMAL, DPIN_NR, 76, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	}
	else
	{
		dpintimeset( "SDO", "SPI_Timing", "TS_OUT_1", DPIN_TS_NORMAL, DPIN_NR, 91, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
		dpintimeset( "SDO", "SPI_Timing", "TS_OUT_2", DPIN_TS_NORMAL, DPIN_NR, 71, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	}
*/
	dpinlevel ( "STRn", "SPI_Timing", DIG_HI, DIG_LO, DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL);
	dpinlevel ( "SCK", "SPI_Timing", DIG_HI, DIG_LO, DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL);
	dpinlevel ( "SDI", "SPI_Timing", DIG_HI, DIG_LO, DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL);
	dpinlevel ( "SDO", "SPI_Timing", DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, 2.31, 0.99, MS_ALL);  //was 2.54 and 1.09

	dpintimeset( "STRn", "SPI_Timing_H_I", "TS_IN_1", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL);
	dpintimeset( "SCK", "SPI_Timing_H_I", "TS_IN_1", DPIN_TS_NORMAL, DPIN_RO, 20, 70, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL);
	dpintimeset( "SCK", "SPI_Timing_H_I", "TS_IN_2", DPIN_TS_NORMAL, DPIN_RO, 30, 80, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL);
	dpintimeset( "SDI", "SPI_Timing_H_I", "TS_IN_1", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL);
	dpintimeset( "SDI", "SPI_Timing_H_I", "TS_IN_2", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL);
	dpintimeset( "SDO", "SPI_Timing_H_I", "TS_OUT_1", DPIN_TS_NORMAL, DPIN_NR, 87, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL);
	dpintimeset( "SDO", "SPI_Timing_H_I", "TS_OUT_2", DPIN_TS_NORMAL, DPIN_NR, 67, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL);

	dpinlevel ( "STRn", "SPI_Timing_H_I", DIG_HI, DIG_LO, DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL);
	dpinlevel ( "SCK", "SPI_Timing_H_I", DIG_HI, DIG_LO, DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL);
	dpinlevel ( "SDI", "SPI_Timing_H_I", DIG_HI, DIG_LO, DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL);
	dpinlevel ( "SDO", "SPI_Timing_H_I", DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, 5.0*0.7, 0.99, MS_ALL);  //was 2.54 and 1.09

	dpintimeset( "STRn", "SPI_Timing_H_I_2", "TS_IN_1", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL);
	dpintimeset( "SCK", "SPI_Timing_H_I_2", "TS_IN_1", DPIN_TS_NORMAL, DPIN_RO, 20, 70, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "SCK", "SPI_Timing_H_I_2", "TS_IN_2", DPIN_TS_NORMAL, DPIN_RO, 30, 80, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "SDI", "SPI_Timing_H_I_2", "TS_IN_1", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL);
	dpintimeset( "SDI", "SPI_Timing_H_I_2", "TS_IN_2", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL);
	dpintimeset( "SDO", "SPI_Timing_H_I_2", "TS_OUT_1", DPIN_TS_NORMAL, DPIN_NR, 87, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL);
	dpintimeset( "SDO", "SPI_Timing_H_I_2", "TS_OUT_2", DPIN_TS_NORMAL, DPIN_NR, 67, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL);

	dpinlevel ( "STRn", "SPI_Timing_H_I_2", DIG_HI, DIG_LO, DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL);
	dpinlevel ( "SCK", "SPI_Timing_H_I_2", DIG_HI, DIG_LO, DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL);
	dpinlevel ( "SDI", "SPI_Timing_H_I_2", DIG_HI, DIG_LO, DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL);
	dpinlevel ( "SDO", "SPI_Timing_H_I_2", DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, 5.0*0.7, 0.99, MS_ALL);  //was 2.54 and 1.09

	dpintimeset( "STRn", "SPI_Timing_G_Rising", "TS_IN_1", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL);
	dpintimeset( "SCK", "SPI_Timing_G_Rising", "TS_IN_1", DPIN_TS_NORMAL, DPIN_RO, 20, 70, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "SCK", "SPI_Timing_G_Rising", "TS_IN_2", DPIN_TS_NORMAL, DPIN_RO, 30, 80, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "SDI", "SPI_Timing_G_Rising", "TS_IN_1", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL);
	dpintimeset( "SDI", "SPI_Timing_G_Rising", "TS_IN_2", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL);
	dpintimeset( "SDO", "SPI_Timing_G_Rising", "TS_OUT_1", DPIN_TS_NORMAL, DPIN_NR, 87, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL);
	dpintimeset( "SDO", "SPI_Timing_G_Rising", "TS_OUT_2", DPIN_TS_NORMAL, DPIN_NR, 67, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL);

	dpinlevel ( "STRn", "SPI_Timing_G_Rising", DIG_HI, DIG_LO, DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL);
	dpinlevel ( "SCK", "SPI_Timing_G_Rising", DIG_HI, DIG_LO, DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL);
	dpinlevel ( "SDI", "SPI_Timing_G_Rising", DIG_HI, DIG_LO, DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL);
	dpinlevel ( "SDO", "SPI_Timing_G_Rising", DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, 5.0*0.7, 0.99, MS_ALL);  //was 2.54 and 1.09

	dpintimeset( "STRn", "SPI_Timing_G_Falling", "TS_IN_1", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL);
	dpintimeset( "SCK", "SPI_Timing_G_Falling", "TS_IN_1", DPIN_TS_NORMAL, DPIN_RO, 20, 70, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "SCK", "SPI_Timing_G_Falling", "TS_IN_2", DPIN_TS_NORMAL, DPIN_RO, 30, 80, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "SDI", "SPI_Timing_G_Falling", "TS_IN_1", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL);
	dpintimeset( "SDI", "SPI_Timing_G_Falling", "TS_IN_2", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL);
	dpintimeset( "SDO", "SPI_Timing_G_Falling", "TS_OUT_1", DPIN_TS_NORMAL, DPIN_NR, 87, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL);
	dpintimeset( "SDO", "SPI_Timing_G_Falling", "TS_OUT_2", DPIN_TS_NORMAL, DPIN_NR, 67, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL);

	dpinlevel ( "STRn", "SPI_Timing_G_Falling", DIG_HI, DIG_LO, DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL);
	dpinlevel ( "SCK", "SPI_Timing_G_Falling", DIG_HI, DIG_LO, DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL);
	dpinlevel ( "SDI", "SPI_Timing_G_Falling", DIG_HI, DIG_LO, DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL);
	dpinlevel ( "SDO", "SPI_Timing_G_Falling", DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, 5.0*0.7, 0.99, MS_ALL);  //was 2.54 and 1.09

	// Open Load Timeout
	dpintimeset( "HA",	"OpenLoadTimeout",	"DefaultTimesetIn", DPIN_TS_NORMAL,		DPIN_NF,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "LA",	"OpenLoadTimeout",	"DefaultTimesetIn", DPIN_TS_NORMAL,		DPIN_NF,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "HB",	"OpenLoadTimeout",	"DefaultTimesetIn", DPIN_TS_NORMAL,		DPIN_NF,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "LB",	"OpenLoadTimeout",	"DefaultTimesetIn", DPIN_TS_NORMAL,		DPIN_NF,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "HC",	"OpenLoadTimeout",	"DefaultTimesetIn", DPIN_TS_NORMAL,		DPIN_NF,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "LC",	"OpenLoadTimeout",	"DefaultTimesetIn", DPIN_TS_NORMAL,		DPIN_NF,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpinlevel(   "HA",	"OpenLoadTimeout",	Vin_hi, Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpinlevel(   "LA",	"OpenLoadTimeout",	Vin_hi, Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpinlevel(   "HB",	"OpenLoadTimeout",	Vin_hi, Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpinlevel(   "LB",	"OpenLoadTimeout",	Vin_hi, Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpinlevel(   "HC",	"OpenLoadTimeout",	Vin_hi, Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpinlevel(   "LC",	"OpenLoadTimeout",	Vin_hi, Vin_lo, Vout_hi, Vout_lo, MS_ALL );	

	dpintimeset( "STRn",	"OpenLoadTimeout", "DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "SCK",		"OpenLoadTimeout", "DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_RO, 15,					65,					DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "SDI",		"OpenLoadTimeout", "DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "SDO",		"OpenLoadTimeout", "DefaultTimesetOut", DPIN_TS_NORMAL,	DPIN_NR, 75,				 DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpinlevel(   "STRn",	"OpenLoadTimeout", Vin_hi, Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpinlevel(   "SCK",		"OpenLoadTimeout", Vin_hi, Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpinlevel(   "SDI",		"OpenLoadTimeout", Vin_hi, Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpinlevel(   "SDO",		"OpenLoadTimeout", Vin_hi,  Vin_lo, Vout_hi, Vout_lo, MS_ALL );


	if( !noScan )
	{
		/////////////////////////////////////////////////////////
		// Integrity 1
		// 5MHz Clock
		/////////////////////////////////////////////////////////

		/*** Timesets declaration for label 'Sheet_MAIN_TEST' pin 'SCK' ***/
		// This timeset generated using following waveforms:
		//     WFT: 'test_cycle', WFC: '0'; WFT: 'test_cycle', WFC: 'P'
		dpintimeset ("SCK", "SCAN_INTEGRITY_1MHZ", "tsIn1", DPIN_TS_PCNT, DPIN_RZ, 10,14,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);
		// This timeset generated using following waveforms:
		//     WFT: 'scan_cycle_TM_1', WFC: 'P'
		dpintimeset ("SCK", "SCAN_INTEGRITY_1MHZ", "tsIn0", DPIN_TS_PCNT, DPIN_RZ, 50,70,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);

		/*** Timesets declaration for label 'Sheet_MAIN_TEST' pin 'SDI' ***/
		// This timeset generated using following waveforms:
		//     WFT: 'scan_cycle_TM_1', WFC: '0'; WFT: 'scan_cycle_TM_1', WFC: '1'; WFT: 'scan_cycle_TM_1', WFC: 'Z'
		dpintimeset ("SDI", "SCAN_INTEGRITY_1MHZ", "tsIn1", DPIN_TS_PCNT, DPIN_NR, 0,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);
		// This timeset generated using following waveforms:
		//     WFT: 'test_cycle', WFC: '0'; WFT: 'test_cycle', WFC: '1'
		dpintimeset ("SDI", "SCAN_INTEGRITY_1MHZ", "tsIn0", DPIN_TS_PCNT, DPIN_NR, 0,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);

		/*** Timesets declaration for label 'Sheet_MAIN_TEST' pin 'STRn' ***/
		// This timeset generated using following waveforms:
		//     WFT: 'test_cycle', WFC: '1'
		dpintimeset ("STRn", "SCAN_INTEGRITY_1MHZ", "tsIn1", DPIN_TS_PCNT, DPIN_NR, 0,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);
		// This timeset generated using following waveforms:
		//     WFT: 'scan_cycle_TM_1', WFC: '1'
		dpintimeset ("STRn", "SCAN_INTEGRITY_1MHZ", "tsIn0", DPIN_TS_PCNT, DPIN_NR, 0,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);

		/*** Timesets declaration for label 'Sheet_MAIN_TEST' pin 'SDO' ***/
		// This timeset generated using following waveforms:
		//     WFT: 'scan_cycle_TM_1', WFC: 'H'; WFT: 'scan_cycle_TM_1', WFC: 'L'; WFT: 'scan_cycle_TM_1', WFC: 'X'
		dpintimeset ("SDO", "SCAN_INTEGRITY_1MHZ", "tsOut1", DPIN_TS_PCNT, DPIN_NR, 30,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);
		// This timeset generated using following waveforms:
		//     WFT: 'test_cycle', WFC: 'H'; WFT: 'test_cycle', WFC: 'L'; WFT: 'test_cycle', WFC: 'X'
		dpintimeset ("SDO", "SCAN_INTEGRITY_1MHZ", "tsOut0", DPIN_TS_PCNT, DPIN_NR, 6,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);


		/////////////////////////////////////////////////////////
		// Integrity 2
		// 5MHz Clock
		/////////////////////////////////////////////////////////

		/*** Timesets declaration for label 'Sheet_MAIN_TEST' pin 'SCK' ***/
		// This timeset generated using following waveforms:
		//     WFT: 'scan_cycle_TM_2', WFC: 'P'; WFT: 'test_cycle', WFC: '0'; WFT: 'test_cycle', WFC: 'P'
		dpintimeset ("SCK", "SCAN_INTEGRITY_20MHZ", "tsIn0", DPIN_TS_PCNT, DPIN_RZ, 50,70,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);

		/*** Timesets declaration for label 'Sheet_MAIN_TEST' pin 'SDI' ***/
		// This timeset generated using following waveforms:
		//     WFT: 'scan_cycle_TM_2', WFC: '0'; WFT: 'scan_cycle_TM_2', WFC: '1'; WFT: 'scan_cycle_TM_2', WFC: 'Z'; WFT: 'test_cycle', WFC: '0'; WFT: 'test_cycle', WFC: '1'
		dpintimeset ("SDI", "SCAN_INTEGRITY_20MHZ", "tsIn0", DPIN_TS_PCNT, DPIN_NR, 0,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);

		/*** Timesets declaration for label 'Sheet_MAIN_TEST' pin 'STRn' ***/
		// This timeset generated using following waveforms:
		//     WFT: 'scan_cycle_TM_2', WFC: '1'; WFT: 'test_cycle', WFC: '1'
		dpintimeset ("STRn", "SCAN_INTEGRITY_20MHZ", "tsIn0", DPIN_TS_PCNT, DPIN_NR, 0,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);

		/*** Timesets declaration for label 'Sheet_MAIN_TEST' pin 'SDO' ***/
		// This timeset generated using following waveforms:
		//     WFT: 'scan_cycle_TM_2', WFC: 'H'; WFT: 'scan_cycle_TM_2', WFC: 'L'; WFT: 'scan_cycle_TM_2', WFC: 'X'; WFT: 'test_cycle', WFC: 'H'; WFT: 'test_cycle', WFC: 'L'; WFT: 'test_cycle', WFC: 'X'
		dpintimeset ("SDO", "SCAN_INTEGRITY_20MHZ", "tsOut0", DPIN_TS_PCNT, DPIN_NR, 30,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);


		/////////////////////////////////////////////////////////
		// Dynamic 1
		// 5MHz Clock
		/////////////////////////////////////////////////////////
		/*** Timesets declaration for label 'Sheet_MAIN_TEST' pin 'SCK' ***/
		// This timeset generated using following waveforms:
		//     WFT: 'test_cycle', WFC: '0'; WFT: 'test_cycle', WFC: 'P'
		dpintimeset ("SCK", "SCAN_DYNAMIC_1MHZ", "tsIn1", DPIN_TS_PCNT, DPIN_RZ, 10,14,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);
		// This timeset generated using following waveforms:
		//     WFT: 'scan_cycle_TM_1', WFC: 'P'
		dpintimeset ("SCK", "SCAN_DYNAMIC_1MHZ", "tsIn0", DPIN_TS_PCNT, DPIN_RZ, 50,70,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);

		/*** Timesets declaration for label 'Sheet_MAIN_TEST' pin 'SDI' ***/
		// This timeset generated using following waveforms:
		//     WFT: 'scan_cycle_TM_1', WFC: '0'; WFT: 'scan_cycle_TM_1', WFC: '1'; WFT: 'scan_cycle_TM_1', WFC: 'Z'; WFT: 'scan_cycle_TM_1', WFC: 'Z'
		dpintimeset ("SDI", "SCAN_DYNAMIC_1MHZ", "tsIn1", DPIN_TS_PCNT, DPIN_NR, 0,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);
		// This timeset generated using following waveforms:
		//     WFT: 'test_cycle', WFC: '0'; WFT: 'test_cycle', WFC: '1'
		dpintimeset ("SDI", "SCAN_DYNAMIC_1MHZ", "tsIn0", DPIN_TS_PCNT, DPIN_NR, 0,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);

		/*** Timesets declaration for label 'Sheet_MAIN_TEST' pin 'STRn' ***/
		// This timeset generated using following waveforms:
		//     WFT: 'scan_cycle_TM_1', WFC: '1'
		dpintimeset ("STRn", "SCAN_DYNAMIC_1MHZ", "tsIn1", DPIN_TS_PCNT, DPIN_NR, 0,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);
		// This timeset generated using following waveforms:
		//     WFT: 'test_cycle', WFC: '0'; WFT: 'test_cycle', WFC: '1'
		dpintimeset ("STRn", "SCAN_DYNAMIC_1MHZ", "tsIn0", DPIN_TS_PCNT, DPIN_NR, 0,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);

		/*** Timesets declaration for label 'Sheet_MAIN_TEST' pin 'SDO' ***/
		// This timeset generated using following waveforms:
		//     WFT: 'test_cycle', WFC: 'X'
		dpintimeset ("SDO", "SCAN_DYNAMIC_1MHZ", "tsOut1", DPIN_TS_PCNT, DPIN_NR, 0,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);
		// This timeset generated using following waveforms:
		//     WFT: 'scan_cycle_TM_1', WFC: 'H'; WFT: 'scan_cycle_TM_1', WFC: 'L'; WFT: 'scan_cycle_TM_1', WFC: 'X'
		dpintimeset ("SDO", "SCAN_DYNAMIC_1MHZ", "tsOut0", DPIN_TS_PCNT, DPIN_NR, 30,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);

		/////////////////////////////////////////////////////////
		// Dynamic 2
		// 5MHz Clock
		/////////////////////////////////////////////////////////
		/*** Timesets declaration for label 'Sheet_MAIN_TEST' pin 'SCK' ***/
		// This timeset generated using following waveforms:
		//     WFT: 'scan_cycle_TM_2', WFC: 'P'; WFT: 'test_cycle', WFC: '0'; WFT: 'test_cycle', WFC: 'P'
		dpintimeset ("SCK", "SCAN_DYNAMIC_20MHZ", "tsIn0", DPIN_TS_PCNT, DPIN_RZ, 50,70,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);

		/*** Timesets declaration for label 'Sheet_MAIN_TEST' pin 'SDI' ***/
		// This timeset generated using following waveforms:
		//     WFT: 'scan_cycle_TM_2', WFC: '0'; WFT: 'scan_cycle_TM_2', WFC: '1'; WFT: 'scan_cycle_TM_2', WFC: 'Z'; WFT: 'scan_cycle_TM_2', WFC: 'Z'; WFT: 'test_cycle', WFC: '0'; WFT: 'test_cycle', WFC: '1'
		dpintimeset ("SDI", "SCAN_DYNAMIC_20MHZ", "tsIn0", DPIN_TS_PCNT, DPIN_NR, 0,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);

		/*** Timesets declaration for label 'Sheet_MAIN_TEST' pin 'STRn' ***/
		// This timeset generated using following waveforms:
		//     WFT: 'scan_cycle_TM_2', WFC: '1'; WFT: 'test_cycle', WFC: '0'; WFT: 'test_cycle', WFC: '1'
		dpintimeset ("STRn", "SCAN_DYNAMIC_20MHZ", "tsIn0", DPIN_TS_PCNT, DPIN_NR, 0,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);

		/*** Timesets declaration for label 'Sheet_MAIN_TEST' pin 'SDO' ***/
		// This timeset generated using following waveforms:
		//     WFT: 'scan_cycle_TM_2', WFC: 'H'; WFT: 'scan_cycle_TM_2', WFC: 'L'; WFT: 'scan_cycle_TM_2', WFC: 'X'; WFT: 'test_cycle', WFC: 'X'
		dpintimeset ("SDO", "SCAN_DYNAMIC_20MHZ", "tsOut0", DPIN_TS_PCNT, DPIN_NR, 30,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);

		/////////////////////////////////////////////////////////
		// Static
		// 5MHz Clock
		/////////////////////////////////////////////////////////

		/*** Timesets declaration for label 'Sheet_MAIN_TEST' pin 'SCK' ***/
		// This timeset generated using following waveforms:
		//     WFT: 'test_cycle', WFC: '0'; WFT: 'test_cycle', WFC: 'P'
		dpintimeset ("SCK", "SCAN_STATIC_1MHZ", "tsIn1", DPIN_TS_PCNT, DPIN_RZ, 10,14,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);
		// This timeset generated using following waveforms:
		//     WFT: 'scan_cycle_TM_1', WFC: 'P'
		dpintimeset ("SCK", "SCAN_STATIC_1MHZ", "tsIn0", DPIN_TS_PCNT, DPIN_RZ, 50,70,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);

		/*** Timesets declaration for label 'Sheet_MAIN_TEST' pin 'SDI' ***/
		// This timeset generated using following waveforms:
		//     WFT: 'scan_cycle_TM_1', WFC: '0'; WFT: 'scan_cycle_TM_1', WFC: '1'; WFT: 'scan_cycle_TM_1', WFC: 'Z'; WFT: 'scan_cycle_TM_1', WFC: 'Z'
		dpintimeset ("SDI", "SCAN_STATIC_1MHZ", "tsIn1", DPIN_TS_PCNT, DPIN_NR, 0,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);
		// This timeset generated using following waveforms:
		//     WFT: 'test_cycle', WFC: '0'; WFT: 'test_cycle', WFC: '1'
		dpintimeset ("SDI", "SCAN_STATIC_1MHZ", "tsIn0", DPIN_TS_PCNT, DPIN_NR, 0,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);

		/*** Timesets declaration for label 'Sheet_MAIN_TEST' pin 'STRn' ***/
		// This timeset generated using following waveforms:
		//     WFT: 'scan_cycle_TM_1', WFC: '1'
		dpintimeset ("STRn", "SCAN_STATIC_1MHZ", "tsIn1", DPIN_TS_PCNT, DPIN_NR, 0,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);
		// This timeset generated using following waveforms:
		//     WFT: 'test_cycle', WFC: '0'; WFT: 'test_cycle', WFC: '1'
		dpintimeset ("STRn", "SCAN_STATIC_1MHZ", "tsIn0", DPIN_TS_PCNT, DPIN_NR, 0,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);

		/*** Timesets declaration for label 'Sheet_MAIN_TEST' pin 'SDO' ***/
		// This timeset generated using following waveforms:
		//     WFT: 'scan_cycle_TM_1', WFC: 'H'; WFT: 'scan_cycle_TM_1', WFC: 'L'; WFT: 'scan_cycle_TM_1', WFC: 'X'
		dpintimeset ("SDO", "SCAN_STATIC_1MHZ", "tsOut1", DPIN_TS_PCNT, DPIN_NR, 30,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);
		// This timeset generated using following waveforms:
		//     WFT: 'test_cycle', WFC: 'H'; WFT: 'test_cycle', WFC: 'L'; WFT: 'test_cycle', WFC: 'X'
		dpintimeset ("SDO", "SCAN_STATIC_1MHZ", "tsOut0", DPIN_TS_PCNT, DPIN_NR, 6,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);

		/////////////////////////////////////////////////////////
		// IDDq
		// 5MHz Clock
		/////////////////////////////////////////////////////////

		/*** Timesets declaration for label 'Sheet_MAIN_TEST' pin 'SCK' ***/
		// This timeset generated using following waveforms:
		//     WFT: 'scan_cycle_TM_1', WFC: 'P'
		dpintimeset ("SCK", "SCAN_IDDQ_1MHZ", "tsIn1", DPIN_TS_PCNT, DPIN_RZ, 50,70,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);
		// This timeset generated using following waveforms:
		//     WFT: 'test_cycle', WFC: '0'; WFT: 'test_cycle', WFC: '1'
		dpintimeset ("SCK", "SCAN_IDDQ_1MHZ", "tsIn0", DPIN_TS_PCNT, DPIN_RZ/*DPIN_NR*/, 10,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);

		/*** Timesets declaration for label 'Sheet_MAIN_TEST' pin 'SDI' ***/
		// This timeset generated using following waveforms:
		//     WFT: 'scan_cycle_TM_1', WFC: '0'; WFT: 'scan_cycle_TM_1', WFC: '1'; WFT: 'scan_cycle_TM_1', WFC: 'Z'
		dpintimeset ("SDI", "SCAN_IDDQ_1MHZ", "tsIn1", DPIN_TS_PCNT, DPIN_NR, 0,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);
		// This timeset generated using following waveforms:
		//     WFT: 'test_cycle', WFC: '0'; WFT: 'test_cycle', WFC: '1'
		dpintimeset ("SDI", "SCAN_IDDQ_1MHZ", "tsIn0", DPIN_TS_PCNT, DPIN_NR, 0,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);

		/*** Timesets declaration for label 'Sheet_MAIN_TEST' pin 'STRn' ***/
		// This timeset generated using following waveforms:
		//     WFT: 'scan_cycle_TM_1', WFC: '1'
		dpintimeset ("STRn", "SCAN_IDDQ_1MHZ", "tsIn1", DPIN_TS_PCNT, DPIN_NR, 0,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);
		// This timeset generated using following waveforms:
		//     WFT: 'test_cycle', WFC: '0'; WFT: 'test_cycle', WFC: '1'
		dpintimeset ("STRn", "SCAN_IDDQ_1MHZ", "tsIn0", DPIN_TS_PCNT, DPIN_NR, 0,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);

		/*** Timesets declaration for label 'Sheet_MAIN_TEST' pin 'SDO' ***/
		// This timeset generated using following waveforms:
		//     WFT: 'test_cycle', WFC: 'X'
		dpintimeset ("SDO", "SCAN_IDDQ_1MHZ", "tsOut1", DPIN_TS_PCNT, DPIN_NR, 0,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);
		// This timeset generated using following waveforms:
		//     WFT: 'scan_cycle_TM_1', WFC: 'H'; WFT: 'scan_cycle_TM_1', WFC: 'L'; WFT: 'scan_cycle_TM_1', WFC: 'X'
		dpintimeset ("SDO", "SCAN_IDDQ_1MHZ", "tsOut0", DPIN_TS_PCNT, DPIN_NR, 30,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);

		dpintimeset ("LA", "SCAN_IDDQ_1MHZ", "DefaultTimesetIn", DPIN_TS_PCNT, DPIN_NF, DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);

		dpinlevel( "SCK", "SCAN_IDDQ_1MHZ", DIG_HI_5V, DIG_LO, RCV_HI, RCV_LO );
		dpinlevel( "SDI", "SCAN_IDDQ_1MHZ", DIG_HI_5V, DIG_LO, RCV_HI, RCV_LO );
		dpinlevel( "STRn", "SCAN_IDDQ_1MHZ", DIG_HI_5V, DIG_LO, RCV_HI, RCV_LO );
		dpinlevel( "SDO", "SCAN_IDDQ_1MHZ", DIG_HI_5V, DIG_LO, RCV_HI, RCV_LO );
		dpinlevel( "LA", "SCAN_IDDQ_1MHZ", DIG_HI_5V, DIG_LO, RCV_HI, RCV_LO );

		
		/*** Timesets declaration for label 'Sheet_MAIN_TEST' pin 'SCK' ***/
		// This timeset generated using following waveforms:
		//     WFT: 'scan_cycle_TM_1', WFC: 'P'
		dpintimeset ("SCK", "SCAN_IDDQ_1MHZ_PRESHOVE", "tsIn1", DPIN_TS_PCNT, DPIN_RZ, 50,70,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);
		// This timeset generated using following waveforms:
		//     WFT: 'test_cycle', WFC: '0'; WFT: 'test_cycle', WFC: '1'
		dpintimeset ("SCK", "SCAN_IDDQ_1MHZ_PRESHOVE", "tsIn0", DPIN_TS_PCNT, DPIN_RZ/*DPIN_NR*/, 10,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);

		/*** Timesets declaration for label 'Sheet_MAIN_TEST' pin 'SDI' ***/
		// This timeset generated using following waveforms:
		//     WFT: 'scan_cycle_TM_1', WFC: '0'; WFT: 'scan_cycle_TM_1', WFC: '1'; WFT: 'scan_cycle_TM_1', WFC: 'Z'
		dpintimeset ("SDI", "SCAN_IDDQ_1MHZ_PRESHOVE", "tsIn1", DPIN_TS_PCNT, DPIN_NR, 0,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);
		// This timeset generated using following waveforms:
		//     WFT: 'test_cycle', WFC: '0'; WFT: 'test_cycle', WFC: '1'
		dpintimeset ("SDI", "SCAN_IDDQ_1MHZ_PRESHOVE", "tsIn0", DPIN_TS_PCNT, DPIN_NR, 0,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);

		/*** Timesets declaration for label 'Sheet_MAIN_TEST' pin 'STRn' ***/
		// This timeset generated using following waveforms:
		//     WFT: 'scan_cycle_TM_1', WFC: '1'
		dpintimeset ("STRn", "SCAN_IDDQ_1MHZ_PRESHOVE", "tsIn1", DPIN_TS_PCNT, DPIN_NR, 0,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);
		// This timeset generated using following waveforms:
		//     WFT: 'test_cycle', WFC: '0'; WFT: 'test_cycle', WFC: '1'
		dpintimeset ("STRn", "SCAN_IDDQ_1MHZ_PRESHOVE", "tsIn0", DPIN_TS_PCNT, DPIN_NR, 0,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);

		/*** Timesets declaration for label 'Sheet_MAIN_TEST' pin 'SDO' ***/
		// This timeset generated using following waveforms:
		//     WFT: 'test_cycle', WFC: 'X'
		dpintimeset ("SDO", "SCAN_IDDQ_1MHZ_PRESHOVE", "tsOut1", DPIN_TS_PCNT, DPIN_NR, 0,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);
		// This timeset generated using following waveforms:
		//     WFT: 'scan_cycle_TM_1', WFC: 'H'; WFT: 'scan_cycle_TM_1', WFC: 'L'; WFT: 'scan_cycle_TM_1', WFC: 'X'
		dpintimeset ("SDO", "SCAN_IDDQ_1MHZ_PRESHOVE", "tsOut0", DPIN_TS_PCNT, DPIN_NR, 30,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);

		dpintimeset ("LA", "SCAN_IDDQ_1MHZ_PRESHOVE", "DefaultTimesetIn", DPIN_TS_PCNT, DPIN_NF, DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);

		dpinlevel( "SCK", "SCAN_IDDQ_1MHZ_PRESHOVE", DIG_HI_5V, DIG_LO, RCV_HI, RCV_LO );
		dpinlevel( "SDI", "SCAN_IDDQ_1MHZ_PRESHOVE", DIG_HI_5V, DIG_LO, RCV_HI, RCV_LO );
		dpinlevel( "STRn", "SCAN_IDDQ_1MHZ_PRESHOVE", DIG_HI_5V, DIG_LO, RCV_HI, RCV_LO );
		dpinlevel( "SDO", "SCAN_IDDQ_1MHZ_PRESHOVE", DIG_HI_5V, DIG_LO, RCV_HI, RCV_LO );
		dpinlevel( "LA", "SCAN_IDDQ_1MHZ_PRESHOVE", DIG_HI_5V, DIG_LO, RCV_HI, RCV_LO );

			/*** Timesets declaration for label 'Sheet_MAIN_TEST' pin 'SCK' ***/
		// This timeset generated using following waveforms:
		//     WFT: 'scan_cycle_TM_1', WFC: 'P'
		dpintimeset ("SCK", "SCAN_IDDQ_1MHZ_NOREAD", "tsIn1", DPIN_TS_PCNT, DPIN_RZ, 50,70,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);
		// This timeset generated using following waveforms:
		//     WFT: 'test_cycle', WFC: '0'; WFT: 'test_cycle', WFC: '1'
		dpintimeset ("SCK", "SCAN_IDDQ_1MHZ_NOREAD", "tsIn0", DPIN_TS_PCNT, DPIN_RZ/*DPIN_NR*/, 10,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);

		/*** Timesets declaration for label 'Sheet_MAIN_TEST' pin 'SDI' ***/
		// This timeset generated using following waveforms:
		//     WFT: 'scan_cycle_TM_1', WFC: '0'; WFT: 'scan_cycle_TM_1', WFC: '1'; WFT: 'scan_cycle_TM_1', WFC: 'Z'
		dpintimeset ("SDI", "SCAN_IDDQ_1MHZ_NOREAD", "tsIn1", DPIN_TS_PCNT, DPIN_NR, 0,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);
		// This timeset generated using following waveforms:
		//     WFT: 'test_cycle', WFC: '0'; WFT: 'test_cycle', WFC: '1'
		dpintimeset ("SDI", "SCAN_IDDQ_1MHZ_NOREAD", "tsIn0", DPIN_TS_PCNT, DPIN_NR, 0,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);

		/*** Timesets declaration for label 'Sheet_MAIN_TEST' pin 'STRn' ***/
		// This timeset generated using following waveforms:
		//     WFT: 'scan_cycle_TM_1', WFC: '1'
		dpintimeset ("STRn", "SCAN_IDDQ_1MHZ_NOREAD", "tsIn1", DPIN_TS_PCNT, DPIN_NR, 0,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);
		// This timeset generated using following waveforms:
		//     WFT: 'test_cycle', WFC: '0'; WFT: 'test_cycle', WFC: '1'
		dpintimeset ("STRn", "SCAN_IDDQ_1MHZ_NOREAD", "tsIn0", DPIN_TS_PCNT, DPIN_NR, 0,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);

		/*** Timesets declaration for label 'Sheet_MAIN_TEST' pin 'SDO' ***/
		// This timeset generated using following waveforms:
		//     WFT: 'test_cycle', WFC: 'X'
		dpintimeset ("SDO", "SCAN_IDDQ_1MHZ_NOREAD", "tsOut1", DPIN_TS_PCNT, DPIN_NR, 0,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);
		// This timeset generated using following waveforms:
		//     WFT: 'scan_cycle_TM_1', WFC: 'H'; WFT: 'scan_cycle_TM_1', WFC: 'L'; WFT: 'scan_cycle_TM_1', WFC: 'X'
		dpintimeset ("SDO", "SCAN_IDDQ_1MHZ_NOREAD", "tsOut0", DPIN_TS_PCNT, DPIN_NR, 30,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);
		
		dpintimeset ("LA", "SCAN_IDDQ_1MHZ_NOREAD", "DefaultTimesetIn", DPIN_TS_PCNT, DPIN_NF, DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);
	
		dpinlevel( "SCK", "SCAN_IDDQ_1MHZ_NOREAD", DIG_HI_5V, DIG_LO, RCV_HI, RCV_LO );
		dpinlevel( "SDI", "SCAN_IDDQ_1MHZ_NOREAD", DIG_HI_5V, DIG_LO, RCV_HI, RCV_LO );
		dpinlevel( "STRn", "SCAN_IDDQ_1MHZ_NOREAD", DIG_HI_5V, DIG_LO, RCV_HI, RCV_LO );
		dpinlevel( "SDO", "SCAN_IDDQ_1MHZ_NOREAD", DIG_HI_5V, DIG_LO, RCV_HI, RCV_LO );
		dpinlevel( "LA", "SCAN_IDDQ_1MHZ_NOREAD", DIG_HI, DIG_LO, RCV_HI, RCV_LO );


	}
}

void SPISpec2DigitalEdge( LPCTSTR strobePin,  LPCTSTR clockPin, LPCTSTR dataInPin, LPCTSTR dataOutPin, LPCTSTR label, LPCTSTR tsName, double tSckh, double tSckl, double tSdih, double tStld, double tStlg, double tSdis, double tSdov, double tSdoe, double tSdod )
{
	const char	*startPrefix	= "pre_",
				*endPrefix		= "post_",
				*inSuffix		= "In",
				*outSuffix		= "Out";

	const double	minPulseWidth = 4.0;	// nanoseconds

	const int	numLabels = 40;

	double	tV,
			strobeFall,
			strobeRise,
			clockFall,
			clockRise,
			dataInLead,
			dataInTrail,
			dataOutStrobeStart,
			dataOutStrobe,
			dataOutStrobeEnd,
			unusedEdgePre,
			unusedEdgePost;

	static char	preTsNameIn[33],
				postTsNameIn[33],
				preTsNameOut[33],
				postTsNameOut[33],
				tsNameIn[33],
				tsNameOut[33];

	char	patternLabel[100];

	const size_t	startPrefixLength	= strlen(startPrefix),
					endPrefixLength		= strlen(endPrefix),
					tsNameLength		= strlen(tsName),
					inSuffixLength		= strlen(inSuffix),
					outSuffixLength		= strlen(outSuffix);

	size_t	suffixLength, labelLength;

	const char	*labelSuffix[] = {	"_1",	"_2",	"_3",	"_4",	"_5",	"_6",	"_7",	"_8",	"_9",	"_10",
									"_11",	"_12",	"_13",	"_14",	"_15",	"_16",	"_17",	"_18",	"_19",	"_20",
									"_21",	"_22",	"_23",	"_24",	"_25",	"_26",	"_27",	"_28",	"_29",	"_30",
									"_31",	"_32",	"_33",	"_34",	"_35",	"_36",	"_37",	"_38",	"_39",	"_40"	};

	int labelNumber;


	memset( preTsNameIn,	0,	33*sizeof(char) );
	memset( postTsNameIn,	0,	33*sizeof(char) );
	memset( preTsNameOut,	0,	33*sizeof(char) );
	memset( postTsNameOut,	0,	33*sizeof(char) );
	memset( tsNameIn,		0,	33*sizeof(char) );
	memset( tsNameOut,		0,	33*sizeof(char) );
	memset( patternLabel,	0,	100*sizeof(char) );

	memcpy( preTsNameIn, startPrefix, startPrefixLength );
	memcpy( preTsNameIn + startPrefixLength, tsName, tsNameLength );
	memcpy( preTsNameIn + startPrefixLength + tsNameLength, inSuffix, inSuffixLength + 1 );

	memcpy( preTsNameOut, startPrefix, startPrefixLength );
	memcpy( preTsNameOut + startPrefixLength, tsName, tsNameLength );
	memcpy( preTsNameOut + startPrefixLength + tsNameLength, outSuffix, outSuffixLength + 1 );

	memcpy( tsNameIn, tsName, tsNameLength );
	memcpy( tsNameIn + tsNameLength, inSuffix, inSuffixLength + 1 );

	memcpy( tsNameOut, tsName, tsNameLength );
	memcpy( tsNameOut + tsNameLength, outSuffix, outSuffixLength + 1 );

	memcpy( postTsNameIn, endPrefix, endPrefixLength );
	memcpy( postTsNameIn + endPrefixLength, tsName, tsNameLength );
	memcpy( postTsNameIn + endPrefixLength + tsNameLength, inSuffix, inSuffixLength + 1 );

	memcpy( postTsNameOut, endPrefix, endPrefixLength );
	memcpy( postTsNameOut + endPrefixLength, tsName, tsNameLength );
	memcpy( postTsNameOut + endPrefixLength + tsNameLength, outSuffix, outSuffixLength + 1 );

	
	tV = tSckh + tSckl;
	clockFall = tSckh - tSdis;
	clockRise = clockFall + tSckl;
	strobeFall = tV + clockFall - tStld;
	strobeRise = tStlg - tSdih;
	dataInLead = clockRise - tSdis;
	dataInTrail = clockRise + tSdih;
	dataOutStrobeStart = tV + clockFall - tStld + tSdoe;
	dataOutStrobe = clockFall + tSdov;
	dataOutStrobeEnd = tStlg - tSdih + tSdod;
	unusedEdgePre = strobeFall - minPulseWidth;
	unusedEdgePost = strobeRise + minPulseWidth;

	labelLength = strlen(label);

	for( labelNumber = 0; labelNumber < numLabels; labelNumber++)
	{
		suffixLength = strlen(labelSuffix[labelNumber]);
		memcpy( patternLabel, label, labelLength );
		memcpy( patternLabel + labelLength, labelSuffix[labelNumber], suffixLength + 1 );
		
		dpintimeset( strobePin,	patternLabel, preTsNameIn,		DPIN_TS_NORMAL,	DPIN_CPS,	unusedEdgePre,				strobeFall,			DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
		dpintimeset( clockPin,	patternLabel, preTsNameIn,		DPIN_TS_NORMAL,	DPIN_RO,	clockFall,		clockRise,			DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
		dpintimeset( dataInPin,	patternLabel, preTsNameIn,		DPIN_TS_NORMAL,	DPIN_CS,	dataInLead,		dataInTrail,		DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
		dpintimeset( dataOutPin,patternLabel, preTsNameOut,	DPIN_TS_NORMAL,	DPIN_NR,	dataOutStrobe,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );

		dpintimeset( strobePin,	patternLabel, tsNameIn,		DPIN_TS_NORMAL,	DPIN_CPS,	0,				tV,					DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
		dpintimeset( clockPin,	patternLabel, tsNameIn,		DPIN_TS_NORMAL,	DPIN_RO,	clockFall,		clockRise,			DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
		dpintimeset( dataInPin,	patternLabel, tsNameIn,		DPIN_TS_NORMAL,	DPIN_CS,	dataInLead,		dataInTrail,		DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
		dpintimeset( dataOutPin,patternLabel, tsNameOut,		DPIN_TS_NORMAL,	DPIN_NR,	dataOutStrobe,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );

		dpintimeset( strobePin,	patternLabel, postTsNameIn,	DPIN_TS_NORMAL,	DPIN_CPS,	strobeRise,		unusedEdgePost,					DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
		dpintimeset( clockPin,	patternLabel, postTsNameIn,	DPIN_TS_NORMAL,	DPIN_RO,	clockFall,		clockRise,			DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
		dpintimeset( dataInPin,	patternLabel, postTsNameIn,	DPIN_TS_NORMAL,	DPIN_CS,	dataInLead,		dataInTrail,		DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
		dpintimeset( dataOutPin,patternLabel, postTsNameOut,	DPIN_TS_NORMAL,	DPIN_NR,	dataOutStrobe,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	}
}

void setSPITiming( LPCTSTR strobePin, LPCTSTR clockPin, LPCTSTR dataInPin, LPCTSTR dataOutPin, LPCTSTR label, LPCTSTR tsName, LPCTSTR tSckhName, LPCTSTR tScklName, LPCTSTR tSdihName, LPCTSTR tStldName, LPCTSTR tStlgName, LPCTSTR tSdisName, LPCTSTR tSdovName,
					LPCTSTR tSdoeName, LPCTSTR tSdodName )
{
	double	tSckh,
			tSckl,
			tSdih,
			tStld,
			tStlg,
			tSdis,
			tSdov,
			tSdoe,
			tSdod;


	tSckh = atof( DScomment( (char *)tSckhName ) );
	tSckl = atof( DScomment( (char *)tScklName ) );
	tSdih = atof( DScomment( (char *)tSdihName ) );
	tStld = atof( DScomment( (char *)tStldName ) );
	tStlg = atof( DScomment( (char *)tStlgName ) );
	tSdis = atof( DScomment( (char *)tSdisName ) );
	tSdov = atof( DScomment( (char *)tSdovName ) );
	tSdoe = atof( DScomment( (char *)tSdoeName ) );
	tSdod = atof( DScomment( (char *)tSdodName ) );

	SPISpec2DigitalEdge( strobePin, clockPin, dataInPin, dataOutPin, label, tsName, tSckh, tSckl, tSdih, tStld, tStlg, tSdis, tSdov, tSdoe, tSdod );
}
void setSPIHalfSpeed()
{
	const static char base[] = "queuedIO_";
	const static int	max_label = 100,
						size_l = 20;
	int dss_divider, i;
	char	label[size_l];

	for( i=1; i<=max_label; i++ )
	{
		sprintf_s( label, size_l, "%s%i", base, i );
		
		dpintimeset( "STRn",	label,	"DefaultTimesetIn",  DPIN_TS_NORMAL,	DPIN_NF, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );\
		dpintimeset( "SCK",		label,	"DefaultTimesetIn",  DPIN_TS_NORMAL,	DPIN_RO, 30,				 130,				 DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
		dpintimeset( "SDI",		label,	"DefaultTimesetIn",  DPIN_TS_NORMAL,	DPIN_NF, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
		dpintimeset( "SDO",		label,	"DefaultTimesetOut", DPIN_TS_NORMAL,	DPIN_NR, 150, DPIN_IGNORE_TIMING, 150,				 DPIN_IGNORE_TIMING, MS_ALL );
	}

	dss_divider = (int)(MASTER_CLOCK_FREQ_50MHZ/(FREQ_5MHZ));
	dpinperiod( dss_divider );
}

void setSPIDefaultSpeed()
{
	const static char base[] = "queuedIO_";
	const static int	max_label = 100,
						size_l = 20;
	int dss_divider, i;
	char	label[size_l];

	for( i=1; i<=max_label; i++ )
	{
		sprintf_s( label, size_l, "%s%i", base, i );

		dpintimeset( "STRn",	label,	"DefaultTimesetIn",  DPIN_TS_NORMAL,	DPIN_NF, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
		dpintimeset( "SCK",		label,	"DefaultTimesetIn",  DPIN_TS_NORMAL,	DPIN_RO, 15,				 65,				 DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
		dpintimeset( "SDI",		label,	"DefaultTimesetIn",  DPIN_TS_NORMAL,	DPIN_NF, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
		dpintimeset( "SDO",		label,	"DefaultTimesetOut",  DPIN_TS_NORMAL,	DPIN_NR, 75, DPIN_IGNORE_TIMING, 75,				 DPIN_IGNORE_TIMING, MS_ALL );
	}

	dss_divider = (int)(MASTER_CLOCK_FREQ_50MHZ/(FREQ_10MHZ));
	dpinperiod( dss_divider );
}
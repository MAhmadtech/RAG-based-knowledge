#include	"includes.h"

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
	mcumode( MCU_CH5, MCU_CLK, 2, MCU_CLKPSQ3, MCU_TRIGNORMAL, 0.0 );

	// ch6 5MHz clock
	mcumode( MCU_CH6, MCU_CLK, int(MASTER_CLOCK_FREQ_50MHZ / FREQ_5MHZ), MCU_CLKA, MCU_TRIGNORMAL, 0.0 );
	// ch7 400KHz clock
	mcumode( MCU_CH7, MCU_CLK, int(MASTER_CLOCK_FREQ_50MHZ / FREQ_400KHZ), MCU_CLKA, MCU_TRIGNORMAL, 0.0 );
	// ch8 10MHz for CS transients
	mcumode( MCU_CH8, MCU_CLK, int(MASTER_CLOCK_FREQ_50MHZ / FREQ_10MHZ), MCU_CLKA, MCU_TRIGNORMAL, 0.0 );
	// Use the MAIN Freq source to clock the Digital
	mcuclksource( MCU_CLKA, MCU_50MHZ );		
	mcuclksource( MCU_CLKB, MCU_MAIN );
}

/*==========================================================================
FUNCTION:		Setup_Dpin()
				
DESCRIPTION		The purpose of this function is to load the vector file
				and setup all the associated timing

CREATED: 		10/31/06, Joe Butland
				
===========================================================================*/
void Setup_Dpin()
{
	int dss_divider;

	double	Vin_hi,
			Vin_lo,										
			Vout_hi,										
			Vout_lo,
			TMin_hi;

	// We can update the drive and receive levels once all the CASs are clearly defines
	Vin_hi = DIG_HI_3;	//Was DIG_HI_1p8 
	Vin_lo = DIG_LO;
	Vout_hi = RCV_HI_1p8;
	Vout_lo = RCV_LO_1p8;

	TMin_hi=TM_HI;

	Setup_Clks();

	// Setup to default frequency of the digital clocks
	dss_divider = (int)(MASTER_CLOCK_FREQ_50MHZ/(FREQ_10MHZ));
	dss_divider = (int)(MASTER_CLOCK_FREQ_50MHZ/(FREQ_5MHZ));

	dpinperiod( 50 );

	// Backstop timing and levels for unspecified vector sets (like all of the "queuedIO_##" labels
	dpintimeset( "CS",		"SPI_Timing_Write",	"SPI_CS_T1",			DPIN_TS_NORMAL,	DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL ); // CS

	dpintimeset( "PWM",		"SPI_Timing_Write",	"SPI_PWM_T1",			DPIN_TS_PCNT,	DPIN_NR, 40,					DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL ); // PWM
	dpintimeset( "PWM",		"SPI_Timing_Write",	"SPI_PWM_T2",			DPIN_TS_PCNT,	DPIN_NR, 0,						DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL ); // PWM
	dpintimeset( "PWM",		"SPI_Timing_Write",	"SPI_PWM_T3",			DPIN_TS_PCNT,	DPIN_NR, 60,					DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL ); // PWM

	dpintimeset( "MOSI",	"SPI_Timing_Write",	"SPI_MOSI_T1",			DPIN_TS_PCNT,	DPIN_NR, 70,					DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, MS_ALL ); // MOSI
	dpintimeset( "MOSI",	"SPI_Timing_Write",	"SPI_MOSI_T2",			DPIN_TS_PCNT,	DPIN_NR, 20,					DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, MS_ALL ); // MOSI

	dpintimeset( "GPBUF",	"SPI_Timing_Write",	"DefaultTimesetOut",	DPIN_TS_NORMAL,	DPIN_NR, 0,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL ); // MISO

	dpinlevel(   "CS",		"SPI_Timing_Write",	3, 0, 1.6, 1.4, MS_ALL );
	dpinlevel(   "PWM",		"SPI_Timing_Write",	3, 0, 1.6, 1.4, MS_ALL  );
	dpinlevel(   "GPBUF",	"SPI_Timing_Write",	3, 0, 1.6, 1.4, MS_ALL  );
	dpinlevel(   "MOSI",	"SPI_Timing_Write",	3, 0, 1.6, 1.4, MS_ALL  );	

	//-----------------
	// Following timesets and level get applied to ALL patterns. subsequent calls will overwrite these settings. 
	dpintimeset( "GPBUF",	NULL,	NULL,  DPIN_TS_PCNT,	DPIN_NR, 15,	DPIN_IGNORE_TIMING, 50,					DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "PWM",		NULL,	NULL,  DPIN_TS_PCNT,	DPIN_RZ, 35,	85,					DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	
	dpinlevel(   "GPBUF",	NULL,	Vin_hi, Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpinlevel(   "PWM",		NULL,	Vin_hi, Vin_lo, Vout_hi, Vout_lo, MS_ALL );

	const int numberLabels = MAX_QUEUED_I2C;

	for ( int labelNumber = 1; labelNumber <= numberLabels; labelNumber++ )
	{
		char label[20];
		char suffix[4];

		_itoa_s( labelNumber, suffix, 10 );
		strcpy_s( label, "QueuedIO_");
		strcat_s(label, suffix);

		dpintimeset( "GPBUF",	label,	"DefaultTimesetInOut",  DPIN_TS_PCNT,	DPIN_NR, 15, DPIN_IGNORE_TIMING, 50,				 DPIN_IGNORE_TIMING, MS_ALL );
		dpintimeset( "PWM",		label,	"DefaultTimesetIn",		DPIN_TS_PCNT,	DPIN_RZ, 35, 65,				 DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
		
		//Note: label levels also changed in Logic_InputI_OutputV.cpp
		dpinlevel(   "GPBUF",	label,	Vin_hi, Vin_lo, Vout_hi, Vout_lo, MS_ALL );
		dpinlevel(   "PWM",		label,	Vin_hi, Vin_lo, Vout_hi, Vout_lo, MS_ALL );
		
	}

	for ( int labelNumber = 1; labelNumber <= 20; labelNumber++ )
	{
		char label[20];
		char suffix[4];

		_itoa_s( labelNumber, suffix, 10 );
		strcpy_s( label, "QueuedIO_SPI_");
		strcat_s(label, suffix);

		dpintimeset( "CS",		label,	"DefaultTimesetIn",		DPIN_TS_NORMAL,	DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL ); // CS
		dpintimeset( "PWM",		label,	"DefaultTimesetIn",		DPIN_TS_PCNT,	DPIN_RO, 15,					65,					DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL ); // SCK
		dpintimeset( "MOSI",	label,	"DefaultTimesetIn",		DPIN_TS_NORMAL,	DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL ); // MOSI
		dpintimeset( "GPBUF",	label,	"DefaultTimesetInOut",	DPIN_TS_PCNT,	DPIN_NR, 100,					DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, MS_ALL ); // MISO


		//Note: label levels also changed in Logic_InputI_OutputV.cpp
		dpinlevel(   "CS",		label,	3, 0, 2.0, 1.0, MS_ALL );
		dpinlevel(   "PWM",		label,	3, 0, 2.0, 1.0, MS_ALL  );
		dpinlevel(   "GPBUF",	label,	3, 0, 2.5, 0.8, MS_ALL  );
		dpinlevel(   "MOSI",	label,	3, 0, 2.0, 1.0, MS_ALL  );	

	}

	/*for ( int labelNumber = 1; labelNumber <= numberLabels; labelNumber++ )
	{
		char label[40];
		char suffix[4];

		_itoa_s( labelNumber, suffix, 10 );
		strcpy_s( label, "QTMU_trig_queuedIO_");
		strcat_s(label, suffix);

		dpintimeset( "GPBUF",	label,	"DefaultTimesetInOut",  DPIN_TS_PCNT,	DPIN_NR, 15, DPIN_IGNORE_TIMING, 50,				 DPIN_IGNORE_TIMING, MS_ALL );
		dpintimeset( "PWM",		label,	"DefaultTimesetIn",		DPIN_TS_PCNT,	DPIN_RZ, 35, 65,				 DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
		
		dpinlevel(   "GPBUF",	label,	Vin_hi, Vin_lo, Vout_hi, Vout_lo, MS_ALL );
		dpinlevel(   "PWM",		label,	Vin_hi, Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	}*/

	//-----------------
	dpintimeset( "GPBUF",	"Slew_Fall",	"DefaultTimesetInOut",  DPIN_TS_PCNT,	DPIN_NR, 15, DPIN_IGNORE_TIMING, 50,				 DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "PWM",		"Slew_Fall",	"DefaultTimesetIn",		DPIN_TS_PCNT,	DPIN_RZ, 35, 65,				 DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpinlevel(   "GPBUF",	"Slew_Fall",	Vin_hi, Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpinlevel(   "PWM",		"Slew_Fall",	Vin_hi, Vin_lo, Vout_hi, Vout_lo, MS_ALL );

	dpintimeset( "GPBUF",	"Slew_Rise",	"DefaultTimesetInOut",  DPIN_TS_PCNT,	DPIN_NR, 15, DPIN_IGNORE_TIMING, 50,				 DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "PWM",		"Slew_Rise",	"DefaultTimesetIn",		DPIN_TS_PCNT,	DPIN_RZ, 35, 65,				 DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpinlevel(   "GPBUF",	"Slew_Rise",	Vin_hi, Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpinlevel(   "PWM",		"Slew_Rise",	Vin_hi, Vin_lo, Vout_hi, Vout_lo, MS_ALL );

	dpintimeset( "GPBUF",	"TestModeUnlock",	"DefaultTimesetInOut",  DPIN_TS_PCNT,	DPIN_NR, 15, DPIN_IGNORE_TIMING, 50,				 DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "PWM",		"TestModeUnlock",	"DefaultTimesetIn",		DPIN_TS_PCNT,	DPIN_RZ, 35, 65,				 DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpinlevel(   "GPBUF",	"TestModeUnlock",	Vin_hi, Vin_lo, Vout_hi, Vout_lo, MS_ALL );
	dpinlevel(   "PWM",		"TestModeUnlock",	Vin_hi, Vin_lo, Vout_hi, Vout_lo, MS_ALL );





//-----------------
//PIB DAC for ADC Testing

	// DAC shares DCHAN DPINS with DUT as follows:
		// DAC SCLK <-> DUT NC1 DPIN 10
		// DAC SDIN <-> DUT SW DPIN 7
		// DAC SYNC <-> DUT NC2 DPIN 11
		// DAC LDAC <-> DUT GLA DPIN 13    (We are going to hold this pin low so the output updates on SYNC rising edge)
	
	dpintimeset( "NC1",	"PIB_DAC_CODE_IN",	"DefaultTimesetIn",  DPIN_TS_NORMAL,	DPIN_RZ, 50, 150, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL ); //based on 200nS period
	dpintimeset( "nFLT",	"PIB_DAC_CODE_IN",	"DefaultTimesetIn",  DPIN_TS_NORMAL,	DPIN_RZ, 100, 175, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL ); //based on 200nS period
	dpintimeset( "NC2",	"PIB_DAC_CODE_IN",	"DefaultTimesetIn",  DPIN_TS_NORMAL,	DPIN_NR, 50, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL ); //based on 200nS period

	dpinlevel(   "NC1",	"PIB_DAC_CODE_IN",	5.5, 0, DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL );
	dpinlevel(   "nFLT",	"PIB_DAC_CODE_IN",	5.5, 0, DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL );
	dpinlevel(   "NC2",	"PIB_DAC_CODE_IN",	5.5, 0, DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL );


	dpintimeset( "NC1",	"PIB_DAC_UNLOCK",	"DefaultTimesetIn",  DPIN_TS_NORMAL,	DPIN_RZ, 50, 150, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL ); //based on 200nS period
	dpintimeset( "nFLT",	"PIB_DAC_UNLOCK",	"DefaultTimesetIn",  DPIN_TS_NORMAL,	DPIN_RZ, 100, 175, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL ); //based on 200nS period
	dpintimeset( "NC2",	"PIB_DAC_UNLOCK",	"DefaultTimesetIn",  DPIN_TS_NORMAL,	DPIN_NR, 50, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL ); //based on 200nS period

	dpinlevel(   "NC1",	"PIB_DAC_UNLOCK",	5.5, 0, DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL );
	dpinlevel(   "nFLT",	"PIB_DAC_UNLOCK",	5.5, 0, DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL );
	dpinlevel(   "NC2",	"PIB_DAC_UNLOCK",	5.5, 0, DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL );


	dpintimeset( "NC1",	"PIB_DAC_LOCK",	"DefaultTimesetIn",  DPIN_TS_NORMAL,	DPIN_RZ, 50, 150, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL ); //based on 200nS period
	dpintimeset( "nFLT",	"PIB_DAC_LOCK",	"DefaultTimesetIn",  DPIN_TS_NORMAL,	DPIN_RZ, 100, 175, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL ); //based on 200nS period
	dpintimeset( "NC2",	"PIB_DAC_LOCK",	"DefaultTimesetIn",  DPIN_TS_NORMAL,	DPIN_NR, 50, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL ); //based on 200nS period

	dpinlevel(   "NC1",	"PIB_DAC_LOCK",	5.5, 0, DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL );
	dpinlevel(   "nFLT",	"PIB_DAC_LOCK",	5.5, 0, DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL );
	dpinlevel(   "NC2",	"PIB_DAC_LOCK",	5.5, 0, DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL );
	
//
//-----------------

//***************************************************************************//
//                             STIL SIGNALS FILE                             //
//Cadence(R) Modus(TM) DFT Software Solution, Version 19.12-s004_1, built Dec//
//***************************************************************************//
//                                                                           //
//  FILE CREATED..............March 25, 2025 at 18:55:11                     //
//                                                                           //
//  PROJECT NAME..............stuckat_all                                    //
//                                                                           //
//  TESTMODE..................StuckAtAll                                     //
//                                                                           //
//  TDR.......................eagle364.tdr                                   //
//                                                                           //
//  INIT PERIOD...............32.000   INIT TIME UNITS...........ns          //
//  INIT PULSE WIDTH..........16.000                                         //
//  INIT STROBE OFFSET........28.800   INIT STROBE TYPE..........edge        //
//  INIT BIDI OFFSET..........0.000                                          //
//  INIT PI OFFSET............0.000    X VALUE...................Z           //
//                                                                           //
//  TEST PERIOD...............32.000   TEST TIME UNITS...........ns          //
//  TEST PULSE WIDTH..........16.000                                         //
//  TEST STROBE OFFSET........28.800   TEST STROBE TYPE..........edge        //
//  TEST BIDI OFFSET..........0.000                                          //
//  TEST PI OFFSET............0.000    X VALUE...................Z           //
//                                                                           //
//                                     SCAN OVERLAP..............yes         //
//  SCAN PERIOD...............32.000   SCAN TIME UNITS...........ns          //
//  SCAN PULSE WIDTH..........16.000                                         //
//  SCAN STROBE OFFSET........0.000    SCAN STROBE TYPE..........edge        //
//  SCAN BIDI OFFSET..........0.000                                          //
//  SCAN PI OFFSET............0.000    X VALUE...................Z           //
//                                                                           //
//                                                                           //
//   Individually set PIs                                                    //
//  "tester_tclk_i" (PI # 4)                                                 //
//  INIT OFFSET...............8.000    PULSE WIDTH...............16.000      //
//  TEST OFFSET...............8.000    PULSE WIDTH...............16.000      //
//  SCAN OFFSET...............8.000    PULSE WIDTH...............16.000      //
//                                                                           //
//  "tester_tse_i" (PI # 5)                                                  //
//  INIT OFFSET...............0.000                                          //
//  TEST OFFSET...............0.000                                          //
//  SCAN OFFSET...............0.000                                          //
//                                                                           //
//  "tester_tsi_i" (PI # 6)                                                  //
//  INIT OFFSET...............0.000                                          //
//  TEST OFFSET...............0.000                                          //
//  SCAN OFFSET...............0.000                                          //
//                                                                           //
//  "dummy" (PI # 1)                                                         //
//  INIT OFFSET...............1.000    PULSE WIDTH...............16.000      //
//  TEST OFFSET...............1.000    PULSE WIDTH...............16.000      //
//  SCAN OFFSET...............1.000                                          //
//                                                                           //
//  Active TESTMODEs TM = 1 ..StuckAtAll                                     //
//                                                                           //
//***************************************************************************//

	dpintimeset ("SENN", "SCAN_Stuck_At_BA", "Stuckat_BA_DDRIN1", DPIN_TS_DDR_IN_PCNT, DPIN_NR, 2,DPIN_IGNORE_TIMING,52,DPIN_IGNORE_TIMING, MS_ALL);
	dpintimeset ("SENP", "SCAN_Stuck_At_BA", "Stuckat_BA_DDRIN1", DPIN_TS_DDR_IN_PCNT, DPIN_NR, 2,DPIN_IGNORE_TIMING,52,DPIN_IGNORE_TIMING, MS_ALL);
	dpintimeset ("NC0", "SCAN_Stuck_At_BA", "Stuckat_BA_DDROUT", DPIN_TS_DDR_OUT_PCNT, DPIN_NR, 2,DPIN_IGNORE_TIMING,52,DPIN_IGNORE_TIMING, MS_ALL);
	dpintimeset ("NC1", "SCAN_Stuck_At_BA", "Stuckat_BA_DDROUT", DPIN_TS_DDR_OUT_PCNT, DPIN_NR, 2,DPIN_IGNORE_TIMING,52,DPIN_IGNORE_TIMING, MS_ALL);
	dpintimeset ("MOSI", "SCAN_Stuck_At_BA", "Stuckat_BA_DDRIN1", DPIN_TS_DDR_IN_PCNT, DPIN_RZ, 24,46,74,96, MS_ALL);
	dpintimeset ("CS", "SCAN_Stuck_At_BA", "Stuckat_BA_DDRIN1", DPIN_TS_DDR_IN_PCNT, DPIN_NR, 2,DPIN_IGNORE_TIMING,52,DPIN_IGNORE_TIMING, MS_ALL);
	dpintimeset ("ROSC", "SCAN_Stuck_At_BA", "Stuckat_BA_DDRIN2", DPIN_TS_DDR_IN_PCNT, DPIN_NR, 2,DPIN_IGNORE_TIMING,52,DPIN_IGNORE_TIMING, MS_ALL);
	dpintimeset ("ROSC", "SCAN_Stuck_At_BA", "init_cycle_init_cycle_Z_DDRIn", DPIN_TS_DDR_IN_PCNT, DPIN_NR, 52,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);
	dpintimeset ("nFLT", "SCAN_Stuck_At_BA", "Stuckat_BA_DDROUT", DPIN_TS_DDR_OUT_PCNT, DPIN_NR, 2,DPIN_IGNORE_TIMING,52,DPIN_IGNORE_TIMING, MS_ALL);

	dpinlevel ("SENP", "SCAN_Stuck_At_BA", 3.3, 0, DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL);
	dpinlevel ("CS", "SCAN_Stuck_At_BA", 3.3, 0, DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL);
	dpinlevel ("ROSC", "SCAN_Stuck_At_BA", 3.3, 0, DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL);
	dpinlevel ("SENN", "SCAN_Stuck_At_BA", 3.3, 0, DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL);
	dpinlevel ("MOSI", "SCAN_Stuck_At_BA", 3.3, 0, DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL);
	dpinlevel ("NC0", "SCAN_Stuck_At_BA", DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, 1.5, 0.8, MS_ALL);
	dpinlevel ("NC1", "SCAN_Stuck_At_BA", DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, 1.5, 0.8, MS_ALL);
	dpinlevel ("nFLT", "SCAN_Stuck_At_BA", DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, 1.5, 0.8, MS_ALL);

//***************************************************************************//
//BA
//		 __                         __      __   __            
//		|  \ \ / |\ |  /\   |\/| | /  `    /__` /  `  /\  |\ | 
//		|__/  |  | \| /~~\  |  | | \__,    .__/ \__, /~~\ | \| 
//		                                                       

//***************************************************************************//
//                             STIL SIGNALS FILE                             //
//Cadence(R) Modus(TM) DFT Software Solution, Version 19.12-s004_1, built Dec//
//***************************************************************************//
//                                                                           //
//  FILE CREATED..............March 25, 2025 at 17:20:22                     //
//                                                                           //
//  PROJECT NAME..............delay_int_los                                  //
//                                                                           //
//  TESTMODE..................DelayIntLos                                    //
//                                                                           //
//  TDR.......................eagle364.tdr                                   //
//                                                                           //
//  INIT PERIOD...............32.000   INIT TIME UNITS...........ns          //
//  INIT PULSE WIDTH..........16.000                                         //
//  INIT STROBE OFFSET........28.800   INIT STROBE TYPE..........edge        //
//  INIT BIDI OFFSET..........0.000                                          //
//  INIT PI OFFSET............0.000    X VALUE...................Z           //
//                                                                           //
//  TEST PERIOD...............32.000   TEST TIME UNITS...........ns          //
//  TEST PULSE WIDTH..........16.000                                         //
//  TEST STROBE OFFSET........28.800   TEST STROBE TYPE..........edge        //
//  TEST BIDI OFFSET..........0.000                                          //
//  TEST PI OFFSET............0.000    X VALUE...................Z           //
//                                                                           //
//                                     SCAN OVERLAP..............yes         //
//  SCAN PERIOD...............32.000   SCAN TIME UNITS...........ns          //
//  SCAN PULSE WIDTH..........16.000                                         //
//  SCAN STROBE OFFSET........0.000    SCAN STROBE TYPE..........edge        //
//  SCAN BIDI OFFSET..........0.000                                          //
//  SCAN PI OFFSET............0.000    X VALUE...................Z           //
//                                                                           //
//                                                                           //
//   Individually set PIs                                                    //
//  "tester_tclk_i" (PI # 4)                                                 //
//  INIT OFFSET...............8.000    PULSE WIDTH...............16.000      //
//  TEST OFFSET...............8.000    PULSE WIDTH...............16.000      //
//  SCAN OFFSET...............8.000    PULSE WIDTH...............16.000      //
//                                                                           //
//  "tester_tse_i" (PI # 5)                                                  //
//  INIT OFFSET...............0.000                                          //
//  TEST OFFSET...............0.000                                          //
//  SCAN OFFSET...............0.000                                          //
//                                                                           //
//  "tester_tsi_i" (PI # 6)                                                  //
//  INIT OFFSET...............0.000                                          //
//  TEST OFFSET...............0.000                                          //
//  SCAN OFFSET...............0.000                                          //
//                                                                           //
//  "dummy" (PI # 1)                                                         //
//  INIT OFFSET...............1.000    PULSE WIDTH...............16.000      //
//  TEST OFFSET...............1.000    PULSE WIDTH...............16.000      //
//  SCAN OFFSET...............1.000                                          //
//                                                                           //
//  Active TESTMODEs TM = 1 ..DelayIntLos                                    //
//                                                                           //
//***************************************************************************//

//***************************************************************************//
//                              DEFINE SIGNALS                               //
//***************************************************************************//

	dpintimeset ("SENN", "SCAN_Delay_BA", "Stuckat_BA_DDRIN1", DPIN_TS_DDR_IN_PCNT, DPIN_NR, 2,DPIN_IGNORE_TIMING,52,DPIN_IGNORE_TIMING, MS_ALL);
	dpintimeset ("SENP", "SCAN_Delay_BA", "test_cycle_scan_cycle_TM_1_Z_DDRIn", DPIN_TS_DDR_IN_PCNT, DPIN_NR, 52,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);
	dpintimeset ("SENP", "SCAN_Delay_BA", "Stuckat_BA_DDRIN3", DPIN_TS_DDR_IN_PCNT, DPIN_NR, 2,DPIN_IGNORE_TIMING,52,DPIN_IGNORE_TIMING, MS_ALL);
	dpintimeset ("NC0", "SCAN_Delay_BA", "Stuckat_BA_DDROUT", DPIN_TS_DDR_OUT_PCNT, DPIN_NR, 2,DPIN_IGNORE_TIMING,52,DPIN_IGNORE_TIMING, MS_ALL);
	dpintimeset ("NC1", "SCAN_Delay_BA", "Stuckat_BA_DDROUT", DPIN_TS_DDR_OUT_PCNT, DPIN_NR, 2,DPIN_IGNORE_TIMING,52,DPIN_IGNORE_TIMING, MS_ALL);
	dpintimeset ("MOSI", "SCAN_Delay_BA", "Stuckat_BA_DDRIN1", DPIN_TS_DDR_IN_PCNT, DPIN_RZ, 24,46,74,96, MS_ALL);
	dpintimeset ("CS", "SCAN_Delay_BA", "Stuckat_BA_DDRIN1", DPIN_TS_DDR_IN_PCNT, DPIN_NR, 2,DPIN_IGNORE_TIMING,52,DPIN_IGNORE_TIMING, MS_ALL);
	dpintimeset ("ROSC", "SCAN_Delay_BA", "Stuckat_BA_DDRIN1", DPIN_TS_DDR_IN_PCNT, DPIN_NR, 2,DPIN_IGNORE_TIMING,52,DPIN_IGNORE_TIMING, MS_ALL);
	dpintimeset ("nFLT", "SCAN_Delay_BA", "Stuckat_BA_DDROUT", DPIN_TS_DDR_OUT_PCNT, DPIN_NR, 2,DPIN_IGNORE_TIMING,52,DPIN_IGNORE_TIMING, MS_ALL);

	dpinlevel ("SENP",	"SCAN_Delay_BA", 3.3, 0, DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL);
	dpinlevel ("CS",	"SCAN_Delay_BA", 3.3, 0, DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL);
	dpinlevel ("ROSC",	"SCAN_Delay_BA", 3.3, 0, DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL);
	dpinlevel ("SENN",	"SCAN_Delay_BA", 3.3, 0, DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL);
	dpinlevel ("MOSI",	"SCAN_Delay_BA", 3.3, 0, DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL);
	dpinlevel ("NC0",	"SCAN_Delay_BA", DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, 1.5, 0.8, MS_ALL);
	dpinlevel ("NC1",	"SCAN_Delay_BA", DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, 1.5, 0.8, MS_ALL);
	dpinlevel ("nFLT",	"SCAN_Delay_BA", DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, 1.5, 0.8, MS_ALL);

//	   __   __   __  
//	| |  \ |  \ /  \ 
//	| |__/ |__/ \__X 
//	                 
//***************************************************************************//
//                             STIL VECTOR FILE                              //
//Cadence(R) Modus(TM) DFT Software Solution, Version 19.12-s004_1, built Dec//
//***************************************************************************//
//                                                                           //
//  FILE CREATED..............November 07, 2023 at 17:08:58                  //
//                                                                           //
//  PROJECT NAME..............atpg                                           //
//                                                                           //
//  TESTMODE..................IDDQ                                           //
//                                                                           //
//  TDR.......................eagle364.tdr                                   //
//                                                                           //
//  INIT PERIOD...............50.000   INIT TIME UNITS...........ns          //
//  INIT PULSE WIDTH..........22.000                                         //
//  INIT STROBE OFFSET........2.000    INIT STROBE TYPE..........edge        //
//  INIT BIDI OFFSET..........0.000                                          //
//  INIT PI OFFSET............2.000    X VALUE...................Z           //
//                                                                           //
//  TEST PERIOD...............50.000   TEST TIME UNITS...........ns          //
//  TEST PULSE WIDTH..........22.000                                         //
//  TEST STROBE OFFSET........2.000    TEST STROBE TYPE..........edge        //
//  TEST BIDI OFFSET..........0.000                                          //
//  TEST PI OFFSET............2.000    X VALUE...................Z           //
//                                                                           //
//                                     SCAN OVERLAP..............yes         //
//  SCAN PERIOD...............50.000   SCAN TIME UNITS...........ns          //
//  SCAN PULSE WIDTH..........22.000                                         //
//  SCAN STROBE OFFSET........2.000    SCAN STROBE TYPE..........edge        //
//  SCAN BIDI OFFSET..........0.000                                          //
//  SCAN PI OFFSET............2.000    X VALUE...................Z           //
//                                                                           //
//                                                                           //
//   Individually set PIs                                                    //
//  "tester_tclk_i" (PI # 4)                                                 //
//  INIT OFFSET...............24.000   PULSE WIDTH...............22.000      //
//  TEST OFFSET...............24.000   PULSE WIDTH...............22.000      //
//  SCAN OFFSET...............24.000   PULSE WIDTH...............22.000      //
//                                                                           //
//  Active TESTMODEs TM = 1 ..IDDQ                                           //
//                                                                           //
//  EXPERIMENT................1  Name = iddq                                 //
//  DATA FORMAT...............binary                                         //
//                                                                           //
//  TEST SECTION..............1        TEST SECTION TYPE.........IDDq        //
//                                                                           //
//  The range of Tests in this Test Section......................1:30        //
//                                                                           //
//  TESTER TERMINATION........none     TERMINATION DOMINATION....tester      //
//                                                                           //
//***************************************************************************//


//****************************************************************************//
//								IDDQ_FIRST_10		                          //
//****************************************************************************//

	//dpintimeset ("SENN",	"IDDQ_FIRST_10", "init_cycle_scan_cycle_TM_1_test_cycle_In_1", DPIN_TS_PCNT, DPIN_NR, 4, 44, DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);
	//dpintimeset ("SENP",	"IDDQ_FIRST_10", "scan_cycle_TM_1_test_cycle_In_1", DPIN_TS_PCNT, DPIN_NR, 2, 4, 44,DPIN_IGNORE_TIMING, MS_ALL);
	//dpintimeset ("NC0",		"IDDQ_FIRST_10", "init_cycle_scan_cycle_TM_1_test_cycle_Out", DPIN_TS_PCNT, DPIN_NR, 0, 4, 44,DPIN_IGNORE_TIMING, MS_ALL);
	//dpintimeset ("NC1",		"IDDQ_FIRST_10", "init_cycle_scan_cycle_TM_1_test_cycle_Out", DPIN_TS_PCNT, DPIN_NR, 0, 4, 44,DPIN_IGNORE_TIMING, MS_ALL);
	//dpintimeset ("MOSI",	"IDDQ_FIRST_10", "init_cycle_scan_cycle_TM_1_test_cycle_In_1", DPIN_TS_PCNT, DPIN_RZ, 48, 92, DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);
	//dpintimeset ("CS",		"IDDQ_FIRST_10", "init_cycle_scan_cycle_TM_1_test_cycle_In_1", DPIN_TS_PCNT, DPIN_NR, 2, 4, 44,DPIN_IGNORE_TIMING, MS_ALL);
	//dpintimeset ("ROSC",	"IDDQ_FIRST_10", "init_cycle_scan_cycle_TM_1_test_cycle_In_1", DPIN_TS_PCNT, DPIN_NR, 2,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);
	//dpintimeset ("nFLT",	"IDDQ_FIRST_10", "init_cycle_scan_cycle_TM_1_test_cycle_Out", DPIN_TS_PCNT, DPIN_NR, 0,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);

	//dpinlevel ("SENP",	"IDDQ_FIRST_10", 3.3, 0, DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL);
	//dpinlevel ("CS",	"IDDQ_FIRST_10", 3.3, 0, DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL);
	//dpinlevel ("ROSC",	"IDDQ_FIRST_10", 3.3, 0, DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL);
	//dpinlevel ("SENN",	"IDDQ_FIRST_10", 3.3, 0, DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL);
	//dpinlevel ("MOSI",	"IDDQ_FIRST_10", 3.3, 0, DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL);
	//dpinlevel ("NC0",	"IDDQ_FIRST_10", DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, 1.5, 0.8, MS_ALL);
	//dpinlevel ("NC1",	"IDDQ_FIRST_10", DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, 1.5, 0.8, MS_ALL);
	//dpinlevel ("nFLT",	"IDDQ_FIRST_10", DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, 1.5, 0.8, MS_ALL);

//****************************************************************************//
//								IDDQ_SHOVE_10		                          //
//****************************************************************************//

	//dpintimeset ("SENN",	"IDDQ_SHOVE_10", "init_cycle_scan_cycle_TM_1_test_cycle_In_1", DPIN_TS_PCNT, DPIN_NR, 4, 44, DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);
	//dpintimeset ("SENP",	"IDDQ_SHOVE_10", "scan_cycle_TM_1_test_cycle_In_1", DPIN_TS_PCNT, DPIN_NR, 2, 4, 44,DPIN_IGNORE_TIMING, MS_ALL);
	//dpintimeset ("NC0",		"IDDQ_SHOVE_10", "init_cycle_scan_cycle_TM_1_test_cycle_Out", DPIN_TS_PCNT, DPIN_NR, 0, 4, 44,DPIN_IGNORE_TIMING, MS_ALL);
	//dpintimeset ("NC1",		"IDDQ_SHOVE_10", "init_cycle_scan_cycle_TM_1_test_cycle_Out", DPIN_TS_PCNT, DPIN_NR, 0, 4, 44,DPIN_IGNORE_TIMING, MS_ALL);
	//dpintimeset ("MOSI",	"IDDQ_SHOVE_10", "init_cycle_scan_cycle_TM_1_test_cycle_In_1", DPIN_TS_PCNT, DPIN_RZ, 48, 92, DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);
	//dpintimeset ("CS",		"IDDQ_SHOVE_10", "init_cycle_scan_cycle_TM_1_test_cycle_In_1", DPIN_TS_PCNT, DPIN_NR, 2, 4, 44,DPIN_IGNORE_TIMING, MS_ALL);
	//dpintimeset ("ROSC",	"IDDQ_SHOVE_10", "init_cycle_scan_cycle_TM_1_test_cycle_In_1", DPIN_TS_PCNT, DPIN_NR, 2,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);
	//dpintimeset ("nFLT",	"IDDQ_SHOVE_10", "init_cycle_scan_cycle_TM_1_test_cycle_Out", DPIN_TS_PCNT, DPIN_NR, 0,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);

	//dpinlevel ("SENP",	"IDDQ_SHOVE_10", 3.3, 0, DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL);
	//dpinlevel ("CS",	"IDDQ_SHOVE_10", 3.3, 0, DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL);
	//dpinlevel ("ROSC",	"IDDQ_SHOVE_10", 3.3, 0, DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL);
	//dpinlevel ("SENN",	"IDDQ_SHOVE_10", 3.3, 0, DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL);
	//dpinlevel ("MOSI",	"IDDQ_SHOVE_10", 3.3, 0, DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL);
	//dpinlevel ("NC0",	"IDDQ_SHOVE_10", DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, 1.5, 0.8, MS_ALL);
	//dpinlevel ("NC1",	"IDDQ_SHOVE_10", DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, 1.5, 0.8, MS_ALL);
	//dpinlevel ("nFLT",	"IDDQ_SHOVE_10", DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, 1.5, 0.8, MS_ALL);

//****************************************************************************//
//								SCAN_IDDQ_NEW		                          //
//****************************************************************************//
	//dpintimeset ("SENN",	"SCAN_Iddq_NEW", "init_cycle_scan_cycle_TM_1_test_cycle_In_2",  DPIN_TS_PCNT, DPIN_NR, 4, 44, DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);
	//dpintimeset ("SENP",	"SCAN_Iddq_NEW", "scan_cycle_TM_1_test_cycle_In", DPIN_TS_PCNT, DPIN_NR, 2, 4, 44,DPIN_IGNORE_TIMING, MS_ALL);
	//dpintimeset ("NC0",		"SCAN_Iddq_NEW",  "init_cycle_scan_cycle_TM_1_test_cycle_Out", DPIN_TS_PCNT, DPIN_NR, 0, 4, 44,DPIN_IGNORE_TIMING, MS_ALL);
	//dpintimeset ("NC1",		"SCAN_Iddq_NEW", "init_cycle_scan_cycle_TM_1_test_cycle_Out", DPIN_TS_PCNT, DPIN_NR, 0, 4, 44,DPIN_IGNORE_TIMING, MS_ALL);
	//dpintimeset ("MOSI",	"SCAN_Iddq_NEW", "init_cycle_scan_cycle_TM_1_test_cycle_In_2", DPIN_TS_PCNT, DPIN_RZ, 48, 92, DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);
	//dpintimeset ("CS",		"SCAN_Iddq_NEW", "init_cycle_scan_cycle_TM_1_test_cycle_In_2", DPIN_TS_PCNT, DPIN_NR, 2, 4, 44,DPIN_IGNORE_TIMING, MS_ALL);
	//dpintimeset ("ROSC",	"SCAN_Iddq_NEW", "init_cycle_scan_cycle_TM_1_test_cycle_In_2", DPIN_TS_PCNT, DPIN_NR, 2,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);
	//dpintimeset ("nFLT",	"SCAN_Iddq_NEW", "init_cycle_scan_cycle_TM_1_test_cycle_Out", DPIN_TS_PCNT, DPIN_NR, 0,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);

	//dpinlevel ("SENP",	"SCAN_Iddq_NEW", 3.3, 0, DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL);
	//dpinlevel ("CS",	"SCAN_Iddq_NEW", 3.3, 0, DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL);
	//dpinlevel ("ROSC",	"SCAN_Iddq_NEW", 3.3, 0, DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL);
	//dpinlevel ("SENN",	"SCAN_Iddq_NEW", 3.3, 0, DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL);
	//dpinlevel ("MOSI",	"SCAN_Iddq_NEW", 3.3, 0, DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL);
	//dpinlevel ("NC0",	"SCAN_Iddq_NEW", DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, 1.5, 0.8, MS_ALL);
	//dpinlevel ("NC1",	"SCAN_Iddq_NEW", DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, 1.5, 0.8, MS_ALL);
	//dpinlevel ("nFLT",	"SCAN_Iddq_NEW", DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, 1.5, 0.8, MS_ALL);

//****************************************************************************//
//								SCAN_Iddq_NEWMAIN_TEST		                          //
//****************************************************************************//

//***************************************************************************//
//                             STIL SIGNALS FILE                             //
//Cadence(R) Modus(TM) DFT Software Solution, Version 19.12-s004_1, built Dec//
//***************************************************************************//
//                                                                           //
//  FILE CREATED..............October 08, 2025 at 17:46:13                   //
//                                                                           //
//  PROJECT NAME..............iddq                                           //
//                                                                           //
//  TESTMODE..................IDDQ                                           //
//                                                                           //
//  TDR.......................eagle364.tdr                                   //
//                                                                           //
//  INIT PERIOD...............32.000   INIT TIME UNITS...........ns          //
//  INIT PULSE WIDTH..........16.000                                         //
//  INIT STROBE OFFSET........28.800   INIT STROBE TYPE..........edge        //
//  INIT BIDI OFFSET..........0.000                                          //
//  INIT PI OFFSET............0.000    X VALUE...................Z           //
//                                                                           //
//  TEST PERIOD...............32.000   TEST TIME UNITS...........ns          //
//  TEST PULSE WIDTH..........16.000                                         //
//  TEST STROBE OFFSET........28.800   TEST STROBE TYPE..........edge        //
//  TEST BIDI OFFSET..........0.000                                          //
//  TEST PI OFFSET............0.000    X VALUE...................Z           //
//                                                                           //
//                                     SCAN OVERLAP..............yes         //
//  SCAN PERIOD...............32.000   SCAN TIME UNITS...........ns          //
//  SCAN PULSE WIDTH..........16.000                                         //
//  SCAN STROBE OFFSET........0.000    SCAN STROBE TYPE..........edge        //
//  SCAN BIDI OFFSET..........0.000                                          //
//  SCAN PI OFFSET............0.000    X VALUE...................Z           //
//                                                                           //
//                                                                           //
//   Individually set PIs                                                    //
//  "tester_tclk_i" (PI # 4)                                                 //
//  INIT OFFSET...............8.000    PULSE WIDTH...............16.000      //
//  TEST OFFSET...............8.000    PULSE WIDTH...............16.000      //
//  SCAN OFFSET...............8.000    PULSE WIDTH...............16.000      //
//                                                                           //
//  "tester_tse_i" (PI # 5)                                                  //
//  INIT OFFSET...............0.000                                          //
//  TEST OFFSET...............0.000                                          //
//  SCAN OFFSET...............0.000                                          //
//                                                                           //
//  "tester_tsi_i" (PI # 6)                                                  //
//  INIT OFFSET...............0.000                                          //
//  TEST OFFSET...............0.000                                          //
//  SCAN OFFSET...............0.000                                          //
//                                                                           //
//  "dummy" (PI # 1)                                                         //
//  INIT OFFSET...............1.000    PULSE WIDTH...............16.000      //
//  TEST OFFSET...............1.000    PULSE WIDTH...............16.000      //
//  SCAN OFFSET...............1.000                                          //
//                                                                           //
//  Active TESTMODEs TM = 1 ..IDDQ                                           //
//                                                                           //
//***************************************************************************//

//BA Revision
	dpintimeset ("SENN", "SCAN_Iddq_NEWMAIN_TEST_BA", "IDDQ_IN1", DPIN_TS_PCNT, DPIN_NR, 4, 44,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);
	dpintimeset ("SENP", "SCAN_Iddq_NEWMAIN_TEST_BA", "IDDQ_IN2", DPIN_TS_PCNT, DPIN_NR, 2, 4, 44,DPIN_IGNORE_TIMING, MS_ALL);
	dpintimeset ("NC0", "SCAN_Iddq_NEWMAIN_TEST_BA", "IDDQ_OUT", DPIN_TS_PCNT, DPIN_NR, 0, 4, 44,DPIN_IGNORE_TIMING, MS_ALL);
	dpintimeset ("NC1", "SCAN_Iddq_NEWMAIN_TEST_BA", "IDDQ_OUT", DPIN_TS_PCNT, DPIN_NR, 0, 4, 44,DPIN_IGNORE_TIMING, MS_ALL);
	dpintimeset ("MOSI", "SCAN_Iddq_NEWMAIN_TEST_BA", "IDDQ_IN1", DPIN_TS_PCNT, DPIN_RZ, 48, 92,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);
	dpintimeset ("CS", "SCAN_Iddq_NEWMAIN_TEST_BA", "IDDQ_IN1", DPIN_TS_PCNT, DPIN_NR, 2, 4, 44,DPIN_IGNORE_TIMING, MS_ALL);
	dpintimeset ("ROSC", "SCAN_Iddq_NEWMAIN_TEST_BA", "IDDQ_IN1", DPIN_TS_PCNT, DPIN_NR, 2,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);
	dpintimeset ("nFLT", "SCAN_Iddq_NEWMAIN_TEST_BA", "IDDQ_OUT", DPIN_TS_PCNT, DPIN_NR, 0, 4, 44,DPIN_IGNORE_TIMING, MS_ALL);


	dpinlevel ("SENP",	"SCAN_Iddq_NEWMAIN_TEST_BA", 3.3, 0, DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL);
	dpinlevel ("CS",	"SCAN_Iddq_NEWMAIN_TEST_BA", 3.3, 0, DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL);
	dpinlevel ("ROSC",	"SCAN_Iddq_NEWMAIN_TEST_BA", 3.3, 0, DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL);
	dpinlevel ("SENN",	"SCAN_Iddq_NEWMAIN_TEST_BA", 3.3, 0, DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL);
	dpinlevel ("MOSI",	"SCAN_Iddq_NEWMAIN_TEST_BA", 3.3, 0, DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL);
	dpinlevel ("NC0",	"SCAN_Iddq_NEWMAIN_TEST_BA", DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, 1.5, 0.8, MS_ALL);
	dpinlevel ("NC1",	"SCAN_Iddq_NEWMAIN_TEST_BA", DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, 1.5, 0.8, MS_ALL);
	dpinlevel ("nFLT",	"SCAN_Iddq_NEWMAIN_TEST_BA", DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, 1.5, 0.8, MS_ALL);

//***************************************************************************//
//                             STIL VECTOR FILE                              //
//Cadence(R) Modus(TM) DFT Software Solution, Version 19.12-s004_1, built Dec//
//***************************************************************************//
//                                                                           //
//  FILE CREATED..............March 31, 2025 at 12:00:49                     //
//                                                                           //
//  PROJECT NAME..............reset                                          //
//                                                                           //
//  TESTMODE..................Reset                                          //
//                                                                           //
//  TDR.......................eagle364.tdr                                   //
//                                                                           //
//  INIT PERIOD...............32.000   INIT TIME UNITS...........ns          //
//  INIT PULSE WIDTH..........16.000                                         //
//  INIT STROBE OFFSET........28.800   INIT STROBE TYPE..........edge        //
//  INIT BIDI OFFSET..........0.000                                          //
//  INIT PI OFFSET............0.000    X VALUE...................Z           //
//                                                                           //
//  TEST PERIOD...............32.000   TEST TIME UNITS...........ns          //
//  TEST PULSE WIDTH..........16.000                                         //
//  TEST STROBE OFFSET........28.800   TEST STROBE TYPE..........edge        //
//  TEST BIDI OFFSET..........0.000                                          //
//  TEST PI OFFSET............0.000    X VALUE...................Z           //
//                                                                           //
//                                     SCAN OVERLAP..............yes         //
//  SCAN PERIOD...............32.000   SCAN TIME UNITS...........ns          //
//  SCAN PULSE WIDTH..........16.000                                         //
//  SCAN STROBE OFFSET........0.000    SCAN STROBE TYPE..........edge        //
//  SCAN BIDI OFFSET..........0.000                                          //
//  SCAN PI OFFSET............0.000    X VALUE...................Z           //
//                                                                           //
//                                                                           //
//   Individually set PIs                                                    //
//  "tester_tclk_i" (PI # 4)                                                 //
//  INIT OFFSET...............8.000    PULSE WIDTH...............16.000      //
//  TEST OFFSET...............8.000    PULSE WIDTH...............16.000      //
//  SCAN OFFSET...............8.000    PULSE WIDTH...............16.000      //
//                                                                           //
//  "tester_tse_i" (PI # 5)                                                  //
//  INIT OFFSET...............0.000                                          //
//  TEST OFFSET...............0.000                                          //
//  SCAN OFFSET...............0.000                                          //
//                                                                           //
//  "tester_tsi_i" (PI # 6)                                                  //
//  INIT OFFSET...............0.000                                          //
//  TEST OFFSET...............0.000                                          //
//  SCAN OFFSET...............0.000                                          //
//                                                                           //
//  "dummy" (PI # 1)                                                         //
//  INIT OFFSET...............1.000    PULSE WIDTH...............16.000      //
//  TEST OFFSET...............1.000    PULSE WIDTH...............16.000      //
//  SCAN OFFSET...............1.000                                          //
//                                                                           //
//  Active TESTMODEs TM = 1 ..Reset                                          //
//                                                                           //
//  EXPERIMENT................1  Name = reset                                //
//  DATA FORMAT...............binary                                         //
//                                                                           //
//***************************************************************************//

	dpintimeset ("SENN",	"SCAN_RESET", "Reset_In", DPIN_TS_PCNT, DPIN_NR, 4, 44,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);
	dpintimeset ("SENP",	"SCAN_RESET", "Reset_In", DPIN_TS_PCNT, DPIN_NR, 2, 4, 44,DPIN_IGNORE_TIMING, MS_ALL);
	dpintimeset ("NC0",		"SCAN_RESET", "Reset_Out", DPIN_TS_PCNT, DPIN_NR, 0, 4, 44,DPIN_IGNORE_TIMING, MS_ALL);
	dpintimeset ("NC1",		"SCAN_RESET", "Reset_Out", DPIN_TS_PCNT, DPIN_NR, 0, 4, 44,DPIN_IGNORE_TIMING, MS_ALL);
	dpintimeset ("MOSI",	"SCAN_RESET", "Reset_In", DPIN_TS_PCNT, DPIN_RZ, 48, 92,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);
	dpintimeset ("CS",		"SCAN_RESET", "Reset_In", DPIN_TS_PCNT, DPIN_NR, 2, 4, 44,DPIN_IGNORE_TIMING, MS_ALL);
	dpintimeset ("ROSC",	"SCAN_RESET", "Reset_In", DPIN_TS_PCNT, DPIN_NR, 2,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);
	dpintimeset ("nFLT",	"SCAN_RESET", "Reset_Out", DPIN_TS_PCNT, DPIN_NR, 0, 4, 44,DPIN_IGNORE_TIMING, MS_ALL);


	dpinlevel ("SENP",	"SCAN_RESET", 3.3, 0, DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL);
	dpinlevel ("CS",	"SCAN_RESET", 3.3, 0, DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL);
	dpinlevel ("ROSC",	"SCAN_RESET", 3.3, 0, DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL);
	dpinlevel ("SENN",	"SCAN_RESET", 3.3, 0, DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL);
	dpinlevel ("MOSI",	"SCAN_RESET", 3.3, 0, DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL);
	dpinlevel ("NC0",	"SCAN_RESET", DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, 1.5, 0.8, MS_ALL);
	dpinlevel ("NC1",	"SCAN_RESET", DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, 1.5, 0.8, MS_ALL);
	dpinlevel ("nFLT",	"SCAN_RESET", DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, 1.5, 0.8, MS_ALL);

}

/*==========================================================================
FUNCTION:		Vecload()
				
DESCRIPTION		run the operator dequeue up panels and load the pds datasheet
				
STATUS: 		
===========================================================================*/
void Vecload()
{
	char vecFile[MAX_PATH]; /* *pEnd; */
	strcpy_s( vecFile, GetTestMainVariable(VEC_FILE) );

	if ( dpinvecload( vecFile ) )
		etsMessageBox("Could Not Initialize Vector File !!", MB_OK | MB_ICONSTOP);

}	// End of Vecload()
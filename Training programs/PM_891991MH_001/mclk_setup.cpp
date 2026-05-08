#include	"includes.h"

/*==========================================================================
FUNCTION:		Vecload()
				
DESCRIPTION		run the operator pop up panels and load the pds datasheet

CREATED: 		09/19/02, L. Ziegler	
				
STATUS: 		
===========================================================================*/
void Vecload()
{

	if ( dpinvecload( GetTestMainVariable(VEC_FILE) ) )
		etsMessageBox("Could Not Initialize Vector File !!", MB_OK | MB_ICONSTOP);
}	// End of Vecload()


/*==========================================================================
FUNCTION:		Setup_Dpin()
				
DESCRIPTION		The purpose of this function is to load the vector file
				and setup all the associated timing

CREATED: 		10/31/06, Joe Butland
				
===========================================================================*/
void Setup_Dpin()
{
	int		clock_channel,
			dss_divider;

	dss_divider = MASTER_CLOCK_FREQ_50MHZ/1000000;  

	// set the master clock 
	mcuset(MCU_MAIN, 25.0);

	// Set the rest of the clock channels to the default 1 MHz
	for( clock_channel=MCU_CH0; clock_channel<=MCU_CH15; clock_channel++)
		mcumode( clock_channel, MCU_CLK, int(MASTER_CLOCK_FREQ_50MHZ / 1000000), MCU_CLKA, MCU_TRIGNORMAL, 0.0 );

	// ch0 100KHz for AWG Patterns
	mcumode( MCU_CH0, MCU_CLK, int(MASTER_CLOCK_FREQ_50MHZ / 100000), MCU_CLKA, MCU_TRIGNORMAL, 0.0 );
	
	// ch1 100KHz for HCM Patterns 1kHz
	mcumode( MCU_CH1, MCU_CLK, 50000, MCU_CLKB, MCU_TRIGNORMAL, 0.0 );

	// ch8 10MHz for CS transients
	mcumode( MCU_CH8, MCU_CLK, int(MASTER_CLOCK_FREQ_50MHZ / FREQ_10MHZ), MCU_CLKA, MCU_TRIGNORMAL, 0.0 );
	// Use the MAIN Freq source to clock the Digital
	mcuclksource( MCU_CLKA, MCU_50MHZ );		
	mcuclksource( MCU_CLKB, MCU_MAIN );

	/////////////////////////////////////////////////////////////////////////////
	//	Serial Write \ Read for Misc Functions
	////////////////////////////////////////////////////////////////////////////
	// Setup to default frequency of the digital clocks
	dss_divider = (int)(MASTER_CLOCK_FREQ_50MHZ/(FREQ_10MHZ));
	dpinperiod( dss_divider );

	dpintimeset( DP1_STR,	"Load_Customer_Registers",	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( DP2_SCK,	"Load_Customer_Registers",	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_RO, 30,					80,					DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( DP3_SDI,	"Load_Customer_Registers",	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpinlevel (	DP1_STR,	"Load_Customer_Registers",	DIG_HI, DIG_LO, RCV_HI, RCV_LO, MS_ALL );	// Set the digital drive levels & receiver thresholds
	dpinlevel (	DP2_SCK,	"Load_Customer_Registers",	DIG_HI, DIG_LO, RCV_HI, RCV_LO, MS_ALL );	// Set the digital drive levels & receiver thresholds
	dpinlevel (	DP3_SDI,	"Load_Customer_Registers",	DIG_HI, DIG_LO, RCV_HI, RCV_LO, MS_ALL );	// Set the digital drive levels & receiver thresholds

	//dpintimeset( DP1_STR,	"Load_Customer_Registers_5V",	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	//dpintimeset( DP2_SCK,	"Load_Customer_Registers_5V",	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_RO, 30,					80,					DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	//dpintimeset( DP3_SDI,	"Load_Customer_Registers_5V",	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	//dpinlevel (	DP1_STR,	"Load_Customer_Registers_5V",	DIG_HI, DIG_LO, RCV_HI, RCV_LO, MS_ALL );	// Set the digital drive levels & receiver thresholds
	//dpinlevel (	DP2_SCK,	"Load_Customer_Registers_5V",	DIG_HI, DIG_LO, RCV_HI, RCV_LO, MS_ALL );	// Set the digital drive levels & receiver thresholds
	//dpinlevel (	DP3_SDI,	"Load_Customer_Registers_5V",	DIG_HI, DIG_LO, RCV_HI, RCV_LO, MS_ALL );	// Set the digital drive levels & receiver thresholds

	dpintimeset( DP1_STR,	"load_serial_16",	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( DP2_SCK,	"load_serial_16",	"DefaultTimesetIn", DPIN_TS_PCNT, DPIN_RO, 30,					80,					DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( DP3_SDI,	"load_serial_16",	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpinlevel (	DP1_STR,	"load_serial_16",	DIG_HI, DIG_LO, RCV_HI, RCV_LO, MS_ALL );	// Set the digital drive levels & receiver thresholds
	dpinlevel (	DP2_SCK,	"load_serial_16",	DIG_HI, DIG_LO, RCV_HI, RCV_LO, MS_ALL );	// Set the digital drive levels & receiver thresholds
	dpinlevel (	DP3_SDI,	"load_serial_16",	DIG_HI, DIG_LO, RCV_HI, RCV_LO, MS_ALL );	// Set the digital drive levels & receiver thresholds
	
	dpintimeset( DP1_STR,	"load_serial_16_5V",	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( DP2_SCK,	"load_serial_16_5V",	"DefaultTimesetIn", DPIN_TS_PCNT, DPIN_RO, 30,					80,					DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( DP3_SDI,	"load_serial_16_5V",	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpinlevel (	DP1_STR,	"load_serial_16_5V",	5.0, DIG_LO, RCV_HI, RCV_LO, MS_ALL );	// Set the digital drive levels & receiver thresholds
	dpinlevel (	DP2_SCK,	"load_serial_16_5V",	5.0, DIG_LO, RCV_HI, RCV_LO, MS_ALL );	// Set the digital drive levels & receiver thresholds
	dpinlevel (	DP3_SDI,	"load_serial_16_5V",	5.0, DIG_LO, RCV_HI, RCV_LO, MS_ALL );	// Set the digital drive levels & receiver thresholds


	dpintimeset( DP1_STR,	"Vreg_Load",	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( DP2_SCK,	"Vreg_Load",	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_RO, 30,					80,					DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( DP3_SDI,	"Vreg_Load",	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpinlevel (	DP1_STR,	"Vreg_Load",	DIG_HI, DIG_LO, RCV_HI, RCV_LO, MS_ALL );	// Set the digital drive levels & receiver thresholds
	dpinlevel (	DP2_SCK,	"Vreg_Load",	DIG_HI, DIG_LO, RCV_HI, RCV_LO, MS_ALL );	// Set the digital drive levels & receiver thresholds
	dpinlevel (	DP3_SDI,	"Vreg_Load",	DIG_HI, DIG_LO, RCV_HI, RCV_LO, MS_ALL );	// Set the digital drive levels & receiver thresholds
	
	//dpintimeset( DP1_STR,	"Vreg_Load_5V",	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	//dpintimeset( DP2_SCK,	"Vreg_Load_5V",	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_RO, 30,					80,					DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	//dpintimeset( DP3_SDI,	"Vreg_Load_5V",	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	//dpinlevel (	DP1_STR,	"Vreg_Load_5V",	DIG_HI, DIG_LO, RCV_HI, RCV_LO, MS_ALL );	// Set the digital drive levels & receiver thresholds
	//dpinlevel (	DP2_SCK,	"Vreg_Load_5V",	DIG_HI, DIG_LO, RCV_HI, RCV_LO, MS_ALL );	// Set the digital drive levels & receiver thresholds
	//dpinlevel (	DP3_SDI,	"Vreg_Load_5V",	DIG_HI, DIG_LO, RCV_HI, RCV_LO, MS_ALL );	// Set the digital drive levels & receiver thresholds

	dpintimeset( DP1_STR,	"mask_all_faults",	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( DP2_SCK,	"mask_all_faults",	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_RO, 30,					80,					DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( DP3_SDI,	"mask_all_faults",	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpinlevel (	DP1_STR,	"mask_all_faults",	DIG_HI, DIG_LO, RCV_HI, RCV_LO, MS_ALL );	// Set the digital drive levels & receiver thresholds
	dpinlevel (	DP2_SCK,	"mask_all_faults",	DIG_HI, DIG_LO, RCV_HI, RCV_LO, MS_ALL );	// Set the digital drive levels & receiver thresholds
	dpinlevel (	DP3_SDI,	"mask_all_faults",	DIG_HI, DIG_LO, RCV_HI, RCV_LO, MS_ALL );	// Set the digital drive levels & receiver thresholds

	dpintimeset( DP5_EN	,	"DIAG_reset",	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( DP6_HA	,	"DIAG_reset",	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( DP7_LA	,	"DIAG_reset",	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( DP8_HB	,	"DIAG_reset",	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( DP9_LB	,	"DIAG_reset",	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( DP10_HC,	"DIAG_reset",	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( DP11_LC,	"DIAG_reset",	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpinlevel (	DP5_EN	,	"DIAG_reset",	DIG_HI, DIG_LO, RCV_HI, RCV_LO, MS_ALL );	// Set the digital drive levels & receiver thresholds
	dpinlevel (	DP6_HA	,	"DIAG_reset",	DIG_HI, DIG_LO, RCV_HI, RCV_LO, MS_ALL );	// Set the digital drive levels & receiver thresholds
	dpinlevel (	DP7_LA	,	"DIAG_reset",	DIG_HI, DIG_LO, RCV_HI, RCV_LO, MS_ALL );	// Set the digital drive levels & receiver thresholds
	dpinlevel (	DP8_HB	,	"DIAG_reset",	DIG_HI, DIG_LO, RCV_HI, RCV_LO, MS_ALL );	// Set the digital drive levels & receiver thresholds
	dpinlevel (	DP9_LB	,	"DIAG_reset",	DIG_HI, DIG_LO, RCV_HI, RCV_LO, MS_ALL );	// Set the digital drive levels & receiver thresholds
	dpinlevel (	DP10_HC,	"DIAG_reset",	DIG_HI, DIG_LO, RCV_HI, RCV_LO, MS_ALL );	// Set the digital drive levels & receiver thresholds
	dpinlevel (	DP11_LC,	"DIAG_reset",	DIG_HI, DIG_LO, RCV_HI, RCV_LO, MS_ALL );	// Set the digital drive levels & receiver thresholds

	dpintimeset( DP12_RST,	"Resetn_Rising",	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpinlevel (	DP12_RST,	"Resetn_Rising",	DIG_HI, DIG_LO, RCV_HI, RCV_LO, MS_ALL );	// Set the digital drive levels & receiver thresholds
	dpintimeset( DP5_EN,	"Resetn_Rising",	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpinlevel (	DP5_EN,	"Resetn_Rising",	DIG_HI, DIG_LO, RCV_HI, RCV_LO, MS_ALL );	// Set the digital drive levels & receiver thresholds
	dpintimeset( DP11_LC,	"Resetn_Rising",	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpinlevel (	DP11_LC,	"Resetn_Rising",	DIG_HI, DIG_LO, RCV_HI, RCV_LO, MS_ALL );	// Set the digital drive levels & receiver thresholds

	dpintimeset( DP6_HA	,	"Rdson1",	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( DP7_LA	,	"Rdson1",	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( DP8_HB	,	"Rdson1",	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( DP9_LB	,	"Rdson1",	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( DP10_HC,	"Rdson1",	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( DP11_LC,	"Rdson1",	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpinlevel (	DP6_HA	,	"Rdson1",	DIG_HI, DIG_LO, RCV_HI, RCV_LO, MS_ALL );	// Set the digital drive levels & receiver thresholds
	dpinlevel (	DP7_LA	,	"Rdson1",	DIG_HI, DIG_LO, RCV_HI, RCV_LO, MS_ALL );	// Set the digital drive levels & receiver thresholds
	dpinlevel (	DP8_HB	,	"Rdson1",	DIG_HI, DIG_LO, RCV_HI, RCV_LO, MS_ALL );	// Set the digital drive levels & receiver thresholds
	dpinlevel (	DP9_LB	,	"Rdson1",	DIG_HI, DIG_LO, RCV_HI, RCV_LO, MS_ALL );	// Set the digital drive levels & receiver thresholds
	dpinlevel (	DP10_HC,	"Rdson1",	DIG_HI, DIG_LO, RCV_HI, RCV_LO, MS_ALL );	// Set the digital drive levels & receiver thresholds
	dpinlevel (	DP11_LC,	"Rdson1",	DIG_HI, DIG_LO, RCV_HI, RCV_LO, MS_ALL );	// Set the digital drive levels & receiver thresholds
	
	dpintimeset( DP6_HA	,	"Rdson2",	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( DP7_LA	,	"Rdson2",	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( DP8_HB	,	"Rdson2",	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( DP9_LB	,	"Rdson2",	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( DP10_HC,	"Rdson2",	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( DP11_LC,	"Rdson2",	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpinlevel (	DP6_HA	,	"Rdson2",	DIG_HI, DIG_LO, RCV_HI, RCV_LO, MS_ALL );	// Set the digital drive levels & receiver thresholds
	dpinlevel (	DP7_LA	,	"Rdson2",	DIG_HI, DIG_LO, RCV_HI, RCV_LO, MS_ALL );	// Set the digital drive levels & receiver thresholds
	dpinlevel (	DP8_HB	,	"Rdson2",	DIG_HI, DIG_LO, RCV_HI, RCV_LO, MS_ALL );	// Set the digital drive levels & receiver thresholds
	dpinlevel (	DP9_LB	,	"Rdson2",	DIG_HI, DIG_LO, RCV_HI, RCV_LO, MS_ALL );	// Set the digital drive levels & receiver thresholds
	dpinlevel (	DP10_HC,	"Rdson2",	DIG_HI, DIG_LO, RCV_HI, RCV_LO, MS_ALL );	// Set the digital drive levels & receiver thresholds
	dpinlevel (	DP11_LC,	"Rdson2",	DIG_HI, DIG_LO, RCV_HI, RCV_LO, MS_ALL );	// Set the digital drive levels & receiver thresholds

	dpintimeset( DP12_RST,	"DIAG_reset",	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpinlevel (	DP12_RST,	"DIAG_reset",	DIG_HI, DIG_LO, RCV_HI, RCV_LO, MS_ALL );	// Set the digital drive levels & receiver thresholds
	dpintimeset( DP0_DIAG,	"DIAG_reset",	"DefaultTimesetOut", DPIN_TS_NORMAL,	DPIN_NR,	90,				DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL);
	dpinlevel (	DP0_DIAG,	"DIAG_reset",	DIG_HI, DIG_LO, RCV_HI, RCV_LO, MS_ALL );	// Set the digital drive levels & receiver thresholds

	dpintimeset( DP1_STR,	"TestModeKey",	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( DP2_SCK,	"TestModeKey",	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_RO, 30,					80,					DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( DP3_SDI,	"TestModeKey",	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpinlevel (	DP1_STR,	"TestModeKey",	DIG_HI, DIG_LO, RCV_HI, RCV_LO, MS_ALL );	// Set the digital drive levels & receiver thresholds
	dpinlevel (	DP2_SCK,	"TestModeKey",	DIG_HI, DIG_LO, RCV_HI, RCV_LO, MS_ALL );	// Set the digital drive levels & receiver thresholds
	dpinlevel ( DP3_SDI,	"TestModeKey",	DIG_HI, DIG_LO, RCV_HI, RCV_LO, MS_ALL );	// Set the digital drive levels & receiver thresholds

	dpintimeset( DP12_RST,	"ResetPulse",	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpinlevel (	DP12_RST,	"ResetPulse",	DIG_HI, DIG_LO, RCV_HI, RCV_LO, MS_ALL );	// Set the digital drive levels & receiver thresholds

	/*if( location == PACKAGETEST )
	{*/
		dpintimeset( DP1_STR,	"read_serial_16",	"DefaultTimesetIn", DPIN_TS_NORMAL,		DPIN_NF,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
		dpintimeset( DP2_SCK,	"read_serial_16",	"DefaultTimesetIn", DPIN_TS_NORMAL,		DPIN_RO,	30/**2*/,				80/**2*/,					DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
		dpintimeset( DP3_SDI,	"read_serial_16",	"DefaultTimesetIn", DPIN_TS_NORMAL,		DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
		dpintimeset( DP4_SDO,	"read_serial_16",	"DefaultTimesetOut", DPIN_TS_NORMAL,	DPIN_NR,	99/**2*/,				DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL);

		dpintimeset( DP1_STR,	"read_status_16",	"DefaultTimesetIn", DPIN_TS_NORMAL,		DPIN_NF,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
		dpintimeset( DP2_SCK,	"read_status_16",	"DefaultTimesetIn", DPIN_TS_NORMAL,		DPIN_RO,	30/**2*/,				80/**2*/,					DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
		dpintimeset( DP3_SDI,	"read_status_16",	"DefaultTimesetIn", DPIN_TS_NORMAL,		DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
		dpintimeset( DP4_SDO,	"read_status_16",	"DefaultTimesetOut", DPIN_TS_NORMAL,	DPIN_NR,	99/**2*/,				DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL);

		dpintimeset( DP1_STR,	"read_serial_16x4",	"DefaultTimesetIn", DPIN_TS_NORMAL,		DPIN_NF,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
		dpintimeset( DP2_SCK,	"read_serial_16x4",	"DefaultTimesetIn", DPIN_TS_NORMAL,		DPIN_RO,	30/**2*/,				80/**2*/,					DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
		dpintimeset( DP3_SDI,	"read_serial_16x4",	"DefaultTimesetIn", DPIN_TS_NORMAL,		DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
		dpintimeset( DP4_SDO,	"read_serial_16x4",	"DefaultTimesetOut", DPIN_TS_NORMAL,	DPIN_NR,	99/**2*/,				DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL);

		dpintimeset( DP1_STR,	"read_serial_16x4x16",	"DefaultTimesetIn", DPIN_TS_NORMAL,		DPIN_NF,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
		dpintimeset( DP2_SCK,	"read_serial_16x4x16",	"DefaultTimesetIn", DPIN_TS_NORMAL,		DPIN_RO,	20/**2*/,				70/**2*/,					DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
		dpintimeset( DP3_SDI,	"read_serial_16x4x16",	"DefaultTimesetIn", DPIN_TS_NORMAL,		DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
		dpintimeset( DP4_SDO,	"read_serial_16x4x16",	"DefaultTimesetOut", DPIN_TS_NORMAL,	DPIN_NR,	99/**2*/,				DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL);
		
		dpintimeset( DP1_STR,	"SPI_Timing",	"TS_IN_1",		DPIN_TS_NORMAL,		DPIN_NF,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
		dpintimeset( DP2_SCK,	"SPI_Timing",	"TS_IN_1",		DPIN_TS_NORMAL,		DPIN_RO,	20,					70,					DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
		dpintimeset( DP2_SCK,	"SPI_Timing",	"TS_IN_2",		DPIN_TS_NORMAL,		DPIN_RO,	30,					80,					DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
		dpintimeset( DP3_SDI,	"SPI_Timing",	"TS_IN_1",		DPIN_TS_NORMAL,		DPIN_CS,	55,					80,					DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
		dpintimeset( DP3_SDI,	"SPI_Timing",	"TS_IN_2",		DPIN_TS_NORMAL,		DPIN_CS,	65,					90,					DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
		dpintimeset( DP4_SDO,	"SPI_Timing",	"TS_OUT_1",		DPIN_TS_NORMAL,		DPIN_NR,	87,					DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
		dpintimeset( DP4_SDO,	"SPI_Timing",	"TS_OUT_2",		DPIN_TS_NORMAL,		DPIN_NR,	67,					DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );

		dpintimeset( DP1_STR,	"SPI_Timing_H_I",	"TS_IN_1",		DPIN_TS_NORMAL,		DPIN_NF,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
		dpintimeset( DP2_SCK,	"SPI_Timing_H_I",	"TS_IN_1",		DPIN_TS_NORMAL,		DPIN_RO,	20,					70,					DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
		dpintimeset( DP2_SCK,	"SPI_Timing_H_I",	"TS_IN_2",		DPIN_TS_NORMAL,		DPIN_RO,	30,					80,					DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
		dpintimeset( DP3_SDI,	"SPI_Timing_H_I",	"TS_IN_1",		DPIN_TS_NORMAL,		DPIN_NF,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,					DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
		dpintimeset( DP3_SDI,	"SPI_Timing_H_I",	"TS_IN_2",		DPIN_TS_NORMAL,		DPIN_NF,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,					DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
		dpintimeset( DP4_SDO,	"SPI_Timing_H_I",	"TS_OUT_1",		DPIN_TS_NORMAL,		DPIN_NR,	87,					DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
		dpintimeset( DP4_SDO,	"SPI_Timing_H_I",	"TS_OUT_2",		DPIN_TS_NORMAL,		DPIN_NR,	67,					DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
		
		dpintimeset( DP1_STR,	"SPI_Timing_H_I_2",	"TS_IN_1",		DPIN_TS_NORMAL,		DPIN_NF,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
		dpintimeset( DP2_SCK,	"SPI_Timing_H_I_2",	"TS_IN_1",		DPIN_TS_NORMAL,		DPIN_RO,	20,					70,					DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
		dpintimeset( DP2_SCK,	"SPI_Timing_H_I_2",	"TS_IN_2",		DPIN_TS_NORMAL,		DPIN_RO,	30,					80,					DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
		dpintimeset( DP3_SDI,	"SPI_Timing_H_I_2",	"TS_IN_1",		DPIN_TS_NORMAL,		DPIN_NF,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,					DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
		dpintimeset( DP3_SDI,	"SPI_Timing_H_I_2",	"TS_IN_2",		DPIN_TS_NORMAL,		DPIN_NF,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,					DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
		dpintimeset( DP4_SDO,	"SPI_Timing_H_I_2",	"TS_OUT_1",		DPIN_TS_NORMAL,		DPIN_NR,	87,					DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
		dpintimeset( DP4_SDO,	"SPI_Timing_H_I_2",	"TS_OUT_2",		DPIN_TS_NORMAL,		DPIN_NR,	67,					DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );



		dpintimeset( DP1_STR,	"VDD_UV_F",	"DefaultTimesetIn", DPIN_TS_NORMAL,		DPIN_NF,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
		dpintimeset( DP2_SCK,	"VDD_UV_F",	"DefaultTimesetIn", DPIN_TS_NORMAL,		DPIN_RO,	30/**2*/,				80/**2*/,					DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
		dpintimeset( DP3_SDI,	"VDD_UV_F",	"DefaultTimesetIn", DPIN_TS_NORMAL,		DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
		dpintimeset( DP4_SDO,	"VDD_UV_F",	"DefaultTimesetOut", DPIN_TS_NORMAL,	DPIN_NR,	99/**2*/,				DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL);

		dpintimeset( DP1_STR,	"VDD_UV_R",	"DefaultTimesetIn", DPIN_TS_NORMAL,		DPIN_NF,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
		dpintimeset( DP2_SCK,	"VDD_UV_R",	"DefaultTimesetIn", DPIN_TS_NORMAL,		DPIN_RO,	30/**2*/,				80/**2*/,					DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
		dpintimeset( DP3_SDI,	"VDD_UV_R",	"DefaultTimesetIn", DPIN_TS_NORMAL,		DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
		dpintimeset( DP4_SDO,	"VDD_UV_R",	"DefaultTimesetOut", DPIN_TS_NORMAL,	DPIN_NR,	99/**2*/,				DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL);

	/*}
	else if( (location == PROBETEST) && (PrbHardSelect==DIRECTDOCK_2637) )
	{
		dpintimeset( DP1_STR,	"read_serial_16",	"DefaultTimesetIn", DPIN_TS_NORMAL,		DPIN_NF,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
		dpintimeset( DP2_SCK,	"read_serial_16",	"DefaultTimesetIn", DPIN_TS_NORMAL,		DPIN_RO,	30*2,				80*2,				DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
		dpintimeset( DP3_SDI,	"read_serial_16",	"DefaultTimesetIn", DPIN_TS_NORMAL,		DPIN_NF,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
		dpintimeset( DP4_SDO,	"read_serial_16",	"DefaultTimesetOut", DPIN_TS_NORMAL,	DPIN_NR,	75*2,				DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL);

		dpintimeset( DP1_STR,	"read_status_16",	"DefaultTimesetIn", DPIN_TS_NORMAL,		DPIN_NF,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
		dpintimeset( DP2_SCK,	"read_status_16",	"DefaultTimesetIn", DPIN_TS_NORMAL,		DPIN_RO,	30*2,				80*2,				DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
		dpintimeset( DP3_SDI,	"read_status_16",	"DefaultTimesetIn", DPIN_TS_NORMAL,		DPIN_NF,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
		dpintimeset( DP4_SDO,	"read_status_16",	"DefaultTimesetOut", DPIN_TS_NORMAL,	DPIN_NR,	75*2,				DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL);

		dpintimeset( DP1_STR,	"read_serial_16x4",	"DefaultTimesetIn", DPIN_TS_NORMAL,		DPIN_NF,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
		dpintimeset( DP2_SCK,	"read_serial_16x4",	"DefaultTimesetIn", DPIN_TS_NORMAL,		DPIN_RO,	30*2,				80*2,				DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
		dpintimeset( DP3_SDI,	"read_serial_16x4",	"DefaultTimesetIn", DPIN_TS_NORMAL,		DPIN_NF,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
		dpintimeset( DP4_SDO,	"read_serial_16x4",	"DefaultTimesetOut", DPIN_TS_NORMAL,	DPIN_NR,	75*2,				DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL);

		dpintimeset( DP1_STR,	"read_serial_16x4x16",	"DefaultTimesetIn", DPIN_TS_NORMAL,		DPIN_NF,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
		dpintimeset( DP2_SCK,	"read_serial_16x4x16",	"DefaultTimesetIn", DPIN_TS_NORMAL,		DPIN_RO,	30*2,				80*2,					DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
		dpintimeset( DP3_SDI,	"read_serial_16x4x16",	"DefaultTimesetIn", DPIN_TS_NORMAL,		DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
		dpintimeset( DP4_SDO,	"read_serial_16x4x16",	"DefaultTimesetOut", DPIN_TS_NORMAL,	DPIN_NR,	99*2,				DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL);

	}
	else
	{
		dpintimeset( DP1_STR,	"read_serial_16",	"DefaultTimesetIn", DPIN_TS_NORMAL,		DPIN_NF,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
		dpintimeset( DP2_SCK,	"read_serial_16",	"DefaultTimesetIn", DPIN_TS_NORMAL,		DPIN_RO,	30*10,				80*10,				DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
		dpintimeset( DP3_SDI,	"read_serial_16",	"DefaultTimesetIn", DPIN_TS_NORMAL,		DPIN_NF,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
		dpintimeset( DP4_SDO,	"read_serial_16",	"DefaultTimesetOut", DPIN_TS_NORMAL,	DPIN_NR,	75*10,				DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL);

		dpintimeset( DP1_STR,	"read_status_16",	"DefaultTimesetIn", DPIN_TS_NORMAL,		DPIN_NF,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
		dpintimeset( DP2_SCK,	"read_status_16",	"DefaultTimesetIn", DPIN_TS_NORMAL,		DPIN_RO,	30*10,				80*10,				DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
		dpintimeset( DP3_SDI,	"read_status_16",	"DefaultTimesetIn", DPIN_TS_NORMAL,		DPIN_NF,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
		dpintimeset( DP4_SDO,	"read_status_16",	"DefaultTimesetOut", DPIN_TS_NORMAL,	DPIN_NR,	75*10,				DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL);

		dpintimeset( DP1_STR,	"read_serial_16x4",	"DefaultTimesetIn", DPIN_TS_NORMAL,		DPIN_NF,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
		dpintimeset( DP2_SCK,	"read_serial_16x4",	"DefaultTimesetIn", DPIN_TS_NORMAL,		DPIN_RO,	30*10,				80*10,				DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
		dpintimeset( DP3_SDI,	"read_serial_16x4",	"DefaultTimesetIn", DPIN_TS_NORMAL,		DPIN_NF,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
		dpintimeset( DP4_SDO,	"read_serial_16x4",	"DefaultTimesetOut", DPIN_TS_NORMAL,	DPIN_NR,	75*10,				DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL);

	}*/

	dpinlevel (  DP1_STR,	"read_serial_16",	DIG_HI, DIG_LO, RCV_HI_3, RCV_LO, MS_ALL );	// Set the digital drive levels & receiver thresholds
	dpinlevel (  DP2_SCK,	"read_serial_16",	DIG_HI, DIG_LO, RCV_HI_3, RCV_LO, MS_ALL );	// Set the digital drive levels & receiver thresholds
	dpinlevel (  DP3_SDI,	"read_serial_16",	DIG_HI, DIG_LO, RCV_HI_3, RCV_LO, MS_ALL );	// Set the digital drive levels & receiver thresholds
	dpinlevel (  DP4_SDO,	"read_serial_16",	DIG_HI, DIG_LO, RCV_HI_3, RCV_LO, MS_ALL);	// Set the digital drive levels & receiver thresholds

	dpinlevel (  DP1_STR,	"read_serial_16x4",	DIG_HI, DIG_LO, RCV_HI_3, RCV_LO, MS_ALL );	// Set the digital drive levels & receiver thresholds
	dpinlevel (  DP2_SCK,	"read_serial_16x4",	DIG_HI, DIG_LO, RCV_HI_3, RCV_LO, MS_ALL );	// Set the digital drive levels & receiver thresholds
	dpinlevel (  DP3_SDI,	"read_serial_16x4",	DIG_HI, DIG_LO, RCV_HI_3, RCV_LO, MS_ALL );	// Set the digital drive levels & receiver thresholds
	dpinlevel (  DP4_SDO,	"read_serial_16x4",	DIG_HI, DIG_LO, RCV_HI_3, RCV_LO, MS_ALL);	// Set the digital drive levels & receiver thresholds

	dpinlevel (  DP1_STR,	"read_serial_16x4x16",	DIG_HI, DIG_LO, RCV_HI_3, RCV_LO, MS_ALL );	// Set the digital drive levels & receiver thresholds
	dpinlevel (  DP2_SCK,	"read_serial_16x4x16",	DIG_HI, DIG_LO, RCV_HI_3, RCV_LO, MS_ALL );	// Set the digital drive levels & receiver thresholds
	dpinlevel (  DP3_SDI,	"read_serial_16x4x16",	DIG_HI, DIG_LO, RCV_HI_3, RCV_LO, MS_ALL );	// Set the digital drive levels & receiver thresholds
	dpinlevel (  DP4_SDO,	"read_serial_16x4x16",	DIG_HI, DIG_LO, RCV_HI_3, RCV_LO, MS_ALL);	// Set the digital drive levels & receiver thresholds
	
	dpinlevel (  DP1_STR,	"SPI_Timing",	DIG_HI, DIG_LO, RCV_HI_3, RCV_LO, MS_ALL );	// Set the digital drive levels & receiver thresholds
	dpinlevel (  DP2_SCK,	"SPI_Timing",	DIG_HI, DIG_LO, RCV_HI_3, RCV_LO, MS_ALL );	// Set the digital drive levels & receiver thresholds
	dpinlevel (  DP3_SDI,	"SPI_Timing",	DIG_HI, DIG_LO, RCV_HI_3, RCV_LO, MS_ALL );	// Set the digital drive levels & receiver thresholds
	dpinlevel (  DP4_SDO,	"SPI_Timing",	DIG_HI, DIG_LO, RCV_HI_3, RCV_LO, MS_ALL);	// Set the digital drive levels & receiver thresholds
	
	dpinlevel (  DP1_STR,	"SPI_Timing_H_I",	DIG_HI, DIG_LO, DIG_HI*0.5, DIG_HI*0.1, MS_ALL );	// Set the digital drive levels & receiver thresholds
	dpinlevel (  DP2_SCK,	"SPI_Timing_H_I",	DIG_HI, DIG_LO, DIG_HI*0.5, DIG_HI*0.1, MS_ALL );	// Set the digital drive levels & receiver thresholds
	dpinlevel (  DP3_SDI,	"SPI_Timing_H_I",	DIG_HI, DIG_LO, DIG_HI*0.5, DIG_HI*0.1, MS_ALL );	// Set the digital drive levels & receiver thresholds
	dpinlevel (  DP4_SDO,	"SPI_Timing_H_I",	DIG_HI, DIG_LO, DIG_HI_3*0.7, DIG_HI_3*0.1, MS_ALL);	// Set the digital drive levels & receiver thresholds
	
	dpinlevel (  DP1_STR,	"SPI_Timing_H_I_2",	DIG_HI, DIG_LO, DIG_HI*0.5, DIG_HI*0.1, MS_ALL );	// Set the digital drive levels & receiver thresholds
	dpinlevel (  DP2_SCK,	"SPI_Timing_H_I_2",	DIG_HI, DIG_LO, DIG_HI*0.5, DIG_HI*0.1, MS_ALL );	// Set the digital drive levels & receiver thresholds
	dpinlevel (  DP3_SDI,	"SPI_Timing_H_I_2",	DIG_HI, DIG_LO, DIG_HI*0.5, DIG_HI*0.1, MS_ALL );	// Set the digital drive levels & receiver thresholds
	dpinlevel (  DP4_SDO,	"SPI_Timing_H_I_2",	DIG_HI, DIG_LO, DIG_HI_3*0.7, DIG_HI_3*0.1, MS_ALL);	// Set the digital drive levels & receiver thresholds

	dpinlevel (  DP1_STR,	"read_status_16",	DIG_HI, DIG_LO, RCV_HI_3, RCV_LO, MS_ALL );	// Set the digital drive levels & receiver thresholds
	dpinlevel (  DP2_SCK,	"read_status_16",	DIG_HI, DIG_LO, RCV_HI_3, RCV_LO, MS_ALL );	// Set the digital drive levels & receiver thresholds
	dpinlevel (  DP3_SDI,	"read_status_16",	DIG_HI, DIG_LO, RCV_HI_3, RCV_LO, MS_ALL );	// Set the digital drive levels & receiver thresholds
	dpinlevel (  DP4_SDO,	"read_status_16",	DIG_HI, DIG_LO, RCV_HI_3, RCV_LO, MS_ALL);	// Set the digital drive levels & receiver thresholds

	dpinlevel (  DP1_STR,	"VDD_UV_F",	DIG_HI, DIG_LO, RCV_HI, RCV_LO, MS_ALL );	// Set the digital drive levels & receiver thresholds
	dpinlevel (  DP2_SCK,	"VDD_UV_F",	DIG_HI, DIG_LO, RCV_HI, RCV_LO, MS_ALL );	// Set the digital drive levels & receiver thresholds
	dpinlevel (  DP3_SDI,	"VDD_UV_F",	DIG_HI, DIG_LO, RCV_HI, RCV_LO, MS_ALL );	// Set the digital drive levels & receiver thresholds
	dpinlevel (  DP4_SDO,	"VDD_UV_F",	DIG_HI, DIG_LO, 0.7,	0.6, MS_ALL);	// Set the digital drive levels & receiver thresholds

	dpinlevel (  DP1_STR,	"VDD_UV_R",	DIG_HI, DIG_LO, RCV_HI, RCV_LO, MS_ALL );	// Set the digital drive levels & receiver thresholds
	dpinlevel (  DP2_SCK,	"VDD_UV_R",	DIG_HI, DIG_LO, RCV_HI, RCV_LO, MS_ALL );	// Set the digital drive levels & receiver thresholds
	dpinlevel (  DP3_SDI,	"VDD_UV_R",	DIG_HI, DIG_LO, RCV_HI, RCV_LO, MS_ALL );	// Set the digital drive levels & receiver thresholds
	dpinlevel (  DP4_SDO,	"VDD_UV_R",	DIG_HI, DIG_LO, 0.7,	0.6, MS_ALL);	// Set the digital drive levels & receiver thresholds

	dpintimeset( DP1_STR,	"PreBake_EEProg",	"DefaultTimesetIn", DPIN_TS_NORMAL,		DPIN_NF,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( DP2_SCK,	"PreBake_EEProg",	"DefaultTimesetIn", DPIN_TS_NORMAL,		DPIN_RO,	30/**10*/,					80/**10*/,					DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( DP3_SDI,	"PreBake_EEProg",	"DefaultTimesetIn", DPIN_TS_NORMAL,		DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( DP4_SDO,	"PreBake_EEProg",	"DefaultTimesetOut", DPIN_TS_NORMAL,	DPIN_NR,	99/**10*/,					DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL);
	dpinlevel (  DP1_STR,	"PreBake_EEProg",	DIG_HI, DIG_LO, RCV_HI, RCV_LO, MS_ALL );	// Set the digital drive levels & receiver thresholds
	dpinlevel (  DP2_SCK,	"PreBake_EEProg",	DIG_HI, DIG_LO, RCV_HI, RCV_LO, MS_ALL );	// Set the digital drive levels & receiver thresholds
	dpinlevel (  DP3_SDI,	"PreBake_EEProg",	DIG_HI, DIG_LO, RCV_HI, RCV_LO, MS_ALL );	// Set the digital drive levels & receiver thresholds
	dpinlevel (  DP4_SDO,	"PreBake_EEProg",	DIG_HI, DIG_LO, RCV_HI, RCV_LO, MS_ALL);	// Set the digital drive levels & receiver thresholds

	dpintimeset( DP1_STR,	"PostBake_Read_1s",	"DefaultTimesetIn", DPIN_TS_NORMAL,		DPIN_NF,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( DP2_SCK,	"PostBake_Read_1s",	"DefaultTimesetIn", DPIN_TS_NORMAL,		DPIN_RO,	30/**10*/,					80/**10*/,					DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( DP3_SDI,	"PostBake_Read_1s",	"DefaultTimesetIn", DPIN_TS_NORMAL,		DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( DP4_SDO,	"PostBake_Read_1s",	"DefaultTimesetOut", DPIN_TS_NORMAL,	DPIN_NR,	99/**10*/,					DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL);
	dpinlevel (  DP1_STR,	"PostBake_Read_1s",	DIG_HI, DIG_LO, RCV_HI, RCV_LO, MS_ALL );	// Set the digital drive levels & receiver thresholds
	dpinlevel (  DP2_SCK,	"PostBake_Read_1s",	DIG_HI, DIG_LO, RCV_HI, RCV_LO, MS_ALL );	// Set the digital drive levels & receiver thresholds
	dpinlevel (  DP3_SDI,	"PostBake_Read_1s",	DIG_HI, DIG_LO, RCV_HI, RCV_LO, MS_ALL );	// Set the digital drive levels & receiver thresholds
	dpinlevel (  DP4_SDO,	"PostBake_Read_1s",	DIG_HI, DIG_LO, RCV_HI, RCV_LO, MS_ALL);	// Set the digital drive levels & receiver thresholds

	dpintimeset( DP1_STR,	"BlockMode_Erase",	"DefaultTimesetIn", DPIN_TS_NORMAL,		DPIN_NF,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( DP2_SCK,	"BlockMode_Erase",	"DefaultTimesetIn", DPIN_TS_NORMAL,		DPIN_RO,	30/**10*/,					80/**10*/,					DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( DP3_SDI,	"BlockMode_Erase",	"DefaultTimesetIn", DPIN_TS_NORMAL,		DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( DP4_SDO,	"BlockMode_Erase",	"DefaultTimesetOut", DPIN_TS_NORMAL,	DPIN_NR,	99/**10*/,					DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL);
	dpinlevel (  DP1_STR,	"BlockMode_Erase",	DIG_HI, DIG_LO, RCV_HI, RCV_LO, MS_ALL );	// Set the digital drive levels & receiver thresholds
	dpinlevel (  DP2_SCK,	"BlockMode_Erase",	DIG_HI, DIG_LO, RCV_HI, RCV_LO, MS_ALL );	// Set the digital drive levels & receiver thresholds
	dpinlevel (  DP3_SDI,	"BlockMode_Erase",	DIG_HI, DIG_LO, RCV_HI, RCV_LO, MS_ALL );	// Set the digital drive levels & receiver thresholds
	dpinlevel (  DP4_SDO,	"BlockMode_Erase",	DIG_HI, DIG_LO, RCV_HI, RCV_LO, MS_ALL);	// Set the digital drive levels & receiver thresholds

	dpintimeset( DP6_HA,	"PHA_Rise",	"DefaultTimesetIn", DPIN_TS_NORMAL,		DPIN_NF,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( DP6_HA,	"PHA_Fall",	"DefaultTimesetIn", DPIN_TS_NORMAL,		DPIN_NF,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpinlevel (  DP6_HA,	"PHA_Rise",	DIG_HI, DIG_LO, RCV_HI, RCV_LO, MS_ALL );	// Set the digital drive levels & receiver thresholds
	dpinlevel (  DP6_HA,	"PHA_Fall",	DIG_HI, DIG_LO, RCV_HI, RCV_LO, MS_ALL );	// Set the digital drive levels & receiver thresholds

	dpintimeset(DP8_HB,	"PHB_Rise",	"DefaultTimesetIn", DPIN_TS_NORMAL,		DPIN_NF,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset(DP8_HB,	"PHB_Fall",	"DefaultTimesetIn", DPIN_TS_NORMAL,		DPIN_NF,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpinlevel ( DP8_HB,	"PHB_Rise",	DIG_HI, DIG_LO, RCV_HI, RCV_LO, MS_ALL );	// Set the digital drive levels & receiver thresholds
	dpinlevel ( DP8_HB,	"PHB_Fall",	DIG_HI, DIG_LO, RCV_HI, RCV_LO, MS_ALL );	// Set the digital drive levels & receiver thresholds

	dpintimeset( DP10_HC,	"PHC_Rise",	"DefaultTimesetIn", DPIN_TS_NORMAL,		DPIN_NF,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( DP10_HC,	"PHC_Fall",	"DefaultTimesetIn", DPIN_TS_NORMAL,		DPIN_NF,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpinlevel (  DP10_HC,	"PHC_Rise",	DIG_HI, DIG_LO, RCV_HI, RCV_LO, MS_ALL );	// Set the digital drive levels & receiver thresholds
	dpinlevel (  DP10_HC,	"PHC_Fall",	DIG_HI, DIG_LO, RCV_HI, RCV_LO, MS_ALL );	// Set the digital drive levels & receiver thresholds

	dpintimeset( DP7_LA,	"PLA_Rise",	"DefaultTimesetIn", DPIN_TS_NORMAL,		DPIN_NF,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( DP7_LA,	"PLA_Fall",	"DefaultTimesetIn", DPIN_TS_NORMAL,		DPIN_NF,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpinlevel (  DP7_LA,	"PLA_Rise",	DIG_HI, DIG_LO, RCV_HI, RCV_LO, MS_ALL );	// Set the digital drive levels & receiver thresholds
	dpinlevel (  DP7_LA,	"PLA_Fall",	DIG_HI, DIG_LO, RCV_HI, RCV_LO, MS_ALL );	// Set the digital drive levels & receiver thresholds

	dpintimeset(DP9_LB,	"PLB_Rise",	"DefaultTimesetIn", DPIN_TS_NORMAL,		DPIN_NF,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset(DP9_LB,	"PLB_Fall",	"DefaultTimesetIn", DPIN_TS_NORMAL,		DPIN_NF,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpinlevel ( DP9_LB,	"PLB_Rise",	DIG_HI, DIG_LO, RCV_HI, RCV_LO, MS_ALL );	// Set the digital drive levels & receiver thresholds
	dpinlevel ( DP9_LB,	"PLB_Fall",	DIG_HI, DIG_LO, RCV_HI, RCV_LO, MS_ALL );	// Set the digital drive levels & receiver thresholds

	dpintimeset( DP11_LC,	"PLC_Rise",	"DefaultTimesetIn", DPIN_TS_NORMAL,		DPIN_NF,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( DP11_LC,	"PLC_Fall",	"DefaultTimesetIn", DPIN_TS_NORMAL,		DPIN_NF,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpinlevel (  DP11_LC,	"PLC_Rise",	DIG_HI, DIG_LO, RCV_HI, RCV_LO, MS_ALL );	// Set the digital drive levels & receiver thresholds
	dpinlevel (  DP11_LC,	"PLC_Fall",	DIG_HI, DIG_LO, RCV_HI, RCV_LO, MS_ALL );	// Set the digital drive levels & receiver thresholds

	dpintimeset( DP13_GHX,	"PHA_Rise",	"DefaultTimesetOut", DPIN_TS_NORMAL,		DPIN_NR,	75*10, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( DP13_GHX,	"PHA_Fall",	"DefaultTimesetOut", DPIN_TS_NORMAL,		DPIN_NR,	75*10, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpinlevel (  DP13_GHX,	"PHA_Rise",	DIG_HI, DIG_LO, 0.8*(13.0/2.0),  0.15*(13.0/2.0), MS_ALL );	// Set the digital drive levels & receiver thresholds
	dpinlevel (  DP13_GHX,	"PHA_Fall",	DIG_HI, DIG_LO,  0.8*(13.0/2.0),  0.15*(13.0/2.0), MS_ALL );	// Set the digital drive levels & receiver thresholds
	
	dpintimeset( DP13_GHX,	"PHB_Rise",	"DefaultTimesetOut", DPIN_TS_NORMAL,		DPIN_NR,	75*10, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( DP13_GHX,	"PHB_Fall",	"DefaultTimesetOut", DPIN_TS_NORMAL,		DPIN_NR,	75*10, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpinlevel (  DP13_GHX,	"PHB_Rise",	DIG_HI, DIG_LO, 0.8*(13.0/2.0),  0.15*(13.0/2.0), MS_ALL );	// Set the digital drive levels & receiver thresholds
	dpinlevel (  DP13_GHX,	"PHB_Fall",	DIG_HI, DIG_LO,  0.8*(13.0/2.0),  0.15*(13.0/2.0), MS_ALL );	// Set the digital drive levels & receiver thresholds

	dpintimeset( DP13_GHX,	"PHC_Rise",	"DefaultTimesetOut", DPIN_TS_NORMAL,		DPIN_NR,	75*10, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( DP13_GHX,	"PHC_Fall",	"DefaultTimesetOut", DPIN_TS_NORMAL,		DPIN_NR,	75*10, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpinlevel (  DP13_GHX,	"PHC_Rise",	DIG_HI, DIG_LO, 0.8*(13.0/2.0),  0.15*(13.0/2.0), MS_ALL );	// Set the digital drive levels & receiver thresholds
	dpinlevel (  DP13_GHX,	"PHC_Fall",	DIG_HI, DIG_LO,  0.8*(13.0/2.0),  0.15*(13.0/2.0), MS_ALL );	// Set the digital drive levels & receiver thresholds

	dpintimeset( DP14_GLX_SBL,	"PLA_Rise",	"DefaultTimesetOut", DPIN_TS_NORMAL,		DPIN_NR,	75*10, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( DP14_GLX_SBL,	"PLA_Fall",	"DefaultTimesetOut", DPIN_TS_NORMAL,		DPIN_NR,	75*10, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpinlevel (  DP14_GLX_SBL,	"PLA_Rise",	DIG_HI, DIG_LO, 0.8*(13.0/2.0),  0.15*(13.0/2.0), MS_ALL );	// Set the digital drive levels & receiver thresholds
	dpinlevel (  DP14_GLX_SBL,	"PLA_Fall",	DIG_HI, DIG_LO,  0.8*(13.0/2.0),  0.15*(13.0/2.0), MS_ALL );	// Set the digital drive levels & receiver thresholds
	
	dpintimeset( DP14_GLX_SBL,	"PLB_Rise",	"DefaultTimesetOut", DPIN_TS_NORMAL,		DPIN_NR,	75*10, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( DP14_GLX_SBL,	"PLB_Fall",	"DefaultTimesetOut", DPIN_TS_NORMAL,		DPIN_NR,	75*10, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpinlevel (  DP14_GLX_SBL,	"PLB_Rise",	DIG_HI, DIG_LO, 0.8*(13.0/2.0),  0.15*(13.0/2.0), MS_ALL );	// Set the digital drive levels & receiver thresholds
	dpinlevel (  DP14_GLX_SBL,	"PLB_Fall",	DIG_HI, DIG_LO,  0.8*(13.0/2.0),  0.15*(13.0/2.0), MS_ALL );	// Set the digital drive levels & receiver thresholds

	dpintimeset( DP14_GLX_SBL,	"PLC_Rise",	"DefaultTimesetOut", DPIN_TS_NORMAL,		DPIN_NR,	75*10, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( DP14_GLX_SBL,	"PLC_Fall",	"DefaultTimesetOut", DPIN_TS_NORMAL,		DPIN_NR,	75*10, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpinlevel (  DP14_GLX_SBL,	"PLC_Rise",	DIG_HI, DIG_LO, 0.8*(13.0/2.0),  0.15*(13.0/2.0), MS_ALL );	// Set the digital drive levels & receiver thresholds
	dpinlevel (  DP14_GLX_SBL,	"PLC_Fall",	DIG_HI, DIG_LO,  0.8*(13.0/2.0),  0.15*(13.0/2.0), MS_ALL );	// Set the digital drive levels & receiver thresholds

	/////////////////////////////////////////////////////////////////////////////
	//	Setup DP0 as STG and STB strobe
	////////////////////////////////////////////////////////////////////////////
	dpintimeset( DP0_DIAG,	"STG_STB",	"DefaultTimesetOut", DPIN_TS_NORMAL,	DPIN_NR,	7500, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL);
	dpinlevel (  DP0_DIAG,	"STG_STB",	DIG_HI, DIG_LO, RCV_HI, RCV_LO, MS_ALL );	// Set the digital drive levels & receiver thresholds

	/////////////////////////////////////////////////////////////////////////////
	//	Setup DP15 as CS amp step input
	////////////////////////////////////////////////////////////////////////////
	dpintimeset( DP15_CSAMP_SDO2, "Diff recovery",	"DefaultTimesetIn", DPIN_TS_PCNT, DPIN_NF, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpinlevel("DP15_CSAMP_SDO2", "Diff recovery"	, 1.25, 0.0, DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL );	// Set the digital drive levels

	dpintimeset( DP15_CSAMP_SDO2, "Diff rise",	"DefaultTimesetIn", DPIN_TS_PCNT, DPIN_NF, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpinlevel("DP15_CSAMP_SDO2", "Diff rise"	, 0.1, 0.0, DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL );	// Set the digital drive levels

	dpintimeset( DP15_CSAMP_SDO2, "Diff fall",	"DefaultTimesetIn", DPIN_TS_PCNT, DPIN_NF, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpinlevel("DP15_CSAMP_SDO2", "Diff fall"	, 0.1, 0.0, DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL );	// Set the digital drive levels

	dpintimeset( DP15_CSAMP_SDO2, "CM recovery",	"DefaultTimesetIn", DPIN_TS_PCNT, DPIN_NF, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpinlevel("DP15_CSAMP_SDO2", "CM recovery"	, 0.25, -1, DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL );	// Set the digital drive levels

	dpintimeset( DP15_CSAMP_SDO2, "Slew rise",	"DefaultTimesetIn", DPIN_TS_PCNT, DPIN_NF, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpinlevel("DP15_CSAMP_SDO2", "Slew rise"	, 0.875, 0.0, DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL );	// Set the digital drive levels

	dpintimeset( DP15_CSAMP_SDO2, "Slew fall",	"DefaultTimesetIn", DPIN_TS_PCNT, DPIN_NF, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpinlevel("DP15_CSAMP_SDO2", "Slew fall"	, 0.875, 0.0, DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL );	// Set the digital drive levels
	
	
	/////////////////////////////////////////////////////////////////////////////
	//	Phase_XTalk
	////////////////////////////////////////////////////////////////////////////

	dpintimeset( DP13_GHX,		"Phase_XTalk",	"DefaultTimesetOut", DPIN_TS_NORMAL,	DPIN_NR,	19,		DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL);
	dpintimeset( DP14_GLX_SBL,		"Phase_XTalk",	"DefaultTimesetOut", DPIN_TS_NORMAL,	DPIN_NR,	19,		DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL);
	dpintimeset( DP15_CSAMP_SDO2,	"Phase_XTalk",	"DefaultTimesetOut", DPIN_TS_NORMAL,	DPIN_NR,	19,		DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL);
	dpinlevel (  DP13_GHX,		"Phase_XTalk",	DIG_HI, DIG_LO, RCV_HI, RCV_LO, MS_ALL);	// Set the digital drive levels & receiver thresholds
	dpinlevel (  DP14_GLX_SBL,		"Phase_XTalk",	DIG_HI, DIG_LO, RCV_HI, RCV_LO, MS_ALL);	// Set the digital drive levels & receiver thresholds
	dpinlevel (  DP15_CSAMP_SDO2,	"Phase_XTalk",	DIG_HI, DIG_LO, RCV_HI, RCV_LO, MS_ALL);	// Set the digital drive levels & receiver thresholds

	//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	//Scan Integrity
	//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	if( location == PACKAGETEST )
		dss_divider = (int)(MASTER_CLOCK_FREQ_50MHZ/(FREQ_5MHZ));	
	else
		dss_divider = (int)(MASTER_CLOCK_FREQ_50MHZ/(FREQ_1MHZ));	//need to back off for now, need to add a buffer to SDO	dpinperiod( dss_divider );

	//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	//Scan Integrity New
	//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	/*** Levels for label Scan_Integrity_new ***/
	dpinlevel ("DP1_STR", "Scan_Integrity_new", DIG_HI, DIG_LO, DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL);
	dpinlevel ("DP2_SCK", "Scan_Integrity_new", DIG_HI, DIG_LO, DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL);
	dpinlevel ("DP14_GLX_SBL", "Scan_Integrity_new", DIG_HI, DIG_LO, DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL);
	dpinlevel ("DP3_SDI", "Scan_Integrity_new", DIG_HI, DIG_LO, DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL);
	dpinlevel ("DP4_SDO", "Scan_Integrity_new", DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, 2.4, 0.8, MS_ALL);
	dpinlevel ("DP15_CSAMP_SDO2", "Scan_Integrity_new", DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, 2.4, 0.8, MS_ALL);

	/*** Timesets declaration for label 'Scan_Integrity_new' pin 'DP14_GLX_SBL' ***/
	// This timeset generated using following waveforms:
	//     WFT: 'scan_cycle_TM_2', WFC: '0'; WFT: 'scan_cycle_TM_2', WFC: '1'; WFT: 'scan_cycle_TM_2', WFC: 'Z'; WFT: 'test_cycle', WFC: '0'
	dpintimeset ("DP14_GLX_SBL", "Scan_Integrity_new", "scan_cycle_TM_2_test_cycle_In", DPIN_TS_NORMAL, DPIN_NR, 0,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);

	/*** Timesets declaration for label 'Scan_Integrity_new' pin 'DP2_SCK' ***/
	// This timeset generated using following waveforms:
	//     WFT: 'scan_cycle_TM_2', WFC: 'R'; WFT: 'test_cycle', WFC: '0'
	dpintimeset ("DP2_SCK", "Scan_Integrity_new", "scan_cycle_TM_2_test_cycle_In", DPIN_TS_NORMAL, DPIN_RZ, 50,75,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);

	/*** Timesets declaration for label 'Scan_Integrity_new' pin 'DP3_SDI' ***/
	// This timeset generated using following waveforms:
	//     WFT: 'scan_cycle_TM_2', WFC: '0'; WFT: 'scan_cycle_TM_2', WFC: '1'; WFT: 'scan_cycle_TM_2', WFC: 'Z'; WFT: 'test_cycle', WFC: '0'
	dpintimeset ("DP3_SDI", "Scan_Integrity_new", "scan_cycle_TM_2_test_cycle_In", DPIN_TS_NORMAL, DPIN_NR, 0,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);

	/*** Timesets declaration for label 'Scan_Integrity_new' pin 'DP1_STR' ***/
	// This timeset generated using following waveforms:
	//     WFT: 'scan_cycle_TM_2', WFC: '1'; WFT: 'test_cycle', WFC: '1'
	dpintimeset ("DP1_STR", "Scan_Integrity_new", "scan_cycle_TM_2_test_cycle_In", DPIN_TS_NORMAL, DPIN_NR, 0,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);

	/*** Timesets declaration for label 'Scan_Integrity_new' pin 'DP15_CSAMP_SDO2' ***/
	// This timeset generated using following waveforms:
	//     WFT: 'scan_cycle_TM_2', WFC: 'H'; WFT: 'scan_cycle_TM_2', WFC: 'L'; WFT: 'scan_cycle_TM_2', WFC: 'X'; WFT: 'test_cycle', WFC: 'X'
	dpintimeset ("DP15_CSAMP_SDO2", "Scan_Integrity_new", "scan_cycle_TM_2_test_cycle_Out", DPIN_TS_NORMAL, DPIN_NR, 40,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);

	/*** Timesets declaration for label 'Scan_Integrity_new' pin 'DP4_SDO' ***/
	// This timeset generated using following waveforms:
	//     WFT: 'scan_cycle_TM_2', WFC: 'H'; WFT: 'scan_cycle_TM_2', WFC: 'L'; WFT: 'scan_cycle_TM_2', WFC: 'X'; WFT: 'test_cycle', WFC: 'X'
	dpintimeset ("DP4_SDO", "Scan_Integrity_new", "scan_cycle_TM_2_test_cycle_Out", DPIN_TS_NORMAL, DPIN_NR, 40,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);

	//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	//Scan Static New
	//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	/*** Levels for label Scan_Static_New ***/
	dpinlevel ("DP1_STR", "Scan_Static_New", 3.3, 0, DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL);
	dpinlevel ("DP2_SCK", "Scan_Static_New", 3.3, 0, DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL);
	dpinlevel ("DP14_GLX_SBL", "Scan_Static_New", 3.3, 0, DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL);
	dpinlevel ("DP3_SDI", "Scan_Static_New", 3.3, 0, DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL);
	dpinlevel ("DP4_SDO", "Scan_Static_New", DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, 1.5, 0.8, MS_ALL);
	dpinlevel ("DP15_CSAMP_SDO2", "Scan_Static_New", DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, 2.4, 0.8, MS_ALL);

	/*** Timesets declaration for label 'Scan_Static_New' pin 'DP14_GLX_SBL' ***/
	// This timeset generated using following waveforms:
	//     WFT: 'scan_cycle_TM_2', WFC: '0'; WFT: 'scan_cycle_TM_2', WFC: '1'; WFT: 'scan_cycle_TM_2', WFC: 'Z'; WFT: 'test_cycle', WFC: '0'; WFT: 'test_cycle', WFC: '1'
	dpintimeset ("DP14_GLX_SBL", "Scan_Static_New", "scan_cycle_TM_2_test_cycle_In", DPIN_TS_NORMAL, DPIN_NR, 0,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);

	/*** Timesets declaration for label 'Scan_Static_New' pin 'DP2_SCK' ***/
	// This timeset generated using following waveforms:
	//     WFT: 'scan_cycle_TM_2', WFC: 'R'; WFT: 'test_cycle', WFC: '0'; WFT: 'test_cycle', WFC: 'R'
	dpintimeset ("DP2_SCK", "Scan_Static_New", "scan_cycle_TM_2_test_cycle_In", DPIN_TS_NORMAL, DPIN_RZ, 50,75,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);

	/*** Timesets declaration for label 'Scan_Static_New' pin 'DP3_SDI' ***/
	// This timeset generated using following waveforms:
	//     WFT: 'scan_cycle_TM_2', WFC: '0'; WFT: 'scan_cycle_TM_2', WFC: '1'; WFT: 'scan_cycle_TM_2', WFC: 'Z'; WFT: 'test_cycle', WFC: '0'; WFT: 'test_cycle', WFC: '1'
	dpintimeset ("DP3_SDI", "Scan_Static_New", "scan_cycle_TM_2_test_cycle_In", DPIN_TS_NORMAL, DPIN_NR, 0,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);

	/*** Timesets declaration for label 'Scan_Static_New' pin 'DP1_STR' ***/
	// This timeset generated using following waveforms:
	//     WFT: 'scan_cycle_TM_2', WFC: '1'; WFT: 'test_cycle', WFC: '0'; WFT: 'test_cycle', WFC: '1'
	dpintimeset ("DP1_STR", "Scan_Static_New", "scan_cycle_TM_2_test_cycle_In", DPIN_TS_NORMAL, DPIN_NR, 0,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);

	/*** Timesets declaration for label 'Scan_Static_New' pin 'DP15_CSAMP_SDO2' ***/
	// This timeset generated using following waveforms:
	//     WFT: 'scan_cycle_TM_2', WFC: 'H'; WFT: 'scan_cycle_TM_2', WFC: 'L'; WFT: 'scan_cycle_TM_2', WFC: 'X'; WFT: 'test_cycle', WFC: 'H'; WFT: 'test_cycle', WFC: 'L'; WFT: 'test_cycle', WFC: 'X'
	dpintimeset ("DP15_CSAMP_SDO2", "Scan_Static_New", "scan_cycle_TM_2_test_cycle_Out", DPIN_TS_NORMAL, DPIN_NR, 45,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);

	/*** Timesets declaration for label 'Scan_Static_New' pin 'DP4_SDO' ***/
	// This timeset generated using following waveforms:
	//     WFT: 'scan_cycle_TM_2', WFC: 'H'; WFT: 'scan_cycle_TM_2', WFC: 'L'; WFT: 'scan_cycle_TM_2', WFC: 'X'; WFT: 'test_cycle', WFC: 'H'; WFT: 'test_cycle', WFC: 'L'; WFT: 'test_cycle', WFC: 'X'
	dpintimeset ("DP4_SDO", "Scan_Static_New", "scan_cycle_TM_2_test_cycle_Out", DPIN_TS_NORMAL, DPIN_NR, 45,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);

	// Phase prop delay start trigger
	dpintimeset( DP0_DIAG,	"Phase_Prop_Delay_trig", "DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpinlevel  ( DP0_DIAG, "Phase_Prop_Delay_trig",	DIG_HI, DIG_LO, 2.0, 0.8, MS_ALL );	// Set the digital drive levels & receiver thresholds

	/////////////////////////////////////////////////////////////////////////////////////
	//Dead Time Tests
	/////////////////////////////////////////////////////////////////////////////////////
	char *Idead_pat[] = { "DT_GHAoff_GLAon", "DT_GLAoff_GHAon", "DT_GHBoff_GLBon", "DT_GLBoff_GHBon", "DT_GHCoff_GLCon", "DT_GLCoff_GHCon" };
	for ( int idx=0; idx<6; idx++)
	{
		//Dead Time Tests
		dpintimeset( DP6_HA , Idead_pat[idx], "DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
		dpintimeset( DP7_LA , Idead_pat[idx], "DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
		dpintimeset( DP8_HB , Idead_pat[idx], "DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
		dpintimeset( DP9_LB , Idead_pat[idx], "DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
		dpintimeset( DP10_HC , Idead_pat[idx], "DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
		dpintimeset( DP11_LC , Idead_pat[idx], "DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );

		dpinlevel(	DP6_HA,	 Idead_pat[idx], DIG_HI, DIG_LO, RCV_HI, RCV_LO, MS_ALL );
		dpinlevel(	DP7_LA,	 Idead_pat[idx], DIG_HI, DIG_LO, RCV_HI, RCV_LO, MS_ALL );
		dpinlevel(	DP8_HB,	 Idead_pat[idx], DIG_HI, DIG_LO, RCV_HI, RCV_LO, MS_ALL );
		dpinlevel(	DP9_LB,	 Idead_pat[idx], DIG_HI, DIG_LO, RCV_HI, RCV_LO, MS_ALL );
		dpinlevel(	DP10_HC, Idead_pat[idx], DIG_HI, DIG_LO, RCV_HI, RCV_LO, MS_ALL );
		dpinlevel(	DP11_LC, Idead_pat[idx], DIG_HI, DIG_LO, RCV_HI, RCV_LO, MS_ALL );
	}

	// Sense amp calibration time
	dpintimeset( DP1_STR, "Sense_1_3_calibration_time",	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( DP2_SCK, "Sense_1_3_calibration_time",	"DefaultTimesetIn", DPIN_TS_PCNT, DPIN_RO, 25,					75,					DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( DP3_SDI,"Sense_1_3_calibration_time",	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpinlevel (	DP2_SCK, "Sense_1_3_calibration_time", DIG_HI_3, DIG_LO_3, RCV_HI, RCV_LO, MS_ALL );
	dpinlevel (	DP3_SDI, "Sense_1_3_calibration_time", DIG_HI_3, DIG_LO_3, RCV_HI, RCV_LO, MS_ALL );
	dpinlevel (	DP1_STR, "Sense_1_3_calibration_time", DIG_HI_3, DIG_LO_3, RCV_HI, RCV_LO, MS_ALL );

	dpintimeset( DP1_STR, "Sense_2_calibration_time",	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( DP2_SCK, "Sense_2_calibration_time",	"DefaultTimesetIn", DPIN_TS_PCNT, DPIN_RO, 25,					75,					DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( DP3_SDI,"Sense_2_calibration_time",	"DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpinlevel (	DP2_SCK, "Sense_2_calibration_time", DIG_HI_3, DIG_LO_3, RCV_HI, RCV_LO, MS_ALL );
	dpinlevel (	DP3_SDI, "Sense_2_calibration_time", DIG_HI_3, DIG_LO_3, RCV_HI, RCV_LO, MS_ALL );
	dpinlevel (	DP1_STR, "Sense_2_calibration_time", DIG_HI_3, DIG_LO_3, RCV_HI, RCV_LO, MS_ALL );

	//Peak Current Tests
	dpintimeset( "DP13_GHX",  "ShortHigh", "DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NR, 0, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "DP15_CSAMP_SDO2",  "ShortHigh", "DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NR, 0, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );

	dpintimeset( "DP13_GHX",  "ShortLow", "DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NR, 0, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "DP15_CSAMP_SDO2",  "ShortLow", "DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NR, 0, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );

	dpinlevel(  "DP13_GHX", "ShortHigh", DIG_HI, DIG_LO, RCV_HI, RCV_LO, MS_ALL );
	dpinlevel(  "DP15_CSAMP_SDO2", "ShortHigh", DIG_HI, DIG_LO, RCV_HI, RCV_LO, MS_ALL );

	dpinlevel(  "DP13_GHX", "ShortLow", DIG_HI, DIG_LO, RCV_HI, RCV_LO, MS_ALL );
	dpinlevel(  "DP15_CSAMP_SDO2", "ShortLow", DIG_HI, DIG_LO, RCV_HI, RCV_LO, MS_ALL );	

	//Peak Current Tests Version2
	dpintimeset( "DP13_GHX",  "ShortHighV2", "DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, 0, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "DP15_CSAMP_SDO2",  "ShortHighV2", "DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, 0, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );

	dpintimeset( "DP13_GHX",  "ShortLowV2", "DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, 0, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );
	dpintimeset( "DP15_CSAMP_SDO2",  "ShortLowV2", "DefaultTimesetIn", DPIN_TS_NORMAL, DPIN_NF, 0, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );

	dpinlevel(  "DP13_GHX", "ShortHighV2", DIG_HI, DIG_LO, RCV_HI, RCV_LO, MS_ALL );
	dpinlevel(  "DP15_CSAMP_SDO2", "ShortHighV2", DIG_HI, DIG_LO, RCV_HI, RCV_LO, MS_ALL );

	dpinlevel(  "DP13_GHX", "ShortLowV2", DIG_HI, DIG_LO, RCV_HI, RCV_LO, MS_ALL );
	dpinlevel(  "DP15_CSAMP_SDO2", "ShortLowV2", DIG_HI, DIG_LO, RCV_HI, RCV_LO, MS_ALL );	

	//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	//Scan IDDQ New
	//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	char* Iddq_Pat[] = {"Scan_Iddq_new_PRESHOVE_IDDQ_Read_110", "Scan_Iddq_new_PRESHOVE_IDDQ_Read_011", "Scan_Iddq_new_PRESHOVE_IDDQ_Read_100",
						"Scan_Iddq_new_PRESHOVE_IDDQ_Read_010", "Scan_Iddq_new_PRESHOVE_IDDQ_Read_101", "Scan_Iddq_new_PRESHOVE_IDDQ_Read_001",
						"Scan_Iddq_new_PRESHOVE_IDDQ_Read_111", "Scan_Iddq_new_PRESHOVE_IDDQ_Read_000", 
						"IDDQ_Read_110", "IDDQ_Read_011", "IDDQ_Read_100", "IDDQ_Read_010", "IDDQ_Read_101", "IDDQ_Read_001",
						"IDDQ_Read_111", "IDDQ_Read_000"};

	/*** Levels for label Scan_Iddq_new ***/
	dpinlevel ("DP1_STR", "Scan_Iddq_new", 3.3, DIG_LO, DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL);
	dpinlevel ("DP2_SCK", "Scan_Iddq_new", 3.3, DIG_LO, DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL);
	dpinlevel ("DP6_HA", "Scan_Iddq_new", 3.3, DIG_LO, DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL);
	dpinlevel ("DP14_GLX_SBL", "Scan_Iddq_new", 3.3, DIG_LO, DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL);
	dpinlevel ("DP3_SDI", "Scan_Iddq_new", 3.3, DIG_LO, DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL);
	dpinlevel ("DP4_SDO", "Scan_Iddq_new", DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, 2.4, 0.8, MS_ALL);
	dpinlevel ("DP15_CSAMP_SDO2", "Scan_Iddq_new", DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, 2.4, 0.8, MS_ALL);

	dpinlevel ("DP1_STR", "Scan_Iddq_new_PRESHOVE", DIG_HI, DIG_LO, DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL);
	dpinlevel ("DP2_SCK", "Scan_Iddq_new_PRESHOVE", DIG_HI, DIG_LO, DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL);
	dpinlevel ("DP6_HA", "Scan_Iddq_new_PRESHOVE", DIG_HI, DIG_LO, DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL);
	dpinlevel ("DP14_GLX_SBL", "Scan_Iddq_new_PRESHOVE", DIG_HI, DIG_LO, DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL);
	dpinlevel ("DP3_SDI", "Scan_Iddq_new_PRESHOVE", DIG_HI, DIG_LO, DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL);
	dpinlevel ("DP4_SDO", "Scan_Iddq_new_PRESHOVE", DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, 2.4, 0.8, MS_ALL);
	dpinlevel ("DP15_CSAMP_SDO2", "Scan_Iddq_new_PRESHOVE", DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, 2.4, 0.8, MS_ALL);

	dpinlevel ("DP1_STR", "Scan_Iddq_new_NoRead", DIG_HI, DIG_LO, DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL);
	dpinlevel ("DP2_SCK", "Scan_Iddq_new_NoRead", DIG_HI, DIG_LO, DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL);
	dpinlevel ("DP6_HA", "Scan_Iddq_new_NoRead", DIG_HI, DIG_LO, DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL);
	dpinlevel ("DP14_GLX_SBL", "Scan_Iddq_new_NoRead", DIG_HI, DIG_LO, DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL);
	dpinlevel ("DP3_SDI", "Scan_Iddq_new_NoRead", DIG_HI, DIG_LO, DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL);
	dpinlevel ("DP4_SDO", "Scan_Iddq_new_NoRead", DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, 2.4, 0.8, MS_ALL);
	dpinlevel ("DP15_CSAMP_SDO2", "Scan_Iddq_new_NoRead", DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, 2.4, 0.8, MS_ALL);

	dpinlevel ("DP1_STR", "Scan_Iddq_new_pre", DIG_HI, DIG_LO, DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL);
	dpinlevel ("DP2_SCK", "Scan_Iddq_new_pre", DIG_HI, DIG_LO, DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL);
	dpinlevel ("DP6_HA", "Scan_Iddq_new_pre", DIG_HI, DIG_LO, DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL);
	dpinlevel ("DP14_GLX_SBL", "Scan_Iddq_new_pre", DIG_HI, DIG_LO, DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL);
	dpinlevel ("DP3_SDI", "Scan_Iddq_new_pre", DIG_HI, DIG_LO, DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL);
	dpinlevel ("DP4_SDO", "Scan_Iddq_new_pre", DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, 2.4, 0.8, MS_ALL);
	dpinlevel ("DP15_CSAMP_SDO2", "Scan_Iddq_new_pre", DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, 2.4, 0.8, MS_ALL);


	for ( int idx=0; idx<16; idx++)
	{
		dpinlevel ("DP1_STR", Iddq_Pat[idx], 3.3, DIG_LO, DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL);
		dpinlevel ("DP2_SCK", Iddq_Pat[idx], 3.3, DIG_LO, DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL);
		dpinlevel ("DP6_HA", Iddq_Pat[idx], 3.3, DIG_LO, DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL);
		dpinlevel ("DP14_GLX_SBL", Iddq_Pat[idx], 3.3, DIG_LO, DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL);
		dpinlevel ("DP3_SDI", Iddq_Pat[idx], 3.3, DIG_LO, DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL);
		dpinlevel ("DP4_SDO", Iddq_Pat[idx], DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, 2.4, 0.8, MS_ALL);
		dpinlevel ("DP15_CSAMP_SDO2", Iddq_Pat[idx], DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, 2.4, 0.8, MS_ALL);

		dpintimeset ("DP14_GLX_SBL", Iddq_Pat[idx], "scan_cycle_TM_2_test_cycle_In", DPIN_TS_NORMAL, DPIN_NR, 0,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);
		dpintimeset ("DP2_SCK", Iddq_Pat[idx], "scan_cycle_TM_2_test_cycle_DDRIn", DPIN_TS_DDR_IN, DPIN_NR, 50,DPIN_IGNORE_TIMING,75,DPIN_IGNORE_TIMING, MS_ALL);
		dpintimeset ("DP6_HA", Iddq_Pat[idx], "scan_cycle_TM_2_test_cycle_In", DPIN_TS_NORMAL, DPIN_NR, 0,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);
		dpintimeset ("DP3_SDI", Iddq_Pat[idx], "scan_cycle_TM_2_test_cycle_In", DPIN_TS_NORMAL, DPIN_NR, 0,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);
		dpintimeset ("DP1_STR", Iddq_Pat[idx], "scan_cycle_TM_2_test_cycle_In", DPIN_TS_NORMAL, DPIN_NR, 0,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);
		dpintimeset ("DP15_CSAMP_SDO2", Iddq_Pat[idx], "scan_cycle_TM_2_test_cycle_Out", DPIN_TS_NORMAL, DPIN_NR, 40,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);
		dpintimeset ("DP4_SDO", Iddq_Pat[idx], "scan_cycle_TM_2_test_cycle_Out", DPIN_TS_NORMAL, DPIN_NR, 40,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);


	}

	/*** Timesets declaration for label 'Scan_Iddq_new' pin 'DP14_GLX_SBL' ***/
	// This timeset generated using following waveforms:
	//     WFT: 'scan_cycle_TM_2', WFC: '0'; WFT: 'scan_cycle_TM_2', WFC: '1'; WFT: 'scan_cycle_TM_2', WFC: 'Z'; WFT: 'test_cycle', WFC: '0'; WFT: 'test_cycle', WFC: '1'
	dpintimeset ("DP14_GLX_SBL", "Scan_Iddq_new", "scan_cycle_TM_2_test_cycle_In", DPIN_TS_NORMAL, DPIN_NR, 0,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);
	dpintimeset ("DP14_GLX_SBL", "Scan_Iddq_new_pre", "scan_cycle_TM_2_test_cycle_In", DPIN_TS_NORMAL, DPIN_NR, 0,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);
	dpintimeset ("DP14_GLX_SBL", "Scan_Iddq_new_PRESHOVE", "scan_cycle_TM_2_test_cycle_In", DPIN_TS_NORMAL, DPIN_NR, 0,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);
	dpintimeset ("DP14_GLX_SBL", "Scan_Iddq_new_NoRead", "scan_cycle_TM_2_test_cycle_In", DPIN_TS_NORMAL, DPIN_NR, 0,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);

	/*** Timesets declaration for label 'Scan_Iddq_new' pin 'DP2_SCK' ***/
	// This timeset generated using following waveforms:
	//     WFT: 'scan_cycle_TM_2', WFC: 'R'; WFT: 'test_cycle', WFC: '0'; WFT: 'test_cycle', WFC: '1'
	dpintimeset ("DP2_SCK", "Scan_Iddq_new", "scan_cycle_TM_2_test_cycle_DDRIn", DPIN_TS_DDR_IN, DPIN_NR, 50,DPIN_IGNORE_TIMING,75,DPIN_IGNORE_TIMING, MS_ALL);
	dpintimeset ("DP2_SCK", "Scan_Iddq_new_pre", "scan_cycle_TM_2_test_cycle_DDRIn", DPIN_TS_DDR_IN, DPIN_NR, 50,DPIN_IGNORE_TIMING,75,DPIN_IGNORE_TIMING, MS_ALL);
	dpintimeset ("DP2_SCK", "Scan_Iddq_new_PRESHOVE", "scan_cycle_TM_2_test_cycle_DDRIn", DPIN_TS_DDR_IN, DPIN_NR, 50,DPIN_IGNORE_TIMING,75,DPIN_IGNORE_TIMING, MS_ALL);
	dpintimeset ("DP2_SCK", "Scan_Iddq_new_NoRead", "scan_cycle_TM_2_test_cycle_DDRIn", DPIN_TS_DDR_IN, DPIN_NR, 50,DPIN_IGNORE_TIMING,75,DPIN_IGNORE_TIMING, MS_ALL);

	/*** Timesets declaration for label 'Scan_Iddq_new' pin 'DP3_SDI' ***/
	// This timeset generated using following waveforms:
	//     WFT: 'scan_cycle_TM_2', WFC: '0'; WFT: 'scan_cycle_TM_2', WFC: '1'; WFT: 'scan_cycle_TM_2', WFC: 'Z'; WFT: 'test_cycle', WFC: '0'; WFT: 'test_cycle', WFC: '1'
	dpintimeset ("DP3_SDI", "Scan_Iddq_new", "scan_cycle_TM_2_test_cycle_In", DPIN_TS_NORMAL, DPIN_NR, 0,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);
	dpintimeset ("DP3_SDI", "Scan_Iddq_new_pre", "scan_cycle_TM_2_test_cycle_In", DPIN_TS_NORMAL, DPIN_NR, 0,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);
	dpintimeset ("DP3_SDI", "Scan_Iddq_new_PRESHOVE", "scan_cycle_TM_2_test_cycle_In", DPIN_TS_NORMAL, DPIN_NR, 0,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);
	dpintimeset ("DP3_SDI", "Scan_Iddq_new_NoRead", "scan_cycle_TM_2_test_cycle_In", DPIN_TS_NORMAL, DPIN_NR, 0,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);


	/*** Timesets declaration for label 'Scan_Iddq_new' pin 'DP1_STR' ***/
	// This timeset generated using following waveforms:
	//     WFT: 'scan_cycle_TM_2', WFC: '1'; WFT: 'test_cycle', WFC: '0'; WFT: 'test_cycle', WFC: '1'
	dpintimeset ("DP1_STR", "Scan_Iddq_new", "scan_cycle_TM_2_test_cycle_In", DPIN_TS_NORMAL, DPIN_NR, 0,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);
	dpintimeset ("DP1_STR", "Scan_Iddq_new_pre", "scan_cycle_TM_2_test_cycle_In", DPIN_TS_NORMAL, DPIN_NR, 0,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);
	dpintimeset ("DP1_STR", "Scan_Iddq_new_PRESHOVE", "scan_cycle_TM_2_test_cycle_In", DPIN_TS_NORMAL, DPIN_NR, 0,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);
	dpintimeset ("DP1_STR", "Scan_Iddq_new_NoRead", "scan_cycle_TM_2_test_cycle_In", DPIN_TS_NORMAL, DPIN_NR, 0,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);

	/*** Timesets declaration for label 'Scan_Iddq_new' pin 'DP6_HA' ***/
	// This timeset generated using following waveforms:
	//     WFT: 'scan_cycle_TM_2', WFC: '1'; WFT: 'test_cycle', WFC: '0'; WFT: 'test_cycle', WFC: '1'
	dpintimeset ("DP6_HA", "Scan_Iddq_new", "scan_cycle_TM_2_test_cycle_In", DPIN_TS_NORMAL, DPIN_NR, 0,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);
	dpintimeset ("DP6_HA", "Scan_Iddq_new_pre", "scan_cycle_TM_2_test_cycle_In", DPIN_TS_NORMAL, DPIN_NR, 0,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);
	dpintimeset ("DP6_HA", "Scan_Iddq_new_PRESHOVE", "scan_cycle_TM_2_test_cycle_In", DPIN_TS_NORMAL, DPIN_NR, 0,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);
	dpintimeset ("DP6_HA", "Scan_Iddq_new_NoRead", "scan_cycle_TM_2_test_cycle_In", DPIN_TS_NORMAL, DPIN_NR, 0,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);

	/*** Timesets declaration for label 'Scan_Iddq_new' pin 'DP15_CSAMP_SDO2' ***/
	// This timeset generated using following waveforms:
	//     WFT: 'scan_cycle_TM_2', WFC: 'H'; WFT: 'scan_cycle_TM_2', WFC: 'L'; WFT: 'scan_cycle_TM_2', WFC: 'X'; WFT: 'test_cycle', WFC: 'X'
	dpintimeset ("DP15_CSAMP_SDO2", "Scan_Iddq_new", "scan_cycle_TM_2_test_cycle_Out", DPIN_TS_NORMAL, DPIN_NR, 45,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);
	dpintimeset ("DP15_CSAMP_SDO2", "Scan_Iddq_new_pre", "scan_cycle_TM_2_test_cycle_Out", DPIN_TS_NORMAL, DPIN_NR, 45,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);
	dpintimeset ("DP15_CSAMP_SDO2", "Scan_Iddq_new_PRESHOVE", "scan_cycle_TM_2_test_cycle_Out", DPIN_TS_NORMAL, DPIN_NR, 45,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);
	dpintimeset ("DP15_CSAMP_SDO2", "Scan_Iddq_new_NoRead", "scan_cycle_TM_2_test_cycle_Out", DPIN_TS_NORMAL, DPIN_NR, 45,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);

	/*** Timesets declaration for label 'Scan_Iddq_new' pin 'DP4_SDO' ***/
	// This timeset generated using following waveforms:
	//     WFT: 'scan_cycle_TM_2', WFC: 'H'; WFT: 'scan_cycle_TM_2', WFC: 'L'; WFT: 'scan_cycle_TM_2', WFC: 'X'; WFT: 'test_cycle', WFC: 'X'
	dpintimeset ("DP4_SDO", "Scan_Iddq_new", "scan_cycle_TM_2_test_cycle_Out", DPIN_TS_NORMAL, DPIN_NR, 45,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);
	dpintimeset ("DP4_SDO", "Scan_Iddq_new_pre", "scan_cycle_TM_2_test_cycle_Out", DPIN_TS_NORMAL, DPIN_NR, 45,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);
	dpintimeset ("DP4_SDO", "Scan_Iddq_new_PRESHOVE", "scan_cycle_TM_2_test_cycle_Out", DPIN_TS_NORMAL, DPIN_NR, 45,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);
	dpintimeset ("DP4_SDO", "Scan_Iddq_new_NoRead", "scan_cycle_TM_2_test_cycle_Out", DPIN_TS_NORMAL, DPIN_NR, 45,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);

	//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	//Dynamic Scan
	//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

	/*** Levels for label Sheet_MAIN_TEST ***/
	dpinlevel ("DP1_STR", "Dynamic_Scan", 3.3, 0, DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL);
	dpinlevel ("DP2_SCK", "Dynamic_Scan", 3.3, 0, DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL);
	dpinlevel ("DP14_GLX_SBL", "Dynamic_Scan", 3.3, 0, DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL);
	dpinlevel ("DP3_SDI", "Dynamic_Scan", 3.3, 0, DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL);
	dpinlevel ("DP4_SDO", "Dynamic_Scan", DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, 2.4, 0.8, MS_ALL);
	dpinlevel ("DP15_CSAMP_SDO2", "Dynamic_Scan", DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, 2.4, 0.8, MS_ALL);


	/*** Timesets declaration for label 'Sheet_MAIN_TEST' pin 'DP14_GLX_SBL' ***/
	// This timeset generated using following waveforms:
	//     WFT: 'scan_cycle_TM_1', WFC: '0'; WFT: 'scan_cycle_TM_1', WFC: '1'; WFT: 'scan_cycle_TM_1', WFC: 'Z'; WFT: 'test_cycle', WFC: '0'; WFT: 'test_cycle', WFC: '1'
	dpintimeset ("DP14_GLX_SBL", "Dynamic_Scan", "scan_cycle_TM_1_test_cycle_In", DPIN_TS_NORMAL, DPIN_NR, 0,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);

	/*** Timesets declaration for label 'Sheet_MAIN_TEST' pin 'DP2_SCK' ***/
	// This timeset generated using following waveforms:
	//     WFT: 'scan_cycle_TM_1', WFC: 'R'; WFT: 'test_cycle', WFC: '0'; WFT: 'test_cycle', WFC: 'R'
	dpintimeset ("DP2_SCK", "Dynamic_Scan", "scan_cycle_TM_1_test_cycle_In", DPIN_TS_NORMAL, DPIN_RZ, 50,75,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);

	/*** Timesets declaration for label 'Sheet_MAIN_TEST' pin 'DP3_SDI' ***/
	// This timeset generated using following waveforms:
	//     WFT: 'scan_cycle_TM_1', WFC: '0'; WFT: 'scan_cycle_TM_1', WFC: '1'; WFT: 'scan_cycle_TM_1', WFC: 'Z'; WFT: 'test_cycle', WFC: '0'; WFT: 'test_cycle', WFC: '1'
	dpintimeset ("DP3_SDI", "Dynamic_Scan", "scan_cycle_TM_1_test_cycle_In", DPIN_TS_NORMAL, DPIN_NR, 0,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);

	/*** Timesets declaration for label 'Sheet_MAIN_TEST' pin 'DP1_STR' ***/
	// This timeset generated using following waveforms:
	//     WFT: 'scan_cycle_TM_1', WFC: '1'; WFT: 'test_cycle', WFC: '0'; WFT: 'test_cycle', WFC: '1'
	dpintimeset ("DP1_STR", "Dynamic_Scan", "scan_cycle_TM_1_test_cycle_In", DPIN_TS_NORMAL, DPIN_NR, 0,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);

	/*** Timesets declaration for label 'Sheet_MAIN_TEST' pin 'DP15_CSAMP_SDO2' ***/
	// This timeset generated using following waveforms:
	//     WFT: 'scan_cycle_TM_1', WFC: 'H'; WFT: 'scan_cycle_TM_1', WFC: 'L'; WFT: 'scan_cycle_TM_1', WFC: 'X'; WFT: 'test_cycle', WFC: 'X'
	dpintimeset ("DP15_CSAMP_SDO2", "Dynamic_Scan", "scan_cycle_TM_1_test_cycle_Out", DPIN_TS_NORMAL, DPIN_NR, 40,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);

	/*** Timesets declaration for label 'Sheet_MAIN_TEST' pin 'DP4_SDO' ***/
	// This timeset generated using following waveforms:
	//     WFT: 'scan_cycle_TM_1', WFC: 'H'; WFT: 'scan_cycle_TM_1', WFC: 'L'; WFT: 'scan_cycle_TM_1', WFC: 'X'; WFT: 'test_cycle', WFC: 'X'
	dpintimeset ("DP4_SDO", "Dynamic_Scan", "scan_cycle_TM_1_test_cycle_Out", DPIN_TS_NORMAL, DPIN_NR, 40,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING,DPIN_IGNORE_TIMING, MS_ALL);

}
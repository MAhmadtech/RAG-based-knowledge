#include	"includes.h"
#include	<stdlib.h> 
#include	<time.h>


// Test Function: Input_Logic_V

ETS_PRGFLOW_FUNC Input_Logic_V( int DSIndex, LPCTSTR TestLabel )
{
	enum thresholdType{ tjaaPinLogic, tjaaWakeUp };
	enum vioType{ tjaaVioLevelLow, tjaaVioLevelHigh };

	int thresholdPointer, vioLevelPointer;

	class AWGGen	thresholdAWG;


	SetTestNumber( TestNmbr[DSIndex] );
	SetSubTestNumber( SubTestNmbr[DSIndex] );
		
	if( location == PROBETEST && probe_pass != PREBAKE )
		return( msSiteStat( MS_ALL ) );

//	if( product == A491071 )
//		return( msSiteStat( MS_ALL ) );

	//return( msSiteStat( MS_ALL ) );

	// To test the logic input thresholds on logic input pins, including HA, HB, HC, LA, LB, LC, STRn, SCK, SDI
	// Steps:
	// 0. Start with default DUT state
	// 1. Connect all APUs
	// 2. Three pins at a time, each pin loaded with a seperate AWG. The AWGs are driven by digital clock 'Clock AWG', while
	// the TM output is monitored by DPIN
	// 3. Run AWG and find trip points
	// 4. repeat unitl all pins are tested


	// 0. The default state of the DUT is as following:
	//Pin (49106)	Description
	//VBB	APU forcing 12V - 100mA
	//VIO	APU forcing 3V - 100mA
	//OOR	APU forcing 3V - 100mA
	//VCP	Open
	//CPx	Open
	//Vreg	APU forcing 14.5V - 100mA
	//STRn \ SCK \ SDI	DPIN tristated
	//DIAG	Open
	//SDO	DPIN hooked up via buffer
	//Enable \ Hx \ Lx	DPIN connected, tristate
	//Sx, LSSx	Opto relay to GND
	//Cx	Open
	//GHx \ GLx	Open
	//CSxP \ CSxM	Opto to ground and relay shorting (nK60x \ nk38x)
	//CSxO	Open

	//
	//+----+-----------------------------+-----------------------------------------------------------+--+----+--------------------------+------------------------------+
	//| 0  | VBB Capacitor               | Open until after sleep currents are measured, then Closed |  | 32 | QMS                      | Open                         |
	//+----+-----------------------------+-----------------------------------------------------------+--+----+--------------------------+------------------------------+
	//| 1  | Vreg\CP Capacitors          | Open until after sleep currents are measured, then Closed |  | 33 | QMS                      | Open                         |
	//+----+-----------------------------+-----------------------------------------------------------+--+----+--------------------------+------------------------------+
	//| 2  | VCP\CP Capacitors           | Open until after sleep currents are measured, then Closed |  | 34 | QMS                      | Open                         |
	//+----+-----------------------------+-----------------------------------------------------------+--+----+--------------------------+------------------------------+
	//| 3  | EPAD to Ground or APU       | Open                                                      |  | 35 | QMS                      | Open                         |
	//+----+-----------------------------+-----------------------------------------------------------+--+----+--------------------------+------------------------------+
	//| 4  | APU floating on MPU         | Open                                                      |  | 36 | APU to P                 | Open                         |
	//+----+-----------------------------+-----------------------------------------------------------+--+----+--------------------------+------------------------------+
	//| 5  | MTX to MPU\HCM              | Open                                                      |  | 37 | APU Div on P             | Open                         |
	//+----+-----------------------------+-----------------------------------------------------------+--+----+--------------------------+------------------------------+
	//| 6  | DPIN Bypass Gxy for TDR     | Closed                                                    |  | 38 | M \ P Common             | Closed                       |
	//+----+-----------------------------+-----------------------------------------------------------+--+----+--------------------------+------------------------------+
	//| 7  | DPIN GH Mux                 | Open                                                      |  | 39 | Snubber                  | Open                         |
	//+----+-----------------------------+-----------------------------------------------------------+--+----+--------------------------+------------------------------+
	//| 8  | DPIN GH Mux                 | Open                                                      |  | 40 | APU to M                 | Open                         |
	//+----+-----------------------------+-----------------------------------------------------------+--+----+--------------------------+------------------------------+
	//| 9  | DPIN GL Mux                 | Open                                                      |  | 41 | APU to O                 | Open                         |
	//+----+-----------------------------+-----------------------------------------------------------+--+----+--------------------------+------------------------------+
	//| 10 | DPIN GL Mux                 | Open                                                      |  | 42 | Buff on O                | Open                         |
	//+----+-----------------------------+-----------------------------------------------------------+--+----+--------------------------+------------------------------+
	//| 11 | APU to STR, SCK, SDI        | Open                                                      |  | 43 | CS Buffer to Div         | Open                         |
	//+----+-----------------------------+-----------------------------------------------------------+--+----+--------------------------+------------------------------+
	//| 12 | DPIN or APU to DIAG         | Open                                                      |  | 44 | CS Buffer Mux            | Open                         |
	//+----+-----------------------------+-----------------------------------------------------------+--+----+--------------------------+------------------------------+
	//| 13 | APU to DIAG                 | Open                                                      |  | 45 | CS Buffer Mux            | Open                         |
	//+----+-----------------------------+-----------------------------------------------------------+--+----+--------------------------+------------------------------+
	//| 14 | APU to SDO                  | Open                                                      |  | 46 | D15 Mux                  | Open                         |
	//+----+-----------------------------+-----------------------------------------------------------+--+----+--------------------------+------------------------------+
	//| 15 | DPIN to SDO BUFF IN TDR     | Open                                                      |  | 47 | D15 Mux                  | Open                         |
	//+----+-----------------------------+-----------------------------------------------------------+--+----+--------------------------+------------------------------+
	//| 16 | SDO to Buffer or D3         | Closed                                                    |  | 48 | SDO QMS Disconnect       | Open                         |
	//+----+-----------------------------+-----------------------------------------------------------+--+----+--------------------------+------------------------------+
	//| 17 | SDO to Buffer or QMS        | Open                                                      |  | 49 | VBRG to VBB              | Closed                       |
	//+----+-----------------------------+-----------------------------------------------------------+--+----+--------------------------+------------------------------+
	//| 18 | Input DPIN Disconnect       | Closed                                                    |  | 50 | 49107 Probe A            | Set by Product in Probe Only |
	//+----+-----------------------------+-----------------------------------------------------------+--+----+--------------------------+------------------------------+
	//| 19 | APU to EN, HA, LA, HB or xx | Closed                                                    |  | 51 | 49107 Probe B            | Set by Product in Probe Only |
	//+----+-----------------------------+-----------------------------------------------------------+--+----+--------------------------+------------------------------+
	//| 20 | APU to LB, HC, LC or xx     | Closed                                                    |  | 52 | 49107 Probe C            | Set by Product in Probe Only |
	//+----+-----------------------------+-----------------------------------------------------------+--+----+--------------------------+------------------------------+
	//| 21 | GH to HCM or DPIN           | Open                                                      |  | 53 | Spare                    | Open                         |
	//+----+-----------------------------+-----------------------------------------------------------+--+----+--------------------------+------------------------------+
	//| 22 | GL to HCM or DPIN           | Open                                                      |  | 54 | Spare                    | Open                         |
	//+----+-----------------------------+-----------------------------------------------------------+--+----+--------------------------+------------------------------+
	//| 23 | HCM to C or S               | Open                                                      |  | 55 | Spare                    | Open                         |
	//+----+-----------------------------+-----------------------------------------------------------+--+----+--------------------------+------------------------------+
	//| 24 | APU to S                    | Open                                                      |  | 56 | Cap to GH                | Open                         |
	//+----+-----------------------------+-----------------------------------------------------------+--+----+--------------------------+------------------------------+
	//| 25 | SPU to out                  | Open                                                      |  | 57 | S to GND                 | Closed                       |
	//+----+-----------------------------+-----------------------------------------------------------+--+----+--------------------------+------------------------------+
	//| 26 | SPU to out                  | Open                                                      |  | 58 | Cap to GL                | Open                         |
	//+----+-----------------------------+-----------------------------------------------------------+--+----+--------------------------+------------------------------+
	//| 27 | SPU to out                  | Open                                                      |  | 59 | LSS to GND               | Closed                       |
	//+----+-----------------------------+-----------------------------------------------------------+--+----+--------------------------+------------------------------+
	//| 28 | SPU to out                  | Open                                                      |  | 60 | CSM to GND               | Closed                       |
	//+----+-----------------------------+-----------------------------------------------------------+--+----+--------------------------+------------------------------+
	//| 29 | QMS                         | Open                                                      |  | 61 |                          | Open                         |
	//+----+-----------------------------+-----------------------------------------------------------+--+----+--------------------------+------------------------------+
	//| 30 | QMS                         | Open                                                      |  | 62 | DUT Free Clock (removed) | Open                         |
	//+----+-----------------------------+-----------------------------------------------------------+--+----+--------------------------+------------------------------+
	//| 31 | QMS                         | Open                                                      |  | 63 | GPM Enable               | Closed                       |
	//+----+-----------------------------+-----------------------------------------------------------+--+----+--------------------------+------------------------------+


	// 2. Enter test mode, one pin at a time



	// 1. Connect all APUs
	// STR - K11A (still open)
	// SCK - K11B
	// SDI - K11C
	// SDO - K14 (TEST MODE OUTPUT) (still open)
	// HA - K19B (already closed)
	// LA - K19C
	// HB - K19D
	// LB - K20A (already closed)
	// HC - K20B
	// LC - K20C

	cbitclose(C14_APUTOEPAD_OR_SDO_GP, C16_SDOTODPIN_OR_BUFFER_GP, C36_APUTO_CSXP_OR_CP4_CP1_TSTPNT_GP);//C11_APUTOLSSX_OR_SPI_IN_GP, C14_APUTOEPAD_OR_SDO_GP); //, C19_APUTOSA_OR_ENABLE_GP, C20_APUTOGLB_OR_LB_GP);
	lwait (3 MS);

	// 2. Enter test mode
	if( product == A491061 )
		apu12set( VIO_APU_GP, APU12_FV, VIO_MIN, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );

	//////////////////////////////////////
	// Power-up the DUT
	if( product == A491061 )
		dpinforce( "Enable", "1", DIG_HI, DIG_LO, MS_ALL );
	else
	{
		gprclosem(GPM_UP3_APU_GP);
		cbitclose (C18_DPINDISC_OR_ENABLE_GP);
		lwait (3 MS);

		apu12set( RESETN_APU_GP, APU12_FV, DIG_HI, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
		apu12set( POK_APU_GP, APU12_FV, DIG_HI, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
		dpinforce( "Enable", "1", DIG_HI, DIG_LO, MS_ALL );
	}

	lwait( 1 MS );
	Test_Mode_Key();	// unlock the test mode registers
	lwait( 1 MS );
	
	dpinviset( "GHx", DPIN_LOAD, DIG_HI*0.5, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Reference for SDO Buffer, 500 Ohm R pullup to Voltage source

	//////////////////////////////////////
	// Enable pin, using two seperate AWGs
	// Also a sanity check
	/////////////////////////////////////

	int site;
	int ds_index_temp;

	// This has to be put forward
	int	clock_channel[NUM_SITES] = { MCU_CH2, MCU_CH3, MCU_CH4, MCU_CH5 },
		psq_select[NUM_SITES] = { MCU_CLKPSQ0, MCU_CLKPSQ1, MCU_CLKPSQ2, MCU_CLKPSQ3 },
		VIO_APU_array[NUM_SITES]	  = { VIO_APU_S1,	VIO_APU_S2,	VIO_APU_S3,	VIO_APU_S4},
		num_fails;

	DPIN_FAILSTR	FailData[12];
	//RESULTS_STR	results[NUM_SITES];

	int		iFailPointer;

	//int		iGlobalStepStart	[] = {27, 42, 57, 72, 109, 124, 139, 154, 191, 206, 221, 236};
	//int		iGlobalStepStop		[] = {27, 42, 57, 72, 109, 124, 139, 154, 191, 206, 221, 236};
	int		iGlobalStepStart		[] = {27, 42, 57, 72, 113, 128, 143, 158, 199, 214, 229, 244};
	int		iGlobalStepStop			[] = {27, 42, 57, 72, 113, 128, 143, 158, 199, 214, 229, 244};

	int		iGlobalStepStart107		[] = {27, 42, 61, 76, 121, 136, 155, 170, 215, 230, 249, 264};
	int		iGlobalStepStop107		[] = {27, 42, 61, 76, 121, 136, 155, 170, 215, 230, 249, 264};
/*
	int		iGlobalStepStart107		[] = {27, 42, 61, 76, 117, 132, 151, 166, 207, 222, 241, 256};
	int		iGlobalStepStop107		[] = {27, 42, 61, 76, 117, 132, 151, 166, 207, 222, 241, 256};
*/
	int		iOfflineInsertionSteps [] = {27, 42, 57, 72, 109, 124, 139, 154, 191, 206, 221, 236};
	int		iOfflineInsertionLoops [] = {58,	55,		150,	150,	58,	55,			150,	150,	58,	55,			150,	150};

	if (product == A491071_5 || product == A491071_3 || product == A491071)
	{
		for(int itemp1 = 0; itemp1 < 12; itemp1++)
		{
			iGlobalStepStart[itemp1] = iGlobalStepStart107[itemp1];
			iGlobalStepStop[itemp1] = iGlobalStepStop107[itemp1];
		}
	}

	int start;
	int stop;
	RESULTS_STR rsRising	[NUM_SITES];
	RESULTS_STR rsFalling	[NUM_SITES];
	RESULTS_STR supplySetupTime	[NUM_SITES];

	double dRisingV		[NUM_SITES];
	double dFalllingV	[NUM_SITES];
	double dHystV		[NUM_SITES];
	double	wakeThresholdRising		[2][NUM_SITES],
			wakeThresholdFalling	[2][NUM_SITES],
			wakeThresholdHysteresis	[2][NUM_SITES];

	if( product == A491061 )
	{
		for ( thresholdPointer = tjaaPinLogic; thresholdPointer <= tjaaWakeUp; thresholdPointer++ )
		{
			thresholdAWG = thresholdPointer == tjaaPinLogic ? AWGLogicInputThreshold3V : AWGWakeUpThreshold;

			// Put response on SDO
			tmMap.dtmux.b.tmux_sel = thresholdPointer == tjaaPinLogic ? PI_ENABLE : TP_PIN_WAKE; 
			serial.write( tmMap.dtmux );
			tmMap.int_test0.b.tm_dis_sleep = 1; 
			// INT_TEST0	tm_dis_sleep	Stop the SLEEP signal being asserted when commanded by the pin "RESETn" or the pin "ENABLE" + Conf reg "GTS".
			serial.write( tmMap.int_test0 );
			serial.run();

			// Once we put in the TM we can tristate the DPIN
			dpinforce( "Enable", "Z", DIG_HI, DIG_LO, MS_ALL );

			// No need to tristate the SPI port yet

			// 3. Run AWG and find trip points
			apu12set(ENABLE_APU_GP, APU12_FVAWG, thresholdAWG.dAWGArray[0], APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
			apu12awgselect(ENABLE_APU_GP, thresholdAWG.cAwgName, 1, thresholdAWG.iTotalNumPts);

			apu12set(SDO_APU_GP, APU12_FI, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
			apu12adcmode(SDO_APU_GP, APU12_MV, 1 );
			// Assuming 1.5V SDO threshold, assuming the waveform will be low to high, then high to low, subject to change when debugging
			apu12setwhereat(SDO_APU_GP, thresholdAWG.iSegmentStartPt[0], thresholdAWG.iSegmentStopPt[0], 1.5, APU12_ABOVE_THRESH , \
				thresholdAWG.iSegmentStartPt[1], thresholdAWG.iSegmentStopPt[1], 1.5, APU12_BELOW_THRESH );

			mcuconnect	( MCU_CH0, "GROUP%d GROUP%d", ENABLE_APU_GP, SDO_APU_GP );

			mcurun		( thresholdAWG.cSeq ,MCU_NODIGITAL );

			//Optional name array, can delete once apu12 whereat works
			namearray( "L3VOut", NAMEARRAY_APU12ADC, SDO_APU_GP, 1 );

			// Subject to change in debugging
			//Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD1 ), rsRising, NUM_SITES, 1.0, 115);
			//Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD2 ), rsFalling, NUM_SITES, 1.0, 231);

			Results(whereat("L3VOut", thresholdAWG.iSegmentStartPt[0], thresholdAWG.iSegmentStopPt[0], 1.5 ), rsRising, NUM_SITES, 1.0, 115);
			Results(whereat("L3VOut", thresholdAWG.iSegmentStartPt[1], thresholdAWG.iSegmentStopPt[1], 1.5 ), rsFalling, NUM_SITES, 1.0, 231);

			FOR_EACH_SITE (site)
			{
				start = thresholdAWG.iSegmentStartPt[0];
				stop = thresholdAWG.iSegmentStopPt[0];

				if ( (rsRising[site].value > start) && (rsRising[site].value < stop) )
					dRisingV [site] = thresholdAWG.AWGLoopUp (rsRising[site].value);
				else
					dRisingV [site] = -99.0;

				start = thresholdAWG.iSegmentStartPt[1];
				stop = thresholdAWG.iSegmentStopPt[1];

				if ( (rsFalling[site].value > start) && (rsFalling[site].value < stop) )
					dFalllingV [site] = thresholdAWG.AWGLoopUp (rsFalling[site].value);
				else
					dFalllingV [site] = -99.0;

				if ( ( dRisingV [site] != -99.0) && (dFalllingV [site] != -99.0) )
					dHystV[site] = 1000.0* (dRisingV[site] - dFalllingV[site]);
				else
					dHystV[site] = -99.0;
			}

			mcuconnect	( MCU_CHLOFF, "GROUP%d GROUP%d", ENABLE_APU_GP, SDO_APU_GP );

			///////////
			// Need to datalog here
			///////////
			if ( thresholdPointer == tjaaPinLogic )
			{
				ds_index_temp = DSIndex;	
				FOR_EACH_SITE (site)
				{
					DSIndex = ds_index_temp;

					msLogResult(site, DSIndex++, dRisingV[site]);
					msLogResult(site, DSIndex++, dFalllingV[site]);
					msLogResult(site, DSIndex++, dHystV[site]);
				};	
			}
			else	// Store results for datalogging later.
				FOR_EACH_SITE (site)
				{
					wakeThresholdRising[tjaaVioLevelLow][site] = dRisingV[site];
					wakeThresholdFalling[tjaaVioLevelLow][site] = dFalllingV[site];
					wakeThresholdHysteresis[tjaaVioLevelLow][site] = dHystV[site];
				}


			apu12set(VIO_APU_GP, APU12_FV, 5.5, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
			lwait (1 MS);

			thresholdAWG = thresholdPointer == tjaaPinLogic ? AWGLogicInputThreshold5V : AWGWakeUpThreshold;

			tmMap.dtmux.b.tmux_sel = thresholdPointer == tjaaPinLogic ? PI_ENABLE : TP_PIN_WAKE; 
			serial.write( tmMap.dtmux );
			tmMap.int_test0.b.tm_dis_sleep = 1; 
			// INT_TEST0	tm_dis_sleep	Stop the SLEEP signal being asserted when commanded by the pin "RESETn" or the pin "ENABLE" + Conf reg "GTS".
			serial.write( tmMap.int_test0 );
			serial.run();

			// Once we put in the TM we can tristate the DPIN
			dpinforce( "Enable", "Z", DIG_HI, DIG_LO, MS_ALL );


			// 3. Run AWG and find trip points
			apu12set(ENABLE_APU_GP, APU12_FVAWG, thresholdAWG.dAWGArray[0], APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
			apu12awgselect(ENABLE_APU_GP, thresholdAWG.cAwgName, 1, thresholdAWG.iTotalNumPts);

			apu12set(SDO_APU_GP, APU12_FI, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
			apu12adcmode(SDO_APU_GP, APU12_MV, 1 );
			// Assuming 1.5V SDO threshold, assuming the waveform will be low to high, then high to low, subject to change when debugging
			apu12setwhereat(SDO_APU_GP, thresholdAWG.iSegmentStartPt[0], thresholdAWG.iSegmentStopPt[0], 1.5, APU12_ABOVE_THRESH, \
				thresholdAWG.iSegmentStartPt[1], thresholdAWG.iSegmentStopPt[1], 1.5, APU12_BELOW_THRESH  );

			mcuconnect	( MCU_CH0, "GROUP%d GROUP%d", ENABLE_APU_GP, SDO_APU_GP );

			mcurun		( thresholdAWG.cSeq ,MCU_NODIGITAL );

			//Optional name array, can delete once apu12 whereat works
			namearray( "LogE3VOut", NAMEARRAY_APU12ADC, SDO_APU_GP, 1 );

			// Subject to change in debugging
			//Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD1 ), rsRising, NUM_SITES, 1.0, 140);
			//Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD2 ), rsFalling, NUM_SITES, 1.0, 410);
			Results(whereat("LogE3VOut", thresholdAWG.iSegmentStartPt[0], thresholdAWG.iSegmentStopPt[0], 1.5 ), rsRising, NUM_SITES, 1.0, 140);
			Results(whereat("LogE3VOut", thresholdAWG.iSegmentStartPt[1], thresholdAWG.iSegmentStopPt[1], 1.5 ), rsFalling, NUM_SITES, 1.0, 410);


			FOR_EACH_SITE (site)
			{
				start = thresholdAWG.iSegmentStartPt[0];
				stop = thresholdAWG.iSegmentStopPt[0];

				if ( (rsRising[site].value > start) && (rsRising[site].value < stop) )
					dRisingV [site] = thresholdAWG.AWGLoopUp (rsRising[site].value);
				else
					dRisingV [site] = -99.0;

				start = thresholdAWG.iSegmentStartPt[1];
				stop = thresholdAWG.iSegmentStopPt[1];

				if ( (rsFalling[site].value > start) && (rsFalling[site].value < stop) )
					dFalllingV [site] = thresholdAWG.AWGLoopUp (rsFalling[site].value);
				else
					dFalllingV [site] = -99.0;

				if ( ( dRisingV [site] != -99.0) && (dFalllingV [site] != -99.0) )
					dHystV[site] = 1000.0* (dRisingV[site] - dFalllingV[site]);
				else
					dHystV[site] = -99.0;
			}

			mcuconnect	( MCU_CHLOFF, "GROUP%d GROUP%d", ENABLE_APU_GP, SDO_APU_GP );
			apu12set(ENABLE_APU_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );

			dpinforce( "Enable", "1", DIG_HI, DIG_LO, MS_ALL );

			if ( thresholdPointer == tjaaPinLogic )
			{
				ds_index_temp = DSIndex;	
				FOR_EACH_SITE (site)
				{
					DSIndex = ds_index_temp;

					msLogResult(site, DSIndex++, dRisingV[site]);
					msLogResult(site, DSIndex++, dFalllingV[site]);
					msLogResult(site, DSIndex++, dHystV[site]);
				};	
			}
			else
				FOR_EACH_SITE (site)
				{
					wakeThresholdRising[tjaaVioLevelHigh][site] = dRisingV[site];
					wakeThresholdFalling[tjaaVioLevelHigh][site] = dFalllingV[site];
					wakeThresholdHysteresis[tjaaVioLevelHigh][site] = dHystV[site];
				}				


			tmMap.int_test0.b.tm_dis_sleep = 0; 
			serial.write( tmMap.int_test0 );
			serial.run();

		}

			// Will skip POK and RESETn as 106 doesn't have them
			DSIndex += 12;
	}
	else
	{
		// test RESETn threshold at 200 mV less than min Vbb
		apu12setcapload( VBB_APU_GP, APU12_FV, VBB_MIN_DIG_CORE - 0.2, APU12_30V, APU12_100MA, Tramp( 30-(VBB_MIN_DIG_CORE - 0.2), 100, 2.3), APU12_PIN_TO_VI );

		// Set Vio to 3 V.
		custMap.config6.b7.VLR = 0;
		serial.write( custMap.config6 );

		tmMap.dtmux.b.tmux_sel = TP_PIN_WAKE; 
		serial.write( tmMap.dtmux );
		// Need to do this before I can even set the APU's
		tmMap.int_test0.b.tm_dis_sleep = 1; 
		// INT_TEST0	tm_dis_sleep	Stop the SLEEP signal being asserted when commanded by the pin "RESETn" or the pin "ENABLE" + Conf reg "GTS".
		serial.write( tmMap.int_test0 );
		serial.run();

		// Once we put in the TM we can tristate the DPIN
		dpinforce( "Enable", "Z", DIG_HI, DIG_LO, MS_ALL );

		// Test wake on reset threshold first. For TTR, incorporate this into the pattern-controlled test later.


		apu12set(RESETN_APU_GP, APU12_FVAWG, AWGWakeUpThreshold.dAWGArray[0], APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
		apu12awgselect(RESETN_APU_GP, AWGWakeUpThreshold.cAwgName, 1, AWGWakeUpThreshold.iTotalNumPts);

		apu12set(SDO_APU_GP, APU12_FI, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
		apu12adcmode(SDO_APU_GP, APU12_MV, 1 );
		// Assuming 1.5V SDO threshold, assuming the waveform will be low to high, then high to low, subject to change when debugging
		apu12setwhereat(SDO_APU_GP, AWGWakeUpThreshold.iSegmentStartPt[0], AWGWakeUpThreshold.iSegmentStopPt[0], 1.5, APU12_ABOVE_THRESH , \
			AWGWakeUpThreshold.iSegmentStartPt[1], AWGWakeUpThreshold.iSegmentStopPt[1], 1.5, APU12_BELOW_THRESH );	

		mcuconnect	( MCU_CH0, "GROUP%d GROUP%d", RESETN_APU_GP, SDO_APU_GP );

		mcurun		( AWGWakeUpThreshold.cSeq ,MCU_NODIGITAL );	

		//Optional name array, can delete once apu12 whereat works
		namearray( "L3VOut", NAMEARRAY_APU12ADC, SDO_APU_GP, 1 );

		Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD1 ), rsRising, NUM_SITES, 1.0, 140);
		Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD2 ), rsFalling, NUM_SITES, 1.0, 410);

		FOR_EACH_SITE (site)
		{
			start = AWGWakeUpThreshold.iSegmentStartPt[0];
			stop = AWGWakeUpThreshold.iSegmentStopPt[0];

			if ( (rsRising[site].value > start) && (rsRising[site].value < stop) )
				dRisingV [site] = AWGWakeUpThreshold.AWGLoopUp (rsRising[site].value);
			else
				dRisingV [site] = -99.0;

			start = AWGWakeUpThreshold.iSegmentStartPt[1];
			stop = AWGWakeUpThreshold.iSegmentStopPt[1];

			if ( (rsFalling[site].value > start) && (rsFalling[site].value < stop) )
				dFalllingV [site] = AWGWakeUpThreshold.AWGLoopUp (rsFalling[site].value);
			else
				dFalllingV [site] = -99.0;

			if ( ( dRisingV [site] != -99.0) && (dFalllingV [site] != -99.0) )
				dHystV[site] = 1000.0* (dRisingV[site] - dFalllingV[site]);
			else
				dHystV[site] = -99.0;

			wakeThresholdRising[tjaaVioLevelLow][site]		= wakeThresholdRising[tjaaVioLevelHigh][site]		= dRisingV[site];
			wakeThresholdFalling[tjaaVioLevelLow][site]		= wakeThresholdFalling[tjaaVioLevelHigh][site]		= dFalllingV[site];
			wakeThresholdHysteresis[tjaaVioLevelLow][site]	= wakeThresholdHysteresis[tjaaVioLevelHigh][site]	= dHystV[site];
		}

		mcuconnect	( MCU_CHLOFF, "GROUP%d GROUP%d", RESETN_APU_GP, SDO_APU_GP );

		// End wake on reset threshold test.

		// Return VBB to default
		apu12setcapload( VBB_APU_GP, APU12_FV, VBB_NOM, APU12_30V, APU12_100MA, Tramp( VBB_NOM - (VBB_MIN_DIG_CORE - 0.2), 100, 2.3), APU12_PIN_TO_VI );

		apu12setcapload( VIO_APU_GP, APU12_FVAWG, VIOForLogicInputThreshold.dAWGArray[0], APU12_10V, APU12_100MA, Tramp( 2.5, 100, 0.1), APU12_PIN_TO_VI );
		//apu12set(VIO_APU_GP, APU12_FVAWG, VIOForLogicInputThreshold.dAWGArray[0], APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
		apu12awgselect(VIO_APU_GP, VIOForLogicInputThreshold.cAwgName, 1, VIOForLogicInputThreshold.iTotalNumPts);

		apu12set(ENABLE_APU_GP, APU12_FVAWG, HA_LA_STRn_LogicInputThreshold.dAWGArray[0], APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
		apu12awgselect(ENABLE_APU_GP, HA_LA_STRn_LogicInputThreshold.cAwgName, 1, HA_LA_STRn_LogicInputThreshold.iTotalNumPts);

		apu12set(RESETN_APU_GP, APU12_FVAWG, HB_LB_SDI_LogicInputThreshold.dAWGArray[0], APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
		apu12awgselect(RESETN_APU_GP, HB_LB_SDI_LogicInputThreshold.cAwgName, 1, HB_LB_SDI_LogicInputThreshold.iTotalNumPts);

		apu12set(POK_APU_GP, APU12_FVAWG, HC_LC_SCK_LogicInputThreshold.dAWGArray[0], APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
		apu12awgselect(POK_APU_GP, HC_LC_SCK_LogicInputThreshold.cAwgName, 1, HC_LC_SCK_LogicInputThreshold.iTotalNumPts);


		int	ENABLE_APU_array[NUM_SITES] = { ENABLE_APU_S1,	ENABLE_APU_S2,	ENABLE_APU_S3,	ENABLE_APU_S4 },
			RESETN_APU_array[NUM_SITES] = { RESETN_APU_S1,	RESETN_APU_S2,	RESETN_APU_S3,	RESETN_APU_S4 },
			POK_APU_array[NUM_SITES] = { POK_APU_S1,	POK_APU_S2,	POK_APU_S3,	POK_APU_S4 };

		FOR_EACH_SITE( site )
		{
			mcumode	(clock_channel[site], MCU_CLK, 2, psq_select[site], MCU_TRIGNORMAL, 0.0 );
			mcuconnect( clock_channel[site], "APU12_%d, APU12_%d, APU12_%d, APU12_%d", VIO_APU_array[site], ENABLE_APU_array[site], RESETN_APU_array[site], POK_APU_array[site] );
		}

		lwait( 1 MS );
		mcurun( MCU_NOANALOG, "ERP_Logic_Threshold" );

		double Enable_Rising_3V		[NUM_SITES];
		double Enable_Falling_3V	[NUM_SITES];
		double Enable_Hyst_3V		[NUM_SITES];

		double Reset_Rising_3V		[NUM_SITES];
		double Reset_Falling_3V	[NUM_SITES];
		double Reset_Hyst_3V		[NUM_SITES];

		double POK_Rising_3V		[NUM_SITES];
		double POK_Falling_3V	[NUM_SITES];
		double POK_Hyst_3V		[NUM_SITES];

		double Enable_Rising_5V		[NUM_SITES];
		double Enable_Falling_5V	[NUM_SITES];
		double Enable_Hyst_5V		[NUM_SITES];

		double Reset_Rising_5V		[NUM_SITES];
		double Reset_Falling_5V	[NUM_SITES];
		double Reset_Hyst_5V		[NUM_SITES];

		double POK_Rising_5V		[NUM_SITES];
		double POK_Falling_5V	[NUM_SITES];
		double POK_Hyst_5V		[NUM_SITES];

		FOR_EACH_SITE( site )
		{
			num_fails = dpingetfaildata( "SDO", FailData, 12, site );

			iFailPointer = 0;

			// plug in offline values
			if (drv.is_online == 0)
			{
				num_fails = 12;

				for (int i = 0; i < (sizeof(iOfflineInsertionSteps)/sizeof(int)); i++)
				{
					FailData[i].fail_step= iOfflineInsertionSteps[i];
					srand(time(0));
					int iRandom = (int ( rand() % 5) - 3);
					FailData[i].loop_count = iOfflineInsertionLoops [i]+ iRandom;
				}
			}

			// This test code will attempt to extract as much information as possible,
			// even when one or more AWG slopes failed to yield valid responses

			//////////////////////////
			// Now the Enable , 3V VIO
			//////////////////////////

			// First the error checking, only enter the number if the trip point is within the expected step range
			if ( ( FailData[iFailPointer].fail_step >= iGlobalStepStart107[0] ) && ( FailData[iFailPointer].fail_step <= iGlobalStepStop107[0]) )
			{
				double dTripPoint = (HA_LA_STRn_LogicInputThreshold.iSegmentLength[0] - FailData[iFailPointer].loop_count) + HA_LA_STRn_LogicInputThreshold.iSegmentStartPt[0];
				Enable_Rising_3V[site] = HA_LA_STRn_LogicInputThreshold.AWGLoopUp(dTripPoint);
				iFailPointer++; // Only increment the counter when we have a good trip point, otherwise we assume the TM didn't trip and move on
			}	
			else
			{
				Enable_Rising_3V[site] = -99.0;
			}

			if ( ( FailData[iFailPointer].fail_step >= iGlobalStepStart107[1] ) && ( FailData[iFailPointer].fail_step <= iGlobalStepStop107[1]) )
			{
				double dTripPoint = (HA_LA_STRn_LogicInputThreshold.iSegmentLength[1] - FailData[iFailPointer].loop_count) + HA_LA_STRn_LogicInputThreshold.iSegmentStartPt[1];
				Enable_Falling_3V[site] = HA_LA_STRn_LogicInputThreshold.AWGLoopUp(dTripPoint);
				if (Enable_Rising_3V[site] > 0)
					Enable_Hyst_3V[site] = 1E3 * (Enable_Rising_3V[site] - Enable_Falling_3V[site]);
				else
					Enable_Hyst_3V[site] = -99.0;
				iFailPointer++; // Only increment the counter when we have a good trip point, otherwise we assume the TM didn't trip and move on
			}	
			else
			{
				Enable_Falling_3V[site] = -99.0;
				Enable_Hyst_3V[site] = -99.0;
			}

			// Enable, 5V VIO
			if ( ( FailData[iFailPointer].fail_step >= iGlobalStepStart107[2] ) && ( FailData[iFailPointer].fail_step <= iGlobalStepStop107[2]) )
			{
				double dTripPoint = (HA_LA_STRn_LogicInputThreshold.iSegmentLength[2] - FailData[iFailPointer].loop_count) + HA_LA_STRn_LogicInputThreshold.iSegmentStartPt[2];
				Enable_Rising_5V[site] = HA_LA_STRn_LogicInputThreshold.AWGLoopUp(dTripPoint);
				iFailPointer++; // Only increment the counter when we have a good trip point, otherwise we assume the TM didn't trip and move on
			}	
			else
			{
				Enable_Rising_5V[site] = -99.0;
			}

			if ( ( FailData[iFailPointer].fail_step >= iGlobalStepStart107[3] ) && ( FailData[iFailPointer].fail_step <= iGlobalStepStop107[3]) )
			{
				double dTripPoint = (HA_LA_STRn_LogicInputThreshold.iSegmentLength[3] - FailData[iFailPointer].loop_count) + HA_LA_STRn_LogicInputThreshold.iSegmentStartPt[3];
				Enable_Falling_5V[site] = HA_LA_STRn_LogicInputThreshold.AWGLoopUp(dTripPoint);
				if (Enable_Rising_5V[site] > 0)
					Enable_Hyst_5V[site] = 1E3 * (Enable_Rising_5V [site] - Enable_Falling_5V[site]);
				else
					Enable_Hyst_5V[site] = -99.0;
				iFailPointer++; // Only increment the counter when we have a good trip point, otherwise we assume the TM didn't trip and move on
			}	
			else
			{
				Enable_Falling_5V[site] = -99.0;
				Enable_Hyst_5V[site] = -99.0;
			}


			//////////////////////////
			// Now the Reset , 3V VIO
			//////////////////////////

			// First the error checking, only enter the number if the trip point is within the expected step range
			if ( ( FailData[iFailPointer].fail_step >= iGlobalStepStart107[4] ) && ( FailData[iFailPointer].fail_step <= iGlobalStepStop107[4]) )
			{
				double dTripPoint = (HB_LB_SDI_LogicInputThreshold.iSegmentLength[1] - FailData[iFailPointer].loop_count) + HB_LB_SDI_LogicInputThreshold.iSegmentStartPt[1];
				Reset_Rising_3V[site] = HB_LB_SDI_LogicInputThreshold.AWGLoopUp(dTripPoint);
				iFailPointer++; // Only increment the counter when we have a good trip point, otherwise we assume the TM didn't trip and move on
			}	
			else
			{
				Reset_Rising_3V[site] = -99.0;
			}

			if ( ( FailData[iFailPointer].fail_step >= iGlobalStepStart107[5] ) && ( FailData[iFailPointer].fail_step <= iGlobalStepStop107[5]) )
			{
				double dTripPoint = (HB_LB_SDI_LogicInputThreshold.iSegmentLength[2] - FailData[iFailPointer].loop_count) + HB_LB_SDI_LogicInputThreshold.iSegmentStartPt[2];
				Reset_Falling_3V[site] = HB_LB_SDI_LogicInputThreshold.AWGLoopUp(dTripPoint);
				if (Reset_Rising_3V[site] > 0)
					Reset_Hyst_3V[site] = 1E3 * (Reset_Rising_3V [site] - Reset_Falling_3V [site]);
				else
					Reset_Hyst_3V[site] = -99.0;
				iFailPointer++; // Only increment the counter when we have a good trip point, otherwise we assume the TM didn't trip and move on
			}	
			else
			{
				Reset_Falling_3V[site] = -99.0;
				Reset_Hyst_3V[site] = -99.0;
			}

			// Reset, 5V VIO
			if ( ( FailData[iFailPointer].fail_step >= iGlobalStepStart107[6] ) && ( FailData[iFailPointer].fail_step <= iGlobalStepStop107[6]) )
			{
				double dTripPoint = (HB_LB_SDI_LogicInputThreshold.iSegmentLength[3] - FailData[iFailPointer].loop_count) + HB_LB_SDI_LogicInputThreshold.iSegmentStartPt[3];
				Reset_Rising_5V[site] = HB_LB_SDI_LogicInputThreshold.AWGLoopUp(dTripPoint);
				iFailPointer++; // Only increment the counter when we have a good trip point, otherwise we assume the TM didn't trip and move on
			}	
			else
			{
				Reset_Rising_5V[site] = -99.0;
			}

			if ( ( FailData[iFailPointer].fail_step >= iGlobalStepStart107[7] ) && ( FailData[iFailPointer].fail_step <= iGlobalStepStop107[7]) )
			{
				double dTripPoint = (HB_LB_SDI_LogicInputThreshold.iSegmentLength[4] - FailData[iFailPointer].loop_count) + HB_LB_SDI_LogicInputThreshold.iSegmentStartPt[4];
				Reset_Falling_5V[site] = HB_LB_SDI_LogicInputThreshold.AWGLoopUp(dTripPoint);
				if (Reset_Rising_5V[site] > 0)
					Reset_Hyst_5V[site] = 1E3 * (Reset_Rising_5V [site] - Reset_Falling_5V [site]);
				else
					Reset_Hyst_5V[site] = -99.0;
				iFailPointer++; // Only increment the counter when we have a good trip point, otherwise we assume the TM didn't trip and move on
			}	
			else
			{
				Reset_Falling_5V[site] = -99.0;
				Reset_Hyst_5V[site] = -99.0;
			}

			//////////////////////////
			// Now the POK , 3V VIO
			//////////////////////////

			// First the error checking, only enter the number if the trip point is within the expected step range
			if ( ( FailData[iFailPointer].fail_step >= iGlobalStepStart107[8] ) && ( FailData[iFailPointer].fail_step <= iGlobalStepStop107[8]) )
			{
				double dTripPoint = (HC_LC_SCK_LogicInputThreshold.iSegmentLength[1] - FailData[iFailPointer].loop_count) + HC_LC_SCK_LogicInputThreshold.iSegmentStartPt[1];
				POK_Rising_3V[site] = HC_LC_SCK_LogicInputThreshold.AWGLoopUp(dTripPoint);
				iFailPointer++; // Only increment the counter when we have a good trip point, otherwise we assume the TM didn't trip and move on
			}	
			else
			{
				POK_Rising_3V[site] = -99.0;
			}

			if ( ( FailData[iFailPointer].fail_step >= iGlobalStepStart107[9] ) && ( FailData[iFailPointer].fail_step <= iGlobalStepStop107[9]) )
			{
				double dTripPoint = (HC_LC_SCK_LogicInputThreshold.iSegmentLength[2] - FailData[iFailPointer].loop_count) + HC_LC_SCK_LogicInputThreshold.iSegmentStartPt[2];
				POK_Falling_3V[site] = HC_LC_SCK_LogicInputThreshold.AWGLoopUp(dTripPoint);
				if (POK_Rising_3V[site] > 0)
					POK_Hyst_3V[site] = 1E3 * (POK_Rising_3V [site] -POK_Falling_3V [site]);
				else
					POK_Hyst_3V[site] = -99.0;
				iFailPointer++; // Only increment the counter when we have a good trip point, otherwise we assume the TM didn't trip and move on
			}	
			else
			{
				POK_Falling_3V[site] = -99.0;
				POK_Hyst_3V[site] = -99.0;
			}

			// POK, 5V VIO
			if ( ( FailData[iFailPointer].fail_step >= iGlobalStepStart107[10] ) && ( FailData[iFailPointer].fail_step <= iGlobalStepStop107[10]) )
			{
				double dTripPoint = (HC_LC_SCK_LogicInputThreshold.iSegmentLength[3] - FailData[iFailPointer].loop_count) + HC_LC_SCK_LogicInputThreshold.iSegmentStartPt[3];
				POK_Rising_5V[site] = HC_LC_SCK_LogicInputThreshold.AWGLoopUp(dTripPoint);
				iFailPointer++; // Only increment the counter when we have a good trip point, otherwise we assume the TM didn't trip and move on
			}	
			else
			{
				POK_Rising_5V[site] = -99.0;
			}

			if ( ( FailData[iFailPointer].fail_step >= iGlobalStepStart107[11] ) && ( FailData[iFailPointer].fail_step <= iGlobalStepStop107[11]) )
			{
				double dTripPoint = (HC_LC_SCK_LogicInputThreshold.iSegmentLength[4] - FailData[iFailPointer].loop_count) + HC_LC_SCK_LogicInputThreshold.iSegmentStartPt[4];
				POK_Falling_5V[site] = HC_LC_SCK_LogicInputThreshold.AWGLoopUp(dTripPoint);
				if (POK_Rising_5V[site] > 0)
					POK_Hyst_5V[site] = 1E3 * (POK_Rising_5V [site] -POK_Falling_5V [site]);
				else
					POK_Hyst_5V[site] = -99.0;
				iFailPointer++; // Only increment the counter when we have a good trip point, otherwise we assume the TM didn't trip and move on
			}	
			else
			{
				POK_Falling_5V[site] = -99.0;
				POK_Hyst_5V[site] = -99.0;
			}

		}

		apu12set( ENABLE_APU_GP, APU12_OFF, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
		apu12set( RESETN_APU_GP, APU12_FV, DIG_HI, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
		apu12set( POK_APU_GP, APU12_FV, DIG_HI, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
		dpinforce( "Enable", "1", DIG_HI, DIG_LO, MS_ALL );
		lwait (1 MS);

		tmMap.int_test0.b.tm_dis_sleep = 0; 
		serial.write( tmMap.int_test0 );
		serial.run();


		ds_index_temp = DSIndex;
		FOR_EACH_SITE (site)
		{
			DSIndex = ds_index_temp;


			msLogResult(site, DSIndex++,  Enable_Rising_3V[site]);
			msLogResult(site, DSIndex++,  Enable_Falling_3V[site]);
			msLogResult(site, DSIndex++,  Enable_Hyst_3V[site]);

			msLogResult(site, DSIndex++,  Enable_Rising_5V[site]);
			msLogResult(site, DSIndex++,  Enable_Falling_5V[site]);
			msLogResult(site, DSIndex++,  Enable_Hyst_5V[site]);

			msLogResult(site, DSIndex++,  Reset_Rising_3V[site]);
			msLogResult(site, DSIndex++,  Reset_Falling_3V[site]);
			msLogResult(site, DSIndex++,  Reset_Hyst_3V[site]);

			msLogResult(site, DSIndex++,  Reset_Rising_5V[site]);
			msLogResult(site, DSIndex++,  Reset_Falling_5V[site]);
			msLogResult(site, DSIndex++,  Reset_Hyst_5V[site]);

			msLogResult(site, DSIndex++,  POK_Rising_3V[site]);
			msLogResult(site, DSIndex++,  POK_Falling_3V[site]);
			msLogResult(site, DSIndex++,  POK_Hyst_3V[site]);

			msLogResult(site, DSIndex++,  POK_Rising_5V[site]);
			msLogResult(site, DSIndex++,  POK_Falling_5V[site]);
			msLogResult(site, DSIndex++,  POK_Hyst_5V[site]);

		};

		// FMEA
		if(fastBin()) return( msSiteStat( MS_ALL ) );
	}

	// FMEA
	if(fastBin()) return( msSiteStat( MS_ALL ) );


	//////////////////////////////////////
	// Hx pins, including HA, HB and HC
	/////////////////////////////////////

	apu12setcapload( VIO_APU_GP, APU12_FVAWG, VIOForLogicInputThreshold.dAWGArray[0], APU12_10V, APU12_100MA, Tramp( 2.5, 100, 0.1), APU12_PIN_TO_VI );	
	//apu12set(VIO_APU_GP, APU12_FVAWG, VIOForLogicInputThreshold.dAWGArray[0], APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	apu12awgselect(VIO_APU_GP, VIOForLogicInputThreshold.cAwgName, 1, VIOForLogicInputThreshold.iTotalNumPts);

	apu12set(HA_APU_GP, APU12_FVAWG, HA_LA_STRn_LogicInputThreshold.dAWGArray[0], APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	apu12awgselect(HA_APU_GP, HA_LA_STRn_LogicInputThreshold.cAwgName, 1, HA_LA_STRn_LogicInputThreshold.iTotalNumPts);

	apu12set(HB_APU_GP, APU12_FVAWG, HB_LB_SDI_LogicInputThreshold.dAWGArray[0], APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	apu12awgselect(HB_APU_GP, HB_LB_SDI_LogicInputThreshold.cAwgName, 1, HB_LB_SDI_LogicInputThreshold.iTotalNumPts);

	apu12set(HC_APU_GP, APU12_FVAWG, HC_LC_SCK_LogicInputThreshold.dAWGArray[0], APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	apu12awgselect(HC_APU_GP, HC_LC_SCK_LogicInputThreshold.cAwgName, 1, HC_LC_SCK_LogicInputThreshold.iTotalNumPts);


	int	Hx_APU_array1[NUM_SITES] = { HA_APU_S1,	HA_APU_S2,	HA_APU_S3,	HA_APU_S4 },
		Hx_APU_array2[NUM_SITES] = { HB_APU_S1,	HB_APU_S2,	HB_APU_S3,	HB_APU_S4 },
		Hx_APU_array3[NUM_SITES] = { HC_APU_S1,	HC_APU_S2,	HC_APU_S3,	HC_APU_S4 };

	FOR_EACH_SITE( site )
	{
		mcumode	(clock_channel[site], MCU_CLK, 2, psq_select[site], MCU_TRIGNORMAL, 0.0 );
		mcuconnect( clock_channel[site], "APU12_%d, APU12_%d, APU12_%d, APU12_%d", VIO_APU_array[site], Hx_APU_array1[site], Hx_APU_array2[site], Hx_APU_array3[site] );
		//mcuconnect( clock_channel[site], "APU12_%d, APU12_%d, APU12_%d", VIO_APU_array[site], Hx_APU_array1[site], Hx_APU_array2[site] );
	}

	tmMap.dtmux.b.tmux_sel = 17;
	serial.write( tmMap.dtmux );
	serial.run();

	dpinrcvset("SDO", DPIN_RCV_IO, 2.0, 0.5, MS_ALL );

	lwait( 2 MS );
	if (product == A491061)
		mcurun( MCU_NOANALOG, "Hx_Logic_Threshold" );
	else
		mcurun( MCU_NOANALOG, "Hx_Logic_Threshold_107" );

	double HA_Rising_3V		[NUM_SITES];
	double HA_Falling_3V	[NUM_SITES];
	double HA_Hyst_3V		[NUM_SITES];

	double HB_Rising_3V		[NUM_SITES];
	double HB_Falling_3V	[NUM_SITES];
	double HB_Hyst_3V		[NUM_SITES];

	double HC_Rising_3V		[NUM_SITES];
	double HC_Falling_3V	[NUM_SITES];
	double HC_Hyst_3V		[NUM_SITES];

	double HA_Rising_5V		[NUM_SITES];
	double HA_Falling_5V	[NUM_SITES];
	double HA_Hyst_5V		[NUM_SITES];

	double HB_Rising_5V		[NUM_SITES];
	double HB_Falling_5V	[NUM_SITES];
	double HB_Hyst_5V		[NUM_SITES];

	double HC_Rising_5V		[NUM_SITES];
	double HC_Falling_5V	[NUM_SITES];
	double HC_Hyst_5V		[NUM_SITES];

	FOR_EACH_SITE( site )
	{
		num_fails = dpingetfaildata( "SDO", &FailData[0], 12, site );
		//num_fails = dpingetfaildata( "SDO", NULL, -1, site );

		iFailPointer = 0;

		// plug in offline values
		if (drv.is_online == 0)
		{
			num_fails = 12;

			for (int i = 0; i < (sizeof(iOfflineInsertionSteps)/sizeof(int)); i++)
			{
				FailData[i].fail_step= iOfflineInsertionSteps[i];
				srand(time(0));
				int iRandom = (int ( rand() % 5) - 3);
				FailData[i].loop_count = iOfflineInsertionLoops [i]+ iRandom;
			}
		}

		// This test code will attempt to extract as much information as possible,
		// even when one or more AWG slopes failed to yield valid responses

		//////////////////////////
		// Now the HA , 3V VIO
		//////////////////////////

		// First the error checking, only enter the number if the trip point is within the expected step range
		if ( ( FailData[iFailPointer].fail_step >= iGlobalStepStart[0] ) && ( FailData[iFailPointer].fail_step <= iGlobalStepStop[0]) )
		{
			double dTripPoint = (HA_LA_STRn_LogicInputThreshold.iSegmentLength[0] - FailData[iFailPointer].loop_count) + HA_LA_STRn_LogicInputThreshold.iSegmentStartPt[0];
			HA_Rising_3V[site] = HA_LA_STRn_LogicInputThreshold.AWGLoopUp(dTripPoint);
			iFailPointer++; // Only increment the counter when we have a good trip point, otherwise we assume the TM didn't trip and move on
		}	
		else
		{
			HA_Rising_3V[site] = -99.0;
		}

		if ( ( FailData[iFailPointer].fail_step >= iGlobalStepStart[1] ) && ( FailData[iFailPointer].fail_step <= iGlobalStepStop[1]) )
		{
			double dTripPoint = (HA_LA_STRn_LogicInputThreshold.iSegmentLength[1] - FailData[iFailPointer].loop_count) + HA_LA_STRn_LogicInputThreshold.iSegmentStartPt[1];
			HA_Falling_3V[site] = HA_LA_STRn_LogicInputThreshold.AWGLoopUp(dTripPoint);
			if (HA_Rising_3V[site] > 0)
				HA_Hyst_3V[site] = 1E3 * (HA_Rising_3V[site] - HA_Falling_3V[site]);
			else
				HA_Hyst_3V[site] = -99.0;
			iFailPointer++; // Only increment the counter when we have a good trip point, otherwise we assume the TM didn't trip and move on
		}	
		else
		{
			HA_Falling_3V[site] = -99.0;
			HA_Hyst_3V[site] = -99.0;
		}

		// HA, 5V VIO
		if ( ( FailData[iFailPointer].fail_step >= iGlobalStepStart[2] ) && ( FailData[iFailPointer].fail_step <= iGlobalStepStop[2]) )
		{
			double dTripPoint = (HA_LA_STRn_LogicInputThreshold.iSegmentLength[2] - FailData[iFailPointer].loop_count) + HA_LA_STRn_LogicInputThreshold.iSegmentStartPt[2];
			HA_Rising_5V[site] = HA_LA_STRn_LogicInputThreshold.AWGLoopUp(dTripPoint);
			iFailPointer++; // Only increment the counter when we have a good trip point, otherwise we assume the TM didn't trip and move on
		}	
		else
		{
			HA_Rising_5V[site] = -99.0;
		}

		if ( ( FailData[iFailPointer].fail_step >= iGlobalStepStart[3] ) && ( FailData[iFailPointer].fail_step <= iGlobalStepStop[3]) )
		{
			double dTripPoint = (HA_LA_STRn_LogicInputThreshold.iSegmentLength[3] - FailData[iFailPointer].loop_count) + HA_LA_STRn_LogicInputThreshold.iSegmentStartPt[3];
			HA_Falling_5V[site] = HA_LA_STRn_LogicInputThreshold.AWGLoopUp(dTripPoint);
			if (HA_Rising_5V[site] > 0)
				HA_Hyst_5V[site] = 1E3 * (HA_Rising_5V [site] - HA_Falling_5V[site]);
			else
				HA_Hyst_5V[site] = -99.0;
			iFailPointer++; // Only increment the counter when we have a good trip point, otherwise we assume the TM didn't trip and move on
		}	
		else
		{
			HA_Falling_5V[site] = -99.0;
			HA_Hyst_5V[site] = -99.0;
		}

	
		//////////////////////////
		// Now the HB , 3V VIO
		//////////////////////////

		// First the error checking, only enter the number if the trip point is within the expected step range
		if ( ( FailData[iFailPointer].fail_step >= iGlobalStepStart[4] ) && ( FailData[iFailPointer].fail_step <= iGlobalStepStop[4]) )
		{
			double dTripPoint = (HB_LB_SDI_LogicInputThreshold.iSegmentLength[1] - FailData[iFailPointer].loop_count) + HB_LB_SDI_LogicInputThreshold.iSegmentStartPt[1];
			HB_Rising_3V[site] = HB_LB_SDI_LogicInputThreshold.AWGLoopUp(dTripPoint);
			iFailPointer++; // Only increment the counter when we have a good trip point, otherwise we assume the TM didn't trip and move on
		}	
		else
		{
			HB_Rising_3V[site] = -99.0;
		}

		if ( ( FailData[iFailPointer].fail_step >= iGlobalStepStart[5] ) && ( FailData[iFailPointer].fail_step <= iGlobalStepStop[5]) )
		{
			double dTripPoint = (HB_LB_SDI_LogicInputThreshold.iSegmentLength[2] - FailData[iFailPointer].loop_count) + HB_LB_SDI_LogicInputThreshold.iSegmentStartPt[2];
			HB_Falling_3V[site] = HB_LB_SDI_LogicInputThreshold.AWGLoopUp(dTripPoint);
			if (HB_Rising_3V[site] > 0)
				HB_Hyst_3V[site] = 1E3 * (HB_Rising_3V [site] - HB_Falling_3V [site]);
			else
				HB_Hyst_3V[site] = -99.0;
			iFailPointer++; // Only increment the counter when we have a good trip point, otherwise we assume the TM didn't trip and move on
		}	
		else
		{
			HB_Falling_3V[site] = -99.0;
			HB_Hyst_3V[site] = -99.0;
		}

		// HB, 5V VIO
		if ( ( FailData[iFailPointer].fail_step >= iGlobalStepStart[6] ) && ( FailData[iFailPointer].fail_step <= iGlobalStepStop[6]) )
		{
			double dTripPoint = (HB_LB_SDI_LogicInputThreshold.iSegmentLength[3] - FailData[iFailPointer].loop_count) + HB_LB_SDI_LogicInputThreshold.iSegmentStartPt[3];
			HB_Rising_5V[site] = HB_LB_SDI_LogicInputThreshold.AWGLoopUp(dTripPoint);
			iFailPointer++; // Only increment the counter when we have a good trip point, otherwise we assume the TM didn't trip and move on
		}	
		else
		{
			HB_Rising_5V[site] = -99.0;
		}

		if ( ( FailData[iFailPointer].fail_step >= iGlobalStepStart[7] ) && ( FailData[iFailPointer].fail_step <= iGlobalStepStop[7]) )
		{
			double dTripPoint = (HB_LB_SDI_LogicInputThreshold.iSegmentLength[4] - FailData[iFailPointer].loop_count) + HB_LB_SDI_LogicInputThreshold.iSegmentStartPt[4];
			HB_Falling_5V[site] = HB_LB_SDI_LogicInputThreshold.AWGLoopUp(dTripPoint);
			if (HB_Rising_5V[site] > 0)
				HB_Hyst_5V[site] = 1E3 * (HB_Rising_5V [site] - HB_Falling_5V [site]);
			else
				HB_Hyst_5V[site] = -99.0;
			iFailPointer++; // Only increment the counter when we have a good trip point, otherwise we assume the TM didn't trip and move on
		}	
		else
		{
			HB_Falling_5V[site] = -99.0;
			HB_Hyst_5V[site] = -99.0;
		}

		//////////////////////////
		// Now the HC , 3V VIO
		//////////////////////////

		// First the error checking, only enter the number if the trip point is within the expected step range
		if ( ( FailData[iFailPointer].fail_step >= iGlobalStepStart[8] ) && ( FailData[iFailPointer].fail_step <= iGlobalStepStop[8]) )
		{
			double dTripPoint = (HC_LC_SCK_LogicInputThreshold.iSegmentLength[1] - FailData[iFailPointer].loop_count) + HC_LC_SCK_LogicInputThreshold.iSegmentStartPt[1];
			HC_Rising_3V[site] = HC_LC_SCK_LogicInputThreshold.AWGLoopUp(dTripPoint);
			iFailPointer++; // Only increment the counter when we have a good trip point, otherwise we assume the TM didn't trip and move on
		}	
		else
		{
			HC_Rising_3V[site] = -99.0;
		}

		if ( ( FailData[iFailPointer].fail_step >= iGlobalStepStart[9] ) && ( FailData[iFailPointer].fail_step <= iGlobalStepStop[9]) )
		{
			double dTripPoint = (HC_LC_SCK_LogicInputThreshold.iSegmentLength[2] - FailData[iFailPointer].loop_count) + HC_LC_SCK_LogicInputThreshold.iSegmentStartPt[2];
			HC_Falling_3V[site] = HC_LC_SCK_LogicInputThreshold.AWGLoopUp(dTripPoint);
			if (HC_Rising_3V[site] > 0)
				HC_Hyst_3V[site] = 1E3 * (HC_Rising_3V [site] -HC_Falling_3V [site]);
			else
				HC_Hyst_3V[site] = -99.0;
			iFailPointer++; // Only increment the counter when we have a good trip point, otherwise we assume the TM didn't trip and move on
		}	
		else
		{
			HC_Falling_3V[site] = -99.0;
			HC_Hyst_3V[site] = -99.0;
		}

		// HC, 5V VIO
		if ( ( FailData[iFailPointer].fail_step >= iGlobalStepStart[10] ) && ( FailData[iFailPointer].fail_step <= iGlobalStepStop[10]) )
		{
			double dTripPoint = (HC_LC_SCK_LogicInputThreshold.iSegmentLength[3] - FailData[iFailPointer].loop_count) + HC_LC_SCK_LogicInputThreshold.iSegmentStartPt[3];
			HC_Rising_5V[site] = HC_LC_SCK_LogicInputThreshold.AWGLoopUp(dTripPoint);
			iFailPointer++; // Only increment the counter when we have a good trip point, otherwise we assume the TM didn't trip and move on
		}	
		else
		{
			HC_Rising_5V[site] = -99.0;
		}

		if ( ( FailData[iFailPointer].fail_step >= iGlobalStepStart[11] ) && ( FailData[iFailPointer].fail_step <= iGlobalStepStop[11]) )
		{
			double dTripPoint = (HC_LC_SCK_LogicInputThreshold.iSegmentLength[4] - FailData[iFailPointer].loop_count) + HC_LC_SCK_LogicInputThreshold.iSegmentStartPt[4];
			HC_Falling_5V[site] = HC_LC_SCK_LogicInputThreshold.AWGLoopUp(dTripPoint);
			if (HC_Rising_5V[site] > 0)
				HC_Hyst_5V[site] = 1E3 * (HC_Rising_5V [site] -HC_Falling_5V [site]);
			else
				HC_Hyst_5V[site] = -99.0;
			iFailPointer++; // Only increment the counter when we have a good trip point, otherwise we assume the TM didn't trip and move on
		}	
		else
		{
			HC_Falling_5V[site] = -99.0;
			HC_Hyst_5V[site] = -99.0;
		}

	}

	apu12set(HA_APU_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	apu12set(HB_APU_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	apu12set(HC_APU_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );

	FOR_EACH_SITE( site )
	{
		mcumode	(clock_channel[site], MCU_OFF, 2, psq_select[site], MCU_TRIGNORMAL, 0.0 );
		mcuconnect( MCU_CHLOFF, "APU12_%d, APU12_%d, APU12_%d, APU12_%d", VIO_APU_array[site], Hx_APU_array1[site], Hx_APU_array2[site], Hx_APU_array3[site] );

	}


	ds_index_temp = DSIndex;
	FOR_EACH_SITE (site)
	{
		DSIndex = ds_index_temp;

		msLogResult(site, DSIndex++, HA_Rising_3V[site]);
		msLogResult(site, DSIndex++, HA_Falling_3V[site]);
		msLogResult(site, DSIndex++, HA_Hyst_3V[site]);

		msLogResult(site, DSIndex++, HA_Rising_5V[site]);
		msLogResult(site, DSIndex++, HA_Falling_5V[site]);
		msLogResult(site, DSIndex++, HA_Hyst_5V[site]);

		msLogResult(site, DSIndex++, HB_Rising_3V[site]);
		msLogResult(site, DSIndex++, HB_Falling_3V[site]);
		msLogResult(site, DSIndex++, HB_Hyst_3V[site]);

		msLogResult(site, DSIndex++, HB_Rising_5V[site]);
		msLogResult(site, DSIndex++, HB_Falling_5V[site]);
		msLogResult(site, DSIndex++, HB_Hyst_5V[site]);

		msLogResult(site, DSIndex++, HC_Rising_3V[site]);
		msLogResult(site, DSIndex++, HC_Falling_3V[site]);
		msLogResult(site, DSIndex++, HC_Hyst_3V[site]);

		msLogResult(site, DSIndex++, HC_Rising_5V[site]);
		msLogResult(site, DSIndex++, HC_Falling_5V[site]);
		msLogResult(site, DSIndex++, HC_Hyst_5V[site]);
	};

	// FMEA
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	//////////////////////////////////////
	// Lx pins, including LA, LB and LC
	/////////////////////////////////////
	lwait (5 MS);

	apu12setcapload( VIO_APU_GP, APU12_FVAWG, VIOForLogicInputThreshold.dAWGArray[0], APU12_10V, APU12_100MA, Tramp( 2.5, 100, 0.1), APU12_PIN_TO_VI );
	//apu12set(VIO_APU_GP, APU12_FVAWG, VIOForLogicInputThreshold.dAWGArray[0], APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	apu12awgselect(VIO_APU_GP, VIOForLogicInputThreshold.cAwgName, 1, VIOForLogicInputThreshold.iTotalNumPts);

	apu12set(LA_APU_GP, APU12_FVAWG, HA_LA_STRn_LogicInputThreshold.dAWGArray[0], APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	apu12awgselect(LA_APU_GP, HA_LA_STRn_LogicInputThreshold.cAwgName, 1, HA_LA_STRn_LogicInputThreshold.iTotalNumPts);

	apu12set(LB_APU_GP, APU12_FVAWG, HB_LB_SDI_LogicInputThreshold.dAWGArray[0], APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	apu12awgselect(LB_APU_GP, HB_LB_SDI_LogicInputThreshold.cAwgName, 1, HB_LB_SDI_LogicInputThreshold.iTotalNumPts);

	apu12set(LC_APU_GP, APU12_FVAWG, HC_LC_SCK_LogicInputThreshold.dAWGArray[0], APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	apu12awgselect(LC_APU_GP, HC_LC_SCK_LogicInputThreshold.cAwgName, 1, HC_LC_SCK_LogicInputThreshold.iTotalNumPts);


	int	Lx_APU_array1[NUM_SITES] = { LA_APU_S1,	LA_APU_S2,	LA_APU_S3,	LA_APU_S4 },
		Lx_APU_array2[NUM_SITES] = { LB_APU_S1,	LB_APU_S2,	LB_APU_S3,	LB_APU_S4 },
		Lx_APU_array3[NUM_SITES] = { LC_APU_S1,	LC_APU_S2,	LC_APU_S3,	LC_APU_S4 };

	FOR_EACH_SITE( site )
	{
		mcumode	(clock_channel[site], MCU_CLK, 2, psq_select[site], MCU_TRIGNORMAL, 0.0 );
		mcuconnect( clock_channel[site], "APU12_%d, APU12_%d, APU12_%d, APU12_%d", VIO_APU_array[site], Lx_APU_array1[site], Lx_APU_array2[site], Lx_APU_array3[site]);
	}

	lwait( 10 MS );
	if (product == A491061)
		mcurun( MCU_NOANALOG, "Lx_Logic_Threshold" );
	else
		mcurun( MCU_NOANALOG, "Lx_Logic_Threshold_107" );

	double LA_Rising_3V		[NUM_SITES];
	double LA_Falling_3V	[NUM_SITES];
	double LA_Hyst_3V		[NUM_SITES];

	double LB_Rising_3V		[NUM_SITES];
	double LB_Falling_3V	[NUM_SITES];
	double LB_Hyst_3V		[NUM_SITES];

	double LC_Rising_3V		[NUM_SITES];
	double LC_Falling_3V	[NUM_SITES];
	double LC_Hyst_3V		[NUM_SITES];

	double LA_Rising_5V		[NUM_SITES];
	double LA_Falling_5V	[NUM_SITES];
	double LA_Hyst_5V		[NUM_SITES];

	double LB_Rising_5V		[NUM_SITES];
	double LB_Falling_5V	[NUM_SITES];
	double LB_Hyst_5V		[NUM_SITES];

	double LC_Rising_5V		[NUM_SITES];
	double LC_Falling_5V	[NUM_SITES];
	double LC_Hyst_5V		[NUM_SITES];


	FOR_EACH_SITE( site )
	{
		num_fails = dpingetfaildata( "SDO", FailData, 12, site );

		iFailPointer = 0;

		// plug in offline values
		if (drv.is_online == 0)
		{
			num_fails = 12;

			for (int i = 0; i < (sizeof(iOfflineInsertionSteps)/sizeof(int)); i++)
			{
				FailData[i].fail_step= iOfflineInsertionSteps[i];
				srand(time(0));
				int iRandom = (int ( rand() % 5) - 3);
				FailData[i].loop_count = iOfflineInsertionLoops [i]+ iRandom;
			}
		}

		// This test code will attempt to extract as much information as possible,
		// even when one or more AWG slopes failed to yield valid responses

		//////////////////////////
		// Now the LA , 3V VIO
		//////////////////////////

		// First the error checking, only enter the number if the trip point is within the expected step range
		if ( ( FailData[iFailPointer].fail_step >= iGlobalStepStart[0] ) && ( FailData[iFailPointer].fail_step <= iGlobalStepStop[0]) )
		{
			double dTripPoint = (HA_LA_STRn_LogicInputThreshold.iSegmentLength[0] - FailData[iFailPointer].loop_count) + HA_LA_STRn_LogicInputThreshold.iSegmentStartPt[0];
			LA_Rising_3V[site] = HA_LA_STRn_LogicInputThreshold.AWGLoopUp(dTripPoint);
			iFailPointer++; // Only increment the counter when we have a good trip point, otherwise we assume the TM didn't trip and move on
		}	
		else
		{
			LA_Rising_3V[site] = -99.0;
		}

		if ( ( FailData[iFailPointer].fail_step >= iGlobalStepStart[1] ) && ( FailData[iFailPointer].fail_step <= iGlobalStepStop[1]) )
		{
			double dTripPoint = (HA_LA_STRn_LogicInputThreshold.iSegmentLength[1] - FailData[iFailPointer].loop_count) + HA_LA_STRn_LogicInputThreshold.iSegmentStartPt[1];
			LA_Falling_3V[site] = HA_LA_STRn_LogicInputThreshold.AWGLoopUp(dTripPoint);
			if (LA_Rising_3V[site] > 0)
				LA_Hyst_3V[site] = 1E3 * (LA_Rising_3V [site] - LA_Falling_3V[site]);
			else
				LA_Hyst_3V[site] = -99.0;
			iFailPointer++; // Only increment the counter when we have a good trip point, otherwise we assume the TM didn't trip and move on
		}	
		else
		{
			LA_Falling_3V[site] = -99.0;
			LA_Hyst_3V[site] = -99.0;
		}

		// LA, 5V VIO
		if ( ( FailData[iFailPointer].fail_step >= iGlobalStepStart[2] ) && ( FailData[iFailPointer].fail_step <= iGlobalStepStop[2]) )
		{
			double dTripPoint = (HA_LA_STRn_LogicInputThreshold.iSegmentLength[2] - FailData[iFailPointer].loop_count) + HA_LA_STRn_LogicInputThreshold.iSegmentStartPt[2];
			LA_Rising_5V[site] = HA_LA_STRn_LogicInputThreshold.AWGLoopUp(dTripPoint);
			iFailPointer++; // Only increment the counter when we have a good trip point, otherwise we assume the TM didn't trip and move on
		}	
		else
		{
			LA_Rising_5V[site] = -99.0;
		}

		if ( ( FailData[iFailPointer].fail_step >= iGlobalStepStart[3] ) && ( FailData[iFailPointer].fail_step <= iGlobalStepStop[3]) )
		{
			double dTripPoint = (HA_LA_STRn_LogicInputThreshold.iSegmentLength[3] - FailData[iFailPointer].loop_count) + HA_LA_STRn_LogicInputThreshold.iSegmentStartPt[3];
			LA_Falling_5V[site] = HA_LA_STRn_LogicInputThreshold.AWGLoopUp(dTripPoint);
			if (LA_Rising_5V[site] > 0)
				LA_Hyst_5V[site] = 1E3 * (LA_Rising_5V [site] - LA_Falling_5V[site]);
			else
				LA_Hyst_5V[site] = -99.0;
			iFailPointer++; // Only increment the counter when we have a good trip point, otherwise we assume the TM didn't trip and move on
		}	
		else
		{
			LA_Falling_5V[site] = -99.0;
			LA_Hyst_5V[site] = -99.0;
		}

	
		//////////////////////////
		// Now the LB , 3V VIO
		//////////////////////////

		// First the error checking, only enter the number if the trip point is within the expected step range
		if ( ( FailData[iFailPointer].fail_step >= iGlobalStepStart[4] ) && ( FailData[iFailPointer].fail_step <= iGlobalStepStop[4]) )
		{
			double dTripPoint = (HB_LB_SDI_LogicInputThreshold.iSegmentLength[1] - FailData[iFailPointer].loop_count) + HB_LB_SDI_LogicInputThreshold.iSegmentStartPt[1];
			LB_Rising_3V[site] = HB_LB_SDI_LogicInputThreshold.AWGLoopUp(dTripPoint);
			iFailPointer++; // Only increment the counter when we have a good trip point, otherwise we assume the TM didn't trip and move on
		}	
		else
		{
			LB_Rising_3V[site] = -99.0;
		}

		if ( ( FailData[iFailPointer].fail_step >= iGlobalStepStart[5] ) && ( FailData[iFailPointer].fail_step <= iGlobalStepStop[5]) )
		{
			double dTripPoint = (HB_LB_SDI_LogicInputThreshold.iSegmentLength[2] - FailData[iFailPointer].loop_count) + HB_LB_SDI_LogicInputThreshold.iSegmentStartPt[2];
			LB_Falling_3V[site] = HB_LB_SDI_LogicInputThreshold.AWGLoopUp(dTripPoint);
			if (LB_Rising_3V[site] > 0)
				LB_Hyst_3V[site] = 1E3 * (LB_Rising_3V [site] - LB_Falling_3V[site]);
			else
				LB_Hyst_3V[site] = -99.0;
			iFailPointer++; // Only increment the counter when we have a good trip point, otherwise we assume the TM didn't trip and move on
		}	
		else
		{
			LB_Falling_3V[site] = -99.0;
			LB_Hyst_3V[site] = -99.0;
		}

		// LB, 5V VIO
		if ( ( FailData[iFailPointer].fail_step >= iGlobalStepStart[6] ) && ( FailData[iFailPointer].fail_step <= iGlobalStepStop[6]) )
		{
			double dTripPoint = (HB_LB_SDI_LogicInputThreshold.iSegmentLength[3] - FailData[iFailPointer].loop_count) + HB_LB_SDI_LogicInputThreshold.iSegmentStartPt[3];
			LB_Rising_5V[site] = HB_LB_SDI_LogicInputThreshold.AWGLoopUp(dTripPoint);
			iFailPointer++; // Only increment the counter when we have a good trip point, otherwise we assume the TM didn't trip and move on
		}	
		else
		{
			LB_Rising_5V[site] = -99.0;
		}

		if ( ( FailData[iFailPointer].fail_step >= iGlobalStepStart[7] ) && ( FailData[iFailPointer].fail_step <= iGlobalStepStop[7]) )
		{
			double dTripPoint = (HB_LB_SDI_LogicInputThreshold.iSegmentLength[4] - FailData[iFailPointer].loop_count) + HB_LB_SDI_LogicInputThreshold.iSegmentStartPt[4];
			LB_Falling_5V[site] = HB_LB_SDI_LogicInputThreshold.AWGLoopUp(dTripPoint);
			if (LB_Rising_5V[site] > 0)
				LB_Hyst_5V[site] = 1E3 * (LB_Rising_5V [site] - LB_Falling_5V[site]);
			else
				LB_Hyst_5V[site] = -99.0;
			iFailPointer++; // Only increment the counter when we have a good trip point, otherwise we assume the TM didn't trip and move on
		}	
		else
		{
			LB_Falling_5V[site] = -99.0;
			LB_Hyst_5V[site] = -99.0;
		}

		//////////////////////////
		// Now the LC , 3V VIO
		//////////////////////////

		// First the error checking, only enter the number if the trip point is within the expected step range
		if ( ( FailData[iFailPointer].fail_step >= iGlobalStepStart[8] ) && ( FailData[iFailPointer].fail_step <= iGlobalStepStop[8]) )
		{
			double dTripPoint = (HC_LC_SCK_LogicInputThreshold.iSegmentLength[1] - FailData[iFailPointer].loop_count) + HC_LC_SCK_LogicInputThreshold.iSegmentStartPt[1];
			LC_Rising_3V[site] = HC_LC_SCK_LogicInputThreshold.AWGLoopUp(dTripPoint);
			iFailPointer++; // Only increment the counter when we have a good trip point, otherwise we assume the TM didn't trip and move on
		}	
		else
		{
			LC_Rising_3V[site] = -99.0;
		}

		if ( ( FailData[iFailPointer].fail_step >= iGlobalStepStart[9] ) && ( FailData[iFailPointer].fail_step <= iGlobalStepStop[9]) )
		{
			double dTripPoint = (HC_LC_SCK_LogicInputThreshold.iSegmentLength[2] - FailData[iFailPointer].loop_count) + HC_LC_SCK_LogicInputThreshold.iSegmentStartPt[2];
			LC_Falling_3V[site] = HC_LC_SCK_LogicInputThreshold.AWGLoopUp(dTripPoint);
			if (LC_Rising_3V[site] > 0)
				LC_Hyst_3V[site] = 1E3 * (LC_Rising_3V [site] - LC_Falling_3V[site]);
			else
				LC_Hyst_3V[site] = -99.0;
			iFailPointer++; // Only increment the counter when we have a good trip point, otherwise we assume the TM didn't trip and move on
		}	
		else
		{
			LC_Falling_3V[site] = -99.0;
			LC_Hyst_3V[site] = -99.0;
		}

		// LC, 5V VIO
		if ( ( FailData[iFailPointer].fail_step >= iGlobalStepStart[10] ) && ( FailData[iFailPointer].fail_step <= iGlobalStepStop[10]) )
		{
			double dTripPoint = (HC_LC_SCK_LogicInputThreshold.iSegmentLength[3] - FailData[iFailPointer].loop_count) + HC_LC_SCK_LogicInputThreshold.iSegmentStartPt[3];
			LC_Rising_5V[site] = HC_LC_SCK_LogicInputThreshold.AWGLoopUp(dTripPoint);
			iFailPointer++; // Only increment the counter when we have a good trip point, otherwise we assume the TM didn't trip and move on
		}	
		else
		{
			LC_Rising_5V[site] = -99.0;
		}

		if ( ( FailData[iFailPointer].fail_step >= iGlobalStepStart[11] ) && ( FailData[iFailPointer].fail_step <= iGlobalStepStop[11]) )
		{
			double dTripPoint = (HC_LC_SCK_LogicInputThreshold.iSegmentLength[4] - FailData[iFailPointer].loop_count) + HC_LC_SCK_LogicInputThreshold.iSegmentStartPt[4];
			LC_Falling_5V[site] = HC_LC_SCK_LogicInputThreshold.AWGLoopUp(dTripPoint);
			if (LC_Rising_5V[site] > 0)
				LC_Hyst_5V[site] = 1E3 * (LC_Rising_5V [site] -LC_Falling_5V [site]);
			else
				LC_Hyst_5V[site] = -99.0;
			iFailPointer++; // Only increment the counter when we have a good trip point, otherwise we assume the TM didn't trip and move on
		}	
		else
		{
			LC_Falling_5V[site] = -99.0;
			LC_Hyst_5V[site] = -99.0;
		}

	}

	apu12set(LA_APU_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	apu12set(LB_APU_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	apu12set(LC_APU_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );

	FOR_EACH_SITE( site )
	{
		mcumode	(clock_channel[site], MCU_OFF, 2, psq_select[site], MCU_TRIGNORMAL, 0.0 );
		mcuconnect( MCU_CHLOFF, "APU12_%d, APU12_%d, APU12_%d, APU12_%d", VIO_APU_array[site], Hx_APU_array1[site], Hx_APU_array2[site], Hx_APU_array3[site] );
	}


	ds_index_temp = DSIndex;
	FOR_EACH_SITE (site)
	{
		DSIndex = ds_index_temp;

		msLogResult(site, DSIndex++, LA_Rising_3V[site]);
		msLogResult(site, DSIndex++, LA_Falling_3V[site]);
		msLogResult(site, DSIndex++, LA_Hyst_3V[site]);

		msLogResult(site, DSIndex++, LA_Rising_5V[site]);
		msLogResult(site, DSIndex++, LA_Falling_5V[site]);
		msLogResult(site, DSIndex++, LA_Hyst_5V[site]);

		msLogResult(site, DSIndex++, LB_Rising_3V[site]);
		msLogResult(site, DSIndex++, LB_Falling_3V[site]);
		msLogResult(site, DSIndex++, LB_Hyst_3V[site]);

		msLogResult(site, DSIndex++, LB_Rising_5V[site]);
		msLogResult(site, DSIndex++, LB_Falling_5V[site]);
		msLogResult(site, DSIndex++, LB_Hyst_5V[site]);

		msLogResult(site, DSIndex++, LC_Rising_3V[site]);
		msLogResult(site, DSIndex++, LC_Falling_3V[site]);
		msLogResult(site, DSIndex++, LC_Hyst_3V[site]);

		msLogResult(site, DSIndex++, LC_Rising_5V[site]);
		msLogResult(site, DSIndex++, LC_Falling_5V[site]);
		msLogResult(site, DSIndex++, LC_Hyst_5V[site]);
	};

	// FMEA
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	///////////////////////////
	// STRN PIN
	///////////////////////////

	// Put tp_str_n on SDO
	tmMap.dtmux.b.tmux_sel = 4; //   tp_str_n 	4	external pin	STRN pin
	serial.write( tmMap.dtmux );
	serial.run();
	
	// Tristate the STRn pin
	dpinforce( "STRn", "Z", DIG_HI, DIG_LO, MS_ALL );

	// Now add APU
	cbitclose(C11_APUTOLSSX_OR_SPI_IN_GP);
	apu12setcapload( VIO_APU_GP, APU12_FVAWG, 3.0, APU12_10V, APU12_100MA, Tramp( 2.5, 100, 0.1), APU12_PIN_TO_VI );
	//apu12set(VIO_APU_GP, APU12_FV, 3.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	lwait (3 MS);

	// 3V
	apu12set(STRN_APU_GP, APU12_FVAWG, AWGLogicInputThreshold3V.dAWGArray[0], APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	apu12awgselect(STRN_APU_GP, AWGLogicInputThreshold3V.cAwgName, 1, AWGLogicInputThreshold3V.iTotalNumPts);

	apu12set(SDO_APU_GP, APU12_FI, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	apu12adcmode(SDO_APU_GP, APU12_MV, 1 );
	// Assuming 1.3V SDO threshold, assuming the waveform will be low to high, then high to low, subject to change when debugging
	apu12setwhereat(SDO_APU_GP,		AWGLogicInputThreshold3V.iSegmentStartPt[0], AWGLogicInputThreshold3V.iSegmentStopPt[0], 1.5, APU12_ABOVE_THRESH, \
									AWGLogicInputThreshold3V.iSegmentStartPt[1], AWGLogicInputThreshold3V.iSegmentStopPt[1], 1.5, APU12_BELOW_THRESH );

	mcuconnect	( MCU_CH0, "GROUP%d GROUP%d", STRN_APU_GP, SDO_APU_GP );

	mcurun		( AWGLogicInputThreshold3V.cSeq ,MCU_NODIGITAL );

	//Optional name array, can delete once apu12 whereat works
	//namearray( "S3VOut", NAMEARRAY_APU12ADC, SDO_APU_GP, 1 );

	// Subject to change in debugging
	Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD1 ), rsRising, NUM_SITES, 1.0, 110);
	Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD2 ), rsFalling, NUM_SITES, 1.0, 100);

	FOR_EACH_SITE (site)
	{
		start = AWGLogicInputThreshold3V.iSegmentStartPt[0];
		stop = AWGLogicInputThreshold3V.iSegmentStopPt[0];

		if ( (rsRising[site].value > start) && (rsRising[site].value < stop) )
			dRisingV [site] = AWGLogicInputThreshold3V.AWGLoopUp (rsRising[site].value);
		else
			dRisingV [site] = -99.0;

		start = AWGLogicInputThreshold3V.iSegmentStartPt[1];
		stop = AWGLogicInputThreshold3V.iSegmentStopPt[1];

		if ( (rsFalling[site].value > start) && (rsFalling[site].value < stop) )
			dFalllingV [site] = AWGLogicInputThreshold3V.AWGLoopUp (rsFalling[site].value);
		else
			dFalllingV [site] = -99.0;

		if ( ( dRisingV [site] != -99.0) && (dFalllingV [site] != -99.0) )
			dHystV[site] = 1000.0* (dRisingV[site] - dFalllingV[site]);
		else
			dHystV[site] = -99.0;
	}

	ds_index_temp = DSIndex;	
	FOR_EACH_SITE (site)
	{
		DSIndex = ds_index_temp;

		msLogResult(site, DSIndex++, dRisingV[site]);
		msLogResult(site, DSIndex++, dFalllingV[site]);
		msLogResult(site, DSIndex++, dHystV[site]);
	};	


	// 5V
	if (product == A491061)
		apu12set(VIO_APU_GP, APU12_FV, 5.5, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	else
	{
		cbitopen(C11_APUTOLSSX_OR_SPI_IN_GP);
		lwait (3 MS);

		custMap.config6.b7.VLR = 1;
		serial.write (custMap.config6);
		serial.run();

		cbitclose(C11_APUTOLSSX_OR_SPI_IN_GP);
		lwait (3 MS);
	}
	lwait (1 MS);

	apu12set(STRN_APU_GP, APU12_FVAWG, AWGLogicInputThreshold5V.dAWGArray[0], APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	apu12awgselect(STRN_APU_GP, AWGLogicInputThreshold5V.cAwgName, 1, AWGLogicInputThreshold5V.iTotalNumPts);

	apu12set(SDO_APU_GP, APU12_FI, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	//apu12adcmode(SDO_APU_GP, APU12_MV, 1 );
	// Assuming 1.5V SDO threshold, assuming the waveform will be low to high, then high to low, subject to change when debugging
	apu12setwhereat(SDO_APU_GP, AWGLogicInputThreshold5V.iSegmentStartPt[0], AWGLogicInputThreshold5V.iSegmentStopPt[0], 1.5, APU12_ABOVE_THRESH, \
								AWGLogicInputThreshold5V.iSegmentStartPt[1], AWGLogicInputThreshold5V.iSegmentStopPt[1], 1.5, APU12_BELOW_THRESH );

	mcuconnect	( MCU_CH0, "GROUP%d GROUP%d", STRN_APU_GP, SDO_APU_GP );

	mcurun		( AWGLogicInputThreshold5V.cSeq ,MCU_NODIGITAL );

	//Optional name array, can delete once apu12 whereat works
	//namearray( "L3VOut", NAMEARRAY_APU12ADC, SDO_APU_GP, 1 );

	
	// Subject to change in debugging
	Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD1 ), rsRising, NUM_SITES, 1.0, 130);
	Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD2 ), rsFalling, NUM_SITES, 1.0, 180);

	FOR_EACH_SITE (site)
	{
		start = AWGLogicInputThreshold5V.iSegmentStartPt[0];
		stop = AWGLogicInputThreshold5V.iSegmentStopPt[0];

		if ( (rsRising[site].value > start) && (rsRising[site].value < stop) )
			dRisingV [site] = AWGLogicInputThreshold5V.AWGLoopUp (rsRising[site].value);
		else
			dRisingV [site] = -99.0;

		start = AWGLogicInputThreshold5V.iSegmentStartPt[1];
		stop = AWGLogicInputThreshold5V.iSegmentStopPt[1];

		if ( (rsFalling[site].value > start) && (rsFalling[site].value < stop) )
			dFalllingV [site] = AWGLogicInputThreshold5V.AWGLoopUp (rsFalling[site].value);
		else
			dFalllingV [site] = -99.0;

		if ( ( dRisingV [site] != -99.0) && (dFalllingV [site] != -99.0) )
			dHystV[site] = 1000.0* (dRisingV[site] - dFalllingV[site]);
		else
			dHystV[site] = -99.0;
	}

	mcuconnect	( MCU_CHLOFF, "GROUP%d GROUP%d", STRN_APU_GP, SDO_APU_GP );
	apu12set(STRN_APU_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );

	ds_index_temp = DSIndex;	
	FOR_EACH_SITE (site)
	{
		DSIndex = ds_index_temp;

		msLogResult(site, DSIndex++, dRisingV[site]);
		msLogResult(site, DSIndex++, dFalllingV[site]);
		msLogResult(site, DSIndex++, dHystV[site]);
	};	

	///////////////////////////
	// SDI PIN
	///////////////////////////
	cbitopen(C11_APUTOLSSX_OR_SPI_IN_GP);
	lwait (3 MS);

	// Put tp_sdi on SDO
	tmMap.dtmux.b.tmux_sel = 6; // tp_sdi 	6	external pin	SDI pin
	serial.write( tmMap.dtmux );
	serial.run();

	// 3V
	if (product == A491061)
//		apu12set(VIO_APU_GP, APU12_FV, 3.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
		apu12setcapload( VIO_APU_GP, APU12_FV, 3.0, APU12_10V, APU12_100MA, Tramp( 2.5, 100, 0.1), APU12_PIN_TO_VI );
	else
	{
		custMap.config6.b7.VLR = 0;
		serial.write (custMap.config6);
		serial.run();
	}
	lwait (3 MS);

	cbitclose(C11_APUTOLSSX_OR_SPI_IN_GP);
	lwait (3 MS);

	// Tristate the STRn pin
	dpinforce( "SDI", "Z", DIG_HI, DIG_LO, MS_ALL );

	apu12set(SDI_APU_GP, APU12_FVAWG, AWGLogicInputThreshold3V.dAWGArray[0], APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	apu12awgselect(SDI_APU_GP, AWGLogicInputThreshold3V.cAwgName, 1, AWGLogicInputThreshold3V.iTotalNumPts);

	apu12set(SDO_APU_GP, APU12_FI, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	apu12adcmode(SDO_APU_GP, APU12_MV, 1 );
	// Assuming 1.3V SDO threshold, assuming the waveform will be low to high, then high to low, subject to change when debugging
	apu12setwhereat(SDO_APU_GP, AWGLogicInputThreshold3V.iSegmentStartPt[0], AWGLogicInputThreshold3V.iSegmentStopPt[0], 1.5, APU12_ABOVE_THRESH , \
								AWGLogicInputThreshold3V.iSegmentStartPt[1], AWGLogicInputThreshold3V.iSegmentStopPt[1], 1.5, APU12_BELOW_THRESH );

	mcuconnect	( MCU_CH0, "GROUP%d GROUP%d", SDI_APU_GP, SDO_APU_GP );

	mcurun		( AWGLogicInputThreshold3V.cSeq ,MCU_NODIGITAL );

	//Optional name array, can delete once apu12 whereat works
	//namearray( "SC3VOut", NAMEARRAY_APU12ADC, SDO_APU_GP, 1 );

	
	// Subject to change in debugging
	Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD1 ), rsRising, NUM_SITES, 1.0, 130);
	Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD2 ), rsFalling, NUM_SITES, 1.0, 180);

	FOR_EACH_SITE (site)
	{
		start = AWGLogicInputThreshold3V.iSegmentStartPt[0];
		stop = AWGLogicInputThreshold3V.iSegmentStopPt[0];

		if ( (rsRising[site].value > start) && (rsRising[site].value < stop) )
			dRisingV [site] = AWGLogicInputThreshold3V.AWGLoopUp (rsRising[site].value);
		else
			dRisingV [site] = -99.0;

		start = AWGLogicInputThreshold3V.iSegmentStartPt[1];
		stop = AWGLogicInputThreshold3V.iSegmentStopPt[1];

		if ( (rsFalling[site].value > start) && (rsFalling[site].value < stop) )
			dFalllingV [site] = AWGLogicInputThreshold3V.AWGLoopUp (rsFalling[site].value);
		else
			dFalllingV [site] = -99.0;

		if ( ( dRisingV [site] != -99.0) && (dFalllingV [site] != -99.0) )
			dHystV[site] = 1000.0* (dRisingV[site] - dFalllingV[site]);
		else
			dHystV[site] = -99.0;
	}

	ds_index_temp = DSIndex;	
	FOR_EACH_SITE (site)
	{
		DSIndex = ds_index_temp;

		msLogResult(site, DSIndex++, dRisingV[site]);
		msLogResult(site, DSIndex++, dFalllingV[site]);
		msLogResult(site, DSIndex++, dHystV[site]);
	};	

	// 5V	
	if (product == A491061)
		apu12set(VIO_APU_GP, APU12_FV, 5.5, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	else
	{
		cbitopen(C11_APUTOLSSX_OR_SPI_IN_GP);
		lwait (3 MS);

		custMap.config6.b7.VLR = 1;
		serial.write (custMap.config6);
		serial.run();

		cbitclose(C11_APUTOLSSX_OR_SPI_IN_GP);
		lwait (3 MS);
	}
	lwait (3 MS);

	apu12set(SDI_APU_GP, APU12_FVAWG, AWGLogicInputThreshold5V.dAWGArray[0], APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	apu12awgselect(SDI_APU_GP, AWGLogicInputThreshold5V.cAwgName, 1, AWGLogicInputThreshold5V.iTotalNumPts);

	apu12set(SDO_APU_GP, APU12_FI, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	//apu12adcmode(SDO_APU_GP, APU12_MV, 1 );
	// Assuming 1.5V SDO threshold, assuming the waveform will be low to high, then high to low, subject to change when debugging
	apu12setwhereat(SDO_APU_GP, AWGLogicInputThreshold5V.iSegmentStartPt[0], AWGLogicInputThreshold5V.iSegmentStopPt[0], 1.5, APU12_ABOVE_THRESH , \
								AWGLogicInputThreshold5V.iSegmentStartPt[1], AWGLogicInputThreshold5V.iSegmentStopPt[1], 1.5, APU12_BELOW_THRESH );

	mcuconnect	( MCU_CH0, "GROUP%d GROUP%d", SDI_APU_GP, SDO_APU_GP );

	mcurun		( AWGLogicInputThreshold5V.cSeq ,MCU_NODIGITAL );

	//Optional name array, can delete once apu12 whereat works
	//namearray( "SDI5VOut", NAMEARRAY_APU12ADC, SDO_APU_GP, 1 );

	
	// Subject to change in debugging
	Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD1 ), rsRising, NUM_SITES, 1.0, 130);
	Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD2 ), rsFalling, NUM_SITES, 1.0, 180);

	FOR_EACH_SITE (site)
	{
		start = AWGLogicInputThreshold5V.iSegmentStartPt[0];
		stop = AWGLogicInputThreshold5V.iSegmentStopPt[0];

		if ( (rsRising[site].value > start) && (rsRising[site].value < stop) )
			dRisingV [site] = AWGLogicInputThreshold5V.AWGLoopUp (rsRising[site].value);
		else
			dRisingV [site] = -99.0;

		start = AWGLogicInputThreshold5V.iSegmentStartPt[1];
		stop = AWGLogicInputThreshold5V.iSegmentStopPt[1];

		if ( (rsFalling[site].value > start) && (rsFalling[site].value < stop) )
			dFalllingV [site] = AWGLogicInputThreshold5V.AWGLoopUp (rsFalling[site].value);
		else
			dFalllingV [site] = -99.0;

		if ( ( dRisingV [site] != -99.0) && (dFalllingV [site] != -99.0) )
			dHystV[site] = 1000.0* (dRisingV[site] - dFalllingV[site]);
		else
			dHystV[site] = -99.0;
	}

	mcuconnect	( MCU_CHLOFF, "GROUP%d GROUP%d", SDI_APU_GP, SDO_APU_GP );
	apu12set(SDI_APU_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );

	ds_index_temp = DSIndex;	
	FOR_EACH_SITE (site)
	{
		DSIndex = ds_index_temp;

		msLogResult(site, DSIndex++, dRisingV[site]);
		msLogResult(site, DSIndex++, dFalllingV[site]);
		msLogResult(site, DSIndex++, dHystV[site]);
	};	

	if(fastBin()) return( msSiteStat( MS_ALL ) );

	///////////////////////////
	// SCK PIN
	///////////////////////////
	cbitopen(C11_APUTOLSSX_OR_SPI_IN_GP);
	lwait (3 MS);

	// Put tp_sck on SDO
	tmMap.dtmux.b.tmux_sel = 5; //   tp_sck 	5	external pin	SCK pin
	serial.write( tmMap.dtmux );
	serial.run();

	if (product == A491061)
		apu12setcapload( VIO_APU_GP, APU12_FVAWG, 3.0, APU12_10V, APU12_100MA, Tramp( 2.5, 100, 0.1), APU12_PIN_TO_VI );
		//apu12set(VIO_APU_GP, APU12_FV, 3.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	else
	{
		custMap.config6.b7.VLR = 0;
		serial.write (custMap.config6);
		serial.run();
	}

	// Tristate the STRn pin
	dpinforce( "SCK", "Z", DIG_HI, DIG_LO, MS_ALL );
	lwait (3 MS);

	cbitclose(C11_APUTOLSSX_OR_SPI_IN_GP);

	//3V
	apu12set(SCK_APU_GP, APU12_FVAWG, AWGLogicInputThreshold3V.dAWGArray[0], APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	apu12awgselect(SCK_APU_GP, AWGLogicInputThreshold3V.cAwgName, 1, AWGLogicInputThreshold3V.iTotalNumPts);

	apu12set(SDO_APU_GP, APU12_FI, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	//apu12adcmode(SDO_APU_GP, APU12_MV, 1 );
	// Assuming 1.3V SDO threshold, assuming the waveform will be low to high, then high to low, subject to change when debugging
	apu12setwhereat(SDO_APU_GP, AWGLogicInputThreshold3V.iSegmentStartPt[0], AWGLogicInputThreshold3V.iSegmentStopPt[0], 2.3, APU12_ABOVE_THRESH , \
								AWGLogicInputThreshold3V.iSegmentStartPt[1], AWGLogicInputThreshold3V.iSegmentStopPt[1], 2.0, APU12_BELOW_THRESH );

	mcuconnect	( MCU_CH0, "GROUP%d GROUP%d", SCK_APU_GP, SDO_APU_GP );

	mcurun		( AWGLogicInputThreshold3V.cSeq ,MCU_NODIGITAL );

	//Optional name array, can delete once apu12 whereat works
	//namearray( "SCK3VOut", NAMEARRAY_APU12ADC, SDO_APU_GP, 1 );

	
	// Subject to change in debugging
	Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD1 ), rsRising, NUM_SITES, 1.0, 130);
	Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD2 ), rsFalling, NUM_SITES, 1.0, 180);

	FOR_EACH_SITE (site)
	{
		start = AWGLogicInputThreshold3V.iSegmentStartPt[0];
		stop = AWGLogicInputThreshold3V.iSegmentStopPt[0];

		if ( (rsRising[site].value > start) && (rsRising[site].value < stop) )
			dRisingV [site] = AWGLogicInputThreshold3V.AWGLoopUp (rsRising[site].value);
		else
			dRisingV [site] = -99.0;

		start = AWGLogicInputThreshold3V.iSegmentStartPt[1];
		stop = AWGLogicInputThreshold3V.iSegmentStopPt[1];

		if ( (rsFalling[site].value > start) && (rsFalling[site].value < stop) )
			dFalllingV [site] = AWGLogicInputThreshold3V.AWGLoopUp (rsFalling[site].value);
		else
			dFalllingV [site] = -99.0;

		if ( ( dRisingV [site] != -99.0) && (dFalllingV [site] != -99.0) )
			dHystV[site] = 1000.0* (dRisingV[site] - dFalllingV[site]);
		else
			dHystV[site] = -99.0;
	}

	ds_index_temp = DSIndex;	
	FOR_EACH_SITE (site)
	{
		DSIndex = ds_index_temp;

		msLogResult(site, DSIndex++, dRisingV[site]);
		msLogResult(site, DSIndex++, dFalllingV[site]);
		msLogResult(site, DSIndex++, dHystV[site]);
	};	


	// 5V
	if (product == A491061)
		apu12set(VIO_APU_GP, APU12_FV, 5.5, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	else
	{
		cbitopen(C11_APUTOLSSX_OR_SPI_IN_GP);
		lwait (3 MS);

		custMap.config6.b7.VLR = 1;
		serial.write (custMap.config6);
		serial.run();
	
		cbitclose(C11_APUTOLSSX_OR_SPI_IN_GP);
		lwait (3 MS);
	}
	lwait (3 MS);
	
	apu12set(SCK_APU_GP, APU12_FVAWG, AWGLogicInputThreshold5V.dAWGArray[0], APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	apu12awgselect(SCK_APU_GP, AWGLogicInputThreshold5V.cAwgName, 1, AWGLogicInputThreshold5V.iTotalNumPts);

	apu12set(SDO_APU_GP, APU12_FI, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	//apu12adcmode(SDO_APU_GP, APU12_MV, 1 );
	// Assuming 1.5V SDO threshold, assuming the waveform will be low to high, then high to low, subject to change when debugging
	apu12setwhereat(SDO_APU_GP, AWGLogicInputThreshold5V.iSegmentStartPt[0], AWGLogicInputThreshold5V.iSegmentStopPt[0], 1.5, APU12_ABOVE_THRESH , \
								AWGLogicInputThreshold5V.iSegmentStartPt[1], AWGLogicInputThreshold5V.iSegmentStopPt[1], 1.5, APU12_BELOW_THRESH );

	mcuconnect	( MCU_CH0, "GROUP%d GROUP%d", SCK_APU_GP, SDO_APU_GP );

	mcurun		( AWGLogicInputThreshold5V.cSeq ,MCU_NODIGITAL );

	//Optional name array, can delete once apu12 whereat works
	//namearray( "L3VOut", NAMEARRAY_APU12ADC, SDO_APU_GP, 1 );

	
	// Subject to change in debugging
	Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD1 ), rsRising, NUM_SITES, 1.0, 130);
	Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD2 ), rsFalling, NUM_SITES, 1.0, 180);

	FOR_EACH_SITE (site)
	{
		start = AWGLogicInputThreshold5V.iSegmentStartPt[0];
		stop = AWGLogicInputThreshold5V.iSegmentStopPt[0];

		if ( (rsRising[site].value > start) && (rsRising[site].value < stop) )
			dRisingV [site] = AWGLogicInputThreshold5V.AWGLoopUp (rsRising[site].value);
		else
			dRisingV [site] = -99.0;

		start = AWGLogicInputThreshold5V.iSegmentStartPt[1];
		stop = AWGLogicInputThreshold5V.iSegmentStopPt[1];

		if ( (rsFalling[site].value > start) && (rsFalling[site].value < stop) )
			dFalllingV [site] = AWGLogicInputThreshold5V.AWGLoopUp (rsFalling[site].value);
		else
			dFalllingV [site] = -99.0;

		if ( ( dRisingV [site] != -99.0) && (dFalllingV [site] != -99.0) )
			dHystV[site] = 1000.0* (dRisingV[site] - dFalllingV[site]);
		else
			dHystV[site] = -99.0;
	}

	mcuconnect	( MCU_CHLOFF, "GROUP%d GROUP%d", SCK_APU_GP, SDO_APU_GP );
	apu12set(SCK_APU_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );


	ds_index_temp = DSIndex;	
	FOR_EACH_SITE (site)
	{
		DSIndex = ds_index_temp;

		msLogResult(site, DSIndex++, dRisingV[site]);
		msLogResult(site, DSIndex++, dFalllingV[site]);
		msLogResult(site, DSIndex++, dHystV[site]);
	};	


	// Restoring the default setup

	if (product == A491061)
		//apu12set(VIO_APU_GP, APU12_FV, 3.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
		apu12setcapload( VIO_APU_GP, APU12_FV, VIO_MIN, APU12_10V, APU12_100MA, Tramp( 2.5, 100, 0.1), APU12_PIN_TO_VI );
	else
	{
		cbitopen(C11_APUTOLSSX_OR_SPI_IN_GP);
		lwait (3 MS);

		custMap.config6.b7.VLR = 0;
		serial.write (custMap.config6);
		serial.run();

		cbitclose(C11_APUTOLSSX_OR_SPI_IN_GP);
		lwait (3 MS);
	}
	lwait (temperature == HOT ? 10 MS : 3 MS);

	apu12set(SDO_APU_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );

	tmMap.dtmux.b.tmux_sel = 0; // clean up TM register
	serial.write( tmMap.dtmux );
	serial.run();

	cbitopen(C11_APUTOLSSX_OR_SPI_IN_GP, C14_APUTOEPAD_OR_SDO_GP, C36_APUTO_CSXP_OR_CP4_CP1_TSTPNT_GP); //C14_APUTOEPAD_OR_SDO_GP); // C19_APUTOSA_OR_ENABLE_GP, C20_APUTOGLB_OR_LB_GP);
	lwait (3 MS);

	// Datalog wake p thresholds
	ds_index_temp = DSIndex;
	FOR_EACH_SITE (site)
	{
		DSIndex = ds_index_temp;

		for ( vioLevelPointer = tjaaVioLevelLow; vioLevelPointer <= tjaaVioLevelHigh; vioLevelPointer++ )
		{
			msLogResult(site, DSIndex++, wakeThresholdRising[vioLevelPointer][site]);
			msLogResult(site, DSIndex++, wakeThresholdFalling[vioLevelPointer][site]);
			msLogResult(site, DSIndex++, wakeThresholdHysteresis[vioLevelPointer][site]);
		}
	}
	apu12setwhereat(SDO_APU_GP, -1, -1, 0.0, APU12_ABOVE_THRESH, -1, -1, 0.0, APU12_BELOW_THRESH);

	//////////////////////////////////////////////////
	// Programming Supply Setup Time
	//////////////////////////////////////////////////

	apu12setcapload( VBB_APU_GP, APU12_FVAWG, programmingSupplySetupTimeVBB.dSegmentStartValue[0], APU12_30V, APU12_100MA, Tramp( 30-VBB_NOM, 100, 2.3), APU12_PIN_TO_VI );
	apu12awgselect( VBB_APU_GP, programmingSupplySetupTimeVBB.cAwgName, 1, programmingSupplySetupTimeVBB.iTotalNumPts );

	// connect APU to SDO pin
	cbitclose(C14_APUTOEPAD_OR_SDO_GP, C36_APUTO_CSXP_OR_CP4_CP1_TSTPNT_GP);
	lwait (3 MS);

	apu12set(SDO_APU_GP, APU12_FI, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	apu12adcmode(SDO_APU_GP, APU12_MV, 1 );
	apu12setwhereat(SDO_APU_GP, programmingSupplySetupTimeVBB.iSegmentStartPt[1], programmingSupplySetupTimeVBB.iSegmentStopPt[1], temperature == HOT ? 0.9 : 1.10, APU12_ABOVE_THRESH , \
		-1, -1, 1.5, APU12_BELOW_THRESH );

	// Enable EEPROM DAC and set it to its highest level
	tmMap.eeconf0.b.tm_vread = 3;
	tmMap.eeconf0.b.ee_hvp_en = 1;
	tmMap.eectrl1.b.ee_hvp_code = 0x1F;
	
	serial.write( tmMap.eeconf0 );
	serial.write( tmMap.eectrl1 );	

	// Put Vpp on test mux (SDO pin)
	tmMap.dtmux.b.tmux_sel = NULL;						// no digital signals out SDO
	serial.write( tmMap.dtmux );

	tmMap.ext_test0.frame.fields.content =
		tmMap.ext_test1.frame.fields.content = NULL;	// clear any previous analog signal being MUXed out
	serial.write( tmMap.ext_test0 );
	serial.write( tmMap.ext_test1 );

	tmMap.ext_test1.b.tm_vppfb =						// route the VPP voltage out the test-mux
		tmMap.ext_test1.b.tm_en_atb = true;
	serial.write( tmMap.ext_test1 );
//	tmMap.dtmux.b.tmux_sel = HVP;

//	serial.write( tmMap.dtmux );

	serial.run();

	cbitopen( C16_SDOTODPIN_OR_BUFFER_GP );	// Disconnect digital buffer when measuring Vpp.
	lwait (3 MS);

	// Connect the clocks and run the AWG pattern to step Vbb and capture Vpp
	mcuconnect	( MCU_CH0, "GROUP%d GROUP%d", VBB_APU_GP, SDO_APU_GP );
	mcurun		( programmingSupplySetupTimeVBB.cSeq ,MCU_NODIGITAL );

	//Optional name array, can delete once apu12 whereat works
	//namearray( "VppSetup", NAMEARRAY_APU12ADC, SDO_APU_GP, 1 );

	Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD1 ), supplySetupTime, NUM_SITES, 1.0, 10);	

	// convert to ms
	FOR_EACH_SITE (site)
	{
		supplySetupTime[site].value -= programmingSupplySetupTimeVBB.iSegmentStartPt[1];
		supplySetupTime[site].value *= 0.01;
	}
	
	mcuconnect	( MCU_CHLOFF, "GROUP%d GROUP%d", VBB_APU_GP, SDO_APU_GP );

	msLogResultAll( DSIndex++, supplySetupTime );


	// return to default setup
	apu12setcapload( VBB_APU_GP, APU12_FV, VBB_NOM, APU12_30V, APU12_100MA, Tramp( 30-VBB_NOM, 100, 2.3), APU12_PIN_TO_VI );
	apu12set(SDO_APU_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );

	cbitopen(C14_APUTOEPAD_OR_SDO_GP, C36_APUTO_CSXP_OR_CP4_CP1_TSTPNT_GP);
	cbitclose( C16_SDOTODPIN_OR_BUFFER_GP );
	lwait (3 MS);

	tmMap.eeconf0.b.tm_vread = 0;
	tmMap.eeconf0.b.ee_hvp_en = 0;
	tmMap.eectrl1.b.ee_hvp_code = 0x0;
	
	serial.write( tmMap.eeconf0 );
	serial.write( tmMap.eectrl1 );	

	tmMap.ext_test0.frame.fields.content =
		tmMap.ext_test1.frame.fields.content = NULL;	// clear any previous analog signal being MUXed out
	serial.write( tmMap.ext_test0 );
	serial.write( tmMap.ext_test1 );
	
	serial.write( tmMap.eeconf0 );
	serial.write( tmMap.eectrl1 );	

	tmMap.dtmux.b.tmux_sel = 0;

	serial.write( tmMap.dtmux );

	serial.run();

	return( msSiteStat( MS_ALL ) );	

} // END_ETS_PRGFLOW_FUNC



//////////////////////////////////////
	// SPI pins, including STRn, SDI and SCK
	/////////////////////////////////////

	//apu12set(VIO_APU_GP, APU12_FVAWG, VIOForLogicInputThreshold.dAWGArray[0], APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	//apu12awgselect(VIO_APU_GP, VIOForLogicInputThreshold.cAwgName, 1, VIOForLogicInputThreshold.iTotalNumPts);

	//apu12set(STRN_APU_GP, APU12_FVAWG, HA_LA_STRn_LogicInputThreshold.dAWGArray[0], APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	//apu12awgselect(STRN_APU_GP, HA_LA_STRn_LogicInputThreshold.cAwgName, 1, HA_LA_STRn_LogicInputThreshold.iTotalNumPts);

	//apu12set(SDI_APU_GP, APU12_FVAWG, HB_LB_SDI_LogicInputThreshold.dAWGArray[0], APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	//apu12awgselect(SDI_APU_GP, HB_LB_SDI_LogicInputThreshold.cAwgName, 1, HB_LB_SDI_LogicInputThreshold.iTotalNumPts);

	//apu12set(SCK_APU_GP, APU12_FVAWG, HC_LC_SCK_LogicInputThreshold.dAWGArray[0], APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	//apu12awgselect(SCK_APU_GP, HC_LC_SCK_LogicInputThreshold.cAwgName, 1, HC_LC_SCK_LogicInputThreshold.iTotalNumPts);

	//int	STRn_APU_array[NUM_SITES] = { STRN_APU_S1,  STRN_APU_S2,	STRN_APU_S3,	STRN_APU_S4 },
	//	SDI_APU_array[NUM_SITES]  = { SDI_APU_S1,	SDI_APU_S2,		SDI_APU_S3,		SDI_APU_S4 },
	//	SCK_APU_array[NUM_SITES]  = { SCK_APU_S1,	SCK_APU_S2,		SCK_APU_S3,		SCK_APU_S4 };

	//FOR_EACH_SITE( site )
	//{
	//	mcumode	(clock_channel[site], MCU_CLK, 2, psq_select[site], MCU_TRIGNORMAL, 0.0 );
	//	mcuconnect( clock_channel[site], "APU12_%d, APU12_%d, APU12_%d, APU12_%d", VIO_APU_array[site], STRn_APU_array[site], SDI_APU_array[site], SCK_APU_array[site]);
	//}

	//lwait( 1 MS );
	//mcurun( MCU_NOANALOG, "SPI_Logic_Threshold" );

	//double STRn_Rising_3V		[NUM_SITES];
	//double STRn_Falling_3V	[NUM_SITES];
	//double STRn_Hyst_3V		[NUM_SITES];

	//double SDI_Rising_3V		[NUM_SITES];
	//double SDI_Falling_3V	[NUM_SITES];
	//double SDI_Hyst_3V		[NUM_SITES];

	//double SCK_Rising_3V		[NUM_SITES];
	//double SCK_Falling_3V	[NUM_SITES];
	//double SCK_Hyst_3V		[NUM_SITES];

	//double STRn_Rising_5V		[NUM_SITES];
	//double STRn_Falling_5V	[NUM_SITES];
	//double STRn_Hyst_5V		[NUM_SITES];

	//double SDI_Rising_5V		[NUM_SITES];
	//double SDI_Falling_5V	[NUM_SITES];
	//double SDI_Hyst_5V		[NUM_SITES];

	//double SCK_Rising_5V		[NUM_SITES];
	//double SCK_Falling_5V	[NUM_SITES];
	//double SCK_Hyst_5V		[NUM_SITES];

	//FOR_EACH_SITE( site )
	//{
	//	num_fails = dpingetfaildata( "SDO", FailData, 12, site );

	//	iFailPointer = 0;

	//	// plug in offline values
	//	if (drv.is_online == 0)
	//	{
	//		num_fails = 12;

	//		for (int i = 0; i < (sizeof(iOfflineInsertionSteps)/sizeof(int)); i++)
	//		{
	//			FailData[i].fail_step= iOfflineInsertionSteps[i];
	//			srand(time(0));
	//			int iRandom = (int ( rand() % 5) - 3);
	//			FailData[i].loop_count = iOfflineInsertionLoops [i]+ iRandom;
	//		}
	//	}

	//	// This test code will attempt to extract as much information as possible,
	//	// even when one or more AWG slopes failed to yield valid responses

	//	//////////////////////////
	//	// Now the STRn , 3V VIO
	//	//////////////////////////

	//	// First the error checking, only enter the number if the trip point is within the expected step range
	//	if ( ( FailData[iFailPointer].fail_step >= iGlobalStepStart[iFailPointer] ) && ( FailData[iFailPointer].fail_step <= iGlobalStepStop[iFailPointer]) )
	//	{
	//		double dTripPoint = FailData[iFailPointer].loop_count + HA_LA_STRn_LogicInputThreshold.iSegmentStartPt[0];
	//		STRn_Rising_3V[site] = HA_LA_STRn_LogicInputThreshold.AWGLoopUp(dTripPoint);
	//		iFailPointer++; // Only increment the counter when we have a good trip point, otherwise we assume the TM didn't trip and move on
	//	}	
	//	else
	//	{
	//		STRn_Rising_3V[site] = -99.0;
	//	}

	//	if ( ( FailData[iFailPointer].fail_step >= iGlobalStepStart[iFailPointer] ) && ( FailData[iFailPointer].fail_step <= iGlobalStepStop[iFailPointer]) )
	//	{
	//		double dTripPoint = FailData[iFailPointer].loop_count + HA_LA_STRn_LogicInputThreshold.iSegmentStartPt[1];
	//		STRn_Falling_3V[site] = HA_LA_STRn_LogicInputThreshold.AWGLoopUp(dTripPoint);
	//		if (STRn_Rising_3V[site] > 0)
	//			STRn_Hyst_3V[site] = 1E3 * (STRn_Rising_3V [site] -STRn_Falling_3V [site]);
	//		else
	//			STRn_Hyst_3V[site] = -99.0;
	//		iFailPointer++; // Only increment the counter when we have a good trip point, otherwise we assume the TM didn't trip and move on
	//	}	
	//	else
	//	{
	//		STRn_Falling_3V[site] = -99.0;
	//		STRn_Hyst_3V[site] = -99.0;
	//	}

	//	// STRn, 5V VIO
	//	if ( ( FailData[iFailPointer].fail_step >= iGlobalStepStart[iFailPointer] ) && ( FailData[iFailPointer].fail_step <= iGlobalStepStop[iFailPointer]) )
	//	{
	//		double dTripPoint = FailData[iFailPointer].loop_count + HA_LA_STRn_LogicInputThreshold.iSegmentStartPt[2];
	//		STRn_Rising_5V[site] = HA_LA_STRn_LogicInputThreshold.AWGLoopUp(dTripPoint);
	//		iFailPointer++; // Only increment the counter when we have a good trip point, otherwise we assume the TM didn't trip and move on
	//	}	
	//	else
	//	{
	//		STRn_Rising_5V[site] = -99.0;
	//	}

	//	if ( ( FailData[iFailPointer].fail_step >= iGlobalStepStart[iFailPointer] ) && ( FailData[iFailPointer].fail_step <= iGlobalStepStop[iFailPointer]) )
	//	{
	//		double dTripPoint = FailData[iFailPointer].loop_count + HA_LA_STRn_LogicInputThreshold.iSegmentStartPt[3];
	//		STRn_Falling_5V[site] = HA_LA_STRn_LogicInputThreshold.AWGLoopUp(dTripPoint);
	//		if (STRn_Rising_5V[site] > 0)
	//			STRn_Hyst_5V[site] = 1E3 * (STRn_Rising_5V [site] - STRn_Falling_5V[site]);
	//		else
	//			STRn_Hyst_5V[site] = -99.0;
	//		iFailPointer++; // Only increment the counter when we have a good trip point, otherwise we assume the TM didn't trip and move on
	//	}	
	//	else
	//	{
	//		STRn_Falling_5V[site] = -99.0;
	//		STRn_Hyst_5V[site] = -99.0;
	//	}

	//
	//	//////////////////////////
	//	// Now the SDI , 3V VIO
	//	//////////////////////////

	//	// First the error checking, only enter the number if the trip point is within the expected step range
	//	if ( ( FailData[iFailPointer].fail_step >= iGlobalStepStart[iFailPointer] ) && ( FailData[iFailPointer].fail_step <= iGlobalStepStop[iFailPointer]) )
	//	{
	//		double dTripPoint = FailData[iFailPointer].loop_count + HB_LB_SDI_LogicInputThreshold.iSegmentStartPt[1];
	//		SDI_Rising_3V[site] = HB_LB_SDI_LogicInputThreshold.AWGLoopUp(dTripPoint);
	//		iFailPointer++; // Only increment the counter when we have a good trip point, otherwise we assume the TM didn't trip and move on
	//	}	
	//	else
	//	{
	//		SDI_Rising_3V[site] = -99.0;
	//	}

	//	if ( ( FailData[iFailPointer].fail_step >= iGlobalStepStart[iFailPointer] ) && ( FailData[iFailPointer].fail_step <= iGlobalStepStop[iFailPointer]) )
	//	{
	//		double dTripPoint = FailData[iFailPointer].loop_count + HB_LB_SDI_LogicInputThreshold.iSegmentStartPt[2];
	//		SDI_Falling_3V[site] = HB_LB_SDI_LogicInputThreshold.AWGLoopUp(dTripPoint);
	//		if (SDI_Rising_3V[site] > 0)
	//			SDI_Hyst_3V[site] = 1E3 * (SDI_Rising_3V [site] - SDI_Falling_3V[site]);
	//		else
	//			SDI_Hyst_3V[site] = -99.0;
	//		iFailPointer++; // Only increment the counter when we have a good trip point, otherwise we assume the TM didn't trip and move on
	//	}	
	//	else
	//	{
	//		SDI_Falling_3V[site] = -99.0;
	//		SDI_Hyst_3V[site] = -99.0;
	//	}

	//	// SDI, 5V VIO
	//	if ( ( FailData[iFailPointer].fail_step >= iGlobalStepStart[iFailPointer] ) && ( FailData[iFailPointer].fail_step <= iGlobalStepStop[iFailPointer]) )
	//	{
	//		double dTripPoint = FailData[iFailPointer].loop_count + HB_LB_SDI_LogicInputThreshold.iSegmentStartPt[3];
	//		SDI_Rising_5V[site] = HB_LB_SDI_LogicInputThreshold.AWGLoopUp(dTripPoint);
	//		iFailPointer++; // Only increment the counter when we have a good trip point, otherwise we assume the TM didn't trip and move on
	//	}	
	//	else
	//	{
	//		SDI_Rising_5V[site] = -99.0;
	//	}

	//	if ( ( FailData[iFailPointer].fail_step >= iGlobalStepStart[iFailPointer] ) && ( FailData[iFailPointer].fail_step <= iGlobalStepStop[iFailPointer]) )
	//	{
	//		double dTripPoint = FailData[iFailPointer].loop_count + HB_LB_SDI_LogicInputThreshold.iSegmentStartPt[4];
	//		SDI_Falling_5V[site] = HB_LB_SDI_LogicInputThreshold.AWGLoopUp(dTripPoint);
	//		if (SDI_Rising_5V[site] > 0)
	//			SDI_Hyst_5V[site] = 1E3 * (SDI_Rising_5V [site] -SDI_Falling_5V [site]);
	//		else
	//			SDI_Hyst_5V[site] = -99.0;
	//		iFailPointer++; // Only increment the counter when we have a good trip point, otherwise we assume the TM didn't trip and move on
	//	}	
	//	else
	//	{
	//		SDI_Falling_5V[site] = -99.0;
	//		SDI_Hyst_5V[site] = -99.0;
	//	}

	//	//////////////////////////
	//	// Now the SCK , 3V VIO
	//	//////////////////////////

	//	// First the error checking, only enter the number if the trip point is within the expected step range
	//	if ( ( FailData[iFailPointer].fail_step >= iGlobalStepStart[iFailPointer] ) && ( FailData[iFailPointer].fail_step <= iGlobalStepStop[iFailPointer]) )
	//	{
	//		double dTripPoint = FailData[iFailPointer].loop_count + HC_LC_SCK_LogicInputThreshold.iSegmentStartPt[1];
	//		SCK_Rising_3V[site] = HC_LC_SCK_LogicInputThreshold.AWGLoopUp(dTripPoint);
	//		iFailPointer++; // Only increment the counter when we have a good trip point, otherwise we assume the TM didn't trip and move on
	//	}	
	//	else
	//	{
	//		SCK_Rising_3V[site] = -99.0;
	//	}

	//	if ( ( FailData[iFailPointer].fail_step >= iGlobalStepStart[iFailPointer] ) && ( FailData[iFailPointer].fail_step <= iGlobalStepStop[iFailPointer]) )
	//	{
	//		double dTripPoint = FailData[iFailPointer].loop_count + HC_LC_SCK_LogicInputThreshold.iSegmentStartPt[2];
	//		SCK_Falling_3V[site] = HC_LC_SCK_LogicInputThreshold.AWGLoopUp(dTripPoint);
	//		if (SCK_Rising_3V[site] > 0)
	//			SCK_Hyst_3V[site] = 1E3 * (SCK_Rising_3V [site] -SCK_Falling_3V [site]);
	//		else
	//			SCK_Hyst_3V[site] = -99.0;
	//		iFailPointer++; // Only increment the counter when we have a good trip point, otherwise we assume the TM didn't trip and move on
	//	}	
	//	else
	//	{
	//		SCK_Falling_3V[site] = -99.0;
	//		SCK_Hyst_3V[site] = -99.0;
	//	}

	//	// SCK, 5V VIO
	//	if ( ( FailData[iFailPointer].fail_step >= iGlobalStepStart[iFailPointer] ) && ( FailData[iFailPointer].fail_step <= iGlobalStepStop[iFailPointer]) )
	//	{
	//		double dTripPoint = FailData[iFailPointer].loop_count + HC_LC_SCK_LogicInputThreshold.iSegmentStartPt[3];
	//		SCK_Rising_5V[site] = HC_LC_SCK_LogicInputThreshold.AWGLoopUp(dTripPoint);
	//		iFailPointer++; // Only increment the counter when we have a good trip point, otherwise we assume the TM didn't trip and move on
	//	}	
	//	else
	//	{
	//		SCK_Rising_5V[site] = -99.0;
	//	}

	//	if ( ( FailData[iFailPointer].fail_step >= iGlobalStepStart[iFailPointer] ) && ( FailData[iFailPointer].fail_step <= iGlobalStepStop[iFailPointer]) )
	//	{
	//		double dTripPoint = FailData[iFailPointer].loop_count + HC_LC_SCK_LogicInputThreshold.iSegmentStartPt[4];
	//		SCK_Falling_5V[site] = HC_LC_SCK_LogicInputThreshold.AWGLoopUp(dTripPoint);
	//		if (SCK_Rising_5V[site] > 0)
	//			SCK_Hyst_5V[site] = 1E3 * (SCK_Rising_5V [site] - SCK_Falling_5V[site]);
	//		else
	//			SCK_Hyst_5V[site] = -99.0;
	//		iFailPointer++; // Only increment the counter when we have a good trip point, otherwise we assume the TM didn't trip and move on
	//	}	
	//	else
	//	{
	//		SCK_Falling_5V[site] = -99.0;
	//		SCK_Hyst_5V[site] = -99.0;
	//	}

	//}

	//apu12set(STRN_APU_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	//apu12set(SDI_APU_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	//apu12set(SCK_APU_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );

	//ds_index_temp = DSIndex;
	//FOR_EACH_SITE (site)
	//{
	//	DSIndex = ds_index_temp;

	//	msLogResult(site, DSIndex++, STRn_Rising_3V[site]);
	//	msLogResult(site, DSIndex++, STRn_Falling_3V[site]);
	//	msLogResult(site, DSIndex++, STRn_Hyst_3V[site]);

	//	msLogResult(site, DSIndex++, STRn_Rising_5V[site]);
	//	msLogResult(site, DSIndex++, STRn_Falling_5V[site]);
	//	msLogResult(site, DSIndex++, STRn_Hyst_5V[site]);

	//	msLogResult(site, DSIndex++, SDI_Rising_3V[site]);
	//	msLogResult(site, DSIndex++, SDI_Falling_3V[site]);
	//	msLogResult(site, DSIndex++, SDI_Hyst_3V[site]);

	//	msLogResult(site, DSIndex++, SDI_Rising_5V[site]);
	//	msLogResult(site, DSIndex++, SDI_Falling_5V[site]);
	//	msLogResult(site, DSIndex++, SDI_Hyst_5V[site]);

	//	msLogResult(site, DSIndex++, SCK_Rising_3V[site]);
	//	msLogResult(site, DSIndex++, SCK_Falling_3V[site]);
	//	msLogResult(site, DSIndex++, SCK_Hyst_3V[site]);

	//	msLogResult(site, DSIndex++, SCK_Rising_5V[site]);
	//	msLogResult(site, DSIndex++, SCK_Falling_5V[site]);
	//	msLogResult(site, DSIndex++, SCK_Hyst_5V[site]);
	//};

	// FMEA

	// Cleaning up

//ETS_PRGFLOW_FUNC Input_Logic_V( int DSIndex, LPCTSTR TestLabel )
//{
//	SetTestNumber( TestNmbr[DSIndex] );
//	SetSubTestNumber( SubTestNmbr[DSIndex] );
//
//	// To test the logic input thresholds on logic input pins, including HA, HB, HC, LA, LB, LC, STRn, SCK, SDI
//	// Steps:
//	// 0. Start with default DUT state
//	// 1. Connect all APUs
//	// 2. Enter test mode, one pin at a time
//	// 3. Run AWG and find trip points
//	// 4. repeat unitl all pins are tested
//
//
//	// 0. The default state of the DUT is as following:
//	//Pin (49106)	Description
//	//VBB	APU forcing 12V - 100mA
//	//VIO	APU forcing 3V - 100mA
//	//OOR	APU forcing 3V - 100mA
//	//VCP	Open
//	//CPx	Open
//	//Vreg	APU forcing 14.5V - 100mA
//	//STRn \ SCK \ SDI	DPIN tristated
//	//DIAG	Open
//	//SDO	DPIN hooked up via buffer
//	//Enable \ Hx \ Lx	DPIN connected, tristate
//	//Sx, LSSx	Opto relay to GND
//	//Cx	Open
//	//GHx \ GLx	Open
//	//CSxP \ CSxM	Opto to ground and relay shorting (nK60x \ nk38x)
//	//CSxO	Open
//
//	//
//	//+----+-----------------------------+-----------------------------------------------------------+--+----+--------------------------+------------------------------+
//	//| 0  | VBB Capacitor               | Open until after sleep currents are measured, then Closed |  | 32 | QMS                      | Open                         |
//	//+----+-----------------------------+-----------------------------------------------------------+--+----+--------------------------+------------------------------+
//	//| 1  | Vreg\CP Capacitors          | Open until after sleep currents are measured, then Closed |  | 33 | QMS                      | Open                         |
//	//+----+-----------------------------+-----------------------------------------------------------+--+----+--------------------------+------------------------------+
//	//| 2  | VCP\CP Capacitors           | Open until after sleep currents are measured, then Closed |  | 34 | QMS                      | Open                         |
//	//+----+-----------------------------+-----------------------------------------------------------+--+----+--------------------------+------------------------------+
//	//| 3  | EPAD to Ground or APU       | Open                                                      |  | 35 | QMS                      | Open                         |
//	//+----+-----------------------------+-----------------------------------------------------------+--+----+--------------------------+------------------------------+
//	//| 4  | APU floating on MPU         | Open                                                      |  | 36 | APU to P                 | Open                         |
//	//+----+-----------------------------+-----------------------------------------------------------+--+----+--------------------------+------------------------------+
//	//| 5  | MTX to MPU\HCM              | Open                                                      |  | 37 | APU Div on P             | Open                         |
//	//+----+-----------------------------+-----------------------------------------------------------+--+----+--------------------------+------------------------------+
//	//| 6  | DPIN Bypass Gxy for TDR     | Closed                                                    |  | 38 | M \ P Common             | Closed                       |
//	//+----+-----------------------------+-----------------------------------------------------------+--+----+--------------------------+------------------------------+
//	//| 7  | DPIN GH Mux                 | Open                                                      |  | 39 | Snubber                  | Open                         |
//	//+----+-----------------------------+-----------------------------------------------------------+--+----+--------------------------+------------------------------+
//	//| 8  | DPIN GH Mux                 | Open                                                      |  | 40 | APU to M                 | Open                         |
//	//+----+-----------------------------+-----------------------------------------------------------+--+----+--------------------------+------------------------------+
//	//| 9  | DPIN GL Mux                 | Open                                                      |  | 41 | APU to O                 | Open                         |
//	//+----+-----------------------------+-----------------------------------------------------------+--+----+--------------------------+------------------------------+
//	//| 10 | DPIN GL Mux                 | Open                                                      |  | 42 | Buff on O                | Open                         |
//	//+----+-----------------------------+-----------------------------------------------------------+--+----+--------------------------+------------------------------+
//	//| 11 | APU to STR, SCK, SDI        | Open                                                      |  | 43 | CS Buffer to Div         | Open                         |
//	//+----+-----------------------------+-----------------------------------------------------------+--+----+--------------------------+------------------------------+
//	//| 12 | DPIN or APU to DIAG         | Open                                                      |  | 44 | CS Buffer Mux            | Open                         |
//	//+----+-----------------------------+-----------------------------------------------------------+--+----+--------------------------+------------------------------+
//	//| 13 | APU to DIAG                 | Open                                                      |  | 45 | CS Buffer Mux            | Open                         |
//	//+----+-----------------------------+-----------------------------------------------------------+--+----+--------------------------+------------------------------+
//	//| 14 | APU to SDO                  | Open                                                      |  | 46 | D15 Mux                  | Open                         |
//	//+----+-----------------------------+-----------------------------------------------------------+--+----+--------------------------+------------------------------+
//	//| 15 | DPIN to SDO BUFF IN TDR     | Open                                                      |  | 47 | D15 Mux                  | Open                         |
//	//+----+-----------------------------+-----------------------------------------------------------+--+----+--------------------------+------------------------------+
//	//| 16 | SDO to Buffer or D3         | Closed                                                    |  | 48 | SDO QMS Disconnect       | Open                         |
//	//+----+-----------------------------+-----------------------------------------------------------+--+----+--------------------------+------------------------------+
//	//| 17 | SDO to Buffer or QMS        | Open                                                      |  | 49 | VBRG to VBB              | Closed                       |
//	//+----+-----------------------------+-----------------------------------------------------------+--+----+--------------------------+------------------------------+
//	//| 18 | Input DPIN Disconnect       | Closed                                                    |  | 50 | 49107 Probe A            | Set by Product in Probe Only |
//	//+----+-----------------------------+-----------------------------------------------------------+--+----+--------------------------+------------------------------+
//	//| 19 | APU to EN, HA, LA, HB or xx | Closed                                                    |  | 51 | 49107 Probe B            | Set by Product in Probe Only |
//	//+----+-----------------------------+-----------------------------------------------------------+--+----+--------------------------+------------------------------+
//	//| 20 | APU to LB, HC, LC or xx     | Closed                                                    |  | 52 | 49107 Probe C            | Set by Product in Probe Only |
//	//+----+-----------------------------+-----------------------------------------------------------+--+----+--------------------------+------------------------------+
//	//| 21 | GH to HCM or DPIN           | Open                                                      |  | 53 | Spare                    | Open                         |
//	//+----+-----------------------------+-----------------------------------------------------------+--+----+--------------------------+------------------------------+
//	//| 22 | GL to HCM or DPIN           | Open                                                      |  | 54 | Spare                    | Open                         |
//	//+----+-----------------------------+-----------------------------------------------------------+--+----+--------------------------+------------------------------+
//	//| 23 | HCM to C or S               | Open                                                      |  | 55 | Spare                    | Open                         |
//	//+----+-----------------------------+-----------------------------------------------------------+--+----+--------------------------+------------------------------+
//	//| 24 | APU to S                    | Open                                                      |  | 56 | Cap to GH                | Open                         |
//	//+----+-----------------------------+-----------------------------------------------------------+--+----+--------------------------+------------------------------+
//	//| 25 | SPU to out                  | Open                                                      |  | 57 | S to GND                 | Closed                       |
//	//+----+-----------------------------+-----------------------------------------------------------+--+----+--------------------------+------------------------------+
//	//| 26 | SPU to out                  | Open                                                      |  | 58 | Cap to GL                | Open                         |
//	//+----+-----------------------------+-----------------------------------------------------------+--+----+--------------------------+------------------------------+
//	//| 27 | SPU to out                  | Open                                                      |  | 59 | LSS to GND               | Closed                       |
//	//+----+-----------------------------+-----------------------------------------------------------+--+----+--------------------------+------------------------------+
//	//| 28 | SPU to out                  | Open                                                      |  | 60 | CSM to GND               | Closed                       |
//	//+----+-----------------------------+-----------------------------------------------------------+--+----+--------------------------+------------------------------+
//	//| 29 | QMS                         | Open                                                      |  | 61 |                          | Open                         |
//	//+----+-----------------------------+-----------------------------------------------------------+--+----+--------------------------+------------------------------+
//	//| 30 | QMS                         | Open                                                      |  | 62 | DUT Free Clock (removed) | Open                         |
//	//+----+-----------------------------+-----------------------------------------------------------+--+----+--------------------------+------------------------------+
//	//| 31 | QMS                         | Open                                                      |  | 63 | GPM Enable               | Closed                       |
//	//+----+-----------------------------+-----------------------------------------------------------+--+----+--------------------------+------------------------------+
//
//
//	// 2. Enter test mode, one pin at a time
//
//
//
//	// 1. Connect all APUs
//	// STR - K11A (still open)
//	// SCK - K11B
//	// SDI - K11C
//	// SDO - K14 (TEST MODE OUTPUT) (still open)
//	// HA - K19B (already closed)
//	// LA - K19C
//	// HB - K19D
//	// LB - K20A (already closed)
//	// HC - K20B
//	// LC - K20C
//
//	cbitclose(C11_APUTOLSSX_OR_SPI_IN_GP, C14_APUTOEPAD_OR_SDO_GP); //, C19_APUTOSA_OR_ENABLE_GP, C20_APUTOGLB_OR_LB_GP);
//	lwait (3 MS);
//
//	// 2. Enter test mode
//
//	//////////////////////////////////////
//	// Power-up the DUT
//	if( product == A491061 )
//		dpinforce( "Enable", "1", DIG_HI, DIG_LO, MS_ALL );
//	else
//		apu12set( RESETN_APU_GP, APU12_FV, DIG_HI, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
//
//	lwait( 1 MS );
//	Test_Mode_Key();	// unlock the test mode registers
//	lwait( 1 MS );
//
//	///////////////////////////
//	// HA PIN
//	///////////////////////////
//
//	// Put pi_ha on SDO
//	tmMap.dtmux.b.tmux_sel = 17; // pi_ha 	17	external pin	HA pin
//	serial.write( tmMap.dtmux );
//	serial.run();
//	
//	// No need to tristate the SPI port yet
//
//	// 3. Run AWG and find trip points
//	apu12set(HA_APU_GP, APU12_FVAWG, AWGLogicInputThreshold3V.dAWGArray[0], APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//	apu12awgselect(HA_APU_GP, AWGLogicInputThreshold3V.cAwgName, 1, AWGLogicInputThreshold3V.iTotalNumPts);
//
//	apu12set(SDO_APU_GP, APU12_FI, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//	//apu12adcmode(SDO_APU_GP, APU12_MV, 1 );
//	// Assuming 1.5V SDO threshold, assuming the waveform will be low to high, then high to low, subject to change when debugging
//	apu12setwhereat(SDO_APU_GP, AWGLogicInputThreshold3V.iSegmentStartPt[0], AWGLogicInputThreshold3V.iSegmentStopPt[0], 1.5, APU12_BELOW_THRESH, \
//		 AWGLogicInputThreshold3V.iSegmentStartPt[1], AWGLogicInputThreshold3V.iSegmentStopPt[1], 1.5, APU12_ABOVE_THRESH );
//
//	mcuconnect	( MCU_CH0, "GROUP%d GROUP%d", HA_APU_GP, SDO_APU_GP );
//
//	mcurun		( AWGLogicInputThreshold3V.cSeq ,MCU_NODIGITAL );
//
//	//Optional name array, can delete once apu12 whereat works
//	//namearray( "L3VOut", NAMEARRAY_APU12ADC, SDO_APU_GP, 1 );
//
//
//	int start;
//	int stop;
//	RESULTS_STR rsRising	[NUM_SITES];
//	RESULTS_STR rsFalling	[NUM_SITES];
//	
//	// Subject to change in debugging
//	Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD1 ), rsRising, NUM_SITES, 1.0, 130);
//	Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD2 ), rsFalling, NUM_SITES, 1.0, 180);
//
//	double dRisingV		[NUM_SITES];
//	double dFalllingV	[NUM_SITES];
//	double dHystV		[NUM_SITES];
//
//
//	int site;
//	FOR_EACH_SITE (site)
//	{
//		start = AWGLogicInputThreshold3V.iSegmentStartPt[0];
//		stop = AWGLogicInputThreshold3V.iSegmentStopPt[0];
//
//		if ( (rsRising[site].value > start) && (rsRising[site].value < stop) )
//			dRisingV [site] = AWGLogicInputThreshold3V.AWGLoopUp (rsRising[site].value);
//		else
//			dRisingV [site] = -99.0;
//
//		start = AWGLogicInputThreshold3V.iSegmentStartPt[1];
//		stop = AWGLogicInputThreshold3V.iSegmentStopPt[1];
//
//		if ( (rsFalling[site].value > start) && (rsFalling[site].value < stop) )
//			dFalllingV [site] = AWGLogicInputThreshold3V.AWGLoopUp (rsFalling[site].value);
//		else
//			dFalllingV [site] = -99.0;
//
//		if ( ( dRisingV [site] != -99.0) && (dFalllingV [site] != -99.0) )
//			dHystV[site] = 1000.0* (dRisingV[site] - dFalllingV[site]);
//		else
//			dHystV[site] = -99.0;
//	}
//
//	mcuconnect	( MCU_CHLOFF, "GROUP%d GROUP%d", HA_APU_GP, SDO_APU_GP );
//	apu12set(HA_APU_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//
//	///////////
//	// Need to datalog here
//	///////////
//
//	
//
//	///////////////////////////
//	// HB PIN
//	///////////////////////////
//
//	// Put pi_hb on SDO
//	tmMap.dtmux.b.tmux_sel = 18; // pi_hb 	18	external pin	HB pin
//	serial.write( tmMap.dtmux );
//	serial.run();
//	
//	// No need to tristate the SPI port yet
//
//	apu12set(HB_APU_GP, APU12_FVAWG, AWGLogicInputThreshold3V.dAWGArray[0], APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//	apu12awgselect(HB_APU_GP, AWGLogicInputThreshold3V.cAwgName, 1, AWGLogicInputThreshold3V.iTotalNumPts);
//
//	apu12set(SDO_APU_GP, APU12_FI, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//	//apu12adcmode(SDO_APU_GP, APU12_MV, 1 );
//	// Assuming 1.5V SDO threshold, assuming the waveform will be low to high, then high to low, subject to change when debugging
//	apu12setwhereat(SDO_APU_GP, AWGLogicInputThreshold3V.iSegmentStartPt[0], AWGLogicInputThreshold3V.iSegmentStopPt[0], 1.5, APU12_BELOW_THRESH, \
//		 AWGLogicInputThreshold3V.iSegmentStartPt[1], AWGLogicInputThreshold3V.iSegmentStopPt[1], 1.5, APU12_ABOVE_THRESH );
//
//	mcuconnect	( MCU_CH0, "GROUP%d GROUP%d", HB_APU_GP, SDO_APU_GP );
//
//	mcurun		( AWGLogicInputThreshold3V.cSeq ,MCU_NODIGITAL );
//
//	//Optional name array, can delete once apu12 whereat works
//	//namearray( "L3VOut", NAMEARRAY_APU12ADC, SDO_APU_GP, 1 );
//
//	
//	// Subject to change in debugging
//	Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD1 ), rsRising, NUM_SITES, 1.0, 130);
//	Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD2 ), rsFalling, NUM_SITES, 1.0, 180);
//
//	FOR_EACH_SITE (site)
//	{
//		start = AWGLogicInputThreshold3V.iSegmentStartPt[0];
//		stop = AWGLogicInputThreshold3V.iSegmentStopPt[0];
//
//		if ( (rsRising[site].value > start) && (rsRising[site].value < stop) )
//			dRisingV [site] = AWGLogicInputThreshold3V.AWGLoopUp (rsRising[site].value);
//		else
//			dRisingV [site] = -99.0;
//
//		start = AWGLogicInputThreshold3V.iSegmentStartPt[1];
//		stop = AWGLogicInputThreshold3V.iSegmentStopPt[1];
//
//		if ( (rsFalling[site].value > start) && (rsFalling[site].value < stop) )
//			dFalllingV [site] = AWGLogicInputThreshold3V.AWGLoopUp (rsFalling[site].value);
//		else
//			dFalllingV [site] = -99.0;
//
//		if ( ( dRisingV [site] != -99.0) && (dFalllingV [site] != -99.0) )
//			dHystV[site] = 1000.0* (dRisingV[site] - dFalllingV[site]);
//		else
//			dHystV[site] = -99.0;
//	}
//
//	apu12set(HB_APU_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//
//
//	///////////////////////////
//	// HC PIN
//	///////////////////////////
//
//	// Put pi_hc on SDO
//	tmMap.dtmux.b.tmux_sel = 19; // pi_hc 	19	external pin	HC pin
//	serial.write( tmMap.dtmux );
//	serial.run();
//	
//	// No need to tristate the SPI port yet
//
//	apu12set(HC_APU_GP, APU12_FVAWG, AWGLogicInputThreshold3V.dAWGArray[0], APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//	apu12awgselect(HC_APU_GP, AWGLogicInputThreshold3V.cAwgName, 1, AWGLogicInputThreshold3V.iTotalNumPts);
//
//	apu12set(SDO_APU_GP, APU12_FI, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//	//apu12adcmode(SDO_APU_GP, APU12_MV, 1 );
//	// Assuming 1.5V SDO threshold, assuming the waveform will be low to high, then high to low, subject to change when debugging
//	apu12setwhereat(SDO_APU_GP, AWGLogicInputThreshold3V.iSegmentStartPt[0], AWGLogicInputThreshold3V.iSegmentStopPt[0], 1.5, APU12_BELOW_THRESH, \
//		 AWGLogicInputThreshold3V.iSegmentStartPt[1], AWGLogicInputThreshold3V.iSegmentStopPt[1], 1.5, APU12_ABOVE_THRESH );
//
//	mcuconnect	( MCU_CH0, "GROUP%d GROUP%d", HC_APU_GP, SDO_APU_GP );
//
//	mcurun		( AWGLogicInputThreshold3V.cSeq ,MCU_NODIGITAL );
//
//	//Optional name array, can delete once apu12 whereat works
//	//namearray( "L3VOut", NAMEARRAY_APU12ADC, SDO_APU_GP, 1 );
//
//	
//	// Subject to change in debugging
//	Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD1 ), rsRising, NUM_SITES, 1.0, 130);
//	Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD2 ), rsFalling, NUM_SITES, 1.0, 180);
//
//	FOR_EACH_SITE (site)
//	{
//		start = AWGLogicInputThreshold3V.iSegmentStartPt[0];
//		stop = AWGLogicInputThreshold3V.iSegmentStopPt[0];
//
//		if ( (rsRising[site].value > start) && (rsRising[site].value < stop) )
//			dRisingV [site] = AWGLogicInputThreshold3V.AWGLoopUp (rsRising[site].value);
//		else
//			dRisingV [site] = -99.0;
//
//		start = AWGLogicInputThreshold3V.iSegmentStartPt[1];
//		stop = AWGLogicInputThreshold3V.iSegmentStopPt[1];
//
//		if ( (rsFalling[site].value > start) && (rsFalling[site].value < stop) )
//			dFalllingV [site] = AWGLogicInputThreshold3V.AWGLoopUp (rsFalling[site].value);
//		else
//			dFalllingV [site] = -99.0;
//
//		if ( ( dRisingV [site] != -99.0) && (dFalllingV [site] != -99.0) )
//			dHystV[site] = 1000.0* (dRisingV[site] - dFalllingV[site]);
//		else
//			dHystV[site] = -99.0;
//	}
//
//	apu12set(HC_APU_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//
//	///////////////////////////
//	// LA PIN
//	///////////////////////////
//
//	// Put pi_la on SDO
//	tmMap.dtmux.b.tmux_sel = 20; // pi_la 	20	external pin	LA pin
//	serial.write( tmMap.dtmux );
//	serial.run();
//	
//	// No need to tristate the SPI port yet
//
//	apu12set(LA_APU_GP, APU12_FVAWG, AWGLogicInputThreshold3V.dAWGArray[0], APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//	apu12awgselect(LA_APU_GP, AWGLogicInputThreshold3V.cAwgName, 1, AWGLogicInputThreshold3V.iTotalNumPts);
//
//	apu12set(SDO_APU_GP, APU12_FI, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//	//apu12adcmode(SDO_APU_GP, APU12_MV, 1 );
//	// Assuming 1.5V SDO threshold, assuming the waveform will be low to high, then high to low, subject to change when debugging
//	apu12setwhereat(SDO_APU_GP, AWGLogicInputThreshold3V.iSegmentStartPt[0], AWGLogicInputThreshold3V.iSegmentStopPt[0], 1.5, APU12_BELOW_THRESH, \
//		 AWGLogicInputThreshold3V.iSegmentStartPt[1], AWGLogicInputThreshold3V.iSegmentStopPt[1], 1.5, APU12_ABOVE_THRESH );
//
//	mcuconnect	( MCU_CH0, "GROUP%d GROUP%d", LA_APU_GP, SDO_APU_GP );
//
//	mcurun		( AWGLogicInputThreshold3V.cSeq ,MCU_NODIGITAL );
//
//	//Optional name array, can delete once apu12 whereat works
//	//namearray( "L3VOut", NAMEARRAY_APU12ADC, SDO_APU_GP, 1 );
//
//	
//	// Subject to change in debugging
//	Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD1 ), rsRising, NUM_SITES, 1.0, 130);
//	Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD2 ), rsFalling, NUM_SITES, 1.0, 180);
//
//	FOR_EACH_SITE (site)
//	{
//		start = AWGLogicInputThreshold3V.iSegmentStartPt[0];
//		stop = AWGLogicInputThreshold3V.iSegmentStopPt[0];
//
//		if ( (rsRising[site].value > start) && (rsRising[site].value < stop) )
//			dRisingV [site] = AWGLogicInputThreshold3V.AWGLoopUp (rsRising[site].value);
//		else
//			dRisingV [site] = -99.0;
//
//		start = AWGLogicInputThreshold3V.iSegmentStartPt[1];
//		stop = AWGLogicInputThreshold3V.iSegmentStopPt[1];
//
//		if ( (rsFalling[site].value > start) && (rsFalling[site].value < stop) )
//			dFalllingV [site] = AWGLogicInputThreshold3V.AWGLoopUp (rsFalling[site].value);
//		else
//			dFalllingV [site] = -99.0;
//
//		if ( ( dRisingV [site] != -99.0) && (dFalllingV [site] != -99.0) )
//			dHystV[site] = 1000.0* (dRisingV[site] - dFalllingV[site]);
//		else
//			dHystV[site] = -99.0;
//	}
//
//	apu12set(LA_APU_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//
//	///////////////////////////
//	// LB PIN
//	///////////////////////////
//
//	// Put pi_lb on SDO
//	tmMap.dtmux.b.tmux_sel = 21; // pi_lb 	21	external pin	LB pin
//	serial.write( tmMap.dtmux );
//	serial.run();
//	
//	// No need to tristate the SPI port yet
//
//	apu12set(LB_APU_GP, APU12_FVAWG, AWGLogicInputThreshold3V.dAWGArray[0], APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//	apu12awgselect(LB_APU_GP, AWGLogicInputThreshold3V.cAwgName, 1, AWGLogicInputThreshold3V.iTotalNumPts);
//
//	apu12set(SDO_APU_GP, APU12_FI, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//	//apu12adcmode(SDO_APU_GP, APU12_MV, 1 );
//	// Assuming 1.5V SDO threshold, assuming the waveform will be low to high, then high to low, subject to change when debugging
//	apu12setwhereat(SDO_APU_GP, AWGLogicInputThreshold3V.iSegmentStartPt[0], AWGLogicInputThreshold3V.iSegmentStopPt[0], 1.5, APU12_BELOW_THRESH, \
//		 AWGLogicInputThreshold3V.iSegmentStartPt[1], AWGLogicInputThreshold3V.iSegmentStopPt[1], 1.5, APU12_ABOVE_THRESH );
//
//	mcuconnect	( MCU_CH0, "GROUP%d GROUP%d", LB_APU_GP, SDO_APU_GP );
//
//	mcurun		( AWGLogicInputThreshold3V.cSeq ,MCU_NODIGITAL );
//
//	//Optional name array, can delete once apu12 whereat works
//	//namearray( "L3VOut", NAMEARRAY_APU12ADC, SDO_APU_GP, 1 );
//
//	
//	// Subject to change in debugging
//	Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD1 ), rsRising, NUM_SITES, 1.0, 130);
//	Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD2 ), rsFalling, NUM_SITES, 1.0, 180);
//
//	FOR_EACH_SITE (site)
//	{
//		start = AWGLogicInputThreshold3V.iSegmentStartPt[0];
//		stop = AWGLogicInputThreshold3V.iSegmentStopPt[0];
//
//		if ( (rsRising[site].value > start) && (rsRising[site].value < stop) )
//			dRisingV [site] = AWGLogicInputThreshold3V.AWGLoopUp (rsRising[site].value);
//		else
//			dRisingV [site] = -99.0;
//
//		start = AWGLogicInputThreshold3V.iSegmentStartPt[1];
//		stop = AWGLogicInputThreshold3V.iSegmentStopPt[1];
//
//		if ( (rsFalling[site].value > start) && (rsFalling[site].value < stop) )
//			dFalllingV [site] = AWGLogicInputThreshold3V.AWGLoopUp (rsFalling[site].value);
//		else
//			dFalllingV [site] = -99.0;
//
//		if ( ( dRisingV [site] != -99.0) && (dFalllingV [site] != -99.0) )
//			dHystV[site] = 1000.0* (dRisingV[site] - dFalllingV[site]);
//		else
//			dHystV[site] = -99.0;
//	}
//
//	apu12set(LB_APU_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//
//
//	///////////////////////////
//	// LC PIN
//	///////////////////////////
//
//	// Put pi_lc on SDO
//	tmMap.dtmux.b.tmux_sel = 22; //  pi_lc 	22	external pin	LC pin
//	serial.write( tmMap.dtmux );
//	serial.run();
//	
//	// No need to tristate the SPI port yet
//
//	apu12set(LC_APU_GP, APU12_FVAWG, AWGLogicInputThreshold3V.dAWGArray[0], APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//	apu12awgselect(LC_APU_GP, AWGLogicInputThreshold3V.cAwgName, 1, AWGLogicInputThreshold3V.iTotalNumPts);
//
//	apu12set(SDO_APU_GP, APU12_FI, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//	//apu12adcmode(SDO_APU_GP, APU12_MV, 1 );
//	// Assuming 1.5V SDO threshold, assuming the waveform will be low to high, then high to low, subject to change when debugging
//	apu12setwhereat(SDO_APU_GP, AWGLogicInputThreshold3V.iSegmentStartPt[0], AWGLogicInputThreshold3V.iSegmentStopPt[0], 1.5, APU12_BELOW_THRESH, \
//		 AWGLogicInputThreshold3V.iSegmentStartPt[1], AWGLogicInputThreshold3V.iSegmentStopPt[1], 1.5, APU12_ABOVE_THRESH );
//
//	mcuconnect	( MCU_CH0, "GROUP%d GROUP%d", LC_APU_GP, SDO_APU_GP );
//
//	mcurun		( AWGLogicInputThreshold3V.cSeq ,MCU_NODIGITAL );
//
//	//Optional name array, can delete once apu12 whereat works
//	//namearray( "L3VOut", NAMEARRAY_APU12ADC, SDO_APU_GP, 1 );
//
//	
//	// Subject to change in debugging
//	Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD1 ), rsRising, NUM_SITES, 1.0, 130);
//	Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD2 ), rsFalling, NUM_SITES, 1.0, 180);
//
//	FOR_EACH_SITE (site)
//	{
//		start = AWGLogicInputThreshold3V.iSegmentStartPt[0];
//		stop = AWGLogicInputThreshold3V.iSegmentStopPt[0];
//
//		if ( (rsRising[site].value > start) && (rsRising[site].value < stop) )
//			dRisingV [site] = AWGLogicInputThreshold3V.AWGLoopUp (rsRising[site].value);
//		else
//			dRisingV [site] = -99.0;
//
//		start = AWGLogicInputThreshold3V.iSegmentStartPt[1];
//		stop = AWGLogicInputThreshold3V.iSegmentStopPt[1];
//
//		if ( (rsFalling[site].value > start) && (rsFalling[site].value < stop) )
//			dFalllingV [site] = AWGLogicInputThreshold3V.AWGLoopUp (rsFalling[site].value);
//		else
//			dFalllingV [site] = -99.0;
//
//		if ( ( dRisingV [site] != -99.0) && (dFalllingV [site] != -99.0) )
//			dHystV[site] = 1000.0* (dRisingV[site] - dFalllingV[site]);
//		else
//			dHystV[site] = -99.0;
//	}
//
//	apu12set(LC_APU_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//
//	///////////////////////////
//	// STRN PIN
//	///////////////////////////
//
//	// Put tp_str_n on SDO
//	tmMap.dtmux.b.tmux_sel = 4; //   tp_str_n 	4	external pin	STRN pin
//	serial.write( tmMap.dtmux );
//	serial.run();
//	
//	// Tristate the STRn pin
//	dpinforce( "STRn", "-", DIG_HI, DIG_LO, MS_ALL );
//
//	apu12set(STRN_APU_GP, APU12_FVAWG, AWGLogicInputThreshold3V.dAWGArray[0], APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//	apu12awgselect(STRN_APU_GP, AWGLogicInputThreshold3V.cAwgName, 1, AWGLogicInputThreshold3V.iTotalNumPts);
//
//	apu12set(SDO_APU_GP, APU12_FI, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//	//apu12adcmode(SDO_APU_GP, APU12_MV, 1 );
//	// Assuming 1.5V SDO threshold, assuming the waveform will be low to high, then high to low, subject to change when debugging
//	apu12setwhereat(SDO_APU_GP, AWGLogicInputThreshold3V.iSegmentStartPt[0], AWGLogicInputThreshold3V.iSegmentStopPt[0], 1.5, APU12_BELOW_THRESH, \
//		 AWGLogicInputThreshold3V.iSegmentStartPt[1], AWGLogicInputThreshold3V.iSegmentStopPt[1], 1.5, APU12_ABOVE_THRESH );
//
//	mcuconnect	( MCU_CH0, "GROUP%d GROUP%d", STRN_APU_GP, SDO_APU_GP );
//
//	mcurun		( AWGLogicInputThreshold3V.cSeq ,MCU_NODIGITAL );
//
//	//Optional name array, can delete once apu12 whereat works
//	//namearray( "L3VOut", NAMEARRAY_APU12ADC, SDO_APU_GP, 1 );
//
//	
//	// Subject to change in debugging
//	Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD1 ), rsRising, NUM_SITES, 1.0, 130);
//	Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD2 ), rsFalling, NUM_SITES, 1.0, 180);
//
//	FOR_EACH_SITE (site)
//	{
//		start = AWGLogicInputThreshold3V.iSegmentStartPt[0];
//		stop = AWGLogicInputThreshold3V.iSegmentStopPt[0];
//
//		if ( (rsRising[site].value > start) && (rsRising[site].value < stop) )
//			dRisingV [site] = AWGLogicInputThreshold3V.AWGLoopUp (rsRising[site].value);
//		else
//			dRisingV [site] = -99.0;
//
//		start = AWGLogicInputThreshold3V.iSegmentStartPt[1];
//		stop = AWGLogicInputThreshold3V.iSegmentStopPt[1];
//
//		if ( (rsFalling[site].value > start) && (rsFalling[site].value < stop) )
//			dFalllingV [site] = AWGLogicInputThreshold3V.AWGLoopUp (rsFalling[site].value);
//		else
//			dFalllingV [site] = -99.0;
//
//		if ( ( dRisingV [site] != -99.0) && (dFalllingV [site] != -99.0) )
//			dHystV[site] = 1000.0* (dRisingV[site] - dFalllingV[site]);
//		else
//			dHystV[site] = -99.0;
//	}
//
//	apu12set(STRN_APU_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//
//
//	///////////////////////////
//	// SCK PIN
//	///////////////////////////
//
//	// Put tp_sck on SDO
//	tmMap.dtmux.b.tmux_sel = 5; //   tp_sck 	5	external pin	SCK pin
//	serial.write( tmMap.dtmux );
//	serial.run();
//	
//	// Tristate the STRn pin
//	dpinforce( "SCK", "-", DIG_HI, DIG_LO, MS_ALL );
//
//	apu12set(SCK_APU_GP, APU12_FVAWG, AWGLogicInputThreshold3V.dAWGArray[0], APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//	apu12awgselect(SCK_APU_GP, AWGLogicInputThreshold3V.cAwgName, 1, AWGLogicInputThreshold3V.iTotalNumPts);
//
//	apu12set(SDO_APU_GP, APU12_FI, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//	//apu12adcmode(SDO_APU_GP, APU12_MV, 1 );
//	// Assuming 1.5V SDO threshold, assuming the waveform will be low to high, then high to low, subject to change when debugging
//	apu12setwhereat(SDO_APU_GP, AWGLogicInputThreshold3V.iSegmentStartPt[0], AWGLogicInputThreshold3V.iSegmentStopPt[0], 1.5, APU12_BELOW_THRESH, \
//		 AWGLogicInputThreshold3V.iSegmentStartPt[1], AWGLogicInputThreshold3V.iSegmentStopPt[1], 1.5, APU12_ABOVE_THRESH );
//
//	mcuconnect	( MCU_CH0, "GROUP%d GROUP%d", SCK_APU_GP, SDO_APU_GP );
//
//	mcurun		( AWGLogicInputThreshold3V.cSeq ,MCU_NODIGITAL );
//
//	//Optional name array, can delete once apu12 whereat works
//	//namearray( "L3VOut", NAMEARRAY_APU12ADC, SDO_APU_GP, 1 );
//
//	
//	// Subject to change in debugging
//	Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD1 ), rsRising, NUM_SITES, 1.0, 130);
//	Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD2 ), rsFalling, NUM_SITES, 1.0, 180);
//
//	FOR_EACH_SITE (site)
//	{
//		start = AWGLogicInputThreshold3V.iSegmentStartPt[0];
//		stop = AWGLogicInputThreshold3V.iSegmentStopPt[0];
//
//		if ( (rsRising[site].value > start) && (rsRising[site].value < stop) )
//			dRisingV [site] = AWGLogicInputThreshold3V.AWGLoopUp (rsRising[site].value);
//		else
//			dRisingV [site] = -99.0;
//
//		start = AWGLogicInputThreshold3V.iSegmentStartPt[1];
//		stop = AWGLogicInputThreshold3V.iSegmentStopPt[1];
//
//		if ( (rsFalling[site].value > start) && (rsFalling[site].value < stop) )
//			dFalllingV [site] = AWGLogicInputThreshold3V.AWGLoopUp (rsFalling[site].value);
//		else
//			dFalllingV [site] = -99.0;
//
//		if ( ( dRisingV [site] != -99.0) && (dFalllingV [site] != -99.0) )
//			dHystV[site] = 1000.0* (dRisingV[site] - dFalllingV[site]);
//		else
//			dHystV[site] = -99.0;
//	}
//
//	apu12set(SCK_APU_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//
//	///////////////////////////
//	// SDI PIN
//	///////////////////////////
//
//	// Put tp_sdi on SDO
//	tmMap.dtmux.b.tmux_sel = 6; // tp_sdi 	6	external pin	SDI pin
//	serial.write( tmMap.dtmux );
//	serial.run();
//	
//	// Tristate the STRn pin
//	dpinforce( "SDI", "-", DIG_HI, DIG_LO, MS_ALL );
//
//	apu12set(SDI_APU_GP, APU12_FVAWG, AWGLogicInputThreshold3V.dAWGArray[0], APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//	apu12awgselect(SDI_APU_GP, AWGLogicInputThreshold3V.cAwgName, 1, AWGLogicInputThreshold3V.iTotalNumPts);
//
//	apu12set(SDO_APU_GP, APU12_FI, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//	//apu12adcmode(SDO_APU_GP, APU12_MV, 1 );
//	// Assuming 1.5V SDO threshold, assuming the waveform will be low to high, then high to low, subject to change when debugging
//	apu12setwhereat(SDO_APU_GP, AWGLogicInputThreshold3V.iSegmentStartPt[0], AWGLogicInputThreshold3V.iSegmentStopPt[0], 1.5, APU12_BELOW_THRESH, \
//		 AWGLogicInputThreshold3V.iSegmentStartPt[1], AWGLogicInputThreshold3V.iSegmentStopPt[1], 1.5, APU12_ABOVE_THRESH );
//
//	mcuconnect	( MCU_CH0, "GROUP%d GROUP%d", SDI_APU_GP, SDO_APU_GP );
//
//	mcurun		( AWGLogicInputThreshold3V.cSeq ,MCU_NODIGITAL );
//
//	//Optional name array, can delete once apu12 whereat works
//	//namearray( "L3VOut", NAMEARRAY_APU12ADC, SDO_APU_GP, 1 );
//
//	
//	// Subject to change in debugging
//	Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD1 ), rsRising, NUM_SITES, 1.0, 130);
//	Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD2 ), rsFalling, NUM_SITES, 1.0, 180);
//
//	FOR_EACH_SITE (site)
//	{
//		start = AWGLogicInputThreshold3V.iSegmentStartPt[0];
//		stop = AWGLogicInputThreshold3V.iSegmentStopPt[0];
//
//		if ( (rsRising[site].value > start) && (rsRising[site].value < stop) )
//			dRisingV [site] = AWGLogicInputThreshold3V.AWGLoopUp (rsRising[site].value);
//		else
//			dRisingV [site] = -99.0;
//
//		start = AWGLogicInputThreshold3V.iSegmentStartPt[1];
//		stop = AWGLogicInputThreshold3V.iSegmentStopPt[1];
//
//		if ( (rsFalling[site].value > start) && (rsFalling[site].value < stop) )
//			dFalllingV [site] = AWGLogicInputThreshold3V.AWGLoopUp (rsFalling[site].value);
//		else
//			dFalllingV [site] = -99.0;
//
//		if ( ( dRisingV [site] != -99.0) && (dFalllingV [site] != -99.0) )
//			dHystV[site] = 1000.0* (dRisingV[site] - dFalllingV[site]);
//		else
//			dHystV[site] = -99.0;
//	}
//
//	apu12set(SDI_APU_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//
//	//////////////////////////////////
//	// Now move to 5V VIO
//	//////////////////////////////////
//
//	apu12set(VIO_APU_GP, APU12_FV, 5.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
//
//	///////////////////////////
//	// HA PIN
//	///////////////////////////
//
//	// Put pi_ha on SDO
//	tmMap.dtmux.b.tmux_sel = 17; // pi_ha 	17	external pin	HA pin
//	serial.write( tmMap.dtmux );
//	serial.run();
//	
//	// No need to tristate the SPI port yet
//
//	// 3. Run AWG and find trip points
//	apu12set(HA_APU_GP, APU12_FVAWG, AWGLogicInputThreshold5V.dAWGArray[0], APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//	apu12awgselect(HA_APU_GP, AWGLogicInputThreshold5V.cAwgName, 1, AWGLogicInputThreshold5V.iTotalNumPts);
//
//	apu12set(SDO_APU_GP, APU12_FI, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//	//apu12adcmode(SDO_APU_GP, APU12_MV, 1 );
//	// Assuming 1.5V SDO threshold, assuming the waveform will be low to high, then high to low, subject to change when debugging
//	apu12setwhereat(SDO_APU_GP, AWGLogicInputThreshold5V.iSegmentStartPt[0], AWGLogicInputThreshold5V.iSegmentStopPt[0], 1.5, APU12_BELOW_THRESH, \
//		 AWGLogicInputThreshold5V.iSegmentStartPt[1], AWGLogicInputThreshold5V.iSegmentStopPt[1], 1.5, APU12_ABOVE_THRESH );
//
//	mcuconnect	( MCU_CH0, "GROUP%d GROUP%d", HA_APU_GP, SDO_APU_GP );
//
//	mcurun		( AWGLogicInputThreshold5V.cSeq ,MCU_NODIGITAL );
//
//	//Optional name array, can delete once apu12 whereat works
//	//namearray( "L3VOut", NAMEARRAY_APU12ADC, SDO_APU_GP, 1 );
//	
//	// Subject to change in debugging
//	Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD1 ), rsRising, NUM_SITES, 1.0, 130);
//	Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD2 ), rsFalling, NUM_SITES, 1.0, 180);
//
//	FOR_EACH_SITE (site)
//	{
//		start = AWGLogicInputThreshold5V.iSegmentStartPt[0];
//		stop = AWGLogicInputThreshold5V.iSegmentStopPt[0];
//
//		if ( (rsRising[site].value > start) && (rsRising[site].value < stop) )
//			dRisingV [site] = AWGLogicInputThreshold5V.AWGLoopUp (rsRising[site].value);
//		else
//			dRisingV [site] = -99.0;
//
//		start = AWGLogicInputThreshold5V.iSegmentStartPt[1];
//		stop = AWGLogicInputThreshold5V.iSegmentStopPt[1];
//
//		if ( (rsFalling[site].value > start) && (rsFalling[site].value < stop) )
//			dFalllingV [site] = AWGLogicInputThreshold5V.AWGLoopUp (rsFalling[site].value);
//		else
//			dFalllingV [site] = -99.0;
//
//		if ( ( dRisingV [site] != -99.0) && (dFalllingV [site] != -99.0) )
//			dHystV[site] = 1000.0* (dRisingV[site] - dFalllingV[site]);
//		else
//			dHystV[site] = -99.0;
//	}
//
//	mcuconnect	( MCU_CHLOFF, "GROUP%d GROUP%d", HA_APU_GP, SDO_APU_GP );
//	apu12set(HA_APU_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//
//	///////////
//	// Need to datalog here
//	///////////
//
//	
//
//	///////////////////////////
//	// HB PIN
//	///////////////////////////
//
//	// Put pi_hb on SDO
//	tmMap.dtmux.b.tmux_sel = 18; // pi_hb 	18	external pin	HB pin
//	serial.write( tmMap.dtmux );
//	serial.run();
//	
//	// No need to tristate the SPI port yet
//
//	apu12set(HB_APU_GP, APU12_FVAWG, AWGLogicInputThreshold5V.dAWGArray[0], APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//	apu12awgselect(HB_APU_GP, AWGLogicInputThreshold5V.cAwgName, 1, AWGLogicInputThreshold5V.iTotalNumPts);
//
//	apu12set(SDO_APU_GP, APU12_FI, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//	//apu12adcmode(SDO_APU_GP, APU12_MV, 1 );
//	// Assuming 1.5V SDO threshold, assuming the waveform will be low to high, then high to low, subject to change when debugging
//	apu12setwhereat(SDO_APU_GP, AWGLogicInputThreshold5V.iSegmentStartPt[0], AWGLogicInputThreshold5V.iSegmentStopPt[0], 1.5, APU12_BELOW_THRESH, \
//		 AWGLogicInputThreshold5V.iSegmentStartPt[1], AWGLogicInputThreshold5V.iSegmentStopPt[1], 1.5, APU12_ABOVE_THRESH );
//
//	mcuconnect	( MCU_CH0, "GROUP%d GROUP%d", HB_APU_GP, SDO_APU_GP );
//
//	mcurun		( AWGLogicInputThreshold5V.cSeq ,MCU_NODIGITAL );
//
//	//Optional name array, can delete once apu12 whereat works
//	//namearray( "L3VOut", NAMEARRAY_APU12ADC, SDO_APU_GP, 1 );
//
//	
//	// Subject to change in debugging
//	Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD1 ), rsRising, NUM_SITES, 1.0, 130);
//	Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD2 ), rsFalling, NUM_SITES, 1.0, 180);
//
//	FOR_EACH_SITE (site)
//	{
//		start = AWGLogicInputThreshold5V.iSegmentStartPt[0];
//		stop = AWGLogicInputThreshold5V.iSegmentStopPt[0];
//
//		if ( (rsRising[site].value > start) && (rsRising[site].value < stop) )
//			dRisingV [site] = AWGLogicInputThreshold5V.AWGLoopUp (rsRising[site].value);
//		else
//			dRisingV [site] = -99.0;
//
//		start = AWGLogicInputThreshold5V.iSegmentStartPt[1];
//		stop = AWGLogicInputThreshold5V.iSegmentStopPt[1];
//
//		if ( (rsFalling[site].value > start) && (rsFalling[site].value < stop) )
//			dFalllingV [site] = AWGLogicInputThreshold5V.AWGLoopUp (rsFalling[site].value);
//		else
//			dFalllingV [site] = -99.0;
//
//		if ( ( dRisingV [site] != -99.0) && (dFalllingV [site] != -99.0) )
//			dHystV[site] = 1000.0* (dRisingV[site] - dFalllingV[site]);
//		else
//			dHystV[site] = -99.0;
//	}
//
//	apu12set(HB_APU_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//
//
//	///////////////////////////
//	// HC PIN
//	///////////////////////////
//
//	// Put pi_hc on SDO
//	tmMap.dtmux.b.tmux_sel = 19; // pi_hc 	19	external pin	HC pin
//	serial.write( tmMap.dtmux );
//	serial.run();
//	
//	// No need to tristate the SPI port yet
//
//	apu12set(HC_APU_GP, APU12_FVAWG, AWGLogicInputThreshold5V.dAWGArray[0], APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//	apu12awgselect(HC_APU_GP, AWGLogicInputThreshold5V.cAwgName, 1, AWGLogicInputThreshold5V.iTotalNumPts);
//
//	apu12set(SDO_APU_GP, APU12_FI, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//	//apu12adcmode(SDO_APU_GP, APU12_MV, 1 );
//	// Assuming 1.5V SDO threshold, assuming the waveform will be low to high, then high to low, subject to change when debugging
//	apu12setwhereat(SDO_APU_GP, AWGLogicInputThreshold5V.iSegmentStartPt[0], AWGLogicInputThreshold5V.iSegmentStopPt[0], 1.5, APU12_BELOW_THRESH, \
//		 AWGLogicInputThreshold5V.iSegmentStartPt[1], AWGLogicInputThreshold5V.iSegmentStopPt[1], 1.5, APU12_ABOVE_THRESH );
//
//	mcuconnect	( MCU_CH0, "GROUP%d GROUP%d", HC_APU_GP, SDO_APU_GP );
//
//	mcurun		( AWGLogicInputThreshold5V.cSeq ,MCU_NODIGITAL );
//
//	//Optional name array, can delete once apu12 whereat works
//	//namearray( "L3VOut", NAMEARRAY_APU12ADC, SDO_APU_GP, 1 );
//
//	
//	// Subject to change in debugging
//	Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD1 ), rsRising, NUM_SITES, 1.0, 130);
//	Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD2 ), rsFalling, NUM_SITES, 1.0, 180);
//
//	FOR_EACH_SITE (site)
//	{
//		start = AWGLogicInputThreshold5V.iSegmentStartPt[0];
//		stop = AWGLogicInputThreshold5V.iSegmentStopPt[0];
//
//		if ( (rsRising[site].value > start) && (rsRising[site].value < stop) )
//			dRisingV [site] = AWGLogicInputThreshold5V.AWGLoopUp (rsRising[site].value);
//		else
//			dRisingV [site] = -99.0;
//
//		start = AWGLogicInputThreshold5V.iSegmentStartPt[1];
//		stop = AWGLogicInputThreshold5V.iSegmentStopPt[1];
//
//		if ( (rsFalling[site].value > start) && (rsFalling[site].value < stop) )
//			dFalllingV [site] = AWGLogicInputThreshold5V.AWGLoopUp (rsFalling[site].value);
//		else
//			dFalllingV [site] = -99.0;
//
//		if ( ( dRisingV [site] != -99.0) && (dFalllingV [site] != -99.0) )
//			dHystV[site] = 1000.0* (dRisingV[site] - dFalllingV[site]);
//		else
//			dHystV[site] = -99.0;
//	}
//
//	apu12set(HC_APU_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//
//	///////////////////////////
//	// LA PIN
//	///////////////////////////
//
//	// Put pi_la on SDO
//	tmMap.dtmux.b.tmux_sel = 20; // pi_la 	20	external pin	LA pin
//	serial.write( tmMap.dtmux );
//	serial.run();
//	
//	// No need to tristate the SPI port yet
//
//	apu12set(LA_APU_GP, APU12_FVAWG, AWGLogicInputThreshold5V.dAWGArray[0], APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//	apu12awgselect(LA_APU_GP, AWGLogicInputThreshold5V.cAwgName, 1, AWGLogicInputThreshold5V.iTotalNumPts);
//
//	apu12set(SDO_APU_GP, APU12_FI, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//	//apu12adcmode(SDO_APU_GP, APU12_MV, 1 );
//	// Assuming 1.5V SDO threshold, assuming the waveform will be low to high, then high to low, subject to change when debugging
//	apu12setwhereat(SDO_APU_GP, AWGLogicInputThreshold5V.iSegmentStartPt[0], AWGLogicInputThreshold5V.iSegmentStopPt[0], 1.5, APU12_BELOW_THRESH, \
//		 AWGLogicInputThreshold5V.iSegmentStartPt[1], AWGLogicInputThreshold5V.iSegmentStopPt[1], 1.5, APU12_ABOVE_THRESH );
//
//	mcuconnect	( MCU_CH0, "GROUP%d GROUP%d", LA_APU_GP, SDO_APU_GP );
//
//	mcurun		( AWGLogicInputThreshold5V.cSeq ,MCU_NODIGITAL );
//
//	//Optional name array, can delete once apu12 whereat works
//	//namearray( "L3VOut", NAMEARRAY_APU12ADC, SDO_APU_GP, 1 );
//
//	
//	// Subject to change in debugging
//	Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD1 ), rsRising, NUM_SITES, 1.0, 130);
//	Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD2 ), rsFalling, NUM_SITES, 1.0, 180);
//
//	FOR_EACH_SITE (site)
//	{
//		start = AWGLogicInputThreshold5V.iSegmentStartPt[0];
//		stop = AWGLogicInputThreshold5V.iSegmentStopPt[0];
//
//		if ( (rsRising[site].value > start) && (rsRising[site].value < stop) )
//			dRisingV [site] = AWGLogicInputThreshold5V.AWGLoopUp (rsRising[site].value);
//		else
//			dRisingV [site] = -99.0;
//
//		start = AWGLogicInputThreshold5V.iSegmentStartPt[1];
//		stop = AWGLogicInputThreshold5V.iSegmentStopPt[1];
//
//		if ( (rsFalling[site].value > start) && (rsFalling[site].value < stop) )
//			dFalllingV [site] = AWGLogicInputThreshold5V.AWGLoopUp (rsFalling[site].value);
//		else
//			dFalllingV [site] = -99.0;
//
//		if ( ( dRisingV [site] != -99.0) && (dFalllingV [site] != -99.0) )
//			dHystV[site] = 1000.0* (dRisingV[site] - dFalllingV[site]);
//		else
//			dHystV[site] = -99.0;
//	}
//
//	apu12set(LA_APU_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//
//	///////////////////////////
//	// LB PIN
//	///////////////////////////
//
//	// Put pi_lb on SDO
//	tmMap.dtmux.b.tmux_sel = 21; // pi_lb 	21	external pin	LB pin
//	serial.write( tmMap.dtmux );
//	serial.run();
//	
//	// No need to tristate the SPI port yet
//
//	apu12set(LB_APU_GP, APU12_FVAWG, AWGLogicInputThreshold5V.dAWGArray[0], APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//	apu12awgselect(LB_APU_GP, AWGLogicInputThreshold5V.cAwgName, 1, AWGLogicInputThreshold5V.iTotalNumPts);
//
//	apu12set(SDO_APU_GP, APU12_FI, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//	//apu12adcmode(SDO_APU_GP, APU12_MV, 1 );
//	// Assuming 1.5V SDO threshold, assuming the waveform will be low to high, then high to low, subject to change when debugging
//	apu12setwhereat(SDO_APU_GP, AWGLogicInputThreshold5V.iSegmentStartPt[0], AWGLogicInputThreshold5V.iSegmentStopPt[0], 1.5, APU12_BELOW_THRESH, \
//		 AWGLogicInputThreshold5V.iSegmentStartPt[1], AWGLogicInputThreshold5V.iSegmentStopPt[1], 1.5, APU12_ABOVE_THRESH );
//
//	mcuconnect	( MCU_CH0, "GROUP%d GROUP%d", LB_APU_GP, SDO_APU_GP );
//
//	mcurun		( AWGLogicInputThreshold5V.cSeq ,MCU_NODIGITAL );
//
//	//Optional name array, can delete once apu12 whereat works
//	//namearray( "L3VOut", NAMEARRAY_APU12ADC, SDO_APU_GP, 1 );
//
//	
//	// Subject to change in debugging
//	Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD1 ), rsRising, NUM_SITES, 1.0, 130);
//	Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD2 ), rsFalling, NUM_SITES, 1.0, 180);
//
//	FOR_EACH_SITE (site)
//	{
//		start = AWGLogicInputThreshold5V.iSegmentStartPt[0];
//		stop = AWGLogicInputThreshold5V.iSegmentStopPt[0];
//
//		if ( (rsRising[site].value > start) && (rsRising[site].value < stop) )
//			dRisingV [site] = AWGLogicInputThreshold5V.AWGLoopUp (rsRising[site].value);
//		else
//			dRisingV [site] = -99.0;
//
//		start = AWGLogicInputThreshold5V.iSegmentStartPt[1];
//		stop = AWGLogicInputThreshold5V.iSegmentStopPt[1];
//
//		if ( (rsFalling[site].value > start) && (rsFalling[site].value < stop) )
//			dFalllingV [site] = AWGLogicInputThreshold5V.AWGLoopUp (rsFalling[site].value);
//		else
//			dFalllingV [site] = -99.0;
//
//		if ( ( dRisingV [site] != -99.0) && (dFalllingV [site] != -99.0) )
//			dHystV[site] = 1000.0* (dRisingV[site] - dFalllingV[site]);
//		else
//			dHystV[site] = -99.0;
//	}
//
//	apu12set(LB_APU_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//
//
//	///////////////////////////
//	// LC PIN
//	///////////////////////////
//
//	// Put pi_lc on SDO
//	tmMap.dtmux.b.tmux_sel = 22; //  pi_lc 	22	external pin	LC pin
//	serial.write( tmMap.dtmux );
//	serial.run();
//	
//	// No need to tristate the SPI port yet
//
//	apu12set(LC_APU_GP, APU12_FVAWG, AWGLogicInputThreshold5V.dAWGArray[0], APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//	apu12awgselect(LC_APU_GP, AWGLogicInputThreshold5V.cAwgName, 1, AWGLogicInputThreshold5V.iTotalNumPts);
//
//	apu12set(SDO_APU_GP, APU12_FI, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//	//apu12adcmode(SDO_APU_GP, APU12_MV, 1 );
//	// Assuming 1.5V SDO threshold, assuming the waveform will be low to high, then high to low, subject to change when debugging
//	apu12setwhereat(SDO_APU_GP, AWGLogicInputThreshold5V.iSegmentStartPt[0], AWGLogicInputThreshold5V.iSegmentStopPt[0], 1.5, APU12_BELOW_THRESH, \
//		 AWGLogicInputThreshold5V.iSegmentStartPt[1], AWGLogicInputThreshold5V.iSegmentStopPt[1], 1.5, APU12_ABOVE_THRESH );
//
//	mcuconnect	( MCU_CH0, "GROUP%d GROUP%d", LC_APU_GP, SDO_APU_GP );
//
//	mcurun		( AWGLogicInputThreshold5V.cSeq ,MCU_NODIGITAL );
//
//	//Optional name array, can delete once apu12 whereat works
//	//namearray( "L3VOut", NAMEARRAY_APU12ADC, SDO_APU_GP, 1 );
//
//	
//	// Subject to change in debugging
//	Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD1 ), rsRising, NUM_SITES, 1.0, 130);
//	Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD2 ), rsFalling, NUM_SITES, 1.0, 180);
//
//	FOR_EACH_SITE (site)
//	{
//		start = AWGLogicInputThreshold5V.iSegmentStartPt[0];
//		stop = AWGLogicInputThreshold5V.iSegmentStopPt[0];
//
//		if ( (rsRising[site].value > start) && (rsRising[site].value < stop) )
//			dRisingV [site] = AWGLogicInputThreshold5V.AWGLoopUp (rsRising[site].value);
//		else
//			dRisingV [site] = -99.0;
//
//		start = AWGLogicInputThreshold5V.iSegmentStartPt[1];
//		stop = AWGLogicInputThreshold5V.iSegmentStopPt[1];
//
//		if ( (rsFalling[site].value > start) && (rsFalling[site].value < stop) )
//			dFalllingV [site] = AWGLogicInputThreshold5V.AWGLoopUp (rsFalling[site].value);
//		else
//			dFalllingV [site] = -99.0;
//
//		if ( ( dRisingV [site] != -99.0) && (dFalllingV [site] != -99.0) )
//			dHystV[site] = 1000.0* (dRisingV[site] - dFalllingV[site]);
//		else
//			dHystV[site] = -99.0;
//	}
//
//	apu12set(LC_APU_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//
//	///////////////////////////
//	// STRN PIN
//	///////////////////////////
//
//	// Put tp_str_n on SDO
//	tmMap.dtmux.b.tmux_sel = 4; //   tp_str_n 	4	external pin	STRN pin
//	serial.write( tmMap.dtmux );
//	serial.run();
//	
//	// Tristate the STRn pin
//	dpinforce( "STRn", "-", DIG_HI, DIG_LO, MS_ALL );
//
//	apu12set(STRN_APU_GP, APU12_FVAWG, AWGLogicInputThreshold5V.dAWGArray[0], APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//	apu12awgselect(STRN_APU_GP, AWGLogicInputThreshold5V.cAwgName, 1, AWGLogicInputThreshold5V.iTotalNumPts);
//
//	apu12set(SDO_APU_GP, APU12_FI, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//	//apu12adcmode(SDO_APU_GP, APU12_MV, 1 );
//	// Assuming 1.5V SDO threshold, assuming the waveform will be low to high, then high to low, subject to change when debugging
//	apu12setwhereat(SDO_APU_GP, AWGLogicInputThreshold5V.iSegmentStartPt[0], AWGLogicInputThreshold5V.iSegmentStopPt[0], 1.5, APU12_BELOW_THRESH, \
//		 AWGLogicInputThreshold5V.iSegmentStartPt[1], AWGLogicInputThreshold5V.iSegmentStopPt[1], 1.5, APU12_ABOVE_THRESH );
//
//	mcuconnect	( MCU_CH0, "GROUP%d GROUP%d", STRN_APU_GP, SDO_APU_GP );
//
//	mcurun		( AWGLogicInputThreshold5V.cSeq ,MCU_NODIGITAL );
//
//	//Optional name array, can delete once apu12 whereat works
//	//namearray( "L3VOut", NAMEARRAY_APU12ADC, SDO_APU_GP, 1 );
//
//	
//	// Subject to change in debugging
//	Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD1 ), rsRising, NUM_SITES, 1.0, 130);
//	Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD2 ), rsFalling, NUM_SITES, 1.0, 180);
//
//	FOR_EACH_SITE (site)
//	{
//		start = AWGLogicInputThreshold5V.iSegmentStartPt[0];
//		stop = AWGLogicInputThreshold5V.iSegmentStopPt[0];
//
//		if ( (rsRising[site].value > start) && (rsRising[site].value < stop) )
//			dRisingV [site] = AWGLogicInputThreshold5V.AWGLoopUp (rsRising[site].value);
//		else
//			dRisingV [site] = -99.0;
//
//		start = AWGLogicInputThreshold5V.iSegmentStartPt[1];
//		stop = AWGLogicInputThreshold5V.iSegmentStopPt[1];
//
//		if ( (rsFalling[site].value > start) && (rsFalling[site].value < stop) )
//			dFalllingV [site] = AWGLogicInputThreshold5V.AWGLoopUp (rsFalling[site].value);
//		else
//			dFalllingV [site] = -99.0;
//
//		if ( ( dRisingV [site] != -99.0) && (dFalllingV [site] != -99.0) )
//			dHystV[site] = 1000.0* (dRisingV[site] - dFalllingV[site]);
//		else
//			dHystV[site] = -99.0;
//	}
//
//	apu12set(STRN_APU_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//
//
//	///////////////////////////
//	// SCK PIN
//	///////////////////////////
//
//	// Put tp_sck on SDO
//	tmMap.dtmux.b.tmux_sel = 5; //   tp_sck 	5	external pin	SCK pin
//	serial.write( tmMap.dtmux );
//	serial.run();
//	
//	// Tristate the STRn pin
//	dpinforce( "SCK", "-", DIG_HI, DIG_LO, MS_ALL );
//
//	apu12set(SCK_APU_GP, APU12_FVAWG, AWGLogicInputThreshold5V.dAWGArray[0], APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//	apu12awgselect(SCK_APU_GP, AWGLogicInputThreshold5V.cAwgName, 1, AWGLogicInputThreshold5V.iTotalNumPts);
//
//	apu12set(SDO_APU_GP, APU12_FI, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//	//apu12adcmode(SDO_APU_GP, APU12_MV, 1 );
//	// Assuming 1.5V SDO threshold, assuming the waveform will be low to high, then high to low, subject to change when debugging
//	apu12setwhereat(SDO_APU_GP, AWGLogicInputThreshold5V.iSegmentStartPt[0], AWGLogicInputThreshold5V.iSegmentStopPt[0], 1.5, APU12_BELOW_THRESH, \
//		 AWGLogicInputThreshold5V.iSegmentStartPt[1], AWGLogicInputThreshold5V.iSegmentStopPt[1], 1.5, APU12_ABOVE_THRESH );
//
//	mcuconnect	( MCU_CH0, "GROUP%d GROUP%d", SCK_APU_GP, SDO_APU_GP );
//
//	mcurun		( AWGLogicInputThreshold5V.cSeq ,MCU_NODIGITAL );
//
//	//Optional name array, can delete once apu12 whereat works
//	//namearray( "L3VOut", NAMEARRAY_APU12ADC, SDO_APU_GP, 1 );
//
//	
//	// Subject to change in debugging
//	Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD1 ), rsRising, NUM_SITES, 1.0, 130);
//	Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD2 ), rsFalling, NUM_SITES, 1.0, 180);
//
//	FOR_EACH_SITE (site)
//	{
//		start = AWGLogicInputThreshold5V.iSegmentStartPt[0];
//		stop = AWGLogicInputThreshold5V.iSegmentStopPt[0];
//
//		if ( (rsRising[site].value > start) && (rsRising[site].value < stop) )
//			dRisingV [site] = AWGLogicInputThreshold5V.AWGLoopUp (rsRising[site].value);
//		else
//			dRisingV [site] = -99.0;
//
//		start = AWGLogicInputThreshold5V.iSegmentStartPt[1];
//		stop = AWGLogicInputThreshold5V.iSegmentStopPt[1];
//
//		if ( (rsFalling[site].value > start) && (rsFalling[site].value < stop) )
//			dFalllingV [site] = AWGLogicInputThreshold5V.AWGLoopUp (rsFalling[site].value);
//		else
//			dFalllingV [site] = -99.0;
//
//		if ( ( dRisingV [site] != -99.0) && (dFalllingV [site] != -99.0) )
//			dHystV[site] = 1000.0* (dRisingV[site] - dFalllingV[site]);
//		else
//			dHystV[site] = -99.0;
//	}
//
//	apu12set(SCK_APU_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//
//	///////////////////////////
//	// SDI PIN
//	///////////////////////////
//
//	// Put tp_sdi on SDO
//	tmMap.dtmux.b.tmux_sel = 6; // tp_sdi 	6	external pin	SDI pin
//	serial.write( tmMap.dtmux );
//	serial.run();
//	
//	// Tristate the STRn pin
//	dpinforce( "SDI", "-", DIG_HI, DIG_LO, MS_ALL );
//
//	apu12set(SDI_APU_GP, APU12_FVAWG, AWGLogicInputThreshold5V.dAWGArray[0], APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//	apu12awgselect(SDI_APU_GP, AWGLogicInputThreshold5V.cAwgName, 1, AWGLogicInputThreshold5V.iTotalNumPts);
//
//	apu12set(SDO_APU_GP, APU12_FI, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//	//apu12adcmode(SDO_APU_GP, APU12_MV, 1 );
//	// Assuming 1.5V SDO threshold, assuming the waveform will be low to high, then high to low, subject to change when debugging
//	apu12setwhereat(SDO_APU_GP, AWGLogicInputThreshold5V.iSegmentStartPt[0], AWGLogicInputThreshold5V.iSegmentStopPt[0], 1.5, APU12_BELOW_THRESH, \
//		 AWGLogicInputThreshold5V.iSegmentStartPt[1], AWGLogicInputThreshold5V.iSegmentStopPt[1], 1.5, APU12_ABOVE_THRESH );
//
//	mcuconnect	( MCU_CH0, "GROUP%d GROUP%d", SDI_APU_GP, SDO_APU_GP );
//
//	mcurun		( AWGLogicInputThreshold5V.cSeq ,MCU_NODIGITAL );
//
//	//Optional name array, can delete once apu12 whereat works
//	//namearray( "L3VOut", NAMEARRAY_APU12ADC, SDO_APU_GP, 1 );
//
//	
//	// Subject to change in debugging
//	Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD1 ), rsRising, NUM_SITES, 1.0, 130);
//	Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD2 ), rsFalling, NUM_SITES, 1.0, 180);
//
//	FOR_EACH_SITE (site)
//	{
//		start = AWGLogicInputThreshold5V.iSegmentStartPt[0];
//		stop = AWGLogicInputThreshold5V.iSegmentStopPt[0];
//
//		if ( (rsRising[site].value > start) && (rsRising[site].value < stop) )
//			dRisingV [site] = AWGLogicInputThreshold5V.AWGLoopUp (rsRising[site].value);
//		else
//			dRisingV [site] = -99.0;
//
//		start = AWGLogicInputThreshold5V.iSegmentStartPt[1];
//		stop = AWGLogicInputThreshold5V.iSegmentStopPt[1];
//
//		if ( (rsFalling[site].value > start) && (rsFalling[site].value < stop) )
//			dFalllingV [site] = AWGLogicInputThreshold5V.AWGLoopUp (rsFalling[site].value);
//		else
//			dFalllingV [site] = -99.0;
//
//		if ( ( dRisingV [site] != -99.0) && (dFalllingV [site] != -99.0) )
//			dHystV[site] = 1000.0* (dRisingV[site] - dFalllingV[site]);
//		else
//			dHystV[site] = -99.0;
//	}
//
//	apu12set(SDI_APU_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//
//	// Cleaning up
//
//	apu12set(VIO_APU_GP, APU12_FV, 3.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
//
//	tmMap.dtmux.b.tmux_sel = 0; // clean up TM register
//	serial.write( tmMap.dtmux );
//	serial.run();
//
//	cbitopen(C11_APUTOLSSX_OR_SPI_IN_GP, C14_APUTOEPAD_OR_SDO_GP); // C19_APUTOSA_OR_ENABLE_GP, C20_APUTOGLB_OR_LB_GP);
//	lwait (3 MS);
//
//	return( msSiteStat( MS_ALL ) );	
//
//} // END_ETS_PRGFLOW_FUNC
//

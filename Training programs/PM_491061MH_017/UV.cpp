#include	"includes.h"
//#define		USE_NEW_CODE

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



// Test Function: UV
ETS_PRGFLOW_FUNC UV( int DSIndex, LPCTSTR TestLabel )
{
	const bool onlyFallingVGSUV = true;

	const double lowSideVoltage = VREG_NOM/2.0;

	if( location == PROBETEST && probe_pass != PREBAKE )
		return( msSiteStat( MS_ALL ) );

	SetTestNumber( TestNmbr[DSIndex] );
	SetSubTestNumber( SubTestNmbr[DSIndex] );

	// ready for debug
	//return( msSiteStat( MS_ALL ) );


	// 2. Enter test mode
	//if( product == A491061 )
	//	apu12set( VIO_APU_GP, APU12_FV, VIO_MIN, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );

	//////////////////////////////////////
	// Power-up the DUT
	if( product == A491061 )
		apu12set( VIO_APU_GP, APU12_FV, VIO_MIN, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	else
	{
		apu12set( RESETN_APU_GP, APU12_FV, DIG_HI, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
		apu12set( POK_APU_GP, APU12_FV, DIG_HI, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	}
	dpinforce( "Enable", "1", DIG_HI, DIG_LO, MS_ALL );

	lwait( 1 MS );
	//Test_Mode_Key();	// unlock the test mode registers
	//lwait( 1 MS );
	
	dpinviset( "GHx", DPIN_LOAD, DIG_HI*0.5, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Reference for SDO Buffer, 500 Ohm R pullup to Voltage source

	cbitclose(C14_APUTOEPAD_OR_SDO_GP, C36_APUTO_CSXP_OR_CP4_CP1_TSTPNT_GP);
	lwait (3 MS);

	//////////////////////////////////////
	// VREG UV/OV thresholds
	/////////////////////////////////////

	int site;
	int ds_index_temp;

	// Put MON_VREG_UV on SDO
	tmMap.dtmux.b.tmux_sel = MON_VREG_UV; //  mon_vreg_uv 	51	analog monitor	VREG undervoltage
	serial.write( tmMap.dtmux );
	serial.run();

	// 3. Run AWG and find trip points
	apu12set(VREG_APU_GP, APU12_FVAWG, VregUV.dAWGArray[0], APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	apu12awgselect(VREG_APU_GP, VregUV.cAwgName, 1, VregUV.iTotalNumPts);

	apu12set(SDO_APU_GP, APU12_FI, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	apu12adcmode(SDO_APU_GP, APU12_MV, 1 );

	// Assuming 1.5V SDO threshold, assuming the waveform will be low to high, then high to low, subject to change when debugging
	apu12setwhereat(SDO_APU_GP, VregUV.iSegmentStartPt[0], VregUV.iSegmentStopPt[0], 1.5, APU12_ABOVE_THRESH , \
								VregUV.iSegmentStartPt[1], VregUV.iSegmentStopPt[1], 1.5, APU12_BELOW_THRESH );

	mcuconnect	( MCU_CH0, "GROUP%d GROUP%d", VREG_APU_GP, SDO_APU_GP );

	mcurun		( VregUV.cSeq ,MCU_NODIGITAL );

	//Optional name array, can delete once apu12 whereat works
	//namearray( "L3VOut", NAMEARRAY_APU12ADC, SDO_APU_GP, 1 );


	int start;
	int stop;
	RESULTS_STR rsRising	[NUM_SITES];
	RESULTS_STR rsFalling	[NUM_SITES];

	// Subject to change in debugging
	Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD1 ), rsRising, NUM_SITES, 1.0, 115);
	Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD2 ), rsFalling, NUM_SITES, 1.0, 231);

	double dRisingV		[NUM_SITES];
	double dFallingV	[NUM_SITES];
	double dHystV		[NUM_SITES];

	FOR_EACH_SITE (site)
	{
		start = VregUV.iSegmentStartPt[0];
		stop = VregUV.iSegmentStopPt[0];

		if ( (rsRising[site].value > start) && (rsRising[site].value < stop) )
			dFallingV [site] = VregUV.AWGLoopUp (rsRising[site].value);
		else
			dFallingV [site] = -99.0;

		start = VregUV.iSegmentStartPt[1];
		stop = VregUV.iSegmentStopPt[1];

		if ( (rsFalling[site].value > start) && (rsFalling[site].value < stop) )
			dRisingV [site] = VregUV.AWGLoopUp (rsFalling[site].value);
		else
			dRisingV [site] = -99.0;

		if ( ( dRisingV [site] != -99.0) && (dFallingV [site] != -99.0) )
			dHystV[site] = 1000.0* (dRisingV[site] - dFallingV[site]);
		else
			dHystV[site] = -99.0;
	}

	mcuconnect	( MCU_CHLOFF, "GROUP%d GROUP%d", VREG_APU_GP, SDO_APU_GP );

	///////////
	// Need to datalog here
	///////////
	ds_index_temp = DSIndex;	
	FOR_EACH_SITE (site)
	{
		DSIndex = ds_index_temp;

		msLogResult(site, DSIndex++, dRisingV[site]);
		msLogResult(site, DSIndex++, dFallingV[site]);
		msLogResult(site, DSIndex++, dHystV[site]);
	};	

	if(fastBin()) return( msSiteStat( MS_ALL ) );

	tmMap.dtmux.b.tmux_sel = MON_VREG_OV; // mon_vreg_ov 	50	analog monitor	VREG overvoltage
	serial.write( tmMap.dtmux );
	serial.run();


	// 3. Run AWG and find trip points
	apu12set(VREG_APU_GP, APU12_FVAWG, VregOV.dAWGArray[0], APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	apu12awgselect(VREG_APU_GP, VregOV.cAwgName, 1, VregOV.iTotalNumPts);

	apu12set(SDO_APU_GP, APU12_FI, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	apu12adcmode(SDO_APU_GP, APU12_MV, 1 );
	// Assuming 1.5V SDO threshold, assuming the waveform will be low to high, then high to low, subject to change when debugging
	apu12setwhereat(SDO_APU_GP, VregOV.iSegmentStartPt[0], VregOV.iSegmentStopPt[0], 1.5, APU12_ABOVE_THRESH, \
								VregOV.iSegmentStartPt[1], VregOV.iSegmentStopPt[1], 1.5, APU12_BELOW_THRESH  );

	mcuconnect	( MCU_CH0, "GROUP%d GROUP%d", VREG_APU_GP, SDO_APU_GP );

	mcurun		( VregOV.cSeq ,MCU_NODIGITAL );

	//Optional name array, can delete once apu12 whereat works
	//namearray( "LogE3VOut", NAMEARRAY_APU12ADC, SDO_APU_GP, 1 );

	// Subject to change in debugging
	Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD1 ), rsRising, NUM_SITES, 1.0, 140);
	Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD2 ), rsFalling, NUM_SITES, 1.0, 410);

	FOR_EACH_SITE (site)
	{
		start = VregOV.iSegmentStartPt[0];
		stop = VregOV.iSegmentStopPt[0];

		if ( (rsRising[site].value > start) && (rsRising[site].value < stop) )
			dRisingV [site] = VregOV.AWGLoopUp (rsRising[site].value);
		else
			dRisingV [site] = -99.0;

		start = VregOV.iSegmentStartPt[1];
		stop = VregOV.iSegmentStopPt[1];

		if ( (rsFalling[site].value > start) && (rsFalling[site].value < stop) )
			dFallingV [site] = VregOV.AWGLoopUp (rsFalling[site].value);
		else
			dFallingV [site] = -99.0;

		if ( ( dRisingV [site] != -99.0) && (dFallingV [site] != -99.0) )
			dHystV[site] = 1000.0* (dRisingV[site] - dFallingV[site]);
		else
			dHystV[site] = -99.0;
	}

	mcuconnect	( MCU_CHLOFF, "GROUP%d GROUP%d", VREG_APU_GP, SDO_APU_GP );

	apu12set(VREG_APU_GP, APU12_FV, 14.5, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

	ds_index_temp = DSIndex;	
	FOR_EACH_SITE (site)
	{
		DSIndex = ds_index_temp;

		msLogResult(site, DSIndex++, dRisingV[site]);
		msLogResult(site, DSIndex++, dFallingV[site]);
		msLogResult(site, DSIndex++, dHystV[site]);
	};	
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	//////////////////////////////////////
	// END of VREG UV/OV thresholds
	/////////////////////////////////////


	///////////////////////////////////////
	// VBB UV/OV thresholds
	///////////////////////////////////////

	// Need to switch to SPU for VBB, as APU11 is currently used
	dpinforce( "Enable", "0", DIG_HI, DIG_LO, MS_ALL );

	if( product == A491061 )
		apu12set( VIO_APU_GP, APU12_FV, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	else
	{
		apu12set( RESETN_APU_GP, APU12_FV, DIG_LO, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
		apu12set( POK_APU_GP, APU12_FV, DIG_LO, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	}

	apu12set(VBB_APU_GP, APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	gpropenm(GPM_UP2_APU_GP); // APU11 is also used on DIAG but that relay (K11) isn't close
	lwait (3 MS);

	sp100set(VBB_SPU_GP, SP_FV, 0.0, SP_30V, SP_10MA );	// Spike Vbb neg, range change to 10mA
	gprclosem(GPM_UP2_SPUB_GP);
	lwait (3 MS);

	sp100set(VBB_SPU_GP, SP_FV, VBB_NOM, SP_100V, SP_100MA );
	lwait (1 MS);

	if( product == A491061 )
		apu12set( VIO_APU_GP, APU12_FV, VIO_MIN, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	else
	{
		apu12set( RESETN_APU_GP, APU12_FV, DIG_HI, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
		apu12set( POK_APU_GP, APU12_FV, DIG_HI, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	}

	dpinforce( "Enable", "1", DIG_HI, DIG_LO, MS_ALL );
	lwait( 1 MS );

	// slowly get VBB voltage up
	sp100setcapload(VBB_SPU_GP, SP_FVAWG, VBBOV.dAWGArray[0], SP_100V, SP_100MA, 5 );
	sp100awgselect(VBB_SPU_GP, VBBOV.cAwgName, 1, 1, VBBOV.iTotalNumPts, 0 );

	custMap.reset();
	tmMap.reset();											// power-up: clear/initialize the shadow-registers

	Test_Mode_Key();	// unlock the test mode registers
	lwait( 1 MS );

	// Put MON_VBB_OV on SDO
	tmMap.dtmux.b.tmux_sel = MON_VBB_OV; // mon_vbb_ov 	38	analog monitor	VBB overvoltage
	serial.write( tmMap.dtmux );
	serial.run();


	apu12set(SDO_APU_GP, APU12_FI, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	apu12adcmode(SDO_APU_GP, APU12_MV, 1 );
	// Assuming 1.5V SDO threshold, assuming the waveform will be low to high, then high to low, subject to change when debugging
	apu12setwhereat(SDO_APU_GP, VBBOV.iSegmentStartPt[0], VBBOV.iSegmentStopPt[0], 0.5, APU12_ABOVE_THRESH, \
								VBBOV.iSegmentStartPt[1], VBBOV.iSegmentStopPt[1], 2.5, APU12_BELOW_THRESH  );

	mcuconnect	( MCU_CH0, "GROUP%d GROUP%d", VREG_APU_GP, VBB_SPU_GP );

	mcurun		( VBBOV.cSeq ,MCU_NODIGITAL );

	//Optional name array, can delete once apu12 whereat works
	//namearray( "VbbOVTM", NAMEARRAY_APU12ADC, SDO_APU_GP, 1 );

	// Subject to change in debugging
	Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD1 ), rsRising, NUM_SITES, 1.0, 140);

	Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD2 ), rsFalling, NUM_SITES, 1.0, 410);

	FOR_EACH_SITE (site)
	{
		start = VBBOV.iSegmentStartPt[0];
		stop = VBBOV.iSegmentStopPt[0];

		if ( (rsRising[site].value > start) && (rsRising[site].value < stop) )
			dRisingV [site] = VBBOV.AWGLoopUp (rsRising[site].value-6);	//-6 is to correlate to scope, not sure why??
		else
			dRisingV [site] = -99.0;

		start = VBBOV.iSegmentStartPt[1];
		stop = VBBOV.iSegmentStopPt[1];

		if ( (rsFalling[site].value > start) && (rsFalling[site].value < stop) )
			dFallingV [site] = VBBOV.AWGLoopUp (rsFalling[site].value-6); //-6 is to correlate to scope, not sure why??
		else
			dFallingV [site] = -99.0;

		if ( ( dRisingV [site] != -99.0) && (dFallingV [site] != -99.0) )
			dHystV[site] = (dRisingV[site] - dFallingV[site]);
		else
			dHystV[site] = -99.0;
	}

	mcuconnect	( MCU_CHLOFF, "GROUP%d GROUP%d", VBB_SPU_GP, SDO_APU_GP );

	ds_index_temp = DSIndex;	
	FOR_EACH_SITE (site)
	{
		DSIndex = ds_index_temp;

		msLogResult(site, DSIndex++, dRisingV[site]);
		msLogResult(site, DSIndex++, dFallingV[site]);
		msLogResult(site, DSIndex++, dHystV[site]);
	};	

	// Putting VBB APU back
	dpinforce( "Enable", "0", DIG_HI, DIG_LO, MS_ALL );

	if( product == A491061 )
		apu12set( VIO_APU_GP, APU12_FV, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	else
	{
		apu12set( RESETN_APU_GP, APU12_FV, DIG_LO, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
		apu12set( POK_APU_GP, APU12_FV, DIG_LO, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	}

	sp100set(VBB_SPU_GP, SP_FV, 0.0, SP_30V, SP_10MA );	// Spike Vbb neg, range change to 10mA
	lwait (1 MS);

	sp100set(VBB_SPU_GP, SP_OFF, 0.0, SP_30V, SP_100MA );
	gpropenm(GPM_UP2_SPUB_GP); 
	gprclosem(GPM_UP2_APU_GP); 
	lwait (3 MS);

	apu12set(VBB_APU_GP, APU12_FV, VBB_NOM, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

	if( product == A491061 )
		apu12set( VIO_APU_GP, APU12_FV, VIO_MIN, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	else
	{
		apu12set( RESETN_APU_GP, APU12_FV, DIG_HI, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
		apu12set( POK_APU_GP, APU12_FV, DIG_HI, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	}

	dpinforce( "Enable", "1", DIG_HI, DIG_LO, MS_ALL );
	lwait (1 MS);

	// By now we have switched back to APU on VBB, and previous TM should have been erased

	custMap.reset();
	tmMap.reset();											// power-up: clear/initialize the shadow-registers

	Test_Mode_Key();	// unlock the test mode registers
	lwait( 1 MS );

	// Put MON_VBB_UV on SDO
	tmMap.dtmux.b.tmux_sel = MON_VBB_UV; // mon_vbb_uv 	39	analog monitor	VBB undervoltage
	serial.write( tmMap.dtmux );
	serial.run();

	apu12set(VBB_APU_GP, APU12_FVAWG, VBBUV.dAWGArray[0], APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	apu12awgselect(VBB_APU_GP, VBBUV.cAwgName, 1, VBBUV.iTotalNumPts);

	apu12set(SDO_APU_GP, APU12_FI, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	apu12adcmode(SDO_APU_GP, APU12_MV, 1 );
	// Assuming 1.5V SDO threshold, assuming the waveform will be low to high, then high to low, subject to change when debugging
	apu12setwhereat(SDO_APU_GP, VBBUV.iSegmentStartPt[0], VBBUV.iSegmentStopPt[0], 1.5, APU12_ABOVE_THRESH, \
								VBBUV.iSegmentStartPt[1], VBBUV.iSegmentStopPt[1], 1.5, APU12_BELOW_THRESH  );

	mcuconnect	( MCU_CH0, "GROUP%d GROUP%d", VBB_APU_GP, SDO_APU_GP );

	mcurun		( VBBUV.cSeq ,MCU_NODIGITAL );

	//Optional name array, can delete once apu12 whereat works
	//namearray( "VBBUV", NAMEARRAY_APU12ADC, SDO_APU_GP, 1 );

	// Subject to change in debugging
	Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD1 ), rsFalling , NUM_SITES, 1.0, 140);
	Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD2 ), rsRising, NUM_SITES, 1.0, 410);

	FOR_EACH_SITE (site)
	{
		start = VBBUV.iSegmentStartPt[0];
		stop = VBBUV.iSegmentStopPt[0];

		if ( (rsFalling[site].value > start) && (rsFalling[site].value < stop) )
			dFallingV [site] = VBBUV.AWGLoopUp (rsFalling[site].value);
		else
			dFallingV [site] = -99.0;

		start = VBBUV.iSegmentStartPt[1];
		stop = VBBUV.iSegmentStopPt[1];

		if ( (rsRising[site].value > start) && (rsRising[site].value < stop) )
			dRisingV [site] = VBBUV.AWGLoopUp (rsRising[site].value);
		else
			dRisingV [site] = -99.0;

		if ( ( dRisingV [site] != -99.0) && (dFallingV [site] != -99.0) )
			dHystV[site] = 1000.0* (dRisingV[site] - dFallingV[site] );
		else
			dHystV[site] = -99.0;
	}

	mcuconnect	( MCU_CHLOFF, "GROUP%d GROUP%d", VBB_APU_GP, SDO_APU_GP );

	apu12set(VBB_APU_GP, APU12_FV, VBB_NOM, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

	ds_index_temp = DSIndex;	
	FOR_EACH_SITE (site)
	{
		DSIndex = ds_index_temp;

		msLogResult(site, DSIndex++, dFallingV[site]);
		msLogResult(site, DSIndex++, dRisingV[site]);
		msLogResult(site, DSIndex++, dHystV[site]);
	};	
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	///////////////////////////////////////
	// End of VBB UV/OV thresholds
	///////////////////////////////////////


	///////////////////////////////////////
	// VPP UV threshold
	///////////////////////////////////////
	// Put MON_VBB_UV on SDO
	tmMap.dtmux.b.tmux_sel = EE_VBB_OK; //  ee_vbb_ok	105	digital core	EEPROM programming pulse voltage is ok
	serial.write( tmMap.dtmux );
	serial.run();

	apu12set(VBB_APU_GP, APU12_FVAWG, VPPUV.dAWGArray[0], APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	apu12awgselect(VBB_APU_GP, VPPUV.cAwgName, 1, VPPUV.iTotalNumPts);

	apu12set(SDO_APU_GP, APU12_FI, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	apu12adcmode(SDO_APU_GP, APU12_MV, 1 );
	// Assuming 1.5V SDO threshold, assuming the waveform will be low to high, then high to low, subject to change when debugging
	apu12setwhereat(SDO_APU_GP, VPPUV.iSegmentStartPt[0], VPPUV.iSegmentStopPt[0], 1.5, APU12_BELOW_THRESH, \
								VPPUV.iSegmentStartPt[1], VPPUV.iSegmentStopPt[1], 1.5, APU12_ABOVE_THRESH  );

	mcuconnect	( MCU_CH0, "GROUP%d GROUP%d", VBB_APU_GP, SDO_APU_GP );

	mcurun		( VPPUV.cSeq ,MCU_NODIGITAL );

	//Optional name array, can delete once apu12 whereat works
	//namearray( "VPPUV", NAMEARRAY_APU12ADC, SDO_APU_GP, 1 );

	// Subject to change in debugging
	Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD1 ), rsFalling , NUM_SITES, 1.0, 140);
	Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD2 ), rsRising, NUM_SITES, 1.0, 410);

	FOR_EACH_SITE (site)
	{
		start = VPPUV.iSegmentStartPt[0];
		stop = VPPUV.iSegmentStopPt[0];

		if ( (rsFalling[site].value > start) && (rsFalling[site].value < stop) )
			dFallingV [site] = VPPUV.AWGLoopUp (rsFalling[site].value);
		else
			dFallingV [site] = -99.0;

		start = VPPUV.iSegmentStartPt[1];
		stop = VPPUV.iSegmentStopPt[1];

		if ( (rsRising[site].value > start) && (rsRising[site].value < stop) )
			dRisingV [site] = VPPUV.AWGLoopUp (rsRising[site].value);
		else
			dRisingV [site] = -99.0;

		if ( ( dRisingV [site] != -99.0) && (dFallingV [site] != -99.0) )
			dHystV[site] = 1000.0* (dRisingV[site] - dFallingV[site]);
		else
			dHystV[site] = -99.0;
	}

	mcuconnect	( MCU_CHLOFF, "GROUP%d GROUP%d", VBB_APU_GP, SDO_APU_GP );

	apu12set(VBB_APU_GP, APU12_FV, VBB_NOM, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

	ds_index_temp = DSIndex;	
	FOR_EACH_SITE (site)
	{
		DSIndex = ds_index_temp;

		msLogResult(site, DSIndex++, dRisingV[site]);
		msLogResult(site, DSIndex++, dFallingV[site]);
		msLogResult(site, DSIndex++, dHystV[site]);
	};	
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	///////////////////////////////////////
	// End of VPP UV threshold
	///////////////////////////////////////
	
	///////////////////////////////////////
	// VIO/VBB POR voltage (rising and falling)
	///////////////////////////////////////
	// 491061 uses VIO; 491071 uses VBB
	// Program TM_VPOS, ramp VIO or VBB Votlage	
	// capture Voltage on SDO and Current on VIO or VBB. 
	// Falling threshold is when BG is no longer on SDO, 
	// rising threshold is based on VIO or VBB current.

	tmMap.dtmux.b.tmux_sel = 0; // Erase DTMUX register
	serial.write( tmMap.dtmux );

	if (product == A491061)
		apu12set(VIO_APU_GP, APU12_FVAWG, VIOPOR.dAWGArray[0], APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	else
		apu12set(VBB_APU_GP, APU12_FVAWG, VBBPOR.dAWGArray[0], APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

	// Switching modes on the Vio APU disrupts the test modes. Have to re-enter.

	custMap.reset();
	tmMap.reset();											// power-up: clear/initialize the shadow-registers

	Test_Mode_Key();	// unlock the test mode registers
	lwait( 1 MS );


	tmMap.ext_test1.b.tm_en_atb = true;
	serial.write( tmMap.ext_test1 );
	tmMap.ext_test0.b.tm_bg = 1; // Get BG out
	serial.write( tmMap.ext_test0 );

	serial.run();

	if (product == A491061)
	{
		apu12awgselect(VIO_APU_GP, VIOPOR.cAwgName, 1, VIOPOR.iTotalNumPts);
		apu12adcmode(VIO_APU_GP, APU12_MI_1X, 1 );
	}
	else
	{
		apu12awgselect(VBB_APU_GP, VBBPOR.cAwgName, 1, VBBPOR.iTotalNumPts);
		apu12adcmode(VBB_APU_GP, APU12_MI_1X, 1 );
	}

	// APU on SDO is not in use so turn it off
	apu12set(SDO_APU_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	apu12adcmode(SDO_APU_GP, APU12_ADC_OFF, 1 );

	// switch out digital buffer so DPIN VI can provide a current load
	cbitopen( C16_SDOTODPIN_OR_BUFFER_GP, C14_APUTOEPAD_OR_SDO_GP );

	// Get QMS on SDO
	cbitclose( C48_SDODISC_OR_QMS_GP, C34_QMSDISC_OR_SDO_GP, C17_SDOTOQMS_OR_BUFFER_GP );
	lwait (3 MS);

	qmsset		( SDO_QMS_GP, QMS_2V, QMS_100KHZ );
	qmsadcmode	( SDO_QMS_GP, QMS_ADC12 );

	// adding a resistive load on the BG output to help it settle quicker
	dpinviset("SDO",DPIN_LOAD,0.1,DPIN_8V,DPIN_8UA,DPIN_CLAMP_OFF,DPIN_CLAMP_OFF,MS_ALL);

	if (product == A491061)
	{
		mcuconnect	( MCU_CH0, "GROUP%d GROUP%d", VIO_APU_GP, SDO_QMS_GP );

		mcurun		( VIOPOR.cSeq ,MCU_NODIGITAL );

		namearray( "VIOPOR", NAMEARRAY_APU12ADC, VIO_APU_GP, 1 );
		namearray( "VIOVBG", NAMEARRAY_QMS_DSP, SDO_QMS_GP, 1 );

		duplicate( "VIOPOR", "VIOPOR_B", 2, VIOPOR.iTotalNumPts );
		subtract( "VIOPOR_B", "VIOPOR",  "VIOPOR_DV", 1, VIOPOR.iTotalNumPts-1 );
	}
	else
	{
		mcuconnect	( MCU_CH0, "GROUP%d GROUP%d", VBB_APU_GP, SDO_QMS_GP );

		mcurun		( VBBPOR.cSeq ,MCU_NODIGITAL );

		namearray( "VBBPOR", NAMEARRAY_APU12ADC, VBB_APU_GP, 1 );
		namearray( "VBBVBG", NAMEARRAY_QMS_DSP, SDO_QMS_GP, 1 );

		duplicate( "VBBPOR", "VBBPOR_B", 2, VBBPOR.iTotalNumPts );
		subtract( "VBBPOR_B", "VBBPOR",  "VBBPOR_DV", 1, VBBPOR.iTotalNumPts-1 );
	}


	// remove the load
	dpinviset("SDO",DPIN_OFF,0.0,DPIN_8V,DPIN_8UA,DPIN_CLAMP_OFF,DPIN_CLAMP_OFF,MS_ALL);

	cbitclose( C16_SDOTODPIN_OR_BUFFER_GP );
	lwait( T_RELAY_CLOSE );

	// Falling threshold is when BG is no longer on SDO

	// Find out where the BG baseline is
	RESULTS_STR	rsBGBaseline	[NUM_SITES];

		// Assuming at least the first 15 pts are baseline
	if (product == A491061)
		Results(dspaverage("VIOVBG", VIOPOR.iSegmentStartPt[0]+ 5, VIOPOR.iSegmentStartPt[0]+15 ), rsBGBaseline, NUM_SITES, 1.0, 1.25);
	else
		Results(dspaverage("VBBVBG", VBBPOR.iSegmentStartPt[0]+ 5, VBBPOR.iSegmentStartPt[0]+15 ), rsBGBaseline, NUM_SITES, 1.0, 1.25);

	ACCUMULATOR_STR	asTripPoint	[NUM_SITES];

	FOR_EACH_SITE(site)
	{
		asTripPoint[site].value1 = 0.75 * rsBGBaseline[site].value;
	}
	groupsetaccumulator(asTripPoint, NUM_SITES);
	if (product == A491061)
	{
		Results(dspwhereat("VIOVBG", VIOPOR.iSegmentStartPt[0], VIOPOR.iSegmentStopPt[0] , USE_ACCUM ), rsFalling, NUM_SITES, 1.0, 1.25);
		Results(whereat("VIOPOR_DV", VIOPOR.iSegmentStartPt[1], VIOPOR.iSegmentStopPt[1]-1 , 0.5 ), rsRising, NUM_SITES, 1.0, 1.25);
	}
	else
	{
		Results(dspwhereat("VBBVBG", VBBPOR.iSegmentStartPt[0], VBBPOR.iSegmentStopPt[0] , USE_ACCUM ), rsFalling, NUM_SITES, 1.0, 1.25);
		Results(whereat("VBBPOR_DV", VBBPOR.iSegmentStopPt[1]-1, VBBPOR.iSegmentStartPt[1], 0.5 ), rsRising, NUM_SITES, 1.0, 1.25);
	}

	// rising threshold is based on VIO or VBBcurrent.
	// the assumption is that the VIO or VBB current will jump up once the voltage passes the threshold

	//// Find out where the Ivio baseline is
	//RESULTS_STR	rsIVIOBaseline	[NUM_SITES];

	//// Assuming at least the last 10 pts are baseline
	//Results(average("VIOPOR", VIOPOR.iSegmentStopPt[1]-10, VIOPOR.iSegmentStopPt[1] ), rsIVIOBaseline, NUM_SITES, 1.0, 3.15);

	//FOR_EACH_SITE(site)
	//{
	//	asTripPoint[site].value1 = 0.5 * rsIVIOBaseline[site].value;
	//}
	//groupsetaccumulator(asTripPoint, NUM_SITES);
	//Results(whereat("VIOPOR", VIOPOR.iSegmentStartPt[1], VIOPOR.iSegmentStopPt[1] , USE_ACCUM ), rsRising, NUM_SITES, 1.0, 1.25);


	FOR_EACH_SITE(site)
	{
		if (product == A491061)
		{
			start = VIOPOR.iSegmentStartPt[0];
			stop = VIOPOR.iSegmentStopPt[0];
		}
		else
		{
			start = VBBPOR.iSegmentStartPt[0];
			stop = VBBPOR.iSegmentStopPt[0];
		}

		if ( (rsFalling[site].value > start) && (rsFalling[site].value < stop) )
			dFallingV [site] = product == A491061 ? VIOPOR.AWGLoopUp (rsFalling[site].value) : VBBPOR.AWGLoopUp (rsFalling[site].value);
		else
			dFallingV [site] = -99.0;

		if (product == A491061)
		{
			start = VIOPOR.iSegmentStartPt[1];
			stop = VIOPOR.iSegmentStopPt[1];
		}
		else
		{
			start = VBBPOR.iSegmentStartPt[1];
			stop = VBBPOR.iSegmentStopPt[1];
		}

		if ( (rsRising[site].value > start) && (rsRising[site].value < stop) )
			dRisingV [site] = product == A491061 ? VIOPOR.AWGLoopUp (rsRising[site].value) : VBBPOR.AWGLoopUp (rsRising[site].value);
		else
			dRisingV [site] = -99.0;

		if ( ( dRisingV [site] != -99.0) && (dFallingV [site] != -99.0) )
			dHystV[site] = 1000.0* (dRisingV[site] - dFallingV[site]);
		else
			dHystV[site] = -99.0;
	}

	// Restore VIO APU
	if (product == A491061)
	{
		apu12set(VIO_APU_GP, APU12_FV, 3.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
		apu12adcmode(VIO_APU_GP, APU12_ADC_OFF, 1 );
	}
	else
	{
		apu12set(VBB_APU_GP, APU12_FV, VBB_NOM, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
		apu12adcmode(VBB_APU_GP, APU12_ADC_OFF, 1 );
	}


/*	// Remove QMS from SDO
	qmsset		( SDO_QMS_GP, QMS_OFF, QMS_100KHZ );
	qmsadcmode	( SDO_QMS_GP, QMS_ADC_OFF );

	cbitopen( C48_SDODISC_OR_QMS_GP, C34_QMSDISC_OR_SDO_GP, C17_SDOTOQMS_OR_BUFFER_GP );
	lwait (3 MS);
*/
	mcuconnect	( MCU_CHLOFF, "GROUP%d GROUP%d", product == A491061 ? VIO_APU_GP : VBB_APU_GP, SDO_QMS_GP );

	apu12set(VIO_APU_GP, APU12_FV, 5.5, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

	DSIndex += product == A491061 ? 0 : 3;
	SetSubTestNumber( SubTestNmbr[DSIndex] );

	ds_index_temp = DSIndex;	
	FOR_EACH_SITE (site)
	{
		DSIndex = ds_index_temp;

		msLogResult(site, DSIndex++, dRisingV[site]);
		msLogResult(site, DSIndex++, dFallingV[site]);
		msLogResult(site, DSIndex++, dHystV[site]);
	};	

	if(fastBin()) return( msSiteStat( MS_ALL ) );

	custMap.reset();
	tmMap.reset();											// power-up: clear/initialize the shadow-registers

	Test_Mode_Key();	// unlock the test mode registers
	lwait( 1 MS );

	tmMap.ext_test0.b.tm_bg = 0; // clear BG TM from previous test
	serial.write( tmMap.ext_test0 );

	serial.run();

	DSIndex += product == A491061 ? 3 : 0;
	SetSubTestNumber( SubTestNmbr[DSIndex] );

	///////////////////////////////////////
	// End of VIO/VBB POR voltage
	///////////////////////////////////////

	/////////////////////////////////////////
	// Logic IO undervoltage and overvoltage
	// 1. UV, VLM = 0 and VLM = 1
	// 2. OV, VLM = 1 amd VLM = 1
	/////////////////////////////////////////


	/////////////////////////////////////////
	// 1. UV, VLM = 0 and VLM = 1
	if (product == A491061)
	{
		// VLM 0
		custMap.config6.b6.VLM = 0;
		serial.write( custMap.config6);

		tmMap.dtmux.b.tmux_sel = MON_VPOSIO_UV; //  mon_vposio_uv 	56	analog monitor	VPOSIO undervoltage
		serial.write( tmMap.dtmux );

		serial.run();

		apu12set(VIO_APU_GP, APU12_FVAWG, LUV_VLM0.dAWGArray[0], APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
		apu12awgselect(VIO_APU_GP, LUV_VLM0.cAwgName, 1, LUV_VLM0.iTotalNumPts);

//		apu12set(SDO_APU_GP, APU12_FI, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//		apu12adcmode(SDO_APU_GP, APU12_MV, 1 );

		qmsset		( SDO_QMS_GP, QMS_10V, QMS_100KHZ );
		qmsadcmode	( SDO_QMS_GP, QMS_ADC12 );

		// Assuming 1.5V SDO threshold, assuming the waveform will be low to high, then high to low, subject to change when debugging
//		apu12setwhereat(SDO_APU_GP, LUV_VLM0.iSegmentStartPt[0], LUV_VLM0.iSegmentStopPt[0], 1.5, APU12_ABOVE_THRESH, \
			LUV_VLM0.iSegmentStartPt[1], LUV_VLM0.iSegmentStopPt[1], 1.5, APU12_BELOW_THRESH  );

		mcuconnect	( MCU_CH0, "GROUP%d GROUP%d", VIO_APU_GP, SDO_QMS_GP );

		mcurun		( LUV_VLM0.cSeq ,MCU_NODIGITAL );

		//Optional name array, can delete once apu12 whereat works
		//namearray( "LUV_VLM0", NAMEARRAY_APU12ADC, SDO_APU_GP, 1 );

		namearray( "LUV_VLM0", NAMEARRAY_QMS_DSP, SDO_QMS_GP, 1 );

		Results(dspwhereat("LUV_VLM0", LUV_VLM0.iSegmentStartPt[0], LUV_VLM0.iSegmentStopPt[0] , 1.5 ), rsFalling, NUM_SITES, 1.0, 140);
		Results(dspwhereat("LUV_VLM0", LUV_VLM0.iSegmentStartPt[1], LUV_VLM0.iSegmentStopPt[1] , 1.5 ), rsRising, NUM_SITES, 1.0, 410);

/*		// Subject to change in debugging
		Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD1 ), rsFalling, NUM_SITES, 1.0, 140);
		Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD2 ), rsRising, NUM_SITES, 1.0, 410);
*/
		FOR_EACH_SITE (site)
		{
			start = LUV_VLM0.iSegmentStartPt[0];
			stop = LUV_VLM0.iSegmentStopPt[0];

			if ( (rsFalling[site].value > start) && (rsFalling[site].value < stop) )
				dFallingV [site] = LUV_VLM0.AWGLoopUp (rsFalling[site].value);
			else
				dFallingV [site] = -99.0;

			start = LUV_VLM0.iSegmentStartPt[1];
			stop = LUV_VLM0.iSegmentStopPt[1];

			if ( (rsRising[site].value > start) && (rsRising[site].value < stop) )
				dRisingV [site] = LUV_VLM0.AWGLoopUp (rsRising[site].value);
			else
				dRisingV [site] = -99.0;

			if ( ( dRisingV [site] != -99.0) && (dFallingV [site] != -99.0) )
				dHystV[site] = 1000.0* (dRisingV[site] - dFallingV[site]);
			else
				dHystV[site] = -99.0;
		}

		mcuconnect	( MCU_CHLOFF, "GROUP%d GROUP%d", VIO_APU_GP, SDO_QMS_GP );

		ds_index_temp = DSIndex;	
		FOR_EACH_SITE (site)
		{
			DSIndex = ds_index_temp;

			msLogResult(site, DSIndex++, dRisingV[site]);
			msLogResult(site, DSIndex++, dFallingV[site]);
			msLogResult(site, DSIndex++, dHystV[site]);
		};	

		// VLM = 1
		custMap.config6.b6.VLM = 1;
		serial.write( custMap.config6);

		serial.run();

		apu12set(VIO_APU_GP, APU12_FVAWG, LUV_VLM1.dAWGArray[0], APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
		apu12awgselect(VIO_APU_GP, LUV_VLM1.cAwgName, 1, LUV_VLM1.iTotalNumPts);

//		apu12set(SDO_APU_GP, APU12_FI, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//		apu12adcmode(SDO_APU_GP, APU12_MV, 1 );
		qmsset		( SDO_QMS_GP, QMS_10V, QMS_100KHZ );
		qmsadcmode	( SDO_QMS_GP, QMS_ADC12 );

		// Assuming 1.5V SDO threshold, assuming the waveform will be low to high, then high to low, subject to change when debugging
//		apu12setwhereat(SDO_APU_GP, LUV_VLM1.iSegmentStartPt[0], LUV_VLM1.iSegmentStopPt[0], 1.5, APU12_ABOVE_THRESH, \
			LUV_VLM1.iSegmentStartPt[1], LUV_VLM1.iSegmentStopPt[1], 1.5, APU12_BELOW_THRESH  );

		mcuconnect	( MCU_CH0, "GROUP%d GROUP%d", VIO_APU_GP, SDO_QMS_GP );

		mcurun		( LUV_VLM1.cSeq ,MCU_NODIGITAL );

		//Optional name array, can delete once apu12 whereat works
		//namearray( "LUV_VLM1", NAMEARRAY_APU12ADC, SDO_APU_GP, 1 );

		namearray( "LUV_VLM1", NAMEARRAY_QMS_DSP, SDO_QMS_GP, 1 );

		Results(dspwhereat("LUV_VLM1", LUV_VLM1.iSegmentStartPt[0], LUV_VLM1.iSegmentStopPt[0] , 1.5 ), rsFalling, NUM_SITES, 1.0, 140);
		Results(dspwhereat("LUV_VLM1", LUV_VLM1.iSegmentStartPt[1], LUV_VLM1.iSegmentStopPt[1] , 1.5 ), rsRising, NUM_SITES, 1.0, 410);

/*		// Subject to change in debugging
		Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD1 ), rsFalling , NUM_SITES, 1.0, 140);
		Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD2 ), rsRising, NUM_SITES, 1.0, 410);
*/
		FOR_EACH_SITE (site)
		{
			start = LUV_VLM1.iSegmentStartPt[0];
			stop = LUV_VLM1.iSegmentStopPt[0];

			if ( (rsFalling[site].value > start) && (rsFalling[site].value < stop) )
				dFallingV [site] = LUV_VLM1.AWGLoopUp (rsFalling[site].value);
			else
				dFallingV [site] = -99.0;

			start = LUV_VLM1.iSegmentStartPt[1];
			stop = LUV_VLM1.iSegmentStopPt[1];

			if ( (rsRising[site].value > start) && (rsRising[site].value < stop) )
				dRisingV [site] = LUV_VLM1.AWGLoopUp (rsRising[site].value);
			else
				dRisingV [site] = -99.0;

			if ( ( dRisingV [site] != -99.0) && (dFallingV [site] != -99.0) )
				dHystV[site] = 1000.0* (dRisingV[site] - dFallingV[site]);
			else
				dHystV[site] = -99.0;
		}

		mcuconnect	( MCU_CHLOFF, "GROUP%d GROUP%d", VIO_APU_GP, SDO_QMS_GP );

		ds_index_temp = DSIndex;	
		FOR_EACH_SITE (site)
		{
			DSIndex = ds_index_temp;

			msLogResult(site, DSIndex++, dRisingV[site]);
			msLogResult(site, DSIndex++, dFallingV[site]);
			msLogResult(site, DSIndex++, dHystV[site]);
		};	

		/////////////////////////////////////////
		// 2. OV, VLM = 0 and VLM = 1

		// VLM = 0
		custMap.config6.b6.VLM = 0;
		serial.write( custMap.config6);

		tmMap.dtmux.b.tmux_sel = MON_VPOSIO_OV; // mon_vposio_ov 	55	analog monitor	VPOSIO undervoltage
		serial.write( tmMap.dtmux );

		serial.run();

		apu12set(VIO_APU_GP, APU12_FVAWG, LOV_VLM0.dAWGArray[0], APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
		apu12awgselect(VIO_APU_GP, LOV_VLM0.cAwgName, 1, LOV_VLM0.iTotalNumPts);

/*		apu12set(SDO_APU_GP, APU12_FI, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
		apu12adcmode(SDO_APU_GP, APU12_MV, 1 );
		// Assuming 1.5V SDO threshold, assuming the waveform will be low to high, then high to low, subject to change when debugging
		apu12setwhereat(SDO_APU_GP, LOV_VLM0.iSegmentStartPt[0], LOV_VLM0.iSegmentStopPt[0], 0.2, APU12_ABOVE_THRESH, \
			LOV_VLM0.iSegmentStartPt[1], LOV_VLM0.iSegmentStopPt[1], 1.5, APU12_BELOW_THRESH  );
*/

		qmsset		( SDO_QMS_GP, QMS_10V, QMS_100KHZ );
		qmsadcmode	( SDO_QMS_GP, QMS_ADC12 );

		mcuconnect	( MCU_CH0, "GROUP%d GROUP%d", VIO_APU_GP, SDO_QMS_GP );

		mcurun		( LOV_VLM0.cSeq ,MCU_NODIGITAL );

		//Optional name array, can delete once apu12 whereat works
		//namearray( "LOV_VLM0", NAMEARRAY_APU12ADC, SDO_APU_GP, 1 );

		namearray( "LOV_VLM0", NAMEARRAY_QMS_DSP, SDO_QMS_GP, 1 );

		Results(dspwhereat("LOV_VLM0", LOV_VLM0.iSegmentStartPt[0], LOV_VLM0.iSegmentStopPt[0] , 0.2 ), rsRising, NUM_SITES, 1.0, 140);
		Results(dspwhereat("LOV_VLM0", LOV_VLM0.iSegmentStartPt[1], LOV_VLM0.iSegmentStopPt[1] , 1.5 ), rsFalling, NUM_SITES, 1.0, 410);


/*		// Subject to change in debugging
		Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD1 ), rsRising , NUM_SITES, 1.0, 140);
		Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD2 ), rsFalling, NUM_SITES, 1.0, 410);
*/
		FOR_EACH_SITE (site)
		{
			start = LOV_VLM0.iSegmentStartPt[0];
			stop = LOV_VLM0.iSegmentStopPt[0];

			if ( (rsRising[site].value > start) && (rsRising[site].value < stop) )
				dRisingV [site] = LOV_VLM0.AWGLoopUp (rsRising[site].value);
			else
				dRisingV [site] = -99.0;

			start = LOV_VLM0.iSegmentStartPt[1];
			stop = LOV_VLM0.iSegmentStopPt[1];

			if ( (rsFalling[site].value > start) && (rsFalling[site].value < stop) )
				dFallingV [site] = LOV_VLM0.AWGLoopUp (rsFalling[site].value);
			else
				dFallingV [site] = -99.0;

			if ( ( dRisingV [site] != -99.0) && (dFallingV [site] != -99.0) )
				dHystV[site] = 1000.0* (dRisingV[site] - dFallingV[site]);
			else
				dHystV[site] = -99.0;
		}

		mcuconnect	( MCU_CHLOFF, "GROUP%d GROUP%d", VIO_APU_GP, SDO_QMS_GP );

		ds_index_temp = DSIndex;	
		FOR_EACH_SITE (site)
		{
			DSIndex = ds_index_temp;

			msLogResult(site, DSIndex++, dRisingV[site]);
			msLogResult(site, DSIndex++, dFallingV[site]);
			msLogResult(site, DSIndex++, dHystV[site]);
		};	

		// VLM = 1
		custMap.config6.b6.VLM = 1;
		serial.write( custMap.config6);

		serial.run();

		apu12set(VIO_APU_GP, APU12_FVAWG, LOV_VLM1.dAWGArray[0], APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
		apu12awgselect(VIO_APU_GP, LOV_VLM1.cAwgName, 1, LOV_VLM1.iTotalNumPts);

/*		apu12set(SDO_APU_GP, APU12_FI, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
		apu12adcmode(SDO_APU_GP, APU12_MV, 1 );
		// Assuming 1.5V SDO threshold, assuming the waveform will be low to high, then high to low, subject to change when debugging
		apu12setwhereat(SDO_APU_GP, LOV_VLM1.iSegmentStartPt[0], LOV_VLM1.iSegmentStopPt[0], 0.5, APU12_ABOVE_THRESH, \
			LOV_VLM1.iSegmentStartPt[1], LOV_VLM1.iSegmentStopPt[1], 0.5, APU12_BELOW_THRESH  );
*/

		qmsset		( SDO_QMS_GP, QMS_10V, QMS_100KHZ );
		qmsadcmode	( SDO_QMS_GP, QMS_ADC12 );

		mcuconnect	( MCU_CH0, "GROUP%d GROUP%d", VIO_APU_GP, SDO_QMS_GP );

		mcurun		( LOV_VLM1.cSeq ,MCU_NODIGITAL );

		//Optional name array, can delete once apu12 whereat works
		//namearray( "LOV_VLM1", NAMEARRAY_APU12ADC, SDO_APU_GP, 1 );

		namearray( "LOV_VLM1", NAMEARRAY_QMS_DSP, SDO_QMS_GP, 1 );

		Results(dspwhereat("LOV_VLM1", LOV_VLM1.iSegmentStartPt[0], LOV_VLM1.iSegmentStopPt[0] , 0.5 ), rsRising, NUM_SITES, 1.0, 140);
		Results(dspwhereat("LOV_VLM1", LOV_VLM1.iSegmentStartPt[1], LOV_VLM1.iSegmentStopPt[1] , 0.5 ), rsFalling, NUM_SITES, 1.0, 410);

/*		// Subject to change in debugging
		Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD1 ), rsRising , NUM_SITES, 1.0, 140);
		Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD2 ), rsFalling, NUM_SITES, 1.0, 410);
*/

		FOR_EACH_SITE (site)
		{
			start = LOV_VLM1.iSegmentStartPt[0];
			stop = LOV_VLM1.iSegmentStopPt[0];

			if ( (rsRising[site].value > start) && (rsRising[site].value < stop) )
				dRisingV [site] = LOV_VLM1.AWGLoopUp (rsRising[site].value);
			else
				dRisingV [site] = -99.0;

			start = LOV_VLM1.iSegmentStartPt[1];
			stop = LOV_VLM1.iSegmentStopPt[1];

			if ( (rsFalling[site].value > start) && (rsFalling[site].value < stop) )
				dFallingV [site] = LOV_VLM1.AWGLoopUp (rsFalling[site].value);
			else
				dFallingV [site] = -99.0;

			if ( ( dRisingV [site] != -99.0) && (dFallingV [site] != -99.0) )
				dHystV[site] = 1000.0* (dRisingV[site] - dFallingV[site]);
			else
				dHystV[site] = -99.0;
		}

		mcuconnect	( MCU_CHLOFF, "GROUP%d GROUP%d", VIO_APU_GP, SDO_QMS_GP );

		apu12set(VIO_APU_GP, APU12_FV, 5.5, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

		custMap.config6.b6.VLM = 0;
		serial.write( custMap.config6);

		tmMap.dtmux.b.tmux_sel = 0; // mon_vposio_ov 	55	analog monitor	VPOSIO undervoltage
		serial.write( tmMap.dtmux );

		serial.run();


		ds_index_temp = DSIndex;	
		FOR_EACH_SITE (site)
		{
			DSIndex = ds_index_temp;

			msLogResult(site, DSIndex++, dRisingV[site]);
			msLogResult(site, DSIndex++, dFallingV[site]);
			msLogResult(site, DSIndex++, dHystV[site]);
		};	

		if(fastBin()) return( msSiteStat( MS_ALL ) );

	}
	else
	{
		DSIndex += 12;
		SetSubTestNumber( SubTestNmbr[DSIndex] );
	}
	////////////////////////////////////////////////
	// End of Logic IO undervoltage and overvoltage
	/////////////////////////////////////////////////

	////////////////////////////////////////////////
	// VOOR undervoltage and overvoltage, VLR= 0 or 1
	// This is for 49106 only
	/////////////////////////////////////////////////

	if ( product == A491061)
	{
		// 1. UV, VLR = 0 or 1

		// VLR = 0
		custMap.config6.b6.VLR = 0;
		serial.write( custMap.config6);

		tmMap.dtmux.b.tmux_sel = MON_OOR_UV; //  mon_vposio_uv 	56	analog monitor	VPOSIO undervoltage
		serial.write( tmMap.dtmux );

		serial.run();

		apu12set(OOR_APU_GP, APU12_FVAWG, VOORUV_VLR0.dAWGArray[0], APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
		apu12awgselect(OOR_APU_GP, VOORUV_VLR0.cAwgName, 1, VOORUV_VLR0.iTotalNumPts);

/*		apu12set(SDO_APU_GP, APU12_FI, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
		apu12adcmode(SDO_APU_GP, APU12_MV, 1 );

		// Assuming 1.5V SDO threshold, assuming the waveform will be low to high, then high to low, subject to change when debugging
		apu12setwhereat(SDO_APU_GP, VOORUV_VLR0.iSegmentStartPt[0], VOORUV_VLR0.iSegmentStopPt[0], 1.5, APU12_ABOVE_THRESH, \
									VOORUV_VLR0.iSegmentStartPt[1], VOORUV_VLR0.iSegmentStopPt[1], 1.5, APU12_BELOW_THRESH  );
*/

		qmsset		( SDO_QMS_GP, QMS_10V, QMS_100KHZ );
		qmsadcmode	( SDO_QMS_GP, QMS_ADC12 );

		mcuconnect	( MCU_CH0, "GROUP%d GROUP%d", OOR_APU_GP, SDO_QMS_GP );

		mcurun		( VOORUV_VLR0.cSeq ,MCU_NODIGITAL );

		//Optional name array, can delete once apu12 whereat works
		//namearray( "ORUV0", NAMEARRAY_APU12ADC, SDO_APU_GP, 1 );

		namearray( "ORUV0", NAMEARRAY_QMS_DSP, SDO_QMS_GP, 1 );

		Results(dspwhereat("ORUV0", VOORUV_VLR0.iSegmentStartPt[0], VOORUV_VLR0.iSegmentStopPt[0] , 1.5 ), rsFalling, NUM_SITES, 1.0, 140);
		Results(dspwhereat("ORUV0", VOORUV_VLR0.iSegmentStartPt[1], VOORUV_VLR0.iSegmentStopPt[1] , 1.5 ), rsRising, NUM_SITES, 1.0, 410);

/*		// Subject to change in debugging
		Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD1 ), rsFalling , NUM_SITES, 1.0, 140);
		Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD2 ), rsRising, NUM_SITES, 1.0, 410);
*/

		FOR_EACH_SITE (site)
		{
			start = VOORUV_VLR0.iSegmentStartPt[0];
			stop = VOORUV_VLR0.iSegmentStopPt[0];

			if ( (rsFalling[site].value > start) && (rsFalling[site].value < stop) )
				dFallingV [site] = VOORUV_VLR0.AWGLoopUp (rsFalling[site].value);
			else
				dFallingV [site] = -99.0;

			start = VOORUV_VLR0.iSegmentStartPt[1];
			stop = VOORUV_VLR0.iSegmentStopPt[1];

			if ( (rsRising[site].value > start) && (rsRising[site].value < stop) )
				dRisingV [site] = VOORUV_VLR0.AWGLoopUp (rsRising[site].value);
			else
				dRisingV [site] = -99.0;

			if ( ( dRisingV [site] != -99.0) && (dFallingV [site] != -99.0) )
				dHystV[site] = 1000.0* (dRisingV[site] - dFallingV[site]);
			else
				dHystV[site] = -99.0;
		}

		mcuconnect	( MCU_CHLOFF, "GROUP%d GROUP%d", VIO_APU_GP, SDO_QMS_GP );

		ds_index_temp = DSIndex;	
		FOR_EACH_SITE (site)
		{
			DSIndex = ds_index_temp;

			msLogResult(site, DSIndex++, dRisingV[site]);
			msLogResult(site, DSIndex++, dFallingV[site]);
			msLogResult(site, DSIndex++, dHystV[site]);
		};	

		// VLR = 1
		custMap.config6.b6.VLR = 1;
		serial.write( custMap.config6);
		serial.run();

		apu12set(OOR_APU_GP, APU12_FVAWG, VOORUV_VLR1.dAWGArray[0], APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
		apu12awgselect(OOR_APU_GP, VOORUV_VLR1.cAwgName, 1, VOORUV_VLR1.iTotalNumPts);

/*		apu12set(SDO_APU_GP, APU12_FI, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
		apu12adcmode(SDO_APU_GP, APU12_MV, 1 );

		// Assuming 1.5V SDO threshold, assuming the waveform will be low to high, then high to low, subject to change when debugging
		apu12setwhereat(SDO_APU_GP, VOORUV_VLR1.iSegmentStartPt[0], VOORUV_VLR1.iSegmentStopPt[0], 1.5, APU12_ABOVE_THRESH, \
									VOORUV_VLR1.iSegmentStartPt[1], VOORUV_VLR1.iSegmentStopPt[1], 1.5, APU12_BELOW_THRESH  );
*/

		qmsset		( SDO_QMS_GP, QMS_10V, QMS_100KHZ );
		qmsadcmode	( SDO_QMS_GP, QMS_ADC12 );

		mcuconnect	( MCU_CH0, "GROUP%d GROUP%d", OOR_APU_GP, SDO_QMS_GP );

		mcurun		( VOORUV_VLR1.cSeq ,MCU_NODIGITAL );

		//Optional name array, can delete once apu12 whereat works
		//namearray( "ORUV1", NAMEARRAY_APU12ADC, SDO_APU_GP, 1 );

		namearray( "ORUV1", NAMEARRAY_QMS_DSP, SDO_QMS_GP, 1 );

		Results(dspwhereat("ORUV1", VOORUV_VLR1.iSegmentStartPt[0], VOORUV_VLR1.iSegmentStopPt[0] , 1.5 ), rsFalling, NUM_SITES, 1.0, 140);
		Results(dspwhereat("ORUV1", VOORUV_VLR1.iSegmentStartPt[1], VOORUV_VLR1.iSegmentStopPt[1] , 1.5 ), rsRising, NUM_SITES, 1.0, 410);

/*		// Subject to change in debugging
		Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD1 ), rsFalling , NUM_SITES, 1.0, 140);
		Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD2 ), rsRising, NUM_SITES, 1.0, 410);
*/
		FOR_EACH_SITE (site)
		{
			start = VOORUV_VLR1.iSegmentStartPt[0];
			stop = VOORUV_VLR1.iSegmentStopPt[0];

			if ( (rsFalling[site].value > start) && (rsFalling[site].value < stop) )
				dFallingV [site] = VOORUV_VLR1.AWGLoopUp (rsFalling[site].value);
			else
				dFallingV [site] = -99.0;

			start = VOORUV_VLR1.iSegmentStartPt[1];
			stop = VOORUV_VLR1.iSegmentStopPt[1];

			if ( (rsRising[site].value > start) && (rsRising[site].value < stop) )
				dRisingV [site] = VOORUV_VLR1.AWGLoopUp (rsRising[site].value);
			else
				dRisingV [site] = -99.0;

			if ( ( dRisingV [site] != -99.0) && (dFallingV [site] != -99.0) )
				dHystV[site] = 1000.0* (dRisingV[site] - dFallingV[site]);
			else
				dHystV[site] = -99.0;
		}

		mcuconnect	( MCU_CHLOFF, "GROUP%d GROUP%d", VIO_APU_GP, SDO_QMS_GP );

		ds_index_temp = DSIndex;	
		FOR_EACH_SITE (site)
		{
			DSIndex = ds_index_temp;

			msLogResult(site, DSIndex++, dRisingV[site]);
			msLogResult(site, DSIndex++, dFallingV[site]);
			msLogResult(site, DSIndex++, dHystV[site]);
		};	

		// 2. OV, VLR = 0 or 1

		// VLR = 0
		custMap.config6.b6.VLR = 0;
		serial.write( custMap.config6);

		tmMap.dtmux.b.tmux_sel = MON_OOR_OV; //  mon_vposio_uv 	56	analog monitor	VPOSIO undervoltage
		serial.write( tmMap.dtmux );

		serial.run();

		apu12set(OOR_APU_GP, APU12_FVAWG, VOOROV_VLR0.dAWGArray[0], APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
		apu12awgselect(OOR_APU_GP, VOOROV_VLR0.cAwgName, 1, VOOROV_VLR0.iTotalNumPts);

/*		apu12set(SDO_APU_GP, APU12_FI, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
		apu12adcmode(SDO_APU_GP, APU12_MV, 1 );

		// Assuming 1.5V SDO threshold, assuming the waveform will be low to high, then high to low, subject to change when debugging
		apu12setwhereat(SDO_APU_GP, VOOROV_VLR0.iSegmentStartPt[0], VOOROV_VLR0.iSegmentStopPt[0], 0.5, APU12_ABOVE_THRESH, \
									VOOROV_VLR0.iSegmentStartPt[1], VOOROV_VLR0.iSegmentStopPt[1], 2.5, APU12_BELOW_THRESH  );
*/

		qmsset		( SDO_QMS_GP, QMS_10V, QMS_100KHZ );
		qmsadcmode	( SDO_QMS_GP, QMS_ADC12 );

		mcuconnect	( MCU_CH0, "GROUP%d GROUP%d", OOR_APU_GP, SDO_QMS_GP );

		mcurun		( VOOROV_VLR0.cSeq ,MCU_NODIGITAL );

		//Optional name array, can delete once apu12 whereat works
		//namearray( "OROV0", NAMEARRAY_APU12ADC, SDO_APU_GP, 1 );

		namearray( "OROV0", NAMEARRAY_QMS_DSP, SDO_QMS_GP, 1 );

		Results(dspwhereat("OROV0", VOOROV_VLR0.iSegmentStartPt[0], VOOROV_VLR0.iSegmentStopPt[0] , 0.5 ), rsRising, NUM_SITES, 1.0, 140);
		Results(dspwhereat("OROV0", VOOROV_VLR0.iSegmentStartPt[1], VOOROV_VLR0.iSegmentStopPt[1] , 2.5 ), rsFalling, NUM_SITES, 1.0, 410);

/*		// Subject to change in debugging
		Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD1 ), rsRising , NUM_SITES, 1.0, 140);
		Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD2 ), rsFalling, NUM_SITES, 1.0, 410);
*/
		FOR_EACH_SITE (site)
		{
			start = VOOROV_VLR0.iSegmentStartPt[0];
			stop = VOOROV_VLR0.iSegmentStopPt[0];

			if ( (rsRising[site].value > start) && (rsRising[site].value < stop) )
				dRisingV [site] = VOOROV_VLR0.AWGLoopUp (rsRising[site].value);
			else
				dRisingV [site] = -99.0;

			start = VOOROV_VLR0.iSegmentStartPt[1];
			stop = VOOROV_VLR0.iSegmentStopPt[1];

			if ( (rsFalling[site].value > start) && (rsFalling[site].value < stop) )
				dFallingV [site] = VOOROV_VLR0.AWGLoopUp (rsFalling[site].value);
			else
				dFallingV [site] = -99.0;

			if ( ( dRisingV [site] != -99.0) && (dFallingV [site] != -99.0) )
				dHystV[site] = 1000.0* (dRisingV[site] - dFallingV[site]);
			else
				dHystV[site] = -99.0;
		}

		mcuconnect	( MCU_CHLOFF, "GROUP%d GROUP%d", OOR_APU_GP, SDO_QMS_GP );

		ds_index_temp = DSIndex;	
		FOR_EACH_SITE (site)
		{
			DSIndex = ds_index_temp;

			msLogResult(site, DSIndex++, dRisingV[site]);
			msLogResult(site, DSIndex++, dFallingV[site]);
			msLogResult(site, DSIndex++, dHystV[site]);
		};	

		// VLR = 1
		custMap.config6.b6.VLR = 1;
		serial.write( custMap.config6);
		serial.run();

		apu12set(OOR_APU_GP, APU12_FVAWG, VOOROV_VLR1.dAWGArray[0], APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
		apu12awgselect(OOR_APU_GP, VOOROV_VLR1.cAwgName, 1, VOOROV_VLR1.iTotalNumPts);

		qmsset		( SDO_QMS_GP, QMS_10V, QMS_100KHZ );
		qmsadcmode	( SDO_QMS_GP, QMS_ADC12 );

/*		apu12set(SDO_APU_GP, APU12_FI, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
		apu12adcmode(SDO_APU_GP, APU12_MV, 1 );

		// Assuming 1.5V SDO threshold, assuming the waveform will be low to high, then high to low, subject to change when debugging
		apu12setwhereat(SDO_APU_GP, VOOROV_VLR1.iSegmentStartPt[0], VOOROV_VLR1.iSegmentStopPt[0], 0.5, APU12_ABOVE_THRESH, \
									VOOROV_VLR1.iSegmentStartPt[1], VOOROV_VLR1.iSegmentStopPt[1], 5.0, APU12_BELOW_THRESH  );
*/

		mcuconnect	( MCU_CH0, "GROUP%d GROUP%d", OOR_APU_GP, SDO_QMS_GP );

		mcurun		( VOOROV_VLR1.cSeq ,MCU_NODIGITAL );

		//Optional name array, can delete once apu12 whereat works
		//namearray( "OROV0", NAMEARRAY_APU12ADC, SDO_APU_GP, 1 );

		namearray( "OROV1", NAMEARRAY_QMS_DSP, SDO_QMS_GP, 1 );

		Results(dspwhereat("OROV1", VOOROV_VLR1.iSegmentStartPt[0], VOOROV_VLR1.iSegmentStopPt[0] , 0.5 ), rsRising, NUM_SITES, 1.0, 140);
		Results(dspwhereat("OROV1", VOOROV_VLR1.iSegmentStartPt[1], VOOROV_VLR1.iSegmentStopPt[1] , 5.0 ), rsFalling, NUM_SITES, 1.0, 410);

/*		// Subject to change in debugging
		Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD1 ), rsRising , NUM_SITES, 1.0, 140);
		Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD2 ), rsFalling, NUM_SITES, 1.0, 410);
*/

		FOR_EACH_SITE (site)
		{
			start = VOOROV_VLR1.iSegmentStartPt[0];
			stop = VOOROV_VLR1.iSegmentStopPt[0];

			if ( (rsRising[site].value > start) && (rsRising[site].value < stop) )
				dRisingV [site] = VOOROV_VLR1.AWGLoopUp (rsRising[site].value);
			else
				dRisingV [site] = -99.0;

			start = VOOROV_VLR1.iSegmentStartPt[1];
			stop = VOOROV_VLR1.iSegmentStopPt[1];

			if ( (rsFalling[site].value > start) && (rsFalling[site].value < stop) )
				dFallingV [site] = VOOROV_VLR1.AWGLoopUp (rsFalling[site].value);
			else
				dFallingV [site] = -99.0;

			if ( ( dRisingV [site] != -99.0) && (dFallingV [site] != -99.0) )
				dHystV[site] = 1000.0* (dRisingV[site] - dFallingV[site]);
			else
				dHystV[site] = -99.0;
		}

		mcuconnect	( MCU_CHLOFF, "GROUP%d GROUP%d", OOR_APU_GP, SDO_QMS_GP );

		apu12set(OOR_APU_GP, APU12_FV, 3.3, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

		custMap.config6.b6.VLR = 0;
		serial.write( custMap.config6);
		serial.run();


		ds_index_temp = DSIndex;	
		FOR_EACH_SITE (site)
		{
			DSIndex = ds_index_temp;

			msLogResult(site, DSIndex++, dRisingV[site]);
			msLogResult(site, DSIndex++, dFallingV[site]);
			msLogResult(site, DSIndex++, dHystV[site]);
		};	
		if(fastBin()) return( msSiteStat( MS_ALL ) );

	}
	else
	{
		DSIndex += 12;
		SetSubTestNumber( SubTestNmbr[DSIndex] );
	}
	////////////////////////////////////////////////////////
	// End of VOOR undervoltage and overvoltage, VLR= 0 or 1
	////////////////////////////////////////////////////////

	// Remove QMS from SDO
	qmsset		( SDO_QMS_GP, QMS_OFF, QMS_100KHZ );
	qmsadcmode	( SDO_QMS_GP, QMS_ADC_OFF );

	cbitopen( C48_SDODISC_OR_QMS_GP, C34_QMSDISC_OR_SDO_GP, C17_SDOTOQMS_OR_BUFFER_GP );
	cbitclose( C14_APUTOEPAD_OR_SDO_GP );
	lwait (3 MS);

	///////////////////////////////////
	// Booststrap UV
	///////////////////////////////////

	// VCP freerun, and set CPM=3 (off) to reduce noise on the boot pins

	// Making connections, will need floating SPUs
	
	// to make sure SPUs are off
	sp100set(CA_SPU_GP, SP_OFF, 0.0, SP_30V, SP_100MA );
	sp100set(CB_SPU_GP, SP_OFF, 0.0, SP_30V, SP_100MA );
	sp100set(CC_SPU_GP, SP_OFF, 0.0, SP_30V, SP_100MA );

	// Taking SPULs off GND
	gprclosek(GPK23_SPUBL_GND_SPUBDIF_GP, GPK25_SPUCL_GND_SPUCLDIF_GP, GPK26_SPUDL_GND_SPUDLDIF_GP);

	// Connecting SPUL to Sx pins, SPUH to Cx pins
	cbitclose(C25_SPUDISC_OR_VBRG_SX_GP, C26_SPUTOVBRG_OR_SX_GP, C27_SPUDISC_OR_CX_SX_GP);
	lwait (3 MS);

	Disable_QnA_WD();

	custMap.Mask0.frame.fields.content = 0xFFF;	//mask all faults
	custMap.Mask1.frame.fields.content = 0xFFF; //mask all faults
	custMap.Mask2.frame.fields.content = 0xFFF; //mask all faults
	custMap.SOFault0.frame.fields.content = 0;	//do not stop on fault
	custMap.SOFault1.frame.fields.content = 0;	//do not stop on fault
	serial.write( custMap.Mask0 );
	serial.write( custMap.Mask1 );
	serial.write( custMap.Mask2 );
	serial.write( custMap.SOFault0 );
	serial.write( custMap.SOFault1 );

	// Send in TM
	tmMap.ext_test1.b.tm_dis_bc = 1;
	serial.write (tmMap.ext_test1);

	tmMap.b_chp.b.tm_chp_cs = 1;		//put VCP into static mode
	tmMap.b_chp.b.tm_chp_ps = 1;		//put VCP into static mode
	serial.write( tmMap.b_chp );

	custMap.config5.bcom.CPM = 3;
	serial.write( custMap.config5);

	tmMap.dtmux.b.tmux_sel = MON_BOOTA_UV; // mon_boota_uv 	65	analog monitor	BOOT CAP A undervoltage
	serial.write( tmMap.dtmux );

	serial.run();



	lwait (1 MS);

	ACCUMULATOR_STR	asIBOOTatUV	[NUM_SITES];

	// CA -SA
	sp100set(CA_SPU_GP, SP_FVAWG, BooststrapUV.dAWGArray[0], SP_30V, SP_100MA);
	sp100awgselect(CA_SPU_GP, BooststrapUV.cAwgName, 1, 1, BooststrapUV.iTotalNumPts, 0 );
	sp100adcmode(CA_SPU_GP, SP_MV_OFF, SP_MI_1X, 1 );
	dspmode( CA_SPU_GP, DSP_SP100, SP100_ION );

	apu12set(SDO_APU_GP, APU12_FI, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	apu12adcmode(SDO_APU_GP, APU12_MV, 1 );

	//////////////////////////////////////
	//	                           H H H
	//	                           A B C
	//	                           |L|L|L
	//							   |A|B|C
	dpinforce("GATE_CONTROL_ALL", "100000", DIG_HI, DIG_LO, MS_ALL );
	lwait( 2 MS );

	// Assuming 1.5V SDO threshold, assuming the waveform will be low to high, then high to low, subject to change when debugging
	apu12setwhereat(SDO_APU_GP, BooststrapUV.iSegmentStartPt[0], BooststrapUV.iSegmentStopPt[0], 0.5, APU12_ABOVE_THRESH, \
								BooststrapUV.iSegmentStartPt[1], BooststrapUV.iSegmentStopPt[1], 2.5, APU12_BELOW_THRESH  );

	mcuconnect	( MCU_CH0, "GROUP%d GROUP%d", CA_SPU_GP, SDO_APU_GP );

	namearray( "VBTUVA", NAMEARRAY_SP100_AWG, CA_SPU_GP, 1 );

	mcurun		( BooststrapUV.cSeq ,MCU_NODIGITAL );

	//Optional name array, can delete once apu12 whereat works
	//namearray( "BTUVA", NAMEARRAY_APU12ADC, SDO_APU_GP, 1 );

	//namearray( "IBTUVA", NAMEARRAY_SP100_IADC, CA_SPU_GP, 1 );
	namearray( "IBTUVA", NAMEARRAY_SP100_IADC_DSP, CA_SPU_GP, 1 );

	//////////////////////////////////////
	//	                           H H H
	//	                           A B C
	//	                           |L|L|L
	//							   |A|B|C
	dpinforce("GATE_CONTROL_ALL", "000000", DIG_HI, DIG_LO, MS_ALL );
	lwait( 2 MS );

	// Subject to change in debugging
	Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD1 ), rsFalling , NUM_SITES, 1.0, 140);
	Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD2 ), rsRising, NUM_SITES, 1.0, 410);

	FOR_EACH_SITE (site)
	{
		start = BooststrapUV.iSegmentStartPt[0];
		stop = BooststrapUV.iSegmentStopPt[0];

		if ( (rsFalling[site].value > start) && (rsFalling[site].value < stop) )
		{
			dFallingV [site] = BooststrapUV.AWGLoopUp (rsFalling[site].value-1);

			asIBOOTatUV[site].start = (int) rsFalling[site].value;
			asIBOOTatUV[site].stop	= asIBOOTatUV[site].start +1;
		}
		else
		{
			dFallingV [site] = -99.0;

			asIBOOTatUV[site].start = 1;
			asIBOOTatUV[site].stop	= asIBOOTatUV[site].start +1;
		}

		start = BooststrapUV.iSegmentStartPt[1];
		stop = BooststrapUV.iSegmentStopPt[1];

		if ( (rsRising[site].value > start) && (rsRising[site].value < stop) )
			dRisingV [site] = BooststrapUV.AWGLoopUp (rsRising[site].value);
		else
			dRisingV [site] = -99.0;

		if ( ( dFallingV [site] != -99.0) && (dFallingV [site] != -99.0) )
			dHystV[site] = 1000.0* (dRisingV[site] - dFallingV[site]);
		else
			dHystV[site] = -99.0;
	}


	// Get the current at the UV trip point
	groupsetaccumulator(asIBOOTatUV, NUM_SITES);
	// Subject to change in debugging
	Results(dspaverage("IBTUVA", USE_ACCUM, USE_ACCUM), rsFalling , NUM_SITES, 1.0, 140);


	mcuconnect	( MCU_CHLOFF, "GROUP%d GROUP%d", CA_SPU_GP, SDO_APU_GP );

	sp100set(CA_SPU_GP, SP_OFF, 0.0, SP_30V, SP_100MA );
	sp100adcmode(CA_SPU_GP, SP_MV_OFF, SP_MI_OFF, 1 );
	dspmode( CA_SPU_GP, DSP_SP100, SP100_OFF );

	ds_index_temp = DSIndex;	
	FOR_EACH_SITE (site)
	{
		DSIndex = ds_index_temp;

		msLogResult(site, DSIndex++, dFallingV[site]);
		msLogResult(site, DSIndex++, dRisingV[site]);
		msLogResult(site, DSIndex++, dHystV[site]);

		msLogResult(site, DSIndex++, fabs(rsFalling[site].value) );
		msLogResult(site, DSIndex++, fabs(dFallingV[site]/rsFalling[site].value) );
	};	

	//CB - SB
	tmMap.dtmux.b.tmux_sel = MON_BOOTB_UV; // mon_bootb_uv 	66	analog monitor	BOOT CAP B undervoltage
	serial.write( tmMap.dtmux );

	serial.run();

	lwait (1 MS);

	sp100set(CB_SPU_GP, SP_FVAWG, BooststrapUV.dAWGArray[0], SP_30V, SP_100MA);
	sp100awgselect(CB_SPU_GP, BooststrapUV.cAwgName, 1, 1, BooststrapUV.iTotalNumPts, 0 );
	sp100adcmode(CB_SPU_GP, SP_MV_OFF, SP_MI_1X, 1 );
	dspmode( CB_SPU_GP, DSP_SP100, SP100_ION );

	apu12set(SDO_APU_GP, APU12_FI, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	apu12adcmode(SDO_APU_GP, APU12_MV, 1 );
	
	//////////////////////////////////////
	//	                           H H H
	//	                           A B C
	//	                           |L|L|L
	//							   |A|B|C
	dpinforce("GATE_CONTROL_ALL", "001000", DIG_HI, DIG_LO, MS_ALL );
	lwait( 2 MS );
	
	// Assuming 1.5V SDO threshold, assuming the waveform will be low to high, then high to low, subject to change when debugging
	apu12setwhereat(SDO_APU_GP, BooststrapUV.iSegmentStartPt[0], BooststrapUV.iSegmentStopPt[0], 1.5, APU12_ABOVE_THRESH, \
								BooststrapUV.iSegmentStartPt[1], BooststrapUV.iSegmentStopPt[1], 1.5, APU12_BELOW_THRESH  );

	mcuconnect	( MCU_CH0, "GROUP%d GROUP%d", CB_SPU_GP, SDO_APU_GP );

	mcurun		( BooststrapUV.cSeq ,MCU_NODIGITAL );

	//Optional name array, can delete once apu12 whereat works
	//namearray( "BTUVB", NAMEARRAY_APU12ADC, SDO_APU_GP, 1 );
	namearray( "IBTUVB", NAMEARRAY_SP100_IADC_DSP, CB_SPU_GP, 1 );

	//////////////////////////////////////
	//	                           H H H
	//	                           A B C
	//	                           |L|L|L
	//							   |A|B|C
	dpinforce("GATE_CONTROL_ALL", "000000", DIG_HI, DIG_LO, MS_ALL );
	lwait( 2 MS );

	// Subject to change in debugging
	Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD1 ), rsFalling , NUM_SITES, 1.0, 140);
	Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD2 ), rsRising, NUM_SITES, 1.0, 410);

	FOR_EACH_SITE (site)
	{
		start = BooststrapUV.iSegmentStartPt[0];
		stop = BooststrapUV.iSegmentStopPt[0];

		if ( (rsFalling[site].value > start) && (rsFalling[site].value < stop) )
		{
			dFallingV [site] = BooststrapUV.AWGLoopUp (rsFalling[site].value);

			asIBOOTatUV[site].start = (int) rsFalling[site].value;
			asIBOOTatUV[site].stop	= asIBOOTatUV[site].start +1;
		}
		else
		{
			dFallingV [site] = -99.0;

			asIBOOTatUV[site].start = 1;
			asIBOOTatUV[site].stop	= asIBOOTatUV[site].start +1;
		}


		start = BooststrapUV.iSegmentStartPt[1];
		stop = BooststrapUV.iSegmentStopPt[1];

		if ( (rsRising[site].value > start) && (rsRising[site].value < stop) )
			dRisingV [site] = BooststrapUV.AWGLoopUp (rsRising[site].value);
		else
			dRisingV [site] = -99.0;

		if ( ( dFallingV [site] != -99.0) && (dFallingV [site] != -99.0) )
			dHystV[site] = 1000.0* (dRisingV[site] - dFallingV[site]);
		else
			dHystV[site] = -99.0;
	}

	// Get the current at the UV trip point
	groupsetaccumulator(asIBOOTatUV, NUM_SITES);
	// Subject to change in debugging
	Results(dspaverage("IBTUVB", USE_ACCUM, USE_ACCUM), rsFalling , NUM_SITES, 1.0, 140);

	mcuconnect	( MCU_CHLOFF, "GROUP%d GROUP%d", CB_SPU_GP, SDO_APU_GP );

	sp100set(CB_SPU_GP, SP_OFF, 0.0, SP_30V, SP_100MA );
	sp100adcmode(CB_SPU_GP, SP_MV_OFF, SP_MI_OFF, 1 );
	dspmode( CB_SPU_GP, DSP_SP100, SP100_OFF );

	ds_index_temp = DSIndex;	
	FOR_EACH_SITE (site)
	{
		DSIndex = ds_index_temp;

		msLogResult(site, DSIndex++, dFallingV[site]);
		msLogResult(site, DSIndex++, dRisingV[site]);
		msLogResult(site, DSIndex++, dHystV[site]);

		msLogResult(site, DSIndex++, fabs(rsFalling[site].value) ); 
		msLogResult(site, DSIndex++, fabs(dFallingV[site]/rsFalling[site].value) );
	};	

	//CC - SC
	tmMap.dtmux.b.tmux_sel = MON_BOOTC_UV; // mon_bootc_uv 	67	analog monitor	BOOT CAP C undervoltage
	serial.write( tmMap.dtmux );

	serial.run();

	lwait (1 MS);

	sp100set(CC_SPU_GP, SP_FVAWG, BooststrapUV.dAWGArray[0], SP_30V, SP_100MA);
	sp100awgselect(CC_SPU_GP, BooststrapUV.cAwgName, 1, 1, BooststrapUV.iTotalNumPts, 0 );
	sp100adcmode(CC_SPU_GP, SP_MV_OFF, SP_MI_1X, 1 );
	dspmode( CC_SPU_GP, DSP_SP100, SP100_ION );
	
	//////////////////////////////////////
	//	                           H H H
	//	                           A B C
	//	                           |L|L|L
	//							   |A|B|C
	dpinforce("GATE_CONTROL_ALL", "000010", DIG_HI, DIG_LO, MS_ALL );
	lwait( 2 MS );
	
	apu12set(SDO_APU_GP, APU12_FI, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	apu12adcmode(SDO_APU_GP, APU12_MV, 1 );

	// Assuming 1.5V SDO threshold, assuming the waveform will be low to high, then high to low, subject to change when debugging
	apu12setwhereat(SDO_APU_GP, BooststrapUV.iSegmentStartPt[0], BooststrapUV.iSegmentStopPt[0], 1.5, APU12_ABOVE_THRESH, \
								BooststrapUV.iSegmentStartPt[1], BooststrapUV.iSegmentStopPt[1], 1.5, APU12_BELOW_THRESH  );

	mcuconnect	( MCU_CH0, "GROUP%d GROUP%d", CC_SPU_GP, SDO_APU_GP );

	mcurun		( BooststrapUV.cSeq ,MCU_NODIGITAL );

	//Optional name array, can delete once apu12 whereat works
	//namearray( "BTUVC", NAMEARRAY_APU12ADC, SDO_APU_GP, 1 );
	namearray( "IBTUVC", NAMEARRAY_SP100_IADC_DSP, CC_SPU_GP, 1 );
	
	//////////////////////////////////////
	//	                           H H H
	//	                           A B C
	//	                           |L|L|L
	//							   |A|B|C
	dpinforce("GATE_CONTROL_ALL", "000000", DIG_HI, DIG_LO, MS_ALL );
	lwait( 2 MS );
	
	// Subject to change in debugging
	Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD1 ), rsFalling , NUM_SITES, 1.0, 140);
	Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD2 ), rsRising, NUM_SITES, 1.0, 410);

	FOR_EACH_SITE (site)
	{
		start = BooststrapUV.iSegmentStartPt[0];
		stop = BooststrapUV.iSegmentStopPt[0];

		if ( (rsFalling[site].value > start) && (rsFalling[site].value < stop) )
			dFallingV [site] = BooststrapUV.AWGLoopUp (rsFalling[site].value);
		else
		{
			dFallingV [site] = -99.0;

			asIBOOTatUV[site].start = 1;
			asIBOOTatUV[site].stop	= asIBOOTatUV[site].start +1;
		}


		start = BooststrapUV.iSegmentStartPt[1];
		stop = BooststrapUV.iSegmentStopPt[1];

		if ( (rsRising[site].value > start) && (rsRising[site].value < stop) )
		{
			dRisingV [site] = BooststrapUV.AWGLoopUp (rsRising[site].value);
		}
		else
			dRisingV [site] = -99.0;

		if ( ( dFallingV [site] != -99.0) && (dFallingV [site] != -99.0) )
			dHystV[site] = 1000.0* (dRisingV[site] - dFallingV[site]);
		else
			dHystV[site] = -99.0;
	}

	// Get the current at the UV trip point
	groupsetaccumulator(asIBOOTatUV, NUM_SITES);
	// Subject to change in debugging
	Results(dspaverage("IBTUVB", USE_ACCUM, USE_ACCUM), rsFalling , NUM_SITES, 1.0, 140);

	mcuconnect	( MCU_CHLOFF, "GROUP%d GROUP%d", CC_SPU_GP, SDO_APU_GP );

	sp100set(CC_SPU_GP, SP_OFF, 0.0, SP_30V, SP_100MA );
	sp100adcmode(CC_SPU_GP, SP_MV_OFF, SP_MI_OFF, 1 );
	dspmode( CC_SPU_GP, DSP_SP100, SP100_OFF );


	ds_index_temp = DSIndex;	
	FOR_EACH_SITE (site)
	{
		DSIndex = ds_index_temp;

		msLogResult(site, DSIndex++, dFallingV[site]);
		msLogResult(site, DSIndex++, dRisingV[site]);
		msLogResult(site, DSIndex++, dHystV[site]);

		msLogResult(site, DSIndex++, fabs(rsFalling[site].value) );
		msLogResult(site, DSIndex++, fabs(dFallingV[site]/rsFalling[site].value) );
	};	


	// disconnect resources
	cbitopen(C25_SPUDISC_OR_VBRG_SX_GP, C26_SPUTOVBRG_OR_SX_GP, C27_SPUDISC_OR_CX_SX_GP);
	gpropenk(GPK23_SPUBL_GND_SPUBDIF_GP, GPK25_SPUCL_GND_SPUCLDIF_GP, GPK26_SPUDL_GND_SPUDLDIF_GP);
	lwait (3 MS);

	if(fastBin()) return( msSiteStat( MS_ALL ) );

	///////////////////////////////////
	// End of Booststrap UV
	///////////////////////////////////

	///////////////////////////
	// VCP UV
	///////////////////////////

	sp100set(VCP_SPU_GP, SP_OFF, 0.0, SP_30V, SP_100MA );

	// taking SPUAL off ground
	gprclosek(GPK_SPUATOGNDORDIFF_GP);

	// SPUAL on VBB
	maton( SPUA_L_MATIN_GP, VBB_MTX_MAT_GP, FALSE );

	// SPUAH on VCP
	maton( SPUA_H_MATIN_GP, VCP_MTX_MAT_GP, FALSE );
	lwait (3 MS);

	tmMap.dtmux.b.tmux_sel = MON_VCP_UV; // mon_vcp_uv 	52	analog monitor	VCP undervoltage
	serial.write( tmMap.dtmux );

	serial.run();

	sp100set(VCP_SPU_GP, SP_FVAWG, VCPUV.dAWGArray[0], SP_30V, SP_100MA);
	sp100awgselect(VCP_SPU_GP, VCPUV.cAwgName, 1, 1, VCPUV.iTotalNumPts, 0 );

	apu12set(SDO_APU_GP, APU12_FI, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	apu12adcmode(SDO_APU_GP, APU12_MV, 1 );

	// Assuming 1.5V SDO threshold, assuming the waveform will be low to high, then high to low, subject to change when debugging
	apu12setwhereat(SDO_APU_GP, VCPUV.iSegmentStartPt[0], VCPUV.iSegmentStopPt[0], 1.5, APU12_ABOVE_THRESH, \
								VCPUV.iSegmentStartPt[1], VCPUV.iSegmentStopPt[1], 1.5, APU12_BELOW_THRESH  );

	mcuconnect	( MCU_CH0, "GROUP%d GROUP%d", VCP_SPU_GP, SDO_APU_GP );

	mcurun		( VCPUV.cSeq ,MCU_NODIGITAL );

	//Optional name array, can delete once apu12 whereat works
	namearray( "VCPUV", NAMEARRAY_APU12ADC, SDO_APU_GP, 1 );

	// Subject to change in debugging
	Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD1 ), rsFalling , NUM_SITES, 1.0, 140);
	Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD2 ), rsRising, NUM_SITES, 1.0, 410);

	FOR_EACH_SITE (site)
	{
		start = VCPUV.iSegmentStartPt[0];
		stop = VCPUV.iSegmentStopPt[0];

		if ( (rsFalling[site].value > start) && (rsFalling[site].value < stop) )
			dFallingV [site] = VCPUV.AWGLoopUp (rsFalling[site].value);
		else
			dFallingV [site] = -99.0;

		start = VCPUV.iSegmentStartPt[1];
		stop = VCPUV.iSegmentStopPt[1];

		if ( (rsRising[site].value > start) && (rsRising[site].value < stop) )
			dRisingV [site] = VCPUV.AWGLoopUp (rsRising[site].value);
		else
			dRisingV [site] = -99.0;

		if ( ( dFallingV [site] != -99.0) && (dRisingV [site] != -99.0) )
			dHystV[site] = 1000.0* (dRisingV[site] - dFallingV[site]);
		else
			dHystV[site] = -99.0;
	}

	mcuconnect	( MCU_CHLOFF, "GROUP%d GROUP%d", VCP_SPU_GP, SDO_APU_GP );

	ds_index_temp = DSIndex;	
	FOR_EACH_SITE (site)
	{
		DSIndex = ds_index_temp;

		msLogResult(site, DSIndex++, dFallingV[site]);
		msLogResult(site, DSIndex++, dRisingV[site]);
		msLogResult(site, DSIndex++, dHystV[site]);
	};	


	// Clean up
	
	sp100set(VCP_SPU_GP, SP_OFF, 0.0, SP_30V, SP_100MA );

	matoff( SPUA_L_MATIN_GP, VBB_MTX_MAT_GP, FALSE );
	matoff( SPUA_H_MATIN_GP, VCP_MTX_MAT_GP, FALSE );
	gpropenk(GPK_SPUATOGNDORDIFF_GP);
	lwait (3 MS);

	if(fastBin()) return( msSiteStat( MS_ALL ) );

	///////////////////////////
	// End of VCP UV
	///////////////////////////

	if( location == PACKAGETEST )
	{
		//////////////////////////////////////////////
		// Gate drive undervoltage warning, HS and LS
		// Gate drive overvoltage warning, HS and LS
		//////////////////////////////////////////////
		
		// Getting MPU across GHA - SA
		if( product == A491061 )
			dpinforce( "Enable", "1", DIG_HI, DIG_LO, MS_ALL );
		else
		{
			apu12set( RESETN_APU_GP, APU12_FV, DIG_HI, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
			apu12set( POK_APU_GP, APU12_FV, DIG_HI, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
			dpinforce( "Enable", "1", DIG_HI, DIG_LO, MS_ALL );
		}
		
		Disable_QnA_WD();

		tmMap.ext_test1.b.tm_dis_bc = 0;
		serial.write (tmMap.ext_test1);

		tmMap.b_chp.b.tm_chp_cs = 0;		//clear VCP static mode
		tmMap.b_chp.b.tm_chp_ps = 0;		//clear VCP static mode
		serial.write( tmMap.b_chp );

		custMap.config5.bcom.CPM = 2;
		serial.write( custMap.config5);

		serial.run();

		custMap.Mask0.frame.fields.content = 0xFFF;	//mask all faults
		custMap.Mask1.frame.fields.content = 0xFFF; //mask all faults
		custMap.Mask2.frame.fields.content = 0xFFF; //mask all faults
		custMap.SOFault0.frame.fields.content = 0;	//do not stop on fault
		custMap.SOFault1.frame.fields.content = 0;	//do not stop on fault

		custMap.config7.bcom.THR	= 0;	// Set high-side off-to-on transition time to 60 ns
		custMap.config7.bcom.THF	= 0;	// Set high-side on-to-off transition time to 60 ns
		custMap.config8.bcom.IHR1	= 1;	// Set high-side off-to-on transition slew current to -16 mA
		custMap.config8.bcom.IHF1	= 1;	// Set high-side on-to-off transition slew current to 16 mA
		custMap.config9.bcom.IHR2	= 1;	// Set high-side off-to-on Miller region slew current to -16 mA
		custMap.config9.bcom.IHF2	= 1;	// Set high-side on-to-off Miller region slew current to 16 mA
		custMap.config10.bcom.TLR	= 0;	// Set low-side off-to-on transition time to 60 ns
		custMap.config10.bcom.TLF	= 0;	// Set low-side on-to-off transition time to 60 ns
		custMap.config11.bcom.ILR1	= 1;	// Set low-side off-to-on transition slew current to -16 mA
		custMap.config11.bcom.ILF1	= 1;	// Set low-side on-to-off transition slew current to 16 mA
		custMap.config12.bcom.ILR2	= 1;	// Set low-side off-to-on Miller region slew current to -16 mA
		custMap.config12.bcom.ILF2	= 1;	// Set low-side on-to-off Miller region slew current to 16 mA

		serial.write( custMap.Mask0 );
		serial.write( custMap.Mask1 );
		serial.write( custMap.Mask2 );
		serial.write( custMap.SOFault0 );
		serial.write( custMap.SOFault1 );
		serial.write( custMap.config7 );
		serial.write( custMap.config8 );
		serial.write( custMap.config9 );
		serial.write( custMap.config10 );
		serial.write( custMap.config11 );
		serial.write( custMap.config12 );
		// Clear the registers so DIAG can go high
		serial.read( custMap.Diag0 );
		serial.read( custMap.Diag1 );
		serial.read( custMap.Diag2 );
		serial.read( custMap.Status );

		serial.run();
		lwait (1 MS);

		// Raise Sx and LSSx to VREG/2 in order to prevent gate transistors from turning on fully.

		cbitopen( C57_GNDDISC_OR_SX_GP, C59_GNDDISC_OR_LSSX_GP );	// Disconnect Sx and LSSx pins from ground
		cbitclose( C24_APUDISC_OR_SX_GP, C40_APUTOCSXM_OR_CP3_SB_CP5_GP, C41_APUTOCSXO_OR_CP2_CP6_SC_GP );	// Connect APUs to the Sx and LSSx pins.

		lwait (T_MIXED_BOTH);

		apu12set( SXPINS_GP, APU12_FV, lowSideVoltage, APU12_10V, APU12_200MA, APU12_PIN_TO_VI );
		apu12set( LSSXPINS_GP, APU12_FV, lowSideVoltage, APU12_10V, APU12_200MA, APU12_PIN_TO_VI );
		
		//////////////////////////////////////
		//	                           H H H
		//	                           A B C
		//	                           |L|L|L
		//							   |A|B|C
		dpinforce("GATE_CONTROL_ALL", "101010", DIG_HI, DIG_LO, MS_ALL );
		//////////////////////////////////////
		//	                           H H H
		//	                           A B C
		//	                           |L|L|L
		//							   |A|B|C
		dpinforce("GATE_CONTROL_ALL", "000000", DIG_HI, DIG_LO, MS_ALL );
		//////////////////////////////////////
		//	                           H H H
		//	                           A B C
		//	                           |L|L|L
		//							   |A|B|C
		dpinforce("GATE_CONTROL_ALL", "010101", DIG_HI, DIG_LO, MS_ALL );
		//////////////////////////////////////
		//	                           H H H
		//	                           A B C
		//	                           |L|L|L
		//							   |A|B|C
		dpinforce("GATE_CONTROL_ALL", "000000", DIG_HI, DIG_LO, MS_ALL );

		//////////////////////////////////////
		//	                           H H H
		//	                           A B C
		//	                           |L|L|L
		//							   |A|B|C
		dpinforce("GATE_CONTROL_ALL", "100000", DIG_HI, DIG_LO, MS_ALL );
		// HCMxA to SA
		//cbitclose(C23_HCMTOCX_OR_SX_GP);
		
		// MPUL off GND, then go to HCM13IN/1IN/5IN/9IN
		gprclosem(GPM31_MPU88AL_PGND_MPU88ALDIF_GP, GPM32_MPU89BL_PGND_MPU89BLDIF_GP, GPM7_HCM12_HCM13_MPU88H_OR_MPU88L_GP, GPM15_HCM0_HCM1_MPU89H_OR_MPU89L_GP);
		lwait( 3 MS );	// Spike Analysis 28May2020 - SA pin neg - J. Butland

		hcmuxon( MPUH_0_HCM_GP, HCMxA_Relay, HCMUX_RESET_OFF, HCMUX_WAIT_OFF );	// MPUH to GHA
		hcmuxon( MPUX_1_HCM_GP, HCMxA_Relay, HCMUX_RESET_OFF, HCMUX_WAIT_OFF );	// MPUL to SA
		lwait( 5 MS );	

		//////////////////////
		// HS, side A, UV

		// Send in TM code
		tmMap.dtmux.b.tmux_sel = MON_GHA_VGS_UV; // mon_gha_vgs_uv 	71	analog monitor	High Side A vgs undervoltage
		serial.write( tmMap.dtmux );

		serial.run();

		lwait (1 MS);

		if ( onlyFallingVGSUV )
		{
			mpuset(MPU_MPU_GP, MPU_FVAWG_LO_CHAN, MPU_40V_4A, GateVgsUVFalling.dAWGArray[0], 1.0, -1.0 );
			mpuawgselect(MPU_MPU_GP, GateVgsUVFalling.cAwgName, 1, GateVgsUVFalling.iTotalNumPts, 0);
		}
		else
		{
			mpuset(MPU_MPU_GP, MPU_FVAWG_LO_CHAN, MPU_40V_4A, GateVgsUV.dAWGArray[0], 1.0, -1.0 );
			mpuawgselect(MPU_MPU_GP, GateVgsUV.cAwgName, 1, GateVgsUV.iTotalNumPts, 0);
		}
		mpuadcmode(MPU_MPU_GP, MPU_MI, 1 );

		apu12set(SDO_APU_GP, APU12_FI, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
		apu12adcmode(SDO_APU_GP, APU12_MV, 1 );

		// Assuming 1.5V SDO threshold, assuming the waveform will be low to high, then high to low, subject to change when debugging
		if ( onlyFallingVGSUV )
			apu12setwhereat(SDO_APU_GP, GateVgsUVFalling.iSegmentStartPt[0], GateVgsUVFalling.iSegmentStopPt[0], 1.5, APU12_BELOW_THRESH, \
				-1, -1, 1.5, APU12_BELOW_THRESH  );
		else
			apu12setwhereat(SDO_APU_GP, GateVgsUV.iSegmentStartPt[0], GateVgsUV.iSegmentStopPt[0], 1.5, APU12_ABOVE_THRESH, \
				GateVgsUV.iSegmentStartPt[1], GateVgsUV.iSegmentStopPt[1], 1.5, APU12_BELOW_THRESH  );

		mcuconnect	( MCU_CH0, "GROUP%d GROUP%d", MPU_MPU_GP, SDO_APU_GP );

		mcurun		( onlyFallingVGSUV ? GateVgsUVFalling.cSeq : GateVgsUV.cSeq ,MCU_NODIGITAL );


		//Optional name array, can delete once apu12 whereat works
		//namearray( "GVgsUVHA", NAMEARRAY_APU12ADC, SDO_APU_GP, 1 );

		blockread(MPU_MPU_GP, onlyFallingVGSUV ? GateVgsUVFalling.iTotalNumPts : GateVgsUV.iTotalNumPts);
		namearray( "IVgsUVHA", NAMEARRAY_MPUADC, MPU_MPU_GP, 1 );

		mpuset(MPU_MPU_GP, MPU_FVAWG_LO_CHAN, MPU_40V_4A, 0.0, 0.15, -0.01 );
		mpuadcmode(MPU_MPU_GP, MPU_OFF, 1 );

		// Subject to change in debugging
		if ( onlyFallingVGSUV )
			Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD1 ), rsRising, NUM_SITES, 1.0, 410);
		else
		{
			Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD1 ), rsFalling , NUM_SITES, 1.0, 140);
			Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD2 ), rsRising, NUM_SITES, 1.0, 410);
		}

		FOR_EACH_SITE (site)
		{

			if ( !onlyFallingVGSUV )
			{
				start = GateVgsUV.iSegmentStartPt[0];
				stop = GateVgsUV.iSegmentStopPt[0];

				if ( (rsFalling[site].value > start) && (rsFalling[site].value < stop) )
					dFallingV [site] = GateVgsUV.AWGLoopUp (rsFalling[site].value);
				else
					dFallingV [site] = -99.0;

				start = GateVgsUV.iSegmentStartPt[1];
				stop = GateVgsUV.iSegmentStopPt[1];
			}
			else
			{
				start = GateVgsUVFalling.iSegmentStartPt[0];
				stop = GateVgsUVFalling.iSegmentStopPt[0];
			}

			if ( (rsRising[site].value > start) && (rsRising[site].value < stop) )
				dRisingV [site] = onlyFallingVGSUV ? GateVgsUVFalling.AWGLoopUp (rsRising[site].value) : GateVgsUV.AWGLoopUp (rsRising[site].value);
			else
				dRisingV [site] = -99.0;

			if ( !onlyFallingVGSUV )
			{
				if ( ( dFallingV [site] != -99.0) && (dRisingV [site] != -99.0) )
					dHystV[site] = 1000.0* (dRisingV[site] - dFallingV[site]);
				else
					dHystV[site] = -99.0;
			}
		}

		mcuconnect	( MCU_CHLOFF, "GROUP%d GROUP%d", MPU_MPU_GP, SDO_APU_GP );

		if ( !onlyFallingVGSUV )
		{
			ds_index_temp = DSIndex;	
			FOR_EACH_SITE (site)
			{
				DSIndex = ds_index_temp;

				msLogResult(site, DSIndex++, dFallingV[site]);
				msLogResult(site, DSIndex++, dRisingV[site]);
				msLogResult(site, DSIndex++, dHystV[site]);
			};	
		}
		else
		{
			DSIndex++;
			FOR_EACH_SITE (site)
				msLogResult(site, DSIndex, dRisingV[site]);
			DSIndex += 2;
		}
			
		if(fastBin()) return( msSiteStat( MS_ALL ) );

		// MPU FI to prevent high switching
		mpuset(MPU_MPU_GP, MPU_FI_LO_CHAN, MPU_40V_4A, 0.0, 1, -1 );

		//////////////////////
		// HS, side A, OV

		if (true)
		{
			//////////////////////////////////////
			//	                           H H H
			//	                           A B C
			//	                           |L|L|L
			//							   |A|B|C
			dpinforce("GATE_CONTROL_ALL", "000000", DIG_HI, DIG_LO, MS_ALL );

			cbitclose( C57_GNDDISC_OR_SX_GP, C59_GNDDISC_OR_LSSX_GP, C23_HCMTOCX_OR_SX_GP );	// Disconnect Sx and LSSx pins from ground

			lwait (T_MIXED_BOTH);

			apu12set( SXPINS_GP, APU12_FV, 0.0, APU12_10V, APU12_200MA, APU12_PIN_TO_VI );
			apu12set( LSSXPINS_GP, APU12_FV, 0.0, APU12_10V, APU12_200MA, APU12_PIN_TO_VI );

			// Send in TM code
			tmMap.dtmux.b.tmux_sel = MON_GHA_VGS_OV; // mon_gha_vgs_ov 	28	analog monitor	GHA not low
			serial.write( tmMap.dtmux );

			serial.run();

			lwait (1 MS);

			mpuset(MPU_MPU_GP, MPU_FVAWG_LO_CHAN, MPU_40V_4A, GateVgsOV.dAWGArray[0], 4.0, -1.0 );
			mpuawgselect(MPU_MPU_GP, GateVgsOV.cAwgName, 1, GateVgsOV.iTotalNumPts, 0);
			mpuadcmode(MPU_MPU_GP, MPU_MI, 1 );

			apu12set(SDO_APU_GP, APU12_FI, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
			apu12adcmode(SDO_APU_GP, APU12_MV, 1 );

			// Assuming 1.5V SDO threshold, assuming the waveform will be low to high, then high to low, subject to change when debugging
			apu12setwhereat(SDO_APU_GP, GateVgsOV.iSegmentStartPt[0], GateVgsOV.iSegmentStopPt[0], 1.5, APU12_ABOVE_THRESH, \
				GateVgsOV.iSegmentStartPt[1], GateVgsOV.iSegmentStopPt[1], 1.5, APU12_BELOW_THRESH  );

			mcuconnect	( MCU_CH0, "GROUP%d GROUP%d", MPU_MPU_GP, SDO_APU_GP );

			mcurun		( GateVgsOV.cSeq ,MCU_NODIGITAL );


			//Optional name array, can delete once apu12 whereat works
			//namearray( "GVgsOVHA", NAMEARRAY_APU12ADC, SDO_APU_GP, 1 );
			blockread(MPU_MPU_GP, GateVgsUV.iTotalNumPts);
			namearray( "IVgsOVHA", NAMEARRAY_MPUADC, MPU_MPU_GP, 1 );

			mpuset(MPU_MPU_GP, MPU_FVAWG_LO_CHAN, MPU_40V_4A, 0.0, 0.15, -0.01 );
			mpuadcmode(MPU_MPU_GP, MPU_OFF, 1 );


			// Subject to change in debugging
			Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD1 ), rsRising, NUM_SITES, 1.0, 140);
			Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD2 ), rsFalling, NUM_SITES, 1.0, 410);

			FOR_EACH_SITE (site)
			{
				start = GateVgsOV.iSegmentStartPt[0];
				stop = GateVgsOV.iSegmentStopPt[0];

				if ( (rsRising[site].value > start) && (rsRising[site].value < stop) )
					dRisingV [site] = GateVgsOV.AWGLoopUp (rsRising[site].value);
				else
					dRisingV [site] = -99.0;

				start = GateVgsOV.iSegmentStartPt[1];
				stop = GateVgsOV.iSegmentStopPt[1];

				if ( (rsFalling[site].value > start) && (rsFalling[site].value < stop) )
					dFallingV [site] = GateVgsOV.AWGLoopUp (rsFalling[site].value);
				else
					dFallingV [site] = -99.0;

				if ( ( dFallingV [site] != -99.0) && (dRisingV [site] != -99.0) )
					dHystV[site] = 1000.0* (dRisingV[site] - dFallingV[site]);
				else
					dHystV[site] = -99.0;
			}

			mcuconnect	( MCU_CHLOFF, "GROUP%d GROUP%d", MPU_MPU_GP, SDO_APU_GP );

			ds_index_temp = DSIndex;	
			FOR_EACH_SITE (site)
			{
				DSIndex = ds_index_temp;

				msLogResult(site, DSIndex++, dFallingV[site]);
				msLogResult(site, DSIndex++, dRisingV[site]);
				msLogResult(site, DSIndex++, dHystV[site]);
			};	
			if(fastBin()) return( msSiteStat( MS_ALL ) );

			cbitopen( C57_GNDDISC_OR_SX_GP, C59_GNDDISC_OR_LSSX_GP, C23_HCMTOCX_OR_SX_GP );	// Disconnect Sx nad LSSx pins from ground

			lwait (T_MIXED_BOTH);

			apu12set( SXPINS_GP, APU12_FV, lowSideVoltage, APU12_10V, APU12_200MA, APU12_PIN_TO_VI );
			apu12set( LSSXPINS_GP, APU12_FV, lowSideVoltage, APU12_10V, APU12_200MA, APU12_PIN_TO_VI );
		}
		else
		{
			DSIndex += 3;
			SetSubTestNumber( SubTestNmbr[DSIndex] );
		}

		// MPU FI to prevent high switching
		mpuset(MPU_MPU_GP, MPU_FI_LO_CHAN, MPU_40V_4A, 0.0, 1, -1 );

		// Move MPU from A side to B side
		hcmuxoff( MPUH_0_HCM_GP, HCMxA_Relay, HCMUX_WAIT_OFF);	// MPUH to GHA
		hcmuxoff( MPUX_1_HCM_GP, HCMxA_Relay, HCMUX_RESET_OFF);	// MPUL to SA

		hcmuxon( MPUH_0_HCM_GP, HCMxB_Relay, HCMUX_RESET_OFF, HCMUX_WAIT_OFF );	// MPUH to GHB
		hcmuxon( MPUX_1_HCM_GP, HCMxB_Relay, HCMUX_RESET_OFF, HCMUX_WAIT_OFF );	// MPUL to SB
		lwait( 5 MS );	

		//////////////////////
		// HS, side B, UV

		//////////////////////////////////////
		//	                           H H H
		//	                           A B C
		//	                           |L|L|L
		//							   |A|B|C
		dpinforce("GATE_CONTROL_ALL", "001000", DIG_HI, DIG_LO, MS_ALL );

		// Send in TM code
		tmMap.dtmux.b.tmux_sel = MON_GHB_VGS_UV; // mon_ghb_vgs_uv 	72	analog monitor	High Side B vgs undervoltage
		serial.write( tmMap.dtmux );

		serial.run();

		lwait (1 MS);

		if ( onlyFallingVGSUV )
		{
			mpuset(MPU_MPU_GP, MPU_FVAWG_LO_CHAN, MPU_40V_4A, GateVgsUVFalling.dAWGArray[0], 1.0, -1.0 );
			mpuawgselect(MPU_MPU_GP, GateVgsUVFalling.cAwgName, 1, GateVgsUVFalling.iTotalNumPts, 0);
		}
		else
		{
			mpuset(MPU_MPU_GP, MPU_FVAWG_LO_CHAN, MPU_40V_4A, GateVgsUV.dAWGArray[0], 1.0, -1.0 );
			mpuawgselect(MPU_MPU_GP, GateVgsUV.cAwgName, 1, GateVgsUV.iTotalNumPts, 0);
		}

		apu12set(SDO_APU_GP, APU12_FI, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
		apu12adcmode(SDO_APU_GP, APU12_MV, 1 );

		// Assuming 1.5V SDO threshold, assuming the waveform will be low to high, then high to low, subject to change when debugging
		if ( onlyFallingVGSUV )
			apu12setwhereat(SDO_APU_GP, GateVgsUVFalling.iSegmentStartPt[0], GateVgsUVFalling.iSegmentStopPt[0], 1.5, APU12_BELOW_THRESH, \
				-1, -1, 1.5, APU12_BELOW_THRESH  );
		else
			apu12setwhereat(SDO_APU_GP, GateVgsUV.iSegmentStartPt[0], GateVgsUV.iSegmentStopPt[0], 1.5, APU12_ABOVE_THRESH, \
				GateVgsUV.iSegmentStartPt[1], GateVgsUV.iSegmentStopPt[1], 1.5, APU12_BELOW_THRESH  );

		mcuconnect	( MCU_CH0, "GROUP%d GROUP%d", MPU_MPU_GP, SDO_APU_GP );

		mcurun		( onlyFallingVGSUV ? GateVgsUVFalling.cSeq : GateVgsUV.cSeq ,MCU_NODIGITAL );


		//Optional name array, can delete once apu12 whereat works
		//namearray( "GVgsUVHB", NAMEARRAY_APU12ADC, SDO_APU_GP, 1 );

		mpuset(MPU_MPU_GP, MPU_FVAWG_LO_CHAN, MPU_40V_4A, 0.0, 0.15, -0.01 );

		// Subject to change in debugging
		if ( onlyFallingVGSUV )
			Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD1 ), rsRising, NUM_SITES, 1.0, 410);
		else
		{
			Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD1 ), rsFalling , NUM_SITES, 1.0, 140);
			Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD2 ), rsRising, NUM_SITES, 1.0, 410);
		}

		FOR_EACH_SITE (site)
		{

			if ( !onlyFallingVGSUV )
			{
				start = GateVgsUV.iSegmentStartPt[0];
				stop = GateVgsUV.iSegmentStopPt[0];

				if ( (rsFalling[site].value > start) && (rsFalling[site].value < stop) )
					dFallingV [site] = GateVgsUV.AWGLoopUp (rsFalling[site].value);
				else
					dFallingV [site] = -99.0;

				start = GateVgsUV.iSegmentStartPt[1];
				stop = GateVgsUV.iSegmentStopPt[1];
			}
			else
			{
				start = GateVgsUVFalling.iSegmentStartPt[0];
				stop = GateVgsUVFalling.iSegmentStopPt[0];
			}

			if ( (rsRising[site].value > start) && (rsRising[site].value < stop) )
				dRisingV [site] = onlyFallingVGSUV ? GateVgsUVFalling.AWGLoopUp (rsRising[site].value) : GateVgsUV.AWGLoopUp (rsRising[site].value);
			else
				dRisingV [site] = -99.0;

			if ( !onlyFallingVGSUV )
			{
				if ( ( dFallingV [site] != -99.0) && (dRisingV [site] != -99.0) )
					dHystV[site] = 1000.0* (dRisingV[site] - dFallingV[site]);
				else
					dHystV[site] = -99.0;
			}
		}

		mcuconnect	( MCU_CHLOFF, "GROUP%d GROUP%d", MPU_MPU_GP, SDO_APU_GP );

		if ( !onlyFallingVGSUV )
		{
			ds_index_temp = DSIndex;	
			FOR_EACH_SITE (site)
			{
				DSIndex = ds_index_temp;

				msLogResult(site, DSIndex++, dFallingV[site]);
				msLogResult(site, DSIndex++, dRisingV[site]);
				msLogResult(site, DSIndex++, dHystV[site]);
			};	
		}
		else
		{
			DSIndex++;
			FOR_EACH_SITE (site)
				msLogResult(site, DSIndex, dRisingV[site]);
			DSIndex += 2;
		}
		if(fastBin()) return( msSiteStat( MS_ALL ) );

		// MPU FI to prevent high switching
		mpuset(MPU_MPU_GP, MPU_FI_LO_CHAN, MPU_40V_4A, 0.0, 1, -1 );

		//////////////////////
		// HS, side B, OV

		if (true)
		{
			//////////////////////////////////////
			//	                           H H H
			//	                           A B C
			//	                           |L|L|L
			//							   |A|B|C
			dpinforce("GATE_CONTROL_ALL", "000000", DIG_HI, DIG_LO, MS_ALL );

			cbitclose( C57_GNDDISC_OR_SX_GP, C59_GNDDISC_OR_LSSX_GP, C23_HCMTOCX_OR_SX_GP );	// Disconnect Sx nad LSSx pins from ground

			lwait (T_MIXED_BOTH);

			apu12set( SXPINS_GP, APU12_FV, 0.0, APU12_10V, APU12_200MA, APU12_PIN_TO_VI );
			apu12set( LSSXPINS_GP, APU12_FV, 0.0, APU12_10V, APU12_200MA, APU12_PIN_TO_VI );
			// Send in TM code
			tmMap.dtmux.b.tmux_sel = MON_GHB_VGS_OV; //  mon_ghb_vgs_ov 	29	analog monitor	GHB not low
			serial.write( tmMap.dtmux );

			serial.run();

			lwait (1 MS);

			mpuset(MPU_MPU_GP, MPU_FVAWG_LO_CHAN, MPU_40V_4A, GateVgsOV.dAWGArray[0], 4.0, -1.0 );
			mpuawgselect(MPU_MPU_GP, GateVgsOV.cAwgName, 1, GateVgsOV.iTotalNumPts, 0);

			apu12set(SDO_APU_GP, APU12_FI, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
			apu12adcmode(SDO_APU_GP, APU12_MV, 1 );

			// Assuming 1.5V SDO threshold, assuming the waveform will be low to high, then high to low, subject to change when debugging
			apu12setwhereat(SDO_APU_GP, GateVgsOV.iSegmentStartPt[0], GateVgsOV.iSegmentStopPt[0], 1.5, APU12_ABOVE_THRESH, \
				GateVgsOV.iSegmentStartPt[1], GateVgsOV.iSegmentStopPt[1], 1.5, APU12_BELOW_THRESH  );

			mcuconnect	( MCU_CH0, "GROUP%d GROUP%d", MPU_MPU_GP, SDO_APU_GP );

			mcurun		( GateVgsOV.cSeq ,MCU_NODIGITAL );


			//Optional name array, can delete once apu12 whereat works
			//namearray( "GVgsOVHB", NAMEARRAY_APU12ADC, SDO_APU_GP, 1 );
			mpuset(MPU_MPU_GP, MPU_FVAWG_LO_CHAN, MPU_40V_4A, 0.0, 0.15, -0.01 );

			// Subject to change in debugging
			Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD1 ), rsRising, NUM_SITES, 1.0, 140);
			Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD2 ), rsFalling, NUM_SITES, 1.0, 410);

			FOR_EACH_SITE (site)
			{
				start = GateVgsOV.iSegmentStartPt[0];
				stop = GateVgsOV.iSegmentStopPt[0];

				if ( (rsRising[site].value > start) && (rsRising[site].value < stop) )
					dRisingV [site] = GateVgsOV.AWGLoopUp (rsRising[site].value);
				else
					dRisingV [site] = -99.0;

				start = GateVgsOV.iSegmentStartPt[1];
				stop = GateVgsOV.iSegmentStopPt[1];

				if ( (rsFalling[site].value > start) && (rsFalling[site].value < stop) )
					dFallingV [site] = GateVgsOV.AWGLoopUp (rsFalling[site].value);
				else
					dFallingV [site] = -99.0;

				if ( ( dFallingV [site] != -99.0) && (dRisingV [site] != -99.0) )
					dHystV[site] = 1000.0* (dRisingV[site] - dFallingV[site]);
				else
					dHystV[site] = -99.0;
			}

			mcuconnect	( MCU_CHLOFF, "GROUP%d GROUP%d", MPU_MPU_GP, SDO_APU_GP );

			ds_index_temp = DSIndex;	
			FOR_EACH_SITE (site)
			{
				DSIndex = ds_index_temp;

				msLogResult(site, DSIndex++, dFallingV[site]);
				msLogResult(site, DSIndex++, dRisingV[site]);
				msLogResult(site, DSIndex++, dHystV[site]);
			};	
			if(fastBin()) return( msSiteStat( MS_ALL ) );

			cbitopen( C57_GNDDISC_OR_SX_GP, C59_GNDDISC_OR_LSSX_GP, C23_HCMTOCX_OR_SX_GP );	// Disconnect Sx nad LSSx pins from ground

			lwait (T_MIXED_BOTH);

			apu12set( SXPINS_GP, APU12_FV, lowSideVoltage, APU12_10V, APU12_200MA, APU12_PIN_TO_VI );
			apu12set( LSSXPINS_GP, APU12_FV, lowSideVoltage, APU12_10V, APU12_200MA, APU12_PIN_TO_VI );
		}
		else
		{
			DSIndex += 3;
			SetSubTestNumber( SubTestNmbr[DSIndex] );
		}

		// MPU FI to prevent high switching
		mpuset(MPU_MPU_GP, MPU_FI_LO_CHAN, MPU_40V_4A, 0.0, 1, -1 );

		// Move MPU from B side to C side
		hcmuxoff( MPUH_0_HCM_GP, HCMxB_Relay, HCMUX_WAIT_OFF);	// MPUH to GHB
		hcmuxoff( MPUX_1_HCM_GP, HCMxB_Relay, HCMUX_RESET_OFF);	// MPUL to SB

		hcmuxon( MPUH_0_HCM_GP, HCMxC_Relay, HCMUX_RESET_OFF, HCMUX_WAIT_OFF );	// MPUH to GHC
		hcmuxon( MPUX_1_HCM_GP, HCMxC_Relay, HCMUX_RESET_OFF, HCMUX_WAIT_OFF );	// MPUL to SC
		lwait( 5 MS );	

		///////////////////
		// HS, side C, UV

		//////////////////////////////////////
		//	                           H H H
		//	                           A B C
		//	                           |L|L|L
		//							   |A|B|C
		dpinforce("GATE_CONTROL_ALL", "000010", DIG_HI, DIG_LO, MS_ALL );

		// Send in TM code
		tmMap.dtmux.b.tmux_sel = MON_GHC_VGS_UV; // mon_ghc_vgs_uv 	73	analog monitor	High Side C vgs undervoltage
		serial.write( tmMap.dtmux );

		serial.run();

		lwait (1 MS);

		if ( onlyFallingVGSUV )
		{
			mpuset(MPU_MPU_GP, MPU_FVAWG_LO_CHAN, MPU_40V_4A, GateVgsUVFalling.dAWGArray[0], 1.0, -1.0 );
			mpuawgselect(MPU_MPU_GP, GateVgsUVFalling.cAwgName, 1, GateVgsUVFalling.iTotalNumPts, 0);
		}
		else
		{
			mpuset(MPU_MPU_GP, MPU_FVAWG_LO_CHAN, MPU_40V_4A, GateVgsUV.dAWGArray[0], 1.0, -1.0 );
			mpuawgselect(MPU_MPU_GP, GateVgsUV.cAwgName, 1, GateVgsUV.iTotalNumPts, 0);
		}

		apu12set(SDO_APU_GP, APU12_FI, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
		apu12adcmode(SDO_APU_GP, APU12_MV, 1 );

		// Assuming 1.5V SDO threshold, assuming the waveform will be low to high, then high to low, subject to change when debugging
		if ( onlyFallingVGSUV )
			apu12setwhereat(SDO_APU_GP, GateVgsUVFalling.iSegmentStartPt[0], GateVgsUVFalling.iSegmentStopPt[0], 1.5, APU12_BELOW_THRESH, \
				-1, -1, 1.5, APU12_BELOW_THRESH  );
		else
			apu12setwhereat(SDO_APU_GP, GateVgsUV.iSegmentStartPt[0], GateVgsUV.iSegmentStopPt[0], 1.5, APU12_ABOVE_THRESH, \
				GateVgsUV.iSegmentStartPt[1], GateVgsUV.iSegmentStopPt[1], 1.5, APU12_BELOW_THRESH  );

		mcuconnect	( MCU_CH0, "GROUP%d GROUP%d", MPU_MPU_GP, SDO_APU_GP );

		mcurun		( onlyFallingVGSUV ? GateVgsUVFalling.cSeq : GateVgsUV.cSeq ,MCU_NODIGITAL );


		//Optional name array, can delete once apu12 whereat works
		//namearray( "GVgsUVHB", NAMEARRAY_APU12ADC, SDO_APU_GP, 1 );

		mpuset(MPU_MPU_GP, MPU_FVAWG_LO_CHAN, MPU_40V_4A, 0.0, 0.15, -0.01 );

		// Subject to change in debugging
		if ( onlyFallingVGSUV )
			Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD1 ), rsRising, NUM_SITES, 1.0, 410);
		else
		{
			Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD1 ), rsFalling , NUM_SITES, 1.0, 140);
			Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD2 ), rsRising, NUM_SITES, 1.0, 410);
		}

		FOR_EACH_SITE (site)
		{

			if ( !onlyFallingVGSUV )
			{
				start = GateVgsUV.iSegmentStartPt[0];
				stop = GateVgsUV.iSegmentStopPt[0];

				if ( (rsFalling[site].value > start) && (rsFalling[site].value < stop) )
					dFallingV [site] = GateVgsUV.AWGLoopUp (rsFalling[site].value);
				else
					dFallingV [site] = -99.0;

				start = GateVgsUV.iSegmentStartPt[1];
				stop = GateVgsUV.iSegmentStopPt[1];
			}
			else
			{
				start = GateVgsUVFalling.iSegmentStartPt[0];
				stop = GateVgsUVFalling.iSegmentStopPt[0];
			}

			if ( (rsRising[site].value > start) && (rsRising[site].value < stop) )
				dRisingV [site] = onlyFallingVGSUV ? GateVgsUVFalling.AWGLoopUp (rsRising[site].value) : GateVgsUV.AWGLoopUp (rsRising[site].value);
			else
				dRisingV [site] = -99.0;

			if ( !onlyFallingVGSUV )
			{
				if ( ( dFallingV [site] != -99.0) && (dRisingV [site] != -99.0) )
					dHystV[site] = 1000.0* (dRisingV[site] - dFallingV[site]);
				else
					dHystV[site] = -99.0;
			}
		}

		mcuconnect	( MCU_CHLOFF, "GROUP%d GROUP%d", MPU_MPU_GP, SDO_APU_GP );

		if ( !onlyFallingVGSUV )
		{
			ds_index_temp = DSIndex;	
			FOR_EACH_SITE (site)
			{
				DSIndex = ds_index_temp;

				msLogResult(site, DSIndex++, dFallingV[site]);
				msLogResult(site, DSIndex++, dRisingV[site]);
				msLogResult(site, DSIndex++, dHystV[site]);
			};	
		}
		else
		{
			DSIndex++;
			FOR_EACH_SITE (site)
				msLogResult(site, DSIndex, dRisingV[site]);
			DSIndex += 2;
		}
		if(fastBin()) return( msSiteStat( MS_ALL ) );

		// MPU FI to prevent high switching
		mpuset(MPU_MPU_GP, MPU_FI_LO_CHAN, MPU_40V_4A, 0.0, 1, -1 );

		///////////////////
		// HS, side C, OV

		if (true)
		{
			//////////////////////////////////////
			//	                           H H H
			//	                           A B C
			//	                           |L|L|L
			//							   |A|B|C
			dpinforce("GATE_CONTROL_ALL", "000000", DIG_HI, DIG_LO, MS_ALL );

			cbitclose( C57_GNDDISC_OR_SX_GP, C59_GNDDISC_OR_LSSX_GP, C23_HCMTOCX_OR_SX_GP );	// Disconnect Sx nad LSSx pins from ground

			lwait (T_MIXED_BOTH);

			apu12set( SXPINS_GP, APU12_FV, 0.0, APU12_10V, APU12_200MA, APU12_PIN_TO_VI );
			apu12set( LSSXPINS_GP, APU12_FV, 0.0, APU12_10V, APU12_200MA, APU12_PIN_TO_VI );

			// Send in TM code
			tmMap.dtmux.b.tmux_sel = MON_GHC_VGS_OV; // mon_ghc_vgs_ov 	30	analog monitor	GHC not low
			serial.write( tmMap.dtmux );

			serial.run();

			lwait (1 MS);

			mpuset(MPU_MPU_GP, MPU_FVAWG_LO_CHAN, MPU_40V_4A, GateVgsOV.dAWGArray[0], 4.0, -1.0);
			mpuawgselect(MPU_MPU_GP, GateVgsOV.cAwgName, 1, GateVgsOV.iTotalNumPts, 0);

			apu12set(SDO_APU_GP, APU12_FI, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
			apu12adcmode(SDO_APU_GP, APU12_MV, 1 );

			// Assuming 1.5V SDO threshold, assuming the waveform will be low to high, then high to low, subject to change when debugging
			apu12setwhereat(SDO_APU_GP, GateVgsOV.iSegmentStartPt[0], GateVgsOV.iSegmentStopPt[0], 1.5, APU12_ABOVE_THRESH, \
				GateVgsOV.iSegmentStartPt[1], GateVgsOV.iSegmentStopPt[1], 1.5, APU12_BELOW_THRESH  );

			mcuconnect	( MCU_CH0, "GROUP%d GROUP%d", MPU_MPU_GP, SDO_APU_GP );

			mcurun		( GateVgsOV.cSeq ,MCU_NODIGITAL );


			//Optional name array, can delete once apu12 whereat works
			//namearray( "GVgsOVHC", NAMEARRAY_APU12ADC, SDO_APU_GP, 1 );
			mpuset(MPU_MPU_GP, MPU_FVAWG_LO_CHAN, MPU_40V_4A, 0.0, 0.15, -0.01 );

			// Subject to change in debugging
			Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD1 ), rsRising, NUM_SITES, 1.0, 140);
			Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD2 ), rsFalling, NUM_SITES, 1.0, 410);

			FOR_EACH_SITE (site)
			{
				start = GateVgsOV.iSegmentStartPt[0];
				stop = GateVgsOV.iSegmentStopPt[0];

				if ( (rsRising[site].value > start) && (rsRising[site].value < stop) )
					dRisingV [site] = GateVgsOV.AWGLoopUp (rsRising[site].value);
				else
					dRisingV [site] = -99.0;

				start = GateVgsOV.iSegmentStartPt[1];
				stop = GateVgsOV.iSegmentStopPt[1];

				if ( (rsFalling[site].value > start) && (rsFalling[site].value < stop) )
					dFallingV [site] = GateVgsOV.AWGLoopUp (rsFalling[site].value);
				else
					dFallingV [site] = -99.0;

				if ( ( dFallingV [site] != -99.0) && (dRisingV [site] != -99.0) )
					dHystV[site] = 1000.0* (dRisingV[site] - dFallingV[site]);
				else
					dHystV[site] = -99.0;
			}

			mcuconnect	( MCU_CHLOFF, "GROUP%d GROUP%d", MPU_MPU_GP, SDO_APU_GP );

			ds_index_temp = DSIndex;	
			FOR_EACH_SITE (site)
			{
				DSIndex = ds_index_temp;

				msLogResult(site, DSIndex++, dFallingV[site]);
				msLogResult(site, DSIndex++, dRisingV[site]);
				msLogResult(site, DSIndex++, dHystV[site]);
			};	
			if(fastBin()) return( msSiteStat( MS_ALL ) );

			cbitopen( C57_GNDDISC_OR_SX_GP, C59_GNDDISC_OR_LSSX_GP, C23_HCMTOCX_OR_SX_GP );	// Disconnect Sx nad LSSx pins from ground

			lwait (T_MIXED_BOTH);

			apu12set( SXPINS_GP, APU12_FV, lowSideVoltage, APU12_10V, APU12_200MA, APU12_PIN_TO_VI );
			apu12set( LSSXPINS_GP, APU12_FV, lowSideVoltage, APU12_10V, APU12_200MA, APU12_PIN_TO_VI );
		}
		else
		{
			DSIndex += 3;
			SetSubTestNumber( SubTestNmbr[DSIndex] );
		}

		// MPU FI to prevent high switching
		mpuset(MPU_MPU_GP, MPU_FI_LO_CHAN, MPU_40V_4A, 0.0, 1, -1 );

		hcmuxoff( MPUH_0_HCM_GP, HCMxC_Relay, HCMUX_WAIT_OFF);	// MPUH to GHC
		hcmuxoff( MPUX_1_HCM_GP, HCMxC_Relay, HCMUX_RESET_OFF);	// MPUL to SC
		lwait( 5 MS );	

		/////////////////////////////////
		// Low side
		/////////////////////////////////

		// Taking MPU from HCM 0 and 1 group to 2 and 3 group
		gpropenm (GPM7_HCM12_HCM13_MPU88H_OR_MPU88L_GP, GPM15_HCM0_HCM1_MPU89H_OR_MPU89L_GP);
		gprclosem(GPM8_HCM14_HCM15_MPU88H_OR_MPU88L_GP, GPM16_HCM2_HCM3_MPU89H_OR_MPU89L_GP);	

		cbitopen(C23_HCMTOCX_OR_SX_GP);
		lwait( 3 MS );		// Spike Analysis 28May2020 - LSSA pin neg - J. Butland 

		hcmuxon( MPUH_2_HCM_GP, HCMxA_Relay, HCMUX_RESET_OFF, HCMUX_WAIT_OFF );	// MPUH to GLA
		hcmuxon( MPUX_3_HCM_GP, HCMxD_Relay, HCMUX_RESET_OFF, HCMUX_WAIT_OFF );	// MPUL to Vreg

		lwait( 5 MS );	

		///////////////////
		// LS, side A, UV

		//////////////////////////////////////
		//	                           H H H
		//	                           A B C
		//	                           |L|L|L
		//							   |A|B|C
		dpinforce("GATE_CONTROL_ALL", "010000", DIG_HI, DIG_LO, MS_ALL );


		// Send in TM code
		tmMap.dtmux.b.tmux_sel = MON_GLA_VGS_UV; // mon_gla_vgs_uv 	74	analog monitor	Low Side A vgs undervoltage
		serial.write( tmMap.dtmux );

		serial.run();

		lwait (1 MS);

		if ( onlyFallingVGSUV )
		{
			mpuset(MPU_MPU_GP, MPU_FVAWG_LO_CHAN, MPU_40V_4A, GateVgsLUVFalling.dAWGArray[0], 1.0, -1.0 );
			mpuawgselect(MPU_MPU_GP, GateVgsLUVFalling.cAwgName, 1, GateVgsLUVFalling.iTotalNumPts, 0);
		}
		else
		{	
			mpuset(MPU_MPU_GP, MPU_FVAWG_LO_CHAN, MPU_40V_4A, GateVgsLUV.dAWGArray[0], 1.0, -1.0 );
			mpuawgselect(MPU_MPU_GP, GateVgsLUV.cAwgName, 1, GateVgsLUV.iTotalNumPts, 0);
		}

		apu12set(SDO_APU_GP, APU12_FI, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
		apu12adcmode(SDO_APU_GP, APU12_MV, 1 );

		// Assuming 1.5V SDO threshold, assuming the waveform will be low to high, then high to low, subject to change when debugging
		if ( onlyFallingVGSUV )
			apu12setwhereat(SDO_APU_GP, GateVgsLUVFalling.iSegmentStartPt[0], GateVgsLUVFalling.iSegmentStopPt[0], 1.5, APU12_BELOW_THRESH, \
				-1, -1, 1.5, APU12_BELOW_THRESH  );
		else
			apu12setwhereat(SDO_APU_GP, GateVgsLUV.iSegmentStartPt[0], GateVgsLUV.iSegmentStopPt[0], 1.5, APU12_ABOVE_THRESH, \
				GateVgsUV.iSegmentStartPt[1], GateVgsUV.iSegmentStopPt[1], 1.5, APU12_BELOW_THRESH  );

		mcuconnect	( MCU_CH0, "GROUP%d GROUP%d", MPU_MPU_GP, SDO_APU_GP );

		mcurun		( onlyFallingVGSUV ? GateVgsLUVFalling.cSeq : GateVgsLUV.cSeq ,MCU_NODIGITAL );


		//Optional name array, can delete once apu12 whereat works
		//namearray( "GVgsUVLA", NAMEARRAY_APU12ADC, SDO_APU_GP, 1 );

		// Subject to change in debugging
		if ( onlyFallingVGSUV )
			Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD1 ), rsRising, NUM_SITES, 1.0, 410);
		else
		{
			Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD1 ), rsFalling , NUM_SITES, 1.0, 140);
			Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD2 ), rsRising, NUM_SITES, 1.0, 410);
		}

		FOR_EACH_SITE (site)
		{

			if ( !onlyFallingVGSUV )
			{
				start = GateVgsLUV.iSegmentStartPt[0];
				stop = GateVgsLUV.iSegmentStopPt[0];

				if ( (rsFalling[site].value > start) && (rsFalling[site].value < stop) )
					dFallingV [site] = GateVgsLUV.AWGLoopUp (rsFalling[site].value);
				else
					dFallingV [site] = -99.0;

				start = GateVgsLUV.iSegmentStartPt[1];
				stop = GateVgsLUV.iSegmentStopPt[1];
			}
			else
			{
				start = GateVgsLUVFalling.iSegmentStartPt[0];
				stop = GateVgsLUVFalling.iSegmentStopPt[0];
			}

			if ( (rsRising[site].value > start) && (rsRising[site].value < stop) )
				dRisingV [site] = onlyFallingVGSUV ? GateVgsLUVFalling.AWGLoopUp (rsRising[site].value) : GateVgsLUV.AWGLoopUp (rsRising[site].value);
			else
				dRisingV [site] = -99.0;

			if ( !onlyFallingVGSUV )
			{
				if ( ( dFallingV [site] != -99.0) && (dRisingV [site] != -99.0) )
					dHystV[site] = 1000.0* (dRisingV[site] - dFallingV[site]);
				else
					dHystV[site] = -99.0;
			}
		}

		mcuconnect	( MCU_CHLOFF, "GROUP%d GROUP%d", MPU_MPU_GP, SDO_APU_GP );

		if ( !onlyFallingVGSUV )
		{
			ds_index_temp = DSIndex;	
			FOR_EACH_SITE (site)
			{
				DSIndex = ds_index_temp;

				msLogResult(site, DSIndex++, dFallingV[site]);
				msLogResult(site, DSIndex++, dRisingV[site]);
				msLogResult(site, DSIndex++, dHystV[site]);
			};	
		}
		else
		{
			DSIndex++;
			FOR_EACH_SITE (site)
				msLogResult(site, DSIndex, dRisingV[site]);
			DSIndex += 2;
		}
		if(fastBin()) return( msSiteStat( MS_ALL ) );

		// MPU FI to prevent high switching
		mpuset(MPU_MPU_GP, MPU_FI_LO_CHAN, MPU_40V_4A, 0.0, 1, -1 );

		///////////////////
		// LS, side A, OV

		if( true)
		{
			//////////////////////////////////////
			//	                           H H H
			//	                           A B C
			//	                           |L|L|L
			//							   |A|B|C
			dpinforce("GATE_CONTROL_ALL", "000000", DIG_HI, DIG_LO, MS_ALL );

			cbitclose( C57_GNDDISC_OR_SX_GP, C59_GNDDISC_OR_LSSX_GP );	// Disconnect Sx nad LSSx pins from ground
			hcmuxoff( MPUX_3_HCM_GP, HCMxD_Relay, HCMUX_RESET_OFF);	// MPUL to Vreg
			hcmuxon( MPUX_3_HCM_GP, HCMxA_Relay, HCMUX_RESET_OFF, HCMUX_WAIT_OFF );	// MPUL to LSSA
		
			lwait (T_MIXED_BOTH);

			apu12set( SXPINS_GP, APU12_FV, 0.0, APU12_10V, APU12_200MA, APU12_PIN_TO_VI );
			apu12set( LSSXPINS_GP, APU12_FV, 0.0, APU12_10V, APU12_200MA, APU12_PIN_TO_VI );

			// Send in TM code
			tmMap.dtmux.b.tmux_sel = MON_GLA_VGS_OV; // mon_gla_vgs_ov 	31	analog monitor	GLA not low
			serial.write( tmMap.dtmux );

			serial.run();

			lwait (1 MS);

			mpuset(MPU_MPU_GP, MPU_FVAWG_LO_CHAN, MPU_40V_4A, GateVgsLOV.dAWGArray[0], 4.0, -1.0 );
			mpuawgselect(MPU_MPU_GP, GateVgsLOV.cAwgName, 1, GateVgsLOV.iTotalNumPts, 0);

			apu12set(SDO_APU_GP, APU12_FI, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
			apu12adcmode(SDO_APU_GP, APU12_MV, 1 );

			// Assuming 1.5V SDO threshold, assuming the waveform will be low to high, then high to low, subject to change when debugging
			apu12setwhereat(SDO_APU_GP, GateVgsLOV.iSegmentStartPt[0], GateVgsLOV.iSegmentStopPt[0], 1.5, APU12_ABOVE_THRESH, \
				GateVgsLOV.iSegmentStartPt[1], GateVgsLOV.iSegmentStopPt[1], 1.5, APU12_BELOW_THRESH  );

			mcuconnect	( MCU_CH0, "GROUP%d GROUP%d", MPU_MPU_GP, SDO_APU_GP );

			mcurun		( GateVgsLOV.cSeq ,MCU_NODIGITAL );


			//Optional name array, can delete once apu12 whereat works
			//namearray( "GVgsOVLA", NAMEARRAY_APU12ADC, SDO_APU_GP, 1 );

			// Subject to change in debugging
			Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD1 ), rsRising, NUM_SITES, 1.0, 140);
			Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD2 ), rsFalling, NUM_SITES, 1.0, 410);

			FOR_EACH_SITE (site)
			{
				start = GateVgsLOV.iSegmentStartPt[0];
				stop = GateVgsLOV.iSegmentStopPt[0];

				if ( (rsRising[site].value > start) && (rsRising[site].value < stop) )
					dRisingV [site] = GateVgsLOV.AWGLoopUp (rsRising[site].value);
				else
					dRisingV [site] = -99.0;

				start = GateVgsLOV.iSegmentStartPt[1];
				stop = GateVgsLOV.iSegmentStopPt[1];

				if ( (rsFalling[site].value > start) && (rsFalling[site].value < stop) )
					dFallingV [site] = GateVgsLOV.AWGLoopUp (rsFalling[site].value);
				else
					dFallingV [site] = -99.0;

				if ( ( dFallingV [site] != -99.0) && (dRisingV [site] != -99.0) )
					dHystV[site] = 1000.0* (dRisingV[site] - dFallingV[site]);
				else
					dHystV[site] = -99.0;
			}

			mcuconnect	( MCU_CHLOFF, "GROUP%d GROUP%d", MPU_MPU_GP, SDO_APU_GP );

			ds_index_temp = DSIndex;	
			FOR_EACH_SITE (site)
			{
				DSIndex = ds_index_temp;

				msLogResult(site, DSIndex++, dFallingV[site]);
				msLogResult(site, DSIndex++, dRisingV[site]);
				msLogResult(site, DSIndex++, dHystV[site]);
			};	
			if(fastBin()) return( msSiteStat( MS_ALL ) );
			
			cbitopen( C57_GNDDISC_OR_SX_GP, C59_GNDDISC_OR_LSSX_GP );	// Disconnect Sx nad LSSx pins from ground

			lwait (T_MIXED_BOTH);

			apu12set( SXPINS_GP, APU12_FV, lowSideVoltage, APU12_10V, APU12_200MA, APU12_PIN_TO_VI );
			apu12set( LSSXPINS_GP, APU12_FV, 0.0, APU12_10V, APU12_200MA, APU12_PIN_TO_VI );
		}
		else
		{
			DSIndex += 3;
			SetSubTestNumber( SubTestNmbr[DSIndex] );
		}

		// MPU FI to prevent high switching
		mpuset(MPU_MPU_GP, MPU_FI_LO_CHAN, MPU_40V_4A, 0.0, 1, -1 );

		// Move MPU from A side to B side
		hcmuxoff( MPUH_2_HCM_GP, HCMxA_Relay, HCMUX_WAIT_OFF);	// MPUH to GHA
		hcmuxoff( MPUX_3_HCM_GP, HCMxA_Relay, HCMUX_RESET_OFF);	// MPUL to LSSA

		hcmuxon( MPUH_2_HCM_GP, HCMxB_Relay, HCMUX_RESET_OFF, HCMUX_WAIT_OFF );	// MPUH to GHB
		hcmuxon( MPUX_3_HCM_GP, HCMxD_Relay, HCMUX_RESET_OFF, HCMUX_WAIT_OFF );	
		lwait( 5 MS );	

		////////////////////////////
		// LS, side B, UV

		//////////////////////////////////////
		//	                           H H H
		//	                           A B C
		//	                           |L|L|L
		//							   |A|B|C
		dpinforce("GATE_CONTROL_ALL", "000100", DIG_HI, DIG_LO, MS_ALL );

		// Send in TM code
		tmMap.dtmux.b.tmux_sel = MON_GLB_VGS_UV; // mon_glb_vgs_uv 	75	analog monitor	Low Side B vgs undervoltage
		serial.write( tmMap.dtmux );

		serial.run();

		lwait (1 MS);

		if ( onlyFallingVGSUV )
		{
			mpuset(MPU_MPU_GP, MPU_FVAWG_LO_CHAN, MPU_40V_4A, GateVgsLUVFalling.dAWGArray[0], 1.0, -1.0 );
			mpuawgselect(MPU_MPU_GP, GateVgsLUVFalling.cAwgName, 1, GateVgsLUVFalling.iTotalNumPts, 0);
		}
		else
		{	
			mpuset(MPU_MPU_GP, MPU_FVAWG_LO_CHAN, MPU_40V_4A, GateVgsLUV.dAWGArray[0], 1.0, -1.0 );
			mpuawgselect(MPU_MPU_GP, GateVgsLUV.cAwgName, 1, GateVgsLUV.iTotalNumPts, 0);
		}

		apu12set(SDO_APU_GP, APU12_FI, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
		apu12adcmode(SDO_APU_GP, APU12_MV, 1 );

		// Assuming 1.5V SDO threshold, assuming the waveform will be low to high, then high to low, subject to change when debugging
		if ( onlyFallingVGSUV )
			apu12setwhereat(SDO_APU_GP, GateVgsLUVFalling.iSegmentStartPt[0], GateVgsLUVFalling.iSegmentStopPt[0], 1.5, APU12_BELOW_THRESH, \
				-1, -1, 1.5, APU12_BELOW_THRESH  );
		else
			apu12setwhereat(SDO_APU_GP, GateVgsLUV.iSegmentStartPt[0], GateVgsLUV.iSegmentStopPt[0], 1.5, APU12_ABOVE_THRESH, \
				GateVgsUV.iSegmentStartPt[1], GateVgsUV.iSegmentStopPt[1], 1.5, APU12_BELOW_THRESH  );

		mcuconnect	( MCU_CH0, "GROUP%d GROUP%d", MPU_MPU_GP, SDO_APU_GP );

		mcurun		( onlyFallingVGSUV ? GateVgsLUVFalling.cSeq : GateVgsLUV.cSeq ,MCU_NODIGITAL );


		//Optional name array, can delete once apu12 whereat works
		//namearray( "GVgsUVLB", NAMEARRAY_APU12ADC, SDO_APU_GP, 1 );

		// Subject to change in debugging
		if ( onlyFallingVGSUV )
			Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD1 ), rsRising, NUM_SITES, 1.0, 410);
		else
		{
			Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD1 ), rsFalling , NUM_SITES, 1.0, 140);
			Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD2 ), rsRising, NUM_SITES, 1.0, 410);
		}

		FOR_EACH_SITE (site)
		{

			if ( !onlyFallingVGSUV )
			{
				start = GateVgsLUV.iSegmentStartPt[0];
				stop = GateVgsLUV.iSegmentStopPt[0];

				if ( (rsFalling[site].value > start) && (rsFalling[site].value < stop) )
					dFallingV [site] = GateVgsLUV.AWGLoopUp (rsFalling[site].value);
				else
					dFallingV [site] = -99.0;

				start = GateVgsLUV.iSegmentStartPt[1];
				stop = GateVgsLUV.iSegmentStopPt[1];
			}
			else
			{
				start = GateVgsLUVFalling.iSegmentStartPt[0];
				stop = GateVgsLUVFalling.iSegmentStopPt[0];
			}

			if ( (rsRising[site].value > start) && (rsRising[site].value < stop) )
				dRisingV [site] = onlyFallingVGSUV ? GateVgsLUVFalling.AWGLoopUp (rsRising[site].value) : GateVgsLUV.AWGLoopUp (rsRising[site].value);
			else
				dRisingV [site] = -99.0;

			if ( !onlyFallingVGSUV )
			{
				if ( ( dFallingV [site] != -99.0) && (dRisingV [site] != -99.0) )
					dHystV[site] = 1000.0* (dRisingV[site] - dFallingV[site]);
				else
					dHystV[site] = -99.0;
			}
		}

		mcuconnect	( MCU_CHLOFF, "GROUP%d GROUP%d", MPU_MPU_GP, SDO_APU_GP );

		if ( !onlyFallingVGSUV )
		{
			ds_index_temp = DSIndex;	
			FOR_EACH_SITE (site)
			{
				DSIndex = ds_index_temp;

				msLogResult(site, DSIndex++, dFallingV[site]);
				msLogResult(site, DSIndex++, dRisingV[site]);
				msLogResult(site, DSIndex++, dHystV[site]);
			};	
		}
		else
		{
			DSIndex++;
			FOR_EACH_SITE (site)
				msLogResult(site, DSIndex, dRisingV[site]);
			DSIndex += 2;
		}
		if(fastBin()) return( msSiteStat( MS_ALL ) );

		// MPU FI to prevent high switching
		mpuset(MPU_MPU_GP, MPU_FI_LO_CHAN, MPU_40V_4A, 0.0, 1, -1 );

		////////////////////////////
		// LS, side B, OV

		if (true)
		{
			//////////////////////////////////////
			//	                           H H H
			//	                           A B C
			//	                           |L|L|L
			//							   |A|B|C
			dpinforce("GATE_CONTROL_ALL", "000000", DIG_HI, DIG_LO, MS_ALL );

			cbitclose( C57_GNDDISC_OR_SX_GP, C59_GNDDISC_OR_LSSX_GP );	// Disconnect Sx nad LSSx pins from ground
			hcmuxoff( MPUX_3_HCM_GP, HCMxD_Relay, HCMUX_RESET_OFF);	// MPUL to Vreg
			hcmuxon( MPUX_3_HCM_GP, HCMxB_Relay, HCMUX_RESET_OFF, HCMUX_WAIT_OFF );	// MPUL to LSSB

			lwait (T_MIXED_BOTH);

			apu12set( SXPINS_GP, APU12_FV, 0.0, APU12_10V, APU12_200MA, APU12_PIN_TO_VI );
			apu12set( LSSXPINS_GP, APU12_FV, 0.0, APU12_10V, APU12_200MA, APU12_PIN_TO_VI );

			// Send in TM code
			tmMap.dtmux.b.tmux_sel = MON_GLB_VGS_OV; // mon_glb_vgs_ov 	32	analog monitor	GLB not low
			serial.write( tmMap.dtmux );

			serial.run();

			lwait (1 MS);

			mpuset(MPU_MPU_GP, MPU_FVAWG_LO_CHAN, MPU_40V_4A, GateVgsLOV.dAWGArray[0], 4.0, -1.0 );
			mpuawgselect(MPU_MPU_GP, GateVgsLOV.cAwgName, 1, GateVgsLOV.iTotalNumPts, 0);

			apu12set(SDO_APU_GP, APU12_FI, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
			apu12adcmode(SDO_APU_GP, APU12_MV, 1 );

			// Assuming 1.5V SDO threshold, assuming the waveform will be low to high, then high to low, subject to change when debugging
			apu12setwhereat(SDO_APU_GP, GateVgsLOV.iSegmentStartPt[0], GateVgsLOV.iSegmentStopPt[0], 1.5, APU12_ABOVE_THRESH, \
				GateVgsLOV.iSegmentStartPt[1], GateVgsLOV.iSegmentStopPt[1], 1.5, APU12_BELOW_THRESH  );

			mcuconnect	( MCU_CH0, "GROUP%d GROUP%d", MPU_MPU_GP, SDO_APU_GP );

			mcurun		( GateVgsLOV.cSeq ,MCU_NODIGITAL );


			//Optional name array, can delete once apu12 whereat works
			//namearray( "GVgsOVLB", NAMEARRAY_APU12ADC, SDO_APU_GP, 1 );

			// Subject to change in debugging
			Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD1 ), rsRising, NUM_SITES, 1.0, 140);
			Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD2 ), rsFalling, NUM_SITES, 1.0, 410);

			FOR_EACH_SITE (site)
			{
				start = GateVgsLOV.iSegmentStartPt[0];
				stop = GateVgsLOV.iSegmentStopPt[0];

				if ( (rsRising[site].value > start) && (rsRising[site].value < stop) )
					dRisingV [site] = GateVgsLOV.AWGLoopUp (rsRising[site].value);
				else
					dRisingV [site] = -99.0;

				start = GateVgsLOV.iSegmentStartPt[1];
				stop = GateVgsLOV.iSegmentStopPt[1];

				if ( (rsFalling[site].value > start) && (rsFalling[site].value < stop) )
					dFallingV [site] = GateVgsLOV.AWGLoopUp (rsFalling[site].value);
				else
					dFallingV [site] = -99.0;

				if ( ( dFallingV [site] != -99.0) && (dRisingV [site] != -99.0) )
					dHystV[site] = 1000.0* (dRisingV[site] - dFallingV[site]);
				else
					dHystV[site] = -99.0;
			}

			mcuconnect	( MCU_CHLOFF, "GROUP%d GROUP%d", MPU_MPU_GP, SDO_APU_GP );

			ds_index_temp = DSIndex;	
			FOR_EACH_SITE (site)
			{
				DSIndex = ds_index_temp;

				msLogResult(site, DSIndex++, dFallingV[site]);
				msLogResult(site, DSIndex++, dRisingV[site]);
				msLogResult(site, DSIndex++, dHystV[site]);
			};	
			if(fastBin()) return( msSiteStat( MS_ALL ) );

			cbitopen( C57_GNDDISC_OR_SX_GP, C59_GNDDISC_OR_LSSX_GP );	// Disconnect Sx nad LSSx pins from ground

			lwait (T_MIXED_BOTH);

			apu12set( SXPINS_GP, APU12_FV, lowSideVoltage, APU12_10V, APU12_200MA, APU12_PIN_TO_VI );
			apu12set( LSSXPINS_GP, APU12_FV, 0.0, APU12_10V, APU12_200MA, APU12_PIN_TO_VI );
		}
		else
		{
			DSIndex += 3;
			SetSubTestNumber( SubTestNmbr[DSIndex] );
		}

		// MPU FI to prevent high switching
		mpuset(MPU_MPU_GP, MPU_FI_LO_CHAN, MPU_40V_4A, 0.0, 1, -1 );

		// Move MPU from B side to C side
		hcmuxoff( MPUH_2_HCM_GP, HCMxB_Relay, HCMUX_WAIT_OFF);	// MPUH to GHB
		hcmuxoff( MPUX_3_HCM_GP, HCMxB_Relay, HCMUX_RESET_OFF);	// MPUL to LSSB

		hcmuxon( MPUH_2_HCM_GP, HCMxC_Relay, HCMUX_RESET_OFF, HCMUX_WAIT_OFF );	// MPUH to GHC
		hcmuxon( MPUX_3_HCM_GP, HCMxD_Relay, HCMUX_RESET_OFF, HCMUX_WAIT_OFF );	// MPUL to SC
		lwait( 5 MS );	

		////////////////////////////
		// LS, side C, UV

		//////////////////////////////////////
		//	                           H H H
		//	                           A B C
		//	                           |L|L|L
		//							   |A|B|C
		dpinforce("GATE_CONTROL_ALL", "000001", DIG_HI, DIG_LO, MS_ALL );


		// Send in TM code
		tmMap.dtmux.b.tmux_sel = MON_GLC_VGS_UV; // mon_glc_vgs_uv 	76	analog monitor	Low Side C vgs undervoltage
		serial.write( tmMap.dtmux );

		serial.run();

		lwait (1 MS);

		if ( onlyFallingVGSUV )
		{
			mpuset(MPU_MPU_GP, MPU_FVAWG_LO_CHAN, MPU_40V_4A, GateVgsLUVFalling.dAWGArray[0], 1.0, -1.0 );
			mpuawgselect(MPU_MPU_GP, GateVgsLUVFalling.cAwgName, 1, GateVgsLUVFalling.iTotalNumPts, 0);
		}
		else
		{	
			mpuset(MPU_MPU_GP, MPU_FVAWG_LO_CHAN, MPU_40V_4A, GateVgsLUV.dAWGArray[0], 1.0, -1.0 );
			mpuawgselect(MPU_MPU_GP, GateVgsLUV.cAwgName, 1, GateVgsLUV.iTotalNumPts, 0);
		}

		apu12set(SDO_APU_GP, APU12_FI, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
		apu12adcmode(SDO_APU_GP, APU12_MV, 1 );

		// Assuming 1.5V SDO threshold, assuming the waveform will be low to high, then high to low, subject to change when debugging
		if ( onlyFallingVGSUV )
			apu12setwhereat(SDO_APU_GP, GateVgsLUVFalling.iSegmentStartPt[0], GateVgsLUVFalling.iSegmentStopPt[0], 1.5, APU12_BELOW_THRESH, \
				-1, -1, 1.5, APU12_BELOW_THRESH  );
		else
			apu12setwhereat(SDO_APU_GP, GateVgsLUV.iSegmentStartPt[0], GateVgsLUV.iSegmentStopPt[0], 1.5, APU12_ABOVE_THRESH, \
				GateVgsUV.iSegmentStartPt[1], GateVgsUV.iSegmentStopPt[1], 1.5, APU12_BELOW_THRESH  );

		mcuconnect	( MCU_CH0, "GROUP%d GROUP%d", MPU_MPU_GP, SDO_APU_GP );

		mcurun		( onlyFallingVGSUV ? GateVgsLUVFalling.cSeq : GateVgsLUV.cSeq ,MCU_NODIGITAL );


		//Optional name array, can delete once apu12 whereat works
		//namearray( "GVgsUVLC", NAMEARRAY_APU12ADC, SDO_APU_GP, 1 );

		// Subject to change in debugging
		if ( onlyFallingVGSUV )
			Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD1 ), rsRising, NUM_SITES, 1.0, 410);
		else
		{
			Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD1 ), rsFalling , NUM_SITES, 1.0, 140);
			Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD2 ), rsRising, NUM_SITES, 1.0, 410);
		}

		FOR_EACH_SITE (site)
		{

			if ( !onlyFallingVGSUV )
			{
				start = GateVgsLUV.iSegmentStartPt[0];
				stop = GateVgsLUV.iSegmentStopPt[0];

				if ( (rsFalling[site].value > start) && (rsFalling[site].value < stop) )
					dFallingV [site] = GateVgsLUV.AWGLoopUp (rsFalling[site].value);
				else
					dFallingV [site] = -99.0;

				start = GateVgsLUV.iSegmentStartPt[1];
				stop = GateVgsLUV.iSegmentStopPt[1];
			}
			else
			{
				start = GateVgsLUVFalling.iSegmentStartPt[0];
				stop = GateVgsLUVFalling.iSegmentStopPt[0];
			}

			if ( (rsRising[site].value > start) && (rsRising[site].value < stop) )
				dRisingV [site] = onlyFallingVGSUV ? GateVgsLUVFalling.AWGLoopUp (rsRising[site].value) : GateVgsLUV.AWGLoopUp (rsRising[site].value);
			else
				dRisingV [site] = -99.0;

			if ( !onlyFallingVGSUV )
			{
				if ( ( dFallingV [site] != -99.0) && (dRisingV [site] != -99.0) )
					dHystV[site] = 1000.0* (dRisingV[site] - dFallingV[site]);
				else
					dHystV[site] = -99.0;
			}
		}

		mcuconnect	( MCU_CHLOFF, "GROUP%d GROUP%d", MPU_MPU_GP, SDO_APU_GP );

		if ( !onlyFallingVGSUV )
		{
			ds_index_temp = DSIndex;	
			FOR_EACH_SITE (site)
			{
				DSIndex = ds_index_temp;

				msLogResult(site, DSIndex++, dFallingV[site]);
				msLogResult(site, DSIndex++, dRisingV[site]);
				msLogResult(site, DSIndex++, dHystV[site]);
			};	
		}
		else
		{
			DSIndex++;
			FOR_EACH_SITE (site)
				msLogResult(site, DSIndex, dRisingV[site]);
			DSIndex += 2;
		}
		if(fastBin()) return( msSiteStat( MS_ALL ) );

		// MPU FI to prevent high switching
		mpuset(MPU_MPU_GP, MPU_FI_LO_CHAN, MPU_40V_4A, 0.0, 1, -1 );

		////////////////////////////
		// LS, side C, OV

		if (true)
		{
			//////////////////////////////////////
			//	                           H H H
			//	                           A B C
			//	                           |L|L|L
			//							   |A|B|C
			dpinforce("GATE_CONTROL_ALL", "000000", DIG_HI, DIG_LO, MS_ALL );

			cbitclose( C57_GNDDISC_OR_SX_GP, C59_GNDDISC_OR_LSSX_GP );	// Disconnect Sx nad LSSx pins from ground
			hcmuxoff( MPUX_3_HCM_GP, HCMxD_Relay, HCMUX_RESET_OFF);	// MPUL to Vreg
			hcmuxon( MPUX_3_HCM_GP, HCMxC_Relay, HCMUX_RESET_OFF, HCMUX_WAIT_OFF );	// MPUL to LSSC

			lwait (T_MIXED_BOTH);

			apu12set( SXPINS_GP, APU12_FV, 0.0, APU12_10V, APU12_200MA, APU12_PIN_TO_VI );
			apu12set( LSSXPINS_GP, APU12_FV, 0.0, APU12_10V, APU12_200MA, APU12_PIN_TO_VI );

			// Send in TM code
			tmMap.dtmux.b.tmux_sel = MON_GLC_VGS_OV; // mon_glc_vgs_ov 	33	analog monitor	GLC not low
			serial.write( tmMap.dtmux );

			serial.run();

			lwait (1 MS);

			mpuset(MPU_MPU_GP, MPU_FVAWG_LO_CHAN, MPU_40V_4A, GateVgsLOV.dAWGArray[0], 4.0, -1.0 );
			mpuawgselect(MPU_MPU_GP, GateVgsLOV.cAwgName, 1, GateVgsLOV.iTotalNumPts, 0);

			apu12set(SDO_APU_GP, APU12_FI, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
			apu12adcmode(SDO_APU_GP, APU12_MV, 1 );

			// Assuming 1.5V SDO threshold, assuming the waveform will be low to high, then high to low, subject to change when debugging
			apu12setwhereat(SDO_APU_GP, GateVgsLOV.iSegmentStartPt[0], GateVgsLOV.iSegmentStopPt[0], 1.5, APU12_ABOVE_THRESH, \
										GateVgsLOV.iSegmentStartPt[1], GateVgsLOV.iSegmentStopPt[1], 1.5, APU12_BELOW_THRESH  );

			mcuconnect	( MCU_CH0, "GROUP%d GROUP%d", MPU_MPU_GP, SDO_APU_GP );

			mcurun		( GateVgsLOV.cSeq ,MCU_NODIGITAL );


			//Optional name array, can delete once apu12 whereat works
			//namearray( "GVgsOVLC", NAMEARRAY_APU12ADC, SDO_APU_GP, 1 );

			// Subject to change in debugging
			Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD1 ), rsRising, NUM_SITES, 1.0, 140);
			Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD2 ), rsFalling, NUM_SITES, 1.0, 410);

			FOR_EACH_SITE (site)
			{
				start = GateVgsLOV.iSegmentStartPt[0];
				stop = GateVgsLOV.iSegmentStopPt[0];

				if ( (rsRising[site].value > start) && (rsRising[site].value < stop) )
					dRisingV [site] = GateVgsLOV.AWGLoopUp (rsRising[site].value);
				else
					dRisingV [site] = -99.0;

				start = GateVgsLOV.iSegmentStartPt[1];
				stop = GateVgsLOV.iSegmentStopPt[1];

				if ( (rsFalling[site].value > start) && (rsFalling[site].value < stop) )
					dFallingV [site] = GateVgsLOV.AWGLoopUp (rsFalling[site].value);
				else
					dFallingV [site] = -99.0;

				if ( ( dFallingV [site] != -99.0) && (dRisingV [site] != -99.0) )
					dHystV[site] = 1000.0* (dRisingV[site] - dFallingV[site]);
				else
					dHystV[site] = -99.0;
			}

			mcuconnect	( MCU_CHLOFF, "GROUP%d GROUP%d", MPU_MPU_GP, SDO_APU_GP );

			ds_index_temp = DSIndex;	
			FOR_EACH_SITE (site)
			{
				DSIndex = ds_index_temp;

				msLogResult(site, DSIndex++, dFallingV[site]);
				msLogResult(site, DSIndex++, dRisingV[site]);
				msLogResult(site, DSIndex++, dHystV[site]);
			};	
			if(fastBin()) return( msSiteStat( MS_ALL ) );

			cbitopen( C57_GNDDISC_OR_SX_GP, C59_GNDDISC_OR_LSSX_GP );	// Disconnect Sx nad LSSx pins from ground

			lwait (T_MIXED_BOTH);

			apu12set( SXPINS_GP, APU12_FV, lowSideVoltage, APU12_10V, APU12_200MA, APU12_PIN_TO_VI );
			apu12set( LSSXPINS_GP, APU12_FV, 0.0, APU12_10V, APU12_200MA, APU12_PIN_TO_VI );
		}
		else
		{
			DSIndex += 3;
			SetSubTestNumber( SubTestNmbr[DSIndex] );
		}

		// MPU FI to prevent high switching
		mpuset(MPU_MPU_GP, MPU_FI_LO_CHAN, MPU_40V_4A, 0.0, 1, -1 );

		hcmuxoff( MPUH_2_HCM_GP, HCMxC_Relay, HCMUX_WAIT_OFF);	// MPUH to GHC
		hcmuxoff( MPUX_3_HCM_GP, HCMxC_Relay, HCMUX_RESET_OFF);	// MPUL to LSSC
		lwait( 5 MS );	

		mpuset(MPU_MPU_GP, MPU_OFF, MPU_40V_4A, 0.0, 1, -1 );

		gpropenm(GPM31_MPU88AL_PGND_MPU88ALDIF_GP, GPM32_MPU89BL_PGND_MPU89BLDIF_GP, GPM8_HCM14_HCM15_MPU88H_OR_MPU88L_GP, GPM16_HCM2_HCM3_MPU89H_OR_MPU89L_GP);
		lwait( 5 MS );

		apu12set( SXPINS_GP, APU12_FV, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
		apu12set( LSSXPINS_GP, APU12_FV, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );

		lwait (5 MSEC );

		apu12set( SXPINS_GP, APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
		apu12set( LSSXPINS_GP, APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );

		lwait ( 5 MSEC );

		cbitopen( C24_APUDISC_OR_SX_GP, C40_APUTOCSXM_OR_CP3_SB_CP5_GP, C41_APUTOCSXO_OR_CP2_CP6_SC_GP );	// Disconnect APUs from the Sx and LSSx pins.	
		cbitclose( C57_GNDDISC_OR_SX_GP, C59_GNDDISC_OR_LSSX_GP );	// Connect Sx and LSSx pins to ground	

		custMap.config8.bcom.IHR1	= 0;	// Set high-side off-to-on transition slew current to maximum
		custMap.config8.bcom.IHF1	= 0;	// Set high-side on-to-off transition slew current to maximum
		custMap.config9.bcom.IHR2	= 0;	// Set high-side off-to-on Miller region slew current to maximum
		custMap.config9.bcom.IHF2	= 0;	// Set high-side on-to-off Miller region slew current to maximum
		custMap.config11.bcom.ILR1	= 0;	// Set low-side off-to-on transition slew current to maximum
		custMap.config11.bcom.ILF1	= 0;	// Set low-side on-to-off transition slew current to maximum
		custMap.config12.bcom.ILR2	= 0;	// Set low-side off-to-on Miller region slew current to maximum
		custMap.config12.bcom.ILF2	= 0;	// Set low-side on-to-off Miller region slew current to maximum

		serial.write( custMap.config8 );
		serial.write( custMap.config9 );
		serial.write( custMap.config11 );
		serial.write( custMap.config12 );

		serial.run();


		//////////////////////////////////////////////
		// End of Gate drive undervoltage warning
		// and overvoltage warning
		//////////////////////////////////////////////
	}
	else
	{
		DSIndex += 36;
		SetSubTestNumber( SubTestNmbr[DSIndex]);
	}
	
	/////////////////////////////////////
	// Logic terminal overvoltage warning
	/////////////////////////////////////

	cbitclose (C19_APUTOGHA_OR_HA_GP, C20_APUTOGLB_OR_LB_GP);
	lwait (3 MS);

	// first the ENABLE pin, followed by Hx and Lx
	// DIAG come the last

	//////////////////
	// ENABLE 

	//////////////////////////////////////
	//	                           H H H
	//	                           A B C
	//	                           |L|L|L
	//							   |A|B|C
	dpinforce("GATE_CONTROL_ALL", "ZZZZZZ", DIG_HI, DIG_LO, MS_ALL );

	//if (false)
	if( product == A491071_5 || product == A491071_3 || product == A491071 )
	{
		// Put MON_ENABLE_OV on SDO
		tmMap.dtmux.b.tmux_sel = MON_ENABLE_OV; // mon_enable_ov 	48	analog monitor	ENABLE overvoltage
		serial.write( tmMap.dtmux );
		serial.run();

		// slowly get ENABLE voltage up
		dpinforce( "Enable", "Z", DIG_HI, DIG_LO, MS_ALL );

		apu12set(ENABLE_APU_GP, APU12_FVAWG, LogicOV.dAWGArray[0], APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
		apu12awgselect(ENABLE_APU_GP, LogicOV.cAwgName, 1, LogicOV.iTotalNumPts, 0 );


		apu12set(SDO_APU_GP, APU12_FI, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
		apu12adcmode(SDO_APU_GP, APU12_MV, 1 );
		// Assuming 1.5V SDO threshold, assuming the waveform will be low to high, then high to low, subject to change when debugging
		apu12setwhereat(SDO_APU_GP, LogicOV.iSegmentStartPt[0], LogicOV.iSegmentStopPt[0], 1.5, APU12_ABOVE_THRESH, \
			LogicOV.iSegmentStartPt[1], LogicOV.iSegmentStopPt[1], 1.5, APU12_BELOW_THRESH  );

		mcuconnect	( MCU_CH0, "GROUP%d GROUP%d", ENABLE_APU_GP, SDO_APU_GP );

		mcurun		( LogicOV.cSeq ,MCU_NODIGITAL );

		//Optional name array, can delete once apu12 whereat works
		//namearray( "ENABLEOV", NAMEARRAY_APU12ADC, SDO_APU_GP, 1 );

		// Subject to change in debugging
		Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD1 ), rsFalling , NUM_SITES, 1.0, 140);
		Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD2 ), rsRising, NUM_SITES, 1.0, 410);

		FOR_EACH_SITE (site)
		{
			start = LogicOV.iSegmentStartPt[0];
			stop = LogicOV.iSegmentStopPt[0];

			if ( (rsFalling[site].value > start) && (rsFalling[site].value < stop) )
				dRisingV [site] = LogicOV.AWGLoopUp (rsFalling[site].value);
			else
				dRisingV [site] = -99.0;

			start = LogicOV.iSegmentStartPt[1];
			stop = LogicOV.iSegmentStopPt[1];

			if ( (rsRising[site].value > start) && (rsRising[site].value < stop) )
				dFallingV [site] = LogicOV.AWGLoopUp (rsRising[site].value);
			else
				dFallingV [site] = -99.0;

			if ( ( dFallingV [site] != -99.0) && (dRisingV [site] != -99.0) )
				dHystV[site] = 1000.0* (dRisingV[site] - dFallingV[site]);
			else
				dHystV[site] = -99.0;
		}

		mcuconnect	( MCU_CHLOFF, "GROUP%d GROUP%d", ENABLE_APU_GP, SDO_APU_GP );

		dpinforce( "Enable", "1", DIG_HI, DIG_LO, MS_ALL );
		apu12set(ENABLE_APU_GP, APU12_OFF, 0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );

		ds_index_temp = DSIndex;	
		FOR_EACH_SITE (site)
		{
			DSIndex = ds_index_temp;

			msLogResult(site, DSIndex++, dFallingV[site]);
			msLogResult(site, DSIndex++, dRisingV[site]);
			msLogResult(site, DSIndex++, dHystV[site]);
		};	
	}
	else
	{
		DSIndex += 3;
		SetSubTestNumber( SubTestNmbr[DSIndex] );
	}
	

	//////////////////
	// HA

	// Put MON_HA_OV on SDO
	tmMap.dtmux.b.tmux_sel = MON_HA_OV; // mon_ha_ov 	42	analog monitor	HA overvoltage
	serial.write( tmMap.dtmux );
	serial.run();

	// slowly get HA voltage up
	apu12set(HA_APU_GP, APU12_FVAWG, LogicOV.dAWGArray[0], APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	apu12awgselect(HA_APU_GP, LogicOV.cAwgName, 1, LogicOV.iTotalNumPts, 0 );

	apu12set(SDO_APU_GP, APU12_FI, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	apu12adcmode(SDO_APU_GP, APU12_MV, 1 );
	// Assuming 1.5V SDO threshold, assuming the waveform will be low to high, then high to low, subject to change when debugging
	apu12setwhereat(SDO_APU_GP, LogicOV.iSegmentStartPt[0], LogicOV.iSegmentStopPt[0], 1.5, APU12_ABOVE_THRESH, \
								LogicOV.iSegmentStartPt[1], LogicOV.iSegmentStopPt[1], 1.5, APU12_BELOW_THRESH  );

	mcuconnect	( MCU_CH0, "GROUP%d GROUP%d", HA_APU_GP, SDO_APU_GP );

	mcurun		( LogicOV.cSeq ,MCU_NODIGITAL );

	//Optional name array, can delete once apu12 whereat works
	//namearray( "HAOV", NAMEARRAY_APU12ADC, SDO_APU_GP, 1 );
	
	// Subject to change in debugging
	Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD1 ), rsFalling , NUM_SITES, 1.0, 140);
	Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD2 ), rsRising, NUM_SITES, 1.0, 410);

	FOR_EACH_SITE (site)
	{
		start = LogicOV.iSegmentStartPt[0];
		stop = LogicOV.iSegmentStopPt[0];

		if ( (rsFalling[site].value > start) && (rsFalling[site].value < stop) )
			dFallingV [site] = LogicOV.AWGLoopUp (rsFalling[site].value);
		else
			dFallingV [site] = -99.0;

		start = LogicOV.iSegmentStartPt[1];
		stop = LogicOV.iSegmentStopPt[1];

		if ( (rsRising[site].value > start) && (rsRising[site].value < stop) )
			dRisingV [site] = LogicOV.AWGLoopUp (rsRising[site].value);
		else
			dRisingV [site] = -99.0;

		if ( ( dFallingV [site] != -99.0) && (dRisingV [site] != -99.0) )
			dHystV[site] = 1000.0* (dFallingV[site] - dRisingV[site]);
		else
			dHystV[site] = -99.0;
	}

	mcuconnect	( MCU_CHLOFF, "GROUP%d GROUP%d", HA_APU_GP, SDO_APU_GP );
	apu12set(HA_APU_GP, APU12_OFF, 0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );

	ds_index_temp = DSIndex;	
	FOR_EACH_SITE (site)
	{
		DSIndex = ds_index_temp;

		msLogResult(site, DSIndex++, dFallingV[site]);
		msLogResult(site, DSIndex++, dRisingV[site]);
		msLogResult(site, DSIndex++, dHystV[site]);
	};	

	/////////////////////
	// HB

	// Put MON_HB_OV on SDO
	tmMap.dtmux.b.tmux_sel = MON_HB_OV; // mon_hb_ov 	43	analog monitor	HB overvoltage
	serial.write( tmMap.dtmux );
	serial.run();

	// slowly get VBB voltage up
	apu12set(HB_APU_GP, APU12_FVAWG, LogicOV.dAWGArray[0], APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	apu12awgselect(HB_APU_GP, LogicOV.cAwgName, 1, LogicOV.iTotalNumPts, 0 );

	apu12set(SDO_APU_GP, APU12_FI, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	apu12adcmode(SDO_APU_GP, APU12_MV, 1 );
	// Assuming 1.5V SDO threshold, assuming the waveform will be low to high, then high to low, subject to change when debugging
	apu12setwhereat(SDO_APU_GP, LogicOV.iSegmentStartPt[0], LogicOV.iSegmentStopPt[0], 1.5, APU12_ABOVE_THRESH, \
								LogicOV.iSegmentStartPt[1], LogicOV.iSegmentStopPt[1], 1.5, APU12_BELOW_THRESH  );

	mcuconnect	( MCU_CH0, "GROUP%d GROUP%d", HB_APU_GP, SDO_APU_GP );

	mcurun		( LogicOV.cSeq ,MCU_NODIGITAL );

	//Optional name array, can delete once apu12 whereat works
	//namearray( "HBOV", NAMEARRAY_APU12ADC, SDO_APU_GP, 1 );
	
	// Subject to change in debugging
	Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD1 ), rsFalling , NUM_SITES, 1.0, 140);
	Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD2 ), rsRising, NUM_SITES, 1.0, 410);

	FOR_EACH_SITE (site)
	{
		start = LogicOV.iSegmentStartPt[0];
		stop = LogicOV.iSegmentStopPt[0];

		if ( (rsFalling[site].value > start) && (rsFalling[site].value < stop) )
			dFallingV [site] = LogicOV.AWGLoopUp (rsFalling[site].value);
		else
			dFallingV [site] = -99.0;

		start = LogicOV.iSegmentStartPt[1];
		stop = LogicOV.iSegmentStopPt[1];

		if ( (rsRising[site].value > start) && (rsRising[site].value < stop) )
			dRisingV [site] = LogicOV.AWGLoopUp (rsRising[site].value);
		else
			dRisingV [site] = -99.0;

		if ( ( dFallingV [site] != -99.0) && (dRisingV [site] != -99.0) )
			dHystV[site] = 1000.0* (dFallingV[site] - dRisingV[site]);
		else
			dHystV[site] = -99.0;
	}

	mcuconnect	( MCU_CHLOFF, "GROUP%d GROUP%d", HB_APU_GP, SDO_APU_GP );
	apu12set(HB_APU_GP, APU12_OFF, 0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );

	ds_index_temp = DSIndex;	
	FOR_EACH_SITE (site)
	{
		DSIndex = ds_index_temp;

		msLogResult(site, DSIndex++, dFallingV[site]);
		msLogResult(site, DSIndex++, dRisingV[site]);
		msLogResult(site, DSIndex++, dHystV[site]);
	};	

	/////////////////////
	// HC

	// Put MON_HC_OV on SDO
	tmMap.dtmux.b.tmux_sel = MON_HC_OV; // mon_hc_ov 	44	analog monitor	HC overvoltage
	serial.write( tmMap.dtmux );
	serial.run();

	// slowly get VBB voltage up
	apu12set(HC_APU_GP, APU12_FVAWG, LogicOV.dAWGArray[0], APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	apu12awgselect(HC_APU_GP, LogicOV.cAwgName, 1, LogicOV.iTotalNumPts, 0 );

	apu12set(SDO_APU_GP, APU12_FI, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	apu12adcmode(SDO_APU_GP, APU12_MV, 1 );
	// Assuming 1.5V SDO threshold, assuming the waveform will be low to high, then high to low, subject to change when debugging
	apu12setwhereat(SDO_APU_GP, LogicOV.iSegmentStartPt[0], LogicOV.iSegmentStopPt[0], 1.5, APU12_ABOVE_THRESH, \
								LogicOV.iSegmentStartPt[1], LogicOV.iSegmentStopPt[1], 1.5, APU12_BELOW_THRESH  );

	mcuconnect	( MCU_CH0, "GROUP%d GROUP%d", HC_APU_GP, SDO_APU_GP );

	mcurun		( LogicOV.cSeq ,MCU_NODIGITAL );

	//Optional name array, can delete once apu12 whereat works
	//namearray( "HCOV", NAMEARRAY_APU12ADC, SDO_APU_GP, 1 );
	
	// Subject to change in debugging
	Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD1 ), rsFalling , NUM_SITES, 1.0, 140);
	Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD2 ), rsRising, NUM_SITES, 1.0, 410);

	FOR_EACH_SITE (site)
	{
		start = LogicOV.iSegmentStartPt[0];
		stop = LogicOV.iSegmentStopPt[0];

		if ( (rsFalling[site].value > start) && (rsFalling[site].value < stop) )
			dFallingV [site] = LogicOV.AWGLoopUp (rsFalling[site].value);
		else
			dFallingV [site] = -99.0;

		start = LogicOV.iSegmentStartPt[1];
		stop = LogicOV.iSegmentStopPt[1];

		if ( (rsRising[site].value > start) && (rsRising[site].value < stop) )
			dRisingV [site] = LogicOV.AWGLoopUp (rsRising[site].value);
		else
			dRisingV [site] = -99.0;

		if ( ( dFallingV [site] != -99.0) && (dRisingV [site] != -99.0) )
			dHystV[site] = 1000.0* (dFallingV[site] - dRisingV[site]);
		else
			dHystV[site] = -99.0;
	}

	mcuconnect	( MCU_CHLOFF, "GROUP%d GROUP%d", HC_APU_GP, SDO_APU_GP );
	apu12set(HC_APU_GP, APU12_OFF, 0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );

	ds_index_temp = DSIndex;	
	FOR_EACH_SITE (site)
	{
		DSIndex = ds_index_temp;

		msLogResult(site, DSIndex++, dFallingV[site]);
		msLogResult(site, DSIndex++, dRisingV[site]);
		msLogResult(site, DSIndex++, dHystV[site]);
	};	

	/////////////////////
	// LA

	// Put MON_LA_OV on SDO
	tmMap.dtmux.b.tmux_sel = MON_LA_OV; // mon_la_ov 	45	analog monitor	LA overvoltage
	serial.write( tmMap.dtmux );
	serial.run();

	// slowly get VBB voltage up
	apu12set(LA_APU_GP, APU12_FVAWG, LogicOV.dAWGArray[0], APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	apu12awgselect(LA_APU_GP, LogicOV.cAwgName, 1, LogicOV.iTotalNumPts, 0 );

	apu12set(SDO_APU_GP, APU12_FI, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	apu12adcmode(SDO_APU_GP, APU12_MV, 1 );
	// Assuming 1.5V SDO threshold, assuming the waveform will be low to high, then high to low, subject to change when debugging
	apu12setwhereat(SDO_APU_GP, LogicOV.iSegmentStartPt[0], LogicOV.iSegmentStopPt[0], 1.5, APU12_ABOVE_THRESH, \
								LogicOV.iSegmentStartPt[1], LogicOV.iSegmentStopPt[1], 1.5, APU12_BELOW_THRESH  );

	mcuconnect	( MCU_CH0, "GROUP%d GROUP%d", LA_APU_GP, SDO_APU_GP );

	mcurun		( LogicOV.cSeq ,MCU_NODIGITAL );

	//Optional name array, can delete once apu12 whereat works
	//namearray( "LAOV", NAMEARRAY_APU12ADC, SDO_APU_GP, 1 );
	
	// Subject to change in debugging
	Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD1 ), rsFalling , NUM_SITES, 1.0, 140);
	Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD2 ), rsRising, NUM_SITES, 1.0, 410);

	FOR_EACH_SITE (site)
	{
		start = LogicOV.iSegmentStartPt[0];
		stop = LogicOV.iSegmentStopPt[0];

		if ( (rsFalling[site].value > start) && (rsFalling[site].value < stop) )
			dFallingV [site] = LogicOV.AWGLoopUp (rsFalling[site].value);
		else
			dFallingV [site] = -99.0;

		start = LogicOV.iSegmentStartPt[1];
		stop = LogicOV.iSegmentStopPt[1];

		if ( (rsRising[site].value > start) && (rsRising[site].value < stop) )
			dRisingV [site] = LogicOV.AWGLoopUp (rsRising[site].value);
		else
			dRisingV [site] = -99.0;

		if ( ( dFallingV [site] != -99.0) && (dRisingV [site] != -99.0) )
			dHystV[site] = 1000.0* (dFallingV[site] - dRisingV[site]);
		else
			dHystV[site] = -99.0;
	}

	mcuconnect	( MCU_CHLOFF, "GROUP%d GROUP%d", LA_APU_GP, SDO_APU_GP );
	apu12set(LA_APU_GP, APU12_OFF, 0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );

	ds_index_temp = DSIndex;	
	FOR_EACH_SITE (site)
	{
		DSIndex = ds_index_temp;

		msLogResult(site, DSIndex++, dFallingV[site]);
		msLogResult(site, DSIndex++, dRisingV[site]);
		msLogResult(site, DSIndex++, dHystV[site]);
	};	

	/////////////////////
	// LB

	// Put MON_LB_OV on SDO
	tmMap.dtmux.b.tmux_sel = MON_LB_OV; // mon_lb_ov 	46	analog monitor	LB overvoltage
	serial.write( tmMap.dtmux );
	serial.run();

	// slowly get VBB voltage up
	apu12set(LB_APU_GP, APU12_FVAWG, LogicOV.dAWGArray[0], APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	apu12awgselect(LB_APU_GP, LogicOV.cAwgName, 1, LogicOV.iTotalNumPts, 0 );

	apu12set(SDO_APU_GP, APU12_FI, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	apu12adcmode(SDO_APU_GP, APU12_MV, 1 );
	// Assuming 1.5V SDO threshold, assuming the waveform will be low to high, then high to low, subject to change when debugging
	apu12setwhereat(SDO_APU_GP, LogicOV.iSegmentStartPt[0], LogicOV.iSegmentStopPt[0], 1.5, APU12_ABOVE_THRESH, \
								LogicOV.iSegmentStartPt[1], LogicOV.iSegmentStopPt[1], 1.5, APU12_BELOW_THRESH  );

	mcuconnect	( MCU_CH0, "GROUP%d GROUP%d", LB_APU_GP, SDO_APU_GP );

	mcurun		( LogicOV.cSeq ,MCU_NODIGITAL );

	//Optional name array, can delete once apu12 whereat works
	//namearray( "LBOV", NAMEARRAY_APU12ADC, SDO_APU_GP, 1 );
	
	// Subject to change in debugging
	Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD1 ), rsFalling , NUM_SITES, 1.0, 140);
	Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD2 ), rsRising, NUM_SITES, 1.0, 410);

	FOR_EACH_SITE (site)
	{
		start = LogicOV.iSegmentStartPt[0];
		stop = LogicOV.iSegmentStopPt[0];

		if ( (rsFalling[site].value > start) && (rsFalling[site].value < stop) )
			dFallingV [site] = LogicOV.AWGLoopUp (rsFalling[site].value);
		else
			dFallingV [site] = -99.0;

		start = LogicOV.iSegmentStartPt[1];
		stop = LogicOV.iSegmentStopPt[1];

		if ( (rsRising[site].value > start) && (rsRising[site].value < stop) )
			dRisingV [site] = LogicOV.AWGLoopUp (rsRising[site].value);
		else
			dRisingV [site] = -99.0;

		if ( ( dFallingV [site] != -99.0) && (dRisingV [site] != -99.0) )
			dHystV[site] = 1000.0* (dFallingV[site] - dRisingV[site]);
		else
			dHystV[site] = -99.0;
	}

	mcuconnect	( MCU_CHLOFF, "GROUP%d GROUP%d", LB_APU_GP, SDO_APU_GP );
	apu12set(LB_APU_GP, APU12_OFF, 0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );

	ds_index_temp = DSIndex;	
	FOR_EACH_SITE (site)
	{
		DSIndex = ds_index_temp;

		msLogResult(site, DSIndex++, dFallingV[site]);
		msLogResult(site, DSIndex++, dRisingV[site]);
		msLogResult(site, DSIndex++, dHystV[site]);
	};	

	/////////////////////
	// LC

	// Put MON_LC_OV on SDO
	tmMap.dtmux.b.tmux_sel = MON_LC_OV; // mon_lc_ov 	47	analog monitor	LC overvoltage
	serial.write( tmMap.dtmux );
	serial.run();

	apu12set(LC_APU_GP, APU12_FVAWG, LogicOV.dAWGArray[0], APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	apu12awgselect(LC_APU_GP, LogicOV.cAwgName, 1, LogicOV.iTotalNumPts, 0 );

	apu12set(SDO_APU_GP, APU12_FI, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	apu12adcmode(SDO_APU_GP, APU12_MV, 1 );
	// Assuming 1.5V SDO threshold, assuming the waveform will be low to high, then high to low, subject to change when debugging
	apu12setwhereat(SDO_APU_GP, LogicOV.iSegmentStartPt[0], LogicOV.iSegmentStopPt[0], 1.5, APU12_ABOVE_THRESH, \
								LogicOV.iSegmentStartPt[1], LogicOV.iSegmentStopPt[1], 1.5, APU12_BELOW_THRESH  );

	mcuconnect	( MCU_CH0, "GROUP%d GROUP%d", LC_APU_GP, SDO_APU_GP );

	mcurun		( LogicOV.cSeq ,MCU_NODIGITAL );

	//Optional name array, can delete once apu12 whereat works
	//namearray( "LCOV", NAMEARRAY_APU12ADC, SDO_APU_GP, 1 );
	
	// Subject to change in debugging
	Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD1 ), rsFalling , NUM_SITES, 1.0, 140);
	Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD2 ), rsRising, NUM_SITES, 1.0, 410);

	FOR_EACH_SITE (site)
	{
		start = LogicOV.iSegmentStartPt[0];
		stop = LogicOV.iSegmentStopPt[0];

		if ( (rsFalling[site].value > start) && (rsFalling[site].value < stop) )
			dFallingV [site] = LogicOV.AWGLoopUp (rsFalling[site].value);
		else
			dFallingV [site] = -99.0;

		start = LogicOV.iSegmentStartPt[1];
		stop = LogicOV.iSegmentStopPt[1];

		if ( (rsRising[site].value > start) && (rsRising[site].value < stop) )
			dRisingV [site] = LogicOV.AWGLoopUp (rsRising[site].value);
		else
			dRisingV [site] = -99.0;

		if ( ( dFallingV [site] != -99.0) && (dRisingV [site] != -99.0) )
			dHystV[site] = 1000.0* (dFallingV[site] - dRisingV[site]);
		else
			dHystV[site] = -99.0;
	}

	mcuconnect	( MCU_CHLOFF, "GROUP%d GROUP%d", LC_APU_GP, SDO_APU_GP );
	apu12set(LC_APU_GP, APU12_OFF, 0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );

	ds_index_temp = DSIndex;	
	FOR_EACH_SITE (site)
	{
		DSIndex = ds_index_temp;

		msLogResult(site, DSIndex++, dFallingV[site]);
		msLogResult(site, DSIndex++, dRisingV[site]);
		msLogResult(site, DSIndex++, dHystV[site]);
	};	

	/////////////////////
	// DIAG

	// Put MON_LC_OV on SDO
	tmMap.dtmux.b.tmux_sel = MON_DIAG_OV; // mon_diag_ov 	49	analog monitor	DIAG overvoltage
	serial.write( tmMap.dtmux );
	serial.run();

	// Keep in mind DIAG APU is actually VBB APU
	// Ramping VBB up and down from 6V to 9V shouldn't cause any trouble?
	apu12set(DIAG_APU_GP, APU12_FVAWG, LogicOV.dAWGArray[0], APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	apu12awgselect(DIAG_APU_GP, LogicOV.cAwgName, 1, LogicOV.iTotalNumPts, 0 );

	cbitclose(C13_APUDISC_OR_DIAG_GP);
	lwait (3 MS);

	apu12set(SDO_APU_GP, APU12_FI, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	apu12adcmode(SDO_APU_GP, APU12_MV, 1 );
	// Assuming 1.5V SDO threshold, assuming the waveform will be low to high, then high to low, subject to change when debugging
	apu12setwhereat(SDO_APU_GP, LogicOV.iSegmentStartPt[0], LogicOV.iSegmentStopPt[0], 1.5, APU12_ABOVE_THRESH, \
								LogicOV.iSegmentStartPt[1], LogicOV.iSegmentStopPt[1], 1.5, APU12_BELOW_THRESH  );

	mcuconnect	( MCU_CH0, "GROUP%d GROUP%d", DIAG_APU_GP, SDO_APU_GP );

	mcurun		( LogicOV.cSeq ,MCU_NODIGITAL );

	//Optional name array, can delete once apu12 whereat works
	//namearray( "DIAGOV", NAMEARRAY_APU12ADC, SDO_APU_GP, 1 );
	
	// Subject to change in debugging
	Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD1 ), rsFalling , NUM_SITES, 1.0, 140);
	Results(apu12getwhereat(SDO_APU_GP, APU12_THRESHOLD2 ), rsRising, NUM_SITES, 1.0, 410);

	FOR_EACH_SITE (site)
	{
		start = LogicOV.iSegmentStartPt[0];
		stop = LogicOV.iSegmentStopPt[0];

		if ( (rsFalling[site].value > start) && (rsFalling[site].value < stop) )
			dFallingV [site] = LogicOV.AWGLoopUp (rsFalling[site].value);
		else
			dFallingV [site] = -99.0;

		start = LogicOV.iSegmentStartPt[1];
		stop = LogicOV.iSegmentStopPt[1];

		if ( (rsRising[site].value > start) && (rsRising[site].value < stop) )
			dRisingV [site] = LogicOV.AWGLoopUp (rsRising[site].value);
		else
			dRisingV [site] = -99.0;

		if ( ( dFallingV [site] != -99.0) && (dRisingV [site] != -99.0) )
			dHystV[site] = 1000.0* (dFallingV[site] - dRisingV[site]);
		else
			dHystV[site] = -99.0;
	}

	mcuconnect	( MCU_CHLOFF, "GROUP%d GROUP%d", DIAG_APU_GP, SDO_APU_GP );

	cbitopen(C13_APUDISC_OR_DIAG_GP);
	lwait (3 MS);

	apu12set(DIAG_APU_GP, APU12_FV, 12, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

	ds_index_temp = DSIndex;	
	FOR_EACH_SITE (site)
	{
		DSIndex = ds_index_temp;

		msLogResult(site, DSIndex++, dFallingV[site]);
		msLogResult(site, DSIndex++, dRisingV[site]);
		msLogResult(site, DSIndex++, dHystV[site]);
	};	

	cbitopen (C19_APUTOGHA_OR_HA_GP, C20_APUTOGLB_OR_LB_GP);
	lwait ( 3 MSEC );

	/////////////////////////////////////////////
	// End of logic terminal overvoltage warning
	/////////////////////////////////////////////

	tmMap.dtmux.b.tmux_sel = 0; 
	serial.write( tmMap.dtmux );
	serial.run();

	apu12set(SDO_APU_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	apu12adcmode(SDO_APU_GP, APU12_ADC_OFF, 1 );

	cbitopen(C14_APUTOEPAD_OR_SDO_GP, C36_APUTO_CSXP_OR_CP4_CP1_TSTPNT_GP);


	// Power cycle DUT to reset it.
	if( product == A491061 )
	{
		apu12set(OOR_APU_GP, APU12_FV, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
		apu12set(VIO_APU_GP, APU12_FV, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	}
	else
	{
		apu12set( RESETN_APU_GP, APU12_FV, DIG_LO, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
		apu12set( POK_APU_GP, APU12_FV, DIG_LO, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	}

	apu12set(VREG_APU_GP, APU12_FV, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

	dpinforce( "Enable", "0", DIG_HI, DIG_LO, MS_ALL );
	dpinforce( "SPI_BUS", "ZZZ-", DIG_HI, DIG_LO );

	apu12set(VBB_APU_GP, APU12_FV, 0.0, APU12_30V, APU12_10MA, APU12_PIN_TO_VI ); 	// Spike Vbb neg, range change to 10mA

	lwait( 5 MSEC );

	apu12set(VBB_APU_GP, APU12_FV, VBB_NOM, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

	apu12set(VREG_APU_GP, APU12_FV, VREG_NOM, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

	if( product == A491061 )
	{
		apu12set(VIO_APU_GP, APU12_FV, VIO_MIN, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
		apu12set(OOR_APU_GP, APU12_FV, 3.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	}
	else
	{
		apu12set( RESETN_APU_GP, APU12_FV, DIG_HI, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
		apu12set( POK_APU_GP, APU12_FV, DIG_HI, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	}

	dpinforce( "Enable", "1", DIG_HI, DIG_LO, MS_ALL );
	dpinforce( "SPI_BUS", "1ZZ-", DIG_HI, DIG_LO );
	lwait( 1 MS );

	Test_Mode_Key();	// unlock the test mode registers
	lwait( 1 MS );
	
	tmMap.reset();
	custMap.reset();

	return( msSiteStat( MS_ALL ) );
} // END_ETS_PRGFLOW_FUNC



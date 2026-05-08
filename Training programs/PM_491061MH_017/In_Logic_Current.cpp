#include	"includes.h"

// Test Function: In_Logic_Cur
ETS_PRGFLOW_FUNC In_Logic_Cur( int DSIndex, LPCTSTR TestLabel )
{
	SetTestNumber( TestNmbr[DSIndex] );
	SetSubTestNumber( SubTestNmbr[DSIndex] );
	
	if( location == PROBETEST && probe_pass != PREBAKE )
		return( msSiteStat( MS_ALL ) );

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


	// 1. Things to measure
	// - Pull down resistance, when 0 < Vin < VIO, with both 3V and 5.5V VIO
	// Pins to include: ENABLE, HA, HB, HC, LA, LB, LC, SDI, SCK, STRn (this should be a pullup) 
	// - Pull down current, when Vin at at both VIO 
	// Pins to include at both VIO: ENABLE, HA, HB, HC, LA, LB, LC, SDI, SCK, STRn
	// - FV 0V measure current while VIO = 5.5V 
	// Pins to include: ENABLE, HA, HB, HC, LA, LB, LC, SDI, SCK, STRn (STRn needs both 3V and 5.5V VIO)
	// - Pull down current, when Vin at 50V
	// Pins to include at 50V: ENALBE, HA, HB, HC, LA, LB, LC (no SPI pins) 

	//Switch Vbb over to an SPU first.

	// Need to switch to SPU for VBB, as APU11 is currently used
	apu12set(VBB_APU_GP, APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	// In 491061 this is OOR APU, in 491071 this is RESET APU
	apu12set(OOR_APU_GP, APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	apu12set(VIO_APU_GP, APU12_FV, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	gpropenm(GPM_UP2_APU_GP, GPM_UP1_APU_GP); // APU11 is also used on DIAG but that relay (K11) isn't close
	lwait (3 MS);

	sp100set(VBB_SPU_GP, SP_FV, 0.0, SP_30V, SP_10MA );	// Spike Vbb neg, range change to 10mA
	gprclosem(GPM_UP2_SPUB_GP, GPM_UP1_SPUA_GP);
	lwait (3 MS);

	sp100set(VBB_SPU_GP, SP_FV, VBB_NOM, SP_30V, SP_100MA );
	lwait( 1 MSEC );

	if( product == A491071_5 || product == A491071_3 || product == A491071 )
	{
		//apu12set( RESETN_APU_GP, APU12_FV, DIG_HI, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
		sp100set(OOR_SPU_GP, SP_FV, DIG_HI, SP_30V, SP_100MA );
		apu12set( POK_APU_GP, APU12_FV, DIG_HI, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	}
	lwait (2 MS);

	if (product == A491061)
		;
	else
	{
		custMap.config6.b7.VLR = 0;
		serial.write (custMap.config6);
		serial.run();
	}
	lwait (1 MS);

	cbitclose(C11_APUTOLSSX_OR_SPI_IN_GP);
	cbitopen(C18_DPINDISC_OR_HX_LX_GP);
	dpinforce( "STRn", "Z", DIG_HI, DIG_LO, MS_ALL );
	dpinforce( "SDI", "Z", DIG_HI, DIG_LO, MS_ALL );
	dpinforce( "SCK", "Z", DIG_HI, DIG_LO, MS_ALL );
	lwait (3 MS);


	sp100set(OOR_SPU_GP, SP_FV, VOOR_MIN, SP_30V, SP_100MA );
	apu12set(VIO_APU_GP, APU12_FV, 3.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	lwait (1 MS);
	

	///////////////////////////////////////////////////////////////////////////////////////////
	// - Pull down resistance, when 0 < Vin < VIO, with both 3V and 5.5V VIO
	// Pins to include: ENABLE, HA, HB, HC, LA, LB, LC, SDI, SCK, STRn (this should be a pullup)
	///////////////////////////////////////////////////////////////////////////////////////////

	//////////////////////////////////////////////////////////////////////////////
	// - Pull down current, when Vin at at both VIO 
	// Pins to include at both VIO: ENABLE, HA, HB, HC, LA, LB, LC, SDI, SCK, STRn
	//////////////////////////////////////////////////////////////////////////////

	// A. VIO at 3V

	
	
	//////////////////////////////////////
	//	                           H H H
	//	                           A B C
	//	                           |L|L|L
	//							   |A|B|C
	dpinforce("GATE_CONTROL_ALL", "------", DIG_HI, DIG_LO, MS_ALL );	//turn HA off

	//////////////////////////////////////////
	// Pull down resistance when 0 < Vin < VIO
	apu12set(ENABLE_APU_GP, APU12_OFF, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );

	if( product == A491061 )
	{
		dpinforce( "Enable", "Z", DIG_HI, DIG_LO, MS_ALL );
	}
	else
	{
		gprclosem(GPM_UP3_APU_GP);
		cbitclose (C18_DPINDISC_OR_ENABLE_GP);
		lwait (3 MS);

		apu12set( RESETN_APU_GP, APU12_OFF, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
		apu12set( POK_APU_GP, APU12_OFF, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
		dpinforce( "Enable", "Z", DIG_HI, DIG_LO, MS_ALL );
	}

	// 1.0V should be above ENABLE threshold
	double dVForced1 = 2.0;
	apu12set(LOGICI_APU_GP, APU12_FV, dVForced1, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );

	if( product == A491071_5 || product == A491071_3 || product == A491071 )
	{
		//apu12set( RESETN_APU_GP, APU12_FV, DIG_HI, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
		sp100set(OOR_SPU_GP, SP_FV, DIG_HI, SP_30V, SP_100MA );
		apu12set( POK_APU_GP, APU12_FV, DIG_HI, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	}
	lwait (2 MS);

	RESULTS_STR	rsAllPin1V	[NUM_SITES*10];
	Results(apu12mi(LOGICI_APU_GP, APU12_MI_10X, 32, 10.0 ), rsAllPin1V, NUM_SITES*10, 1E3, 20.1); // Assuming 100 uA range is sufficient

	RESULTS_STR	rsRSTn1V	[NUM_SITES];
	RESULTS_STR	rsPOK1V	[NUM_SITES];
	if( product == A491071_5 || product == A491071_3 || product == A491071 )
	{
		//apu12set( RESETN_APU_GP, APU12_FV, dVForced1+1.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
		
		// UP1 is on OOR in 106, RESET in 107
		sp100set(OOR_SPU_GP, SP_FV, dVForced1, SP_30V, SP_100MA );
		apu12set( POK_APU_GP, APU12_FV, dVForced1, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
		lwait (2 MS);
		Results(sp100mi(OOR_SPU_GP, SP_MV_1X, SP_MI_10X, 32 , 10.0 ), rsRSTn1V, NUM_SITES, 1E3, 20.1); // Assuming 100 uA range is sufficient
		Results(apu12mi(POK_APU_GP, APU12_MI_10X, 32, 10.0 ), rsPOK1V, NUM_SITES, 1E3, 20.1); // Assuming 100 uA range is sufficient

	}
	lwait (2 MS);

	double dVForced2 = 2.5;
	apu12set(LOGICI_APU_GP, APU12_FV, dVForced2, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	lwait (2 MS);

	RESULTS_STR	rsAllPin2V	[NUM_SITES*10];
	Results(apu12mi(LOGICI_APU_GP, APU12_MI_10X, 32, 10.0 ), rsAllPin2V, NUM_SITES*10, 1E3, 41.1); // Assuming 100 uA range is sufficient

	RESULTS_STR	rsRSTn2V	[NUM_SITES];
	RESULTS_STR	rsPOK2V	[NUM_SITES];
	if( product == A491071_5 || product == A491071_3 || product == A491071 )
	{
		// UP1 is on OOR in 106, RESET in 107
		sp100set(OOR_SPU_GP, SP_FV, dVForced2, SP_30V, SP_100MA );
		apu12set( POK_APU_GP, APU12_FV, dVForced2, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
		lwait (2 MS);
		Results(sp100mi(OOR_SPU_GP, SP_MV_1X, SP_MI_10X, 32 , 10.0 ), rsRSTn2V, NUM_SITES, 1E3, 20.1); // Assuming 100 uA range is sufficient
		Results(apu12mi(POK_APU_GP, APU12_MI_10X, 32, 10.0 ), rsPOK2V, NUM_SITES, 1E3, 20.1); // Assuming 100 uA range is sufficient

	}
	lwait (2 MS);

	// Because!
	double dEnablePullDownRes3V1	[NUM_SITES];
	double dHAPullDownRes3V1		[NUM_SITES];
	double dHBPullDownRes3V1		[NUM_SITES];
	double dHCPullDownRes3V1		[NUM_SITES];
	double dLAPullDownRes3V1		[NUM_SITES];
	double dLBPullDownRes3V1		[NUM_SITES];
	double dLCPullDownRes3V1		[NUM_SITES];
	double dSDIPullDownRes3V1		[NUM_SITES];
	double dSCKPullDownRes3V1		[NUM_SITES];
	double dSTRnPullUpRes3V1		[NUM_SITES];

	double dEnablePullDownRes3V2	[NUM_SITES];
	double dHAPullDownRes3V2		[NUM_SITES];
	double dHBPullDownRes3V2		[NUM_SITES];
	double dHCPullDownRes3V2		[NUM_SITES];
	double dLAPullDownRes3V2		[NUM_SITES];
	double dLBPullDownRes3V2		[NUM_SITES];
	double dLCPullDownRes3V2		[NUM_SITES];
	double dSDIPullDownRes3V2		[NUM_SITES];
	double dSCKPullDownRes3V2		[NUM_SITES];
	double dSTRnPullUpRes3V2		[NUM_SITES];

	double dRSTnPullDownRes3V1		[NUM_SITES];
	double dPOKPullDownRes3V1		[NUM_SITES];
	double dRSTnPullDownRes3V2		[NUM_SITES];
	double dPOKPullDownRes3V2		[NUM_SITES];

	int site;

	FOR_EACH_SITE(site)
	{
		dEnablePullDownRes3V1	[site] = 1E3*(dVForced1/rsAllPin1V[site*10 + 0].value);

		dHAPullDownRes3V1		[site] = 1E3*(dVForced1/rsAllPin1V[site*10 + 1].value);
		dHBPullDownRes3V1		[site] = 1E3*(dVForced1/rsAllPin1V[site*10 + 2].value);
		dHCPullDownRes3V1		[site] = 1E3*(dVForced1/rsAllPin1V[site*10 + 3].value);

		dLAPullDownRes3V1		[site] = 1E3*(dVForced1/rsAllPin1V[site*10 + 4].value);
		dLBPullDownRes3V1		[site] = 1E3*(dVForced1/rsAllPin1V[site*10 + 5].value);
		dLCPullDownRes3V1		[site] = 1E3*(dVForced1/rsAllPin1V[site*10 + 6].value);

		dSDIPullDownRes3V1	[site] = 1E3*(dVForced1/rsAllPin1V[site*10 + 7].value);
		dSCKPullDownRes3V1	[site] = 1E3*(dVForced1/rsAllPin1V[site*10 + 8].value);

		if( product == A491061 )
			dSTRnPullUpRes3V1	[site]= -1E3*(3.0 - dVForced1)/rsAllPin1V[site*10 + 9].value;
		else
			dSTRnPullUpRes3V1	[site]= -1E3*(3.3 - dVForced1)/rsAllPin1V[site*10 + 9].value;


		dEnablePullDownRes3V2	[site] = 1E3*(dVForced2/rsAllPin2V[site*10 + 0].value);

		dHAPullDownRes3V2		[site] = 1E3*(dVForced2/rsAllPin2V[site*10 + 1].value);
		dHBPullDownRes3V2		[site] = 1E3*(dVForced2/rsAllPin2V[site*10 + 2].value);
		dHCPullDownRes3V2		[site] = 1E3*(dVForced2/rsAllPin2V[site*10 + 3].value);

		dLAPullDownRes3V2		[site] = 1E3*(dVForced2/rsAllPin2V[site*10 + 4].value);
		dLBPullDownRes3V2		[site] = 1E3*(dVForced2/rsAllPin2V[site*10 + 5].value);
		dLCPullDownRes3V2		[site] = 1E3*(dVForced2/rsAllPin2V[site*10 + 6].value);

		dSDIPullDownRes3V2	[site] = 1E3*(dVForced2/rsAllPin2V[site*10 + 7].value);
		dSCKPullDownRes3V2	[site] = 1E3*(dVForced2/rsAllPin2V[site*10 + 8].value);

		if( product == A491061 )
			dSTRnPullUpRes3V2	[site]= -1E3*(3.0 - dVForced2)/rsAllPin2V[site*10 + 9].value;
		else
			dSTRnPullUpRes3V2	[site]= -1E3*(3.3 - dVForced2)/rsAllPin2V[site*10 + 9].value;

		if (product == A491071_5 || product == A491071_3 || product == A491071)
		{
			dRSTnPullDownRes3V1		[site] = 1E3*(dVForced1/rsRSTn1V[site].value);
			dRSTnPullDownRes3V2		[site] = 1E3*(dVForced2/rsRSTn2V[site].value);
			dPOKPullDownRes3V1		[site] = 1E3*(dVForced1/rsPOK1V[site].value);
			dPOKPullDownRes3V2		[site] = 1E3*(dVForced2/rsPOK2V[site].value);
		}

	}

	////////////////////////////////////
	// Pull down current, when Vin at 3V

	if (product == A491061)
		apu12set(LOGICI_APU_GP, APU12_FV, 3.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	else
		apu12set(LOGICI_APU_GP, APU12_FV, 3.3, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	lwait (2 MS);

	Results(apu12mi(LOGICI_APU_GP, APU12_MI_10X, 32, 10.0 ), rsAllPin2V, NUM_SITES*10, 1E3, 62.4); // Assuming 100 uA range is sufficient

	if( product == A491071_5 || product == A491071_3 || product == A491071)
	{
		// UP1 is on OOR in 106, RESET in 107
		sp100set(OOR_SPU_GP, SP_FV, 3.3, SP_30V, SP_100MA );
		apu12set( POK_APU_GP, APU12_FV, 3.3, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
		lwait (2 MS);
		Results(sp100mi(OOR_SPU_GP, SP_MV_1X, SP_MI_10X, 32 , 10.0 ), rsRSTn2V, NUM_SITES, 1E3, 20.1); // Assuming 100 uA range is sufficient
		Results(apu12mi(POK_APU_GP, APU12_MI_10X, 32, 10.0 ), rsPOK2V, NUM_SITES, 1E3, 20.1); // Assuming 100 uA range is sufficient

	}
	lwait (2 MS);

	double dEnablePullDownCur3V	[NUM_SITES];
	double dHAPullDownCur3V		[NUM_SITES];
	double dHBPullDownCur3V		[NUM_SITES];
	double dHCPullDownCur3V		[NUM_SITES];
	double dLAPullDownCur3V		[NUM_SITES];
	double dLBPullDownCur3V		[NUM_SITES];
	double dLCPullDownCur3V		[NUM_SITES];
	double dSDIPullDownCur3V	[NUM_SITES];
	double dSCKPullDownCur3V	[NUM_SITES];
	double dSTRnPullUpCur3V		[NUM_SITES];

	double dPOKPullDownCur3V	[NUM_SITES];
	double dRSTnPullDownCur3V		[NUM_SITES];

	FOR_EACH_SITE(site)
	{
		dEnablePullDownCur3V	[site] = rsAllPin2V[site*10 + 0].value;

		dHAPullDownCur3V		[site] = rsAllPin2V[site*10 + 1].value;
		dHBPullDownCur3V		[site] = rsAllPin2V[site*10 + 2].value;
		dHCPullDownCur3V		[site] = rsAllPin2V[site*10 + 3].value;

		dLAPullDownCur3V		[site] = rsAllPin2V[site*10 + 4].value;
		dLBPullDownCur3V		[site] = rsAllPin2V[site*10 + 5].value;
		dLCPullDownCur3V		[site] = rsAllPin2V[site*10 + 6].value;

		dSDIPullDownCur3V		[site] = rsAllPin2V[site*10 + 7].value;
		dSCKPullDownCur3V		[site] = rsAllPin2V[site*10 + 8].value;

		dSTRnPullUpCur3V		[site]= rsAllPin2V[site*10 + 9].value;

		if (product == A491071_5 || product == A491071_3 || product == A491071)
		{
			dRSTnPullDownCur3V		[site] = rsRSTn2V[site].value;
			dPOKPullDownCur3V		[site] = rsPOK2V[site].value;
		}
	}

	// 0V current, for the STRn pin
	apu12set(STRN_APU_GP, APU12_FV, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	lwait (2 MS);

	RESULTS_STR	rsISTRn0V	[NUM_SITES];
	Results(apu12mi(STRN_APU_GP, APU12_MI_10X, 32, 10.0 ), rsISTRn0V, NUM_SITES, 1, 0.13);


	//B. VIO at 5.5V
	if (product == A491061)
		apu12set(VIO_APU_GP, APU12_FV, 5.5, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	else
	{
		apu12set(LOGICI_APU_GP, APU12_FI, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
		lwait (2 MS);

		cbitopen(C11_APUTOLSSX_OR_SPI_IN_GP);
		lwait (3 MS);

		custMap.config6.b7.VLR = 1;
		serial.write (custMap.config6);
		serial.run();

		cbitclose(C11_APUTOLSSX_OR_SPI_IN_GP);
		lwait (3 MS);
	}
	lwait (1 MS);

	//////////////////////////////////////////
	// Pull down resistance when 0 < Vin < VIO

	dVForced1 = 2;
	apu12set(LOGICI_APU_GP, APU12_FV, dVForced1, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	lwait (2 MS);

	Results(apu12mi(LOGICI_APU_GP, APU12_MI_10X, 32, 10.0 ), rsAllPin1V, NUM_SITES*10, 1E3, 38.1); // Assuming 100 uA range is sufficient

	if( product == A491071_5 || product == A491071_3 || product == A491071 )
	{
		// UP1 is on OOR in 106, RESET in 107
		sp100set(OOR_SPU_GP, SP_FV, dVForced1, SP_30V, SP_100MA );
		apu12set( POK_APU_GP, APU12_FV, dVForced1, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
		lwait (2 MS);
		Results(sp100mi(OOR_SPU_GP, SP_MV_1X, SP_MI_10X, 32 , 10.0 ), rsRSTn1V, NUM_SITES, 1E3, 20.1); // Assuming 100 uA range is sufficient
		Results(apu12mi(POK_APU_GP, APU12_MI_10X, 32, 10.0 ), rsPOK1V, NUM_SITES, 1E3, 20.1); // Assuming 100 uA range is sufficient

	}
	lwait (2 MS);

	dVForced2 = 4;

	apu12set(LOGICI_APU_GP, APU12_FV, dVForced2, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	lwait (2 MS);

	Results(apu12mi(LOGICI_APU_GP, APU12_MI_10X, 32, 10.0 ), rsAllPin2V, NUM_SITES*10, 1E3, 79.2); // Assuming 100 uA range is sufficient

	if( product == A491071_5 || product == A491071_3 || product == A491071 )
	{
		// UP1 is on OOR in 106, RESET in 107
		sp100set(OOR_SPU_GP, SP_FV, 3.3, SP_30V, SP_100MA );
		apu12set( POK_APU_GP, APU12_FV, 3.3, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
		lwait (2 MS);
		Results(sp100mi(OOR_SPU_GP, SP_MV_1X, SP_MI_10X, 32 , 10.0 ), rsRSTn2V, NUM_SITES, 1E3, 20.1); // Assuming 100 uA range is sufficient
		Results(apu12mi(POK_APU_GP, APU12_MI_10X, 32, 10.0 ), rsPOK2V, NUM_SITES, 1E3, 20.1); // Assuming 100 uA range is sufficient

	}
	lwait (2 MS);

	double dEnablePullDownRes5p5V1	[NUM_SITES];
	double dHAPullDownRes5p5V1		[NUM_SITES];
	double dHBPullDownRes5p5V1		[NUM_SITES];
	double dHCPullDownRes5p5V1		[NUM_SITES];
	double dLAPullDownRes5p5V1		[NUM_SITES];
	double dLBPullDownRes5p5V1		[NUM_SITES];
	double dLCPullDownRes5p5V1		[NUM_SITES];
	double dSDIPullDownRes5p5V1		[NUM_SITES];
	double dSCKPullDownRes5p5V1		[NUM_SITES];
	double dSTRnPullUpRes5p5V1		[NUM_SITES];

	double dEnablePullDownRes5p5V2	[NUM_SITES];
	double dHAPullDownRes5p5V2		[NUM_SITES];
	double dHBPullDownRes5p5V2		[NUM_SITES];
	double dHCPullDownRes5p5V2		[NUM_SITES];
	double dLAPullDownRes5p5V2		[NUM_SITES];
	double dLBPullDownRes5p5V2		[NUM_SITES];
	double dLCPullDownRes5p5V2		[NUM_SITES];
	double dSDIPullDownRes5p5V2		[NUM_SITES];
	double dSCKPullDownRes5p5V2		[NUM_SITES];
	double dSTRnPullUpRes5p5V2		[NUM_SITES];

	double dRSTnPullDownRes5p5V1	[NUM_SITES];
	double dPOKPullDownRes5p5V1		[NUM_SITES];
	double dRSTnPullDownRes5p5V2	[NUM_SITES];
	double dPOKPullDownRes5p5V2		[NUM_SITES];


	FOR_EACH_SITE(site)
	{
		dEnablePullDownRes5p5V1	[site] = 1E3*(dVForced1/rsAllPin1V[site*10 + 0].value);

		dHAPullDownRes5p5V1		[site] = 1E3*(dVForced1/rsAllPin1V[site*10 + 1].value);
		dHBPullDownRes5p5V1		[site] = 1E3*(dVForced1/rsAllPin1V[site*10 + 2].value);
		dHCPullDownRes5p5V1		[site] = 1E3*(dVForced1/rsAllPin1V[site*10 + 3].value);

		dLAPullDownRes5p5V1		[site] = 1E3*(dVForced1/rsAllPin1V[site*10 + 4].value);
		dLBPullDownRes5p5V1		[site] = 1E3*(dVForced1/rsAllPin1V[site*10 + 5].value);
		dLCPullDownRes5p5V1		[site] = 1E3*(dVForced1/rsAllPin1V[site*10 + 6].value);

		dSDIPullDownRes5p5V1	[site] = 1E3*(dVForced1/rsAllPin1V[site*10 + 7].value);
		dSCKPullDownRes5p5V1	[site] = 1E3*(dVForced1/rsAllPin1V[site*10 + 8].value);

		if( product == A491061 )
			dSTRnPullUpRes5p5V1	[site]= -1E3*(5.5 - dVForced1)/rsAllPin1V[site*10 + 9].value;
		else
			dSTRnPullUpRes5p5V1	[site]= -1E3*(5.0 - dVForced1)/rsAllPin1V[site*10 + 9].value;

		dEnablePullDownRes5p5V2	[site] = 1E3*(dVForced2/rsAllPin2V[site*10 + 0].value);

		dHAPullDownRes5p5V2		[site] = 1E3*(dVForced2/rsAllPin2V[site*10 + 1].value);
		dHBPullDownRes5p5V2		[site] = 1E3*(dVForced2/rsAllPin2V[site*10 + 2].value);
		dHCPullDownRes5p5V2		[site] = 1E3*(dVForced2/rsAllPin2V[site*10 + 3].value);

		dLAPullDownRes5p5V2		[site] = 1E3*(dVForced2/rsAllPin2V[site*10 + 4].value);
		dLBPullDownRes5p5V2		[site] = 1E3*(dVForced2/rsAllPin2V[site*10 + 5].value);
		dLCPullDownRes5p5V2		[site] = 1E3*(dVForced2/rsAllPin2V[site*10 + 6].value);

		dSDIPullDownRes5p5V2	[site] = 1E3*(dVForced2/rsAllPin2V[site*10 + 7].value);
		dSCKPullDownRes5p5V2	[site] = 1E3*(dVForced2/rsAllPin2V[site*10 + 8].value);

		if( product == A491061 )
			dSTRnPullUpRes5p5V2	[site]= -1E3*(5.5 - dVForced2)/rsAllPin2V[site*10 + 9].value;
		else
			dSTRnPullUpRes5p5V2	[site]= -1E3*(5.0 - dVForced2)/rsAllPin2V[site*10 + 9].value;

		if (product == A491071_5 || product == A491071_3 || product == A491071)
		{
			dRSTnPullDownRes5p5V1		[site] = 1E3*(dVForced1/rsRSTn1V[site].value);
			dRSTnPullDownRes5p5V2		[site] = 1E3*(dVForced2/rsRSTn2V[site].value);
			dPOKPullDownRes5p5V1		[site] = 1E3*(dVForced1/rsPOK1V[site].value);
			dPOKPullDownRes5p5V2		[site] = 1E3*(dVForced2/rsPOK2V[site].value);
		}

	}

	//////////////////////////////////////
	// Pull down current, when Vin at 5.5V

	if (product == A491061)
		apu12set(LOGICI_APU_GP, APU12_FV, 5.5, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	else
		apu12set(LOGICI_APU_GP, APU12_FV, 5.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	lwait (2 MS);

	Results(apu12mi(LOGICI_APU_GP, APU12_MI_10X, 32, 10.0 ), rsAllPin2V, NUM_SITES*10, 1E3, 104.78); // Assuming 100 uA range is sufficient

	if( product == A491071_5 || product == A491071_3 || product == A491071 )
	{
		// UP1 is on OOR in 106, RESET in 107
		sp100set(OOR_SPU_GP, SP_FV, 5.0, SP_30V, SP_100MA );
		apu12set( POK_APU_GP, APU12_FV, 5.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
		lwait (2 MS);
		Results(sp100mi(OOR_SPU_GP, SP_MV_1X, SP_MI_10X, 32 , 10.0 ), rsRSTn2V, NUM_SITES, 1E3, 20.1); // Assuming 100 uA range is sufficient
		Results(apu12mi(POK_APU_GP, APU12_MI_10X, 32, 10.0 ), rsPOK2V, NUM_SITES, 1E3, 20.1); // Assuming 100 uA range is sufficient

	}
	lwait (2 MS);

	double dEnablePullDownCur5p5V	[NUM_SITES];
	double dHAPullDownCur5p5V		[NUM_SITES];
	double dHBPullDownCur5p5V		[NUM_SITES];
	double dHCPullDownCur5p5V		[NUM_SITES];
	double dLAPullDownCur5p5V		[NUM_SITES];
	double dLBPullDownCur5p5V		[NUM_SITES];
	double dLCPullDownCur5p5V		[NUM_SITES];
	double dSDIPullDownCur5p5V		[NUM_SITES];
	double dSCKPullDownCur5p5V		[NUM_SITES];
	double dSTRnPullUpCur5p5V		[NUM_SITES];

	double dPOKPullDownCur5p5V		[NUM_SITES];
	double dRSTnPullDownCur5p5V		[NUM_SITES];


	FOR_EACH_SITE(site)
	{
		dEnablePullDownCur5p5V	[site] = rsAllPin2V[site*10 + 0].value;

		dHAPullDownCur5p5V		[site] = rsAllPin2V[site*10 + 1].value;
		dHBPullDownCur5p5V		[site] = rsAllPin2V[site*10 + 2].value;
		dHCPullDownCur5p5V		[site] = rsAllPin2V[site*10 + 3].value;

		dLAPullDownCur5p5V		[site] = rsAllPin2V[site*10 + 4].value;
		dLBPullDownCur5p5V		[site] = rsAllPin2V[site*10 + 5].value;
		dLCPullDownCur5p5V		[site] = rsAllPin2V[site*10 + 6].value;

		dSDIPullDownCur5p5V		[site] = rsAllPin2V[site*10 + 7].value;
		dSCKPullDownCur5p5V		[site] = rsAllPin2V[site*10 + 8].value;

		dSTRnPullUpCur5p5V		[site]= rsAllPin2V[site*10 + 9].value;

		if (product == A491071_5 || product == A491071_3 || product == A491071)
		{
			dRSTnPullDownCur5p5V		[site] = rsRSTn2V[site].value;
			dPOKPullDownCur5p5V		[site] = rsPOK2V[site].value;
		}

	}

	// - FV 0V measure current while VIO = 5.5V 
	// Pins to include: ENABLE, HA, HB, HC, LA, LB, LC, SDI, SCK, STRn (STRn needs both 3V and 5.5V VIO)

	apu12set(LOGICI_APU_GP, APU12_FV, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	lwait (2 MS);

	Results(apu12mi(LOGICI_APU_GP, APU12_MI_10X, 32, 10.0 ), rsAllPin2V, NUM_SITES*10, 1E3, 0.12); // Assuming 100 uA range is sufficient

	if( product == A491071_5 || product == A491071_3 || product == A491071 )
	{
		// UP1 is on OOR in 106, RESET in 107
		sp100set(OOR_SPU_GP, SP_FV, 0.0, SP_30V, SP_100MA );
		apu12set( POK_APU_GP, APU12_FV, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
		lwait (2 MS);
		Results(sp100mi(OOR_SPU_GP, SP_MV_1X, SP_MI_10X, 32 , 10.0 ), rsRSTn2V, NUM_SITES, 1E3, 20.1); // Assuming 100 uA range is sufficient
		Results(apu12mi(POK_APU_GP, APU12_MI_10X, 32, 10.0 ), rsPOK2V, NUM_SITES, 1E3, 20.1); // Assuming 100 uA range is sufficient

	}
	lwait (2 MS);

	double dEnableZeroVCur5p5V	[NUM_SITES];
	double dHAZeroVCur5p5V		[NUM_SITES];
	double dHBZeroVCur5p5V		[NUM_SITES];
	double dHCZeroVCur5p5V		[NUM_SITES];
	double dLAZeroVCur5p5V		[NUM_SITES];
	double dLBZeroVCur5p5V		[NUM_SITES];
	double dLCZeroVCur5p5V		[NUM_SITES];
	double dSDIZeroVCur5p5V		[NUM_SITES];
	double dSCKZeroVCur5p5V		[NUM_SITES];
	double dSTRnZeroVCur5p5V	[NUM_SITES];

	double dPOKZeroVCur5p5V		[NUM_SITES];
	double dRSTnZeroVCur5p5V	[NUM_SITES];

	FOR_EACH_SITE(site)
	{
		dEnableZeroVCur5p5V	[site] = rsAllPin2V[site*10 + 0].value;

		dHAZeroVCur5p5V		[site] = rsAllPin2V[site*10 + 1].value;
		dHBZeroVCur5p5V		[site] = rsAllPin2V[site*10 + 2].value;
		dHCZeroVCur5p5V		[site] = rsAllPin2V[site*10 + 3].value;

		dLAZeroVCur5p5V		[site] = rsAllPin2V[site*10 + 4].value;
		dLBZeroVCur5p5V		[site] = rsAllPin2V[site*10 + 5].value;
		dLCZeroVCur5p5V		[site] = rsAllPin2V[site*10 + 6].value;

		dSDIZeroVCur5p5V	[site] = rsAllPin2V[site*10 + 7].value;
		dSCKZeroVCur5p5V	[site] = rsAllPin2V[site*10 + 8].value;

		dSTRnZeroVCur5p5V	[site]= rsAllPin2V[site*10 + 9].value/1E3;

		if (product == A491071_5 || product == A491071_3 || product == A491071)
		{
			dPOKZeroVCur5p5V	[site] = rsPOK2V[site].value;
			dRSTnZeroVCur5p5V	[site] = rsRSTn2V[site].value;
		}

	}

	// Datalogging all the regular voltage results, before heading to 50V
	int ds_index_temp = DSIndex;

	FOR_EACH_SITE(site)
	{
		DSIndex = ds_index_temp;

		//Logic_Enable_Pulldown_VIO3V
		//Logic_Enable_Pulldown_VIO5p5V
		//Logic_iEnable_0V
		//Logic_iEnable_3V_VIO3V
		//Logic_iEnable_5p5V_VIO5p5V

		msLogResult(site, DSIndex++, dEnablePullDownRes3V1[site]);
		msLogResult(site, DSIndex++, dEnablePullDownRes3V2[site]);
		msLogResult(site, DSIndex++, dEnablePullDownRes5p5V1[site]);
		msLogResult(site, DSIndex++, dEnablePullDownRes5p5V2[site]);
		msLogResult(site, DSIndex++, dEnableZeroVCur5p5V[site]);
		msLogResult(site, DSIndex++, dEnablePullDownCur3V[site]);
		msLogResult(site, DSIndex++, dEnablePullDownCur5p5V[site]);

		//Logic_HA_Pulldown_VIO3V
		//Logic_HB_Pulldown_VIO3V
		//Logic_HC_Pulldown_VIO3V
		//Logic_HA_Pulldown_VIO5p5V
		//Logic_HB_Pulldown_VIO5p5V
		//Logic_HC_Pulldown_VIO5p5V
		//Logic_iHA_0V
		//Logic_iHB_0V
		//Logic_iHC_0V
		//Logic_iHA_3V_VIO3V
		//Logic_iHB_3V_VIO3V
		//Logic_iHC_3V_VIO3V
		//Logic_iHA_5p5V_VIO5p5V
		//Logic_iHB_5p5V_VIO5p5V
		//Logic_iHC_5p5V_VIO5p5V

		msLogResult(site, DSIndex++, dHAPullDownRes3V1[site]);
		msLogResult(site, DSIndex++, dHAPullDownRes3V2[site]);
		msLogResult(site, DSIndex++, dHBPullDownRes3V1[site]);
		msLogResult(site, DSIndex++, dHBPullDownRes3V2[site]);
		msLogResult(site, DSIndex++, dHCPullDownRes3V1[site]);
		msLogResult(site, DSIndex++, dHCPullDownRes3V2[site]);

		msLogResult(site, DSIndex++, dHAPullDownRes5p5V1[site]);
		msLogResult(site, DSIndex++, dHAPullDownRes5p5V2[site]);
		msLogResult(site, DSIndex++, dHBPullDownRes5p5V1[site]);
		msLogResult(site, DSIndex++, dHBPullDownRes5p5V2[site]);
		msLogResult(site, DSIndex++, dHCPullDownRes5p5V1[site]);
		msLogResult(site, DSIndex++, dHCPullDownRes5p5V2[site]);

		msLogResult(site, DSIndex++, dHAZeroVCur5p5V[site]);
		msLogResult(site, DSIndex++, dHBZeroVCur5p5V[site]);
		msLogResult(site, DSIndex++, dHCZeroVCur5p5V[site]);

		msLogResult(site, DSIndex++, dHAPullDownCur3V[site]);
		msLogResult(site, DSIndex++, dHBPullDownCur3V[site]);
		msLogResult(site, DSIndex++, dHCPullDownCur3V[site]);

		msLogResult(site, DSIndex++, dHAPullDownCur5p5V[site]);
		msLogResult(site, DSIndex++, dHBPullDownCur5p5V[site]);
		msLogResult(site, DSIndex++, dHCPullDownCur5p5V[site]);

		//Logic_LA_Pulldown_VIO3V
		//Logic_LB_Pulldown_VIO3V
		//Logic_LC_Pulldown_VIO3V
		//Logic_LA_Pulldown_VIO5p5V
		//Logic_LB_Pulldown_VIO5p5V
		//Logic_LC_Pulldown_VIO5p5V
		//Logic_iLA_0V
		//Logic_iLB_0V
		//Logic_iLC_0V
		//Logic_iLA_3V_VIO3V
		//Logic_iLB_3V_VIO3V
		//Logic_iLC_3V_VIO3V
		//Logic_iLA_5p5V_VIO5p5V
		//Logic_iLB_5p5V_VIO5p5V
		//Logic_iLC_5p5V_VIO5p5V

		msLogResult(site, DSIndex++, dLAPullDownRes3V1[site]);
		msLogResult(site, DSIndex++, dLAPullDownRes3V2[site]);
		msLogResult(site, DSIndex++, dLBPullDownRes3V1[site]);
		msLogResult(site, DSIndex++, dLBPullDownRes3V2[site]);
		msLogResult(site, DSIndex++, dLCPullDownRes3V1[site]);
		msLogResult(site, DSIndex++, dLCPullDownRes3V2[site]);

		msLogResult(site, DSIndex++, dLAPullDownRes5p5V1[site]);
		msLogResult(site, DSIndex++, dLAPullDownRes5p5V2[site]);
		msLogResult(site, DSIndex++, dLBPullDownRes5p5V1[site]);
		msLogResult(site, DSIndex++, dLBPullDownRes5p5V2[site]);
		msLogResult(site, DSIndex++, dLCPullDownRes5p5V1[site]);
		msLogResult(site, DSIndex++, dLCPullDownRes5p5V2[site]);

		msLogResult(site, DSIndex++, dLAZeroVCur5p5V[site]);
		msLogResult(site, DSIndex++, dLBZeroVCur5p5V[site]);
		msLogResult(site, DSIndex++, dLCZeroVCur5p5V[site]);

		msLogResult(site, DSIndex++, dLAPullDownCur3V[site]);
		msLogResult(site, DSIndex++, dLBPullDownCur3V[site]);
		msLogResult(site, DSIndex++, dLCPullDownCur3V[site]);

		msLogResult(site, DSIndex++, dLAPullDownCur5p5V[site]);
		msLogResult(site, DSIndex++, dLBPullDownCur5p5V[site]);
		msLogResult(site, DSIndex++, dLCPullDownCur5p5V[site]);

		//Logic_SDI_Pulldown_VIO3V
		//Logic_SCK_Pulldown_VIO3V
		//Logic_SDI_Pulldown_VIO5p5V
		//Logic_SCK_Pulldown_VIO5p5V
		//Logic_iSDI_0V
		//Logic_iSDI_3V_VIO3V
		//Logic_iSDI_5p5V_VIO5p5V
		//Logic_iSCK_0V
		//Logic_iSCK_3V_VIO3V
		//Logic_iSCK_5p5V_VIO5p5V

		msLogResult(site, DSIndex++, dSDIPullDownRes3V1[site]);
		msLogResult(site, DSIndex++, dSDIPullDownRes3V2[site]);
		msLogResult(site, DSIndex++, dSCKPullDownRes3V1[site]);
		msLogResult(site, DSIndex++, dSCKPullDownRes3V2[site]);

		msLogResult(site, DSIndex++, dSDIPullDownRes5p5V1[site]);
		msLogResult(site, DSIndex++, dSDIPullDownRes5p5V2[site]);
		msLogResult(site, DSIndex++, dSCKPullDownRes5p5V1[site]);
		msLogResult(site, DSIndex++, dSCKPullDownRes5p5V2[site]);

		msLogResult(site, DSIndex++, dSDIZeroVCur5p5V[site]);
		msLogResult(site, DSIndex++, dSDIPullDownCur3V[site]);
		msLogResult(site, DSIndex++, dSDIPullDownCur5p5V[site]);

		msLogResult(site, DSIndex++, dSCKZeroVCur5p5V[site]);
		msLogResult(site, DSIndex++, dSCKPullDownCur3V[site]);
		msLogResult(site, DSIndex++, dSCKPullDownCur5p5V[site]);

		//Logic_STRn_Pullup_VIO3V
		//Logic_STRn_Pullup_VIO5p5V
		//Logic_iSTRn_0V_VIO3V
		//Logic_iSTRn_0V_VIO5p5V
		//Logic_iSTRn_3V_VIO3V
		//Logic_iSTRn_5p5V_VIO5p5V

		msLogResult(site, DSIndex++, dSTRnPullUpRes3V1[site]);
		msLogResult(site, DSIndex++, dSTRnPullUpRes3V2[site]);
		msLogResult(site, DSIndex++, dSTRnPullUpRes5p5V1[site]);
		msLogResult(site, DSIndex++, dSTRnPullUpRes5p5V2[site]);

		msLogResult(site, DSIndex++, rsISTRn0V[site].value);
		msLogResult(site, DSIndex++, dSTRnZeroVCur5p5V[site]);

		msLogResult(site, DSIndex++, dSTRnPullUpCur3V[site]);
		msLogResult(site, DSIndex++, dSTRnPullUpCur5p5V[site]);

		if (product == A491071_5 || product == A491071_3 || product == A491071)
		{
			msLogResult(site, DSIndex++, dRSTnPullDownRes3V1[site]);
			msLogResult(site, DSIndex++, dRSTnPullDownRes3V2[site]);
			msLogResult(site, DSIndex++, dRSTnPullDownCur3V[site]);

			msLogResult(site, DSIndex++, dRSTnPullDownRes5p5V1[site]);
			msLogResult(site, DSIndex++, dRSTnPullDownRes5p5V2[site]);
			msLogResult(site, DSIndex++, dRSTnPullDownCur5p5V[site]);

			msLogResult(site, DSIndex++, dRSTnZeroVCur5p5V[site]);


			msLogResult(site, DSIndex++, dPOKPullDownRes3V1[site]);
			msLogResult(site, DSIndex++, dPOKPullDownRes3V2[site]);
			msLogResult(site, DSIndex++, dPOKPullDownCur3V[site]);

			msLogResult(site, DSIndex++, dPOKPullDownRes5p5V1[site]);
			msLogResult(site, DSIndex++, dPOKPullDownRes5p5V2[site]);
			msLogResult(site, DSIndex++, dPOKPullDownCur5p5V[site]);

			msLogResult(site, DSIndex++, dPOKZeroVCur5p5V[site]);
		}
		else
			DSIndex += 14;

	}

	// Now the fun part, 50V current

	//apu12set(LOGICI_APU_GP, APU12_FI, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	apu12set(LOGICI_APU_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );

	if( product == A491071_5 || product == A491071_3 || product == A491071 )
	{
		// UP1 is on OOR in 106, RESET in 107
		sp100set(OOR_SPU_GP, SP_FV, DIG_HI, SP_30V, SP_100MA );
		apu12set( POK_APU_GP, APU12_FV, DIG_HI, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	}
	lwait (2 MS);


	// SPI port cannot handle 50V so let them go
	// By opening K11, disconnect APU0 from STRn, APU1 from SCK, APU2 from SDI
	// APU11 is disconnected as K13 remaining open, APU10 was not in use in 49106 (RESETn)
	cbitopen(C11_APUTOLSSX_OR_SPI_IN_GP, C12_DIAGTOAPU_OR_DPIN_GP);
	cbitclose(C18_DPINDISC_OR_HX_LX_GP);
	lwait (3 MS);


	// APUs doing the 50Vs are APU3 (Enable), APU4 (HA), APU6 (HB), APU8 (HC), APU5 (LA),  APU7 (LB), and APU9 (LC)
	// Will now stack APU0 though 11 with MPU88/89/90/91
	gpropenm(GPM31_MPU88AL_PGND_MPU88ALDIF_GP, GPM32_MPU89BL_PGND_MPU89BLDIF_GP);
		
	if (product == A491071_5 || product == A491071_3 || product == A491071)
	{
		gpropenm(GPM_UP1_APU_GP); // make sure the MPU low side goes to GND
		apu12set(RESETN_APU_GP, APU12_OFF, 0.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
		//dpinforce("RESETn", "1", DIG_HI, DIG_LO, MS_ALL );

	}
	cbitclose(C4_APUREFTOGND_OR_MPU_USRBIT_S1);
	cbitopen(C18_DPINDISC_OR_HX_LX_GP);
	lwait (3 MS);



	apu12set(HXLXEN_APU_GP, APU12_FV, 0.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
	mpuset(MPU_MPU_GP, MPU_FV_HI_CHAN, MPU_120V_4MA, 12.34, 0.004, -0.004 );
	lwait (1 MS);

	mpuset(MPU_MPU_GP, MPU_FV_HI_CHAN, MPU_120V_4MA, 30.0, 0.001, -0.001 );
	lwait (3 MS);

	// Sanity check, is every pin OK at 30V?
	RESULTS_STR	rsILeak30V [(NUM_SITES*7)];
	Results(apu12mi(HXLXEN_APU_GP, APU12_MI_1X, 32, 10.0 ), rsILeak30V, NUM_SITES*7, 1E3, 115.4); // Assuming 100 uA range is sufficient

	// Now that we move on to 50V
	mpuset(MPU_MPU_GP, MPU_FV_HI_CHAN, MPU_120V_4MA, 50.0, 0.001, -0.001 );
	lwait (3 MS);

	RESULTS_STR	rsILeak50V [(NUM_SITES*7)];
	Results(apu12mi(HXLXEN_APU_GP, APU12_MI_1X, 32, 10.0 ), rsILeak50V, NUM_SITES*7, 1E3, 123.1); // Assuming 100 uA range is sufficient

	// Need a bit of time to discharge all the pins
	mpuset(MPU_MPU_GP, MPU_FV_HI_CHAN, MPU_120V_4MA, 0.0, 0.001, -0.001 );
	lwait (5 MS);

	mpuset(MPU_MPU_GP, MPU_OFF, MPU_120V_4MA, 0.0, 0.001, -0.001 );
	apu12set(HXLXEN_APU_GP, APU12_OFF, 0.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );


	// Now do the RESETn and the POK pins
	RESULTS_STR	rsILeakPOK50V		[NUM_SITES];
	RESULTS_STR	rsILeakRESETn50V	[NUM_SITES];

	if (product == A491071_5 || product == A491071_3 || product == A491071)
	{
		if( location == PROBETEST )
		{
			cbitclose( C36_APUTO_CSXP_OR_CP4_CP1_TSTPNT_GP );
			cbitopen( C38_CSXP_CSXM_DISC_OR_COMMON_GP );
		}
			
		apu12set(POK_APU_GP, APU12_OFF, 0.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );

		gpropenm(GPM_UP3_APU_GP); 
		gprclosem(GPM_UP3_SPUC_GP); 
		lwait (3 MS);

		sp100set(OOR_SPU_GP, SP_FV, 50, SP_100V, SP_1MA );
		sp100set(POK_SPU_GP, SP_FV, 50, SP_100V, SP_1MA );
		lwait (5 MS);

		Results(sp100mi(OOR_SPU_GP, SP_MV_1X, SP_MI_1X, 32 , 10.0 ), rsILeakRESETn50V, NUM_SITES, 1E3, 20.1); 
		Results(sp100mi(POK_SPU_GP, SP_MV_1X, SP_MI_1X, 32 , 10.0 ), rsILeakPOK50V, NUM_SITES, 1E3, 20.1); 

		sp100set(OOR_SPU_GP, SP_FV, DIG_HI, SP_100V, SP_1MA );

		sp100set(POK_SPU_GP, SP_OFF, 0.0, SP_100V, SP_1MA );

		gprclosem(GPM_UP3_APU_GP); 
		gpropenm(GPM_UP3_SPUC_GP); 
		lwait (3 MS);

		apu12set(POK_APU_GP, APU12_FV, DIG_HI, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
		lwait (3 MS);
		
		if( location == PROBETEST )
		{
			cbitopen( C36_APUTO_CSXP_OR_CP4_CP1_TSTPNT_GP );
			cbitclose( C38_CSXP_CSXM_DISC_OR_COMMON_GP );
		}
		
	}

	cbitopen(C4_APUREFTOGND_OR_MPU_USRBIT_S1);
	cbitclose(C18_DPINDISC_OR_HX_LX_GP);

	// Temp debugging
	dpinforce( "STRn", "Z", DIG_HI, DIG_LO, MS_ALL );
	dpinforce( "SDI", "Z", DIG_HI, DIG_LO, MS_ALL );
	dpinforce( "SCK", "Z", DIG_HI, DIG_LO, MS_ALL );
	lwait (3 MS);

	// Need to switch to SPU for VBB, as APU11 is currently used
	//sp100set(VBB_SPU_GP, SP_FV, 0.0, SP_30V, SP_100MA );
	//sp100set(OOR_SPU_GP, SP_FV, 0.0, SP_30V, SP_100MA );
	//apu12set(VIO_APU_GP, APU12_FV, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	//lwait (1 MS);

	//sp100set(VBB_SPU_GP, SP_OFF, 0.0, SP_30V, SP_100MA );
	//sp100set(OOR_SPU_GP, SP_OFF, 0.0, SP_30V, SP_100MA );
	//gpropenm(GPM_UP2_SPUB_GP, GPM_UP1_SPUA_GP); 
	//gprclosem(GPM_UP2_APU_GP, GPM_UP1_APU_GP); 

	//apu12set(VBB_APU_GP, APU12_FV, VBB_NOM, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	//apu12set(OOR_APU_GP, APU12_FV, VOOR_MIN, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	//apu12set(VIO_APU_GP, APU12_FV, 3.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	//lwait (1 MS);
	
	int site_offset = 7;
	int num_values = NUM_SITES * 7;
	int index;

	for (index = 0; index < site_offset; index++)
		msLogResultAll(DSIndex++, rsILeak50V, num_values, index, site_offset);
	
	if (product == A491071_5 || product == A491071_3 || product == A491071)
	{
		msLogResultAll(DSIndex++, rsILeakRESETn50V);
		msLogResultAll(DSIndex++, rsILeakPOK50V);
	}
	else
		DSIndex += 2;

	//return( msSiteStat( MS_ALL ) ); // Return w/status
	// end of temp debugging


	// Get APU on DIAG
	cbitopen(C12_DIAGTOAPU_OR_DPIN_GP);
	cbitclose(C13_APUDISC_OR_DIAG_GP, C14_APUTOEPAD_OR_SDO_GP, C36_APUTO_CSXP_OR_CP4_CP1_TSTPNT_GP);
	lwait (3 MS);

	// switching them back to low VIO 
	if (product == A491071_5 || product == A491071_3 || product == A491071)
	{
		custMap.config6.b7.VLR = 0;
		serial.write (custMap.config6);
		serial.run();
		lwait (3 MS);
	}
	else
		apu12set(VIO_APU_GP, APU12_FV, 3.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );


	/////////////////////////////////////////////////////
	// The output side of things
	// Including SDO and DIAG
	// Leakage, output low and high voltage, etc
	/////////////////////////////////////////////////////

	// first the diag
	custMap.Cntrl.bcom.DG = 0;
	serial.write (custMap.Cntrl);

	//custMap.SOFault1.bcom.FVRU = 0;
	//serial.write( custMap.SOFault1 );
	serial.run();
	lwait (1 MS);

	dpinforce( "Enable", "1", DIG_HI, DIG_LO, MS_ALL );
	lwait(3 MSEC);

	// Using VREG UV to make DIAG go low
	apu12set(VREG_APU_GP, APU12_FV, 8.5, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	apu12set(DIAG_APU_GP, APU12_FI, 1.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	lwait (3 MS);

	RESULTS_STR	rsDIAG1mA_VIO3V	[NUM_SITES];
	Results(apu12mv(DIAG_APU_GP, 32, 10.0 ), rsDIAG1mA_VIO3V, NUM_SITES, 1.0, 0.11); 

	//Logic_DIAG_Out_Low
	msLogResultAll(DSIndex++, rsDIAG1mA_VIO3V, NUM_SITES);
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	//dpinforce( "Enable", "1", DIG_HI, DIG_LO, MS_ALL );
	apu12setcapload( VREG_APU_GP, APU12_FV, 15.5, APU12_30V, APU12_100MA, 2.2*Tramp( 7.0, 100, 2.3), APU12_PIN_TO_VI );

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
	// Cleat the registers so DIAG can go high
	serial.read( custMap.Diag0 );
	serial.read( custMap.Diag1 );
	serial.read( custMap.Diag2 );
	serial.read( custMap.Status );

//	custMap.SOFault1.frame.fields = 0;
//	serial.write( custMap.SOFault1 );

	serial.run();
	lwait (1 MS);

	apu12set(DIAG_APU_GP, APU12_FV, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	lwait (3 MS);
	
	apu12set(DIAG_APU_GP, APU12_FI, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	lwait (3 MS);

	RESULTS_STR	rsVDIAG_VIO3V	[NUM_SITES];
	Results(apu12mv(DIAG_APU_GP, 32, 10.0 ), rsVDIAG_VIO3V, NUM_SITES, 1.0, 0.11); 

	// Now do the DIAG leakage current, while DIAG is at 5.5V, VIO also at 5.5V
	if (product == A491071_5 || product == A491071_3 || product == A491071)
	{
		custMap.config6.b7.VLR = 1;
		serial.write (custMap.config6);
		serial.run();
		lwait (3 MS);
	}
	else
		apu12set(VIO_APU_GP, APU12_FV, 5.5, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );	

	if( !GetUserSwitch(CLEAR_EEPROM) )
	{
		apu12set(DIAG_APU_GP, APU12_FV, 5.5, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
		lwait (3 MS);

		RESULTS_STR	rsDIAG5p5V_VIO5p5V	[NUM_SITES];
		Results(apu12mi(DIAG_APU_GP, APU12_MI_10X, 32, 10.0 ), rsDIAG5p5V_VIO5p5V, NUM_SITES, 1E3, 0.41); // Assuming 100 uA range is sufficient	

		//Logic_DIAG_Leakage_5p5V
		msLogResultAll(DSIndex++, rsDIAG5p5V_VIO5p5V, NUM_SITES);
		if(fastBin()) return( msSiteStat( MS_ALL ) );
	}
	else
	{
		DSIndex++;
		SetSubTestNumber( SubTestNmbr[DSIndex] );
	}

	apu12set(DIAG_APU_GP, APU12_FV, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	lwait (3 MS);
	apu12set(DIAG_APU_GP, APU12_OFF, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );

	// now do the SDO

	// Set STRn to high will tristate SDO
	// Need to switch to SPU for VBB, as APU11 is currently used
	sp100set(VBB_SPU_GP, SP_FV, 0.0, SP_30V, SP_100MA );
	sp100set(OOR_SPU_GP, SP_FV, 0.0, SP_30V, SP_100MA );
	lwait (1 MS);

	sp100set(VBB_SPU_GP, SP_OFF, 0.0, SP_30V, SP_100MA );
	sp100set(OOR_SPU_GP, SP_OFF, 0.0, SP_30V, SP_100MA );
	gpropenm(GPM_UP2_SPUB_GP, GPM_UP1_SPUA_GP); 
	gprclosem(GPM_UP2_APU_GP, GPM_UP1_APU_GP); 
	cbitopen (C13_APUDISC_OR_DIAG_GP, C16_SDOTODPIN_OR_BUFFER_GP);
	//cbitclose (C15_SDOBUFFINTOSDO_OR_DPIN_GP);
	lwait (3 MS);

	apu12set(VBB_APU_GP, APU12_FV, VBB_NOM, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

	// again in 49106 this is OOR, in 49107 this is RESET
	if( product == A491061 )
		apu12set(OOR_APU_GP, APU12_FV, VOOR_MIN, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	else
		apu12set(OOR_APU_GP, APU12_FV, 5.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

	lwait (1 MS);

	// Now do the DIAG leakage current, while DIAG is at 5.5V, VIO also at 5.5V
	if (product == A491071_5 || product == A491071_3 || product == A491071)
	{
		custMap.config6.b7.VLR = 1;
		serial.write (custMap.config6);
		serial.run();
		lwait (3 MS);
	}
	else
		apu12set(VIO_APU_GP, APU12_FV, 5.5, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );	


	if( product == A491061 )
		dpinforce( "STRn", "1", 5.5, DIG_LO, MS_ALL );
	else
		dpinforce( "STRn", "1", 5.0, DIG_LO, MS_ALL );


	// Note that VIO is set at 5.5V
	apu12set(SDO_APU_GP, APU12_FV, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	lwait (1 MS);

	RESULTS_STR	rsSDO0V_VIO5p5V	[NUM_SITES];
	Results(apu12mi(SDO_APU_GP, APU12_MI_10X, 32, 10.0 ), rsSDO0V_VIO5p5V, NUM_SITES, 1E3, 0.41); // Assuming 100 uA range is sufficient

	//Logic_SDO_Leakage_0V_VIO5p5V
	msLogResultAll(DSIndex++, rsSDO0V_VIO5p5V, NUM_SITES);
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	if (product == A491061)
		apu12set(SDO_APU_GP, APU12_FV, 5.5, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	else
		apu12set(SDO_APU_GP, APU12_FV, 5.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );

	lwait (3 MS);

	RESULTS_STR	rsSDO5p5V_VIO5p5V	[NUM_SITES];
	Results(apu12mi(SDO_APU_GP, APU12_MI_10X, 32, 10.0 ), rsSDO5p5V_VIO5p5V, NUM_SITES, 1E3, 0.44); // Assuming 100 uA range is sufficient

	//Logic_SDO_Leakage_5p5V_VIO5p0V
	msLogResultAll(DSIndex++, rsSDO5p5V_VIO5p5V, NUM_SITES);
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	// Moving VIO to 3V, not to touch SDO out of setttling time concern
	if (product == A491071_5 || product == A491071_3 || product == A491071)
	{
		custMap.config6.b7.VLR = 0;
		serial.write (custMap.config6);
		serial.run();
		lwait (3 MS);
	}
	else
		apu12setcapload( VIO_APU_GP, APU12_FV, 3.0, APU12_10V, APU12_100MA, Tramp( 2.5, 100, 0.1), APU12_PIN_TO_VI );
		//apu12set(VIO_APU_GP, APU12_FV, 3.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	lwait (1 MS);

	dpinforce( "STRn", "1", DIG_HI, DIG_LO, MS_ALL );

	apu12set(SDO_APU_GP, APU12_FV, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	lwait (1 MS);

	RESULTS_STR	rsSDO0V_VIO3V	[NUM_SITES];
	Results(apu12mi(SDO_APU_GP, APU12_MI_10X, 32, 10.0 ), rsSDO0V_VIO3V, NUM_SITES, 1E3, 0.39); // Assuming 100 uA range is sufficient

	//Logic_SDO_Leakage_0V_VIO3V
	msLogResultAll(DSIndex++, rsSDO0V_VIO3V, NUM_SITES);
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	apu12set(SDO_APU_GP, APU12_FV, 3.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	lwait (3 MS);

	RESULTS_STR	rsSDO3V_VIO3V	[NUM_SITES];
	Results(apu12mi(SDO_APU_GP, APU12_MI_10X, 32, 10.0 ), rsSDO3V_VIO3V, NUM_SITES, 1E3, 0.42); // Assuming 100 uA range is sufficient

	//Logic_SDO_Leakage_3V_VIO3V
	msLogResultAll(DSIndex++, rsSDO3V_VIO3V, NUM_SITES);
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	apu12set(VBB_APU_GP, APU12_FV, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	lwait (temperature == COLD ? 10 MS : 3 MS);

	apu12set(VBB_APU_GP, APU12_FV, VBB_NOM, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	lwait (temperature == COLD ? 10 MS : 3 MS);

	// Now put SDO APU to FI mode, getting ready for the output levels
	apu12set(SDO_APU_GP, APU12_FI, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );

	// Entering testmode, forcing SDO low
	apu12set(HA_APU_GP, APU12_FV, 0.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );

	dpinforce( "STRn", "Z", DIG_HI, DIG_LO, MS_ALL );

/*	// Need to reset the device before entering test mode
	apu12set( OOR_APU_GP, APU12_STANDBY, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	apu12set( VREG_APU_GP, APU12_STANDBY, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	apu12set( VIO_APU_GP, APU12_STANDBY, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	apu12set( VBB_APU_GP, APU12_STANDBY, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	dpinforce( "Enable", "0", DIG_HI, DIG_LO, MS_ALL );

	lwait( 5 MSEC );

	dpinforce( "Enable", "1", DIG_HI, DIG_LO, MS_ALL );

	apu12set( VBB_APU_GP, APU12_STANDBY, VBB_NOM, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	apu12set( OOR_APU_GP, APU12_STANDBY, VOOR_MIN, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	apu12set( VREG_APU_GP, APU12_STANDBY, 15.5, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	apu12set( VIO_APU_GP, APU12_STANDBY, VIO_MIN, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
*/	

	if( product == A491061 )
	{
		dpinforce( "Enable", "0", DIG_HI, DIG_LO, MS_ALL );
		apu12set( VIO_APU_GP, APU12_FV, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
		apu12set(VREG_APU_GP, APU12_OFF, 15.5, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
		apu12setcapload( VBB_APU_GP, APU12_FV, 0.0, APU12_30V, APU12_100MA, Tramp( VBB_NOM, 12, 2.3), APU12_PIN_TO_VI );
		lwait( 1 MS );

		apu12setcapload( VBB_APU_GP, APU12_FV, VBB_NOM, APU12_30V, APU12_100MA, Tramp( VBB_NOM, 12, 2.3), APU12_PIN_TO_VI );
		apu12set( VIO_APU_GP, APU12_FV, VIO_MIN, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );	
		
		dpinforce( "Enable", "1", DIG_HI, DIG_LO, MS_ALL );

	}
	else
	{
		apu12set( RESETN_APU_GP, APU12_FV, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
		apu12set(VREG_APU_GP, APU12_OFF, 15.5, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
		apu12setcapload( VBB_APU_GP, APU12_FV, 0.0, APU12_30V, APU12_100MA, Tramp( VBB_NOM, 12, 2.3), APU12_PIN_TO_VI );
		lwait( 1 MS );

		apu12setcapload( VBB_APU_GP, APU12_FV, VBB_NOM, APU12_30V, APU12_100MA, Tramp( VBB_NOM, 12, 2.3), APU12_PIN_TO_VI );
		apu12set(VREG_APU_GP, APU12_FV, 15.5, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
		apu12set( RESETN_APU_GP, APU12_FV, DIG_HI, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	}
			
	lwait( 1 MS );
//	Test_Mode_Key();	// unlock the test mode registers

	lwait(temperature == COLD ? 10 MS : 3 MS );
	Test_Mode_Key();	// unlock the test mode registers
	lwait( temperature == COLD ? 10 MS : 3 MS );

	if (product == A491071_5 || product == A491071_3 || product == A491071)
	{
		custMap.config6.b7.VLR = 0;
		serial.write (custMap.config6);
		serial.run();
		lwait (3 MS);
	}

	// Put pi_enable on SDO
	tmMap.dtmux.b.tmux_sel = 17; //   pi_ha  	17	external pin	HA pin
	serial.write( tmMap.dtmux );
	serial.run();

	tmMap.dtmux.b.tmux_sel = 17; //   pi_ha  	17	external pin	HA pin
	serial.write( tmMap.dtmux );
	serial.run();
	
	dpinforce( "STRn", "Z", DIG_HI, DIG_LO, MS_ALL );
	lwait (temperature == COLD ? 10 MS : 3 MS);
	
	// Forcing 1mA into the SDO to see how high it can go
	apu12set(SDO_APU_GP, APU12_FI, 1.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	lwait (temperature == COLD ? 10 MS : 3 MS);

	//RESULTS_STR	rsSDOOutLow_VIO5p5V	[NUM_SITES];
	//Results(apu12mv(SDO_APU_GP, 32, 10.0 ), rsSDOOutLow_VIO5p5V, NUM_SITES, 1.0, 0.04); 

	RESULTS_STR	rsSDOOutLow_VIO3V	[NUM_SITES];
	Results(apu12mv(SDO_APU_GP, 32, 10.0 ), rsSDOOutLow_VIO3V, NUM_SITES, 1.0, 0.04); 

	//Logic_SDO_Out_Low
	msLogResultAll(DSIndex++, rsSDOOutLow_VIO3V, NUM_SITES);
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	apu12set(SDO_APU_GP, APU12_FI, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	apu12set(HA_APU_GP, APU12_FV, 3.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
	lwait (temperature == COLD ? 10 MS : 3 MS);

	if( product == A491071_5 || product == A491071_3 || product == A491071 )
	{
		DSIndex+=4;
		SetSubTestNumber(SubTestNmbr[DSIndex]);
	}

	// Now pull 1mA out of the SDO pin and see how low it can go
	apu12set(SDO_APU_GP, APU12_FI, -1.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );

	RESULTS_STR	rsSDOOutHigh_VIO3V	[NUM_SITES];
	Results(apu12mv(SDO_APU_GP, 32, 10.0 ), rsSDOOutHigh_VIO3V, NUM_SITES, 1.0, 3.14); 

	//Logic_SDO_Out_High_VIO3V
	msLogResultAll(DSIndex++, rsSDOOutHigh_VIO3V, NUM_SITES);
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	// Now short SDO to ground and see how much current it can pull
	apu12set(SDO_APU_GP, APU12_FV, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	lwait (temperature == COLD ? 10 MS : 3 MS);

	RESULTS_STR	rsSDOIShort_VIO3V	[NUM_SITES];
	Results(apu12mi(SDO_APU_GP, APU12_MI_1X, 32 , 10.0 ), rsSDOIShort_VIO3V, NUM_SITES, 1.0, 4.81); 

	//Logic_SDO_iShort_VIO3V
	msLogResultAll(DSIndex++, rsSDOIShort_VIO3V, NUM_SITES);
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	// Going back to 5.5V VIO
	if (product == A491071_5 || product == A491071_3 || product == A491071)
	{
		custMap.config6.b7.VLR = 1;
		serial.write (custMap.config6);
		serial.run();
		lwait (3 MS);
	}
	else
		apu12set(VIO_APU_GP, APU12_FV, 5.5, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );

	lwait (temperature == COLD ? 10 MS : 3 MS);

	// Now pull 1mA out of the SDO pin and see how low it can go
	apu12set(SDO_APU_GP, APU12_FI, -1.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	lwait (temperature == COLD ? 10 MS : 3 MS);

	RESULTS_STR	rsSDOOutHigh_VIO5p5V	[NUM_SITES];
	Results(apu12mv(SDO_APU_GP, 32, 10.0 ), rsSDOOutHigh_VIO5p5V, NUM_SITES, 1.0, 24.81); 

	//Logic_SDO_Out_High_VIO5p5V
	msLogResultAll(DSIndex++, rsSDOOutHigh_VIO5p5V, NUM_SITES);
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	// Now short SDO to ground and see how much current it can pull
	apu12set(SDO_APU_GP, APU12_FV, 0.0, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );
	lwait (temperature == COLD ? 10 MS : 3 MS);

	RESULTS_STR	rsSDOIShort_VIO5p5V	[NUM_SITES];
	Results(apu12mi(SDO_APU_GP, APU12_MI_1X, 32 , 10.0 ), rsSDOIShort_VIO5p5V, NUM_SITES, 1.0, 24.91); 

	//Logic_SDO_iShort_VIO5p5V
	msLogResultAll(DSIndex++, rsSDOIShort_VIO5p5V, NUM_SITES);
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	apu12set(SDO_APU_GP, APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	apu12set(HA_APU_GP, APU12_OFF, 0.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );

	lwait (temperature == COLD ? 10 MS : 3 MS);

	tmMap.dtmux.b.tmux_sel = 0; //   pi_ha  	17	external pin	HA pin
	serial.write( tmMap.dtmux );
	serial.run();


	cbitopen(C12_DIAGTOAPU_OR_DPIN_GP, C13_APUDISC_OR_DIAG_GP, C14_APUTOEPAD_OR_SDO_GP, C36_APUTO_CSXP_OR_CP4_CP1_TSTPNT_GP);
	cbitclose (C18_DPINDISC_OR_HX_LX_GP, C16_SDOTODPIN_OR_BUFFER_GP);

	dpinforce( "STRn", "Z", DIG_HI, DIG_LO, MS_ALL );
	dpinforce( "SDI", "Z", DIG_HI, DIG_LO, MS_ALL );
	dpinforce( "SCK", "Z", DIG_HI, DIG_LO, MS_ALL );
	lwait (temperature == COLD ? 10 MS : 3 MS);

	if( product == A491061 )
	{
		DSIndex+=4;
		SetSubTestNumber(SubTestNmbr[DSIndex]);
	}



	return( msSiteStat( MS_ALL ) ); // Return w/status
} // END_ETS_PRGFLOW_FUNC



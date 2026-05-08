#include	"includes.h"

// Test Function: WatchDog
ETS_PRGFLOW_FUNC WatchDog( int DSIndex, LPCTSTR TestLabel )
{
    //////////////////////////////////////
    // Update test numbering information
    SetTestNumber( TestNmbr[DSIndex] );
    SetSubTestNumber( SubTestNmbr[DSIndex] );
 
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

	// temp return, essentially disabling the test
//	 return( msSiteStat( MS_ALL ) ); // Return w/status

	 //  Proposed test-procedure as follows.
	 //1) POR
	 //2) Unlock test-mode
	 //2) Disable SPI Watchdog.
	 //3) Clear all faults by reading DIAG and STATUS register
	 //4) LA=1. Check GLA = HI
	 //5) Write TREG30.  Set TM_OSC_DISABLE=1.  When you do this system clock disable.  GLA should be turned off.

	if( location == PROBETEST && probe_pass != PREBAKE )
		return( msSiteStat( MS_ALL ) );

	/////////////////////////
    // Make connections

	// APU is on VBB
	// DPIN is on LA
	// SPI port is hard wired on DUT
	// Now need APU on GLA
	double dVregForced = 15.5;
	
	apu12set(VREG_APU_GP, APU12_OFF, 0, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );
	apu12setcapload( VBB_APU_GP, APU12_FV, 0.0, APU12_30V, APU12_100MA, Tramp( VBB_EEPROM, 12, 2.3), APU12_PIN_TO_VI );
	if( product == A491061 )
		apu12set( VIO_APU_GP, APU12_FV, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );

	lwait( 1 MS );

	apu12setcapload( VBB_APU_GP, APU12_FV, VBB_NOM, APU12_30V, APU12_100MA, Tramp( VBB_NOM, 12, 2.3), APU12_PIN_TO_VI );
	apu12setcapload( VREG_APU_GP, APU12_FV, dVregForced, APU12_30V, APU12_100MA, 1.5*Tramp( dVregForced, 100, 2.3), APU12_PIN_TO_VI );
	if( product == A491061 )
		apu12set( VIO_APU_GP, APU12_FV, VIO_MIN, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	
	cbitopen(C19_APUTOGLA_OR_LA_GP, C22_GLXTOAPU_HCM_OR_DPIN_GP);

    /////////////////////////
    // Apply test condition

	 //1) POR
	if( product == A491061 )
	{
		dpinforce( "Enable", "1", DIG_HI, DIG_LO, MS_ALL );
	}
	else
	{
		apu12set( RESETN_APU_GP, APU12_FV, DIG_HI, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
		apu12set( POK_APU_GP, APU12_FV, DIG_HI, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
		dpinforce( "Enable", "1", DIG_HI, DIG_LO, MS_ALL );
	}

	

	apu12set(VREG_APU_GP, APU12_FV, dVregForced, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

	//////////////////////////////////////
	//	                           H H H
	//	                           A B C
	//	                           |L|L|L
	//							   |A|B|C
	dpinforce("GATE_CONTROL_ALL", "000000", DIG_HI, DIG_LO, MS_ALL );


	 //2) Unlock test-mode
	lwait( 1 MS );
	Test_Mode_Key();	// unlock the test mode registers
	lwait( 1 MS );

	 //3) Disable SPI Watchdog.
	Disable_QnA_WD();	

	 //4) Clear all faults by reading DIAG and STATUS register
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
	serial.run();


	serial.read( custMap.Diag0 );
	serial.read( custMap.Diag1 );
	serial.read( custMap.Diag2 );
	serial.read( custMap.Status );
	serial.run();

    /////////////////////////
    // Take measurements

	//4) LA=1. Check GLA = HI
	apu12set(GLA_APU_GP, APU12_FI, 0.0, APU12_30V, APU12_1MA, APU12_PIN_TO_VI );

	//////////////////////////////////////
	//	                           H H H
	//	                           A B C
	//	                           |L|L|L
	//							   |A|B|C
	dpinforce("GATE_CONTROL_ALL", "010000", DIG_HI, DIG_LO, MS_ALL );
	lwait (1 MSEC);

	RESULTS_STR	rsVglaPreDisOSC	[NUM_SITES];
	Results(apu12mv(GLA_APU_GP, 10, 13.0), rsVglaPreDisOSC, NUM_SITES, 1.0, 12.0);

	bool bValidGlaPre [NUM_SITES] = {true, true, true, true};
	int site;
	
	FOR_EACH_SITE(site)
	{
		// if GLA is fully on then we should see its voltage really close to VREG
		if ( fabs(rsVglaPreDisOSC[site].value - dVregForced) < 0.1)
			bValidGlaPre [site] = true;
		else
			bValidGlaPre [site] = false;
	}

	 //5) Write TREG30.  Set TM_OSC_DISABLE=1.  When you do this system clock disable.  GLA should be turned off.
	tmMap.dft_test0.b.tm_osc_disable = 1;
	serial.write (tmMap.dft_test0);
	serial.run();
	lwait (1 MSEC);

	RESULTS_STR	rsVglaPostDisOSC	[NUM_SITES];
	Results(apu12mv(GLA_APU_GP, 10, 13.0), rsVglaPostDisOSC, NUM_SITES, 1.0, 0.0);

	bool bValidGlaPost [NUM_SITES] = {true, true, true, true};
	
	RESULTS_STR	rsOSCWatchOK	[NUM_SITES];
	groupgetresults(rsOSCWatchOK, NUM_SITES);

	FOR_EACH_SITE(site)
	{
		// if GLA is fully off then we should see its voltage really close to zero
		if ( fabs(rsVglaPostDisOSC[site].value) < 0.1)
			bValidGlaPost [site] = true;
		else
			bValidGlaPost [site] = false;

		rsOSCWatchOK[site].value = bValidGlaPost [site] & bValidGlaPre [site];
	}

              
    /////////////////////////
    // Clean Up Code
	//////////////////////////////////////
	//	                           H H H
	//	                           A B C
	//	                           |L|L|L
	//							   |A|B|C
	dpinforce("GATE_CONTROL_ALL", "000000", DIG_HI, DIG_LO, MS_ALL );

	if( product == A491061 )
	{
		dpinforce( "Enable", "0", DIG_HI, DIG_LO, MS_ALL );
	}
	else
	{
		apu12set( RESETN_APU_GP, APU12_FV, DIG_LO, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
		apu12set( POK_APU_GP, APU12_FV, DIG_LO, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
		dpinforce( "Enable", "0", DIG_HI, DIG_LO, MS_ALL );
	}

	apu12set(GLA_APU_GP, APU12_OFF, 0.0, APU12_30V, APU12_1MA, APU12_PIN_TO_VI );

	//cbitopen (C22_GLXTOAPU_HCM_OR_DPIN_GP);
	cbitclose(C19_APUTOGLA_OR_LA_GP, C22_GLXTOAPU_HCM_OR_DPIN_GP);
	lwait (3 MSEC);

    /////////////////////////
    // Log the results

    msLogResultAll( DSIndex++,  rsVglaPreDisOSC);
    msLogResultAll( DSIndex++,  rsVglaPostDisOSC);
    msLogResultAll( DSIndex++,  rsOSCWatchOK);


	///////////////////////////////////////////////////////////////////////////////////////////////////////////////
	// Q&A Watchdog Testing
	///////////////////////////////////////////////////////////////////////////////////////////////////////////////
	int QTMU_GP = DIG_QTMU_DIGQTMU_GP;
	RESULTS_STR	results[NUM_SITES];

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

	 //1) POR
	 //2) Unlock test-mode
	 //3) Disable SPI Watchdog.
	 //4) Clear all faults by reading DIAG and STATUS register
	 //5) LA=1
	 //6) Setup QTMU on STRn and GLA
	 //7) Enable Q&A Watchdog
	 //8) Measure time from STRn falling to GLA falling

	/////////////////////////
    // Make connections

	// APU is on VBB
	// DPIN is on LA
	// SPI port is hard wired on DUT
	// Need TMU on GLA
	
	cbitclose( C9_DPINMUXTOGLB_OR_GLA_GLC_GP );	//GLA to DPIN 13
	cbitopen( C6_DPINTOGXYDIV_OR_DIRECT_GP );	//via 50% divider

    /////////////////////////
    // Apply test condition

	 //1) POR
	dpinforce( "SPI_BUS", "1ZZ-", DIG_HI, DIG_LO );
	if( product == A491061 )
	{
		dpinforce( "Enable", "1", DIG_HI, DIG_LO, MS_ALL );
	}
	else
	{
		apu12set( RESETN_APU_GP, APU12_FV, DIG_HI, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
		apu12set( POK_APU_GP, APU12_FV, DIG_HI, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
		dpinforce( "Enable", "1", DIG_HI, DIG_LO, MS_ALL );
	}

	dVregForced = 15.5;

	apu12setcapload( VREG_APU_GP, APU12_FV, dVregForced, APU12_30V, APU12_100MA, 1.5*Tramp( dVregForced, 100, 2.3), APU12_PIN_TO_VI );

	//////////////////////////////////////
	//	                           H H H
	//	                           A B C
	//	                           |L|L|L
	//							   |A|B|C
	dpinforce("GATE_CONTROL_ALL", "000000", DIG_HI, DIG_LO, MS_ALL );


	 //2) Unlock test-mode
	lwait( 1 MS );
	Test_Mode_Key();	// unlock the test mode registers
	lwait( 1 MS );

	 //3) Disable SPI Watchdog.
	Disable_QnA_WD();	

	 //4) Clear all faults by reading DIAG and STATUS register
	custMap.Mask0.frame.fields.content = 0xFFF;	//mask all faults
	custMap.Mask1.frame.fields.content = 0xFFF; //mask all faults
	custMap.Mask2.frame.fields.content = 0xFFF; //mask all faults
	custMap.SOFault0.frame.fields.content = 0;	//do not stop on fault
	custMap.SOFault1.frame.fields.content = 0;	//do not stop on fault

	custMap.SOFault0.bcom.FWD = 1;	//stop of WD faults
	
	serial.write( custMap.Mask0 );
	serial.write( custMap.Mask1 );
	serial.write( custMap.Mask2 );
	serial.write( custMap.SOFault0 );
	serial.write( custMap.SOFault1 );
	serial.run();


	serial.read( custMap.Diag0 );
	serial.read( custMap.Diag1 );
	serial.read( custMap.Diag2 );
	serial.read( custMap.Status );
	serial.run();

    /////////////////////////
    // Take measurements

	//4) LA=1
	//////////////////////////////////////
	//	                           H H H
	//	                           A B C
	//	                           |L|L|L
	//							   |A|B|C
	dpinforce("GATE_CONTROL_ALL", "010000", DIG_HI, DIG_LO, MS_ALL );
	lwait (1 MSEC);

	//6) Setup QTMU on STRn and GLA
	qtmumode( QTMU_GP, QTMU_TIMER, QTMU_ARMOUTOFF );

	dpinrcvset("STRn",	DPIN_RCV_IO,	DIG_HI*0.8,				DIG_LO*0.2,				MS_ALL );
	dpinrcvset("GLx",	DPIN_RCV_IO,	(dVregForced/2)*0.8,	(dVregForced/2)*0.2,	MS_ALL );

	qtmustart	( QTMU_GP, "STRn",	QTMU_RCVH, QTMU_NEG, 0, QTMU_NOFILTER, 0.0 );	//ignore the first three SPI transations, trigger on the third
	qtmustop	( QTMU_GP, "GLx",	QTMU_RCVH, QTMU_NEG, 0, QTMU_NOFILTER, 0.0 );
	
	qtmuarm( QTMU_GP, "AUTO", 1, QTMU_EDGE, QTMU_POS );
	
	// Write the sequence to WDmode that will enable the WD
	// 0xA1, 0x78, 0x98
	custMap.WDmode.bcom.WDM = 0xA1;
	serial.write( custMap.WDmode );

	custMap.WDmode.bcom.WDM = 0x78;
	serial.write( custMap.WDmode );

	custMap.WDmode.bcom.WDM = 0x98;
	serial.write( custMap.WDmode );

	serial.read( custMap.QnA_WatchDog );

	serial.run();

	lwait( 1 MS );

	qtmumt( QTMU_GP, QTMU_READTIME, 100 );
	groupgetresults( results, NUM_SITES );
	msScaleDataAll( 1E-3, results, NUM_SITES );
    
    /////////////////////////
    // Clean Up Code
	//////////////////////////////////////
	//	                           H H H
	//	                           A B C
	//	                           |L|L|L
	//							   |A|B|C
	dpinforce("GATE_CONTROL_ALL", "000000", DIG_HI, DIG_LO, MS_ALL );

	if( product == A491061 )
	{
		dpinforce( "Enable", "0", DIG_HI, DIG_LO, MS_ALL );
	}
	else
	{
		apu12set( RESETN_APU_GP, APU12_FV, DIG_LO, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
		apu12set( POK_APU_GP, APU12_FV, DIG_LO, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
		dpinforce( "Enable", "0", DIG_HI, DIG_LO, MS_ALL );
	}

	cbitopen( C9_DPINMUXTOGLB_OR_GLA_GLC_GP );	
	cbitclose( C6_DPINTOGXYDIV_OR_DIRECT_GP );	
	lwait (3 MSEC);

    /////////////////////////
    // Log the results
	msLogResultAll( DSIndex++, results );



     
    return( msSiteStat( MS_ALL ) ); // Return w/status
} // END_ETS_PRGFLOW_FUNC
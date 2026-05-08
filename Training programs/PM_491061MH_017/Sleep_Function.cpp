#include		"includes.h"


// Test Function: Sleep_Function
ETS_PRGFLOW_FUNC Sleep_Function( int DSIndex, LPCTSTR TestLabel )
{
    //////////////////////////////////////
    // Update test numbering information
    SetTestNumber( TestNmbr[DSIndex] );
    SetSubTestNumber( SubTestNmbr[DSIndex] );
     
	if( location == PROBETEST && probe_pass != PREBAKE )
		return( msSiteStat( MS_ALL ) );
	
	// temp road block
	//return( msSiteStat( MS_ALL ) ); // Return w/status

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

	
	// Expecting different test methods/conditions for 49106/49107 products

	if( product == A491061 )	
	{
		/////////////////////////
		// Sleep/awake conditions
		// 1. Enable low to high while VIO high -> awake
		// 2. GTS write while VIO high/Enable low -> sleep
		// 3. Enable low to high after GTS write and VIO high -> awake
		// 4. Enable high to low after GTS write and VIO high -> sleep
		// 5. Enable low to high -> awake
		// 6. VIO high to low -> sleep


		// Since  VIO and SPI are already hookedup.
		// make sure Enable is at low
		dpinforce( "Enable", "0", DIG_HI, DIG_LO, MS_ALL );
		lwait (1 MSEC);

		custMap.config0.b6.GTS = 1;
		serial.write( custMap.config0 );
		serial.run();
		lwait (10 MSEC);

		// measure VIO for baseline
		RESULTS_STR	rsIvioBaseline	[NUM_SITES];
		Results(apu12mi(VIO_APU_GP, APU12_MI_10X, 10, 13.0 ), rsIvioBaseline, NUM_SITES, 1E3, 12.0); // expecting uA current

		msLogResultAll (DSIndex++, rsIvioBaseline);
		if(fastBin()) return( msSiteStat( MS_ALL ) );

		// 1. Enable low to high while VIO high -> awake
		dpinforce( "Enable", "1", DIG_HI, DIG_LO, MS_ALL );
		lwait (1 MSEC);

		// measure VIO for awake current
		RESULTS_STR	rsIvioAwakeRisingEnable	[NUM_SITES];
		Results(apu12mi(VIO_APU_GP, APU12_MI_1X, 10, 13.0 ), rsIvioAwakeRisingEnable, NUM_SITES, 1.0, 11.0); // now should be in mA

		msLogResultAll (DSIndex++, rsIvioAwakeRisingEnable);
		if(fastBin()) return( msSiteStat( MS_ALL ) );

		// Dropping Enable now should not put the DUT into sleep
		dpinforce( "Enable", "0", DIG_HI, DIG_LO, MS_ALL );
		lwait (1 MSEC);

		RESULTS_STR	rsIvioAwakeEnableLow	[NUM_SITES];
		Results(apu12mi(VIO_APU_GP, APU12_MI_1X, 10, 13.0 ), rsIvioAwakeEnableLow, NUM_SITES, 1.0, 11.1); // now should be in mA

		msLogResultAll (DSIndex++, rsIvioAwakeEnableLow);
		if(fastBin()) return( msSiteStat( MS_ALL ) );

		// 2. GTS write while VIO high/Enable low -> sleep
		custMap.config0.b6.GTS = 1;
		serial.write( custMap.config0 );
		serial.run();
		lwait (1 MSEC);

		RESULTS_STR	rsIvioSleepGTS	[NUM_SITES];
		Results(apu12mi(VIO_APU_GP, APU12_MI_10X, 10, 13.0 ), rsIvioSleepGTS, NUM_SITES, 1E3, 12.0); // expecting uA current

		msLogResultAll (DSIndex++, rsIvioSleepGTS);
		if(fastBin()) return( msSiteStat( MS_ALL ) );

		// 3. Enable low to high after GTS write and VIO high -> awake
		dpinforce( "Enable", "1", DIG_HI, DIG_LO, MS_ALL );
		lwait (1 MSEC);

		// measure VIO for awake current
		RESULTS_STR	rsIvioAwakeRisingEnable1	[NUM_SITES];
		Results(apu12mi(VIO_APU_GP, APU12_MI_1X, 10, 13.0 ), rsIvioAwakeRisingEnable1, NUM_SITES, 1.0, 11.0); // now should be in mA

		msLogResultAll (DSIndex++, rsIvioAwakeRisingEnable1);
		if(fastBin()) return( msSiteStat( MS_ALL ) );

		// DUT should remain awake as Enable is high
		custMap.config0.b6.GTS = 1;
		serial.write( custMap.config0 );
		serial.run();
		lwait (1 MSEC);

		RESULTS_STR	rsIvioAwakeRisingEnable2	[NUM_SITES];
		Results(apu12mi(VIO_APU_GP, APU12_MI_1X, 10, 13.0 ), rsIvioAwakeRisingEnable2, NUM_SITES, 1.0, 11.0); // now should be in mA

		msLogResultAll (DSIndex++, rsIvioAwakeRisingEnable2);
		if(fastBin()) return( msSiteStat( MS_ALL ) );

		// 4. Enable high to low after GTS write and VIO high -> sleep
		dpinforce( "Enable", "0", DIG_HI, DIG_LO, MS_ALL );
		lwait (1 MSEC);

		RESULTS_STR	rsIvioSleepEnableLow	[NUM_SITES];
		Results(apu12mi(VIO_APU_GP, APU12_MI_10X, 10, 13.0 ), rsIvioSleepEnableLow, NUM_SITES, 1E3, 12.0); // expecting uA current

		msLogResultAll (DSIndex++, rsIvioSleepEnableLow);
		if(fastBin()) return( msSiteStat( MS_ALL ) );

		// 5. Enable low to high -> awake
		dpinforce( "Enable", "1", DIG_HI, DIG_LO, MS_ALL );
		lwait (1 MSEC);

		// measure VIO for awake current
		RESULTS_STR	rsIvioAwakeRisingEnable3	[NUM_SITES];
		Results(apu12mi(VIO_APU_GP, APU12_MI_1X, 10, 13.0 ), rsIvioAwakeRisingEnable3, NUM_SITES, 1.0, 11.0); // now should be in mA

		msLogResultAll (DSIndex++, rsIvioAwakeRisingEnable3);
		if(fastBin()) return( msSiteStat( MS_ALL ) );

		// 6. VIO high to low -> sleep
		apu12set(VIO_APU_GP, APU12_FV, 1.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
		lwait (1 MSEC);
		
		RESULTS_STR	rsIvioSleepVioLow	[NUM_SITES];
		Results(apu12mi(VIO_APU_GP, APU12_MI_10X, 10, 13.0 ), rsIvioSleepVioLow, NUM_SITES, 1E3, 12.0); // expecting uA current

		msLogResultAll (DSIndex++, rsIvioSleepVioLow);
		if(fastBin()) return( msSiteStat( MS_ALL ) );

		// Clean up
		dpinforce( "Enable", "0", DIG_HI, DIG_LO, MS_ALL );
		apu12set(VIO_APU_GP, APU12_FV, 3.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
		lwait (1 MSEC);
	}
	else //49107 only has RESETn pin
	{
		// 49107 RESETn function has been tested elsewhere

		//// While the DUT is not on, set POK and Enable high 
		//// When RESETn is low, this should not turn on the part
		//apu12set( POK_APU_GP, APU12_FV, DIG_HI, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
		//dpinforce( "Enable", "1", DIG_HI, DIG_LO, MS_ALL );
		//
		//// measure VBB for baseline
		//RESULTS_STR	rsIvbbBaseline	[NUM_SITES];
		//Results(apu12mi(VBB_APU_GP, APU12_MI_10X, 10, 13.0 ), rsIvbbBaseline, NUM_SITES, -1E3, 12.0); // expecting uA current

		//apu12set( RESETN_APU_GP, APU12_FV, DIG_HI, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
		//lwait (1 MSEC);

		//RESULTS_STR	rsIvbbAwake	[NUM_SITES];
		//Results(apu12mi(VBB_APU_GP, APU12_MI_1X, 10, 13.0 ), rsIvbbAwake, NUM_SITES, 1.0, 12.0); // expecting mA current

		//
		//apu12set( POK_APU_GP, APU12_FV, DIG_LO, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
		//dpinforce( "Enable", "1", DIG_HI, DIG_LO, MS_ALL );
		//apu12set( RESETN_APU_GP, APU12_FV, DIG_LO, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
		//lwait (1 MSEC);
	}

    
    return( msSiteStat( MS_ALL ) ); // Return w/status
} // END_ETS_PRGFLOW_FUNC

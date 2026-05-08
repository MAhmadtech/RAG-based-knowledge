#include	"includes.h"

#define	SHORT_CYCLE		0

//----------------------------------------------------------------------------------------------------------//
//			Vbb							TM-REG28															//
//		-----+-----						  [7:6]	|  SWA	 |  SWB   |  SWC   | Result (plus ATB b3'1)			//
//			 |							========|========|========|========|=======================			//
//			 _							   0 0	|  OPEN	 | CLOSED |  OPEN  | "Normal"						//
//			(_) 40uA					   0 1	| CLOSED | CLOSED |  OPEN  | Diode tree to SDO				//
//			(_)							   1 0  |  OPEN  |  OPEN  | CLOSED | Vthresh (SDO -> SDI)			//
//			 |     B /            A /																		//
//			 +-----o/  o--+-------o/  o-+---+-----------------X SDO											//
//			 |            |				|	|																//
//			_|_           |		|\		|	|		TM-REG00: TMUX (plus [9:8] = 11 for digital test mux)	//
//			\ /			  |	  --+ >-----+	|	  +- [7:1]	| Signal on SDO									//
//			-+-			  |		|/			|	 /	========|===============								//
//			 |			  |		   C /		|	/	   23	|		OT										//
//			_|_			  +--------o/  o----+  /	   24	|		TW										//
//			\ /			  |					   |															//
//			-+-			  +---------|\	OT	|\ | 	   +------X SDI											//
//			 |			  |			| >-----| \V	   |													//
//			 |			  |		+---|/		|  \    |--+			TM-REG01: TMUX CTRL						//	
//			_|_			  |		|			|  +----|				   [7]	| Signal on SDO					//
//			///			  +---------|\	TW	|  |    |->+			========|===============				//
//								|	| >-----| /       _|_			  	1	| SDI In-to-Out					//
//					BG ---------+---|/		|/        ///													//
//----------------------------------------------------------------------------------------------------------//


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



// Test Function: TSD
ETS_PRGFLOW_FUNC TSD( int DSIndex, LPCTSTR TestLabel )
{	
	SetTestNumber( TestNmbr[DSIndex] );
	SetSubTestNumber( SubTestNmbr[DSIndex] );

	// Will test TSD at probe, in the prebake 
	// Will test TSD at CI
	// Will test and trim TSD at FT

	//return( msSiteStat( MS_ALL ) ); 

	//if( (temperature == HOT) || (temperature == COLD) )
		setSPIHalfSpeed();

	if( location == PROBETEST && ( (probe_pass == POSTBAKE1 )|| (probe_pass == POSTBAKE2) ) )		// Testing TSD stack in probe with DPAT is critical, but not at uncertain "room" temperature
		return( msSiteStat( MS_ALL ) ); 

	//double		conversion_factor_tsd = -0.003851;				// V per degree C, two diode stack
	//double		conversion_factor_twarn = -0.003851;			// previously estimated -0.00380, tweaked to -0.003851 1/5/17
	double		conversion_factor_tsd = -0.00392;			// V per degree C, two diode stack
	double		conversion_factor_twarn = -0.00392;			

	// This number is tied to the test limits. Operator will select the test limits, and the implied test temp
	double		dAmbientTemp, searchThreshold, deltaTemperature;	

	const double	hotTemperature	= 150,
					coldTemperature	= -40;

	const int	VTempTestNumber		= 90,
				VTempSubTestNumber	= 13;


	switch (temperature)
	{
	case HOT:
		dAmbientTemp = hotTemperature;
		searchThreshold = 2.0;
		break;
	case COLD:
		dAmbientTemp = coldTemperature;
		searchThreshold = 1.5;
		break;
	case ROOM:
	default:
		dAmbientTemp = 25.0;
		searchThreshold = 1.5;
	};

	//-------------------------------------------------------------------------------------------------------------
	// Protect from previous function(s) that set the whereat and haven't cleared them yet while under development
	apu12setwhereat( SDO_APU_GP , -1, -1, 0.0, APU12_BELOW_THRESH, -1, -1, 0.0, APU12_BELOW_THRESH );
	//-------------------------------------------------------------------------------------------------------------

	double dTSDTrimTarget = 175; // Per D/S

	apu12set(SDO_APU_GP, APU12_FI, 0.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
	apu12adcmode(SDO_APU_GP, APU12_ADC_OFF, 1 );

	cbitclose (C14_APUTOEPAD_OR_SDO_GP, C36_APUTO_CSXP_OR_CP4_CP1_TSTPNT_GP);//C11_APUTOLSSX_OR_SPI_IN_GP, C13_APUDISC_OR_DIAG_GP
	//cbitopen (C16_SDOTODPIN_OR_BUFFER_GP);
	lwait (3 MS);


	//custMap.reset();
	//tmMap.reset();											// power-up: clear/initialize the shadow-registers

	//	Keeping all power supply voltages at the default:
	//	VBB APU forcing 12V - 100mA
	//	VIO APU forcing 3V - 100mA
	//  OOR APU forcing 3V - 100mA
	//  Vreg APU forcing 14.5V - 100mA

	//////////////////////////////////////
	// Power-up the DUT
	if( product == A491061 )
		dpinforce( "Enable", "1", DIG_HI, DIG_LO, MS_ALL );
	else
		apu12set( RESETN_APU_GP, APU12_FV, DIG_HI, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );

	lwait( 1 MS );
	Test_Mode_Key();	// unlock the test mode registers
	lwait( 1 MS );

	if ( product == A491071_5 )
	{
		lwait( 1 MSEC );
		custMap.config6.b7.VLR = 0;
		serial.write (custMap.config6);
		serial.run();
	}

	// Put up TSD diode to SDO pin, then let it settle a bit
	tmMap.ext_test1.b.tm_en_atb = true;
	serial.write( tmMap.ext_test1 );
	tmMap.ext_test0.b.tm_tsd = 1;
	serial.write( tmMap.ext_test0 );
	serial.run();

	cbitopen (C16_SDOTODPIN_OR_BUFFER_GP);
	lwait( 3 MS );

	// Take the ambient TSD diode voltage
	RESULTS_STR	rsVTSD [NUM_SITES];
	Results(apu12mv(SDO_APU_GP, 32, 10.0 ), rsVTSD, NUM_SITES, 1.0, 0.82497); // offline value taken from 491001

	msLogResultAll(DSIndex++, rsVTSD);


	// Now FV MI for the diode current
	apu12set(SDO_APU_GP, APU12_FV, 0.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
	lwait( 1 MS );

	RESULTS_STR	rsITSD [NUM_SITES];
	Results(apu12mi(SDO_APU_GP, APU12_MI_10X, 32 , 10.0 ), rsITSD, NUM_SITES, 1E3, -36.2654); // converted to uA, also revert polarity
	// offline value taken from 491001

	msLogResultAll(DSIndex++, rsITSD);

	// Put it back to FI so APU does not interfere with DPIN
	apu12set(SDO_APU_GP, APU12_FI, 0.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );

	cbitclose (C16_SDOTODPIN_OR_BUFFER_GP);

	int site;
	testmode7	ms_eedata1[NUM_SITES];
	testmode6	ms_eedata0[NUM_SITES];

	int start;
	int stop;

	double	dTSDTripPointSim	[NUM_SITES][4];

	// Put up TSD diode to SDO pin, current off
	tmMap.ext_test0.b.tm_tsd = 0;
	tmMap.ext_test0.b.tm_frctsd = 1;
	serial.write( tmMap.ext_test0 );

	// Since we already use SDO for TSD diode 
	// TM output has to be on SDI
	tmMap.dtmux.b.tmux_on_sdi = 1;
	tmMap.dtmux.b.tmux_sel = 36; // mon_ot 36 over temperature
	serial.write (tmMap.dtmux);

	custMap.Cntrl.bcom.DG = 2;
	serial.write (custMap.Cntrl);

	serial.run();

	// If trimming is needed, run the four trim bit options
	if ((location==PACKAGETEST && temperature==HOT && limits==FT_LIMITS) ||	// trim at FT hot,
	GetUserSwitch(FORCE_SIM) ||													// manually set sim
	GetUserSwitch(FORCE_TRIM))													// or trim
	{

		// Put up TSD diode to SDO pin, current off
		//tmMap.ext_test0.b.tm_frctsd = 1;
		//serial.write( tmMap.ext_test0 );

		//// Since we already use SDO for TSD diode 
		//// TM output has to be on SDI
		//tmMap.dtmux.b.tmux_on_sdi = 1;
		//tmMap.dtmux.b.tmux_sel = 36; // mon_ot 36 over temperature
		//serial.write (tmMap.dtmux);
		////serial.run();

		// toggle STRn for TM output/regular SPI
		//dpinforce( "STRn", "0", DIG_HI, DIG_LO, MS_ALL );
		//dpinviset("SDI", DPIN_LOAD, 3.0, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );

		// Now the sim
		tmMap.eectrl0.b.ee_addr_trim_addr = 14;		//reg 14 is the trim
		tmMap.eedata3.b.trim_wr = 0;
		tmMap.eedata0.b.trim_sel = 0;				//enable trim sims
		serial.write( tmMap.eectrl0 );


		tmMap.eedata2.b.ee_data_trim_data23_16 = 0;
		tmMap.eedata3.b.ee_data_trim_data31_24 = 0;

		// TSD trim are bits 12-15, note that bits 8-11 are 
		// for band gap. Each site will have its own BG trim code
		FOR_EACH_SITE (site)
		{
			ms_eedata1[site].b.ee_data_trim_data15_8	= (part_data[site].VBG_trim & 30) >> 1;
			// 0b11110, BG trim has 5 bits, TSD trim code is now 0
			ms_eedata0[site].b.ee_data_trim_data7_0 = ((part_data[site].VBG_trim & 1) << 7 ) | part_data[site].OSC_trim;
		}

		serial.write( tmMap.eectrl0 );	//sets address
		serial.write( ms_eedata0 );		//loads data
		serial.write( ms_eedata1 );		//loads data
		serial.write( tmMap.eedata2 );
		serial.write( tmMap.eedata3 );

		FOR_EACH_SITE( site )
		{
			ms_eedata0[site].b.trim_sel = 1;	//enable trim sims
		}
		serial.write( ms_eedata0 );		//loads data and trim_sel

		tmMap.eedata3.b.trim_wr = 1;	//enable the trim bus
		serial.write( tmMap.eedata3 );	//load trim_wr
		serial.run();

		cbitopen (C16_SDOTODPIN_OR_BUFFER_GP);

		dpinforce( "SDI", "Z", DIG_HI, DIG_LO, MS_ALL );

		cbitclose(C11_APUTOLSSX_OR_SPI_IN_GP);
		lwait( 3 MS );

		dpinviset("SDI", DPIN_LOAD, 3.0, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );
		lwait( 1 MS );

		// Since we don't really read anything back from SDO, hopefully we don't have to put SDO APU to FI
		apu12set(SDO_APU_GP, APU12_FVAWG, TSDSim.dAWGArray[0], APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
		apu12awgselect(SDO_APU_GP, TSDSim.cAwgName, 1, TSDSim.iTotalNumPts);
		apu12adcmode(SDO_APU_GP, APU12_ADC_OFF, 1 );

		apu12set(SDI_APU_GP, APU12_FI, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
		apu12adcmode(SDI_APU_GP, APU12_MV, 1 );
		// Assuming 1.5V SDI threshold, assuming the waveform will be low to high, then high to low, subject to change when debugging
		apu12setwhereat(SDI_APU_GP, TSDSim.iSegmentStartPt[0], TSDSim.iSegmentStopPt[0], searchThreshold, APU12_ABOVE_THRESH, \
									TSDSim.iSegmentStartPt[1], TSDSim.iSegmentStopPt[1], searchThreshold, APU12_BELOW_THRESH);
		
		mcuconnect	( MCU_CH0, "GROUP%d GROUP%d", SDI_APU_GP, SDO_APU_GP );
		
		mcurun		( TSDSim.cSeq ,MCU_NODIGITAL );
		
		//Optional name array, can delete once apu12 whereat works
		//namearray( "TSDSim0", NAMEARRAY_APU12ADC, SDI_APU_GP, 1 );
		

		RESULTS_STR rsVFalling	[NUM_SITES];

		// Subject to change in debugging
		// Sim'd offline result: 0.735V 80.5 pts

		Results(apu12getwhereat(SDI_APU_GP, APU12_THRESHOLD1 ), rsVFalling, NUM_SITES, 1.0, 80.5);

		FOR_EACH_SITE (site)
		{
			start = TSDSim.iSegmentStartPt[0];
			stop = TSDSim.iSegmentStopPt[0];

			if ( (rsVFalling[site].value > start) && (rsVFalling[site].value < stop) )
				dTSDTripPointSim [site][0] = TSDSim.AWGLoopUp (rsVFalling[site].value);
			else
				dTSDTripPointSim [site][0] = -99.0;
		}

		mcuconnect	( MCU_CHLOFF, "GROUP%d GROUP%d", SDI_APU_GP, SDO_APU_GP );

		cbitopen(C11_APUTOLSSX_OR_SPI_IN_GP);
		dpinviset("SDI", DPIN_OFF, 3.0, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );

		lwait( 3 MS );


		// Loop through all three trim codes
		for (unsigned int TSDTrimCode = 1; TSDTrimCode < 4; TSDTrimCode++ )
		{
			FOR_EACH_SITE( site )
			{
				ms_eedata0[site].b.trim_sel = 0;	//enable trim sims
			}
			serial.write( ms_eedata0 );		//loads data and trim_sel

			tmMap.eedata3.b.trim_wr = 0;	//disable the trim bus
			serial.write( tmMap.eedata3 );	//load trim_wr
			serial.run();

			FOR_EACH_SITE (site)
			{
				if( dsc == AA )
					ms_eedata1[site].b.ee_data_trim_data15_8	=	TSDTrimCode << 4 | ((part_data[site].VBG_trim & 30) >> 1);
				else
					// only 2 MSBs ofTSD trim field are active
					ms_eedata1[site].b.ee_data_trim_data15_8	=	TSDTrimCode << 6 | ((part_data[site].VBG_trim & 30) >> 1);
			}
			serial.write( ms_eedata1 );

			serial.write( ms_eedata0 );		//loads data and trim_sel
			serial.write( ms_eedata1 );		//loads data
			serial.write( tmMap.eedata2 );
			serial.write( tmMap.eedata3 );

			FOR_EACH_SITE( site )
			{
				ms_eedata0[site].b.trim_sel = 1;	//enable trim sims
			}
			serial.write( ms_eedata0 );		//loads data and trim_sel

			tmMap.eedata3.b.trim_wr = 1;	//enable the trim bus
			serial.write( tmMap.eedata3 );	//load trim_wr
			serial.run();

			dpinforce( "SDI", "Z", DIG_HI, DIG_LO, MS_ALL );

			// toggle STRn for TM output/regular SPI
			//dpinforce( "STRn", "0", DIG_HI, DIG_LO, MS_ALL );
			cbitclose(C11_APUTOLSSX_OR_SPI_IN_GP);
			lwait( 3 MS );

			dpinviset("SDI", DPIN_LOAD, 3.0, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );

			lwait( 1 MS );

			apu12adcmode(SDO_APU_GP, APU12_ADC_OFF, 1 );
			mcuconnect	( MCU_CH0, "GROUP%d GROUP%d", SDI_APU_GP, SDO_APU_GP );
			
			mcurun		( TSDSim.cSeq ,MCU_NODIGITAL );
			
			//Optional name array, can delete once apu12 whereat works
/*			switch ( TSDTrimCode )
			{
			case 1 : namearray( "TSDSim1", NAMEARRAY_APU12ADC, SDI_APU_GP, 1 ); break;
			case 2 : namearray( "TSDSim2", NAMEARRAY_APU12ADC, SDI_APU_GP, 1 ); break;
			case 3 : namearray( "TSDSim3", NAMEARRAY_APU12ADC, SDI_APU_GP, 1 ); break;
			}
*/			

			// Sim'd offline result:  0.715 V  91.5 pts

			// Subject to change in debugging
			Results(apu12getwhereat(SDI_APU_GP, APU12_THRESHOLD1 ), rsVFalling, NUM_SITES, 1.0, 91.5);

			FOR_EACH_SITE (site)
			{
				start = TSDSim.iSegmentStartPt[0];
				stop = TSDSim.iSegmentStopPt[0];

				if ( (rsVFalling[site].value > start) && (rsVFalling[site].value < stop) )
					dTSDTripPointSim [site][TSDTrimCode] = TSDSim.AWGLoopUp (rsVFalling[site].value);
				else
					dTSDTripPointSim [site][TSDTrimCode] = -99.0;
			}
			mcuconnect	( MCU_CHLOFF, "GROUP%d GROUP%d", SDI_APU_GP, SDO_APU_GP );

			cbitopen(C11_APUTOLSSX_OR_SPI_IN_GP);
			dpinviset("SDI", DPIN_OFF, 3.0, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );

			lwait( 3 MS );
		}
/*
		// TSD trim code 2
		FOR_EACH_SITE( site )
		{
			ms_eedata0[site].b.trim_sel = 0;	//enable trim sims
		}
		serial.write( ms_eedata0 );		//loads data and trim_sel

		tmMap.eedata3.b.trim_wr = 0;	//disable the trim bus
		serial.write( tmMap.eedata3 );	//load trim_wr
		serial.run();

		FOR_EACH_SITE (site)
		{
			if( dsc == AA )
				ms_eedata1[site].b.ee_data_trim_data15_8	=	0x20 | ((part_data[site].VBG_trim & 30) >> 1);
			else
				ms_eedata1[site].b.ee_data_trim_data15_8	=	0x20 | ((part_data[site].VBG_trim & 30) >> 1);
		}
		serial.write( ms_eedata1 );

		serial.write( ms_eedata0 );		//loads data and trim_sel
		serial.write( ms_eedata1 );		//loads data
		serial.write( tmMap.eedata2 );
		serial.write( tmMap.eedata3 );

		FOR_EACH_SITE( site )
		{
			ms_eedata0[site].b.trim_sel = 1;	//enable trim sims
		}
		serial.write( ms_eedata0 );		//loads data and trim_sel

		tmMap.eedata3.b.trim_wr = 1;	//enable the trim bus
		serial.write( tmMap.eedata3 );	//load trim_wr
		serial.run();

		dpinforce( "SDI", "Z", DIG_HI, DIG_LO, MS_ALL );

		cbitclose(C11_APUTOLSSX_OR_SPI_IN_GP);
		lwait( 3 MS );
		dpinviset("SDI", DPIN_LOAD, 3.0, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );


		// toggle STRn for TM output/regular SPI
		//dpinforce( "STRn", "0", DIG_HI, DIG_LO, MS_ALL );

		lwait( 1 MS );

		apu12adcmode(SDO_APU_GP, APU12_ADC_OFF, 1 );
		mcuconnect	( MCU_CH0, "GROUP%d GROUP%d", SDI_APU_GP, SDO_APU_GP );
		
		mcurun		( TSDSim.cSeq ,MCU_NODIGITAL );
		
		//Optional name array, can delete once apu12 whereat works
		//namearray( "TSDSim2", NAMEARRAY_APU12ADC, SDI_APU_GP, 1 );

		// Subject to change in debugging
		// Sim'd offline result:  0.775 V  58.5 pts
		Results(apu12getwhereat(SDI_APU_GP, APU12_THRESHOLD1 ), rsVFalling, NUM_SITES, 1.0, 58.5);

		FOR_EACH_SITE (site)
		{
			start = TSDSim.iSegmentStartPt[0];
			stop = TSDSim.iSegmentStopPt[0];

			if ( (rsVFalling[site].value > start) && (rsVFalling[site].value < stop) )
				dTSDTripPointSim [site][2] = TSDSim.AWGLoopUp (rsVFalling[site].value);
			else
				dTSDTripPointSim [site][2] = -99.0;
		}
		mcuconnect	( MCU_CHLOFF, "GROUP%d GROUP%d", SDI_APU_GP, SDO_APU_GP );

		cbitopen(C11_APUTOLSSX_OR_SPI_IN_GP);
		dpinviset("SDI", DPIN_OFF, 3.0, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );

		lwait( 3 MS );

		// TSD trim code 3
		FOR_EACH_SITE( site )
		{
			ms_eedata0[site].b.trim_sel = 0;	//enable trim sims
		}
		serial.write( ms_eedata0 );		//loads data and trim_sel

		tmMap.eedata3.b.trim_wr = 0;	//disable the trim bus
		serial.write( tmMap.eedata3 );	//load trim_wr
		serial.run();

		FOR_EACH_SITE (site)
		{
			if( dsc == AA )
				ms_eedata1[site].b.ee_data_trim_data15_8	=	0x30 | ((part_data[site].VBG_trim & 30) >> 1);
			else
				ms_eedata1[site].b.ee_data_trim_data15_8	=	0xC0 | ((part_data[site].VBG_trim & 30) >> 1);
		}
		serial.write( ms_eedata1 );

		serial.write( ms_eedata0 );		//loads data and trim_sel
		serial.write( ms_eedata1 );		//loads data
		serial.write( tmMap.eedata2 );
		serial.write( tmMap.eedata3 );

		FOR_EACH_SITE( site )
		{
			ms_eedata0[site].b.trim_sel = 1;	//enable trim sims
		}
		serial.write( ms_eedata0 );		//loads data and trim_sel

		tmMap.eedata3.b.trim_wr = 1;	//enable the trim bus
		serial.write( tmMap.eedata3 );	//load trim_wr
		serial.run();

		dpinforce( "SDI", "Z", DIG_HI, DIG_LO, MS_ALL );
		dpinviset("SDI", DPIN_LOAD, 3.0, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );


		// toggle STRn for TM output/regular SPI
		//dpinforce( "STRn", "0", DIG_HI, DIG_LO, MS_ALL );
		cbitclose(C11_APUTOLSSX_OR_SPI_IN_GP);
		lwait( 3 MS );

		apu12adcmode(SDO_APU_GP, APU12_ADC_OFF, 1 );
		mcuconnect	( MCU_CH0, "GROUP%d GROUP%d", SDI_APU_GP, SDO_APU_GP );
		
		mcurun		( TSDSim.cSeq ,MCU_NODIGITAL );
		
		//Optional name array, can delete once apu12 whereat works
		//namearray( "TSDSim3", NAMEARRAY_APU12ADC, SDI_APU_GP, 1 );

		// Subject to change in debugging
		// Sim'd offline result:  0.755 V  69.5 pts
		Results(apu12getwhereat(SDI_APU_GP, APU12_THRESHOLD1 ), rsVFalling, NUM_SITES, 1.0, 69.5);

		FOR_EACH_SITE (site)
		{
			start = TSDSim.iSegmentStartPt[0];
			stop = TSDSim.iSegmentStopPt[0];

			if ( (rsVFalling[site].value > start) && (rsVFalling[site].value < stop) )
				dTSDTripPointSim [site][3] = TSDSim.AWGLoopUp (rsVFalling[site].value);
			else
				dTSDTripPointSim [site][3] = -99.0;
		}
		mcuconnect	( MCU_CHLOFF, "GROUP%d GROUP%d", SDI_APU_GP, SDO_APU_GP );
		dpinviset("SDI", DPIN_OFF, 3.0, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );


		cbitopen(C11_APUTOLSSX_OR_SPI_IN_GP);
		lwait( 3 MS );
*/
		int ds_index_temp = DSIndex;

		double dSimTemp [NUM_SITES][4];
		int iBestFitCode [NUM_SITES];
		FOR_EACH_SITE (site)
		{
			double dErr = FLT_MAX;
			iBestFitCode [site] = 0;

			for (int iCounter = 0; iCounter < 4; iCounter++)
			{
				// Once we know we have a valid sim level
				if ( dTSDTripPointSim [site][iCounter] != -99.0)
				{
					dSimTemp[site][iCounter] = dAmbientTemp + (dTSDTripPointSim [site][iCounter] - rsVTSD[site].value)/conversion_factor_tsd;

					if ( dErr > fabs( dSimTemp[site][iCounter] - dTSDTrimTarget) )
					{
						iBestFitCode [site] = iCounter;
						dErr = fabs( dSimTemp[site][iCounter] - dTSDTrimTarget);
					} // end of if ( dErr > (

				}// end of if ( dTSDTripPointSim
			} // end of for (int iCounter = 0; 

			DSIndex = ds_index_temp;

			for (int iCodeCounter = 0; iCodeCounter < 4; iCodeCounter++)
			{
				msLogResult(site, DSIndex++, 1000.0 * dTSDTripPointSim[site][iCodeCounter]);
				msLogResult(site, DSIndex++, dSimTemp[site][iCodeCounter]);
			}
			msLogResult(site, DSIndex++, iBestFitCode[site]);

			if( dsc == BA || dsc == DA )
				iBestFitCode[site] = iBestFitCode[site]<<2;

			part_data[site].TSD_code = iBestFitCode[site];
			part_data[site].TSD_trim = iBestFitCode[site];

			ms_eedata1[site].b.ee_data_trim_data15_8	=	((part_data[site].TSD_trim & 0xF)<<4 ) | ((part_data[site].VBG_trim & 30) >> 1) ;		//Put Bits 4:1 into 3:0
			

		} // end of FOR_EACH_SITE (site)

		FOR_EACH_SITE( site )
		{
			ms_eedata0[site].b.trim_sel = 0;	//enable trim sims
		}
		serial.write( ms_eedata0 );		//loads data and trim_sel

		tmMap.eedata3.b.trim_wr = 0;	//disable the trim bus
		serial.write( tmMap.eedata3 );	//load trim_wr
		serial.run();

		serial.write( ms_eedata0 );		//loads data and trim_sel
		serial.write( ms_eedata1 );		//loads data
		serial.write( tmMap.eedata2 );
		serial.write( tmMap.eedata3 );

		FOR_EACH_SITE( site )
		{
			ms_eedata0[site].b.trim_sel = 1;	//enable trim sims
		}
		serial.write( ms_eedata0 );		//loads data and trim_sel

		tmMap.eedata3.b.trim_wr = 1;	//enable the trim bus
		serial.write( tmMap.eedata3 );	//load trim_wr
		serial.run();

		cbitclose (C16_SDOTODPIN_OR_BUFFER_GP);
	}
	else
	{
		DSIndex += 9;
	}
	SetSubTestNumber( SubTestNmbr[DSIndex] );

	///////////////////////////////////////////////////
	// Post trim TSD measurement, this time a full sweep

	cbitopen (C16_SDOTODPIN_OR_BUFFER_GP);
	//dpinforce( "SDI", "Z", DIG_HI, DIG_LO, MS_ALL );
	dpinviset("SDI", DPIN_LOAD, 3.0, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );

	// toggle STRn for TM output/regular SPI
	//dpinforce( "STRn", "0", DIG_HI, DIG_LO, MS_ALL );
	cbitclose(C11_APUTOLSSX_OR_SPI_IN_GP);
	lwait( 3 MS );

	apu12set(SDO_APU_GP, APU12_FVAWG, TSDActual.dAWGArray[0], APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
	apu12awgselect(SDO_APU_GP, TSDActual.cAwgName, 1, TSDActual.iTotalNumPts);
	apu12adcmode(SDO_APU_GP, APU12_ADC_OFF, 1 );

	apu12set(SDI_APU_GP, APU12_FI, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	apu12adcmode(SDI_APU_GP, APU12_MV, 1 );
	// Assuming 1.5V SDI threshold, assuming the waveform will be low to high, then high to low, subject to change when debugging
	apu12setwhereat(SDI_APU_GP, TSDActual.iSegmentStartPt[0], TSDActual.iSegmentStopPt[0], searchThreshold, APU12_ABOVE_THRESH, \
								TSDActual.iSegmentStartPt[1], TSDActual.iSegmentStopPt[1], searchThreshold, APU12_BELOW_THRESH);

	mcuconnect	( MCU_CH0, "GROUP%d GROUP%d", SDI_APU_GP, SDO_APU_GP );

	mcurun		( TSDActual.cSeq ,MCU_NODIGITAL );
	mcurun		( TSDActual.cSeq ,MCU_NODIGITAL );

	//Optional name array, can delete once apu12 whereat works
	//namearray( "TSDOut", NAMEARRAY_APU12ADC, SDI_APU_GP, 1 );


	RESULTS_STR	rsTSDOTFallTripPoint	[NUM_SITES];
	RESULTS_STR	rsTSDOTRiseTripPoint	[NUM_SITES];

	// Subject to change in debugging
	// Actual	0.735128V	80.1 pts	0.79721V	238.5 pts
	Results(apu12getwhereat(SDI_APU_GP, APU12_THRESHOLD1 ), rsTSDOTFallTripPoint, NUM_SITES, 1.0, 80.1);
	Results(apu12getwhereat(SDI_APU_GP, APU12_THRESHOLD2 ), rsTSDOTRiseTripPoint, NUM_SITES, 1.0, 238.5);

	// THis is the actual calculated TSD over temperature threshold
	// Keep in mind that temp rise is actually VTSD falling
	double dTSDOTRise	[NUM_SITES];
	double dTSDOTFall	[NUM_SITES];
	double dTSDOTHyst	[NUM_SITES];
	double dTSDOTRise_v	[NUM_SITES];
	double dTSDOTFall_v	[NUM_SITES];

	FOR_EACH_SITE (site)
	{
		dTSDOTRise_v [site] = dTSDOTFall_v [site] = 0.0;

		start = TSDActual.iSegmentStartPt[0];
		stop = TSDActual.iSegmentStopPt[0];

		if ( (rsTSDOTFallTripPoint[site].value > start) && (rsTSDOTFallTripPoint[site].value < stop) )
		{
			dTSDOTRise_v [site]	= TSDActual.AWGLoopUp (rsTSDOTFallTripPoint[site].value);
			dTSDOTRise [site]	= dAmbientTemp + (dTSDOTRise_v [site] - rsVTSD[site].value)/conversion_factor_tsd;
		}
		else
			dTSDOTRise [site]	= -99.0;

		start = TSDActual.iSegmentStartPt[1];
		stop = TSDActual.iSegmentStopPt[1];

		if ( (rsTSDOTRiseTripPoint[site].value > start) && (rsTSDOTRiseTripPoint[site].value < stop) )
		{
			dTSDOTFall_v [site]	= TSDActual.AWGLoopUp (rsTSDOTRiseTripPoint[site].value);
			dTSDOTFall [site]	= dAmbientTemp + (dTSDOTFall_v [site] - rsVTSD[site].value)/conversion_factor_tsd;
		}
		else
			dTSDOTFall [site]	= -99.0;

		if ( (dTSDOTRise [site]	!= -99.0) && (dTSDOTFall [site]	!= -99.0) )
		{
			dTSDOTHyst [site] = (dTSDOTRise [site] - dTSDOTFall [site]);
		}
		else
		{
			dTSDOTHyst [site] = -99.0;
		}

	}
	mcuconnect	( MCU_CHLOFF, "GROUP%d GROUP%d", SDI_APU_GP, SDO_APU_GP );

	int ds_index_temp = DSIndex;

	FOR_EACH_SITE (site)
	{
		DSIndex = ds_index_temp;

		msLogResult(site, DSIndex++, 1000.0 * dTSDOTRise_v[site]);	// Convert to mV
		msLogResult(site, DSIndex++, dTSDOTRise[site]);
		msLogResult(site, DSIndex++, 1000.0 * dTSDOTFall_v[site]);	// Convert to mV
		msLogResult(site, DSIndex++, dTSDOTFall[site]);
		msLogResult(site, DSIndex++, dTSDOTHyst[site]);

	} // end of FOR_EACH_SITE (site)


	/////////////////
	// Temp Warning
	tmMap.dtmux.b.tmux_on_sdi = 1;
	tmMap.dtmux.b.tmux_sel = 37; // mon_tw 37 temperature warning
	serial.write (tmMap.dtmux);
	serial.run ();


	dpinviset("SDI", DPIN_LOAD, 3.0, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );

	lwait( 1 MS );

	apu12set(SDO_APU_GP, APU12_FVAWG, TempWarning.dAWGArray[0], APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
	apu12awgselect(SDO_APU_GP, TempWarning.cAwgName, 1, TempWarning.iTotalNumPts);
	apu12adcmode(SDO_APU_GP, APU12_ADC_OFF, 1 );

	apu12set(SDI_APU_GP, APU12_FI, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	//apu12adcmode(SDI_APU_GP, APU12_MV, 1 );
	// Assuming 1.5V SDI threshold, assuming the waveform will be low to high, then high to low, subject to change when debugging
	apu12setwhereat(SDO_APU_GP, TempWarning.iSegmentStartPt[0], TempWarning.iSegmentStopPt[0], searchThreshold, APU12_ABOVE_THRESH, \
								TempWarning.iSegmentStartPt[1], TempWarning.iSegmentStopPt[1], searchThreshold, APU12_BELOW_THRESH );

	mcuconnect	( MCU_CH0, "GROUP%d GROUP%d", SDI_APU_GP, SDO_APU_GP );

	mcurun		( TempWarning.cSeq ,MCU_NODIGITAL );

	//Optional name array, can delete once apu12 whereat works
	//namearray( "TWOut", NAMEARRAY_APU12ADC, SDI_APU_GP, 1 );

	// Subject to change in debugging
	// TW	0.897048V	77.8 pts	0.960206V	241.2 pts
	Results(apu12getwhereat(SDI_APU_GP, APU12_THRESHOLD1 ), rsTSDOTFallTripPoint, NUM_SITES, 1.0, 77.8);
	Results(apu12getwhereat(SDI_APU_GP, APU12_THRESHOLD2 ), rsTSDOTRiseTripPoint, NUM_SITES, 1.0, 241.2);

	// THis is the actual calculated TSD over temperature threshold
	// Keep in mind that temp rise is actually VTSD falling
	double dTempWarningRise		[NUM_SITES];
	double dTempWarningFall		[NUM_SITES];
	double dTempWarningHyst		[NUM_SITES];
	double dTempWarningRise_v	[NUM_SITES];
	double dTempWarningFall_v	[NUM_SITES];

	FOR_EACH_SITE (site)
	{
		dTempWarningRise_v [site] = dTempWarningFall_v [site] = 0;

		start = TempWarning.iSegmentStartPt[0];
		stop = TempWarning.iSegmentStopPt[0];

		if ( (rsTSDOTFallTripPoint[site].value > start) && (rsTSDOTFallTripPoint[site].value < stop) )
		{
			dTempWarningRise_v [site]	= TempWarning.AWGLoopUp (rsTSDOTFallTripPoint[site].value);
			dTempWarningRise [site]	= dAmbientTemp + (dTempWarningRise_v [site] - rsVTSD[site].value)/conversion_factor_twarn;
		}
		else
			dTempWarningRise [site]	= -99.0;

		start = TempWarning.iSegmentStartPt[1];
		stop = TempWarning.iSegmentStopPt[1];

		if ( (rsTSDOTRiseTripPoint[site].value > start) && (rsTSDOTRiseTripPoint[site].value < stop) )
		{
			dTempWarningFall_v [site]	= TempWarning.AWGLoopUp (rsTSDOTRiseTripPoint[site].value);
			dTempWarningFall [site]	= dAmbientTemp + (dTempWarningFall_v [site] - rsVTSD[site].value)/conversion_factor_twarn;
		}
		else
			dTempWarningFall [site]	= -99.0;

		if ( (dTempWarningRise [site]	!= -99.0) && (dTempWarningFall [site]	!= -99.0) )
		{
			dTempWarningHyst [site] = (dTempWarningRise [site] - dTempWarningFall [site]);
		}
		else
		{
			dTempWarningHyst [site] = -99.0;
		}

	}
	mcuconnect	( MCU_CHLOFF, "GROUP%d GROUP%d", SDI_APU_GP, SDO_APU_GP );

	apu12set(SDO_APU_GP, APU12_OFF, 0.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
	apu12adcmode(SDO_APU_GP, APU12_ADC_OFF, 1 );

	apu12set(SDI_APU_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	apu12adcmode(SDI_APU_GP, APU12_ADC_OFF, 1 );

	dpinviset("SDI", DPIN_OFF, 3.0, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );

	ds_index_temp = DSIndex;

	FOR_EACH_SITE (site)
	{
		DSIndex = ds_index_temp;

		msLogResult(site, DSIndex++, 1000.0 * dTempWarningRise_v[site]);	// Convert to mV
		msLogResult(site, DSIndex++, dTempWarningRise[site]);
		msLogResult(site, DSIndex++, 1000.0 * dTempWarningFall_v[site]);	// Convert to mV
		msLogResult(site, DSIndex++, dTempWarningFall[site]);
		msLogResult(site, DSIndex++, dTempWarningHyst[site]);

	} // end of FOR_EACH_SITE (site)

	tmMap.ext_test1.b.tm_en_atb = false;
	serial.write( tmMap.ext_test1 );

	tmMap.ext_test0.b.tm_tsd = 0;
	tmMap.ext_test0.b.tm_frctsd = 0;
	serial.write( tmMap.ext_test0 );

	tmMap.dtmux.b.tmux_on_sdi = 0;
	tmMap.dtmux.b.tmux_sel = 0;
	serial.write (tmMap.dtmux);

	serial.run ();

	// Now do the DIAG related tests
	// DIAG uses the same APU as VBB, we will have to power down the DUT, then switch over
	// to SPU on VBB, then use APU on DIAG
	dpinforce( "Enable", "0", DIG_HI, DIG_LO, MS_ALL );
	apu12set(VBB_APU_GP, APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	lwait (2 MS);

	gpropenm(GPM_UP2_APU_GP);
	gprclosem(GPM_UP2_SPUB_GP);
	cbitclose (C13_APUDISC_OR_DIAG_GP);
	lwait (3 MS);

	sp100set(VBB_SPU_GP, SP_FV, 12.0, SP_30V, SP_100MA );
	dpinforce( "Enable", "1", DIG_HI, DIG_LO, MS_ALL );
	lwait (3 MS);

	//1. DIAG output: temperature range	VTJD	DG=2	1400	1440	1480	mV
	//2. DIAG output: temperature sink current	ITJSI	DG=2, VDIAG=1V	80	-	160	µA
	//3. DIAG output: temperature source current	ITJSO	DG=2, VDIAG=1V	-2	-	-0.5	mA

	lwait( 1 MS );
	Test_Mode_Key();	// unlock the test mode registers
	lwait( 1 MS );

	if ( product == A491071_5 )
	{
		lwait( 1 MSEC );
		custMap.config6.b7.VLR = 0;
		serial.write (custMap.config6);
		serial.run();
	}

	if( limits!=CI_LIMITS			||	// trim at FT hot,
		location == PROBETEST		||	
		GetUserSwitch(FORCE_SIM)	||	// manually set sim
		GetUserSwitch(FORCE_TRIM)	)	// or trim
	{
	
		FOR_EACH_SITE (site)
		{
			ms_eedata1[site].b.ee_data_trim_data15_8	= (part_data[site].VBG_trim & 30) >> 1;
			// 0b11110, BG trim has 5 bits, TSD trim code is now 0
			ms_eedata0[site].b.ee_data_trim_data7_0 = ((part_data[site].VBG_trim & 1) << 7 ) | part_data[site].OSC_trim;
		}
	
		tmMap.eectrl0.b.ee_addr_trim_addr = 14;		//reg 14 is OSC trim
		serial.write( tmMap.eectrl0 );	//sets address
		
		FOR_EACH_SITE( site )
		{
			ms_eedata0[site].b.trim_sel = 0;	//enable trim sims
		}
		serial.write( ms_eedata0 );		//loads data and trim_sel
		serial.write( ms_eedata1 );		//load trim_wr
		serial.write( tmMap.eedata2 );	//load trim_wr

		tmMap.eedata3.b.trim_wr = 0;	//enable the trim bus
		serial.write( tmMap.eedata3 );	//load trim_wr

		FOR_EACH_SITE( site )
		{
			ms_eedata0[site].b.trim_sel = 1;	//enable trim sims
		}
		serial.write( ms_eedata0 );		//loads data and trim_sel

		tmMap.eedata3.b.trim_wr = 1;	//enable the trim bus
		serial.write( tmMap.eedata3 );	//load trim_wr
	}
	
	tmMap.ext_test1.b.tm_en_atb = true;
	serial.write( tmMap.ext_test1 );

	tmMap.ext_test0.b.tm_tsd = 1;
	tmMap.ext_test0.b.tm_frctsd = 0;
	serial.write( tmMap.ext_test0 );

	custMap.Cntrl.bcom.DG = 2;
	serial.write (custMap.Cntrl);

	serial.run ();

	if ( (product == A491071_5) )
	{
		lwait( 1 MSEC );
		custMap.config6.b7.VLR = 0;
		serial.write (custMap.config6);
		serial.run();
	}

	// Item #1
	//1. DIAG output: temperature range	VTJD	DG=2	1400	1440	1480	mV
	apu12set(SDO_APU_GP, APU12_FI, 0.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
	apu12set(DIAG_APU_GP, APU12_FI, 0.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );


	lwait (1 MS);

	// Diag voltage also comes from TSD diode stack, a different path
	RESULTS_STR	rsVDiag [NUM_SITES];
	Results(apu12mv(DIAG_APU_GP, 32, 10.0 ), rsVDiag, NUM_SITES, 1E3, 926.3); 

	RESULTS_STR	rsVDiagVsVTSD [NUM_SITES];
	RESULTS_STR	rsVDiagExtrapolated [NUM_SITES];

	// prepare the STR structure
	groupgetresults(rsVDiagVsVTSD, NUM_SITES);
	groupgetresults(rsVDiagExtrapolated, NUM_SITES);

	FOR_EACH_SITE (site)
	{
		rsVDiagVsVTSD[site].value = (rsVDiag[site].value - (1E3*rsVTSD[site].value) );

		// DIAG voltage at 0C, extrapolated from measured Vdiag under current ambient temp
		rsVDiagExtrapolated[site].value = rsVDiag[site].value - (1E3 * dAmbientTemp * conversion_factor_tsd);
	}

	tmMap.ext_test0.b.tm_tsd = 0;
	tmMap.ext_test0.b.tm_frctsd = 1;
	serial.write( tmMap.ext_test0 );
	serial.run ();

	lwait (1 MS);

	
	// Item #2 and #3
	//2. DIAG output: temperature sink current	ITJSI	DG=2, VDIAG=2V	80	-	160	µA
	//3. DIAG output: temperature source current	ITJSO	DG=2, VDIAG=0V	-2	-	-0.5	mA
	apu12set(SDO_APU_GP, APU12_FV, 1.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
	lwait (1 MS);

	RESULTS_STR	rsVDiagWith1VForced [NUM_SITES];
	Results(apu12mv(DIAG_APU_GP, 32, 10.0 ), rsVDiagWith1VForced, NUM_SITES, 1E3, 1026); 

	apu12set(DIAG_APU_GP, APU12_FV, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
	lwait (1 MS);


	RESULTS_STR	rsIDiagSource [NUM_SITES];
	if( dsc == AA )
		Results(apu12mi(DIAG_APU_GP, APU12_MI_10X, 32 , 10.0 ), rsIDiagSource, NUM_SITES, 1.0, -1.125);
	else
		Results(apu12mi(DIAG_APU_GP, APU12_MI_1X, 32 , 10.0 ), rsIDiagSource, NUM_SITES, 1.0, -1.125);

	apu12set(DIAG_APU_GP, APU12_FV, 2.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
	lwait (1 MS);

	RESULTS_STR	rsIDiagSink [NUM_SITES];
	Results(apu12mi(DIAG_APU_GP, APU12_MI_1X, 32 , 10.0 ), rsIDiagSink, NUM_SITES, 1E3, 120.25); 

	apu12set(SDO_APU_GP, APU12_OFF, 0.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
	apu12set(DIAG_APU_GP, APU12_OFF, 0.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );

	cbitclose (C16_SDOTODPIN_OR_BUFFER_GP);
	lwait ( 3 MSEC );

	tmMap.ext_test1.b.tm_en_atb = false;
	serial.write( tmMap.ext_test1 );

	tmMap.ext_test0.b.tm_tsd = 0;
	tmMap.ext_test0.b.tm_frctsd = 0;
	serial.write( tmMap.ext_test0 );

	custMap.Cntrl.bcom.DG = 0;
	serial.write (custMap.Cntrl);

	serial.run ();

	RESULTS_STR	DIAG_period [NUM_SITES];
	RESULTS_STR	DIAG_pulse_width [NUM_SITES];

	RESULTS_STR	DIAG_period_nofault [NUM_SITES];
	RESULTS_STR	DIAG_pulse_width_nofault [NUM_SITES];

	RESULTS_STR	DIAG_dutycycle_fault [NUM_SITES];
	RESULTS_STR	DIAG_dutycycle_nofault [NUM_SITES];

	RESULTS_STR	DIAG_clock [NUM_SITES];

	// DIAG output fault pulse related tests here
	bool bDIAGTiming = true;
	if (bDIAGTiming)
	{

		// Still has fault condition from previous tests
		dpingroup("DIAG2", "IO10, IO26, IO42, IO58");

		//dpinviset("DIAG1",DPIN_LOAD,3.3,DPIN_8V,DPIN_32UA,DPIN_CLAMP_OFF,DPIN_CLAMP_OFF,MS_ALL);
		dpinviset("DIAG2",DPIN_LOAD,5.0,DPIN_8V,DPIN_32UA,DPIN_CLAMP_OFF,DPIN_CLAMP_OFF,MS_ALL);

		// DG=1 a pulsed fault flag
		custMap.Cntrl.bcom.DG = 1;
		serial.write (custMap.Cntrl);
		serial.run ();

		// Cause a fault by pulling VREG below its UVLO threshold.
		apu12set( VREG_APU_GP, APU12_FV, 8.5, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

		cbitclose (C12_DIAGTOAPU_OR_DPIN_GP);
		lwait (3 MSEC);
		
		//dpinrcvset( "DIAG1" , DPIN_RCV_IO, 1.8, 1.7, MS_ALL );
		dpinrcvset( "DIAG2" , DPIN_RCV_IO, 5.0-0.4, 2.5, MS_ALL );
		//dpinforce("DIAG", "-", DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL );

		qtmumode( DIG_QTMU_DIGQTMU_GP, QTMU_TIMER, QTMU_ARMOUTOFF );
		qtmustart( DIG_QTMU_DIGQTMU_GP, "DIAG2", QTMU_RCVH, QTMU_POS);
		qtmustop( DIG_QTMU_DIGQTMU_GP, "DIAG2", QTMU_RCVL, QTMU_POS, 0, 405000 , 0.0 );
		lwait( 1 MS );
		qtmuarm	( DIG_QTMU_DIGQTMU_GP, "AUTO", 1);
		lwait( 1 MS );

		qtmumt( DIG_QTMU_DIGQTMU_GP, QTMU_READTIME, 500000);
		groupgetresults( DIAG_period, NUM_SITES ); // in nS
		msScaleDataAll(1E-6, DIAG_period, NUM_SITES ); // convert to mS

		//// Find the duty cycle	
		qtmustart( DIG_QTMU_DIGQTMU_GP, "DIAG2", QTMU_RCVH-0.4, QTMU_POS);
		qtmustop( DIG_QTMU_DIGQTMU_GP, "DIAG2", QTMU_RCVH-0.4, QTMU_NEG, 0, 1000 , 0.0 );
		lwait( 1 MS );
		qtmuarm	( DIG_QTMU_DIGQTMU_GP, "AUTO", 1);
		lwait( 1 MS );

		qtmumt( DIG_QTMU_DIGQTMU_GP, QTMU_READTIME, 500000);
		groupgetresults( DIAG_pulse_width, NUM_SITES );// in nS
		msScaleDataAll(1E-6, DIAG_pulse_width, NUM_SITES ); // convert to mS

		// Return to non-fault condition.
		apu12set( VREG_APU_GP, APU12_FV, 14.5, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
		lwait( 1 MSEC );

		// clear faults
		//we need to read the Status register
		//Status is read when writing to other registers, so we need to overide
		//the address and content of the status register so when we 'read' it is 
		//writing the Control Register
		custMap.Status.frame.fields._address = custMap.Cntrl.frame.fields._address;
		custMap.Status.frame.fields.content = custMap.Cntrl.frame.fields.content;

		serial.read( custMap.Diag0 );
		serial.read( custMap.Diag1 );
		serial.read( custMap.Diag2 );
		serial.read( custMap.Status );
		serial.run();

		lwait (3 MSEC);

		qtmumode( DIG_QTMU_DIGQTMU_GP, QTMU_TIMER, QTMU_ARMOUTOFF );
		qtmustart( DIG_QTMU_DIGQTMU_GP, "DIAG2", QTMU_RCVH, QTMU_POS);
		qtmustop( DIG_QTMU_DIGQTMU_GP, "DIAG2", QTMU_RCVL, QTMU_POS, 0, 405000 , 0.0 );
		lwait( 1 MS );
		qtmuarm	( DIG_QTMU_DIGQTMU_GP, "AUTO", 1);
		lwait( 1 MS );

		qtmumt( DIG_QTMU_DIGQTMU_GP, QTMU_READTIME, 500000);
		groupgetresults( DIAG_period_nofault, NUM_SITES );// in nS
		msScaleDataAll(1E-6, DIAG_period_nofault, NUM_SITES ); // convert to mS


		//// Find the duty cycle	
		qtmustart( DIG_QTMU_DIGQTMU_GP, "DIAG2", QTMU_RCVH, QTMU_POS);
		qtmustop( DIG_QTMU_DIGQTMU_GP, "DIAG2", QTMU_RCVL, QTMU_NEG);
		lwait( 1 MS );
		qtmuarm	( DIG_QTMU_DIGQTMU_GP, "AUTO", 1, QTMU_EDGE, QTMU_NEG );
		lwait( 1 MS );

		qtmumt( DIG_QTMU_DIGQTMU_GP, QTMU_READTIME, 500000, -1, -1, 1 );
		groupgetresults( DIAG_pulse_width_nofault, NUM_SITES );// in nS
		msScaleDataAll(1E-6, DIAG_pulse_width_nofault, NUM_SITES ); // convert to mS



		groupgetresults( DIAG_dutycycle_fault, NUM_SITES );
		groupgetresults( DIAG_dutycycle_nofault, NUM_SITES );

		// Clock divider ratio
		custMap.Cntrl.bcom.DG = 3;
		serial.write (custMap.Cntrl);
		serial.run ();

		lwait (3 MS);

		qtmustart( DIG_QTMU_DIGQTMU_GP, "DIAG2", QTMU_RCVH, QTMU_POS);
		qtmustop( DIG_QTMU_DIGQTMU_GP, "DIAG2", QTMU_RCVL, QTMU_POS);
		lwait( 1 MS );
		qtmuarm	( DIG_QTMU_DIGQTMU_GP, "AUTO", 1);
		lwait( 1 MS );

		qtmumt( DIG_QTMU_DIGQTMU_GP, QTMU_READTIME, 300000);
		groupgetresults( DIAG_clock, NUM_SITES );


		dpinviset("DIAG",DPIN_OFF,0.0,DPIN_8V,DPIN_128UA,DPIN_CLAMP_OFF,DPIN_CLAMP_OFF,MS_ALL);
		qtmumode( DIG_QTMU_DIGQTMU_GP, QTMU_OFF, QTMU_ARMOUTOFF );


		cbitopen (C12_DIAGTOAPU_OR_DPIN_GP);
		lwait (3 MSEC);

		custMap.Cntrl.bcom.DG = 0;
		serial.write (custMap.Cntrl);
		serial.run ();

		custMap.Status.frame.fields._address = custMap.Cntrl.frame.fields._address;
		custMap.Status.frame.fields.content = custMap.Cntrl.frame.fields.content;

		FOR_EACH_SITE(site)
		{
			DIAG_dutycycle_fault [site].value = 100* (DIAG_pulse_width[site].value / DIAG_period[site].value);	
			DIAG_dutycycle_nofault [site].value = 100* (DIAG_pulse_width_nofault[site].value / DIAG_period_nofault[site].value);	

			DIAG_clock [site].value = DIAG_clock[site].value/OSC_20MHz_internal_clk_period[site];
			//DIAG_clock [site].value = DIAG_clock[site].value/50;
		}

	}

	///////
	// Clean up
	///////

	//if( (temperature == HOT) || (temperature == COLD) )
		setSPIDefaultSpeed();

	dpinforce( "Enable", "0", DIG_HI, DIG_LO, MS_ALL );
	sp100set(VBB_SPU_GP, SP_FV, 0.0, SP_30V, SP_100MA );
	lwait (3 MS);

	sp100set(VBB_SPU_GP, SP_OFF, 0.0, SP_30V, SP_100MA );
	lwait (1 MS);

	gpropenm(GPM_UP2_SPUB_GP);
	cbitopen (C13_APUDISC_OR_DIAG_GP);
	gprclosem(GPM_UP2_APU_GP);
	lwait (3 MS);

	apu12set(VBB_APU_GP, APU12_FV, 12.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	dpinforce( "Enable", "1", DIG_HI, DIG_LO, MS_ALL );

	lwait( 1 MS );
	Test_Mode_Key();	// unlock the test mode registers
	lwait( 1 MS );

	cbitopen (C11_APUTOLSSX_OR_SPI_IN_GP, C13_APUDISC_OR_DIAG_GP, C14_APUTOEPAD_OR_SDO_GP, C36_APUTO_CSXP_OR_CP4_CP1_TSTPNT_GP);//C12_DIAGTOAPU_OR_DPIN_GP
	lwait (3 MS);


	msLogResultAll(DSIndex++, rsVDiag);
	msLogResultAll(DSIndex++, rsVDiagVsVTSD); 
	msLogResultAll(DSIndex++, rsVDiagExtrapolated);
	msLogResultAll(DSIndex++, rsIDiagSink);
	msLogResultAll(DSIndex++, rsIDiagSource);
	msLogResultAll(DSIndex++, rsVDiagWith1VForced);

	if ( (location==PACKAGETEST && temperature==COLD) && product == A491061 )
	{
		bool dataRetrievalSuccessful = (tdc.GetDBStatusCode() == 0);

		tdc.SelectDUTData(part_data[site].probe_lot_number, part_data[site].probe_wafer_number, part_data[site].probe_x_loc, part_data[site].probe_y_loc );

		deltaTemperature = hotTemperature - coldTemperature;

		FOR_EACH_SITE( site )
			msLogResult( site, DSIndex, dataRetrievalSuccessful ? (tdc.GetDUTData( VTempTestNumber, VTempSubTestNumber ) - rsVDiag[site].value) / deltaTemperature : -99.9 );
	}

	DSIndex++;
	SetSubTestNumber( SubTestNmbr[DSIndex] );

	if (bDIAGTiming)
	{
		msLogResultAll(DSIndex++, DIAG_period);
		msLogResultAll(DSIndex++, DIAG_dutycycle_fault);
		if( temperature != HOT )
			msLogResultAll(DSIndex++, DIAG_dutycycle_nofault);
		else
			SetSubTestNumber(SubTestNmbr[++DSIndex]);
		msLogResultAll(DSIndex++, DIAG_clock);
	}
	else
	{
		DSIndex += 4;
		SetSubTestNumber( SubTestNmbr[DSIndex] );
	}

	apu12setwhereat(SDI_APU_GP, -1, -1, searchThreshold, APU12_ABOVE_THRESH, -1, -1, searchThreshold, APU12_BELOW_THRESH);

	return( msSiteStat( MS_ALL ) ); 
} // END_ETS_PRGFLOW_FUNC


	//if( location == PROBETEST && probe_pass == POSTBAKE )		// Testing TSD stack in probe with DPAT is critical, but not at uncertain "room" temperature
	//	return( msSiteStat( MS_ALL ) ); 

	//RESULTS_STR	vambient[NUM_SITES],
	//			imax[NUM_SITES],
	//			vtripHI[NUM_SITES],
	//			vtripLO[NUM_SITES];

	//double		conversion_factor_tsd = -0.003851,				// V per degree C, two diode stack
	//			conversion_factor_twarn = -0.003851,			// previously estimated -0.00380, tweaked to -0.003851 1/5/17
	//			vtripHys[NUM_SITES],
	//			HI_temp[NUM_SITES],
	//			LO_temp[NUM_SITES],
	//			Hys_temp[NUM_SITES],
	//			Tj[NUM_SITES],
	//			TSD_array_rise[NUM_SITES][4],
	//			target = 175,
	//			best_fit[NUM_SITES],
	//			vbb = VBB_NOM,									// set to a level where Vreg is in Buck mode and CP is off
	//			vreg = 11.7,
	//			vlr = 3.30;

	//int			site, passSel, simSel, start, stop,
	//			code[NUM_SITES],
	//			dss_divider;	

	//if( stop_on_break )
	//	lwait( 1 );

	//cbitclose(C19_SDOtoQMSorABUF, C34_SDO_DPINorBUFFER);
	//sp100setcapload( SPU3_UP4_VBB_S1_GP, SP_FV, vbb, SP_100V, SP_100MA,1 );
	//apu12set(APU23_VREG_GP, APU12_FV, vreg, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );

	//dss_divider = (int)(MASTER_CLOCK_FREQ_50MHZ/(FREQ_5MHZ));	// 10 Mhz too fast @HOT for unlocking test-mode
	////dss_divider = (int)(MASTER_CLOCK_FREQ_50MHZ/(FREQ_10MHZ));
	//dpinperiod( dss_divider );
	//Test_Mode_Key();											// unlock the test mode registers
	//dss_divider = (int)(MASTER_CLOCK_FREQ_50MHZ/(FREQ_10MHZ));
	//dpinperiod( dss_divider );

	//serialIO->write( MASK, MASK_ALL, CUSTOMER_WRITE );

	/////////////////////////////
	//// Readback Die Temperature
	/////////////////////////////
	//serialIO->write( CONFIG_22, (__int16)0x000, CUSTOMER_WRITE );		// select chip temperature	
	//serialIO->read( CONFIG_31 );									// (deposits readings in serialIO->dequeue(site))
	//serialIO->run();

	//FOR_EACH_SITE( site )
	//{	// Code -> Temp(degC) formula from device datasheet...
	//	Tj[site] = 367.7 - ((serialIO->dequeue(site) & 0x3FF) * 0.451);
	//	msLogResult( site, DSIndex, Tj[site] );					// TSD_Tj_readback
	//}
	//if(fastBin()) return( msSiteStat( MS_ALL ) );

 //   ++DSIndex;
	//cbitopen( C34_SDO_DPINorBUFFER );
	//cbitclose( C4_APU_NCorSDO );

	///*********************** Use testmode to measure TSD on SDO  *********************/
	//serialIO->write( TM_R0,  MUX_OT | MUX_ON_SDO, TEST_WRITE );	// 0x12E
	//serialIO->write( TM_R28, TSD_to_DIODES, TEST_WRITE );		// 0x048
	//serialIO->write( TM_R1,  SDI_INtoOUT, TEST_WRITE );			// 0x080
	//serialIO->run();
	//lwait(3 MSEC);

	//////////////////////////////////////////////////////////////
	//// Need to determine at which temp we are at
	//////////////////////////////////////////////////////////////
	////tsd_v_adj = 2 * Vt * ln( ITSD/(2*ITSD) )	--> constant 2 for 2 diodes, Vt is the diode constant at a given temp, ITSD/(2*ITSD) is difference between two current levels
	////tsd_v_adj = 2 * kT/q * ln( 1/2 )			--> simplified equation, Vt=kT/q, ITSD cancels out leaving 1/2
	////											--> k = Botlzmann's Constant --> 1.38E-23
	////											--> T = Temperature in Kelvin
	////											--> q = Electron Charge --> 1.60E-19
	////
	//// NOTE: diodes disconnectable in 49105, so we don't need to account for Idiodes (and Rmux) anymore!

	//////////////////////////////////////////////////////////////
	//// Measure the tsd ambient voltage
	//////////////////////////////////////////////////////////////
	//apu12set( APU21_SDO_GP, APU12_FI, 0.000, APU12_3p6V, APU12_100UA, APU12_PIN_TO_VI );
	//lwait(5 MSEC);
	//apu12mv( APU21_SDO_GP, 42, 10 );							// Vsdo

	//groupgetresults(vambient, NUM_SITES);
	//msLogResultAll( DSIndex++, vambient, NUM_SITES);			// TSD_Voltage
	//if(fastBin()) return( msSiteStat( MS_ALL ) );

	//////////////////////////////////////////////////////////////
	//// measure the tsd max current by forcing 0V on TMUX
	//////////////////////////////////////////////////////////////
	//apu12set( APU21_SDO_GP, APU12_FV, 0.0, APU12_3p6V, APU12_100UA, APU12_PIN_TO_VI );
	//lwait(2 MSEC);
	//apu12mi( APU21_SDO_GP, APU12_MI_1X, 210, 11 );				// Isdo

	//groupgetresults(imax, NUM_SITES);
	//msScaleDataAll(1E3, imax, NUM_SITES);						// convert from mA to uA
	//msLogResultAll( DSIndex++, imax, NUM_SITES);				// TSD_i_0V
	//if(fastBin()) return( msSiteStat( MS_ALL ) );

	//// Only do threshold testing at HOT, FT .. or if forced to SIM or TRIM
	//if( (location==PACKAGETEST && temperature==HOT && limits==FT_LIMITS) ||		
	//	   GetUserSwitch(FORCE_SIM) || GetUserSwitch(FORCE_TRIM) )
	//{

	//	//-----------------------------------------------------------------------------------------------------------
	//	// 49105 needs no Rmux correction
	//	// ------------------
	//	// Email from Gianluca, "RE:49105 VBB POR", 7/4/2018
	//	//	"We changed the way we test OT/TW threshold, so now there is no need to work out the mux impedance."
	//	// ------------------
	//	++DSIndex;	// skip Rmux datalog
	//	SetSubTestNumber( SubTestNmbr[DSIndex] );

	//	//-----------------------------------------------------------------------------------------------------------
	//	// With this set up, we turn off the bias current, we disconnect the double diode stack from the comparator
	//	// and we connect the comparator input directly to SDO so it can be ramped up and down. The reason why we
	//	// disconnect the double diode stack is because comparator input can be driven externally without taking any
	//	// current, so there is no need to work out the mux impedance.  Since SDO is used for “forcing” comparator
	//	// input, SDI has to be used for observing comparator output
	//	// ------------------
	//	serialIO->write( TM_R28, TSD_Vtrhesh | TM_ATB, TEST_WRITE );	// 0x088 -- disconnect diode tree, route SDO thru comparators to SDI
	//	serialIO->run();

	//	lwait(2 MSEC);
	//	apu12mi( APU21_SDO_GP, APU12_MI_1X, 210, 11 );				// Isdo check that 40uA current source is really be disconnected

	//	groupgetresults(imax, NUM_SITES);
	//	msScaleDataAll(1E3, imax, NUM_SITES);						// convert from mA to uA
	//	msLogResultAll( DSIndex++, imax, NUM_SITES);				// TSD_i_0V_TM_ioff
	//	if(fastBin()) return( msSiteStat( MS_ALL ) );

	//	apu12set( APU21_SDO_GP, APU12_OFF, 0.0, APU12_3p6V, APU12_100UA, APU12_PIN_TO_VI );
	//	cbitclose( C1_APUtoLB_HC_LCorSTR_SCK_SDI );
	//	lwait( 3 MSEC );
	//	apu12set( APU20_LC_SDI_GP, APU12_FI, 0.000, APU12_3p6V, APU12_100UA, APU12_PIN_TO_VI );

	//	//----------------------------------------------------------
	//	// Loop to perform pre-trim & 3 simulations, then post-trim OT & TW...
	//	//
	//	//		0=pretrim, 1=Sim, 2=Sim, 3=Sim, 4=PostTrim, 5=Twarn
	//	//
	//	enum states_e { preTrim_e = 0, sim1_e, sim2_e, sim3_e, postTrim_e, Twarn_e, stateCnt_e };

	//	if( (location==PACKAGETEST && temperature==HOT && limits==FT_LIMITS) ||		
	//	   GetUserSwitch(FORCE_SIM) || GetUserSwitch(FORCE_TRIM) )	// trim at FT hot, or if manually set to sim or trim
	//	{	
	//		serialIO->write( TM_R20, TRIM_BYPASS, TEST_WRITE );		// Enable trim simulations
	//		serialIO->write( TM_R17, (__int16)part_data[site].VBG_trim<<1, TEST_WRITE );
	//		serialIO->run();

	//		start = preTrim_e;
	//		stop = stateCnt_e;
	//	}
	//	else
	//	{
	//		DSIndex += 33;
	//		SetSubTestNumber(SubTestNmbr[DSIndex]);
	//		
	//		start = postTrim_e;	//skip trim
	//		stop = stateCnt_e;
	//	}

	//	apu12adcmode( APU20_LC_SDI_GP, APU12_MV, 1 );				// prepare to capture SDI H/L while driving SDO with AWG
	//	mcuconnect( MCU_CH0, "GROUP%d, GROUP%d", APU21_SDO_GP, APU20_LC_SDI_GP );

	//	dpinviset( DP3_SDI, DPIN_LOAD, 3.3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//this is a 2kOhm pullup to 3.3V
	//	lwait( 2 MS );

	//	for( passSel = start; passSel < stop; passSel++ )
	//	{
	//		if( passSel == postTrim_e && start == preTrim_e )
	//		{
	//			FOR_EACH_SITE( site )
	//			{
	//				for( simSel = 0; simSel < 4; simSel++ )
	//				{
	//					if( simSel == 0 )
	//					{
	//						best_fit[site] = TSD_array_rise[site][0];
	//						code[site] = 0;
	//					}
	//					else
	//					{
	//						if( fabs( best_fit[site] - target ) > fabs( TSD_array_rise[site][simSel] - target ))
	//						{
	//							best_fit[site] = TSD_array_rise[site][simSel];
	//							code[site] = simSel;
	//						}
	//					}
	//				}
	//			}

	//			FOR_EACH_SITE( site )
	//			{
	//				part_data[site].TSD_code = code[site];
	//				part_data[site].TSD_trim = code[site];
	//				payload[site] = (__int16)part_data[site].VBG_trim<<1 | code[site]<<4;
	//				msLogResult( site, DSIndex, code[site] );
	//			}
	//			serialIO->write( TM_R17, payload, TEST_WRITE );
	//			DSIndex++;
	//			serialIO->write( TM_R5, payload, TEST_WRITE );
	//			serialIO->run();

	//			if(fastBin()) return( msSiteStat( MS_ALL ) );
	//		}

	//		else if( passSel < postTrim_e )
	//		{
	//			FOR_EACH_SITE( site )	// Keep BG trim, set ThMonitor bit for sim
	//			{
	//				payload[site] = (__int16)part_data[site].VBG_trim<<1 | passSel<<4;	
	//			}
	//			serialIO->write( TM_R17, payload, TEST_WRITE );
	//			serialIO->run();
	//		} // if( passSel == postTrim_e && start != postTrim_e )

	//		////////////////////////////////////////////////////////////////////////////////
	//		// Ramp SDO V up and down, digitizing logic on SDI fall then rise, OT then TW
	//		// Rising V ramp, falling temperature threshold; falling V ramp, rising temp
	//		////////////////////////////////////////////////////////////////////////////////
	//		int startSearch, stopSearch;
	//		if( passSel < Twarn_e )
	//		{
	//			serialIO->write( TM_R0, MUX_OT | MUX_ON_SDO, TEST_WRITE );	// mux out the TSD signal on SDI
	//			serialIO->run();
	//			apu12set( APU21_SDO_GP, APU12_FVAWG, TSD_V_UPandDN_AWG_Data[0], APU12_3p6V, APU12_100UA,APU12_PIN_TO_VI );
	//			apu12awgselect( APU21_SDO_GP, TSD_V_UPandDN_AWG );
	//			startSearch = 1, stopSearch = 1220;
	//		}
	//		else
	//		{
	//			serialIO->write( TM_R0, MUX_TW | MUX_ON_SDO, TEST_WRITE );	// mux out the TW signal on SDI
	//			serialIO->run();
	//			apu12set( APU21_SDO_GP, APU12_FVAWG, TWARN_V_UPandDN_AWG_Data[0], APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
	//			apu12awgselect( APU21_SDO_GP, TWARN_V_UPandDN_AWG );
	//			startSearch = 10; stopSearch = 1210;
	//		}

	//		apu12setwhereat( APU20_LC_SDI_GP, 
	//			startSearch, 600,		 3.0, APU12_BELOW_THRESH,	// Prime APU hardware to flag the sample just after SDI drops below 3.0V (falling)
	//			611,		 stopSearch, 0.3, APU12_ABOVE_THRESH );	//  and the sample just after SDI goes back above 3.0V (rising)

	//		mcurun( TSD_SEQ_UPandDN, "T_V_UPandDN", 1);				// Do the AWG and capture the response -- rising V then falling V
	//		
	//		////////////////////////////////////////////////////////////
	//		// Plotting stuff
	//		////////////////////////////////////////////////////////////
	//		if (which_plots[TSD_PLOTS])
	//		{
	//			char *pAWG;
	//			sprintf( buff, "TS Thresholds %d", passSel);
	//			plotoverlaytitles( buff, "Time");

	//			if( passSel < Twarn_e )
	//			{
	//				namearray( "Vsdi_OT", NAMEARRAY_APUPINADC, APU20_LC_SDI_GP, 1 );
	//				plotoverlay( "Vsdi_OT", ADD_OVERLAY);			// The TSD digitized pattern voltage
	//				pAWG = TSD_V_UPandDN_AWG;
	//			}
	//			else
	//			{
	//				namearray( "Vsdi_TW", NAMEARRAY_APUPINADC, APU20_LC_SDI_GP, 1 );
	//				plotoverlay( "Vsdi_TW", ADD_OVERLAY);			// The TWARN digitized pattern voltage
	//				pAWG = TWARN_V_UPandDN_AWG;
	//			}
	//			plotoverlay( pAWG, SHOW_OVERLAY);					// The TSD AWG pattern voltage
	//		}

	//		////////////////////////////////////////////////////////////
	//		//	Find trip points
	//		////////////////////////////////////////////////////////////
	//		apu12getwhereat( APU20_LC_SDI_GP, APU12_THRESHOLD1 );
	//		groupgetresults( vtripHI, NUM_SITES );					// get the rising V / falling temp -> sample-number
	//		apu12getwhereat( APU20_LC_SDI_GP, APU12_THRESHOLD2 );
	//		groupgetresults( vtripLO, NUM_SITES );					//  and the falling V / rising temp -> sample-number

	//		//==================================================================================================================//
	//		// NOTES 1) It is not documented, but it appears you MUST reset the hardware whereat stuff to an inoccuous state	//
	//		//			when done with it, or some time later in the program when the pin is used again, the system may throw	//
	//		//			an alarm about a start and/or stop sample not being in the (later) collected data!						//
	//		//		 2)	Do this before datalogging, in case we break out and don't get to do this in cleanup					//
	//		//==================================================================================================================//
	//		apu12setwhereat( APU20_LC_SDI_GP, -1, -1, 0, APU12_BELOW_THRESH, -1, -1, 0, APU12_BELOW_THRESH );

	//		FOR_EACH_SITE( site )
	//		{
	//			if( passSel < Twarn_e )
	//			{													// find the voltages being AWG'd at those sample-numbers...
	//				vtripHI[site].value = TSD_V_UPandDN_AWG_Data[(int)vtripHI[site].value];
	//				vtripLO[site].value = TSD_V_UPandDN_AWG_Data[(int)vtripLO[site].value];

	//																// then compute the deg-C represented by the voltage
	//				HI_temp[site] = Tj[site] + ((vtripLO[site].value - vambient[site].value) / conversion_factor_tsd);
	//				LO_temp[site] = Tj[site] + ((vtripHI[site].value - vambient[site].value) / conversion_factor_tsd);

	//				if( passSel < postTrim_e )
	//					TSD_array_rise[site][passSel] = HI_temp[site];
	//			}
	//			else
	//			{													// find the voltages being AWG'd at those sample-numbers...
	//				vtripHI[site].value = TWARN_V_UPandDN_AWG_Data[(int)vtripHI[site].value];
	//				vtripLO[site].value = TWARN_V_UPandDN_AWG_Data[(int)vtripLO[site].value];

	//																// then compute the deg-C represented by the voltage
	//				HI_temp[site] = Tj[site] + ((vtripLO[site].value - vambient[site].value) / conversion_factor_twarn);
	//				LO_temp[site] = Tj[site] + ((vtripHI[site].value - vambient[site].value) / conversion_factor_twarn);
	//			}

	//		}
	//		
	//		//--------------------------
	//		// do the datalogging...
	//		//
	//		++DSIndex;												// skip TSD_TS_i_rise_PostTrim / TSD_TW_i_rise_PostTrim
	//		msLogResultAll( DSIndex++, vtripHI, NUM_SITES );		// TSD_TS_rise_stack_V_PostTrim / TSD_TW_rise_stack_V_PostTrim

	//		FOR_EACH_SITE( site )	
	//			msLogResult( site, DSIndex, LO_temp[site] );		// TSD_TS_fall_deg_C_PostTrim / TSD_Tw_fall_deg_C_PostTrim
	//		++DSIndex;

	//		++DSIndex;												// skip TSD_TS_i_fall_PostTrim / TSD_TW_i_fall_PostTrim
	//		msLogResultAll( DSIndex++, vtripLO, NUM_SITES );		// TSD_TS_fall_stack_V_PostTrim / TSD_Tw_fall_stack_V_PostTrim

	//		FOR_EACH_SITE( site )
	//			msLogResult( site, DSIndex, HI_temp[site] );		// TSD_TS_rise_deg_C_PostTrim / TSD_TW_rise_deg_C_PostTrim
	//		++DSIndex;

	//		FOR_EACH_SITE( site )
	//		{
	//			vtripHys[site] = vtripHI[site].value - vtripLO[site].value;
	//			msLogResult( site, DSIndex, vtripHys[site] );		// TSD_TS_hys_stack_V_PostTrim / TSD_TW_hys_stack_V_PostTrim
	//		}
	//		++DSIndex;

	//		FOR_EACH_SITE( site )
	//		{
	//			Hys_temp[site] = HI_temp[site] - LO_temp[site];
	//			msLogResult( site, DSIndex, Hys_temp[site] );		// TSD_TS_hys_deg_C_PostTrim / TSD_TW_hys_deg_C_PostTrim
	//		}
	//		DSIndex ++;										

	//		if( passSel == postTrim_e )
	//			DSIndex ++;											// skip TSD_TW_rise_SDO_V (what is that?)
	//	}
	//}

	//////////////////////////////////////////////////////////////
	//// Cleanup
	//////////////////////////////////////////////////////////////
	//mcuconnect( MCU_CHLOFF, "GROUP%d, GROUP%d", APU21_SDO_GP, APU21_SDO_GP );
	//serialIO->write( TM_R1, (__int16)0x000, TEST_WRITE );				// clear the SDI being an output "anomoly"
	//serialIO->run();

	//dpinforce( "ALLPins", "-R" );

	//apu12set( APU21_SDO_GP, APU12_OFF, 0.0, APU12_3p6V, APU12_100UA, APU12_PIN_TO_VI );
	//apu12set( APU20_LC_SDI_GP, APU12_OFF, 0.0, APU12_10V, APU12_100UA, APU12_PIN_TO_VI );

	//cbitopen( C19_SDOtoQMSorABUF, C34_SDO_DPINorBUFFER, C4_APU_NCorSDO, C1_APUtoLB_HC_LCorSTR_SCK_SDI );
	//sp100setcapload( SPU3_UP4_VBB_S1_GP, SP_FV, vbb, SP_100V, SP_100MA, 2 );


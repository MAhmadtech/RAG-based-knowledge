// To implement Shmoo-library usage, uncomment the following define...
///	#define	DO_SHMOO


#include	"includes.h"
#ifdef DO_SHMOO
 #include "ShmooLibWin32.h"
#endif

//==============================================================================================//
//									  SPI Bus Timing Diagram									//
//==============================================================================================//
//				  |																 |				//
//				__																  _____			//
//		STRn	  \________________________________________		_________________/     \___		//
//				  |														         |     |		//
//				  |<-C->|      |<---A--->|<---B--->|					   |<-D->|<-E->|		//
//				  |     |      |         |         |     		           |     |          	//
//				________        _________           _______		____        _______________		//
//		SCK		        \______/         \_________/			    \______/     				//
//				  |																 |				//
//				  |			   |		 |										 |				//
//				  |		     J | K  	 |										 |				//
//				  |		   |<->|<->|	 |										 |				//
//				  |        |       |     |										 |				//
//							_______            ________			       ________	 |				//
//		SDI		XXXXXXXXXXX<_______>XXXXXXXXXX<________>XXX		XXXXXX<________>----Z-------	//
//							  D15				 D14					  D0	 |				//
//				  |						 |										 |				//
//				->|  |<- F				 ||<- I									 |	|			//
//				     |        D15'       |        D14'					 D0'	 |  |<- G		//
//					  ____________________ ________________		____________________			//
//		SDO		--Z--<____________________X________________		____________________>---Z---	//
//                                       | |<- H												//
//																								//
//----------------------------------------------------------------------------------------------//
//																								//
//					Timing Specification			Symbol		Min	Max Units	  Tested?		//
//		------------------------------------------	------		--- --- -----	  -------		//
//		A	Clock high time							tSCKH		 50		 ns			 Y			//
//		B	Clock low time							tSCKL		 50		 ns			 Y			//
//		C	Strobe lead time						tSTLD		100		 ns			 Y			//
//		D	Strobe lag time							tSTLG		 30		 ns			 Y			//
//		E	Strobe high time						tSTRH		350		 ns			 -			//
//		F	Data out enable time					tSDOE			 40	 ns			 -			//
//		G	Data out disable time					tSDOD			 30	 ns			 -			//
//		H	Data out valid time from clock falling	tSDOV			 40	 ns			 Y			//
//		I	Data out hold time from clock falling	tSDOH		  5		 ns			 -			//
//		J	Data in set-up time to clock rising		tSDIS		 15		 ns			 Y			//
//		K	Data in hold time from clock rising		tSDIH		 10		 ns			 Y			//
//																								//
//	49106																						//
//		-	ENABLE reset pulse width (GTS=1)		tRST		  1	 4.5 us			 -			//		
//		-	Reset shutdown time						tRSD			  30 us			 -			//
//			(GTS=1 to gate drives disabled)														//
//		-	Wake up from sleep (CREG = 22uF)		tEN				   5 ms			 -			//
//																								//
//	49107																						//
//		-	RESET reset pulse width					tRST		  1	 4.5 us			 -			//		
//		-	Reset shutdown time						tRSD			  30 us			 -			//
//			(RESETn low to gate drives disabled)												//
//		-	POK disable time						tPOD			 0.5 us			 -			//
//			(POK low to gate drives low)														//
//		-	ENABLE disable time						tEND			 0.5 us			 -			//
//			(ENABLE low to gate drives low, EWD=0)												//
//==============================================================================================//

#ifdef DO_SHMOO
 CShmooEngine se;							// Create a global Shmoo container for the Shmoo-library interface
#endif

enum edgeType{ Sckh, Sckl, Stld, Stlg, Strh, Sdoe, Sdod, Sdov, Sdoh, Sdos, Sdis, Sdih };

void writeAndVerify( bool *writePassed, LPCTSTR label, LPCTSTR dataOutPin );
void sweepEdgeDown( LPCTSTR strobePin,  LPCTSTR clockPin, LPCTSTR dataInPin, LPCTSTR dataOutPin, LPCTSTR label, LPCTSTR tsName, double tSckh, double tSckl, double tSdih, double tStld, double tStlg, double tSdis, double tSdov, double tSdoe, double tSdod, int DSIndex,
				int whichEdge );
void sweepStrhEdgeDown( LPCTSTR strobePin,  LPCTSTR clockPin, LPCTSTR dataInPin, LPCTSTR dataOutPin, LPCTSTR label, LPCTSTR tsName, double tSckh, double tSckl, double tSdih, double tStld, double tStlg, double tSdis, double tSdov, double tSdoe, double tSdod, int DSIndex );
void sweepEdgeUp( LPCTSTR strobePin,  LPCTSTR clockPin, LPCTSTR dataInPin, LPCTSTR dataOutPin, LPCTSTR label, LPCTSTR tsName, double tSckh, double tSckl, double tSdih, double tStld, double tStlg, double tSdis, double tSdov, double tSdoe, double tSdod, int DSIndex,
				int whichEdge );
void devicePowerOnReset();



// Test Function: SPI_BUS
ETS_PRGFLOW_FUNC SPI_BUS( int DSIndex, LPCTSTR TestLabel )
{
	const int numberTWCLabels = 40;

	int		i, site;
	UWORD	dataIN, dataOUT, parity;
	config1	walkReg;						// use a local copy of the config0 register for read/write testing
	config6 vioCtrl;
	Mask0	mask0;
	Mask1	mask1;
	Mask2	mask2;
	Status	status;
	static double Vinlo[] =		{ DIG_LO,  DIG_LO };
	static double Vinhi[] =		{ DIG_HI,  DIG_HI_5V };
	static double Voutlo[] =	{ RCV_LO,  RCV_LO };
	static double Vouthi[] =	{ RCV_HI,  RCV_HI_5V };
	static double Vio[] =		{ VIO_MIN, VIO_MAX };
lwait(100 MSEC);
	SetTestNumber( TestNmbr[DSIndex] );
	SetSubTestNumber( SubTestNmbr[DSIndex] );

	if( location != PACKAGETEST )			// package only for now
		return( msSiteStat( MS_ALL ) );

	static bool	didAlready = false;
	int		dss_divider, tstNo;
	double	vbb = VBB_NOM, vreg	= VREG_VQUIET;
	bool	useTwc = true;					// TRUE: use worst-case timing; FALSE: use nominal timing
	ULONG	savedConfigData[NUM_SITES];

	//// Powered up (by default)
	////
	for( int VIOsel = 0; VIOsel < 2; ++VIOsel )							// For VIO = 3.3v & 5.0v...
	{
		//static char *pTDRset[] = {"SPIPinsVIO_0", "SPIPinsVIO_1"};

		if( product == A491061 )
		{
			
			apu12setcapload( VIO_APU_GP, APU12_FV, Vio[VIOsel], APU12_10V, APU12_100MA, Tramp( 2.5, 100, 0.1), APU12_PIN_TO_VI );
			//apu12set( VIO_APU_GP, APU12_FV, Vio[VIOsel], APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
			vioCtrl.b6.VLM = VIOsel;
		}
		else
			vioCtrl.b7.VLR = VIOsel;

		serial.write( vioCtrl );	
		mask0.frame.fields.content = mask1.frame.fields.content = mask2.frame.fields.content = 0x1FF;	// mask all fails
		serial.write( mask0 );
		serial.write( mask1 );
		serial.write( mask2 );
		serial.read( status );
		serial.run();
		lwait( 10 MSEC );

		// Set the vector's output levels [VIO = 0 (3.3v nom) or VIO = 1 (5v nom)]
		
		// Write...
		dpinlevel( "SPI_IN",	"Twc_queuedIO",     Vinhi[VIOsel],     Vinlo[VIOsel],  DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL );
		dpinlevel( "SPI_OUT",	"Twc_queuedIO", DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL,     Vouthi[VIOsel],    Voutlo[VIOsel], MS_ALL );	// VinHI = VIO - 0.4v

		for ( int labelNumber = 1; labelNumber <= numberTWCLabels; labelNumber++ )
		{
			char label[20];
			char suffix[4];

			itoa( labelNumber, suffix, 10 );
			strcpy( label, "Twc_queuedIO_");
			strcat(label, suffix);

			dpinlevel( "SPI_IN",	label,     Vinhi[VIOsel],     Vinlo[VIOsel],  DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL );
			dpinlevel( "SPI_OUT",	label, DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL,     Vouthi[VIOsel],    Voutlo[VIOsel], MS_ALL );	// VinHI = VIO - 0.4v
		}

		// Read...
//		dpinlevel( "SPI_IN",	"Twc_QueuedIO",     Vinhi[VIOsel],     Vinlo[VIOsel],  DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL );
//		dpinlevel( "SPI_OUT",	"Twc_QueuedIO", DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL,     Vouthi[VIOsel],    Voutlo[VIOsel], MS_ALL );	// VinHI = VIO - 0.4v
		//if( gUsingTDR )
		//	dpintdrselect( pTDRset[VIOsel] );

		///////////////////////////////////////////
		//	                  +- STRn
		//					  |+- SCK
		//                    ||+- SDI
		//					  |||
		//					  vvv
		dpinforce( "SPI_IN", "110", Vinhi[VIOsel], Vinlo[VIOsel], MS_ALL );
		
		dpinviset( "GHx", DPIN_LOAD, Vinhi[VIOsel]*0.5, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Reference for SDO Buffer, 500 Ohm R pullup to Voltage source
 
#if 0
		///////////////////
		// Read known data
		///////////////////
		//	Begin by trying to read (only) known data from configuration ports
		if( !GetUserSwitch( CLEAR_EEPROM ) )									// everywhere but probe & forced EEPROM clearing
		{

			// Read all stable/readable customer ports for default values, so they can be previewed prior to logging/failing...
			//
			for( int p = 0; p < gCUST_PORT_CNT; ++p )
			{
				for( site = MS_SITE1; site < NUM_SITES; ++site )
					gCustomerData[p].actData[site] = 0x1FF;						// init all bits in all sites for every port

				if( gCustomerData[p].specMap )
				{																// for enabled sites & readable ports...
					Read_Serial( gCustomerData[p].portAdrs, useTwc? SERIAL_READ_Twc:SERIAL_READ_Tnom );
					FOR_EACH_SITE( site )										//  read and store the config data
					{
						gCustomerData[p].actData[site] = (0x1FF & part_data[site].register_readback);
						if( p == W_MOD_R_REG )
							savedConfigData[site] = gCustomerData[p].actData[site] << 1;	// (account for parity bit)
					}
				}
			}

			for( int p = 0; p < gCUST_PORT_CNT; ++p )							// datalog them now
			{
				if( gCustomerData[p].specMap )
				{
					SetSubTestNumber( SubTestNmbr[DSIndex] );
					FOR_EACH_SITE( site )
						msLogResult( site, DSIndex, (double)gCustomerData[p].actData[site] );
					++DSIndex;
				}
			}
			if(fastBin()) return( msSiteStat( MS_ALL ) );
		}
		else
			DSIndex += 18;
#endif

		///////////////////
		// Write & Verify
		///////////////////
		//	Do write-modify-reads on an inoccuous register (CONFIG_1) to verify write operation at speed

		//	Start with all zeros; then walk a 1 from LSB to MSB through the 9 bits of <content>
		for( dataIN = 0, i = 0; i <= 9; ++i )				
		{
			walkReg.frame.fields.content = dataIN;
			serial.write( walkReg );
			serial.read( walkReg );
			dataIN = (0x1 << i);
		}
		serial.run( (char *)NULL, "Twc_queuedIO_" );

		for( i = 0; i <= 9; ++i )				
			FOR_EACH_SITE( site )
			{
				dataOUT = serial.dequeue( site );
				parity = dataOUT & 0x1;
				dataOUT >>= 1;
				msLogResult( site, DSIndex + i, (double)dataOUT );
			}
		DSIndex += 10;
		if( fastBin() ) return msSiteStat( MS_ALL );

		// Start with all ones; then walk a 0 from LSB to MSB through the 9 bits of <content>
		for( dataIN = ~0, i = 0; i <= 9; ++i )
		{
			walkReg.frame.fields.content = dataIN;
			serial.write( walkReg );
			serial.read( walkReg );
			dataIN = ~(0x1 << i);
		}
		serial.run( (char *)NULL, "Twc_queuedIO_" );

		for( i = 0; i <= 9; ++i )				
			FOR_EACH_SITE( site )
			{
				dataOUT = serial.dequeue( site );
				parity = dataOUT & 0x1;
				dataOUT >>= 1;
				msLogResult( site, DSIndex + i, (double)dataOUT );
			}
		DSIndex += 10;
	}

	// Restore the last-programmed data in config1
	serial.write( custMap.config1 );
	serial.run();


	/////////////////////////////////////////////////////////////
	//// Cleanup
	/////////////////////////////////////////////////////////////
	dpinviset( "GHx", DPIN_OFF, Vinhi[VIOsel]*0.5, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Reference for SDO Buffer, 500 Ohm R pullup to Voltage source

	if( product == A491061 )
	{
		apu12setcapload( VIO_APU_GP, APU12_FV, Vio[0], APU12_10V, APU12_100MA, Tramp( 2.5, 100, 0.1), APU12_PIN_TO_VI );
		//apu12set( VIO_APU_GP, APU12_FV, Vio[0], APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
		vioCtrl.b6.VLM = 0;
	}
	else
		vioCtrl.b7.VLR = 0;
	serial.write( vioCtrl );
	serial.run();

	// Restore the SPI port digital levels
	dpinlevel( "SPI_IN",	"Twc_queuedIO",     DIG_HI,     DIG_LO,  DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL );
	dpinlevel( "SPI_OUT",	"Twc_queuedIO", DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL,     RCV_HI,    RCV_LO, MS_ALL );	// VinHI = VIO - 0.4v

	for ( int labelNumber = 1; labelNumber <= numberTWCLabels; labelNumber++ )
	{
		char label[20];
		char suffix[4];

		itoa( labelNumber, suffix, 10 );
		strcpy( label, "Twc_queuedIO_");
		strcat(label, suffix);

		dpinlevel( "SPI_IN",	label,     DIG_HI,     DIG_LO,  DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL );
		dpinlevel( "SPI_OUT",	label, DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL,     RCV_HI,    RCV_LO, MS_ALL );	// VinHI = VIO - 0.4v
	}

	//alarmset	( ALARM_OVERRANGE, ON );
	//dpintdrselect( NULL );

	//apu12set( APU13_VLR_CPGND_GP,		APU12_OFF, 0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	//apu12set( APU2_CP1_LSSA_GP,			APU12_OFF, 0, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );
	//apu12set( APU0_LIN_GP,				APU12_OFF, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	//mpuset(   MPU_GP,					MPU_OFF, MPU_120V_40MA,0.0, 0.004, -0.004 );
	//sp100set( SPU3_UP4_VBB_S1_GP,		SP_FV, VBB_MIN_OPERATE, SP_100V, SP_100MA );
	//sp100set( SPU0_MTX_VBRG_UP1_CA_GP,	SP_FV, VBB_MIN_OPERATE, SP_100V, SP_1MA );
	//lwait( 1 MS );
	//apu12set( APU23_VREG_GP,APU12_FV, 0.0, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );
	//sp100clamp(SPU3_UP4_VBB_S1_GP, SP_NOCLAMP, SP_NOCLAMP, SP_NOCLAMP, SP_NOCLAMP );
	//sp100set( SPU2_MTX_VREG_UP3_CC_GP,	SP_OFF, VBB_MIN_OPERATE, SP_100V, SP_1MA );

	//sp100setcapload( SPU3_UP4_VBB_S1_GP,SP_FV, 0.0, SP_100V, SP_100MA, 1 );	//de-spike vbb neg
	//sp100set( SPU3_UP4_VBB_S1_GP,		SP_OFF, VBB_MIN_OPERATE, SP_100V, SP_100MA );

	//sp100set( SPU0_MTX_VBRG_UP1_CA_GP,	SP_OFF, VBB_MIN_OPERATE, SP_100V, SP_1MA );
	//apu12set( APU23_VREG_GP,			APU12_OFF, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );

	//matoff( MTX_SPU0H_GP, MTX1_VBRG_GP, FALSE);								// SPU0H to VBRG
	//matoff( MTX_SPU2H_GP, MTX2_MPU88A_H_HCM_GP, FALSE);						// SPU2H to IG via K38A

	//hcmuxoff( MPUH_HCM0_GP, HCMxD_Relay, HCMUX_WAIT_OFF );					// MPUH to LIN
	//cbitopen (
	//			C5_APUtoWDorGLA_also_IGorGHA,
	//			C7_2p2UFtoBLEEDERorVBB,
	//			C9_APUtoCP1orVREG,
	//			C12_VBRGtoVBBorMTX1,
	//			C15_VLR_NCorAPU, C35_LIN_APUtoDIRECTorPULLUP,
	//			C34_SDO_DPINorBUFFER,
	//			C19_SDOtoQMSorABUF
	//			);

	//dpinforce("DP4_SDO", "-", 5, 0.0, MS_ALL );

	////////////////////////////////
	//// Leave default relays closed
	////////////////////////////////
	//// gprclosem(	GPM_UP4_SPU_GP );										// Leave SPU3H on VBB
	//// cbitclose (
	//// C7_2p2UFtoBLEEDERorVBB,
	//// C11_2p2UFtoBLEEDERorVREG),
	//// C55_DGStoLGNDorAGND,													// DGS AGND p23 not LGND p24
	//// C56_GND_LSSX,
	//// C57_SxtoPGND,														// Leave Sx pins grounded
	//// C63_GPR_EN );

    return( msSiteStat( MS_ALL ) ); // Return w/status
} // END_ETS_PRGFLOW_FUNC


// Actual mode code
int actMode()
{
	int j, i;
	INT64 capture[1];
	double plotx[3500], ploty[1100];

	for( j = 0; j < 3500; ++j )
	{
		plotx[j] = 0.1 * j; // init results

		dpintimeset( "PinName", "VecLabel", "TsetName", DPIN_TS_NORMAL, DPIN_NF, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, 0.1 * j, DPIN_IGNORE_TIMING, MS_ALL );
		for( i = 0; i < 1100; ++i )
		{
			dpinlevelset( "PinName", "VecLabel", 5.0, 0.0, 7.0, (0.005 * i) - 0.1, 0.0, MS_ALL );
			mcurun( MCU_NOANALOG, "VecLabel" );
			dpingetcapturedata( "PinName", DPIN_CAPTDATA, 1, capture, 0 );
			if( (int)(capture[0]) == 0 )
			{
				ploty[j] = (0.005 * i) - 0.1;
				i = 1100;
			}
		}
	}
	return SUCCESS;
}

ETS_PRGFLOW_FUNC SPI_Timing( int DSIndex, LPCTSTR TestLabel )
{

    SetTestNumber( TestNmbr[DSIndex] );
    SetSubTestNumber( SubTestNmbr[DSIndex] );

	if( location == PROBETEST )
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

	// Steps:

	// power up
	apu12setcapload( VBB_APU_GP, APU12_FV, VBB_NOM, APU12_30V, APU12_100MA, Tramp( VBB_NOM, 100, 2.3), APU12_PIN_TO_VI );
	apu12set(VREG_APU_GP, APU12_FV, 14.5, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );
	dpinforce( "SPI_BUS", "1ZZ-", DIG_HI, DIG_LO );
	if( product == A491061 )
		apu12setcapload( VIO_APU_GP, APU12_FV, VIO_MIN, APU12_10V, APU12_100MA, Tramp( 2.5, 100, 0.1), APU12_PIN_TO_VI );
		//apu12set( VIO_APU_GP, APU12_FV, VIO_MIN, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );

	custMap.reset();
	tmMap.reset();											// power-up: clear/initialize the shadow-registers

	//////////////////////////////////////
	// Power-up the DUT
	if( product == A491061 )
	{
		dpinforce( "Enable", "1", DIG_HI, DIG_LO, MS_ALL );
	}
	else
	{
		apu12set( RESETN_APU_GP, APU12_FV, DIG_HI, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	}
	lwait( 5 MS );

	dpinperiod( (int)(MASTER_CLOCK_FREQ_50MHZ/(FREQ_10MHZ)));
	lwait( 1 MSEC );
	
	dpinviset( "GHx", DPIN_LOAD, DIG_HI*( temperature == HOT ? 0.25 : 0.5 ), DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Reference for SDO Buffer, 500 Ohm R pullup to Voltage source

	custMap.Mask0.frame.fields.content = 0x1FF;	//mask all faults
	custMap.Mask1.frame.fields.content = 0x1FF; //mask all faults
	custMap.Mask2.frame.fields.content = 0x1FF; //mask all faults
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

	serial.run();
	

    //////////////////////////////////////////////////////////////////////////////
	// SPI Timing Parameters
	///////////////////////////////////////////////////////////////////////////////

	//Run the worst case timing, this is paramters A,B,C,D,E,J,K
	// currently F and H are loosened due to buffer delay and capactive charging effects

	// debugging note: need to look at scope to see actual DUT response,
	// then adjust the pattern accordingly
	mcurun( MCU_NOANALOG, "SPI_Timing", 1 );
	
	int site, num_fails;
	DPIN_FAILSTR		FailData[10];

	int ds_index_temp = DSIndex;

	FOR_EACH_SITE(site)
	{
		DSIndex = ds_index_temp;

		num_fails = dpingetfaildata( "SDO", FailData, 10, site );

		 //SPI_Timing_specs_A_B_C_D_E_J_K_func
		 msLogResult( site, DSIndex++, num_fails );
	}

	int QTMU_GP = DIG_QTMU_DIGQTMU_GP, ctr = 0;
	double	Schmitt_high=5.0;

	RESULTS_STR	rsHrising [NUM_SITES];
	groupgetresults( rsHrising, NUM_SITES );

	FOR_EACH_SITE(site)
	{
		do
		{
			dpinrcvset("SDO", DPIN_RCV_IO, Schmitt_high*0.7, Schmitt_high*0.1, MS_ALL );
			dpinrcvset("SCK", DPIN_RCV_IO, DIG_HI*0.5, DIG_HI*0.1, MS_ALL );
			qtmumode( QTMU_GP, QTMU_TIMER, QTMU_ARMOUTOFF );
			
			// Timing H rising
			qtmustart(	QTMU_GP, "SCK", QTMU_RCVH, QTMU_NEG, 0, QTMU_NOFILTER, 0.0 );
			qtmustop(	QTMU_GP, "SDO", QTMU_RCVH, QTMU_POS, 0, QTMU_NOFILTER, 0.0 );

			lwait ( 1 MSEC );
			// Replaced the "FOR_EACH_SITE" with psq group
			qtmuarm( QTMU_GP, "PSQ_Share_0", 1, QTMU_EDGE, QTMU_POS );

			lwait ( 5 MSEC );
			mcurun(MCU_NOANALOG, "SPI_Timing_H_I" );

			//RESULTS_STR	rsHrising [NUM_SITES];
			rsHrising[site].value = qtmumt( QTMU_GP, QTMU_READTIME, 100, -1, -1, 1 )* (28.0/66.0);//bench correlation	
			//groupgetresults( rsHrising, NUM_SITES );

			if(rsHrising[site].value > 15 && rsHrising[site].value < 40)
				ctr = 5;
			else
				ctr++;
			
		}while(ctr<5);	
	}
			
	//msScaleDataAll( (28.0/66.0), rsHrising, NUM_SITES);	
	



	//in-line retest added as interim fix for repeatability issue - rvasquez - 15may2021
	//bool retest_again = false;
	
	/*FOR_EACH_SITE( site )
	{	
		if(rsHrising[site].value < 40)
		{
			retest_again = true;
		}
	}*/
	//if(retest_again)
	//{
	//	dpinrcvset("SDO", DPIN_RCV_IO, Schmitt_high*0.7, Schmitt_high*0.1, MS_ALL );
	//	dpinrcvset("SCK", DPIN_RCV_IO, DIG_HI*0.5, DIG_HI*0.1, MS_ALL );
	//	qtmumode( QTMU_GP, QTMU_TIMER, QTMU_ARMOUTOFF );
	//	
	//	// Timing H rising
	//	qtmustart(	QTMU_GP, "SCK", QTMU_RCVH, QTMU_NEG, 0, QTMU_NOFILTER, 0.0 );
	//	qtmustop(	QTMU_GP, "SDO", QTMU_RCVH, QTMU_POS, 0, QTMU_NOFILTER, 0.0 );

	//	lwait ( 1 MSEC );
	//	// Replaced the "FOR_EACH_SITE" with psq group
	//	qtmuarm( QTMU_GP, "PSQ_Share_0", 1, QTMU_EDGE, QTMU_POS );

	//	lwait ( 15 MSEC ); //More settling time -KMT
	//	mcurun(MCU_NOANALOG, "SPI_Timing_H_I" );

	//	RESULTS_STR	rsHrising [NUM_SITES];
	//	qtmumt( QTMU_GP, QTMU_READTIME, 100, -1, -1, 1 );
	//	groupgetresults( rsHrising, NUM_SITES );
	//	
	//	FOR_EACH_SITE(site)
	//	{
	//		rsHrising[site].value = rsHrising[site].value *(28.0/66.0); 	//bench correlation
	//	}
	//	//msScaleDataAll( (28.0/66.0), rsHrising, NUM_SITES);
	//}

	// SPI_Timing_specs_H_rising
	//SetTestNumber( TestNmbr[++DSIndex] );
	//msLogResultAll( DSIndex++, rsHrising );
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	//Timing I rising
	qtmustart(	QTMU_GP, "SCK", QTMU_RCVH, QTMU_NEG, 0, QTMU_NOFILTER, 0.0 );
	qtmustop(	QTMU_GP, "SDO", QTMU_RCVL, QTMU_POS, 0, QTMU_NOFILTER, 0.0 );
	dpinviset( "GHx", DPIN_LOAD, DIG_HI*0.1, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Reference for SDO Buffer, 500 Ohm R pullup to Voltage source


	// Replaced the "FOR_EACH_SITE" with psq grou
	qtmuarm( QTMU_GP, "PSQ_Share_0", 1, QTMU_EDGE, QTMU_POS );

	mcurun(MCU_NOANALOG, "SPI_Timing_H_I" );

	RESULTS_STR	rsIrising [NUM_SITES];
	qtmumt( QTMU_GP, QTMU_READTIME, 100, -1, -1, 1 );
	groupgetresults( rsIrising, NUM_SITES );
	
	// offset for schmitt trigger
	msOffsetDataAll( -20, rsIrising, NUM_SITES );
	
	msScaleDataAll( (9.0/25.0), rsIrising, NUM_SITES);	//bench correlation

	// SPI_Timing_specs_I_rising
	//SetTestNumber( TestNmbr[++DSIndex] );
	//msLogResultAll( DSIndex++, rsIrising );
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	dpinrcvset("SDO", DPIN_RCV_IO, Schmitt_high*0.9, Schmitt_high*0.3, MS_ALL );
	dpinrcvset("SCK", DPIN_RCV_IO, DIG_HI*0.5, DIG_HI*0.1, MS_ALL );
	dpinviset( "GHx", DPIN_LOAD, DIG_HI*0.5, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Reference for SDO Buffer, 500 Ohm R pullup to Voltage source

	//Timing H falling
	qtmustart(	QTMU_GP, "SCK", QTMU_RCVH, QTMU_NEG, 0, QTMU_NOFILTER, 0.0 );
	qtmustop(	QTMU_GP, "SDO", QTMU_RCVL, QTMU_NEG, 0, QTMU_NOFILTER, 0.0 );

	lwait ( 1 MSEC );
	// Replaced the "FOR_EACH_SITE" with psq grou
	qtmuarm( QTMU_GP, "PSQ_Share_0", 1, QTMU_EDGE, QTMU_POS );

	lwait ( 1 MSEC );
	mcurun(MCU_NOANALOG, "SPI_Timing_H_I_2" );

	RESULTS_STR	rsHfalling [NUM_SITES];
	qtmumt( QTMU_GP, QTMU_READTIME, 100, -1, -1, 1 );
	groupgetresults( rsHfalling, NUM_SITES );
	
	msScaleDataAll( (28.0/47.0), rsHfalling, NUM_SITES);	//bench correlation

	// SPI_Timing_specs_H_falling
	//SetTestNumber( TestNmbr[++DSIndex] );
	//msLogResultAll( DSIndex++, rsHfalling );
	if(fastBin()) return( msSiteStat( MS_ALL ) );
	
	//Timing I falling
	qtmustart(	QTMU_GP, "SCK", QTMU_RCVH, QTMU_NEG, 0, QTMU_NOFILTER, 0.0 );
	qtmustop(	QTMU_GP, "SDO", QTMU_RCVH, QTMU_NEG, 0, QTMU_NOFILTER, 0.0 );
	dpinviset( "GHx", DPIN_LOAD, DIG_HI*0.1, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Reference for SDO Buffer, 500 Ohm R pullup to Voltage source

	// Replaced the "FOR_EACH_SITE" with psq grou
	qtmuarm( QTMU_GP, "PSQ_Share_0", 1, QTMU_EDGE, QTMU_POS );

	mcurun(MCU_NOANALOG, "SPI_Timing_H_I_2" );

	RESULTS_STR	rsIfalling [NUM_SITES];
	qtmumt( QTMU_GP, QTMU_READTIME, 100, -1, -1, 1 );
	groupgetresults( rsIfalling, NUM_SITES );
	
	// offset for schmitt trigger
	msOffsetDataAll( -20, rsIfalling, NUM_SITES );
	
	msScaleDataAll( (9.0/40.0), rsIfalling, NUM_SITES);	//bench correlation

	
	// SPI_Timing_specs_I_falling
	//SetTestNumber( TestNmbr[++DSIndex] );
	//msLogResultAll( DSIndex++, rsIfalling );
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	dpinrcvset("SDO", DPIN_RCV_IO, Schmitt_high*0.7, Schmitt_high*0.3, MS_ALL );
	dpinrcvset("STRn", DPIN_RCV_IO, DIG_HI*0.9, DIG_HI*0.1, MS_ALL );

	//Timing G rising
	qtmustart(	QTMU_GP, "STRn", QTMU_RCVL, QTMU_POS, 0, QTMU_NOFILTER, 0.0 );
	qtmustop(	QTMU_GP, "SDO", QTMU_RCVL, QTMU_POS, 0, QTMU_NOFILTER, 0.0 );
	dpinviset( "GHx", DPIN_LOAD, DIG_HI*0.5, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Reference for SDO Buffer, 500 Ohm R pullup to Voltage source

	// D15 is used as a pullup/pulldown via xR60
	dpinforce( "CSout", "1", DIG_HI, DIG_LO, MS_ALL );

	// Replaced the "FOR_EACH_SITE" with psq grou
	qtmuarm( QTMU_GP, "PSQ_Share_0", 1, QTMU_EDGE, QTMU_POS );

	mcurun(MCU_NOANALOG, "SPI_Timing_G_Rising" );
	
	RESULTS_STR	rsGrising [NUM_SITES];
	qtmumt( QTMU_GP, QTMU_READTIME, 100, -1, -1, 1 );
	groupgetresults( rsGrising, NUM_SITES );

	// offset for schmitt trigger
	msOffsetDataAll( -20, rsGrising, NUM_SITES );
	
	msScaleDataAll( (14.0/48.0), rsGrising, NUM_SITES);	//bench correlation

	
	// SPI_Timing_specs_G_falling
	//SetTestNumber( TestNmbr[++DSIndex] );
	//msLogResultAll( DSIndex++, rsGrising );
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	dpinrcvset("SDO", DPIN_RCV_IO, Schmitt_high*0.7, Schmitt_high*0.3, MS_ALL );
	dpinrcvset("STRn", DPIN_RCV_IO, DIG_HI*0.9, DIG_HI*0.1, MS_ALL );

	//Timing G falling
	qtmustart(	QTMU_GP, "STRn", QTMU_RCVL, QTMU_POS, 0, QTMU_NOFILTER, 0.0 );
	qtmustop(	QTMU_GP, "SDO", QTMU_RCVH, QTMU_NEG, 0, QTMU_NOFILTER, 0.0 );

	// D15 is used as a pullup/pulldown via xR60
	dpinforce( "CSout", "0", DIG_HI, DIG_LO, MS_ALL );

	// Replaced the "FOR_EACH_SITE" with psq grou
	qtmuarm( QTMU_GP, "PSQ_Share_1", 1, QTMU_EDGE, QTMU_POS );

	mcurun(MCU_NOANALOG, "SPI_Timing_G_Falling" );
	
	RESULTS_STR	rsGfalling [NUM_SITES];
	qtmumt( QTMU_GP, QTMU_READTIME, 100, -1, -1, 1 );
	groupgetresults( rsGfalling, NUM_SITES );
	
	msScaleDataAll( (14.0/55.0), rsGfalling, NUM_SITES);	//bench correlation

	
	msLogResultAll( DSIndex++, rsHrising);
	msLogResultAll( DSIndex++, rsHfalling);
	msLogResultAll( DSIndex++, rsIrising);
	msLogResultAll( DSIndex++, rsIfalling);
	msLogResultAll( DSIndex++, rsGrising);
	msLogResultAll( DSIndex++, rsGfalling);
	if(fastBin()) return( msSiteStat( MS_ALL ) );
	
	// Strobe high time for registers 16 and 17

	const int addressMask	= 0x0F;

	int brdgDsblMode[]		= {0xA0, 0x23, 0x61};
	int QAWDActiveMode[]	= {0xA1, 0x78, 0x98};
	int QandALookup[]		= {0xA5, 0x1D, 0xD7, 0x6E, 0xFE, 0xF3, 0x3E, 0xC4, 0xAD, 0x8F, 0x2F, 0x09, 0xC6, 0xCA, 0x46, 0x10};
	int QandAAddress[2][NUM_SITES];
	int response;
	int deltaAddress;

	customer16	QnA_WatchDogAddress;
	customer16	QnA_WatchDogResponse[NUM_SITES];
	customer17	lWDMode;

	UWORD programmedMode;


	for ( int seqWord = 0; seqWord < 3; ++seqWord )
	{
		lWDMode.frame.fields.content = brdgDsblMode[seqWord];
		serial.write( lWDMode );
		lwait( 5 MS );
	}
	serial.read( lWDMode );

	for ( int seqWord = 0; seqWord < 3; ++seqWord )
	{
		lWDMode.frame.fields.content = QAWDActiveMode[seqWord];
		serial.write( lWDMode );
		lwait( 5 MS );
	}
	serial.read( lWDMode );
	serial.read( QnA_WatchDogAddress );	// Get first QnA address.
	
	lwait( 5 MS );
	serial.run( (char *)NULL, "Reg16_17_queuedIO_" );

	for ( int modeNumber = 0; modeNumber < 2; ++modeNumber )
	{
		FOR_EACH_SITE( site )
		{
			programmedMode = serial.dequeue( site );
			programmedMode >>= 1;
			msLogResult( site, DSIndex, (double)programmedMode );
		}	
		DSIndex++;
		SetSubTestNumber( SubTestNmbr[DSIndex] );
	}


	// Get Q&A Address and look up answer.
	FOR_EACH_SITE( site )
	{
		QandAAddress[0][site] = serial.dequeue( site ) & addressMask;	// Only interested in the three LSBs.
		QandAAddress[0][site] >>= 1;
		response = ( (QandAAddress[0][site] >= 0x0) && (QandAAddress[0][site] <= 0xF) ) ? QandALookup[QandAAddress[0][site]] : 0x0;
		QnA_WatchDogResponse[site].bcom.QA = response;
	}

	// Now, write response, wait 1200 ns and get next address.
	serial.write( QnA_WatchDogResponse );
	serial.read( QnA_WatchDogAddress );
	serial.run( (char *)NULL, "Reg16_17_queuedIO_" );

	// Difference between second and first addresses should be 1.
	FOR_EACH_SITE( site )
	{
		QandAAddress[1][site] = serial.dequeue( site ) & addressMask;	// Only interested in the three LSBs.
		QandAAddress[1][site] >>= 1;
		deltaAddress = (QandAAddress[1][site] == 0x0 ? 0x10 : QandAAddress[1][site]) - QandAAddress[0][site];	// If address has cycled back to 0x0, set it to 0x10;
		msLogResult( site, DSIndex, (double)deltaAddress );
	}
	DSIndex++;
	SetSubTestNumber( SubTestNmbr[DSIndex] );

	// Reset Q & A Watchdog mode to default.
	for ( int seqWord = 0; seqWord < 3; ++seqWord )
	{
		lWDMode.frame.fields.content = brdgDsblMode[seqWord];
		serial.write( lWDMode );
	}
	serial.run( (char *)NULL, "Reg16_17_queuedIO_" );

	// Open Load Timout Functionality
	DPIN_FAILSTR		OpenLoadFailData[6];

	ds_index_temp = DSIndex;

	// For debug
#if 0

	serial.read( custMap.Diag0 );
	serial.read( custMap.Diag1 );
	serial.read( custMap.Diag2 );
	serial.read( custMap.Status );
	serial.read (custMap.config2);

	serial.run( );

	dpinforce("GATE_CONTROL_ALL", "000000", DIG_HI, DIG_LO, MS_ALL );
	custMap.config5.b6.AOL =1;
	custMap.verifyCmd1.b6.YOL = 1;
	custMap.Diag2.bcom.OL = 0;
	serial.write( custMap.config5 );
	serial.write( custMap.verifyCmd1 );
	serial.write( custMap.Diag2 );
	serial.run();
	serial.read( custMap.Status );
	serial.read( custMap.Diag2 );
	serial.run();
	UWORD dataOut1, dataOut2;
	FOR_EACH_SITE(site)
	{
		dataOut1 = serial.dequeue(site);
		dataOut2 = serial.dequeue(site);
		lwait( 1 MSEC );
	}
	serial.read( custMap.verifyCmd1 );
	serial.read( custMap.Diag2 );
	serial.run();
	FOR_EACH_SITE(site)
	{
		dataOut1 = serial.dequeue(site);
		dataOut2 = serial.dequeue(site);
		lwait( 1 MSEC );
	}
	dpinforce("GATE_CONTROL_ALL", "011000", DIG_HI, DIG_LO, MS_ALL );
	custMap.config5.b6.AOL =1;
	custMap.verifyCmd1.b6.YOL = 1;
	serial.write( custMap.config5 );
	serial.write( custMap.verifyCmd1 );
	serial.run();
	lwait( 10 MSEC );

	serial.read( custMap.Diag2 );
	serial.read( custMap.verifyCmd1 );
	serial.run();
	FOR_EACH_SITE(site)
	{
		dataOut1 = serial.dequeue(site);
		dataOut2 = serial.dequeue(site);
		lwait( 1 MSEC );
	}
	lwait(100 MSEC);
	serial.read( custMap.verifyCmd1 );
	serial.read( custMap.Diag2 );
	serial.run();
	FOR_EACH_SITE(site)
	{
		dataOut1 = serial.dequeue(site);
		dataOut2 = serial.dequeue(site);
		lwait( 1 MSEC );
	}
#endif
	// end for debug

	mcurun( MCU_NOANALOG, "OpenLoadTimeout", 1 );

	FOR_EACH_SITE(site)
	{
		DSIndex = ds_index_temp;

		num_fails = dpingetfaildata( "SDO", OpenLoadFailData, 6, site );

		msLogResult( site, DSIndex++, num_fails );
	}


	// SPI_Timing_specs_I_falling
	//SetTestNumber( TestNmbr[++DSIndex] );
	//msLogResultAll( DSIndex++, rsGfalling );
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	dpinforce( "CSout", "-", DIG_HI, DIG_LO, MS_ALL );

	//////////////////////////////////////
	// Power-down the DUT
	if( product == A491061 )
	{
		dpinforce( "Enable", "0", DIG_HI, DIG_LO, MS_ALL );
	}
	else
	{
		apu12set( RESETN_APU_GP, APU12_FV, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	}
	lwait( 5 MS );

	qtmumode( QTMU_GP, QTMU_OFF, QTMU_ARMOUTOFF );
	dpinviset( "GHx", DPIN_OFF, DIG_HI*0.5, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Reference for SDO Buffer, 500 Ohm R pullup to Voltage source




	return( msSiteStat( MS_ALL ) ); // Return w/status
}; // END_ETS_PRGFLOW_FUNC



// Test Function: SPI_Timing
int	 spare_spi_timing(int DSIndex, LPCTSTR TestLabel )
{

	static double Vio[] =		{ VIO_MIN, VIO_MAX };
	static double Vinlo[] =		{ DIG_LO,  DIG_LO };
	static double Vinhi[] =		{ DIG_HI,  DIG_HI_5V };
	static double Voutlo[] =	{ RCV_LO,  RCV_LO };
	static double Vouthi[] =	{ RCV_HI,  RCV_HI_5V };

	double	tSckh,
			tSckl,
			tSdih,
			tStld,
			tStlg,
			tSdis,
			tSdov,
			tSdoe,
			tSdod;

	int		whichLevel,
			VIOsel;

	config6 vioCtrl;
	Mask0	mask0;
	Mask1	mask1;
	Mask2	mask2;
	Status	status;

	LPCTSTR	tSckhName = "T_sckh",
			tScklName = "T_sckl",
			tSdihName = "T_sdih",
			tStldName = "T_stld",
			tStlgName = "T_stlg",
			tSdisName = "T_sdis",
			tSdovName = "T_sdov",
			tSdoeName = "T_sdoe",
			tSdodName = "T_sdod";

	int	edge;


    //////////////////////////////////////
    // Update test numbering information
    SetTestNumber( TestNmbr[DSIndex] );
    SetSubTestNumber( SubTestNmbr[DSIndex] );

	if( location != PACKAGETEST )			// package only for now
		return( msSiteStat( MS_ALL ) );
     
	spare_spi_timing(DSIndex, TestLabel);
	return( msSiteStat( MS_ALL ) );


    /////////////////////////
    // Already connected and powered up by default.

	// Set initial timing state.
	tSckh = atof( DScomment( (char *)tSckhName ) );
	tSckl = atof( DScomment( (char *)tScklName ) );
	tSdih = atof( DScomment( (char *)tSdihName ) );
	tStld = atof( DScomment( (char *)tStldName ) );
	tStlg = atof( DScomment( (char *)tStlgName ) );
	tSdis = atof( DScomment( (char *)tSdisName ) );
	tSdov = atof( DScomment( (char *)tSdovName ) );
	tSdoe = atof( DScomment( (char *)tSdoeName ) );
	tSdod = atof( DScomment( (char *)tSdodName ) );

	SPISpec2DigitalEdge( "STRn", "SCK", "SDI", "SDO", "SPIchar_queuedIO", "SPIchar", tSckh, tSckl, tSdih, tStld, tStlg, tSdis, tSdov, tSdoe, tSdod );

	// Force a fault to make sure that MSB of status register is high. (Needed to test Data Out Enable time)
	// MSB of status register will be high by default after power-up.
	devicePowerOnReset();
	
	for( VIOsel = 0; VIOsel < 2; ++VIOsel )							// For VIO = 3.3v & 5.0v...
	{
		//static char *pTDRset[] = {"SPIPinsVIO_0", "SPIPinsVIO_1"};

		if( product == A491061 )
		{
			apu12setcapload( VIO_APU_GP, APU12_FV, Vio[VIOsel], APU12_10V, APU12_100MA, Tramp( 2.5, 100, 0.1), APU12_PIN_TO_VI );
			//apu12set( VIO_APU_GP, APU12_FV, Vio[VIOsel], APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
			vioCtrl.b6.VLM = VIOsel;
		}
		else
			vioCtrl.b7.VLR = VIOsel;

		serial.write( vioCtrl );	
		serial.run();
		lwait( 10 MSEC );

		// Set the vector's output levels [VIO = 0 (3.3v nom) or VIO = 1 (5v nom)]

		// Write...
		dpinlevel( "SPI_IN",	"SPIchar_queuedIO",     Vinhi[VIOsel],     Vinlo[VIOsel],  DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL );
		dpinlevel( "SPI_OUT",	"SPIchar_queuedIO", DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL,     Vouthi[VIOsel],    Voutlo[VIOsel], MS_ALL );	// VinHI = VIO - 0.4v

		//if( gUsingTDR )
		//	dpintdrselect( pTDRset[VIOsel] );


		for ( edge = Sckh; edge <= Stlg; edge++ )
		{
			///////////////////////////////////////////
			//	                  +- STRn
			//					  |+- SCK
			//                    ||+- SDI
			//					  |||
			//					  vvv
			dpinforce( "SPI_IN", "110", Vinhi[VIOsel], Vinlo[VIOsel], MS_ALL );
			sweepEdgeDown( "STRn",  "SCK", "SDI", "SDO", "SPIchar_queuedIO", "SPIchar", tSckh, tSckl, tSdih, tStld, tStlg, tSdis, tSdov, tSdoe, tSdod, DSIndex++, edge );
		}

		dpinforce( "SPI_IN", "110", Vinhi[VIOsel], Vinlo[VIOsel], MS_ALL );
		sweepStrhEdgeDown( "STRn",  "SCK", "SDI", "SDO", "SPIchar_queuedIO", "SPIchar", tSckh, tSckl, tSdih, tStld, tStlg, tSdis, tSdov, tSdoe, tSdod, DSIndex++ );

		dpinforce( "SPI_IN", "110", Vinhi[VIOsel], Vinlo[VIOsel], MS_ALL );
		sweepEdgeDown( "STRn",  "SCK", "SDI", "SDO", "SPIchar_queuedIO", "SPIchar", tSckh, tSckl, tSdih, tStld, tStlg, tSdis, tSdov, tSdoe, tSdod, DSIndex++, Sdoe );

		dpinforce( "SPI_IN", "110", Vinhi[VIOsel], Vinlo[VIOsel], MS_ALL );
		sweepEdgeUp( "STRn",  "SCK", "SDI", "SDO", "SPIchar_queuedIO", "SPIchar", tSckh, tSckl, tSdih, tStld, tStlg, tSdis, tSdov, tSdoe, tSdod, DSIndex++, Sdod );

		dpinforce( "SPI_IN", "110", Vinhi[VIOsel], Vinlo[VIOsel], MS_ALL );
		sweepEdgeDown( "STRn",  "SCK", "SDI", "SDO", "SPIchar_queuedIO", "SPIchar", tSckh, tSckl, tSdih, tStld, tStlg, tSdis, tSdov, tSdoe, tSdod, DSIndex++, Sdov );

		dpinforce( "SPI_IN", "110", Vinhi[VIOsel], Vinlo[VIOsel], MS_ALL );
		sweepEdgeUp( "STRn",  "SCK", "SDI", "SDO", "SPIchar_queuedIO", "SPIchar", tSckh, tSckl, tSdih, tStld, tStlg, tSdis, tSdov, tSdoe, tSdod, DSIndex++, Sdoh );

		for ( edge = Sdis; edge <= Sdih; edge++ )
		{
			dpinforce( "SPI_IN", "110", Vinhi[VIOsel], Vinlo[VIOsel], MS_ALL );
			sweepEdgeDown( "STRn",  "SCK", "SDI", "SDO", "SPIchar_queuedIO", "SPIchar", tSckh, tSckl, tSdih, tStld, tStlg, tSdis, tSdov, tSdoe, tSdod, DSIndex++, edge );
		}
	}     
     
    /////////////////////////
    // Clean Up Code
    //     SAMPLE: fssset( GP_FSS, FSS_OFF, 0.0, FSS_100MA, FSS_NOCLAMP, FSS_NOCLAMP );
    //             hvmatclr();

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
     
    return( msSiteStat( MS_ALL ) ); // Return w/status
} 

void sweepEdgeDown( LPCTSTR strobePin,  LPCTSTR clockPin, LPCTSTR dataInPin, LPCTSTR dataOutPin, LPCTSTR label, LPCTSTR tsName, double tSckh, double tSckl, double tSdih, double tStld, double tStlg, double tSdis, double tSdov, double tSdoe, double tSdod, int DSIndex,
				int whichEdge )
{
	double	iTsckh, iTsckl, tV, tTest, tStart;
	double	minTime[NUM_SITES];

	bool	writePassed[] = { true, true, true, true };

	int	site;


    SetTestNumber( TestNmbr[DSIndex] );
    SetSubTestNumber( SubTestNmbr[DSIndex] );

	tV = tSckh + tSckl;

	switch (whichEdge)
	{
		case Sckh:
			tStart = tSckh;
			break;

		case Sckl:
			tStart = tSckl;
			break;

		case Stld:
			tStart = tStld;
			break;

		case Stlg:
			tStart = tStlg;
			break;

		case Sdov:
			tStart = tSdov;
			break;

		case Sdis:
			tStart = tSdis;
			break;

		case Sdih:
			tStart = tSdis;
			break;
	}

	FOR_EACH_SITE( site )
		minTime[site] = tStart;

	for ( tTest = tStart; tTest > 0.0; tTest -= 1.0 )
	{
		switch (whichEdge)
		{
			case Sckh:
				iTsckh = tTest;
				iTsckl = tV - tTest;
				SPISpec2DigitalEdge( strobePin, clockPin, dataInPin, dataOutPin, label, tsName, iTsckh, iTsckl, tSdih, tStld, tStlg, tSdis, tSdov, tSdoe, tSdod );
				break;

			case Sckl:
				iTsckl = tTest;
				iTsckh = tV - tTest;
				SPISpec2DigitalEdge( strobePin, clockPin, dataInPin, dataOutPin, label, tsName, iTsckh, iTsckl, tSdih, tStld, tStlg, tSdis, tSdov, tSdoe, tSdod );
				break;

			case Stld:
				SPISpec2DigitalEdge( strobePin, clockPin, dataInPin, dataOutPin, label, tsName, tSckh, tSckl, tSdih, tTest, tStlg, tSdis, tSdov, tSdoe, tSdod );
				break;

			case Stlg:
				SPISpec2DigitalEdge( strobePin, clockPin, dataInPin, dataOutPin, label, tsName, tSckh, tSckl, tSdih, tStld, tTest, tSdis, tSdov, tSdoe, tSdod );
				break;

			case Sdov:
				SPISpec2DigitalEdge( strobePin, clockPin, dataInPin, dataOutPin, label, tsName, tSckh, tSckl, tSdih, tStld, tStlg, tSdis, tTest, tSdoe, tSdod );
				break;

			case Sdis:
				SPISpec2DigitalEdge( strobePin, clockPin, dataInPin, dataOutPin, label, tsName, tSckh, tSckl, tSdih, tStld, tStlg, tTest, tSdov, tSdoe, tSdod );
				break;

			case Sdih:
				SPISpec2DigitalEdge( strobePin, clockPin, dataInPin, dataOutPin, label, tsName, tSckh, tSckl, tTest, tStld, tStlg, tSdis, tSdov, tSdoe, tSdod );
				break;
		}

		writeAndVerify( writePassed, label, dataOutPin );
		
		FOR_EACH_SITE( site )
			if ( writePassed[site] )
				minTime[site] = tTest;
	}

	SPISpec2DigitalEdge( strobePin, clockPin, dataInPin, dataOutPin, label, tsName, tSckh, tSckl, tSdih, tStld, tStlg, tSdis, tSdov, tSdoe, tSdod );

	FOR_EACH_SITE( site )
		msLogResult( site, DSIndex, minTime[site] );
}

void sweepStrhEdgeDown( LPCTSTR strobePin,  LPCTSTR clockPin, LPCTSTR dataInPin, LPCTSTR dataOutPin, LPCTSTR label, LPCTSTR tsName, double tSckh, double tSckl, double tSdih, double tStld, double tStlg, double tSdis, double tSdov, double tSdoe, double tSdod, int DSIndex )
{
	const double	tStldMax = 140,
					tStlgMax = 110;

	double	iTsckh, iTsckl, tV, tTest, tStart, tEnd, tStrh;
	double	minTime[NUM_SITES];

	bool	writePassed[] = { true, true, true, true };

	int	site, whichEdge;


    SetTestNumber( TestNmbr[DSIndex] );
    SetSubTestNumber( SubTestNmbr[DSIndex] );

	tV = tSckh + tSckl;

	tStart = tStlg;

	FOR_EACH_SITE( site )
		minTime[site] = tStart;

	for ( whichEdge = Stld; whichEdge <= Stlg; whichEdge++ )
	{
		if ( whichEdge == Stld )
		{
			tStart = tStld;
			tEnd = tStldMax;
		}
		else
		{
			tStart = tStlg;
			tEnd = tStlgMax;
		}
		for ( tTest = tStart; tTest <= tEnd; tTest += 1.0 )
		{
			if ( whichEdge == Stld )
			{
				tStrh = 5*tV + tSdih + tSckh - tSdis - tStlg - tTest;
				SPISpec2DigitalEdge( strobePin, clockPin, dataInPin, dataOutPin, label, tsName, tSckh, tSckl, tSdih, tTest, tStlg, tSdis, tSdov, tSdoe, tSdod );
			}
			else
			{
				tStrh = 5*tV + tSdih + tSckh - tSdis - tTest - tStldMax;
				SPISpec2DigitalEdge( strobePin, clockPin, dataInPin, dataOutPin, label, tsName, tSckh, tSckl, tSdih, tStldMax, tTest, tSdis, tSdov, tSdoe, tSdod );
			}

			writeAndVerify( writePassed, label, dataOutPin );
			
			FOR_EACH_SITE( site )
				if ( writePassed[site] )
					minTime[site] = tStrh;			
		}
	}

	SPISpec2DigitalEdge( strobePin, clockPin, dataInPin, dataOutPin, label, tsName, tSckh, tSckl, tSdih, tStld, tStlg, tSdis, tSdov, tSdoe, tSdod );

	FOR_EACH_SITE( site )
		msLogResult( site, DSIndex, minTime[site] );
}

void sweepEdgeUp( LPCTSTR strobePin,  LPCTSTR clockPin, LPCTSTR dataInPin, LPCTSTR dataOutPin, LPCTSTR label, LPCTSTR tsName, double tSckh, double tSckl, double tSdih, double tStld, double tStlg, double tSdis, double tSdov, double tSdoe, double tSdod, int DSIndex,
				int whichEdge )
{
	const double timeIncrement = 1.0;
	double	iTsckh, iTsckl, tV, tTest, tEnd, tStart, tSdoh;
	double	maxTime[NUM_SITES];

	bool	writePassed[] = { true, true, true, true };

	int	site;


    SetTestNumber( TestNmbr[DSIndex] );
    SetSubTestNumber( SubTestNmbr[DSIndex] );

	tV = tSckh + tSckl;

	switch ( whichEdge )
	{
		case Sdod:
			tEnd = tSdod;
			tStart = 0.0;
			break;

		case Sdoh:
			tStart = 0;
			tEnd = tSdov;
			break;
			
	}

	FOR_EACH_SITE( site )
		maxTime[site] = 0.0;

	for ( tTest = tStart; tTest <= tEnd; tTest += timeIncrement )
	{
		switch( whichEdge )
		{
			case Sdod:
				SPISpec2DigitalEdge( strobePin, clockPin, dataInPin, dataOutPin, label, tsName, tSckh, tSckl, tSdih, tStld, tStlg, tSdis, tSdov, tSdoe, tTest );
				break;

			case Sdoh:
				tSdoh = tTest + tV;
				SPISpec2DigitalEdge( strobePin, clockPin, dataInPin, dataOutPin, label, tsName, tSckh, tSckl, tSdih, tStld, tStlg, tSdis, tSdoh, tSdoe, tSdod );
				break;
		}
		
		writeAndVerify( writePassed, label, dataOutPin );
		
		FOR_EACH_SITE( site )
			if ( writePassed[site] )
				maxTime[site] = tTest;
	}

	SPISpec2DigitalEdge( strobePin, clockPin, dataInPin, dataOutPin, label, tsName, tSckh, tSckl, tSdih, tStld, tStlg, tSdis, tSdov, tSdoe, tSdod );

	FOR_EACH_SITE( site )
		msLogResult( site, DSIndex, maxTime[site] );
}

void writeAndVerify( bool *writePassed, LPCTSTR label, LPCTSTR dataOutPin )
{
	const char *underscore = "_";

	UWORD	dataIN, dataOUT, parity;

	config1	walkReg;

	int		i, site;

	char	*labelName;

	const size_t	labelLength = strlen(label);

	bool	parityPassed;


	///////////////////
	// Write & Verify
	///////////////////
	//	Do write-modify-reads on an inoccuous register (CONFIG_1) to verify write operation at speed

	labelName = (char *)malloc( labelLength + 2 );

	memcpy( labelName, label, labelLength );
	memcpy( labelName + labelLength, underscore, 2 );

	//	Walk a 1 from LSB to MSB through the 9 bits of <content>
	for( dataIN = 1, i = 0; i < 9; ++i )				
	{
		walkReg.frame.fields.content = (dataIN << i);
		serial.write( walkReg );
		serial.read( walkReg );
	}
	serial.run( (char *)NULL, labelName );

	FOR_EACH_SITE( site )
	{
		writePassed[site] = dpingetfaildata( dataOutPin, NULL, 1, site ) == 0 ? true : false;

		if ( writePassed[site] )
			for( i = 0; i < 9; ++i )				
			{
				dataOUT = serial.dequeue( site, &parityPassed );
				parity = dataOUT & 0x1;
				dataOUT >>= (i + 1);	// Discard parity bit.
				writePassed[site] = (dataOUT == 1 ) && parityPassed;
			}
	}

	// Walk a 0 from LSB to MSB through the 9 bits of <content>
	for( dataIN = 1, i = 0; i < 9; ++i )
	{
		walkReg.frame.fields.content = ~(dataIN << i);
		serial.write( walkReg );
		serial.read( walkReg );
	}
	serial.run( (char *)NULL, labelName );

	FOR_EACH_SITE( site )
	{
		writePassed[site] = writePassed[site] && (dpingetfaildata( dataOutPin, NULL, 1, site ) == 0 ? true : false);

		if ( writePassed[site] )
			for( i = 0; i < 9; ++i )				
			{
				dataOUT = serial.dequeue( site, &parityPassed );
				parity = dataOUT & 0x1;
				dataOUT >>= (i + 1);
				writePassed[site] = ((dataOUT & 0x1) == 0) && parityPassed;
			}
	}

	// Restore the last-programmed data in config1
	serial.write( custMap.config1 );
	serial.run();

	free( labelName );
}

void devicePowerOnReset()
{
	///////////////////////////////////////////
	//	                  +- STRn
	//					  |+- SCK
	//                    ||+- SDI
	//					  |||
	//					  vvv
	dpinforce( "SPI_IN", "000", DIG_HI, DIG_LO, MS_ALL );	

	if( product == A491061 )								// 49107 uses RESETn & 49106 uses ENABLE to signal "power-up asleep" mode
	{
		dpinforce( "Enable", "0", DIG_HI, DIG_LO, MS_ALL );
		apu12set(OOR_APU_GP, APU12_FV, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	}
	else
		apu12set( RESETN_APU_GP, APU12_FV, DIG_LO, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );	

	apu12set(VREG_APU_GP, APU12_FV, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

	apu12set( VBB_APU_GP, APU12_FV, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

	lwait( 5 MSEC );

	apu12set( VBB_APU_GP, APU12_FV, VBB_NOM, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

	apu12set(VREG_APU_GP, APU12_FV, 14.5, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	
	if( product == A491061 )								// 49107 uses RESETn & 49106 uses ENABLE to signal "power-up asleep" mode
	{
		dpinforce( "Enable", "1", DIG_HI, DIG_LO, MS_ALL );
		apu12set(OOR_APU_GP, APU12_FV, VOOR_MIN, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	}
	else
		apu12set( RESETN_APU_GP, APU12_FV, DIG_HI, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );	

	dpinforce( "SPI_IN", "110", DIG_HI, DIG_LO, MS_ALL );

	lwait( 1 MS );
	Test_Mode_Key();	// unlock the test mode registers
	lwait( 1 MS );
}


// SPI_Timing from 49100


#include	"includes.h"
// Test Function: OfflineDiags
ETS_PRGFLOW_FUNC OfflineDiags( int DSIndex, LPCTSTR TestLabel )
{
	const bool characterization = false;

	int DSindexTemp;


    //////////////////////////////////////
    // Update test numbering information
    SetTestNumber( TestNmbr[DSIndex] );
    SetSubTestNumber( SubTestNmbr[DSIndex] );
 
	if( location == PROBETEST )
		return( msSiteStat( MS_ALL ) ); // Return w/status
 
	unsigned long	readback, bits, faults, statusMask;
	int	site, phase;

	const unsigned long statusMask_06 = temperature == HOT ? 0x5BBF : 0x5FBF;
	const unsigned long statusMask_07 = temperature == HOT ? 0x133F : 0x5F3F;
	const unsigned long diag2Mask = 0x3FD;

	statusMask = product == A491061 ? statusMask_06 : statusMask_07;

	///////////////////////////////////////////////////////////////////////////
	// These are all the Offline and Online Self Diagnostic Tests for ASIL-D
	///////////////////////////////////////////////////////////////////////////

	cbitopen(	C57_GNDDISC_OR_SX_GP,		//release ground clamp from Sx
				C19_APUTOSA_OR_ENABLE_GP ); //APU to SA

	cbitclose(	C40_APUTOCSXM_OR_CP3_SB_CP5_GP,
				C41_APUTOCSXO_OR_CP2_CP6_SC_GP,
				C24_APUDISC_OR_SX_GP ); //connect APUs to Sx pins

	lwait( 3 MS );

	apu12set( SXPINS_GP, APU12_FV, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

	//////////////////////////////////////
	// Power-up the DUT
	if( product == A491061 )
		dpinforce( "Enable", "1", DIG_HI, DIG_LO, MS_ALL );
	else
	{
		apu12set( RESETN_APU_GP, APU12_FV, DIG_HI, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
		apu12set( POK_APU_GP, APU12_FV, DIG_HI, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
		dpinforce( "Enable", "1", DIG_HI, DIG_LO, MS_ALL );
	}

	lwait( 1 MS );

	apu12setcapload( VREG_APU_GP, APU12_FV, 14.5, APU12_30V, APU12_100MA, 1.5*Tramp( 15.5, 100, 2.3), APU12_PIN_TO_VI );

	dpinviset( "GHx", DPIN_LOAD, temperature == HOT ? 0.5 : DIG_HI*0.5, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Reference for SDO Buffer, 500 Ohm R pullup to Voltage source

	if( temperature == HOT )
		setSPIHalfSpeed();

	if ( product == A491071_5 )
	{
		custMap.config6.b7.VLR = 0;
		serial.write( custMap.config6 );
		serial.run();
	}

	// First, verify POR and FF bits are set. - not working - skip for now.
/*
	serial.read( custMap.Status );
	serial.run();

	FOR_EACH_SITE( site )
	{
		readback = serial.dequeue(site);
		bits = (readback & 0xA000)>>14;			// FF and POR bits (should be set after a power-on reset)
		msLogResult( site, DSIndex, bits );
	}
*/
	++DSIndex;
	SetSubTestNumber( SubTestNmbr[DSIndex] );

	// Second, verify no fault flags set.

	custMap.Mask0.frame.fields.content = 0x000;	//unmask all faults
	custMap.Mask1.frame.fields.content = 0x000; //unmask all faults
	custMap.Mask2.frame.fields.content = 0x000; //unmask all faults
	custMap.SOFault0.frame.fields.content = 0;	//do not stop on fault
	custMap.SOFault1.frame.fields.content = 0;	//do not stop on fault

	custMap.SOFault0.bcom.FWD = 1;	//stop of WD faults
	
	serial.write( custMap.Mask0 );
	serial.write( custMap.Mask1 );
	serial.write( custMap.Mask2 );
	serial.write( custMap.SOFault0 );
	serial.write( custMap.SOFault1 );
	if ( !(product == A491061) )
	{
		custMap.config6.b7.VLR = ( product == A491071_5 );
		serial.write( custMap.config6 );
	}
	serial.run();

	// first read to clear all latched faults
	serial.read( custMap.Diag0 );
	serial.read( custMap.Diag1 );
	serial.read( custMap.Diag2 );
	serial.read( custMap.Status );
	serial.run();

	serial.read( custMap.Status );
	serial.run();


	// second read to verify faults are cleared - for some reason, need to read registers one at a time
	serial.read( custMap.Status );
	serial.run();
	FOR_EACH_SITE( site )
	{
		readback = serial.dequeue(site);		// Status
		faults = ( readback & (product == A491061 ? 0xffff : 0x5f7f) ) >> 1;	// ignore parity bit
		
		if( temperature==HOT)
			msLogResult( site, DSIndex, faults & 0x9DFF );	// At hot TW and FF are set
		else
			msLogResult( site, DSIndex, faults );
	}
	DSIndex++;

	serial.read( custMap.Diag0 );
	serial.run();
	FOR_EACH_SITE( site )
	{
		readback = serial.dequeue(site);		// Diag0
		faults = ( readback & 0x3ff ) >> 1;		// ignore status and parity bits
		msLogResult( site, DSIndex, faults );
	}
	DSIndex++;

	serial.read( custMap.Diag1 );
	serial.run();
	FOR_EACH_SITE( site )
	{
		readback = serial.dequeue(site);		// Diag1
		faults = ( readback & 0x3ff ) >> 1;		// ignore status and parity bits
		msLogResult( site, DSIndex, faults );
	}
	DSIndex++;

	serial.read( custMap.Diag2 );
	serial.run();
	FOR_EACH_SITE( site )
	{
		readback = serial.dequeue(site);		// Diag2
		faults = ( readback & 0x3ff ) >> 1;		// ignore status and parity bits
		msLogResult( site, DSIndex, faults );
	}
	++DSIndex;
	SetSubTestNumber( SubTestNmbr[DSIndex] );

	Disable_QnA_WD();

/*
	custMap.Mask0.frame.fields.content = 0xFFF;	//mask all faults
	custMap.Mask1.frame.fields.content = 0xFFF; //mask all faults
	custMap.Mask2.frame.fields.content = 0xFFF; //mask all faults
*/
	// Unmask faults to check for crosstalk.
	custMap.Mask0.frame.fields.content = 0x180;	//Mask VDU, VDO
	custMap.Mask1.frame.fields.content = 0x200; //Mask VRO
	custMap.Mask2.frame.fields.content = 0x0; //unmask all faults

	//custMap.SOFault0.reset(); 
	//custMap.SOFault1.reset();
	
	custMap.SOFault0.clr(); //don't stop on fault, need output driver on for some tests
	custMap.SOFault1.clr();

	serial.write( custMap.Mask0 );
	serial.write( custMap.Mask1 );
	serial.write( custMap.Mask2 );
	serial.write( custMap.SOFault0 );
	serial.write( custMap.SOFault1 );

	serial.read( custMap.Diag0 );
	serial.read( custMap.Diag1 );
	serial.read( custMap.Diag2 );
	serial.read( custMap.Status );
	serial.run( (char *)NULL, "Twc_queuedIO_" );

	//////////////////////////////////////
    // Vreg UV
	//////////////////////////////////////
	custMap.Mask1.bcom.VRU = 0;	//turn back on
	custMap.verifyCmd0.bcom.YRU = 1;
	serial.write( custMap.Mask1 );

	serial.write( custMap.verifyCmd0 );
	serial.run();

	if (temperature == HOT)setSPIHalfSpeed();
	serial.read( custMap.Diag1 );
    serial.read( custMap.Diag0 );
	serial.read( custMap.Diag2 );
	serial.read( custMap.Status );

	serial.run();

	FOR_EACH_SITE( site )
	{
		readback = serial.dequeue(site);
		bits = (readback & 0x100)>>8;	
		msLogResult( site, DSIndex, bits );


        // all other bits should be 0.

		bits = (readback & 0x2ff) >> 1;

		readback = serial.dequeue(site);	// readback from Diag0
		bits += (readback & 0x3ff) >>1;

		readback = serial.dequeue(site);	// readback from Diag2
		bits += (readback & 0x3ff) >>1;

		readback = serial.dequeue(site);	// readback from Status
		bits += (readback & statusMask) >>1;

		
		msLogResult( site, DSIndex+1, bits );



	}
	DSIndex += 2;
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	//custMap.Mask1.bcom.VRU = 1;	//reset Mask
	custMap.verifyCmd0.bcom.YRU = 0;
	//serial.write( custMap.Mask1 );
	serial.write( custMap.verifyCmd0 );
	serial.read( custMap.Diag0 );
	serial.read( custMap.Diag1 );
	serial.read( custMap.Diag2 );
	serial.read( custMap.Status );
	serial.run();

	//////////////////////////////////////
    // Vreg OV
	//////////////////////////////////////
	custMap.Mask1.bcom.VRO = 0;	//turn back on
	custMap.verifyCmd0.bcom.YRO = 1;
	serial.write( custMap.Mask1 );
	serial.write( custMap.verifyCmd0 );
	serial.run( (char *)NULL, "Twc_queuedIO_" );
	lwait( 1 MS );
	serial.read( custMap.Diag1 );
    serial.read( custMap.Diag0 );
	serial.read( custMap.Diag2 );
	serial.read( custMap.Status );
	serial.run( (char *)NULL, "Twc_queuedIO_" );

	FOR_EACH_SITE( site )
	{
		readback = serial.dequeue(site);
		bits = (readback & 0x200)>>9;
		msLogResult( site, DSIndex, bits );

        // all other bits should be 0.

		bits = (readback & 0x1ff) >> 1;

		readback = serial.dequeue(site);	// readback from Diag0
		bits += (readback & 0x3ff) >>1;

		readback = serial.dequeue(site);	// readback from Diag2
		bits += (readback & 0x3ff) >>1;

		readback = serial.dequeue(site);	// readback from Status
		bits += (readback & statusMask) >>1;

		
		msLogResult( site, DSIndex+1, bits );


	}
	DSIndex += 2;
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	custMap.Mask1.bcom.VRO = 1;	//reset Mask
	custMap.verifyCmd0.bcom.YRO = 0;
	serial.write( custMap.Mask1 );
	serial.write( custMap.verifyCmd0 );
	serial.read( custMap.Diag0 );
	serial.read( custMap.Diag1 );
	serial.read( custMap.Diag2 );
	serial.read( custMap.Status );
	serial.run( (char *)NULL, "Twc_queuedIO_" );

	//////////////////////////////////////
    // Twarn
	//////////////////////////////////////
	custMap.Mask2.bcom.TW = 0;	//turn back on
	custMap.verifyCmd2.bcom.YTW = 1;
	serial.write( custMap.Mask2 );
	serial.write( custMap.verifyCmd2 );
	serial.run( (char *)NULL, "Twc_queuedIO_" );
	lwait( 1 MS );
	serial.read( custMap.Status );
	serial.read( custMap.Diag0 );
	serial.read( custMap.Diag1 );
	serial.read( custMap.Diag2 );
	
	serial.run( (char *)NULL, "Twc_queuedIO_" );

	DSindexTemp = DSIndex;
	FOR_EACH_SITE( site )
	{
		DSIndex = DSindexTemp;
		//SetSubTestNumber( SubTestNmbr[DSIndex] );	// Datalog subtest numbers are not sequential; need ot update subtest numbr from .pds file.

		readback = serial.dequeue(site);	// readback from Status
		bits = (readback & 0x400)>>10;
		msLogResult( site, DSIndex++, bits );
		//SetSubTestNumber( SubTestNmbr[DSIndex] );// Datalog subtest numbers are not sequential; need ot update subtest numbr from .pds file.

		// all other bits should be 0.

		bits = (readback & 0xfbff & statusMask) >> 1;

		readback = serial.dequeue(site);	// readback from Diag0
		bits += (readback & 0x3ff) >>1;

		readback = serial.dequeue(site);	// readback from Diag1
		bits += (readback & 0x3ff) >>1;

		readback = serial.dequeue(site);	// readback from Diag2
		bits += (readback & 0x3ff) >>1;

		msLogResult( site, DSIndex++, bits );
	}
	//SetSubTestNumber( SubTestNmbr[DSIndex] ); // Datalog subtest numbers are not sequential; need ot update subtest numbr from .pds file.
	
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	//custMap.Mask2.bcom.TW = 1;	//reset Mask
	custMap.verifyCmd2.bcom.YTW = 0;
	//serial.write( custMap.Mask2 );
	serial.write( custMap.verifyCmd2 );
	serial.read( custMap.Diag0 );
	serial.read( custMap.Diag1 );
	serial.read( custMap.Diag2 );
	serial.read( custMap.Status );
	serial.run( (char *)NULL, "Twc_queuedIO_" );

	//////////////////////////////////////
    // TSD
	//////////////////////////////////////
	custMap.verifyCmd2.bcom.YOT = 1;
	serial.write( custMap.verifyCmd2 );
	serial.run( (char *)NULL, "Twc_queuedIO_" );
	
	lwait( 1 MS );
	serial.read( custMap.Status );
	serial.read( custMap.Diag0 );
	serial.read( custMap.Diag1 );
	serial.read( custMap.Diag2 );


	serial.run( (char *)NULL, "Twc_queuedIO_" );

	FOR_EACH_SITE( site )
	{
		readback = serial.dequeue(site);
		bits = (readback & 0x800)>>11;
		msLogResult( site, DSIndex, bits );

// all other bits should be 0.

		bits = (readback & 0xf7ff & statusMask) >> 1;

		readback = serial.dequeue(site);	// readback from Diag0
		bits += (readback & 0x3ff) >>1;

		readback = serial.dequeue(site);	// readback from Diag1
		bits += (readback & 0x3ff) >>1;

		readback = serial.dequeue(site);	// readback from Diag2
		bits += (readback & 0x3ff) >>1;

		
		msLogResult( site, DSIndex+1, bits );

	}
	DSIndex+=2;
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	custMap.verifyCmd2.bcom.YOT = 0;
	serial.write( custMap.verifyCmd2 );
	serial.read( custMap.Diag0 );
	serial.read( custMap.Diag1 );
	serial.read( custMap.Diag2 );
	serial.read( custMap.Status );
	serial.run( (char *)NULL, "Twc_queuedIO_" );
  
	//////////////////////////////////////
    // VBB OV
	//////////////////////////////////////
	custMap.Mask2.bcom.VS = 0;	//turn back on
	custMap.verifyCmd0.bcom.YSO = 1;
	serial.write( custMap.Mask2 );
	serial.write( custMap.verifyCmd0 );
	serial.run( (char *)NULL, "Twc_queuedIO_" );
	lwait( 1 MS );
	serial.read( custMap.Diag2 );
	serial.read( custMap.Diag0 );
	serial.read( custMap.Diag1 );
	serial.read( custMap.Status );

	serial.run( (char *)NULL, "Twc_queuedIO_" );

	FOR_EACH_SITE( site )
	{
		readback = serial.dequeue(site);
		bits = (readback & 0x040)>>6;	
		msLogResult( site, DSIndex, bits );

	// all other bits should be 0.

		bits = (readback & 0x3bf) >> 1;

		readback = serial.dequeue(site);	// readback from Diag0
		bits += (readback & 0x3ff) >>1;

		readback = serial.dequeue(site);	// readback from Diag1
		bits += (readback & 0x3ff) >>1;

		readback = serial.dequeue(site);	// readback from Status
		bits += (readback & statusMask & 0xFDFF) >>1;	// VS bit will be set when we test VBB OV.

		
		msLogResult( site, DSIndex+1, bits );


	}
	DSIndex+=2;
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	//custMap.Mask2.bcom.VS = 1;	//reset Mask
	custMap.verifyCmd0.bcom.YSO = 0;
	//serial.write( custMap.Mask2 );
	serial.write( custMap.verifyCmd0 );
	serial.read( custMap.Diag0 );
	serial.read( custMap.Diag1 );
	serial.read( custMap.Diag2 );
	serial.read( custMap.Status );
	serial.run( (char *)NULL, "Twc_queuedIO_" );

	//////////////////////////////////////
    // VBB UV
	//////////////////////////////////////
	custMap.Mask2.bcom.VS = 0;	//turn back on
	custMap.verifyCmd0.bcom.YSU = 1;
	serial.write( custMap.Mask2 );
	serial.write( custMap.verifyCmd0 );
	serial.run( (char *)NULL, "Twc_queuedIO_" );
	lwait( 1 MS );
	serial.read( custMap.Diag2 );
	serial.read( custMap.Diag0 );
    serial.read( custMap.Diag1 );
	serial.read( custMap.Status );

	serial.run( (char *)NULL, "Twc_queuedIO_" );

	FOR_EACH_SITE( site )
	{
		readback = serial.dequeue(site);
		bits = (readback & 0x020)>>5;	
		msLogResult( site, DSIndex, bits );


       // all other bits should be 0.

		bits = (readback & 0x3df) >> 1;

		readback = serial.dequeue(site);	// readback from Diag0
		bits += (readback & 0x3ff) >>1;

		readback = serial.dequeue(site);	// readback from Diag1
		bits += (readback & 0x3ff) >>1;

		readback = serial.dequeue(site);	// readback from Status
		bits += (readback & statusMask & 0xFDFF) >>1;	// VS bit will be set when we test VBB UV.

		
		msLogResult( site, DSIndex+1, bits );



	}
	DSIndex+=2;
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	//custMap.Mask2.bcom.VS = 1;	//reset Mask
	custMap.verifyCmd0.bcom.YSU = 0;
	//serial.write( custMap.Mask2 );
	serial.write( custMap.verifyCmd0 );
	serial.read( custMap.Diag0 );
	serial.read( custMap.Diag1 );
	serial.read( custMap.Diag2 );
	serial.read( custMap.Status );
	serial.run( (char *)NULL, "Twc_queuedIO_" );

	//////////////////////////////////////
    // LSS Disconnect
	//////////////////////////////////////
#undef	LAD
	custMap.Mask2.bcom.LAD = custMap.Mask2.bcom.LBD = custMap.Mask2.bcom.LCD = 0;	//turn back on
	custMap.verifyCmd2.bcom.YLS = 1;
	serial.write( custMap.Mask2 );
	serial.write( custMap.verifyCmd2 );
	serial.run( (char *)NULL, "Twc_queuedIO_" );
	lwait( 1 MS );
	serial.read( custMap.verifyRslt0 );
	serial.read( custMap.Diag0 );
	serial.read( custMap.Diag1 );
	serial.read( custMap.Diag2 );
	serial.read( custMap.Status );

	serial.run( (char *)NULL, "Twc_queuedIO_" );

	FOR_EACH_SITE( site )
	{
		readback = serial.dequeue(site);
		bits = (readback & 0x00E)>>1;
		msLogResult( site, DSIndex, bits );


// all other bits should be 0.

		bits = (readback & (product == A491061 ? 0x3f1 : 0x3d1)) >> 1;

		readback = serial.dequeue(site);	// readback from Diag0
		bits += (readback & 0x3ff) >>1;

		readback = serial.dequeue(site);	// readback from Diag1
		bits += (readback & 0x3ff) >>1;

		readback = serial.dequeue(site);	// readback from Diag2
		bits += (readback & 0x3ff) >>1;

		readback = serial.dequeue(site);	// readback from Status
		bits += (readback & statusMask) >>1;


		msLogResult( site, DSIndex+1, bits );

	}
	DSIndex+=2;
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	//custMap.Mask2.bcom.LAD = custMap.Mask2.bcom.LBD = custMap.Mask2.bcom.LCD = 1;	//reset Mask
	custMap.verifyCmd2.bcom.YLS = 0;
	//serial.write( custMap.Mask2 );
	serial.write( custMap.verifyCmd2 );
	serial.read( custMap.Diag0 );
	serial.read( custMap.Diag1 );
	serial.read( custMap.Diag2 );
	serial.read( custMap.Status );
	serial.run( (char *)NULL, "Twc_queuedIO_" );

	//////////////////////////////////////
	// VIO UV	(note common to 491061 and 490171)
	//////////////////////////////////////
	if( product == A491061 )
	{	
		custMap.Mask0.b6.VDU = 0;	//turn back on
		serial.write( custMap.Mask0 );
	}	
	else
	{	
		custMap.Mask0.b7.VLU = 0;	//turn back on
		serial.write( custMap.Mask0 );
	}	

	custMap.verifyCmd2.bcom.YIU = 1;
	serial.write( custMap.verifyCmd2 );
	serial.run( (char *)NULL, "Twc_queuedIO_" );
	lwait( 1 MS );

	if( product == A491061 )
		serial.read( custMap.Diag0 );

	custMap.verifyCmd2.bcom.YIU = 0;

	//we need to read the Status register on the same frame as setting YIU to 0
	//Status is read when writing to other registers, so we need to overide
	//the address and content of the status register so when we 'read' it is 
	//writing the verify command 2 register
	custMap.Status.frame.fields._address = custMap.verifyCmd2.frame.fields._address;
	custMap.Status.frame.fields.content = custMap.verifyCmd2.frame.fields.content;

//////////////////////////////////////////////////////////CN EDITED//////////////////////////////////////////////
	serial.read( custMap.Status );
//	serial.run( (char *)NULL, "Twc_queuedIO_" );
	lwait( 1 MS );
	if( !(product == A491061) )
		serial.read( custMap.Diag0 );
	
	serial.read( custMap.Diag1 );
	serial.read( custMap.Diag2 );

    serial.run( (char *)NULL, "Twc_queuedIO_" );

	DSindexTemp = DSIndex;

	FOR_EACH_SITE( site )
	{
		DSIndex = DSindexTemp;
		SetSubTestNumber( SubTestNmbr[DSIndex] );

		unsigned long unsetBitsInDiag0 = 0;

		if( product == A491061 )
		{
			///////////readback = serial.dequeue(site);
			//////////bits = (readback & 0x100)>>8;	
			//////////msLogResult( site, DSIndex, bits );

		

			readback = serial.dequeue(site);	// readback from Diag0
			bits = (readback & 0x100)>>8;	
			msLogResult( site, DSIndex, bits );
			
			unsetBitsInDiag0 = (readback & 0x2ff) >> 1;

			//readback = serial.dequeue(site);	// readback from Diag1
			//bits += (readback & 0xfff) >>1;

			//readback = serial.dequeue(site);	// readback from Diag2
			//bits += (readback & 0xfff) >>1;

			//readback = serial.dequeue(site);	// readback from Status
			//bits += (readback & 0xfff) >>1;

			// msLogResult( site, DSIndex+1, bits );// Add to pds and then uncomment  CN

		}
		//else
		DSIndex++;
		SetSubTestNumber( SubTestNmbr[DSIndex] );

		
		//readback = serial.dequeue(site);
		//bits = (readback & 0x020)>>5;	
		//msLogResult( site, DSIndex+1, bits );

		readback = serial.dequeue(site);	// readback from Status
		bits = (readback & 0x020)>>5;	

		msLogResult( site, DSIndex++, bits );
		SetSubTestNumber( SubTestNmbr[DSIndex] );

		bits = (readback & 0xffdf & statusMask) >> 1;
		bits += unsetBitsInDiag0;

		if( !(product == A491061) )
		{
			readback = serial.dequeue(site);	// readback from Diag0
			bits += (readback & 0x3ff) >> 1;
		}

		readback = serial.dequeue(site);	// readback from Diag1
		bits += (readback & 0x3ff) >> 1;

		readback = serial.dequeue(site);	// readback from Diag2
		bits += (readback & 0x3ff) >> 1;

		//readback = serial.dequeue(site);	// readback from Status
		//bits += (readback & 0xfff) >> 1;

		msLogResult( site, DSIndex++, bits );

	}
	SetSubTestNumber( SubTestNmbr[DSIndex] );

///////////////////////////////////////END edit CN////////////////////////////////////////////////////////////////////////////////////////////
	//DSIndex+=4;
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	if( product == A491061 )
	{	
		custMap.Mask0.b6.VDU = 1;	//reset Mask
		serial.write( custMap.Mask0 );
	}
	else
	{	
		custMap.Mask0.b7.VLU = 1;	//reset Mask
		serial.write( custMap.Mask0 );
	}	

	custMap.verifyCmd2.bcom.YIU = 0;
	serial.write( custMap.verifyCmd2 );
	serial.read( custMap.Diag0 );
	serial.read( custMap.Diag1 );
	serial.read( custMap.Diag2 );
	serial.read( custMap.Status );
	serial.run( (char *)NULL, "Twc_queuedIO_" );

	if( product == A491061 )
	{
		SetSubTestNumber(SubTestNmbr[DSIndex]);
		//////////////////////////////////////
		// VIO OV
		//////////////////////////////////////
		custMap.Mask0.b6.VDO = 0;	//turn back on
		custMap.verifyCmd2.b6.YIO = 1;
		serial.write( custMap.Mask0 );
		serial.write( custMap.verifyCmd2 );
		serial.run( (char *)NULL, "Twc_queuedIO_" );
		lwait( 1 MS );
		serial.read( custMap.Diag0 );
		serial.read( custMap.Status );
		//serial.read( custMap.Diag0 );
		serial.read( custMap.Diag1 );
		serial.read( custMap.Diag2 );
		//serial.read( custMap.Status );

		serial.run( (char *)NULL, "Twc_queuedIO_" );

		FOR_EACH_SITE( site )
		{
			//readback = serial.dequeue(site);
			//bits = (readback & 0x080)>>7;	
			//msLogResult( site, DSIndex, bits );

			unsigned long unsetBitsInDiag0;


			readback = serial.dequeue(site);	// readback from Diag0
			bits = (readback & 0x080)>>7;	
			msLogResult( site, DSIndex, bits );
			//SetSubTestNumber( SubTestNmbr[DSIndex] );// // commented out CN

			unsetBitsInDiag0 = (readback & 0x37f) >> 1;	// store unset bits from Diag0 before re-using readback variable fro Status register

			readback = serial.dequeue(site);	// readback from Status
			bits = (readback & 0x020)>>5;	
			msLogResult( site, DSIndex+1, bits );

			bits = (readback & 0xffDf & statusMask) >> 1;		// get unset bits from Status.
			bits += unsetBitsInDiag0;			// add in unset bits from Diag0 - should be all 0s

			//bits = (readback & 0xf7f) >> 1;

			readback = serial.dequeue(site);	// readback from Diag1
			bits += (readback & 0x3ff) >>1;

			readback = serial.dequeue(site);	// readback from Diag2
			bits += (readback & 0x3ff) >>1;

			//readback = serial.dequeue(site);	// readback from Status
			//bits += (readback & 0xfff) >>1;

			msLogResult( site, DSIndex+2, bits );// Add to pds and then uncomment  CN



	  //      bits = (readback & 0xfDf) >> 1;

			//readback = serial.dequeue(site);	// readback from Diag1
			//bits += (readback & 0xfff) >>1;

			//readback = serial.dequeue(site);	// readback from Diag2
			//bits += (readback & 0xfff) >>1;

			//readback = serial.dequeue(site);	// readback from Status
			//bits += (readback & 0xfff) >>1;

			//msLogResult( site, DSIndex++, bits );// Add to pds and then uncomment  CN


		}
		DSIndex+=3;
		if(fastBin()) return( msSiteStat( MS_ALL ) );

		custMap.Mask0.b6.VDO = 1;	//reset Mask
		custMap.verifyCmd2.b6.YIO = 0;
		serial.write( custMap.Mask0 );
		serial.write( custMap.verifyCmd2 );
		serial.read( custMap.Diag0 );
		serial.read( custMap.Diag1 );
		serial.read( custMap.Diag2 );
		serial.read( custMap.Status );
		serial.run( (char *)NULL, "Twc_queuedIO_" );

		//////////////////////////////////////
		// VOOR OV
		//////////////////////////////////////
		custMap.Mask0.b6.VDO = 0;	//turn back on
		custMap.verifyCmd2.b6.YMO = 1;
		serial.write( custMap.Mask0 );
		serial.write( custMap.verifyCmd2 );
		serial.run( (char *)NULL, "Twc_queuedIO_" );
		lwait( 1 MS );
		serial.read( custMap.Diag0 );
		serial.read( custMap.Status );
		serial.read( custMap.Diag1 );
		serial.read( custMap.Diag2 );

		serial.run( (char *)NULL, "Twc_queuedIO_" );

		FOR_EACH_SITE( site )
		{
			//readback = serial.dequeue(site);
			//bits = (readback & 0x080)>>7;	
			//msLogResult( site, DSIndex, bits );

			unsigned long unsetDiag0Bits;
	        
			readback = serial.dequeue(site);	// Read back from Diag0
			bits = (readback & 0x080)>>7;	
			msLogResult( site, DSIndex, bits );

			unsetDiag0Bits = (readback & 0x37f) >> 1;	// store unset its from Diag0

			readback = serial.dequeue(site);	// readback from Status
			bits = (readback & 0x020)>>5;	
			msLogResult( site, DSIndex+1, bits );

			bits = (readback & 0xffDf & statusMask) >> 1;		// get unset bits from Status
			bits += unsetDiag0Bits;

			readback = serial.dequeue(site);	// readback from Diag1
			bits += (readback & 0x3ff) >>1;

			readback = serial.dequeue(site);	// readback from Diag2
			bits += (readback & 0x3ff) >>1;

			//readback = serial.dequeue(site);	// readback from Status
			//bits += (readback & 0xfff) >>1;

			msLogResult( site, DSIndex+2, bits );// Add to pds and then uncomment  CN

			//readback = serial.dequeue(site);
			//bits = (readback & 0x020)>>5;	
			//msLogResult( site, DSIndex+1, bits );




			

			//readback = serial.dequeue(site);	// readback from Diag1
			//bits += (readback & 0xfff) >>1;

			//readback = serial.dequeue(site);	// readback from Diag2
			//bits += (readback & 0xfff) >>1;

			//readback = serial.dequeue(site);	// readback from Status
			//bits += (readback & 0xfff) >>1;

			//msLogResult( site, DSIndex++, bits );// Add to pds and then uncomment  CN


			
		}
		DSIndex+=3;
		if(fastBin()) return( msSiteStat( MS_ALL ) );

		custMap.Mask0.b6.VDO = 1;	//reset Mask
		custMap.verifyCmd2.b6.YMO = 0;
		serial.write( custMap.Mask0 );
		serial.write( custMap.verifyCmd2 );
		serial.read( custMap.Diag0 );
		serial.read( custMap.Diag1 );
		serial.read( custMap.Diag2 );
		serial.read( custMap.Status );
		serial.run( (char *)NULL, "Twc_queuedIO_" );

		//////////////////////////////////////
		// VOOR UV
		//////////////////////////////////////
		custMap.Mask0.b6.VDU = 0;	//turn back on
		custMap.verifyCmd2.b6.YMU = 1;
		serial.write( custMap.Mask0 );
		serial.write( custMap.verifyCmd2 );
		serial.run( (char *)NULL, "Twc_queuedIO_" );
		lwait( 1 MS );
		serial.read( custMap.Diag0 );
		serial.read( custMap.Status );
		serial.read( custMap.Diag1 );
		serial.read( custMap.Diag2 );
		
		serial.run( (char *)NULL, "Twc_queuedIO_" );

		FOR_EACH_SITE( site )
		{
			unsigned long unsetDiag0Bits;

			readback = serial.dequeue(site);	// readback from Diag0
			bits = (readback & 0x100)>>8;	
			msLogResult( site, DSIndex, bits );

			unsetDiag0Bits = (readback & 0x2ff) >> 1;	// store unset bits in Diag0

			readback = serial.dequeue(site);	// readback from Status
			bits = (readback & 0x020)>>5;	
			msLogResult( site, DSIndex+1, bits );

			bits = (readback & 0xffDf & statusMask) >> 1;		// store unset bits in Status
			bits += unsetDiag0Bits;

			readback = serial.dequeue(site);	// readback from Diag1
			bits += (readback & 0x3ff) >>1;

			readback = serial.dequeue(site);	// readback from Diag2
			bits += (readback & 0x3ff) >>1;

			msLogResult( site, DSIndex+2, bits );// Add to pds and then uncomment  CN





			 

			//readback = serial.dequeue(site);	// readback from Diag1
			//bits += (readback & 0xfff) >>1;

			//readback = serial.dequeue(site);	// readback from Diag2
			//bits += (readback & 0xfff) >>1;

			//readback = serial.dequeue(site);	// readback from Status
			//bits += (readback & 0xfff) >>1;

			//msLogResult( site, DSIndex++, bits );// Add to pds and then uncomment  CN


		}
		DSIndex+=3;
		if(fastBin()) return( msSiteStat( MS_ALL ) );

		custMap.Mask0.b6.VDU = 1;	//reset Mask
		custMap.verifyCmd2.b6.YMU = 0;
		serial.write( custMap.Mask0 );
		serial.write( custMap.verifyCmd2 );
		serial.read( custMap.Diag0 );
		serial.read( custMap.Diag1 );
		serial.read( custMap.Diag2 );
		serial.read( custMap.Status );
		serial.run( (char *)NULL, "Twc_queuedIO_" );
	}
	else
	{
		DSIndex+=9;
		SetSubTestNumber(SubTestNmbr[DSIndex]);
	}
	SetSubTestNumber(SubTestNmbr[DSIndex]);

	//////////////////////////////////////
    // VCP UV
	//////////////////////////////////////
	custMap.Mask0.bcom.VCPU = 0;	//turn back on
	custMap.verifyCmd2.bcom.YCP = 1;
	serial.write( custMap.Mask0 );
	serial.write( custMap.verifyCmd2 );
	serial.run( (char *)NULL, "Twc_queuedIO_" );
	lwait( 1 MS );
	serial.read( custMap.Diag0 );
	serial.read( custMap.Diag1 );
	serial.read( custMap.Diag2 );
	serial.read( custMap.Status );
	serial.run( (char *)NULL, "Twc_queuedIO_" );
/*
	FOR_EACH_SITE( site )
	{
		readback = serial.dequeue(site);
		bits = (readback & 0x200)>>9;	
		msLogResult( site, DSIndex, bits );
	}
	DSIndex++;
	if(fastBin()) return( msSiteStat( MS_ALL ) );
*/
	DSindexTemp = DSIndex;
	FOR_EACH_SITE( site )
	{
		DSIndex = DSindexTemp;
		SetSubTestNumber( SubTestNmbr[DSIndex] );	// Datalog subtest numbers are not sequential; need ot update subtest numbr from .pds file.

		readback = serial.dequeue(site);	// readback from Diag0
		bits = (readback & 0x200)>>9;
		msLogResult( site, DSIndex++, bits );
		SetSubTestNumber( SubTestNmbr[DSIndex] );// Datalog subtest numbers are not sequential; need ot update subtest numbr from .pds file.

		// all other bits should be 0.

		bits = (readback & 0x1ff) >> 1;

		readback = serial.dequeue(site);	// readback from Diag1
		bits += (readback & 0x3ff) >>1;

		readback = serial.dequeue(site);	// readback from Diag2
		bits += (readback & 0x3ff) >>1;

		readback = serial.dequeue(site);	// readback from Status
		bits += (readback & statusMask) >>1;

		msLogResult( site, DSIndex++, bits );
	}
	SetSubTestNumber( SubTestNmbr[DSIndex] ); // Datalog subtest numbers are not sequential; need ot update subtest numbr from .pds file.

//	custMap.Mask0.bcom.VCPU = 1;	//reset Mask
	custMap.verifyCmd2.bcom.YCP = 0;
//	serial.write( custMap.Mask0 );
	serial.write( custMap.verifyCmd2 );
	serial.read( custMap.Diag0 );
	serial.read( custMap.Diag1 );
	serial.read( custMap.Diag2 );
	serial.read( custMap.Status );
	serial.run( (char *)NULL, "Twc_queuedIO_" );

	//////////////////////////////////////
    // Logic I\O OV
	//////////////////////////////////////
	custMap.Mask2.bcom.VLO = 0;	//turn back on
	custMap.verifyCmd1.bcom.YLO = 1;
	serial.write( custMap.Mask2 );
	serial.write( custMap.verifyCmd1 );
	serial.run( (char *)NULL, "Twc_queuedIO_" );
	lwait( 1 MS );
	serial.read( custMap.Status );
	serial.read( custMap.Diag0 );
	serial.read( custMap.Diag1 );
	serial.read( custMap.Diag2 );

	serial.run( (char *)NULL, "Twc_queuedIO_" );

	FOR_EACH_SITE( site )
	{
		readback = serial.dequeue(site);	// readback from Status
		bits = (readback & 0x100)>>8;	
		msLogResult( site, DSIndex, bits );// why is this commented out?? CN
            
        bits = (readback & 0xfeff & statusMask) >> 1;

        readback = serial.dequeue(site);    // readback from Diag0
        bits += (readback & 0x3ff) >>1;

        readback = serial.dequeue(site);    // readback from Diag1
        bits += (readback & 0x3ff) >>1;

        readback = serial.dequeue(site);    // readback from Diag2
        bits += (readback & 0x3ff) >>1;


        msLogResult( site, DSIndex+1, bits ); // < ==== This will be uncommented out when pds is updated

	}
	DSIndex += 2;
	SetSubTestNumber( SubTestNmbr[DSIndex] );
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	custMap.verifyCmd1.bcom.YLO = 0;
	serial.write( custMap.verifyCmd1 );
	serial.run( (char *)NULL, "Twc_queuedIO_" );
	lwait( 1 MS );
	serial.read( custMap.Status );
	serial.run( (char *)NULL, "Twc_queuedIO_" );
	
	FOR_EACH_SITE( site )
	{
		readback = serial.dequeue(site);
		bits = (readback & 0x100)>>8;	
		msLogResult( site, DSIndex, bits );
	}
	DSIndex++;
	SetSubTestNumber( SubTestNmbr[DSIndex] );
	if(fastBin()) return( msSiteStat( MS_ALL ) );

//	custMap.Mask2.bcom.VLO = 1;	//reset Mask
//	serial.write( custMap.Mask2 );
	serial.read( custMap.Diag0 );
	serial.read( custMap.Diag1 );
	serial.read( custMap.Diag2 );
	serial.read( custMap.Status );
	serial.run( (char *)NULL, "Twc_queuedIO_" );

	if( product == A491071_5 || product == A491071_3 || product == A491071 )
	{
		SetSubTestNumber(SubTestNmbr[DSIndex]);
		//////////////////////////////////////
		// VBRG UV
		//////////////////////////////////////
		custMap.Mask1.b7.VBR = 0;	//turn back on
		custMap.verifyCmd2.b7.YBR = 1;
		serial.write( custMap.Mask1 );
		serial.write( custMap.verifyCmd2 );
		serial.run( (char *)NULL, "Twc_queuedIO_" );
		lwait( 1 MS );
		serial.read( custMap.Diag1 );
		serial.read( custMap.Diag0 );
	    serial.read( custMap.Diag2 );
	    serial.read( custMap.Status );

		serial.run( (char *)NULL, "Twc_queuedIO_" );

		FOR_EACH_SITE( site )
		{
			readback = serial.dequeue(site);	// readback from Diag1
			bits = (readback & 0x080)>>7;	
			msLogResult( site, DSIndex, bits );

			bits = (readback & 0x37f) >> 1;

			readback = serial.dequeue(site);	// readback from Diag0
			bits += (readback & 0x3ff) >>1;

			readback = serial.dequeue(site);	// readback from Diag2
			bits += (readback & 0x3ff) >>1;

			readback = serial.dequeue(site);	// readback from Status
			bits += (readback & statusMask & 0xFDFF) >>1;	// VS bit will be set when we test VBRG UV.
			msLogResult( site, DSIndex+1, bits );

		}
		DSIndex+=2;
		if(fastBin()) return( msSiteStat( MS_ALL ) );

//		custMap.Mask1.b7.VBR = 1;	//reset Mask
		custMap.verifyCmd2.b7.YBR = 0;
//		serial.write( custMap.Mask1 );
		serial.write( custMap.verifyCmd2 );
		serial.read( custMap.Diag0 );
		serial.read( custMap.Diag1 );
		serial.read( custMap.Diag2 );
		serial.read( custMap.Status );
		serial.run( (char *)NULL, "Twc_queuedIO_" );
	}
	else
	{
		DSIndex+=2;
		SetSubTestNumber(SubTestNmbr[DSIndex]);
	}
	SetSubTestNumber(SubTestNmbr[DSIndex]);

	if( product == A491061 )
	{
		SetSubTestNumber(SubTestNmbr[DSIndex]);
		//////////////////////////////////////
		// OC Detect
		//////////////////////////////////////
		custMap.verifyCmd1.b6.YOC = 1;
		serial.write( custMap.verifyCmd1 );
		serial.run( (char *)NULL, "Twc_queuedIO_" );
		lwait( 1 MS );
		serial.read( custMap.Diag2 );
		serial.read( custMap.Status );
		serial.read( custMap.Diag0 );
		serial.read( custMap.Diag1 );


		serial.run( (char *)NULL, "Twc_queuedIO_" );

		FOR_EACH_SITE( site )
		{
			unsigned long unsetDiag2Bits;

			readback = serial.dequeue(site);	// readback from Diag2
			bits = (readback & 0x01C)>>2;	
			msLogResult( site, DSIndex, bits );

			

			// all other bits should be 0.

			unsetDiag2Bits = (readback & 0x3e3) >> 1; // Store unsed bits from Diag2

			readback = serial.dequeue(site);	// readback from Status
			bits = (readback & 0x010)>>4;	
			msLogResult( site, DSIndex+1, bits );

			bits = (readback & 0xffef & statusMask) >> 1;	// get unset bits from Status
			bits += unsetDiag2Bits;

			readback = serial.dequeue(site);	// readback from Diag0
			bits += (readback & 0x3ff) >>1;

			readback = serial.dequeue(site);	// readback from Diag1
			bits += (readback & 0x3ff) >>1;

			//readback = serial.dequeue(site);	// readback from Status
			//bits += (readback & 0xfff) >>1;

			
			msLogResult( site, DSIndex+2, bits );



		// all other bits should be 0.

			

			//readback = serial.dequeue(site);	// readback from Diag1
			//bits += (readback & 0xfff) >>1;

			//readback = serial.dequeue(site);	// readback from Diag2
			//bits += (readback & 0xfff) >>1;

			//readback = serial.dequeue(site);	// readback from Status
			//bits += (readback & 0xfff) >>1;

			
			//msLogResult( site, DSIndex++, bits );


		}
		DSIndex+=3;
		if(fastBin()) return( msSiteStat( MS_ALL ) );

		custMap.verifyCmd1.b6.YOC = 0;
		serial.write( custMap.verifyCmd1 );
		serial.read( custMap.Diag0 );
		serial.read( custMap.Diag1 );
		serial.read( custMap.Diag2 );
		serial.read( custMap.Status );
		serial.run( (char *)NULL, "Twc_queuedIO_" );

		//////////////////////////////////////
		// OL OnState Detect
		//////////////////////////////////////

		// Mask VDS faults so they don't turn the gate drivers off.
		custMap.Mask1.frame.fields.content = 0x13f;
		serial.write( custMap.Mask1 );
		serial.run( (char *)NULL, "Twc_queuedIO_" );

		//Phase A

		//////////////////////////////////////
		//	                           H H H
		//	                           A B C
		//	                           |L|L|L
		//							   |A|B|C
		dpinforce("GATE_CONTROL_ALL", "011000", DIG_HI, DIG_LO, MS_ALL );	//LA and HB on

		custMap.config5.b6.AOL = 1;
		custMap.verifyCmd1.b6.YOL = 1;
		serial.write( custMap.config5 );
		serial.write( custMap.verifyCmd1 );
		serial.run( (char *)NULL, "Twc_queuedIO_" );
		lwait( 300 MS );	//need to wait timout period...
		serial.read( custMap.Diag2 );
		serial.read( custMap.Status );
	    serial.read( custMap.Diag0 );
		serial.read( custMap.Diag1 );

		//serial.read( custMap.Status );
		serial.run( (char *)NULL, "Twc_queuedIO_" );

		FOR_EACH_SITE( site )
		{
			unsigned long diag2Bits;

			readback = serial.dequeue(site);	// readback from Diag2
			bits = (readback & 0x002)>>1;	
			msLogResult( site, DSIndex, bits );

			diag2Bits = (readback & 0x3fd) >> 1;	// unset bits in Diag2

			readback = serial.dequeue(site);		// readback the Status register
			bits = (readback & 0x010)>>4;			// store the one bit that should be set.
			msLogResult( site, DSIndex+1, bits );


			// all other bits should be 0.

			bits = (readback & 0xffef & statusMask) >> 1;		// unset bits in Status
			bits += diag2Bits;

			readback = serial.dequeue(site);	// readback from Diag0
			bits += (readback & 0x3ff) >>1;

			readback = serial.dequeue(site);	// readback from Diag1
			bits += (readback & 0x3ff) >>1;

			//readback = serial.dequeue(site);	// readback from Status
			//bits += (readback & 0xfff) >>1;

			
			msLogResult( site, DSIndex+2, bits );




		
            // all other bits should be 0.

			

			//readback = serial.dequeue(site);	// readback from Diag1
			//bits += (readback & 0xfff) >>1;

			//readback = serial.dequeue(site);	// readback from Diag2
			//bits += (readback & 0xfff) >>1;

			//readback = serial.dequeue(site);	// readback from Status
			//bits += (readback & 0xfff) >>1;

			
			//msLogResult( site, DSIndex++, bits );

		}
		DSIndex+=3;
		if(fastBin()) return( msSiteStat( MS_ALL ) );

		dpinforce("GATE_CONTROL_ALL", "000000", DIG_HI, DIG_LO, MS_ALL );	
		custMap.verifyCmd1.b6.YOL = 0;
		serial.write( custMap.verifyCmd1 );
		serial.read( custMap.Diag0 );
		serial.read( custMap.Diag1 );
		serial.read( custMap.Diag2 );
		serial.read( custMap.Status );
		serial.run( (char *)NULL, "Twc_queuedIO_" );

		//Phase B

		//////////////////////////////////////
		//	                           H H H
		//	                           A B C
		//	                           |L|L|L
		//							   |A|B|C
		dpinforce("GATE_CONTROL_ALL", "000110", DIG_HI, DIG_LO, MS_ALL );	//LB and HC on

		custMap.verifyCmd1.b6.YOL = 1;
		serial.write( custMap.verifyCmd1 );
		serial.run( (char *)NULL, "Twc_queuedIO_" );
			lwait( 300 MS );	//need to wait timout period...
		//serial.read( custMap.Diag2 );
		//serial.read( custMap.Status );
	    serial.read( custMap.Diag2 );
		serial.read( custMap.Status );
		serial.read( custMap.Diag0 );
		serial.read( custMap.Diag1 );
		
		serial.run( (char *)NULL, "Twc_queuedIO_" );

		FOR_EACH_SITE( site )
		{
			unsigned long diag2Bits;

			readback = serial.dequeue(site);
			bits = (readback & 0x002)>>1;	
			msLogResult( site, DSIndex, bits );


			// all other bits should be 0.

			diag2Bits = (readback & 0x3fd) >> 1;

			readback = serial.dequeue(site);
			bits = (readback & 0x010)>>4;	
			msLogResult( site, DSIndex+1, bits );

			bits = (readback & 0xffef & statusMask) >> 1;
			bits += diag2Bits;

			readback = serial.dequeue(site);	// readback from Diag0
			bits += (readback & 0x3ff) >>1;

			readback = serial.dequeue(site);	// readback from Diag1
			bits += (readback & 0x3ff) >>1;

			//readback = serial.dequeue(site);	// readback from Status
			//bits += (readback & 0xfff) >>1;

			
			msLogResult( site, DSIndex+2, bits );




		
            // all other bits should be 0.

			

			//readback = serial.dequeue(site);	// readback from Diag1
			//bits += (readback & 0xfff) >>1;

			//readback = serial.dequeue(site);	// readback from Diag2
			//bits += (readback & 0xfff) >>1;

			//readback = serial.dequeue(site);	// readback from Status
			//bits += (readback & 0xfff) >>1;

			//
			//msLogResult( site, DSIndex++, bits );

		}
		DSIndex+=3;
		if(fastBin()) return( msSiteStat( MS_ALL ) );

		dpinforce("GATE_CONTROL_ALL", "000000", DIG_HI, DIG_LO, MS_ALL );	
		custMap.verifyCmd1.b6.YOL = 0;
		serial.write( custMap.verifyCmd1 );
		serial.read( custMap.Diag0 );
		serial.read( custMap.Diag1 );
		serial.read( custMap.Diag2 );
		serial.read( custMap.Status );
		serial.run( (char *)NULL, "Twc_queuedIO_" );

		//Phase C

		//////////////////////////////////////
		//	                           H H H
		//	                           A B C
		//	                           |L|L|L
		//							   |A|B|C
		dpinforce("GATE_CONTROL_ALL", "100001", DIG_HI, DIG_LO, MS_ALL );	//LC and HA on

		custMap.verifyCmd1.b6.YOL = 1;
		serial.write( custMap.verifyCmd1 );
		serial.run( (char *)NULL, "Twc_queuedIO_" );
			lwait( 300 MS );	//need to wait timout period...
		//serial.read( custMap.Diag2 );
		//serial.read( custMap.Status );

		serial.read( custMap.Diag2 );
		serial.read( custMap.Status );
	    serial.read( custMap.Diag0 );
		serial.read( custMap.Diag1 );
		serial.run( (char *)NULL, "Twc_queuedIO_" );

		FOR_EACH_SITE( site )
		{
			unsigned long diag2Bits;

			readback = serial.dequeue(site);
			bits = (readback & 0x002)>>1;	
			msLogResult( site, DSIndex, bits );


			// all other bits should be 0.

			diag2Bits = (readback & 0x3fd) >> 1;

			readback = serial.dequeue(site);
			bits = (readback & 0x010)>>4;	
			msLogResult( site, DSIndex+1, bits );

            // all other bits should be 0.

			bits = (readback & 0xffef & statusMask) >> 1;
			bits += diag2Bits;

			readback = serial.dequeue(site);	// readback from Diag0
			bits += (readback & 0x3ff) >>1;

			readback = serial.dequeue(site);	// readback from Diag1
			bits += (readback & 0x3ff) >>1;

			//readback = serial.dequeue(site);	// readback from Status
			//bits += (readback & 0xfff) >>1;

			
			msLogResult( site, DSIndex+2, bits );




		


			//readback = serial.dequeue(site);	// readback from Diag1
			//bits += (readback & 0xfff) >>1;

			//readback = serial.dequeue(site);	// readback from Diag2
			//bits += (readback & 0xfff) >>1;

			//readback = serial.dequeue(site);	// readback from Status
			//bits += (readback & 0xfff) >>1;

			
			//msLogResult( site, DSIndex++, bits );
		}
		DSIndex+=3;
		if(fastBin()) return( msSiteStat( MS_ALL ) );

		dpinforce("GATE_CONTROL_ALL", "000000", DIG_HI, DIG_LO, MS_ALL );

		//// Unmask VDS faults.
		//custMap.Mask1.frame.fields.content = 0x0;
		//serial.write( custMap.Mask1 );

		custMap.config5.b6.AOL = 0;
		custMap.verifyCmd1.b6.YOL = 0;
		serial.write( custMap.config5 );
		serial.write( custMap.verifyCmd1 );
		serial.read( custMap.Diag0 );
		serial.read( custMap.Diag1 );
		serial.read( custMap.Diag2 );
		serial.read( custMap.Status );
		serial.run( (char *)NULL, "Twc_queuedIO_" );

		///////////////////////////////////
		// Open Load Timout Functionality
		///////////////////////////////////

		DPIN_FAILSTR		OpenLoadFailData[6];

		int ds_index_temp = DSIndex;

		mcurun( MCU_NOANALOG, "OpenLoadTimeout", 1 );

		FOR_EACH_SITE(site)
		{
			int num_fails;

			DSIndex = ds_index_temp;

			num_fails = dpingetfaildata( "SDO", OpenLoadFailData, 6, site );

			msLogResult( site, DSIndex++, num_fails );
		}

		///////////////////////////////////////////////
		// Open Load Timeout parametric measurement
		// for characterization only
		///////////////////////////////////////////////

		if (characterization)
		{

			enum tPhase
					{	phaseA = 0,
						phaseB,
						phaseC,
						numPhases };

			const int	delayOffset			= 45318,
						initialOffset		= 22317,
						offsetLocation		= 6,
						vectorIncrement		= 2000,
						initialDelayVectors = 65534,
						timingLocation		= 3;

			char * delayStartLabel[] = { "Wait35msA", "Wait35msB", "Wait35msC" };

			double measuredDelay[NUM_SITES][numPhases] = { 0.0 };

			int phase;


			// set initial timing offset for reference
			// this will give us an initial time delay of 116.3 ms
			for ( phase = phaseA; phase < numPhases; phase++ )
				dpinsetcount( delayStartLabel[phase], delayOffset, offsetLocation );

			// sweep time delay from 116.3 ms to 83.7 ms in 1 ms steps
			for ( int adjustedVectors = initialDelayVectors; adjustedVectors > 0; adjustedVectors -= vectorIncrement )
			{
				enum tPhaseStepFailLocation
						{	PHASE_A = 136,
							PHASE_B = 148,
							PHASE_C = 160 };

				const int numFailSteps = 6;

				const double	timeScaleFactor = 5.0 / 10000.0,
								timeOffset = 83.7;


				// insert new timing parameters into the vector set
				for ( phase = phaseA; phase < numPhases; phase++ )
					dpinsetcount( delayStartLabel[phase], adjustedVectors, timingLocation );

				// run the vectors and see if they fail
				mcurun( MCU_NOANALOG, "OpenLoadTimeout", 1 );

				FOR_EACH_SITE ( site )
				{
					dpingetfaildata( "SDO", OpenLoadFailData, numFailSteps, site );

					for ( int failStep = 0; failStep < numFailSteps; failStep++ )
					{
						int failingVector;

						// capture first failing delay
						failingVector = OpenLoadFailData[failStep].fail_step;
						switch ( failingVector )
						{
							case PHASE_A : if (measuredDelay[site][phaseA] = 0.0) measuredDelay[site][phaseA] = timeScaleFactor * (double) failingVector + timeOffset; break;
							case PHASE_B : if (measuredDelay[site][phaseB] = 0.0) measuredDelay[site][phaseB] = timeScaleFactor * (double) failingVector + timeOffset; break;
							case PHASE_C : if (measuredDelay[site][phaseC] = 0.0) measuredDelay[site][phaseC] = timeScaleFactor * (double) failingVector + timeOffset; break;
						}
					}
				}
			} 

			// return to defaults
			for ( phase = phaseA; phase < numPhases; phase++ )
			{
				dpinsetcount( delayStartLabel[phase], initialOffset, offsetLocation );
				dpinsetcount( delayStartLabel[phase], initialDelayVectors, timingLocation );
			}			
			
			// datalog results
			ds_index_temp = DSIndex;
			FOR_EACH_SITE(site)
			{
				DSIndex = ds_index_temp;
				for ( phase = phaseA; phase < numPhases; phase++ )
					msLogResult( site, DSIndex++, measuredDelay[site][phase] );
			}			
		}
		else
		{
			DSIndex+=3;
			SetSubTestNumber(SubTestNmbr[DSIndex]);
		}
	}
	else
	{
		DSIndex+=16;
		SetSubTestNumber(SubTestNmbr[DSIndex]);
	}
	SetSubTestNumber(SubTestNmbr[DSIndex]);

	//////////////////////////////////////
    // VGS UV
	//////////////////////////////////////

	//////////////////////////////////////
	//	                           H H H
	//	                           A B C
	//	                           |L|L|L
	//							   |A|B|C
	dpinforce("GATE_CONTROL_ALL", "010101", DIG_HI, DIG_LO, MS_ALL );
#undef	BLU
	custMap.Mask0.bcom.ALU = custMap.Mask0.bcom.BLU = custMap.Mask0.bcom.CLU = 0;	//turn back on
	custMap.verifyCmd0.bcom.YGU = 1;
	serial.write( custMap.Mask0 );
	serial.write( custMap.verifyCmd0 );
	serial.run( (char *)NULL, "Twc_queuedIO_" );
	lwait( 5 MS );
	serial.read( custMap.Diag0 );
	serial.read( custMap.Diag1 );
	serial.read( custMap.Diag2 );
	serial.read( custMap.Status );
	serial.run( (char *)NULL, "Twc_queuedIO_" );
	
	FOR_EACH_SITE( site )
	{
		readback = serial.dequeue(site);
		bits = (readback & 0x02A)>>1;	
		msLogResult( site, DSIndex, bits );

// all other bits should be 0.

		bits = (readback & 0x3d5) >> 1;

		readback = serial.dequeue(site);	// readback from Diag1
		bits += (readback & 0x3AB) >>1;

		readback = serial.dequeue(site);	// readback from Diag2
		bits += (readback & diag2Mask) >>1;

		readback = serial.dequeue(site);	// readback from Status
		bits += (readback & statusMask & 0xFFF9) >>1;	// expect GSU bit to be set.

		
		msLogResult( site, DSIndex+1, bits );


	}
	DSIndex+=2;
	dpinforce("GATE_CONTROL_ALL", "000000", DIG_HI, DIG_LO, MS_ALL );
	if(fastBin()) return( msSiteStat( MS_ALL ) );

//	custMap.Mask0.bcom.ALU = custMap.Mask0.bcom.BLU = custMap.Mask0.bcom.CLU = 1;	//reset Mask
	custMap.verifyCmd0.bcom.YGU = 0;
//	serial.write( custMap.Mask0 );
	serial.write( custMap.verifyCmd0 );
	serial.read( custMap.Diag0 );
	serial.read( custMap.Diag1 );
	serial.read( custMap.Diag2 );
	serial.read( custMap.Status );
	serial.run( (char *)NULL, "Twc_queuedIO_" );

	//////////////////////////////////////
	//	                           H H H
	//	                           A B C
	//	                           |L|L|L
	//							   |A|B|C
	dpinforce("GATE_CONTROL_ALL", "101010", DIG_HI, DIG_LO, MS_ALL );
	
	custMap.Mask0.bcom.AHU = custMap.Mask0.bcom.BHU = custMap.Mask0.bcom.CHU = 0;	//turn back on
	custMap.verifyCmd0.bcom.YGU = 1;
	serial.write( custMap.Mask0 );
	serial.write( custMap.verifyCmd0 );
	serial.run( (char *)NULL, "Twc_queuedIO_" );
	lwait( 1 MS );
	serial.read( custMap.Diag0 );
	serial.read( custMap.Diag1 );
	serial.read( custMap.Diag2 );
	serial.read( custMap.Status );


	serial.run( (char *)NULL, "Twc_queuedIO_" );

	FOR_EACH_SITE( site )
	{
		readback = serial.dequeue(site);
		bits = (readback & 0x054)>>2;	
		msLogResult( site, DSIndex, bits );
// all other bits should be 0.

		bits = (readback & 0x3ab) >> 1;

		readback = serial.dequeue(site);	// readback from Diag1
		bits += (readback & 0x3AB) >>1;

		readback = serial.dequeue(site);	// readback from Diag2
		bits += (readback & 0x3ff) >>1;

		readback = serial.dequeue(site);	// readback from Status
		bits += (readback & statusMask & 0xFFFB) >>1;	// expect GSU bit to be set.
		
		msLogResult( site, DSIndex+1, bits );








	}
	DSIndex+=2;
	dpinforce("GATE_CONTROL_ALL", "000000", DIG_HI, DIG_LO, MS_ALL );
	if(fastBin()) return( msSiteStat( MS_ALL ) );

//	custMap.Mask0.bcom.AHU = custMap.Mask0.bcom.BHU = custMap.Mask0.bcom.CHU = 1;	//reset Mask
	custMap.verifyCmd0.bcom.YGU = 0;
//	serial.write( custMap.Mask0 );
	serial.write( custMap.verifyCmd0 );
	serial.read( custMap.Diag0 );
	serial.read( custMap.Diag1 );
	serial.read( custMap.Diag2 );
	serial.read( custMap.Status );
	serial.run( (char *)NULL, "Twc_queuedIO_" );

	//////////////////////////////////////
    // BootStrap UV
	//////////////////////////////////////

	//////////////////////////////////////
	//	                           H H H
	//	                           A B C
	//	                           |L|L|L
	//							   |A|B|C
	dpinforce("GATE_CONTROL_ALL", "101010", DIG_HI, DIG_LO, MS_ALL );
	
	custMap.Mask2.bcom.BSU = 0;	//turn back on
	custMap.verifyCmd0.bcom.YBU = 1;
	serial.write( custMap.Mask2 );
	serial.write( custMap.verifyCmd0 );
	serial.run( (char *)NULL, "Twc_queuedIO_" );
	lwait( 1 MS );

	serial.read( custMap.Diag2 );
    serial.read( custMap.Diag0 );
	serial.read( custMap.Diag1 );
	serial.read( custMap.Status );

	serial.run( (char *)NULL, "Twc_queuedIO_" );

	FOR_EACH_SITE( site )
	{
		readback = serial.dequeue(site);
		bits = (readback & 0x380)>>7;	
		msLogResult( site, DSIndex, bits );

		// all other bits should be 0.

		bits = (readback & 0x07f) >> 1;

		readback = serial.dequeue(site);	// readback from Diag0
		bits += (readback & 0x3ff) >>1;

		readback = serial.dequeue(site);	// readback from Diag1
		bits += (readback & 0x3AB) >>1;

		readback = serial.dequeue(site);	// readback from Status
		bits += (readback & statusMask & 0xFFF5) >>1;	// expect BSU bit to be set

		
		msLogResult( site, DSIndex+1, bits );

	}
	DSIndex+=2;
	dpinforce("GATE_CONTROL_ALL", "000000", DIG_HI, DIG_LO, MS_ALL );
	if(fastBin()) return( msSiteStat( MS_ALL ) );

//	custMap.Mask2.bcom.BSU = 1;	//reset Mask
	custMap.verifyCmd0.bcom.YBU = 0;
//	serial.write( custMap.Mask2 );
	serial.write( custMap.verifyCmd0 );
	serial.read( custMap.Diag0 );
	serial.read( custMap.Diag1 );
	serial.read( custMap.Diag2 );
	serial.read( custMap.Status );
	serial.run( (char *)NULL, "Twc_queuedIO_" );

	//////////////////////////////////////
    // VDS OV
	//////////////////////////////////////

	//////////////////////////////////////
	//	                           H H H
	//	                           A B C
	//	                           |L|L|L
	//							   |A|B|C
	dpinforce("GATE_CONTROL_ALL", "010101", DIG_HI, DIG_LO, MS_ALL );
	
	custMap.Mask1.bcom.ALO = custMap.Mask1.bcom.BLO = custMap.Mask1.bcom.CLO = 0;	//turn back on
	custMap.verifyCmd0.bcom.YDO = 1;
	serial.write( custMap.Mask1 );
	serial.write( custMap.verifyCmd0 );
	serial.run( (char *)NULL, "Twc_queuedIO_" );
	apu12set( SXPINS_GP, APU12_FV, VBB_NOM, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	lwait( 1 MS );
    //serial.read( custMap.Diag0 );
	serial.read( custMap.Diag1 );// read twice?
	serial.read( custMap.Diag1 );// read twice?
	serial.read( custMap.Diag0 );
	serial.read( custMap.Diag2 );
	serial.read( custMap.Status );

	serial.run( (char *)NULL, "Twc_queuedIO_" );

	FOR_EACH_SITE( site )
	{
		readback = serial.dequeue(site);	// Diag1
		readback = serial.dequeue(site);	// Diag1

		bits = (readback & 0x02A)>>1;		// Diag1 again	
		msLogResult( site, DSIndex, bits );

	

        // all other bits should be 0.

		bits = (readback & 0x3d5) >> 1;

		readback = serial.dequeue(site);	// readback from Diag0
		bits += (readback & 0x3ff) >>1;

		readback = serial.dequeue(site);	// readback from Diag2
		bits += (readback & diag2Mask) >>1;

		readback = serial.dequeue(site);	// readback from Status
		bits += (readback & statusMask & 0xFFFD) >>1;	// expect DSO to be set

		
		msLogResult( site, DSIndex+1, bits );


	}
	DSIndex+=2;
	if(fastBin()) return( msSiteStat( MS_ALL ) );
	dpinforce("GATE_CONTROL_ALL", "000000", DIG_HI, DIG_LO, MS_ALL );

//	custMap.Mask1.bcom.ALO = custMap.Mask1.bcom.BLO = custMap.Mask1.bcom.CLO = 1;	//reset Mask
	custMap.verifyCmd0.bcom.YDO = 0;
//	serial.write( custMap.Mask1 );
	serial.write( custMap.verifyCmd0 );
	serial.read( custMap.Diag0 );
	serial.read( custMap.Diag1 );
	serial.read( custMap.Diag2 );
	serial.read( custMap.Status );
	serial.run( (char *)NULL, "Twc_queuedIO_" );

	//////////////////////////////////////
	//	                           H H H
	//	                           A B C
	//	                           |L|L|L
	//							   |A|B|C
	dpinforce("GATE_CONTROL_ALL", "101010", DIG_HI, DIG_LO, MS_ALL );
	
	custMap.Mask1.bcom.AHO = custMap.Mask1.bcom.BHO = custMap.Mask1.bcom.CHO = 0;	//turn back on
	custMap.verifyCmd0.bcom.YDO = 1;
	serial.write( custMap.Mask1 );
	serial.write( custMap.verifyCmd0 );
	serial.run( (char *)NULL, "Twc_queuedIO_" );
	apu12set( SXPINS_GP, APU12_FV, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	lwait( 1 MS );
	
    serial.read( custMap.Diag0 );
    serial.read( custMap.Diag1 );
	serial.read( custMap.Diag1 );
	serial.read( custMap.Diag0 );
	serial.read( custMap.Diag2 );
	serial.read( custMap.Status );

	serial.run( (char *)NULL, "Twc_queuedIO_" );

	FOR_EACH_SITE( site )
	{
		readback = serial.dequeue(site);	// Diag0
		readback = serial.dequeue(site);	// Diag1
		readback = serial.dequeue(site);	// Diag1
		bits = (readback & 0x054)>>2;	
		msLogResult( site, DSIndex, bits );

	 // all other bits should be 0.

		bits = (readback & 0x3ab) >> 1;

		readback = serial.dequeue(site);	// readback from Diag0
		bits += (readback & 0x3ff) >>1;

		readback = serial.dequeue(site);	// readback from Diag2
		bits += (readback & 0x3ff) >>1;

		readback = serial.dequeue(site);	// readback from Status
		bits += (readback & statusMask & 0xFFFD) >>1;	// expect DSO to be set

		
		msLogResult( site, DSIndex+1, bits );

	}
	DSIndex+=2;
	if(fastBin()) return( msSiteStat( MS_ALL ) );
	dpinforce("GATE_CONTROL_ALL", "000000", DIG_HI, DIG_LO, MS_ALL );

//	custMap.Mask1.bcom.AHO = custMap.Mask1.bcom.BHO = custMap.Mask1.bcom.CHO = 1;	//reset Mask
	custMap.verifyCmd0.bcom.YDO = 0;
//	serial.write( custMap.Mask1 );
	serial.write( custMap.verifyCmd0 );
	serial.read( custMap.Diag0 );
	serial.read( custMap.Diag1 );
	serial.read( custMap.Diag2 );
	serial.read( custMap.Status );
	serial.run( (char *)NULL, "Twc_queuedIO_" );

	//////////////////////////////////////
    // Offstate OL
	//////////////////////////////////////

	//Phase A
	custMap.verifyCmd1.bcom.YPS = 1;
	custMap.verifyCmd1.bcom.YSK = 1;
	custMap.config5.bcom.CPM = 0;
	serial.write( custMap.verifyCmd1 );
	serial.write( custMap.config5 );
	serial.run( (char *)NULL, "Twc_queuedIO_" );

	//////////////////////////////////////
	//	                           H H H
	//	                           A B C
	//	                           |L|L|L
	//							   |A|B|C
	dpinforce("GATE_CONTROL_ALL", "100000", DIG_HI, DIG_LO, MS_ALL );

	custMap.config5.bcom.CPM = 1;
	serial.write( custMap.config5 );
	serial.run( (char *)NULL, "Twc_queuedIO_" );

	//////////////////////////////////////
	//	                           H H H
	//	                           A B C
	//	                           |L|L|L
	//							   |A|B|C
	dpinforce("GATE_CONTROL_ALL", "000000", DIG_HI, DIG_LO, MS_ALL );

	custMap.verifyCmd1.bcom.YPL = 1;
	serial.write( custMap.verifyCmd1 );
	serial.run( (char *)NULL, "Twc_queuedIO_" );

	custMap.verifyCmd1.bcom.YPL = 0;
	serial.write( custMap.verifyCmd1 );
	serial.run( (char *)NULL, "Twc_queuedIO_" );	
	
	serial.read( custMap.verifyRslt0 );
	serial.read( custMap.Diag2 );
	serial.read( custMap.Diag1 );
	serial.read( custMap.Diag0 );
	serial.read( custMap.Status );
	serial.run( (char *)NULL, "Twc_queuedIO_" );

	FOR_EACH_SITE( site )
	{
		unsigned long unsetBitsInVerifyRslt0;

		readback = serial.dequeue(site);	// VerifyResults0
		bits = (readback & 0x080)>>7;	
		msLogResult( site, DSIndex, bits );

		//unsetBitsInVerifyRslt0 = (readback & 0x07F)>>1;	// expect PCD. PBD, and PAD to be set

		readback = serial.dequeue(site);	// Diag2
		bits = (readback & 0x002)>>1;	
		msLogResult( site, DSIndex+1, bits );

		bits = (readback & 0x3FD)>>1;		// Diag2
		//bits += unsetBitsInVerifyRslt0;

		readback = serial.dequeue(site);	// Diag1
		bits += (readback & 0x3FB)>> 1;	// expect AHO to be set

		readback = serial.dequeue(site);	// Diag0
		bits += (readback & 0x3FF )>> 1;

		readback = serial.dequeue(site);	// Status
		bits += (readback & statusMask ) >> 1;

		msLogResult( site, DSIndex+2, bits );
	}
	DSIndex+=3;
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	apu12set( SXPINS_GP, APU12_FV, VBB_NOM, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

	custMap.verifyCmd1.bcom.YSC = 1;
	custMap.config5.bcom.CPM = 0;
	serial.write( custMap.verifyCmd1 );
	serial.write( custMap.config5 );
	serial.run( (char *)NULL, "Twc_queuedIO_" );
	
	custMap.verifyCmd1.bcom.YPH = 1;
	serial.write( custMap.verifyCmd1 );
	serial.run( (char *)NULL, "Twc_queuedIO_" );

	custMap.verifyCmd1.bcom.YPH = 0;
	serial.write( custMap.verifyCmd1 );
	serial.run( (char *)NULL, "Twc_queuedIO_" );	

	serial.read( custMap.verifyRslt0 );
	serial.read( custMap.Diag2);
	serial.read( custMap.Diag1 );
	serial.read( custMap.Diag0 );
	serial.read( custMap.Status );
	serial.run( (char *)NULL, "Twc_queuedIO_" );

	FOR_EACH_SITE( site )
	{
		unsigned long unsetBitsInVerifyRslt0;

		readback = serial.dequeue(site);
		bits = (readback & 0x080)>>7;	
		msLogResult( site, DSIndex, bits );

		//unsetBitsInVerifyRslt0 = (readback & 0x37F)>>1;

		readback = serial.dequeue(site);
		bits = (readback & 0x002)>>1;	
		msLogResult( site, DSIndex+1, bits );

		bits = (readback & 0x3FD)>>1;
		//bits += unsetBitsInVerifyRslt0;

		readback = serial.dequeue(site);	// Diag1
		bits += (readback & 0x3FF )>> 1;

		readback = serial.dequeue(site);	// Diag0
		bits += (readback & 0x3FF )>> 1;

		readback = serial.dequeue(site);	// Status
		bits += (readback & statusMask ) >> 1;

		msLogResult( site, DSIndex+2, bits );
	}
	DSIndex+=3;
	if(fastBin()) return( msSiteStat( MS_ALL ) );
	
	custMap.verifyCmd1.bcom.YSC = 0;
	custMap.verifyCmd1.bcom.YPS = 0;
	custMap.verifyCmd1.bcom.YSK = 0;
	serial.write( custMap.verifyCmd1 );
	serial.run( (char *)NULL, "Twc_queuedIO_" );

	apu12set( SXPINS_GP, APU12_FV, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

	serial.read( custMap.Diag0 );
	serial.read( custMap.Diag1 );
	serial.read( custMap.Diag2 );
	serial.read( custMap.Status );
	serial.run( (char *)NULL, "Twc_queuedIO_" );

	//Phase B
	apu12set( SXPINS_GP, APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

	custMap.verifyCmd1.bcom.YPS = 0;
	custMap.verifyCmd1.bcom.YSC = 1;
	custMap.config5.bcom.CPM = 1;
	custMap.verifyCmd1.bcom.YPH = 1;
	serial.write( custMap.verifyCmd1 );
	serial.write( custMap.config5 );
	serial.run( (char *)NULL, "Twc_queuedIO_" );
	lwait( 10 MS );

	custMap.verifyCmd1.bcom.YPH = 0;
	serial.write( custMap.verifyCmd1 );
	serial.run( (char *)NULL, "Twc_queuedIO_" );

	serial.read( custMap.verifyRslt0 );
	serial.read( custMap.Diag2);
	serial.read( custMap.Diag1 );
	serial.read( custMap.Diag0 );
	serial.read( custMap.Status );
	serial.run( (char *)NULL, "Twc_queuedIO_" );

	FOR_EACH_SITE( site )
	{
		readback = serial.dequeue(site); // Verify Results0
		bits = (readback & 0x100)>>8;	
		msLogResult( site, DSIndex, bits );

		bits = (readback & 0x2FF)>>1;

		readback = serial.dequeue(site);	// Diag2
		bits += (readback & 0x2FF ) >> 1;	// expect VB to be set

		readback = serial.dequeue(site);	//Diag1
		bits += (readback & 0x3FF ) >> 1;

		readback = serial.dequeue(site);	// Status
		bits += (readback & statusMask ) >> 1;

		msLogResult( site, DSIndex+1, bits );		
	}
	DSIndex+=2;
	if(fastBin()) return( msSiteStat( MS_ALL ) );
	
	custMap.verifyCmd1.bcom.YSC = 0;
	custMap.verifyCmd1.bcom.YPS = 0;
	custMap.verifyCmd1.bcom.YSK = 0;
	serial.write( custMap.verifyCmd1 );
	serial.run( (char *)NULL, "Twc_queuedIO_" );

	apu12set( SXPINS_GP, APU12_FV, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

	serial.read( custMap.Diag0 );
	serial.read( custMap.Diag1 );
	serial.read( custMap.Diag2 );
	serial.read( custMap.Status );
	serial.run( (char *)NULL, "Twc_queuedIO_" );

	//Phase C
	custMap.verifyCmd1.bcom.YPS = 2;
	custMap.verifyCmd1.bcom.YSK = 1;
	custMap.config5.bcom.CPM = 0;
	serial.write( custMap.verifyCmd1 );
	serial.write( custMap.config5 );
	serial.run( (char *)NULL, "Twc_queuedIO_" );

	//////////////////////////////////////
	//	                           H H H
	//	                           A B C
	//	                           |L|L|L
	//							   |A|B|C
	dpinforce("GATE_CONTROL_ALL", "000010", DIG_HI, DIG_LO, MS_ALL );

	custMap.config5.bcom.CPM = 1;
	serial.write( custMap.config5 );
	serial.run( (char *)NULL, "Twc_queuedIO_" );

	//////////////////////////////////////
	//	                           H H H
	//	                           A B C
	//	                           |L|L|L
	//							   |A|B|C
	dpinforce("GATE_CONTROL_ALL", "000000", DIG_HI, DIG_LO, MS_ALL );

	custMap.verifyCmd1.bcom.YPL = 1;
	serial.write( custMap.verifyCmd1 );
	serial.run( (char *)NULL, "Twc_queuedIO_" );

	custMap.verifyCmd1.bcom.YPL = 0;
	serial.write( custMap.verifyCmd1 );
	serial.run( (char *)NULL, "Twc_queuedIO_" );	
	
	serial.read( custMap.verifyRslt0 );
	serial.read( custMap.Diag2);
	serial.read( custMap.Diag1 );
	serial.read( custMap.Diag0 );
	serial.read( custMap.Status );
	serial.run( (char *)NULL, "Twc_queuedIO_" );

	FOR_EACH_SITE( site )
	{
		unsigned long unsetBitsInVerifyRslt0;

		readback = serial.dequeue(site);	// VerifyResults0
		bits = (readback & 0x200)>>9;	
		msLogResult( site, DSIndex, bits );

		//unsetBitsInVerifyRslt0 = (readback & 0xDFF)>>1;

		readback = serial.dequeue(site);	// Diag2
		bits = (readback & 0x002)>>1;	
		msLogResult( site, DSIndex+1, bits );

		bits = (readback & 0x3FD)>>1;
		//bits += unsetBitsInVerifyRslt0;

		readback = serial.dequeue(site);	// Diag1
		bits += (readback & 0x3BF ) >> 1;	// expect CHO to be set

		readback = serial.dequeue(site);	// Diag0
		bits += (readback & 0x3FF ) >> 1;

		readback = serial.dequeue(site);	// Status
		bits += (readback & statusMask ) >> 1;

		msLogResult( site, DSIndex+2, bits );
	}
	DSIndex+=3;
	if(fastBin()) return( msSiteStat( MS_ALL ) );
	
	apu12set( SXPINS_GP, APU12_FV, VBB_NOM, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

	custMap.verifyCmd1.bcom.YSC = 1;
	custMap.config5.bcom.CPM = 0;
	serial.write( custMap.verifyCmd1 );
	serial.write( custMap.config5 );
	serial.run( (char *)NULL, "Twc_queuedIO_" );
	
	custMap.verifyCmd1.bcom.YPH = 1;
	serial.write( custMap.verifyCmd1 );
	serial.run( (char *)NULL, "Twc_queuedIO_" );

	custMap.verifyCmd1.bcom.YPH = 0;
	serial.write( custMap.verifyCmd1 );
	serial.run( (char *)NULL, "Twc_queuedIO_" );	

	serial.read( custMap.verifyRslt0 );
	serial.read( custMap.Diag2);
	serial.read( custMap.Diag1 );
	serial.read( custMap.Diag0 );
	serial.read( custMap.Status );
	serial.run( (char *)NULL, "Twc_queuedIO_" );

	FOR_EACH_SITE( site )
	{
		unsigned long unsetBitsInVerifyRslt0;

		readback = serial.dequeue(site);	// VerifyResults0
		bits = (readback & 0x200)>>9;	
		msLogResult( site, DSIndex, bits );

		//unsetBitsInVerifyRslt0 = (readback & 0xDFF)>>1;

		readback = serial.dequeue(site);	// Diag2
		bits = (readback & 0x002)>>1;	
		msLogResult( site, DSIndex+1, bits );

		bits = (readback & 0x3FD)>>1;
		//bits += unsetBitsInVerifyRslt0;

		readback = serial.dequeue(site);	// Diag1
		bits += (readback & 0x3FF ) >> 1;

		readback = serial.dequeue(site);	// Diag0
		bits += (readback & 0x3FF ) >> 1;

		readback = serial.dequeue(site);	// Status
		bits += (readback & statusMask ) >> 1;

		msLogResult( site, DSIndex+2, bits );
	}
	DSIndex+=3;
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	custMap.verifyCmd1.bcom.YSC = 0;
	custMap.verifyCmd1.bcom.YPS = 0;
	custMap.verifyCmd1.bcom.YSK = 0;
	serial.write( custMap.verifyCmd1 );
	serial.run( (char *)NULL, "Twc_queuedIO_" );

	apu12set( SXPINS_GP, APU12_FV, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

	serial.read( custMap.Diag0 );
	serial.read( custMap.Diag1 );
	serial.read( custMap.Diag2 );
	serial.read( custMap.Status );
	serial.run( (char *)NULL, "Twc_queuedIO_" );

	//////////////////////////////////////
    // Phase Disconnect
	//////////////////////////////////////

	for( phase=0; phase<6; phase++ )
	{
		//0,1,2 are GLx
		//3,4,5 are GHx
			//////////////////////////////////////
			//	                           H H H
			//	                           A B C
			//	                           |L|L|L
			//							   |A|B|C
		if( phase == 0 )
			dpinforce("GATE_CONTROL_ALL", "010000", DIG_HI, DIG_LO, MS_ALL );
		else if( phase == 1 )
			dpinforce("GATE_CONTROL_ALL", "000100", DIG_HI, DIG_LO, MS_ALL );
		else if( phase == 2 )
			dpinforce("GATE_CONTROL_ALL", "000001", DIG_HI, DIG_LO, MS_ALL );
		else if( phase == 3 )
			dpinforce("GATE_CONTROL_ALL", "100000", DIG_HI, DIG_LO, MS_ALL );
		else if( phase == 4 )
			dpinforce("GATE_CONTROL_ALL", "001000", DIG_HI, DIG_LO, MS_ALL );
		else //if( phase == 5 )
			dpinforce("GATE_CONTROL_ALL", "000010", DIG_HI, DIG_LO, MS_ALL );


		apu12set( SXPINS_GP, APU12_FV, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
		
		if( phase < 3 )
			custMap.verifyCmd1.bcom.YSC = 1;
		else
			custMap.verifyCmd1.bcom.YSK = 1;

		if( phase == 0 || phase == 3 )
			custMap.verifyCmd1.bcom.YPS = 1;
		else if( phase == 1 || phase == 4 )
			custMap.verifyCmd1.bcom.YPS = 0;
		else// if( phase == 2 || phase == 5 )
			custMap.verifyCmd1.bcom.YPS = 2;
		
		serial.write( custMap.verifyCmd1 );
		
		custMap.config5.bcom.CPM = 1;
		serial.write( custMap.config5 );

		serial.run( (char *)NULL, "Twc_queuedIO_" );

		if( phase < 3 )
		{
			custMap.verifyCmd1.bcom.YPL = 1;
			serial.write( custMap.verifyCmd1 );
			serial.run( (char *)NULL, "Twc_queuedIO_" );

			custMap.verifyCmd1.bcom.YPL = 0;
			serial.write( custMap.verifyCmd1 );
			serial.run( (char *)NULL, "Twc_queuedIO_" );
		}
		else
		{
			custMap.verifyCmd1.bcom.YPH = 1;
			serial.write( custMap.verifyCmd1 );
			serial.run( (char *)NULL, "Twc_queuedIO_" );

			custMap.verifyCmd1.bcom.YPH = 0;
			serial.write( custMap.verifyCmd1 );
			serial.run( (char *)NULL, "Twc_queuedIO_" );
		}

		serial.read( custMap.verifyRslt0 );
		serial.run( (char *)NULL, "Twc_queuedIO_" );

		FOR_EACH_SITE( site )
		{
			readback = serial.dequeue(site);

			if( phase == 0 || phase == 3 )
				bits = (readback & 0x080)>>7;	
			else if( phase == 1 || phase == 4 )
				bits = (readback & 0x100)>>8;
			else// if( phase == 2 || phase == 5 )
				bits = (readback & 0x200)>>9;

			msLogResult( site, DSIndex, bits );

		}
		DSIndex++;
		if(fastBin()) return( msSiteStat( MS_ALL ) );

		apu12set( SXPINS_GP, APU12_FV, VBB_NOM, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

		if( phase < 3 )
		{
			custMap.verifyCmd1.bcom.YPL = 1;
			serial.write( custMap.verifyCmd1 );
			serial.run( (char *)NULL, "Twc_queuedIO_" );

			custMap.verifyCmd1.bcom.YPL = 0;
			serial.write( custMap.verifyCmd1 );
			serial.run( (char *)NULL, "Twc_queuedIO_" );
		}
		else
		{
			custMap.verifyCmd1.bcom.YPH = 1;
			serial.write( custMap.verifyCmd1 );
			serial.run( (char *)NULL, "Twc_queuedIO_" );

			custMap.verifyCmd1.bcom.YPH = 0;
			serial.write( custMap.verifyCmd1 );
			serial.run( (char *)NULL, "Twc_queuedIO_" );
		}

		serial.read( custMap.verifyRslt0 );
		serial.run( (char *)NULL, "Twc_queuedIO_" );

		FOR_EACH_SITE( site )
		{
			readback = serial.dequeue(site);

			if( phase == 0 || phase == 3 )
				bits = (readback & 0x080)>>7;	
			else if( phase == 1 || phase == 4 )
				bits = (readback & 0x100)>>8;
			else// if( phase == 2 || phase == 5 )
				bits = (readback & 0x200)>>9;

			msLogResult( site, DSIndex, bits );
		}
		DSIndex++;
		if(fastBin()) return( msSiteStat( MS_ALL ) );

		apu12set( SXPINS_GP, APU12_FV, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

	}

	custMap.verifyCmd1.clr();
	serial.write( custMap.verifyCmd1 );
		
	custMap.config5.bcom.CPM = 0;
	serial.write( custMap.config5 );
	serial.run( (char *)NULL, "Twc_queuedIO_" );

	//////////////////////////////////////
	// Power-off the DUT
	if( product == A491061 )
		dpinforce( "Enable", "-", DIG_HI, DIG_LO, MS_ALL );
	else
	{
		apu12set( RESETN_APU_GP, APU12_OFF, DIG_HI, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
		apu12set( POK_APU_GP, APU12_OFF, DIG_HI, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
		dpinforce( "Enable", "-", DIG_HI, DIG_LO, MS_ALL );
	}

	apu12set( SXPINS_GP, APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	lwait( 1 MS );

	cbitclose(	C57_GNDDISC_OR_SX_GP,		//release ground clamp from Sx
				C19_APUTOSA_OR_ENABLE_GP ); //APU to SA

	cbitopen(	C40_APUTOCSXM_OR_CP3_SB_CP5_GP,
				C41_APUTOCSXO_OR_CP2_CP6_SC_GP,
				C24_APUDISC_OR_SX_GP ); //connect APUs to Sx pins

	lwait( 3 MS );

	if( temperature == HOT )
		setSPIDefaultSpeed();

    return( msSiteStat( MS_ALL ) ); // Return w/status
} // END_ETS_PRGFLOW_FUNC

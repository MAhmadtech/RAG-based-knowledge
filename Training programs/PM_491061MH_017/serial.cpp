#include	"includes.h"

// To have the "reads" check the parity of (assumed-to-be) CUSTOMER reads, define PARITY_MON as 'TRUE'
#define		DFLT_PARITY_MON			FALSE
#define		DFLT_SE_ERR_MON			FALSE

/*==========================================================================
FUNCTION:		Test_Mode_Key()

DESCRIPTION		Send a special test-mode key sequence (MSB->LSB):
					650FE, 60604, 7C339, 9E0E1, 7A13F, 5B393, 71C7D
===========================================================================*/
void Test_Mode_Key()
{

	mcurun( MCU_NOANALOG, "TestModeKey" );	// while keys were the same, replaced 49105 vector-set with 49100

#ifdef METER_PROGRAM						//  vector-set; different timings and dwells [sbk]
	reportSerialAccess( ACCESS_TESTMODE );
#endif
}

//=============================================================================================
//		  ,ad8888ba,   ad88888ba                        88            88 88   ,ad8888ba,
//		 d8"'    `"8b d8"     "8b                       ""            88 88  d8"'    `"8b
//		d8'           Y8,                                             88 88 d8'        `8b
//		88            `Y8aaaaa,    ,adPPYba, 8b,dPPYba, 88 ,adPPYYba, 88 88 88          88
//		88              `"""""8b, a8P_____88 88P'   "Y8 88 ""     `Y8 88 88 88          88
//		Y8,                   `8b 8PP""""""" 88         88 ,adPPPPP88 88 88 Y8,        ,8P
//		 Y8a.    .a8P Y8a     a8P "8b,   ,aa 88         88 88,    ,88 88 88  Y8a.    .a8P
//		  `"Y8888Y"'   "Y88888P"   `"Ybbd8"' 88         88 `"8bbdP"Y8 88 88   `"Y8888Y"'
//=============================================================================================

// Constructor
//-------------------------------------------------------------------
//	Initialize the IO queue
//
CSerialIO::CSerialIO()
{
	// reset the queue
	queueReset();

#if defined( DFLT_PARITY_MON ) && DFLT_PARITY_MON == TRUE
	parityMonitor( true );
#else
	parityMonitor( false );
#endif

#if defined( DFLT_SE_ERR_MON ) && DFLT_SE_ERR_MON == TRUE
	serialErrMonitor( true );
#else
	serialErrMonitor( false );
#endif
}

// Destructor
//-------------------------------------------------------------------
CSerialIO::~CSerialIO()
{
}

// Set the parity-checking flag
//-------------------------------------------------------------------
// Return what it was before this call
// Default/initial ON/OFF based upon conditional compile switch DFLT_PARITY_MON & User-awitch SPI_MONITORS
bool CSerialIO::parityMonitor( bool mode )
{
	bool was = parityMon; 
	parityMon = mode;
	return was;
}

// Set the SE-bit checking flag
//-------------------------------------------------------------------
// Return what it was before this call
// Default/initial ON/OFF based upon conditional compile switch DFLT_SE_ERR_MON & User-awitch SPI_MONITORS
bool CSerialIO::serialErrMonitor( bool mode )
{
	bool was = serErrMon; 
	serErrMon = mode;
	return was;
}

// Deferred write to address using <frame> and test-mode
//-------------------------------------------------------------------
//	Write a frame of all-sites data in CUSTOMER_WRITE or TEST_WRITE mode to the queue
//
//	Compute the parity:
//		Set <_parity> bit if...	CUSTOMER (<testMode> == false) and #of 1's is even
//								TESTMODE (<testMode> == true) and #of 1's is odd
//		Else, reset it.
int CSerialIO::write( serialFrame frame, bool testMode )
{
	unsigned vecBit, bitPos, onesCnt;
	static BYTE	vector[] = { 0x00, 0xFF };									// bit-value/index = 0 :: all site's bits = 0; bit-value/index = 1 :: all site's bits = 1

	assert( queuedCnt < maxIOs );											// check for too many queued commands

	*pFIFOin++ = 0x0;														// 2 bit preamble for STRn and SCK to start IO
	*pFIFOin++ = 0x0;

	frame.fields._RW = true;												// set the packet for "writing" (prior to scanning for #of 1's)
	for( onesCnt = 0, bitPos = 15; bitPos > 0; --bitPos )
	{
		vecBit = ((frame.w >> bitPos) & 0x1);								// mask the next least-significant bit
		onesCnt += vecBit;													// count #of 1's
		*pFIFOin++ = (__int64)vector[vecBit];								// choose the vector (0's or 1's) based on the bit-value
	}

	frame.fields._parity = (onesCnt & 0x1) ^ !testMode;						// odd parity for CUSTOMER; even for TESTMODE
	*pFIFOin++ = (__int64)vector[frame.fields._parity];

	*pFIFOin++ = 0x0;														// 2 bit postamble for STRn and SCK to end IO
	*pFIFOin++ = 0x0;

	accessType[queuedCnt++] = (testMode == CUSTOMER_WRITE)? CUSTOMER_e:TESTMODE_e;

   #ifdef METER_PROGRAM
	reportSerialAccess( ACCESS_QUEUEW );
   #endif
	return queuedCnt;
}

// Deferred write to address using array of <frame>s and test-mode
//-------------------------------------------------------------------
//	Write variaous frames of sites (uniques) data in CUSTOMER_WRITE or TEST_WRITE mode to the queue
//
//	Compute the parity:
//		Set <_parity> bit if...	CUSTOMER (<testMode> == false) and #of 1's is even
//								TESTMODE (<testMode> == true) and #of 1's is odd
//		Else, reset it.
int CSerialIO::write( serialFrame *frame, bool testMode )
{
	unsigned bitPos, site, onesCnt[NUM_SITES];
	BYTE vector;

	assert( queuedCnt < maxIOs );											// check for too many queued commands

	*pFIFOin++ = 0x0;														// 2 bit preamble for STRn and SCK to start IO
	*pFIFOin++ = 0x0;

	for( site = 0; site < NUM_SITES; ++site )
	{
		onesCnt[site] = 0;													// zero the per-site count of 1's (for parity)
		frame[site].fields._RW = true;										// set the packets for "writing" (prior to scanning for #of 1's)
	}

	for( bitPos = 15; bitPos > 0; --bitPos )
	{
		vector = 0x00;														// start with next vector's site-bits all at 0
		for( site = 0; site < NUM_SITES; ++site )
		{
			vector |= ((frame[site].w >> bitPos) & 0x1) << site;			// mask the next least-significant bit into site's bit-position
			onesCnt[site] += ((frame[site].w >> bitPos) & 0x1);				// count #of 1's
		}
		*pFIFOin++ = (__int64)vector;										// queue the vector
	}

	vector = 0x00;															// start with next vector's site-bits all at 0
	for( site = 0; site < NUM_SITES; ++site )
	{
		frame[site].fields._parity = (onesCnt[site] & 0x1) ^ !testMode;		// odd parity for CUSTOMER; even for TESTMODE
		vector |= (frame[site].fields._parity & 0x1) << site;				// mask the next least-significant bit into site's bit-position
	}
	*pFIFOin++ = (__int64)vector;

	*pFIFOin++ = 0x0;														// 2 bit postamble for STRn and SCK to end IO
	*pFIFOin++ = 0x0;

	accessType[queuedCnt++] = (testMode == CUSTOMER_WRITE)? CUSTOMER_e:TESTMODE_e;

   #ifdef METER_PROGRAM
	reportSerialAccess( ACCESS_QUEUEW );
   #endif
	return queuedCnt;
}

// Deferred read from address (posted to queue) -- for CUSTOMER (default)
// Immediate read of <tmMap> shadow register    -- for TESTMODE
//-------------------------------------------------------------------
int CSerialIO::read( serialFrame frame, bool testMode, bool isStatus )
{
	unsigned vecBit, onesCnt;
	static BYTE	vector[] = { 0x00, 0xFF };									// bit-value/index = 0 :: all site's bits = 0; bit-value/index = 1 :: all site's bits = 1
	int bitPos;

	//if( testMode )
	//	return tmMap.readShadow( frame.fields._address );
	//else
	//{

		assert( queuedCnt < maxIOs );											// check for too many queued commands

		*pFIFOin++ = 0x0;														// 2 bit preamble for STRn and SCK to start IO
		*pFIFOin++ = 0x0;
		
		onesCnt = 0;
		
		if( isStatus )
			frame.fields._RW = true;											// set the packet for "writing" (prior to scanning for #of 1's)
		else
			frame.fields._RW = false;											// set the packet for "reading" (prior to scanning for #of 1's)

		for( bitPos = 4; bitPos >= 0; --bitPos )
		{
			vecBit = ((frame.fields._address >> bitPos) & 0x1);					// mask the next least-significant bit
			onesCnt += vecBit;													// count #of 1's
			*pFIFOin++ = (__int64)vector[vecBit];								// choose the vector (0's or 1's) based on the bit-value
		}

		
		if( isStatus )
		{
			for( bitPos = 10; bitPos > 0; --bitPos )
			{
				vecBit = ((frame.w >> bitPos) & 0x1);					// mask the next least-significant bit
				onesCnt += vecBit;													// count #of 1's
				*pFIFOin++ = (__int64)vector[vecBit];								// choose the vector (0's or 1's) based on the bit-value
			}
		}
		else
		{
			for( bitPos = 10; bitPos > 0; --bitPos )						// after <_address>, the rest is 0x000 (except for <_parity>)
				*pFIFOin++ = (__int64)0x00;
		}
		frame.fields._parity = (onesCnt & 0x1) ^ 0x1;							// odd parity for CUSTOMER
		*pFIFOin++ = (__int64)frame.fields._parity? 0xFF : 0x00;

		*pFIFOin++ = 0x0;														// 2 bit postamble for STRn and SCK to end IO
		*pFIFOin++ = 0x0;

		accessType[queuedCnt++] = (isStatus == true)? STATUS_e:REGISTER_e;
		++readDataCnt;

	   #ifdef METER_PROGRAM
		reportSerialAccess( ACCESS_QUEUER );
	   #endif
	//}
	return queuedCnt;
}

// Write to address with per-site data in CUSTOMER_WRITE or TEST_WRITE mode
//-------------------------------------------------------------------
int CSerialIO::write( unsigned int reg_address, UWORD *pPayload, bool testMode )
{
	BYTE vecData, parity[NUM_SITES];
	int site;

	assert( queuedCnt < maxIOs );					// check for too many queued commands

	FOR_EACH_SITE( site )
	{
		pPayload[site] = SPI_ADDRESS(reg_address) | SPI_WRITE_BIT | pPayload[site] & 0x3FF;
		parity[site] = 0x0;							// merge address and write-bit into payload/data; init parity accumulators
	}

	for( int i = 0; i < 2; ++i )					// 2 bit preamble for STRn and SCK to start IO
		*pFIFOin++ = 0x0;
	for( int bitPos = 15; bitPos > 0; --bitPos )
	{
		vecData = 0x0;								// assume 4 sites of 0's
		FOR_EACH_SITE( site )
		{
			if( pPayload[site] >> bitPos & 0x1 )
			{
				vecData |= (0x1 << site);			// this site has a 1
				parity[site] ^= 0x1;
			}
		}
		*pFIFOin++ = (__int64)vecData;
	}

	vecData = 0x0;
	FOR_EACH_SITE( site )
	{
		if( !testMode )
			parity[site] ^= 0x1;
		vecData |= parity[site] << site;			// parity bit
	}
	*pFIFOin++ = (__int64)vecData;

	for( int i = 0; i < 2; ++i )					// 2 bit postamble for STRn and SCK to end IO
		*pFIFOin++ = 0x0;

	accessType[queuedCnt++] = (testMode == CUSTOMER_WRITE)? CUSTOMER_e:TESTMODE_e;

   #ifdef METER_PROGRAM
	reportSerialAccess( ACCESS_QUEUEW );
   #endif

	return queuedCnt;
}

// Write to address with (same) data (for all sites) in CUSTOMER_WRITE or TEST_WRITE mode
//-------------------------------------------------------------------
int CSerialIO::write( unsigned int reg_address, UWORD data, bool testMode )
{
	BYTE vecData, parity;

	assert( queuedCnt < maxIOs );					// check for too many queued commands

	data = SPI_ADDRESS(reg_address) | SPI_WRITE_BIT | (data & 0x3FF);
	parity = 0x0;									// merge address and write-bit into payload/data; init parity accumulator

	for( int i = 0; i < 2; ++i )					// 2 bit preamble for STRn and SCK to start IO
		*pFIFOin++ = 0x0;

	for( int bitPos = 15; bitPos > 0; --bitPos )
	{
		vecData = 0x0;								// assume 4 sites of 0's
		if( data >> bitPos & 0x1 )
		{
			vecData = 0xF;							// 4 sites of 1's
			parity ^= 0x1;
		}
		*pFIFOin++ = (__int64)vecData;
	}

	if( !testMode )
		parity ^= 0x1;

	*pFIFOin++ = (parity? 0xF:0x0);					// 4 sites of parity

	for( int i = 0; i < 2; ++i )					// 2 bit postamble for STRn and SCK to end IO
		*pFIFOin++ = 0x0;

	accessType[queuedCnt++] = (testMode == CUSTOMER_WRITE)? CUSTOMER_e:TESTMODE_e;

   #ifdef METER_PROGRAM
	reportSerialAccess( ACCESS_QUEUEW );
   #endif

	return queuedCnt;
}

// Read from address
int CSerialIO::read( unsigned int reg_address )
{
	BYTE vecData, parity;
	UWORD data;

	assert( queuedCnt < maxIOs );					// check for too many queued commands

	data = SPI_ADDRESS(reg_address);				// no WR-bit and no data -- just address
	parity = 0x0;									// merge address and write-bit into payload/data; init parity accumulator

	for( int i = 0; i < 2; ++i )					// 2 bit preamble for STRn and SCK to start IO
		*pFIFOin++ = 0x0;

	for( int bitPos = 15; bitPos > 0; --bitPos )
	{
		vecData = 0x0;								// assume 4 sites of 0's
		if( data >> bitPos & 0x1 )
		{
			vecData = 0xF;							// 4 sites of 1's
			parity ^= 0x1;
		}
		*pFIFOin++ = (__int64)vecData;
	}

	*pFIFOin++ = (parity? 0xF:0x0);					// 4 sites of parity

	for( int i = 0; i < 2; ++i )					// 2 bit postamble for STRn and SCK to end IO
		*pFIFOin++ = 0x0;

	accessType[queuedCnt++] = (reg_address == STATUS)? STATUS_e:REGISTER_e;
	++readDataCnt;

   #ifdef METER_PROGRAM
	reportSerialAccess( ACCESS_QUEUER );
   #endif

	return queuedCnt;
}

// Run the queued-up data using
//-------------------------------------------------------------------
int CSerialIO::run( unsigned long int reg_address, UWORD *wData, bool testMode, char* analog_seq )
{
	write( reg_address, wData, testMode );
	return run( analog_seq );
}

int CSerialIO::run( unsigned long int reg_address, UWORD wData, bool testMode, char* analog_seq )
{
	write( reg_address, wData, testMode );
	return run( analog_seq );
}

int CSerialIO::run( unsigned long int reg_address, char* analog_seq )
{
	read( reg_address );
	run( analog_seq );
	return 1;
}

// Run the queued-up data using optional analog and/or specified digital patterns (defualt to NULL)
//-------------------------------------------------------------------
int CSerialIO::run( char* analog_seq, char* vectorSet )
{
	int retVal = 0;
	char digPat[32];

	if( vectorSet )
		assert( strlen(vectorSet) < _countof(digPat)-4 );

	strcpy( digPat, (vectorSet == NULL)? "queuedIO_" : vectorSet );
	itoa( queuedCnt, digPat+strlen(digPat), 10 );

	dpinvecblockwrite( "SDI", digPat, DPIN_DRVDATA, 0, queuedCnt * vecsPerFrame, FIFOin, MS_ALL );
	mcurun( analog_seq, digPat );

	// Any read-data to extract?
	if( readDataCnt || serErrMon )
	{
		int site;
		int i, j, bitLen, dataCnt, onesCnt;
		UWORD wData;
		BYTE parity, *pParity;

		FOR_EACH_SITE( site )
		{
			int captCnt = dpingetcapturedata( "SDO", DPIN_CAPTDATA, capturesPerFrame * queuedCnt, captureStack, site );
			assert( !drv.is_online || capturesPerFrame * queuedCnt == captCnt );

			if( serErrMon )
			{
				for( i = 0; i < queuedCnt; ++i )		// check every bit#2 (the SE bit) for a non-zero value
					if( captureStack[capturesPerFrame * i + SEbit] & 0x1 )
						reportSEError( site, i );
			}

			if( readDataCnt )
			{
				pFIFOout[site] = &FIFOout[site][0];		// point at the site's FIFO-out queue
				pFIFOparityPass[site] = &FIFOparityPass[site][0];
				pParity = &FIFOparity[site][0];
				for( dataCnt = readDataCnt, i = 0; dataCnt > 0 && i < queuedCnt; ++i )
				{										// for each block that was executed...
					onesCnt = 0;
					for( int bit = 0; bit < 15; ++bit )	// for parity check.
						onesCnt += (int)(captureStack[capturesPerFrame * i + bit]) & 0x1;

					switch( accessType[i] )				//  ...while there are read-blocks...
					{
					case REGISTER_e:					//  ...get 10 bits starting after the address
						bitLen = readDataLen;
						pCaptStack = &captureStack[capturesPerFrame * i + adrsLen ];
						goto readData;

					case STATUS_e:						//  ...get 15 bits starting at the begining of the capture
						bitLen = readStatusLen;
						pCaptStack = &captureStack[capturesPerFrame * i ];

					readData:
						wData = 0x000;					// formulate the word from the bits captured for the site
						for( j = 0; j < bitLen; ++j )
							wData = (wData << 1) | ( (UWORD)(*pCaptStack++) & 0x1 );
						wData = (wData << 1) | ( (UWORD)(*pCaptStack) & 0x1 );	// or the CSerial class, expect parity in the word
						*(pFIFOout[site]++) = wData;	// copy it into the FIFOout for easy/fast retrieval

						*pParity++ = parity = (UWORD)(*pCaptStack++) & 0x1;
						*(pFIFOparityPass[site]++) = ((++onesCnt & 0x1) == parity);
						if( parityMon && ((++onesCnt & 0x1) != parity) )	// expect odd parity
							reportParityError( site, retVal, parity, onesCnt & 0x1 );

						--dataCnt;
						break;
					}
				}
			}

			pFIFOout[site] = &FIFOout[site][0];	// reset the pointer to FIFOout for the site
			pFIFOparityPass[site] = &FIFOparityPass[site][0];
		}
	}
	// reset the queue
	queueReset();

	return retVal;
}

UWORD CSerialIO::dequeue( UWORD *pwData )		// get (next) read-data all sites
{
	int site;
	bool placeHolder;
	FOR_EACH_SITE( site )
	{
		pwData[site] = *(pFIFOout[site]++);
		placeHolder = *(pFIFOparityPass[site]++);
	}
	return 0;
}

UWORD CSerialIO::dequeue( UWORD *pwData, bool *pwParityPassed )	// get (next) read-data all sites with parity status
{
	int site;
	FOR_EACH_SITE( site )
	{
		pwData[site] = *(pFIFOout[site]++);
		pwParityPassed[site] = *(pFIFOparityPass[site]++);
	}
	return 0;
}

UWORD CSerialIO::dequeue( int site )			// get (next) read-data per-site
{
	UWORD retVal = *(pFIFOout[site]++);
	bool placeHolder = *(pFIFOparityPass[site]++);
	return retVal;
}

UWORD CSerialIO::dequeue(int site, bool *parityPassed)
{
	UWORD retVal = *(pFIFOout[site]++);
	*parityPassed = *(pFIFOparityPass[site]++);
	return retVal;
}

int CSerialIO::queueReset( void )
{
	int was = queuedCnt;

	readDataCnt = queuedCnt = 0;
	pFIFOin = FIFOin;
	for( int site = 0; site < NUM_SITES; ++site )
	{
		pFIFOout[site] = &FIFOout[site][0];
		pFIFOparityPass[site] = &FIFOparityPass[site][0];
	}

	return was;
}

void CSerialIO::reportParityError( int site, UWORD data, int act, int exp )
{
	if( parityMon && drv.is_online )
	{
		etsSetTextColor( WARNING_COLOR );
		etsprintf( "Serial IO, parity error detected: T%d.%d: Site #%d: Data: 0x%04X [parity = %c, expected %c)\n", 
			SetTestNumber(-1), SetSubTestNumber(-1), site, data, '0' + act, '0' + exp );
		etsSetTextColor( TEXT_COLOR );
	}
}

void CSerialIO::reportSEError( int site, int frameNo )
{
	if( serErrMon && drv.is_online )
	{
		etsSetTextColor( WARNING_COLOR );
		etsprintf( "Serial IO, serial error detected: T%d.%d: Site #%d: Frame number: %d (likely from previous I/O transaction)\n", 
			SetTestNumber(-1), SetSubTestNumber(-1), site, frameNo );
		etsSetTextColor( TEXT_COLOR );
	}
}

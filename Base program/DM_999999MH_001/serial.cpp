#include	"includes.h"

// To have the "reads" check the parity of (assumed-to-be) CUSTOMER reads, define PARITY_MON as 'TRUE'
#define		DFLT_CRC_MON			FALSE
#define		DFLT_SE_ERR_MON			FALSE

/*==========================================================================
FUNCTION:		Test_Mode_Unlock()

DESCRIPTION		Send test-mode Unlock Codes.  Two sequential Writes to Addr 0x22C
				Write 1: 0x1234
				Write 2: 0x5678
===========================================================================*/
void Test_Mode_Unlock()
{

	mcurun( MCU_NOANALOG, "TestModeUnlock" );	
}

/*==========================================================================
FUNCTION:		Ramp_Powerdown()

DESCRIPTION		Does a slow powerdown to avoid spikes on RDSON and other pins
===========================================================================*/
void Ramp_Powerdown_10V()
{
	sp100set(VBB1_SPU_GP, SP_FVAWG, 5, SP_10V, SP_20MA );
	sp100awgselect( VBB1_SPU_GP, "Ramp_Powerdown_10V_AWG", 1, 1, (sizeof(Ramp_Powerdown_10V_AWG_Data)/sizeof(double)) , 0 );
	mcuconnect( MCU_CH0, "GROUP%d", VBB1_SPU_GP);
	mcurun( Ramp_Powerdown_SEQ, MCU_NODIGITAL ); //
}

void Ramp_Powerdown_30V()
{
	sp100set(VBB1_SPU_GP, SP_FVAWG, 12.0, SP_30V, SP_100MA );
	lwait(2 MSEC);
	sp100awgselect( VBB1_SPU_GP, "Ramp_Powerdown_AWG", 1, 1, (sizeof(Ramp_Powerdown_AWG_Data)/sizeof(double)) , 0 );
	mcuconnect( MCU_CH0, "GROUP%d", VBB1_SPU_GP);
	mcurun( Ramp_Powerdown_SEQ, MCU_NODIGITAL ); //
}

void Ramp_Powerdown_100V()
{
	sp100set(VBB1_SPU_GP, SP_FVAWG, 12.0, SP_100V, SP_100MA );
	lwait(5 MSEC);
	sp100awgselect( VBB1_SPU_GP, "Ramp_Powerdown_100V_AWG", 1, 1, (sizeof(Ramp_Powerdown_100V_AWG_Data)/sizeof(double)) , 0 );
	mcuconnect( MCU_CH0, "GROUP%d", VBB1_SPU_GP);
	mcurun( Ramp_Powerdown_SEQ, MCU_NODIGITAL ); //
	lwait(1 MSEC);
}


/*==========================================================================
FUNCTION:		CRCChecksum()

DESCRIPTION		Recursively calculates a 5-bit CRC checksum for bits 31 through
				5 of a 32 bit number. (Bits 4 through 0 must be 0)
===========================================================================*/
unsigned long CRCChecksum( unsigned long paddedNumber, bool initialize )
{
	const unsigned short wordSize = 32, polynomialSize = 5;
	const unsigned long polynomial = 0x25;		// x^5 + x^2 + x
	unsigned long divisor, shiftedInput, checksum, dividend,cMask;
	unsigned int numberShifts;


	// complement first n bits of paddedNumber.
	if (initialize)
	{
		// build complement mask
		cMask = 0;
		for ( unsigned short bitCount = wordSize - 1; bitCount >= wordSize - polynomialSize; --bitCount )
			cMask |= 0x1 << bitCount;
		paddedNumber ^= cMask;
	}

	// find highest order 1 in paddedNumber
	shiftedInput = paddedNumber;
	numberShifts = 0;
	while ( shiftedInput >>= 1 )
		numberShifts += 1;

	// shift polynomial up to highest order 1 and pad with 1s
	divisor = polynomial << (numberShifts - 5);

	// divide paddedNumber by shifted polynomial
	dividend = paddedNumber ^ divisor;

	// get remainder
	checksum = dividend & 0x1F;		// last five bits

	if ( dividend & 0xFFFFFFE0 )
		checksum = CRCChecksum( dividend, FALSE );

	return checksum;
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

#if defined( DFLT_CRC_MON ) && DFLT_CRC_MON == TRUE
	CRCMonitor( true );
#else
	CRCMonitor( false );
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
bool CSerialIO::CRCMonitor( bool mode )
{
	bool was = CRCMon; 
	CRCMon = mode;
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
//	Write a frame of all-sites data in, testMode feature not coded yet but is intended for EEPROM reads (more than 32 bits)
//	NOTE: each site of the FIFOin array takes up 2 bits.  0 = 0b00, 1=0b01, Z=0b11
int CSerialIO::write( serialFrame frame, bool testMode )
{
	//const unsigned short maxBits = 46;										// frame size - 2 start bits - 2 stop bits - SlaveAddr - R/W, AE, DE, N/ACK bits, basically only user input bits
	//const unsigned short checksumSize = 5;								// number of bits in checksum

	unsigned vecBit;
	short bitPos;
	unsigned int reg_address;
	static BYTE	wrData[] = { 0x00, 0x55 };									// bit-value/index = 00 :: all site's bits = 0; bit-value/index = 01 :: all site's bits = 1; 
																			// bit-value/index = 11 :: all site's bits = Z

	reg_address = frame.fields._address / 4;								//Reg adress is div by 4 for 4 byte write, div by 2 for 2 byte write.

	assert( queuedCnt < maxIOs );											// check for too many queued commands

	*pFIFOin++ = ONE_ALLSITES;												// 2 bit preamble: 1 -> 0 on SDI while CLK is HI to start IO
	*pFIFOin++ = 0x00;

	//Slave Addr & R/W
	*pFIFOin++ = ONE_ALLSITES;												//SAddr[6] = 1 All Sites
	*pFIFOin++ = 0x00;														//SAddr[5] = 0 All Sites
	*pFIFOin++ = ONE_ALLSITES;												//SAddr[4] = 1 All Sites
	*pFIFOin++ = 0x00;														//SAddr[3] = 0 All Sites
	*pFIFOin++ = ONE_ALLSITES;												//SAddr[2] = 1 All Sites
	*pFIFOin++ = 0x00;														//SAddr[1] = 0 All Sites
	*pFIFOin++ = ONE_ALLSITES;												//SAddr[0] = 1 All Sites
	*pFIFOin++ = 0x00;														// R/W = 0 for Write

	*pFIFOin++ = HIZ_ALLSITES;												// ACK = Z for Slave Ack

	//AE & Target Addr(lower 7 bits)
	*pFIFOin++ = ONE_ALLSITES;												// AE = 1 for Addr Extension
	for( bitPos = registerAddressBits/2 - 1; bitPos >= 0; --bitPos )
	{
		vecBit = ((reg_address >> bitPos) & 0x1);							// mask the next least-significant bit
		*pFIFOin++ = (__int64)wrData[vecBit];								// choose the wrData (0's or 1's) based on the bit-value
	}

	*pFIFOin++ = HIZ_ALLSITES;												// ACK = Z for Slave Ack

	//DE & Target Addr(upper 7 bits)
	*pFIFOin++ = ONE_ALLSITES;												// DE = 1 for Data Extension
	for( bitPos = registerAddressBits/2 - 1; bitPos >= 0; --bitPos )
	{
		vecBit = ((reg_address >> (bitPos + 7)) & 0x1);						// mask the next least-significant bit
		*pFIFOin++ = (__int64)wrData[vecBit];								// choose the vector (0's or 1's) based on the bit-value
	}

	*pFIFOin++ = HIZ_ALLSITES;												// ACK = Z for Slave Ack

	//Write Data - [7:0]
	for( bitPos = 7; bitPos >= 0; --bitPos )
	{
		vecBit = ((frame.fields.content >> bitPos ) & 0x1);					// mask the next least-significant bit
		*pFIFOin++ = (__int64)wrData[vecBit];								// choose the vector (0's or 1's) based on the bit-value
	}

	*pFIFOin++ = HIZ_ALLSITES;												// ACK = Z for Slave Ack

	//Write Data - [15:8]
	for( bitPos = 7; bitPos >= 0; --bitPos )
	{
		vecBit = ((frame.fields.content >> (bitPos + 8) ) & 0x1);			// mask the next least-significant bit
		*pFIFOin++ = (__int64)wrData[vecBit];								// choose the vector (0's or 1's) based on the bit-value
	}

	*pFIFOin++ = HIZ_ALLSITES;												// ACK = Z for Slave Ack

	//Write Data - [23:16]
	for( bitPos = 7; bitPos >= 0; --bitPos )
	{
		vecBit = ((frame.fields.content >> (bitPos + 16) ) & 0x1);			// mask the next least-significant bit
		*pFIFOin++ = (__int64)wrData[vecBit];								// choose the vector (0's or 1's) based on the bit-value
	}

	*pFIFOin++ = HIZ_ALLSITES;												// ACK = Z for Slave Ack

	//Write Data - [31:24]
	for( bitPos = 7; bitPos >= 0; --bitPos )
	{
		vecBit = ((frame.fields.content >> (bitPos + 24) ) & 0x1);			// mask the next least-significant bit
		*pFIFOin++ = (__int64)wrData[vecBit];								// choose the vector (0's or 1's) based on the bit-value
	}

	*pFIFOin++ = HIZ_ALLSITES;												// ACK = Z for Slave Ack

	*pFIFOin++ = 0x00;														// 2 bit postamble: 0 -> 1 on SDI while CLK is HI to end IO
	*pFIFOin++ = ONE_ALLSITES;

	accessType[queuedCnt++] = TESTMODE_e;

   #ifdef METER_PROGRAM
	reportSerialAccess( ACCESS_QUEUEW );
   #endif
	return queuedCnt;
}

// Deferred write to address using array of <frame>s and test-mode
//-------------------------------------------------------------------
//	Write variaous frames of sites (uniques) data, testMode feature not coded yet but is intended for EEPROM reads (more than 32 bits)
//	NOTE: each site of the FIFOin array takes up 2 bits.  0 = 0b00, 1=0b01, Z=0b11
int CSerialIO::write( serialFrame *frame, bool testMode )
{
	unsigned site, vecBit;
	short bitPos;
	static BYTE	vector;		
	unsigned int reg_address[NUM_SITES];

	FOR_EACH_SITE(site)
		reg_address[site] = frame[site].fields._address / 4;				//Reg address is div by 4 for 4 byte read, div by 2 for 2 byte read.
																				
	assert( queuedCnt < maxIOs );											// check for too many queued commands

	*pFIFOin++ = ONE_ALLSITES;												// 2 bit preamble: 1 -> 0 on SDI while CLK is HI to start IO
	*pFIFOin++ = 0x00;

	//Slave Addr & R/W
	*pFIFOin++ = ONE_ALLSITES;												//SAddr[6] = 1 All Sites
	*pFIFOin++ = 0x00;														//SAddr[5] = 0 All Sites
	*pFIFOin++ = ONE_ALLSITES;												//SAddr[4] = 1 All Sites
	*pFIFOin++ = 0x00;														//SAddr[3] = 0 All Sites
	*pFIFOin++ = ONE_ALLSITES;												//SAddr[2] = 1 All Sites
	*pFIFOin++ = 0x00;														//SAddr[1] = 0 All Sites
	*pFIFOin++ = ONE_ALLSITES;												//SAddr[0] = 1 All Sites
	*pFIFOin++ = 0x00;														// R/W = 0 for Write

	*pFIFOin++ = HIZ_ALLSITES;												// ACK = Z for Slave Ack

	//AE & Target Addr(lower 7 bits)
	*pFIFOin++ = ONE_ALLSITES;												// AE = 1 for Addr Extension
	for( bitPos = registerAddressBits/2 - 1; bitPos >= 0; --bitPos )
	{
		vector = 0x00;														// start with next vector's site-bits all at 0
		
		for( site = 0; site < NUM_SITES; ++site )
		{
			vecBit = ((reg_address[site] >> bitPos) & 0x1);					// mask the next least-significant bit from the frame address
			vector |= vecBit << (2*site);									// mask the next least-significant bit into site's bit-position
		}
		*pFIFOin++ = (__int64)vector;										// queue the vector
	}

	*pFIFOin++ = HIZ_ALLSITES;												// ACK = Z for Slave Ack

	//DE & Target Addr(upper 7 bits)
	*pFIFOin++ = ONE_ALLSITES;												// DE = 1 for Data Extension
	for( bitPos = registerAddressBits/2 - 1; bitPos >= 0; --bitPos )
	{
		vector = 0x00;														// start with next vector's site-bits all at 0
		
		for( site = 0; site < NUM_SITES; ++site )
		{
			vecBit = ((reg_address[site] >> (bitPos+7) ) & 0x1);			// mask the next least-significant bit from the frame address
			vector |= vecBit << (2*site);									// mask the next least-significant bit into site's bit-position
		}
		*pFIFOin++ = (__int64)vector;										// queue the vector
	}

	*pFIFOin++ = HIZ_ALLSITES;												// ACK = Z for Slave Ack

	//Write Data - [7:0]
	for( bitPos = 7; bitPos >= 0; --bitPos )
	{
		vector = 0x00;														// start with next vector's site-bits all at 0
		
		for( site = 0; site < NUM_SITES; ++site )
		{
			vecBit = ((frame[site].fields.content >> bitPos ) & 0x1);		// mask the next least-significant bit from the frame content
			vector |= vecBit << (2*site);									// mask the next least-significant bit into site's bit-position
		}
		*pFIFOin++ = (__int64)vector;										// queue the vector
	}

	*pFIFOin++ = HIZ_ALLSITES;												// ACK = Z for Slave Ack

	//Write Data - [15:8]
	for( bitPos = 7; bitPos >= 0; --bitPos )
	{
		vector = 0x00;														// start with next vector's site-bits all at 0
		
		for( site = 0; site < NUM_SITES; ++site )
		{
			vecBit = ((frame[site].fields.content >> (bitPos+8) ) & 0x1);	// mask the next least-significant bit from the frame content
			vector |= vecBit << (2*site);									// mask the next least-significant bit into site's bit-position
		}
		*pFIFOin++ = (__int64)vector;										// queue the vector
	}

	*pFIFOin++ = HIZ_ALLSITES;												// ACK = Z for Slave Ack

	//Write Data - [23:16]
	for( bitPos = 7; bitPos >= 0; --bitPos )
	{
		vector = 0x00;														// start with next vector's site-bits all at 0
		
		for( site = 0; site < NUM_SITES; ++site )
		{
			vecBit = ((frame[site].fields.content >> (bitPos+16) ) & 0x1);	// mask the next least-significant bit from the frame content
			vector |= vecBit << (2*site);									// mask the next least-significant bit into site's bit-position
		}
		*pFIFOin++ = (__int64)vector;										// queue the vector
	}

	*pFIFOin++ = HIZ_ALLSITES;												// ACK = Z for Slave Ack

	//Write Data - [31:24]
	for( bitPos = 7; bitPos >= 0; --bitPos )
	{
		vector = 0x00;														// start with next vector's site-bits all at 0
		
		for( site = 0; site < NUM_SITES; ++site )
		{
			vecBit = ((frame[site].fields.content >> (bitPos+24) ) & 0x1);	// mask the next least-significant bit from the frame content
			vector |= vecBit << (2*site);									// mask the next least-significant bit into site's bit-position
		}
		*pFIFOin++ = (__int64)vector;										// queue the vector
	}

	*pFIFOin++ = HIZ_ALLSITES;												// ACK = Z for Slave Ack

	*pFIFOin++ = 0x00;														// 2 bit postamble: 0 -> 1 on SDI while CLK is HI to end IO
	*pFIFOin++ = ONE_ALLSITES;

	accessType[queuedCnt++] = TESTMODE_e;

   #ifdef METER_PROGRAM
	reportSerialAccess( ACCESS_QUEUEW );
   #endif
	return queuedCnt;
}

// Deferred read from address (posted to queue) -- for CUSTOMER (default)
// Immediate read of <tmMap> shadow register    -- for TESTMODE
//-------------------------------------------------------------------
int CSerialIO::read( serialFrame frame, bool testMode )
{
	unsigned vecBit;
	short bitPos;
	unsigned int reg_address;
	static BYTE	wrData[] = { 0x00, 0x55 };									// bit-value/index = 00 :: all site's bits = 0; bit-value/index = 01 :: all site's bits = 1; 
																			// bit-value/index = 11 :: all site's bits = Z     This is because the vectors use two bits for three options (0,1,Z)

	
	reg_address = frame.fields._address / 4;								//Reg adress is div by 4 for 4 byte read, div by 2 for 2 byte read. This is because of the naming of the registers in 893331. Ex: The 1st register is address 0x004. Divid by 4 gets you 1 for the first register.  

	assert( queuedCnt < maxIOs );											// check for too many queued commands

	*pFIFOin++ = ONE_ALLSITES;												// 2 bit preamble: 1 -> 0 on SDI while CLK is HI to start IO
	*pFIFOin++ = 0x00;

	//Slave Addr & R/W
	*pFIFOin++ = ONE_ALLSITES;												//SAddr[6] = 1 All Sites
	*pFIFOin++ = 0x00;														//SAddr[5] = 0 All Sites
	*pFIFOin++ = ONE_ALLSITES;												//SAddr[4] = 1 All Sites
	*pFIFOin++ = 0x00;														//SAddr[3] = 0 All Sites
	*pFIFOin++ = ONE_ALLSITES;												//SAddr[2] = 1 All Sites
	*pFIFOin++ = 0x00;														//SAddr[1] = 0 All Sites
	*pFIFOin++ = ONE_ALLSITES;												//SAddr[0] = 1 All Sites
	*pFIFOin++ = ONE_ALLSITES;												// R/W = 1 for Read

	*pFIFOin++ = HIZ_ALLSITES;												// ACK = Z for Slave Ack

	//AE & Target Addr(lower 7 bits)
	*pFIFOin++ = ONE_ALLSITES;												// AE = 1 for Addr Extension
	for( bitPos = registerAddressBits/2 - 1; bitPos >= 0; --bitPos )
	{
		vecBit = ((reg_address >> bitPos) & 0x1);							// mask the next least-significant bit
		*pFIFOin++ = (__int64)wrData[vecBit];								// choose the wrData (0's or 1's) based on the bit-value
	}

	*pFIFOin++ = HIZ_ALLSITES;												// ACK = Z for Slave Ack

	//DE & Target Addr(upper 7 bits)
	*pFIFOin++ = ONE_ALLSITES;												// DE = 1 for Data Extension
	for( bitPos = registerAddressBits/2 - 1; bitPos >= 0; --bitPos )
	{
		vecBit = ((reg_address >> (bitPos + 7)) & 0x1);						// mask the next least-significant bit
		*pFIFOin++ = (__int64)wrData[vecBit];								// choose the vector (0's or 1's) based on the bit-value
	}

	*pFIFOin++ = HIZ_ALLSITES;												// ACK = Z for Slave Ack

	//Receive Data [7:0]
	for( bitPos = 7; bitPos >= 0; --bitPos )
		*pFIFOin++ = (__int64)HIZ_ALLSITES;									// Set to Hi-Z so DUT can drive RCV pin of ATE

	*pFIFOin++ = 0x00;														// ACK = 0 for Master Ack

	//Receive Data - [15:8]
	for( bitPos = 7; bitPos >= 0; --bitPos )
		*pFIFOin++ = (__int64)HIZ_ALLSITES;									// Set to Hi-Z so DUT can drive RCV pin of ATE

	*pFIFOin++ = 0x00;														// ACK = 0 for Master Ack

	//Receive Data - [23:16]
	for( bitPos = 7; bitPos >= 0; --bitPos )
		*pFIFOin++ = (__int64)HIZ_ALLSITES;									// Set to Hi-Z so DUT can drive RCV pin of ATE

	*pFIFOin++ = 0x00;														// ACK = 0 for Master Ack

	//Receive Data - [31:24]
	for( bitPos = 7; bitPos >= 0; --bitPos )
		*pFIFOin++ = (__int64)HIZ_ALLSITES;									// Set to Hi-Z so DUT can drive RCV pin of ATE

	*pFIFOin++ = ONE_ALLSITES;												// ACK = 1 (NACK) for final Master Ack

	*pFIFOin++ = 0x00;														// 2 bit postamble: 0 -> 1 on SDI while CLK is HI to end IO
	*pFIFOin++ = ONE_ALLSITES;

	++readDataCnt;

	accessType[queuedCnt++] = REGISTER_e;

   #ifdef METER_PROGRAM
	reportSerialAccess( ACCESS_QUEUEW );
   #endif
	return queuedCnt;
}

// Write to address with (same) data (for all sites) in CUSTOMER_WRITE or TEST_WRITE mode
//-------------------------------------------------------------------
int CSerialIO::write( unsigned int reg_address, unsigned long data )
{
	unsigned site;
	unsigned long msPayload[NUM_SITES];

	for( site = 0; site < NUM_SITES; ++site )
		msPayload[site] = data;

	return write(reg_address, msPayload);
}

// Write to address with per-site data, testMode feature not coded yet but is intended for EEPROM reads (more than 32 bits)
//	NOTE: each site of the FIFOin array takes up 2 bits.  0 = 0b00, 1=0b01, Z=0b11
//-------------------------------------------------------------------
int CSerialIO::write( unsigned int reg_address, unsigned long *pPayload )
{
	unsigned site, vecBit;
	short bitPos;
	static BYTE	vector;				
								
	reg_address = reg_address / 4;											//Reg adress is div by 4 for 4 byte read, div by 2 for 2 byte read.
	assert( queuedCnt < maxIOs );											// check for too many queued commands

	*pFIFOin++ = ONE_ALLSITES;												// 2 bit preamble: 1 -> 0 on SDI while CLK is HI to start IO
	*pFIFOin++ = 0x00;

	//Slave Addr & R/W
	*pFIFOin++ = ONE_ALLSITES;												//SAddr[6] = 1 All Sites
	*pFIFOin++ = 0x00;														//SAddr[5] = 0 All Sites
	*pFIFOin++ = ONE_ALLSITES;												//SAddr[4] = 1 All Sites
	*pFIFOin++ = 0x00;														//SAddr[3] = 0 All Sites
	*pFIFOin++ = ONE_ALLSITES;												//SAddr[2] = 1 All Sites
	*pFIFOin++ = 0x00;														//SAddr[1] = 0 All Sites
	*pFIFOin++ = ONE_ALLSITES;												//SAddr[0] = 1 All Sites
	*pFIFOin++ = 0x00;														// R/W = 0 for Write

	*pFIFOin++ = HIZ_ALLSITES;												// ACK = Z for Slave Ack

	//AE & Target Addr(lower 7 bits)
	*pFIFOin++ = ONE_ALLSITES;												// AE = 1 for Addr Extension
	for( bitPos = registerAddressBits/2 - 1; bitPos >= 0; --bitPos )
	{
		vector = 0x00;														// start with next vector's site-bits all at 0
		
		for( site = 0; site < NUM_SITES; ++site )
		{
			vecBit = ((reg_address >> bitPos) & 0x1);						// mask the next least-significant bit from the frame address
			vector |= vecBit << (2*site);									// mask the next least-significant bit into site's bit-position
		}
		*pFIFOin++ = (__int64)vector;										// queue the vector
	}

	*pFIFOin++ = HIZ_ALLSITES;												// ACK = Z for Slave Ack

	//DE & Target Addr(upper 7 bits)
	*pFIFOin++ = ONE_ALLSITES;												// DE = 1 for Data Extension
	for( bitPos = registerAddressBits/2 - 1; bitPos >= 0; --bitPos )
	{
		vector = 0x00;														// start with next vector's site-bits all at 0
		
		for( site = 0; site < NUM_SITES; ++site )
		{
			vecBit = ((reg_address >> (bitPos+7) ) & 0x1);					// mask the next least-significant bit from the frame address
			vector |= vecBit << (2*site);									// mask the next least-significant bit into site's bit-position
		}
		*pFIFOin++ = (__int64)vector;										// queue the vector
	}

	*pFIFOin++ = HIZ_ALLSITES;												// ACK = Z for Slave Ack

	//Write Data - [7:0]
	for( bitPos = 7; bitPos >= 0; --bitPos )
	{
		vector = 0x00;														// start with next vector's site-bits all at 0
		
		for( site = 0; site < NUM_SITES; ++site )
		{
			vecBit = ((pPayload[site] >> bitPos ) & 0x1);					// mask the next least-significant bit from the frame content
			vector |= vecBit << (2*site);									// mask the next least-significant bit into site's bit-position
		}
		*pFIFOin++ = (__int64)vector;										// queue the vector
	}

	*pFIFOin++ = HIZ_ALLSITES;												// ACK = Z for Slave Ack

	//Write Data - [15:8]
	for( bitPos = 7; bitPos >= 0; --bitPos )
	{
		vector = 0x00;														// start with next vector's site-bits all at 0
		
		for( site = 0; site < NUM_SITES; ++site )
		{
			vecBit = ((pPayload[site] >> (bitPos+8) ) & 0x1);				// mask the next least-significant bit from the frame content
			vector |= vecBit << (2*site);									// mask the next least-significant bit into site's bit-position
		}
		*pFIFOin++ = (__int64)vector;										// queue the vector
	}

	*pFIFOin++ = HIZ_ALLSITES;												// ACK = Z for Slave Ack

	//Write Data - [23:16]
	for( bitPos = 7; bitPos >= 0; --bitPos )
	{
		vector = 0x00;														// start with next vector's site-bits all at 0
		
		for( site = 0; site < NUM_SITES; ++site )
		{
			vecBit = ((pPayload[site] >> (bitPos+16) ) & 0x1);				// mask the next least-significant bit from the frame content
			vector |= vecBit << (2*site);									// mask the next least-significant bit into site's bit-position
		}
		*pFIFOin++ = (__int64)vector;										// queue the vector
	}

	*pFIFOin++ = HIZ_ALLSITES;												// ACK = Z for Slave Ack

	//Write Data - [31:24]
	for( bitPos = 7; bitPos >= 0; --bitPos )
	{
		vector = 0x00;														// start with next vector's site-bits all at 0
		
		for( site = 0; site < NUM_SITES; ++site )
		{
			vecBit = ((pPayload[site] >> (bitPos+24) ) & 0x1);				// mask the next least-significant bit from the frame content
			vector |= vecBit << (2*site);									// mask the next least-significant bit into site's bit-position
		}
		*pFIFOin++ = (__int64)vector;										// queue the vector
	}

	*pFIFOin++ = HIZ_ALLSITES;												// ACK = Z for Slave Ack

	*pFIFOin++ = 0x00;														// 2 bit postamble: 0 -> 1 on SDI while CLK is HI to end IO
	*pFIFOin++ = ONE_ALLSITES;

	accessType[queuedCnt++] = TESTMODE_e;

   #ifdef METER_PROGRAM
	reportSerialAccess( ACCESS_QUEUEW );
   #endif
	return queuedCnt;

}

// Read from address
int CSerialIO::read( unsigned int reg_address )
{
	unsigned vecBit;
	short bitPos;
	static BYTE	wrData[] = { 0x00, 0x55 };									// bit-value/index = 00 :: all site's bits = 0; bit-value/index = 01 :: all site's bits = 1; 
																			// bit-value/index = 11 :: all site's bits = Z

	reg_address = reg_address / 4;											//Reg adress is div by 4 for 4 byte read, div by 2 for 2 byte read.

	assert( queuedCnt < maxIOs );											// check for too many queued commands

	*pFIFOin++ = ONE_ALLSITES;												// 2 bit preamble: 1 -> 0 on SDI while CLK is HI to start IO
	*pFIFOin++ = 0x00;

	//Slave Addr & R/W
	*pFIFOin++ = ONE_ALLSITES;												//SAddr[6] = 1 All Sites
	*pFIFOin++ = 0x00;														//SAddr[5] = 0 All Sites
	*pFIFOin++ = ONE_ALLSITES;												//SAddr[4] = 1 All Sites
	*pFIFOin++ = 0x00;														//SAddr[3] = 0 All Sites
	*pFIFOin++ = ONE_ALLSITES;												//SAddr[2] = 1 All Sites
	*pFIFOin++ = 0x00;														//SAddr[1] = 0 All Sites
	*pFIFOin++ = ONE_ALLSITES;												//SAddr[0] = 1 All Sites
	*pFIFOin++ = ONE_ALLSITES;												// R/W = 1 for Read

	*pFIFOin++ = HIZ_ALLSITES;												// ACK = Z for Slave Ack

	//AE & Target Addr(lower 7 bits)
	*pFIFOin++ = ONE_ALLSITES;												// AE = 1 for Addr Extension
	for( bitPos = registerAddressBits/2 - 1; bitPos >= 0; --bitPos )
	{
		vecBit = ((reg_address >> bitPos) & 0x1);							// mask the next least-significant bit
		*pFIFOin++ = (__int64)wrData[vecBit];								// choose the wrData (0's or 1's) based on the bit-value
	}

	*pFIFOin++ = HIZ_ALLSITES;												// ACK = Z for Slave Ack

	//DE & Target Addr(upper 7 bits)
	*pFIFOin++ = ONE_ALLSITES;												// DE = 1 for Data Extension
	for( bitPos = registerAddressBits/2 - 1; bitPos >= 0; --bitPos )
	{
		vecBit = ((reg_address >> (bitPos + 7)) & 0x1);						// mask the next least-significant bit
		*pFIFOin++ = (__int64)wrData[vecBit];								// choose the vector (0's or 1's) based on the bit-value
	}

	*pFIFOin++ = HIZ_ALLSITES;												// ACK = Z for Slave Ack

	//Receive Data [7:0]
	for( bitPos = 7; bitPos >= 0; --bitPos )
		*pFIFOin++ = (__int64)HIZ_ALLSITES;									// Set to Hi-Z so DUT can drive RCV pin of ATE

	*pFIFOin++ = 0x00;														// ACK = 0 for Master Ack

	//Write Data - [15:8]
	for( bitPos = 7; bitPos >= 0; --bitPos )
		*pFIFOin++ = (__int64)HIZ_ALLSITES;									// Set to Hi-Z so DUT can drive RCV pin of ATE

	*pFIFOin++ = 0x00;														// ACK = 0 for Master Ack

	//Write Data - [23:16]
	for( bitPos = 7; bitPos >= 0; --bitPos )
		*pFIFOin++ = (__int64)HIZ_ALLSITES;									// Set to Hi-Z so DUT can drive RCV pin of ATE

	*pFIFOin++ = 0x00;														// ACK = 0 for Master Ack

	//Write Data - [31:24]
	for( bitPos = 7; bitPos >= 0; --bitPos )
		*pFIFOin++ = (__int64)HIZ_ALLSITES;									// Set to Hi-Z so DUT can drive RCV pin of ATE

	*pFIFOin++ = ONE_ALLSITES;												// ACK = 1 (NACK) for final Master Ack

	*pFIFOin++ = 0x00;														// 2 bit postamble: 0 -> 1 on SDI while CLK is HI to end IO
	*pFIFOin++ = ONE_ALLSITES;

	++readDataCnt;

	accessType[queuedCnt++] = REGISTER_e;

   #ifdef METER_PROGRAM
	reportSerialAccess( ACCESS_QUEUEW );
   #endif

	return queuedCnt;
}

// Run the queued-up data using
//-------------------------------------------------------------------
int CSerialIO::run( unsigned long int reg_address, unsigned long *wData,  char* analog_seq )
{
	write( reg_address, wData );
	return run( analog_seq );
}

int CSerialIO::run( unsigned long int reg_address, unsigned long wData, char* analog_seq )
{
	write( reg_address, wData );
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

	strcpy_s( digPat, (vectorSet == NULL)? "QueuedIO_" : vectorSet );
	_itoa_s( queuedCnt, digPat+strlen(digPat), 10, 10 );

	dpinvecblockwrite( "GPBUF", digPat, DPIN_DRVALL, 0, queuedCnt * vecsPerFrame, FIFOin, MS_ALL );
	mcurun( analog_seq, digPat );

	// Any read-data to extract?
	if( readDataCnt || serErrMon )
	{
		const unsigned short readFrameSize = capturesPerFrame;
		//const unsigned short checksumMSB		= 4;
		int site;
		int i, j, bitLen, dataCnt;
		unsigned long wData/*, frameData*/;
		//BYTE checksum, calculatedChecksum, *pChecksum;
		//bool CRCPassed;

		FOR_EACH_SITE( site )
		{
			int captCnt = dpingetcapturedata( "GPBUF", DPIN_CAPTDATA, capturesPerFrame * queuedCnt, captureStack, site );
			assert( !drv.is_online || capturesPerFrame * queuedCnt == captCnt );

			if( serErrMon )
			{
				//Worry about this later 
				//for( i = 0; i < queuedCnt; ++i )		// check every bit#2 (the SE bit) for a non-zero value
				//	if( !(captureStack[capturesPerFrame * i + SEbit] & 0x1) )		// the Serial Error bit is inverted: 1 = no error, 0 = error
				//		reportSEError( site, i );
			}

			if( readDataCnt )
			{
				pFIFOout[site] = &FIFOout[site][0];		// point at the site's FIFO-out queue
				//pFIFO_CRC_Pass[site] = &FIFO_CRC_Pass[site][0];
				//pChecksum = &FIFO_CRC[site][0];
				for( dataCnt = readDataCnt, i = 0; dataCnt > 0 && i < queuedCnt; ++i )
				{										// for each block that was executed...
					//frameData = 0;
					//for( int bit = 0;  bit < readFrameSize; ++bit )	// for CRC check.
					//	frameData = (frameData << 1) | (int)(captureStack[capturesPerFrame * i + bit]) & 0x1;

					switch( accessType[i] )				//  ...while there are read-blocks...
					{
					case REGISTER_e:					//  ...get 16 bits starting after the count
						bitLen = readDataLen;
						pCaptStack = &captureStack[capturesPerFrame * i + RcvData_31_24_loc ];	//Set pointer to location of most significant BYTE

						// formulate the word from the first [31:24] bits captured for the site
						wData = 0x000;					
						for( j = 0; j < 8; ++j )
							wData = (wData << 1) | ( (unsigned int)(*pCaptStack++) & 0x1 );

						pCaptStack = &captureStack[capturesPerFrame * i + RcvData_23_16_loc ];	//Set pointer to location of 2nd most significant BYTE

						// formulate the word from the [23:16] 8 bits captured for the site
						for( j = 0; j < 8; ++j )
							wData = (wData << 1) | ( (unsigned int)(*pCaptStack++) & 0x1 );

						pCaptStack = &captureStack[capturesPerFrame * i + RcvData_15_8_loc ];	//Set pointer to location of 3rd most significant BYTE

						// formulate the word from the [15:8] 8 bits captured for the site
						for( j = 0; j < 8; ++j )
							wData = (wData << 1) | ( (unsigned int)(*pCaptStack++) & 0x1 );

						pCaptStack = &captureStack[capturesPerFrame * i + RcvData_7_0_loc ];	//Set pointer to location of 4th most significant BYTE

						// formulate the word from the [7:0] 8 bits captured for the site
						for( j = 0; j < 8; ++j )
							wData = (wData << 1) | ( (unsigned int)(*pCaptStack++) & 0x1 );

						//checksum = 0x0;
						/*for( j = 0; j < checksumLen; ++j )
							checksum = (checksum << 1) | ( (UWORD)(*pCaptStack++) & 0x1 );*/

						//wData = (wData << (checksumMSB+1)) | ( (unsigned long)(checksum) & 0x1F );	// or the CSerial class, to add thechecksum
						*(pFIFOout[site]++) = wData;	// copy it into the FIFOout for easy/fast retrieval

						//*pChecksum++ = checksum;
						//calculatedChecksum = (BYTE)CRCChecksum( frameData & 0x3FFFFFE0, TRUE );
						//CRCPassed = (calculatedChecksum == checksum);
						//*(pFIFO_CRC_Pass[site]++) = CRCPassed;
						//if( CRCMon && !CRCPassed )
						//	reportCRCError( site, retVal, checksum, calculatedChecksum );

						--dataCnt;
						break;
					}
				}
			}

			pFIFOout[site] = &FIFOout[site][0];	// reset the pointer to FIFOout for the site
			//pFIFO_CRC_Pass[site] = &FIFO_CRC_Pass[site][0];
		}
	}
	// reset the queue
	queueReset();

	return retVal;
}

UWORD CSerialIO::dequeue( unsigned int *pwData )		// get (next) read-data all sites
{
	int site;
	//bool placeHolder;
	FOR_EACH_SITE( site )
	{
		pwData[site] = *(pFIFOout[site]++);
		//placeHolder = *(pFIFO_CRC_Pass[site]++);
	}
	return 0;
}

UWORD CSerialIO::dequeue( unsigned int *pwData, bool *pwParityPassed )	// get (next) read-data all sites with parity status
{
	int site;
	FOR_EACH_SITE( site )
	{
		pwData[site] = *(pFIFOout[site]++);
		//pwParityPassed[site] = *(pFIFO_CRC_Pass[site]++);
	}
	return 0;
}

unsigned int CSerialIO::dequeue( int site )			// get (next) read-data per-site
{
	unsigned int retVal = *(pFIFOout[site]++);
	//bool placeHolder = *(pFIFO_CRC_Pass[site]++);
	return retVal;
}

unsigned int CSerialIO::dequeue(int site, bool *parityPassed)
{
	unsigned int retVal = *(pFIFOout[site]++);
	//*parityPassed = *(pFIFO_CRC_Pass[site]++);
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
		//pFIFO_CRC_Pass[site] = &FIFO_CRC_Pass[site][0];
	}

	return was;
}

void CSerialIO::reportCRCError( int site, unsigned int data, int act, int exp )
{
	if( CRCMon && drv.is_online )
	{
		etsSetTextColor( WARNING_COLOR );
		etsprintf( "Serial IO, parity error detected: T%d.%d: Site #%d: Data: 0x%04X [parity = %u, expected %u)\n", 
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

///////////////////////////////////////////////////////////////////////////////
// SPI
// Constructor
//-------------------------------------------------------------------
//	Initialize the IO queue
//
//-------------------------------------------------------------------
CSerialIO_SPI::CSerialIO_SPI()
{
	// reset the queue
	queueReset();

#if defined( DFLT_CRC_MON ) && DFLT_CRC_MON == TRUE
	CRCMonitor( true );
#else
	CRCMonitor( false );
#endif

#if defined( DFLT_SE_ERR_MON ) && DFLT_SE_ERR_MON == TRUE
	serialErrMonitor( true );
#else
	serialErrMonitor( false );
#endif
}
// Destructor
//-------------------------------------------------------------------
CSerialIO_SPI::~CSerialIO_SPI()
{
}

// Set the parity-checking flag
//-------------------------------------------------------------------
// Return what it was before this call
// Default/initial ON/OFF based upon conditional compile switch DFLT_PARITY_MON & User-awitch SPI_MONITORS
bool CSerialIO_SPI::CRCMonitor( bool mode )
{
	bool was = CRCMon; 
	CRCMon = mode;
	return was;
}
// Set the SE-bit checking flag
//-------------------------------------------------------------------
// Return what it was before this call
// Default/initial ON/OFF based upon conditional compile switch DFLT_SE_ERR_MON & User-awitch SPI_MONITORS
bool CSerialIO_SPI::serialErrMonitor( bool mode )
{
	bool was = serErrMon; 
	serErrMon = mode;
	return was;
}
// Deferred write to address using <frame> and test-mode
//-------------------------------------------------------------------
//	Write a frame of all-sites data in CUSTOMER_WRITE or TEST_WRITE mode to the queue
//
int CSerialIO_SPI::write( SPIFrame frame, bool Special )
{

	const unsigned short maxBits = 32;										// frame size.
	const unsigned short checksumSize = 5;									// number of bits in checksum

	const unsigned short	nodeAddressSize		= 2;						// number of bits in node address
	const unsigned short	commandSize			= 2;						// number of bits in CMD field
	const unsigned short	registerAddressSize = 7;						// number of bits in register address
	const unsigned short	dataSize			= 16;						// number of data bits

	unsigned long frameDatawithCRC;

	unsigned vecBit;
	short bitPos;
	unsigned long frameData;
	static BYTE	vector[] = { 0x00, 0xFF };									// bit-value/index = 0 :: all site's bits = 0; bit-value/index = 1 :: all site's bits = 1

	unsigned long first_16_bits = frame.w & 0x0000FFFF;
	unsigned long second_16_bits = (frame.w & 0xFFFF0000) >> 16;

	if(Special == false)
	{
		assert( queuedCnt < maxIOs );											// check for too many queued commands

		*pFIFOin++ = 0x0;														// 2 bit preamble for STRn and SCK to start IO
		*pFIFOin++ = 0x0;

		frame.fields._CMD = 0x0;												// set the packet for "writing" (prior to scanning for #of 1's)
		for( frameData = 0, bitPos = maxBits - 1; bitPos >= checksumSize; --bitPos )
		{
			vecBit = ((frame.w >> bitPos) & 0x1);								// mask the next least-significant bit
			frameData = (frameData << 1) | vecBit;
			*pFIFOin++ = (__int64)vector[vecBit];								// choose the vector (0's or 1's) based on the bit-value
		}

		frameData = frameData << checksumSize;									// pad 5 LSBs with 0 (CRC checksum location).
		frame.fields._CRCChecksum = Special ? ~CRCChecksum(frameData, TRUE) : CRCChecksum(frameData, TRUE);	// checksum for CUSTOMER; inverted checksum for TESTMODE

		for ( bitPos = checksumSize - 1; bitPos >= 0; --bitPos )
		{
			vecBit = (frame.fields._CRCChecksum >> bitPos) & 0x1;
			*pFIFOin++ = (__int64)vector[vecBit];
		}

		*pFIFOin++ = 0x0;														// 2 bit postamble for STRn and SCK to end IO
		*pFIFOin++ = 0x0;

		accessType[queuedCnt++] = (Special == USER_WRITE)? USER_e:TESTMODE_e;
	}
	if(Special == true)
	{
		for(int i=0; i<4; i++)
		{
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//first write, need to send it to indicate this is a special write
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
			if(i == 0)
			{
				assert( queuedCnt < maxIOs );												// check for too many queued commands

				*pFIFOin++ = 0x0;															// 2 bit preamble for STRn and SCK to start IO
				*pFIFOin++ = 0x0;

				frame.fields._nodeAddress = 0x2;											// set Node Address to 2 as required by the device
				for ( frameData = 0, bitPos = nodeAddressSize - 1; bitPos >=0; --bitPos )	//Put the node address in the frame
				{
					vecBit = ((frame.fields._nodeAddress) >> bitPos) & 0x1;
					frameData = (frameData << 1) | vecBit;
					*pFIFOin++ = (__int64)vector[vecBit];									// choose the vector (0's or 1's) based on the bit-value
				}
				
				frame.fields._CMD = 0x2;													// set CMD to be a 2 to indicate a special write to select the correct page
				for( bitPos = commandSize - 1; bitPos >= 0; --bitPos )
				{
					vecBit = ((frame.fields._CMD >> bitPos) & 0x1);							// mask the next least-significant bit
					frameData = (frameData << 1) | vecBit;
					*pFIFOin++ = (__int64)vector[vecBit];									// choose the vector (0's or 1's) based on the bit-value
				}

				unsigned long Special_Write_Address = 0x40;									//Need to write to this address

				for( bitPos = registerAddressSize - 1; bitPos >= 0; --bitPos )
				{
					vecBit = ((Special_Write_Address >> bitPos) & 0x1);						// mask the next least-significant bit
					frameData = (frameData << 1) | vecBit;
					*pFIFOin++ = (__int64)vector[vecBit];									// choose the vector (0's or 1's) based on the bit-value
				}

				double Absolute = frame.fields._address/4;									//This is the real address value that also includes the offset (+ 0x1380)
				double page = floor(Absolute/64);												//Need to get the page by taking the floor of the Absolute over 64
				unsigned long lowerAddr = int(Absolute)%64;									//Get the modulus of the address

				unsigned long zpadpage = int(page) << 8;

				for( bitPos = dataSize - 1; bitPos >= 0; --bitPos )
				{
					vecBit = ((zpadpage >> bitPos) & 0x1);									// This is where the calculated page is written. This must be done twice
					frameData = (frameData << 1) | vecBit;
					*pFIFOin++ = (__int64)vector[vecBit];									// choose the vector (0's or 1's) based on the bit-value
				}

				frameData = frameData << 5;													// pad 5 LSBs with 0. (CRC checksum location).
				frame.fields._CRCChecksum = CRCChecksum(frameData, TRUE);
				for ( bitPos = checksumSize - 1; bitPos >= 0; --bitPos )
				{
					vecBit = (frame.fields._CRCChecksum >> bitPos) & 0x1;
					*pFIFOin++ = (__int64)vector[vecBit];
				}
				frameDatawithCRC = frameData + frame.fields._CRCChecksum;					//full frame data

				*pFIFOin++ = 0x0;															// 2 bit postamble for STRn and SCK to end IO
				*pFIFOin++ = 0x0;

				accessType[queuedCnt++] = REGISTER_e;
				++readDataCnt;
			}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//first write, need to sent a second time becuase the device doesn't always respond the first time
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
			if(i == 1)
			{
				assert( queuedCnt < maxIOs );												// check for too many queued commands

				*pFIFOin++ = 0x0;															// 2 bit preamble for STRn and SCK to start IO
				*pFIFOin++ = 0x0;

				frame.fields._nodeAddress = 0x2;											// set Node Address to 2 as required by the device
				for ( frameData = 0, bitPos = nodeAddressSize - 1; bitPos >=0; --bitPos )	//Put the node address in the frame
				{
					vecBit = ((frame.fields._nodeAddress) >> bitPos) & 0x1;
					frameData = (frameData << 1) | vecBit;
					*pFIFOin++ = (__int64)vector[vecBit];									// choose the vector (0's or 1's) based on the bit-value
				}
				
				frame.fields._CMD = 0x2;													// set CMD to be a 2 to indicate a special write to select the correct page
				for( bitPos = commandSize - 1; bitPos >= 0; --bitPos )
				{
					vecBit = ((frame.fields._CMD >> bitPos) & 0x1);							// mask the next least-significant bit
					frameData = (frameData << 1) | vecBit;
					*pFIFOin++ = (__int64)vector[vecBit];									// choose the vector (0's or 1's) based on the bit-value
				}

				unsigned long Special_Write_Address = 0x40;									//Need to write to this address

				for( bitPos = registerAddressSize - 1; bitPos >= 0; --bitPos )
				{
					vecBit = ((Special_Write_Address >> bitPos) & 0x1);						// mask the next least-significant bit
					frameData = (frameData << 1) | vecBit;
					*pFIFOin++ = (__int64)vector[vecBit];									// choose the vector (0's or 1's) based on the bit-value
				}

				double Absolute = frame.fields._address/4;									//This is the real address value that also includes the offset (+ 0x1380)
				double page = floor(Absolute/64);												//Need to get the page by taking the floor of the Absolute over 64
				unsigned long lowerAddr = int(Absolute)%64;									//Get the modulus of the address

				unsigned long zpadpage = int(page) << 8;

				for( bitPos = dataSize - 1; bitPos >= 0; --bitPos )
				{
					vecBit = ((zpadpage >> bitPos) & 0x1);									// This is where the calculated page is written. This must be done twice
					frameData = (frameData << 1) | vecBit;
					*pFIFOin++ = (__int64)vector[vecBit];									// choose the vector (0's or 1's) based on the bit-value
				}

				frameData = frameData << 5;													// pad 5 LSBs with 0. (CRC checksum location).
				frame.fields._CRCChecksum = CRCChecksum(frameData, TRUE);
				for ( bitPos = checksumSize - 1; bitPos >= 0; --bitPos )
				{
					vecBit = (frame.fields._CRCChecksum >> bitPos) & 0x1;
					*pFIFOin++ = (__int64)vector[vecBit];
				}
				frameDatawithCRC = frameData + frame.fields._CRCChecksum;					//full frame data

				*pFIFOin++ = 0x0;															// 2 bit postamble for STRn and SCK to end IO
				*pFIFOin++ = 0x0;

				accessType[queuedCnt++] = REGISTER_e;
				++readDataCnt;
			}

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//second write, Select the page and send the first 16 bits
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
			if(i == 2)
			{
				assert( queuedCnt < maxIOs );												// check for too many queued commands

				*pFIFOin++ = 0x0;															// 2 bit preamble for STRn and SCK to start IO
				*pFIFOin++ = 0x0;

				frame.fields._nodeAddress = 0x2;											// set Node Address to 2 as required by the device
				for ( frameData = 0, bitPos = nodeAddressSize - 1; bitPos >=0; --bitPos )	//Put the node address in the frame
				{
					vecBit = ((frame.fields._nodeAddress) >> bitPos) & 0x1;
					frameData = (frameData << 1) | vecBit;
					*pFIFOin++ = (__int64)vector[vecBit];									// choose the vector (0's or 1's) based on the bit-value
				}
				
				frame.fields._CMD = 0x0;													// set CMD to be a 0 to indicate a normal write is being selected
				for( bitPos = commandSize - 1; bitPos >= 0; --bitPos )
				{
					vecBit = ((frame.fields._CMD >> bitPos) & 0x1);							// mask the next least-significant bit
					frameData = (frameData << 1) | vecBit;
					*pFIFOin++ = (__int64)vector[vecBit];									// choose the vector (0's or 1's) based on the bit-value
				}

				double Absolute = frame.fields._address/4;									//This is the real address value that also includes the offset (+ 0x1380)
				double page = floor(Absolute/64);											//Need to get the page by taking the floor of the Absolute over 64
				unsigned long lowerAddr = int(Absolute)%64;									//Get the modulus of the address
				unsigned long lowerAddrShift = lowerAddr << 1;

				for( bitPos = registerAddressSize - 1; bitPos >= 0; --bitPos )
				{
					vecBit = ((lowerAddrShift >> bitPos) & 0x1);							// This is fir the first half of the register
					frameData = (frameData << 1) | vecBit;
					*pFIFOin++ = (__int64)vector[vecBit];									// choose the vector (0's or 1's) based on the bit-value
				}

				for( bitPos = dataSize - 1; bitPos >= 0; --bitPos )
				{
					vecBit = ((first_16_bits >> bitPos) & 0x1);								// This is the first half of the data is written
					frameData = (frameData << 1) | vecBit;
					*pFIFOin++ = (__int64)vector[vecBit];									// choose the vector (0's or 1's) based on the bit-value
				}

				frameData = frameData << 5;													// pad 5 LSBs with 0. (CRC checksum location).
				frame.fields._CRCChecksum = CRCChecksum(frameData, TRUE);
				for ( bitPos = checksumSize - 1; bitPos >= 0; --bitPos )
				{
					vecBit = (frame.fields._CRCChecksum >> bitPos) & 0x1;
					*pFIFOin++ = (__int64)vector[vecBit];
				}
				frameDatawithCRC = frameData + frame.fields._CRCChecksum;					//full frame data

				*pFIFOin++ = 0x0;															// 2 bit postamble for STRn and SCK to end IO
				*pFIFOin++ = 0x0;

				accessType[queuedCnt++] = REGISTER_e;
				++readDataCnt;
			}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//third write, Select the other half of the page and perform the writes
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
			if(i == 3)
			{
				assert( queuedCnt < maxIOs );												// check for too many queued commands

				*pFIFOin++ = 0x0;															// 2 bit preamble for STRn and SCK to start IO
				*pFIFOin++ = 0x0;

				frame.fields._nodeAddress = 0x2;											// set Node Address to 2 as required by the device
				for ( frameData = 0, bitPos = nodeAddressSize - 1; bitPos >=0; --bitPos )	//Put the node address in the frame
				{
					vecBit = ((frame.fields._nodeAddress) >> bitPos) & 0x1;
					frameData = (frameData << 1) | vecBit;
					*pFIFOin++ = (__int64)vector[vecBit];									// choose the vector (0's or 1's) based on the bit-value
				}
				
				frame.fields._CMD = 0x0;													// set CMD to be a 0 to indicate a normal write is being selected
				for( bitPos = commandSize - 1; bitPos >= 0; --bitPos )
				{
					vecBit = ((frame.fields._CMD >> bitPos) & 0x1);							// mask the next least-significant bit
					frameData = (frameData << 1) | vecBit;
					*pFIFOin++ = (__int64)vector[vecBit];									// choose the vector (0's or 1's) based on the bit-value
				}

				double Absolute = frame.fields._address/4;									//This is the real address value that also includes the offset (+ 0x1380)
				double page = floor(Absolute/64);											//Need to get the page by taking the floor of the Absolute over 64
				unsigned long lowerAddr = int(Absolute)%64;									//Get the modulus of the address
				unsigned long lowerAddrShift = lowerAddr << 1;
				lowerAddrShift = lowerAddrShift + 1;										//Read the lower 16 bits (bit 0 determines if it's reading the lower 16 or upper 16)

				for( bitPos = registerAddressSize - 1; bitPos >= 0; --bitPos )
				{
					vecBit = ((lowerAddrShift >> bitPos) & 0x1);							// The second half of the register
					frameData = (frameData << 1) | vecBit;
					*pFIFOin++ = (__int64)vector[vecBit];									// choose the vector (0's or 1's) based on the bit-value
				}

				for( bitPos = dataSize - 1; bitPos >= 0; --bitPos )
				{
					vecBit = ((second_16_bits >> bitPos) & 0x1);							// This is where the second half of the data is written
					frameData = (frameData << 1) | vecBit;
					*pFIFOin++ = (__int64)vector[vecBit];									// choose the vector (0's or 1's) based on the bit-value
				}

				frameData = frameData << 5;													// pad 5 LSBs with 0. (CRC checksum location).
				frame.fields._CRCChecksum = CRCChecksum(frameData, TRUE);
				for ( bitPos = checksumSize - 1; bitPos >= 0; --bitPos )
				{
					vecBit = (frame.fields._CRCChecksum >> bitPos) & 0x1;
					*pFIFOin++ = (__int64)vector[vecBit];
				}
				frameDatawithCRC = frameData + frame.fields._CRCChecksum;					//full frame data

				*pFIFOin++ = 0x0;															// 2 bit postamble for STRn and SCK to end IO
				*pFIFOin++ = 0x0;

				accessType[queuedCnt++] = REGISTER_e;
				++readDataCnt;
			}
		}
	}

   #ifdef METER_PROGRAM
	reportSerialAccess( ACCESS_QUEUEW );
   #endif
	return queuedCnt;
}

// Deferred write to address using array of <frame>s and test-mode
//-------------------------------------------------------------------
//	Write variaous frames of sites (uniques) data in CUSTOMER_WRITE or TEST_WRITE mode to the queue
//
int CSerialIO_SPI::write( SPIFrame *frame, bool Special )
{
	const unsigned short maxBits = 32;										// frame size.
	const unsigned short checksumSize = 5;									// number of bits in checksum

	unsigned site, bit;
	short bitPos;
	unsigned long frameData[NUM_SITES];
	BYTE vector;

	assert( queuedCnt < maxIOs );											// check for too many queued commands

	*pFIFOin++ = 0x0;														// 2 bit preamble for STRn and SCK to start IO
	*pFIFOin++ = 0x0;

	for( site = 0; site < NUM_SITES; ++site )
	{
		frameData[site] = 0;													// zero the per-site count of 1's (for parity)
		frame[site].fields._CMD = 0x0;										// set the packets for "writing" (prior to scanning for #of 1's)
	}

	for( bitPos = maxBits - 1; bitPos >= checksumSize; --bitPos )
	{
		vector = 0x00;														// start with next vector's site-bits all at 0
		for( site = 0; site < NUM_SITES; ++site )
		{
			bit = (frame[site].w >> bitPos) & 0x1;
			vector |= bit << site;											// mask the next least-significant bit into site's bit-position
			frameData[site] = (frameData[site] << 1) | bit;
		}
		*pFIFOin++ = (__int64)vector;										// queue the vector
	}

	for ( site = 0; site < NUM_SITES; ++site )
	{
		frameData[site] = frameData[site] << checksumSize;						// pad 5 LSBs with 0. (CRC checksum location).
		frame[site].fields._CRCChecksum = Special ? ~CRCChecksum(frameData[site], TRUE) : CRCChecksum(frameData[site], TRUE);	// checksum for CUSTOMER; inverted checksum for TESTMODE
	}

	for ( bitPos = checksumSize - 1; bitPos >= 0; --bitPos )
	{
		vector = 0x00;														// start with next vector's site-bits all at 0
		for( site = 0; site < NUM_SITES; ++site )
		{
			bit = (frame[site].fields._CRCChecksum >> bitPos) & 0x1;
			vector |= bit << site;
		}	
		*pFIFOin++ = (__int64)vector;	
	}

	*pFIFOin++ = 0x0;														// 2 bit postamble for STRn and SCK to end IO
	*pFIFOin++ = 0x0;

	accessType[queuedCnt++] = (Special == USER_WRITE)? USER_e:TESTMODE_e;

   #ifdef METER_PROGRAM
	reportSerialAccess( ACCESS_QUEUEW );
   #endif
	return queuedCnt;
}

// Deferred read from address (posted to queue) -- for CUSTOMER (default)
// Immediate read of <tmMap> shadow register    -- for TESTMODE
//-------------------------------------------------------------------
int CSerialIO_SPI::read( SPIFrame frame, bool Special )
{
	const unsigned short	nodeAddressSize		= 2;						// number of bits in node address
	const unsigned short	registerAddressSize = 7;						// number of bits in register address
	const unsigned short	dataSize			= 16;						// number of data bits
	const unsigned short	checksumSize		= 5;						// number of bits in CRC checksum
	const unsigned short	commandSize			= 2;						// number of bits in CMD field
	unsigned vecBit;
	unsigned long frameData;
	unsigned long frameDatawithCRC;
	static BYTE	vector[] = { 0x00, 0xFF };									// bit-value/index = 0 :: all site's bits = 0; bit-value/index = 1 :: all site's bits = 1
	int bitPos;

	if(Special == false)
	{
		assert( queuedCnt < maxIOs );												// check for too many queued commands

		*pFIFOin++ = 0x0;															// 2 bit preamble for STRn and SCK to start IO
		*pFIFOin++ = 0x0;

		frame.fields._nodeAddress = 0x10;											// set Node Address to 2 as required by the device
		for ( frameData = 0, bitPos = nodeAddressSize - 1; bitPos >=0; --bitPos )	//Put the node address in the frame
		{
			vecBit = ((frame.fields._nodeAddress) >> bitPos) & 0x1;
			frameData = (frameData << 1) | vecBit;
			*pFIFOin++ = (__int64)vector[vecBit];									// choose the vector (0's or 1's) based on the bit-value
		}
		
		frame.fields._CMD = 0x1;													// set CMD to be a 1 to indicate a normal read (Only can be done on registers 0 - 63
		for( bitPos = commandSize - 1; bitPos >= 0; --bitPos )
		{
			vecBit = ((frame.fields._CMD >> bitPos) & 0x1);							// mask the next least-significant bit
			frameData = (frameData << 1) | vecBit;
			*pFIFOin++ = (__int64)vector[vecBit];									// choose the vector (0's or 1's) based on the bit-value
		}

		for( bitPos = registerAddressSize - 1; bitPos >= 0; --bitPos )
		{
			vecBit = ((frame.fields._address >> bitPos) & 0x1);						// mask the next least-significant bit
			frameData = (frameData << 1) | vecBit;
			*pFIFOin++ = (__int64)vector[vecBit];									// choose the vector (0's or 1's) based on the bit-value
		}


		for( bitPos = dataSize - 1; bitPos >= 0; --bitPos )
		{
			vecBit = 0x0;															// data field is all 0's for a read
			frameData = (frameData << 1) | vecBit;
			*pFIFOin++ = (__int64)vector[vecBit];									// choose the vector (0's or 1's) based on the bit-value
		}

		frameData = frameData << 5;													// pad 5 LSBs with 0. (CRC checksum location).
		frame.fields._CRCChecksum = CRCChecksum(frameData, TRUE);
		for ( bitPos = checksumSize - 1; bitPos >= 0; --bitPos )
		{
			vecBit = (frame.fields._CRCChecksum >> bitPos) & 0x1;
			*pFIFOin++ = (__int64)vector[vecBit];
		}

		*pFIFOin++ = 0x0;															// 2 bit postamble for STRn and SCK to end IO
		*pFIFOin++ = 0x0;

		accessType[queuedCnt++] = REGISTER_e;
		++readDataCnt;

	   #ifdef METER_PROGRAM
		reportSerialAccess( ACCESS_QUEUER );
	   #endif
	}
	else
	{
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//first write, need to send it twice because the device doesn't always respond the first time
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

		for(int i=0; i<5; i++)
		{
			if(i == 0)
			{
				assert( queuedCnt < maxIOs );												// check for too many queued commands

				*pFIFOin++ = 0x0;															// 2 bit preamble for STRn and SCK to start IO
				*pFIFOin++ = 0x0;

				frame.fields._nodeAddress = 0x2;											// set Node Address to 2 as required by the device
				for ( frameData = 0, bitPos = nodeAddressSize - 1; bitPos >=0; --bitPos )	//Put the node address in the frame
				{
					vecBit = ((frame.fields._nodeAddress) >> bitPos) & 0x1;
					frameData = (frameData << 1) | vecBit;
					*pFIFOin++ = (__int64)vector[vecBit];									// choose the vector (0's or 1's) based on the bit-value
				}
				
				frame.fields._CMD = 0x2;													// set CMD to be a 2 to indicate a special write to select the correct page
				for( bitPos = commandSize - 1; bitPos >= 0; --bitPos )
				{
					vecBit = ((frame.fields._CMD >> bitPos) & 0x1);							// mask the next least-significant bit
					frameData = (frameData << 1) | vecBit;
					*pFIFOin++ = (__int64)vector[vecBit];									// choose the vector (0's or 1's) based on the bit-value
				}

				unsigned long Special_Write_Address = 0x40;									//Need to write to this address

				for( bitPos = registerAddressSize - 1; bitPos >= 0; --bitPos )
				{
					vecBit = ((Special_Write_Address >> bitPos) & 0x1);						// mask the next least-significant bit
					frameData = (frameData << 1) | vecBit;
					*pFIFOin++ = (__int64)vector[vecBit];									// choose the vector (0's or 1's) based on the bit-value
				}

				double Absolute = frame.fields._address/4;									//This is the real address value that also includes the offset (+ 0x1380)
				double page = floor(Absolute/64);												//Need to get the page by taking the floor of the Absolute over 64
				unsigned long lowerAddr = int(Absolute)%64;									//Get the modulus of the address

				unsigned long zpadpage = int(page) << 8;

				for( bitPos = dataSize - 1; bitPos >= 0; --bitPos )
				{
					vecBit = ((zpadpage >> bitPos) & 0x1);									// This is where the calculated page is written. This must be done twice
					frameData = (frameData << 1) | vecBit;
					*pFIFOin++ = (__int64)vector[vecBit];									// choose the vector (0's or 1's) based on the bit-value
				}

				frameData = frameData << 5;													// pad 5 LSBs with 0. (CRC checksum location).
				frame.fields._CRCChecksum = CRCChecksum(frameData, TRUE);
				for ( bitPos = checksumSize - 1; bitPos >= 0; --bitPos )
				{
					vecBit = (frame.fields._CRCChecksum >> bitPos) & 0x1;
					*pFIFOin++ = (__int64)vector[vecBit];
				}
				frameDatawithCRC = frameData + frame.fields._CRCChecksum;					//full frame data

				*pFIFOin++ = 0x0;															// 2 bit postamble for STRn and SCK to end IO
				*pFIFOin++ = 0x0;

				accessType[queuedCnt++] = REGISTER_e;
				++readDataCnt;

			   #ifdef METER_PROGRAM
				reportSerialAccess( ACCESS_QUEUER );
			   #endif
			}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//Second write, need to send it twice because the device doesn't always respond the first time
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
			if(i == 1)
			{
				assert( queuedCnt < maxIOs );												// check for too many queued commands

				*pFIFOin++ = 0x0;															// 2 bit preamble for STRn and SCK to start IO
				*pFIFOin++ = 0x0;

				frame.fields._nodeAddress = 0x2;											// set Node Address to 2 as required by the device
				for ( frameData = 0, bitPos = nodeAddressSize - 1; bitPos >=0; --bitPos )	//Put the node address in the frame
				{
					vecBit = ((frame.fields._nodeAddress) >> bitPos) & 0x1;
					frameData = (frameData << 1) | vecBit;
					*pFIFOin++ = (__int64)vector[vecBit];									// choose the vector (0's or 1's) based on the bit-value
				}
				
				frame.fields._CMD = 0x2;													// set CMD to be a 2 to indicate a special write to select the correct page
				for( bitPos = commandSize - 1; bitPos >= 0; --bitPos )
				{
					vecBit = ((frame.fields._CMD >> bitPos) & 0x1);							// mask the next least-significant bit
					frameData = (frameData << 1) | vecBit;
					*pFIFOin++ = (__int64)vector[vecBit];									// choose the vector (0's or 1's) based on the bit-value
				}

				unsigned long Special_Write_Address = 0x40;									//Need to write to this address

				for( bitPos = registerAddressSize - 1; bitPos >= 0; --bitPos )
				{
					vecBit = ((Special_Write_Address >> bitPos) & 0x1);						// mask the next least-significant bit
					frameData = (frameData << 1) | vecBit;
					*pFIFOin++ = (__int64)vector[vecBit];									// choose the vector (0's or 1's) based on the bit-value
				}

				double Absolute = frame.fields._address/4;									//This is the real address value that also includes the offset (+ 0x1380)
				double page = floor(Absolute/64);												//Need to get the page by taking the floor of the Absolute over 64
				unsigned long lowerAddr = int(Absolute)%64;									//Get the modulus of the address

				unsigned long zpadpage = int(page) << 8;

				for( bitPos = dataSize - 1; bitPos >= 0; --bitPos )
				{
					vecBit = ((zpadpage >> bitPos) & 0x1);									// This is where the calculated page is written. This must be done twice
					frameData = (frameData << 1) | vecBit;
					*pFIFOin++ = (__int64)vector[vecBit];									// choose the vector (0's or 1's) based on the bit-value
				}

				frameData = frameData << 5;													// pad 5 LSBs with 0. (CRC checksum location).
				frame.fields._CRCChecksum = CRCChecksum(frameData, TRUE);
				for ( bitPos = checksumSize - 1; bitPos >= 0; --bitPos )
				{
					vecBit = (frame.fields._CRCChecksum >> bitPos) & 0x1;
					*pFIFOin++ = (__int64)vector[vecBit];
				}
				frameDatawithCRC = frameData + frame.fields._CRCChecksum;					//full frame data

				*pFIFOin++ = 0x0;															// 2 bit postamble for STRn and SCK to end IO
				*pFIFOin++ = 0x0;

				accessType[queuedCnt++] = REGISTER_e;
				++readDataCnt;

			   #ifdef METER_PROGRAM
				reportSerialAccess( ACCESS_QUEUER );
			   #endif
			}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//First Read, Select the MSB
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
			if(i == 2)
			{
				assert( queuedCnt < maxIOs );												// check for too many queued commands

				*pFIFOin++ = 0x0;															// 2 bit preamble for STRn and SCK to start IO
				*pFIFOin++ = 0x0;

				frame.fields._nodeAddress = 0x2;											// set Node Address to 2 as required by the device
				for ( frameData = 0, bitPos = nodeAddressSize - 1; bitPos >=0; --bitPos )	//Put the node address in the frame
				{
					vecBit = ((frame.fields._nodeAddress) >> bitPos) & 0x1;
					frameData = (frameData << 1) | vecBit;
					*pFIFOin++ = (__int64)vector[vecBit];									// choose the vector (0's or 1's) based on the bit-value
				}
				
				frame.fields._CMD = 0x1;													// set CMD to be a 1 to perform a read in the selected page
				for( bitPos = commandSize - 1; bitPos >= 0; --bitPos )
				{
					vecBit = ((frame.fields._CMD >> bitPos) & 0x1);							// mask the next least-significant bit
					frameData = (frameData << 1) | vecBit;
					*pFIFOin++ = (__int64)vector[vecBit];									// choose the vector (0's or 1's) based on the bit-value
				}

				double Absolute = frame.fields._address/4;									//This is the real address value that also includes the offset (+ 0x1380)
				double page = floor(Absolute/64);											//Need to get the page by taking the floor of the Absolute over 64
				unsigned long lowerAddr = int(Absolute)%64;									//Get the modulus of the address
				unsigned long lowerAddrShift = lowerAddr << 1;

				for( bitPos = registerAddressSize - 1; bitPos >= 0; --bitPos )
				{
					vecBit = ((lowerAddrShift >> bitPos) & 0x1);							// mask the next least-significant bit
					frameData = (frameData << 1) | vecBit;
					*pFIFOin++ = (__int64)vector[vecBit];									// choose the vector (0's or 1's) based on the bit-value
				}

				unsigned long data = 0x0;

				for( bitPos = dataSize - 1; bitPos >= 0; --bitPos )
				{
					vecBit = ((data >> bitPos) & 0x1);										// This is where the calculated page is written. This must be done twice
					frameData = (frameData << 1) | vecBit;
					*pFIFOin++ = (__int64)vector[vecBit];									// choose the vector (0's or 1's) based on the bit-value
				}

				frameData = frameData << 5;													// pad 5 LSBs with 0. (CRC checksum location).
				frame.fields._CRCChecksum = CRCChecksum(frameData, TRUE);
				for ( bitPos = checksumSize - 1; bitPos >= 0; --bitPos )
				{
					vecBit = (frame.fields._CRCChecksum >> bitPos) & 0x1;
					*pFIFOin++ = (__int64)vector[vecBit];
				}
				frameDatawithCRC = frameData + frame.fields._CRCChecksum;					//full frame data

				*pFIFOin++ = 0x0;															// 2 bit postamble for STRn and SCK to end IO
				*pFIFOin++ = 0x0;

				accessType[queuedCnt++] = REGISTER_e;
				++readDataCnt;

			   #ifdef METER_PROGRAM
				reportSerialAccess( ACCESS_QUEUER );
			   #endif
			}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//Second Read, will get back the data from the first 16 bits in the write above during this read
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
			if(i == 3)
			{
				assert( queuedCnt < maxIOs );												// check for too many queued commands

				*pFIFOin++ = 0x0;															// 2 bit preamble for STRn and SCK to start IO
				*pFIFOin++ = 0x0;

				frame.fields._nodeAddress = 0x2;											// set Node Address to 2 as required by the device
				for ( frameData = 0, bitPos = nodeAddressSize - 1; bitPos >=0; --bitPos )	//Put the node address in the frame
				{
					vecBit = ((frame.fields._nodeAddress) >> bitPos) & 0x1;
					frameData = (frameData << 1) | vecBit;
					*pFIFOin++ = (__int64)vector[vecBit];									// choose the vector (0's or 1's) based on the bit-value
				}
				
				frame.fields._CMD = 0x1;													// set CMD to be a 1 to perform a read in the selected page
				for( bitPos = commandSize - 1; bitPos >= 0; --bitPos )
				{
					vecBit = ((frame.fields._CMD >> bitPos) & 0x1);							// mask the next least-significant bit
					frameData = (frameData << 1) | vecBit;
					*pFIFOin++ = (__int64)vector[vecBit];									// choose the vector (0's or 1's) based on the bit-value
				}

				double Absolute = frame.fields._address/4;									//This is the real address value that also includes the offset (+ 0x1380)
				double page = floor(Absolute/64);											//Need to get the page by taking the floor of the Absolute over 64
				unsigned long lowerAddr = int(Absolute)%64;									//Get the modulus of the address
				unsigned long lowerAddrShift = lowerAddr << 1;								//Read the upper 16 bits	
				lowerAddrShift = lowerAddrShift + 1;										//Read the lower 16 bits (bit 0 determines if it's reading the lower 16 or upper 16)

				for( bitPos = registerAddressSize - 1; bitPos >= 0; --bitPos )
				{
					vecBit = ((lowerAddrShift >> bitPos) & 0x1);							// mask the next least-significant bit
					frameData = (frameData << 1) | vecBit;
					*pFIFOin++ = (__int64)vector[vecBit];									// choose the vector (0's or 1's) based on the bit-value
				}

				unsigned long data = 0x0;

				for( bitPos = dataSize - 1; bitPos >= 0; --bitPos )
				{
					vecBit = ((data >> bitPos) & 0x1);									// This is where the calculated page is written. This must be done twice
					frameData = (frameData << 1) | vecBit;
					*pFIFOin++ = (__int64)vector[vecBit];									// choose the vector (0's or 1's) based on the bit-value
				}

				frameData = frameData << 5;													// pad 5 LSBs with 0. (CRC checksum location).
				frame.fields._CRCChecksum = CRCChecksum(frameData, TRUE);
				for ( bitPos = checksumSize - 1; bitPos >= 0; --bitPos )
				{
					vecBit = (frame.fields._CRCChecksum >> bitPos) & 0x1;
					*pFIFOin++ = (__int64)vector[vecBit];
				}
				frameDatawithCRC = frameData + frame.fields._CRCChecksum;					//full frame data

				*pFIFOin++ = 0x0;															// 2 bit postamble for STRn and SCK to end IO
				*pFIFOin++ = 0x0;

				accessType[queuedCnt++] = REGISTER_e;
				++readDataCnt;

			   #ifdef METER_PROGRAM
				reportSerialAccess( ACCESS_QUEUER );
			   #endif
			}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//Third Read, This is only used to get the data from the read above, beyond that it can be filled with dummy data, so I'm just repeating the data above.
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
			if(i == 4)
			{
				assert( queuedCnt < maxIOs );												// check for too many queued commands

				*pFIFOin++ = 0x0;															// 2 bit preamble for STRn and SCK to start IO
				*pFIFOin++ = 0x0;

				frame.fields._nodeAddress = 0x2;											// set Node Address to 2 as required by the device
				for ( frameData = 0, bitPos = nodeAddressSize - 1; bitPos >=0; --bitPos )	//Put the node address in the frame
				{
					vecBit = ((frame.fields._nodeAddress) >> bitPos) & 0x1;
					frameData = (frameData << 1) | vecBit;
					*pFIFOin++ = (__int64)vector[vecBit];									// choose the vector (0's or 1's) based on the bit-value
				}
				
				frame.fields._CMD = 0x1;													// set CMD to be a 1 to perform a read in the selected page
				for( bitPos = commandSize - 1; bitPos >= 0; --bitPos )
				{
					vecBit = ((frame.fields._CMD >> bitPos) & 0x1);							// mask the next least-significant bit
					frameData = (frameData << 1) | vecBit;
					*pFIFOin++ = (__int64)vector[vecBit];									// choose the vector (0's or 1's) based on the bit-value
				}

				double Absolute = frame.fields._address/4;									//This is the real address value that also includes the offset (+ 0x1380)
				double page = floor(Absolute/64);											//Need to get the page by taking the floor of the Absolute over 64
				unsigned long lowerAddr = int(Absolute)%64;									//Get the modulus of the address
				unsigned long lowerAddrShift = lowerAddr << 1;								//Read the upper 16 bits	
				lowerAddrShift = lowerAddrShift + 1;										//Read the lower 16 bits (bit 0 determines if it's reading the lower 16 or upper 16)

				for( bitPos = registerAddressSize - 1; bitPos >= 0; --bitPos )
				{
					vecBit = ((lowerAddrShift >> bitPos) & 0x1);							// mask the next least-significant bit
					frameData = (frameData << 1) | vecBit;
					*pFIFOin++ = (__int64)vector[vecBit];									// choose the vector (0's or 1's) based on the bit-value
				}

				unsigned long data = 0x0;

				for( bitPos = dataSize - 1; bitPos >= 0; --bitPos )
				{
					vecBit = ((data >> bitPos) & 0x1);									// This is where the calculated page is written. This must be done twice
					frameData = (frameData << 1) | vecBit;
					*pFIFOin++ = (__int64)vector[vecBit];									// choose the vector (0's or 1's) based on the bit-value
				}

				frameData = frameData << 5;													// pad 5 LSBs with 0. (CRC checksum location).
				frame.fields._CRCChecksum = CRCChecksum(frameData, TRUE);
				for ( bitPos = checksumSize - 1; bitPos >= 0; --bitPos )
				{
					vecBit = (frame.fields._CRCChecksum >> bitPos) & 0x1;
					*pFIFOin++ = (__int64)vector[vecBit];
				}
				frameDatawithCRC = frameData + frame.fields._CRCChecksum;					//full frame data

				*pFIFOin++ = 0x0;															// 2 bit postamble for STRn and SCK to end IO
				*pFIFOin++ = 0x0;

				accessType[queuedCnt++] = REGISTER_e;
				++readDataCnt;

			   #ifdef METER_PROGRAM
				reportSerialAccess( ACCESS_QUEUER );
			   #endif
			}
		}
	}

	return queuedCnt;
}

// Write to address with per-site data in USER_WRITE or TEST_WRITE mode
//-------------------------------------------------------------------
int CSerialIO_SPI::write( unsigned int reg_address, unsigned long *pPayload, bool testMode )
{
	const unsigned short frameSize = 32;
	const unsigned short checksumMSB = 4;
	const unsigned short checksumSize = 5;
	BYTE vecData, checksum[NUM_SITES], bit;
	unsigned long frameData[NUM_SITES];
	int site;

	assert( queuedCnt < maxIOs );					// check for too many queued commands

	FOR_EACH_SITE( site )
	{
		pPayload[site] = SPI_NODE_ADDRESS | SPI_ADDRESS(reg_address) | SPI_WRITE_BIT | pPayload[site] & 0xFFFF;
		frameData[site] = 0x0;							// merge address and write-bit into payload/data; init parity accumulators
	}

	for( int i = 0; i < 2; ++i )					// 2 bit preamble for STRn and SCK to start IO
		*pFIFOin++ = 0x0;
	for( int bitPos = frameSize - 1; bitPos > checksumMSB; --bitPos )
	{
		vecData = 0x0;								// assume 4 sites of 0's
		FOR_EACH_SITE( site )
		{
			frameData[site] = frameData[site] << 1;
			if( pPayload[site] >> bitPos & 0x1 )
			{
				vecData |= (0x1 << site);			// this site has a 1
				frameData[site] |= 0x1;
			}
		}
		*pFIFOin++ = (__int64)vecData;
	}

	FOR_EACH_SITE( site )
	{
		frameData[site] = frameData[site] << checksumSize;
		checksum[site] = (BYTE)(testMode ? ~CRCChecksum( frameData[site], TRUE ) : CRCChecksum( frameData[site], TRUE ));
	}	

	for ( int bitPos = checksumSize - 1; bitPos >= 0; --bitPos )
	{
		vecData = 0x00;														// start with next vector's site-bits all at 0
		for( site = 0; site < NUM_SITES; ++site )
		{
			bit = (checksum[site] >> bitPos) & 0x1;
			vecData |= bit << site;
		}	
		*pFIFOin++ = (__int64)vecData;	
	}

	for( int i = 0; i < 2; ++i )					// 2 bit postamble for STRn and SCK to end IO
		*pFIFOin++ = 0x0;

	accessType[queuedCnt++] = (testMode == USER_WRITE)? USER_e:TESTMODE_e;

   #ifdef METER_PROGRAM
	reportSerialAccess( ACCESS_QUEUEW );
   #endif

	return queuedCnt;
}
// Write to address with (same) data (for all sites) in CUSTOMER_WRITE or TEST_WRITE mode
//-------------------------------------------------------------------
int CSerialIO_SPI::write( unsigned int reg_address, unsigned long data, bool testMode )
{
	const unsigned short frameSize = 32;
	const unsigned short checksumMSB = 4;
	const unsigned short checksumSize = 5;
	BYTE vecData, checksum;
	unsigned long frameData = 0x0;

	assert( queuedCnt < maxIOs );					// check for too many queued commands

	data = SPI_NODE_ADDRESS | SPI_ADDRESS(reg_address) | SPI_WRITE_BIT | (data & 0xFFFF);

	for( int i = 0; i < 2; ++i )					// 2 bit preamble for STRn and SCK to start IO
		*pFIFOin++ = 0x0;

	for( int bitPos = frameSize - 1; bitPos > checksumMSB; --bitPos )
	{
		vecData = 0x0;								// assume 4 sites of 0's
		frameData = frameData << 1;
		if( data >> bitPos & 0x1 )
		{
			vecData = 0xF;							// 4 sites of 1's
			frameData |= 0x1;
		}
		*pFIFOin++ = (__int64)vecData;
	}

	frameData = frameData << checksumSize;
	checksum = (BYTE)(testMode ? ~CRCChecksum( frameData, TRUE ) : CRCChecksum( frameData, TRUE ));

	for( int bitPos = checksumSize - 1; bitPos >= 0; --bitPos )
	{
		vecData = 0x0;								// assume 4 sites of 0's
		if( checksum >> bitPos & 0x1 )
			vecData = 0xF;
		*pFIFOin++ = (__int64)vecData;
	}

	for( int i = 0; i < 2; ++i )					// 2 bit postamble for STRn and SCK to end IO
		*pFIFOin++ = 0x0;

	accessType[queuedCnt++] = (testMode == USER_WRITE)? USER_e:TESTMODE_e;

   #ifdef METER_PROGRAM
	reportSerialAccess( ACCESS_QUEUEW );
   #endif

	return queuedCnt;
}

// Read from address
int CSerialIO_SPI::read( unsigned int reg_address )
{
	const unsigned short frameSize = 32;
	const unsigned short checksumMSB = 4;
	const unsigned short checksumSize = 5;
	BYTE vecData, checksum;
	unsigned int data;
	unsigned long frameData;

	assert( queuedCnt < maxIOs );					// check for too many queued commands

	data = SPI_NODE_ADDRESS | SPI_ADDRESS(reg_address) | SPI_READ_BIT;				// no WR-bit and no data -- just address
	frameData = 0x0;									// merge address and write-bit into payload/data; init parity accumulator

	for( int i = 0; i < 2; ++i )					// 2 bit preamble for STRn and SCK to start IO
		*pFIFOin++ = 0x0;

	for( int bitPos = frameSize - 1; bitPos > checksumMSB; --bitPos )
	{
		vecData = 0x0;								// assume 4 sites of 0's
		frameData = frameData << 1;
		if( data >> bitPos & 0x1 )
		{
			vecData = 0xF;							// 4 sites of 1's
			frameData |= 1;
		}
		*pFIFOin++ = (__int64)vecData;
	}

	checksum = (BYTE)CRCChecksum( frameData << checksumSize, TRUE );
	for( int bitPos = checksumSize - 1; bitPos >= 0; --bitPos )
	{
		vecData = 0x0;								// assume 4 sites of 0's
		if( checksum >> bitPos & 0x1 )
			vecData = 0xF;
		*pFIFOin++ = (__int64)vecData;
	}

	for( int i = 0; i < 2; ++i )					// 2 bit postamble for STRn and SCK to end IO
		*pFIFOin++ = 0x0;

	accessType[queuedCnt++] = REGISTER_e;
	++readDataCnt;

   #ifdef METER_PROGRAM
	reportSerialAccess( ACCESS_QUEUER );
   #endif

	return queuedCnt;
}

// Run the queued-up data using
//-------------------------------------------------------------------
int CSerialIO_SPI::run( unsigned long int reg_address, unsigned long *wData, bool testMode, char* analog_seq )
{
	write( reg_address, wData, testMode );
	return run( analog_seq );
}
int CSerialIO_SPI::run( unsigned long int reg_address, unsigned long wData, bool testMode, char* analog_seq )
{
	write( reg_address, wData, testMode );
	return run( analog_seq );
}
int CSerialIO_SPI::run( unsigned long int reg_address, char* analog_seq )
{
	read( reg_address );
	run( analog_seq );
	return 1;
}
// Run the queued-up data using optional analog and/or specified digital patterns (defualt to NULL)
//-------------------------------------------------------------------
int CSerialIO_SPI::run( char* analog_seq, char* vectorSet )
{
	int retVal = 0;
	char digPat[100];
	int site;

	if( vectorSet )
		assert( strlen(vectorSet) < _countof(digPat)-4 );

	strcpy_s( digPat, (vectorSet == NULL)? "QueuedIO_SPI_" : vectorSet );
	_itoa_s( queuedCnt, digPat+strlen(digPat), 10, 10 );

	dpinvecblockwrite( "MOSI", digPat, DPIN_DRVDATA, 0, queuedCnt * vecsPerFrame, FIFOin, MS_ALL );
	mcurun( analog_seq, digPat );

	// Any read-data to extract?
	if( readDataCnt || serErrMon )
	{
		const unsigned short readFrameSize	= 30;
		const unsigned short checksumMSB		= 4;
		int i, j, bitLen, dataCnt;
		unsigned long wData, frameData;
		BYTE checksum, calculatedChecksum, *pChecksum;
		bool CRCPassed;

		FOR_EACH_SITE( site )
		{
			int captCnt = dpingetcapturedata( "GPBUF", DPIN_CAPTDATA, capturesPerFrame * queuedCnt, captureStack, site );
			assert( !drv.is_online || capturesPerFrame * queuedCnt == captCnt );

			if( serErrMon )
			{
				for( i = 0; i < queuedCnt; ++i )		// check every bit#2 (the SE bit) for a non-zero value
					if( !(captureStack[capturesPerFrame * i + SEbit] & 0x1) )		// the Serial Error bit is inverted: 1 = no error, 0 = error
						reportSEError( site, i );
			}

			if( readDataCnt )
			{
				pFIFOout[site] = &FIFOout[site][0];		// point at the site's FIFO-out queue
				pFIFO_CRC_Pass[site] = &FIFO_CRC_Pass[site][0];
				pChecksum = &FIFO_CRC[site][0];
				for( dataCnt = readDataCnt, i = 0; dataCnt > 0 && i < queuedCnt; ++i )
				{										// for each block that was executed...
					frameData = 0;
					for( int bit = 0;  bit < readFrameSize; ++bit )	// for CRC check.
						frameData = (frameData << 1) | (int)(captureStack[capturesPerFrame * i + bit]) & 0x1;

					switch( accessType[i] )				//  ...while there are read-blocks...
					{
					case REGISTER_e:					//  ...get 16 bits starting after the count
						bitLen = readDataLen;
						pCaptStack = &captureStack[capturesPerFrame * i + readFFLen + readSELen + readZerosLen + readCountLen ];

						wData = 0x000;					// formulate the word from the bits captured for the site
						for( j = 0; j < bitLen; ++j )
							wData = (wData << 1) | ( (unsigned int)(*pCaptStack++) & 0x1 );

						checksum = 0x0;
						for( j = 0; j < checksumLen; ++j )
							checksum = (checksum << 1) | ( (UWORD)(*pCaptStack++) & 0x1 );

						wData = (wData << (checksumMSB+1)) | ( (unsigned long)(checksum) & 0x1F );	// or the CSerial class, to add thechecksum
						*(pFIFOout[site]++) = wData;	// copy it into the FIFOout for easy/fast retrieval

						*pChecksum++ = checksum;
						calculatedChecksum = (BYTE)CRCChecksum( frameData & 0x3FFFFFE0, TRUE );
						CRCPassed = (calculatedChecksum == checksum);
						*(pFIFO_CRC_Pass[site]++) = CRCPassed;
						if( CRCMon && !CRCPassed )
							reportCRCError( site, retVal, checksum, calculatedChecksum );

						--dataCnt;
						break;
					}
				}
			}

			pFIFOout[site] = &FIFOout[site][0];	// reset the pointer to FIFOout for the site
			pFIFO_CRC_Pass[site] = &FIFO_CRC_Pass[site][0];
		}
	}

	FOR_EACH_SITE(site)
	{
		spi_temp_read_result[site] = 0; //Initialize

		////Stuff the SYNC captures into the rData array (this will have 32 read points).  
		//dpingetcapturedata( "GPBUF", DPIN_CAPTDATA, captCnt, nData, site );		

		spi_temp_read_result[site] = (	(int(pow(2.0, 15.0)	*captureStack[99]))	 + (int(pow(2.0, 14.0)	*captureStack[100])) + (int(pow(2.0, 13.0)	*captureStack[101])) + (int(pow(2.0, 12.0)	*captureStack[102]))	//Bits 15:12
									+	(int(pow(2.0, 11.0)	*captureStack[103])) + (int(pow(2.0, 10.0)	*captureStack[104])) + (int(pow(2.0, 9.0)	*captureStack[105])) + (int(pow(2.0, 8.0)	*captureStack[106]))	//Bits 11:8
									+	(int(pow(2.0, 7.0)	*captureStack[107])) + (int(pow(2.0, 6.0)	*captureStack[108])) + (int(pow(2.0, 5.0)	*captureStack[109])) + (int(pow(2.0, 4.0)	*captureStack[110]))	//Bits 7:4
									+	(int(pow(2.0, 3.0)	*captureStack[111])) + (int(pow(2.0, 2.0)	*captureStack[112])) + (int(pow(2.0, 1.0)	*captureStack[113])) + (int(pow(2.0, 0.0)	*captureStack[114]))	//Bits 3:0

									+	(int(pow(2.0, 31.0)	*captureStack[129])) + (int(pow(2.0, 30.0)	*captureStack[130])) + (int(pow(2.0, 29.0)	*captureStack[131])) + (int(pow(2.0, 28.0)	*captureStack[132]))	//Bits 31:28
									+	(int(pow(2.0, 27.0)	*captureStack[133])) + (int(pow(2.0, 26.0)	*captureStack[134])) + (int(pow(2.0, 25.0)	*captureStack[135])) + (int(pow(2.0, 24.0)	*captureStack[136]))	//Bits 27:24
									+	(int(pow(2.0, 23.0)	*captureStack[137])) + (int(pow(2.0, 22.0)	*captureStack[138])) + (int(pow(2.0, 21.0)	*captureStack[139])) + (int(pow(2.0, 20.0)	*captureStack[140]))	//Bits 23:20
									+	(int(pow(2.0, 19.0)	*captureStack[141])) + (int(pow(2.0, 18.0)	*captureStack[142])) + (int(pow(2.0, 17.0)	*captureStack[143])) + (int(pow(2.0, 16.0)	*captureStack[144])));	//Bits 19:16
	}

	// reset the queue
	queueReset();

	return retVal;
}
UWORD CSerialIO_SPI::dequeue( unsigned int *pwData )		// get (next) read-data all sites
{
	int site;
	bool placeHolder;
	FOR_EACH_SITE( site )
	{
		pwData[site] = *(pFIFOout[site]++);
		placeHolder = *(pFIFO_CRC_Pass[site]++);
	}
	return 0;
}
UWORD CSerialIO_SPI::dequeue( unsigned int *pwData, bool *pwParityPassed )	// get (next) read-data all sites with parity status
{
	int site;
	FOR_EACH_SITE( site )
	{
		pwData[site] = *(pFIFOout[site]++);
		pwParityPassed[site] = *(pFIFO_CRC_Pass[site]++);
	}
	return 0;
}
unsigned int CSerialIO_SPI::dequeue( int site )			// get (next) read-data per-site
{
	unsigned int retVal = *(pFIFOout[site]++);
	bool placeHolder = *(pFIFO_CRC_Pass[site]++);
	return retVal;
}
unsigned int CSerialIO_SPI::dequeue(int site, bool *parityPassed)
{
	unsigned int retVal = *(pFIFOout[site]++);
	*parityPassed = *(pFIFO_CRC_Pass[site]++);
	return retVal;
}
int CSerialIO_SPI::queueReset( void )
{
	int was = queuedCnt;

	readDataCnt = queuedCnt = 0;
	pFIFOin = FIFOin;
	for( int site = 0; site < NUM_SITES; ++site )
	{
		pFIFOout[site] = &FIFOout[site][0];
		pFIFO_CRC_Pass[site] = &FIFO_CRC_Pass[site][0];
	}

	return was;
}
void CSerialIO_SPI::reportCRCError( int site, unsigned int data, int act, int exp )
{
	if( CRCMon && drv.is_online )
	{
		etsSetTextColor( WARNING_COLOR );
		etsprintf( "Serial IO, parity error detected: T%d.%d: Site #%d: Data: 0x%04X [parity = %u, expected %u)\n", 
			SetTestNumber(-1), SetSubTestNumber(-1), site, data, '0' + act, '0' + exp );
		etsSetTextColor( TEXT_COLOR );
	}
}
void CSerialIO_SPI::reportSEError( int site, int frameNo )
{
	if( serErrMon && drv.is_online )
	{
		etsSetTextColor( WARNING_COLOR );
		etsprintf( "Serial IO, serial error detected: T%d.%d: Site #%d: Frame number: %d (likely from previous I/O transaction)\n", 
			SetTestNumber(-1), SetSubTestNumber(-1), site, frameNo );
		etsSetTextColor( TEXT_COLOR );
	}
}

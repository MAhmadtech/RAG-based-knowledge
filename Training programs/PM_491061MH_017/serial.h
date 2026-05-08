#pragma once

#define	TEST_WRITE		TRUE
#define	CUSTOMER_WRITE	FALSE

#define	SPI_ADDRESS(a)	((a) << 11)
#define	SPI_WRITE_BIT	(0x1 << 10)


typedef	struct registerDefaults_s
{
	CAS		cas;
	int		registerSet;
	UWORD	address;
	UWORD	content;
} registerDefaults;

UWORD	get_register_default( int regNo, int regType = CUSTOMER_WRITE );

typedef union serialFrame_s			// layout of the generic serial frame...
{
	struct frame_s
	{
		UWORD	_parity:1;			// serial I/O functions manage this field
		UWORD	content:9;
		UWORD	_RW:1;				// serial I/O functions manage this field
		UWORD	_address:5;			// the container unions manage this field
	} fields;
	UWORD		w;
} serialFrame;

// These includes need to be after any definitions and/or declarations used by them.  For
// example, since they use the <serialFrame> structure/datatype, they must come after the
// definition of <serialFrame>.

#include "CustomerPorts.h"
#include "TestModePorts.h"

class CSerialIO
{
public:	// Functions...
	CSerialIO(); // constructor
   ~CSerialIO(); // destructor

	//-----------------------------------------------------------------------------------------------------------------
	// High-level "translator" functions -- translate calls of specific registers into "generic" frame-based calls...
	//-----------------------------------------------------------------------------------------------------------------

	//	Queue a write of a CUSTOMER register (to all sites)...
	//
	//	Eaxmple:
	//
	//		config0		cfgRegister;
	//
	//		if( product == A491061 )
	//		{									// only the 49106 supports go to sleep
	//			cfgRegister.b6.GTS = true;
	//			serial.write( cfgRegister );
	//			serial.run();					// go to sleep
	//		}
	//
	int write( config0			regData ) { return write( regData.frame, false ); }
	int write( config1			regData ) { return write( regData.frame, false ); }
	int write( config2			regData ) { return write( regData.frame, false ); }
	int write( config3			regData ) { return write( regData.frame, false ); }
	int write( config4			regData ) { return write( regData.frame, false ); }
	int write( config5			regData ) { return write( regData.frame, false ); }
	int write( config6			regData ) { return write( regData.frame, false ); }
	int write( config7			regData ) { return write( regData.frame, false ); }
	int write( config8			regData ) { return write( regData.frame, false ); }
	int write( config9			regData ) { return write( regData.frame, false ); }
	int write( config10			regData ) { return write( regData.frame, false ); }
	int write( config11			regData ) { return write( regData.frame, false ); }
	int write( config12			regData ) { return write( regData.frame, false ); }
	int write( config13			regData ) { return write( regData.frame, false ); }
	int write( config14			regData ) { return write( regData.frame, false ); }
	int write( NVMwrite			regData ) { return write( regData.frame, false ); }
	int write( QnA_WatchDog		regData ) { return write( regData.frame, false ); }
	int write( WDmode			regData ) { return write( regData.frame, false ); }
	int write( SOFault0			regData ) { return write( regData.frame, false ); }
	int write( SOFault1			regData ) { return write( regData.frame, false ); }
	int write( verifyCmd0		regData ) { return write( regData.frame, false ); }
	int write( verifyCmd1		regData ) { return write( regData.frame, false ); }
	int write( verifyCmd2		regData ) { return write( regData.frame, false ); }
//	int write( verifyRslt0		regData ) { return write( regData.frame, false ); }	// read-only
//	int write( verifyRslt1		regData ) { return write( regData.frame, false ); }	// read-only
	int write( Mask0			regData ) { return write( regData.frame, false ); }
	int write( Mask1			regData ) { return write( regData.frame, false ); }
	int write( Mask2			regData ) { return write( regData.frame, false ); }
	int write( Diag0			regData ) { return write( regData.frame, false ); }
	int write( Diag1			regData ) { return write( regData.frame, false ); }
	int write( Diag2			regData ) { return write( regData.frame, false ); }
	int write( Cntrl			regData ) { return write( regData.frame, false ); }
//	int write( Status			regData ) { return write( regData.frame, false ); }	// read-only

	// Queue a write of a TESTMODE register (to all sites)...
	//
	//	Eaxmple:
	//
	//		tmMap.mask.b.tm_por_dis_msk = false;
	//		tmMap.mask.b.tm_oc_fault_msk =
	//			tmMap.mask.b.tm_ee_fault_msk =
	//			tmMap.mask.b.tm_ot_fault_msk =
	//			tmMap.mask.b.tm_se_fault_msk =
	//			tmMap.mask.b.tm_vpos_ov_msk =
	//			tmMap.mask.b.tm_slow_wdclk_dis_msk = true;
	//		serial.write( tmMap.mask );
	//		serial.run();
	//
	int write( dtmux			regData ) { return write( regData.frame, true ); }
	int write( int_test0		regData ) { return write( regData.frame, true ); }
	int write( force			regData ) { return write( regData.frame, true ); }
	int write( mask				regData ) { return write( regData.frame, true ); }
//	int write( undef4			regData ) { return write( regData.frame, true ); }
	int write( eeconf0			regData ) { return write( regData.frame, true ); }
	int write( eedata0			regData ) { return write( regData.frame, true ); }
	int write( eedata1			regData ) { return write( regData.frame, true ); }
	int write( eedata2			regData ) { return write( regData.frame, true ); }
	int write( eedata3			regData ) { return write( regData.frame, true ); }
	int write( eectrl0			regData ) { return write( regData.frame, true ); }
	int write( eectrl1			regData ) { return write( regData.frame, true ); }
	int write( eestat			regData ) { return write( regData.frame, true ); }
//	int write( undef13			regData ) { return write( regData.frame, true ); }
//	int write( undef14			regData ) { return write( regData.frame, true ); }
//	int write( undef15			regData ) { return write( regData.frame, true ); }
//	int write( undef16			regData ) { return write( regData.frame, true ); }
//	int write( undef17			regData ) { return write( regData.frame, true ); }
//	int write( undef18			regData ) { return write( regData.frame, true ); }
//	int write( undef19			regData ) { return write( regData.frame, true ); }
//	int write( undef20			regData ) { return write( regData.frame, true ); }
//	int write( undef21			regData ) { return write( regData.frame, true ); }
	int write( fscal			regData ) { return write( regData.frame, true ); }
	int write( b_chp			regData ) { return write( regData.frame, true ); }
	int write( t3_chp0			regData ) { return write( regData.frame, true ); }
	int write( t3_chp1			regData ) { return write( regData.frame, true ); }
	int write( spare0			regData ) { return write( regData.frame, true ); }
	int write( ext_test0		regData ) { return write( regData.frame, true ); }
	int write( ext_test1		regData ) { return write( regData.frame, true ); }
	int write( ext_test2		regData ) { return write( regData.frame, true ); }
	int write( dft_test0		regData ) { return write( regData.frame, true ); }
	int write( dft_test1		regData ) { return write( regData.frame, true ); }

	// Queue a write of a set of NUM_SITES CUSTOMER registers (different <contents> in each is possible/supported)...
	//
	//	Eaxmple:
	//
	//		customer3 indivWrites[NUM_SITES];
	//		
	//		FOR_EACH_SITE( site )
	//			indivWrites[site].bcom.VTL = site + 4;
	//		serial.write( indivWrites );
	//		serial.run();
	//
	int write( config0			*regData ) { return write( (serialFrame *)regData, false ); }
	int write( config1			*regData ) { return write( (serialFrame *)regData, false ); }
	int write( config2			*regData ) { return write( (serialFrame *)regData, false ); }
	int write( config3			*regData ) { return write( (serialFrame *)regData, false ); }
	int write( config4			*regData ) { return write( (serialFrame *)regData, false ); }
	int write( config5			*regData ) { return write( (serialFrame *)regData, false ); }
	int write( config6			*regData ) { return write( (serialFrame *)regData, false ); }
	int write( config7			*regData ) { return write( (serialFrame *)regData, false ); }
	int write( config8			*regData ) { return write( (serialFrame *)regData, false ); }
	int write( config9			*regData ) { return write( (serialFrame *)regData, false ); }
	int write( config10			*regData ) { return write( (serialFrame *)regData, false ); }
	int write( config11			*regData ) { return write( (serialFrame *)regData, false ); }
	int write( config12			*regData ) { return write( (serialFrame *)regData, false ); }
	int write( config13			*regData ) { return write( (serialFrame *)regData, false ); }
	int write( config14			*regData ) { return write( (serialFrame *)regData, false ); }
	int write( NVMwrite			*regData ) { return write( (serialFrame *)regData, false ); }
	int write( QnA_WatchDog		*regData ) { return write( (serialFrame *)regData, false ); }
	int write( WDmode			*regData ) { return write( (serialFrame *)regData, false ); }
	int write( SOFault0			*regData ) { return write( (serialFrame *)regData, false ); }
	int write( SOFault1			*regData ) { return write( (serialFrame *)regData, false ); }
	int write( verifyCmd0		*regData ) { return write( (serialFrame *)regData, false ); }
	int write( verifyCmd1		*regData ) { return write( (serialFrame *)regData, false ); }
	int write( verifyCmd2		*regData ) { return write( (serialFrame *)regData, false ); }
//	int write( verifyRslt0		*regData ) { return write( (serialFrame *)regData, false ); }	// read-only
//	int write( verifyRslt1		*regData ) { return write( (serialFrame *)regData, false ); }	// read-only
	int write( Mask0			*regData ) { return write( (serialFrame *)regData, false ); }
	int write( Mask1			*regData ) { return write( (serialFrame *)regData, false ); }
	int write( Mask2			*regData ) { return write( (serialFrame *)regData, false ); }
	int write( Diag0			*regData ) { return write( (serialFrame *)regData, false ); }
	int write( Diag1			*regData ) { return write( (serialFrame *)regData, false ); }
	int write( Diag2			*regData ) { return write( (serialFrame *)regData, false ); }
	int write( Cntrl			*regData ) { return write( (serialFrame *)regData, false ); }
//	int write( Status			*regData ) { return write( (serialFrame *)regData, false ); }	// read-only

	// Queue a write of a set of NUM_SITES TESTMODE registers (different <contents> in each is possible/supported)...
	//
	//	Eaxmple:
	//
	//		fscal calForce[NUM_SITES];
	//		
	//		FOR_EACH_SITE( site )
	//			calForce[site].b.tm_cst_force_val = site;	// sense-amp force cal/value
	//		serial.write( calForce );
	//		serial.run();
	//
	int write( dtmux			*regData ) { return write( (serialFrame *)regData, true ); }
	int write( int_test0		*regData ) { return write( (serialFrame *)regData, true ); }
	int write( force			*regData ) { return write( (serialFrame *)regData, true ); }
	int write( mask				*regData ) { return write( (serialFrame *)regData, true ); }
//	int write( undef4			*regData ) { return write( (serialFrame *)regData, true ); }
	int write( eeconf0			*regData ) { return write( (serialFrame *)regData, true ); }
	int write( eedata0			*regData ) { return write( (serialFrame *)regData, true ); }
	int write( eedata1			*regData ) { return write( (serialFrame *)regData, true ); }
	int write( eedata2			*regData ) { return write( (serialFrame *)regData, true ); }
	int write( eedata3			*regData ) { return write( (serialFrame *)regData, true ); }
	int write( eectrl0			*regData ) { return write( (serialFrame *)regData, true ); }
	int write( eectrl1			*regData ) { return write( (serialFrame *)regData, true ); }
	int write( eestat			*regData ) { return write( (serialFrame *)regData, true ); }
//	int write( undef13			*regData ) { return write( (serialFrame *)regData, true ); }
//	int write( undef14			*regData ) { return write( (serialFrame *)regData, true ); }
//	int write( undef15			*regData ) { return write( (serialFrame *)regData, true ); }
//	int write( undef16			*regData ) { return write( (serialFrame *)regData, true ); }
//	int write( undef17			*regData ) { return write( (serialFrame *)regData, true ); }
//	int write( undef18			*regData ) { return write( (serialFrame *)regData, true ); }
//	int write( undef19			*regData ) { return write( (serialFrame *)regData, true ); }
//	int write( undef20			*regData ) { return write( (serialFrame *)regData, true ); }
//	int write( undef21			*regData ) { return write( (serialFrame *)regData, true ); }
	int write( fscal			*regData ) { return write( (serialFrame *)regData, true ); }
	int write( b_chp			*regData ) { return write( (serialFrame *)regData, true ); }
	int write( t3_chp0			*regData ) { return write( (serialFrame *)regData, true ); }
	int write( t3_chp1			*regData ) { return write( (serialFrame *)regData, true ); }
	int write( spare0			*regData ) { return write( (serialFrame *)regData, true ); }
	int write( ext_test0		*regData ) { return write( (serialFrame *)regData, true ); }
	int write( ext_test1		*regData ) { return write( (serialFrame *)regData, true ); }
	int write( ext_test2		*regData ) { return write( (serialFrame *)regData, true ); }
	int write( dft_test0		*regData ) { return write( (serialFrame *)regData, true ); }
	int write( dft_test1		*regData ) { return write( (serialFrame *)regData, true ); }

	//-----------------------------------------------------------------------------------------------------------------
	// Low-level "generic" functions -- operate on "generic" frame-based calls
	//-----------------------------------------------------------------------------------------------------------------

	int write( serialFrame *frame, bool testMode );													// Queue a write of an array (NUM_SITES wide) of individual frames
	int write( serialFrame frame, bool testMode );													// Queue a write of a common frame to all sites
	int read( serialFrame frame, bool testMode = false, bool isStatus=FALSE );						// Queue a read of frames -- or -- return current TM/shadow value

	int write( unsigned int reg_address, UWORD *pPayload, bool Testmode );							// Queue a write of per-site data
	int write( unsigned int reg_address, UWORD wData, bool Testmode );								// Queue a write of common data


	// Queue a read of a customer register...
	//
	int read( config0&		regData ) { return read( regData.frame, false ); }
	int read( config1&		regData ) { return read( regData.frame, false ); }
	int read( config2&		regData ) { return read( regData.frame, false ); }
	int read( config3&		regData ) { return read( regData.frame, false ); }
	int read( config4&		regData ) { return read( regData.frame, false ); }
	int read( config5&		regData ) { return read( regData.frame, false ); }
	int read( config6&		regData ) { return read( regData.frame, false ); }
	int read( config7&		regData ) { return read( regData.frame, false ); }
	int read( config8&		regData ) { return read( regData.frame, false ); }
	int read( config9&		regData ) { return read( regData.frame, false ); }
	int read( config10&		regData ) { return read( regData.frame, false ); }
	int read( config11&		regData ) { return read( regData.frame, false ); }
	int read( config12&		regData ) { return read( regData.frame, false ); }
	int read( config13&		regData ) { return read( regData.frame, false ); }
	int read( config14&		regData ) { return read( regData.frame, false ); }
	int read( NVMwrite&		regData ) { return read( regData.frame, false ); }
	int read( QnA_WatchDog&	regData ) { return read( regData.frame, false ); }
	int read( WDmode&		regData ) { return read( regData.frame, false ); }
	int read( SOFault0&		regData ) { return read( regData.frame, false ); }
	int read( SOFault1&		regData ) { return read( regData.frame, false ); }
	int read( verifyCmd0&	regData ) { return read( regData.frame, false ); }
	int read( verifyCmd1&	regData ) { return read( regData.frame, false ); }
	int read( verifyCmd2&	regData ) { return read( regData.frame, false ); }
	int read( verifyRslt0&	regData ) { return read( regData.frame, false ); }
	int read( verifyRslt1&	regData ) { return read( regData.frame, false ); }
	int read( Mask0&		regData ) { return read( regData.frame, false ); }
	int read( Mask1&		regData ) { return read( regData.frame, false ); }
	int read( Mask2&		regData ) { return read( regData.frame, false ); }
	int read( Diag0&		regData ) { return read( regData.frame, false ); }
	int read( Diag1&		regData ) { return read( regData.frame, false ); }
	int read( Diag2&		regData ) { return read( regData.frame, false ); }
	int read( Cntrl&		regData ) { return read( regData.frame, false ); }
	int read( Status&		regData ) { return read( regData.frame, false, true ); }

	// Queue a read of a testmode register...
	//
	int read( dtmux&		regData ) { return read( regData.frame, true ); }
	int read( int_test0&	regData ) { return read( regData.frame, true ); }
	int read( force&		regData ) { return read( regData.frame, true ); }
	int read( mask&			regData ) { return read( regData.frame, true ); }
//	int read( undef4&		regData ) { return read( regData.frame, true ); }
	int read( eeconf0&		regData ) { return read( regData.frame, true ); }
	int read( eedata0&		regData ) { return read( regData.frame, true ); }
	int read( eedata1&		regData ) { return read( regData.frame, true ); }
	int read( eedata2&		regData ) { return read( regData.frame, true ); }
	int read( eedata3&		regData ) { return read( regData.frame, true ); }
	int read( eectrl0&		regData ) { return read( regData.frame, true ); }
	int read( eectrl1&		regData ) { return read( regData.frame, true ); }
	int read( eestat&		regData ) { return read( regData.frame, true ); }
//	int read( undef13&		regData ) { return read( regData.frame, true ); }
//	int read( undef14&		regData ) { return read( regData.frame, true ); }
//	int read( undef15&		regData ) { return read( regData.frame, true ); }
//	int read( undef16&		regData ) { return read( regData.frame, true ); }
//	int read( undef17&		regData ) { return read( regData.frame, true ); }
//	int read( undef18&		regData ) { return read( regData.frame, true ); }
//	int read( undef19&		regData ) { return read( regData.frame, true ); }
//	int read( undef20&		regData ) { return read( regData.frame, true ); }
//	int read( undef21&		regData ) { return read( regData.frame, true ); }
	int read( fscal&		regData ) { return read( regData.frame, true ); }
	int read( b_chp&		regData ) { return read( regData.frame, true ); }
	int read( t3_chp0&		regData ) { return read( regData.frame, true ); }
	int read( t3_chp1&		regData ) { return read( regData.frame, true ); }
	int read( spare0&		regData ) { return read( regData.frame, true ); }
	int read( ext_test0&	regData ) { return read( regData.frame, true ); }
	int read( ext_test1&	regData ) { return read( regData.frame, true ); }
	int read( ext_test2&	regData ) { return read( regData.frame, true ); }
	int read( dft_test0&	regData ) { return read( regData.frame, true ); }
	int read( dft_test1&	regData ) { return read( regData.frame, true ); }

	int read( unsigned int reg_address  );															// Queue a read of register/status

	int run( unsigned long int reg_address, UWORD *wData, bool Testmode, char* analog_seq = NULL );	// Queue a write of per-site data & run
	int run( unsigned long int reg_address, UWORD wData, bool Testmode, char* analog_seq = NULL );	// Queue a write of common data & run
	int run( unsigned long int reg_address, char* analog_seq = NULL );								// Queue a read of register/status & run
	int run( char* analog_seq = NULL, char* vectorSet = NULL );										// run whatever has been enqueued up to now

	UWORD dequeue( UWORD *pwData );																	// get (next) read-data all sites
	UWORD dequeue( UWORD *pwData, bool *pwParityPassed );											// get (next) read_data all sites with parity status
	UWORD dequeue( int site );																		// get (next) read-data per-site
	UWORD dequeue( int site, bool *parityPassed );													// get (next) read-data per-site with parity status

	// Serial-IO error-monitor controllers

	bool parityMonitor( bool mode );																// set the parity-checking mode, returning what it was before
	bool serialErrMonitor( bool mode );																// set the SE-bit checking mode, returning what it was before

private:	// Functions...
	int queueReset( void );
	void reportParityError( int site, UWORD data, int act, int exp );								// report detected parity errors (on read-data -- CUSTOMER register assumed)
	void reportSEError( int site, int frameNo );													// report detected SERIAL ERRORS (from SE flag) -- NOTE: This will increase test-time, as every "run()" needs to be scanned for SE bits

private:	// Data/variables
	static const int preambleBits =		 2,				//  cycles for STRn & SCK to start transfer of data
					 adrsLen =			 5,				//  #of address bits
					 readWriteCtrl =	 1,				//  #of RD/WR* control bits
					 writeDataLen =		 9,				//  #of write-data bits
					 parityLen =		 1,				//  #of parity bits
					 postambleBits =	 2,				//  cycles for STRn & SCK o end transfer of data [350nS between STRn transitions in vector-set]
														// Total vector-count per block/frame...
					 vecsPerFrame = (preambleBits + adrsLen + readWriteCtrl + writeDataLen + parityLen + postambleBits),
														//
					 readDataLen =		10,				//  #of read-data bits [extra bit available in place of the RD/WR* bit) + parity]
					 readStatusLen =	15,				//  #of status bits [extra bits available in place of address & RD/WR* bit) + parity]
														// Total (worst-case) capture vector-count per block/frame...
					 capturesPerFrame = max(readDataLen, readStatusLen) + parityLen,
														//
					 maxIOs = 100,						// #of register read/write blocks in the queuedIO vector-sheet
														//
					 maxDepth = maxIOs*vecsPerFrame;	// Total/maximum vector-count (for all vecblockwrite() frames)
	static const int FFbit =			0,				// Offsets from start of capture to error-bits in every I/O transfer
					 PORbit =			1,
					 SEbit =			2,
					 EEbit =			3,
					 OTbit =			4;

	__int64 FIFOin[maxDepth];	// top-down queue image [filled by successive calls to write()/read(), vecblockwrite()'d into "queuedIO" by run()]
	__int64 *pFIFOin;			// pointer to next spot in FIFOin as commands are enqueued [reset to head of FIFOin after run()-ing]
	int queuedCnt;				// count of block that have been enqueued [cleared upon any run()]

	//				_______Writes_________  _______Reads________
	enum access_e { CUSTOMER_e, TESTMODE_e, REGISTER_e, STATUS_e };
	access_e accessType[maxDepth];						// per-block IO-type

	__int64 captureStack[maxIOs*capturesPerFrame];		// "raw" capture scratchpad, since all captured bits must be read, then strided to get data
	__int64 *pCaptStack;								// pointer to next dequeue-point in captureStack
	int readDataCnt;									// counter for read commands to be extracted after run()-ing [cleared by run]

	bool parityMon;										// flag to check read-parity at runtime (assume-to-be CUSTOMER MODE; may need more smarts here later!)
	bool serErrMon;										// flag to check SE bits at runtime -- NOTE: This will increase test-time, as every "run()" needs to be scanned for SE bits

	UWORD FIFOout[NUM_SITES][maxIOs];					// "cooked" capture-data: per-site and parallelized as words
	BYTE  FIFOparity[NUM_SITES][maxIOs];
	bool  FIFOparityPass[NUM_SITES][maxIOs];			// Parity failures noted here.
	bool  *pFIFOparityPass[NUM_SITES];					// per-site pointer to next read-word parity status
	UWORD *pFIFOout[NUM_SITES];							// per-site pointer to next read-word
};

struct serial_data_struct
{
	unsigned long int	Register_data[16];
	unsigned long int	Register_data_compare[16];

	unsigned long int	SLEWT_trim;	//this is the binary version
	int					SLEWT_code;

	unsigned long int	CS1TCT_trim;	//this is the binary version
	int					CS1TCT_code;

	unsigned long int	CS2TCT_trim;	//this is the binary version
	int					CS2TCT_code;

	unsigned long int	CS3TCT_trim;	//this is the binary version
	int					CS3TCT_code;

	unsigned long int	OSC_trim;	//this is the binary version
	int					OSC_code;

	unsigned long int	VBG_trim;	//this is the binary version
	unsigned long int	VBG_sim;
	int					VBG_code;

	unsigned long int	TSD_trim;	//this is the binary version
	int					TSD_code;

	unsigned long int	VDS_L_trim;	//this is the binary version
	int					VDS_L_code;

	unsigned long int	VDS_H_trim;	//this is the binary version
	int					VDS_H_code;

	unsigned long int	syn_trim;	//this is the binary version
	int					syn_code;

	unsigned long int	CAS_num;

	unsigned long int	register_readback;
	unsigned int		readParityBit;
	unsigned int		oddParityCheck;

	unsigned long int	test_operation_code;
	unsigned long int	test_insertion_count;
	unsigned long int	EEPROM_revision;

	unsigned long int	probe_lot_number;
	unsigned long int	probe_wafer_number;
	unsigned long int	probe_x_loc;
	unsigned long int	probe_y_loc;
	unsigned long int	previously_passed_read_ones;	// 2nd pass probe, confirmed this die previously passed PostBake_Read_1s
	unsigned long int	previously_passed_read_zeros;	// 3rd pass probe, confirmed this die previously passed PostBake_Read_0s
	unsigned long int	EEtest;

};


#define	 METAL_OPT_49107			1
#define	 METAL_OPT_EE_10MS			2
#define	 METAL_OPT_SIMSPEED			3
#define	 TP_STR_N					4
#define	 TP_SCK						5
#define	 TP_SDI						6
#define	 TP_CLK						7
#define	 TP_CLK_FB					8
#define	 TP_CLK_REF					9
#define	 TP_LOCKED_LCH				10
#define	 TP_REFOSC_SLOW_LCH			11
#define	 TP_PHS_ERR					12
#define	 TP_PIN_WAKE				13
#define	 TP_CPCLK					14
#define	 HW_TM_EN					15
#define	 PI_ENABLE					16
#define	 PI_HA						17
#define	 PI_HB						18
#define	 PI_HC						19
#define	 PI_LA						20
#define	 PI_LB						21
#define	 PI_LC						22
#define	 VBIASOK_HA					23
#define	 VBIASOK_HB					24
#define	 VBIASOK_HC					25
#define	 VBIASOKL					26
#define	 PI_POK						27
#define	 MON_GHA_VGS_OV				28
#define	 MON_GHB_VGS_OV				29
#define	 MON_GHC_VGS_OV				30
#define	 MON_GLA_VGS_OV				31
#define	 MON_GLB_VGS_OV				32
#define	 MON_GLC_VGS_OV				33
#define	 PI_RESET_N					34
#define	 WDCLK_SLOW					35
#define	 MON_OT						36
#define	 MON_TW						37
#define	 MON_VBB_OV					38
#define	 MON_VBB_UV					39
#define	 MON_VBRG_UV				40
#define	 MON_VPOS_OV				41
#define	 MON_HA_OV					42
#define	 MON_HB_OV					43
#define	 MON_HC_OV					44
#define	 MON_LA_OV					45
#define	 MON_LB_OV					46
#define	 MON_LC_OV					47
#define	 MON_ENABLE_OV				48
#define	 MON_DIAG_OV				49
#define	 MON_VREG_OV				50
#define	 MON_VREG_UV				51
#define	 MON_VCP_UV					52
#define	 MON_OOR_OV					53
#define	 MON_OOR_UV					54
#define	 MON_VPOSIO_OV				55
#define	 MON_VPOSIO_UV				56
#define	 MON_OL1_ON					57
#define	 MON_OL2_ON					58
#define	 MON_OL3_ON					59
#define	 MON_OL_OFF_A				60
#define	 MON_OL_OFF_C				61
#define	 MON_OC1					62
#define	 MON_OC2					63
#define	 MON_OC3					64
#define	 MON_BOOTA_UV				65
#define	 MON_BOOTB_UV				66
#define	 MON_BOOTC_UV				67
#define	 MON_BOOTA_OV				68
#define	 MON_BOOTB_OV				69
#define	 MON_BOOTC_OV				70
#define	 MON_GHA_VGS_UV				71
#define	 MON_GHB_VGS_UV				72
#define	 MON_GHC_VGS_UV				73
#define	 MON_GLA_VGS_UV				74
#define	 MON_GLB_VGS_UV				75
#define	 MON_GLC_VGS_UV				76
#define	 MON_GHA_VDS_OV				77
#define	 MON_GHB_VDS_OV				78
#define	 MON_GHC_VDS_OV				79
#define	 MON_GLA_VDS_OV				80
#define	 MON_GLB_VDS_OV				81
#define	 MON_GLC_VDS_OV				82
#define	 MON_LSSA_DISC				83
#define	 MON_LSSB_DISC				84
#define	 MON_LSSC_DISC				85
#define	 MON_CS_DISC1				86
#define	 MON_CS_DISC2				87
#define	 MON_CS_DISC3				88
#define	 MON_PHSA					89
#define	 MON_PHSB					90
#define	 MON_PHSC					91
#define	 CHP_VBOKT					92
#define	 CHP_VBOKM					93
#define	 T3_INREG					94
#define	 CS_OSF1					95
#define	 CS_OSF2					96
#define	 CS_OSF3					97
#define	 HVP						98
#define	 TP_CS_OSF_1				99
#define	 TP_CS_OSF_2				100
#define	 TP_CS_OSF_3				101
#define	 INIT_DERRR					102
#define	 INIT_DERRT					103
#define	 MARG_ERR					104
#define	 EE_VBB_OK					105
									
									
									







































































































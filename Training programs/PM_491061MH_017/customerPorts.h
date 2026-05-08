//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~//
//		CUSTOMER registers		  //
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~//
#pragma	once

//----------------------------------------------------------------------------------------------------------------------------------------------
//	Usage Notes:
//
//	There are a variety of ways to use the classes, structures and unions defined in this file and the variables that are derived from them.
//
//	  *	There is a global variable <custMap> that is a shadow/mirror image of the last data that has been writtten to every customer register,
//		but ONLY if	you *always* use this variable to hold the contents that is subsequently written to the register. The definition for that
//		class is at the bottom of this file in <CCustomerRegs>.  The <custMap> class is instantiated as a global in "gloabl_vars.h"; as such,
//		it is automatically initialized at program load-time.  Each register image in the class is init'd via the init() method in each
//		register's union member.
//
//		By convention, the "contact" (Continuity) function initializes the entire shadow register-map upon 1st entry for eAch set of DUTs
//		(!Post_Cont).
//
//	  *	Each register consists of a union of three types: a standard "unsigned word" (UWORD) -- 2 bytes wide, bit-map structure(s) consisting
//		of the bits that make up the unique register content, and a <serialFrame> structure that defines the layout of a generic serial access.
//		These union members are described below.
//
//		| Primer...
//		|--------------------------------------------------------------------------------------------------------------------------------------
//		|	Unions overlay the members within, begining with the least-significant bit.  They look like structures in syntax, but differ in
//		|	the fact that structures build their fields "serially" [not overlaying each other], while unions build their fields "in parallel"
//		|	[overlapping each other].  Structure and unions in C++ are subsets of the <class> type, with the only difference being that the
//		|	members of a <class> are defaulted to be private, while the members of a <struct> and a <union> are presemed to be <public>.
//		|	Therefore, <struct>s and <union>s can contain methods (member functions), including constructors and destructors (that is, specific
//		|	initializer- and cleanup-functions)!
//
//	  >	The <b>its elements are structures consisting of the unique bit-fileds of the register.  The C/C++ compiler "packs" these bits as they
//		are defined, from LSBit to MSBit; so each first (unnamed) bit reserves the location of the <parity> bit of the <serialFrame>.
//
//		| Primer...
//		|--------------------------------------------------------------------------------------------------------------------------------------
//		|	Using bit-field structures allows the C/C++ compiler to automatically supply the AND-ing and OR-ing and shifting needed to address
//		|	the specific bit-locations of the port!  There should be no more "off-by-one" shift errors when reading or writing ports using
//		|	these datatypes.  Furthermore, if there is an error in how a port has been defined, simply realigning the bit-map correctly and
//		|	recompiling the program will fix every errant access.
//		|
//		|	It is also noteworthy that the compiler will automatically truncate any upper-bits that will not fit in a field (quietly, without
//		|	compiler or runtime errors/warnings).  For instance, if you were to ask that a 2-bit field be assigned the value of '5' (0101b),
//		|	the field would obtain the value '1' (01b).  There is no danger of accidentally modiying values "outside" the field that you are
//		|	addressing.
//
//		Since this setup is for both the 49106 and 49107, the bit-field members may consist of 1, 2, or 3 actual structures.  All bits that are
//		common to both devices are defined in the <bcom> bit-structure.  Bits that are specific to the '106 or '107 are defined in the <b6> and
//		<b7> structures, respectively.  This serves as a reminder/indicator to the program-developer of which bits can be used for either/both
//		devices, and which bits need to be conditioned by the <Product> variable -- to choose to run code or not -- based upon the device that
//		the program is currently testing.  As you are developing ocde, if you find a bit that you are looking for in the <bcom> structure, you
//		can code the function for both devices; on the other hand, if you find the bit in a <b6> or <b7> structure, you should be sure to run
//		that (part of the) test only if <Product> is equal to the device that you're coding as defined in the PRODUCT enumeration.
//
//		Generally, it is expected that the user of this module *WILL* use the <b...> members the most (if not exclusively).  VisualStudio
//		includes a feature (known as "IntelliSense") that watches as the <CCustomerRegs> class is being typed, and (when typed correctly)
//		offers dropdown menus of valid class/structure/union members whenever the period (.) operator is entered.  This makes for easier coding,
//		without the user having to remember all the names of the bits and fields in the registers.  When debugging, the Watch, Local and Auto
//		Windows depict the fields of the union and its component structures as well.
//
//		| Primer...
//		|--------------------------------------------------------------------------------------------------------------------------------------
//		|	We take advantage of a feature in C where bit-spaces can be reserved in a bit-field structure by specifying the number of bits to
//		|	"skip" without assigning a name to the field.  You will see that this feature has been utilitized in the bit-fields defined here;
//		|	this has the advantage of making IntelliSense only show names of bit(s) that have been named.
//
//	  > Finally, the <frame> element is another bit-field structure that defines the generic/common bit-positions of all the customer registers.
//		The <_parity> bit is always bit-0, the R/W <_RW> bit is always bit-10 and the address bits <_address> are always bits 11-15; the bits
//		unique to each register port are located in bits 1-9 and are named <content>.  The <frame> overlays the <w> and <b> members of the
//		datatype, exposing the transport bits to the serial-IO function responsible for sending and receiving data from the devices.  As men-
//		tioned before, the <_address> field is initialized by the "init()" method when the port-map is loaded into memory, or whenver the "init"
//		function is explicitly (or implicitly) executed.  The serial-IO functions will modify the <_RW> and <_parity> fields as part of their
//		task of tranmitting and decoding messages to/from the DUTs.  These fields begin with an underscore (_) as a reminder that they are meant
//		to be "left alone" in general; the <content> field is the single <frame> memnber that is likley to be of use to the end-user.
//
//	Some example code is in order
//	=============================
//	1)	Allocate a local (non-mirrored/shadowed) variable for each of the (3) MASK registers set mask bits per the comments:
//			CSerialIO serialIO;				// create a serial-IO object (we have a global one called <serial> we could use, instead)
//			Mask0 mask0;					// create a local Mask0 register-image all unmasked (default initialization is 0x000)
//			Mask1 mask1( -1 );				// create a local Mask1 register-image & iniialize with all bits masked (0x1FF)
//			Mask2 mask2( 0x100 );			// create a local Mask2 register-image & iniialize with VBB out-of-range masked
//				:
//			serialIO.write( mask0.frame.fields._address, mask0.w, false );	// using serial overload with explicit address, data & customer...
//			serialIO.write( MASK_1, mask1.w, false );				//	...vs test-mode register flag
//			serialIO.write( mask2 );								// using serial overload that gets the address...
//			serialIO.run();											//  ...and data from the union, and sets the cust-reg implicitly
//
//		| Primer...
//		|--------------------------------------------------------------------------------------------------------------------------------------
//		|	This is what will show in the VisualStudio (2005) debugger for the <Mask1> variable (named "mask1") after the initialization of
//		|	'-1' is made (in the "Autos", "Locals" or "Watch" window, with the <mask1>, <b> and <mask1.frame> members expanded).  Notice that
//		|	the <address> field has been initialized to 0x1a; this happened automatically when the statement: ------------------------------+
//		|		Mask1 mask1;																												|
//		|	was executed, since the "init()" function was called by the constructor for the <mask1> variable when it was declared.			|
//		|																																	|
//		|	Also notice how, even though we asked to assign 0xFFF to the <content> field of the <frame> member of the variable, the			|
//		|	compiler knew that it could only hold 9-bits -- or 0x1ff.  And see how the bits of <content> overlaid the bits of <b>.  ----+	|
//		|	And see how the bits of <content> overlaid the bits of <b>.  ---------------------------------------------------+			|	|
//		|																													|			|	|
//		|	  Name				| Value											| Type										|			|	|
//		|	  ================================================================================================				|			|	|
//		|	  - mask1			| {w=0xd7fe b={...} frame={...} }				| customer26_u								|			|	|
//		|		- b				| {_rsvd=0x0000 LAD=0x0001 LBD=0x0001 ...}		| customer26_u::bitFieldCom_s				|			|	|
//		|		   				| 0x0000										| unsigned short							|			|	|
//		|		   ALO			| 0x0001										| unsigned short  <-------------------------+			|	|
//		|		   AHO			| 0x0001										| unsigned short  <-------------------------+			|	|
//		|		   BLO			| 0x0001										| unsigned short  <-------------------------+			|	|
//		|		   BHO			| 0x0003										| unsigned short  <-------------------------+			|	|
//		|		   CLO			| 0x0001										| unsigned short  <-------------------------+			|	|
//		|		   CHO			| 0x0001										| unsigned short  <-------------------------+			|	|
//		|		   				| 0x0001										| unsigned short  <-------------------------+			|	|
//		|		   VRU			| 0x0001										| unsigned short  <-------------------------+			|	|
//		|		   VRO			| 0x0001										| unsigned short  <-------------------------+			|	|
//		|		+ frame			| {_parity=0x0000 content=0x01ff _RW=0x00...}	| serialFrame_s											|	|
//		|		   _parity		| 0x0000										| unsigned short										|	|
//		|		   content		| 0x01ff										| unsigned short  <-------------------------------------+	|
//		|		   _RW			| 0x0001										| unsigned short											|
//		|		   _address		| 0x001a										| unsigned short  <-----------------------------------------+
//		|
//		|	Also note that the <_RW> bit is set and the <_parity> bit is cleared.  This is because VisualStudio initializes otherwise
//		|	uninitialized variables to 0xcccc...  As such, the <_parity> bit is set to '0' and the <_RW> bit is set to '1', while the
//		|	<_address> and <content> fields are set to the commanded values (i.e. 0x1A and 0x1FF, respectively).
//		|
//		|		  Address   RW		Content		Parity
//		|		+--+-+-+-+--+---+--+-+-+-+-+-+-+-+--+---+
//		|		| 1 1 0 0 1 | 1 | 0 0 1 1 0 0 1 1 0 | 0 |	As initialized to 0xCCCC by the VS debugger...
//		|		+--+-+-+-+--+---+--+-+-+-+-+-+-+-+--+---+
//		|						:
//		|						:
//		|		+--+-+-+-+--+---+--+-+-+-+-+-+-+-+--+---+
//		|		| 1 1 0 1 0 | 1 | 1 1 1 1 1 1 1 1 1 | 0 |	...then <_address> <-- 0x1A & <content> <-- 0x1FF by the constructor
//		|		+--+-+-+-+--+---+--+-+-+-+-+-+-+-+--+---+
//		|
//		|					= 0xD7FE
//
//	2)	Mask all failure operations in Mask0...
//				:
//			mask0.frame.fields.content = 0xFFF;	// this gets truncated by the compiler to 0x1FF -- since there are only 9 bits in <content>
//			serial.write( mask0 );
//			serial.run();
//				:
//
//
//	3)	Mask all failure operations in Mask2 using the "mirror" register so that the current state of the maskings are saved in the shadow
//		register for subsequent test-functions to know/remember...
//				:
//			custMap.Mask2.frame.fields.content = 0x1FF;
//			serial.write( custMap.Mask2 );
//			serial.run();
//				:
//
//	4)	In the test-modes MASK shadow register (not the same as the 3 cutomer masks!), mask all but the over-current and over-temperature
//		faults...
//				:
//			tmMap.mask.b.tm_oc_fault_msk = tmMap.mask.b.tm_ot_fault_msk = false;	// unmask the OC and OT faults
//			tmMap.mask.b.tm_ee_fault_msk =											// mask all the others...	EEprom fault
//				tmMap.mask.b.tm_por_dis_msk =										//							DISable POReset
//				tmMap.mask.b.tm_se_fault_msk =										//							SErial fault
//				tmMap.mask.b.tm_slow_wdclk_dis_msk =								//							WD CLock fault
//				tmMap.mask.b.tm_vpos_ov_msk = true;									//							OverVoltage fault
//			serial.write( tmMap.mask );
//			serial.run();
//
//	5) (Extra Credit!)
//
//		The methods in the unions [init() and clr()] return pointers to themselves. In C++ this has the benefit of allowing a shorthand way
//		of "stringing" methods together and/or methods terminating with a field-reference, if you use the pointer operator (->) to access
//		them.  There not many methods defined at this time, but you can combine the clearing of a register with the setting of a field, like
//		this...
//				:
//			tmMap.eeconf0.clr() -> b.eespeed = 3;	// clear the contents of the EE config port and relax the timing to '3' -- slow
//			serial.write( tmMap.eeconf0 );
//
//	6)	Set the go-to-sleep bit in Config0 (of the customer register), then read the register to check it...
//			config0 cfg;
//			UWORD cfgReadBack[NUM_SITES];
//
//			cfg.b6.GTS = true;
//			serial.write( cfg );
//			serial.read( cfg );
//			serial.run();
//			serial.dequeue( cfgReadBack );
//
//			int site;
//			FOR_EACH_SITE( site )		// when in DEBUG, verify the read matches the write
//				assert( cfgReadBack[site] == cfg.frame.fields.content );
//

//------------------------------------------------------------------------------------------------------
// Datasheet/implementation notes:
//
//	* Odd parity for customer registers (ensure odd number of 1's in complete serial transfer)
//

//--------------------------------------
#define	CUST_R0				0x00
#define	CONFIG_0			CUST_R0
//--------------------------------------------------------------------------------------------------------------//
//	 DUT		  Register			  9		  8		  7		  6		  5		  4		  3		  2		  1		0	//
// ======= ======================= ======= ======= ======= ======= ======= ======= ======= ======= ======= ===	//
//	49106	0:Config 0				GTS		OCQ				DT5		DT4		DT3		DT2		DT1		DT0		P	//
//	49107	0:Config 0										DT5		DT4		DT3		DT2		DT1		DT0		P	//
//--------------------------------------------------------------------------------------------------------------//
typedef union customer0_u
{
	struct bitFieldCom_s
	{						// CONFIG_0 bitmap...
		UWORD			:1;	//  [parity bit - LSB]
		UWORD	DT		:6;	//  Dead-time: (0::63) * 50nS...
	} bcom;					//					...default: 63 (3.15uS)
	struct bitField6_s		//														+-------------------------------------------+	+--------------------------------------+
	{						// CONFIG_0 bitmap...									|			GTS Go to sleep command			|	| OCQ Over current time qualifier mode |
		UWORD			:1;	//  [parity bit - LSB]									+-------------------------------------------+	+--------------------------------------+
		UWORD			:6;	//  [common bits]										|  GTS	 |	State				  |	Default |	| OCQ | Qualifier		     | Default |
		UWORD			:1;	//  [undefined bits]									+-------------------------------------------+	+--------------------------------------+
		UWORD	OCQ		:1;	//  Over Current Qualifier mode							|   0	 |	Awake				  |	   D	|	|  0  |	Debounce			 |    D	   |
		UWORD	GTS		:1;	//  Go To Sleep (if ENA is low)							|   1	 |	Sleep (if ENABLE low) |			|	|  1  |	Blanking			 |		   |
	} b6;					//														| 0 => 1 |	Wake up				  |			|	+--------------------------------------+
	serialFrame	frame;		// standard packet/frame								+-------------------------------------------+

	customer0_u()				{ init(0); }																	// instance initializer (consturctor)
	customer0_u(UWORD c)		{ init(c); }																	// instance initializer (consturctor)
	customer0_u *init(UWORD c)	{ frame.fields.content = c, frame.fields._address = CONFIG_0; return this; }	// clear everything and set the address
	customer0_u *clr(void)		{ frame.fields.content = 0; return this; }										// just clear the bits, leaving the address intact
	customer0_u *reset()		{ frame.fields.content = get_register_default( CUST_R0 ); return this; }

} customer0;
typedef	customer0		config0;

//--------------------------------------
#define	CUST_R1				0x01
#define	CONFIG_1			CUST_R1
//--------------------------------------------------------------------------------------------------------------//
//	 DUT		  Register			  9		  8		  7		  6		  5		  4		  3		  2		  1		0	//
// ======= ======================= ======= ======= ======= ======= ======= ======= ======= ======= ======= ===	//
//	49106	1:Config 1				OCT3	OCT2	OCT1	OCT0	TOC4	TOC3	TOC2	TOC1	TOC0	P	//
//	49107	- N / A -																							//
//--------------------------------------------------------------------------------------------------------------//
typedef union customer1_u
{
	struct bitField6_s
	{						// CONFIG_1 bitmap...
		UWORD			:1;	//  [parity bit - LSB]
		UWORD	TOC		:5;	//  Over Current verification Time:	(0::31) * 500nS... default: 15 (7.5uS)
		UWORD	OCT		:4;	//  Over Current Threshold:			(0::15) * 150mV... default:  5 (0.9V)
	} b6;
	serialFrame	frame;		// standard packet/frame

	customer1_u()				{ init(0); }																	// instance initializer (consturctor)
	customer1_u(UWORD c)		{ init(c); }																	// instance initializer (consturctor)
	customer1_u *init(UWORD c)	{ frame.fields.content = c, frame.fields._address = CONFIG_1; return this; }	// clear everything and set the address
	customer1_u *clr(void)		{ frame.fields.content = 0; return this; }										// just clear the bits, leaving the address intact
	customer1_u *reset()		{ frame.fields.content = get_register_default( CUST_R1 ); return this; }

} customer1;
typedef	customer1		config1;

//--------------------------------------
#define	CUST_R2				0x02
#define	CONFIG_2			CUST_R2
//--------------------------------------------------------------------------------------------------------------//
//	 DUT		  Register			  9		  8		  7		  6		  5		  4		  3		  2		  1		0	//
// ======= ======================= ======= ======= ======= ======= ======= ======= ======= ======= ======= ===	//
//	49106	2:Config 2				VDQ						TVD5	TVD4	TVD3	TVD2	TVD1	TVD0	P	//
//	49107	2:Config 2				VDQ						TVD5	TVD4	TVD3	TVD2	TVD1	TVD0	P	//
//--------------------------------------------------------------------------------------------------------------//
typedef union customer2_u
{
	struct bitFieldCom_s
	{						// CONFIG_2 bitmap...
		UWORD			:1;	//  [parity bit - LSB]
		UWORD	TVD		:6;	//  VDS/VGS fault Quallification Time:	(0::63) * 100nS...
		UWORD			:2;	//  [undefined bits]						...default: 16 (1.6uS)
		UWORD	VDQ		:1;	//  VDS/VGS Qualifier mode:	Blank or Debounce
	} bcom;
	serialFrame	frame;		// standard packet/frame
//
	customer2_u()				{ init(0); }																	// instance initializer (consturctor)
	customer2_u(UWORD c)		{ init(c); }																	// instance initializer (consturctor)
	customer2_u *init(UWORD c)	{ frame.fields.content = c, frame.fields._address = CONFIG_2; return this; }	// clear everything and set the address
	customer2_u *clr(void)		{ frame.fields.content = 0; return this; }										// just clear the bits, leaving the address intact
	customer2_u *reset()		{ frame.fields.content = get_register_default( CUST_R2 ); return this; }

} customer2;
typedef	customer2		config2;

//--------------------------------------
#define	CUST_R3				0x03
#define	CONFIG_3			CUST_R3
//--------------------------------------------------------------------------------------------------------------//
//	 DUT		  Register			  9		  8		  7		  6		  5		  4		  3		  2		  1		0	//
// ======= ======================= ======= ======= ======= ======= ======= ======= ======= ======= ======= ===	//
//	49106	3:Config 3										VTL5	VTL4	VTL3	VTL2	VTL1	VTL0	P	//
//	49107	3:Config 3										VTL5	VTL4	VTL3	VTL2	VTL1	VTL0	P	//
//--------------------------------------------------------------------------------------------------------------//
typedef union customer3_u
{
	struct bitFieldCom_s
	{						// CONFIG_3 bitmap...
		UWORD			:1;	//  [parity bit - LSB]
		UWORD	VTL		:6;	//  Low-side VDS Vthreshold: (0::63) * 50mV...
	} bcom;
	serialFrame	frame;		// standard packet/frame

	customer3_u()				{ init(0); }																	// instance initializer (consturctor)
	customer3_u(UWORD c)		{ init(c); }																	// instance initializer (consturctor)
	customer3_u *init(UWORD c)	{ frame.fields.content = c, frame.fields._address = CONFIG_3; return this; }	// clear everything and set the address
	customer3_u *clr(void)		{ frame.fields.content = 0; return this; }										// just clear the bits, leaving the address intact
	customer3_u *reset()		{ frame.fields.content = get_register_default( CUST_R3 ); return this; }

} customer3;
typedef	customer3		config3;

//--------------------------------------
#define	CUST_R4				0x04
#define	CONFIG_4			CUST_R4
//--------------------------------------------------------------------------------------------------------------//
//	 DUT		  Register			  9		  8		  7		  6		  5		  4		  3		  2		  1		0	//
// ======= ======================= ======= ======= ======= ======= ======= ======= ======= ======= ======= ===	//
//	49106	4:Config 4										VTH5	VTH4	VTH3	VTH2	VTH1	VTH0	P	//
//	49107	4:Config 4				VTB1	VTB0			VTH5	VTH4	VTH3	VTH2	VTH1	VTH0	P	//
//--------------------------------------------------------------------------------------------------------------//
typedef union customer4_u
{
	struct bitFieldCom_s
	{						// CONFIG_4 bitmap...
		UWORD			:1;	//  [parity bit - LSB]
		UWORD	VTH		:6;	//  High-side VDS threshold: (0::63) * 50mV...
	} bcom;					//							...default: 24 (1.2V)
	struct bitField7_s		//											+-------+-------+-------------------+---------+
	{						// CONFIG_4 bitmap...						|  VTB1	|  VTB0	| VBRG UV threshold	| Default |
		UWORD			:1;	//  [parity bit - LSB]						+-------+-------+-------------------+---------+
		UWORD			:6;	//  [common bits]							|   0	|   0	| 6V				|		  |
		UWORD			:1;	//  [undefined bits]						|   0	|   1	| 7V				|		  |
		UWORD	VTB		:2;	//  VBRG undervoltage threshold voltage:	|   1	|   0	| 8V				|	 D	  |
	} b7;					//											|   1	|   1	| 9V				|		  |
	serialFrame	frame;		// standard packet/frame					+-------+-------+-------------------+---------+

	customer4_u()				{ init(0); }																	// instance initializer (consturctor)
	customer4_u(UWORD c)		{ init(c); }																	// instance initializer (consturctor)
	customer4_u *init(UWORD c)	{ frame.fields.content = c, frame.fields._address = CONFIG_4; return this; }	// clear everything and set the address
	customer4_u *clr(void)		{ frame.fields.content = 0; return this; }										// just clear the bits, leaving the address intact
	customer4_u *reset()		{ frame.fields.content = get_register_default( CUST_R4 ); return this; }

} customer4;
typedef	customer4		config4;

//--------------------------------------
#define	CUST_R5				0x05
#define	CONFIG_5			CUST_R5
//--------------------------------------------------------------------------------------------------------------//
//	 DUT		  Register			  9		  8		  7		  6		  5		  4		  3		  2		  1		0	//
// ======= ======================= ======= ======= ======= ======= ======= ======= ======= ======= ======= ===	//
//	49106	5:Config 5				AOL		CPM1	CPM0					OLT3	OLT2	OLT1	OLT0	P	//
//	49107	5:Config 5						CPM1	CPM0													P	//
//--------------------------------------------------------------------------------------------------------------//
typedef union customer5_u
{							//													+-------------------------------------------+
	struct bitFieldCom_s	//													|		AOL On-state open load detect		|
	{						// CONFIG_5 bitmap...								+-------------------------------------------+
		UWORD			:1;	//  [parity bit - LSB]								| AOL | On-state open load detect | Default |	+----------------------------------------------+
		UWORD			:6;	//  ['106 only]										+-----+---------------------------+---------+	|			CPM VCP Charge pump mode		   |
		UWORD	CPM		:2;	//  Charge Pump Mode								|  0  |	Inactive				  |    D	|	+----------------------------------------------+
	} bcom;					//													|  1  |	Active					  |			|	| CPM1 | CPM0 | VCP Charge pump mode | Default |
	struct bitField6_s		//													+-----+---------------------------+---------+	+------+------+----------------------+---------+
	{						// CONFIG_5 bitmap...																				|  0   |   0  | Auto 5mA/200uA		 |	  D	   |
		UWORD			:1;	//  [parity bit - LSB]																				|  0   |   1  | 200uA				 |		   |
		UWORD	OLT		:4;	//  Open-load Vthreshold: ((0::15) + 1) * 25mV...													|  1   |   0  | 5mA					 |		   |
		UWORD			:2;	//  [undefined bits]			...Default: 8 (225mV)												|  1   |   1  | Off					 |		   |
		UWORD			:2;	//  [common bits]																					+------+------+----------------------+---------+
		UWORD	AOL		:1;	//  Activate ON-state Open-Load detection
	} b6;					//
	serialFrame	frame;		// standard packet/frame

	customer5_u()				{ init(0); }																	// instance initializer (consturctor)
	customer5_u(UWORD c)		{ init(c); }																	// instance initializer (consturctor)
	customer5_u *init(UWORD c)	{ frame.fields.content = c, frame.fields._address = CONFIG_5; return this; }	// clear everything and set the address
	customer5_u *clr(void)		{ frame.fields.content = 0; return this; }										// just clear the bits, leaving the address intact
	customer5_u *reset()		{ frame.fields.content = get_register_default( CUST_R5 ); return this; }

} customer5;
typedef	customer5		config5;

//--------------------------------------
#define	CUST_R6				0x06
#define	CONFIG_6			CUST_R6
//--------------------------------------------------------------------------------------------------------------//
//	 DUT		  Register			  9		  8		  7		  6		  5		  4		  3		  2		  1		0	//
// ======= ======================= ======= ======= ======= ======= ======= ======= ======= ======= ======= ===	//
//	49106	6:Config 6				VLR		VLM				VPT5	VPT4	VPT3	VPT2	VPT1	VPT0	P	//
//	49107	6:Config 6						VLM		EWD		VPT5	VPT4	VPT3	VPT2	VPT1	VPT0	P	//
//--------------------------------------------------------------------------------------------------------------//
typedef union customer6_u
{
	struct bitFieldCom_s	//
	{						// CONFIG_6 bitmap...									+--------------------------------------+
		UWORD			:1;	//  [parity bit - LSB]									|      VLR VOOR Voltage Monitor		   |
		UWORD	VPT		:6;	//  Phase-comp Vthreshold: (0::63) * 1.5625%...			+-----+----------------------+---------+
		UWORD			:1;	//  [used in '107]				 ...Default: 32 (50%)	| VLR | Nominal VOOR Voltage | Default |
		UWORD			:1;	//	[used in both]										+-----+----------------------+---------+	+--------------------------------------+
		UWORD			:1;	//	[used in '106]										|  0  |			3.3V		 |    D	   |	|      VLM VIO Voltage Monitor		   |
	} bcom;					//														|  1  |			  5V		 |		   |	+-----+----------------------+---------+
	struct bitField6_s		//														+-----+----------------------+---------+	| VLM | Nominal VIO Voltage  | Default |
	{						// CONFIG_6 bitmap...																				+-----+----------------------+---------+
		UWORD			:1;	//  [parity bit - LSB]																				|  0  |			3.3V		 |    D	   |
		UWORD			:6;	//  [common bits]																					|  1  |			  5V		 |		   |
		UWORD			:1;	//  ['107 only]																						+-----+----------------------+---------+
		UWORD	VLM		:1;	//  [common bits]										
		UWORD	VLR		:1;	//  VOOR monitor level
	} b6;					//
	struct bitField7_s		//
	{						// CONFIG_6 bitmap...		+-------+---------------+---------+
		UWORD			:1;	//  [parity bit - LSB]		| EWD	| Q&A Watchdog	| Default |
		UWORD			:6;	//  [common bits]			+-------+---------------+---------+
		UWORD	EWD		:1;	//  Enable input watchdog:	|  0	| Disabled		|	 D	  |
		UWORD	VLR		:1;	//  VIO Voltage Level		|  1	| Active		|		  |
		UWORD			:1;	//							+-------+---------------+---------+
	} b7;					//							
							//							
	serialFrame	frame;		// standard packet/frame
//
	customer6_u()				{ init(0); }																	// instance initializer (consturctor)
	customer6_u(UWORD c)		{ init(c); }																	// instance initializer (consturctor)
	customer6_u *init(UWORD c)	{ frame.fields.content = c, frame.fields._address = CONFIG_6; return this; }	// clear everything and set the address
	customer6_u *clr(void)		{ frame.fields.content = 0; return this; }										// just clear the bits, leaving the address intact
	customer6_u *reset()		{ frame.fields.content = get_register_default( CUST_R6 ); return this; }

} customer6;
typedef	customer6		config6;

//--------------------------------------
#define	CUST_R7				0x07
#define	CONFIG_7			CUST_R7
//--------------------------------------------------------------------------------------------------------------//
//	 DUT		  Register			  9		  8		  7		  6		  5		  4		  3		  2		  1		0	//
// ======= ======================= ======= ======= ======= ======= ======= ======= ======= ======= ======= ===	//
//	49106	7:Config 7						THR3	THR2	THR1	THR0	THF3	THF2	THF1	THF0	P	//
//	49107	7:Config 7						THR3	THR2	THR1	THR0	THF3	THF2	THF1	THF0	P	//
//--------------------------------------------------------------------------------------------------------------//
typedef union customer7_u
{
	struct bitFieldCom_s
	{						// CONFIG_7 bitmap...
		UWORD			:1;	//  [parity bit - LSB]
		UWORD	THF		:4;	//  High-side I1 falling time:		(0::15) * 50nSec (?!) -or- ((0::15) * 16) + 60nSec
		UWORD	THR		:4;	//  High-side I1 rising time:		(0::15) * 50nSec (?!) -or- ((0::15) * 16) + 60nSec
	} bcom;
	serialFrame	frame;		// standard packet/frame

	customer7_u()				{ init(0); }																	// instance initializer (consturctor)
	customer7_u(UWORD c)		{ init(c); }																	// instance initializer (consturctor)
	customer7_u *init(UWORD c)	{ frame.fields.content = c, frame.fields._address = CONFIG_7; return this; }	// clear everything and set the address
	customer7_u *clr(void)		{ frame.fields.content = 0; return this; }										// just clear the bits, leaving the address intact
	customer7_u *reset()		{ frame.fields.content = get_register_default( CUST_R7 ); return this; }

} customer7;
typedef	customer7		config7;

//--------------------------------------
#define	CUST_R8				0x08
#define	CONFIG_8			CUST_R8
//--------------------------------------------------------------------------------------------------------------//
//	 DUT		  Register			  9		  8		  7		  6		  5		  4		  3		  2		  1		0	//
// ======= ======================= ======= ======= ======= ======= ======= ======= ======= ======= ======= ===	//
//	49106	8:Config 8						IHR13	IHR12	IHR11	IHR10	IHF13	IHF12	IHF11	IHF10	P	//
//	49107	8:Config 8						IHR13	IHR12	IHR11	IHR10	IHF13	IHF12	IHF11	IHF10	P	//
//--------------------------------------------------------------------------------------------------------------//
typedef union customer8_u
{
	struct bitFieldCom_s
	{						// CONFIG_8 bitmap...
		UWORD			:1;	//  [parity bit - LSB]
		UWORD	IHF1	:4;	//  High-side I1 falling current:	(0::15) * 5mA (?!) -or- -16mA
		UWORD	IHR1	:4;	//  High-side I1 rising current:	(0::15) * 5mA (?!) -or- +16mA
	} bcom;
	serialFrame	frame;		// standard packet/frame

	customer8_u()				{ init(0); }																	// instance initializer (consturctor)
	customer8_u(UWORD c)		{ init(c); }																	// instance initializer (consturctor)
	customer8_u *init(UWORD c)	{ frame.fields.content = c, frame.fields._address = CONFIG_8; return this; }	// clear everything and set the address
	customer8_u *clr(void)		{ frame.fields.content = 0; return this; }										// just clear the bits, leaving the address intact
	customer8_u *reset()		{ frame.fields.content = get_register_default( CUST_R8 ); return this; }

} customer8;
typedef	customer8		config8;

//--------------------------------------
#define	CUST_R9				0x09
#define	CONFIG_9			CUST_R9
//--------------------------------------------------------------------------------------------------------------//
//	 DUT		  Register			  9		  8		  7		  6		  5		  4		  3		  2		  1		0	//
// ======= ======================= ======= ======= ======= ======= ======= ======= ======= ======= ======= ===	//
//	49106	9:Config 9						IHR23	IHR22	IHR21	IHR20	IHF23	IHF22	IHF21	IHF20	P	//
//	49107	9:Config 9						IHR23	IHR22	IHR21	IHR20	IHF23	IHF22	IHF21	IHF20	P	//
//--------------------------------------------------------------------------------------------------------------//
typedef union customer9_u
{
	struct bitFieldCom_s
	{						// CONFIG_9 bitmap...
		UWORD			:1;	//  [parity bit - LSB]
		UWORD	IHF2	:4;	//  High-side I2 falling current:	(0::15) * 5mA (?!) -or- -16mA
		UWORD	IHR2	:4;	//  High-side I2 rising current:	(0::15) * 5mA (?!) -or- +16mA
	} bcom;
	serialFrame	frame;		// standard packet/frame

	customer9_u()				{ init(0); }																	// instance initializer (consturctor)
	customer9_u(UWORD c)		{ init(c); }																	// instance initializer (consturctor)
	customer9_u *init(UWORD c)	{ frame.fields.content = c, frame.fields._address = CONFIG_9; return this; }	// clear everything and set the address
	customer9_u *clr(void)		{ frame.fields.content = 0; return this; }										// just clear the bits, leaving the address intact
	customer9_u *reset()		{ frame.fields.content = get_register_default( CUST_R9 ); return this; }

} customer9;
typedef	customer9		config9;

//--------------------------------------
#define	CUST_R10			0x0A
#define	CONFIG_10			CUST_R10
//--------------------------------------------------------------------------------------------------------------//
//	 DUT		  Register			  9		  8		  7		  6		  5		  4		  3		  2		  1		0	//
// ======= ======================= ======= ======= ======= ======= ======= ======= ======= ======= ======= ===	//
//	49106	10:Config 10					TLR3	TLR2	TLR1	TLR0	TLF3	TLF2	TLF1	TLF0	P	//
//	49107	10:Config 10					TLR3	TLR2	TLR1	TLR0	TLF3	TLF2	TLF1	TLF0	P	//
//--------------------------------------------------------------------------------------------------------------//
typedef union customer10_u
{
	struct bitFieldCom_s
	{						// CONFIG_10 bitmap...
		UWORD			:1;	//  [parity bit - LSB]
		UWORD	TLF		:4;	//  Low-side I1 falling time:	(0::15) * 50nSec (?!) -or- ((0::15) * 16) + 60nSec
		UWORD	TLR		:4;	//  Low-side I1 rising time:	(0::15) * 50nSec (?!) -or- ((0::15) * 16) + 60nSec
	} bcom;
	serialFrame	frame;		// standard packet/frame

	customer10_u()				{ init(0); }																	// instance initializer (consturctor)
	customer10_u(UWORD c)		{ init(c); }																	// instance initializer (consturctor)
	customer10_u *init(UWORD c) { frame.fields.content = c, frame.fields._address = CONFIG_10; return this; }	// clear everything and set the address
	customer10_u *clr(void)		{ frame.fields.content = 0; return this; }										// just clear the bits, leaving the address intact
	customer10_u *reset()		{ frame.fields.content = get_register_default( CUST_R10 ); return this; }

} customer10;
typedef	customer10		config10;

//--------------------------------------
#define	CUST_R11			0x0B
#define	CONFIG_11			CUST_R11
//--------------------------------------------------------------------------------------------------------------//
//	 DUT		  Register			  9		  8		  7		  6		  5		  4		  3		  2		  1		0	//
// ======= ======================= ======= ======= ======= ======= ======= ======= ======= ======= ======= ===	//
//	49106	11:Config 11					ILR13	ILR12	ILR11	ILR10	ILF13	ILF12	ILF11	ILF10	P	//
//	49107	11:Config 11					ILR13	ILR12	ILR11	ILR10	ILF13	ILF12	ILF11	ILF10	P	//
//--------------------------------------------------------------------------------------------------------------//
typedef union customer11_u
{
	struct bitFieldCom_s
	{						// CONFIG_11 bitmap...
		UWORD			:1;	//  [parity bit - LSB]
		UWORD	ILF1	:4;	//  Low-side I1 falling current:	(0::15) * 5mA (?!) -or- -16mA
		UWORD	ILR1	:4;	//  Low-side I1 rising current:		(0::15) * 5mA (?!) -or- +16mA
	} bcom;
	serialFrame	frame;		// standard packet/frame

	customer11_u()				{ init(0); }																	// instance initializer (consturctor)
	customer11_u(UWORD c)		{ init(c); }																	// instance initializer (consturctor)
	customer11_u *init(UWORD c) { frame.fields.content = c, frame.fields._address = CONFIG_11; return this; }	// clear everything and set the address
	customer11_u *clr(void)		{ frame.fields.content = 0; return this; }										// just clear the bits, leaving the address intact
	customer11_u *reset()		{ frame.fields.content = get_register_default( CUST_R11 ); return this; }

} customer11;
typedef	customer11		config11;

//--------------------------------------
#define	CUST_R12			0x0C
#define	CONFIG_12			CUST_R12
//--------------------------------------------------------------------------------------------------------------//
//	 DUT		  Register			  9		  8		  7		  6		  5		  4		  3		  2		  1		0	//
// ======= ======================= ======= ======= ======= ======= ======= ======= ======= ======= ======= ===	//
//	49106	12:Config 12					ILR23	ILR22	ILR21	ILR20	ILF23	ILF22	ILF21	ILF20	P	//
//	49107	12:Config 12					ILR23	ILR22	ILR21	ILR20	ILF23	ILF22	ILF21	ILF20	P	//
//--------------------------------------------------------------------------------------------------------------//
typedef union customer12_u
{
	struct bitFieldCom_s
	{						// CONFIG_12 bitmap...
		UWORD			:1;	//  [parity bit - LSB]
		UWORD	ILF2	:4;	//  Low-side I2 falling current:	(0::15) * 5mA (?!) -or- -16mA
		UWORD	ILR2	:4;	//  Low-side I2 rising current:		(0::15) * 5mA (?!) -or- +16mA
	} bcom;
	serialFrame	frame;		// standard packet/frame

	customer12_u()				{ init(0); }																	// instance initializer (consturctor)
	customer12_u(UWORD c)		{ init(c); }																	// instance initializer (consturctor)
	customer12_u *init(UWORD c) { frame.fields.content = c, frame.fields._address = CONFIG_12; return this; }	// clear everything and set the address
	customer12_u *clr(void)		{ frame.fields.content = 0; return this; }										// just clear the bits, leaving the address intact
	customer12_u *reset()		{ frame.fields.content = get_register_default( CUST_R12 ); return this; }

} customer12;
typedef	customer12		config12;

//--------------------------------------
#define	CUST_R13			0x0D
#define	CONFIG_13			CUST_R13
//--------------------------------------------------------------------------------------------------------------//
//	 DUT		  Register			  9		  8		  7		  6		  5		  4		  3		  2		  1		0	//
// ======= ======================= ======= ======= ======= ======= ======= ======= ======= ======= ======= ===	//
//	49106	13:Config 13			S3C		S2C		S1C		WDC1	WDC0	QAT3	QAT2	QAT1	QAT0	P	//
//	49107	13:Config 13									WDC1	WDC0	QAT3	QAT2	QAT1	QAT0	P	//
//--------------------------------------------------------------------------------------------------------------//
typedef union customer13_u	//											+-------------------------------------------------------------+
{							//											|				QAT[3:0] Q&A watchdog timeout				  |
	struct bitFieldCom_s	//											+-----+-------+-------+---------+-----+------+------+---------+
	{						// CONFIG_13 bitmap...						| QAT |  Min  |  Max  | Default	| QAT | Min  |	Max | Default |
		UWORD			:1;	//  [parity bit - LSB]						+-----+-------+-------+---------+-----+------+------+---------+
		UWORD	QAT		:4;	//  Set Q & A watchdog time-out:			|  0  |	0.1ms | 0.2ms |	   D	|  8  |  6ms | 12ms |		  |
		UWORD	WDC		:2;	//  Number of retries for mis-refresh:		|  1  |	0.2ms |	0.4ms |			|  9  |  8ms | 16ms |		  |
	} bcom;					//											|  2  |	0.4ms |	0.8ms |			| 10  | 10ms | 20ms |		  |		+---------------------------------------+
							//											|  3  |	0.6ms |	1.2ms |			| 11  | 12ms | 24ms |		  |		|  WDC[1:0] WD failure count threshold	|
	struct bitField6_s		//											|  4  |	0.8ms |	1.6ms |			| 12  | 14ms | 28ms |		  |		+-------+---------------------+---------+
	{						// CONFIG_13 bitmap...						|  5  |	  1ms |	  2ms |			| 13  | 16ms | 32ms |		  |		|  WDC	| Watchdog Fail Count | Default |
		UWORD			:1;	//  [parity bit - LSB]						|  6  |	  2ms |	  4ms |			| 14  | 18ms | 36ms |		  |		+-------+---------------------+---------+
		UWORD			:6;	//  [common bits]							|  7  |	  4ms |	  8ms |			| 15  | 20ms | 40ms |		  |		|   0	|			0		  |	   D	|
		UWORD	S1C		:1;	//  Start sense-amp	1 offset calibration	+-----+-------+-------+---------+-----+------+------+---------+		|   1	|			1		  |			|
		UWORD	S2C		:1;	//  Start sense-amp	2 offset calibration																		|   2	|			3		  |			|
		UWORD	S3C		:1;	//  Start sense-amp	3 offset calibration																		|   3	|			7		  |			|
	} b6;					//																												+---------------------------------------+
	serialFrame	frame;		// standard packet/frame

	customer13_u()				{ init(0); }																	// instance initializer (consturctor)
	customer13_u(UWORD c)		{ init(c); }																	// instance initializer (consturctor)
	customer13_u *init(UWORD c) { frame.fields.content = c, frame.fields._address = CONFIG_13; return this; }	// clear everything and set the address
	customer13_u *clr(void)		{ frame.fields.content = 0; return this; }										// just clear the bits, leaving the address intact
	customer13_u *reset()		{ frame.fields.content = get_register_default( CUST_R13 ); return this; }

} customer13;
typedef	customer13		config13;

//--------------------------------------
#define	CUST_R14			0x0E
#define	CONFIG_14			CUST_R14
//--------------------------------------------------------------------------------------------------------------//
//	 DUT		  Register			  9		  8		  7		  6		  5		  4		  3		  2		  1		0	//
// ======= ======================= ======= ======= ======= ======= ======= ======= ======= ======= ======= ===	//
//	49106	14:Config 14			S3G2	S3G1	S3G0	S2G2	S2G1	S2G0	S1G2	S1G1	S1G0	P	//
//	49107	- N / A - 																							//
//--------------------------------------------------------------------------------------------------------------//
typedef union customer14_u
{
	struct bitField6_s
	{						// CONFIG_14 bitmap...
		UWORD			:1;	//  [parity bit - LSB]
		UWORD	S1G		:3;	//  Sense-amp 1 gain:	((0::7) * 2.5V/V) + 7.5V/V; defalt code 2: 12.5V/V
		UWORD	S2G		:3;	//  Sense-amp 2 gain:	((0::7) * 2.5V/V) + 7.5V/V; defalt code 2: 12.5V/V
		UWORD	S3G		:3;	//  Sense-amp 3 gain:	((0::7) * 2.5V/V) + 7.5V/V; defalt code 2: 12.5V/V
	} b6;
	serialFrame	frame;		// standard packet/frame

	customer14_u()				{ init(0); }																	// instance initializer (consturctor)
	customer14_u(UWORD c)		{ init(c); }																	// instance initializer (consturctor)
	customer14_u *init(UWORD c) { frame.fields.content = c, frame.fields._address = CONFIG_14; return this; }	// clear everything and set the address
	customer14_u *clr(void)		{ frame.fields.content = 0; return this; }										// just clear the bits, leaving the address intact
	customer14_u *reset()		{ frame.fields.content = get_register_default( CUST_R14 ); return this; }

} customer14;
typedef	customer14		config14;

//--------------------------------------
#define	CUST_R15			0x0F
#define	NVM_WRITE			CUST_R15
//--------------------------------------------------------------------------------------------------------------//
//	 DUT		  Register			  9		  8		  7		  6		  5		  4		  3		  2		  1		0	//
// ======= ======================= ======= ======= ======= ======= ======= ======= ======= ======= ======= ===	//
//	49106	15:NVM Write			SAV1	SAV0															P	//
//	49107	15:NVM Write			SAV1	SAV0															P	//
//--------------------------------------------------------------------------------------------------------------//
typedef union customer15_u
//
{
	struct bitFieldCom_s
	{						// NVM_WRITE bitmap...
		UWORD			:1;	//  [parity bit - LSB]
		UWORD			:7;	//  [undefined bits]
		UWORD	SAV		:2;	//  Write NVM Control:		* When SAV[1:0] are changed from [01] to [10], the present contents of registers 0 to 14,
	} bcom;					//							  excluding register 0 bit 9 (GTS), registers 18 to 19, 25 to 27 and 31 are written to NVM.
	serialFrame	frame;		// standard packet/frame	* When the NVM save has completed successfully, SAV[1:0] bits will be set to [01] and can be read
							//							  to verify completion of the write. If SAV[1:0] is reset to [00] the save has not completed successfully.
	customer15_u()				{ init(0); }																	// instance initializer (consturctor)
	customer15_u(UWORD c)		{ init(c); }																	// instance initializer (consturctor)
	customer15_u *init(UWORD c) { frame.fields.content = c, frame.fields._address = NVM_WRITE; return this; }	// clear everything and set the address
	customer15_u *clr(void)		{ frame.fields.content = 0; return this; }										// just clear the bits, leaving the address intact
	customer15_u *reset()		{ frame.fields.content = get_register_default( CUST_R15 ); return this; }

} customer15;
typedef	customer15	NVMwrite;

//--------------------------------------
#define	CUST_R16			0x10
#define	QnA_WD				CUST_R16
//--------------------------------------------------------------------------------------------------------------//
//	 DUT		  Register			  9		  8		  7		  6		  5		  4		  3		  2		  1		0	//
// ======= ======================= ======= ======= ======= ======= ======= ======= ======= ======= ======= ===	//
//	49106	16: Q&A Watchdog				QA7		QA6		QA5		QA4		QA3		QA2		QA1		QA0		P	//
//	49107	16: Q&A Watchdog				QA7		QA6		QA5		QA4		QA3		QA2		QA1		QA0		P	//
//--------------------------------------------------------------------------------------------------------------//
typedef union customer16_u	//							+-----------------------------------------------------------------------------------------------+
{							//							|									Q&A Watchdog look-up table									|
	struct bitFieldCom_s	//							+-----------------------+-----------------------+-----------------------+-----------------------+
	{						// QnA_WD bitmap...			| Address	Answer Code	| Address	Answer Code	| Address	Answer Code	| Address	Answer Code	|
		UWORD			:1;	//  [parity bit - LSB]		| [3:0]		[7:0]		| [3:0]		[7:0]		| [3:0]		[7:0]		| [3:0]		[7:0]		|
		UWORD	QA		:8;	//  Q & A watchdog control: +-----------------------+-----------------------+-----------------------+-----------------------+
	} bcom;					//							| 0x0		0xA5		| 0x4		0xFE		| 0x8		0xAD		| 0xC		0xC6		|
	serialFrame	frame;		// standard packet/frame	| 0x1		0x1D		| 0x5		0xF3		| 0x9		0x8F		| 0xD		0xCA		|
							//							| 0x2		0xD7		| 0x6		0x3E		| 0xA		0x2F		| 0xE		0x46		|
							//							| 0x3		0x6E		| 0x7		0xC4		| 0xB		0x09		| 0xF		0x10		|
							//							+-----------------------+-----------------------+-----------------------+-----------------------+
	customer16_u()				{ init(0); }																// instance initializer (consturctor)
	customer16_u(UWORD c)		{ init(c); }																// instance initializer (consturctor)
	customer16_u *init(UWORD c) { frame.fields.content = c, frame.fields._address = QnA_WD; return this; }	// clear everything and set the address
	customer16_u *clr(void)		{ frame.fields.content = 0; return this; }									// just clear the bits, leaving the address intact
	customer16_u *reset()		{ frame.fields.content = get_register_default( CUST_R16 ); return this; }

} customer16;
typedef	customer16	 QnA_WatchDog;

//--------------------------------------
#define	CUST_R17			0x11
#define	WD_MODE				CUST_R17
//--------------------------------------------------------------------------------------------------------------//
//	 DUT		  Register			  9		  8		  7		  6		  5		  4		  3		  2		  1		0	//
// ======= ======================= ======= ======= ======= ======= ======= ======= ======= ======= ======= ===	//
//	49106	17: WD Mode						WDM7	WDM6	WDM5	WDM4	WDM3	WDM2	WDM1	WDM0	P	//
//	49107	17: WD Mode						WDM7	WDM6	WDM5	WDM4	WDM3	WDM2	WDM1	WDM0	P	//
//--------------------------------------------------------------------------------------------------------------//
typedef union customer17_u	//							+---------------------------------------------------------------+	+-----------------------------------------------------------------+
{							//							|						Mode Change (Write)						|	|					Mode confirmation (Read back)				  |
	struct bitFieldCom_s	//							+---------------------------------------+-------+-------+-------+	+-----------+-------------------------------------------+---------+
	{						// WD_MODE bitmap...		| Mode									|  SEQ0	|  SEQ1	|  SEQ2 |	| WDM[7:0]	| Device Mode								| Default |
		UWORD			:1;	//  [parity bit - LSB]		+---------------------------------------+-------+-------+-------+	+-----------+-------------------------------------------+---------+
		UWORD	WDM		:8;	//  Watchdog control:		| Bridge Disable Mode					|  0xA0	|  0x23	|  0x61 |	| 0xAA		| Bridge Disable (Gate Drive Outputs Low)	|	 D	  |
	} bcom;					//							| Q&A Watchdog Active					|  0xA1	|  0x78	|  0x98 |	| 0x55		| Q&A Watchdog Active						|		  |
	serialFrame	frame;		// standard packet/frame	| Bridge Active & Q&A watchdog disabled	|  0xA2	|  0xCD	|  0x88 |	| 0xEE		| Q&A watchdog Inactive						|		  |
							//							+---------------------------------------+-------+-------+-------+	+-----------+-------------------------------------------+---------+
	customer17_u()				{ init(0); }																// instance initializer (consturctor)
	customer17_u(UWORD c)		{ init(c); }																// instance initializer (consturctor)
	customer17_u *init(UWORD c) { frame.fields.content = c, frame.fields._address = WD_MODE; return this; }	// clear everything and set the address
	customer17_u *clr(void)		{ frame.fields.content = 0; return this; }									// just clear the bits, leaving the address intact
	customer17_u *reset()		{ frame.fields.content = get_register_default( CUST_R17 ); return this; }

} customer17;
typedef	customer17	 WDmode;

//	+-------------------------------+
//	| For all SOF Command Registers	|
//	+-------+-----------------------+
//	|  xxx	| Stop On Fault			|
//	+-------+-----------------------+
//	|   0	| Disabled				|
//	|   1	| Enabled				|
//	+-------+-----------------------+
//
//--------------------------------------
#define	CUST_R18			0x12
#define	SOF_0				CUST_R18
//--------------------------------------------------------------------------------------------------------------//
//	 DUT		Register			  9		  8		  7		  6		  5		  4		  3		  2		  1		0	//
// ======= ======================= ======= ======= ======= ======= ======= ======= ======= ======= ======= ===	//
//	49106	18: Stop on Fault 0		FOT		FTW				FLSS	FCPU	FSE		FVDD	FVLO	FWD		P	//
//	49107	18: Stop on Fault 0		FOT		FTW		FEWD	FLSS	FCPU	FSE		FVLU	FVLO	FWD		P	//
//--------------------------------------------------------------------------------------------------------------//
typedef union customer18_u
{
	struct bitFieldCom_s	//									+-------------------+
	{						// SOF_0 bitmap...					|  Default/enabled?	|
		UWORD			:1;	//  [parity bit - LSB]				+-------------------+
		UWORD	FWD		:1;	//  Watchdog fault					|		  Y			|
		UWORD	FVLO	:1;	//  Logic over-voltage fault		|		  Y			|
		UWORD			:1;	//  [different on each]				|		   			|
		UWORD	FSE		:1;	//  Serial fault					|		  Y			|
		UWORD	FCPU	:1;	//  VCP under-voltage				|		  N			|
		UWORD	FLSS	:1;	//  LSS disconnect					|		  N			|
		UWORD			:1;	//  ['107 only]						|					|
		UWORD	FTW		:1;	//  Temperature Warning				|		  Y			|
		UWORD	FOT		:1;	//  Over-temp fault					|		  Y			|
	} bcom;					//									+-------------------+
	struct bitField6_s		//
	{						// SOF_0 bitmap...					+-------------------+
		UWORD			:1;	//  [parity bit - LSB]				|  Default/enabled?	|
		UWORD			:2;	//  [common bits]					+-------------------+
		UWORD	FVDD	:1;	//  VIO or VOOR out-of-range		|		  Y			|
	} b6;					//									+-------------------+
	struct bitField7_s		//
	{						// SOF_0 bitmap...					+-------------------+
		UWORD			:1;	//  [parity bit - LSB]				|  Default/enabled?	|
		UWORD			:2;	//  [common bits]					+-------------------+
		UWORD	FVLU	:1;	//  Logic I/O undervoltage			|		  Y			|
		UWORD			:3;	//  [common bits]					|		   			|
		UWORD	FEWD	:1;	//  ENABLE WD Timeout				|		  N			|
	} b7;					//									+-------------------+
	serialFrame	frame;		// standard packet/frame

	customer18_u()				{ init(0); }																// instance initializer (consturctor)
	customer18_u(UWORD c)		{ init(c); }																// instance initializer (consturctor)
	customer18_u *init(UWORD c) { frame.fields.content = c, frame.fields._address = SOF_0; return this; }	// clear everything and set the address
	customer18_u *clr(void)		{ frame.fields.content = 0; return this; }									// just clear the bits, leaving the address intact
	customer18_u *reset()		{ frame.fields.content = get_register_default( CUST_R18 ); return this; }

} customer18;
typedef	customer18	 SOFault0;

//--------------------------------------
#define	CUST_R19			0x13
#define	SOF_1				CUST_R19
//--------------------------------------------------------------------------------------------------------------//
//	 DUT		  Register			  9		  8		  7		  6		  5		  4		  3		  2		  1		0	//
// ======= ======================= ======= ======= ======= ======= ======= ======= ======= ======= ======= ===	//
//	49106	19: Stop on Fault 1		FOC				FDSO	FGSU	FVBU	FVRO	FVRU	FVSO	FVSU	P	//
//	49107	19: Stop on Fault 1				FBRG	FDSO	FGSU	FVBU	FVRO	FVRU	FVSO	FVSU	P	//
//--------------------------------------------------------------------------------------------------------------//
typedef union customer19_u
{
	struct bitFieldCom_s	//									+-------------------+
	{						// SOF_1 bitmap...					|  Default/enabled?	|
		UWORD			:1;	//  [parity bit - LSB]				+-------------------+
		UWORD	FVSU	:1;	//  VBB under-voltage fault			|		  Y			|
		UWORD	FVSO	:1;	//  VBB over-voltage fault			|		  Y			|
		UWORD	FVRU	:1;	//  VREG under-voltage fault		|		  Y			|
		UWORD	FVRO	:1;	//  VREG over-voltage fault			|		  Y			|
		UWORD	FVBU	:1;	//  Bootstrap under-voltage fault	|		  Y			|
		UWORD	FGSU	:1;	//  VGS under-voltage fault			|		  Y			|
		UWORD	FDSO	:1;	//  VDS over-voltage fault			|		  Y			|
	} bcom;					//									+-------------------+
	struct bitField6_s		//
	{						// SOF_1 bitmap...
		UWORD			:1;	//  [parity bit - LSB]				+-------------------+
		UWORD			:7;	//  [common bits]					|  Default/enabled?	|
		UWORD			:1;	//  ['107 only]						+-------------------+
		UWORD	FOC		:1;	//  Overcurrent fault				|		  Y			|
	} b6;					//									+-------------------+
	struct bitField7_s		//
	{						// SOF_1 bitmap...					+-------------------+
		UWORD			:1;	//  [parity bit - LSB]				|  Default/enabled?	|
		UWORD			:7;	//  [common bits]					+-------------------+
		UWORD	FBRG	:1;	//  VBRG undervoltage				|		  N			|
	} b7;					//									+-------------------+
	serialFrame	frame;		// standard packet/frame

	customer19_u()				{ init(0); }																// instance initializer (consturctor)
	customer19_u(UWORD c)		{ init(c); }																// instance initializer (consturctor)
	customer19_u *init(UWORD c) { frame.fields.content = c, frame.fields._address = SOF_1; return this; }	// clear everything and set the address
	customer19_u *clr(void)		{ frame.fields.content = 0; return this; }									// just clear the bits, leaving the address intact
	customer19_u *reset()		{ frame.fields.content = get_register_default( CUST_R19 ); return this; }

} customer19;
typedef	customer19	 SOFault1;

//	+-----------------------------------------+
//	|    For all Verify Command Registers	  |
//	+-------+-----------------------+---------+
//	|  Yxx	| Verification			| Default |
//	+-------+-----------------------+---------+
//	|   0	| Inactive				|    D	  |
//	|   1	| Active and Initiate	|		  |
//	+-------+-----------------------+---------+
//
//--------------------------------------
#define	CUST_R20			0x14
#define	VERIFY_COMMAND_0	CUST_R20
//--------------------------------------------------------------------------------------------------------------//
//	 DUT		  Register			  9		  8		  7		  6		  5		  4		  3		  2		  1		0	//
// ======= ======================= ======= ======= ======= ======= ======= ======= ======= ======= ======= ===	//
//	49106	20: Verify Command 0					YDO		YRO		YRU		YBU		YSO		YSU		YGU		P	//
//	49107	20: Verify Command 0					YDO		YRO		YRU		YBU		YSO		YSU		YGU		P	//
//--------------------------------------------------------------------------------------------------------------//
typedef union customer20_u
{
	struct bitFieldCom_s
	{						// VERIFY_COMMAND_0 bitmap...
		UWORD			:1;	//  [parity bit - LSB]
		UWORD	YGU		:1;	//  VGS under-voltage
		UWORD	YSU		:1;	//  VBB Supply under-voltage
		UWORD	YSO		:1;	//  VBB Supply over-voltage
		UWORD	YBU		:1;	//  Bootstrap cap under-voltage
		UWORD	YRU		:1;	//  VREG under-voltage
		UWORD	YRO		:1;	//  VREG over-voltage
		UWORD	YDO		:1;	//  VDS over-voltage
	} bcom;
	serialFrame	frame;		// standard packet/frame

	customer20_u()				{ init(0); }																			// instance initializer (consturctor)
	customer20_u(UWORD c)		{ init(c); }																			// instance initializer (consturctor)
	customer20_u *init(UWORD c) { frame.fields.content = c, frame.fields._address = VERIFY_COMMAND_0; return this; }	// clear everything and set the address
	customer20_u *clr(void)		{ frame.fields.content = 0; return this; }												// just clear the bits, leaving the address intact
	customer20_u *reset()		{ frame.fields.content = get_register_default( CUST_R20 ); return this; }

} customer20;
typedef	customer20	 verifyCmd0;

//--------------------------------------
#define	CUST_R21			0x15
#define	VERIFY_COMMAND_1	CUST_R21
//--------------------------------------------------------------------------------------------------------------//
//	 DUT		  Register			  9		  8		  7		  6		  5		  4		  3		  2		  1		0	//
// ======= ======================= ======= ======= ======= ======= ======= ======= ======= ======= ======= ===	//
//	49106	21: Verify Command 1	YPH		YPL		YOC		YLO		YOL		YPS1	YPS0	YSK		YSC		P	//
//	49107	21: Verify Command 1	YPH		YPL				YLO				YPS1	YPS0	YSK		YSC		P	//
//--------------------------------------------------------------------------------------------------------------//
typedef union customer21_u
{
	struct bitFieldCom_s	//														+---------------------------------------------------+
	{						// VERIFY_COMMAND_1 bitmap...							|			YPS[1:0] Phase diagnostic select		|
		UWORD			:1;	//  [parity bit - LSB]									+-------+-------+-------------------------+---------+
		UWORD	YSC		:1;	//  ISU (-410uA) source on phase selected by YPS *		| YPS1  | YPS0	|	Signal on DIAG output |	Default	|
		UWORD	YSK		:1;	//  ISD (2.5mA) sink on phase selected by YPS *			+-------+-------+-------------------------+---------+
		UWORD	YPS		:2;	//  Phase diagnostic select								|   0	|   0	|	Phase B Disconnect    |			|
		UWORD			:1;	//  ['106 only]											|   0	|   1	|	Phase A Disconnect    |			|
		UWORD	YLO		:1;	//  Logic input over-voltage							|   1	|   0	|	Phase C Disconnect    |			|
		UWORD			:1;	//  ['106 only]											|   1	|   1	|	Off-state open load * |	   D	|
		UWORD	YPL		:1;	//  Phase disconnect low-side							+-------+-------+-------------------------+---------+
		UWORD	YPH		:1;	//  Phase disconnect high-side								* ...when YPS=3 Phase B has a fixed 2.5mA sink
	} bcom;					//																 and the source current on phases A and C are
	struct bitField6_s		//																 common and set by YSC
	{						// VERIFY_COMMAND_1 bitmap...
		UWORD			:1;	//  [parity bit - LSB]
		UWORD			:4;	//  [common bits]
		UWORD	YOL		:1;	//  ON-state open-load
		UWORD			:1;	//  [common bits]
		UWORD	YOC		:1;	//  Over-current
	} b6;					//
	serialFrame	frame;		// standard packet/frame

	customer21_u()				{ init(0); }																			// instance initializer (consturctor)
	customer21_u(UWORD c)		{ init(c); }																			// instance initializer (consturctor)
	customer21_u *init(UWORD c) { frame.fields.content = c, frame.fields._address = VERIFY_COMMAND_1; return this; }	// clear everything and set the address
	customer21_u *clr(void)		{ frame.fields.content = 0; return this; }												// just clear the bits, leaving the address intact
	customer21_u *reset()		{ frame.fields.content = get_register_default( CUST_R21 ); return this; }

} customer21;
typedef	customer21	 verifyCmd1;

//--------------------------------------
#define	CUST_R22			0x16
#define	VERIFY_COMMAND_2	CUST_R22
//--------------------------------------------------------------------------------------------------------------//
//	 DUT		  Register			  9		  8		  7		  6		  5		  4		  3		  2		  1		0	//
// ======= ======================= ======= ======= ======= ======= ======= ======= ======= ======= ======= ===	//
//	49106	22: Verify Command 2	YTW		YOT				YLS		YCP		YIO		YIU		YMO		YMU		P	//
//	49107	22: Verify Command 2	YTW		YOT		YBR		YLS		YCP				YIU						P	//
//--------------------------------------------------------------------------------------------------------------//
typedef union customer22_u
{
	struct bitFieldCom_s
	{						// VERIFY_COMMAND_2 bitmap...
		UWORD			:1;	//  [parity bit - LSB]
		UWORD			:2;	//  ['106 only]
		UWORD	YIU		:1;	//  VIO undervoltage
		UWORD			:1;	//  ['106 only]
		UWORD	YCP		:1;	//  VCP undervoltage
		UWORD	YLS		:1;	//  LSS Disconnect
		UWORD			:1;	//  ['107 only]
		UWORD	YOT		:1;	//  Over temperature
		UWORD	YTW		:1;	//  Temperature warning
	} bcom;
	struct bitField6_s
	{						// VERIFY_COMMAND_2 bitmap...
		UWORD			:1;	//  [parity bit - LSB]
		UWORD	YMU		:1;	//  VOOR undervoltage
		UWORD	YMO		:1;	//  VOOR overvoltage
		UWORD			:1;	//  [common bits]
		UWORD	YIO		:1;	//  VIO overvoltage
	} b6;
	struct bitField7_s
	{						// VERIFY_COMMAND_2 bitmap...
		UWORD			:1;	//  [parity bit - LSB]
		UWORD			:2;	//  ['106 only]
		UWORD			:1;	//  [common bits]
		UWORD			:3;	//  ['106 only]
		UWORD	YBR		:1;	//  VBRG undervoltage
	} b7;
	serialFrame	frame;		// standard packet/frame

	customer22_u()				{ init(0); }																			// instance initializer (consturctor)
	customer22_u(UWORD c)		{ init(c); }																			// instance initializer (consturctor)
	customer22_u *init(UWORD c) { frame.fields.content = c, frame.fields._address = VERIFY_COMMAND_2; return this; }	// clear everything and set the address
	customer22_u *clr(void)		{ frame.fields.content = 0; return this; }												// just clear the bits, leaving the address intact
	customer22_u *reset()		{ frame.fields.content = get_register_default( CUST_R22 ); return this; }

} customer22;
typedef	customer22	 verifyCmd2;

//		+---------------------------------------+
//		|   For both Verify Result Registers	|
//		+-------+---------------------+---------+
//		|  xxx	| Verification Result | Default	|
//		+-------+---------------------+---------+
//		|   0	| Not detected		  |    D	|
//		|   1	| Detected			  |			|
//		+-------+---------------------+---------+
//
//--------------------------------------
#define	CUST_R23			0x17
#define	VERIFY_RESULT_0		CUST_R23
//--------------------------------------------------------------------------------------------------------------//
//	 DUT		  Register			  9		  8		  7		  6		  5		  4		  3		  2		  1		0	//
// ======= ======================= ======= ======= ======= ======= ======= ======= ======= ======= ======= ===	//
//	49106	23: Verify Result 0		PCD		PBD		PAD		QAE		QTO				LCD		LBD		LAD		P	//
//	49107	23: Verify Result 0		PCD		PBD		PAD		QAE		QTO		ETO		LCD		LBD		LAD		P	//
//--------------------------------------------------------------------------------------------------------------//
typedef union customer23_u
{
	#undef LAD	// defined in GPIB500d.h as a GPIB state
	struct bitFieldCom_s
	{						// VERIFY_RESULT_0 bitmap...
		UWORD			:1;	//  [parity bit - LSB]
		UWORD	LAD		:1;	//  LSSA disconnect
		UWORD	LBD		:1;	//  LSSB disconnect
		UWORD	LCD		:1;	//  LSSC disconnect
		UWORD			:1;	//  ['107 only]
		UWORD	QTO		:1;	//  Q&A watchdog Timeout
		UWORD	QAE		:1;	//  Q&A watchdog Answer error
		UWORD	PAD		:1;	//  Phase A disconnect
		UWORD	PBD		:1;	//  Phase B disconnect
		UWORD	PCD		:1;	//  Phase C disconnect
	} bcom;
	struct bitField7_s
	{						// VERIFY_RESULT_0 bitmap...
		UWORD			:1;	//  [parity bit - LSB]
		UWORD			:3;	//  [common bits]
		UWORD	ETO		:1;	//  ENABLE watchdog timeout
	} b7;
	serialFrame	frame;		// standard packet/frame

	customer23_u()				{ init(0); }																		// instance initializer (consturctor)
	customer23_u(UWORD c)		{ init(c); }																		// instance initializer (consturctor)
	customer23_u *init(UWORD c) { frame.fields.content = c, frame.fields._address = VERIFY_RESULT_0; return this; }	// clear everything and set the address
	customer23_u *clr(void)		{ frame.fields.content = 0; return this; }											// just clear the bits, leaving the address intact
	customer23_u *reset()		{ frame.fields.content = get_register_default( CUST_R23 ); return this; }

} customer23;
typedef	customer23	 verifyRslt0;				// READ-ONLY

//--------------------------------------
#define	CUST_R24			0x18
#define	VERIFY_RESULT_1		CUST_R24
//--------------------------------------------------------------------------------------------------------------//
//	 DUT		  Register			  9		  8		  7		  6		  5		  4		  3		  2		  1		0	//
// ======= ======================= ======= ======= ======= ======= ======= ======= ======= ======= ======= ===	//
//	49106	24: Verify Result 1						GDO		SCS		SBS		SAS		S3D		S2D		S1D		P	//
//	49107	24: Verify Result 1						GDO		SCS		SBS		SAS								P	//
//--------------------------------------------------------------------------------------------------------------//
typedef union customer24_u
{
	struct bitFieldCom_s
	{						// VERIFY_RESULT_1 bitmap...
		UWORD			:1;	//  [parity bit - LSB]
		UWORD			:3;	//  ['106 only]
		UWORD	SAS		:1;	//  Phase A state
		UWORD	SBS		:1;	//  Phase B state
		UWORD	SCS		:1;	//  Phase C state
		UWORD	GDO		:1;	//  All gate drives off
	} bcom;
	struct bitField6_s
	{						// VERIFY_RESULT_1 bitmap...
		UWORD			:1;	//  [parity bit - LSB]
		UWORD	S1D		:1;	//  Sense amp 1 disconnect
		UWORD	S2D		:1;	//  Sense amp 2 disconnect
		UWORD	S3D		:1;	//  Sense amp 3 disconnect
	} b6;
	serialFrame	frame;		// standard packet/frame

	customer24_u()				{ init(0); }																		// instance initializer (consturctor)
	customer24_u(UWORD c)		{ init(c); }																		// instance initializer (consturctor)
	customer24_u *init(UWORD c) { frame.fields.content = c, frame.fields._address = VERIFY_RESULT_1; return this; }	// clear everything and set the address
	customer24_u *clr(void)		{ frame.fields.content = 0; return this; }											// just clear the bits, leaving the address intact
	customer24_u *reset()		{ frame.fields.content = get_register_default( CUST_R24 ); return this; }

} customer24;
typedef	customer24	 verifyRslt1;				// READ-ONLY

//		+---------------------------------------------+
//		|			For all Mask Registers			  |
//		+-------+---------------------------+---------+
//		|  xxx	| Fault mask				| Default |
//		+-------+---------------------------+---------+
//		|   0	| Fault detection permitted	|	 D	  |
//		|   1	| Fault detection disabled	|		  |
//		+-------+---------------------------+---------+
//
//--------------------------------------
#define	CUST_R25			0x19
#define	MASK_0				CUST_R25
//--------------------------------------------------------------------------------------------------------------//
//	 DUT		  Register			  9		  8		  7		  6		  5		  4		  3		  2		  1		0	//
// ======= ======================= ======= ======= ======= ======= ======= ======= ======= ======= ======= ===	//
//	49106	25: Mask 0				VCPU	VDU		VDO		CHU		CLU		BHU		BLU		AHU		ALU		P	//
//	49107	25: Mask 0				VCPU	VLU				CHU		CLU		BHU		BLU		AHU		ALU		P	//
//--------------------------------------------------------------------------------------------------------------//
typedef union customer25_u
{
	#undef BLU	// defined in TestMain.h as a color
	struct bitFieldCom_s
	{						// MASK_0 bitmap...
		UWORD			:1;	//  [parity bit - LSB]
		UWORD	ALU		:1;	//  Phase A low-side VGS undervoltage
		UWORD	AHU		:1;	//  Phase A high-side VGS undervoltage
		UWORD	BLU		:1;	//  Phase B low-side VGS undervoltage
		UWORD	BHU		:1;	//  Phase B high-side VGS undervoltage
		UWORD	CLU		:1;	//  Phase C low-side VGS undervoltage
		UWORD	CHU		:1;	//  Phase C high-side VGS undervoltage
		UWORD			:1;	//  ['106 only]
		UWORD			:1;	//  [diff bits]
		UWORD	VCPU	:1;	//  VCP undervoltage
	} bcom;
	struct bitField6_s
	{						// MASK_0 bitmap...
		UWORD			:1;	//  [parity bit - LSB]
		UWORD			:6;	//  [common bits]
		UWORD	VDO		:1;	//  VIO or VOOR overvoltage
		UWORD	VDU		:1;	//  VIO or VOOR undervoltage
	} b6;
	struct bitField7_s
	{						// MASK_0 bitmap...
		UWORD			:1;	//  [parity bit - LSB]
		UWORD			:6;	//  [common bits]
		UWORD			:1;	//  ['106 only]
		UWORD	VLU		:1;	//  Logic I/O undervoltage
	} b7;
	serialFrame	frame;		// standard packet/frame

	customer25_u()				{ init(0); }																// instance initializer (consturctor)
	customer25_u(UWORD c)		{ init(c); }																// instance initializer (consturctor)
	customer25_u *init(UWORD c) { frame.fields.content = c, frame.fields._address = MASK_0; return this; }	// clear everything and set the address
	customer25_u *clr(void)		{ frame.fields.content = 0; return this; }									// just clear the bits, leaving the address intact
	customer25_u *reset()		{ frame.fields.content = get_register_default( CUST_R25 ); return this; }

} customer25;
typedef	customer25	 Mask0;

//--------------------------------------
#define	CUST_R26			0x1A
#define	MASK_1				CUST_R26
//--------------------------------------------------------------------------------------------------------------//
//	 DUT		  Register			  9		  8		  7		  6		  5		  4		  3		  2		  1		0	//
// ======= ======================= ======= ======= ======= ======= ======= ======= ======= ======= ======= ===	//
//	49106	26: Mask 1				VRO		VRU				CHO		CLO		BHO		BLO		AHO		ALO		P	//
//	49107	26: Mask 1				VRO		VRU		VBR		CHO		CLO		BHO		BLO		AHO		ALO		P	//
//--------------------------------------------------------------------------------------------------------------//
typedef union customer26_u
{
	struct bitFieldCom_s
	{						// MASK_1 bitmap...
		UWORD			:1;	//  [parity bit - LSB]
		UWORD	ALO		:1;	//  Phase A low-side VDS overvoltage
		UWORD	AHO		:1;	//  Phase A high-side VDS overvoltage
		UWORD	BLO		:1;	//  Phase B low-side VDS overvoltage
		UWORD	BHO		:1;	//  Phase B high-side VDS overvoltage
		UWORD	CLO		:1;	//  Phase C low-side VDS overvoltage
		UWORD	CHO		:1;	//  Phase C high-side VDS overvoltage
		UWORD			:1;	//  ['107 only]
		UWORD	VRU		:1;	//  VREG Undervoltage
		UWORD	VRO		:1;	//  VREG Overvoltage
	} bcom;
	struct bitField7_s
	{						// MASK_1 bitmap...
		UWORD			:1;	//  [parity bit - LSB]
		UWORD			:6;	//  [common bits]
		UWORD	VBR		:1;	//  VBRG undervoltage
	} b7;
	serialFrame	frame;		// standard packet/frame

	customer26_u()				{ init(0); }																// instance initializer (consturctor)
	customer26_u(UWORD c)		{ init(c); }																// instance initializer (consturctor)
	customer26_u *init(UWORD c) { frame.fields.content = c, frame.fields._address = MASK_1; return this; }	// clear everything and set the address
	customer26_u *clr(void)		{ frame.fields.content = 0; return this; }									// just clear the bits, leaving the address intact
	customer26_u *reset()		{ frame.fields.content = get_register_default( CUST_R26 ); return this; }

} customer26;
typedef	customer26	 Mask1;

//--------------------------------------
#define	CUST_R27			0x1B
#define	MASK_2				CUST_R27
//--------------------------------------------------------------------------------------------------------------//
//	 DUT		  Register			  9		  8		  7		  6		  5		  4		  3		  2		  1		0	//
// ======= ======================= ======= ======= ======= ======= ======= ======= ======= ======= ======= ===	//
//	49106	27: Mask 2				VS		VLO		BSU		TW						LCD		LBD		LAD		P	//
//	49107	27: Mask 2				VS		VLO		BSU		TW						LCD		LBD		LAD		P	//
//--------------------------------------------------------------------------------------------------------------//
typedef union customer27_u
{
	struct bitFieldCom_s
	{						// MASK_2 bitmap...
		UWORD			:1;	//  [parity bit - LSB]
		UWORD	LAD		:1;	//  Phase A LSS disconnect
		UWORD	LBD		:1;	//  Phase B LSS disconnect
		UWORD	LCD		:1;	//  Phase C LSS disconnect
		UWORD			:2;	//  [undefined bits]
		UWORD	TW		:1;	//  Temperature Warning
		UWORD	BSU		:1;	//  Bootstrap Undervoltage
		UWORD	VLO		:1;	//  Logic Overvoltage
		UWORD	VS		:1;	//  VBB out of range
	} bcom;
	serialFrame	frame;		// standard packet/frame

	customer27_u()				{ init(0); }																// instance initializer (consturctor)
	customer27_u(UWORD c)		{ init(c); }																// instance initializer (consturctor)
	customer27_u *init(UWORD c) { frame.fields.content = c, frame.fields._address = MASK_2; return this; }	// clear everything and set the address
	customer27_u *clr(void)		{ frame.fields.content = 0; return this; }									// just clear the bits, leaving the address intact
	customer27_u *reset()		{ frame.fields.content = get_register_default( CUST_R27 ); return this; }

} customer27;
typedef	customer27	 Mask2;

//	+-------------------------------+
//	| For all Diagnostic Registers	|
//	+-------+-----------------------+
//	| xxx	| Status				|
//	+-------+-----------------------+
//	|  0	| No fault detected		|
//	|  1	| Fault detected		|
//	+-------+-----------------------+
//
//--------------------------------------
#define	CUST_R28			0x1C
#define	DIAG_0				CUST_R28
//--------------------------------------------------------------------------------------------------------------//
//	 DUT		  Register			  9		  8		  7		  6		  5		  4		  3		  2		  1		0	//
// ======= ======================= ======= ======= ======= ======= ======= ======= ======= ======= ======= ===	//
//	49106	28: Diag 0				VCPU	VDU		VDO		CHU		CLU		BHU		BLU		AHU		ALU		P	//
//	49107	28: Diag 0				VCPU					CHU		CLU		BHU		BLU		AHU		ALU		P	//
//--------------------------------------------------------------------------------------------------------------//
typedef union customer28_u
{
	struct bitFieldCom_s
	{						// DIAG_0 bitmap...
		UWORD			:1;	//  [parity bit - LSB]
		UWORD	ALU		:1;	//  Phase A low-side VGS undervoltage
		UWORD	AHU		:1;	//  Phase A high-side VGS undervoltage
		UWORD	BLU		:1;	//  Phase B low-side VGS undervoltage
		UWORD	BHU		:1;	//  Phase B high-side VGS undervoltage
		UWORD	CLU		:1;	//  Phase C low-side VGS undervoltage
		UWORD	CHU		:1;	//  Phase C high-side VGS undervoltage
		UWORD			:2;	//  ['106 only]
		UWORD	VCPU	:1;	//  VCP undervoltage
	} bcom;
	struct bitField6_s
	{						// DIAG_0 bitmap...
		UWORD			:1;	//  [parity bit - LSB]
		UWORD			:6;	//  [common bits]
		UWORD	VDO		:1;	//  VIO or VOOR overvoltage
		UWORD	VDU		:1;	//  VIO or VOOR undervoltage
	} b6;
	serialFrame	frame;		// standard packet/frame

	customer28_u()				{ init(0); }																// instance initializer (consturctor)
	customer28_u(UWORD c)		{ init(c); }																// instance initializer (consturctor)
	customer28_u *init(UWORD c) { frame.fields.content = c, frame.fields._address = DIAG_0; return this; }	// clear everything and set the address
	customer28_u *clr(void)		{ frame.fields.content = 0; return this; }									// just clear the bits, leaving the address intact
	customer28_u *reset()		{ frame.fields.content = get_register_default( CUST_R28 ); return this; }

} customer28;
typedef	customer28	 Diag0;					// READ-ONLY

//--------------------------------------
#define	CUST_R29			0x1D
#define	DIAG_1				CUST_R29
//--------------------------------------------------------------------------------------------------------------//
//	 DUT		  Register			  9		  8		  7		  6		  5		  4		  3		  2		  1		0	//
// ======= ======================= ======= ======= ======= ======= ======= ======= ======= ======= ======= ===	//
//	49106	29: Diag 1				VRO		VRU				CHO		CLO		BHO		BLO		AHO		ALO		P	//
//	49107	29: Diag 1				VRO		VRU		VBR		CHO		CLO		BHO		BLO		AHO		ALO		P	//
//--------------------------------------------------------------------------------------------------------------//
typedef union customer29_u
{
	struct bitFieldCom_s
	{						// DIAG_1 bitmap...
		UWORD			:1;	//  [parity bit - LSB]
		UWORD	ALO		:1;	//  Phase A low-side VDS overvoltage
		UWORD	AHO		:1;	//  Phase A high-side VDS overvoltage
		UWORD	BLO		:1;	//  Phase B low-side VDS overvoltage
		UWORD	BHO		:1;	//  Phase B high-side VDS overvoltage
		UWORD	CLO		:1;	//  Phase C low-side VDS overvoltage
		UWORD	CHO		:1;	//  Phase C high-side VDS overvoltage
		UWORD			:1;	//  [undefined bits]
		UWORD	VRU		:1;	//  VREG Undervoltage
		UWORD	VRO		:1;	//  VREG Overvoltage
	} bcom;
	struct bitField7_s
	{						// DIAG_1 bitmap...
		UWORD			:1;	//  [parity bit - LSB]
		UWORD			:6;	//  [common bits]
		UWORD	VBR		:1;	//  VBRG undervoltage
	} b7;
	serialFrame	frame;		// standard packet/frame

	customer29_u()				{ init(0); }																// instance initializer (consturctor)
	customer29_u(UWORD c)		{ init(c); }																// instance initializer (consturctor)
	customer29_u *init(UWORD c) { frame.fields.content = c, frame.fields._address = DIAG_1; return this; }	// clear everything and set the address
	customer29_u *clr(void)		{ frame.fields.content = 0; return this; }									// just clear the bits, leaving the address intact
	customer29_u *reset()		{ frame.fields.content = get_register_default( CUST_R29 ); return this; }

} customer29;
typedef	customer29	 Diag1;					// READ-ONLY

//--------------------------------------
#define	CUST_R30			0x1E
#define	DIAG_2				CUST_R30
//--------------------------------------------------------------------------------------------------------------//
//	 DUT		  Register			  9		  8		  7		  6		  5		  4		  3		  2		  1		0	//
// ======= ======================= ======= ======= ======= ======= ======= ======= ======= ======= ======= ===	//
//	49106	30: Diag 2				VC		VB		VA		VSO		VSU		OC3		OC2		OC1		OL		P	//
//	49107	30: Diag 2				VC		VB		VA		VSO		VSU								OL		P	//
//--------------------------------------------------------------------------------------------------------------//
typedef union customer30_u
{
	struct bitFieldCom_s
	{						// DIAG_2 bitmap...
		UWORD			:1;	//  [parity bit - LSB]
		UWORD	OL		:1;	//  Open load
		UWORD			:3;	//  ['106 only]
		UWORD	VSU		:1;	//  VBB Undervoltage
		UWORD	VSO		:1;	//  VBB Overvoltage
		UWORD	VA		:1;	//  Phase A bootstrap undervoltage
		UWORD	VB		:1;	//  Phase B bootstrap undervoltage
		UWORD	VC		:1;	//  Phase C bootstrap undervoltage
	} bcom;
	struct bitField6_s
	{						// DIAG_2 bitmap...
		UWORD			:1;	//  [parity bit - LSB]
		UWORD			:1;	//  [common bits]
		UWORD	OC1		:1;	//  Overcurrent on sense amp 1
		UWORD	OC2		:1;	//  Overcurrent on sense amp 2
		UWORD	OC3		:1;	//  Overcurrent on sense amp 3
	} b6;
	serialFrame	frame;		// standard packet/frame

	customer30_u()				{ init(0); }																// instance initializer (consturctor)
	customer30_u(UWORD c)		{ init(c); }																// instance initializer (consturctor)
	customer30_u *init(UWORD c) { frame.fields.content = c, frame.fields._address = DIAG_2; return this; }	// clear everything and set the address
	customer30_u *clr(void)		{ frame.fields.content = 0; return this; }									// just clear the bits, leaving the address intact
	customer30_u *reset()		{ frame.fields.content = get_register_default( CUST_R30 ); return this; }

} customer30;
typedef	customer30	 Diag2;					// READ-ONLY

//		+-----------------------------------------+
//		|		  DSR Disable Serial Reset		  |
//		+-------+-----------------------+---------+
//		|  DSR	| Reset on serial read	| Default |
//		+-------+-----------------------+---------+
//		|   0	| Enabled				|	 D	  |
//		|   1	| Disabled				|		  |
//		+-------+-----------------------+---------+
//
//--------------------------------------
#define	CUST_R31			0x1F
#define	CONTROL				CUST_R31
//--------------------------------------------------------------------------------------------------------------//
//	 DUT		  Register			  9		  8		  7		  6		  5		  4		  3		  2		  1		0	//
// ======= ======================= ======= ======= ======= ======= ======= ======= ======= ======= ======= ===	//
//	49106	31: Control				DG1		DG0		DSR		CH		CL		BH		BL		AH		AL		P	//
//	49107	31: Control				DG1		DG0		DSR		CH		CL		BH		BL		AH		AL		P	//
//--------------------------------------------------------------------------------------------------------------//
typedef union customer31_u
{
	struct bitFieldCom_s
	{						// CONTROL bitmap...				+---------------------------------------------------+
		UWORD			:1;	//  [parity bit - LSB]				|     DG[1:0] Select signal routed to DIAG			|
		UWORD	AL		:1;	//  Phase A, Low-side gate drive	+-------+-------+-------------------------+---------+
		UWORD	AH		:1;	//  Phase A, High-side gate drive	|  DG1	|  DG0	|	Signal on DIAG output |	Default	|
		UWORD	BL		:1;	//  Phase B, Low-side gate drive	+-------+-------+-------------------------+---------+
		UWORD	BH		:1;	//  Phase B, High-side gate drive	|   0	|	0	|	Fault – low true	  |	   D	|
		UWORD	CL		:1;	//  Phase C, Low-side gate drive	|   0	|	1	|	Pulse Fault			  |			|
		UWORD	CH		:1;	//  Phase C, High-side gate drive	|   1	|	0	|	Temperature			  |			|
		UWORD	DSR		:1;	//  Disable Serial Reset			|   1	|	1	|	Clock				  |			|
		UWORD	DG		:2;	//  Select signal routed to DIAG	+-------+-------+-------------------------+---------+
	} bcom;
	serialFrame	frame;		// standard packet/frame

	customer31_u()				{ init(0); }																// instance initializer (consturctor)
	customer31_u(UWORD c)		{ init(c); }																// instance initializer (consturctor)
	customer31_u *init(UWORD c) { frame.fields.content = c, frame.fields._address = CONTROL; return this; }	// clear everything and set the address
	customer31_u *clr(void)		{ frame.fields.content = 0; return this; }									// just clear the bits, leaving the address intact
	customer31_u *reset()		{ frame.fields.content = get_register_default( CUST_R31 ); return this; }

} customer31;
typedef	customer31	 Cntrl;


//		+-------+-------------------+
//		|  xxx	| Status			|
//		+-------+-------------------+
//		|   0	| No fault detected	|
//		|   1	| Fault detected	|
//		+-------+-------------------+
//
//--------------------------------------
#define	CUST_R255			0xFF	//this address doesn't actually exist, it tells the function to set the write bit high, which reads the serial register
#define	STATUS				CUST_R255
//--------------------------------------------------------------------------------------------------------------------------------------//
//	 DUT		Register			15	14	13	12	11	10	9		8		7		6		5		4		3		2		1		0	//
// ======= ======================= === === === === === === ======= ======= ======= ======= ======= ======= ======= ======= ======= ===	//
//	49106	Status					FF	POR	SE	EE	OT	TW	VS		VLO		WD		VR		VD		LDF		BSU		GSU		DSO		P	//
//	49107	Status					FF	POR	SE	EE	OT	TW	VS		VLO		WD		VR		VLU		LDF		BSU		GSU		DSO		P	//
//--------------------------------------------------------------------------------------------------------------------------------------//
typedef union customer255_u
{							//										+---------------------------------------------------+
	struct bitFieldCom_s	//										|			  Status Register Bit Mapping			|
	{						// STATUS bitmap...						+---------------+-----------------------------------+
		UWORD			:1;	//  [parity bit - LSB]					|    Status		| 									|
		UWORD	DSO		:1;	//  VDS overvoltage						| Register Bit	| Related Diagnostic Register Bits	|
		UWORD	GSU		:1;	//  VGS undervoltage					+---------------+-----------------------------------+
		UWORD	BSU		:1;	//  Bootstrap undervoltage				|	  DSO		|	AHO, ALO, BHO, BLO, CHO, CLO	|
		UWORD	LDF		:1;	//  Load fault							|	  GSU		|	AHU, ALU, BHU, BLU, CHU, CLU	|
		UWORD			:1;	//  [diff bits]							|	  BSU		|	VA, VB, VC						|
		UWORD	VR		:1;	//  Regulator voltage out of range		|	  LDF		|	OC1, OC2, OC3, OL				|
		UWORD	WD		:1;	//  Watchdog error						|	   VR		|	VRU, VRO, VCPU					|
		UWORD	VLO		:1;	//  Logic overvoltage					|	   WD		|	QTO, QAE						|
		UWORD	VS		:1;	//  VBB out of range					|	  VLO		|	None							|
		UWORD	TW		:1;	//  High temperature warning			|	   VS		|	VSU, VSO						|
		UWORD	OT		:1;	//  Over temperature					|	   TW		|	None							|
		UWORD	EE		:1;	//  EEPROM fault						|	   OT		|	None							|
		UWORD	SE		:1;	//  Serial Error						|	   EE		|	None							|
		UWORD	POR		:1;	//  Power-on-reset						|	   SE		|	None							|
		UWORD	FF		:1;	//  Status register flag				|	  POR		|	None							|
	} bcom;					//										|	   FF		|	None							|
	struct bitField6_s		//										+---------------+-----------------------------------+
	{						// STATUS bitmap...					+---------------+-----------------------------------+
		UWORD			:1;	//  [parity bit - LSB]				| Register Bit	| Related Diagnostic Register Bits	|
		UWORD			:4;	//  [common bits]					+---------------+-----------------------------------+
		UWORD	VD		:1;	//  VIO or VOOR out of range		|	   VD		|	VDU, VDO						|
	} b6;					//									+---------------+-----------------------------------+
	struct bitField7_s		//
	{						// STATUS bitmap...						+---------------+-----------------------------------+
		UWORD			:1;	//  [parity bit - LSB]					| Register Bit	| Related Diagnostic Register Bits	|
		UWORD			:4;	//  VDS overvoltage						+---------------+-----------------------------------+
		UWORD	VLU		:1;	//  Logic I/O regulator undervoltage	|	  VLU		|	None							|
	} b7;					//										+---------------+-----------------------------------+
	serialFrame	frame;		// standard packet/frame

	customer255_u()				 { init(0); }																// instance initializer (consturctor)
	customer255_u(UWORD c)		 { init(c); }																// instance initializer (consturctor)
	customer255_u *init(UWORD c) { frame.fields.content = c, frame.fields._address = STATUS; return this; }	// clear everything and set the address
	customer255_u *clr(void)	 { frame.fields.content = 0; return this; }									// just clear the bits, leaving the address intact
	customer255_u *reset()		 { frame.fields.content = get_register_default( STATUS ); return this; }															// no mirror for read-only register

} customer255;
typedef	customer255	 Status;

///////
class CCustomerRegs
{
public:
	CCustomerRegs()	{ init(); }
   ~CCustomerRegs()	{ init(); }

	CCustomerRegs *init(void) 				// clear the shadow memory for the registers; init addresses
	{
		config0.init(0);					// customer0
		config1.init(0);					// customer1
		config2.init(0);					// customer2
		config3.init(0);					// customer3
		config4.init(0);					// customer4
		config5.init(0);					// customer5
		config6.init(0);					// customer6
		config7.init(0);					// customer7
		config8.init(0);					// customer8
		config9.init(0);					// customer9
		config10.init(0);					// customer10
		config11.init(0);					// customer11
		config12.init(0);					// customer12
		config13.init(0);					// customer13
		config14.init(0);					// customer14
		NVMwrite.init(0);					// customer15
		QnA_WatchDog.init(0);				// customer16
		WDmode.init(0);						// customer17
		SOFault0.init(0);					// customer18
		SOFault1.init(0);					// customer19
		verifyCmd0.init(0);					// customer20
		verifyCmd1.init(0);					// customer21
		verifyCmd2.init(0);					// customer22
		verifyRslt0.init(0);				// customer23
		verifyRslt1.init(0);				// customer24
		Mask0.init(0);						// customer25
		Mask1.init(0);						// customer26
		Mask2.init(0);						// customer27
		Diag0.init(0);						// customer28
		Diag1.init(0);						// customer29
		Diag2.init(0);						// customer30
		Cntrl.init(0);						// customer31
		Status.init(0);						// customer255
		return this;
	}

	CCustomerRegs *clr(void) 				// clear the content in the shadow memory
	{
		config0.clr();						// customer0
		config1.clr();						// customer1
		config2.clr();						// customer2
		config3.clr();						// customer3
		config4.clr();						// customer4
		config5.clr();						// customer5
		config6.clr();						// customer6
		config7.clr();						// customer7
		config8.clr();						// customer8
		config9.clr();						// customer9
		config10.clr();						// customer10
		config11.clr();						// customer11
		config12.clr();						// customer12
		config13.clr();						// customer13
		config14.clr();						// customer14
		NVMwrite.clr();						// customer15
		QnA_WatchDog.clr();					// customer16
		WDmode.clr();						// customer17
		SOFault0.clr();						// customer18
		SOFault1.clr();						// customer19
		verifyCmd0.clr();					// customer20
		verifyCmd1.clr();					// customer21
		verifyCmd2.clr();					// customer22
		verifyRslt0.clr();					// customer23
		verifyRslt1.clr();					// customer24
		Mask0.clr();						// customer25
		Mask1.clr();						// customer26
		Mask2.clr();						// customer27
		Diag0.clr();						// customer28
		Diag1.clr();						// customer29
		Diag2.clr();						// customer30
		Cntrl.clr();						// customer31
		Status.clr();						// customer255
		return this;
	}

	CCustomerRegs *reset(void)
	{
		config0.reset();					// customer0
		config1.reset();					// customer1
		config2.reset();					// customer2
		config3.reset();					// customer3
		config4.reset();					// customer4
		config5.reset();					// customer5
		config6.reset();					// customer6
		config7.reset();					// customer7
		config8.reset();					// customer8
		config9.reset();					// customer9
		config10.reset();					// customer10
		config11.reset();					// customer11
		config12.reset();					// customer12
		config13.reset();					// customer13
		config14.reset();					// customer14
		NVMwrite.reset();					// customer15
		QnA_WatchDog.reset();				// customer16
		WDmode.reset();						// customer17
		SOFault0.reset();					// customer18
		SOFault1.reset();					// customer19
		verifyCmd0.reset();					// customer20
		verifyCmd1.reset();					// customer21
		verifyCmd2.reset();					// customer22
		verifyRslt0.reset();				// customer23
		verifyRslt1.reset();				// customer24
		Mask0.reset();						// customer25
		Mask1.reset();						// customer26
		Mask2.reset();						// customer27
		Diag0.reset();						// customer28
		Diag1.reset();						// customer29
		Diag2.reset();						// customer30
		Cntrl.reset();						// customer31
		Status.reset();						// status
		return this;
	}


//------------------------------------------
// Shadow memory for customer registers
public:
	customer0		config0;
	customer1		config1;
	customer2		config2;
	customer3		config3;
	customer4		config4;
	customer5		config5;
	customer6		config6;
	customer7		config7;
	customer8		config8;
	customer9		config9;
	customer10		config10;
	customer11		config11;
	customer12		config12;
	customer13		config13;
	customer14		config14;
	customer15		NVMwrite;
	customer16		QnA_WatchDog;
	customer17		WDmode;
	customer18		SOFault0;
	customer19		SOFault1;
	customer20		verifyCmd0;
	customer21		verifyCmd1;
	customer22		verifyCmd2;
	customer23		verifyRslt0;
	customer24		verifyRslt1;
	customer25		Mask0;
	customer26		Mask1;
	customer27		Mask2;
	customer28		Diag0;
	customer29		Diag1;
	customer30		Diag2;
	customer31		Cntrl;
	customer255		Status;
};

typedef union pCustRegs_u
{
	config0			*config0;
	config1			*config1;
	config2			*config2;
	config3			*config3;
	config4			*config4;
	config5			*config5;
	config6			*config6;
	config7			*config7;
	config8			*config8;
	config9			*config9;
	config10		*config10;
	config11		*config11;
	config12		*config12;
	config13		*config13;
	config14		*config14;
	NVMwrite		*NVMwrite;
	QnA_WatchDog	*QnA_WatchDog;
	WDmode			*WDmode;
	SOFault0		*SOFault0;
	SOFault1		*SOFault1;
	verifyCmd0		*verifyCmd0;
	verifyCmd1		*verifyCmd1;
	verifyCmd2		*verifyCmd2;
	verifyRslt0		*verifyRslt0;
	verifyRslt1		*verifyRslt1;
	Mask0			*Mask0;
	Mask1			*Mask1;
	Mask2			*Mask2;
	Diag0			*Diag0;
	Diag1			*Diag1;
	Diag2			*Diag2;
	Cntrl			*Cntrl;
	Status			*Status;
} pCustRegs;


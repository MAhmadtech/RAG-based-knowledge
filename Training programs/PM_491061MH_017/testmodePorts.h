//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~//
//		TESTMODE registers		  //
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~//
#pragma	once

//----------------------------------------------------------------------------------------------------------------------------------------------
//	Usage Notes:
//
//	(See "customerPorts.h" for detailed explanation of these unions and examples on how they can be used).
//

//------------------------------------------------------------------------------------------------------
// Datasheet/implementtion notes:
//
//	  *	Even parity for test-mode registers (ensure even number of 1's in complete serial transfer)
//
//	  *	The following abreviations are used within port names
//		uv		under voltage
//		ov		over voltage
//		oc		over current
//		ol		open load
//		disc	disconnect detection
//		boot	boot capacitor voltage
//		ot		temperature above operating level (Over Temp)
//		tw 		temperature above warning level (Temp Warn)
//		mon		"monitor flag from a signal/condition monitoring circuit, usually indicating trouble
//				or configuration data to a monitor circuit"
//		vrfy	monitor verify command
//		tr		trim data to analog circuits
//		tm		test mode command
//		tp		test point, signals to be multiplexed out in test
//		sel		configuration data (selection) to circuits
//		cs		signals relating to the current sense circuit
//		chp		signals relating to the VCP charge pump circuit
//		t3		signals relating to the VREG tripler circuit
//		pll		signals relating to the phase locked loop circuit
//

//--------------------------------------
#define	TM_R0				0x00
#define	DTMUX				TM_R0
//--------------------------------------
typedef union testmode0_u
{
	struct bitField_s							//
	{											// TM_R0 bitmap...
		UWORD							:1;		//  [parity bit - LSB]
		UWORD	tmux_sel				:7;		//  when != 0, SDO/SDI takes the output of the DTMUX instead of the functional SDO/SDI from SPI
		UWORD	tmux_on_sdi				:1;		//  if equal to 1, DTMUX goes on SDI instead of SDO
	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode0_u(void)			{ init(0); }																// instance initializer (consturctor)
	testmode0_u(UWORD c)		{ init(c); }																// instance initializer (consturctor)
	testmode0_u *init(UWORD c)	{ frame.fields.content = c, frame.fields._address = DTMUX; return this; }	// clear everything and set the address
	testmode0_u *clr(void)		{ frame.fields.content = 0; return this; }									// just clear the bits, leaving the address intact
	testmode0_u *reset(void)	{ return clr(); }																// all bits default to "cleared" for this register//

} testmode0;
typedef	testmode0		dtmux;

//--------------------------------------
#define	TM_R1				0x01
#define	INT_TEST0			TM_R1
//--------------------------------------
typedef union testmode1_u
{
	struct bitField_s							//
	{											// TM_R1 bitmap...
		UWORD							:1;		//  [parity bit - LSB]
		UWORD	tm_treg_rd_sel			:1;		//  if equal to 1, SPI reading is from test registers instead of configuration registers
		UWORD	tm_dis_sleep			:1;		//  Stop the SLEEP signal being asserted when commanded by the pin "RESETn" or the pin "ENABLE" + Conf reg "GTS".
		UWORD	tm_dis_wdclk			:1;		//  Stops the watchdog output digclkwd from toggling so forces a gate off.
		UWORD	tmux_mode				:2;		//  select the output of test mux (0/1/2/3 for Asynch/latched/filtered/filtered)
	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode1_u()				{ init(0); }																	// instance initializer (consturctor)
	testmode1_u(UWORD c)		{ init(c); }																	// instance initializer (consturctor)
	testmode1_u *init(UWORD c)	{ frame.fields.content = c, frame.fields._address = INT_TEST0; return this; }	// clear everything and set the address
	testmode1_u *clr(void)		{ frame.fields.content = 0; return this; }										// just clear the bits, leaving the address intact
	testmode1_u *reset(void)	{ return clr(); }																// all bits default to "cleared" for this register//

} testmode1;
typedef	testmode1		int_test0;

//--------------------------------------
#define	TM_R2				0x02
#define	TM_FORCE			TM_R2
//--------------------------------------
typedef union testmode2_u
{
	struct bitField_s							//
	{											// TM_R2 bitmap...
		UWORD							:1;		//  [parity bit - LSB]
		UWORD	force_data				:3;		//  values to be applied to the forced fault
		UWORD	force_fault_id			:6;		//  fault id to be forced
	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode2_u()				{ init(0); }																	// instance initializer (consturctor)
	testmode2_u(UWORD c)		{ init(c); }																	// instance initializer (consturctor)
	testmode2_u *init(UWORD c)	{ frame.fields.content = c, frame.fields._address = TM_FORCE; return this; }	// clear everything and set the address
	testmode2_u *clr(void)  	{ frame.fields.content = 0; return this; }										// just clear the bits, leaving the address intact
	testmode2_u *reset(void)	{ return clr(); }																// all bits default to "cleared" for this register//

} testmode2;
typedef	testmode2		force;

//--------------------------------------
#define	TM_R3				0x03
#define	TM_MASK				TM_R3
//--------------------------------------
typedef union testmode3_u
{
	struct bitField_s							//
	{											// TM_R3 bitmap...
		UWORD							:1;		//  [parity bit - LSB]
		UWORD	tm_oc_fault_msk			:1;		//  OC fault mask
		UWORD	tm_ot_fault_msk			:1;		//  OT fault mask
		UWORD	tm_ee_fault_msk			:1;		//  EE fault mask
		UWORD	tm_se_fault_msk			:1;		//  SE fault mask
		UWORD	tm_por_dis_msk			:1;		//  POR disable mask
		UWORD	tm_vpos_ov_msk			:1;		//  VPOS OV fault mask
		UWORD	tm_slow_wdclk_dis_msk	:1;		//  slow watchdog clock disable mask
	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode3_u()				{ init(0); }																	// instance initializer (consturctor)
	testmode3_u(UWORD c)		{ init(c); }																	// instance initializer (consturctor)
	testmode3_u *init(UWORD c)	{ frame.fields.content = c, frame.fields._address = TM_MASK; return this; }		// clear everything and set the address
	testmode3_u *clr(void)  	{ frame.fields.content = 0; return this; }										// just clear the bits, leaving the address intact
	testmode3_u *reset(void)	{ return clr(); }																// all bits default to "cleared" for this register//

} testmode3;
typedef	testmode3		mask;


//--------------------------------------
#define	TM_R4				0x04
//------------------------------------------
#if 0	// Undefined register...
#define	UNUSED4				TM_R4
//--------------------------------------
typedef union testmode4_u
{
	struct bitField_s							//
	{											// TM_R4 bitmap...
		UWORD							:1;		//  [parity bit - LSB]
		UWORD	_unused					:9;		//
	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode4_u()				{ init(0); }																	// instance initializer (consturctor)
	testmode4_u(UWORD c)		{ init(c); }																	// instance initializer (consturctor)
	testmode4_u *init(UWORD c)	{ frame.fields.content = c, frame.fields._address = UNUSED4; return this; }		// clear everything and set the address
	testmode4_u *clr(void)  	{ frame.fields.content = 0; return this; }										// just clear the bits, leaving the address intact
	testmode4_u *reset(void)	{ return clr(); }																// all bits default to "cleared" for this register//

} testmode4;
typedef	testmode4		undef4;

#endif	// Undefined register.
//------------------------------------------

//--------------------------------------
#define	TM_R5				0x05
#define	EECONF0				TM_R5
//--------------------------------------
typedef union testmode5_u
{
	struct bitField_s						//
	{										// TM_R5 bitmap...
		UWORD							:1;	//  [parity bit - LSB]
		UWORD	dis_inv					:1;	//  if equal to 1, it disables the invertion of data[31:30] automatically inserted by the EEPROM wrapper
		UWORD	dis_ecc					:1;	//  if equal to 1, it disables the hamming encoding automatically inserted by the EEPROM wrapper
		UWORD	ee_speed				:2;	//  relaxes EEPROM access timings (0 is the fastest, 3 is the slowest)
		UWORD	tm_vread				:3;	//  type of EEPROM marginal reading
		UWORD	ee_hvp_en				:1;	//  it enables the DAC to convert "ee_hvp_code" and generate the High Voltage Pulse to program the EEPROM
	} b;									//
	serialFrame	frame;						// standard packet/frame

	testmode5_u()				{ init(0); }																	// instance initializer (consturctor)
	testmode5_u(UWORD c)		{ init(c); }																	// instance initializer (consturctor)
	testmode5_u *init(UWORD c)	{ frame.fields.content = c, frame.fields._address = EECONF0; return this; }		// clear everything and set the address
	testmode5_u *clr(void)		{ frame.fields.content = 0; return this; }										// just clear the bits, leaving the address intact
	testmode5_u *reset(void)	{ return clr(); }																// all bits default to "cleared" for this register//

} testmode5;
typedef	testmode5		eeconf0;


//--------------------------------------
#define	TM_R6				0x06
#define	EEDATA0				TM_R6
//--------------------------------------
typedef union testmode6_u
{
	struct bitField_s						//
	{										// TM_R6 bitmap...
		UWORD							:1;	//  [parity bit - LSB]
		UWORD	ee_data_trim_data7_0	:8;	//  EEPROM/TRIM data
		UWORD	trim_sel				:1;	//  when = 1, EEPROM data and address become TRIM data and address
	} b;									//
	serialFrame	frame;						// standard packet/frame

	testmode6_u()				{ init(0); }																	// instance initializer (consturctor)
	testmode6_u(UWORD c)		{ init(c); }																	// instance initializer (consturctor)
	testmode6_u *init(UWORD c)	{ frame.fields.content = c, frame.fields._address = EEDATA0; return this; }		// clear everything and set the address
	testmode6_u *clr(void)  	{ frame.fields.content = 0; return this; }										// just clear the bits, leaving the address intact
	testmode6_u *reset(void)	{ return clr(); }																// all bits default to "cleared" for this register//

} testmode6;
typedef	testmode6		eedata0;

//--------------------------------------
#define	TM_R7				0x07
#define	EEDATA1				TM_R7
//--------------------------------------
typedef union testmode7_u
{
	struct bitField_s						//
	{										// TM_R7 bitmap...
		UWORD							:1;	//  [parity bit - LSB]
		UWORD	ee_data_trim_data15_8	:8;	//  EEPROM/TRIM data
	} b;									//
	serialFrame	frame;						// standard packet/frame

	testmode7_u()				{ init(0); }																	// instance initializer (consturctor)
	testmode7_u(UWORD c)		{ init(c); }																	// instance initializer (consturctor)
	testmode7_u *init(UWORD c)	{ frame.fields.content = c, frame.fields._address = EEDATA1; return this; }		// clear everything and set the address
	testmode7_u *clr(void)  	{ frame.fields.content = 0; return this; }										// just clear the bits, leaving the address intact
	testmode7_u *reset(void)	{ return clr(); }																// all bits default to "cleared" for this register//

} testmode7;
typedef	testmode7		eedata1;

//--------------------------------------
#define	TM_R8				0x08
#define	EEDATA2				TM_R8
//--------------------------------------
typedef union testmode8_u
{
	struct bitField_s						//
	{										// TM_R8 bitmap...
		UWORD							:1;	//  [parity bit - LSB]
		UWORD	ee_data_trim_data23_16	:8;	//  EEPROM/TRIM data
	} b;									//
	serialFrame	frame;						// standard packet/frame

	testmode8_u()				{ init(0); }																	// instance initializer (consturctor)
	testmode8_u(UWORD c)		{ init(c); }																	// instance initializer (consturctor)
	testmode8_u *init(UWORD c)	{ frame.fields.content = c, frame.fields._address = EEDATA2; return this; }		// clear everything and set the address
	testmode8_u *clr(void)  	{ frame.fields.content = 0; return this; }										// just clear the bits, leaving the address intact
	testmode8_u *reset(void)	{ return clr(); }																// all bits default to "cleared" for this register//

} testmode8;
typedef	testmode8		eedata2;

//--------------------------------------
#define	TM_R9				0x09
#define	EEDATA3				TM_R9
//--------------------------------------
typedef union testmode9_u
{
	struct bitField_s						//
	{										// TM_R9 bitmap...
		UWORD							:1;	//  [parity bit - LSB]
		UWORD	ee_data_trim_data31_24	:8;	//  EEPROM/TRIM data
		UWORD	trim_wr:1;					//	when = 1, TRIM read from EEPROM are overwritten with the content of ee-data/trim_data
	} b;									//
	serialFrame	frame;						// standard packet/frame

	testmode9_u()				{ init(0); }																	// instance initializer (consturctor)
	testmode9_u(UWORD c)		{ init(c); }																	// instance initializer (consturctor)
	testmode9_u *init(UWORD c)	{ frame.fields.content = c, frame.fields._address = EEDATA3; return this; }		// clear everything and set the address
	testmode9_u *clr(void)  	{ frame.fields.content = 0; return this; }										// just clear the bits, leaving the address intact
	testmode9_u *reset(void)	{ return clr(); }																// all bits default to "cleared" for this register//

} testmode9;
typedef	testmode9		eedata3;


//--------------------------------------
#define	TM_R10				0x0A
#define	EECTRL0				TM_R10
//--------------------------------------
typedef union testmode10_u
{
	struct bitField_s						//
	{										// TM_R10 bitmap...
		UWORD							:1;	//  [parity bit - LSB]
		UWORD	ee_addr_trim_addr		:4;	//  EEPROM/TRIM address
		UWORD	auto_save				:3;	//  command to start an access to EEPROM leaving the wrapper in charge of generating the correct timings (when" auto_save[3]=0", a single access
											//   is started and address and data are taken from "ee_addr" and "ee_data", if "auto_save[3]=1", a multiple access to all EEPROM rows is started
											//   and data are taken from "ee_data", "auto_save[2]=1" enables the ERASE operation, "auto_save[1]=1" enables the PROGRAM operation)
		UWORD	ee_blockmode			:2;	//  EEPROM ERASE/PROGRAM is in blocks rather than in single rows (01 means even rows, 10 means odd rows, 11 means all rows, 00 means single row)
	} b;									//
	serialFrame	frame;						// standard packet/frame

	testmode10_u()				{ init(0); }																	// instance initializer (consturctor)
	testmode10_u(UWORD c)		{ init(c); }																	// instance initializer (consturctor)
	testmode10_u *init(UWORD c) { frame.fields.content = c, frame.fields._address = EECTRL0; return this; }		// clear everything and set the address
	testmode10_u *clr(void)  	{ frame.fields.content = 0; return this; }										// just clear the bits, leaving the address intact
	testmode10_u *reset(void)	{ return clr(); }																// all bits default to "cleared" for this register//

} testmode10;
typedef	testmode10		eectrl0;

//--------------------------------------
#define	TM_R11				0x0B
#define	EECTRL1				TM_R11
//--------------------------------------
typedef union testmode11_u
{
	struct bitField_s						//
	{										// TM_R11 bitmap...
		UWORD							:1;	//  [parity bit - LSB]
		UWORD	ee_hvp_code				:5;	//  DAC code for the High Voltage Pulse used to program/erase EEPROM
		UWORD	ee_en					:1;	//  EEPROM access enable
		UWORD	ee_er					:1;	//  EEPROM erase command
		UWORD	ee_pr					:1;	//  EEPROM program command
		UWORD	ee_rd					:1;	//  EEPROM read command
	} b;									//
	serialFrame	frame;						// standard packet/frame

	testmode11_u()				{ init(0); }																	// instance initializer (consturctor)
	testmode11_u(UWORD c)		{ init(c); }																	// instance initializer (consturctor)
	testmode11_u *init(UWORD c) { frame.fields.content = c, frame.fields._address = EECTRL1; return this; }		// clear everything and set the address
	testmode11_u *clr(void)  	{ frame.fields.content = 0; return this; }										// just clear the bits, leaving the address intact
	testmode11_u *reset(void)	{ return clr(); }																// all bits default to "cleared" for this register//

} testmode11;
typedef	testmode11		eectrl1;

//--------------------------------------
#define	TM_R12				0x0C
#define	EESTAT				TM_R12
//--------------------------------------
typedef union testmode12_u
{
	struct bitField_s						//
	{										// TM_R12 bitmap...
		UWORD							:1;	//  [parity bit - LSB]
		UWORD	ee_status				:6;	//  "ee_status[5:4]" is the error code (0 no error, 1 single error, 2 double error), "ee_status[3:0]" is the address where the error was found
		UWORD	ee_busy					:1;	//  the wrapper is busy doing something
	} b;									//
	serialFrame	frame;						// standard packet/frame

	testmode12_u()				{ init(0); }																	// instance initializer (consturctor)
	testmode12_u(UWORD c)		{ init(c); }																	// instance initializer (consturctor)
	testmode12_u *init(UWORD c) { frame.fields.content = c, frame.fields._address = EESTAT; return this; }		// clear everything and set the address
	testmode12_u *clr(void)  	{ frame.fields.content = 0; return this; }										// just clear the bits, leaving the address intact
	testmode12_u *reset(void)	{ return clr(); }																// all bits default to "cleared" for this register//

} testmode12;
typedef	testmode12		eestat;

//--------------------------------------
#define	TM_R13				0x0D
//------------------------------------------
#if 0	// Undefined registers...
#define	UNDEF13				TM_R13
//--------------------------------------
typedef union testmode13_u
{
	struct bitField_s						//
	{										// TM_R13 bitmap...
		UWORD							:1;	//  [parity bit - LSB]
		UWORD	_unused					:9;	//
	} b;									//
	serialFrame	frame;						// standard packet/frame

	testmode13_u()				{ init(0); }																	// instance initializer (consturctor)
	testmode13_u(UWORD c)		{ init(c); }																	// instance initializer (consturctor)
	testmode13_u *init(UWORD c) { frame.fields.content = c, frame.fields._address = UNDEF13; return this; }		// clear everything and set the address
	testmode13_u *clr(void)  	{ frame.fields.content = 0; return this; }										// just clear the bits, leaving the address intact
	testmode13_u *reset(void)	{ return clr(); }																// all bits default to "cleared" for this register//

} testmode13;
typedef	testmode13		undef13;

#endif	// Undefined registers.
//------------------------------------------

//--------------------------------------
#define	TM_R14				0x0E
//------------------------------------------
#if 0	// Undefined registers...
#define	UNDEF14				TM_R14
//--------------------------------------
typedef union testmode14_u
{
	struct bitField_s						//
	{										// TM_R14 bitmap...
		UWORD							:1;	//  [parity bit - LSB]
		UWORD	_unused					:9;	//
	} b;									//
	serialFrame	frame;						// standard packet/frame

	testmode14_u()				{ init(0); }																	// instance initializer (consturctor)
	testmode14_u(UWORD c)		{ init(c); }																	// instance initializer (consturctor)
	testmode14_u *init(UWORD c) { frame.fields.content = c, frame.fields._address = UNDEF14; return this; }		// clear everything and set the address
	testmode14_u *clr(void)  	{ frame.fields.content = 0; return this; }										// just clear the bits, leaving the address intact
	testmode14_u *reset(void)	{ return clr(); }																// all bits default to "cleared" for this register//

} testmode14;
typedef	testmode14		undef14;

#endif	// Undefined registers.
//------------------------------------------

//--------------------------------------
#define	TM_R15				0x0F
//------------------------------------------
#if 0	// Undefined registers...
#define	UNDEF15				TM_R15
//--------------------------------------
typedef union testmode15_u
{
	struct bitField_s						//
	{										// TM_R15 bitmap...
		UWORD							:1;	//  [parity bit - LSB]
		UWORD	_unused					:9;	//
	} b;									//
	serialFrame	frame;						// standard packet/frame

	testmode15_u()				{ init(0); }																	// instance initializer (consturctor)
	testmode15_u(UWORD c)		{ init(c); }																	// instance initializer (consturctor)
	testmode15_u *init(UWORD c) { frame.fields.content = c, frame.fields._address = UNDEF15; return this; }		// clear everything and set the address
	testmode15_u *clr(void)  	{ frame.fields.content = 0; return this; }										// just clear the bits, leaving the address intact
	testmode15_u *reset(void)	{ return clr(); }																// all bits default to "cleared" for this register//

} testmode15;
typedef	testmode15		undef15;

#endif	// Undefined registers.
//------------------------------------------

//--------------------------------------
#define	TM_R16				0x10
//------------------------------------------
#if 0	// Undefined registers...
#define	UNDEF16				TM_R16
//--------------------------------------
typedef union testmode16_u
{
	struct bitField_s						//
	{										// TM_R16 bitmap...
		UWORD							:1;	//  [parity bit - LSB]
		UWORD	_unused					:9;	//
	} b;									//
	serialFrame	frame;						// standard packet/frame

	testmode16_u()				{ init(0); }																	// instance initializer (consturctor)
	testmode16_u(UWORD c)		{ init(c); }																	// instance initializer (consturctor)
	testmode16_u *init(UWORD c) { frame.fields.content = c, frame.fields._address = UNDEF16; return this; }		// clear everything and set the address
	testmode16_u *clr(void)  	{ frame.fields.content = 0; return this; }										// just clear the bits, leaving the address intact
	testmode16_u *reset(void)	{ return clr(); }																// all bits default to "cleared" for this register//

} testmode16;
typedef	testmode16		undef16;

#endif	// Undefined registers.
//------------------------------------------

//--------------------------------------
#define	TM_R17				0x11
//------------------------------------------
#if 0	// Undefined registers...
#define	UNDEF17				TM_R17
//--------------------------------------
typedef union testmode17_u
{
	struct bitField_s						//
	{										// TM_R17 bitmap...
		UWORD							:1;	//  [parity bit - LSB]
		UWORD	_unused					:9;	//
	} b;									//
	serialFrame	frame;						// standard packet/frame

	testmode17_u()				{ init(0); }																	// instance initializer (consturctor)
	testmode17_u(UWORD c)		{ init(c); }																	// instance initializer (consturctor)
	testmode17_u *init(UWORD c) { frame.fields.content = c, frame.fields._address = UNDEF17; return this; }		// clear everything and set the address
	testmode17_u *clr(void)  	{ frame.fields.content = 0; return this; }										// just clear the bits, leaving the address intact
	testmode17_u *reset(void)	{ return clr(); }																// all bits default to "cleared" for this register//

} testmode17;
typedef	testmode17		undef17;

#endif	// Undefined registers.
//------------------------------------------

//--------------------------------------
#define	TM_R18				0x12
//------------------------------------------
#if 0	// Undefined registers...
#define	UNDEF18				TM_R18
//--------------------------------------
typedef union testmode18_u
{
	struct bitField_s						//
	{										// TM_R18 bitmap...
		UWORD							:1;	//  [parity bit - LSB]
		UWORD	_unused					:9;	//
	} b;									//
	serialFrame	frame;						// standard packet/frame

	testmode18_u()				{ init(0); }																	// instance initializer (consturctor)
	testmode18_u(UWORD c)		{ init(c); }																	// instance initializer (consturctor)
	testmode18_u *init(UWORD c) { frame.fields.content = c, frame.fields._address = UNDEF18; return this; }		// clear everything and set the address
	testmode18_u *clr(void)  	{ frame.fields.content = 0; return this; }										// just clear the bits, leaving the address intact
	testmode18_u *reset(void)	{ return clr(); }																// all bits default to "cleared" for this register//

} testmode18;
typedef	testmode18		undef18;

#endif	// Undefined registers.
//------------------------------------------

//--------------------------------------
#define	TM_R19				0x13
//------------------------------------------
#if 0	// Undefined registers...
#define	UNDEF19				TM_R19
//--------------------------------------
typedef union testmode19_u
{
	struct bitField_s						//
	{										// TM_R19 bitmap...
		UWORD							:1;	//  [parity bit - LSB]
		UWORD	_unused					:9;	//
	} b;									//
	serialFrame	frame;						// standard packet/frame

	testmode19_u()				{ init(0); }																	// instance initializer (consturctor)
	testmode19_u(UWORD c)		{ init(c); }																	// instance initializer (consturctor)
	testmode19_u *init(UWORD c) { frame.fields.content = c, frame.fields._address = UNDEF19; return this; }		// clear everything and set the address
	testmode19_u *clr(void)  	{ frame.fields.content = 0; return this; }										// just clear the bits, leaving the address intact
	testmode19_u *reset(void)	{ return clr(); }																// all bits default to "cleared" for this register//

} testmode19;
typedef	testmode19		undef19;

#endif	// Undefined registers.
//------------------------------------------

//--------------------------------------
#define	TM_R20				0x14
//------------------------------------------
#if 0	// Undefined registers...
#define	UNDEF20				TM_R20
//--------------------------------------
typedef union testmode20_u
{
	struct bitField_s						//
	{										// TM_R20 bitmap...
		UWORD							:1;	//  [parity bit - LSB]
		UWORD	_unused					:9;	//
	} b;									//
	serialFrame	frame;						// standard packet/frame

	testmode20_u()				{ init(0); }																	// instance initializer (consturctor)
	testmode20_u(UWORD c)		{ init(c); }																	// instance initializer (consturctor)
	testmode20_u *init(UWORD c) { frame.fields.content = c, frame.fields._address = UNDEF20; return this; }		// clear everything and set the address
	testmode20_u *clr(void)  	{ frame.fields.content = 0; return this; }										// just clear the bits, leaving the address intact
	testmode20_u *reset(void)	{ return clr(); }																// all bits default to "cleared" for this register//

} testmode20;
typedef	testmode20		undef20;

#endif	// Undefined registers.
//------------------------------------------

//--------------------------------------
#define	TM_R21				0x15
//------------------------------------------
#if 0	// Undefined registers...
#define	UNDEF21				TM_R21
//--------------------------------------
typedef union testmode21_u
{
	struct bitField_s						//
	{										// TM_R21 bitmap...
		UWORD							:1;	//  [parity bit - LSB]
		UWORD	_unused					:9;	//
	} b;									//
	serialFrame	frame;						// standard packet/frame

	testmode21_u()				{ init(0); }																	// instance initializer (consturctor)
	testmode21_u(UWORD c)		{ init(c); }																	// instance initializer (consturctor)
	testmode21_u *init(UWORD c) { frame.fields.content = c, frame.fields._address = UNDEF21; return this; }		// clear everything and set the address
	testmode21_u *clr(void)  	{ frame.fields.content = 0; return this; }										// just clear the bits, leaving the address intact
	testmode21_u *reset(void)	{ return clr(); }																// all bits default to "cleared" for this register//

} testmode21;
typedef	testmode21		undef21;

#endif	// Undefined registers.
//------------------------------------------

//--------------------------------------
#define	TM_R22				0x16
#define	FSCAL				TM_R22
//--------------------------------------
typedef union testmode22_u
{
	struct bitField_s						//
	{										// TM_R22 bitmap...
		UWORD							:1;	//  [parity bit - LSB]
		UWORD	tm_cst_force_val		:6;	//  test bits for the sense amp calibration (forcing value)
		UWORD	tm_cst_force			:3;	//  test bits for the sense amp calibration (forcing enable)
	} b;									//
	serialFrame	frame;						// standard packet/frame

	testmode22_u()				{ init(0); }																	// instance initializer (consturctor)
	testmode22_u(UWORD c)		{ init(c); }																	// instance initializer (consturctor)
	testmode22_u *init(UWORD c) { frame.fields.content = c, frame.fields._address = FSCAL; return this; }		// clear everything and set the address
	testmode22_u *clr(void)  	{ frame.fields.content = 0; return this; }										// just clear the bits, leaving the address intact
	testmode22_u *reset(void)	{ return clr(); }																// all bits default to "cleared" for this register//

} testmode22;
typedef	testmode22		fscal;

//--------------------------------------
#define	TM_R23				0x17
#define	B_CHP				TM_R23
//--------------------------------------
typedef union testmode23_u
{
	struct bitField_s						//
	{										// TM_R23 bitmap...
		UWORD							:1;	//  [parity bit - LSB]
		UWORD	tm_chp_ps				:3;	//  VCP chargepump testmode
		UWORD	tm_chp_cs				:3;	//  VCP chargepump testmode
		UWORD	tm_chp_shove			:1;	//  VCP chargepump testmode for shove
	} b;									//
	serialFrame	frame;						// standard packet/frame

	testmode23_u()				{ init(0); }																	// instance initializer (consturctor)
	testmode23_u(UWORD c)		{ init(c); }																	// instance initializer (consturctor)
	testmode23_u *init(UWORD c) { frame.fields.content = c, frame.fields._address = B_CHP; return this; }		// clear everything and set the address
	testmode23_u *clr(void)  	{ frame.fields.content = 0; return this; }										// just clear the bits, leaving the address intact
	testmode23_u *reset(void)	{ return clr(); }																// all bits default to "cleared" for this register//

} testmode23;
typedef	testmode23		b_chp;

//--------------------------------------
#define	TM_R24				0x18
#define	T3_CHP0				TM_R24
//--------------------------------------
typedef union testmode24_u
{
	struct bitField_s						//
	{										// TM_R24 bitmap...
		UWORD							:1;	//  [parity bit - LSB]
		UWORD	tm_t3_com				:4;	//  commands to be applied to "t3_ilimh" and "t3_comx"
		UWORD	tm_t3_ov_filt			:3;	//  tripler test mode to set the ov filter time
		UWORD	tm_t3_noc_dt			:1;	//  tripler test mode to change dead times (0/1 is 200ns/400ns)
	} b;									//
	serialFrame	frame;						// standard packet/frame

	testmode24_u()				{ init(0); }																	// instance initializer (consturctor)
	testmode24_u(UWORD c)		{ init(c); }																	// instance initializer (consturctor)
	testmode24_u *init(UWORD c) { frame.fields.content = c, frame.fields._address = T3_CHP0; return this; }		// clear everything and set the address
	testmode24_u *clr(void)  	{ frame.fields.content = 0; return this; }										// just clear the bits, leaving the address intact
	testmode24_u *reset(void)	{ return clr(); }																// all bits default to "cleared" for this register//

} testmode24;
typedef	testmode24		t3_chp0;

//--------------------------------------
#define	TM_R25				0x19
#define	T3_CHP1				TM_R25
//--------------------------------------
typedef union testmode25_u
{
	struct bitField_s						//
	{										// TM_R25 bitmap...
		UWORD							:1;	//  [parity bit - LSB]
		UWORD	tm_t3_fsm				:2;	//  commands to change the tripler fsm behaviour (bit 0/1 activates "P2b deviation"/"~NOC1 checks")
		UWORD							:1;	//
		UWORD	tm_t3_shove				:3;	//  clkGen testmode for trippler shove testing
		UWORD	tm_t3_mir				:3;	//
	} b;									//
	serialFrame	frame;						// standard packet/frame

	testmode25_u()				{ init(0); }																	// instance initializer (consturctor)
	testmode25_u(UWORD c)		{ init(c); }																	// instance initializer (consturctor)
	testmode25_u *init(UWORD c) { frame.fields.content = c, frame.fields._address = T3_CHP1; return this; }		// clear everything and set the address
	testmode25_u *clr(void)  	{ frame.fields.content = 0; return this; }										// just clear the bits, leaving the address intact
	testmode25_u *reset(void)	{ return clr(); }																// all bits default to "cleared" for this register//

} testmode25;
typedef	testmode25		t3_chp1;

//--------------------------------------
#define	TM_R26				0x1A
#define	SPARE0				TM_R26
//--------------------------------------
typedef union testmode26_u
{
	struct bitField_s						//
	{										// TM_R26 bitmap...
		UWORD							:1;	//  [parity bit - LSB]
		UWORD	tm_spare				:9;	//  spare test registers
	} b;									//
	serialFrame	frame;						// standard packet/frame

	testmode26_u()				{ init(0); }																	// instance initializer (consturctor)
	testmode26_u(UWORD c)		{ init(c); }																	// instance initializer (consturctor)
	testmode26_u *init(UWORD c) { frame.fields.content = c, frame.fields._address = SPARE0; return this; }		// clear everything and set the address
	testmode26_u *clr(void)  	{ frame.fields.content = 0; return this; }										// just clear the bits, leaving the address intact
	testmode26_u *reset(void)	{ return clr(); }																// all bits default to "cleared" for this register//

} testmode26;
typedef	testmode26		spare0;

//--------------------------------------
#define	TM_R27				0x1B
#define	EXT_TEST0			TM_R27
//--------------------------------------
typedef union testmode27_u
{
	struct bitField_s						//
	{										// TM_R27 bitmap...
		UWORD							:1;	//  [parity bit - LSB]
		UWORD	tm_frctsd				:1;	//  Thermal monitor testmode
		UWORD	tm_tsd					:1;	//  Thermal monitor testmode
		UWORD	tm_testslewen			:1;	//  Gate drive testmode to generate the TESTSLEW signal during "t1" of its slew routine
		UWORD	tm_bg					:1;	//  Select the bandgap V onto ATB
		UWORD	tm_vposd_atb			:1;	//  vposd driven to atb
		UWORD	tm_vposa_atb			:1;	//  vposa driven to atb
		UWORD	tm_refok				:1;	//  checks hysteresis on reference monitor
		UWORD	tm_vpump				:1;	//  puts the internal charge pump into atb
		UWORD	tm_gdstress				:1;	//  Gate drive shove testmode
	} b;									//
	serialFrame	frame;						// standard packet/frame

	testmode27_u()				{ init(0); }																		// instance initializer (consturctor)
	testmode27_u(UWORD c)		{ init(c); }																		// instance initializer (consturctor)
	testmode27_u *init(UWORD c) { frame.fields.content = c, frame.fields._address = EXT_TEST0; return this; }		// clear everything and set the address
	testmode27_u *clr(void)  	{ frame.fields.content = 0; return this; }											// just clear the bits, leaving the address intact
	testmode27_u *reset(void)	{ return clr(); }																// all bits default to "cleared" for this register//

} testmode27;
typedef	testmode27		ext_test0;

//--------------------------------------
#define	TM_R28				0x1C
#define	EXT_TEST1			TM_R28
//--------------------------------------
typedef union testmode28_u
{
	struct bitField_s						//
	{										// TM_R28 bitmap...
		UWORD							:1;	//  [parity bit - LSB]
		UWORD	tm_cs_atb				:3;	//  puts current sense amp internal nodes to atb
		UWORD	tm_viouv				:1;	//  VPOSIO regulator shove control, 49107 only
		UWORD	tm_phs					:2;	//  phase state test (forces the phase state outputs high and low)
		UWORD	tm_dis_bc				:1;	//  boot cap charge testmode to disable charging
		UWORD	tm_vppfb				:1;	//  puts eeprom prog voltage on atb
		UWORD	tm_en_atb				:1;	//  it enables the analog test mux (SDO_EN is forced to 0, and SDO goes in high impedence)
	} b;									//
	serialFrame	frame;						// standard packet/frame

	testmode28_u()				{ init(0); }																		// instance initializer (consturctor)
	testmode28_u(UWORD c)		{ init(c); }																		// instance initializer (consturctor)
	testmode28_u *init(UWORD c) { frame.fields.content = c, frame.fields._address = EXT_TEST1; return this; }		// clear everything and set the address
	testmode28_u *clr(void)  	{ frame.fields.content = 0; return this; }											// just clear the bits, leaving the address intact
	testmode28_u *reset(void)	{ return clr(); }																// all bits default to "cleared" for this register//

} testmode28;
typedef	testmode28		ext_test1;

//--------------------------------------
#define	TM_R29				0x1D
#define	EXT_TEST2			TM_R29
//--------------------------------------
typedef union testmode29_u
{
	struct bitField_s						//
	{										// TM_R29 bitmap...
		UWORD							:1;	//  [parity bit - LSB]
		UWORD	tm_phasem				:1;	//  test mode for the phase monitor DAC
		UWORD	tm_pll_vctrl			:1;	//  clkGen testmode
		UWORD	tm_pll_strobe			:1;	//  clkGen testmode
		UWORD	tm_pll_mult				:4;	//  clkGen testmode
		UWORD	tm_en_vread				:1;	//  eeprom test mode
		UWORD	tm_eeamp_en				:1;	//  eeprom test mode
	} b;									//
	serialFrame	frame;						// standard packet/frame

	testmode29_u()				{ init(0); }																		// instance initializer (consturctor)
	testmode29_u(UWORD c)		{ init(c); }																		// instance initializer (consturctor)
	testmode29_u *init(UWORD c) { frame.fields.content = c, frame.fields._address = EXT_TEST2; return this; }		// clear everything and set the address
	testmode29_u *clr(void)  	{ frame.fields.content = 0; return this; }											// just clear the bits, leaving the address intact
	testmode29_u *reset(void)	{ return clr(); }																// all bits default to "cleared" for this register//

} testmode29;
typedef	testmode29		ext_test2;

//--------------------------------------
#define	TM_R30				0x1E
#define	DFT_TEST0			TM_R30
//--------------------------------------
typedef union testmode30_u
{
	struct bitField_s						//
	{										// TM_R30 bitmap...
		UWORD							:1;	//  [parity bit - LSB]
		UWORD	scan_mode				:1;	//  scan static test mode
		UWORD	scan_dly_mode			:1;	//  scan delay test mode
		UWORD	scan_iddq_mode			:1;	//  scan iddq test mode
		UWORD	tm_iddq_sense			:3;	//  iddq sense resistor selection
		UWORD	tm_osc_disable			:1;	//  clkGen testmode disable the reference oscillator
		UWORD	tm_pll_disable			:1;	//  clkGen testmode disable the pll
		UWORD	scan_stop_clk_slow		:1;	//  disable the clock going to the slow clock domain during fast dynamic test
	} b;									//
	serialFrame	frame;						// standard packet/frame

	testmode30_u()				{ init(0); }																		// instance initializer (consturctor)
	testmode30_u(UWORD c)		{ init(c); }																		// instance initializer (consturctor)
	testmode30_u *init(UWORD c) { frame.fields.content = c, frame.fields._address = DFT_TEST0; return this; }		// clear everything and set the address
	testmode30_u *clr(void)  	{ frame.fields.content = 0; return this; }											// just clear the bits, leaving the address intact
	testmode30_u *reset(void)	{ return clr(); }																// all bits default to "cleared" for this register//

} testmode30;
typedef	testmode30		dft_test0;

//--------------------------------------
#define	TM_R31				0x1F
#define	DFT_TEST1			TM_R31
//--------------------------------------
typedef union testmode31_u
{
	struct bitField_s						//
	{										// TM_R31 bitmap...
		UWORD							:1;	//  [parity bit - LSB]
		UWORD	tm_vpos					:4;	//  scan vpos test mode
		UWORD	tm_uvlo					:1;	//  scan uvlo test mode
		UWORD							:3;	//
		UWORD	tm_pll_shove			:1;	//  clkGen testmode
	} b;									//
	serialFrame	frame;						// standard packet/frame

	testmode31_u()				{ init(0); }																		// instance initializer (consturctor)
	testmode31_u(UWORD c)		{ init(c); }																		// instance initializer (consturctor)
	testmode31_u *init(UWORD c) { frame.fields.content = c, frame.fields._address = DFT_TEST1; return this; }		// clear everything and set the address
	testmode31_u *clr(void)  	{ frame.fields.content = 0; return this; }											// just clear the bits, leaving the address intact
	testmode31_u *reset(void)	{ return clr(); }																// all bits default to "cleared" for this register//

} testmode31;
typedef	testmode31		dft_test1;

class CTestmodeRegs
{
public:
	CTestmodeRegs()	{ init(); }				// constructor
   ~CTestmodeRegs()	{ init(); }				// destructor

	UWORD readShadow( int address )
	{
		switch( address )
		{
		case TM_R0:  return dtmux.frame.w;
		case TM_R1:  return int_test0.frame.w;
		case TM_R2:  return force.frame.w;
		case TM_R3:  return mask.frame.w;
//		case TM_R4:  return undef4.frame.w;
		case TM_R5:  return eeconf0.frame.w;
		case TM_R6:  return eedata0.frame.w;
		case TM_R7:  return eedata1.frame.w;
		case TM_R8:  return eedata2.frame.w;
		case TM_R9:  return eedata3.frame.w;
		case TM_R10: return eectrl0.frame.w;
		case TM_R11: return eectrl1.frame.w;
		case TM_R12: return eestat.frame.w;
//		case TM_R13: return undef13.frame.w;
//		case TM_R14: return undef14.frame.w;
//		case TM_R15: return undef15.frame.w;
//		case TM_R16: return undef16.frame.w;
//		case TM_R17: return undef17.frame.w;
//		case TM_R18: return undef18.frame.w;
//		case TM_R19: return undef19.frame.w;
//		case TM_R20: return undef20.frame.w;
//		case TM_R21: return undef21.frame.w;
		case TM_R22: return fscal.frame.w;
		case TM_R23: return b_chp.frame.w;
		case TM_R24: return t3_chp0.frame.w;
		case TM_R25: return t3_chp1.frame.w;
		case TM_R26: return spare0.frame.w;
		case TM_R27: return ext_test0.frame.w;
		case TM_R28: return ext_test1.frame.w;
		case TM_R29: return ext_test2.frame.w;
		case TM_R30: return dft_test0.frame.w;
		case TM_R31: return dft_test1.frame.w;
		}
		return NULL;
	}

	CTestmodeRegs *init()	 				// clear the shadow memory for the registers
	{
		dtmux.init(0);
		int_test0.init(0);
		force.init(0);
		mask.init(0);
	//	undef4.init(0);
		eeconf0.init(0);
		eedata0.init(0);
		eedata1.init(0);
		eedata2.init(0);
		eedata3.init(0);
		eectrl0.init(0);
		eectrl1.init(0);
		eestat.init(0);
	//	undef13.init(0);
	//	undef14.init(0);
	//	undef15.init(0);
	//	undef16.init(0);
	//	undef17.init(0);
	//	undef18.init(0);
	//	undef19.init(0);
	//	undef20.init(0);
	//	undef21.init(0);
		fscal.init(0);
		b_chp.init(0);
		t3_chp0.init(0);
		t3_chp1.init(0);
		spare0.init(0);
		ext_test0.init(0);
		ext_test1.init(0);
		ext_test2.init(0);
		dft_test0.init(0);
		dft_test1.init(0);
		return this;
	}

	CTestmodeRegs *clr()	 				// clear the shadow memory for the registers
	{
		dtmux.clr();
		int_test0.clr();
		force.clr();
		mask.clr();
	//	undef4.clr();
		eeconf0.clr();
		eedata0.clr();
		eedata1.clr();
		eedata2.clr();
		eedata3.clr();
		eectrl0.clr();
		eectrl1.clr();
		eestat.clr();
	//	undef13.clr();
	//	undef14.clr();
	//	undef15.clr();
	//	undef16.clr();
	//	undef17.clr();
	//	undef18.clr();
	//	undef19.clr();
	//	undef20.clr();
	//	undef21.clr();
		fscal.clr();
		b_chp.clr();
		t3_chp0.clr();
		t3_chp1.clr();
		spare0.clr();
		ext_test0.clr();
		ext_test1.clr();
		ext_test2.clr();
		dft_test0.clr();
		dft_test1.clr();
		return this;
	}

	CTestmodeRegs *reset()	 				// clear the shadow memory for the registers
	{
		dtmux.reset();
		int_test0.reset();
		force.reset();
		mask.reset();
	//	undef4.reset();
		eeconf0.reset();
		eedata0.reset();
		eedata1.reset();
		eedata2.reset();
		eedata3.reset();
		eectrl0.reset();
		eectrl1.reset();
		eestat.reset();
	//	undef13.reset();
	//	undef14.reset();
	//	undef15.reset();
	//	undef16.reset();
	//	undef17.reset();
	//	undef18.reset();
	//	undef19.reset();
	//	undef20.reset();
	//	undef21.reset();
		fscal.reset();
		b_chp.reset();
		t3_chp0.reset();
		t3_chp1.reset();
		spare0.reset();
		ext_test0.reset();
		ext_test1.reset();
		ext_test2.reset();
		dft_test0.reset();
		dft_test1.reset();
		return this;
	}

//--------------------------------------
// Shadow memory for customer registers
public:
	testmode0		dtmux;
	testmode1		int_test0;
	testmode2		force;
	testmode3		mask;
//	testmode4		undef4;
	testmode5		eeconf0;
	testmode6		eedata0;
	testmode7		eedata1;
	testmode8		eedata2;
	testmode9		eedata3;
	testmode10		eectrl0;
	testmode11		eectrl1;
	testmode12		eestat;
//	testmode13		undef13;
//	testmode14		undef14;
//	testmode15		undef15;
//	testmode16		undef16;
//	testmode17		undef17;
//	testmode18		undef18;
//	testmode19		undef19;
//	testmode20		undef20;
//	testmode21		undef21;
	testmode22		fscal;
	testmode23		b_chp;
	testmode24		t3_chp0;
	testmode25		t3_chp1;
	testmode26		spare0;
	testmode27		ext_test0;
	testmode28		ext_test1;
	testmode29		ext_test2;
	testmode30		dft_test0;
	testmode31		dft_test1;
};

typedef union pTestmodeRegs_u
{
	dtmux			*dtmux;
	int_test0		*int_test0;
	force			*force;
	mask			*mask;
//	undef4			*undef4;
	eeconf0			*eeconf0;
	eedata0			*eedata0;
	eedata1			*eedata1;
	eedata2			*eedata2;
	eedata3			*eedata3;
	eectrl0			*eectrl0;
	eectrl1			*eectrl1;
	eestat			*eestat;
//	undef13			*undef13;
//	undef14			*undef14;
//	undef15			*undef15;
//	undef16			*undef16;
//	undef17			*undef17;
//	undef18			*undef18;
//	undef19			*undef19;
//	undef20			*undef20;
//	undef21			*undef21;
	fscal			*fscal;
	b_chp			*b_chp;
	t3_chp0			*t3_chp0;
	t3_chp1			*t3_chp1;
	spare0			*spare0;
	ext_test0		*ext_test0;
	ext_test1		*ext_test1;
	ext_test2		*ext_test2;
	dft_test0		*dft_test0;
	dft_test1		*dft_test1;
} pTestmodeRegs;


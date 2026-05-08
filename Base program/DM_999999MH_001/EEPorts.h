//--------------------------------------
#define	EE_R0				0x3000
#define	EE0_REG_0			EE_R0
//-------------------------------------------------------------------------------------------------------------------//
//	 EE0_REG_0: 
//-------------------------------------------------------------------------------------------------------------------//
typedef union ee_reg0_u
{
	struct bitFieldCom_s
	{											//  EE0_REG0 bitmap...
		unsigned long	cust_data			:32;	//  [31:0] Data for custoemr CAS parameters
	} bcom;					
	serialFrame	frame;		// standard packet/frame			

	ee_reg0_u()						{ init(0); }																	// instance initializer (consturctor)
	ee_reg0_u(unsigned long c)		{ init(c); }																	// instance initializer (consturctor)
	ee_reg0_u *init(unsigned long c)	{ frame.fields.content = c, frame.fields._address = EE0_REG_0;  return this; }	// clear everything and set the address
	ee_reg0_u *clr(void)				{ frame.fields.content = 0; return this; }										// just clear the bits, leaving the address intact
	ee_reg0_u *reset()				{ frame.fields.content = get_register_default( EE0_REG_0 ); return this; }

} ee_reg0;
typedef	ee_reg0		ee0_reg0;



//--------------------------------------
#define	EE_R1				0x3004
#define	EE0_REG_1			EE_R1
//-------------------------------------------------------------------------------------------------------------------------//
//	 EE0_REG_1
//-------------------------------------------------------------------------------------------------------------------------//
typedef union ee_reg1_u
{
	struct bitFieldCom_s
	{										// EE0_REG_1 bitmap...
		unsigned long	cust_data			:32;	//  [31:0] Data for custoemr CAS parameters
	} bcom;
	serialFrame	frame;		// standard packet/frame

	ee_reg1_u()						{ init(0); }																	// instance initializer (consturctor)
	ee_reg1_u(unsigned long c)		{ init(c); }																	// instance initializer (consturctor)
	ee_reg1_u *init(unsigned long c)	{ frame.fields.content = c, frame.fields._address = EE0_REG_1; return this; }	// clear everything and set the address
	ee_reg1_u *clr(void)				{ frame.fields.content = 0; return this; }										// just clear the bits, leaving the address intact
	ee_reg1_u *reset()				{ frame.fields.content = get_register_default( EE_R1 ); return this; }

} ee_reg1;
typedef	ee_reg1		ee0_reg1;



//--------------------------------------
#define	EE_R2				0x3008
#define	EE0_REG_2			EE_R2
//----------------------------------------------------------------------------------------------------------------------------//
//	EE0_REG_2
//----------------------------------------------------------------------------------------------------------------------------//
typedef union ee_reg2_u
{
	struct bitFieldCom_s
	{										// EE0_REG_2 bitmap...
		unsigned long	cust_data			:32;	//  [31:0] Data for custoemr CAS parameters
	} bcom;
	serialFrame	frame;		// standard packet/frame

	ee_reg2_u()						{ init(0); }																	// instance initializer (consturctor)
	ee_reg2_u(unsigned long c)		{ init(c); }																	// instance initializer (consturctor)
	ee_reg2_u *init(unsigned long c)	{ frame.fields.content = c, frame.fields._address = EE0_REG_2; return this; }	// clear everything and set the address
	ee_reg2_u *clr(void)				{ frame.fields.content = 0; return this; }										// just clear the bits, leaving the address intact
	ee_reg2_u *reset()				{ frame.fields.content = get_register_default( EE0_REG_2 ); return this; }

} ee_reg2;
typedef	ee_reg2		ee0_reg2;



//--------------------------------------
#define	EE_R3				0x300C
#define	EE0_REG_3			EE_R3
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------//
//	 EE0_REG_3
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------//

typedef union ee_reg3_u
{
	struct bitFieldCom_s
	{										// EE0_REG_3 bitmap...
		unsigned long	cust_data			:32;	//  [31:0] Data for custoemr CAS parameters
	} bcom;
	serialFrame	frame;		// standard packet/frame

	ee_reg3_u()						{ init(0); }																	// instance initializer (consturctor)
	ee_reg3_u(unsigned long c)		{ init(c); }																	// instance initializer (consturctor)
	ee_reg3_u *init(unsigned long c)	{ frame.fields.content = c, frame.fields._address = EE0_REG_3; return this; }	// clear everything and set the address
	ee_reg3_u *clr(void)				{ frame.fields.content = 0; return this; }										// just clear the bits, leaving the address intact
	ee_reg3_u *reset()				{ frame.fields.content = get_register_default( EE_R3 ); return this; }

} ee_reg3;
typedef	ee_reg3		ee0_reg3;



//--------------------------------------
#define	EE_R4				0x3010
#define	EE0_REG_4			EE_R4

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------//
//	 EE0_REG_4	
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------//

typedef union ee_reg4_u
{
	struct bitFieldCom_s
	{										// EE0_REG_4 bitmap...
		unsigned long	cust_data			:32;	//  [31:0] Data for custoemr CAS parameters
	} bcom;					
	serialFrame	frame;		// standard packet/frame

	ee_reg4_u()						{ init(0); }																	// instance initializer (consturctor)
	ee_reg4_u(unsigned long c)		{ init(c); }																	// instance initializer (consturctor)
	ee_reg4_u *init(unsigned long c)	{ frame.fields.content = c, frame.fields._address = EE0_REG_4; return this; }	// clear everything and set the address
	ee_reg4_u *clr(void)				{ frame.fields.content = 0; return this; }										// just clear the bits, leaving the address intact
	ee_reg4_u *reset()				{ frame.fields.content = get_register_default( EE_R4 ); return this; }

} ee_reg4;
typedef	ee_reg4		ee0_reg4;









//BELOW ARE THE UNIONS FOR THE EE1 EEOMER SETTINGS

//--------------------------------------
#define	EE_R8				0x1300
#define	EE1_REG_0			EE_R8
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------//
//	 EE1_REG_0	
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------//

typedef union ee_reg8_u
{
	struct bitFieldCom_s
	{										// EE1_REG_0 bitmap...
		unsigned long	cust_data			:32;	//  [31:0] Data for custoemr CAS parameters
	} bcom;					
	serialFrame	frame;		// standard packet/frame

	ee_reg8_u()						{ init(0); }																	// instance initializer (consturctor)
	ee_reg8_u(unsigned long c)		{ init(c); }																	// instance initializer (consturctor)
	ee_reg8_u *init(unsigned long c)	{ frame.fields.content = c, frame.fields._address = EE1_REG_0; return this; }	// clear everything and set the address
	ee_reg8_u *clr(void)				{ frame.fields.content = 0; return this; }										// just clear the bits, leaving the address intact
	ee_reg8_u *reset()				{ frame.fields.content = get_register_default( EE_R8 ); return this; }

} ee_reg8;
typedef	ee_reg8		ee1_reg0;




//--------------------------------------
#define	EE_R9				0x1304
#define	EE1_REG_1			EE_R9
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------//
//	 EE1_REG_1	
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------//

typedef union ee_reg9_u
{
	struct bitFieldCom_s
	{										// EE1_REG_1 bitmap...
		unsigned long	cust_data			:32;	//  [31:0] Data for custoemr CAS parameters
	} bcom;					
	serialFrame	frame;		// standard packet/frame

	ee_reg9_u()						{ init(0); }																	// instance initializer (consturctor)
	ee_reg9_u(unsigned long c)		{ init(c); }																	// instance initializer (consturctor)
	ee_reg9_u *init(unsigned long c)	{ frame.fields.content = c, frame.fields._address = EE1_REG_1; return this; }	// clear everything and set the address
	ee_reg9_u *clr(void)				{ frame.fields.content = 0; return this; }										// just clear the bits, leaving the address intact
	ee_reg9_u *reset()				{ frame.fields.content = get_register_default( EE_R9 ); return this; }

} ee_reg9;
typedef	ee_reg9		ee1_reg1;



//--------------------------------------
#define	EE_R10			0x1308
#define	EE1_REG_2			EE_R10
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------//
//	 EE1_REG_2	
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------//

typedef union ee_reg10_u
{
	struct bitFieldCom_s
	{										// EE1_REG_2 bitmap...
		unsigned long	cust_data			:32;	//  [31:0] Data for custoemr CAS parameters
	} bcom;					
	serialFrame	frame;		// standard packet/frame

	ee_reg10_u()						{ init(0); }																	// instance initializer (consturctor)
	ee_reg10_u(unsigned long c)		{ init(c); }																	// instance initializer (consturctor)
	ee_reg10_u *init(unsigned long c)	{ frame.fields.content = c, frame.fields._address = EE1_REG_2; return this; }	// clear everything and set the address
	ee_reg10_u *clr(void)				{ frame.fields.content = 0; return this; }										// just clear the bits, leaving the address intact
	ee_reg10_u *reset()				{ frame.fields.content = get_register_default( EE_R10 ); return this; }

} ee_reg10;
typedef	ee_reg10		ee1_reg2;



//--------------------------------------
#define	EE_R11			0x130C
#define	EE1_REG_3			EE_R11
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------//
//	 EE1_REG_3	
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------//

typedef union ee_reg11_u
{
	struct bitFieldCom_s
	{										// EE1_REG_3 bitmap...
		unsigned long	cust_data			:32;	//  [31:0] Data for custoemr CAS parameters
	} bcom;					
	serialFrame	frame;		// standard packet/frame

	ee_reg11_u()						{ init(0); }																	// instance initializer (consturctor)
	ee_reg11_u(unsigned long c)		{ init(c); }																	// instance initializer (consturctor)
	ee_reg11_u *init(unsigned long c)	{ frame.fields.content = c, frame.fields._address = EE1_REG_3; return this; }	// clear everything and set the address
	ee_reg11_u *clr(void)				{ frame.fields.content = 0; return this; }										// just clear the bits, leaving the address intact
	ee_reg11_u *reset()				{ frame.fields.content = get_register_default( EE_R11 ); return this; }

} ee_reg11;
typedef	ee_reg11		ee1_reg3;



//--------------------------------------
#define	EE_R12			0x1310
#define	EE1_REG_4			EE_R12
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------//
//	 EE1_REG_4	
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------//

typedef union ee_reg12_u
{
	struct bitFieldCom_s
	{										// EE1_REG_4 bitmap...
		unsigned long	cust_data			:32;	//  [31:0] Data for custoemr CAS parameters
	} bcom;					
	serialFrame	frame;		// standard packet/frame

	ee_reg12_u()						{ init(0); }																	// instance initializer (consturctor)
	ee_reg12_u(unsigned long c)		{ init(c); }																	// instance initializer (consturctor)
	ee_reg12_u *init(unsigned long c)	{ frame.fields.content = c, frame.fields._address = EE1_REG_4; return this; }	// clear everything and set the address
	ee_reg12_u *clr(void)				{ frame.fields.content = 0; return this; }										// just clear the bits, leaving the address intact
	ee_reg12_u *reset()				{ frame.fields.content = get_register_default( EE_R12 ); return this; }

} ee_reg12;
typedef	ee_reg12		ee1_reg4;



//--------------------------------------
#define	EE_R13			0x1314
#define	EE1_REG_5			EE_R13
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------//
//	 EE1_REG_5	
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------//

typedef union ee_reg13_u
{
	struct bitFieldCom_s
	{										// EE1_REG_5 bitmap...
		unsigned long	cust_data			:32;	//  [31:0] Data for custoemr CAS parameters
	} bcom;					
	serialFrame	frame;		// standard packet/frame

	ee_reg13_u()						{ init(0); }																	// instance initializer (consturctor)
	ee_reg13_u(unsigned long c)		{ init(c); }																	// instance initializer (consturctor)
	ee_reg13_u *init(unsigned long c)	{ frame.fields.content = c, frame.fields._address = EE1_REG_5; return this; }	// clear everything and set the address
	ee_reg13_u *clr(void)				{ frame.fields.content = 0; return this; }										// just clear the bits, leaving the address intact
	ee_reg13_u *reset()				{ frame.fields.content = get_register_default( EE_R13 ); return this; }

} ee_reg13;
typedef	ee_reg13		ee1_reg5;



//--------------------------------------
#define	EE_R14			0x1318
#define	EE1_REG_6			EE_R14
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------//
//	 EE1_REG_6	
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------//

typedef union ee_reg14_u
{
	struct bitFieldCom_s
	{										// EE1_REG_6 bitmap...
		unsigned long	cust_data			:32;	//  [31:0] Data for custoemr CAS parameters
	} bcom;					
	serialFrame	frame;		// standard packet/frame

	ee_reg14_u()						{ init(0); }																	// instance initializer (consturctor)
	ee_reg14_u(unsigned long c)		{ init(c); }																	// instance initializer (consturctor)
	ee_reg14_u *init(unsigned long c)	{ frame.fields.content = c, frame.fields._address = EE1_REG_6; return this; }	// clear everything and set the address
	ee_reg14_u *clr(void)				{ frame.fields.content = 0; return this; }										// just clear the bits, leaving the address intact
	ee_reg14_u *reset()				{ frame.fields.content = get_register_default( EE_R14 ); return this; }

} ee_reg14;
typedef	ee_reg14		ee1_reg6;



//--------------------------------------
#define	EE_R15			0x131C
#define	EE1_REG_7			EE_R15
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------//
//	 EE1_REG_7	
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------//

typedef union ee_reg15_u
{
	struct bitFieldCom_s
	{										// EE1_REG_7 bitmap...
		unsigned long	cust_data			:32;	//  [31:0] Data for custoemr CAS parameters
	} bcom;					
	serialFrame	frame;		// standard packet/frame

	ee_reg15_u()						{ init(0); }																	// instance initializer (consturctor)
	ee_reg15_u(unsigned long c)		{ init(c); }																	// instance initializer (consturctor)
	ee_reg15_u *init(unsigned long c)	{ frame.fields.content = c, frame.fields._address = EE1_REG_7; return this; }	// clear everything and set the address
	ee_reg15_u *clr(void)				{ frame.fields.content = 0; return this; }										// just clear the bits, leaving the address intact
	ee_reg15_u *reset()				{ frame.fields.content = get_register_default( EE_R15 ); return this; }

} ee_reg15;
typedef	ee_reg15		ee1_reg7;



//--------------------------------------
#define	EE_R16			0x1320
#define	EE1_REG_8			EE_R16
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------//
//	 EE1_REG_8	
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------//

typedef union ee_reg16_u
{
	struct bitFieldCom_s
	{										// EE1_REG_8 bitmap...
		unsigned long	cust_data			:32;	//  [31:0] Data for custoemr CAS parameters
	} bcom;					
	serialFrame	frame;		// standard packet/frame

	ee_reg16_u()						{ init(0); }																	// instance initializer (consturctor)
	ee_reg16_u(unsigned long c)		{ init(c); }																	// instance initializer (consturctor)
	ee_reg16_u *init(unsigned long c)	{ frame.fields.content = c, frame.fields._address = EE1_REG_8; return this; }	// clear everything and set the address
	ee_reg16_u *clr(void)				{ frame.fields.content = 0; return this; }										// just clear the bits, leaving the address intact
	ee_reg16_u *reset()				{ frame.fields.content = get_register_default( EE_R16 ); return this; }

} ee_reg16;
typedef	ee_reg16		ee1_reg8;



//--------------------------------------
#define	EE_R17			0x1324
#define	EE1_REG_9			EE_R17
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------//
//	 EE1_REG_9	
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------//

typedef union ee_reg17_u
{
	struct bitFieldCom_s
	{										// EE1_REG_9 bitmap...
		unsigned long	cust_data			:32;	//  [31:0] Data for custoemr CAS parameters
	} bcom;					
	serialFrame	frame;		// standard packet/frame

	ee_reg17_u()						{ init(0); }																	// instance initializer (consturctor)
	ee_reg17_u(unsigned long c)		{ init(c); }																	// instance initializer (consturctor)
	ee_reg17_u *init(unsigned long c)	{ frame.fields.content = c, frame.fields._address = EE1_REG_9; return this; }	// clear everything and set the address
	ee_reg17_u *clr(void)				{ frame.fields.content = 0; return this; }										// just clear the bits, leaving the address intact
	ee_reg17_u *reset()				{ frame.fields.content = get_register_default( EE_R17 ); return this; }

} ee_reg17;
typedef	ee_reg17		ee1_reg9;



//--------------------------------------
#define	EE_R18			0x1328
#define	EE1_REG_10			EE_R18
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------//
//	 EE1_REG_10	
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------//

typedef union ee_reg18_u
{
	struct bitFieldCom_s
	{										// EE1_REG_10 bitmap...
		unsigned long	cust_data			:32;	//  [31:0] Data for custoemr CAS parameters
	} bcom;					
	serialFrame	frame;		// standard packet/frame

	ee_reg18_u()						{ init(0); }																	// instance initializer (consturctor)
	ee_reg18_u(unsigned long c)		{ init(c); }																	// instance initializer (consturctor)
	ee_reg18_u *init(unsigned long c)	{ frame.fields.content = c, frame.fields._address = EE1_REG_10; return this; }	// clear everything and set the address
	ee_reg18_u *clr(void)				{ frame.fields.content = 0; return this; }										// just clear the bits, leaving the address intact
	ee_reg18_u *reset()				{ frame.fields.content = get_register_default( EE_R18 ); return this; }

} ee_reg18;
typedef	ee_reg18		ee1_reg10;



//--------------------------------------
#define	EE_R19			0x132C
#define	EE1_REG_11			EE_R19
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------//
//	 EE1_REG_11	
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------//

typedef union ee_reg19_u
{
	struct bitFieldCom_s
	{										// EE1_REG_11 bitmap...
		unsigned long	cust_data			:32;	//  [31:0] Data for custoemr CAS parameters
	} bcom;					
	serialFrame	frame;		// standard packet/frame

	ee_reg19_u()						{ init(0); }																	// instance initializer (consturctor)
	ee_reg19_u(unsigned long c)		{ init(c); }																	// instance initializer (consturctor)
	ee_reg19_u *init(unsigned long c)	{ frame.fields.content = c, frame.fields._address = EE1_REG_11; return this; }	// clear everything and set the address
	ee_reg19_u *clr(void)				{ frame.fields.content = 0; return this; }										// just clear the bits, leaving the address intact
	ee_reg19_u *reset()				{ frame.fields.content = get_register_default( EE_R19 ); return this; }

} ee_reg19;
typedef	ee_reg19		ee1_reg11;



//--------------------------------------
#define	EE_R20			0x1330
#define	EE1_REG_12			EE_R20
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------//
//	 EE1_REG_12	
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------//

typedef union ee_reg20_u
{
	struct bitFieldCom_s
	{										// EE1_REG_12 bitmap...
		unsigned long	cust_data			:32;	//  [31:0] Data for custoemr CAS parameters
	} bcom;					
	serialFrame	frame;		// standard packet/frame

	ee_reg20_u()						{ init(0); }																	// instance initializer (consturctor)
	ee_reg20_u(unsigned long c)		{ init(c); }																	// instance initializer (consturctor)
	ee_reg20_u *init(unsigned long c)	{ frame.fields.content = c, frame.fields._address = EE1_REG_12; return this; }	// clear everything and set the address
	ee_reg20_u *clr(void)				{ frame.fields.content = 0; return this; }										// just clear the bits, leaving the address intact
	ee_reg20_u *reset()				{ frame.fields.content = get_register_default( EE_R20 ); return this; }

} ee_reg20;
typedef	ee_reg20		ee1_reg12;



//--------------------------------------
#define	EE_R21			0x1334
#define	EE1_REG_13			EE_R21
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------//
//	 EE1_REG_13	
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------//

typedef union ee_reg21_u
{
	struct bitFieldCom_s
	{										// EE1_REG_13 bitmap...
		unsigned long	cust_data			:32;	//  [31:0] Data for custoemr CAS parameters
	} bcom;					
	serialFrame	frame;		// standard packet/frame

	ee_reg21_u()						{ init(0); }																	// instance initializer (consturctor)
	ee_reg21_u(unsigned long c)		{ init(c); }																	// instance initializer (consturctor)
	ee_reg21_u *init(unsigned long c)	{ frame.fields.content = c, frame.fields._address = EE1_REG_13; return this; }	// clear everything and set the address
	ee_reg21_u *clr(void)				{ frame.fields.content = 0; return this; }										// just clear the bits, leaving the address intact
	ee_reg21_u *reset()				{ frame.fields.content = get_register_default( EE_R21 ); return this; }

} ee_reg21;
typedef	ee_reg21		ee1_reg13;



//--------------------------------------
#define	EE_R22			0x1338
#define	EE1_REG_14			EE_R22
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------//
//	 EE1_REG_14	
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------//

typedef union ee_reg22_u
{
	struct bitFieldCom_s
	{										// EE1_REG_14 bitmap...
		unsigned long	cust_data			:32;	//  [31:0] Data for custoemr CAS parameters
	} bcom;					
	serialFrame	frame;		// standard packet/frame

	ee_reg22_u()						{ init(0); }																	// instance initializer (consturctor)
	ee_reg22_u(unsigned long c)		{ init(c); }																	// instance initializer (consturctor)
	ee_reg22_u *init(unsigned long c)	{ frame.fields.content = c, frame.fields._address = EE1_REG_14; return this; }	// clear everything and set the address
	ee_reg22_u *clr(void)				{ frame.fields.content = 0; return this; }										// just clear the bits, leaving the address intact
	ee_reg22_u *reset()				{ frame.fields.content = get_register_default( EE_R22 ); return this; }

} ee_reg22;
typedef	ee_reg22		ee1_reg14;



//--------------------------------------
#define	EE_R23			0x133C
#define	EE1_REG_15			EE_R23
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------//
//	 EE1_REG_15	
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------//

typedef union ee_reg23_u
{
	struct bitFieldCom_s
	{										// EE1_REG_15 bitmap...
		unsigned long	cust_data			:32;	//  [31:0] Data for custoemr CAS parameters
	} bcom;					
	serialFrame	frame;		// standard packet/frame

	ee_reg23_u()						{ init(0); }																	// instance initializer (consturctor)
	ee_reg23_u(unsigned long c)		{ init(c); }																	// instance initializer (consturctor)
	ee_reg23_u *init(unsigned long c)	{ frame.fields.content = c, frame.fields._address = EE1_REG_15; return this; }	// clear everything and set the address
	ee_reg23_u *clr(void)				{ frame.fields.content = 0; return this; }										// just clear the bits, leaving the address intact
	ee_reg23_u *reset()				{ frame.fields.content = get_register_default( EE_R23 ); return this; }

} ee_reg23;
typedef	ee_reg23		ee1_reg15;



//--------------------------------------
#define	EE_R24			0x1340
#define	EE1_REG_16			EE_R24
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------//
//	 EE1_REG_16	
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------//

typedef union ee_reg24_u
{
	struct bitFieldCom_s
	{										// EE1_REG_16 bitmap...
		unsigned long	cust_data			:32;	//  [31:0] Data for custoemr CAS parameters
	} bcom;					
	serialFrame	frame;		// standard packet/frame

	ee_reg24_u()						{ init(0); }																	// instance initializer (consturctor)
	ee_reg24_u(unsigned long c)		{ init(c); }																	// instance initializer (consturctor)
	ee_reg24_u *init(unsigned long c)	{ frame.fields.content = c, frame.fields._address = EE1_REG_16; return this; }	// clear everything and set the address
	ee_reg24_u *clr(void)				{ frame.fields.content = 0; return this; }										// just clear the bits, leaving the address intact
	ee_reg24_u *reset()				{ frame.fields.content = get_register_default( EE_R24 ); return this; }

} ee_reg24;
typedef	ee_reg24		ee1_reg16;



//--------------------------------------
#define	EE_R25			0x1344
#define	EE1_REG_17			EE_R25
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------//
//	 EE1_REG_17	
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------//

typedef union ee_reg25_u
{
	struct bitFieldCom_s
	{										// EE1_REG_17 bitmap...
		unsigned long	cust_data			:32;	//  [31:0] Data for custoemr CAS parameters
	} bcom;					
	serialFrame	frame;		// standard packet/frame

	ee_reg25_u()						{ init(0); }																	// instance initializer (consturctor)
	ee_reg25_u(unsigned long c)		{ init(c); }																	// instance initializer (consturctor)
	ee_reg25_u *init(unsigned long c)	{ frame.fields.content = c, frame.fields._address = EE1_REG_17; return this; }	// clear everything and set the address
	ee_reg25_u *clr(void)				{ frame.fields.content = 0; return this; }										// just clear the bits, leaving the address intact
	ee_reg25_u *reset()				{ frame.fields.content = get_register_default( EE_R25 ); return this; }

} ee_reg25;
typedef	ee_reg25		ee1_reg17;



//--------------------------------------
#define	EE_R26			0x1348
#define	EE1_REG_18			EE_R26
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------//
//	 EE1_REG_18	
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------//

typedef union ee_reg26_u
{
	struct bitFieldCom_s
	{										// EE1_REG_18 bitmap...
		unsigned long	cust_data			:32;	//  [31:0] Data for custoemr CAS parameters
	} bcom;					
	serialFrame	frame;		// standard packet/frame

	ee_reg26_u()						{ init(0); }																	// instance initializer (consturctor)
	ee_reg26_u(unsigned long c)		{ init(c); }																	// instance initializer (consturctor)
	ee_reg26_u *init(unsigned long c)	{ frame.fields.content = c, frame.fields._address = EE1_REG_18; return this; }	// clear everything and set the address
	ee_reg26_u *clr(void)				{ frame.fields.content = 0; return this; }										// just clear the bits, leaving the address intact
	ee_reg26_u *reset()				{ frame.fields.content = get_register_default( EE_R26 ); return this; }

} ee_reg26;
typedef	ee_reg26		ee1_reg18;



//--------------------------------------
#define	EE_R27			0x134C
#define	EE1_REG_19			EE_R27
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------//
//	 EE1_REG_19	
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------//

typedef union ee_reg27_u
{
	struct bitFieldCom_s
	{										// EE1_REG_19 bitmap...
		unsigned long	cust_data			:32;	//  [31:0] Data for custoemr CAS parameters
	} bcom;					
	serialFrame	frame;		// standard packet/frame

	ee_reg27_u()						{ init(0); }																	// instance initializer (consturctor)
	ee_reg27_u(unsigned long c)		{ init(c); }																	// instance initializer (consturctor)
	ee_reg27_u *init(unsigned long c)	{ frame.fields.content = c, frame.fields._address = EE1_REG_19; return this; }	// clear everything and set the address
	ee_reg27_u *clr(void)				{ frame.fields.content = 0; return this; }										// just clear the bits, leaving the address intact
	ee_reg27_u *reset()				{ frame.fields.content = get_register_default( EE_R27 ); return this; }

} ee_reg27;
typedef	ee_reg27		ee1_reg19;



//--------------------------------------
#define	EE_R28			0x1350
#define	EE1_REG_20			EE_R28
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------//
//	 EE1_REG_20	
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------//

typedef union ee_reg28_u
{
	struct bitFieldCom_s
	{										// EE1_REG_20 bitmap...
		unsigned long	cust_data			:32;	//  [31:0] Data for custoemr CAS parameters
	} bcom;					
	serialFrame	frame;		// standard packet/frame

	ee_reg28_u()						{ init(0); }																	// instance initializer (consturctor)
	ee_reg28_u(unsigned long c)		{ init(c); }																	// instance initializer (consturctor)
	ee_reg28_u *init(unsigned long c)	{ frame.fields.content = c, frame.fields._address = EE1_REG_20; return this; }	// clear everything and set the address
	ee_reg28_u *clr(void)				{ frame.fields.content = 0; return this; }										// just clear the bits, leaving the address intact
	ee_reg28_u *reset()				{ frame.fields.content = get_register_default( EE_R28 ); return this; }

} ee_reg28;
typedef	ee_reg28		ee1_reg20;



//--------------------------------------
#define	EE_R29			0x1354
#define	EE1_REG_21			EE_R29
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------//
//	 EE1_REG_21	
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------//

typedef union ee_reg29_u
{
	struct bitFieldCom_s
	{										// EE1_REG_21 bitmap...
		unsigned long	cust_data			:32;	//  [31:0] Data for custoemr CAS parameters
	} bcom;					
	serialFrame	frame;		// standard packet/frame

	ee_reg29_u()						{ init(0); }																	// instance initializer (consturctor)
	ee_reg29_u(unsigned long c)		{ init(c); }																	// instance initializer (consturctor)
	ee_reg29_u *init(unsigned long c)	{ frame.fields.content = c, frame.fields._address = EE1_REG_21; return this; }	// clear everything and set the address
	ee_reg29_u *clr(void)				{ frame.fields.content = 0; return this; }										// just clear the bits, leaving the address intact
	ee_reg29_u *reset()				{ frame.fields.content = get_register_default( EE_R29 ); return this; }

} ee_reg29;
typedef	ee_reg29		ee1_reg21;



//--------------------------------------
#define	EE_R30			0x1358
#define	EE1_REG_22			EE_R30
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------//
//	 EE1_REG_22	
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------//

typedef union ee_reg30_u
{
	struct bitFieldCom_s
	{										// EE1_REG_22 bitmap...
		unsigned long	cust_data			:32;	//  [31:0] Data for custoemr CAS parameters
	} bcom;					
	serialFrame	frame;		// standard packet/frame

	ee_reg30_u()						{ init(0); }																	// instance initializer (consturctor)
	ee_reg30_u(unsigned long c)		{ init(c); }																	// instance initializer (consturctor)
	ee_reg30_u *init(unsigned long c)	{ frame.fields.content = c, frame.fields._address = EE1_REG_22; return this; }	// clear everything and set the address
	ee_reg30_u *clr(void)				{ frame.fields.content = 0; return this; }										// just clear the bits, leaving the address intact
	ee_reg30_u *reset()				{ frame.fields.content = get_register_default( EE_R30 ); return this; }

} ee_reg30;
typedef	ee_reg30		ee1_reg22;



//--------------------------------------
#define	EE_R31			0x135C
#define	EE1_REG_23			EE_R31
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------//
//	 EE1_REG_23	
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------//

typedef union ee_reg31_u
{
	struct bitFieldCom_s
	{										// EE1_REG_23 bitmap...
		unsigned long	cust_data			:32;	//  [31:0] Data for custoemr CAS parameters
	} bcom;					
	serialFrame	frame;		// standard packet/frame

	ee_reg31_u()						{ init(0); }																	// instance initializer (consturctor)
	ee_reg31_u(unsigned long c)		{ init(c); }																	// instance initializer (consturctor)
	ee_reg31_u *init(unsigned long c)	{ frame.fields.content = c, frame.fields._address = EE1_REG_23; return this; }	// clear everything and set the address
	ee_reg31_u *clr(void)				{ frame.fields.content = 0; return this; }										// just clear the bits, leaving the address intact
	ee_reg31_u *reset()				{ frame.fields.content = get_register_default( EE_R31 ); return this; }

} ee_reg31;
typedef	ee_reg31		ee1_reg23;



//--------------------------------------
#define	EE_R32			0x1360
#define	EE1_REG_24			EE_R32
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------//
//	 EE1_REG_24	
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------//

typedef union ee_reg32_u
{
	struct bitFieldCom_s
	{										// EE1_REG_24 bitmap...
		unsigned long	cust_data			:32;	//  [31:0] Data for custoemr CAS parameters
	} bcom;					
	serialFrame	frame;		// standard packet/frame

	ee_reg32_u()						{ init(0); }																	// instance initializer (consturctor)
	ee_reg32_u(unsigned long c)		{ init(c); }																	// instance initializer (consturctor)
	ee_reg32_u *init(unsigned long c)	{ frame.fields.content = c, frame.fields._address = EE1_REG_24; return this; }	// clear everything and set the address
	ee_reg32_u *clr(void)				{ frame.fields.content = 0; return this; }										// just clear the bits, leaving the address intact
	ee_reg32_u *reset()				{ frame.fields.content = get_register_default( EE_R32 ); return this; }

} ee_reg32;
typedef	ee_reg32		ee1_reg24;



//--------------------------------------
#define	EE_R33			0x1364
#define	EE1_REG_25			EE_R33
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------//
//	 EE1_REG_25	
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------//

typedef union ee_reg33_u
{
	struct bitFieldCom_s
	{										// EE1_REG_25 bitmap...
		unsigned long	cust_data			:32;	//  [31:0] Data for custoemr CAS parameters
	} bcom;					
	serialFrame	frame;		// standard packet/frame

	ee_reg33_u()						{ init(0); }																	// instance initializer (consturctor)
	ee_reg33_u(unsigned long c)		{ init(c); }																	// instance initializer (consturctor)
	ee_reg33_u *init(unsigned long c)	{ frame.fields.content = c, frame.fields._address = EE1_REG_25; return this; }	// clear everything and set the address
	ee_reg33_u *clr(void)				{ frame.fields.content = 0; return this; }										// just clear the bits, leaving the address intact
	ee_reg33_u *reset()				{ frame.fields.content = get_register_default( EE_R33 ); return this; }

} ee_reg33;
typedef	ee_reg33		ee1_reg25;



//--------------------------------------
#define	EE_R34			0x1368
#define	EE1_REG_26			EE_R34
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------//
//	 EE1_REG_26	
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------//

typedef union ee_reg34_u
{
	struct bitFieldCom_s
	{										// EE1_REG_26 bitmap...
		unsigned long	cust_data			:32;	//  [31:0] Data for custoemr CAS parameters
	} bcom;					
	serialFrame	frame;		// standard packet/frame

	ee_reg34_u()						{ init(0); }																	// instance initializer (consturctor)
	ee_reg34_u(unsigned long c)		{ init(c); }																	// instance initializer (consturctor)
	ee_reg34_u *init(unsigned long c)	{ frame.fields.content = c, frame.fields._address = EE1_REG_26; return this; }	// clear everything and set the address
	ee_reg34_u *clr(void)				{ frame.fields.content = 0; return this; }										// just clear the bits, leaving the address intact
	ee_reg34_u *reset()				{ frame.fields.content = get_register_default( EE_R34 ); return this; }

} ee_reg34;
typedef	ee_reg34		ee1_reg26;



//--------------------------------------
#define	EE_R35			0x136C
#define	EE1_REG_27			EE_R35
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------//
//	 EE1_REG_27	
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------//

typedef union ee_reg35_u
{
	struct bitFieldCom_s
	{										// EE1_REG_27 bitmap...
		unsigned long	cust_data			:32;	//  [31:0] Data for custoemr CAS parameters
	} bcom;					
	serialFrame	frame;		// standard packet/frame

	ee_reg35_u()						{ init(0); }																	// instance initializer (consturctor)
	ee_reg35_u(unsigned long c)		{ init(c); }																	// instance initializer (consturctor)
	ee_reg35_u *init(unsigned long c)	{ frame.fields.content = c, frame.fields._address = EE1_REG_27; return this; }	// clear everything and set the address
	ee_reg35_u *clr(void)				{ frame.fields.content = 0; return this; }										// just clear the bits, leaving the address intact
	ee_reg35_u *reset()				{ frame.fields.content = get_register_default( EE_R35 ); return this; }

} ee_reg35;
typedef	ee_reg35		ee1_reg27;



//--------------------------------------
#define	EE_R36			0x1370
#define	EE1_REG_28			EE_R36
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------//
//	 EE1_REG_28	
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------//

typedef union ee_reg36_u
{
	struct bitFieldCom_s
	{										// EE1_REG_28 bitmap...
		unsigned long	cust_data			:32;	//  [31:0] Data for custoemr CAS parameters
	} bcom;					
	serialFrame	frame;		// standard packet/frame

	ee_reg36_u()						{ init(0); }																	// instance initializer (consturctor)
	ee_reg36_u(unsigned long c)		{ init(c); }																	// instance initializer (consturctor)
	ee_reg36_u *init(unsigned long c)	{ frame.fields.content = c, frame.fields._address = EE1_REG_28; return this; }	// clear everything and set the address
	ee_reg36_u *clr(void)				{ frame.fields.content = 0; return this; }										// just clear the bits, leaving the address intact
	ee_reg36_u *reset()				{ frame.fields.content = get_register_default( EE_R36 ); return this; }

} ee_reg36;
typedef	ee_reg36		ee1_reg28;



//--------------------------------------
#define	EE_R37			0x1374
#define	EE1_REG_29			EE_R37
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------//
//	 EE1_REG_29	
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------//

typedef union ee_reg37_u
{
	struct bitFieldCom_s
	{										// EE1_REG_29 bitmap...
		unsigned long	cust_data			:32;	//  [31:0] Data for custoemr CAS parameters
	} bcom;					
	serialFrame	frame;		// standard packet/frame

	ee_reg37_u()						{ init(0); }																	// instance initializer (consturctor)
	ee_reg37_u(unsigned long c)		{ init(c); }																	// instance initializer (consturctor)
	ee_reg37_u *init(unsigned long c)	{ frame.fields.content = c, frame.fields._address = EE1_REG_29; return this; }	// clear everything and set the address
	ee_reg37_u *clr(void)				{ frame.fields.content = 0; return this; }										// just clear the bits, leaving the address intact
	ee_reg37_u *reset()				{ frame.fields.content = get_register_default( EE_R37 ); return this; }

} ee_reg37;
typedef	ee_reg37		ee1_reg29;



//--------------------------------------
#define	EE_R38			0x1378
#define	EE1_REG_30			EE_R38
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------//
//	 EE1_REG_30	
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------//

typedef union ee_reg38_u
{
	struct bitFieldCom_s
	{										// EE1_REG_30 bitmap...
		unsigned long	cust_data			:32;	//  [31:0] Data for custoemr CAS parameters
	} bcom;					
	serialFrame	frame;		// standard packet/frame

	ee_reg38_u()						{ init(0); }																	// instance initializer (consturctor)
	ee_reg38_u(unsigned long c)		{ init(c); }																	// instance initializer (consturctor)
	ee_reg38_u *init(unsigned long c)	{ frame.fields.content = c, frame.fields._address = EE1_REG_30; return this; }	// clear everything and set the address
	ee_reg38_u *clr(void)				{ frame.fields.content = 0; return this; }										// just clear the bits, leaving the address intact
	ee_reg38_u *reset()				{ frame.fields.content = get_register_default( EE_R38 ); return this; }

} ee_reg38;
typedef	ee_reg38		ee1_reg30;



//--------------------------------------
#define	EE_R39			0x137C
#define	EE1_REG_31			EE_R39
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------//
//	 EE1_REG_31	
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------//

typedef union ee_reg39_u
{
	struct bitFieldCom_s
	{										// EE1_REG_31 bitmap...
		unsigned long	cust_data			:32;	//  [31:0] Data for custoemr CAS parameters
	} bcom;					
	serialFrame	frame;		// standard packet/frame

	ee_reg39_u()						{ init(0); }																	// instance initializer (consturctor)
	ee_reg39_u(unsigned long c)		{ init(c); }																	// instance initializer (consturctor)
	ee_reg39_u *init(unsigned long c)	{ frame.fields.content = c, frame.fields._address = EE1_REG_31; return this; }	// clear everything and set the address
	ee_reg39_u *clr(void)				{ frame.fields.content = 0; return this; }										// just clear the bits, leaving the address intact
	ee_reg39_u *reset()				{ frame.fields.content = get_register_default( EE_R39 ); return this; }

} ee_reg39;
typedef	ee_reg39		ee1_reg31;













///////
class CEERegs
{
public:
	CEERegs()	{ init(); }
   ~CEERegs()	{ init(); }

	CEERegs *init(void) 				// clear the shadow memory for the registers; init addresses
	{
		ee0_reg0.init(0);					
		ee0_reg1.init(0);					
		ee0_reg2.init(0);					
		ee0_reg3.init(0);					
		ee0_reg4.init(0);					
		ee1_reg0.init(0);					
		ee1_reg1.init(0);					
		ee1_reg2.init(0);					
		ee1_reg3.init(0);					
		ee1_reg4.init(0);					
		ee1_reg5.init(0);
		ee1_reg6.init(0);
		ee1_reg7.init(0);
		ee1_reg8.init(0);
		ee1_reg9.init(0);
		ee1_reg10.init(0);
		ee1_reg11.init(0);
		ee1_reg12.init(0);
		ee1_reg13.init(0);
		ee1_reg14.init(0);
		ee1_reg15.init(0);
		ee1_reg16.init(0);
		ee1_reg17.init(0);
		ee1_reg18.init(0);
		ee1_reg19.init(0);
		ee1_reg20.init(0);
		ee1_reg21.init(0);
		ee1_reg22.init(0);
		ee1_reg23.init(0);
		ee1_reg24.init(0);
		ee1_reg25.init(0);
		ee1_reg26.init(0);
		ee1_reg27.init(0);
		ee1_reg28.init(0);
		ee1_reg29.init(0);
		ee1_reg30.init(0);
		ee1_reg31.init(0);
		return this;
	}

	CEERegs *clr(void) 				// clear the content in the shadow memory
	{
		ee0_reg0;					
		ee0_reg1;					
		ee0_reg2;					
		ee0_reg3;					
		ee0_reg4;					
		ee1_reg0;
		ee1_reg1;
		ee1_reg2;
		ee1_reg3;
		ee1_reg4;
		ee1_reg5;
		ee1_reg6;
		ee1_reg7;
		ee1_reg8;
		ee1_reg9;
		ee1_reg10;
		ee1_reg11;
		ee1_reg12;
		ee1_reg13;
		ee1_reg14;
		ee1_reg15;
		ee1_reg16;
		ee1_reg17;
		ee1_reg18;
		ee1_reg19;
		ee1_reg20;
		ee1_reg21;
		ee1_reg22;
		ee1_reg23;
		ee1_reg24;
		ee1_reg25;
		ee1_reg26;
		ee1_reg27;
		ee1_reg28;
		ee1_reg29;
		ee1_reg30;
		ee1_reg31;
		return this;
	}

	CEERegs *reset(void)
	{
		ee0_reg0.reset();			
		ee0_reg1.reset();			
		ee0_reg2.reset();			
		ee0_reg3.reset();			
		ee0_reg4.reset();			
		ee1_reg0.reset();
		ee1_reg1.reset();
		ee1_reg2.reset();
		ee1_reg3.reset();
		ee1_reg4.reset();
		ee1_reg5.reset();
		ee1_reg6.reset();
		ee1_reg7.reset();
		ee1_reg8.reset();
		ee1_reg9.reset();
		ee1_reg10.reset();
		ee1_reg11.reset();
		ee1_reg12.reset();
		ee1_reg13.reset();
		ee1_reg14.reset();
		ee1_reg15.reset();
		ee1_reg16.reset();
		ee1_reg17.reset();
		ee1_reg18.reset();
		ee1_reg19.reset();
		ee1_reg20.reset();
		ee1_reg21.reset();
		ee1_reg22.reset();
		ee1_reg23.reset();
		ee1_reg24.reset();
		ee1_reg25.reset();
		ee1_reg26.reset();
		ee1_reg27.reset();
		ee1_reg28.reset();
		ee1_reg29.reset();
		ee1_reg30.reset();
		ee1_reg31.reset();
		return this;
	}


//------------------------------------------
// Shadow memory for ee_reg registers
public:
	ee_reg0		ee0_reg0;	
	ee_reg1		ee0_reg1;	
	ee_reg2		ee0_reg2;	
	ee_reg3		ee0_reg3;	
	ee_reg4		ee0_reg4;
	ee_reg8		ee1_reg0;
	ee_reg9		ee1_reg1;
	ee_reg10		ee1_reg2;
	ee_reg11		ee1_reg3;
	ee_reg12		ee1_reg4;
	ee_reg13		ee1_reg5;
	ee_reg14		ee1_reg6;
	ee_reg15		ee1_reg7;
	ee_reg16		ee1_reg8;
	ee_reg17		ee1_reg9;
	ee_reg18		ee1_reg10;
	ee_reg19		ee1_reg11;
	ee_reg20		ee1_reg12;
	ee_reg21		ee1_reg13;
	ee_reg22		ee1_reg14;
	ee_reg23		ee1_reg15;
	ee_reg24		ee1_reg16;
	ee_reg25		ee1_reg17;
	ee_reg26		ee1_reg18;
	ee_reg27		ee1_reg19;
	ee_reg28		ee1_reg20;
	ee_reg29		ee1_reg21;
	ee_reg30		ee1_reg22;
	ee_reg31		ee1_reg23;
	ee_reg32		ee1_reg24;
	ee_reg33		ee1_reg25;
	ee_reg34		ee1_reg26;
	ee_reg35		ee1_reg27;
	ee_reg36		ee1_reg28;
	ee_reg37		ee1_reg29;
	ee_reg38		ee1_reg30;
	ee_reg39		ee1_reg31;		

};

typedef union pEERegs_u
{
	ee0_reg0			*ee0_reg0;	
	ee0_reg1			*ee0_reg1;	
	ee0_reg2			*ee0_reg2;	
	ee0_reg3			*ee0_reg3;
	ee0_reg4			*ee0_reg4;
	ee1_reg0			*ee1_reg0;
	ee1_reg1			*ee1_reg1;
	ee1_reg2			*ee1_reg2;
	ee1_reg3			*ee1_reg3;
	ee1_reg4			*ee1_reg4;
	ee1_reg5			*ee1_reg5;
	ee1_reg6			*ee1_reg6;
	ee1_reg7			*ee1_reg7;
	ee1_reg8			*ee1_reg8;
	ee1_reg9			*ee1_reg9;
	ee1_reg10			*ee1_reg10;
	ee1_reg11			*ee1_reg11;
	ee1_reg12			*ee1_reg12;
	ee1_reg13			*ee1_reg13;
	ee1_reg14			*ee1_reg14;
	ee1_reg15			*ee1_reg15;
	ee1_reg16			*ee1_reg16;
	ee1_reg17			*ee1_reg17;
	ee1_reg18			*ee1_reg18;
	ee1_reg19			*ee1_reg19;
	ee1_reg20			*ee1_reg20;
	ee1_reg21			*ee1_reg21;
	ee1_reg22			*ee1_reg22;
	ee1_reg23			*ee1_reg23;
	ee1_reg24			*ee1_reg24;
	ee1_reg25			*ee1_reg25;
	ee1_reg26			*ee1_reg26;
	ee1_reg27			*ee1_reg27;
	ee1_reg28			*ee1_reg28;
	ee1_reg29			*ee1_reg29;
	ee1_reg30			*ee1_reg30;
	ee1_reg31			*ee1_reg31;
	
} pEERegs;


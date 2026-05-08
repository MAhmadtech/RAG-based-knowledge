//--------------------------------------
#define	USER_R1_SPI			0x0000
#define	SPI_SW_STATUS		USER_R1_SPI
//---------------------------------------
//	User Register 1
//---------------------------------------
typedef union user1spi_u
{
	struct bitFieldCom_s
	{													//  SW_STATUS bitmap...
		unsigned long	status				:32;		//  [31:0] software defined bits

	} bcom;					
	SPIFrame	frame;							// standard packet/frame			

	user1spi_u(void)					{ init(0); }																														// instance initializer (consturctor)
	user1spi_u(unsigned long c)			{ init(c); }																														// instance initializer (consturctor)
	user1spi_u *init(unsigned long c)	{ frame.fields.content = c, frame.fields._address = SPI_SW_STATUS; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }		// clear everything and set the address
	user1spi_u *clr(void)				{ frame.fields.content = 0; return this; }																							// just clear the bits, leaving the address intact
	user1spi_u *reset(void)				{ return clr(); }																													// all bits default to "cleared" for this register

} user1spi;
typedef	user1spi		spi_sw_status;

//--------------------------------------
#define	USER_R2_SPI			0x0004
#define	SPI_REF_CMD			USER_R2_SPI
//---------------------------------------
//	User Register 2
//---------------------------------------
typedef union user2spi_u
{
	struct bitFieldCom_s
	{													//	REF_CMD bitmap...
		unsigned long	ref_cmd				:16;		//  [15:0]	Motor reference command(speed, torque, power)
		unsigned long	dir					:1;			//  [16]	Motor spin direction
		unsigned long						:7;			//  [23:17]	[undefined bits]
		unsigned long	updated				:1;			//  [24]	ref_cmd value was updated by write access to the register
		unsigned long						:7;			//  [31:25]	[undefined bits]

	} bcom;					
	SPIFrame	frame;							// standard packet/frame			

	user2spi_u(void)					{ init(0); }																														// instance initializer (consturctor)
	user2spi_u(unsigned long c)			{ init(c); }																														// instance initializer (consturctor)
	user2spi_u *init(unsigned long c)	{ frame.fields.content = c, frame.fields._address = SPI_REF_CMD; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }		// clear everything and set the address
	user2spi_u *clr(void)				{ frame.fields.content = 0; return this; }																							// just clear the bits, leaving the address intact
	user2spi_u *reset(void)				{ return clr(); }																													// all bits default to "cleared" for this register

} user2spi;
typedef	user2spi		spi_ref_cmd;

//--------------------------------------
#define	USER_R3_SPI			0x0008
#define	SPI_BRAKE_CTRL		USER_R3_SPI
//---------------------------------------
//	User Register 3
//---------------------------------------
typedef union user3spi_u
{
	struct bitFieldCom_s
	{													//	BRAKE_CTRL bitmap...
		unsigned long	brake				:1;			//  [0]		register brake: 0 - applied, 1 - not applied
		unsigned long						:31;		//  [31:1]	[undefined bits]

	} bcom;					
	SPIFrame	frame;							// standard packet/frame			

	user3spi_u(void)					{ init(0); }																														// instance initializer (consturctor)
	user3spi_u(unsigned long c)			{ init(c); }																														// instance initializer (consturctor)
	user3spi_u *init(unsigned long c)	{ frame.fields.content = c, frame.fields._address = SPI_BRAKE_CTRL; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }	// clear everything and set the address
	user3spi_u *clr(void)				{ frame.fields.content = 0; return this; }																							// just clear the bits, leaving the address intact
	user3spi_u *reset(void)				{ return clr(); }																													// all bits default to "cleared" for this register

} user3spi;
typedef	user3spi		spi_brake_ctrl;

//--------------------------------------
#define	USER_R4_SPI			0x007C
#define	SPI_SPI_CFG0		USER_R4_SPI
//---------------------------------------
//	User Register 4
//---------------------------------------
typedef union user4spi_u
{
	struct bitFieldCom_s
	{													//	SPI_CFG0 bitmap...
		unsigned long	spi_ind_data0		:16;		//  [15:0]	SPI data[15:0] for one shot indirect 32 bits accesses
		unsigned long	spi_ind_data1		:16;		//  [31:16]	SPI data[31:16] for one shot indirect 32 bits accesses

	} bcom;					
	SPIFrame	frame;							// standard packet/frame			

	user4spi_u(void)					{ init(0); }																														// instance initializer (consturctor)
	user4spi_u(unsigned long c)			{ init(c); }																														// instance initializer (consturctor)
	user4spi_u *init(unsigned long c)	{ frame.fields.content = c, frame.fields._address = SPI_SPI_CFG0; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }		// clear everything and set the address
	user4spi_u *clr(void)				{ frame.fields.content = 0; return this; }																							// just clear the bits, leaving the address intact
	user4spi_u *reset(void)				{ return clr(); }																													// all bits default to "cleared" for this register

} user4spi;
typedef	user4spi		spi_spi_cfg0;

//--------------------------------------
#define	USER_R5_SPI			0x0080
#define	SPI_SPI_CFG1		USER_R5_SPI
//---------------------------------------
//	User Register 5
//---------------------------------------
typedef union user5spi_u
{
	struct bitFieldCom_s
	{													//	SPI_CFG1 bitmap...
		unsigned long	spi_ind_addr		:16;		//  [15:0]	SPI address for one shot indirect 32 bits accesses. In case of 16 bits direct 
														//			access (half word), which is the default one, spi_ind_addr[15:8] are copied to 
														//			WISHBONE_add[15:8] and SPI_FRAME_addr[6:0] are copied to WISHBONE_add[7:1] 
														//			(WISHBONE_addr[0]=0 being the access aligned to 16 bits)
														//
		unsigned long	spi_ind_cmd			:2;			//  [17:16]	SPI command for one shot indirect 32 bits accesses When 01 starts writing spi_ind_data 
														//			to spi_ind_addr When 10 starts reading from spi_ind_addr and storing the content to spi_ind_data
														//
		unsigned long						:14;		//  [31:18]	[undefined bits]

	} bcom;					
	SPIFrame	frame;							// standard packet/frame			

	user5spi_u(void)					{ init(0); }																														// instance initializer (consturctor)
	user5spi_u(unsigned long c)			{ init(c); }																														// instance initializer (consturctor)
	user5spi_u *init(unsigned long c)	{ frame.fields.content = c, frame.fields._address = SPI_SPI_CFG1; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }		// clear everything and set the address
	user5spi_u *clr(void)				{ frame.fields.content = 0; return this; }																							// just clear the bits, leaving the address intact
	user5spi_u *reset(void)				{ return clr(); }																													// all bits default to "cleared" for this register

} user5spi;
typedef	user5spi		spi_spi_cfg1;

//--------------------------------------
#define	USER_R6_SPI				0x0084
#define	SPI_PASSWORD_CTRL		USER_R6_SPI
//---------------------------------------
//	User Register 6
//---------------------------------------
typedef union user6spi_u
{
	struct bitFieldCom_s
	{													//	SPI_PASSWORD_CTRL bitmap...
		unsigned long	spi_ind_addr		:32;		//  [31:0]	To enter AM, write following Password: 0xDEAF
														//			To enter UM, write following Password: 0xCADE.
														//			To enter UME, write following Password: 0xFACE.
														//			To enter TM, write following Passwordsequence: 0xFEED -> 0xDACE.
		//unsigned long						:16;		//  [31:16]	[undefined bits]


	} bcom;					
	SPIFrame	frame;							// standard packet/frame			

	user6spi_u(void)					{ init(0); }																														// instance initializer (consturctor)
	user6spi_u(unsigned long c)			{ init(c); }																														// instance initializer (consturctor)
	user6spi_u *init(unsigned long c)	{ frame.fields.content = c, frame.fields._address = SPI_PASSWORD_CTRL; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }	// clear everything and set the address
	user6spi_u *clr(void)				{ frame.fields.content = 0; return this; }																							// just clear the bits, leaving the address intact
	user6spi_u *reset(void)				{ return clr(); }																													// all bits default to "cleared" for this register

} user6spi;
typedef	user6spi		spi_password_ctrl;

class CUserRegs_SPI
{
public:
	CUserRegs_SPI()	{ init(); }
   ~CUserRegs_SPI()	{ init(); }

	CUserRegs_SPI *init(void) 					// clear the shadow memory for the registers; init addresses
	{
		spi_sw_status.init(0);				
		spi_ref_cmd.init(0);				
		spi_brake_ctrl.init(0);				
		spi_spi_cfg0.init(0);				
		spi_spi_cfg1.init(0);
		spi_password_ctrl.init(0);

		return this;
	}

	CUserRegs_SPI *clr(void) 					// clear the content in the shadow memory
	{
		spi_sw_status;							
		spi_ref_cmd;							
		spi_brake_ctrl;							
		spi_spi_cfg0;							
		spi_spi_cfg1;
		spi_password_ctrl;

		return this;
	}

	CUserRegs_SPI *reset(void)
	{
		spi_sw_status.reset();					
		spi_ref_cmd.reset();					
		spi_brake_ctrl.reset();					
		spi_spi_cfg0.reset();					
		spi_spi_cfg1.reset();					
		spi_password_ctrl.reset();				

		return this;
	}


//------------------------------------------
// Shadow memory for customer registers
public:
		user1spi		spi_sw_status;
		user2spi		spi_ref_cmd	;	
		user3spi		spi_brake_ctrl;	
		user4spi		spi_spi_cfg0;	
		user5spi		spi_spi_cfg1;	
		user6spi		spi_password_ctrl;	

};

typedef union pUserRegs_SPI_u
{
	user1spi			*spi_sw_status;	
	user2spi			*spi_ref_cmd;	
	user3spi			*spi_brake_ctrl;	
	user4spi			*spi_spi_cfg0;
	user5spi			*spi_spi_cfg1;
	user6spi			*spi_password_ctrl;

} pUserRegs_spi;
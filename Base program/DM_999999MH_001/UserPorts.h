//--------------------------------------
#define	USER_R1					0x0000
#define	SW_STATUS				USER_R1
//-------------------------------------------------------------------------------------------------------------------//
//	 SW_STATUS: 
//-------------------------------------------------------------------------------------------------------------------//
typedef union user1_u
{
	struct bitFieldCom_s
	{													//  USER_1 bitmap...
		unsigned long	status				:32;		//  [31:0] software defined bits
	} bcom;					
	serialFrame	frame;		// standard packet/frame			

	user1_u()							{ init(0); }																	// instance initializer (consturctor)
	user1_u(unsigned long c)			{ init(c); }																	// instance initializer (consturctor)
	user1_u *init(unsigned long c)		{ frame.fields.content = c, frame.fields._address = SW_STATUS;  return this; }	// clear everything and set the address
	user1_u *clr(void)					{ frame.fields.content = 0; return this; }										// just clear the bits, leaving the address intact
	user1_u *reset()					{ frame.fields.content = get_register_default( SW_STATUS ); return this; }

} user1;
typedef	user1		sw_status;

//--------------------------------------
#define	USER_R2					0x0004
#define	REF_CMD					USER_R2
//-------------------------------------------------------------------------------------------------------------------//
//	 REF_CMD: 
//-------------------------------------------------------------------------------------------------------------------//
typedef union user2_u
{
	struct bitFieldCom_s
	{													//  USER_R2 bitmap...
		unsigned long	ref_cmd				:16;		//  [15:0]	Motor reference command(speed, torque, power)
		unsigned long	dir					:1;			//  [16]	Motor spin direction
		unsigned long						:7;			//  [23:17]	[undefined bits]
		unsigned long	updated				:1;			//  [24]	ref_cmd value was updated by write access to the register
		unsigned long						:7;			//  [31:25]	[undefined bits]

	} bcom;					
	serialFrame	frame;		// standard packet/frame			

	user2_u()							{ init(0); }																	// instance initializer (consturctor)
	user2_u(unsigned long c)			{ init(c); }																	// instance initializer (consturctor)
	user2_u *init(unsigned long c)		{ frame.fields.content = c, frame.fields._address = REF_CMD;  return this; }	// clear everything and set the address
	user2_u *clr(void)					{ frame.fields.content = 0; return this; }										// just clear the bits, leaving the address intact
	user2_u *reset()					{ frame.fields.content = get_register_default( REF_CMD ); return this; }

} user2;
typedef	user2		ref_cmd;

//--------------------------------------
#define	USER_R3					0x0008
#define	BRAKE_CTRL				USER_R3
//-------------------------------------------------------------------------------------------------------------------//
//	 BRAKE_CTRL: 
//-------------------------------------------------------------------------------------------------------------------//
typedef union user3_u
{
	struct bitFieldCom_s
	{													//  USER_R3 bitmap...
		unsigned long	brake				:1;			//  [0]		register brake: 0 - applied, 1 - not applied
		unsigned long						:31;		//  [31:1]	[undefined bits]


	} bcom;					
	serialFrame	frame;		// standard packet/frame			

	user3_u()							{ init(0); }																	// instance initializer (consturctor)
	user3_u(unsigned long c)			{ init(c); }																	// instance initializer (consturctor)
	user3_u *init(unsigned long c)		{ frame.fields.content = c, frame.fields._address = BRAKE_CTRL;  return this; }	// clear everything and set the address
	user3_u *clr(void)					{ frame.fields.content = 0; return this; }										// just clear the bits, leaving the address intact
	user3_u *reset()					{ frame.fields.content = get_register_default( BRAKE_CTRL ); return this; }

} user3;
typedef	user3		brake_ctrl;

//--------------------------------------
#define	USER_R4					0x007C
#define	SPI_CFG0				USER_R4
//-------------------------------------------------------------------------------------------------------------------//
//	 SPI_CFG0: 
//-------------------------------------------------------------------------------------------------------------------//
typedef union user4_u
{
	struct bitFieldCom_s
	{													//  USER_R4 bitmap...
		unsigned long	spi_ind_data0		:16;		//  [15:0]	SPI data[15:0] for one shot indirect 32 bits accesses
		unsigned long	spi_ind_data1		:16;		//  [31:16]	SPI data[31:16] for one shot indirect 32 bits accesses


	} bcom;					
	serialFrame	frame;		// standard packet/frame			

	user4_u()							{ init(0); }																	// instance initializer (consturctor)
	user4_u(unsigned long c)			{ init(c); }																	// instance initializer (consturctor)
	user4_u *init(unsigned long c)		{ frame.fields.content = c, frame.fields._address = SPI_CFG0;  return this; }	// clear everything and set the address
	user4_u *clr(void)					{ frame.fields.content = 0; return this; }										// just clear the bits, leaving the address intact
	user4_u *reset()					{ frame.fields.content = get_register_default( SPI_CFG0 ); return this; }

} user4;
typedef	user4		spi_cfg0;

//--------------------------------------
#define	USER_R5					0x0080
#define	SPI_CFG1				USER_R5
//-------------------------------------------------------------------------------------------------------------------//
//	 SPI_CFG1: 
//-------------------------------------------------------------------------------------------------------------------//
typedef union user5_u
{
	struct bitFieldCom_s
	{													//  USER_R5 bitmap...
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
	serialFrame	frame;		// standard packet/frame			

	user5_u()							{ init(0); }																	// instance initializer (consturctor)
	user5_u(unsigned long c)			{ init(c); }																	// instance initializer (consturctor)
	user5_u *init(unsigned long c)		{ frame.fields.content = c, frame.fields._address = SPI_CFG1;  return this; }	// clear everything and set the address
	user5_u *clr(void)					{ frame.fields.content = 0; return this; }										// just clear the bits, leaving the address intact
	user5_u *reset()					{ frame.fields.content = get_register_default( SPI_CFG1 ); return this; }

} user5;
typedef	user5		spi_cfg1;

//--------------------------------------
#define	USER_R6					0x0084
#define	HW_PASSWORD_CTRL		USER_R6
//-------------------------------------------------------------------------------------------------------------------//
//	 HW_PASSWORD_CTRL: 
//-------------------------------------------------------------------------------------------------------------------//
typedef union user6_u
{
	struct bitFieldCom_s
	{													//  USER_R6 bitmap...
		unsigned long	spi_ind_addr		:16;		//  [15:0]	To enter AM, write following Password: 0xDEAF
														//			To enter UM, write following Password: 0xCADE.
														//			To enter UME, write following Password: 0xFACE.
														//			To enter TM, write following Passwordsequence: 0xFEED -> 0xDACE.
		unsigned long						:16;		//  [31:16]	[undefined bits]


	} bcom;					
	serialFrame	frame;		// standard packet/frame			

	user6_u()							{ init(0); }																			// instance initializer (consturctor)
	user6_u(unsigned long c)			{ init(c); }																			// instance initializer (consturctor)
	user6_u *init(unsigned long c)		{ frame.fields.content = c, frame.fields._address = HW_PASSWORD_CTRL;  return this; }	// clear everything and set the address
	user6_u *clr(void)					{ frame.fields.content = 0; return this; }												// just clear the bits, leaving the address intact
	user6_u *reset()					{ frame.fields.content = get_register_default( HW_PASSWORD_CTRL ); return this; }

} user6;
typedef	user6		hw_password_ctrl;

//*******************************************************************************************************************//
//	Trim Registers
//*******************************************************************************************************************//

//----------------------------------------------//
// prod_track_0 
//----------------------------------------------//
//--------------------------------------
#define	TRIM_0						0x00		 //Trim Register 0
#define	PROD_TRACK_0				TRIM_0
//--------------------------------------
typedef union trim0_u
{
	struct bitField_s										//
	{														// Trim_0 bitmap...
		unsigned long	eeprom_rev							:6;					// [5:0]			- Eeprom Revision
		unsigned long	factory_wafer						:6;					// [11:6]			- Factory Wafer Number (stores up to 64 wafers)
		unsigned long	Itest 								:4;					// [15:12]			- Binary count of test insertions (including retests)
		unsigned long	x_die_loc							:8;					// [23:16]			- 8 bit X die location (accomodates up to 256 dies in X)
		unsigned long	y_die_loc							:8;					// [31:24]			- 8 bit Y die location (accomodates up to 256 dies in Y)

	} b;										//
	serialFrame	frame;							// standard packet/frame

	trim0_u()						{ init(0); }																					// instance initializer (consturctor)
	trim0_u(unsigned long c)		{ init(c); }																					// instance initializer (consturctor)
	trim0_u *init(unsigned long c)	{ frame.fields.content = c, frame.fields._address = PROD_TRACK_0; return this; }				// clear everything and set the address
	trim0_u *clr(void)				{ frame.fields.content = 0; return this; }														// just clear the bits, leaving the address intact
	trim0_u *reset(void)			{ return clr(); }																				// all bits default to "cleared" for this register//

} trim0;
typedef	trim0		prod_track_0;

//----------------------------------------------//
// prod_track_1
//----------------------------------------------//
//--------------------------------------
#define	TRIM_1						0x04		 //Trim Register 1
#define	PROD_TRACK_1				TRIM_1
//--------------------------------------
typedef union trim1_u
{
	struct bitField_s										//
	{														// Trim_1 bitmap...
		unsigned long	CASID								:16;					// [15:0]			- CAS/ID for Customer code
		unsigned long	factory_lot							:16;					// [31:16]			- Factory Probe Lot (uses 3rd - 7th digits of lot number)

	} b;										//
	serialFrame	frame;							// standard packet/frame

	trim1_u()						{ init(0); }																					// instance initializer (consturctor)
	trim1_u(unsigned long c)		{ init(c); }																					// instance initializer (consturctor)
	trim1_u *init(unsigned long c)	{ frame.fields.content = c, frame.fields._address = PROD_TRACK_1; return this; }				// clear everything and set the address
	trim1_u *clr(void)				{ frame.fields.content = 0; return this; }														// just clear the bits, leaving the address intact
	trim1_u *reset(void)			{ return clr(); }																				// all bits default to "cleared" for this register//

} trim1;
typedef	trim1		prod_track_1;

//----------------------------------------------//
// prod_track_2
//----------------------------------------------//
//--------------------------------------
#define	TRIM_2						0x08		 //Trim Register 2
#define	PROD_TRACK_2				TRIM_2
//--------------------------------------
typedef union trim2_u
{
	struct bitField_s										//
	{														// Trim_2 bitmap...
		unsigned long	Spare								:25;					// [25:0]			- Spare bits for DPE and/or future use
		unsigned long	EEtest								:3;						// [27:25]			- Eeprom post-bake P/F (P-111, F-000), allows clean post-bake multipass
		unsigned long	Ptest								:4;						// [31:16]			- Binary 'last' Operation Identifier (Post Bake 1-3, FT R/H, FT R/C, Etc...)

	} b;										//
	serialFrame	frame;							// standard packet/frame

	trim2_u()						{ init(0); }																					// instance initializer (consturctor)
	trim2_u(unsigned long c)		{ init(c); }																					// instance initializer (consturctor)
	trim2_u *init(unsigned long c)	{ frame.fields.content = c, frame.fields._address = PROD_TRACK_2; return this; }				// clear everything and set the address
	trim2_u *clr(void)				{ frame.fields.content = 0; return this; }														// just clear the bits, leaving the address intact
	trim2_u *reset(void)			{ return clr(); }																				// all bits default to "cleared" for this register//

} trim2;
typedef	trim2		prod_track_2;

//----------------------------------------------//
// dut_id_cfg
//---------------------------------------------//
//--------------------------------------
#define	TRIM_3						0x0C		 //Trim Register 3
#define	DUT_ID_CFG					TRIM_3
//--------------------------------------
typedef union trim3_u
{
	struct bitFieldCom_s									//
	{														// Trim_3 bitmap...
		unsigned long	DUT_ID 								:32;					// [31:0]			- Used currently for unique DUT_ID

	} b;										//
	serialFrame	frame;							// standard packet/frame

	trim3_u()						{ init(0); }																					// instance initializer (consturctor)
	trim3_u(unsigned long c)		{ init(c); }																					// instance initializer (consturctor)
	trim3_u *init(unsigned long c)	{ frame.fields.content = c, frame.fields._address = DUT_ID_CFG; return this; }					// clear everything and set the address
	trim3_u *clr(void)				{ frame.fields.content = 0; return this; }														// just clear the bits, leaving the address intact
	trim3_u *reset(void)			{ return clr(); }																				// all bits default to "cleared" for this register//

} trim3;
typedef	trim3		dut_id_cfg;

//----------------------------------------------//
// trim_cfg0_usr
//----------------------------------------------//
//--------------------------------------
#define	TRIM_4						0x10		 //Trim Register 4
#define	TRIM_CFG0_USR				TRIM_4
//--------------------------------------
typedef union trim4_u
{
	struct bitField_s										//
	{														// Trim_4 bitmap...
		unsigned long	tsd 								:3;					// [2:0]			- Temperature sensing detector trim bits
		unsigned long	iref 								:4;					// [6:3]			- 4 trim bits for IREF
		unsigned long	vbg 								:5;					// [11:7]			- 5 trim bits for VBG
		unsigned long	vref_1p8d							:2;					// [13:12]			- trim bits for VREFD
		unsigned long	rco_iosc							:7;					// [20:14]			- Signal for trimming the base oscillator current if oscillator frequency is different due to FAB process shifts. Default is 0.
		unsigned long	rco_rint							:5;					// [25:21]			- 5bit temp-co trim for the Internal resistor option
		unsigned long	pll_n 								:5;					// [30:26]			- Pll frequency =Nx3.125Mhz
		unsigned long	i2c_spi_sel							:1;					// [31]				- selector of the serial interface type, 0 means I2C, 1 means SPI

	} b;										//
	serialFrame	frame;							// standard packet/frame

	trim4_u()						{ init(0); }																					// instance initializer (consturctor)
	trim4_u(unsigned long c)		{ init(c); }																					// instance initializer (consturctor)
	trim4_u *init(unsigned long c)	{ frame.fields.content = c, frame.fields._address = TRIM_CFG0_USR; return this; }					// clear everything and set the address
	trim4_u *clr(void)				{ frame.fields.content = 0; return this; }														// just clear the bits, leaving the address intact
	trim4_u *reset(void)			{ return clr(); }																				// all bits default to "cleared" for this register//

} trim4;
typedef	trim4		trim_cfg0_usr;

//----------------------------------------------//
// trim_cfg1_usr
//----------------------------------------------//
//--------------------------------------
#define	TRIM_5						0x14		 //Trim Register 5
#define	TRIM_CFG1_USR				TRIM_5
//--------------------------------------
typedef union trim5_u
{
	struct bitField_s										//
	{														// Trim_5 bitmap...
		unsigned long	pll_vco								:2;					// [1:0]			- vco tuning range trim: trim_pllvco_tune<0> = 1 (reduces kvco, shifts down tuning range)trim_pllvco_tune<1> = 1 (increases kvco, shifts up tuning range)Default = both are 0
		unsigned long	rco_noconn							:4;					// [5:2]			- reserved for selection/trim to be used within ref osc and pll
		unsigned long	csa 								:7;					// [12:6]			- 7-bit trim for Current sense Amplifier
		unsigned long	ser_act_en							:1;					// [13]				- serial active enable
		unsigned long										:6;					// [19:14]			- [undefined bits]
		unsigned long	rmod_control						:1;					// [20]				- Logic signal that adjusts the non-overlapping clock deadtime for choppers
		unsigned long	rmod								:1;					// [21]				- Logic signal that disables chopping for evaluation and/or flips for the choppers CHOPOFF<1> enables or disables chopper. CHOPOFF<0> Inverts clock for choppers
		unsigned long	chop_off_sel 						:2;					// [22:23]			- Works in conjunction with clk_control for selecting internal or external R
		unsigned long	noc_sel								:2;					// [25:24]			- Logic signal that adjusts the non-overlapping clock deadtime for choppers
		unsigned long	sel_io_sup_1v8 						:1;					// [26]				- select I/O supply to 3.3V or 5V
		unsigned long	reserved							:5;					// [31:27]			- reserved for future use

	} b;										//
	serialFrame	frame;							// standard packet/frame

	trim5_u()						{ init(0); }																					// instance initializer (consturctor)
	trim5_u(unsigned long c)		{ init(c); }																					// instance initializer (consturctor)
	trim5_u *init(unsigned long c)	{ frame.fields.content = c, frame.fields._address = TRIM_CFG1_USR; return this; }					// clear everything and set the address
	trim5_u *clr(void)				{ frame.fields.content = 0; return this; }														// just clear the bits, leaving the address intact
	trim5_u *reset(void)			{ return clr(); }																				// all bits default to "cleared" for this register//

} trim5;
typedef	trim5		trim_cfg1_usr;

//----------------------------------------------//
// dig_cfg
//----------------------------------------------//
//--------------------------------------
#define	TRIM_6						0x18		 //Trim Register 6
#define	DIG_CFG_TRIM				TRIM_6
//--------------------------------------
typedef union trim6_u
{
	struct bitField_s										//
	{														// Trim_6 bitmap...
		unsigned long	ee_cp_dac_max_cnt_subtrhnd			:3;					// [2:0]			- Max value of CP DAC = ((2^6-1) - ee_cp_dac_max_cnt_subtrhnd)
		unsigned long	ee_cp_hv_fall_step_dur				:6;					// [8:3]			- Trim register, number of clock cycles of HV slope time
		unsigned long	ee_cp_hv_rise_step_dur 				:9;					// [17:9]			- Trim register, number of clock cycles of HV ramp time
		unsigned long	ee_bit_distrb_bpas 					:1;					// [18]				- Trim, enable bit disturb check and recovery
		unsigned long	ee_vread_dstrb 						:2;					// [20:19]			- Marginning voltage for bit disturb algorithm
		unsigned long	ee_skip_sfsm_rom_bist				:1;					// [21]				- dig_cfg ROM bist
		unsigned long	ee_tie_rom_ce_high					:1;					// [22]				- tie rom ce high
		unsigned long	reserved							:9;				// [31:23]			- reserved for future use

	} b;										//
	serialFrame	frame;							// standard packet/frame

	trim6_u()						{ init(0); }																					// instance initializer (consturctor)
	trim6_u(unsigned long c)		{ init(c); }																					// instance initializer (consturctor)
	trim6_u *init(unsigned long c)	{ frame.fields.content = c, frame.fields._address = DIG_CFG_TRIM; return this; }						// clear everything and set the address
	trim6_u *clr(void)				{ frame.fields.content = 0; return this; }														// just clear the bits, leaving the address intact
	trim6_u *reset(void)			{ return clr(); }																				// all bits default to "cleared" for this register//

} trim6;
typedef	trim6		dig_cfg_trim;

//----------------------------------------------//
// factory_cfg
//----------------------------------------------//
//--------------------------------------
#define	TRIM_7						0x1C		 //Trim Register 7
#define	FACTORY_CFG					TRIM_7
//--------------------------------------
typedef union trim7_u
{
	struct bitField_s										//
	{														// Trim_7 bitmap...
		unsigned long	FSL									:4;					// [3:0]			- Factory Speed Limit: (16-N)x6.25% of Max (system) speed
		unsigned long	FFRL								:2;					// [5:4]			- Factory Frequency Resolution Limit: 0- 0.125Hz, 1- 0.0625Hz, 2- 0.03125Hz, 3- 0.015625Hz
		unsigned long	FUCCP				 				:1;					// [6]				- Factory UCC points: 0- 10, 1- 5
		unsigned long	ipdHWStartupPause  					:1;					// [7]				- Pause for proper IPD HW (BEMF/IPD comparator and DAC) startup, in timer ticks, 0- 5us, 1 - 10us
		unsigned long	wndmlBEMFCompStartupTime			:1;					// [8]				- BEMF Comparator startup time: 0- 5us, 1 - 10us
		unsigned long	wndmlSettlingTime					:1;					// [9]				- Settling time of phase signal, in timer ticks, 0- 10*t_clk, 1 - 20*t_clk
		unsigned long	adcSampleTime						:3;					// [12:10]			- ADC Sample Time; (N+1)*248ns
		unsigned long	adcStartupTime		 				:1;					// [13]				- ADC startup time; 0 - 1.1us, 1 - 2.2us
		unsigned long	ipdSettlingTime  					:1;					// [14]				- Settling time of phase signal, default value - 35.5ns, 0- x1, 1- x2
		unsigned long	ee_cp_hv_high_dur					:2;					// [16:15]			- HV high time: 0 - 21*~100us, 1 - 42*~100us, 2 - 84*~100us, 3 - 168*~100us
		unsigned long	ee_activation_dur					:2;					// [18:17]			- Number of clock cycles required to activate the memory (mem_status:Standby->mem_status:Ready): 0 - 63 clock cycles, 1 - 128 clock cycle, 2 - 255 clock cycle
		unsigned long	ee_disch_dur						:2;					// [20:19]			- Minimum time between two adjacent data modification operations (Program or Erase): 0 - 31 clock cycles, 1 - 64 clock cycle, 2 - 127 clock cycle
		unsigned long	ee_read_op_dur_code					:2;					// [22:21]			- Number of clock cycles required to make read access (stb_i->ack_o): 0 - 7 clock cycles, 1 - 16 clock cycle, 2 - 31 clock cycle
		unsigned long	ee_deactivation_dur 				:2;					// [24:23]			- Number of clock cycles required to send memory in standby mode (mem_status:Ready->mem_status:Standby): 0 - 7 clock cycles, 1 - 16 clock cycle, 2 - 31 clock cycle
		unsigned long	reserved							:7;					// [31:25]			- reserved for future use

	} b;										//
	serialFrame	frame;							// standard packet/frame

	trim7_u()						{ init(0); }																					// instance initializer (consturctor)
	trim7_u(unsigned long c)		{ init(c); }																					// instance initializer (consturctor)
	trim7_u *init(unsigned long c)	{ frame.fields.content = c, frame.fields._address = FACTORY_CFG; return this; }					// clear everything and set the address
	trim7_u *clr(void)				{ frame.fields.content = 0; return this; }														// just clear the bits, leaving the address intact
	trim7_u *reset(void)			{ return clr(); }																				// all bits default to "cleared" for this register//

} trim7;
typedef	trim7		factory_cfg;

class CUserRegs
{
public:
	CUserRegs()	{ init(); }
   ~CUserRegs()	{ init(); }

	CUserRegs *init(void) 				// clear the shadow memory for the user registers; init addresses
	{
		sw_status.init(0);					
		ref_cmd.init(0);					
		brake_ctrl.init(0);					
		spi_cfg0.init(0);					
		spi_cfg1.init(0);					
		hw_password_ctrl.init(0);					

		return this;
	}

	CUserRegs *clr(void) 				// clear the content in the shadow memory
	{
		sw_status;					
		ref_cmd;					
		brake_ctrl;					
		spi_cfg0;					
		spi_cfg1;					
		hw_password_ctrl;

		return this;
	}

	CUserRegs *reset(void)
	{

		sw_status.reset();					
		ref_cmd.reset();						
		brake_ctrl.reset();						
		spi_cfg0.reset();						
		spi_cfg1.reset();						
		hw_password_ctrl.reset();

		return this;
	}


//------------------------------------------
// Shadow memory for user registers
public:
	user1			sw_status;			
	user2			ref_cmd;			
	user3			brake_ctrl;			
	user4			spi_cfg0;			
	user5			spi_cfg1;		
	user6			hw_password_ctrl;	

};

typedef union pUserRegs_u
{
	sw_status					*sw_status;			
	ref_cmd						*ref_cmd;			
	brake_ctrl					*brake_ctrl;			
	spi_cfg0					*spi_cfg0;		
	spi_cfg1					*spi_cfg1;		
	hw_password_ctrl			*hw_password_ctrl;

} pUserRegs;
class CTrimRegs
{
public:
	CTrimRegs()	{ init(); }
   ~CTrimRegs()	{ init(); }

	CTrimRegs *init(void) 				// clear the shadow memory for the trim registers; init addresses
	{
		prod_track_0.init(0);					
		prod_track_1.init(0);					
		prod_track_2.init(0);					
		dut_id_cfg.init(0);					
		trim_cfg0_usr.init(0);					
		trim_cfg1_usr.init(0);
		dig_cfg_trim.init(0);	
		factory_cfg.init(0);	

		return this;
	}

	CTrimRegs *clr(void) 				// clear the content in the shadow memory
	{
		prod_track_0;
		prod_track_1;
		prod_track_2;
		dut_id_cfg;
		trim_cfg0_usr;
		trim_cfg1_usr;
		dig_cfg_trim;
		factory_cfg;

		return this;
	}

	CTrimRegs *reset(void)
	{

		prod_track_0.reset();					
		prod_track_1.reset();						
		prod_track_2.reset();						
		dut_id_cfg.reset();						
		trim_cfg0_usr.reset();						
		trim_cfg1_usr.reset();	
		dig_cfg_trim.reset();	
		factory_cfg.reset();	

		return this;
	}


//------------------------------------------
// Shadow memory for Trim registers
public:

	trim0			prod_track_0;			
	trim1			prod_track_1;			
	trim2			prod_track_2;			
	trim3			dut_id_cfg;			
	trim4			trim_cfg0_usr;		
	trim5			trim_cfg1_usr;
	trim6			dig_cfg_trim;
	trim7			factory_cfg;

};

typedef union pTrimRegs_u
{
	prod_track_0			*prod_track_0;
	prod_track_1			*prod_track_1;
	prod_track_2			*prod_track_2;	
	dut_id_cfg				*dut_id_cfg;
	trim_cfg0_usr			*trim_cfg0_usr;
	trim_cfg1_usr			*trim_cfg1_usr;
	dig_cfg_trim			*dig_cfg_trim;
	factory_cfg				*factory_cfg;
	
} pTrimRegs;


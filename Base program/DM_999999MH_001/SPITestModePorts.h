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

#define NVM_OFFSET			0x1180
#define REG_OFFSET			0x1380

//----------------------------------------------//
// spi_ee1_status
//----------------------------------------------//
//--------------------------------------
#define	TMSPI_R0				0x000 + REG_OFFSET
#define	SPI_EE1_STATUS			TMSPI_R0
//--------------------------------------
typedef union testmode0spi_u
{
	struct bitField_s									//
	{													// TMSPI_R0 bitmap...
		unsigned long	ee1_cp_err				:1;		// [0]		Write 1 to clear, CFG EEPROM: Charge pump voltage ramp error(failure sequence of voltage comparators toggling)
		unsigned long	ee1_secded_err			:2;		// [2:1]	Write 1 to clear, CFG EEPROM: secded check error flags: eeprom_secded_err_o[0] - SEC, eeprom_secded_err_o[1] -DED
		unsigned long	ee1_err_mem_nrd			:1;		// [3]		trim bits for VBG
		unsigned long	ee1_status				:2;		// [5:4]	Write 1 to clear, CFG EEPROM: Error flag, while accessing to a busy memory
		unsigned long							:26;	// [31:6]	[undefined bits]
	} b;										//
	SPIFrame	frame;							// standard packet/frame

	testmode0spi_u(void)					{ init(0); }																														// instance initializer (consturctor)
	testmode0spi_u(unsigned long c)			{ init(c); }																														// instance initializer (consturctor)
	testmode0spi_u *init(unsigned long c)	{ frame.fields.content = c, frame.fields._address = SPI_EE1_STATUS; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }	// clear everything and set the address
	testmode0spi_u *clr(void)				{ frame.fields.content = 0; return this; }																							// just clear the bits, leaving the address intact
	testmode0spi_u *reset(void)				{ return clr(); }	

} testmode0spi;
typedef	testmode0spi		spi_ee1_status;

//----------------------------------------------//
// spi_ee1_ctrl
//----------------------------------------------//
//--------------------------------------
#define	TMSPI_R1					0x004 + REG_OFFSET
#define	SPI_EE1_CTRL				TMSPI_R1
//--------------------------------------
typedef union testmode1spi_u
{
	struct bitField_s									//
	{													// TMSPI_R1 bitmap...
		unsigned long	ee1_wr_mode_sel 		:2;		// [1:0]	CFG EEPROM: Write access type select
		unsigned long	ee1_stndby_en			:1;		// [2]		CFG EEPROM: EEPROM Enable/stndby pin
		unsigned long							:29;	// [31:3]	[undefined bits]

	} b;										//
	SPIFrame	frame;							// standard packet/frame

	testmode1spi_u(void)					{ init(0); }																																// instance initializer (consturctor)
	testmode1spi_u(unsigned long c)			{ init(c); }																																// instance initializer (consturctor)
	testmode1spi_u *init(unsigned long c)	{ frame.fields.content = c, frame.fields._address = SPI_EE1_CTRL; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }				// clear everything and set the address
	testmode1spi_u *clr(void)				{ frame.fields.content = 0; return this; }																									// just clear the bits, leaving the address intact
	testmode1spi_u *reset(void)				{ return clr(); }	

} testmode1spi;
typedef	testmode1spi		spi_ee1_ctrl;

//----------------------------------------------//
// spi_hw_password_status
//----------------------------------------------//
//--------------------------------------
#define	TMSPI_R2					0xC7C + REG_OFFSET
#define	SPI_HW_PASSWORD_STATUS		TMSPI_R2
//--------------------------------------
typedef union testmode2spi_u
{
	struct bitField_s									//
	{													// TMSPI_R2 bitmap...
		unsigned long	hw_password_status		:16;		// [15:0] - Temperature sensing detector trim bits
															// 0 in Application Mode
															// 1 in User Mode
															// 2 in Test Mode
		unsigned long							:16;		// [31:16] [undefined bits]

	} b;										//
	SPIFrame	frame;							// standard packet/frame

	testmode2spi_u(void)					{ init(0); }																																// instance initializer (consturctor)
	testmode2spi_u(unsigned long c)			{ init(c); }																																// instance initializer (consturctor)
	testmode2spi_u *init(unsigned long c)	{ frame.fields.content = c, frame.fields._address = SPI_HW_PASSWORD_STATUS; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }	// clear everything and set the address
	testmode2spi_u *clr(void)				{ frame.fields.content = 0; return this; }																									// just clear the bits, leaving the address intact
	testmode2spi_u *reset(void)				{ return clr(); }	

} testmode2spi;
typedef	testmode2spi		spi_hw_password_status;

//----------------------------------------------//
// spi_hw_revision
//----------------------------------------------//
//--------------------------------------
#define	TMSPI_R3					0xC80 + REG_OFFSET
#define	SPI_HW_REVISION				TMSPI_R3
//--------------------------------------
typedef union testmode3spi_u
{
	struct bitField_s									//
	{													// TMSPI_R3 bitmap...
		unsigned long	analog					:8;			// [7:0] - Analog HW silicon revision
		unsigned long	digital					:8;			// [15:8] - Digital HW silicon revision
		unsigned long							:16;		// [31:16] [undefined bits]

	} b;										//
	SPIFrame	frame;							// standard packet/frame

	testmode3spi_u(void)					{ init(0); }																																// instance initializer (consturctor)
	testmode3spi_u(unsigned long c)			{ init(c); }																																// instance initializer (consturctor)
	testmode3spi_u *init(unsigned long c)	{ frame.fields.content = c, frame.fields._address = SPI_HW_REVISION; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }			// clear everything and set the address
	testmode3spi_u *clr(void)				{ frame.fields.content = 0; return this; }																									// just clear the bits, leaving the address intact
	testmode3spi_u *reset(void)				{ return clr(); }	

} testmode3spi;
typedef	testmode3spi		spi_hw_revision;

//----------------------------------------------//
// spi_trim_cfg0
//----------------------------------------------//
//--------------------------------------
#define	TMSPI_R4					0xC84 + REG_OFFSET
#define	SPI_TRIM_CFG0				TMSPI_R4
//--------------------------------------
typedef union testmode4spi_u
{
	struct bitField_s									//
	{													// TMSPI_R4 bitmap...
		unsigned long	tsd						:3;		// [2:0]	- Temperature sensing detector trim bits
		unsigned long	iref					:4;		// [6:3]	- 4 trim bits for IREF
		unsigned long	vbg						:5;		// [11:7]	- 5 trim bits for VBG
		unsigned long	vref_1p8d				:2;		// [13:12]	- trim bits for VREFD
		unsigned long	rco_iosc				:7;		// [20:14]	- Signal for trimming the base oscillator current if oscillator frequency is different due to FAB process shifts. Default is 0.
		unsigned long	rco_rint				:5;		// [25:21]	- 5bit temp-co trim for the Internal resistor option
		unsigned long	pll_n					:5;		// [30:26]	- Pll frequency =Nx3.125Mhz
		unsigned long	i2c_spi_sel				:1;		// [31]		- selector of the serial interface type, 
														//			0 means I2C 
														//			1 meansSPI
	} b;										//
	SPIFrame	frame;							// standard packet/frame

	testmode4spi_u(void)					{ init(0); }																																// instance initializer (consturctor)
	testmode4spi_u(unsigned long c)			{ init(c); }																																// instance initializer (consturctor)
	testmode4spi_u *init(unsigned long c)	{ frame.fields.content = c, frame.fields._address = SPI_TRIM_CFG0; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }				// clear everything and set the address
	testmode4spi_u *clr(void)				{ frame.fields.content = 0; return this; }																									// just clear the bits, leaving the address intact
	testmode4spi_u *reset(void)				{ return clr(); }	

} testmode4spi;
typedef	testmode4spi		spi_trim_cfg0;

//----------------------------------------------//
// spi_trim_cfg1
//----------------------------------------------//
//--------------------------------------
#define	TMSPI_R5					0xC88 + REG_OFFSET
#define	SPI_TRIM_CFG1				TMSPI_R5
//--------------------------------------
typedef union testmode5spi_u
{
	struct bitField_s									//
	{													// TMSPI_R5 bitmap...
		unsigned long	pll_vco					:2;		// [1:0]		- vco tuning range trim: 
														//				trim_pllvco_tune<0> = 1 (reduces kvco, shifts down tuning range) 
														//				trim_pllvco_tune<1> = 1 (increases kvco, shifts up tuning range) 
														//				Default = both are 0
		unsigned long	rco_noconn				:4;		// [5:2]		- reserved for selection/trim to be used within ref osc and pll
		unsigned long	csa						:7;		// [12:6]		- 7-bit trim for Current sense Amplifier
		unsigned long							:7;		// [19:13]		- [undefined bits]
		unsigned long	rmod_control			:1;		// [20]			- Logic signal that adjusts the non-overlapping clock deadtime for choppers
		unsigned long	rmod					:1;		// [21]			- Logic signal that disables chopping for evaluation and/or flips for the choppers CHOPOFF<1> enables or disables chopper. CHOPOFF<0> Inverts clock for choppers
		unsigned long	chop_off_sel			:2;		// [23:22]		- Works in conjunction with clk_control for selecting internal or external R
		unsigned long	noc_sel					:2;		// [25:24]		- Logic signal that adjusts the non-overlapping clock deadtime for choppers
		unsigned long	sel_io_sup_1v8			:1;		// [26]			- select I/O supply to 3.3V or 5V
		unsigned long							:5;		// [31:27]		- reserved for future use

	} b;										//
	SPIFrame	frame;							// standard packet/frame

	testmode5spi_u(void)					{ init(0); }																																// instance initializer (consturctor)
	testmode5spi_u(unsigned long c)			{ init(c); }																																// instance initializer (consturctor)
	testmode5spi_u *init(unsigned long c)	{ frame.fields.content = c, frame.fields._address = SPI_TRIM_CFG1; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }				// clear everything and set the address
	testmode5spi_u *clr(void)				{ frame.fields.content = 0; return this; }																									// just clear the bits, leaving the address intact
	testmode5spi_u *reset(void)				{ return clr(); }	

} testmode5spi;
typedef	testmode5spi		spi_trim_cfg1;

//----------------------------------------------//
// spi_dig_cfg
//----------------------------------------------//
//--------------------------------------
#define	TMSPI_R6					0xC8C + REG_OFFSET
#define	SPI_DIG_CFG					TMSPI_R6
//--------------------------------------
typedef union testmode6spi_u
{
	struct bitField_s									//
	{													// TMSPI_R6 bitmap...
		unsigned long	ee_cp_dac_max_cnt_subtrhnd		:3;		// [2:0]		- Max value of CP DAC = ((2^6-1) - ee_cp_dac_max_cnt_subtrhnd)
		unsigned long	ee_cp_hv_fall_step_dur			:6;		// [8:3]		- Trim register, number of clock cycles of HV slope time
		unsigned long	ee_cp_hv_rise_step_dur			:9;		// [17:9]		- Trim register, number of clock cycles of HV ramp time
		unsigned long	ee_bit_distrb_bpas				:1;		// [18]			- Trim, enable bit disturb check and recovery
		unsigned long	ee_vread_dstrb					:2;		// [20:19]		- Marginning voltage for bit disturb algorithm
		unsigned long	ee_skip_sfsm_rom_bist			:1;		// [21]			- dig_cfg ROM bist
		unsigned long	ee_tie_rom_ce_high				:1;		// [22]			- tie rom ce high
		unsigned long									:9;		// [31:23]		- reserved for future use

	} b;										//
	SPIFrame	frame;							// standard packet/frame

	testmode6spi_u(void)					{ init(0); }																																// instance initializer (consturctor)
	testmode6spi_u(unsigned long c)			{ init(c); }																																// instance initializer (consturctor)
	testmode6spi_u *init(unsigned long c)	{ frame.fields.content = c, frame.fields._address = SPI_DIG_CFG; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }				// clear everything and set the address
	testmode6spi_u *clr(void)				{ frame.fields.content = 0; return this; }																									// just clear the bits, leaving the address intact
	testmode6spi_u *reset(void)				{ return clr(); }	

} testmode6spi;
typedef	testmode6spi		spi_dig_cfg;

//----------------------------------------------//
// spi_device_cfg
//----------------------------------------------//
//--------------------------------------
#define	TMSPI_R7					0xC90 + REG_OFFSET
#define	SPI_DEVICE_CFG				TMSPI_R7
//--------------------------------------
typedef union testmode7spi_u
{
	struct bitField_s									//
	{													// TMSPI_R7 bitmap...
		unsigned long	sw_config						:28;	// [27:0]		- Some data for SW usage only
		unsigned long	hw_config						:4;		// [31:28]		- Some data for HW usage only

	} b;										//
	SPIFrame	frame;							// standard packet/frame

	testmode7spi_u(void)					{ init(0); }																																// instance initializer (consturctor)
	testmode7spi_u(unsigned long c)			{ init(c); }																																// instance initializer (consturctor)
	testmode7spi_u *init(unsigned long c)	{ frame.fields.content = c, frame.fields._address = SPI_DEVICE_CFG; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }			// clear everything and set the address
	testmode7spi_u *clr(void)				{ frame.fields.content = 0; return this; }																									// just clear the bits, leaving the address intact
	testmode7spi_u *reset(void)				{ return clr(); }	

} testmode7spi;
typedef	testmode7spi		spi_device_cfg;

//----------------------------------------------//
// spi_sine_ctrl
//----------------------------------------------//
//--------------------------------------
#define	TMSPI_R8					0xC94 + REG_OFFSET
#define	SPI_SINE_CTRL				TMSPI_R8
//--------------------------------------
typedef union testmode8spi_u
{
	struct bitField_s									//
	{													// TMSPI_R8 bitmap...
		unsigned long	data							:32;	// [31:0]		- Write angle 10bit value, read sin 14bit value sign extended to 32bit value

	} b;										//
	SPIFrame	frame;							// standard packet/frame

	testmode8spi_u(void)					{ init(0); }																																// instance initializer (consturctor)
	testmode8spi_u(unsigned long c)			{ init(c); }																																// instance initializer (consturctor)
	testmode8spi_u *init(unsigned long c)	{ frame.fields.content = c, frame.fields._address = SPI_SINE_CTRL; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }				// clear everything and set the address
	testmode8spi_u *clr(void)				{ frame.fields.content = 0; return this; }																									// just clear the bits, leaving the address intact
	testmode8spi_u *reset(void)				{ return clr(); }	

} testmode8spi;
typedef	testmode8spi		spi_sine_ctrl;

//----------------------------------------------//
// spi_pwm_dt_cfg
//----------------------------------------------//
//--------------------------------------
#define	TMSPI_R9					0xC98 + REG_OFFSET
#define	SPI_PWM_DT_CFG				TMSPI_R9
//--------------------------------------
typedef union testmode9spi_u
{
	struct bitField_s									//
	{													// TMSPI_R9 bitmap...
		unsigned long	dt_ls							:8;		// [7:0]		- Indicates dead time before low-side transistor will be opened:
																//				DT = (1000 + N*35.6) ns where N is the integer indicated by 'dt_hs'
		unsigned long	dt_hs							:8;		// [15:8]		- Indicates dead time before high-side transistor will beopened:
																//				DT = (1000 + N*35.6) ns where N is the integer indicated by 'dt_hs'
		unsigned long									:16;	// [31:16]		- [undefined bits]

	} b;										//
	SPIFrame	frame;							// standard packet/frame

	testmode9spi_u(void)					{ init(0); }																																// instance initializer (consturctor)
	testmode9spi_u(unsigned long c)			{ init(c); }																																// instance initializer (consturctor)
	testmode9spi_u *init(unsigned long c)	{ frame.fields.content = c, frame.fields._address = SPI_PWM_DT_CFG; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }			// clear everything and set the address
	testmode9spi_u *clr(void)				{ frame.fields.content = 0; return this; }																									// just clear the bits, leaving the address intact
	testmode9spi_u *reset(void)				{ return clr(); }	

} testmode9spi;
typedef	testmode9spi		spi_pwm_dt_cfg;

//----------------------------------------------//
// spi_pwm_period_cfg
//----------------------------------------------//
//--------------------------------------
#define	TMSPI_R10						0xC9C + REG_OFFSET
#define	SPI_PWM_PERIOD_CFG				TMSPI_R10
//--------------------------------------
typedef union testmode10spi_u
{
	struct bitField_s									//
	{													// TMSPI_R10 bitmap...
		unsigned long	period							:16;	// [15:0]		- Indicates period of the PWM in the right-aligned mode, and half of the period in the center-aligned mode
		unsigned long									:16;	// [31:16]		- [undefined bits]

	} b;										//
	SPIFrame	frame;							// standard packet/frame

	testmode10spi_u(void)					{ init(0); }																																// instance initializer (consturctor)
	testmode10spi_u(unsigned long c)		{ init(c); }																																// instance initializer (consturctor)
	testmode10spi_u *init(unsigned long c)	{ frame.fields.content = c, frame.fields._address = SPI_PWM_PERIOD_CFG; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }		// clear everything and set the address
	testmode10spi_u *clr(void)				{ frame.fields.content = 0; return this; }																									// just clear the bits, leaving the address intact
	testmode10spi_u *reset(void)			{ return clr(); }	

} testmode10spi;
typedef	testmode10spi		spi_pwm_period_cfg;

//----------------------------------------------//
// spi_pwm_cfg
//----------------------------------------------//
//--------------------------------------
#define	TMSPI_R11					0xCA0 + REG_OFFSET
#define	SPI_PWM_CFG					TMSPI_R11
//--------------------------------------
typedef union testmode11spi_u
{
	struct bitField_s									//
	{													// TMSPI_R11 bitmap...
		unsigned long	brf_size						:8;		// [7:0]		- Duration of the bootstrap refresh pulse in clock cycles: pwm_brf_size*35.5ns
		unsigned long	brf_rfrsh_thr					:8;		// [15:8]		- Programmable threshold to bootstrap refresh feature. Defined in PWM resolution steps
		unsigned long	brf_num_cyc						:4;		// [19:16]		- Periodicity of the bootstrap refresh:
																	//0 - Off,
																	//1 - once every PWM Period,
																	//2 - once every 2 PWM Periods
																	//...
																	//15 - once every 15 PWM Periods
		unsigned long	brf_en							:1;		// [20]			- Enable bootstrap refresh functionality
		unsigned long									:5;		// [25:21]		- [undefined bits]
		unsigned long	init_state						:1;		// [26]			- Indicates whether pwm core output is inverse:
																	//1 - starts with 1,
																	//0 - starts with 0
		unsigned long	slew_sel						:2;		// [28:27]		- Gate driver slew time setting. The adjustable range select 
																	//	100ns(00), 
																	//	50ns(01), 
																	//	150ns(10), 
																	//	200ns(11) (with the condition being 20% to 80% and VBB=12V).
		unsigned long									:3;		// [31:29]		- [undefined bits]

	} b;										//
	SPIFrame	frame;							// standard packet/frame

	testmode11spi_u(void)					{ init(0); }																																// instance initializer (consturctor)
	testmode11spi_u(unsigned long c)		{ init(c); }																																// instance initializer (consturctor)
	testmode11spi_u *init(unsigned long c)	{ frame.fields.content = c, frame.fields._address = SPI_PWM_CFG; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }				// clear everything and set the address
	testmode11spi_u *clr(void)				{ frame.fields.content = 0; return this; }																									// just clear the bits, leaving the address intact
	testmode11spi_u *reset(void)			{ return clr(); }		

} testmode11spi;
typedef	testmode11spi		spi_pwm_cfg;

//----------------------------------------------//
// spi_pwm_ph_ctrl
//----------------------------------------------//
//--------------------------------------
#define	TMSPI_R12							0xCA4 + REG_OFFSET
#define	SPI_PWM_PH_CTRL						TMSPI_R12
//--------------------------------------
typedef union testmode12spi_u
{
	struct bitField_s									//
	{													// TMSPI_R12 bitmap...
		unsigned long	ph_a_en							:1;		// [0]			- Bit enables A PWM channel
		unsigned long	ph_b_en							:1;		// [1]			- Bit enables B PWM channel
		unsigned long	ph_c_en							:1;		// [2]			- Bit enables C PWM channel
		unsigned long									:29;	// [31:3]		- [undefined bits]

	} b;										//
	SPIFrame	frame;							// standard packet/frame

	testmode12spi_u(void)					{ init(0); }																																// instance initializer (consturctor)
	testmode12spi_u(unsigned long c)		{ init(c); }																																// instance initializer (consturctor)
	testmode12spi_u *init(unsigned long c)	{ frame.fields.content = c, frame.fields._address = SPI_PWM_PH_CTRL; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }			// clear everything and set the address
	testmode12spi_u *clr(void)				{ frame.fields.content = 0; return this; }																									// just clear the bits, leaving the address intact
	testmode12spi_u *reset(void)			{ return clr(); }	

} testmode12spi;
typedef	testmode12spi		spi_pwm_ph_ctrl;

//----------------------------------------------//
// spi_pwm_del_c_ctrl
//----------------------------------------------//
//--------------------------------------
#define	TMSPI_R13					0xCA8 + REG_OFFSET
#define	SPI_PWM_DEL_C_CTRL			TMSPI_R13
//--------------------------------------
typedef union testmode13spi_u
{
	struct bitField_s									//
	{													// TMSPI_R13 bitmap...
		unsigned long	del_c_en						:1;		// [0]			- Bit enable output delay feature
		unsigned long									:31;	// [31:1]		- [undefined bits]

	} b;										//
	SPIFrame	frame;							// standard packet/frame

	testmode13spi_u(void)					{ init(0); }																																// instance initializer (consturctor)
	testmode13spi_u(unsigned long c)		{ init(c); }																																// instance initializer (consturctor)
	testmode13spi_u *init(unsigned long c)	{ frame.fields.content = c, frame.fields._address = SPI_PWM_DEL_C_CTRL; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }		// clear everything and set the address
	testmode13spi_u *clr(void)				{ frame.fields.content = 0; return this; }																									// just clear the bits, leaving the address intact
	testmode13spi_u *reset(void)			{ return clr(); }	

} testmode13spi;
typedef	testmode13spi		spi_pwm_del_c_ctrl;

//----------------------------------------------//
// spi_pwm_del_b_ctrl
//----------------------------------------------//
//--------------------------------------
#define	TMSPI_R14					0xCAC + REG_OFFSET
#define	SPI_PWM_DEL_B_CTRL			TMSPI_R14
//--------------------------------------
typedef union testmode14spi_u
{
	struct bitField_s									//
	{													// TMSPI_R14 bitmap...
		unsigned long	del_b_en						:1;		// [0]			- Bit enable output delay feature
		unsigned long									:31;	// [31:1]		- [undefined bits]

	} b;										//
	SPIFrame	frame;							// standard packet/frame

	testmode14spi_u(void)					{ init(0); }																																// instance initializer (consturctor)
	testmode14spi_u(unsigned long c)		{ init(c); }																																// instance initializer (consturctor)
	testmode14spi_u *init(unsigned long c)	{ frame.fields.content = c, frame.fields._address = SPI_PWM_DEL_B_CTRL; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }		// clear everything and set the address
	testmode14spi_u *clr(void)				{ frame.fields.content = 0; return this; }																									// just clear the bits, leaving the address intact
	testmode14spi_u *reset(void)			{ return clr(); }	

} testmode14spi;
typedef	testmode14spi		spi_pwm_del_b_ctrl;

//----------------------------------------------//
// spi_pwm_del_a_ctrl
//----------------------------------------------//
//--------------------------------------
#define	TMSPI_R15					0xCB0 + REG_OFFSET
#define	SPI_PWM_DEL_A_CTRL			TMSPI_R15
//--------------------------------------
typedef union testmode15spi_u
{
	struct bitField_s									//
	{													// TMSPI_R15 bitmap...
		unsigned long	del_a_en						:1;		// [0]			- Bit enable output delay feature
		unsigned long									:31;	// [31:1]		- [undefined bits]

	} b;										//
	SPIFrame	frame;							// standard packet/frame

	testmode15spi_u(void)					{ init(0); }																																// instance initializer (consturctor)
	testmode15spi_u(unsigned long c)		{ init(c); }																																// instance initializer (consturctor)
	testmode15spi_u *init(unsigned long c)	{ frame.fields.content = c, frame.fields._address = SPI_PWM_DEL_A_CTRL; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }		// clear everything and set the address
	testmode15spi_u *clr(void)				{ frame.fields.content = 0; return this; }																									// just clear the bits, leaving the address intact
	testmode15spi_u *reset(void)			{ return clr(); }	

} testmode15spi;
typedef	testmode15spi		spi_pwm_del_a_ctrl;

//----------------------------------------------//
// spi_pwm_comp1a
//----------------------------------------------//
//--------------------------------------
#define	TMSPI_R16					0xCB4 + REG_OFFSET
#define	SPI_PWM_COMP1A				TMSPI_R16
//--------------------------------------
typedef union testmode16spi_u
{
	struct bitField_s									//
	{													// TMSPI_R16 bitmap...
		unsigned long	comp1a							:16;	// [15:0]		- Indicates start of the PWM active state in the center-aligned mode, ignores in the edge-aligned mode for i-channel
		unsigned long									:16;	// [31:16]		- [undefined bits]

	} b;										//
	SPIFrame	frame;							// standard packet/frame

	testmode16spi_u(void)					{ init(0); }																																// instance initializer (consturctor)
	testmode16spi_u(unsigned long c)		{ init(c); }																																// instance initializer (consturctor)
	testmode16spi_u *init(unsigned long c)	{ frame.fields.content = c, frame.fields._address = SPI_PWM_COMP1A; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }			// clear everything and set the address
	testmode16spi_u *clr(void)				{ frame.fields.content = 0; return this; }																									// just clear the bits, leaving the address intact
	testmode16spi_u *reset(void)			{ return clr(); }	

} testmode16spi;
typedef	testmode16spi		spi_pwm_comp1a;

//----------------------------------------------//
// spi_pwm_comp2a
//----------------------------------------------//
//--------------------------------------
#define	TMSPI_R17					0xCB8 + REG_OFFSET
#define	SPI_PWM_COMP2A				TMSPI_R17
//--------------------------------------
typedef union testmode17spi_u
{
	struct bitField_s									//
	{													// TMSPI_R17 bitmap...
		unsigned long	comp2a							:16;	// [15:0]		- Indicates start of the PWM active state in the center-aligned mode, ignores in the edge-aligned mode for i-channel
		unsigned long									:16;	// [31:16]		- [undefined bits]

	} b;										//
	SPIFrame	frame;							// standard packet/frame

	testmode17spi_u(void)					{ init(0); }																																// instance initializer (consturctor)
	testmode17spi_u(unsigned long c)		{ init(c); }																																// instance initializer (consturctor)
	testmode17spi_u *init(unsigned long c)	{ frame.fields.content = c, frame.fields._address = SPI_PWM_COMP2A; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }			// clear everything and set the address
	testmode17spi_u *clr(void)				{ frame.fields.content = 0; return this; }																									// just clear the bits, leaving the address intact
	testmode17spi_u *reset(void)			{ return clr(); }	

} testmode17spi;
typedef	testmode17spi		spi_pwm_comp2a;

//----------------------------------------------//
// spi_pwm_comp1b
//----------------------------------------------//
//--------------------------------------
#define	TMSPI_R18					0xCBC + REG_OFFSET
#define	SPI_PWM_COMP1B				TMSPI_R18
//--------------------------------------
typedef union testmode18spi_u
{
	struct bitField_s									//
	{													// TMSPI_R18 bitmap...
		unsigned long	comp1b							:16;	// [15:0]		- Indicates start of the PWM active state in the center-aligned mode, ignores in the edge-aligned mode for i-channel
		unsigned long									:16;	// [31:16]		- [undefined bits]

	} b;										//
	SPIFrame	frame;							// standard packet/frame

	testmode18spi_u(void)					{ init(0); }																																// instance initializer (consturctor)
	testmode18spi_u(unsigned long c)		{ init(c); }																																// instance initializer (consturctor)
	testmode18spi_u *init(unsigned long c)	{ frame.fields.content = c, frame.fields._address = SPI_PWM_COMP1B; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }			// clear everything and set the address
	testmode18spi_u *clr(void)				{ frame.fields.content = 0; return this; }																									// just clear the bits, leaving the address intact
	testmode18spi_u *reset(void)			{ return clr(); }	

} testmode18spi;
typedef	testmode18spi		spi_pwm_comp1b;

//----------------------------------------------//
// spi_pwm_comp2b
//----------------------------------------------//
//--------------------------------------
#define	TMSPI_R19					0xCC0 + REG_OFFSET
#define	SPI_PWM_COMP2B				TMSPI_R19
//--------------------------------------
typedef union testmode19spi_u
{
	struct bitField_s									//
	{													// TMSPI_R19 bitmap...
		unsigned long	comp2b							:16;	// [15:0]		- Indicates start of the PWM active state in the center-aligned mode, ignores in the edge-aligned mode for i-channel
		unsigned long									:16;	// [31:16]		- [undefined bits]

	} b;										//
	SPIFrame	frame;							// standard packet/frame

	testmode19spi_u(void)					{ init(0); }																																// instance initializer (consturctor)
	testmode19spi_u(unsigned long c)		{ init(c); }																																// instance initializer (consturctor)
	testmode19spi_u *init(unsigned long c)	{ frame.fields.content = c, frame.fields._address = SPI_PWM_COMP2B; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }			// clear everything and set the address
	testmode19spi_u *clr(void)				{ frame.fields.content = 0; return this; }																									// just clear the bits, leaving the address intact
	testmode19spi_u *reset(void)			{ return clr(); }	

} testmode19spi;
typedef	testmode19spi		spi_pwm_comp2b;

//----------------------------------------------//
// spi_pwm_comp1c
//----------------------------------------------//
//--------------------------------------
#define	TMSPI_R20					0xCC4 + REG_OFFSET
#define	SPI_PWM_COMP1C				TMSPI_R20
//--------------------------------------
typedef union testmode20spi_u
{
	struct bitField_s									//
	{													// TMSPI_R20 bitmap...
		unsigned long	comp1c							:16;	// [15:0]		- Indicates start of the PWM active state in the center-aligned mode, ignores in the edge-aligned mode for i-channel
		unsigned long									:16;	// [31:16]		- [undefined bits]

	} b;										//
	SPIFrame	frame;							// standard packet/frame

	testmode20spi_u(void)					{ init(0); }																																// instance initializer (consturctor)
	testmode20spi_u(unsigned long c)		{ init(c); }																																// instance initializer (consturctor)
	testmode20spi_u *init(unsigned long c)	{ frame.fields.content = c, frame.fields._address = SPI_PWM_COMP1C; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }			// clear everything and set the address
	testmode20spi_u *clr(void)				{ frame.fields.content = 0; return this; }																									// just clear the bits, leaving the address intact
	testmode20spi_u *reset(void)			{ return clr(); }	

} testmode20spi;
typedef	testmode20spi		spi_pwm_comp1c;

//----------------------------------------------//
// spi_hw_password_status
//----------------------------------------------//
#define	TMSPI_R21					0xCC8 + REG_OFFSET
#define	SPI_PWM_COMP2C				TMSPI_R21
//--------------------------------------
typedef union testmode21spi_u
{
	struct bitField_s									//
	{													// TMSPI_R21 bitmap...
		unsigned long	comp2c							:16;	// [15:0]		- Indicates start of the PWM active state in the center-aligned mode, ignores in the edge-aligned mode for i-channel
		unsigned long									:16;	// [31:16]		- [undefined bits]

	} b;										//
	SPIFrame	frame;							// standard packet/frame

	testmode21spi_u(void)					{ init(0); }																																// instance initializer (consturctor)
	testmode21spi_u(unsigned long c)		{ init(c); }																																// instance initializer (consturctor)
	testmode21spi_u *init(unsigned long c)	{ frame.fields.content = c, frame.fields._address = SPI_PWM_COMP2C; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }			// clear everything and set the address
	testmode21spi_u *clr(void)				{ frame.fields.content = 0; return this; }																									// just clear the bits, leaving the address intact
	testmode21spi_u *reset(void)			{ return clr(); }	

} testmode21spi;
typedef	testmode21spi		spi_pwm_comp2c;

//----------------------------------------------//
// spi_hw_password_status
//----------------------------------------------//
#define	TMSPI_R22					0xCCC + REG_OFFSET
#define	SPI_MSG_CFG					TMSPI_R22
//--------------------------------------
typedef union testmode22spi_u
{
	struct bitField_s									//
	{													// TMSPI_R22 bitmap...
		unsigned long	tams							:8;		// [7:0]		- Analog multiplexer Settling time , time in clock periods
		unsigned long	tcas							:8;		// [15:8]		- Current Settling Time, time in clock periods
		unsigned long	mcurr_log						:4;		// [19:16]		- Current Measurement periodicity (logarithmic): current measurement is performed once over 2^(MCURR) cycles
		unsigned long	nserv_log						:4;		// [23:20]		- Service Measurement periodicity (logarithmic): service measurement is performed once over 2^(NSERV+MCURR) cycles
		unsigned long									:8;		// [31:24]		- [undefined bits]

	} b;										//
	SPIFrame	frame;							// standard packet/frame

	testmode22spi_u(void)					{ init(0); }																																// instance initializer (consturctor)
	testmode22spi_u(unsigned long c)		{ init(c); }																																// instance initializer (consturctor)
	testmode22spi_u *init(unsigned long c)	{ frame.fields.content = c, frame.fields._address = SPI_MSG_CFG; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }				// clear everything and set the address
	testmode22spi_u *clr(void)				{ frame.fields.content = 0; return this; }																									// just clear the bits, leaving the address intact
	testmode22spi_u *reset(void)			{ return clr(); }	

} testmode22spi;
typedef	testmode22spi		spi_msg_cfg;

//----------------------------------------------//
// spi_hw_password_status
//----------------------------------------------//
#define	TMSPI_R23					0xCD0 + REG_OFFSET
#define	SPI_MSQ_AMCS_CTRL			TMSPI_R23
//--------------------------------------
typedef union testmode23spi_u
{
	struct bitField_s									//
	{													// TMSPI_R23 bitmap...
		unsigned long	amcs							:3;			// [2:0]			- Analog Multiplexor Channel Select
		unsigned long									:29;		// [31:3]			- [undefined bits]

	} b;										//
	SPIFrame	frame;							// standard packet/frame

	testmode23spi_u(void)					{ init(0); }																																// instance initializer (consturctor)
	testmode23spi_u(unsigned long c)		{ init(c); }																																// instance initializer (consturctor)
	testmode23spi_u *init(unsigned long c)	{ frame.fields.content = c, frame.fields._address = SPI_MSQ_AMCS_CTRL; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }			// clear everything and set the address
	testmode23spi_u *clr(void)				{ frame.fields.content = 0; return this; }																									// just clear the bits, leaving the address intact
	testmode23spi_u *reset(void)			{ return clr(); }	

} testmode23spi;
typedef	testmode23spi		spi_msq_amcs_ctrl;

//----------------------------------------------//
// spi_hw_password_status
//----------------------------------------------//
#define	TMSPI_R24					0xCD4 + REG_OFFSET
#define	SPI_MSQ_CMDR0				TMSPI_R24
//--------------------------------------
typedef union testmode24spi_u
{
	struct bitField_s									//
	{													// TMSPI_R24 bitmap...
		unsigned long	cmdr							:12;		// [11:0]			- Current Measurement Data Registers [0..2]. Register #2 is used only in TSCM mode
		unsigned long									:20;		// [31:12]			- [undefined bits]

	} b;										//
	SPIFrame	frame;							// standard packet/frame

	testmode24spi_u(void)					{ init(0); }																																// instance initializer (consturctor)
	testmode24spi_u(unsigned long c)		{ init(c); }																																// instance initializer (consturctor)
	testmode24spi_u *init(unsigned long c)	{ frame.fields.content = c, frame.fields._address = SPI_MSQ_CMDR0; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }				// clear everything and set the address
	testmode24spi_u *clr(void)				{ frame.fields.content = 0; return this; }																									// just clear the bits, leaving the address intact
	testmode24spi_u *reset(void)			{ return clr(); }	

} testmode24spi;
typedef	testmode24spi		spi_msq_cmdr0;

//----------------------------------------------//
// spi_hw_password_status
//----------------------------------------------//
#define	TMSPI_R25					0xCD8 + REG_OFFSET
#define	SPI_MSQ_CMDR1				TMSPI_R25
//--------------------------------------
typedef union testmode25spi_u
{
	struct bitField_s									//
	{													// TMSPI_R25 bitmap...
		unsigned long	cmdr							:12;		// [11:0]		- Current Measurement Data Registers [0..2]. Register #2 is used only in TSCM mode
		unsigned long									:20;		// [31:12]		- [undefined bits]

	} b;										//
	SPIFrame	frame;							// standard packet/frame

	testmode25spi_u(void)					{ init(0); }																																// instance initializer (consturctor)
	testmode25spi_u(unsigned long c)		{ init(c); }																																// instance initializer (consturctor)
	testmode25spi_u *init(unsigned long c)	{ frame.fields.content = c, frame.fields._address = SPI_MSQ_CMDR1; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }				// clear everything and set the address
	testmode25spi_u *clr(void)				{ frame.fields.content = 0; return this; }																									// just clear the bits, leaving the address intact
	testmode25spi_u *reset(void)			{ return clr(); }	

} testmode25spi;
typedef	testmode25spi		spi_msq_cmdr1;

//----------------------------------------------//
// spi_hw_password_status
//----------------------------------------------//
#define	TMSPI_R26					0xCDC + REG_OFFSET
#define	SPI_MSQ_VBB		TMSPI_R26
//--------------------------------------
typedef union testmode26spi_u
{
	struct bitField_s									//
	{													// TMSPI_R26 bitmap...
		unsigned long	vbbdr							:12;		// [11:0]		- VBB Measurement Data Registers
		unsigned long									:20;		// [31:12]		- [undefined bits]

	} b;										//
	SPIFrame	frame;							// standard packet/frame

	testmode26spi_u(void)					{ init(0); }																																// instance initializer (consturctor)
	testmode26spi_u(unsigned long c)		{ init(c); }																																// instance initializer (consturctor)
	testmode26spi_u *init(unsigned long c)	{ frame.fields.content = c, frame.fields._address = SPI_MSQ_VBB; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }				// clear everything and set the address
	testmode26spi_u *clr(void)				{ frame.fields.content = 0; return this; }																									// just clear the bits, leaving the address intact
	testmode26spi_u *reset(void)			{ return clr(); }	

} testmode26spi;
typedef	testmode26spi		spi_msq_vbb;

//----------------------------------------------//
// spi_hw_password_status
//----------------------------------------------//
#define	TMSPI_R27					0xCE0 + REG_OFFSET
#define	SPI_MSQ_VCMD				TMSPI_R27
//--------------------------------------
typedef union testmode27spi_u
{
	struct bitField_s									//
	{													// TMSPI_R27 bitmap...
		unsigned long	smdr							:12;		// [11:0]		- Vcmd service Measurement Data Registers, amount of registers is determined by the value of MSQ_SMCH_N parameter
		unsigned long									:20;		// [31:12]		- [undefined bits]

	} b;										//
	SPIFrame	frame;							// standard packet/frame

	testmode27spi_u(void)					{ init(0); }																																// instance initializer (consturctor)
	testmode27spi_u(unsigned long c)		{ init(c); }																																// instance initializer (consturctor)
	testmode27spi_u *init(unsigned long c)	{ frame.fields.content = c, frame.fields._address = SPI_MSQ_VCMD; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }				// clear everything and set the address
	testmode27spi_u *clr(void)				{ frame.fields.content = 0; return this; }																									// just clear the bits, leaving the address intact
	testmode27spi_u *reset(void)			{ return clr(); }	

} testmode27spi;
typedef	testmode27spi		spi_msq_vcmd;

//----------------------------------------------//
// spi_hw_password_status
//----------------------------------------------//
#define	TMSPI_R28					0xCE4 + REG_OFFSET
#define	SPI_MSQ_VTEMP				TMSPI_R28
//--------------------------------------
typedef union testmode28spi_u
{
	struct bitField_s									//
	{													// TMSPI_R28 bitmap...
		unsigned long	smdr							:12;		// [11:0]		- Vntc service Measurement Data Registers, amount of registers is determined by the value of MSQ_SMCH_N parameter
		unsigned long									:20;		// [31:12]		- [undefined bits]

	} b;										//
	SPIFrame	frame;							// standard packet/frame

	testmode28spi_u(void)					{ init(0); }																																// instance initializer (consturctor)
	testmode28spi_u(unsigned long c)		{ init(c); }																																// instance initializer (consturctor)
	testmode28spi_u *init(unsigned long c)	{ frame.fields.content = c, frame.fields._address = SPI_MSQ_VTEMP; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }				// clear everything and set the address
	testmode28spi_u *clr(void)				{ frame.fields.content = 0; return this; }																									// just clear the bits, leaving the address intact
	testmode28spi_u *reset(void)			{ return clr(); }	

} testmode28spi;
typedef	testmode28spi		spi_msq_vtemp;

//----------------------------------------------//
// spi_hw_password_status
//----------------------------------------------//
#define	TMSPI_R29					0xCE8 + REG_OFFSET
#define	SPI_MSQ_VNTC				TMSPI_R29
//--------------------------------------
typedef union testmode29spi_u
{
	struct bitField_s									//
	{													// TMSPI_R29 bitmap...
		unsigned long	smdr							:12;		// [11:0]		- Vntc service Measurement Data Registers, amount of registers is determined by the value of MSQ_SMCH_N parameter
		unsigned long									:20;		// [31:12]		- [undefined bits]

	} b;										//
	SPIFrame	frame;							// standard packet/frame

	testmode29spi_u(void)					{ init(0); }																																// instance initializer (consturctor)
	testmode29spi_u(unsigned long c)		{ init(c); }																																// instance initializer (consturctor)
	testmode29spi_u *init(unsigned long c)	{ frame.fields.content = c, frame.fields._address = SPI_MSQ_VNTC; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }				// clear everything and set the address
	testmode29spi_u *clr(void)				{ frame.fields.content = 0; return this; }																									// just clear the bits, leaving the address intact
	testmode29spi_u *reset(void)			{ return clr(); }	

} testmode29spi;
typedef	testmode29spi		spi_msq_vntc;

//----------------------------------------------//
// spi_hw_password_status
//----------------------------------------------//
#define	TMSPI_R30					0xCEC + REG_OFFSET
#define	SPI_MSQ_VOS					TMSPI_R30
//--------------------------------------
typedef union testmode30spi_u
{
	struct bitField_s									//
	{													// TMSPI_R30 bitmap...
		unsigned long	smdr							:12;		// [11:0]		- Vos service Measurement Data Registers, amount of registers is determined by the value of MSQ_SMCH_N parameter
		unsigned long									:20;		// [31:12]		- [undefined bits]

	} b;										//
	SPIFrame	frame;							// standard packet/frame

	testmode30spi_u(void)					{ init(0); }																																// instance initializer (consturctor)
	testmode30spi_u(unsigned long c)		{ init(c); }																																// instance initializer (consturctor)
	testmode30spi_u *init(unsigned long c)	{ frame.fields.content = c, frame.fields._address = SPI_MSQ_VOS; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }				// clear everything and set the address
	testmode30spi_u *clr(void)				{ frame.fields.content = 0; return this; }																									// just clear the bits, leaving the address intact
	testmode30spi_u *reset(void)			{ return clr(); }	

} testmode30spi;
typedef	testmode30spi		spi_msq_vos;

//----------------------------------------------//
// spi_irqm_cpu_it_pend
//----------------------------------------------//
 #define TMSPI_R31					0xCF0 + REG_OFFSET
 #define SPI_IRQM_CPU_IT_PEND		TMSPI_R31
//----------------------------------------------//
typedef union testmode31spi_u
{
	struct bitField_s 
	{
		unsigned long									:7;			// [6:0]		- [undefined bits]
		unsigned long	sys_timer_it_pend				:1;			// [7]			- write 1 to clear bit, which request CPU interrupt from system timer
		unsigned long									:12;		// [20:8]		- [undefined bits]
		unsigned long	int_it_pend						:1;			// [21]			- write 1 to clear bit, which request CPU interrupt, can be caused by any master on the bus
		unsigned long	stimer0_it_pend					:1;			// [22]			- write 1 to clear bit, which request CPU interrupt from simple timer #0
		unsigned long	timer_it_pend					:1;			// [23]			- write 1 to clear bit, which request CPU interrupt from Timer
		unsigned long	pwm_it_pend						:1;			// [24]			- write 1 to clear bit, which request CPU interrupt from Pwm
		unsigned long	sm_it_pend						:1;			// [25]			- write 1 to clear bit, which request CPU interrupt from SM
		unsigned long	vbb_it_pend						:1;			// [26]			- write 1 to clear bit, which request CPU interrupt from VBB
		unsigned long	cm_it_pend						:1;			// [27]			- write 1 to clear bit, which request CPU interrupt from CM
		unsigned long	extpwm_it_pend					:1;			// [28]			- write 1 to clear bit, which request CPU interrupt from extpwm demod
		unsigned long	brake_it_pend					:1;			// [29]			- write 1 to clear bit, which request CPU BRAKE interrupt
		unsigned long	fault_it_pend					:1;			// [30]			- write 1 to clear bit, which request CPU interrupt from Fault
		unsigned long									:1;			// [31]			- [undefined bits]
	} b;
	SPIFrame	frame;

	testmode31spi_u(void)					{ init(0); }
	testmode31spi_u(unsigned long c)		{ init(c); }
	testmode31spi_u *init(unsigned long c)	{ frame.fields.content = c,	frame.fields._address = SPI_IRQM_CPU_IT_PEND; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }
	testmode31spi_u *clr(void)				{ frame.fields.content = 0; return this; }
	testmode31spi_u *reset(void)			{ return clr(); }

} testmode31spi;
typedef testmode31spi		spi_irqm_cpu_it_pend;

//----------------------------------------------//
// spi_irqm_pdsp_it_pend
//----------------------------------------------//
 #define TMSPI_R32					0xCF4 + REG_OFFSET
 #define SPI_IRQM_PDSP_IT_PEND		TMSPI_R32
//----------------------------------------------//
typedef union testmode32spi_u
{
	struct bitField_s 
	{
		unsigned long	cm_it_pend						:1;			// [0]			- Write 1 to clear bit, which request PDSP interrupt from CM
		unsigned long	pwm_it_pend						:1;			// [1]			- Write 1 to clear bit, which request PDSP interrupt from PWM
		unsigned long	int_it_pend						:1;			// [2]			- Write 1 to clear bit, which request PDSP interrupt, can be caused by any master on the bus
		unsigned long	vbb_it_pend						:1;			// [3]			- Write 1 to clear bit, which request PDSP interrupt from VBB
		unsigned long									:28;		// [31:4]		- [undefined bits]

	} b;
	SPIFrame	frame;

	testmode32spi_u(void)					{ init(0); }
	testmode32spi_u(unsigned long c)		{ init(c); }
	testmode32spi_u *init(unsigned long c)	{ frame.fields.content = c,	frame.fields._address = SPI_IRQM_PDSP_IT_PEND; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }
	testmode32spi_u *clr(void)				{ frame.fields.content = 0; return this; }
	testmode32spi_u *reset(void)			{ return clr(); }

} testmode32spi;
typedef testmode32spi		spi_irqm_pdsp_it_pend;

//----------------------------------------------//
// spi_irqm_cpu_it_en
//----------------------------------------------//
 #define TMSPI_R33					0xCF8 + REG_OFFSET
 #define SPI_IRQM_CPU_IT_EN			TMSPI_R33
//----------------------------------------------//
typedef union testmode33spi_u
{
	struct bitField_s 
	{
		unsigned long									:7;			// [6:0]		- [undefined bits]
		unsigned long	sys_timer_it_en					:1;			// [7]			- Enable CPU interrupt from sys timer
		unsigned long									:12;		// [20:8]		- [undefined bits]
		unsigned long	int_it_en						:1;			// [21]			- Enable CPU interrupt
		unsigned long	stimer0_it_en					:1;			// [22]			- Enable CPU interrupt from Simple Timer #0
		unsigned long	timer_it_en						:1;			// [23]			- Enable CPU interrupt from Timer
		unsigned long	pwm_it_en						:1;			// [24]			- Enable CPU interrupt from Pwm
		unsigned long	sm_it_en						:1;			// [25]			- Enable CPU interrupt from SM
		unsigned long	vbb_it_en						:1;			// [26]			- Enable CPU interrupt from VBB
		unsigned long	cm_it_en						:1;			// [27]			- Enable CPU interrupt from CM
		unsigned long	extpwm_it_en					:1;			// [28]			- Enable CPU interrupt from extpwm demodulator
		unsigned long	brake_it_en						:1;			// [29]			- Enable CPU BRAKE interrupt
		unsigned long	fault_it_en						:1;			// [30]			- Enable CPU interrupt from Fault
		unsigned long									:1;			// [31]			- [undefined bits]

	} b;
	SPIFrame	frame;

	testmode33spi_u(void)					{ init(0); }
	testmode33spi_u(unsigned long c)		{ init(c); }
	testmode33spi_u *init(unsigned long c)	{ frame.fields.content = c,	frame.fields._address = SPI_IRQM_CPU_IT_EN; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }
	testmode33spi_u *clr(void)				{ frame.fields.content = 0; return this; }
	testmode33spi_u *reset(void)			{ return clr(); }

} testmode33spi;
typedef testmode33spi		spi_irqm_cpu_it_en;

//----------------------------------------------//
// spi_irqm_cpu_it_en_set
//----------------------------------------------//
 #define TMSPI_R34					0xCFC + REG_OFFSET
 #define SPI_IRQM_CPU_IT_EN_SET		TMSPI_R34
//----------------------------------------------//
typedef union testmode34spi_u
{
	struct bitField_s 
	{
		unsigned long									:7;			// [6:0]		- [undefined bits]
		unsigned long	sys_timer_it_en					:1;			// [7]			- Enable CPU interrupt from sys timer
		unsigned long									:12;		// [20:8]		- [undefined bits]
		unsigned long	int_it_en						:1;			// [21]			- Enable CPU interrupt
		unsigned long	stimer0_it_en					:1;			// [22]			- Enable CPU interrupt from Simple Timer #0
		unsigned long	timer_it_en						:1;			// [23]			- Enable CPU interrupt from Timer
		unsigned long	pwm_it_en						:1;			// [24]			- Enable CPU interrupt from Pwm
		unsigned long	sm_it_en						:1;			// [25]			- Enable CPU interrupt from SM
		unsigned long	vbb_it_en						:1;			// [26]			- Enable CPU interrupt from VBB
		unsigned long	cm_it_en						:1;			// [27]			- Enable CPU interrupt from CM
		unsigned long	extpwm_it_en					:1;			// [28]			- Enable CPU interrupt from extpwm demodulator
		unsigned long	brake_it_en						:1;			// [29]			- Enable CPU BRAKE interrupt
		unsigned long	fault_it_en						:1;			// [30]			- Enable CPU interrupt from Fault
		unsigned long									:1;			// [31]			- [undefined bits]

	} b;
	SPIFrame	frame;

	testmode34spi_u(void)					{ init(0); }
	testmode34spi_u(unsigned long c)		{ init(c); }
	testmode34spi_u *init(unsigned long c)	{ frame.fields.content = c,	frame.fields._address = SPI_IRQM_CPU_IT_EN_SET; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }
	testmode34spi_u *clr(void)				{ frame.fields.content = 0; return this; }
	testmode34spi_u *reset(void)			{ return clr(); }

} testmode34spi;
typedef testmode34spi		spi_irqm_cpu_it_en_set;

//----------------------------------------------//
// spi_irqm_cpu_it_en_clr
//----------------------------------------------//
 #define TMSPI_R35					0xD00 + REG_OFFSET
 #define SPI_IRQM_CPU_IT_EN_CLR		TMSPI_R35
//----------------------------------------------//
typedef union testmode35spi_u
{
	struct bitField_s 
	{
		unsigned long									:7;			// [6:0]		- [undefined bits]
		unsigned long	sys_timer_it_en					:1;			// [7]			- Enable CPU interrupt from sys timer
		unsigned long									:12;		// [20:8]		- [undefined bits]
		unsigned long	int_it_en						:1;			// [21]			- Enable CPU interrupt
		unsigned long	stimer0_it_en					:1;			// [22]			- Enable CPU interrupt from Simple Timer #0
		unsigned long	timer_it_en						:1;			// [23]			- Enable CPU interrupt from Timer
		unsigned long	pwm_it_en						:1;			// [24]			- Enable CPU interrupt from Pwm
		unsigned long	sm_it_en						:1;			// [25]			- Enable CPU interrupt from SM
		unsigned long	vbb_it_en						:1;			// [26]			- Enable CPU interrupt from VBB
		unsigned long	cm_it_en						:1;			// [27]			- Enable CPU interrupt from CM
		unsigned long	extpwm_it_en					:1;			// [28]			- Enable CPU interrupt from extpwm demodulator
		unsigned long	brake_it_en						:1;			// [29]			- Enable CPU BRAKE interrupt
		unsigned long	fault_it_en						:1;			// [30]			- Enable CPU interrupt from Fault
		unsigned long									:1;			// [31]			- [undefined bits]

	} b;
	SPIFrame	frame;

	testmode35spi_u(void)					{ init(0); }
	testmode35spi_u(unsigned long c)		{ init(c); }
	testmode35spi_u *init(unsigned long c)	{ frame.fields.content = c,	frame.fields._address = SPI_IRQM_CPU_IT_EN_CLR; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }
	testmode35spi_u *clr(void)				{ frame.fields.content = 0; return this; }
	testmode35spi_u *reset(void)			{ return clr(); }

} testmode35spi;
typedef testmode35spi		spi_irqm_cpu_it_en_clr;

//----------------------------------------------//
// spi_irqm_pdsp_it_en
//----------------------------------------------//
 #define TMSPI_R36					0xD04 + REG_OFFSET
 #define SPI_IRQM_PDSP_IT_EN		TMSPI_R36
//----------------------------------------------//
typedef union testmode36spi_u
{
	struct bitField_s 
	{
		unsigned long	cm_it_en						:1;			// [0]			- Enable PDSP interrupt from AdcCur
		unsigned long	pwm_it_en						:1;			// [1]			- Enable PDSP interrupt from Pwm
		unsigned long	int_it_en						:1;			// [2]			- Enable PDSP interrupt
		unsigned long	vbb_it_en						:1;			// [3]			- Enable PDSP interrupt from ADC VBB
		unsigned long									:28;		// [31:4]		- [undefined bits]

	} b;
	SPIFrame	frame;

	testmode36spi_u(void)					{ init(0); }
	testmode36spi_u(unsigned long c)		{ init(c); }
	testmode36spi_u *init(unsigned long c)	{ frame.fields.content = c,	frame.fields._address = SPI_IRQM_PDSP_IT_EN; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }
	testmode36spi_u *clr(void)				{ frame.fields.content = 0; return this; }
	testmode36spi_u *reset(void)			{ return clr(); }

} testmode36spi;
typedef testmode36spi		spi_irqm_pdsp_it_en;

//----------------------------------------------//
// spi_irqm_it_req
//----------------------------------------------//
 #define TMSPI_R37					0xD08 + REG_OFFSET
 #define SPI_IRQM_IT_REQ			TMSPI_R37
//----------------------------------------------//
typedef union testmode37spi_u
{
	struct bitField_s 
	{
		unsigned long	pdsp_it_req						:1;			// [0]			- Write 1, to request PDSP interrupt
		unsigned long	cpu_it_req						:1;			// [1]			- Write 1, to request CPU interrupt
		unsigned long									:30;		// [31:2]		- [undefined bits]

	} b;
	SPIFrame	frame;

	testmode37spi_u(void)					{ init(0); }
	testmode37spi_u(unsigned long c)		{ init(c); }
	testmode37spi_u *init(unsigned long c)	{ frame.fields.content = c,	frame.fields._address = SPI_IRQM_IT_REQ; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }
	testmode37spi_u *clr(void)				{ frame.fields.content = 0; return this; }
	testmode37spi_u *reset(void)			{ return clr(); }

} testmode37spi;
typedef testmode37spi		spi_irqm_it_req;

//----------------------------------------------//
// spi_ftm_ft_status
//----------------------------------------------//
 #define TMSPI_R38					0xD0C + REG_OFFSET
 #define SPI_FTM_FT_STATUS			TMSPI_R38
//----------------------------------------------//
typedef union testmode38spi_u
{
	struct bitField_s 
	{
		unsigned long	reserved0							:1;			// [0]			- reserved for future use
		unsigned long	ot_status							:1;			// [1]			- Save 1 if fault was caused by over temperature
		unsigned long	vbb_uv_status						:1;			// [2]			- Save 1 if fault was caused by VBB under voltage shut-down
		unsigned long	vbb_ov_status						:1;			// [3]			- Save 1 if fault was caused by VBB over voltage
		unsigned long	wd_status							:1;			// [4]			- Save 1 if fault was caused by WD
		unsigned long	sfsm_rst_status						:1;			// [5]			- Save 1 if startup fsm requested rst
		unsigned long	bus_status							:1;			// [6]			- Save 1 in case of bus access by unknown address
		unsigned long	reserved1							:1;			// [7]			- Save 1 if fault was cause by Loss of Communication WD
		unsigned long	reserved2							:1;			// [8]			- reserved for future use
		unsigned long	vreg_uv_status						:1;			// [9]			- Save 1 in case of VREG UV
		unsigned long	reserved3							:1;			// [10]			- reserved for future use
		unsigned long	boot_a_uv_status					:1;			// [11]			- Save 1 in case of BOOT UV on phase A
		unsigned long	boot_b_uv_status					:1;			// [12]			- Save 1 in case of BOOT UV on phase B
		unsigned long	boot_c_uv_status					:1;			// [13]			- Save 1 in case of BOOT UV on phase C
		unsigned long	se_status							:1;			// [14]			- Save 1 in case of SPI serial error (active only if the serial IF is configured as SPI)
		unsigned long	reserved4							:1;			// [15]			- reserved for future use
		unsigned long	vds_ls_a_status						:1;			// [16]			- Save 1 if OCP fault was cause by LS on phase A
		unsigned long	vds_ls_b_status						:1;			// [17]			- Save 1 if OCP fault was cause by LS on phase B
		unsigned long	vds_ls_c_status						:1;			// [18]			- Save 1 if OCP fault was cause by LS on phase C
		unsigned long	vds_hs_a_status						:1;			// [19]			- Save 1 if OCP fault was cause by HS on phase A
		unsigned long	vds_hs_b_status						:1;			// [20]			- Save 1 if OCP fault was cause by HS on phase B
		unsigned long	vds_hs_c_status						:1;			// [21]			- Save 1 if OCP fault was cause by HS on phase C
		unsigned long										:10;		// [31:22]		- [undefined bits]

	} b;
	SPIFrame	frame;

	testmode38spi_u(void)					{ init(0); }
	testmode38spi_u(unsigned long c)		{ init(c); }
	testmode38spi_u *init(unsigned long c)	{ frame.fields.content = c,	frame.fields._address = SPI_FTM_FT_STATUS; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }
	testmode38spi_u *clr(void)				{ frame.fields.content = 0; return this; }
	testmode38spi_u *reset(void)			{ return clr(); }

} testmode38spi;
typedef testmode38spi		spi_ftm_ft_status;

//----------------------------------------------//
// spi_ftm_ft_en
//----------------------------------------------//
 #define TMSPI_R39					0xD10 + REG_OFFSET
 #define SPI_FTM_FT_EN				TMSPI_R39
//----------------------------------------------//
typedef union testmode39spi_u
{
	struct bitField_s 
	{
		unsigned long	vds_en								:1;			// [0]			- Enable over current fault for all phases
		unsigned long	ot_en								:1;			// [1]			- Enable over temperature fault
		unsigned long	vbb_uv_en							:1;			// [2]			- Enable under voltage shut-down fault
		unsigned long	vbb_ov_en							:1;			// [3]			- Enable over voltage fault
		unsigned long	wd_en								:1;			// [4]			- Enable WD fault
		unsigned long	sfsm_rst_en							:1;			// [5]			- Enable startup fsm requested rst
		unsigned long	bus_en								:1;			// [6]			- Enable wrong address bus access fault
		unsigned long	reserved0							:2;			// [8:7]		- reserved for future use
		unsigned long	vreg_uv_en							:1;			// [9]			- Enable VREG UV fault
		unsigned long	reserved1							:1;			// [10]			- reserved for future use
		unsigned long	boot_a_uv_en						:1;			// [11]			- Enable BOOT UV fault on phase A
		unsigned long	boot_b_uv_en						:1;			// [12]			- Enable BOOT UV fault on phase B
		unsigned long	boot_c_uv_en						:1;			// [13]			- Enable BOOT UV fault on phase C
		unsigned long	se_en								:1;			// [14]			- Enable SPI Serial Error fault
		unsigned long	reserved2							:1;			// [15]			- reserved for future use
		unsigned long	bootok_filt							:1;			// [16]			- Enable 10us filter on boot_x_uv fault (x=a,b,c)
		unsigned long										:15;		// [31:17]		- [undefined bits]

	} b;
	SPIFrame	frame;

	testmode39spi_u(void)					{ init(0); }
	testmode39spi_u(unsigned long c)		{ init(c); }
	testmode39spi_u *init(unsigned long c)	{ frame.fields.content = c,	frame.fields._address = SPI_FTM_FT_EN; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }
	testmode39spi_u *clr(void)				{ frame.fields.content = 0; return this; }
	testmode39spi_u *reset(void)			{ return clr(); }

} testmode39spi;
typedef testmode39spi		spi_ftm_ft_en;

//----------------------------------------------//
// spi_fg_nflt_ctrl
//----------------------------------------------//
 #define TMSPI_R40					0xD14 + REG_OFFSET
 #define SPI_FG_NFLT_CTRL			TMSPI_R40
//----------------------------------------------//
typedef union testmode40spi_u
{
	struct bitField_s 
	{
		unsigned long	fg_set								:1;			// [0]			- set FG/RD output to 1
		unsigned long	fg_clr								:1;			// [1]			- set FG/RD output to 0
		unsigned long	fg_tgl								:1;			// [2]			- toggle FG/RD output
		unsigned long	nflt_set							:1;			// [3]			- set nFLT output to 1
		unsigned long	nflt_clr							:1;			// [4]			- set nFLT output to 0
		unsigned long	nflt_tgl							:1;			// [5]			- toggle nFLT output
		unsigned long										:26;		// [31:6]		- [undefined bits]

	} b;
	SPIFrame	frame;

	testmode40spi_u(void)					{ init(0); }
	testmode40spi_u(unsigned long c)		{ init(c); }
	testmode40spi_u *init(unsigned long c)	{ frame.fields.content = c,	frame.fields._address = SPI_FG_NFLT_CTRL; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }
	testmode40spi_u *clr(void)				{ frame.fields.content = 0; return this; }
	testmode40spi_u *reset(void)			{ return clr(); }

} testmode40spi;
typedef testmode40spi		spi_fg_nflt_ctrl;

//----------------------------------------------//
// spi_code_patch_addr
//----------------------------------------------//
 #define TMSPI_R41					0xD18 + REG_OFFSET
 #define SPI_CODE_PATCH_ADDR		TMSPI_R41
//----------------------------------------------//
typedef union testmode41spi_u
{
	struct bitField_s 
	{
		unsigned long	addr								:32;		// [31:0]		- Address which should be patch

	} b;
	SPIFrame	frame;

	testmode41spi_u(void)					{ init(0); }
	testmode41spi_u(unsigned long c)		{ init(c); }
	testmode41spi_u *init(unsigned long c)	{ frame.fields.content = c,	frame.fields._address = SPI_CODE_PATCH_ADDR; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }
	testmode41spi_u *clr(void)				{ frame.fields.content = 0; return this; }
	testmode41spi_u *reset(void)			{ return clr(); }

} testmode41spi;
typedef testmode41spi		spi_code_patch_addr;

//----------------------------------------------//
// spi_code_patch_data
//----------------------------------------------//
 #define TMSPI_R42					0xD1C + REG_OFFSET
 #define SPI_CODE_PATCH_DATA		TMSPI_R42
//----------------------------------------------//
typedef union testmode42spi_u
{
	struct bitField_s 
	{
		unsigned long	addr								:32;		// [31:0]		- Data which should patch

	} b;
	SPIFrame	frame;

	testmode42spi_u(void)					{ init(0); }
	testmode42spi_u(unsigned long c)		{ init(c); }
	testmode42spi_u *init(unsigned long c)	{ frame.fields.content = c,	frame.fields._address = SPI_CODE_PATCH_DATA; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }
	testmode42spi_u *clr(void)				{ frame.fields.content = 0; return this; }
	testmode42spi_u *reset(void)			{ return clr(); }

} testmode42spi;
typedef testmode42spi		spi_code_patch_data;

//----------------------------------------------//
// spi_adc_cfg
//----------------------------------------------//
 #define TMSPI_R43					0xD20 + REG_OFFSET
 #define SPI_ADC_CFG				TMSPI_R43
//----------------------------------------------//
typedef union testmode43spi_u
{
	struct bitField_s 
	{
		unsigned long	smplt								:6;			// [5:0]		- Sample time
		unsigned long										:26;		// [31:6]		- [undefined bits]

	} b;
	SPIFrame	frame;

	testmode43spi_u(void)					{ init(0); }
	testmode43spi_u(unsigned long c)		{ init(c); }
	testmode43spi_u *init(unsigned long c)	{ frame.fields.content = c,	frame.fields._address = SPI_ADC_CFG; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }
	testmode43spi_u *clr(void)				{ frame.fields.content = 0; return this; }
	testmode43spi_u *reset(void)			{ return clr(); }

} testmode43spi;
typedef testmode43spi		spi_adc_cfg;

//----------------------------------------------//
// spi_adc_ctrl
//----------------------------------------------//
 #define TMSPI_R44					0xD24 + REG_OFFSET
 #define SPI_ADC_CTRL				TMSPI_R44
//----------------------------------------------//
typedef union testmode44spi_u
{
	struct bitField_s 
	{
		unsigned long	eoc									:1;			// [0]			- End Of Conversion
		unsigned long	eoa									:1;			// [1]			- End Of Acquisition
		unsigned long	soc									:1;			// [2]			- Start of conversion
		unsigned long										:29;		// [31:3]		- [undefined bits]

	} b;
	SPIFrame	frame;

	testmode44spi_u(void)					{ init(0); }
	testmode44spi_u(unsigned long c)		{ init(c); }
	testmode44spi_u *init(unsigned long c)	{ frame.fields.content = c,	frame.fields._address = SPI_ADC_CTRL; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }
	testmode44spi_u *clr(void)				{ frame.fields.content = 0; return this; }
	testmode44spi_u *reset(void)			{ return clr(); }

} testmode44spi;
typedef testmode44spi		spi_adc_ctrl;

//----------------------------------------------//
// spi_adc_result
//----------------------------------------------//
 #define TMSPI_R45					0xD28 + REG_OFFSET
 #define SPI_ADC_RESULT				TMSPI_R45
//----------------------------------------------//
typedef union testmode45spi_u
{
	struct bitField_s 
	{
		unsigned long	data								:12;		// [11:0]		- Reconstructed Data Output
		unsigned long										:20;		// [31:12]		- [undefined bits]

	} b;
	SPIFrame	frame;

	testmode45spi_u(void)					{ init(0); }
	testmode45spi_u(unsigned long c)		{ init(c); }
	testmode45spi_u *init(unsigned long c)	{ frame.fields.content = c,	frame.fields._address = SPI_ADC_RESULT; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }
	testmode45spi_u *clr(void)				{ frame.fields.content = 0; return this; }
	testmode45spi_u *reset(void)			{ return clr(); }

} testmode45spi;
typedef testmode45spi		spi_adc_result;

//----------------------------------------------//
// spi_per_enable
//----------------------------------------------//
 #define TMSPI_R46					0xD2C + REG_OFFSET
 #define SPI_PER_ENABLE				TMSPI_R46
//----------------------------------------------//
typedef union testmode46spi_u
{
	struct bitField_s 
	{
		unsigned long	pdsp_en								:1;			// [0]			- Enable for pdsp
		unsigned long	msq_en								:1;			// [1]			- Measurement Sequencer enable
		unsigned long	pwm_en								:1;			// [2]			- Enable for the whole PWM, positive edge of this signal resets design: 
																			//1 - enable, 
																			//0 - disable
		unsigned long	timer_en							:1;			// [3]			- Enable timer
		unsigned long	serial_en							:1;			// [4]			- Enable serial interface
		unsigned long	extpwm_en							:1;			// [5]			- Enable extpwm demod
		unsigned long	code_patch_en						:1;			// [6]			- Enable code_patch
		unsigned long	sys_timer_en						:1;			// [7]			- Enable system timer
		unsigned long	adc_en								:1;			// [8]			- Enable SARADC
		unsigned long	watchdog_en							:1;			// [9]			- Enable watchdog
		unsigned long	stimer0_en							:1;			// [10]			- Enable simple timer #0
		unsigned long	fg_out_en							:1;			// [11]			- Enable FG/RD output function
		unsigned long	nflt_out_en							:1;			// [12]			- Enable nFLT output function
		unsigned long	nc2_out_en							:1;			// [13]			- Enable NC2 output function
		unsigned long	nc1_out_en							:1;			// [14]			- Enable NC1 output function
		unsigned long	nc0_out_en							:1;			// [15]			- Enable NC0 output function
		unsigned long										:16;		// [31:16]		- [undefined bits]

	} b;
	SPIFrame	frame;

	testmode46spi_u(void)					{ init(0); }
	testmode46spi_u(unsigned long c)		{ init(c); }
	testmode46spi_u *init(unsigned long c)	{ frame.fields.content = c,	frame.fields._address = SPI_PER_ENABLE; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }
	testmode46spi_u *clr(void)				{ frame.fields.content = 0; return this; }
	testmode46spi_u *reset(void)			{ return clr(); }

} testmode46spi;
typedef testmode46spi		spi_per_enable;

//----------------------------------------------//
// spi_per_enable_set
//----------------------------------------------//
 #define TMSPI_R47					0xD30 + REG_OFFSET
 #define SPI_PER_ENABLE_SET			TMSPI_R47
//----------------------------------------------//
typedef union testmode47spi_u
{
	struct bitField_s 
	{
		unsigned long	pdsp_en								:1;			// [0]			- Enable for pdsp
		unsigned long	msq_en								:1;			// [1]			- Measurement Sequencer enable
		unsigned long	pwm_en								:1;			// [2]			- Enable for the whole PWM, positive edge of this signal resets design: 
																			//1 - enable, 
																			//0 - disable
		unsigned long	timer_en							:1;			// [3]			- Enable timer
		unsigned long	serial_en							:1;			// [4]			- Enable serial interface
		unsigned long	extpwm_en							:1;			// [5]			- Enable extpwm demod
		unsigned long	code_patch_en						:1;			// [6]			- Enable code_patch
		unsigned long	sys_timer_en						:1;			// [7]			- Enable system timer
		unsigned long	adc_en								:1;			// [8]			- Enable SARADC
		unsigned long	watchdog_en							:1;			// [9]			- Enable watchdog
		unsigned long	stimer0_en							:1;			// [10]			- Enable simple timer #0
		unsigned long	fg_out_en							:1;			// [11]			- Enable FG/RD output function
		unsigned long	nflt_out_en							:1;			// [12]			- Enable nFLT output function
		unsigned long	nc2_out_en							:1;			// [13]			- Enable NC2 output function
		unsigned long	nc1_out_en							:1;			// [14]			- Enable NC1 output function
		unsigned long	nc0_out_en							:1;			// [15]			- Enable NC0 output function
		unsigned long										:16;		// [31:16]		- [undefined bits]

	} b;
	SPIFrame	frame;

	testmode47spi_u(void)					{ init(0); }
	testmode47spi_u(unsigned long c)		{ init(c); }
	testmode47spi_u *init(unsigned long c)	{ frame.fields.content = c,	frame.fields._address = SPI_PER_ENABLE_SET; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }
	testmode47spi_u *clr(void)				{ frame.fields.content = 0; return this; }
	testmode47spi_u *reset(void)			{ return clr(); }

} testmode47spi;
typedef testmode47spi		spi_per_enable_set;

//----------------------------------------------//
// spi_per_enable_clr
//----------------------------------------------//
 #define TMSPI_R48					0xD34 + REG_OFFSET
 #define SPI_PER_ENABLE_CLR			TMSPI_R48
//----------------------------------------------//
typedef union testmode48spi_u
{
	struct bitField_s 
	{
		unsigned long	pdsp_en								:1;			// [0]			- Enable for pdsp
		unsigned long	msq_en								:1;			// [1]			- Measurement Sequencer enable
		unsigned long	pwm_en								:1;			// [2]			- Enable for the whole PWM, positive edge of this signal resets design: 
																					//1 - enable, 
																					//0 - disable
		unsigned long	timer_en							:1;			// [3]			- Enable timer
		unsigned long	serial_en							:1;			// [4]			- Enable serial interface
		unsigned long	extpwm_en							:1;			// [5]			- Enable extpwm demod
		unsigned long	code_patch_en						:1;			// [6]			- Enable code_patch
		unsigned long	sys_timer_en						:1;			// [7]			- Enable system timer
		unsigned long	adc_en								:1;			// [8]			- Enable SARADC
		unsigned long	watchdog_en							:1;			// [9]			- Enable watchdog
		unsigned long	stimer0_en							:1;			// [10]			- Enable simple timer #0
		unsigned long	fg_out_en							:1;			// [11]			- Enable FG/RD output function
		unsigned long	nflt_out_en							:1;			// [12]			- Enable nFLT output function
		unsigned long	nc2_out_en							:1;			// [13]			- Enable NC2 output function
		unsigned long	nc1_out_en							:1;			// [14]			- Enable NC1 output function
		unsigned long	nc0_out_en							:1;			// [15]			- Enable NC0 output function
		unsigned long										:16;		// [31:16]		- [undefined bits]

	} b;
	SPIFrame	frame;

	testmode48spi_u(void)					{ init(0); }
	testmode48spi_u(unsigned long c)		{ init(c); }
	testmode48spi_u *init(unsigned long c)	{ frame.fields.content = c,	frame.fields._address = SPI_PER_ENABLE_CLR; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }
	testmode48spi_u *clr(void)				{ frame.fields.content = 0; return this; }
	testmode48spi_u *reset(void)			{ return clr(); }

} testmode48spi;
typedef testmode48spi		spi_per_enable_clr;

//----------------------------------------------//
// spi_pin_ctrl
//----------------------------------------------//
 #define TMSPI_R49					0xD38 + REG_OFFSET
 #define SPI_PIN_CTRL				TMSPI_R49
//----------------------------------------------//
typedef union testmode49spi_u
{
	struct bitField_s 
	{
		unsigned long	pwm_pup_dis							:1;			// [0]			- PWM/SPD pin pull-up disable
		unsigned long	fg_pup_dis							:1;			// [1]			- FG/RD pin pull-up disable
		unsigned long	nflt_pup_dis						:1;			// [2]			- nFLT pin pull-up disable
		unsigned long	cs_pup_dis							:1;			// [3]			- CS pull-up disable
		unsigned long	mosi_pup_dis						:1;			// [4]			- MOSI pull-up disable
		unsigned long										:27;		// [31:5]		- [undefined bits]

	} b;
	SPIFrame	frame;

	testmode49spi_u(void)					{ init(0); }
	testmode49spi_u(unsigned long c)		{ init(c); }
	testmode49spi_u *init(unsigned long c)	{ frame.fields.content = c,	frame.fields._address = SPI_PIN_CTRL; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }
	testmode49spi_u *clr(void)				{ frame.fields.content = 0; return this; }
	testmode49spi_u *reset(void)			{ return clr(); }

} testmode49spi;
typedef testmode49spi		spi_pin_ctrl;

//----------------------------------------------//
// spi_system_ctrl
//----------------------------------------------//
 #define TMSPI_R50					0xD3C + REG_OFFSET
 #define SPI_SYSTEM_CTRL			TMSPI_R50
//----------------------------------------------//
typedef union testmode50spi_u
{
	struct bitField_s 
	{
		unsigned long	pdsp_restart						:1;			// [0]			-	Write 1 to Restart PDSP, 0 has no effect
		unsigned long	sleep								:1;			// [1]			-	Write 1 to sleep
		unsigned long	cpu_en								:1;			// [2]			-	Enable CPU
		unsigned long	cpu_rst								:1;			// [3]			-	write 1 to reqeusts a reset strobe for the CPU (CPU resets and starts runnig by the next clock cycle). 
																						//	write 0 - has no effect 
																						//	0 - CPU works read always as 0
		unsigned long										:28;		// [31:4]		-	[undefined bits]

	} b;
	SPIFrame	frame;

	testmode50spi_u(void)					{ init(0); }
	testmode50spi_u(unsigned long c)		{ init(c); }
	testmode50spi_u *init(unsigned long c)	{ frame.fields.content = c,	frame.fields._address = SPI_SYSTEM_CTRL; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }
	testmode50spi_u *clr(void)				{ frame.fields.content = 0; return this; }
	testmode50spi_u *reset(void)			{ return clr(); }

} testmode50spi;
typedef testmode50spi		spi_system_ctrl;

//----------------------------------------------//
// spi_watchdog_ctrl
//----------------------------------------------//
 #define TMSPI_R51					0xD40 + REG_OFFSET
 #define SPI_WATCHDOG_CTRL			TMSPI_R51
//----------------------------------------------//
typedef union testmode51spi_u
{
	struct bitField_s 
	{
		unsigned long	watchdog_load						:12;		// [11:0]		- Contains data which is load into the watchdog counter by acknowledge
		unsigned long	watchdog_ack						:1;			// [12]			- Write 1 to acknowledge watchdog, 0 - has no effect
		unsigned long										:19;		// [31:13]		- [undefined bits]

	} b;
	SPIFrame	frame;

	testmode51spi_u(void)					{ init(0); }
	testmode51spi_u(unsigned long c)		{ init(c); }
	testmode51spi_u *init(unsigned long c)	{ frame.fields.content = c,	frame.fields._address = SPI_WATCHDOG_CTRL; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }
	testmode51spi_u *clr(void)				{ frame.fields.content = 0; return this; }
	testmode51spi_u *reset(void)			{ return clr(); }

} testmode51spi;
typedef testmode51spi		spi_watchdog_ctrl;

//----------------------------------------------//
// spi_sys_status
//----------------------------------------------//
 #define TMSPI_R52					0xD44 + REG_OFFSET
 #define SPI_SYS_STATUS				TMSPI_R52
//----------------------------------------------//
typedef union testmode52spi_u
{
	struct bitField_s 
	{
		unsigned long	vana_ok								:1;			// [0]			- VREG3.3V OK
		unsigned long	vio_ok								:1;			// [1]			- VREG5V OK
		unsigned long	rco_rosc_open						:1;			// [2]			- Fault signal. External R is not present or high impedance at ROSC pin
		unsigned long	rco_rosc_short_vpos_gnd				:1;			// [3]			- Goes high if ROSC is shorted to ground or VPOS.
		unsigned long	serial_en							:1;			// [4]			- To digital test mux
		unsigned long	rco_rint_sel						:1;			// [5]			- To dig test mux. Indicates if internal R is selected based on clk_control & iosc_sel.
		unsigned long	sfsm_error							:3;			// [8:6]		- 0 - startup fsm either running, or finished successfully;
																						//1 - Indicates that startup dma was not able to copy trim data, reset should be requested;
																						//2 - CPU RAM BIST failed, see sfsm_trans_cnt and sfsm_march_num for more details;
																						//3 - PDSP RAM BIST failed, see sfsm_trans_cnt and sfsm_march_num for more details;
																						//4 - CPU ROM BIST failed;
																						//5 - PDSP ROM BIST failed
		unsigned long	sfsm_march_num						:3;			// [11:9]		- number of the March when error occurs, valid only if sfsm_error == 2 or 3
		unsigned long	sfsm_error_type						:1;			// [12]			- 0 - peripheral error, 
																						//1 - March error, 
																						//valid if sfsm_error != 0
		unsigned long										:3;			// [15:13]		- [undefined bits]
		unsigned long	sfsm_trans_cnt						:16;		// [31:16]		- address of the corresponding data to the error, valid if sfsm_error!=0

	} b;
	SPIFrame	frame;

	testmode52spi_u(void)					{ init(0); }
	testmode52spi_u(unsigned long c)		{ init(c); }
	testmode52spi_u *init(unsigned long c)	{ frame.fields.content = c,	frame.fields._address = SPI_SYS_STATUS; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }
	testmode52spi_u *clr(void)				{ frame.fields.content = 0; return this; }
	testmode52spi_u *reset(void)			{ return clr(); }

} testmode52spi;
typedef testmode52spi		spi_sys_status;

//----------------------------------------------//
// spi_ana_cfg
//----------------------------------------------//
 #define TMSPI_R53					0xD48 + REG_OFFSET
 #define SPI_ANA_CFG				TMSPI_R53
//----------------------------------------------//
typedef union testmode53spi_u
{
	struct bitField_s 
	{
		unsigned long	clk_sel								:3;			// [2:0]		- select clock enable for system counter:
																						//0 - increments every clock cycle,
																						//1 - increments every ~1.031us,
																						//2 - increments every ~10.311us,
																						//3 - increments every ~103.111us,
																						//4 - increments every ~1031.111us,
																						//5-7 - no clock
		unsigned long	vbb_uv_sel							:1;			// [3]			- VBB under voltage selection
																						//1'b0 = 4.3V
																						//1'b1 = 7.2V
		unsigned long	vbb_ov_sel							:2;			// [5:4]		- VBB over voltage level selection, 2 bits
																						//2'b00 = 19V
																						//2'b01 = 28V
																						//2'b10 = 32V
																						//2'b11 = 36V
		unsigned long	pwm_sel_filt						:1;			// [6]			- Choose PWM raw input or filtered input (165ns delayed)
		unsigned long	pwm_schmitt_level_low				:1;			// [7]			- enables low threshold on schmitt trigger in PWM pad
		unsigned long	ov_deb_en							:1;			// [8]			- Enable debouncer 10us for vbb_ov_ai
		unsigned long	uv_deb_en							:1;			// [9]			- Enable debouncer 10us for vbb_ok_ai
		unsigned long	temp_deb_en							:1;			// [10]			- Enable debouncer 2us for temp_ok_ai
		unsigned long	vio_deb_en							:1;			// [11]			- Enable debouncer 10us for vio_ok_ai
		unsigned long	reserved							:7;			// [18:12]		- [6:0] - implemented but not used bits
		unsigned long										:13;		// [31:19]		- [undefined bits]

	} b;
	SPIFrame	frame;

	testmode53spi_u(void)					{ init(0); }
	testmode53spi_u(unsigned long c)		{ init(c); }
	testmode53spi_u *init(unsigned long c)	{ frame.fields.content = c,	frame.fields._address = SPI_ANA_CFG; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }
	testmode53spi_u *clr(void)				{ frame.fields.content = 0; return this; }
	testmode53spi_u *reset(void)			{ return clr(); }

} testmode53spi;
typedef testmode53spi		spi_ana_cfg;

//----------------------------------------------//
// spi_sys_timer_cfg
//----------------------------------------------//
 #define TMSPI_R54					0xD4C + REG_OFFSET
 #define SPI_SYS_TIMER_CFG			TMSPI_R54
//----------------------------------------------//
typedef union testmode54spi_u
{
	struct bitField_s 
	{
		unsigned long	clk_sel								:3;			// [2:0]		- select clock enable for system counter:
																						//0 - increments every clock cycle,
																						//1 - increments every ~1.031us,
																						//2 - increments every ~10.311us,
																						//3 - increments every ~103.111us,
																						//4 - increments every ~1031.111us,
																						//5-7 - no clock
		unsigned long										:29;		// [31:3]		- [undefined bits]

	} b;
	SPIFrame	frame;

	testmode54spi_u(void)					{ init(0); }
	testmode54spi_u(unsigned long c)		{ init(c); }
	testmode54spi_u *init(unsigned long c)	{ frame.fields.content = c,	frame.fields._address = SPI_SYS_TIMER_CFG; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }
	testmode54spi_u *clr(void)				{ frame.fields.content = 0; return this; }
	testmode54spi_u *reset(void)			{ return clr(); }

} testmode54spi;
typedef testmode54spi		spi_sys_timer_cfg;

//----------------------------------------------//
// spi_sys_timer
//----------------------------------------------//
 #define TMSPI_R55					0xD50 + REG_OFFSET
 #define SPI_SYS_TIMER				TMSPI_R55
//----------------------------------------------//
typedef union testmode55spi_u
{
	struct bitField_s 
	{
		unsigned long	cnt									:16;			// [15:0]		- Write to initialize system timer, read to get sys timer value
		unsigned long	load								:16;			// [31:16]		- Data, which are wriiten into the system timer counter by every overflow:

	} b;
	SPIFrame	frame;

	testmode55spi_u(void)					{ init(0); }
	testmode55spi_u(unsigned long c)		{ init(c); }
	testmode55spi_u *init(unsigned long c)	{ frame.fields.content = c,	frame.fields._address = SPI_SYS_TIMER; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }
	testmode55spi_u *clr(void)				{ frame.fields.content = 0; return this; }
	testmode55spi_u *reset(void)			{ return clr(); }

} testmode55spi;
typedef testmode55spi		spi_sys_timer;

//----------------------------------------------//
// spi_ipd_ctrl0
//----------------------------------------------//
 #define TMSPI_R56					0xD54 + REG_OFFSET
 #define SPI_IPD_CTRL0				TMSPI_R56
//----------------------------------------------//
typedef union testmode56spi_u
{
	struct bitField_s 
	{
		unsigned long	ipd_dac_code						:6;			// [5:0]		- IPD DAC configuration
		unsigned long	ipd_hw_en							:1;			// [6]			- Enables IPD comparator
		unsigned long										:25;		// [31:7]		- [undefined bits]

	} b;
	SPIFrame	frame;

	testmode56spi_u(void)					{ init(0); }
	testmode56spi_u(unsigned long c)		{ init(c); }
	testmode56spi_u *init(unsigned long c)	{ frame.fields.content = c,	frame.fields._address = SPI_IPD_CTRL0; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }
	testmode56spi_u *clr(void)				{ frame.fields.content = 0; return this; }
	testmode56spi_u *reset(void)			{ return clr(); }

} testmode56spi;
typedef testmode56spi		spi_ipd_ctrl0;

//----------------------------------------------//
// spi_ipd_status0
//----------------------------------------------//
 #define TMSPI_R57					0xD58 + REG_OFFSET
 #define SPI_IPD_STATUS0			TMSPI_R57
//----------------------------------------------//
typedef union testmode57spi_u
{
	struct bitField_s 
	{
		unsigned long	ipd_comp							:1;			// [0]			- IPD DAC configuration
		unsigned long										:31;		// [31:1]		- [undefined bits]

	} b;
	SPIFrame	frame;

	testmode57spi_u(void)					{ init(0); }
	testmode57spi_u(unsigned long c)		{ init(c); }
	testmode57spi_u *init(unsigned long c)	{ frame.fields.content = c,	frame.fields._address = SPI_IPD_STATUS0; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }
	testmode57spi_u *clr(void)				{ frame.fields.content = 0; return this; }
	testmode57spi_u *reset(void)			{ return clr(); }

} testmode57spi;
typedef testmode57spi		spi_ipd_status0;

//----------------------------------------------//
// spi_bemf_ctrl
//----------------------------------------------//
 #define TMSPI_R58					0xD5C + REG_OFFSET
 #define SPI_BEMF_CTRL				TMSPI_R58
//----------------------------------------------//
typedef union testmode58spi_u
{
	struct bitField_s 
	{
		unsigned long	bemf_deb_en							:1;			// [0]			- Enable debouncer
		unsigned long	bemf_deb_time						:8;			// [8:1]		- Debouncer config with step - ~100us
		unsigned long	bemf_deb_clk_sel					:3;			// [11:9]		- Select clock for debouncer counter:
																						//0 - pll clock,
																						//1 - 1us clock,
																						//2 - 10us clock,
																						//3 -100us clock,
																						//4 - 1ms clock,
																						//5..8 - no clock
		unsigned long	bemf_cmp_en							:1;			// [12]			- Enables BEMF comparator
		unsigned long										:19;		// [31:13]		- [undefined bits]

	} b;
	SPIFrame	frame;

	testmode58spi_u(void)					{ init(0); }
	testmode58spi_u(unsigned long c)		{ init(c); }
	testmode58spi_u *init(unsigned long c)	{ frame.fields.content = c,	frame.fields._address = SPI_BEMF_CTRL; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }
	testmode58spi_u *clr(void)				{ frame.fields.content = 0; return this; }
	testmode58spi_u *reset(void)			{ return clr(); }

} testmode58spi;
typedef testmode58spi		spi_bemf_ctrl;

//----------------------------------------------//
// spi_bemf_mux
//----------------------------------------------//
 #define TMSPI_R59					0xD60 + REG_OFFSET
 #define SPI_BEMF_MUX				TMSPI_R59
//----------------------------------------------//
typedef union testmode59spi_u
{
	struct bitField_s 
	{
		unsigned long	bemf_mux_sel						:3;			// [2:0]		- Choose the phase for bemf comparator:
																						//001 - phase A,
																						//010 - phase B,
																						//100 - phase C
		unsigned long										:29;		// [31:3]		- [undefined bits]

	} b;
	SPIFrame	frame;

	testmode59spi_u(void)					{ init(0); }
	testmode59spi_u(unsigned long c)		{ init(c); }
	testmode59spi_u *init(unsigned long c)	{ frame.fields.content = c,	frame.fields._address = SPI_BEMF_MUX; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }
	testmode59spi_u *clr(void)				{ frame.fields.content = 0; return this; }
	testmode59spi_u *reset(void)			{ return clr(); }

} testmode59spi;
typedef testmode59spi		spi_bemf_mux;

//----------------------------------------------//
// spi_bemf_status0
//----------------------------------------------//
 #define TMSPI_R60					0xD64 + REG_OFFSET
 #define SPI_BEMF_STATUS0			TMSPI_R60
//----------------------------------------------//
typedef union testmode60spi_u
{
	struct bitField_s 
	{
		unsigned long	bemf_deb_comp						:1;			// [0]		- Bemf comparator after debouncer observe point
		unsigned long	bemf_comp							:1;			// [1]		- Bemf comparator observe point
		unsigned long										:30;		// [31:2]	- [undefined bits]

	} b;
	SPIFrame	frame;

	testmode60spi_u(void)					{ init(0); }
	testmode60spi_u(unsigned long c)		{ init(c); }
	testmode60spi_u *init(unsigned long c)	{ frame.fields.content = c,	frame.fields._address = SPI_BEMF_STATUS0; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }
	testmode60spi_u *clr(void)				{ frame.fields.content = 0; return this; }
	testmode60spi_u *reset(void)			{ return clr(); }

} testmode60spi;
typedef testmode60spi		spi_bemf_status0;

//----------------------------------------------//
// spi_vds_cfg
//----------------------------------------------//
 #define TMSPI_R61					0xD68 + REG_OFFSET
 #define SPI_VDS_CFG				TMSPI_R61
//----------------------------------------------//
typedef union testmode61spi_u
{
	struct bitField_s 
	{
		unsigned long	blank_time_sel						:2;			// [1:0]		- Configuration for the blank timer duration in VDS monitor:
																						//0: 1*710ns
																						//1: 2*710ns
																						//2: 3*710ns
																						//3: 4*710ns
		unsigned long										:2;			// [3:2]		- [undefined bits]
		unsigned long	deb_sel								:2;			// [5:4]		- Configuration for the VDS comparator debouncer:
																						//0: 10*35.5ns = 355ns
																						//1: 18*35.5ns = 639ns
																						//2: 25*35.5ns = 887ns
																						//3: 32*35.5ns = 1136ns
		unsigned long										:26;		// [31:6]		- [undefined bits]

	} b;
	SPIFrame	frame;

	testmode61spi_u(void)					{ init(0); }
	testmode61spi_u(unsigned long c)		{ init(c); }
	testmode61spi_u *init(unsigned long c)	{ frame.fields.content = c,	frame.fields._address = SPI_VDS_CFG; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }
	testmode61spi_u *clr(void)				{ frame.fields.content = 0; return this; }
	testmode61spi_u *reset(void)			{ return clr(); }

} testmode61spi;
typedef testmode61spi		spi_vds_cfg;

//----------------------------------------------//
// spi_sag_cfg
//----------------------------------------------//
 #define TMSPI_R62					0xD6C + REG_OFFSET
 #define SPI_SAG_CFG				TMSPI_R62
//----------------------------------------------//
typedef union testmode62spi_u
{
	struct bitField_s 
	{
		unsigned long	csa_gain							:1;			// [0]			- Current sense Amplifier Gain
																						//csa_gain = 1'b0 - Gain = 20
																						//csa_gain = 1'b1 - Gain = 10
																						//(bit at analog level is GAIN10)
		unsigned long										:31;		// [31:1]		- [undefined bits]

	} b;
	SPIFrame	frame;

	testmode62spi_u(void)					{ init(0); }
	testmode62spi_u(unsigned long c)		{ init(c); }
	testmode62spi_u *init(unsigned long c)	{ frame.fields.content = c,	frame.fields._address = SPI_SAG_CFG; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }
	testmode62spi_u *clr(void)				{ frame.fields.content = 0; return this; }
	testmode62spi_u *reset(void)			{ return clr(); }

} testmode62spi;
typedef testmode62spi		spi_sag_cfg;

//----------------------------------------------//
// spi_ee_timing
//----------------------------------------------//
 #define TMSPI_R63					0xD70 + REG_OFFSET
 #define SPI_EE_TIMING				TMSPI_R63
//----------------------------------------------//
typedef union testmode63spi_u
{
	struct bitField_s 
	{
		unsigned long	ee_cp_hv_high_dur					:2;			// [1:0]		- HV high time:
																						//0 - 21*100us,
																						//1 - 42*100us,
																						//2 - 84*100us,
																						//3 - 168*100us
		unsigned long	ee_activation_dur					:2;			// [3:2]		- Number of clock cycles required to activate the memory (mem_status:Standby->mem_status:Ready):
																						//0 - 8 clock cycle,
																						//1 - 63 clock cycles,
																						//2 - 128 clock cycle,
																						//3 - 255 clock cycle
		unsigned long	ee_disch_dur						:2;			// [5:4]		- Minimum time between two adjacent data modification operations (Program or Erase) :
																						//0 - 4 clock cycle,
																						//1 - 31 clock cycles,
																						//2 - 64 clock cycle,
																						//3 - 127 clock cycle
		unsigned long	ee_read_op_dur_code					:2;			// [7:6]		- Number of clock cycles required to make read access (stb_i->ack_o):
																						//0 - 1 clock cycle,
																						//1 - 7 clock cycles,
																						//2 - 16 clock cycle,
																						//3 - 31 clock cycle
		unsigned long	ee_deactivation_dur					:2;			// [9:8]		- Number of clock cycles required to send memory in standby mode (mem_status:Ready->mem_status:Standby):
																						//0 - 1 clock cycle,
																						//1 - 7 clock cycles,
																						//2 - 16 clock cycle,
																						//3 - 31 clock cycle
		unsigned long										:22;		// [31:10]		- [undefined bits]

	} b;
	SPIFrame	frame;

	testmode63spi_u(void)					{ init(0); }
	testmode63spi_u(unsigned long c)		{ init(c); }
	testmode63spi_u *init(unsigned long c)	{ frame.fields.content = c,	frame.fields._address = SPI_EE_TIMING; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }
	testmode63spi_u *clr(void)				{ frame.fields.content = 0; return this; }
	testmode63spi_u *reset(void)			{ return clr(); }

} testmode63spi;
typedef testmode63spi		spi_ee_timing;

//----------------------------------------------//
// spi_ee0_status
//----------------------------------------------//
 #define TMSPI_R64					0xD74 + REG_OFFSET
 #define SPI_EE0_STATUS				TMSPI_R64
//----------------------------------------------//
typedef union testmode64spi_u
{
	struct bitField_s 
	{
		unsigned long										:6;			// [5:0]		- [undefined bits]
		unsigned long	ee0_cp_err							:1;			// [6]			- Write 1 to clear, TRIM EEPROM: Charge pump voltage ramp error(failure sequence of voltage comparators toggling)
		unsigned long	ee0_secded_err						:2;			// [8:7]		- Write 1 to clear, TRIM EEPROM: secded check error flags: eeprom_secded_err_o[0] - SEC, eeprom_secded_err_o[1] - DED
		unsigned long	ee0_err_mem_nrdy					:1;			// [9]			- Write 1 to clear, TRIM EEPROM: Error flag, while accessing to a busy memory
		unsigned long	ee0_status							:2;			// [11:10]		- TRIM EEPROM: Memory status output 
																						//2'b00 - Ready, 
																						//2'b01 - Busy, 
																						//2'b10 - Standby
		unsigned long										:20;		// [31:12]		- [undefined bits]

	} b;
	SPIFrame	frame;

	testmode64spi_u(void)					{ init(0); }
	testmode64spi_u(unsigned long c)		{ init(c); }
	testmode64spi_u *init(unsigned long c)	{ frame.fields.content = c,	frame.fields._address = SPI_EE0_STATUS; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }
	testmode64spi_u *clr(void)				{ frame.fields.content = 0; return this; }
	testmode64spi_u *reset(void)			{ return clr(); }

} testmode64spi;
typedef testmode64spi		spi_ee0_status;

//----------------------------------------------//
// spi_ee0_ctrl
//----------------------------------------------//
 #define TMSPI_R65					0xD78 + REG_OFFSET
 #define SPI_EE0_CTRL				TMSPI_R65
//----------------------------------------------//
typedef union testmode65spi_u
{
	struct bitField_s 
	{
		unsigned long										:3;			// [2:0]		- [undefined bits]
		unsigned long	ee0_wr_mode_sel						:2;			// [4:3]		- TRIM EEPROM: Write access type select
		unsigned long	ee0_stndby_en						:1;			// [5]			- TRIM EEPROM: EEPROM Enable/stndby pin
		unsigned long										:26;		// [31:6]		- [undefined bits]

	} b;
	SPIFrame	frame;

	testmode65spi_u(void)					{ init(0); }
	testmode65spi_u(unsigned long c)		{ init(c); }
	testmode65spi_u *init(unsigned long c)	{ frame.fields.content = c,	frame.fields._address = SPI_EE0_CTRL; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }
	testmode65spi_u *clr(void)				{ frame.fields.content = 0; return this; }
	testmode65spi_u *reset(void)			{ return clr(); }

} testmode65spi;
typedef testmode65spi		spi_ee0_ctrl;

//----------------------------------------------//
// spi_ana_test0
//----------------------------------------------//
 #define TMSPI_R66					0xD7C + REG_OFFSET
 #define SPI_ANA_TEST0				TMSPI_R66
//----------------------------------------------//
typedef union testmode66spi_u
{
	struct bitField_s 
	{
		unsigned long	amux_en								:4;			// [3:0]		- Enable analog mux, may need to verify below -TB
																		//				- 1 enables AMUX0	001
																		//				- 2 enables AMUX1	010
																		//				- 4 enables AMUX2	100
		unsigned long										:3;			// [6:4]		- [undefined bits]
		unsigned long	ipd_tmux							:3;			// [9:7]		- ipdTop analog test mux selection
		unsigned long	ldo_low								:1;			// [10]			- test register bit for LDO3.3V low voltage test mode. It lowers VPOSUV threshold
		unsigned long	vbok_marg							:1;			// [11]			- test register bit for VBGOK threshold margining test
		unsigned long	vreg3p3pll_shove					:1;			// [12]			- test register bit for VREG PLL shove test
		unsigned long	vreg1p8d_zo							:1;			// [13]			- test register bit for VREGD zero out, active high make VREGD HighZ
		unsigned long	vreg3p3a_shove						:1;			// [14]			- test register bit for VREG3.3V shove test
		unsigned long	hyst_dis							:1;			// [15]			- test register bit to enable/disable hysteresis
		unsigned long										:7;			// [22:16]		- [undefined bits]
		unsigned long	vreg1p8d_shove						:1;			// [23]			- VREGD shove test
		unsigned long	vreg3p3pll_idreg					:1;			// [24]			- add extra load to VREGPLL
		unsigned long	vreg3p3a_idreg						:1;			// [25]			- add extra load to VREG3.3V
		unsigned long	vreg1p8d_idreg						:1;			// [26]			- add extra load to VREGD
		unsigned long	hyst_sel							:1;			// [27]			- test register bit to select hysteresis
		unsigned long										:1;			// [28]			- [undefined bits]
		unsigned long	rco_osatb							:1;			// [29]			- Test mode for measuring the integrating amplifier offset.
		unsigned long	asel_iosc							:1;			// [30]			- Test mode for measuring the reference oscillator current through ABUS
		unsigned long	rco_wd_osc							:1;			// [31]			- Test mode. This is to check the fucntionality of the WD fault block with in the oscillator. 
																						//This is to simulate a fault condition. With tm_wd_osc, clock fault goes high and shuts of the oscillator.
	} b;
	SPIFrame	frame;

	testmode66spi_u(void)					{ init(0); }
	testmode66spi_u(unsigned long c)		{ init(c); }
	testmode66spi_u *init(unsigned long c)	{ frame.fields.content = c,	frame.fields._address = SPI_ANA_TEST0; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }
	testmode66spi_u *clr(void)				{ frame.fields.content = 0; return this; }
	testmode66spi_u *reset(void)			{ return clr(); }

} testmode66spi;
typedef testmode66spi		spi_ana_test0;

//----------------------------------------------//
// spi_ana_test1
//----------------------------------------------//
 #define TMSPI_R67					0xD80 + REG_OFFSET
 #define SPI_ANA_TEST1				TMSPI_R67
//----------------------------------------------//
typedef union testmode67spi_u
{
	struct bitField_s 
	{
		unsigned long	rco_pll_ext_ref_clk_sel				:1;			// [0]			- For selecting external clock source
		unsigned long	clk_sel								:1;			// [1]			- Test mode selection. 
																						//0 = osc_ref_clk; 
																						//1 = pll_clk/10
		unsigned long	asel_iptat							:1;			// [2]			- analog mux selection for IPTAT
		unsigned long	asel_v3p3							:3;			// [5:3]		- analog mux selection for VREG3.3V
		unsigned long										:1;			// [6]			- [undefined bits]
		unsigned long	saradc_tmop_en						:2;			// [8:7]		- signal enabling muxing out ATB positive from ADC on one of 4 analog muxed. Just connected to the register
		unsigned long	saradc_tmon_en						:2;			// [10:9]		- signal enabling muxing out ATB negative from ADC on one of 4 analog muxed. Just connected to the register
		unsigned long	saradc_cdac_sample					:1;			// [11]			- Test mode select for cdac_sample
		unsigned long	saradc_mode							:4;			// [15:12]		- Test mode selector
		unsigned long	saradc_enable						:1;			// [16]			- Test mode enable
		unsigned long	saradc_code							:12;		// [28:17]		- Test mode select for DAC code
		unsigned long	saradc_cmp_clk						:1;			// [29]			- Comparator clock test mode control
		unsigned long	saradc_dout							:1;			// [30]			- Input of the saradc
		unsigned long	sleep_clk_gen						:1;			// [31]			- Set 1'b1 during scan or iddq test, can be written only in test mode

	} b;
	SPIFrame	frame;

	testmode67spi_u(void)					{ init(0); }
	testmode67spi_u(unsigned long c)		{ init(c); }
	testmode67spi_u *init(unsigned long c)	{ frame.fields.content = c,	frame.fields._address = SPI_ANA_TEST1; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }
	testmode67spi_u *clr(void)				{ frame.fields.content = 0; return this; }
	testmode67spi_u *reset(void)			{ return clr(); }

} testmode67spi;
typedef testmode67spi		spi_ana_test1;

//----------------------------------------------//
// spi_ana_test2
//----------------------------------------------//
 #define TMSPI_R68					0xD84 + REG_OFFSET
 #define SPI_ANA_TEST2				TMSPI_R68
//----------------------------------------------//
typedef union testmode68spi_u
{
	struct bitField_s 
	{
		unsigned long	asel_iref							:1;			// [0]			- Analog mux selection for IREF testing
		unsigned long	asel_tsd							:3;			// [3:1]		- Analog mux selection for TSD testing
		unsigned long										:1;			// [4]			- [undefined bits]
		unsigned long	reserved							:2;			// [6:5]		- reserved
		unsigned long	asel_pll_ivco						:1;			// [7]			- Analog mux selection for icntrl PLL
		unsigned long	asel_ipd							:3;			// [10:8]		- Analog mux selection for IPD
		unsigned long	asel_ibias							:3;			// [13:11]		- Analog mux selection for SUPPORT
		unsigned long	asel_vbg							:3;			// [16:14]		- Analog mux selection for VBG
																		//				- 1 muxxes out bandgap to AMUX0	001
																		//				- 2 muxxes out bandgap to AMUX1	010
																		//				- 4 muxxes out bandgap to AMUX2	100
		unsigned long	asel_vpospll						:3;			// [19:17]		- Analog mux selection for VPOSPLL
		unsigned long	asel_clk							:3;			// [22:20]		- Analog mux selection for CLK
		unsigned long	asel_spare0							:3;			// [25:23]		- ATB mux spares
		unsigned long	asel_spare1							:3;			// [28:26]		- ATB mux spares
		unsigned long	asel_spare2							:3;			// [31:29]		- ATB mux spares

	} b;
	SPIFrame	frame;

	testmode68spi_u(void)					{ init(0); }
	testmode68spi_u(unsigned long c)		{ init(c); }
	testmode68spi_u *init(unsigned long c)	{ frame.fields.content = c,	frame.fields._address = SPI_ANA_TEST2; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }
	testmode68spi_u *clr(void)				{ frame.fields.content = 0; return this; }
	testmode68spi_u *reset(void)			{ return clr(); }

} testmode68spi;
typedef testmode68spi		spi_ana_test2;

//----------------------------------------------//
// spi_ana_test3
//----------------------------------------------//
 #define TMSPI_R69					0xD88 + REG_OFFSET
 #define SPI_ANA_TEST3				TMSPI_R69
//----------------------------------------------//
typedef union testmode69spi_u
{
	struct bitField_s 
	{
		unsigned long										:5;			// [4:0]		- [undefined bits]
		unsigned long	tm_ocp_div3							:1;			// [5]			- Test mode to reduce OCP limit threshold from 6A to 2A. Keeps all half bridges enabled when set to 1
		unsigned long	mosi_tm_en							:1;			// [6]			- Enables the test mode input on the MOSI pin. Once this test mode is enable the MOSI pin can be pulled to a voltage 
																						//just above the datasheet max voltage such that the POR to the logic blocked. This allows for monitoring supplies and PORs 
																						//without the logic getting reset
		unsigned long	pwm_ls_0							:1;			// [7]			- Allows drive the PWM LS Phase 0 independently from this bit, bypassing the PWM logic; Read always as 0
		unsigned long	pwm_ls_1							:1;			// [8]			- Allows drive the PWM LS Phase 1 independently from this bit, bypassing the PWM logic; Read always as 0
		unsigned long	pwm_ls_2							:1;			// [9]			- Allows drive the PWM LS Phase 2 independently from this bit, bypassing the PWM logic; Read always as 0
		unsigned long	pwm_hs_0							:1;			// [10]			- Allows drive the PWM HS Phase 0 independently from this bit, bypassing the PWM logic; Read always as 0
		unsigned long	pwm_hs_1							:1;			// [11]			- Allows drive the PWM HS Phase 1 independently from this bit, bypassing the PWM logic; Read always as 0
		unsigned long	pwm_hs_2							:1;			// [12]			- Allows drive the PWM HS Phase 2 independently from this bit, bypassing the PWM logic; Read always as 0
		unsigned long	pwm_tm_en							:1;			// [13]			- Enter PWM test mode
		unsigned long										:18;		// [31:14]		- [undefined bits]

	} b;
	SPIFrame	frame;

	testmode69spi_u(void)					{ init(0); }
	testmode69spi_u(unsigned long c)		{ init(c); }
	testmode69spi_u *init(unsigned long c)	{ frame.fields.content = c,	frame.fields._address = SPI_ANA_TEST3; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }
	testmode69spi_u *clr(void)				{ frame.fields.content = 0; return this; }
	testmode69spi_u *reset(void)			{ return clr(); }

} testmode69spi;
typedef testmode69spi		spi_ana_test3;

//----------------------------------------------//
// spi_dft_dmux_in
//----------------------------------------------//
 #define TMSPI_R70					0xD8C + REG_OFFSET
 #define SPI_DFT_DMUX_IN			TMSPI_R70
//----------------------------------------------//
typedef union testmode70spi_u
{
	struct bitField_s 
	{
		unsigned long	dmux0								:1;			// [0]			- Digital input for DMUX3, DMUX2, DMUX1 and DMUX0
		unsigned long	dmux1								:1;			// [1]			- Digital input for DMUX3, DMUX2, DMUX1 and DMUX0
		unsigned long	dmux2								:1;			// [2]			- Digital input for DMUX3, DMUX2, DMUX1 and DMUX0
		unsigned long	dmux3								:1;			// [3]			- Digital input for DMUX3, DMUX2, DMUX1 and DMUX0
		unsigned long										:28;		// [31:4]		- [undefined bits]

	} b;
	SPIFrame	frame;

	testmode70spi_u(void)					{ init(0); }
	testmode70spi_u(unsigned long c)		{ init(c); }
	testmode70spi_u *init(unsigned long c)	{ frame.fields.content = c,	frame.fields._address = SPI_DFT_DMUX_IN; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }
	testmode70spi_u *clr(void)				{ frame.fields.content = 0; return this; }
	testmode70spi_u *reset(void)			{ return clr(); }

} testmode70spi;
typedef testmode70spi		spi_dft_dmux_in;

//----------------------------------------------//
// spi_dft_ctrl0
//----------------------------------------------//
 #define TMSPI_R71					0xD90 + REG_OFFSET
 #define SPI_DFT_CTRL0				TMSPI_R71
//----------------------------------------------//
typedef union testmode71spi_u
{
	struct bitField_s 
	{
		unsigned long	cpu_dbg_req							:1;			// [0]			- Write 1 to enter CPU Debug Mode
		unsigned long										:3;			// [3:1]		- [undefined bits]
		unsigned long	tso_dmux3_sel						:1;			// [4]			- nFLT pin test output selection:
																						//0 - TSO
																						//1 - DMUX3
		unsigned long	tc_en_req							:1;			// [5]			- Generate structure test entering request
		unsigned long	senx_dft_en							:1;			// [6]			- Current shunt sense amplifier negative/positive connection node
		unsigned long	fg_dft_en							:1;			// [7]			- Connects digital test fast push-pull output driver to the pin (open-drain driver gets disabled), set to 1 once DFT IP 
																						//activated and in Structural Test Mode, or if DMUX2 shall be used
		unsigned long	pwm_dft_en							:1;			// [8]			- Connects digital test fast push-pull output driver to the pin, set to 1 once DFT IP activated and in Structural Test Mode, or if DMUX1 shall be used
		unsigned long	nflt_dft_en							:1;			// [9]			- Connects digital test fast push-pull output driver to the pin, set to 1 once DFT IP activated, or if DMUX3 shall be used, AMUX3 shall be disconnected (amux3_en=0)
		unsigned long	nc2_dft_en							:1;			// [10]			- Connects digital test fast push-pull output driver to the pin, set to 1 once DFT IP activated, or if DMUX2 shall be used, AMUX2 shall be disconnected (amux2_en=0)
		unsigned long	nc1_dft_en							:1;			// [11]			- Connects digital test fast push-pull output driver to the pin, set to 1 once DFT IP activated, or if DMUX1 shall be used, AMUX1 shall be disconnected (amux1_en=0)
		unsigned long	nc0_dft_en							:1;			// [12]			- Connects digital test fast push-pull output driver to the pin, set to 1 once DFT IP activated, or if DMUX0 shall be used, AMUX0 shall be disconnected (amux0_en=0)
		unsigned long	cs_dft_en							:1;			// [13]			- CS pin enable during DFT Mode
		unsigned long	rosc_dft_en							:1;			// [14]			- ROSC pin enable during DFT Mode
		unsigned long	mosi_dft_en							:1;			// [15]			- MOSI pin enable during DFT Mode
		unsigned long										:16;		// [31:16]		- [undefined bits]

	} b;
	SPIFrame	frame;

	testmode71spi_u(void)					{ init(0); }
	testmode71spi_u(unsigned long c)		{ init(c); }
	testmode71spi_u *init(unsigned long c)	{ frame.fields.content = c,	frame.fields._address = SPI_DFT_CTRL0; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }
	testmode71spi_u *clr(void)				{ frame.fields.content = 0; return this; }
	testmode71spi_u *reset(void)			{ return clr(); }

} testmode71spi;
typedef testmode71spi		spi_dft_ctrl0;

//----------------------------------------------//
// spi_dft_dmux
//----------------------------------------------//
 #define TMSPI_R72					0xD94 + REG_OFFSET
 #define SPI_DFT_DMUX				TMSPI_R72
//----------------------------------------------//
typedef union testmode72spi_u
{
	struct bitField_s 
	{
		unsigned long	dmux0_sel									:7;			// [6:0]		- Digital observation mux3 select:
																								//0 - zero,
																								//1 - application clock,
																								//2 - application clock divided by 16,
																								//3 - watchdog reset request,
																								//4 - ADC EOC,
																								//5 - ADC EOA,
																								//6 - ADC SOC,
																								//7 - PWM interrupt,
																								//8 - timer up,
																								//9 - timer down,
																								//10 - timer event,
																								//11 - timer start trigger,
																								//12 - timer finish_trigger,
																								//13 - timer capture_trigger,
																								//14 - dft_dmux_in[ 0 ],
																								//15 - dft_dmux_in[ 1 ],
																								//16 - dft_dmux_in[ 2 ],
																								//17 - dft_dmux_in[ 3 ],
																								//18 - pwm_hs[ 0 ],
																								//19 - pwm_hs[ 1 ],
																								//20 - pwm_hs[ 2 ],
																								//21 - pwm_ls[ 0 ],
																								//22 - pwm_ls[ 1 ],
																								//23 - pwm_ls[ 2 ],
																								//24 - sync vds_ocp_hs_i[ 0 ],
																								//25 - sync vds_ocp_hs_i[ 1 ],
																								//26 - sync vds_ocp_hs_i[ 2 ],
																								//27 - sync vds_ocp_ls_i[ 0 ],
																								//28 - sync vds_ocp_ls_i[ 1 ],
																								//29 - sync vds_ocp_ls_i[ 2 ],
																								//30 - bemf comparator after debounce,
																								//31:63 - reserved,
																								//64 - digital input: atm_pll_clk_ai,
																								//65 - digital input: pll_clk_ai,
																								//66 - digital input: rco_clk_ai,
																								//67 - digital input: saradc_comp_ai,
																								//68 - digital input: rco_rosc_open_ai,
																								//69 - digital input: rco_rosc_short_vpos_gnd_ai,
																								//70 - digital input: rco_startup_ai,
																								//71 - digital input: clk_fault_ai,
																								//72 - digital input: atm_rco_rint_mode_out_ai,
																								//73 - digital input: pwm_in_ai,
																								//74 - digital input: mosi_tm_uvlo_ai,
																								//75 - digital input: temp_ok_ai,
																								//76 - digital input: vana_ok_ai,
																								//77 - digital input: vbb_ok_ai,
																								//78 - digital input: vbb_ov_ai,
																								//80 - digital input: AA_REV = ipd_cmp_ai,		AB_REV = fg_in_ai
																								//81 - digital input: bemf_cmp_ai,
																								//82 - digital input: AA_REV = vbg_ok_ai,		AB_REV = cs_in_ai
																								//83 - digital input: AA_REV = v3p3pllok_ai,	AB_REV = mosi_in_ai
																								//84 - digital input: v1p8dok_ai,
																								//85 - digital input: vboot_c_ok_ai,
																								//86 - digital input: vboot_b_ok_ai,
																								//87 - digital input: vboot_a_ok_ai,
																								//88 - digital input: vds_ocp_ls_ai[ 0 ],
																								//89 - digital input: vds_ocp_ls_ai[ 1 ],
																								//90 - digital input: vds_ocp_ls_ai[ 2 ],
																								//91 - digital input: vds_ocp_hs_ai[ 0 ],
																								//92 - digital input: vds_ocp_hs_ai[ 1 ],
																								//93 - digital input: vds_ocp_hs_ai[ 2 ],
																								//94:126 - reserved,
//127 - reserved, one
		unsigned long	dmux0_toggle_sel							:1;			// [7]			- Digital observation mux0 toggle mode:
																								//0 - bypass,
																								//1 - toggle by edge
		unsigned long	dmux1_sel									:7;			// [14:8]		- Digital observation mux1 select:
																								//0 - zero,
																								//1 - application clock,
																								//2 - application clock divided by 16,
																								//3 - watchdog reset request,
																								//4 - ADC EOC,
																								//5 - ADC EOA,
																								//6 - ADC SOC,
																								//7 - PWM interrupt,
																								//8 - timer up,
																								//9 - timer down,
																								//10 - timer event,
																								//11 - timer start trigger,
																								//12 - timer finish_trigger,
																								//13 - timer capture_trigger,
																								//14 - dft_dmux_in[ 0 ],
																								//15 - dft_dmux_in[ 1 ],
																								//16 - dft_dmux_in[ 2 ],
																								//17 - dft_dmux_in[ 3 ],
																								//18 - pwm_hs[ 0 ],
																								//19 - pwm_hs[ 1 ],
																								//20 - pwm_hs[ 2 ],
																								//21 - pwm_ls[ 0 ],
																								//22 - pwm_ls[ 1 ],
																								//23 - pwm_ls[ 2 ],
																								//24 - sync vds_ocp_hs_i[ 0 ],
																								//25 - sync vds_ocp_hs_i[ 1 ],
																								//26 - sync vds_ocp_hs_i[ 2 ],
																								//27 - sync vds_ocp_ls_i[ 0 ],
																								//28 - sync vds_ocp_ls_i[ 1 ],
																								//29 - sync vds_ocp_ls_i[ 2 ],
																								//30 - bemf comparator after debounce,
																								//31:63 - reserved,
																								//64 - digital input: atm_pll_clk_ai,
																								//65 - digital input: pll_clk_ai,
																								//66 - digital input: rco_clk_ai,
																								//67 - digital input: saradc_comp_ai,
																								//68 - digital input: rco_rosc_open_ai,
																								//69 - digital input: rco_rosc_short_vpos_gnd_ai,
																								//70 - digital input: rco_startup_ai,
																								//71 - digital input: clk_fault_ai,
																								//72 - digital input: atm_rco_rint_mode_out_ai,
																								//73 - digital input: pwm_in_ai,
																								//74 - digital input: mosi_tm_uvlo_ai,
																								//75 - digital input: temp_ok_ai,
																								//76 - digital input: vana_ok_ai,
																								//77 - digital input: vbb_ok_ai,
																								//78 - digital input: vbb_ov_ai,
																								//79 - digital input: vio_ok_ai,
																								//80 - digital input: ipd_cmp_ai,
																								//81 - digital input: bemf_cmp_ai,
																								//82 - digital input: vbg_ok_ai,
																								//83 - digital input: v3p3pllok_ai,
																								//84 - digital input: v1p8dok_ai,
																								//85 - digital input: vboot_c_ok_ai,
																								//86 - digital input: vboot_b_ok_ai,
																								//87 - digital input: vboot_a_ok_ai,
																								//88 - digital input: vds_ocp_ls_ai[ 0 ],
																								//89 - digital input: vds_ocp_ls_ai[ 1 ],
																								//90 - digital input: vds_ocp_ls_ai[ 2 ],
																								//91 - digital input: vds_ocp_hs_ai[ 0 ],
																								//92 - digital input: vds_ocp_hs_ai[ 1 ],
																								//93 - digital input: vds_ocp_hs_ai[ 2 ],
																								//94:126 - reserved,
																								//127 - reserved, one
		unsigned long	dmux1_toggle_sel							:1;			// [15]			- Digital observation mux1 toggle mode:
																								//0 - bypass,
																								//1 - toggle by edge
		unsigned long	dmux2_sel									:7;			// [22:16]		- Digital observation mux2 select:
																								//0 - zero,
																								//1 - application clock,
																								//2 - application clock divided by 16,
																								//3 - watchdog reset request,
																								//4 - ADC EOC,
																								//5 - ADC EOA,
																								//6 - ADC SOC,
																								//7 - PWM interrupt,
																								//8 - timer up,
																								//9 - timer down,
																								//10 - timer event,
																								//11 - timer start trigger,
																								//12 - timer finish_trigger,
																								//13 - timer capture_trigger,
																								//14 - dft_dmux_in[ 0 ],
																								//15 - dft_dmux_in[ 1 ],
																								//16 - dft_dmux_in[ 2 ],
																								//17 - dft_dmux_in[ 3 ],
																								//18 - pwm_hs[ 0 ],
																								//19 - pwm_hs[ 1 ],
																								//20 - pwm_hs[ 2 ],
																								//21 - pwm_ls[ 0 ],
																								//22 - pwm_ls[ 1 ],
																								//23 - pwm_ls[ 2 ],
																								//24 - sync vds_ocp_hs_i[ 0 ],
																								//25 - sync vds_ocp_hs_i[ 1 ],
																								//26 - sync vds_ocp_hs_i[ 2 ],
																								//27 - sync vds_ocp_ls_i[ 0 ],
																								//28 - sync vds_ocp_ls_i[ 1 ],
																								//29 - sync vds_ocp_ls_i[ 2 ],
																								//30 - bemf comparator after debounce,
																								//31:63 - reserved,
																								//64 - digital input: atm_pll_clk_ai,
																								//65 - digital input: pll_clk_ai,
																								//66 - digital input: rco_clk_ai,
																								//67 - digital input: saradc_comp_ai,
																								//68 - digital input: rco_rosc_open_ai,
																								//69 - digital input: rco_rosc_short_vpos_gnd_ai,
																								//70 - digital input: rco_startup_ai,
																								//71 - digital input: clk_fault_ai,
																								//72 - digital input: atm_rco_rint_mode_out_ai,
																								//73 - digital input: pwm_in_ai,
																								//74 - digital input: mosi_tm_uvlo_ai,
																								//75 - digital input: temp_ok_ai,
																								//76 - digital input: vana_ok_ai,
																								//77 - digital input: vbb_ok_ai,
																								//78 - digital input: vbb_ov_ai,
																								//79 - digital input: vio_ok_ai,
																								//80 - digital input: ipd_cmp_ai,
																								//81 - digital input: bemf_cmp_ai,
																								//82 - digital input: vbg_ok_ai,
																								//83 - digital input: v3p3pllok_ai,
																								//84 - digital input: v1p8dok_ai,
																								//85 - digital input: vboot_c_ok_ai,
																								//86 - digital input: vboot_b_ok_ai,
																								//87 - digital input: vboot_a_ok_ai,
																								//88 - digital input: vds_ocp_ls_ai[ 0 ],
																								//89 - digital input: vds_ocp_ls_ai[ 1 ],
																								//90 - digital input: vds_ocp_ls_ai[ 2 ],
																								//91 - digital input: vds_ocp_hs_ai[ 0 ],
																								//92 - digital input: vds_ocp_hs_ai[ 1 ],
																								//93 - digital input: vds_ocp_hs_ai[ 2 ],
																								//94:126 - reserved,
																								//127 - reserved, one
		unsigned long	dmux2_toggle_sel							:1;			// [23]			- Digital observation mux2 toggle mode:
																								//0 - bypass,
																								//1 - toggle by edge
		unsigned long	dmux3_sel									:7;			// [30:24]		- Digital observation mux3 select:
																								//0 - zero,
																								//1:3 - reserved,
																								//4 - watchdog reset request,
																								//5 - ADC EOC,
																								//6 - ADC EOA,
																								//7 - ADC SOC,
																								//8 - PWM interrupt,
																								//9 - timer up,
																								//10 - timer down,
																								//11 - timer event,
																								//12 - timer start trigger,
																								//13 - timer finish_trigger,
																								//14 - timer capture_trigger,
																								//15 - dft_dmux_in[ 0 ],
																								//16 - dft_dmux_in[ 1 ],
																								//17 - dft_dmux_in[ 2 ],
																								//18 - dft_dmux_in[ 3 ],
																								//19 - pwm_hs[ 0 ],
																								//20 - pwm_hs[ 1 ],
																								//21 - pwm_hs[ 2 ],
																								//22 - pwm_ls[ 0 ],
																								//23 - pwm_ls[ 1 ],
																								//24 - pwm_ls[ 2 ],
																								//25 - sync vds_ocp_hs_i[ 0 ],
																								//26 - sync vds_ocp_hs_i[ 1 ],
																								//27 - sync vds_ocp_hs_i[ 2 ],
																								//28 - sync vds_ocp_ls_i[ 0 ],
																								//29 - sync vds_ocp_ls_i[ 1 ],
																								//30 - sync vds_ocp_ls_i[ 2 ],
																								//31 - bemf comparator after debounce,
																								//32:66 - reserved,
																								//67 - digital input: saradc_comp_ai,
																								//68 - digital input: rco_rosc_open_ai,
																								//69 - digital input: rco_rosc_short_vpos_gnd_ai,
																								//70 - digital input: rco_startup_ai,
																								//71 - digital input: clk_fault_ai,
																								//72 - digital input: atm_rco_rint_mode_out_ai,
																								//73 - digital input: pwm_in_ai,
																								//74 - digital input: mosi_tm_uvlo_ai,
																								//75 - digital input: temp_ok_ai, /////TSD
																								//76 - digital input: vana_ok_ai, //3.3V UVLO
																								//77 - digital input: vbb_ok_ai,
																								//78 - digital input: vbb_ov_ai,
																								//79 - digital input: vio_ok_ai,
																								//80 - digital input: ipd_cmp_ai,
																								//81 - digital input: bemf_cmp_ai,
																								//82 - digital input: vbg_ok_ai,
																								//83 - digital input: v3p3pllok_ai,
																								//84 - digital input: v1p8dok_ai,
																								//85 - digital input: vboot_c_ok_ai,
																								//86 - digital input: vboot_b_ok_ai,
																								//87 - digital input: vboot_a_ok_ai,
																								//88 - digital input: vds_ocp_ls_ai[ 0 ],
																								//89 - digital input: vds_ocp_ls_ai[ 1 ],
																								//90 - digital input: vds_ocp_ls_ai[ 2 ],
																								//91 - digital input: vds_ocp_hs_ai[ 0 ],
																								//92 - digital input: vds_ocp_hs_ai[ 1 ],
																								//93 - digital input: vds_ocp_hs_ai[ 2 ],
																								//94:126 - reserved,
																								//127 - reserved, one
		unsigned long	dmux3_toggle_sel							:1;			// [31]			- Digital observation mux3 toggle mode:
																								//0 - bypass,
																								//1 - toggle by edge
	} b;
	SPIFrame	frame;

	testmode72spi_u(void)					{ init(0); }
	testmode72spi_u(unsigned long c)		{ init(c); }
	testmode72spi_u *init(unsigned long c)	{ frame.fields.content = c,	frame.fields._address = SPI_DFT_DMUX; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }
	testmode72spi_u *clr(void)				{ frame.fields.content = 0; return this; }
	testmode72spi_u *reset(void)			{ return clr(); }

} testmode72spi;
typedef testmode72spi		spi_dft_dmux;

//----------------------------------------------//
// spi_dft_ee_cfg
//----------------------------------------------//
 #define TMSPI_R73					0xD98 + REG_OFFSET
 #define SPI_DFT_EE_CFG				TMSPI_R73
//----------------------------------------------//
typedef union testmode73spi_u
{
	struct bitField_s 
	{
		unsigned long	ee1_mr_vread							:2;			// [1:0]		- Reference voltage measures and margining modes
		unsigned long	ee0_mr_vread							:2;			// [3:2]		- Reference voltage measures and margining modes
		unsigned long	ee_dft_prog_comp						:1;			// [4]			- read only, Program voltage comparator output
		unsigned long	ee_dft_llat_comp						:1;			// [5]			- read only, Low Latch voltage comparator output
		unsigned long	ee_dft_hlat_comp						:1;			// [6]			- read only, High Latch voltage comparator output
		unsigned long	ee1_mr_secded_bpas						:1;			// [7]			- Enables secded bypassing (ability to access enitre EEPROM word)
		unsigned long	ee0_mr_secded_bpas						:1;			// [8]			- Enables secded bypassing (ability to access enitre EEPROM word)
		unsigned long	ee_dft_cp_dac							:6;			// [14:9]		- Charge pump DAC input
		unsigned long	ee_dft_cp_en							:1;			// [15]			- Charge pump control overwrite and enable input
		unsigned long	ee_dft_block_mode						:2;			// [17:16]		- Blockmode selection; 2'b00 - Normal program/erase mode
																			// [0]- OFF
																			// [1]- EVEN
																			// [2]- ODD
																			// [3]- ALL
		unsigned long	ee1_dft_en								:1;			// [18]			- Enable DFT mode (Application mode features + various DFT functionalities enabled)
		unsigned long	ee0_dft_en								:1;			// [19]			- Enable DFT mode (Application mode features + various DFT functionalities enabled)
		unsigned long	ee1_mr_en								:1;			// [20]			- EE1, Enable Margin read mode Application mode features + features to enable marginning
		unsigned long	ee0_mr_en								:1;			// [21]			- EE0, Enable Margin read mode Application mode features + features to enable marginning
		unsigned long	ee_dft_vread							:3;			// [24:22]		- Vread to be overrided to EEPROM macrocell
		unsigned long	ee_dft_force_vread						:1;			// [25]			- Force vread to EEPROM macrocell (to pass internal voltages)
		unsigned long	ee_vread_sw_en							:1;			// [26]			- HVPULSE as external vread voltage enable
		unsigned long	asel_eeprom								:3;			// [29:27]		- Connect high voltage amplifier output to analog test bus
																			//				[1]-I think this is NC0
																			//				[2]-I think this is NC1
																			//				[4]-I think this is NC2
		unsigned long											:2;			// [31:30]		- [undefined bits]

	} b;
	SPIFrame	frame;

	testmode73spi_u(void)					{ init(0); }
	testmode73spi_u(unsigned long c)		{ init(c); }
	testmode73spi_u *init(unsigned long c)	{ frame.fields.content = c,	frame.fields._address = SPI_DFT_EE_CFG; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }
	testmode73spi_u *clr(void)				{ frame.fields.content = 0; return this; }
	testmode73spi_u *reset(void)			{ return clr(); }

} testmode73spi;
typedef testmode73spi		spi_dft_ee_cfg;

//----------------------------------------------//
// spi_dft_ee0_bist
//----------------------------------------------//
 #define TMSPI_R74					0xD9C + REG_OFFSET
 #define SPI_DFT_EE0_BIST			TMSPI_R74
//----------------------------------------------//
typedef union testmode74spi_u
{
	struct bitField_s 
	{
		unsigned long	ee0_rbist_faulty_stage					:1;			// [0]				- EE0: Outputs faulty comparsion stage
		unsigned long	ee0_rbist_faulty_data_msb				:7;			// [7:1]			- EE0: Outputs faulty data[39:32] in case of error
		unsigned long	ee0_rbist_faulty_addr					:3;			// [10:8]			- EE0: Outputs faulty address in case of error
		unsigned long	ee0_rbist_status						:2;			// [12:11]			- EE0: Status vector of the last Read BIST operation
		unsigned long	ee0_rbist_exp_data						:2;			// [14:13]			- EE0: Expected data to be used while performing pattern checking
		unsigned long	ee0_rbist_comp_mode						:2;			// [16:15]			- EE0: Defines Read and compare mode (What should be performed while read BIST)
		unsigned long	ee0_rbist_mode							:2;			// [18:17]			- EE0: Defines Read BIST mode (Looping trhu mode)
		unsigned long											:14;		// [31:19]			- [undefined bits]

	} b;
	SPIFrame	frame;

	testmode74spi_u(void)					{ init(0); }
	testmode74spi_u(unsigned long c)		{ init(c); }
	testmode74spi_u *init(unsigned long c)	{ frame.fields.content = c,	frame.fields._address = SPI_DFT_EE0_BIST; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }
	testmode74spi_u *clr(void)				{ frame.fields.content = 0; return this; }
	testmode74spi_u *reset(void)			{ return clr(); }

} testmode74spi;
typedef testmode74spi		spi_dft_ee0_bist;

//----------------------------------------------//
// spi_dft_ee0_bist_data
//----------------------------------------------//
 #define TMSPI_R75					0xDA0 + REG_OFFSET
 #define SPI_DFT_EE0_BIST_DATA		TMSPI_R75
//----------------------------------------------//
typedef union testmode75spi_u
{
	struct bitField_s 
	{
		unsigned long	ee0_rbist_faulty_data_lsb					:32;			// [31:0]				- EE0: Outputs faulty data[31:0] in case of error

	} b;
	SPIFrame	frame;

	testmode75spi_u(void)					{ init(0); }
	testmode75spi_u(unsigned long c)		{ init(c); }
	testmode75spi_u *init(unsigned long c)	{ frame.fields.content = c,	frame.fields._address = SPI_DFT_EE0_BIST_DATA; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }
	testmode75spi_u *clr(void)				{ frame.fields.content = 0; return this; }
	testmode75spi_u *reset(void)			{ return clr(); }

} testmode75spi;
typedef testmode75spi		spi_dft_ee0_bist_data;

//----------------------------------------------//
// spi_dft_ee1_bist
//----------------------------------------------//
 #define TMSPI_R76					0xDA4 + REG_OFFSET
 #define SPI_DFT_EE1_BIST			TMSPI_R76
//----------------------------------------------//
typedef union testmode76spi_u
{
	struct bitField_s 
	{
		unsigned long	ee1_rbist_faulty_stage					:1;				// [0]				- EE1: Outputs faulty comparsion stage
		unsigned long	ee1_rbist_faulty_data_msb				:7;				// [7:1]			- EE1: Outputs faulty data[39:32] in case of error
		unsigned long	ee1_rbist_faulty_addr					:5;				// [12:8]			- EE1: Outputs faulty address in case of error
		unsigned long	ee1_rbist_status						:2;				// [14:13]			- EE1: Status vector of the last Read BIST operation
		unsigned long	ee1_rbist_exp_data						:2;				// [16:15]			- EE1: Expected data to be used while performing pattern checking
		unsigned long	ee1_rbist_comp_mode						:2;				// [18:17]			- EE1: Defines Read and compare mode (What should beperformed while read BIST
		unsigned long	ee1_rbist_mode							:2;				// [20:19]			- EE1: Defines Read BIST mode (Looping trhu mode)
		unsigned long											:11;			// [31:21]			- [undefined bits]

	} b;
	SPIFrame	frame;

	testmode76spi_u(void)					{ init(0); }
	testmode76spi_u(unsigned long c)		{ init(c); }
	testmode76spi_u *init(unsigned long c)	{ frame.fields.content = c,	frame.fields._address = SPI_DFT_EE1_BIST; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }
	testmode76spi_u *clr(void)				{ frame.fields.content = 0; return this; }
	testmode76spi_u *reset(void)			{ return clr(); }

} testmode76spi;
typedef testmode76spi		spi_dft_ee1_bist;

//----------------------------------------------//
// spi_dft_ee1_bist_data
//----------------------------------------------//
 #define TMSPI_R77					0xDA8 + REG_OFFSET
 #define SPI_DFT_EE1_BIST_DATA		TMSPI_R77
//----------------------------------------------//
typedef union testmode77spi_u
{
	struct bitField_s 
	{
		unsigned long	ee1_rbist_faulty_data_lsb					:32;			// [31:0]				- EE1: Outputs faulty data[31:0] in case of error

	} b;
	SPIFrame	frame;

	testmode77spi_u(void)					{ init(0); }
	testmode77spi_u(unsigned long c)		{ init(c); }
	testmode77spi_u *init(unsigned long c)	{ frame.fields.content = c,	frame.fields._address = SPI_DFT_EE1_BIST_DATA; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }
	testmode77spi_u *clr(void)				{ frame.fields.content = 0; return this; }
	testmode77spi_u *reset(void)			{ return clr(); }

} testmode77spi;
typedef testmode77spi		spi_dft_ee1_bist_data;

//----------------------------------------------//
// spi_clkm_ctrl
//----------------------------------------------//
 #define TMSPI_R78					0xDAC + REG_OFFSET
 #define SPI_CLKM_CTRL				TMSPI_R78
//----------------------------------------------//
typedef union testmode78spi_u
{
	struct bitField_s 
	{
		unsigned long	app_clk_sel									:2;				// [1:0]			- One hot register, 
																										//2'b10 - RC clock, 
																										//1'b01 - PLL clock
		unsigned long												:30;			// [31:2]			- [undefined bits]

	} b;
	SPIFrame	frame;

	testmode78spi_u(void)					{ init(0); }
	testmode78spi_u(unsigned long c)		{ init(c); }
	testmode78spi_u *init(unsigned long c)	{ frame.fields.content = c,	frame.fields._address = SPI_CLKM_CTRL; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }
	testmode78spi_u *clr(void)				{ frame.fields.content = 0; return this; }
	testmode78spi_u *reset(void)			{ return clr(); }

} testmode78spi;
typedef testmode78spi		spi_clkm_ctrl;

//----------------------------------------------//
// spi_timer_cfg
//----------------------------------------------//
 #define TMSPI_R79					0xDB0 + REG_OFFSET
 #define SPI_TIMER_CFG				TMSPI_R79
//----------------------------------------------//
typedef union testmode79spi_u
{
	struct bitField_s 
	{
		unsigned long	it_mask										:4;				// [3:0]			- Mask for it sources: 
																										//0th-bit	- capture, 
																										//1st-bit - finish, 
																										//2nd-bit - start, 
																										//4th-bit - overflow
		unsigned long	mode										:1;				// [4]				- 0 -timer mode, 
																										//1 - counter mode
		unsigned long												:3;				// [7:5]			- [undefined bits]
		unsigned long	div											:2;				// [11:8]			- Prescaler value
		unsigned long												:22;			// [31:12]			- [undefined bits]

	} b;
	SPIFrame	frame;

	testmode79spi_u(void)					{ init(0); }
	testmode79spi_u(unsigned long c)		{ init(c); }
	testmode79spi_u *init(unsigned long c)	{ frame.fields.content = c,	frame.fields._address = SPI_TIMER_CFG; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }
	testmode79spi_u *clr(void)				{ frame.fields.content = 0; return this; }
	testmode79spi_u *reset(void)			{ return clr(); }

} testmode79spi;
typedef testmode79spi		spi_timer_cfg;

//----------------------------------------------//
// spi_timer_txx_mux_src
//----------------------------------------------//
 #define TMSPI_R80					0xDB4 + REG_OFFSET
 #define SPI_TIMER_TXX_MUX_SRC		TMSPI_R80
//----------------------------------------------//
typedef union testmode80spi_u
{
	struct bitField_s 
	{
		unsigned long	tev_mux										:5;				// [4:0]			- choose signal to drive timer capture trigger:
																										//0 - extpwm any edge,
																										//1 - extpwm posedge,
																										//2 - extpem negedge,
																										//3 - bemf comparator after debouncer any edge,
																										//4 - bemf comparator after debouncer posedge,
																										//5 - bemf comparator after debouncer negedge,
																										//6 - bemf comparator before debouncer any edge,
																										//7 - bemf comparator before debouncer posedge,
																										//8 - bemf comparator before debouncer negedge,
																										//9 - pwm HS phase, which was choose by tev_pwm_mux any edge,
																										//10 - pwm HS phase, which was choose by tev_pwm_mux posedge,
																										//11 - pwm HS phase, which was choose by tev_pwm_mux negedge,
																										//12 - ipd comparator any edge,
																										//13 - ipd comparator posedge,
																										//14 - ipd comparator negedge,
																										//15 - set output as '1',
																										//16 - set output as '0'
		unsigned long	tst_mux										:5;				// [9:5]			- choose signal to drive timer start trigger:
																										//0 - extpwm any edge,
																										//1 - extpwm posedge,
																										//2 - extpem negedge,
																										//3 - bemf comparator after debouncer any edge,
																										//4 - bemf comparator after debouncer posedge,
																										//5 - bemf comparator after debouncer negedge,
																										//6 - bemf comparator before debouncer any edge,
																										//7 - bemf comparator before debouncer posedge,
																										//8 - bemf comparator before debouncer negedge,
																										//9 - pwm HS phase, which was choose by tst_pwm_mux any edge,
																										//10 - pwm HS phase, which was choose by tst_pwm_mux posedge,
																										//11 - pwm HS phase, which was choose by tst_pwm_mux negedge,
																										//12 - ipd comparator any edge,
																										//13 - ipd comparator posedge,
																										//14 - ipd comparator negedge,
																										//15 - set output as '1',
																										//16 - set output as '0'
																										//17 - output of the tpt_mux 
		unsigned long	tpt_mux										:5;				// [14:10]			- choose signal to drive timer stop trigger:
																										//0 - extpwm any edge,
																										//1 - extpwm posedge,
																										//2 - extpem negedge,
																										//3 - bemf comparator after debouncer any edge,
																										//4 - bemf comparator after debouncer posedge,
																										//5 - bemf comparator after debouncer negedge,
																										//6 - bemf comparator before debouncer any edge,
																										//7 - bemf comparator before debouncer posedge,
																										//8 - bemf comparator before debouncer negedge,
																										//9 - pwm HS phase, which was choose by tpt_pwm_mux any edge,
																										//10 - pwm HS phase, which was choose by tpt_pwm_mux posedge,
																										//11 - pwm HS phase, which was choose by tpt_pwm_mux negedge,
																										//12 - ipd comparator any edge,
																										//13 - ipd comparator posedge,
																										//14 - ipd comparator negedge,
																										//15 - set output as '1',
																										//16 - set output as '0',
																										//17 - output as match result 
		unsigned long	tce_mux										:5;				// [19:15]			- choose signal to drive timer count event signal:
																										//0 - extpwm any edge,
																										//1 - extpwm posedge,
																										//2 - extpem negedge,
																										//3 - bemf comparator after debouncer any edge,
																										//4 - bemf comparator after debouncer posedge,
																										//5 - bemf comparator after debouncer negedge,
																										//6 - bemf comparator before debouncer any edge,
																										//7 - bemf comparator before debouncer posedge,
																										//8 - bemf comparator before debouncer negedge,
																										//9 - pwm HS phase, which was choose by tce_pwm_mux any edge,
																										//10 - pwm HS phase, which was choose by tce_pwm_mux posedge,
																										//11 - pwm HS phase, which was choose by tce_pwm_mux negedge,
																										//12 - ipd comparator any edge,
																										//13 - ipd comparator posedge,
																										//14 - ipd comparator negedge,
																										//15 - set output as '1',
																										//16 - set output as '0'
		unsigned long	tdn_mux										:3;				// [22:20]			- Signal to drive timer DOWN input:
																										//0 - bemf comparator,
																										//1 - ipd comparator,
																										//2 - extpwm signal,
																										//3 - set to '1',
																										//4 - set to '0'
		unsigned long	tup_mux										:3;				// [25:23]			- Signal to drive timer UP input:
																										//0 - bemf comparator,
																										//1 - ipd comparator,
																										//2 - extpwm signal,
																										//3 - set to '1',
																										//4 - set to '0'
		unsigned long												:6;				// [31:26]			- [undefined bits]

	} b;
	SPIFrame	frame;

	testmode80spi_u(void)					{ init(0); }
	testmode80spi_u(unsigned long c)		{ init(c); }
	testmode80spi_u *init(unsigned long c)	{ frame.fields.content = c,	frame.fields._address = SPI_TIMER_TXX_MUX_SRC; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }
	testmode80spi_u *clr(void)				{ frame.fields.content = 0; return this; }
	testmode80spi_u *reset(void)			{ return clr(); }

} testmode80spi;
typedef testmode80spi		spi_timer_txx_mux_src;

//----------------------------------------------//
// spi_timer_txx_pwm_mux_src
//----------------------------------------------//
 #define TMSPI_R81						0xDB8 + REG_OFFSET
 #define SPI_TIMER_TXX_PWM_MUX_SRC		TMSPI_R81
//----------------------------------------------//
typedef union testmode81spi_u
{
	struct bitField_s 
	{
		unsigned long	tev_pwm_mux									:3;				// [2:0]			- choose the pwm phase which can be choose to drive timer capture trigger:
																										//001 - phase A,
																										//010 - phase B,
																										//100 - phase C
		unsigned long	tst_pwm_mux									:3;				// [5:3]			- choose the pwm phase which can be choose to drive timer start trigger:
																										//001 - phase A,
																										//010 - phase B,
																										//100 - phase C 
		unsigned long	tpt_pwm_mux									:3;				// [8:6]			- choose the pwm phase which can be choose to drive timer stop trigger:
																										//001 - phase A,
																										//010 - phase B,
																										//100 - phase C 
		unsigned long	tce_pwm_mux									:3;				// [11:8]			- choose the pwm phase which can be choose to drive timer capture event signal:
																										//001 - phase A,
																										//010 - phase B,
																										//100 - phase C 
		unsigned long												:20;			// [31:12]			- [undefined bits]

	} b;
	SPIFrame	frame;

	testmode81spi_u(void)					{ init(0); }
	testmode81spi_u(unsigned long c)		{ init(c); }
	testmode81spi_u *init(unsigned long c)	{ frame.fields.content = c,	frame.fields._address = SPI_TIMER_TXX_PWM_MUX_SRC; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }
	testmode81spi_u *clr(void)				{ frame.fields.content = 0; return this; }
	testmode81spi_u *reset(void)			{ return clr(); }

} testmode81spi;
typedef testmode81spi		spi_timer_txx_pwm_mux_src;

//----------------------------------------------//
// spi_timer_txx_match
//----------------------------------------------//
 #define TMSPI_R82					0xDBC + REG_OFFSET
 #define SPI_TIMER_TXX_MATCH		TMSPI_R82
//----------------------------------------------//
typedef union testmode82spi_u
{
	struct bitField_s 
	{
		unsigned long	tpt_match									:32;				// [31:0]			- Match value for timer stop trigger

	} b;
	SPIFrame	frame;

	testmode82spi_u(void)					{ init(0); }
	testmode82spi_u(unsigned long c)		{ init(c); }
	testmode82spi_u *init(unsigned long c)	{ frame.fields.content = c,	frame.fields._address = SPI_TIMER_TXX_MATCH; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }
	testmode82spi_u *clr(void)				{ frame.fields.content = 0; return this; }
	testmode82spi_u *reset(void)			{ return clr(); }

} testmode82spi;
typedef testmode82spi		spi_timer_txx_match;

//----------------------------------------------//
// spi_timer_status
//----------------------------------------------//
 #define TMSPI_R83					0xDC0 + REG_OFFSET
 #define SPI_TIMER_STATUS			TMSPI_R83
//----------------------------------------------//
typedef union testmode83spi_u
{
	struct bitField_s 
	{
		unsigned long	captured									:1;				// [0]			- if set, timer is running
		unsigned long	finished									:1;				// [1]			- if set, finish trg is detected, sw: write 1 to clear
		unsigned long	overflow									:1;				// [2]			- if set, overflow is detected, sw: write 1 to clear
		unsigned long	running										:1;				// [3]			- Match value for timer stop trigger
		unsigned long												:28;			// [31:4]		- [undefined bits]

	} b;
	SPIFrame	frame;

	testmode83spi_u(void)					{ init(0); }
	testmode83spi_u(unsigned long c)		{ init(c); }
	testmode83spi_u *init(unsigned long c)	{ frame.fields.content = c,	frame.fields._address = SPI_TIMER_STATUS; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }
	testmode83spi_u *clr(void)				{ frame.fields.content = 0; return this; }
	testmode83spi_u *reset(void)			{ return clr(); }

} testmode83spi;
typedef testmode83spi		spi_timer_status;

//----------------------------------------------//
// spi_timer_cnt
//----------------------------------------------//
 #define TMSPI_R84					0xDC4 + REG_OFFSET
 #define SPI_TIMER_CNT				TMSPI_R84
//----------------------------------------------//
typedef union testmode84spi_u
{
	struct bitField_s 
	{
		unsigned long	cnt											:32;				// [31:0]			- Timer counter value, signed value

	} b;
	SPIFrame	frame;

	testmode84spi_u(void)					{ init(0); }
	testmode84spi_u(unsigned long c)		{ init(c); }
	testmode84spi_u *init(unsigned long c)	{ frame.fields.content = c,	frame.fields._address = SPI_TIMER_CNT; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }
	testmode84spi_u *clr(void)				{ frame.fields.content = 0; return this; }
	testmode84spi_u *reset(void)			{ return clr(); }

} testmode84spi;
typedef testmode84spi		spi_timer_cnt;

//----------------------------------------------//
// spi_timer_cnt_buf
//----------------------------------------------//
 #define TMSPI_R85					0xDC8 + REG_OFFSET
 #define SPI_TIMER_CNT_BUF			TMSPI_R85
//----------------------------------------------//
typedef union testmode85spi_u
{
	struct bitField_s 
	{
		unsigned long	cnt_buf										:32;				// [31:0]			- Timer counter buffer, signed value

	} b;
	SPIFrame	frame;

	testmode85spi_u(void)					{ init(0); }
	testmode85spi_u(unsigned long c)		{ init(c); }
	testmode85spi_u *init(unsigned long c)	{ frame.fields.content = c,	frame.fields._address = SPI_TIMER_CNT_BUF; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }
	testmode85spi_u *clr(void)				{ frame.fields.content = 0; return this; }
	testmode85spi_u *reset(void)			{ return clr(); }

} testmode85spi;
typedef testmode85spi		spi_timer_cnt_buf;

//----------------------------------------------//
// spi_stimer0_cfg
//----------------------------------------------//
 #define TMSPI_R86					0xDCC + REG_OFFSET
 #define SPI_STIMER0_CFG			TMSPI_R86
//----------------------------------------------//
typedef union testmode86spi_u
{
	struct bitField_s 
	{
		unsigned long	stimer0_data								:12;				// [11:0]			- counter register for the simple timer #0
		unsigned long												:4;					// [15:12]			- [undefined bits]
		unsigned long	clk_sel										:3;					// [18:16]			- select clock enable for simple timer #0:
																											//0 - increments by every clock cycle,
																											//1 - increments every ~1.031ns,
																											//2 - increments every 10.313us,
																											//3 - increments every 103.112us,
																											//4 - increments every 1031.124us,
																											//5..8 - no clock
		unsigned long												:14;				// [31:19]			- [undefined bits]

	} b;
	SPIFrame	frame;

	testmode86spi_u(void)					{ init(0); }
	testmode86spi_u(unsigned long c)		{ init(c); }
	testmode86spi_u *init(unsigned long c)	{ frame.fields.content = c,	frame.fields._address = SPI_STIMER0_CFG; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }
	testmode86spi_u *clr(void)				{ frame.fields.content = 0; return this; }
	testmode86spi_u *reset(void)			{ return clr(); }

} testmode86spi;
typedef testmode86spi		spi_stimer0_cfg;

//----------------------------------------------//
// spi_i2c_cfg
//----------------------------------------------//
 #define TMSPI_R87					0xDD0 + REG_OFFSET
 #define SPI_I2C_CFG				TMSPI_R87
//----------------------------------------------//
typedef union testmode87spi_u
{
	struct bitField_s 
	{
		unsigned long	i2ctx_activation_sda_dr						:4;					// [3:0]			- I2C Transceiver activation SDA Data Rate (in kHz with step of 1kHz: 
																											//0- 1kHz, 
																											//1- 2kHz, 
																											//...
																											//upto 9- 10kHz)
		unsigned long	i2ctx_activation_en							:1;					// [4]				- I2C Transceiver activation enabler
		unsigned long	i2c_auto_inc_en								:1;					// [5]				- Auto-increment mode enable
		unsigned long												:2;					// [7:6]			- [undefined bits]
		unsigned long	i2c_addr									:7;					// [14:8]			- Current I2C Slave Address value
		unsigned long	i2c_resp_mode								:1;					// [15]				- I2C Protocol read response format select: 
																						//					//0- in-frame
																											//1- out-offrame
		unsigned long												:16;				// [31:16]			- [undefined bits]

	} b;
	SPIFrame	frame;

	testmode87spi_u(void)					{ init(0); }
	testmode87spi_u(unsigned long c)		{ init(c); }
	testmode87spi_u *init(unsigned long c)	{ frame.fields.content = c,	frame.fields._address = SPI_I2C_CFG; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }
	testmode87spi_u *clr(void)				{ frame.fields.content = 0; return this; }
	testmode87spi_u *reset(void)			{ return clr(); }

} testmode87spi;
typedef testmode87spi		spi_i2c_cfg;

//----------------------------------------------//
// spi_i2c_ctrl
//----------------------------------------------//
 #define TMSPI_R88					0xDD4 + REG_OFFSET
 #define SPI_I2C_CTRL				TMSPI_R88
//----------------------------------------------//
typedef union testmode88spi_u
{
	struct bitField_s 
	{
		unsigned long	i2ctx_hs_mode_en							:1;					// [0]				- I2C Transceiver status
		unsigned long	i2ctx_deactivation_req						:1;					// [1]				- I2C Transceiver de-activation request
		unsigned long	i2ctx_activation_req						:1;					// [2]				- I2C Transceiver activation request
		unsigned long												:29;				// [31:3]			- [undefined bits]

	} b;
	SPIFrame	frame;

	testmode88spi_u(void)					{ init(0); }
	testmode88spi_u(unsigned long c)		{ init(c); }
	testmode88spi_u *init(unsigned long c)	{ frame.fields.content = c,	frame.fields._address = SPI_I2C_CTRL; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }
	testmode88spi_u *clr(void)				{ frame.fields.content = 0; return this; }
	testmode88spi_u *reset(void)			{ return clr(); }

} testmode88spi;
typedef testmode88spi		spi_i2c_ctrl;

//----------------------------------------------//
// spi_i2c_status
//----------------------------------------------//
 #define TMSPI_R89					0xDD8 + REG_OFFSET
 #define SPI_I2C_STATUS				TMSPI_R89
//----------------------------------------------//
typedef union testmode89spi_u
{
	struct bitField_s 
	{
		unsigned long	i2c_bunfl_err							:1;					// [0]				- Buffer underflow error status, sw: write 1 to clear
		unsigned long	i2c_bovfl_err							:1;					// [1]				- Buffer overflow error status, sw: write 1 to clear
		unsigned long	i2ctx_status							:1;					// [2]				- I2C Transceiver status
		unsigned long	i2c_nack_err							:1;					// [3]				- NACK was detected during single read transaction
		unsigned long											:28;				// [31:4]			- [undefined bits]

	} b;
	SPIFrame	frame;

	testmode89spi_u(void)					{ init(0); }
	testmode89spi_u(unsigned long c)		{ init(c); }
	testmode89spi_u *init(unsigned long c)	{ frame.fields.content = c,	frame.fields._address = SPI_I2C_STATUS; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }
	testmode89spi_u *clr(void)				{ frame.fields.content = 0; return this; }
	testmode89spi_u *reset(void)			{ return clr(); }

} testmode89spi;
typedef testmode89spi		spi_i2c_status;

//----------------------------------------------//
// spi_extpwm_cfg
//----------------------------------------------//
 #define TMSPI_R90					0xDDC + REG_OFFSET
 #define SPI_EXTPWM_CFG				TMSPI_R90
//----------------------------------------------//
typedef union testmode90spi_u
{
	struct bitField_s 
	{
		unsigned long	extpwm_in_inversion						:1;					// [0]				- Invert External PWM input
		unsigned long											:31;				// [31:1]			- [undefined bits]

	} b;
	SPIFrame	frame;

	testmode90spi_u(void)					{ init(0); }
	testmode90spi_u(unsigned long c)		{ init(c); }
	testmode90spi_u *init(unsigned long c)	{ frame.fields.content = c,	frame.fields._address = SPI_EXTPWM_CFG; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }
	testmode90spi_u *clr(void)				{ frame.fields.content = 0; return this; }
	testmode90spi_u *reset(void)			{ return clr(); }

} testmode90spi;
typedef testmode90spi		spi_extpwm_cfg;

//----------------------------------------------//
// spi_extpwm_min_period
//----------------------------------------------//
 #define TMSPI_R91					0xDE0 + REG_OFFSET
 #define SPI_EXTPWM_MIN_PERIOD		TMSPI_R91
//----------------------------------------------//
typedef union testmode91spi_u
{
	struct bitField_s 
	{
		unsigned long	min_period								:20;				// [19:0]				- Minimal input period (to be used for glitch filtering)
		unsigned long											:12;				// [31:20]				- [undefined bits]

	} b;
	SPIFrame	frame;

	testmode91spi_u(void)					{ init(0); }
	testmode91spi_u(unsigned long c)		{ init(c); }
	testmode91spi_u *init(unsigned long c)	{ frame.fields.content = c,	frame.fields._address = SPI_EXTPWM_MIN_PERIOD; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }
	testmode91spi_u *clr(void)				{ frame.fields.content = 0; return this; }
	testmode91spi_u *reset(void)			{ return clr(); }

} testmode91spi;
typedef testmode91spi		spi_extpwm_min_period;

//----------------------------------------------//
// spi_extpwm_max_period
//----------------------------------------------//
 #define TMSPI_R92					0xDE4 + REG_OFFSET
 #define SPI_EXTPWM_MAX_PERIOD		TMSPI_R92
//----------------------------------------------//
typedef union testmode92spi_u
{
	struct bitField_s 
	{
		unsigned long	max_period								:20;				// [19:0]				- Maximal input period (to be used for 0%/100% Duty Cycle analysis)
		unsigned long											:12;				// [31:20]				- [undefined bits]

	} b;
	SPIFrame	frame;

	testmode92spi_u(void)					{ init(0); }
	testmode92spi_u(unsigned long c)		{ init(c); }
	testmode92spi_u *init(unsigned long c)	{ frame.fields.content = c,	frame.fields._address = SPI_EXTPWM_MAX_PERIOD; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }
	testmode92spi_u *clr(void)				{ frame.fields.content = 0; return this; }
	testmode92spi_u *reset(void)			{ return clr(); }

} testmode92spi;
typedef testmode92spi		spi_extpwm_max_period;

//----------------------------------------------//
// spi_extpwm_demod_width
//----------------------------------------------//
 #define TMSPI_R93					0xDE8 + REG_OFFSET
 #define SPI_EXTPWM_DEMOD_WIDTH		TMSPI_R93
//----------------------------------------------//
typedef union testmode93spi_u
{
	struct bitField_s 
	{
		unsigned long	demod_width								:20;				// [19:0]				- Demodulated Pulse Width result
		unsigned long											:12;				// [31:20]				- [undefined bits]

	} b;
	SPIFrame	frame;

	testmode93spi_u(void)					{ init(0); }
	testmode93spi_u(unsigned long c)		{ init(c); }
	testmode93spi_u *init(unsigned long c)	{ frame.fields.content = c,	frame.fields._address = SPI_EXTPWM_DEMOD_WIDTH; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }
	testmode93spi_u *clr(void)				{ frame.fields.content = 0; return this; }
	testmode93spi_u *reset(void)			{ return clr(); }

} testmode93spi;
typedef testmode93spi		spi_extpwm_demod_width;

//----------------------------------------------//
// spi_extpwm_demod_period
//----------------------------------------------//
 #define TMSPI_R94					0xDEC + REG_OFFSET
 #define SPI_EXTPWM_DEMOD_PERIOD	TMSPI_R94
//----------------------------------------------//
typedef union testmode94spi_u
{
	struct bitField_s 
	{
		unsigned long	demod_period							:20;				// [19:0]				- Demodulated Pulse Period result
		unsigned long											:12;				// [31:20]				- [undefined bits]
	} b;
	SPIFrame	frame;

	testmode94spi_u(void)					{ init(0); }
	testmode94spi_u(unsigned long c)		{ init(c); }
	testmode94spi_u *init(unsigned long c)	{ frame.fields.content = c,	frame.fields._address = SPI_EXTPWM_DEMOD_PERIOD; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }
	testmode94spi_u *clr(void)				{ frame.fields.content = 0; return this; }
	testmode94spi_u *reset(void)			{ return clr(); }

} testmode94spi;
typedef testmode94spi		spi_extpwm_demod_period;

//----------------------------------------------//
// spi_extpwm_demod_extra
//----------------------------------------------//
 #define TMSPI_R95					0xDF0 + REG_OFFSET
 #define SPI_EXTPWM_DEMOD_EXTRA		TMSPI_R95
//----------------------------------------------//
typedef union testmode95spi_u
{
	struct bitField_s 
	{
		unsigned long	demod_width_extra						:2;					// [1:0]				- Demodulated Pulse Width MSB
		unsigned long	demod_period_extra						:2;					// [3:2]				- Demodulated Pulse Period MSB
		unsigned long											:28;				// [31:4]				- [undefined bits]

	} b;
	SPIFrame	frame;

	testmode95spi_u(void)					{ init(0); }
	testmode95spi_u(unsigned long c)		{ init(c); }
	testmode95spi_u *init(unsigned long c)	{ frame.fields.content = c,	frame.fields._address = SPI_EXTPWM_DEMOD_EXTRA; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }
	testmode95spi_u *clr(void)				{ frame.fields.content = 0; return this; }
	testmode95spi_u *reset(void)			{ return clr(); }

} testmode95spi;
typedef testmode95spi		spi_extpwm_demod_extra;

//----------------------------------------------//
// spi_extpwm_status
//----------------------------------------------//
 #define TMSPI_R96					0xDF4 + REG_OFFSET
 #define SPI_EXTPWM_STATUS			TMSPI_R96
//----------------------------------------------//
typedef union testmode96spi_u
{
	struct bitField_s 
	{
		unsigned long	demod_nsig_err						:1;					// [0]				- No signal demodulation error
		unsigned long	demod_done							:1;					// [1]				- Demodulation done interrupt, sw: write 1 to clear
		unsigned long	demod_dout							:1;					// [2]				- PWM/SPD pin state
		unsigned long	demod_f_edge						:1;					// [3]				- Demodulation falling edge was detected
		unsigned long	demod_r_edge						:1;					// [4]				- Demodulation rising edge was detected
		unsigned long										:27;				// [31:5]			- [undefined bits]
	} b;
	SPIFrame	frame;

	testmode96spi_u(void)					{ init(0); }
	testmode96spi_u(unsigned long c)		{ init(c); }
	testmode96spi_u *init(unsigned long c)	{ frame.fields.content = c,	frame.fields._address = SPI_EXTPWM_STATUS; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }
	testmode96spi_u *clr(void)				{ frame.fields.content = 0; return this; }
	testmode96spi_u *reset(void)			{ return clr(); }

} testmode96spi;
typedef testmode96spi		spi_extpwm_status;

//----------------------------------------------//
// spi_nvm_cfg_0
//----------------------------------------------//
 #define TMSPI_R97					0x00 + NVM_OFFSET
 #define SPI_NVM_CFG_0				TMSPI_R97
//----------------------------------------------//
typedef union testmode97spi_u
{
	struct bitField_s 
	{
		unsigned long	wndmlMaxErrAttempts					:3;					// [2:0]				- Max number of errors before exit to Windmill error state; N+1
		unsigned long	wndmlMaxTOattempts					:3;					// [5:3]				- Max number of timeouts before rotor is considered to be stationary (N+1)
		unsigned long	wndmlNumberOfAssesments				:3;					// [8:6]				- Quantity of Windmill assessments to perform (N+1)
		unsigned long	wndmlTimerPrescaler					:1;					// [9]					- Windmill Timer pre-scaler; Ttick = (1+TimerPrescaler)*t_clk
		unsigned long	wndmlTimeoutPeriod  				:3;					// [12:10]				- Windmill timeout (1/2 of rotor period); 0- 18ms, 1- 36ms,
																				//						  2- 72ms, 3- 108ms, … , 6- 216ms, 7 - 252ms for wndml-
																				//						  TimerPrescaler = 0 (frequency range 3000Hz to 2Hz); 
																				//						  x2 for wndmlTimerPrescaler = 1 (frequency range 750Hz to 0.5Hz)
		unsigned long	nfltDis								:1;					// [13]					- Disables Fault indication via pin functionality; 0- enabled, 1-disabled
		unsigned long	wndmlEdgeGlitchTime					:5;					// [18:14]				- Edge glitch blanking time (N+1)*135*(wndmlTimer-Prescaler+1)*t_clk
		unsigned long	nfltStartupDis						:1;					// [19]					- Pull nFLT to zero during startup: 0 - enable, 1 - disable
		unsigned long	wndmlDebounceTick		 			:3;					// [22:20]				- Debounce Tick: 0- 35.5ns, 1 - 1us, 2 - 10us, 3 -100us, 4- 1ms, 5..7- reserved
		unsigned long	wndmlDebounceDelay  				:5;					// [27:23]				- Debounce time in Debounce Tick; 2^N
		unsigned long	sfocRefRateLimit  					:4;					// [31:28]				- Reference rate limit, [0.09312u% x 2^N] of Max (system) speed per VCL update

	} b;
	SPIFrame	frame;

	testmode97spi_u(void)					{ init(0); }
	testmode97spi_u(unsigned long c)		{ init(c); }
	testmode97spi_u *init(unsigned long c)	{ frame.fields.content = c,	frame.fields._address = SPI_NVM_CFG_0; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }
	testmode97spi_u *clr(void)				{ frame.fields.content = 0; return this; }
	testmode97spi_u *reset(void)			{ return clr(); }

} testmode97spi;
typedef testmode97spi		spi_nvm_cfg_0;

//----------------------------------------------//
// spi_nvm_cfg_1
//----------------------------------------------//
 #define TMSPI_R98					0x04 + NVM_OFFSET
 #define SPI_NVM_CFG_1				TMSPI_R98
//----------------------------------------------//
typedef union testmode98spi_u
{
	struct bitField_s 
	{
		unsigned long	reserved							:2;					// [1:0]				- Reserved
		unsigned long	ipdMaxErrAttempts					:3;					// [4:2]				- Max number of errors before return of error code, for Stage 1 and Stage 2
		unsigned long	ipdNmbrOfExcitElements				:3;					// [7:5]				- Number of Stage 1 Base excitation elements to perform
		unsigned long	ipdPWMperiod						:3;					// [10:8]				- Duration of PWM period for IPD;	0 - 750clk (37.5kHz), 
																				//															1 - 875clk (32.14kHz), 
																				//															2 - 1000clk (28.12kHz), 
																				//															3 - 1125clk (25.0kHz), 
																				//															4 - 1250clk (22.5kHz), 
																				//															5 - 1375clk (20.45kHz), 
																				//															6 - 1500clk (18.75kHz), 
																				//															7 - 1625clk (17.31kHz)
		unsigned long	ipdStg1RoundPause  					:2;					// [12:11]				- Pause after Rounds of Stage 1, 0 - 16us, 1 - 32us, 2 - 64us, 3 - 128us
		unsigned long	ipdStg2CSAGain						:1;					// [13]					- IPD Stage 2 CSA (Current Sense Amplifier) gain, 0 - 20, 1 - 10 V/V
		unsigned long	ipdStg2Type							:1;					// [14]					- Settling time of phase signal, in timer ticks, 0- 10*t_clk, 1 - 20*t_clk
		unsigned long	ipdlPDDACCode						:6;					// [20:15]				- Configuration of IPD DAC output signal for Stage 2 of IPD; 2.4V-N*37.5mV
		unsigned long	ipdBlankingTime		 				:2;					// [22:21]				- IPD Comparator blanking time; 512ns+(N*2.56us)
		unsigned long	ipdStg2RoundPause  					:3;					// [25:23]				- Pause after Rounds of Stage 2; (2^N)*80us
		unsigned long	ipdStg2PulseDuration  				:5;					// [30:26]				- Stage 2 Pulse duration (max value (Timeout) in Constant current mode, Pulse duration in Constant time mode), 
																											//0- 12.5us, 
																											//1- 15us, 
																											//2- 20us, 
																											//3- 30us, 
																											//4- 40us, 
																											//5- 50us, 
																											//6- 60us, 
																											//7- 80us, 
																											//8- 100us, 
																											//9- 120us, 
																											//10- 200us, 
																											//11- 250us, 
																											//12- 350us, 
																											//13- 500us, 
																											//14- 750us, 
																											//15- 1ms, 
																											//16- 2ms, 
																											//17- 4ms,
																											//18..31- reserved
		unsigned long	ipdStg2SaturationTh  				:1;					// [31]					- Stage 2 measurement equality threshold, 0- 3.125%, 1- 6.25%

	} b;
	SPIFrame	frame;

	testmode98spi_u(void)					{ init(0); }
	testmode98spi_u(unsigned long c)		{ init(c); }
	testmode98spi_u *init(unsigned long c)	{ frame.fields.content = c,	frame.fields._address = SPI_NVM_CFG_1; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }
	testmode98spi_u *clr(void)				{ frame.fields.content = 0; return this; }
	testmode98spi_u *reset(void)			{ return clr(); }

} testmode98spi;
typedef testmode98spi		spi_nvm_cfg_1;

//----------------------------------------------//
// spi_nvm_cfg_2
//----------------------------------------------//
 #define TMSPI_R99					0x08 + NVM_OFFSET
 #define SPI_NVM_CFG_2				TMSPI_R99
//----------------------------------------------//
typedef union testmode99spi_u
{
	struct bitField_s 
	{
		unsigned long	pwmPeriod							:8;					// [7:0]				- PWM Period duration; (N*16+800)*t_clk
		unsigned long	pwmDeadTime							:8;					// [15:8]				- PWM Dead Time pause duration, (1000ns + N*t_clk)
		unsigned long	reserved							:5;					// [20:16]				- Reserved
		unsigned long	pwmHighRes							:1;					// [21]					- PWM High resolution mode, 1- enable, 0- disable
		unsigned long	pwmRefreshPeriodicity				:2;					// [23:22]				- Periodicity of Bootstrap refresh pulse insertion, PWM periods; 0- 4th, 1- 6th, 2- 8th, 3- 10th PWM period
		unsigned long	pwmRefreshPulseDuration  			:3;					// [26:24]				- Bootstrap refresh pulse duration, N*t_clk; 
																				//							0- Off, 
																				//							1- 12(0.416us), 
																				//							2- 23 (0.8us), 
																				//							3- 34 (1.216us), 
																				//							4- 68 (2.4us), 
																				//							5-101 (3.584us), 
																				//							6- 141 (5.024us), 
																				//							7- 197 (7.008us)
		unsigned long	pwmRefreshThreshold					:3;					// [29:27]				- Bootstrap refresh threshold, Duty Cycle that enables Bootstrap refresh feature, % of PWM period; 
																				//							0- 100%, 
																				//							1- 99.21875%, 
																				//							2- 98.4375%, 
																				//							3- 97.65625%, 
																				//							4- 96.875%, 
																				//							5- 96.09375%, 
																				//							6- 95.3125%,
																				//							7- 94.53125%
		unsigned long	pwmGDSlewRate						:2;					// [31:30]				- Gate driver slew rate setting (with the condition being 20% to 80% and VBB=12V): 100ns ->120V/usec, 50 ns->240V/ usec, 150 ns->80V/usec, 200ns->60V/usec


	} b;
	SPIFrame	frame;

	testmode99spi_u(void)					{ init(0); }
	testmode99spi_u(unsigned long c)		{ init(c); }
	testmode99spi_u *init(unsigned long c)	{ frame.fields.content = c,	frame.fields._address = SPI_NVM_CFG_2; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }
	testmode99spi_u *clr(void)				{ frame.fields.content = 0; return this; }
	testmode99spi_u *reset(void)			{ return clr(); }

} testmode99spi;
typedef testmode99spi		spi_nvm_cfg_2;

//----------------------------------------------//
// spi_nvm_cfg_3
//----------------------------------------------//
 #define TMSPI_R100					0x0C + NVM_OFFSET
 #define SPI_NVM_CFG_3				TMSPI_R100
//----------------------------------------------//
typedef union testmode100spi_u
{
	struct bitField_s 
	{
		unsigned long	sfocCSAGain							:1;					// [0]				- SFOC CSA (Current Sense Amplifier) gain, 0 - 20, 1 - 10 V/V
		unsigned long	sfocPWMOvermodEn					:1;					// [1]				- PWM over-modulation factor; 0 - disabled (100%), 1 - enabled(115.625%)
		unsigned long	noMotorStartDetEn					:1;					// [2]				- No Motor Start detection enable; 0 - disabled, 1 - enabled
		unsigned long	porEn								:1;					// [3]				- POR error enable; 0 - disabled, 1 - enabled
		unsigned long	seEn			  					:1;					// [4]				- SPI error enable; 0 - disabled, 1 - enabled
		unsigned long	bootstrapUvEn						:1;					// [5]				- Bootstrap undervoltage fault enable; 0 - disabled, 1 - enabled
		unsigned long	sfocVCLUpdateRate					:2;					// [7:6]			- SFOC VCL UpdateRate in number of PWM Periods, 2^N
		unsigned long	enContFG							:1;					// [8]				- Continuous FG enable; 0- disabled, 1- enabled
		unsigned long	sfocFreqRes			 				:2;					// [10:9]			- SFOC Frequency Resolution: 0- 0.125Hz, 1- 0.0625Hz, 2- 0.03125Hz, 3- 0.015625Hz
		unsigned long	reserved							:4;					// [14:11]			- Reserved
		unsigned long	sfocRampStep	  					:10;				// [24:15]			- Ramp-up frequency (speed) rate; [(N+1)*0.0244140625% of Max (system) speed] per second
		unsigned long	sfocFreqLmt  						:7;					// [31:25]			- Speed limit; (N+1)*0.78125% of Max (system) speed

	} b;
	SPIFrame	frame;

	testmode100spi_u(void)					{ init(0); }
	testmode100spi_u(unsigned long c)		{ init(c); }
	testmode100spi_u *init(unsigned long c)	{ frame.fields.content = c,	frame.fields._address = SPI_NVM_CFG_3; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }
	testmode100spi_u *clr(void)				{ frame.fields.content = 0; return this; }
	testmode100spi_u *reset(void)			{ return clr(); }

} testmode100spi;
typedef testmode100spi		spi_nvm_cfg_3;

//----------------------------------------------//
// spi_nvm_cfg_4
//----------------------------------------------//
 #define TMSPI_R101					0x10 + NVM_OFFSET
 #define SPI_NVM_CFG_4				TMSPI_R101
//----------------------------------------------//
typedef union testmode101spi_u
{
	struct bitField_s 
	{
		unsigned long	reserved							:3;					// [2:0]				- reserved
		unsigned long	cmdLossTimeout						:7;					// [9:3]				- Command loss feature timeout; (10 + 64.9625*N) ms
		unsigned long	sfocRdOLSpeedTh						:3;					// [12:10]				- Reverse Drive Open Loop Speed threshold; (N+1)*0.390625% of Max (system) speed
		unsigned long	sfocRdDcurrRef						:5;					// [17:13]				- Reverse Drive D current reference; (N+1)*3.125% of Max current
		unsigned long	FGgain			  					:10;				// [27:18]				- FG (Frequency Generation) Gain; FGpp=0: 0.00390625x(N+1); FGpp=1..7: 0.00390625x(N+1)x2/(FGpp + 1)
		unsigned long	FGpp								:3;					// [30:28]				- Number of pole pairs; (N+1)
		unsigned long	vregUvEn							:1;					// [31]					- Vreg undervoltage error enable; 0 - disabled, 1 - enabled

	} b;
	SPIFrame	frame;

	testmode101spi_u(void)					{ init(0); }
	testmode101spi_u(unsigned long c)		{ init(c); }
	testmode101spi_u *init(unsigned long c)	{ frame.fields.content = c,	frame.fields._address = SPI_NVM_CFG_4; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }
	testmode101spi_u *clr(void)				{ frame.fields.content = 0; return this; }
	testmode101spi_u *reset(void)			{ return clr(); }

} testmode101spi;
typedef testmode101spi		spi_nvm_cfg_4;

//----------------------------------------------//
// spi_nvm_cfg_5
//----------------------------------------------//
 #define TMSPI_R102					0x14 + NVM_OFFSET
 #define SPI_NVM_CFG_5				TMSPI_R102
//----------------------------------------------//
typedef union testmode102spi_u
{
	struct bitField_s 
	{
		unsigned long	sfocLs								:2;					// [11:0]				- Stator Inductance Constant, unitless
		unsigned long	sfocLsFl							:3;					// [15:12]				- Stator Inductance Constant FL (signed), 5+N
		unsigned long	sfocRupDcurrRef						:3;					// [20:16]				- Ramp-up D current reference; (N+1)*3.125% of Max current
		unsigned long	sfocDrvDcurrRef						:3;					// [24:21]				- Drive D current reference; -1x(Nx1.5625)% of Max current
		unsigned long	contFGLowTh		  					:2;					// [31:25]				- Continuous FG low electrical frequency threshold; (N+1) Hz

	} b;
	SPIFrame	frame;

	testmode102spi_u(void)					{ init(0); }
	testmode102spi_u(unsigned long c)		{ init(c); }
	testmode102spi_u *init(unsigned long c)	{ frame.fields.content = c,	frame.fields._address = SPI_NVM_CFG_5; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }
	testmode102spi_u *clr(void)				{ frame.fields.content = 0; return this; }
	testmode102spi_u *reset(void)			{ return clr(); }

} testmode102spi;
typedef testmode102spi		spi_nvm_cfg_5;

//----------------------------------------------//
// spi_nvm_cfg_6
//----------------------------------------------//
 #define TMSPI_R103					0x18 + NVM_OFFSET
 #define SPI_NVM_CFG_6				TMSPI_R103
//----------------------------------------------//
typedef union testmode103spi_u
{
	struct bitField_s 
	{
		unsigned long	sfocDcurrKp							:5;					// [4:0]				- D current PI Controller proportional gain (signed), 2^N
		unsigned long	sfocDcurrKi							:6;					// [10:5]				- D current PI Controller integral gain (signed), 2^N
		unsigned long	sfocQcurrKp		 					:5;					// [15:11]				- Q current PI Controller proportional gain (signed), 2^N
		unsigned long	sfocQcurrKi  						:6;					// [21:16]				- Q current PI Controller integral gain (signed), 2^N
		unsigned long	sfocPOthetaK		  				:6;					// [27:22]				- Position Observer Theta gain (signed), 2^N
		unsigned long	reserved  							:4;					// [31:28]				- reserved

	} b;
	SPIFrame	frame;

	testmode103spi_u(void)					{ init(0); }
	testmode103spi_u(unsigned long c)		{ init(c); }
	testmode103spi_u *init(unsigned long c)	{ frame.fields.content = c,	frame.fields._address = SPI_NVM_CFG_6; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }
	testmode103spi_u *clr(void)				{ frame.fields.content = 0; return this; }
	testmode103spi_u *reset(void)			{ return clr(); }

} testmode103spi;
typedef testmode103spi		spi_nvm_cfg_6;

//----------------------------------------------//
// spi_nvm_cfg_7
//----------------------------------------------//
 #define TMSPI_R104					0x1C + NVM_OFFSET
 #define SPI_NVM_CFG_7				TMSPI_R104
//----------------------------------------------//
typedef union testmode104spi_u
{
	struct bitField_s 
	{
		unsigned long	sfocPOfreqK							:6;					// [5:0]				- Position Observer Frequency gain (signed), 2^N
		unsigned long	sfocPOErrLmt						:3;					// [8:6]				- Position Observer Error Limit; 2^N
		unsigned long	sfocVarCtrlMode						:2;					// [10:9]				- Variable Control Mode (variable select): 
																				//							0- speed control, 
																				//							1- power control, 
																				//							2- torque control, 
																				//							3- reserved
		unsigned long	sfocVarKi							:6;					// [16:11]				- Variable Control (Speed/Power) integral gain (signed), 2^N
		unsigned long	sfocVarKp  							:5;					// [21:17]				- Variable Control (Speed/Power) proportional gain (signed), 2^N
		unsigned long	bemfCompN							:3;					// [24:22]				- Number of BEMF harmonic to be compensated
		unsigned long	bemfCompPhase						:6;					// [30:25]				- Phase shift of BEMF compensating component (signed), N*3.125% of system angle
		unsigned long	cmdLossEn							:1;					// [31]					- Command loss feature enable; 0- disabled, 1- enabled

	} b;
	SPIFrame	frame;

	testmode104spi_u(void)					{ init(0); }
	testmode104spi_u(unsigned long c)		{ init(c); }
	testmode104spi_u *init(unsigned long c)	{ frame.fields.content = c,	frame.fields._address = SPI_NVM_CFG_7; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }
	testmode104spi_u *clr(void)				{ frame.fields.content = 0; return this; }
	testmode104spi_u *reset(void)			{ return clr(); }

} testmode104spi;
typedef testmode104spi		spi_nvm_cfg_7;

//----------------------------------------------//
// spi_nvm_cfg_8
//----------------------------------------------//
 #define TMSPI_R105					0x20 + NVM_OFFSET
 #define SPI_NVM_CFG_8				TMSPI_R105
//----------------------------------------------//
typedef union testmode105spi_u
{
	struct bitField_s 
	{
		unsigned long	reserved							:5;					// [4:0]				- reserved
		unsigned long	sfocAlgnDQcurrKp					:4;					// [8:5]				- Align D/Q current PI Controller proportional gain (signed),2^N
		unsigned long	sfocAlgnDQcurrKi					:6;					// [14:9]				- Align D/Q current PI Controller integral gain (signed), 2^N
		unsigned long	sfocDrvCurrDrvLmt					:5;					// [19:15]				- Drive Q Current Limit; (N+1)*3.125% of Max current
		unsigned long	sfocCurrGenLmt  					:6;					// [25:20]				- Generator (regenerative brake) Q Current Limit; N*1.5625% of Max current
		unsigned long	sfocVbbLmt							:6;					// [31:26]				- Voltage limit; 100%+N*0.78125% of Nominal voltage

	} b;
	SPIFrame	frame;

	testmode105spi_u(void)					{ init(0); }
	testmode105spi_u(unsigned long c)		{ init(c); }
	testmode105spi_u *init(unsigned long c)	{ frame.fields.content = c,	frame.fields._address = SPI_NVM_CFG_8; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }
	testmode105spi_u *clr(void)				{ frame.fields.content = 0; return this; }
	testmode105spi_u *reset(void)			{ return clr(); }

} testmode105spi;
typedef testmode105spi		spi_nvm_cfg_8;

//----------------------------------------------//
// spi_nvm_cfg_9
//----------------------------------------------//
 #define TMSPI_R106					0x24 + NVM_OFFSET
 #define SPI_NVM_CFG_9				TMSPI_R106
//----------------------------------------------//
typedef union testmode106spi_u
{
	struct bitField_s 
	{
		unsigned long	sfocVbbLmtTh						:6;					// [5:0]				- Voltage limit threshold (below Voltage limit); (N+1)x0.78125% of Nominal voltage
		unsigned long	sfocPwrLmt							:6;					// [11:6]				- Power limit; Nx1.5625% of ((3/2)x((max Current) x 1.1547x(nominal Voltage)/2))
		unsigned long	sfocFreqLmtTh						:4;					// [15:12]				- Speed limit threshold (below Speed limit); (N+1)x3.125% of Speed limit
		unsigned long	sfocVarErrLmt						:5;					// [19:15]				- Variable Error Limit (Speed or Power); 2^N
		unsigned long	sfocACDCAlignType  					:1;					// [20]					- AC/DC Align Type: 0- DC Align, 1- AC Align
		unsigned long	bemfCompPhaseCorr					:6;					// [26:21]				- BEMF Harmonic Compensator Angle Correction (signed); Nx1.5625% of system angle/max system speed
		unsigned long	reserved							:5;					// [31:27]				- reserved

	} b;
	SPIFrame	frame;

	testmode106spi_u(void)					{ init(0); }
	testmode106spi_u(unsigned long c)		{ init(c); }
	testmode106spi_u *init(unsigned long c)	{ frame.fields.content = c,	frame.fields._address = SPI_NVM_CFG_9; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }
	testmode106spi_u *clr(void)				{ frame.fields.content = 0; return this; }
	testmode106spi_u *reset(void)			{ return clr(); }

} testmode106spi;
typedef testmode106spi		spi_nvm_cfg_9;

//----------------------------------------------//
// spi_nvm_cfg_10
//----------------------------------------------//
 #define TMSPI_R107					0x28 + NVM_OFFSET
 #define SPI_NVM_CFG_10				TMSPI_R107
//----------------------------------------------//
typedef union testmode107spi_u
{
	struct bitField_s 
	{
		unsigned long	sfocAlgnDcurrRef					:5;					// [4:0]				- Align D current reference; (N+1)*3.125% of Max current
		unsigned long	sfocAlgnTime						:6;					// [10:5]				- Align time; 2048*(N+1) VCL updates
		unsigned long	reserved							:5;					// [15:11]				- reserved
		unsigned long	dtcGain								:5;					// [20:16]				- Dead Time Compensation (DTC) gain
		unsigned long	dtcMaxTime	  						:7;					// [27:21]				- Dead Time Compensation (DTC) max compensation time, in unit of 6.25%
		unsigned long	sfocDwnCurrRateLimit				:4;					// [31:28]				- Down current rate limit, [2^(N+11) x 0.745u%] of Max current per VCL update

	} b;
	SPIFrame	frame;

	testmode107spi_u(void)					{ init(0); }
	testmode107spi_u(unsigned long c)		{ init(c); }
	testmode107spi_u *init(unsigned long c)	{ frame.fields.content = c,	frame.fields._address = SPI_NVM_CFG_10; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }
	testmode107spi_u *clr(void)				{ frame.fields.content = 0; return this; }
	testmode107spi_u *reset(void)			{ return clr(); }

} testmode107spi;
typedef testmode107spi		spi_nvm_cfg_10;

//----------------------------------------------//
// spi_nvm_cfg_11
//----------------------------------------------//
 #define TMSPI_R108					0x2C + NVM_OFFSET
 #define SPI_NVM_CFG_11				TMSPI_R108
//----------------------------------------------//
typedef union testmode108spi_u
{
	struct bitField_s 
	{
		unsigned long	msqCST								:8;					// [7:0]				- Meas Sequencer Current Measurement Settling Time, N*t_clk
		unsigned long	extCmdSrc							:2;					// [9:8]				- External Command Source; 
																				//						0- I2C, 
																				//						1- Vcmd, 
																				//						2- Duty Cycle(PWM), 
																				//						3- Frequency (SPD)
		unsigned long	reserved1							:1;					// [10]					- reserved
		unsigned long	AlignType							:1;					// [11]					- Align type; 0- Align, 1- IPD
		unsigned long	IPDFailAction  						:1;					// [12]					- IPD Fail action; 0- do Align, 1- start from 0 angle
		unsigned long	reserved2							:1;					// [13]					- reserved
		unsigned long	enFGfunc							:1;					// [14]					- Enable FG (Frequency Generation) functionality; 0- disabled,1- enabled
		unsigned long	pwmModMode							:1;					// [15]					- PWM Switching Pattern Configuration; 0- edge start with compensation, 1- edge start without compensation
		unsigned long	vbbNom		 						:8;					// [23:16]				- Nominal Vbb voltage; N*0.515625V
		unsigned long	SysTimerUpdateRate  				:3;					// [26:24]				- System Timer Update rate; N=0..5: 1055.9ms/2^(N*2), N=6..7: 1.0559ms
		unsigned long	FGStartType			  				:1;					// [27]					- FG Start type; 0- once FOC started, 1- after rotor synced
		unsigned long	reserved3			  				:1;					// [28]					- reserved
		unsigned long	catDur				  				:2;					// [30:29]				- Current Acquisition Time duration; 0 - 1/16Tpwm, 1 - 1/20Tpwm, 2 - 1/32Tpwm, 3 - 1/40Tpwm
		unsigned long	reserved4			  				:1;					// [31]					- reserved

	} b;
	SPIFrame	frame;

	testmode108spi_u(void)					{ init(0); }
	testmode108spi_u(unsigned long c)		{ init(c); }
	testmode108spi_u *init(unsigned long c)	{ frame.fields.content = c,	frame.fields._address = SPI_NVM_CFG_11; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }
	testmode108spi_u *clr(void)				{ frame.fields.content = 0; return this; }
	testmode108spi_u *reset(void)			{ return clr(); }

} testmode108spi;
typedef testmode108spi		spi_nvm_cfg_11;

//----------------------------------------------//
// spi_nvm_cfg_12
//----------------------------------------------//
 #define TMSPI_R109					0x30 + NVM_OFFSET
 #define SPI_NVM_CFG_12				TMSPI_R109
//----------------------------------------------//
typedef union testmode109spi_u
{
	struct bitField_s 
	{
		unsigned long	reserved								:2;					// [1:0]			
		unsigned long	bootstrapPrechargeThetaCorrectionEn		:1;					// [2]				Bootstrap pre-charge theta correction feature enable; 
																										//0- disabled, 
																										//1- enabled
		unsigned long	bootstrapPrechargeDriveRampupEn			:1;					// [3]				- Bootstrap pre-charge procedure performed before starting Ramp-up or Drive; 
																										//0- disabled, 
																										//1- enabled
		unsigned long	bootstrapPrechargeBrakeEn				:1;					// [4]				- Bootstrap pre-charge procedure performed before braking;
																										//0- disabled, 
																										//1- enabled
		unsigned long	brakeAtFaultEn  						:1;					// [5]				- Brake at fault enable; 
																										//0- disabled, 
																										//1- enabled
		unsigned long	startupPauseSel							:2;					// [7:6]			Brake/coast at power up enable; 
																										//0- disabled, 
																										//1- brake, 
																										//2-coast
		unsigned long	startupPauseDur							:3;					// [10:8]			- Brake/coast at power up duration; (N+1)x1024 ms
		unsigned long	roscExtDis								:1;					// [11]				- Disconnects external resistor from Base OSC block, and connects digital test/debug input buffer; typical application config 
																										//rosc_ext_dis=0 (enabled, Base RCO fully operational)
		unsigned long	ipupNFLTdis			 					:1;					// [12]				- Internal pull-up resistor on nFLT pin disable; 
																										//0- enabled, 
																										//1- disabled
		unsigned long	ipupFGdis		  						:1;					// [13]				- Internal pull-up resistor on FG pin disable;
																										//0- enabled, 
																										//1- disabled
		unsigned long	ipupPWMSPDdis		  					:1;					// [14]				- Internal pull-up resistor on PWM/SPD pin disable;
																										//0- enabled, 
																										//1- disabled
		unsigned long	ipupMOSIdis			  					:1;					// [15]				- Internal pull-up resistor on MOSI pin disable;
																										//0- enabled, 
																										//1- disabled
		unsigned long	ipupCSdis								:1;					// [16]				- Internal pull-up resistor on CS pin disable;
																										//0- enabled, 
																										//1- disabled
		unsigned long	reserved_2		 						:1;					// [17]				
		unsigned long	ovpTh			  						:2;					// [19:18]			- Over Voltage Protection threshold; 
																										//0- 19, 
																										//1- 28, 
																										//2- 32, 
																										//3- 36V
		unsigned long	ovpEnable			  					:1;					// [20]				- Over Voltage Protection enable:
																										//0- disabled, 
																										//1- enabled
		unsigned long	enPWMSPDFilt		  					:1;					// [21]				- PWM/SPD pin filter enable;
																										//0- disabled, 
																										//1- enabled
		unsigned long	ocpBlankTime							:2;					// [23:22]			- Over Current Protection VDS comparator blanking time; (N+1)*710ns
		unsigned long	ocpDebTime			 					:2;					// [25:24]			- Over Current Protection VDS comparator debounce time; 
																										//0- 10*t_clk, 
																										//1- 18*t_clk, 
																										//2- 25*t_clk, 
																										//3- 32*t_clk
		unsigned long	ocpEnable  								:1;					// [26]				- Over Current Protection enable: 
																										//0- disabled, 
																										//1- enabled
		unsigned long	uvsTh				  					:1;					// [27]				- Under Voltage Shutdown threshold; 
																										//0- 4.3V, 
																										//1- 7.2V
		unsigned long	uvsDisable  							:1;					// [28]				- Under Voltage Shutdown disable: 
																										//0- enabled, 
																										//1- disabled
		unsigned long	ovtDisable								:1;					// [29]				- Over Temperature Shutdown disable:
																										//0- enabled, 
																										//1- disabled
		unsigned long	noDriveTelemetryDis		 				:1;					// [30]				- Disable telemetry measurements when motor is not being driven:
																										//0- enabled, 
																										//1- disabled
		unsigned long	i2cResponseMode  						:1;					// [31]				- I2C Protocol Response Mode: 
																										//0 - in-frame, 
																										//1 - out-of-frame

	} b;
	SPIFrame	frame;

	testmode109spi_u(void)					{ init(0); }
	testmode109spi_u(unsigned long c)		{ init(c); }
	testmode109spi_u *init(unsigned long c)	{ frame.fields.content = c,	frame.fields._address = SPI_NVM_CFG_12; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }
	testmode109spi_u *clr(void)				{ frame.fields.content = 0; return this; }
	testmode109spi_u *reset(void)			{ return clr(); }

} testmode109spi;
typedef testmode109spi		spi_nvm_cfg_12;

//----------------------------------------------//
// spi_nvm_cfg_13
//----------------------------------------------//
 #define TMSPI_R110					0x34 + NVM_OFFSET
 #define SPI_NVM_CFG_13				TMSPI_R110
//----------------------------------------------//
typedef union testmode110spi_u
{
	struct bitField_s 
	{
		unsigned long	reserved							:17;				// [16:0]
		unsigned long	rotStallTooLowVbemfTh				:4;					// [20:17]				- Stall Detection BEMF Low threshold; (N+1)x0.78125% of [1.1547 x (Nominal voltage / 2) x (Iq / Max current)]
		unsigned long	rotStallDetCtrl						:3;					// [23:21]				- Rotor Stall Detection control (0th bit- Vq est, 1st bit- Freqest, 2nd bit- BEMF); 0- disabled, 1..7- combination of stall detection options
		unsigned long	reserved_2							:1;					// [24]
		unsigned long	rotStallBlankDur					:2;					// [26:25]				- Rotor stall blanking time duration, [(Rotor Synchronization timeout)/2^N]
		unsigned long	rotSyncTOut		  					:4;					// [30:27]				- Rotor Synchronization timeout, in amount of VCL updates, 2^(N+8)
		unsigned long	reserved_3							:1;					// [31]

	} b;
	SPIFrame	frame;

	testmode110spi_u(void)					{ init(0); }
	testmode110spi_u(unsigned long c)		{ init(c); }
	testmode110spi_u *init(unsigned long c)	{ frame.fields.content = c,	frame.fields._address = SPI_NVM_CFG_13; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }
	testmode110spi_u *clr(void)				{ frame.fields.content = 0; return this; }
	testmode110spi_u *reset(void)			{ return clr(); }

} testmode110spi;
typedef testmode110spi		spi_nvm_cfg_13;

//----------------------------------------------//
// spi_nvm_cfg_14
//----------------------------------------------//
 #define TMSPI_R111					0x38 + NVM_OFFSET
 #define SPI_NVM_CFG_14				TMSPI_R111
//----------------------------------------------//
typedef union testmode111spi_u
{
	struct bitField_s 
	{
		unsigned long	reserved							:2;					// [1:0]				- Reserved
		unsigned long	rotStallDetTimeTh					:4;					// [5:2]				- Rotor Stall Detection Time threshold, in amount of VCL updates, 2^(N+6)
		unsigned long	rotStallDetHighTh					:3;					// [8:6]				- Rotor Stall Detection Hight threshold; 100%+(N+1)*12.5%
		unsigned long	rotStallDetLowTh					:3;					// [11:9]				- Rotor Stall Detection Low threshold; (N+1)*12.5%
		unsigned long	ipdStg1RoundPause  					:4;					// [15:12]				- Rotor Stall Too Low Speed threshold; (N+1)*0.09765625% of Max (system) speed
		unsigned long	ipdStg2CSAGain						:16;				// [31:16]				- Customer EEPROM password, 16 bit; 0x0000, 0xFFFF - invalid password options (used to disable password protestion)

	} b;
	SPIFrame	frame;

	testmode111spi_u(void)					{ init(0); }
	testmode111spi_u(unsigned long c)		{ init(c); }
	testmode111spi_u *init(unsigned long c)	{ frame.fields.content = c,	frame.fields._address = SPI_NVM_CFG_14; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }
	testmode111spi_u *clr(void)				{ frame.fields.content = 0; return this; }
	testmode111spi_u *reset(void)			{ return clr(); }

} testmode111spi;
typedef testmode111spi		spi_nvm_cfg_14;

//----------------------------------------------//
// spi_nvm_cfg_15
//----------------------------------------------//
 #define TMSPI_R112					0x3C + NVM_OFFSET
 #define SPI_NVM_CFG_15				TMSPI_R112
//----------------------------------------------//
typedef union testmode112spi_u
{
	struct bitField_s 
	{
		unsigned long	sfocRs								:12;				// [11:0]				- Stator Resistance, unitless
		unsigned long	sfocRsFl							:3;					// [14:12]				- Stator Resistance FL (signed), 6+N
		unsigned long	reserved							:1;					// [15]					- Reserved
		unsigned long	sfocKe								:12;				// [27:16]				- Motor Electrical Constant, unitless
		unsigned long	sfocKeFl  							:3;					// [30:28]				- Motor Electrical Constant FL (signed), 8+N
		unsigned long	contFGStopBehavior  				:1;					// [31]					- Continuous FG stop option; 0- continue feature operation after motor stopped, 1- stop feature execution

	} b;
	SPIFrame	frame;

	testmode112spi_u(void)					{ init(0); }
	testmode112spi_u(unsigned long c)		{ init(c); }
	testmode112spi_u *init(unsigned long c)	{ frame.fields.content = c,	frame.fields._address = SPI_NVM_CFG_15; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }
	testmode112spi_u *clr(void)				{ frame.fields.content = 0; return this; }
	testmode112spi_u *reset(void)			{ return clr(); }

} testmode112spi;
typedef testmode112spi		spi_nvm_cfg_15;

//----------------------------------------------//
// spi_nvm_cfg_16
//----------------------------------------------//
 #define TMSPI_R113					0x40 + NVM_OFFSET
 #define SPI_NVM_CFG_16				TMSPI_R113
//----------------------------------------------//
typedef union testmode113spi_u
{
	struct bitField_s 
	{
		unsigned long	extCmdFilterTau						:3;					// [2:0]				- External Command Filter time constant; 0- disabled, 2^(14-N) samples
		unsigned long	rotDirInvert						:1;					// [3]					- Rotation Direction inversion: 0- no inversion, 1- inversion
		unsigned long	extCmdAverageEn						:1;					// [4]					- External Command Average enable; 0- disabled, 1- enabled
		unsigned long	statStartAdvanceAngle				:3;					// [7:5]				- Stationary Start Rotor Advance angle; N*5.625 degree
		unsigned long	sfocRampTime 						:9;					// [16:8]				- Ramp-up time; [40 + 256xN] VCL updates
		unsigned long	bootokFiltEnable					:1;					// [17]					- Enable 10us filter for bootstrap UV fault; 0- disabled, 1- enabled
		unsigned long	wndmlStartAdvanceAngle				:3;					// [20:18]				- Windmill Start Rotor Advance angle; N*5.625 degree
		unsigned long	alignStartAngle		 				:2;					// [22:21]				- Align Start Rotor angle; N*16.875 degree
		unsigned long	bootstrapPrechargeDuration  		:1;					// [23]					- Duration of Bootstrap pre-charge procedure performed before start from stationary position; 0 - 32us, 1 - 64us
		unsigned long	shI1comp		  					:8;					// [31:24]				- Single Shunt i1 current compensation; 2*N

	} b;
	SPIFrame	frame;

	testmode113spi_u(void)					{ init(0); }
	testmode113spi_u(unsigned long c)		{ init(c); }
	testmode113spi_u *init(unsigned long c)	{ frame.fields.content = c,	frame.fields._address = SPI_NVM_CFG_16; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }
	testmode113spi_u *clr(void)				{ frame.fields.content = 0; return this; }
	testmode113spi_u *reset(void)			{ return clr(); }

} testmode113spi;
typedef testmode113spi		spi_nvm_cfg_16;

//----------------------------------------------//
// spi_nvm_cfg_17
//----------------------------------------------//
 #define TMSPI_R114					0x44 + NVM_OFFSET
 #define SPI_NVM_CFG_17				TMSPI_R114
//----------------------------------------------//
typedef union testmode114spi_u
{
	struct bitField_s 
	{
		unsigned long	reserved							:2;					// [1:0]				- Reserved
		unsigned long	brakeInReverseType					:1;					// [2]					- Brake in Reverse type; 0- FOC Decelerate, 1- Brake
		unsigned long	brakeInWndmlAlwaysEn				:1;					// [3]					- Brake in Windmill Always enable; 0- disabled, 1- enabled
		unsigned long	brakeIfOffEn						:1;					// [4]					- Brake if Off enable; 0- disabled, 1- enabled
		unsigned long	brakeSeqLength  					:3;					// [7:5]				- Brake Sequence Length; 2^(N+1) - 1
		unsigned long	brakeFETPulseAmount					:3;					// [10:8]				- Brake by FET Pulses amount, 2^(N+1)
		unsigned long	brakeFETonDuration					:3;					// [13:11]				- Brake by FET On duration; (2^N)*10us
		unsigned long	brakeFEToffDuration					:2;					// [15:14]				- Brake by FET Off duration; N x brakeFETonDuration
		unsigned long	brakeFreqTooHighTh		 			:5;					// [20:16]				- Brake Frequency Too High threshold; (N+1)*3.125% of Max (system) speed
		unsigned long	brakeFreqTooHighCoastTime  			:3;					// [23:21]				- Brake Frequency Too High Coast time; 2^(N+1) of Sys- Timer interrupts
		unsigned long	reserved2			  				:2;					// [25:24]				- Reserved
		unsigned long	bemfCompAmplitude  					:6;					// [31:26]				- Amplitude of compensating component, N*0.390625% of Nominal voltage; Set to 0 to disable BEMF compensator

	} b;
	SPIFrame	frame;

	testmode114spi_u(void)					{ init(0); }
	testmode114spi_u(unsigned long c)		{ init(c); }
	testmode114spi_u *init(unsigned long c)	{ frame.fields.content = c,	frame.fields._address = SPI_NVM_CFG_17; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }
	testmode114spi_u *clr(void)				{ frame.fields.content = 0; return this; }
	testmode114spi_u *reset(void)			{ return clr(); }

} testmode114spi;
typedef testmode114spi		spi_nvm_cfg_17;

//----------------------------------------------//
// spi_nvm_cfg_18
//----------------------------------------------//
 #define TMSPI_R115					0x48 + NVM_OFFSET
 #define SPI_NVM_CFG_18				TMSPI_R115
//----------------------------------------------//
typedef union testmode115spi_u
{
	struct bitField_s 
	{
		unsigned long	stpdTh								:7;					// [6:0]				- Stopped threshold - below this speed level, rotor is considered stationary; (N+1)*0.0244140625% of Max (system)speed
		unsigned long	poOper								:3;					// [9:7]				- Position Observer operational - below this speed PO operates unreliably; (N+1)*0.1953125% of Max (system) speed
		unsigned long	defaultExtCmd						:6;					// [15:10]				- Default External Command value; N*1.5625% of Max Command
		unsigned long	cmdOnTh								:6;					// [21:16]				- Command On threshold; (N+1)*0.390625% of Max Command
		unsigned long	cmdOffTh  							:6;					// [27:22]				- Command Off threshold; N*0.390625% of Max Command
		unsigned long	sbyLPSEn							:1;					// [28]					- Standby Sleep (Low Power) enable
		unsigned long	sbyLPSTh							:2;					// [30:29]				- Standby Sleep Enter Time threshold; 2^(N+2) + 1 of Sys-Timer interrupts
		unsigned long	softOffBrakeEn						:1;					// [31]					- Soft Off Brake enable; 0- disabled, 1- enabled

	} b;
	SPIFrame	frame;

	testmode115spi_u(void)					{ init(0); }
	testmode115spi_u(unsigned long c)		{ init(c); }
	testmode115spi_u *init(unsigned long c)	{ frame.fields.content = c,	frame.fields._address = SPI_NVM_CFG_18; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }
	testmode115spi_u *clr(void)				{ frame.fields.content = 0; return this; }
	testmode115spi_u *reset(void)			{ return clr(); }

} testmode115spi;
typedef testmode115spi		spi_nvm_cfg_18;

//----------------------------------------------//
// spi_nvm_cfg_19
//----------------------------------------------//
 #define TMSPI_R116					0x4C + NVM_OFFSET
 #define SPI_NVM_CFG_19				TMSPI_R116
//----------------------------------------------//
typedef union testmode116spi_u
{
	struct bitField_s 
	{
		unsigned long	sfocDecelOLSpeedTh					:3;					// [2:0]				- Deceleration Open Loop Speed threshold; (N+1)*0.390625% of Max (system) speed
		unsigned long	softOffEn							:1;					// [3]					- Soft Off enable; 0- disabled, 1- enabled
		unsigned long	softOffFreqTh						:6;					// [9:4]				- Soft Off Freq threshold; (N+1)*0.1953125% of Max (system)speed
		unsigned long	pinDIRDeb							:2;					// [11:10]				- DIR Pin Debounce time: 0- 0ns, 1- 640ns, 2- 10us, 3- 100us
		unsigned long	reserved							:2;					// [13:12]				- Unused
		unsigned long	defaultNBRAKE	  					:1;					// [14]					- Default nBRAKE bit value (inverse); 0- no brake, 1- brake
		unsigned long	sfocDecelRate						:5;					// [19:15]				- Deceleration Rate; 0.0244140625% of Max (system) Speed over (N+1)*32 VCL updates
		unsigned long	sfocDecelOLDcurrRef					:5;					// [24:20]				- Deceleration Open Loop D current reference; (N+1)*3.125% of Max current
		unsigned long	sbyLPSanaTh							:5;					// [29:25]				- Standby Sleep Enter Vin voltage threshold; N*0.390625% of Vin_max
		unsigned long	sfocQuietStartEn		 			:1;					// [30]					- Enable quiet start: 0- disabled, 1- enabled
		unsigned long	sfocSoftStartEn  					:1;					// [31]					- Enable soft start: 0- disabled, 1- enabled

	} b;
	SPIFrame	frame;

	testmode116spi_u(void)					{ init(0); }
	testmode116spi_u(unsigned long c)		{ init(c); }
	testmode116spi_u *init(unsigned long c)	{ frame.fields.content = c,	frame.fields._address = SPI_NVM_CFG_19; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }
	testmode116spi_u *clr(void)				{ frame.fields.content = 0; return this; }
	testmode116spi_u *reset(void)			{ return clr(); }

} testmode116spi;
typedef testmode116spi		spi_nvm_cfg_19;

//----------------------------------------------//
// spi_nvm_cfg_20
//----------------------------------------------//
 #define TMSPI_R117					0x50 + NVM_OFFSET
 #define SPI_NVM_CFG_20				TMSPI_R117
//----------------------------------------------//
typedef union testmode117spi_u
{
	struct bitField_s 
	{
		unsigned long	reserved							:16;				// [15:0]				- 
		unsigned long	rotStartRetryTOut					:7;					// [22:16]				- Rotor Start Retry timeout; N+1 of SysTimer interrupts
		unsigned long	rotStartRetryMaxAttempts			:4;					// [26:23]				- Rotor Start Retry max attempts; 0- inifinite amount of attempts, 1..15- N attempts
		unsigned long	clkCompEnable						:1;					// [27]					- Clock compensation feature enable
		unsigned long	clkCompRef  						:4;					// [31:28]				- Clock compensation carrier frequency:		0- 100Hz, 
																				//																	1- 150Hz,
																				//																	2- 200Hz, 
																				//																	3- 250Hz, 
																				//																	4- 300Hz, 
																				//																	5- 350Hz, 
																				//																	6- 400Hz, 
																				//																	7- 450Hz, 
																				//																	8- 500Hz, 
																				//																	9- 550Hz, 
																				//																	10- 600Hz, 
																				//																	11- 650Hz, 
																				//																	12- 700Hz, 
																				//																	13- 750Hz, 
																				//																	14- 800Hz, 
																				//																	15- 1000Hz
	} b;
	SPIFrame	frame;

	testmode117spi_u(void)					{ init(0); }
	testmode117spi_u(unsigned long c)		{ init(c); }
	testmode117spi_u *init(unsigned long c)	{ frame.fields.content = c,	frame.fields._address = SPI_NVM_CFG_20; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }
	testmode117spi_u *clr(void)				{ frame.fields.content = 0; return this; }
	testmode117spi_u *reset(void)			{ return clr(); }

} testmode117spi;
typedef testmode117spi		spi_nvm_cfg_20;

//----------------------------------------------//
// spi_nvm_cfg_21
//----------------------------------------------//
 #define TMSPI_R118					0x54 + NVM_OFFSET
 #define SPI_NVM_CFG_21				TMSPI_R118
//----------------------------------------------//
typedef union testmode118spi_u
{
	struct bitField_s 
	{
		unsigned long	reserved							:13;				// [12:0]				- Reserved
		unsigned long	sfocStartCurrLmt					:5;					// [17:13]				- Phase current limit at the transition to close loop; (N+1)*3.125% of Max current
		unsigned long	sfocSoftStartTime					:3;					// [20:18]				- Soft start time; 256*(N+1) VCL updates
		unsigned long	sfocQuietStartTime					:3;					// [23:21]				- Quiet start (OL->CL transition) duration; 512*(N+1) VCL updates
		unsigned long	sfocDrvCurrRateLmt 					:4;					// [27:24]				- Current rate limit in Drive mode, [2^(N+11) x 0.745u%] of Max current per VCL update
		unsigned long	sfocGenCurrRateLmt					:4;					// [31:28]				- Current rate limit in Generator mode, [2^(N+11) x 0.745u%] of Max current per VCL update

	} b;
	SPIFrame	frame;

	testmode118spi_u(void)					{ init(0); }
	testmode118spi_u(unsigned long c)		{ init(c); }
	testmode118spi_u *init(unsigned long c)	{ frame.fields.content = c,	frame.fields._address = SPI_NVM_CFG_21; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }
	testmode118spi_u *clr(void)				{ frame.fields.content = 0; return this; }
	testmode118spi_u *reset(void)			{ return clr(); }

} testmode118spi;
typedef testmode118spi		spi_nvm_cfg_21;

//----------------------------------------------//
// spi_nvm_cfg_22
//----------------------------------------------//
 #define TMSPI_R119					0x58 + NVM_OFFSET
 #define SPI_NVM_CFG_22				TMSPI_R119
//----------------------------------------------//
typedef union testmode119spi_u
{
	struct bitField_s 
	{
		unsigned long	ucc_x0								:16;				// [15:0]				- UCC: X point 0
		unsigned long	ucc_x1  							:16;				// [31:16]				- UCC: X point 1

	} b;
	SPIFrame	frame;

	testmode119spi_u(void)					{ init(0); }
	testmode119spi_u(unsigned long c)		{ init(c); }
	testmode119spi_u *init(unsigned long c)	{ frame.fields.content = c,	frame.fields._address = SPI_NVM_CFG_22; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }
	testmode119spi_u *clr(void)				{ frame.fields.content = 0; return this; }
	testmode119spi_u *reset(void)			{ return clr(); }

} testmode119spi;
typedef testmode119spi		spi_nvm_cfg_22;

//----------------------------------------------//
// spi_nvm_cfg_23
//----------------------------------------------//
 #define TMSPI_R120					0x5C + NVM_OFFSET
 #define SPI_NVM_CFG_23				TMSPI_R120
//----------------------------------------------//
typedef union testmode120spi_u
{
	struct bitField_s 
	{
		unsigned long	ucc_x2								:16;				// [15:0]				- UCC: X point 2
		unsigned long	ucc_x3  							:16;				// [31:16]				- UCC: X point 3

	} b;
	SPIFrame	frame;

	testmode120spi_u(void)					{ init(0); }
	testmode120spi_u(unsigned long c)		{ init(c); }
	testmode120spi_u *init(unsigned long c)	{ frame.fields.content = c,	frame.fields._address = SPI_NVM_CFG_23; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }
	testmode120spi_u *clr(void)				{ frame.fields.content = 0; return this; }
	testmode120spi_u *reset(void)			{ return clr(); }

} testmode120spi;
typedef testmode120spi		spi_nvm_cfg_23;

//----------------------------------------------//
// spi_nvm_cfg_24
//----------------------------------------------//
 #define TMSPI_R121					0x60 + NVM_OFFSET
 #define SPI_NVM_CFG_24				TMSPI_R121
//----------------------------------------------//
typedef union testmode121spi_u
{
	struct bitField_s 
	{
		unsigned long	ucc_x4								:16;				// [15:0]				- UCC: X point 4
		unsigned long	ucc_x5  							:16;				// [31:16]				- UCC: X point 5

	} b;
	SPIFrame	frame;

	testmode121spi_u(void)					{ init(0); }
	testmode121spi_u(unsigned long c)		{ init(c); }
	testmode121spi_u *init(unsigned long c)	{ frame.fields.content = c,	frame.fields._address = SPI_NVM_CFG_24; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }
	testmode121spi_u *clr(void)				{ frame.fields.content = 0; return this; }
	testmode121spi_u *reset(void)			{ return clr(); }

} testmode121spi;
typedef testmode121spi		spi_nvm_cfg_24;

//----------------------------------------------//
// spi_nvm_cfg_25
//----------------------------------------------//
 #define TMSPI_R122					0x64 + NVM_OFFSET
 #define SPI_NVM_CFG_25				TMSPI_R122
//----------------------------------------------//
typedef union testmode122spi_u
{
	struct bitField_s 
	{
		unsigned long	ucc_x6								:16;				// [15:0]				- UCC: X point 6
		unsigned long	ucc_x7  							:16;				// [31:16]				- UCC: X point 7

	} b;
	SPIFrame	frame;

	testmode122spi_u(void)					{ init(0); }
	testmode122spi_u(unsigned long c)		{ init(c); }
	testmode122spi_u *init(unsigned long c)	{ frame.fields.content = c,	frame.fields._address = SPI_NVM_CFG_25; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }
	testmode122spi_u *clr(void)				{ frame.fields.content = 0; return this; }
	testmode122spi_u *reset(void)			{ return clr(); }

} testmode122spi;
typedef testmode122spi		spi_nvm_cfg_25;

//----------------------------------------------//
// spi_nvm_cfg_26
//----------------------------------------------//
 #define TMSPI_R123					0x68 + NVM_OFFSET
 #define SPI_NVM_CFG_26				TMSPI_R123
//----------------------------------------------//
typedef union testmode123spi_u
{
	struct bitField_s 
	{
		unsigned long	ucc_x8								:16;				// [15:0]				- UCC: X point 8
		unsigned long	ucc_x9  							:16;				// [31:16]				- UCC: X point 9

	} b;
	SPIFrame	frame;

	testmode123spi_u(void)					{ init(0); }
	testmode123spi_u(unsigned long c)		{ init(c); }
	testmode123spi_u *init(unsigned long c)	{ frame.fields.content = c,	frame.fields._address = SPI_NVM_CFG_26; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }
	testmode123spi_u *clr(void)				{ frame.fields.content = 0; return this; }
	testmode123spi_u *reset(void)			{ return clr(); }

} testmode123spi;
typedef testmode123spi		spi_nvm_cfg_26;

//----------------------------------------------//
// spi_nvm_cfg_27
//----------------------------------------------//
 #define TMSPI_R124					0x6C + NVM_OFFSET
 #define SPI_NVM_CFG_27				TMSPI_R124
//----------------------------------------------//
typedef union testmode124spi_u
{
	struct bitField_s 
	{
		unsigned long	ucc_y0								:16;				// [15:0]				- UCC: Y point 0
		unsigned long	ucc_y1  							:16;				// [31:16]				- UCC: Y point 1

	} b;
	SPIFrame	frame;

	testmode124spi_u(void)					{ init(0); }
	testmode124spi_u(unsigned long c)		{ init(c); }
	testmode124spi_u *init(unsigned long c)	{ frame.fields.content = c,	frame.fields._address = SPI_NVM_CFG_27; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }
	testmode124spi_u *clr(void)				{ frame.fields.content = 0; return this; }
	testmode124spi_u *reset(void)			{ return clr(); }

} testmode124spi;
typedef testmode124spi		spi_nvm_cfg_27;

//----------------------------------------------//
// spi_nvm_cfg_28
//----------------------------------------------//
 #define TMSPI_R125					0x70 + NVM_OFFSET
 #define SPI_NVM_CFG_28				TMSPI_R125
//----------------------------------------------//
typedef union testmode125spi_u
{
	struct bitField_s 
	{
		unsigned long	ucc_y2								:16;				// [15:0]				- UCC: Y point 2
		unsigned long	ucc_y3  							:16;				// [31:16]				- UCC: Y point 3

	} b;
	SPIFrame	frame;

	testmode125spi_u(void)					{ init(0); }
	testmode125spi_u(unsigned long c)		{ init(c); }
	testmode125spi_u *init(unsigned long c)	{ frame.fields.content = c,	frame.fields._address = SPI_NVM_CFG_28; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }
	testmode125spi_u *clr(void)				{ frame.fields.content = 0; return this; }
	testmode125spi_u *reset(void)			{ return clr(); }

} testmode125spi;
typedef testmode125spi		spi_nvm_cfg_28;

//----------------------------------------------//
// spi_nvm_cfg_29
//----------------------------------------------//
 #define TMSPI_R126					0x74 + NVM_OFFSET
 #define SPI_NVM_CFG_29				TMSPI_R126
//----------------------------------------------//
typedef union testmode126spi_u
{
	struct bitField_s 
	{
		unsigned long	ucc_y4								:16;				// [15:0]				- UCC: Y point 4
		unsigned long	ucc_y5  							:16;				// [31:16]				- UCC: Y point 5

	} b;
	SPIFrame	frame;

	testmode126spi_u(void)					{ init(0); }
	testmode126spi_u(unsigned long c)		{ init(c); }
	testmode126spi_u *init(unsigned long c)	{ frame.fields.content = c,	frame.fields._address = SPI_NVM_CFG_29; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }
	testmode126spi_u *clr(void)				{ frame.fields.content = 0; return this; }
	testmode126spi_u *reset(void)			{ return clr(); }

} testmode126spi;
typedef testmode126spi		spi_nvm_cfg_29;

//----------------------------------------------//
// spi_nvm_cfg_30
//----------------------------------------------//
 #define TMSPI_R127					0x78 + NVM_OFFSET
 #define SPI_NVM_CFG_30				TMSPI_R127
//----------------------------------------------//
typedef union testmode127spi_u
{
	struct bitField_s 
	{
		unsigned long	ucc_y6								:16;				// [15:0]				- UCC: Y point 6
		unsigned long	ucc_y7  							:16;				// [31:16]				- UCC: Y point 7

	} b;
	SPIFrame	frame;

	testmode127spi_u(void)					{ init(0); }
	testmode127spi_u(unsigned long c)		{ init(c); }
	testmode127spi_u *init(unsigned long c)	{ frame.fields.content = c,	frame.fields._address = SPI_NVM_CFG_30; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }
	testmode127spi_u *clr(void)				{ frame.fields.content = 0; return this; }
	testmode127spi_u *reset(void)			{ return clr(); }

} testmode127spi;
typedef testmode127spi		spi_nvm_cfg_30;

//----------------------------------------------//
// spi_nvm_cfg_31
//----------------------------------------------//
 #define TMSPI_R128					0x7C + NVM_OFFSET
 #define SPI_NVM_CFG_31				TMSPI_R128
//----------------------------------------------//
typedef union testmode128spi_u
{
	struct bitField_s 
	{
		unsigned long	ucc_y8								:16;				// [15:0]				- UCC: Y point 8
		unsigned long	ucc_y9  							:16;				// [31:16]				- UCC: Y point 9

	} b;
	SPIFrame	frame;

	testmode128spi_u(void)					{ init(0); }
	testmode128spi_u(unsigned long c)		{ init(c); }
	testmode128spi_u *init(unsigned long c)	{ frame.fields.content = c,	frame.fields._address = SPI_NVM_CFG_31; frame.fields._nodeAddress = SPI_NODE_ADDRESS; return this; }
	testmode128spi_u *clr(void)				{ frame.fields.content = 0; return this; }
	testmode128spi_u *reset(void)			{ return clr(); }

} testmode128spi;
typedef testmode128spi		spi_nvm_cfg_31;


class CTestmodeRegs_SPI
{
public:
	CTestmodeRegs_SPI()	{ init(); }
   ~CTestmodeRegs_SPI()	{ init(); }

	__int64 readShadow( int address )
	{
		switch( address )
		{
			case TMSPI_R0:		return spi_ee1_status.frame.w;
			case TMSPI_R1:		return spi_ee1_ctrl.frame.w;
			case TMSPI_R2:		return spi_hw_password_status.frame.w;
			case TMSPI_R3:		return spi_hw_revision.frame.w;
			case TMSPI_R4:		return spi_trim_cfg0.frame.w;
			case TMSPI_R5:		return spi_trim_cfg1.frame.w;
			case TMSPI_R6:		return spi_dig_cfg.frame.w;
			case TMSPI_R7:		return spi_device_cfg.frame.w;
			case TMSPI_R8:		return spi_sine_ctrl.frame.w;
			case TMSPI_R9:		return spi_pwm_dt_cfg.frame.w;
			case TMSPI_R10:		return spi_pwm_period_cfg.frame.w;
			case TMSPI_R11:		return spi_pwm_cfg.frame.w;
			case TMSPI_R12:		return spi_pwm_ph_ctrl.frame.w;
			case TMSPI_R13:		return spi_pwm_del_c_ctrl.frame.w;
			case TMSPI_R14:		return spi_pwm_del_b_ctrl.frame.w;
			case TMSPI_R15:		return spi_pwm_del_a_ctrl.frame.w;
			case TMSPI_R16:		return spi_pwm_comp1a.frame.w;
			case TMSPI_R17:		return spi_pwm_comp2a.frame.w;
			case TMSPI_R18:		return spi_pwm_comp1b.frame.w;
			case TMSPI_R19:		return spi_pwm_comp2b.frame.w;
			case TMSPI_R20:		return spi_pwm_comp1c.frame.w;
			case TMSPI_R21:		return spi_pwm_comp2c.frame.w;
			case TMSPI_R22:		return spi_msg_cfg.frame.w;
			case TMSPI_R23:		return spi_msq_amcs_ctrl.frame.w;
			case TMSPI_R24:		return spi_msq_cmdr0.frame.w;
			case TMSPI_R25:		return spi_msq_cmdr1.frame.w;
			case TMSPI_R26:		return spi_msq_vbb.frame.w;
			case TMSPI_R27:		return spi_msq_vcmd.frame.w;
			case TMSPI_R28:		return spi_msq_vtemp.frame.w;
			case TMSPI_R29:		return spi_msq_vntc.frame.w;
			case TMSPI_R30:		return spi_msq_vos.frame.w;
			case TMSPI_R31:		return spi_irqm_cpu_it_pend.frame.w;
			case TMSPI_R32:		return spi_irqm_pdsp_it_pend.frame.w;
			case TMSPI_R33:		return spi_irqm_cpu_it_en.frame.w;
			case TMSPI_R34:		return spi_irqm_cpu_it_en_set.frame.w;
			case TMSPI_R35:		return spi_irqm_cpu_it_en_clr.frame.w;
			case TMSPI_R36:		return spi_irqm_pdsp_it_en.frame.w;
			case TMSPI_R37:		return spi_irqm_it_req.frame.w;
			case TMSPI_R38:		return spi_ftm_ft_status.frame.w;
			case TMSPI_R39:		return spi_ftm_ft_en.frame.w;
			case TMSPI_R40:		return spi_fg_nflt_ctrl.frame.w;
			case TMSPI_R41:		return spi_code_patch_addr.frame.w;
			case TMSPI_R42:		return spi_code_patch_data.frame.w;
			case TMSPI_R43:		return spi_adc_cfg.frame.w;
			case TMSPI_R44:		return spi_adc_ctrl.frame.w;
			case TMSPI_R45:		return spi_adc_result.frame.w;
			case TMSPI_R46:		return spi_per_enable.frame.w;
			case TMSPI_R47:		return spi_per_enable_set.frame.w;
			case TMSPI_R48:		return spi_per_enable_clr.frame.w;
			case TMSPI_R49:		return spi_pin_ctrl.frame.w;
			case TMSPI_R50:		return spi_system_ctrl.frame.w;
			case TMSPI_R51:		return spi_watchdog_ctrl.frame.w;
			case TMSPI_R52:		return spi_sys_status.frame.w;
			case TMSPI_R53:		return spi_ana_cfg.frame.w;
			case TMSPI_R54:		return spi_sys_timer_cfg.frame.w;
			case TMSPI_R55:		return spi_sys_timer.frame.w;
			case TMSPI_R56:		return spi_ipd_ctrl0.frame.w;
			case TMSPI_R57:		return spi_ipd_status0.frame.w;
			case TMSPI_R58:		return spi_bemf_ctrl.frame.w;
			case TMSPI_R59:		return spi_bemf_mux.frame.w;
			case TMSPI_R60:		return spi_bemf_status0.frame.w;
			case TMSPI_R61:		return spi_vds_cfg.frame.w;
			case TMSPI_R62:		return spi_sag_cfg.frame.w;
			case TMSPI_R63:		return spi_ee_timing.frame.w;
			case TMSPI_R64:		return spi_ee0_status.frame.w;
			case TMSPI_R65:		return spi_ee0_ctrl.frame.w;
			case TMSPI_R66:		return spi_ana_test0.frame.w;
			case TMSPI_R67:		return spi_ana_test1.frame.w;
			case TMSPI_R68:		return spi_ana_test2.frame.w;
			case TMSPI_R69:		return spi_ana_test3.frame.w;
			case TMSPI_R70:		return spi_dft_dmux_in.frame.w;
			case TMSPI_R71:		return spi_dft_ctrl0.frame.w;
			case TMSPI_R72:		return spi_dft_dmux.frame.w;
			case TMSPI_R73:		return spi_dft_ee_cfg.frame.w;
			case TMSPI_R74:		return spi_dft_ee0_bist.frame.w;
			case TMSPI_R75:		return spi_dft_ee0_bist_data.frame.w;
			case TMSPI_R76:		return spi_dft_ee1_bist.frame.w;
			case TMSPI_R77:		return spi_dft_ee1_bist_data.frame.w;
			case TMSPI_R78:		return spi_clkm_ctrl.frame.w;
			case TMSPI_R79:		return spi_timer_cfg.frame.w;
			case TMSPI_R80:		return spi_timer_txx_mux_src.frame.w;
			case TMSPI_R81:		return spi_timer_txx_pwm_mux_src.frame.w;
			case TMSPI_R82:		return spi_timer_txx_match.frame.w;
			case TMSPI_R83:		return spi_timer_status.frame.w;
			case TMSPI_R84:		return spi_timer_cnt.frame.w;
			case TMSPI_R85:		return spi_timer_cnt_buf.frame.w;
			case TMSPI_R86:		return spi_stimer0_cfg.frame.w;
			case TMSPI_R87:		return spi_i2c_cfg.frame.w;
			case TMSPI_R88:		return spi_i2c_ctrl.frame.w;
			case TMSPI_R89:		return spi_i2c_status.frame.w;
			case TMSPI_R90:		return spi_extpwm_cfg.frame.w;
			case TMSPI_R91:		return spi_extpwm_min_period.frame.w;
			case TMSPI_R92:		return spi_extpwm_max_period.frame.w;
			case TMSPI_R93:		return spi_extpwm_demod_width.frame.w;
			case TMSPI_R94:		return spi_extpwm_demod_period.frame.w;
			case TMSPI_R95:		return spi_extpwm_demod_extra.frame.w;
			case TMSPI_R96:		return spi_extpwm_status.frame.w;
			case TMSPI_R97:		return spi_nvm_cfg_0.frame.w;
			case TMSPI_R98:		return spi_nvm_cfg_1.frame.w;
			case TMSPI_R99:		return spi_nvm_cfg_2.frame.w;
			case TMSPI_R100:	return spi_nvm_cfg_3.frame.w;
			case TMSPI_R101:	return spi_nvm_cfg_4.frame.w;
			case TMSPI_R102:	return spi_nvm_cfg_5.frame.w;
			case TMSPI_R103:	return spi_nvm_cfg_6.frame.w;
			case TMSPI_R104:	return spi_nvm_cfg_7.frame.w;
			case TMSPI_R105:	return spi_nvm_cfg_8.frame.w;
			case TMSPI_R106:	return spi_nvm_cfg_9.frame.w;
			case TMSPI_R107:	return spi_nvm_cfg_10.frame.w;
			case TMSPI_R108:	return spi_nvm_cfg_11.frame.w;
			case TMSPI_R109:	return spi_nvm_cfg_12.frame.w;
			case TMSPI_R110:	return spi_nvm_cfg_13.frame.w;
			case TMSPI_R111:	return spi_nvm_cfg_14.frame.w;
			case TMSPI_R112:	return spi_nvm_cfg_15.frame.w;
			case TMSPI_R113:	return spi_nvm_cfg_16.frame.w;
			case TMSPI_R114:	return spi_nvm_cfg_17.frame.w;
			case TMSPI_R115:	return spi_nvm_cfg_18.frame.w;
			case TMSPI_R116:	return spi_nvm_cfg_19.frame.w;
			case TMSPI_R117:	return spi_nvm_cfg_20.frame.w;
			case TMSPI_R118:	return spi_nvm_cfg_21.frame.w;
			case TMSPI_R119:	return spi_nvm_cfg_22.frame.w;
			case TMSPI_R120:	return spi_nvm_cfg_23.frame.w;
			case TMSPI_R121:	return spi_nvm_cfg_24.frame.w;
			case TMSPI_R122:	return spi_nvm_cfg_25.frame.w;
			case TMSPI_R123:	return spi_nvm_cfg_26.frame.w;
			case TMSPI_R124:	return spi_nvm_cfg_27.frame.w;
			case TMSPI_R125:	return spi_nvm_cfg_28.frame.w;
			case TMSPI_R126:	return spi_nvm_cfg_29.frame.w;
			case TMSPI_R127:	return spi_nvm_cfg_30.frame.w;
			case TMSPI_R128:	return spi_nvm_cfg_31.frame.w;
		}
		return NULL;
	}

	CTestmodeRegs_SPI *init(void) 					// clear the shadow memory for the registers; init addresses
	{
		spi_ee1_status.init(0);				
		spi_ee1_ctrl.init(0);				
		spi_hw_password_status.init(0);				
		spi_hw_revision.init(0);
		spi_trim_cfg0.init(0);
		spi_trim_cfg1.init(0);
		spi_dig_cfg.init(0);
		spi_device_cfg.init(0);
		spi_sine_ctrl.init(0);
		spi_pwm_dt_cfg.init(0);
		spi_pwm_period_cfg.init(0);
		spi_pwm_cfg.init(0);
		spi_pwm_ph_ctrl.init(0);
		spi_pwm_del_c_ctrl.init(0);
		spi_pwm_del_b_ctrl.init(0);
		spi_pwm_del_a_ctrl.init(0);
		spi_pwm_comp1a.init(0);
		spi_pwm_comp2a.init(0);
		spi_pwm_comp1b.init(0);
		spi_pwm_comp2b.init(0);
		spi_pwm_comp1c.init(0);
		spi_pwm_comp2c.init(0);
		spi_msg_cfg.init(0);
		spi_msq_amcs_ctrl.init(0);
		spi_msq_cmdr0.init(0);
		spi_msq_cmdr1.init(0);
		spi_msq_vbb.init(0);
		spi_msq_vcmd.init(0);
		spi_msq_vtemp.init(0);
		spi_msq_vntc.init(0);
		spi_msq_vos.init(0);
		spi_irqm_cpu_it_pend.init(0);
		spi_irqm_pdsp_it_pend.init(0);
		spi_irqm_cpu_it_en.init(0);
		spi_irqm_cpu_it_en_set.init(0);
		spi_irqm_cpu_it_en_clr.init(0);
		spi_irqm_pdsp_it_en.init(0);
		spi_irqm_it_req.init(0);
		spi_ftm_ft_status.init(0);
		spi_ftm_ft_en.init(0);
		spi_fg_nflt_ctrl.init(0);
		spi_code_patch_addr.init(0);
		spi_code_patch_data.init(0);
		spi_adc_cfg.init(0);
		spi_adc_ctrl.init(0);
		spi_adc_result.init(0);
		spi_per_enable.init(0);
		spi_per_enable_set.init(0);
		spi_per_enable_clr.init(0);
		spi_pin_ctrl.init(0);
		spi_system_ctrl.init(0);
		spi_watchdog_ctrl.init(0);
		spi_sys_status.init(0);
		spi_ana_cfg.init(0);
		spi_sys_timer_cfg.init(0);
		spi_sys_timer.init(0);
		spi_ipd_ctrl0.init(0);
		spi_ipd_status0.init(0);
		spi_bemf_ctrl.init(0);
		spi_bemf_mux.init(0);
		spi_bemf_status0.init(0);
		spi_vds_cfg.init(0);
		spi_sag_cfg.init(0);
		spi_ee_timing.init(0);
		spi_ee0_status.init(0);
		spi_ee0_ctrl.init(0);
		spi_ana_test0.init(0);
		spi_ana_test1.init(0);
		spi_ana_test2.init(0);
		spi_ana_test3.init(0);
		spi_dft_dmux_in.init(0);
		spi_dft_ctrl0.init(0);
		spi_dft_dmux.init(0);
		spi_dft_ee_cfg.init(0);
		spi_dft_ee0_bist.init(0);
		spi_dft_ee0_bist_data.init(0);
		spi_dft_ee1_bist.init(0);
		spi_dft_ee1_bist_data.init(0);
		spi_clkm_ctrl.init(0);
		spi_timer_cfg.init(0);
		spi_timer_txx_mux_src.init(0);
		spi_timer_txx_pwm_mux_src.init(0);
		spi_timer_txx_match.init(0);
		spi_timer_status.init(0);
		spi_timer_cnt.init(0);
		spi_timer_cnt_buf.init(0);
		spi_stimer0_cfg.init(0);
		spi_i2c_cfg.init(0);
		spi_i2c_ctrl.init(0);
		spi_i2c_status.init(0);
		spi_extpwm_cfg.init(0);
		spi_extpwm_min_period.init(0);
		spi_extpwm_max_period.init(0);
		spi_extpwm_demod_width.init(0);
		spi_extpwm_demod_period.init(0);
		spi_extpwm_demod_extra.init(0);
		spi_extpwm_status.init(0);
		spi_nvm_cfg_0.init(0);
		spi_nvm_cfg_1.init(0);
		spi_nvm_cfg_2.init(0);
		spi_nvm_cfg_3.init(0);
		spi_nvm_cfg_4.init(0);
		spi_nvm_cfg_5.init(0);
		spi_nvm_cfg_6.init(0);
		spi_nvm_cfg_7.init(0);
		spi_nvm_cfg_8.init(0);
		spi_nvm_cfg_9.init(0);
		spi_nvm_cfg_10.init(0);
		spi_nvm_cfg_11.init(0);
		spi_nvm_cfg_12.init(0);
		spi_nvm_cfg_13.init(0);
		spi_nvm_cfg_14.init(0);
		spi_nvm_cfg_15.init(0);
		spi_nvm_cfg_16.init(0);
		spi_nvm_cfg_17.init(0);
		spi_nvm_cfg_18.init(0);
		spi_nvm_cfg_19.init(0);
		spi_nvm_cfg_20.init(0);
		spi_nvm_cfg_21.init(0);
		spi_nvm_cfg_22.init(0);
		spi_nvm_cfg_23.init(0);
		spi_nvm_cfg_24.init(0);
		spi_nvm_cfg_25.init(0);
		spi_nvm_cfg_26.init(0);
		spi_nvm_cfg_27.init(0);
		spi_nvm_cfg_28.init(0);
		spi_nvm_cfg_29.init(0);
		spi_nvm_cfg_30.init(0);
		spi_nvm_cfg_31.init(0);

		return this;
	}

	CTestmodeRegs_SPI *clr(void) 					// clear the content in the shadow memory
	{
		spi_ee1_status.clr();							
		spi_ee1_ctrl.clr();							
		spi_hw_password_status.clr();							
		spi_hw_revision.clr();
		spi_trim_cfg0.clr();
		spi_trim_cfg1.clr();
		spi_dig_cfg.clr();
		spi_device_cfg.clr();
		spi_sine_ctrl.clr();
		spi_pwm_dt_cfg.clr();
		spi_pwm_period_cfg.clr();
		spi_pwm_cfg.clr();
		spi_pwm_ph_ctrl.clr();
		spi_pwm_del_c_ctrl.clr();
		spi_pwm_del_b_ctrl.clr();
		spi_pwm_del_a_ctrl.clr();
		spi_pwm_comp1a.clr();
		spi_pwm_comp2a.clr();
		spi_pwm_comp1b.clr();
		spi_pwm_comp2b.clr();
		spi_pwm_comp1c.clr();
		spi_pwm_comp2c.clr();
		spi_msg_cfg.clr();
		spi_msq_amcs_ctrl.clr();
		spi_msq_cmdr0.clr();
		spi_msq_cmdr1.clr();
		spi_msq_vbb.clr();
		spi_msq_vcmd.clr();
		spi_msq_vtemp.clr();
		spi_msq_vntc.clr();
		spi_msq_vos.clr();
		spi_irqm_cpu_it_pend.clr();
		spi_irqm_pdsp_it_pend.clr();
		spi_irqm_cpu_it_en.clr();
		spi_irqm_cpu_it_en_set.clr();
		spi_irqm_cpu_it_en_clr.clr();
		spi_irqm_pdsp_it_en.clr();
		spi_irqm_it_req.clr();
		spi_ftm_ft_status.clr();
		spi_ftm_ft_en.clr();
		spi_fg_nflt_ctrl.clr();
		spi_code_patch_addr.clr();
		spi_code_patch_data.clr();
		spi_adc_cfg.clr();
		spi_adc_ctrl.clr();
		spi_adc_result.clr();
		spi_per_enable.clr();
		spi_per_enable_set.clr();
		spi_per_enable_clr.clr();
		spi_pin_ctrl.clr();
		spi_system_ctrl.clr();
		spi_watchdog_ctrl.clr();
		spi_sys_status.clr();
		spi_ana_cfg.clr();
		spi_sys_timer_cfg.clr();
		spi_sys_timer.clr();
		spi_ipd_ctrl0.clr();
		spi_ipd_status0.clr();
		spi_bemf_ctrl.clr();
		spi_bemf_mux.clr();
		spi_bemf_status0.clr();
		spi_vds_cfg.clr();
		spi_sag_cfg.clr();
		spi_ee_timing.clr();
		spi_ee0_status.clr();
		spi_ee0_ctrl.clr();
		spi_ana_test0.clr();
		spi_ana_test1.clr();
		spi_ana_test2.clr();
		spi_ana_test3.clr();
		spi_dft_dmux_in.clr();
		spi_dft_ctrl0.clr();
		spi_dft_dmux.clr();
		spi_dft_ee_cfg.clr();
		spi_dft_ee0_bist.clr();
		spi_dft_ee0_bist_data.clr();
		spi_dft_ee1_bist.clr();
		spi_dft_ee1_bist_data.clr();
		spi_clkm_ctrl.clr();
		spi_timer_cfg.clr();
		spi_timer_txx_mux_src.clr();
		spi_timer_txx_pwm_mux_src.clr();
		spi_timer_txx_match.clr();
		spi_timer_status.clr();
		spi_timer_cnt.clr();
		spi_timer_cnt_buf.clr();
		spi_stimer0_cfg.clr();
		spi_i2c_cfg.clr();
		spi_i2c_ctrl.clr();
		spi_i2c_status.clr();
		spi_extpwm_cfg.clr();
		spi_extpwm_min_period.clr();
		spi_extpwm_max_period.clr();
		spi_extpwm_demod_width.clr();
		spi_extpwm_demod_period.clr();
		spi_extpwm_demod_extra.clr();
		spi_extpwm_status.clr();
		spi_nvm_cfg_0.clr();
		spi_nvm_cfg_1.clr();
		spi_nvm_cfg_2.clr();
		spi_nvm_cfg_3.clr();
		spi_nvm_cfg_4.clr();
		spi_nvm_cfg_5.clr();
		spi_nvm_cfg_6.clr();
		spi_nvm_cfg_7.clr();
		spi_nvm_cfg_8.clr();
		spi_nvm_cfg_9.clr();
		spi_nvm_cfg_10.clr();
		spi_nvm_cfg_11.clr();
		spi_nvm_cfg_12.clr();
		spi_nvm_cfg_13.clr();
		spi_nvm_cfg_14.clr();
		spi_nvm_cfg_15.clr();
		spi_nvm_cfg_16.clr();
		spi_nvm_cfg_17.clr();
		spi_nvm_cfg_18.clr();
		spi_nvm_cfg_19.clr();
		spi_nvm_cfg_20.clr();
		spi_nvm_cfg_21.clr();
		spi_nvm_cfg_22.clr();
		spi_nvm_cfg_23.clr();
		spi_nvm_cfg_24.clr();
		spi_nvm_cfg_25.clr();
		spi_nvm_cfg_26.clr();
		spi_nvm_cfg_27.clr();
		spi_nvm_cfg_28.clr();
		spi_nvm_cfg_29.clr();
		spi_nvm_cfg_30.clr();
		spi_nvm_cfg_31.clr();


		return this;
	}

	CTestmodeRegs_SPI *reset(void)
	{
		spi_ee1_status.reset();					
		spi_ee1_ctrl.reset();					
		spi_hw_password_status.reset();					
		spi_hw_revision.reset();
		spi_trim_cfg0.reset();
		spi_trim_cfg1.reset();
		spi_dig_cfg.reset();
		spi_device_cfg.reset();
		spi_sine_ctrl.reset();
		spi_pwm_dt_cfg.reset();
		spi_pwm_period_cfg.reset();
		spi_pwm_cfg.reset();
		spi_pwm_ph_ctrl.reset();
		spi_pwm_del_c_ctrl.reset();
		spi_pwm_del_b_ctrl.reset();
		spi_pwm_del_a_ctrl.reset();
		spi_pwm_comp1a.reset();
		spi_pwm_comp2a.reset();
		spi_pwm_comp1b.reset();
		spi_pwm_comp2b.reset();
		spi_pwm_comp1c.reset();
		spi_irqm_cpu_it_pend.reset();
		spi_irqm_pdsp_it_pend.reset();
		spi_irqm_cpu_it_en.reset();
		spi_irqm_cpu_it_en_set.reset();
		spi_irqm_cpu_it_en_clr.reset();
		spi_irqm_pdsp_it_en.reset();
		spi_irqm_it_req.reset();
		spi_ftm_ft_status.reset();
		spi_ftm_ft_en.reset();
		spi_fg_nflt_ctrl.reset();
		spi_code_patch_addr.reset();
		spi_code_patch_data.reset();
		spi_adc_cfg.reset();
		spi_adc_ctrl.reset();
		spi_adc_result.reset();
		spi_per_enable.reset();
		spi_per_enable_set.reset();
		spi_per_enable_clr.reset();
		spi_pin_ctrl.reset();
		spi_system_ctrl.reset();
		spi_watchdog_ctrl.reset();
		spi_sys_status.reset();
		spi_ana_cfg.reset();
		spi_sys_timer_cfg.reset();
		spi_sys_timer.reset();
		spi_ipd_ctrl0.reset();
		spi_ipd_status0.reset();
		spi_bemf_ctrl.reset();
		spi_bemf_mux.reset();
		spi_bemf_status0.reset();
		spi_vds_cfg.reset();
		spi_sag_cfg.reset();
		spi_ee_timing.reset();
		spi_ee0_status.reset();
		spi_ee0_ctrl.reset();
		spi_ana_test0.reset();
		spi_ana_test1.reset();
		spi_ana_test2.reset();
		spi_ana_test3.reset();
		spi_dft_dmux_in.reset();
		spi_dft_ctrl0.reset();
		spi_dft_dmux.reset();
		spi_dft_ee_cfg.reset();
		spi_dft_ee0_bist.reset();
		spi_dft_ee0_bist_data.reset();
		spi_dft_ee1_bist.reset();
		spi_dft_ee1_bist_data.reset();
		spi_clkm_ctrl.reset();
		spi_timer_cfg.reset();
		spi_timer_txx_mux_src.reset();
		spi_timer_txx_pwm_mux_src.reset();
		spi_timer_txx_match.reset();
		spi_timer_status.reset();
		spi_timer_cnt.reset();
		spi_timer_cnt_buf.reset();
		spi_stimer0_cfg.reset();
		spi_i2c_cfg.reset();
		spi_i2c_ctrl.reset();
		spi_i2c_status.reset();
		spi_extpwm_cfg.reset();
		spi_extpwm_min_period.reset();
		spi_extpwm_max_period.reset();
		spi_extpwm_demod_width.reset();
		spi_extpwm_demod_period.reset();
		spi_extpwm_demod_extra.reset();
		spi_extpwm_status.reset();
		spi_nvm_cfg_0.reset();
		spi_nvm_cfg_1.reset();
		spi_nvm_cfg_2.reset();
		spi_nvm_cfg_3.reset();
		spi_nvm_cfg_4.reset();
		spi_nvm_cfg_5.reset();
		spi_nvm_cfg_6.reset();
		spi_nvm_cfg_7.reset();
		spi_nvm_cfg_8.reset();
		spi_nvm_cfg_9.reset();
		spi_nvm_cfg_10.reset();
		spi_nvm_cfg_11.reset();
		spi_nvm_cfg_12.reset();
		spi_nvm_cfg_13.reset();
		spi_nvm_cfg_14.reset();
		spi_nvm_cfg_15.reset();
		spi_nvm_cfg_16.reset();
		spi_nvm_cfg_17.reset();
		spi_nvm_cfg_18.reset();
		spi_nvm_cfg_19.reset();
		spi_nvm_cfg_20.reset();
		spi_nvm_cfg_21.reset();
		spi_nvm_cfg_22.reset();
		spi_nvm_cfg_23.reset();
		spi_nvm_cfg_24.reset();
		spi_nvm_cfg_25.reset();
		spi_nvm_cfg_26.reset();
		spi_nvm_cfg_27.reset();
		spi_nvm_cfg_28.reset();
		spi_nvm_cfg_29.reset();
		spi_nvm_cfg_30.reset();
		spi_nvm_cfg_31.reset();

		return this;
	}

//------------------------------------------
// Shadow memory for customer registers
public:
		testmode0spi			spi_ee1_status;
		testmode1spi			spi_ee1_ctrl;	
		testmode2spi			spi_hw_password_status;	
		testmode3spi			spi_hw_revision;
		testmode4spi			spi_trim_cfg0;	
		testmode5spi			spi_trim_cfg1;	
		testmode6spi			spi_dig_cfg;
		testmode7spi			spi_device_cfg;	
		testmode8spi			spi_sine_ctrl;	
		testmode9spi			spi_pwm_dt_cfg;
		testmode10spi			spi_pwm_period_cfg;	
		testmode11spi			spi_pwm_cfg;	
		testmode12spi			spi_pwm_ph_ctrl;	
		testmode13spi			spi_pwm_del_c_ctrl;	
		testmode14spi			spi_pwm_del_b_ctrl;	
		testmode15spi			spi_pwm_del_a_ctrl;	
		testmode16spi			spi_pwm_comp1a;	
		testmode17spi			spi_pwm_comp2a;	
		testmode18spi			spi_pwm_comp1b;	
		testmode19spi			spi_pwm_comp2b;	
		testmode20spi			spi_pwm_comp1c;	
		testmode21spi			spi_pwm_comp2c;
		testmode22spi			spi_msg_cfg;
		testmode23spi			spi_msq_amcs_ctrl;	
		testmode24spi			spi_msq_cmdr0;	
		testmode25spi			spi_msq_cmdr1;	
		testmode26spi			spi_msq_vbb;
		testmode27spi			spi_msq_vcmd;
		testmode28spi			spi_msq_vtemp;
		testmode29spi			spi_msq_vntc;
		testmode30spi			spi_msq_vos;
		testmode31spi			spi_irqm_cpu_it_pend;
		testmode32spi			spi_irqm_pdsp_it_pend;
		testmode33spi			spi_irqm_cpu_it_en;
		testmode34spi			spi_irqm_cpu_it_en_set;
		testmode35spi			spi_irqm_cpu_it_en_clr;
		testmode36spi			spi_irqm_pdsp_it_en;
		testmode37spi			spi_irqm_it_req;
		testmode38spi			spi_ftm_ft_status;
		testmode39spi			spi_ftm_ft_en;
		testmode40spi			spi_fg_nflt_ctrl;
		testmode41spi			spi_code_patch_addr;
		testmode42spi			spi_code_patch_data;
		testmode43spi			spi_adc_cfg;
		testmode44spi			spi_adc_ctrl;
		testmode45spi			spi_adc_result;
		testmode46spi			spi_per_enable;
		testmode47spi			spi_per_enable_set;
		testmode48spi			spi_per_enable_clr;
		testmode49spi			spi_pin_ctrl;
		testmode50spi			spi_system_ctrl;
		testmode51spi			spi_watchdog_ctrl;
		testmode52spi			spi_sys_status;
		testmode53spi			spi_ana_cfg;
		testmode54spi			spi_sys_timer_cfg;
		testmode55spi			spi_sys_timer;
		testmode56spi			spi_ipd_ctrl0;
		testmode57spi			spi_ipd_status0;
		testmode58spi			spi_bemf_ctrl;
		testmode59spi			spi_bemf_mux;
		testmode60spi			spi_bemf_status0;
		testmode61spi			spi_vds_cfg;
		testmode62spi			spi_sag_cfg;
		testmode63spi			spi_ee_timing;
		testmode64spi			spi_ee0_status;
		testmode65spi			spi_ee0_ctrl;
		testmode66spi			spi_ana_test0;
		testmode67spi			spi_ana_test1;
		testmode68spi			spi_ana_test2;
		testmode69spi			spi_ana_test3;
		testmode70spi			spi_dft_dmux_in;
		testmode71spi			spi_dft_ctrl0;
		testmode72spi			spi_dft_dmux;
		testmode73spi			spi_dft_ee_cfg;
		testmode74spi			spi_dft_ee0_bist;
		testmode75spi			spi_dft_ee0_bist_data;
		testmode76spi			spi_dft_ee1_bist;
		testmode77spi			spi_dft_ee1_bist_data;
		testmode78spi			spi_clkm_ctrl;
		testmode79spi			spi_timer_cfg;
		testmode80spi			spi_timer_txx_mux_src;
		testmode81spi			spi_timer_txx_pwm_mux_src;
		testmode82spi			spi_timer_txx_match;
		testmode83spi			spi_timer_status;
		testmode84spi			spi_timer_cnt;
		testmode85spi			spi_timer_cnt_buf;
		testmode86spi			spi_stimer0_cfg;
		testmode87spi			spi_i2c_cfg;
		testmode88spi			spi_i2c_ctrl;
		testmode89spi			spi_i2c_status;
		testmode90spi			spi_extpwm_cfg;
		testmode91spi			spi_extpwm_min_period;
		testmode92spi			spi_extpwm_max_period;
		testmode93spi			spi_extpwm_demod_width;
		testmode94spi			spi_extpwm_demod_period;
		testmode95spi			spi_extpwm_demod_extra;
		testmode96spi			spi_extpwm_status;
		testmode97spi			spi_nvm_cfg_0;
		testmode98spi			spi_nvm_cfg_1;
		testmode99spi			spi_nvm_cfg_2;
		testmode100spi			spi_nvm_cfg_3;
		testmode101spi			spi_nvm_cfg_4;
		testmode102spi			spi_nvm_cfg_5;
		testmode103spi			spi_nvm_cfg_6;
		testmode104spi			spi_nvm_cfg_7;
		testmode105spi			spi_nvm_cfg_8;
		testmode106spi			spi_nvm_cfg_9;
		testmode107spi			spi_nvm_cfg_10;
		testmode108spi			spi_nvm_cfg_11;
		testmode109spi			spi_nvm_cfg_12;
		testmode110spi			spi_nvm_cfg_13;
		testmode111spi			spi_nvm_cfg_14;
		testmode112spi			spi_nvm_cfg_15;
		testmode113spi			spi_nvm_cfg_16;
		testmode114spi			spi_nvm_cfg_17;
		testmode115spi			spi_nvm_cfg_18;
		testmode116spi			spi_nvm_cfg_19;
		testmode117spi			spi_nvm_cfg_20;
		testmode118spi			spi_nvm_cfg_21;
		testmode119spi			spi_nvm_cfg_22;
		testmode120spi			spi_nvm_cfg_23;
		testmode121spi			spi_nvm_cfg_24;
		testmode122spi			spi_nvm_cfg_25;
		testmode123spi			spi_nvm_cfg_26;
		testmode124spi			spi_nvm_cfg_27;
		testmode125spi			spi_nvm_cfg_28;
		testmode126spi			spi_nvm_cfg_29;
		testmode127spi			spi_nvm_cfg_30;
		testmode128spi			spi_nvm_cfg_31;		

};

typedef union pTestmodeRegs_SPI_u
{
	testmode0spi		*spi_ee1_status;	
	testmode1spi		*spi_ee1_ctrl;	
	testmode2spi		*spi_hw_password_status;	
	testmode3spi		*spi_hw_revision;
	testmode4spi		*spi_trim_cfg0;	
	testmode5spi		*spi_trim_cfg1;	
	testmode6spi		*spi_dig_cfg;
	testmode7spi		*spi_device_cfg;	
	testmode8spi		*spi_sine_ctrl;	
	testmode9spi		*spi_pwm_dt_cfg;
	testmode10spi		*spi_pwm_period_cfg;
	testmode11spi		*spi_pwm_cfg;	
	testmode12spi		*spi_pwm_ph_ctrl;	
	testmode13spi		*spi_pwm_del_c_ctrl;	
	testmode14spi		*spi_pwm_del_b_ctrl;	
	testmode15spi		*spi_pwm_del_a_ctrl;	
	testmode16spi		*spi_pwm_comp1a;	
	testmode17spi		*spi_pwm_comp2a;	
	testmode18spi		*spi_pwm_comp1b;	
	testmode19spi		*spi_pwm_comp2b;	
	testmode20spi		*spi_pwm_comp1c;	
	testmode21spi		*spi_pwm_comp2c;
	testmode22spi		*spi_msg_cfg;
	testmode23spi		*spi_msq_amcs_ctrl;	
	testmode24spi		*spi_msq_cmdr0;	
	testmode25spi		*spi_msq_cmdr1;	
	testmode26spi		*spi_msq_vbb;
	testmode27spi		*spi_msq_vcmd;
	testmode28spi		*spi_msq_vtemp;
	testmode29spi		*spi_msq_vntc;
	testmode30spi		*spi_msq_vos;
	testmode31spi		*spi_irqm_cpu_it_pend;
	testmode32spi		*spi_irqm_pdsp_it_pend;
	testmode33spi		*spi_irqm_cpu_it_en;
	testmode34spi		*spi_irqm_cpu_it_en_set;
	testmode35spi		*spi_irqm_cpu_it_en_clr;
	testmode36spi		*spi_irqm_pdsp_it_en;
	testmode37spi		*spi_irqm_it_req;
	testmode38spi		*spi_ftm_ft_status;
	testmode39spi		*spi_ftm_ft_en;
	testmode40spi		*spi_fg_nflt_ctrl;
	testmode41spi		*spi_code_patch_addr;
	testmode42spi		*spi_code_patch_data;
	testmode43spi		*spi_adc_cfg;
	testmode44spi		*spi_adc_ctrl;
	testmode45spi		*spi_adc_result;
	testmode46spi		*spi_per_enable;
	testmode47spi		*spi_per_enable_set;
	testmode48spi		*spi_per_enable_clr;
	testmode49spi		*spi_pin_ctrl;
	testmode50spi		*spi_system_ctrl;
	testmode51spi		*spi_watchdog_ctrl;
	testmode52spi		*spi_sys_status;
	testmode53spi		*spi_ana_cfg;
	testmode54spi		*spi_sys_timer_cfg;
	testmode55spi		*spi_sys_timer;
	testmode56spi		*spi_ipd_ctrl0;
	testmode57spi		*spi_ipd_status0;
	testmode58spi		*spi_bemf_ctrl;
	testmode59spi		*spi_bemf_mux;
	testmode60spi		*spi_bemf_status0;
	testmode61spi		*spi_vds_cfg;
	testmode62spi		*spi_sag_cfg;
	testmode63spi		*spi_ee_timing;
	testmode64spi		*spi_ee0_status;
	testmode65spi		*spi_ee0_ctrl;
	testmode66spi		*spi_ana_test0;
	testmode67spi		*spi_ana_test1;
	testmode68spi		*spi_ana_test2;
	testmode69spi		*spi_ana_test3;
	testmode70spi		*spi_dft_dmux_in;
	testmode71spi		*spi_dft_ctrl0;
	testmode72spi		*spi_dft_dmux;
	testmode73spi		*spi_dft_ee_cfg;
	testmode74spi		*spi_dft_ee0_bist;
	testmode75spi		*spi_dft_ee0_bist_data;
	testmode76spi		*spi_dft_ee1_bist;
	testmode77spi		*spi_dft_ee1_bist_data;
	testmode78spi		*spi_clkm_ctrl;
	testmode79spi		*spi_timer_cfg;
	testmode80spi		*spi_timer_txx_mux_src;
	testmode81spi		*spi_timer_txx_pwm_mux_src;
	testmode82spi		*spi_timer_txx_match;
	testmode83spi		*spi_timer_status;
	testmode84spi		*spi_timer_cnt;
	testmode85spi		*spi_timer_cnt_buf;
	testmode86spi		*spi_stimer0_cfg;
	testmode87spi		*spi_i2c_cfg;
	testmode88spi		*spi_i2c_ctrl;
	testmode89spi		*spi_i2c_status;
	testmode90spi		*spi_extpwm_cfg;
	testmode91spi		*spi_extpwm_min_period;
	testmode92spi		*spi_extpwm_max_period;
	testmode93spi		*spi_extpwm_demod_width;
	testmode94spi		*spi_extpwm_demod_period;
	testmode95spi		*spi_extpwm_demod_extra;
	testmode96spi		*spi_extpwm_status;
	testmode97spi		*spi_nvm_cfg_0;
	testmode98spi		*spi_nvm_cfg_1;
	testmode99spi		*spi_nvm_cfg_2;
	testmode100spi		*spi_nvm_cfg_3;
	testmode101spi		*spi_nvm_cfg_4;
	testmode102spi		*spi_nvm_cfg_5;
	testmode103spi		*spi_nvm_cfg_6;
	testmode104spi		*spi_nvm_cfg_7;
	testmode105spi		*spi_nvm_cfg_8;
	testmode106spi		*spi_nvm_cfg_9;
	testmode107spi		*spi_nvm_cfg_10;
	testmode108spi		*spi_nvm_cfg_11;
	testmode109spi		*spi_nvm_cfg_12;
	testmode110spi		*spi_nvm_cfg_13;
	testmode111spi		*spi_nvm_cfg_14;
	testmode112spi		*spi_nvm_cfg_15;
	testmode113spi		*spi_nvm_cfg_16;
	testmode114spi		*spi_nvm_cfg_17;
	testmode115spi		*spi_nvm_cfg_18;
	testmode116spi		*spi_nvm_cfg_19;
	testmode117spi		*spi_nvm_cfg_20;
	testmode118spi		*spi_nvm_cfg_21;
	testmode119spi		*spi_nvm_cfg_22;
	testmode120spi		*spi_nvm_cfg_23;
	testmode121spi		*spi_nvm_cfg_24;
	testmode122spi		*spi_nvm_cfg_25;
	testmode123spi		*spi_nvm_cfg_26;
	testmode124spi		*spi_nvm_cfg_27;
	testmode125spi		*spi_nvm_cfg_28;
	testmode126spi		*spi_nvm_cfg_29;
	testmode127spi		*spi_nvm_cfg_30;
	testmode128spi		*spi_nvm_cfg_31;	

} pTestmodeRegs_spi;
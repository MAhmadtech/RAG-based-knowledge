//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~//
//		TESTMODE registers		  //
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~//
#pragma	once

//----------------------------------------------------------------------------------------------------------------------------------------------
//	Usage Notes:
//
//	(See "UserPorts.h" for detailed explanation of these unions and examples on how they can be used).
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

#define NVM_OFFSET			0x1180
#define REG_OFFSET			0x1380
#define SHADOW_OFFSET		0x3000

//----------------------------------------------//
// ee1_status
//----------------------------------------------//
//--------------------------------------
#define	TM_R0				0x000 + REG_OFFSET
#define	EE1_STATUS			TM_R0
//--------------------------------------
typedef union testmode0_u
{
	struct bitField_s							//
	{											// TM_R0 bitmap...
		unsigned long	ee1_cp_err				:1;		// [0]		Write 1 to clear, CFG EEPROM: Charge pump voltage ramp error(failure sequence of voltage comparators toggling)
		unsigned long	ee1_secded_err			:2;		// [2:1]	Write 1 to clear, CFG EEPROM: secded check error flags: eeprom_secded_err_o[0] - SEC, eeprom_secded_err_o[1] -DED
		unsigned long	ee1_err_mem_nrd			:1;		// [3]		trim bits for VBG
		unsigned long	ee1_status				:2;		// [5:4]	Write 1 to clear, CFG EEPROM: Error flag, while accessing to a busy memory
		unsigned long							:26;	// [31:6]	[undefined bits]
	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode0_u()						{ init(0); }																	// instance initializer (consturctor)
	testmode0_u(unsigned long c)		{ init(c); }																	// instance initializer (consturctor)
	testmode0_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = EE1_STATUS; return this; }	// clear everything and set the address
	testmode0_u *clr(void)			{ frame.fields.content = 0; return this; }											// just clear the bits, leaving the address intact
	testmode0_u *reset(void)			{ return clr(); }																// all bits default to "cleared" for this register//

} testmode0;
typedef	testmode0		ee1_status;

//----------------------------------------------//
// ee1_ctrl
//----------------------------------------------//
//--------------------------------------
#define	TM_R1				0x004 + REG_OFFSET
#define	EE1_CTRL			TM_R1
//--------------------------------------
typedef union testmode1_u
{
	struct bitField_s							//
	{											// TM_R1 bitmap...
		unsigned long	ee1_wr_mode_sel 		:2;		// [1:0]	CFG EEPROM: Write access type select
		unsigned long	ee1_stndby_en			:1;		// [2]		CFG EEPROM: EEPROM Enable/stndby pin
		unsigned long							:29;	// [31:3]	[undefined bits]
	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode1_u()						{ init(0); }																	// instance initializer (consturctor)
	testmode1_u(unsigned long c)		{ init(c); }																	// instance initializer (consturctor)
	testmode1_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = EE1_CTRL; return this; }		// clear everything and set the address
	testmode1_u *clr(void)			{ frame.fields.content = 0; return this; }											// just clear the bits, leaving the address intact
	testmode1_u *reset(void)			{ return clr(); }																// all bits default to "cleared" for this register//

} testmode1;
typedef	testmode1		ee1_ctrl;

//----------------------------------------------//
// hw_password_status
//----------------------------------------------//
//--------------------------------------
#define	TM_R2				0xC7C + REG_OFFSET
#define	HW_PASSWORD_STATUS	TM_R2
//--------------------------------------
typedef union testmode2_u
{
	struct bitField_s							//
	{											// TM_R2 bitmap...
		unsigned long	hw_password_status		:16;		// [15:0] - Temperature sensing detector trim bits
															// 0 in Application Mode
															// 1 in User Mode
															// 2 in Test Mode
		unsigned long							:16;		// [31:16] [undefined bits]
	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode2_u()						{ init(0); }																			// instance initializer (consturctor)
	testmode2_u(unsigned long c)		{ init(c); }																			// instance initializer (consturctor)
	testmode2_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = HW_PASSWORD_STATUS; return this; }	// clear everything and set the address
	testmode2_u *clr(void)			{ frame.fields.content = 0; return this; }												// just clear the bits, leaving the address intact
	testmode2_u *reset(void)			{ return clr(); }																		// all bits default to "cleared" for this register//

} testmode2;
typedef	testmode2		hw_password_status;

//----------------------------------------------//
// hw_revision
//----------------------------------------------//
//--------------------------------------
#define	TM_R3				0xC80 + REG_OFFSET
#define	HW_REVISION			TM_R3
//--------------------------------------
typedef union testmode3_u
{
	struct bitField_s							//
	{											// TM_R3 bitmap...
		unsigned long	analog					:8;			// [7:0] - Analog HW silicon revision
		unsigned long	digital					:8;			// [15:8] - Digital HW silicon revision
		unsigned long							:16;		// [31:16] [undefined bits]
	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode3_u()						{ init(0); }																	// instance initializer (consturctor)
	testmode3_u(unsigned long c)		{ init(c); }																	// instance initializer (consturctor)
	testmode3_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = HW_REVISION; return this; }	// clear everything and set the address
	testmode3_u *clr(void)			{ frame.fields.content = 0; return this; }											// just clear the bits, leaving the address intact
	testmode3_u *reset(void)			{ return clr(); }																// all bits default to "cleared" for this register//

} testmode3;
typedef	testmode3		hw_revision;


//----------------------------------------------//
// trim_cfg0
//----------------------------------------------//
//--------------------------------------
#define	TM_R4				0xC84 + REG_OFFSET
#define	TRIM_CFG0			TM_R4
//--------------------------------------
typedef union testmode4_u
{
	struct bitField_s							//
	{											// TM_R4 bitmap...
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
	serialFrame	frame;							// standard packet/frame

	testmode4_u()						{ init(0); }																	// instance initializer (consturctor)
	testmode4_u(unsigned long c)		{ init(c); }																	// instance initializer (consturctor)
	testmode4_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = TRIM_CFG0; return this; }		// clear everything and set the address
	testmode4_u *clr(void)			{ frame.fields.content = 0; return this; }											// just clear the bits, leaving the address intact
	testmode4_u *reset(void)			{ return clr(); }																// all bits default to "cleared" for this register//

} testmode4;
typedef	testmode4		trim_cfg0;

//----------------------------------------------//
// trim_cfg1
//----------------------------------------------//
//--------------------------------------
#define	TM_R5				0xC88 + REG_OFFSET
#define	TRIM_CFG1			TM_R5
//--------------------------------------
typedef union testmode5_u
{
	struct bitField_s							//
	{											// TM_R5 bitmap...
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
	serialFrame	frame;							// standard packet/frame

	testmode5_u()						{ init(0); }																	// instance initializer (consturctor)
	testmode5_u(unsigned long c)		{ init(c); }																	// instance initializer (consturctor)
	testmode5_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = TRIM_CFG1; return this; }		// clear everything and set the address
	testmode5_u *clr(void)			{ frame.fields.content = 0; return this; }											// just clear the bits, leaving the address intact
	testmode5_u *reset(void)			{ return clr(); }																// all bits default to "cleared" for this register//

} testmode5;
typedef	testmode5		trim_cfg1;

//----------------------------------------------//
// dig_cfg
//----------------------------------------------//cal
//--------------------------------------
#define	TM_R6				0xC8C + REG_OFFSET
#define	DIG_CFG				TM_R6
//--------------------------------------
typedef union testmode6_u
{
	struct bitField_s									//
	{													// TM_R6 bitmap...
		unsigned long	ee_cp_dac_max_cnt_subtrhnd		:3;		// [2:0]		- Max value of CP DAC = ((2^6-1) - ee_cp_dac_max_cnt_subtrhnd)
		unsigned long	ee_cp_hv_fall_step_dur			:6;		// [8:3]		- Trim register, number of clock cycles of HV slope time
		unsigned long	ee_cp_hv_rise_step_dur			:9;		// [17:9]		- Trim register, number of clock cycles of HV ramp time
		unsigned long	ee_bit_distrb_bpas				:1;		// [18]			- Trim, enable bit disturb check and recovery
		unsigned long	ee_vread_dstrb					:2;		// [20:19]		- Marginning voltage for bit disturb algorithm
		unsigned long	ee_skip_sfsm_rom_bist			:1;		// [21]			- dig_cfg ROM bist
		unsigned long	ee_tie_rom_ce_high				:1;		// [22]			- tie rom ce high
		unsigned long									:9;		// [31:23]		- reserved for future use
	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode6_u()						{ init(0); }																	// instance initializer (consturctor)
	testmode6_u(unsigned long c)		{ init(c); }																	// instance initializer (consturctor)
	testmode6_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = DIG_CFG; return this; }		// clear everything and set the address
	testmode6_u *clr(void)			{ frame.fields.content = 0; return this; }											// just clear the bits, leaving the address intact
	testmode6_u *reset(void)			{ return clr(); }																// all bits default to "cleared" for this register//

} testmode6;
typedef	testmode6		dig_cfg;


//----------------------------------------------//
// device_cfg
//----------------------------------------------//
//--------------------------------------
#define	TM_R7					0xC90 + REG_OFFSET
#define	DEVICE_CFG				TM_R7
//--------------------------------------
typedef union testmode7_u
{
	struct bitField_s									//
	{													// TM_R7 bitmap...
		unsigned long	sw_config						:28;	// [27:0]		- Some data for SW usage only
		unsigned long	hw_config						:4;		// [31:28]		- Some data for HW usage only

	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode7_u()						{ init(0); }																	// instance initializer (consturctor)
	testmode7_u(unsigned long c)		{ init(c); }																	// instance initializer (consturctor)
	testmode7_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = DEVICE_CFG; return this; }	// clear everything and set the address
	testmode7_u *clr(void)			{ frame.fields.content = 0; return this; }											// just clear the bits, leaving the address intact
	testmode7_u *reset(void)			{ return clr(); }																// all bits default to "cleared" for this register//

} testmode7;
typedef	testmode7		device_cfg;

//----------------------------------------------//
// sine_ctrl
//----------------------------------------------//
//--------------------------------------
#define	TM_R8					0xC94 + REG_OFFSET
#define	SINE_CTRL				TM_R8
//--------------------------------------
typedef union testmode8_u
{
	struct bitField_s									//
	{													// TM_R8 bitmap...
		unsigned long	data							:32;	// [31:0]		- Write angle 10bit value, read sin 14bit value sign extended to 32bit value

	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode8_u()						{ init(0); }																	// instance initializer (consturctor)
	testmode8_u(unsigned long c)		{ init(c); }																	// instance initializer (consturctor)
	testmode8_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = SINE_CTRL; return this; }		// clear everything and set the address
	testmode8_u *clr(void)			{ frame.fields.content = 0; return this; }											// just clear the bits, leaving the address intact
	testmode8_u *reset(void)			{ return clr(); }																// all bits default to "cleared" for this register//

} testmode8;
typedef	testmode8		sine_ctrl;

//----------------------------------------------//
// pwm_dt_cfg
//----------------------------------------------//
//--------------------------------------
#define	TM_R9					0xC98 + REG_OFFSET
#define	PWM_DT_CFG				TM_R9
//--------------------------------------
typedef union testmode9_u
{
	struct bitField_s									//
	{													// TM_R9 bitmap...
		unsigned long	dt_ls							:8;		// [7:0]		- Indicates dead time before low-side transistor will be opened:
																//				DT = (1000 + N*35.6) ns where N is the integer indicated by 'dt_hs'
		unsigned long	dt_hs							:8;		// [15:8]		- Indicates dead time before high-side transistor will beopened:
																//				DT = (1000 + N*35.6) ns where N is the integer indicated by 'dt_hs'
		unsigned long									:16;	// [31:16]		- [undefined bits]
	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode9_u()						{ init(0); }																	// instance initializer (consturctor)
	testmode9_u(unsigned long c)		{ init(c); }																	// instance initializer (consturctor)
	testmode9_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = PWM_DT_CFG; return this; }	// clear everything and set the address
	testmode9_u *clr(void)			{ frame.fields.content = 0; return this; }											// just clear the bits, leaving the address intact
	testmode9_u *reset(void)			{ return clr(); }																// all bits default to "cleared" for this register//

} testmode9;
typedef	testmode9		pwm_dt_cfg;

//----------------------------------------------//
// pwm_period_cfg
//----------------------------------------------//
//--------------------------------------
#define	TM_R10					0xC9C + REG_OFFSET
#define	PWM_PERIOD_CFG			TM_R10
//--------------------------------------
typedef union testmode10_u
{
	struct bitField_s									//
	{													// TM_R10 bitmap...
		unsigned long	period							:16;	// [15:0]		- Indicates period of the PWM in the right-aligned mode, and half of the period in the center-aligned mode
		unsigned long									:16;	// [31:16]		- [undefined bits]

	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode10_u()						{ init(0); }																		// instance initializer (consturctor)
	testmode10_u(unsigned long c)		{ init(c); }																		// instance initializer (consturctor)
	testmode10_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = PWM_PERIOD_CFG; return this; }	// clear everything and set the address
	testmode10_u *clr(void)			{ frame.fields.content = 0; return this; }												// just clear the bits, leaving the address intact
	testmode10_u *reset(void)			{ return clr(); }																	// all bits default to "cleared" for this register//

} testmode10;
typedef	testmode10		pwm_period_cfg;

//----------------------------------------------//
// pwm_cfg
//----------------------------------------------//
//--------------------------------------
#define	TM_R11					0xCA0 + REG_OFFSET
#define	PWM_CFG					TM_R10
//--------------------------------------
typedef union testmode11_u
{
	struct bitField_s									//
	{													// TM_R11 bitmap...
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
	serialFrame	frame;							// standard packet/frame

	testmode11_u()						{ init(0); }																	// instance initializer (consturctor)
	testmode11_u(unsigned long c)		{ init(c); }																	// instance initializer (consturctor)
	testmode11_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = PWM_CFG; return this; }		// clear everything and set the address
	testmode11_u *clr(void)			{ frame.fields.content = 0; return this; }											// just clear the bits, leaving the address intact
	testmode11_u *reset(void)			{ return clr(); }																// all bits default to "cleared" for this register//

} testmode11;
typedef	testmode11		pwm_cfg;

//----------------------------------------------//
// pwm_ph_ctrl
//----------------------------------------------//
//--------------------------------------
#define	TM_R12					0xCA4 + REG_OFFSET
#define	PWM_PH_CTRL				TM_R12
//--------------------------------------
typedef union testmode12_u
{
	struct bitField_s									//
	{													// TM_R12 bitmap...
		unsigned long	ph_a_en							:1;		// [0]			- Bit enables A PWM channel
		unsigned long	ph_b_en							:1;		// [1]			- Bit enables B PWM channel
		unsigned long	ph_c_en							:1;		// [2]			- Bit enables C PWM channel
		unsigned long									:29;	// [31:3]		- [undefined bits]

	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode12_u()						{ init(0); }																	// instance initializer (consturctor)
	testmode12_u(unsigned long c)		{ init(c); }																	// instance initializer (consturctor)
	testmode12_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = PWM_PH_CTRL; return this; }	// clear everything and set the address
	testmode12_u *clr(void)			{ frame.fields.content = 0; return this; }											// just clear the bits, leaving the address intact
	testmode12_u *reset(void)			{ return clr(); }																// all bits default to "cleared" for this register//

} testmode12;
typedef	testmode12		pwm_ph_ctrl;

//----------------------------------------------//
// pwm_del_c_ctrl
//----------------------------------------------//
//--------------------------------------
#define	TM_R13					0xCA8 + REG_OFFSET
#define	PWM_DEL_C_CTRL			TM_R13
//--------------------------------------
typedef union testmode13_u
{
	struct bitField_s									//
	{													// TM_R13 bitmap...
		unsigned long	del_c_en						:1;		// [0]			- Bit enable output delay feature
		unsigned long									:31;	// [31:1]		- [undefined bits]

	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode13_u()						{ init(0); }																		// instance initializer (consturctor)
	testmode13_u(unsigned long c)		{ init(c); }																		// instance initializer (consturctor)
	testmode13_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = PWM_DEL_C_CTRL; return this; }	// clear everything and set the address
	testmode13_u *clr(void)			{ frame.fields.content = 0; return this; }												// just clear the bits, leaving the address intact
	testmode13_u *reset(void)			{ return clr(); }																	// all bits default to "cleared" for this register//

} testmode13;
typedef	testmode13		pwm_del_c_ctrl;

//----------------------------------------------//
// pwm_del_b_ctrl
//----------------------------------------------//
//--------------------------------------
#define	TM_R14					0xCAC + REG_OFFSET
#define	PWM_DEL_B_CTRL			TM_R14
//--------------------------------------
typedef union testmode14_u
{
	struct bitField_s									//
	{													// TM_R14 bitmap...
		unsigned long	del_b_en						:1;		// [0]			- Bit enable output delay feature
		unsigned long									:31;	// [31:1]		- [undefined bits]

	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode14_u()						{ init(0); }																		// instance initializer (consturctor)
	testmode14_u(unsigned long c)		{ init(c); }																		// instance initializer (consturctor)
	testmode14_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = PWM_DEL_B_CTRL; return this; }	// clear everything and set the address
	testmode14_u *clr(void)			{ frame.fields.content = 0; return this; }												// just clear the bits, leaving the address intact
	testmode14_u *reset(void)			{ return clr(); }																	// all bits default to "cleared" for this register//

} testmode14;
typedef	testmode14		pwm_del_b_ctrl;

//----------------------------------------------//
// pwm_del_a_ctrl
//----------------------------------------------//
//--------------------------------------
#define	TM_R15					0xCB0 + REG_OFFSET
#define	PWM_DEL_A_CTRL			TM_R15
//--------------------------------------
typedef union testmode15_u
{
	struct bitField_s									//
	{													// TM_R15 bitmap...
		unsigned long	del_a_en						:1;		// [0]			- Bit enable output delay feature
		unsigned long									:31;	// [31:1]		- [undefined bits]

	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode15_u()						{ init(0); }																		// instance initializer (consturctor)
	testmode15_u(unsigned long c)		{ init(c); }																		// instance initializer (consturctor)
	testmode15_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = PWM_DEL_A_CTRL; return this; }	// clear everything and set the address
	testmode15_u *clr(void)			{ frame.fields.content = 0; return this; }												// just clear the bits, leaving the address intact
	testmode15_u *reset(void)			{ return clr(); }																	// all bits default to "cleared" for this register//

} testmode15;
typedef	testmode15		pwm_del_a_ctrl;

//----------------------------------------------//
// pwm_comp1a
//----------------------------------------------//
//--------------------------------------
#define	TM_R16					0xCB4 + REG_OFFSET
#define	PWM_COMP1A				TM_R16
//--------------------------------------
typedef union testmode16_u
{
	struct bitField_s									//
	{													// TM_R16 bitmap...
		unsigned long	comp1a							:16;	// [15:0]		- Indicates start of the PWM active state in the center-aligned mode, ignores in the edge-aligned mode for i-channel
		unsigned long									:16;	// [31:16]		- [undefined bits]

	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode16_u()						{ init(0); }																		// instance initializer (consturctor)
	testmode16_u(unsigned long c)		{ init(c); }																		// instance initializer (consturctor)
	testmode16_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = PWM_COMP1A; return this; }		// clear everything and set the address
	testmode16_u *clr(void)			{ frame.fields.content = 0; return this; }												// just clear the bits, leaving the address intact
	testmode16_u *reset(void)			{ return clr(); }																	// all bits default to "cleared" for this register//

} testmode16;
typedef	testmode16		pwm_comp1a;

//----------------------------------------------//
// pwm_comp2a
//----------------------------------------------//
//--------------------------------------
#define	TM_R17					0xCB8
#define	PWM_COMP2A				TM_R17
//--------------------------------------
typedef union testmode17_u
{
	struct bitField_s									//
	{													// TM_R17 bitmap...
		unsigned long	comp2a							:16;	// [15:0]		- Indicates start of the PWM active state in the center-aligned mode, ignores in the edge-aligned mode for i-channel
		unsigned long									:16;	// [31:16]		- [undefined bits]

	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode17_u()						{ init(0); }																		// instance initializer (consturctor)
	testmode17_u(unsigned long c)		{ init(c); }																		// instance initializer (consturctor)
	testmode17_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = PWM_COMP2A; return this; }		// clear everything and set the address
	testmode17_u *clr(void)			{ frame.fields.content = 0; return this; }												// just clear the bits, leaving the address intact
	testmode17_u *reset(void)			{ return clr(); }																	// all bits default to "cleared" for this register//

} testmode17;
typedef	testmode17		pwm_comp2a;

//----------------------------------------------//
// pwm_comp1b
//----------------------------------------------//
//--------------------------------------
#define	TM_R18					0xCBC
#define	PWM_COMP1B				TM_R18
//--------------------------------------
typedef union testmode18_u
{
	struct bitField_s									//
	{													// TM_R18 bitmap...
		unsigned long	comp1b							:16;	// [15:0]		- Indicates start of the PWM active state in the center-aligned mode, ignores in the edge-aligned mode for i-channel
		unsigned long									:16;	// [31:16]		- [undefined bits]

	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode18_u()						{ init(0); }																		// instance initializer (consturctor)
	testmode18_u(unsigned long c)		{ init(c); }																		// instance initializer (consturctor)
	testmode18_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = PWM_COMP1B; return this; }		// clear everything and set the address
	testmode18_u *clr(void)			{ frame.fields.content = 0; return this; }												// just clear the bits, leaving the address intact
	testmode18_u *reset(void)			{ return clr(); }																	// all bits default to "cleared" for this register//

} testmode18;
typedef	testmode18		pwm_comp1b;

//----------------------------------------------//
// pwm_comp2b
//----------------------------------------------//
//--------------------------------------
#define	TM_R19					0xCC0 + REG_OFFSET
#define	PWM_COMP2B				TM_R19
//--------------------------------------
typedef union testmode19_u
{
	struct bitField_s									//
	{													// TM_R19 bitmap...
		unsigned long	comp2b							:16;	// [15:0]		- Indicates start of the PWM active state in the center-aligned mode, ignores in the edge-aligned mode for i-channel
		unsigned long									:16;	// [31:16]		- [undefined bits]

	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode19_u()						{ init(0); }																		// instance initializer (consturctor)
	testmode19_u(unsigned long c)		{ init(c); }																		// instance initializer (consturctor)
	testmode19_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = PWM_COMP2B; return this; }		// clear everything and set the address
	testmode19_u *clr(void)			{ frame.fields.content = 0; return this; }												// just clear the bits, leaving the address intact
	testmode19_u *reset(void)			{ return clr(); }																	// all bits default to "cleared" for this register//

} testmode19;
typedef	testmode19		pwm_comp2b;

//----------------------------------------------//
// pwm_comp1c
//----------------------------------------------//
//--------------------------------------
#define	TM_R20					0xCC4 + REG_OFFSET
#define	PWM_COMP1C				TM_R20
//--------------------------------------
typedef union testmode20_u
{
	struct bitField_s									//
	{													// TM_R20 bitmap...
		unsigned long	comp1c							:16;	// [15:0]		- Indicates start of the PWM active state in the center-aligned mode, ignores in the edge-aligned mode for i-channel
		unsigned long									:16;	// [31:16]		- [undefined bits]

	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode20_u()						{ init(0); }																		// instance initializer (consturctor)
	testmode20_u(unsigned long c)		{ init(c); }																		// instance initializer (consturctor)
	testmode20_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = PWM_COMP1C; return this; }		// clear everything and set the address
	testmode20_u *clr(void)			{ frame.fields.content = 0; return this; }												// just clear the bits, leaving the address intact
	testmode20_u *reset(void)			{ return clr(); }																	// all bits default to "cleared" for this register//

} testmode20;
typedef	testmode20		pwm_comp1c;

//----------------------------------------------//
// pwm_comp2c
//----------------------------------------------//
//--------------------------------------
#define	TM_R21					0xCC8 + REG_OFFSET
#define	PWM_COMP2C				TM_R21
//--------------------------------------
typedef union testmode21_u
{
	struct bitField_s									//
	{													// TM_R21 bitmap...
		unsigned long	comp2c							:16;	// [15:0]		- Indicates start of the PWM active state in the center-aligned mode, ignores in the edge-aligned mode for i-channel
		unsigned long									:16;	// [31:16]		- [undefined bits]

	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode21_u()						{ init(0); }																		// instance initializer (consturctor)
	testmode21_u(unsigned long c)		{ init(c); }																		// instance initializer (consturctor)
	testmode21_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = PWM_COMP2C; return this; }		// clear everything and set the address
	testmode21_u *clr(void)			{ frame.fields.content = 0; return this; }												// just clear the bits, leaving the address intact
	testmode21_u *reset(void)			{ return clr(); }																	// all bits default to "cleared" for this register//

} testmode21;
typedef	testmode21		pwm_comp2c;

//----------------------------------------------//
// msq_cfg
//----------------------------------------------//
//--------------------------------------
#define	TM_R22					0xCCC + REG_OFFSET
#define	MSG_CFG					TM_R22
//--------------------------------------
typedef union testmode22_u
{
	struct bitField_s									//
	{													// TM_R22 bitmap...
		unsigned long	tams							:8;		// [7:0]		- Analog multiplexer Settling time , time in clock periods
		unsigned long	tcas							:8;		// [15:8]		- Current Settling Time, time in clock periods
		unsigned long	mcurr_log						:4;		// [19:16]		- Current Measurement periodicity (logarithmic): current measurement is performed once over 2^(MCURR) cycles
		unsigned long	nserv_log						:4;		// [23:20]		- Service Measurement periodicity (logarithmic): service measurement is performed once over 2^(NSERV+MCURR) cycles
		unsigned long									:8;		// [31:24]		- [undefined bits]

	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode22_u()						{ init(0); }																		// instance initializer (consturctor)
	testmode22_u(unsigned long c)		{ init(c); }																		// instance initializer (consturctor)
	testmode22_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = MSG_CFG; return this; }			// clear everything and set the address
	testmode22_u *clr(void)			{ frame.fields.content = 0; return this; }												// just clear the bits, leaving the address intact
	testmode22_u *reset(void)			{ return clr(); }																	// all bits default to "cleared" for this register//

} testmode22;
typedef	testmode22		msg_cfg;

//----------------------------------------------//
// msq_amcs_ctrl
//----------------------------------------------//
//--------------------------------------
#define	TM_R23					0xCD0 + REG_OFFSET
#define	MSQ_AMCS_CTRL			TM_R23
//--------------------------------------
typedef union testmode23_u
{
	struct bitField_s									//
	{													// TM_R23 bitmap...
		unsigned long	amcs							:3;		// [2:0]			- Analog Multiplexor Channel Select
		unsigned long									:29;		// [31:3]		- [undefined bits]

	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode23_u()						{ init(0); }																		// instance initializer (consturctor)
	testmode23_u(unsigned long c)		{ init(c); }																		// instance initializer (consturctor)
	testmode23_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = MSQ_AMCS_CTRL; return this; }	// clear everything and set the address
	testmode23_u *clr(void)			{ frame.fields.content = 0; return this; }												// just clear the bits, leaving the address intact
	testmode23_u *reset(void)			{ return clr(); }																	// all bits default to "cleared" for this register//

} testmode23;
typedef	testmode23		msq_amcs_ctrl;

//----------------------------------------------//
// msq_cmdr0
//----------------------------------------------//
//--------------------------------------
#define	TM_R24					0xCD4 + REG_OFFSET
#define	MSQ_CMDR0				TM_R24
//--------------------------------------
typedef union testmode24_u
{
	struct bitField_s									//
	{													// TM_R24 bitmap...
		unsigned long	cmdr							:12;		// [11:0]			- Current Measurement Data Registers [0..2]. Register #2 is used only in TSCM mode
		unsigned long									:20;		// [31:12]			- [undefined bits]

	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode24_u()						{ init(0); }																		// instance initializer (consturctor)
	testmode24_u(unsigned long c)		{ init(c); }																		// instance initializer (consturctor)
	testmode24_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = MSQ_CMDR0; return this; }		// clear everything and set the address
	testmode24_u *clr(void)			{ frame.fields.content = 0; return this; }												// just clear the bits, leaving the address intact
	testmode24_u *reset(void)			{ return clr(); }																	// all bits default to "cleared" for this register//

} testmode24;
typedef	testmode24		msq_cmdr0;

//----------------------------------------------//
// msq_cmdr1
//----------------------------------------------//
//--------------------------------------
#define	TM_R25					0xCD8 + REG_OFFSET
#define	MSQ_CMDR1				TM_R25
//--------------------------------------
typedef union testmode25_u
{
	struct bitField_s									//
	{													// TM_R25 bitmap...
		unsigned long	cmdr							:12;		// [11:0]		- Current Measurement Data Registers [0..2]. Register #2 is used only in TSCM mode
		unsigned long									:20;		// [31:12]		- [undefined bits]

	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode25_u()						{ init(0); }																		// instance initializer (consturctor)
	testmode25_u(unsigned long c)		{ init(c); }																		// instance initializer (consturctor)
	testmode25_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = MSQ_CMDR1; return this; }		// clear everything and set the address
	testmode25_u *clr(void)			{ frame.fields.content = 0; return this; }												// just clear the bits, leaving the address intact
	testmode25_u *reset(void)			{ return clr(); }																	// all bits default to "cleared" for this register//

} testmode25;
typedef	testmode25		msq_cmdr1;

//----------------------------------------------//
// msq_vbb
//----------------------------------------------//
//--------------------------------------
#define	TM_R26					0xCDC + REG_OFFSET
#define	MSQ_VBB					TM_R26
//--------------------------------------
typedef union testmode26_u
{
	struct bitField_s									//
	{													// TM_R26 bitmap...
		unsigned long	vbbdr							:12;		// [11:0]		- VBB Measurement Data Registers
		unsigned long									:20;		// [31:12]		- [undefined bits]

	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode26_u()						{ init(0); }																		// instance initializer (consturctor)
	testmode26_u(unsigned long c)		{ init(c); }																		// instance initializer (consturctor)
	testmode26_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = MSQ_VBB; return this; }			// clear everything and set the address
	testmode26_u *clr(void)			{ frame.fields.content = 0; return this; }												// just clear the bits, leaving the address intact
	testmode26_u *reset(void)			{ return clr(); }																	// all bits default to "cleared" for this register//

} testmode26;
typedef	testmode26		msq_vbb;

//----------------------------------------------//
// msq_vcmd
//----------------------------------------------//
//--------------------------------------
#define	TM_R27					0xCE0 + REG_OFFSET
#define	MSQ_VCMD				TM_R27
//--------------------------------------
typedef union testmode27_u
{
	struct bitField_s									//
	{													// TM_R27 bitmap...
		unsigned long	smdr							:12;		// [11:0]		- Vcmd service Measurement Data Registers, amount of registers is determined by the value of MSQ_SMCH_N parameter
		unsigned long									:20;		// [31:12]		- [undefined bits]

	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode27_u()						{ init(0); }																		// instance initializer (consturctor)
	testmode27_u(unsigned long c)		{ init(c); }																		// instance initializer (consturctor)
	testmode27_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = MSQ_VCMD; return this; }			// clear everything and set the address
	testmode27_u *clr(void)			{ frame.fields.content = 0; return this; }												// just clear the bits, leaving the address intact
	testmode27_u *reset(void)			{ return clr(); }																	// all bits default to "cleared" for this register//

} testmode27;
typedef	testmode27		msq_vcmd;

//----------------------------------------------//
// msq_vtemp
//----------------------------------------------//
//--------------------------------------
#define	TM_R28					0xCE4 + REG_OFFSET
#define	MSQ_VTEMP				TM_R28
//--------------------------------------
typedef union testmode28_u
{
	struct bitField_s									//
	{													// TM_R28 bitmap...
		unsigned long	smdr							:12;		// [11:0]		- Vntc service Measurement Data Registers, amount of registers is determined by the value of MSQ_SMCH_N parameter
		unsigned long									:20;		// [31:12]		- [undefined bits]

	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode28_u()						{ init(0); }																		// instance initializer (consturctor)
	testmode28_u(unsigned long c)		{ init(c); }																		// instance initializer (consturctor)
	testmode28_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = MSQ_VTEMP; return this; }		// clear everything and set the address
	testmode28_u *clr(void)			{ frame.fields.content = 0; return this; }												// just clear the bits, leaving the address intact
	testmode28_u *reset(void)			{ return clr(); }																	// all bits default to "cleared" for this register//

} testmode28;
typedef	testmode28		msq_vtemp;

//----------------------------------------------//
// msq_vntc
//----------------------------------------------//
//--------------------------------------
#define	TM_R29					0xCE8 + REG_OFFSET
#define	MSQ_VNTC				TM_R29
//--------------------------------------
typedef union testmode29_u
{
	struct bitField_s									//
	{													// TM_R29 bitmap...
		unsigned long	smdr							:12;		// [11:0]		- Vntc service Measurement Data Registers, amount of registers is determined by the value of MSQ_SMCH_N parameter
		unsigned long									:20;		// [31:12]		- [undefined bits]

	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode29_u()						{ init(0); }																		// instance initializer (consturctor)
	testmode29_u(unsigned long c)		{ init(c); }																		// instance initializer (consturctor)
	testmode29_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = MSQ_VNTC; return this; }			// clear everything and set the address
	testmode29_u *clr(void)			{ frame.fields.content = 0; return this; }												// just clear the bits, leaving the address intact
	testmode29_u *reset(void)			{ return clr(); }																	// all bits default to "cleared" for this register//

} testmode29;
typedef	testmode29		msq_vntc;

//----------------------------------------------//
// msq_vos
//----------------------------------------------//
//--------------------------------------
#define	TM_R30					0xCEC + REG_OFFSET
#define	MSQ_VOS					TM_R30
//--------------------------------------
typedef union testmode30_u
{
	struct bitField_s									//
	{													// TM_R30 bitmap...
		unsigned long	smdr							:12;		// [11:0]		- Vos service Measurement Data Registers, amount of registers is determined by the value of MSQ_SMCH_N parameter
		unsigned long									:20;		// [31:12]		- [undefined bits]

	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode30_u()						{ init(0); }																		// instance initializer (consturctor)
	testmode30_u(unsigned long c)		{ init(c); }																		// instance initializer (consturctor)
	testmode30_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = MSQ_VOS; return this; }			// clear everything and set the address
	testmode30_u *clr(void)			{ frame.fields.content = 0; return this; }												// just clear the bits, leaving the address intact
	testmode30_u *reset(void)			{ return clr(); }																	// all bits default to "cleared" for this register//

} testmode30;
typedef	testmode30		msq_vos;

//----------------------------------------------//
// irqm_cpu_it_pend
//----------------------------------------------//
//--------------------------------------
#define	TM_R31					0xCF0 + REG_OFFSET
#define	IRQM_CPU_IT_PEND		TM_R31
//--------------------------------------
typedef union testmode31_u
{
	struct bitField_s									//
	{													// TM_R31 bitmap...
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

	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode31_u()						{ init(0); }																			// instance initializer (consturctor)
	testmode31_u(unsigned long c)		{ init(c); }																			// instance initializer (consturctor)
	testmode31_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = IRQM_CPU_IT_PEND; return this; }		// clear everything and set the address
	testmode31_u *clr(void)			{ frame.fields.content = 0; return this; }													// just clear the bits, leaving the address intact
	testmode31_u *reset(void)			{ return clr(); }																		// all bits default to "cleared" for this register//

} testmode31;
typedef	testmode31		irqm_cpu_it_pend;

//----------------------------------------------//
// irqm_pdsp_it_pend
//----------------------------------------------//
//--------------------------------------
#define	TM_R32					0xCF4 + REG_OFFSET
#define	IRQM_PDSP_IT_PEND		TM_R32
//--------------------------------------
typedef union testmode32_u
{
	struct bitField_s									//
	{													// TM_R32 bitmap...
		unsigned long	cm_it_pend						:1;			// [0]			- Write 1 to clear bit, which request PDSP interrupt from CM
		unsigned long	pwm_it_pend						:1;			// [1]			- Write 1 to clear bit, which request PDSP interrupt from PWM
		unsigned long	int_it_pend						:1;			// [2]			- Write 1 to clear bit, which request PDSP interrupt, can be caused by any master on the bus
		unsigned long	vbb_it_pend						:1;			// [3]			- Write 1 to clear bit, which request PDSP interrupt from VBB
		unsigned long									:28;		// [31:4]		- [undefined bits]

	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode32_u()						{ init(0); }																			// instance initializer (consturctor)
	testmode32_u(unsigned long c)		{ init(c); }																			// instance initializer (consturctor)
	testmode32_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = IRQM_PDSP_IT_PEND; return this; }	// clear everything and set the address
	testmode32_u *clr(void)			{ frame.fields.content = 0; return this; }													// just clear the bits, leaving the address intact
	testmode32_u *reset(void)			{ return clr(); }																		// all bits default to "cleared" for this register//

} testmode32;
typedef	testmode32		irqm_pdsp_it_pend;

//----------------------------------------------//
// irqm_cpu_it_en
//----------------------------------------------//
//--------------------------------------
#define	TM_R33					0xCF8 + REG_OFFSET
#define	IRQM_CPU_IT_EN			TM_R33
//--------------------------------------
typedef union testmode33_u
{
	struct bitField_s									//
	{													// TM_R33 bitmap...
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

	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode33_u()						{ init(0); }																			// instance initializer (consturctor)
	testmode33_u(unsigned long c)		{ init(c); }																			// instance initializer (consturctor)
	testmode33_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = IRQM_CPU_IT_EN; return this; }		// clear everything and set the address
	testmode33_u *clr(void)			{ frame.fields.content = 0; return this; }													// just clear the bits, leaving the address intact
	testmode33_u *reset(void)			{ return clr(); }																		// all bits default to "cleared" for this register//

} testmode33;
typedef	testmode33		irqm_cpu_it_en;

//----------------------------------------------//
// irqm_cpu_it_en_set
//----------------------------------------------//
//--------------------------------------
#define	TM_R34					0xCFC + REG_OFFSET
#define	IRQM_CPU_IT_EN_SET		TM_R34
//--------------------------------------
typedef union testmode34_u
{
	struct bitField_s									//
	{													// TM_R34 bitmap...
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

	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode34_u()						{ init(0); }																			// instance initializer (consturctor)
	testmode34_u(unsigned long c)		{ init(c); }																			// instance initializer (consturctor)
	testmode34_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = IRQM_CPU_IT_EN_SET; return this; }	// clear everything and set the address
	testmode34_u *clr(void)			{ frame.fields.content = 0; return this; }													// just clear the bits, leaving the address intact
	testmode34_u *reset(void)			{ return clr(); }																		// all bits default to "cleared" for this register//

} testmode34;
typedef	testmode34		irqm_cpu_it_en_set;

//----------------------------------------------//
// irqm_cpu_it_en_clr
//----------------------------------------------//
//--------------------------------------
#define	TM_R35					0xD00 + REG_OFFSET
#define	IRQM_CPU_IT_EN_CLR		TM_R35
//--------------------------------------
typedef union testmode35_u
{
	struct bitField_s									//
	{													// TM_R35 bitmap...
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

	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode35_u()						{ init(0); }																			// instance initializer (consturctor)
	testmode35_u(unsigned long c)		{ init(c); }																			// instance initializer (consturctor)
	testmode35_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = IRQM_CPU_IT_EN_CLR; return this; }	// clear everything and set the address
	testmode35_u *clr(void)			{ frame.fields.content = 0; return this; }													// just clear the bits, leaving the address intact
	testmode35_u *reset(void)			{ return clr(); }																		// all bits default to "cleared" for this register//

} testmode35;
typedef	testmode35		irqm_cpu_it_en_clr;

//----------------------------------------------//
// irqm_pdsp_it_en
//----------------------------------------------//
//--------------------------------------
#define	TM_R36					0xD04 + REG_OFFSET
#define	IRQM_PDSP_IT_EN			TM_R36
//--------------------------------------
typedef union testmode36_u
{
	struct bitField_s									//
	{													// TM_R36 bitmap...
		unsigned long	cm_it_en						:1;			// [0]			- Enable PDSP interrupt from AdcCur
		unsigned long	pwm_it_en						:1;			// [1]			- Enable PDSP interrupt from Pwm
		unsigned long	int_it_en						:1;			// [2]			- Enable PDSP interrupt
		unsigned long	vbb_it_en						:1;			// [3]			- Enable PDSP interrupt from ADC VBB
		unsigned long									:28;		// [31:4]			- [undefined bits]

	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode36_u()						{ init(0); }																			// instance initializer (consturctor)
	testmode36_u(unsigned long c)		{ init(c); }																			// instance initializer (consturctor)
	testmode36_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = IRQM_PDSP_IT_EN; return this; }		// clear everything and set the address
	testmode36_u *clr(void)			{ frame.fields.content = 0; return this; }													// just clear the bits, leaving the address intact
	testmode36_u *reset(void)			{ return clr(); }																		// all bits default to "cleared" for this register//

} testmode36;
typedef	testmode36		irqm_pdsp_it_en;

//----------------------------------------------//
// irqm_it_req
//----------------------------------------------//
//--------------------------------------
#define	TM_R37					0xD08 + REG_OFFSET
#define	IRQM_IT_REQ				TM_R37
//--------------------------------------
typedef union testmode37_u
{
	struct bitField_s									//
	{													// TM_R37 bitmap...
		unsigned long	pdsp_it_req						:1;			// [0]			- Write 1, to request PDSP interrupt
		unsigned long	cpu_it_req						:1;			// [1]			- Write 1, to request CPU interrupt
		unsigned long									:30;		// [31:2]			- [undefined bits]

	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode37_u()						{ init(0); }																			// instance initializer (consturctor)
	testmode37_u(unsigned long c)		{ init(c); }																			// instance initializer (consturctor)
	testmode37_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = IRQM_IT_REQ; return this; }			// clear everything and set the address
	testmode37_u *clr(void)			{ frame.fields.content = 0; return this; }													// just clear the bits, leaving the address intact
	testmode37_u *reset(void)			{ return clr(); }																		// all bits default to "cleared" for this register//

} testmode37;
typedef	testmode37		irqm_it_req;

//----------------------------------------------//
// ftm_ft_status
//----------------------------------------------//
//--------------------------------------
#define	TM_R38					0xD0C + REG_OFFSET
#define	FTM_FT_STATUS			TM_R38
//--------------------------------------
typedef union testmode38_u
{
	struct bitField_s										//
	{														// TM_R38 bitmap...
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

	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode38_u()						{ init(0); }																			// instance initializer (consturctor)
	testmode38_u(unsigned long c)		{ init(c); }																			// instance initializer (consturctor)
	testmode38_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = FTM_FT_STATUS; return this; }		// clear everything and set the address
	testmode38_u *clr(void)			{ frame.fields.content = 0; return this; }													// just clear the bits, leaving the address intact
	testmode38_u *reset(void)			{ return clr(); }																		// all bits default to "cleared" for this register//

} testmode38;
typedef	testmode38		ftm_ft_status;

//----------------------------------------------//
// ftm_ft_en
//----------------------------------------------//
//--------------------------------------
#define	TM_R39				0xD10 + REG_OFFSET
#define	FTM_FT_EN			TM_R39
//--------------------------------------
typedef union testmode39_u
{
	struct bitField_s										//
	{														// TM_R39 bitmap...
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

	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode39_u()						{ init(0); }																			// instance initializer (consturctor)
	testmode39_u(unsigned long c)		{ init(c); }																			// instance initializer (consturctor)
	testmode39_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = FTM_FT_EN; return this; }			// clear everything and set the address
	testmode39_u *clr(void)			{ frame.fields.content = 0; return this; }													// just clear the bits, leaving the address intact
	testmode39_u *reset(void)			{ return clr(); }																		// all bits default to "cleared" for this register//

} testmode39;
typedef	testmode39		ftm_ft_en;

//----------------------------------------------//
// fg_nflt_ctrl
//----------------------------------------------//
//--------------------------------------
#define	TM_R40				0xD14 + REG_OFFSET
#define	FG_NFLT_CTRL		TM_R40
//--------------------------------------
typedef union testmode40_u
{
	struct bitField_s										//
	{														// TM_R40 bitmap...
		unsigned long	fg_set								:1;			// [0]			- set FG/RD output to 1
		unsigned long	fg_clr								:1;			// [1]			- set FG/RD output to 0
		unsigned long	fg_tgl								:1;			// [2]			- toggle FG/RD output
		unsigned long	nflt_set							:1;			// [3]			- set nFLT output to 1
		unsigned long	nflt_clr							:1;			// [4]			- set nFLT output to 0
		unsigned long	nflt_tgl							:1;			// [5]			- toggle nFLT output
		unsigned long										:26;		// [31:6]		- [undefined bits]

	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode40_u()						{ init(0); }																			// instance initializer (consturctor)
	testmode40_u(unsigned long c)		{ init(c); }																			// instance initializer (consturctor)
	testmode40_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = FG_NFLT_CTRL; return this; }			// clear everything and set the address
	testmode40_u *clr(void)			{ frame.fields.content = 0; return this; }													// just clear the bits, leaving the address intact
	testmode40_u *reset(void)			{ return clr(); }																		// all bits default to "cleared" for this register//

} testmode40;
typedef	testmode40		fg_nflt_ctrl;

//----------------------------------------------//
// code_patch_addr
//----------------------------------------------//
//--------------------------------------
#define	TM_R41				0xD18 + REG_OFFSET
#define	CODE_PATCH_ADDR		TM_R41
//--------------------------------------
typedef union testmode41_u
{
	struct bitField_s										//
	{														// TM_R41 bitmap...
		unsigned long	addr								:32;		// [31:0]		- Address which should be patch
	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode41_u()						{ init(0); }																			// instance initializer (consturctor)
	testmode41_u(unsigned long c)		{ init(c); }																			// instance initializer (consturctor)
	testmode41_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = CODE_PATCH_ADDR; return this; }		// clear everything and set the address
	testmode41_u *clr(void)			{ frame.fields.content = 0; return this; }													// just clear the bits, leaving the address intact
	testmode41_u *reset(void)			{ return clr(); }																		// all bits default to "cleared" for this register//

} testmode41;
typedef	testmode41		code_patch_addr;

//----------------------------------------------//
// code_patch_data
//----------------------------------------------//
//--------------------------------------
#define	TM_R42				0xD1C + REG_OFFSET
#define	CODE_PATCH_DATA		TM_R42
//--------------------------------------
typedef union testmode42_u
{
	struct bitField_s										//
	{														// TM_R42 bitmap...
		unsigned long	addr								:32;		// [31:0]		- Data which should patch
	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode42_u()						{ init(0); }																			// instance initializer (consturctor)
	testmode42_u(unsigned long c)		{ init(c); }																			// instance initializer (consturctor)
	testmode42_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = CODE_PATCH_DATA; return this; }		// clear everything and set the address
	testmode42_u *clr(void)			{ frame.fields.content = 0; return this; }													// just clear the bits, leaving the address intact
	testmode42_u *reset(void)			{ return clr(); }																		// all bits default to "cleared" for this register//

} testmode42;
typedef	testmode42		code_patch_data;

//----------------------------------------------//
// adc_cfg
//----------------------------------------------//
//--------------------------------------
#define	TM_R43				0xD20 + REG_OFFSET
#define	ADC_CFG				TM_R43
//--------------------------------------
typedef union testmode43_u
{
	struct bitField_s										//
	{														// TM_R43 bitmap...
		unsigned long	smplt								:6;			// [5:0]		- Sample time
		unsigned long										:26;		// [31:6]		- [undefined bits]
	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode43_u()						{ init(0); }																			// instance initializer (consturctor)
	testmode43_u(unsigned long c)		{ init(c); }																			// instance initializer (consturctor)
	testmode43_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = ADC_CFG; return this; }			// clear everything and set the address
	testmode43_u *clr(void)			{ frame.fields.content = 0; return this; }													// just clear the bits, leaving the address intact
	testmode43_u *reset(void)			{ return clr(); }																		// all bits default to "cleared" for this register//

} testmode43;
typedef	testmode43		adc_cfg;


//----------------------------------------------//
// adc_ctrl
//----------------------------------------------//
//--------------------------------------
#define	TM_R44				0xD24 + REG_OFFSET
#define	ADC_CTRL			TM_R44
//--------------------------------------
typedef union testmode44_u
{
	struct bitField_s										//
	{														// TM_R44 bitmap...
		unsigned long	eoc									:1;			// [0]			- End Of Conversion
		unsigned long	eoa									:1;			// [1]			- End Of Acquisition
		unsigned long	soc									:1;			// [2]			- Start of conversion
		unsigned long										:29;		// [31:3]		- [undefined bits]
	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode44_u()						{ init(0); }																			// instance initializer (consturctor)
	testmode44_u(unsigned long c)		{ init(c); }																			// instance initializer (consturctor)
	testmode44_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = ADC_CTRL; return this; }				// clear everything and set the address
	testmode44_u *clr(void)			{ frame.fields.content = 0; return this; }													// just clear the bits, leaving the address intact
	testmode44_u *reset(void)			{ return clr(); }																		// all bits default to "cleared" for this register//

} testmode44;
typedef	testmode44		adc_ctrl;

//----------------------------------------------//
// adc_result
//----------------------------------------------//
//--------------------------------------
#define	TM_R45				0xD28 + REG_OFFSET
#define	ADC_RESULT			TM_R45
//--------------------------------------
typedef union testmode45_u
{
	struct bitField_s										//
	{														// TM_R45 bitmap...
		unsigned long	data								:12;		// [11:0]		- Reconstructed Data Output
		unsigned long										:20;		// [31:12]		- [undefined bits]
	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode45_u()						{ init(0); }																			// instance initializer (consturctor)
	testmode45_u(unsigned long c)		{ init(c); }																			// instance initializer (consturctor)
	testmode45_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = ADC_RESULT; return this; }			// clear everything and set the address
	testmode45_u *clr(void)			{ frame.fields.content = 0; return this; }													// just clear the bits, leaving the address intact
	testmode45_u *reset(void)			{ return clr(); }																		// all bits default to "cleared" for this register//

} testmode45;
typedef	testmode45		adc_result;

//----------------------------------------------//
// per_enable
//----------------------------------------------//
//--------------------------------------
#define	TM_R46				0xD2C + REG_OFFSET
#define	PER_ENABLE			TM_R46
//--------------------------------------
typedef union testmode46_u
{
	struct bitField_s										//
	{														// TM_R46 bitmap...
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
	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode46_u()						{ init(0); }																			// instance initializer (consturctor)
	testmode46_u(unsigned long c)		{ init(c); }																			// instance initializer (consturctor)
	testmode46_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = PER_ENABLE; return this; }			// clear everything and set the address
	testmode46_u *clr(void)			{ frame.fields.content = 0; return this; }													// just clear the bits, leaving the address intact
	testmode46_u *reset(void)			{ return clr(); }																		// all bits default to "cleared" for this register//

} testmode46;
typedef	testmode46		per_enable;

//----------------------------------------------//
// per_enable_set
//----------------------------------------------//
//--------------------------------------
#define	TM_R47				0xD30 + REG_OFFSET
#define	PER_ENABLE_SET		TM_R47
//--------------------------------------
typedef union testmode47_u
{
	struct bitField_s										//
	{														// TM_R47 bitmap...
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
	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode47_u()						{ init(0); }																			// instance initializer (consturctor)
	testmode47_u(unsigned long c)		{ init(c); }																			// instance initializer (consturctor)
	testmode47_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = PER_ENABLE_SET; return this; }		// clear everything and set the address
	testmode47_u *clr(void)			{ frame.fields.content = 0; return this; }													// just clear the bits, leaving the address intact
	testmode47_u *reset(void)			{ return clr(); }																		// all bits default to "cleared" for this register//

} testmode47;
typedef	testmode47		per_enable_set;

//----------------------------------------------//
// per_enable_clr
//----------------------------------------------//
//--------------------------------------
#define	TM_R48				0xD34 + REG_OFFSET
#define	PER_ENABLE_CLR		TM_R48
//--------------------------------------
typedef union testmode48_u
{
	struct bitField_s										//
	{														// TM_R48 bitmap...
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
	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode48_u()						{ init(0); }																			// instance initializer (consturctor)
	testmode48_u(unsigned long c)		{ init(c); }																			// instance initializer (consturctor)
	testmode48_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = PER_ENABLE_CLR; return this; }		// clear everything and set the address
	testmode48_u *clr(void)			{ frame.fields.content = 0; return this; }													// just clear the bits, leaving the address intact
	testmode48_u *reset(void)			{ return clr(); }																		// all bits default to "cleared" for this register//

} testmode48;
typedef	testmode48		per_enable_clr;

//----------------------------------------------//
// pin_ctrl
//----------------------------------------------//
//--------------------------------------
#define	TM_R49				0xD38 + REG_OFFSET
#define	PIN_CTRL			TM_R49
//--------------------------------------
typedef union testmode49_u
{
	struct bitField_s										//
	{														// TM_R49 bitmap...
		unsigned long	pwm_pup_dis							:1;			// [0]			- PWM/SPD pin pull-up disable
		unsigned long	fg_pup_dis							:1;			// [1]			- FG/RD pin pull-up disable
		unsigned long	nflt_pup_dis						:1;			// [2]			- nFLT pin pull-up disable
		unsigned long	cs_pup_dis							:1;			// [3]			- CS pull-up disable
		unsigned long	mosi_pup_dis						:1;			// [4]			- MOSI pull-up disable
		unsigned long										:27;		// [31:5]		- [undefined bits]

	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode49_u()						{ init(0); }																			// instance initializer (consturctor)
	testmode49_u(unsigned long c)		{ init(c); }																			// instance initializer (consturctor)
	testmode49_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = PIN_CTRL; return this; }				// clear everything and set the address
	testmode49_u *clr(void)			{ frame.fields.content = 0; return this; }													// just clear the bits, leaving the address intact
	testmode49_u *reset(void)			{ return clr(); }																		// all bits default to "cleared" for this register//

} testmode49;
typedef	testmode49		pin_ctrl;

//----------------------------------------------//
// system_ctrl
//----------------------------------------------//
//--------------------------------------
#define	TM_R50				0xD3C + REG_OFFSET
#define	SYSTEM_CTRL			TM_R50
//--------------------------------------
typedef union testmode50_u
{
	struct bitField_s										//
	{														// TM_R50 bitmap...
		unsigned long	pdsp_restart						:1;			// [0]			- Write 1 to Restart PDSP, 0 has no effect
		unsigned long	sleep								:1;			// [1]			- Write 1 to sleep
		unsigned long	cpu_en								:1;			// [2]			- Enable CPU
		unsigned long	cpu_rst								:1;			// [3]			- write 1 to reqeusts a reset strobe for the CPU (CPU resets and starts runnig by the next clock cycle). 
																			// write 0 - has no effect 
																			// 0 - CPU works read always as 0
		unsigned long										:28;		// [31:4]		- [undefined bits]

	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode50_u()						{ init(0); }																			// instance initializer (consturctor)
	testmode50_u(unsigned long c)		{ init(c); }																			// instance initializer (consturctor)
	testmode50_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = SYSTEM_CTRL; return this; }			// clear everything and set the address
	testmode50_u *clr(void)			{ frame.fields.content = 0; return this; }													// just clear the bits, leaving the address intact
	testmode50_u *reset(void)			{ return clr(); }																		// all bits default to "cleared" for this register//

} testmode50;
typedef	testmode50		system_ctrl;

//----------------------------------------------//
// watchdog_ctrl
//----------------------------------------------//
//--------------------------------------
#define	TM_R51					0xD40 + REG_OFFSET
#define	WATCHDOG_CTRL			TM_R51
//--------------------------------------
typedef union testmode51_u
{
	struct bitField_s										//
	{														// TM_R51 bitmap...
		unsigned long	watchdog_load						:12;		// [11:0]		- Contains data which is load into the watchdog counter by acknowledge
		unsigned long	watchdog_ack						:1;			// [12]			- Write 1 to acknowledge watchdog, 0 - has no effect
		unsigned long										:19;		// [31:13]		- [undefined bits]

	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode51_u()						{ init(0); }																			// instance initializer (consturctor)
	testmode51_u(unsigned long c)		{ init(c); }																			// instance initializer (consturctor)
	testmode51_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = WATCHDOG_CTRL; return this; }		// clear everything and set the address
	testmode51_u *clr(void)			{ frame.fields.content = 0; return this; }													// just clear the bits, leaving the address intact
	testmode51_u *reset(void)			{ return clr(); }																		// all bits default to "cleared" for this register//

} testmode51;
typedef	testmode51		watchdog_ctrl;

//----------------------------------------------//
// sys_status
//----------------------------------------------//
//--------------------------------------
#define	TM_R52				0xD44 + REG_OFFSET
#define	SYS_STATUS			TM_R52
//--------------------------------------
typedef union testmode52_u
{
	struct bitField_s										//
	{														// TM_R52 bitmap...
		unsigned long	vana_ok								:1;			// [0]			- VREG3.3V OK
		unsigned long	vio_ok								:1;			// [1]			- VREG5V OK
		unsigned long	rco_rosc_open						:1;			// [2]			- Fault signal. External R is not present or high impedance at ROSC pin
		unsigned long	rco_rosc_short_vpos_gnd				:1;			// [3]			- Goes high if ROSC is shorted to ground or VPOS.
		unsigned long	serial_en							:1;			// [4]			- To digital test mux
		unsigned long	rco_rint_sel						:1;			// [5]			- To dig test mux. Indicates if internal R is selected based on clk_control & iosc_sel.
		unsigned long	sfsm_error							:3;			// [8:6]		- 0 - startup fsm either running, or finished successfully;
																						//1 - Indicates that startup dma was not able to copy trim data, reset should be requested;
																						//2 - CPU RAM BIST failed, see sfsm_trans_cnt and sfsm_march_num for more details;
																						//3 - Rom Bist Error;
																						//4 - CPU ROM BIST failed;
																						//5 - PDSP ROM BIST failed
		unsigned long	sfsm_march_num						:3;			// [11:9]		- number of the March when error occurs, valid only if sfsm_error == 2 or 3
		unsigned long	sfsm_error_type						:1;			// [12]			- 0 - peripheral error, 
																						//1 - March error, 
																						//valid if sfsm_error != 0
		unsigned long										:3;			// [15:13]		- [undefined bits]
		unsigned long	sfsm_trans_cnt						:16;		// [31:16]		- address of the corresponding data to the error, valid if sfsm_error!=0
	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode52_u()						{ init(0); }																			// instance initializer (consturctor)
	testmode52_u(unsigned long c)		{ init(c); }																			// instance initializer (consturctor)
	testmode52_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = SYS_STATUS; return this; }			// clear everything and set the address
	testmode52_u *clr(void)			{ frame.fields.content = 0; return this; }													// just clear the bits, leaving the address intact
	testmode52_u *reset(void)			{ return clr(); }																		// all bits default to "cleared" for this register//

} testmode52;
typedef	testmode52		sys_status;

//----------------------------------------------//
// ana_cfg
//----------------------------------------------//
//--------------------------------------
#define	TM_R53				0xD48 + REG_OFFSET
#define	ANA_CFG				TM_R53
//--------------------------------------
typedef union testmode53_u
{
	struct bitField_s										//
	{														// TM_R53 bitmap...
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
	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode53_u()						{ init(0); }																			// instance initializer (consturctor)
	testmode53_u(unsigned long c)		{ init(c); }																			// instance initializer (consturctor)
	testmode53_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = ANA_CFG; return this; }				// clear everything and set the address
	testmode53_u *clr(void)			{ frame.fields.content = 0; return this; }													// just clear the bits, leaving the address intact
	testmode53_u *reset(void)			{ return clr(); }																		// all bits default to "cleared" for this register//

} testmode53;
typedef	testmode53		ana_cfg;

//----------------------------------------------//
// sys_timer_cfg
//----------------------------------------------//
//--------------------------------------
#define	TM_R54					0xD4C + REG_OFFSET
#define	SYS_TIMER_CFG			TM_R54
//--------------------------------------
typedef union testmode54_u
{
	struct bitField_s										//
	{														// TM_R54 bitmap...
		unsigned long	clk_sel								:3;			// [2:0]		- select clock enable for system counter:
																						//0 - increments every clock cycle,
																						//1 - increments every ~1.031us,
																						//2 - increments every ~10.311us,
																						//3 - increments every ~103.111us,
																						//4 - increments every ~1031.111us,
																						//5-7 - no clock
		unsigned long										:29;		// [31:3]		- [undefined bits]

	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode54_u()						{ init(0); }																			// instance initializer (consturctor)
	testmode54_u(unsigned long c)		{ init(c); }																			// instance initializer (consturctor)
	testmode54_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = SYS_TIMER_CFG; return this; }		// clear everything and set the address
	testmode54_u *clr(void)			{ frame.fields.content = 0; return this; }													// just clear the bits, leaving the address intact
	testmode54_u *reset(void)			{ return clr(); }																		// all bits default to "cleared" for this register//

} testmode54;
typedef	testmode54		sys_timer_cfg;

//----------------------------------------------//
// sys_timer
//----------------------------------------------//
//--------------------------------------
#define	TM_R55					0xD50 + REG_OFFSET
#define	SYS_TIMER				TM_R55
//--------------------------------------
typedef union testmode55_u
{
	struct bitField_s										//
	{														// TM_R55 bitmap...
		unsigned long	cnt									:16;			// [15:0]		- Write to initialize system timer, read to get sys timer value
		unsigned long	load								:16;			// [31:16]		- Data, which are wriiten into the system timer counter by every overflow:

	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode55_u()						{ init(0); }																			// instance initializer (consturctor)
	testmode55_u(unsigned long c)		{ init(c); }																			// instance initializer (consturctor)
	testmode55_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = SYS_TIMER; return this; }			// clear everything and set the address
	testmode55_u *clr(void)			{ frame.fields.content = 0; return this; }													// just clear the bits, leaving the address intact
	testmode55_u *reset(void)			{ return clr(); }																		// all bits default to "cleared" for this register//

} testmode55;
typedef	testmode55		sys_timer;

//----------------------------------------------//
// ipd_ctrl0
//----------------------------------------------//
//--------------------------------------
#define	TM_R56					0xD54 + REG_OFFSET
#define	IPD_CTRL0				TM_R56
//--------------------------------------
typedef union testmode56_u
{
	struct bitField_s										//
	{														// TM_R56 bitmap...
		unsigned long	ipd_dac_code						:6;			// [5:0]		- IPD DAC configuration
		unsigned long	ipd_hw_en							:1;			// [6]			- Enables IPD comparator
		unsigned long										:25;		// [31:7]		- [undefined bits]

	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode56_u()						{ init(0); }																			// instance initializer (consturctor)
	testmode56_u(unsigned long c)		{ init(c); }																			// instance initializer (consturctor)
	testmode56_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = IPD_CTRL0; return this; }			// clear everything and set the address
	testmode56_u *clr(void)			{ frame.fields.content = 0; return this; }													// just clear the bits, leaving the address intact
	testmode56_u *reset(void)			{ return clr(); }																		// all bits default to "cleared" for this register//

} testmode56;
typedef	testmode56		ipd_ctrl0;

//----------------------------------------------//
// ipd_status0
//----------------------------------------------//
//--------------------------------------
#define	TM_R57					0xD58 + REG_OFFSET
#define	IPD_STATUS0				TM_R57
//--------------------------------------
typedef union testmode57_u
{
	struct bitField_s										//
	{														// TM_R57 bitmap...
		unsigned long	ipd_comp							:1;			// [0]			- IPD DAC configuration
		unsigned long										:31;		// [31:1]		- [undefined bits]

	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode57_u()						{ init(0); }																			// instance initializer (consturctor)
	testmode57_u(unsigned long c)		{ init(c); }																			// instance initializer (consturctor)
	testmode57_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = IPD_STATUS0; return this; }			// clear everything and set the address
	testmode57_u *clr(void)			{ frame.fields.content = 0; return this; }													// just clear the bits, leaving the address intact
	testmode57_u *reset(void)			{ return clr(); }																		// all bits default to "cleared" for this register//

} testmode57;
typedef	testmode57		ipd_status0;

//----------------------------------------------//
// bemf_ctrl
//----------------------------------------------//
//--------------------------------------
#define	TM_R58					0xD5C + REG_OFFSET
#define	BEMF_CTRL				TM_R58
//--------------------------------------
typedef union testmode58_u
{
	struct bitField_s										//
	{														// TM_R58 bitmap...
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

	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode58_u()						{ init(0); }																			// instance initializer (consturctor)
	testmode58_u(unsigned long c)		{ init(c); }																			// instance initializer (consturctor)
	testmode58_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = BEMF_CTRL; return this; }			// clear everything and set the address
	testmode58_u *clr(void)			{ frame.fields.content = 0; return this; }													// just clear the bits, leaving the address intact
	testmode58_u *reset(void)			{ return clr(); }																		// all bits default to "cleared" for this register//

} testmode58;
typedef	testmode58		bemf_ctrl;

//----------------------------------------------//
// bemf_mux
//----------------------------------------------//
//--------------------------------------
#define	TM_R59					0xD60 + REG_OFFSET
#define	BEMF_MUX				TM_R59
//--------------------------------------
typedef union testmode59_u
{
	struct bitField_s										//
	{														// TM_R59 bitmap...
		unsigned long	bemf_mux_sel						:3;			// [2:0]		- Choose the phase for bemf comparator:
																						//001 - phase A,
																						//010 - phase B,
																						//100 - phase C
		unsigned long										:29;		// [31:3]		- [undefined bits]

	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode59_u()						{ init(0); }																			// instance initializer (consturctor)
	testmode59_u(unsigned long c)		{ init(c); }																			// instance initializer (consturctor)
	testmode59_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = BEMF_MUX; return this; }				// clear everything and set the address
	testmode59_u *clr(void)			{ frame.fields.content = 0; return this; }													// just clear the bits, leaving the address intact
	testmode59_u *reset(void)			{ return clr(); }																		// all bits default to "cleared" for this register//

} testmode59;
typedef	testmode59		bemf_mux;

//----------------------------------------------//
// bemf_status0
//----------------------------------------------//
//--------------------------------------
#define	TM_R60					0xD64 + REG_OFFSET
#define	BEMF_STATUS0			TM_R60
//--------------------------------------
typedef union testmode60_u
{
	struct bitField_s										//
	{														// TM_R60 bitmap...
		unsigned long	bemf_deb_comp						:1;			// [0]		- Bemf comparator after debouncer observe point
		unsigned long	bemf_comp							:1;			// [1]		- Bemf comparator observe point
		unsigned long										:30;		// [31:2]	- [undefined bits]

	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode60_u()						{ init(0); }																			// instance initializer (consturctor)
	testmode60_u(unsigned long c)		{ init(c); }																			// instance initializer (consturctor)
	testmode60_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = BEMF_STATUS0; return this; }			// clear everything and set the address
	testmode60_u *clr(void)			{ frame.fields.content = 0; return this; }													// just clear the bits, leaving the address intact
	testmode60_u *reset(void)			{ return clr(); }																		// all bits default to "cleared" for this register//

} testmode60;
typedef	testmode60		bemf_status0;

//----------------------------------------------//
// vds_cfg
//----------------------------------------------//
//--------------------------------------
#define	TM_R61					0xD68 + REG_OFFSET
#define	VDS_CFG					TM_R61
//--------------------------------------
typedef union testmode61_u
{
	struct bitField_s										//
	{														// TM_R61 bitmap...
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

	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode61_u()						{ init(0); }																			// instance initializer (consturctor)
	testmode61_u(unsigned long c)		{ init(c); }																			// instance initializer (consturctor)
	testmode61_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = VDS_CFG; return this; }			// clear everything and set the address
	testmode61_u *clr(void)			{ frame.fields.content = 0; return this; }													// just clear the bits, leaving the address intact
	testmode61_u *reset(void)			{ return clr(); }																		// all bits default to "cleared" for this register//

} testmode61;
typedef	testmode61		vds_cfg;

//----------------------------------------------//
// sag_cfg
//----------------------------------------------//
//--------------------------------------
#define	TM_R62					0xD6C + REG_OFFSET
#define	SAG_CFG					TM_R62
//--------------------------------------
typedef union testmode62_u
{
	struct bitField_s										//
	{														// TM_R62 bitmap...
		unsigned long	csa_gain							:1;			// [0]			- Current sense Amplifier Gain
																						//csa_gain = 1'b0 - Gain = 20
																						//csa_gain = 1'b1 - Gain = 10
																						//(bit at analog level is GAIN10)
		unsigned long										:31;		// [31:1]		- [undefined bits]

	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode62_u()						{ init(0); }																			// instance initializer (consturctor)
	testmode62_u(unsigned long c)		{ init(c); }																			// instance initializer (consturctor)
	testmode62_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = SAG_CFG; return this; }				// clear everything and set the address
	testmode62_u *clr(void)			{ frame.fields.content = 0; return this; }													// just clear the bits, leaving the address intact
	testmode62_u *reset(void)			{ return clr(); }																		// all bits default to "cleared" for this register//

} testmode62;
typedef	testmode62		sag_cfg;

//----------------------------------------------//
// ee_timing
//----------------------------------------------//
//--------------------------------------
#define	TM_R63					0xD70 + REG_OFFSET
#define	EE_TIMING				TM_R63
//--------------------------------------
typedef union testmode63_u
{
	struct bitField_s										//
	{														// TM_R63 bitmap...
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

	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode63_u()						{ init(0); }																			// instance initializer (consturctor)
	testmode63_u(unsigned long c)		{ init(c); }																			// instance initializer (consturctor)
	testmode63_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = EE_TIMING; return this; }			// clear everything and set the address
	testmode63_u *clr(void)			{ frame.fields.content = 0; return this; }													// just clear the bits, leaving the address intact
	testmode63_u *reset(void)			{ return clr(); }																		// all bits default to "cleared" for this register//

} testmode63;
typedef	testmode63		ee_timing;

//----------------------------------------------//
// ee0_status
//----------------------------------------------//
//--------------------------------------
#define	TM_R64					0xD74 + REG_OFFSET
#define	EE0_STATUS				TM_R64
//--------------------------------------
typedef union testmode64_u
{
	struct bitField_s										//
	{														// TM_R64 bitmap...
		unsigned long										:6;			// [5:0]		- [undefined bits]
		unsigned long	ee0_cp_err							:1;			// [6]			- Write 1 to clear, TRIM EEPROM: Charge pump voltage ramp error(failure sequence of voltage comparators toggling)
		unsigned long	ee0_secded_err						:2;			// [8:7]		- Write 1 to clear, TRIM EEPROM: secded check error flags: eeprom_secded_err_o[0] - SEC, eeprom_secded_err_o[1] - DED
		unsigned long	ee0_err_mem_nrdy					:1;			// [9]			- Write 1 to clear, TRIM EEPROM: Error flag, while accessing to a busy memory
		unsigned long	ee0_status							:2;			// [11:10]		- TRIM EEPROM: Memory status output 
																						//2'b00 - Ready, 
																						//2'b01 - Busy, 
																						//2'b10 - Standby
		unsigned long										:20;		// [31:12]		- [undefined bits]

	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode64_u()						{ init(0); }																			// instance initializer (consturctor)
	testmode64_u(unsigned long c)		{ init(c); }																			// instance initializer (consturctor)
	testmode64_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = EE0_STATUS; return this; }			// clear everything and set the address
	testmode64_u *clr(void)			{ frame.fields.content = 0; return this; }													// just clear the bits, leaving the address intact
	testmode64_u *reset(void)			{ return clr(); }																		// all bits default to "cleared" for this register//

} testmode64;
typedef	testmode64		ee0_status;

//----------------------------------------------//
// ee0_ctrl
//----------------------------------------------//
//--------------------------------------
#define	TM_R65					0xD78 + REG_OFFSET
#define	EE0_CTRL				TM_R65
//--------------------------------------
typedef union testmode65_u
{
	struct bitField_s										//
	{														// TM_R65 bitmap...
		unsigned long										:3;			// [2:0]		- [undefined bits]
		unsigned long	ee0_wr_mode_sel						:2;			// [4:3]		- TRIM EEPROM: Write access type select
		unsigned long	ee0_stndby_en						:1;			// [5]			- TRIM EEPROM: EEPROM Enable/stndby pin
		unsigned long										:26;		// [31:6]		- [undefined bits]

	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode65_u()						{ init(0); }																			// instance initializer (consturctor)
	testmode65_u(unsigned long c)		{ init(c); }																			// instance initializer (consturctor)
	testmode65_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = EE0_CTRL; return this; }				// clear everything and set the address
	testmode65_u *clr(void)			{ frame.fields.content = 0; return this; }													// just clear the bits, leaving the address intact
	testmode65_u *reset(void)			{ return clr(); }																		// all bits default to "cleared" for this register//

} testmode65;
typedef	testmode65		ee0_ctrl;

//----------------------------------------------//
// ana_test0
//----------------------------------------------//
//--------------------------------------
#define	TM_R66					0xD7C + REG_OFFSET
#define	ANA_TEST0				TM_R66
//--------------------------------------
typedef union testmode66_u
{
	struct bitField_s										//
	{														// TM_R66 bitmap...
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

	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode66_u()						{ init(0); }																			// instance initializer (consturctor)
	testmode66_u(unsigned long c)		{ init(c); }																			// instance initializer (consturctor)
	testmode66_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = ANA_TEST0; return this; }			// clear everything and set the address
	testmode66_u *clr(void)			{ frame.fields.content = 0; return this; }													// just clear the bits, leaving the address intact
	testmode66_u *reset(void)			{ return clr(); }																		// all bits default to "cleared" for this register//

} testmode66;
typedef	testmode66		ana_test0;

//----------------------------------------------//
// ana_test1
//----------------------------------------------//
//--------------------------------------
#define	TM_R67					0xD80 + REG_OFFSET //(Register 2100)
#define	ANA_TEST1				TM_R67
//--------------------------------------
typedef union testmode67_u
{
	struct bitField_s										//
	{														// TM_R67 bitmap...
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

	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode67_u()						{ init(0); }																			// instance initializer (consturctor)
	testmode67_u(unsigned long c)		{ init(c); }																			// instance initializer (consturctor)
	testmode67_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = ANA_TEST1; return this; }			// clear everything and set the address
	testmode67_u *clr(void)			{ frame.fields.content = 0; return this; }													// just clear the bits, leaving the address intact
	testmode67_u *reset(void)			{ return clr(); }																		// all bits default to "cleared" for this register//

} testmode67;
typedef	testmode67		ana_test1;

//----------------------------------------------//
// ana_test2
//----------------------------------------------//
//--------------------------------------
#define	TM_R68					0xD84 + REG_OFFSET //Register 2104
#define	ANA_TEST2				TM_R68
//--------------------------------------
typedef union testmode68_u
{
	struct bitField_s										//
	{														// TM_R68 bitmap...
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

	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode68_u()						{ init(0); }																			// instance initializer (consturctor)
	testmode68_u(unsigned long c)		{ init(c); }																			// instance initializer (consturctor)
	testmode68_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = ANA_TEST2; return this; }			// clear everything and set the address
	testmode68_u *clr(void)			{ frame.fields.content = 0; return this; }													// just clear the bits, leaving the address intact
	testmode68_u *reset(void)			{ return clr(); }																		// all bits default to "cleared" for this register//

} testmode68;
typedef	testmode68		ana_test2;

//----------------------------------------------//
// ana_test3
//----------------------------------------------//
//--------------------------------------
#define	TM_R69					0xD88 + REG_OFFSET
#define	ANA_TEST3				TM_R69
//--------------------------------------
typedef union testmode69_u
{
	struct bitField_s										//
	{														// TM_R69 bitmap...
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


	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode69_u()						{ init(0); }																			// instance initializer (consturctor)
	testmode69_u(unsigned long c)		{ init(c); }																			// instance initializer (consturctor)
	testmode69_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = ANA_TEST3; return this; }			// clear everything and set the address
	testmode69_u *clr(void)			{ frame.fields.content = 0; return this; }													// just clear the bits, leaving the address intact
	testmode69_u *reset(void)			{ return clr(); }																		// all bits default to "cleared" for this register//

} testmode69;
typedef	testmode69		ana_test3;

//----------------------------------------------//
// dft_dmux_in
//----------------------------------------------//
//--------------------------------------
#define	TM_R70					0xD8C + REG_OFFSET
#define	DFT_DMUX_IN				TM_R70
//--------------------------------------
typedef union testmode70_u
{
	struct bitField_s										//
	{														// TM_R70 bitmap...
		unsigned long	dmux0								:1;			// [0]			- Digital input for DMUX3, DMUX2, DMUX1 and DMUX0
		unsigned long	dmux1								:1;			// [1]			- Digital input for DMUX3, DMUX2, DMUX1 and DMUX0
		unsigned long	dmux2								:1;			// [2]			- Digital input for DMUX3, DMUX2, DMUX1 and DMUX0
		unsigned long	dmux3								:1;			// [3]			- Digital input for DMUX3, DMUX2, DMUX1 and DMUX0
		unsigned long										:28;		// [31:4]		- [undefined bits]


	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode70_u()						{ init(0); }																			// instance initializer (consturctor)
	testmode70_u(unsigned long c)		{ init(c); }																			// instance initializer (consturctor)
	testmode70_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = DFT_DMUX_IN; return this; }			// clear everything and set the address
	testmode70_u *clr(void)			{ frame.fields.content = 0; return this; }													// just clear the bits, leaving the address intact
	testmode70_u *reset(void)			{ return clr(); }																		// all bits default to "cleared" for this register//

} testmode70;
typedef	testmode70		dft_dmux_in;

//----------------------------------------------//
// dft_ctrl0
//----------------------------------------------//
//--------------------------------------
#define	TM_R71					0xD90 + REG_OFFSET
#define	DFT_CTRL0				TM_R71
//--------------------------------------
typedef union testmode71_u
{
	struct bitField_s										//
	{														// TM_R71 bitmap...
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


	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode71_u()						{ init(0); }																			// instance initializer (consturctor)
	testmode71_u(unsigned long c)		{ init(c); }																			// instance initializer (consturctor)
	testmode71_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = DFT_CTRL0; return this; }			// clear everything and set the address
	testmode71_u *clr(void)			{ frame.fields.content = 0; return this; }													// just clear the bits, leaving the address intact
	testmode71_u *reset(void)			{ return clr(); }																		// all bits default to "cleared" for this register//

} testmode71;
typedef	testmode71		dft_ctrl0;

//----------------------------------------------//
// dft_dmux
//----------------------------------------------//
//--------------------------------------
#define	TM_R72					0xD94 + REG_OFFSET
#define	DFT_DMUX				TM_R72
//--------------------------------------
typedef union testmode72_u
{
	struct bitField_s										//
	{														// TM_R72 bitmap...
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

	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode72_u()						{ init(0); }																			// instance initializer (consturctor)
	testmode72_u(unsigned long c)		{ init(c); }																			// instance initializer (consturctor)
	testmode72_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = DFT_DMUX; return this; }				// clear everything and set the address
	testmode72_u *clr(void)			{ frame.fields.content = 0; return this; }													// just clear the bits, leaving the address intact
	testmode72_u *reset(void)			{ return clr(); }																		// all bits default to "cleared" for this register//

} testmode72;
typedef	testmode72		dft_dmux;

//----------------------------------------------//
// dft_ee_cfg
//----------------------------------------------//
//--------------------------------------
#define	TM_R73					0xD98 + REG_OFFSET
#define	DFT_EE_CFG				TM_R73
//--------------------------------------
typedef union testmode73_u
{
	struct bitField_s										//
	{														// TM_R73 bitmap...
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

	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode73_u()						{ init(0); }																			// instance initializer (consturctor)
	testmode73_u(unsigned long c)		{ init(c); }																			// instance initializer (consturctor)
	testmode73_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = DFT_EE_CFG; return this; }			// clear everything and set the address
	testmode73_u *clr(void)			{ frame.fields.content = 0; return this; }													// just clear the bits, leaving the address intact
	testmode73_u *reset(void)			{ return clr(); }																		// all bits default to "cleared" for this register//

} testmode73;
typedef	testmode73		dft_ee_cfg;

//----------------------------------------------//
// dft_ee0_bist
//----------------------------------------------//
//--------------------------------------
#define	TM_R74					0xD9C + REG_OFFSET
#define	DFT_EE0_BIST			TM_R74
//--------------------------------------
typedef union testmode74_u
{
	struct bitField_s										//
	{														// TM_R74 bitmap...
		unsigned long	ee0_rbist_faulty_stage					:1;			// [0]				- EE0: Outputs faulty comparsion stage
		unsigned long	ee0_rbist_faulty_data_msb				:7;			// [7:1]			- EE0: Outputs faulty data[39:32] in case of error
		unsigned long	ee0_rbist_faulty_addr					:3;			// [10:8]			- EE0: Outputs faulty address in case of error
		unsigned long	ee0_rbist_status						:2;			// [12:11]			- EE0: Status vector of the last Read BIST operation
		unsigned long	ee0_rbist_exp_data						:2;			// [14:13]			- EE0: Expected data to be used while performing pattern checking
		unsigned long	ee0_rbist_comp_mode						:2;			// [16:15]			- EE0: Defines Read and compare mode (What should be performed while read BIST)
		unsigned long	ee0_rbist_mode							:2;			// [18:17]			- EE0: Defines Read BIST mode (Looping trhu mode)
		unsigned long											:14;		// [31:19]			- [undefined bits]

	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode74_u()						{ init(0); }																			// instance initializer (consturctor)
	testmode74_u(unsigned long c)		{ init(c); }																			// instance initializer (consturctor)
	testmode74_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = DFT_EE0_BIST; return this; }			// clear everything and set the address
	testmode74_u *clr(void)			{ frame.fields.content = 0; return this; }													// just clear the bits, leaving the address intact
	testmode74_u *reset(void)			{ return clr(); }																		// all bits default to "cleared" for this register//

} testmode74;
typedef	testmode74		dft_ee0_bist;

//----------------------------------------------//
// dft_ee0_bist_data
//----------------------------------------------//
//--------------------------------------
#define	TM_R75					0xDA0 + REG_OFFSET
#define	DFT_EE0_BIST_DATA		TM_R75
//--------------------------------------
typedef union testmode75_u
{
	struct bitField_s										//
	{														// TM_R75 bitmap...
		unsigned long	ee0_rbist_faulty_data_lsb					:32;			// [31:0]				- EE0: Outputs faulty data[31:0] in case of error

	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode75_u()						{ init(0); }																			// instance initializer (consturctor)
	testmode75_u(unsigned long c)		{ init(c); }																			// instance initializer (consturctor)
	testmode75_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = DFT_EE0_BIST; return this; }			// clear everything and set the address
	testmode75_u *clr(void)			{ frame.fields.content = 0; return this; }													// just clear the bits, leaving the address intact
	testmode75_u *reset(void)			{ return clr(); }																		// all bits default to "cleared" for this register//

} testmode75;
typedef	testmode75		dft_ee0_bist_data;

//----------------------------------------------//
// dft_ee1_bist
//----------------------------------------------//
//--------------------------------------
#define	TM_R76					0xDA4 + REG_OFFSET
#define	DFT_EE1_BIST			TM_R76
//--------------------------------------
typedef union testmode76_u
{
	struct bitField_s										//
	{														// TM_R76 bitmap...
		unsigned long	ee1_rbist_faulty_stage					:1;				// [0]				- EE1: Outputs faulty comparsion stage
		unsigned long	ee1_rbist_faulty_data_msb				:7;				// [7:1]			- EE1: Outputs faulty data[39:32] in case of error
		unsigned long	ee1_rbist_faulty_addr					:5;				// [12:8]			- EE1: Outputs faulty address in case of error
		unsigned long	ee1_rbist_status						:2;				// [14:13]			- EE1: Status vector of the last Read BIST operation
		unsigned long	ee1_rbist_exp_data						:2;				// [16:15]			- EE1: Expected data to be used while performing pattern checking
		unsigned long	ee1_rbist_comp_mode						:2;				// [18:17]			- EE1: Defines Read and compare mode (What should beperformed while read BIST
		unsigned long	ee1_rbist_mode							:2;				// [20:19]			- EE1: Defines Read BIST mode (Looping trhu mode)
		unsigned long											:11;			// [31:21]			- [undefined bits]

	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode76_u()						{ init(0); }																			// instance initializer (consturctor)
	testmode76_u(unsigned long c)		{ init(c); }																			// instance initializer (consturctor)
	testmode76_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = DFT_EE1_BIST; return this; }			// clear everything and set the address
	testmode76_u *clr(void)			{ frame.fields.content = 0; return this; }													// just clear the bits, leaving the address intact
	testmode76_u *reset(void)			{ return clr(); }																		// all bits default to "cleared" for this register//

} testmode76;
typedef	testmode76		dft_ee1_bist;


//----------------------------------------------//
// dft_ee1_bist_data
//----------------------------------------------//
//--------------------------------------
#define	TM_R77					0xDA8 + REG_OFFSET
#define	DFT_EE1_BIST_DATA		TM_R77
//--------------------------------------
typedef union testmode77_u
{
	struct bitField_s										//
	{														// TM_R77 bitmap...
		unsigned long	ee1_rbist_faulty_data_lsb					:32;			// [31:0]				- EE1: Outputs faulty data[31:0] in case of error

	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode77_u()						{ init(0); }																			// instance initializer (consturctor)
	testmode77_u(unsigned long c)		{ init(c); }																			// instance initializer (consturctor)
	testmode77_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = DFT_EE1_BIST_DATA; return this; }			// clear everything and set the address
	testmode77_u *clr(void)			{ frame.fields.content = 0; return this; }													// just clear the bits, leaving the address intact
	testmode77_u *reset(void)			{ return clr(); }																		// all bits default to "cleared" for this register//

} testmode77;
typedef	testmode77		dft_ee1_bist_data;

//----------------------------------------------//
// clkm_ctrl
//----------------------------------------------//
//--------------------------------------
#define	TM_R78					0xDAC + REG_OFFSET
#define	CLKM_CTRL				TM_R78
//--------------------------------------
typedef union testmode78_u
{
	struct bitField_s										//
	{														// TM_R78 bitmap...
		unsigned long	app_clk_sel									:2;				// [1:0]			- One hot register, 
																										//2'b10 - RC clock, 
																										//1'b01 - PLL clock
		unsigned long												:30;			// [31:2]			- [undefined bits]

	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode78_u()						{ init(0); }																			// instance initializer (consturctor)
	testmode78_u(unsigned long c)		{ init(c); }																			// instance initializer (consturctor)
	testmode78_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = CLKM_CTRL; return this; }			// clear everything and set the address
	testmode78_u *clr(void)			{ frame.fields.content = 0; return this; }													// just clear the bits, leaving the address intact
	testmode78_u *reset(void)			{ return clr(); }																		// all bits default to "cleared" for this register//

} testmode78;
typedef	testmode78		clkm_ctrl;

//----------------------------------------------//
// timer_cfg
//----------------------------------------------//
//--------------------------------------
#define	TM_R79					0xDB0 + REG_OFFSET
#define	TIMER_CFG				TM_R79
//--------------------------------------
typedef union testmode79_u
{
	struct bitField_s										//
	{														// TM_R79 bitmap...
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

	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode79_u()						{ init(0); }																			// instance initializer (consturctor)
	testmode79_u(unsigned long c)		{ init(c); }																			// instance initializer (consturctor)
	testmode79_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = TIMER_CFG; return this; }			// clear everything and set the address
	testmode79_u *clr(void)			{ frame.fields.content = 0; return this; }													// just clear the bits, leaving the address intact
	testmode79_u *reset(void)			{ return clr(); }																		// all bits default to "cleared" for this register//

} testmode79;
typedef	testmode79		timer_cfg;

//----------------------------------------------//
// timer_txx_mux_src
//----------------------------------------------//
//--------------------------------------
#define	TM_R80					0xDB4 + REG_OFFSET
#define	TIMER_TXX_MUX_SRC		TM_R80
//--------------------------------------
typedef union testmode80_u
{
	struct bitField_s										//
	{														// TM_R80 bitmap...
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

	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode80_u()						{ init(0); }																			// instance initializer (consturctor)
	testmode80_u(unsigned long c)		{ init(c); }																			// instance initializer (consturctor)
	testmode80_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = TIMER_TXX_MUX_SRC; return this; }	// clear everything and set the address
	testmode80_u *clr(void)			{ frame.fields.content = 0; return this; }													// just clear the bits, leaving the address intact
	testmode80_u *reset(void)			{ return clr(); }																		// all bits default to "cleared" for this register//

} testmode80;
typedef	testmode80		timer_txx_mux_src;

//----------------------------------------------//
// timer_txx_pwm_mux_src
//----------------------------------------------//
//--------------------------------------
#define	TM_R81						0xDB8 + REG_OFFSET
#define	TIMER_TXX_PWM_MUX_SRC		TM_R81
//--------------------------------------
typedef union testmode81_u
{
	struct bitField_s										//
	{														// TM_R81 bitmap...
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

	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode81_u()						{ init(0); }																					// instance initializer (consturctor)
	testmode81_u(unsigned long c)		{ init(c); }																					// instance initializer (consturctor)
	testmode81_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = TIMER_TXX_PWM_MUX_SRC; return this; }		// clear everything and set the address
	testmode81_u *clr(void)			{ frame.fields.content = 0; return this; }															// just clear the bits, leaving the address intact
	testmode81_u *reset(void)			{ return clr(); }																				// all bits default to "cleared" for this register//

} testmode81;
typedef	testmode81		timer_txx_pwm_mux_src;

//----------------------------------------------//
// timer_txx_match
//----------------------------------------------//
//--------------------------------------
#define	TM_R82						0xDBC + REG_OFFSET
#define	TIMER_TXX_MATCH				TM_R82
//--------------------------------------
typedef union testmode82_u
{
	struct bitField_s										//
	{														// TM_R82 bitmap...
		unsigned long	tpt_match									:32;				// [31:0]			- Match value for timer stop trigger

	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode82_u()						{ init(0); }																					// instance initializer (consturctor)
	testmode82_u(unsigned long c)		{ init(c); }																					// instance initializer (consturctor)
	testmode82_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = TIMER_TXX_MATCH; return this; }				// clear everything and set the address
	testmode82_u *clr(void)			{ frame.fields.content = 0; return this; }															// just clear the bits, leaving the address intact
	testmode82_u *reset(void)			{ return clr(); }																				// all bits default to "cleared" for this register//

} testmode82;
typedef	testmode82		timer_txx_match;

//----------------------------------------------//
// timer_status
//----------------------------------------------//
//--------------------------------------
#define	TM_R83						0xDC0 + REG_OFFSET
#define	TIMER_STATUS				TM_R83
//--------------------------------------
typedef union testmode83_u
{
	struct bitField_s										//
	{														// TM_R83 bitmap...
		unsigned long	captured									:1;				// [0]			- if set, timer is running
		unsigned long	finished									:1;				// [1]			- if set, finish trg is detected, sw: write 1 to clear
		unsigned long	overflow									:1;				// [2]			- if set, overflow is detected, sw: write 1 to clear
		unsigned long	running										:1;				// [3]			- Match value for timer stop trigger
		unsigned long												:28;			// [31:4]		- [undefined bits]

	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode83_u()						{ init(0); }																					// instance initializer (consturctor)
	testmode83_u(unsigned long c)		{ init(c); }																					// instance initializer (consturctor)
	testmode83_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = TIMER_STATUS; return this; }					// clear everything and set the address
	testmode83_u *clr(void)			{ frame.fields.content = 0; return this; }															// just clear the bits, leaving the address intact
	testmode83_u *reset(void)			{ return clr(); }																				// all bits default to "cleared" for this register//

} testmode83;
typedef	testmode83		timer_status;

//----------------------------------------------//
// timer_cnt
//----------------------------------------------//
//--------------------------------------
#define	TM_R84						0xDC4 + REG_OFFSET
#define	TIMER_CNT					TM_R84
//--------------------------------------
typedef union testmode84_u
{
	struct bitField_s										//
	{														// TM_R84 bitmap...
		unsigned long	cnt											:32;				// [31:0]			- Timer counter value, signed value

	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode84_u()						{ init(0); }																					// instance initializer (consturctor)
	testmode84_u(unsigned long c)		{ init(c); }																					// instance initializer (consturctor)
	testmode84_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = TIMER_CNT; return this; }					// clear everything and set the address
	testmode84_u *clr(void)			{ frame.fields.content = 0; return this; }															// just clear the bits, leaving the address intact
	testmode84_u *reset(void)			{ return clr(); }																				// all bits default to "cleared" for this register//

} testmode84;
typedef	testmode84		timer_cnt;

//----------------------------------------------//
// timer_cnt_buf
//----------------------------------------------//
//--------------------------------------
#define	TM_R85						0xDC8 + REG_OFFSET
#define	TIMER_CNT_BUF				TM_R85
//--------------------------------------
typedef union testmode85_u
{
	struct bitField_s										//
	{														// TM_R85 bitmap...
		unsigned long	cnt_buf										:32;				// [31:0]			- Timer counter buffer, signed value

	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode85_u()						{ init(0); }																					// instance initializer (consturctor)
	testmode85_u(unsigned long c)		{ init(c); }																					// instance initializer (consturctor)
	testmode85_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = TIMER_CNT; return this; }					// clear everything and set the address
	testmode85_u *clr(void)			{ frame.fields.content = 0; return this; }															// just clear the bits, leaving the address intact
	testmode85_u *reset(void)			{ return clr(); }																				// all bits default to "cleared" for this register//

} testmode85;
typedef	testmode85		timer_cnt_buf;

//----------------------------------------------//
// stimer0_cfg
//----------------------------------------------//
//--------------------------------------
#define	TM_R86						0xDCC + REG_OFFSET
#define	STIMER0_CFG					TM_R86
//--------------------------------------
typedef union testmode86_u
{
	struct bitField_s										//
	{														// TM_R86 bitmap...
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

	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode86_u()						{ init(0); }																					// instance initializer (consturctor)
	testmode86_u(unsigned long c)		{ init(c); }																					// instance initializer (consturctor)
	testmode86_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = STIMER0_CFG; return this; }					// clear everything and set the address
	testmode86_u *clr(void)			{ frame.fields.content = 0; return this; }															// just clear the bits, leaving the address intact
	testmode86_u *reset(void)			{ return clr(); }																				// all bits default to "cleared" for this register//

} testmode86;
typedef	testmode86		stimer0_cfg;

//----------------------------------------------//
// i2c_cfg
//----------------------------------------------//
//--------------------------------------
#define	TM_R87						0xDD0 + REG_OFFSET
#define	I2C_CFG						TM_R87
//--------------------------------------
typedef union testmode87_u
{
	struct bitField_s										//
	{														// TM_R87 bitmap...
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

	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode87_u()						{ init(0); }																					// instance initializer (consturctor)
	testmode87_u(unsigned long c)		{ init(c); }																					// instance initializer (consturctor)
	testmode87_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = I2C_CFG; return this; }						// clear everything and set the address
	testmode87_u *clr(void)			{ frame.fields.content = 0; return this; }															// just clear the bits, leaving the address intact
	testmode87_u *reset(void)			{ return clr(); }																				// all bits default to "cleared" for this register//

} testmode87;
typedef	testmode87		i2c_cfg;

//----------------------------------------------//
// i2c_ctrl
//----------------------------------------------//
//--------------------------------------
#define	TM_R88						0xDD4 + REG_OFFSET
#define	I2C_CTRL					TM_R88
//--------------------------------------
typedef union testmode88_u
{
	struct bitField_s										//
	{														// TM_R88 bitmap...
		unsigned long	i2ctx_hs_mode_en							:1;					// [0]				- I2C Transceiver status
		unsigned long	i2ctx_deactivation_req						:1;					// [1]				- I2C Transceiver de-activation request
		unsigned long	i2ctx_activation_req						:1;					// [2]				- I2C Transceiver activation request
		unsigned long												:29;				// [31:3]			- [undefined bits]

	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode88_u()						{ init(0); }																					// instance initializer (consturctor)
	testmode88_u(unsigned long c)		{ init(c); }																					// instance initializer (consturctor)
	testmode88_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = I2C_CTRL; return this; }						// clear everything and set the address
	testmode88_u *clr(void)			{ frame.fields.content = 0; return this; }															// just clear the bits, leaving the address intact
	testmode88_u *reset(void)			{ return clr(); }																				// all bits default to "cleared" for this register//

} testmode88;
typedef	testmode88		i2c_ctrl;

//----------------------------------------------//
// i2c_status
//----------------------------------------------//
//--------------------------------------
#define	TM_R89						0xDD8 + REG_OFFSET
#define	I2C_STATUS					TM_R89
//--------------------------------------
typedef union testmode89_u
{
	struct bitField_s										//
	{														// TM_R89 bitmap...
		unsigned long	i2c_bunfl_err							:1;					// [0]				- Buffer underflow error status, sw: write 1 to clear
		unsigned long	i2c_bovfl_err							:1;					// [1]				- Buffer overflow error status, sw: write 1 to clear
		unsigned long	i2ctx_status							:1;					// [2]				- I2C Transceiver status
		unsigned long	i2c_nack_err							:1;					// [3]				- NACK was detected during single read transaction
		unsigned long											:28;				// [31:4]			- [undefined bits]

	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode89_u()						{ init(0); }																					// instance initializer (consturctor)
	testmode89_u(unsigned long c)		{ init(c); }																					// instance initializer (consturctor)
	testmode89_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = I2C_STATUS; return this; }					// clear everything and set the address
	testmode89_u *clr(void)			{ frame.fields.content = 0; return this; }															// just clear the bits, leaving the address intact
	testmode89_u *reset(void)			{ return clr(); }																				// all bits default to "cleared" for this register//

} testmode89;
typedef	testmode89		i2c_status;

//----------------------------------------------//
// extpwm_cfg
//----------------------------------------------//
//--------------------------------------
#define	TM_R90						0xDDC + REG_OFFSET
#define	EXTPWM_CFG					TM_R90
//--------------------------------------
typedef union testmode90_u
{
	struct bitField_s										//
	{														// TM_R90 bitmap...
		unsigned long	extpwm_in_inversion						:1;					// [0]				- Invert External PWM input
		unsigned long											:31;				// [31:1]			- [undefined bits]

	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode90_u()						{ init(0); }																					// instance initializer (consturctor)
	testmode90_u(unsigned long c)		{ init(c); }																					// instance initializer (consturctor)
	testmode90_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = EXTPWM_CFG; return this; }					// clear everything and set the address
	testmode90_u *clr(void)			{ frame.fields.content = 0; return this; }															// just clear the bits, leaving the address intact
	testmode90_u *reset(void)			{ return clr(); }																				// all bits default to "cleared" for this register//

} testmode90;
typedef	testmode90		extpwm_cfg;

//----------------------------------------------//
// extpwm_min_period
//----------------------------------------------//
//--------------------------------------
#define	TM_R91						0xDE0 + REG_OFFSET
#define	EXTPWM_MIN_PERIOD			TM_R91
//--------------------------------------
typedef union testmode91_u
{
	struct bitField_s										//
	{														// TM_R91 bitmap...
		unsigned long	min_period								:20;				// [19:0]				- Minimal input period (to be used for glitch filtering)
		unsigned long											:12;				// [31:20]				- [undefined bits]

	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode91_u()						{ init(0); }																					// instance initializer (consturctor)
	testmode91_u(unsigned long c)		{ init(c); }																					// instance initializer (consturctor)
	testmode91_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = EXTPWM_MIN_PERIOD; return this; }			// clear everything and set the address
	testmode91_u *clr(void)			{ frame.fields.content = 0; return this; }															// just clear the bits, leaving the address intact
	testmode91_u *reset(void)			{ return clr(); }																				// all bits default to "cleared" for this register//

} testmode91;
typedef	testmode91		extpwm_min_period;

//----------------------------------------------//
// extpwm_max_period
//----------------------------------------------//
//--------------------------------------
#define	TM_R92						0xDE4 + REG_OFFSET
#define	EXTPWM_MAX_PERIOD			TM_R92
//--------------------------------------
typedef union testmode92_u
{
	struct bitField_s										//
	{														// TM_R92 bitmap...
		unsigned long	max_period								:20;				// [19:0]				- Maximal input period (to be used for 0%/100% Duty Cycle analysis)
		unsigned long											:12;				// [31:20]				- [undefined bits]

	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode92_u()						{ init(0); }																					// instance initializer (consturctor)
	testmode92_u(unsigned long c)		{ init(c); }																					// instance initializer (consturctor)
	testmode92_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = EXTPWM_MAX_PERIOD; return this; }			// clear everything and set the address
	testmode92_u *clr(void)			{ frame.fields.content = 0; return this; }															// just clear the bits, leaving the address intact
	testmode92_u *reset(void)			{ return clr(); }																				// all bits default to "cleared" for this register//

} testmode92;
typedef	testmode92		extpwm_max_period;

//----------------------------------------------//
// extpwm_demod_width
//----------------------------------------------//
//--------------------------------------
#define	TM_R93						0xDE8 + REG_OFFSET
#define	EXTPWM_DEMOD_WIDTH			TM_R93
//--------------------------------------
typedef union testmode93_u
{
	struct bitField_s										//
	{														// TM_R93 bitmap...
		unsigned long	demod_width								:20;				// [19:0]				- Demodulated Pulse Width result
		unsigned long											:12;				// [31:20]				- [undefined bits]

	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode93_u()						{ init(0); }																					// instance initializer (consturctor)
	testmode93_u(unsigned long c)		{ init(c); }																					// instance initializer (consturctor)
	testmode93_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = EXTPWM_DEMOD_WIDTH; return this; }			// clear everything and set the address
	testmode93_u *clr(void)			{ frame.fields.content = 0; return this; }															// just clear the bits, leaving the address intact
	testmode93_u *reset(void)			{ return clr(); }																				// all bits default to "cleared" for this register//

} testmode93;
typedef	testmode93		extpwm_demod_width;

//----------------------------------------------//
// extpwm_demod_period
//----------------------------------------------//
//--------------------------------------
#define	TM_R94						0xDEC + REG_OFFSET
#define	EXTPWM_DEMOD_PERIOD			TM_R94
//--------------------------------------
typedef union testmode94_u
{
	struct bitField_s										//
	{														// TM_R94 bitmap...
		unsigned long	demod_period							:20;				// [19:0]				- Demodulated Pulse Period result
		unsigned long											:12;				// [31:20]				- [undefined bits]

	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode94_u()						{ init(0); }																					// instance initializer (consturctor)
	testmode94_u(unsigned long c)		{ init(c); }																					// instance initializer (consturctor)
	testmode94_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = EXTPWM_DEMOD_PERIOD; return this; }			// clear everything and set the address
	testmode94_u *clr(void)			{ frame.fields.content = 0; return this; }															// just clear the bits, leaving the address intact
	testmode94_u *reset(void)			{ return clr(); }																				// all bits default to "cleared" for this register//

} testmode94;
typedef	testmode94		extpwm_demod_period;

//----------------------------------------------//
// extpwm_demod_extra
//----------------------------------------------//
//--------------------------------------
#define	TM_R95						0xDF0 + REG_OFFSET
#define	EXTPWM_DEMOD_EXTRA			TM_R95
//--------------------------------------
typedef union testmode95_u
{
	struct bitField_s										//
	{														// TM_R95 bitmap...
		unsigned long	demod_width_extra						:2;					// [1:0]				- Demodulated Pulse Width MSB
		unsigned long	demod_period_extra						:2;					// [3:2]				- Demodulated Pulse Period MSB
		unsigned long											:28;				// [31:4]				- [undefined bits]

	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode95_u()						{ init(0); }																					// instance initializer (consturctor)
	testmode95_u(unsigned long c)		{ init(c); }																					// instance initializer (consturctor)
	testmode95_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = EXTPWM_DEMOD_EXTRA; return this; }			// clear everything and set the address
	testmode95_u *clr(void)			{ frame.fields.content = 0; return this; }															// just clear the bits, leaving the address intact
	testmode95_u *reset(void)			{ return clr(); }																				// all bits default to "cleared" for this register//

} testmode95;
typedef	testmode95		extpwm_demod_extra;

//----------------------------------------------//
// extpwm_status
//----------------------------------------------//
//--------------------------------------
#define	TM_R96						0xDF4 + REG_OFFSET
#define	EXTPWM_STATUS				TM_R96
//--------------------------------------
typedef union testmode96_u
{
	struct bitField_s										//
	{														// TM_R96 bitmap...
		unsigned long	demod_nsig_err						:1;					// [0]				- No signal demodulation error
		unsigned long	demod_done							:1;					// [1]				- Demodulation done interrupt, sw: write 1 to clear
		unsigned long	demod_dout							:1;					// [2]				- PWM/SPD pin state
		unsigned long	demod_f_edge						:1;					// [3]				- Demodulation falling edge was detected
		unsigned long	demod_r_edge						:1;					// [4]				- Demodulation rising edge was detected
		unsigned long										:27;				// [31:5]				- [undefined bits]

	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode96_u()						{ init(0); }																					// instance initializer (consturctor)
	testmode96_u(unsigned long c)		{ init(c); }																					// instance initializer (consturctor)
	testmode96_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = EXTPWM_STATUS; return this; }				// clear everything and set the address
	testmode96_u *clr(void)			{ frame.fields.content = 0; return this; }															// just clear the bits, leaving the address intact
	testmode96_u *reset(void)			{ return clr(); }																				// all bits default to "cleared" for this register//

} testmode96;
typedef	testmode96		extpwm_status;

//----------------------------------------------//
// NVM_CFG_0
//----------------------------------------------//
//--------------------------------------
#define	TM_R97							0x00 + NVM_OFFSET	 //NVM_0
#define	NVM_CFG_0						TM_R97
//--------------------------------------
typedef union testmode97_u
{
	struct bitField_s										//
	{														// TM_97 bitmap...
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

	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode97_u()						{ init(0); }																					// instance initializer (consturctor)
	testmode97_u(unsigned long c)		{ init(c); }																					// instance initializer (consturctor)
	testmode97_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = NVM_CFG_0; return this; }					// clear everything and set the address
	testmode97_u *clr(void)			{ frame.fields.content = 0; return this; }															// just clear the bits, leaving the address intact
	testmode97_u *reset(void)			{ return clr(); }																				// all bits default to "cleared" for this register//

} testmode97;
typedef	testmode97		nvm_cfg_0;


//----------------------------------------------//
// NVM_CFG_1
//----------------------------------------------//
//--------------------------------------
#define	TM_R98							0x04 + NVM_OFFSET	 //NVM_1
#define	NVM_CFG_1						TM_R98
//--------------------------------------
typedef union testmode98_u
{
	struct bitField_s										//
	{														// TM_R98 bitmap...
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

	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode98_u()						{ init(0); }																					// instance initializer (consturctor)
	testmode98_u(unsigned long c)		{ init(c); }																					// instance initializer (consturctor)
	testmode98_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = NVM_CFG_1; return this; }					// clear everything and set the address
	testmode98_u *clr(void)			{ frame.fields.content = 0; return this; }														// just clear the bits, leaving the address intact
	testmode98_u *reset(void)			{ return clr(); }																				// all bits default to "cleared" for this register//

} testmode98;
typedef	testmode98		nvm_cfg_1;

//----------------------------------------------//
// NVM_CFG_2
//----------------------------------------------//
//--------------------------------------
#define	TM_R99							0x08 + NVM_OFFSET	 //NVM_2
#define	NVM_CFG_2						TM_R99
//--------------------------------------
typedef union testmode99_u
{
	struct bitField_s										//
	{														// TM_R99 bitmap...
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


	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode99_u()						{ init(0); }																					// instance initializer (consturctor)
	testmode99_u(unsigned long c)		{ init(c); }																					// instance initializer (consturctor)
	testmode99_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = NVM_CFG_2; return this; }					// clear everything and set the address
	testmode99_u *clr(void)			{ frame.fields.content = 0; return this; }														// just clear the bits, leaving the address intact
	testmode99_u *reset(void)			{ return clr(); }																				// all bits default to "cleared" for this register//

} testmode99;
typedef	testmode99		nvm_cfg_2;

//----------------------------------------------//
// NVM_CFG_3
//----------------------------------------------//
//--------------------------------------
#define	TM_R100							0x0C + NVM_OFFSET	 //NVM_3
#define	NVM_CFG_3						TM_R100
//--------------------------------------
typedef union testmode100_u
{
	struct bitField_s										//
	{														// TM_R100 bitmap...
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

	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode100_u()						{ init(0); }																					// instance initializer (consturctor)
	testmode100_u(unsigned long c)		{ init(c); }																					// instance initializer (consturctor)
	testmode100_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = NVM_CFG_3; return this; }					// clear everything and set the address
	testmode100_u *clr(void)			{ frame.fields.content = 0; return this; }														// just clear the bits, leaving the address intact
	testmode100_u *reset(void)			{ return clr(); }																				// all bits default to "cleared" for this register//

} testmode100;
typedef	testmode100		nvm_cfg_3;

//----------------------------------------------//
// NVM_CFG_4
//----------------------------------------------//
//--------------------------------------
#define	TM_R101							0x10 + NVM_OFFSET	 //NVM_4
#define	NVM_CFG_4						TM_R101
//--------------------------------------
typedef union testmode101_u
{
	struct bitField_s										//
	{														// TM_R101 bitmap...
		unsigned long	reserved							:3;					// [2:0]				- reserved
		unsigned long	cmdLossTimeout						:7;					// [9:3]				- Command loss feature timeout; (10 + 64.9625*N) ms
		unsigned long	sfocRdOLSpeedTh						:3;					// [12:10]				- Reverse Drive Open Loop Speed threshold; (N+1)*0.390625% of Max (system) speed
		unsigned long	sfocRdDcurrRef						:5;					// [17:13]				- Reverse Drive D current reference; (N+1)*3.125% of Max current
		unsigned long	FGgain			  					:10;				// [27:18]				- FG (Frequency Generation) Gain; FGpp=0: 0.00390625x(N+1); FGpp=1..7: 0.00390625x(N+1)x2/(FGpp + 1)
		unsigned long	FGpp								:3;					// [30:28]				- Number of pole pairs; (N+1)
		unsigned long	vregUvEn							:1;					// [31]					- Vreg undervoltage error enable; 0 - disabled, 1 - enabled

	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode101_u()						{ init(0); }																					// instance initializer (consturctor)
	testmode101_u(unsigned long c)		{ init(c); }																					// instance initializer (consturctor)
	testmode101_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = NVM_CFG_4; return this; }					// clear everything and set the address
	testmode101_u *clr(void)			{ frame.fields.content = 0; return this; }														// just clear the bits, leaving the address intact
	testmode101_u *reset(void)			{ return clr(); }																				// all bits default to "cleared" for this register//

} testmode101;
typedef	testmode101		nvm_cfg_4;

//----------------------------------------------//
// NVM_CFG_5
//----------------------------------------------//
//--------------------------------------
#define	TM_R102							0x14 + NVM_OFFSET	 //NVM_5
#define	NVM_CFG_5						TM_R102
//--------------------------------------
typedef union testmode102_u
{
	struct bitField_s										//
	{														// TM_R102 bitmap...
		unsigned long	sfocLs								:2;					// [11:0]				- Stator Inductance Constant, unitless
		unsigned long	sfocLsFl							:3;					// [15:12]				- Stator Inductance Constant FL (signed), 5+N
		unsigned long	sfocRupDcurrRef						:3;					// [20:16]				- Ramp-up D current reference; (N+1)*3.125% of Max current
		unsigned long	sfocDrvDcurrRef						:3;					// [24:21]				- Drive D current reference; -1x(Nx1.5625)% of Max current
		unsigned long	contFGLowTh		  					:2;					// [31:25]				- Continuous FG low electrical frequency threshold; (N+1) Hz

	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode102_u()						{ init(0); }																					// instance initializer (consturctor)
	testmode102_u(unsigned long c)		{ init(c); }																					// instance initializer (consturctor)
	testmode102_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = NVM_CFG_5; return this; }					// clear everything and set the address
	testmode102_u *clr(void)			{ frame.fields.content = 0; return this; }														// just clear the bits, leaving the address intact
	testmode102_u *reset(void)			{ return clr(); }																				// all bits default to "cleared" for this register//

} testmode102;
typedef	testmode102		nvm_cfg_5;

//----------------------------------------------//
// NVM_CFG_6
//----------------------------------------------//
//--------------------------------------
#define	TM_R103							0x18 + NVM_OFFSET	 //NVM_6
#define	NVM_CFG_6						TM_R103
//--------------------------------------
typedef union testmode103_u
{
	struct bitField_s										//
	{														// TM_R103 bitmap...
		unsigned long	sfocDcurrKp							:5;					// [4:0]				- D current PI Controller proportional gain (signed), 2^N
		unsigned long	sfocDcurrKi							:6;					// [10:5]				- D current PI Controller integral gain (signed), 2^N
		unsigned long	sfocQcurrKp		 					:5;					// [15:11]				- Q current PI Controller proportional gain (signed), 2^N
		unsigned long	sfocQcurrKi  						:6;					// [21:16]				- Q current PI Controller integral gain (signed), 2^N
		unsigned long	sfocPOthetaK		  				:6;					// [27:22]				- Position Observer Theta gain (signed), 2^N
		unsigned long	reserved  							:4;					// [31:28]				- reserved

	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode103_u()						{ init(0); }																					// instance initializer (consturctor)
	testmode103_u(unsigned long c)		{ init(c); }																					// instance initializer (consturctor)
	testmode103_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = NVM_CFG_6; return this; }					// clear everything and set the address
	testmode103_u *clr(void)			{ frame.fields.content = 0; return this; }														// just clear the bits, leaving the address intact
	testmode103_u *reset(void)			{ return clr(); }																				// all bits default to "cleared" for this register//

} testmode103;
typedef	testmode103		nvm_cfg_6;

//----------------------------------------------//
// NVM_CFG_7
//----------------------------------------------//
//--------------------------------------
#define	TM_R104							0x1C + NVM_OFFSET	 //NVM_7
#define	NVM_CFG_7						TM_R104
//--------------------------------------
typedef union testmode104_u
{
	struct bitField_s										//
	{														// TM_R104 bitmap...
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


	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode104_u()						{ init(0); }																					// instance initializer (consturctor)
	testmode104_u(unsigned long c)		{ init(c); }																					// instance initializer (consturctor)
	testmode104_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = NVM_CFG_7; return this; }					// clear everything and set the address
	testmode104_u *clr(void)			{ frame.fields.content = 0; return this; }														// just clear the bits, leaving the address intact
	testmode104_u *reset(void)			{ return clr(); }																				// all bits default to "cleared" for this register//

} testmode104;
typedef	testmode104		nvm_cfg_7;

//----------------------------------------------//
// NVM_CFG_8
//----------------------------------------------//
//--------------------------------------
#define	TM_R105							0x20 + NVM_OFFSET	 //NVM_8
#define	NVM_CFG_8						TM_R105
//--------------------------------------
typedef union testmode105_u
{
	struct bitField_s										//
	{														// TM_R105 bitmap...
		unsigned long	reserved							:5;					// [4:0]				- reserved
		unsigned long	sfocAlgnDQcurrKp					:4;					// [8:5]				- Align D/Q current PI Controller proportional gain (signed),2^N
		unsigned long	sfocAlgnDQcurrKi					:6;					// [14:9]				- Align D/Q current PI Controller integral gain (signed), 2^N
		unsigned long	sfocDrvCurrDrvLmt					:5;					// [19:15]				- Drive Q Current Limit; (N+1)*3.125% of Max current
		unsigned long	sfocCurrGenLmt  					:6;					// [25:20]				- Generator (regenerative brake) Q Current Limit; N*1.5625% of Max current
		unsigned long	sfocVbbLmt							:6;					// [31:26]				- Voltage limit; 100%+N*0.78125% of Nominal voltage

	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode105_u()						{ init(0); }																					// instance initializer (consturctor)
	testmode105_u(unsigned long c)		{ init(c); }																					// instance initializer (consturctor)
	testmode105_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = NVM_CFG_8; return this; }					// clear everything and set the address
	testmode105_u *clr(void)			{ frame.fields.content = 0; return this; }														// just clear the bits, leaving the address intact
	testmode105_u *reset(void)			{ return clr(); }																				// all bits default to "cleared" for this register//

} testmode105;
typedef	testmode105		nvm_cfg_8;

//----------------------------------------------//
// NVM_CFG_9
//----------------------------------------------//
//--------------------------------------
#define	TM_R106							0x24 + NVM_OFFSET	 //NVM_9
#define	NVM_CFG_9						TM_R106
//--------------------------------------
typedef union testmode106_u
{
	struct bitField_s										//
	{														// TM_R106 bitmap...
		unsigned long	sfocVbbLmtTh						:6;					// [5:0]				- Voltage limit threshold (below Voltage limit); (N+1)x0.78125% of Nominal voltage
		unsigned long	sfocPwrLmt							:6;					// [11:6]				- Power limit; Nx1.5625% of ((3/2)x((max Current) x 1.1547x(nominal Voltage)/2))
		unsigned long	sfocFreqLmtTh						:4;					// [15:12]				- Speed limit threshold (below Speed limit); (N+1)x3.125% of Speed limit
		unsigned long	sfocVarErrLmt						:5;					// [19:15]				- Variable Error Limit (Speed or Power); 2^N
		unsigned long	sfocACDCAlignType  					:1;					// [20]					- AC/DC Align Type: 0- DC Align, 1- AC Align
		unsigned long	bemfCompPhaseCorr					:6;					// [26:21]				- BEMF Harmonic Compensator Angle Correction (signed); Nx1.5625% of system angle/max system speed
		unsigned long	reserved							:5;					// [31:27]				- reserved

	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode106_u()						{ init(0); }																					// instance initializer (consturctor)
	testmode106_u(unsigned long c)		{ init(c); }																					// instance initializer (consturctor)
	testmode106_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = NVM_CFG_9; return this; }					// clear everything and set the address
	testmode106_u *clr(void)			{ frame.fields.content = 0; return this; }														// just clear the bits, leaving the address intact
	testmode106_u *reset(void)			{ return clr(); }																				// all bits default to "cleared" for this register//

} testmode106;
typedef	testmode106		nvm_cfg_9;

//----------------------------------------------//
// NVM_CFG_10
//----------------------------------------------//
//--------------------------------------
#define	TM_R107							0x28 + NVM_OFFSET	 //NVM_10
#define	NVM_CFG_10						TM_R107
//--------------------------------------
typedef union testmode107_u
{
	struct bitField_s										//
	{														// TM_R107 bitmap...
		unsigned long	sfocAlgnDcurrRef					:5;					// [4:0]				- Align D current reference; (N+1)*3.125% of Max current
		unsigned long	sfocAlgnTime						:6;					// [10:5]				- Align time; 2048*(N+1) VCL updates
		unsigned long	reserved							:5;					// [15:11]				- reserved
		unsigned long	dtcGain								:5;					// [20:16]				- Dead Time Compensation (DTC) gain
		unsigned long	dtcMaxTime	  						:7;					// [27:21]				- Dead Time Compensation (DTC) max compensation time, in unit of 6.25%
		unsigned long	sfocDwnCurrRateLimit				:4;					// [31:28]				- Down current rate limit, [2^(N+11) x 0.745u%] of Max current per VCL update

	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode107_u()						{ init(0); }																					// instance initializer (consturctor)
	testmode107_u(unsigned long c)		{ init(c); }																					// instance initializer (consturctor)
	testmode107_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = NVM_CFG_10; return this; }					// clear everything and set the address
	testmode107_u *clr(void)			{ frame.fields.content = 0; return this; }														// just clear the bits, leaving the address intact
	testmode107_u *reset(void)			{ return clr(); }																				// all bits default to "cleared" for this register//

} testmode107;
typedef	testmode107		nvm_cfg_10;

//----------------------------------------------//
// NVM_CFG_11
//----------------------------------------------//
//--------------------------------------
#define	TM_R108							0x2C + NVM_OFFSET	 //NVM_11
#define	NVM_CFG_11						TM_R108
//--------------------------------------
typedef union testmode108_u
{
	struct bitField_s										//
	{														// TM_R108 bitmap...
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

	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode108_u()						{ init(0); }																					// instance initializer (consturctor)
	testmode108_u(unsigned long c)		{ init(c); }																					// instance initializer (consturctor)
	testmode108_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = NVM_CFG_11; return this; }					// clear everything and set the address
	testmode108_u *clr(void)			{ frame.fields.content = 0; return this; }														// just clear the bits, leaving the address intact
	testmode108_u *reset(void)			{ return clr(); }																				// all bits default to "cleared" for this register//

} testmode108;
typedef	testmode108		nvm_cfg_11;

//----------------------------------------------//
// NVM_CFG_12
//----------------------------------------------//
//--------------------------------------
#define	TM_R109							0x30 + NVM_OFFSET	 //NVM_12
#define	NVM_CFG_12						TM_R109
//--------------------------------------
typedef union testmode109_u
{
	struct bitField_s										//
	{														// TM_R109 bitmap...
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

	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode109_u()						{ init(0); }																					// instance initializer (consturctor)
	testmode109_u(unsigned long c)		{ init(c); }																					// instance initializer (consturctor)
	testmode109_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = NVM_CFG_12; return this; }					// clear everything and set the address
	testmode109_u *clr(void)			{ frame.fields.content = 0; return this; }														// just clear the bits, leaving the address intact
	testmode109_u *reset(void)			{ return clr(); }																				// all bits default to "cleared" for this register//

} testmode109;
typedef	testmode109		nvm_cfg_12;

//----------------------------------------------//
// NVM_CFG_13
//----------------------------------------------//
//--------------------------------------
#define	TM_R110							0x34 + NVM_OFFSET	 //NVM_13
#define	NVM_CFG_13						TM_R110
//--------------------------------------
typedef union testmode110_u
{
	struct bitField_s										//
	{														// TM_R110 bitmap...
		unsigned long	reserved							:17;				// [16:0]
		unsigned long	rotStallTooLowVbemfTh				:4;					// [20:17]				- Stall Detection BEMF Low threshold; (N+1)x0.78125% of [1.1547 x (Nominal voltage / 2) x (Iq / Max current)]
		unsigned long	rotStallDetCtrl						:3;					// [23:21]				- Rotor Stall Detection control (0th bit- Vq est, 1st bit- Freqest, 2nd bit- BEMF); 0- disabled, 1..7- combination of stall detection options
		unsigned long	reserved_2							:1;					// [24]
		unsigned long	rotStallBlankDur					:2;					// [26:25]				- Rotor stall blanking time duration, [(Rotor Synchronization timeout)/2^N]
		unsigned long	rotSyncTOut		  					:4;					// [30:27]				- Rotor Synchronization timeout, in amount of VCL updates, 2^(N+8)
		unsigned long	reserved_3							:1;					// [31]

	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode110_u()						{ init(0); }																					// instance initializer (consturctor)
	testmode110_u(unsigned long c)		{ init(c); }																					// instance initializer (consturctor)
	testmode110_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = NVM_CFG_13; return this; }					// clear everything and set the address
	testmode110_u *clr(void)			{ frame.fields.content = 0; return this; }														// just clear the bits, leaving the address intact
	testmode110_u *reset(void)			{ return clr(); }																				// all bits default to "cleared" for this register//

} testmode110;
typedef	testmode110		nvm_cfg_13;

//----------------------------------------------//
// NVM_CFG_14
//----------------------------------------------//
//--------------------------------------
#define	TM_R111							0x38 + NVM_OFFSET	 //NVM_14
#define	NVM_CFG_14						TM_R111
//--------------------------------------
typedef union testmode111_u
{
	struct bitField_s										//
	{														// TM_R111 bitmap...
		unsigned long	reserved							:2;					// [1:0]				- Reserved
		unsigned long	rotStallDetTimeTh					:4;					// [5:2]				- Rotor Stall Detection Time threshold, in amount of VCL updates, 2^(N+6)
		unsigned long	rotStallDetHighTh					:3;					// [8:6]				- Rotor Stall Detection Hight threshold; 100%+(N+1)*12.5%
		unsigned long	rotStallDetLowTh					:3;					// [11:9]				- Rotor Stall Detection Low threshold; (N+1)*12.5%
		unsigned long	ipdStg1RoundPause  					:4;					// [15:12]				- Rotor Stall Too Low Speed threshold; (N+1)*0.09765625% of Max (system) speed
		unsigned long	ipdStg2CSAGain						:16;				// [31:16]				- Customer EEPROM password, 16 bit; 0x0000, 0xFFFF - invalid password options (used to disable password protestion)

	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode111_u()						{ init(0); }																					// instance initializer (consturctor)
	testmode111_u(unsigned long c)		{ init(c); }																					// instance initializer (consturctor)
	testmode111_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = NVM_CFG_14; return this; }					// clear everything and set the address
	testmode111_u *clr(void)			{ frame.fields.content = 0; return this; }														// just clear the bits, leaving the address intact
	testmode111_u *reset(void)			{ return clr(); }																				// all bits default to "cleared" for this register//

} testmode111;
typedef	testmode111		nvm_cfg_14;

//----------------------------------------------//
// NVM_CFG_15
//----------------------------------------------//
//--------------------------------------
#define	TM_R112							0x3C + NVM_OFFSET	 //NVM_15
#define	NVM_CFG_15						TM_R112
//--------------------------------------
typedef union testmode112_u
{
	struct bitField_s										//
	{														// TM_R112 bitmap...
		unsigned long	sfocRs								:12;				// [11:0]				- Stator Resistance, unitless
		unsigned long	sfocRsFl							:3;					// [14:12]				- Stator Resistance FL (signed), 6+N
		unsigned long	reserved							:1;					// [15]					- Reserved
		unsigned long	sfocKe								:12;				// [27:16]				- Motor Electrical Constant, unitless
		unsigned long	sfocKeFl  							:3;					// [30:28]				- Motor Electrical Constant FL (signed), 8+N
		unsigned long	contFGStopBehavior  				:1;					// [31]					- Continuous FG stop option; 0- continue feature operation after motor stopped, 1- stop feature execution

	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode112_u()						{ init(0); }																					// instance initializer (consturctor)
	testmode112_u(unsigned long c)		{ init(c); }																					// instance initializer (consturctor)
	testmode112_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = NVM_CFG_15; return this; }					// clear everything and set the address
	testmode112_u *clr(void)			{ frame.fields.content = 0; return this; }														// just clear the bits, leaving the address intact
	testmode112_u *reset(void)			{ return clr(); }																				// all bits default to "cleared" for this register//

} testmode112;
typedef	testmode112		nvm_cfg_15;

//----------------------------------------------//
// NVM_CFG_16
//----------------------------------------------//
//--------------------------------------
#define	TM_R113							0x40 + NVM_OFFSET	 //NVM_16
#define	NVM_CFG_16						TM_R113
//--------------------------------------
typedef union testmode113_u
{
	struct bitField_s										//
	{														// TM_R113 bitmap...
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


	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode113_u()						{ init(0); }																					// instance initializer (consturctor)
	testmode113_u(unsigned long c)		{ init(c); }																					// instance initializer (consturctor)
	testmode113_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = NVM_CFG_16; return this; }					// clear everything and set the address
	testmode113_u *clr(void)			{ frame.fields.content = 0; return this; }														// just clear the bits, leaving the address intact
	testmode113_u *reset(void)			{ return clr(); }																				// all bits default to "cleared" for this register//

} testmode113;
typedef	testmode113		nvm_cfg_16;

//----------------------------------------------//
// NVM_CFG_17
//----------------------------------------------//
//--------------------------------------
#define	TM_R114							0x44 + NVM_OFFSET	 //NVM_17
#define	NVM_CFG_17						TM_R114
//--------------------------------------
typedef union testmode114_u
{
	struct bitField_s										//
	{														// TM_R114 bitmap...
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

	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode114_u()						{ init(0); }																					// instance initializer (consturctor)
	testmode114_u(unsigned long c)		{ init(c); }																					// instance initializer (consturctor)
	testmode114_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = NVM_CFG_17; return this; }					// clear everything and set the address
	testmode114_u *clr(void)			{ frame.fields.content = 0; return this; }														// just clear the bits, leaving the address intact
	testmode114_u *reset(void)			{ return clr(); }																				// all bits default to "cleared" for this register//

} testmode114;
typedef	testmode114		nvm_cfg_17;

//----------------------------------------------//
// NVM_CFG_18
//----------------------------------------------//
//--------------------------------------
#define	TM_R115							0x48 + NVM_OFFSET	 //NVM_18
#define	NVM_CFG_18						TM_R115
//--------------------------------------
typedef union testmode115_u
{
	struct bitField_s										//
	{														// TM_R115 bitmap...
		unsigned long	stpdTh								:7;					// [6:0]				- Stopped threshold - below this speed level, rotor is considered stationary; (N+1)*0.0244140625% of Max (system)speed
		unsigned long	poOper								:3;					// [9:7]				- Position Observer operational - below this speed PO operates unreliably; (N+1)*0.1953125% of Max (system) speed
		unsigned long	defaultExtCmd						:6;					// [15:10]				- Default External Command value; N*1.5625% of Max Command
		unsigned long	cmdOnTh								:6;					// [21:16]				- Command On threshold; (N+1)*0.390625% of Max Command
		unsigned long	cmdOffTh  							:6;					// [27:22]				- Command Off threshold; N*0.390625% of Max Command
		unsigned long	sbyLPSEn							:1;					// [28]					- Standby Sleep (Low Power) enable
		unsigned long	sbyLPSTh							:2;					// [30:29]				- Standby Sleep Enter Time threshold; 2^(N+2) + 1 of Sys-Timer interrupts
		unsigned long	softOffBrakeEn						:1;					// [31]					- Soft Off Brake enable; 0- disabled, 1- enabled
	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode115_u()						{ init(0); }																					// instance initializer (consturctor)
	testmode115_u(unsigned long c)		{ init(c); }																					// instance initializer (consturctor)
	testmode115_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = NVM_CFG_18; return this; }					// clear everything and set the address
	testmode115_u *clr(void)			{ frame.fields.content = 0; return this; }														// just clear the bits, leaving the address intact
	testmode115_u *reset(void)			{ return clr(); }																				// all bits default to "cleared" for this register//

} testmode115;
typedef	testmode115		nvm_cfg_18;

//----------------------------------------------//
// NVM_CFG_19
//----------------------------------------------//
//--------------------------------------
#define	TM_R116							0x4C + NVM_OFFSET	 //NVM_19
#define	NVM_CFG_19						TM_R116
//--------------------------------------
typedef union testmode116_u
{
	struct bitField_s										//
	{														// TM_R116 bitmap...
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
	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode116_u()						{ init(0); }																					// instance initializer (consturctor)
	testmode116_u(unsigned long c)		{ init(c); }																					// instance initializer (consturctor)
	testmode116_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = NVM_CFG_19; return this; }					// clear everything and set the address
	testmode116_u *clr(void)			{ frame.fields.content = 0; return this; }														// just clear the bits, leaving the address intact
	testmode116_u *reset(void)			{ return clr(); }																				// all bits default to "cleared" for this register//

} testmode116;
typedef	testmode116		nvm_cfg_19;

//----------------------------------------------//
// NVM_CFG_20
//----------------------------------------------//
//--------------------------------------
#define	TM_R117							0x50 + NVM_OFFSET	 //NVM_20
#define	NVM_CFG_20						TM_R117
//--------------------------------------
typedef union testmode117_u
{
	struct bitField_s										//
	{														// TM_R117 bitmap...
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

	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode117_u()						{ init(0); }																					// instance initializer (consturctor)
	testmode117_u(unsigned long c)		{ init(c); }																					// instance initializer (consturctor)
	testmode117_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = NVM_CFG_20; return this; }					// clear everything and set the address
	testmode117_u *clr(void)			{ frame.fields.content = 0; return this; }														// just clear the bits, leaving the address intact
	testmode117_u *reset(void)			{ return clr(); }																				// all bits default to "cleared" for this register//

} testmode117;
typedef	testmode117		nvm_cfg_20;

//----------------------------------------------//
// NVM_CFG_21
//----------------------------------------------//
//--------------------------------------
#define	TM_R118							0x54 + NVM_OFFSET	 //NVM_21
#define	NVM_CFG_21						TM_R118
//--------------------------------------
typedef union testmode118_u
{
	struct bitField_s										//
	{														// TM_R118 bitmap...
		unsigned long	reserved							:13;				// [12:0]				- Reserved
		unsigned long	sfocStartCurrLmt					:5;					// [17:13]				- Phase current limit at the transition to close loop; (N+1)*3.125% of Max current
		unsigned long	sfocSoftStartTime					:3;					// [20:18]				- Soft start time; 256*(N+1) VCL updates
		unsigned long	sfocQuietStartTime					:3;					// [23:21]				- Quiet start (OL->CL transition) duration; 512*(N+1) VCL updates
		unsigned long	sfocDrvCurrRateLmt 					:4;					// [27:24]				- Current rate limit in Drive mode, [2^(N+11) x 0.745u%] of Max current per VCL update
		unsigned long	sfocGenCurrRateLmt					:4;					// [31:28]				- Current rate limit in Generator mode, [2^(N+11) x 0.745u%] of Max current per VCL update

	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode118_u()						{ init(0); }																					// instance initializer (consturctor)
	testmode118_u(unsigned long c)		{ init(c); }																					// instance initializer (consturctor)
	testmode118_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = NVM_CFG_21; return this; }					// clear everything and set the address
	testmode118_u *clr(void)			{ frame.fields.content = 0; return this; }														// just clear the bits, leaving the address intact
	testmode118_u *reset(void)			{ return clr(); }																				// all bits default to "cleared" for this register//

} testmode118;
typedef	testmode118		nvm_cfg_21;


//----------------------------------------------//
// NVM_CFG_22
//----------------------------------------------//
//--------------------------------------
#define	TM_R119							0x58 + NVM_OFFSET	 //NVM_22
#define	NVM_CFG_22						TM_R119
//--------------------------------------
typedef union testmode119_u
{
	struct bitField_s										//
	{														// TM_R119 bitmap...
		unsigned long	ucc_x0								:16;				// [15:0]				- UCC: X point 0
		unsigned long	ucc_x1  							:16;				// [31:16]				- UCC: X point 1

	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode119_u()						{ init(0); }																					// instance initializer (consturctor)
	testmode119_u(unsigned long c)		{ init(c); }																					// instance initializer (consturctor)
	testmode119_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = NVM_CFG_22; return this; }					// clear everything and set the address
	testmode119_u *clr(void)			{ frame.fields.content = 0; return this; }														// just clear the bits, leaving the address intact
	testmode119_u *reset(void)			{ return clr(); }																				// all bits default to "cleared" for this register//

} testmode119;
typedef	testmode119		nvm_cfg_22;

//----------------------------------------------//
// NVM_CFG_23
//----------------------------------------------//
//--------------------------------------
#define	TM_R120							0x5C + NVM_OFFSET	 //NVM_23
#define	NVM_CFG_23						TM_R120
//--------------------------------------
typedef union testmode120_u
{
	struct bitField_s										//
	{														// TM_R120 bitmap...
		unsigned long	ucc_x2								:16;				// [15:0]				- UCC: X point 2
		unsigned long	ucc_x3  							:16;				// [31:16]				- UCC: X point 3

	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode120_u()						{ init(0); }																					// instance initializer (consturctor)
	testmode120_u(unsigned long c)		{ init(c); }																					// instance initializer (consturctor)
	testmode120_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = NVM_CFG_23; return this; }					// clear everything and set the address
	testmode120_u *clr(void)			{ frame.fields.content = 0; return this; }														// just clear the bits, leaving the address intact
	testmode120_u *reset(void)			{ return clr(); }																				// all bits default to "cleared" for this register//

} testmode120;
typedef	testmode120		nvm_cfg_23;

//----------------------------------------------//
// NVM_CFG_24
//----------------------------------------------//
//--------------------------------------
#define	TM_R121							0x60 + NVM_OFFSET	 //NVM_24
#define	NVM_CFG_24						TM_R121
//--------------------------------------
typedef union testmode121_u
{
	struct bitField_s										//
	{														// TM_R121 bitmap...
		unsigned long	ucc_x4								:16;				// [15:0]				- UCC: X point 4
		unsigned long	ucc_x5  							:16;				// [31:16]				- UCC: X point 5

	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode121_u()						{ init(0); }																					// instance initializer (consturctor)
	testmode121_u(unsigned long c)		{ init(c); }																					// instance initializer (consturctor)
	testmode121_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = NVM_CFG_24; return this; }					// clear everything and set the address
	testmode121_u *clr(void)			{ frame.fields.content = 0; return this; }														// just clear the bits, leaving the address intact
	testmode121_u *reset(void)			{ return clr(); }																				// all bits default to "cleared" for this register//

} testmode121;
typedef	testmode121		nvm_cfg_24;

//----------------------------------------------//
// NVM_CFG_25
//----------------------------------------------//
//--------------------------------------
#define	TM_R122							0x64 + NVM_OFFSET	 //NVM_25
#define	NVM_CFG_25						TM_R122
//--------------------------------------
typedef union testmode122_u
{
	struct bitField_s										//
	{														// TM_R122 bitmap...
		unsigned long	ucc_x6								:16;				// [15:0]				- UCC: X point 6
		unsigned long	ucc_x7  							:16;				// [31:16]				- UCC: X point 7

	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode122_u()						{ init(0); }																					// instance initializer (consturctor)
	testmode122_u(unsigned long c)		{ init(c); }																					// instance initializer (consturctor)
	testmode122_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = NVM_CFG_25; return this; }					// clear everything and set the address
	testmode122_u *clr(void)			{ frame.fields.content = 0; return this; }														// just clear the bits, leaving the address intact
	testmode122_u *reset(void)			{ return clr(); }																				// all bits default to "cleared" for this register//

} testmode122;
typedef	testmode122		nvm_cfg_25;

//----------------------------------------------//
// NVM_CFG_26
//----------------------------------------------//
//--------------------------------------
#define	TM_R123							0x68 + NVM_OFFSET	 //NVM_26
#define	NVM_CFG_26						TM_R123
//--------------------------------------
typedef union testmode123_u
{
	struct bitField_s										//
	{														// TM_R123 bitmap...
		unsigned long	ucc_x8								:16;				// [15:0]				- UCC: X point 8
		unsigned long	ucc_x9  							:16;				// [31:16]				- UCC: X point 9

	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode123_u()						{ init(0); }																					// instance initializer (consturctor)
	testmode123_u(unsigned long c)		{ init(c); }																					// instance initializer (consturctor)
	testmode123_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = NVM_CFG_26; return this; }					// clear everything and set the address
	testmode123_u *clr(void)			{ frame.fields.content = 0; return this; }														// just clear the bits, leaving the address intact
	testmode123_u *reset(void)			{ return clr(); }																				// all bits default to "cleared" for this register//

} testmode123;
typedef	testmode123		nvm_cfg_26;

//----------------------------------------------//
// NVM_CFG_27
//----------------------------------------------//
//--------------------------------------
#define	TM_R124							0x6C + NVM_OFFSET	 //NVM_27
#define	NVM_CFG_27						TM_R124
//--------------------------------------
typedef union testmode124_u
{
	struct bitField_s										//
	{														// TM_R124 bitmap...
		unsigned long	ucc_y0								:16;				// [15:0]				- UCC: Y point 0
		unsigned long	ucc_y1  							:16;				// [31:16]				- UCC: Y point 1

	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode124_u()						{ init(0); }																					// instance initializer (consturctor)
	testmode124_u(unsigned long c)		{ init(c); }																					// instance initializer (consturctor)
	testmode124_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = NVM_CFG_27; return this; }					// clear everything and set the address
	testmode124_u *clr(void)			{ frame.fields.content = 0; return this; }														// just clear the bits, leaving the address intact
	testmode124_u *reset(void)			{ return clr(); }																				// all bits default to "cleared" for this register//

} testmode124;
typedef	testmode124		nvm_cfg_27;

//----------------------------------------------//
// NVM_CFG_28
//----------------------------------------------//
//--------------------------------------
#define	TM_R125							0x70 + NVM_OFFSET	 //NVM_28
#define	NVM_CFG_28						TM_R125
//--------------------------------------
typedef union testmode125_u
{
	struct bitField_s										//
	{														// TM_R125 bitmap...
		unsigned long	ucc_y2								:16;				// [15:0]				- UCC: Y point 2
		unsigned long	ucc_y3  							:16;				// [31:16]				- UCC: Y point 3

	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode125_u()						{ init(0); }																					// instance initializer (consturctor)
	testmode125_u(unsigned long c)		{ init(c); }																					// instance initializer (consturctor)
	testmode125_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = NVM_CFG_28; return this; }					// clear everything and set the address
	testmode125_u *clr(void)			{ frame.fields.content = 0; return this; }														// just clear the bits, leaving the address intact
	testmode125_u *reset(void)			{ return clr(); }																				// all bits default to "cleared" for this register//

} testmode125;
typedef	testmode125		nvm_cfg_28;

//----------------------------------------------//
// NVM_CFG_29
//----------------------------------------------//
//--------------------------------------
#define	TM_R126							0x74 + NVM_OFFSET	 //NVM_29
#define	NVM_CFG_29						TM_R126
//--------------------------------------
typedef union testmode126_u
{
	struct bitField_s										//
	{														// TM_R126 bitmap...
		unsigned long	ucc_y4								:16;				// [15:0]				- UCC: Y point 4
		unsigned long	ucc_y5  							:16;				// [31:16]				- UCC: Y point 5

	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode126_u()						{ init(0); }																					// instance initializer (consturctor)
	testmode126_u(unsigned long c)		{ init(c); }																					// instance initializer (consturctor)
	testmode126_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = NVM_CFG_29; return this; }					// clear everything and set the address
	testmode126_u *clr(void)			{ frame.fields.content = 0; return this; }														// just clear the bits, leaving the address intact
	testmode126_u *reset(void)			{ return clr(); }																				// all bits default to "cleared" for this register//

} testmode126;
typedef	testmode126		nvm_cfg_29;

//----------------------------------------------//
// NVM_CFG_30
//----------------------------------------------//
//--------------------------------------
#define	TM_R127							0x78 + NVM_OFFSET	 //NVM_30
#define	NVM_CFG_30						TM_R127
//--------------------------------------
typedef union testmode127_u
{
	struct bitField_s										//
	{														// TM_R127 bitmap...
		unsigned long	ucc_y6								:16;				// [15:0]				- UCC: Y point 6
		unsigned long	ucc_y7  							:16;				// [31:16]				- UCC: Y point 7

	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode127_u()						{ init(0); }																					// instance initializer (consturctor)
	testmode127_u(unsigned long c)		{ init(c); }																					// instance initializer (consturctor)
	testmode127_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = NVM_CFG_30; return this; }					// clear everything and set the address
	testmode127_u *clr(void)			{ frame.fields.content = 0; return this; }														// just clear the bits, leaving the address intact
	testmode127_u *reset(void)			{ return clr(); }																				// all bits default to "cleared" for this register//

} testmode127;
typedef	testmode127		nvm_cfg_30;

//----------------------------------------------//
// NVM_CFG_31
//----------------------------------------------//
//--------------------------------------
#define	TM_R128							0x7C + NVM_OFFSET	 //NVM_31
#define	NVM_CFG_31						TM_R128
//--------------------------------------
typedef union testmode128_u
{
	struct bitField_s										//
	{														// TM_R128 bitmap...
		unsigned long	ucc_y8								:16;				// [15:0]				- UCC: Y point 8
		unsigned long	ucc_y9  							:16;				// [31:16]				- UCC: Y point 9

	} b;										//
	serialFrame	frame;							// standard packet/frame

	testmode128_u()						{ init(0); }																					// instance initializer (consturctor)
	testmode128_u(unsigned long c)		{ init(c); }																					// instance initializer (consturctor)
	testmode128_u *init(unsigned long c){ frame.fields.content = c, frame.fields._address = NVM_CFG_31; return this; }					// clear everything and set the address
	testmode128_u *clr(void)			{ frame.fields.content = 0; return this; }														// just clear the bits, leaving the address intact
	testmode128_u *reset(void)			{ return clr(); }																				// all bits default to "cleared" for this register//

} testmode128;
typedef	testmode128		nvm_cfg_31;


class CTestmodeRegs
{
public:
	CTestmodeRegs()	{ init(); }				// constructor
   ~CTestmodeRegs()	{ init(); }				// destructor

	__int64 readShadow( int address )
	{
		switch( address )
		{
		case TM_R0:		return ee1_status.frame.w;
		case TM_R1:		return ee1_ctrl.frame.w;
		case TM_R2:		return hw_password_status.frame.w;
		case TM_R3:		return hw_revision.frame.w;
		case TM_R4:		return trim_cfg0.frame.w;
		case TM_R5:		return trim_cfg1.frame.w;
		case TM_R6:		return dig_cfg.frame.w;
		case TM_R7:		return device_cfg.frame.w;
		case TM_R8:		return sine_ctrl.frame.w;
		case TM_R9:		return pwm_dt_cfg.frame.w;
		case TM_R10:	return pwm_period_cfg.frame.w;
		case TM_R11:	return pwm_cfg.frame.w;
		case TM_R12:	return pwm_ph_ctrl.frame.w;
		case TM_R13:	return pwm_del_c_ctrl.frame.w;
		case TM_R14:	return pwm_del_b_ctrl.frame.w;
		case TM_R15:	return pwm_del_a_ctrl.frame.w;
		case TM_R16:	return pwm_comp1a.frame.w;
		case TM_R17:	return pwm_comp2a.frame.w;
		case TM_R18:	return pwm_comp1b.frame.w;
		case TM_R19:	return pwm_comp2b.frame.w;
		case TM_R20:	return pwm_comp1c.frame.w;
		case TM_R21:	return pwm_comp2c.frame.w;
		case TM_R22:	return msg_cfg.frame.w;
		case TM_R23:	return msq_amcs_ctrl.frame.w;
		case TM_R24:	return msq_cmdr0.frame.w;
		case TM_R25:	return msq_cmdr1.frame.w;
		case TM_R26:	return msq_vbb.frame.w;
		case TM_R27:	return msq_vcmd.frame.w;
		case TM_R28:	return msq_vtemp.frame.w;
		case TM_R29:	return msq_vntc.frame.w;
		case TM_R30:	return msq_vos.frame.w;
		case TM_R31:	return irqm_cpu_it_pend.frame.w;
		case TM_R32:	return irqm_pdsp_it_pend.frame.w;
		case TM_R33:	return irqm_cpu_it_en.frame.w;
		case TM_R34:	return irqm_cpu_it_en_set.frame.w;
		case TM_R35:	return irqm_cpu_it_en_clr.frame.w;
		case TM_R36:	return irqm_pdsp_it_en.frame.w;
		case TM_R37:	return irqm_it_req.frame.w;
		case TM_R38:	return ftm_ft_status.frame.w;
		case TM_R39:	return ftm_ft_en.frame.w;
		case TM_R40:	return fg_nflt_ctrl.frame.w;
		case TM_R41:	return code_patch_addr.frame.w;
		case TM_R42:	return code_patch_data.frame.w;
		case TM_R43:	return adc_cfg.frame.w;
		case TM_R44:	return adc_ctrl.frame.w;
		case TM_R45:	return adc_result.frame.w;
		case TM_R46:	return per_enable.frame.w;
		case TM_R47:	return per_enable_set.frame.w;
		case TM_R48:	return per_enable_clr.frame.w;
		case TM_R49:	return pin_ctrl.frame.w;
		case TM_R50:	return system_ctrl.frame.w;
		case TM_R51:	return watchdog_ctrl.frame.w;
		case TM_R52:	return sys_status.frame.w;
		case TM_R53:	return ana_cfg.frame.w;
		case TM_R54:	return sys_timer_cfg.frame.w;
		case TM_R55:	return sys_timer.frame.w;
		case TM_R56:	return ipd_ctrl0.frame.w;
		case TM_R57:	return ipd_status0.frame.w;
		case TM_R58:	return bemf_ctrl.frame.w;
		case TM_R59:	return bemf_mux.frame.w;
		case TM_R60:	return bemf_status0.frame.w;
		case TM_R61:	return vds_cfg.frame.w;
		case TM_R62:	return sag_cfg.frame.w;
		case TM_R63:	return ee_timing.frame.w;
		case TM_R64:	return ee0_status.frame.w;
		case TM_R65:	return ee0_ctrl.frame.w;
		case TM_R66:	return ana_test0.frame.w;
		case TM_R67:	return ana_test1.frame.w;
		case TM_R68:	return ana_test2.frame.w;
		case TM_R69:	return ana_test3.frame.w;
		case TM_R70:	return dft_dmux_in.frame.w;
		case TM_R71:	return dft_ctrl0.frame.w;
		case TM_R72:	return dft_dmux.frame.w;
		case TM_R73:	return dft_ee_cfg.frame.w;
		case TM_R74:	return dft_ee0_bist.frame.w;
		case TM_R75:	return dft_ee0_bist_data.frame.w;
		case TM_R76:	return dft_ee1_bist.frame.w;
		case TM_R77:	return dft_ee1_bist_data.frame.w;
		case TM_R78:	return clkm_ctrl.frame.w;
		case TM_R79:	return timer_cfg.frame.w;
		case TM_R80:	return timer_txx_mux_src.frame.w;
		case TM_R81:	return timer_txx_pwm_mux_src.frame.w;
		case TM_R82:	return timer_txx_match.frame.w;
		case TM_R83:	return timer_status.frame.w;
		case TM_R84:	return timer_cnt.frame.w;
		case TM_R85:	return timer_cnt_buf.frame.w;
		case TM_R86:	return stimer0_cfg.frame.w;
		case TM_R87:	return i2c_cfg.frame.w;
		case TM_R88:	return i2c_ctrl.frame.w;
		case TM_R89:	return i2c_status.frame.w;
		case TM_R90:	return extpwm_cfg.frame.w;
		case TM_R91:	return extpwm_min_period.frame.w;
		case TM_R92:	return extpwm_max_period.frame.w;
		case TM_R93:	return extpwm_demod_width.frame.w;
		case TM_R94:	return extpwm_demod_period.frame.w;
		case TM_R95:	return extpwm_demod_extra.frame.w;
		case TM_R96:	return extpwm_status.frame.w;
		case TM_R97:	return nvm_cfg_0.frame.w;
		case TM_R98:	return nvm_cfg_1.frame.w;
		case TM_R99:	return nvm_cfg_2.frame.w;
		case TM_R100:	return nvm_cfg_3.frame.w;
		case TM_R101:	return nvm_cfg_4.frame.w;
		case TM_R102:	return nvm_cfg_5.frame.w;
		case TM_R103:	return nvm_cfg_6.frame.w;
		case TM_R104:	return nvm_cfg_7.frame.w;
		case TM_R105:	return nvm_cfg_8.frame.w;
		case TM_R106:	return nvm_cfg_9.frame.w;
		case TM_R107:	return nvm_cfg_10.frame.w;
		case TM_R108:	return nvm_cfg_11.frame.w;
		case TM_R109:	return nvm_cfg_12.frame.w;
		case TM_R110:	return nvm_cfg_13.frame.w;
		case TM_R111:	return nvm_cfg_14.frame.w;
		case TM_R112:	return nvm_cfg_15.frame.w;
		case TM_R113:	return nvm_cfg_16.frame.w;
		case TM_R114:	return nvm_cfg_17.frame.w;
		case TM_R115:	return nvm_cfg_18.frame.w;
		case TM_R116:	return nvm_cfg_19.frame.w;
		case TM_R117:	return nvm_cfg_20.frame.w;
		case TM_R118:	return nvm_cfg_21.frame.w;
		case TM_R119:	return nvm_cfg_22.frame.w;
		case TM_R120:	return nvm_cfg_23.frame.w;
		case TM_R121:	return nvm_cfg_24.frame.w;
		case TM_R122:	return nvm_cfg_25.frame.w;
		case TM_R123:	return nvm_cfg_26.frame.w;
		case TM_R124:	return nvm_cfg_27.frame.w;
		case TM_R125:	return nvm_cfg_28.frame.w;
		case TM_R126:	return nvm_cfg_29.frame.w;
		case TM_R127:	return nvm_cfg_30.frame.w;
		case TM_R128:	return nvm_cfg_31.frame.w;

		}
		return NULL;
	}

	CTestmodeRegs *init()	 				// clear the shadow memory for the registers
	{
		ee1_status.init(0);
		ee1_ctrl.init(0);
		hw_password_status.init(0);
		hw_revision.init(0);
		trim_cfg0.init(0);
		trim_cfg1.init(0);
		dig_cfg.init(0);
		device_cfg.init(0);
		sine_ctrl.init(0);
		pwm_dt_cfg.init(0);
		pwm_period_cfg.init(0);
		pwm_cfg.init(0);
		pwm_ph_ctrl.init(0);
		pwm_del_c_ctrl.init(0);
		pwm_del_b_ctrl.init(0);
		pwm_del_a_ctrl.init(0);
		pwm_comp1a.init(0);
		pwm_comp2a.init(0);
		pwm_comp1b.init(0);
		pwm_comp2b.init(0);
		pwm_comp1c.init(0);
		pwm_comp2c.init(0);
		msg_cfg.init(0);
		msq_amcs_ctrl.init(0);
		msq_cmdr0.init(0);
		msq_cmdr1.init(0);
		msq_vbb.init(0);
		msq_vcmd.init(0);
		msq_vtemp.init(0);
		msq_vntc.init(0);
		msq_vos.init(0);
		irqm_cpu_it_pend.init(0);
		irqm_pdsp_it_pend.init(0);
		irqm_cpu_it_en.init(0);
		irqm_cpu_it_en_set.init(0);
		irqm_cpu_it_en_clr.init(0);
		irqm_pdsp_it_en.init(0);
		irqm_it_req.init(0);
		ftm_ft_status.init(0);
		ftm_ft_en.init(0);
		fg_nflt_ctrl.init(0);
		code_patch_addr.init(0);
		code_patch_data.init(0);
		adc_cfg.init(0);
		adc_ctrl.init(0);
		adc_result.init(0);
		per_enable.init(0);
		per_enable_set.init(0);
		per_enable_clr.init(0);
		pin_ctrl.init(0);
		system_ctrl.init(0);
		watchdog_ctrl.init(0);
		sys_status.init(0);
		ana_cfg.init(0);
		sys_timer_cfg.init(0);
		sys_timer.init(0);
		ipd_ctrl0.init(0);
		ipd_status0.init(0);
		bemf_ctrl.init(0);
		bemf_mux.init(0);
		bemf_status0.init(0);
		vds_cfg.init(0);
		sag_cfg.init(0);
		ee_timing.init(0);
		ee0_status.init(0);
		ee0_ctrl.init(0);
		ana_test0.init(0);
		ana_test1.init(0);
		ana_test2.init(0);
		ana_test3.init(0);
		dft_dmux_in.init(0);
		dft_ctrl0.init(0);
		dft_dmux.init(0);
		dft_ee_cfg.init(0);
		dft_ee0_bist.init(0);
		dft_ee0_bist_data.init(0);
		dft_ee1_bist.init(0);
		dft_ee1_bist_data.init(0);
		clkm_ctrl.init(0);
		timer_cfg.init(0);
		timer_txx_mux_src.init(0);
		timer_txx_pwm_mux_src.init(0);
		timer_txx_match.init(0);
		timer_status.init(0);
		timer_cnt.init(0);
		timer_cnt_buf.init(0);
		stimer0_cfg.init(0);
		i2c_cfg.init(0);
		i2c_ctrl.init(0);
		i2c_status.init(0);
		extpwm_cfg.init(0);
		extpwm_min_period.init(0);
		extpwm_max_period.init(0);
		extpwm_demod_width.init(0);
		extpwm_demod_period.init(0);
		extpwm_demod_extra.init(0);
		extpwm_status.init(0);
		nvm_cfg_0.init(0);
		nvm_cfg_1.init(0);
		nvm_cfg_2.init(0);
		nvm_cfg_3.init(0);
		nvm_cfg_4.init(0);
		nvm_cfg_5.init(0);
		nvm_cfg_6.init(0);
		nvm_cfg_7.init(0);
		nvm_cfg_8.init(0);
		nvm_cfg_9.init(0);
		nvm_cfg_10.init(0);
		nvm_cfg_11.init(0);
		nvm_cfg_12.init(0);
		nvm_cfg_13.init(0);
		nvm_cfg_14.init(0);
		nvm_cfg_15.init(0);
		nvm_cfg_16.init(0);
		nvm_cfg_17.init(0);
		nvm_cfg_18.init(0);
		nvm_cfg_19.init(0);
		nvm_cfg_20.init(0);
		nvm_cfg_21.init(0);
		nvm_cfg_22.init(0);
		nvm_cfg_23.init(0);
		nvm_cfg_24.init(0);
		nvm_cfg_25.init(0);
		nvm_cfg_26.init(0);
		nvm_cfg_27.init(0);
		nvm_cfg_28.init(0);
		nvm_cfg_29.init(0);
		nvm_cfg_30.init(0);
		nvm_cfg_31.init(0);

		return this;
	}

	CTestmodeRegs *clr()	 				// clear the shadow memory for the registers
	{
		ee1_status.clr();
		ee1_ctrl.clr();
		hw_password_status.clr();
		hw_revision.clr();
		trim_cfg0.clr();
		trim_cfg1.clr();
		dig_cfg.clr();
		device_cfg.clr();
		sine_ctrl.clr();
		pwm_dt_cfg.clr();
		pwm_period_cfg.clr();
		pwm_cfg.clr();
		pwm_ph_ctrl.clr();
		pwm_del_c_ctrl.clr();
		pwm_del_b_ctrl.clr();
		pwm_del_a_ctrl.clr();
		pwm_comp1a.clr();
		pwm_comp2a.clr();
		pwm_comp1b.clr();
		pwm_comp2b.clr();
		pwm_comp1c.clr();
		pwm_comp2c.clr();
		msg_cfg.clr();
		msq_amcs_ctrl.clr();
		msq_cmdr0.clr();
		msq_cmdr1.clr();
		msq_vbb.clr();
		msq_vcmd.clr();
		msq_vtemp.clr();
		msq_vntc.clr();
		msq_vos.clr();
		irqm_cpu_it_pend.clr();
		irqm_pdsp_it_pend.clr();
		irqm_cpu_it_en.clr();
		irqm_cpu_it_en_set.clr();
		irqm_cpu_it_en_clr.clr();
		irqm_pdsp_it_en.clr();
		irqm_it_req.clr();
		ftm_ft_status.clr();
		ftm_ft_en.clr();
		fg_nflt_ctrl.clr();
		code_patch_addr.clr();
		code_patch_data.clr();
		adc_cfg.clr();
		adc_ctrl.clr();
		adc_result.clr();
		per_enable.clr();
		per_enable_set.clr();
		per_enable_clr.clr();
		pin_ctrl.clr();
		system_ctrl.clr();
		watchdog_ctrl.clr();
		sys_status.clr();
		ana_cfg.clr();
		sys_timer_cfg.clr();
		sys_timer.clr();
		ipd_ctrl0.clr();
		ipd_status0.clr();
		bemf_ctrl.clr();
		bemf_mux.clr();
		bemf_status0.clr();
		vds_cfg.clr();
		sag_cfg.clr();
		ee_timing.clr();
		ee0_status.clr();
		ee0_ctrl.clr();
		ana_test0.clr();
		ana_test1.clr();
		ana_test2.clr();
		ana_test3.clr();
		dft_dmux_in.clr();
		dft_ctrl0.clr();
		dft_dmux.clr();
		dft_ee_cfg.clr();
		dft_ee0_bist.clr();
		dft_ee0_bist_data.clr();
		dft_ee1_bist.clr();
		dft_ee1_bist_data.clr();
		clkm_ctrl.clr();
		timer_cfg.clr();
		timer_txx_mux_src.clr();
		timer_txx_pwm_mux_src.clr();
		timer_txx_match.clr();
		timer_status.clr();
		timer_cnt.clr();
		timer_cnt_buf.clr();
		stimer0_cfg.clr();
		i2c_cfg.clr();
		i2c_ctrl.clr();
		i2c_status.clr();
		extpwm_cfg.clr();
		extpwm_min_period.clr();
		extpwm_max_period.clr();
		extpwm_demod_width.clr();
		extpwm_demod_period.clr();
		extpwm_demod_extra.clr();
		extpwm_status.clr();
		nvm_cfg_0.clr();
		nvm_cfg_1.clr();
		nvm_cfg_2.clr();
		nvm_cfg_3.clr();
		nvm_cfg_4.clr();
		nvm_cfg_5.clr();
		nvm_cfg_6.clr();
		nvm_cfg_7.clr();
		nvm_cfg_8.clr();
		nvm_cfg_9.clr();
		nvm_cfg_10.clr();
		nvm_cfg_11.clr();
		nvm_cfg_12.clr();
		nvm_cfg_13.clr();
		nvm_cfg_14.clr();
		nvm_cfg_15.clr();
		nvm_cfg_16.clr();
		nvm_cfg_17.clr();
		nvm_cfg_18.clr();
		nvm_cfg_19.clr();
		nvm_cfg_20.clr();
		nvm_cfg_21.clr();
		nvm_cfg_22.clr();
		nvm_cfg_23.clr();
		nvm_cfg_24.clr();
		nvm_cfg_25.clr();
		nvm_cfg_26.clr();
		nvm_cfg_27.clr();
		nvm_cfg_28.clr();
		nvm_cfg_29.clr();
		nvm_cfg_30.clr();
		nvm_cfg_31.clr();

		return this;
	}

	CTestmodeRegs *reset()	 				// clear the shadow memory for the registers
	{
		ee1_status.reset();
		ee1_ctrl.reset();
		hw_password_status.reset();
		hw_revision.reset();
		trim_cfg0.reset();
		trim_cfg1.reset();
		dig_cfg.reset();
		device_cfg.reset();
		sine_ctrl.reset();
		pwm_dt_cfg.reset();
		pwm_period_cfg.reset();
		pwm_cfg.reset();
		pwm_ph_ctrl.reset();
		pwm_del_c_ctrl.reset();
		pwm_del_b_ctrl.reset();
		pwm_del_a_ctrl.reset();
		pwm_comp1a.reset();
		pwm_comp2a.reset();
		pwm_comp1b.reset();
		pwm_comp2b.reset();
		pwm_comp1c.reset();
		pwm_comp2c.reset();
		msg_cfg.reset();
		msq_amcs_ctrl.reset();
		msq_cmdr0.reset();
		msq_cmdr1.reset();
		msq_vbb.reset();
		msq_vcmd.reset();
		msq_vtemp.reset();
		msq_vntc.reset();
		msq_vos.reset();
		irqm_cpu_it_pend.reset();
		irqm_pdsp_it_pend.reset();
		irqm_cpu_it_en.reset();
		irqm_cpu_it_en_set.reset();
		irqm_cpu_it_en_clr.reset();
		irqm_pdsp_it_en.reset();
		irqm_it_req.reset();
		ftm_ft_status.reset();
		ftm_ft_en.reset();
		fg_nflt_ctrl.reset();
		code_patch_addr.reset();
		code_patch_data.reset();
		adc_cfg.reset();
		adc_ctrl.reset();
		adc_result.reset();
		per_enable.reset();
		per_enable_set.reset();
		per_enable_clr.reset();
		pin_ctrl.reset();
		system_ctrl.reset();
		watchdog_ctrl.reset();
		sys_status.reset();
		ana_cfg.reset();
		sys_timer_cfg.reset();
		sys_timer.reset();
		ipd_ctrl0.reset();
		ipd_status0.reset();
		bemf_ctrl.reset();
		bemf_mux.reset();
		bemf_status0.reset();
		vds_cfg.reset();
		sag_cfg.reset();
		ee_timing.reset();
		ee0_status.reset();
		ee0_ctrl.reset();
		ana_test0.reset();
		ana_test1.reset();
		ana_test2.reset();
		ana_test3.reset();
		dft_dmux_in.reset();
		dft_ctrl0.reset();
		dft_dmux.reset();
		dft_ee_cfg.reset();
		dft_ee0_bist.reset();
		dft_ee0_bist_data.reset();
		dft_ee1_bist.reset();
		dft_ee1_bist_data.reset();
		clkm_ctrl.reset();
		timer_cfg.reset();
		timer_txx_mux_src.reset();
		timer_txx_pwm_mux_src.reset();
		timer_txx_match.reset();
		timer_status.reset();
		timer_cnt.reset();
		timer_cnt_buf.reset();
		stimer0_cfg.reset();
		i2c_cfg.reset();
		i2c_ctrl.reset();
		i2c_status.reset();
		extpwm_cfg.reset();
		extpwm_min_period.reset();
		extpwm_max_period.reset();
		extpwm_demod_width.reset();
		extpwm_demod_period.reset();
		extpwm_demod_extra.reset();
		extpwm_status.reset();
		nvm_cfg_0.reset();
		nvm_cfg_1.reset();
		nvm_cfg_2.reset();
		nvm_cfg_3.reset();
		nvm_cfg_4.reset();
		nvm_cfg_5.reset();
		nvm_cfg_6.reset();
		nvm_cfg_7.reset();
		nvm_cfg_8.reset();
		nvm_cfg_9.reset();
		nvm_cfg_10.reset();
		nvm_cfg_11.reset();
		nvm_cfg_12.reset();
		nvm_cfg_13.reset();
		nvm_cfg_14.reset();
		nvm_cfg_15.reset();
		nvm_cfg_16.reset();
		nvm_cfg_17.reset();
		nvm_cfg_18.reset();
		nvm_cfg_19.reset();
		nvm_cfg_20.reset();
		nvm_cfg_21.reset();
		nvm_cfg_22.reset();
		nvm_cfg_23.reset();
		nvm_cfg_24.reset();
		nvm_cfg_25.reset();
		nvm_cfg_26.reset();
		nvm_cfg_27.reset();
		nvm_cfg_28.reset();
		nvm_cfg_29.reset();
		nvm_cfg_30.reset();
		nvm_cfg_31.reset();

		return this;
	}

//--------------------------------------
// Shadow memory for testmode registers
public:

	testmode0			ee1_status;
	testmode1			ee1_ctrl;
	testmode2			hw_password_status;
	testmode3			hw_revision;
	testmode4			trim_cfg0;
	testmode5			trim_cfg1;
	testmode6			dig_cfg;
	testmode7			device_cfg;
	testmode8			sine_ctrl;
	testmode9			pwm_dt_cfg;
	testmode10			pwm_period_cfg;
	testmode11			pwm_cfg;
	testmode12			pwm_ph_ctrl;
	testmode13			pwm_del_c_ctrl;
	testmode14			pwm_del_b_ctrl;
	testmode15			pwm_del_a_ctrl;
	testmode16			pwm_comp1a;
	testmode17			pwm_comp2a;
	testmode18			pwm_comp1b;
	testmode19			pwm_comp2b;
	testmode20			pwm_comp1c;
	testmode21			pwm_comp2c;
	testmode22			msg_cfg;
	testmode23			msq_amcs_ctrl;
	testmode24			msq_cmdr0;
	testmode25			msq_cmdr1;
	testmode26			msq_vbb;
	testmode27			msq_vcmd;
	testmode28			msq_vtemp;
	testmode29			msq_vntc;
	testmode30			msq_vos;
	testmode31			irqm_cpu_it_pend;
	testmode32			irqm_pdsp_it_pend;
	testmode33			irqm_cpu_it_en;
	testmode34			irqm_cpu_it_en_set;
	testmode35			irqm_cpu_it_en_clr;
	testmode36			irqm_pdsp_it_en;
	testmode37			irqm_it_req;
	testmode38			ftm_ft_status;
	testmode39			ftm_ft_en;
	testmode40			fg_nflt_ctrl;
	testmode41			code_patch_addr;
	testmode42			code_patch_data;
	testmode43			adc_cfg;
	testmode44			adc_ctrl;
	testmode45			adc_result;
	testmode46			per_enable;
	testmode47			per_enable_set;
	testmode48			per_enable_clr;
	testmode49			pin_ctrl;
	testmode50			system_ctrl;
	testmode51			watchdog_ctrl;
	testmode52			sys_status;
	testmode53			ana_cfg;
	testmode54			sys_timer_cfg;
	testmode55			sys_timer;
	testmode56			ipd_ctrl0;
	testmode57			ipd_status0;
	testmode58			bemf_ctrl;
	testmode59			bemf_mux;
	testmode60			bemf_status0;
	testmode61			vds_cfg;
	testmode62			sag_cfg;
	testmode63			ee_timing;
	testmode64			ee0_status;
	testmode65			ee0_ctrl;
	testmode66			ana_test0;
	testmode67			ana_test1;
	testmode68			ana_test2;
	testmode69			ana_test3;
	testmode70			dft_dmux_in;
	testmode71			dft_ctrl0;
	testmode72			dft_dmux;
	testmode73			dft_ee_cfg;
	testmode74			dft_ee0_bist;
	testmode75			dft_ee0_bist_data;
	testmode76			dft_ee1_bist;
	testmode77			dft_ee1_bist_data;
	testmode78			clkm_ctrl;
	testmode79			timer_cfg;
	testmode80			timer_txx_mux_src;
	testmode81			timer_txx_pwm_mux_src;
	testmode82			timer_txx_match;
	testmode83			timer_status;
	testmode84			timer_cnt;
	testmode85			timer_cnt_buf;
	testmode86			stimer0_cfg;
	testmode87			i2c_cfg;
	testmode88			i2c_ctrl;
	testmode89			i2c_status;
	testmode90			extpwm_cfg;
	testmode91			extpwm_min_period;
	testmode92			extpwm_max_period;
	testmode93			extpwm_demod_width;
	testmode94			extpwm_demod_period;
	testmode95			extpwm_demod_extra;
	testmode96			extpwm_status;
	testmode97			nvm_cfg_0;
	testmode98			nvm_cfg_1;
	testmode99			nvm_cfg_2;
	testmode100			nvm_cfg_3;
	testmode101			nvm_cfg_4;
	testmode102			nvm_cfg_5;
	testmode103			nvm_cfg_6;
	testmode104			nvm_cfg_7;
	testmode105			nvm_cfg_8;
	testmode106			nvm_cfg_9;
	testmode107			nvm_cfg_10;
	testmode108			nvm_cfg_11;
	testmode109			nvm_cfg_12;
	testmode110			nvm_cfg_13;
	testmode111			nvm_cfg_14;
	testmode112			nvm_cfg_15;
	testmode113			nvm_cfg_16;
	testmode114			nvm_cfg_17;
	testmode115			nvm_cfg_18;
	testmode116			nvm_cfg_19;
	testmode117			nvm_cfg_20;
	testmode118			nvm_cfg_21;
	testmode119			nvm_cfg_22;
	testmode120			nvm_cfg_23;
	testmode121			nvm_cfg_24;
	testmode122			nvm_cfg_25;
	testmode123			nvm_cfg_26;
	testmode124			nvm_cfg_27;
	testmode125			nvm_cfg_28;
	testmode126			nvm_cfg_29;
	testmode127			nvm_cfg_30;
	testmode128			nvm_cfg_31;		

};

typedef union pTestmodeRegs_u
{
	testmode0			*ee1_status;
	testmode1			*ee1_ctrl;
	testmode2			*hw_password_status;
	testmode3			*hw_revision;
	testmode4			*trim_cfg0;
	testmode5			*trim_cfg1;
	testmode6			*dig_cfg;
	testmode7			*device_cfg;
	testmode8			*sine_ctrl;
	testmode9			*pwm_dt_cfg;
	testmode10			*pwm_period_cfg;
	testmode11			*pwm_cfg;
	testmode12			*pwm_ph_ctrl;
	testmode13			*pwm_del_c_ctrl;
	testmode14			*pwm_del_b_ctrl;
	testmode15			*pwm_del_a_ctrl;
	testmode16			*pwm_comp1a;
	testmode17			*pwm_comp2a;
	testmode18			*pwm_comp1b;
	testmode19			*pwm_comp2b;
	testmode20			*pwm_comp1c;
	testmode21			*pwm_comp2c;
	testmode22			*msg_cfg;
	testmode23			*msq_amcs_ctrl;
	testmode24			*msq_cmdr0;
	testmode25			*msq_cmdr1;
	testmode26			*msq_vbb;
	testmode27			*msq_vcmd;
	testmode28			*msq_vtemp;
	testmode29			*msq_vntc;
	testmode30			*msq_vos;
	testmode31			*irqm_cpu_it_pend;
	testmode32			*irqm_pdsp_it_pend;
	testmode33			*irqm_cpu_it_en;
	testmode34			*irqm_cpu_it_en_set;
	testmode35			*irqm_cpu_it_en_clr;
	testmode36			*irqm_pdsp_it_en;
	testmode37			*irqm_it_req;
	testmode38			*ftm_ft_status;
	testmode39			*ftm_ft_en;
	testmode40			*fg_nflt_ctrl;
	testmode41			*code_patch_addr;
	testmode42			*code_patch_data;
	testmode43			*adc_cfg;
	testmode44			*adc_ctrl;
	testmode45			*adc_result;
	testmode46			*per_enable;
	testmode47			*per_enable_set;
	testmode48			*per_enable_clr;
	testmode49			*pin_ctrl;
	testmode50			*system_ctrl;
	testmode51			*watchdog_ctrl;
	testmode52			*sys_status;
	testmode53			*ana_cfg;
	testmode54			*sys_timer_cfg;
	testmode55			*sys_timer;
	testmode56			*ipd_ctrl0;
	testmode57			*ipd_status0;
	testmode58			*bemf_ctrl;
	testmode59			*bemf_mux;
	testmode60			*bemf_status0;
	testmode61			*vds_cfg;
	testmode62			*sag_cfg;
	testmode63			*ee_timing;
	testmode64			*ee0_status;
	testmode65			*ee0_ctrl;
	testmode66			*ana_test0;
	testmode67			*ana_test1;
	testmode68			*ana_test2;
	testmode69			*ana_test3;
	testmode70			*dft_dmux_in;
	testmode71			*dft_ctrl0;
	testmode72			*dft_dmux;
	testmode73			*dft_ee_cfg;
	testmode74			*dft_ee0_bist;
	testmode75			*dft_ee0_bist_data;
	testmode76			*dft_ee1_bist;
	testmode77			*dft_ee1_bist_data;
	testmode78			*clkm_ctrl;
	testmode79			*timer_cfg;
	testmode80			*timer_txx_mux_src;
	testmode81			*timer_txx_pwm_mux_src;
	testmode82			*timer_txx_match;
	testmode83			*timer_status;
	testmode84			*timer_cnt;
	testmode85			*timer_cnt_buf;
	testmode86			*stimer0_cfg;
	testmode87			*i2c_cfg;
	testmode88			*i2c_ctrl;
	testmode89			*i2c_status;
	testmode90			*extpwm_cfg;
	testmode91			*extpwm_min_period;
	testmode92			*extpwm_max_period;
	testmode93			*extpwm_demod_width;
	testmode94			*extpwm_demod_period;
	testmode95			*extpwm_demod_extra;
	testmode96			*extpwm_status;
	testmode97			*nvm_cfg_0;
	testmode98			*nvm_cfg_1;
	testmode97			*nvm_cfg_2;
	testmode98			*nvm_cfg_3;
	testmode99			*nvm_cfg_4;
	testmode100			*nvm_cfg_5;
	testmode101			*nvm_cfg_6;
	testmode102			*nvm_cfg_7;
	testmode103			*nvm_cfg_8;
	testmode104			*nvm_cfg_9;
	testmode105			*nvm_cfg_10;
	testmode106			*nvm_cfg_11;
	testmode107			*nvm_cfg_12;
	testmode108			*nvm_cfg_13;
	testmode109			*nvm_cfg_14;
	testmode110			*nvm_cfg_15;
	testmode111			*nvm_cfg_16;
	testmode112			*nvm_cfg_17;
	testmode113			*nvm_cfg_18;
	testmode114			*nvm_cfg_19;
	testmode115			*nvm_cfg_20;
	testmode116			*nvm_cfg_21;
	testmode117			*nvm_cfg_22;
	testmode118			*nvm_cfg_23;
	testmode119			*nvm_cfg_24;
	testmode120			*nvm_cfg_25;
	testmode121			*nvm_cfg_26;
	testmode122			*nvm_cfg_27;
	testmode123			*nvm_cfg_28;
	testmode124			*nvm_cfg_29;
	testmode125			*nvm_cfg_30;
	testmode126			*nvm_cfg_31;

} pTestmodeRegs;


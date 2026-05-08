
//address
#define		CHIP_ADDRESS								0xAA	//0x55 is chip address, shifted over 1 bit for R\W is 0xAA

#define		CLEAR_REGISTER								0x0

#define		EE_ANALOG_TRIM_3							0x8	
#define		EE_ANALOG_TRIM_2							0x7
#define		EE_ANALOG_TRIM								0xF	
#define		EE_DIGITAL_TRIM_5							0xE	
#define		EE_DIGITAL_TRIM_4							0xD	
#define		EE_DIGITAL_TRIM_3							0xC	
#define		EE_DIGITAL_TRIM_2							0xB	
#define		EE_DIGITAL_TRIM_1							0xA	
#define		TRIM_OCL_SLEW								0x1C

#define		EE_DEVICE_INFO_0							0x00
#define		EE_DEVICE_INFO_1							0x01	
#define		EE_DEVICE_INFO_2							0x02	
#define		EE_DEVICE_INFO_3							0x03	
#define		EE_DEVICE_INFO_4							0x04
#define		EE_DEVICE_INFO_5							0x05
#define		EE_DEVICE_INFO_6							0x06
#define		EE_DEVICE_INFO_7							0x07

#define		SHADOW_DIGITAL_TRIM_0						0x49	//82
#define		SHADOW_DIGITAL_TRIM_1						0x4A	//82
#define		SHADOW_DIGITAL_TRIM_2						0x4B	//71	updated JD
#define		SHADOW_DIGITAL_TRIM_3						0x4C	//71	updated JD
#define		SHADOW_DIGITAL_TRIM_4						0x4D	//71	updated JD
#define		SHADOW_DIGITAL_TRIM_5						0x4E	//71	updated JD
#define		SHADOW_ANALOG_TRIM							0x4F	//95	updated JD	
#define		SHADOW_ANALOG_TRIM_2						0x47	//95	updated JD	
#define		SHADOW_ANALOG_TRIM_3						0x48	//95	updated JD	
#define		SHADOW_TRIM_OCL_SLEW						0x5C	//92

#define		TEST_ADC_VBB								0x88	
#define		TEST_ADC_SPD								0x89
#define		TEST_ADC_DIE_TEMP							0x8A

#define		ECC_ERROR_STATUS							0x8B

#define		EE_CNTRL									0xA1	// 161
#define		EE_ADD_MODE									0xA0	//updated JD
#define		EE_ADDRESS									0xA2	//updated JD
#define		EE_DATA_IN									0xA3	// 163
#define		EE_DATA_OUT									0xA4	// 164
#define		TEST_SPD_DUTY								0xA5
#define		TEST_CNTRL_1								0xA6
#define		TEST_CNTRL_2								0xA7
#define		TEST_MUX									0xA8	// 168
#define		TEST_CNTRL_3								0xA9
#define		TEST_SIG_SEL_3								0xAA
#define		SCAN_CNTRL									0xFA	//updated JD
#define		I2C_CNTRL									0xB4	// 161
#define		TEST_CNTRL_UNLOCK							0xBE
#define		TEST_CNTRL_UNLOCK_CODE						0x1
#define		TRIM_UNLOCK									0xBF	// EEPROM registers 

#define		AT_IBIAS_MSB								0x100
#define		AT_IBIAS_3SB								0x80
#define		AT_IBIAS_2SB								0x40
#define		AT_IBIAS_LSB								0x20

#define		AT_VBG_MSB									0x10
#define		AT_VBG_4SB									0x8
#define		AT_VBG_3SB									0x4
#define		AT_VBG_2SB									0x2
#define		AT_VBG_LSB									0x1

#define		AT_PLL_MSB									0x4000
#define		AT_PLL_5SB									0x2000
#define		AT_PLL_4SB									0x1000
#define		AT_PLL_3SB									0x800
#define		AT_PLL_2SB									0x400
#define		AT_PLL_LSB									0x200
#define		PLL_TRIM_BITS								6

#define		AT_HS_VDS_MSB								0x80
#define		AT_HS_VDS_3SB								0x40
#define		AT_HS_VDS_2SB								0x20
#define		AT_HS_VDS_LSB								0x10
#define		AT_HS_VDS_PRE								0x0

#define		AT_LS_VDS_MSB								0x8
#define		AT_LS_VDS_3SB								0x4
#define		AT_LS_VDS_2SB								0x2
#define		AT_LS_VDS_LSB								0x1
#define		AT_LS_VDS_PRE								0x0

#define		AT_IBIAS_MSB								0x100
#define		AT_IBIAS_3SB								0x80
#define		AT_IBIAS_2SB								0x40
#define		AT_IBIAS_LSB								0x20


//SHADOW_DIGITAL_TRIM_1		0x52
#define		VBB_8V_UVLO_MODE							0x004
#define		SPD_VSP_MODE								0x008
#define		SLEW_320NS									0xC00
#define		SLEW_240NS									0x800

#define		SLEW_160NS									0x0100		


#define		LS_SLEW_LSB									0x0100		//updated JD
#define		HS_SLEW_LSB									0x1000		//updated JD
#define		LS_SLEW_2SB									0x0200		//updated JD
#define		HS_SLEW_2SB									0x2000		//updated JD
#define		LS_SLEW_3SB									0x0400		//updated JD
#define		HS_SLEW_3SB									0x4000		//updated JD
#define		LS_SLEW_MSB									0x0800		//updated JD
#define		HS_SLEW_MSB									0x8000		//updated JD
//#define		SLEW_TRIMS									16

#define		SHOVE_VREG7									0x0600

#define		BEMF_550MV_HYST								0x60
#define		BEMF_300MV_HYST								0x40
#define		BEMF_50MV_HYST								0x20
#define		BEMF_200MV_HYST								0x0
#define		BEMF_0MV_HYST								0x0

//SHADOW_DIGITAL_TRIM_2		0x53
#define		STANDBY_DIS									0x1
#define		PWM_FREQ_24K_48K							0x2
#define		VBB_OV_DIS									0x2000
#define		VBB_40V_OV									0x4000
#define		VBB_ADC_38V_RANGE							0x8000

//ADC defines (still ADDR 0x5C)
#define		ADC_AUTOZERO								0x8000
#define		TRIM_OCL_GAIN_MAX							0x70
#define		TRIM_OCL_OFFST_MAX							0x07
#define		BEST_GAIN_CODE								0x20

//EE_CNTRL				0xA1	
#define		EE_ENABLE									0x1					
#define		EE_ERASE									0x2
#define		EE_PROGRAM									0x4
#define		EE_READ										0x8
#define		EE_ROW_PRECHARGE							0x10

//EE_ADD_MODE			0xA2	
#define		EE_BLOCK_NORMAL								0x00					
#define		EE_BLOCK_ODD								0x01
#define		EE_BLOCK_EVEN								0x02
#define		EE_BLOCK_ALL								0x03

#define		EE_TM_VREAD_Nom								0x000				
#define		EE_TM_VREAD_Low								0x004
#define		EE_TM_VREAD_High							0x008
//#define		EE_TM_VREAD_High							0x010
#define		EE_TM_VREAD_EXT								0x00C
#define		EE_TM_VREF_OUT_IREAD						0x200
#define		EE_TM_VREF_OUT_NOM							0x280
#define		EE_TM_VREF_OUT_VLIM							0x300

#define		EE_TM_IREAD_10UA							0x000			
#define		EE_TM_IREAD_5UA								0x400
#define		EE_TM_IREAD_10UA_2							0x800
#define		EE_TM_IREAD_20UA							0xC00
			
//TEST_SPD_DUTY				0xA5
#define		PWM_50PC									0x100		// 50% duty cycle pwm duty 
#define		PWM_50p25PC									0x103		// 50.3% duty cycle pwm duty 
#define		PWM_49p75PC									0x0FC		// 49.7% duty cycle pwm duty

//TEST_CNTRL_1			0xA6				
#define		TWO_BYTE									0x0				
#define		THREE_BYTE									0x1
#define		ECC_ENABLE									0x0
#define		ECC_DISABLE									0x2
#define		CLEAR_EE_CNTL_ONSTARTBIT					0x0				
#define		NOCLEAR_EE_CNTL_ONSTARTBIT					0x4
#define		LOAD_LOGIC_FROM_EEPROM						0x8

#define		TC_NONE										0x00
#define		TC_BEMF_TEST								0x0001
#define		TC_HYST_BEMF_TEST							0x0800
#define		TC_HYST_EN									0x0400
#define		TC_BRIDGE_LEAKAGE							0x40

#define		STANDBY_ENABLE								0x0
#define		DISABLE_LOCK								0x2000
#define		DISABLE_FAULTS								0x4000
#define		FREE_RUN									0x0010		
#define		M_TEST										0x0800

#define		RESET_PART									0x2000
#define		EXIT_I2C									0x4000
#define		TESTMODE_ENABLE								0x8000
#define		VDS_OCL_BIT									0x1000


//TEST_CNTRL_2			0xA7
#define	ADC_VBB					0x400
#define	ADC_DUTY				0x800
#define	ADC_TEMP				0xC00
#define	TC2_LS_OUTA				0x1		//bit 0
#define	TC2_HS_OUTA				0x2		//bit 1
#define	TC2_LS_OUTB				0x4		//bit 2
#define	TC2_HS_OUTB				0x8		//bit 3
#define	TC2_LS_OUTC				0x10	//bit 4
#define	TC2_HS_OUTC				0x20	//bit 5
#define	TC2_CP_SLP				0x200	//bit 9
#define	TC2_I2C_CLK_MUX			0x4000	//bit 14
#define	TC2_DRV_OUT_CNTRL		0x0080	//bit 7

//SCAN_CNTRL	0xBE
#define	IDDQ_TEST_ENABLE		0x20
#define	TC_CP_CLK_EXT_DIR		0x100
#define	TC_CP_SRC_DRV_DISABLE	0x200


//TEST_MUX			0xA8		TEST pin mux'd
#define		MUXA_ENABLE									0x020

//TSEL_A
#define		MUXA										0x800
#define		MUXA_VBG									0x0021	// TSEL_A=1
#define		MUXA_IBIAS									0x0022	// TSEL_A=2
#define		MUXA_PTAT									0x0023	// TSEL_A=3
#define		MUXA_TSD									0x0024	// TSEL_A=4
#define		MUXA_VREG7_ATT								0x0026	// TSEL_A=6
#define		MUXA_VREG3P3A_ATT							0x0027	// TSEL_A=6
#define		MUXA_VREG3P3D_ATT							0x0028	// TSEL_A=6
#define		MUXA_VREG3P3P_ATT							0x0029	// TSEL_A=6
#define		MUXA_VBB_COMP								0xB3
#define		MUXA_VBB_COMP_NS							0x4D
#define		MUXA_VBB_COMP_S								0x33

#define		TSD_STACK_FF2								0x0F24	// TSD stack to FF1, Kelvin to FF2
 
#define		MUXA_EECP									0x1D	// updated JD
#define		TSDI_OFF									0x10	// TSEL_A=5 sets shuts off iTSD so we'll measure trip points accurately
#define		VBOK										0x08	//
#define		TSD_DISABLE									0x20	// disable TSD

#define		MUXA_VOCL									0xD80	// TSEL_A=11
#define		MUXA_VOCL_REF								0xE00	// TSEL_A=12

//TSEL_D
#define		MUXD_OVERI_IN								0x41		// TSEL_D= 1  Over current O/p from OCL comp, Tests OCL Level or IPD_ZT levels


//BEMF comp output select		TEST pin BEMF output
#define		MUXA_BEMF_Z_B_RISING						0x0000
#define		MUXA_BEMF_Z_A_FALLING						0x0002
#define		MUXA_BEMF_Z_C_RISING						0x0004
#define		MUXA_BEMF_Z_B_FALLING						0x0006
#define		MUXA_BEMF_Z_A_RISING						0x0008
#define		MUXA_BEMF_Z_C_FALLING						0x000A

#define		MUXD_BEMF_Z_B_RISING						0x0000
#define		MUXD_BEMF_Z_A_FALLING						0x0080
#define		MUXD_BEMF_Z_C_RISING						0x0100
#define		MUXD_BEMF_Z_B_FALLING						0x0180
#define		MUXD_BEMF_Z_A_RISING						0x0200
#define		MUXD_BEMF_Z_C_FALLING						0x0280

//TEST_CONTROL_REG3	0xA9		NFLT pin mux'd
#define		MUXD_FG										0x4
#define		MUXD_VDD_OK									0xC	
#define		MUXD_VBB_OK									0x14	
#define		MUXD_TEMP_OK								0x1C
#define		MUXD_BEMF									0x4C
#define		MUXD_VBBOV_OK								0x5C

#define		MUXD_PLL_CLK								0x44
#define		MUXD_OCL_VDS_SINK							0x45			
#define		MUXD_OCP_VDS_SINK							0x46	// Fault LS
#define		MUXD_OCP_VDS_SOURCE							0x47	// Fault HS
#define		MUXD_ADC_COMP_OUT							0x48

#define		MUX_CP_OK									0x154
#define		TB_DIG_EN									0x40
#define		MUXD_FAULTS									0xB	//High or Low Side fault detected.
#define		MUXD_VBB_ZERO								0x4A	// coded into ZERO_CMP_OUTB_RISE_VBB etc
#define		MUXD_GND_ZERO								0x65	// coded into ZERO_CMP_OUTB_RISE_GND etc

#define		MUXD_VDD_OV									0x4B

#define		MUXD_SPD_SCHMITT							0x84	//0x50
#define		MUXD_DRV_EN									0x1A	//0x58	// High~ drive is enabled ~ use for Duty On Off test


//TEST_CNTRL_3			0xA9
#define		TC_BGOK_MARGIN								0x1
#define		TC_TM_VDS									0x2
#define		TC_OCL_SEL3									0x600
#define		TC_OCL_SEL5									0xA00
#define		TC_OCL_SEL7									0xE00
#define		TC_OCL_SEL9									0x1200
#define		TC_OCL_SEL11								0x1600
#define		TC_TM_DIGMUX								0xAC		//enable digital test signals on FF1

#define		DMUX_FF1									0x0080
#define		DMUX_FF2									0x8000
#define		DMUX_CLK_FB									0x0005
#define		DMUX_CLK_REF								0x0006
#define		MUX_VDDOK									0xC		//VDD ok, Test: VDD UVLO trip points
#define		MUX_VBBOK									0x14	//VBB ok, Test: VBB UVLO trip points
#define		MUX_TEMPOK									0x1C	//Temp ok, Test: TSD trip points
#define		MUX_PLLCLK									0x24	//test signal for looking at PLL clock
#define		MUX_OVER_I									0x2C	//overcurrent output from OCL comparator; test OCL level of IPD-ZT levels
#define		DMUX_TSD									0x34
#define		MUX_REG7OK									0x3C
#define		MUX_ADC_COMP								0x44	//ADC Comparator Output
#define		MUX_BEMF_COMP								0x32	//BEMF Comparator O/p after first sync Reg
#define		MUX_BEMF_COMP_NS							0x22	//BEMF Comparator O/p, no sync
#define		MUX_VBB_COMP1								0xA300	//VBB-Phase Comparator, after first sync Reg
#define		MUX_VBB_OV									0x35	//VBB over voltage
#define		START_COAST									0x64	//High: start coasting
#define		enExtPwmDuty								0x6C
#define		startUpTestModeSigOut						0x74	//trigger output for Align Test or Spin Up Test/default output on TEST pin
#define		zeroCurr									0x7C
#define		extPwmIn									0x84	//external Pwm Input, Logic input level
#define		syncOk										0x8C	//High: chip is ready to or already in sine mode
#define		syncError									0x94	//High: chip loss sync with bemf in sine mode
#define		posError									0x9C	//phase advance adjustment feedback
#define		negError									0xA4	//phase advance adjustment feedback
#define		bemfWindow									0xAC	//sine mode bemf window
#define		MUX_BEMF_FILTERED							0xB4	//bemfCompAfFilter	Filtered bemf comparator output
#define		bemfSampEn									0xBC	//High: bemf comparator outputs are checked
#define		driveEnable									0xC4	//High: drive is enabled
#define		driveOn										0xCC	//High: drive is on
#define		fastMode									0xD4	//High: fast mode
#define		blankZeroCross								0xDC	//blank ored with zero cross
#define		MUXD_PHA_DLAY								0xE4	//~(hson[0]^lson[0])**	for testing Phase A bridge delay
#define		MUXD_PHB_DLAY								0xEC	//~(hson[1]^lson[1])**	for testing Phase B bridge delay
#define		MUXD_PHC_DLAY								0xF4	//~(hson[2]^lson[2])**	for testing Phase C bridge delay
#define		MUX_FAULTS									0xFC	//FAULTS	High or Low Side fault detected
#define		FORCE_STANDBY								0x104 	//standby	High = in stanby mode
#define		eeprog										0x10C	//eeprom test status
#define		PLL											0x114	//Signal from pll
#define		halfVbbComp									0x11C	//Half Vbb comparator output (not used by logic)
#define		SDI											0x32	//Serial data input
#define		NFAULT										0x33	//nFault/default output on nFAULT pin 
#define		EE_LLAT										0x34	//eeprom test signal
#define		EE_HLAT										0x35	//eeprom test signal
#define		HYSEN										0x36	//Bemf comparator hys enable
#define		EEPROMPROCTEN								0x37	
#define		MUX_CPOK									0x38	
#define		MUX_FAULT_LS_A								0x158	//Low side fault from analog
#define		MUX_FAULT_LS_B								0x160	//Low side fault from analog
#define		MUX_FAULT_LS_C								0x168	//Low side fault from analog
#define		MUX_FAULT_HS_A								0x170	//High side fault from analog
#define		MUX_FAULT_HS_B								0x178	//High side fault from analog
#define		MUX_FAULT_HS_C								0x180	//High side fault from analog
#define		MUX_VBB_COMP2								0x45	//VBB-Phase Comparator, after second sync Reg
#define		vbbCompSampPulse							0x46	//Vbb comparator sampling pulse
#define		fwdRev										0x47	//Motor Direction control from trim
#define		adctSlopeHalfOut							0x48	
#define		adcTimeDown									0x49	
#define		adcTimeUp									0x50	
#define		driveEnableInt								0x51	//Pre driveEnable, without the debouncer delay
#define		trimRegOverRide								0x52	
#define		iniPosDetOutEn								0x53	//High: IPD is active
#define		VBBComparatorLatch							0x54	//latched VBB comparator output (not used by logic) 
#define		ipdSampPulseHighSide						0x55	//Ipd sample pulse during initial zero torque
#define		ipdSampPulseLowSide							0x56	//Ipd sample pulse during initial zero torque

		
// includes tselA bits, test  mux D enable (40) and tselD bits (9); como above pero renombre para comp out
#define		BEMF_CMP_OUTB_RISE							0x49				
#define		BEMF_CMP_OUTA_FALL							0xC9
#define		BEMF_CMP_OUTC_RISE							0x149
#define		BEMF_CMP_OUTB_FALL							0x1C9
#define		BEMF_CMP_OUTA_RISE							0x249
#define		BEMF_CMP_OUTC_FALL							0x2C9

// includes tselA bits, test  mux D enable (40) and tselD bits (37); como above pero renombre para comp out
#define		ZERO_CMP_OUTB_RISE_GND						0x65				
#define		ZERO_CMP_OUTA_FALL_GND						0xE5	// in use
#define		ZERO_CMP_OUTC_RISE_GND						0x165
#define		ZERO_CMP_OUTB_FALL_GND						0x1E5
#define		ZERO_CMP_OUTA_RISE_GND						0x265
#define		ZERO_CMP_OUTC_FALL_GND						0x2E5

// includes tselA bits, test  mux D enable (40) and tselD bits (34); como above pero renombre para comp out0
#define		ZERO_CMP_OUTB_RISE_VBB						0x62		// try this		
#define		ZERO_CMP_OUTA_FALL_VBB						0xE2
#define		ZERO_CMP_OUTC_RISE_VBB						0x162
#define		ZERO_CMP_OUTB_FALL_VBB						0x1E2
#define		ZERO_CMP_OUTA_RISE_VBB						0x262		// in use
#define		ZERO_CMP_OUTC_FALL_VBB						0x2E2

//SCAN_CNTRL		0xBE
#define		SCAN_MODE									0x1		//		
#define		SCAN_ATSPEED								0x2		//dynamic
#define		IDDQ_SHOVE									0x4		//dynamic
#define		TM_IDDQ										0x8
#define		IDDQ_RES_3M									0x000
#define		IDDQ_RES_2P99M								0x10
#define		IDDQ_RES_900K								0x20
#define		IDDQ_RES_250K								0x30	
#define		IDDQ_RES_80K								0x40	
#define		IDDQ_RES_25K								0x50
#define		IDDQ_RES_8K									0x60
#define		IDDQ_RES_2K									0x70
#define		SLEEP_CLK									0x200
#define		SCAN_CLK_BOOST1								0x4
#define		SCAN_CLK_BOOST2								0x8
#define		SCAN_CLK_BOOST3								0xC
#define		SCAN_CLK_BOOST4								0x10
#define		SCAN_CLK_BOOST5								0x14
#define		SCAN_CLK_BOOST6								0x18
#define		SCAN_CLK_BOOST7								0x1C

// Address 0xBF     trim unlock
#define		UNLOCK_TRIM_WRITE							0x1	//0xA9B8	//5931: 0x0031

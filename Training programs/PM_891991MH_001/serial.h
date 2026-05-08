#define	TEST_WRITE		TRUE
#define	CUSTOMER_WRITE	FALSE
#define	INITIAL_WRITE	TRUE	//for forced 5V writes

struct serial_data_struct 
{
	unsigned long int	Register_data[22];
	unsigned long int	Register_data_compare[22];

//Register 15

	unsigned long int	OSC_trim;	//this is the binary version; tr_osc[6:0]
	int					OSC_code;
	unsigned long int	OSC_DSCAN;	//this is the binary version

	unsigned long int	VBG_trim;	//this is the binary version; tr_bg[9:7]
	int					VBG_code;
	unsigned long int	VBG_DSCAN;	//this is the binary version

	unsigned long int	bias_trim;	//tr_bias[15:10]
	int					bias_code;
	
	unsigned long int	violvl_trim;	//tr_violvl[16]
	int					violvl_code;

	unsigned long int	fst_sync_trim;	//tr_fst_sync[17]
	int					fst_sync_code;

	unsigned long int	TSD_trim;	//this is the binary version; tr_tsd[19:18]
	int					TSD_code;

	unsigned long int	ee_cp_freq_trim;	//tr_ee_cp_freq[21:20]
	int					ee_cp_freq_code;

	unsigned long int	rov_sel_trim;		//tr_rov_sel[22]
	int					rov_sel_code;

	unsigned long int	tocp_clk_divider_trim;	//tr_tocp_clk_divider
	int					tock_clk_divider_code;

	//unsigned long int	violvl_trim;	//this is the binary version
	//int					VLDO_code;

	//unsigned long int	rov_sel_trim;	//this is the binary version
	//int					ROV_sel_code;

//Register 16

	unsigned long int	CS1TCT_trim;	//this is the binary version; tr_cs1tct[5:0]
	int					CS1TCT_code;

	unsigned long int	CS2TCT_trim;	//this is the binary version; tr_cs2tct[11:6]
	int					CS2TCT_code;

	unsigned long int	CS3TCT_trim;	//this is the binary version; tr_cs3tct[17:12]
	int					CS3TCT_code;

//Register 17

	unsigned long int	vdstha_trim;	//tr_vdstha[3:0]
	int					vdstha_code;

	unsigned long int	vdstla_trim;	//tr_vdstla[7:4]
	int					vdstla_code;

	unsigned long int	vdsthb_trim;	//tr_vdsthb[11:8]
	int					vdsthb_code;

	unsigned long int	vdstlb_trim;	//tr_vdstlb[15:12]
	int					vdstlb_code;

	unsigned long int	vdsthc_trim;	//tr_vdsthc[19:16]
	int					vdsthc_code;	

	unsigned long int	vdstlc_trim;	//tr_vdstlc[23:20]
	int					vdstlc_code;	

//Register 18

	unsigned long int	pulse_trim;		//tr_pulse[0]
	int					pulse_code;	

/////////////

	unsigned long int	CAS_num;

	unsigned long int	register_readback;

	//unsigned long int	serial_number;	//this will eventually be replaced by XY

	unsigned long int	probe_lot_number;
	unsigned long int	probe_wafer_number;
	unsigned long int	probe_w_check;
	unsigned long int	probe_x_loc;
	unsigned long int	probe_y_loc;
	char				probe_lot_full[25];

	unsigned long int	itest;
	unsigned long int	eepost_status;
	unsigned long int	ptest;
	unsigned long int	ee_revision;
	unsigned long int	etest;
	
	unsigned long int	test_datestamp;
	unsigned long int	test_hour;
	unsigned long int	test_minute;
	unsigned long int	test_second;
	unsigned long int	spare;

};

//Register Defines
#define		TM_R0		0x0		//tmuxsel[6:0], tmux_on_sdo, sdo_en_force
#define		TM_R1		0x1		//tm_tocp_filter[5:0], tm_tocp_disable, disable_WDCLK
#define		TM_R2		0x2		//lock_force, treg_rd_sel, TEST_OL[1:0], tm_bb_mir2l, tm_bb_mir2h, tm_bb_mir1l, tm_bb_mir1h, tm_bb_mirh
#define		TM_R3		0x3		//tm_bb_dt_sel, tm_bb_vreg_filt[3:0], tm_bb_com_force[2:0]
#define		TM_R4		0x4		//EE\TRIM Data 0-7
#define		TM_R5		0x05	//EE\TRIM Data 8-15
#define		TM_R6		0x06	//EE\TRIM Data 16-23
#define		TM_R7		0x07	//EE\TRIM Data 24-31
#define		TM_R8		0x08	//EE Address[0 - 4]
#define		TM_R9		0x09	//ee_en, ee_er, ee_pr, ee_rd
#define		TM_R10		0x0A	//ee_hvp_width[0 - 1], wrap_bypass, disable_ecc, ee_en_inv, trim_bypass[0 - 3]
#define		TM_R11		0x0B	//ee_cp_clk_en, ee_cp_en, hvp_code[0 - 5]
#define		TM_R12		0x0C	//ee_blockmode[0 - 1], vread[0 - 2]
#define		TM_R13		0x0D	//EE Program Controls
#define		TM_R14		0x0E	//EE Busy\Status (Readonly)
#define		TM_R15		0x0F	//EE\TRIM Readback 0-7
#define		TM_R16		0x10	//EE\TRIM Readback 8-15
#define		TM_R17		0x11	//EE\TRIM Readback 16-23
#define		TM_R18		0x12	//EE\TRIM Readback 24-31
#define		TM_R19		0x13	//unused
#define		TM_R20		0x14	//unused
#define		TM_R21		0x15	//Sense Amp Cal
#define		TM_R22		0x16	//Slew Rate Control + Sense Amp Cal
#define		TM_R23		0x17	//unused
#define		TM_R24		0x18	//unused
#define		TM_R25		0x19	//unused
#define		TM_R26		0x1A	//unused
#define		TM_R27		0x1B	//Test Register - misc
#define		TM_R28		0x1C	//Test Register - Gate Stress, IDDq, others
#define		TM_R29		0x1D	//Test Register - misc
#define		TM_R30		0x1E	//Test Register - misc
#define		TM_R31		0x1F	//Test Register - Scan, Delay, IDDq

#define		CONFIG_0			0x0
#define		CONFIG_1			0x1
#define		CONFIG_2			0x2
#define		CONFIG_3			0x3
#define		CONFIG_4			0x4
#define		CONFIG_5			0x5
#define		CONFIG_6			0x6
#define		CONFIG_7			0x7
#define		CONFIG_8			0x8
#define		CONFIG_9			0x9
#define		CONFIG_10			0xA
#define		CONFIG_11			0xB
#define		CONFIG_12			0xC
#define		CONFIG_13			0xD
#define		CONFIG_14			0xE
#define		CONFIG_15			0xF
#define		SOF_0				0x10
#define		SOF_1				0x11

#define		VERIFY_COMMAND_0	0x14
#define		VERIFY_COMMAND_1	0x15
#define		VERIFY_COMMAND_2	0x16

#define		VERIFY_RESULT_0		0x17
#define		VERIFY_RESULT_1		0x18

#define		MASK_0				0x19
#define		MASK_1				0x1A
#define		MASK_2				0x1B

#define		DIAG_0				0x1C
#define		DIAG_1				0x1D
#define		DIAG_2				0x1E

#define		CONTROL				0x1F

#define		STATUS				0xFF	//this address doesn't actually exist, it tells the function to set the write bit high, which reads the serial register

//Bit defines (added added as needed)

//TM_R0
#define	SDO_EN				0x200
#define	MUX_ON_SDO			0x100
#define	MUX_LOGIC_ZERO		0x00	//Logic zero
#define	MUX_LOGIC_ONE		0x02	//Logic one
#define	MUX_PLL				0x04	//The 20 MHz nominal system clock
#define	MUX_OSC_REF			0x06	//The 2.5 MHz nominal reference oscillator
#define	MUX_VCO				0x08	//The CLKPLL signal divided by 16 for feedback path in the PLL
#define	MUX_SLEEP			0x0A	//SLEEP signal to the analog circuits
#define	MUX_THWEN			0x0C	//Test Hardware Write Enable
#define	MUX_TSD_MONITOR		0x0E	//Overtemperature from thermal monitor
#define	MUX_TWARN_MONITOR	0x10	//Thermal warning from thermal monitor
#define	MUX_VBB_OV			0x12	//VBB Supply Overvoltage
#define	MUX_VBB_UV			0x14	//VBB Supply Undervoltage
#define	MUX_VREG_OV			0x16	//VREG Overvoltage
#define	MUX_VREG_UV			0x18	//VREG Undervoltage 
#define	MUX_V3_UV			0x1A	//V3 Regulator output Undervoltage
#define	MUX_V3_OV			0x1C	//V3 Regulator output Overvoltage
#define	MUX_OC_CSA			0x1E	//Overcurrent output of Current Sense Amplifier 1
#define	MUX_OC_CSB			0x20	//Overcurrent output of Current Sense Amplifier 2
#define	MUX_OC_CSC			0x22	//Overcurrent output of Current Sense Amplifier 3
#define	MUX_BOOTSTRAP_OV_A	0x24	//Voltage Bootstrap Overvoltage A
#define	MUX_BOOTSTRAP_OV_B	0x26	//Voltage Bootstrap Overvoltage B
#define	MUX_BOOTSTRAP_OV_C	0x28	//Voltage Bootstrap Overvoltage C
#define	MUX_BOOTSTRAP_UV_A	0x2A	//Voltage Bootstrap Undervoltage A
#define	MUX_BOOTSTRAP_UV_B	0x2C	//Voltage Bootstrap Undervoltage B
#define	MUX_BOOTSTRAP_UV_C	0x2E	//Voltage Bootstrap Undervoltage C
#define	MUX_VGS_UV_AHI		0x30	//Phase A high-side VGS undervoltage
#define	MUX_VGS_UV_BHI		0x32	//Phase B high-side VGS undervoltage
#define	MUX_VGS_UV_CHI		0x34	//Phase C high-side VGS undervoltage
#define	MUX_VGS_UV_ALO		0x36	//Phase A low-side VGS undervoltage
#define	MUX_VGS_UV_BLO		0x38	//Phase B low-side VGS undervoltage
#define	MUX_VGS_UV_CLO		0x3A	//Phase C low-side VGS undervoltage
#define	MUX_VDS_UV_AHI		0x3C	//Phase A high-side VDS overvoltage
#define	MUX_VDS_UV_BHI		0x3E	//Phase B high-side VDS overvoltage
#define	MUX_VDS_UV_CHI		0x40	//Phase C high-side VDS overvoltage
#define	MUX_VDS_UV_ALO		0x42	//Phase A low-side VDS overvoltage
#define	MUX_VDS_UV_BLO		0x44	//Phase B low-side VDS overvoltage
#define	MUX_VDS_UV_CLO		0x46	//Phase C low-side VDS overvoltage
#define	MUX_LSSA_DISC		0x48	//LSS A disconnected
#define	MUX_LSSB_DISC		0x4A	//LSS B disconnected
#define	MUX_LSSC_DISC		0x4C	//LSS C disconnected
#define	MUX_VBRG_DISC		0x4E	//VBRG open circuit
#define	MUX_PHA_DISC		0x50	//Phase A Disconnet
#define	MUX_PHB_DISC		0x52	//Phase B Disconnet
#define	MUX_PHC_DISC		0x54	//Phase C Disconnet
#define	MUX_CSA_DISC		0x56	//replacethistext
#define	MUX_CSB_DISC		0x58	//replacethistext
#define	MUX_CSC_DISC		0x5A	//replacethistext
#define	MUX_PHA_STATE		0x5C	//replacethistext
#define	MUX_PHB_STATE		0x5E	//replacethistext
#define	MUX_PHC_STATE		0x60	//replacethistext
#define	MUX_10				0x62	//replacethistext
#define	MUX_11				0x64	//replacethistext
#define	MUX_HA_OV			0x66	//replacethistext
#define	MUX_HB_OV			0x68	//replacethistext
#define	MUX_HC_OV			0x6A	//replacethistext
#define	MUX_LA_OV			0x6C	//replacethistext
#define	MUX_LB_OV			0x6E	//replacethistext
#define	MUX_LC_OV			0x70	//replacethistext
#define	MUX_RESETN_OV		0x72	//replacethistext
#define	MUX_EN_OV			0x74	//replacethistext
#define	MUX_DIAG_OV			0x76	//replacethistext
#define	MUX_OLA_ONSTATE		0x78	//replacethistext
#define	MUX_OLB_ONSTATE		0x7A	//replacethistext
#define	MUX_OLC_ONSTATE		0x7C	//replacethistext
#define	MUX_OLA_OFFSTATE	0x7E	//replacethistext
#define	MUX_OLC_OFFSTATE	0x80	//replacethistext
#define	MUX_HA				0x82	//replacethistext
#define	MUX_HB				0x84	//replacethistext
#define	MUX_HC				0x86	//replacethistext
#define	MUX_LA				0x88	//replacethistext
#define	MUX_LB				0x8A	//replacethistext
#define	MUX_LC				0x8C	//replacethistext
#define	MUX_STRn			0x8E	//replacethistext
#define	MUX_SCK				0x90	//replacethistext
#define	MUX_SDI				0x92	//replacethistext
#define	MUX_RESETN			0x94	//replacethistext
#define	MUX_EN				0x96	//replacethistext
#define	MUX_37				0x98	//replacethistext
#define	MUX_38				0x9A	//replacethistext
#define	MUX_39				0x9C	//replacethistext
#define	MUX_40				0x9E	//replacethistext
#define	MUX_41				0xA0	//replacethistext
#define	MUX_42				0xA2	//replacethistext
#define	MUX_43				0xA4	//replacethistext
#define	MUX_44				0xA6	//replacethistext
#define	MUX_45				0xA8	//replacethistext
#define	MUX_46				0xAA	//replacethistext
#define	MUX_47				0xAC	//replacethistext
#define	MUX_48				0xAE	//replacethistext
#define	MUX_49				0xB0	//replacethistext
#define	MUX_50				0xB2	//replacethistext
#define	MUX_51				0xB4	//replacethistext
#define	MUX_52				0xB6	//replacethistext
#define	MUX_53				0xB8	//replacethistext
#define	MUX_54				0xBA	//replacethistext
#define	MUX_55				0xBC	//replacethistext
#define	MUX_56				0xBE	//replacethistext
#define	MUX_57				0xC0	//replacethistext
#define	MUX_58				0xC2	//replacethistext
#define	MUX_59				0xC4	//replacethistext
#define	MUX_60				0xC6	//replacethistext
#define	MUX_CSA_NOCAL		0xC8	//replacethistext
#define	MUX_CSB_NOCAL		0xCA	//replacethistext
#define	MUX_CSC_NOCAL		0xCC	//replacethistext
#define	MUX_64				0xCE	//replacethistext
#define	MUX_65				0xD0	//replacethistext
#define	MUX_66				0xD2	//replacethistext
#define	MUX_67				0xD4	//replacethistext
#define	MUX_68				0xD6	//replacethistext
#define	MUX_69				0xD8	//replacethistext
#define	MUX_70				0xDA	//replacethistext
#define	MUX_SCAN_OBS		0xDC	//replacethistext



//TM_R1
#define		tm_tocp_filter_0	0x002	//Bit 1
#define		tm_tocp_filter_1	0x004	//Bit 2
#define		tm_tocp_filter_2	0x008	//Bit 3
#define		tm_tocp_filter_3	0x010	//Bit 4
#define		tm_tocp_filter_4	0x020	//Bit 5
#define		tm_tocp_filter_5	0x040	//Bit 6
#define		tm_tocp_disable		0x080	//Bit 7
#define		disable_WDCLK		0x100	//Bit 8

//4918
//#define		WD_DISABLE		0x200	//Bit 9
//#define		CP_DISABLE		0x080	//Bit 7	//note: this is TOCP

//TM_R2
#define		lock_force		0x002	//Bit 1
#define		treg_rd_sel		0x004	//Bit 2
#define		TEST_OL_0		0x008	//Bit 3
#define		TEST_OL_1		0x010	//Bit 4
#define		tm_bb_mir2l		0x020	//Bit 5
#define		tm_bb_mir2h		0x040	//Bit 6
#define		tm_bb_mir1l		0x080	//Bit 7
#define		tm_bb_mir1h		0x100	//Bit 8
#define		tm_bb_mirh		0x200	//Bit 9

//4918
//#define		READ_TEST_REGS	0x004	//Bit 2

//TM_R3
#define		tm_bb_dt_sel		0x002	//Bit 1
#define		tm_bb_vreg_filt0	0x004	//Bit 2
#define		tm_bb_vreg_filt1	0x008	//Bit 3
#define		tm_bb_vreg_filt2	0x010	//Bit 4
#define		tm_bb_vreg_filt4	0x020	//Bit 5
#define		tm_bb_com_force0	0x040	//Bit 6
#define		tm_bb_com_force1	0x080	//Bit 7
#define		tm_bb_com_force2	0x100	//Bit 8
#define		VREG_CP_OFF			0x1C0	//Bits 8+6+7

//4918
//#define		BB_SWA_SWC		0x040	//Bit 6
//#define		BB_SWA_SWD		0x080	//Bit 7
//#define		BB_SWB			0x0C0	//Bits 6+7		
//#define		BB_SWE			0x100	//Bit 8
//#define		BB_SWA_SWB_SWC	0x140	//Bits 8+6
//#define		BB_SWA_SWD_SWE	0x180	//Bits 8+7
//#define		VREG_CP_OFF		0x1C0	//Bits 8+6+7

//TM_R4-R7

//R15
#define		OSC_LSB			0x001
#define		OSC_2SB			0x002
#define		OSC_3SB			0x004
#define		OSC_4SB			0x008
#define		OSC_5SB			0x010
#define		OSC_6SB			0x020
#define		OSC_MSB			0x040
#define		BG_LSB			0x080
#define		BG_2SB			0x100
#define		BG_MSB			0x200
#define		BIAS_LSB		0x400
#define		BIAS_2SB		0x800
#define		BIAS_3SB		0x1000
#define		BIAS_4SB		0x2000
#define		BIAS_5SB		0x4000
#define		BIAS_MSB		0x8000
#define		violvl			0x10000
#define		fst_sync		0x20000
#define		tsd_LSB			0x40000
#define		tsd_MSB			0x80000
#define		ee_cp_freq_LSB	0x100000
#define		ee_cp_freq_MSB	0x200000
#define		rov_sel			0x400000
#define		tocp_clk_divider	0x800000

//TM_R10
#define		ee_hvp_width0	0x002	//Bit 1
#define		ee_hvp_width2	0x004	//Bit 2
#define		wrap_bypass		0x008	//Bit 3
#define		disasble_ecc	0x010	//Bit 4
#define		ee_en_inv		0x020	//Bit 5
#define		trim_bypass0	0x040	//Bit 6
#define		trim_bypass1	0x080	//Bit 7
#define		trim_bypass2	0x100	//Bit 8
#define		trim_bypass3	0x200	//Bit 9

//4918
//#define		trim_bypass0 | trim_bypass2		0x020	//Bit 5
//#define		trim_bypass0 | trim_bypass22	0x040	//Bit 6

//TM_R12
#define		vread_0			0x008	//bit 3 vread_low_margin
#define		vread_1			0x010	//bit 4	vread_high_margin
#define		vread_2			0x020	//bit 5 external vread margining

//4918 TM_R12
// #define		EE_VREAD_NOM	0x000
// #define		EE_VREAD_LOW	0x080	//bit 7
// #define		vread_1	0x100	//bit 8
// #define		EE_VREAD_EXT	0x180	//bits 7+8	- this doesn't work on 4911 use HIGH with TMGVS

// #define		EE_IREAD_NOM	0x000	
// #define		EE_IREAD_5UA	0x010	//bit 4
// #define		EE_IREAD_10UA	0x020	//bit 5
// #define		EE_IREAD_20UA	0x030	//bits 4 and 5

//TM_R13
#define		ee_prog			0x002	//bit 1	- writes customer registers to EEPROM
#define		auto_wr			0x004	//bit 2 - writes data to a specific register

//TM_R23
#define		tm_spare_0		0x002	//Bit 1
#define		tm_spare_1		0x004	//Bit 2
#define		tm_spare_2		0x008	//Bit 3
#define		tm_eesup		0x010	//Bit 4

//4918 TM_R22
//#define		CSA_NOCAL		0x080	
//#define		CSB_NOCAL		0x100	
//#define		CSC_NOCAL		0x200	

//TM_R24
#define		tm_FORCEVAL_0	0x002	//Bit 1
#define		tm_FORCEVAL_1	0x004	//Bit 2
#define		tm_FORCEVAL_2	0x008	//Bit 3
#define		tm_FORCEVAL_3	0x010	//Bit 4
#define		tm_FORCEVAL_4	0x020	//Bit 5
#define		tm_FORCEVAL_5	0x040	//Bit 6
#define		tm_ENFORCE_0	0x080	//Bit 7
#define		tm_ENFORCE_1	0x100	//Bit 8
#define		tm_ENFORCE_2	0x200	//Bit 8

//4918
//#define		GS_GSTPL		0x010	//Bit 4
//#define		GS_GSTPU		0x020	//Bit 5
//#define		GS_CSAMP		0x080	//Bit 7

//TM_R25
#define		tm_driverL_highZ		0x002	//Bit 1
#define		tm_driverH_highZ		0x004	//Bit 2
#define		td_IXX1STATE			0x008	//Bit 3
#define		tm_driver_L_gate_stress 0x010	//Bit 4
#define		tm_driver_H_gate_stress 0x020	//Bit 5
#define		tdm_selcmr_0			0x100	//Bit 8
#define		tdm_selcmr_1			0x200	//Bit 9

//TM_26
#define		tm_power_uv_0	0x002	//Bit 1
#define		tm_power_uv_1	0x004	//Bit 2
#define		tm_forceon		0x020	//Bit 5
#define		bb_shove_0		0x040	//Bit 6
#define		bb_shove_1		0x080	//Bit 7
#define		bb_shove_2		0x100	//Bit 8
#define		DIS_BOOT_CHARGE	0x200	//Bit 9

//TM_R27
#define		en_scl_switch	0x002	//Bit 1
#define		en_sbl_switch	0x004	//Bit 2
#define		en_ATB			0x008	//Bit 3
#define		tm_frctsd		0x010	//Bit 4
#define		ANA_TMUX_TSD	0x020	//Bit 5
#define		tm_vcp_fb		0x040	//Bit 6
#define		tm_phasem		0x080	//Bit 7
#define		tm_voos			0x100	//Bit 8

//TM_R28
#define		tm_bandgap		0x002	//Bit 1
#define		tm_ibias		0x004	//Bit 2
#define		tm_istart		0x008	//Bit 3
#define		tm_REF_ok		0x010	//Bit 4
#define		tm_VIOUV		0x020	//Bit 5
#define		tm_vpump		0x040	//Bit 6
#define		tm_vposcp		0x080	//Bit 7
#define		tm_vposd		0x100	//Bit 8
#define		tm_vpos			0x200	//Bit 9

////4918
//#define		FORCE_LOGIC_BIAS	0x200	//Bit 9
//#define		MUX_EEPROM_VPP		0x100	//Bit 8

//TM_R29
#define		tm_pll_shove	0x002	//Bit 1
#define		tm_pll_disable	0x004	//Bit 2
#define		tm_osc_disable	0x008	//Bit 3
#define		tm_pll_vctrl	0x010	//Bit 4
#define		tm_pll_strobe	0x020	//Bit 5
#define		tm_pll_mult_0	0x040	//Bit 6
#define		tm_pll_mult_1	0x080	//Bit 7
#define		tm_pll_mult_2	0x100	//Bit 8
#define		tm_pll_mult_3	0x200	//Bit 9

////4918
//#define		TM_IDDQ_NORMAL	0x000	//Bits 3&4 =0
//#define		TM_IDDQ_OFFSET	0x008	//Bit 3=1, Bit 4=0
//#define		TM_IDDQ_VERIFY	0x010	//Bit 3=0, Bit 4=1
//#define		TM_IDDQ_READ	0x018	//Bits 3&4=1
//
//#define		TM_GVS_MINV		0x000	//Bit 5=0 Bit 6=0
//#define		TM_GVS_NORMAL	0x020	//Bit 5=1 Bit 6=0 (note, this the "normal" state)
//#define		TM_GVS_HIGHV	0x040	//Bit 5=0 Bit 6=1
//
//#define		DISABLE_SLEEP	0x080	//Bit 7	

//TM_R30
#define		tm_uvlo			0x002	//Bit 1
#define		tm_GVS3_0		0x004	//Bit 2
#define		tm_GVS3_1		0x008	//Bit 3
#define		tm_GVS3_2		0x010	//Bit 4
#define		tm_GVS3_3		0x020	//Bit 5
#define		tm_GVSIO_0		0x040	//Bit 6
#define		tm_GVSIO_1		0x080	//Bit 7
#define		tm_GVSIO_2		0x100	//Bit 8
#define		tm_SHVIO		0x200	//Bit 9

//TM_R31
#define		scan_mode		0x002	//Bit 1
#define		scan_dly_mode	0x004	//Bit 2
#define		scan_los_en		0x008	//Bit 3
#define		scan_iddq_mode	0x010	//Bit 4
#define		tm_iddq_res_0	0x020	//Bit 5
#define		tm_iddq_res_1	0x040	//Bit 6
#define		tm_iddq_res_2	0x080	//Bit 7

////4918
//#define		SAL_TMUX_OE		0x000	//Bit 1	Note: 0 enables the TMUX
//#define		SBL_TMUX_OE		0x000	//Bit 2	Note: 0 enables the TMUX
//#define		SCL_TMUX_OE		0x000	//Bit 3	Note: 0 enables the TMUX
//
//#define		CMRO_CSA		0x010	//Bit 4=1, Bit 5=0
//#define		CMRO_CSB		0x020	//Bit 4=0, Bit 5=1
//#define		CMRO_CSC		0x030	//Bit 4=1, Bit 5=1
//
//#define		ANA_VPOS_IO		0x040	//Bit 6
//#define		ANA_VPOS_D		0x080	//Bit 7
//									//Bit 8 is a duplicate of Bit 9
//#define		ANA_VPOS_A		0x200	//Bit 9




////TM_R31
//#define		TM_DELAY		0x002	//Bit 1
//#define		TM_SCAN			0x004	//Bit 2
//#define		TM_IDDQ_HOT		0x008	//Bit 3
//#define		TM_IDDQ_ROOM	0x010	//Bit 4
//#define		TM_IDDQ_COLD	0x018	//Bits 3+4
//#define		TM_FREEZE		0x020	//Bit 5

//CONFIG_0
#define		OCQ_CONFIG0		0x100
#define		BOOT_MANAGE_OFF	0x200	
#define		DT0				0x000
#define		DT1				0x002
#define		DT5				0x040

//CONFIG_1
#define		TOC4_CONFIG1	0x020
#define		TOC3_CONFIG1	0x010
#define		TOC2_CONFIG1	0x008
#define		TOC1_CONFIG1	0x004
#define		TOC0_CONFIG1	0x002
//CONFIG_5
#define		OLI_0			0x000	//Bit 8
#define		OLI_1			0x100	//Bit 8

#define		AOL_INACTIVE	0x200	//Bit 9
#define		DOO_INACTIVE	0x080	//Bit 7

//CONFIG_5 - Bridge Monitor
#define		AOL_CONFIG5		0x200		// on-state open load detect
#define		OLI_CONFIG5		0x100		// open load test current	
#define		DOO_CONFIG5		0x080		// disable off-state open load detect
#define		VPU_CONFIG5		0x040		// VBRG undervoltage threshold
#define		OLT3_CONFIG5	0x010		// open load threshold
#define		OLT2_CONFIG5	0x008		// open load threshold
#define		OLT1_CONFIG5	0x004		// open load threshold
#define		OLT0_CONFIG5	0x002		// open load threshold

//CONFIG_6
#define		EWD_CONFIG6		0x200
#define		VRG_8V			0x000
#define		VRG_11V			0x100	//Bit 8
//#define		VIO_3p3V		0x000
//#define		VIO_5p0V		0x080	//Bit 7

#define		VPT_PHASE_DEFAULT	0x40

//CONFIG_15 - Sense Amp Gain
#define		S3G2_CONFIG15	0x200		// Sense amp 3 offset
#define		S3G1_CONFIG15	0x100		// Sense amp 3 offset	
#define		S3G0_CONFIG15	0x080		// Sense amp 3 offset
#define		S2G2_CONFIG15	0x040		// Sense amp 2 offset
#define		S2G1_CONFIG15	0x020		// Sense amp 2 offset
#define		S2G0_CONFIG15	0x010		// Sense amp 2 offset
#define		S1G2_CONFIG15	0x008		// Sense amp 1 offset
#define		S1G1_CONFIG15	0x004		// Sense amp 1 offset
#define		S1G0_CONFIG15	0x002		// Sense amp 1 offset


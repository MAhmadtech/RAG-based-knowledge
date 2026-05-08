#include	"includes.h"

void Load_seq()
{
	//Smooth Powerdown
	mcusequence( MCU_CH0, Ramp_Powerdown_SEQ,			"%d ON", (sizeof(Ramp_Powerdown_AWG_Data)			/sizeof(double)) );
	mcusequence( MCU_CH0, Ramp_Powerdown_10V_SEQ,		"%d ON", (sizeof(Ramp_Powerdown_10V_AWG_Data)		/sizeof(double)) );
	mcusequence( MCU_CH0, Ramp_Powerdown_100V_SEQ,		"%d ON", (sizeof(Ramp_Powerdown_100V_AWG_Data)		/sizeof(double)) );

	//Raise Voltage Ramp
	mcusequence( MCU_CH0, Ramp_Voltage_12V_to_38V_SEQ,	"%d ON", (sizeof(Ramp_Voltage_12V_to_38V_AWG_Data)	/sizeof(double)) );

	//TRIM SIMS
	mcusequence( MCU_CH0, TSD_Ramp_SEQ,					"%d ON", (sizeof(TSD_Ramp_AWG_Data)					/sizeof(double)) );

	//Supply Currents
	mcusequence( MCU_CH0, Sleep_Enter_SEQ,				"%d ON", (sizeof(Sleep_Enter_AWG_Data)				/sizeof(double)) );
	mcusequence( MCU_CH0, Sleep_Exit_SEQ,				"%d ON", (sizeof(Sleep_Exit_AWG_Data)				/sizeof(double)) );
	mcusequence( MCU_CH0, VPOS_RAMP_UP_SEQ,				"%d ON", (sizeof(VPOS_RAMP_UP_AWG_Data)				/sizeof(double)) );
	mcusequence( MCU_CH0, VPOS_RAMP_DOWN_SEQ,			"%d ON", (sizeof(VPOS_RAMP_DOWN_AWG_Data)			/sizeof(double)) );
	mcusequence( MCU_CH0, Powerup_SEQ,					"%d ON", (sizeof(Powerup_AWG_Data)					/sizeof(double)) );
	mcusequence( MCU_CH0, OverVoltage_19_SEQ,			"%d ON", (sizeof(OverVoltage_19_AWG_Data)			/sizeof(double)) );
	mcusequence( MCU_CH0, OverVoltage_28_SEQ,			"%d ON", (sizeof(OverVoltage_28_AWG_Data)			/sizeof(double)) );
	mcusequence( MCU_CH0, OverVoltage_32_SEQ,			"%d ON", (sizeof(OverVoltage_32_AWG_Data)			/sizeof(double)) );
	mcusequence( MCU_CH0, OverVoltage_36_SEQ,			"%d ON", (sizeof(OverVoltage_36_AWG_Data)			/sizeof(double)) );
	mcusequence( MCU_CH0, VREF_Ramp_SEQ,				"%d ON", (sizeof(VREF_Ramp_AWG_Data)				/sizeof(double)) );
	mcusequence( MCU_CH0, UnderVoltage_4p1V_FALL_SEQ,	"%d ON", (sizeof(UnderVoltage_4p1V_FALL_AWG_Data)	/sizeof(double)) );
	mcusequence( MCU_CH0, UnderVoltage_4p1V_RISE_SEQ,	"%d ON", (sizeof(UnderVoltage_4p1V_RISE_AWG_Data)	/sizeof(double)) );
	mcusequence( MCU_CH0, UnderVoltage_7p2V_FALL_SEQ,	"%d ON", (sizeof(UnderVoltage_7p2V_FALL_AWG_Data)	/sizeof(double)) );
	mcusequence( MCU_CH0, UnderVoltage_7p2V_RISE_SEQ,	"%d ON", (sizeof(UnderVoltage_7p2V_RISE_AWG_Data)	/sizeof(double)) );
	mcusequence( MCU_CH0, VREG_UnderVoltage_4p5V_SEQ,	"%d ON", (sizeof(VREG_UnderVoltage_4p5V_AWG_Data)	/sizeof(double)) );
	mcusequence( MCU_CH0, VREG_UnderVoltage_SEQ,		"%d ON", (sizeof(VREG_UnderVoltage_AWG_Data)		/sizeof(double)) );
	mcusequence( MCU_CH0, VREG_UnderVoltage_Rise_SEQ,	"%d ON", (sizeof(VREG_UnderVoltage_Rise_AWG_Data)	/sizeof(double)) );
	mcusequence( MCU_CH0, VREF_UnderVoltage_SEQ,		"%d ON", (sizeof(VREF_UnderVoltage_AWG_Data)		/sizeof(double)) );	
	mcusequence( MCU_CH0, VREF_UnderVoltage_RISE_SEQ,	"%d ON", (sizeof(VREF_UnderVoltage_RISE_AWG_Data)	/sizeof(double)) );	
	mcusequence( MCU_CH0, Bootstrap_UnderVoltage_SEQ,	"%d ON", (sizeof(Bootstrap_UnderVoltage_AWG_Data)	/sizeof(double)) );	
	mcusequence( MCU_CH0, V3p3_UV_VBB_RAMP_SEQ,			"%d ON", (sizeof(V3p3_UV_VBB_RAMP_AWG_Data)			/sizeof(double)) );
	mcusequence( MCU_CH0, V3p3_UV_VBB_RAMP_NEW_SEQ,		"%d ON", (sizeof(V3p3_UV_VBB_RAMP_NEW_AWG_Data)		/sizeof(double)) );	

	//VREG Debug
	mcusequence( MCU_CH0, VREG_Current_Load_SEQ,		"%d ON", (sizeof(VREG_Current_Load_AWG_Data)		/sizeof(double)) );
	mcusequence( MCU_CH0, VREG_Voltage_SEQ,				"%d ON", (sizeof(VREG_Voltage_AWG_Data)				/sizeof(double)) );

	//BEMF
	mcusequence( MCU_CH0, BEMF_5V_SEQ,					"%d ON", (sizeof(BEMF_5V_AWG_Data)					/sizeof(double)) );
	mcusequence( MCU_CH0, BEMF_6p5V_SEQ,				"%d ON", (sizeof(BEMF_6p5V_AWG_Data)				/sizeof(double)) );
	mcusequence( MCU_CH0, BEMF_20V_SEQ,					"%d ON", (sizeof(BEMF_20V_AWG_Data)					/sizeof(double)) );

	mcusequence( MCU_CH0, BEMF_5V_PROP_DELAY_SEQ,		"%d ON", (sizeof(BEMF_5V_PROP_DELAY_AWG_Data)		/sizeof(double)) );
	mcusequence( MCU_CH0, BEMF_6p5V_PROP_DELAY_SEQ,		"%d ON", (sizeof(BEMF_6p5V_PROP_DELAY_AWG_Data)		/sizeof(double)) );
	mcusequence( MCU_CH0, BEMF_20V_PROP_DELAY_SEQ,		"%d ON", (sizeof(BEMF_20V_PROP_DELAY_AWG_Data)		/sizeof(double)) );

	mcusequence( MCU_CH0, BEMF_5V_PROP_DELAY_SPU_RISE_SEQ,		"%d ON", (sizeof(BEMF_5V_PROP_DELAY_SPU_RISE_AWG_Data)		/sizeof(double)) );
	mcusequence( MCU_CH0, BEMF_6p5V_PROP_DELAY_SPU_RISE_SEQ,	"%d ON", (sizeof(BEMF_6p5V_PROP_DELAY_SPU_RISE_AWG_Data)	/sizeof(double)) );
	mcusequence( MCU_CH0, BEMF_20V_PROP_DELAY_SPU_RISE_SEQ,		"%d ON", (sizeof(BEMF_20V_PROP_DELAY_SPU_RISE_AWG_Data)		/sizeof(double)) );
	mcusequence( MCU_CH0, BEMF_5V_PROP_DELAY_SPU_FALL_SEQ,		"%d ON", (sizeof(BEMF_5V_PROP_DELAY_SPU_FALL_AWG_Data)		/sizeof(double)) );
	mcusequence( MCU_CH0, BEMF_6p5V_PROP_DELAY_SPU_FALL_SEQ,	"%d ON", (sizeof(BEMF_6p5V_PROP_DELAY_SPU_FALL_AWG_Data)	/sizeof(double)) );
	mcusequence( MCU_CH0, BEMF_20V_PROP_DELAY_SPU_FALL_SEQ,		"%d ON", (sizeof(BEMF_20V_PROP_DELAY_SPU_FALL_AWG_Data)		/sizeof(double)) );

	//RDSON
	mcusequence( MCU_CH0, MPU_0p25_Ramp_SEQ,			"%d ON", (sizeof(MPU_0p25_Ramp_AWG_Data)			/sizeof(double)) );	
	mcusequence( MCU_CH0, MPU_n0p25_Ramp_SEQ,			"%d ON", (sizeof(MPU_n0p25_Ramp_AWG_Data)			/sizeof(double)) );	
	mcusequence( MCU_CH0, MPU_1p5_Ramp_SEQ,				"%d ON", (sizeof(MPU_1p5_Ramp_AWG_Data)				/sizeof(double)) );
	mcusequence( MCU_CH0, MPU_n1p5_Ramp_SEQ,			"%d ON", (sizeof(MPU_n1p5_Ramp_AWG_Data)			/sizeof(double)) );	

	mcusequence( MCU_CH0, RDSON_1p5_Ramp_SEQ,			"%d ON", (sizeof(RDSON_1p5_Ramp_AWG_Data)			/sizeof(double)) );
	mcusequence( MCU_CH0, RDSON_n1p5_Ramp_SEQ,			"%d ON", (sizeof(RDSON_n1p5_Ramp_AWG_Data)			/sizeof(double)) );	

	//VDS
	mcusequence( MCU_CH0, VDS_Thresh_3A_Ramp_SEQ,		"%d ON", (sizeof(VDS_Thresh_3A_Ramp_AWG_Data)		/sizeof(double)) );
	mcusequence( MCU_CH0, VDS_Thresh_4A_Cold_Ramp_SEQ,	"%d ON", (sizeof(VDS_Thresh_4A_Cold_Ramp_AWG_Data)	/sizeof(double)) );

	//Blanking
	mcusequence( MCU_CH0, VDS_Blank_3A_Step_SEQ,		"%d ON", (sizeof(VDS_Blank_3A_Step_AWG_Data)		/sizeof(double)) );

	//Logic Input
	mcusequence( MCU_CH0, FG_CURRENT_LIM_SEQ,			"%d ON", (sizeof(FG_CURRENT_LIM_AWG_Data)/sizeof(double)) );
	mcusequence( MCU_CH0, nFLT_CURRENT_LIM_SEQ,			"%d ON", (sizeof(nFLT_CURRENT_LIM_AWG_Data)/sizeof(double)) );	
	mcusequence( MCU_CH0, PWM_LOGIC_THRESH_SEQ,			"%d ON", (sizeof(PWM_LOGIC_THRESH_AWG_Data)/sizeof(double)) );
	mcusequence( MCU_CH0, FG_LOGIC_THRESH_SEQ,			"%d ON", (sizeof(FG_LOGIC_THRESH_AWG_Data)/sizeof(double)) );
	mcusequence( MCU_CH0, MOSI_LOGIC_THRESH_SEQ,		"%d ON", (sizeof(MOSI_LOGIC_THRESH_AWG_Data)/sizeof(double)) );
	mcusequence( MCU_CH0, CS_LOGIC_THRESH_SEQ,			"%d ON", (sizeof(CS_LOGIC_THRESH_AWG_Data)/sizeof(double)) );

	//Speed Input Control
	mcusequence( MCU_CH0, Analog_Speed_Ramp_SEQ,		"%d ON", (sizeof(Analog_Speed_Ramp_AWG_Data)/sizeof(double)) );

//	mcusequence( MCU_CH0, VREF_UVLO_SEQ, "%d ON", (sizeof(VREF_UVLO_AWG_Data)/sizeof(double)) );
//	mcusequence( MCU_CH0, VREF_UVLO_SEQ, "%d ON", (sizeof(VREF_UVLO_AWG_Data)/sizeof(double)) );
//	mcusequence( MCU_CH0, TSD_OT_SEQ, "%d ON", (sizeof(TSD_OT_AWG_Data)/sizeof(double)) );
//	mcusequence( MCU_CH0, STBY_THOLD_SEQ, "%d ON", (sizeof(STBY_THOLD_AWG_Data)/sizeof(double)) );
//	mcusequence( MCU_CH0, VBB_UVLO_SEQ, "%d ON", (sizeof(VBB_UVLO_00_AWG_Data)/sizeof(double)) );
//	mcusequence( MCU_CH0, VBB_OV_000_SEQ, "%d ON", (sizeof(VBB_OV_000_AWG_Data)/sizeof(double)) );
//	mcusequence( MCU_CH0, VBB_OV_001_SEQ, "%d ON", (sizeof(VBB_OV_001_AWG_Data)/sizeof(double)) );
//	mcusequence( MCU_CH0, VBB_OV_010_SEQ, "%d ON", (sizeof(VBB_OV_010_AWG_Data)/sizeof(double)) );
//	mcusequence( MCU_CH0, VBB_OV_011_SEQ, "%d ON", (sizeof(VBB_OV_011_AWG_Data)/sizeof(double)) );
//	mcusequence( MCU_CH0, VBB_OV_100_SEQ, "%d ON", (sizeof(VBB_OV_100_AWG_Data)/sizeof(double)) );
//	mcusequence( MCU_CH0, VBB_OV_101_SEQ, "%d ON", (sizeof(VBB_OV_101_AWG_Data)/sizeof(double)) );
//	mcusequence( MCU_CH0, VBB_OV_110_SEQ, "%d ON", (sizeof(VBB_OV_110_AWG_Data)/sizeof(double)) );
//	mcusequence( MCU_CH0, VBB_OV_111_SEQ, "%d ON", (sizeof(VBB_OV_111_AWG_Data)/sizeof(double)) );
//	mcusequence( MCU_CH0, VBB_EEPROM_SEQ, "%d ON", (sizeof(VBB_EEPROM_AWG_Data)/sizeof(double)) );
//	mcusequence( MCU_CH0, VREG_THOLD_SEQ, "%d ON", (sizeof(VREG_THOLD_AWG_Data)/sizeof(double)) );
//	mcusequence( MCU_CH0, BEMF_THOLD_SEQ, "%d ON", (sizeof(BEMF_9_THOLD_AWG_Data)/sizeof(double)) );
//	mcusequence( MCU_CH0, BEMF_PropDelay_SEQ, "%d ON", (sizeof(BEMF_PropDelay_AWG_Data)/sizeof(double)) );
//	mcusequence( MCU_CH0, IPD_COMP_OUT_SEQ, "%d ON", (sizeof(IPD_COMP_OUT_Data)/sizeof(double)) );
//	mcusequence( MCU_CH0, VFB_OCP_SEQ, "%d ON", (sizeof(VFB_OCP_AWG_Data)/sizeof(double)) );
//	mcusequence( MCU_CH0, PLB_VBB_SEQ, "%d ON", (sizeof(PLB_VBB_THOLD_AWG_Data)/sizeof(double)) );
////	mcusequence( MCU_CH0, PLB_VBB_STARTUP_OK_SEQ, "%d ON", (sizeof(PLB_VBB_STARTUP_OK_AWG_Data)/sizeof(double)) );
////	mcusequence( MCU_CH0, PLB_VBB_BOOST_OK_SEQ, "%d ON", (sizeof(PLB_VBB_BOOST_OK_AWG_Data)/sizeof(double)) );


	mcusequence( MCU_CH0, PWM_LOGIC_THRESH_SEQ, "%d ON", (sizeof(PWM_LOGIC_THRESH_AWG_Data)/sizeof(double)) );

//	mcusequence( MCU_CH0, PWM_WAKE_THRESH_SEQ, "%d ON", (sizeof(PWM_WAKE_THRESH_AWG_Data)/sizeof(double)) );
//	mcusequence( MCU_CH0, SENN_LOGIC_THRESH_SEQ, "%d ON", (sizeof(SENN_LOGIC_THRESH_AWG_Data)/sizeof(double)) );
//	mcusequence( MCU_CH0, VIN_SCHMITT_THRESH_SEQ, "%d ON", (sizeof(VIN_SCHMITT_THRESH_AWG_Data)/sizeof(double)) );

//	mcusequence( MCU_CH0, VDS_THOLD_SEQ, "%d ON", (sizeof(VDS_THOLD_AWG_Data)/sizeof(double)) );

//	mcusequence( MCU_CH0, VBB_POWER_ON_AWG_SEQ, "%d ON", (sizeof(VBB_POWER_ON_AWG_Data)/sizeof(double)) );
//	mcusequence( MCU_CH0, VIN_POWER_ON_AWG_SEQ, "%d ON", (sizeof(VIN_POWER_ON_AWG_Data)/sizeof(double)) );
}

void Load_AWG()   
{
//Ramp Powerdown
	sp100awgloader( VBB1_SPU_GP, "Ramp_Powerdown_AWG", SP_FV, SP_30V, SP_100MA, Ramp_Powerdown_AWG_Data, (sizeof(Ramp_Powerdown_AWG_Data)/sizeof(double)), &Ramp_Powerdown_AWG_Regions );
	sp100awgloader( VBB1_SPU_GP, "Ramp_Powerdown_10V_AWG", SP_FV, SP_10V, SP_20MA, Ramp_Powerdown_10V_AWG_Data, (sizeof(Ramp_Powerdown_10V_AWG_Data)/sizeof(double)), &Ramp_Powerdown_10V_AWG_Regions );
	sp100awgloader( VBB1_SPU_GP, "Ramp_Powerdown_100V_AWG", SP_FV, SP_100V, SP_100MA, Ramp_Powerdown_100V_AWG_Data, (sizeof(Ramp_Powerdown_100V_AWG_Data)/sizeof(double)), &Ramp_Powerdown_100V_AWG_Regions );

//Raise Voltage Ramp
	sp100awgloader( VBB1_SPU_GP, "Ramp_Voltage_12V_to_38V_AWG", SP_FV, SP_100V, SP_100MA, Ramp_Voltage_12V_to_38V_AWG_Data, (sizeof(Ramp_Voltage_12V_to_38V_AWG_Data)/sizeof(double)), &Ramp_Voltage_12V_to_38V_AWG_Regions );

//TRIM_SIMS
//TSD
	apu12awgloader( NC0_APU6_GP, "TSD_Ramp_AWG", APU12_FV, APU12_3p6V, APU12_100MA, TSD_Ramp_AWG_Data, (sizeof(TSD_Ramp_AWG_Data)/sizeof(double)), &TSD_Ramp_AWG_Regions );	

//Supply Currents
// Analog Sleep Enter/Exit, RAMP PWM from 0V to 3V to 0V.
	apu12awgloader( PWM_APU2_GP, "Sleep_Enter_AWG", APU12_FV, APU12_10V, APU12_100MA, Sleep_Enter_AWG_Data, (sizeof(Sleep_Enter_AWG_Data)/sizeof(double)), &Sleep_Enter_AWG_Regions );
	apu12awgloader( PWM_APU2_GP, "Sleep_Exit_AWG", APU12_FV, APU12_10V, APU12_100MA, Sleep_Exit_AWG_Data, (sizeof(Sleep_Exit_AWG_Data)/sizeof(double)), &Sleep_Exit_AWG_Regions );
// VPOS RAMP UP AWG, Sweep from 5V to 40V, 300 points
	sp100awgloader( VBB1_SPU_GP, "VPOS_RAMP_UP_AWG", SP_FV, SP_100V, SP_100MA, VPOS_RAMP_UP_AWG_Data, (sizeof(VPOS_RAMP_UP_AWG_Data)/sizeof(double)), &VPOS_RAMP_UP_AWG_Regions );
// VPOS RAMP DOWN AWG, Sweep from 40V to 5V, 300 points
	sp100awgloader( VBB1_SPU_GP, "VPOS_RAMP_DOWN_AWG", SP_FV, SP_100V, SP_100MA, VPOS_RAMP_DOWN_AWG_Data, (sizeof(VPOS_RAMP_DOWN_AWG_Data)/sizeof(double)), &VPOS_RAMP_DOWN_AWG_Regions );
// Wakeup AWG, Sweep from 0V to 6V, 300 points
	sp100awgloader( VBB1_SPU_GP, "Powerup_AWG", SP_FV, SP_10V, SP_200MA, Powerup_AWG_Data, (sizeof(Powerup_AWG_Data)/sizeof(double)), &Powerup_AWG_Regions );
// VREF Lower Voltage to avoid Ringing
	apu12awgloader( VREF_APU0_GP, "VREF_Ramp_AWG", APU12_FV, APU12_3p6V, APU12_200MA, VREF_Ramp_AWG_Data, (sizeof(VREF_Ramp_AWG_Data)/sizeof(double)), &VREF_Ramp_AWG_Regions );	
// Overvoltage Thresholds VBB, +/- 10% of [19V, 28V, 32V, 36V]
	sp100awgloader( VBB1_SPU_GP, "OverVoltage_19_AWG", SP_FV, SP_100V, SP_100MA, OverVoltage_19_AWG_Data, (sizeof(OverVoltage_19_AWG_Data)/sizeof(double)), &OverVoltage_19_AWG_Regions );
	sp100awgloader( VBB1_SPU_GP, "OverVoltage_28_AWG", SP_FV, SP_100V, SP_100MA, OverVoltage_28_AWG_Data, (sizeof(OverVoltage_28_AWG_Data)/sizeof(double)), &OverVoltage_28_AWG_Regions );
	sp100awgloader( VBB1_SPU_GP, "OverVoltage_32_AWG", SP_FV, SP_100V, SP_100MA, OverVoltage_32_AWG_Data, (sizeof(OverVoltage_32_AWG_Data)/sizeof(double)), &OverVoltage_32_AWG_Regions );
	sp100awgloader( VBB1_SPU_GP, "OverVoltage_36_AWG", SP_FV, SP_100V, SP_100MA, OverVoltage_36_AWG_Data, (sizeof(OverVoltage_36_AWG_Data)/sizeof(double)), &OverVoltage_36_AWG_Regions );
// Undervoltage Thresholds VBB, +/- 10% of [4.1V, 8.0V]
	sp100awgloader( VBB1_SPU_GP, "UnderVoltage_4p1V_FALL_AWG", SP_FV, SP_30V, SP_100MA, UnderVoltage_4p1V_FALL_AWG_Data, (sizeof(UnderVoltage_4p1V_FALL_AWG_Data)/sizeof(double)), &UnderVoltage_4p1V_FALL_AWG_Regions );
	sp100awgloader( VBB1_SPU_GP, "UnderVoltage_4p1V_RISE_AWG", SP_FV, SP_30V, SP_100MA, UnderVoltage_4p1V_RISE_AWG_Data, (sizeof(UnderVoltage_4p1V_RISE_AWG_Data)/sizeof(double)), &UnderVoltage_4p1V_RISE_AWG_Regions );
	sp100awgloader( VBB1_SPU_GP, "UnderVoltage_7p2V_FALL_AWG", SP_FV, SP_30V, SP_100MA, UnderVoltage_7p2V_FALL_AWG_Data, (sizeof(UnderVoltage_7p2V_FALL_AWG_Data)/sizeof(double)), &UnderVoltage_7p2V_FALL_AWG_Regions );
	sp100awgloader( VBB1_SPU_GP, "UnderVoltage_7p2V_RISE_AWG", SP_FV, SP_30V, SP_100MA, UnderVoltage_7p2V_RISE_AWG_Data, (sizeof(UnderVoltage_7p2V_RISE_AWG_Data)/sizeof(double)), &UnderVoltage_7p2V_RISE_AWG_Regions );
// Undervoltage Thresholds VREG, +/- 10% of [4.1V, 8.0V]
	sp100awgloader( VBB_VREG_SPU_GP, "VREG_UnderVoltage_4p5V_AWG", SP_FV, SP_10V, SP_200MA, VREG_UnderVoltage_4p5V_AWG_Data, (sizeof(VREG_UnderVoltage_4p5V_AWG_Data)/sizeof(double)), &VREG_UnderVoltage_4p5V_AWG_Regions );	
	sp100awgloader( VBB_VREG_SPU_GP, "VREG_UnderVoltage_AWG", SP_FI, SP_30V, SP_1A, VREG_UnderVoltage_AWG_Data, (sizeof(VREG_UnderVoltage_AWG_Data)/sizeof(double)), &VREG_UnderVoltage_AWG_Regions );	
	sp100awgloader( VBB_VREG_SPU_GP, "VREG_UnderVoltage_Rise_AWG", SP_FV, SP_10V, SP_20MA, VREG_UnderVoltage_Rise_AWG_Data, (sizeof(VREG_UnderVoltage_Rise_AWG_Data)/sizeof(double)), &VREG_UnderVoltage_Rise_AWG_Regions );	
// Undervoltage Thresholds VREF
	apu12awgloader( VREF_APU0_GP, "VREF_UnderVoltage_AWG", APU12_FI, APU12_3p6V, APU12_200MA, VREF_UnderVoltage_AWG_Data, (sizeof(VREF_UnderVoltage_AWG_Data)/sizeof(double)), &VREF_UnderVoltage_AWG_Regions );	
	sp100awgloader( VBB1_SPU_GP, "VREF_UnderVoltage_RISE_AWG", SP_FV, SP_30V, SP_100MA, VREF_UnderVoltage_RISE_AWG_Data, (sizeof(VREF_UnderVoltage_RISE_AWG_Data)/sizeof(double)), &VREF_UnderVoltage_RISE_AWG_Regions );	
// Undervoltage Thresholds Bootstrap, [3.6V to 3.0V]
	sp100awgloader( CX_LSS_VBB2_OUTX_SPU_GP, "Bootstrap_UnderVoltage_AWG", SP_FV, SP_10V, SP_20MA, Bootstrap_UnderVoltage_AWG_Data, (sizeof(Bootstrap_UnderVoltage_AWG_Data)/sizeof(double)), &Bootstrap_UnderVoltage_AWG_Regions );	
// Shove AWG Patterns, VREF [1.9, 2.4, 1.9] VREG [5.5, 8.0, 5.5]
	sp100awgloader( VBB_VREG_SPU_GP, "VREG_SHOVE", SP_FV, SP_10V, SP_20MA, VREG_SHOVE_Data, (sizeof(VREG_SHOVE_Data)/sizeof(double)), &VREG_SHOVE_Regions );	
	apu12awgloader( VREF_APU0_GP, "VREF_SHOVE", APU12_FV, APU12_10V, APU12_1MA, VREF_SHOVE_Data, (sizeof(VREF_SHOVE_Data)/sizeof(double)), &VREF_SHOVE_Regions );	
//VREG Current Debug
	apu12awgloader( VREG_APU1_GP, "VREG_Current_Load_AWG", APU12_FI, APU12_10V, APU12_200MA, VREG_Current_Load_AWG_Data, (sizeof(VREG_Current_Load_AWG_Data)/sizeof(double)), &VREG_Current_Load_AWG_Regions );	
	apu12awgloader( VREG_APU1_GP, "VREG_Voltage_AWG", APU12_FV, APU12_10V, APU12_200MA, VREG_Voltage_AWG_Data, (sizeof(VREG_Voltage_AWG_Data)/sizeof(double)), &VREG_Voltage_AWG_Regions );	
//V3p3_UV
	sp100awgloader( VBB1_SPU_GP, "V3p3_UV_VBB_RAMP_AWG", SP_FV, SP_10V, SP_200MA, V3p3_UV_VBB_RAMP_AWG_Data, (sizeof(V3p3_UV_VBB_RAMP_AWG_Data)/sizeof(double)), &V3p3_UV_VBB_RAMP_AWG_Regions );	
	sp100awgloader( VBB1_SPU_GP, "V3p3_UV_VBB_RAMP_NEW_AWG", SP_FV, SP_10V, SP_200MA, V3p3_UV_VBB_RAMP_NEW_AWG_Data, (sizeof(V3p3_UV_VBB_RAMP_NEW_AWG_Data)/sizeof(double)), &V3p3_UV_VBB_RAMP_NEW_AWG_Regions );	

//BEMF
	apu12awgloader( OUTA_APU14_GP, "BEMF_5V_AWG", APU12_FV, APU12_10V, APU12_200MA, BEMF_5V_AWG_Data, (sizeof(BEMF_5V_AWG_Data)/sizeof(double)), &BEMF_5V_AWG_Regions );
	apu12awgloader( OUTB_APU15_GP, "BEMF_5V_AWG", APU12_FV, APU12_10V, APU12_200MA, BEMF_5V_AWG_Data, (sizeof(BEMF_5V_AWG_Data)/sizeof(double)), &BEMF_5V_AWG_Regions );	
	apu12awgloader( OUTC_APU16_GP, "BEMF_5V_AWG", APU12_FV, APU12_10V, APU12_200MA, BEMF_5V_AWG_Data, (sizeof(BEMF_5V_AWG_Data)/sizeof(double)), &BEMF_5V_AWG_Regions );	

	apu12awgloader( OUTA_APU14_GP, "BEMF_6p5V_AWG", APU12_FV, APU12_10V, APU12_200MA, BEMF_6p5V_AWG_Data, (sizeof(BEMF_6p5V_AWG_Data)/sizeof(double)), &BEMF_6p5V_AWG_Regions );
	apu12awgloader( OUTB_APU15_GP, "BEMF_6p5V_AWG", APU12_FV, APU12_10V, APU12_200MA, BEMF_6p5V_AWG_Data, (sizeof(BEMF_6p5V_AWG_Data)/sizeof(double)), &BEMF_6p5V_AWG_Regions );
	apu12awgloader( OUTC_APU16_GP, "BEMF_6p5V_AWG", APU12_FV, APU12_10V, APU12_200MA, BEMF_6p5V_AWG_Data, (sizeof(BEMF_6p5V_AWG_Data)/sizeof(double)), &BEMF_6p5V_AWG_Regions );

	apu12awgloader( OUTA_APU14_GP, "BEMF_20V_AWG", APU12_FV, APU12_30V, APU12_100MA, BEMF_20V_AWG_Data, (sizeof(BEMF_20V_AWG_Data)/sizeof(double)), &BEMF_20V_AWG_Regions );
	apu12awgloader( OUTB_APU15_GP, "BEMF_20V_AWG", APU12_FV, APU12_30V, APU12_100MA, BEMF_20V_AWG_Data, (sizeof(BEMF_20V_AWG_Data)/sizeof(double)), &BEMF_20V_AWG_Regions );
	apu12awgloader( OUTC_APU16_GP, "BEMF_20V_AWG", APU12_FV, APU12_30V, APU12_100MA, BEMF_20V_AWG_Data, (sizeof(BEMF_20V_AWG_Data)/sizeof(double)), &BEMF_20V_AWG_Regions );

	//No longer used
	apu12awgloader( OUTA_APU14_GP, "BEMF_5V_PROP_DELAY_AWG", APU12_FV, APU12_10V, APU12_200MA, BEMF_5V_PROP_DELAY_AWG_Data, (sizeof(BEMF_5V_PROP_DELAY_AWG_Data)/sizeof(double)), &BEMF_5V_PROP_DELAY_AWG_Regions );
	apu12awgloader( OUTB_APU15_GP, "BEMF_5V_PROP_DELAY_AWG", APU12_FV, APU12_10V, APU12_200MA, BEMF_5V_PROP_DELAY_AWG_Data, (sizeof(BEMF_5V_PROP_DELAY_AWG_Data)/sizeof(double)), &BEMF_5V_PROP_DELAY_AWG_Regions );	
	apu12awgloader( OUTC_APU16_GP, "BEMF_5V_PROP_DELAY_AWG", APU12_FV, APU12_10V, APU12_200MA, BEMF_5V_PROP_DELAY_AWG_Data, (sizeof(BEMF_5V_PROP_DELAY_AWG_Data)/sizeof(double)), &BEMF_5V_PROP_DELAY_AWG_Regions );	

	apu12awgloader( OUTA_APU14_GP, "BEMF_6p5V_PROP_DELAY_AWG", APU12_FV, APU12_10V, APU12_200MA, BEMF_6p5V_PROP_DELAY_AWG_Data, (sizeof(BEMF_6p5V_PROP_DELAY_AWG_Data)/sizeof(double)), &BEMF_6p5V_PROP_DELAY_AWG_Regions );
	apu12awgloader( OUTB_APU15_GP, "BEMF_6p5V_PROP_DELAY_AWG", APU12_FV, APU12_10V, APU12_200MA, BEMF_6p5V_PROP_DELAY_AWG_Data, (sizeof(BEMF_6p5V_PROP_DELAY_AWG_Data)/sizeof(double)), &BEMF_6p5V_PROP_DELAY_AWG_Regions );
	apu12awgloader( OUTC_APU16_GP, "BEMF_6p5V_PROP_DELAY_AWG", APU12_FV, APU12_10V, APU12_200MA, BEMF_6p5V_PROP_DELAY_AWG_Data, (sizeof(BEMF_6p5V_PROP_DELAY_AWG_Data)/sizeof(double)), &BEMF_6p5V_PROP_DELAY_AWG_Regions );

	apu12awgloader( OUTA_APU14_GP, "BEMF_20V_PROP_DELAY_AWG", APU12_FV, APU12_30V, APU12_100MA, BEMF_20V_PROP_DELAY_AWG_Data, (sizeof(BEMF_20V_PROP_DELAY_AWG_Data)/sizeof(double)), &BEMF_20V_PROP_DELAY_AWG_Regions );
	apu12awgloader( OUTB_APU15_GP, "BEMF_20V_PROP_DELAY_AWG", APU12_FV, APU12_30V, APU12_100MA, BEMF_20V_PROP_DELAY_AWG_Data, (sizeof(BEMF_20V_PROP_DELAY_AWG_Data)/sizeof(double)), &BEMF_20V_PROP_DELAY_AWG_Regions );
	apu12awgloader( OUTC_APU16_GP, "BEMF_20V_PROP_DELAY_AWG", APU12_FV, APU12_30V, APU12_100MA, BEMF_20V_PROP_DELAY_AWG_Data, (sizeof(BEMF_20V_PROP_DELAY_AWG_Data)/sizeof(double)), &BEMF_20V_PROP_DELAY_AWG_Regions );

	sp100awgloader( CX_LSS_VBB2_OUTX_SPU_GP, "BEMF_5V_PROP_DELAY_SPU_RISE_AWG", SP_DRV_16BIT, SP_10V, SP_200MA, BEMF_5V_PROP_DELAY_SPU_RISE_AWG_Data, (sizeof(BEMF_5V_PROP_DELAY_SPU_RISE_AWG_Data)/sizeof(double)), &BEMF_5V_PROP_DELAY_SPU_RISE_AWG_Regions );
	sp100awgloader( CX_LSS_VBB2_OUTX_SPU_GP, "BEMF_5V_PROP_DELAY_SPU_FALL_AWG", SP_FV, SP_10V, SP_200MA, BEMF_5V_PROP_DELAY_SPU_FALL_AWG_Data, (sizeof(BEMF_5V_PROP_DELAY_SPU_FALL_AWG_Data)/sizeof(double)), &BEMF_5V_PROP_DELAY_SPU_FALL_AWG_Regions );

	sp100awgloader( CX_LSS_VBB2_OUTX_SPU_GP, "BEMF_6p5V_PROP_DELAY_SPU_RISE_AWG", SP_FV, SP_10V, SP_200MA, BEMF_6p5V_PROP_DELAY_SPU_RISE_AWG_Data, (sizeof(BEMF_6p5V_PROP_DELAY_SPU_RISE_AWG_Data)/sizeof(double)), &BEMF_6p5V_PROP_DELAY_SPU_RISE_AWG_Regions );
	sp100awgloader( CX_LSS_VBB2_OUTX_SPU_GP, "BEMF_6p5V_PROP_DELAY_SPU_FALL_AWG", SP_FV, SP_10V, SP_200MA, BEMF_6p5V_PROP_DELAY_SPU_FALL_AWG_Data, (sizeof(BEMF_6p5V_PROP_DELAY_SPU_FALL_AWG_Data)/sizeof(double)), &BEMF_6p5V_PROP_DELAY_SPU_FALL_AWG_Regions );

	sp100awgloader( CX_LSS_VBB2_OUTX_SPU_GP, "BEMF_20V_PROP_DELAY_SPU_RISE_AWG", SP_FV, SP_30V, SP_100MA, BEMF_20V_PROP_DELAY_SPU_RISE_AWG_Data, (sizeof(BEMF_20V_PROP_DELAY_SPU_RISE_AWG_Data)/sizeof(double)), &BEMF_20V_PROP_DELAY_SPU_RISE_AWG_Regions );
	sp100awgloader( CX_LSS_VBB2_OUTX_SPU_GP, "BEMF_20V_PROP_DELAY_SPU_FALL_AWG", SP_FV, SP_30V, SP_100MA, BEMF_20V_PROP_DELAY_SPU_FALL_AWG_Data, (sizeof(BEMF_20V_PROP_DELAY_SPU_FALL_AWG_Data)/sizeof(double)), &BEMF_20V_PROP_DELAY_SPU_FALL_AWG_Regions );


//RDSON
// MPU_GP Ramp 250mA and 1.5A
	mpuawgloader( MPU_GP, "MPU_0p25_Ramp_AWG", MPU_FI_LO_CHAN, MPU_40V_4A, MPU_0p25_Ramp_AWG_Data, (sizeof(MPU_0p25_Ramp_AWG_Data)/sizeof(double)), &MPU_0p25_Ramp_AWG_Regions );
	mpuawgloader( MPU_GP, "MPU_n0p25_Ramp_AWG", MPU_FI_LO_CHAN, MPU_40V_4A, MPU_n0p25_Ramp_AWG_Data, (sizeof(MPU_n0p25_Ramp_AWG_Data)/sizeof(double)), &MPU_n0p25_Ramp_AWG_Regions );
	mpuawgloader( MPU_GP, "MPU_1p5_Ramp_AWG", MPU_FI_LO_CHAN, MPU_40V_4A, MPU_1p5_Ramp_AWG_Data, (sizeof(MPU_1p5_Ramp_AWG_Data)/sizeof(double)), &MPU_1p5_Ramp_AWG_Regions );
	mpuawgloader( MPU_GP, "MPU_n1p5_Ramp_AWG", MPU_FI_LO_CHAN, MPU_40V_4A, MPU_n1p5_Ramp_AWG_Data, (sizeof(MPU_n1p5_Ramp_AWG_Data)/sizeof(double)), &MPU_n1p5_Ramp_AWG_Regions );

	sp100awgloader( VBB_VREG_SPU_GP, "RDSON_1p5_Ramp_AWG", SP_FI, SP_10V, SP_2A, RDSON_1p5_Ramp_AWG_Data, (sizeof(RDSON_1p5_Ramp_AWG_Data)/sizeof(double)), &RDSON_1p5_Ramp_AWG_Regions );
	sp100awgloader( VBB_VREG_SPU_GP, "RDSON_n1p5_Ramp_AWG", SP_FI, SP_10V, SP_2A, RDSON_n1p5_Ramp_AWG_Data, (sizeof(RDSON_n1p5_Ramp_AWG_Data)/sizeof(double)), &RDSON_n1p5_Ramp_AWG_Regions );

// Logic Inputs
// PWM Logic Thresh
	apu12awgloader( PWM_APU2_GP, "PWM_LOGIC_THRESH_AWG", APU12_FV, APU12_10V, APU12_100MA, PWM_LOGIC_THRESH_AWG_Data, (sizeof(PWM_LOGIC_THRESH_AWG_Data)/sizeof(double)), &PWM_LOGIC_THRESH_AWG_Regions );
// FG Logic Thresh
	apu12awgloader( FG_APU3_GP, "FG_LOGIC_THRESH_AWG", APU12_FV, APU12_10V, APU12_100MA, FG_LOGIC_THRESH_AWG_Data, (sizeof(FG_LOGIC_THRESH_AWG_Data)/sizeof(double)), &FG_LOGIC_THRESH_AWG_Regions );
// MOSI Logic Thresh
	apu12awgloader( MOSI_OUTA_APU10_GP, "MOSI_LOGIC_THRESH_AWG", APU12_FV, APU12_10V, APU12_100MA, MOSI_LOGIC_THRESH_AWG_Data, (sizeof(MOSI_LOGIC_THRESH_AWG_Data)/sizeof(double)), &MOSI_LOGIC_THRESH_AWG_Regions );
// CS Logic Thresh
	apu12awgloader( CS_APU9_GP, "CS_LOGIC_THRESH_AWG", APU12_FV, APU12_10V, APU12_100MA, CS_LOGIC_THRESH_AWG_Data, (sizeof(CS_LOGIC_THRESH_AWG_Data)/sizeof(double)), &CS_LOGIC_THRESH_AWG_Regions );
// FG Current Limit
	sp100awgloader( CX_LSS_VBB2_OUTX_SPU_GP, "FG_CURRENT_LIM_AWG", SP_FV, SP_100V, SP_100MA, FG_CURRENT_LIM_AWG_Data, (sizeof(FG_CURRENT_LIM_AWG_Data)/sizeof(double)), &FG_CURRENT_LIM_AWG_Regions );	
// nFLT Current Limit
	sp100awgloader( VBB1_SPU_GP, "nFLT_CURRENT_LIM_AWG", SP_FV, SP_100V, SP_100MA, nFLT_CURRENT_LIM_AWG_Data, (sizeof(nFLT_CURRENT_LIM_AWG_Data)/sizeof(double)), &nFLT_CURRENT_LIM_AWG_Regions );	

	//VDS Threshold
	mpuawgloader( MPU_GP, "VDS_Thresh_3A_Ramp_AWG", MPU_FI_HI_CHAN, MPU_40V_4A, VDS_Thresh_3A_Ramp_AWG_Data, (sizeof(VDS_Thresh_3A_Ramp_AWG_Data)/sizeof(double)), &VDS_Thresh_3A_Ramp_AWG_Regions );
	mpuawgloader( MPU_GP, "VDS_Thresh_4A_Cold_Ramp_AWG", MPU_FI_HI_CHAN, MPU_40V_4A, VDS_Thresh_4A_Cold_Ramp_AWG_Data, (sizeof(VDS_Thresh_4A_Cold_Ramp_AWG_Data)/sizeof(double)), &VDS_Thresh_4A_Cold_Ramp_AWG_Regions );	

	//VDS Blanking
	mpuawgloader( MPU_GP, "VDS_Blank_3A_Step_AWG", MPU_FI_HI_CHAN, MPU_10V_4A, VDS_Blank_3A_Step_AWG_Data, (sizeof(VDS_Blank_3A_Step_AWG_Data)/sizeof(double)), &VDS_Blank_3A_Step_AWG_Regions );

	//Speed Input Control
	apu12awgloader( PWM_APU2_GP, "Analog_Speed_Ramp_AWG", APU12_FV, APU12_10V, APU12_100MA, Analog_Speed_Ramp_AWG_Data, (sizeof(Analog_Speed_Ramp_AWG_Data)/sizeof(double)), &Analog_Speed_Ramp_AWG_Regions );


// VREF UVLO AWG, Sweep from 1.3V to 1.8V to 1.3V, 300 points
//	apu12awgloader( VREF_APU7_GP, VREF_UVLO_AWG, APU12_FV, APU12_3p6V, APU12_200MA, VREF_UVLO_AWG_Data, (sizeof(VREF_UVLO_AWG_Data)/sizeof(double)), &VREF_UVLO_AWG_Regions );	
//	
//// THERMAL SHUTDOWN AWG, Sweep from 0.7V to 0.9V to 0.7V, 300 points
//	apu12awgloader( SENN_APU20_GP, TSD_OT_AWG, APU12_FV, APU12_10V, APU12_100MA, TSD_OT_AWG_Data, (sizeof(TSD_OT_AWG_Data)/sizeof(double)), &TSD_OT_AWG_Regions );
//
//// PWM WAKE-UP THRESHOLD, Sweep from 0.1V to 1.3V to 0.1V, 300 points
//	apu12awgloader( PWM_APU6_GP, "STBY_THOLD_AWG", APU12_FV, APU12_10V, APU12_100MA, STBY_THOLD_AWG_Data, (sizeof(STBY_THOLD_AWG_Data)/sizeof(double)), &STBY_THOLD_AWG_Regions );
//
//// VBB UVLO, three separate settings, 200 points
//// 00 setting, sweep from 24.5V to 32.5V to 24.5V
//	sp100awgloader( VBB_SPUD_GP, "VBB_UVLO_00_AWG", SP_FV, SP_100V, SP_100MA, VBB_UVLO_00_AWG_Data, (sizeof(VBB_UVLO_00_AWG_Data)/sizeof(double)), &VBB_UVLO_00_AWG_Regions );
//// 01 setting, sweep from 18.5V to 25.5V to 18.5V
//	sp100awgloader( VBB_SPUD_GP, "VBB_UVLO_01_AWG", SP_FV, SP_100V, SP_100MA, VBB_UVLO_01_AWG_Data, (sizeof(VBB_UVLO_01_AWG_Data)/sizeof(double)), &VBB_UVLO_01_AWG_Regions );
//// 11 setting, sweep from 5.0V to 8.5V to 5.0V
//	sp100awgloader( VBB_SPUD_GP, "VBB_UVLO_11_AWG", SP_FV, SP_100V, SP_100MA, VBB_UVLO_11_AWG_Data, (sizeof(VBB_UVLO_11_AWG_Data)/sizeof(double)), &VBB_UVLO_11_AWG_Regions );
//
//// VBB OV, eight separate settings, 200 points JV: Changed the AWGs to go from about -3% of OV setting to about +3% of OV setting typicals (found in DR document)
//// 000 setting, sweep from 77V to 83V to 77V
//	sp100awgloader( VBB_SPUD_GP, "VBB_OV_000_AWG", SP_FV, SP_100V, SP_100MA, VBB_OV_000_AWG_Data, (sizeof(VBB_OV_000_AWG_Data)/sizeof(double)), &VBB_OV_000_AWG_Regions );
//// 001 setting, sweep from 72V to 78V to 72V
//	sp100awgloader( VBB_SPUD_GP, "VBB_OV_001_AWG", SP_FV, SP_100V, SP_100MA, VBB_OV_001_AWG_Data, (sizeof(VBB_OV_001_AWG_Data)/sizeof(double)), &VBB_OV_001_AWG_Regions );
//// 010 setting, sweep from 67V to 73V to 67V
//	sp100awgloader( VBB_SPUD_GP, "VBB_OV_010_AWG", SP_FV, SP_100V, SP_100MA, VBB_OV_010_AWG_Data, (sizeof(VBB_OV_010_AWG_Data)/sizeof(double)), &VBB_OV_010_AWG_Regions );
//// 011 setting, sweep from 62.5V to 67V to 62.5V
//	sp100awgloader( VBB_SPUD_GP, "VBB_OV_011_AWG", SP_FV, SP_100V, SP_100MA, VBB_OV_011_AWG_Data, (sizeof(VBB_OV_011_AWG_Data)/sizeof(double)), &VBB_OV_011_AWG_Regions );
//// 100 setting, sweep from 57.5V to 62.5V to 57.5V
//	sp100awgloader( VBB_SPUD_GP, "VBB_OV_100_AWG", SP_FV, SP_100V, SP_100MA, VBB_OV_100_AWG_Data, (sizeof(VBB_OV_100_AWG_Data)/sizeof(double)), &VBB_OV_100_AWG_Regions );
//// 101 setting, sweep from 53V to 57V to 53V
//	sp100awgloader( VBB_SPUD_GP, "VBB_OV_101_AWG", SP_FV, SP_100V, SP_100MA, VBB_OV_101_AWG_Data, (sizeof(VBB_OV_101_AWG_Data)/sizeof(double)), &VBB_OV_101_AWG_Regions );
//// 110 setting, sweep from 48V to 52V to 48V
//	sp100awgloader( VBB_SPUD_GP, "VBB_OV_110_AWG", SP_FV, SP_100V, SP_100MA, VBB_OV_110_AWG_Data, (sizeof(VBB_OV_110_AWG_Data)/sizeof(double)), &VBB_OV_110_AWG_Regions );
//// 111 setting, sweep from 43V to 47V to 43V
//	sp100awgloader( VBB_SPUD_GP, "VBB_OV_111_AWG", SP_FV, SP_100V, SP_100MA, VBB_OV_111_AWG_Data, (sizeof(VBB_OV_111_AWG_Data)/sizeof(double)), &VBB_OV_111_AWG_Regions );
//
//// VBB EEPROM UVLO, 200 points
//// Sweep from 18.5V to 20.5V to 18.5V
//	sp100awgloader( VBB_SPUD_GP, "VBB_EEPROM_AWG", SP_FV, SP_100V, SP_100MA, VBB_EEPROM_AWG_Data, (sizeof(VBB_EEPROM_AWG_Data)/sizeof(double)), &VBB_EEPROM_AWG_Regions );
//
//// VREG UVLO THRESHOLD. Covers 3.3V, 5V, and PLL internal regulators, 250 points
//// Sweep from 2.5V to 4.0V to 2.5V
//	apu12awgloader( VBIAS_APU16_GP, "VREG_THOLD_AWG", APU12_FV, APU12_10V, APU12_100MA, VREG_THOLD_AWG_Data, (sizeof(VREG_THOLD_AWG_Data)/sizeof(double)), &VREG_THOLD_AWG_Regions );
//
//// BEMF THRESHOLDS, Covers voltages from 6.0V to 80.0V. Each ramp covers 300mV, 500 points, rise and fall
//	sp100awgloader( SA_SPUA_GP, "BEMF_6_THOLD_AWG", SP_FV, SP_10V, SP_200MA, BEMF_6_THOLD_AWG_Data, (sizeof(BEMF_6_THOLD_AWG_Data)/sizeof(double)), &BEMF_6_THOLD_AWG_Regions );
//	sp100awgloader( SB_SPUB_GP, "BEMF_6_THOLD_AWG", SP_FV, SP_10V, SP_200MA, BEMF_6_THOLD_AWG_Data, (sizeof(BEMF_6_THOLD_AWG_Data)/sizeof(double)), &BEMF_6_THOLD_AWG_Regions );
//	sp100awgloader( SC_SPUC_GP, "BEMF_6_THOLD_AWG", SP_FV, SP_10V, SP_200MA, BEMF_6_THOLD_AWG_Data, (sizeof(BEMF_6_THOLD_AWG_Data)/sizeof(double)), &BEMF_6_THOLD_AWG_Regions );
//
//	sp100awgloader( SA_SPUA_GP, "BEMF_9_THOLD_AWG", SP_FV, SP_10V, SP_200MA, BEMF_9_THOLD_AWG_Data, (sizeof(BEMF_9_THOLD_AWG_Data)/sizeof(double)), &BEMF_9_THOLD_AWG_Regions );
//	sp100awgloader( SB_SPUB_GP, "BEMF_9_THOLD_AWG", SP_FV, SP_10V, SP_200MA, BEMF_9_THOLD_AWG_Data, (sizeof(BEMF_9_THOLD_AWG_Data)/sizeof(double)), &BEMF_9_THOLD_AWG_Regions );
//	sp100awgloader( SC_SPUC_GP, "BEMF_9_THOLD_AWG", SP_FV, SP_10V, SP_200MA, BEMF_9_THOLD_AWG_Data, (sizeof(BEMF_9_THOLD_AWG_Data)/sizeof(double)), &BEMF_9_THOLD_AWG_Regions );
//
//	sp100awgloader( SA_SPUA_GP, "BEMF_19_THOLD_AWG", SP_FV, SP_10V, SP_200MA, BEMF_19_THOLD_AWG_Data, (sizeof(BEMF_19_THOLD_AWG_Data)/sizeof(double)), &BEMF_19_THOLD_AWG_Regions );
//	sp100awgloader( SB_SPUB_GP, "BEMF_19_THOLD_AWG", SP_FV, SP_10V, SP_200MA, BEMF_19_THOLD_AWG_Data, (sizeof(BEMF_19_THOLD_AWG_Data)/sizeof(double)), &BEMF_19_THOLD_AWG_Regions );
//	sp100awgloader( SC_SPUC_GP, "BEMF_19_THOLD_AWG", SP_FV, SP_10V, SP_200MA, BEMF_19_THOLD_AWG_Data, (sizeof(BEMF_19_THOLD_AWG_Data)/sizeof(double)), &BEMF_19_THOLD_AWG_Regions );
//
//	sp100awgloader( SA_SPUA_GP, "BEMF_29_THOLD_AWG", SP_FV, SP_10V, SP_200MA, BEMF_29_THOLD_AWG_Data, (sizeof(BEMF_29_THOLD_AWG_Data)/sizeof(double)), &BEMF_29_THOLD_AWG_Regions );
//	sp100awgloader( SB_SPUB_GP, "BEMF_29_THOLD_AWG", SP_FV, SP_10V, SP_200MA, BEMF_29_THOLD_AWG_Data, (sizeof(BEMF_29_THOLD_AWG_Data)/sizeof(double)), &BEMF_29_THOLD_AWG_Regions );
//	sp100awgloader( SC_SPUC_GP, "BEMF_29_THOLD_AWG", SP_FV, SP_10V, SP_200MA, BEMF_29_THOLD_AWG_Data, (sizeof(BEMF_29_THOLD_AWG_Data)/sizeof(double)), &BEMF_29_THOLD_AWG_Regions );
//
//	sp100awgloader( SA_SPUA_GP, "BEMF_39_THOLD_AWG", SP_FV, SP_10V, SP_200MA, BEMF_39_THOLD_AWG_Data, (sizeof(BEMF_39_THOLD_AWG_Data)/sizeof(double)), &BEMF_39_THOLD_AWG_Regions );
//	sp100awgloader( SB_SPUB_GP, "BEMF_39_THOLD_AWG", SP_FV, SP_10V, SP_200MA, BEMF_39_THOLD_AWG_Data, (sizeof(BEMF_39_THOLD_AWG_Data)/sizeof(double)), &BEMF_39_THOLD_AWG_Regions );
//	sp100awgloader( SC_SPUC_GP, "BEMF_39_THOLD_AWG", SP_FV, SP_10V, SP_200MA, BEMF_39_THOLD_AWG_Data, (sizeof(BEMF_39_THOLD_AWG_Data)/sizeof(double)), &BEMF_39_THOLD_AWG_Regions );
//
//	sp100awgloader( SA_SPUA_GP, "BEMF_49_THOLD_AWG", SP_FV, SP_10V, SP_200MA, BEMF_49_THOLD_AWG_Data, (sizeof(BEMF_49_THOLD_AWG_Data)/sizeof(double)), &BEMF_49_THOLD_AWG_Regions );
//	sp100awgloader( SB_SPUB_GP, "BEMF_49_THOLD_AWG", SP_FV, SP_10V, SP_200MA, BEMF_49_THOLD_AWG_Data, (sizeof(BEMF_49_THOLD_AWG_Data)/sizeof(double)), &BEMF_49_THOLD_AWG_Regions );
//	sp100awgloader( SC_SPUC_GP, "BEMF_49_THOLD_AWG", SP_FV, SP_10V, SP_200MA, BEMF_49_THOLD_AWG_Data, (sizeof(BEMF_49_THOLD_AWG_Data)/sizeof(double)), &BEMF_49_THOLD_AWG_Regions );
//
//	sp100awgloader( SA_SPUA_GP, "BEMF_59_THOLD_AWG", SP_FV, SP_10V, SP_200MA, BEMF_59_THOLD_AWG_Data, (sizeof(BEMF_59_THOLD_AWG_Data)/sizeof(double)), &BEMF_59_THOLD_AWG_Regions );
//	sp100awgloader( SB_SPUB_GP, "BEMF_59_THOLD_AWG", SP_FV, SP_10V, SP_200MA, BEMF_59_THOLD_AWG_Data, (sizeof(BEMF_59_THOLD_AWG_Data)/sizeof(double)), &BEMF_59_THOLD_AWG_Regions );
//	sp100awgloader( SC_SPUC_GP, "BEMF_59_THOLD_AWG", SP_FV, SP_10V, SP_200MA, BEMF_59_THOLD_AWG_Data, (sizeof(BEMF_59_THOLD_AWG_Data)/sizeof(double)), &BEMF_59_THOLD_AWG_Regions );
//
//	sp100awgloader( SA_SPUA_GP, "BEMF_69_THOLD_AWG", SP_FV, SP_10V, SP_200MA, BEMF_69_THOLD_AWG_Data, (sizeof(BEMF_69_THOLD_AWG_Data)/sizeof(double)), &BEMF_69_THOLD_AWG_Regions );
//	sp100awgloader( SB_SPUB_GP, "BEMF_69_THOLD_AWG", SP_FV, SP_10V, SP_200MA, BEMF_69_THOLD_AWG_Data, (sizeof(BEMF_69_THOLD_AWG_Data)/sizeof(double)), &BEMF_69_THOLD_AWG_Regions );
//	sp100awgloader( SC_SPUC_GP, "BEMF_69_THOLD_AWG", SP_FV, SP_10V, SP_200MA, BEMF_69_THOLD_AWG_Data, (sizeof(BEMF_69_THOLD_AWG_Data)/sizeof(double)), &BEMF_69_THOLD_AWG_Regions );
//
//	sp100awgloader( SA_SPUA_GP, "BEMF_79_THOLD_AWG", SP_FV, SP_10V, SP_200MA, BEMF_79_THOLD_AWG_Data, (sizeof(BEMF_79_THOLD_AWG_Data)/sizeof(double)), &BEMF_79_THOLD_AWG_Regions );
//	sp100awgloader( SB_SPUB_GP, "BEMF_79_THOLD_AWG", SP_FV, SP_10V, SP_200MA, BEMF_79_THOLD_AWG_Data, (sizeof(BEMF_79_THOLD_AWG_Data)/sizeof(double)), &BEMF_79_THOLD_AWG_Regions );
//	sp100awgloader( SC_SPUC_GP, "BEMF_79_THOLD_AWG", SP_FV, SP_10V, SP_200MA, BEMF_79_THOLD_AWG_Data, (sizeof(BEMF_79_THOLD_AWG_Data)/sizeof(double)), &BEMF_79_THOLD_AWG_Regions );
//
//	//PropDelay
//	sp100awgloader( SA_SPUA_GP, "BEMF_PropDelay_AWG", SP_FV, SP_100V, SP_100MA, BEMF_PropDelay_AWG_Data, (sizeof(BEMF_PropDelay_AWG_Data)/sizeof(double)), &BEMF_PropDelay_AWG_Regions );
//	sp100awgloader( SB_SPUB_GP, "BEMF_PropDelay_AWG", SP_FV, SP_100V, SP_100MA, BEMF_PropDelay_AWG_Data, (sizeof(BEMF_PropDelay_AWG_Data)/sizeof(double)), &BEMF_PropDelay_AWG_Regions );
//	sp100awgloader( SC_SPUC_GP, "BEMF_PropDelay_AWG", SP_FV, SP_100V, SP_100MA, BEMF_PropDelay_AWG_Data, (sizeof(BEMF_PropDelay_AWG_Data)/sizeof(double)), &BEMF_PropDelay_AWG_Regions );
//
//	//IPD DAC
//	apu12awgloader( ROSC_APU23_GP, "IPD_COMP_OUT", APU12_FV, APU12_10V, APU12_100MA, IPD_COMP_OUT_Data, (sizeof(IPD_COMP_OUT_Data)/sizeof(double)), &IPD_COMP_OUT_Regions );	
//
//	//VFB OCP
//	apu12awgloader( VBIAS_APU16_GP, "VFB_OCP_AWG", APU12_FV, APU12_30V, APU12_100MA, VFB_OCP_AWG_Data, (sizeof(VFB_OCP_AWG_Data)/sizeof(double)), &VFB_OCP_AWG_Regions );
//
//	//POWER LOSS BRAKE VBB THOLD, 200 points
//	sp100awgloader( VBB_SPUD_GP, "PLB_VBB_THOLD_AWG", SP_FV, SP_100V, SP_100MA, PLB_VBB_THOLD_AWG_Data, (sizeof(PLB_VBB_THOLD_AWG_Data)/sizeof(double)), &PLB_VBB_THOLD_AWG_Regions );
//
//	//POWER LOSS BRAKE VBB STARTUP OK, 200 points
//	sp100awgloader( VBB_SPUD_GP, "PLB_VBB_STARTUP_OK_AWG", SP_FV, SP_100V, SP_100MA, PLB_VBB_STARTUP_OK_AWG_Data, (sizeof(PLB_VBB_STARTUP_OK_AWG_Data)/sizeof(double)), &PLB_VBB_STARTUP_OK_AWG_Regions );
//
//	//POWER LOSS BRAKE VBB BOOST OK, 200 points
//	sp100awgloader( VBB_SPUD_GP, "PLB_VBB_BOOST_OK_AWG", SP_FV, SP_100V, SP_500MA, PLB_VBB_BOOST_OK_AWG_Data, (sizeof(PLB_VBB_BOOST_OK_AWG_Data)/sizeof(double)), &PLB_VBB_BOOST_OK_AWG_Regions );
//
//	//Logic AWGs
	//nFLT Current Limit
	//apu12awgloader( nFLT_APU22_GP, "nFLT_CURRENT_LIM_AWG", APU12_FV, APU12_30V, APU12_100MA, nFLT_CURRENT_LIM_AWG_Data, (sizeof(nFLT_CURRENT_LIM_AWG_Data)/sizeof(double)), &nFLT_CURRENT_LIM_AWG_Regions );
	//sp100awgloader( VBB_VREG_SPU_GP, "nFLT_CURRENT_LIM_AWG", SP_FV, SP_100V, SP_100MA, nFLT_CURRENT_LIM_AWG_Data, (sizeof(nFLT_CURRENT_LIM_AWG_Data)/sizeof(double)), &nFLT_CURRENT_LIM_AWG_Regions );	

	//VDS Threshold - High Side Drive OCP, Short to GND, 200 points
	//apu12awgloader( OUTA_APU14_GP, "VDS_THOLD_AWG", APU12_FV, APU12_30V, APU12_100MA, VDS_THOLD_AWG_Data, (sizeof(VDS_THOLD_AWG_Data)/sizeof(double)), &VDS_THOLD_AWG_Regions );
	//apu12awgloader( OUTB_APU15_GP, "VDS_THOLD_AWG", APU12_FV, APU12_10V, APU12_100MA, VDS_THOLD_AWG_Data, (sizeof(VDS_THOLD_AWG_Data)/sizeof(double)), &VDS_THOLD_AWG_Regions );
	//apu12awgloader( OUTC_APU16_GP, "VDS_THOLD_AWG", APU12_FV, APU12_10V, APU12_100MA, VDS_THOLD_AWG_Data, (sizeof(VDS_THOLD_AWG_Data)/sizeof(double)), &VDS_THOLD_AWG_Regions );	

//	sp100awgloader( SA_SPUA_GP, "VDS_THOLD_LOW_AWG", SP_FV, SP_30V, SP_100MA, VDS_THOLD_LOW_AWG_Data, (sizeof(VDS_THOLD_LOW_AWG_Data)/sizeof(double)), &VDS_THOLD_LOW_AWG_Regions );
//	sp100awgloader( SB_SPUB_GP, "VDS_THOLD_LOW_AWG", SP_FV, SP_30V, SP_100MA, VDS_THOLD_LOW_AWG_Data, (sizeof(VDS_THOLD_LOW_AWG_Data)/sizeof(double)), &VDS_THOLD_LOW_AWG_Regions );
//	sp100awgloader( SC_SPUC_GP, "VDS_THOLD_LOW_AWG", SP_FV, SP_30V, SP_100MA, VDS_THOLD_LOW_AWG_Data, (sizeof(VDS_THOLD_LOW_AWG_Data)/sizeof(double)), &VDS_THOLD_LOW_AWG_Regions );
//
//	//Power On
//	sp100awgloader( VBB_SPUD_GP, "VBB_POWER_ON_AWG", SP_FV, SP_100V, SP_500MA, VBB_POWER_ON_AWG_Data, (sizeof(VBB_POWER_ON_AWG_Data)/sizeof(double)), &VBB_POWER_ON_AWG_Regions );
//	apu12awgloader( VIN_APU21_GP, "VIN_POWER_ON_AWG", APU12_FV, APU12_30V, APU12_100MA, VIN_POWER_ON_AWG_Data, (sizeof(VIN_POWER_ON_AWG_Data)/sizeof(double)), &VIN_POWER_ON_AWG_Regions );
//	
}

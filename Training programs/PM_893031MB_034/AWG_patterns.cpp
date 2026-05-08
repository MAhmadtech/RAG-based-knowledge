#include	"includes.h"

void Load_AWG()
{
	//apu12awgloader( GP_NC_APU, NC_AWG, APU12_FV, APU12_3p6V, APU12_1MA, NC_AWG_Data, (sizeof(NC_AWG_Data)/sizeof(double)), &NC_AWG_Regions );
	//apu12awgloader( GP_OUTA_APU, IQSTR_AWG, APU12_FV, APU12_10V, APU12_100MA, IQSTR_AWG_Data, (sizeof(IQSTR_AWG_Data)/sizeof(double)), &IQSTR_AWG_Regions );
	sp100awgloader( GP_VCP_SPU, VCP_HS_GATESCREEN_AWG, SP_FV, SP_10V, SP_2A, VCP_HS_GATESCREEN_AWG_Data, (sizeof(VCP_HS_GATESCREEN_AWG_Data)/sizeof(double)), &VCP_HS_GATESCREEN_AWG_Regions ); 
	
	sp100awgloader( GP_VBB_SPU, VBB_SWEEP_AWG, SP_FV, SP_100V, SP_100MA, VBB_SWEEP_AWG_Data, (sizeof(VBB_SWEEP_AWG_Data)/sizeof(double)), &VBB_SWEEP_AWG_Regions );
	//apu12awgloader( GP_VREF_APU, VREG_OCL_AWG, APU12_FV, APU12_10V, APU12_100MA, VREG_OCL_AWG_Data, (sizeof(VREG_OCL_AWG_Data)/sizeof(double)), &VREG_OCL_AWG_Regions );

	sp100awgloader( GP_VBB_SPU, VREG_LINE_REG_AWG, SP_FV, SP_100V, SP_100MA, VREG_LINE_REG_AWG_Data, (sizeof(VREG_LINE_REG_AWG_Data)/sizeof(double)), &VREG_LINE_REG_AWG_Regions );
	//apu12awgloader( GP_VREF_APU, VREG_LOAD_REG_AWG, APU12_FI, APU12_10V, APU12_100MA, VREG_LOAD_REG_AWG_Data, (sizeof(VREG_LOAD_REG_AWG_Data)/sizeof(double)), &VREG_LOAD_REG_AWG_Regions );
	
	//apu12awgloader( GP_VREF_APU,	VREG_UVLO,		APU12_FV,	APU12_10V,	APU12_100MA,	VREG_UVLO_Data,		(sizeof(VREG_UVLO_Data)/sizeof(double)),	&VREG_UVLO_Regions );
	//apu12awgloader( GP_VREF_APU,	VREG_OVLO,		APU12_FV,	APU12_10V,	APU12_100MA,	VREG_OVLO_Data,		(sizeof(VREG_OVLO_Data)/sizeof(double)),	&VREG_OVLO_Regions );
	apu12awgloader( GP_VBB_APU,		VBB_UVLO,		APU12_FV,	APU12_10V,	APU12_100MA,	VBB_UVLO_Data,		(sizeof(VBB_UVLO_Data)/sizeof(double)),		&VBB_UVLO_Regions );
	apu12awgloader( GP_VBB_APU, VBB_8V_UVLO, APU12_FV, APU12_10V, APU12_100MA, VBB_8V_UVLO_Data, (sizeof(VBB_8V_UVLO_Data)/sizeof(double)), &VBB_8V_UVLO_Regions );
	sp100awgloader( GP_VCP_SPU, VCP_UVLO_AWG, SP_FV, SP_30V, SP_10MA, VCP_UVLO_AWG_Data, (sizeof(VCP_UVLO_AWG_Data)/sizeof(double)), &VCP_UVLO_AWG_Regions );

	sp100awgloader( GP_VBB_SPU, VBB_IBB_AWG, SP_FV, SP_100V, SP_100MA, VBB_IBB_AWG_Data, (sizeof(VBB_IBB_AWG_Data)/sizeof(double)), &VBB_IBB_AWG_Regions );
	
	apu12awgloader( GP_PWM_APU, WAKE_THRESH_AWG, APU12_FV, APU12_3p6V, APU12_10MA, WAKE_THRESH_AWG_Data, (sizeof(WAKE_THRESH_AWG_Data)/sizeof(double)), &WAKE_THRESH_AWG_Regions );

	mpuawgloader( GP_VBB_MPU, VBB_OVLO_19V_AWG, MPU_FV_LO_CHAN, MPU_120V_400MA, VBB_OVLO_19V_AWG_Data, (sizeof(VBB_OVLO_19V_AWG_Data)/sizeof(double)), &VBB_OVLO_19V_AWG_Regions );
	mpuawgloader( GP_VBB_MPU, VBB_OVLO_40V_AWG, MPU_FV_LO_CHAN, MPU_120V_400MA, VBB_OVLO_40V_AWG_Data, (sizeof(VBB_OVLO_40V_AWG_Data)/sizeof(double)), &VBB_OVLO_40V_AWG_Regions );
	
	sp100awgloader( GP_VBB_SPU, SPU_OVLO_19V_AWG, SP_FV, SP_100V, SP_100MA, SPU_OVLO_19V_AWG_Data, (sizeof(SPU_OVLO_19V_AWG_Data)/sizeof(double)), &SPU_OVLO_19V_AWG_Regions );
	sp100awgloader( GP_VBB_SPU, SPU_OVLO_40V_AWG, SP_FV, SP_100V, SP_100MA, SPU_OVLO_40V_AWG_Data, (sizeof(SPU_OVLO_40V_AWG_Data)/sizeof(double)), &SPU_OVLO_40V_AWG_Regions );

	sp100awgloader( GP_VBB_SPU, SPU_VREG_AWG, SP_FV, SP_100V, SP_100MA, SPU_VREG_AWG_Data, (sizeof(SPU_VREG_AWG_Data)/sizeof(double)), &SPU_VREG_AWG_Regions );
	sp100awgloader( GP_VBB_SPU, SPU_VREG2_AWG, SP_FV, SP_100V, SP_100MA, SPU_VREG2_AWG_Data, (sizeof(SPU_VREG2_AWG_Data)/sizeof(double)), &SPU_VREG2_AWG_Regions );
	sp100awgloader( GP_VBB_SPU, SPU_VREG7_AWG, SP_FV, SP_100V, SP_100MA, SPU_VREG7_AWG_Data, (sizeof(SPU_VREG7_AWG_Data)/sizeof(double)), &SPU_VREG7_AWG_Regions );
	//sp100awgloader( GP_OUT_SPU, BEMF_CM4V_FALL_AWG, SP_FV, SP_10V, SP_2A, BEMF_CM4V_FALL_AWG_Data, (sizeof(BEMF_CM4V_FALL_AWG_Data)/sizeof(double)), &BEMF_CM4V_FALL_AWG_Regions );
	//sp100awgloader( GP_OUT_SPU, BEMF_CM4V_RISE_AWG, SP_FV, SP_10V, SP_2A, BEMF_CM4V_RISE_AWG_Data, (sizeof(BEMF_CM4V_RISE_AWG_Data)/sizeof(double)), &BEMF_CM4V_RISE_AWG_Regions );
	sp100awgloader( GP_OUT_SPU, BEMF_5p5V_FALL_AWG, SP_FV, SP_10V, SP_200MA, BEMF_5p5V_FALL_AWG_Data, (sizeof(BEMF_5p5V_FALL_AWG_Data)/sizeof(double)), &BEMF_5p5V_FALL_AWG_Regions );
	sp100awgloader( GP_OUT_SPU, BEMF_5p5V_RISE_AWG, SP_FV, SP_10V, SP_200MA, BEMF_5p5V_RISE_AWG_Data, (sizeof(BEMF_5p5V_RISE_AWG_Data)/sizeof(double)), &BEMF_5p5V_RISE_AWG_Regions );
	sp100awgloader( GP_OUT_SPU, BEMF_12V_FALL_AWG, SP_FV, SP_10V, SP_200MA, BEMF_12V_FALL_AWG_Data, (sizeof(BEMF_12V_FALL_AWG_Data)/sizeof(double)), &BEMF_12V_FALL_AWG_Regions );
	sp100awgloader( GP_OUT_SPU, BEMF_12V_RISE_AWG, SP_FV, SP_10V, SP_200MA, BEMF_12V_RISE_AWG_Data, (sizeof(BEMF_12V_RISE_AWG_Data)/sizeof(double)), &BEMF_12V_RISE_AWG_Regions );
	apu12awgloader( GP_OUT_APU, BEMF_40V_FALL_AWG, APU12_FV, APU12_30V, APU12_100MA, BEMF_40V_FALL_AWG_Data, (sizeof(BEMF_40V_FALL_AWG_Data)/sizeof(double)), &BEMF_40V_FALL_AWG_Regions );
	apu12awgloader( GP_OUT_APU, BEMF_40V_RISE_AWG, APU12_FV, APU12_30V, APU12_100MA, BEMF_40V_RISE_AWG_Data, (sizeof(BEMF_40V_RISE_AWG_Data)/sizeof(double)), &BEMF_40V_RISE_AWG_Regions );
	//apu12awgloader( GP_OUT_APU, BEMF_CM6V_FALL_AWG, APU12_FV, APU12_30V, APU12_100MA, BEMF_CM6V_FALL_AWG_Data, (sizeof(BEMF_CM6V_FALL_AWG_Data)/sizeof(double)), &BEMF_CM6V_FALL_AWG_Regions );
	//apu12awgloader( GP_OUT_APU, BEMF_CM6V_RISE_AWG, APU12_FV, APU12_30V, APU12_100MA, BEMF_CM6V_RISE_AWG_Data, (sizeof(BEMF_CM6V_RISE_AWG_Data)/sizeof(double)), &BEMF_CM6V_RISE_AWG_Regions );

	apu12awgloader( GP_OUT_APU, BEMF_40V_FALL_0mV_AWG, APU12_FV, APU12_30V, APU12_100MA, BEMF_40V_FALL_0mV_AWG_Data, (sizeof(BEMF_40V_FALL_0mV_AWG_Data)/sizeof(double)), &BEMF_40V_FALL_0mV_AWG_Regions );
	apu12awgloader( GP_OUT_APU, BEMF_40V_RISE_0mV_AWG, APU12_FV, APU12_30V, APU12_100MA, BEMF_40V_RISE_0mV_AWG_Data, (sizeof(BEMF_40V_RISE_0mV_AWG_Data)/sizeof(double)), &BEMF_40V_RISE_0mV_AWG_Regions );
	apu12awgloader( GP_OUT_APU, BEMF_40V_FALL_200mV_AWG, APU12_FV, APU12_30V, APU12_100MA, BEMF_40V_FALL_200mV_AWG_Data, (sizeof(BEMF_40V_FALL_200mV_AWG_Data)/sizeof(double)), &BEMF_40V_FALL_200mV_AWG_Regions );
	apu12awgloader( GP_OUT_APU, BEMF_40V_RISE_200mV_AWG, APU12_FV, APU12_30V, APU12_100MA, BEMF_40V_RISE_200mV_AWG_Data, (sizeof(BEMF_40V_RISE_200mV_AWG_Data)/sizeof(double)), &BEMF_40V_RISE_200mV_AWG_Regions );
	apu12awgloader( GP_OUT_APU, BEMF_40V_RISE_50mV_AWG, APU12_FV, APU12_30V, APU12_100MA, BEMF_40V_RISE_50mV_AWG_Data, (sizeof(BEMF_40V_RISE_50mV_AWG_Data)/sizeof(double)), &BEMF_40V_RISE_50mV_AWG_Regions );
	apu12awgloader( GP_OUT_APU, BEMF_40V_FALL_50mV_AWG, APU12_FV, APU12_30V, APU12_100MA, BEMF_40V_FALL_50mV_AWG_Data, (sizeof(BEMF_40V_FALL_50mV_AWG_Data)/sizeof(double)), &BEMF_40V_FALL_50mV_AWG_Regions );
	apu12awgloader( GP_OUT_APU, BEMF_40V_RISE_300mV_AWG, APU12_FV, APU12_30V, APU12_100MA, BEMF_40V_RISE_300mV_AWG_Data, (sizeof(BEMF_40V_RISE_300mV_AWG_Data)/sizeof(double)), &BEMF_40V_RISE_300mV_AWG_Regions );
	apu12awgloader( GP_OUT_APU, BEMF_40V_FALL_300mV_AWG, APU12_FV, APU12_30V, APU12_100MA, BEMF_40V_FALL_300mV_AWG_Data, (sizeof(BEMF_40V_FALL_300mV_AWG_Data)/sizeof(double)), &BEMF_40V_FALL_300mV_AWG_Regions );
	apu12awgloader( GP_OUT_APU, BEMF_40V_FALL_550mV_AWG, APU12_FV, APU12_30V, APU12_100MA, BEMF_40V_FALL_550mV_AWG_Data, (sizeof(BEMF_40V_FALL_550mV_AWG_Data)/sizeof(double)), &BEMF_40V_FALL_550mV_AWG_Regions );
	apu12awgloader( GP_OUT_APU, BEMF_40V_RISE_550mV_AWG, APU12_FV, APU12_30V, APU12_100MA, BEMF_40V_RISE_550mV_AWG_Data, (sizeof(BEMF_40V_RISE_550mV_AWG_Data)/sizeof(double)), &BEMF_40V_RISE_550mV_AWG_Regions );

	apu12awgloader( GP_OUT_APU, BEMF_5p5V_RISE_0mV_AWG, APU12_FV, APU12_3p6V, APU12_100MA, BEMF_5p5V_RISE_0mV_AWG_Data, (sizeof(BEMF_5p5V_RISE_0mV_AWG_Data)/sizeof(double)), &BEMF_5p5V_RISE_0mV_AWG_Regions );
	apu12awgloader( GP_OUT_APU, BEMF_5p5V_FALL_0mV_AWG, APU12_FV, APU12_3p6V, APU12_100MA, BEMF_5p5V_FALL_0mV_AWG_Data, (sizeof(BEMF_5p5V_FALL_0mV_AWG_Data)/sizeof(double)), &BEMF_5p5V_FALL_0mV_AWG_Regions );
	apu12awgloader( GP_OUT_APU, BEMF_5p5V_RISE_200mV_AWG, APU12_FV, APU12_3p6V, APU12_100MA, BEMF_5p5V_RISE_200mV_AWG_Data, (sizeof(BEMF_5p5V_RISE_200mV_AWG_Data)/sizeof(double)), &BEMF_5p5V_RISE_200mV_AWG_Regions );
	apu12awgloader( GP_OUT_APU, BEMF_5p5V_FALL_200mV_AWG, APU12_FV, APU12_3p6V, APU12_100MA, BEMF_5p5V_FALL_200mV_AWG_Data, (sizeof(BEMF_5p5V_FALL_200mV_AWG_Data)/sizeof(double)), &BEMF_5p5V_FALL_200mV_AWG_Regions );
	apu12awgloader( GP_OUT_APU, BEMF_5p5V_RISE_50mV_AWG, APU12_FV, APU12_3p6V, APU12_100MA, BEMF_5p5V_RISE_50mV_AWG_Data, (sizeof(BEMF_5p5V_RISE_50mV_AWG_Data)/sizeof(double)), &BEMF_5p5V_RISE_50mV_AWG_Regions );
	apu12awgloader( GP_OUT_APU, BEMF_5p5V_FALL_50mV_AWG, APU12_FV, APU12_3p6V, APU12_100MA, BEMF_5p5V_FALL_50mV_AWG_Data, (sizeof(BEMF_5p5V_FALL_50mV_AWG_Data)/sizeof(double)), &BEMF_5p5V_FALL_50mV_AWG_Regions );
	apu12awgloader( GP_OUT_APU, BEMF_5p5V_RISE_300mV_AWG, APU12_FV, APU12_3p6V, APU12_100MA, BEMF_5p5V_RISE_300mV_AWG_Data, (sizeof(BEMF_5p5V_RISE_300mV_AWG_Data)/sizeof(double)), &BEMF_5p5V_RISE_300mV_AWG_Regions );
	apu12awgloader( GP_OUT_APU, BEMF_5p5V_FALL_300mV_AWG, APU12_FV, APU12_3p6V, APU12_100MA, BEMF_5p5V_FALL_300mV_AWG_Data, (sizeof(BEMF_5p5V_FALL_300mV_AWG_Data)/sizeof(double)), &BEMF_5p5V_FALL_300mV_AWG_Regions );
	apu12awgloader( GP_OUT_APU, BEMF_5p5V_RISE_550mV_AWG, APU12_FV, APU12_10V, APU12_100MA, BEMF_5p5V_RISE_550mV_AWG_Data, (sizeof(BEMF_5p5V_RISE_550mV_AWG_Data)/sizeof(double)), &BEMF_5p5V_RISE_550mV_AWG_Regions );
	apu12awgloader( GP_OUT_APU, BEMF_5p5V_FALL_550mV_AWG, APU12_FV, APU12_10V, APU12_100MA, BEMF_5p5V_FALL_550mV_AWG_Data, (sizeof(BEMF_5p5V_FALL_550mV_AWG_Data)/sizeof(double)), &BEMF_5p5V_FALL_550mV_AWG_Regions );
	

	sp100awgloader( GP_OUT_SPU, ZERO_VBB_AWG, SP_FV, SP_10V, SP_20MA, ZERO_VBB_AWG_Data, (sizeof(ZERO_VBB_AWG_Data)/sizeof(double)), &ZERO_VBB_AWG_Regions );
	
	sp100awgloader( GP_OUT_SPU, VBB_5P5V_10PCT_AWG, SP_FV, SP_10V, SP_2MA, VBB_5P5V_10PCT_AWG_Data, (sizeof(VBB_5P5V_10PCT_AWG_Data)/sizeof(double)), &VBB_5P5V_10PCT_AWG_Regions );
	sp100awgloader( GP_OUT_SPU, VBB_5P5V_90PCT_AWG, SP_FV, SP_10V, SP_2MA, VBB_5P5V_90PCT_AWG_Data, (sizeof(VBB_5P5V_90PCT_AWG_Data)/sizeof(double)), &VBB_5P5V_90PCT_AWG_Regions );

	sp100awgloader( GP_OUT_SPU, VBB_40V_10PCT_AWG, SP_FV, SP_10V, SP_2MA, VBB_40V_10PCT_AWG_Data, (sizeof(VBB_40V_10PCT_AWG_Data)/sizeof(double)), &VBB_40V_10PCT_AWG_Regions );
	sp100awgloader( GP_OUT_SPU, VBB_40V_90PCT_AWG, SP_FV, SP_100V, SP_1MA, VBB_40V_90PCT_AWG_Data, (sizeof(VBB_40V_90PCT_AWG_Data)/sizeof(double)), &VBB_40V_90PCT_AWG_Regions );


	//mpuawgloader( GP_OUT_MPU, VOCL_P5MA_AWG, MPU_FI_LO_CHAN, MPU_10V_4A, VOCL_P5MA_AWG_Data, (sizeof(VOCL_P5MA_AWG_Data)/sizeof(double)), &VOCL_P5MA_AWG_Regions );
	//mpuawgloader( GP_OUT_MPU, VOCL_1A_AWG, MPU_FI_LO_CHAN, MPU_10V_4A, VOCL_1A_AWG_Data, (sizeof(VOCL_1A_AWG_Data)/sizeof(double)), &VOCL_1A_AWG_Regions );
	//mpuawgloader( GP_OUT_MPU, VOCL_1P5A_AWG, MPU_FI_LO_CHAN, MPU_10V_4A, VOCL_1P5A_AWG_Data, (sizeof(VOCL_1P5A_AWG_Data)/sizeof(double)), &VOCL_1P5A_AWG_Regions );
	//mpuawgloader( GP_OUT_MPU, VOCL_2A_AWG, MPU_FI_LO_CHAN, MPU_10V_4A, VOCL_2A_AWG_Data, (sizeof(VOCL_2A_AWG_Data)/sizeof(double)), &VOCL_2A_AWG_Regions );
	//mpuawgloader( GP_OUT_MPU, VOCL_7LEVEL_AWG, MPU_FI_LO_CHAN, MPU_10V_4A, VOCL_7LEVEL_AWG_Data, (sizeof(VOCL_7LEVEL_AWG_Data)/sizeof(double)), &VOCL_7LEVEL_AWG_Regions );
	//mpuawgloader( GP_OUT_MPU, VOCL_4LEVEL_AWG, MPU_FI_LO_CHAN, MPU_10V_4A, VOCL_4LEVEL_AWG_Data, (sizeof(VOCL_4LEVEL_AWG_Data)/sizeof(double)), &VOCL_4LEVEL_AWG_Regions );
	mpuawgloader( GP_OUT_MPU, OCL_TRIP_AWG, MPU_FI_LO_CHAN, MPU_10V_4A, OCL_TRIP_AWG_Data, (sizeof(OCL_TRIP_AWG_Data)/sizeof(double)), &OCL_TRIP_AWG_Regions );

	sp100awgloader( GP_OUT_SPU, RDSON_SRC_AWG, SP_FI, SP_10V, SP_2A, RDSON_SRC_AWG_Data, (sizeof(RDSON_SRC_AWG_Data)/sizeof(double)), &RDSON_SRC_AWG_Regions );
	sp100awgloader( GP_OUT2_SPU, RDSON_SRC_AWG, SP_FI, SP_10V, SP_2A, RDSON_SRC_AWG_Data, (sizeof(RDSON_SRC_AWG_Data)/sizeof(double)), &RDSON_SRC_AWG_Regions );

	sp100awgloader( GP_OUT_SPU, RDSON_SNK_AWG, SP_FI, SP_10V, SP_2A, RDSON_SNK_AWG_Data, (sizeof(RDSON_SNK_AWG_Data)/sizeof(double)), &RDSON_SNK_AWG_Regions );
	sp100awgloader( GP_OUT2_SPU, RDSON_SNK_AWG, SP_FI, SP_10V, SP_2A, RDSON_SNK_AWG_Data, (sizeof(RDSON_SNK_AWG_Data)/sizeof(double)), &RDSON_SNK_AWG_Regions );

	sp100awgloader( GP_OUT_SPU, RDSON_SRC_AWG_100mA, SP_FI, SP_10V, SP_2A, RDSON_SRC_AWG_100mA_Data, (sizeof(RDSON_SRC_AWG_100mA_Data)/sizeof(double)), &RDSON_SRC_AWG_100mA_Regions );
	sp100awgloader( GP_OUT2_SPU, RDSON_SRC_AWG_100mA, SP_FI, SP_10V, SP_2A, RDSON_SRC_AWG_100mA_Data, (sizeof(RDSON_SRC_AWG_100mA_Data)/sizeof(double)), &RDSON_SRC_AWG_100mA_Regions );

	sp100awgloader( GP_OUT_SPU, RDSON_SNK_AWG_100mA, SP_FI, SP_10V, SP_2A, RDSON_SNK_AWG_100mA_Data, (sizeof(RDSON_SNK_AWG_100mA_Data)/sizeof(double)), &RDSON_SNK_AWG_100mA_Regions );
	sp100awgloader( GP_OUT2_SPU, RDSON_SNK_AWG_100mA, SP_FI, SP_10V, SP_2A, RDSON_SNK_AWG_100mA_Data, (sizeof(RDSON_SNK_AWG_100mA_Data)/sizeof(double)), &RDSON_SNK_AWG_100mA_Regions );


	apu12awgloader( GP_FF1_APU, TSD_AWG,		APU12_FV,	APU12_10V, APU12_100MA,	TSD_AWG_Data,		(sizeof(TSD_AWG_Data)/sizeof(double)), &TSD_AWG_Regions );

	apu12awgloader( GP_FG_APU, LOGIC_THRESHOLD_AWG, APU12_FV, APU12_10V, APU12_100MA, LOGIC_THRESHOLD_AWG_Data, (sizeof(LOGIC_THRESHOLD_AWG_Data)/sizeof(double)), &LOGIC_THRESHOLD_AWG_Regions );
	apu12awgloader( GP_PWM_APU, LOGIC_THRESHOLD_AWG, APU12_FV, APU12_10V, APU12_100MA, LOGIC_THRESHOLD_AWG_Data, (sizeof(LOGIC_THRESHOLD_AWG_Data)/sizeof(double)), &LOGIC_THRESHOLD_AWG_Regions );
	apu12awgloader( GP_FF1_APU, LOGIC_THRESHOLD_AWG, APU12_FV, APU12_10V, APU12_100MA, LOGIC_THRESHOLD_AWG_Data, (sizeof(LOGIC_THRESHOLD_AWG_Data)/sizeof(double)), &LOGIC_THRESHOLD_AWG_Regions );
	apu12awgloader( GP_FF2_APU, LOGIC_THRESHOLD_AWG, APU12_FV, APU12_10V, APU12_100MA, LOGIC_THRESHOLD_AWG_Data, (sizeof(LOGIC_THRESHOLD_AWG_Data)/sizeof(double)), &LOGIC_THRESHOLD_AWG_Regions );


	apu12awgloader( GP_FG_APU, LOGIC_ILIMIT_AWG, APU12_FV, APU12_10V, APU12_100MA, LOGIC_ILIMIT_AWG_Data, (sizeof(LOGIC_ILIMIT_AWG_Data)/sizeof(double)), &LOGIC_ILIMIT_AWG_Regions );
	apu12awgloader( GP_FF1_APU, LOGIC_ILIMIT_AWG, APU12_FV, APU12_10V, APU12_100MA, LOGIC_ILIMIT_AWG_Data, (sizeof(LOGIC_ILIMIT_AWG_Data)/sizeof(double)), &LOGIC_ILIMIT_AWG_Regions );
	apu12awgloader( GP_FF2_APU, LOGIC_ILIMIT_AWG, APU12_FV, APU12_10V, APU12_100MA, LOGIC_ILIMIT_AWG_Data, (sizeof(LOGIC_ILIMIT_AWG_Data)/sizeof(double)), &LOGIC_ILIMIT_AWG_Regions );

	////apu12awgloader( GP_VREF_APU, VREG_CL,		APU12_FI,	APU12_10V, APU12_100MA, VREG_CL_Data,		(sizeof(VREG_CL_Data)/sizeof(double)),		&VREG_CL_Regions );
	////apu12awgloader( GP_VREF_APU, VREG_FV_CL,	APU12_FV,	APU12_10V, APU12_100MA, VREG_FV_CL_Data,	(sizeof(VREG_FV_CL_Data)/sizeof(double)),	&VREG_FV_CL_Regions );
	////apu12awgloader( GP_VREF_APU, VREG_UVLO,		APU12_FV,	APU12_10V, APU12_100MA, VREG_UVLO_Data,		(sizeof(VREG_UVLO_Data)/sizeof(double)),	&VREG_UVLO_Regions );

	//////////////////////
	//OCP awgs - low side
	//////////////////////
	apu12awgloader( GP_OUTA_APU, VDS_LOW_1, APU12_FV, APU12_10V, APU12_10MA, VDS_LOW_1_Data, (sizeof(VDS_LOW_1_Data)/sizeof(double)), &VDS_LOW_1_Regions );
	apu12awgloader( GP_OUTB_APU, VDS_LOW_1, APU12_FV, APU12_10V, APU12_10MA, VDS_LOW_1_Data, (sizeof(VDS_LOW_1_Data)/sizeof(double)), &VDS_LOW_1_Regions );
	apu12awgloader( GP_OUTC_APU, VDS_LOW_1, APU12_FV, APU12_10V, APU12_10MA, VDS_LOW_1_Data, (sizeof(VDS_LOW_1_Data)/sizeof(double)), &VDS_LOW_1_Regions );

	apu12awgloader( GP_OUTA_APU, VDS_HIGH_1, APU12_FV, APU12_3p6V, APU12_10MA, VDS_HIGH_1_Data, (sizeof(VDS_HIGH_1_Data)/sizeof(double)), &VDS_HIGH_1_Regions );
	apu12awgloader( GP_OUTB_APU, VDS_HIGH_1, APU12_FV, APU12_3p6V, APU12_10MA, VDS_HIGH_1_Data, (sizeof(VDS_HIGH_1_Data)/sizeof(double)), &VDS_HIGH_1_Regions );
	apu12awgloader( GP_OUTC_APU, VDS_HIGH_1, APU12_FV, APU12_3p6V, APU12_10MA, VDS_HIGH_1_Data, (sizeof(VDS_HIGH_1_Data)/sizeof(double)), &VDS_HIGH_1_Regions );

	
	//////////////////////
	//OCP awgs - high side
	//////////////////////	
	apu12awgloader( GP_OUTA_APU, VDS_HIGH_VBBMIN, APU12_FV, APU12_30V, APU12_1MA, VDS_HIGH_VBBMIN_Data, (sizeof(VDS_HIGH_VBBMIN_Data)/sizeof(double)), &VDS_HIGH_VBBMIN_Regions );
	apu12awgloader( GP_OUTA_APU, VDS_HIGH_VBBMAX, APU12_FV, APU12_30V, APU12_1MA, VDS_HIGH_VBBMAX_Data, (sizeof(VDS_HIGH_VBBMAX_Data)/sizeof(double)), &VDS_HIGH_VBBMAX_Regions );

	apu12awgloader( GP_OUTA_APU, VDS_HIGH, APU12_FV, APU12_30V, APU12_1MA, VDS_HIGH_Data, (sizeof(VDS_HIGH_Data)/sizeof(double)), &VDS_HIGH_Regions );
	apu12awgloader( GP_OUTB_APU, VDS_HIGH, APU12_FV, APU12_30V, APU12_1MA, VDS_HIGH_Data, (sizeof(VDS_HIGH_Data)/sizeof(double)), &VDS_HIGH_Regions );
	apu12awgloader( GP_OUTC_APU, VDS_HIGH, APU12_FV, APU12_30V, APU12_1MA, VDS_HIGH_Data, (sizeof(VDS_HIGH_Data)/sizeof(double)), &VDS_HIGH_Regions );

	//////////////////
	//OCL - tmVds awgs
	//////////////////
	
	//sp100awgloader( GP_SPU0, OCL_TMVDS_AWG, SP_FV, SP_10V, SP_20MA, OCL_TMVDS_AWG_Data, (sizeof(OCL_TMVDS_AWG_Data)/sizeof(double)), &OCL_TMVDS_AWG_Regions );

	apu12awgloader( GP_LSS_APU, OCL_TMVDS_AWG, APU12_FV, APU12_3p6V, APU12_10MA, OCL_TMVDS_AWG_Data, (sizeof(OCL_TMVDS_AWG_Data)/sizeof(double)), &OCL_TMVDS_AWG_Regions );
	apu12awgloader( GP_LSS_APU, OCL_TMVDS_AWG2, APU12_FV, APU12_3p6V, APU12_10MA, OCL_TMVDS_AWG2_Data, (sizeof(OCL_TMVDS_AWG2_Data)/sizeof(double)), &OCL_TMVDS_AWG2_Regions );
	apu12awgloader( GP_LSS_APU, OCL_TMVDS_AWG3, APU12_FV, APU12_3p6V, APU12_10MA, OCL_TMVDS_AWG3_Data, (sizeof(OCL_TMVDS_AWG3_Data)/sizeof(double)), &OCL_TMVDS_AWG3_Regions );


	apu12awgloader( GP_PWM_APU, PWM_AWG, APU12_FV, APU12_10V, APU12_1MA, PWM_AWG_Data, (sizeof(PWM_AWG_Data)/sizeof(double)), &PWM_AWG_Regions );

	apu12awgloader( GP_PWM_APU, DUTY_AWG, APU12_FV, APU12_10V, APU12_1MA, DUTY_AWG_Data, (sizeof(DUTY_AWG_Data)/sizeof(double)), &DUTY_AWG_Regions );
	
	apu12awgloader( GP_FG_APU, FG_OC_AWG, APU12_FV, APU12_10V, APU12_100MA, FG_OC_AWG_Data, (sizeof(FG_OC_AWG_Data)/sizeof(double)), &FG_OC_AWG_Regions );

	sp100awgloader( GP_VCP_SPU, VCPCLAMP_AWG, SP_FI, SP_10V, SP_2MA, VCPCLAMP_AWG_Data, (sizeof(VCPCLAMP_AWG_Data)/sizeof(double)), &VCPCLAMP_AWG_Regions );


	/////////////////////
	//Slow Vbb slew tests
	/////////////////////
	apu12awgloader( GP_VBB_APU, VBBRAMP_AWG, APU12_FV, APU12_30V, APU12_100MA, VBBRAMP_AWG_Data, (sizeof(VBBRAMP_AWG_Data)/sizeof(double)), &VBBRAMP_AWG_Regions );
	apu12awgloader( GP_VBB_APU, VBBRAMPCI_AWG, APU12_FV, APU12_30V, APU12_100MA, VBBRAMPCI_AWG_Data, (sizeof(VBBRAMPCI_AWG_Data)/sizeof(double)), &VBBRAMPCI_AWG_Regions );

	///////////////////////
	////Fast Vbb slew tests
	///////////////////////
	apu12awgloader( GP_VBB_APU, VBBRAMPFST_AWG, APU12_FV, APU12_30V, APU12_100MA, VBBRAMPFST_AWG_Data, (sizeof(VBBRAMPFST_AWG_Data)/sizeof(double)), &VBBRAMPFST_AWG_Regions );
	apu12awgloader( GP_VBB_APU, VBBRAMPFST4_AWG, APU12_FV, APU12_30V, APU12_100MA, VBBRAMPFST4_AWG_Data, (sizeof(VBBRAMPFST4_AWG_Data)/sizeof(double)), &VBBRAMPFST4_AWG_Regions );

	//apu12awgloader( GP_VBB_APU, VBBRAMP49_AWG, APU12_FV, APU12_30V, APU12_100MA, VBBRAMP49_AWG_Data, (sizeof(VBBRAMP49_AWG_Data)/sizeof(double)), &VBBRAMP49_AWG_Regions );
	//apu12awgloader( GP_VBB_APU, VBBRAMPCI49_AWG, APU12_FV, APU12_30V, APU12_100MA, VBBRAMPCI49_AWG_Data, (sizeof(VBBRAMPCI49_AWG_Data)/sizeof(double)), &VBBRAMPCI49_AWG_Regions );

	////named ramp45 from 5931 copy, but really ramps to 3.0V
	//apu12awgloader( GP_VBB_APU, VBBRAMP45_AWG, APU12_FV, APU12_30V, APU12_100MA, VBBRAMP45_AWG_Data, (sizeof(VBBRAMP45_AWG_Data)/sizeof(double)), &VBBRAMP45_AWG_Regions );
	//apu12awgloader( GP_VBB_APU, VBBRAMPCI45_AWG, APU12_FV, APU12_30V, APU12_100MA, VBBRAMPCI45_AWG_Data, (sizeof(VBBRAMPCI45_AWG_Data)/sizeof(double)), &VBBRAMPCI45_AWG_Regions );

	////named ramp24 from 5931 copy, but really ramps to 2.8V
	//apu12awgloader( GP_VREF_APU, VREFRAMP24_AWG, APU12_FV, APU12_30V, APU12_100MA, VREFRAMP24_AWG_Data, (sizeof(VREFRAMP24_AWG_Data)/sizeof(double)), &VREFRAMP24_AWG_Regions );
}	// end of Load_AWG

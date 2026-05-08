#include	"includes.h"

void Load_seq()
{
	// VREG Line/load-reg's
	if( product == A491061 )	
	{
		mcusequence( MCU_CH0, Vreg_SEQ, "%d ON", 716 ); 
//		mcusequence( MCU_CH0, Vreg_SEQ, "%d ON %d ON %d ON %d ON %d ON %d ON %d ON %d ON %d ON %d ON", 
//			VBB4p5_VREG0, VBB4p5_VREGm10, VBB5p5_VREGm32, VBB7p5_VREGm50, VBB12_VREGm50, VBB50_VREGm50,  
//			VBB50_VCPm15, VBB12_VCPm15, VBB5p5_VCPm15, VBB4p5_VCPm15 );
	}
	else // product == A49107
	{	
		mcusequence( MCU_CH0, Vreg_SEQ, "%d ON", 716 ); 
//		mcusequence( MCU_CH0, Vreg_SEQ, "%d ON %d ON %d ON %d ON %d ON %d ON %d ON %d ON %d ON %d ON", 
//			VBB4p5_VREG0, VBB4p5_VREGm10, VBB5p5_VREGm32, VBB7p5_VREGm50, VBB12_VREGm50, VBB50_VREGm50,  
//			VBB50_VCPm14, VBB12_VCPm14, VBB5p5_VCPm14, VBB4p5_VCPm14 );
	}

	// Bootstrap...
	mcusequence( MCU_CH0, Diode_I_SEQ, "%d ON", _countof(Diode_R_I_AWG_Data) );
	mcusequence( MCU_CH0, Diode_V_SEQ, "%d ON", _countof(Diode_Lim_V_AWG_Data) );

	//Islwq
	mcusequence( MCU_CH5, ISLEW_SEQ, "1 ON, 1 OFF, 1 ON, 1 OFF, 1 ON, 1 OFF, 1 ON, 1 OFF, 1 ON, 1 OFF, 1 ON, 1 OFF" );

	// Logic Input Thresholds, for 3V and 5.5V VIO, single AWG only
	mcusequence( MCU_CH0, AWGLogicInputThreshold3V.cSeq, AWGLogicInputThreshold3V.cSeqWord, AWGLogicInputThreshold3V.iTotalNumPts );
	mcusequence( MCU_CH0, AWGLogicInputThreshold5V.cSeq, AWGLogicInputThreshold5V.cSeqWord, AWGLogicInputThreshold5V.iTotalNumPts );
	mcusequence( MCU_CH0, AWGWakeUpThreshold.cSeq, AWGWakeUpThreshold.cSeqWord, AWGWakeUpThreshold.iTotalNumPts );

	// Programming Supply Setup Time
	mcusequence( MCU_CH0, programmingSupplySetupTimeVBB.cSeq, programmingSupplySetupTimeVBB.cSeqWord, programmingSupplySetupTimeVBB.iTotalNumPts );

	// TSD and its trimming
	mcusequence( MCU_CH0, TSDSim.cSeq, TSDSim.cSeqWord, TSDSim.iTotalNumPts );
	mcusequence( MCU_CH0, TSDActual.cSeq, TSDActual.cSeqWord, TSDActual.iTotalNumPts );
	mcusequence( MCU_CH0, TempWarning.cSeq, TempWarning.cSeqWord, TempWarning.iTotalNumPts );

	//UV/OV tests
	mcusequence(MCU_CH0,VregUV.cSeq, VregUV.cSeqWord, VregUV.iTotalNumPts );
	mcusequence(MCU_CH0,VregOV.cSeq, VregOV.cSeqWord, VregOV.iTotalNumPts );

	mcusequence(MCU_CH0,VBBUV.cSeq, VBBUV.cSeqWord, VBBUV.iTotalNumPts );
	mcusequence(MCU_CH0,VBBOV.cSeq, VBBOV.cSeqWord, VBBOV.iTotalNumPts );

	mcusequence(MCU_CH0,VPPUV.cSeq, VPPUV.cSeqWord, VPPUV.iTotalNumPts );

	mcusequence(MCU_CH0,VIOPOR.cSeq, VIOPOR.cSeqWord, VIOPOR.iTotalNumPts );
	mcusequence(MCU_CH0,VBBPOR.cSeq, VBBPOR.cSeqWord, VBBPOR.iTotalNumPts );

	mcusequence(MCU_CH0,LUV_VLM0.cSeq, LUV_VLM0.cSeqWord, LUV_VLM0.iTotalNumPts );
	mcusequence(MCU_CH0,LUV_VLM1.cSeq, LUV_VLM1.cSeqWord, LUV_VLM1.iTotalNumPts );
	mcusequence(MCU_CH0,LOV_VLM0.cSeq, LOV_VLM0.cSeqWord, LOV_VLM0.iTotalNumPts );
	mcusequence(MCU_CH0,LOV_VLM1.cSeq, LOV_VLM1.cSeqWord, LOV_VLM1.iTotalNumPts );

	mcusequence(MCU_CH0,VOORUV_VLR0.cSeq, VOORUV_VLR0.cSeqWord, VOORUV_VLR0.iTotalNumPts );
	mcusequence(MCU_CH0,VOORUV_VLR1.cSeq, VOORUV_VLR1.cSeqWord, VOORUV_VLR1.iTotalNumPts );
	mcusequence(MCU_CH0,VOOROV_VLR0.cSeq, VOOROV_VLR0.cSeqWord, VOOROV_VLR0.iTotalNumPts );
	mcusequence(MCU_CH0,VOOROV_VLR1.cSeq, VOOROV_VLR1.cSeqWord, VOOROV_VLR1.iTotalNumPts );

	mcusequence(MCU_CH0,BooststrapUV.cSeq, BooststrapUV.cSeqWord, BooststrapUV.iTotalNumPts );

	mcusequence(MCU_CH0,bootcapOK.cSeq, bootcapOK.cSeqWord, bootcapOK.iTotalNumPts );
	
	mcusequence(MCU_CH0,VCPUV.cSeq, VCPUV.cSeqWord, VCPUV.iTotalNumPts );

	mcusequence(MCU_CH0,GateVgsUV.cSeq,				GateVgsUV.cSeqWord,				GateVgsUV.iTotalNumPts );
	mcusequence(MCU_CH0,GateVgsUVFalling.cSeq,		GateVgsUVFalling.cSeqWord,		GateVgsUVFalling.iTotalNumPts );
	mcusequence(MCU_CH0,GateVgsLUV.cSeq,			GateVgsLUV.cSeqWord,			GateVgsLUV.iTotalNumPts );
	mcusequence(MCU_CH0,GateVgsLUVFalling.cSeq,		GateVgsLUVFalling.cSeqWord,		GateVgsLUVFalling.iTotalNumPts );
	mcusequence(MCU_CH0,GateVgsOV.cSeq,				GateVgsOV.cSeqWord,				GateVgsOV.iTotalNumPts );
	mcusequence(MCU_CH0,GateVgsLOV.cSeq,			GateVgsLOV.cSeqWord,			GateVgsLOV.iTotalNumPts );

	mcusequence(MCU_CH0,LogicOV.cSeq, LogicOV.cSeqWord, LogicOV.iTotalNumPts );
	
	mcusequence(MCU_CH0,CSDis.cSeq, CSDis.cSeqWord, CSDis.iTotalNumPts );

	mcusequence(MCU_CH0,GCap.cSeq, GCap.cSeqWord, GCap.iTotalNumPts );

	mcusequence(MCU_CH0,CxHighCurrentPulse.cSeq,			CxHighCurrentPulse.cSeqWord,			CxHighCurrentPulse.iTotalNumPts );
	mcusequence(MCU_CH0, RDSON_HCM_SINGLE_SEQ, "%d ON", (sizeof(RDSON_NEG_AWG_Data)/sizeof(double)));		// Single pattern sequence for source and sink current

	mcusequence(MCU_CH0,VDS_0p45V_LS.cSeq, VDS_0p45V_LS.cSeqWord, VDS_0p45V_LS.iTotalNumPts );
	mcusequence(MCU_CH0,VDS_1p00V_LS.cSeq, VDS_1p00V_LS.cSeqWord, VDS_1p00V_LS.iTotalNumPts );
	mcusequence(MCU_CH0,VDS_1p20V_LS.cSeq, VDS_1p20V_LS.cSeqWord, VDS_1p20V_LS.iTotalNumPts );
	mcusequence(MCU_CH0,VDS_2p10V_LS.cSeq, VDS_2p10V_LS.cSeqWord, VDS_2p10V_LS.iTotalNumPts );
	mcusequence(MCU_CH0,VDS_3p15V_LS.cSeq, VDS_3p15V_LS.cSeqWord, VDS_3p15V_LS.iTotalNumPts );
	mcusequence(MCU_CH0,VDS_0p45V_HS.cSeq, VDS_0p45V_HS.cSeqWord, VDS_0p45V_HS.iTotalNumPts );
	mcusequence(MCU_CH0,VDS_1p00V_HS.cSeq, VDS_1p00V_HS.cSeqWord, VDS_1p00V_HS.iTotalNumPts );
	mcusequence(MCU_CH0,VDS_1p20V_HS.cSeq, VDS_1p20V_HS.cSeqWord, VDS_1p20V_HS.iTotalNumPts );
	mcusequence(MCU_CH0,VDS_2p10V_HS.cSeq, VDS_2p10V_HS.cSeqWord, VDS_2p10V_HS.iTotalNumPts );
	mcusequence(MCU_CH0,VDS_3p15V_HS.cSeq, VDS_3p15V_HS.cSeqWord, VDS_3p15V_HS.iTotalNumPts );
	mcusequence(MCU_CH0,VDS_MaxThresh.cSeq, VDS_MaxThresh.cSeqWord, VDS_MaxThresh.iTotalNumPts );


	// end of AWG gen class generated AWG patterns

	mcusequence( MCU_CH0, RDSON_HCM_SEQ, "200 OFF, %d ON", (sizeof(RDSON_HCM_AWG1_Data)/sizeof(double)));	//200 OFF to sync clocks
//	mcusequence( MCU_CH0, RDSON_HCM_SEQ, "100 OFF, %d ON", (sizeof(RDSON_HCM_AWG1_Data)/sizeof(double)));	//200 OFF to sync clocks
	mcusequence( MCU_CH5, RDSON_HCM_SEQ, "6 ON" );	//HCM clock
//	mcusequence( MCU_CH5, RDSON_HCM_SEQ, "1 OFF, 12 ON" );	//HCM clock
	mcusequence( MCU_CH8, SENSE_DIFF_SEQ, "%d ON", SENSE_DIFF_PTS );	
	mcusequence( MCU_CH0, WakeUpTimeSEQ, "550 ON" );
	mcusequence( MCU_CH0, VPP_SEQ, "100 OFF, 50 ON" );

	mcusequence( MCU_CH0, VBRG_SEQ, "%d ON", (sizeof(VBRG_6V_AWG_Data)/sizeof(double)) );
	

}

void Load_AWG()
{
	sp100awgloader( SPU_B_SPU_GP,	VDS_0p45V_LSA_AWG,	SP_FV,	SP_10V,		SP_2MA,		VDS_0p45V_LSA_AWG_Data,		(sizeof(VDS_0p45V_LSA_AWG_Data)/sizeof(double)),	&VDS_0p45V_LSA_AWG_Regions );
	sp100awgloader( SPU_B_SPU_GP,	VDS_1p00V_LSA_AWG,	SP_FV,	SP_10V,		SP_2MA,		VDS_1p00V_LSA_AWG_Data,		(sizeof(VDS_1p00V_LSA_AWG_Data)/sizeof(double)),	&VDS_1p00V_LSA_AWG_Regions );
	sp100awgloader( SPU_B_SPU_GP,	VDS_1p20V_LSA_AWG,	SP_FV,	SP_10V,		SP_2MA,		VDS_1p20V_LSA_AWG_Data,		(sizeof(VDS_1p20V_LSA_AWG_Data)/sizeof(double)),	&VDS_1p20V_LSA_AWG_Regions );
	sp100awgloader( SPU_B_SPU_GP,	VDS_2p10V_LSA_AWG,	SP_FV,	SP_10V,		SP_2MA,		VDS_2p10V_LSA_AWG_Data,		(sizeof(VDS_2p10V_LSA_AWG_Data)/sizeof(double)),	&VDS_2p10V_LSA_AWG_Regions );
	sp100awgloader( SPU_B_SPU_GP,	VDS_3p15V_LSA_AWG,	SP_FV,	SP_10V,		SP_2MA,		VDS_3p15V_LSA_AWG_Data,		(sizeof(VDS_3p15V_LSA_AWG_Data)/sizeof(double)),	&VDS_3p15V_LSA_AWG_Regions );

	sp100awgloader( SPU_B_SPU_GP,	VDS_0p45V_HSA_AWG,	SP_FV,	SP_10V,		SP_2MA,		VDS_0p45V_HSA_AWG_Data,		(sizeof(VDS_0p45V_HSA_AWG_Data)/sizeof(double)),	&VDS_0p45V_HSA_AWG_Regions );
	sp100awgloader( SPU_B_SPU_GP,	VDS_1p00V_HSA_AWG,	SP_FV,	SP_10V,		SP_2MA,		VDS_1p00V_HSA_AWG_Data,		(sizeof(VDS_1p00V_HSA_AWG_Data)/sizeof(double)),	&VDS_1p00V_HSA_AWG_Regions );
	sp100awgloader( SPU_B_SPU_GP,	VDS_1p20V_HSA_AWG,	SP_FV,	SP_10V,		SP_2MA,		VDS_1p20V_HSA_AWG_Data,		(sizeof(VDS_1p20V_HSA_AWG_Data)/sizeof(double)),	&VDS_1p20V_HSA_AWG_Regions );
	sp100awgloader( SPU_B_SPU_GP,	VDS_2p10V_HSA_AWG,	SP_FV,	SP_10V,		SP_2MA,		VDS_2p10V_HSA_AWG_Data,		(sizeof(VDS_2p10V_HSA_AWG_Data)/sizeof(double)),	&VDS_2p10V_HSA_AWG_Regions );
	sp100awgloader( SPU_B_SPU_GP,	VDS_3p15V_HSA_AWG,	SP_FV,	SP_10V,		SP_2MA,		VDS_3p15V_HSA_AWG_Data,		(sizeof(VDS_3p15V_HSA_AWG_Data)/sizeof(double)),	&VDS_3p15V_HSA_AWG_Regions );	
	sp100awgloader( SPU_B_SPU_GP,	VDS_MaxThreshA_AWG,	SP_FV,	SP_10V,		SP_2MA,		VDS_MaxThreshA_AWG_Data,	(sizeof(VDS_MaxThreshA_AWG_Data)/sizeof(double)),	&VDS_MaxThreshA_AWG_Regions );	

	sp100awgloader( SPU_C_SPU_GP, 	VDS_0p45V_LSB_AWG, 	SP_FV, 	SP_10V, 	SP_2MA, 	VDS_0p45V_LSB_AWG_Data, 	(sizeof(VDS_0p45V_LSB_AWG_Data)/sizeof(double)), 	&VDS_0p45V_LSB_AWG_Regions );
	sp100awgloader( SPU_C_SPU_GP, 	VDS_1p00V_LSB_AWG, 	SP_FV, 	SP_10V, 	SP_2MA, 	VDS_1p00V_LSB_AWG_Data, 	(sizeof(VDS_1p00V_LSB_AWG_Data)/sizeof(double)), 	&VDS_1p00V_LSB_AWG_Regions );
	sp100awgloader( SPU_C_SPU_GP, 	VDS_1p20V_LSB_AWG, 	SP_FV, 	SP_10V, 	SP_2MA, 	VDS_1p20V_LSB_AWG_Data, 	(sizeof(VDS_1p20V_LSB_AWG_Data)/sizeof(double)), 	&VDS_1p20V_LSB_AWG_Regions );
	sp100awgloader( SPU_C_SPU_GP, 	VDS_2p10V_LSB_AWG, 	SP_FV, 	SP_10V, 	SP_2MA, 	VDS_2p10V_LSB_AWG_Data, 	(sizeof(VDS_2p10V_LSB_AWG_Data)/sizeof(double)), 	&VDS_2p10V_LSB_AWG_Regions );
	sp100awgloader( SPU_C_SPU_GP, 	VDS_3p15V_LSB_AWG, 	SP_FV, 	SP_10V, 	SP_2MA, 	VDS_3p15V_LSB_AWG_Data, 	(sizeof(VDS_3p15V_LSB_AWG_Data)/sizeof(double)), 	&VDS_3p15V_LSB_AWG_Regions );
										
	sp100awgloader( SPU_C_SPU_GP, 	VDS_0p45V_HSB_AWG, 	SP_FV, 	SP_10V, 	SP_2MA, 	VDS_0p45V_HSB_AWG_Data, 	(sizeof(VDS_0p45V_HSB_AWG_Data)/sizeof(double)), 	&VDS_0p45V_HSB_AWG_Regions );
	sp100awgloader( SPU_C_SPU_GP, 	VDS_1p00V_HSB_AWG, 	SP_FV, 	SP_10V, 	SP_2MA, 	VDS_1p00V_HSB_AWG_Data, 	(sizeof(VDS_1p00V_HSB_AWG_Data)/sizeof(double)), 	&VDS_1p00V_HSB_AWG_Regions );
	sp100awgloader( SPU_C_SPU_GP, 	VDS_1p20V_HSB_AWG, 	SP_FV, 	SP_10V, 	SP_2MA, 	VDS_1p20V_HSB_AWG_Data, 	(sizeof(VDS_1p20V_HSB_AWG_Data)/sizeof(double)), 	&VDS_1p20V_HSB_AWG_Regions );
	sp100awgloader( SPU_C_SPU_GP, 	VDS_2p10V_HSB_AWG, 	SP_FV, 	SP_10V, 	SP_2MA, 	VDS_2p10V_HSB_AWG_Data, 	(sizeof(VDS_2p10V_HSB_AWG_Data)/sizeof(double)), 	&VDS_2p10V_HSB_AWG_Regions );
	sp100awgloader( SPU_C_SPU_GP, 	VDS_3p15V_HSB_AWG, 	SP_FV, 	SP_10V, 	SP_2MA, 	VDS_3p15V_HSB_AWG_Data, 	(sizeof(VDS_3p15V_HSB_AWG_Data)/sizeof(double)), 	&VDS_3p15V_HSB_AWG_Regions );	
	sp100awgloader( SPU_C_SPU_GP, 	VDS_MaxThreshB_AWG,	SP_FV,	SP_10V, 	SP_2MA, 	VDS_MaxThreshB_AWG_Data,	(sizeof(VDS_MaxThreshB_AWG_Data)/sizeof(double)),	&VDS_MaxThreshB_AWG_Regions );	

	sp100awgloader( SPU_D_SPU_GP,	VDS_0p45V_LSC_AWG,	SP_FV,	SP_10V,		SP_2MA,		VDS_0p45V_LSC_AWG_Data,		(sizeof(VDS_0p45V_LSC_AWG_Data)/sizeof(double)),	&VDS_0p45V_LSC_AWG_Regions );
	sp100awgloader( SPU_D_SPU_GP,	VDS_1p00V_LSC_AWG,	SP_FV,	SP_10V,		SP_2MA,		VDS_1p00V_LSC_AWG_Data,		(sizeof(VDS_1p00V_LSC_AWG_Data)/sizeof(double)),	&VDS_1p00V_LSC_AWG_Regions );
	sp100awgloader( SPU_D_SPU_GP,	VDS_1p20V_LSC_AWG,	SP_FV,	SP_10V,		SP_2MA,		VDS_1p20V_LSC_AWG_Data,		(sizeof(VDS_1p20V_LSC_AWG_Data)/sizeof(double)),	&VDS_1p20V_LSC_AWG_Regions );
	sp100awgloader( SPU_D_SPU_GP,	VDS_2p10V_LSC_AWG,	SP_FV,	SP_10V,		SP_2MA,		VDS_2p10V_LSC_AWG_Data,		(sizeof(VDS_2p10V_LSC_AWG_Data)/sizeof(double)),	&VDS_2p10V_LSC_AWG_Regions );
	sp100awgloader( SPU_D_SPU_GP,	VDS_3p15V_LSC_AWG,	SP_FV,	SP_10V,		SP_2MA,		VDS_3p15V_LSC_AWG_Data,		(sizeof(VDS_3p15V_LSC_AWG_Data)/sizeof(double)),	&VDS_3p15V_LSC_AWG_Regions );
																																										 
	sp100awgloader( SPU_D_SPU_GP,	VDS_0p45V_HSC_AWG,	SP_FV,	SP_10V,		SP_2MA,		VDS_0p45V_HSC_AWG_Data,		(sizeof(VDS_0p45V_HSC_AWG_Data)/sizeof(double)),	&VDS_0p45V_HSC_AWG_Regions );
	sp100awgloader( SPU_D_SPU_GP,	VDS_1p00V_HSC_AWG,	SP_FV,	SP_10V,		SP_2MA,		VDS_1p00V_HSC_AWG_Data,		(sizeof(VDS_1p00V_HSC_AWG_Data)/sizeof(double)),	&VDS_1p00V_HSC_AWG_Regions );
	sp100awgloader( SPU_D_SPU_GP,	VDS_1p20V_HSC_AWG,	SP_FV,	SP_10V,		SP_2MA,		VDS_1p20V_HSC_AWG_Data,		(sizeof(VDS_1p20V_HSC_AWG_Data)/sizeof(double)),	&VDS_1p20V_HSC_AWG_Regions );
	sp100awgloader( SPU_D_SPU_GP,	VDS_2p10V_HSC_AWG,	SP_FV,	SP_10V,		SP_2MA,		VDS_2p10V_HSC_AWG_Data,		(sizeof(VDS_2p10V_HSC_AWG_Data)/sizeof(double)),	&VDS_2p10V_HSC_AWG_Regions );
	sp100awgloader( SPU_D_SPU_GP,	VDS_3p15V_HSC_AWG,	SP_FV,	SP_10V,		SP_2MA,		VDS_3p15V_HSC_AWG_Data,		(sizeof(VDS_3p15V_HSC_AWG_Data)/sizeof(double)),	&VDS_3p15V_HSC_AWG_Regions );	
	sp100awgloader( SPU_D_SPU_GP,	VDS_MaxThreshC_AWG,	SP_FV,	SP_10V,		SP_2MA,		VDS_MaxThreshC_AWG_Data,	(sizeof(VDS_MaxThreshC_AWG_Data)/sizeof(double)),	&VDS_MaxThreshC_AWG_Regions );	

	sp100awgloader( SPU_B_SPU_GP, OL_OFFSTATE_SA_AWG, SP_FV, SP_10V, SP_2MA, OL_OFFSTATE_SA_AWG_Data, (sizeof(OL_OFFSTATE_SA_AWG_Data)/sizeof(double)), &OL_OFFSTATE_SA_AWG_Regions );
	sp100awgloader( SPU_D_SPU_GP, OL_OFFSTATE_SC_AWG, SP_FV, SP_10V, SP_2MA, OL_OFFSTATE_SC_AWG_Data, (sizeof(OL_OFFSTATE_SC_AWG_Data)/sizeof(double)), &OL_OFFSTATE_SC_AWG_Regions );

	sp100awgloader( SPU_B_SPU_GP, PHASE_COMPA_AWG, SP_FV, SP_10V, SP_2MA, PHASE_COMPA_AWG_Data, (sizeof(PHASE_COMPA_AWG_Data)/sizeof(double)), &PHASE_COMPA_AWG_Regions );
	sp100awgloader( SPU_C_SPU_GP, PHASE_COMPB_AWG, SP_FV, SP_10V, SP_2MA, PHASE_COMPB_AWG_Data, (sizeof(PHASE_COMPB_AWG_Data)/sizeof(double)), &PHASE_COMPB_AWG_Regions );
	sp100awgloader( SPU_D_SPU_GP, PHASE_COMPC_AWG, SP_FV, SP_10V, SP_2MA, PHASE_COMPC_AWG_Data, (sizeof(PHASE_COMPC_AWG_Data)/sizeof(double)), &PHASE_COMPC_AWG_Regions );

	// VREG & VCP line- & load-regulation tests
	sp100awgloader( VBB_SPU_GP, Vreg_VBB, SP_FV, SP_100V, SP_100MA, Vreg_VBB_Data, (sizeof(Vreg_VBB_Data)/sizeof(double)), &Vreg_VBB_Regions );					// SPU-B, UP2
	sp100awgstructloader( VREG_SPU_GP, Vreg_VREG, SP_FI, SP_30V, Vreg_VREG_Data, (sizeof(Vreg_VREG_Data)/sizeof(SPAWG_PAT_VI_CNTRL_STR)), &Vreg_VREG_Regions );	// SPU-D, UP4
	if( product == A491061 )																																	// SPU-C, MTX0(H)/MTX2(L); close CB49: VBB-to-VBRG short
		sp100awgstructloader( SPU_C_SPU_GP, Vreg_VCP_106, SP_FI, SP_100V, Vreg_VCP_106_Data, (sizeof(Vreg_VCP_106_Data)/sizeof(SPAWG_PAT_VI_CNTRL_STR)), &Vreg_VCP_106_Regions );	
	else // product == A49107
		sp100awgstructloader( SPU_C_SPU_GP, Vreg_VCP_107, SP_FI, SP_100V, Vreg_VCP_107_Data, (sizeof(Vreg_VCP_107_Data)/sizeof(SPAWG_PAT_VI_CNTRL_STR)), &Vreg_VCP_107_Regions );

	// Bootstrap diode tests
	sp100awgloader( SPU_C_SPU_GP, Diode_R_I_AWG, SP_FI, SP_10V, SP_200MA, Diode_R_I_AWG_Data, (sizeof(Diode_R_I_AWG_Data)/sizeof(double)), &Diode_R_I_AWG_Regions );
	sp100awgloader( SPU_C_SPU_GP, Diode_Lim_V_AWG, SP_FV, SP_30V, SP_1A, Diode_Lim_V_AWG_Data, (sizeof(Diode_Lim_V_AWG_Data)/sizeof(double)), &Diode_Lim_V_AWG_Regions );

	// For some reason the [0] position of these patterns is ignored at runtime, so steps [1] 
	// through [6] are the ones that are real ... but only for Utility Revision 2009; later
	// versions fixed this bug.
	// ---------------------------------------------------------------------------------------
	if( utilInfo.ev_version.version_number > 2009 )
	{
		unsigned char Islew_hcm_acp_12[6]    = {0x00, 0x00,	0x00, 0x03, 0x0C, 0x30	};
		unsigned char Islew_hcm_acp_13[6]    = {0x00, 0x00,	0x00, 0x03, 0x0C, 0x30	};
		unsigned char Islew_hcm_acp_14[6]    = {0x03, 0x0C,	0x30, 0x00, 0x00, 0x00	};
		unsigned char Islew_hcm_acp_15[6]	 = {0x03, 0x0C,	0x30, 0x00, 0x00, 0x00	};

		hcmuxacploader( MPUH_0_HCM_GP,ISLEW_ACP, Islew_hcm_acp_12,	12);	
		hcmuxacploader( MPUX_1_HCM_GP, ISLEW_ACP, Islew_hcm_acp_13,	12);
		hcmuxacploader( MPUH_2_HCM_GP,ISLEW_ACP, Islew_hcm_acp_14,	12);
		hcmuxacploader( MPUX_3_HCM_GP, ISLEW_ACP, Islew_hcm_acp_15,	12);

	}
	else
	{
		unsigned char Islew_hcm_acp_12[7]   = { 0x00, 0x00, 0x00,	0x00, 0x03, 0x0C, 0x30	};
		unsigned char Islew_hcm_acp_13[7]   = { 0x00, 0x00, 0x00,	0x00, 0x03, 0x0C, 0x30	};
		unsigned char Islew_hcm_acp_14[7]   = { 0x03, 0x03, 0x0C,	0x30, 0x00, 0x00, 0x00	};
		unsigned char Islew_hcm_acp_15[7]	 = { 0xC0, 0x03, 0x0C,	0x30, 0x00, 0x00, 0x00	};

		hcmuxacploader( MPUH_0_HCM_GP, ISLEW_ACP, Islew_hcm_acp_12,	7 );	
		hcmuxacploader( MPUX_1_HCM_GP, ISLEW_ACP, Islew_hcm_acp_13,	7 );
		hcmuxacploader( MPUH_2_HCM_GP, ISLEW_ACP, Islew_hcm_acp_14,	7 );
		hcmuxacploader( MPUX_3_HCM_GP, ISLEW_ACP, Islew_hcm_acp_15,	7 );
	}

	sp100awgstructloader( SPU_A_SPU_GP, ISLEW_AWG, SP_DRV_16BIT, SP_10V, ISLEW_AWG_Data, (sizeof(ISLEW_AWG_Data)/sizeof(SPAWG_PAT_VI_CNTRL_STR)), &ISLEW_AWG_Regions );

	////////////////////////////////////////////////
	// Tao's AWG generator class related
	////////////////////////////////////////////////
	
	// Setting up all the logic threshold AWG search range

	// 
	double dVioLow, dVioHigh;
	double dFallingRatio, dRisingRatio;
	double dMinRangeVioLow, dMaxRangeVioLow, dMinRangeVioHigh, dMaxRangeVioHigh;

	if (product == A491061)
	{
		dVioLow = 3.0;
		dVioHigh = 5.5;
	}
	else
	{
		dVioLow = 3.3;
		dVioHigh = 5.0;
	}

	if (temperature == ROOM || temperature == COLD )
	{
		// DS spec'd range is 0.3*VIO to 0.7*VIO
		dFallingRatio = 0.25;
		dRisingRatio = 0.75;
	}
	else if (temperature == HOT)
	{
		//expand search range for HOT
		dFallingRatio = 0.00;
		dRisingRatio = 1.0;
	}

	// now calculate actual numbers
	dMinRangeVioLow = dVioLow * dFallingRatio;
	dMaxRangeVioLow = dVioLow * dRisingRatio;
	dMinRangeVioHigh = dVioHigh * dFallingRatio;
	dMaxRangeVioHigh = dVioHigh * dRisingRatio;

	AWGLogicInputThreshold3V.InitArray(2, "LogicIO3V");

	AWGLogicInputThreshold3V.dSegmentStartValue[0] = dMinRangeVioLow; // 0.25 * 3V VIO
	AWGLogicInputThreshold3V.dSegmentStopValue[0] = dMaxRangeVioLow;  // 0.75 * 3V VIO 
	AWGLogicInputThreshold3V.iSegmentLength[0] = 150;	// 10 mV per pt

	AWGLogicInputThreshold3V.dSegmentStartValue[1] = dMaxRangeVioLow;
	AWGLogicInputThreshold3V.dSegmentStopValue[1] = dMinRangeVioLow;
	AWGLogicInputThreshold3V.iSegmentLength[1] = 150;

	AWGLogicInputThreshold3V.CreateAWG();
	
	apu12awgloader(ENABLE_APU_GP,	AWGLogicInputThreshold3V.cAwgName, APU12_FV, APU12_10V, APU12_10MA, AWGLogicInputThreshold3V.dAWGArray, AWGLogicInputThreshold3V.iTotalNumPts, NULL );

	// Load the AWG into the following APUs: HA, HB, HC, LA, LB, LC, STRn, SCK, SDI
	// The involved APUs are 
	// HA_APU_GP, HB_APU_GP, HC_APU_GP, LA_APU_GP, LB_APU_GP, LC_APU_GP, STRN_APU_GP, SCK_APU_GP, SDI_APU_GP
	//apu12awgloader(HA_APU_GP,	AWGLogicInputThreshold3V.cAwgName, APU12_FV, APU12_10V, APU12_10MA, AWGLogicInputThreshold3V.dAWGArray, AWGLogicInputThreshold3V.iTotalNumPts, NULL );
	//apu12awgloader(HB_APU_GP,	AWGLogicInputThreshold3V.cAwgName, APU12_FV, APU12_10V, APU12_10MA, AWGLogicInputThreshold3V.dAWGArray, AWGLogicInputThreshold3V.iTotalNumPts, NULL );
	//apu12awgloader(HC_APU_GP,	AWGLogicInputThreshold3V.cAwgName, APU12_FV, APU12_10V, APU12_10MA, AWGLogicInputThreshold3V.dAWGArray, AWGLogicInputThreshold3V.iTotalNumPts, NULL );
	//apu12awgloader(LA_APU_GP,	AWGLogicInputThreshold3V.cAwgName, APU12_FV, APU12_10V, APU12_10MA, AWGLogicInputThreshold3V.dAWGArray, AWGLogicInputThreshold3V.iTotalNumPts, NULL );
	//apu12awgloader(LB_APU_GP,	AWGLogicInputThreshold3V.cAwgName, APU12_FV, APU12_10V, APU12_10MA, AWGLogicInputThreshold3V.dAWGArray, AWGLogicInputThreshold3V.iTotalNumPts, NULL );
	//apu12awgloader(LC_APU_GP,	AWGLogicInputThreshold3V.cAwgName, APU12_FV, APU12_10V, APU12_10MA, AWGLogicInputThreshold3V.dAWGArray, AWGLogicInputThreshold3V.iTotalNumPts, NULL );
	apu12awgloader(STRN_APU_GP, AWGLogicInputThreshold3V.cAwgName, APU12_FV, APU12_10V, APU12_10MA, AWGLogicInputThreshold3V.dAWGArray, AWGLogicInputThreshold3V.iTotalNumPts, NULL );
	apu12awgloader(SCK_APU_GP,	AWGLogicInputThreshold3V.cAwgName, APU12_FV, APU12_10V, APU12_10MA, AWGLogicInputThreshold3V.dAWGArray, AWGLogicInputThreshold3V.iTotalNumPts, NULL );
	apu12awgloader(SDI_APU_GP,	AWGLogicInputThreshold3V.cAwgName, APU12_FV, APU12_10V, APU12_10MA, AWGLogicInputThreshold3V.dAWGArray, AWGLogicInputThreshold3V.iTotalNumPts, NULL );


	AWGLogicInputThreshold5V.InitArray(2, "LogicIO5V");

	AWGLogicInputThreshold5V.dSegmentStartValue[0] = dMinRangeVioHigh; // 0.25 * 5.5V VIO
	AWGLogicInputThreshold5V.dSegmentStopValue[0] = dMaxRangeVioHigh;  // 0.75 * 5.5V VIO 
	AWGLogicInputThreshold5V.iSegmentLength[0] = 250;	// 10 mV per pt

	AWGLogicInputThreshold5V.dSegmentStartValue[1] = dMaxRangeVioHigh;
	AWGLogicInputThreshold5V.dSegmentStopValue[1] = dMinRangeVioHigh;
	AWGLogicInputThreshold5V.iSegmentLength[1] = 250;

	AWGLogicInputThreshold5V.CreateAWG();

	apu12awgloader(ENABLE_APU_GP,	AWGLogicInputThreshold5V.cAwgName, APU12_FV, APU12_10V, APU12_10MA, AWGLogicInputThreshold5V.dAWGArray, AWGLogicInputThreshold5V.iTotalNumPts, NULL );

	//apu12awgloader(HA_APU_GP,	AWGLogicInputThreshold5V.cAwgName, APU12_FV, APU12_10V, APU12_10MA, AWGLogicInputThreshold5V.dAWGArray, AWGLogicInputThreshold5V.iTotalNumPts, NULL );
	//apu12awgloader(HB_APU_GP,	AWGLogicInputThreshold5V.cAwgName, APU12_FV, APU12_10V, APU12_10MA, AWGLogicInputThreshold5V.dAWGArray, AWGLogicInputThreshold5V.iTotalNumPts, NULL );
	//apu12awgloader(HC_APU_GP,	AWGLogicInputThreshold5V.cAwgName, APU12_FV, APU12_10V, APU12_10MA, AWGLogicInputThreshold5V.dAWGArray, AWGLogicInputThreshold5V.iTotalNumPts, NULL );
	//apu12awgloader(LA_APU_GP,	AWGLogicInputThreshold5V.cAwgName, APU12_FV, APU12_10V, APU12_10MA, AWGLogicInputThreshold5V.dAWGArray, AWGLogicInputThreshold5V.iTotalNumPts, NULL );
	//apu12awgloader(LB_APU_GP,	AWGLogicInputThreshold5V.cAwgName, APU12_FV, APU12_10V, APU12_10MA, AWGLogicInputThreshold5V.dAWGArray, AWGLogicInputThreshold5V.iTotalNumPts, NULL );
	//apu12awgloader(LC_APU_GP,	AWGLogicInputThreshold5V.cAwgName, APU12_FV, APU12_10V, APU12_10MA, AWGLogicInputThreshold5V.dAWGArray, AWGLogicInputThreshold5V.iTotalNumPts, NULL );
	apu12awgloader(STRN_APU_GP, AWGLogicInputThreshold5V.cAwgName, APU12_FV, APU12_10V, APU12_10MA, AWGLogicInputThreshold5V.dAWGArray, AWGLogicInputThreshold5V.iTotalNumPts, NULL );
	apu12awgloader(SCK_APU_GP,	AWGLogicInputThreshold5V.cAwgName, APU12_FV, APU12_10V, APU12_10MA, AWGLogicInputThreshold5V.dAWGArray, AWGLogicInputThreshold5V.iTotalNumPts, NULL );
	apu12awgloader(SDI_APU_GP,	AWGLogicInputThreshold5V.cAwgName, APU12_FV, APU12_10V, APU12_10MA, AWGLogicInputThreshold5V.dAWGArray, AWGLogicInputThreshold5V.iTotalNumPts, NULL );

	
	AWGWakeUpThreshold.InitArray(2, "WakeUpThreshold");

	AWGWakeUpThreshold.dSegmentStartValue[0] = 0.2;
	AWGWakeUpThreshold.dSegmentStopValue[0] = 2.0;
	AWGWakeUpThreshold.iSegmentLength[0] = 180;

	AWGWakeUpThreshold.dSegmentStartValue[1] = 2.0;
	AWGWakeUpThreshold.dSegmentStopValue[1] = 0.2;
	AWGWakeUpThreshold.iSegmentLength[1] = 180;

	AWGWakeUpThreshold.CreateAWG();

	apu12awgloader(ENABLE_APU_GP,	AWGWakeUpThreshold.cAwgName, APU12_FV, APU12_10V, APU12_10MA, AWGWakeUpThreshold.dAWGArray, AWGWakeUpThreshold.iTotalNumPts, NULL );
	apu12awgloader(RESETN_APU_GP,	AWGWakeUpThreshold.cAwgName, APU12_FV, APU12_10V, APU12_10MA, AWGWakeUpThreshold.dAWGArray, AWGWakeUpThreshold.iTotalNumPts, NULL );


	HA_LA_STRn_LogicInputThreshold.InitArray(5, "ALogicIO");

	HA_LA_STRn_LogicInputThreshold.dSegmentStartValue[0] = dMinRangeVioLow; 
	HA_LA_STRn_LogicInputThreshold.dSegmentStopValue[0] = dMaxRangeVioLow;  
	HA_LA_STRn_LogicInputThreshold.iSegmentLength[0] = 150;	// 10 mV per pt

	HA_LA_STRn_LogicInputThreshold.dSegmentStartValue[1] = dMaxRangeVioLow;
	HA_LA_STRn_LogicInputThreshold.dSegmentStopValue[1] = dMinRangeVioLow;
	HA_LA_STRn_LogicInputThreshold.iSegmentLength[1] = 150;

	HA_LA_STRn_LogicInputThreshold.dSegmentStartValue[2] = dMinRangeVioHigh;
	HA_LA_STRn_LogicInputThreshold.dSegmentStopValue[2] = dMaxRangeVioHigh; 
	HA_LA_STRn_LogicInputThreshold.iSegmentLength[2] = 250;	// 10 mV per pt

	HA_LA_STRn_LogicInputThreshold.dSegmentStartValue[3] = dMaxRangeVioHigh;
	HA_LA_STRn_LogicInputThreshold.dSegmentStopValue[3] = dMinRangeVioHigh;
	HA_LA_STRn_LogicInputThreshold.iSegmentLength[3] = 250;

	HA_LA_STRn_LogicInputThreshold.dSegmentStartValue[4] = 0.0; // Stay quiet
	HA_LA_STRn_LogicInputThreshold.dSegmentStopValue[4] = 0.0;  

	HA_LA_STRn_LogicInputThreshold.iSegmentLength[4] = 2200;	

	HA_LA_STRn_LogicInputThreshold.CreateAWG();

	apu12awgloader(HA_APU_GP,	HA_LA_STRn_LogicInputThreshold.cAwgName, APU12_FV, APU12_10V, APU12_10MA, HA_LA_STRn_LogicInputThreshold.dAWGArray, HA_LA_STRn_LogicInputThreshold.iTotalNumPts, NULL );
	apu12awgloader(LA_APU_GP,	HA_LA_STRn_LogicInputThreshold.cAwgName, APU12_FV, APU12_10V, APU12_10MA, HA_LA_STRn_LogicInputThreshold.dAWGArray, HA_LA_STRn_LogicInputThreshold.iTotalNumPts, NULL );
	apu12awgloader(STRN_APU_GP, HA_LA_STRn_LogicInputThreshold.cAwgName, APU12_FV, APU12_10V, APU12_10MA, HA_LA_STRn_LogicInputThreshold.dAWGArray, HA_LA_STRn_LogicInputThreshold.iTotalNumPts, NULL );
	apu12awgloader(ENABLE_APU_GP, HA_LA_STRn_LogicInputThreshold.cAwgName, APU12_FV, APU12_10V, APU12_10MA, HA_LA_STRn_LogicInputThreshold.dAWGArray, HA_LA_STRn_LogicInputThreshold.iTotalNumPts, NULL );

	HB_LB_SDI_LogicInputThreshold.InitArray(6, "ALogicIO");

	HB_LB_SDI_LogicInputThreshold.dSegmentStartValue[0] = 0.0; // Stay quiet
	HB_LB_SDI_LogicInputThreshold.dSegmentStopValue[0] = 0.0;  

	HB_LB_SDI_LogicInputThreshold.iSegmentLength[0] = 1100;	

	HB_LB_SDI_LogicInputThreshold.dSegmentStartValue[1] = dMinRangeVioLow; 
	HB_LB_SDI_LogicInputThreshold.dSegmentStopValue[1] = dMaxRangeVioLow;  
	HB_LB_SDI_LogicInputThreshold.iSegmentLength[1] = 150;	// 10 mV per pt

	HB_LB_SDI_LogicInputThreshold.dSegmentStartValue[2] = dMaxRangeVioLow;
	HB_LB_SDI_LogicInputThreshold.dSegmentStopValue[2] = dMinRangeVioLow;
	HB_LB_SDI_LogicInputThreshold.iSegmentLength[2] = 150;

	HB_LB_SDI_LogicInputThreshold.dSegmentStartValue[3] = dMinRangeVioHigh; 
	HB_LB_SDI_LogicInputThreshold.dSegmentStopValue[3] = dMaxRangeVioHigh;  
	HB_LB_SDI_LogicInputThreshold.iSegmentLength[3] = 250;	// 10 mV per pt

	HB_LB_SDI_LogicInputThreshold.dSegmentStartValue[4] = dMaxRangeVioHigh;
	HB_LB_SDI_LogicInputThreshold.dSegmentStopValue[4] = dMinRangeVioHigh;
	HB_LB_SDI_LogicInputThreshold.iSegmentLength[4] = 250;

	HB_LB_SDI_LogicInputThreshold.dSegmentStartValue[5] = 0.0; // Stay quiet
	HB_LB_SDI_LogicInputThreshold.dSegmentStopValue[5] = 0.0;  

	HB_LB_SDI_LogicInputThreshold.iSegmentLength[5] = 1100;	

	HB_LB_SDI_LogicInputThreshold.CreateAWG();

	apu12awgloader(HB_APU_GP,	HB_LB_SDI_LogicInputThreshold.cAwgName, APU12_FV, APU12_10V, APU12_10MA, HB_LB_SDI_LogicInputThreshold.dAWGArray, HB_LB_SDI_LogicInputThreshold.iTotalNumPts, NULL );
	apu12awgloader(LB_APU_GP,	HB_LB_SDI_LogicInputThreshold.cAwgName, APU12_FV, APU12_10V, APU12_10MA, HB_LB_SDI_LogicInputThreshold.dAWGArray, HB_LB_SDI_LogicInputThreshold.iTotalNumPts, NULL );
	apu12awgloader(SDI_APU_GP,	HB_LB_SDI_LogicInputThreshold.cAwgName, APU12_FV, APU12_10V, APU12_10MA, HB_LB_SDI_LogicInputThreshold.dAWGArray, HB_LB_SDI_LogicInputThreshold.iTotalNumPts, NULL );
	apu12awgloader(RESETN_APU_GP,	HB_LB_SDI_LogicInputThreshold.cAwgName, APU12_FV, APU12_10V, APU12_10MA, HB_LB_SDI_LogicInputThreshold.dAWGArray, HB_LB_SDI_LogicInputThreshold.iTotalNumPts, NULL );


	HC_LC_SCK_LogicInputThreshold.InitArray(5, "ALogicIO");

	HC_LC_SCK_LogicInputThreshold.dSegmentStartValue[0] = 0.0; // Stay quiet
	HC_LC_SCK_LogicInputThreshold.dSegmentStopValue[0] = 0.0;  
	
	HC_LC_SCK_LogicInputThreshold.iSegmentLength[0] = 2200;	

	HC_LC_SCK_LogicInputThreshold.dSegmentStartValue[1] = dMinRangeVioLow;
	HC_LC_SCK_LogicInputThreshold.dSegmentStopValue[1] = dMaxRangeVioLow; 
	HC_LC_SCK_LogicInputThreshold.iSegmentLength[1] = 150;	// 10 mV per pt

	HC_LC_SCK_LogicInputThreshold.dSegmentStartValue[2] = dMaxRangeVioLow;
	HC_LC_SCK_LogicInputThreshold.dSegmentStopValue[2] = dMinRangeVioLow;
	HC_LC_SCK_LogicInputThreshold.iSegmentLength[2] = 150;

	HC_LC_SCK_LogicInputThreshold.dSegmentStartValue[3] = dMinRangeVioHigh; 
	HC_LC_SCK_LogicInputThreshold.dSegmentStopValue[3] = dMaxRangeVioHigh;  
	HC_LC_SCK_LogicInputThreshold.iSegmentLength[3] = 250;	// 10 mV per pt

	HC_LC_SCK_LogicInputThreshold.dSegmentStartValue[4] = dMaxRangeVioHigh;
	HC_LC_SCK_LogicInputThreshold.dSegmentStopValue[4] = dMinRangeVioHigh;
	HC_LC_SCK_LogicInputThreshold.iSegmentLength[4] = 250;

	HC_LC_SCK_LogicInputThreshold.CreateAWG();

	apu12awgloader(HC_APU_GP,	HC_LC_SCK_LogicInputThreshold.cAwgName, APU12_FV, APU12_10V, APU12_10MA, HC_LC_SCK_LogicInputThreshold.dAWGArray, HC_LC_SCK_LogicInputThreshold.iTotalNumPts, NULL );
	apu12awgloader(LC_APU_GP,	HC_LC_SCK_LogicInputThreshold.cAwgName, APU12_FV, APU12_10V, APU12_10MA, HC_LC_SCK_LogicInputThreshold.dAWGArray, HC_LC_SCK_LogicInputThreshold.iTotalNumPts, NULL );
	apu12awgloader(SCK_APU_GP,	HC_LC_SCK_LogicInputThreshold.cAwgName, APU12_FV, APU12_10V, APU12_10MA, HC_LC_SCK_LogicInputThreshold.dAWGArray, HC_LC_SCK_LogicInputThreshold.iTotalNumPts, NULL );
	apu12awgloader(POK_APU_GP,	HC_LC_SCK_LogicInputThreshold.cAwgName, APU12_FV, APU12_10V, APU12_10MA, HC_LC_SCK_LogicInputThreshold.dAWGArray, HC_LC_SCK_LogicInputThreshold.iTotalNumPts, NULL );

	programmingSupplySetupTimeVBB.InitArray(2, "ProgSupplyTSetup");

	programmingSupplySetupTimeVBB.dSegmentStartValue[0] = 12.0;
	programmingSupplySetupTimeVBB.dSegmentStopValue[0] = 12.0;
	programmingSupplySetupTimeVBB.iSegmentLength[0] = 1000;

	programmingSupplySetupTimeVBB.dSegmentStartValue[1] = 24.0;
	programmingSupplySetupTimeVBB.dSegmentStopValue[1] = 24.0;
	programmingSupplySetupTimeVBB.iSegmentLength[1] = 5000;

	programmingSupplySetupTimeVBB.CreateAWG();

	apu12awgloader( VBB_APU_GP, programmingSupplySetupTimeVBB.cAwgName, APU12_FV, APU12_30V, APU12_100MA, programmingSupplySetupTimeVBB.dAWGArray, programmingSupplySetupTimeVBB.iTotalNumPts, NULL );

	if (TRUE /*temperature == HOT*/)
	{
		VIOForLogicInputThreshold.InitArray(8, "VIOLogic");

		VIOForLogicInputThreshold.dSegmentStartValue[0] = 3.0; // Do the 3V VIO
		VIOForLogicInputThreshold.dSegmentStopValue[0] = 3.0;  
		VIOForLogicInputThreshold.iSegmentLength[0] = 300;	

		VIOForLogicInputThreshold.dSegmentStartValue[1] = 5.5; // 5.5V VIO
		VIOForLogicInputThreshold.dSegmentStopValue[1] = 5.5;  
		VIOForLogicInputThreshold.iSegmentLength[1] = 500;	

		VIOForLogicInputThreshold.dSegmentStartValue[2] = 5.5; // Ramp down to avoid undershoot
		VIOForLogicInputThreshold.dSegmentStopValue[2] = 3.0;  
		VIOForLogicInputThreshold.iSegmentLength[2] = 300;	

		VIOForLogicInputThreshold.dSegmentStartValue[3] = 3.0; // Do the 3V VIO
		VIOForLogicInputThreshold.dSegmentStopValue[3] = 3.0;  
		VIOForLogicInputThreshold.iSegmentLength[3] = 300;	

		VIOForLogicInputThreshold.dSegmentStartValue[4] = 5.5; // 5.5V VIO
		VIOForLogicInputThreshold.dSegmentStopValue[4] = 5.5;  
		VIOForLogicInputThreshold.iSegmentLength[4] = 500;	

		VIOForLogicInputThreshold.dSegmentStartValue[5] = 5.5; // Ramp down to avoid undershoot
		VIOForLogicInputThreshold.dSegmentStopValue[5] = 3.0;  
		VIOForLogicInputThreshold.iSegmentLength[5] = 300;	

		VIOForLogicInputThreshold.dSegmentStartValue[6] = 3.0; // Do the 3V VIO
		VIOForLogicInputThreshold.dSegmentStopValue[6] = 3.0;  
		VIOForLogicInputThreshold.iSegmentLength[6] = 300;	

		VIOForLogicInputThreshold.dSegmentStartValue[7] = 5.5; // 5.5V VIO
		VIOForLogicInputThreshold.dSegmentStopValue[7] = 5.5;  
		VIOForLogicInputThreshold.iSegmentLength[7] = 500;	

		VIOForLogicInputThreshold.CreateAWG();
	}
	else
	{
		VIOForLogicInputThreshold.InitArray(6, "VIOLogic");

		VIOForLogicInputThreshold.dSegmentStartValue[0] = 3.0; // Do the 3V VIO
		VIOForLogicInputThreshold.dSegmentStopValue[0] = 3.0;  
		VIOForLogicInputThreshold.iSegmentLength[0] = 300;	

		VIOForLogicInputThreshold.dSegmentStartValue[1] = 5.5; // 5.5V VIO
		VIOForLogicInputThreshold.dSegmentStopValue[1] = 5.5;  
		VIOForLogicInputThreshold.iSegmentLength[1] = 500;	

		VIOForLogicInputThreshold.dSegmentStartValue[2] = 3.0; // Do the 3V VIO
		VIOForLogicInputThreshold.dSegmentStopValue[2] = 3.0;  
		VIOForLogicInputThreshold.iSegmentLength[2] = 300;	

		VIOForLogicInputThreshold.dSegmentStartValue[3] = 5.5; // 5.5V VIO
		VIOForLogicInputThreshold.dSegmentStopValue[3] = 5.5;  
		VIOForLogicInputThreshold.iSegmentLength[3] = 500;	

		VIOForLogicInputThreshold.dSegmentStartValue[4] = 3.0; // Do the 3V VIO
		VIOForLogicInputThreshold.dSegmentStopValue[4] = 3.0;  
		VIOForLogicInputThreshold.iSegmentLength[4] = 300;	

		VIOForLogicInputThreshold.dSegmentStartValue[5] = 5.5; // 5.5V VIO
		VIOForLogicInputThreshold.dSegmentStopValue[5] = 5.5;  
		VIOForLogicInputThreshold.iSegmentLength[5] = 500;	

		VIOForLogicInputThreshold.CreateAWG();

	}

	apu12awgloader(VIO_APU_GP,	VIOForLogicInputThreshold.cAwgName, APU12_FV, APU12_10V, APU12_100MA, VIOForLogicInputThreshold.dAWGArray, VIOForLogicInputThreshold.iTotalNumPts, NULL );

	//	+------------------+--------+--------+--------+----------+
	//	| Code             | 0      | 1      | 2      | 3        |
	//	+------------------+--------+--------+--------+----------+
	//	| Designed OT_high | 179    | 185    | 167    | 173      |
	//	+------------------+--------+--------+--------+----------+
	//	| Search Low       | 0.6518 | 0.6319 | 0.6917 | 0.671746 |
	//	+------------------+--------+--------+--------+----------+
	//	| Search High      | 0.8178 | 0.7979 | 0.8577 | 0.837771 |
	//	+------------------+--------+--------+--------+----------+
	//  A single AWG to cover them all
	TSDSim.InitArray(2, "TSDSim");
	
	//TSDSim.dSegmentStartValue[0] = 0.880;
	//TSDSim.dSegmentStopValue[0] = 0.610;

	//if(  (product == A491061) && (temperature == HOT) )
	//{
		TSDSim.dSegmentStartValue[0] = 0.840;
		TSDSim.dSegmentStopValue[0] = 0.510;
	//}

	TSDSim.iSegmentLength[0] = 180; 
	// 1.8 mV per step,D/S claims -3.92 mV/degree C, though 491001 has -3.3 mV/degree C per ED data
	// This is a compromise between the two numbers. will adjust once we have actual ED data

	TSDSim.dSegmentStartValue[1] = 0.610;
	TSDSim.dSegmentStopValue[1] = 1.000; 
	TSDSim.iSegmentLength[1] = 5;

	if(  (product == A491061) && (temperature == HOT) )
	{
		TSDSim.dSegmentStartValue[1] = 0.510;
		TSDSim.dSegmentStopValue[1] = 0.900;
	}


	TSDSim.CreateAWG();

	apu12awgloader(SDO_APU_GP, TSDSim.cAwgName, APU12_FV, APU12_3p6V, APU12_1MA, TSDSim.dAWGArray, TSDSim.iTotalNumPts, NULL );

	//  A single AWG to cover them all
	TSDActual.InitArray(2, "TSDActual");
	
	//TSDActual.dSegmentStartValue[0] = 0.880;
	//TSDActual.dSegmentStopValue[0] = 0.610;
	TSDActual.iSegmentLength[0] = 180; 

	//if(  (product == A491061) && (temperature == HOT) )
	//{
		TSDActual.dSegmentStartValue[0] = 0.840;
		TSDActual.dSegmentStopValue[0] = 0.510;
	//}

	// 1.8 mV per step,D/S claims -3.92 mV/degree C, though 491001 has -3.3 mV/degree C per ED data
	// This is a compromise between the two numbers. will adjust once we have actual ED data

	//TSDActual.dSegmentStartValue[1] = 0.637; 
	//TSDActual.dSegmentStopValue[1] = 0.907; 

	//if(  (product == A491061) && (temperature == HOT) )
	//{
		TSDActual.dSegmentStartValue[1] = 0.537; 
		TSDActual.dSegmentStopValue[1] = 0.857; 
	//}

	TSDActual.iSegmentLength[1] = 180;
	// TSD falling (voltage rising) is around 15 degree C below the rising temp. adding 27 mV

	TSDActual.CreateAWG();

	apu12awgloader(SDO_APU_GP, TSDActual.cAwgName, APU12_FV, APU12_3p6V, APU12_1MA, TSDActual.dAWGArray, TSDActual.iTotalNumPts, NULL );

	//  Temp warning thresholds are 40 degree C lower
	TempWarning.InitArray(2, "TempWarning");
	
	//TempWarning.dSegmentStartValue[0] = 1.037;
	//TempWarning.dSegmentStopValue[0] = 0.767;

	//if(  (product == A491061) && (temperature == HOT) )
	//{
		TempWarning.dSegmentStartValue[0] = 1.037;
		TempWarning.dSegmentStopValue[0] = 0.667;
	//}

	TempWarning.iSegmentLength[0] = 180; 
	// 1.8 mV per step,D/S claims -3.92 mV/degree C, though 491001 has -3.3 mV/degree C per ED data
	// This is a compromise between the two numbers. will adjust once we have actual ED data

	//TempWarning.dSegmentStartValue[1] = 0.794; 
	//TempWarning.dSegmentStopValue[1] = 1.064; 

	//if(  (product == A491061) && (temperature == HOT) )
	//{
		TempWarning.dSegmentStartValue[1] = 0.694; 
		TempWarning.dSegmentStopValue[1] = 1.064; 
	//}

	TempWarning.iSegmentLength[1] = 180;
	// TSD falling (voltage rising) is around 15 degree C below the rising temp. adding 27 mV

	TempWarning.CreateAWG();

	apu12awgloader(SDO_APU_GP, TempWarning.cAwgName, APU12_FV, APU12_3p6V, APU12_1MA, TempWarning.dAWGArray, TempWarning.iTotalNumPts, NULL );

	// VREG undervoltage
	// VRON		VREG rising		9.4	9.8	10.2	V	Vreg_UV_Rising	CAS
	// VROFF	VREG falling	9.2	9.5	10		V	Vreg_UV_Falling	CAS

	VregUV.InitArray(2, "VREGUV");
	VregUV.dSegmentStartValue[0] = 10.1;
	VregUV.dSegmentStopValue[0] = 9.1;
	VregUV.iSegmentLength[0] = 100; // 10 mV per point

	VregUV.dSegmentStartValue[1] = 9.3;
	VregUV.dSegmentStopValue[1] = 10.3;
	VregUV.iSegmentLength[1] = 100; // 10 mV per point

	VregUV.CreateAWG();

	apu12awgloader(VREG_APU_GP, VregUV.cAwgName, APU12_FV, APU12_30V, APU12_100MA, VregUV.dAWGArray, VregUV.iTotalNumPts, NULL );


	// VREG undervoltage
	// VROV		VREG rising							16.2	16.8	17.3	V	Vreg_OV_Rising	CAS
	// VROVHys	overvoltage hysteresis	VROVHys		900		1200	1700	mV	Vreg_OV_Hysteresis	CAS

	VregOV.InitArray(2, "VREGOV");
	VregOV.dSegmentStartValue[0] = 14.45;
	VregOV.dSegmentStopValue[0] = 17.4;
	VregOV.iSegmentLength[0] = 130; // 22.7 mV per point

	VregOV.dSegmentStartValue[1] = 16.5;
	VregOV.dSegmentStopValue[1] = 14.5;
	VregOV.iSegmentLength[1] = 100; // 20 mV per point

	VregOV.CreateAWG();

	apu12awgloader(VREG_APU_GP, VregOV.cAwgName, APU12_FV, APU12_30V, APU12_100MA, VregOV.dAWGArray, VregOV.iTotalNumPts, NULL );

	//VBB overvoltage
	//VBB overvoltage warning		VBBOV		VBB rising	32		34		36	V
	//VBB overvoltage hysteresis	VBBOVHys				2.5		2.8		3.1	V

	VBBOV.InitArray(2, "VBBOV");
	VBBOV.dSegmentStartValue[0] = 31.5;
	VBBOV.dSegmentStopValue[0] = 36.5;
	VBBOV.iSegmentLength[0] = 200; // 25 mV per point

	VBBOV.dSegmentStartValue[1] = 34.0;
	VBBOV.dSegmentStopValue[1] = 28.4;
	VBBOV.iSegmentLength[1] = 224; // 25 mV per point

	VBBOV.CreateAWG();

	sp100awgloader(VBB_SPU_GP, VBBOV.cAwgName, SP_FV, SP_100V, SP_100MA, VBBOV.dAWGArray, VBBOV.iTotalNumPts, NULL );

	//VBB undervoltage
	//VBB undervoltage				VBBUV	VBB falling		3.5		3.8		4.3	V
	//VBB undervoltage hysteresis	VBBUVHys				300		500		700	mV

	VBBUV.InitArray(2, "VBBUV");
	VBBUV.dSegmentStartValue[0] = 4.5;
	VBBUV.dSegmentStopValue[0] = 3.3;
	VBBUV.iSegmentLength[0] = 120; // 10 mV per point

	VBBUV.dSegmentStartValue[1] = 3.8;
	VBBUV.dSegmentStopValue[1] = 5.0;
	VBBUV.iSegmentLength[1] = 120; // 10 mV per point

	VBBUV.CreateAWG();

	apu12awgloader(VBB_APU_GP, VBBUV.cAwgName, APU12_FV, APU12_30V, APU12_100MA, VBBUV.dAWGArray, VBBUV.iTotalNumPts, NULL );

	//VPP undervoltage	VPPUV		20	-	22	V
	VPPUV.InitArray(2, "VPPUV");
	VPPUV.dSegmentStartValue[0] = 22.25;
	VPPUV.dSegmentStopValue[0] = 19.75;
	VPPUV.iSegmentLength[0] = 125; // 20 mV per point

	VPPUV.dSegmentStartValue[1] = 19.75;
	VPPUV.dSegmentStopValue[1] = 22.25;
	VPPUV.iSegmentLength[1] = 50; // 50 mV per point

	VPPUV.CreateAWG();

	apu12awgloader(VBB_APU_GP, VPPUV.cAwgName, APU12_FV, APU12_30V, APU12_100MA, VPPUV.dAWGArray, VPPUV.iTotalNumPts, NULL );


	//VIO POR voltage (rising)	VPORON		2.5		2.8		2.97	V
	//VIO POR voltage (falling)	VPOROFF		2.4		2.6		2.8		V
	VIOPOR.InitArray(2, "VIOPOR");
	VIOPOR.dSegmentStartValue[0] = 2.9;
	VIOPOR.dSegmentStopValue[0] = 2.39;
	VIOPOR.iSegmentLength[0] = 120; // 4.25 mV per point

	VIOPOR.dSegmentStartValue[1] = 2.49;
	VIOPOR.dSegmentStopValue[1] = 2.98;
	VIOPOR.iSegmentLength[1] = 134; // 3.7 mV per point

	VIOPOR.CreateAWG();

	apu12awgloader(VIO_APU_GP, VIOPOR.cAwgName, APU12_FV, APU12_30V, APU12_100MA, VIOPOR.dAWGArray, VIOPOR.iTotalNumPts, NULL );

	//VBB POR voltage (falling) VBBR		2.6		3.0		3.5		V
	VBBPOR.InitArray(2, "VBBPOR");
	VBBPOR.dSegmentStartValue[0] = 4.3;
	VBBPOR.dSegmentStopValue[0] = 1.9;
	VBBPOR.iSegmentLength[0] = 480; // 5 mV per point

	VBBPOR.dSegmentStartValue[1] = 1.9;
	VBBPOR.dSegmentStopValue[1] = 4.3;
	VBBPOR.iSegmentLength[1] = 480; // 5 mV per point

	VBBPOR.CreateAWG();

	apu12awgloader(VBB_APU_GP, VBBPOR.cAwgName, APU12_FV, APU12_30V, APU12_100MA, VBBPOR.dAWGArray, VBBPOR.iTotalNumPts, NULL );	


	//Logic Undervoltage when VLM = 0	VIOULON		-		2.9		3	V
	//									VIOULOFF	-		2.8		2.9	V
	LUV_VLM0.InitArray(2, "LUV_VLM0");
	LUV_VLM0.dSegmentStartValue[0] = 3.00;
	LUV_VLM0.dSegmentStopValue[0] = 2.60;
	if(  (product == A491061) && (temperature == HOT) )
		LUV_VLM0.dSegmentStopValue[0] = 2.80;
	if(	(product == A491061) && (temperature == ROOM) )
		LUV_VLM0.dSegmentStopValue[0] = 2.65;
	LUV_VLM0.iSegmentLength[0] = 80; // 5 mV per point

	LUV_VLM0.dSegmentStartValue[1] = 2.70;

	if(  (product == A491061) && (temperature == HOT) )
			LUV_VLM0.dSegmentStartValue[1] = 2.80;

	LUV_VLM0.dSegmentStopValue[1] = 3.20;
	LUV_VLM0.iSegmentLength[1] = 100; // 5 mV per point

	LUV_VLM0.CreateAWG();

	apu12awgloader(VIO_APU_GP, LUV_VLM0.cAwgName, APU12_FV, APU12_30V, APU12_100MA, LUV_VLM0.dAWGArray, LUV_VLM0.iTotalNumPts, NULL );

	//Logic Undervoltage when VLM = 1	VIOULON		4.2		4.3		4.5	V
	//									VIOULOFF	4.1		4.2		4.4	V
	LUV_VLM1.InitArray(2, "LUV_VLM1");
	LUV_VLM1.dSegmentStartValue[0] = 4.50;
	if(  (product == A491061) && (temperature == HOT) )
		LUV_VLM1.dSegmentStartValue[0] = 4.70;
	LUV_VLM1.dSegmentStopValue[0] = 4.00;
	LUV_VLM1.iSegmentLength[0] = 100; // 5 mV per point

	LUV_VLM1.dSegmentStartValue[1] = 4.10;
	LUV_VLM1.dSegmentStopValue[1] = 4.60;
	if(  (product == A491061) && ((temperature == HOT)||(temperature == ROOM)) )
		LUV_VLM1.dSegmentStopValue[1] = 4.80;

	LUV_VLM1.iSegmentLength[1] = 100; // 5 mV per point

	LUV_VLM1.CreateAWG();

	apu12awgloader(VIO_APU_GP, LUV_VLM1.cAwgName, APU12_FV, APU12_30V, APU12_100MA, LUV_VLM1.dAWGArray, LUV_VLM1.iTotalNumPts, NULL );

	//Logic Overvoltage when VLM = 0	VIOOLON		3.5		3.7		3.8	V
	//									VIOOLOFF	3.7		3.8		3.9	V
	LOV_VLM0.InitArray(2, "LOV_VLM0");
	LOV_VLM0.dSegmentStartValue[0] = 3.60;
	LOV_VLM0.dSegmentStopValue[0] = 4.00;

	if(  (product == A491061) && (temperature == HOT) )
	{
		LOV_VLM0.dSegmentStartValue[0] = 3.60;
		LOV_VLM0.dSegmentStopValue[0] = 4.20;
	}
	LOV_VLM0.iSegmentLength[0] = 80; // 5 mV per point

	LOV_VLM0.dSegmentStartValue[1] = 3.90;
	LOV_VLM0.dSegmentStopValue[1] = 3.40;

	if(  (product == A491061) && (temperature == HOT) )
	{
		LOV_VLM0.dSegmentStartValue[1] = 4.10;
		LOV_VLM0.dSegmentStopValue[1] = 3.60;
	}

	LOV_VLM0.iSegmentLength[1] = 100; // 5 mV per point

	LOV_VLM0.CreateAWG();

	apu12awgloader(VIO_APU_GP, LOV_VLM0.cAwgName, APU12_FV, APU12_30V, APU12_100MA, LOV_VLM0.dAWGArray, LOV_VLM0.iTotalNumPts, NULL );

	//Logic Overvoltage when VLM = 1	VIOOLON		5.5		5.7		5.8	V
	//									VIOOLOFF	5.6		5.8		5.9	V

	LOV_VLM1.InitArray(2, "LOV_VLM1");
	LOV_VLM1.dSegmentStartValue[0] = 5.30;
	LOV_VLM1.dSegmentStopValue[0] = 6.00;

	if(  (product == A491061) && (temperature == HOT) )
	{
		LOV_VLM1.dSegmentStartValue[0] = 5.70;
		LOV_VLM1.dSegmentStopValue[0] = 6.40;
	}

	LOV_VLM1.iSegmentLength[0] = 100; // 5 mV per point

	LOV_VLM1.dSegmentStartValue[1] = 5.90;
	LOV_VLM1.dSegmentStopValue[1] = 5.20;
	if(  (product == A491061) && (temperature == HOT) )
	{
		LOV_VLM1.dSegmentStartValue[1] = 6.30;
		LOV_VLM1.dSegmentStopValue[1] = 5.40;
	}

	LOV_VLM1.iSegmentLength[1] = 100; // 5 mV per point

	LOV_VLM1.CreateAWG();

	apu12awgloader(VIO_APU_GP, LOV_VLM1.cAwgName, APU12_FV, APU12_30V, APU12_100MA, LOV_VLM1.dAWGArray, LOV_VLM1.iTotalNumPts, NULL );

	//VOOR Undervoltage when VLR = 0	VORULON			2.8		2.9		3
	//									VORULOFF		2.7		2.8		2.9
	VOORUV_VLR0.InitArray (2, "VOORUV_0");
	VOORUV_VLR0.dSegmentStartValue[0] = 3.10;
	VOORUV_VLR0.dSegmentStopValue[0] = 2.60;
	VOORUV_VLR0.iSegmentLength[0] = 80; // 5 mV per point

	VOORUV_VLR0.dSegmentStartValue[1] = 2.60;
	VOORUV_VLR0.dSegmentStopValue[1] = 3.00;
	VOORUV_VLR0.iSegmentLength[1] = 80; // 5 mV per point

	VOORUV_VLR0.CreateAWG();
	
	apu12awgloader(OOR_APU_GP, VOORUV_VLR0.cAwgName, APU12_FV, APU12_30V, APU12_100MA, VOORUV_VLR0.dAWGArray, VOORUV_VLR0.iTotalNumPts, NULL );

	//VOOR Undervoltage when VLR = 1	VORULON			4.2		4.3		4.5
	//									VORULOFF		4.1		4.2		4.4
	VOORUV_VLR1.InitArray (2, "VOORUV_1");
	VOORUV_VLR1.dSegmentStartValue[0] = 4.60;
	VOORUV_VLR1.dSegmentStopValue[0] = 3.9;
	VOORUV_VLR1.iSegmentLength[0] = 100; // 5 mV per point

	VOORUV_VLR1.dSegmentStartValue[1] = 4.00;
	VOORUV_VLR1.dSegmentStopValue[1] = 4.50;
	VOORUV_VLR1.iSegmentLength[1] = 100; // 5 mV per point

	VOORUV_VLR1.CreateAWG();

	apu12awgloader(OOR_APU_GP, VOORUV_VLR1.cAwgName, APU12_FV, APU12_30V, APU12_100MA, VOORUV_VLR1.dAWGArray, VOORUV_VLR1.iTotalNumPts, NULL );

	//VOOR Overvoltage when VLR = 0		VOROLON			3.5		3.7		3.8
	//									VOROLOFF		3.7		3.8		3.9
	VOOROV_VLR0.InitArray (2, "VOOROV_0");
	VOOROV_VLR0.dSegmentStartValue[0] = 3.40;
	VOOROV_VLR0.dSegmentStopValue[0] = 4.00;
	VOOROV_VLR0.iSegmentLength[0] = 120; // 5 mV per point

	VOOROV_VLR0.dSegmentStartValue[1] = 3.90;
	VOOROV_VLR0.dSegmentStopValue[1] = 3.20;
	VOOROV_VLR0.iSegmentLength[1] = 200; // 2.5 mV per point

	VOOROV_VLR0.CreateAWG();

	apu12awgloader(OOR_APU_GP, VOOROV_VLR0.cAwgName, APU12_FV, APU12_30V, APU12_100MA, VOOROV_VLR0.dAWGArray, VOOROV_VLR0.iTotalNumPts, NULL );

	//VOOR Overvoltage when VLR = 1		VOROLON			5.5		5.7		5.8
	//									VOROLOFF		5.6		5.8		5.9

	VOOROV_VLR1.InitArray (2, "VOOROV_1");
	VOOROV_VLR1.dSegmentStartValue[0] = 5.00;
	VOOROV_VLR1.dSegmentStopValue[0] = 5.8;
	VOOROV_VLR1.iSegmentLength[0] = 100; // 5 mV per point

	VOOROV_VLR1.dSegmentStartValue[1] = 5.80;
	VOOROV_VLR1.dSegmentStopValue[1] = 4.70;
	VOOROV_VLR1.iSegmentLength[1] = 160; // 2.5 mV per point

	VOOROV_VLR1.CreateAWG();

	apu12awgloader(OOR_APU_GP, VOOROV_VLR1.cAwgName, APU12_FV, APU12_30V, APU12_100MA, VOOROV_VLR1.dAWGArray, VOOROV_VLR1.iTotalNumPts, NULL );


	//Bootstrap undervoltage				VBCUV	VBOOT falling, VBOOT=VCx – VSx		7		8		8.7		V
	//Bootstrap undervoltage hysteresis		VBCUVHys									150		-		500		mV

	BooststrapUV.InitArray (2, "BstrpUV");

	BooststrapUV.dSegmentStartValue [0] = 8.8;
	BooststrapUV.dSegmentStopValue [0] = 6.9;
	BooststrapUV.iSegmentLength [0] = 95; // 20 mV per point

	BooststrapUV.dSegmentStartValue [1] = 7.05;
	BooststrapUV.dSegmentStopValue [1] = 9.3;
	BooststrapUV.iSegmentLength [1] = 100; // 21.5 mV per point

	BooststrapUV.CreateAWG();

	sp100awgloader(CA_SPU_GP, BooststrapUV.cAwgName, SP_FV, SP_30V, SP_100MA, BooststrapUV.dAWGArray, BooststrapUV.iTotalNumPts, NULL );
	sp100awgloader(CB_SPU_GP, BooststrapUV.cAwgName, SP_FV, SP_30V, SP_100MA, BooststrapUV.dAWGArray, BooststrapUV.iTotalNumPts, NULL );
	sp100awgloader(CC_SPU_GP, BooststrapUV.cAwgName, SP_FV, SP_30V, SP_100MA, BooststrapUV.dAWGArray, BooststrapUV.iTotalNumPts, NULL );

	//Bootcap_OK tests

	bootcapOK.InitArray(2, "BootcapOK");

	bootcapOK.dSegmentStartValue [0] = 8.0;
	bootcapOK.dSegmentStopValue [0] = 11.5;
	bootcapOK.iSegmentLength [0] = 200;

	bootcapOK.dSegmentStartValue [1] = 11.5;
	bootcapOK.dSegmentStopValue [1] = 8.0;
	bootcapOK.iSegmentLength [1] = 200;	

	bootcapOK.CreateAWG();

	sp100awgloader(CA_SPU_GP, bootcapOK.cAwgName, SP_FV, SP_30V, SP_100MA, bootcapOK.dAWGArray, bootcapOK.iTotalNumPts, NULL );
	sp100awgloader(CB_SPU_GP, bootcapOK.cAwgName, SP_FV, SP_30V, SP_100MA, bootcapOK.dAWGArray, bootcapOK.iTotalNumPts, NULL );
	sp100awgloader(CC_SPU_GP, bootcapOK.cAwgName, SP_FV, SP_30V, SP_100MA, bootcapOK.dAWGArray, bootcapOK.iTotalNumPts, NULL );
	

	//VCP undervoltage8				VCPUV		VCP falling, VCP = VVCP - VBB		7.3		8.4		9.5		V
	//VCP undervoltage hysteresis	VCPUVhys										100		-		300		mV

	VCPUV.InitArray(2, "VCPUV");
	VCPUV.dSegmentStartValue [0] = 9.6;
	VCPUV.dSegmentStopValue [0] = 7.2;
	VCPUV.iSegmentLength [0] = 960; // 2.5 mV per point

	VCPUV.dSegmentStartValue [1] = 7.3;
	VCPUV.dSegmentStopValue [1] = 9.9;
	VCPUV.iSegmentLength [1] = 1120; // 2.5 mV per point

	VCPUV.CreateAWG();

	sp100awgloader(VCP_SPU_GP, VCPUV.cAwgName, SP_FV, SP_30V, SP_100MA, VCPUV.dAWGArray, VCPUV.iTotalNumPts, NULL );

	//Gate drive undervoltage warning HS VGSHUV	VGSH falling VBOOT-1.15  VBOOT-1  VBOOT-0.85V
	
	GateVgsUV.InitArray(2, "GateVgsUV");

	// Assuming VBOOT at 15.5V
	GateVgsUV.dSegmentStartValue [0] = -0.8; // VBOOT - 0.80
	GateVgsUV.dSegmentStopValue [0] = -1.30; // VBOOT - 1.20
	GateVgsUV.iSegmentLength [0] = 80; // 5 mV per point

	GateVgsUV.dSegmentStartValue [1] = -1.30;
	GateVgsUV.dSegmentStopValue [1] = -0.8;
	GateVgsUV.iSegmentLength [1] = 80; 
	
	GateVgsUV.CreateAWG();

	mpuawgloader(MPU_MPU_GP, GateVgsUV.cAwgName, MPU_FV_LO_CHAN, MPU_40V_4A, GateVgsUV.dAWGArray, GateVgsUV.iTotalNumPts , NULL );

	//Gate drive undervoltage warning (VGS falling only) HS VGSHUV	VGSH falling VBOOT-1.15  VBOOT-1  VBOOT-0.85V

	GateVgsUVFalling.InitArray(1, "GateVgsUVFalling");

	// Assuming VBOOT at 15.5V
	GateVgsUVFalling.dSegmentStartValue [0] = -1.30;
	GateVgsUVFalling.dSegmentStopValue [0] = -0.8;
	GateVgsUVFalling.iSegmentLength [0] = 80; 
	
	GateVgsUVFalling.CreateAWG();

	mpuawgloader(MPU_MPU_GP, GateVgsUVFalling.cAwgName, MPU_FV_LO_CHAN, MPU_40V_4A, GateVgsUVFalling.dAWGArray, GateVgsUVFalling.iTotalNumPts , NULL );

	//Gate drive undervoltage warning LS	VGSLUV	VGSL falling	VREG-1.15	VREG -1	VREG -0.85 V
	
	GateVgsLUV.InitArray(2, "GateVgsLUV");

	// Assuming VREG forced at 14.5V
	GateVgsLUV.dSegmentStartValue [0] = -0.8; // VREG - 0.80
	GateVgsLUV.dSegmentStopValue [0] = -1.50; // VREG - 1.20
	GateVgsLUV.iSegmentLength [0] = 80; // 10 mV per point

	GateVgsLUV.dSegmentStartValue [1] = -1.30;
	GateVgsLUV.dSegmentStopValue [1] = -0.8;
	GateVgsLUV.iSegmentLength [1] = 80; 
	
	GateVgsLUV.CreateAWG();

	mpuawgloader(MPU_MPU_GP, GateVgsLUV.cAwgName, MPU_FV_LO_CHAN, MPU_40V_4A, GateVgsLUV.dAWGArray, GateVgsLUV.iTotalNumPts , NULL );

	//Gate drive undervoltage warning (VGS falling only) LS	VGSLUV	VGSL falling	VREG-1.15	VREG -1	VREG -0.85 V
	
	GateVgsLUVFalling.InitArray(1, "GateVgsLUVFalling");

	// Assuming VREG forced at 14.5V
	GateVgsLUVFalling.dSegmentStartValue [0] = -1.30;
	GateVgsLUVFalling.dSegmentStopValue [0] = -0.8;
	GateVgsLUVFalling.iSegmentLength [0] = 80; 
	
	GateVgsLUVFalling.CreateAWG();

	mpuawgloader(MPU_MPU_GP, GateVgsLUVFalling.cAwgName, MPU_FV_LO_CHAN, MPU_40V_4A, GateVgsLUVFalling.dAWGArray, GateVgsLUVFalling.iTotalNumPts , NULL );


	//Unknown OV thresholds for now
	
	GateVgsOV.InitArray(2, "GateVgsOV");

	// Assuming VBOOT at 15.5V
	GateVgsOV.dSegmentStartValue [0] = 0.8; // SA + 0.80
	GateVgsOV.dSegmentStopValue [0] = 3.0; // SA + 2.00
	GateVgsOV.iSegmentLength [0] = 220; // 10 mV per point

	GateVgsOV.dSegmentStartValue [1] = 3.0;
	GateVgsOV.dSegmentStopValue [1] = 0.8;
	GateVgsOV.iSegmentLength [1] = 220; 
	
	GateVgsOV.CreateAWG();

	mpuawgloader(MPU_MPU_GP, GateVgsOV.cAwgName, MPU_FV_LO_CHAN, MPU_40V_4A, GateVgsOV.dAWGArray, GateVgsOV.iTotalNumPts , NULL );

	//Unknown OV thresholds for now
	
	GateVgsLOV.InitArray(2, "GateVgsLOV");

	// Assuming VREG forced at 14.5V
	GateVgsLOV.dSegmentStartValue [0] = 0.3; // LSS + 0.50
	GateVgsLOV.dSegmentStopValue [0] = 2.5; // LSS + 2.00
	GateVgsLOV.iSegmentLength [0] = 220; // 10 mV per point

	GateVgsLOV.dSegmentStartValue [1] = 2.5;
	GateVgsLOV.dSegmentStopValue [1] = 0.3;
	GateVgsLOV.iSegmentLength [1] = 220; 
	
	GateVgsLOV.CreateAWG();

	mpuawgloader(MPU_MPU_GP, GateVgsLOV.cAwgName, MPU_FV_LO_CHAN, MPU_40V_4A, GateVgsLOV.dAWGArray, GateVgsLOV.iTotalNumPts , NULL );

	//Logic terminal overvoltage warning	VLOV	Input rising on HA, LA, HB, LB, HC, LC or DIAG.			6.3		-	9	V
	LogicOV.InitArray(2, "LogicOV");

	LogicOV.dSegmentStartValue [0] = 6.2; 
	LogicOV.dSegmentStopValue [0] = 9.1; 
	LogicOV.iSegmentLength [0] = 145; // 20 mV per point

	LogicOV.dSegmentStartValue [1] = 9.1;
	LogicOV.dSegmentStopValue [1] = 6.2;
	LogicOV.iSegmentLength [1] = 145; 

	LogicOV.CreateAWG();

	apu12awgloader(HA_APU_GP,	LogicOV.cAwgName, APU12_FV, APU12_10V, APU12_100MA, LogicOV.dAWGArray, LogicOV.iTotalNumPts, NULL );
	apu12awgloader(HB_APU_GP,	LogicOV.cAwgName, APU12_FV, APU12_10V, APU12_100MA, LogicOV.dAWGArray, LogicOV.iTotalNumPts, NULL );
	apu12awgloader(HC_APU_GP,	LogicOV.cAwgName, APU12_FV, APU12_10V, APU12_100MA, LogicOV.dAWGArray, LogicOV.iTotalNumPts, NULL );
	apu12awgloader(LA_APU_GP,	LogicOV.cAwgName, APU12_FV, APU12_10V, APU12_100MA, LogicOV.dAWGArray, LogicOV.iTotalNumPts, NULL );
	apu12awgloader(LB_APU_GP,	LogicOV.cAwgName, APU12_FV, APU12_10V, APU12_100MA, LogicOV.dAWGArray, LogicOV.iTotalNumPts, NULL );
	apu12awgloader(LC_APU_GP,	LogicOV.cAwgName, APU12_FV, APU12_10V, APU12_100MA, LogicOV.dAWGArray, LogicOV.iTotalNumPts, NULL );
	apu12awgloader(ENABLE_APU_GP,LogicOV.cAwgName, APU12_FV, APU12_10V, APU12_100MA, LogicOV.dAWGArray, LogicOV.iTotalNumPts, NULL );

	apu12awgloader(DIAG_APU_GP,	LogicOV.cAwgName, APU12_FV, APU12_30V, APU12_100MA, LogicOV.dAWGArray, LogicOV.iTotalNumPts, NULL );


	CxHighCurrentPulse.InitArray( 3, "CxHighCurrentPulse" );

	CxHighCurrentPulse.dSegmentStartValue[0] = 0.0;
	CxHighCurrentPulse.dSegmentStopValue[0] = 0.0;
	CxHighCurrentPulse.iSegmentLength[0] = 20;

	CxHighCurrentPulse.dSegmentStartValue[1] = -2.0;
	CxHighCurrentPulse.dSegmentStopValue[1] = -2.0;
	CxHighCurrentPulse.iSegmentLength[1] = 20;

	CxHighCurrentPulse.dSegmentStartValue[2] = 0.0;
	CxHighCurrentPulse.dSegmentStopValue[2] = 0.0;
	CxHighCurrentPulse.iSegmentLength[2] = 20;

	CxHighCurrentPulse.CreateAWG();

	mpuawgloader(MPU_MPU_GP, CxHighCurrentPulse.cAwgName, MPU_FI_HI_CHAN, MPU_10V_4A, CxHighCurrentPulse.dAWGArray, CxHighCurrentPulse.iTotalNumPts , NULL );

	// VDS OV Thresholds

	VDS_0p45V_LS.InitArray(1, VDS_0p45V_LS_AWG);
	VDS_1p00V_LS.InitArray(1, VDS_1p00V_LS_AWG);
	VDS_1p20V_LS.InitArray(1, VDS_1p20V_LS_AWG);
	VDS_2p10V_LS.InitArray(1, VDS_2p10V_LS_AWG);
	VDS_3p15V_LS.InitArray(1, VDS_3p15V_LS_AWG);
	VDS_0p45V_HS.InitArray(1, VDS_0p45V_HS_AWG);
	VDS_1p00V_HS.InitArray(1, VDS_1p00V_HS_AWG);
	VDS_1p20V_HS.InitArray(1, VDS_1p20V_HS_AWG);
	VDS_2p10V_HS.InitArray(1, VDS_2p10V_HS_AWG);
	VDS_3p15V_HS.InitArray(1, VDS_3p15V_HS_AWG);
	VDS_MaxThresh.InitArray(1, VDS_MaxThresh_AWG);

	VDS_0p45V_LS.dSegmentStartValue[0] = 0.2;
	VDS_0p45V_LS.dSegmentStopValue[0] = 0.7;
	VDS_0p45V_LS.iSegmentLength[0] = 500;

	VDS_1p00V_LS.dSegmentStartValue[0] = 0.75;
	VDS_1p00V_LS.dSegmentStopValue[0] = 1.25;
	VDS_1p00V_LS.iSegmentLength[0] = 500;

	VDS_1p20V_LS.dSegmentStartValue[0] = 0.95;
	VDS_1p20V_LS.dSegmentStopValue[0] = 1.45;
	VDS_1p20V_LS.iSegmentLength[0] = 500;

	VDS_2p10V_LS.dSegmentStartValue[0] = 1.85;
	VDS_2p10V_LS.dSegmentStopValue[0] = 2.35;
	VDS_2p10V_LS.iSegmentLength[0] = 500;

	VDS_3p15V_LS.dSegmentStartValue[0] = 2.9;
	VDS_3p15V_LS.dSegmentStopValue[0] = 3.4;
	VDS_3p15V_LS.iSegmentLength[0] = 500;

	VDS_0p45V_HS.dSegmentStartValue[0] = -0.2;
	VDS_0p45V_HS.dSegmentStopValue[0] = -0.7;
	VDS_0p45V_HS.iSegmentLength[0] = 500;

	VDS_1p00V_HS.dSegmentStartValue[0] = -0.75;
	VDS_1p00V_HS.dSegmentStopValue[0] = -1.25;
	VDS_1p00V_HS.iSegmentLength[0] = 500;

	VDS_1p20V_HS.dSegmentStartValue[0] = -0.95;
	VDS_1p20V_HS.dSegmentStopValue[0] = -1.45;
	VDS_1p20V_HS.iSegmentLength[0] = 500;

	VDS_2p10V_HS.dSegmentStartValue[0] = -1.85;
	VDS_2p10V_HS.dSegmentStopValue[0] = -2.35;
	VDS_2p10V_HS.iSegmentLength[0] = 500;

	VDS_3p15V_HS.dSegmentStartValue[0] = -2.9;
	VDS_3p15V_HS.dSegmentStopValue[0] = -3.4;
	VDS_3p15V_HS.iSegmentLength[0] = 500;

	VDS_MaxThresh.dSegmentStartValue[0] = -1.5;
	VDS_MaxThresh.dSegmentStopValue[0] = -2.0;
	VDS_MaxThresh.iSegmentLength[0] = 500;

	VDS_0p45V_LS.CreateAWG();
	VDS_1p00V_LS.CreateAWG();
	VDS_1p20V_LS.CreateAWG();
	VDS_2p10V_LS.CreateAWG();
	VDS_3p15V_LS.CreateAWG();
	VDS_0p45V_HS.CreateAWG();
	VDS_1p00V_HS.CreateAWG();
	VDS_1p20V_HS.CreateAWG();
	VDS_2p10V_HS.CreateAWG();
	VDS_3p15V_HS.CreateAWG();
	VDS_MaxThresh.CreateAWG();

	sp100awgloader(SPU_B_SPU_GP, VDS_0p45V_LS.cAwgName, SP_FV, SP_10V, SP_2MA, VDS_0p45V_LS.dAWGArray, VDS_0p45V_LS.iTotalNumPts, NULL );
	sp100awgloader(SPU_C_SPU_GP, VDS_0p45V_LS.cAwgName, SP_FV, SP_10V, SP_2MA, VDS_0p45V_LS.dAWGArray, VDS_0p45V_LS.iTotalNumPts, NULL );
	sp100awgloader(SPU_D_SPU_GP, VDS_0p45V_LS.cAwgName, SP_FV, SP_10V, SP_2MA, VDS_0p45V_LS.dAWGArray, VDS_0p45V_LS.iTotalNumPts, NULL );

	sp100awgloader(SPU_B_SPU_GP, VDS_1p00V_LS.cAwgName, SP_FV, SP_10V, SP_2MA, VDS_1p00V_LS.dAWGArray, VDS_1p00V_LS.iTotalNumPts, NULL );
	sp100awgloader(SPU_C_SPU_GP, VDS_1p00V_LS.cAwgName, SP_FV, SP_10V, SP_2MA, VDS_1p00V_LS.dAWGArray, VDS_1p00V_LS.iTotalNumPts, NULL );
	sp100awgloader(SPU_D_SPU_GP, VDS_1p00V_LS.cAwgName, SP_FV, SP_10V, SP_2MA, VDS_1p00V_LS.dAWGArray, VDS_1p00V_LS.iTotalNumPts, NULL );

	sp100awgloader(SPU_B_SPU_GP, VDS_1p20V_LS.cAwgName, SP_FV, SP_10V, SP_2MA, VDS_1p20V_LS.dAWGArray, VDS_1p20V_LS.iTotalNumPts, NULL );
	sp100awgloader(SPU_C_SPU_GP, VDS_1p20V_LS.cAwgName, SP_FV, SP_10V, SP_2MA, VDS_1p20V_LS.dAWGArray, VDS_1p20V_LS.iTotalNumPts, NULL );
	sp100awgloader(SPU_D_SPU_GP, VDS_1p20V_LS.cAwgName, SP_FV, SP_10V, SP_2MA, VDS_1p20V_LS.dAWGArray, VDS_1p20V_LS.iTotalNumPts, NULL );

	sp100awgloader(SPU_B_SPU_GP, VDS_2p10V_LS.cAwgName, SP_FV, SP_10V, SP_2MA, VDS_2p10V_LS.dAWGArray, VDS_2p10V_LS.iTotalNumPts, NULL );
	sp100awgloader(SPU_C_SPU_GP, VDS_2p10V_LS.cAwgName, SP_FV, SP_10V, SP_2MA, VDS_2p10V_LS.dAWGArray, VDS_2p10V_LS.iTotalNumPts, NULL );
	sp100awgloader(SPU_D_SPU_GP, VDS_2p10V_LS.cAwgName, SP_FV, SP_10V, SP_2MA, VDS_2p10V_LS.dAWGArray, VDS_2p10V_LS.iTotalNumPts, NULL );

	sp100awgloader(SPU_B_SPU_GP, VDS_3p15V_LS.cAwgName, SP_FV, SP_10V, SP_2MA, VDS_3p15V_LS.dAWGArray, VDS_3p15V_LS.iTotalNumPts, NULL );
	sp100awgloader(SPU_C_SPU_GP, VDS_3p15V_LS.cAwgName, SP_FV, SP_10V, SP_2MA, VDS_3p15V_LS.dAWGArray, VDS_3p15V_LS.iTotalNumPts, NULL );
	sp100awgloader(SPU_D_SPU_GP, VDS_3p15V_LS.cAwgName, SP_FV, SP_10V, SP_2MA, VDS_3p15V_LS.dAWGArray, VDS_3p15V_LS.iTotalNumPts, NULL );

	sp100awgloader(SPU_B_SPU_GP, VDS_0p45V_HS.cAwgName, SP_FV, SP_10V, SP_2MA, VDS_0p45V_HS.dAWGArray, VDS_0p45V_HS.iTotalNumPts, NULL );
	sp100awgloader(SPU_C_SPU_GP, VDS_0p45V_HS.cAwgName, SP_FV, SP_10V, SP_2MA, VDS_0p45V_HS.dAWGArray, VDS_0p45V_HS.iTotalNumPts, NULL );
	sp100awgloader(SPU_D_SPU_GP, VDS_0p45V_HS.cAwgName, SP_FV, SP_10V, SP_2MA, VDS_0p45V_HS.dAWGArray, VDS_0p45V_HS.iTotalNumPts, NULL );

	sp100awgloader(SPU_B_SPU_GP, VDS_1p00V_HS.cAwgName, SP_FV, SP_10V, SP_2MA, VDS_1p00V_HS.dAWGArray, VDS_1p00V_HS.iTotalNumPts, NULL );
	sp100awgloader(SPU_C_SPU_GP, VDS_1p00V_HS.cAwgName, SP_FV, SP_10V, SP_2MA, VDS_1p00V_HS.dAWGArray, VDS_1p00V_HS.iTotalNumPts, NULL );
	sp100awgloader(SPU_D_SPU_GP, VDS_1p00V_HS.cAwgName, SP_FV, SP_10V, SP_2MA, VDS_1p00V_HS.dAWGArray, VDS_1p00V_HS.iTotalNumPts, NULL );

	sp100awgloader(SPU_B_SPU_GP, VDS_1p20V_HS.cAwgName, SP_FV, SP_10V, SP_2MA, VDS_1p20V_HS.dAWGArray, VDS_1p20V_HS.iTotalNumPts, NULL );
	sp100awgloader(SPU_C_SPU_GP, VDS_1p20V_HS.cAwgName, SP_FV, SP_10V, SP_2MA, VDS_1p20V_HS.dAWGArray, VDS_1p20V_HS.iTotalNumPts, NULL );
	sp100awgloader(SPU_D_SPU_GP, VDS_1p20V_HS.cAwgName, SP_FV, SP_10V, SP_2MA, VDS_1p20V_HS.dAWGArray, VDS_1p20V_HS.iTotalNumPts, NULL );

	sp100awgloader(SPU_B_SPU_GP, VDS_2p10V_HS.cAwgName, SP_FV, SP_10V, SP_2MA, VDS_2p10V_HS.dAWGArray, VDS_2p10V_HS.iTotalNumPts, NULL );
	sp100awgloader(SPU_C_SPU_GP, VDS_2p10V_HS.cAwgName, SP_FV, SP_10V, SP_2MA, VDS_2p10V_HS.dAWGArray, VDS_2p10V_HS.iTotalNumPts, NULL );
	sp100awgloader(SPU_D_SPU_GP, VDS_2p10V_HS.cAwgName, SP_FV, SP_10V, SP_2MA, VDS_2p10V_HS.dAWGArray, VDS_2p10V_HS.iTotalNumPts, NULL );

	sp100awgloader(SPU_B_SPU_GP, VDS_3p15V_HS.cAwgName, SP_FV, SP_10V, SP_2MA, VDS_3p15V_HS.dAWGArray, VDS_3p15V_HS.iTotalNumPts, NULL );
	sp100awgloader(SPU_C_SPU_GP, VDS_3p15V_HS.cAwgName, SP_FV, SP_10V, SP_2MA, VDS_3p15V_HS.dAWGArray, VDS_3p15V_HS.iTotalNumPts, NULL );
	sp100awgloader(SPU_D_SPU_GP, VDS_3p15V_HS.cAwgName, SP_FV, SP_10V, SP_2MA, VDS_3p15V_HS.dAWGArray, VDS_3p15V_HS.iTotalNumPts, NULL );

	sp100awgloader(SPU_B_SPU_GP, VDS_MaxThresh.cAwgName, SP_FV, SP_10V, SP_2MA, VDS_MaxThresh.dAWGArray, VDS_MaxThresh.iTotalNumPts, NULL );
	sp100awgloader(SPU_C_SPU_GP, VDS_MaxThresh.cAwgName, SP_FV, SP_10V, SP_2MA, VDS_MaxThresh.dAWGArray, VDS_MaxThresh.iTotalNumPts, NULL );
	sp100awgloader(SPU_D_SPU_GP, VDS_MaxThresh.cAwgName, SP_FV, SP_10V, SP_2MA, VDS_MaxThresh.dAWGArray, VDS_MaxThresh.iTotalNumPts, NULL );


	////////////////////////////////////////////////
	// End of Tao's AWG generator class
	////////////////////////////////////////////////

	// For some reason the [0] position of these patterns is ignored at runtime, so steps [1] 
    // through [6] are the ones that are real ... but only for Utility Revision 2009; later
    // versions fixed this bug.
    // ---------------------------------------------------------------------------------------
     if( utilInfo.ev_version.version_number > 2009 )
     {
         unsigned char hcm_acp_12[7]	= { /*0x00,*/ 0x00, 0x00, 0x00, 0x03, 0x0C, 0x30};
         unsigned char hcm_acp_13[7]	= { /*0x00,*/ 0x00, 0x00, 0x00, 0x03, 0x0C, 0x30};
         unsigned char hcm_acp_14[7]	= { /*0x00,*/ 0x03, 0x0C, 0x30, 0x00, 0x00, 0x00};
         unsigned char hcm_acp_15_1[7]	= { /*0x00,*/ 0x03, 0x0C, 0x30, 0x00, 0x00, 0x00};
         unsigned char hcm_acp_15_2[7]	= { /*0x00,*/ 0xC0, 0xC0, 0xC0, 0x03, 0x0C, 0x30};

         hcmuxacploader( MPUH_0_HCM_GP, "PATTERN1ACP", hcm_acp_12,   6 );               // be sure to set the sequence-count correctly: > 2009 -- count = 6
         hcmuxacploader( MPUX_1_HCM_GP, "PATTERN1ACP", hcm_acp_13,	6 );
         hcmuxacploader( MPUH_2_HCM_GP, "PATTERN1ACP", hcm_acp_14,   6 );
         hcmuxacploader( MPUX_3_HCM_GP, "PATTERN1ACP", hcm_acp_15_1, 6 );

         hcmuxacploader( MPUH_0_HCM_GP, "PATTERN2ACP", hcm_acp_12,   6 );
         hcmuxacploader( MPUX_1_HCM_GP, "PATTERN2ACP", hcm_acp_13,	6 );
         hcmuxacploader( MPUH_2_HCM_GP, "PATTERN2ACP", hcm_acp_14,   6 );
         hcmuxacploader( MPUX_3_HCM_GP, "PATTERN2ACP", hcm_acp_15_2, 6 );
     }
     else
     {
         unsigned char hcm_acp_12[7]	= { 0x00, 0x00, 0x00, 0x00, 0x03, 0x0C, 0x30};
         unsigned char hcm_acp_13[7]	= { 0x00, 0x00, 0x00, 0x00, 0x03, 0x0C, 0x30};
         unsigned char hcm_acp_14[7]	= { 0x00, 0x03, 0x0C, 0x30, 0x00, 0x00, 0x00};
         unsigned char hcm_acp_15_1[7]	= { 0x00, 0x03, 0x0C, 0x30, 0x00, 0x00, 0x00};
         unsigned char hcm_acp_15_2[7]	= { 0x00, 0xC0, 0xC0, 0xC0, 0x03, 0x0C, 0x30};

/*		 unsigned char hcm_acp_12[13]   = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x00, 0x0C, 0x00, 0x30, 0x00};
         unsigned char hcm_acp_13[13]   = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x00, 0x0C, 0x00, 0x30, 0x00};
         unsigned char hcm_acp_14[13]   = { 0x00, 0x03, 0x00, 0x0C, 0x00, 0x30, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
         unsigned char hcm_acp_15_1[13] = { 0x00, 0x03, 0x00, 0x0C, 0x00, 0x30, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
         unsigned char hcm_acp_15_2[13] = { 0x00, 0xC0, 0x00, 0xC0, 0x00, 0xC0, 0x00, 0x03, 0x00, 0x0C, 0x00, 0x30, 0x00};
*/
         hcmuxacploader( MPUH_0_HCM_GP, "PATTERN1ACP", hcm_acp_12,   7/*13*/ );               // be sure to set the sequence-count correctly: <= 2009 -- count = 7
         hcmuxacploader( MPUX_1_HCM_GP, "PATTERN1ACP", hcm_acp_13,   7/*13*/ );
         hcmuxacploader( MPUH_2_HCM_GP, "PATTERN1ACP", hcm_acp_14,   7/*13*/ );
         hcmuxacploader( MPUX_3_HCM_GP, "PATTERN1ACP", hcm_acp_15_1, 7/*13*/ );

         hcmuxacploader( MPUH_0_HCM_GP, "PATTERN2ACP", hcm_acp_12,   7/*13*/ );
         hcmuxacploader( MPUX_1_HCM_GP, "PATTERN2ACP", hcm_acp_13,   7/*13*/ );
         hcmuxacploader( MPUH_2_HCM_GP, "PATTERN2ACP", hcm_acp_14,   7/*13*/ );
         hcmuxacploader( MPUX_3_HCM_GP, "PATTERN2ACP", hcm_acp_15_2, 7/*13*/ );
     }


	sp100awgloader( SPU_C_SPU_GP, RDSON_HCM_AWG1, SP_FI, SP_10V, SP_200MA, RDSON_HCM_AWG1_Data, (sizeof(RDSON_HCM_AWG1_Data)/sizeof(double)), &RDSON_HCM_AWG1_Regions );
	sp100awgloader( SPU_C_SPU_GP, RDSON_HCM_AWG2, SP_FI, SP_10V, SP_200MA, RDSON_HCM_AWG2_Data, (sizeof(RDSON_HCM_AWG2_Data)/sizeof(double)), &RDSON_HCM_AWG2_Regions );

	sp100awgloader( SPU_C_SPU_GP, RDSON_POS_AWG, SP_FI, SP_10V, SP_200MA, RDSON_POS_AWG_Data, (sizeof(RDSON_POS_AWG_Data)/sizeof(double)), &RDSON_POS_AWG_Regions );
	sp100awgloader( SPU_C_SPU_GP, RDSON_NEG_AWG, SP_FI, SP_10V, SP_200MA, RDSON_NEG_AWG_Data, (sizeof(RDSON_NEG_AWG_Data)/sizeof(double)), &RDSON_NEG_AWG_Regions );

	apu12awgloader( CSPINPUTS_DRIVE_GP, OL_OC_AWG, APU12_FV, APU12_10V, APU12_10MA, OL_OC_AWG_Data, (sizeof(OL_OC_AWG_Data)/sizeof(double)), &OL_OC_AWG_Regions );

	apu12awgloader( LSSA_APU_GP, LSSA_AWG, APU12_FV, APU12_10V, APU12_1MA, LSSA_AWG_Data, (sizeof(LSSA_AWG_Data)/sizeof(double)), &LSSA_AWG_Regions );
	apu12awgloader( LSSB_APU_GP, LSSB_AWG, APU12_FV, APU12_10V, APU12_1MA, LSSA_AWG_Data, (sizeof(LSSA_AWG_Data)/sizeof(double)), &LSSA_AWG_Regions );
	apu12awgloader( LSSC_APU_GP, LSSC_AWG, APU12_FV, APU12_10V, APU12_1MA, LSSA_AWG_Data, (sizeof(LSSA_AWG_Data)/sizeof(double)), &LSSA_AWG_Regions );

	sp100awgloader( SPU_C_SPU_GP, VBRG_6V_AWG, SP_FV, SP_30V, SP_100MA, VBRG_6V_AWG_Data, (sizeof(VBRG_6V_AWG_Data)/sizeof(double)), &VBRG_6V_AWG_Regions );
	sp100awgloader( SPU_C_SPU_GP, VBRG_7V_AWG, SP_FV, SP_30V, SP_100MA, VBRG_7V_AWG_Data, (sizeof(VBRG_7V_AWG_Data)/sizeof(double)), &VBRG_7V_AWG_Regions );
	sp100awgloader( SPU_C_SPU_GP, VBRG_8V_AWG, SP_FV, SP_30V, SP_100MA, VBRG_8V_AWG_Data, (sizeof(VBRG_8V_AWG_Data)/sizeof(double)), &VBRG_8V_AWG_Regions );
	sp100awgloader( SPU_C_SPU_GP, VBRG_9V_AWG, SP_FV, SP_30V, SP_100MA, VBRG_9V_AWG_Data, (sizeof(VBRG_9V_AWG_Data)/sizeof(double)), &VBRG_9V_AWG_Regions );

	//CSAmp Disconnect
	CSDis.InitArray(2, "CSDis_AWG");

	CSDis.dSegmentStartValue [0] = 1.6;		
	CSDis.dSegmentStopValue [0] = 3.0;		
	CSDis.iSegmentLength [0] = 140;			//10mV resolution

	CSDis.dSegmentStartValue [1] = 3.3;
	CSDis.dSegmentStopValue [1] = 2.0;
	CSDis.iSegmentLength [1] = 140; 

	CSDis.CreateAWG();

	apu12awgloader(CSPINPUTS_DRIVE_GP, CSDis.cAwgName, APU12_FV, APU12_10V, APU12_1MA, CSDis.dAWGArray, CSDis.iTotalNumPts, NULL );
	apu12awgloader(CSMINPUTS_DRIVE_GP, CSDis.cAwgName, APU12_FV, APU12_10V, APU12_1MA, CSDis.dAWGArray, CSDis.iTotalNumPts, NULL );

	//Gxy Cap Calibration
	GCap.InitArray(2, "GCap_AWG");

	GCap.dSegmentStartValue [0] = 100E-3;	//100uA
	GCap.dSegmentStopValue [0] = 100E-3;	//100uA
	GCap.iSegmentLength [0] = 99;

	GCap.dSegmentStartValue [1] = 0.0;
	GCap.dSegmentStopValue [1] = 0.0;
	GCap.iSegmentLength [1] = 2;	//this must be >1

	GCap.CreateAWG();

	apu12awgloader(GLXPINS_GP, GCap.cAwgName, APU12_FI, APU12_3p6V, APU12_100UA, GCap.dAWGArray, GCap.iTotalNumPts, NULL );
	apu12awgloader(GHXPINS_GP, GCap.cAwgName, APU12_FI, APU12_3p6V, APU12_100UA, GCap.dAWGArray, GCap.iTotalNumPts, NULL );


}

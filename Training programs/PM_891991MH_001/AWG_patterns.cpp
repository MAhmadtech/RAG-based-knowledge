#include	"includes.h"

void Load_seq()
{
	//char buff[500];

	/**********************************************- Load Master Clock Sequences -***************************************/

	mcumode(MCU_CH0,MCU_CLK,DIVIDER_100KHZ,0, MCU_TRIGNORMAL, 0.0 );			// Set channel 0 to 100KHz

	mcusequence(MCU_CH0,LOGIC_THRESH_SEQ, "%d ON", LOGIC_THRESH_PTS );
	mcusequence(MCU_CH0,LOGIC_LV_SEQ, "%d ON", (sizeof(LOGIC_THRESH_LV_Data)/sizeof(double)) );
	mcusequence(MCU_CH0,LOGIC_LV_HOT_SEQ, "%d ON", (sizeof(LOGIC_THRESH_LV_HOT_Data)/sizeof(double)) );
	mcusequence(MCU_CH0,LOGIC_LV_COLD_SEQ, "%d ON", (sizeof(LOGIC_THRESH_LV_COLD_Data)/sizeof(double)) );
	mcusequence(MCU_CH0,LOGIC_THRESH_WARN_SEQ, "%d ON", LOGIC_THRESH_WARN_PTS );
	mcusequence(MCU_CH0,LSS_OPEN_SEQ, "%d ON", LSS_OPEN_PTS );
	mcusequence(MCU_CH0,DIODE_I_SEQ, "%d ON", AWG_STEP_D );
	mcusequence(MCU_CH0,DIODE_V_SEQ, "%d ON", AWG_STEP_DV );
	mcusequence(MCU_CH0,RDSON_SEQ, "%d ON", RDSON_SEG_TOTAL );
	mcusequence(MCU_CH8,SENSE_DIFF_SEQ, "%d ON", SENSE_DIFF_PTS );	
	mcusequence(MCU_CH0,PHASE_MON_SEQ, "%d ON", (sizeof(PM_VPT100000_Data)/sizeof(double)) );
	mcusequence(MCU_CH0,STB_STG_SEQ, "%d ON", (sizeof(PHASE_STG_AWG_0V_Data)/sizeof(double)) );
	mcusequence(MCU_CH0,TSD_SEQ, "%d ON", (sizeof(TSD_AWG_Data)/sizeof(double)));
	mcusequence(MCU_CH0,VRG0_UV_SEQ, "%d ON", (sizeof(VRG0_UV_AWG_Data)/sizeof(double)));
	mcusequence(MCU_CH0,VRG1_UV_SEQ, "%d ON", (sizeof(VRG1_UV_AWG_Data)/sizeof(double)));
	mcusequence(MCU_CH0,VREG_OV_SEQ, "%d ON", (sizeof(VREG_OV_AWG_Data)/sizeof(double)));
	mcusequence(MCU_CH0,BOOT_UV_SEQ, "%d ON", (sizeof(BOOT_UV_AWG_Data)/sizeof(double)));
	mcusequence(MCU_CH0,BOOT_OV_SEQ, "%d ON", (sizeof(BOOT_OV_AWG_Data)/sizeof(double)));
	mcusequence(MCU_CH0,VBB_UV_SEQ, "%d ON", (sizeof(VBB_UV_AWG_Data)/sizeof(double)));
	mcusequence(MCU_CH0,VBB_OV_SEQ, "%d ON", (sizeof(VBB_OV_AWG_Data)/sizeof(double)));
	mcusequence(MCU_CH0,VBB_POR_SEQ, "%d ON", (sizeof(VBB_POR_AWG_Data)/sizeof(double)));
	mcusequence(MCU_CH0,GATEUV_SEQ, "%d ON", GATE_UV_PTS);
	mcusequence(MCU_CH0,OL_OFF_SEQ, "%d ON", (sizeof(OL_AWG_Data)/sizeof(double)));
	mcusequence(MCU_CH0,OL_ON_SEQ, "%d ON", (sizeof(OL_ON_AWG_Data)/sizeof(double)));
	mcusequence(MCU_CH0,VBRG_SEQ, "%d ON", (sizeof(VBRG_12V_Data)/sizeof(double)));
	mcusequence(MCU_CH0,VPP_SEQ, "499 OFF, 5 ON" );
	mcusequence(MCU_CH0,"SWA_ILim_SEQ", "%d ON", (sizeof(SWA_ILim_Data)/sizeof(double)));
	mcusequence(MCU_CH0, VREG_SEQ, "%d ON", (sizeof(VREG_LOAD_AWG_Data)/sizeof(double)));
	mcusequence(MCU_CH0, RDSON_HCM_SEQ, "200 OFF, %d ON", (sizeof(RDSON_HCM_AWG1_Data)/sizeof(double)));	//200 OFF to sync clocks
	mcusequence(MCU_CH1, RDSON_HCM_SEQ, "6 ON" );	//HCM clock
	mcusequence(MCU_CH0, SUP_SEQ, "%d ON", (sizeof(SUP_AWG_Data)/sizeof(double)) );
	mcusequence(MCU_CH0, SUP_WAKE_SEQ, "%d ON, 1000 OFF, %d ON", SUP_AWG_Regions.ptr[2].start, SUP_AWG_Regions.ptr[9].stop );	//1000 OFF to charge Vreg
	mcusequence(MCU_CH0, VDD3F_UV_Seq, "%d ON", (sizeof(VDD3F_UV_Data)/sizeof(double)));
	mcusequence(MCU_CH0, VDD3R_UV_Seq, "%d ON", (sizeof(VDD3R_UV_Data)/sizeof(double)));
	mcusequence(MCU_CH0, VDDUV_3V_Seq, "%d ON", (sizeof(VDDUV_3V_Data)/sizeof(double)));
	mcusequence(MCU_CH0, VDD5F_UV_Seq, "%d ON", (sizeof(VDD5F_UV_Data)/sizeof(double)));
	mcusequence(MCU_CH0, VDD5R_UV_Seq, "%d ON", (sizeof(VDD5R_UV_Data)/sizeof(double)));
	mcusequence(MCU_CH0, PHASE_PROP_VBB_LO_SEQ, "%d ON", (sizeof(SX_DELAY_AWG_RISE_VBBLO_AWG_Data)/sizeof(double)) );
	mcusequence(MCU_CH0, PHASE_PROP_VBB_HI_SEQ, "%d ON", (sizeof(SX_DELAY_AWG_RISE_VBBHI_AWG_Data)/sizeof(double)) );
	mcusequence(MCU_CH0, VGS_FLT_QUAL_TIME_SEQ, "%d ON", (sizeof(VGS_FAULT_QUAL_TIME_AWG_Data)/sizeof(double)) );
	// Old peak current tests
	mcusequence(MCU_CH0, "1p5k sequence", "1500 ON");
	// New peak current tests
	mcusequence(MCU_CH0, "PeakI_Analog_Seq", "%d ON", PEAKI_NUM_CAP_PTS);	// was 1500, trimmmed down to save test time
}
void Load_AWG()
{
	sp100awgloader( SPU0_MTX_VBRG_UP1_CA_GP, PM_VPT100000, SP_FV, SP_30V, SP_100MA, PM_VPT100000_Data, (sizeof(PM_VPT100000_Data)/sizeof(double)), &PM_VPT100000_Regions );
	sp100awgloader( SPU0_MTX_VBRG_UP1_CA_GP, PM_VPT010101,	SP_FV, SP_30V, SP_100MA, PM_VPT010101_Data, (sizeof(PM_VPT010101_Data)/sizeof(double)), &PM_VPT010101_Regions );
	sp100awgloader( SPU0_MTX_VBRG_UP1_CA_GP, PM_VPT101010,	SP_FV, SP_30V, SP_100MA, PM_VPT101010_Data, (sizeof(PM_VPT101010_Data)/sizeof(double)), &PM_VPT101010_Regions );	
	sp100awgloader( SPU0_MTX_VBRG_UP1_CA_GP, PM_VPT56, SP_FV, SP_30V, SP_100MA, PM_VPT56_Data, (sizeof(PM_VPT56_Data)/sizeof(double)), &PM_VPT56_Regions );
	sp100awgloader( SPU0_MTX_VBRG_UP1_CA_GP, PM_VPT8, SP_FV, SP_30V, SP_100MA, PM_VPT8_Data, (sizeof(PM_VPT8_Data)/sizeof(double)), &PM_VPT8_Regions );

	apu12awgloader( APU_I_LGC_GP, LOGIC_THRESH, APU12_FV, APU12_10V, APU12_1MA, LOGIC_THRESH_Data, (sizeof(LOGIC_THRESH_Data)/sizeof(double)), &LOGIC_THRESH_Regions ); 
	apu12awgloader( APU_I_LGC_GP, LOGIC_THRESH_5V, APU12_FV, APU12_10V, APU12_1MA, LOGIC_THRESH_5V_Data, (sizeof(LOGIC_THRESH_5V_Data)/sizeof(double)), &LOGIC_THRESH_5V_Regions ); 
	apu12awgloader( APU0_RESET_CS1O_GP, LOGIC_THRESH_LV, APU12_FV, APU12_10V, APU12_10MA, LOGIC_THRESH_LV_Data, (sizeof(LOGIC_THRESH_LV_Data)/sizeof(double)), &LOGIC_THRESH_LV_Regions ); 
	apu12awgloader( APU0_RESET_CS1O_GP, LOGIC_THRESH_LV_HOT, APU12_FV, APU12_10V, APU12_10MA, LOGIC_THRESH_LV_HOT_Data, (sizeof(LOGIC_THRESH_LV_HOT_Data)/sizeof(double)), &LOGIC_THRESH_LV_HOT_Regions );
	apu12awgloader( APU0_RESET_CS1O_GP, LOGIC_THRESH_LV_COLD, APU12_FV, APU12_10V, APU12_10MA, LOGIC_THRESH_LV_COLD_Data, (sizeof(LOGIC_THRESH_LV_COLD_Data)/sizeof(double)), &LOGIC_THRESH_LV_COLD_Regions );
	apu12awgloader( APU_I_LGC_50V_GP, LOGIC_THRESH_WARN, APU12_FV, APU12_30V, APU12_10MA, LOGIC_THRESH_WARN_Data, (sizeof(LOGIC_THRESH_WARN_Data)/sizeof(double)), &LOGIC_THRESH_WARN_Regions );
	apu12awgloader( APU9_DIAG_CS1P_GP, LOGIC_THRESH_WARN, APU12_FV, APU12_30V, APU12_10MA, LOGIC_THRESH_WARN_Data, (sizeof(LOGIC_THRESH_WARN_Data)/sizeof(double)), &LOGIC_THRESH_WARN_Regions );
	//apu12awgloader( APU9_DIAG_CS1P_GP, LOGIC_THRESH_WARN_DIAG, APU12_FV, APU12_30V, APU12_1MA, LOGIC_THRESH_WARN_DIAG_Data, (sizeof(LOGIC_THRESH_WARN_DIAG_Data)/sizeof(double)), &LOGIC_THRESH_WARN_DIAG_Regions );
	apu12awgloader( APU_LSSX_GP, LSS_OPEN, APU12_FV, APU12_10V, APU12_1MA, LSS_OPEN_Data, (sizeof(LSS_OPEN_Data)/sizeof(double)), &LSS_OPEN_Regions );
	
	sp100awgloader( SPU2_MTX_VREG_UP3_CC_GP, DIODE_R_I_AWG, SP_FI, SP_10V, SP_200MA, DIODE_R_I_AWG_Data, (sizeof(DIODE_R_I_AWG_Data)/sizeof(double)), &DIODE_R_I_AWG_Regions );
	sp100awgloader( SPU2_MTX_VREG_UP3_CC_GP, DIODE_LIM_V_AWG, SP_FV, SP_30V, SP_1A, DIODE_LIM_V_AWG_Data, (sizeof(DIODE_LIM_V_AWG_Data)/sizeof(double)), &DIODE_LIM_V_AWG_Regions );

	sp100awgloader( SPU2_MTX_VREG_UP3_CC_GP, "SWA_ILim", SP_FV, SP_10V, SP_2A, SWA_ILim_Data, (sizeof(SWA_ILim_Data)/sizeof(double)), &SWA_ILim_Regions );

	sp100awgloader( SPU2_MTX_VREG_UP3_CC_GP, RDSON_POS_AWG, SP_FI, SP_10V, SP_200MA, RDSON_POS_AWG_Data, (sizeof(RDSON_POS_AWG_Data)/sizeof(double)), &RDSON_POS_AWG_Regions );
	sp100awgloader( SPU2_MTX_VREG_UP3_CC_GP, RDSON_NEG_AWG, SP_FI, SP_10V, SP_200MA, RDSON_NEG_AWG_Data, (sizeof(RDSON_NEG_AWG_Data)/sizeof(double)), &RDSON_NEG_AWG_Regions );

	sp100awgloader( SPU2_MTX_VREG_UP3_CC_GP, PHASE_STG_AWG_0V, SP_FV, SP_10V, SP_20MA, PHASE_STG_AWG_0V_Data, (sizeof(PHASE_STG_AWG_0V_Data)/sizeof(double)), &PHASE_STG_AWG_0V_Regions );
	sp100awgloader( SPU2_MTX_VREG_UP3_CC_GP, PHASE_STG_AWG_N1V, SP_FV, SP_10V, SP_20MA, PHASE_STG_AWG_N1V_Data, (sizeof(PHASE_STG_AWG_N1V_Data)/sizeof(double)), &PHASE_STG_AWG_N1V_Regions );
	sp100awgloader( SPU2_MTX_VREG_UP3_CC_GP, PHASE_STG_AWG_N1P2V, SP_FV, SP_10V, SP_20MA, PHASE_STG_AWG_N1P2V_Data, (sizeof(PHASE_STG_AWG_N1P2V_Data)/sizeof(double)), &PHASE_STG_AWG_N1P2V_Regions );
	sp100awgloader( SPU2_MTX_VREG_UP3_CC_GP, PHASE_STG_AWG_N2p5V, SP_FV, SP_10V, SP_20MA, PHASE_STG_AWG_N2p5V_Data, (sizeof(PHASE_STG_AWG_N2p5V_Data)/sizeof(double)), &PHASE_STG_AWG_N2p5V_Regions );
	sp100awgloader( SPU2_MTX_VREG_UP3_CC_GP, PHASE_STG_AWG_N3V, SP_FV, SP_10V, SP_20MA, PHASE_STG_AWG_N3V_Data, (sizeof(PHASE_STG_AWG_N3V_Data)/sizeof(double)), &PHASE_STG_AWG_N3V_Regions );

	sp100awgloader( SPU0_MTX_VBRG_UP1_CA_GP, PHASE_STB_AWG_0V, SP_FV, SP_10V, SP_20MA, PHASE_STB_AWG_0V_Data, (sizeof(PHASE_STB_AWG_0V_Data)/sizeof(double)), &PHASE_STB_AWG_0V_Regions );
	sp100awgloader( SPU0_MTX_VBRG_UP1_CA_GP, PHASE_STB_AWG_1V, SP_FV, SP_10V, SP_20MA, PHASE_STB_AWG_1V_Data, (sizeof(PHASE_STB_AWG_1V_Data)/sizeof(double)), &PHASE_STB_AWG_1V_Regions );
	sp100awgloader( SPU0_MTX_VBRG_UP1_CA_GP, PHASE_STB_AWG_1P2V, SP_FV, SP_10V, SP_20MA, PHASE_STB_AWG_1P2V_Data, (sizeof(PHASE_STB_AWG_1P2V_Data)/sizeof(double)), &PHASE_STB_AWG_1P2V_Regions );
	sp100awgloader( SPU0_MTX_VBRG_UP1_CA_GP, PHASE_STB_AWG_3V, SP_FV, SP_10V, SP_20MA, PHASE_STB_AWG_3V_Data, (sizeof(PHASE_STB_AWG_3V_Data)/sizeof(double)), &PHASE_STB_AWG_3V_Regions );

	apu12awgloader( APU16_SAL_CS2P_GP, TSD_AWG, APU12_FV, APU12_3p6V, APU12_1MA, TSD_AWG_Data, (sizeof(TSD_AWG_Data)/sizeof(double)), &TSD_AWG_Regions );
	apu12awgloader( APU16_SAL_CS2P_GP, TWARN_AWG, APU12_FV, APU12_3p6V, APU12_1MA, TWARN_AWG_Data, (sizeof(TWARN_AWG_Data)/sizeof(double)), &TWARN_AWG_Regions );
	apu12awgloader( APU16_SAL_CS2P_GP, VDDUV_3V, APU12_FV, APU12_10V, APU12_200MA, VDDUV_3V_Data, (sizeof(VDDUV_3V_Data)/sizeof(double)), &VDDUV_3V_Regions );

	apu12awgloader( APU15_VREG_CP1_GP, VRG0_UV_AWG, APU12_FV, APU12_10V, APU12_100MA, VRG0_UV_AWG_Data, (sizeof(VRG0_UV_AWG_Data)/sizeof(double)), &VRG0_UV_AWG_Regions );
	apu12awgloader( APU15_VREG_CP1_GP, VRG1_UV_AWG, APU12_FV, APU12_10V, APU12_100MA, VRG1_UV_AWG_Data, (sizeof(VRG1_UV_AWG_Data)/sizeof(double)), &VRG1_UV_AWG_Regions );
	apu12awgloader( APU15_VREG_CP1_GP, VREG_OV_AWG, APU12_FV, APU12_30V, APU12_100MA, VREG_OV_AWG_Data, (sizeof(VREG_OV_AWG_Data)/sizeof(double)), &VREG_OV_AWG_Regions );

	sp100awgloader( SPU2_MTX_VREG_UP3_CC_GP, BOOT_UV_AWG, SP_FV, SP_30V, SP_100MA, BOOT_UV_AWG_Data, (sizeof(BOOT_UV_AWG_Data)/sizeof(double)), &BOOT_UV_AWG_Regions );
	sp100awgloader( SPU2_MTX_VREG_UP3_CC_GP, BOOT_OV_AWG, SP_FV, SP_30V, SP_100MA, BOOT_OV_AWG_Data, (sizeof(BOOT_OV_AWG_Data)/sizeof(double)), &BOOT_OV_AWG_Regions );

	sp100awgloader( SPU3_UP4_VBB_S1_GP, VBB_UV_AWG, SP_FV, SP_100V, SP_100MA, VBB_UV_AWG_Data, (sizeof(VBB_UV_AWG_Data)/sizeof(double)), &VBB_UV_AWG_Regions );
	sp100awgloader( SPU3_UP4_VBB_S1_GP, VBB_OV_AWG, SP_FV, SP_100V, SP_100MA, VBB_OV_AWG_Data, (sizeof(VBB_OV_AWG_Data)/sizeof(double)), &VBB_OV_AWG_Regions );
	sp100awgloader( SPU3_UP4_VBB_S1_GP, VBB_POR_AWG_RISE, SP_FV, SP_100V, SP_500MA, VBB_POR_AWG_RISE_Data, (sizeof(VBB_POR_AWG_RISE_Data)/sizeof(double)), &VBB_POR_AWG_RISE_Regions );
	sp100awgloader( SPU3_UP4_VBB_S1_GP, VBB_POR_AWG, SP_FV, SP_100V, SP_500MA, VBB_POR_AWG_Data, (sizeof(VBB_POR_AWG_Data)/sizeof(double)), &VBB_POR_AWG_Regions );

	sp100awgloader( SPU2_MTX_VREG_UP3_CC_GP, GATE_UV_AWG, SP_FV, SP_10V, SP_2A, GATE_UV_AWG_Data, (sizeof(GATE_UV_AWG_Data)/sizeof(double)), &GATE_UV_AWG_Regions );

	apu12awgloader( APU10_CA_SA_GP, OL_AWG, APU12_FV, APU12_10V, APU12_100MA, OL_AWG_Data, (sizeof(OL_AWG_Data)/sizeof(double)), &OL_AWG_Regions );
	apu12awgloader( APU22_CC_SC_GP, OL_AWG, APU12_FV, APU12_10V, APU12_100MA, OL_AWG_Data, (sizeof(OL_AWG_Data)/sizeof(double)), &OL_AWG_Regions );

	apu12awgloader( APU_CSxP_GP, OL_ON_AWG, APU12_FV, APU12_3p6V, APU12_1MA, OL_ON_AWG_Data, (sizeof(OL_ON_AWG_Data)/sizeof(double)), &OL_ON_AWG_Regions );

	apu12awgloader( APU_CSxP_GP, OC_AWG_90MV, APU12_FV, APU12_3p6V, APU12_1MA, OC_AWG_90MV_Data, (sizeof(OC_AWG_90MV_Data)/sizeof(double)), &OC_AWG_90MV_Regions );
	apu12awgloader( APU_CSxP_GP, OC_AWG_270MV, APU12_FV, APU12_3p6V, APU12_1MA, OC_AWG_270MV_Data, (sizeof(OC_AWG_270MV_Data)/sizeof(double)), &OC_AWG_270MV_Regions );
	apu12awgloader( APU_CSxP_GP, OC_AWG_480MV, APU12_FV, APU12_3p6V, APU12_1MA, OC_AWG_480MV_Data, (sizeof(OC_AWG_480MV_Data)/sizeof(double)), &OC_AWG_480MV_Regions );

	sp100awgloader( SPU0_MTX_VBRG_UP1_CA_GP, VBRG_7V, SP_FV, SP_100V, SP_100MA, VBRG_7V_Data, (sizeof(VBRG_7V_Data)/sizeof(double)), &VBRG_7V_Regions );
	sp100awgloader( SPU0_MTX_VBRG_UP1_CA_GP, VBRG_12V, SP_FV, SP_100V, SP_100MA, VBRG_12V_Data, (sizeof(VBRG_12V_Data)/sizeof(double)), &VBRG_12V_Regions );
	sp100awgloader( SPU0_MTX_VBRG_UP1_CA_GP, VBRG_28V, SP_FV, SP_100V, SP_100MA, VBRG_28V_Data, (sizeof(VBRG_28V_Data)/sizeof(double)), &VBRG_28V_Regions );

	sp100awgloader( SPU3_UP4_VBB_S1_GP, VREG_VBB_AWG, SP_FV, SP_100V, SP_500MA, VREG_VBB_AWG_Data, (sizeof(VREG_VBB_AWG_Data)/sizeof(double)), &VREG_VBB_AWG_Regions );
	sp100awgloader( SPU2_MTX_VREG_UP3_CC_GP, VREG_LOAD_AWG, SP_FI, SP_30V, SP_100MA, VREG_LOAD_AWG_Data, (sizeof(VREG_LOAD_AWG_Data)/sizeof(double)), &VREG_LOAD_AWG_Regions );

	UTILSTAT_STR                   utilInfo;

	utilstat( &utilInfo, sizeof(UTILSTAT_STR) );

	// For some reason the [0] position of these patterns is ignored at runtime, so steps [1] 
    // through [6] are the ones that are real ... but only for Utility Revision 2009; later
    // versions fixed this bug.
    // ---------------------------------------------------------------------------------------
     if( utilInfo.ev_version.version_number > 2009 )
     {
         unsigned char hcm_acp_12[7]   = { /*0x00,*/ 0x00, 0x00, 0x00, 0x03, 0x0C, 0x30};
         unsigned char hcm_acp_13_1[7] = { /*0x00,*/ 0x00, 0x00, 0x00, 0x03, 0x0C, 0x30};
         unsigned char hcm_acp_13_2[7] = { /*0x00,*/ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
         unsigned char hcm_acp_14[7]   = { /*0x00,*/ 0x03, 0x0C, 0x30, 0x00, 0x00, 0x00};
         unsigned char hcm_acp_15_1[7] = { /*0x00,*/ 0x03, 0x0C, 0x30, 0x00, 0x00, 0x00};
         unsigned char hcm_acp_15_2[7] = { /*0x00,*/ 0xC0, 0xC0, 0xC0, 0x03, 0x0C, 0x30};

         hcmuxacploader( MPUH_HCM0_GP, "PATTERN1ACP", hcm_acp_12,   6 );               // be sure to set the sequence-count correctly: > 2009 -- count = 6
         hcmuxacploader( MPU_HCM1_GP,  "PATTERN1ACP", hcm_acp_13_1, 6 );
         hcmuxacploader( MPUH_HCM2_GP, "PATTERN1ACP", hcm_acp_14,   6 );
         hcmuxacploader( MPU_HCM3_GP,  "PATTERN1ACP", hcm_acp_15_1, 6 );

         hcmuxacploader( MPUH_HCM0_GP, "PATTERN2ACP", hcm_acp_12,   6 );
         hcmuxacploader( MPU_HCM1_GP,  "PATTERN2ACP", hcm_acp_13_2, 6 );
         hcmuxacploader( MPUH_HCM2_GP, "PATTERN2ACP", hcm_acp_14,   6 );
         hcmuxacploader( MPU_HCM3_GP,  "PATTERN2ACP", hcm_acp_15_2, 6 );
     }
     else
     {
         unsigned char hcm_acp_12[7]   = { 0x00, 0x00, 0x00, 0x00, 0x03, 0x0C, 0x30};
         unsigned char hcm_acp_13_1[7] = { 0x00, 0x00, 0x00, 0x00, 0x03, 0x0C, 0x30};
         unsigned char hcm_acp_13_2[7] = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
         unsigned char hcm_acp_14[7]   = { 0x00, 0x03, 0x0C, 0x30, 0x00, 0x00, 0x00};
         unsigned char hcm_acp_15_1[7] = { 0x00, 0x03, 0x0C, 0x30, 0x00, 0x00, 0x00};
         unsigned char hcm_acp_15_2[7] = { 0x00, 0xC0, 0xC0, 0xC0, 0x03, 0x0C, 0x30};

         hcmuxacploader( MPUH_HCM0_GP, "PATTERN1ACP", hcm_acp_12,   7 );               // be sure to set the sequence-count correctly: <= 2009 -- count = 7
         hcmuxacploader( MPU_HCM1_GP,  "PATTERN1ACP", hcm_acp_13_1, 7 );
         hcmuxacploader( MPUH_HCM2_GP, "PATTERN1ACP", hcm_acp_14,   7 );
         hcmuxacploader( MPU_HCM3_GP,  "PATTERN1ACP", hcm_acp_15_1, 7 );

         hcmuxacploader( MPUH_HCM0_GP, "PATTERN2ACP", hcm_acp_12,   7 );
         hcmuxacploader( MPU_HCM1_GP,  "PATTERN2ACP", hcm_acp_13_2, 7 );
         hcmuxacploader( MPUH_HCM2_GP, "PATTERN2ACP", hcm_acp_14,   7 );
         hcmuxacploader( MPU_HCM3_GP,  "PATTERN2ACP", hcm_acp_15_2, 7 );
     }


	sp100awgloader( SPU2_MTX_VREG_UP3_CC_GP, RDSON_HCM_AWG1, SP_FI, SP_10V, SP_200MA, RDSON_HCM_AWG1_Data, (sizeof(RDSON_HCM_AWG1_Data)/sizeof(double)), &RDSON_HCM_AWG1_Regions );
	sp100awgloader( SPU2_MTX_VREG_UP3_CC_GP, RDSON_HCM_AWG2, SP_FI, SP_10V, SP_200MA, RDSON_HCM_AWG2_Data, (sizeof(RDSON_HCM_AWG2_Data)/sizeof(double)), &RDSON_HCM_AWG2_Regions );
	
	//note: these three lines reference the same AWG
	sp100awgloader( SPU3_UP4_VBB_S1_GP, SUP_AWG, SP_FV, SP_100V, SP_1MA, SUP_AWG_Data, (sizeof(SUP_AWG_Data)/sizeof(double)), &SUP_AWG_Regions );	//orig 
	sp100awgloader( SPU0_MTX_VBRG_UP1_CA_GP, SUP_AWG, SP_FV, SP_100V, SP_1MA, SUP_AWG_Data, (sizeof(SUP_AWG_Data)/sizeof(double)), &SUP_AWG_Regions ); //orig 
	//sp100awgloader( SPU3_UP4_VBB_S1_GP, SUP_AWG, SP_FV, SP_100V, SP_100MA, SUP_AWG_Data, (sizeof(SUP_AWG_Data)/sizeof(double)), &SUP_AWG_Regions );
	//sp100awgloader( SPU0_MTX_VBRG_UP1_CA_GP, SUP_AWG, SP_FV, SP_100V, SP_100MA, SUP_AWG_Data, (sizeof(SUP_AWG_Data)/sizeof(double)), &SUP_AWG_Regions );
	sp100awgloader( SPU3_UP4_VBB_S1_GP, SUP_WAKE_AWG, SP_FV, SP_100V, SP_100MA, SUP_AWG_Data, (sizeof(SUP_AWG_Data)/sizeof(double)), &SUP_AWG_Regions );


	sp100awgloader( SPU3_UP4_VBB_S1_GP, VDD3F_UV, SP_FV, SP_10V, SP_200MA, VDD3F_UV_Data, (sizeof(VDD3F_UV_Data)/sizeof(double)), &VDD3F_UV_Regions );
	sp100awgloader( SPU3_UP4_VBB_S1_GP, VDD3R_UV, SP_FV, SP_10V, SP_200MA, VDD3R_UV_Data, (sizeof(VDD3R_UV_Data)/sizeof(double)), &VDD3R_UV_Regions );

	sp100awgloader( SPU3_UP4_VBB_S1_GP, VDD3F_UV_COLD, SP_FV, SP_10V, SP_200MA, VDD3F_UV_COLD_Data, (sizeof(VDD3F_UV_COLD_Data)/sizeof(double)), &VDD3F_UV_COLD_Regions );
	sp100awgloader( SPU3_UP4_VBB_S1_GP, VDD3R_UV_COLD, SP_FV, SP_10V, SP_200MA, VDD3R_UV_COLD_Data, (sizeof(VDD3R_UV_COLD_Data)/sizeof(double)), &VDD3R_UV_COLD_Regions );
	
	sp100awgloader( SPU3_UP4_VBB_S1_GP, VDD3F_UV_HOT, SP_FV, SP_10V, SP_200MA, VDD3F_UV_HOT_Data, (sizeof(VDD3F_UV_HOT_Data)/sizeof(double)), &VDD3F_UV_HOT_Regions );
	sp100awgloader( SPU3_UP4_VBB_S1_GP, VDD3R_UV_HOT, SP_FV, SP_10V, SP_200MA, VDD3R_UV_HOT_Data, (sizeof(VDD3R_UV_HOT_Data)/sizeof(double)), &VDD3R_UV_HOT_Regions );

	sp100awgloader( SPU3_UP4_VBB_S1_GP, VDD5F_UV, SP_FV, SP_10V, SP_200MA, VDD5F_UV_Data, (sizeof(VDD5F_UV_Data)/sizeof(double)), &VDD5F_UV_Regions );
	sp100awgloader( SPU3_UP4_VBB_S1_GP, VDD5R_UV, SP_FV, SP_10V, SP_200MA, VDD5R_UV_Data, (sizeof(VDD5R_UV_Data)/sizeof(double)), &VDD5R_UV_Regions );

	
	sp100awgloader( SPU2_MTX_VREG_UP3_CC_GP, "PH_XT_8p9V_Rise", SP_DRV_16BIT, SP_30V, SP_100MA, PH_XT_8p9V_Rise_Data, (sizeof(PH_XT_8p9V_Rise_Data)/sizeof(double)), &PH_XT_8p9V_Rise_Regions );
	sp100awgloader( SPU2_MTX_VREG_UP3_CC_GP, "PH_XT_8p9V_Fall", SP_DRV_16BIT, SP_30V, SP_100MA, PH_XT_8p9V_Fall_Data, (sizeof(PH_XT_8p9V_Fall_Data)/sizeof(double)), &PH_XT_8p9V_Fall_Regions );
	sp100awgloader( SPU2_MTX_VREG_UP3_CC_GP, "PH_XT_8p5V_Rise", SP_DRV_16BIT, SP_30V, SP_100MA, PH_XT_8p5V_Rise_Data, (sizeof(PH_XT_8p5V_Rise_Data)/sizeof(double)), &PH_XT_8p5V_Rise_Regions );
	sp100awgloader( SPU2_MTX_VREG_UP3_CC_GP, "PH_XT_8p5V_Fall", SP_DRV_16BIT, SP_30V, SP_100MA, PH_XT_8p5V_Fall_Data, (sizeof(PH_XT_8p5V_Fall_Data)/sizeof(double)), &PH_XT_8p5V_Fall_Regions );
	sp100awgloader( SPU2_MTX_VREG_UP3_CC_GP, "PH_XT_8p0V_Rise", SP_DRV_16BIT, SP_30V, SP_100MA, PH_XT_8p0V_Rise_Data, (sizeof(PH_XT_8p0V_Rise_Data)/sizeof(double)), &PH_XT_8p0V_Rise_Regions );
	sp100awgloader( SPU2_MTX_VREG_UP3_CC_GP, "PH_XT_8p0V_Fall", SP_DRV_16BIT, SP_30V, SP_100MA, PH_XT_8p0V_Fall_Data, (sizeof(PH_XT_8p0V_Fall_Data)/sizeof(double)), &PH_XT_8p0V_Fall_Regions );
	sp100awgloader( SPU2_MTX_VREG_UP3_CC_GP, "PH_XT_7p5V_Rise", SP_DRV_16BIT, SP_30V, SP_100MA, PH_XT_7p5V_Rise_Data, (sizeof(PH_XT_7p5V_Rise_Data)/sizeof(double)), &PH_XT_7p5V_Rise_Regions );
	sp100awgloader( SPU2_MTX_VREG_UP3_CC_GP, "PH_XT_7p5V_Fall", SP_DRV_16BIT, SP_30V, SP_100MA, PH_XT_7p5V_Fall_Data, (sizeof(PH_XT_7p5V_Fall_Data)/sizeof(double)), &PH_XT_7p5V_Fall_Regions );
	sp100awgloader( SPU2_MTX_VREG_UP3_CC_GP, "PH_XT_7p0V_Rise", SP_DRV_16BIT, SP_30V, SP_100MA, PH_XT_7p0V_Rise_Data, (sizeof(PH_XT_7p0V_Rise_Data)/sizeof(double)), &PH_XT_7p0V_Rise_Regions );
	sp100awgloader( SPU2_MTX_VREG_UP3_CC_GP, "PH_XT_7p0V_Fall", SP_DRV_16BIT, SP_30V, SP_100MA, PH_XT_7p0V_Fall_Data, (sizeof(PH_XT_7p0V_Fall_Data)/sizeof(double)), &PH_XT_7p0V_Fall_Regions );
	sp100awgloader( SPU2_MTX_VREG_UP3_CC_GP, "PH_XT_6p5V_Rise", SP_DRV_16BIT, SP_30V, SP_100MA, PH_XT_6p5V_Rise_Data, (sizeof(PH_XT_6p5V_Rise_Data)/sizeof(double)), &PH_XT_6p5V_Rise_Regions );
	sp100awgloader( SPU2_MTX_VREG_UP3_CC_GP, "PH_XT_6p5V_Fall", SP_DRV_16BIT, SP_30V, SP_100MA, PH_XT_6p5V_Fall_Data, (sizeof(PH_XT_6p5V_Fall_Data)/sizeof(double)), &PH_XT_6p5V_Fall_Regions );
	sp100awgloader( SPU2_MTX_VREG_UP3_CC_GP, "PH_XT_6p0V_Rise", SP_DRV_16BIT, SP_30V, SP_100MA, PH_XT_6p0V_Rise_Data, (sizeof(PH_XT_6p0V_Rise_Data)/sizeof(double)), &PH_XT_6p0V_Rise_Regions );
	sp100awgloader( SPU2_MTX_VREG_UP3_CC_GP, "PH_XT_6p0V_Fall", SP_DRV_16BIT, SP_30V, SP_100MA, PH_XT_6p0V_Fall_Data, (sizeof(PH_XT_6p0V_Fall_Data)/sizeof(double)), &PH_XT_6p0V_Fall_Regions );
	sp100awgloader( SPU2_MTX_VREG_UP3_CC_GP, "PH_XT_5p5V_Rise", SP_DRV_16BIT, SP_30V, SP_100MA, PH_XT_5p5V_Rise_Data, (sizeof(PH_XT_5p5V_Rise_Data)/sizeof(double)), &PH_XT_5p5V_Rise_Regions );
	sp100awgloader( SPU2_MTX_VREG_UP3_CC_GP, "PH_XT_5p5V_Fall", SP_DRV_16BIT, SP_30V, SP_100MA, PH_XT_5p5V_Fall_Data, (sizeof(PH_XT_5p5V_Fall_Data)/sizeof(double)), &PH_XT_5p5V_Fall_Regions );
	sp100awgloader( SPU2_MTX_VREG_UP3_CC_GP, "PH_XT_5p0V_Rise", SP_DRV_16BIT, SP_30V, SP_100MA, PH_XT_5p0V_Rise_Data, (sizeof(PH_XT_5p0V_Rise_Data)/sizeof(double)), &PH_XT_5p0V_Rise_Regions );
	sp100awgloader( SPU2_MTX_VREG_UP3_CC_GP, "PH_XT_5p0V_Fall", SP_DRV_16BIT, SP_30V, SP_100MA, PH_XT_5p0V_Fall_Data, (sizeof(PH_XT_5p0V_Fall_Data)/sizeof(double)), &PH_XT_5p0V_Fall_Regions );
	sp100awgloader( SPU2_MTX_VREG_UP3_CC_GP, "PH_XT_4p5V_Rise", SP_DRV_16BIT, SP_30V, SP_100MA, PH_XT_4p5V_Rise_Data, (sizeof(PH_XT_4p5V_Rise_Data)/sizeof(double)), &PH_XT_4p5V_Rise_Regions );
	sp100awgloader( SPU2_MTX_VREG_UP3_CC_GP, "PH_XT_4p5V_Fall", SP_DRV_16BIT, SP_30V, SP_100MA, PH_XT_4p5V_Fall_Data, (sizeof(PH_XT_4p5V_Fall_Data)/sizeof(double)), &PH_XT_4p5V_Fall_Regions );

	// Phase prop delay tests
	sp100awgloader( SPU2_MTX_VREG_UP3_CC_GP, SX_DELAY_AWG_RISE_VBBLO_AWG, SP_DRV_18BIT, SP_30V, SP_1A, SX_DELAY_AWG_RISE_VBBLO_AWG_Data, (sizeof(SX_DELAY_AWG_RISE_VBBLO_AWG_Data)/sizeof(double)), &SX_DELAY_AWG_RISE_VBBLO_AWG_Regions );
	sp100awgloader( SPU2_MTX_VREG_UP3_CC_GP, SX_DELAY_AWG_FALL_VBBLO_AWG, SP_DRV_18BIT, SP_30V, SP_1A, SX_DELAY_AWG_FALL_VBBLO_AWG_Data, (sizeof(SX_DELAY_AWG_FALL_VBBLO_AWG_Data)/sizeof(double)), &SX_DELAY_AWG_FALL_VBBLO_AWG_Regions );

	sp100awgloader( SPU2_MTX_VREG_UP3_CC_GP, SX_DELAY_AWG_RISE_VBBHI_AWG, SP_DRV_18BIT, SP_30V, SP_1A, SX_DELAY_AWG_RISE_VBBHI_AWG_Data, (sizeof(SX_DELAY_AWG_RISE_VBBHI_AWG_Data)/sizeof(double)), &SX_DELAY_AWG_RISE_VBBHI_AWG_Regions );
	sp100awgloader( SPU2_MTX_VREG_UP3_CC_GP, SX_DELAY_AWG_FALL_VBBHI_AWG, SP_DRV_18BIT, SP_30V, SP_1A, SX_DELAY_AWG_FALL_VBBHI_AWG_Data, (sizeof(SX_DELAY_AWG_FALL_VBBHI_AWG_Data)/sizeof(double)), &SX_DELAY_AWG_FALL_VBBHI_AWG_Regions );

	apu12awgloader( APU_GLX_GP, VGS_FAULT_QUAL_TIME_AWG, APU12_FV, APU12_30V, APU12_100MA, VGS_FAULT_QUAL_TIME_AWG_Data, (sizeof(VGS_FAULT_QUAL_TIME_AWG_Data)/sizeof(double)), &VGS_FAULT_QUAL_TIME_AWG_Regions );
	apu12awgloader( APU_GHX_GP, VGS_FAULT_QUAL_TIME_AWG, APU12_FV, APU12_30V, APU12_100MA, VGS_FAULT_QUAL_TIME_AWG_Data, (sizeof(VGS_FAULT_QUAL_TIME_AWG_Data)/sizeof(double)), &VGS_FAULT_QUAL_TIME_AWG_Regions );

}

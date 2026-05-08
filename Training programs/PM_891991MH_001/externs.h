extern char			buff[];
extern int			which_plots[];

// EEPROM Global Variables
extern int			Offline;
extern int			Online;
extern int			Eagle_SN;
extern int			dut_sn;
extern int			AppsBoard_SN;
extern int			DibBoard_SN;
extern int			DutCard_SN;
extern int			ProbeCard_SN;
extern int			PostContinuity;
extern int			fuse_map[];
extern int			trim_state[];
extern int			disable_state[];
extern int			fuses_have_been_measured;
extern int			datalog_every_fuse;
extern int			TestModeEnabled;
extern int			faults[];
extern int			fuses[];
extern int			CPump_src_total;
extern int			SWA_TRIODE_AWG_total;
extern int          VBBOV_AWG_total;
extern double		V_TM;

extern bool			sync_trig;
extern bool			Power_Mode;
extern bool			Post_Cont;
extern bool			Post_Sup;
extern bool			Post_Scan;
extern double		OnTestCompletion_time;

extern double		delta_SHOVE[NUM_SITES][10];

//extern AllegroDriver_104	drv;				// Declare the handler driver class.
//extern AllegroDriver_106	drv;				// Declare the handler driver class.
extern AllegroDriver_115	drv;				// Declare the handler driver class.

#if defined DATACACHE_ENABLED
	extern cDataCache			tdc;
#endif


extern CAS			cas;
extern TEMPER		temperature;
extern HANDLER		Handler2Use;
extern TEST_FLOOR	location;
extern TESTLIMITS	limits;
extern PROBE_PASS	probe_pass;

extern EEPROM_INSTANT_STAT EEPROM_FT;
extern EEPROM_INSTANT_STAT EEPROM_PRB;
extern EEPROM_INSTANT_STAT EEPROM_UPIB;

extern PROBE_HARDWARE_OPTION PrbHardSelect;

extern unsigned long int payload[NUM_SITES];
//extern unsigned long int VIO_setting;

extern serial_data_struct		part_data[NUM_SITES];

extern SPU_to_PHASE_SLOPE_DATA_STRUCT	SPU_slope_cal_data[NUM_SITES][3];

extern double		Tocp[NUM_SITES][3];

extern int			dsc;

extern int			FSS_to_Boot[];

extern double		low_thresh [];		
extern double		hi_thresh [];		
extern double		fuse_thresh [];		
extern double		final_bandgap[NUM_SITES];

extern bool			gate_peakI_active[NUM_SITES];
extern bool			master_test_bypass;
extern bool			force_trim_pass;	

extern double		input_v[];
extern double		ghx_in_v[];
extern double		glx_in_v[];
extern double		phase_stbstg[];
extern double		phase_stbstgn[];
extern double		tsd[];
extern double		vreg_uv[];
extern double		ireg[];
extern double		vboot[];
extern double		iboot[];
extern double		vreg_ss[];
extern double		vbat_uv[];
extern double		vdrain[];
extern double		vdrain_vbb[];
extern double		source_rdson_awg[];
extern double		sink_rdson_awg[];
extern double		csp_ramp_lo_cm[];
extern double		csp_ramp_hi_cm[];
extern double		csp_ramp_zeroi[];
extern double		ref_ramp_3v[];
extern double		ref_ramp_5p5v[];
//3922
extern double	voncsp[]; //ama
extern double		input_v_max[];
extern double		input_v_tm[];

extern double		v5lineload		[];
extern double		v5_ocl			[];
extern double		vdd_uv			[];
extern double		v3_uv			[];
extern double		vboot_uv		[];
extern double		RDSon_pos		[];
//extern double		RDSON_SRC_AWG_Data		[];
extern double		RDSon_neg		[];
//extern double		RDSON_SNK_AWG_Data		[];
extern double		CPump_pos		[];
extern double		CPump_neg		[];
extern double		ocl				[];
extern double		Topoff_ILim		[];
extern double		Rdead_current	[];
extern double		Boot_manage_awg	[];
extern double		bemf_fall		[];
extern double		bemf_rise		[];
extern double		vbb_cap_ramp	[];
//
extern double		vbb_uv			[];

extern double	cs_gain_10x[NUM_SITES][3];
extern double	cs_offset_error_1p25V[NUM_SITES][3];
extern double	VOOS_offset_1p25V[NUM_SITES];

extern bool		stop_on_break;

extern int		SOF_state;

extern double	ibb_sleep_pre[NUM_SITES][5];
extern double	ibrg_sleep_pre[NUM_SITES][5];
extern double	ibb_wake_pre[NUM_SITES][5];
extern double	ibrg_wake_pre[NUM_SITES][5];
extern double	ivrg_wake_pre[NUM_SITES];

extern double	ibb_sleep_post[NUM_SITES][5];
extern double	ibrg_sleep_post[NUM_SITES][5];
extern double	ibb_wake_post[NUM_SITES][5];
extern double	ibrg_wake_post[NUM_SITES][5];
extern double	ivrg_wake_post[NUM_SITES];

extern RESULTS_STR	LSSx_pre[NUM_SITES*3];
extern RESULTS_STR	Sx_pre[NUM_SITES*3];

extern RESULTS_STR	LSSx_post[NUM_SITES*3];
extern RESULTS_STR	Sx_post[NUM_SITES*3];

extern RESULTS_STR	IDDq_Pre[NUM_SITES*10];
//Coach 05/17/18 Use for FOR_EACH_SITE
extern int APU_GHx_s1[3];
extern int APU_GHx_s2[3];
extern int APU_GHx_s3[3];
extern int APU_GHx_s4[3];
extern int APU_GLx_s1[3];
extern int APU_GLx_s2[3];
extern int APU_GLx_s3[3];
extern int APU_GLx_s4[3];

extern int spu_mtx_vreg[4];

//From 4918TTR for Outlier testing 8/28/2019
// Test Coverage Matrix extern.h
extern TEST_LOC_TEMP test_location_temp;
extern int	Test_Coverage_Matrix[NUM_TEST_BLOCKS][NUM_TEST_TEMP];

extern int TTR_GateUV_Run_FTH_only[NUM_TEST_TEMP];
extern int TTR_GateUV_PSQ[NUM_TEST_TEMP];
extern int TTR_UV_Run_PC_FTH[NUM_TEST_TEMP];
extern int TTR_UV_Short_AWGs[NUM_TEST_TEMP];
extern int TTR_GISLEW_Run_FTH_only[NUM_TEST_TEMP];
extern int TTR_GISLEW_PSQ[NUM_TEST_TEMP];
extern int TTR_OL_Run_PC_FTH[NUM_TEST_TEMP];
extern int TTR_OL_GoNoGo[NUM_TEST_TEMP];
extern int TTR_STB_STG_Run_PC_FTH[NUM_TEST_TEMP];
extern int TTR_STB_STG_Skip_datalog[NUM_TEST_TEMP];
extern int TTR_InlogicV_Run_PC_FTH[NUM_TEST_TEMP];
extern int TTR_InlogicV_skiplogs_FTH[NUM_TEST_TEMP];
extern int TTR_InlogicV_Short_AWGs[NUM_TEST_TEMP];
extern int TTR_BG_Trm_Skip_PR_FTC[NUM_TEST_TEMP];
extern int TTR_CSDC_PC_FTH[NUM_TEST_TEMP];

extern int TTR_sag[48];
extern int TTR_csamp[48];

extern double elapsedtime; 
extern int DUT_OPTION;

extern CONTACT_PIN_DATA	cont_pre_VBB[NUM_SITES];
extern CONTACT_PIN_DATA	cont_post_VBB[NUM_SITES];
extern CONTACT_PIN_DATA	cont_pre_VBRG[NUM_SITES];
extern CONTACT_PIN_DATA	cont_post_VBRG[NUM_SITES];
extern CONTACT_PIN_DATA	cont_pre_CA[NUM_SITES];
extern CONTACT_PIN_DATA	cont_post_CA[NUM_SITES];
extern CONTACT_PIN_DATA	cont_pre_CB[NUM_SITES];
extern CONTACT_PIN_DATA	cont_post_CB[NUM_SITES];
extern CONTACT_PIN_DATA	cont_pre_CC[NUM_SITES];
extern CONTACT_PIN_DATA	cont_post_CC[NUM_SITES];
extern CONTACT_PIN_DATA	cont_pre_CS1O[NUM_SITES];
extern CONTACT_PIN_DATA	cont_post_CS1O[NUM_SITES];
extern CONTACT_PIN_DATA	cont_pre_CS3O[NUM_SITES];
extern CONTACT_PIN_DATA	cont_post_CS3O[NUM_SITES];
extern CONTACT_PIN_DATA	cont_pre_CS1P[NUM_SITES];
extern CONTACT_PIN_DATA	cont_post_CS1P[NUM_SITES];
extern CONTACT_PIN_DATA	cont_pre_CP1[NUM_SITES];
extern CONTACT_PIN_DATA	cont_post_CP1[NUM_SITES];
extern CONTACT_PIN_DATA	cont_pre_CS3M[NUM_SITES];
extern CONTACT_PIN_DATA	cont_post_CS3M[NUM_SITES];
extern CONTACT_PIN_DATA	cont_pre_CS2M[NUM_SITES];
extern CONTACT_PIN_DATA	cont_post_CS2M[NUM_SITES];
extern CONTACT_PIN_DATA	cont_pre_CS3P[NUM_SITES];
extern CONTACT_PIN_DATA	cont_post_CS3P[NUM_SITES];
extern CONTACT_PIN_DATA	cont_pre_CS2O[NUM_SITES];
extern CONTACT_PIN_DATA	cont_post_CS2O[NUM_SITES];
extern CONTACT_PIN_DATA	cont_pre_CS2P[NUM_SITES];
extern CONTACT_PIN_DATA	cont_post_CS2P[NUM_SITES];
extern CONTACT_PIN_DATA	cont_pre_CS1M[NUM_SITES];
extern CONTACT_PIN_DATA	cont_post_CS1M[NUM_SITES];
extern CONTACT_PIN_DATA	cont_pre_CP2[NUM_SITES];
extern CONTACT_PIN_DATA	cont_post_CP2[NUM_SITES];
extern CONTACT_PIN_DATA	cont_pre_VOOS[NUM_SITES];
extern CONTACT_PIN_DATA	cont_post_VOOS[NUM_SITES];
extern CONTACT_PIN_DATA	cont_pre_GLA[NUM_SITES];
extern CONTACT_PIN_DATA	cont_post_GLA[NUM_SITES];
extern CONTACT_PIN_DATA	cont_pre_GHB[NUM_SITES];
extern CONTACT_PIN_DATA	cont_post_GHB[NUM_SITES];
extern CONTACT_PIN_DATA	cont_pre_GLC[NUM_SITES];
extern CONTACT_PIN_DATA	cont_post_GLC[NUM_SITES];
extern CONTACT_PIN_DATA	cont_pre_SA[NUM_SITES];
extern CONTACT_PIN_DATA	cont_post_SA[NUM_SITES];
extern CONTACT_PIN_DATA	cont_pre_LSSB[NUM_SITES];
extern CONTACT_PIN_DATA	cont_post_LSSB[NUM_SITES];
extern CONTACT_PIN_DATA	cont_pre_SC[NUM_SITES];
extern CONTACT_PIN_DATA	cont_post_SC[NUM_SITES];
extern CONTACT_PIN_DATA	cont_pre_GHA[NUM_SITES];
extern CONTACT_PIN_DATA	cont_post_GHA[NUM_SITES];
extern CONTACT_PIN_DATA	cont_pre_GLB[NUM_SITES];
extern CONTACT_PIN_DATA	cont_post_GLB[NUM_SITES];
extern CONTACT_PIN_DATA	cont_pre_GHC[NUM_SITES];
extern CONTACT_PIN_DATA	cont_post_GHC[NUM_SITES];
extern CONTACT_PIN_DATA	cont_pre_SB[NUM_SITES];
extern CONTACT_PIN_DATA	cont_post_SB[NUM_SITES];
extern CONTACT_PIN_DATA	cont_pre_LSSA[NUM_SITES];
extern CONTACT_PIN_DATA	cont_post_LSSA[NUM_SITES];
extern CONTACT_PIN_DATA	cont_pre_LSSC[NUM_SITES];
extern CONTACT_PIN_DATA	cont_post_LSSC[NUM_SITES];
extern CONTACT_PIN_DATA	cont_pre_Vreg[NUM_SITES];
extern CONTACT_PIN_DATA	cont_post_Vreg[NUM_SITES];
extern CONTACT_PIN_DATA	cont_pre_DIAG[NUM_SITES];
extern CONTACT_PIN_DATA	cont_post_DIAG[NUM_SITES];
extern CONTACT_PIN_DATA	cont_pre_STR[NUM_SITES];
extern CONTACT_PIN_DATA	cont_post_STR[NUM_SITES];
extern CONTACT_PIN_DATA	cont_pre_SCK[NUM_SITES];
extern CONTACT_PIN_DATA	cont_post_SCK[NUM_SITES];
extern CONTACT_PIN_DATA	cont_pre_SDI[NUM_SITES];
extern CONTACT_PIN_DATA	cont_post_SDI[NUM_SITES];
extern CONTACT_PIN_DATA	cont_pre_SDO[NUM_SITES];
extern CONTACT_PIN_DATA	cont_post_SDO[NUM_SITES];
extern CONTACT_PIN_DATA	cont_pre_EN[NUM_SITES];
extern CONTACT_PIN_DATA	cont_post_EN[NUM_SITES];
extern CONTACT_PIN_DATA	cont_pre_HA[NUM_SITES];
extern CONTACT_PIN_DATA	cont_post_HA[NUM_SITES];
extern CONTACT_PIN_DATA	cont_pre_LA[NUM_SITES];
extern CONTACT_PIN_DATA	cont_post_LA[NUM_SITES];
extern CONTACT_PIN_DATA	cont_pre_HB[NUM_SITES];
extern CONTACT_PIN_DATA	cont_post_HB[NUM_SITES];
extern CONTACT_PIN_DATA	cont_pre_LB[NUM_SITES];
extern CONTACT_PIN_DATA	cont_post_LB[NUM_SITES];
extern CONTACT_PIN_DATA	cont_pre_HC[NUM_SITES];
extern CONTACT_PIN_DATA	cont_post_HC[NUM_SITES];
extern CONTACT_PIN_DATA	cont_pre_LC[NUM_SITES];
extern CONTACT_PIN_DATA	cont_post_LC[NUM_SITES];
extern CONTACT_PIN_DATA	cont_pre_RESET[NUM_SITES];
extern CONTACT_PIN_DATA	cont_post_RESET[NUM_SITES];
extern CONTACT_PIN_DATA	cont_pre_SAL[NUM_SITES];
extern CONTACT_PIN_DATA	cont_post_SAL[NUM_SITES];
extern CONTACT_PIN_DATA	cont_pre_SBL[NUM_SITES];
extern CONTACT_PIN_DATA	cont_post_SBL[NUM_SITES];
extern CONTACT_PIN_DATA	cont_pre_SCL[NUM_SITES];
extern CONTACT_PIN_DATA	cont_post_SCL[NUM_SITES];
extern CONTACT_PIN_DATA pin_list[92];

extern double	OSC_internal_clk_period[NUM_SITES];

extern	RESULTS_STR step_val_BG[NUM_SITES]; 
extern	RESULTS_STR ave_step_BG[NUM_SITES]; 
extern	int q1,q2,q3,q4;
extern	double arr_BG [NUM_SITES][loopSiteRTM];
extern	double Shift_Site_BG;
extern	double Max_Site_BG;
extern	double Min_Site_BG;
extern	int iteration_BG[NUM_SITES];

extern	RESULTS_STR step_val_Ibias[NUM_SITES]; 
extern	RESULTS_STR ave_step_Ibias[NUM_SITES]; 
extern	double arr_Ibias[NUM_SITES][loopSiteRTM];
extern	double Shift_Site_Ibias;
extern	double Max_Site_Ibias;
extern	double Min_Site_Ibias;
extern	int iteration_Ibias[NUM_SITES];
extern	int r1,r2,r3,r4;

extern	RESULTS_STR step_val_Osc[NUM_SITES]; 
extern	RESULTS_STR ave_step_Osc[NUM_SITES]; 
extern	double arr_Osc[NUM_SITES][loopSiteRTM];
extern	double Shift_Site_Osc;
extern	double Max_Site_Osc;
extern	double Min_Site_Osc;
extern	int iteration_Osc[NUM_SITES];
extern	int t1,t2,t3,t4;

extern	RESULTS_STR step_val_TSD[NUM_SITES]; 
extern	RESULTS_STR ave_step_TSD[NUM_SITES]; 
extern	double arr_TSD [NUM_SITES][loopSiteRTM];
extern	double Shift_Site_TSD;
extern	double Max_Site_TSD;
extern	double Min_Site_TSD;
extern	int iteration_TSD[NUM_SITES];
extern	int u1,u2,u3,u4;

extern RESULTS_STR step_val_CS[NUM_SITES]; 
extern RESULTS_STR ave_step_CS[NUM_SITES]; 
extern double arr_CS [NUM_SITES][loopSiteRTM];
extern double Shift_Site_CS;
extern double Max_Site_CS;
extern double Min_Site_CS;
extern int iteration_CS[NUM_SITES];
extern int v1,v2,v3,v4;

//cpp TT global variables
extern RESULTS_STR		Overall_TestTime[NUM_SITES];

extern double				cpp_subtest_TT_results[20];
extern int					num_subtest_TTs;
extern void					boardcheck();

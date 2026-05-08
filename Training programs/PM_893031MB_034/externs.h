////extern AllegroDriver_110 drv;
extern AllegroDriver_111 drv;


extern MOAAB	mbits;

extern int			online;
extern int			Eagle_SN;
extern int			AppsBoard_SN;
extern int			DibBoard_SN;
extern int			DutCard_SN;
extern int			PostContinuity;

extern int			SOF_state;

//extern char			FTL_desc[17];

extern TEMPER		temperature;
extern TEST_FLOOR	location;
extern HANDLER		Handler2Use;
extern TESTLIMITS	limits;
extern PRODUCT		product;
extern PACKAGE		package;
extern PROBE_PASS	probepass;
extern CAS			cas_selected;

extern int			serialization;
extern int			serial_counter;
extern int			characterization;

extern BOOL			vbbmpu;

extern int			sitemap[NUM_SITES];

extern char	DutCard_SN_char[10];
extern int	DutCard_SN;

extern int			which_plots[];
extern char			*PlotDescription[];

enum PLOTS		{	IbbPlots	 = 0,
					SPD_wake_Plots,
					TsdPlots,
					VREF_Plots,
					UVLO_Plots,
					CPumpPlots,
					VBB_Comp_Plot,
					RdsOn_Plots,
					BEMF_Plots,
					OCL_Plots,
					OCP_Plots };

//Vds_mon.cpp, Rdson.cpp		
extern double	rdson_global[NUM_SITES][2][6];	//sites x (sink or source) x num_outputs

extern double	ocl_tmvds[32][NUM_SITES]; // 3 outputs x 5 oclsel levels x sites
extern double	ocl_dac[32][NUM_SITES]; 

//Charge pump
extern double			Vcp_forced_Vbb12[NUM_SITES];
extern double			Vcp_forced_Vbb7[NUM_SITES];
extern double			Vcp_forced_Vbb4[NUM_SITES];

extern int			OUTC_APU_map[NUM_SITES];
extern int			PWM_APU_map[NUM_SITES];
extern int			VBB1_APU_map[NUM_SITES];
extern int			VBB2_APU_map[NUM_SITES];
extern int			FF1_APU_map[NUM_SITES];		
extern int			FF2_APU_map[NUM_SITES];		
extern int			OUTB_APU_map[NUM_SITES];	
extern int			OUTA_APU_map[NUM_SITES];	
extern int			FG_APU_map[NUM_SITES];	
extern int			VCP_APU_map[NUM_SITES];	
extern int			LSS_APU_map[NUM_SITES];	
extern int			CP1_APU_map[NUM_SITES];	
extern int			CTAP_APU_map[NUM_SITES];	

extern int			SPU_A_map[NUM_SITES];		
extern int			SPU_B_map[NUM_SITES];		
extern int			QMS_A_map[NUM_SITES];		
extern int			QMS_B_map[NUM_SITES];		
extern int			MPU_map[NUM_SITES];	
extern int			Dchan_PWM_map[NUM_SITES];			
extern int			Dchan_OUTA_map[NUM_SITES];	
extern int			Dchan_RD_map[NUM_SITES];
extern int			Dchan_FF1_map[NUM_SITES];
extern int			Dchan_FF2_map[NUM_SITES];
extern int			Dchan_OUTB_map	[NUM_SITES];			
extern int			Dchan_OUTC_map	[NUM_SITES];			
extern int			Dchan_FG_map[NUM_SITES];				
extern int			Dchan_OutABuff_map	[NUM_SITES];			
extern int			Dchan_OutBBuff_map	[NUM_SITES];			
extern int			Dchan_OutCBuff_map	[NUM_SITES];				

extern int			mbits_mode;

extern int			test_count;

extern int			FA;
extern char			instructions[60];


extern unsigned long int		payload[NUM_SITES];
extern unsigned long int		EE_return_data[NUM_SITES];

extern EE_data			eeprom_data[NUM_SITES];
extern VREF_REGULATION	vrefregulation;
extern OUTPUT_TIMING	outputtiming;	

extern double		vds_global[NUM_SITES][3][6];
extern double		vref[NUM_SITES];
extern double		period_phz[NUM_SITES];
extern double		vref_20mA[NUM_SITES];

extern unsigned long int	CAS_to_program[];
extern unsigned int	scan_rev;

extern RESULTS_STR		tsd_v[NUM_SITES];
extern RESULTS_STR		BG_results[NUM_SITES];

extern double		outA_chk_pass[NUM_SITES];
extern double		outB_chk_pass[NUM_SITES];
extern double		outC_chk_pass[NUM_SITES];

extern double		M_pattern_pass_fail_AB[NUM_SITES];
extern double		M_pattern_pass_fail_BC[NUM_SITES];

// ATMU variables
extern int		atmu_counter;
extern class	ATMU		atmu;


extern long  bemf_test_time;
extern long  cp_test_time;
extern long  contact_test_time;
extern long  post_contact_test_time;
extern long  timing_test_time;
extern long  eeprom_check_test_time;
extern long  eeprom_program_test_time;
extern long  scan_test_time;
extern long  ocl_test_time;
extern long  rdson_test_time;
extern long  currents_test_time;
extern long  bandgap_test_time;
extern long  ibias_test_time;
extern long  pll_test_time;
extern long  tsd_test_time;
extern long  uvlo_test_time;
extern long  vbb_comps_test_time;
extern long  ocp_test_time;

extern RESULTS_STR	VBB_resistance[NUM_SITES],
					LSS_resistance[NUM_SITES];

extern RESULTS_STR	pre_contact_pos_lss1_vbb1_fvmi[NUM_SITES*2],
					pre_contact_pos_lss2_vbb2_fvmi[NUM_SITES*2],
					pre_contact_pos_out_fvmi[NUM_SITES*3],
					pre_contact_pos_even_fvmi[NUM_SITES*4],
					pre_contact_pos_odd_fvmi[NUM_SITES*3],
					pre_contact_pos_cp1_fvmi[NUM_SITES],

					pre_contact_neg_lss1_vbb1_fvmi[NUM_SITES*2],
					pre_contact_neg_lss2_vbb2_fvmi[NUM_SITES*2],
					pre_contact_neg_out_fvmi[NUM_SITES*3],
					pre_contact_neg_even_fvmi[NUM_SITES*4],
					pre_contact_neg_odd_fvmi[NUM_SITES*3],
					pre_contact_neg_cp1_fvmi[NUM_SITES],

					delta_contact_pos_lss1_vbb1_fvmi[NUM_SITES*2],
					delta_contact_pos_lss2_vbb2_fvmi[NUM_SITES*2],
					delta_contact_pos_out_fvmi[NUM_SITES*3],
					delta_contact_pos_even_fvmi[NUM_SITES*4],
					delta_contact_pos_odd_fvmi[NUM_SITES*3],
					delta_contact_pos_cp1_fvmi[NUM_SITES],

					delta_contact_neg_lss1_vbb1_fvmi[NUM_SITES*2],
					delta_contact_neg_lss2_vbb2_fvmi[NUM_SITES*2],
					delta_contact_neg_out_fvmi[NUM_SITES*3],
					delta_contact_neg_even_fvmi[NUM_SITES*4],
					delta_contact_neg_odd_fvmi[NUM_SITES*3],
					delta_contact_neg_cp1_fvmi[NUM_SITES];

extern LINEARITY_DATA linearity;

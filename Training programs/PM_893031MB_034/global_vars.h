
////AllegroDriver_110 drv(NUM_SITES);
AllegroDriver_111 drv(NUM_SITES);

MOAAB	mbits;

TEMPER		temperature;
TESTLIMITS	limits;
TEST_FLOOR	location;
HANDLER		Handler2Use;
PRODUCT		product;
PACKAGE		package;
PROBE_PASS	probepass;
CAS			cas_selected;

//char		FTL_desc[17];

int			SOF_state;
int			online;
int			Eagle_SN;
int			AppsBoard_SN;
int			DibBoard_SN;
int			DutCard_SN;

int			PostContinuity;

int			characterization;
int			serialization;
int			serial_counter;

BOOL		vbbmpu;

int			sitemap[NUM_SITES] = { 1,1,1,1 };

char	DutCard_SN_char[10];

int			which_plots[];

int	which_plots[NUM_PLOTS];

char *PlotDescription[] =	 {	"Ibb",
								"SPD Wake Threshold",
								"TSD",
								"VREF",
								"UVLO",
								"Charge Pump",
								"VBB Comparator",
								"RdsOn",
								"BEMF",
								"OCL",
								"OCP"
};
/* update NUM_PLOTS when adding plots options*/
//Vds_mon.cpp, Rdson.cpp
double	rdson_global[NUM_SITES][2][6];	//sites x (source or sink) x num_outputs

double	ocl_tmvds[32][NUM_SITES]; // 3 outputs x 5 oclsel levels x sites	
double	ocl_dac[32][NUM_SITES]; 

//Charge pump
double			Vcp_forced_Vbb12[NUM_SITES];
double			Vcp_forced_Vbb7[NUM_SITES];
double			Vcp_forced_Vbb4[NUM_SITES];

int			OUTC_APU_map[NUM_SITES]		= { S1_OUTC_APU,	S2_OUTC_APU,	S3_OUTC_APU,	S4_OUTC_APU };
int			PWM_APU_map[NUM_SITES]		= { S1_PWM_APU,		S2_PWM_APU,		S3_PWM_APU,		S4_PWM_APU };
int			VBB1_APU_map[NUM_SITES]		= { S1_VBB1_APU,	S2_VBB1_APU,	S3_VBB1_APU,	S4_VBB1_APU };
int			VBB2_APU_map[NUM_SITES]		= { S1_VBB2_APU,	S2_VBB2_APU,	S3_VBB2_APU,	S4_VBB2_APU };
int			CTAP_APU_map[NUM_SITES]		= { S1_CTAP_APU,	S2_CTAP_APU,	S3_CTAP_APU,	S4_CTAP_APU };
int			OUTB_APU_map[NUM_SITES]		= { S1_OUTB_APU,	S2_OUTB_APU,	S3_OUTB_APU,	S4_OUTB_APU };
int			OUTA_APU_map[NUM_SITES]		= { S1_OUTA_APU,	S2_OUTA_APU,	S3_OUTA_APU,	S4_OUTA_APU };
int			FG_APU_map[NUM_SITES]		= { S1_FG_APU,		S2_FG_APU,		S3_FG_APU,		S4_FG_APU };
int			VCP_APU_map[NUM_SITES]		= { S1_VCP_APU,		S2_VCP_APU,		S3_VCP_APU,		S4_VCP_APU };

int			LSS_APU_map[NUM_SITES]		= { S1_LSS1_APU,	S2_LSS1_APU,	S3_LSS1_APU,	S4_LSS1_APU };
int			FF1_APU_map[NUM_SITES]		= { S1_FF1_APU,		S2_FF1_APU,		S3_FF1_APU,		S4_FF1_APU };
int			FF2_APU_map[NUM_SITES]		= { S1_FF1_APU,		S2_FF1_APU,		S3_FF1_APU,		S4_FF1_APU };
int			CP1_APU_map[NUM_SITES]		= { S1_CP1_APU,		S2_CP1_APU,		S3_CP1_APU,		S4_CP1_APU };
int			PULLUP_APU_map[NUM_SITES]	= { S1_PULLUP_APU,	S2_PULLUP_APU,	S3_PULLUP_APU,	S4_PULLUP_APU };

int			SPU_A_map[NUM_SITES]			= { SPU0,			SPU2,			SPU36,			SPU38};
int			SPU_B_map[NUM_SITES]			= { SPU1,			SPU3,			SPU37,			SPU39 };
int			QMS_A_map[NUM_SITES]			= { QMS0,			QMS1,			QMS4,			QMS5 };
int			QMS_B_map[NUM_SITES]			= { QMS2,			QMS3,			QMS6,			QMS7 };

int			MPU_map[NUM_SITES]		= { MPU10,			MPU16,			MPU26,			MPU32 };

int			Dchan_SPD_map[NUM_SITES]	= {	1,	9,	17,	25	};
int			Dchan_OUTA_map[NUM_SITES]	= {	1,	9,	17,	25	};
int			Dchan_FF1_map[NUM_SITES]	= {	2,	10,	18,	26	};
int			Dchan_OUTB_map[NUM_SITES]	= {	0,	8,	16,	24	};
int			Dchan_OUTC_map[NUM_SITES]	= {	2,	10,	18,	26	};
int			Dchan_FG_map[NUM_SITES]		= {	3,	11,	19,	27	};

//5947 DC output buff defines
int			Dchan_OutABuff_map[NUM_SITES] = {6, 14, 22, 30 };
int			Dchan_OutBBuff_map[NUM_SITES] = {5,	13,	21,	29 };		// !!! SAME AS NFLT !! can't do dead time on B buffer~use OUTB direct
int			Dchan_OutCBuff_map[NUM_SITES] = {7, 15, 23, 31 };

int			mbits_mode;
int			FA;			   /////////Containment Dec 2024/////////////
int			test_count;

char		instructions[60];

unsigned long int	EE_return_data[NUM_SITES];
unsigned long int	payload[NUM_SITES];

EE_data	eeprom_data[NUM_SITES];
OUTPUT_TIMING	outputtiming;

double		vds_global[NUM_SITES][3][6];	//3,6
double		vref[NUM_SITES];
double		period_phz[NUM_SITES];
double		vref_20mA[NUM_SITES];

unsigned long int	CAS_to_program[] = {0,	153, 10516, 1039, 1052};	//note enum starts at position 1, so position 0 of this array is not used hense the '0'

unsigned int	scan_rev;

RESULTS_STR		tsd_v[NUM_SITES];
RESULTS_STR		BG_results[NUM_SITES];

double		outA_chk_pass[NUM_SITES] = {-1, -1, -1, -1};
double		outB_chk_pass[NUM_SITES] = {-1, -1, -1, -1};
double		outC_chk_pass[NUM_SITES] = {-1, -1, -1, -1};
double		M_pattern_pass_fail_AB[NUM_SITES];
double		M_pattern_pass_fail_BC[NUM_SITES];

// ATMU variables
int		atmu_counter;
class	ATMU		atmu;


long	bemf_test_time;
long	cp_test_time;
long	contact_test_time;
long	post_contact_test_time;
long	timing_test_time;
long	eeprom_check_test_time;
long	eeprom_program_test_time;
long	scan_test_time;
long	ocl_test_time;
long	rdson_test_time;
long	currents_test_time;
long	bandgap_test_time;
long	ibias_test_time;
long	pll_test_time;
long	tsd_test_time;
long	uvlo_test_time;
long	vbb_comps_test_time;
long	ocp_test_time;

RESULTS_STR			VBB_resistance[NUM_SITES],
					LSS_resistance[NUM_SITES];


RESULTS_STR			pre_contact_pos_lss1_vbb1_fvmi[NUM_SITES*2],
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



LINEARITY_DATA linearity = {0.0, 0.0, 99.0};

//-------------------------------------------- Auto Insertion Counter -----------------------------------------
	class cAIC objAIC;
//-------------------------------------------- Auto Insertion Counter -----------------------------------------

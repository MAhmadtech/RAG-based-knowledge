#include	"includes.h"

void ms_groupset()
{

	groupset( APU_CONT_ODD_GP,			"APU_CONT_ODD_GP",
										"APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d,\
										 APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d,\
										 APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d,\
										 APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d",
										//CS1O,		GLA,	GHB,	GLC,	CS3O,	CS1P,	SA,		LSSB,	CP1,	CS3M,	CS2M,	CS3P,	SC
										 APU0, 		APU3,	APU4,	APU7,	APU8,	APU9,	APU10,	APU13,	APU15,	APU18,	APU20,	APU21,	APU22,   
										 APU24, 	APU27,	APU28,	APU31,	APU32,	APU33,	APU34,	APU37,	APU39,	APU42,	APU44,	APU45,	APU46, 
										 APU48, 	APU51,	APU52,	APU55,	APU56,	APU57,	APU58,	APU61,	APU63,	APU66,	APU68,	APU69,	APU70, 
										 APU72, 	APU75,	APU76,	APU79,	APU80,	APU81,	APU82,	APU85,	APU87,	APU90,	APU92,	APU93,	APU94 );

	groupset( APU_CONT_EVEN_GP,			"APU_CONT_EVEN_GP",
										"APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d,\
										 APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d,\
										 APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d,\
										 APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d",
										//CS2O,		GHA,	GLB,	GHC,	SB,		LSSA,	LSSC,	CS2P,	CS1M,	CP2,	VOOS,	
										 APU1, 		APU2,	APU5,	APU6,	APU11,	APU12,	APU14,	APU16,	APU17,	APU19,	APU23,	   
										 APU25, 	APU26,	APU29,	APU30,	APU35,	APU36,	APU38,	APU40,	APU41,	APU43,	APU47,	 
										 APU49, 	APU50,	APU53,	APU54,	APU59,	APU60,	APU62,	APU64,	APU65,	APU67,	APU71,	 
										 APU73, 	APU74,	APU77,	APU78,	APU83,	APU84,	APU86,	APU88,	APU89,	APU91,	APU95	);

	groupset( APU_CONT_ALL_GP,			"APU_CONT_ALL_GP",
										"APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d,\
										 APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d,\
										 APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d,\
										 APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d",
										//CS1O,		GLA,	GHB,	GLC,	CS3O,	CS1P,	SA,		LSSB,	CP1,	CS3M,	CS2M,	CS3P,	SC		 CS2O,		GHA,	GLB,	GHC,	SB,		LSSA,	LSSC,	CS2P,	CS1M,	CP2,	VOOS,	
										 APU0, 		APU3,	APU4,	APU7,	APU8,	APU9,	APU10,	APU13,	APU15,	APU18,	APU20,	APU21,	APU22,   APU1, 		APU2,	APU5,	APU6,	APU11,	APU12,	APU14,	APU16,	APU17,	APU19,	APU23,	   
										 APU24, 	APU27,	APU28,	APU31,	APU32,	APU33,	APU34,	APU37,	APU39,	APU42,	APU44,	APU45,	APU46,	 APU25, 	APU26,	APU29,	APU30,	APU35,	APU36,	APU38,	APU40,	APU41,	APU43,	APU47,	 
										 APU48, 	APU51,	APU52,	APU55,	APU56,	APU57,	APU58,	APU61,	APU63,	APU66,	APU68,	APU69,	APU70,	 APU49, 	APU50,	APU53,	APU54,	APU59,	APU60,	APU62,	APU64,	APU65,	APU67,	APU71,	 
										 APU72, 	APU75,	APU76,	APU79,	APU80,	APU81,	APU82,	APU85,	APU87,	APU90,	APU92,	APU93,	APU94,	 APU73, 	APU74,	APU77,	APU78,	APU83,	APU84,	APU86,	APU88,	APU89,	APU91,	APU95	);

	groupset( APU_CONT_ALL_LV_GP,		"APU_CONT_ALL_LV_GP",
										"APU12_%d,  APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,\
										 APU12_%d,  APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,\
										 APU12_%d,  APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,\
										 APU12_%d,  APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d",
										//CS1O,		CS3O,		CS1P,		CS3M,		CS2M,		CS3P,		CS2O,		CS2P,		CS1M,		CP2,		VOOS,	
										 APU0, 		APU8,		APU9,		APU18,		APU20,		APU21,		APU1, 		APU16,		APU17,		APU19,		APU23,	   
										 APU24,		APU32,		APU33,		APU42,		APU44,		APU45,		APU25, 		APU40,		APU41,		APU43,		APU47,	 
										 APU48,		APU56,		APU57,		APU66,		APU68,		APU69,		APU49, 		APU64,		APU65,		APU67,		APU71,	 
										 APU72,		APU80,		APU81,		APU90,		APU92,		APU93,		APU73, 		APU88,		APU89,		APU91,		APU95	);
	groupset( APU_CONT_ALL_HV_GP,		"APU_CONT_ALL_HV_GP",
										"APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,\
										 APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,\
										 APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,\
										 APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d",
										//GLA,		GHB,		GLC,		SA,			LSSB,		SC			GHA,		GLB,		GHC,		SB,			LSSA,		LSSC,		
										 APU3,		APU4,		APU7,		APU10,		APU13,		APU22,		APU2,		APU5,		APU6,		APU11,		APU12,		APU14,		   
										 APU27,		APU28,		APU31,		APU34,		APU37,		APU46,		APU26,		APU29,		APU30,		APU35,		APU36,		APU38,		 
										 APU51,		APU52,		APU55,		APU58,		APU61,		APU70,		APU50,		APU53,		APU54,		APU59,		APU60,		APU62,		 
										 APU75,		APU76,		APU79,		APU82,		APU85,		APU94,		APU74,		APU77,		APU78,		APU83,		APU84,		APU86	);
	//////////////////////////////////////////////////////////////////////////////////////////
	//From 4918TTR for Outlier testing 8/28/2019
	groupset( APU_CONT_FLOAT_HV_GP,		"APU_CONT_FLOAT_HV_GP",
										"APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	\
										 APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	\
										 APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	\
										 APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d	",
										//RESET,	EN,			HA,			LA,			HB,			LB,			HC,			LC,	
										 APU0,		APU1, 		APU2,		APU3,		APU4,		APU5,		APU6,		APU7,
										 APU24,		APU25, 		APU26,		APU27,		APU28,		APU29,		APU30,		APU31,
										 APU48,		APU49, 		APU50,		APU51,		APU52,		APU53,		APU54,		APU55,
										 APU72,		APU73, 		APU74,		APU75,		APU76,		APU77,		APU78,		APU79		);

	groupset( APU_CONT_DIAG_HV_GP,		"APU_CONT_DIAG_HV_GP",
										"APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d",
										APU9,		APU33,		APU57,		APU81		);

	/////////////////////////////////////////////////////////////////////////////////////////

	groupset( SPU_CONT_EVEN_GP,	"SPU_CONT_EVEN_GP",	"SP100_%d, SP100_%d, \
													SP100_%d, SP100_%d, \
													SP100_%d, SP100_%d, \
													SP100_%d, SP100_%d",
													SPU0, SPU2,
													SPU8, SPU10, 
													SPU26, SPU30,
													SPU36, SPU38);

	groupset( SPU_CONT_ODD_GP,	"SPU_CONT_ODD_GP",			"SP100_%d, SP100_%d, SP100_%d, SP100_%d",	
															 SPU1,  SPU9,  SPU27,  SPU37);

	groupset( SPU_CONT_ALL_GP,	"SPU_CONT_ALL_GP",	"SP100_%d, SP100_%d, SP100_%d, \
													 SP100_%d, SP100_%d, SP100_%d, \
													 SP100_%d, SP100_%d, SP100_%d, \
													 SP100_%d, SP100_%d, SP100_%d",
										SPU0, SPU1, SPU2,
										SPU8, SPU9 , SPU10, 
										SPU26, SPU27, SPU30,
										SPU36, SPU37, SPU38);

	dpingroup("ALLPins", "DP0_DIAG, DP1_STR, DP2_SCK, DP3_SDI, DP4_SDO, DP5_EN, DP6_HA, DP7_LA, DP8_HB, DP9_LB, DP10_HC, DP11_LC, DP12_RST, DP13_GHX, DP14_GLX_SBL, DP15_CSAMP_SDO2");
	dpingroup("No_SxL", "DP0_DIAG, DP1_STR, DP2_SCK, DP3_SDI, DP4_SDO, DP5_EN, DP6_HA, DP7_LA, DP8_HB, DP9_LB, DP10_HC, DP11_LC, DP12_RST");
	dpingroup("OddPins", "DP1_STR, DP3_SDI, DP5_EN, DP7_LA, DP9_LB, DP11_LC, DP14_GLX_SBL");
	dpingroup("EvenPins", "DP0_DIAG, DP2_SCK, DP4_SDO, DP6_HA, DP8_HB, DP10_HC, DP12_RST, DP13_GHX, DP15_CSAMP_SDO2");
	
	dpingroup("SPIPins", "DP1_STR,DP2_SCK,DP3_SDI,DP4_SDO");
	
	dpingroup("ParallelPins", "DP5_EN,DP6_HA,DP7_LA,DP8_HB,DP9_LB,DP10_HC,DP11_LC,DP12_RST");
	
	dpingroup("IDDQPins", "DP1_STR,DP2_SCK,DP3_SDI,DP5_EN");

	dpingroup("FETDrvIn", "DP13_GHX, DP15_CSAMP_SDO2");		// HS LS inputs of 89500

	groupset( APU0_RESET_CS1O_GP,		"APU0_RESET_CS1O_GP",		"APU12_%d,APU12_%d,APU12_%d,APU12_%d",
										 APU0, APU24,APU48,APU72 ); 

	groupset( APU1_EN_CS2O_GP,			"APU1_EN_CS2O_GP",			"APU12_%d,APU12_%d,APU12_%d,APU12_%d",
										 APU1, APU25,APU49,APU73 );

	groupset( APU2_GHA_HA_GP,			"APU2_GHA_HA_GP",			"APU12_%d,APU12_%d,APU12_%d,APU12_%d",
										 APU2, APU26,APU50,APU74 );

	groupset( APU3_GLA_LA_GP,			"APU3_GLA_LA_GP" ,			"APU12_%d,APU12_%d,APU12_%d,APU12_%d",
										 APU3, APU27,APU51,APU75 ); 

	groupset( APU4_GHB_HB_GP,			"APU4_GHB_HB_GP" ,			"APU12_%d,APU12_%d,APU12_%d,APU12_%d",
										 APU4, APU28,APU52,APU76 );

	groupset( APU5_GLB_LB_GP,			"APU5_GLB_LB_GP" ,			"APU12_%d,APU12_%d,APU12_%d,APU12_%d",
										 APU5, APU29,APU53,APU77 );

	groupset( APU6_GHC_HC_GP,			"APU6_GHC_HC_GP" ,			"APU12_%d,APU12_%d,APU12_%d,APU12_%d",
										 APU6, APU30,APU54,APU78 );

	groupset( APU7_GLC_LC_GP,			"APU7_GLC_LC_GP" ,			"APU12_%d,APU12_%d,APU12_%d,APU12_%d",
										 APU7, APU31,APU55,APU79 );

	groupset( APU8_SBL_CS3O_GP,			"APU8_SBL_CS3O_GP" ,		"APU12_%d,APU12_%d,APU12_%d,APU12_%d",
										 APU8, APU32,APU56,APU80 );

	groupset( APU9_DIAG_CS1P_GP,		"APU9_DIAG_CS1P_GP" ,		"APU12_%d,APU12_%d,APU12_%d,APU12_%d",
										 APU9, APU33,APU57,APU81 );

	groupset( APU10_CA_SA_GP,			"APU10_CA_SA_GP" ,			"APU12_%d,APU12_%d,APU12_%d,APU12_%d",
										 APU10,APU34,APU58,APU82 ); 

	groupset( APU11_CB_SB_GP,			"APU11_CB_SB_GP" ,			"APU12_%d,APU12_%d,APU12_%d,APU12_%d",
										 APU11,APU35,APU59,APU83 ); 
		
	groupset( APU12_LSSA_EPAD_GP,		"APU12_LSSA_EPAD_GP" ,		"APU12_%d,APU12_%d,APU12_%d,APU12_%d",
										 APU12,APU36,APU60,APU84 );

	groupset( APU13_LSSB_AGND_GP,		"APU13_LSSB_AGND_GP" ,		"APU12_%d,APU12_%d,APU12_%d,APU12_%d",
										 APU13,APU37,APU61,APU85 );

	groupset( APU14_LSSC_GP,			"APU14_LSSC_GP" ,		"APU12_%d,APU12_%d,APU12_%d,APU12_%d",
										 APU14,APU38,APU62,APU86 );

	groupset( APU15_VREG_CP1_GP,		"APU15_VREG_CP1_GP" ,		"APU12_%d,APU12_%d,APU12_%d,APU12_%d",
										 APU15,APU39,APU63,APU87 );

	groupset( APU16_SAL_CS2P_GP,		"APU16_SAL_CS2P_GP" ,		"APU12_%d,APU12_%d,APU12_%d,APU12_%d",
										 APU16,APU40,APU64,APU88 );

	groupset( APU17_STR_CS1M_GP,		"APU17_STR_CS1M_GP" ,		"APU12_%d,APU12_%d,APU12_%d,APU12_%d",
										 APU17,APU41,APU65,APU89 );

	groupset( APU18_SCL_CS3M_GP,		"APU18_SCL_CS3M_GP" ,		"APU12_%d,APU12_%d,APU12_%d,APU12_%d",
										 APU18,APU42,APU66,APU90 );

	groupset( APU19_SCK_CP2_GP,			"APU19_SCK_CP2_GP" ,		"APU12_%d,APU12_%d,APU12_%d,APU12_%d",
										 APU19,APU43,APU67,APU91 );

	groupset( APU20_SDI_CS2M_GP,		"APU20_CSBP_AGND_GP" ,		"APU12_%d,APU12_%d,APU12_%d,APU12_%d",
										 APU20,APU44,APU68,APU92 );

	groupset( APU21_SDO_CS3P_GP,		"APU21_SDO_CS3P_GP" ,		"APU12_%d,APU12_%d,APU12_%d,APU12_%d",
										 APU21,APU45,APU69,APU93 );

	groupset( APU22_CC_SC_GP,			"APU22_CC_SC_GP" ,			"APU12_%d,APU12_%d,APU12_%d,APU12_%d",
										 APU22,APU46,APU70,APU94 );

	groupset( APU23_VBB_VOOS_GP,		"APU23_VBB_VOOS_GP" ,		"APU12_%d,APU12_%d,APU12_%d,APU12_%d",
										 APU23,APU47,APU71,APU95 ); 

	groupset( APU_I_LGC_50V_GP,			"APU_I_LGC_50V_GP",
										"APU12_%d,	APU12_%d,	APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d,	APU12_%d, \
										 APU12_%d,	APU12_%d,	APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d,	APU12_%d, \
										 APU12_%d,	APU12_%d,	APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d,	APU12_%d, \
										 APU12_%d,	APU12_%d,	APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d,	APU12_%d",
										//EN,		HA,			LA,			HB,		LB,			HC,		LC,			RESET
										APU1,		APU2,		APU3,		APU4,	APU5,		APU6,	APU7,		APU0,   
										APU25,		APU26,		APU27,		APU28,	APU29,		APU30,	APU31,		APU24, 
										APU49,		APU50,		APU51,		APU52,	APU53,		APU54,	APU55,		APU48, 
										APU73,		APU74,		APU75,		APU76,	APU77,		APU78,	APU79,		APU72 );

	groupset( APU_I_LGC_GP,				"APU_I_LGC_GP",
										"APU12_%d, APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,\
										 APU12_%d, APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,\
										 APU12_%d, APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,\
										 APU12_%d, APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d",
										//STR,		SCK,		SDI,		EN,			HA,			LA,			HB,			LB,			HC,			LC,			RESET
										 APU17, 	APU19,		APU20,		APU1,		APU2,		APU3,		APU4,		APU5,		APU6,		APU7,		APU0,   
										 APU41, 	APU43,		APU44,		APU25,		APU26,		APU27,		APU28,		APU29,		APU30,		APU31,		APU24, 
										 APU65, 	APU67,		APU68,		APU49,		APU50,		APU51,		APU52,		APU53,		APU54,		APU55,		APU48, 
										 APU89, 	APU91,		APU92,		APU73,		APU74,		APU75,		APU76,		APU77,		APU78,		APU79,		APU72 );

	groupset( APU_OUT_LGC_LKG_GP,		"APU_OUT_LGC_LKG_GP",
										"APU12_%d, APU12_%d,	\
										 APU12_%d, APU12_%d,	\
										 APU12_%d, APU12_%d,	\
										 APU12_%d, APU12_%d",	
										//SDO,		DIAG,				
										 APU21, 	APU9,			
										 APU45, 	APU33,			
										 APU69, 	APU57,			
										 APU93, 	APU81		 );

	groupset( APU_OUT_LGC_VOL_GP,		"APU_OUT_LGC_VOL_GP",
										"APU12_%d, APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	\
										 APU12_%d, APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	\
										 APU12_%d, APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	\
										 APU12_%d, APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d",	
										//SDO,		DIAG,		SAL,		SBL,		SCL,			
										 APU21, 	APU9,		APU16,		APU8,		APU18,		
										 APU45, 	APU33,		APU40,		APU32,		APU42,		
										 APU69, 	APU57,		APU64,		APU56,		APU66,		
										 APU93, 	APU81,		APU88,		APU80,		APU90 );

	groupset( APU_OUT_VOH_GP,			"APU_OUT_VOH_GP",
										"APU12_%d, APU12_%d,	APU12_%d,	APU12_%d,	\
										 APU12_%d, APU12_%d,	APU12_%d,	APU12_%d,	\
										 APU12_%d, APU12_%d,	APU12_%d,	APU12_%d,	\
										 APU12_%d, APU12_%d,	APU12_%d,	APU12_%d",	
										//SDO,		SAL,		SBL,		SCL,			
										 APU21,		APU16,		APU8,		APU18,		
										 APU45,		APU40,		APU32,		APU42,		
										 APU69,		APU64,		APU56,		APU66,		
										 APU93,		APU88,		APU80,		APU90 );

	groupset( APU_Sx_GP,				"APU_Sx_GP",
										"APU12_%d, APU12_%d,	APU12_%d,	\
										 APU12_%d, APU12_%d,	APU12_%d,	\
										 APU12_%d, APU12_%d,	APU12_%d,	\
										 APU12_%d, APU12_%d,	APU12_%d",	
										//SA,		SB,			SC,				
										 APU10,		APU11,		APU22,				
										 APU34,		APU35,		APU46,				
										 APU58,		APU59,		APU70,				
										 APU82,		APU83,		APU94		);

	groupset( APU_SxL_GP,			"APU_SxL_GP",
										"APU12_%d,	APU12_%d,	APU12_%d,	\
										 APU12_%d,	APU12_%d,	APU12_%d,	\
										 APU12_%d,	APU12_%d,	APU12_%d,	\
										 APU12_%d,	APU12_%d,	APU12_%d",	
										//SAL,		SBL,		SCL,			
										 APU16,		APU8,		APU18,		
										 APU40,		APU32,		APU42,		
										 APU64,		APU56,		APU66,		
										 APU88,		APU80,		APU90 );

	groupset( APU_LSSX_GP,				"APU_LSS_ABC_GP",
										"APU12_%d, APU12_%d, APU12_%d,\
										 APU12_%d, APU12_%d, APU12_%d,\
										 APU12_%d, APU12_%d, APU12_%d,\
										 APU12_%d, APU12_%d, APU12_%d",
						
										 APU12, APU13,  APU14,   
										 APU36, APU37, APU38, 
										 APU60, APU61, APU62, 
										 APU84, APU85, APU86);

	groupset( APU_GHX_GP,				"APU_GHX_GP	",	
										"APU12_%d, APU12_%d, APU12_%d,\
										 APU12_%d, APU12_%d, APU12_%d,\
										 APU12_%d, APU12_%d, APU12_%d,\
										 APU12_%d, APU12_%d, APU12_%d",

										  APU2,  APU4, APU6,
										  APU26, APU28, APU30,
										  APU50, APU52, APU54,
										  APU74, APU76, APU78 );
		

	groupset( APU_GLX_GP,	"APU_GLX_GP",						
												"APU12_%d, APU12_%d, APU12_%d,\
												 APU12_%d, APU12_%d, APU12_%d,\
												 APU12_%d, APU12_%d, APU12_%d,\
												 APU12_%d, APU12_%d, APU12_%d",
												
												 APU3, APU5, APU7,
												 APU27, APU29, APU31,
												 APU51, APU53, APU55,
												 APU75, APU77, APU79  
												 );
	
	//Coach 05/17/18 Use for FOR_EACH_SITE
	groupset( APU_GHX_GP_S1,	"APU_GHX_GP_S1	",	"APU12_%d, APU12_%d, APU12_%d",
												 APU2,  APU4, APU6
			);
	groupset( APU_GHX_GP_S2,	"APU_GHX_GP_S2	",	"APU12_%d, APU12_%d, APU12_%d",
											 APU26, APU28, APU30
			);
	groupset( APU_GHX_GP_S3,	"APU_GHX_GP_S3	",	"APU12_%d, APU12_%d, APU12_%d",
											 APU50, APU52, APU54
			);
	groupset( APU_GHX_GP_S4,	"APU_GHX_GP_S4	",	"APU12_%d, APU12_%d, APU12_%d",
											 APU74, APU76, APU78
			);
	groupset( APU_GLX_GP_S1,	"APU_GLX_GP_S1	",	"APU12_%d, APU12_%d, APU12_%d",
											 APU3, APU5, APU7
			);
	groupset( APU_GLX_GP_S2,	"APU_GLX_GP_S2	",	"APU12_%d, APU12_%d, APU12_%d",
											 APU27, APU29, APU31
			);
	groupset( APU_GLX_GP_S3,	"APU_GLX_GP_S3	",	"APU12_%d, APU12_%d, APU12_%d",
											 APU51, APU53, APU55
			);
	groupset( APU_GLX_GP_S4,	"APU_GLX_GP_S4	",	"APU12_%d, APU12_%d, APU12_%d",
											 APU75, APU77, APU79 
			);
	

	//end Coach


	groupset( APU_CSxM_GP,	"APU_CSxM_GP",	"APU12_%d, APU12_%d, APU12_%d,\
											 APU12_%d, APU12_%d, APU12_%d,\
											 APU12_%d, APU12_%d, APU12_%d,\
											 APU12_%d, APU12_%d, APU12_%d ",
											 APU17,  APU20, APU18,  // A,B, C 
											 APU41, APU44, APU42,  		  
											 APU65, APU68, APU66,  		  
											 APU89, APU92, APU90		  
											 );
	groupset( APU_CSxP_GP,	"APU_CSxP_GP",						
											"APU12_%d, APU12_%d, APU12_%d,\
											 APU12_%d, APU12_%d, APU12_%d,\
											 APU12_%d, APU12_%d, APU12_%d,\
											 APU12_%d, APU12_%d, APU12_%d ",
											
											 APU9,  APU16, APU21,  // A,B,C
											 APU33, APU40, APU45,  
											 APU57, APU64, APU69,  
											 APU81, APU88, APU93  
											 );
	groupset( APU_CSxO_GP,	"APU_CSxO_GP",						
											"APU12_%d, APU12_%d, APU12_%d,\
											 APU12_%d, APU12_%d, APU12_%d,\
											 APU12_%d, APU12_%d, APU12_%d,\
											 APU12_%d, APU12_%d, APU12_%d ",
											
											 APU0,  APU1, APU8,  // A,B,C
											 APU24, APU25, APU32,
											 APU48, APU49, APU56,
											 APU72, APU73, APU80
											 );

	groupset( APU_TEMP_SENSOR_GP,		"APU_TEMP_SENSOR_GP",
										"APU12_%d, APU12_%d,	\
										 APU12_%d, APU12_%d,	\
										 APU12_%d, APU12_%d,	\
										 APU12_%d, APU12_%d",	
										//top,		bottom,				
										 APU0, 		APU1,			
										 APU25, 	APU24,			
										 APU49, 	APU48,			
										 APU72, 	APU73 );

	groupset( MPU_GP,	"MPU_GP", "MPU%d, MPU%d, MPU%d, MPU%d",
											 MPU88,	MPU89, MPU90, MPU91);
	// SPU groups	
	groupset( SPU0_MTX_VBRG_UP1_CA_GP,	"SPU0_MTX_VBRG_UP1_CA_GP",			"SP100_%d, SP100_%d, SP100_%d, SP100_%d",	
									 SPU0,  SPU8,  SPU26,  SPU36);
	
	groupset( SPU1_UP2_CB_GP,	"SPU1_UP2_CB_GP",			"SP100_%d, SP100_%d, SP100_%d, SP100_%d",	
									 SPU1,  SPU9,  SPU27,  SPU37);

	groupset( SPU2_MTX_VREG_UP3_CC_GP,	"SPU2_MTX_VREG_UP3_CC_GP",			"SP100_%d, SP100_%d, SP100_%d, SP100_%d",	
									 SPU2,  SPU10,  SPU30,  SPU38);

	groupset( SPU3_UP4_VBB_S1_GP,		"SPU3_UP4_VBB_S1_GP",				"SP100_%d, SP100_%d, SP100_%d, SP100_%d",	
									 SPU3,  SPU11,  SPU31,  SPU39);

	groupset( SPU_CX_GP,			"SPU_CX_GP",	"SP100_%d, SP100_%d, SP100_%d, \
													 SP100_%d, SP100_%d, SP100_%d, \
													 SP100_%d, SP100_%d, SP100_%d, \
													 SP100_%d, SP100_%d, SP100_%d",
										SPU0, SPU1, SPU2,
										SPU8, SPU9 , SPU10, 
										SPU26, SPU27, SPU30,
										SPU36, SPU37, SPU38);

	groupset( SPU_MTX_GP,			"SPU_MTX_GP",	"SP100_%d, SP100_%d, \
													 SP100_%d, SP100_%d, \
													 SP100_%d, SP100_%d, \
													 SP100_%d, SP100_%d",
										SPU0, SPU2,
										SPU8, SPU10, 
										SPU26, SPU30,
										SPU36, SPU38);


	// matrix inputs  
	groupset( MTX_SPU0H_GP,	"MTX_SPU0H_GP",	"MATRES%d,	MATRES%d,	MATRES%d,	MATRES%d",
											 MTX0,		MTX4,		MTX8,		MTX12);

	groupset( MTX_SPU0L_GP,	"MTX_SPU0L_GP",	"MATRES%d,	MATRES%d,	MATRES%d,	MATRES%d",
											 MTX1,		MTX5,		MTX9,		MTX13);

	
	groupset( MTX_SPU2H_GP,	"MTX_SPU2H_GP",	"MATRES%d,	MATRES%d,	MATRES%d,	MATRES%d",
											 MTX2,		MTX6,		MTX10,		MTX14);

	groupset( MTX_SPU2L_GP,	"MTX_SPU2L_GP",	"MATRES%d,	MATRES%d,	MATRES%d,	MATRES%d",
											 MTX3,		MTX7,		MTX11,		MTX15);

	// matrix outputs
	groupset( MTX0_VREG_GP,				"MTX0_VREG_GP",				"MATCHAN%d,	MATCHAN%d,	MATCHAN%d,	MATCHAN%d",
										 MTX0,		MTX4,		MTX8,		MTX12);
	
	groupset( MTX1_VBRG_GP,				"MTX1_VBRG_GP",				"MATCHAN%d,	MATCHAN%d,	MATCHAN%d,	MATCHAN%d",
										 MTX1,		MTX5,		MTX9,		MTX13);

	
	groupset( MTX2_MPU88A_H_HCM_GP,		"MTX2_MPU88A_H_HCM_GP",		"MATCHAN%d,	MATCHAN%d,	MATCHAN%d,	MATCHAN%d",
										 MTX2,		MTX6,		MTX10,		MTX14);

	groupset( MTX3_MPU88A_L_DIF_HCM_GP,	"MTX3_MPU88A_L_DIF_HCM_GP",	"MATCHAN%d,	MATCHAN%d,	MATCHAN%d,	MATCHAN%d",
										 MTX3,		MTX7,		MTX11,		MTX15);

	// QMS groups
	groupset( QMS0_GP, "QMS0_DIAG_GP",	"QMS%d,	QMS%d,	QMS%d,	QMS%d",
										 QMS0,	QMS1,	QMS4,	QMS5);

	groupset( QMS2_GP, "QMS2_OPAMPS_GP","QMS%d,	QMS%d,	QMS%d,	QMS%d",
										 QMS2,	QMS3,	QMS6,	QMS7);

	groupset( QMSall_GP, "QMS0_BOTH_GP","QMS%d,	QMS%d,	QMS%d,	QMS%d,	QMS%d,	QMS%d,	QMS%d,	QMS%d",
										 QMS0,	QMS1,	QMS4,	QMS5,	QMS2,	QMS3,	QMS6,	QMS7);

	// QTMU groups
	groupset( QTMU_GP, "QTMU_GP",		"QTMU%d,	QTMU%d,	QTMU%d,	QTMU%d",
										 QTMU0,	QTMU1,	QTMU2,	QTMU3);


	// ******************************************************************************************************
	// *****************************               HCM groups            ************************************
	// ******************************************************************************************************

	//Without fb for HCM utilities
	groupset(MPUH_HCM0_GP, "MPUH to HCM0",  "HCMUX%d, HCMUX%d, HCMUX%d, HCMUX%d",	S1_HCM12, 
																					S2_HCM0, 
																					S3_HCM4, 
																					S4_HCM8);
		
	groupset(MPU_HCM1_GP, "MPU to HCM1",  "HCMUX%d, HCMUX%d, HCMUX%d, HCMUX%d",	S1_HCM13, 
																					S2_HCM1, 
																					S3_HCM5, 
																					S4_HCM9);

	groupset(MPUH_HCM2_GP, "MPUH to HCM2",  "HCMUX%d, HCMUX%d, HCMUX%d, HCMUX%d",	S1_HCM14, 
																					S2_HCM2, 
																					S3_HCM6, 
																					S4_HCM10);

	groupset(MPU_HCM3_GP, "MPU to HCM3",  "HCMUX%d, HCMUX%d, HCMUX%d, HCMUX%d",		S1_HCM15, 
																					S2_HCM3, 
																					S3_HCM7, 
																					S4_HCM11);


	//groupset( GPM_UP1_QMS_GP, "UP1 QMS", "GPR%d, GPR%d",
	//									GPM1_UP1_UP9_FLT_OR_QMS0H_QMS4H, GPM17_UP5_UP13_FLT_OR_QMS1H_QMS5H );
	//groupset( GPM_UP1_APU_GP, "UP1 APU", "GPR%d, GPR%d",
	//									GPM2_UP1_UP9_FLT_OR_APU10_APU58, GPM18_UP5_UP13_FLT_OR_APU34_APU82 );
	groupset( GPM_UP1_SPU_GP, "UP1 SPU", "GPR%d, GPR%d",
										GPM3_UP1_UP9_FLT_OR_SPU0H_SPU26H, GPM19_UP5_UP13_FLT_OR_SPU8H_SPU36H );

	//groupset( GPM_UP2_QMS_GP, "UP2 QMS", "GPR%d, GPR%d",
	//									GPM4_UP2_UP10_FLT_OR_QMS0H_QMS4H, GPM20_UP6_UP14_FLT_OR_QMS1H_QMS5H );
	//groupset( GPM_UP2_APU_GP, "UP2 APU", "GPR%d, GPR%d",
	//									GPM5_UP2_UP10_FLT_OR_APU11_APU59, GPM21_UP6_UP14_FLT_OR_APU35_APU83 );
	groupset( GPM_UP2_SPU_GP, "UP2 SPU", "GPR%d, GPR%d",
										GPM6_UP2_UP10_FLT_OR_SPU1H_SPU27H, GPM22_UP6_UP14_FLT_OR_SPU9H_SPU37H );
		
	//groupset( GPM_UP3_QMS_GP, "UP3 QMS", "GPR%d, GPR%d",
	//									GPM9_UP3_UP11_FLT_OR_QMS2H_QMS6H, GPM25_UP7_UP15_FLT_OR_QMS3H_QMS7H );
	//groupset( GPM_UP3_APU_GP, "UP3 APU", "GPR%d, GPR%d",
	//									GPM10_UP3_UP11_FLT_OR_APU22_APU70, GPM26_UP7_UP15_FLT_OR_APU46_APU94 );
	groupset( GPM_UP3_SPU_GP, "UP3 SPU", "GPR%d, GPR%d",
										GPM11_UP3_UP11_FLT_OR_SPU2H_SPU30H, GPM27_UP7_UP15_FLT_OR_SPU10H_SPU38H );	
	
	//groupset( GPM_UP4_QMS_GP, "UP4 QMS", "GPR%d, GPR%d",
	//									GPM12_UP4_UP12_FLT_OR_QMS2H_QMS6H, GPM28_UP8_UP16_FLT_OR_QMS3H_QMS7H );
	groupset( GPM_UP4_APU_GP, "UP4 APU", "GPR%d, GPR%d",
										GPM13_UP4_UP12_FLT_OR_APU23_APU71, GPM29_UP8_UP16_FLT_OR_APU47_APU95 );
	groupset( GPM_UP4_SPU_GP, "UP4 SPU", "GPR%d, GPR%d",
										GPM14_UP4_UP12_FLT_OR_SPU3H_SPU31H, GPM30_UP8_UP16_FLT_OR_SPU11H_SPU39H );		

	groupset( GPM_MPU_to_GND_or_DIFF_GP, "MPU GND or DIFF", "GPR%d, GPR%d",
										GPM31_MPU88AL_PGND_MPU88ALDIF, GPM32_MPU89BL_PGND_MPU89BLDIF );	

	groupset( GPK_SPU2_to_GND_or_DIFF_GP, "SPU2 GND or DIFF", "GPR%d, GPR%d",
										GPK25_SPU2L_GND_SPU2LDIF, GPK31_SPU10L_GND_SPU10LDIF );	

	groupset( GPK_QMS2_to_GND_or_DIFF_GP, "QMS2 GND or DIFF", "GPR%d, GPR%d",
										GPK24_QMS2L_GND_QMS2LDIF, GPK30_QMS3L_GND_QMS3LDIF );	

	groupset( GPK_QMS0_to_GND_or_DIFF_GP, "QMS0 GND or DIFF", "GPR%d, GPR%d",
										GPK21_QMS0L_GND_QMS0LDIF, GPK27_QMS1L_GND_QMS1LDIF );

	groupset( GPM_HCM13_to_H_only_or_H_and_L_GP, "MPU H or HL to HCM", "GPR%d, GPR%d",
										GPM7_HCM12_HCM13_MPU88H_OR_MPU88L, GPM15_HCM0_HCM1_MPU89H_OR_MPU89L );	
	
	groupset( GPM_HCM15_to_H_only_or_H_and_L_GP, "MPU H or HL to HCM", "GPR%d, GPR%d",
										GPM8_HCM14_HCM15_MPU88H_OR_MPU88L, GPM16_HCM2_HCM3_MPU89H_OR_MPU89L );	

	//Site groupings
	msGroupSite(MS_SITE1, "MPU88,  SP100_0-SP100_3, APU12_0-APU12_23,  QMS0, QMS2, QTMU0, MATCHAN0-MATCHAN3, MATRES0-MATRES3, HCMUX12-HCMUX15"); 

	msGroupSite(MS_SITE2, "MPU89, SP100_8-SP100_11, APU12_24-APU12_47, QMS1, QMS3, QTMU1, MATCHAN4-MATCHAN7, MATRES4-MATRES7, HCMUX0-HCMUX3");  

	msGroupSite(MS_SITE3, "MPU90, SP100_26-SP100_27,SP100_30-SP100_31, APU12_48-APU12_71, QMS4, QMS6, QTMU2, MATCHAN8-MATCHAN11, MATRES8-MATRES11, HCMUX4-HCMUX7");  

	msGroupSite(MS_SITE4, "MPU91, SP100_36-SP100_39, APU12_72-APU12_95, QMS5, QMS7, QTMU3, MATCHAN12-MATCHAN15, MATRES12-MATRES15, HCMUX8-HCMUX11");  
}	// end of ms_groupset()

/*void ms_groupset_dual()
{

	groupset( APU_CONT_ODD_GP,			"APU_CONT_ODD_GP",
										"APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d,\
										 APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d",
										//CS1O,		GLA,	GHB,	GLC,	CS3O,	CS1P,	SA,		LSSB,	CP1,	CS3M,	CS2M,	CS3P,	SC
										 APU0, 		APU3,	APU4,	APU7,	APU8,	APU9,	APU10,	APU13,	APU15,	APU18,	APU20,	APU21,	APU22,   
										 APU24, 	APU27,	APU28,	APU31,	APU32,	APU33,	APU34,	APU37,	APU39,	APU42,	APU44,	APU45,	APU46 );

	groupset( APU_CONT_EVEN_GP,			"APU_CONT_EVEN_GP",
										"APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d,\
										 APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d",
										//CS2O,		GHA,	GLB,	GHC,	SB,		LSSA,	LSSC,	CS2P,	CS1M,	CP2,	VOOS,	
										 APU1, 		APU2,	APU5,	APU6,	APU11,	APU12,	APU14,	APU16,	APU17,	APU19,	APU23,	   
										 APU25, 	APU26,	APU29,	APU30,	APU35,	APU36,	APU38,	APU40,	APU41,	APU43,	APU47	);

	groupset( APU_CONT_ALL_GP,			"APU_CONT_ALL_GP",
										"APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d,\
										 APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d",
										//CS1O,		GLA,	GHB,	GLC,	CS3O,	CS1P,	SA,		LSSB,	CP1,	CS3M,	CS2M,	CS3P,	SC		 CS2O,		GHA,	GLB,	GHC,	SB,		LSSA,	LSSC,	CS2P,	CS1M,	CP2,	VOOS,	
										 APU0, 		APU3,	APU4,	APU7,	APU8,	APU9,	APU10,	APU13,	APU15,	APU18,	APU20,	APU21,	APU22,   APU1, 		APU2,	APU5,	APU6,	APU11,	APU12,	APU14,	APU16,	APU17,	APU19,	APU23,	   
										 APU24, 	APU27,	APU28,	APU31,	APU32,	APU33,	APU34,	APU37,	APU39,	APU42,	APU44,	APU45,	APU46,	 APU25, 	APU26,	APU29,	APU30,	APU35,	APU36,	APU38,	APU40,	APU41,	APU43,	APU47	);

	groupset( APU_CONT_ALL_LV_GP,		"APU_CONT_ALL_LV_GP",
										"APU12_%d,  APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,\
										 APU12_%d,  APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d",
										//CS1O,		CS3O,		CS1P,		CP1,		CS3M,		CS2M,		CS3P,		CS2O,		CS2P,		CS1M,		CP2,		VOOS,	
										 APU0, 		APU8,		APU9,		APU15,		APU18,		APU20,		APU21,		APU1, 		APU16,		APU17,		APU19,		APU23,	   
										 APU24,		APU32,		APU33,		APU39,		APU42,		APU44,		APU45,		APU25, 		APU40,		APU41,		APU43,		APU47	);
	groupset( APU_CONT_ALL_HV_GP,		"APU_CONT_ALL_HV_GP",
										"APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,\
										 APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d",
										//GLA,		GHB,		GLC,		SA,			LSSB,		SC			GHA,		GLB,		GHC,		SB,			LSSA,		LSSC,		
										 APU3,		APU4,		APU7,		APU10,		APU13,		APU22,		APU2,		APU5,		APU6,		APU11,		APU12,		APU14,		   
										 APU27,		APU28,		APU31,		APU34,		APU37,		APU46,		APU26,		APU29,		APU30,		APU35,		APU36,		APU38	);
										
										
		
	groupset( SPU_CONT_EVEN_GP,	"SPU_CONT_EVEN_GP",	"SP100_%d, SP100_%d, \
													SP100_%d, SP100_%d",
													SPU0, SPU2,
													SPU8, SPU10);

	groupset( SPU_CONT_ODD_GP,	"SPU_CONT_ODD_GP",			"SP100_%d, SP100_%d",	
															 SPU1,  SPU9);

	groupset( SPU_CONT_ALL_GP,	"SPU_CONT_ALL_GP",	"SP100_%d, SP100_%d, SP100_%d, \
													 SP100_%d, SP100_%d, SP100_%d",
										SPU0, SPU1, SPU2,
										SPU8, SPU9 , SPU10);

	dpingroup("ALLPins", "DP0_DIAG, DP1_STR, DP2_SCK, DP3_SDI, DP4_SDO, DP5_EN, DP6_HA, DP7_LA, DP8_HB, DP9_LB, DP10_HC, DP11_LC, DP12_RST, DP13_GHX, DP14_GLX_SBL, DP15_CSAMP_SDO2");
	dpingroup("No_SxL", "DP0_DIAG, DP1_STR, DP2_SCK, DP3_SDI, DP4_SDO, DP5_EN, DP6_HA, DP7_LA, DP8_HB, DP9_LB, DP10_HC, DP11_LC, DP12_RST");
	dpingroup("OddPins", "DP1_STR, DP3_SDI, DP5_EN, DP7_LA, DP9_LB, DP11_LC, DP14_GLX_SBL");
	dpingroup("EvenPins", "DP0_DIAG, DP2_SCK, DP4_SDO, DP6_HA, DP8_HB, DP10_HC, DP12_RST, DP13_GHX, DP15_CSAMP_SDO2");
	
	dpingroup("SPIPins", "DP1_STR,DP2_SCK,DP3_SDI,DP4_SDO");
	
	dpingroup("ParallelPins", "DP5_EN,DP6_HA,DP7_LA,DP8_HB,DP9_LB,DP10_HC,DP11_LC,DP12_RST");
	
	dpingroup("IDDQPins", "DP1_STR,DP2_SCK,DP3_SDI,DP5_EN");

	groupset( APU0_RESET_CS1O_GP,		"APU0_RESET_CS1O_GP",		"APU12_%d,APU12_%d",
										 APU0, APU24 ); 

	groupset( APU1_EN_CS2O_GP,			"APU1_EN_CS2O_GP",			"APU12_%d,APU12_%d",
										 APU1, APU25 );

	groupset( APU2_GHA_HA_GP,			"APU2_GHA_HA_GP",			"APU12_%d,APU12_%d",
										 APU2, APU26 );

	groupset( APU3_GLA_LA_GP,			"APU3_GLA_LA_GP" ,			"APU12_%d,APU12_%d",
										 APU3, APU27 ); 

	groupset( APU4_GHB_HB_GP,			"APU4_GHB_HB_GP" ,			"APU12_%d,APU12_%d",
										 APU4, APU28 );

	groupset( APU5_GLB_LB_GP,			"APU5_GLB_LB_GP" ,			"APU12_%d,APU12_%d",
										 APU5, APU29 );

	groupset( APU6_GHC_HC_GP,			"APU6_GHC_HC_GP" ,			"APU12_%d,APU12_%d",
										 APU6, APU30 );

	groupset( APU7_GLC_LC_GP,			"APU7_GLC_LC_GP" ,			"APU12_%d,APU12_%d",
										 APU7, APU31 );

	groupset( APU8_SBL_CS3O_GP,			"APU8_SBL_CS3O_GP" ,		"APU12_%d,APU12_%d",
										 APU8, APU32 );

	groupset( APU9_DIAG_CS1P_GP,		"APU9_DIAG_CS1P_GP" ,		"APU12_%d,APU12_%d",
										 APU9, APU33 );

	groupset( APU10_CA_SA_GP,			"APU10_CA_SA_GP" ,			"APU12_%d,APU12_%d",
										 APU10,APU34 ); 

	groupset( APU11_CB_SB_GP,			"APU11_CB_SB_GP" ,			"APU12_%d,APU12_%d",
										 APU11,APU35 ); 
		
	groupset( APU12_LSSA_EPAD_GP,		"APU12_LSSA_EPAD_GP" ,		"APU12_%d,APU12_%d",
										 APU12,APU36 );

	groupset( APU13_LSSB_AGND_GP,		"APU13_LSSB_AGND_GP" ,		"APU12_%d,APU12_%d",
										 APU13,APU37);

	groupset( APU14_LSSC_GP,			"APU14_LSSC_GP" ,			"APU12_%d,APU12_%d",
										 APU14,APU38 );

	groupset( APU15_VREG_CP1_GP,		"APU15_VREG_CP1_GP" ,		"APU12_%d,APU12_%d",
										 APU15,APU39 );

	groupset( APU16_SAL_CS2P_GP,		"APU16_SAL_CS2P_GP" ,		"APU12_%d,APU12_%d",
										 APU16,APU40 );

	groupset( APU17_STR_CS1M_GP,		"APU17_STR_CS1M_GP" ,		"APU12_%d,APU12_%d",
										 APU17,APU41 );

	groupset( APU18_SCL_CS3M_GP,		"APU18_SCL_CS3M_GP" ,		"APU12_%d,APU12_%d",
										 APU18,APU42 );

	groupset( APU19_SCK_CP2_GP,			"APU19_SCK_CP2_GP" ,		"APU12_%d,APU12_%d",
										 APU19,APU43 );

	groupset( APU20_SDI_CS2M_GP,		"APU20_CSBP_AGND_GP" ,		"APU12_%d,APU12_%d",
										 APU20,APU44 );

	groupset( APU21_SDO_CS3P_GP,		"APU21_SDO_CS3P_GP" ,		"APU12_%d,APU12_%d",
										 APU21,APU45 );

	groupset( APU22_CC_SC_GP,			"APU22_CC_SC_GP" ,			"APU12_%d,APU12_%d",
										 APU22,APU46 );

	groupset( APU23_VBB_VOOS_GP,		"APU23_VBB_VOOS_GP" ,		"APU12_%d,APU12_%d",
										 APU23,APU47 ); 

	groupset( APU_I_LGC_50V_GP,			"APU_I_LGC_50V_GP",
										"APU12_%d,	APU12_%d,	APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d,	APU12_%d, \
										 APU12_%d,	APU12_%d,	APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d,	APU12_%d",
										//EN,		HA,			LA,			HB,		LB,			HC,		LC,			RESET
										APU1,		APU2,		APU3,		APU4,	APU5,		APU6,	APU7,		APU0,   
										APU25,		APU26,		APU27,		APU28,	APU29,		APU30,	APU31,		APU24 );

	groupset( APU_I_LGC_GP,				"APU_I_LGC_GP",
										"APU12_%d, APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,\
										 APU12_%d, APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d",
										//STR,		SCK,		SDI,		EN,			HA,			LA,			HB,			LB,			HC,			LC,			RESET
										 APU17, 	APU19,		APU20,		APU1,		APU2,		APU3,		APU4,		APU5,		APU6,		APU7,		APU0,   
										 APU41, 	APU43,		APU44,		APU25,		APU26,		APU27,		APU28,		APU29,		APU30,		APU31,		APU24 );

	groupset( APU_OUT_LGC_LKG_GP,		"APU_OUT_LGC_LKG_GP",
										"APU12_%d, APU12_%d,	\
										 APU12_%d, APU12_%d",	
										//SDO,		DIAG,				
										 APU21, 	APU9,			
										 APU45, 	APU33 );

	groupset( APU_OUT_LGC_VOL_GP,		"APU_OUT_LGC_VOL_GP",
										"APU12_%d, APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d,	\
										 APU12_%d, APU12_%d,	APU12_%d,	APU12_%d,	APU12_%d",	
										//SDO,		DIAG,		SAL,		SBL,		SCL,			
										 APU21, 	APU9,		APU16,		APU8,		APU18,		
										 APU45, 	APU33,		APU40,		APU32,		APU42);

	groupset( APU_OUT_VOH_GP,			"APU_OUT_VOH_GP",
										"APU12_%d, APU12_%d,	APU12_%d,	APU12_%d,	\
										 APU12_%d, APU12_%d,	APU12_%d,	APU12_%d",	
										//SDO,		SAL,		SBL,		SCL,			
										 APU21,		APU16,		APU8,		APU18,		
										 APU45,		APU40,		APU32,		APU42 );

	groupset( APU_Sx_GP,				"APU_Sx_GP",
										"APU12_%d, APU12_%d,	APU12_%d,	\
										 APU12_%d, APU12_%d,	APU12_%d",	
										//SA,		SB,			SC,				
										 APU10,		APU11,		APU22,				
										 APU34,		APU35,		APU46		);

	groupset( APU_SxL_GP,			"APU_SxL_GP",
										"APU12_%d,	APU12_%d,	APU12_%d,	\
										 APU12_%d,	APU12_%d,	APU12_%d",	
										//SAL,		SBL,		SCL,			
										 APU16,		APU8,		APU18,		
										 APU40,		APU32,		APU42);

	groupset( APU_LSSX_GP,				"APU_LSS_ABC_GP",
										"APU12_%d, APU12_%d, APU12_%d,\
										 APU12_%d, APU12_%d, APU12_%d",
						
										 APU12, APU13,  APU14,   
										 APU36, APU37, APU38);

	groupset( APU_GHX_GP,				"APU_GHX_GP	",	
										"APU12_%d, APU12_%d, APU12_%d,\
										 APU12_%d, APU12_%d, APU12_%d",

										  APU2,  APU4, APU6,
										  APU26, APU28, APU30);
		

	groupset( APU_GLX_GP,	"APU_GLX_GP",						
												"APU12_%d, APU12_%d, APU12_%d,\
												 APU12_%d, APU12_%d, APU12_%d",
												
												 APU3, APU5, APU7,
												 APU27, APU29, APU31
												 );

	groupset( APU_CSxM_GP,	"APU_CSxM_GP",	"APU12_%d, APU12_%d, APU12_%d,\
											 APU12_%d, APU12_%d, APU12_%d ",
											 APU17,  APU20, APU18,  // A,B, C 
											 APU41, APU44, APU42

											 );
	groupset( APU_CSxP_GP,	"APU_CSxP_GP",						
											"APU12_%d, APU12_%d, APU12_%d,\
											 APU12_%d, APU12_%d, APU12_%d ",
											
											 APU9,  APU16, APU21,  // A,B,C
											 APU33, APU40, APU45  
											 );
	groupset( APU_CSxO_GP,	"APU_CSxO_GP",						
											"APU12_%d, APU12_%d, APU12_%d,\
											 APU12_%d, APU12_%d, APU12_%d ",
											
											 APU0,  APU1, APU8,  // A,B,C
											 APU24, APU25, APU32
											 );

	groupset( MPU_GP,	"MPU_GP", "MPU%d, MPU%d",
											 MPU88,	MPU89);
	// SPU groups	
	groupset( SPU0_MTX_VBRG_UP1_CA_GP,	"SPU0_MTX_VBRG_UP1_CA_GP",			"SP100_%d, SP100_%d",	
									 SPU0,  SPU8);
	
	groupset( SPU1_UP2_CB_GP,	"SPU1_UP2_CB_GP",			"SP100_%d, SP100_%d",	
									 SPU1,  SPU9);

	groupset( SPU2_MTX_VREG_UP3_CC_GP,	"SPU2_MTX_VREG_UP3_CC_GP",			"SP100_%d, SP100_%d",	
									 SPU2,  SPU10);

	groupset( SPU3_UP4_VBB_S1_GP,		"SPU3_UP4_VBB_S1_GP",				"SP100_%d, SP100_%d",	
									 SPU3,  SPU11);

	groupset( SPU_CX_GP,			"SPU_CX_GP",	"SP100_%d, SP100_%d, SP100_%d, \
													 SP100_%d, SP100_%d, SP100_%d",
										SPU0, SPU1, SPU2,
										SPU8, SPU9 , SPU10);

	groupset( SPU_MTX_GP,			"SPU_MTX_GP",	"SP100_%d, SP100_%d, \
													 SP100_%d, SP100_%d",
										SPU0, SPU2,
										SPU8, SPU10);


	// matrix inputs  
	groupset( MTX_SPU0H_GP,	"MTX_SPU0H_GP",	"MATRES%d,	MATRES%d",
											 MTX0,		MTX4);

	groupset( MTX_SPU0L_GP,	"MTX_SPU0L_GP",	"MATRES%d,	MATRES%d",
											 MTX1,		MTX5);

	
	groupset( MTX_SPU2H_GP,	"MTX_SPU2H_GP",	"MATRES%d,	MATRES%d",
											 MTX2,		MTX6);

	groupset( MTX_SPU2L_GP,	"MTX_SPU2L_GP",	"MATRES%d,	MATRES%d",
											 MTX3,		MTX7);

	// matrix outputs
	groupset( MTX0_VREG_GP,				"MTX0_VREG_GP",				"MATCHAN%d,	MATCHAN%d",
										 MTX0,		MTX4);
	
	groupset( MTX1_VBRG_GP,				"MTX1_VBRG_GP",				"MATCHAN%d,	MATCHAN%d",
										 MTX1,		MTX5);

	
	groupset( MTX2_MPU88A_H_HCM_GP,		"MTX2_MPU88A_H_HCM_GP",		"MATCHAN%d,	MATCHAN%d",
										 MTX2,		MTX6);

	groupset( MTX3_MPU88A_L_DIF_HCM_GP,	"MTX3_MPU88A_L_DIF_HCM_GP",	"MATCHAN%d,	MATCHAN%d",
										 MTX3,		MTX7);

	// QMS groups
	groupset( QMS0_GP, "QMS0_DIAG_GP",	"QMS%d,	QMS%d",
										 QMS0,	QMS1);

	groupset( QMS2_GP, "QMS2_OPAMPS_GP","QMS%d,	QMS%d",
										 QMS2,	QMS3);

	groupset( QMSall_GP, "QMS0_BOTH_GP","QMS%d,	QMS%d,	QMS%d,	QMS%d",
										 QMS0,	QMS1,	QMS2,	QMS3);

	// QTMU groups
	groupset( QTMU_GP, "QTMU_GP",		"QTMU%d	QTMU%d",
										 QTMU0,	QTMU1);


	// ******************************************************************************************************
	// *****************************               HCM groups            ************************************
	// ******************************************************************************************************

	//Without fb for HCM utilities
	//groupset(MPUH_HCM0_GP, "MPUH to HCM0",  "HCMUX%d, HCMUX%d",						S1_HCM12, 
//																					S2_HCM0);
		
	//groupset(MPU_HCM1_GP, "MPU to HCM1",  "HCMUX%d, HCMUX%d",						S1_HCM13, 
	//																				S2_HCM1);

//	groupset(MPUH_HCM2_GP, "MPUH to HCM2",  "HCMUX%d, HCMUX%d",						S1_HCM14, 
	//																				S2_HCM2);
//
	//groupset(MPU_HCM3_GP, "MPU to HCM3",  "HCMUX%d, HCMUX%d",						S1_HCM15, 
	//																				S2_HCM3);


	//groupset( GPM_UP1_QMS_GP, "UP1 QMS", "GPR%d, GPR%d",
	//									GPM1_UP1_UP9_FLT_OR_QMS0H_QMS4H, GPM17_UP5_UP13_FLT_OR_QMS1H_QMS5H );
	//groupset( GPM_UP1_APU_GP, "UP1 APU", "GPR%d, GPR%d",
	//									GPM2_UP1_UP9_FLT_OR_APU10_APU58, GPM18_UP5_UP13_FLT_OR_APU34_APU82 );
	groupset( GPM_UP1_SPU_GP, "UP1 SPU", "GPR%d, GPR%d",
										GPM3_UP1_UP9_FLT_OR_SPU0H_SPU26H, GPM19_UP5_UP13_FLT_OR_SPU8H_SPU36H );

	//groupset( GPM_UP2_QMS_GP, "UP2 QMS", "GPR%d, GPR%d",
	//									GPM4_UP2_UP10_FLT_OR_QMS0H_QMS4H, GPM20_UP6_UP14_FLT_OR_QMS1H_QMS5H );
	//groupset( GPM_UP2_APU_GP, "UP2 APU", "GPR%d, GPR%d",
	//									GPM5_UP2_UP10_FLT_OR_APU11_APU59, GPM21_UP6_UP14_FLT_OR_APU35_APU83 );
	groupset( GPM_UP2_SPU_GP, "UP2 SPU", "GPR%d, GPR%d",
										GPM6_UP2_UP10_FLT_OR_SPU1H_SPU27H, GPM22_UP6_UP14_FLT_OR_SPU9H_SPU37H );
		
	//groupset( GPM_UP3_QMS_GP, "UP3 QMS", "GPR%d, GPR%d",
	//									GPM9_UP3_UP11_FLT_OR_QMS2H_QMS6H, GPM25_UP7_UP15_FLT_OR_QMS3H_QMS7H );
	//groupset( GPM_UP3_APU_GP, "UP3 APU", "GPR%d, GPR%d",
	//									GPM10_UP3_UP11_FLT_OR_APU22_APU70, GPM26_UP7_UP15_FLT_OR_APU46_APU94 );
	groupset( GPM_UP3_SPU_GP, "UP3 SPU", "GPR%d, GPR%d",
										GPM11_UP3_UP11_FLT_OR_SPU2H_SPU30H, GPM27_UP7_UP15_FLT_OR_SPU10H_SPU38H );	
	
	//groupset( GPM_UP4_QMS_GP, "UP4 QMS", "GPR%d, GPR%d",
	//									GPM12_UP4_UP12_FLT_OR_QMS2H_QMS6H, GPM28_UP8_UP16_FLT_OR_QMS3H_QMS7H );
	groupset( GPM_UP4_APU_GP, "UP4 APU", "GPR%d, GPR%d",
										GPM13_UP4_UP12_FLT_OR_APU23_APU71, GPM29_UP8_UP16_FLT_OR_APU47_APU95 );
	groupset( GPM_UP4_SPU_GP, "UP4 SPU", "GPR%d, GPR%d",
										GPM14_UP4_UP12_FLT_OR_SPU3H_SPU31H, GPM30_UP8_UP16_FLT_OR_SPU11H_SPU39H );		

	groupset( GPM_MPU_to_GND_or_DIFF_GP, "MPU GND or DIFF", "GPR%d, GPR%d",
										GPM31_MPU88AL_PGND_MPU88ALDIF, GPM32_MPU89BL_PGND_MPU89BLDIF );	

	groupset( GPK_SPU2_to_GND_or_DIFF_GP, "SPU2 GND or DIFF", "GPR%d, GPR%d",
										GPK25_SPU2L_GND_SPU2LDIF, GPK31_SPU10L_GND_SPU10LDIF );	

	groupset( GPK_QMS2_to_GND_or_DIFF_GP, "QMS2 GND or DIFF", "GPR%d, GPR%d",
										GPK24_QMS2L_GND_QMS2LDIF, GPK30_QMS3L_GND_QMS3LDIF );	

	groupset( GPK_QMS0_to_GND_or_DIFF_GP, "QMS0 GND or DIFF", "GPR%d, GPR%d",
										GPK21_QMS0L_GND_QMS0LDIF, GPK27_QMS1L_GND_QMS1LDIF );

	groupset( GPM_HCM13_to_H_only_or_H_and_L_GP, "MPU H or HL to HCM", "GPR%d, GPR%d",
										GPM7_HCM12_HCM13_MPU88H_OR_MPU88L, GPM15_HCM0_HCM1_MPU89H_OR_MPU89L );	
	
	groupset( GPM_HCM15_to_H_only_or_H_and_L_GP, "MPU H or HL to HCM", "GPR%d, GPR%d",
										GPM8_HCM14_HCM15_MPU88H_OR_MPU88L, GPM16_HCM2_HCM3_MPU89H_OR_MPU89L );	

	//Site groupings
	msGroupSite(MS_SITE1, "MPU88,  SP100_0-SP100_3, APU12_0-APU12_23,  QMS0, QMS2, QTMU0, MATCHAN0-MATCHAN3, MATRES0-MATRES3, HCMUX12-HCMUX15"); 

	msGroupSite(MS_SITE2, "MPU89, SP100_8-SP100_11, APU12_24-APU12_47, QMS1, QMS3, QTMU1, MATCHAN4-MATCHAN7, MATRES4-MATRES7, HCMUX0-HCMUX3");  

	//msGroupSite(MS_SITE3, "MPU90, SP100_26-SP100_27,SP100_30-SP100_31, APU12_48-APU12_71, QMS4, QMS6, QTMU2, MATCHAN8-MATCHAN11, MATRES8-MATRES11, HCMUX4-HCMUX7");  

	//msGroupSite(MS_SITE4, "MPU91, SP100_36-SP100_39, APU12_72-APU12_95, QMS5, QMS7, QTMU3, MATCHAN12-MATCHAN15, MATRES12-MATRES15, HCMUX8-HCMUX11");  
}	// end of ms_groupset()*/
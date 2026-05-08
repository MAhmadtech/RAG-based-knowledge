#include	"includes.h"

void ms_groupset()
{
	//LSS, VBB
	groupset( GP_CONTACT1,		"CONTACT1",		"APU12_%d,  APU12_%d,\
												 APU12_%d,  APU12_%d,\
												 APU12_%d,  APU12_%d,\
												 APU12_%d,  APU12_%d",	
												
								S1_LSS1_APU,	S1_VBB1_APU,   
								S2_LSS1_APU,	S2_VBB1_APU,  
								S3_LSS1_APU,	S3_VBB1_APU,  
								S4_LSS1_APU,	S4_VBB1_APU );

	
	groupset( GP_CONTACT2,		"CONTACT2",		"APU12_%d,  APU12_%d,\
												 APU12_%d,  APU12_%d,\
												 APU12_%d,  APU12_%d,\
												 APU12_%d,  APU12_%d",	
												
								S1_LSS2_APU,	S1_VBB2_APU,   
								S2_LSS2_APU,	S2_VBB2_APU,  
								S3_LSS2_APU,	S3_VBB2_APU,  
								S4_LSS2_APU,	S4_VBB2_APU );


	////groupset( GP_CONTACT2,		"CONTACT2",		"APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d,\
	////											 APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d,\
	////											 APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d,\
	////											 APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d",	
	////											
	////							S1_PWM_APU,	S1_LSS_APU,	S1_OUTB_APU,  S1_OUTA_APU,  S1_CP2_APU,  S1_VREF_APU,
	////							S2_PWM_APU,	S2_LSS_APU,	S2_OUTB_APU, S2_OUTA_APU, S2_CP2_APU, S2_VREF_APU,
	////							S3_PWM_APU,	S3_LSS_APU,	S3_OUTB_APU, S3_OUTA_APU, S3_CP2_APU, S3_VREF_APU,
	////							S4_PWM_APU,	S4_LSS_APU,   S4_OUTB_APU, S4_OUTA_APU, S4_CP2_APU, S4_VREF_APU );

	//CP2, PWM, FF1, VCP
	groupset( GP_CONTACT_EVEN,	"EVEN",		"APU12_%d, APU12_%d,  APU12_%d, APU12_%d,\
											 APU12_%d, APU12_%d,  APU12_%d, APU12_%d,\
											 APU12_%d, APU12_%d,  APU12_%d, APU12_%d,\
											 APU12_%d, APU12_%d,  APU12_%d, APU12_%d",	
												
								S1_CP2_APU,	S1_PWM_APU,	  S1_FF1_APU,		S1_VCP_APU,
								S2_CP2_APU, S2_PWM_APU,	  S2_FF1_APU,		S2_VCP_APU,
								S3_CP2_APU,	S3_PWM_APU,	  S3_FF1_APU,		S3_VCP_APU,
								S4_CP2_APU,	S4_PWM_APU,	  S4_FF1_APU,		S4_VCP_APU );

	//CP1, FF2, FG, CTAP
	groupset( GP_CONTACT_ODD,	"ODD",		"APU12_%d, APU12_%d, APU12_%d,\
											 APU12_%d, APU12_%d, APU12_%d,\
											 APU12_%d, APU12_%d, APU12_%d,\
											 APU12_%d, APU12_%d, APU12_%d",	
												
								S1_FF2_APU, S1_FG_APU,  S1_CTAP_APU,
								S2_FF2_APU,	S2_FG_APU,  S2_CTAP_APU,
								S3_FF2_APU, S3_FG_APU,  S3_CTAP_APU,
								S4_FF2_APU, S4_FG_APU,  S4_CTAP_APU );

	groupset( GP_EPAD_APU,	"EPAD",	"APU12_%d, APU12_%d, APU12_%d, APU12_%d",
											S1_EPAD_APU,
											S2_EPAD_APU,
											S3_EPAD_APU,
											S4_EPAD_APU);

	groupset( GP_OUT_APU,		"Outputs ABC",	"APU12_%d, APU12_%d, APU12_%d,\
												 APU12_%d, APU12_%d, APU12_%d,\
												 APU12_%d, APU12_%d, APU12_%d,\
												 APU12_%d, APU12_%d, APU12_%d",	
								
								S1_OUTA_APU,		S1_OUTB_APU,		S1_OUTC_APU,
								S2_OUTA_APU,		S2_OUTB_APU,		S2_OUTC_APU,
								S3_OUTA_APU,		S3_OUTB_APU,		S3_OUTC_APU,
								S4_OUTA_APU,		S4_OUTB_APU,		S4_OUTC_APU);

	groupset( GP_OUT_AB_APU,	"Outputs AB",	"APU12_%d,  APU12_%d,\
												 APU12_%d,  APU12_%d,\
												 APU12_%d,  APU12_%d,\
												 APU12_%d,  APU12_%d",	
								
								S1_OUTA_APU,		S1_OUTB_APU,		
								S2_OUTA_APU,		S2_OUTB_APU,		
								S3_OUTA_APU,		S3_OUTB_APU,		
								S4_OUTA_APU,		S4_OUTB_APU);
	
	
	groupset( GP_OUTC_APU,	"OUT C",	"APU12_%d, APU12_%d, APU12_%d, APU12_%d",
											S1_OUTC_APU,
											S2_OUTC_APU,
											S3_OUTC_APU,
											S4_OUTC_APU);

	groupset( GP_PWM_APU,	"PWM",	"APU12_%d, APU12_%d, APU12_%d, APU12_%d",
											S1_PWM_APU,
											S2_PWM_APU,
											S3_PWM_APU,
											S4_PWM_APU);
	
	groupset( GP_VBB_APU,	"VBB",		"APU12_%d, APU12_%d, APU12_%d, APU12_%d",
											S1_VBB1_APU,
											S2_VBB1_APU,
											S3_VBB1_APU,
											S4_VBB1_APU);

	groupset( GP_CTAP_APU,	"CTAP",		"APU12_%d, APU12_%d, APU12_%d, APU12_%d",
											S1_CTAP_APU,
											S2_CTAP_APU,
											S3_CTAP_APU,
											S4_CTAP_APU);

	groupset( GP_OUTA2_APU,	"OUT B",	"APU12_%d, APU12_%d, APU12_%d, APU12_%d",
											S1_OUTA2_APU,
											S2_OUTA2_APU,
											S3_OUTA2_APU,
											S4_OUTA2_APU);

	groupset( GP_OUTB2_APU,	"OUT A2",	"APU12_%d, APU12_%d, APU12_%d, APU12_%d",
											S1_OUTB2_APU,
											S2_OUTB2_APU,
											S3_OUTB2_APU,
											S4_OUTB2_APU);

	groupset( GP_OUTC2_APU,	"OUT C2",	"APU12_%d, APU12_%d, APU12_%d, APU12_%d",
											S1_OUTC2_APU,
											S2_OUTC2_APU,
											S3_OUTC2_APU,
											S4_OUTC2_APU);

	groupset( GP_OUTA_APU,	"OUT A",	"APU12_%d, APU12_%d, APU12_%d, APU12_%d",
											S1_OUTA_APU,
											S2_OUTA_APU,
											S3_OUTA_APU,
											S4_OUTA_APU);

	groupset( GP_OUTB_APU,	"OUT B",	"APU12_%d, APU12_%d, APU12_%d, APU12_%d",
											S1_OUTB_APU,
											S2_OUTB_APU,
											S3_OUTB_APU,
											S4_OUTB_APU);

	groupset( GP_FG_APU,	"FG",	"APU12_%d, APU12_%d, APU12_%d, APU12_%d",
											S1_FG_APU,
											S2_FG_APU,
											S3_FG_APU,
											S4_FG_APU);

	groupset( GP_VCP_APU,	"VCP",	"APU12_%d, APU12_%d, APU12_%d, APU12_%d",
											S1_VCP_APU,
											S2_VCP_APU,
											S3_VCP_APU,
											S4_VCP_APU);

	groupset( GP_CP1_APU,	"CP1",	"APU12_%d, APU12_%d, APU12_%d, APU12_%d",
											S1_CP1_APU,
											S2_CP1_APU,
											S3_CP1_APU,
											S4_CP1_APU);

	groupset( GP_CP2_APU,	"CP2",	"APU12_%d, APU12_%d, APU12_%d, APU12_%d",
											S1_CP2_APU,
											S2_CP2_APU,
											S3_CP2_APU,
											S4_CP2_APU);

	groupset( GP_FF1_APU,	"FF1",	"APU12_%d, APU12_%d, APU12_%d, APU12_%d",
											S1_FF1_APU,
											S2_FF1_APU,
											S3_FF1_APU,
											S4_FF1_APU);
	
	groupset( GP_LSS_APU,	"LSS",	"APU12_%d, APU12_%d, APU12_%d, APU12_%d",
											S1_LSS1_APU,
											S2_LSS1_APU,
											S3_LSS1_APU,
											S4_LSS1_APU);

	groupset( GP_FF2_APU,	"FF2",	"APU12_%d, APU12_%d, APU12_%d, APU12_%d",
											S1_FF2_APU,
											S2_FF2_APU,
											S3_FF2_APU,
											S4_FF2_APU);
	
	////groupset( GP_LGC_OUT_APU, "LOGIC_OUT",	"APU12_%d,		APU12_%d,		APU12_%d, \
	////										APU12_%d,		APU12_%d,		APU12_%d, \
	////										APU12_%d,		APU12_%d,		APU12_%d, \
	////										APU12_%d,		APU12_%d,		APU12_%d",
	////										S1_FF1_APU,	S1_FF2_APU,	S1_FG_APU,		
	////										S2_FF1_APU,	S2_FF2_APU,	S2_FG_APU,
	////										S3_FF1_APU,	S3_FF2_APU,	S3_FG_APU,
	////										S4_FF1_APU,	S4_FF2_APU,	S4_FG_APU);

	groupset( GP_LGC_OUT_APU, "LOGIC_OUT",	"APU12_%d,		APU12_%d,		APU12_%d,	APU12_%d,\
											APU12_%d,		APU12_%d,		APU12_%d,	APU12_%d,\
											APU12_%d,		APU12_%d,		APU12_%d,	APU12_%d,\
											APU12_%d,		APU12_%d,		APU12_%d,	APU12_%d",
											S1_FF1_APU,	S1_FF2_APU,	S1_FG_APU,	S1_PWM_APU, 	
											S2_FF1_APU,	S2_FF2_APU,	S2_FG_APU,  S2_PWM_APU,
											S3_FF1_APU,	S3_FF2_APU,	S3_FG_APU,  S3_PWM_APU,
											S4_FF1_APU,	S4_FF2_APU,	S4_FG_APU,  S4_PWM_APU);

	groupset( GP_LGC_IN_APU, "LOGIC_IN",	"APU12_%d,		APU12_%d,		 \
											APU12_%d,		APU12_%d,		 \
											APU12_%d,		APU12_%d,		 \
											APU12_%d,		APU12_%d",
											S1_PWM_APU,	S1_FG_APU,	
											S2_PWM_APU,	S2_FG_APU,
											S3_PWM_APU,	S3_FG_APU,
											S4_PWM_APU,	S4_FG_APU);


	groupset( GP_PU_APU,	"PU",	"APU12_%d, APU12_%d, APU12_%d, APU12_%d",
											S1_PULLUP_APU,
											S2_PULLUP_APU,
											S3_PULLUP_APU,
											S4_PULLUP_APU);

	groupset( GP_FF1_AND_FF2_APU,	"FF1 AND FF2",	"APU12_%d,		APU12_%d,		 \
											APU12_%d,		APU12_%d,		 \
											APU12_%d,		APU12_%d,		 \
											APU12_%d,		APU12_%d",
											S1_FF1_APU,	S1_FF2_APU,	
											S2_FF1_APU,	S2_FF2_APU,
											S3_FF1_APU,	S3_FF2_APU,
											S4_FF1_APU,	S4_FF2_APU);


	////groupset( GP_OUTA3_APU,	"OUTA 3ST",	"APU12_%d, APU12_%d, APU12_%d, APU12_%d",
	////										S1_OUTA3_APU,
	////										S2_OUTA3_APU,
	////										S3_OUTA3_APU,
	////										S4_OUTA3_APU);

	////groupset( GP_OUTB3_APU,	"OUTB 3ST",	"APU12_%d, APU12_%d, APU12_%d, APU12_%d",
	////										S1_OUTB3_APU,
	////										S2_OUTB3_APU,
	////										S3_OUTB3_APU,
	////										S4_OUTB3_APU);

	////groupset( GP_OUTC3_APU,	"OUTC 3ST",	"APU12_%d, APU12_%d, APU12_%d, APU12_%d",
	////										S1_OUTC3_APU,
	////										S2_OUTC3_APU,
	////										S3_OUTC3_APU,
	////										S4_OUTC3_APU);					

	////groupset( GP_OUTTRISTATE_APU, "OUT TRI", "APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d",
	////										S1_OUTA3_APU,
	////										S2_OUTA3_APU,
	////										S3_OUTA3_APU,
	////										S4_OUTA3_APU,
	////																		
	////										S1_OUTB3_APU,
	////										S2_OUTB3_APU,
	////										S3_OUTB3_APU,
	////										S4_OUTB3_APU,

	////										S1_OUTC3_APU,
	////										S2_OUTC3_APU,
	////										S3_OUTC3_APU,
	////										S4_OUTC3_APU);

	groupset( GP_VBB_SPU,	"VBB SPU",	"SP100_%d, SP100_%d, SP100_%d, SP100_%d",
											SPU1,
											SPU3,
											SPU37,
											SPU39);

	groupset( GP_VBB2_SPU,	"VBB2 SPU",	"SP100_%d, SP100_%d, SP100_%d, SP100_%d",
											SPU0,
											SPU2,
											SPU36,
											SPU38);

	groupset( GP_VCP_SPU,	"VCP SPU",	"SP100_%d, SP100_%d, SP100_%d, SP100_%d",
											SPU1,
											SPU3,
											SPU37,
											SPU39);


	groupset( GP_OUT_SPU,	"OUT SPU",	"SP100_%d, SP100_%d, SP100_%d, SP100_%d",
											SPU0,
											SPU2,
											SPU36,
											SPU38);


	groupset( GP_OUT2_SPU,	"OUT2 SPU",	"SP100_%d, SP100_%d, SP100_%d, SP100_%d",
											SPU1,
											SPU3,
											SPU37,
											SPU39);

	groupset( GP_VBB_MPU,	"VBB MPU",	"MPU%d, MPU%d, MPU%d, MPU%d",
											MPU10,
											MPU16,
											MPU26,
											MPU32);


	groupset( GP_QMS,	"QMS",	"QMS%d, QMS%d, QMS%d, QMS%d",
											QMS0_S1, 
											QMS0_S2, 
											QMS0_S3, 
											QMS0_S4);
	
	groupset( GP_QMS2	, "QMS2" 	,  "QMS%d, QMS%d, QMS%d, QMS%d" , 
											QMS1_S1, 
											QMS1_S2, 
											QMS1_S3, 
											QMS1_S4);

	groupset( GP_FF1_QMS,	"FF1_QMS",	"QMS%d, QMS%d, QMS%d, QMS%d",
											QMS0_S1, 
											QMS0_S2, 
											QMS0_S3, 
											QMS0_S4);

	
	groupset( GP_FF2_QMS,	"FF2_QMS",	"QMS%d, QMS%d, QMS%d, QMS%d",
											QMS0_S1, 
											QMS0_S2, 
											QMS0_S3, 
											QMS0_S4);

	groupset( GP_CP1_QMS, "CP1_QMS",  "QMS%d, QMS%d, QMS%d, QMS%d" , 
											QMS1_S1, 
											QMS1_S2, 
											QMS1_S3, 
											QMS1_S4);

	groupset( GP_CP2_QMS, "CP2_QMS",  "QMS%d, QMS%d, QMS%d, QMS%d" , 
											QMS1_S1, 
											QMS1_S2, 
											QMS1_S3, 
											QMS1_S4);

	//Site groupings
	msGroupSite(MS_SITE1, "APU12_0-APU12_11,	SP100_0, SP100_1,	QMS0, QMS2,  MPU10, DSS0_3, DSS4_7" ); 
	msGroupSite(MS_SITE2, "APU12_12-APU12_23,	SP100_2, SP100_3,	QMS1, QMS3,  MPU16, DSS8_11, DSS12_15" ); 
	msGroupSite(MS_SITE3, "APU12_24-APU12_35,	SP100_36,SP100_37,	QMS4, QMS6,  MPU26, DSS16_19, DSS20_23" ); 
	msGroupSite(MS_SITE4, "APU12_36-APU12_47,	SP100_38,SP100_39,	QMS5, QMS7,  MPU32, DSS24_27, DSS28_31" ); 

}	// end of ms_groupset()
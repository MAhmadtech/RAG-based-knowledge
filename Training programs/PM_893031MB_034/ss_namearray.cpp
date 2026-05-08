#include	"includes.h"

void RAIDE_names()
{
	// APU's	
	nameset	( NAME_APU12,		APU0,					"S1 OUTC_OUTAR"	);
	nameset	( NAME_APU12,		APU1,					"S1 SPD_OUTBR"	);
	nameset	( NAME_APU12,		APU2,					"S1 LSS_TEST"	);
	nameset	( NAME_APU12,		APU3,					"S1 OUTB"		);
	nameset	( NAME_APU12,		APU4,					"S1 OUTA"		);
	nameset	( NAME_APU12,		APU5,					"S1 FG_OUTCR"	);
	nameset	( NAME_APU12,		APU6,					"S1 nFLT"		);
	nameset	( NAME_APU12,		APU7,					"S1 VBB_CP2"	);
	nameset	( NAME_APU12,		APU8,					"S1 VREF"		);
	nameset	( NAME_APU12,		APU9,					"S1 CP1"		);
	nameset	( NAME_APU12,		APU10,					"S1 DRAIN_PU"	);
	nameset	( NAME_APU12,		APU11,					"S1 VCP"		);

	nameset	( NAME_APU12,		APU12,					"S2 OUTC_OUTAR"	);
	nameset	( NAME_APU12,		APU13,					"S2 SPD_OUTBR"	);
	nameset	( NAME_APU12,		APU14,					"S2 LSS_TEST"	);
	nameset	( NAME_APU12,		APU15,					"S2 OUTB"		);
	nameset	( NAME_APU12,		APU16,					"S2 OUTA"		);
	nameset	( NAME_APU12,		APU17,					"S2 FG_OUTCR"	);
	nameset	( NAME_APU12,		APU18,					"S2 nFLT"		);
	nameset	( NAME_APU12,		APU19,					"S2 VBB_CP2"	);
	nameset	( NAME_APU12,		APU20,					"S2 VREF"		);
	nameset	( NAME_APU12,		APU21,					"S2 CP1"		);
	nameset	( NAME_APU12,		APU22,					"S2 DRAIN_PU"	);
	nameset	( NAME_APU12,		APU23,					"S2 VCP"		);

	nameset	( NAME_APU12,		APU24,					"S3 OUTC_OUTAR"	);
	nameset	( NAME_APU12,		APU25,					"S3 SPD_OUTBR"	);
	nameset	( NAME_APU12,		APU26,					"S3 LSS_TEST"	);
	nameset	( NAME_APU12,		APU27,					"S3 OUTB"		);
	nameset	( NAME_APU12,		APU28,					"S3 OUTA"		);
	nameset	( NAME_APU12,		APU29,					"S3 FG_OUTCR"	);
	nameset	( NAME_APU12,		APU30,					"S3 nFLT"		);
	nameset	( NAME_APU12,		APU31,					"S3 VBB_CP2"	);
	nameset	( NAME_APU12,		APU32,					"S3 VREF"		);
	nameset	( NAME_APU12,		APU33,					"S3 CP1"		);
	nameset	( NAME_APU12,		APU34,					"S3 DRAIN_PU"	);
	nameset	( NAME_APU12,		APU35,					"S3 VCP"		);

	nameset	( NAME_APU12,		APU36,					"S4 OUTC_OUTAR"	);
	nameset	( NAME_APU12,		APU37,					"S4 SPD_OUTBR"	);
	nameset	( NAME_APU12,		APU38,					"S4 LSS_TEST"	);
	nameset	( NAME_APU12,		APU39,					"S4 OUTB"		);
	nameset	( NAME_APU12,		APU40,					"S4 OUTA"		);
	nameset	( NAME_APU12,		APU41,					"S4 FG_OUTCR"	);
	nameset	( NAME_APU12,		APU42,					"S4 nFLT"		);
	nameset	( NAME_APU12,		APU43,					"S4 VBB_CP2"	);
	nameset	( NAME_APU12,		APU44,					"S4 VREF"		);
	nameset	( NAME_APU12,		APU45,					"S4 CP1"		);
	nameset	( NAME_APU12,		APU46,					"S4 DRAIN_PU"	);
	nameset	( NAME_APU12,		APU47,					"S4 VCP"		);

	//SPU's																					
	nameset ( NAME_SP100,		SPU0,					"S1"				);
	nameset ( NAME_SP100,		SPU2,					"S2"				);
	nameset ( NAME_SP100,		SPU36,					"S3"				);
	nameset ( NAME_SP100,		SPU38,					"S4"				);
	nameset ( NAME_SP100,		SPU1,					"S1"				);
	nameset ( NAME_SP100,		SPU3,					"S2"				);
	nameset ( NAME_SP100,		SPU37,					"S3"				);
	nameset ( NAME_SP100,		SPU39,					"S4"				);
																							
	// MPU's																				
	nameset	( NAME_MPU,			MPU10,					"S1"				);
	nameset	( NAME_MPU,			MPU16,					"S2"				);
	nameset	( NAME_MPU,			MPU26,					"S3"				);
	nameset	( NAME_MPU,			MPU32,					"S4"				);
																							
	// QMS's																				
	nameset	( NAME_QMS,			QMS0,					"S1"				);
	nameset	( NAME_QMS,			QMS1,					"S2"				);
	nameset	( NAME_QMS,			QMS4,					"S3"				);
	nameset	( NAME_QMS,			QMS5,					"S4"				);
	nameset	( NAME_QMS,			QMS2,					"S1"				);
	nameset	( NAME_QMS,			QMS3,					"S2"				);
	nameset	( NAME_QMS,			QMS6,					"S3"				);
	nameset	( NAME_QMS,			QMS7,					"S4"				);




	// CBITS
	nameset	( NAME_CBIT,		CBIT_0,		"FF1_TO_PULLUP");
	//nameset	( NAME_CBIT,		CBIT_1,		"SPD_FORCE_DIS");		
	nameset	( NAME_CBIT,		CBIT_2,		"OUTA_TO_BUFFER");		
	nameset	( NAME_CBIT,		CBIT_3,		"FG_TO_PULLUP");
	nameset	( NAME_CBIT,		CBIT_4,		"FG_TO_BUFFER");
	//nameset	( NAME_CBIT,		CBIT_5,		"FG_NFLT_FORCE_DIS");
	nameset	( NAME_CBIT,		CBIT_6,		"OUTC_TO_BUFFER");
	nameset	( NAME_CBIT,		CBIT_7,		"FF2_TO_PULLUP");
	nameset	( NAME_CBIT,		CBIT_8,		"PAD_TO_PIN11");			
	nameset	( NAME_CBIT,		CBIT_9,		"VBB_TO_CAP");
	nameset	( NAME_CBIT,		CBIT_10,	"CP1_TO_VBB");
	nameset	( NAME_CBIT,		CBIT_11,	"LSS1_TO_LOPIN0");
	//nameset	( NAME_CBIT,		CBIT_12,	"TEST_FORCE_DIS");
	nameset	( NAME_CBIT,		CBIT_13,	"OUTB_TO_BUFFER");
	nameset	( NAME_CBIT,		CBIT_14,	"SPARE_CBIT14");
	nameset	( NAME_CBIT,		CBIT_15,	"SITE CHECK");
	nameset	( NAME_CBIT,		CBIT_16,	"SPARE_CBIT16");
	nameset	( NAME_CBIT,		CBIT_17,	"SPARE_CBIT17");
	nameset	( NAME_CBIT,		CBIT_18,	"LSS2_TO_LOPIN5");
	nameset	( NAME_CBIT,		CBIT_19,	"OUTA_TO_PIN16");
	nameset	( NAME_CBIT,		CBIT_20,	"OUTB_TO_PIN23");
	nameset	( NAME_CBIT,		CBIT_21,	"OUTC_TO_PIN26");
	nameset	( NAME_CBIT,		CBIT_22,	"PWM_TO_BUFFER");
	nameset	( NAME_CBIT,		CBIT_23,	"OUTA_IN_TO_BUFFER");
	nameset	( NAME_CBIT,		CBIT_24,	"FF2_IN_TO_BUFFER");
	nameset	( NAME_CBIT,		CBIT_25,	"FF1_TO_BUFFER");
	nameset	( NAME_CBIT,		CBIT_26,	"SPARE_CBIT26");
	nameset	( NAME_CBIT,		CBIT_27,	"FF2_TO_BUFFER");
	nameset	( NAME_CBIT,		CBIT_28,	"VBB1_TO_VBB2");
	nameset	( NAME_CBIT,		CBIT_29,	"SPARE_CBIT29");
	nameset	( NAME_CBIT,		CBIT_30,	"SPARE_CBIT30");
	nameset	( NAME_CBIT,		CBIT_31,	"SPARE_CBIT31");
	nameset	( NAME_CBIT,		CBIT_32,	"FG_PWM_REMOVE_FORCE");
	nameset	( NAME_CBIT,		CBIT_33,	"FF2_REMOVE_FORCE");
	nameset	( NAME_CBIT,		CBIT_34,	"FF1_REMOVE_FORCE");
	nameset	( NAME_CBIT,		CBIT_35,	"OUTA_REMOVE_FORCE");
	nameset	( NAME_CBIT,		CBIT_36,	"OUTB_REMOVE_FORCE");
	nameset	( NAME_CBIT,		CBIT_37,	"SPARE_CBIT37");
	nameset	( NAME_CBIT,		CBIT_38,	"OUTB_IN_TO_BUFFER");
	nameset	( NAME_CBIT,		CBIT_39,	"SPARE_CBIT39");
	nameset	( NAME_CBIT,		CBIT_40,	"SPARE_CBIT40");
	nameset	( NAME_CBIT,		CBIT_41,	"SPARE_CBIT41");
	nameset	( NAME_CBIT,		CBIT_42,	"SPARE_CBIT42");
	nameset	( NAME_CBIT,		CBIT_43,	"SPARE_CBIT43");
	nameset	( NAME_CBIT,		CBIT_44,	"SPARE_CBIT44");
	nameset	( NAME_CBIT,		CBIT_45,	"SPARE_CBIT45");
	nameset	( NAME_CBIT,		CBIT_46,	"SPARE_CBIT46");
	nameset	( NAME_CBIT,		CBIT_47,	"SPARE_CBIT47");
	nameset	( NAME_CBIT,		CBIT_48,	"SPARE_CBIT48");
	nameset	( NAME_CBIT,		CBIT_49,	"SPARE_CBIT49");
	nameset	( NAME_CBIT,		CBIT_50,	"SPARE_CBIT50");
	nameset	( NAME_CBIT,		CBIT_51,	"SPARE_CBIT51");
	nameset	( NAME_CBIT,		CBIT_52,	"SPARE_CBIT52");
	nameset	( NAME_CBIT,		CBIT_53,	"SPARE_CBIT53");
	nameset	( NAME_CBIT,		CBIT_54,	"SPARE_CBIT54");
	nameset	( NAME_CBIT,		CBIT_55,	"SPARE_CBIT55");
	nameset	( NAME_CBIT,		CBIT_56,	"SPARE_CBIT56");
	nameset	( NAME_CBIT,		CBIT_57,	"SPARE_CBIT57");
	nameset	( NAME_CBIT,		CBIT_58,	"SPARE_CBIT58");
	nameset	( NAME_CBIT,		CBIT_59,	"SPARE_CBIT59");
	nameset	( NAME_CBIT,		CBIT_60,	"SPARE_CBIT60");
	nameset	( NAME_CBIT,		CBIT_61,	"SPARE_CBIT61");
	nameset	( NAME_CBIT,		CBIT_62,	"SPARE_CBIT62");
	nameset	( NAME_CBIT,		CBIT_63,	"SPARE_CBIT63");
	
																		
}	// end of RAIDE_names
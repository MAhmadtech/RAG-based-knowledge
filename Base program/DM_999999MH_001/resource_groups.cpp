#include	"includes.h"

void ms_groupset()
{
	
	//Site groupings
	msGroupSite( MS_SITE1, "MPU88,  SP100_0-SP100_3, APU12_0-APU12_23,  QMS0, QMS2, QTMU0, MATCHAN0-MATCHAN3, MATRES0-MATRES3, HCMUX12-HCMUX15" ); 
	msGroupSite( MS_SITE2, "MPU89, SP100_8-SP100_11, APU12_24-APU12_47, QMS1, QMS3, QTMU1, MATCHAN4-MATCHAN7, MATRES4-MATRES7, HCMUX0-HCMUX3" );  
	msGroupSite( MS_SITE3, "MPU90, SP100_26-SP100_27,SP100_30-SP100_31, APU12_48-APU12_71, QMS4, QMS6, QTMU2, MATCHAN8-MATCHAN11, MATRES8-MATRES11, HCMUX4-HCMUX7" );  
	msGroupSite( MS_SITE4, "MPU91, SP100_36-SP100_39, APU12_72-APU12_95, QMS5, QMS7, QTMU3, MATCHAN12-MATCHAN15, MATRES12-MATRES15, HCMUX8-HCMUX11" );  

	// APU groups 
	groupset ( VREF_APU0_GP,				"VREF_APU0_GP",					"APU12_%d, APU12_%d, APU12_%d, APU12_%d", APU0 ,APU24 ,APU48 ,APU72 );  //set for probe
	groupset ( VREG_APU1_GP,				"VREG_APU1_GP",					"APU12_%d, APU12_%d, APU12_%d, APU12_%d", APU1 ,APU25 ,APU49 ,APU73 );  //set for probe
	groupset ( PWM_APU2_GP,					"PWM_APU2_GP",					"APU12_%d, APU12_%d, APU12_%d, APU12_%d", APU2 ,APU26 ,APU50 ,APU74 );  //set for probe
	groupset ( FG_APU3_GP,					"FG_APU3_GP",					"APU12_%d, APU12_%d, APU12_%d, APU12_%d", APU3 ,APU27 ,APU51 ,APU75 );  //set for probe
	groupset ( nFLT_APU4_GP,				"nFLT_APU4_GP",					"APU12_%d, APU12_%d, APU12_%d, APU12_%d", APU4 ,APU28 ,APU52 ,APU76 );  //set for probe
	groupset ( ROSC_APU5_GP,				"ROSC_APU5_GP",					"APU12_%d, APU12_%d, APU12_%d, APU12_%d", APU5 ,APU29 ,APU53 ,APU77 );  //set for probe
	groupset ( NC0_APU6_GP,					"NC0_APU6_GP",					"APU12_%d, APU12_%d, APU12_%d, APU12_%d", APU6 ,APU30 ,APU54 ,APU78 );  //set for probe
	groupset ( NC1_APU7_GP,					"NC1_APU7_GP",					"APU12_%d, APU12_%d, APU12_%d, APU12_%d", APU7 ,APU31 ,APU55 ,APU79 );  //set for probe
	groupset ( NC2_APU8_GP,					"NC2_APU8_GP",					"APU12_%d, APU12_%d, APU12_%d, APU12_%d", APU8 ,APU32 ,APU56 ,APU80 );  //set for probe
	groupset ( CS_APU9_GP,					"CS_APU9_GP",					"APU12_%d, APU12_%d, APU12_%d, APU12_%d", APU9 ,APU33 ,APU57 ,APU81 );  //set for probe
	groupset ( MOSI_OUTA_APU10_GP,			"MOSI_OUTA_APU10_GP",			"APU12_%d, APU12_%d, APU12_%d, APU12_%d", APU10 ,APU34 ,APU58 ,APU82 );	//set for probe
	groupset ( LSCOMPIN_OUTB_APU11_GP,		"LSCOMPIN_OUTB_APU11_GP",		"APU12_%d, APU12_%d, APU12_%d, APU12_%d", APU11 ,APU35 ,APU59 ,APU83 );	 //set for probe
	groupset ( SENP_OUTC_APU12_GP,			"SENP_OUTC_APU12_GP",			"APU12_%d, APU12_%d, APU12_%d, APU12_%d", APU12 ,APU36 ,APU60 ,APU84 );  //set for probe
	groupset ( SENN_APU13_GP,				"SENN_APU13_GP",				"APU12_%d, APU12_%d, APU12_%d, APU12_%d", APU13 ,APU37 ,APU61 ,APU85 );  //set for probe
	groupset ( OUTA_APU14_GP,				"OUTA_APU14_GP",				"APU12_%d, APU12_%d, APU12_%d, APU12_%d", APU14 ,APU38 ,APU62 ,APU86 );  //set for probe
	groupset ( OUTB_APU15_GP,				"OUTB_APU15_GP",				"APU12_%d, APU12_%d, APU12_%d, APU12_%d", APU15 ,APU39 ,APU63 ,APU87 );  //set for probe
	groupset ( OUTC_APU16_GP,				"OUTC_APU16_GP",				"APU12_%d, APU12_%d, APU12_%d, APU12_%d", APU16 ,APU40 ,APU64 ,APU88 );  //set for probe
	groupset ( CA_APU17_GP,					"CA_APU17_GP",					"APU12_%d, APU12_%d, APU12_%d, APU12_%d", APU17 ,APU41 ,APU65 ,APU89 );  //set for probe
	groupset ( CB_APU18_GP,					"CB_APU18_GP",					"APU12_%d, APU12_%d, APU12_%d, APU12_%d", APU18 ,APU42 ,APU66 ,APU90 );  //set for probe
	groupset ( CC_UNCONNECT_APU19_GP,		"CC_UNCONNECT_APU19_GP",		"APU12_%d, APU12_%d, APU12_%d, APU12_%d", APU19 ,APU43 ,APU67 ,APU91 );  //set for probe
	groupset ( LSCOMPIN_APU20_GP,			"LSCOMPIN_APU20_GP",			"APU12_%d, APU12_%d, APU12_%d, APU12_%d", APU20 ,APU44 ,APU68 ,APU92 );  //set for probe
	groupset ( LOOP_APU21_GP,				"LOOP_APU21_GP",				"APU12_%d, APU12_%d, APU12_%d, APU12_%d", APU21 ,APU45 ,APU69 ,APU93 );  //set for probe
	groupset ( LOOPLS_APU22_GP,				"LOOPLS_APU22_GP",				"APU12_%d, APU12_%d, APU12_%d, APU12_%d", APU22 ,APU46 ,APU70 ,APU94 );  //set for probe
	groupset ( VBB2_NFLT_FG_APU23_GP,		"VBB2_NFLT_FG_APU23_GP",		"APU12_%d, APU12_%d, APU12_%d, APU12_%d", APU23 ,APU47 ,APU71 ,APU95 );  //set for probe

	// Special Cases
	groupset ( OUTX_APU_GP,					"OUTX_APU_GP",					"APU12_%d, APU12_%d, APU12_%d, \
																			 APU12_%d, APU12_%d, APU12_%d, \
																			 APU12_%d, APU12_%d, APU12_%d, \
																			 APU12_%d, APU12_%d, APU12_%d",
																			 APU14, APU15, APU16,
																			 APU38, APU39, APU40,
																			 APU62, APU63, APU64,
																			 APU86, APU87, APU88);
	
	// SPU groups	
	groupset ( SA_SPUA_GP,						"SA_SPUA_GP",					"SP100_%d, SP100_%d, SP100_%d, SP100_%d",	 SPU0,  SPU8,  SPU26,  SPU36);
	groupset ( VBB1_SPU_GP,						"VBB1_SPU_GP",					"SP100_%d, SP100_%d, SP100_%d, SP100_%d",	 SPU1,  SPU9,  SPU27,  SPU37);
	groupset ( VBB_VREG_SPU_GP,					"VBB_VREG_SPU_GP",				"SP100_%d, SP100_%d, SP100_%d, SP100_%d",	 SPU2,  SPU10,  SPU30,  SPU38);
	groupset ( CX_LSS_VBB2_OUTX_SPU_GP,			"CX_LSS_VBB2_OUTX_SPU_GP",		"SP100_%d, SP100_%d, SP100_%d, SP100_%d",	 SPU3,  SPU11,  SPU31,  SPU39);
	groupset ( SX_SPU_GP,						"SX_SPU_GP",					"SP100_%d, SP100_%d, SP100_%d, \
																				 SP100_%d, SP100_%d, SP100_%d, \
																				 SP100_%d, SP100_%d, SP100_%d, \
																				 SP100_%d, SP100_%d, SP100_%d",
																				 SPU0, SPU2, SPU3,
																				 SPU8, SPU10, SPU11,
																				 SPU26, SPU30, SPU31,
																				 SPU36, SPU38, SPU39 );

	// MPU group
	groupset( MPU_GP,			"MPU_GP",				"MPU%d, MPU%d, MPU%d, MPU%d",					 MPU88,	MPU89, MPU90, MPU91);

	// matrix inputs  
	groupset( MTXI0_GP,	"MTXI0_GP",	"MATRES%d,	MATRES%d,	MATRES%d,	MATRES%d",		 MTX0,		MTX4,		MTX8,		MTX12);
	groupset( MTXI1_GP,	"MTXI1_GP",	"MATRES%d,	MATRES%d,	MATRES%d,	MATRES%d",		 MTX1,		MTX5,		MTX9,		MTX13);
	groupset( MTXI2_GP,	"MTXI2_GP",	"MATRES%d,	MATRES%d,	MATRES%d,	MATRES%d",		 MTX2,		MTX6,		MTX10,		MTX14);
	groupset( MTXI3_GP,	"MTXI3_GP",	"MATRES%d,	MATRES%d,	MATRES%d,	MATRES%d",		 MTX3,		MTX7,		MTX11,		MTX15);

	// matrix outputs
	groupset( MTXO0_GP,		"MTXO0_GP",	"MATCHAN%d,	MATCHAN%d,	MATCHAN%d,	MATCHAN%d",		 MTX0,		MTX4,		MTX8,		MTX12);
	groupset( MTXO1_GP,		"MTXO1_GP",	"MATCHAN%d,	MATCHAN%d,	MATCHAN%d,	MATCHAN%d",		 MTX1,		MTX5,		MTX9,		MTX13);
	groupset( MTXO2_GP,		"MTXO2_GP",	"MATCHAN%d,	MATCHAN%d,	MATCHAN%d,	MATCHAN%d",		 MTX2,		MTX6,		MTX10,		MTX14);
	groupset( MTXO3_GP,		"MTXO3_GP",	"MATCHAN%d,	MATCHAN%d,	MATCHAN%d,	MATCHAN%d",		 MTX3,		MTX7,		MTX11,		MTX15);

	// QMS groups
	groupset( QMSA_GP, "QMSA_GP",		"QMS%d,	QMS%d,	QMS%d,	QMS%d",	 								QMS0,	QMS1,	QMS4,	QMS5);
	groupset( QMSB_GP, "QMSB_GP",		"QMS%d,	QMS%d,	QMS%d,	QMS%d",	 								QMS2,	QMS3,	QMS6,	QMS7);
	groupset( QMSall_GP, "QMSall_GP",	"QMS%d,	QMS%d,	QMS%d,	QMS%d,	QMS%d,	QMS%d,	QMS%d,	QMS%d", QMS0,	QMS1,	QMS4,	QMS5,	QMS2,	QMS3,	QMS6,	QMS7);

	// QTMU groups
	groupset( QTMU_GP, "QTMU_GP",		"QTMU%d,QTMU%d,	QTMU%d,	QTMU%d",	 QTMU0,	QTMU1,	QTMU2,	QTMU3);
	
	// HCM groups

	groupset(MPUH_HCM12_GP, "MPUH to HCM12",  "HCMUX%d, HCMUX%d, HCMUX%d, HCMUX%d",	S1_HCM12, 
																					S2_HCM0, 
																					S3_HCM4, 
																					S4_HCM8);
		
	groupset(MPU_HCM13_GP, "MPU to HCM13",  "HCMUX%d, HCMUX%d, HCMUX%d, HCMUX%d",	S1_HCM13, 
																					S2_HCM1, 
																					S3_HCM5, 
																					S4_HCM9);

	groupset(MPUH_HCM14_GP, "MPUH to HCM14",  "HCMUX%d, HCMUX%d, HCMUX%d, HCMUX%d",	S1_HCM14, 
																					S2_HCM2, 
																					S3_HCM6, 
																					S4_HCM10);

	groupset(MPU_HCM15_GP, "MPU to HCM15",  "HCMUX%d, HCMUX%d, HCMUX%d, HCMUX%d",	S1_HCM15, 
																					S2_HCM3, 
																					S3_HCM7, 
																					S4_HCM11);

	//DPIN groups
	//dpingroup( "SPI_Inputs", "MOSI, PWM, FG, CS" );

	//dpingroup( "I2C_Inputs", "PWM, FG" );

	dpingroup( "ALL_DPINS", "SENP, SENN, OUTA, OUTB, OUTC, PWM, GPBUF, nFLT, ROSC, NC0, NC1, NC2, CS, MOSI" );

	// Contact groups
	//AJ added CONTACT_APU group for continuity tests
	//groupset ( CONTACT_APU,"CONTACT_APU",	"APU12_%d,APU12_%d,APU12_%d,APU12_%d,APU12_%d,APU12_%d,APU12_%d,APU12_%d,APU12_%d,APU12_%d,APU12_%d, \
	//										 APU12_%d,APU12_%d,APU12_%d,APU12_%d,APU12_%d,APU12_%d,APU12_%d,APU12_%d,APU12_%d,APU12_%d, \
	//										 APU12_%d,APU12_%d,APU12_%d,APU12_%d,APU12_%d,APU12_%d,APU12_%d,APU12_%d,APU12_%d,APU12_%d,APU12_%d, \
	//										 APU12_%d,APU12_%d,APU12_%d,APU12_%d,APU12_%d,APU12_%d,APU12_%d,APU12_%d,APU12_%d,APU12_%d, \
	//										 APU12_%d,APU12_%d,APU12_%d,APU12_%d,APU12_%d,APU12_%d,APU12_%d,APU12_%d,APU12_%d,APU12_%d,APU12_%d, \
	//										 APU12_%d,APU12_%d,APU12_%d,APU12_%d,APU12_%d,APU12_%d,APU12_%d,APU12_%d,APU12_%d,APU12_%d, \
	//										 APU12_%d,APU12_%d,APU12_%d,APU12_%d,APU12_%d,APU12_%d,APU12_%d,APU12_%d,APU12_%d,APU12_%d,APU12_%d, \
	//										 APU12_%d,APU12_%d,APU12_%d,APU12_%d,APU12_%d,APU12_%d,APU12_%d,APU12_%d,APU12_%d,APU12_%d", 
	//										 GLA_APU12_S1,	nFLT_APU22_S1, SENN_APU20_S1, FGRD_APU18_S1, PWM_APU6_S1, GLC_APU14_S1, GHC_APU10_S1, CC_APU5_S1, VIN_APU21_S1, VBB_APU11_S1, SW_APU19_S1,
	//										 VBIAS_APU16_S1, VREF_APU7_S1, ROSC_APU23_S1, SENN_APU15_S1, SENP_APU17_S1, GLB_APU13_S1, GHB_APU9_S1, CB_APU4_S1, CA_APU3_S1, GHA_APU8_S1,
	//										 GLA_APU12_S2,	nFLT_APU22_S2, SENN_APU20_S2, FGRD_APU18_S2, PWM_APU6_S2, GLC_APU14_S2, GHC_APU10_S2, CC_APU5_S2, VIN_APU21_S2, VBB_APU11_S2, SW_APU19_S2,
	//										 VBIAS_APU16_S2, VREF_APU7_S2, ROSC_APU23_S2, SENN_APU15_S2, SENP_APU17_S2, GLB_APU13_S2, GHB_APU9_S2, CB_APU4_S2, CA_APU3_S2, GHA_APU8_S2,
	//										 GLA_APU12_S3,	nFLT_APU22_S3, SENN_APU20_S3, FGRD_APU18_S3, PWM_APU6_S3, GLC_APU14_S3, GHC_APU10_S3, CC_APU5_S3, VIN_APU21_S3, VBB_APU11_S3, SW_APU19_S3,
	//										 VBIAS_APU16_S3, VREF_APU7_S3, ROSC_APU23_S3, SENN_APU15_S3, SENP_APU17_S3, GLB_APU13_S3, GHB_APU9_S3, CB_APU4_S3, CA_APU3_S3, GHA_APU8_S3,
	//										 GLA_APU12_S4,	nFLT_APU22_S4, SENN_APU20_S4, FGRD_APU18_S4, PWM_APU6_S4, GLC_APU14_S4, GHC_APU10_S4, CC_APU5_S4, VIN_APU21_S4, VBB_APU11_S4, SW_APU19_S4,
	//										 VBIAS_APU16_S4, VREF_APU7_S4, ROSC_APU23_S4, SENN_APU15_S4, SENP_APU17_S4, GLB_APU13_S4, GHB_APU9_S4, CB_APU4_S4, CA_APU3_S4, GHA_APU8_S4 );

	//groupset ( CONTACT_Sx,"CONTACT_Sx",		"APU12_%d,APU12_%d,APU12_%d, \
	//										 APU12_%d,APU12_%d,APU12_%d, \
	//										 APU12_%d,APU12_%d,APU12_%d, \
	//										 APU12_%d,APU12_%d,APU12_%d", 
	//										 SA_APU0_S1, SB_APU1_S1, SC_APU2_S1,
	//										 SA_APU0_S2, SB_APU1_S2, SC_APU2_S2,
	//										 SA_APU0_S3, SB_APU1_S3, SC_APU2_S3,
 //											 SA_APU0_S4, SB_APU1_S4, SC_APU2_S4 );

	//groupset ( CONTACT_GHx,"CONTACT_GHx",	"APU12_%d,APU12_%d,APU12_%d, \
	//										 APU12_%d,APU12_%d,APU12_%d, \
	//										 APU12_%d,APU12_%d,APU12_%d, \
	//										 APU12_%d,APU12_%d,APU12_%d", 
	//										 GHA_APU8_S1, GHB_APU9_S1, GHC_APU10_S1,
	//										 GHA_APU8_S2, GHB_APU9_S2, GHC_APU10_S2,
	//										 GHA_APU8_S3, GHB_APU9_S3, GHC_APU10_S3,
 //											 GHA_APU8_S4, GHB_APU9_S4, GHC_APU10_S4 );

	groupset ( CONTACT_ODD_APU,"CONTACT_ODD_APU",	"APU12_%d,APU12_%d,APU12_%d,APU12_%d,APU12_%d,APU12_%d,APU12_%d,APU12_%d,APU12_%d,APU12_%d, \
													 APU12_%d,APU12_%d,APU12_%d,APU12_%d,APU12_%d,APU12_%d,APU12_%d,APU12_%d,APU12_%d,APU12_%d, \
													 APU12_%d,APU12_%d,APU12_%d,APU12_%d,APU12_%d,APU12_%d,APU12_%d,APU12_%d,APU12_%d,APU12_%d, \
													 APU12_%d,APU12_%d,APU12_%d,APU12_%d,APU12_%d,APU12_%d,APU12_%d,APU12_%d,APU12_%d,APU12_%d", 
													 nFLT_APU4_S1, FG_APU3_S1, CA_APU17_S1, OUTB_APU15_S1, OUTC_APU16_S1, SENP_OUTC_APU12_S1, VREF_APU0_S1, NC1_APU7_S1, ROSC_APU5_S1, CS_APU9_S1,		//set for probe
													 nFLT_APU4_S2, FG_APU3_S2, CA_APU17_S2, OUTB_APU15_S2, OUTC_APU16_S2, SENP_OUTC_APU12_S2, VREF_APU0_S2, NC1_APU7_S2, ROSC_APU5_S2, CS_APU9_S2,		//set for probe
													 nFLT_APU4_S3, FG_APU3_S3, CA_APU17_S3, OUTB_APU15_S3, OUTC_APU16_S3, SENP_OUTC_APU12_S3, VREF_APU0_S3, NC1_APU7_S3, ROSC_APU5_S3, CS_APU9_S3,		//set for probe
 													 nFLT_APU4_S4, FG_APU3_S4, CA_APU17_S4, OUTB_APU15_S4, OUTC_APU16_S4, SENP_OUTC_APU12_S4, VREF_APU0_S4, NC1_APU7_S4, ROSC_APU5_S4, CS_APU9_S4 );	//set for probe

	groupset ( CONTACT_EVEN_APU,"CONTACT_EVEN_APU",	"APU12_%d,APU12_%d,APU12_%d,APU12_%d,APU12_%d,APU12_%d,APU12_%d,APU12_%d,APU12_%d, \
													 APU12_%d,APU12_%d,APU12_%d,APU12_%d,APU12_%d,APU12_%d,APU12_%d,APU12_%d,APU12_%d, \
													 APU12_%d,APU12_%d,APU12_%d,APU12_%d,APU12_%d,APU12_%d,APU12_%d,APU12_%d,APU12_%d, \
													 APU12_%d,APU12_%d,APU12_%d,APU12_%d,APU12_%d,APU12_%d,APU12_%d,APU12_%d,APU12_%d", 
													 PWM_APU2_S1, VREG_APU1_S1, OUTA_APU14_S1, CB_APU18_S1, CC_UNCONNECT_APU19_S1, SENN_APU13_S1, NC2_APU8_S1, NC0_APU6_S1, MOSI_OUTA_APU10_S1,		//set for probe
													 PWM_APU2_S2, VREG_APU1_S2, OUTA_APU14_S2, CB_APU18_S2, CC_UNCONNECT_APU19_S2, SENN_APU13_S2, NC2_APU8_S2, NC0_APU6_S2, MOSI_OUTA_APU10_S2,		//set for probe
 													 PWM_APU2_S3, VREG_APU1_S3, OUTA_APU14_S3, CB_APU18_S3, CC_UNCONNECT_APU19_S3, SENN_APU13_S3, NC2_APU8_S3, NC0_APU6_S3, MOSI_OUTA_APU10_S3,		//set for probe
 													 PWM_APU2_S4, VREG_APU1_S4, OUTA_APU14_S4, CB_APU18_S4, CC_UNCONNECT_APU19_S4, SENN_APU13_S4, NC2_APU8_S4, NC0_APU6_S4, MOSI_OUTA_APU10_S4 );	//set for probe

	//groupset ( GHx_APU_GP,	"GHx_APU_GP",	"APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d",
	//										GHA_APU8_S1, GHB_APU9_S1, GHC_APU10_S1, GHA_APU8_S2, GHB_APU9_S2, GHC_APU10_S2, GHA_APU8_S3, GHB_APU9_S3, GHC_APU10_S1, GHA_APU8_S4, GHB_APU9_S4, GHC_APU10_S4  );

	//groupset ( GLx_APU_GP,	"GLx_APU_GP",	"APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d", 
	//										GLA_APU12_S1, GLB_APU13_S1, GLC_APU14_S1, GLA_APU12_S2, GLB_APU13_S2, GLC_APU14_S2, GLA_APU12_S3, GLB_APU13_S3, GLC_APU14_S3, GLA_APU12_S4, GLB_APU13_S4, GLC_APU14_S4 );

	//groupset ( Sx_APU_GP,	"GLx_APU_GP",	"APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d", 
	//										SA_APU0_S1, SB_APU1_S1, SC_APU2_S1, SA_APU0_S2, SB_APU1_S2, SC_APU2_S2, SA_APU0_S3, SB_APU1_S3, SC_APU2_S3, SA_APU0_S4, SB_APU1_S4, SC_APU2_S4 );

	//groupset ( Cx_APU_GP,	"GLx_APU_GP",	"APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d", 
	//										CA_APU3_S1, CB_APU4_S1, CC_APU5_S1, CA_APU3_S2, CB_APU4_S2, CC_APU5_S2, CA_APU3_S3, CB_APU4_S3, CC_APU5_S3, CA_APU3_S4, CB_APU4_S4, CC_APU5_S4 );

	//groupset ( Gxx_APU_GP,	"GHx_APU_GP",	"APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, \
	//										 APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d",
	//										GHA_APU8_S1, GHB_APU9_S1, GHC_APU10_S1, GLA_APU12_S1, GLB_APU13_S1, GLC_APU14_S1, GHA_APU8_S2, GHB_APU9_S2, GHC_APU10_S2, GLA_APU12_S2, GLB_APU13_S2, GLC_APU14_S2, 
	//										GHA_APU8_S3, GHB_APU9_S3, GHC_APU10_S1, GLA_APU12_S3, GLB_APU13_S3, GLC_APU14_S3, GHA_APU8_S4, GHB_APU9_S4, GHC_APU10_S4, GLA_APU12_S4, GLB_APU13_S4, GLC_APU14_S4  );
	//
	//Logic Input PWM, FG, MOSI, CS
	groupset ( LOGIC_IN_APU_GP,	"LOGIC_IN_APU_GP",	"APU12_%d,APU12_%d,APU12_%d,APU12_%d, \
													 APU12_%d,APU12_%d,APU12_%d,APU12_%d, \
													 APU12_%d,APU12_%d,APU12_%d,APU12_%d, \
													 APU12_%d,APU12_%d,APU12_%d,APU12_%d", 
													 PWM_APU2_S1, FG_APU3_S1, MOSI_OUTA_APU10_S1, CS_APU9_S1,
													 PWM_APU2_S2, FG_APU3_S2, MOSI_OUTA_APU10_S2, CS_APU9_S2,
													 PWM_APU2_S3, FG_APU3_S3, MOSI_OUTA_APU10_S3, CS_APU9_S3,
													 PWM_APU2_S4, FG_APU3_S4, MOSI_OUTA_APU10_S4, CS_APU9_S4);
	//Logic Output nFLT FG
	groupset ( LOGIC_OUT_APU_GP,	"LOGIC_OUT_APU_GP",		 "APU12_%d,APU12_%d, \
															 APU12_%d,APU12_%d, \
															 APU12_%d,APU12_%d, \
															 APU12_%d,APU12_%d",
															 FG_APU3_S1, nFLT_APU4_S1,
															 FG_APU3_S2, nFLT_APU4_S2,
															 FG_APU3_S3, nFLT_APU4_S3,
															 FG_APU3_S4, nFLT_APU4_S4);

	groupset ( LOGIC_All_APU_GP,	"LOGIC_All_APU_GP",	   "APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, \
															APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, \
															APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d, \
															APU12_%d, APU12_%d, APU12_%d, APU12_%d, APU12_%d" ,
															PWM_APU2_S1, FG_APU3_S1, nFLT_APU4_S1, CS_APU9_S1, MOSI_OUTA_APU10_S1,
															PWM_APU2_S2, FG_APU3_S2, nFLT_APU4_S2, CS_APU9_S2, MOSI_OUTA_APU10_S2,
															PWM_APU2_S3, FG_APU3_S3, nFLT_APU4_S3, CS_APU9_S3, MOSI_OUTA_APU10_S3,
															PWM_APU2_S4, FG_APU3_S4, nFLT_APU4_S4, CS_APU9_S4, MOSI_OUTA_APU10_S4 );

	//groupset ( LOGIC_PWM_SENN_nFLT_APU_GP,	"LOGIC_PWM_SENN_nFLT_APU_GP",	   "APU12_%d,APU12_%d, APU12_%d,\
	//																			APU12_%d,APU12_%d, APU12_%d,\
	//																			APU12_%d,APU12_%d, APU12_%d,\
	//																			APU12_%d,APU12_%d, APU12_%d",
	//																			PWM_APU6_S1, SENN_APU20_S1, nFLT_APU22_S1, 
	//																			PWM_APU6_S2, SENN_APU20_S2, nFLT_APU22_S2, 
	//																			PWM_APU6_S3, SENN_APU20_S3, nFLT_APU22_S3, 
	//																			PWM_APU6_S4, SENN_APU20_S4, nFLT_APU22_S4);

}
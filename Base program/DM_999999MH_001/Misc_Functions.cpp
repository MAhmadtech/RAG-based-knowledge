#include	"includes.h"

const int	DATA_W = 32;	//The EEPROM data bit width
const int	SECDED_WD = 7;	//The EEPROM SECDED (ECC+Parity) bit width

//============================================================================================================================
//	NOTES:	 1)	shutdown() can use the arrays in "global_vars.h" to reference the pins of the test-site being failed.   
//				Instead of "hard-coding" constants for each site -- for eaxmple:
//
//					if( site == 1 )
//					{
//						apu12set( VBB_APU_S1, ...
//							:
//					}
//					if( site == 2 )
//					{
//						apu12set( VBB_APU_S21, ...
//							:
//					}
//						:
//					if( site == 4 )
//					{
//						apu12set( VBB_APU_S4, ...
//							:
//					}
//
//				...simply use the array-reference for the pin in a single instance of code that addresses any test-site:
//
//					apu12set( VBBa[site], ...
//						:
//
//			 2) We can use "OnFailSite()" for the general shut-down routine as well (for when testing is complete and sites
//				are still passing).  The resource-table holds the group-number references for the pins in the 'NUM_SITES' 
//				column.  Explicitly call "OnFailSite( NUM_SITES );" or "OnFailSite( MS_ALL );" from "OnTestCompletion()" to
//				have the remaining devices systematically powered-down -- again using the single instance of "clean shut-down"
//				code.
//
//			 3)	If there is a "special" ordering of resource shut-down that needs to be followed for failures during some
//				particular test(s), you can key off <curTestNo> and/or <curSubTestNo> to branch to alternative shut-down code.
//
//			 4)	This hardware has no per-site controls on the CBIT or GPK/GPM relays, so you cannot manage cbits or gpr relays
//				in a per-site fail-mode shut-down.  When <site> is given as NUM_SITES or MS_ALL, however, you know that the
//				testing is complete and you can now manage PIB/DUT hardware relays.
//
//			 4) Be sure to add any new resource references in "global_vars.h" and "externs.h"; find the "Tables of resources"
//				comment-header in the file for more information.
//
int shutdown( int site )
{
	
	//// OnTestCompletion shutdown...	
	if( site==MS_ALL )
	{
		dpinforce( DPU_ALL_PINS, "-------- -------- -------- -------- -------- -------- -------- --------", 1.8, 0.0, MS_ALL );
		dpinforce( "GPBUF", "-", 1.8, 0.0, MS_ALL );
		qmsset( - 1, QMS_OFF, QMS_10KHZ );
		matsiteclr( - 1 );
		hcmuxclr();
		gprclear();
		cbita_open( 0xffff );
		cbitb_open( 0xffff );
		cbitc_open( 0xffff );
		cbitd_open( 0x7fff );

	}
	// Per site shutdown
	else
	{
		switch( test_block )
		{
			 //All datalogs at the end of the test block after all resources are powered down - JV: Why is this comment needed?
			case CONTACT_TESTS:
				apu12set(VREF_APU0_S1 + (site*24), APU12_OFF, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
				apu12set(VREG_APU1_S1 + (site*24), APU12_OFF, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
				apu12set(PWM_APU2_S1 + (site*24), APU12_OFF, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
				apu12set(FG_APU3_S1 + (site*24), APU12_OFF, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
				apu12set(nFLT_APU4_S1 + (site*24), APU12_OFF, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
				apu12set(ROSC_APU5_S1 + (site*24), APU12_OFF, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
				apu12set(NC0_APU6_S1 + (site*24), APU12_OFF, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
				apu12set(NC1_APU7_S1 + (site*24), APU12_OFF, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
				apu12set(NC2_APU8_S1 + (site*24), APU12_OFF, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
				apu12set(CS_APU9_S1 + (site*24), APU12_OFF, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
				apu12set(MOSI_OUTA_APU10_S1 + (site*24), APU12_OFF, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
				apu12set(LSCOMPIN_OUTB_APU11_S1 + (site*24), APU12_OFF, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
				apu12set(SENP_OUTC_APU12_S1 + (site*24), APU12_OFF, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
				apu12set(SENN_APU13_S1 + (site*24), APU12_OFF, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
				apu12set(OUTA_APU14_S1 + (site*24), APU12_OFF, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
				apu12set(OUTB_APU15_S1 + (site*24), APU12_OFF, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
				apu12set(OUTC_APU16_S1 + (site*24), APU12_OFF, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
				apu12set(CA_APU17_S1 + (site*24), APU12_OFF, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
				apu12set(CB_APU18_S1 + (site*24), APU12_OFF, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
				apu12set(CC_UNCONNECT_APU19_S1 + (site*24), APU12_OFF, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
				apu12set(LSCOMPIN_APU20_S1 + (site*24), APU12_OFF, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
				apu12set(LOOP_APU21_S1 + (site*24), APU12_OFF, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
				apu12set(LOOPLS_APU22_S1 + (site*24), APU12_OFF, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
				apu12set(VBB2_NFLT_FG_APU23_S1 + (site*24), APU12_OFF, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );

				sp100set(SPU_list_A[site], SP_OFF, 0.0, SP_10V, SP_100MA);
				sp100set(SPU_list_B[site], SP_OFF, 0.0, SP_10V, SP_100MA);
				sp100set(SPU_list_C[site], SP_OFF, 0.0, SP_10V, SP_100MA);
				sp100set(SPU_list_D[site], SP_OFF, 0.0, SP_10V, SP_100MA);
				break;

			case PRE_CHECK:
				apu12set(VREF_APU0_S1 + (site*24), APU12_OFF, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
				apu12set(VREG_APU1_S1 + (site*24), APU12_OFF, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
				apu12set(PWM_APU2_S1 + (site*24), APU12_OFF, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
				sp100set(SPU_list_B[site], SP_OFF, 0.0, SP_10V, SP_100MA);
				lwait(1 MSEC);

				dpinforce( "PWM", "-", DIG_HI_1p8, DIG_LO, site );
				dpinviset( "PWM", DPIN_OFF, DIG_HI_1p8, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, site );	//Pullup on PWM (SCK) 
				dpinforce( "GPBUF", "-", DIG_HI_3, DIG_LO );
				dpinviset( "GPBUF", DPIN_OFF, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on GPBUF (SDS)
				dpinforce( "NC0", "-", DIG_HI_3, DIG_LO );
				dpinviset( "NC0", DPIN_OFF, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on NC0 (SDS)
				dpinforce( "NC1", "-", DIG_HI_1p8, DIG_LO, site );
				dpinviset( "NC1", DPIN_OFF, DIG_HI_1p8, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, site );	//Pullup on PWM (SCK) 
				dpinforce( "ROSC", "-", DIG_HI_3, DIG_LO );
				dpinviset( "ROSC", DPIN_OFF, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on GPBUF (SDS)
				dpinforce( "SENN", "-", DIG_HI_3, DIG_LO );
				dpinviset( "SENN", DPIN_OFF, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on NC0 (SDS)
				dpinforce( "SENP", "-", DIG_HI_3, DIG_LO );
				dpinviset( "SENP", DPIN_OFF, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on NC0 (SDS)
				dpinforce( "nFLT", "-", DIG_HI_3, DIG_LO );
				dpinviset( "nFLT", DPIN_OFF, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on NC0 (SDS)

				cbitopen(	CBIT_7_GND_to_SENN_Need_to_close_CBIT_12_as_Well,
							CBIT_12_Disconnect_SENP_and_SENN_from_DPINs_and_connect_to_other_resources,
							CBIT_17_Connect_25K_Resistor_to_1ROSC,
							CBIT_33_Connect_a_100Ohm_resistor_between_SENP_and_SENN,
							CBIT_41_Connect_APU_to_PWM );
				gpropenk(	GPK7_Connect_SPU_to_VBB1 );  

				break;

			case SUPPLY_CURRENT:
				apu12set(VREF_APU0_S1 + (site*24), APU12_OFF, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
				apu12set(VREG_APU1_S1 + (site*24), APU12_OFF, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
				apu12set(PWM_APU2_S1 + (site*24), APU12_OFF, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
				apu12set(NC0_APU6_S1 + (site*24), APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
				apu12set(CA_APU17_S1 + (site*24), APU12_OFF, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
				apu12set(CB_APU18_S1 + (site*24), APU12_OFF, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
				apu12set(CC_UNCONNECT_APU19_S1 + (site*24), APU12_OFF, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );

				sp100set(SPU_list_B[site], SP_OFF, 0.0, SP_10V, SP_100MA);
				sp100set(SPU_list_C[site], SP_OFF, 0.0, SP_10V, SP_100MA);

				lwait(1 MSEC);

				dpinforce( "PWM", "-", DIG_HI_1p8, DIG_LO, site );
				dpinviset( "PWM", DPIN_OFF, DIG_HI_1p8, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, site );	//Pullup on PWM (SCK) 
				dpinforce( "GPBUF", "-", DIG_HI_3, DIG_LO );
				dpinviset( "GPBUF", DPIN_OFF, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on GPBUF (SDS)
				dpinforce( "NC0", "-", DIG_HI_3, DIG_LO );
				dpinviset( "NC0", DPIN_OFF, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on NC0 (SDS)
				dpinforce( "NC1", "-", DIG_HI_1p8, DIG_LO, site );
				dpinviset( "NC1", DPIN_OFF, DIG_HI_1p8, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, site );	//Pullup on PWM (SCK) 
				dpinforce( "ROSC", "-", DIG_HI_3, DIG_LO );
				dpinviset( "ROSC", DPIN_OFF, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on GPBUF (SDS)
				dpinforce( "SENN", "-", DIG_HI_3, DIG_LO );
				dpinviset( "SENN", DPIN_OFF, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on NC0 (SDS)
				dpinforce( "SENP", "-", DIG_HI_3, DIG_LO );
				dpinviset( "SENP", DPIN_OFF, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on NC0 (SDS)
				dpinforce( "nFLT", "-", DIG_HI_3, DIG_LO );
				dpinviset( "nFLT", DPIN_OFF, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on NC0 (SDS)


				cbitopen(	CBIT_7_GND_to_SENN_Need_to_close_CBIT_12_as_Well,
							CBIT_8_Disconnect_OUTX_from_buffers_to_use_other_resources,
							CBIT_9_SPU_to_CA,
							CBIT_10_SPU_to_CB,
							CBIT_11_SPU_to_CC,
							CBIT_12_Disconnect_SENP_and_SENN_from_DPINs_and_connect_to_other_resources,
							CBIT_13_Connect_SPULS_to_OUTB_Need_to_close_cbit_8_first,
							CBIT_14_Connect_SPULS_to_OUTC_Need_to_close_cbit_8_first,
							CBIT_16_Connect_APU_to_nFLT_and_disconnect_nFLTBUF,
							CBIT_17_Connect_25K_Resistor_to_1ROSC,
							CBIT_33_Connect_a_100Ohm_resistor_between_SENP_and_SENN,
							CBIT_34_Connect_APUs_to_CA_CB_and_CC,
							CBIT_35_Connect_SPU_to_VREG,
							CBIT_41_Connect_APU_to_PWM,
							CBIT_48_Connect_APU_To_OP_AMP_Loop_And_connect_SPU_to_OUTA,
							CBIT_54_Connect_SPU_to_VBB);
				//cbitopen(	CBIT_29_Connect_QMS_to_OUTA,																//Need to make sure that the DPIN isn't going to be connected after the mod
				//			CBIT_30_Connect_QMS_to_OUTB,
				//			CBIT_31_Connect_QMS_to_OUTC );

				gpropenk(	GPK7_Connect_SPU_to_VBB1, 
							GPK26_SPUL3_31_to_GND_or_DIF );  

				break;

			case TRIM_SIMS:
				sp100set(SPU_list_B[site], SP_FV, 0.0, SP_10V, SP_20MA);

				apu12set( ROSC_APU5_S1 + (site*24),				APU12_FV, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI ); //Pre-condition ROSC pin
				apu12set( NC0_APU6_S1 + (site*24),				APU12_FV, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
				apu12set( LSCOMPIN_OUTB_APU11_S1 + (site*24),	APU12_FV, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
				apu12set( SENP_OUTC_APU12_S1 + (site*24),		APU12_FV, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
				apu12set( SENN_APU13_S1 + (site*24),			APU12_FV, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );


				lwait(1 MSEC);

				sp100set(SPU_list_B[site], SP_OFF, 0.0, SP_10V, SP_20MA);
 
				apu12set( VREF_APU0_S1 + (site*24),				APU12_OFF, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
				apu12set( ROSC_APU5_S1 + (site*24),				APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI ); //Pre-condition ROSC pin
				apu12set( NC0_APU6_S1 + (site*24),				APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
				apu12set( LSCOMPIN_OUTB_APU11_S1 + (site*24),	APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
				apu12set( SENP_OUTC_APU12_S1 + (site*24),		APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
				apu12set( SENN_APU13_S1 + (site*24),			APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );

				dpinforce( "PWM", "-", DIG_HI_1p8, DIG_LO, site );
				dpinviset( "PWM", DPIN_OFF, DIG_HI_1p8, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, site );	//Pullup on PWM (SCK) 
				dpinforce( "GPBUF", "-", DIG_HI_3, DIG_LO );
				dpinviset( "GPBUF", DPIN_OFF, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on GPBUF (SDS)
				dpinforce( "NC0", "-", DIG_HI_3, DIG_LO );
				dpinviset( "NC0", DPIN_OFF, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on NC0 (SDS)
				dpinforce( "NC1", "-", DIG_HI_1p8, DIG_LO, site );
				dpinviset( "NC1", DPIN_OFF, DIG_HI_1p8, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, site );	//Pullup on PWM (SCK) 
				dpinforce( "ROSC", "-", DIG_HI_3, DIG_LO );
				dpinviset( "ROSC", DPIN_OFF, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on GPBUF (SDS)
				dpinforce( "SENN", "-", DIG_HI_3, DIG_LO );
				dpinviset( "SENN", DPIN_OFF, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on NC0 (SDS)
				dpinforce( "SENP", "-", DIG_HI_3, DIG_LO );
				dpinviset( "SENP", DPIN_OFF, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on NC0 (SDS)
				dpinforce( "nFLT", "-", DIG_HI_3, DIG_LO );
				dpinviset( "nFLT", DPIN_OFF, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on NC0 (SDS)
				dpinforce( "OUTC", "-", DIG_HI_3, DIG_LO );
				dpinviset( "OUTC", DPIN_OFF, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on NC0 (SDS)

				//turn off PLL settings
				qtmumode( QTMU_GP , QTMU_OFF, QTMU_ARMOUTOFF ); //Turn off QTMU

				gpropenk(	GPK7_Connect_SPU_to_VBB1 ); //connect SPU to VBB1
				cbitopen(	CBIT_12_Disconnect_SENP_and_SENN_from_DPINs_and_connect_to_other_resources,					//Set SENP/SENN back to default and connect them to DPINS
							CBIT_17_Connect_25K_Resistor_to_1ROSC,														//Connect 25K resistor to ROSC
							CBIT_19_Connect_NC0BUF_to_NC0_and_Disconnect_APU_and_Connect_QMS_to_nFLT_if_CBIT_16_is_on,	//Connect DPIN to NC0
							CBIT_33_Connect_a_100Ohm_resistor_between_SENP_and_SENN,									//Short SENN to SENP
							CBIT_45_Connect_to_comparator_and_disconnect_DPIN_from_NC0BUF,								//Connect DPIN to comparator
							CBIT_62_Connect_APU_to_SENN_and_APU_to_SENP );												//Disconnect SENN and SENP APUs

				
				lwait( 1 MSEC );
				//Connect DPIN to comparator

				break;

			case EE_CHECK:
				sp100set(SPU_list_B[site], SP_FV, 0.0, SP_10V, SP_20MA);

				apu12set( ROSC_APU5_S1 + (site*24),				APU12_FV, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI ); //Pre-condition ROSC pin
				apu12set( NC0_APU6_S1 + (site*24),				APU12_FV, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
				apu12set( LSCOMPIN_OUTB_APU11_S1 + (site*24),	APU12_FV, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
				apu12set( SENP_OUTC_APU12_S1 + (site*24),		APU12_FV, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
				apu12set( SENN_APU13_S1 + (site*24),			APU12_FV, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );


				lwait(1 MSEC);

				sp100set(SPU_list_B[site], SP_OFF, 0.0, SP_10V, SP_20MA);
 
				apu12set( VREF_APU0_S1 + (site*24),				APU12_OFF, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
				apu12set( ROSC_APU5_S1 + (site*24),				APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI ); //Pre-condition ROSC pin
				apu12set( NC0_APU6_S1 + (site*24),				APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
				apu12set( LSCOMPIN_OUTB_APU11_S1 + (site*24),	APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
				apu12set( SENP_OUTC_APU12_S1 + (site*24),		APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
				apu12set( SENN_APU13_S1 + (site*24),			APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );

				dpinforce( "PWM", "-", DIG_HI_1p8, DIG_LO, site );
				dpinviset( "PWM", DPIN_OFF, DIG_HI_1p8, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, site );	//Pullup on PWM (SCK) 
				dpinforce( "GPBUF", "-", DIG_HI_3, DIG_LO );
				dpinviset( "GPBUF", DPIN_OFF, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on GPBUF (SDS)
				dpinforce( "NC0", "-", DIG_HI_3, DIG_LO );
				dpinviset( "NC0", DPIN_OFF, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on NC0 (SDS)
				dpinforce( "NC1", "-", DIG_HI_1p8, DIG_LO, site );
				dpinviset( "NC1", DPIN_OFF, DIG_HI_1p8, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, site );	//Pullup on PWM (SCK) 
				dpinforce( "ROSC", "-", DIG_HI_3, DIG_LO );
				dpinviset( "ROSC", DPIN_OFF, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on GPBUF (SDS)
				dpinforce( "SENN", "-", DIG_HI_3, DIG_LO );
				dpinviset( "SENN", DPIN_OFF, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on NC0 (SDS)
				dpinforce( "SENP", "-", DIG_HI_3, DIG_LO );
				dpinviset( "SENP", DPIN_OFF, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on NC0 (SDS)
				dpinforce( "nFLT", "-", DIG_HI_3, DIG_LO );
				dpinviset( "nFLT", DPIN_OFF, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on NC0 (SDS)

				//turn off PLL settings
				qtmumode( QTMU_GP , QTMU_OFF, QTMU_ARMOUTOFF ); //Turn off QTMU

				gpropenk(	GPK7_Connect_SPU_to_VBB1 ); //connect SPU to VBB1
				cbitopen(	CBIT_12_Disconnect_SENP_and_SENN_from_DPINs_and_connect_to_other_resources,					//Set SENP/SENN back to default and connect them to DPINS
							CBIT_17_Connect_25K_Resistor_to_1ROSC,														//Connect 25K resistor to ROSC
							CBIT_19_Connect_NC0BUF_to_NC0_and_Disconnect_APU_and_Connect_QMS_to_nFLT_if_CBIT_16_is_on,	//Connect DPIN to NC0
							CBIT_33_Connect_a_100Ohm_resistor_between_SENP_and_SENN,									//Short SENN to SENP
							CBIT_45_Connect_to_comparator_and_disconnect_DPIN_from_NC0BUF,								//Connect DPIN to comparator
							CBIT_62_Connect_APU_to_SENN_and_APU_to_SENP );												//Disconnect SENN and SENP APUs

				
				lwait( 1 MSEC );
				//Connect DPIN to comparator

				break;

			case RAM_Verification:

				sp100set(SPU_list_B[site], SP_FV, 0.0, SP_10V, SP_20MA);

				lwait(1 MSEC);

				sp100set(SPU_list_B[site], SP_OFF, 0.0, SP_10V, SP_20MA);

				dpinforce( "PWM", "-", DIG_HI_1p8, DIG_LO, site );
				dpinviset( "PWM", DPIN_OFF, DIG_HI_1p8, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, site );	//Pullup on PWM (SCK) 
				dpinforce( "GPBUF", "-", DIG_HI_3, DIG_LO );
				dpinviset( "GPBUF", DPIN_OFF, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on GPBUF (SDS)
				dpinforce( "NC0", "-", DIG_HI_3, DIG_LO );
				dpinviset( "NC0", DPIN_OFF, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on NC0 (SDS)
				dpinforce( "NC1", "-", DIG_HI_1p8, DIG_LO, site );
				dpinviset( "NC1", DPIN_OFF, DIG_HI_1p8, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, site );	//Pullup on PWM (SCK) 
				dpinforce( "ROSC", "-", DIG_HI_3, DIG_LO );
				dpinviset( "ROSC", DPIN_OFF, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on GPBUF (SDS)
				dpinforce( "SENN", "-", DIG_HI_3, DIG_LO );
				dpinviset( "SENN", DPIN_OFF, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on NC0 (SDS)
				dpinforce( "SENP", "-", DIG_HI_3, DIG_LO );
				dpinviset( "SENP", DPIN_OFF, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on NC0 (SDS)
				dpinforce( "nFLT", "-", DIG_HI_3, DIG_LO );
				dpinviset( "nFLT", DPIN_OFF, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on NC0 (SDS)

				gpropenk(	GPK7_Connect_SPU_to_VBB1 ); //connect SPU to VBB1
				cbitopen(	CBIT_17_Connect_25K_Resistor_to_1ROSC,						//connect 25K resistor to ROSC
							CBIT_33_Connect_a_100Ohm_resistor_between_SENP_and_SENN );	//short SENN to SENP

				break;

			case RDSON_TESTS:

				sp100set(SPU_list_B[site], SP_FV, 0.0, SP_10V, SP_20MA);

				lwait(1 MSEC);

				sp100set(SPU_list_B[site], SP_OFF, 0.0, SP_10V, SP_20MA);

				mpuset( MPU_list[site], MPU_OFF, MPU_10V_4A, 0, 0, 0 );

				cbitopen(	CBIT_7_GND_to_SENN_Need_to_close_CBIT_12_as_Well,
							CBIT_8_Disconnect_OUTX_from_buffers_to_use_other_resources,
							CBIT_12_Disconnect_SENP_and_SENN_from_DPINs_and_connect_to_other_resources,
							CBIT_17_Connect_25K_Resistor_to_1ROSC,
							//CBIT_29_Connect_QMS_to_OUTA,	//Need to make sure that the DPIN isn't going to be connected after the mod
							//CBIT_30_Connect_QMS_to_OUTB,
							//CBIT_31_Connect_QMS_to_OUTC,
							CBIT_33_Connect_a_100Ohm_resistor_between_SENP_and_SENN);
				gpropenk(	GPK7_Connect_SPU_to_VBB1,							//Disconnect SPU from VBB1
							GPK15_MPU88_90_HIGHSIDE_HCM13_5_LOWSIDE_HCM13_5);	//Disconnect the low side of the MPU from OUTX

				break;

			case TRIM_VALIDATE:
				sp100set(SPU_list_B[site], SP_FV, 0.0, SP_10V, SP_20MA);

				apu12set( ROSC_APU5_S1 + (site*24),				APU12_FV, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI ); //Pre-condition ROSC pin
				apu12set( NC0_APU6_S1 + (site*24),				APU12_FV, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
				apu12set( LSCOMPIN_OUTB_APU11_S1 + (site*24),	APU12_FV, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
				apu12set( SENP_OUTC_APU12_S1 + (site*24),		APU12_FV, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
				apu12set( SENN_APU13_S1 + (site*24),			APU12_FV, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );


				lwait(1 MSEC);

				sp100set(SPU_list_B[site], SP_OFF, 0.0, SP_10V, SP_20MA);
 
				apu12set( VREF_APU0_S1 + (site*24),				APU12_OFF, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
				apu12set( ROSC_APU5_S1 + (site*24),				APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI ); //Pre-condition ROSC pin
				apu12set( NC0_APU6_S1 + (site*24),				APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
				apu12set( LSCOMPIN_OUTB_APU11_S1 + (site*24),	APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
				apu12set( SENP_OUTC_APU12_S1 + (site*24),		APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
				apu12set( SENN_APU13_S1 + (site*24),			APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );

				dpinforce( "PWM", "-", DIG_HI_1p8, DIG_LO, site );
				dpinviset( "PWM", DPIN_OFF, DIG_HI_1p8, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, site );	//Pullup on PWM (SCK) 
				dpinforce( "GPBUF", "-", DIG_HI_3, DIG_LO );
				dpinviset( "GPBUF", DPIN_OFF, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on GPBUF (SDS)
				dpinforce( "NC0", "-", DIG_HI_3, DIG_LO );
				dpinviset( "NC0", DPIN_OFF, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on NC0 (SDS)
				dpinforce( "NC1", "-", DIG_HI_1p8, DIG_LO, site );
				dpinviset( "NC1", DPIN_OFF, DIG_HI_1p8, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, site );	//Pullup on PWM (SCK) 
				dpinforce( "ROSC", "-", DIG_HI_3, DIG_LO );
				dpinviset( "ROSC", DPIN_OFF, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on GPBUF (SDS)
				dpinforce( "SENN", "-", DIG_HI_3, DIG_LO );
				dpinviset( "SENN", DPIN_OFF, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on NC0 (SDS)
				dpinforce( "SENP", "-", DIG_HI_3, DIG_LO );
				dpinviset( "SENP", DPIN_OFF, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on NC0 (SDS)
				dpinforce( "nFLT", "-", DIG_HI_3, DIG_LO );
				dpinviset( "nFLT", DPIN_OFF, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on NC0 (SDS)

				//turn off PLL settings
				qtmumode( QTMU_GP , QTMU_OFF, QTMU_ARMOUTOFF ); //Turn off QTMU

				gpropenk(	GPK7_Connect_SPU_to_VBB1 ); //connect SPU to VBB1
				cbitopen(	CBIT_12_Disconnect_SENP_and_SENN_from_DPINs_and_connect_to_other_resources,					//Set SENP/SENN back to default and connect them to DPINS
							CBIT_17_Connect_25K_Resistor_to_1ROSC,														//Connect 25K resistor to ROSC
							CBIT_19_Connect_NC0BUF_to_NC0_and_Disconnect_APU_and_Connect_QMS_to_nFLT_if_CBIT_16_is_on,	//Connect DPIN to NC0
							CBIT_33_Connect_a_100Ohm_resistor_between_SENP_and_SENN,									//Short SENN to SENP
							CBIT_45_Connect_to_comparator_and_disconnect_DPIN_from_NC0BUF,								//Connect DPIN to comparator
							CBIT_62_Connect_APU_to_SENN_and_APU_to_SENP );												//Disconnect SENN and SENP APUs

				lwait( 1 MSEC );
				break;
	//	
			case SCAN_TESTS:

				sp100set(SPU_list_B[site], SP_FV, 0.0, SP_10V, SP_20MA);

				lwait(1 MSEC);

				apu12set( VREF_APU0_S1 + (site*24),				APU12_OFF, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
				apu12set( VREG_APU1_S1 + (site*24),				APU12_OFF, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );

				sp100set(SPU_list_B[site], SP_OFF, 0.0, SP_10V, SP_20MA);

				dpinforce( "MOSI", "-", DIG_HI_1p8, DIG_LO, site );
				dpinviset( "MOSI", DPIN_OFF, DIG_HI_1p8, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, site );	//Pullup on PWM (SCK) 
				dpinforce( "CS", "-", DIG_HI_1p8, DIG_LO, site );
				dpinviset( "CS", DPIN_OFF, DIG_HI_1p8, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, site );	//Pullup on PWM (SCK) 
				dpinforce( "PWM", "-", DIG_HI_1p8, DIG_LO, site );
				dpinviset( "PWM", DPIN_OFF, DIG_HI_1p8, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, site );	//Pullup on PWM (SCK) 
				dpinforce( "GPBUF", "-", DIG_HI_3, DIG_LO );
				dpinviset( "GPBUF", DPIN_OFF, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on GPBUF (SDS)
				dpinforce( "NC0", "-", DIG_HI_3, DIG_LO );
				dpinviset( "NC0", DPIN_OFF, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on NC0 (SDS)
				dpinforce( "NC1", "-", DIG_HI_1p8, DIG_LO, site );
				dpinviset( "NC1", DPIN_OFF, DIG_HI_1p8, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, site );	//Pullup on PWM (SCK) 
				dpinforce( "ROSC", "-", DIG_HI_3, DIG_LO );
				dpinviset( "ROSC", DPIN_OFF, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on GPBUF (SDS)
				dpinforce( "SENN", "-", DIG_HI_3, DIG_LO );
				dpinviset( "SENN", DPIN_OFF, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on NC0 (SDS)
				dpinforce( "SENP", "-", DIG_HI_3, DIG_LO );
				dpinviset( "SENP", DPIN_OFF, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on NC0 (SDS)
				dpinforce( "nFLT", "-", DIG_HI_3, DIG_LO );
				dpinviset( "nFLT", DPIN_OFF, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on NC0 (SDS)

				break;

				case VSENSE_TESTS:

				sp100set(SPU_list_A[site], SP_FV, 0.0, SP_10V, SP_20MA);
				sp100set(SPU_list_B[site], SP_FV, 0.0, SP_10V, SP_20MA);
				lwait(1 MSEC);
				sp100set(SPU_list_A[site], SP_OFF, 0.0, SP_10V, SP_20MA);
				sp100set(SPU_list_B[site], SP_OFF, 0.0, SP_10V, SP_20MA);

				dpinforce( "MOSI", "-", DIG_HI_1p8, DIG_LO, site );
				dpinviset( "MOSI", DPIN_OFF, DIG_HI_1p8, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, site );	//Pullup on PWM (SCK) 
				dpinforce( "CS", "-", DIG_HI_1p8, DIG_LO, site );
				dpinviset( "CS", DPIN_OFF, DIG_HI_1p8, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, site );	//Pullup on PWM (SCK) 
				dpinforce( "PWM", "-", DIG_HI_1p8, DIG_LO, site );
				dpinviset( "PWM", DPIN_OFF, DIG_HI_1p8, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, site );	//Pullup on PWM (SCK) 
				dpinforce( "GPBUF", "-", DIG_HI_3, DIG_LO );
				dpinviset( "GPBUF", DPIN_OFF, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on GPBUF (SDS)
				dpinforce( "NC0", "-", DIG_HI_3, DIG_LO );
				dpinviset( "NC0", DPIN_OFF, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on NC0 (SDS)
				dpinforce( "NC1", "-", DIG_HI_1p8, DIG_LO, site );
				dpinviset( "NC1", DPIN_OFF, DIG_HI_1p8, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, site );	//Pullup on PWM (SCK) 
				dpinforce( "ROSC", "-", DIG_HI_3, DIG_LO );
				dpinviset( "ROSC", DPIN_OFF, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on GPBUF (SDS)
				dpinforce( "SENN", "-", DIG_HI_3, DIG_LO );
				dpinviset( "SENN", DPIN_OFF, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on NC0 (SDS)
				dpinforce( "SENP", "-", DIG_HI_3, DIG_LO );
				dpinviset( "SENP", DPIN_OFF, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on NC0 (SDS)
				dpinforce( "nFLT", "-", DIG_HI_3, DIG_LO );
				dpinviset( "nFLT", DPIN_OFF, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on NC0 (SDS)


				break;

			case LOGIC_IO_TESTS:

				sp100set(SPU_list_B[site], SP_FV, 0.0, SP_10V, SP_20MA);
				apu12set( VREF_APU0_S1 + (site*24), APU12_FV, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );

				lwait(1 MSEC);

				apu12set( VREF_APU0_S1 + (site*24),				APU12_OFF, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
				sp100set(SPU_list_B[site], SP_OFF, 0.0, SP_10V, SP_20MA);

				dpinforce( "MOSI", "-", DIG_HI_1p8, DIG_LO, site );
				dpinviset( "MOSI", DPIN_OFF, DIG_HI_1p8, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, site );	//Pullup on PWM (SCK) 
				dpinforce( "CS", "-", DIG_HI_1p8, DIG_LO, site );
				dpinviset( "CS", DPIN_OFF, DIG_HI_1p8, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, site );	//Pullup on PWM (SCK) 
				dpinforce( "PWM", "-", DIG_HI_1p8, DIG_LO, site );
				dpinviset( "PWM", DPIN_OFF, DIG_HI_1p8, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, site );	//Pullup on PWM (SCK) 
				dpinforce( "GPBUF", "-", DIG_HI_3, DIG_LO );
				dpinviset( "GPBUF", DPIN_OFF, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, site );	//Pullup on GPBUF (SDS)
				dpinforce( "NC0", "-", DIG_HI_3, DIG_LO );
				dpinviset( "NC0", DPIN_OFF, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, site );	//Pullup on NC0 (SDS)
				dpinforce( "NC1", "-", DIG_HI_1p8, DIG_LO, site );
				dpinviset( "NC1", DPIN_OFF, DIG_HI_1p8, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, site );	//Pullup on PWM (SCK) 
				dpinforce( "ROSC", "-", DIG_HI_3, DIG_LO );
				dpinviset( "ROSC", DPIN_OFF, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, site );	//Pullup on GPBUF (SDS)
				dpinforce( "SENN", "-", DIG_HI_3, DIG_LO );
				dpinviset( "SENN", DPIN_OFF, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, site );	//Pullup on NC0 (SDS)
				dpinforce( "SENP", "-", DIG_HI_3, DIG_LO );
				dpinviset( "SENP", DPIN_OFF, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, site );	//Pullup on NC0 (SDS)
				dpinforce( "nFLT", "-", DIG_HI_3, DIG_LO );
				dpinviset( "nFLT", DPIN_OFF, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, site );	//Pullup on NC0 (SDS)

				break;

	//		case INTERNAL_REG_TESTS:
	//			qmsset( QMSA_list[site], QMS_OFF, QMS_10KHZ );	// QMS on 1.8V VREF
	//			apu12set(VREF_APU7_S1 + (site*24), APU12_FV, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	//			apu12set(VREF_APU7_S1 + (site*24), APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	//			apu12set(VIN_APU21_S1 + (site*24), APU12_OFF, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	//			apu12set(VBIAS_APU16_S1 + (site*24), APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	//			sp100set(SPU_list_D[site], SP_OFF, 0.0, SP_100V, SP_100MA );	//VBB
	//			apu12set(nFLT_APU22_S1 + (site*24), APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );				
	//			lwait(1 MSEC);

	//			dpinforce( "PWM", "-", DIG_HI_1p8, DIG_LO, site  );
	//			dpinviset( "PWM", DPIN_OFF, DIG_HI_1p8, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, site );	//Pullup on PWM (SCK)

	//			dpinforce( "GPBUF", "-", 1.8, 0.0, site );
	//			dpinviset( DPU_ALL_PINS, DPIN_OFF, 0.0, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, site );

	//			break;

			case GATE_TIMING_TESTS:
				//dpinviset("nFLT", DPIN_OFF, 1.2, DPIN_8V, DPIN_8UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );
				dpinviset( "PWM", DPIN_OFF, DPIN_IGNORE_LEVEL, DPIN_8V, DPIN_2MA , DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, site );
				//dpinforce( "PWM", "0", DIG_HI_1p8, DIG_LO );

				apu12set(	MOSI_OUTA_APU10_S1		+ (site*24), APU12_FV, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
				apu12set(	ROSC_APU5_S1			+ (site*24), APU12_FV, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
				apu12set(	SENP_OUTC_APU12_S1		+ (site*24), APU12_FV, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
				apu12set(	LOOP_APU21_S1			+ (site*24), APU12_FV, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
				apu12set(	LSCOMPIN_OUTB_APU11_S1	+ (site*24), APU12_FV, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
				apu12set(	VREF_APU0_S1			+ (site*24), APU12_FV, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );

				apu12set(	CA_APU17_S1				+ (site*24), APU12_OFF, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
				apu12set(	CB_APU18_S1				+ (site*24), APU12_OFF, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
				apu12set(	CC_UNCONNECT_APU19_S1	+ (site*24), APU12_OFF, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );

				apu12set(	MOSI_OUTA_APU10_S1		+ (site*24), APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
				apu12set(	ROSC_APU5_S1			+ (site*24), APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
				apu12set(	SENP_OUTC_APU12_S1		+ (site*24), APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
				apu12set(	LOOP_APU21_S1			+ (site*24), APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
				apu12set(	LSCOMPIN_OUTB_APU11_S1	+ (site*24), APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
				apu12set(	VREF_APU0_S1			+ (site*24), APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );

				dpinforce( "PWM", "-", DIG_HI_1p8, DIG_LO, site );
				dpinviset( "PWM", DPIN_OFF, DIG_HI_1p8, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, site );	//Pullup on PWM (SCK) 
				dpinforce( "GPBUF", "-", DIG_HI_3, DIG_LO );
				dpinviset( "GPBUF", DPIN_OFF, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, site );	//Pullup on GPBUF (SDS)
				dpinforce( "NC0", "-", DIG_HI_3, DIG_LO );
				dpinviset( "NC0", DPIN_OFF, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, site );	//Pullup on NC0 (SDS)
				dpinforce( "NC1", "-", DIG_HI_1p8, DIG_LO, site );
				dpinviset( "NC1", DPIN_OFF, DIG_HI_1p8, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, site );	//Pullup on PWM (SCK) 
				dpinforce( "ROSC", "-", DIG_HI_3, DIG_LO );
				dpinviset( "ROSC", DPIN_OFF, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, site );	//Pullup on GPBUF (SDS)
				dpinforce( "SENN", "-", DIG_HI_3, DIG_LO );
				dpinviset( "SENN", DPIN_OFF, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, site );	//Pullup on NC0 (SDS)
				dpinforce( "SENP", "-", DIG_HI_3, DIG_LO );
				dpinviset( "SENP", DPIN_OFF, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, site );	//Pullup on NC0 (SDS)
				dpinforce( "nFLT", "-", DIG_HI_3, DIG_LO );
				dpinviset( "nFLT", DPIN_OFF, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, site );	//Pullup on NC0 (SDS)

				sp100set(SPU_list_B[site], SP_FV, 0.0, SP_100V, SP_100MA ); //VBB
				sp100set(SPU_list_B[site], SP_OFF, 0.0, SP_100V, SP_100MA );	
			
				qtmumode( QTMU_GP , QTMU_OFF, QTMU_ARMOUTOFF ); //Turn off QTMU

				break;

	//		case GATE_DRIVE_TESTS:
	//			//dpinviset("nFLT", DPIN_OFF, 1.2, DPIN_8V, DPIN_8UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );
	//			dpinviset( "PWM", DPIN_OFF, DPIN_IGNORE_LEVEL, DPIN_8V, DPIN_2MA , DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, site );
	//			//dpinforce( "PWM", "0", DIG_HI_1p8, DIG_LO )
	//			apu12set(CA_APU3_S1 + (site*24), APU12_FV, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	//			apu12set(CA_APU3_S1 + (site*24), APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

	//			apu12set(CB_APU4_S1 + (site*24), APU12_FV, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	//			apu12set(CB_APU4_S1 + (site*24), APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

	//			apu12set(CC_APU5_S1 + (site*24), APU12_FV, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	//			apu12set(CC_APU5_S1 + (site*24), APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

	//			apu12set(SA_APU0_S1 + (site*24), APU12_FV, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	//			apu12set(SA_APU0_S1 + (site*24), APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

	//			apu12set(SB_APU1_S1 + (site*24), APU12_FV, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	//			apu12set(SB_APU1_S1 + (site*24), APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

	//			apu12set(SC_APU2_S1 + (site*24), APU12_FV, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	//			apu12set(SC_APU2_S1 + (site*24), APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

	//			apu12set(VREF_APU7_S1 + (site*24), APU12_FV, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	//			apu12set(VREF_APU7_S1 + (site*24), APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

	//			apu12set(VIN_APU21_S1 + (site*24), APU12_FV, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	//			apu12set(VIN_APU21_S1 + (site*24), APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

	//			apu12set(VBIAS_APU16_S1 + (site*24), APU12_FV, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	//			apu12set(VBIAS_APU16_S1 + (site*24), APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

	//			sp100set(SPU_list_A[site], SP_FV, 0.0, SP_100V, SP_100MA );
	//			sp100set(SPU_list_A[site], SP_OFF, 0.0, SP_100V, SP_100MA );

	//			sp100set(SPU_list_B[site], SP_FV, 0.0, SP_100V, SP_100MA );
	//			sp100set(SPU_list_B[site], SP_OFF, 0.0, SP_100V, SP_100MA );	

	//			sp100set(SPU_list_C[site], SP_FV, 0.0, SP_100V, SP_100MA );
	//			sp100set(SPU_list_C[site], SP_OFF, 0.0, SP_100V, SP_100MA );

	//			sp100set(SPU_list_D[site], SP_FV, 0.0, SP_100V, SP_100MA );	//VBB
	//			sp100set(SPU_list_D[site], SP_OFF, 0.0, SP_100V, SP_100MA );	//VBB

	//			dpinforce( DPU_ALL_PINS, "-------- -------- -------- -------- -------- -------- -------- --------", 1.8, 0.0, site );
	//			dpinforce( "GPBUF", "-", 1.8, 0.0, site );

	//			dpinviset( DPU_ALL_PINS, DPIN_OFF, 0.0, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, site );
	//			break;

			case BEMF_THRESHOLD_TESTS:

				apu12set(	CA_APU17_S1				+ (site*24), APU12_OFF, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
				apu12set(	CB_APU18_S1				+ (site*24), APU12_OFF, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
				apu12set(	CC_UNCONNECT_APU19_S1	+ (site*24), APU12_OFF, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );

				break;

			case OVER_CURRENT_PROTECTION_TESTS:

				mpuset( MPU_list[site], MPU_OFF, MPU_10V_4A, 0, 0, 0 );
			
				sp100set(SPU_list_B[site], SP_FV, 0.0, SP_10V, SP_20MA);

				lwait(1 MSEC);

				sp100set(SPU_list_B[site], SP_OFF, 0.0, SP_10V, SP_20MA);

				apu12set( VREF_APU0_S1 + (site*24),				APU12_OFF, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );

				dpinforce( "MOSI", "-", DIG_HI_1p8, DIG_LO, site );
				dpinviset( "MOSI", DPIN_OFF, DIG_HI_1p8, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, site );	//Pullup on PWM (SCK) 
				dpinforce( "CS", "-", DIG_HI_1p8, DIG_LO, site );
				dpinviset( "CS", DPIN_OFF, DIG_HI_1p8, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, site );	//Pullup on PWM (SCK) 
				dpinforce( "PWM", "-", DIG_HI_1p8, DIG_LO, site );
				dpinviset( "PWM", DPIN_OFF, DIG_HI_1p8, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, site );	//Pullup on PWM (SCK) 
				dpinforce( "GPBUF", "-", DIG_HI_3, DIG_LO );
				dpinviset( "GPBUF", DPIN_OFF, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on GPBUF (SDS)
				dpinforce( "NC0", "-", DIG_HI_3, DIG_LO );
				dpinviset( "NC0", DPIN_OFF, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on NC0 (SDS)
				dpinforce( "NC1", "-", DIG_HI_1p8, DIG_LO, site );
				dpinviset( "NC1", DPIN_OFF, DIG_HI_1p8, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, site );	//Pullup on PWM (SCK) 
				dpinforce( "ROSC", "-", DIG_HI_3, DIG_LO );
				dpinviset( "ROSC", DPIN_OFF, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on GPBUF (SDS)
				dpinforce( "SENN", "-", DIG_HI_3, DIG_LO );
				dpinviset( "SENN", DPIN_OFF, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on NC0 (SDS)
				dpinforce( "SENP", "-", DIG_HI_3, DIG_LO );
				dpinviset( "SENP", DPIN_OFF, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on NC0 (SDS)
				dpinforce( "nFLT", "-", DIG_HI_3, DIG_LO );
				dpinviset( "nFLT", DPIN_OFF, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on NC0 (SDS)

				break;
	//		
	//		case POWER_LOSS_BRAKE:
	//			apu12set(VREF_APU7_S1 + (site*24), APU12_FV, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	//			apu12set(VREF_APU7_S1 + (site*24), APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

	//			apu12set(VIN_APU21_S1 + (site*24), APU12_FV, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	//			apu12set(VIN_APU21_S1 + (site*24), APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

	//			apu12set(VBIAS_APU16_S1 + (site*24), APU12_FV, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	//			apu12set(VBIAS_APU16_S1 + (site*24), APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

	//			sp100set(SPU_list_A[site], SP_FV, 0.0, SP_100V, SP_100MA );		//VBIAS
	//			sp100set(SPU_list_A[site], SP_OFF, 0.0, SP_100V, SP_100MA );	//VBIAS

	//			sp100set(SPU_list_B[site], SP_FV, 0.0, SP_100V, SP_100MA );
	//			sp100set(SPU_list_B[site], SP_OFF, 0.0, SP_100V, SP_100MA );

	//			sp100set(SPU_list_C[site], SP_FV, 0.0, SP_100V, SP_100MA );
	//			sp100set(SPU_list_C[site], SP_OFF, 0.0, SP_100V, SP_100MA );

	//			sp100set(SPU_list_D[site], SP_FV, 0.0, SP_100V, SP_100MA );		//VBB
	//			sp100set(SPU_list_D[site], SP_OFF, 0.0, SP_100V, SP_100MA );	//VBB
	//			
	//			apu12set(SENN_APU15_S1 + (site*24), APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	//			apu12set(SENP_APU17_S1 + (site*24), APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );	
	//			apu12set(SENN_APU20_S1 + (site*24), APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	//			apu12set(GLA_APU12_S1 + (site*24), APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	//			apu12set(GLB_APU13_S1 + (site*24), APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );	
	//			apu12set(GLC_APU14_S1 + (site*24), APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	//		
	//			dpinforce( DPU_ALL_PINS, "-------- -------- -------- -------- -------- -------- -------- --------", 1.8, 0.0, site );
	//			dpinforce( "GPBUF", "-", 1.8, 0.0, site );

	//			dpinviset( DPU_ALL_PINS, DPIN_OFF, 0.0, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, site );
	//			break;

	//		case ADC_CHECK_TESTS:
	//			dpinforce( "SW", "-", DPIN_IGNORE_LEVEL , DPIN_IGNORE_LEVEL, site );
	//			dpinforce( "NC1", "-", DPIN_IGNORE_LEVEL , DPIN_IGNORE_LEVEL, site );
	//			dpinforce( "NC2", "-", DPIN_IGNORE_LEVEL , DPIN_IGNORE_LEVEL, site );
	//			dpinforce( "GLA", "-", DPIN_IGNORE_LEVEL , DPIN_IGNORE_LEVEL, site );
	//			break;

	//		default: //runs a generic shutdown sequence for when the part is not in a high power state
	//			apu12set(VREF_APU7_S1 + (site*24), APU12_FV, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	//			apu12set(VREF_APU7_S1 + (site*24), APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

	//			apu12set(VIN_APU21_S1 + (site*24), APU12_FV, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	//			apu12set(VIN_APU21_S1 + (site*24), APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

	//			apu12set(VBIAS_APU16_S1 + (site*24), APU12_FV, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	//			apu12set(VBIAS_APU16_S1 + (site*24), APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

	//			apu12set(CA_APU3_S1 + (site*24), APU12_FV, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	//			apu12set(CA_APU3_S1 + (site*24), APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

	//			apu12set(CB_APU4_S1 + (site*24), APU12_FV, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	//			apu12set(CB_APU4_S1 + (site*24), APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

	//			apu12set(CC_APU5_S1 + (site*24), APU12_FV, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	//			apu12set(CC_APU5_S1 + (site*24), APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

	//			sp100set(SPU_list_A[site], SP_FV, 0.0, SP_100V, SP_100MA );		//VBIAS
	//			sp100set(SPU_list_A[site], SP_OFF, 0.0, SP_100V, SP_100MA );	//VBIAS

	//			sp100set(SPU_list_B[site], SP_FV, 0.0, SP_100V, SP_100MA );
	//			sp100set(SPU_list_B[site], SP_OFF, 0.0, SP_100V, SP_100MA );

	//			sp100set(SPU_list_C[site], SP_FV, 0.0, SP_100V, SP_100MA );
	//			sp100set(SPU_list_C[site], SP_OFF, 0.0, SP_100V, SP_100MA );

	//			sp100set(SPU_list_D[site], SP_FV, 0.0, SP_100V, SP_100MA );		//VBB
	//			sp100set(SPU_list_D[site], SP_OFF, 0.0, SP_100V, SP_100MA );	//VBB

	//			//Turn off rest of APU's individually
	//			apu12set(SA_APU0_S1 + (site*24), APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	//			apu12set(SB_APU1_S1 + (site*24), APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	//			apu12set(SC_APU2_S1 + (site*24), APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	//			apu12set(PWM_APU6_S1 + (site*24), APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	//			apu12set(GHA_APU8_S1 + (site*24), APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	//			apu12set(GHB_APU9_S1 + (site*24), APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	//			apu12set(GHC_APU10_S1 + (site*24), APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	//			apu12set(VBB_APU11_S1 + (site*24), APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	//			apu12set(GLA_APU12_S1 + (site*24), APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	//			apu12set(GLB_APU13_S1 + (site*24), APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	//			apu12set(GLC_APU14_S1 + (site*24), APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	//			apu12set(SENN_APU15_S1 + (site*24), APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	//			apu12set(SENP_APU17_S1 + (site*24), APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	//			apu12set(FGRD_APU18_S1 + (site*24), APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	//			apu12set(SW_APU19_S1 + (site*24), APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	//			apu12set(SENN_APU20_S1 + (site*24), APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	//			apu12set(nFLT_APU22_S1 + (site*24), APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	//			apu12set(ROSC_APU23_S1 + (site*24), APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );


	//			dpinforce( DPU_ALL_PINS, "-------- -------- -------- -------- -------- -------- -------- --------", 1.8, 0.0, site );
	//			dpinforce( "GPBUF", "-", 1.8, 0.0, site );

	//			dpinviset( DPU_ALL_PINS, DPIN_OFF, 0.0, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, site );
	//				
	//			dpinforce( "PWM", "-", DIG_HI_1p8, DIG_LO, site );
	//			dpinviset( "PWM", DPIN_OFF, DIG_HI_1p8, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, site );	//Pullup on PWM (SCK) 
	//		
	//			dpinrcvset("nFLT",DPIN_OFF,0.95,0.85,site);
	//			dpinforce("nFLT","-",1.8,0.0,site);
	//			dpinviset( "nFLT", DPIN_OFF, 1.2, DPIN_8V, DPIN_8UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, site );
	//			

	//			matsiteclr( site );
	//			//End default
		}

	}

	return site;
}


/*===========================================================================
FUNCTION:		Initialize_Hardware()

DESCRIPTION:	Setup at job load time

STATUS:			complete
===========================================================================*/
void Initialize_Hardware()
{

	gprclear();
	cbitclose(CBIT_63_GPR_EN_GP_K63);			// make sure relay control is enabled
	dspfreedata_all();							// free up "leftover" data from previous run, left in place for post-mortem
	

}	// End of Initialize_Hardware()

/*==========================================================================
FUNCTION:		Get_Hardware_SN()
				
DESCRIPTION		The purpose of this function is setup the driver to 
				read the serial numbers for the probe card, DIB and MT9510 
				DUT card. NOTE: This function can only be called after the 
				test location and handler is chosen.

				
STATUS: 		
===========================================================================*/
BOOL Get_Hardware_SN(bool first_check)
{
	if (location==PROBETEST)
	{
		EEPROM_UPIB = drv.Immediate_EEPROM_Read( "850359", "PRB_PIB", -1, first_check, -1 );
		EEPROM_PRB = drv.Immediate_EEPROM_Read( "0003201", "PRB_CRD", -1, first_check, 1 );
	}
	else
		EEPROM_PIB = drv.Immediate_EEPROM_Read( "0002753", "PIB_106", -1, first_check, -1 );

	return TRUE;
}


/*===========================================================================
FUNCTION:		User_Switch_Init()

DESCRIPTION:	

CREATED:		

STATUS:		
===========================================================================*/
void User_Switch_Init() 
{
	SetUserSwitches(-1,0);
	//SetUserSwitches( (	FORCE_SIM | Force_Trim | Force_EE_Break_In | New_DUT_ID | EnableBoardDiags |
	//					PLOT_GRAPHS | CHARACTERIZATION | FORCE_SIM | SET_FAKE_METADATA_FT | PROBE_GRnR), 0 );

	SetGlobalSwitchName( Enable_Shove			, "Enable Shove" );
	SetGlobalSwitchName( Force_Trim				, "Force_Trim" );
	SetGlobalSwitchName( Force_EE_Break_In		, "Force_EE_Break_In" );
	SetGlobalSwitchName( New_DUT_ID				, "New Dut ID");
	SetGlobalSwitchName( EnableBoardDiags		, "Enable Board Diagnostics" );
	SetGlobalSwitchName( PLOT_GRAPHS			, "Plot Graphs" );
	SetGlobalSwitchName( CHARACTERIZATION		, "Characterization" );
	SetGlobalSwitchName( FORCE_SIM				, "Force Sim" );
	SetGlobalSwitchName( SET_FAKE_METADATA_FT	, "SET_FAKE_METADATA_FT" );
	SetGlobalSwitchName( PROBE_GRnR				, "Probe GR&R" );


}

void	FTL_and_EEPROM_setup(void)
{
	//if( location == PROBETEST )
		//etsMessageBox("FTL_and_EEPROM_setup function needs to be written !!", MB_OK);


	//int		datasheet_index = 17,
	//		FTL_Index = 0;

	////     ___         _   _          _ _            ___ ___   __  ____   __
	////    / __|___ _ _| |_(_)_ _ _  _(_) |_ _  _    | __|_ _| |  \/  \ \ / /
	////   | (__/ _ \ ' \  _| | ' \ || | |  _| || |_  | _| | |  | |\/| |\ V / 
	////    \___\___/_||_\__|_|_||_\_,_|_|\__|\_, ( ) |_| |___| |_|  |_| \_/  
	////                                      |__/|/                          
	//
	//int		site=0,
	//		Idx;

	//double	vdiode		= 99,
	//		ipin		= 99,
	//		vcont		= -0.2,	
	//		icont		= -0.2;		

	//RESULTS_STR	contact_group_all_fimv[NUM_SITES*21],
	//			contact_group_sx_fimv[NUM_SITES*3],
	//			contact_lss_fimv[NUM_SITES];

	////hold APU source low so no floating values can cause false passing value
	//apu12kelvinmode(CONTACT_APU, APU12_KELVIN_ON ); 
	//apu12kelvinmode(CONTACT_Sx, APU12_KELVIN_ON ); 
	//apu12kelvinmode(CONTACT_GHx, APU12_KELVIN_ON ); 

	//alarmset( ALARM_CLAMP, OFF );
	//alarmset( ALARM_OVERRANGE, OFF );

	////Close all of the required relays
	//gprclosek(  GLA_PIN12_APU12_GPK13,		// Connect APU to GLA
	//			FGRD_PIN18_APU18_GPK19,		// Connect APU to FG/RD	
	//			PWM_PIN6_APU6_GPK7,			// Connect APU to PWM
	//			GLC_PIN14_APU14_GPK15,		// Connect APU to GLC
	//			SC_PIN2_APU2_GPK3,			// Connect APU to SC
	//			GHC_PIN10_APU10_GPK11,		// Connect APU to GHC
	//			CC_PIN5_APU5_GPK6,			// Connect APU to CC	
	//			VBB_PIN11_APU11_GPK12,		// Connect APU to VBB
	//			SW_PIN19_APU19_GPK20,		// Connect APU to SW
	//			VBIAS_PIN16_APU16_GPK17,	// Connect APU to VBIAS
	//			VREF_PIN7_APU7_GPK8,		// Connect APU to VREF
	//			SENN_PIN15_APU15_GPK16,		// Connect APU to SENN
	//			SENP_PIN17_APU17_GPK18,		// Connect APU to SENP
	//			GLB_PIN13_APU13_GPK14,		// Connect APU to GLB
	//			SB_PIN1_APU1_GPK2,			// Connect APU to SB
	//			GHB_PIN9_APU9_GPK10,		// Connect APU to NC2
	//			CB_PIN4_APU4_GPK5,			// Connect APU to CB
	//			CA_PIN3_APU3_GPK4,			// Connect APU to CA
	//			GHA_PIN8_APU8_GPK9,			// Connect APU to NC1
	//			SA_PIN0_APU0_GPK1 );		// Connect APU to SA

	//gprclosem(  nFLT_PIN22_APU22_GPM27,		// Connect APU to nFLT
	//			SENN_PIN20_APU20_GPM25,		// Connect APU to SENN
	//			VIN_PIN21_SPUB_GPM22,		// Connect APU to ROSC
	//			ROSC_PIN23_APU23_GPM28 );	// Connect APU to ROSC

	//cbitclose(	LSS_to_AGND_or_MTXC_K60 );	// Connect SPU to LSS through MATX
	//maton( MTX_SPUBH_GP, LSS_MTX_GP, TRUE );// SPUB to LSS

	//lwait(3 MSEC);



	//// Test all pins for Continuity - FI=-200uA, MV --> Reading the ESD diode
	//// Sx pins need to be connected to GND to check GHx, without that GHx reads open
	////
	//	apu12set(CONTACT_Sx, APU12_FV, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );		// Force 0V on all Sx
	//	apu12set(CONTACT_APU, APU12_FI, icont, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );	// Force -200uA on all APUs
	//	sp100set( SB_SPUB_GP, SP_FI, icont, SP_10V, SP_20MA );	// Force -200uA SPU connected to LSS pin
	//	lwait(1 MSEC);

	//	apu12mv(CONTACT_APU, 20, 13.0);
	//	groupgetresults(contact_group_all_fimv, NUM_SITES*21);
	//	//log results
	//	FOR_EACH_SITE(site)
	//	{
	//		drv.compare(contact_group_all_fimv[0 + 21*site].value, FTL_Index+0, site, FTL_desc[datasheet_index+0]);	//GLA
	//		drv.compare(contact_group_all_fimv[1 + 21*site].value, FTL_Index+1, site, FTL_desc[datasheet_index+1]);	//nFLT
	//		drv.compare(contact_group_all_fimv[2 + 21*site].value, FTL_Index+2, site, FTL_desc[datasheet_index+2]);	//nBRRK
	//		drv.compare(contact_group_all_fimv[3 + 21*site].value, FTL_Index+3, site, FTL_desc[datasheet_index+3]);	//FGRD
	//		drv.compare(contact_group_all_fimv[4 + 21*site].value, FTL_Index+4, site, FTL_desc[datasheet_index+4]);	//PWM
	//		drv.compare(contact_group_all_fimv[5 + 21*site].value, FTL_Index+5, site, FTL_desc[datasheet_index+5]);	//GLC
	//		drv.compare(contact_group_all_fimv[6 + 21*site].value, FTL_Index+6, site, FTL_desc[datasheet_index+6]);	//GHC
	//		drv.compare(contact_group_all_fimv[7 + 21*site].value, FTL_Index+7, site, FTL_desc[datasheet_index+7]);	//CC
	//		drv.compare(contact_group_all_fimv[8 + 21*site].value, FTL_Index+8, site, FTL_desc[datasheet_index+8]);	//ROSC
	//		drv.compare(contact_group_all_fimv[9 + 21*site].value, FTL_Index+9, site, FTL_desc[datasheet_index+9]);	//VBB
	//		drv.compare(contact_group_all_fimv[10 + 21*site].value, FTL_Index+10, site, FTL_desc[datasheet_index+10]);	//SW
	//		drv.compare(contact_group_all_fimv[11 + 21*site].value, FTL_Index+11, site, FTL_desc[datasheet_index+11]);	//VBIAS
	//		drv.compare(contact_group_all_fimv[12 + 21*site].value, FTL_Index+12, site, FTL_desc[datasheet_index+12]);	//VREG
	//		drv.compare(contact_group_all_fimv[13 + 21*site].value, FTL_Index+13, site, FTL_desc[datasheet_index+13]);	//ROSC
	//		drv.compare(contact_group_all_fimv[14 + 21*site].value, FTL_Index+14, site, FTL_desc[datasheet_index+14]);	//SENN
	//		drv.compare(contact_group_all_fimv[15 + 21*site].value, FTL_Index+15, site, FTL_desc[datasheet_index+15]);	//SENP
	//		drv.compare(contact_group_all_fimv[16 + 21*site].value, FTL_Index+16, site, FTL_desc[datasheet_index+16]);	//GLB
	//		drv.compare(contact_group_all_fimv[17 + 21*site].value, FTL_Index+17, site, FTL_desc[datasheet_index+17]);	//NC2
	//		drv.compare(contact_group_all_fimv[18 + 21*site].value, FTL_Index+18, site, FTL_desc[datasheet_index+18]);	//CB
	//		drv.compare(contact_group_all_fimv[19 + 21*site].value, FTL_Index+19, site, FTL_desc[datasheet_index+19]);	//CA
	//		drv.compare(contact_group_all_fimv[20 + 21*site].value, FTL_Index+20, site, FTL_desc[datasheet_index+20]);	//NC1
	//	}
	//	
	//	
	//// Cleanup
	//	apu12set(CONTACT_APU, APU12_OFF, icont, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	////
	//// Now datalog the Sx pin continuity indirectly through the GHx pins
	////
	//	apu12set(CONTACT_GHx, APU12_FI, icont, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );	// Force -200uA on all APUs
	//	lwait(1 MSEC);

	//	apu12mv(CONTACT_GHx, 20, 13.0);
	//	groupgetresults(contact_group_sx_fimv, NUM_SITES*3);
	//	//log results
	//	FOR_EACH_SITE(site)
	//	{
	//		drv.compare(contact_group_sx_fimv[0 + 3*site].value, FTL_Index+21, site, FTL_desc[datasheet_index+21]);	//GLA
	//		drv.compare(contact_group_sx_fimv[1 + 3*site].value, FTL_Index+22, site, FTL_desc[datasheet_index+22]);	//GLA
	//		drv.compare(contact_group_sx_fimv[2 + 3*site].value, FTL_Index+23, site, FTL_desc[datasheet_index+23]);	//GLA
	//	}
	//	
	//// Cleanup
	//	apu12set(CONTACT_GHx, APU12_OFF, icont, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	//	apu12set(CONTACT_Sx, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	////
	//// Now datalog the LSS pin
	////
	//	sp100mv( SB_SPUB_GP, SP_MV_1X, SP_MI_1X, 20, 13.0 );
	//	groupgetresults(contact_lss_fimv, NUM_SITES);
	//	FOR_EACH_SITE(site)
	//	{
	//		drv.compare(contact_lss_fimv[site].value, FTL_Index+24, site, FTL_desc[datasheet_index+24]);	//LSS
	//	}

	//// Cleanup
	//	sp100set( SB_SPUB_GP, SP_OFF, icont, SP_10V, SP_20MA );

	//			//Close all of the required relays
	//	gpropenk(  GLA_PIN12_APU12_GPK13,		// Connect APU to GLA
	//				FGRD_PIN18_APU18_GPK19,		// Connect APU to FG/RD	
	//				PWM_PIN6_APU6_GPK7,			// Connect APU to PWM
	//				GLC_PIN14_APU14_GPK15,		// Connect APU to GLC
	//				SC_PIN2_APU2_GPK3,			// Connect APU to SC
	//				GHC_PIN10_APU10_GPK11,		// Connect APU to GHC
	//				CC_PIN5_APU5_GPK6,			// Connect APU to CC	
	//				VBB_PIN11_APU11_GPK12,		// Connect APU to VBB
	//				SW_PIN19_APU19_GPK20,		// Connect APU to SW
	//				VBIAS_PIN16_APU16_GPK17,	// Connect APU to VBIAS
	//				VREF_PIN7_APU7_GPK8,		// Connect APU to VREF
	//				SENN_PIN15_APU15_GPK16,		// Connect APU to SENN
	//				SENP_PIN17_APU17_GPK18,		// Connect APU to SENP
	//				GLB_PIN13_APU13_GPK14,		// Connect APU to GLB
	//				SB_PIN1_APU1_GPK2,			// Connect APU to SB
	//				GHB_PIN9_APU9_GPK10,		// Connect APU to NC2
	//				CB_PIN4_APU4_GPK5,			// Connect APU to CB
	//				CA_PIN3_APU3_GPK4,			// Connect APU to CA
	//				GHA_PIN8_APU8_GPK9,			// Connect APU to NC1
	//				SA_PIN0_APU0_GPK1 );		// Connect APU to SA

	//	gpropenm(  nFLT_PIN22_APU22_GPM27,		// Connect APU to nFLT
	//				SENN_PIN20_APU20_GPM25,		// Connect APU to SENN
	//				VIN_PIN21_SPUB_GPM22,		// Connect APU to ROSC
	//				ROSC_PIN23_APU23_GPM28 );	// Connect APU to ROSC

	//	cbitopen(	LSS_to_AGND_or_MTXC_K60 );	// Connect SPU to LSS through MATX
	//	matoff( MTX_SPUBH_GP, LSS_MTX_GP, TRUE );// SPUB to LSS

	//	lwait ( 3 MSEC );

	//	apu12kelvinmode(CONTACT_APU, APU12_KELVIN_OFF ); 
	//	apu12kelvinmode(CONTACT_Sx, APU12_KELVIN_OFF ); 
	//	apu12kelvinmode(CONTACT_GHx, APU12_KELVIN_OFF ); 

	//	alarmset( ALARM_CLAMP, ON );
	//	alarmset( ALARM_OVERRANGE, ON );



	//	//if(!Offline)
	//	//{
	//	//	// If the wrong hardware is used, need to abort
		//	if( !(EEPROM_PRB.TED_match && EEPROM_UPIB.TED_match))
		//	{
		//		sprintf_s( TED_error_message, (sizeof(TED_error_message)/sizeof(char)), "Probe Card EEPROM failure - TED does not match. Exiting FTL setup routine" );
		//		etsMessageBox( TED_error_message, MB_OK );
		//		return 0;
		//	}
		//	else
		//		probe_card_sn=EEPROM_PRB.readback_SN_num_int ;
		//}

		// Convert the number to char string
		//itoa(probe_card_sn, temp_buf, 10);
		//drv.Initialize_FTL(FTL_desc, FTL_UL, FTL_LL, FTL_units, NUM_SITES, FTL_LENGTH, ftlContact, EEPROM_PRB.readback_TED, temp_buf, PRINT_ALL ); 
	
		//// Universal PIB and probe card in probe
		//if( (EEPROM_PRB.TED_match && EEPROM_UPIB.TED_match) )
		//{
		//	drv.Immediate_Add_EEPROM( EEPROM_PRB.readback_TED, temp_buf, ProbeCard_rev, "Probe Card", MS_ALL);
		//	itoa(EEPROM_UPIB.readback_SN_num_int, temp_buf, 10);
		//	drv.Immediate_Add_EEPROM( EEPROM_UPIB.readback_TED, temp_buf, PIB_rev, "PIB", MS_ALL);
		//} 
	
	
}




bool output_cap_calibration( )
{
	etsMessageBox("output_cap_calibration function needs to be written !!", MB_OK);

	return true;
}

/*==========================================================================
FUNCTION:		Operator_Dialog_and_Pds_Init()
				
DESCRIPTION		run the operator dequeue up panels and load the pds datasheet
				
STATUS: 		7/31/018, sbk;	changeed to return <instructions> so they
								can be redisplayed after Driver 
								initializes
===========================================================================*/
char *Operator_Dialog_and_Pds_Init()
{
	static char	instructions[60];
	char	*dut_option[]		= { "999999"};
	char	*dsc_options[]		= { "AA", "AB", "AC", "AD", "BA" };
	char	*temp_option[]		= { "Room", "Cold (-42C)", "Hot (125C)"  };
	char	*probe_options[]	= { "Pre-Bake (Hot)", "Post-Bake 1", "Post-Bake 2" };
	char	*ft_limits[]		= { "Final Test Limits", "CI Limits"};
	char	message[350], temp[100];

	
	BOOL retry = FALSE;

	int i,
		dlIndex,
		returnValue;

	HANDLER		mask[4];

	data_packet	configuration_data;


	SetTestMainVariable		( CONVERTUNITS, FALSE);
	SetDlogSort				( BY_PROGFLOW	);
	
	do
	{
		/////////////////////////////////////////////////////////////////////////////
		//	LOCATION
		/////////////////////////////////////////////////////////////////////////////
	
		//location = drv.SelectTestFloor();  //disabling this makes the 'retry' loop not work because the pop-ups stop popping up
		location = PACKAGETEST; //this program is package test only 
		if( location == PROBETEST )
		{
			mask[0] = HANDTEST;
			mask[1] = TELP8GPIB;

			configuration_data = drv.Configure_popups(	dut_option,			sizeof(dut_option)/sizeof(char*),			// Product Number
														NULL,				0,											// package
														NULL,				0,											// CAS
														dsc_options,		_countof(dsc_options),						//dsc_options,		_countof(dsc_options),	// DSC
														mask,				2,											// Handler
														temp_option,		_countof(temp_option),						// Temp
														probe_options,		_countof(probe_options),					// Pass Options
														true);															//Auto-pop-up enabled

			probe_pass	= (PROBE_PASS) (configuration_data.Select_Operation_Option+1);
			dsc = (DSC) (configuration_data.Select_DSC_Option+1);
			limits = FT_LIMITS;
		}	
		else	
		{
			mask[0] = HANDTEST;
			mask[1] = RASCO2000;
			mask[2] = MT9510;
			mask[3] = TALOS2; 
							
			configuration_data = drv.Configure_popups(dut_option,			sizeof(dut_option)/sizeof(char*),			// Product Number
														NULL,				0,											// package
														NULL,				0,											// CAS
														dsc_options,		_countof(dsc_options),						//dsc_options,		_countof(dsc_options),	// DSC
														mask,				4,											// Handler
														temp_option,		_countof(temp_option),						// Temp
														ft_limits,			_countof(ft_limits),						// Pass Options 
														true);															//Auto-pop-up enabled

			limits	= (TESTLIMITS) (configuration_data.Select_Operation_Option+1);
		}

		Handler2Use = configuration_data.Select_Handler_Option;
		//product		= (PRODUCT) (configuration_data.Select_Product_Option+1);
		product =	A999999;
		cas			= CAS11694;
		temperature = (TEMPER) (configuration_data.Select_Temp_Option+1);
		dsc			= (DSC) (configuration_data.Select_DSC_Option+1);

		digInHiV = DIG_HI_1p8;
		digInLoV = DIG_LO;
		if( product == A999999 )
		{
			prodCode	= 999999;
			sprintf_s( message, "Product = 999999 \n" );
		}
		else
		{
			sprintf_s( message, "Product = ???? \n");
			prodCode = -1;
		}
		
		if( dsc == AA )
		{
			sprintf_s( temp, "DSC = AA \n" );
		}
		else if( dsc == AB )
		{
			sprintf_s( temp, "DSC = AB \n" );
		}
		else if( dsc == AC )
		{
			sprintf_s( temp, "DSC = AC \n" );
		}
		else if( dsc == AD )
		{
			sprintf_s( temp, "DSC = AD \n" );
		}
		else if( dsc == BA )
		{
			sprintf_s( temp, "DSC = BA \n" );
		}
		strcat_s( message, temp);

		if( location == PROBETEST )
			sprintf_s( temp, "Location = Probe \n" );
		else 		
			sprintf_s( temp, "Location Packagetest \n" );	
		strcat_s( message, temp);

		if( Handler2Use == MT9510 )
			sprintf_s( temp, "Handler = MT9510 \n" );
		else if ( Handler2Use == RASCO2000TTL )
			sprintf_s( temp, "Handler = RASCO2000 TTL \n" );
		else if ( Handler2Use == RASCO2000 )
			sprintf_s( temp, "Handler = RASCO2000 GPIB \n" );
		else if ( Handler2Use == TELP8GPIB )
			sprintf_s( temp, "Prober = TelP8\\Precio GPIB \n" );
		else if ( Handler2Use == TALOS2 )
			sprintf_s( temp, "Prober = TALOS \n" );
		else 
			sprintf_s( temp, "Manual / Handsocket \n" );
		strcat_s( message, temp);

		if( temperature == COLD && location == PROBETEST )
			sprintf_s( temp, "Temperature = Cold -40C \n" );
		else if ( temperature == COLD )	
			sprintf_s( temp, "Temperature = Cold -42C \n" );
		else if ( temperature == HOT )
			sprintf_s( temp, "Temperature = Hot 107C \n" );
		else 
			sprintf_s( temp, "Temperature = Ambient \n" );

		strcat_s( message, temp);

		if( location == PROBETEST )
		{
			sprintf_s( temp, "Limits = Probe Limits \n" );
			if( probe_pass == PREBAKE )
			{
				sprintf_s( temp, "1st Pass PRE-Bake \n" );
				if ( temperature == ROOM )
				{
					strcat_s( message, temp);
					sprintf_s( temp, "Room temp setup check before hot probe");
				}
			}
			else if( probe_pass == POSTBAKE1 )
				sprintf_s( temp, "2nd Pass POST-Bake \n" );
			else
				sprintf_s( temp, "2nd Pass POST-Bake \n" );
		}
		else if ( limits == FT_LIMITS )
			sprintf_s( temp, "Limits = FT Limits \n" );
		else 
			sprintf_s( temp, "Limits = CI Limits \n" );

		strcat_s( message, temp);		
 
		sprintf_s( temp, "\n Is this correct? \n" );
		strcat_s( message, temp);
		
		returnValue = etsMessageBox( message, MB_YESNO );

		if( (Handler2Use != HANDTEST) && (returnValue == IDYES) )		
			if ((location == PROBETEST) && (temperature == HOT) && (probe_pass == POSTBAKE1 || probe_pass == POSTBAKE2))
			{
				sprintf_s( message, "Are you sure? \n Post Bake Production should be room temperature!");
				returnValue = etsMessageBox( message, MB_YESNO );
			}

		retry = !(returnValue == IDYES);
	}
	while( retry );

	/////////////////////////////////////////////////////////////////////////////
	//	TEMPERATURE
	/////////////////////////////////////////////////////////////////////////////

	if( location == PROBETEST )
	{
		if (temperature == ROOM)
		{
			msLogResultInit	( TestNmbr, SubTestNmbr, DLogDesc, DFormat, Room_Pr_LoLim,		Room_Pr_HiLim,	Units, LoFBin, HiFBin );
			for(i=0; i<DSSIZE; i++ )
			{
				LimitLo[i]=Room_Pr_LoLim[i];
				LimitHi[i]=Room_Pr_HiLim[i];
			}
			sprintf_s( instructions, "Ambient Probe " );
			temperature = ROOM;
		}
		else
		{
			msLogResultInit	( TestNmbr, SubTestNmbr, DLogDesc, DFormat, Hot_Pr_LoLim,		Hot_Pr_HiLim,	Units, LoFBin, HiFBin );
			for(i=0; i<DSSIZE; i++ )
			{
				LimitLo[i]=Hot_Pr_LoLim[i];
				LimitHi[i]=Hot_Pr_HiLim[i];
			}
			sprintf_s( instructions, "Hot Probe " );
		}
	}
	else
	{
		if(limits != CI_LIMITS)
		{
			if (temperature == ROOM)
			{
				trim_pass = true;
				msLogResultInit	( TestNmbr, SubTestNmbr, DLogDesc, DFormat, Room_FT_LoLim,		Room_FT_HiLim,		Units, LoFBin, HiFBin );
				for(i=0; i<DSSIZE; i++ )
				{
					LimitLo[i]=Room_FT_LoLim[i];
					LimitHi[i]=Room_FT_HiLim[i];
				}
			}
			else if (temperature == HOT	 )
			{
				trim_pass = true;
				msLogResultInit	( TestNmbr, SubTestNmbr, DLogDesc, DFormat, Hot_FT_LoLim,		Hot_FT_HiLim,		Units, LoFBin, HiFBin );
				for(i=0; i<DSSIZE; i++ )
				{
					LimitLo[i]=Hot_FT_LoLim[i];
					LimitHi[i]=Hot_FT_HiLim[i];
				}
			}
			else if (temperature == COLD ) 
			{
				trim_pass = false;
				msLogResultInit	( TestNmbr, SubTestNmbr, DLogDesc, DFormat, Cold_FT_LoLim,		Cold_FT_HiLim,		Units, LoFBin, HiFBin );
				for(i=0; i<DSSIZE; i++ )
				{
					LimitLo[i]=Cold_FT_LoLim[i];
					LimitHi[i]=Cold_FT_HiLim[i];
				}
			}
		}
		else	// Limits = CI Limits
		{
			if (temperature == ROOM ) 
			{
				trim_pass = false;
				msLogResultInit	( TestNmbr, SubTestNmbr, DLogDesc, DFormat, Room_CI_LoLim,		Room_CI_HiLim,		Units, LoFBin, HiFBin );
				for(i=0; i<DSSIZE; i++ )
				{
					LimitLo[i]=Room_CI_LoLim[i];
					LimitHi[i]=Room_CI_HiLim[i];
				}
			}
			else if (temperature == HOT  ) 
			{
				trim_pass = false;
				msLogResultInit	( TestNmbr, SubTestNmbr, DLogDesc, DFormat, Hot_CI_LoLim,		Hot_CI_HiLim,		Units, LoFBin, HiFBin );
				for(i=0; i<DSSIZE; i++ )
				{
					LimitLo[i]=Hot_CI_LoLim[i];
					LimitHi[i]=Hot_CI_HiLim[i];
				}
			}
			else //	(temperature == COLD  or COLDER ) 
			{
				trim_pass = false;
				msLogResultInit	( TestNmbr, SubTestNmbr, DLogDesc, DFormat, Cold_CI_LoLim,		Cold_CI_HiLim,		Units, LoFBin, HiFBin );
				for(i=0; i<DSSIZE; i++ )
				{
					LimitLo[i]=Cold_CI_LoLim[i];
					LimitHi[i]=Cold_CI_HiLim[i];
				}
			}
		}
	}

	if( product == A999999 )
		sprintf_s( instructions, "999999" );
	else
		sprintf_s( instructions, "????" );

	if( dsc == AA )
	{
		strcat_s( instructions, " AA " );
	}
	else if( dsc == AB )
	{
		strcat_s( instructions, " AB " );
	}
	else if( dsc == AC )
	{
		strcat_s( instructions, " AC " );
	}
	else if( dsc == AD )
	{
		strcat_s( instructions, " AD " );
	}
	else if( dsc == BA )
	{
		strcat_s( instructions, " BA " );
	}

	if( location == PROBETEST )
		strcat_s( instructions, "     Probe ");
	else
		strcat_s( instructions, "     Package ");
 
	if( temperature == COLD )
		strcat_s( instructions, "     COLD ");		
	else if ( temperature == HOT )
		strcat_s( instructions, "     HOT ");		
	else 
		strcat_s( instructions, "     AMBIENT ");	

	if ( limits == FT_LIMITS && location == PACKAGETEST )
		strcat_s( instructions, "     FT Limits" );
	else if ( limits == CI_LIMITS && location == PACKAGETEST )
		strcat_s( instructions, "     CI Limits" );


	drv.Immediate_EEPROM_Reset( FALSE, TRUE, dut_option[product-1], "NA" );
	Get_Hardware_SN( true );
	HW_Change = false;
	HW_first = true;


	for (i=0; i<DSSIZE; i++)
	{	
		DatalogDescript[i] = DLogDesc[i];
		DatalogFormat[i] = DFormat[i];
		DatalogUnits[i] = Units[i];
		//LowFailBin[i] = LoFBin[i];
		//HighFailBin[i] = HiFBin[i];
	}

	#define	FTL_LENGTH	42 //FTL length is the number of PDS logs before AND including the contact tests to be run in FTL 
	const int	ftlLength = FTL_LENGTH;
	//specify which tests to run during FTL routine. '0' specifies the PDS line items before contact (doesn't get logged). '1' specifies the tests to be logged
	bool ftl_mask[] = { 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1 };  
	
	//int		probe_card_sn;
	//char	TED_error_message[200];
	//char	temp_buf[50];	
	double	FTL_UL[FTL_LENGTH];
	double	FTL_LL[FTL_LENGTH];


	// FTL is for Probe only...
	//if( location==PACKAGETEST )
	//{ 
	//	// PIB only in FT
	//	//if( TED_Match_flag )
	//	//{
	//	//	//itoa(PIB_sn, temp_buf, 10);
	//	//	//drv.Immediate_Add_EEPROM( EEPROM_PIB.readback_TED, temp_buf, PIB_rev, "PIB", MS_ALL);	// or is this circular?
	//	//} 
	//	etsMessageBox("Location not PROBE. Will not run FTL routine.", MB_OK);
	//}
	// FTL stuff here....
	if( location == PROBETEST)	// Probe
	{
		for(int i = 0; i < ftlLength; i++)
		{
			dlIndex = i;

			FTL_desc[i] = DLogDesc[dlIndex];
			FTL_units[i] = Units[dlIndex];
			
			if( temperature == ROOM )
			{
				FTL_LL[i] = Room_Pr_LoLim[dlIndex];
				FTL_UL[i] = Room_Pr_HiLim[dlIndex]; 
			}
			else //( temperature == HOT )
			{
				FTL_LL[i] = Hot_Pr_LoLim[dlIndex];
				FTL_UL[i] = Hot_Pr_HiLim[dlIndex];
			}
		}
		drv.Initialize_FTL(	FTL_desc, FTL_UL, FTL_LL, FTL_units, ftl_mask, NUM_SITES, FTL_LENGTH, FTL_and_EEPROM_setup, EEPROM_PRB.readback_TED, EEPROM_PRB.readback_SN_num_char, PRINT_ALL);
	}
	
	drv.Initialize();
	

	

	SetOperatorInstruction( 1, instructions);

	return instructions;
}

/*==========================================================================
FUNCTION:			get_register_default()
				
DESCRIPTION:		Returns the default register value for the current CAS
					and product, for the given type and register-number.
===========================================================================*/
//
//	Sorting/finding function for "bsearch()" used in "get_register_default()" below
//
int registerCompare( registerDefaults *p1, registerDefaults *p2 )
{
	if( p1->cas			!= p2->cas )		 return p1->cas			- p2->cas;			// sort by CAS...
	if( p1->registerSet != p2->registerSet ) return p1->registerSet - p2->registerSet;	// ...then by register type (USER_WRITE vs.TEST_WRITE)
	if( p1->address		!= p2->address )	 return p1->address		- p2->address;		// ...then by register number
	
	// if we got here, they match; if not, we responded with p1 "lower" than p2, or vice versa
	return 0;	
}
//
//	"get_register_default()" looks up the default register value that has been specified in the <regDefs_49106> or <regDefs_49107>
//	table (as set in the <product> variable) for the current CAS and the requested register-type (USER_WRITE vs TEST_WRITE) and 
//	register-number.  The first time it is called, it will sort the table for subsequent binary searches to greatly improve the
//	speed of look-ups.
//
//	If called with an invalid <product> value, 0xFFFF is returned after throwing a fatal error
//
unsigned long get_register_default( int regNo, int regType )
{
	static registerDefaults *pTables_333[] =	{ regDefs_cas11660,	regDefs_cas11694 };
	static size_t tableLengths_333[] =			{ regDefsCnt_cas11660,	regDefsCnt_cas11694  };

	static registerDefaults *pTables_336[] =	{ regDefs_cas11693,	regDefs_cas11726, regDefs_cas11727 };
	static size_t tableLengths_336[] =			{ regDefsCnt_cas11693,	regDefsCnt_cas11726, regDefsCnt_cas11727  };

	static bool beenSorted = false;

	registerDefaults mySearchKey = { cas, regType, regNo };//, *pTable, *pElement;
	//size_t;//	tableLen;
	unsigned long	defVal = 0x000;
	//int	idx;

	//if( 1 ) )
	//{
	//	etsfatalerror( "PRODUCT was incorrectly specified in " __FUNCTION__ );
	//	return 0xFFFF;
	//}
	
	//if( product==A999999 )
	//{	
	//	switch( cas ) {
	//	case CAS11660: idx=0; 		break;
	//	case CAS11694: idx=1; 		break;
	//	}	
	//	pTable = pTables_333[idx];
	//	tableLen = tableLengths_333[idx];
	//}
	//else
	//{
	//	switch( cas ) {
	//	case CAS11693: idx=0; 		break;
	//	case CAS11726: idx=1; 		break;
	//	case CAS11727: idx=2; 		break;
	//	}	
	//	pTable = pTables_336[idx];
	//	tableLen = tableLengths_336[idx];
	//}

	//if( !beenSorted )
	//{
	//	qsort( pTable, tableLen, sizeof(registerDefaults), (int (__cdecl *)(const void *,const void *))registerCompare );
	//	beenSorted = true;
	//}

	//pElement = (registerDefaults *)bsearch( &mySearchKey, pTable, tableLen, sizeof(registerDefaults), (int (__cdecl *)(const void *,const void *))registerCompare);
	//if( pElement ) 
	//	defVal = pElement->content;

	return defVal;

}

/*==========================================================================
FUNCTION:			mask_all_faults()
				
DESCRIPTION:		This function will set all mask bit in config 4 
					user register
===========================================================================*/
void mask_all_faults(  )
{
	//userMap.config4.bcom.DMFGU = 1;
	//userMap.config4.bcom.DMFGV = 1;  
	//userMap.config4.bcom.DMFGW = 1;
	//userMap.config4.bcom.DMFGREV = 1;
	//userMap.config4.bcom.DMFGBRG = 1;
	//userMap.config4.bcom.DMFVCP = 1; 
	//userMap.config4.bcom.DMFOCN = 1; 
	//userMap.config4.bcom.DMFOCP = 1; 
	//userMap.config4.bcom.DMFWD = 1;  
	//userMap.config4.bcom.DMFSPI = 1; 
	//userMap.config4.bcom.DMFUVN = 1; 
	//userMap.config4.bcom.DMFUVP = 1; 
	//userMap.config4.bcom.DMFDIAG = 1;
}

/*==========================================================================
FUNCTION:			set_status_reg()
				
DESCRIPTION:		This function will set all bits in the status register 
===========================================================================*/
void set_status_reg(  )
{
	/*userMap.status_0.bcom.FGU	= 1;	
	userMap.status_0.bcom.FGV	= 1;	
	userMap.status_0.bcom.FGW	= 1;	
	userMap.status_0.bcom.FGREV	= 1;	
	userMap.status_0.bcom.FGBRG = 1;	
	userMap.status_0.bcom.FVCP	= 1;
	userMap.status_0.bcom.FOCN	= 1;
	userMap.status_0.bcom.FOCP	= 1;
	userMap.status_0.bcom.FWD	= 1;	
	userMap.status_0.bcom.FSPI	= 1;	
	userMap.status_0.bcom.FUVN	= 1;	
	userMap.status_0.bcom.FUVP	= 1;
	userMap.status_0.bcom.FDIAG = 1;	
	userMap.status_0.bcom.FRESET= 1;	
	userMap.status_0.bcom.TW	= 1;	
	userMap.status_0.bcom.ROCT	= 1;	*/
}



/*==========================================================================
FUNCTION:			Read_All_SHADOW_DATA()
				
DESCRIPTION:		This function will read the shadow registers' data
					and store it in the part_data structure.
					It reads the same shadow registers that the demo board 
					reads. 
===========================================================================*/
void Read_All_SHADOW_DATA()
{
	int site, reg_idx;

	for(reg_idx=0; reg_idx<32; reg_idx++)
		serial.read(0x1180 + reg_idx*4);	//BA EE1 shadow starts at addr 0x1180 and goes to 0x1200

	serial.run();	//Here is where data is actual read back from QueuedIO vectors (read vectors)

	//Readback Queue data 
	for(reg_idx=0; reg_idx<32; reg_idx++)
	{
		serial.dequeue(temp_read_result);	//each serial.dequeue pulls the next vector read results in sequence
		FOR_EACH_SITE(site)
			part_data[site].Register_data[reg_idx] = temp_read_result[site];
	}


	return;
}




/*==========================================================================
FUNCTION:			Read_All_EEPROM_DATA()
				
DESCRIPTION:		This function will read the data bits from all 40 registers 
					and store it in the part_data structure
===========================================================================*/
void Read_All_EEPROM_DATA()
{
	int site, reg_idx;

	//Read EEPROM0 contents, only 8 Registers
	for(reg_idx=0; reg_idx<8; reg_idx++)
		serial.read(0x3000 + reg_idx*4);	//EE0 - Reg0 starts at ADDR 0x1000

	//Read EEPROM1 contents, 32 regs
	for(reg_idx=0; reg_idx<32; reg_idx++)
		serial.read(0x1300 + reg_idx*4);	//EE1 - Reg0 starts at ADDR 0x1100

	serial.run();	//Here is where data is actual read back from ALL 40 registers (40 QueuedIO vectors)

	//Readback Queue data from EEPROM0 and EEPROM1
	for(reg_idx=0; reg_idx<40; reg_idx++)
	{
		serial.dequeue(temp_read_result);	//each serial.dequeue pulls the next vector read results in sequence
		FOR_EACH_SITE(site)
			part_data[site].Register_data[reg_idx] = temp_read_result[site];
	}

	////Read EEPROM1 contents, first 20 Registers
	//for(reg_idx=0; reg_idx<20; reg_idx++)
	//	serial.read(0x1100 + reg_idx*4);	//EE1 - Reg0 starts at ADDR 0x1100
	//serial.run();

	////Readback Queue data from EEPROM1
	//for(reg_idx=8; reg_idx<29; reg_idx++)
	//{
	//	serial.dequeue(temp_read_result);
	//	FOR_EACH_SITE(site)
	//		part_data[site].Register_data[reg_idx] = temp_read_result[site];
	//}

	////Read EEPROM1 contents, next 12 Registers
	//for(reg_idx=20; reg_idx<32; reg_idx++)
	//	serial.read(0x1100 + reg_idx*4);	//EE1 - Reg21 starts at ADDR 0x1154
	//serial.run();

	////Readback Queue data from EEPROM1
	//for(reg_idx=2; reg_idx<32; reg_idx++)
	//{
	//	serial.dequeue(temp_read_result);
	//	FOR_EACH_SITE(site)
	//		part_data[site].Register_data[reg_idx] = temp_read_result[site];
	//}
	return;
}

/*==========================================================================
FUNCTION:			Write_NVM_Registers()
				
DESCRIPTION:		This function will take in 32 sequential register writes
					and write them to EE1 registers 0 to 31

===========================================================================*/

void	Write_NVM_Registers( unsigned long NVM_WRITE[32] )
{
	serial.read(0x1384);
	tmMap.ee0_ctrl.b.ee0_stndby_en = 0;	//Activate trim EEPROM controller
	serial.write(tmMap.ee0_ctrl);
	serial.run();
	lwait(1 MSEC);

	serial.write(0x200C, 0x0005F588);
	serial.write(0x20F0, 0x00000154);
	serial.read(0x212C);
	serial.run();
	serial.dequeue(temp_read_result); //Should read back 1
	serial.write(0x212C, 0x00000001);
	serial.run();
	lwait(1 MSEC);

	//Make sure EEPROM is NOT in DFT, block, and secded_bpas modes
	tmMap.dft_ee_cfg.b.ee0_dft_en = 0;				//Disable DFT functions EE0
	tmMap.dft_ee_cfg.b.ee1_dft_en = 0;				//Disable DFT functions EE1
	tmMap.dft_ee_cfg.b.ee0_mr_secded_bpas = 0;		//Disable entire word read/write	access on EE0
	tmMap.dft_ee_cfg.b.ee1_mr_secded_bpas = 0;		//Disable entire word read/write	access on EE1
	tmMap.dft_ee_cfg.b.ee_dft_block_mode = 0;		//return to normal writing mode
	serial.write(tmMap.dft_ee_cfg);
	serial.run();


	tmMap.ee0_ctrl.b.ee0_stndby_en = 1;				//Disable EEPROM 0 by enabling EE0 standby
	tmMap.ee1_ctrl.b.ee1_stndby_en = 0;				//Enable EEPROM 1 by disabling EE1 standby
	tmMap.clkm_ctrl.b.app_clk_sel = 1;				//choose PLL clock, not RCO, as the EEPROM timing is based off the higher PLL clk.
	serial.write(tmMap.ee0_ctrl);
	serial.write(tmMap.ee1_ctrl);
	serial.write(tmMap.clkm_ctrl);
	serial.run();

	for(int i=0; i<32; i++)
	{
		tmMap.ee1_ctrl.b.ee1_wr_mode_sel = 1;			//Set EE1 to erase cycle only
		serial.write(tmMap.ee1_ctrl);
		serial.run();
		lwait(3 MSEC);


		serial.write((int)0x1300 + i*4, (unsigned long)0x0);	//EE1 - Reg0 starts at ADDR 0x1300
		serial.run();
		lwait(6 MSEC);

		serial.write((int)0x1300 + i*4, (unsigned long)0x0);	//EE1 - Reg0 starts at ADDR 0x1300
		serial.run();
		lwait(1 MSEC);
		
		tmMap.ee1_ctrl.b.ee1_wr_mode_sel = 2;			//Set EE1 to program cycle only
		serial.write(tmMap.ee1_ctrl);
		serial.run();
		lwait(3 MSEC);		


		serial.write((int)0x1300 + i*4, NVM_WRITE[i]);	//EE1 - Reg0 starts at ADDR 0x1300
		serial.write((int)0x1300 + i*4, NVM_WRITE[i]);	//EE1 - Reg0 starts at ADDR 0x1300
		serial.run();
		lwait(6 MSEC);

		lwait(10000);
	}

	tmMap.ee1_ctrl.b.ee1_wr_mode_sel = 0;			//Set EE1 to normal erase and program cycles
	serial.write(tmMap.ee1_ctrl);
	serial.run();
	lwait(1 MSEC);

	return;
}

/*==========================================================================
FUNCTION:			Clear_NVM_Registers()
				
DESCRIPTION:		This function will clear the EEPROM data of EE1 registers
					0 to 31 

===========================================================================*/

void Clear_NVM_Registers()
{
									  //0,8,16,24	1,9,17,25	2,10,18,26	3,11,19,27	4,12,20,28	5,13,21,29	6,14,22,30	7,15,23,31
	unsigned long NVM_REG_Clear[32]  = {0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
										0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
										0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
										0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000};

	////////////////////////////////////////////////////////////////////////////////////////////////
	//Clear the registers back to 0
	//Make sure EEPROM is NOT in DFT, block, and secded_bpas modes
	tmMap.dft_ee_cfg.b.ee0_dft_en = 0;				//Disable DFT functions EE0
	tmMap.dft_ee_cfg.b.ee1_dft_en = 0;				//Disable DFT functions EE1
	tmMap.dft_ee_cfg.b.ee0_mr_secded_bpas = 0;		//Disable entire word read/write	access on EE0
	tmMap.dft_ee_cfg.b.ee1_mr_secded_bpas = 0;		//Disable entire word read/write	access on EE1
	tmMap.dft_ee_cfg.b.ee_dft_block_mode = 0;		//return to normal writing mode
	serial.write(tmMap.dft_ee_cfg);
	serial.run();


	tmMap.ee0_ctrl.b.ee0_stndby_en = 1;				//Disable EEPROM 0 by enabling EE0 standby
	tmMap.ee1_ctrl.b.ee1_stndby_en = 0;				//Enable EEPROM 1 by disabling EE1 standby
	tmMap.clkm_ctrl.b.app_clk_sel = 1;				//choose PLL clock, not RCO, as the EEPROM timing is based off the higher PLL clk.
	serial.write(tmMap.ee0_ctrl);
	serial.write(tmMap.ee1_ctrl);
	serial.write(tmMap.clkm_ctrl);
	serial.run();

	for(int i=0; i<32; i++)
	{
		tmMap.ee1_ctrl.b.ee1_wr_mode_sel = 1;			//Set EE1 to erase cycle only
		serial.write(tmMap.ee1_ctrl);
		serial.run();
		lwait(3 MSEC);


		serial.write((int)0x1300 + i*4, (unsigned long)0x0);	//EE1 - Reg0 starts at ADDR 0x1300
		serial.run();
		lwait(6 MSEC);

		serial.write((int)0x1300 + i*4, (unsigned long)0x0);	//EE1 - Reg0 starts at ADDR 0x1300
		serial.run();
		lwait(1 MSEC);
		
		tmMap.ee1_ctrl.b.ee1_wr_mode_sel = 2;			//Set EE1 to program cycle only
		serial.write(tmMap.ee1_ctrl);
		serial.run();
		lwait(3 MSEC);		


		serial.write((int)0x1300 + i*4, NVM_REG_Clear[i]);	//EE1 - Reg0 starts at ADDR 0x1300
		serial.write((int)0x1300 + i*4, NVM_REG_Clear[i]);	//EE1 - Reg0 starts at ADDR 0x1300
		serial.run();
		lwait(6 MSEC);

		lwait(10000);
	}

	tmMap.ee1_ctrl.b.ee1_wr_mode_sel = 0;			//Set EE1 to normal erase and program cycles
	serial.write(tmMap.ee1_ctrl);
	serial.run();
	lwait(1 MSEC);

	return;
}

/*==========================================================================
FUNCTION:			Read_All_EEPROM_WORD()
				
DESCRIPTION:		This function will read the entire word from all 40 
					registers and store the data and ECC/parity in the 
					part_data structure
===========================================================================*/
void Read_All_EEPROM_WORD()
{
	int site, reg_idx;

	serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
	serial.run();
	serial.dequeue(temp_read_result);

	//Read EEPROM0 contents, 8 Registers, first ECC/parity then data
	for(reg_idx=0; reg_idx<8; reg_idx++)
	{	
		serial.read(0x3000 + reg_idx*4);	//EE0 ECC/parity - Reg0 starts at ADDR 0x1000
		serial.read(0x3000 + reg_idx*4);	//EE0 DATA - Reg0 starts at ADDR 0x1000
	}

	//Read first 12 EEPROM1 register contents
	for(reg_idx=0; reg_idx<12; reg_idx++)
	{
		serial.read(0x1300 + reg_idx*4);	//EE1 ECC/parity - Reg0 starts at ADDR 0x1100
		serial.read(0x1300 + reg_idx*4);	//EE1 DATA - Reg0 starts at ADDR 0x1100
	}
	serial.run();	//Here is where data is actual read back from all 40 QueuedIO vectors

	//Readback Queue data from the first 20 EEPROM regisers (40 vectors)
	for(reg_idx=0; reg_idx<20; reg_idx++)
	{
		serial.dequeue(temp_read_result);	//each serial.dequeue pulls the next vector read results in sequence. This one pulls the ECC
		FOR_EACH_SITE(site)
		{
			part_data[site].ECC_data[reg_idx] = temp_read_result[site];
		}
		serial.dequeue(temp_read_result);	//each serial.dequeue pulls the next vector read results in sequence. This one pulls the data
		FOR_EACH_SITE(site)
		{
			part_data[site].Register_data[reg_idx] = temp_read_result[site];
		}
	}

	//Read the remaining 20 EEPROM1 register contents (40 vectors)
	for(reg_idx=12; reg_idx<32; reg_idx++)
	{
		serial.read(0x1300 + reg_idx*4);	//EE1 ECC/parity - Reg0 starts at ADDR 0x1100
		serial.read(0x1300 + reg_idx*4);	//EE1 DATA - Reg0 starts at ADDR 0x1100
	}
	serial.run();	//Here is where data is actual read back from all 40 QueuedIO vectors

	//Readback Queue data from the last 20 EEPROM regisers
	for(reg_idx=20; reg_idx<40; reg_idx++)
	{
		serial.dequeue(temp_read_result);	//each serial.dequeue pulls the next vector read results in sequence. This one pulls the ECC
		FOR_EACH_SITE(site)
		{
			part_data[site].ECC_data[reg_idx] = temp_read_result[site];
		}
		serial.dequeue(temp_read_result);	//each serial.dequeue pulls the next vector read results in sequence. This one pulls the data
		FOR_EACH_SITE(site)
		{
			part_data[site].Register_data[reg_idx] = temp_read_result[site];
		}
	}
lwait(1);

	return;
}


/*==========================================================================
FUNCTION:			EE_Check_Data( int expect_even, int expect_odd, int site )
				
DESCRIPTION:		This function will check all data bits in all registers 
					for the selected reference data values
===========================================================================*/
unsigned long int EE_Check_Data( int expect_even, int expect_odd, int site )
{
	int i, result;
	unsigned long int	expected_value_DATA[2];

	result=0;
	if( expect_even == 11 )
	{
		expected_value_DATA[0] = 0xFFFFFFFF; //32 bits of 1s
	}
	else if( expect_even == 0 )
	{
		expected_value_DATA[0] = 0;	//32 bits of 0s
	}
	else if( expect_even == 1 )
	{
		expected_value_DATA[0] = 0x55555555;	//010101...
	}
	else if( expect_even == 2 )
	{
		expected_value_DATA[0] = 0xAAAAAAAA; //101010...
	}
	else
	{
		expected_value_DATA[0] = 0;
	}

	if( expect_odd == 11 )
	{
		expected_value_DATA[1] = 0xFFFFFFFF; //32 bits of 1s
	}
	else if( expect_odd == 0 )
	{
		expected_value_DATA[1] = 0;	//32 bits of 0s
	}
	else if( expect_odd == 1 )
	{
		expected_value_DATA[1] = 0x55555555;	//010101...
	}
	else if( expect_odd == 2 )
	{
		expected_value_DATA[1] = 0xAAAAAAAA; //101010...
	}
	else
	{
		expected_value_DATA[1] = 0;
	}

	for(i=0; i<40; i++ )
	{
		if( i%2 == 0 )
		{
			result +=  expected_value_DATA[0] ^ part_data[site].Register_data[i];	//XOR the expected with the Real
		}
		else
		{
			result +=  expected_value_DATA[1] ^ part_data[site].Register_data[i];	//XOR the expected with the Real
		}
	}

	return( result );
}



/*==========================================================================
FUNCTION:			EE_Check_Word( int expect_even, int expect_odd, int site )
				
DESCRIPTION:		This function will check all bits (data + SECDED) in all registers 
					for the selected reference data values
===========================================================================*/
unsigned long int EE_Check_Word( int expect_even, int expect_odd, int site )
{
	int i, result;
	unsigned long int	expected_value_DATA[2];
	unsigned long int	expected_value_ECC[2];

	result=0;
	if( expect_even == 11 )
	{
		expected_value_DATA[0] = 0xFFFFFFFF; //32 bits of 1s
		expected_value_ECC[0] = 0xFFFFFFFF & 0x7F; //mask ECC bits
	}
	else if( expect_even == 0 )
	{
		expected_value_DATA[0] = 0;	//32 bits of 0s
		expected_value_ECC[0] = 0;
	}
	else if( expect_even == 1 )
	{
		expected_value_DATA[0] = 0x55555555;	//010101...
		expected_value_ECC[0] = 0x55555555 & 0x7F;  //mask ECC bits
	}
	else if( expect_even == 2 )
	{
		expected_value_DATA[0] = 0xAAAAAAAA; //101010...
		expected_value_ECC[0] = 0xAAAAAAAA & 0x7F;  //mask ECC bits
	}
	else
	{
		expected_value_DATA[0] = 0;
		expected_value_ECC[0] = 0;
	}

	if( expect_odd == 11 )
	{
		expected_value_DATA[1] = 0xFFFFFFFF; //32 bits of 1s
		expected_value_ECC[1] = 0xFFFFFFFF & 0x7F; //mask ECC bits
	}
	else if( expect_odd == 0 )
	{
		expected_value_DATA[1] = 0;	//32 bits of 0s
		expected_value_ECC[1] = 0; //mask ECC bits
	}
	else if( expect_odd == 1 )
	{
		expected_value_DATA[1] = 0x55555555;	//010101...
		expected_value_ECC[1] = 0x55555555 & 0x7F; //mask ECC bits	
	}
	else if( expect_odd == 2 )
	{
		expected_value_DATA[1] = 0xAAAAAAAA; //101010...
		expected_value_ECC[1] = 0xAAAAAAAA & 0x7F; //mask ECC bits
	}
	else
	{
		expected_value_DATA[1] = 0;
		expected_value_ECC[1] = 0;
	}

	for(i=0; i<40; i++ )
	{
		if( i%2 == 0 )
		{
			result +=  expected_value_DATA[0] ^ part_data[site].Register_data[i];	//XOR the expected with the Real
			result +=  expected_value_ECC[0] ^ part_data[site].ECC_data[i];	//XOR the expected with the Real
		}
		else
		{
			result +=  expected_value_DATA[1] ^ part_data[site].Register_data[i];	//XOR the expected with the Real
			result +=  expected_value_ECC[1] ^ part_data[site].ECC_data[i];	//XOR the expected with the Real
		}
	}

	return( result );
}

/*==================================================================================================
FUNCTION:			secdedCalc(unsigned int ee_data, unsigned int ee_addr, unsigned int EE_Sector) 
				
DESCRIPTION:		Template to create string based on dynamic EE_ADDR_W 
					(can be 3 or 5 depending on if EE0 or EE1)
==================================================================================================*/
template <int EE_ADDR_W>
std::string createDataString(char EE_Sector, int ee_addr, int ee_data) {
    std::string data_str = "01" +
                           std::string(EE_ADDR_W % 2 ? "" : "0") +
                           std::bitset<EE_ADDR_W>(ee_addr).to_string() +
                           std::bitset<DATA_W>(ee_data).to_string();
    return data_str;
}



/*==================================================================================================
FUNCTION:			secdedCalc(unsigned int ee_data, unsigned int ee_addr, unsigned int EE_Sector) 
				
DESCRIPTION:		This function will calculate and return the SECDED value (ECC + Parity) for the 
					requested register
					Inputs:
						- ee_data:	Value of the 32 data bits 
						- ee_addr:	The address of the target register as referenced by the EE sector
									Ex: If looking at EE1 Reg3 (the 12th register in the whole EEPROM)
										Then ee_addr should be set as 3
						- EE_Sector: This should be set as 0 for EE0, and 1 for EE1. This dynamically
									 changes the EE address width for the SECDED calculation
==================================================================================================*/
unsigned int secdedCalc(unsigned ee_data, unsigned int ee_addr, unsigned int EE_Sector) 
{
	 
    int		EE_ADDR_W;
	bool	parity = 0, 
			data_str_char_bool = 0;

	EE_ADDR_W = (EE_Sector == 0) ? 3 : 5;  //Set EE_ADDR to 3 if EE0 (8 registers), or 5 if EE1 (32 registers)

   // Concatenate bits, handling odd/even EE_ADDR_W 
    //std::string data_str = "01" +
    //                       std::string(EE_ADDR_W % 2 ? "" : "0") +
    //                       std::bitset<EE_ADDR_W>(ee_addr).to_string() +
    //                       std::bitset<DATA_W>(ee_data).to_string();
	 std::string data_str = (EE_Sector == 0) ? 
                            createDataString<3>('0', ee_addr, ee_data) : 
                            createDataString<5>('1', ee_addr, ee_data); 

    std::bitset<SECDED_WD-1> ham_bits;

    unsigned int j = 1; // Using unsigned int for loop counter 
    int l = 1;
    for (unsigned int i = 1; i < data_str.length() + SECDED_WD; ++i) 
	{
        if (i % j == 0) 
		{
            j <<= 1;
        } 
		else 
		{
			for (int k = 1; k < SECDED_WD; ++k) 
			{
				if ((i >> (k - 1)) & 1) 
				{
                    // Conditional bit flip for pre-C++11
                    //ham_bits[SECDED_WD - k] = (data_str[data_str.length()-1] == '1') ? ham_bits[SECDED_WD - k].flip() : ham_bits[SECDED_WD - k];
					if (data_str[data_str.length() - l] == '1')
					{
						ham_bits[(SECDED_WD-1) - k].flip(); // Flip the bit  
					}
                }
            }
			data_str_char_bool = (data_str[data_str.length() - l] == '1') ? 1 : 0; //update boolean for each char in data_str
            parity ^= data_str_char_bool; 
            ++l;
        }
    }

    // Combine parity and Hamming bits
    for (int k = 0; k < SECDED_WD-1; ++k) {
        parity ^= ham_bits[k];
    }

	
	//Reverse ham_bits[] to correct alignment after conversion to string
	std::bitset<SECDED_WD-1> ham_bits_reverse;
	for(int i = 0; i<(SECDED_WD-1); i++)
	{
		ham_bits_reverse[i] = ham_bits[(SECDED_WD-2)-i];
	}

    // Construct the final SECDED word string
    //std::string secded_str = ham_bits_reverse.to_string();
	std::string secded_str = std::string(1, parity ? '1' : '0') + ham_bits_reverse.to_string();

    // Use strtol for pre-C++11 conversion to int
    char* endptr;
    unsigned int secded_val = static_cast<unsigned int>(strtol(secded_str.c_str(), &endptr, 2));
    return secded_val;
}



/*==========================================================================
FUNCTION:		Create_UniqueID()

STATUS:			Active, but only used when testing material that is not probed

DESCRIPOTION:	Creates a unique ID using, date, minute, hour
and second
===========================================================================*/
void Create_UniqueID()
{
/*
	*	Write Minute & Second (5959) to Lot number, Hour to Wafer (24)
	*	Writing Month,Day,Year is tricky since there are only 16 bits  
*/

	unsigned long int				site;
	unsigned long int				int_year;
	unsigned long int				int_month;
	unsigned long int				int_day;
	unsigned long int				int_hour;
	unsigned long int				int_minute;
	unsigned long int				int_seconds;
//	unsigned long int				datestamp;
	long int						y2k_year_correction;

	char							year[4];
	char							month[4];
	char							day[4];
	char							sec[4];
	char							min[4];
	char							hour[4];
	
	time_t							lt;
	tm								*time_ptr;

	lt = time(NULL);
	time_ptr = localtime(&lt);															

	y2k_year_correction = time_ptr->tm_year - 100;										// years from 1900

	if (y2k_year_correction < 10)	sprintf(year, "%s%d", "0", y2k_year_correction);
	else							sprintf(year, "%d",	y2k_year_correction);
	if (time_ptr->tm_mon+1 < 10)	sprintf(month, "%s%d", "0", time_ptr->tm_mon+1);	// months since Jan, 0-11
	else							sprintf(month, "%d",	time_ptr->tm_mon+1);
	if (time_ptr->tm_mday < 10)		sprintf(day, "%s%d", "0", time_ptr->tm_mday);		// day of the month, 1-31
	else							sprintf(day, "%d",	time_ptr->tm_mday);
	
	sprintf(sec, "%d",	time_ptr->tm_sec);
	sprintf(min, "%d",	time_ptr->tm_min);
	sprintf(hour, "%d",	time_ptr->tm_hour);
	
	int_year = atoi( year );
	int_month = atoi( month );
	int_day = atoi( day );
	int_hour = atoi( hour );
	int_minute = atoi( min );
	int_seconds = atoi( sec );

	//Turn the month, year, and day into a single Hex 
	//int_month = int_month * 1000;
	//int_day = int_day*10;
	//if( int_year >10 )
	//	int_year = (int_year-20);		// Use only the last digit of the year, so 2020 will be 0
	//else
	//	int_year = (int_year-10);		// Use only the last digit of the year, so 2018 will be 8
	//datestamp = int_year + int_month + int_day;	
	//if( datestamp>=65536 )
	//	etsprintf( "\nError in creating the datestamp to be used for unique ID. Number must be <65535\n");


	// This will store the actual time and date into the EEPROM to be used as a unique identifier
	FOR_EACH_SITE(site)
	{
		if( int_year > 63 )
			etsprintf( "\nError in retrieving test hour to be used for unique ID. Number must be <64\n");
		else
			part_data[site].test_year = int_year;

		if( int_month > 12 )
			etsprintf( "\nError in retrieving test hour to be used for unique ID. Number must be <13\n");
		else
			part_data[site].test_month = int_month;

		if( int_day > 31 )
			etsprintf( "\nError in retrieving test hour to be used for unique ID. Number must be <32\n");
		else
			part_data[site].test_day = int_day;

		if( int_hour > 24 )
			etsprintf( "\nError in retrieving test hour to be used for unique ID. Number must be <25\n");
		else
			part_data[site].test_minute = int_hour;

		if( int_minute > 60 )
			etsprintf( "\nError in retrieving test minute to be used for unique ID. Number must be <61\n");
		else
			part_data[site].test_second = int_minute; 

		if( int_seconds > 60 )
			etsprintf( "\nError in retrieving test second to be used for unique ID. Number must be <61\n");
		else
			part_data[site].test_second = int_seconds + site; //add site # to seconds to create unique ID for each DUT when running multiple sites. Max of 4 sites to keep it under 64 (6 bits)

		
		dut_id[site] = ((int_year<<26)&0x7C000000) + ((int_month<<22)&0x3C00000) + ((int_day<<17)&0x3E0000) + ((int_hour<<12)&0x1F000) + ((int_minute<<6)&0xFC0) + ((int_seconds+site)&0x3F); //add site # to seconds to create unique ID for each DUT when running multiple sites. Max of 4 sites to keep it under 64 (6 bits)
		ms_dut_id_cfg[site].b.DUT_ID = dut_id[site];		
	}
 
	return;
}


/*==========================================================================
FUNCTION:		Read_UniqueID( int DSIndex )

DESCRIPOTION:	Parses and logs the unique ID info previously read back 
				from the EEPROM 
					- date, minute, hour, and second
===========================================================================*/
void Read_UniqueID( int DSIndex )
{
/*
	*	Read mm/dd/y from y-x (16 bit from register 0)
	*	Read minsec (5959) from 16 bit lot number which is in register 1
	*	Read hour from 6 bit wafer number which is in register 1
*/

	//int				year[4];
	//int				month[4];
	//int				day[4];
	//int				sec[4];
	//int				min[4];
	//int				hour[4];
	//int				datestamp[4];
	//int				test_site[4];
	//int				site;

	//unsigned long int	timestamp[NUM_SITES];


	//FOR_EACH_SITE(site)
	//{		
	//	datestamp[site]	=  (part_data[site].Register_data[0]  >> 6) & 0x0000FFFF;	
	//	hour[site]	=  part_data[site].Register_data[1] & 0x000000FF;
	//	sec[site]	=  (part_data[site].Register_data[1]  >> 6) & 0x000000FF;
	//	min[site]	=  (part_data[site].Register_data[1]  >> 14) & 0x000000FF;	
	//	test_site[site]	= part_data[site].Register_data[2] & 3;

	//	datestamp[site]=part_data[site].test_datestamp;
	//	// do maths to extract the month,day and year because they are convuluted to one 16 bit, the format is 12319 (mm/dd/y)
	//	year[site]	=	datestamp[site] % 10; //12319 % 10 = 9
	//	month[site]	=	datestamp[site] / 1000;	//12319 / 1000 = 12
	//	day[site]	=	((datestamp[site] % 1000) - year[site]) / 10; //12319 % 1000 -> 319 - 9 -> 310 / 10 = 31	

	//	// The timestamp will be a unique part ID number based on the time the EEPROM was programmed.
	//	timestamp[site]= part_data[site].test_hour*1000 + part_data[site].test_minute*10 + part_data[site].test_second;

	//	// Datalog the test date
	//	msLogData( site, DLogDesc[DSIndex], DFormat[DSIndex], LimitLo[DSIndex], LimitHi[DSIndex], datestamp[site], Units[DSIndex] );

	//	// Datalog the time to be used as an ID number
	//	msLogData( site, DLogDesc[DSIndex+1], DFormat[DSIndex+1], LimitLo[DSIndex+1], LimitHi[DSIndex+1], timestamp[site], Units[DSIndex+1] );

	//}
	return;
}



/*==========================================================================
FUNCTION:			PIB_DAC_UNLOCK()
				
DESCRIPTION:		This function will unlock the on-board DAC and set the
					output to 0V 
				***MAKE SURE CORRECT DPINs ARE CONNECTED TO ONBOARD DAC***
===========================================================================*/
void PIB_DAC_UNLOCK() 
{
	//INT64		write_data[18]; //DAC has 18 bits
	//UINT64		cbitValue;
	int			dss_divider; 
				//dac_code,
				//site,
				//kstat[32], 
				//mstat[32];
	//RESULTS_STR HALF_VREFP[NUM_SITES], 
				//HALF_VREFN[NUM_SITES], 
				//DAC_0V_OFFSET[NUM_SITES],
				//temp1[NUM_SITES],
				//temp2[NUM_SITES];

	double	target_freq = FREQ_100KHZ; //Update THIS to change digital freq.
	double		period_ns = 1/target_freq*1E9 ; //period in nS
	dss_divider = (int)(MASTER_CLOCK_FREQ_50MHZ/(target_freq)); //period = 10uS
	dpinperiod( dss_divider ); 
	
	//The DPINs between the DUT and the PIB DAC are shared and defined as follows:
		// SCLK -> NC1 DPIN 10
		// SDIN ->  SW DPIN 7
		// SYNC -> NC2 DPIN 11
		// LDAC -> GLA DPIN 13   
	//Update vector timing based on chosen digital frequency
//	dpintimeset( "NC1",	"PIB_DAC_UNLOCK",	"DefaultTimesetIn",  DPIN_TS_NORMAL,	DPIN_RZ, period_ns * 0, period_ns * 0.50, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL ); 
//	dpintimeset( "SW",	"PIB_DAC_UNLOCK",	"DefaultTimesetIn",  DPIN_TS_NORMAL,	DPIN_RZ, period_ns * 0.25, period_ns * 0.625, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL ); 
//	dpintimeset( "NC2",	"PIB_DAC_UNLOCK",	"DefaultTimesetIn",  DPIN_TS_NORMAL,	DPIN_NR, period_ns * 0, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL ); 
//	dpintimeset( "NC1",	"PIB_DAC_CODE_IN",	"DefaultTimesetIn",  DPIN_TS_NORMAL,	DPIN_RZ, period_ns * 0, period_ns * 0.50, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL ); 
//	dpintimeset( "SW",	"PIB_DAC_CODE_IN",	"DefaultTimesetIn",  DPIN_TS_NORMAL,	DPIN_RZ, period_ns * 0.25, period_ns * 0.625, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL ); 
//	dpintimeset( "NC2",	"PIB_DAC_CODE_IN",	"DefaultTimesetIn",  DPIN_TS_NORMAL,	DPIN_NR, period_ns * 0, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL ); 
//	dpintimeset( "NC1",	"PIB_DAC_LOCK",	"DefaultTimesetIn",  DPIN_TS_NORMAL,	DPIN_RZ, period_ns * 0, period_ns * 0.50, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL ); 
//	dpintimeset( "SW",	"PIB_DAC_LOCK",	"DefaultTimesetIn",  DPIN_TS_NORMAL,	DPIN_RZ, period_ns * 0.25, period_ns * 0.625, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL ); 
//	dpintimeset( "NC2",	"PIB_DAC_LOCK",	"DefaultTimesetIn",  DPIN_TS_NORMAL,	DPIN_NR, period_ns * 0, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL ); 
//		
//	
//	////Initialize the write_data[] contents
//	//for( int step=0; step<18; step++) //step through all 18 bits of DAC code value
//	//{
//	//	write_data[17 - step] = 0;	
//	//}	
//	//
//	////Update PIB_DAC_CODE_IN vector to 0V DAC Output
//	//dac_code = dpinvecblockwrite( "SW", "PIB_DAC_CODE_IN", DPIN_DRVDATA, 5, 18, write_data, MS_ALL );
//	//lwait(1 MSEC);
//	//	
//
//	////Setup DPINS
//	//dpinforce( "GLA", "0", DPIN_IGNORE_LEVEL, 0.0 , MS_ALL ); //Hold LDAC Low so SYNC updates output register
//	//dpinforce( "SW", "Z", 5.5, 0.0 , MS_ALL ); //Keep SDIN high Z when not clocking in data
//	//dpinforce( "NC1", "0", 5.5, 0.0 , MS_ALL ); //Bring CLK low
//	//dpinforce( "NC2", "1", 5.5, 0.0 , MS_ALL ); //Bring SYNC high so vector pattern can bring SYNC low to enable DAC input shift registers	
//	//lwait(1 MSEC);
//
//	////Set DAC Output to 0V
//	//mcurun(MCU_NOANALOG, "PIB_DAC_CODE_IN");
//	DAC_VOUT[0]=0; DAC_VOUT[1]=0;  DAC_VOUT[2]=0; DAC_VOUT[3]=0; 
//	SET_PIB_DAC_VOUT(DAC_VOUT); 
//	lwait(1 MSEC); //extra wait time
//
//
//	//Write to the DAC control address to unlock the part after initial power-up. 
//	//Since the output reg was set to 0V, the output will now go to 0V
//	mcurun( MCU_NOANALOG, "PIB_DAC_UNLOCK" ); 
//	lwait(1 MSEC); //extra wait time
//
//	 
////mark(0);
//	//
//	//SHOULD MOVE THIS TO USER_INIT ONCE DEBUGGED IF IT TAKES TOO LONG********************************************************************************************************************************
//		//Check if relays are closed or not. If not, close them now, then re-open at CLEAN UP 
//			cbitValue = cbitstat(0); //Read status of cbits 0 – 63
//			gprstat(kstat, mstat); //Put GPR status in kstat and mstat
//			if(kstat[26] != 1)
//			{
//				gprclosek(GPK27_QMSAL_to_GND_or_DIF); //float QMS
//				lwait(1 MSEC);
//			}
//			if ((cbitValue & 0x200000000000000) != 0x200000000000000)
//			{
//				cbitclose(	DAC_BUFF_OUT_to_PWM_or_SA_K57); //connect DAC to ADC buffer amp
//				lwait(1 MSEC);
//			}
//			if ((cbitValue & 0x200000) != 0x200000)
//			{
//				cbitclose(	DAC_BUFF_to_NC_or_QMSA_K21); //connect DAC to QMSA
//				lwait(1 MSEC);
//			}
//		
//		//Find actual PIB DAC VREFP and VREFN values
//			FOR_EACH_SITE(site)
//			{
//				DACOUT_0p5_error[site] = 99; //Initiallize the error compensation variables so the error comp is disengaged in "SET_PIB_DAC_VOUT"
//				DACOUT_4p5_error[site] = 99;
//				VREFP[site] = 5; //initiallize to ideal VREFP voltage
//				VREFN[site] = 0; //initiallize to ideal VREFN voltage 
//				DAC_VOUT[site] = 2.5; //if VREFP is 5V, this will set the DAC to half it's negative output (code 65535) I do this because setting the DAC has a hard time going straight to the voltage rail.
//			}
//			
//			qmsset( QMSA_GP, QMS_5V, QMS_10KHZ );
//			
//			SET_PIB_DAC_VOUT(DAC_VOUT); 
//			lwait(1000 MSEC);              /////////////////////NEEDS RIDICULOUS WAIT TIME OR IT FAILS, BUT WHY
//			qmsmv( QMSA_GP, QMS_PREC, 100, 20.0 );
//			groupgetresults( HALF_VREFP, NUM_SITES );
//			
//			FOR_EACH_SITE(site)
//			{
//				//DAC_VOUT[site] = -2.5; //if VREFN is -5V, this will set the DAC to half it's positive output (code -65536) 
//				DAC_VOUT[site] = 0; //if VREFN is 0V, this will set the DAC 0V (code ?) 
//			}
//			SET_PIB_DAC_VOUT(DAC_VOUT); 
//			lwait(2 MSEC);
//			qmsmv( QMSA_GP, QMS_PREC, 100, 20.0 );
//			groupgetresults( HALF_VREFN, NUM_SITES );
//			
//			FOR_EACH_SITE(site)
//			{
//				VREFP[site] = HALF_VREFP[site].value * 2.0;
//				VREFN[site] = HALF_VREFN[site].value * 2.0;
//			}
//
//
//		//PIB DAC error compensation 
//			FOR_EACH_SITE(site)
//			{
//				DAC_VOUT[site] = 0.5;
//				SET_PIB_DAC_VOUT(DAC_VOUT); 
//				lwait(2 MSEC); //extra wait time
//				qmsmv( QMSA_GP, QMS_PREC, 100, 20.0 );
//				groupgetresults( temp1, NUM_SITES );
//			
//				DAC_VOUT[site] = 4.5;
//				SET_PIB_DAC_VOUT(DAC_VOUT); 
//				lwait(2 MSEC); //extra wait time
//				qmsmv( QMSA_GP, QMS_PREC, 100, 20.0 );
//				groupgetresults( temp2, NUM_SITES );
//
//				DACOUT_0p5_error[site] = 0.5-temp1[site].value;
//				DACOUT_4p5_error[site] = 4.5-temp2[site].value;
//			}
//		
//
//			//SET_PIB_DAC_VOUT(0.0); // Set DAC out to code 0 output  
//		//	qmsmv( QMSA_GP, QMS_PREC, 40, 13.0 );
//		//	groupgetresults( DAC_0V_OFFSET, NUM_SITES );
//	//***************************************************************************************************************************************************************************
//	//
////mytimer = ltime(0);
//
//	//Set back to 0V output 
//	DAC_VOUT[0]=0; DAC_VOUT[1]=0;  DAC_VOUT[2]=0; DAC_VOUT[3]=0; 
//	SET_PIB_DAC_VOUT(DAC_VOUT); // Set DAC out to 0V output
//	lwait(1 MSEC); //extra wait time
//	
//
//
//	//CLEAN UP
//		qmsset( QMSA_GP, QMS_OFF, QMS_10KHZ );
//		
//		//If these relays were originally open, open again. ***Do NOT poll cbit and gpr stat again***
//		if(kstat[26] != 1)
//		{
//			gpropenk(GPK27_QMSAL_to_GND_or_DIF); //float QMS
//			lwait(1 MSEC);
//		}
//		if ((cbitValue & 0x200000000000000) != 0x200000000000000)
//			{
//				cbitopen(	DAC_BUFF_OUT_to_PWM_or_SA_K57); //connect DAC to ADC buffer amp
//				lwait(1 MSEC);
//			}
//		if ((cbitValue & 0x200000) != 0x200000)
//		{
//			cbitopen(	DAC_BUFF_to_NC_or_QMSA_K21); //connect DAC to QMSA
//			lwait(1 MSEC);
//		}

	return;
}




/*==========================================================================
FUNCTION:			SET_PIB_DAC_VOUT()
				
DESCRIPTION:		This function will set the on-board DAC output to 
					specified code value via SPI serial communication 
===========================================================================*/
void SET_PIB_DAC_VOUT(double DAC_VOUT[4]) //(double DAC_Vout[])
{
	INT64			write_data[NUM_SITES][18]; //DAC has 18 bits
	int				site, code_bits[NUM_SITES], DAC_CODE[NUM_SITES];
	unsigned int	Serial_Word[] = {0,0,0,0}; //set up for four sites

//mark(0);
	FOR_EACH_SITE(site)
	{	
		////Convert desired Vout to code values
		////This is for when VREFP = 5V and VREFN = -5V
		//if(DAC_VOUT[site]>0)
		//{
		//	
		//	if( (DACOUT_0p5_error[site] < 99) && (DACOUT_4p5_error[site] < 99) && EN_DAC_COMP) //Check if error compensation should be run 
		//		DAC_VOUT[site] = (DAC_VOUT[site] - ( (DACOUT_4p5_error[site]-DACOUT_0p5_error[site])/(4.5-0.5)) * (DAC_VOUT[site]-4.5) ) + DACOUT_4p5_error[site];
		//	
		//	DAC_CODE[site] = (int)((131071*DAC_VOUT[site])/VREFP[site]); 
	
		//	if(DAC_CODE[site]>131071) //check to make sure code isn't above the max DAC code, This is for when VREFP = 5V and VREFN = -5V
		//		DAC_CODE[site] = 131071;
		//}
		//else 
		//{
		//	if( (DACOUT_0p5_error[site] < 99) && (DACOUT_4p5_error[site] < 99)  && EN_DAC_COMP) //Check if error compensation should be run
		//		DAC_VOUT[site] = (DAC_VOUT[site] - ( (DACOUT_4p5_error[site]-DACOUT_0p5_error[site])/(4.5-0.5)) * (DAC_VOUT[site]-4.5) ) + DACOUT_4p5_error[site];
		//	
		//	DAC_CODE[site] = (int)((-131072*DAC_VOUT[site])/VREFN[site]);
		//	
		//	if(DAC_CODE[site]<-131072) //check to make sure code isn't below the min DAC code
		//		DAC_CODE[site] = -131072;
		//}


		//Convert desired Vout to code values
		//This is for when VREFP = 5V and VREFN = 0V

		DAC_CODE[site] = (int)( (262144/VREFP[site])*DAC_VOUT[site]-131072 );
			if(DAC_CODE[site]>131071) //check to make sure code isn't above the max DAC code, This is for when VREFP = 5V and VREFN = 0V
				DAC_CODE[site] = 131071;
			if(DAC_CODE[site]<-131072) //check to make sure code isn't below the min DAC code
				DAC_CODE[site] = -131072;
		

	
		
		
		Serial_Word[site] = DAC_CODE[site];

		for( int step=0; step<18; step++) //step through all 18 bits of DAC code value
		{
			//Initialize the write_data[] contents
			write_data[site][17 - step] = 0;	
			
			if(((Serial_Word[site]>>step)&1) == 1)				
				write_data[site][17 - step] += 0x1;	
		}
	
		code_bits[site] = dpinvecblockwrite( "nFLT", "PIB_DAC_CODE_IN", DPIN_DRVDATA, 5, 18, write_data[site], site );
	}

	//Setup DPINS
	dpinforce( "GLA", "0", DPIN_IGNORE_LEVEL, 0.0 , MS_ALL ); //Hold LDAC Low so SYNC updates output register
	dpinforce( "nFLT", "Z", 5.5, 0.0 , MS_ALL ); //Keep SDIN high Z when not clocking in data
	dpinforce( "NC1", "0", 5.5, 0.0 , MS_ALL ); //Bring CLK low
	dpinforce( "NC2", "1", 5.5, 0.0 , MS_ALL ); //Bring SYNC high so vector pattern can bring SYNC low to enable DAC input shift registers	
	lwait(500);

	//Run vector to update DAC output register
	mcurun(MCU_NOANALOG, "PIB_DAC_CODE_IN");
	lwait(1 MSEC);

//mytimer = ltime(0);

	return;
}




/*==========================================================================
FUNCTION:			WRITE_RAW_PIB_DAC_CODE()
				
DESCRIPTION:		This function will set the on-board DAC output to 
					specified code value via SPI serial communication 
===========================================================================*/
void WRITE_RAW_PIB_DAC_CODE(int DAC_CODE[4]) //(double DAC_Vout[])
{
	INT64			write_data[NUM_SITES][18]; //DAC has 18 bits
	int				site, code_bits[NUM_SITES];
	unsigned int	Serial_Word[] = {0,0,0,0}; //set up for four sites

//mark(0);
	FOR_EACH_SITE(site)
	{	
		if(DAC_CODE[site]>131071) //check to make sure code isn't above the max DAC code
				DAC_CODE[site] = 131071;
		else if(DAC_CODE[site]<-131072) //check to make sure code isn't below the min DAC code
				DAC_CODE[site] = -131072;

		Serial_Word[site] = DAC_CODE[site];

		for( int step=0; step<18; step++) //step through all 18 bits of DAC code value
		{
			//Initialize the write_data[] contents
			write_data[site][17 - step] = 0;	
			
			if(((Serial_Word[site]>>step)&1) == 1)				
				write_data[site][17 - step] += 0x1;	
		}
	
		code_bits[site] = dpinvecblockwrite( "nFLT", "PIB_DAC_CODE_IN", DPIN_DRVDATA, 5, 18, write_data[site], site );
	}

	//Setup DPINS
	dpinforce( "GLA", "0", DPIN_IGNORE_LEVEL, 0.0 , MS_ALL ); //Hold LDAC Low so SYNC updates output register
	dpinforce( "nFLT", "Z", 5.5, 0.0 , MS_ALL ); //Keep SDIN high Z when not clocking in data
	dpinforce( "NC1", "0", 5.5, 0.0 , MS_ALL ); //Bring CLK low
	dpinforce( "NC2", "1", 5.5, 0.0 , MS_ALL ); //Bring SYNC high so vector pattern can bring SYNC low to enable DAC input shift registers	
	lwait(500);

	//Run vector to update DAC output register
	mcurun(MCU_NOANALOG, "PIB_DAC_CODE_IN");
	lwait(1 MSEC);

//mytimer = ltime(0);

	return;
}






/*==========================================================================
FUNCTION:			PIB_DAC_LOCK()
				
DESCRIPTION:		This function will lock the on-board DAC by tristating 
					it and clampoing output to GND 
					Needs DAC_UNLOCK() to use device again. 
===========================================================================*/
void PIB_DAC_LOCK() 
{
	//Setup DPINS
	dpinforce( "GLA", "0", DPIN_IGNORE_LEVEL, 0.0 , MS_ALL ); //Hold LDAC Low so SYNC updates output register
	dpinforce( "nFLT", "Z", 5.5, 0.0 , MS_ALL ); //Keep SDIN high Z when not clocking in data
	dpinforce( "NC1", "0", 5.5, 0.0 , MS_ALL ); //Bring CLK low
	dpinforce( "NC2", "1", 5.5, 0.0 , MS_ALL ); //Bring SYNC high so vector pattern can bring SYNC low to enable DAC input shift registers	
	lwait(500);

	//Run vector to lock DAC via control register
	mcurun( MCU_NOANALOG, "PIB_DAC_LOCK" );  	

	return;
}



/*============================================================================================================================================
FUNCTION:			CPP_TT_LOGGING(int subtest_code, int overall_code, int ds_index)
				
DESCRIPTION:		This function measures and logs individual cpp subtest test times (TT) and overall cpp test times in each 
					test label, or cpp file. 
					Inputs are the subtest/overall timer function codes and the DSIndex index for logging at the end of the cpp file.
					Subtest timer function codes:
						1: Reset subtest timer (uses timer tag 6)
						0: Capture a subtest time. This does not log anything to the PDS 
								- The subtest timer is automatically reset here. No need to manually reset unless you want to. 
								- Make sure to set the overall_cpp code to anything BUT a 0 or 1 if you are NOT at the end of the cpp file; 
								  otherwise, you will trigger a full reset or trigger the end of overall cpp sequence. 
					Overall timer function codes:
						1: Reset overall timer (uses timer tag 7). Use only at beginning of cpp file.
						0: Capture overall time and log ALL results starting at the DSIndex passed into function. Subtest times logged 
						   in captured order, followed by overall cpp TT. 
					Notes:
						1) No need to update DSIndex in parent function as all logging should be completed at the end of each test label.
						2) Again, make sure to set the overall_cpp code to anything BUT a 0 or 1 if you are NOT at the end of the cpp file; 
						   otherwise, you will trigger a full reset or trigger the end of overall cpp sequence. 
						3) Make sure to start the timers at the beginning of the cpp file with: CPP_TT_LOGGING(1, 1, DSIndex);
						4) The DSIndex is only used when you set overall_code to 0. This triggers the end of the cpp file sequence.
============================================================================================================================================*/
void CPP_TT_LOGGING(int subtest_code, int overall_code, int ds_index)
{
	int		site, Idx;
	double	cpp_subtest_TT = 0,		// Uses timer 6 in CPP_TT_LOGGING function in Misc_Functions.cpp
			overall_cpp_TT = 0;		// Uses timer 7 in CPP_TT_LOGGING function in Misc_Functions.cpp
			
	
	if(subtest_code == 1) // Reset the cpp subtest timer
	{
		mark(6);	// Restart subtest timer using timer mark 6
	}
	else if(subtest_code == 0) // Capture subtest time
	{
		cpp_subtest_TT = ltime(6);									// Capture subtest TT from mark 6
		cpp_subtest_TT = cpp_subtest_TT * 0.001;					// Convert from us to ms
		cpp_subtest_TT_results[num_subtest_TTs] = cpp_subtest_TT;	// Add subtest TT to doubles array (currently set to max of 20 measurements allowed).															
		num_subtest_TTs++;											// Increment number of subtest TT measurements 
		mark(6);													// Restart cpp subtest timer using timer mark 6
	}
	
	
	if(overall_code == 1) // Reset the overall cpp timer
	{
		num_subtest_TTs = 0;	// Reset number of subtest TT measurements
		mark(7);				// Reset overall timer using timer mark 7
	}
	else if(overall_code == 0)	// Capture overall cpp time and log all results
	{
		overall_cpp_TT = ltime(7);					// Capture overall TT from mark 7
		overall_cpp_TT = overall_cpp_TT * 0.001;	// Convert from us to ms

		for (Idx = 0; Idx < num_subtest_TTs; Idx++) // Log all subtest TT results
		{
			FOR_EACH_SITE(site)
			{
				msLogResult( site, ds_index+Idx, cpp_subtest_TT_results[Idx]);
			}
		}

		FOR_EACH_SITE(site) // Log overall TT to last log in test label
		{
			msLogResult(site, ds_index+num_subtest_TTs, overall_cpp_TT);
		}
	}

	return;
}




// Creates a text file that design can use to pinpoint failures
// Function parameters:	DPIN fail structure, number of failures, test type (Logic scan, integrity,...), SDO pin name, device number, DPIN board number
void	CreateVectorFailLog( DPIN_FAILSTR_EX pFailData[], int numfails, char *test_type, char *pin_name, char *device_num, int DPIN_board)
{
	long int		y2k_year_correction;
	int				actual_val;
	int				loop_idx;
	int				position;
	char			datestamp[10];
	char			DataFile[100];
	char			temp_buff[50];
	char			year[4];
	char			month[4];
	char			day[4];
	char			open_message[100];
	char			file_entry[300];
	char			temp[2];

	temp[0] = '\0';	//initialize
	temp[1] = '\0';	//set the null

	ofstream		myfile;

	time_t			lt;
	tm				*time_ptr;

	lt = time(NULL);
	time_ptr = localtime(&lt);															

	y2k_year_correction = time_ptr->tm_year - 100;										// years from 1900

	if (y2k_year_correction < 10)	sprintf(year, "%s%d", "0", y2k_year_correction);
	else							sprintf(year, "%d",	y2k_year_correction);
	if (time_ptr->tm_mon+1 < 10)	sprintf(month, "%s%d", "0", time_ptr->tm_mon+1);	// months since Jan, 0-11
	else							sprintf(month, "%d",	time_ptr->tm_mon+1);
	if (time_ptr->tm_mday < 10)		sprintf(day, "%s%d", "0", time_ptr->tm_mday);		// day of the month, 1-31
	else							sprintf(day, "%d",	time_ptr->tm_mday);
	
	// Store the time and date
	sprintf(datestamp, "_%s_%s_%s", month, day, year);

	// Create the data file name
	sprintf( temp_buff, test_type); 
	// Store in default location...
	sprintf( DataFile, "U:\\Users\\jbutland\\49100\\SCAN\\ate_files\\testerfails_%s%s%s", test_type, datestamp,".txt");

	// Open a new file for writing
	myfile.open (DataFile);

	// Check to make sure file is open, otherwise exit out
	if( !myfile.is_open() ) 
	{
		sprintf( open_message, "Error opening text file %s in default directory location (or program run location).", DataFile );
		etsMessageBox( open_message, MB_OK );
		return;
	}
	// Start dumping fail data into file - limit to size of array - we don't want to create infinite loop....
	if ( numfails< 0x28004)
	{
		for( loop_idx=0; loop_idx<numfails; loop_idx++ )
		{
			// Check the value - if expected low, then it should be high and vice versa
			if( (pFailData[loop_idx].expect[DPIN_board]) > 0 )
				actual_val=0;
			else
				actual_val=1;

			temp[0] = pFailData[loop_idx].label[0];

			if( temp[0] < '0' || temp[0] > '9' )
			{
				for( position=1; position<50; position++ )	//loop for 50 times, this should be more than enough space...
				{
					pFailData[loop_idx].label[position-1] = pFailData[loop_idx].label[position];
				}
			}

			for( position=0; position<50; position++ )	//loop for 50 times, this should be more than enough space...
			{
				temp[0] = pFailData[loop_idx].label[position];

				if( strcmp( temp, "_")==0 )
					pFailData[loop_idx].label[position] = '.';
			}

			// Create the line item entry, then send it to file
			sprintf(file_entry, "Chip %s Pad %s Pattern %s offset %d Value %d\n", device_num, pin_name,  pFailData[loop_idx].label, pFailData[loop_idx].label_offset-1, actual_val);	//in converter 1.6.1-1 the offset was changed so subtract 1 to match up
			myfile << file_entry;
		}
	}
	// Close the file
	myfile.close();

	return;
}

/*===========================================================================================
FUNCTION:		getContentEE1_Reg#()

DESCRIPOTION:	These functions pull the value of the requested EE1 
				register based on the CAS selected.
				
				These are used when comparing measured EE1 data vlaues to 
				the expected CAS register values.
				
				These functions cannot be put into Misc_Functions.cpp because the compiler 
				needs to compile the functions AFTER the user selects the CAS option and 
				the CAS parameters are loaded into the userMap regs
============================================================================================*/
unsigned long getContentEE1_Reg0() 
{ 
	return eeMap.ee1_reg0.frame.fields.content;
}
unsigned long getContentEE1_Reg1() 
{ 
	return eeMap.ee1_reg1.frame.fields.content; 
}
unsigned long getContentEE1_Reg2() 
{ 
	return eeMap.ee1_reg2.frame.fields.content; 
}
unsigned long getContentEE1_Reg3() 
{ 
	return eeMap.ee1_reg3.frame.fields.content; 
}
unsigned long getContentEE1_Reg4() 
{ 
	return eeMap.ee1_reg4.frame.fields.content; 
}
unsigned long getContentEE1_Reg5() 
{ 
	return eeMap.ee1_reg5.frame.fields.content; 
}
unsigned long getContentEE1_Reg6() 
{ 
	return eeMap.ee1_reg6.frame.fields.content; 
}
unsigned long getContentEE1_Reg7() 
{ 
	return eeMap.ee1_reg7.frame.fields.content; 
}
unsigned long getContentEE1_Reg8() 
{ 
	return eeMap.ee1_reg8.frame.fields.content; 
}
unsigned long getContentEE1_Reg9() 
{ 
	return eeMap.ee1_reg9.frame.fields.content; 
}
unsigned long getContentEE1_Reg10() 
{ 
	return eeMap.ee1_reg10.frame.fields.content; 
}
unsigned long getContentEE1_Reg11() 
{ 
	return eeMap.ee1_reg11.frame.fields.content; 
}
unsigned long getContentEE1_Reg12() 
{ 
	return eeMap.ee1_reg12.frame.fields.content; 
}
unsigned long getContentEE1_Reg13() 
{ 
	return eeMap.ee1_reg13.frame.fields.content; 
}
unsigned long getContentEE1_Reg14() 
{ 
	return eeMap.ee1_reg14.frame.fields.content; 
}
unsigned long getContentEE1_Reg15() 
{ 
	return eeMap.ee1_reg15.frame.fields.content; 
}
unsigned long getContentEE1_Reg16() 
{ 
	return eeMap.ee1_reg16.frame.fields.content; 
}
unsigned long getContentEE1_Reg17() 
{ 
	return eeMap.ee1_reg17.frame.fields.content; 
}
unsigned long getContentEE1_Reg18() 
{ 
	return eeMap.ee1_reg18.frame.fields.content; 
}
unsigned long getContentEE1_Reg19() 
{ 
	return eeMap.ee1_reg19.frame.fields.content; 
}
unsigned long getContentEE1_Reg20() 
{ 
	return eeMap.ee1_reg20.frame.fields.content; 
}
unsigned long getContentEE1_Reg21() 
{ 
	return eeMap.ee1_reg21.frame.fields.content; 
}
unsigned long getContentEE1_Reg22() 
{ 
	return eeMap.ee1_reg22.frame.fields.content; 
}
unsigned long getContentEE1_Reg23() 
{ 
	return eeMap.ee1_reg23.frame.fields.content; 
}
unsigned long getContentEE1_Reg24() 
{ 
	return eeMap.ee1_reg24.frame.fields.content; 
}
unsigned long getContentEE1_Reg25() 
{ 
	return eeMap.ee1_reg25.frame.fields.content; 
}
unsigned long getContentEE1_Reg26() 
{ 
	return eeMap.ee1_reg26.frame.fields.content; 
}
unsigned long getContentEE1_Reg27() 
{ 
	return eeMap.ee1_reg27.frame.fields.content; 
}
unsigned long getContentEE1_Reg28() 
{ 
	return eeMap.ee1_reg28.frame.fields.content; 
}
unsigned long getContentEE1_Reg29() 
{ 
	return eeMap.ee1_reg29.frame.fields.content; 
}
unsigned long getContentEE1_Reg30() 
{ 
	return eeMap.ee1_reg30.frame.fields.content; 
}
unsigned long getContentEE1_Reg31() 
{ 
	return eeMap.ee1_reg31.frame.fields.content; 
}


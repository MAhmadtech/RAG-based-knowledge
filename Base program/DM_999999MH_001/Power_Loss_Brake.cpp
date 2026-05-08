#include	"includes.h"

// Test Function: PLB
ETS_PRGFLOW_FUNC PLB( int DSIndex, LPCTSTR TestLabel )
{
	CPP_TT_LOGGING(1, 1, DSIndex); // CPP_TT_LOGGING(subtest_code, overall_code, ds_index) See funtion for notes on operation. 
	
    //////////////////////////////////////
    // Update test numbering information
    SetTestNumber( TestNmbr[DSIndex] );
    SetSubTestNumber( SubTestNmbr[DSIndex] );

//	int site;
//
//	RESULTS_STR V_plb_vbb_rise[NUM_SITES], V_plb_vbb_fall[NUM_SITES], V_plb_vbb_hys[NUM_SITES];
//	RESULTS_STR plb_startup_osc_freq_SA[NUM_SITES], plb_startup_ton_SA[NUM_SITES], plb_startup_toff_SA[NUM_SITES], plb_startup_dc_SA[NUM_SITES];
//	RESULTS_STR plb_startup_osc_freq_SB[NUM_SITES], plb_startup_ton_SB[NUM_SITES], plb_startup_toff_SB[NUM_SITES], plb_startup_dc_SB[NUM_SITES];
//	RESULTS_STR plb_startup_osc_freq_SC[NUM_SITES], plb_startup_ton_SC[NUM_SITES], plb_startup_toff_SC[NUM_SITES], plb_startup_dc_SC[NUM_SITES];
//	RESULTS_STR plb_low_boost_gla_off[NUM_SITES], plb_low_boost_glb_off[NUM_SITES], plb_low_boost_glc_off[NUM_SITES];
//	RESULTS_STR plb_boost_osc_freq_GLA[NUM_SITES], plb_boost_ton_GLA[NUM_SITES], plb_boost_toff_GLA[NUM_SITES], plb_boost_dc_GLA[NUM_SITES];
//	RESULTS_STR plb_boost_osc_freq_GLB[NUM_SITES], plb_boost_ton_GLB[NUM_SITES], plb_boost_toff_GLB[NUM_SITES], plb_boost_dc_GLB[NUM_SITES];
//	RESULTS_STR plb_boost_osc_freq_GLC[NUM_SITES], plb_boost_ton_GLC[NUM_SITES], plb_boost_toff_GLC[NUM_SITES], plb_boost_dc_GLC[NUM_SITES];
//	RESULTS_STR plb_vbias_vbb6v[NUM_SITES], plb_boost_ibb_12v[NUM_SITES], plb_vbias_vbb12v[NUM_SITES], plb_boost_ibb_90v[NUM_SITES], plb_vbias_vbb90v[NUM_SITES];
//	RESULTS_STR plb_vbias12v_ilsd[NUM_SITES];
//	RESULTS_STR plb_vpos_vbb5v[NUM_SITES], plb_vpos_vbb90v[NUM_SITES];
//	RESULTS_STR plb_startup_sw_current_sa[NUM_SITES], plb_startup_sw_current_sb[NUM_SITES], plb_startup_sw_current_sc[NUM_SITES];
//	RESULTS_STR plb_startup_rising[NUM_SITES], plb_startup_falling[NUM_SITES], plb_startup_hys[NUM_SITES];
//	RESULTS_STR plb_vboost_rising[NUM_SITES], plb_vboost_falling[NUM_SITES], plb_vboost_hys[NUM_SITES];
//	RESULTS_STR plb_gla_4p5vbb_sink[NUM_SITES], plb_glb_4p5vbb_sink[NUM_SITES], plb_glc_4p5vbb_sink[NUM_SITES];
//	RESULTS_STR plb_gla_8vbb_sink[NUM_SITES], plb_glb_8vbb_sink[NUM_SITES], plb_glc_8vbb_sink[NUM_SITES];
//	RESULTS_STR plb_gla_12vbb_sink[NUM_SITES], plb_glb_12vbb_sink[NUM_SITES], plb_glc_12vbb_sink[NUM_SITES];
//	RESULTS_STR plb_gla_12vbb_src[NUM_SITES], plb_glb_12vbb_src[NUM_SITES], plb_glc_12vbb_src[NUM_SITES];
//	RESULTS_STR plb_gla_12vbb_tm_src[NUM_SITES], plb_glb_12vbb_tm_src[NUM_SITES], plb_glc_12vbb_tm_src[NUM_SITES];
//	RESULTS_STR plb_gla_8vbb_tm_src[NUM_SITES], plb_glb_8vbb_tm_src[NUM_SITES], plb_glc_8vbb_tm_src[NUM_SITES];
//
//	RESULTS_STR	plb_vin_pulldown[NUM_SITES];
//
//	test_block=POWER_LOSS_BRAKE;
////
////    ___ _    ___    __   _____ ___   _____ _               _        _    _ 
////   | _ \ |  | _ )   \ \ / / _ ) _ ) |_   _| |_  _ _ ___ __| |_  ___| |__| |
////   |  _/ |__| _ \_   \ V /| _ \ _ \   | | | ' \| '_/ -_|_-< ' \/ _ \ / _` |
////   |_| |____|___( )   \_/ |___/___/   |_| |_||_|_| \___/__/_||_\___/_\__,_|
////                |/                                                         
////
//	tmMap.init();
//	//userMap.init();
//
//	int	dss_divider = (int)(MASTER_CLOCK_FREQ_50MHZ/(FREQ_50KHZ));
//	dpinperiod( dss_divider );
////
//// Standard setup
////
//	dpinviset( "ROSC", DPIN_OFF, 5, DPIN_8V, DPIN_8UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL ); //remove pullup on ROSC because need to measure the DAC out of ROSC
//	lwait(1 MSEC);
//
//	cbitclose(	ROSC_to_NC_or_24p9k_K59,
//				VREF_to_NC_or_CAP_K8 );
//	gprclosem(	VBB_PIN11_SPUD_GPM12,
//				SENN_PIN20_APU20_GPM25,
//				VIN_PIN21_APU21_GPM26 );
//	gprclosek(	SENN_PIN15_APU15_GPK16,
//				SENP_PIN17_APU17_GPK18,
//				VREF_PIN7_APU7_GPK8,
//				VBIAS_PIN16_APU16_GPK17);
//	cbitclose(	BUFF_27p4kOhm_Open_or_Short_K6,
//				BUFF_17p8Ohm_Open_or_Short_K7,
//				SX_to_NC_or_BUFF_K12,
//				BUFF_to_PULLDOWN_or_PULLUP_K56);
//	lwait(2 MSEC);
//
//// Matrix connection for pull-up
//	FOR_EACH_SITE(site)
//	{
//		if(site == 0)
//			maton(MTX0, MTX3);	// Site 1
//		if(site == 2)
//			maton(MTX8, MTX11);	// Site 3
//	}
//	//maton(MTX_SPUAH_GP, MTX_SPUBL_GP);
//	sp100set( SA_SPUA_GP, SP_FV, 4.5, SP_10V, SP_20MA );
//
//	dpinforce( "PWM", "0", DIG_HI_1p8, DIG_LO );
//
//	sp100set(VBB_SPUD_GP, SP_FVAWG, 0.0, SP_100V, SP_100MA );
//// VBIAS is left open
//	apu12set(VIN_APU21_GP, APU12_FV, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//	apu12set(SENN_APU20_GP, APU12_FV, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//	apu12set(SENP_APU17_GP, APU12_FV, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//	apu12set(SENN_APU15_GP, APU12_FV, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
////
//// Now connect SA to a QMS to measure voltage, this will let us know when SA starts switching
////
//	cbitclose( SA_PIN0_to_NC_or_QMSA_K32 );			// Connect QMS to SA
//	lwait(2 MSEC);
//	qmsset( QMSA_GP, QMS_10V, QMS_10KHZ );
//
////	apu12set(SA_APU0_GP, APU12_FV, 2.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );			// Setup SA to measure current
//
//	sp100awgselect(VBB_SPUD_GP, "PLB_VBB_THOLD_AWG", 1, 1, (sizeof(PLB_VBB_THOLD_AWG_Data)/sizeof(double)), 0 );
////	apu12adcmode(SA_APU0_GP, APU12_MI_1X, 1);
//	qmsadcmode( QMSA_GP, QMS_ADC16 );
//	mcuconnect( MCU_CH0, "GROUP%d", VBB_SPUD_GP);
////	mcuconnect( MCU_CH0, "GROUP%d", SA_APU0_GP);
//	mcuconnect( MCU_CH0, "GROUP%d", QMSA_GP);
//
//	mcumode(MCU_CH0, MCU_CLK, 2500, MCU_CLKA, MCU_TRIGNORMAL, 0.0 );
//
//	lwait(500);
//
//	mcurun( PLB_VBB_SEQ, MCU_NODIGITAL );			
//	
//	namearray( "plb_vbb_thold" , NAMEARRAY_QMS_DSP, QMSA_GP, 1 );
//	lwait(500); 
//
//	dspwhereat( "plb_vbb_thold", 100, 1, 2.5 );
//	groupgetresults(V_plb_vbb_rise, NUM_SITES );
//
//	FOR_EACH_SITE( site )
//	{
//		V_plb_vbb_rise[site].value = PLB_VBB_THOLD_AWG_Data[(int)V_plb_vbb_rise[site].value];
//	}
//
//	dspwhereat( "plb_vbb_thold", 100, 200, 2.5 );
//	groupgetresults(V_plb_vbb_fall, NUM_SITES );
//	groupgetresults(V_plb_vbb_hys, NUM_SITES );
//	FOR_EACH_SITE( site )
//	{
//		V_plb_vbb_fall[site].value = PLB_VBB_THOLD_AWG_Data[(int)V_plb_vbb_fall[site].value];
//		V_plb_vbb_hys[site].value = (V_plb_vbb_rise[site].value - V_plb_vbb_fall[site].value)*1000;
//	}
//// Cleanup
//	mcumode(MCU_CH0, MCU_CLK, 500, MCU_CLKA, MCU_TRIGNORMAL, 0.0 );
//
//	mcuconnect( MCU_CHLOFF, "GROUP%d", VBB_SPUD_GP);
//	mcuconnect( MCU_CHLOFF, "GROUP%d", QMSA_GP);
//	qmsadcmode( QMSA_GP, QMS_ADC16 );
////	apu12set(SA_APU0_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//	sp100set(VBB_SPUD_GP, SP_FV, 0.0, SP_100V, SP_100MA );
//
//	cbitopen( SA_PIN0_to_NC_or_QMSA_K32 );			// Connect QMS to SA
//
//	msLogResultAll( DSIndex++, V_plb_vbb_rise, NUM_SITES);
//	msLogResultAll( DSIndex++, V_plb_vbb_fall, NUM_SITES);
//	msLogResultAll( DSIndex++, V_plb_vbb_hys, NUM_SITES);
//	SetSubTestNumber( SubTestNmbr[DSIndex] );
//	if fastBin()	return( msSiteStat( MS_ALL ) );
////
////    ___ _    ___     _                __   _____ ___   ___               _____   ___ 
////   | _ \ |  | _ )   | |   _____ __ __ \ \ / / _ ) _ ) | __| _ ___ __ _  / /   \ / __|
////   |  _/ |__| _ \_  | |__/ _ \ V  V /  \ V /| _ \ _ \ | _| '_/ -_) _` |/ /| |) | (__ 
////   |_| |____|___( ) |____\___/\_/\_/    \_/ |___/___/ |_||_| \___\__, /_/ |___/ \___|
////                |/                                                  |_|              
////
//	
//// Setup the comparator trip voltages for all 3 channels
//	apu12set(GHA_APU8_GP, APU12_FV, 2.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//	apu12set(GHB_APU9_GP, APU12_FV, 2.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//	apu12set(GHC_APU10_GP, APU12_FV, 2.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//	lwait(2 MSEC);
//
//	sp100set(VBB_SPUD_GP, SP_FV, 4.5, SP_100V, SP_100MA );
////	apu12set(VBIAS_APU16_GP, APU12_FV, 4.5, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
//	lwait(2 MSEC);
//
//	qtmumode( QTMU_GP , QTMU_TIMER, QTMU_ARMOUTOFF ); //Turn on QTMU
//// Setup the start and stop receiver threshold for all three channels
//	dpinrcvset( "NC1", DPIN_RCV_IO, 5, 2.5, MS_ALL );
//	dpinrcvset( "NC2", DPIN_RCV_IO, 5, 2.5, MS_ALL );
//	dpinrcvset( "GHC", DPIN_RCV_IO, 5, 2.5, MS_ALL );
//
////Set start and stop levels on SA pins to measure the ontime
//	qtmustart( QTMU_GP, "NC1" , QTMU_RCVL, QTMU_POS, 0, QTMU_NOFILTER, 0.0 );
//	qtmustop( QTMU_GP, "NC1", QTMU_RCVL, QTMU_NEG, 0, QTMU_NOFILTER, 0.0 );
//	qtmuarm	( QTMU_GP, "AUTO", 1, QTMU_EDGE, QTMU_POS );
//	
////Pull measurement from QTMU
//	qtmumt( QTMU_GP, QTMU_READTIME, 2000 , -1, -1, 1 );
//	groupgetresults( plb_startup_ton_SA, NUM_SITES );
//	msScaleDataAll( 1E-3, plb_startup_ton_SA, NUM_SITES );	// Convert to uS
//
////Set start and stop levels on SA pins to measure the offtime
//	qtmustart( QTMU_GP, "NC1" , QTMU_RCVL, QTMU_NEG, 0, QTMU_NOFILTER, 0.0 );
//	qtmustop( QTMU_GP, "NC1", QTMU_RCVL, QTMU_POS, 0, QTMU_NOFILTER, 0.0 );
//	qtmuarm	( QTMU_GP, "AUTO", 1, QTMU_EDGE, QTMU_NEG );
//	
////Pull measurement from QTMU, then calculate the duty cycle & frequency
////Initialize the DC and Freq variables 
//	qtmumt( QTMU_GP, QTMU_READTIME, 2000 , -1, -1, 1 );
//	groupgetresults( plb_startup_toff_SA, NUM_SITES );
//	msScaleDataAll( 1E-3, plb_startup_toff_SA, NUM_SITES );	// Convert to uS
//	groupgetresults( plb_startup_dc_SA, NUM_SITES );
//	groupgetresults( plb_startup_osc_freq_SA, NUM_SITES );
//
//// Now calculate the Duty Cycle & the Frequency
//	FOR_EACH_SITE( site )
//	{
//		plb_startup_dc_SA[site].value = 100*(plb_startup_toff_SA[site].value/(plb_startup_ton_SA[site].value + plb_startup_toff_SA[site].value ));	
//		plb_startup_osc_freq_SA[site].value = 1000*(1/(plb_startup_ton_SA[site].value + plb_startup_toff_SA[site].value ));	
//	}
//
////Set start and stop levels on SB pins to measure the ontime
//	qtmustart( QTMU_GP, "NC2" , QTMU_RCVL, QTMU_POS, 0, QTMU_NOFILTER, 0.0 );
//	qtmustop( QTMU_GP, "NC2", QTMU_RCVL, QTMU_NEG, 0, QTMU_NOFILTER, 0.0 );
//	qtmuarm	( QTMU_GP, "AUTO", 1, QTMU_EDGE, QTMU_POS );
//	
////Pull measurement from QTMU
//	qtmumt( QTMU_GP, QTMU_READTIME, 2000 , -1, -1, 1 );
//	groupgetresults( plb_startup_ton_SB, NUM_SITES );
//	msScaleDataAll( 1E-3, plb_startup_ton_SB, NUM_SITES );	// Convert to uS
//
////Set start and stop levels on SB pins to measure the offtime
//	qtmustart( QTMU_GP, "NC2" , QTMU_RCVL, QTMU_NEG, 0, QTMU_NOFILTER, 0.0 );
//	qtmustop( QTMU_GP, "NC2", QTMU_RCVL, QTMU_POS, 0, QTMU_NOFILTER, 0.0 );
//	qtmuarm	( QTMU_GP, "AUTO", 1, QTMU_EDGE, QTMU_NEG );
//	
////Pull measurement from QTMU, then calculate the duty cycle & frequency
////Initialize the DC and Freq variables 
//	qtmumt( QTMU_GP, QTMU_READTIME, 2000 , -1, -1, 1 );
//	groupgetresults( plb_startup_toff_SB, NUM_SITES );
//	msScaleDataAll( 1E-3, plb_startup_toff_SB, NUM_SITES );	// Convert to uS
//	groupgetresults( plb_startup_dc_SB, NUM_SITES );
//	groupgetresults( plb_startup_osc_freq_SB, NUM_SITES );
//
//	FOR_EACH_SITE( site )
//	{
//		plb_startup_dc_SB[site].value = 100*(plb_startup_toff_SB[site].value/(plb_startup_ton_SB[site].value + plb_startup_toff_SB[site].value ));	
//		plb_startup_osc_freq_SB[site].value = 1000*(1/(plb_startup_ton_SB[site].value + plb_startup_toff_SB[site].value ));		
//	}
////Set start and stop levels on SC pins to measure the ontime
//	qtmustart( QTMU_GP, "GHC" , QTMU_RCVL, QTMU_POS, 0, QTMU_NOFILTER, 0.0 );
//	qtmustop( QTMU_GP, "GHC", QTMU_RCVL, QTMU_NEG, 0, QTMU_NOFILTER, 0.0 );
//	qtmuarm	( QTMU_GP, "AUTO", 1, QTMU_EDGE, QTMU_POS );
//	
////Pull measurement from QTMU
//	qtmumt( QTMU_GP, QTMU_READTIME, 2000 , -1, -1, 1 );
//	groupgetresults( plb_startup_ton_SC, NUM_SITES );
//	msScaleDataAll( 1E-3, plb_startup_ton_SC, NUM_SITES );	// Convert to uS
//
////Set start and stop levels on SC pins to measure the offtime
//	qtmustart( QTMU_GP, "GHC" , QTMU_RCVL, QTMU_NEG, 0, QTMU_NOFILTER, 0.0 );
//	qtmustop( QTMU_GP, "GHC", QTMU_RCVL, QTMU_POS, 0, QTMU_NOFILTER, 0.0 );
//	qtmuarm	( QTMU_GP, "AUTO", 1, QTMU_EDGE, QTMU_NEG );
//	
////Pull measurement from QTMU, then calculate the duty cycle & frequency
////Initialize the DC and Freq variables 
//	qtmumt( QTMU_GP, QTMU_READTIME, 2000 , -1, -1, 1 );
//	groupgetresults( plb_startup_toff_SC, NUM_SITES );
//	msScaleDataAll( 1E-3, plb_startup_toff_SC, NUM_SITES );	// Convert to uS
//	groupgetresults( plb_startup_dc_SC, NUM_SITES );
//	groupgetresults( plb_startup_osc_freq_SC, NUM_SITES );
//
//	FOR_EACH_SITE( site )
//	{
//		plb_startup_dc_SC[site].value = 100*(plb_startup_toff_SC[site].value/(plb_startup_ton_SC[site].value + plb_startup_toff_SC[site].value ));	
//		plb_startup_osc_freq_SC[site].value = 1000*(1/(plb_startup_ton_SC[site].value + plb_startup_toff_SC[site].value ));		
//	}
//// Cleanup
//	dpinrcvset( "NC1", DPIN_OFF, DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, site );	
//	dpinrcvset( "NC2", DPIN_OFF, DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, site );	
//	dpinrcvset( "GHC", DPIN_OFF, DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, site );	
//	qtmumode( QTMU_GP , QTMU_OFF, QTMU_ARMOUTOFF );
//// Turn off comparator reference
//	apu12set(GHA_APU8_GP, APU12_OFF, 2.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//	apu12set(GHB_APU9_GP, APU12_OFF, 2.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//	apu12set(GHC_APU10_GP, APU12_OFF, 2.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//
//	FOR_EACH_SITE(site)
//	{
//		if(site == 0)
//			matoff(MTX0, MTX3);		// Site 1
//		if(site == 2)
//			matoff(MTX8, MTX11);	// Site 3
//	}
//	sp100set( SA_SPUA_GP, SP_OFF, 0.0, SP_10V, SP_20MA );
//
//	cbitopen(	BUFF_27p4kOhm_Open_or_Short_K6,
//				BUFF_17p8Ohm_Open_or_Short_K7,
//				SX_to_NC_or_BUFF_K12,
//				BUFF_to_PULLDOWN_or_PULLUP_K56);
//	cbitopen (GHX_to_NC_or_BUFF_K11) ; 
//
//
//
////Log Results
//	msLogResultAll( DSIndex++, plb_startup_osc_freq_SA, NUM_SITES);
//	msLogResultAll( DSIndex++, plb_startup_ton_SA, NUM_SITES);
//	msLogResultAll( DSIndex++, plb_startup_toff_SA, NUM_SITES);
//	msLogResultAll( DSIndex++, plb_startup_dc_SA, NUM_SITES);
//	msLogResultAll( DSIndex++, plb_startup_osc_freq_SB, NUM_SITES);
//	msLogResultAll( DSIndex++, plb_startup_ton_SB, NUM_SITES);
//	msLogResultAll( DSIndex++, plb_startup_toff_SB, NUM_SITES);
//	msLogResultAll( DSIndex++, plb_startup_dc_SB, NUM_SITES);
//	msLogResultAll( DSIndex++, plb_startup_osc_freq_SC, NUM_SITES);
//	msLogResultAll( DSIndex++, plb_startup_ton_SC, NUM_SITES);
//	msLogResultAll( DSIndex++, plb_startup_toff_SC, NUM_SITES);
//	msLogResultAll( DSIndex++, plb_startup_dc_SC, NUM_SITES);
//	if fastBin()	return( msSiteStat( MS_ALL ) );
//
//
//
////
//// Now check to make sure all GLx pins are low
////
//// Connect APUs to GLx
////
//	gprclosek(	GLA_PIN12_APU12_GPK13, 
//				GLB_PIN13_APU13_GPK14,
//				GLC_PIN14_APU14_GPK15 );	
//	lwait(2 MSEC);
//
//	apu12set(GLA_APU12_GP, APU12_FI, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
//	apu12set(GLB_APU13_GP, APU12_FI, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
//	apu12set(GLC_APU14_GP, APU12_FI, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
//	lwait(2 MSEC);
////
//// Measure Channel A
////
//	apu12mv( GLA_APU12_GP, 40, 13);
//	groupgetresults(plb_low_boost_gla_off, NUM_SITES); 
////
//// Measure Channel B
////
//	apu12mv( GLB_APU13_GP, 40, 13);
//	groupgetresults(plb_low_boost_glb_off, NUM_SITES);
////
//// Measure Channel C
////
//	apu12mv( GLC_APU14_GP, 40, 13);
//	groupgetresults(plb_low_boost_glc_off, NUM_SITES);
//// Cleanup
//	apu12set(GLA_APU12_GP, APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
//	apu12set(GLB_APU13_GP, APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
//	apu12set(GLC_APU14_GP, APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
//
//	gpropenk(	GLA_PIN12_APU12_GPK13, 
//				GLB_PIN13_APU13_GPK14,
//				GLC_PIN14_APU14_GPK15 );
//
////Log results
//	msLogResultAll( DSIndex++, plb_low_boost_gla_off, NUM_SITES);
//	msLogResultAll( DSIndex++, plb_low_boost_glb_off, NUM_SITES);
//	msLogResultAll( DSIndex++, plb_low_boost_glc_off, NUM_SITES);
//	if fastBin()	return( msSiteStat( MS_ALL ) );
//
//
////    ___ _    ___    __   _____              _     ___               _____   ___ 
////   | _ \ |  | _ )   \ \ / / _ ) ___  ___ __| |_  | __| _ ___ __ _  / /   \ / __|
////   |  _/ |__| _ \_   \ V /| _ \/ _ \/ _ (_-<  _| | _| '_/ -_) _` |/ /| |) | (__ 
////   |_| |____|___( )   \_/ |___/\___/\___/__/\__| |_||_| \___\__, /_/ |___/ \___|
////                |/                                             |_|              
//// Now set VBB=6.5V and check GLx switching frequency and duty cycle
////
//// Connect GLA, GLB, and GLC to the comparator for timing measurement, measure frequency and duty cycle
////
//	cbitclose(	GLX_to_NC_or_BUFF_K13);
//	lwait(2 MSEC);
//
//// Setup the comparator trip voltages for all 3 channels
//	apu12set(GLA_APU12_GP, APU12_FV, 2.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//	apu12set(GLB_APU13_GP, APU12_FV, 2.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//	apu12set(GLC_APU14_GP, APU12_FV, 2.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//	lwait(2 MSEC);
//
////
//// Power down the device to get into test mode
////
//	apu12set(VIN_APU21_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//	sp100set(VBIAS_SPUA_GP, SP_OFF, 0.0, SP_100V, SP_100MA );
//	sp100set(VBB_SPUD_GP, SP_OFF, 0.0, SP_100V, SP_100MA );
//	lwait(2 MSEC);
////
//// Now Power Up
////
//	dpinforce( "PWM", "0", DIG_HI_3, DIG_LO );
//	dpinviset( "PWM", DPIN_LOAD, DIG_HI_3, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on PWM (SCK) 
//	if(TM_FGRD_pullup == true) //Change Boolean in Continuity
//	{	
//		dpinforce( "GPBUF", "0", DIG_HI_3, DIG_LO );
//		dpinviset( "GPBUF", DPIN_LOAD, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on GPBUF (SDS)
//	} 
////
//// First measure at VBB=5V
////
//	sp100set(VBB_SPUD_GP, SP_FV, 5.0, SP_100V, SP_100MA );
//	apu12set(VBIAS_APU16_GP, APU12_FV, 5.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
//	apu12set(VIN_APU21_GP, APU12_FV, 5.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//
//	dpinforce( "PWM", "1", DIG_HI_3, DIG_LO );
//	dpinforce( "GPBUF", "1", DIG_HI_3, DIG_LO );
//	lwait(500);
//
//	Test_Mode_Unlock();
//	tmMap.gpio_out_en.b.io_out_en = 0;				//disable open drain driver on FGRD and nFLT
//	serial.write(tmMap.gpio_out_en);
//	serial.run();
//
//	serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
//	serial.run();
//	serial.dequeue(temp_read_result);
//
//	serial.read(tmMap.trim_cfg1);
//	serial.run();
//	serial.dequeue(temp_read_result);
//
//	tmMap.trim_cfg1.b.rmod_control = 1;  //Enable oscillator internal resistor
//	tmMap.trim_cfg1.b.rmod = 1;  
//	serial.write(tmMap.trim_cfg1); 
//	serial.run();
//
//	serial.read(tmMap.trim_cfg1);
//	serial.run();
//	serial.dequeue(temp_read_result);
//
//	//tmMap.clock_cfg.b.rmod_control = 1;  //Enable oscillator internal resistor - AC, clock_cfg does not exist in BA
//	//tmMap.clock_cfg.b.rmod = 1;  
//	//serial.write(tmMap.clock_cfg); 
//	//serial.run();
//
//	tmMap.analog_test0.b.plb_en = 1;			//Set PLB Enable
//	serial.write(tmMap.analog_test0);
//	serial.run();
//
//	//tmMap.dft_ctrl0.b.cpu_en = 0;				//disable CPU
//	//serial.write(tmMap.dft_ctrl0);
//	//serial.run(); 
//
//	//tmMap.per_enable.b.pdsp_en = 0;				//disable PDSP
//	//tmMap.per_enable.b.i2c_en = 1;				//Keep I2C enabled
//	//serial.write(tmMap.per_enable);
//	//serial.run();
//
//	//tmMap.gpio_out_en.b.io_out_en = 0;			//IO works as input
//	//serial.write(tmMap.gpio_out_en);
//	//serial.run();
//
//	tmMap.dft_ctrl0.b.amux_en = 0;				// Disable analog mux 0 -nFLT
//	tmMap.dft_ctrl0.b.nflt_dft_en = 1;			// Enable DMUX on nflt
//	serial.write(tmMap.dft_ctrl0);
//	serial.run();
//
//	tmMap.dft_dmux.b.dmux0_sel = 41;			// Bring out plb_pwm_lsd_ai to nFLT, was 39 on AC
//	serial.write(tmMap.dft_dmux);
//	serial.run();
//
//	serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
//	serial.run();
//	serial.dequeue(temp_read_result);
//
//	sp100set(VBB_SPUD_GP, SP_FV, 7, SP_100V, SP_100MA );		// AJ - Was 8V on DR but did not switch, lowered to 6.5V for room, then up to 7V to accomodate hot
//	
////	apu12set(VBIAS_APU16_GP, APU12_FV, 5.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
//	lwait(1 MSEC);
//
//	qtmumode( QTMU_GP , QTMU_TIMER, QTMU_ARMOUTOFF ); //Turn on QTMU
//// Setup the start and stop receiver threshold for all three channels
//	dpinrcvset( "GLA", DPIN_RCV_IO, 5, 3.0, MS_ALL );
//	dpinrcvset( "GLB", DPIN_RCV_IO, 5, 3.0, MS_ALL );
//	dpinrcvset( "GLC", DPIN_RCV_IO, 5, 3.0, MS_ALL );
//
////Set start and stop levels on GLA pins to measure the ontime
//	qtmustart( QTMU_GP, "GLA" , QTMU_RCVL, QTMU_POS, 0, 200, 0.0 );
//	qtmustop( QTMU_GP, "GLA", QTMU_RCVL, QTMU_NEG, 0, 200, 0.0 );
//	qtmuarm	( QTMU_GP, "AUTO", 1, QTMU_EDGE, QTMU_POS );
//
////Pull measurement from QTMU
//	qtmumt( QTMU_GP, QTMU_READTIME, 2000 , -1, -1, 1 );
//	groupgetresults( plb_boost_ton_GLA, NUM_SITES );
//	msScaleDataAll( 1E-3, plb_boost_ton_GLA, NUM_SITES );	// Convert to uS
//
////Set start and stop levels on GLA pins to measure the offtime
//	qtmustart( QTMU_GP, "GLA" , QTMU_RCVL, QTMU_NEG, 0, 200, 0.0 );
//	qtmustop( QTMU_GP, "GLA", QTMU_RCVL, QTMU_POS, 0, 200, 0.0 );
//	qtmuarm	( QTMU_GP, "AUTO", 1, QTMU_EDGE, QTMU_NEG );
//
////Pull offtime measurement from QTMU, then calculate the duty cycle & frequency
////Initialize the DC and Freq variables 
//	qtmumt( QTMU_GP, QTMU_READTIME, 2000 , -1, -1, 1 );
//	groupgetresults( plb_boost_toff_GLA, NUM_SITES );
//	msScaleDataAll( 1E-3, plb_boost_toff_GLA, NUM_SITES );	// Convert to uS
//	groupgetresults( plb_boost_dc_GLA, NUM_SITES );
//	groupgetresults( plb_boost_osc_freq_GLA, NUM_SITES );
//
//// Now calculate the Duty Cycle & the Frequency
//	FOR_EACH_SITE( site )
//	{
//		plb_boost_dc_GLA[site].value = 100*(plb_boost_ton_GLA[site].value/(plb_boost_ton_GLA[site].value + plb_boost_toff_GLA[site].value ));	
//		plb_boost_osc_freq_GLA[site].value = 1000*(1/(plb_boost_ton_GLA[site].value + plb_boost_toff_GLA[site].value ));	
//	}
//
////Set start and stop levels on GLB pins to measure the ontime
//	qtmustart( QTMU_GP, "GLB" , QTMU_RCVL, QTMU_POS, 0, 200, 0.0 );
//	qtmustop( QTMU_GP, "GLB", QTMU_RCVL, QTMU_NEG, 0, 200, 0.0 );
//	qtmuarm	( QTMU_GP, "AUTO", 1, QTMU_EDGE, QTMU_POS );
//
////Pull measurement from QTMU
//	qtmumt( QTMU_GP, QTMU_READTIME, 2000 , -1, -1, 1 );
//	groupgetresults( plb_boost_ton_GLB, NUM_SITES );
//	msScaleDataAll( 1E-3, plb_boost_ton_GLB, NUM_SITES );	// Convert to uS
//
////Set start and stop levels on GLB pins to measure the offtime
//	qtmustart( QTMU_GP, "GLB" , QTMU_RCVL, QTMU_NEG, 0, 200, 0.0 );
//	qtmustop( QTMU_GP, "GLB", QTMU_RCVL, QTMU_POS, 0, 200, 0.0 );
//	qtmuarm	( QTMU_GP, "AUTO", 1, QTMU_EDGE, QTMU_NEG );
//
////Pull offtime measurement from QTMU, then calculate the duty cycle & frequency
////Initialize the DC and Freq variables 
//	qtmumt( QTMU_GP, QTMU_READTIME, 2000 , -1, -1, 1 );
//	groupgetresults( plb_boost_toff_GLB, NUM_SITES );
//	msScaleDataAll( 1E-3, plb_boost_toff_GLB, NUM_SITES );	// Convert to uS
//	groupgetresults( plb_boost_dc_GLB, NUM_SITES );
//	groupgetresults( plb_boost_osc_freq_GLB, NUM_SITES );
//
//// Now calculate the Duty Cycle & the Frequency
//	FOR_EACH_SITE( site )
//	{
//		plb_boost_dc_GLB[site].value = 100*(plb_boost_ton_GLB[site].value/(plb_boost_ton_GLB[site].value + plb_boost_toff_GLB[site].value ));	
//		plb_boost_osc_freq_GLB[site].value = 1000*(1/(plb_boost_ton_GLB[site].value + plb_boost_toff_GLB[site].value ));	
//	}
//
////Set start and stop levels on GLC pins to measure the ontime
//	qtmustart( QTMU_GP, "GLC" , QTMU_RCVL, QTMU_POS, 0, 200, 0.0 );
//	qtmustop( QTMU_GP, "GLC", QTMU_RCVL, QTMU_NEG, 0, 200, 0.0 );
//	qtmuarm	( QTMU_GP, "AUTO", 1, QTMU_EDGE, QTMU_POS );
//
////Pull measurement from QTMU
//	qtmumt( QTMU_GP, QTMU_READTIME, 2000 , -1, -1, 1 );
//	groupgetresults( plb_boost_ton_GLC, NUM_SITES );
//	msScaleDataAll( 1E-3, plb_boost_ton_GLC, NUM_SITES );	// Convert to uS
//
////Set start and stop levels on GLC pins to measure the offtime
//	qtmustart( QTMU_GP, "GLC" , QTMU_RCVL, QTMU_NEG, 0, 200, 0.0 );
//	qtmustop( QTMU_GP, "GLC", QTMU_RCVL, QTMU_POS, 0, 200, 0.0 );
//	qtmuarm	( QTMU_GP, "AUTO", 1, QTMU_EDGE, QTMU_NEG );
//
////Pull offtime measurement from QTMU, then calculate the duty cycle & frequency
////Initialize the DC and Freq variables 
//	qtmumt( QTMU_GP, QTMU_READTIME, 2000 , -1, -1, 1 );
//	groupgetresults( plb_boost_toff_GLC, NUM_SITES );
//	msScaleDataAll( 1E-3, plb_boost_toff_GLC, NUM_SITES );	// Convert to uS
//	groupgetresults( plb_boost_dc_GLC, NUM_SITES );
//	groupgetresults( plb_boost_osc_freq_GLC, NUM_SITES );
//
//// Now calculate the Duty Cycle & the Frequency
//	FOR_EACH_SITE( site )
//	{
//		plb_boost_dc_GLC[site].value = 100*(plb_boost_ton_GLC[site].value/(plb_boost_ton_GLC[site].value + plb_boost_toff_GLC[site].value ));	
//		plb_boost_osc_freq_GLC[site].value = 1000*(1/(plb_boost_ton_GLC[site].value + plb_boost_toff_GLC[site].value ));	
//	}
//// Cleanup
//	dpinrcvset( "GLA", DPIN_OFF, DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, site );	
//	dpinrcvset( "GLB", DPIN_OFF, DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, site );	
//	dpinrcvset( "GLC", DPIN_OFF, DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, site );	
//	qtmumode( QTMU_GP , QTMU_OFF, QTMU_ARMOUTOFF );
//
//	apu12set(GLA_APU12_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//	apu12set(GLB_APU13_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//	apu12set(GLC_APU14_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//
//	dpinforce( "PWM", "-", DIG_HI_1p8, DIG_LO );
//	dpinviset( "PWM", DPIN_OFF, DIG_HI_1p8, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on PWM (SCK) 
//
//	apu12set(VIN_APU21_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//
//	cbitopen(GLX_to_NC_or_BUFF_K13,
//			  BUFF_to_PULLDOWN_or_PULLUP_K56);
//
////Log results
//	msLogResultAll( DSIndex++, plb_boost_osc_freq_GLA, NUM_SITES);
//	msLogResultAll( DSIndex++, plb_boost_ton_GLA, NUM_SITES);
//	msLogResultAll( DSIndex++, plb_boost_toff_GLA, NUM_SITES);
//	msLogResultAll( DSIndex++, plb_boost_dc_GLA, NUM_SITES);
//	msLogResultAll( DSIndex++, plb_boost_osc_freq_GLB, NUM_SITES);
//	msLogResultAll( DSIndex++, plb_boost_ton_GLB, NUM_SITES);
//	msLogResultAll( DSIndex++, plb_boost_toff_GLB, NUM_SITES);
//	msLogResultAll( DSIndex++, plb_boost_dc_GLB, NUM_SITES);
//	msLogResultAll( DSIndex++, plb_boost_osc_freq_GLC, NUM_SITES);
//	msLogResultAll( DSIndex++, plb_boost_ton_GLC, NUM_SITES);
//	msLogResultAll( DSIndex++, plb_boost_toff_GLC, NUM_SITES);
//	msLogResultAll( DSIndex++, plb_boost_dc_GLC, NUM_SITES);
//	if fastBin()	return( msSiteStat( MS_ALL ) );
//
////    ___ _    ___     ___ ___                _        ___ ___ ___    __   _____ ___   _   ___ 
////   | _ \ |  | _ )   |_ _/ __|_  _ _ __ _ __| |_  _  |_ _| _ ) _ )   \ \ / / _ )_ _| /_\ / __|
////   |  _/ |__| _ \_   | |\__ \ || | '_ \ '_ \ | || |  | || _ \ _ \_   \ V /| _ \| | / _ \\__ \
////   |_| |____|___( ) |___|___/\_,_| .__/ .__/_|\_, | |___|___/___( )   \_/ |___/___/_/ \_\___/
////                |/               |_|  |_|     |__/              |/                           
////
//// Measure VBIAS output at VBB=6V
////
//	apu12set(VBIAS_APU16_GP, APU12_FI, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
//	sp100set(VBB_SPUD_GP, SP_FV, 6.0, SP_100V, SP_100MA );
//	lwait(1 MSEC);
//
//	apu12mv(VBIAS_APU16_GP, 40, 13.0 );
//	groupgetresults( plb_vbias_vbb6v, NUM_SITES );
////
//// Measure VBIAS output and I(VBB) at VBB=12V
////
//	sp100set(VBB_SPUD_GP, SP_FV, 12.0, SP_100V, SP_100MA );
//	lwait(3 MSEC);
//
//	apu12mv(VBIAS_APU16_GP, 40, 13.0 );
//	groupgetresults( plb_vbias_vbb12v, NUM_SITES );
//
//	sp100mi(VBB_SPUD_GP, SP_MV_1X, SP_MI_1X, 40, 13.0 );
//	groupgetresults( plb_boost_ibb_12v, NUM_SITES );
////
//// Measure VBIAS output and I(VBB) at VBB=90V
////
//	sp100set(VBB_SPUD_GP, SP_FV, 90.0, SP_100V, SP_100MA );
//	lwait(3 MSEC);
//
//	apu12mv(VBIAS_APU16_GP, 40, 13.0 );
//	groupgetresults( plb_vbias_vbb90v, NUM_SITES );
//
//	sp100mi(VBB_SPUD_GP, SP_MV_1X, SP_MI_1X, 40, 13.0 );
//	groupgetresults( plb_boost_ibb_90v, NUM_SITES );
////
//// Measure I(VBIAS) with VBIAS=VBB=12V
////
//	sp100set(VBB_SPUD_GP, SP_FV, 12.0, SP_100V, SP_100MA );
//	apu12set(VBIAS_APU16_GP, APU12_FV, 12.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
//	lwait(3 MSEC); 
//
//	apu12mi(VBIAS_APU16_GP, APU12_MI_1X, 40 , 13.0 );
//	groupgetresults( plb_vbias12v_ilsd, NUM_SITES );
//	msScaleDataAll( 1000, plb_vbias12v_ilsd, NUM_SITES ); //convert from mA to uA
//// Cleanup
//	sp100set(VBB_SPUD_GP, SP_OFF, 0.0, SP_100V, SP_100MA );
//	apu12set(VBIAS_APU16_GP, APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
//	apu12set(VIN_APU21_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//
////Log results
//	msLogResultAll( DSIndex++, plb_vbias_vbb6v, NUM_SITES);
//	msLogResultAll( DSIndex++, plb_boost_ibb_12v, NUM_SITES);
//	msLogResultAll( DSIndex++, plb_vbias_vbb12v, NUM_SITES);
//	msLogResultAll( DSIndex++, plb_boost_ibb_90v, NUM_SITES);
//	msLogResultAll( DSIndex++, plb_vbias_vbb90v, NUM_SITES);
//	msLogResultAll( DSIndex++, plb_vbias12v_ilsd, NUM_SITES);
//	if fastBin()	return( msSiteStat( MS_ALL ) );
//
////
////    ___ _    ___    __   _____  ___  ___   ___ ___ ___ 
////   | _ \ |  | _ )   \ \ / / _ \/ _ \/ __| | _ \ __/ __|
////   |  _/ |__| _ \_   \ V /|  _/ (_) \__ \ |   / _| (_ |
////   |_| |____|___( )   \_/ |_|  \___/|___/ |_|_\___\___|
////                |/                                     
////
//	dpinforce( "PWM", "0", DIG_HI_3, DIG_LO );
//	dpinviset( "PWM", DPIN_LOAD, DIG_HI_3, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on PWM (SCK) 
//	if(TM_FGRD_pullup == true) //Change Boolean in Continuity
//	{	
//		dpinforce( "GPBUF", "0", DIG_HI_3, DIG_LO );
//		dpinviset( "GPBUF", DPIN_LOAD, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on GPBUF (SDS)
//	}
////
//// First measure at VBB=5V
////
//	sp100set(VBB_SPUD_GP, SP_FV, 5.0, SP_100V, SP_100MA );
//	apu12set(VBIAS_APU16_GP, APU12_FV, 5.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
//	apu12set(VIN_APU21_GP, APU12_FV, 5.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//	apu12set(SENN_APU20_GP, APU12_FI, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//
//	dpinforce( "PWM", "1", DIG_HI_3, DIG_LO );
//	dpinforce( "GPBUF", "1", DIG_HI_3, DIG_LO );
//	lwait(500);
//
//	Test_Mode_Unlock();
//	tmMap.gpio_out_en.b.io_out_en = 0;				//disable open drain driver on FGRD and nFLT
//	serial.write(tmMap.gpio_out_en);
//	serial.run();
//		
//	serial.read(tmMap.hw_password_ctrl);
//	serial.run();
//	serial.dequeue(temp_read_result);
//
//	//tmMap.clock_cfg.b.rmod_control = 1;  //Enable oscillator internal resistor - does not exist on BA
//	//tmMap.clock_cfg.b.rmod = 1;  
//	//serial.write(tmMap.clock_cfg); 
//	//serial.run();
//
//	tmMap.trim_cfg1.b.rmod_control = 1;  //Enable oscillator internal resistor
//	tmMap.trim_cfg1.b.rmod = 1;  
//	serial.write(tmMap.trim_cfg1); 
//	serial.run();
//
//	tmMap.analog_test0.b.plb_en = 1;			//Set PLB Enable
//	serial.write(tmMap.analog_test0);
//	serial.run();
//
//	serial.read(tmMap.hw_password_ctrl);
//	serial.run();
//	serial.dequeue(temp_read_result);
//
//	tmMap.pin_ctrl.b.nbrake_pup = 0;			//disable SENN pullup
//	serial.write(tmMap.pin_ctrl);
//	serial.run();
//
//	tmMap.system_ctrl.b.cpu_en = 0;				// disable CPU
//	serial.write(tmMap.system_ctrl);
//	serial.run();
//
////	tmMap.dft_ctrl0.b.cpu_en = 0;				//disable CPU
////	serial.write(tmMap.dft_ctrl0);
////	serial.run(); 
//
//	tmMap.per_enable.b.pdsp_en = 0;				//disable PDSP
//	tmMap.per_enable.b.i2c_en = 1;				//Keep I2C enabled
//	serial.write(tmMap.per_enable);
//	serial.run();
//
//	tmMap.gpio_out_en.b.io_out_en = 0;			//IO works as input
//	serial.write(tmMap.gpio_out_en);
//	serial.run();
//
//	tmMap.analog_test2.b.plb_asel_vreg = 1;		//Mux out analog signal plb_asel_reg
//	serial.write(tmMap.analog_test2);
//	serial.run();
//
//	tmMap.system_ctrl.b.cpu_en = 0;				// disable CPU
//	serial.write(tmMap.system_ctrl);
//	serial.run();
//
////	tmMap.dft_ctrl0.b.cpu_en = 0;				//disable CPU
////	tmMap.dft_ctrl0.b.amux1_en = 1;				//Bring AMUX1 out to SENN pin
//	tmMap.dft_ctrl0.b.amux_en = 2;				//Bring AMUX1 out to SENN pin
//	serial.write(tmMap.dft_ctrl0);
//	serial.run();
//
//	serial.read(tmMap.hw_password_ctrl);
//	serial.run();
//	serial.dequeue(temp_read_result);
//
//	lwait(5 MSEC);
//
//	apu12mv(SENN_APU20_GP, 40, 13.0 );
//	groupgetresults(plb_vpos_vbb5v, NUM_SITES);
////
//// Measure at VBB=90V
////
//	sp100set(VBB_SPUD_GP, SP_FV, 20, SP_100V, SP_100MA );
//	lwait(1 MSEC);
//	apu12set(VBIAS_APU16_GP, APU12_FV, 12.5, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
//	lwait(1 MSEC);
//	sp100set(VBB_SPUD_GP, SP_FV, 48, SP_100V, SP_100MA );
//	lwait(1 MSEC);
//	sp100set(VBB_SPUD_GP, SP_FV, 90, SP_100V, SP_100MA );
//	lwait(5 MSEC);
//
//	apu12mv(SENN_APU20_GP, 40, 13.0 );
//	groupgetresults(plb_vpos_vbb90v, NUM_SITES);
//// Cleanup
//	tmMap.dft_ctrl0.b.amux_en = 0;				// Disconnect AMUX1 from SENN pin
//	serial.write(tmMap.dft_ctrl0);
//	serial.run();
//
//	serial.read(tmMap.hw_password_ctrl);
//	serial.run();
//	serial.dequeue(temp_read_result);
//
//	apu12set(SENN_APU20_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//// Bring VBB back to 5V
//	sp100set(VBB_SPUD_GP, SP_FV, 48, SP_100V, SP_100MA );
//	lwait(1 MSEC);
//	sp100set(VBB_SPUD_GP, SP_FV, 20, SP_100V, SP_100MA );
//	lwait(1 MSEC);
//	apu12set(VBIAS_APU16_GP, APU12_FV, 5.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
//	lwait(1 MSEC);
//	sp100set(VBB_SPUD_GP, SP_FV, 12, SP_100V, SP_100MA );
//	lwait(1 MSEC);
//	sp100set(VBB_SPUD_GP, SP_FV, 0, SP_100V, SP_100MA );
//	lwait(5 MSEC);
//
////Log results
//	msLogResultAll( DSIndex++, plb_vpos_vbb5v, NUM_SITES);
//	msLogResultAll( DSIndex++, plb_vpos_vbb90v, NUM_SITES);
//	if fastBin()	return( msSiteStat( MS_ALL ) );
//
//
////
////    ___ _    ___     _                __   _____ ___  __   _____  ___   ___  ___ _____   ___ _    ___ __  __ ___ _____ 
////   | _ \ |  | _ )   | |   _____ __ __ \ \ / / _ ) _ ) \ \ / / _ )/ _ \ / _ \/ __|_   _| |_ _| |  |_ _|  \/  |_ _|_   _|
////   |  _/ |__| _ \_  | |__/ _ \ V  V /  \ V /| _ \ _ \  \ V /| _ \ (_) | (_) \__ \ | |    | || |__ | || |\/| || |  | |  
////   |_| |____|___( ) |____\___/\_/\_/    \_/ |___/___/   \_/ |___/\___/ \___/|___/ |_|   |___|____|___|_|  |_|___| |_|  
////                |/                                                                                                     
////
//	sp100set(VBB_SPUD_GP, SP_FV, 8, SP_100V, SP_100MA );
//	lwait(1 MSEC);
//	dpinforce( "PWM", "1", DIG_HI_3, DIG_LO );
//	dpinforce( "GPBUF", "1", DIG_HI_3, DIG_LO );
//	lwait(500);
//
//	Test_Mode_Unlock();
//	tmMap.gpio_out_en.b.io_out_en = 0;				//disable open drain driver on FGRD and nFLT
//	serial.write(tmMap.gpio_out_en);
//	serial.run();
//
//	serial.read(tmMap.hw_password_ctrl);
//	serial.run();
//	serial.dequeue(temp_read_result);
//
//	//tmMap.clock_cfg.b.rmod_control = 1;			//Enable oscillator internal resistor - does not exist on BA
//	//tmMap.clock_cfg.b.rmod = 1;  
//	//serial.write(tmMap.clock_cfg); 
//	//serial.run();
//
//	tmMap.trim_cfg1.b.rmod_control = 1;  //Enable oscillator internal resistor
//	tmMap.trim_cfg1.b.rmod = 1;  
//	serial.write(tmMap.trim_cfg1); 
//	serial.run();
//
//	tmMap.analog_test0.b.plb_en = 1;			//Set PLB Enable
//	serial.write(tmMap.analog_test0);
//	serial.run();
//
//	tmMap.analog_test2.b.plb_asel_vreg = 0;			// Disconnect analog signal plb_asel_reg
//	tmMap.analog_test2.b.plb_drv_cnt = 5;			// Driver control, SA open drain on, Master enable on
//	serial.write(tmMap.analog_test2);
//	serial.run();
//
//	serial.read(tmMap.hw_password_ctrl);
//	serial.run();
//	serial.dequeue(temp_read_result);
////
//// Connect APUs to SA, SB, and SC, set SA=3.5V, Sb=SC=0V, Measure current on SA
////
//	apu12set(VBIAS_APU16_GP, APU12_FV, 4.5, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
//	sp100set(VBB_SPUD_GP, SP_FV, 4.5, SP_100V, SP_100MA );
//	lwait(1 MSEC);
//
//	serial.read(tmMap.hw_password_ctrl);
//	serial.run();
//	serial.dequeue(temp_read_result);
//
//	gprclosek(SA_PIN0_APU0_GPK1, 
//			  SB_PIN1_APU1_GPK2, 
//			  SC_PIN2_APU2_GPK3);	
//	lwait(3 MSEC);
//
//// Measure SA
//	apu12set(SA_APU0_GP, APU12_FV, 3.5, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
//	apu12set(SB_APU1_GP, APU12_FV, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
//	apu12set(SC_APU2_GP, APU12_FV, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
//	lwait(5 MSEC);
//
//	apu12mi( SA_APU0_GP, APU12_MI_1X, 40, 13.0 );
//	groupgetresults(plb_startup_sw_current_sa, NUM_SITES);
//
//// Measure SB
//	apu12set(SA_APU0_GP, APU12_FV, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
//	apu12set(SB_APU1_GP, APU12_FV, 3.5, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
//	apu12set(SC_APU2_GP, APU12_FV, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
//	lwait(5 MSEC);
//
//	apu12mi( SB_APU1_GP, APU12_MI_1X, 40, 13.0 );
//	groupgetresults(plb_startup_sw_current_sb, NUM_SITES);
//
//// Measure SC
//	apu12set(SA_APU0_GP, APU12_FV, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
//	apu12set(SB_APU1_GP, APU12_FV, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
//	apu12set(SC_APU2_GP, APU12_FV, 3.5, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
//	lwait(5 MSEC);
//
//	apu12mi( SC_APU2_GP, APU12_MI_1X, 40, 13.0 );
//	groupgetresults(plb_startup_sw_current_sc, NUM_SITES);
//// Cleanup
//	apu12set(SA_APU0_GP, APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
//	apu12set(SB_APU1_GP, APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
//	apu12set(SC_APU2_GP, APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
//
//	gpropenk(SA_PIN0_APU0_GPK1, 
//			  SB_PIN1_APU1_GPK2, 
//			  SC_PIN2_APU2_GPK3);
//
////Log results		
//	msLogResultAll( DSIndex++, plb_startup_sw_current_sa, NUM_SITES);
//	msLogResultAll( DSIndex++, plb_startup_sw_current_sb, NUM_SITES);
//	msLogResultAll( DSIndex++, plb_startup_sw_current_sc, NUM_SITES);
//	if fastBin()	return( msSiteStat( MS_ALL ) );
//
////
////    ___ _    ___    __   _____ ___   _                _    ___                               _              
////   | _ \ |  | _ )   \ \ / / _ ) _ ) | |   _____ _____| |  / __|___ _ __  _ __  __ _ _ _ __ _| |_ ___ _ _ ___
////   |  _/ |__| _ \_   \ V /| _ \ _ \ | |__/ -_) V / -_) | | (__/ _ \ '  \| '_ \/ _` | '_/ _` |  _/ _ \ '_(_-<
////   |_| |____|___( )   \_/ |___/___/ |____\___|\_/\___|_|  \___\___/_|_|_| .__/\__,_|_| \__,_|\__\___/_| /__/
////                |/                                                      |_|                                 
////
//
//	sp100set(VBB_SPUD_GP, SP_FVAWG, 5.0, SP_100V, SP_100MA );
//	apu12set(VBIAS_APU16_GP, APU12_FV, 5.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
//	lwait(1 MSEC);
//
//	cbitclose( nFLT_PIN22_to_NC_or_QMSB_K54 );
//	lwait(2 MSEC);
//
//	qmsset( QMSB_GP, QMS_10V, QMS_10KHZ );
//	dspfreedata_all();	
//
//	tmMap.dft_ctrl0.b.nflt_dft_en = 1;		// Connect DMUX0 to nFLT
//	serial.write(tmMap.dft_ctrl0);
//	serial.run();
//
//	tmMap.dft_dmux.b.dmux0_sel = 45;		// Connect plb_startup_ok signal to DMUX0, AC was 43
//	serial.write(tmMap.dft_dmux);
//	serial.run();
//
//	sp100awgselect( VBB_SPUD_GP, "PLB_VBB_STARTUP_OK_AWG", 1, 1, (sizeof(PLB_VBB_STARTUP_OK_AWG_Data)/sizeof(double)), 0 );
//	sp100adcmode( VBB_SPUD_GP, SP_MV_1X, SP_MI_OFF, 1 );
//	qmsadcmode( QMSB_GP, QMS_ADC16 );
//
//	mcuconnect( MCLK_CH0, "GROUP%d", VBB_SPUD_GP);
//	mcuconnect( MCLK_CH0, "GROUP%d", QMSB_GP);
//	mcumode(MCU_CH0, MCU_CLK, 5000, MCU_CLKA, MCU_TRIGNORMAL, 0.0 );
//	lwait(5 MSEC);
//
//	mcurun( PLB_VBB_SEQ, MCU_NODIGITAL );			
//	
//	namearray( "plb_vbb_strt_ok" , NAMEARRAY_QMS_DSP, QMSB_GP, 1 );
//	lwait(500);
//
//	dspwhereat( "plb_vbb_strt_ok", 1, 100, 0.9 );
//	groupgetresults( plb_startup_rising, NUM_SITES );
//// Initialize the rest of the variables
//	groupgetresults( plb_startup_falling, NUM_SITES );
//	groupgetresults( plb_startup_hys, NUM_SITES );
//
//	FOR_EACH_SITE( site )
//	{
//		plb_startup_rising[site].value = PLB_VBB_STARTUP_OK_AWG_Data[(int)plb_startup_rising[site].value];
//	}
//
//	dspwhereat( "plb_vbb_strt_ok", 100, 200, 0.9 );
//	groupgetresults( plb_startup_falling, NUM_SITES );
//
//	FOR_EACH_SITE( site )
//	{
//		plb_startup_falling[site].value = PLB_VBB_STARTUP_OK_AWG_Data[(int)plb_startup_falling[site].value];
//		plb_startup_hys[site].value = plb_startup_rising[site].value - plb_startup_falling[site].value;
//	}
//// Cleanup
//	sp100set(VBB_SPUD_GP, SP_FVAWG, 5.0, SP_100V, SP_500MA );
//	lwait(1 MSEC);
//
////Log results
//	msLogResultAll( DSIndex++, plb_startup_rising, NUM_SITES);
//	msLogResultAll( DSIndex++, plb_startup_falling, NUM_SITES);
//	msLogResultAll( DSIndex++, plb_startup_hys, NUM_SITES);
//	if fastBin()	return( msSiteStat( MS_ALL ) );
//
//	tmMap.dft_dmux.b.dmux0_sel = 44;		// Connect plb_vboost_ok signal to DMUX0, AC was 42
//	serial.write(tmMap.dft_dmux);
//	serial.run();
//
//	sp100awgselect( VBB_SPUD_GP, "PLB_VBB_BOOST_OK_AWG", 1, 1, (sizeof(PLB_VBB_BOOST_OK_AWG_Data)/sizeof(double)), 0 );
//	sp100adcmode( VBB_SPUD_GP, SP_MV_1X, SP_MI_OFF, 1 );
//	qmsadcmode( QMSB_GP, QMS_ADC16 );
//
//	mcuconnect( MCLK_CH0, "GROUP%d", VBB_SPUD_GP);
//	mcuconnect( MCLK_CH0, "GROUP%d", QMSB_GP);
//	mcumode(MCU_CH0, MCU_CLK, 5000, MCU_CLKA, MCU_TRIGNORMAL, 0.0 );
//	lwait(5 MSEC);
//
//	mcurun( PLB_VBB_SEQ, MCU_NODIGITAL );			
//	
//	namearray( "plb_vbb_bst_ok" , NAMEARRAY_QMS_DSP, QMSB_GP, 1 );
//	lwait(500);
//
//	dspwhereat( "plb_vbb_bst_ok", 1, 100, 0.9 );
//	groupgetresults( plb_vboost_rising, NUM_SITES );
//// Initialize the rest of the variables
//	groupgetresults( plb_vboost_falling, NUM_SITES );
//	groupgetresults( plb_vboost_hys, NUM_SITES );
//
//	FOR_EACH_SITE( site )
//	{
//		plb_vboost_rising[site].value = PLB_VBB_BOOST_OK_AWG_Data[(int)plb_vboost_rising[site].value];
//	}
//
//	dspwhereat( "plb_vbb_bst_ok", 100, 200, 0.9 );
//	groupgetresults( plb_vboost_falling, NUM_SITES );
//
//	FOR_EACH_SITE( site )
//	{
//		plb_vboost_falling[site].value = PLB_VBB_BOOST_OK_AWG_Data[(int)plb_vboost_falling[site].value];
//		plb_vboost_hys[site].value = plb_vboost_rising[site].value - plb_vboost_falling[site].value;
//	}
//// Cleanup
//	mcuconnect( MCLK_CHLOFF, "GROUP%d", VBB_SPUD_GP);
//	mcuconnect( MCLK_CHLOFF, "GROUP%d", QMSB_GP);
//	mcumode(MCU_CH0, MCU_CLK, 500, MCU_CLKA, MCU_TRIGNORMAL, 0.0 );
//	sp100adcmode( VBB_SPUD_GP, SP_MV_OFF, SP_MI_OFF, 1 );
//	qmsadcmode( QMSB_GP, QMS_ADC_OFF );
//
//	dpinforce( "PWM", "-", DIG_HI_1p8, DIG_LO );
//	dpinviset( "PWM", DPIN_OFF, DIG_HI_1p8, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on PWM (SCK)
//	apu12set(VIN_APU21_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//	apu12set(VBIAS_APU16_GP, APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
//	sp100set(VBB_SPUD_GP, SP_OFF, 0.0, SP_100V, SP_100MA );
//
//	gpropenk(VBIAS_PIN16_APU16_GPK17);
//	cbitopen( nFLT_PIN22_to_NC_or_QMSB_K54 );
//
////Log results
//	msLogResultAll( DSIndex++, plb_vboost_rising, NUM_SITES);
//	msLogResultAll( DSIndex++, plb_vboost_falling, NUM_SITES);
//	msLogResultAll( DSIndex++, plb_vboost_hys, NUM_SITES);
//	if fastBin()	return( msSiteStat( MS_ALL ) );
//
////	
////    ___ _    ___      ___      _         ___      _                ___                     _      
////   | _ \ |  | _ )    / __|__ _| |_ ___  |   \ _ _(_)_ _____ _ _   / __|  _ _ _ _ _ ___ _ _| |_ ___
////   |  _/ |__| _ \_  | (_ / _` |  _/ -_) | |) | '_| \ V / -_) '_| | (_| || | '_| '_/ -_) ' \  _(_-<
////   |_| |____|___( )  \___\__,_|\__\___| |___/|_| |_|\_/\___|_|    \___\_,_|_| |_| \___|_||_\__/__/
////                |/                                                                                
////
//	gprclosem(VBIAS_PIN16_SPUA_GPM17);	// Connect SPU to VBIAS
//	lwait(500);
//	dpinforce( "PWM", "0", DIG_HI_3, DIG_LO );
//	dpinviset( "PWM", DPIN_LOAD, DIG_HI_3, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on PWM (SCK) 
//	if(TM_FGRD_pullup == true) //Change Boolean in Continuity
//	{	
//		dpinforce( "GPBUF", "0", DIG_HI_3, DIG_LO );
//		dpinviset( "GPBUF", DPIN_LOAD, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on GPBUF (SDS)
//	}
//
////	sp100set(VBB_SPUD_GP, SP_FV, 8.0, SP_100V, SP_100MA );
//	sp100set(VBB_SPUD_GP, SP_FV, 4.5, SP_100V, SP_100MA );
//	sp100set(VBIAS_SPUA_GP, SP_FV, 4.5, SP_100V, SP_500MA );
//	apu12set(VIN_APU21_GP, APU12_FV, 5.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
//	apu12set(VREF_APU7_GP, APU12_FV, 2.0, APU12_3p6V, APU12_200MA, APU12_PIN_TO_VI );
//	dpinforce( "PWM", "1", DIG_HI_3, DIG_LO );
//	dpinforce( "GPBUF", "1", DIG_HI_3, DIG_LO );
//	lwait(500);
//	Test_Mode_Unlock();
//	lwait(1 MSEC);
//	tmMap.gpio_out_en.b.io_out_en = 0;				//disable open drain driver on FGRD and nFLT
//	serial.write(tmMap.gpio_out_en);
//	serial.run();
//
//	serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
//	serial.run();
//	serial.dequeue(temp_read_result);
//
//	//tmMap.clock_cfg.b.rmod_control = 1;			//Enable oscillator internal resistor - does not exist on BA
//	//tmMap.clock_cfg.b.rmod = 1;  
//	//serial.write(tmMap.clock_cfg); 
//	//serial.run();
//
//	tmMap.trim_cfg1.b.rmod_control = 1;  //Enable oscillator internal resistor
//	tmMap.trim_cfg1.b.rmod = 1;  
//	serial.write(tmMap.trim_cfg1); 
//	serial.run();
//
//	tmMap.analog_test0.b.plb_en = 1;			//Set PLB Enable
//	serial.write(tmMap.analog_test0);
//	serial.run();
//
//	tmMap.analog_test2.b.plb_drv_cnt = 4;		// Set GLx low (pull-down)
//	serial.write(tmMap.analog_test2);
//	serial.run();
////
//// Connect APUs to GLx
////
////	sp100set(VBB_SPUD_GP, SP_FV, 4.5, SP_100V, SP_100MA );
//
//	gprclosek(	GLA_PIN12_APU12_GPK13, 
//				GLB_PIN13_APU13_GPK14,
//				GLC_PIN14_APU14_GPK15 );	
//	lwait(2 MSEC);
//
//	apu12set(GLA_APU12_GP, APU12_FV, 4.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
//	apu12set(GLB_APU13_GP, APU12_FV, 4.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
//	apu12set(GLC_APU14_GP, APU12_FV, 4.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
//	lwait(5 MSEC);
////
//// Measure Channel A
////
//	apu12mi( GLA_APU12_GP, APU12_MI_1X, 40, 13.0 );
//	groupgetresults(plb_gla_4p5vbb_sink, NUM_SITES);
////	msScaleDataAll( -1, plb_gla_4p5vbb_sink, NUM_SITES );
////
//// Measure Channel B
////
//	apu12mi( GLB_APU13_GP, APU12_MI_1X, 40, 13.0 );
//	groupgetresults(plb_glb_4p5vbb_sink, NUM_SITES);
////	msScaleDataAll( -1, plb_glb_4p5vbb_sink, NUM_SITES );
////
//// Measure Channel C
////
//	apu12mi( GLC_APU14_GP, APU12_MI_1X, 40, 13.0 );
//	groupgetresults(plb_glc_4p5vbb_sink, NUM_SITES);
////	msScaleDataAll( -1, plb_glc_4p5vbb_sink, NUM_SITES );
//
////Log results
//	msLogResultAll( DSIndex++, plb_gla_4p5vbb_sink, NUM_SITES);
//	msLogResultAll( DSIndex++, plb_glb_4p5vbb_sink, NUM_SITES);
//	msLogResultAll( DSIndex++, plb_glc_4p5vbb_sink, NUM_SITES);
//	if fastBin()	return( msSiteStat( MS_ALL ) );
//
////
//// Setup VBB=VBIAS=8.0V
////
//	sp100set(VBB_SPUD_GP, SP_FV, 8.0, SP_100V, SP_100MA );
//	sp100set(VBIAS_SPUA_GP, SP_FV, 8.0, SP_100V, SP_500MA );
//	lwait(5 MSEC);
////
//// Measure Channel A
////
//	apu12mi( GLA_APU12_GP, APU12_MI_1X, 40, 13.0 );
//	groupgetresults(plb_gla_8vbb_sink, NUM_SITES);
////	msScaleDataAll( -1, plb_gla_8vbb_sink, NUM_SITES );
////
//// Measure Channel B
////
//	apu12mi( GLB_APU13_GP, APU12_MI_1X, 40, 13.0 );
//	groupgetresults(plb_glb_8vbb_sink, NUM_SITES);
////	msScaleDataAll( -1, plb_glb_8vbb_sink, NUM_SITES );
////
//// Measure Channel C
////
//	apu12mi( GLC_APU14_GP, APU12_MI_1X, 40, 13.0 );
//	groupgetresults(plb_glc_8vbb_sink, NUM_SITES);
////	msScaleDataAll( -1, plb_glc_8vbb_sink, NUM_SITES );
//
////Log results
//	msLogResultAll( DSIndex++, plb_gla_8vbb_sink, NUM_SITES);
//	msLogResultAll( DSIndex++, plb_glb_8vbb_sink, NUM_SITES);
//	msLogResultAll( DSIndex++, plb_glc_8vbb_sink, NUM_SITES);
//	if fastBin()	return( msSiteStat( MS_ALL ) );
//
////
//// Setup VBB=VBIAS=12V
////
//	sp100set(VBB_SPUD_GP, SP_FV, 12, SP_100V, SP_100MA );
//	sp100set(VBIAS_SPUA_GP, SP_FV, 12, SP_100V, SP_500MA );
//	lwait(5 MSEC);
////
//// Measure Channel A
////
//	apu12mi( GLA_APU12_GP, APU12_MI_1X, 40, 13.0 );
//	groupgetresults(plb_gla_12vbb_sink, NUM_SITES);
////	msScaleDataAll( -1, plb_gla_12vbb_sink, NUM_SITES );
////
//// Measure Channel B
////
//	apu12mi( GLB_APU13_GP, APU12_MI_1X, 40, 13.0 );
//	groupgetresults(plb_glb_12vbb_sink, NUM_SITES);
////	msScaleDataAll( -1, plb_glb_12vbb_sink, NUM_SITES );
////
//// Measure Channel C
////
//	apu12mi( GLC_APU14_GP, APU12_MI_1X, 40, 13.0 );
//	groupgetresults(plb_glc_12vbb_sink, NUM_SITES);
////	msScaleDataAll( -1, plb_glc_12vbb_sink, NUM_SITES );
////
//// Reset GLx
//	tmMap.analog_test2.b.plb_drv_cnt = 0;		// Reset GLx
//	serial.write(tmMap.analog_test2);
//	serial.run();
////
//// Set GLx=0V
////
//	apu12set(GLA_APU12_GP, APU12_FV, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
//	apu12set(GLB_APU13_GP, APU12_FV, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
//	apu12set(GLC_APU14_GP, APU12_FV, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
//	lwait(2 MSEC);
////
//// Measure Channel A
////
//	apu12mi( GLA_APU12_GP, APU12_MI_1X, 40, 13.0 );
//	groupgetresults(plb_gla_12vbb_src, NUM_SITES);
//	msScaleDataAll( -1, plb_gla_12vbb_src, NUM_SITES );
////
//// Measure Channel B
////
//	apu12mi( GLB_APU13_GP, APU12_MI_1X, 40, 13.0 );
//	groupgetresults(plb_glb_12vbb_src, NUM_SITES);
//	msScaleDataAll( -1, plb_glb_12vbb_src, NUM_SITES );
////
//// Measure Channel C
////
//	apu12mi( GLC_APU14_GP, APU12_MI_1X, 40, 13.0 );
//	groupgetresults(plb_glc_12vbb_src, NUM_SITES);
//	msScaleDataAll( -1, plb_glc_12vbb_src, NUM_SITES );
////
//// Pull-up on GLx
//	tmMap.analog_test2.b.plb_drv_cnt = 6;		// Set GLx high (pull-up)
//	serial.write(tmMap.analog_test2);
//	serial.run();
////
//// Measure Channel A
////
//	apu12mi( GLA_APU12_GP, APU12_MI_1X, 40, 13.0 );
//	groupgetresults(plb_gla_12vbb_tm_src, NUM_SITES);
//	msScaleDataAll( -1, plb_gla_12vbb_tm_src, NUM_SITES );
////
//// Measure Channel B
////
//	apu12mi( GLB_APU13_GP, APU12_MI_1X, 40, 13.0 );
//	groupgetresults(plb_glb_12vbb_tm_src, NUM_SITES);
//	msScaleDataAll( -1, plb_glb_12vbb_tm_src, NUM_SITES );
////
//// Measure Channel C
////
//	apu12mi( GLC_APU14_GP, APU12_MI_1X, 40, 13.0 );
//	groupgetresults(plb_glc_12vbb_tm_src, NUM_SITES);
//	msScaleDataAll( -1, plb_glc_12vbb_tm_src, NUM_SITES );
////
//// Setup VBB=VBIAS=8V
////
//	sp100set(VBB_SPUD_GP, SP_FV, 8, SP_100V, SP_100MA );
//	sp100set(VBIAS_SPUA_GP, SP_FV, 8, SP_100V, SP_500MA );
////
//// Measure Channel A
////
//	apu12mi( GLA_APU12_GP, APU12_MI_1X, 40, 13.0 );
//	groupgetresults(plb_gla_8vbb_tm_src, NUM_SITES);
//	msScaleDataAll( -1, plb_gla_8vbb_tm_src, NUM_SITES );
////
//// Measure Channel B
////
//	apu12mi( GLB_APU13_GP, APU12_MI_1X, 40, 13.0 );
//	groupgetresults(plb_glb_8vbb_tm_src, NUM_SITES);
//	msScaleDataAll( -1, plb_glb_8vbb_tm_src, NUM_SITES );
////
//// Measure Channel C
////
//	apu12mi( GLC_APU14_GP, APU12_MI_1X, 40, 13.0 );
//	groupgetresults(plb_glc_8vbb_tm_src, NUM_SITES);
//	msScaleDataAll( -1, plb_glc_8vbb_tm_src, NUM_SITES );
//// Cleanup
//	apu12set(GLA_APU12_GP, APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
//	apu12set(GLB_APU13_GP, APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
//	apu12set(GLC_APU14_GP, APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
//
//// Disconnect matrix connection for pull-up
//	sp100set( SA_SPUA_GP, SP_OFF, 0.0, SP_10V, SP_20MA );
//	FOR_EACH_SITE(site)
//	{
//		if(site == 0)
//			matoff(MTX0, MTX3);		// Site 1
//		if(site == 2)
//			matoff(MTX8, MTX11);	// Site 3
//	}
//
//	gpropenk(	GLA_PIN12_APU12_GPK13, 
//				GLB_PIN13_APU13_GPK14,
//				GLC_PIN14_APU14_GPK15 );	
//
//	dpinforce( "PWM", "-", DIG_HI_1p8, DIG_LO );
//	dpinviset( "PWM", DPIN_OFF, DIG_HI_1p8, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on PWM (SCK) 
//
//	apu12set( SENN_APU15_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//	apu12set( SENP_APU17_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//	apu12set(VREF_APU7_GP, APU12_OFF, 0.0, APU12_3p6V, APU12_200MA, APU12_PIN_TO_VI );
//	apu12set(VIN_APU21_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//	sp100set(VBIAS_SPUA_GP, SP_OFF, 0.0, SP_100V, SP_500MA );
//	sp100set(VBB_SPUD_GP, SP_OFF, 0.0, SP_100V, SP_100MA );
//	lwait(1 MSEC);
//
//	cbitopen(	ROSC_to_NC_or_24p9k_K59,
//				VREF_to_NC_or_CAP_K8 );
//	gpropenm(	VBB_PIN11_SPUD_GPM12,
//				SENN_PIN20_APU20_GPM25,
//				VIN_PIN21_APU21_GPM26 );
//	gpropenm(	VBIAS_PIN16_SPUA_GPM17);	// Connect SPU to VBIAS
//	gpropenk(	SENN_PIN15_APU15_GPK16,
//				SENP_PIN17_APU17_GPK18,
//				VREF_PIN7_APU7_GPK8);
//
//// Log the results
//	msLogResultAll( DSIndex++, plb_gla_12vbb_sink, NUM_SITES);
//	msLogResultAll( DSIndex++, plb_glb_12vbb_sink, NUM_SITES);
//	msLogResultAll( DSIndex++, plb_glc_12vbb_sink, NUM_SITES);
//	msLogResultAll( DSIndex++, plb_gla_12vbb_src, NUM_SITES);
//	msLogResultAll( DSIndex++, plb_glb_12vbb_src, NUM_SITES);
//	msLogResultAll( DSIndex++, plb_glc_12vbb_src, NUM_SITES);
//	msLogResultAll( DSIndex++, plb_gla_12vbb_tm_src, NUM_SITES);
//	msLogResultAll( DSIndex++, plb_glb_12vbb_tm_src, NUM_SITES);
//	msLogResultAll( DSIndex++, plb_glc_12vbb_tm_src, NUM_SITES);
//	msLogResultAll( DSIndex++, plb_gla_8vbb_tm_src, NUM_SITES);
//	msLogResultAll( DSIndex++, plb_glb_8vbb_tm_src, NUM_SITES);
//	msLogResultAll( DSIndex++, plb_glc_8vbb_tm_src, NUM_SITES);
//	if fastBin()	return( msSiteStat( MS_ALL ) );   
//
//	gprclosem(	VIN_PIN21_APU21_GPM26 );
//	apu12set(VIN_APU21_GP, APU12_FI, 0.001, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
//	lwait(20 MSEC);
//	apu12mv( VIN_APU21_GP, 40, 13);
//	groupgetresults(plb_vin_pulldown,NUM_SITES);
//	msScaleDataAll(1000, plb_vin_pulldown, NUM_SITES);
//	apu12set(VIN_APU21_GP, APU12_OFF, 0.001, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
//	gpropenm(	VIN_PIN21_APU21_GPM26 );
//	msLogResultAll( DSIndex++, plb_vin_pulldown, NUM_SITES);
//	if fastBin()	return( msSiteStat( MS_ALL ) );   

	CPP_TT_LOGGING(1, 0, DSIndex); // CPP_TT_LOGGING(subtest_code, overall_code, ds_index) See funtion for notes on operation. 

    return( msSiteStat( MS_ALL ) ); // Return w/status
} // END_ETS_PRGFLOW_FUNC

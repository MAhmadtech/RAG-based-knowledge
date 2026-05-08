#include	"includes.h"

// Test Function: VREG_UVLO
ETS_PRGFLOW_FUNC VREG_UVLO( int DSIndex, LPCTSTR TestLabel )
{
	CPP_TT_LOGGING(1, 1, DSIndex); // CPP_TT_LOGGING(subtest_code, overall_code, ds_index) See funtion for notes on operation. 

    //////////////////////////////////////
    // Update test numbering information
    SetTestNumber( TestNmbr[DSIndex] );
    SetSubTestNumber( SubTestNmbr[DSIndex] );
//     
//	int site, x=0;
////	int site, x=0, i, j;
//
//	RESULTS_STR result[NUM_SITES], buck_freq[NUM_SITES];
//	RESULTS_STR V_vreg3p3v[NUM_SITES], V_vreg3p3v_shove[NUM_SITES], V_vreg3p3v_load1[NUM_SITES];
//	RESULTS_STR V_vreg3p3v_pll[NUM_SITES], V_vreg3p3v_pll_shove[NUM_SITES], V_vreg3p3v_pll_load1[NUM_SITES];
//	RESULTS_STR V_vreg5v_7[NUM_SITES], V_vreg5v_14[NUM_SITES], V_vreg5v_14_shove[NUM_SITES];
//	RESULTS_STR I_ibb7_stby[NUM_SITES], I_ibb90_stby[NUM_SITES];
//	RESULTS_STR V_stby_thold_rise[NUM_SITES], V_stby_thold_fall[NUM_SITES], V_stby_thold_hys[NUM_SITES];
//	RESULTS_STR V_vbb_uv_00_rise[NUM_SITES], V_vbb_uv_00_fall[NUM_SITES], V_vbb_uv_00_hys[NUM_SITES];
//	RESULTS_STR V_vbb_uv_01_rise[NUM_SITES], V_vbb_uv_01_fall[NUM_SITES], V_vbb_uv_01_hys[NUM_SITES];
//	RESULTS_STR V_vbb_uv_11_rise[NUM_SITES], V_vbb_uv_11_fall[NUM_SITES], V_vbb_uv_11_hys[NUM_SITES];
//	RESULTS_STR V_vbb_ov_000_rise[NUM_SITES], V_vbb_ov_000_fall[NUM_SITES], V_vbb_ov_000_hys[NUM_SITES];
//	RESULTS_STR V_vbb_ov_001_rise[NUM_SITES], V_vbb_ov_001_fall[NUM_SITES], V_vbb_ov_001_hys[NUM_SITES];
//	RESULTS_STR V_vbb_ov_010_rise[NUM_SITES], V_vbb_ov_010_fall[NUM_SITES], V_vbb_ov_010_hys[NUM_SITES];
//	RESULTS_STR V_vbb_ov_011_rise[NUM_SITES], V_vbb_ov_011_fall[NUM_SITES], V_vbb_ov_011_hys[NUM_SITES];
//	RESULTS_STR V_vbb_ov_100_rise[NUM_SITES], V_vbb_ov_100_fall[NUM_SITES], V_vbb_ov_100_hys[NUM_SITES];
//	RESULTS_STR V_vbb_ov_101_rise[NUM_SITES], V_vbb_ov_101_fall[NUM_SITES], V_vbb_ov_101_hys[NUM_SITES];
//	RESULTS_STR V_vbb_ov_110_rise[NUM_SITES], V_vbb_ov_110_fall[NUM_SITES], V_vbb_ov_110_hys[NUM_SITES];
//	RESULTS_STR V_vbb_ov_111_rise[NUM_SITES], V_vbb_ov_111_fall[NUM_SITES], V_vbb_ov_111_hys[NUM_SITES];
//	RESULTS_STR V_vbb_eeprom_rise[NUM_SITES], V_vbb_eeprom_fall[NUM_SITES], V_vbb_eeprom_hys[NUM_SITES];
//	RESULTS_STR V_vreg3p3v_rise[NUM_SITES], V_vreg3p3v_fall[NUM_SITES], V_vreg3p3v_hys[NUM_SITES];
//	RESULTS_STR V_vreg5v_rise[NUM_SITES], V_vreg5v_fall[NUM_SITES], V_vreg5v_hys[NUM_SITES];
//	RESULTS_STR V_vregpll_rise[NUM_SITES], V_vregpll_fall[NUM_SITES], V_vregpll_hys[NUM_SITES];
//	RESULTS_STR V_buck_vfb[NUM_SITES], V_buck_vfb_integ[NUM_SITES], V_buck_ocp_thold[NUM_SITES];
//
//	ACCUMULATOR_STR accum[NUM_SITES];
//
//	test_block=INTERNAL_REG_TESTS;
//
////    ___ _  _ _____ ___ ___ _  _   _   _      ___ ___ ___ _   _ _      _ _____ ___  ___  ___ 
////   |_ _| \| |_   _| __| _ \ \| | /_\ | |    | _ \ __/ __| | | | |    /_\_   _/ _ \| _ \/ __|
////    | || .` | | | | _||   / .` |/ _ \| |__  |   / _| (_ | |_| | |__ / _ \| || (_) |   /\__ \
////   |___|_|\_| |_| |___|_|_\_|\_/_/ \_\____| |_|_\___\___|\___/|____/_/ \_\_| \___/|_|_\|___/
////                                                                                            
//
//	tmMap.init();
//	//userMap.init();
//
//	int	dss_divider = (int)(MASTER_CLOCK_FREQ_50MHZ/(FREQ_50KHZ));
//	dpinperiod( dss_divider );
////
//// Standard setup
////	
//	cbitclose(	ROSC_to_NC_or_24p9k_K59,
//				VREF_to_NC_or_CAP_K8,
//				nFLT_PIN22_to_NC_or_QMSB_K54,
//				VREF_to_NC_or_CAP_K8);
//	gprclosem(	VBB_PIN11_SPUD_GPM12, 
//				VIN_PIN21_APU21_GPM26, 
//				nFLT_PIN22_APU22_GPM27,
//				SENN_PIN20_APU20_GPM25);
//	gprclosek(	VBIAS_PIN16_APU16_GPK17,
//				VREF_PIN7_APU7_GPK8 );
//	lwait(2 MSEC);
//
//	qmsset( QMSB_GP, QMS_10V, QMS_10KHZ );
//	dspfreedata_all();	
//
//	dpinforce( "PWM", "0", DIG_HI_3, DIG_LO );
//	dpinviset( "PWM", DPIN_LOAD, DIG_HI_3, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on PWM (SCK) 
//	if(TM_FGRD_pullup == true) //Change Boolean in Continuity
//	{	
//		dpinforce( "GPBUF", "0", DIG_HI_3, DIG_LO );
//		dpinviset( "GPBUF", DPIN_LOAD, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on GPBUF (SDS)
//	}
//     
//	sp100set(VBB_SPUD_GP, SP_FV, 48.0, SP_100V, SP_100MA );
//	apu12set(VBIAS_APU16_GP, APU12_FV, 13.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
//	apu12set(VIN_APU21_GP, APU12_FV, 5.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//	apu12set(VREF_APU7_GP, APU12_FV, 2.5, APU12_3p6V, APU12_200MA, APU12_PIN_TO_VI );
//	dpinforce( "PWM", "1", DIG_HI_3, DIG_LO );
//	dpinforce( "GPBUF", "1", DIG_HI_3, DIG_LO );
//	lwait(500);
//
//	Test_Mode_Unlock();
//
//	serial.read(tmMap.hw_password_ctrl); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
//	serial.run();
//	serial.dequeue(temp_read_result);
//
//	tmMap.gpio_out_en.b.io_out_en = 0;				//disable open drain driver on FGRD and nFLT
//	serial.write(tmMap.gpio_out_en);
//	serial.run();
//
//	tmMap.pin_ctrl.b.nflt_pup = 0;				//disable nFLT pullup
//	tmMap.pin_ctrl.b.nbrake_pup = 0;			//disable SENN pullup
//	tmMap.pin_ctrl.b.fgrd_pup = 0;				//disable FGRD pullup
//	serial.write(tmMap.pin_ctrl);
//	serial.run();
////
//// Test Modes to measure internal 3.3V Regulator
////
//	tmMap.analog_test2.b.sply_en_brake = 1;		//enable SENN pin use as supply for internal regulators, set to 7.5V
//	serial.write(tmMap.analog_test2);
//	serial.run();
//
////	tmMap.dft_ctrl0.b.amux0_en = 1;				// AMUX to nFLT pin
//	tmMap.dft_ctrl0.b.amux_en = 1;				// AMUX to nFLT pin
//	serial.write(tmMap.dft_ctrl0);
//	serial.run();
//
//	tmMap.analog_test1.b.asel_v3p3 = 1;			// Bring out internal 3.3V regulator to nFLT pin
//	serial.write(tmMap.analog_test1);
//	serial.run();
//
//	apu12set(SENN_APU20_GP, APU12_FV, 7.5, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
//	lwait(1 MSEC);
//
//	qmsmv( QMSB_GP, QMS_PREC, 40, 13.0 );	// Measure Internal 3.3V Analog Regulator 
//	groupgetresults( V_vreg3p3v, NUM_SITES );
////
//// Same test as above but measure the shove voltage (VREG3.3*1.6)
////
//	tmMap.analog_test0.b.vreg3p3a_sh_vposd = 1;		// 3.3V regulator shove test
//	serial.write(tmMap.analog_test0);
//	serial.run();
//	lwait(1 MSEC);
//
//	qmsmv( QMSB_GP, QMS_PREC, 40, 13.0 );	// Measure Internal 3.3V Analog Regulator, shoved 
//	groupgetresults( V_vreg3p3v_shove, NUM_SITES );
//// Cleanup
//	tmMap.analog_test0.b.vreg3p3a_sh_vposd = 0;		// Clear 3.3V regulator shove test
//	serial.write(tmMap.analog_test0);
//	serial.run();
////
//// Same test as above but add the internal load
////
//	tmMap.analog_test0.b.idreg_3p3a_vposd = 1;
//	serial.write(tmMap.analog_test0);
//	serial.run();
//	lwait(1 MSEC);
//
//	qmsmv( QMSB_GP, QMS_PREC, 40, 13.0 );	// Measure Internal 3.3V Analog Regulator w/ internal load
//	groupgetresults( V_vreg3p3v_load1, NUM_SITES );
//// Cleanup
//	tmMap.analog_test1.b.asel_v3p3 = 0;
//	serial.write(tmMap.analog_test1);
//	serial.run();
//
//	tmMap.analog_test0.b.idreg_3p3a_vposd = 0;
//	serial.write(tmMap.analog_test0);
//	serial.run();
//	lwait(1 MSEC);
//// Cleanup
//	dpinforce( "PWM", "-", DIG_HI_3, DIG_LO , MS_ALL );
//	dpinviset( "PWM", DPIN_OFF, DIG_HI_3, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on PWM (SCK) 
//	dpinforce( "GPBUF", "-", DIG_HI_3, DIG_LO , MS_ALL );
//	dpinviset( "GPBUF", DPIN_OFF, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on GPBUF (SDS) 
//	
//	apu12set(SENN_APU20_GP, APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
//	apu12set(VIN_APU21_GP, APU12_OFF, 5.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//	apu12set(VBIAS_APU16_GP, APU12_OFF, 12.5, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
//	sp100set(VBB_SPUD_GP, SP_OFF, 12.5, SP_100V, SP_100MA );
//	
////
//// Measure Internal 3.3V Analog PLL Regulator
////
//	tmMap.init();
//
//	dpinforce( "PWM", "0", DIG_HI_3, DIG_LO );
//	dpinviset( "PWM", DPIN_LOAD, DIG_HI_3, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on PWM (SCK) 
//	if(TM_FGRD_pullup == true) //Change Boolean in Continuity
//	{	
//		dpinforce( "GPBUF", "0", DIG_HI_3, DIG_LO );
//		dpinviset( "GPBUF", DPIN_LOAD, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on GPBUF (SDS)
//	}
//
//
//	sp100set(VBB_SPUD_GP, SP_FV, 48.0, SP_100V, SP_100MA );
//	apu12set(VBIAS_APU16_GP, APU12_FV, 13.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
//	apu12set(VIN_APU21_GP, APU12_FV, 5.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//	dpinforce( "PWM", "1", DIG_HI_3, DIG_LO );
//	dpinforce( "GPBUF", "1", DIG_HI_3, DIG_LO );
//	lwait(2 MSEC);
//
//	Test_Mode_Unlock();
//	
////	tmMap.dft_ctrl0.b.cpu_en = 0;      // disable CPU
////	serial.write(tmMap.dft_ctrl0);
////	serial.run(); 
//	tmMap.system_ctrl.b.cpu_en = 0;				// disable CPU
//	serial.write(tmMap.system_ctrl);
//	serial.run();
//
//	serial.read(tmMap.hw_password_ctrl); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
//	serial.run();
//	serial.dequeue(temp_read_result);
//
//	tmMap.gpio_out_en.b.io_out_en = 0;				//disable open drain driver on FGRD and nFLT
//	serial.write(tmMap.gpio_out_en);
//	serial.run();
//
//	tmMap.pin_ctrl.b.nflt_pup = 0;				//disable nFLT pullup
//	tmMap.pin_ctrl.b.nbrake_pup = 0;			//disable SENN pullup
//	tmMap.pin_ctrl.b.fgrd_pup = 0;				//disable FGRD pullup
//	serial.write(tmMap.pin_ctrl);
//	serial.run();
//
////	tmMap.dft_ctrl0.b.amux0_en = 1;				// AMUX to nFLT pin
//	tmMap.dft_ctrl0.b.amux_en = 1;				// AMUX to nFLT pin
//	serial.write(tmMap.dft_ctrl0);
//	serial.run();
//
//	tmMap.analog_test2.b.sply_en_brake = 1;		// Enable SENN pin use as supply for internal regulators, set to 7.5V
//	tmMap.analog_test2.b.asel_vpospll = 1;		// Bring out internal 3.3V PLL regulator to nFLT pin
//	serial.write(tmMap.analog_test2);
//	serial.run();
//	lwait(1 MSEC);
//
//	apu12set(SENN_APU20_GP, APU12_FV,7.5, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
//	lwait(1 MSEC);
//
//	qmsmv( QMSB_GP, QMS_PREC, 40, 13.0 );	// Measure Internal 3.3V PLL Analog Regulator 
//	groupgetresults( V_vreg3p3v_pll, NUM_SITES );
////
//// Same test as above but add the internal load
////
//	tmMap.analog_test0.b.idreg_pll_vposd = 1;
//	serial.write(tmMap.analog_test0);
//	serial.run();
//	lwait(1 MSEC);
//
//	qmsmv( QMSB_GP, QMS_PREC, 40, 13.0 );	// Measure Internal 3.3V PLL Analog Regulator w/ internal load
//	groupgetresults( V_vreg3p3v_pll_load1, NUM_SITES );
//// Cleanup
//	tmMap.analog_test0.b.idreg_pll_vposd = 0;
//	serial.write(tmMap.analog_test0);
//	serial.run();
////
//// Same test as above but measure the shove voltage (VREG3.3*1.6)
////
//
//	tmMap.analog_test0.b.vregpll_sh_vposd = 1;		// 3.3V PLL regulator shove test
//	serial.write(tmMap.analog_test0);
//	serial.run();
//	lwait(1 MSEC); 
//
//	qmsmv( QMSB_GP, QMS_PREC, 40, 13.0 );	// Measure Internal 3.3V PLL Analog Regulator, shoved 
//	groupgetresults( V_vreg3p3v_pll_shove, NUM_SITES );
//// Cleanup
//	tmMap.analog_test0.b.vregpll_sh_vposd = 0;		// Clear 3.3V PLL regulator shove test
//	serial.write(tmMap.analog_test0);
//	serial.run();
//
//	tmMap.analog_test2.b.asel_vpospll = 0;		// Disconnect internal 3.3V PLL regulator to nFLT pin
//	serial.write(tmMap.analog_test2);
//	serial.run();
//// Cleanup
//	apu12set(SENN_APU20_GP, APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
//	dpinforce( "PWM", "-", DIG_HI_1p8, DIG_LO , MS_ALL );
//	apu12set(VIN_APU21_GP, APU12_OFF, 5.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//	apu12set(VBIAS_APU16_GP, APU12_OFF, 12.5, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
//	sp100set(VBB_SPUD_GP, SP_OFF, 12.5, SP_100V, SP_100MA );
//	dpinviset( "PWM", DPIN_OFF, DIG_HI_1p8, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on PWM (SCK) 
//
//
////Log results
//	msLogResultAll( DSIndex++, V_vreg3p3v, NUM_SITES);
//	msLogResultAll( DSIndex++, V_vreg3p3v_shove, NUM_SITES);
//	msLogResultAll( DSIndex++, V_vreg3p3v_load1, NUM_SITES);
//	msLogResultAll( DSIndex++, V_vreg3p3v_pll, NUM_SITES);
//	msLogResultAll( DSIndex++, V_vreg3p3v_pll_shove, NUM_SITES);
//	msLogResultAll( DSIndex++, V_vreg3p3v_pll_load1, NUM_SITES);
//	if fastBin()	return( msSiteStat( MS_ALL ) );
//
//
//
////
//// Measure Internal 5.0V Analog Regulator, measure at VBIAS=7V & 14V  
////
//	tmMap.init();
//
//	dpinforce( "PWM", "0", DIG_HI_3, DIG_LO );
//	dpinviset( "PWM", DPIN_LOAD, DIG_HI_3, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on PWM (SCK) 
//	if(TM_FGRD_pullup == true) //Change Boolean in Continuity
//	{	
//		dpinforce( "GPBUF", "0", DIG_HI_3, DIG_LO );
//		dpinviset( "GPBUF", DPIN_LOAD, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on GPBUF (SDS)
//	}
//
//     
//	sp100set(VBB_SPUD_GP, SP_FV, 48.0, SP_100V, SP_100MA );
//	apu12set(VBIAS_APU16_GP, APU12_FV, 13.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
//	apu12set(VIN_APU21_GP, APU12_FV, 5.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//	dpinforce( "PWM", "1", DIG_HI_3, DIG_LO );
//	dpinforce( "GPBUF", "1", DIG_HI_3, DIG_LO );
//	lwait(2 MSEC);
//
//	Test_Mode_Unlock();
//	tmMap.gpio_out_en.b.io_out_en = 0;				//disable open drain driver on FGRD and nFLT
//	serial.write(tmMap.gpio_out_en);
//	serial.run();
//
//	tmMap.pin_ctrl.b.nflt_pup = 0;				//disable nFLT pullup
//	tmMap.pin_ctrl.b.nbrake_pup = 0;			//disable SENN pullup
//	tmMap.pin_ctrl.b.fgrd_pup = 0;				//disable FGRD pullup
//	serial.write(tmMap.pin_ctrl);
//	serial.run();
//
//	serial.read(tmMap.pin_ctrl); 
//	serial.run();
//	serial.dequeue(temp_read_result);
////
//// Test Modes to measure internal 5.0V Regulator
////
//	tmMap.analog_test2.b.sply_en_brake = 1;		//enable SENN pin use as supply for internal regulators, set to 7.5V
//	serial.write(tmMap.analog_test2);
//	serial.run();
//
//	serial.read(tmMap.analog_test2); 
//	serial.run();
//	serial.dequeue(temp_read_result);
//
////	tmMap.dft_ctrl0.b.amux0_en = 1;				// AMUX to nFLT pin
//	tmMap.dft_ctrl0.b.amux_en = 1;				// AMUX to nFLT pin
//	serial.write(tmMap.dft_ctrl0);
//	serial.run();
//
//	serial.read(tmMap.dft_ctrl0); 
//	serial.run();
//	serial.dequeue(temp_read_result);
//
//	tmMap.analog_test1.b.asel_5v = 1;			//bring out internal 5V regulator to nFLT pin 
//	serial.write(tmMap.analog_test1);
//	serial.run();
//	lwait(1 MSEC);
//
//	serial.read(tmMap.analog_test1); 
//	serial.run();
//	serial.dequeue(temp_read_result);
//
//	apu12set(SENN_APU20_GP, APU12_FV, 9.5, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
//	apu12set(VBIAS_APU16_GP, APU12_FV, 7.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
//	lwait(1 MSEC);
//
//	qmsmv( QMSB_GP, QMS_PREC, 40, 13.0 );	// Measure Internal 5V Analog Regulator w/ VBIAS=7V
//	groupgetresults( V_vreg5v_7, NUM_SITES );
////
//// Now measure VREG5 at VBIAS=14V
////
//	apu12set(VBIAS_APU16_GP, APU12_FV, 14.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
//	lwait(1 MSEC);
//	qmsmv( QMSB_GP, QMS_PREC, 40, 13.0 );	// Measure Internal 5V Analog Regulator w/ VBIAS=14V
//	groupgetresults( V_vreg5v_14, NUM_SITES );
//////
////// Same test as above but measure the shove voltage (VREG5*1.6)
//////
////	tmMap.analog_test0.b.vreg5_sel = 4;		// 5V regulator shove test
////	serial.write(tmMap.analog_test0);
////	serial.run();
////
////	lwait(1 MSEC);
////
////	qmsmv( QMSB_GP, QMS_PREC, 40, 13.0 );	// Measure Internal 5V Analog Regulator w/ VBIAS=14V, Shoved
////	groupgetresults( V_vreg5v_14_shove, NUM_SITES );
////// Cleanup
////	tmMap.analog_test0.b.vreg5_sel = 0;		// 5V regulator, reset to 0V
////	serial.write(tmMap.analog_test0);
////	serial.run();
////	lwait(1 MSEC);
//
//	apu12set(SENN_APU20_GP, APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
//	dpinforce( "PWM", "-", DIG_HI_1p8, DIG_LO , MS_ALL );
//	apu12set(VREF_APU7_GP, APU12_OFF, 2.0, APU12_3p6V, APU12_200MA, APU12_PIN_TO_VI );
//	apu12set(VIN_APU21_GP, APU12_OFF, 5.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//	apu12set(VBIAS_APU16_GP, APU12_OFF, 12.5, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
//	sp100set(VBB_SPUD_GP, SP_OFF, 12.5, SP_100V, SP_100MA );
//	dpinviset( "PWM", DPIN_OFF, DIG_HI_1p8, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on PWM (SCK) 
////
//// New test method for VREG5 Shove
////
//	dpinforce( "PWM", "0", DIG_HI_3, DIG_LO );
//	dpinviset( "PWM", DPIN_LOAD, DIG_HI_3, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on PWM (SCK) 
//	if(TM_FGRD_pullup == true) //Change Boolean in Continuity
//	{	
//		dpinforce( "GPBUF", "0", DIG_HI_3, DIG_LO );
//		dpinviset( "GPBUF", DPIN_LOAD, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on GPBUF (SDS)
//	}
//
//     
//	sp100set(VBB_SPUD_GP, SP_FV, 48.0, SP_100V, SP_100MA );
//	apu12set(VBIAS_APU16_GP, APU12_FV, 13.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
//	apu12set(VIN_APU21_GP, APU12_FV, 5.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//	apu12set(VREF_APU7_GP, APU12_FV, 2.5, APU12_3p6V, APU12_200MA, APU12_PIN_TO_VI );
//	apu12set(SENN_APU20_GP, APU12_FI, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );	// Setup SENN as voltmeter
//	dpinforce( "PWM", "1", DIG_HI_3, DIG_LO );
//	dpinforce( "GPBUF", "1", DIG_HI_3, DIG_LO );
//	lwait(2 MSEC);
//
//	Test_Mode_Unlock();
//	tmMap.gpio_out_en.b.io_out_en = 0;				//disable open drain driver on FGRD and nFLT
//	serial.write(tmMap.gpio_out_en);
//	serial.run();
//
//	tmMap.pin_ctrl.b.nflt_pup = 1;				//disable nFLT pullup
//	tmMap.pin_ctrl.b.nbrake_pup = 1;
//	serial.write(tmMap.pin_ctrl);
//	serial.run();
//
//	tmMap.per_enable.b.pdsp_en = 0;				// disable the PWM
//	tmMap.per_enable.b.i2c_en = 1;				// Keep I2C enabled
//	serial.write(tmMap.per_enable);
//	serial.run();
//
////	tmMap.dft_ctrl0.b.cpu_en = 0;  //disable CPU
////	serial.write(tmMap.dft_ctrl0);
////	serial.run(); 
//	tmMap.system_ctrl.b.cpu_en = 0;				// disable CPU
//	serial.write(tmMap.system_ctrl);
//	serial.run();
//
//	tmMap.gpio_out_en.b.io_out_en = 0;			// IO works as input
//	serial.write(tmMap.gpio_out_en);
//	serial.run();
//
//	tmMap.analog_test0.b.vreg5_sel = 6;			// 5V regulator shove test
//	serial.write(tmMap.analog_test0);
//	serial.run();
////
//// Now measure VREG5_Shove at VBIAS=14V
////
//	apu12set(VBIAS_APU16_GP, APU12_FV, 14.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
//	lwait(20 MSEC);
//	apu12mv(SENN_APU20_GP, 40, 13.0 );	// Measure Internal 5V Analog Regulator w/ VBIAS=14V
//	groupgetresults( V_vreg5v_14_shove, NUM_SITES );
//// Cleanup
//	tmMap.analog_test0.b.vreg5_sel = 0;		// 5V regulator, reset to 0V
//	serial.write(tmMap.analog_test0);
//	serial.run();
//	lwait(1 MSEC);
//// Cleanup
//	apu12set(SENN_APU20_GP, APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
//	dpinforce( "PWM", "-", DIG_HI_1p8, DIG_LO , MS_ALL );
//	apu12set(VREF_APU7_GP, APU12_OFF, 2.0, APU12_3p6V, APU12_200MA, APU12_PIN_TO_VI );
//	apu12set(VIN_APU21_GP, APU12_OFF, 5.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//	apu12set(VBIAS_APU16_GP, APU12_OFF, 12.5, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
//	sp100set(VBB_SPUD_GP, SP_OFF, 12.5, SP_100V, SP_100MA );
//	dpinviset( "PWM", DPIN_OFF, DIG_HI_1p8, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on PWM (SCK) 
//
//
//// Log the results
//	msLogResultAll( DSIndex++, V_vreg5v_7, NUM_SITES);
//	msLogResultAll( DSIndex++, V_vreg5v_14, NUM_SITES);
//	msLogResultAll( DSIndex++, V_vreg5v_14_shove, NUM_SITES);
//	if fastBin()	return( msSiteStat( MS_ALL ) );
//
////    ___ _____ _   _  _ ___  _____   __   ___ ___ _    _    
////   / __|_   _/_\ | \| |   \| _ ) \ / /  / __| __| |  | |   
////   \__ \ | |/ _ \| .` | |) | _ \\ V /  | (__| _|| |__| |__ 
////   |___/ |_/_/ \_\_|\_|___/|___/ |_|    \___|___|____|____|
////                                                           
//
//	tmMap.init();
//
//	cbitclose( nFLT_PIN22_to_NC_or_QMSB_K54 );	// Connect QMS to nFLT
//	gprclosek( PWM_PIN6_APU6_GPK7 );			// Connect APU to PWM
//	lwait(1 MSEC);
//
//	qmsset(QMSB_GP, QMS_5V, QMS_10KHZ );
//
//	dpinforce( "PWM", "0", DIG_HI_3, DIG_LO );
//	dpinviset( "PWM", DPIN_LOAD, DIG_HI_3, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on PWM (SCK) 
//	if(TM_FGRD_pullup == true) //Change Boolean in Continuity
//	{	
//		dpinforce( "GPBUF", "0", DIG_HI_3, DIG_LO );
//		dpinviset( "GPBUF", DPIN_LOAD, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on GPBUF (SDS)
//	}
//
//     
//	sp100set(VBB_SPUD_GP, SP_FV, 48.0, SP_100V, SP_100MA );
//	apu12set(VBIAS_APU16_GP, APU12_FV, 13.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
//	apu12set(VIN_APU21_GP, APU12_FV, 5.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//	dpinforce( "PWM", "1", DIG_HI_3, DIG_LO );
//	dpinforce( "GPBUF", "1", DIG_HI_3, DIG_LO );
//	lwait(2 MSEC);
//
//	Test_Mode_Unlock();
//	tmMap.gpio_out_en.b.io_out_en = 0;				//disable open drain driver on FGRD and nFLT
//	serial.write(tmMap.gpio_out_en);
//	serial.run();
//
//	tmMap.pin_ctrl.b.nflt_pup = 0;				//disable nFLT pullup
//	tmMap.pin_ctrl.b.nbrake_pup = 0;			//disable SENN pullup
//	tmMap.pin_ctrl.b.fgrd_pup = 0;				//disable FGRD pullup
//	serial.write(tmMap.pin_ctrl);
//	serial.run();
//
////	tmMap.dft_ctrl0.b.cpu_en = 0;				// Disable the CPU
////	serial.write(tmMap.dft_ctrl0);
////	serial.run();
//	tmMap.system_ctrl.b.cpu_en = 0;				// disable CPU
//	serial.write(tmMap.system_ctrl);
//	serial.run();
//
//	tmMap.per_enable.b.pdsp_en = 0;				// Disable the PDSP
//	tmMap.per_enable.b.i2c_en = 1;				// Keep I2C enabled
//	tmMap.per_enable.b.watchdog_en =0;			// Disable Watchdog
//	serial.write(tmMap.per_enable);
//	serial.run();
//
////	tmMap.dft_ctrl0.b.cpu_en = 0;				// Disable the CPU
//	tmMap.dft_ctrl0.b.nflt_dft_en =1;			// Enable DMUX0 connection to nFLT
//	serial.write(tmMap.dft_ctrl0);
//	serial.run();
//
//	tmMap.dft_dmux.b.dmux0_sel = 43;			// Mux out plb_vreg_mode
//	serial.write(tmMap.dft_dmux);
//	serial.run();
//
//	apu12set(PWM_APU6_GP, APU12_FVAWG, 0.1, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
//
//	apu12awgselect( PWM_APU6_GP, "STBY_THOLD_AWG", 1, (sizeof(STBY_THOLD_AWG_Data)/sizeof(double)), 0 );
//	apu12adcmode( PWM_APU6_GP, APU12_MV, 1 );
//	qmsadcmode( QMSB_GP, QMS_ADC16 );
//
//	mcuconnect( MCU_CH0, "GROUP%d", PWM_APU6_GP);
//	mcuconnect( MCU_CH0, "GROUP%d", QMSB_GP);
//	lwait(500);
//
//	mcurun( STBY_THOLD_SEQ, MCU_NODIGITAL );				
//	
//	namearray( "pwm_stby_thold" , NAMEARRAY_QMS_DSP, QMSB_GP, 1 );
//	lwait(500);
//
//	dspwhereat( "pwm_stby_thold", 1, 150, 0.9 );
//	groupgetresults( V_stby_thold_rise, NUM_SITES );
//
//	FOR_EACH_SITE( site )
//	{
//		V_stby_thold_rise[site].value = STBY_THOLD_AWG_Data[(int)V_stby_thold_rise[site].value];
//	}
//
//	dspwhereat( "pwm_stby_thold", 150, 300, 0.9 );
//	groupgetresults( V_stby_thold_fall, NUM_SITES );
//	groupgetresults( V_stby_thold_hys, NUM_SITES );
//
//	FOR_EACH_SITE( site )
//	{
//		V_stby_thold_fall[site].value = STBY_THOLD_AWG_Data[(int)V_stby_thold_fall[site].value];
//		V_stby_thold_hys[site].value = (V_stby_thold_rise[site].value - V_stby_thold_fall[site].value)*1000;
//	}
//// Cleanup
//	mcuconnect( MCU_CHLOFF, "GROUP%d, GROUP%d", PWM_APU6_GP, QMSB_GP);
//	apu12adcmode( PWM_APU6_GP, APU12_ADC_OFF, 1 );
//	qmsadcmode( QMSB_GP, QMS_ADC_OFF );
//	apu12set(PWM_APU6_GP, APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
//	qmsset(QMSB_GP, QMS_OFF, QMS_10KHZ );
//	cbitopen(nFLT_PIN22_to_NC_or_QMSB_K54);	// Disconnect QMS from nFLT
//	gpropenk( PWM_PIN6_APU6_GPK7 );			// Connect APU to PWM
//
//// Log the results
//	msLogResultAll( DSIndex++, V_stby_thold_rise, NUM_SITES);
//	msLogResultAll( DSIndex++, V_stby_thold_fall, NUM_SITES);
//	msLogResultAll( DSIndex++, V_stby_thold_hys, NUM_SITES);
//	if fastBin()	return( msSiteStat( MS_ALL ) );
//
//// Reset the test modes
//	tmMap.dft_ctrl0.b.nflt_dft_en = 0;	// Disable nFLT push/pull
//	serial.write(tmMap.dft_ctrl0);
//	serial.run();
//
//	tmMap.dft_dmux.b.dmux0_sel = 0;		// Disable muxing out external PWN wake-up
//	serial.write(tmMap.dft_dmux);
//	serial.run();
////
//// Now measure IBB Standby @ VBB=7V need to use Test Mode to force the device to sleep
////
//	sp100set(VBB_SPUD_GP, SP_FV, 14.0, SP_100V, SP_100MA );
//	apu12set(VBIAS_APU16_GP, APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );	
//	sp100set(VBB_SPUD_GP, SP_FV, 7.0, SP_100V, SP_100MA );
//	lwait(2 MSEC);
////
//// Set SLEEP latch through Register 0x01E8, bit 2 set high
//// On the 63rd I2C clock edge, hold low to prevent the sleep latch from resetting
////
//	sp100mi( VBB_SPUD_GP, SP_MV_1X, SP_MI_1X, 40, 13.0 );
//	groupgetresults(I_ibb7_stby, NUM_SITES);
////
//// Now measure IBB Standby @ VBB=90V need to use Test Mode to force the device to sleep
////
//	sp100setcapload(VBB_SPUD_GP, SP_FV, 90.0, SP_100V, SP_100MA, 10 );
//	lwait(2 MSEC);
////
//// Set SLEEP latch through Register 0x01E8, bit 2 set high
//// On the 63rd I2C clock edge, hold low to prevent the sleep latch from resetting
////
//	sp100mi( VBB_SPUD_GP, SP_MV_1X, SP_MI_1X, 40, 13.0 );
//	groupgetresults(I_ibb90_stby, NUM_SITES);
//// Cleanup
//	sp100setcapload(VBB_SPUD_GP, SP_FV, 48.0, SP_100V, SP_100MA, 10 );
//	dpinforce( "PWM", "-", DIG_HI_1p8, DIG_LO , MS_ALL );
//	apu12set(VIN_APU21_GP, APU12_OFF, 5.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//	apu12set(VBIAS_APU16_GP, APU12_OFF, 12.5, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
//	sp100set(VBB_SPUD_GP, SP_OFF, 12.5, SP_100V, SP_100MA );
//	dpinviset( "PWM", DPIN_OFF, DIG_HI_1p8, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on PWM (SCK) 
////
//// Log the results
//	msLogResultAll( DSIndex++, I_ibb7_stby, NUM_SITES);
//	msLogResultAll( DSIndex++, I_ibb90_stby, NUM_SITES);
//	if fastBin()	return( msSiteStat( MS_ALL ) );
//
//
////    _   ___   ___    ___    _____ _               _        _    _     _ _    ___ ___ _____ _____ ___ _  _  ___ ___ 
////   | | | \ \ / / |  / _ \  |_   _| |_  _ _ ___ __| |_  ___| |__| |   | | |  / __| __|_   _|_   _|_ _| \| |/ __/ __|
////   | |_| |\ V /| |_| (_) |   | | | ' \| '_/ -_|_-< ' \/ _ \ / _` |_  |_  _| \__ \ _|  | |   | |  | || .` | (_ \__ \
////    \___/  \_/ |____\___/    |_| |_||_|_| \___/__/_||_\___/_\__,_( )   |_|  |___/___| |_|   |_| |___|_|\_|\___|___/
////                                                                 |/                                                
//
//
//	tmMap.init();
//
//	cbitclose(VBB_PIN11_to_NC_or_QMSB_K43);	// Connect QMS from nFLT
//	lwait(2 MSEC);
//	qmsset(QMSB_GP, QMS_50V, QMS_10KHZ );
//
//	dpinforce( "PWM", "0", DIG_HI_3, DIG_LO );
//	dpinviset( "PWM", DPIN_LOAD, DIG_HI_3, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on PWM (SCK) 
//	if(TM_FGRD_pullup == true) //Change Boolean in Continuity
//	{	
//		dpinforce( "GPBUF", "0", DIG_HI_3, DIG_LO );
//		dpinviset( "GPBUF", DPIN_LOAD, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on GPBUF (SDS)
//	}
//	sp100set(VBB_SPUD_GP, SP_FV, 48.0, SP_100V, SP_100MA );
//	apu12set(VBIAS_APU16_GP, APU12_FV, 13.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
//	apu12set(VIN_APU21_GP, APU12_FV, 5.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//	apu12set(VREF_APU7_GP, APU12_FV, 2.5, APU12_3p6V, APU12_200MA, APU12_PIN_TO_VI );						//Overdrive VREF to 2.0V
//	dpinforce( "PWM", "1", DIG_HI_3, DIG_LO );
//	dpinforce( "GPBUF", "1", DIG_HI_3, DIG_LO );
//	lwait(2 MSEC);
//
//	Test_Mode_Unlock();
//	tmMap.gpio_out_en.b.io_out_en = 0;				//disable open drain driver on FGRD and nFLT
//	serial.write(tmMap.gpio_out_en);
//	serial.run();
//		
//	serial.read(tmMap.hw_password_ctrl); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
//	serial.run();
//	serial.dequeue(temp_read_result);
//
//	tmMap.pin_ctrl.b.nflt_pup = 0;				//disable nFLT pullup
//	tmMap.pin_ctrl.b.nbrake_pup = 0;			//disable SENN pullup
//	tmMap.pin_ctrl.b.fgrd_pup = 0;				//disable FGRD pullup
//	serial.write(tmMap.pin_ctrl);
//	serial.run();
//
//	serial.read(tmMap.pin_ctrl);
//	serial.run();
//	serial.dequeue(temp_read_result);
//
//	tmMap.analog_cfg.b.vbb_uv_sel = 0;			// 00 setting
//	serial.write(tmMap.analog_cfg);
//	serial.run();
//
//	serial.read(tmMap.analog_cfg);
//	serial.run();
//	serial.dequeue(temp_read_result);
//
//	tmMap.dft_ctrl0.b.nflt_dft_en =1;			// Enable DMUX0 connection to nFLT
//	serial.write(tmMap.dft_ctrl0);
//	serial.run();
//
//	tmMap.dft_dmux.b.dmux0_sel = 36;			// Bring out VBB OK signal on nFLT
//	serial.write(tmMap.dft_dmux);
//	serial.run();
//
//	serial.read(tmMap.dft_dmux);
//	serial.run();
//	serial.dequeue(temp_read_result);
//
//	lwait(1 MSEC);
//
//	sp100set(VBB_SPUD_GP, SP_FVAWG, 24.0, SP_100V, SP_100MA );
//	apu12set(nFLT_APU22_GP, APU12_FI, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
//
//	sp100awgselect( VBB_SPUD_GP, "VBB_UVLO_00_AWG", 1, 1, (sizeof(VBB_UVLO_00_AWG_Data)/sizeof(double)) , 0 );
//	sp100adcmode( VBB_SPUD_GP, SP_MV_1X, SP_MI_OFF, 1 );
//	apu12adcmode(nFLT_APU22_GP, APU_MV, 1 );
//	qmsadcmode( QMSB_GP, QMS_ADC16 );
//
//	mcuconnect( MCU_CH0, "GROUP%d", VBB_SPUD_GP);
//	mcuconnect( MCU_CH0, "GROUP%d", QMSB_GP);
//	mcuconnect( MCU_CH0, "GROUP%d", nFLT_APU22_GP);
//
//	lwait(500);
//
////	mcumode(MCU_CH0,MCU_CLK,2000,MCU_CLKA,MCU_TRIGNORMAL,0);
//
//	mcurun( VBB_UVLO_SEQ, MCU_NODIGITAL );
//	
//	namearray( "uvlo_00_vbb" , NAMEARRAY_QMS_DSP, QMSB_GP, 1 );
//	namearray( "uvlo_00_thold" , NAMEARRAY_APU12ADC, nFLT_APU22_GP, 1 );
//	lwait(500);
//
//	whereat( "uvlo_00_thold", 1, 100, 0.5 );
//	groupgetresults( result, NUM_SITES );
//
//	FOR_EACH_SITE( site )
//	{
//		accum[site].start = (int)result[site].value - 1;
//		accum[site].stop = (int)result[site].value;
//	}
//	groupsetaccumulator( accum, NUM_SITES );
//
//	dspaverage( "uvlo_00_vbb", USE_ACCUM, USE_ACCUM );
//	groupgetresults( V_vbb_uv_00_rise, NUM_SITES );
//
//
//	whereat( "uvlo_00_thold", 100, 200, 0.5 );
//	groupgetresults( result, NUM_SITES );
//
//	FOR_EACH_SITE( site )
//	{
//		accum[site].start = (int)result[site].value - 1;
//		accum[site].stop = (int)result[site].value;
//	}
//	groupsetaccumulator( accum, NUM_SITES );
//
//	dspaverage( "uvlo_00_vbb", USE_ACCUM, USE_ACCUM );
//	groupgetresults( V_vbb_uv_00_fall, NUM_SITES );
//	groupgetresults( V_vbb_uv_00_hys, NUM_SITES );
//
//	FOR_EACH_SITE( site )
//	{
//		V_vbb_uv_00_hys[site].value = V_vbb_uv_00_rise[site].value - V_vbb_uv_00_fall[site].value;
//	}
////
//// Measure the 01 setting
////
//	tmMap.analog_cfg.b.vbb_uv_sel = 1;		// 01 setting
//	serial.write(tmMap.analog_cfg);
//	serial.run();
//	lwait(1 MSEC);
//
//	serial.read(tmMap.hw_password_ctrl);
//	serial.run();
//	serial.dequeue(temp_read_result);
//
//	sp100set(VBB_SPUD_GP, SP_FVAWG, 18.0, SP_100V, SP_100MA );
//
//	sp100awgselect( VBB_SPUD_GP, "VBB_UVLO_01_AWG", 1, 1, (sizeof(VBB_UVLO_01_AWG_Data)/sizeof(double)) , 0 );
//	sp100adcmode( VBB_SPUD_GP, SP_MV_1X, SP_MI_OFF, 1 );
//	qmsadcmode( QMSB_GP, QMS_ADC16 );
//
//	mcurun( VBB_UVLO_SEQ, MCU_NODIGITAL );
//	
//	namearray( "uvlo_01_vbb" , NAMEARRAY_QMS_DSP, QMSB_GP, 1 );
//	namearray( "uvlo_01_thold" , NAMEARRAY_APU12ADC, nFLT_APU22_GP, 1 );
//	lwait(500);
//
//	whereat( "uvlo_01_thold", 1, 100, 0.5 );
//	groupgetresults( result, NUM_SITES );
//
//	FOR_EACH_SITE( site )
//	{
//		accum[site].start = (int)result[site].value - 1;
//		accum[site].stop = (int)result[site].value;
//	}
//	groupsetaccumulator( accum, NUM_SITES );
//
//	dspaverage( "uvlo_01_vbb", USE_ACCUM, USE_ACCUM );
//	groupgetresults( V_vbb_uv_01_rise, NUM_SITES );
//
//
//	whereat( "uvlo_01_thold", 100, 200, 0.5 );
//	groupgetresults( result, NUM_SITES );
//
//	FOR_EACH_SITE( site )
//	{
//		accum[site].start = (int)result[site].value - 1;
//		accum[site].stop = (int)result[site].value;
//	}
//	groupsetaccumulator( accum, NUM_SITES );
//
//	dspaverage( "uvlo_01_vbb", USE_ACCUM, USE_ACCUM );
//	groupgetresults( V_vbb_uv_01_fall, NUM_SITES );
//	groupgetresults( V_vbb_uv_01_hys, NUM_SITES );
//
//	FOR_EACH_SITE( site )
//	{
//		V_vbb_uv_01_hys[site].value = V_vbb_uv_01_rise[site].value - V_vbb_uv_01_fall[site].value;
//	}
////
//// Measure the 11 setting
////
//	tmMap.analog_cfg.b.vbb_uv_sel = 2;		// 11 setting
//	serial.write(tmMap.analog_cfg);
//	serial.run();
//
//	serial.read(tmMap.hw_password_ctrl);
//	serial.run();
//	serial.dequeue(temp_read_result);
//	lwait(1 MSEC);
//
//	qmsset(QMSB_GP, QMS_10V, QMS_10KHZ );
//
//	sp100set(VBB_SPUD_GP, SP_FVAWG, 5.0, SP_100V, SP_100MA );
//
//	sp100awgselect( VBB_SPUD_GP, "VBB_UVLO_11_AWG", 1, 1, (sizeof(VBB_UVLO_11_AWG_Data)/sizeof(double)) , 0 );
//	sp100adcmode( VBB_SPUD_GP, SP_MV_1X, SP_MI_OFF, 1 );
//	qmsadcmode( QMSB_GP, QMS_ADC16 );
//
//	mcurun( VBB_UVLO_SEQ, MCU_NODIGITAL );			
//	
//	namearray( "uvlo_11_vbb" , NAMEARRAY_QMS_DSP, QMSB_GP, 1 );
//	namearray( "uvlo_11_thold" , NAMEARRAY_APU12ADC, nFLT_APU22_GP, 1 );
//	lwait(500);
//
//	whereat( "uvlo_11_thold", 1, 100, 0.5 );
//	groupgetresults( result, NUM_SITES );
//
//	FOR_EACH_SITE( site )
//	{
//		accum[site].start = (int)result[site].value - 1;
//		accum[site].stop = (int)result[site].value;
//	}
//	groupsetaccumulator( accum, NUM_SITES );
//
//	dspaverage( "uvlo_11_vbb", USE_ACCUM, USE_ACCUM );
//	groupgetresults( V_vbb_uv_11_rise, NUM_SITES );
//
//
//	whereat( "uvlo_11_thold", 100, 200, 0.5 );
//	groupgetresults( result, NUM_SITES );
//
//	FOR_EACH_SITE( site )
//	{
//		accum[site].start = (int)result[site].value - 1;
//		accum[site].stop = (int)result[site].value;
//	}
//	groupsetaccumulator( accum, NUM_SITES );
//
//	dspaverage( "uvlo_11_vbb", USE_ACCUM, USE_ACCUM );
//	groupgetresults( V_vbb_uv_11_fall, NUM_SITES );
//	groupgetresults( V_vbb_uv_11_hys, NUM_SITES );
//
//	FOR_EACH_SITE( site )
//	{
//		V_vbb_uv_11_hys[site].value = V_vbb_uv_11_rise[site].value - V_vbb_uv_11_fall[site].value;
//	}
//// Cleanup
//	sp100setcapload(VBB_SPUD_GP, SP_FV, 48.0, SP_100V, SP_100MA, 10 );
//
////Log results
//	msLogResultAll( DSIndex++, V_vbb_uv_00_rise, NUM_SITES);
//	msLogResultAll( DSIndex++, V_vbb_uv_00_fall, NUM_SITES);
//	msLogResultAll( DSIndex++, V_vbb_uv_00_hys, NUM_SITES);
//	msLogResultAll( DSIndex++, V_vbb_uv_01_rise, NUM_SITES);
//	msLogResultAll( DSIndex++, V_vbb_uv_01_fall, NUM_SITES);
//	msLogResultAll( DSIndex++, V_vbb_uv_01_hys, NUM_SITES);
//	msLogResultAll( DSIndex++, V_vbb_uv_11_rise, NUM_SITES);
//	msLogResultAll( DSIndex++, V_vbb_uv_11_fall, NUM_SITES);
//	msLogResultAll( DSIndex++, V_vbb_uv_11_hys, NUM_SITES);
//	if fastBin()	return( msSiteStat( MS_ALL ) );
//
//
////     _____   __  _____ _               _        _    _     ____   ___ ___ _____ _____ ___ _  _  ___ ___ 
////    / _ \ \ / / |_   _| |_  _ _ ___ __| |_  ___| |__| |   |__  | / __| __|_   _|_   _|_ _| \| |/ __/ __|
////   | (_) \ V /    | | | ' \| '_/ -_|_-< ' \/ _ \ / _` |_    / /  \__ \ _|  | |   | |  | || .` | (_ \__ \
////    \___/ \_/     |_| |_||_|_| \___/__/_||_\___/_\__,_( )  /_/   |___/___| |_|   |_| |___|_|\_|\___|___/
////                                                      |/                                                
////
//// Measure the Overvoltage Monitor, 000 setting
////
//	tmMap.dft_dmux.b.dmux0_sel = 37;		// Bring out VBB OV signal on nFLT
//	serial.write(tmMap.dft_dmux);
//	serial.run();
//
//	tmMap.analog_cfg.b.asel_vbbovsel = 0;	// 000 setting
//	serial.write(tmMap.analog_cfg);
//	serial.run();
//	lwait(1 MSEC);
//
//	qmsset(QMSB_GP, QMS_100V, QMS_10KHZ );
//
//	sp100set(VBB_SPUD_GP, SP_FVAWG, 72.0, SP_100V, SP_100MA );
//
//	sp100awgselect( VBB_SPUD_GP, "VBB_OV_000_AWG", 1, 1, (sizeof(VBB_OV_000_AWG_Data)/sizeof(double)) , 0 );
//	sp100adcmode( VBB_SPUD_GP, SP_MV_1X, SP_MI_OFF, 1 );
//	qmsadcmode( QMSB_GP, QMS_ADC16 );
//
//	mcurun( VBB_OV_000_SEQ, MCU_NODIGITAL );			
//	
//	namearray( "ov_000_vbb" , NAMEARRAY_QMS_DSP, QMSB_GP, 1 );
//	namearray( "ov_000_thold" , NAMEARRAY_APU12ADC, nFLT_APU22_GP, 1 );
//	lwait(500);
//
//	whereat( "ov_000_thold", 1, 100, 0.5 );
//	groupgetresults( result, NUM_SITES );
//
//	FOR_EACH_SITE( site )
//	{
//		accum[site].start = (int)result[site].value - 1;
//		accum[site].stop = (int)result[site].value;
//	}
//	groupsetaccumulator( accum, NUM_SITES );
//
//	dspaverage( "ov_000_vbb", USE_ACCUM, USE_ACCUM );
//	groupgetresults( V_vbb_ov_000_rise, NUM_SITES );
//
//
//	whereat( "ov_000_thold", 100, 200, 0.5 );
//	groupgetresults( result, NUM_SITES );
//
//	FOR_EACH_SITE( site )
//	{
//		accum[site].start = (int)result[site].value - 1;
//		accum[site].stop = (int)result[site].value;
//	}
//	groupsetaccumulator( accum, NUM_SITES );
//
//	dspaverage( "ov_000_vbb", USE_ACCUM, USE_ACCUM );
//	groupgetresults( V_vbb_ov_000_fall, NUM_SITES );
//	groupgetresults( V_vbb_ov_000_hys, NUM_SITES );
//
//	FOR_EACH_SITE( site )
//	{
//		V_vbb_ov_000_hys[site].value = V_vbb_ov_000_rise[site].value - V_vbb_ov_000_fall[site].value;
//	}
////
//// Measure the Overvoltage Monitor, 001 setting
////
//	tmMap.analog_cfg.b.asel_vbbovsel = 1;	// 001 setting
//	serial.write(tmMap.analog_cfg);
//	serial.run();
//	lwait(1 MSEC);
//
//	sp100set(VBB_SPUD_GP, SP_FVAWG, 67.0, SP_100V, SP_100MA );
//
//	sp100awgselect( VBB_SPUD_GP, "VBB_OV_001_AWG", 1, 1, (sizeof(VBB_OV_001_AWG_Data)/sizeof(double)) , 0 );
//	sp100adcmode( VBB_SPUD_GP, SP_MV_1X, SP_MI_OFF, 1 );
//	qmsadcmode( QMSB_GP, QMS_ADC16 );
//
//	mcurun( VBB_OV_001_SEQ, MCU_NODIGITAL );			
//	
//	namearray( "ov_001_vbb" , NAMEARRAY_QMS_DSP, QMSB_GP, 1 );
//	namearray( "ov_001_thold" , NAMEARRAY_APU12ADC, nFLT_APU22_GP, 1 );
//	lwait(500);
//
//	whereat( "ov_001_thold", 1, 100, 0.5 );
//	groupgetresults( result, NUM_SITES );
//
//	FOR_EACH_SITE( site )
//	{
//		accum[site].start = (int)result[site].value - 1;
//		accum[site].stop = (int)result[site].value;
//	}
//	groupsetaccumulator( accum, NUM_SITES );
//
//	dspaverage( "ov_001_vbb", USE_ACCUM, USE_ACCUM );
//	groupgetresults( V_vbb_ov_001_rise, NUM_SITES );
//
//
//	whereat( "ov_001_thold", 100, 200, 0.5 );
//	groupgetresults( result, NUM_SITES );
//
//	FOR_EACH_SITE( site )
//	{
//		accum[site].start = (int)result[site].value - 1;
//		accum[site].stop = (int)result[site].value;
//	}
//	groupsetaccumulator( accum, NUM_SITES );
//
//	dspaverage( "ov_001_vbb", USE_ACCUM, USE_ACCUM );
//	groupgetresults( V_vbb_ov_001_fall, NUM_SITES );
//	groupgetresults( V_vbb_ov_001_hys, NUM_SITES );
//
//	FOR_EACH_SITE( site )
//	{
//		V_vbb_ov_001_hys[site].value = V_vbb_ov_001_rise[site].value - V_vbb_ov_001_fall[site].value;
//	}
////
//// Measure the Overvoltage Monitor, 010 setting
////
//	tmMap.analog_cfg.b.asel_vbbovsel = 2;	// 010 setting
//	serial.write(tmMap.analog_cfg);
//	serial.run();
//	lwait(1 MSEC);
//
//	sp100set(VBB_SPUD_GP, SP_FVAWG, 62.0, SP_100V, SP_100MA );
//
//	sp100awgselect( VBB_SPUD_GP, "VBB_OV_010_AWG", 1, 1, (sizeof(VBB_OV_010_AWG_Data)/sizeof(double)) , 0 );
//	sp100adcmode( VBB_SPUD_GP, SP_MV_1X, SP_MI_OFF, 1 );
//	qmsadcmode( QMSB_GP, QMS_ADC16 );
//
//	mcurun( VBB_OV_010_SEQ, MCU_NODIGITAL );			
//	
//	namearray( "ov_010_vbb" , NAMEARRAY_QMS_DSP, QMSB_GP, 1 );
//	namearray( "ov_010_thold" , NAMEARRAY_APU12ADC, nFLT_APU22_GP, 1 );
//	lwait(500);
//
//	whereat( "ov_010_thold", 1, 100, 0.5 );
//	groupgetresults( result, NUM_SITES );
//
//	FOR_EACH_SITE( site )
//	{
//		accum[site].start = (int)result[site].value - 1;
//		accum[site].stop = (int)result[site].value;
//	}
//	groupsetaccumulator( accum, NUM_SITES );
//
//	dspaverage( "ov_010_vbb", USE_ACCUM, USE_ACCUM );
//	groupgetresults( V_vbb_ov_010_rise, NUM_SITES );
//
//
//	whereat( "ov_010_thold", 100, 200, 0.5 );
//	groupgetresults( result, NUM_SITES );
//
//	FOR_EACH_SITE( site )
//	{
//		accum[site].start = (int)result[site].value - 1;
//		accum[site].stop = (int)result[site].value;
//	}
//	groupsetaccumulator( accum, NUM_SITES );
//
//	dspaverage( "ov_010_vbb", USE_ACCUM, USE_ACCUM );
//	groupgetresults( V_vbb_ov_010_fall, NUM_SITES );
//	groupgetresults( V_vbb_ov_010_hys, NUM_SITES );
//
//	FOR_EACH_SITE( site )
//	{
//		V_vbb_ov_010_hys[site].value = V_vbb_ov_010_rise[site].value - V_vbb_ov_010_fall[site].value;
//	}
////
//// Measure the Overvoltage Monitor, 011 setting
////
//	tmMap.analog_cfg.b.asel_vbbovsel = 3;	// 011 setting
//	serial.write(tmMap.analog_cfg);
//	serial.run();
//	lwait(1 MSEC);
//
//	sp100set(VBB_SPUD_GP, SP_FVAWG, 57.0, SP_100V, SP_100MA );
//
//	sp100awgselect( VBB_SPUD_GP, "VBB_OV_011_AWG", 1, 1, (sizeof(VBB_OV_011_AWG_Data)/sizeof(double)) , 0 );
//	sp100adcmode( VBB_SPUD_GP, SP_MV_1X, SP_MI_OFF, 1 );
//	qmsadcmode( QMSB_GP, QMS_ADC16 );
//
//	mcurun( VBB_OV_011_SEQ, MCU_NODIGITAL );			
//	
//	namearray( "ov_011_vbb" , NAMEARRAY_QMS_DSP, QMSB_GP, 1 );
//	namearray( "ov_011_thold" , NAMEARRAY_APU12ADC, nFLT_APU22_GP, 1 );
//	lwait(500);
//
//	whereat( "ov_011_thold", 1, 100, 0.5 );
//	groupgetresults( result, NUM_SITES );
//
//	FOR_EACH_SITE( site )
//	{
//		accum[site].start = (int)result[site].value - 1;
//		accum[site].stop = (int)result[site].value;
//	}
//	groupsetaccumulator( accum, NUM_SITES );
//
//	dspaverage( "ov_011_vbb", USE_ACCUM, USE_ACCUM );
//	groupgetresults( V_vbb_ov_011_rise, NUM_SITES );
//
//
//	whereat( "ov_011_thold", 100, 200, 0.5 );
//	groupgetresults( result, NUM_SITES );
//
//	FOR_EACH_SITE( site )
//	{
//		accum[site].start = (int)result[site].value - 1;
//		accum[site].stop = (int)result[site].value;
//	}
//	groupsetaccumulator( accum, NUM_SITES );
//
//	dspaverage( "ov_011_vbb", USE_ACCUM, USE_ACCUM );
//	groupgetresults( V_vbb_ov_011_fall, NUM_SITES );
//	groupgetresults( V_vbb_ov_011_hys, NUM_SITES );
//
//	FOR_EACH_SITE( site )
//	{
//		V_vbb_ov_011_hys[site].value = V_vbb_ov_011_rise[site].value - V_vbb_ov_011_fall[site].value;
//	}
////
//// Measure the Overvoltage Monitor, 100 setting
////
//	tmMap.analog_cfg.b.asel_vbbovsel = 4;	// 100 setting
//	serial.write(tmMap.analog_cfg);
//	serial.run();
//	lwait(1 MSEC);
//
//	sp100set(VBB_SPUD_GP, SP_FVAWG, 52.0, SP_100V, SP_100MA );
//
//	sp100awgselect( VBB_SPUD_GP, "VBB_OV_100_AWG", 1, 1, (sizeof(VBB_OV_100_AWG_Data)/sizeof(double)) , 0 );
//	sp100adcmode( VBB_SPUD_GP, SP_MV_1X, SP_MI_OFF, 1 );
//	qmsadcmode( QMSB_GP, QMS_ADC16 );
//
//	mcurun( VBB_OV_100_SEQ, MCU_NODIGITAL );			
//	
//	namearray( "ov_100_vbb" , NAMEARRAY_QMS_DSP, QMSB_GP, 1 );
//	namearray( "ov_100_thold" , NAMEARRAY_APU12ADC, nFLT_APU22_GP, 1 );
//	lwait(500);
//
//	whereat( "ov_100_thold", 1, 100, 0.5 );
//	groupgetresults( result, NUM_SITES );
//
//	FOR_EACH_SITE( site )
//	{
//		accum[site].start = (int)result[site].value - 1;
//		accum[site].stop = (int)result[site].value;
//	}
//	groupsetaccumulator( accum, NUM_SITES );
//
//	dspaverage( "ov_100_vbb", USE_ACCUM, USE_ACCUM );
//	groupgetresults( V_vbb_ov_100_rise, NUM_SITES );
//
//
//	whereat( "ov_100_thold", 100, 200, 0.5 );
//	groupgetresults( result, NUM_SITES );
//
//	FOR_EACH_SITE( site )
//	{
//		accum[site].start = (int)result[site].value - 1;
//		accum[site].stop = (int)result[site].value;
//	}
//	groupsetaccumulator( accum, NUM_SITES );
//
//	dspaverage( "ov_100_vbb", USE_ACCUM, USE_ACCUM );
//	groupgetresults( V_vbb_ov_100_fall, NUM_SITES );
//	groupgetresults( V_vbb_ov_100_hys, NUM_SITES );
//
//	FOR_EACH_SITE( site )
//	{
//		V_vbb_ov_100_hys[site].value = V_vbb_ov_100_rise[site].value - V_vbb_ov_100_fall[site].value;
//	}
////
//// Measure the Overvoltage Monitor, 101 setting
////
//	tmMap.analog_cfg.b.asel_vbbovsel = 5;	// 101 setting
//	serial.write(tmMap.analog_cfg);
//	serial.run();
//	lwait(1 MSEC);
//
//	sp100set(VBB_SPUD_GP, SP_FVAWG, 47.0, SP_100V, SP_100MA );
//
//	sp100awgselect( VBB_SPUD_GP, "VBB_OV_101_AWG", 1, 1, (sizeof(VBB_OV_101_AWG_Data)/sizeof(double)) , 0 );
//	sp100adcmode( VBB_SPUD_GP, SP_MV_1X, SP_MI_OFF, 1 );
//	qmsadcmode( QMSB_GP, QMS_ADC16 );		
//	
//	mcurun( VBB_OV_101_SEQ, MCU_NODIGITAL );			
//	
//	namearray( "ov_101_vbb" , NAMEARRAY_QMS_DSP, QMSB_GP, 1 );
//	namearray( "ov_101_thold" , NAMEARRAY_APU12ADC, nFLT_APU22_GP, 1 );
//	lwait(500);
//
//	whereat( "ov_101_thold", 1, 100, 0.5 );
//	groupgetresults( result, NUM_SITES );
//
//	FOR_EACH_SITE( site )
//	{
//		accum[site].start = (int)result[site].value - 1;
//		accum[site].stop = (int)result[site].value;
//	}
//	groupsetaccumulator( accum, NUM_SITES );
//
//	dspaverage( "ov_101_vbb", USE_ACCUM, USE_ACCUM );
//	groupgetresults( V_vbb_ov_101_rise, NUM_SITES );
//
//
//	whereat( "ov_101_thold", 100, 200, 0.5 );
//	groupgetresults( result, NUM_SITES );
//
//	FOR_EACH_SITE( site )
//	{
//		accum[site].start = (int)result[site].value - 1;
//		accum[site].stop = (int)result[site].value;
//	}
//	groupsetaccumulator( accum, NUM_SITES );
//
//	dspaverage( "ov_101_vbb", USE_ACCUM, USE_ACCUM );
//	groupgetresults( V_vbb_ov_101_fall, NUM_SITES );
//	groupgetresults( V_vbb_ov_101_hys, NUM_SITES );
//
//	FOR_EACH_SITE( site )
//	{
//		V_vbb_ov_101_hys[site].value = V_vbb_ov_101_rise[site].value - V_vbb_ov_101_fall[site].value;
//	}
////
//// Measure the Overvoltage Monitor, 110 setting
////
//	tmMap.analog_cfg.b.asel_vbbovsel = 6;	// 110 setting
//	serial.write(tmMap.analog_cfg);
//	serial.run();
//	lwait(1 MSEC);
//
//	sp100set(VBB_SPUD_GP, SP_FVAWG, 43.0, SP_100V, SP_100MA );
//
//	sp100awgselect( VBB_SPUD_GP, "VBB_OV_110_AWG", 1, 1, (sizeof(VBB_OV_110_AWG_Data)/sizeof(double)) , 0 );
//	sp100adcmode( VBB_SPUD_GP, SP_MV_1X, SP_MI_OFF, 1 );
//	qmsadcmode( QMSB_GP, QMS_ADC16 );
//
//	mcurun( VBB_OV_110_SEQ, MCU_NODIGITAL );			
//	
//	namearray( "ov_110_vbb" , NAMEARRAY_QMS_DSP, QMSB_GP, 1 );
//	namearray( "ov_110_thold" , NAMEARRAY_APU12ADC, nFLT_APU22_GP, 1 );
//	lwait(500);
//
//	whereat( "ov_110_thold", 1, 100, 0.5 );
//	groupgetresults( result, NUM_SITES );
//
//	FOR_EACH_SITE( site )
//	{
//		accum[site].start = (int)result[site].value - 1;
//		accum[site].stop = (int)result[site].value;
//	}
//	groupsetaccumulator( accum, NUM_SITES );
//
//	dspaverage( "ov_110_vbb", USE_ACCUM, USE_ACCUM );
//	groupgetresults( V_vbb_ov_110_rise, NUM_SITES );
//
//
//	whereat( "ov_110_thold", 100, 200, 0.5 );
//	groupgetresults( result, NUM_SITES );
//
//	FOR_EACH_SITE( site )
//	{
//		accum[site].start = (int)result[site].value - 1;
//		accum[site].stop = (int)result[site].value;
//	}
//	groupsetaccumulator( accum, NUM_SITES );
//
//	dspaverage( "ov_110_vbb", USE_ACCUM, USE_ACCUM );
//	groupgetresults( V_vbb_ov_110_fall, NUM_SITES );
//	groupgetresults( V_vbb_ov_110_hys, NUM_SITES );
//
//	FOR_EACH_SITE( site )
//	{
//		V_vbb_ov_110_hys[site].value = V_vbb_ov_110_rise[site].value - V_vbb_ov_110_fall[site].value;
//	}
////
//// Measure the Overvoltage Monitor, 111 setting
////
//	tmMap.analog_cfg.b.asel_vbbovsel = 7;	// 111 setting
//	serial.write(tmMap.analog_cfg);
//	serial.run();
//	lwait(1 MSEC);
//
//	qmsset(QMSB_GP, QMS_50V, QMS_10KHZ );
//
//	sp100set(VBB_SPUD_GP, SP_FVAWG, 38.0, SP_100V, SP_100MA );
//
//	sp100awgselect( VBB_SPUD_GP, "VBB_OV_111_AWG", 1, 1, (sizeof(VBB_OV_111_AWG_Data)/sizeof(double)) , 0 );
//	sp100adcmode( VBB_SPUD_GP, SP_MV_1X, SP_MI_OFF, 1 );
//	qmsadcmode( QMSB_GP, QMS_ADC16 );
//
//	mcurun( VBB_OV_111_SEQ, MCU_NODIGITAL );			
//	
//	namearray( "ov_111_vbb" , NAMEARRAY_QMS_DSP, QMSB_GP, 1 );
//	namearray( "ov_111_thold" , NAMEARRAY_APU12ADC, nFLT_APU22_GP, 1 );
//	lwait(500);
//
//	whereat( "ov_111_thold", 1, 100, 0.5 );
//	groupgetresults( result, NUM_SITES );
//
//	FOR_EACH_SITE( site )
//	{
//		accum[site].start = (int)result[site].value - 1;
//		accum[site].stop = (int)result[site].value;
//	}
//	groupsetaccumulator( accum, NUM_SITES );
//
//	dspaverage( "ov_111_vbb", USE_ACCUM, USE_ACCUM );
//	groupgetresults( V_vbb_ov_111_rise, NUM_SITES );
//
//	whereat( "ov_111_thold", 100, 200, 0.5 );
//	groupgetresults( result, NUM_SITES );
//
//	FOR_EACH_SITE( site )
//	{
//		accum[site].start = (int)result[site].value - 1;
//		accum[site].stop = (int)result[site].value;
//	}
//	groupsetaccumulator( accum, NUM_SITES );
//
//	dspaverage( "ov_111_vbb", USE_ACCUM, USE_ACCUM );
//	groupgetresults( V_vbb_ov_111_fall, NUM_SITES );
//	groupgetresults( V_vbb_ov_111_hys, NUM_SITES );
//
//	FOR_EACH_SITE( site )
//	{
//		V_vbb_ov_111_hys[site].value = V_vbb_ov_111_rise[site].value - V_vbb_ov_111_fall[site].value;
//	}
////
//// Measure the EEPROM VBB UVLO Threshold
////
//	tmMap.dft_dmux.b.dmux0_sel = 53;		// Bring out VBB EEPROM OK signal on nFLT
//	serial.write(tmMap.dft_dmux);
//	serial.run();
//	lwait(1 MSEC);
//
//	qmsset(QMSB_GP, QMS_50V, QMS_10KHZ );
//
//	sp100setcapload(VBB_SPUD_GP, SP_FVAWG, 17.0, SP_100V, SP_100MA, 5 );
//
//	sp100awgselect( VBB_SPUD_GP, "VBB_EEPROM_AWG", 1, 1, (sizeof(VBB_EEPROM_AWG_Data)/sizeof(double)) , 0 );
//	sp100adcmode( VBB_SPUD_GP, SP_MV_1X, SP_MI_OFF, 1 );
//	qmsadcmode( QMSB_GP, QMS_ADC16 );
//	apu12adcmode( nFLT_APU22_GP, APU12_MV, 1 );
//
//	mcuconnect( MCU_CH0, "GROUP%d", VBB_SPUD_GP);
//	mcuconnect( MCU_CH0, "GROUP%d", QMSB_GP);
//	mcuconnect( MCU_CH0, "GROUP%d", nFLT_APU22_GP);
//	lwait(500);
//
//	mcurun( VBB_EEPROM_SEQ, MCU_NODIGITAL );			
//	
//	namearray( "eeprom_vbb" , NAMEARRAY_QMS_DSP, QMSB_GP, 1 );
//	namearray( "eeprom_thold" , NAMEARRAY_APU12ADC, nFLT_APU22_GP, 1 );
//	lwait(500);
//
//	whereat( "eeprom_thold", 1, 100, 0.5 );
//	groupgetresults( result, NUM_SITES );
//
//	FOR_EACH_SITE( site )
//	{
//		accum[site].start = (int)result[site].value - 1;
//		accum[site].stop = (int)result[site].value;
//	}
//	groupsetaccumulator( accum, NUM_SITES );
//
//	dspaverage( "eeprom_vbb", USE_ACCUM, USE_ACCUM );
//	groupgetresults( V_vbb_eeprom_rise, NUM_SITES );
//
//
//	whereat( "eeprom_thold", 100, 200, 0.5 );
//	groupgetresults( result, NUM_SITES );
//
//	FOR_EACH_SITE( site )
//	{
//		accum[site].start = (int)result[site].value - 1;
//		accum[site].stop = (int)result[site].value;
//	}
//	groupsetaccumulator( accum, NUM_SITES );
//
//	dspaverage( "eeprom_vbb", USE_ACCUM, USE_ACCUM );
//	groupgetresults( V_vbb_eeprom_fall, NUM_SITES );
//	groupgetresults( V_vbb_eeprom_hys, NUM_SITES );
//
//	FOR_EACH_SITE( site )
//	{
//		V_vbb_eeprom_hys[site].value = V_vbb_eeprom_rise[site].value - V_vbb_eeprom_fall[site].value;
//	}
//// Cleanup
//	mcuconnect( MCU_CHLOFF, "GROUP%d",  VBB_SPUD_GP);
//	mcuconnect( MCU_CHLOFF, "GROUP%d", QMSB_GP);
//	mcuconnect( MCU_CHLOFF, "GROUP%d", nFLT_APU22_GP);
//
//	mcumode(MCU_CH0,MCU_CLK,500,MCU_CLKA,MCU_TRIGNORMAL,0);
//
//	sp100adcmode( VBB_SPUD_GP, SP_MV_OFF, SP_MI_OFF, 1 );
//	qmsadcmode( QMSB_GP, QMS_ADC_OFF );
//	apu12adcmode( nFLT_APU22_GP, APU12_ADC_OFF, 1 );
//	qmsset(QMSB_GP, QMS_OFF, QMS_10KHZ );
//	cbitopen(VBB_PIN11_to_NC_or_QMSB_K43);	// Disconnect QMS from VBB
//
//	sp100setcapload(VBB_SPUD_GP, SP_FV, 48.0, SP_100V, SP_100MA, 10 );
//	dpinforce( "PWM", "-", DIG_HI_1p8, DIG_LO , MS_ALL );
//	apu12set(VREF_APU7_GP, APU12_OFF, 2.0, APU12_3p6V, APU12_200MA, APU12_PIN_TO_VI );
//	apu12set(VIN_APU21_GP, APU12_OFF, 5.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//	apu12set(VBIAS_APU16_GP, APU12_OFF, 12.5, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
//	sp100set(VBB_SPUD_GP, SP_OFF, 12.5, SP_100V, SP_100MA );
//	dpinviset( "PWM", DPIN_OFF, DIG_HI_1p8, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on PWM (SCK) 
//	lwait(1 MSEC);
////
//// Log the results
//
//	msLogResultAll( DSIndex++, V_vbb_ov_000_rise, NUM_SITES);
//	msLogResultAll( DSIndex++, V_vbb_ov_000_fall, NUM_SITES);
//	msLogResultAll( DSIndex++, V_vbb_ov_000_hys, NUM_SITES);
//	msLogResultAll( DSIndex++, V_vbb_ov_001_rise, NUM_SITES);
//	msLogResultAll( DSIndex++, V_vbb_ov_001_fall, NUM_SITES);
//	msLogResultAll( DSIndex++, V_vbb_ov_001_hys, NUM_SITES);
//	msLogResultAll( DSIndex++, V_vbb_ov_010_rise, NUM_SITES);
//	msLogResultAll( DSIndex++, V_vbb_ov_010_fall, NUM_SITES);
//	msLogResultAll( DSIndex++, V_vbb_ov_010_hys, NUM_SITES);
//	msLogResultAll( DSIndex++, V_vbb_ov_011_rise, NUM_SITES);
//	msLogResultAll( DSIndex++, V_vbb_ov_011_fall, NUM_SITES);
//	msLogResultAll( DSIndex++, V_vbb_ov_011_hys, NUM_SITES);
//	msLogResultAll( DSIndex++, V_vbb_ov_100_rise, NUM_SITES);
//	msLogResultAll( DSIndex++, V_vbb_ov_100_fall, NUM_SITES); 
//	msLogResultAll( DSIndex++, V_vbb_ov_100_hys, NUM_SITES);
//	msLogResultAll( DSIndex++, V_vbb_ov_101_rise, NUM_SITES);
//	msLogResultAll( DSIndex++, V_vbb_ov_101_fall, NUM_SITES);
//	msLogResultAll( DSIndex++, V_vbb_ov_101_hys, NUM_SITES);
//	msLogResultAll( DSIndex++, V_vbb_ov_110_rise, NUM_SITES);
//	msLogResultAll( DSIndex++, V_vbb_ov_110_fall, NUM_SITES);
//	msLogResultAll( DSIndex++, V_vbb_ov_110_hys, NUM_SITES);
//	msLogResultAll( DSIndex++, V_vbb_ov_111_rise, NUM_SITES);
//	msLogResultAll( DSIndex++, V_vbb_ov_111_fall, NUM_SITES);
//	msLogResultAll( DSIndex++, V_vbb_ov_111_hys, NUM_SITES);
//	if fastBin()	return( msSiteStat( MS_ALL ) );
//
//	FOR_EACH_SITE( site )
//	{ 
//		msLogResult( site, DSIndex, 100*(V_vbb_ov_000_rise[site].value-80)/80);    //log percentage from programmed over voltage target of 80V
//		msLogResult( site, DSIndex+1, 100*(V_vbb_ov_001_rise[site].value-75)/75);  //log percentage from programmed over voltage target of 75V
//		msLogResult( site, DSIndex+2, 100*(V_vbb_ov_010_rise[site].value-70)/70);  //log percentage from programmed over voltage target of 70V
//		msLogResult( site, DSIndex+3, 100*(V_vbb_ov_011_rise[site].value-65)/65);  //log percentage from programmed over voltage target of 65V
//		msLogResult( site, DSIndex+4, 100*(V_vbb_ov_100_rise[site].value-60)/60);  //log percentage from programmed over voltage target of 60V
//		msLogResult( site, DSIndex+5, 100*(V_vbb_ov_101_rise[site].value-55)/55);  //log percentage from programmed over voltage target of 55V
//		msLogResult( site, DSIndex+6, 100*(V_vbb_ov_110_rise[site].value-50)/50);  //log percentage from programmed over voltage target of 50V
//		msLogResult( site, DSIndex+7, 100*(V_vbb_ov_111_rise[site].value-45)/45);  //log percentage from programmed over voltage target of 45V
//	}
//	DSIndex = DSIndex + 8;
//	SetSubTestNumber( SubTestNmbr[DSIndex] );
//	if fastBin()	return( msSiteStat( MS_ALL ) );
//
//	msLogResultAll( DSIndex++, V_vbb_eeprom_rise, NUM_SITES);
//	msLogResultAll( DSIndex++, V_vbb_eeprom_fall, NUM_SITES);
//	msLogResultAll( DSIndex++, V_vbb_eeprom_hys, NUM_SITES);
//	if fastBin()	return( msSiteStat( MS_ALL ) );
//
//
//	cbitopen(VBB_PIN11_to_NC_or_QMSB_K43);	// Disconnect QMS from VBB
//
//// This code in here to skip all the non-working tests from the AA silicon
//	//DSIndex++; DSIndex++; DSIndex++; DSIndex++; DSIndex++; DSIndex++;
//	//DSIndex++; DSIndex++; DSIndex++; DSIndex++; DSIndex++; DSIndex++;
//	//DSIndex++; DSIndex++; DSIndex++; DSIndex++; DSIndex++; DSIndex++;
//	//DSIndex++; DSIndex++; DSIndex++; DSIndex++; DSIndex++; DSIndex++;
//	//DSIndex++; DSIndex++; DSIndex++; DSIndex++; DSIndex++; DSIndex++;
//	//DSIndex++; DSIndex++; DSIndex++; DSIndex++; DSIndex++; DSIndex++;
//
////    ___ _  _ _____ ___ ___ _  _   _   _      ___ ___ ___ _   _ _      _ _____ ___  ___     _   ___   ___    ___  
////   |_ _| \| |_   _| __| _ \ \| | /_\ | |    | _ \ __/ __| | | | |    /_\_   _/ _ \| _ \   | | | \ \ / / |  / _ \ 
////    | || .` | | | | _||   / .` |/ _ \| |__  |   / _| (_ | |_| | |__ / _ \| || (_) |   /_  | |_| |\ V /| |_| (_) |
////   |___|_|\_| |_| |___|_|_\_|\_/_/ \_\____| |_|_\___\___|\___/|____/_/ \_\_| \___/|_|_( )  \___/  \_/ |____\___/ 
////                                                                                      |/                         
////
//// Measure 3.3V regulator UVLO
////
//	cbitopen(	ROSC_to_NC_or_24p9k_K59);			// Disconnect 24.9K resistor from ROSC
//	cbitclose(	ROSC_PIN23_to_NC_or_QMSB_K55,		// Connect QMS to ROSC
//				VREF_to_NC_or_CAP_K8);				// Connect 1uF cap to VREF			
//	gprclosek(VREF_PIN7_APU7_GPK8);
//	lwait(2 MSEC);
//	qmsset(QMSB_GP, QMS_5V, QMS_10KHZ );
//
//	tmMap.init();
//
//	dpinforce( "PWM", "0", DIG_HI_3, DIG_LO );
//	dpinviset( "PWM", DPIN_LOAD, DIG_HI_3, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on PWM (SCK) 
//	if(TM_FGRD_pullup == true) //Change Boolean in Continuity
//	{	
//		dpinforce( "GPBUF", "0", DIG_HI_3, DIG_LO );
//		dpinviset( "GPBUF", DPIN_LOAD, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on GPBUF (SDS)
//	}
//	dpinviset( "ROSC", DPIN_LOAD, 5.0, DPIN_8V, DPIN_8UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );			//Pullup on ROSC 
//	apu12set(VREF_APU7_GP, APU12_FV, 2.5, APU12_3p6V, APU12_200MA, APU12_PIN_TO_VI );						//Overdrive VREF to 2.5V
//
//	sp100set(VBB_SPUD_GP, SP_FV, 48.0, SP_100V, SP_100MA );
//	apu12set(VBIAS_APU16_GP, APU12_FVAWG, 7.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
//	apu12set(VIN_APU21_GP, APU12_FV, 5.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//	dpinforce( "PWM", "1", DIG_HI_3, DIG_LO );
//	dpinforce( "GPBUF", "1", DIG_HI_3, DIG_LO );
//	lwait(500);
//
//	Test_Mode_Unlock();
//	tmMap.gpio_out_en.b.io_out_en = 0;				//disable open drain driver on FGRD and nFLT
//	serial.write(tmMap.gpio_out_en);
//	serial.run();
//
//	tmMap.pin_ctrl.b.nflt_pup = 0;				// disable nFLT pullup
//	tmMap.pin_ctrl.b.nbrake_pup = 0;			// disable SENN pullup
//	tmMap.pin_ctrl.b.fgrd_pup = 0;				// disable FGRD pullup
//	serial.write(tmMap.pin_ctrl);
//	serial.run();
//
//	serial.read(tmMap.pin_ctrl);
//	serial.run();
//	serial.dequeue(temp_read_result);
//
//	tmMap.analog_test2.b.od_en_rosc_pin = 1;	// Enable open drain connection on ROSC
//	serial.write(tmMap.analog_test2);
//	serial.run();
//
//	serial.read(tmMap.analog_test2);
//	serial.run();
//	serial.dequeue(temp_read_result);
//
//	tmMap.clock_cfg.b.rmod = 1;					// Enable the internal oscillator
//	tmMap.clock_cfg.b.rmod_control = 1;
//	serial.write(tmMap.clock_cfg);
//	serial.run();
//
//	serial.read(tmMap.clock_cfg);
//	serial.run();
//	serial.dequeue(temp_read_result);
//
//	tmMap.analog_test2.b.od_en_rosc_pin = 1;	// Enable open drain connection on ROSC
//	tmMap.analog_test2.b.sply_en_brake = 1;		// Enable SENN pin use as supply for internal regulators, set to 7.5V
//	tmMap.analog_test2.b.en_brake = 1;			// Enable test mode input on BRAKE pin
//	serial.write(tmMap.analog_test2);
//	serial.run();
//
//	serial.read(tmMap.analog_test2);
//	serial.run();
//	serial.dequeue(temp_read_result);
//
////	tmMap.dft_ctrl0.b.amux0_en = 1;				// Enable AMUX0 connection to nFLT
//	tmMap.dft_ctrl0.b.amux_en = 1;				// Enable AMUX0 connection to nFLT
//	serial.write(tmMap.dft_ctrl0);
//	serial.run();
//
//	serial.read(tmMap.dft_ctrl0);
//	serial.run();
//	serial.dequeue(temp_read_result);
//
//	tmMap.analog_test1.b.asel_v3p3 = 1;			// Enable 3.3V UVLO testing	
//	serial.write(tmMap.analog_test1);
//	serial.run();
//
//	serial.read(tmMap.analog_test1);
//	serial.run();
//	serial.dequeue(temp_read_result);
//
//	apu12set(SENN_APU20_GP, APU12_FV, 8, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );	// Block POR logic   //JV: Increased to 8V to keep part in TM
//	apu12set(VBIAS_APU16_GP, APU12_FVAWG, 5.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
//	lwait(2 MSEC);
//	apu12set(VBIAS_APU16_GP, APU12_FVAWG, 2.5, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
//	apu12set(nFLT_APU22_GP, APU12_FI, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//
//	apu12awgselect( VBIAS_APU16_GP, "VREG_THOLD_AWG", 1, (sizeof(VREG_THOLD_AWG_Data)/sizeof(double)), 0 );
//	apu12adcmode( nFLT_APU22_GP, APU12_MV, 1 );
//	qmsadcmode( QMSB_GP, QMS_ADC16 );
//
//	mcumode(MCU_CH0, MCU_CLK, 5000, MCU_CLKA, MCU_TRIGNORMAL, 0.0 );
//
//	mcuconnect( MCU_CH0, "GROUP%d", VBIAS_APU16_GP);
//	mcuconnect( MCU_CH0, "GROUP%d", nFLT_APU22_GP);
//	mcuconnect( MCU_CH0, "GROUP%d", QMSB_GP);
//	lwait(500);
//
//	mcurun( VREG_THOLD_SEQ, MCU_NODIGITAL );			
//	
//	namearray( "vreg3p3_thold" , NAMEARRAY_QMS_DSP, QMSB_GP, 1 );
//	namearray( "vreg3p3_actual" , NAMEARRAY_APUADC, nFLT_APU22_GP, 1 );
//	lwait(500);
//
//	dspwhereat( "vreg3p3_thold", 1, 125, 1.0 );
//	groupgetresults( result, NUM_SITES );
//
//	FOR_EACH_SITE( site )
//	{
//		accum[site].start = (int)result[site].value - 1;
//		accum[site].stop = (int)result[site].value;
//	}
//	groupsetaccumulator( accum, NUM_SITES );
//
//	average( "vreg3p3_actual", USE_ACCUM, USE_ACCUM );
//	groupgetresults( V_vreg3p3v_rise, NUM_SITES );
//
//	dspwhereat( "vreg3p3_thold", 125, 250, 1.0 );
//	groupgetresults( result, NUM_SITES );
//
//	FOR_EACH_SITE( site )
//	{
//		accum[site].start = (int)result[site].value - 1;
//		accum[site].stop = (int)result[site].value;
//	}
//	groupsetaccumulator( accum, NUM_SITES );
//
//	average( "vreg3p3_actual", USE_ACCUM, USE_ACCUM );
//	groupgetresults( V_vreg3p3v_fall, NUM_SITES );
//	groupgetresults( V_vreg3p3v_hys, NUM_SITES );
//
//	FOR_EACH_SITE( site )
//	{
//		V_vreg3p3v_hys[site].value = (V_vreg3p3v_rise[site].value - V_vreg3p3v_fall[site].value)*1000;
//	}
//// Cleanup
//	mcumode(MCU_CH0, MCU_CLK, 500, MCU_CLKA, MCU_TRIGNORMAL, 0.0 );
//	mclkchannel( MCLK_CHLOFF, "GROUP%d",  VBIAS_APU16_GP);
//	mclkchannel( MCLK_CHLOFF, "GROUP%d",  nFLT_APU22_GP);
//	mcuconnect( MCLK_CHLOFF, "GROUP%d", QMSB_GP);
//	apu12adcmode( nFLT_APU22_GP, APU12_ADC_OFF, 1 );
//	qmsadcmode( QMSB_GP, QMS_ADC_OFF );
//	apu12set(VBIAS_APU16_GP, APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
//	qmsset(QMSB_GP, QMS_OFF, QMS_10KHZ );
//
//	sp100setcapload(VBB_SPUD_GP, SP_FV, 48.0, SP_100V, SP_100MA, 10 );
//
//	dpinforce( "PWM", "-", DIG_HI_1p8, DIG_LO , MS_ALL );
//	dpinviset( "PWM", DPIN_OFF, DIG_HI_1p8, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on PWM (SCK) 
//
//	apu12set(nFLT_APU22_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//
//	dpinforce( "PWM", "-", DIG_HI_1p8, DIG_LO , MS_ALL );
//	apu12set(VREF_APU7_GP, APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );	// Force VREF=1.8V
//	apu12set(SENN_APU20_GP, APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );	// Block POR logic
//	apu12set(VIN_APU21_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//	apu12set(VBIAS_APU16_GP, APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
//	sp100set(VBB_SPUD_GP, SP_OFF, 0.0, SP_100V, SP_100MA );
//	dpinviset( "PWM", DPIN_OFF, DIG_HI_1p8, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on PWM (SCK) 
//
//// Log the results
//	msLogResultAll( DSIndex++, V_vreg3p3v_rise, NUM_SITES);
//	msLogResultAll( DSIndex++, V_vreg3p3v_fall, NUM_SITES);
//	msLogResultAll( DSIndex++, V_vreg3p3v_hys, NUM_SITES);
//	if fastBin()	return( msSiteStat( MS_ALL ) );
//
////
//// Measure the 5V regulator UVLO
////
//	qmsset(QMSB_GP, QMS_5V, QMS_10KHZ );
//
//	tmMap.init();
//
//	dpinforce( "PWM", "0", DIG_HI_3, DIG_LO );
//	dpinviset( "PWM", DPIN_LOAD, DIG_HI_3, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on PWM (SCK) 
//	if(TM_FGRD_pullup == true) //Change Boolean in Continuity
//	{	
//		dpinforce( "GPBUF", "0", DIG_HI_3, DIG_LO );
//		dpinviset( "GPBUF", DPIN_LOAD, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on GPBUF (SDS)
//	}
//	dpinviset( "ROSC", DPIN_LOAD, 5.0, DPIN_8V, DPIN_8UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );			//Pullup on ROSC 
//	apu12set(VREF_APU7_GP, APU12_FV, 2., APU12_3p6V, APU12_200MA, APU12_PIN_TO_VI );						//Overdrive VREF to 2.0V
//
//	sp100set(VBB_SPUD_GP, SP_FV, 48.0, SP_100V, SP_100MA );
//	apu12set(VBIAS_APU16_GP, APU12_FVAWG, 7.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
//	apu12set(VIN_APU21_GP, APU12_FV, 5.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//	dpinforce( "PWM", "1", DIG_HI_3, DIG_LO );
//	dpinforce( "GPBUF", "1", DIG_HI_3, DIG_LO );
//	lwait(500);
//
//	Test_Mode_Unlock();
//	tmMap.gpio_out_en.b.io_out_en = 0;				//disable open drain driver on FGRD and nFLT
//	serial.write(tmMap.gpio_out_en);
//	serial.run();
//
//	tmMap.pin_ctrl.b.nflt_pup = 0;				// Disable nFLT pullup
//	tmMap.pin_ctrl.b.nbrake_pup = 0;			// Disable SENN pullup
//	tmMap.pin_ctrl.b.fgrd_pup = 0;				// disable FGRD pullup
//	serial.write(tmMap.pin_ctrl);
//	serial.run();
//
//	tmMap.analog_test2.b.od_en_rosc_pin = 1;	// Enable open drain connection on ROSC
//	serial.write(tmMap.analog_test2);
//	serial.run();
//
//	tmMap.clock_cfg.b.rmod = 1;					// Enable the internal oscillator
//	tmMap.clock_cfg.b.rmod_control = 1;
//	serial.write(tmMap.clock_cfg);
//	serial.run();
//
//	tmMap.analog_test2.b.od_en_rosc_pin = 1;	// Enable open drain connection on ROSC
//	tmMap.analog_test2.b.sply_en_brake = 1;		// Enable SENN pin use as supply for internal regulators, set to 7.5V
//	tmMap.analog_test2.b.en_brake = 1;			// Enable test mode input on BRAKE pin
//	serial.write(tmMap.analog_test2);
//	serial.run();
//
////	tmMap.dft_ctrl0.b.amux0_en = 1;				// Enable AMUX0 connection to nFLT
//	tmMap.dft_ctrl0.b.amux_en = 1;				// Enable AMUX0 connection to nFLT
//	serial.write(tmMap.dft_ctrl0);
//	serial.run();
//	
//	tmMap.analog_test1.b.asel_5v = 1;			// Enable 5V UVLO testing			
//	serial.write(tmMap.analog_test1);
//	serial.run();
//
//	apu12set(SENN_APU20_GP, APU12_FV, 8, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );	// Block POR logic   //JV: Increased to 8V to keep part in TM
//	apu12set(VBIAS_APU16_GP, APU12_FVAWG, 5.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
//	lwait(2 MSEC);
//	apu12set(VBIAS_APU16_GP, APU12_FVAWG, 2.5, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
//	apu12set(nFLT_APU22_GP, APU12_FI, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//
//	apu12awgselect( VBIAS_APU16_GP, "VREG_THOLD_AWG", 1, (sizeof(VREG_THOLD_AWG_Data)/sizeof(double)), 0 );
//	apu12adcmode( nFLT_APU22_GP, APU12_MV, 1 );
//	qmsadcmode( QMSB_GP, QMS_ADC16 );
//
//	mcumode(MCU_CH0, MCU_CLK, 5000, MCU_CLKA, MCU_TRIGNORMAL, 0.0 );
//
//	mcuconnect( MCU_CH0, "GROUP%d", VBIAS_APU16_GP);
//	mcuconnect( MCU_CH0, "GROUP%d", nFLT_APU22_GP);
//	mcuconnect( MCU_CH0, "GROUP%d", QMSB_GP);
//	lwait(500);
//
//	mcurun( VREG_THOLD_SEQ, MCU_NODIGITAL );		
//	
//	namearray( "vreg5_thold" , NAMEARRAY_QMS_DSP, QMSB_GP, 1 );
//	namearray( "vreg5_actual" , NAMEARRAY_APUADC, nFLT_APU22_GP, 1 );
//	lwait(500);
//
//	dspwhereat( "vreg5_thold", 1, 125, 1.0 );
//	groupgetresults( result, NUM_SITES );
//
//	FOR_EACH_SITE( site )
//	{
//		accum[site].start = (int)result[site].value - 1;
//		accum[site].stop = (int)result[site].value;
//	}
//	groupsetaccumulator( accum, NUM_SITES );
//
//	average( "vreg5_actual", USE_ACCUM, USE_ACCUM );
//	groupgetresults( V_vreg5v_rise, NUM_SITES );
//
//	dspwhereat( "vreg5_thold", 125, 250, 1.0 );
//	groupgetresults( result, NUM_SITES );
//
//	FOR_EACH_SITE( site )
//	{
//		accum[site].start = (int)result[site].value - 1;
//		accum[site].stop = (int)result[site].value;
//	}
//	groupsetaccumulator( accum, NUM_SITES );
//
//	average( "vreg5_actual", USE_ACCUM, USE_ACCUM );
//	groupgetresults( V_vreg5v_fall, NUM_SITES );
//	groupgetresults( V_vreg5v_hys, NUM_SITES );
//
//	FOR_EACH_SITE( site )
//	{
//		V_vreg5v_hys[site].value = (V_vreg5v_rise[site].value - V_vreg5v_fall[site].value)*1000;
//	}
//// Cleanup
//	mcumode(MCU_CH0, MCU_CLK, 500, MCU_CLKA, MCU_TRIGNORMAL, 0.0 );
//	mclkchannel( MCLK_CHLOFF, "GROUP%d",  VBIAS_APU16_GP);
//	mclkchannel( MCLK_CHLOFF, "GROUP%d",  nFLT_APU22_GP);
//	mcuconnect( MCLK_CHLOFF, "GROUP%d", QMSB_GP);
//	apu12adcmode( nFLT_APU22_GP, APU12_ADC_OFF, 1 );
//	qmsadcmode( QMSB_GP, QMS_ADC_OFF );
//	apu12set(VBIAS_APU16_GP, APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
//	qmsset(QMSB_GP, QMS_OFF, QMS_10KHZ );
//
//	sp100setcapload(VBB_SPUD_GP, SP_FV, 48.0, SP_100V, SP_100MA, 10 );
//
//	dpinforce( "PWM", "-", DIG_HI_1p8, DIG_LO , MS_ALL );
//	dpinviset( "PWM", DPIN_OFF, DIG_HI_1p8, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on PWM (SCK) 
//
//	apu12set(nFLT_APU22_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//
//	dpinforce( "PWM", "-", DIG_HI_1p8, DIG_LO , MS_ALL );
//	apu12set(VREF_APU7_GP, APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );	// Force VREF=1.8V
//	apu12set(SENN_APU20_GP, APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );	// Block POR logic
//	apu12set(VIN_APU21_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//	apu12set(VBIAS_APU16_GP, APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
//	sp100set(VBB_SPUD_GP, SP_OFF, 0.0, SP_100V, SP_100MA );
//	dpinviset( "PWM", DPIN_OFF, DIG_HI_1p8, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on PWM (SCK) 
//
//// Log the results
//	msLogResultAll( DSIndex++, V_vreg5v_rise, NUM_SITES);
//	msLogResultAll( DSIndex++, V_vreg5v_fall, NUM_SITES);
//	msLogResultAll( DSIndex++, V_vreg5v_hys, NUM_SITES);
//	if fastBin()	return( msSiteStat( MS_ALL ) );
//
////
//// Measure the 3.3V PLL regulator UVLO
////
//	qmsset(QMSB_GP, QMS_5V, QMS_10KHZ );
//
//	tmMap.init();
//
//	dpinforce( "PWM", "0", DIG_HI_3, DIG_LO );
//	dpinviset( "PWM", DPIN_LOAD, DIG_HI_3, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on PWM (SCK) 
//	if(TM_FGRD_pullup == true) //Change Boolean in Continuity
//	{	
//		dpinforce( "GPBUF", "0", DIG_HI_3, DIG_LO );
//		dpinviset( "GPBUF", DPIN_LOAD, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on GPBUF (SDS)
//	}
//	dpinviset( "ROSC", DPIN_LOAD, 5.0, DPIN_8V, DPIN_8UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );			//Pullup on ROSC 
//	apu12set(VREF_APU7_GP, APU12_FV, 2.5, APU12_3p6V, APU12_200MA, APU12_PIN_TO_VI );						//Overdrive VREF to 2.0V
//
//	sp100set(VBB_SPUD_GP, SP_FV, 48.0, SP_100V, SP_100MA );
//	apu12set(VBIAS_APU16_GP, APU12_FVAWG, 7.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
//	apu12set(VIN_APU21_GP, APU12_FV, 5.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//	dpinforce( "PWM", "1", DIG_HI_3, DIG_LO );
//	dpinforce( "GPBUF", "1", DIG_HI_3, DIG_LO );
//	lwait(500);
//
//	Test_Mode_Unlock();
//	tmMap.gpio_out_en.b.io_out_en = 0;				//disable open drain driver on FGRD and nFLT
//	serial.write(tmMap.gpio_out_en);
//	serial.run();
//
//	tmMap.pin_ctrl.b.nflt_pup = 0;				// Disable nFLT pullup
//	tmMap.pin_ctrl.b.nbrake_pup = 0;			// Disable SENN pullup
//	tmMap.pin_ctrl.b.fgrd_pup = 0;				// disable FGRD pullup
//	serial.write(tmMap.pin_ctrl);
//	serial.run();
//
//	tmMap.analog_test2.b.od_en_rosc_pin = 1;	// Enable open drain connection on ROSC
//	serial.write(tmMap.analog_test2);
//	serial.run();
//
//	tmMap.clock_cfg.b.rmod = 1;					// Enable the internal oscillator
//	tmMap.clock_cfg.b.rmod_control = 1;
//	serial.write(tmMap.clock_cfg);
//	serial.run();
//
//	tmMap.analog_test2.b.od_en_rosc_pin = 1;	// Enable open drain connection on ROSC
//	tmMap.analog_test2.b.sply_en_brake = 1;		// Enable SENN pin use as supply for internal regulators, set to 7.5V
//	tmMap.analog_test2.b.en_brake = 1;			// Enable test mode input on BRAKE pin
//	serial.write(tmMap.analog_test2);
//	serial.run();
//
////	tmMap.dft_ctrl0.b.amux0_en = 1;				// Enable AMUX0 connection to nFLT
//	tmMap.dft_ctrl0.b.amux_en = 1;				// Enable AMUX0 connection to nFLT
//	serial.write(tmMap.dft_ctrl0);
//	serial.run();
//	
//	tmMap.analog_test2.b.asel_vpospll = 1;		// Enable PLL UVLO testing
//	serial.write(tmMap.analog_test2);
//	serial.run();
//
//	apu12set(SENN_APU20_GP, APU12_FV, 8, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );	// Block POR logic   //JV: Increased to 8V to keep part in TM
//	apu12set(VBIAS_APU16_GP, APU12_FVAWG, 5.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
//	lwait(2 MSEC);
//	apu12set(VBIAS_APU16_GP, APU12_FVAWG, 2.5, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
//	apu12set(nFLT_APU22_GP, APU12_FI, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//
//	apu12awgselect( VBIAS_APU16_GP, "VREG_THOLD_AWG", 1, (sizeof(VREG_THOLD_AWG_Data)/sizeof(double)), 0 );
//	apu12adcmode( nFLT_APU22_GP, APU12_MV, 1 );
//	qmsadcmode( QMSB_GP, QMS_ADC16 );
//
//	mcumode(MCU_CH0, MCU_CLK, 5000, MCU_CLKA, MCU_TRIGNORMAL, 0.0 );
//
//	mcuconnect( MCU_CH0, "GROUP%d", VBIAS_APU16_GP);
//	mcuconnect( MCU_CH0, "GROUP%d", nFLT_APU22_GP);
//	mcuconnect( MCU_CH0, "GROUP%d", QMSB_GP);
//	lwait(500);
//
//	mcurun( VREG_THOLD_SEQ, MCU_NODIGITAL );			
//	
//	namearray( "vregpll_thold" , NAMEARRAY_QMS_DSP, QMSB_GP, 1 );
//	namearray( "vregpll_actual" , NAMEARRAY_APUADC, nFLT_APU22_GP, 1 );
//	lwait(500);
//
//	dspwhereat( "vregpll_thold", 1, 125, 1.0 );
//	groupgetresults( result, NUM_SITES );
//
//	FOR_EACH_SITE( site )
//	{
//		accum[site].start = (int)result[site].value - 1;
//		accum[site].stop = (int)result[site].value;
//	}
//	groupsetaccumulator( accum, NUM_SITES );
//
//	average( "vregpll_actual", USE_ACCUM, USE_ACCUM );
//	groupgetresults( V_vregpll_rise, NUM_SITES );
//
//	dspwhereat( "vregpll_thold", 125, 250, 1.0 );
//	groupgetresults( result, NUM_SITES );
//
//	FOR_EACH_SITE( site )
//	{
//		accum[site].start = (int)result[site].value - 1;
//		accum[site].stop = (int)result[site].value;
//	}
//	groupsetaccumulator( accum, NUM_SITES );
//
//	average( "vregpll_actual", USE_ACCUM, USE_ACCUM );
//	groupgetresults( V_vregpll_fall, NUM_SITES );
//	groupgetresults( V_vregpll_hys, NUM_SITES );
//
//	FOR_EACH_SITE( site )
//	{
//		V_vregpll_hys[site].value = (V_vregpll_rise[site].value - V_vregpll_fall[site].value)*1000;
//	}
//// Cleanup
//	mcumode(MCU_CH0, MCU_CLK, 500, MCU_CLKA, MCU_TRIGNORMAL, 0.0 );
//	mclkchannel( MCLK_CHLOFF, "GROUP%d",  VBIAS_APU16_GP);
//	mclkchannel( MCLK_CHLOFF, "GROUP%d",  nFLT_APU22_GP);
//	mcuconnect( MCLK_CHLOFF, "GROUP%d", QMSB_GP);
//	apu12adcmode( nFLT_APU22_GP, APU12_ADC_OFF, 1 );
//	qmsadcmode( QMSB_GP, QMS_ADC_OFF );
//	apu12set(VBIAS_APU16_GP, APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
//	qmsset(QMSB_GP, QMS_OFF, QMS_10KHZ );
//	cbitopen(ROSC_PIN23_to_NC_or_QMSB_K55);	// Disconnect QMS from ROSC
//
//	sp100setcapload(VBB_SPUD_GP, SP_FV, 48.0, SP_100V, SP_100MA, 10 );
//
//	dpinforce( "PWM", "-", DIG_HI_1p8, DIG_LO , MS_ALL );
//	dpinviset( "PWM", DPIN_OFF, DIG_HI_1p8, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on PWM (SCK) 
//
//	apu12set(nFLT_APU22_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//
//	dpinforce( "PWM", "-", DIG_HI_1p8, DIG_LO , MS_ALL );
//	apu12set(VREF_APU7_GP, APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );	// Force VREF=1.8V
//	apu12set(SENN_APU20_GP, APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );	// Block POR logic
//	apu12set(VIN_APU21_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//	apu12set(VBIAS_APU16_GP, APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
//	sp100set(VBB_SPUD_GP, SP_OFF, 0.0, SP_100V, SP_100MA );
//	dpinviset( "PWM", DPIN_OFF, DIG_HI_1p8, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on PWM (SCK) 
//	lwait(1 MSEC);
//
//	gpropenk(VREF_PIN7_APU7_GPK8);
//	cbitopen(VREF_to_NC_or_CAP_K8);					// Connect 1uF cap to VREF
//	gpropenm(nFLT_PIN22_APU22_GPM27);				// Connect APU to nFLT
////
//// Log the results
//	msLogResultAll( DSIndex++, V_vregpll_rise, NUM_SITES);
//	msLogResultAll( DSIndex++, V_vregpll_fall, NUM_SITES);
//	msLogResultAll( DSIndex++, V_vregpll_hys, NUM_SITES);
//	if fastBin()	return( msSiteStat( MS_ALL ) );
//
//
////    _ _____   __  ___ _   _  ___ _  __  ___ ___ ___ _   _ _      _ _____ ___  ___ 
////   / |_  ) \ / / | _ ) | | |/ __| |/ / | _ \ __/ __| | | | |    /_\_   _/ _ \| _ \
////   | |/ / \ V /  | _ \ |_| | (__| ' <  |   / _| (_ | |_| | |__ / _ \| || (_) |   /
////   |_/___| \_/   |___/\___/ \___|_|\_\ |_|_\___\___|\___/|____/_/ \_\_| \___/|_|_\
////                                                                                  
//
////
//// Standard setup
////	
//	cbitclose(	ROSC_to_NC_or_24p9k_K59,
//				VREF_to_NC_or_CAP_K8,
//				nFLT_PIN22_to_NC_or_QMSB_K54);
//	gprclosem(	VBB_PIN11_SPUD_GPM12, 
//				VIN_PIN21_APU21_GPM26);
//	gprclosek(	VBIAS_PIN16_APU16_GPK17,
//				VREF_PIN7_APU7_GPK8 );
//	lwait(2 MSEC);
//
//	qmsset( QMSB_GP, QMS_2V, QMS_10KHZ );
////
//// Measure Vfb actual
////
//	dpinforce( "PWM", "0", DIG_HI_3, DIG_LO );
//	dpinviset( "PWM", DPIN_LOAD, DIG_HI_3, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on PWM (SCK) 
//	if(TM_FGRD_pullup == true) //Change Boolean in Continuity
//	{	
//		dpinforce( "GPBUF", "0", DIG_HI_3, DIG_LO );
//		dpinviset( "GPBUF", DPIN_LOAD, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on GPBUF (SDS)
//	}
//     
//	sp100set(VBB_SPUD_GP, SP_FV, 48.0, SP_100V, SP_100MA );
//	apu12set(VBIAS_APU16_GP, APU12_FVAWG, 13.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
//	apu12set(VIN_APU21_GP, APU12_FV, 5.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//	apu12set(VREF_APU7_GP, APU12_FV, 3.0, APU12_3p6V, APU12_200MA, APU12_PIN_TO_VI );
//	dpinforce( "PWM", "1", DIG_HI_3, DIG_LO );
//	dpinforce( "GPBUF", "1", DIG_HI_3, DIG_LO );
//	lwait(500);
//
//	Test_Mode_Unlock();
//	lwait(500); 
//	tmMap.gpio_out_en.b.io_out_en = 0;				//disable open drain driver on FGRD and nFLT
//	serial.write(tmMap.gpio_out_en);
//	serial.run();
//
//	serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
//	serial.run();
//	serial.dequeue(temp_read_result);
//
//	//serial.read(0x4004);	//should read 0x03330119
//	//serial.run();
//	//serial.dequeue(temp_read_result);	
//
//	tmMap.pin_ctrl.b.nflt_pup = 0;				//disable nFLT pullup
//	tmMap.pin_ctrl.b.nbrake_pup = 0;			//disable SENN pullup
//	tmMap.pin_ctrl.b.fgrd_pup = 0;				//disable FGRD pullup
//	serial.write(tmMap.pin_ctrl);
//	serial.run();
//
//// BA
////
//// This test mode needs to be remapped to ANALOG_TEST2
////	tmMap.trim_cfg1.b.buck_dis_buck_sw = 1;		//disable PWMCOMP
////	serial.write(tmMap.trim_cfg1);
////	serial.run();
//
//	tmMap.system_ctrl.b.cpu_en = 0;				// disable CPU
//	serial.write(tmMap.system_ctrl);
//	serial.run();
//
////	tmMap.dft_ctrl0.b.cpu_en = 0;				//disable CPU
////	tmMap.dft_ctrl0.b.amux0_en = 1;				//enable AMUX0 to nFLT
//	tmMap.dft_ctrl0.b.amux_en = 1;				// Enable AMUX0 connection to nFLT
//	serial.write(tmMap.dft_ctrl0);
//	serial.run(); 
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
//	//tmMap.dft_ctrl0.b.cpu_en = 0;				//disable CPU
//	//tmMap.dft_ctrl0.b.amux0_en = 1;			//enable AMUX0 to nFLT
//	//serial.write(tmMap.dft_ctrl0);
//	//serial.run();
//
//	tmMap.analog_test0.b.buck_amux_sel = 3;		//connect VFB to AMUX0, Buck Amux
//	serial.write(tmMap.analog_test0);
//	serial.run();
//
//	tmMap.analog_test2.b.buck_rst_int = 0;		//release the VRES2 node
//	tmMap.analog_test2.b.buck_en = 1;			//enable AMUX testmodes for buck
//	serial.write(tmMap.analog_test2);
//	serial.run();
//
//	serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
//	serial.run();
//	serial.dequeue(temp_read_result);
//
//	lwait(5 MSEC);
//
//	qmsmv( QMSB_GP, QMS_PREC, 40, 13.0 );		// Measure VFB voltage on nFLT pin
//	groupgetresults( V_buck_vfb, NUM_SITES );
//// Cleanup
//	tmMap.analog_test0.b.buck_amux_sel = 0;		//reset the Buck test mode mux
//	serial.write(tmMap.analog_test0);
//	serial.run();
//
//	tmMap.analog_test2.b.buck_en_servo = 0;		//reset AMUX testmodes for buck servo
//	serial.write(tmMap.analog_test2);
//	serial.run();
////
//// Measure Buck OCP trip point
////
//	tmMap.analog_test2.b.buck_en = 1;			//enable AMUX testmodes for buck
//	serial.write(tmMap.analog_test2);
//	serial.run();
//
//	tmMap.analog_test0.b.buck_amux_sel = 8;		//connect OCPDONE to AMUX0, Buck Amux Bit 3
//	serial.write(tmMap.analog_test0);
//	serial.run();
//
////	tmMap.dft_ctrl0.b.amux0_en = 1;				//enable AMUX0 to nFLT
//	tmMap.dft_ctrl0.b.amux_en = 1;				//enable AMUX0 to nFLT
//	serial.write(tmMap.dft_ctrl0);
//	serial.run();
//
//	apu12awgselect( VBIAS_APU16_GP, "VFB_OCP_AWG", 1, (sizeof(VFB_OCP_AWG_Data)/sizeof(double)), 0 );
//	qmsadcmode( QMSB_GP, QMS_ADC16 );
//
//	mcumode(MCU_CH0, MCU_CLK, 5000, MCU_CLKA, MCU_TRIGNORMAL, 0.0 );
//
//	mcuconnect( MCU_CH0, "GROUP%d", VBIAS_APU16_GP);
//	mcuconnect( MCU_CH0, "GROUP%d", QMSB_GP);
//	lwait(500);
//
//	mcurun( VFB_OCP_SEQ, MCU_NODIGITAL );			
//	
//	namearray( "vfb_ocp_thold" , NAMEARRAY_QMS_DSP, QMSB_GP, 1 );
//	lwait(500);
//
//	dspwhereat( "vfb_ocp_thold", 1, 150, 1.0 );
//	groupgetresults( V_buck_ocp_thold, NUM_SITES );
//
//	FOR_EACH_SITE( site )
//	{
//		V_buck_ocp_thold[site].value = VFB_OCP_AWG_Data[(int)V_buck_ocp_thold[site].value];
//	}
////
//// Re-enable the PWMCOMP
////
//// BA
////
//// This test mode needs to be remapped to ANALOG_TEST2
////	tmMap.trim_cfg1.b.buck_dis_buck_sw = 0;		//Enable PWMCOMP
////	serial.write(tmMap.trim_cfg1);
////	serial.run();
//// Cleanup
//	mcumode(MCU_CH0, MCU_CLK, 500, MCU_CLKA, MCU_TRIGNORMAL, 0.0 );
//	mclkchannel( MCLK_CHLOFF, "GROUP%d",  VBIAS_APU16_GP);
//	mcuconnect( MCLK_CHLOFF, "GROUP%d", QMSB_GP);
//	qmsadcmode( QMSB_GP, QMS_ADC_OFF );
////
//// Measure Vfb Integrator voltage
////
//	qmsset( QMSB_GP, QMS_0p5V, QMS_10KHZ );
//	dspfreedata_all();	
//
//	dpinforce( "PWM", "0", DIG_HI_3, DIG_LO );
//	dpinviset( "PWM", DPIN_LOAD, DIG_HI_3, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on PWM (SCK) 
//	if(TM_FGRD_pullup == true) //Change Boolean in Continuity
//	{	
//		dpinforce( "GPBUF", "0", DIG_HI_3, DIG_LO );
//		dpinviset( "GPBUF", DPIN_LOAD, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on GPBUF (SDS)
//	}
//     
//	sp100set(VBB_SPUD_GP, SP_FV, 48.0, SP_100V, SP_100MA );
//	apu12set(VBIAS_APU16_GP, APU12_FVAWG, 13.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
//	apu12set(VIN_APU21_GP, APU12_FV, 5.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//	apu12set(VREF_APU7_GP, APU12_FV, 2.0, APU12_3p6V, APU12_200MA, APU12_PIN_TO_VI );
//	dpinforce( "PWM", "1", DIG_HI_3, DIG_LO );
//	dpinforce( "GPBUF", "1", DIG_HI_3, DIG_LO );
//	lwait(500);
//
//	Test_Mode_Unlock();
//	lwait(1 MSEC);
//	tmMap.gpio_out_en.b.io_out_en = 0;				//disable open drain driver on FGRD and nFLT
//	serial.write(tmMap.gpio_out_en);
//	serial.run();
//
//	serial.read(tmMap.hw_password_ctrl); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
//	serial.run();
//	serial.dequeue(temp_read_result);
//	lwait(500);
//
//	if(temperature == COLD) lwait(1000 MSEC); //needs longer wait time at cold 
//
//	tmMap.pin_ctrl.b.nflt_pup = 0;				//disable nFLT pullup
//	tmMap.pin_ctrl.b.nbrake_pup = 0;			//disable SENN pullup
//	tmMap.pin_ctrl.b.fgrd_pup = 0;				//disable FGRD pullup
//	serial.write(tmMap.pin_ctrl);
//	serial.run();
//	lwait(500);
//
//// BA
////
//// This test mode needs to be remapped to ANALOG_TEST2
////	tmMap.trim_cfg1.b.buck_dis_buck_sw = 1;		//disable PWMCOMP
////	serial.write(tmMap.trim_cfg1);
////	serial.run();
//
//	tmMap.analog_test2.b.buck_rst_int = 1;		//pull the VRES2 node down
//	tmMap.analog_test2.b.buck_en = 1;			//enable AMUX testmodes for buck
//	serial.write(tmMap.analog_test2);
//	serial.run();
//
//	tmMap.analog_test0.b.buck_amux_sel = 2;		//connect VFB integrator to AMUX0, Buck Amux Bit 1
//	serial.write(tmMap.analog_test0);
//	serial.run();
//
////	tmMap.dft_ctrl0.b.amux0_en = 1;				//enable AMUX0 to nFLT
//	tmMap.dft_ctrl0.b.amux_en = 1;				//enable AMUX0 to nFLT
//	serial.write(tmMap.dft_ctrl0);
//	serial.run();
//
//	serial.read(tmMap.hw_password_ctrl); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
//	serial.run();
//	serial.dequeue(temp_read_result);
//
//	if(temperature == COLD) lwait(1000 MSEC); //needs longer wait time at cold 
//	else lwait(10 MSEC); //used to be 1MS, but changed to 10MS to hopefully avoid occasional issues that we see
// 
//	qmsmv( QMSB_GP, QMS_PREC, 40, 13.0 );	// Measure VFB integrator voltage on nFLT pin
//	groupgetresults( V_buck_vfb_integ, NUM_SITES );
//	msScaleDataAll( 1e3, V_buck_vfb_integ, NUM_SITES );	// Switch to mV
//
//	dpinforce( "PWM", "-", DIG_HI_1p8, DIG_LO );
//	dpinviset( "PWM", DPIN_OFF, DIG_HI_1p8, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on PWM (SCK) 
//
//	apu12set(nFLT_APU22_GP, APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
//	apu12set(VREF_APU7_GP, APU12_OFF, 0.0, APU12_3p6V, APU12_200MA, APU12_PIN_TO_VI );
//	apu12set(VIN_APU21_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//	apu12set(VBIAS_APU16_GP, APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
//	sp100set(VBB_SPUD_GP, SP_OFF, 0.0, SP_100V, SP_100MA );
//	lwait(1 MSEC);
//
//	cbitopen(	ROSC_to_NC_or_24p9k_K59,
//				VREF_to_NC_or_CAP_K8,
//				VBB_PIN11_to_NC_or_QMSB_K43);
//	gpropenm(	VBB_PIN11_SPUD_GPM12, 
//				VIN_PIN21_APU21_GPM26, 
//				nFLT_PIN22_APU22_GPM27,
//				SENN_PIN20_APU20_GPM25);
//	gpropenk(	VBIAS_PIN16_APU16_GPK17,
//				VREF_PIN7_APU7_GPK8 );
////
//// Log the results
//	msLogResultAll( DSIndex++, V_buck_vfb, NUM_SITES);
//	msLogResultAll( DSIndex++, V_buck_ocp_thold, NUM_SITES);
//	msLogResultAll( DSIndex++, V_buck_vfb_integ, NUM_SITES);
//	if fastBin()	return( msSiteStat( MS_ALL ) );
//
//
//
//
////NEED TO ADD MIN ON TIME. TRY DRIVING VBIAS HIGH TO TRICK DEVICE INTO MIN DUTY CYCLE. NOTE: IF VBIAS GOES TOO HIGH THE OUTPUT WILL TURN OFF
//
//
//
//
////     ___ _    ___  ___ ___ ___      _    ___   ___  ___   ___ _   _  ___ _  __
////    / __| |  / _ \/ __| __|   \ ___| |  / _ \ / _ \| _ \ | _ ) | | |/ __| |/ /
////   | (__| |_| (_) \__ \ _|| |) |___| |_| (_) | (_) |  _/ | _ \ |_| | (__| ' < 
////    \___|____\___/|___/___|___/    |____\___/ \___/|_|   |___/\___/ \___|_|\_\
////                                                                              
//if(0)
//{
////JV TODO: BLEED CAP AND INDUCTOR 
//	gprclosem(	VBB_PIN11_SPUD_GPM12, 
//				VIN_PIN21_APU21_GPM26 );
//	gprclosek(	VBIAS_PIN16_APU16_GPK17 );
//	cbitclose(	VBIAS_SW_NC_OR_L_CIRCUIT_K36,
//				VREF_to_NC_or_CAP_K8,
//				VBB_to_NC_or_CAP_K0,
//				ROSC_to_NC_or_24p9k_K59 );
//
//	//Make sure full resistor divider is enabled
//	cbitopen(	BUFF_27p4kOhm_Open_or_Short_K6,
//				BUFF_17p8Ohm_Open_or_Short_K7 );
//
//	//Set on SW comparator reference
//	apu12set(SW_APU19_GP, APU12_FV, 2.5, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
//
//	//Turn on device to start buck reg switching
//	sp100setcapload(VBB_SPUD_GP, SP_FV, 48.0, SP_100V, SP_500MA , 0.7 );
//	apu12set(VIN_APU21_GP, APU12_FV, 5.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
//	
//	lwait(50 MSEC);  //The frequency takes some time to settle out. Need to see how much wait is actually needed
//	
//
//	//This debug code is to make sure this still works. Make same changes to code below then delete debug code
//			apu12set(VBIAS_APU16_GP, APU12_FI, -15, APU12_30V, APU12_100MA, APU12_PIN_TO_VI ); //set load
//
//			qtmumode( QTMU_GP, QTMU_TIMER, QTMU_ARMOUTOFF );
//			dpinrcvset("SW", DPIN_RCV_IO, 1.5, 1, MS_ALL );	
//			qtmustart(QTMU_GP, "SW", QTMU_RCVH, QTMU_NEG, 0, 0, 0.0 );
//			qtmustop(QTMU_GP, "SW", QTMU_RCVH, QTMU_NEG, 1, 0, 0.0 ); 
//			
//			qtmuarm( QTMU_GP, "AUTO", 20, QTMU_EDGE, QTMU_POS ); 
//			lwait(5 MSEC);
//			qtmumt( QTMU_GP, QTMU_READFREQ, 400 );
//			groupgetresults(buck_freq, NUM_SITES); //results in kHz
//	//End debug code
//
//
//	//This code is for when the debug code above is made to work again
//	//for(i=0 i<2; i++) //Loop through VBB = 48V and 90V
//	//{
//	//	for(j=0 j<2; j++) //Loop through VBIAS current load of 15mA and 50mA
//	//	{
//	//		if(i==1) //Change VBB to 90V
//	//			sp100setcapload(VBB_SPUD_GP, SP_FV, 90.0, SP_100V, SP_500MA , 0.7 );
//	//		if(j==0)
//	//			apu12set(VBIAS_APU16_GP, APU12_FI, -15, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
//	//		if(j==1)
//	//			apu12set(VBIAS_APU16_GP, APU12_FI, -50, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
//	//		
//	//		lwait(10 MSEC); //Not sure how long of a wait is really needed
//
//	//		qtmumode( QTMU_GP, QTMU_TIMER, QTMU_ARMOUTOFF );
//	//		dpinrcvset("SW", DPIN_RCV_IO, 1.5, 1, MS_ALL );	
//	//		qtmustart(QTMU_GP, "SW", QTMU_RCVH, QTMU_NEG, 0, 0, 0.0 );
//	//		qtmustop(QTMU_GP, "SW", QTMU_RCVH, QTMU_NEG, 1, 0, 0.0 ); 
//	//		
//	//		qtmuarm( QTMU_GP, "AUTO", 20, QTMU_EDGE, QTMU_POS ); 
//	//		lwait(5 MSEC);
//	//		qtmumt( QTMU_GP, QTMU_READFREQ, 400 );
//	//		groupgetresults(buck_freq, NUM_SITES); //results in kHz
//
//	//		msLogResultAll( DSIndex++, buck_freq );			//Log buck frequency
//	//		if(fastBin()) return( msSiteStat( MS_ALL ) );	//Check every log so 90V is not tested when 48V test fails
//	//	}
//	//}
//
//	
//
//
//	//Power down and clean up 
////JV TODO: BLEED CAP AND INDUCTOR
//	apu12set(VBIAS_APU16_GP, APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
//	sp100setcapload(VBB_SPUD_GP, SP_FV, 2.0, SP_100V, SP_500MA , 0.7 );
//	apu12set(VIN_APU21_GP, APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
//	sp100setcapload(VBB_SPUD_GP, SP_FV, 0.0, SP_100V, SP_500MA , 0.7 );
//	sp100set(VBB_SPUD_GP, SP_OFF, 0.0, SP_100V, SP_500MA );
//	lwait(1 MSEC);
//
//	gpropenm(	VBB_PIN11_SPUD_GPM12, 
//				VIN_PIN21_APU21_GPM26);
//	gpropenk(	VBIAS_PIN16_APU16_GPK17 );
//	cbitopen(	VBIAS_SW_NC_OR_L_CIRCUIT_K36,
//				VREF_to_NC_or_CAP_K8,
//				VBB_to_NC_or_CAP_K0,
//				ROSC_to_NC_or_24p9k_K59);
//}
//else 
//{
//	DSIndex = DSIndex + 4;
//	SetSubTestNumber( SubTestNmbr[DSIndex] );
//}

	CPP_TT_LOGGING(1, 0, DSIndex); // CPP_TT_LOGGING(subtest_code, overall_code, ds_index) See funtion for notes on operation. 

    return( msSiteStat( MS_ALL ) ); // Return w/status
} // END_ETS_PRGFLOW_FUNC

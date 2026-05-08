#include	"includes.h"



// Test Function: TSD_TW_OT
ETS_PRGFLOW_FUNC TSD_TW_OT( int DSIndex, LPCTSTR TestLabel )
{
	CPP_TT_LOGGING(1, 1, DSIndex); // CPP_TT_LOGGING(subtest_code, overall_code, ds_index) See funtion for notes on operation. 

    //////////////////////////////////////
    // Update test numbering information
    SetTestNumber( TestNmbr[DSIndex] );
    SetSubTestNumber( SubTestNmbr[DSIndex] );

//	int site;
//
//	RESULTS_STR	R_rmux_tsd[NUM_SITES], 
//				V_vtsd[NUM_SITES], 
//				I_vtsd[NUM_SITES], 
//				V_tsd_thold_rise[NUM_SITES], 
//				V_tsd_thold_fall[NUM_SITES], 
//				V_tsd_thold_hys[NUM_SITES];
//
//	test_block = TSD_TESTS;
//
//	tmMap.init();
//	//userMap.init();
//
//	int	dss_divider = (int)(MASTER_CLOCK_FREQ_50MHZ/(FREQ_50KHZ));
//	dpinperiod( dss_divider );
////
//// Standard setup
////	
//	cbitclose(	VREF_to_NC_or_CAP_K8,
//				ROSC_to_NC_or_24p9k_K59, 
//				nFLT_PIN22_to_NC_or_QMSB_K54);
//	gprclosem(	VBB_PIN11_SPUD_GPM12, 
//				VIN_PIN21_APU21_GPM26, 
//				nFLT_PIN22_APU22_GPM27,
//				SENN_PIN20_APU20_GPM25);
//	gprclosek(	VBIAS_PIN16_APU16_GPK17,
//				VREF_PIN7_APU7_GPK8 );
//	lwait(2 MSEC);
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
//	apu12set(VIN_APU21_GP, APU12_FV, 5.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
//	apu12set(VREF_APU7_GP, APU12_FV, 2.5, APU12_3p6V, APU12_200MA, APU12_PIN_TO_VI );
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
//	serial.read(tmMap.hw_password_ctrl); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
//	serial.run();
//	serial.dequeue(temp_read_result);
//	lwait(500);
//
//	tmMap.pin_ctrl.b.nflt_pup = 0;				//disable nFLT pullup
//	tmMap.pin_ctrl.b.nbrake_pup = 0;			//disable SENN pullup
//	tmMap.pin_ctrl.b.fgrd_pup = 0;				//disable FGRD pullup
//	serial.write(tmMap.pin_ctrl);
//	serial.run();
////
//// Measure Thermal Shutdown comparator parameters
//// Now setup to measure the diode stack voltage
////
//
//	tmMap.dft_ctrl0.b.amux_en = 2;				// Enable AMUX1 connection to SENN
//	serial.write(tmMap.dft_ctrl0);
//	serial.run();
//
//	tmMap.analog_test1.b.asel_tsd = 1;			// Enable ana_test1 Thermal Shutdown testing
//	serial.write(tmMap.analog_test1);
//	serial.run();
//
//	tmMap.analog_test0.b.tsd_ioff = 0;			// Bring out TSD diode stack "01"
//	tmMap.analog_test0.b.tsd = 1;				// 
//	serial.write(tmMap.analog_test0);
//	serial.run();
//
//	//serial.read(tmMap.analog_test0);
//	//serial.run();
//	//serial.dequeue(temp_read_result);
//
//	apu12set(SENN_APU20_GP, APU12_FI, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
//	lwait(1 MSEC);
//
//	apu12mv(SENN_APU20_GP, 40, 13.0 );			// Measure Diode Stack voltage for TSD on SENN
//	groupgetresults(V_vtsd, NUM_SITES);	
////
//// Force 0V on SENN to measure the Diode Stack Current
////
//	apu12set(SENN_APU20_GP, APU12_FV, 0.0, APU12_10V, APU12_100UA, APU12_PIN_TO_VI );
//	lwait(3 MSEC);
//
//	apu12mi(SENN_APU20_GP, APU12_MI_1X, 40 , 13.0 );			// Measure Diode Stack current for TSD on SENN
//	groupgetresults(I_vtsd, NUM_SITES);
//	msScaleDataAll( -1E3, I_vtsd, NUM_SITES );					// Convert -mA to uA
////
//// Now calculate Rmux
////
//	groupgetresults(R_rmux_tsd, NUM_SITES);                                                                                                                                                        
//	FOR_EACH_SITE( site )
//	{
//		R_rmux_tsd[site].value = (V_vtsd[site].value/I_vtsd[site].value)*100;
//	}
//// Cleanup
//	apu12set(SENN_APU20_GP, APU12_FVAWG, 0.65, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
//// Log the results
//	msLogResultAll( DSIndex++, R_rmux_tsd, NUM_SITES);
//	msLogResultAll( DSIndex++, V_vtsd, NUM_SITES);
//	msLogResultAll( DSIndex++, I_vtsd, NUM_SITES);
//	if fastBin()	return( msSiteStat( MS_ALL ) );
//
//
////
//// Setup to measure the TSD comparator threshold
////
//	tmMap.init();
//
//	cbitclose(nFLT_PIN22_to_NC_or_QMSB_K54);	// Connect QMS to nFLT
//	lwait(1 MSEC);
//
//	qmsset(QMSB_GP, QMS_5V, QMS_10KHZ );
//
//	tmMap.system_ctrl.b.cpu_en = 0;				// disable CPU
//	serial.write(tmMap.system_ctrl);
//	serial.run();
//
////	tmMap.dft_ctrl0.b.cpu_en = 0;				// Disable the CPU
////	serial.write(tmMap.dft_ctrl0);
////	serial.run();
//
//	tmMap.per_enable.b.pdsp_en = 0;				// Disable the PDSP
//	tmMap.per_enable.b.i2c_en = 1;				// Keep I2C enabled
//	tmMap.per_enable.b.watchdog_en =1;			// keep Watchdog enabled
//	serial.write(tmMap.per_enable);
//	serial.run();
//
//	tmMap.gpio_out_en.b.io_out_en = 0;			// IO works as input
//	serial.write(tmMap.gpio_out_en);
//	serial.run();	
//
//	tmMap.system_ctrl.b.cpu_en = 0;				// disable CPU
//	serial.write(tmMap.system_ctrl);
//	serial.run();
//
////	tmMap.dft_ctrl0.b.cpu_en = 0;				// Disable the CPU
////	tmMap.dft_ctrl0.b.amux1_en = 1;				// Enable AMUX1 connection to SENN
//	tmMap.dft_ctrl0.b.amux_en = 2;				// Enable AMUX1 connection to SENN
//	tmMap.dft_ctrl0.b.nflt_dft_en =1;			// Enable DMUX0 connection to nFLT
//	serial.write(tmMap.dft_ctrl0);
//	serial.run();
//
//	tmMap.analog_test1.b.asel_tsd = 1;			// Enable ana_test1 Thermal Shutdown testing
//	serial.write(tmMap.analog_test1);
//	serial.run();
//
//	tmMap.analog_test0.b.tsd_ioff = 1;			// Isolate input to TSD comparator
//	tmMap.analog_test0.b.tsd = 0;				// 
//	serial.write(tmMap.analog_test0);
//	serial.run();
//
//	tmMap.dft_dmux.b.dmux0_sel = 32;			// TSD comparator output to nFLT
//	serial.write(tmMap.dft_dmux);
//	serial.run();
//
//	//serial.read(tmMap.dft_dmux);
//	//serial.run();
//	//serial.dequeue(temp_read_result);
//
//	apu12set(SENN_APU20_GP, APU12_FVAWG, 0.65, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
//
//	apu12awgselect( SENN_APU20_GP, "TSD_OT_AWG", 1, (sizeof(TSD_OT_AWG_Data)/sizeof(double)), 0 );
//	apu12adcmode( SENN_APU20_GP, APU12_MV, 1 );
//	qmsadcmode( QMSB_GP, QMS_ADC16 );
//
//	mcuconnect( MCU_CH0, "GROUP%d", SENN_APU20_GP );
//	mcuconnect( MCU_CH0, "GROUP%d", QMSB_GP );
//	lwait(500);
//
//	mcurun( TSD_OT_SEQ, MCU_NODIGITAL );				
//	
//	namearray( "tsd_thold" , NAMEARRAY_QMS_DSP, QMSB_GP, 1 );
//	lwait(500);
//
//	dspwhereat( "tsd_thold", 150, 300, 0.5 );
//	groupgetresults( V_tsd_thold_rise, NUM_SITES );
//
//	FOR_EACH_SITE( site )
//	{
//		V_tsd_thold_rise[site].value = TSD_OT_AWG_Data[(int)V_tsd_thold_rise[site].value];
//	}
//
//	dspwhereat( "tsd_thold", 1, 150, 0.5 );
//	groupgetresults( V_tsd_thold_fall, NUM_SITES );
//	groupgetresults( V_tsd_thold_hys, NUM_SITES );
//
//	FOR_EACH_SITE( site )
//	{
//		V_tsd_thold_fall[site].value = TSD_OT_AWG_Data[(int)V_tsd_thold_fall[site].value];
//		V_tsd_thold_hys[site].value = (V_tsd_thold_fall[site].value - V_tsd_thold_rise[site].value)*1000;
//	}
//// Cleanup
//	mcuconnect( MCU_CHLOFF, "GROUP%d, GROUP%d", SENN_APU20_GP, QMSB_GP);
//	qmsadcmode( QMSB_GP, QMS_ADC_OFF );
//	apu12set(SENN_APU20_GP, APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
//
//	dpinforce( "PWM", "-", DIG_HI_1p8, DIG_LO , MS_ALL );
//	apu12set(VREF_APU7_GP, APU12_OFF, 2.0, APU12_3p6V, APU12_200MA, APU12_PIN_TO_VI );
//	apu12set(VIN_APU21_GP, APU12_OFF, 5.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//	apu12set(VBIAS_APU16_GP, APU12_OFF, 12.5, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
//	sp100set(VBB_SPUD_GP, SP_OFF, 12.5, SP_100V, SP_100MA );
//	dpinviset( "PWM", DPIN_OFF, DIG_HI_1p8, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on PWM (SCK) 
//	lwait(1 MSEC);
//
//	cbitopen(	VREF_to_NC_or_CAP_K8,
//				ROSC_to_NC_or_24p9k_K59, 
//				nFLT_PIN22_to_NC_or_QMSB_K54);
//	gpropenm(	VBB_PIN11_SPUD_GPM12, 
//				VIN_PIN21_APU21_GPM26, 
//				nFLT_PIN22_APU22_GPM27,
//				SENN_PIN20_APU20_GPM25);
//	gpropenk(	VBIAS_PIN16_APU16_GPK17,
//				VREF_PIN7_APU7_GPK8);
//
//	
//
//// Log the results
//	msLogResultAll( DSIndex++, V_tsd_thold_rise, NUM_SITES);
//	msLogResultAll( DSIndex++, V_tsd_thold_fall, NUM_SITES);
//	msLogResultAll( DSIndex++, V_tsd_thold_hys, NUM_SITES);
//	if fastBin()	return( msSiteStat( MS_ALL ) );

	CPP_TT_LOGGING(1, 0, DSIndex); // CPP_TT_LOGGING(subtest_code, overall_code, ds_index) See funtion for notes on operation. 

return( msSiteStat( MS_ALL ) ); // Return w/status

} // END_ETS_PRGFLOW_FUNC
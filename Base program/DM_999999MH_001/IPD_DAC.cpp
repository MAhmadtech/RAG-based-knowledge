#include	"includes.h"

// Test Function: IPD_DAC
ETS_PRGFLOW_FUNC IPD_DAC( int DSIndex, LPCTSTR TestLabel )
{
//	CPP_TT_LOGGING(1, 1, DSIndex); // CPP_TT_LOGGING(subtest_code, overall_code, ds_index) See funtion for notes on operation. 
//
//    //////////////////////////////////////
//    // Update test numbering information
//    SetTestNumber( TestNmbr[DSIndex] );
//    SetSubTestNumber( SubTestNmbr[DSIndex] );
//     
//	int site = 0, Idx;   
//	
//	double	comp_out_trip_V;	
//
//    RESULTS_STR	DAC_OUT_results[64][NUM_SITES],
//				Comp_IN_results[64][NUM_SITES],
//				Comp_OUT_results[64][NUM_SITES];
////				Comp_OUT_Trip_results[64][NUM_SITES];
//
/////////////////////////////
//// Setup
//	dpinviset( "ROSC", DPIN_OFF, 5, DPIN_8V, DPIN_8UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL ); //remove pullup on ROSC because need to measure the DAC out of ROSC
//	cbitclose(	VREF_to_NC_or_CAP_K8);
//	gprclosek(	VREF_PIN7_APU7_GPK8 );	
//	gprclosem(	VBB_PIN11_SPUD_GPM12, 
//				VIN_PIN21_APU21_GPM26 );
//	gprclosek(	VBIAS_PIN16_APU16_GPK17);
//	lwait(2 MSEC);
//	dpinforce( "PWM", "0", DIG_HI_3, DIG_LO );
//	dpinviset( "PWM", DPIN_LOAD, DIG_HI_3, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on PWM (SCK) 
//	if(TM_FGRD_pullup == true) //Change Boolean in Continuity
//	{	
//		dpinforce( "GPBUF", "0", DIG_HI_3, DIG_LO );
//		dpinviset( "GPBUF", DPIN_LOAD, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on GPBUF (SDS)
//	}
//	apu12set(VBIAS_APU16_GP, APU12_FV, 13.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
//	apu12set(VIN_APU21_GP, APU12_FV, 5.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
//	apu12set(VREF_APU7_GP, APU12_FV, 2.5, APU12_3p6V, APU12_200MA, APU12_PIN_TO_VI );
//	lwait(1 MSEC);
//	dpinforce( "PWM", "1", DIG_HI_3, DIG_LO );
//	dpinforce( "GPBUF", "1", DIG_HI_3, DIG_LO );
//	lwait(500);
//// End setup
////
//
//
/////////////////////////////
//// Common Tasks
//	Test_Mode_Unlock();
//	lwait(500);
//	tmMap.gpio_out_en.b.io_out_en = 0;				//disable open drain driver on FGRD and nFLT
//	serial.write(tmMap.gpio_out_en);
//	serial.run();
//
//	serial.read(tmMap.hw_password_ctrl); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
//	serial.run();
//	serial.dequeue(temp_read_result);	
//
//	tmMap.system_ctrl.b.cpu_en = 0;				// disable CPU
//	serial.write(tmMap.system_ctrl);
//	serial.run();
////	tmMap.dft_ctrl0.b.cpu_en = 0;  //disable CPU
////	serial.write(tmMap.dft_ctrl0);
////	serial.run(); 
//
//	tmMap.per_enable.b.pdsp_en = 0;  //disable PDSP
//	tmMap.per_enable.b.adc_en = 1;  //enable ADC
//	tmMap.per_enable.b.i2c_en = 1;	// Keep I2C enabled
//	serial.write(tmMap.per_enable);
//	serial.run();
//
//	tmMap.dft_ctrl0.b.senx_dft_en = 1;  //disable current sense amplifier
//	serial.write(tmMap.dft_ctrl0);
//	serial.run(); 
// 
//	tmMap.ipd_ctrl0.b.ipd_hw_en = 1;  //Enables IPD comparator
//	serial.write(tmMap.ipd_ctrl0);
//	serial.run();
//
//	tmMap.clock_cfg.b.rmod_control = 1;  //Enable oscillator internal resistor
//	tmMap.clock_cfg.b.rmod = 1;  
//	serial.write(tmMap.clock_cfg); 
//	serial.run();
//// End Common Tasks	
////
//
/////////////////////////////
//// IPD DAC OUT ****************************************************************************
//	cbitclose(	ROSC_PIN23_to_NC_or_QMSB_K55 ); //connect QMSB_H to PIN23 on ROSC
//	qmsset( QMSB_GP, QMS_2V, QMS_10KHZ );	// QMS on 1.2V max DAC output
//
//	tmMap.system_ctrl.b.cpu_en = 0;				// disable CPU
//	serial.write(tmMap.system_ctrl);
//	serial.run();
//
//	tmMap.dft_ctrl0.b.amux_en = 4;  //Enable analog mux 2 -ROSC
////	tmMap.dft_ctrl0.b.cpu_en = 0;  //disable CPU 
//	tmMap.dft_ctrl0.b.senx_dft_en = 1;  //disable current sense amplifier
//	serial.write(tmMap.dft_ctrl0);
//	serial.run();	
//
//	tmMap.analog_test0.b.ipd_tmux = 2;  // Set ipd tmux to choose DAC output
//	serial.write(tmMap.analog_test0);
//	serial.run();	
//
//	for(Idx = 0; Idx < 64; Idx++) 
//	{
//		tmMap.ipd_ctrl0.b.ipd_dac_code = Idx;  //IPD DAC configuration (6 bits)
//		tmMap.ipd_ctrl0.b.ipd_hw_en = 1;  //Enables IPD comparator
//		serial.write(tmMap.ipd_ctrl0);
//		serial.run(); 
//
//		qmsmv( QMSB_GP, QMS_PREC, 40, 10 ); //measure DAC output
//		groupgetresults(DAC_OUT_results[Idx], NUM_SITES);
//		msLogResultAll( DSIndex++, DAC_OUT_results[Idx], NUM_SITES);
//	}
//
//	if(fastBin()) return( msSiteStat( MS_ALL ) );
//
//// END IPD DAC OUT ****************************************************************************
////
//
//
/////////////////////////////
//// Comparator Input ****************************************************************************
//	tmMap.analog_test0.b.ipd_tmux = 1;  //Set IPD tmux to choose comp_in
//	serial.write(tmMap.analog_test0);
//	serial.run();	
// 
//	for(Idx = 0; Idx < 64; Idx++)
//	{
//		tmMap.ipd_ctrl0.b.ipd_dac_code = Idx;  //IPD DAC configuration (6 bits) 
//		serial.write(tmMap.ipd_ctrl0);
//		serial.run();
//
//		qmsmv( QMSB_GP, QMS_PREC, 40, 10 ); //measure DAC output
//		groupgetresults(Comp_IN_results[Idx], NUM_SITES);
//		msLogResultAll( DSIndex++, Comp_IN_results[Idx], NUM_SITES);
//	}
//	if(fastBin()) return( msSiteStat( MS_ALL ) );
//// END Comparator Input ****************************************************************************
////
//
//	
/////////////////////////////
//// Comparator Output ****************************************************************************
//	//change QMS to nFLT
//	qmsset( QMSB_GP, QMS_OFF, QMS_10KHZ );	
//	cbitopen(	ROSC_PIN23_to_NC_or_QMSB_K55 );
//	cbitclose(	nFLT_PIN22_to_NC_or_QMSB_K54 );
//	qmsset( QMSB_GP, QMS_2V, QMS_10KHZ );	// QMS on 1.2V max DAC output
//
//	gprclosem(  ROSC_PIN23_APU23_GPM28 ); //APU for ramping ROSC
//	
//	tmMap.pin_ctrl.b.nflt_pup = 0; // Disable nFLT pullup
//	serial.write(tmMap.pin_ctrl);
//	serial.run();
//
//	tmMap.dft_ctrl0.b.amux_en = 4;  //Enable analog mux 2 -ROSC 
//	tmMap.dft_ctrl0.b.nflt_dft_en = 1;  //Enable dmux0 to send comparator output to nFLT pin
//	tmMap.dft_ctrl0.b.senx_dft_en = 1;  //disable current sense amplifier
//	serial.write(tmMap.dft_ctrl0);
//	serial.run();	
//
//	tmMap.dft_dmux.b.dmux0_sel = 37;  //Select ipd_cmp_ai to dmux0
//	serial.write(tmMap.dft_dmux);
//	serial.run();	
//
//	tmMap.analog_test0.b.ipd_tmux = 4;  //Set ipd tmux to choose SENSEAMP
//	serial.write(tmMap.analog_test0);
//	serial.run();
//
//	//Set up APU and MCU for running AWG on ROSC pin
//	apu12set(ROSC_APU23_GP, APU12_FVAWG, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
//	apu12awgselect( ROSC_APU23_GP, "IPD_COMP_OUT", 1, (sizeof(IPD_COMP_OUT_Data)/sizeof(double)), 0 );
//	apu12adcmode( ROSC_APU23_GP, APU12_MV, 1 );
//	qmsadcmode( QMSB_GP, QMS_ADC12 );
//
//	mcuconnect( MCU_CH0, "GROUP%d", ROSC_APU23_GP);
//	mcuconnect( MCU_CH0, "GROUP%d", QMSB_GP);
//	lwait(500);
//
//	//Loop needs to start from code 11, b/c codes 0-10 are above 1V and won't trip the comparator
//	for(Idx = 11; Idx < 64; Idx++)   
//	{
//		tmMap.ipd_ctrl0.b.ipd_dac_code = Idx;  //IPD DAC CODE (6 bits)
//		serial.write(tmMap.ipd_ctrl0); 
//		serial.run();
//
//		mcurun( IPD_COMP_OUT_SEQ, MCU_NODIGITAL );	//run pattern
//	
//		namearray( "ipd_comp_out" , NAMEARRAY_QMS_DSP, QMSB_GP, 1 );   //initialize array for measuring comp trip point using QMS on nFLT pin
//		lwait(500);
//
//		dspwhereat( "ipd_comp_out", 1, 300, 0.9 );   //search QMS results for trip point index
//		groupgetresults( Comp_OUT_results[Idx], NUM_SITES ); 
//
//		FOR_EACH_SITE( site )
//		{
//			comp_out_trip_V = IPD_COMP_OUT_Data[(int)Comp_OUT_results[Idx][site].value];
////			msLogResult(site, DSIndex++, comp_out_trip_V);    //use trip point index to find value of ROSC when comparator triped
//			msLogResult(site, DSIndex, comp_out_trip_V);    //use trip point index to find value of ROSC when comparator triped
//		}
//
//		DSIndex++;
//		
//		apu12set(ROSC_APU23_GP, APU12_FVAWG, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );	
//		dspfreedata_all();
//	}
//	
//	// Comparator Output Cleanup
//	mcuconnect( MCU_CHLOFF, "GROUP%d", ROSC_APU23_GP);
//	mcuconnect( MCU_CHLOFF, "GROUP%d", QMSB_GP);
//	apu12adcmode( ROSC_APU23_GP, APU12_ADC_OFF, 1 );
//	qmsadcmode( QMSB_S1, QMS_ADC_OFF );
//	qmsset( QMSB_GP, QMS_OFF, QMS_10KHZ );
//	apu12set(ROSC_APU23_GP, APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
//	cbitopen(	nFLT_PIN22_to_NC_or_QMSB_K54 );
//
//	if(fastBin()) return( msSiteStat( MS_ALL ) );
//// END Comparator Output ****************************************************************************
////
//
//
//     
/////////////////////////////
//// Full Cleanup
//	
//	dpinforce( "PWM", "-", DIG_HI_1p8, DIG_LO );
//	dpinviset( "PWM", DPIN_OFF, DIG_HI_1p8, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on PWM (SCK) 
//	apu12set(VREF_APU7_GP, APU12_OFF, 2.0, APU12_3p6V, APU12_200MA, APU12_PIN_TO_VI );	
//	apu12set(VIN_APU21_GP, APU12_OFF, 5.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );	
//	apu12set(VBIAS_APU16_GP, APU12_OFF, 12.5, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
//	sp100set(VBB_SPUD_GP, SP_OFF, 20, SP_100V, SP_100MA );
//	lwait(1 MSEC);
//	gpropenm(	VBB_PIN11_SPUD_GPM12, 
//				VIN_PIN21_APU21_GPM26 );
//	gpropenk(	VBIAS_PIN16_APU16_GPK17);
//	cbitopen(	VREF_to_NC_or_CAP_K8);
//	gpropenk(	VREF_PIN7_APU7_GPK8 );
//	
//	//BEMF doesn't work without this enabled again
//	dpinviset( "ROSC", DPIN_LOAD, 5, DPIN_8V, DPIN_8UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL ); //Pullup on ROSC (Test Mode Output)
//  
//	CPP_TT_LOGGING(1, 0, DSIndex); // CPP_TT_LOGGING(subtest_code, overall_code, ds_index) See funtion for notes on operation. 

    return( msSiteStat( MS_ALL ) ); // Return w/status
} // END_ETS_PRGFLOW_FUNC

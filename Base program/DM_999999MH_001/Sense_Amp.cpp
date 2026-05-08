#include	"includes.h"


// Test Function: Sense_Amp
ETS_PRGFLOW_FUNC Sense_Amp( int DSIndex, LPCTSTR TestLabel )
{
	CPP_TT_LOGGING(1, 1, DSIndex); // CPP_TT_LOGGING(subtest_code, overall_code, ds_index) See funtion for notes on operation. 

    //////////////////////////////////////
    // Update test numbering information
    SetTestNumber( TestNmbr[DSIndex] );
    SetSubTestNumber( SubTestNmbr[DSIndex] );

	test_block=VSENSE_TESTS;

	int		site;
	double	SENP_V[3] = {0.00, 0.01, -0.01};
	RESULTS_STR V_vsense_cm0_g20[NUM_SITES],			V_vsense_cm0_g10[NUM_SITES],
				V_vsense_cm10p_g20[NUM_SITES],			V_vsense_cm10p_g10[NUM_SITES],
				V_vsense_cm10n_g20[NUM_SITES],			V_vsense_cm10n_g10[NUM_SITES],
				V_vsense_g20_calc[NUM_SITES],			V_vsense_g10_calc[NUM_SITES],
				V_vsense_cm0_g20_accuracy[NUM_SITES],	V_vsense_cm0_g10_accuracy[NUM_SITES];

	gprclosek(	GPK7_Connect_SPU_to_VBB1 ); //connect SPU to VBB1
	cbitclose(	CBIT_7_GND_to_SENN_Need_to_close_CBIT_12_as_Well,
				CBIT_12_Disconnect_SENP_and_SENN_from_DPINs_and_connect_to_other_resources,
				CBIT_17_Connect_25K_Resistor_to_1ROSC,							//connect 25K resistor to ROSC
				CBIT_33_Connect_a_100Ohm_resistor_between_SENP_and_SENN, 		//short SENN to SENP
				//CBIT_36_Connect_VBB1_to_22uF_Cap_Disconnect_VBB1_From_VBB2,
				CBIT_49_Connect_VREF_and_VREG_to_GND );

	//APU6gp is connected by default to NC0

	dpinforce( "PWM", "0", DIG_HI_3, DIG_LO ); 
	dpinviset( "PWM", DPIN_LOAD, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on PWM (SCK) 
	dpinforce( "GPBUF", "0", DIG_HI_3, DIG_LO );
	dpinviset( "GPBUF", DPIN_LOAD, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on GPBUF (SDS)

	sp100set(VBB1_SPU_GP, SP_FV, 12, SP_30V, SP_100MA ); //typically power up VBB on the part to 12V 
	lwait(15 MSEC);

	qmsset( QMSB_GP, QMS_2V, QMS_10KHZ );

	maton(MTXI0_GP, MTXO0_GP, TRUE); //Connect SPU0HS to SENP
	maton(MTXI1_GP, MTXO1_GP, TRUE); //Connect SPU0LS to SENN

	lwait(500);

	serial.write(0x84, 0xFEED);
	serial.write(0x84, 0xDACE); 
	serial.run();
	lwait(1 MSEC);

	serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
	serial.run();
	serial.dequeue(temp_read_result);

	FOR_EACH_SITE(site)
	{
		if(temp_read_result[site] != 2)
		{
			serial.write(0x84, 0xFEED);
			serial.write(0x84, 0xDACE); 
			serial.run();
			lwait(1 MSEC);

			serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
			serial.run();
			serial.dequeue(temp_read_result);
		}
	}

	cbitclose(	CBIT_62_Connect_APU_to_SENN_and_APU_to_SENP,
				CBIT_20_Connect_QMS_to_NC0,
				CBIT_28_Disconnect_OP_AMP_Loop_and_connect_to_SENP_and_SENN,
				//CBIT_36_Connect_VBB1_to_22uF_Cap_Disconnect_VBB1_From_VBB2,	//Connect 22uF cap to VBB
				CBIT_55_Connect_QMS_to_OP_AMP_Loop);

	lwait(1 MSEC);
	//													//The AMUX are by default setup to come out of NCX
	tmMap.dft_ctrl0.b.nc0_dft_en = 0;					//Disable NC0
	serial.write(tmMap.dft_ctrl0);
	serial.run();

	tmMap.ana_test0.b.amux_en = 1;						//Enable AMUX0
	tmMap.ana_test0.b.ipd_tmux = 7;						//Mux out CSA to the AMUX0
	serial.write(tmMap.ana_test0);
	serial.run();

	tmMap.ana_test2.b.asel_ipd = 7;						//Analog mux selection for IPD
	serial.write(tmMap.ana_test2); 
	serial.run();
	lwait(1 MSEC);

	tmMap.sag_cfg.b.csa_gain = 0;						//Set the CSA gain to 20
	serial.write(tmMap.sag_cfg);
	serial.run();

	serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
	serial.run();
	serial.dequeue(temp_read_result);

	FOR_EACH_SITE(site)
	{
		if(temp_read_result[site] != 2)
		{
			serial.write(0x84, 0xFEED);
			serial.write(0x84, 0xDACE); 
			serial.run();
			lwait(1 MSEC);

			serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
			serial.run();
			serial.dequeue(temp_read_result);
		}
	}

//Gain of 20
	apu12set(SENN_APU13_GP, APU12_FV, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	lwait(1 MSEC);
	cbitopen( CBIT_7_GND_to_SENN_Need_to_close_CBIT_12_as_Well );
	lwait(3 MSEC);

	for(int i=0; i<3; i++)
	{
		sp100set(SA_SPUA_GP, SP_FV, SENP_V[i], SP_10V, SP_200MA ); //SENP = 0mV, 10mV, and -10mV
		lwait(15 MSEC);
		qmsmv( QMSB_GP, QMS_PREC, 400, 20.0 ); //Measure the current out of NC0
		
		if(i ==0 )
			groupgetresults( V_vsense_cm0_g20, NUM_SITES ); // Measure Vsense Amp output voltage with CM=0V, Gain=20

		if(i == 1)
			groupgetresults( V_vsense_cm10p_g20, NUM_SITES ); // Measure Vsense Amp output voltage with CM=-10V, Gain=20

		if(i == 2)
		{
			groupgetresults( V_vsense_cm10n_g20, NUM_SITES ); // Measure Vsense Amp output voltage with CM=-10V, Gain=20
			groupgetresults( V_vsense_g20_calc, NUM_SITES ); //going to overwrite this value, just using this as a filler.
			groupgetresults( V_vsense_cm0_g20_accuracy, NUM_SITES ); //going to overwrite this value, just using this as a filler.
		}
	}
	if(V_vsense_cm10n_g20[0].value <= 0.5)
	{
		tmMap.dft_ctrl0.b.nc0_dft_en = 0;					//Disable NC0
		serial.write(tmMap.dft_ctrl0);
		serial.run();

		tmMap.ana_test0.b.amux_en = 1;						//Enable AMUX0
		tmMap.ana_test0.b.ipd_tmux = 7;						//Mux out CSA to the AMUX0
		serial.write(tmMap.ana_test0);
		serial.run();

		tmMap.ana_test2.b.asel_ipd = 7;						//Analog mux selection for IPD
		serial.write(tmMap.ana_test2); 
		serial.run();
		lwait(1 MSEC);

		tmMap.sag_cfg.b.csa_gain = 0;						//Set the CSA gain to 20
		serial.write(tmMap.sag_cfg);
		serial.run();

		for(int i=0; i<3; i++)
		{
			sp100set(SA_SPUA_GP, SP_FV, SENP_V[i], SP_10V, SP_200MA ); //SENP = 0mV, 10mV, and -10mV
			lwait(15 MSEC);
			qmsmv( QMSB_GP, QMS_PREC, 400, 20.0 ); //Measure the current out of NC0
			
			if(i ==0 )
				groupgetresults( V_vsense_cm0_g20, NUM_SITES ); // Measure Vsense Amp output voltage with CM=0V, Gain=20

			if(i == 1)
				groupgetresults( V_vsense_cm10p_g20, NUM_SITES ); // Measure Vsense Amp output voltage with CM=-10V, Gain=20

			if(i == 2)
			{
				groupgetresults( V_vsense_cm10n_g20, NUM_SITES ); // Measure Vsense Amp output voltage with CM=-10V, Gain=20
				groupgetresults( V_vsense_g20_calc, NUM_SITES ); //going to overwrite this value, just using this as a filler.
				groupgetresults( V_vsense_cm0_g20_accuracy, NUM_SITES ); //going to overwrite this value, just using this as a filler.
			}
		}

	}


// Calculate the Gain (Should be close to 20)
	FOR_EACH_SITE( site )
	{
		V_vsense_g20_calc[site].value = (V_vsense_cm10p_g20[site].value-V_vsense_cm10n_g20[site].value)/0.02;	// Gain=(VOUT_p10mV - VOUT_n10mV)/20mV
		V_vsense_cm0_g20_accuracy[site].value = 100*(abs((1.2 - V_vsense_cm0_g20[site].value)/1.2));
	}

//Gain of 10
	lwait(20 MSEC);
	for(int i=0; i<4; i++)
	{
		tmMap.sag_cfg.b.csa_gain = 1;						//Set the CSA gain to 10
		serial.write(tmMap.sag_cfg);
		serial.run();
		lwait(5 MSEC);
	}

	for(int i=0; i<3; i++)
	{
		sp100set(SA_SPUA_GP, SP_FV, SENP_V[i], SP_10V, SP_200MA ); //SENP = 0mV, 10mV, and -10mV
		lwait(4 MSEC);
		qmsmv( QMSB_GP, QMS_PREC, 400, 20.0 ); //Measure the current out of NC0
		
		if(i ==0 )
			groupgetresults( V_vsense_cm0_g10, NUM_SITES ); // Measure Vsense Amp output voltage with CM=0V, Gain=10

		if(i == 1)
			groupgetresults( V_vsense_cm10p_g10, NUM_SITES ); // Measure Vsense Amp output voltage with CM=-10V, Gain=10

		if(i == 2)
		{
			groupgetresults( V_vsense_cm10n_g10, NUM_SITES ); // Measure Vsense Amp output voltage with CM=-10V, Gain=10
			groupgetresults( V_vsense_g10_calc, NUM_SITES ); //going to overwrite this value, just using this as a filler.
			groupgetresults( V_vsense_cm0_g10_accuracy, NUM_SITES ); //going to overwrite this value, just using this as a filler.
		}
	}
	
// Calculate the Gain (Should be close to 10)
	FOR_EACH_SITE( site )
	{
		V_vsense_g10_calc[site].value = (V_vsense_cm10p_g10[site].value-V_vsense_cm10n_g10[site].value)/0.02;	// Gain=(VOUT_p10mV - VOUT_n10mV)/20mV
		V_vsense_cm0_g10_accuracy[site].value = 100 * (abs((1.2 - V_vsense_cm0_g10[site].value)/1.2));
	}
	if(V_vsense_g10_calc[0].value >= 12)
		lwait(1);

	if( V_vsense_cm0_g10_accuracy[0].value >= 10)
	{
		for(int i=0; i<3; i++)
		{
			sp100set(SA_SPUA_GP, SP_FV, SENP_V[i], SP_10V, SP_200MA ); //SENP = 0mV, 10mV, and -10mV
			lwait(4 MSEC);
			qmsmv( QMSB_GP, QMS_PREC, 4000, 20.0 ); //Measure the current out of NC0
			
			if(i ==0 )
				groupgetresults( V_vsense_cm0_g10, NUM_SITES ); // Measure Vsense Amp output voltage with CM=0V, Gain=10

			if(i == 1)
				groupgetresults( V_vsense_cm10p_g10, NUM_SITES ); // Measure Vsense Amp output voltage with CM=-10V, Gain=10

			if(i == 2)
			{
				groupgetresults( V_vsense_cm10n_g10, NUM_SITES ); // Measure Vsense Amp output voltage with CM=-10V, Gain=10
				groupgetresults( V_vsense_g10_calc, NUM_SITES ); //going to overwrite this value, just using this as a filler.
				groupgetresults( V_vsense_cm0_g10_accuracy, NUM_SITES ); //going to overwrite this value, just using this as a filler.
			}
		}

		FOR_EACH_SITE( site )
		{
			V_vsense_g10_calc[site].value = (V_vsense_cm10p_g10[site].value-V_vsense_cm10n_g10[site].value)/0.02;	// Gain=(VOUT_p10mV - VOUT_n10mV)/20mV
			V_vsense_cm0_g10_accuracy[site].value = 100 * (abs((1.2 - V_vsense_cm0_g10[site].value)/1.2));
		}
	}

	qmsset( QMSB_GP, QMS_OFF, QMS_10KHZ );

// Log the results
	msLogResultAll( DSIndex++, V_vsense_cm0_g20, NUM_SITES);
	msLogResultAll( DSIndex++, V_vsense_cm10p_g20, NUM_SITES);
	msLogResultAll( DSIndex++, V_vsense_cm10n_g20, NUM_SITES);
	msLogResultAll( DSIndex++, V_vsense_g20_calc, NUM_SITES);
	msLogResultAll( DSIndex++, V_vsense_cm0_g20_accuracy, NUM_SITES);
	msLogResultAll( DSIndex++, V_vsense_cm0_g10, NUM_SITES);
	msLogResultAll( DSIndex++, V_vsense_cm10p_g10, NUM_SITES);
	msLogResultAll( DSIndex++, V_vsense_cm10n_g10, NUM_SITES);
	msLogResultAll( DSIndex++, V_vsense_g10_calc, NUM_SITES);
	msLogResultAll( DSIndex++, V_vsense_cm0_g10_accuracy, NUM_SITES);
	
//Cleanup

	cbitclose( CBIT_7_GND_to_SENN_Need_to_close_CBIT_12_as_Well );
	lwait(3 MSEC);

	sp100set(SA_SPUA_GP, SP_OFF, 0.0, SP_10V, SP_200MA ); //SENP = 0mV, 10mV, and -10mV
	apu12set(SENN_APU13_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );

	dpinforce( "PWM", "-", DIG_HI_1p8, DIG_LO );
	dpinviset( "PWM", DPIN_OFF, DIG_HI_1p8, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF);	//Pullup on PWM (SCK) 
	dpinforce( "GPBUF", "-", DIG_HI_3, DIG_LO );
	dpinviset( "GPBUF", DPIN_OFF, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on GPBUF (SDS)

	sp100set(VBB1_SPU_GP, SP_FV, 0.0, SP_30V, SP_100MA ); //typically power up VBB on the part to 12V 
	lwait(500);
	sp100set(VBB1_SPU_GP, SP_OFF, 0.0, SP_30V, SP_100MA ); //typically power up VBB on the part to 12V 


	gpropenk(	GPK7_Connect_SPU_to_VBB1 ); //connect SPU to VBB1
	cbitopen(	CBIT_7_GND_to_SENN_Need_to_close_CBIT_12_as_Well,
				CBIT_12_Disconnect_SENP_and_SENN_from_DPINs_and_connect_to_other_resources,
				CBIT_17_Connect_25K_Resistor_to_1ROSC,
				CBIT_20_Connect_QMS_to_NC0,
				CBIT_28_Disconnect_OP_AMP_Loop_and_connect_to_SENP_and_SENN,
				//CBIT_36_Connect_VBB1_to_22uF_Cap_Disconnect_VBB1_From_VBB2,	//Connect 22uF cap to VBB
				CBIT_49_Connect_VREF_and_VREG_to_GND,
				CBIT_55_Connect_QMS_to_OP_AMP_Loop,
				CBIT_62_Connect_APU_to_SENN_and_APU_to_SENP);

	matoff(MTXI0_GP, MTXO0_GP, TRUE); //Connect SPU0HS to SENP
	matoff(MTXI1_GP, MTXO1_GP, TRUE); //Connect SPU0LS to SENN
    
	CPP_TT_LOGGING(1, 0, DSIndex); // CPP_TT_LOGGING(subtest_code, overall_code, ds_index) See funtion for notes on operation. 
	
    return( msSiteStat( MS_ALL ) ); // Return w/status
} // END_ETS_PRGFLOW_FUNC

//	int site;
//
//	RESULTS_STR V_vsense_cm0_g20[NUM_SITES], V_vsense_cm0_g10[NUM_SITES];
//	RESULTS_STR V_vsense_cm10p_g20[NUM_SITES], V_vsense_cm10p_g10[NUM_SITES];
//	RESULTS_STR V_vsense_cm10n_g20[NUM_SITES], V_vsense_cm10n_g10[NUM_SITES];
//	RESULTS_STR V_vsense_g20_calc[NUM_SITES], V_vsense_g10_calc[NUM_SITES];
//
//	test_block=VSENSE_TESTS;
//
//	tmMap.init();
//	//userMap.init();
//
//	int	dss_divider = (int)(MASTER_CLOCK_FREQ_50MHZ/(FREQ_50KHZ));
//	dpinperiod( dss_divider );
////
//// Standard setup
////	
//	dpinviset( "ROSC", DPIN_OFF, 5, DPIN_8V, DPIN_8UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL ); //remove pullup on ROSC because need to measure out of ROSC
//
//	cbitclose(	VREF_to_NC_or_CAP_K8, 
//				ROSC_PIN23_to_NC_or_QMSB_K55);
//	gprclosem(	VBB_PIN11_SPUD_GPM12, 
//				VIN_PIN21_APU21_GPM26,
//				ROSC_PIN23_APU23_GPM28);
//	gprclosek(	VBIAS_PIN16_APU16_GPK17,
//				VREF_PIN7_APU7_GPK8,
//				SENN_PIN15_APU15_GPK16,
//				SENP_PIN17_APU17_GPK18);
//	lwait(2 MSEC);
//
//	qmsset( QMSB_GP, QMS_5V, QMS_10KHZ );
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
//	apu12set(SENP_APU17_GP, APU12_FV, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//	apu12set(SENN_APU15_GP, APU12_FV, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//	apu12set(ROSC_APU23_GP, APU12_FV, 1.2, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );		// Pre-condition ROSC to help with setting time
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
//	tmMap.pin_ctrl.b.nflt_pup = 0;				//disable nFLT pullup
//	tmMap.pin_ctrl.b.nbrake_pup = 0;			//disable SENN pullup
//	tmMap.pin_ctrl.b.fgrd_pup = 0;				//disable FGRD pullup		
//	serial.write(tmMap.pin_ctrl);
//	serial.run();
//
//	tmMap.per_enable.b.pwm_en = 0;				//disable the PWM
//	tmMap.per_enable.b.adc_en = 1;				//enable ADC
//	tmMap.per_enable.b.i2c_en = 1;				//keep I2C enabled
//	serial.write(tmMap.per_enable);
//	serial.run();
//
//	tmMap.analog_test0.b.ipd_tmux = 4;			//set ipd tmux to choose CSAOUT output
//	serial.write(tmMap.analog_test0); 
//	serial.run();
//
//	tmMap.clock_cfg.b.rmod_control = 1;			//Enable oscillator internal resistor
//	tmMap.clock_cfg.b.rmod = 1;  
//	serial.write(tmMap.clock_cfg); 
//	serial.run();
//
//	tmMap.system_ctrl.b.cpu_en = 0;				// disable CPU
//	serial.write(tmMap.system_ctrl);
//	serial.run();
//
////	tmMap.dft_ctrl0.b.amux2_en = 1;				//Enable analog mux 2 -ROSC
//	tmMap.dft_ctrl0.b.amux_en = 4;				//Enable analog mux 2 -ROSC
//	tmMap.dft_ctrl0.b.senx_dft_en = 0;			//Enable CSA
////	tmMap.dft_ctrl0.b.cpu_en = 0;				//Disable CPU
//	serial.write(tmMap.dft_ctrl0);
//	serial.run();
//
//	tmMap.sag_cfg.b.gain_config = 0;			// Set CSA Gain to 20 (default)
//	serial.write(tmMap.sag_cfg);
//	serial.run();
//	lwait(1 MSEC);
//
//	//tmMap.trim_cfg1.b.csa = 64;			// 7-bit trim for Current sense Amplifier	
//	//serial.write(tmMap.trim_cfg1);
//	//serial.run(); 
//	//lwait(500);
//
//	apu12set(ROSC_APU23_GP, APU12_OFF, 0.0, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );		// Release the pre-condition
//	lwait(1 MSEC);
////
//// Measure Vsense Amp output voltage with CM=0V, Gain=20
////
//	qmsmv( QMSB_GP, QMS_PREC, 40, 13.0 );
//	groupgetresults( V_vsense_cm0_g20, NUM_SITES );
////
//// Measure Vsense Amp output voltage with CM=+10mV, Gain=20
////
//	apu12set(SENP_APU17_GP, APU12_FV, 0.01, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );	// Set SENP=+10mV
//	lwait(1 MSEC);
//
//	qmsmv( QMSB_GP, QMS_PREC, 40, 13.0 );
//	groupgetresults( V_vsense_cm10p_g20, NUM_SITES );
////
//// Measure Vsense Amp output voltage with CM=-10mV, Gain=20
////
//	apu12set(SENP_APU17_GP, APU12_FV, -0.01, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );	// Set SENP=-10mV
//	lwait(1 MSEC);
//
//	qmsmv( QMSB_GP, QMS_PREC, 40, 13.0 );
//	groupgetresults( V_vsense_cm10n_g20, NUM_SITES );
//	groupgetresults( V_vsense_g20_calc, NUM_SITES );
////
//// Calculate the Gain (Should be close to 20)
////
//
//	FOR_EACH_SITE( site )
//	{
//		V_vsense_g20_calc[site].value = (V_vsense_cm10p_g20[site].value-V_vsense_cm10n_g20[site].value)/0.02;	// Gain=(VOUT_p10mV - VOUT_n10mV)/20mV
//	}
//
////
//// Measure Vsense Amp output voltage with CM=+0mV, Gain=10
////
//	apu12set(ROSC_APU23_GP, APU12_FV, 1.2, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );		// Pre-condition ROSC to help with setting time
//	lwait(1 MSEC);
//
//	tmMap.sag_cfg.b.gain_config = 1;			// Set Gain to 10
//	serial.write(tmMap.sag_cfg);
//	serial.run();
//	lwait(1 MSEC);
//
//	apu12set(SENP_APU17_GP, APU12_FV, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );		// Set SENP=0V
//	apu12set(ROSC_APU23_GP, APU12_OFF, 0.0, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );		// Release the pre-condition
//	lwait(1 MSEC);
//
//	qmsmv( QMSB_GP, QMS_PREC, 40, 13.0 );
//	groupgetresults( V_vsense_cm0_g10, NUM_SITES );
////
//// Measure Vsense Amp output voltage with CM=10mV, Gain=10
////
//	apu12set(SENP_APU17_GP, APU12_FV, 0.01, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );	// Set SENP=+10mV
//	lwait(1 MSEC);
//
//	qmsmv( QMSB_GP, QMS_PREC, 40, 13.0 );
//	groupgetresults( V_vsense_cm10p_g10, NUM_SITES );
////
//// Measure Vsense Amp output voltage with CM=-10mV, Gain=10
////
//	apu12set(SENP_APU17_GP, APU12_FV, -0.01, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );	// Set SENP=+10mV
//	lwait(1 MSEC);
//
//	qmsmv( QMSB_GP, QMS_PREC, 40, 13.0 );
//	groupgetresults( V_vsense_cm10n_g10, NUM_SITES );
//	groupgetresults( V_vsense_g10_calc, NUM_SITES );
////
//// Calculate the Gain (Should be close to 10)
////
//
//	FOR_EACH_SITE( site )
//	{
//		V_vsense_g10_calc[site].value = (V_vsense_cm10p_g10[site].value-V_vsense_cm10n_g10[site].value)/0.02;	// Gain=(VOUT_p10mV - VOUT_n10mV)/20mV
//	}
//// Cleanup
//	qmsset( QMSB_GP, QMS_OFF, QMS_10KHZ );
//
//	dpinforce( "PWM", "-", DIG_HI_1p8, DIG_LO );
//	dpinviset( "PWM", DPIN_OFF, DIG_HI_1p8, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on PWM (SCK) 
//	
//	lwait(1 MSEC);
//
//	apu12set(SENP_APU17_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//	apu12set(SENN_APU15_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//	apu12set(VREF_APU7_GP, APU12_OFF, 0.0, APU12_3p6V, APU12_200MA, APU12_PIN_TO_VI );
//	apu12set(VIN_APU21_GP, APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
//	apu12set(VBIAS_APU16_GP, APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
//	sp100set(VBB_SPUD_GP, SP_OFF, 0.0, SP_100V, SP_100MA );
//	lwait(1 MSEC);
//	cbitopen(	VREF_to_NC_or_CAP_K8, 
//				ROSC_PIN23_to_NC_or_QMSB_K55);
//	gpropenm(	VBB_PIN11_SPUD_GPM12, 
//				VIN_PIN21_APU21_GPM26,
//				ROSC_PIN23_APU23_GPM28);
//	gpropenk(	VBIAS_PIN16_APU16_GPK17,
//				VREF_PIN7_APU7_GPK8,
//				SENN_PIN15_APU15_GPK16,
//				SENP_PIN17_APU17_GPK18);
//
//
//// Log the results
//	msLogResultAll( DSIndex++, V_vsense_cm0_g20, NUM_SITES);
//	msLogResultAll( DSIndex++, V_vsense_cm10p_g20, NUM_SITES);
//	msLogResultAll( DSIndex++, V_vsense_cm10n_g20, NUM_SITES);
//	msLogResultAll( DSIndex++, V_vsense_g20_calc, NUM_SITES);
//	msLogResultAll( DSIndex++, V_vsense_cm0_g10, NUM_SITES);
//	msLogResultAll( DSIndex++, V_vsense_cm10p_g10, NUM_SITES);
//	msLogResultAll( DSIndex++, V_vsense_cm10n_g10, NUM_SITES);
//	msLogResultAll( DSIndex++, V_vsense_g10_calc, NUM_SITES);
//	if fastBin()	return( msSiteStat( MS_ALL ) );
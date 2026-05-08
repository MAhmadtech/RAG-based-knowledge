#include	"includes.h"

int OUTX_Switching_Frequency(	int &DSIndex, double VBB_OSF_Voltage[2], double Output_Switching_Frequency[NUM_SITES][2]);
int	Output_Slew_Rate(			int &DSIndex);


// Test Function: GateDrive
ETS_PRGFLOW_FUNC GateDrive( int DSIndex, LPCTSTR TestLabel )
{
	CPP_TT_LOGGING(1, 1, DSIndex); // CPP_TT_LOGGING(subtest_code, overall_code, ds_index) See funtion for notes on operation. 

    //////////////////////////////////////
    // Update test numbering information
    SetTestNumber( TestNmbr[DSIndex] );
    SetSubTestNumber( SubTestNmbr[DSIndex] );

	int		site=0;
	double	VBB_OSF_Voltage[2]				=	{5.0,	40.0},					//VBB voltages for the output switching frequency
			Output_Switching_Frequency[NUM_SITES][2];	

	//Setup and power on device
	gprclosek(	GPK7_Connect_SPU_to_VBB1 );														//connect SPU to VBB1
	cbitclose(	CBIT_7_GND_to_SENN_Need_to_close_CBIT_12_as_Well,								//Connect SENN and SENP to GND
				CBIT_12_Disconnect_SENP_and_SENN_from_DPINs_and_connect_to_other_resources,		//Disconnect SENP and SENN from DPIN buffers so they can be connected to GND
				CBIT_17_Connect_25K_Resistor_to_1ROSC,											//connect 25K resistor to ROSC
				CBIT_33_Connect_a_100Ohm_resistor_between_SENP_and_SENN );						//short SENN to SENP
				//CBIT_36_Connect_VBB1_to_22uF_Cap_Disconnect_VBB1_From_VBB2 );					//Connect 22uF cap to VBB

	//APU6gp is connected by default to NC0

	dpinforce( "PWM", "0", DIG_HI_3, DIG_LO ); 
	dpinviset( "PWM", DPIN_LOAD, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on PWM (SCK) 
	dpinforce( "GPBUF", "0", DIG_HI_3, DIG_LO );
	dpinviset( "GPBUF", DPIN_LOAD, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on GPBUF (SDS)

	sp100set(VBB1_SPU_GP, SP_FV, 12, SP_30V, SP_100MA ); //typically power up VBB on the part to 12V 
	lwait(20 MSEC);

	serial.write(0x84, 0xFEED);
	serial.write(0x84, 0xDACE); 
	serial.run();
	lwait(1 MSEC);

	OUTX_Switching_Frequency(	DSIndex, VBB_OSF_Voltage, Output_Switching_Frequency ); //include RDSON_SOURCE_ALL to calculate total RDSON
	Output_Slew_Rate(			DSIndex);


	//Cleanup

	dpinforce( "PWM", "-", DIG_HI_1p8, DIG_LO, site );
	dpinviset( "PWM", DPIN_OFF, DIG_HI_1p8, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, site );	//Pullup on PWM (SCK) 
	dpinforce( "GPBUF", "-", DIG_HI_3, DIG_LO );
	dpinviset( "GPBUF", DPIN_OFF, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on GPBUF (SDS)

	sp100set(VBB1_SPU_GP, SP_OFF, 0, SP_30V, SP_100MA ); //typically power up VBB on the part to 12V 

	gpropenk(	GPK7_Connect_SPU_to_VBB1 );														//Disconnect SPU to VBB1
	cbitopen(	CBIT_7_GND_to_SENN_Need_to_close_CBIT_12_as_Well,								//Disconnect SENN and SENP to GND
				CBIT_12_Disconnect_SENP_and_SENN_from_DPINs_and_connect_to_other_resources,		//Disconnect SENP and SENN from DPIN buffers so they can be connected to GND
				CBIT_17_Connect_25K_Resistor_to_1ROSC,											//Disconnect 25K resistor to ROSC
				CBIT_33_Connect_a_100Ohm_resistor_between_SENP_and_SENN );						//Open SENN to SENP
				//CBIT_36_Connect_VBB1_to_22uF_Cap_Disconnect_VBB1_From_VBB2 );					//Connect 22uF cap to VBB

	CPP_TT_LOGGING(1, 0, DSIndex); // CPP_TT_LOGGING(subtest_code, overall_code, ds_index) See funtion for notes on operation. 

    return( msSiteStat( MS_ALL ) ); // Return w/status
} // END_ETS_PRGFLOW_FUNC

int OUTX_Switching_Frequency(int &DSIndex, double VBB_OSF_Voltage[2], double Output_Switching_Frequency[NUM_SITES][2])
{
	//cbitclose(	CBIT_51_Connect_SPU_to_VBB2_and_SPU_to_LSS2_and_APU_to_OUTA,
	//			CBIT_52_Connect_APU_to_VBB2_and_QMS_to_LSS2_and_APU_to_OUTB,
	//			CBIT_53_Connect_QMS_to_VBB2_and_APU_to_OUTC);

	return SUCCESS;
}

int	Output_Slew_Rate( int &DSIndex)
{
	//RESULTS_STR	OUT_SLEW_RISE_A[NUM_SITES],	// 12V
	//			OUT_SLEW_RISE_B[NUM_SITES],	// 12V
	//			OUT_SLEW_RISE_C[NUM_SITES],	// 12V
	//			OUT_SLEW_FALL_A[NUM_SITES],	// 12V
	//			OUT_SLEW_FALL_B[NUM_SITES],	// 12V
	//			OUT_SLEW_FALL_C[NUM_SITES];	// 12V



	return SUCCESS;
}

//		  .g8"""bgd `7MM"""Yb.        .M"""bgd `7MN.   `7MF'`7MMF' `YMM'          ,M'      .M"""bgd `7MM"""Mq.   .g8"""bgd       .g8"""bgd                                                 mm    
//		.dP'     `M   MM    `Yb.     ,MI    "Y   MMN.    M    MM   .M'            MV      ,MI    "Y   MM   `MM..dP'     `M     .dP'     `M                                                 MM    
//		dM'       `   MM     `Mb     `MMb.       M YMb   M    MM .d"             AW       `MMb.       MM   ,M9 dM'       `     dM'       ``7MM  `7MM  `7Mb,od8 `7Mb,od8 .gP"Ya `7MMpMMMb.mmMMmm  
//		MM            MM      MM       `YMMNq.   M  `MN. M    MMMMM.            ,M'         `YMMNq.   MMmmdM9  MM              MM           MM    MM    MM' "'   MM' "',M'   Yb  MM    MM  MM    
//		MM.    `7MMF' MM     ,MP     .     `MM   M   `MM.M    MM  VMA           MV        .     `MM   MM  YM.  MM.             MM.          MM    MM    MM       MM    8M""""""  MM    MM  MM    
//		`Mb.     MM   MM    ,dP'     Mb     dM   M     YMM    MM   `MM.        AW         Mb     dM   MM   `Mb.`Mb.     ,'     `Mb.     ,'  MM    MM    MM       MM    YM.    ,  MM    MM  MM    
//		  `"bmmmdPY .JMMmmmdP'       P"Ybmmd"  .JML.    YM  .JMML.   MMb.     ,M'         P"Ybmmd"  .JMML. .JMM. `"bmmmd'        `"bmmmd'   `Mbod"YML..JMML.   .JMML.   `Mbmmd'.JMML  JMML.`Mbmo 
//		                                                                      MV                                                                                                                 
//		                                                                     AW                                                                                                                                                                       
//		- For sink currents:
//				- Sx = VCM, GHx-Sx=12V, Cx-Sx=12V
//				- GLX - Lss = 12V
//		- For source currents:
//				- Sx = VCM, GHx-Sx=0V, Cx-Sx=12V
//				- GLX - Lss = 0V
//	int site;
//	double v_ca[NUM_SITES], v_cb[NUM_SITES], v_cc[NUM_SITES];

//	RESULTS_STR result[NUM_SITES];

//	RESULTS_STR Islew0_Pls0_HS_PU_chA[NUM_SITES], Islew0_Pls0_HS_PU_chB[NUM_SITES], Islew0_Pls0_HS_PU_chC[NUM_SITES];
//	RESULTS_STR Islew1_Pls0_HS_PU_chA[NUM_SITES], Islew1_Pls0_HS_PU_chB[NUM_SITES], Islew1_Pls0_HS_PU_chC[NUM_SITES];
//	RESULTS_STR Islew2_Pls0_HS_PU_chA[NUM_SITES], Islew2_Pls0_HS_PU_chB[NUM_SITES], Islew2_Pls0_HS_PU_chC[NUM_SITES];
//	RESULTS_STR Islew3_Pls0_HS_PU_chA[NUM_SITES], Islew3_Pls0_HS_PU_chB[NUM_SITES], Islew3_Pls0_HS_PU_chC[NUM_SITES];
//
//	RESULTS_STR Islew0_Pls0_LS_PD_chA[NUM_SITES], Islew0_Pls0_LS_PD_chB[NUM_SITES], Islew0_Pls0_LS_PD_chC[NUM_SITES];
//	RESULTS_STR Islew1_Pls0_LS_PD_chA[NUM_SITES], Islew1_Pls0_LS_PD_chB[NUM_SITES], Islew1_Pls0_LS_PD_chC[NUM_SITES];
//	RESULTS_STR Islew2_Pls0_LS_PD_chA[NUM_SITES], Islew2_Pls0_LS_PD_chB[NUM_SITES], Islew2_Pls0_LS_PD_chC[NUM_SITES];
//	RESULTS_STR Islew3_Pls0_LS_PD_chA[NUM_SITES], Islew3_Pls0_LS_PD_chB[NUM_SITES], Islew3_Pls0_LS_PD_chC[NUM_SITES];
//
//	RESULTS_STR Islew0_Pls1_LS_PD_chA[NUM_SITES], Islew0_Pls1_LS_PD_chB[NUM_SITES], Islew0_Pls1_LS_PD_chC[NUM_SITES];
//	RESULTS_STR Islew0_Pls2_LS_PD_chA[NUM_SITES], Islew0_Pls2_LS_PD_chB[NUM_SITES], Islew0_Pls2_LS_PD_chC[NUM_SITES];
//	RESULTS_STR Islew0_Pls3_LS_PD_chA[NUM_SITES], Islew0_Pls3_LS_PD_chB[NUM_SITES], Islew0_Pls3_LS_PD_chC[NUM_SITES];
//
//	RESULTS_STR Islew0_Pls0_HS_PD_chA[NUM_SITES], Islew0_Pls0_HS_PD_chB[NUM_SITES], Islew0_Pls0_HS_PD_chC[NUM_SITES];
//	RESULTS_STR Islew1_Pls0_HS_PD_chA[NUM_SITES], Islew1_Pls0_HS_PD_chB[NUM_SITES], Islew1_Pls0_HS_PD_chC[NUM_SITES];
//	RESULTS_STR Islew2_Pls0_HS_PD_chA[NUM_SITES], Islew2_Pls0_HS_PD_chB[NUM_SITES], Islew2_Pls0_HS_PD_chC[NUM_SITES];
//	RESULTS_STR Islew3_Pls0_HS_PD_chA[NUM_SITES], Islew3_Pls0_HS_PD_chB[NUM_SITES], Islew3_Pls0_HS_PD_chC[NUM_SITES];
//
//	RESULTS_STR Islew0_Pls1_HS_PD_chA[NUM_SITES], Islew0_Pls1_HS_PD_chB[NUM_SITES], Islew0_Pls1_HS_PD_chC[NUM_SITES];
//	RESULTS_STR Islew0_Pls2_HS_PD_chA[NUM_SITES], Islew0_Pls2_HS_PD_chB[NUM_SITES], Islew0_Pls2_HS_PD_chC[NUM_SITES];
//	RESULTS_STR Islew0_Pls3_HS_PD_chA[NUM_SITES], Islew0_Pls3_HS_PD_chB[NUM_SITES], Islew0_Pls3_HS_PD_chC[NUM_SITES];
//
//	RESULTS_STR Islew0_Pls0_LS_PU_chA[NUM_SITES], Islew0_Pls0_LS_PU_chB[NUM_SITES], Islew0_Pls0_LS_PU_chC[NUM_SITES];
//	RESULTS_STR Islew1_Pls0_LS_PU_chA[NUM_SITES], Islew1_Pls0_LS_PU_chB[NUM_SITES], Islew1_Pls0_LS_PU_chC[NUM_SITES];
//	RESULTS_STR Islew2_Pls0_LS_PU_chA[NUM_SITES], Islew2_Pls0_LS_PU_chB[NUM_SITES], Islew2_Pls0_LS_PU_chC[NUM_SITES];
//	RESULTS_STR Islew3_Pls0_LS_PU_chA[NUM_SITES], Islew3_Pls0_LS_PU_chB[NUM_SITES], Islew3_Pls0_LS_PU_chC[NUM_SITES];
//
//	test_block=GATE_DRIVE_TESTS;
//
//	tmMap.init();
//
//	int	dss_divider = (int)(MASTER_CLOCK_FREQ_50MHZ/(FREQ_50KHZ));
//	dpinperiod( dss_divider );
////
//// Standard setup
////	
//	cbitclose(	ROSC_to_NC_or_24p9k_K59, 
//				VREF_to_NC_or_CAP_K8 );
//	gprclosem(	VBB_PIN11_SPUD_GPM12,
//		        VBIAS_PIN16_SPUA_GPM17,
//				VIN_PIN21_APU21_GPM26 );
//	gprclosek(	VREF_PIN7_APU7_GPK8 );
//	lwait(2 MSEC);
////
////    _  _ ___   ___      _ _     _   _        ___ _               ___                     _   
////   | || / __| | _ \_  _| | |___| | | |_ __  / __| |_____ __ __  / __|  _ _ _ _ _ ___ _ _| |_ 
////   | __ \__ \ |  _/ || | | |___| |_| | '_ \ \__ \ / -_) V  V / | (_| || | '_| '_/ -_) ' \  _|
////   |_||_|___/ |_|  \_,_|_|_|    \___/| .__/ |___/_\___|\_/\_/   \___\_,_|_| |_| \___|_||_\__|
////                                     |_|                                                                                 
////
//// Connect APUs to Cx and GHX. Connect GND to Sx
////
//	gprclosek(	GHA_PIN8_APU8_GPK9, 
//				GHB_PIN9_APU9_GPK10,
//				GHC_PIN10_APU10_GPK11);
//	gprclosek(	SA_PIN0_APU0_GPK1,
//				SB_PIN1_APU1_GPK2,
//				SC_PIN2_APU2_GPK3 );
//	gprclosek(	CA_PIN3_APU3_GPK4,
//				CB_PIN4_APU4_GPK5,
//				CC_PIN5_APU5_GPK6 );
//	cbitclose(	SX_to_NC_or_AGND_K14);
//	lwait(2 MSEC);
//
//	apu12set(SA_APU0_GP, APU12_FV, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
//	apu12set(SB_APU1_GP, APU12_FV, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
//	apu12set(SC_APU2_GP, APU12_FV, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
//
//	dpinforce( "PWM", "0", DIG_HI_3, DIG_LO );
//	dpinviset( "PWM", DPIN_LOAD, DIG_HI_3, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on PWM (SCK) 
//	if(TM_FGRD_pullup == true) //Change Boolean in Continuity
//	{	
//		dpinforce( "GPBUF", "0", DIG_HI_3, DIG_LO );
//		dpinviset( "GPBUF", DPIN_LOAD, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on GPBUF (SDS)
//	}
//
//	sp100set(VBIAS_SPUA_GP, SP_FV, 13.0, SP_30V, SP_1A );
//	apu12set(VIN_APU21_GP, APU12_FV, 5.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
//	apu12set(VREF_APU7_GP, APU12_FV, 2.5, APU12_3p6V, APU12_200MA, APU12_PIN_TO_VI );
//	sp100set(VBB_SPUD_GP, SP_FV, 48.0, SP_100V, SP_500MA );
//
//	lwait(1 MSEC);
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
//	tmMap.pin_ctrl.b.nflt_pup = 0;				//disable nFLT pullup
//	tmMap.pin_ctrl.b.nbrake_pup = 0;			//disable SENN pullup
//	tmMap.pin_ctrl.b.fgrd_pup = 0;				//disable FGRD pullup
//	serial.write(tmMap.pin_ctrl);
//	serial.run();
//
//// Disable CPU and PDSP
////	tmMap.dft_ctrl0.b.cpu_en = 0;      // disable CPU
////	serial.write(tmMap.dft_ctrl0);
////	serial.run(); 
//	tmMap.system_ctrl.b.cpu_en = 0;				// disable CPU
//	serial.write(tmMap.system_ctrl);
//	serial.run();
//
//	tmMap.per_enable_set.b.pdsp_en = 0;				// Disable the PDSP
//	tmMap.per_enable_set.b.pwm_en = 0;				// Enable the PWM
//	tmMap.per_enable_set.b.i2c_en = 1;				// Keep I2C enabled
//	serial.write(tmMap.per_enable_set);
//	serial.run();
//
//// Configure PWM: PhaseA HSON, PhaseB LSON
//	//tmMap.pwm_dt_cfg.b.dt_hs = 0;				// Set HS DT to 0
//	//tmMap.pwm_dt_cfg.b.dt_ls = 0;				// Set LS DT to 0
//	//serial.write(tmMap.pwm_dt_cfg);
//	//serial.run();
//
//	//tmMap.pwm_del_a_ctrl.b.del_a_en = 0;		// Disable EDF for PhaseA
//	//serial.write(tmMap.pwm_del_a_ctrl);
//	//serial.run();
//
//	//tmMap.pwm_del_b_ctrl.b.del_b_en = 0;		// Disable EDF for PhaseB
//	//serial.write(tmMap.pwm_del_b_ctrl);
//	//serial.run();
//
//	//tmMap.pwm_del_c_ctrl.b.del_c_en = 0;		// Disable EDF for PhaseC
//	//serial.write(tmMap.pwm_del_c_ctrl);
//	//serial.run();
//
//	//tmMap.pwm_cfg.b.mode = 0;					// Set PWM Mode=0
//	//serial.write(tmMap.pwm_cfg);
//	//serial.run();
//
//	tmMap.pwm_period_cfg.b.period = 1023;		//set period to 1023 --> was 128
//	serial.write(tmMap.pwm_period_cfg);
//	serial.run();
//
//	tmMap.pwm_ph_ctrl.b.ph_a_en = 1;			//enable phase A
//	tmMap.pwm_ph_ctrl.b.ph_b_en = 1;			//enable phase B
//	tmMap.pwm_ph_ctrl.b.ph_c_en = 1;			//enable phase C
//	serial.write(tmMap.pwm_ph_ctrl);
//	serial.run();
//
//// Configure compare points for Phase A - HSON
//	tmMap.pwm_comp1a.b.comp1a = 0;	// Was 64
//	serial.write(tmMap.pwm_comp1a);
//	serial.run();
//
//	tmMap.pwm_comp2a.b.comp2a = 1023;	// Was 1023, trying out 129
//	serial.write(tmMap.pwm_comp2a);	// Was 64
//	serial.run();
//
//// Configure compare points for Phase B - HSON
//	tmMap.pwm_comp1b.b.comp1b = 0;	// Was 64
//	serial.write(tmMap.pwm_comp1b);
//	serial.run();
//
//	tmMap.pwm_comp2b.b.comp2b = 1023;	// Was 64
//	serial.write(tmMap.pwm_comp2b);
//	serial.run();
//
//// Configure compare points for Phase C - HSON
//	tmMap.pwm_comp1c.b.comp1c = 0;	// Was 64
//	serial.write(tmMap.pwm_comp1c);
//	serial.run();
//
//	tmMap.pwm_comp2c.b.comp2c = 1023;	// Was 64
//	serial.write(tmMap.pwm_comp2c);
//	serial.run();
//
//// Setup SLEW current (2-bits) and PULSE current (2-bits) test modes
////	tmMap.pwm_cfg.b.mode = 0;					// Set PWM Mode=0
//	tmMap.pwm_cfg.b.gd_pulse_current = 0;		// Set pulse current to 0
//	tmMap.pwm_cfg.b.gd_pulse_width = 7;			// Set pulse width to 7, pulse is on all the time
//	tmMap.pwm_cfg.b.slew_sel = 0;				// Set slew current to 0, 10mA setting
//	serial.write(tmMap.pwm_cfg);
//	serial.run();
//
//	//tmMap.gate_driver_cfg.b.slew_sel = 0;		// Set slew current to 0, 10mA setting
//	//serial.write(tmMap.gate_driver_cfg);
//	//serial.run();
//
//// Configure DMUX0 to seePhaseA HS output
//	//tmMap.gpio_out_en.b.io_out_en = 0;			// IO works as input
//	//serial.write(tmMap.gpio_out_en);
//	//serial.run();
//
//	//tmMap.dft_ctrl0.b.nflt_dft_en = 1;			// Bring out DMUX to nFLT
//	//serial.write(tmMap.dft_ctrl0);
//	//serial.run();
//
//	//tmMap.dft_dmux.b.dmux0_sel = 74;			// Bring out PWM_HS_A on nFLT
//	//serial.write(tmMap.dft_dmux);
//	//serial.run();
//
//	tmMap.ftm_ft_en.b.vds_en = 0;				// Disable VDS fault
//	serial.write(tmMap.ftm_ft_en);
//	serial.run();
//
//// Enable PWM
//	tmMap.per_enable_set.b.pdsp_en = 0;				// Disable the PDSP
//	tmMap.per_enable_set.b.pwm_en = 1;				// Enable the PWM
//	tmMap.per_enable_set.b.i2c_en = 1;				// Keep I2C enabled
//	serial.write(tmMap.per_enable_set);
//	serial.run();
//
//	serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
//	serial.run();
//	serial.dequeue(temp_read_result);
//
//	//serial.read(tmMap.ftm_ft_status);
//	//serial.run();
//	//serial.dequeue(temp_read_result);
////
//// Set Cx=VBIAS=13V
////
//	apu12set(CA_APU3_GP, APU12_FV, 13.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );	// Was 13.0
//	apu12set(CB_APU4_GP, APU12_FV, 13.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
//	apu12set(CC_APU5_GP, APU12_FV, 13.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
//	lwait(2 MSEC);	
////
//// Force V(Cx)-1.5V on GHx, V(Cx)=VBIAS=13V
////
//	apu12set(GHA_APU8_GP, APU12_FV, 11.5, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
//	apu12set(GHB_APU9_GP, APU12_FV, 11.5, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
//	apu12set(GHC_APU10_GP, APU12_FV, 11.5, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
//	lwait(5 MSEC);
////
//// Measure Channel A
////
//	apu12mi( GHA_APU8_GP, APU12_MI_1X, 40, 13.0 );
//	groupgetresults(Islew0_Pls0_HS_PU_chA, NUM_SITES);
//	msScaleDataAll( -1, Islew0_Pls0_HS_PU_chA, NUM_SITES );
////
//// Measure Channel B
////
//	apu12mi( GHB_APU9_GP, APU12_MI_1X, 40, 13.0 );
//	groupgetresults(Islew0_Pls0_HS_PU_chB, NUM_SITES);
//	msScaleDataAll( -1, Islew0_Pls0_HS_PU_chB, NUM_SITES );
////
//// Measure Channel C
////
//	apu12mi( GHC_APU10_GP, APU12_MI_1X, 40, 13.0 );
//	groupgetresults(Islew0_Pls0_HS_PU_chC, NUM_SITES);
//	msScaleDataAll( -1, Islew0_Pls0_HS_PU_chC, NUM_SITES );
////
//// SLEW current = 1, PULSE current = 0
////
//	//tmMap.per_enable.b.pdsp_en = 0;			// Disable the PDSP
//	//tmMap.per_enable.b.pwm_en = 0;			// Enable the PWM
//	//tmMap.per_enable.b.i2c_en = 1;			// Keep I2C enabled
//	//tmMap.per_enable.b.watchdog_en =1;		// Keep Watchdog enabled
//	//serial.write(tmMap.per_enable);
//	//serial.run();
//
//	tmMap.pwm_cfg.b.gd_pulse_current = 0;		// Set pulse current to 0
//	tmMap.pwm_cfg.b.gd_pulse_width = 7;			// Set pulse width to 7, pulse is on all the time
//	tmMap.pwm_cfg.b.slew_sel = 1;				// Set slew current to 1, 30mA setting
//	serial.write(tmMap.pwm_cfg);
//	serial.run();
//
//	//tmMap.per_enable.b.pdsp_en = 0;			// Disable the PDSP
//	//tmMap.per_enable.b.pwm_en = 1;			// Enable the PWM
//	//tmMap.per_enable.b.i2c_en = 1;			// Keep I2C enabled
//	//tmMap.per_enable.b.watchdog_en =1;		// Keep Watchdog enabled
//	//serial.write(tmMap.per_enable);
//	//serial.run();
////
//// Measure Channel A
////
//	apu12mi( GHA_APU8_GP, APU12_MI_1X, 40, 13.0 );
//	groupgetresults(Islew1_Pls0_HS_PU_chA, NUM_SITES);
//	msScaleDataAll( -1, Islew1_Pls0_HS_PU_chA, NUM_SITES );
////
//// Measure Channel B
////
//	apu12mi( GHB_APU9_GP, APU12_MI_1X, 40, 13.0 );
//	groupgetresults(Islew1_Pls0_HS_PU_chB, NUM_SITES);
//	msScaleDataAll( -1, Islew1_Pls0_HS_PU_chB, NUM_SITES );
////
//// Measure Channel C
////
//	apu12mi( GHC_APU10_GP, APU12_MI_1X, 40, 13.0 );
//	groupgetresults(Islew1_Pls0_HS_PU_chC, NUM_SITES);
//	msScaleDataAll( -1, Islew1_Pls0_HS_PU_chC, NUM_SITES );
////
//// SLEW current = 2, PULSE current = 0
////
//	//tmMap.per_enable.b.pdsp_en = 0;			// Disable the PDSP
//	//tmMap.per_enable.b.pwm_en = 0;			// Enable the PWM
//	//tmMap.per_enable.b.i2c_en = 1;			// Keep I2C enabled
//	//tmMap.per_enable.b.watchdog_en =1;		// Keep Watchdog enabled
//	//serial.write(tmMap.per_enable);
//	//serial.run();
//
//	tmMap.pwm_cfg.b.gd_pulse_current = 0;		// Set pulse current to 0
//	tmMap.pwm_cfg.b.gd_pulse_width = 7;			// Set pulse width to 7, pulse is on all the time
//	tmMap.pwm_cfg.b.slew_sel = 2;				// Set slew current to 2, 50mA setting
//	serial.write(tmMap.pwm_cfg);
//	serial.run();
//
//	//tmMap.per_enable.b.pdsp_en = 0;			// Disable the PDSP
//	//tmMap.per_enable.b.pwm_en = 1;			// Enable the PWM
//	//tmMap.per_enable.b.i2c_en = 1;			// Keep I2C enabled
//	//tmMap.per_enable.b.watchdog_en =1;		// Keep Watchdog enabled
//	//serial.write(tmMap.per_enable);
//	//serial.run();
////
//// Measure Channel A
////
//	apu12mi( GHA_APU8_GP, APU12_MI_1X, 40, 13.0 );
//	groupgetresults(Islew2_Pls0_HS_PU_chA, NUM_SITES);
//	msScaleDataAll( -1, Islew2_Pls0_HS_PU_chA, NUM_SITES );
////
//// Measure Channel B
////
//	apu12mi( GHB_APU9_GP, APU12_MI_1X, 40, 13.0 );
//	groupgetresults(Islew2_Pls0_HS_PU_chB, NUM_SITES);
//	msScaleDataAll( -1, Islew2_Pls0_HS_PU_chB, NUM_SITES );
////
//// Measure Channel C
////
//	apu12mi( GHC_APU10_GP, APU12_MI_1X, 40, 13.0 );
//	groupgetresults(Islew2_Pls0_HS_PU_chC, NUM_SITES);
//	msScaleDataAll( -1, Islew2_Pls0_HS_PU_chC, NUM_SITES );
////
//// SLEW current = 3, PULSE current = 0
////
//	//tmMap.per_enable.b.pdsp_en = 0;			// Disable the PDSP
//	//tmMap.per_enable.b.pwm_en = 0;			// Enable the PWM
//	//tmMap.per_enable.b.i2c_en = 1;			// Keep I2C enabled
//	//tmMap.per_enable.b.watchdog_en =1;		// Keep Watchdog enabled
//	//serial.write(tmMap.per_enable);
//	//serial.run();
//
//	tmMap.pwm_cfg.b.gd_pulse_current = 0;		// Set pulse current to 0
//	tmMap.pwm_cfg.b.gd_pulse_width = 7;			// Set pulse width to 7, pulse is on all the time
//	tmMap.pwm_cfg.b.slew_sel = 3;				// Set slew current to 3, 70mA setting
//	serial.write(tmMap.pwm_cfg);
//	serial.run();
//
//	//tmMap.per_enable.b.pdsp_en = 0;			// Disable the PDSP
//	//tmMap.per_enable.b.pwm_en = 1;			// Enable the PWM
//	//tmMap.per_enable.b.i2c_en = 1;			// Keep I2C enabled
//	//tmMap.per_enable.b.watchdog_en =1;		// Keep Watchdog enabled
//	//serial.write(tmMap.per_enable);
//	//serial.run();
//
////
//// Measure Channel A
////
//	apu12mi( GHA_APU8_GP, APU12_MI_1X, 40, 13.0 );
//	groupgetresults(Islew3_Pls0_HS_PU_chA, NUM_SITES);
//	msScaleDataAll( -1, Islew3_Pls0_HS_PU_chA, NUM_SITES );
////
//// Measure Channel B
////
//	apu12mi( GHB_APU9_GP, APU12_MI_1X, 40, 13.0 );
//	groupgetresults(Islew3_Pls0_HS_PU_chB, NUM_SITES);
//	msScaleDataAll( -1, Islew3_Pls0_HS_PU_chB, NUM_SITES );
////
//// Measure Channel C
////
//	apu12mi( GHC_APU10_GP, APU12_MI_1X, 40, 13.0 );
//	groupgetresults(Islew3_Pls0_HS_PU_chC, NUM_SITES);
//	msScaleDataAll( -1, Islew3_Pls0_HS_PU_chC, NUM_SITES );
////
//// Clean up to SLEW current = 0, PULSE current = 0
////
//	tmMap.per_enable.b.pdsp_en = 0;			// Disable the PDSP
//	tmMap.per_enable.b.pwm_en = 0;			// Enable the PWM
//	tmMap.per_enable.b.i2c_en = 1;			// Keep I2C enabled
//	tmMap.per_enable.b.watchdog_en =1;		// Keep Watchdog enabled
//	serial.write(tmMap.per_enable);
//	serial.run();
//
//	tmMap.pwm_cfg.b.gd_pulse_current = 0;		// Set pulse current to 0
//	tmMap.pwm_cfg.b.gd_pulse_width = 7;			// Set pulse width to 7, pulse is on all the time
//	tmMap.pwm_cfg.b.slew_sel = 0;				// Set slew current to 0, 10mA setting
//	serial.write(tmMap.pwm_cfg);
//	serial.run();
//
//	tmMap.per_enable.b.pdsp_en = 0;			// Disable the PDSP
//	tmMap.per_enable.b.pwm_en = 1;			// Enable the PWM
//	tmMap.per_enable.b.i2c_en = 1;			// Keep I2C enabled
//	tmMap.per_enable.b.watchdog_en =1;		// Keep Watchdog enabled
//	serial.write(tmMap.per_enable);
//	serial.run();
//
//// Cleanup
//	apu12set(GHA_APU8_GP, APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
//	apu12set(GHB_APU9_GP, APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
//	apu12set(GHC_APU10_GP, APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
//	lwait(2 MSEC);
//	apu12set(CA_APU3_GP, APU12_FV, 13.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
//	apu12set(CB_APU4_GP, APU12_FV, 13.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
//	apu12set(CC_APU5_GP, APU12_FV, 13.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
//
//// Log the results
//	msLogResultAll( DSIndex++, Islew0_Pls0_HS_PU_chA, NUM_SITES);
//	msLogResultAll( DSIndex++, Islew0_Pls0_HS_PU_chB, NUM_SITES);
//	msLogResultAll( DSIndex++, Islew0_Pls0_HS_PU_chC, NUM_SITES);
//	msLogResultAll( DSIndex++, Islew1_Pls0_HS_PU_chA, NUM_SITES);
//	msLogResultAll( DSIndex++, Islew1_Pls0_HS_PU_chB, NUM_SITES);
//	msLogResultAll( DSIndex++, Islew1_Pls0_HS_PU_chC, NUM_SITES);
//	msLogResultAll( DSIndex++, Islew2_Pls0_HS_PU_chA, NUM_SITES);
//	msLogResultAll( DSIndex++, Islew2_Pls0_HS_PU_chB, NUM_SITES);
//	msLogResultAll( DSIndex++, Islew2_Pls0_HS_PU_chC, NUM_SITES);
//	msLogResultAll( DSIndex++, Islew3_Pls0_HS_PU_chA, NUM_SITES);
//	msLogResultAll( DSIndex++, Islew3_Pls0_HS_PU_chB, NUM_SITES);
//	msLogResultAll( DSIndex++, Islew3_Pls0_HS_PU_chC, NUM_SITES);
//	if fastBin()	return( msSiteStat( MS_ALL ) );
//
////
////    _    ___   ___      _ _     ___                    ___ _               ___                     _   
////   | |  / __| | _ \_  _| | |___|   \ _____ __ ___ _   / __| |_____ __ __  / __|  _ _ _ _ _ ___ _ _| |_ 
////   | |__\__ \ |  _/ || | | |___| |) / _ \ V  V / ' \  \__ \ / -_) V  V / | (_| || | '_| '_/ -_) ' \  _|
////   |____|___/ |_|  \_,_|_|_|   |___/\___/\_/\_/|_||_| |___/_\___|\_/\_/   \___\_,_|_| |_| \___|_||_\__|
////                                                                                                                                                                                    
//// Already in correct test mode to measure this parameter
////
//
//// Connect APUs to GLx
////
//	gprclosek(	GLA_PIN12_APU12_GPK13, 
//				GLB_PIN13_APU13_GPK14,
//				GLC_PIN14_APU14_GPK15 );	
//	lwait(2 MSEC);
//	apu12set(GLA_APU12_GP, APU12_FV, 1.5, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
//	apu12set(GLB_APU13_GP, APU12_FV, 1.5, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
//	apu12set(GLC_APU14_GP, APU12_FV, 1.5, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
//	lwait(2 MSEC);
////
//// Measure Channel A, Slew Current=0
////
//	apu12mi( GLA_APU12_GP, APU12_MI_1X, 40, 13.0 );
//	groupgetresults(Islew0_Pls0_LS_PD_chA, NUM_SITES);
////
//// Measure Channel B, Slew Current=0
////
//	apu12mi( GLB_APU13_GP, APU12_MI_1X, 40, 13.0 );
//	groupgetresults(Islew0_Pls0_LS_PD_chB, NUM_SITES);
////
//// Measure Channel C, Slew Current=0
////
//	apu12mi( GLC_APU14_GP, APU12_MI_1X, 40, 13.0 );
//	groupgetresults(Islew0_Pls0_LS_PD_chC, NUM_SITES);
////
//// Setup SLEW current=1
////
//	tmMap.per_enable.b.pdsp_en = 0;			// Disable the PDSP
//	tmMap.per_enable.b.pwm_en = 0;			// Disable the PWM
//	tmMap.per_enable.b.i2c_en = 1;			// Keep I2C enabled
//	serial.write(tmMap.per_enable);
//	serial.run();
//
//	tmMap.pwm_cfg.b.gd_pulse_current = 0;		// Set pulse current to 0
//	tmMap.pwm_cfg.b.gd_pulse_width = 7;			// Set pulse width to 7, pulse is on all the time
//	tmMap.pwm_cfg.b.slew_sel = 1;				// Set slew current to 1, 30mA setting
//	serial.write(tmMap.pwm_cfg);
//	serial.run();
//
//	tmMap.per_enable.b.pdsp_en = 0;			// Disable the PDSP
//	tmMap.per_enable.b.pwm_en = 1;			// Enable the PWM
//	tmMap.per_enable.b.i2c_en = 1;			// Keep I2C enabled
//	serial.write(tmMap.per_enable);
//	serial.run();
////
//// Measure Channel A
////
//	apu12mi( GLA_APU12_GP, APU12_MI_1X, 40, 13.0 );
//	groupgetresults(Islew1_Pls0_LS_PD_chA, NUM_SITES);
////
//// Measure Channel B
////
//	apu12mi( GLB_APU13_GP, APU12_MI_1X, 40, 13.0 );
//	groupgetresults(Islew1_Pls0_LS_PD_chB, NUM_SITES);
////
//// Measure Channel C
////
//	apu12mi( GLC_APU14_GP, APU12_MI_1X, 40, 13.0 );
//	groupgetresults(Islew1_Pls0_LS_PD_chC, NUM_SITES);
////
//// Setup SLEW current=2
////
//	//tmMap.per_enable.b.pdsp_en = 0;			// Disable the PDSP
//	//tmMap.per_enable.b.pwm_en = 0;			// Enable the PWM
//	//tmMap.per_enable.b.i2c_en = 1;			// Keep I2C enabled
//	//serial.write(tmMap.per_enable);
//	//serial.run();
//
//	tmMap.pwm_cfg.b.gd_pulse_current = 0;		// Set pulse current to 0
//	tmMap.pwm_cfg.b.gd_pulse_width = 7;			// Set pulse width to 7, pulse is on all the time
//	tmMap.pwm_cfg.b.slew_sel = 2;				// Set slew current to 0, 10mA setting
//	serial.write(tmMap.pwm_cfg);
//	serial.run();
//
//	//tmMap.per_enable.b.pdsp_en = 0;			// Disable the PDSP
//	//tmMap.per_enable.b.pwm_en = 1;			// Enable the PWM
//	//tmMap.per_enable.b.i2c_en = 1;			// Keep I2C enabled
//	//serial.write(tmMap.per_enable);
//	//serial.run();
////
//// Measure Channel A
////
//	apu12mi( GLA_APU12_GP, APU12_MI_1X, 40, 13.0 );
//	groupgetresults(Islew2_Pls0_LS_PD_chA, NUM_SITES);
////
//// Measure Channel B
////
//	apu12mi( GLB_APU13_GP, APU12_MI_1X, 40, 13.0 );
//	groupgetresults(Islew2_Pls0_LS_PD_chB, NUM_SITES);
////
//// Measure Channel C
////
//	apu12mi( GLC_APU14_GP, APU12_MI_1X, 40, 13.0 );
//	groupgetresults(Islew2_Pls0_LS_PD_chC, NUM_SITES);
////
//// Setup SLEW current=3
////
//	//tmMap.per_enable.b.pdsp_en = 0;			// Disable the PDSP
//	//tmMap.per_enable.b.pwm_en = 0;			// Enable the PWM
//	//tmMap.per_enable.b.i2c_en = 1;			// Keep I2C enabled
//	//serial.write(tmMap.per_enable);
//	//serial.run();
//
//	tmMap.pwm_cfg.b.gd_pulse_current = 0;		// Set pulse current to 0
//	tmMap.pwm_cfg.b.gd_pulse_width = 7;			// Set pulse width to 7, pulse is on all the time
//	tmMap.pwm_cfg.b.slew_sel = 3;				// Set slew current to 0, 10mA setting
//	serial.write(tmMap.pwm_cfg);
//	serial.run();
//
//	//tmMap.per_enable.b.pdsp_en = 0;			// Disable the PDSP
//	//tmMap.per_enable.b.pwm_en = 1;			// Enable the PWM
//	//tmMap.per_enable.b.i2c_en = 1;			// Keep I2C enabled
//	//serial.write(tmMap.per_enable);
//	//serial.run();
////
//// Measure Channel A
////
//	apu12mi( GLA_APU12_GP, APU12_MI_1X, 40, 13.0 );
//	groupgetresults(Islew3_Pls0_LS_PD_chA, NUM_SITES);
////
//// Measure Channel B
////
//	apu12mi( GLB_APU13_GP, APU12_MI_1X, 40, 13.0 );
//	groupgetresults(Islew3_Pls0_LS_PD_chB, NUM_SITES);
////
//// Measure Channel C
////
//	apu12mi( GLC_APU14_GP, APU12_MI_1X, 40, 13.0 );
//	groupgetresults(Islew3_Pls0_LS_PD_chC, NUM_SITES);
//// Cleanup
//	tmMap.per_enable.b.pdsp_en = 0;			// Disable the PDSP
//	tmMap.per_enable.b.pwm_en = 0;			// Enable the PWM
//	tmMap.per_enable.b.i2c_en = 1;			// Keep I2C enabled
//	serial.write(tmMap.per_enable);
//	serial.run();
//
//	tmMap.pwm_cfg.b.gd_pulse_current = 0;		// Set pulse current to 0
//	tmMap.pwm_cfg.b.gd_pulse_width = 7;			// Set pulse width to 7, pulse is on all the time
//	tmMap.pwm_cfg.b.slew_sel = 0;				// Set slew current to 0, 10mA setting
//	serial.write(tmMap.pwm_cfg);
//	serial.run();
////
//// Log the results
//	msLogResultAll( DSIndex++, Islew0_Pls0_LS_PD_chA, NUM_SITES);
//	msLogResultAll( DSIndex++, Islew0_Pls0_LS_PD_chB, NUM_SITES);
//	msLogResultAll( DSIndex++, Islew0_Pls0_LS_PD_chC, NUM_SITES);
//	msLogResultAll( DSIndex++, Islew1_Pls0_LS_PD_chA, NUM_SITES);
//	msLogResultAll( DSIndex++, Islew1_Pls0_LS_PD_chB, NUM_SITES);
//	msLogResultAll( DSIndex++, Islew1_Pls0_LS_PD_chC, NUM_SITES);
//	msLogResultAll( DSIndex++, Islew2_Pls0_LS_PD_chA, NUM_SITES);
//	msLogResultAll( DSIndex++, Islew2_Pls0_LS_PD_chB, NUM_SITES);
//	msLogResultAll( DSIndex++, Islew2_Pls0_LS_PD_chC, NUM_SITES);
//	msLogResultAll( DSIndex++, Islew3_Pls0_LS_PD_chA, NUM_SITES);
//	msLogResultAll( DSIndex++, Islew3_Pls0_LS_PD_chB, NUM_SITES);
//	msLogResultAll( DSIndex++, Islew3_Pls0_LS_PD_chC, NUM_SITES);
//	if fastBin()	return( msSiteStat( MS_ALL ) );
////
////    _    ___   ___      _ _     ___                    ___ _               ___                     _   
////   | |  / __| | _ \_  _| | |___|   \ _____ __ ___ _   / __| |_____ __ __  / __|  _ _ _ _ _ ___ _ _| |_ 
////   | |__\__ \ |  _/ || | | |___| |) / _ \ V  V / ' \  \__ \ / -_) V  V / | (_| || | '_| '_/ -_) ' \  _|
////   |____|___/ |_|  \_,_|_|_|   |___/\___/\_/\_/|_||_| |___/_\___|\_/\_/   \___\_,_|_| |_| \___|_||_\__|
////                                                      
//// Already in correct test mode to measure this parameter
////
//// Clean up to SLEW current = 0, PULSE current = 1
////
//	tmMap.per_enable.b.pdsp_en = 0;			// Disable the PDSP
//	tmMap.per_enable.b.pwm_en = 0;			// Enable the PWM
//	tmMap.per_enable.b.i2c_en = 1;			// Keep I2C enabled
//	tmMap.per_enable.b.watchdog_en =1;		// Keep Watchdog enabled
//	serial.write(tmMap.per_enable);
//	serial.run();
//
//// Setup SLEW current (2-bits) and PULSE current (2-bits) test modes
////	tmMap.pwm_cfg.b.mode = 0;					// Set PWM Mode=0
//	tmMap.pwm_cfg.b.gd_pulse_current = 1;		// Set pulse current to 1
//	tmMap.pwm_cfg.b.gd_pulse_width = 7;			// Set pulse width to 7, pulse is on all the time
//	tmMap.pwm_cfg.b.slew_sel = 0;				// Set slew current to 0, 10mA setting
//	serial.write(tmMap.pwm_cfg);
//	serial.run();
//
//	tmMap.per_enable.b.pdsp_en = 0;			// Disable the PDSP
//	tmMap.per_enable.b.pwm_en = 1;			// Enable the PWM
//	tmMap.per_enable.b.i2c_en = 1;			// Keep I2C enabled
//	tmMap.per_enable.b.watchdog_en =1;		// Keep Watchdog enabled
//	serial.write(tmMap.per_enable);
//	serial.run();
////
//// Measure Channel A
////
//	apu12mi( GLA_APU12_GP, APU12_MI_1X, 40, 13.0 );
//	groupgetresults(Islew0_Pls1_LS_PD_chA, NUM_SITES);
////
//// Measure Channel B
////
//	apu12mi( GLB_APU13_GP, APU12_MI_1X, 40, 13.0 );
//	groupgetresults(Islew0_Pls1_LS_PD_chB, NUM_SITES);
////
//// Measure Channel C
////
//	apu12mi( GLC_APU14_GP, APU12_MI_1X, 40, 13.0 );
//	groupgetresults(Islew0_Pls1_LS_PD_chC, NUM_SITES);
////
//// Clean up to SLEW current = 0, PULSE current = 2
////
//	//tmMap.per_enable.b.pdsp_en = 0;			// Disable the PDSP
//	//tmMap.per_enable.b.pwm_en = 0;			// Enable the PWM
//	//tmMap.per_enable.b.i2c_en = 1;			// Keep I2C enabled
//	//tmMap.per_enable.b.watchdog_en =1;		// Keep Watchdog enabled
//	//serial.write(tmMap.per_enable);
//	//serial.run();
//
//// Setup SLEW current (2-bits) and PULSE current (2-bits) test modes
////	tmMap.pwm_cfg.b.mode = 0;					// Set PWM Mode=0
//	tmMap.pwm_cfg.b.gd_pulse_current = 2;		// Set pulse current to 2
//	tmMap.pwm_cfg.b.gd_pulse_width = 7;			// Set pulse width to 7, pulse is on all the time
//	tmMap.pwm_cfg.b.slew_sel = 0;				// Set slew current to 0, 10mA setting
//	serial.write(tmMap.pwm_cfg);
//	serial.run();
//
//	//tmMap.per_enable.b.pdsp_en = 0;			// Disable the PDSP
//	//tmMap.per_enable.b.pwm_en = 1;			// Enable the PWM
//	//tmMap.per_enable.b.i2c_en = 1;			// Keep I2C enabled
//	//tmMap.per_enable.b.watchdog_en =1;		// Keep Watchdog enabled
//	//serial.write(tmMap.per_enable);
//	//serial.run();
////
//// Measure Channel A
////
//	apu12mi( GLA_APU12_GP, APU12_MI_1X, 40, 13.0 );
//	groupgetresults(Islew0_Pls2_LS_PD_chA, NUM_SITES);
////
//// Measure Channel B
////
//	apu12mi( GLB_APU13_GP, APU12_MI_1X, 40, 13.0 );
//	groupgetresults(Islew0_Pls2_LS_PD_chB, NUM_SITES);
////
//// Measure Channel C
////
//	apu12mi( GLC_APU14_GP, APU12_MI_1X, 40, 13.0 );
//	groupgetresults(Islew0_Pls2_LS_PD_chC, NUM_SITES);
////
//// Clean up to SLEW current = 0, PULSE current = 3
////
//	//tmMap.per_enable.b.pdsp_en = 0;			// Disable the PDSP
//	//tmMap.per_enable.b.pwm_en = 0;			// Enable the PWM
//	//tmMap.per_enable.b.i2c_en = 1;			// Keep I2C enabled
//	//tmMap.per_enable.b.watchdog_en =1;		// Keep Watchdog enabled
//	//serial.write(tmMap.per_enable);
//	//serial.run();
//
//// Setup SLEW current (2-bits) and PULSE current (2-bits) test modes
////	tmMap.pwm_cfg.b.mode = 0;					// Set PWM Mode=0
//	tmMap.pwm_cfg.b.gd_pulse_current = 3;		// Set pulse current to 3
//	tmMap.pwm_cfg.b.gd_pulse_width = 7;			// Set pulse width to 7, pulse is on all the time
//	tmMap.pwm_cfg.b.slew_sel = 0;				// Set slew current to 0, 10mA setting
//	serial.write(tmMap.pwm_cfg);
//	serial.run();
//
//	//tmMap.per_enable.b.pdsp_en = 0;			// Disable the PDSP
//	//tmMap.per_enable.b.pwm_en = 1;			// Enable the PWM
//	//tmMap.per_enable.b.i2c_en = 1;			// Keep I2C enabled
//	//tmMap.per_enable.b.watchdog_en =1;		// Keep Watchdog enabled
//	//serial.write(tmMap.per_enable);
//	//serial.run();
////
//// Measure Channel A
////
//	apu12mi( GLA_APU12_GP, APU12_MI_1X, 40, 13.0 );
//	groupgetresults(Islew0_Pls3_LS_PD_chA, NUM_SITES);
////
//// Measure Channel B
////
//	apu12mi( GLB_APU13_GP, APU12_MI_1X, 40, 13.0 );
//	groupgetresults(Islew0_Pls3_LS_PD_chB, NUM_SITES);
////
//// Measure Channel C
////
//	apu12mi( GLC_APU14_GP, APU12_MI_1X, 40, 13.0 );
//	groupgetresults(Islew0_Pls3_LS_PD_chC, NUM_SITES);
////
//// Clean up to SLEW current = 0, PULSE current = 0
////
//	tmMap.per_enable.b.pdsp_en = 0;			// Disable the PDSP
//	tmMap.per_enable.b.pwm_en = 0;			// Enable the PWM
//	tmMap.per_enable.b.i2c_en = 1;			// Keep I2C enabled
//	tmMap.per_enable.b.watchdog_en =1;		// Keep Watchdog enabled
//	serial.write(tmMap.per_enable);
//	serial.run();
//
//// Setup SLEW current (2-bits) and PULSE current (2-bits) test modes
////	tmMap.pwm_cfg.b.mode = 0;					// Set PWM Mode=0
//	tmMap.pwm_cfg.b.gd_pulse_current = 0;		// Set pulse current to 0
//	tmMap.pwm_cfg.b.gd_pulse_width = 7;			// Set pulse width to 7, pulse is on all the time
//	tmMap.pwm_cfg.b.slew_sel = 0;				// Set slew current to 0, 10mA setting
//	serial.write(tmMap.pwm_cfg);
//	serial.run();
//
//	tmMap.per_enable.b.pdsp_en = 0;			// Disable the PDSP
//	tmMap.per_enable.b.pwm_en = 1;			// Enable the PWM
//	tmMap.per_enable.b.i2c_en = 1;			// Keep I2C enabled
//	tmMap.per_enable.b.watchdog_en =1;		// Keep Watchdog enabled
//	serial.write(tmMap.per_enable);
//	serial.run();
//
//// Cleanup
//	apu12set(GLA_APU12_GP, APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
//	apu12set(GLB_APU13_GP, APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
//	apu12set(GLC_APU14_GP, APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
//	lwait(2 MSEC);
//
/////////////////////////////
//// Log the results
//	msLogResultAll( DSIndex++, Islew0_Pls1_LS_PD_chA, NUM_SITES);
//	msLogResultAll( DSIndex++, Islew0_Pls1_LS_PD_chB, NUM_SITES);
//	msLogResultAll( DSIndex++, Islew0_Pls1_LS_PD_chC, NUM_SITES);
//	msLogResultAll( DSIndex++, Islew0_Pls2_LS_PD_chA, NUM_SITES);
//	msLogResultAll( DSIndex++, Islew0_Pls2_LS_PD_chB, NUM_SITES);
//	msLogResultAll( DSIndex++, Islew0_Pls2_LS_PD_chC, NUM_SITES);
//	msLogResultAll( DSIndex++, Islew0_Pls3_LS_PD_chA, NUM_SITES);
//	msLogResultAll( DSIndex++, Islew0_Pls3_LS_PD_chB, NUM_SITES);
//	msLogResultAll( DSIndex++, Islew0_Pls3_LS_PD_chC, NUM_SITES);
//	if fastBin()	return( msSiteStat( MS_ALL ) );
////
////    _  _ ___   ___      _ _     ___                    ___ _               ___                     _   
////   | || / __| | _ \_  _| | |___|   \ _____ __ ___ _   / __| |_____ __ __  / __|  _ _ _ _ _ ___ _ _| |_ 
////   | __ \__ \ |  _/ || | | |___| |) / _ \ V  V / ' \  \__ \ / -_) V  V / | (_| || | '_| '_/ -_) ' \  _|
////   |_||_|___/ |_|  \_,_|_|_|   |___/\___/\_/\_/|_||_| |___/_\___|\_/\_/   \___\_,_|_| |_| \___|_||_\__|
////                                                                                                       
////
//	tmMap.per_enable.b.pdsp_en = 0;			// Disable the PDSP
//	tmMap.per_enable.b.pwm_en = 0;			// Enable the PWM
//	tmMap.per_enable.b.i2c_en = 1;			// Keep I2C enabled
//	tmMap.per_enable.b.watchdog_en =1;		// Keep Watchdog enabled
//	serial.write(tmMap.per_enable);
//	serial.run();
//
//	tmMap.pwm_period_cfg.b.period = 128;		//set period to 128 --> was 1023
//	serial.write(tmMap.pwm_period_cfg);
//	serial.run();
////
//// Setup SLEW current (2-bits) and PULSE current (2-bits) test modes
////
////	tmMap.pwm_cfg.b.mode = 0;					// Set PWM Mode=0
//	tmMap.pwm_cfg.b.gd_pulse_current = 0;		// Set pulse current to 0
//	tmMap.pwm_cfg.b.gd_pulse_width = 7;			// Set pulse width to 7, pulse is on all the time
//	tmMap.pwm_cfg.b.slew_sel = 0;				// Set slew current to 0, 10mA setting
//	serial.write(tmMap.pwm_cfg);
//	serial.run();
//
//// Configure compare points for Phase A - HSON
//	tmMap.pwm_comp1a.b.comp1a = 64;
//	serial.write(tmMap.pwm_comp1a);
//	serial.run();
//
//	tmMap.pwm_comp2a.b.comp2a = 64;
//	serial.write(tmMap.pwm_comp2a);
//	serial.run();
//
//// Configure compare points for Phase B - HSON
//	tmMap.pwm_comp1b.b.comp1b = 64;
//	serial.write(tmMap.pwm_comp1b);
//	serial.run();
//
//	tmMap.pwm_comp2b.b.comp2b = 64;
//	serial.write(tmMap.pwm_comp2b);
//	serial.run();
//
//// Configure compare points for Phase C - HSON
//	tmMap.pwm_comp1c.b.comp1c = 64;
//	serial.write(tmMap.pwm_comp1c);
//	serial.run();
//
//	tmMap.pwm_comp2c.b.comp2c = 64;
//	serial.write(tmMap.pwm_comp2c);
//	serial.run();
//
//	tmMap.ftm_ft_en.b.vds_en = 0;				// Disable VDS fault
//	serial.write(tmMap.ftm_ft_en);
//	serial.run();
//
//// Enable PWM
//	tmMap.per_enable_set.b.pdsp_en = 0;				// Disable the PDSP
//	tmMap.per_enable_set.b.pwm_en = 1;				// Enable the PWM
//	tmMap.per_enable_set.b.i2c_en = 1;				// Keep I2C enabled
//	serial.write(tmMap.per_enable_set);
//	serial.run();
//	lwait(2 MSEC);
//
//	serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
//	serial.run();
//	serial.dequeue(temp_read_result);
////
//// Measure High-side Pull-Down RDSON (GHx to Sx)
//// Order is Channel A, B, and C
////
//	apu12set(GHA_APU8_GP, APU12_FV, 1.5, APU12_3p6V, APU12_200MA, APU12_PIN_TO_VI );
//	apu12set(GHB_APU9_GP, APU12_FV, 1.5, APU12_3p6V, APU12_200MA, APU12_PIN_TO_VI );
//	apu12set(GHC_APU10_GP, APU12_FV, 1.5, APU12_3p6V, APU12_200MA, APU12_PIN_TO_VI );
//
//	lwait(2 MSEC);
////
//// Measure Channel A
////
//	apu12mi( GHA_APU8_GP, APU12_MI_1X, 40, 13.0 );
//	groupgetresults(Islew0_Pls0_HS_PD_chA, NUM_SITES);
////
//// Measure Channel B
////
//	apu12mi( GHB_APU9_GP, APU12_MI_1X, 40, 13.0 );
//	groupgetresults(Islew0_Pls0_HS_PD_chB, NUM_SITES);
////
//// Measure Channel C
////
//	apu12mi( GHC_APU10_GP, APU12_MI_1X, 40, 13.0 );
//	groupgetresults(Islew0_Pls0_HS_PD_chC, NUM_SITES);
////
//// SLEW current = 1, PULSE current = 0
////
//
//	//tmMap.per_enable.b.pdsp_en = 0;			// Disable the PDSP
//	//tmMap.per_enable.b.pwm_en = 0;			// Disable the PWM
//	//tmMap.per_enable.b.i2c_en = 1;			// Keep I2C enabled
//	//serial.write(tmMap.per_enable);
//	//serial.run();
//
//	tmMap.pwm_cfg.b.gd_pulse_current = 0;		// Set pulse current to 0
//	tmMap.pwm_cfg.b.gd_pulse_width = 7;			// Set pulse width to 7, pulse is on all the time
//	tmMap.pwm_cfg.b.slew_sel = 1;				// Set slew current to 0, 10mA setting
//	serial.write(tmMap.pwm_cfg);
//	serial.run();
//
//	//tmMap.per_enable.b.pdsp_en = 0;			// Disable the PDSP
//	//tmMap.per_enable.b.pwm_en = 1;			// Enable the PWM
//	//tmMap.per_enable.b.i2c_en = 1;			// Keep I2C enabled
//	//serial.write(tmMap.per_enable);
//	//serial.run();
////
//// Measure Channel A
////
//	apu12mi( GHA_APU8_GP, APU12_MI_1X, 40, 13.0 );
//	groupgetresults(Islew1_Pls0_HS_PD_chA, NUM_SITES);
////
//// Measure Channel B
////
//	apu12mi( GHB_APU9_GP, APU12_MI_1X, 40, 13.0 );
//	groupgetresults(Islew1_Pls0_HS_PD_chB, NUM_SITES);
////
//// Measure Channel C
////
//	apu12mi( GHC_APU10_GP, APU12_MI_1X, 40, 13.0 );
//	groupgetresults(Islew1_Pls0_HS_PD_chC, NUM_SITES);
////
//// SLEW current = 2, PULSE current = 0
////
//	//tmMap.per_enable.b.pdsp_en = 0;			// Disable the PDSP
//	//tmMap.per_enable.b.pwm_en = 0;			// Enable the PWM
//	//tmMap.per_enable.b.i2c_en = 1;			// Keep I2C enabled
//	//serial.write(tmMap.per_enable);
//	//serial.run();
//
//	tmMap.pwm_cfg.b.gd_pulse_current = 0;		// Set pulse current to 0
//	tmMap.pwm_cfg.b.gd_pulse_width = 7;			// Set pulse width to 7, pulse is on all the time
//	tmMap.pwm_cfg.b.slew_sel = 2;				// Set slew current to 0, 10mA setting
//	serial.write(tmMap.pwm_cfg);
//	serial.run();
//
//	//tmMap.per_enable.b.pdsp_en = 0;			// Disable the PDSP
//	//tmMap.per_enable.b.pwm_en = 1;			// Enable the PWM
//	//tmMap.per_enable.b.i2c_en = 1;			// Keep I2C enabled
//	//serial.write(tmMap.per_enable);
//	//serial.run();
////
//// Measure Channel A
////
//	apu12mi( GHA_APU8_GP, APU12_MI_1X, 40, 13.0 );
//	groupgetresults(Islew2_Pls0_HS_PD_chA, NUM_SITES);
////
//// Measure Channel B
////
//	apu12mi( GHB_APU9_GP, APU12_MI_1X, 40, 13.0 );
//	groupgetresults(Islew2_Pls0_HS_PD_chB, NUM_SITES);
////
//// Measure Channel C
////
//	apu12mi( GHC_APU10_GP, APU12_MI_1X, 40, 13.0 );
//	groupgetresults(Islew2_Pls0_HS_PD_chC, NUM_SITES);
////
//// SLEW current = 3, PULSE current = 0
////
//	//tmMap.per_enable.b.pdsp_en = 0;			// Disable the PDSP
//	//tmMap.per_enable.b.pwm_en = 0;			// Enable the PWM
//	//tmMap.per_enable.b.i2c_en = 1;			// Keep I2C enabled
//	//serial.write(tmMap.per_enable);
//	//serial.run();
//
//	tmMap.pwm_cfg.b.gd_pulse_current = 0;		// Set pulse current to 0
//	tmMap.pwm_cfg.b.gd_pulse_width = 7;			// Set pulse width to 7, pulse is on all the time
//	tmMap.pwm_cfg.b.slew_sel = 3;				// Set slew current to 0, 10mA setting
//	serial.write(tmMap.pwm_cfg);
//	serial.run();
//
//	//tmMap.per_enable.b.pdsp_en = 0;			// Disable the PDSP
//	//tmMap.per_enable.b.pwm_en = 1;			// Enable the PWM
//	//tmMap.per_enable.b.i2c_en = 1;			// Keep I2C enabled
//	//serial.write(tmMap.per_enable);
//	//serial.run();
////
//// Measure Channel A
////
//	apu12mi( GHA_APU8_GP, APU12_MI_1X, 40, 13.0 );
//	groupgetresults(Islew3_Pls0_HS_PD_chA, NUM_SITES);
////
//// Measure Channel B
////
//	apu12mi( GHB_APU9_GP, APU12_MI_1X, 40, 13.0 );
//	groupgetresults(Islew3_Pls0_HS_PD_chB, NUM_SITES);
////
//// Measure Channel C
////
//	apu12mi( GHC_APU10_GP, APU12_MI_1X, 40, 13.0 );
//	groupgetresults(Islew3_Pls0_HS_PD_chC, NUM_SITES);
/////////////////////////////
//// Cleanup
//// SLEW current = 0, PULSE current = 0
////
//	tmMap.per_enable.b.pdsp_en = 0;			// Disable the PDSP
//	tmMap.per_enable.b.pwm_en = 0;			// Enable the PWM
//	tmMap.per_enable.b.i2c_en = 1;			// Keep I2C enabled
//	serial.write(tmMap.per_enable);
//	serial.run();
//
//	tmMap.pwm_cfg.b.gd_pulse_current = 0;		// Set pulse current to 0
//	tmMap.pwm_cfg.b.gd_pulse_width = 7;			// Set pulse width to 7, pulse is on all the time
//	tmMap.pwm_cfg.b.slew_sel = 0;				// Set slew current to 0, 10mA setting
//	serial.write(tmMap.pwm_cfg);
//	serial.run();
//
//	tmMap.per_enable.b.pdsp_en = 0;			// Disable the PDSP
//	tmMap.per_enable.b.pwm_en = 1;			// Enable the PWM
//	tmMap.per_enable.b.i2c_en = 1;			// Keep I2C enabled
//	serial.write(tmMap.per_enable);
//	serial.run();
//
//// Log the results
//	msLogResultAll( DSIndex++, Islew0_Pls0_HS_PD_chA, NUM_SITES);
//	msLogResultAll( DSIndex++, Islew0_Pls0_HS_PD_chB, NUM_SITES);
//	msLogResultAll( DSIndex++, Islew0_Pls0_HS_PD_chC, NUM_SITES);
//	msLogResultAll( DSIndex++, Islew1_Pls0_HS_PD_chA, NUM_SITES);
//	msLogResultAll( DSIndex++, Islew1_Pls0_HS_PD_chB, NUM_SITES);
//	msLogResultAll( DSIndex++, Islew1_Pls0_HS_PD_chC, NUM_SITES);
//	msLogResultAll( DSIndex++, Islew2_Pls0_HS_PD_chA, NUM_SITES);
//	msLogResultAll( DSIndex++, Islew2_Pls0_HS_PD_chB, NUM_SITES);
//	msLogResultAll( DSIndex++, Islew2_Pls0_HS_PD_chC, NUM_SITES);
//	msLogResultAll( DSIndex++, Islew3_Pls0_HS_PD_chA, NUM_SITES);
//	msLogResultAll( DSIndex++, Islew3_Pls0_HS_PD_chB, NUM_SITES);
//	msLogResultAll( DSIndex++, Islew3_Pls0_HS_PD_chC, NUM_SITES);
//	if fastBin()	return( msSiteStat( MS_ALL ) );
////    _  _ ___   ___      _ _     _   _        ___      _            ___                     _   
////   | || / __| | _ \_  _| | |___| | | |_ __  | _ \_  _| |___ ___   / __|  _ _ _ _ _ ___ _ _| |_ 
////   | __ \__ \ |  _/ || | | |___| |_| | '_ \ |  _/ || | (_-</ -_) | (_| || | '_| '_/ -_) ' \  _|
////   |_||_|___/ |_|  \_,_|_|_|    \___/| .__/ |_|  \_,_|_/__/\___|  \___\_,_|_| |_| \___|_||_\__|
////                                     |_|                                                                                                              
//// Already in correct test mode to measure this parameter
////
//// Clean up to SLEW current = 0, PULSE current = 1
////
//	tmMap.per_enable.b.pdsp_en = 0;			// Disable the PDSP
//	tmMap.per_enable.b.pwm_en = 0;			// Enable the PWM
//	tmMap.per_enable.b.i2c_en = 1;			// Keep I2C enabled
//	tmMap.per_enable.b.watchdog_en =1;		// Keep Watchdog enabled
//	serial.write(tmMap.per_enable);
//	serial.run();
//
//	tmMap.pwm_cfg.b.gd_pulse_current = 0;		// Set pulse current to 0
//	tmMap.pwm_cfg.b.gd_pulse_width = 7;			// Set pulse width to 7, pulse is on all the time
//	tmMap.pwm_cfg.b.slew_sel = 0;				// Set slew current to 0, 10mA setting
//	serial.write(tmMap.pwm_cfg);
//	serial.run();
//
//// Setup SLEW current (2-bits) and PULSE current (2-bits) test modes
////	tmMap.pwm_cfg.b.mode = 0;					// Set PWM Mode=0
//	tmMap.pwm_cfg.b.gd_pulse_current = 1;		// Set pulse current to 1
//	tmMap.pwm_cfg.b.gd_pulse_width = 7;			// Set pulse width to 7, pulse is on all the time
//	serial.write(tmMap.pwm_cfg);
//	serial.run();
//
//	tmMap.per_enable.b.pdsp_en = 0;			// Disable the PDSP
//	tmMap.per_enable.b.pwm_en = 1;			// Enable the PWM
//	tmMap.per_enable.b.i2c_en = 1;			// Keep I2C enabled
//	tmMap.per_enable.b.watchdog_en =1;		// Keep Watchdog enabled
//	serial.write(tmMap.per_enable);
//	serial.run();
////
//// Measure Channel A
////
//	apu12mi( GHA_APU8_GP, APU12_MI_1X, 40, 13.0 );
//	groupgetresults(Islew0_Pls1_HS_PD_chA, NUM_SITES);
////
//// Measure Channel B
////
//	apu12mi( GHB_APU9_GP, APU12_MI_1X, 40, 13.0 );
//	groupgetresults(Islew0_Pls1_HS_PD_chB, NUM_SITES);
////
//// Measure Channel C
////
//	apu12mi( GHC_APU10_GP, APU12_MI_1X, 40, 13.0 );
//	groupgetresults(Islew0_Pls1_HS_PD_chC, NUM_SITES);
////
//// Clean up to SLEW current = 0, PULSE current = 2
////
//	//tmMap.per_enable.b.pdsp_en = 0;			// Disable the PDSP
//	//tmMap.per_enable.b.pwm_en = 0;			// Enable the PWM
//	//tmMap.per_enable.b.i2c_en = 1;			// Keep I2C enabled
//	//tmMap.per_enable.b.watchdog_en =1;		// Keep Watchdog enabled
//	//serial.write(tmMap.per_enable);
//	//serial.run();
//
//// Setup SLEW current (2-bits) and PULSE current (2-bits) test modes
////	tmMap.pwm_cfg.b.mode = 0;					// Set PWM Mode=0
//	tmMap.pwm_cfg.b.gd_pulse_current = 2;		// Set pulse current to 2
//	tmMap.pwm_cfg.b.gd_pulse_width = 7;			// Set pulse width to 7, pulse is on all the time
//	serial.write(tmMap.pwm_cfg);
//	serial.run();
//
//	//tmMap.per_enable.b.pdsp_en = 0;			// Disable the PDSP
//	//tmMap.per_enable.b.pwm_en = 1;			// Enable the PWM
//	//tmMap.per_enable.b.i2c_en = 1;			// Keep I2C enabled
//	//tmMap.per_enable.b.watchdog_en =1;		// Keep Watchdog enabled
//	//serial.write(tmMap.per_enable);
//	//serial.run();
////
//// Measure Channel A
////
//	apu12mi( GHA_APU8_GP, APU12_MI_1X, 40, 13.0 );
//	groupgetresults(Islew0_Pls2_HS_PD_chA, NUM_SITES);
////
//// Measure Channel B
////
//	apu12mi( GHB_APU9_GP, APU12_MI_1X, 40, 13.0 );
//	groupgetresults(Islew0_Pls2_HS_PD_chB, NUM_SITES);
////
//// Measure Channel C
////
//	apu12mi( GHC_APU10_GP, APU12_MI_1X, 40, 13.0 );
//	groupgetresults(Islew0_Pls2_HS_PD_chC, NUM_SITES);
////
//// Clean up to SLEW current = 0, PULSE current = 3
////
//	//tmMap.per_enable.b.pdsp_en = 0;			// Disable the PDSP
//	//tmMap.per_enable.b.pwm_en = 0;			// Enable the PWM
//	//tmMap.per_enable.b.i2c_en = 1;			// Keep I2C enabled
//	//tmMap.per_enable.b.watchdog_en =1;		// Keep Watchdog enabled
//	//serial.write(tmMap.per_enable);
//	//serial.run();
//
//// Setup SLEW current (2-bits) and PULSE current (2-bits) test modes
////	tmMap.pwm_cfg.b.mode = 0;					// Set PWM Mode=0
//	tmMap.pwm_cfg.b.gd_pulse_current = 3;		// Set pulse current to 3
//	tmMap.pwm_cfg.b.gd_pulse_width = 7;			// Set pulse width to 7, pulse is on all the time
//	serial.write(tmMap.pwm_cfg);
//	serial.run();
//
//	//tmMap.per_enable.b.pdsp_en = 0;			// Disable the PDSP
//	//tmMap.per_enable.b.pwm_en = 1;			// Enable the PWM
//	//tmMap.per_enable.b.i2c_en = 1;			// Keep I2C enabled
//	//tmMap.per_enable.b.watchdog_en =1;		// Keep Watchdog enabled
//	//serial.write(tmMap.per_enable);
//	//serial.run();
////
//// Measure Channel A
////
//	apu12mi( GHA_APU8_GP, APU12_MI_1X, 40, 13.0 );
//	groupgetresults(Islew0_Pls3_HS_PD_chA, NUM_SITES);
////
//// Measure Channel B
////
//	apu12mi( GHB_APU9_GP, APU12_MI_1X, 40, 13.0 );
//	groupgetresults(Islew0_Pls3_HS_PD_chB, NUM_SITES);
////
//// Measure Channel C
////
//	apu12mi( GHC_APU10_GP, APU12_MI_1X, 40, 13.0 );
//	groupgetresults(Islew0_Pls3_HS_PD_chC, NUM_SITES);
////
//// Clean up to SLEW current = 0, PULSE current = 0
////
//	tmMap.per_enable.b.pdsp_en = 0;			// Disable the PDSP
//	tmMap.per_enable.b.pwm_en = 0;			// Enable the PWM
//	tmMap.per_enable.b.i2c_en = 1;			// Keep I2C enabled
//	tmMap.per_enable.b.watchdog_en =1;		// Keep Watchdog enabled
//	serial.write(tmMap.per_enable);
//	serial.run();
//
//// Setup SLEW current (2-bits) and PULSE current (2-bits) test modes
////	tmMap.pwm_cfg.b.mode = 0;					// Set PWM Mode=0
//	tmMap.pwm_cfg.b.gd_pulse_current = 0;		// Set pulse current to 0
//	tmMap.pwm_cfg.b.gd_pulse_width = 7;			// Set pulse width to 7, pulse is on all the time
//	serial.write(tmMap.pwm_cfg);
//	serial.run();
//
//	tmMap.per_enable.b.pdsp_en = 0;			// Disable the PDSP
//	tmMap.per_enable.b.pwm_en = 1;			// Enable the PWM
//	tmMap.per_enable.b.i2c_en = 1;			// Keep I2C enabled
//	tmMap.per_enable.b.watchdog_en =1;		// Keep Watchdog enabled
//	serial.write(tmMap.per_enable);
//	serial.run();
//
////Clean up
//	apu12set(GHA_APU8_GP, APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
//	apu12set(GHB_APU9_GP, APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
//	apu12set(GHC_APU10_GP, APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
//	lwait(2 MSEC);
//
//// Log the results
//	msLogResultAll( DSIndex++, Islew0_Pls1_HS_PD_chA, NUM_SITES);
//	msLogResultAll( DSIndex++, Islew0_Pls1_HS_PD_chB, NUM_SITES);
//	msLogResultAll( DSIndex++, Islew0_Pls1_HS_PD_chC, NUM_SITES);
//	msLogResultAll( DSIndex++, Islew0_Pls2_HS_PD_chA, NUM_SITES);
//	msLogResultAll( DSIndex++, Islew0_Pls2_HS_PD_chB, NUM_SITES);
//	msLogResultAll( DSIndex++, Islew0_Pls2_HS_PD_chC, NUM_SITES);
//	msLogResultAll( DSIndex++, Islew0_Pls3_HS_PD_chA, NUM_SITES);
//	msLogResultAll( DSIndex++, Islew0_Pls3_HS_PD_chB, NUM_SITES);
//	msLogResultAll( DSIndex++, Islew0_Pls3_HS_PD_chC, NUM_SITES);
//	if fastBin()	return( msSiteStat( MS_ALL ) );
//
////
////    _    ___   ___      _ _     _   _        ___ _               ___                     _   
////   | |  / __| | _ \_  _| | |___| | | |_ __  / __| |_____ __ __  / __|  _ _ _ _ _ ___ _ _| |_ 
////   | |__\__ \ |  _/ || | | |___| |_| | '_ \ \__ \ / -_) V  V / | (_| || | '_| '_/ -_) ' \  _|
////   |____|___/ |_|  \_,_|_|_|    \___/| .__/ |___/_\___|\_/\_/   \___\_,_|_| |_| \___|_||_\__|
////                                     |_|                                                     
//// Already in correct state to measure this parameter
////
//	sp100set(VBIAS_SPUA_GP, SP_FV, 13.0, SP_30V, SP_1A );
//
//	apu12set(GLA_APU12_GP, APU12_FV, 10.5, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );		// Set GLx to VBIAS-1.5V, was 11.5, went to 10.5 to et to the higher currents
//	apu12set(GLB_APU13_GP, APU12_FV, 10.5, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );		//
//	apu12set(GLC_APU14_GP, APU12_FV, 10.5, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );		//
//	lwait(2 MSEC);
////
//// Measure Channel A
////
//	apu12mi( GLA_APU12_GP, APU12_MI_1X, 40, 13.0 );
//	groupgetresults(Islew0_Pls0_LS_PU_chA, NUM_SITES);
//	msScaleDataAll( -1, Islew0_Pls0_LS_PU_chA, NUM_SITES );
////
//// Measure Channel B
////
//	apu12mi( GLB_APU13_GP, APU12_MI_1X, 40, 13.0 );
//	groupgetresults(Islew0_Pls0_LS_PU_chB, NUM_SITES);
//	msScaleDataAll( -1, Islew0_Pls0_LS_PU_chB, NUM_SITES );
////
//// Measure Channel C
////
//	apu12mi( GLC_APU14_GP, APU12_MI_1X, 40, 13.0 );
//	groupgetresults(Islew0_Pls0_LS_PU_chC, NUM_SITES);
//	msScaleDataAll( -1, Islew0_Pls0_LS_PU_chC, NUM_SITES );
////
//// Setup SLEW current=1
////
//	//tmMap.per_enable.b.pdsp_en = 0;			// Disable the PDSP
//	//tmMap.per_enable.b.pwm_en = 0;			// Disable the PWM
//	//tmMap.per_enable.b.i2c_en = 1;			// Keep I2C enabled
//	//serial.write(tmMap.per_enable);
//	//serial.run();
//
//	tmMap.pwm_cfg.b.gd_pulse_current = 0;		// Set pulse current to 0
//	tmMap.pwm_cfg.b.gd_pulse_width = 7;			// Set pulse width to 7, pulse is on all the time
//	tmMap.pwm_cfg.b.slew_sel = 1;				// Set slew current to 0, 10mA setting
//	serial.write(tmMap.pwm_cfg);
//	serial.run();
//
//	//tmMap.per_enable.b.pdsp_en = 0;			// Disable the PDSP
//	//tmMap.per_enable.b.pwm_en = 1;			// Enable the PWM
//	//tmMap.per_enable.b.i2c_en = 1;			// Keep I2C enabled
//	//serial.write(tmMap.per_enable);
//	//serial.run();
////
//// Measure Channel A
////
//	apu12mi( GLA_APU12_GP, APU12_MI_1X, 40, 13.0 );
//	groupgetresults(Islew1_Pls0_LS_PU_chA, NUM_SITES);
//	msScaleDataAll( -1, Islew1_Pls0_LS_PU_chA, NUM_SITES );
////
//// Measure Channel B
////
//	apu12mi( GLB_APU13_GP, APU12_MI_1X, 40, 13.0 );
//	groupgetresults(Islew1_Pls0_LS_PU_chB, NUM_SITES);
//	msScaleDataAll( -1, Islew1_Pls0_LS_PU_chB, NUM_SITES );
////
//// Measure Channel C
////
//	apu12mi( GLC_APU14_GP, APU12_MI_1X, 40, 13.0 );
//	groupgetresults(Islew1_Pls0_LS_PU_chC, NUM_SITES);
//	msScaleDataAll( -1, Islew1_Pls0_LS_PU_chC, NUM_SITES );
////
//// Setup SLEW current=2
////
//	//tmMap.per_enable.b.pdsp_en = 0;			// Disable the PDSP
//	//tmMap.per_enable.b.pwm_en = 0;			// Enable the PWM
//	//tmMap.per_enable.b.i2c_en = 1;			// Keep I2C enabled
//	//serial.write(tmMap.per_enable);
//	//serial.run();
//
//	tmMap.pwm_cfg.b.gd_pulse_current = 0;		// Set pulse current to 0
//	tmMap.pwm_cfg.b.gd_pulse_width = 7;			// Set pulse width to 7, pulse is on all the time
//	tmMap.pwm_cfg.b.slew_sel = 2;				// Set slew current to 0, 10mA setting
//	serial.write(tmMap.pwm_cfg);
//	serial.run();
//
//	//tmMap.per_enable.b.pdsp_en = 0;			// Disable the PDSP
//	//tmMap.per_enable.b.pwm_en = 1;			// Enable the PWM
//	//tmMap.per_enable.b.i2c_en = 1;			// Keep I2C enabled
//	//serial.write(tmMap.per_enable);
//	//serial.run();
////
//// Measure Channel A
////
//	apu12mi( GLA_APU12_GP, APU12_MI_1X, 40, 13.0 );
//	groupgetresults(Islew2_Pls0_LS_PU_chA, NUM_SITES);
//	msScaleDataAll( -1, Islew2_Pls0_LS_PU_chA, NUM_SITES );
////
//// Measure Channel B
////
//	apu12mi( GLB_APU13_GP, APU12_MI_1X, 40, 13.0 );
//	groupgetresults(Islew2_Pls0_LS_PU_chB, NUM_SITES);
//	msScaleDataAll( -1, Islew2_Pls0_LS_PU_chB, NUM_SITES );
////
//// Measure Channel C
////
//	apu12mi( GLC_APU14_GP, APU12_MI_1X, 40, 13.0 );
//	groupgetresults(Islew2_Pls0_LS_PU_chC, NUM_SITES);
//	msScaleDataAll( -1, Islew2_Pls0_LS_PU_chC, NUM_SITES );
////
//// Setup SLEW current=3
////
//	//tmMap.per_enable.b.pdsp_en = 0;			// Disable the PDSP
//	//tmMap.per_enable.b.pwm_en = 0;			// Enable the PWM
//	//tmMap.per_enable.b.i2c_en = 1;			// Keep I2C enabled
//	//serial.write(tmMap.per_enable);
//	//serial.run();
//
//	tmMap.pwm_cfg.b.gd_pulse_current = 0;		// Set pulse current to 0
//	tmMap.pwm_cfg.b.gd_pulse_width = 7;			// Set pulse width to 7, pulse is on all the time
//	tmMap.pwm_cfg.b.slew_sel = 3;				// Set slew current to 0, 10mA setting
//	serial.write(tmMap.pwm_cfg);
//	serial.run();
//
//	//tmMap.per_enable.b.pdsp_en = 0;			// Disable the PDSP
//	//tmMap.per_enable.b.pwm_en = 1;			// Enable the PWM
//	//tmMap.per_enable.b.i2c_en = 1;			// Keep I2C enabled
//	//serial.write(tmMap.per_enable);
//	//serial.run();
////
//// Measure Channel A
////
//	apu12mi( GLA_APU12_GP, APU12_MI_1X, 40, 13.0 );
//	groupgetresults(Islew3_Pls0_LS_PU_chA, NUM_SITES);
//	msScaleDataAll( -1, Islew3_Pls0_LS_PU_chA, NUM_SITES );
////
//// Measure Channel B
////
//	apu12mi( GLB_APU13_GP, APU12_MI_1X, 40, 13.0 );
//	groupgetresults(Islew3_Pls0_LS_PU_chB, NUM_SITES);
//	msScaleDataAll( -1, Islew3_Pls0_LS_PU_chB, NUM_SITES );
////
//// Measure Channel C
////
//	apu12mi( GLC_APU14_GP, APU12_MI_1X, 40, 13.0 );
//	groupgetresults(Islew3_Pls0_LS_PU_chC, NUM_SITES);
//	msScaleDataAll( -1, Islew3_Pls0_LS_PU_chC, NUM_SITES );
//
//// Log the results
//	msLogResultAll( DSIndex++, Islew0_Pls0_LS_PU_chA, NUM_SITES);
//	msLogResultAll( DSIndex++, Islew0_Pls0_LS_PU_chB, NUM_SITES);
//	msLogResultAll( DSIndex++, Islew0_Pls0_LS_PU_chC, NUM_SITES);
//	msLogResultAll( DSIndex++, Islew1_Pls0_LS_PU_chA, NUM_SITES);
//	msLogResultAll( DSIndex++, Islew1_Pls0_LS_PU_chB, NUM_SITES);
//	msLogResultAll( DSIndex++, Islew1_Pls0_LS_PU_chC, NUM_SITES);
//	msLogResultAll( DSIndex++, Islew2_Pls0_LS_PU_chA, NUM_SITES);
//	msLogResultAll( DSIndex++, Islew2_Pls0_LS_PU_chB, NUM_SITES);
//	msLogResultAll( DSIndex++, Islew2_Pls0_LS_PU_chC, NUM_SITES);
//	msLogResultAll( DSIndex++, Islew3_Pls0_LS_PU_chA, NUM_SITES);
//	msLogResultAll( DSIndex++, Islew3_Pls0_LS_PU_chB, NUM_SITES);
//	msLogResultAll( DSIndex++, Islew3_Pls0_LS_PU_chC, NUM_SITES);
//	if fastBin()	return( msSiteStat( MS_ALL ) );
//
/////////////////////////////
//// Cleanup
//	apu12set(GLA_APU12_GP, APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
//	apu12set(GLB_APU13_GP, APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
//	apu12set(GLC_APU14_GP, APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
////
//	apu12set(CA_APU3_GP, APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
//	apu12set(CB_APU4_GP, APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
//	apu12set(CC_APU5_GP, APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
////
//	apu12set(SA_APU0_GP, APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
//	apu12set(SB_APU1_GP, APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
//	apu12set(SC_APU2_GP, APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
////
//	gpropenk(	GHA_PIN8_APU8_GPK9, 
//				GHB_PIN9_APU9_GPK10,
//				GHC_PIN10_APU10_GPK11);
//	gpropenk(	SA_PIN0_APU0_GPK1,
//				SB_PIN1_APU1_GPK2,
//				SC_PIN2_APU2_GPK3 );
//	gpropenk(	CA_PIN3_APU3_GPK4,
//				CB_PIN4_APU4_GPK5,
//				CC_PIN5_APU5_GPK6,
//				GLA_PIN12_APU12_GPK13, 
//				GLB_PIN13_APU13_GPK14,
//				GLC_PIN14_APU14_GPK15 );
//	cbitopen(	SX_to_NC_or_AGND_K14);
//	lwait(2 MSEC);
//
//	dpinforce( "PWM", "-", DIG_HI_1p8, DIG_LO );
//	dpinviset( "PWM", DPIN_OFF, DIG_HI_1p8, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on PWM (SCK) 
//
//	sp100set(VBB_SPUD_GP, SP_FV, 20.0, SP_100V, SP_100MA );
//	lwait(2 MSEC);
//	sp100set(VBIAS_SPUA_GP, SP_OFF, 0.0, SP_30V, SP_1A );
//	apu12set(VIN_APU21_GP, APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
//	apu12set(VREF_APU7_GP, APU12_OFF, 0.0, APU12_3p6V, APU12_200MA, APU12_PIN_TO_VI );
//	sp100set(VBB_SPUD_GP, SP_OFF, 0.0, SP_100V, SP_500MA );
//	lwait(1 MSEC);
//
//	cbitopen(	ROSC_to_NC_or_24p9k_K59, 
//				VREF_to_NC_or_CAP_K8 );
//	gpropenm(	VBB_PIN11_SPUD_GPM12,
//		        VBIAS_PIN16_SPUA_GPM17,
//				VIN_PIN21_APU21_GPM26 );
//	gpropenk(	VREF_PIN7_APU7_GPK8 );




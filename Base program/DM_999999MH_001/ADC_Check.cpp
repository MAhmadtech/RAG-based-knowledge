#include	"includes.h"
#include <math.h>

//////////////////////////////////////////////////////////////////////
// ADC_Check.cpp
// This code tests the functionality of the ADC.
// Each input of the ADC mux is tested for proper connection:
//		5: VBG
//		4: VNEG
//		3: VTSD
//		2: VCMD PWM
//		1: VBB
//		0: CSA


// Test Function: ADC_Check
ETS_PRGFLOW_FUNC ADC_Check( int DSIndex, LPCTSTR TestLabel )
{
	CPP_TT_LOGGING(1, 1, DSIndex); // CPP_TT_LOGGING(subtest_code, overall_code, ds_index) See funtion for notes on operation. 

	test_block = ADC_CHECK_TESTS;
   
// Update test numbering information
    SetTestNumber( TestNmbr[DSIndex] );
    SetSubTestNumber( SubTestNmbr[DSIndex] ); 

	gprclosek(	GPK7_Connect_SPU_to_VBB1 );
	cbitclose(	CBIT_7_GND_to_SENN_Need_to_close_CBIT_12_as_Well,
				CBIT_12_Disconnect_SENP_and_SENN_from_DPINs_and_connect_to_other_resources,
				CBIT_17_Connect_25K_Resistor_to_1ROSC,							//connect 25K resistor to ROSC
				CBIT_33_Connect_a_100Ohm_resistor_between_SENP_and_SENN); 		//short SENN to SENP

	dpinforce( "PWM", "0", DIG_HI_3, DIG_LO ); 
	dpinviset( "PWM", DPIN_LOAD, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on PWM (SCK) 
	dpinforce( "GPBUF", "0", DIG_HI_3, DIG_LO );
	dpinviset( "GPBUF", DPIN_LOAD, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on GPBUF (SDS)

	sp100set(VBB1_SPU_GP, SP_FV, 12.0, SP_30V, SP_100MA ); //Set VBB to be 12V
	lwait(20 MSEC);

	serial.write(0x84, 0xFEED);
	serial.write(0x84, 0xDACE); 
	serial.run();

	serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
	serial.run();
	serial.dequeue(temp_read_result);

/////////////////////////////////////////////////////////////////////////////////////////////////////
// 5 VBG Voltage

	RESULTS_STR			ADC_VBG[NUM_SITES],
						ADC_VBG_Decimal[NUM_SITES],
						ADC_VNEG[NUM_SITES],
						ADC_VNEG_Decimal[NUM_SITES],
						ADC_VTSD[NUM_SITES],
						ADC_VTSD_Decimal[NUM_SITES],
						//ADC_VCMD_PWM[NUM_SITES],
						//ADC_VCMD_PWM_Decimal[NUM_SITES],
						ADC_VBB[NUM_SITES],
						ADC_VBB_Decimal[NUM_SITES],
						ADC_CSA[NUM_SITES],
						ADC_CSA_Decimal[NUM_SITES];

	double				vbg_voltage_conversion =		1.201/2050,		//Verify calculation
						vneg_voltage_conversion =		0.001/2,		//Verify calculation
						vtsd_voltage_conversion =		1.305/2228,		//Verify calculation
						vcmd_pwm_voltage_conversion =	3.46/4095,		//Verify calculation
						vbb_voltage_conversion =		12.0/474,		//Verify calculation
						csa_voltage_conversion =		1.106/1889;		//Verify calculation
	int					site;

	//unsigned int		temp_read_result[NUM_SITES];

	tmMap.per_enable.b.serial_en = 1;			// Enable serial interface
	tmMap.per_enable.b.adc_en = 1;				// Enable SARADC
	tmMap.per_enable.b.nflt_out_en = 1;			// Enable nFLT output function
	serial.write(tmMap.per_enable);
	serial.run();

	tmMap.msq_amcs_ctrl.b.amcs = 5;				// Analog Multiplexor Channel Select
	serial.write(tmMap.msq_amcs_ctrl);
	serial.run();

	tmMap.adc_ctrl.b.soc = 1;					// Start of conversion
	serial.write(tmMap.adc_ctrl);
	serial.run();

	serial.read(tmMap.adc_result); //Each bit equals about 0.58536 mV
	serial.run();
	serial.dequeue(temp_read_result);

	FOR_EACH_SITE(site)
	{
		ADC_VBG[site].value = temp_read_result[site] * vbg_voltage_conversion;
		ADC_VBG_Decimal[site].value = temp_read_result[site];
	}

/////////////////////////////////////////////////////////////////////////////////////////////////////
// 4 VNEG Voltage

	tmMap.msq_amcs_ctrl.b.amcs = 4;				// Analog Multiplexor Channel Select
	serial.write(tmMap.msq_amcs_ctrl);
	serial.run();

	tmMap.adc_ctrl.b.soc = 1;					// Start of conversion
	serial.write(tmMap.adc_ctrl);
	serial.run();

	serial.read(tmMap.adc_result);
	serial.run();
	serial.dequeue(temp_read_result);

	FOR_EACH_SITE(site)
	{
		ADC_VNEG[site].value = temp_read_result[site] * vneg_voltage_conversion;	//Should read 2 but I'm not sure what that means
		ADC_VNEG_Decimal[site].value = temp_read_result[site];
	}

/////////////////////////////////////////////////////////////////////////////////////////////////////
// 3 VTSD Voltage

	tmMap.msq_amcs_ctrl.b.amcs = 3;				// Analog Multiplexor Channel Select
	serial.write(tmMap.msq_amcs_ctrl);
	serial.run();

	tmMap.adc_ctrl.b.soc = 1;					// Start of conversion
	serial.write(tmMap.adc_ctrl);
	serial.run();

	serial.read(tmMap.adc_result);
	serial.run();
	serial.dequeue(temp_read_result);

	FOR_EACH_SITE(site)
	{
		ADC_VTSD[site].value = temp_read_result[site] * vtsd_voltage_conversion;	//Should read 2228 but I'm not sure what that means
		ADC_VTSD_Decimal[site].value = temp_read_result[site];
	}

/////////////////////////////////////////////////////////////////////////////////////////////////////
// 2 VCMD Voltage

	//tmMap.msq_amcs_ctrl.b.amcs = 2;				// Analog Multiplexor Channel Select
	//serial.write(tmMap.msq_amcs_ctrl);
	//serial.run();

	//tmMap.adc_ctrl.b.soc = 1;					// Start of conversion
	//serial.write(tmMap.adc_ctrl);
	//serial.run();

	//serial.read(tmMap.adc_result);
	//serial.run();
	//serial.dequeue(temp_read_result);

	//FOR_EACH_SITE(site)
	//{
	//	ADC_VCMD_PWM[site].value = temp_read_result[site] * vcmd_pwm_voltage_conversion;	//Should read 4095 but I'm not sure what that means
	//	ADC_VCMD_PWM_Decimal[site].value = temp_read_result[site];
	//}

/////////////////////////////////////////////////////////////////////////////////////////////////////
// 1 VBB Voltage

	tmMap.msq_amcs_ctrl.b.amcs = 1;				// Analog Multiplexor Channel Select
	serial.write(tmMap.msq_amcs_ctrl);
	serial.run();

	tmMap.adc_ctrl.b.soc = 1;					// Start of conversion
	serial.write(tmMap.adc_ctrl);
	serial.run();

	serial.read(tmMap.adc_result);
	serial.run();
	serial.dequeue(temp_read_result);

	FOR_EACH_SITE(site)
	{
		ADC_VBB[site].value = temp_read_result[site] * vbb_voltage_conversion;	//Should read 474 but I'm not sure what that means
		ADC_VBB_Decimal[site].value = temp_read_result[site];
	}

/////////////////////////////////////////////////////////////////////////////////////////////////////
// 0 CSA Voltage

	tmMap.msq_amcs_ctrl.b.amcs = 0;				// Analog Multiplexor Channel Select
	serial.write(tmMap.msq_amcs_ctrl);
	serial.run();

	tmMap.adc_ctrl.b.soc = 1;					// Start of conversion
	serial.write(tmMap.adc_ctrl);
	serial.run();

	serial.read(tmMap.adc_result);
	serial.run();
	serial.dequeue(temp_read_result);

	FOR_EACH_SITE(site)
	{
		ADC_CSA[site].value = temp_read_result[site] * vcmd_pwm_voltage_conversion;	//Should read 1889 but I'm not sure what that means
		ADC_CSA_Decimal[site].value = temp_read_result[site];
	}
	FOR_EACH_SITE(site)
	{
		msLogResult( site, DSIndex,		ADC_VBG_Decimal[site].value);
		msLogResult( site, DSIndex+1,	ADC_VNEG_Decimal[site].value);
		msLogResult( site, DSIndex+2,	ADC_VTSD_Decimal[site].value);
		//msLogResult( site, DSIndex+3,	ADC_VCMD_PWM_Decimal[site].value);
		msLogResult( site, DSIndex+4,	ADC_VBB_Decimal[site].value);
		msLogResult( site, DSIndex+5,	ADC_CSA_Decimal[site].value);
	}
	DSIndex+=6;
	SetSubTestNumber( SubTestNmbr[DSIndex] );

/////////////////////////////////////////////////////////////////////////////////////////////////////
	//Cleanup
	sp100set(VBB1_SPU_GP, SP_OFF, 0.0, SP_30V, SP_100MA ); //Set VBB to be 12V
	lwait(1 MSEC);
	gpropenk(	GPK7_Connect_SPU_to_VBB1 );
	cbitopen(	CBIT_7_GND_to_SENN_Need_to_close_CBIT_12_as_Well,
				CBIT_12_Disconnect_SENP_and_SENN_from_DPINs_and_connect_to_other_resources,
				CBIT_17_Connect_25K_Resistor_to_1ROSC,							//connect 25K resistor to ROSC
				CBIT_33_Connect_a_100Ohm_resistor_between_SENP_and_SENN); 		//short SENN to SENP

	CPP_TT_LOGGING(1, 0, DSIndex); // CPP_TT_LOGGING(subtest_code, overall_code, ds_index) See funtion for notes on operation. 

return( msSiteStat( MS_ALL ) ); // Return w/status
} // END_ETS_PRGFLOW_FUNC
// Old code, probably need to delete later

//	int			i, ii,j, site, ADC_CODE_OUT[32], ADC_CODE[NUM_SITES], cnt = 0, test_code, num_conversions = 1;
//	__int64		captCODE;
//	unsigned long	ms_write_data[NUM_SITES];
//	RESULTS_STR	DAC_MEASURED_VOUT[NUM_SITES],
//				CSAOUT[NUM_SITES],
//				VBB_MEASURE[NUM_SITES],
//				nFLT_status[NUM_SITES];
//	double		original_DACOUT, VBB_FV; 
//	char fname[40];
//	bool RAM_busy, RAM_busy_check;
//
////////////////////////////////////////////////////////////////////////
//// Setup and power on DUT
//	dpinviset( "ROSC", DPIN_OFF, 5, DPIN_8V, DPIN_8UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL ); //remove pullup on ROSC because need to measure out of ROSC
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
//	
//	sp100set(VBB_SPUD_GP, SP_FV, 20, SP_100V, SP_100MA );
//	apu12set(VBIAS_APU16_GP, APU12_FV, 12.5, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
//	apu12set(VIN_APU21_GP, APU12_FV, 5.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
//	apu12set(VREF_APU7_GP, APU12_FV, 2.0, APU12_3p6V, APU12_200MA, APU12_PIN_TO_VI );
//	lwait(1 MSEC);
//	dpinforce( "PWM", "1", DIG_HI_3, DIG_LO );
//	dpinforce( "GPBUF", "1", DIG_HI_3, DIG_LO );
//	lwait(500);
//
//	Test_Mode_Unlock();
//	lwait(1 MSEC);
//	serial.read(tmMap.hw_password_ctrl); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
//	serial.run();
//	serial.dequeue(temp_read_result);
//	tmMap.gpio_out_en.b.io_out_en = 0;				//disable open drain driver on FGRD and nFLT
//	serial.write(tmMap.gpio_out_en);
//	serial.run();
//
//
//	serial.read(tmMap.adc_cfg); 
//	serial.run();
//	serial.dequeue(temp_read_result);
//
//
//	tmMap.adc_cfg.b.smplt = 0x3F; 		
//	serial.write(tmMap.adc_cfg);
//	serial.run(); 
//
//if(0) //Setup and loading of ADC RAM BIST  Else: Run normal setup and ADC testing
//{
//	cbitclose( nFLT_PIN22_to_NC_or_QMSB_K54);
//	//Initiallize SENN to low
//	dpinforce( "SENN", "0", DIG_HI_1p8, DIG_LO );
//
//	//tmMap.per_enable.b.pdsp_en = 0; // disable PDSP (Programmable DSP)
//	//tmMap.per_enable.b.i2c_en = 1;	// Keep I2C enabled
//	//serial.write(tmMap.per_enable);
//	//serial.run(); 
//
//	////set mem_ws_cfg register to 0
//	//tmMap.mem_ws_cfg.b.ws_cpu_rom = 0;		
//	//tmMap.mem_ws_cfg.b.ws_cpu_ram = 0;		
//	//tmMap.mem_ws_cfg.b.ws_pdsp_rom = 0;	
//	//tmMap.mem_ws_cfg.b.ws_pdsp_ram = 0;	
//	//serial.write(tmMap.mem_ws_cfg);
//	//serial.run(); 
//	
//	//enable auto-increment 
//	tmMap.i2c_cfg.b.auto_inc_en = 1;		
//	serial.write(tmMap.i2c_cfg);
//	serial.run(); 
//
//	//Stop CPU
//	tmMap.system_ctrl.b.cpu_en = 0;		
//	tmMap.system_ctrl.b.cpu_rst = 0;		
//	serial.write(tmMap.system_ctrl);
//	serial.run(); 
//
//	//Configure code patcher, settings from adc_meas_dft.pdf
//	FOR_EACH_SITE(site)
//			ms_write_data[site] = 0xB54FD06F; 
//	serial.write((int)0x40AC, ms_write_data);	
//	serial.run();
//
//	//Load the RAM program to DUT from vector pattern
//	mcurun( MCU_NOANALOG, "ADC_RAM_BIST" );
//
//	//Set RAM program configuration through the sw_statusregister
//	tmMap.swStatus.b.sw_status = 0; //0: Characterization mode 1: Production Test mode 
//	serial.write(tmMap.swStatus);
//	serial.run(); 
//
//	//Restart CPU
//	tmMap.system_ctrl.b.cpu_en = 0;		
//	tmMap.system_ctrl.b.cpu_rst = 1;		
//	serial.write(tmMap.system_ctrl);
//	serial.run(); 
//
//
//	qmsset( QMSB_GP, QMS_5V , QMS_10KHZ );
//
//	//Check nFLT for ready signal every 1 msec
//	//How to make this better for multisite?
//	while(RAM_busy_check = true)
//	{
//		qmsmv(QMSB_GP, QMS_PREC, 40, 13.0 );	//measure nFLT pin
//		groupgetresults( nFLT_status, NUM_SITES );
//		
//		if ( (nFLT_status[0].value > 1.8) && (nFLT_status[1].value > 1.8) && (nFLT_status[2].value > 1.8) &&(nFLT_status[3].value > 1.8))	
//			RAM_busy_check = FALSE;
//				
//		cnt++;
//		lwait(1 MSEC);
//		if(cnt > 2000)
//		{
//			//Should we stop a device that failed to load here?
//			lwait(1 MSEC);
//		}
//	}
//	
//	//Connecitons for PIB DAC
//	cbitopen(	IDDQ_BUFFIN_to_GND_or_MTX_K3);
//	cbitclose(	DPINs_to_BUFFOUT_or_DAC_K18,
//				PWM_to_NC_or_DAC_BUFF_K22,
//				DAC_IO_to_NC_or_DUT_K37); //This connectes the DAC output to the QMSA off K21 on FT pib
//	lwait(1 MSEC);
//
//	//Set voltage on PWM pin
//	lwait(3 MSEC); //wait until voltage settles. (This wait time needs to be checked)
//	
//	//Toggle SENN to trigger ADC conversion 
//	dpinforce( "SENN", "1", DIG_HI_1p8, DIG_LO );
//	lwait(2); //small wait for debounce
//	dpinforce( "SENN", "0", DIG_HI_1p8, DIG_LO );
//
//	//Repeat
//
//
//	//Toggle SENN twice to trigger end of RAM BIST
//	dpinforce( "SENN", "1", DIG_HI_1p8, DIG_LO );
//	dpinforce( "SENN", "0", DIG_HI_1p8, DIG_LO );
//	dpinforce( "SENN", "1", DIG_HI_1p8, DIG_LO );
//	dpinforce( "SENN", "0", DIG_HI_1p8, DIG_LO );
//
//
//	//Check nFLT for ready signal every 1 msec
//	//How to make this better for multisite?
//	while(RAM_busy_check = true)
//	{
//		qmsmv(QMSB_GP, QMS_PREC, 40, 13.0 );	//measure nFLT pin
//		groupgetresults( nFLT_status, NUM_SITES );
//		
//		if ( (nFLT_status[0].value > 1.8) && (nFLT_status[1].value > 1.8) && (nFLT_status[2].value > 1.8) &&(nFLT_status[3].value > 1.8))	
//			RAM_busy_check = FALSE;
//				
//		cnt++;
//		lwait(1 MSEC);
//		if(cnt > 2000)
//		{
//			//Should we stop a device that failed to load here?
//			lwait(1 MSEC);
//		}
//	}
//
//	//Reconnect I2C and read back RAM to acquire ADC data	
//	serial.read((int)0x16D0); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
//	serial.run();
//	serial.dequeue(temp_read_result);
//	
//	cbitopen( nFLT_PIN22_to_NC_or_QMSB_K54);
//}
//else
//{
//
//}
//
//
//
//
////Setup for non RAM BIST ADC testing
//	tmMap.per_enable.b.pdsp_en = 0; // disable PDSP (Programmable DSP)
//	tmMap.per_enable.b.i2c_en = 1;	// Keep I2C enabled
//	serial.write(tmMap.per_enable);
//	serial.run(); 
//
//	tmMap.system_ctrl.b.cpu_en = 0;      // disable CPU
//	tmMap.dft_ctrl0.b.senx_dft_en = 1; // disable CSA
//	serial.write(tmMap.system_ctrl);
//	serial.write(tmMap.dft_ctrl0);
//	serial.run(); 
//
//	tmMap.analog_test0.b.ipd_tmux = 4;  //Set IPD TMUX to CSA_OUT 
//	serial.write(tmMap.analog_test0);
//	serial.run();
//	
//	tmMap.clock_cfg.b.rmod_control = 1;  //Enable oscillator internal resistor
//	tmMap.clock_cfg.b.rmod = 1;  
//	serial.write(tmMap.clock_cfg); 
//	serial.run();
//	
//	tmMap.dft_ctrl0.b.amux_en = 4;    // Enable analog mux 2 -ROSC 
//	tmMap.system_ctrl.b.cpu_en = 0;      // disable CPU
//	tmMap.dft_ctrl0.b.senx_dft_en = 1; // Current shunt sense amplifier negative/positive connection node
//	serial.write(tmMap.system_ctrl);
//	serial.write(tmMap.dft_ctrl0); 
//	serial.run();
//
//	tmMap.per_enable.b.pdsp_en = 0; // disable PDSP
//	tmMap.per_enable.b.i2c_en = 1;	// Keep I2C enabled
//	tmMap.per_enable.b.adc_en = 1;	// Enable ADC
//	serial.write(tmMap.per_enable);
//	serial.run();
//
//	//Connecitons for PIB DAC
//	cbitopen(IDDQ_BUFFIN_to_GND_or_MTX_K3);
//	cbitclose(DPINs_to_BUFFOUT_or_DAC_K18);
//	lwait(1 MSEC);
//
//
//
//mark(0);
//	PIB_DAC_UNLOCK(); //unlock DAC
//	lwait(1 MSEC);	
//my_timer = ltime(0);
//
//
////////////////////////////////////////////////////////////////////////	
////     ___ ___   _   
////    / __/ __| /_\  
////   | (__\__ \/ _ \ 
////    \___|___/_/ \_\
////                   
////CSA Section, but do we even need to test the CSA input to the ADC?
//
//if(0)  //For manual setting the CSA trim to 1.2V if trim not working yet
//{
//	tmMap.trim_cfg1.b.csa = 125;	// bi-directional 7-bit trim for Current sense Amplifier	
//	serial.write(tmMap.trim_cfg1);
//	serial.run(); 
//	lwait(500);	
//}
//
//tmMap.msq_amcs_ctrl.b.amcs = 0;			//Set CSA_OUT as ADC analog input source 
//serial.write(tmMap.msq_amcs_ctrl);
//serial.run();
//tmMap.dft_ctrl0.b.amux_en = 4;			// Enable analog mux 2 -ROSC 
//tmMap.system_ctrl.b.cpu_en = 0;			// disable CPU
//tmMap.dft_ctrl0.b.senx_dft_en = 0;		// disable CSA
//serial.write(tmMap.system_ctrl);
//serial.write(tmMap.dft_ctrl0); 
//serial.run();
//tmMap.sag_cfg.b.gain_config = 1;			// Set CSA Gain to 10 
////tmMap.sag_cfg.b.gain_config = 0;			// Set CSA Gain to 20 (default)
//serial.write(tmMap.sag_cfg);
//serial.run();
//lwait(1 MSEC);
//
//gprclosek( GPK27_QMSAL_to_GND_or_DIF);		//float QMS 
//cbitclose(	DAC_BUFF_OUT_to_PWM_or_SA_K57,  //connect PIB DAC to ADC buffer amp 
//			SENX_to_NC_or_DAC_BUFF_K20,		//connect sense input to ADC buffer amp
//			ROSC_PIN23_to_NC_or_QMSB_K55,	//connect QMSB to ROSC for measuring CSA_OUT
//			DAC_BUFF_to_NC_or_QMSA_K21);	//connect QMSA to ADC buffer amp to measure DAC input to CSA
//lwait(1 MSEC);
//
//qmsset( QMSB_GP, QMS_5V, QMS_10KHZ );
//qmsset( QMSA_GP, QMS_5V, QMS_10KHZ );
//
//
//double		CSA_Gain = 10,
//			CSA_0Vin_Offset[NUM_SITES], 
//			FullScale_Vref[NUM_SITES];
//			//code[12] = {1,2,4,8,16,32,64,128,256,512,1024,2048};
//
//FOR_EACH_SITE(site)
//{
//	//CSA_0Vin_Offset[site] = post_trim_CSA_0V[site].value;		// Should be bandgap voltage or regulated VREF?
//	FullScale_Vref[site] = 2 * post_trim_BG[site].value;	//2 * Bandgap voltage because ADC is differential
//}
//
//EN_DAC_COMP = false;  //Enable PIB DAC output error compensation routine
//
//
//					
////This little section re-checks CSA 0V offset
//if(0)
//{
//	cbitopen(	SENX_to_NC_or_DAC_BUFF_K20);
//	gprclosek(	SENN_PIN15_APU15_GPK16,
//				SENP_PIN17_APU17_GPK18);
//	lwait(1 MSEC);
//	apu12set(	SENP_APU17_GP, APU12_FV, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//	apu12set(	SENN_APU15_GP, APU12_FV, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//
//	tmMap.adc_ctrl.b.soc = 1;		//Start ADC conversion  
//	serial.write(tmMap.adc_ctrl); 
//	serial.run(); 
//	lwait(50);
//	serial.read(tmMap.adc_result);
//	serial.run();
//	serial.dequeue(temp_read_result);
//	//Measure ADC buffer input value
//	qmsmv( QMSA_GP, QMS_PREC, 40, 13.0 );
//	lwait(100);
//	groupgetresults( DAC_MEASURED_VOUT, NUM_SITES );
//	//Measure CSA output voltage (also ADC input)
//	qmsmv( QMSB_GP, QMS_PREC, 40, 50.0 );
//	lwait(100);
//	groupgetresults( CSAOUT, NUM_SITES );
//
//	apu12set(	SENP_APU17_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//	apu12set(	SENN_APU15_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//	gpropenk(	SENN_PIN15_APU15_GPK16,
//				SENP_PIN17_APU17_GPK18);
//	cbitclose(	SENX_to_NC_or_DAC_BUFF_K20);
//	lwait(1 MSEC);
//	
//	FOR_EACH_SITE(site)
//	{
//		CSA_0Vin_Offset[site] = CSAOUT[site].value;
//	}
//}
//else //Just set it to the post_trim_CSA_0V measured in Trim_Validate.cpp
//{
//	FOR_EACH_SITE(site)
//	{
//		CSA_0Vin_Offset[site] = post_trim_CSA_0V[site].value;		// Should be bandgap voltage or regulated VREF?
//	}
//}
//
//
//
//
//if(0) //tests the 12 bits of the ADC through the CSA input
//{
//	double code[12] = {2048,2049,2050,2052,2056,2064,2080,2112,2176,2304,2560,3072};
//
//	for(i=0; i<12;i++)
//	{ 
//		FOR_EACH_SITE(site)
//		{
//			DAC_VOUT[site] = (((FullScale_Vref[site]*code[i]/4096)-CSA_0Vin_Offset[site])/CSA_Gain);	//Calculates desired Vsense(PIB DAC) voltage needed to set ADC to desired code		
//			ADC_CODE[site] = 0;
//		}
//		SET_PIB_DAC_VOUT(DAC_VOUT); 
//		lwait(2 MSEC);
//
//		//Measure CSA output voltage (also ADC input) to check for error
//		for(ii=0;ii<3;ii++)
//		{
//			qmsmv( QMSB_GP, QMS_PREC, 400, 13.0 );
//			lwait(100);
//			groupgetresults( CSAOUT, NUM_SITES );
//			FOR_EACH_SITE(site)
//			{
//				DAC_VOUT[site] = DAC_VOUT[site] + ( ((FullScale_Vref[site]*code[i]/4096)-CSAOUT[site].value) / CSA_Gain); //Adjusts DAC_VOUT for error from desired CSA_VOUT to measured CSA_VOUT 
//			}
//			SET_PIB_DAC_VOUT(DAC_VOUT);
//			lwait(2 MSEC);
//		}
//
//		for(j=0; j<20;j++) //Set 'j' to convert ADC j times for averaging
//		{
//			tmMap.adc_ctrl.b.soc = 1;		//Start ADC conversion  
//			serial.write(tmMap.adc_ctrl); 
//			serial.run(); 
//			lwait(100);
//
//			serial.read(tmMap.adc_result);
//			serial.run();
//			serial.dequeue(temp_read_result);
//			
//			FOR_EACH_SITE(site)
//			{
//				ADC_CODE[site] += temp_read_result[site];
//			}
//
//		}
//
//		//Measure ADC buffer input value
//		qmsmv( QMSA_GP, QMS_PREC, 400, 13.0 );
//		lwait(100);
//		groupgetresults( DAC_MEASURED_VOUT, NUM_SITES );
//
//		//Measure CSA output voltage (also ADC input)
//		qmsmv( QMSB_GP, QMS_PREC, 400, 13.0 );
//		lwait(100);
//		groupgetresults( CSAOUT, NUM_SITES );
//
//
//
//		FOR_EACH_SITE(site)
//		{
//			msLogResult( site, DSIndex, ADC_CODE[site]/j);  //log CSA ADC value
//			msLogResult( site, DSIndex+1, DAC_VOUT[site]);  //log desired DAC VOUT value
//			msLogResult( site, DSIndex+2, DAC_MEASURED_VOUT[site].value);  //log ADC buffer input value
//			msLogResult( site, DSIndex+3, CSAOUT[site].value);  //log CSA Voltage output ADC value
//		} 
//		DSIndex = DSIndex + 4;
//		SetSubTestNumber( SubTestNmbr[DSIndex] );
//		
//
//
//
//		//Code to convert and read ADC in one vector pattern
//		//mcurun(MCU_NOANALOG, "ADC_Convert_and_Read");
//		//int countt = dpingetcapturedata( "GPBUF", DPIN_CAPTDATA, -1, NULL, 0 );
//		//INT64 datavector[32]; 
//		////PINT64 pData = &datavector; 
//		//dpingetcapturedata( "GPBUF", DPIN_CAPTDATA, 32, datavector, 0 ); 
//		//lwait(20);
//
//
//	/*	for(i = 0; i<8; i++)
//		{
//			ADC_CODE_OUT[7-i] = captCODE[i];
//			ADC_CODE_OUT[15-i] = captCODE[i+8];
//			ADC_CODE_OUT[23-i] = captCODE[i+16];
//			ADC_CODE_OUT[31-i] = captCODE[i+24];
//		}
//		*/
//
//	} //End: for(i=0; i<12;i++)
//
//	if fastBin()	return( msSiteStat( MS_ALL ) );
//} //End: if(0) //tests the 12 bits of the ADC
//else
//{
//	DSIndex = DSIndex + 48; //Skip ADC CSA 12 bit testing data logs
//	SetSubTestNumber( SubTestNmbr[DSIndex] );
//}
//
//
//
//
//
//
//
//
//if(0) //tests the ADC through VBB
//{
//	cbitopen(	SENX_to_NC_or_DAC_BUFF_K20,
//				ROSC_PIN23_to_NC_or_QMSB_K55,
//				nFLT_PIN22_to_NC_or_QMSB_K54);
//	cbitclose(	VBB_PIN11_to_NC_or_QMSB_K43);
//
//	qmsset( QMSB_GP, QMS_50V, QMS_10KHZ );
//
//	tmMap.msq_amcs_ctrl.b.amcs = 1;		//Set VBB as ADC analog input source 
//	serial.write(tmMap.msq_amcs_ctrl);
//	serial.run();
//	
//	apu12set(VBIAS_APU16_GP, APU12_FV, 11.5, APU12_30V, APU12_100MA, APU12_PIN_TO_VI ); //So VBB can go down to 12V
//	serial.read(tmMap.hw_password_ctrl); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
//	serial.run();
//	serial.dequeue(temp_read_result);
//
//	//Test the 12 bits of the ADC through VBB input (starting at bit 9 because VBB can't go too low)
//	double code2[12] = {512,513,514,516,520,528,544,576,640,768,1024,2048, };
//	for(i=0; i<12;i++)
//	{  
//		FOR_EACH_SITE(site)
//		{
//			ADC_CODE[site] = 0;
//			VBB_FV = ((FullScale_Vref[site]*code2[i])/4096)*40; //Has a 1/40 ratio from VBB to ADC input
//			
//			if(VBB_FV <= 20)
//			{
//				qmsset( QMSB_GP, QMS_20V, QMS_10KHZ );	//Set QMS to 20V range
//			}
//			else if(VBB_FV <= 50) 
//			{
//				qmsset( QMSB_GP, QMS_50V, QMS_10KHZ );	//Set QMS to 50V range
//			}
//			else if(VBB_FV <= 100) 
//			{
//				qmsset( QMSB_GP, QMS_100V, QMS_10KHZ );	//Set QMS to 100V range
//			}
//			else
//			{
//				qmsset( QMSB_GP, QMS_100V, QMS_10KHZ );
//			}
//			lwait(10 MSEC);
//			
//	
//			sp100set(SPU_list_D[site], SP_FV, VBB_FV, SP_100V, SP_100MA );  //Keep 100V range or you'll lose TM when switching ranges
//			lwait(100 MSEC);
//		
//		}
//			
//		qmsmv( QMSB_GP, QMS_PREC, 40, 13.0 );
//		lwait(100);
//		groupgetresults( VBB_MEASURE, NUM_SITES );
//		
//		int conversion_num = 1; //Convert ADC 'conversion_num' of times for averaging samples
//		for(j=0; j<conversion_num;j++) 
//		{
//			lwait (1 SEC);
//			tmMap.adc_ctrl.b.soc = 1;		//Start ADC conversion  
//			serial.write(tmMap.adc_ctrl); 
//			serial.run(); 
//			lwait(50);
//
//			serial.read(tmMap.adc_result);
//			serial.run();
//			serial.dequeue(temp_read_result);
//			
//			FOR_EACH_SITE(site)
//			{
//				ADC_CODE[site] += temp_read_result[site];
//			}
//		}	
//
//		FOR_EACH_SITE(site)
//		{
//			msLogResult( site, DSIndex, ADC_CODE[site]/j);  //log ADC code value
//			msLogResult( site, DSIndex+1, VBB_MEASURE[site].value);  //log measured VBB value
//		} 
//		DSIndex = DSIndex + 2;
//		SetSubTestNumber( SubTestNmbr[DSIndex] );
//	}
//
//	sp100set(VBB_SPUD_GP, SP_FV, 20, SP_100V, SP_100MA );  //Set VBB SPU to 100V range
//
//	//Now test the ADC for every 10V of VBB from 20V to 90V
//	double VBB_vin[8] = {20,30,40,50,60,70,80,90};
//	for(i=0; i<8;i++)
//	{ 
//		VBB_FV =  VBB_vin[i];
//		
//		if(VBB_FV <= 20)
//		{
//			qmsset( QMSB_GP, QMS_20V, QMS_10KHZ );	//Set QMS to 20V range
//		}
//		else if(VBB_FV <= 50) 
//		{
//			qmsset( QMSB_GP, QMS_50V, QMS_10KHZ );	//Set QMS to 50V range
//		}
//		else if(VBB_FV <= 100) 
//		{
//			qmsset( QMSB_GP, QMS_100V, QMS_10KHZ );	//Set QMS to 100V range
//		}
//		else
//		{
//			qmsset( QMSB_GP, QMS_100V, QMS_10KHZ );
//		}
//		lwait(10 MSEC);
//		
//		sp100set(VBB_SPUD_GP, SP_FV, VBB_FV, SP_100V, SP_100MA );  //Keep 100V range or you'll lose TM when switching ranges
//		lwait(100 MSEC);
//	
//		qmsmv( QMSB_GP, QMS_PREC, 40, 13.0 );
//		lwait(100);
//		groupgetresults( VBB_MEASURE, NUM_SITES );
//		
//		FOR_EACH_SITE(site)
//		{
//			ADC_CODE[site] = 0;
//		}
//		int conversion_num = 1; //Convert ADC 'conversion_num' of times for averaging samples
//		for(j=0; j<conversion_num;j++) 
//		{
//			lwait (1 SEC);
//			tmMap.adc_ctrl.b.soc = 1;		//Start ADC conversion  
//			serial.write(tmMap.adc_ctrl); 
//			serial.run(); 
//			lwait(50);
//
//			serial.read(tmMap.adc_result);
//			serial.run();
//			serial.dequeue(temp_read_result);
//			
//			FOR_EACH_SITE(site)
//			{
//				ADC_CODE[site] += temp_read_result[site];
//			}
//		}	
//
//		FOR_EACH_SITE(site)
//		{
//			msLogResult( site, DSIndex, ADC_CODE[site]/j);  //log ADC code value
//			msLogResult( site, DSIndex+1, VBB_MEASURE[site].value);  //log measured VBB value
//		} 
//		DSIndex = DSIndex + 2;
//		SetSubTestNumber( SubTestNmbr[DSIndex] );
//
//	}
//
//
//	sp100set(VBB_SPUD_GP, SP_FV, 20, SP_100V, SP_100MA ); //set VBB back to 20V
//	apu12set(VBIAS_APU16_GP, APU12_FV, 12.5, APU12_30V, APU12_100MA, APU12_PIN_TO_VI ); //Set VBIAS back to 12.5V
//	lwait(500);
//	cbitopen(	VBB_PIN11_to_NC_or_QMSB_K43);
//}
//else
//{
//	DSIndex = DSIndex + 40; //Skip ADC VBB testing data logs
//	SetSubTestNumber( SubTestNmbr[DSIndex] );
//}
//
//
//
//
//
//
//
//
//
//
//
//if(0) //This code runs through all the ADC codes and logs results to file, not PDS - ONLY SET UP FOR SITE 1 RIGHT NOW
//{
//	FILE	*shmoo_file;  
//	//Name the file
//	strcpy(fname,"ADC_CSA_ALL_CODES");
//	if(temperature == ROOM)
//		strcat(fname,"_Room");
//	else if(temperature == COLD)
//		strcat(fname,"_Cold");
//	else if(temperature == HOT)
//		strcat(fname,"_Hot");		 
//	strcat(fname,".csv");
//	
//	shmoo_file = fopen(fname,"w");  //Open file as a write file "w"
//
//	fprintf(shmoo_file,"ADC Code Desired, ADC Code Measured, DAC_VOUT Desired(V), VSENSE Measured(V), CSA_Vout Measured(V)\n");
//
//
//
//	for(i=0; i<4095;i++) 
//	{ 
//		FOR_EACH_SITE(site)
//		{
//			DAC_VOUT[site] = (((FullScale_Vref[site]*i/4096)-CSA_0Vin_Offset[site])/CSA_Gain);	//Calculates desired Vsense(PIB DAC) voltage needed to set ADC to desired code		
//			ADC_CODE[site] = 0;
//		}
//		SET_PIB_DAC_VOUT(DAC_VOUT); 
//		lwait(3 MSEC);
//
//		//Measure CSA output voltage (also ADC input) to check for error
//		for(ii = 0; ii <4; ii++)
//		{
//			qmsmv( QMSB_GP, QMS_PREC, 400, 13.0 );
//			lwait(100);
//			groupgetresults( CSAOUT, NUM_SITES );
//			FOR_EACH_SITE(site)
//			{
//				DAC_VOUT[site] = DAC_VOUT[site] + ( ((FullScale_Vref[site]*i/4096)-CSAOUT[site].value) / CSA_Gain); //Adjusts DAC_VOUT for error from desired CSA_VOUT to measured CSA_VOUT 
//			}
//			SET_PIB_DAC_VOUT(DAC_VOUT);
//			lwait(3 MSEC);
//		}
//		
//		num_conversions = 4;
//		for(int j=0; j<num_conversions;j++) //Can have ADC convert several times
//		{
//			tmMap.adc_ctrl.b.soc = 1;		//Start ADC conversion  
//			serial.write(tmMap.adc_ctrl); 
//			serial.run(); 
//			lwait(50);
//
//			serial.read(tmMap.adc_result);
//			serial.run();
//			serial.dequeue(temp_read_result);
//			
//			FOR_EACH_SITE(site)
//			{
//				ADC_CODE[site] += temp_read_result[site];
//			}
//
//		}
//
//		//Measure ADC buffer input value
//		qmsmv( QMSA_GP, QMS_PREC, 400, 13.0 );
//		lwait(100);
//		groupgetresults( DAC_MEASURED_VOUT, NUM_SITES ); 
//
//		//Measure CSA output voltage (also ADC input)
//		qmsmv( QMSB_GP, QMS_PREC, 400, 13.0 );
//		lwait(100);
//		groupgetresults( CSAOUT, NUM_SITES );
//
//		
//		//Log results
//		fprintf(shmoo_file,"%5i,%5i,%1.6f,%1.6f,%1.6f\n", i, ADC_CODE[0]/num_conversions, DAC_VOUT[0], DAC_MEASURED_VOUT[0].value, CSAOUT[0].value);
//	}
//	fprintf(shmoo_file,"\n\n");
//	fclose(shmoo_file);
//}
//
//
//
//
//
//
//
//if(0) //This code loops through single ADC codes (for repeatability testing) and logs results to a file, not the PDS - ONLY SET UP FOR SITE 1 RIGHT NOW
//{
//	FILE	*shmoo_file; 
//	//Name the file
//	strcpy(fname,"ADC_CSA_SINGLE_CODES");
//	if(temperature == ROOM)
//		strcat(fname,"_Room");
//	else if(temperature == COLD)
//		strcat(fname,"_Cold");
//	else if(temperature == HOT) 
//		strcat(fname,"_Hot");		 
//	strcat(fname,".csv");
//	
//	shmoo_file = fopen(fname,"w");  //Open file as a write file "w"
//
//	fprintf(shmoo_file,"ADC Code Desired, ADC Code Measured, DAC_VOUT Desired(V), VSENSE Measured(V), CSA_Vout Measured(V)\n");
//
//
//	test_code = 2100;
//	FOR_EACH_SITE(site)
//	{
//		DAC_VOUT[site] = (((FullScale_Vref[site]*test_code/4096)-CSA_0Vin_Offset[site])/CSA_Gain);	//Calculates desired Vsense(PIB DAC) voltage needed to set ADC to desired code		
//	}
//	SET_PIB_DAC_VOUT(DAC_VOUT); 
//	lwait(3 MSEC);
//
//	for(i=0; i<200;i++) 
//	{ 
//		ADC_CODE[0] = 0; ADC_CODE[1] = 0; ADC_CODE[2] = 0; ADC_CODE[3] = 0;
//		
//		//Measure CSA output voltage (also ADC input) to check for error
//		//for(ii = 0; ii <4; ii++)
//		//{
//		//	qmsmv( QMSB_GP, QMS_PREC, 40, 13.0 );
//		//	lwait(100);
//		//	groupgetresults( CSAOUT, NUM_SITES );
//		//	FOR_EACH_SITE(site)
//		//	{
//		//		DAC_VOUT[site] = DAC_VOUT[site] + ( ((FullScale_Vref[site]*test_code/4096)-CSAOUT[site].value) / CSA_Gain); //Adjusts DAC_VOUT for error from desired CSA_VOUT to measured CSA_VOUT 
//		//	}
//		//	SET_PIB_DAC_VOUT(DAC_VOUT);
//			lwait(3 MSEC);
//		//}
//
//		for(j=0; j<1;j++) //Can have ADC convert several times
//		{
//			tmMap.adc_ctrl.b.soc = 1;		//Start ADC conversion  
//			serial.write(tmMap.adc_ctrl); 
//			serial.run(); 
//			lwait(50);
//
//			serial.read(tmMap.adc_result);
//			serial.run();
//			serial.dequeue(temp_read_result);
//			
//			FOR_EACH_SITE(site)
//			{
//				ADC_CODE[site] += temp_read_result[site];
//			}
//
//		}
//
//		//Measure ADC buffer input value
//		qmsmv( QMSA_GP, QMS_PREC, 40, 13.0 );
//		lwait(100);
//		groupgetresults( DAC_MEASURED_VOUT, NUM_SITES ); 
//
//		//Measure CSA output voltage (also ADC input)
//		qmsmv( QMSB_GP, QMS_PREC, 40, 13.0 );
//		lwait(100);
//		groupgetresults( CSAOUT, NUM_SITES );
//
//		
//		//Log results
//		fprintf(shmoo_file,"%5i,%5i,%1.6f,%1.6f,%1.6f\n", test_code, ADC_CODE[0]/j, DAC_VOUT[0], DAC_MEASURED_VOUT[0].value, CSAOUT[0].value);
//	}
//	
//	test_code = 2600;
//	FOR_EACH_SITE(site)
//	{
//		DAC_VOUT[site] = (((FullScale_Vref[site]*test_code/4096)-CSA_0Vin_Offset[site])/CSA_Gain);	//Calculates desired Vsense(PIB DAC) voltage needed to set ADC to desired code		
//	}
//	SET_PIB_DAC_VOUT(DAC_VOUT); 
//	lwait(3 MSEC);
//
//	for(i=0; i<200;i++) 
//	{ 
//		ADC_CODE[0] = 0; ADC_CODE[1] = 0; ADC_CODE[2] = 0; ADC_CODE[3] = 0;
//
//		//Measure CSA output voltage (also ADC input) to check for error
//		//for(ii = 0; ii <4; ii++)
//		//{
//		//	qmsmv( QMSB_GP, QMS_PREC, 40, 13.0 );
//		//	lwait(100);
//		//	groupgetresults( CSAOUT, NUM_SITES );
//		//	FOR_EACH_SITE(site)
//		//	{
//		//		DAC_VOUT[site] = DAC_VOUT[site] + ( ((FullScale_Vref[site]*test_code/4096)-CSAOUT[site].value) / CSA_Gain); //Adjusts DAC_VOUT for error from desired CSA_VOUT to measured CSA_VOUT 
//		//	}
//		//	SET_PIB_DAC_VOUT(DAC_VOUT);
//		//	lwait(3 MSEC);
//		//}
//
//		for(j=0; j<1;j++) //Can have ADC convert several times
//		{
//			tmMap.adc_ctrl.b.soc = 1;		//Start ADC conversion  
//			serial.write(tmMap.adc_ctrl); 
//			serial.run(); 
//			lwait(20);
//
//			serial.read(tmMap.adc_result);
//			serial.run();
//			serial.dequeue(temp_read_result);
//			
//			FOR_EACH_SITE(site)
//			{
//				ADC_CODE[site] += temp_read_result[site];
//			}
//
//		}
//
//		//Measure ADC buffer input value
//		qmsmv( QMSA_GP, QMS_PREC, 40, 13.0 );
//		lwait(100);
//		groupgetresults( DAC_MEASURED_VOUT, NUM_SITES ); 
//
//		//Measure CSA output voltage (also ADC input)
//		qmsmv( QMSB_GP, QMS_PREC, 40, 13.0 );
//		lwait(100);
//		groupgetresults( CSAOUT, NUM_SITES );
//
//		
//		//Log results
//		fprintf(shmoo_file,"%5i,%5i,%1.6f,%1.6f,%1.6f\n", test_code, ADC_CODE[0]/j, DAC_VOUT[0], DAC_MEASURED_VOUT[0].value, CSAOUT[0].value);
//	}
//
//
//
//	test_code = 3000;
//	FOR_EACH_SITE(site)
//	{
//		DAC_VOUT[site] = (((FullScale_Vref[site]*test_code/4096)-CSA_0Vin_Offset[site])/CSA_Gain);	//Calculates desired Vsense(PIB DAC) voltage needed to set ADC to desired code		
//	}
//	SET_PIB_DAC_VOUT(DAC_VOUT); 
//	lwait(3 MSEC);
//	for(i=0; i<200;i++) 
//	{ 
//		ADC_CODE[0] = 0; ADC_CODE[1] = 0; ADC_CODE[2] = 0; ADC_CODE[3] = 0;
//
//		//Measure CSA output voltage (also ADC input) to check for error
//		//for(ii = 0; ii <4; ii++)
//		//{
//		//	qmsmv( QMSB_GP, QMS_PREC, 40, 13.0 );
//		//	lwait(100);
//		//	groupgetresults( CSAOUT, NUM_SITES );
//		//	FOR_EACH_SITE(site)
//		//	{
//		//		DAC_VOUT[site] = DAC_VOUT[site] + ( ((FullScale_Vref[site]*test_code/4096)-CSAOUT[site].value) / CSA_Gain); //Adjusts DAC_VOUT for error from desired CSA_VOUT to measured CSA_VOUT 
//		//	}
//		//	SET_PIB_DAC_VOUT(DAC_VOUT);
//		//	lwait(3 MSEC);
//		//}
//
//		for(j=0; j<1;j++) //Can have ADC convert several times
//		{
//			tmMap.adc_ctrl.b.soc = 1;		//Start ADC conversion  
//			serial.write(tmMap.adc_ctrl); 
//			serial.run(); 
//			lwait(20);
//
//			serial.read(tmMap.adc_result);
//			serial.run();
//			serial.dequeue(temp_read_result);
//			
//			FOR_EACH_SITE(site)
//			{
//				ADC_CODE[site] += temp_read_result[site];
//			}
//
//		}
//
//		//Measure ADC buffer input value
//		qmsmv( QMSA_GP, QMS_PREC, 40, 13.0 );
//		lwait(100);
//		groupgetresults( DAC_MEASURED_VOUT, NUM_SITES ); 
//
//		//Measure CSA output voltage (also ADC input)
//		qmsmv( QMSB_GP, QMS_PREC, 40, 13.0 );
//		lwait(100);
//		groupgetresults( CSAOUT, NUM_SITES );
//
//		
//		//Log results
//		fprintf(shmoo_file,"%5i,%5i,%1.6f,%1.6f,%1.6f\n", test_code, ADC_CODE[0]/j, DAC_VOUT[0], DAC_MEASURED_VOUT[0].value, CSAOUT[0].value);
//	}
//
//
//
//	test_code = 3400;
//	FOR_EACH_SITE(site)
//	{
//		DAC_VOUT[site] = (((FullScale_Vref[site]*test_code/4096)-CSA_0Vin_Offset[site])/CSA_Gain);	//Calculates desired Vsense(PIB DAC) voltage needed to set ADC to desired code		
//	}
//	SET_PIB_DAC_VOUT(DAC_VOUT); 
//	lwait(3 MSEC);
//	for(i=0; i<200;i++) 
//	{ 
//		ADC_CODE[0] = 0; ADC_CODE[1] = 0; ADC_CODE[2] = 0; ADC_CODE[3] = 0;
//
//		//Measure CSA output voltage (also ADC input) to check for error
//		//for(ii = 0; ii <4; ii++)
//		//{
//		//	qmsmv( QMSB_GP, QMS_PREC, 40, 13.0 );
//		//	lwait(100);
//		//	groupgetresults( CSAOUT, NUM_SITES );
//		//	FOR_EACH_SITE(site)
//		//	{
//		//		DAC_VOUT[site] = DAC_VOUT[site] + ( ((FullScale_Vref[site]*test_code/4096)-CSAOUT[site].value) / CSA_Gain); //Adjusts DAC_VOUT for error from desired CSA_VOUT to measured CSA_VOUT 
//		//	}
//		//	SET_PIB_DAC_VOUT(DAC_VOUT);
//		//	lwait(3 MSEC);
//		//}
//
//		for(j=0; j<1;j++) //Can have ADC convert several times
//		{
//			tmMap.adc_ctrl.b.soc = 1;		//Start ADC conversion  
//			serial.write(tmMap.adc_ctrl); 
//			serial.run(); 
//			lwait(20);
//
//			serial.read(tmMap.adc_result);
//			serial.run();
//			serial.dequeue(temp_read_result);
//			
//			FOR_EACH_SITE(site)
//			{
//				ADC_CODE[site] += temp_read_result[site];
//			}
//
//		}
//
//		//Measure ADC buffer input value
//		qmsmv( QMSA_GP, QMS_PREC, 40, 13.0 );
//		lwait(100);
//		groupgetresults( DAC_MEASURED_VOUT, NUM_SITES ); 
//
//		//Measure CSA output voltage (also ADC input)
//		qmsmv( QMSB_GP, QMS_PREC, 40, 13.0 );
//		lwait(100);
//		groupgetresults( CSAOUT, NUM_SITES );
//
//		
//		//Log results
//		fprintf(shmoo_file,"%5i,%5i,%1.6f,%1.6f,%1.6f\n", test_code, ADC_CODE[0]/j, DAC_VOUT[0], DAC_MEASURED_VOUT[0].value, CSAOUT[0].value);
//	}
//	
//
//	test_code = 3800;
//	FOR_EACH_SITE(site)
//	{
//		DAC_VOUT[site] = (((FullScale_Vref[site]*test_code/4096)-CSA_0Vin_Offset[site])/CSA_Gain);	//Calculates desired Vsense(PIB DAC) voltage needed to set ADC to desired code		
//	}
//	SET_PIB_DAC_VOUT(DAC_VOUT); 
//	lwait(3 MSEC);
//	for(i=0; i<200;i++) 
//	{ 
//		ADC_CODE[0] = 0; ADC_CODE[1] = 0; ADC_CODE[2] = 0; ADC_CODE[3] = 0;
//
//		//Measure CSA output voltage (also ADC input) to check for error
//		//for(ii = 0; ii <4; ii++)
//		//{
//		//	qmsmv( QMSB_GP, QMS_PREC, 40, 13.0 );
//		//	lwait(100);
//		//	groupgetresults( CSAOUT, NUM_SITES );
//		//	FOR_EACH_SITE(site)
//		//	{
//		//		DAC_VOUT[site] = DAC_VOUT[site] + ( ((FullScale_Vref[site]*test_code/4096)-CSAOUT[site].value) / CSA_Gain); //Adjusts DAC_VOUT for error from desired CSA_VOUT to measured CSA_VOUT 
//		//	}
//		//	SET_PIB_DAC_VOUT(DAC_VOUT);
//		//	lwait(3 MSEC);
//		//}
//
//		for(j=0; j<1;j++) //Can have ADC convert several times
//		{
//			tmMap.adc_ctrl.b.soc = 1;		//Start ADC conversion  
//			serial.write(tmMap.adc_ctrl); 
//			serial.run(); 
//			lwait(20);
//
//			serial.read(tmMap.adc_result);
//			serial.run();
//			serial.dequeue(temp_read_result);
//			
//			FOR_EACH_SITE(site)
//			{
//				ADC_CODE[site] += temp_read_result[site];
//			}
//
//		}
//
//		//Measure ADC buffer input value
//		qmsmv( QMSA_GP, QMS_PREC, 40, 13.0 );
//		lwait(100);
//		groupgetresults( DAC_MEASURED_VOUT, NUM_SITES ); 
//
//		//Measure CSA output voltage (also ADC input)
//		qmsmv( QMSB_GP, QMS_PREC, 40, 13.0 );
//		lwait(100);
//		groupgetresults( CSAOUT, NUM_SITES );
//
//		
//		//Log results
//		fprintf(shmoo_file,"%5i,%5i,%1.6f,%1.6f,%1.6f\n", test_code, ADC_CODE[0]/j, DAC_VOUT[0], DAC_MEASURED_VOUT[0].value, CSAOUT[0].value);
//	}
//	fprintf(shmoo_file,"\n\n"); 		
//
//	fclose(shmoo_file);
//}
//
//
////Loop VBB and TSD ADC Inputs
//if(0)
//{
//	FILE	*shmoo_file; 
//	//Name the file
//	strcpy(fname,"ADC_VBB_TSD_VREF_TempCo");
//	strcat(fname,".csv");
//
//	shmoo_file = fopen(fname,"w");  //Open file as a write file "w"
//
//	fprintf(shmoo_file,"Temperature, ADC Input, ADC Code\n");
//
//	string temperature = "25";
//
//	//VBB
//	string label = "VBB";
//	tmMap.msq_amcs_ctrl.b.amcs = 1;		//Set VBB as ADC analog input source 
//	serial.write(tmMap.msq_amcs_ctrl);
//	serial.run();
//
//	for(i=0; i<40;i++) //Set number of measurements
//	{ 
//		tmMap.adc_ctrl.b.soc = 1;			//Start ADC conversion  
//		serial.write(tmMap.adc_ctrl); 
//		serial.run();
//		lwait(1 MSEC);
//		serial.read(tmMap.adc_result);
//		serial.run();
//		serial.dequeue(temp_read_result);
//		lwait(1 MSEC);
//
//		fprintf(shmoo_file,"%s,%s,%5i\n", temperature.c_str(), label.c_str(), temp_read_result[0]);
//	}	
//
//	//TSD
//	label = "TSD";
//	tmMap.msq_amcs_ctrl.b.amcs = 3;		//Set TSD as ADC analog input source 
//	serial.write(tmMap.msq_amcs_ctrl);
//	serial.run();
//
//	for(i=0; i<40;i++) //Set number of measurements
//	{ 
//		tmMap.adc_ctrl.b.soc = 1;			//Start ADC conversion  
//		serial.write(tmMap.adc_ctrl); 
//		serial.run();
//		lwait(1 MSEC);
//		serial.read(tmMap.adc_result);
//		serial.run();
//		serial.dequeue(temp_read_result);
//		lwait(1 MSEC);
//
//		fprintf(shmoo_file,"%s,%s,%5i\n", temperature.c_str(), label.c_str(), temp_read_result[0]);
//	}
//
//	//VREF
//	label = "VREF";
//	tmMap.msq_amcs_ctrl.b.amcs = 5;		//Set VREF as ADC analog input source 
//	serial.write(tmMap.msq_amcs_ctrl);
//	serial.run();
////	lwait(1 MSEC);
//
//	for(i=0; i<40;i++) //Set number of measurements
//	{ 
//		tmMap.adc_ctrl.b.soc = 1;			//Start ADC conversion  
//		serial.write(tmMap.adc_ctrl); 
//		serial.run();
//		lwait(1 MSEC);
//		serial.read(tmMap.adc_result);
//		serial.run();
//		serial.dequeue(temp_read_result);
//		lwait(1 MSEC);
//
//		fprintf(shmoo_file,"%s,%s,%5i\n", temperature.c_str(), label.c_str(), temp_read_result[0]);
//	}	
//
//
//	fprintf(shmoo_file,"\n\n"); 		
//	fclose(shmoo_file);
//}
//
//
//
//
//
//
////Loop VREF Input
//if(0)
//{
//	FILE	*shmoo_file; 
//	//Name the file
//	strcpy(fname,"ADC_VREF_Repeat");
//	if(temperature == ROOM)
//		strcat(fname,"_Room");
//	else if(temperature == COLD)
//		strcat(fname,"_Cold");
//	else if(temperature == HOT) 
//		strcat(fname,"_Hot");		 
//	strcat(fname,".csv");
//
//	shmoo_file = fopen(fname,"w");  //Open file as a write file "w"
//
//	fprintf(shmoo_file,"Input, Count, ADC Code\n");
//
//	//Loop VREF
//	string label = "VREF";
//	tmMap.msq_amcs_ctrl.b.amcs = 5;		//Set VREF as ADC analog input source 
//	serial.write(tmMap.msq_amcs_ctrl);
//	serial.run();
////	lwait(1 MSEC);
//
//	for(i=0; i<200;i++) 
//	{ 
//		tmMap.adc_ctrl.b.soc = 1;			//Start ADC conversion  
//		serial.write(tmMap.adc_ctrl); 
//		serial.run();
//		lwait(1 MSEC);
//		serial.read(tmMap.adc_result);
//		serial.run();
//		serial.dequeue(temp_read_result);
//
//		fprintf(shmoo_file,"%s,%5i,%5i\n", label.c_str(), i, temp_read_result[0]);
//	}	
//
//	fprintf(shmoo_file,"\n\n"); 		
//	fclose(shmoo_file);
//}
//
//
//
//
////DAC error check, ramps through DAC codes
////DAC codes:	-131072 to 13107
//if(0)
//{
//	cbitopen(	SENX_to_NC_or_DAC_BUFF_K20,		//disconnect sense input to ADC buffer amp
//				DAC_BUFF_to_NC_or_QMSA_K21);	//disconnect QMSA to ADC buffer amp to measure DAC input to CSA
//
//	cbitclose(DAC_IO_to_NC_or_DUT_K37);
//
//	//Name the file
//	//strcpy(fname,"RAW_DAC_CHAR_");
//	//if(temperature == ROOM)
//	//	strcat(fname,"_Room");
//	//else if(temperature == COLD)
//	//	strcat(fname,"_Cold");
//	//else if(temperature == HOT)
//	//	strcat(fname,"_Hot");		
//	//strcat(fname,".csv");
//	//
//	//shmoo_file = fopen(fname,"w");  //Open file as a write file "w"
//
//	//fprintf(shmoo_file,"DAC Code, Measured DAC Vout\n");
//	////fprintf(shmoo_file,"DAC Vout, Measured Error\n");
//
//	//	FILE	*VREFP_shmoo_file;
//	//strcpy(fname,"Max_DAC_VOut");
//	//if(temperature == ROOM)
//	//	strcat(fname,"_Room");
//	//else if(temperature == COLD)
//	//	strcat(fname,"_Cold");
//	//else if(temperature == HOT)
//	//	strcat(fname,"_Hot");		
//	//strcat(fname,".csv");
//	//
//	//VREFP_shmoo_file = fopen(fname,"w");  //Open file as a write file "w"
//
//	//fprintf(VREFP_shmoo_file,"DAC Code, Measured Max DAC Vout\n");
//
//	//	FILE	*VREFN_shmoo_file;
//	//strcpy(fname,"Min_DAC_VOut");
//	//if(temperature == ROOM)
//	//	strcat(fname,"_Room");
//	//else if(temperature == COLD)
//	//	strcat(fname,"_Cold");
//	//else if(temperature == HOT)
//	//	strcat(fname,"_Hot");		
//	//strcat(fname,".csv");
//	//
//	//VREFN_shmoo_file = fopen(fname,"w");  //Open file as a write file "w"
//
//	//fprintf(VREFN_shmoo_file,"DAC Code, Measured Min DAC Vout\n");
//	
//	FILE	*DAC_repeatability_shmoo_file; 
//	strcpy(fname,"Repeatability_DAC_CHAR_");
//	if(temperature == ROOM)
//		strcat(fname,"_Room");
//	else if(temperature == COLD)
//		strcat(fname,"_Cold");
//	else if(temperature == HOT)
//		strcat(fname,"_Hot");		
//	strcat(fname,".csv");
//	
//	DAC_repeatability_shmoo_file = fopen(fname,"w");  //Open file as a write file "w"
//
//	fprintf(DAC_repeatability_shmoo_file,"DAC Code, Measured DAC Vout\n");
//	
//
//
//	
//	EN_DAC_COMP = false;  //Enable PIB DAC output error compensation routine
//
////		for(i=-1000; i<1000;i++)
//	for(i=-1310; i<1310;i++)	
//	{
//		//DAC_CODE_IN[0] = i*100;	
//		//WRITE_RAW_PIB_DAC_CODE(DAC_CODE_IN); 
//		//
//		//
//		////DAC_VOUT[0] = 0.005*i;
//		////SET_PIB_DAC_VOUT(DAC_VOUT); 
//		//lwait(10);
//		//
//		//qmsmv( QMSA_GP, QMS_PREC, 40, 13.0 );
//		//lwait(50);
//		//groupgetresults( DAC_MEASURED_VOUT, NUM_SITES );
//		
//		//Log results
//	//	fprintf(shmoo_file,"%8i, %2.8f\n", DAC_CODE_IN[0], DAC_MEASURED_VOUT[0].value);
//		//fprintf(shmoo_file,"%2.8f, %2.8f\n", DAC_VOUT[0], DAC_VOUT[0]-DAC_MEASURED_VOUT[0].value);
//
//
//
//		//DAC_CODE_IN[0] = 999999;   //set to max DAC output	
//		//WRITE_RAW_PIB_DAC_CODE(DAC_CODE_IN); 
//		//lwait(10);
//		//
//		//qmsmv( QMSA_GP, QMS_PREC, 40, 13.0 );
//		//lwait(50);
//		//groupgetresults( DAC_MEASURED_VOUT, NUM_SITES );
//		//
//		////Log results
//		//DAC_CODE_IN[0] = i*100;
//		//fprintf(VREFP_shmoo_file,"%8i, %2.8f\n", DAC_CODE_IN[0], DAC_MEASURED_VOUT[0].value);
//		//
//		//
//		//DAC_CODE_IN[0] = -999999;   //set to min DAC output	
//		//WRITE_RAW_PIB_DAC_CODE(DAC_CODE_IN); 
//		//lwait(10);
//		//
//		//qmsmv( QMSA_GP, QMS_PREC, 40, 13.0 );
//		//lwait(50);
//		//groupgetresults( DAC_MEASURED_VOUT, NUM_SITES );
//		//
//		////Log results
//		//DAC_CODE_IN[0] = i*100;
//		//fprintf(VREFN_shmoo_file,"%8i, %2.8f\n", DAC_CODE_IN[0], DAC_MEASURED_VOUT[0].value);
//
//
//
//		DAC_CODE_IN[0] = 7000;   //set to max DAC output	
//		WRITE_RAW_PIB_DAC_CODE(DAC_CODE_IN); 
//		lwait(10);
//		
//		qmsmv( QMSA_GP, QMS_PREC, 40, 13.0 );
//		lwait(50);
//		groupgetresults( DAC_MEASURED_VOUT, NUM_SITES );
//		
//		//Log results
//		fprintf(DAC_repeatability_shmoo_file,"%8i, %2.8f\n", DAC_CODE_IN[0], DAC_MEASURED_VOUT[0].value);
//
//
//	}
//	//fprintf(shmoo_file,"\n\n");
//	//fclose(shmoo_file);
//
//	//fprintf(VREFP_shmoo_file,"\n\n");
//	//fclose(VREFP_shmoo_file);
//
//	//fprintf(VREFN_shmoo_file,"\n\n");
//	//fclose(VREFN_shmoo_file);
//	
//	fprintf(DAC_repeatability_shmoo_file,"\n\n");
//	fclose(DAC_repeatability_shmoo_file);
//	
//	cbitopen(DAC_IO_to_NC_or_DUT_K37);
//} // End: //DAC error check, ramps through DAC codes
//
//mark(0);
//my_timer = ltime(0);
//
//DAC_VOUT[0] = 0.0;				//desired DAC output voltage 
//SET_PIB_DAC_VOUT(DAC_VOUT); 
//lwait(10);
//
//
//
//
//
////for(i = 0; i < 50; i++) //250
////{
////	//DAC_VOUT[0] = (double)i/50; //desired DAC output voltage  
////	DAC_VOUT[0] = 0.005;
////	original_DACOUT = DAC_VOUT[0];
////	SET_PIB_DAC_VOUT(DAC_VOUT); 
////	lwait(10);
//
////	qmsmv( QMSA_GP, QMS_PREC, 40, 13.0 );
////	groupgetresults( DAC_MEASURED_VOUT, NUM_SITES );
//
////	qmsmv( QMSB_GP, QMS_PREC, 40, 13.0 );
////	groupgetresults( CSAOUT, NUM_SITES );
//
////	tmMap.adc_ctrl.b.soc = 1;  //Start ADC conversion  
////	serial.write(tmMap.adc_ctrl);
////	serial.run();
////	lwait(20);
//
////	serial.read(tmMap.adc_result);
////	serial.run();
////	serial.dequeue(temp_read_result);
//
////	FOR_EACH_SITE(site)
////	{
////		//msLogResult( site, DSIndex++, 1000*(original_DACOUT-DAC_MEASURED_VOUT[site].value)); //log the error between desired and measured voltage
////		msLogResult( site, DSIndex++, 1000*DAC_MEASURED_VOUT[site].value);  //Log just the DAC output
////		msLogResult( site, DSIndex++, CSAOUT[site].value);  //log CSAOUT voltage from ROSC pin
////		msLogResult( site, DSIndex++, temp_read_result[site]);  //log ADC result
////	}	
////}
////mytimer = ltime(0);
//
//
////Cleanup
//tmMap.dft_ctrl0.b.amux_en = 0;		// Disable analog mux 2 -ROSC 
//tmMap.system_ctrl.b.cpu_en = 0;		// disable CPU
//tmMap.dft_ctrl0.b.senx_dft_en = 1;	// disable CSA
//serial.write(tmMap.system_ctrl);
//serial.write(tmMap.dft_ctrl0); 
//serial.run();
//
//gpropenk(GPK27_QMSAL_to_GND_or_DIF);		//QMS_L back to GND 
//cbitopen(	DAC_BUFF_OUT_to_PWM_or_SA_K57,	//connect PIB DAC to ADC buffer amp 
//			SENX_to_NC_or_DAC_BUFF_K20,		//connect sense input to ADC buffer amp
//			ROSC_PIN23_to_NC_or_QMSB_K55,	//connect QMSB to ROSC for measuring CSA_OUT
//			DAC_BUFF_to_NC_or_QMSA_K21);	//connect QMSA to ADC buffer amp to measure DAC input to CSA 
//lwait(1 MSEC);
//
//// End CSA_OUT input 
//// 
//	
//
////////////////////////////////////////////////////////////////////////
////   __   _____ ___ 
////   \ \ / / _ ) _ )
////    \ V /| _ \ _ \
////     \_/ |___/___/
////                  
//tmMap.msq_amcs_ctrl.b.amcs = 1;		//Set VBB as ADC analog input source 
//serial.write(tmMap.msq_amcs_ctrl);
//serial.run();
//
//tmMap.adc_ctrl.b.soc = 1;			//Start ADC conversion  
//serial.write(tmMap.adc_ctrl); 
//serial.run();
//lwait(20);
//
//serial.read(tmMap.adc_result);
//serial.run();
//serial.dequeue(temp_read_result);
//
//FOR_EACH_SITE(site)
//{
//	msLogResult( site, DSIndex, temp_read_result[site]);  //log VBB ADC value. Should be (VBB/40)/(2*BandGap/(2^12))
//}
//DSIndex = DSIndex + 1;
//SetSubTestNumber( SubTestNmbr[DSIndex] );
//if fastBin()	return( msSiteStat( MS_ALL ) );
//
////End VBB ADC input
////
//
//
////////////////////////////////////////////////////////////////////////
////    _____      ____  __     __  ___ ___ ___    ___ ___ _  _ 
////   | _ \ \    / /  \/  |   / / / __| _ \   \  | _ \_ _| \| |
////   |  _/\ \/\/ /| |\/| |  / /  \__ \  _/ |) | |  _/| || .` |
////   |_|   \_/\_/ |_|  |_| /_/   |___/_| |___/  |_| |___|_|\_|
////                                                            
//tmMap.msq_amcs_ctrl.b.amcs = 2;			//Set PWM/SPD pin as ADC analog input source
//serial.write(tmMap.msq_amcs_ctrl);
//serial.run();
//
//////release PWM pin so DAC can send voltage to it
////dpinforce( "PWM", "1", DIG_HI_1p8, DIG_LO , MS_ALL );
////dpinviset( "PWM", DPIN_OFF, DIG_HI_1p8, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	// remove pullup on PWM (SCK) 
//
//////cbitopen(DAC_BUFF_OUT_to_PWM_or_SA_K57);
//
////cbitclose(PWM_to_NC_or_DAC_BUFF_K22);
////lwait(1 MSEC);
//
////DAC_VOUT[0] = 2;				//desired DAC output voltage 
////SET_PIB_DAC_VOUT(DAC_VOUT); 
////lwait(10);
//
//tmMap.adc_ctrl.b.soc = 1;		//Start ADC conversion  
//serial.write(tmMap.adc_ctrl); 
//serial.run();
//lwait(20);
//serial.read(tmMap.adc_result);
//serial.run();
//serial.dequeue(temp_read_result);
//
////DAC_VOUT[0] = 0.0;				//desired DAC output voltage 
////SET_PIB_DAC_VOUT(DAC_VOUT); 
////lwait(10);
//
//FOR_EACH_SITE(site)
//{
//	msLogResult( site, DSIndex, temp_read_result[site]);    //log PWM/SPD ADC value
//}
//DSIndex = DSIndex + 1;
//SetSubTestNumber( SubTestNmbr[DSIndex] );
//if fastBin()	return( msSiteStat( MS_ALL ) );
//
////Cleanup
////cbitopen(PWM_to_NC_or_DAC_BUFF_K22);
////lwait(1 MSEC);
////	dpinviset( "PWM", DPIN_LOAD, DIG_HI_1p8, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	// pullup on PWM (SCK) 
////dpinforce( "PWM", "1", DIG_HI_1p8, DIG_LO , MS_ALL );
//
////End PWM/SPD input
////
//
//
//
////////////////////////////////////////////////////////////////////////
////    _____ ___ ___  
////   |_   _/ __|   \ 
////     | | \__ \ |) |
////     |_| |___/___/ 
////                   
//tmMap.msq_amcs_ctrl.b.amcs = 3;		//Set TSD as ADC analog input source 
//serial.write(tmMap.msq_amcs_ctrl);
//serial.run();
//
//tmMap.adc_ctrl.b.soc = 1;			//Start ADC conversion  
//serial.write(tmMap.adc_ctrl); 
//serial.run();
//lwait(20);
//
//serial.read(tmMap.adc_result);
//serial.run();
//serial.dequeue(temp_read_result);
//
//FOR_EACH_SITE(site)
//{
//	msLogResult( site, DSIndex, temp_read_result[site]);	//log TSD ADC value
//}
//DSIndex = DSIndex + 1;
//SetSubTestNumber( SubTestNmbr[DSIndex] );
//if fastBin()	return( msSiteStat( MS_ALL ) );
//
////End TSD ADC input
////
//
//
////////////////////////////////////////////////////////////////////////
////    _  _ _____ ___ 
////   | \| |_   _/ __|
////   | .` | | || (__ 
////   |_|\_| |_| \___|
////                   
//
//if(product == 1)
//{
//	tmMap.msq_amcs_ctrl.b.amcs = 4;		 //Set NTC as ADC analog input source 
//	serial.write(tmMap.msq_amcs_ctrl);
//	serial.run(); 
//
//	tmMap.adc_ctrl.b.soc = 1;			//Start ADC conversion  
//	serial.write(tmMap.adc_ctrl); 
//	serial.run();
//	lwait(20);
//	serial.read(tmMap.adc_result);
//	serial.run();
//	serial.dequeue(temp_read_result);
//	
//	FOR_EACH_SITE(site)
//	{
//		msLogResult( site, DSIndex, temp_read_result[site]);  //log NTC ADC value
//	}
//	DSIndex = DSIndex + 1;
//	SetSubTestNumber( SubTestNmbr[DSIndex] );
//	if fastBin()	return( msSiteStat( MS_ALL ) );
//}	
//else
//{
//	DSIndex = DSIndex+1;
//	SetSubTestNumber( SubTestNmbr[DSIndex] );
//	if fastBin()	return( msSiteStat( MS_ALL ) );
//}
////End VBG ADC input
////
//
//
////////////////////////////////////////////////////////////////////////
////   __   _____ ___ ___ 
////   \ \ / / _ \ __| __|
////    \ V /|   / _|| _| 
////     \_/ |_|_\___|_|  
////                      
//tmMap.msq_amcs_ctrl.b.amcs = 5;		//Set VREF as ADC analog input source 
//serial.write(tmMap.msq_amcs_ctrl);
//serial.run(); 
//
//tmMap.adc_ctrl.b.soc = 1;			//Start ADC conversion  
//serial.write(tmMap.adc_ctrl); 
//serial.run();
//lwait(20);
//serial.read(tmMap.adc_result);
//serial.run();
//serial.dequeue(temp_read_result);
//
//FOR_EACH_SITE(site)
//{
//	msLogResult( site, DSIndex, temp_read_result[site]);  //log VREF ADC value
//}
//DSIndex = DSIndex + 1;
//SetSubTestNumber( SubTestNmbr[DSIndex] );
//if fastBin()	return( msSiteStat( MS_ALL ) );
//
////End VBG ADC input
////
//
//
//	
////////////////////////////////////////////////////////////////////////
//// Clean Up
//	qmsset( QMSA_GP, QMS_OFF, QMS_10KHZ );
//	PIB_DAC_LOCK();		//Lock DAC - turns off output and tristates DAC
//	dpinforce( "SW", "-", DPIN_IGNORE_LEVEL , DPIN_IGNORE_LEVEL, MS_ALL );
//	dpinforce( "NC1", "-", DPIN_IGNORE_LEVEL , DPIN_IGNORE_LEVEL, MS_ALL );
//	dpinforce( "NC2", "-", DPIN_IGNORE_LEVEL , DPIN_IGNORE_LEVEL, MS_ALL );
//	dpinforce( "GLA", "-", DPIN_IGNORE_LEVEL , DPIN_IGNORE_LEVEL, MS_ALL );
//	lwait(500);
//	cbitopen(	DPINs_to_BUFFOUT_or_DAC_K18,
//				ROSC_PIN23_to_NC_or_QMSB_K55);
//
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
//	lwait(1 MSEC);
     





//*******
//Function that performs Gauss-Elimination and returns the Upper triangular matrix and solution of equations:
//There are two options to do this in C.
//1. Pass the augmented matrix (a) as the parameter, and calculate and store the upperTriangular(Gauss-Eliminated Matrix) in it.
//2. Use malloc and make the function of pointer type and return the pointer.
//This program uses the first option.
//********/
//
//
//void gaussEliminationLS(int m, int n, double a[m][n], double x[n-1])
//{
//
//	int i,j,k;
//	for(i=0;i<m-1;i++){
//		//Partial Pivoting
//		for(k=i+1;k<m;k++)
//		{
//			//If diagonal element(absolute vallue) is smaller than any of the terms below it
//			if(fabs(a[i][i])<fabs(a[k][i]))
//			{
//				//Swap the rows
//				for(j=0;j<n;j++)
//				{
//					double temp;
//					temp=a[i][j];
//					a[i][j]=a[k][j];
//					a[k][j]=temp;
//				}
//			}
//		}
//		//Begin Gauss Elimination
//		for(k=i+1;k<m;k++)
//		{
//			double term=a[k][i] / a[i][i];
//			for(j=0;j<n;j++)
//				a[k][j]=a[k][j]-term*a[i][j];
//		}
//	}
//	//Begin Back-substitution
//	for(i=m-1;i>=0;i--)
//	{
//		x[i]=a[i][n-1];
//		for(j=i+1;j<n-1;j++)
//		{
//			x[i]=x[i]-a[i][j]*x[j];
//		}
//		x[i]=x[i]/a[i][i];
//	}
//}
//*******
//Function that prints the elements of a matrix row-wise
//Parameters: rows(m),columns(n),matrix[m][n] 
//*******/
//void printMatrix(int m, int n, double matrix[m][n])
//{
//	int i,j;
//	for(i=0;i<m;i++)
//	{
//		for(j=0;j<n;j++)
//		{
//			printf("%lf\t",matrix[i][j]);
//		}
//		printf("\n");
//	}
//}


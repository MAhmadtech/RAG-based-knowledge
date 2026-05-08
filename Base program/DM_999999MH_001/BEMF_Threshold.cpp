#include	"includes.h"

int	CTAP_Resistance(	int &DSIndex );
int	BEMF_Thresh_And_Prop_Delay(		int &DSIndex, double VBB_Voltage[3] );

// Test Function: BEMF_Thresh
ETS_PRGFLOW_FUNC BEMF_Thresh( int DSIndex, LPCTSTR TestLabel )
{
	CPP_TT_LOGGING(1, 1, DSIndex); // CPP_TT_LOGGING(subtest_code, overall_code, ds_index) See funtion for notes on operation. 
	
    //////////////////////////////////////
    // Update test numbering information
    SetTestNumber( TestNmbr[DSIndex] );
    SetSubTestNumber( SubTestNmbr[DSIndex] );

	test_block=BEMF_THRESHOLD_TESTS;

	double	VBB_Voltage[3]			=	{6.0,	12.0,	30};			//VBB voltages for each of the BEMF tests

	//Setup and power on device
	cbitclose(	CBIT_7_GND_to_SENN_Need_to_close_CBIT_12_as_Well,
				CBIT_12_Disconnect_SENP_and_SENN_from_DPINs_and_connect_to_other_resources,
				CBIT_17_Connect_25K_Resistor_to_1ROSC,							//connect 25K resistor to ROSC
				CBIT_33_Connect_a_100Ohm_resistor_between_SENP_and_SENN, 		//short SENN to SENP
				//CBIT_36_Connect_VBB1_to_22uF_Cap_Disconnect_VBB1_From_VBB2,	//Connect 22uF cap to VBB
				CBIT_49_Connect_VREF_and_VREG_to_GND );
	gprclosek(	GPK7_Connect_SPU_to_VBB1 ); //connect SPU to VBB1

	//APU6gp is connected by default to NC0

	dpinforce( "PWM", "0", DIG_HI_3, DIG_LO ); 
	dpinviset( "PWM", DPIN_LOAD, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on PWM (SCK) 
	dpinforce( "GPBUF", "0", DIG_HI_3, DIG_LO );
	dpinviset( "GPBUF", DPIN_LOAD, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on GPBUF (SDS)

	CTAP_Resistance( DSIndex);
	BEMF_Thresh_And_Prop_Delay( DSIndex, VBB_Voltage);

	sp100set(VBB1_SPU_GP, SP_OFF, 0.0, SP_30V, SP_100MA ); //typically power up VBB on the part to 12V 
	apu12set( NC0_APU6_GP ,		APU12_OFF,		0.0, APU12_3p6V, APU12_200MA, APU12_PIN_TO_VI ); //Set the voltage to the comparator to be about half of the voltage of the signal

	gpropenk(	GPK4_Connect_APU_to_OUTA,
				GPK5_Connect_APU_to_OUTB,
				GPK6_Connect_APU_to_OUTC,
				GPK7_Connect_SPU_to_VBB1 ); //connect SPU to VBB1
	cbitopen(	CBIT_7_GND_to_SENN_Need_to_close_CBIT_12_as_Well,
				CBIT_12_Disconnect_SENP_and_SENN_from_DPINs_and_connect_to_other_resources,
				CBIT_17_Connect_25K_Resistor_to_1ROSC,							//connect 25K resistor to ROSC
				CBIT_33_Connect_a_100Ohm_resistor_between_SENP_and_SENN, 		//short SENN to SENP
				//CBIT_36_Connect_VBB1_to_22uF_Cap_Disconnect_VBB1_From_VBB2,	//Connect 22uF cap to VBB
				CBIT_49_Connect_VREF_and_VREG_to_GND );

	CPP_TT_LOGGING(1, 0, DSIndex); // CPP_TT_LOGGING(subtest_code, overall_code, ds_index) See funtion for notes on operation. 

    return( msSiteStat( MS_ALL ) ); // Return w/status
} // END_ETS_PRGFLOW_FUNC

int	CTAP_Resistance( int &DSIndex )
{
	RESULTS_STR ctap_sx[NUM_SITES*3];
	int site=0;

	for(int i=0; i<12; i++)
		ctap_sx[i].value = 0;

	cbitclose(	CBIT_8_Disconnect_OUTX_from_buffers_to_use_other_resources);
	gprclosek(	GPK4_Connect_APU_to_OUTA,
				GPK5_Connect_APU_to_OUTB,
				GPK6_Connect_APU_to_OUTC);

	apu12set(OUTX_APU_GP, APU12_FI, 0.001, APU12_10V, APU12_100UA, APU12_PIN_TO_VI );
	lwait(35 MSEC); //OUTC takes a while to level out some reason //TTR
	if(temperature == HOT)
		lwait(40 MSEC);
	apu12mv(OUTX_APU_GP, 40, 13.0);
	groupgetresults(ctap_sx, NUM_SITES*3);

	msScaleDataAll(1000, ctap_sx, NUM_SITES*3);	// Calculate the resistance
	// Cleanup
	apu12set(OUTX_APU_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	//log results

	FOR_EACH_SITE(site)
	{
		msLogResult( site, DSIndex, ctap_sx[(site*3)].value);		//OUTA
		msLogResult( site, DSIndex+1, ctap_sx[(site*3)+1].value);	//OUTB
		msLogResult( site, DSIndex+2, ctap_sx[(site*3)+2].value);	//OUTC
	}
	DSIndex+=3;
	SetSubTestNumber( SubTestNmbr[DSIndex] );

	cbitopen(	CBIT_8_Disconnect_OUTX_from_buffers_to_use_other_resources);
	gpropenk(	GPK4_Connect_APU_to_OUTA,
				GPK5_Connect_APU_to_OUTB,
				GPK6_Connect_APU_to_OUTC);

	return SUCCESS;
}
int	BEMF_Thresh_And_Prop_Delay( int &DSIndex, double VBB_Voltage[3] )
{

//    ___ ___ __  __ ___   _____ _               _        _    _    
//   | _ ) __|  \/  | __| |_   _| |_  _ _ ___ __| |_  ___| |__| |___
//   | _ \ _|| |\/| | _|    | | | ' \| '_/ -_|_-< ' \/ _ \ / _` (_-<
//   |___/___|_|  |_|_|     |_| |_||_|_| \___/__/_||_\___/_\__,_/__/
//                                                                  
//
// Now measure the BEMF thresholds
// First Channel C, then Channel B, finally Channel A
// For each channel check the following voltage combinations:
//		* VBB=6V,	VCM=5V
//		* VBB=12V,	VCM=6.5V
//		* VBB=40V,	VCM=20V

	RESULTS_STR		BEMF_OUTA_CMV[3][NUM_SITES],	BEMF_OUTB_CMV[3][NUM_SITES],	BEMF_OUTC_CMV[3][NUM_SITES];
	RESULTS_STR		BEMF_OUTA_RISE[3][NUM_SITES],	BEMF_OUTB_RISE[3][NUM_SITES],	BEMF_OUTC_RISE[3][NUM_SITES];
	RESULTS_STR		BEMF_OUTA_FALL[3][NUM_SITES],	BEMF_OUTB_FALL[3][NUM_SITES],	BEMF_OUTC_FALL[3][NUM_SITES];
	RESULTS_STR		BEMF_OUTA_HYST[3][NUM_SITES],	BEMF_OUTB_HYST[3][NUM_SITES],	BEMF_OUTC_HYST[3][NUM_SITES];
	//RESULTS_STR		BEMF_OUTA_PROP_RISE[3][NUM_SITES],	BEMF_OUTB_PROP_RISE[3][NUM_SITES],	BEMF_OUTC_PROP_RISE[3][NUM_SITES];
	//RESULTS_STR		BEMF_OUTA_PROP_FALL[3][NUM_SITES],	BEMF_OUTB_PROP_FALL[3][NUM_SITES],	BEMF_OUTC_PROP_FALL[3][NUM_SITES];
	RESULTS_STR		result[NUM_SITES];

	//ACCUMULATOR_STR accum[NUM_SITES];

	double			BEMF_RISE		= 0.025,
					BEMF_FALL		= 1.75;

	int				site;

	sp100set(VBB1_SPU_GP, SP_FV, VBB_Voltage[0], SP_30V, SP_100MA ); //VBB = 6V
	lwait(25 MSEC);

//	if(temperature == HOT)
//		lwait(10 MSEC);
//
//	Test_Mode_Unlock();	Need to fix this later, below is the temporary method
	serial.write(0x84, 0xFEED);
	serial.write(0x84, 0xDACE); 
	serial.run();
	lwait(1 MSEC);

	serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
	serial.run();
	serial.dequeue(temp_read_result);

	//if(temperature == HOT)
	//{
	//	sp100set(VBB1_SPU_GP, SP_FV, 0.0, SP_30V, SP_100MA ); //VBB = 6V
	//	lwait(10 MSEC);
	//	sp100set(VBB1_SPU_GP, SP_FV, VBB_Voltage[0], SP_30V, SP_100MA ); //VBB = 6V
	//	lwait(15 MSEC);

	//	serial.write(0x84, 0xFEED);
	//	serial.write(0x84, 0xDACE); 
	//	serial.run();
	//	lwait(1 MSEC);

	//	serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
	//	serial.run();
	//	serial.dequeue(temp_read_result);

	//}

	tmMap.dft_ctrl0.b.nc0_dft_en = 1;
	serial.write(tmMap.dft_ctrl0); 

	tmMap.bemf_ctrl.b.bemf_deb_clk_sel = 0;		// Set BEMF clock to PLL by setting register bits 18:16 low
	tmMap.bemf_ctrl.b.bemf_cmp_en = 1;			// Enable BEMF comparator signal
	serial.write(tmMap.bemf_ctrl);
	serial.run();

	tmMap.bemf_mux.b.bemf_mux_sel = 4;		// Select channel A (001), B (010), or C (100), Channel C is selected
	serial.write(tmMap.bemf_mux);
	serial.run();

	tmMap.dft_dmux.b.dmux0_sel = 81;			// Digital input: bemf_cmp_ai, raw comparator output out of NC0
	serial.write(tmMap.dft_dmux); 
	serial.run();  

	cbitclose(	CBIT_8_Disconnect_OUTX_from_buffers_to_use_other_resources);
	gprclosek(	GPK4_Connect_APU_to_OUTA,
				GPK5_Connect_APU_to_OUTB,
				GPK6_Connect_APU_to_OUTC);

	mcuconnect( MCU_CH0, "GROUP%d, GROUP%d", OUTC_APU16_GP, NC0_APU6_GP);

////////////////////////////////////////////////////////////////////////////////////////////
// OUTC VBB = 6V

	apu12set( NC0_APU6_GP ,		APU12_FI,		0.0, APU12_3p6V, APU12_200MA, APU12_PIN_TO_VI ); //Set the voltage to the comparator to be about half of the voltage of the signal
	apu12set( OUTA_APU14_GP ,	APU12_FV,		5.5, APU12_10V, APU12_200MA, APU12_PIN_TO_VI ); //Set the voltage to the comparator to be about half of the voltage of the signal
	apu12set( OUTB_APU15_GP ,	APU12_FV,		4.5, APU12_10V, APU12_200MA, APU12_PIN_TO_VI ); //Set the voltage to the comparator to be about half of the voltage of the signal
	apu12set( OUTC_APU16_GP ,	APU12_FVAWG,	4.9, APU12_10V, APU12_200MA, APU12_PIN_TO_VI ); //Set the voltage to the comparator to be about half of the voltage of the signal
	lwait(1 MSEC);

	apu12awgselect( OUTC_APU16_GP, "BEMF_5V_AWG", 1, (sizeof(BEMF_5V_AWG_Data)/sizeof(double)), 0 );
	mcurun( BEMF_5V_SEQ, MCU_NODIGITAL );	//run pattern

	namearray( "BEMF_OUTC_5p5",		NAMEARRAY_APU12ADC,	NC0_APU6_GP , 1 );

	whereat( "BEMF_OUTC_5p5", 1, (sizeof(BEMF_5V_AWG_Data)/sizeof(double)), BEMF_RISE );	//search apu for when the Voltage starts
	groupgetresults( result, NUM_SITES );

	FOR_EACH_SITE( site )
	{
		BEMF_OUTC_RISE[0][site].value = BEMF_5V_AWG_Data[(int)result[site].value];
	}

	whereat( "BEMF_OUTC_5p5", 50, (sizeof(BEMF_5V_AWG_Data)/sizeof(double)), BEMF_FALL );	//search apu for when the Voltage starts falling
	groupgetresults( result, NUM_SITES );

	FOR_EACH_SITE( site )
	{
		BEMF_OUTC_FALL[0][site].value = BEMF_5V_AWG_Data[(int)result[site].value];
		BEMF_OUTC_HYST[0][site].value = BEMF_OUTC_RISE[0][site].value - BEMF_OUTC_FALL[0][site].value; //Calculate Hyst
		BEMF_OUTC_CMV[0][site].value = (4.5 + 5.5 + BEMF_OUTC_RISE[0][site].value)/3; //Calculate the CMV
	}

	//tmMap.bemf_ctrl.b.bemf_cmp_en = 1;			// Enable BEMF comparator signal
	//tmMap.bemf_ctrl.b.bemf_deb_clk_sel = 0;	// Set BEMF clock to PLL by setting register bits 18:16 low
	//serial.write(tmMap.bemf_ctrl);
	//serial.run();

	//apu12set( OUTC_APU16_GP ,	APU12_OFF,	0, APU12_10V, APU12_200MA, APU12_PIN_TO_VI ); //Set the voltage to the comparator to be about half of the voltage of the signal
	//apu12set( NC0_APU6_GP ,		APU12_FI,		0.0, APU12_3p6V, APU12_200MA, APU12_PIN_TO_VI ); //Set the voltage to the comparator to be about half of the voltage of the signal
	//lwait( 1 MSEC );

	//gpropenk(	GPK6_Connect_APU_to_OUTC ); //Disconnect APU from OUTC
	//cbitclose(	CBIT_4_SPU_to_OUTC);
	//sp100set(	CX_LSS_VBB2_OUTX_SPU_GP, SP_DRV_16BIT_AWG, 4.9, SP_10V, SP_200MA );
	//sp100awgselect( CX_LSS_VBB2_OUTX_SPU_GP, "BEMF_5V_PROP_DELAY_SPU_RISE_AWG", 1, 1, 3, 0 );

	//dspfreedata_all();
	//freedata_all();

	//dpinlevel("OUTC", "Prop_Delay_5V_Rise",	1.0, 0.0, 5.5, 0.0, MS_ALL );
	//dpinlevel("NC0", "Prop_Delay_5V_Rise" ,	1.0, 0.0, 0.5, 0.0, MS_ALL );

	//qtmumode( QTMU_GP, QTMU_TIMER, QTMU_ARMOUTOFF );
	//qtmustart(QTMU_GP, "OUTC",QTMU_RCVH,QTMU_POS ,0,0, 0.0);
	//qtmustop(QTMU_GP, "NC0", QTMU_RCVH, QTMU_NEG, 0,0, 0.0 );
	//qtmuarm( QTMU_GP, "QTMU_TRIGGER_OUTC", 1, QTMU_EDGE, QTMU_POS );

	//dpinperiod( 50 );

	//mcuconnect( MCU_CH2, "SP100_%d", SPU3 );
	////mcuconnect( MCU_CH3, "SP100_%d", SPU11 );
	////mcuconnect( MCU_CH4, "SP100_%d", SPU31 );
	////mcuconnect( MCU_CH5, "SP100_%d", SPU39 );
	//for(site=0;site<4;site++)
	//{
	//	mcumode( MCU_CH2+site, MCU_CLK, 100, MCU_CLKPSQ0+site, MCU_TRIGNORMAL, 0.0 );
	//}

	//mcurun( MCU_NOANALOG, "Prop_Delay_5V_Rise" );
	//qtmumt( QTMU_GP, QTMU_READTIME, 100 );

	////Do PSQ time measurements
	//
	//namearray( "BEMF_RISE_5V", NAMEARRAY_QTMU, 0, -1 );

	//sp100set( CX_LSS_VBB2_OUTX_SPU_GP, SP_OFF, 0.0, SP_30V, SP_100MA );
	//cbitopen( CBIT_4_SPU_to_OUTC);
	//gprclosek( GPK6_Connect_APU_to_OUTC ); //Disconnect APU from OUTC

	//FOR_EACH_SITE( site )
	//{
	//	BEMF_OUTC_PROP_RISE[0][site].value = BEMF_5V_PROP_DELAY_AWG_Data[(int)result[site].value];
	//}

	//whereat( "BEMF_OUTC_5p5", 50, (sizeof(BEMF_5V_PROP_DELAY_AWG_Data)/sizeof(double)), BEMF_FALL );	//search apu for when the Voltage starts falling
	//groupgetresults( result, NUM_SITES );

	//FOR_EACH_SITE( site )
	//{
	//	BEMF_OUTC_FALL[0][site].value = BEMF_5V_PROP_DELAY_AWG_Data[(int)result[site].value];
	//}

////////////////////////////////////////////////////////////////////////////////////////////
// OUTC VBB = 12V

	sp100set(VBB1_SPU_GP, SP_FV, VBB_Voltage[1], SP_30V, SP_100MA ); //VBB = 12V
	lwait(500);

	apu12set( NC0_APU6_GP ,		APU12_FI,		0.0, APU12_3p6V, APU12_200MA, APU12_PIN_TO_VI ); //Set the voltage to the comparator to be about half of the voltage of the signal
	apu12set( OUTA_APU14_GP ,	APU12_FV,		7.0, APU12_10V, APU12_200MA, APU12_PIN_TO_VI ); //Set the voltage to the comparator to be about half of the voltage of the signal
	apu12set( OUTB_APU15_GP ,	APU12_FV,		6.0, APU12_10V, APU12_200MA, APU12_PIN_TO_VI ); //Set the voltage to the comparator to be about half of the voltage of the signal
	apu12set( OUTC_APU16_GP ,	APU12_FVAWG,	6.4, APU12_10V, APU12_200MA, APU12_PIN_TO_VI ); //Set the voltage to the comparator to be about half of the voltage of the signal
	lwait(1 MSEC);

	apu12awgselect( OUTC_APU16_GP, "BEMF_6p5V_AWG", 1, (sizeof(BEMF_6p5V_AWG_Data)/sizeof(double)), 0 );
	mcurun( BEMF_6p5V_SEQ, MCU_NODIGITAL );	//run pattern

	namearray( "BEMF_OUTC_6V",		NAMEARRAY_APU12ADC,	NC0_APU6_GP , 1 );

	whereat( "BEMF_OUTC_6V", 1, (sizeof(BEMF_6p5V_AWG_Data)/sizeof(double)), BEMF_RISE );	//search apu for when the Voltage starts
	groupgetresults( result, NUM_SITES );

	FOR_EACH_SITE( site )
	{
		BEMF_OUTC_RISE[1][site].value = BEMF_6p5V_AWG_Data[(int)result[site].value];
	}

	whereat( "BEMF_OUTC_6V", 50, (sizeof(BEMF_6p5V_AWG_Data)/sizeof(double)), BEMF_FALL );	//search apu for when the Voltage starts falling
	groupgetresults( result, NUM_SITES );

	FOR_EACH_SITE( site )
	{
		BEMF_OUTC_FALL[1][site].value = BEMF_6p5V_AWG_Data[(int)result[site].value];
		BEMF_OUTC_HYST[1][site].value = BEMF_OUTC_RISE[1][site].value - BEMF_OUTC_FALL[1][site].value; //Calculate Hyst
		BEMF_OUTC_CMV[1][site].value = (6.0 + 7.0 + BEMF_OUTC_RISE[1][site].value)/3; //Calculate the CMV
	}

////////////////////////////////////////////////////////////////////////////////////////////
// OUTC VBB = 40V

	sp100set(VBB1_SPU_GP, SP_FV, VBB_Voltage[2], SP_100V, SP_100MA ); //VBB = 12V
	lwait(500);

	apu12set( NC0_APU6_GP ,		APU12_FI,		0.0, APU12_3p6V, APU12_200MA, APU12_PIN_TO_VI ); //Set the voltage to the comparator to be about half of the voltage of the signal
	apu12set( OUTA_APU14_GP ,	APU12_FV,		20.5, APU12_30V, APU12_100MA, APU12_PIN_TO_VI ); //Set the voltage to the comparator to be about half of the voltage of the signal
	apu12set( OUTB_APU15_GP ,	APU12_FV,		19.5, APU12_30V, APU12_100MA, APU12_PIN_TO_VI ); //Set the voltage to the comparator to be about half of the voltage of the signal
	apu12set( OUTC_APU16_GP ,	APU12_FVAWG,	19.9, APU12_30V, APU12_100MA, APU12_PIN_TO_VI ); //Set the voltage to the comparator to be about half of the voltage of the signal
	lwait(1 MSEC);

	apu12awgselect( OUTC_APU16_GP, "BEMF_20V_AWG", 1, (sizeof(BEMF_20V_AWG_Data)/sizeof(double)), 0 );
	mcurun( BEMF_20V_SEQ, MCU_NODIGITAL );	//run pattern

	namearray( "BEMF_OUTC_20V",		NAMEARRAY_APU12ADC,	NC0_APU6_GP , 1 );

	whereat( "BEMF_OUTC_20V", 1, (sizeof(BEMF_20V_AWG_Data)/sizeof(double)), BEMF_RISE );	//search apu for when the Voltage starts
	groupgetresults( result, NUM_SITES );

	FOR_EACH_SITE( site )
	{
		BEMF_OUTC_RISE[2][site].value = BEMF_20V_AWG_Data[(int)result[site].value];
	}

	whereat( "BEMF_OUTC_20V", 100, (sizeof(BEMF_20V_AWG_Data)/sizeof(double)), BEMF_FALL );	//search apu for when the Voltage starts falling
	groupgetresults( result, NUM_SITES );

	FOR_EACH_SITE( site )
	{
		BEMF_OUTC_FALL[2][site].value = BEMF_20V_AWG_Data[(int)result[site].value];
		BEMF_OUTC_HYST[2][site].value = BEMF_OUTC_RISE[2][site].value - BEMF_OUTC_FALL[2][site].value; //Calculate Hyst
		BEMF_OUTC_CMV[2][site].value = (19.5 + 20.5 + BEMF_OUTC_RISE[2][site].value)/3; //Calculate the CMV
	}

////////////////////////////////////////////////////////////////////////////////////////////
// OUTB VBB = 6V
	sp100set(VBB1_SPU_GP, SP_FV, VBB_Voltage[0], SP_100V, SP_100MA ); //VBB = 6V
	lwait(2 MSEC);

	tmMap.bemf_mux.b.bemf_mux_sel = 2;		// Select channel A (001), B (010), or C (100), Channel C is selected
	serial.write(tmMap.bemf_mux);
	serial.run();

	apu12set( NC0_APU6_GP ,		APU12_FI,		0.0, APU12_3p6V, APU12_200MA, APU12_PIN_TO_VI ); //Set the voltage to the comparator to be about half of the voltage of the signal
	apu12set( OUTA_APU14_GP ,	APU12_FV,		5.5, APU12_10V, APU12_200MA, APU12_PIN_TO_VI ); //Set the voltage to the comparator to be about half of the voltage of the signal
	apu12set( OUTC_APU16_GP ,	APU12_FV,		4.5, APU12_10V, APU12_200MA, APU12_PIN_TO_VI ); //Set the voltage to the comparator to be about half of the voltage of the signal
	apu12set( OUTB_APU15_GP ,	APU12_FVAWG,	4.9, APU12_10V, APU12_200MA, APU12_PIN_TO_VI ); //Set the voltage to the comparator to be about half of the voltage of the signal
	lwait(1 MSEC);

	apu12awgselect( OUTB_APU15_GP, "BEMF_5V_AWG", 1, (sizeof(BEMF_5V_AWG_Data)/sizeof(double)), 0 );
	mcurun( BEMF_5V_SEQ, MCU_NODIGITAL );	//run pattern

	namearray( "BEMF_OUTB_5p5",		NAMEARRAY_APU12ADC,	NC0_APU6_GP , 1 );

	whereat( "BEMF_OUTB_5p5", 1, (sizeof(BEMF_5V_AWG_Data)/sizeof(double)), BEMF_RISE );	//search apu for when the Voltage starts
	groupgetresults( result, NUM_SITES );

	FOR_EACH_SITE( site )
	{
		BEMF_OUTB_RISE[0][site].value = BEMF_5V_AWG_Data[(int)result[site].value];
	}

	whereat( "BEMF_OUTB_5p5", 50, (sizeof(BEMF_5V_AWG_Data)/sizeof(double)), BEMF_FALL );	//search apu for when the Voltage starts falling
	groupgetresults( result, NUM_SITES );

	FOR_EACH_SITE( site )
	{
		BEMF_OUTB_FALL[0][site].value = BEMF_5V_AWG_Data[(int)result[site].value];
		BEMF_OUTB_HYST[0][site].value = BEMF_OUTB_RISE[0][site].value - BEMF_OUTB_FALL[0][site].value; //Calculate Hyst
		BEMF_OUTB_CMV[0][site].value = (4.5 + 5.5 + BEMF_OUTB_RISE[0][site].value)/3; //Calculate the CMV
	}

////////////////////////////////////////////////////////////////////////////////////////////
// OUTB VBB = 12V

	sp100set(VBB1_SPU_GP, SP_FV, VBB_Voltage[1], SP_30V, SP_100MA ); //VBB = 12V
	lwait(500);

	apu12set( NC0_APU6_GP ,		APU12_FI,		0.0, APU12_3p6V, APU12_200MA, APU12_PIN_TO_VI ); //Set the voltage to the comparator to be about half of the voltage of the signal
	apu12set( OUTA_APU14_GP ,	APU12_FV,		7.0, APU12_10V, APU12_200MA, APU12_PIN_TO_VI ); //Set the voltage to the comparator to be about half of the voltage of the signal
	apu12set( OUTC_APU16_GP ,	APU12_FV,		6.0, APU12_10V, APU12_200MA, APU12_PIN_TO_VI ); //Set the voltage to the comparator to be about half of the voltage of the signal
	apu12set( OUTB_APU15_GP ,	APU12_FVAWG,	6.4, APU12_10V, APU12_200MA, APU12_PIN_TO_VI ); //Set the voltage to the comparator to be about half of the voltage of the signal
	lwait(1 MSEC);

	apu12awgselect( OUTB_APU15_GP, "BEMF_6p5V_AWG", 1, (sizeof(BEMF_6p5V_AWG_Data)/sizeof(double)), 0 );
	mcurun( BEMF_6p5V_SEQ, MCU_NODIGITAL );	//run pattern

	namearray( "BEMF_OUTB_6V",		NAMEARRAY_APU12ADC,	NC0_APU6_GP , 1 );

	whereat( "BEMF_OUTB_6V", 1, (sizeof(BEMF_6p5V_AWG_Data)/sizeof(double)), BEMF_RISE );	//search apu for when the Voltage starts
	groupgetresults( result, NUM_SITES );

	FOR_EACH_SITE( site )
	{
		BEMF_OUTB_RISE[1][site].value = BEMF_6p5V_AWG_Data[(int)result[site].value];
	}

	whereat( "BEMF_OUTB_6V", 50, (sizeof(BEMF_6p5V_AWG_Data)/sizeof(double)), BEMF_FALL );	//search apu for when the Voltage starts falling
	groupgetresults( result, NUM_SITES );

	FOR_EACH_SITE( site )
	{
		BEMF_OUTB_FALL[1][site].value = BEMF_6p5V_AWG_Data[(int)result[site].value];
		BEMF_OUTB_HYST[1][site].value = BEMF_OUTB_RISE[1][site].value - BEMF_OUTB_FALL[1][site].value; //Calculate Hyst
		BEMF_OUTB_CMV[1][site].value = (6.0 + 7.0 + BEMF_OUTB_RISE[1][site].value)/3; //Calculate the CMV
	}

////////////////////////////////////////////////////////////////////////////////////////////
// OUTB VBB = 40V

	sp100set(VBB1_SPU_GP, SP_FV, VBB_Voltage[2], SP_100V, SP_100MA ); //VBB = 12V
	lwait(500);

	apu12set( NC0_APU6_GP ,		APU12_FI,		0.0, APU12_3p6V, APU12_200MA, APU12_PIN_TO_VI ); //Set the voltage to the comparator to be about half of the voltage of the signal
	apu12set( OUTA_APU14_GP ,	APU12_FV,		20.5, APU12_30V, APU12_100MA, APU12_PIN_TO_VI ); //Set the voltage to the comparator to be about half of the voltage of the signal
	apu12set( OUTC_APU16_GP ,	APU12_FV,		19.5, APU12_30V, APU12_100MA, APU12_PIN_TO_VI ); //Set the voltage to the comparator to be about half of the voltage of the signal
	apu12set( OUTB_APU15_GP ,	APU12_FVAWG,	19.9, APU12_30V, APU12_100MA, APU12_PIN_TO_VI ); //Set the voltage to the comparator to be about half of the voltage of the signal
	lwait(1 MSEC);

	apu12awgselect( OUTB_APU15_GP, "BEMF_20V_AWG", 1, (sizeof(BEMF_20V_AWG_Data)/sizeof(double)), 0 );
	mcurun( BEMF_20V_SEQ, MCU_NODIGITAL );	//run pattern

	namearray( "BEMF_OUTB_20V",		NAMEARRAY_APU12ADC,	NC0_APU6_GP , 1 );

	whereat( "BEMF_OUTB_20V", 1, (sizeof(BEMF_20V_AWG_Data)/sizeof(double)), BEMF_RISE );	//search apu for when the Voltage starts
	groupgetresults( result, NUM_SITES );

	FOR_EACH_SITE( site )
	{
		BEMF_OUTB_RISE[2][site].value = BEMF_20V_AWG_Data[(int)result[site].value];
	}

	whereat( "BEMF_OUTB_20V", 100, (sizeof(BEMF_20V_AWG_Data)/sizeof(double)), BEMF_FALL );	//search apu for when the Voltage starts falling
	groupgetresults( result, NUM_SITES );

	FOR_EACH_SITE( site )
	{
		BEMF_OUTB_FALL[2][site].value = BEMF_20V_AWG_Data[(int)result[site].value];
		BEMF_OUTB_HYST[2][site].value = BEMF_OUTB_RISE[2][site].value - BEMF_OUTB_FALL[2][site].value; //Calculate Hyst
		BEMF_OUTB_CMV[2][site].value = (19.5 + 20.5 + BEMF_OUTB_RISE[2][site].value)/3; //Calculate the CMV
	}

////////////////////////////////////////////////////////////////////////////////////////////
// OUTA VBB = 6V

	sp100set(VBB1_SPU_GP, SP_FV, VBB_Voltage[0], SP_100V, SP_100MA ); //VBB = 6V
	lwait(2 MSEC);

	tmMap.bemf_mux.b.bemf_mux_sel = 1;		// Select channel A (001), B (010), or C (100), Channel C is selected
	serial.write(tmMap.bemf_mux);
	serial.run();

	apu12set( NC0_APU6_GP ,		APU12_FI,		0.0, APU12_3p6V, APU12_200MA, APU12_PIN_TO_VI ); //Set the voltage to the comparator to be about half of the voltage of the signal
	apu12set( OUTB_APU15_GP ,	APU12_FV,		5.5, APU12_10V, APU12_200MA, APU12_PIN_TO_VI ); //Set the voltage to the comparator to be about half of the voltage of the signal
	apu12set( OUTC_APU16_GP ,	APU12_FV,		4.5, APU12_10V, APU12_200MA, APU12_PIN_TO_VI ); //Set the voltage to the comparator to be about half of the voltage of the signal
	apu12set( OUTA_APU14_GP ,	APU12_FVAWG,	4.9, APU12_10V, APU12_200MA, APU12_PIN_TO_VI ); //Set the voltage to the comparator to be about half of the voltage of the signal
	lwait(1 MSEC);

	apu12awgselect( OUTA_APU14_GP, "BEMF_5V_AWG", 1, (sizeof(BEMF_5V_AWG_Data)/sizeof(double)), 0 );
	mcurun( BEMF_5V_SEQ, MCU_NODIGITAL );	//run pattern

	namearray( "BEMF_OUTA_5p5",		NAMEARRAY_APU12ADC,	NC0_APU6_GP , 1 );

	whereat( "BEMF_OUTA_5p5", 1, (sizeof(BEMF_5V_AWG_Data)/sizeof(double)), BEMF_RISE );	//search apu for when the Voltage starts
	groupgetresults( result, NUM_SITES );

	FOR_EACH_SITE( site )
	{
		BEMF_OUTA_RISE[0][site].value = BEMF_5V_AWG_Data[(int)result[site].value];
	}

	whereat( "BEMF_OUTA_5p5", 50, (sizeof(BEMF_5V_AWG_Data)/sizeof(double)), BEMF_FALL );	//search apu for when the Voltage starts falling
	groupgetresults( result, NUM_SITES );

	FOR_EACH_SITE( site )
	{
		BEMF_OUTA_FALL[0][site].value = BEMF_5V_AWG_Data[(int)result[site].value];
		BEMF_OUTA_HYST[0][site].value = BEMF_OUTA_RISE[0][site].value - BEMF_OUTA_FALL[0][site].value; //Calculate Hyst
		BEMF_OUTA_CMV[0][site].value = (4.5 + 5.5 + BEMF_OUTA_RISE[0][site].value)/3; //Calculate the CMV
	}

	//if(0) //Working on getting the BEMF PROP Delay
	//{

	//	tmMap.bemf_ctrl.b.bemf_cmp_en = 1;			// Enable BEMF comparator signal
	//	tmMap.bemf_ctrl.b.bemf_deb_clk_sel = 0;		// Set BEMF clock to PLL by setting register bits 18:16 low
	//	serial.write(tmMap.bemf_ctrl);
	//	serial.run();

	//	apu12set( OUTA_APU14_GP ,	APU12_OFF,		0.0, APU12_10V, APU12_200MA, APU12_PIN_TO_VI ); //Set the voltage to the comparator to be about half of the voltage of the signal
	//	apu12set( NC0_APU6_GP ,		APU12_FI,		0.0, APU12_3p6V, APU12_200MA, APU12_PIN_TO_VI ); //Set the voltage to the comparator to be about half of the voltage of the signal
	//	lwait( 1 MSEC );

	//	gpropenk(	GPK6_Connect_APU_to_OUTC ); //Disconnect APU from OUTC
	//	cbitclose(	CBIT_4_SPU_to_OUTC);
	//	sp100set(	CX_LSS_VBB2_OUTX_SPU_GP, SP_DRV_16BIT_AWG, 4.9, SP_10V, SP_200MA );
	//	sp100awgselect( CX_LSS_VBB2_OUTX_SPU_GP, "BEMF_5V_PROP_DELAY_SPU_RISE_AWG", 1, 1, 3, 0 );

	//	dspfreedata_all();
	//	freedata_all();

	//	dpinlevel("OUTC", "Prop_Delay_5V_Rise",	1.0, 0.0, 5.5, 0.0, MS_ALL );
	//	dpinlevel("NC0", "Prop_Delay_5V_Rise" ,	1.0, 0.0, 0.5, 0.0, MS_ALL );

	//	qtmumode( QTMU_GP, QTMU_TIMER, QTMU_ARMOUTOFF );
	//	qtmustart(QTMU_GP, "OUTC",QTMU_RCVH,QTMU_POS ,0,0, 0.0);
	//	qtmustop(QTMU_GP, "NC0", QTMU_RCVH, QTMU_NEG, 0,0, 0.0 );
	//	qtmuarm( QTMU_GP, "QTMU_TRIGGER_OUTC", 1, QTMU_EDGE, QTMU_POS );

	//	dpinperiod( 50 );

	//	mcuconnect( MCU_CH2, "SP100_%d", SPU3 );
	//	//mcuconnect( MCU_CH3, "SP100_%d", SPU11 );
	//	//mcuconnect( MCU_CH4, "SP100_%d", SPU31 );
	//	//mcuconnect( MCU_CH5, "SP100_%d", SPU39 );
	//	for(site=0;site<4;site++)
	//	{
	//		mcumode( MCU_CH2+site, MCU_CLK, 100, MCU_CLKPSQ0+site, MCU_TRIGNORMAL, 0.0 );
	//	}

	//	mcurun( MCU_NOANALOG, "Prop_Delay_5V_Rise" );
	//	qtmumt( QTMU_GP, QTMU_READTIME, 100 );

	//	//Do PSQ time measurements
	//	
	//	namearray( "BEMF_RISE_5V", NAMEARRAY_QTMU, 0, -1 );

	//	sp100set( CX_LSS_VBB2_OUTX_SPU_GP, SP_OFF, 0.0, SP_30V, SP_100MA );
	//	cbitopen( CBIT_4_SPU_to_OUTC);
	//	gprclosek( GPK6_Connect_APU_to_OUTC ); //Disconnect APU from OUTC

	//	FOR_EACH_SITE( site )
	//	{
	//		BEMF_OUTA_PROP_RISE[0][site].value = BEMF_5V_PROP_DELAY_AWG_Data[(int)result[site].value];
	//	}

	//	whereat( "BEMF_OUTA_5p5", 50, (sizeof(BEMF_5V_PROP_DELAY_AWG_Data)/sizeof(double)), BEMF_FALL );	//search apu for when the Voltage starts falling
	//	groupgetresults( result, NUM_SITES );

	//	FOR_EACH_SITE( site )
	//	{
	//		BEMF_OUTA_FALL[0][site].value = BEMF_5V_PROP_DELAY_AWG_Data[(int)result[site].value];
	//	}

	//}


////////////////////////////////////////////////////////////////////////////////////////////
// OUTA VBB = 12V

	sp100set(VBB1_SPU_GP, SP_FV, VBB_Voltage[1], SP_30V, SP_100MA ); //VBB = 12V
	lwait(500);

	apu12set( NC0_APU6_GP ,		APU12_FI,		0.0, APU12_3p6V, APU12_200MA, APU12_PIN_TO_VI ); //Set the voltage to the comparator to be about half of the voltage of the signal
	apu12set( OUTB_APU15_GP ,	APU12_FV,		7.0, APU12_10V, APU12_200MA, APU12_PIN_TO_VI ); //Set the voltage to the comparator to be about half of the voltage of the signal
	apu12set( OUTC_APU16_GP ,	APU12_FV,		6.0, APU12_10V, APU12_200MA, APU12_PIN_TO_VI ); //Set the voltage to the comparator to be about half of the voltage of the signal
	apu12set( OUTA_APU14_GP ,	APU12_FVAWG,	6.4, APU12_10V, APU12_200MA, APU12_PIN_TO_VI ); //Set the voltage to the comparator to be about half of the voltage of the signal
	lwait(1 MSEC);

	apu12awgselect( OUTA_APU14_GP, "BEMF_6p5V_AWG", 1, (sizeof(BEMF_6p5V_AWG_Data)/sizeof(double)), 0 );
	mcurun( BEMF_6p5V_SEQ, MCU_NODIGITAL );	//run pattern

	namearray( "BEMF_OUTA_6V",		NAMEARRAY_APU12ADC,	NC0_APU6_GP , 1 );

	whereat( "BEMF_OUTA_6V", 1, (sizeof(BEMF_6p5V_AWG_Data)/sizeof(double)), BEMF_RISE );	//search apu for when the Voltage starts
	groupgetresults( result, NUM_SITES );

	FOR_EACH_SITE( site )
	{
		BEMF_OUTA_RISE[1][site].value = BEMF_6p5V_AWG_Data[(int)result[site].value];
	}

	whereat( "BEMF_OUTA_6V", 50, (sizeof(BEMF_6p5V_AWG_Data)/sizeof(double)), BEMF_FALL );	//search apu for when the Voltage starts falling
	groupgetresults( result, NUM_SITES );

	FOR_EACH_SITE( site )
	{
		BEMF_OUTA_FALL[1][site].value = BEMF_6p5V_AWG_Data[(int)result[site].value];
		BEMF_OUTA_HYST[1][site].value = BEMF_OUTA_RISE[1][site].value - BEMF_OUTA_FALL[1][site].value; //Calculate Hyst
		BEMF_OUTA_CMV[1][site].value = (6.0 + 7.0 + BEMF_OUTA_RISE[1][site].value)/3; //Calculate the CMV
	}

////////////////////////////////////////////////////////////////////////////////////////////
// OUTA VBB = 40V

	sp100set(VBB1_SPU_GP, SP_FV, VBB_Voltage[2], SP_100V, SP_100MA ); //VBB = 12V
	lwait(500);

	apu12set( NC0_APU6_GP ,		APU12_FI,		0.0, APU12_3p6V, APU12_200MA, APU12_PIN_TO_VI ); //Set the voltage to the comparator to be about half of the voltage of the signal
	apu12set( OUTB_APU15_GP ,	APU12_FV,		20.5, APU12_30V, APU12_100MA, APU12_PIN_TO_VI ); //Set the voltage to the comparator to be about half of the voltage of the signal
	apu12set( OUTC_APU16_GP ,	APU12_FV,		19.5, APU12_30V, APU12_100MA, APU12_PIN_TO_VI ); //Set the voltage to the comparator to be about half of the voltage of the signal
	apu12set( OUTA_APU14_GP ,	APU12_FVAWG,	19.9, APU12_30V, APU12_100MA, APU12_PIN_TO_VI ); //Set the voltage to the comparator to be about half of the voltage of the signal
	lwait(1 MSEC);

	apu12awgselect( OUTA_APU14_GP, "BEMF_20V_AWG", 1, (sizeof(BEMF_20V_AWG_Data)/sizeof(double)), 0 );
	mcurun( BEMF_20V_SEQ, MCU_NODIGITAL );	//run pattern

	namearray( "BEMF_OUTA_20V",		NAMEARRAY_APU12ADC,	NC0_APU6_GP , 1 );

	whereat( "BEMF_OUTA_20V", 1, (sizeof(BEMF_20V_AWG_Data)/sizeof(double)), BEMF_RISE );	//search apu for when the Voltage starts
	groupgetresults( result, NUM_SITES );

	FOR_EACH_SITE( site )
	{
		BEMF_OUTA_RISE[2][site].value = BEMF_20V_AWG_Data[(int)result[site].value];
	}

	whereat( "BEMF_OUTA_20V", 100, (sizeof(BEMF_20V_AWG_Data)/sizeof(double)), BEMF_FALL );	//search apu for when the Voltage starts falling
	groupgetresults( result, NUM_SITES );

	FOR_EACH_SITE( site )
	{
		BEMF_OUTA_FALL[2][site].value = BEMF_20V_AWG_Data[(int)result[site].value];
		BEMF_OUTA_HYST[2][site].value = BEMF_OUTA_RISE[2][site].value - BEMF_OUTA_FALL[2][site].value; //Calculate Hyst
		BEMF_OUTA_CMV[2][site].value = (19.5 + 20.5 + BEMF_OUTA_RISE[2][site].value)/3; //Calculate the CMV
	}

////////////////////////////////////////////////////////////////////////////////////////////

	apu12set( OUTA_APU14_GP ,	APU12_OFF,		0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI ); //Set the voltage to the comparator to be about half of the voltage of the signal
	apu12set( OUTB_APU15_GP ,	APU12_OFF,		0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI ); //Set the voltage to the comparator to be about half of the voltage of the signal
	apu12set( OUTC_APU16_GP ,	APU12_OFF,		0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI ); //Set the voltage to the comparator to be about half of the voltage of the signal
	lwait(1 MSEC);

	sp100set(VBB1_SPU_GP, SP_FV, 0.0, SP_30V, SP_100MA ); //VBB = 0V

	for(int i=0; i<3; i++)
	{
		FOR_EACH_SITE(site)
		{
			msLogResult( site, DSIndex,		BEMF_OUTC_CMV[i][site].value);
			msLogResult( site, DSIndex+1,	BEMF_OUTC_RISE[i][site].value);
			msLogResult( site, DSIndex+2,	BEMF_OUTC_FALL[i][site].value);
			msLogResult( site, DSIndex+3,	BEMF_OUTC_HYST[i][site].value);
		}
		DSIndex+=4;
	}

	for(int i=0; i<3; i++)
	{
		FOR_EACH_SITE(site)
		{
			msLogResult( site, DSIndex,		BEMF_OUTB_CMV[i][site].value);
			msLogResult( site, DSIndex+1,	BEMF_OUTB_RISE[i][site].value);
			msLogResult( site, DSIndex+2,	BEMF_OUTB_FALL[i][site].value);
			msLogResult( site, DSIndex+3,	BEMF_OUTB_HYST[i][site].value);
		}
		DSIndex+=4;
	}

	for(int i=0; i<3; i++)
	{
		FOR_EACH_SITE(site)
		{
			msLogResult( site, DSIndex,		BEMF_OUTA_CMV[i][site].value);
			msLogResult( site, DSIndex+1,	BEMF_OUTA_RISE[i][site].value);
			msLogResult( site, DSIndex+2,	BEMF_OUTA_FALL[i][site].value);
			msLogResult( site, DSIndex+3,	BEMF_OUTA_HYST[i][site].value);
		}
		DSIndex+=4;
	}

	gprclosek(	GPK4_Connect_APU_to_OUTA,
				GPK5_Connect_APU_to_OUTB,
				GPK6_Connect_APU_to_OUTC);
	cbitopen(CBIT_8_Disconnect_OUTX_from_buffers_to_use_other_resources);

	return SUCCESS;
}

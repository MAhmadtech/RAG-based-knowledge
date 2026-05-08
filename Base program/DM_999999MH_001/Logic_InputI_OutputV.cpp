#include	"includes.h"

int Pullup_Tests(int &DSIndex);
int Input_Current(int &DSIndex);
int Logic_Input_Thresh(int &DSIndex);
int Output_Vsat_Ilim_Leakage(int &DSIndex);

// Test Function: Logic_InputI_OutputV
ETS_PRGFLOW_FUNC Logic_InputI_OutputV( int DSIndex, LPCTSTR TestLabel )
{

	CPP_TT_LOGGING(1, 1, DSIndex); // CPP_TT_LOGGING(subtest_code, overall_code, ds_index) See funtion for notes on operation. 

    //////////////////////////////////////
    // Update test numbering information
    SetTestNumber( TestNmbr[DSIndex] );
    SetSubTestNumber( SubTestNmbr[DSIndex] );

	test_block=LOGIC_IO_TESTS;

	gprclosek(	GPK7_Connect_SPU_to_VBB1 );
	cbitclose(	CBIT_7_GND_to_SENN_Need_to_close_CBIT_12_as_Well,
				CBIT_12_Disconnect_SENP_and_SENN_from_DPINs_and_connect_to_other_resources,
				CBIT_17_Connect_25K_Resistor_to_1ROSC,							//connect 25K resistor to ROSC
				CBIT_33_Connect_a_100Ohm_resistor_between_SENP_and_SENN, 		//short SENN to SENP
				//CBIT_36_Connect_VBB1_to_22uF_Cap_Disconnect_VBB1_From_VBB2,	//Connect 22uF cap to VBB
				CBIT_49_Connect_VREF_and_VREG_to_GND );

	dpinforce( "PWM", "0", DIG_HI_3, DIG_LO ); 
	dpinviset( "PWM", DPIN_LOAD, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on PWM (SCK) 
	dpinforce( "GPBUF", "0", DIG_HI_3, DIG_LO );
	dpinviset( "GPBUF", DPIN_LOAD, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on GPBUF (SDS)

	sp100set(VBB1_SPU_GP, SP_FV, 5, SP_100V, SP_500MA ); //typically power up VBB on the part to 12V 
	lwait(25 MSEC);

	//apu12set( VREF_APU0_GP, APU12_FV, 1.9, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI ); // Trying to make the device stay in test mode

	Pullup_Tests( DSIndex );							//Not working for 3.3V
	Input_Current( DSIndex );							//Not working
	Logic_Input_Thresh( DSIndex );						//Working for PWM, other muxes don't exist on current DSC
	Output_Vsat_Ilim_Leakage( DSIndex );				//Not working, falls out of test mode. Same issue as Input Current

//Cleanup
	dpinforce( "PWM", "-", DIG_HI_1p8, DIG_LO );
	dpinviset( "PWM", DPIN_OFF, DIG_HI_1p8, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF);	//Pullup on PWM (SCK) 
	dpinforce( "GPBUF", "-", DIG_HI_3, DIG_LO );
	dpinviset( "GPBUF", DPIN_OFF, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on GPBUF (SDS)

	sp100set(VBB1_SPU_GP, SP_OFF, 0, SP_30V, SP_100MA ); //typically power up VBB on the part to 12V 
	qmsset( QMSB_GP, QMS_OFF , QMS_10KHZ );

	cbitopen(	CBIT_7_GND_to_SENN_Need_to_close_CBIT_12_as_Well,
				CBIT_12_Disconnect_SENP_and_SENN_from_DPINs_and_connect_to_other_resources,
				CBIT_17_Connect_25K_Resistor_to_1ROSC,							//connect 25K resistor to ROSC
				CBIT_33_Connect_a_100Ohm_resistor_between_SENP_and_SENN, 		//short SENN to SENP
				CBIT_49_Connect_VREF_and_VREG_to_GND );
	gpropenk(	GPK7_Connect_SPU_to_VBB1 );

	//DSIndex+= 10;
	//SetSubTestNumber(SubTestNmbr[DSIndex]);

	CPP_TT_LOGGING(1, 0, DSIndex); // CPP_TT_LOGGING(subtest_code, overall_code, ds_index) See funtion for notes on operation. 

    return( msSiteStat( MS_ALL ) ); // Return w/status
} // END_ETS_PRGFLOW_FUNC

int Pullup_Tests(int &DSIndex)
{
	RESULTS_STR		Pullup_Voltage_5p0_5V[NUM_SITES*5],
					Pullup_Voltage_5p0_12V[NUM_SITES*5],
					Pullup_Voltage_5p0_40V[NUM_SITES*5],
					Pullup_Voltage_3p3_5V[NUM_SITES*5],
					Pullup_Voltage_3p3_12V[NUM_SITES*5],
					Pullup_Voltage_3p3_40V[NUM_SITES*5],
					Pullup_Current_5V[NUM_SITES*5],
					Pullup_Current_12V[NUM_SITES*5],
					Pullup_Current_40V[NUM_SITES*5];

	int				site;

	double			VBB_Voltage[3] = {5, 12, 40};

	serial.write(0x84, 0xFEED);
	serial.write(0x84, 0xDACE); 
	serial.run();
	lwait(1 MSEC);

	serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
	serial.run();
	serial.dequeue(temp_read_result);

	//serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
	//serial.run();
	//serial.dequeue(temp_read_result);
	//lwait( 3 MSEC );
	//FOR_EACH_SITE(site)
	//{
	//	if(temp_read_result[site] != 2)
	//	{
	//		serial.write(0x84, 0xFEED);
	//		serial.write(0x84, 0xDACE); 
	//		serial.run();
	//		lwait(10 MSEC);

	//		serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
	//		serial.run();
	//		serial.dequeue(temp_read_result);
	//	}
	//}

	//tmMap.ana_test0.b.amux_en = 1;			//Enable analog mux 0 - NC0
	//serial.write(tmMap.ana_test0);
	//serial.run();
	//lwait( 3 MSEC );

	//tmMap.per_enable.b.nflt_out_en = 0;	// IO out en on nFLT to disable open drain
	//tmMap.per_enable.b.fg_out_en = 0;	// IO out en on FG to disable open drain
	//tmMap.per_enable.b.sys_timer_en = 1;	//
	//tmMap.per_enable.b.watchdog_en = 1;	//
	//serial.write(tmMap.per_enable);
	//serial.run();
	//lwait(1 MSEC);

	//serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
	//serial.run();
	//serial.dequeue(temp_read_result);
	//if(temp_read_result[0] != 2)
	//	lwait( 3 MSEC );


	tmMap.pin_ctrl.b.pwm_pup_dis = 0;			//Enable PWM pullup
	tmMap.pin_ctrl.b.fg_pup_dis = 0;			//Enable FG pullup
	tmMap.pin_ctrl.b.nflt_pup_dis = 0;			//Enable nFLT pullup
	tmMap.pin_ctrl.b.cs_pup_dis = 0;			//Enable CS pullup
	tmMap.pin_ctrl.b.mosi_pup_dis = 0;			//Enable MOSI pullup
	serial.write(tmMap.pin_ctrl);
	serial.run();
	lwait(5 MSEC);

	serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
	serial.run();
	serial.dequeue(temp_read_result);

	dpinforce( "PWM", "-", DIG_HI_1p8, DIG_LO );
	dpinviset( "PWM", DPIN_OFF, DIG_HI_1p8, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF);	//Pullup on PWM (SCK) 
	dpinforce( "GPBUF", "-", DIG_HI_3, DIG_LO );
	dpinviset( "GPBUF", DPIN_OFF, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on GPBUF (SDS)

	cbitclose(	CBIT_15_Connect_APU_to_FG_and_disconnect_FGBUF,
				CBIT_16_Connect_APU_to_nFLT_and_disconnect_nFLTBUF,
				CBIT_25_Connect_APU_to_CS_and_disconnect_DPIN,
				CBIT_26_Connect_APU_to_MOSI_and_disconnect_DPIN,
				CBIT_41_Connect_APU_to_PWM );
	lwait(1 MSEC);

	for(int i=0; i<3; i++)
	{
		sp100set(VBB1_SPU_GP, SP_FV, VBB_Voltage[i], SP_100V, SP_500MA ); //Set VBB to 5, 12, or 40V

		//Pull-Up Resistance
		apu12set( LOGIC_All_APU_GP , APU12_FV, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
		lwait( 8 MSEC );
		apu12mi(  LOGIC_All_APU_GP , APU12_MI_1X, 10, 13.0 );
		if(i == 0)
			groupgetresults( Pullup_Current_5V, NUM_SITES*5 ); // Order: PWM, FG, nFLT, CS, MOSI
		if(i == 1)
			groupgetresults( Pullup_Current_12V, NUM_SITES*5 ); // Order: PWM, FG, nFLT, CS, MOSI
		if(i == 2)
			groupgetresults( Pullup_Current_40V, NUM_SITES*5 ); // Order: PWM, FG, nFLT, CS, MOSI
		apu12set( LOGIC_All_APU_GP , APU12_FI, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
		lwait(5 MSEC);
		apu12set( LOGIC_All_APU_GP , APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );

		//Pull-Up Voltage 5.0
		apu12set( LOGIC_All_APU_GP , APU12_FI, 0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
		lwait( 10 MSEC );
		apu12mv(  LOGIC_All_APU_GP , 50, 10);
		if(i == 0)
			groupgetresults( Pullup_Voltage_5p0_5V, NUM_SITES*5 ); // Order: PWM, FG, nFLT, CS, MOSI
		if(i == 1)
			groupgetresults( Pullup_Voltage_5p0_12V, NUM_SITES*5 ); // Order: PWM, FG, nFLT, CS, MOSI
		if(i == 2)
			groupgetresults( Pullup_Voltage_5p0_40V, NUM_SITES*5 ); // Order: PWM, FG, nFLT, CS, MOSI

		apu12set( LOGIC_All_APU_GP , APU12_OFF, 0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	}

	cbitopen(	CBIT_15_Connect_APU_to_FG_and_disconnect_FGBUF,
				CBIT_41_Connect_APU_to_PWM );

	dpinforce( "PWM", "0", DIG_HI_3, DIG_LO ); 
	dpinviset( "PWM", DPIN_LOAD, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on PWM (SCK) 
	dpinforce( "GPBUF", "0", DIG_HI_3, DIG_LO );
	dpinviset( "GPBUF", DPIN_LOAD, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on GPBUF (SDS)

	lwait( 1 MSEC );

	tmMap.trim_cfg1.b.sel_io_sup_1v8 = 1;		//Change IO Supply from 5V to 3.3V
	serial.write(tmMap.trim_cfg1);
	serial.run();

	dpinforce( "PWM", "-", DIG_HI_1p8, DIG_LO );
	dpinviset( "PWM", DPIN_OFF, DIG_HI_1p8, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF);	//Pullup on PWM (SCK) 
	dpinforce( "GPBUF", "-", DIG_HI_3, DIG_LO );
	dpinviset( "GPBUF", DPIN_OFF, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on GPBUF (SDS)

	cbitclose(	CBIT_15_Connect_APU_to_FG_and_disconnect_FGBUF,
				CBIT_41_Connect_APU_to_PWM );

	for(int i=0; i<3; i++)
	{
		sp100set(VBB1_SPU_GP, SP_FV, VBB_Voltage[i], SP_100V, SP_500MA ); //Set VBB to 5, 12, or 40V

		//Pull-Up Voltage 3.3V
		apu12set( LOGIC_All_APU_GP , APU12_FI, 0, APU12_3p6V, APU12_200MA, APU12_PIN_TO_VI );
		lwait( 15 MSEC );
		apu12mv(  LOGIC_All_APU_GP , 50, 10);
		if(i == 0)
			groupgetresults( Pullup_Voltage_3p3_5V, NUM_SITES*5 ); // Order: PWM, FG, nFLT, CS, MOSI
		if(i == 1)
			groupgetresults( Pullup_Voltage_3p3_12V, NUM_SITES*5 ); // Order: PWM, FG, nFLT, CS, MOSI
		if(i == 2)
			groupgetresults( Pullup_Voltage_3p3_40V, NUM_SITES*5 ); // Order: PWM, FG, nFLT, CS, MOSI

		apu12set( LOGIC_All_APU_GP , APU12_OFF, 0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	}

	cbitopen(	CBIT_15_Connect_APU_to_FG_and_disconnect_FGBUF,
				CBIT_16_Connect_APU_to_nFLT_and_disconnect_nFLTBUF,
				CBIT_25_Connect_APU_to_CS_and_disconnect_DPIN,
				CBIT_26_Connect_APU_to_MOSI_and_disconnect_DPIN,
				CBIT_41_Connect_APU_to_PWM );

	dpinforce( "PWM", "0", DIG_HI_3, DIG_LO ); 
	dpinviset( "PWM", DPIN_LOAD, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on PWM (SCK) 
	dpinforce( "GPBUF", "0", DIG_HI_3, DIG_LO );
	dpinviset( "GPBUF", DPIN_LOAD, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on GPBUF (SDS)

	lwait(1 MSEC);

	tmMap.trim_cfg1.b.sel_io_sup_1v8 = 0;		//Change IO Supply from 5V to 3.3V
	serial.write(tmMap.trim_cfg1);
	serial.run();

	FOR_EACH_SITE(site) 
	{
		//////should probably use measured pull-up values instead of ideal
		msLogResult( site, DSIndex,		Pullup_Voltage_5p0_5V[site*5].value);													// PWM pull up voltage 5.0
		msLogResult( site, DSIndex+1,	Pullup_Voltage_3p3_5V[site*5].value);													// PWM pull up voltage 3.3
		msLogResult( site, DSIndex+2,	Pullup_Voltage_5p0_5V[site*5].value / -(Pullup_Current_5V[site*5].value));				// PWM pull up resistance
		msLogResult( site, DSIndex+3,	Pullup_Voltage_5p0_12V[site*5].value);													// PWM pull up voltage 5.0
		msLogResult( site, DSIndex+4,	Pullup_Voltage_3p3_12V[site*5].value);													// PWM pull up voltage 3.3
		msLogResult( site, DSIndex+5,	Pullup_Voltage_5p0_12V[site*5].value / -(Pullup_Current_12V[site*5].value));			// PWM pull up resistance
		msLogResult( site, DSIndex+6,	Pullup_Voltage_5p0_40V[site*5].value);													// PWM pull up voltage 5.0
		msLogResult( site, DSIndex+7,	Pullup_Voltage_3p3_40V[site*5].value);													// PWM pull up voltage 3.3
		msLogResult( site, DSIndex+8,	Pullup_Voltage_5p0_40V[site*5].value / -(Pullup_Current_40V[site*5].value));			// PWM pull up resistance

		msLogResult( site, DSIndex+9,	Pullup_Voltage_5p0_5V[(site*5)+1].value);												// FG pull up voltage 5.0
		msLogResult( site, DSIndex+10,	Pullup_Voltage_3p3_5V[(site*5)+1].value);												// FG pull up voltage 3.3
		msLogResult( site, DSIndex+11,	Pullup_Voltage_5p0_5V[(site*5)+1].value / -(Pullup_Current_5V[(site*5)+1].value));		// FG pull up resistance
		msLogResult( site, DSIndex+12,	Pullup_Voltage_5p0_12V[(site*5)+1].value);												// FG pull up voltage 5.0
		msLogResult( site, DSIndex+13,	Pullup_Voltage_3p3_12V[(site*5)+1].value);												// FG pull up voltage 3.3
		msLogResult( site, DSIndex+14,	Pullup_Voltage_5p0_12V[(site*5)+1].value / -(Pullup_Current_12V[(site*5)+1].value));	// FG pull up resistance
		msLogResult( site, DSIndex+15,	Pullup_Voltage_5p0_40V[(site*5)+1].value);												// FG pull up voltage 5.0
		msLogResult( site, DSIndex+16,	Pullup_Voltage_3p3_40V[(site*5)+1].value);												// FG pull up voltage 3.3
		msLogResult( site, DSIndex+17,	Pullup_Voltage_5p0_40V[(site*5)+1].value / -(Pullup_Current_40V[(site*5)+1].value));	// FG pull up resistance

		msLogResult( site, DSIndex+18,	Pullup_Voltage_5p0_5V[(site*5)+2].value);												// nFLT pull up voltage 5.0
		msLogResult( site, DSIndex+19,	Pullup_Voltage_3p3_5V[(site*5)+2].value);												// nFLT pull up voltage 3.3
		msLogResult( site, DSIndex+20,	Pullup_Voltage_5p0_5V[(site*5)+2].value / -(Pullup_Current_5V[(site*5)+2].value));		// nFLT pull up resistance
		msLogResult( site, DSIndex+21,	Pullup_Voltage_5p0_12V[(site*5)+2].value);												// nFLT pull up voltage 5.0
		msLogResult( site, DSIndex+22,	Pullup_Voltage_3p3_12V[(site*5)+2].value);												// nFLT pull up voltage 3.3
		msLogResult( site, DSIndex+23,	Pullup_Voltage_5p0_12V[(site*5)+2].value / -(Pullup_Current_12V[(site*5)+2].value));	// nFLT pull up resistance
		msLogResult( site, DSIndex+24,	Pullup_Voltage_5p0_40V[(site*5)+2].value);												// nFLT pull up voltage 5.0
		msLogResult( site, DSIndex+25,	Pullup_Voltage_3p3_40V[(site*5)+2].value);												// nFLT pull up voltage 3.3
		msLogResult( site, DSIndex+26,	Pullup_Voltage_5p0_40V[(site*5)+2].value / -(Pullup_Current_40V[(site*5)+2].value));	// nFLT pull up resistance

		msLogResult( site, DSIndex+27,	Pullup_Voltage_5p0_5V[(site*5)+3].value);												// CS pull up voltage 5.0
		msLogResult( site, DSIndex+28,	Pullup_Voltage_3p3_5V[(site*5)+3].value);												// CS pull up voltage 3.3
		msLogResult( site, DSIndex+29,	Pullup_Voltage_5p0_5V[(site*5)+3].value / -(Pullup_Current_5V[(site*5)+3].value));		// CS pull up resistance
		msLogResult( site, DSIndex+30,	Pullup_Voltage_5p0_12V[(site*5)+3].value);												// CS pull up voltage 5.0
		msLogResult( site, DSIndex+31,	Pullup_Voltage_3p3_12V[(site*5)+3].value);												// CS pull up voltage 3.3
		msLogResult( site, DSIndex+32,	Pullup_Voltage_5p0_12V[(site*5)+3].value / -(Pullup_Current_12V[(site*5)+3].value));	// CS pull up resistance
		msLogResult( site, DSIndex+33,	Pullup_Voltage_5p0_40V[(site*5)+3].value);												// CS pull up voltage 5.0
		msLogResult( site, DSIndex+34,	Pullup_Voltage_3p3_40V[(site*5)+3].value);												// CS pull up voltage 3.3
		msLogResult( site, DSIndex+35,	Pullup_Voltage_5p0_40V[(site*5)+3].value / -(Pullup_Current_40V[(site*5)+3].value));	// CS pull up resistance

		msLogResult( site, DSIndex+36,	Pullup_Voltage_5p0_5V[(site*5)+4].value);												// MOSI pull up voltage 5.0
		msLogResult( site, DSIndex+37,  Pullup_Voltage_3p3_5V[(site*5)+4].value);												// MOSI pull up voltage 3.3
		msLogResult( site, DSIndex+38,	Pullup_Voltage_5p0_5V[(site*5)+4].value / -(Pullup_Current_5V[(site*5)+4].value));		// MOSI pull up resistance
		msLogResult( site, DSIndex+39,	Pullup_Voltage_5p0_12V[(site*5)+4].value);												// MOSI pull up voltage 5.0
		msLogResult( site, DSIndex+40,  Pullup_Voltage_3p3_12V[(site*5)+4].value);												// MOSI pull up voltage 3.3
		msLogResult( site, DSIndex+41,	Pullup_Voltage_5p0_12V[(site*5)+4].value / -(Pullup_Current_12V[(site*5)+4].value));	// MOSI pull up resistance
		msLogResult( site, DSIndex+42,	Pullup_Voltage_5p0_40V[(site*5)+4].value);												// MOSI pull up voltage 5.0
		msLogResult( site, DSIndex+43,  Pullup_Voltage_3p3_40V[(site*5)+4].value);												// MOSI pull up voltage 3.3
		msLogResult( site, DSIndex+44,	Pullup_Voltage_5p0_40V[(site*5)+4].value / -(Pullup_Current_40V[(site*5)+4].value));	// MOSI pull up resistance
	}

	sp100set(VBB1_SPU_GP, SP_FV, 5, SP_100V, SP_500MA ); //typically power up VBB on the part to 12V 

	DSIndex = DSIndex + 45;
	SetSubTestNumber( SubTestNmbr[DSIndex] );
	if fastBin()	return( msSiteStat( MS_ALL ) );

	return SUCCESS;
}
int Input_Current(int &DSIndex)
{
	RESULTS_STR			logic_in_high_5V[NUM_SITES*4],
						logic_in_high_12V[NUM_SITES*4],
						logic_in_high_40V[NUM_SITES*4],
						logic_in_low_5V[NUM_SITES*4],
						logic_in_low_12V[NUM_SITES*4],
						logic_in_low_40V[NUM_SITES*4];

	double				logic_hi_max	= 2.0, 
						logic_low_max	= 0.8,
						VBB_Voltage[3]	= {5, 12, 40};

	int					idx = 0,
						site;

	dpinforce( "PWM", "0", DIG_HI_3, DIG_LO ); 
	dpinviset( "PWM", DPIN_LOAD, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on PWM (SCK) 
	dpinforce( "GPBUF", "0", DIG_HI_3, DIG_LO );
	dpinviset( "GPBUF", DPIN_LOAD, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on GPBUF (SDS)

	lwait(1 MSEC);

	serial.write(0x84, 0xFEED);
	serial.write(0x84, 0xDACE); 
	serial.run();
	lwait(1 MSEC);

	serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
	serial.run();
	serial.dequeue(temp_read_result);

	tmMap.ftm_ft_en.b.vds_en = 0;				// Disable VDS fault
	tmMap.ftm_ft_en.b.ot_en	= 0;	
	tmMap.ftm_ft_en.b.wd_en	= 0;
	tmMap.ftm_ft_en.b.sfsm_rst_en = 0;	
	serial.write(tmMap.ftm_ft_en);
	serial.run();

	tmMap.pin_ctrl.b.fg_pup_dis = 1;		// disable FG_RD pullup
	tmMap.pin_ctrl.b.nflt_pup_dis = 1;		// disable nFLT pullup
	tmMap.pin_ctrl.b.pwm_pup_dis = 1;		// disable pwm pullup  
	tmMap.pin_ctrl.b.cs_pup_dis = 1;		// disable cs pullup  
	tmMap.pin_ctrl.b.mosi_pup_dis = 1;		// disable mosi pullup  

	serial.write(tmMap.pin_ctrl);
	serial.run(); 

	if(0)
	{
		// Set up for input curents AS WELL AS Output Leakage and Vsat, to eliminate need for multiple device power-downs and ups
		//JV: Added this to turn on nflt_out_en and fgrd_out_en on BB DSC. This enables the open drain. I2C is also set to be disabled to enable FGRD open drain. 
		tmMap.per_enable.b.nflt_out_en = 1;		// IO out en on nFLT to enable open drain
		tmMap.per_enable.b.fg_out_en = 1;		// IO out en on FG to enable open drain
		tmMap.per_enable.b.sys_timer_en = 1;	//
		tmMap.per_enable.b.watchdog_en = 1;		//
		serial.write(tmMap.per_enable);
		serial.run();
	}

	dpinforce( "PWM", "-", DIG_HI_3, DIG_LO ); 
	dpinviset( "PWM", DPIN_LOAD, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on PWM (SCK) 
	dpinforce( "GPBUF", "-", DIG_HI_3, DIG_LO );
	dpinviset( "GPBUF", DPIN_LOAD, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on GPBUF (SDS)

	cbitclose(	CBIT_15_Connect_APU_to_FG_and_disconnect_FGBUF,
				CBIT_16_Connect_APU_to_nFLT_and_disconnect_nFLTBUF,
				CBIT_25_Connect_APU_to_CS_and_disconnect_DPIN,
				CBIT_26_Connect_APU_to_MOSI_and_disconnect_DPIN,
				CBIT_41_Connect_APU_to_PWM );


	for(int i=0; i<3; i++)
	{
		sp100set(VBB1_SPU_GP, SP_FV, VBB_Voltage[i], SP_100V, SP_500MA ); //Set VBB to 5, 12, or 40V
		lwait(5 MSEC);
		// Set input high (PWM, FG, MOSI, CS)
		//Note: PWM will see higher current due to total 290Kohm to ground on PWM: 5.5V/290K=19uA 
		apu12set( LOGIC_IN_APU_GP , APU12_FV, logic_hi_max, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
		lwait( 1 MSEC );
		apu12mi(  LOGIC_IN_APU_GP , APU12_MI_1X, 52, 10.0 );
		if(i == 0)
		{
			groupgetresults( logic_in_high_5V, NUM_SITES*4 );
			msScaleDataAll( 1E3, logic_in_high_5V, NUM_SITES*4 ); //convert from mA to uA
		}
		if(i == 1)
		{
			groupgetresults( logic_in_high_12V, NUM_SITES*4 );
			msScaleDataAll( 1E3, logic_in_high_12V, NUM_SITES*4 ); //convert from mA to uA
		}
		if(i == 2)
		{
			groupgetresults( logic_in_high_40V, NUM_SITES*4 );
			msScaleDataAll( 1E3, logic_in_high_40V, NUM_SITES*4 ); //convert from mA to uA
		}
	}

	for(int i=0; i<3; i++)
	{
		sp100set(VBB1_SPU_GP, SP_FV, VBB_Voltage[i], SP_100V, SP_500MA ); //Set VBB to 5, 12, or 40V

		// Set input high (PWM, FG, MOSI, CS)
		// Set input low
		apu12set( LOGIC_IN_APU_GP , APU12_FV, logic_low_max, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
		lwait( 1 MSEC );
		apu12mi(  LOGIC_IN_APU_GP , APU12_MI_1X, 52, 10.0 );
		if(i == 0)
		{
			groupgetresults( logic_in_low_5V, NUM_SITES*4 );
			msScaleDataAll( 1E3, logic_in_low_5V, NUM_SITES*4 ); //convert from mA to uA
		}
		if(i == 1)
		{
			groupgetresults( logic_in_low_12V, NUM_SITES*4 );
			msScaleDataAll( 1E3, logic_in_low_12V, NUM_SITES*4 ); //convert from mA to uA
		}
		if(i == 2)
		{
			groupgetresults( logic_in_low_40V, NUM_SITES*4 );
			msScaleDataAll( 1E3, logic_in_low_40V, NUM_SITES*4 ); //convert from mA to uA
		}

		apu12set( LOGIC_IN_APU_GP , APU12_OFF, logic_hi_max, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	}

	// Datalog the input current

	sp100set(VBB1_SPU_GP, SP_FV, 5, SP_100V, SP_500MA ); //Set VBB to 5, 12, or 40V

	FOR_EACH_SITE(site) 
	{
		//////should probably use measured pull-up values instead of ideal
		msLogResult( site, DSIndex,			logic_in_high_5V[site*4].value);													// PWM
		msLogResult( site, DSIndex+1,		logic_in_high_12V[site*4].value);													// PWM
		msLogResult( site, DSIndex+2,		logic_in_high_40V[site*4].value);													// PWM
		msLogResult( site, DSIndex+3,		logic_in_low_5V[site*4].value);														// PWM
		msLogResult( site, DSIndex+4,		logic_in_low_12V[site*4].value);													// PWM
		msLogResult( site, DSIndex+5,		logic_in_low_40V[site*4].value);													// PWM

		msLogResult( site, DSIndex+6,		logic_in_high_5V[site*4+1].value);													// FG
		msLogResult( site, DSIndex+7,		logic_in_high_12V[site*4+1].value);													// FG
		msLogResult( site, DSIndex+8,		logic_in_high_40V[site*4+1].value);													// FG
		msLogResult( site, DSIndex+9,		logic_in_low_5V[site*4+1].value);													// FG
		msLogResult( site, DSIndex+10,		logic_in_low_12V[site*4+1].value);													// FG
		msLogResult( site, DSIndex+11,		logic_in_low_40V[site*4+1].value);													// FG

		msLogResult( site, DSIndex+12,		logic_in_high_5V[site*4+2].value);													// MOSI
		msLogResult( site, DSIndex+13,		logic_in_high_12V[site*4+2].value);													// MOSI
		msLogResult( site, DSIndex+14,		logic_in_high_40V[site*4+2].value);													// MOSI
		msLogResult( site, DSIndex+15,		logic_in_low_5V[site*4+2].value);													// MOSI
		msLogResult( site, DSIndex+16,		logic_in_low_12V[site*4+2].value);													// MOSI
		msLogResult( site, DSIndex+17,		logic_in_low_40V[site*4+2].value);													// MOSI

		msLogResult( site, DSIndex+18,		logic_in_high_5V[site*4+3].value);													// CS
		msLogResult( site, DSIndex+19,		logic_in_high_12V[site*4+3].value);													// CS
		msLogResult( site, DSIndex+20,		logic_in_high_40V[site*4+3].value);													// CS
		msLogResult( site, DSIndex+21,		logic_in_low_5V[site*4+3].value);													// CS
		msLogResult( site, DSIndex+22,		logic_in_low_12V[site*4+3].value);													// CS
		msLogResult( site, DSIndex+23,		logic_in_low_40V[site*4+3].value);													// CS

	}


	DSIndex = DSIndex + 24;
	SetSubTestNumber( SubTestNmbr[DSIndex] );
	if fastBin()	return( msSiteStat( MS_ALL ) );


	cbitopen(	CBIT_15_Connect_APU_to_FG_and_disconnect_FGBUF,
				CBIT_16_Connect_APU_to_nFLT_and_disconnect_nFLTBUF,
				CBIT_25_Connect_APU_to_CS_and_disconnect_DPIN,
				CBIT_26_Connect_APU_to_MOSI_and_disconnect_DPIN,
				CBIT_41_Connect_APU_to_PWM );

	return SUCCESS;
}
int Logic_Input_Thresh(int &DSIndex)
{
	RESULTS_STR		Logic_PWM_hi[3][NUM_SITES],
					Logic_PWM_lo[3][NUM_SITES],
					Logic_FG_hi[3][NUM_SITES],
					Logic_FG_lo[3][NUM_SITES],
					Logic_MOSI_hi[3][NUM_SITES],
					Logic_MOSI_lo[3][NUM_SITES],
					Logic_CS_hi[3][NUM_SITES],
					Logic_CS_lo[3][NUM_SITES];

	double 			logic_hi_max = 5.5, 
					logic_low_max = 0.8,
					Schmidt_Trip_Hi[NUM_SITES][3],
					Schmidt_Trip_Lo[NUM_SITES][3],
					Logic_Hysteresis[NUM_SITES][3],
					VBB_Voltage[3]	= {5, 12, 40};

	int				site = 0;

	//Make sure that we can perform serial writes

	dpinforce( "PWM", "0", DIG_HI_3, DIG_LO ); 
	dpinviset( "PWM", DPIN_LOAD, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on PWM (SCK) 
	dpinforce( "GPBUF", "0", DIG_HI_3, DIG_LO );
	dpinviset( "GPBUF", DPIN_LOAD, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on GPBUF (SDS)
	lwait(1 MSEC);

/////////////////////////////////////////////////////////////////////////////////////////////////////
	//PWM Thresh

	serial.write(0x84, 0xFEED);
	serial.write(0x84, 0xDACE); 
	serial.run();
	lwait(1 MSEC);

	serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
	serial.run();
	serial.dequeue(temp_read_result);

	//Test mode setup to mux out PWM Schmidt trigger via dmux 
	tmMap.dft_dmux.b.dmux0_toggle_sel = 0;	// Disable digital mux 0
	tmMap.dft_dmux.b.dmux0_sel = 73;		// digital input: extpwm_in_ai
	serial.write(tmMap.dft_dmux);
	serial.run();
	lwait(1 MSEC);

	tmMap.ana_test0.b.amux_en = 0;		// Disable analog mux 0
	serial.write(tmMap.ana_test0);
	serial.run();

	tmMap.dft_ctrl0.b.nc0_dft_en = 1;	// DMUX0 Enable - NC0
	serial.write(tmMap.dft_ctrl0);
	serial.run();
	lwait(1 MSEC);

	//JV: I was finding that many DUTs needed this TM again to actually enter it
		tmMap.dft_dmux.b.dmux0_toggle_sel = 0;	// Disable digital mux 0 - nFLT
		tmMap.dft_dmux.b.dmux0_sel = 73;		// digital input: extpwm_in_ai
		serial.write(tmMap.dft_dmux);
		serial.run();
		lwait(1 MSEC);


	tmMap.pin_ctrl.b.pwm_pup_dis = 0;	// Disable PWM pullup
	serial.write(tmMap.pin_ctrl);
	serial.run();
	lwait(1 MSEC);

	serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
	serial.run();
	serial.dequeue(temp_read_result);

	dpinforce( "PWM", "-", DIG_HI_3, DIG_LO );
	dpinviset( "PWM", DPIN_OFF, DIG_HI_3, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on PWM (SCK) 
	lwait(1 MSEC);

	//Make connections for APU and QMS
	cbitclose(	CBIT_20_Connect_QMS_to_NC0,		//QMS to NC0
				CBIT_41_Connect_APU_to_PWM );	//APU to PWM

	lwait(1 MSEC);

	//Set up for running AWG on PWM pin and measuring via QMSB on nFLT
	qmsset( QMSB_GP, QMS_5V , QMS_10KHZ );
 
	for(int i=0; i<3; i++)
	{
		sp100set(VBB1_SPU_GP, SP_FV, VBB_Voltage[i], SP_100V, SP_500MA ); //Set VBB to 5, 12, or 40V
		lwait(3 MSEC);

		apu12set(PWM_APU2_GP, APU12_FVAWG, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
		apu12awgselect( PWM_APU2_GP, "PWM_LOGIC_THRESH_AWG", 1, (sizeof(PWM_LOGIC_THRESH_AWG_Data)/sizeof(double)), 0 );
		apu12adcmode( PWM_APU2_GP, APU12_MV, 1 );
		lwait(2 MSEC);
		
		qmsadcmode( QMSB_GP, QMS_ADC12 );

		mcuconnect( MCU_CH0, "GROUP%d", PWM_APU2_GP);
		mcuconnect( MCU_CH0, "GROUP%d", QMSB_GP);
		lwait(1 MSEC);

		mcurun( PWM_LOGIC_THRESH_SEQ, MCU_NODIGITAL );	//run pattern
		lwait(1 MSEC); 

		namearray( "PWM_Thresholds" , NAMEARRAY_QMS_DSP, QMSB_GP, 1 );   //initialize array for measuring Schmidt comp trip point using QMS on nFLT pin
		lwait(1 MSEC);
		dspwhereat( "PWM_Thresholds", 1, (sizeof(PWM_LOGIC_THRESH_AWG_Data)/sizeof(double))/2, 0.5 );   //search QMS results for rising edge trip point index
		groupgetresults( Logic_PWM_hi[i], NUM_SITES ); 
		dspwhereat( "PWM_Thresholds", (sizeof(PWM_LOGIC_THRESH_AWG_Data)/sizeof(double)), (sizeof(PWM_LOGIC_THRESH_AWG_Data)/sizeof(double))/2, 1.4 );   //search QMS results for falling edge trip point index
		groupgetresults( Logic_PWM_lo[i], NUM_SITES );

		apu12set(PWM_APU2_GP, APU12_FVAWG, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	}

	//if(Logic_Hi_Idx[0].value < 50)
		//lwait(1 MSEC);

	// PWM Cleanup
	apu12set(PWM_APU2_GP, APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	mcuconnect( MCU_CHLOFF, "GROUP%d", PWM_APU2_GP);
	mcuconnect( MCU_CHLOFF, "GROUP%d", QMSB_GP);
	apu12adcmode( PWM_APU2_GP, APU12_ADC_OFF, 1 );

	lwait(1 MSEC);

	// Log PWM Thresholds

	FOR_EACH_SITE( site )
	{
		for(int i=0; i<3; i++)
		{
			Schmidt_Trip_Hi[site][i] = PWM_LOGIC_THRESH_AWG_Data[(int)Logic_PWM_hi[i][site].value];
			Schmidt_Trip_Lo[site][i] = PWM_LOGIC_THRESH_AWG_Data[(int)Logic_PWM_lo[i][site].value];
			Logic_Hysteresis[site][i] = (Schmidt_Trip_Hi[site][i] - Schmidt_Trip_Lo[site][i])*1000;
		}
	}


	FOR_EACH_SITE( site )
	{
		msLogResult(site, DSIndex,		Schmidt_Trip_Hi[site][0]);
		msLogResult(site, DSIndex+1,	Schmidt_Trip_Hi[site][1]);
		msLogResult(site, DSIndex+2,	Schmidt_Trip_Hi[site][2]);
		msLogResult(site, DSIndex+3,	Schmidt_Trip_Lo[site][0]); 
		msLogResult(site, DSIndex+4,	Schmidt_Trip_Lo[site][1]); 
		msLogResult(site, DSIndex+5,	Schmidt_Trip_Lo[site][2]); 
		msLogResult(site, DSIndex+6,	Logic_Hysteresis[site][0]);
		msLogResult(site, DSIndex+7,	Logic_Hysteresis[site][1]);
		msLogResult(site, DSIndex+8,	Logic_Hysteresis[site][2]);
	}

	if( dsc == AA )
	{
		cbitopen(	CBIT_41_Connect_APU_to_PWM );	//QMS to PWM

		DSIndex += 27;
		SetSubTestNumber( SubTestNmbr[DSIndex] );
		if fastBin()	return( msSiteStat( MS_ALL ) );
		dspfreedata_all();
	}
	if( dsc == AB || dsc == AC || dsc == AD || dsc == BA)
	{
////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	//FG
		DSIndex += 9;
		SetSubTestNumber( SubTestNmbr[DSIndex] );

		sp100set(VBB1_SPU_GP, SP_FV, 0, SP_30V, SP_100MA ); //Power part down
		lwait(3 MSEC);
		sp100set(VBB1_SPU_GP, SP_FV, 12, SP_100V, SP_100MA ); //Power up VBB to 40V to create a VBB_OV condition
		lwait(25 MSEC);

		cbitopen(	CBIT_41_Connect_APU_to_PWM );	//QMS to PWM

		dpinforce( "PWM", "0", DIG_HI_3, DIG_LO ); 
		dpinviset( "PWM", DPIN_LOAD, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on PWM (SCK) 
		dpinforce( "GPBUF", "0", DIG_HI_3, DIG_LO );
		dpinviset( "GPBUF", DPIN_LOAD, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on GPBUF (SDS)

		serial.write(0x84, 0xFEED);
		serial.write(0x84, 0xDACE); 
		serial.run();
		lwait(1 MSEC);

		serial.write(0x84, 0xFEED);
		serial.write(0x84, 0xDACE); 
		serial.run();
		lwait(1 MSEC);

		serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
		serial.run();
		serial.dequeue(temp_read_result);

		tmMap.dft_ctrl0.b.nc0_dft_en = 1;	// DMUX0 Enable - NC0
		serial.write(tmMap.dft_ctrl0);
		serial.run();
		lwait(1 MSEC);

		serial.read(tmMap.dft_ctrl0); 
		serial.run();
		serial.dequeue(temp_read_result);

		//tmMap.dft_dmux.b.dmux0_toggle_sel = 0;	// Disable digital mux 0 - nFLT
		tmMap.dft_dmux.b.dmux0_sel = 80;		// Digital input: fg_in_ai
		serial.write(tmMap.dft_dmux);
		serial.run();
		lwait(1 MSEC);

		serial.read(tmMap.dft_dmux); 
		serial.run();
		serial.dequeue(temp_read_result);

		dpinforce( "GPBUF", "-", DIG_HI_3, DIG_LO );
		dpinviset( "GPBUF", DPIN_OFF, DIG_HI_3, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on FG 
		lwait(1 MSEC);

		cbitclose( CBIT_15_Connect_APU_to_FG_and_disconnect_FGBUF );

		//Set up for running AWG on PWM pin and measuring via QMSB on FG
		qmsset( QMSB_GP, QMS_5V , QMS_10KHZ );

		for(int i=0; i<3; i++)
		{
			sp100set(VBB1_SPU_GP, SP_FV, VBB_Voltage[i], SP_100V, SP_500MA ); //Set VBB to 5, 12, or 40V
			lwait(3 MSEC);

			apu12set(FG_APU3_GP, APU12_FVAWG, 1.2, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
			apu12awgselect( FG_APU3_GP, "FG_LOGIC_THRESH_AWG", 1, (sizeof(FG_LOGIC_THRESH_AWG_Data)/sizeof(double)), 0 );
			apu12adcmode( FG_APU3_GP, APU12_MV, 1 );
			lwait(2 MSEC);
			
			qmsadcmode( QMSB_GP, QMS_ADC12 );

			mcuconnect( MCU_CH0, "GROUP%d", FG_APU3_GP);
			mcuconnect( MCU_CH0, "GROUP%d", QMSB_GP);
			lwait(1 MSEC);

			mcurun( FG_LOGIC_THRESH_SEQ, MCU_NODIGITAL );	//run pattern
			lwait(1 MSEC); 

			namearray( "FG_Thresholds" , NAMEARRAY_QMS_DSP, QMSB_GP, 1 );   //initialize array for measuring Schmidt comp trip point using QMS on FG pin
			lwait(1 MSEC);
			dspwhereat( "FG_Thresholds", 1, (sizeof(FG_LOGIC_THRESH_AWG_Data)/sizeof(double))/2, 0.5 );   //search QMS results for rising edge trip point index
			groupgetresults( Logic_FG_hi[i], NUM_SITES ); 
			dspwhereat( "FG_Thresholds", (sizeof(FG_LOGIC_THRESH_AWG_Data)/sizeof(double)), (sizeof(FG_LOGIC_THRESH_AWG_Data)/sizeof(double))/2, 1.4 );   //search QMS results for falling edge trip point index
			groupgetresults( Logic_FG_lo[i], NUM_SITES );

		}

		apu12set(FG_APU3_GP, APU12_FVAWG, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );

		//if(Logic_Hi_Idx[0].value < 50)
			//lwait(1 MSEC);

		// FG Cleanup
		apu12set(FG_APU3_GP, APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
		mcuconnect( MCU_CHLOFF, "GROUP%d", FG_APU3_GP);
		mcuconnect( MCU_CHLOFF, "GROUP%d", QMSB_GP);
		apu12adcmode( FG_APU3_GP, APU12_ADC_OFF, 1 );
		lwait(1 MSEC);

		// Log FG Thresholds
		FOR_EACH_SITE( site )
		{
			for(int i=0; i<3; i++)
			{
				Schmidt_Trip_Hi[site][i] = FG_LOGIC_THRESH_AWG_Data[(int)Logic_FG_hi[i][site].value];
				Schmidt_Trip_Lo[site][i] = FG_LOGIC_THRESH_AWG_Data[(int)Logic_FG_lo[i][site].value];
				Logic_Hysteresis[site][i] = (Schmidt_Trip_Hi[site][i] - Schmidt_Trip_Lo[site][i])*1000;
			}
		}


		FOR_EACH_SITE( site )
		{
			msLogResult(site, DSIndex,		Schmidt_Trip_Hi[site][0]);
			msLogResult(site, DSIndex+1,	Schmidt_Trip_Hi[site][1]);
			msLogResult(site, DSIndex+2,	Schmidt_Trip_Hi[site][2]);
			msLogResult(site, DSIndex+3,	Schmidt_Trip_Lo[site][0]); 
			msLogResult(site, DSIndex+4,	Schmidt_Trip_Lo[site][1]); 
			msLogResult(site, DSIndex+5,	Schmidt_Trip_Lo[site][2]); 
			msLogResult(site, DSIndex+6,	Logic_Hysteresis[site][0]);
			msLogResult(site, DSIndex+7,	Logic_Hysteresis[site][1]);
			msLogResult(site, DSIndex+8,	Logic_Hysteresis[site][2]);
		}

		cbitopen( CBIT_15_Connect_APU_to_FG_and_disconnect_FGBUF );


		DSIndex += 9;
		SetSubTestNumber( SubTestNmbr[DSIndex] );
		if fastBin()	return( msSiteStat( MS_ALL ) );
		dspfreedata_all();

////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	//MOSI and CS

		sp100set(VBB1_SPU_GP, SP_FV, 0, SP_30V, SP_100MA ); //Power part down
		lwait(3 MSEC);
		sp100set(VBB1_SPU_GP, SP_FV, 12, SP_100V, SP_100MA ); //Power up VBB to 40V to create a VBB_OV condition
		lwait(25 MSEC);

		dpinforce( "PWM", "0", DIG_HI_3, DIG_LO ); 
		dpinviset( "PWM", DPIN_LOAD, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on PWM (SCK) 
		dpinforce( "GPBUF", "0", DIG_HI_3, DIG_LO );
		dpinviset( "GPBUF", DPIN_LOAD, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on GPBUF (SDS)

		serial.write(0x84, 0xFEED);
		serial.write(0x84, 0xDACE); 
		serial.run();
		lwait(1 MSEC);

		serial.write(0x84, 0xFEED);
		serial.write(0x84, 0xDACE); 
		serial.run();
		lwait(1 MSEC);

		serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
		serial.run();
		serial.dequeue(temp_read_result);

		tmMap.dft_ctrl0.b.nc0_dft_en = 1;	// DMUX0 Enable - NC0
		tmMap.dft_ctrl0.b.mosi_dft_en = 1;
		serial.write(tmMap.dft_ctrl0);
		serial.run();
		lwait(1 MSEC);	

		//tmMap.dft_dmux.b.dmux0_toggle_sel = 0;	// Disable digital mux 0
		tmMap.dft_dmux.b.dmux0_sel = 83;		// Digital input: MOSI_in_ai
		serial.write(tmMap.dft_dmux);
		serial.run();
		lwait(1 MSEC);

		cbitclose(	CBIT_25_Connect_APU_to_CS_and_disconnect_DPIN,			//apu to CS
					CBIT_26_Connect_APU_to_MOSI_and_disconnect_DPIN);		//apu to MOSI


		////Mosi First

		//Set up for running AWG on PWM pin and measuring via QMSB on MOSI
		qmsset( QMSB_GP, QMS_5V , QMS_10KHZ );
	 
		for(int i=0; i<3; i++)
		{
			sp100set(VBB1_SPU_GP, SP_FV, VBB_Voltage[i], SP_100V, SP_500MA ); //Set VBB to 5, 12, or 40V
			lwait(3 MSEC);

			apu12set(MOSI_OUTA_APU10_GP, APU12_FVAWG, 1.2, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
			apu12awgselect( MOSI_OUTA_APU10_GP, "MOSI_LOGIC_THRESH_AWG", 1, (sizeof(MOSI_LOGIC_THRESH_AWG_Data)/sizeof(double)), 0 );
			apu12adcmode( MOSI_OUTA_APU10_GP, APU12_MV, 1 );
			lwait(2 MSEC);
			
			qmsadcmode( QMSB_GP, QMS_ADC12 );

			mcuconnect( MCU_CH0, "GROUP%d", MOSI_OUTA_APU10_GP);
			mcuconnect( MCU_CH0, "GROUP%d", QMSB_GP);
			lwait(1 MSEC);

			mcurun( MOSI_LOGIC_THRESH_SEQ, MCU_NODIGITAL );	//run pattern
			lwait(1 MSEC); 

			namearray( "MOSI_Thresholds" , NAMEARRAY_QMS_DSP, QMSB_GP, 1 );   //initialize array for measuring Schmidt comp trip point using QMS on MOSI pin
			lwait(1 MSEC);
			dspwhereat( "MOSI_Thresholds", 1, (sizeof(MOSI_LOGIC_THRESH_AWG_Data)/sizeof(double))/2, 0.5 );   //search QMS results for rising edge trip point index
			groupgetresults( Logic_MOSI_hi[i], NUM_SITES ); 
			dspwhereat( "MOSI_Thresholds", (sizeof(MOSI_LOGIC_THRESH_AWG_Data)/sizeof(double)), (sizeof(MOSI_LOGIC_THRESH_AWG_Data)/sizeof(double))/2, 1.4 );   //search QMS results for falling edge trip point index
			groupgetresults( Logic_MOSI_lo[i], NUM_SITES );
		}

		apu12set(MOSI_OUTA_APU10_GP, APU12_FVAWG, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );

		// MOSI Cleanup
		apu12set(MOSI_OUTA_APU10_GP, APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
		mcuconnect( MCU_CHLOFF, "GROUP%d", MOSI_OUTA_APU10_GP);

		// Log MOSI Thresholds
		FOR_EACH_SITE( site )
		{
			for(int i=0; i<3; i++)
			{
				Schmidt_Trip_Hi[site][i] = MOSI_LOGIC_THRESH_AWG_Data[(int)Logic_MOSI_hi[i][site].value];
				Schmidt_Trip_Lo[site][i] = MOSI_LOGIC_THRESH_AWG_Data[(int)Logic_MOSI_lo[i][site].value];
				Logic_Hysteresis[site][i] = (Schmidt_Trip_Hi[site][i] - Schmidt_Trip_Lo[site][i])*1000;
			}
		}


		FOR_EACH_SITE( site )
		{
			msLogResult(site, DSIndex,		Schmidt_Trip_Hi[site][0]);
			msLogResult(site, DSIndex+1,	Schmidt_Trip_Hi[site][1]);
			msLogResult(site, DSIndex+2,	Schmidt_Trip_Hi[site][2]);
			msLogResult(site, DSIndex+3,	Schmidt_Trip_Lo[site][0]); 
			msLogResult(site, DSIndex+4,	Schmidt_Trip_Lo[site][1]); 
			msLogResult(site, DSIndex+5,	Schmidt_Trip_Lo[site][2]); 
			msLogResult(site, DSIndex+6,	Logic_Hysteresis[site][0]);
			msLogResult(site, DSIndex+7,	Logic_Hysteresis[site][1]);
			msLogResult(site, DSIndex+8,	Logic_Hysteresis[site][2]);
		}

		DSIndex += 9;
		SetSubTestNumber( SubTestNmbr[DSIndex] );

		//Now do CS

		//tmMap.dft_dmux.b.dmux0_toggle_sel = 0;	// Disable digital mux 0
		tmMap.dft_dmux.b.dmux0_sel = 82;			// Digital input: CS_in_ai
		serial.write(tmMap.dft_dmux);
		serial.run();
		lwait(1 MSEC);

		//Set up for running AWG on PWM pin and measuring via QMSB on CS
		qmsset( QMSB_GP, QMS_5V , QMS_10KHZ );
	 
		for(int i=0; i<3; i++)
		{
			sp100set(VBB1_SPU_GP, SP_FV, VBB_Voltage[i], SP_100V, SP_500MA ); //Set VBB to 5, 12, or 40V
			lwait(3 MSEC);

			apu12set(CS_APU9_GP, APU12_FVAWG, 1.2, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
			apu12awgselect( CS_APU9_GP, "CS_LOGIC_THRESH_AWG", 1, (sizeof(CS_LOGIC_THRESH_AWG_Data)/sizeof(double)), 0 );
			apu12adcmode( CS_APU9_GP, APU12_MV, 1 );
			lwait(2 MSEC);
			
			qmsadcmode( QMSB_GP, QMS_ADC12 );

			mcuconnect( MCU_CH0, "GROUP%d", CS_APU9_GP);
			mcuconnect( MCU_CH0, "GROUP%d", QMSB_GP);
			lwait(1 MSEC);

			mcurun( MOSI_LOGIC_THRESH_SEQ, MCU_NODIGITAL );	//run pattern
			lwait(1 MSEC); 

			namearray( "CS_Thresholds" , NAMEARRAY_QMS_DSP, QMSB_GP, 1 );   //initialize array for measuring Schmidt comp trip point using QMS on CS pin
			lwait(1 MSEC);
			dspwhereat( "CS_Thresholds", 1, (sizeof(CS_LOGIC_THRESH_AWG_Data)/sizeof(double))/2, 0.5 );   //search QMS results for rising edge trip point index
			groupgetresults( Logic_CS_hi[i], NUM_SITES ); 
			dspwhereat( "CS_Thresholds", (sizeof(CS_LOGIC_THRESH_AWG_Data)/sizeof(double)), (sizeof(CS_LOGIC_THRESH_AWG_Data)/sizeof(double))/2, 1.4 );   //search QMS results for falling edge trip point index
			groupgetresults( Logic_CS_lo[i], NUM_SITES );

		}

		apu12set(CS_APU9_GP, APU12_FVAWG, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );

		FOR_EACH_SITE( site )
		{
			for(int i=0; i<3; i++)
			{
				Schmidt_Trip_Hi[site][i] = CS_LOGIC_THRESH_AWG_Data[(int)Logic_CS_hi[i][site].value];
				Schmidt_Trip_Lo[site][i] = CS_LOGIC_THRESH_AWG_Data[(int)Logic_CS_lo[i][site].value];
				Logic_Hysteresis[site][i] = (Schmidt_Trip_Hi[site][i] - Schmidt_Trip_Lo[site][i])*1000;
			}
		}


		FOR_EACH_SITE( site )
		{
			msLogResult(site, DSIndex,		Schmidt_Trip_Hi[site][0]);
			msLogResult(site, DSIndex+1,	Schmidt_Trip_Hi[site][1]);
			msLogResult(site, DSIndex+2,	Schmidt_Trip_Hi[site][2]);
			msLogResult(site, DSIndex+3,	Schmidt_Trip_Lo[site][0]); 
			msLogResult(site, DSIndex+4,	Schmidt_Trip_Lo[site][1]); 
			msLogResult(site, DSIndex+5,	Schmidt_Trip_Lo[site][2]); 
			msLogResult(site, DSIndex+6,	Logic_Hysteresis[site][0]);
			msLogResult(site, DSIndex+7,	Logic_Hysteresis[site][1]);
			msLogResult(site, DSIndex+8,	Logic_Hysteresis[site][2]);
		}

		mcuconnect( MCU_CHLOFF, "GROUP%d", QMSB_GP);
		apu12adcmode( CS_APU9_GP, APU12_ADC_OFF, 1 );
		apu12set(CS_APU9_GP, APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
		lwait(1 MSEC);

		DSIndex += 9;
		SetSubTestNumber( SubTestNmbr[DSIndex] );

		cbitopen(	CBIT_20_Connect_QMS_to_NC0,								//apu to NC0
					CBIT_25_Connect_APU_to_CS_and_disconnect_DPIN,
					CBIT_26_Connect_APU_to_MOSI_and_disconnect_DPIN	);
	}
	else
	{

		DSIndex += 27;
		SetSubTestNumber( SubTestNmbr[DSIndex] );

		cbitopen(	CBIT_20_Connect_QMS_to_NC0,								//apu to NC0
					CBIT_25_Connect_APU_to_CS_and_disconnect_DPIN,
					CBIT_26_Connect_APU_to_MOSI_and_disconnect_DPIN	);
	}
	//Need to setup for FG, MOSI and CS once we have a way to mux these out


	return SUCCESS;
}
int Output_Vsat_Ilim_Leakage(int &DSIndex)
{
	RESULTS_STR		fg_leakage[NUM_SITES],
					nflt_leakage[NUM_SITES],
					logic_nFLT_I[3][NUM_SITES],
					logic_FG_I[3][NUM_SITES],
					Logic_OUT_VSAT_FG[NUM_SITES],
					Logic_OUT_VSAT_nFLT[NUM_SITES];

	int				site;

	if(1) //Only able to measure leakage tests currently
	{
		//DSIndex += 1;
		//SetSubTestNumber( SubTestNmbr[DSIndex] );	

		sp100set(VBB1_SPU_GP, SP_FV, 0, SP_30V, SP_100MA ); //Power part down
		lwait(3 MSEC);
		sp100set(VBB1_SPU_GP, SP_FV, 12, SP_100V, SP_100MA ); //Power up VBB to 40V to create a VBB_OV condition
		lwait(15 MSEC);

		dpinforce( "PWM", "0", DIG_HI_3, DIG_LO ); 
		dpinviset( "PWM", DPIN_LOAD, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on PWM (SCK) 
		dpinforce( "GPBUF", "0", DIG_HI_3, DIG_LO );
		dpinviset( "GPBUF", DPIN_LOAD, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on GPBUF (SDS)

		serial.write(0x84, 0xFEED);
		serial.write(0x84, 0xDACE); 
		serial.run();
		lwait(1 MSEC);

		serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
		serial.run();
		serial.dequeue(temp_read_result);

		tmMap.pin_ctrl.b.fg_pup_dis = 0;		// disable FG pullup
		tmMap.pin_ctrl.b.nflt_pup_dis = 0;		// disable nFLT pullup
		serial.write(tmMap.pin_ctrl);
		serial.run();
		lwait(3 MSEC);		

		cbitclose(	CBIT_15_Connect_APU_to_FG_and_disconnect_FGBUF,
					CBIT_16_Connect_APU_to_nFLT_and_disconnect_nFLTBUF );
		lwait(3 MSEC);
		apu12set( LOGIC_OUT_APU_GP, APU12_FV, 5.5, APU12_10V, APU12_10UA, APU12_PIN_TO_VI );  //set nFLT and FG to 5.5V
		lwait(1 MSEC);
		apu12mi(  FG_APU3_GP , APU12_MI_1X, 10, 13.0 );
		groupgetresults( fg_leakage, NUM_SITES );
		apu12mi(  nFLT_APU4_GP , APU12_MI_1X, 10, 13.0 );
		groupgetresults( nflt_leakage, NUM_SITES );

		msScaleDataAll(1000, fg_leakage, NUM_SITES);
		msScaleDataAll(1000, nflt_leakage, NUM_SITES);

		FOR_EACH_SITE( site )
		{
			msLogResult( site, DSIndex,		fg_leakage[site].value);		// fG leakage
			msLogResult( site, DSIndex+1,   nflt_leakage[site].value);		// nFLT leakage
		}
		
		DSIndex += 2;
		SetSubTestNumber( SubTestNmbr[DSIndex] );

	}
	if(1) //Test using SPI
	{
		apu12set( LOGIC_OUT_APU_GP, APU12_OFF, 0.0, APU12_10V, APU12_10UA, APU12_PIN_TO_VI );  //Turn off nFLT and FG
		lwait(1 MSEC);

		cbitopen(	CBIT_15_Connect_APU_to_FG_and_disconnect_FGBUF,
					CBIT_16_Connect_APU_to_nFLT_and_disconnect_nFLTBUF );
		lwait(3 MSEC);

		sp100set(VBB1_SPU_GP, SP_FV, 0, SP_30V, SP_100MA ); //Power part down
		lwait(5 MSEC);
		sp100set(VBB1_SPU_GP, SP_FVAWG, 12, SP_100V, SP_500MA ); //Power up VBB to 40V to create a VBB_OV condition
		lwait(20 MSEC);

		serial.write(0x84, 0xFEED);
		serial.write(0x84, 0xDACE); 
		serial.run();
		lwait(1 MSEC);

		serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
		serial.run();
		serial.dequeue(temp_read_result);

		tmMap.trim_cfg0.b.i2c_spi_sel = 1;
		serial.write(tmMap.trim_cfg0);
		serial.run();

		serial.read(tmMap.hw_password_status); //Should not read back correctly and we should not be in SPI mode anymore
		serial.run();
		serial.dequeue(temp_read_result);

		cbitclose(	CBIT_6_Connect_to_comparator_and_disconnect_DPIN_from_GPBUF,
					CBIT_60_Connect_APU_to_FG_and_or_nFLT);

		lwait(3 MSEC);

		dpinforce( "GPBUF", "-", DIG_HI_3, DIG_LO );
		dpinviset( "GPBUF", DPIN_OFF, DIG_HI_3, DPIN_8V, DPIN_8MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on GPBUF (MISO)

		apu12set( VBB2_NFLT_FG_APU23_GP, APU12_FV, 3.5, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );  //DPIN Pullup
		apu12set( LSCOMPIN_OUTB_APU11_GP, APU12_FV, 0.5, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );  //Comparator low input

		//dpintimeset( "CS",		NULL,	NULL,	DPIN_TS_NORMAL,	DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL ); // CS
		//dpintimeset( "PWM",		NULL,	NULL,	DPIN_TS_PCNT,	DPIN_RO, 15,					65,					DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL ); // SCK
		//dpintimeset( "MOSI",	NULL,	NULL,	DPIN_TS_NORMAL,	DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL ); // MOSI
		//dpintimeset( "GPBUF",	NULL,	NULL,	DPIN_TS_PCNT,	DPIN_NR, 100,					DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, MS_ALL ); // MISO

		//dpinlevel(   "CS",		NULL,	3, 0, 2.0, 1.0, MS_ALL );
		//dpinlevel(   "PWM",		NULL,	3, 0, 2.0, 1.0, MS_ALL  );
		//dpinlevel(   "GPBUF",	NULL,	3, 0, 2.5, 0.8, MS_ALL  );
		//dpinlevel(   "MOSI",	NULL,	3, 0, 2.0, 1.0, MS_ALL  );	

		dpinrcvset( "GPBUF",	DPIN_RCV_IO, 3.0, 0.8, MS_ALL );

		dpinforce( "CS", "0", DIG_HI_3, DIG_LO ); 
		dpinviset( "CS", DPIN_LOAD, DIG_HI_3, DPIN_8V, DPIN_8MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );		//Pullup on CS 
		dpinforce( "MOSI", "0", DIG_HI_3, DIG_LO );
		dpinviset( "MOSI", DPIN_LOAD, DIG_HI_3, DPIN_8V, DPIN_8MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on MOSI
		dpinforce( "PWM", "0", DIG_HI_3, DIG_LO ); 
		dpinviset( "PWM", DPIN_LOAD, DIG_HI_3, DPIN_8V, DPIN_8MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );		//Pullup on PWM (SCK)

		dpinperiod(50); //1 MHz
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//nFLT
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
		cbitclose(CBIT_16_Connect_APU_to_nFLT_and_disconnect_nFLTBUF); //Disconnect nFLT from FG
		lwait(3 MSEC);

		userspiMap.spi_password_ctrl.bcom.spi_ind_addr = 0xFEED;
		serial_spi.write(userspiMap.spi_password_ctrl);
		userspiMap.spi_password_ctrl.bcom.spi_ind_addr = 0xDACE;
		serial_spi.write(userspiMap.spi_password_ctrl);
		serial_spi.run();

		serial_spi.read(tmspiMap.spi_hw_password_status);
		serial_spi.run();
		serial_spi.dequeue(temp_read_result);

		tmspiMap.spi_dft_ctrl0.b.nflt_dft_en = 0;		//Make sure that nflt is connected to the digital test fast push-pull output driver
		serial_spi.write(tmspiMap.spi_dft_ctrl0);
		serial_spi.run();
		lwait(3 MSEC);

		serial_spi.read(tmspiMap.spi_dft_ctrl0);
		serial_spi.run();
		serial_spi.dequeue(temp_read_result);

		tmspiMap.spi_pin_ctrl.b.nflt_pup_dis = 1;		// disable nFLT pullup
		serial_spi.write(tmspiMap.spi_pin_ctrl);
		serial_spi.run();
		lwait(3 MSEC);

		serial_spi.read(tmspiMap.spi_pin_ctrl);
		serial_spi.run();
		serial_spi.dequeue(temp_read_result);

														// Don't know why all of these other writes are needed but the part will fall out of testmode without them 0x00001A90
		tmspiMap.spi_per_enable.b.nflt_out_en = 1;		// Enable nFLT output function
		tmspiMap.spi_per_enable.b.fg_out_en = 1;		// Enable FG/RD output function
		tmspiMap.spi_per_enable.b.watchdog_en = 1;		// Enable watchdog
		tmspiMap.spi_per_enable.b.sys_timer_en = 1;		// Enable system timer
		tmspiMap.spi_per_enable.b.serial_en = 1;		// Enable serial interface
		serial_spi.write(tmspiMap.spi_per_enable);
		serial_spi.run();

		serial_spi.read(tmspiMap.spi_per_enable);
		serial_spi.run();
		serial_spi.dequeue(temp_read_result);

														// Don't know why all of these other writes are needed but the part will fall out of testmode without them 0x00000017											
		tmspiMap.spi_fg_nflt_ctrl.b.nflt_set = 0;		// set nFLT output to 1
		tmspiMap.spi_fg_nflt_ctrl.b.nflt_clr = 1;		// disable nFLT pullup
		tmspiMap.spi_fg_nflt_ctrl.b.nflt_tgl = 0;		// toggle nFLT output
		tmspiMap.spi_fg_nflt_ctrl.b.fg_set = 1;			// set FG/RD output to 1
		tmspiMap.spi_fg_nflt_ctrl.b.fg_clr = 1;			// set FG/RD output to 0
		tmspiMap.spi_fg_nflt_ctrl.b.fg_tgl = 1;			// toggle FG/RD output
		serial_spi.write(tmspiMap.spi_fg_nflt_ctrl);
		serial_spi.run();

		serial_spi.read(tmspiMap.spi_fg_nflt_ctrl);
		serial_spi.run();
		serial_spi.dequeue(temp_read_result);

		apu12set( nFLT_APU4_GP, APU12_FI, 5.0, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );
		lwait(1 MSEC);

		apu12mv( nFLT_APU4_GP, 10, 13.0);
		groupgetresults( Logic_OUT_VSAT_nFLT, NUM_SITES );

		apu12set( nFLT_APU4_GP, APU12_FV, 6.0, APU12_10V, APU12_200MA, APU12_PIN_TO_VI );
		sp100set( VBB1_SPU_GP, SP_FVAWG, 5, SP_100V, SP_100MA );
		apu12adcmode( nFLT_APU4_GP, APU12_MI_1X, 1 );
		sp100awgselect( VBB1_SPU_GP, "nFLT_CURRENT_LIM_AWG", 1, 1, (sizeof(nFLT_CURRENT_LIM_AWG_Data)/sizeof(double)) , 0 );
		sp100adcmode( VBB1_SPU_GP, SP_MV_1X, SP_MI_1X, 1 );
		dspmode( VBB1_SPU_GP, DSP_SP100, SP100_VON );

		mcuconnect( MCU_CH0, "GROUP%d", VBB1_SPU_GP);
		mcuconnect( MCU_CH0, "GROUP%d", nFLT_APU4_GP);

		lwait(500);
		mcurun( nFLT_CURRENT_LIM_SEQ, MCU_NODIGITAL );	//run pattern - GOES TO 40V
		lwait(500); 
		namearray( "nFLT_I_LIM" , NAMEARRAY_APU12ADC, nFLT_APU4_GP, 1 );		//
		namearray( "VBB_Logic_V" , NAMEARRAY_SP100_VADC_DSP, VBB1_SPU_GP, 1 );   //initialize array for measuring current on nFLT pin

		serial_spi.read(tmspiMap.spi_hw_password_status);
		serial_spi.run();
		serial_spi.dequeue(temp_read_result);

		//Log I @ 5V
		average( "nFLT_I_LIM", 5, 10);  // find peak current in first half of pattern, DUT should hit limit by now
		groupgetresults( logic_nFLT_I[0], NUM_SITES ); 
		//Log I @ 12V
		average( "nFLT_I_LIM", 35, 40);  // find peak current in first half of pattern, DUT should hit limit by now
		groupgetresults( logic_nFLT_I[1], NUM_SITES ); 
		//Log I @ 40V
		average( "nFLT_I_LIM", 75, 80);  // find peak current in first half of pattern, DUT should hit limit by now
		groupgetresults( logic_nFLT_I[2], NUM_SITES ); 
		if fastBin()	return( msSiteStat( MS_ALL ) );

		lwait(500);
		apu12set( nFLT_APU4_GP, APU12_OFF, 0.0, APU12_10V, APU12_200MA, APU12_PIN_TO_VI );

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//FG
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

		tmspiMap.spi_dft_ctrl0.b.fg_dft_en = 0;
		serial_spi.write(tmspiMap.spi_dft_ctrl0);
		serial_spi.run();
		lwait(3 MSEC);

		serial_spi.read(tmspiMap.spi_dft_ctrl0);
		serial_spi.run();
		serial_spi.dequeue(temp_read_result);

		tmspiMap.spi_pin_ctrl.b.fg_pup_dis = 1;			// disable FG pullup
		tmspiMap.spi_pin_ctrl.b.nflt_pup_dis = 0;		// disable nFLT pullup
		serial_spi.write(tmspiMap.spi_pin_ctrl);
		serial_spi.run();
		lwait(3 MSEC);

		serial_spi.read(tmspiMap.spi_pin_ctrl);
		serial_spi.run();
		serial_spi.dequeue(temp_read_result);

															// Don't know why all of these other writes are needed but the part will fall out of testmode without them 0x00000017											
		tmspiMap.spi_fg_nflt_ctrl.b.fg_set = 0;				// set FG/RD output to 1
		tmspiMap.spi_fg_nflt_ctrl.b.fg_clr = 1;				// set FG/RD output to 0
		tmspiMap.spi_fg_nflt_ctrl.b.fg_tgl = 0;				// toggle FG/RD output
		tmspiMap.spi_fg_nflt_ctrl.b.nflt_set = 1;			// set FG/RD output to 1
		tmspiMap.spi_fg_nflt_ctrl.b.nflt_clr = 1;			// set FG/RD output to 0
		tmspiMap.spi_fg_nflt_ctrl.b.nflt_tgl = 1;			// toggle FG/RD output
		serial_spi.write(tmspiMap.spi_fg_nflt_ctrl);
		serial_spi.run();

		serial_spi.read(tmspiMap.spi_fg_nflt_ctrl);
		serial_spi.run();
		serial_spi.dequeue(temp_read_result);

		serial_spi.read(tmspiMap.spi_hw_password_status);
		serial_spi.run();
		serial_spi.dequeue(temp_read_result);

		cbitclose( CBIT_15_Connect_APU_to_FG_and_disconnect_FGBUF);	//Disconnect DPIN from FG and connect it to an APU

		apu12set( FG_APU3_GP, APU12_FI, 5.0, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );
		lwait(1 MSEC);

		apu12mv( FG_APU3_GP, 10, 13.0);
		groupgetresults( Logic_OUT_VSAT_FG, NUM_SITES );

		apu12set( FG_APU3_GP, APU12_FV, 6.0, APU12_10V, APU12_200MA, APU12_PIN_TO_VI );
		sp100set( VBB1_SPU_GP, SP_FVAWG, 5.0, SP_100V, SP_100MA );
		apu12adcmode( FG_APU3_GP, APU12_MI_1X, 1 );
		sp100awgselect( VBB1_SPU_GP, "nFLT_CURRENT_LIM_AWG", 1, 1, (sizeof(nFLT_CURRENT_LIM_AWG_Data)/sizeof(double)) , 0 );
		sp100adcmode( VBB1_SPU_GP, SP_MV_1X, SP_MI_1X, 1 );
		dspmode( VBB1_SPU_GP, DSP_SP100, SP100_VON );

		mcuconnect( MCU_CH0, "GROUP%d", VBB1_SPU_GP);
		mcuconnect( MCU_CH0, "GROUP%d", FG_APU3_GP);

		lwait(500);
		mcurun( nFLT_CURRENT_LIM_SEQ, MCU_NODIGITAL );	//run pattern - GOES TO 40V
		lwait(500); 
		namearray( "FG_I_LIM" , NAMEARRAY_APU12ADC, FG_APU3_GP, 1 );		//
		namearray( "VBB_Logic_V" , NAMEARRAY_SP100_VADC_DSP, VBB1_SPU_GP, 1 );   //initialize array for measuring current on nFLT pin

		//Log I @ 5V
		average( "FG_I_LIM", 5, 10);  // find peak current in first half of pattern, DUT should hit limit by now
		groupgetresults( logic_FG_I[0], NUM_SITES ); 
		//Log I @ 12V
		average( "FG_I_LIM", 35, 40);  // find peak current in first half of pattern, DUT should hit limit by now
		groupgetresults( logic_FG_I[1], NUM_SITES ); 
		//Log I @ 40V
		average( "FG_I_LIM", 75, 80);  // find peak current in first half of pattern, DUT should hit limit by now
		groupgetresults( logic_FG_I[2], NUM_SITES ); 
		if fastBin()	return( msSiteStat( MS_ALL ) );

		lwait(500);
		apu12set( FG_APU3_GP, APU12_OFF, 0.0, APU12_10V, APU12_200MA, APU12_PIN_TO_VI );

		FOR_EACH_SITE( site )
		{
			msLogResult(site, DSIndex,		Logic_OUT_VSAT_FG[site].value);
			msLogResult(site, DSIndex+1,	Logic_OUT_VSAT_nFLT[site].value);
			msLogResult(site, DSIndex+2,	logic_FG_I[0][site].value);
			msLogResult(site, DSIndex+3,	logic_FG_I[1][site].value); 
			msLogResult(site, DSIndex+4,	logic_FG_I[2][site].value); 
			msLogResult(site, DSIndex+5,	logic_nFLT_I[0][site].value); 
			msLogResult(site, DSIndex+6,	logic_nFLT_I[1][site].value);
			msLogResult(site, DSIndex+7,	logic_nFLT_I[2][site].value);
		}

		cbitopen( CBIT_15_Connect_APU_to_FG_and_disconnect_FGBUF);	//Disconnect DPIN from FG and connect it to an APU
		lwait(3 MSEC);

		serial_spi.read(tmspiMap.spi_fg_nflt_ctrl);
		serial_spi.run();
		serial_spi.dequeue(temp_read_result);

		serial_spi.read(tmspiMap.spi_hw_password_status);
		serial_spi.run();
		serial_spi.dequeue(temp_read_result);

		tmspiMap.spi_trim_cfg0.b.i2c_spi_sel = 0;
		serial_spi.write(tmspiMap.spi_trim_cfg0);
		serial_spi.run();

		//Getting it back to the required I2C settings
		dpinperiod(1000); //50 KHz

		apu12set( VBB2_NFLT_FG_APU23_GP, APU12_FV, 0, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );  //DPIN Pullup
		apu12set( LSCOMPIN_OUTB_APU11_GP, APU12_FV, 0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );  //Comparator low input

		lwait(3 MSEC);

		apu12set( VBB2_NFLT_FG_APU23_GP, APU12_OFF, 0, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );  //DPIN Pullup
		apu12set( LSCOMPIN_OUTB_APU11_GP, APU12_OFF, 0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );  //Comparator low input

		cbitopen(	CBIT_6_Connect_to_comparator_and_disconnect_DPIN_from_GPBUF,
					CBIT_60_Connect_APU_to_FG_and_or_nFLT);

		dpinforce( "CS", "-", DIG_HI_3, DIG_LO );
		dpinviset( "CS", DPIN_OFF, DIG_HI_3, DPIN_8V, DPIN_8MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on GPBUF (MISO)
		dpinforce( "MOSI", "-", DIG_HI_3, DIG_LO );
		dpinviset( "MOSI", DPIN_OFF, DIG_HI_3, DPIN_8V, DPIN_8MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on GPBUF (MISO)
		dpinforce( "GPBUF", "1", DIG_HI_3, DIG_LO );
		dpinviset( "GPBUF", DPIN_LOAD, 3.0, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on GPBUF (MISO)

		//dpinlevel(   "PWM",		NULL,	3, 0, 1.0, -1.0, MS_ALL  );
		//dpinlevel(   "GPBUF",	NULL,	3, 0, 1.6, 0.5, MS_ALL  );

		//dpintimeset( "CS",		NULL,	NULL,	DPIN_TS_NORMAL,	DPIN_NR, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL ); // CS
		//dpintimeset( "MOSI",	NULL,	NULL,	DPIN_TS_NORMAL,	DPIN_RZ, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL ); // MOSI
		//dpintimeset( "GPBUF",	NULL,	NULL,	DPIN_TS_PCNT,	DPIN_NR, 15,					DPIN_IGNORE_TIMING, 50,					DPIN_IGNORE_TIMING, MS_ALL );
		//dpintimeset( "PWM",		NULL,	NULL,	DPIN_TS_PCNT,	DPIN_RZ, 35,					65,					DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );

		lwait(1);
	}

	//dpinperiod(50); //1 MHz

	DSIndex = DSIndex + 8;
	SetSubTestNumber( SubTestNmbr[DSIndex] );

	cbitopen(	CBIT_15_Connect_APU_to_FG_and_disconnect_FGBUF,
				CBIT_16_Connect_APU_to_nFLT_and_disconnect_nFLTBUF );


	apu12set( LOGIC_OUT_APU_GP, APU12_OFF, 0.0, APU12_10V, APU12_10UA, APU12_PIN_TO_VI );  //set nFLT and FG to 5.5V
	lwait(1 MSEC);

	return SUCCESS;
}


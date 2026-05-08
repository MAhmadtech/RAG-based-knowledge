#include	"includes.h"

int I_VBB_OUTX_OFF_Tests(	int &DSIndex, double VBB_Voltage[3]);
int I_VBB_OUTX_ON_Tests(	int &DSIndex, double VBB_Voltage[3]);
int SLEEP_TESTS(			int &DSIndex, double VBB_Sleep[2]);
int VREF_Supply(			int &DSIndex, double VREF_Voltage[2], double VREF_Load[3]);
int VREG_Supply(			int &DSIndex, double VREG_Voltage[4], double VREG_Load[4], double VBB_VREG_Voltage[3]);
int Boot_Current(			int &DSIndex);
int VPOSA_Voltage(			int &DSIndex, double VPOS_V[2]);
int IREF_CURRENT(			int &DSIndex, double IREF_VBB_VOLTAGE[2]);
int Bandgap_Voltage(		int &DSIndex, double V_VBG);
int Wakeup_Time(			int &DSIndex);
int VBB_Overvoltage(		int &DSIndex);
int VBB_Undervoltage(		int &DSIndex);
int VREG_Undervoltage(		int &DSIndex);
int VREF_Undervoltage(		int &DSIndex);
int Bootstrap_Undervoltage( int &DSIndex);
int PLL_3p3V(				int &DSIndex);
int Enter_Testmode();

// Test Function: PreCheck
ETS_PRGFLOW_FUNC Supply_Currents( int DSIndex, LPCTSTR TestLabel )
{
	CPP_TT_LOGGING(1, 1, DSIndex); // CPP_TT_LOGGING(subtest_code, overall_code, ds_index) See funtion for notes on operation. 

    //////////////////////////////////////
    // Update test numbering information
    SetTestNumber( TestNmbr[DSIndex] );
    SetSubTestNumber( SubTestNmbr[DSIndex] );
	
	int		site=0;
	double	VBB_Voltage[3]			=	{5.0,	12.0,	38.0},			//VBB voltages for each of the VREF tests
			VBB_VREG_Voltage[3]		=	{6.0,	12.0,	38.0},
			VBB_Sleep[2]			=	{5.0,	38.0},
			VREF_Voltage[2]			=	{5.0,	38.0},
			VREF_Load[3]			=	{0.0,	-0.1,	-5.0},			//No load, 100uA, 5mA
			VREG_Voltage[4]			=	{5.0,	6.0,	12.0,	38.0},
			VREG_Load[4]			=	{0.0,	-5.0,	-20.0 },		//No load, 5mA, 20mA
			VPOS_V[2]				=	{5.0,	38.0},					//5V, 38V
			IREF_VBB_VOLTAGE[2]		=	{5.0,	38.0},					//5V, 38V
			V_VBG					=	{25.0};							//25V


	test_block=SUPPLY_CURRENT;

	int	dss_divider = (int)(MASTER_CLOCK_FREQ_50MHZ/(FREQ_50KHZ));

	dpinperiod( dss_divider );

// Standard setup
	cbitclose(	CBIT_7_GND_to_SENN_Need_to_close_CBIT_12_as_Well,
				CBIT_8_Disconnect_OUTX_from_buffers_to_use_other_resources,
				CBIT_12_Disconnect_SENP_and_SENN_from_DPINs_and_connect_to_other_resources,
				CBIT_17_Connect_25K_Resistor_to_1ROSC,
				CBIT_33_Connect_a_100Ohm_resistor_between_SENP_and_SENN,
				//CBIT_36_Connect_VBB1_to_22uF_Cap_Disconnect_VBB1_From_VBB2,	//Connect 22uF cap to VBB
				CBIT_49_Connect_VREF_and_VREG_to_GND);
				//CBIT_41_Connect_APU_to_PWM ); Can't do this until we're in test mode
	gprclosek(	GPK7_Connect_SPU_to_VBB1 );  

	lwait(2 MSEC);

	dpinforce( "PWM", "0", DIG_HI_3, DIG_LO ); 
	dpinviset( "PWM", DPIN_LOAD, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on PWM (SCK) 
	dpinforce( "GPBUF", "0", DIG_HI_3, DIG_LO );
	dpinviset( "GPBUF", DPIN_LOAD, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on GPBUF (SDS)

	I_VBB_OUTX_OFF_Tests(	DSIndex, VBB_Voltage);
	Enter_Testmode();
	I_VBB_OUTX_ON_Tests(	DSIndex, VBB_Voltage);
	SLEEP_TESTS(			DSIndex, VBB_Sleep);
	VREF_Supply(			DSIndex, VREF_Voltage, VREF_Load);
	VREG_Supply(			DSIndex, VREG_Voltage, VREG_Load, VBB_VREG_Voltage);
	Boot_Current(			DSIndex);
	VPOSA_Voltage(			DSIndex, VPOS_V);
	IREF_CURRENT(			DSIndex, IREF_VBB_VOLTAGE);
	Bandgap_Voltage(		DSIndex, V_VBG);
	Wakeup_Time(			DSIndex);
	VBB_Overvoltage(		DSIndex);
	VBB_Undervoltage(		DSIndex);
	VREG_Undervoltage(		DSIndex);
	VREF_Undervoltage(		DSIndex);
	Bootstrap_Undervoltage( DSIndex);
	PLL_3p3V(				DSIndex);

	if(0)
	{
		serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
		serial.run();
		serial.dequeue(temp_read_result);
	}

	sp100set(VBB1_SPU_GP, SP_OFF, 0.0, SP_30V, SP_100MA ); //Set VBB to be 5V, 12V

	cbitopen(	CBIT_7_GND_to_SENN_Need_to_close_CBIT_12_as_Well,
				CBIT_8_Disconnect_OUTX_from_buffers_to_use_other_resources,
				CBIT_12_Disconnect_SENP_and_SENN_from_DPINs_and_connect_to_other_resources,
				CBIT_17_Connect_25K_Resistor_to_1ROSC,
				CBIT_33_Connect_a_100Ohm_resistor_between_SENP_and_SENN,
				//CBIT_36_Connect_VBB1_to_22uF_Cap_Disconnect_VBB1_From_VBB2,	//Connect 22uF cap to VBB
				CBIT_49_Connect_VREF_and_VREG_to_GND);
				//CBIT_41_Connect_APU_to_PWM ); Can't do this until we're in test mode
	gpropenk(	GPK7_Connect_SPU_to_VBB1 );  


	CPP_TT_LOGGING(1, 0, DSIndex); // CPP_TT_LOGGING(subtest_code, overall_code, ds_index) See funtion for notes on operation. 

    return( msSiteStat( MS_ALL ) ); // Return w/status
} // END_ETS_PRGFLOW_FUNC

int I_VBB_OUTX_OFF_Tests( int &DSIndex, double VBB_Voltage[3])
{
	RESULTS_STR I_VBB_OUTX_OFF[3][NUM_SITES];
	for(int i=0; i<3; i++)
	{
		if(i<2)
		{
			sp100set(VBB1_SPU_GP, SP_FV, VBB_Voltage[i], SP_30V, SP_100MA ); //Set VBB to be 5V, 12V
			lwait(15 MSEC);
		}
		else
		{
			Ramp_Powerdown_30V();
			sp100set(VBB1_SPU_GP, SP_FV, VBB_Voltage[i], SP_100V, SP_100MA ); //Set VBB to be 40V
			lwait(20 MSEC);
		}

		sp100mi( VBB1_SPU_GP, SP_MV_1X, SP_MI_1X, 40, 13.0 ); //Measure current going into VBB at 12V when none of the OUTX are turned on
		groupgetresults(I_VBB_OUTX_OFF[i], NUM_SITES);
		msLogResultAll( DSIndex++, I_VBB_OUTX_OFF[i], NUM_SITES);
	}

	if fastBin()	return( msSiteStat( MS_ALL ) );

	return SUCCESS;
}
int I_VBB_OUTX_ON_Tests( int &DSIndex, double VBB_Voltage[3])
{
	RESULTS_STR I_VBB_OUTX_ON[9][NUM_SITES];

	for(int i=0; i<3; i++)
	{
		if(i<2)
			sp100set(VBB1_SPU_GP, SP_FV, VBB_Voltage[i], SP_30V, SP_100MA ); //Set VBB to be 5V, 12V
		else
		{
			Ramp_Powerdown_30V();
			sp100set(VBB1_SPU_GP, SP_FV, VBB_Voltage[i], SP_100V, SP_100MA ); //Set VBB to be 40V
			lwait(20 MSEC);
		}
		//OUTA
		serial.write(0x84, 0xFEED);
		serial.write(0x84, 0xDACE); 
		serial.run();

		tmMap.system_ctrl.b.cpu_en = 1;					//Enable CPU

		tmMap.ana_test3.b.pwm_tm_en = 1;				//Enter PWM Testmode by setting pwm_tm_en to 1
		
		tmMap.ana_test3.b.pwm_hs_0 = 0;					//When you close the high side, you should see the OUTX go to VBB
		tmMap.ana_test3.b.pwm_hs_1 = 0;					//When you close the low side, you should see the OUTX go to 0V
		tmMap.ana_test3.b.pwm_hs_2 = 0;

		tmMap.ana_test3.b.pwm_ls_0 = 1;					//OutA
		tmMap.ana_test3.b.pwm_ls_1 = 1;					//OutB
		tmMap.ana_test3.b.pwm_ls_2 = 1;					//OutC

		serial.write(tmMap.ana_test3);
		serial.write(tmMap.system_ctrl);
		serial.run();
		lwait(1 MSEC);

		tmMap.ana_test3.b.pwm_ls_0 = 0;
		tmMap.ana_test3.b.pwm_hs_0 = 1;
		serial.write(tmMap.ana_test3);
		serial.run();
		lwait(5 MSEC);

		sp100mi( VBB1_SPU_GP, SP_MV_1X, SP_MI_1X, 40, 13.0 ); //Measure current going into VBB at 5V with OUTA high
		groupgetresults(I_VBB_OUTX_ON[i*3], NUM_SITES);

		//OUTB
		serial.write(0x84, 0xFEED);
		serial.write(0x84, 0xDACE); 
		serial.run();

		tmMap.system_ctrl.b.cpu_en = 1;					//Enable CPU

		tmMap.ana_test3.b.pwm_tm_en = 1;				//Enter PWM Testmode by setting pwm_tm_en to 1
		
		tmMap.ana_test3.b.pwm_hs_0 = 0;					//When you close the high side, you should see the OUTX go to VBB
		tmMap.ana_test3.b.pwm_hs_1 = 0;					//When you close the low side, you should see the OUTX go to 0V
		tmMap.ana_test3.b.pwm_hs_2 = 0;

		tmMap.ana_test3.b.pwm_ls_0 = 1;					//OutA
		tmMap.ana_test3.b.pwm_ls_1 = 1;					//OutB
		tmMap.ana_test3.b.pwm_ls_2 = 1;					//OutC

		serial.write(tmMap.ana_test3);
		serial.write(tmMap.system_ctrl);
		serial.run();
		lwait(1 MSEC);

		tmMap.ana_test3.b.pwm_ls_1 = 0;
		tmMap.ana_test3.b.pwm_hs_1 = 1;
		serial.write(tmMap.ana_test3);
		serial.run();
		lwait(5 MSEC);

		sp100mi( VBB1_SPU_GP, SP_MV_1X, SP_MI_1X, 40, 13.0 ); //Measure current going into VBB at 5V with OUTA high
		groupgetresults(I_VBB_OUTX_ON[(i*3)+1], NUM_SITES);

		//OUTC
		serial.write(0x84, 0xFEED);
		serial.write(0x84, 0xDACE); 
		serial.run();

		tmMap.system_ctrl.b.cpu_en = 1;					//Enable CPU

		tmMap.ana_test3.b.pwm_tm_en = 1;				//Enter PWM Testmode by setting pwm_tm_en to 1
		
		tmMap.ana_test3.b.pwm_hs_0 = 0;					//When you close the high side, you should see the OUTX go to VBB
		tmMap.ana_test3.b.pwm_hs_1 = 0;					//When you close the low side, you should see the OUTX go to 0V
		tmMap.ana_test3.b.pwm_hs_2 = 0;

		tmMap.ana_test3.b.pwm_ls_0 = 1;					//OutA
		tmMap.ana_test3.b.pwm_ls_1 = 1;					//OutB
		tmMap.ana_test3.b.pwm_ls_2 = 1;					//OutC

		serial.write(tmMap.ana_test3);
		serial.write(tmMap.system_ctrl);
		serial.run();
		lwait(1 MSEC);

		tmMap.ana_test3.b.pwm_ls_2 = 0;
		tmMap.ana_test3.b.pwm_hs_2 = 1;
		serial.write(tmMap.ana_test3);
		serial.run();
		lwait(5 MSEC);

		sp100mi( VBB1_SPU_GP, SP_MV_1X, SP_MI_1X, 40, 13.0 ); //Measure current going into VBB at 5V with OUTA high
		groupgetresults(I_VBB_OUTX_ON[(i*3)+2], NUM_SITES);

		msLogResultAll( DSIndex++, I_VBB_OUTX_ON[(i*3)], NUM_SITES);
		msLogResultAll( DSIndex++, I_VBB_OUTX_ON[(i*3)+1], NUM_SITES);
		msLogResultAll( DSIndex++, I_VBB_OUTX_ON[(i*3)+2], NUM_SITES);
	}

	if fastBin()	return( msSiteStat( MS_ALL ) );

	tmMap.system_ctrl.b.cpu_en = 0;					//Disable CPU

	tmMap.ana_test3.b.pwm_tm_en = 0;				//Exit PWM Testmode by setting pwm_tm_en to 1
	
	tmMap.ana_test3.b.pwm_hs_0 = 0;					//Turn everything off
	tmMap.ana_test3.b.pwm_hs_1 = 0;					
	tmMap.ana_test3.b.pwm_hs_2 = 0;

	tmMap.ana_test3.b.pwm_ls_0 = 0;					
	tmMap.ana_test3.b.pwm_ls_1 = 0;
	tmMap.ana_test3.b.pwm_ls_2 = 0;

	serial.write(tmMap.ana_test3);
	serial.write(tmMap.system_ctrl);
	serial.run();

	return SUCCESS;
}
int SLEEP_TESTS( int &DSIndex, double VBB_Sleep[2])
{
	//unsigned long						NVM_REG_Original_Data[NUM_SITES][40],
	//									NVM_REG_Original_ECC[NUM_SITES][40],
	//									NVM_REG_Readback[NUM_SITES][32],
	//									NVM_REG_Readback_ECC[NUM_SITES][32];

	ACCUMULATOR_STR						accum[NUM_SITES];

	RESULTS_STR							I_VBB_SLEEP[3][NUM_SITES],
										result[NUM_SITES],
										VREF_SHOVE[3][NUM_SITES], //1.9, 2.4, 1.9
										VREG_SHOVE[3][NUM_SITES]; //5.5, 8.0, 5.5;

	int									bad_read_count = 0,
										ee_burn_wait = 10000,
										site;

							 		  //0,8,16,24	1,9,17,25	2,10,18,26	3,11,19,27	4,12,20,28	5,13,21,29	6,14,22,30	7,15,23,31
	unsigned long NVM_REG_Writes[32] = {0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
										0x00000000, 0x00000000, 0x00000000, 0x06000032, 0x00000000, 0x00000000, 0x00000000, 0x00000000, //Set System  Timer Update rate to 1.16 mS, Set Sleep Time Threshold to 30mA, Set Command Source to I2C command
										0x00000000, 0x00000000, 0x70000000, 0x04000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, //Set Standby Sleep Mode to Enable
										0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000};

	double								Sleep_Exit_Thresh = 1.00,	//1 MA
										VREF_SHOVE_DIF[NUM_SITES],
										VREG_SHOVE_DIF[NUM_SITES];							
	
	if(0) //Can only be done on devices with SFSM_Skip = 1s
	{
		sp100set(VBB1_SPU_GP, SP_FV, 12.0, SP_30V, SP_100MA ); //Set VBB to be 5V
		lwait(1 MSEC);

		//Step 3 Go into test mode and verify test mode
		serial.write(0x84, 0xFEED);
		serial.write(0x84, 0xDACE); 
		serial.run();
		lwait(1 MSEC);

		//Step 4 and 5: Enable EE1 and Set EE Timing

		Write_NVM_Registers(NVM_REG_Writes);

		//If everything above passed, power down
		sp100set(VBB1_SPU_GP, SP_FV, 0, SP_30V, SP_100MA ); //Power Down
		lwait(10 MSEC);

		cbitclose( CBIT_41_Connect_APU_to_PWM ); //connect an APU to PWM
		lwait(1 MSEC);
		apu12set( PWM_APU2_GP,	APU12_FV, 0.0, APU12_3p6V, APU12_200MA, APU12_PIN_TO_VI ); //Force 0V on PWM, VREF and VREG should also be 0V
		lwait(1 MSEC);

		sp100set(VBB1_SPU_GP, SP_FV, 5, SP_100V, SP_100MA ); //Power up to 5V
		lwait(54 MSEC);
		sp100mi( VBB1_SPU_GP, SP_MV_1X, SP_MI_1X, 40, 13.0 ); //Measure current going into VBB in sleep mode
		groupgetresults(I_VBB_SLEEP[0], NUM_SITES); //measure VBB current at 5

		sp100set(VBB1_SPU_GP, SP_FV, 12, SP_100V, SP_100MA ); //Power up to 12V
		lwait(1 MSEC);
		sp100mi( VBB1_SPU_GP, SP_MV_1X, SP_MI_1X, 4000, 13.0 ); //Measure current going into VBB in sleep mode
		groupgetresults(I_VBB_SLEEP[1], NUM_SITES); //measure VBB current at 12V

		sp100set(VBB1_SPU_GP, SP_FV, 40, SP_100V, SP_100MA ); //Set VBB to be 40V
		lwait(4 MSEC);
		sp100mi( VBB1_SPU_GP, SP_MV_1X, SP_MI_1X, 4000, 13.0 ); //Measure current going into VBB in sleep mode
		groupgetresults(I_VBB_SLEEP[2], NUM_SITES); //measure VBB current at 12V

		for(int i=0; i<3; i++)
		{
			msScaleDataAll( 1000, I_VBB_SLEEP[i], NUM_SITES);	
			msLogResultAll( DSIndex++, I_VBB_SLEEP[i], NUM_SITES);
		}

		if(1) //VREF and VREG Shove
		{
			sp100set(VBB1_SPU_GP, SP_FV, 12, SP_100V, SP_100MA ); //Set VBB to be 12V

			apu12set(VREF_APU0_GP, APU12_FV, 1.9, APU12_3p6V, APU12_200MA, APU12_PIN_TO_VI );		//Force VREF to 1.9V
			apu12set(VREG_APU1_GP, APU12_FV, 5.5, APU12_10V, APU12_200MA, APU12_PIN_TO_VI );		//Force VREG to 5.5V
			lwait(3 MSEC);

			apu12mi( VREF_APU0_GP, APU12_MI_1X, 40, 13.0 );
			groupgetresults(VREF_SHOVE[0], NUM_SITES);			//Current through VREF PRE_SHOVE
			apu12mi( VREG_APU1_GP, APU12_MI_1X, 40, 13.0 );		//
			groupgetresults(VREG_SHOVE[0], NUM_SITES);			//Current through VREG PRE_SHOVE
			
			apu12set(VREF_APU0_GP, APU12_FV, 2.4, APU12_3p6V, APU12_200MA, APU12_PIN_TO_VI );	//Force VREF to 2.4V
			apu12set(VREG_APU1_GP, APU12_FV, 8.0, APU12_10V, APU12_200MA, APU12_PIN_TO_VI );		//Force VREG to 8.0V
			lwait(10 MSEC);

			apu12mi( VREF_APU0_GP, APU12_MI_1X, 40, 13.0 );
			groupgetresults(VREF_SHOVE[1], NUM_SITES);			//Current through VREF during shove
			apu12mi( VREG_APU1_GP, APU12_MI_1X, 40, 13.0 );		//
			groupgetresults(VREG_SHOVE[1], NUM_SITES);			//Current through VREG during shove

			apu12set(VREF_APU0_GP, APU12_FV, 1.9, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );	//Force VREF to 1.9V
			apu12set(VREG_APU1_GP, APU12_FV, 5.5, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );		//Force VREG to 5.5V
			lwait(5 MSEC);

			apu12mi( VREF_APU0_GP, APU12_MI_1X, 40, 13.0 );
			groupgetresults(VREF_SHOVE[2], NUM_SITES);			//Current through VREF POST_SHOVE
			apu12mi( VREG_APU1_GP, APU12_MI_1X, 40, 13.0 );		//
			groupgetresults(VREG_SHOVE[2], NUM_SITES);			//Current through VREG POST_SHOVE	

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
			// Cleanup

			apu12set(VREF_APU0_GP, APU12_OFF, 0.0, APU12_3p6V, APU12_200MA, APU12_PIN_TO_VI );	// Turn off VREF
			apu12set(VREG_APU1_GP, APU12_OFF, 0.0, APU12_10V, APU12_200MA, APU12_PIN_TO_VI );	// Turn off VREG

			FOR_EACH_SITE(site) //Calculate the delta between Pre and Post shove
			{
				VREF_SHOVE_DIF[site] = abs(VREF_SHOVE[0][site].value - VREF_SHOVE[2][site].value);
				VREG_SHOVE_DIF[site] = abs(VREG_SHOVE[0][site].value - VREG_SHOVE[2][site].value);
			}

			for(int i=0; i<3; i++)
				msLogResultAll(DSIndex++, VREF_SHOVE[i] );

			FOR_EACH_SITE(site)
			{
				msLogResult(site, DSIndex++, VREF_SHOVE_DIF[site]);
			}

			for(int i=0; i<3; i++)
				msLogResultAll(DSIndex++, VREG_SHOVE[i] );

			FOR_EACH_SITE(site)
			{
				msLogResult(site, DSIndex++, VREG_SHOVE_DIF[site]);
			}
		}


/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Sleep Exit

		mcuconnect( MCU_CH0, "GROUP%d, GROUP%d", VBB1_SPU_GP, PWM_APU2_GP);

		apu12set(PWM_APU2_GP, APU12_FV, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI ); //Force current on NC0 to 0 to measure the voltage
		lwait(50 MSEC);
		sp100set(VBB1_SPU_GP, SP_FV, 12, SP_30V, SP_100MA ); //Set VBB to 12V
		lwait(2 MSEC);

		apu12adcmode( PWM_APU2_GP, APU12_MV, 1 );					//PWM
		sp100adcmode( VBB1_SPU_GP, SP_MV_OFF, SP_MI_1X, 1 );		//VBB

		apu12set(PWM_APU2_GP, APU12_FVAWG, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
		apu12awgselect( PWM_APU2_GP, "Sleep_Exit_AWG", 1, (sizeof(Sleep_Exit_AWG_Data)/sizeof(double)), 0 );
		apu12adcmode( PWM_APU2_GP, APU12_MV, 1 );
		lwait(2 MSEC);

		mcurun( Sleep_Exit_SEQ, MCU_NODIGITAL );	//run pattern		

		namearray( "PWM_Exit_RAMP_AWG" , NAMEARRAY_APU12ADC,		PWM_APU2_GP , 1 );						//initialize array for measuring Voltage on NC0

		blockread(VBB1_SPU_GP,sizeof(Sleep_Exit_AWG_Data)/sizeof(double));
		namearray( "VBB_Exit_Thresh" , NAMEARRAY_SP100_IADC,	VBB1_SPU_GP , 1 );							//initialize array for measuring Voltage on VBB

		whereat( "VBB_Exit_Thresh", 1, sizeof(Sleep_Exit_AWG_Data)/sizeof(double), Sleep_Exit_Thresh );		//search apu for when the Voltage starts
		groupgetresults( result, NUM_SITES );													

		FOR_EACH_SITE( site )
		{
			accum[site].start = (int)result[site].value;
			accum[site].stop = (int)result[site].value;
		}
		groupsetaccumulator( accum, NUM_SITES );

		average( "PWM_Exit_RAMP_AWG", USE_ACCUM, USE_ACCUM );
		groupgetresults( result, NUM_SITES );
		lwait(1 MSEC);

		msScaleDataAll( 1000, result, NUM_SITES);	
		msLogResultAll( DSIndex++, result, NUM_SITES);

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Sleep Enter
		if(0) //Need to wait until we can get the VCOM working for this
		{
			//mcuconnect( MCU_CH0, "GROUP%d, GROUP%d", VBB1_SPU_GP, PWM_APU2_GP);

			//apu12set(PWM_APU2_GP, APU12_FV, 1.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI ); //Force current on NC0 to 0 to measure the voltage

			//apu12adcmode( PWM_APU2_GP, APU12_MV, 1 );					//PWM
			//sp100adcmode( VBB1_SPU_GP, SP_MV_OFF, SP_MI_1X, 1 );		//VBB

			//apu12set(PWM_APU2_GP, APU12_FVAWG, 1.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
			//apu12awgselect( PWM_APU2_GP, "Sleep_Exit_AWG", 1, (sizeof(Sleep_Exit_AWG_Data)/sizeof(double)), 0 );
			//apu12adcmode( PWM_APU2_GP, APU12_MV, 1 );
			//lwait(2 MSEC);

			//mcurun( Sleep_Exit_SEQ, MCU_NODIGITAL );	//run pattern		

			//namearray( "PWM_EXIT_RAMP_AWG" , NAMEARRAY_APU12ADC,		PWM_APU2_GP , 1 );							//initialize array for measuring Voltage on NC0

			//blockread(VBB1_SPU_GP,sizeof(Sleep_Exit_AWG_Data)/sizeof(double));
			//namearray( "VBB_Exit_Thresh" , NAMEARRAY_SP100_IADC,	VBB1_SPU_GP , 1 );						//initialize array for measuring Voltage on VBB
		}
		else
		{
			DSIndex = DSIndex + 1; //Skip ADC VBB testing data logs
			SetSubTestNumber( SubTestNmbr[DSIndex] );	
		}

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
		//cleanup

		apu12set( PWM_APU2_GP,	APU12_OFF, 2.0, APU12_3p6V, APU12_200MA, APU12_PIN_TO_VI ); //Release PWM, should go back up
		lwait(1 MSEC);
		cbitopen( CBIT_41_Connect_APU_to_PWM ); //disconnect an APU from PWM

		sp100set(VBB1_SPU_GP, SP_FV, 12, SP_100V, SP_500MA ); //Set VBB to 12V
		lwait(20 MSEC);


		dpinforce( "PWM", "1", DIG_HI_3, DIG_LO );

		sp100set(VBB1_SPU_GP, SP_FV, 0, SP_100V, SP_500MA ); //Set VBB to 0V
		lwait(15 MSEC);
		sp100set(VBB1_SPU_GP, SP_FV, 12, SP_100V, SP_500MA ); //Set VBB to 12V
		lwait(20 MSEC);

		serial.write(0x84, 0xFEED);
		serial.write(0x84, 0xDACE); 
		serial.run();
		lwait(1 MSEC);

		serial.write(0x84, 0xFEED);
		serial.write(0x84, 0xDACE); 
		serial.run();
		lwait(1 MSEC);

		Clear_NVM_Registers();

		serial.write(0x84, 0xFEED);
		serial.write(0x84, 0xDACE); 
		serial.run();
		lwait(1 MSEC);

		Clear_NVM_Registers();

		//lwait(1 MSEC);

		////////////////////////////////////////////////////////////////////////////////////////////////

	}
	else
	{
		DSIndex = DSIndex + 13; //Skip ADC VBB testing data logs
		SetSubTestNumber( SubTestNmbr[DSIndex] );
	}
	return SUCCESS;
}
int VREF_Supply( int &DSIndex, double VREF_Voltage[2], double VREF_Load[3])
{
	RESULTS_STR I_VREF[2][NUM_SITES],
				V_VREF[6][NUM_SITES];

	sp100set(VBB1_SPU_GP, SP_FV, 5.0, SP_100V, SP_100MA ); //5V
	lwait(20 MSEC);

	for(int i=0; i<2; i++)
	{
		apu12set(VREF_APU0_GP, APU12_FVAWG, 1.9, APU12_3p6V, APU12_200MA, APU12_PIN_TO_VI ); //Force VREF load to 0V and measure the current coming out of VREF
		apu12awgselect( VREF_APU0_GP, "VREF_Ramp_AWG", 1, (sizeof(VREF_Ramp_AWG_Data)/sizeof(double)), 0 );
		mcurun( VREF_Ramp_SEQ, MCU_NODIGITAL );	//run pattern
		lwait( 1 MSEC);
		if(i==0)
		{
			if( temperature == HOT )
			{
				sp100set(VBB1_SPU_GP, SP_FV, 0.0, SP_100V, SP_100MA );
				lwait(5 MSEC);
			}
			sp100set(VBB1_SPU_GP, SP_FV, VREF_Voltage[i], SP_100V, SP_100MA ); //5V
			lwait(20 MSEC);
		}
		if(i==1)
		{
			if( temperature == HOT )
			{
				sp100set(VBB1_SPU_GP, SP_FV, 0.0, SP_100V, SP_100MA );
				lwait(50 MSEC);
			}		
			sp100set(VBB1_SPU_GP, SP_FV, 38.0, SP_100V, SP_100MA );
			lwait(20 MSEC);
		}

		apu12mi( VREF_APU0_GP, APU12_MI_1X, 20, 13.0 );
		groupgetresults(I_VREF[i], NUM_SITES);	//Current through VREF
		msScaleDataAll(-1, I_VREF[i], NUM_SITES*10);

		if(I_VREF[1][0].value <= 95)
			lwait(1);

		for(int j=0; j<3; j++)
		{
			apu12set(VREF_APU0_GP, APU12_FI, VREF_Load[j], APU12_3p6V, APU12_200MA, APU12_PIN_TO_VI ); //VREF load of 0, 100uA and 5mA
			lwait(1 MSEC);
			apu12mv( VREF_APU0_GP, 20, 13.0 );	//should measure around 1.9Vs
			groupgetresults(V_VREF[(i*3)+j], NUM_SITES); 
		}
	}
	apu12set(VREF_APU0_GP, APU12_OFF, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );

	for(int i=0; i<2; i++)
		msLogResultAll( DSIndex++, I_VREF[i], NUM_SITES);
	for(int i=0; i<6; i++)
		msLogResultAll( DSIndex++, V_VREF[i], NUM_SITES);

	if fastBin()	return( msSiteStat( MS_ALL ) );

	return SUCCESS;
}
int VREG_Supply( int &DSIndex, double VREG_Voltage[4], double VREG_Load[4], double VBB_VREG_Voltage[3])
{
	RESULTS_STR		I_VREG[3][NUM_SITES],
					V_VREG[16][NUM_SITES];

	double			VREG_DROP = 4.4;

	cbitclose(CBIT_35_Connect_SPU_to_VREG);
	//apu12set( VREF_APU0_GP ,APU12_FV,	1.9,	APU12_3p6V, APU12_200MA, APU12_PIN_TO_VI );

	for(int i=0; i<3; i++)
	{
		if(i != 2)
		{
			sp100set(VBB1_SPU_GP, SP_FV, VBB_VREG_Voltage[i], SP_100V, SP_500MA );
			sp100set( VBB_VREG_SPU_GP, SP_FV, 4.2, SP_10V, SP_200MA );
			lwait( 1 MSEC);
			sp100mi( VBB_VREG_SPU_GP, SP_MV_1X, SP_MI_1X, 40, 13.0 );
		}
		if(i == 2)
		{
			sp100set( VBB_VREG_SPU_GP, SP_OFF, 4.2, SP_10V, SP_200MA );
			sp100set(VBB1_SPU_GP, SP_FVAWG, 12, SP_100V, SP_500MA );
			sp100awgselect( VBB1_SPU_GP, "Ramp_Voltage_12V_to_38V_AWG", 1, 1, (sizeof(Ramp_Voltage_12V_to_38V_AWG_Data)/sizeof(double)) , 0 );
			mcuconnect( MCU_CH0, "GROUP%d", VBB1_SPU_GP);
			mcurun( Ramp_Voltage_12V_to_38V_SEQ, MCU_NODIGITAL ); //
			lwait(10 MSEC);
			sp100set( VBB_VREG_SPU_GP, SP_FV, 4.2, SP_10V, SP_200MA );
			lwait( 1000 MSEC); //It takes a long time to settle
			sp100mi( VBB_VREG_SPU_GP, SP_MV_1X, SP_MI_1X, 40, 13.0 );
		}
		groupgetresults( I_VREG[i], NUM_SITES );
	}

	sp100set(VBB1_SPU_GP, SP_FV, VREG_Voltage[0], SP_100V, SP_500MA ); //5V
	lwait(2 MSEC);

	for(int i=0; i<4; i++)
	{
		sp100set(VBB1_SPU_GP, SP_FV, VREG_Voltage[i], SP_100V, SP_500MA ); //5V
		lwait(2 MSEC);
		for(int j=0; j<3; j++)
		{
			sp100set(VBB_VREG_SPU_GP, SP_FI, VREG_Load[j], SP_30V, SP_100MA );
			lwait(5 MSEC);
			sp100mv( VBB_VREG_SPU_GP, SP_MV_1X, SP_MI_1X , 20, 13.0 );	
			groupgetresults(V_VREG[(i*3)+j], NUM_SITES); 
		}
	}

	sp100set(VBB_VREG_SPU_GP, SP_OFF, 0.0, SP_30V, SP_1A );
	sp100set(VBB1_SPU_GP, SP_FV, 12.0, SP_100V, SP_100MA ); //Set to 12V for the next test
	apu12set(VREG_APU1_GP, APU12_OFF, 0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
	apu12set(VREF_APU0_GP ,APU12_FV, 1.9, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
	lwait(2 MSEC);
	apu12set(VREF_APU0_GP ,APU12_OFF, 0, APU12_3p6V, APU12_200MA, APU12_PIN_TO_VI );
	lwait(2 MSEC);

	cbitopen(CBIT_35_Connect_SPU_to_VREG);

	for(int i=0; i<3; i++)
	{
		msScaleDataAll( -1, I_VREG[i], NUM_SITES );
		msLogResultAll( DSIndex++, I_VREG[i], NUM_SITES);
	}
	for(int i=0; i<12; i++)
		msLogResultAll( DSIndex++, V_VREG[i], NUM_SITES);

	if fastBin()	return( msSiteStat( MS_ALL ) );

	return SUCCESS;
}
int Boot_Current( int &DSIndex)
{
	RESULTS_STR I_BOOT[3][NUM_SITES]; //CA, CB, CC

	//VBB should be set to 12V here
	cbitclose(CBIT_34_Connect_APUs_to_CA_CB_and_CC);

	apu12set(CA_APU17_GP, APU12_FV, 0.0, APU12_3p6V, APU12_200MA, APU12_PIN_TO_VI );
	lwait(1 MSEC);
	apu12mi(CA_APU17_GP, APU12_MI_1X, 20, 13.0 );
	groupgetresults(I_BOOT[0], NUM_SITES);


	apu12set(CA_APU17_GP, APU12_OFF, 0.0, APU12_3p6V, APU12_200MA, APU12_PIN_TO_VI ); 
	apu12set(CB_APU18_GP, APU12_FV, 0.0, APU12_3p6V, APU12_200MA, APU12_PIN_TO_VI );
	lwait(1 MSEC);
	apu12mi(CB_APU18_GP, APU12_MI_1X, 20, 13.0 );
	groupgetresults(I_BOOT[1], NUM_SITES);


	apu12set(CB_APU18_GP, APU12_OFF, 0.0, APU12_3p6V, APU12_200MA, APU12_PIN_TO_VI ); 
	apu12set(CC_UNCONNECT_APU19_GP, APU12_FV, 0.0, APU12_3p6V, APU12_200MA, APU12_PIN_TO_VI );
	lwait(1 MSEC);
	apu12mi(CC_UNCONNECT_APU19_GP, APU12_MI_1X, 20, 13.0 );
	groupgetresults(I_BOOT[2], NUM_SITES);

	apu12set(CC_UNCONNECT_APU19_GP, APU12_OFF, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );

	cbitopen(CBIT_34_Connect_APUs_to_CA_CB_and_CC);

	for(int i=0; i<3; i++)
		msLogResultAll( DSIndex++, I_BOOT[i], NUM_SITES);


	return SUCCESS;
}
int VPOSA_Voltage( int &DSIndex, double VPOS_V[2])
{
	RESULTS_STR V_VPOS[2][NUM_SITES],				//For 5V and then 40V
				V_VPOS_PLL[2][NUM_SITES];

	apu12set(NC0_APU6_GP, APU12_FI, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );

	for(int i=0; i<2; i++)
	{
		if(i<1) //Some Reason every time I change the value of VBB here, it gets knocked out of test mode
		{

			sp100set(VBB1_SPU_GP, SP_FV, VPOS_V[0], SP_100V, SP_100MA ); //Set VBB to be 6V
			lwait(20 MSEC);

			serial.write(0x84, 0xFEED);
			serial.write(0x84, 0xDACE); 
			serial.run();

			lwait(10 MSEC);

			serial.write(0x84, 0xFEED);
			serial.write(0x84, 0xDACE); 
			serial.run();

			serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
			serial.run();
			serial.dequeue(temp_read_result);

			tmMap.dft_ctrl0.b.nc0_dft_en = 0;				//Make sure that nc0_dft_en is set to 0 otherwise NC0 is forced to GND
			serial.write(tmMap.dft_ctrl0); 
			serial.run();

			tmMap.ana_test0.b.amux_en = 1;					//NC0
			serial.write(tmMap.ana_test0);
			serial.run();

			tmMap.ana_test1.b.asel_v3p3 = 7;				//Should mux out the VPOS to NC0
			serial.write(tmMap.ana_test1);
			serial.run();

			lwait(2 MSEC);
		}
		else
		{
			mcuconnect( MCU_CH0, "GROUP%d", VBB1_SPU_GP);
			sp100awgselect( VBB1_SPU_GP, "VPOS_RAMP_UP_AWG", 1, 1, (sizeof(VPOS_RAMP_UP_AWG_Data)/sizeof(double)) , 0 );

			sp100set(VBB1_SPU_GP, SP_FVAWG, VPOS_V[0], SP_100V, SP_100MA ); //Set VBB to be 5V before the ramp
			//lwait(5 MSEC);
			mcurun( VPOS_RAMP_UP_SEQ, MCU_NODIGITAL ); //ramp from 5V to 40V
			lwait( 5 MSEC);

			//Make sure the device doesn't drop out of test mode after changing voltage
			serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
			serial.run();
			serial.dequeue(temp_read_result);
		}

		apu12mv( NC0_APU6_GP, 50, 13.0 );	

		groupgetresults(V_VPOS[i], NUM_SITES);
		msLogResultAll( DSIndex++, V_VPOS[i], NUM_SITES);
	}

	tmMap.ana_test1.b.asel_v3p3 = 0;				//Should mux out the VPOS to NC0
	serial.write(tmMap.ana_test1);

	tmMap.ana_test2.b.asel_vpospll = 7;				//Should mux out the VPOS to NC0
	serial.write(tmMap.ana_test2);

	for(int i=0; i<2; i++)
	{
		if(i<1)
		{
			sp100set(VBB1_SPU_GP, SP_FVAWG, VPOS_V[1], SP_100V, SP_100MA ); //Set VBB to be 40V before the ramp down

			mcuconnect( MCU_CH0, "GROUP%d", VBB1_SPU_GP);
			sp100awgselect( VBB1_SPU_GP, "VPOS_RAMP_DOWN_AWG", 1, 1, (sizeof(VPOS_RAMP_DOWN_AWG_Data)/sizeof(double)) , 0 );
			mcurun( VPOS_RAMP_DOWN_SEQ, MCU_NODIGITAL );	//ramp from 40V to 6V

			//Make sure the device doesn't drop out of test mode after changing voltage
			//serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
			//serial.run();
			//serial.dequeue(temp_read_result);

			tmMap.ana_test1.b.asel_v3p3 = 0;				//Should mux out the VPOS to NC0
			serial.write(tmMap.ana_test1);

			tmMap.ana_test2.b.asel_vpospll = 7;				//Should mux out the VPOS to NC0
			serial.write(tmMap.ana_test2);

			serial.run();
			lwait(2 MSEC);

		}
		else
		{
			sp100set(VBB1_SPU_GP, SP_FVAWG, VPOS_V[0], SP_100V, SP_100MA ); //Set VBB to be 6V before ramping to 40V

			sp100awgselect( VBB1_SPU_GP, "VPOS_RAMP_UP_AWG", 1, 1, (sizeof(VPOS_RAMP_UP_AWG_Data)/sizeof(double)) , 0 );
			mcuconnect( MCU_CH0, "GROUP%d", VBB1_SPU_GP);
			mcurun( VPOS_RAMP_UP_SEQ, MCU_NODIGITAL );	//run pattern

			//Make sure the device doesn't drop out of test mode after changing voltage
			//serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
			//serial.run();
			//serial.dequeue(temp_read_result);
		}

		lwait(3 MSEC);

		apu12mv( NC0_APU6_GP, 50, 13.0 );	
		groupgetresults(V_VPOS_PLL[i], NUM_SITES);

		msLogResultAll( DSIndex++, V_VPOS_PLL[i], NUM_SITES);
	}

	apu12set(NC0_APU6_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );


	tmMap.ana_test0.b.amux_en = 0;					//NC0
	serial.write(tmMap.ana_test0);

	tmMap.ana_test1.b.asel_v3p3 = 0;				//Should mux out the VPOS to NC0
	serial.write(tmMap.ana_test1);

	tmMap.ana_test2.b.asel_vpospll = 0;				//Should mux out the VPOS to NC0
	serial.write(tmMap.ana_test2);

	serial.run();

	return SUCCESS;
}
int IREF_CURRENT( int &DSIndex, double IREF_VBB_VOLTAGE[2])
{
	RESULTS_STR I_IREF[2][NUM_SITES],				//For 6V and then 40V
				I_PTAT[2][NUM_SITES];

	//int site;
	Ramp_Powerdown_100V();

	apu12set(NC0_APU6_GP, APU12_FV, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	sp100set(VBB1_SPU_GP, SP_FV, IREF_VBB_VOLTAGE[0], SP_10V, SP_20MA ); //Set VBB to be 5
	lwait(20 MSEC);

	serial.write(0x84, 0xFEED);
	serial.write(0x84, 0xDACE); 
	serial.run();

	for(int i=0; i<2; i++)
	{
		if(i == 1)	//set VBB to 40V
		{
			sp100set(VBB1_SPU_GP, SP_FV, IREF_VBB_VOLTAGE[i], SP_100V, SP_100MA ); //Set VBB to be 40V
			lwait(20 MSEC);

			serial.write(0x84, 0xFEED);
			serial.write(0x84, 0xDACE); 
			serial.run();
		}
		serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
		serial.run();
		serial.dequeue(temp_read_result);

		tmMap.ana_test1.b.asel_iptat = 1;				//Output to NC0
		serial.write(tmMap.ana_test1); 
		tmMap.ana_test0.b.amux_en = 1;					//Enable AMUX0
		serial.write(tmMap.ana_test0);
		tmMap.ana_test2.b.asel_iref = 0;				//Make sure IREF is off
		tmMap.ana_test2.b.asel_ibias = 7;
		serial.write(tmMap.ana_test2); 
		serial.run();
		lwait(10 MSEC);

		apu12mi( NC0_APU6_GP, APU12_MI_1X, 500, 13.0 );		//Measure the PTAT current at VBB = 6V and 40V

		groupgetresults(I_PTAT[i], NUM_SITES);				//Current through PTAT
		msScaleDataAll ( -1E3, I_PTAT[i], NUM_SITES );	// - mA to uA

		if( I_PTAT[0][1].value > 12.0 )
			lwait(1 MSEC);

		tmMap.ana_test1.b.asel_iptat = 0; // Turn off PTAT MUX
		serial.write(tmMap.ana_test1);
		serial.run();
		lwait(2 MSEC);

		tmMap.ana_test1.b.asel_iptat = 0;					//Turn off iptat
		serial.write(tmMap.ana_test1); 
		tmMap.ana_test0.b.amux_en = 1;						//Enable AMUX0
		serial.write(tmMap.ana_test0); 
		tmMap.ana_test2.b.asel_iref = 1;					//Mux out IREF to the AMUX0
		tmMap.ana_test2.b.asel_ibias = 7;
		serial.write(tmMap.ana_test2); 
		serial.run();
		lwait(5 MSEC);

		if(temperature == ROOM)
			apu12mi( NC0_APU6_GP, APU12_MI_1X, 100, 13.0 );		//Measure the IREF current at VBB = 6V and 40V
		else
		{
			lwait(10 MSEC);
			apu12mi( NC0_APU6_GP, APU12_MI_1X, 500, 13.0 );		//Measure the IREF current at VBB = 6V and 40V
		}

		groupgetresults(I_IREF[i], NUM_SITES);				//Current through IREF
		msScaleDataAll ( -1E3, I_IREF[i], NUM_SITES );	// - mA to uA

		msLogResultAll( DSIndex++, I_IREF[i], NUM_SITES);
		msLogResultAll( DSIndex++, I_PTAT[i], NUM_SITES);

		if(i == 0)
			Ramp_Powerdown_10V();
	}

	//cleanup
	tmMap.ana_test0.b.amux_en = 0;						//Enable AMUX0
	serial.write(tmMap.ana_test0); 
	tmMap.ana_test2.b.asel_iref = 0;					//Mux out IREF to the AMUX0
	tmMap.ana_test2.b.asel_ibias = 0;
	serial.write(tmMap.ana_test2); 
	tmMap.ana_test1.b.asel_iptat = 0; //not sure if this is on NC0 or NC1
	serial.write(tmMap.ana_test1); 
	serial.run();
	lwait(3 MSEC);

	return SUCCESS;
}
int Bandgap_Voltage(int &DSIndex, double V_VBG)
{
	//int site;

	sp100set(VBB1_SPU_GP, SP_FV, V_VBG, SP_100V, SP_100MA ); //Set VBB to be 25V
	apu12set( NC0_APU6_GP , APU12_FI, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	lwait(5 MSEC);

	RESULTS_STR V_Bandgap[NUM_SITES];

	tmMap.dft_ctrl0.b.nc0_dft_en = 0;				//Make sure that nc0_dft_en is set to 0 otherwise NC0 is forced to GND
	serial.write(tmMap.dft_ctrl0); 
	tmMap.ana_test0.b.amux_en = 1;					//Enable AMUX0
	serial.write(tmMap.ana_test0); 
	tmMap.ana_test2.b.asel_vbg = 7;					//Mux out bandgap to the AMUX0, we think it should be a 1, but some reason it only works with 7 according to Federico -TB
	serial.write(tmMap.ana_test2); 
	serial.run();
	lwait(2 MSEC);

	apu12mv( NC0_APU6_GP, 30, 13.0);
	groupgetresults( V_Bandgap, NUM_SITES );
	msLogResultAll(DSIndex++, V_Bandgap );	
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	//Set back to default
	tmMap.dft_ctrl0.b.nc0_dft_en = 0;				
	serial.write(tmMap.dft_ctrl0); 
	tmMap.ana_test0.b.amux_en = 0;					
	serial.write(tmMap.ana_test0); 
	tmMap.ana_test2.b.asel_vbg = 0;					
	serial.write(tmMap.ana_test2); 
	serial.run();

	sp100set(VBB1_SPU_GP, SP_FVAWG, 0.0, SP_10V, SP_20MA ); //Set VBB 0V
	lwait(1 MSEC);
	sp100set(VBB1_SPU_GP, SP_OFF, 0.0, SP_10V, SP_20MA ); //Turn off SPU

	return SUCCESS;
}
int Wakeup_Time( int &DSIndex)
{
	RESULTS_STR VBB_UVLO_CROSS[NUM_SITES],
				VREG_WAKETIME[2][NUM_SITES],
				VREF_WAKETIME[2][NUM_SITES],
				STARTUP_TIME[NUM_SITES];

	double		vbb_uvlo_thresh = 4.4,			//4.4V per Christy
				vreg_rise_end	= 5.5 * 0.9,	//90% of the VREG value
				vref_rise_end	= 1.9 * 0.9;	//110% of the VREF value. It overshoots and it starts coming down

	int			dt = 10,						//10us per sample
				site = 0;

	cbitopen(	CBIT_54_Connect_SPU_to_VBB,				//Disconnect SPU2 from VBB so that we can run both rise times at once
				CBIT_49_Connect_VREF_and_VREG_to_GND); 
	cbitclose(	CBIT_35_Connect_SPU_to_VREG);			//Connect SPU2 to VREG
	gprclosek(	GPK7_Connect_SPU_to_VBB1);				//Connect SPU1 to VBB
	lwait(1 MSEC);

	sp100set(VBB1_SPU_GP, SP_FVAWG, 0.0, SP_10V, SP_20MA ); //Set VBB to 0V
	apu12set(VREF_APU0_GP, APU12_FI, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI ); //Force current on VREF to 0 to measure the voltage
	sp100set(VBB_VREG_SPU_GP, SP_FI, 0.0, SP_10V, SP_20MA ); //Force current on VREG to 0 to measure the voltage

	apu12adcmode( VREF_APU0_GP, APU12_MV, 1 );					//VREF
	sp100adcmode( VBB_VREG_SPU_GP, SP_MV_1X, SP_MI_OFF, 1 );	//VREG
	sp100adcmode( VBB1_SPU_GP, SP_MV_1X, SP_MI_OFF, 1 );		//VBB

	mcuconnect( MCU_CH0, "GROUP%d, GROUP%d, GROUP%d", VBB1_SPU_GP, VBB_VREG_SPU_GP, VREF_APU0_GP);

	lwait(500);

	sp100awgselect( VBB1_SPU_GP, "Powerup_AWG", 1, 1, (sizeof(Powerup_AWG_Data)/sizeof(double)) , 0 );
	mcurun( Powerup_SEQ, MCU_NODIGITAL );	//run pattern		

	namearray( "VREF_Voltage" , NAMEARRAY_APU12ADC,		VREF_APU0_GP , 1 );						//initialize array for measuring Voltage on VREF

	blockread(VBB_VREG_SPU_GP,sizeof(Powerup_AWG_Data)/sizeof(double));
	namearray( "VREG_Voltage" , NAMEARRAY_SP100_VADC,	VBB_VREG_SPU_GP , 1 );					//initialize array for measuring Voltage on VREG

	blockread(VBB1_SPU_GP,sizeof(Powerup_AWG_Data)/sizeof(double));
	namearray( "VBB_Voltage" , NAMEARRAY_SP100_VADC,	VBB1_SPU_GP , 1 );						//initialize array for measuring Voltage on VBB

	whereat( "VBB_Voltage", 1, (sizeof(Powerup_AWG_Data)/sizeof(double))/2, vbb_uvlo_thresh );	//search apu results for when VBB crosses 4.4V
	groupgetresults( VBB_UVLO_CROSS, NUM_SITES ); 

	whereat( "VREF_Voltage", 1, (sizeof(Powerup_AWG_Data)/sizeof(double))/2, vref_rise_end );	//search apu results for when 90% of VREF is reached
	groupgetresults( VREF_WAKETIME[0], NUM_SITES );
	whereat( "VREG_Voltage", 1, (sizeof(Powerup_AWG_Data)/sizeof(double))/2, vreg_rise_end );	//search apu results for when 90% of VREG is reached
	groupgetresults( VREG_WAKETIME[0], NUM_SITES );

	FOR_EACH_SITE(site)
	{
		VREF_WAKETIME[1][site].value = VREF_WAKETIME[0][site].value - VBB_UVLO_CROSS[site].value;	//Time between VREF reaching 90% of it's value and VBB reaching 4.4V
		VREG_WAKETIME[1][site].value = VREG_WAKETIME[0][site].value - VBB_UVLO_CROSS[site].value;	//Time between VREG reaching 90% of it's value and VBB reaching 4.4V

		if(VREF_WAKETIME[1][site].value >= VREG_WAKETIME[1][site].value)
			STARTUP_TIME[site].value = VREF_WAKETIME[1][site].value * dt;

		else
			STARTUP_TIME[site].value = VREG_WAKETIME[1][site].value * dt;

	}
	FOR_EACH_SITE(site)
	{
		msLogResult(site, DSIndex, STARTUP_TIME[site].value);
	}

	DSIndex++;
	SetSubTestNumber( SubTestNmbr[DSIndex] );

	if(fastBin()) return( msSiteStat( MS_ALL ) );

	//Turn off resources

	apu12set(VREF_APU0_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	sp100set(VBB_VREG_SPU_GP, SP_OFF, 0.0, SP_10V, SP_20MA );

	cbitopen(CBIT_35_Connect_SPU_to_VREG); // disconnect SPU2 from VREG
	cbitclose(CBIT_49_Connect_VREF_and_VREG_to_GND);

	return SUCCESS;
}
int VBB_Overvoltage( int &DSIndex)
{
	ACCUMULATOR_STR accum[NUM_SITES];
	RESULTS_STR		result[NUM_SITES],
					VBB_OV_Rise[4][NUM_SITES],						//VBB 19,28,32,36
					VBB_OV_Fall[4][NUM_SITES],						//VBB 19,28,32,36
					VBB_OV_Hyst[4][NUM_SITES],
					VBB_OV_Accuracy[4][NUM_SITES];
	double			OV_Rise_Thresh = 0.05,							//50mV
					OV_Fall_Thresh = 1.75;							//1.75V
	int				site;

	sp100set(VBB1_SPU_GP, SP_FV, 12, SP_100V, SP_100MA );
	lwait(20 MSEC);

	serial.write(0x84, 0xFEED);
	serial.write(0x84, 0xDACE); 
	serial.run();
	lwait(1 MSEC);

	tmMap.dft_ctrl0.b.nc0_dft_en = 1;
	serial.write(tmMap.dft_ctrl0); 

	tmMap.dft_dmux.b.dmux0_sel = 78;					//Mux out VBB_OV_Indicator
	serial.write(tmMap.dft_dmux);

	tmMap.ana_cfg.b.vbb_ov_sel = 0;						//Set Threshold to be 19V
	serial.write(tmMap.ana_cfg);

	serial.run();
	lwait(5 MSEC);

	mcuconnect( MCU_CH0, "GROUP%d, GROUP%d", VBB1_SPU_GP, NC0_APU6_GP);

	apu12set(NC0_APU6_GP, APU12_FI, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI ); //Force current on NC0 to 0 to measure the voltage
	sp100set(VBB1_SPU_GP, SP_FVAWG, 17.1, SP_100V, SP_100MA ); //Set VBB to 17.1V, the start of the awg pattern

	apu12adcmode( NC0_APU6_GP, APU12_MV, 1 );					//NC0
	sp100adcmode( VBB1_SPU_GP, SP_MV_1X, SP_MI_OFF, 1 );		//VBB

	lwait(5 MSEC);

	sp100awgselect( VBB1_SPU_GP, "OverVoltage_19_AWG", 1, 1, (sizeof(OverVoltage_19_AWG_Data)/sizeof(double)) , 0 );

	mcurun( OverVoltage_19_SEQ, MCU_NODIGITAL );	//run pattern		

	namearray( "VBB_OV_19" , NAMEARRAY_APU12ADC,		NC0_APU6_GP , 1 );							//initialize array for measuring Voltage on NC0

	blockread(VBB1_SPU_GP,sizeof(OverVoltage_19_AWG_Data)/sizeof(double));
	namearray( "VBB_Thresh_19" , NAMEARRAY_SP100_VADC,	VBB1_SPU_GP , 1 );						//initialize array for measuring Voltage on VBB

	whereat( "VBB_OV_19", 1, (sizeof(OverVoltage_19_AWG_Data)/sizeof(double))/2, OV_Rise_Thresh );	//search apu for when the Voltage starts
	groupgetresults( result, NUM_SITES );													

	FOR_EACH_SITE( site )
	{
		accum[site].start = (int)result[site].value;
		accum[site].stop = (int)result[site].value;
	}
	groupsetaccumulator( accum, NUM_SITES );

	average( "VBB_Thresh_19", USE_ACCUM, USE_ACCUM );
	groupgetresults( VBB_OV_Rise[0], NUM_SITES );

	whereat( "VBB_OV_19", (sizeof(OverVoltage_19_AWG_Data)/sizeof(double))/2, (sizeof(OverVoltage_19_AWG_Data)/sizeof(double)), OV_Fall_Thresh );	//search apu for when the Voltage begins falling
	groupgetresults( result, NUM_SITES );													

	FOR_EACH_SITE( site )
	{
		accum[site].start = (int)result[site].value;
		accum[site].stop = (int)result[site].value;
	}
	groupsetaccumulator( accum, NUM_SITES );

	average( "VBB_Thresh_19", USE_ACCUM, USE_ACCUM );
	groupgetresults( VBB_OV_Fall[0], NUM_SITES );

	msLogResultAll(DSIndex++, VBB_OV_Rise[0] );	//Overvoltage rise when ovthresh is set to 19V
	msLogResultAll(DSIndex++, VBB_OV_Fall[0] );	//Overvoltage fall when ovthresh is set to 19V

	FOR_EACH_SITE( site )
	{
		VBB_OV_Hyst[0][site].value = abs(VBB_OV_Rise[0][site].value - VBB_OV_Fall[0][site].value); //calculate hyst (Rise - Fall)
		VBB_OV_Accuracy[0][site].value = (((19.0 - VBB_OV_Rise[0][site].value)/(VBB_OV_Rise[0][site].value )) * 100);

		msLogResult(site, DSIndex, VBB_OV_Hyst[0][site].value);
		msLogResult(site, DSIndex+1, VBB_OV_Accuracy[0][site].value);
	}

	DSIndex+=2;
	SetSubTestNumber( SubTestNmbr[DSIndex] );

	if(0) //Make sure that the part is still in test mode. Not sure if I can change the thresh while in OV
	{
		serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
		serial.run();
		serial.dequeue(temp_read_result);
	}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

	sp100set(VBB1_SPU_GP, SP_FVAWG, 25.2, SP_100V, SP_100MA ); //Set VBB to 25.2V, the start of the awg pattern
	lwait(20 MSEC);

	serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
	serial.run();
	serial.dequeue(temp_read_result);

	tmMap.ana_cfg.b.vbb_ov_sel = 1;						//Set Threshold to be 28V
	serial.write(tmMap.ana_cfg);

	serial.run();
	lwait(5 MSEC);

	mcuconnect( MCU_CH0, "GROUP%d, GROUP%d", VBB1_SPU_GP, NC0_APU6_GP);

	apu12adcmode( NC0_APU6_GP, APU12_MV, 1 );					//NC0
	sp100adcmode( VBB1_SPU_GP, SP_MV_1X, SP_MI_OFF, 1 );		//VBB

	lwait(2 MSEC);

	sp100awgselect( VBB1_SPU_GP, "OverVoltage_28_AWG", 1, 1, (sizeof(OverVoltage_28_AWG_Data)/sizeof(double)) , 0 );
	mcurun( OverVoltage_28_SEQ, MCU_NODIGITAL );	//run pattern		

	namearray( "VBB_OV_28" , NAMEARRAY_APU12ADC,		NC0_APU6_GP , 1 );							//initialize array for measuring Voltage on NC0

	blockread(VBB1_SPU_GP,sizeof(OverVoltage_28_AWG_Data)/sizeof(double));
	namearray( "VBB_Thresh_28" , NAMEARRAY_SP100_VADC,	VBB1_SPU_GP , 1 );					//initialize array for measuring Voltage on VBB

	whereat( "VBB_OV_28", 1, (sizeof(OverVoltage_28_AWG_Data)/sizeof(double)), OV_Rise_Thresh );	//search apu for when the Voltage starts
	groupgetresults( result, NUM_SITES );													

	FOR_EACH_SITE( site )
	{
		accum[site].start = (int)result[site].value;
		accum[site].stop = (int)result[site].value;
	}
	groupsetaccumulator( accum, NUM_SITES );

	average( "VBB_Thresh_28", USE_ACCUM, USE_ACCUM );
	groupgetresults( VBB_OV_Rise[1], NUM_SITES );

	whereat( "VBB_OV_28", (sizeof(OverVoltage_28_AWG_Data)/sizeof(double))/2, (sizeof(OverVoltage_28_AWG_Data)/sizeof(double)), OV_Fall_Thresh );	//search apu for when the Voltage begins falling
	groupgetresults( result, NUM_SITES );													

	FOR_EACH_SITE( site )
	{
		accum[site].start = (int)result[site].value;
		accum[site].stop = (int)result[site].value;
	}
	groupsetaccumulator( accum, NUM_SITES );

	average( "VBB_Thresh_28", USE_ACCUM, USE_ACCUM );
	groupgetresults( VBB_OV_Fall[1], NUM_SITES );

	msLogResultAll(DSIndex++, VBB_OV_Rise[1] );	//Overvoltage rise when ovthresh is set to 28V
	msLogResultAll(DSIndex++, VBB_OV_Fall[1] );	//Overvoltage fall when ovthresh is set to 28V

	FOR_EACH_SITE( site )
	{
		VBB_OV_Hyst[1][site].value = abs(VBB_OV_Rise[1][site].value - VBB_OV_Fall[1][site].value); //calculate hyst (Rise - Fall)
		VBB_OV_Accuracy[1][site].value = (((28.0 - VBB_OV_Rise[1][site].value)/(VBB_OV_Rise[1][site].value )) * 100);

		msLogResult(site, DSIndex, VBB_OV_Hyst[1][site].value);
		msLogResult(site, DSIndex+1, VBB_OV_Accuracy[1][site].value);
	}

	DSIndex+=2;
	SetSubTestNumber( SubTestNmbr[DSIndex] );

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

	sp100set(VBB1_SPU_GP, SP_FVAWG, 28.8, SP_100V, SP_100MA ); //Set VBB to 28.8V, the start of the awg pattern
	lwait(3 MSEC);

	tmMap.ana_cfg.b.vbb_ov_sel =2;						//Set Threshold to be 32V
	serial.write(tmMap.ana_cfg);

	serial.run();
	lwait(5 MSEC);

	mcuconnect( MCU_CH0, "GROUP%d, GROUP%d", VBB1_SPU_GP, NC0_APU6_GP);

	apu12adcmode( NC0_APU6_GP, APU12_MV, 1 );					//NC0
	sp100adcmode( VBB1_SPU_GP, SP_MV_1X, SP_MI_OFF, 1 );		//VBB

	lwait(2 MSEC);

	sp100awgselect( VBB1_SPU_GP, "OverVoltage_32_AWG", 1, 1, (sizeof(OverVoltage_32_AWG_Data)/sizeof(double)) , 0 );
	mcurun( OverVoltage_32_SEQ, MCU_NODIGITAL );	//run pattern		

	namearray( "VBB_OV_32" , NAMEARRAY_APU12ADC,		NC0_APU6_GP , 1 );							//initialize array for measuring Voltage on NC0

	blockread(VBB1_SPU_GP,sizeof(OverVoltage_32_AWG_Data)/sizeof(double));
	namearray( "VBB_Thresh_32" , NAMEARRAY_SP100_VADC,	VBB1_SPU_GP , 1 );					//initialize array for measuring Voltage on VBB

	whereat( "VBB_OV_32", 1, (sizeof(OverVoltage_32_AWG_Data)/sizeof(double)), OV_Rise_Thresh );	//search apu for when the Voltage starts
	groupgetresults( result, NUM_SITES );													

	FOR_EACH_SITE( site )
	{
		accum[site].start = (int)result[site].value;
		accum[site].stop = (int)result[site].value;
	}
	groupsetaccumulator( accum, NUM_SITES );

	average( "VBB_Thresh_32", USE_ACCUM, USE_ACCUM );
	groupgetresults( VBB_OV_Rise[2], NUM_SITES );

	whereat( "VBB_OV_32", (sizeof(OverVoltage_32_AWG_Data)/sizeof(double))/2, (sizeof(OverVoltage_32_AWG_Data)/sizeof(double)), OV_Fall_Thresh );	//search apu for when the Voltage begins falling
	groupgetresults( result, NUM_SITES );													

	FOR_EACH_SITE( site )
	{
		accum[site].start = (int)result[site].value;
		accum[site].stop = (int)result[site].value;
	}
	groupsetaccumulator( accum, NUM_SITES );

	average( "VBB_Thresh_32", USE_ACCUM, USE_ACCUM );
	groupgetresults( VBB_OV_Fall[2], NUM_SITES );

	msLogResultAll(DSIndex++, VBB_OV_Rise[2] );	//Overvoltage rise when ovthresh is set to 32V
	msLogResultAll(DSIndex++, VBB_OV_Fall[2] );	//Overvoltage fall when ovthresh is set to 32V

	FOR_EACH_SITE( site )
	{
		VBB_OV_Hyst[2][site].value = abs(VBB_OV_Rise[2][site].value - VBB_OV_Fall[2][site].value); //calculate hyst (Rise - Fall)
		VBB_OV_Accuracy[2][site].value = (((32.0 - VBB_OV_Rise[2][site].value)/(VBB_OV_Rise[2][site].value )) * 100);

		msLogResult(site, DSIndex, VBB_OV_Hyst[2][site].value);
		msLogResult(site, DSIndex+1, VBB_OV_Accuracy[2][site].value);
	}

	DSIndex+=2;
	SetSubTestNumber( SubTestNmbr[DSIndex] );

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

	sp100set(VBB1_SPU_GP, SP_FVAWG, 32.4, SP_100V, SP_100MA ); //Set VBB to 32.4V, the start of the awg pattern
	lwait(3 MSEC);

	tmMap.ana_cfg.b.vbb_ov_sel = 3;						//Set Threshold to be 36V
	serial.write(tmMap.ana_cfg);

	serial.run();
	lwait(2 MSEC);

	mcuconnect( MCU_CH0, "GROUP%d, GROUP%d", VBB1_SPU_GP, NC0_APU6_GP);

	apu12adcmode( NC0_APU6_GP, APU12_MV, 1 );					//NC0
	sp100adcmode( VBB1_SPU_GP, SP_MV_1X, SP_MI_OFF, 1 );		//VBB

	lwait(2 MSEC);

	sp100awgselect( VBB1_SPU_GP, "OverVoltage_36_AWG", 1, 1, (sizeof(OverVoltage_36_AWG_Data)/sizeof(double)) , 0 );
	mcurun( OverVoltage_36_SEQ, MCU_NODIGITAL );	//run pattern		

	namearray( "VBB_OV_36" , NAMEARRAY_APU12ADC,		NC0_APU6_GP , 1 );							//initialize array for measuring Voltage on NC0

	blockread(VBB1_SPU_GP,sizeof(OverVoltage_36_AWG_Data)/sizeof(double));
	namearray( "VBB_Thresh_36" , NAMEARRAY_SP100_VADC,	VBB1_SPU_GP , 1 );					//initialize array for measuring Voltage on VBB

	whereat( "VBB_OV_36", 1, (sizeof(OverVoltage_36_AWG_Data)/sizeof(double)), OV_Rise_Thresh );	//search apu for when the Voltage starts
	groupgetresults( result, NUM_SITES );													

	FOR_EACH_SITE( site )
	{
		accum[site].start = (int)result[site].value;
		accum[site].stop = (int)result[site].value;
	}
	groupsetaccumulator( accum, NUM_SITES );

	average( "VBB_Thresh_36", USE_ACCUM, USE_ACCUM );
	groupgetresults( VBB_OV_Rise[3], NUM_SITES );

	whereat( "VBB_OV_36", (sizeof(OverVoltage_36_AWG_Data)/sizeof(double))/2, (sizeof(OverVoltage_36_AWG_Data)/sizeof(double)), OV_Fall_Thresh );	//search apu for when the Voltage begins falling
	groupgetresults( result, NUM_SITES );													

	FOR_EACH_SITE( site )
	{
		accum[site].start = (int)result[site].value;
		accum[site].stop = (int)result[site].value;
	}
	groupsetaccumulator( accum, NUM_SITES );

	average( "VBB_Thresh_36", USE_ACCUM, USE_ACCUM );
	groupgetresults( VBB_OV_Fall[3], NUM_SITES );

	msLogResultAll(DSIndex++, VBB_OV_Rise[3] );	//Overvoltage rise when ovthresh is set to 36V
	msLogResultAll(DSIndex++, VBB_OV_Fall[3] );	//Overvoltage fall when ovthresh is set to 36V

	FOR_EACH_SITE( site )
	{
		VBB_OV_Hyst[3][site].value = abs(VBB_OV_Rise[3][site].value - VBB_OV_Fall[3][site].value); //calculate hyst (Rise - Fall)
		VBB_OV_Accuracy[3][site].value = (((36.0 - VBB_OV_Rise[3][site].value)/(VBB_OV_Rise[3][site].value )) * 100);

		msLogResult(site, DSIndex, VBB_OV_Hyst[3][site].value);
		msLogResult(site, DSIndex+1, VBB_OV_Accuracy[3][site].value);
	}
												
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	DSIndex+=2;
	SetSubTestNumber( SubTestNmbr[DSIndex] );

	tmMap.dft_ctrl0.b.nc0_dft_en = 0;
	serial.write(tmMap.dft_ctrl0); 

	tmMap.dft_dmux.b.dmux0_sel = 0;					//Mux out VBB_OV_Indicator
	serial.write(tmMap.dft_dmux);

	tmMap.ana_cfg.b.vbb_ov_sel = 0;						//Set Threshold to be 19V
	serial.write(tmMap.ana_cfg);

	serial.run();
	lwait(2 MSEC);

	apu12set(NC0_APU6_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI ); //Force current on NC0 to 0 to measure the voltage
	sp100set(VBB1_SPU_GP, SP_FV, 12.0, SP_30V, SP_100MA ); //Set VBB to 17.1V, the start of the awg pattern

	return SUCCESS;
}
int VBB_Undervoltage( int &DSIndex)
{
	ACCUMULATOR_STR accum[NUM_SITES];
	RESULTS_STR		result[NUM_SITES],
					VBB_UV[4][NUM_SITES];							//VBB 4.1V Fall, 4.1V Rise, 7.2V Fall, 7.2V Rise
	double			UV_Fall_Thresh_4p1		= 1.5,				//
					UV_Fall_Thresh_4p1_Cold = 1.5,				//
					UV_Rise_Thresh_4p1		= 2.900,				//
					UV_Fall_Thresh_7p2		= 1.85,					//
					UV_Fall_Thresh_7p2_Cold = 1.85,
					UV_Rise_Thresh_7p2		= 1.85,
					VBB_UV_Hyst[2][NUM_SITES];						//VBB 4.1 and VBB 7.2
	int				site;

	//int ee_burn_wait = 10000;		  //0,8,16,24	1,9,17,25	2,10,18,26	3,11,19,27	4,12,20,28	5,13,21,29	6,14,22,30	7,15,23,31
	//unsigned long NVM_REG_Writes[32] = {0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
	//									0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x08000000, 0x00000000, 0x00000000, 0x00000000,		//NVM 12 uvsTh = 1 to set the VDS Thresh to 7.2V. VBB_UV_SEL doesn't work when SFSM_Skip = 1
	//									0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
	//									0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000};


	sp100set(VBB1_SPU_GP, SP_FV, 12, SP_30V, SP_100MA );
	lwait(25 MSEC);

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Falling 4.1

	serial.write(0x84, 0xFEED);
	serial.write(0x84, 0xDACE); 
	serial.run();

	serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
	serial.run();
	serial.dequeue(temp_read_result);

	tmMap.dft_ctrl0.b.nc0_dft_en = 1;
	serial.write(tmMap.dft_ctrl0); 

	tmMap.dft_dmux.b.dmux0_sel = 77;					//Mux out VBB_OV_AI
	serial.write(tmMap.dft_dmux);

	tmMap.ana_cfg.b.vbb_uv_sel = 0;						//Set Threshold to be 4.1V
	serial.write(tmMap.ana_cfg);

	serial.run();
	lwait(2 MSEC);

	mcuconnect( MCU_CH0, "GROUP%d, GROUP%d", VBB1_SPU_GP, NC0_APU6_GP);

	apu12set(NC0_APU6_GP, APU12_FI, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI ); //Force current on NC0 to 0 to measure the voltage
	sp100set(VBB1_SPU_GP, SP_FVAWG, 4.51, SP_30V, SP_100MA ); //Set VBB to 4.51V, the start of the awg pattern

	apu12adcmode( NC0_APU6_GP, APU12_MV, 1 );					//NC0
	sp100adcmode( VBB1_SPU_GP, SP_MV_1X, SP_MI_OFF, 1 );		//VBB

	lwait(2 MSEC);

	sp100awgselect( VBB1_SPU_GP, "UnderVoltage_4p1V_FALL_AWG", 1, 1, (sizeof(UnderVoltage_4p1V_FALL_AWG_Data)/sizeof(double)) , 0 );

	mcurun( UnderVoltage_4p1V_FALL_SEQ, MCU_NODIGITAL );	//run pattern		

	namearray( "VBB_UV_4p1_FALL" , NAMEARRAY_APU12ADC,		NC0_APU6_GP , 1 );									//initialize array for measuring Voltage on NC0

	blockread(VBB1_SPU_GP,sizeof(UnderVoltage_4p1V_FALL_AWG_Data)/sizeof(double));
	namearray( "VBB_Thresh_4p1_FALL" , NAMEARRAY_SP100_VADC,	VBB1_SPU_GP , 1 );								//initialize array for measuring Voltage on VBB

	if(temperature != COLD)
	{
		whereat( "VBB_UV_4p1_FALL", 1, (sizeof(UnderVoltage_4p1V_FALL_AWG_Data)/sizeof(double)), UV_Fall_Thresh_4p1 );	//search apu for when the Voltage starts
		groupgetresults( result, NUM_SITES );
	}
	else
	{
		whereat( "VBB_UV_4p1_FALL", 1, (sizeof(UnderVoltage_4p1V_FALL_AWG_Data)/sizeof(double)), UV_Fall_Thresh_4p1_Cold );	//search apu for when the Voltage starts
		groupgetresults( result, NUM_SITES );
	}												

	FOR_EACH_SITE( site )
	{
		accum[site].start = (int)result[site].value;
		accum[site].stop = (int)result[site].value;
	}
	groupsetaccumulator( accum, NUM_SITES );

	average( "VBB_Thresh_4p1_FALL", USE_ACCUM, USE_ACCUM );
	groupgetresults( VBB_UV[0], NUM_SITES );

	msLogResultAll(DSIndex++, VBB_UV[0] );	//Undervoltage when Thresh is set to 4.1V

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Rising 4.1


	mcuconnect( MCU_CH0, "GROUP%d", VBB1_SPU_GP);

	sp100set(VBB1_SPU_GP, SP_FVAWG, 3.69, SP_30V, SP_100MA ); //Set VBB to 0.0V, the start of the awg pattern

	sp100adcmode( VBB1_SPU_GP, SP_MV_1X, SP_MI_1X, 1 );		//VBB

	lwait(2 MSEC);

	sp100awgselect( VBB1_SPU_GP, "UnderVoltage_4p1V_RISE_AWG", 1, 1, (sizeof(UnderVoltage_4p1V_RISE_AWG_Data)/sizeof(double)) , 0 );

	mcurun( UnderVoltage_4p1V_RISE_SEQ, MCU_NODIGITAL );	//run pattern		

	blockread(VBB1_SPU_GP,sizeof(UnderVoltage_4p1V_RISE_AWG_Data)/sizeof(double));
	namearray( "VBB_4p1_RISE_V" , NAMEARRAY_SP100_VADC,	VBB1_SPU_GP , 1 );									//initialize array for measuring Voltage on VBB
	namearray( "VBB_4p1_RISE_I" , NAMEARRAY_SP100_IADC,	VBB1_SPU_GP , 1 );	


	whereat( "VBB_4p1_RISE_I", 1, (sizeof(UnderVoltage_4p1V_RISE_AWG_Data)/sizeof(double)), UV_Rise_Thresh_4p1 );	//search apu for when the Voltage starts
	groupgetresults( result, NUM_SITES );
										

	FOR_EACH_SITE( site )
	{
		accum[site].start = (int)result[site].value;
		accum[site].stop = (int)result[site].value;
	}
	groupsetaccumulator( accum, NUM_SITES );

	average( "VBB_4p1_RISE_V", USE_ACCUM, USE_ACCUM );
	groupgetresults( VBB_UV[1], NUM_SITES );

	msLogResultAll(DSIndex++, VBB_UV[1] );	//Undervoltage when Thresh is set to 4.1V

	//HYST
	FOR_EACH_SITE(site)
	{
		VBB_UV_Hyst[0][site] = 1000 * (abs(VBB_UV[0][site].value - VBB_UV[1][site].value)); //calculate hyst (Rise - Fall)
		msLogResult(site, DSIndex, VBB_UV_Hyst[0][site]);
	}
	DSIndex++;
	SetSubTestNumber(SubTestNmbr[DSIndex]);

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Falling 7.2
	sp100set(VBB1_SPU_GP, SP_FVAWG, 7.92, SP_30V, SP_100MA ); //Set VBB to 7.92V, the start of the awg pattern
	lwait(20 MSEC);

	//cbitclose(CBIT_36_Connect_VBB1_to_22uF_Cap_Disconnect_VBB1_From_VBB2);

	serial.write(0x84, 0xFEED);
	serial.write(0x84, 0xDACE); 
	serial.run();
	lwait(1 MSEC);

	serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
	serial.run();
	serial.dequeue(temp_read_result);

	serial.write(0x20C8, 0x0008);
	serial.write(0x11B0, 0x8000000);
	serial.run();
	lwait(1 MSEC);

	tmMap.ana_cfg.b.vbb_uv_sel = 1;						//Set Threshold to be 7.2V
	serial.write(tmMap.ana_cfg);

	tmMap.dft_ctrl0.b.nc0_dft_en = 1;
	serial.write(tmMap.dft_ctrl0); 

	tmMap.dft_dmux.b.dmux0_sel = 77;					//Mux out VBB_OV_Indicator
	serial.write(tmMap.dft_dmux);

	serial.run();
	lwait(5 MSEC);

	serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
	serial.run();
	serial.dequeue(temp_read_result);

	mcuconnect( MCU_CH0, "GROUP%d, GROUP%d", VBB1_SPU_GP, NC0_APU6_GP);

	apu12adcmode( NC0_APU6_GP, APU12_MV, 1 );					//NC0
	sp100adcmode( VBB1_SPU_GP, SP_MV_1X, SP_MI_OFF, 1 );		//VBB

	lwait(2 MSEC);

	sp100awgselect( VBB1_SPU_GP, "UnderVoltage_7p2V_FALL_AWG", 1, 1, (sizeof(UnderVoltage_7p2V_FALL_AWG_Data)/sizeof(double)) , 0 );
	mcurun( UnderVoltage_7p2V_FALL_SEQ, MCU_NODIGITAL );	//run pattern		

	namearray( "VBB_UV_7p2_FALL" , NAMEARRAY_APU12ADC,		NC0_APU6_GP , 1 );									//initialize array for measuring Voltage on NC0

	blockread(VBB1_SPU_GP,sizeof(UnderVoltage_7p2V_FALL_AWG_Data)/sizeof(double));
	namearray( "VBB_7p2_FALL" , NAMEARRAY_SP100_VADC,	VBB1_SPU_GP , 1 );									//initialize array for measuring Voltage on VBB

	if(temperature != COLD)
	{
		whereat( "VBB_UV_7p2_FALL", 1, (sizeof(UnderVoltage_7p2V_FALL_AWG_Data)/sizeof(double)), UV_Fall_Thresh_7p2 );	//search apu for when the Voltage starts
		groupgetresults( result, NUM_SITES );													
	}
	else
	{
		whereat( "VBB_UV_7p2_FALL", 1, (sizeof(UnderVoltage_7p2V_FALL_AWG_Data)/sizeof(double)), UV_Fall_Thresh_7p2_Cold );	//search apu for when the Voltage starts
		groupgetresults( result, NUM_SITES );	
	}

	FOR_EACH_SITE( site )
	{
		accum[site].start = (int)result[site].value;
		accum[site].stop = (int)result[site].value;
	}
	groupsetaccumulator( accum, NUM_SITES );

	average( "VBB_7p2_FALL", USE_ACCUM, USE_ACCUM );
	groupgetresults( VBB_UV[2], NUM_SITES );

	msLogResultAll(DSIndex++, VBB_UV[2] );	//Undervoltage when Thresh is set to 7.2V

///////////////////////////////////////////////////////////////////////////////////////////////////////////
	if( dsc == AB || dsc == AC || dsc == AD || dsc == BA)
	{
		mcuconnect( MCU_CH0, "GROUP%d, GROUP%d", VBB1_SPU_GP, NC0_APU6_GP);

		apu12adcmode( NC0_APU6_GP, APU12_MV, 1 );					//NC0
		sp100adcmode( VBB1_SPU_GP, SP_MV_1X, SP_MI_OFF, 1 );		//VBB

		lwait(2 MSEC);

		sp100awgselect( VBB1_SPU_GP, "UnderVoltage_7p2V_RISE_AWG", 1, 1, (sizeof(UnderVoltage_7p2V_RISE_AWG_Data)/sizeof(double)) , 0 );
		mcurun( UnderVoltage_7p2V_RISE_SEQ, MCU_NODIGITAL );	//run pattern		

		namearray( "VBB_UV_7p2_RISE" , NAMEARRAY_APU12ADC,		NC0_APU6_GP , 1 );									//initialize array for measuring Voltage on NC0

		blockread(VBB1_SPU_GP,sizeof(UnderVoltage_7p2V_RISE_AWG_Data)/sizeof(double));
		namearray( "VBB_7p2_RISE" , NAMEARRAY_SP100_VADC,	VBB1_SPU_GP , 1 );										//initialize array for measuring Voltage on VBB

		whereat( "VBB_UV_7p2_RISE", 1, (sizeof(UnderVoltage_7p2V_RISE_AWG_Data)/sizeof(double)), UV_Rise_Thresh_7p2 );	//search apu for when the Voltage starts
		groupgetresults( result, NUM_SITES );													

		FOR_EACH_SITE( site )
		{
			accum[site].start = (int)result[site].value;
			accum[site].stop = (int)result[site].value;
		}
		groupsetaccumulator( accum, NUM_SITES );

		average( "VBB_7p2_RISE", USE_ACCUM, USE_ACCUM );
		groupgetresults( VBB_UV[3], NUM_SITES );

		msLogResultAll(DSIndex++, VBB_UV[3] );	//Undervoltage when Thresh is set to 7.2V

	//HYST
		FOR_EACH_SITE(site)
		{
			VBB_UV_Hyst[1][site] = 1000 * (abs(VBB_UV[2][site].value - VBB_UV[3][site].value)); //calculate hyst (Rise - Fall)
			msLogResult(site, DSIndex, VBB_UV_Hyst[1][site]);
		}
		DSIndex++;
		SetSubTestNumber(SubTestNmbr[DSIndex]);
	}
	else
	{
		DSIndex+=2;
		SetSubTestNumber(SubTestNmbr[DSIndex]);
	}


///////////////////////////////////////////////////////////////////////////////////////////////////////////
// Cleanup

	tmMap.ana_cfg.b.vbb_uv_sel = 0;						//Set Threshold to be 7.2V
	serial.write(tmMap.ana_cfg);

	tmMap.dft_ctrl0.b.nc0_dft_en = 0;
	serial.write(tmMap.dft_ctrl0); 

	tmMap.dft_dmux.b.dmux0_sel = 0;					//Mux out VBB_OV_Indicator
	serial.write(tmMap.dft_dmux);

	serial.run();

	apu12set(NC0_APU6_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI ); //Force current on NC0 to 0 to measure the voltage

	return SUCCESS;
}
int VREG_Undervoltage( int &DSIndex)
{
	ACCUMULATOR_STR accum[NUM_SITES];
	RESULTS_STR		result[NUM_SITES],
					VREG_UV[2][NUM_SITES],
					VREG_ILIM[2][NUM_SITES];
	double			VREG_Fall_Thresh = 1.8,
					VREG_Rise_Thresh = 0.1,
					VREG_UV_Hyst[NUM_SITES],
					VREG_ILIM_Hyst[NUM_SITES];							
	int				site;

	if( dsc == AB || dsc == AC || dsc == AD || dsc == BA)
	{

		sp100set(VBB1_SPU_GP, SP_FV, 12, SP_30V, SP_1A );								//set VBB to 12V
		lwait(15 MSEC);

		cbitclose(	CBIT_35_Connect_SPU_to_VREG); 										//connect SPU2GP to VREG
					//CBIT_16_Connect_APU_to_nFLT_and_disconnect_nFLTBUF);				//connect APU4GP to nFLT				

		serial.write(0x84, 0xFEED);
		serial.write(0x84, 0xDACE); 
		serial.run();

		serial.write(0x84, 0xFEED);
		serial.write(0x84, 0xDACE); 
		serial.run();

		serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
		serial.run();
		serial.dequeue(temp_read_result);

		tmMap.dft_ctrl0.b.nc0_dft_en = 1;
		serial.write(tmMap.dft_ctrl0); 

		tmMap.dft_dmux.b.dmux0_sel = 79;					//Mux out vio_ok_ai
		serial.write(tmMap.dft_dmux);

		serial.run();
		lwait(2 MSEC);

		mcuconnect( MCU_CH0, "GROUP%d, GROUP%d", VREF_APU0_GP, NC0_APU6_GP);

		apu12set(NC0_APU6_GP, APU12_FI, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI ); //Force current on NC0 to 0 to measure the voltage
		sp100set(VBB_VREG_SPU_GP, SP_FVAWG, 4.5, SP_10V, SP_200MA );						//Set VREG to 5.5V for the start of the AWG
		lwait(2 MSEC);

///////////////////////////////////////////////////////////////////////////////////////////////////////////
// FALL UV

		sp100awgselect( VBB_VREG_SPU_GP, "VREG_UnderVoltage_4p5V_AWG", 1, 1, (sizeof(VREG_UnderVoltage_4p5V_AWG_Data)/sizeof(double)) , 0 );

		mcuconnect( MCU_CH0, "GROUP%d, GROUP%d", NC0_APU6_GP, VBB_VREG_SPU_GP);

		apu12adcmode( NC0_APU6_GP, APU12_MV, 1 );						//NC0
		sp100adcmode( VBB_VREG_SPU_GP, SP_MV_1X, SP_MI_1X, 1 );			//VREG
		lwait(5 MSEC);

		mcurun( VREG_UnderVoltage_4p5V_SEQ, MCU_NODIGITAL );	//run pattern		

		namearray( "VREG_UV" , NAMEARRAY_APU12ADC,		NC0_APU6_GP , 1 );									//initialize array for measuring Voltage on nFLT

		blockread(VBB_VREG_SPU_GP,sizeof(VREG_UnderVoltage_4p5V_AWG_Data)/sizeof(double));
		namearray( "VREG_Voltage" , NAMEARRAY_SP100_VADC,	VBB_VREG_SPU_GP , 1 );							//initialize array for measuring Voltage on VBB
		namearray( "VREG_Current" , NAMEARRAY_SP100_IADC,	VBB_VREG_SPU_GP , 1 );							//initialize array for measuring Voltage on VBB

		whereat( "VREG_UV", 1, ((sizeof(VREG_UnderVoltage_4p5V_AWG_Data)/sizeof(double)) / 2 ), VREG_Fall_Thresh );	//search apu for when the Voltage starts
		groupgetresults( result, NUM_SITES );													

		FOR_EACH_SITE( site )
		{
			accum[site].start = (int)result[site].value;
			accum[site].stop = (int)result[site].value;
		}
		groupsetaccumulator( accum, NUM_SITES );

		average( "VREG_Voltage", USE_ACCUM, USE_ACCUM );
		groupgetresults( VREG_UV[0], NUM_SITES );

		msLogResultAll(DSIndex++, VREG_UV[0] );

///////////////////////////////////////////////////////////////////////////////////////////////////////////
//ILIM
		whereat( "VREG_UV", 1, ((sizeof(VREG_UnderVoltage_4p5V_AWG_Data)/sizeof(double)) / 2 ), VREG_Fall_Thresh );	//search apu for when the Voltage starts
		groupgetresults( result, NUM_SITES );													

		FOR_EACH_SITE( site )
		{
			accum[site].start = (int)result[site].value;
			accum[site].stop = (int)result[site].value;
		}
		groupsetaccumulator( accum, NUM_SITES );

		average( "VREG_Current", USE_ACCUM, USE_ACCUM );
		groupgetresults( VREG_ILIM[0], NUM_SITES );

		msLogResultAll(DSIndex++, VREG_ILIM[0] );
	}
	else
	{
		DSIndex+=1;
		SetSubTestNumber(SubTestNmbr[DSIndex]);
	}

	if( dsc == AB || dsc == AC || dsc == AD || dsc == BA)
	{
///////////////////////////////////////////////////////////////////////////////////////////////////////////
// RISE

		whereat( "VREG_UV", ((sizeof(VREG_UnderVoltage_4p5V_AWG_Data)/sizeof(double)) / 2 ), (sizeof(VREG_UnderVoltage_4p5V_AWG_Data)/sizeof(double)), VREG_Rise_Thresh );	//search apu for when the Voltage starts
		groupgetresults( result, NUM_SITES );													

		FOR_EACH_SITE( site )
		{
			accum[site].start = (int)result[site].value;
			accum[site].stop = (int)result[site].value;
		}
		groupsetaccumulator( accum, NUM_SITES );

		average( "VREG_Voltage", USE_ACCUM, USE_ACCUM );
		groupgetresults( VREG_UV[1], NUM_SITES );

		msLogResultAll(DSIndex++, VREG_UV[1] );	//

///////////////////////////////////////////////////////////////////////////////////////////////////////////
//ILIM

		whereat( "VREG_UV", ((sizeof(VREG_UnderVoltage_AWG_Data)/sizeof(double)) / 2 ), (sizeof(VREG_UnderVoltage_4p5V_AWG_Data )/sizeof(double)), VREG_Rise_Thresh );	//search apu for when the Voltage starts
		groupgetresults( result, NUM_SITES );		

		FOR_EACH_SITE( site )
		{
			accum[site].start = (int)result[site].value;
			accum[site].stop = (int)result[site].value;
		}
		groupsetaccumulator( accum, NUM_SITES );

		average( "VREG_Current", USE_ACCUM, USE_ACCUM );
		groupgetresults( VREG_ILIM[1], NUM_SITES );

		msLogResultAll(DSIndex++, VREG_ILIM[1] );	//

///////////////////////////////////////////////////////////////////////////////////////////////////////////
//HYST
		FOR_EACH_SITE(site)
		{
			VREG_UV_Hyst[site] = 1000 * (abs(VREG_UV[1][site].value - VREG_UV[0][site].value)); //calculate hyst (Rise - Fall)
			VREG_ILIM_Hyst[site] = abs(VREG_ILIM[1][site].value - VREG_ILIM[0][site].value); //calculate hyst (Rise - Fall)
			msLogResult(site, DSIndex, VREG_UV_Hyst[site]);
			msLogResult(site, DSIndex+1, VREG_ILIM_Hyst[site]);
		}
		DSIndex+=2;
		SetSubTestNumber(SubTestNmbr[DSIndex]);

		serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
		serial.run();
		serial.dequeue(temp_read_result);

	}
	else
	{
		DSIndex+=5;
		SetSubTestNumber(SubTestNmbr[DSIndex]);
	}
//Cleanup

	sp100set(VBB_VREG_SPU_GP, SP_OFF, 0.0, SP_10V, SP_20MA );						//Turn off VREG
	apu12set(NC0_APU6_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );	//Turn off nFLT

	cbitopen(	CBIT_35_Connect_SPU_to_VREG, 										//connect SPU2GP to VREG
				CBIT_16_Connect_APU_to_nFLT_and_disconnect_nFLTBUF);				//connect APU4GP to nFLT				


	return SUCCESS;
}
int VREF_Undervoltage( int &DSIndex)
{
	ACCUMULATOR_STR accum[NUM_SITES];
	RESULTS_STR		result[NUM_SITES],
					VREF_UV[2][NUM_SITES];						
	double			VREF_Fall_Thresh = 1.5,
					VREF_UV_Hyst[NUM_SITES],
					VBB_VREF_RISE_Thresh = 3.0; //Check when VBB = 3mA
	int				site;
	if( dsc == AB || dsc == AC || dsc == AD || dsc == BA)
	{
///////////////////////////////////////////////////////////////////////////////////////////////////////////
//Fall
		sp100set(VBB1_SPU_GP, SP_FV, 12, SP_30V, SP_100MA );								//set VBB to 12V
		lwait(15 MSEC);			

		serial.write(0x84, 0xFEED);
		serial.write(0x84, 0xDACE); 
		serial.run();

		serial.write(0x84, 0xFEED);
		serial.write(0x84, 0xDACE); 
		serial.run();

		serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
		serial.run();
		serial.dequeue(temp_read_result);

		tmMap.dft_ctrl0.b.nc0_dft_en = 1;
		serial.write(tmMap.dft_ctrl0); 

		tmMap.dft_dmux.b.dmux0_sel = 84;					//Mux out v1p8dok_ai	`
		serial.write(tmMap.dft_dmux);

		serial.run();
		lwait(2 MSEC);

		//tmMap.dft_ctrl0.b.nc0_dft_en = 1;
		//serial.write(tmMap.dft_ctrl0); 

		//tmMap.ana_test0.b.vreg1p8d_zo = 1;
		//tmMap.ana_test0.b.ldo_low = 1;
		//serial.write(tmMap.ana_test0);

		//tmMap.dft_dmux.b.dmux0_sel = 84;					//Mux out v1p8d_ok_ai
		//serial.write(tmMap.dft_dmux);

		mcuconnect( MCU_CH0, "GROUP%d, GROUP%d", VREF_APU0_GP, NC0_APU6_GP);

		apu12set(NC0_APU6_GP, APU12_FI, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );						//Force current on NC0 to 0 to measure the voltage
		apu12set(VREF_APU0_GP, APU12_FIAWG, 0.0, APU12_3p6V, APU12_200MA, APU12_PIN_TO_VI );					//Set VREF to 1.7V for the start of the AWG			
		lwait(1 MSEC);

		apu12awgselect( VREF_APU0_GP, "VREF_UnderVoltage_AWG", 1, (sizeof(VREF_UnderVoltage_AWG_Data)/sizeof(double)), 0 );

		apu12adcmode( VREF_APU0_GP, APU12_MV, 1 );															//VREF
		apu12adcmode( NC0_APU6_GP, APU12_MV, 1 );

		lwait(2 MSEC);

		mcurun( VREF_UnderVoltage_SEQ, MCU_NODIGITAL );	//run pattern		

		namearray( "VREF_UV" ,		NAMEARRAY_APU12ADC,		NC0_APU6_GP , 1 );									//initialize array for measuring Voltage on NC0
		namearray( "VREF_Thresh" ,	NAMEARRAY_APU12ADC,		VREF_APU0_GP , 1 );									//initialize array for measuring Voltage on NC0

		whereat( "VREF_UV", 1, (sizeof(VREF_UnderVoltage_AWG_Data)/sizeof(double)), VREF_Fall_Thresh );		//search apu for when the Voltage starts
		groupgetresults( result, NUM_SITES );													

		FOR_EACH_SITE( site )
		{
			accum[site].start = (int)result[site].value;
			accum[site].stop = (int)result[site].value;
		}
		groupsetaccumulator( accum, NUM_SITES );

		average( "VREF_Thresh", USE_ACCUM, USE_ACCUM );
		groupgetresults( VREF_UV[0], NUM_SITES );

		msLogResultAll(DSIndex++, VREF_UV[0] );
///////////////////////////////////////////////////////////////////////////////////////////////////////////
//Rise

		mcumode(MCU_CH0,MCU_CLK,2000,MCU_CLKA,MCU_TRIGNORMAL,0);

		mcuconnect( MCU_CH0, "GROUP%d, GROUP%d", VREF_APU0_GP, VBB1_SPU_GP);

		dpinforce( "MOSI", "0", DIG_HI_1p8, DIG_LO , MS_ALL );	// Was 1/0/1/0

		Ramp_Powerdown_30V();
		sp100set(VBB1_SPU_GP, SP_FVAWG, 0, SP_30V, SP_100MA );													//set VBB to 12V
		apu12set(VREF_APU0_GP, APU12_FV, 1.5, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );						//Set VREF to 1.7V for the start of the AWG			
		apu12set(NC0_APU6_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );	
		lwait(20 MSEC);			

		apu12adcmode( VREF_APU0_GP, APU12_MV, 1 );						//VREF
		sp100adcmode( VBB1_SPU_GP, SP_MV_1X, SP_MI_1X, 1 );				//VBB

		sp100awgselect( VBB1_SPU_GP, "VREF_UnderVoltage_RISE_AWG", 1, 1, (sizeof(VREF_UnderVoltage_RISE_AWG_Data)/sizeof(double)) , 0 );

		mcurun( VREF_UnderVoltage_RISE_SEQ, MCU_NODIGITAL );	//run pattern		
		dpinforce( "MOSI", "-", DIG_HI_1p8, DIG_LO , MS_ALL );	// Was 1/0/1/0
		lwait(1 MSEC);

		lwait(2 MSEC);

		apu12set(VREF_APU0_GP, APU12_OFF, 1.5, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );

		namearray( "VREF_UV_Voltage" , NAMEARRAY_APU12ADC,		VREF_APU0_GP , 1 );									//initialize array for measuring Voltage on VREF

		blockread( VBB1_SPU_GP,sizeof( VREF_UnderVoltage_RISE_AWG_Data )/sizeof(double));
		namearray( "VBB_Voltage" , NAMEARRAY_SP100_VADC,	VBB1_SPU_GP , 1 );									//initialize array for measuring Voltage on VBB
		namearray( "VBB_Current" , NAMEARRAY_SP100_IADC,	VBB1_SPU_GP , 1 );									//initialize array for measuring Voltage on VBB

		whereat( "VBB_Current", 1, (sizeof(VREF_UnderVoltage_RISE_AWG_Data)/sizeof(double)), VBB_VREF_RISE_Thresh );		//search apu for when the Voltage starts
		groupgetresults( result, NUM_SITES );													

		FOR_EACH_SITE( site )
		{
			accum[site].start = (int)result[site].value;
			accum[site].stop = (int)result[site].value;
		}
		groupsetaccumulator( accum, NUM_SITES );

		average( "VREF_UV_Voltage", USE_ACCUM, USE_ACCUM );
		groupgetresults( VREF_UV[1], NUM_SITES );

		msLogResultAll(DSIndex++, VREF_UV[1] );

		mcumode(MCU_CH0,MCU_CLK,500,MCU_CLKA,MCU_TRIGNORMAL,0);

		FOR_EACH_SITE(site)
		{
			VREF_UV_Hyst[site] = 1000 * (abs(VREF_UV[1][site].value - VREF_UV[0][site].value)); //calculate hyst (Rise - Fall)
			msLogResult(site, DSIndex, VREF_UV_Hyst[site]);
		}
		DSIndex+=1;
		SetSubTestNumber(SubTestNmbr[DSIndex]);

		//cleanup
		apu12set(VREF_APU0_GP, APU12_OFF, 0.0, APU12_3p6V, APU12_200MA, APU12_PIN_TO_VI );						//Set VREF to 1.7V for the start of the AWG			
		sp100adcmode( VBB1_SPU_GP, SP_MV_1X, SP_MI_OFF, 1 );													//VREG
	}
	else
	{
		DSIndex+=3;
		SetSubTestNumber(SubTestNmbr[DSIndex]);
	}

	return SUCCESS;
}
int Bootstrap_Undervoltage( int &DSIndex)
{
	ACCUMULATOR_STR accum[NUM_SITES];
	RESULTS_STR		result[NUM_SITES],
					Bootstrap_UV_Rise[3][NUM_SITES],
					Bootstrap_UV_Fall[3][NUM_SITES],
					Bootstrap_UV_Hyst[3][NUM_SITES];							
	double			Boot_Thresh_Fall = 1.8,
					Boot_Thresh_Rise = 0.1;							
	int				site;

	Ramp_Powerdown_30V();
	sp100set(VBB1_SPU_GP, SP_FV, 12, SP_100V, SP_100MA );								//set VBB to 12V
	lwait(15 MSEC);

	lwait(20 MSEC);
	serial.write(0x84, 0xFEED);
	serial.write(0x84, 0xDACE); 
	serial.run();
	lwait(1 MSEC);

	serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
	serial.run();
	serial.dequeue(temp_read_result);

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//OUTA

		tmMap.dft_ctrl0.b.nc0_dft_en = 1;
		serial.write(tmMap.dft_ctrl0); 

		tmMap.dft_dmux.b.dmux0_sel = 87;					//Mux out vboot_a_ok_ai
		serial.write(tmMap.dft_dmux);

		serial.run();
		lwait(2 MSEC);

		cbitclose(	CBIT_8_Disconnect_OUTX_from_buffers_to_use_other_resources,		//connect OUTX to LS_SPU3GP
					CBIT_9_SPU_to_CA,												//connect HS_SPU3GP to CA
					CBIT_48_Connect_APU_To_OP_AMP_Loop_And_connect_SPU_to_OUTA);	//connect LS_SPU3GP to OUTA

		gprclosek(	GPK26_SPUL3_31_to_GND_or_DIF, 									//disconnect SPU3LS from ground
					GPK32_SPUL11_39_to_GND_or_DIF );

		sp100set(CX_LSS_VBB2_OUTX_SPU_GP, SP_FVAWG, 3.6, SP_10V, SP_20MA );				//set CA to 3.6V
		apu12set(NC0_APU6_GP, APU12_FI, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );	//Force current on NC0 to 0 to measure the voltage
		lwait(5 MSEC);

		mcuconnect( MCU_CH0, "GROUP%d, GROUP%d", CX_LSS_VBB2_OUTX_SPU_GP, NC0_APU6_GP);

		apu12adcmode( NC0_APU6_GP, APU12_MV, 1 );								//NC0
		sp100adcmode( CX_LSS_VBB2_OUTX_SPU_GP, SP_MV_1X, SP_MI_OFF, 1 );		//CA

		lwait(5 MSEC);

		sp100awgselect( CX_LSS_VBB2_OUTX_SPU_GP, "Bootstrap_UnderVoltage_AWG", 1, 1, (sizeof(Bootstrap_UnderVoltage_AWG_Data)/sizeof(double)) , 0 );

		mcurun( Bootstrap_UnderVoltage_SEQ, MCU_NODIGITAL );	//run pattern		

		namearray( "CA_UV" , NAMEARRAY_APU12ADC,		NC0_APU6_GP , 1 );									//initialize array for measuring Voltage on NC0

		blockread(CX_LSS_VBB2_OUTX_SPU_GP ,sizeof(Bootstrap_UnderVoltage_AWG_Data)/sizeof(double));
		namearray( "CA_Thresh" , NAMEARRAY_SP100_VADC,	CX_LSS_VBB2_OUTX_SPU_GP , 1 );						//initialize array for measuring Voltage on CA

		whereat( "CA_UV", 1, (sizeof(Bootstrap_UnderVoltage_AWG_Data)/sizeof(double))/2, Boot_Thresh_Fall );		//search apu for when the Voltage starts
		groupgetresults( result, NUM_SITES );													

		FOR_EACH_SITE( site )
		{
			accum[site].start = (int)result[site].value;
			accum[site].stop = (int)result[site].value;
		}
		groupsetaccumulator( accum, NUM_SITES );

		average( "CA_Thresh", USE_ACCUM, USE_ACCUM );
		groupgetresults( Bootstrap_UV_Fall[0], NUM_SITES );

		if(Bootstrap_UV_Fall[0][0].value < 3)
			lwait(1);

		whereat( "CA_UV", (sizeof(Bootstrap_UnderVoltage_AWG_Data)/sizeof(double))/2, (sizeof(Bootstrap_UnderVoltage_AWG_Data)/sizeof(double)), Boot_Thresh_Rise );		//search apu for when the Voltage starts
		groupgetresults( result, NUM_SITES );													

		FOR_EACH_SITE( site )
		{
			accum[site].start = (int)result[site].value;
			accum[site].stop = (int)result[site].value;
		}
		groupsetaccumulator( accum, NUM_SITES );

		average( "CA_Thresh", USE_ACCUM, USE_ACCUM );
		groupgetresults( Bootstrap_UV_Rise[0], NUM_SITES );

	msLogResultAll(DSIndex++, Bootstrap_UV_Rise[0] );	//Undervoltage Thresh CA Rise
	msLogResultAll(DSIndex++, Bootstrap_UV_Fall[0] );	//Undervoltage Thresh CA Fall

	FOR_EACH_SITE( site )
	{
		Bootstrap_UV_Hyst[0][site].value = 1000 * (Bootstrap_UV_Rise[0][site].value - Bootstrap_UV_Fall[0][site].value); //calculate hyst (Rise - Fall)

		msLogResult(site, DSIndex, Bootstrap_UV_Hyst[0][site].value);
	}	

	sp100set(CX_LSS_VBB2_OUTX_SPU_GP, SP_OFF, 0.0, SP_10V, SP_20MA );				//Turn off CA
	lwait(1 MSEC);

	DSIndex++;
	SetSubTestNumber( SubTestNmbr[DSIndex] );

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// OUTB

	cbitopen(	CBIT_9_SPU_to_CA,												//connect HS_SPU3GP to CA
				CBIT_48_Connect_APU_To_OP_AMP_Loop_And_connect_SPU_to_OUTA);	//connect LS_SPU3GP to OUTA

	cbitclose(	CBIT_10_SPU_to_CB,												//connect HS_SPU3GP to CB
				CBIT_13_Connect_SPULS_to_OUTB_Need_to_close_cbit_8_first);		//connect LS_SPU3GP to OUTB

	lwait(10 MSEC);
	serial.write(0x84, 0xFEED);
	serial.write(0x84, 0xDACE); 
	serial.run();

	tmMap.dft_ctrl0.b.nc0_dft_en = 1;
	serial.write(tmMap.dft_ctrl0); 

	tmMap.dft_dmux.b.dmux0_sel = 86;					//Mux out vboot_b_ok_ai
	serial.write(tmMap.dft_dmux);

	serial.run();
	lwait(2 MSEC);


	sp100set(CX_LSS_VBB2_OUTX_SPU_GP, SP_FVAWG, 3.6, SP_10V, SP_20MA );				//set CB to 3.6V
	apu12set(NC0_APU6_GP, APU12_FI, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );	//Force current on NC0 to 0 to measure the voltage

	mcuconnect( MCU_CH0, "GROUP%d, GROUP%d", CX_LSS_VBB2_OUTX_SPU_GP, NC0_APU6_GP);

	apu12adcmode( NC0_APU6_GP, APU12_MV, 1 );								//NC0
	sp100adcmode( CX_LSS_VBB2_OUTX_SPU_GP, SP_MV_1X, SP_MI_OFF, 1 );		//CB

	lwait(2 MSEC);

	sp100awgselect( CX_LSS_VBB2_OUTX_SPU_GP, "Bootstrap_UnderVoltage_AWG", 1, 1, (sizeof(Bootstrap_UnderVoltage_AWG_Data)/sizeof(double)) , 0 );

	mcurun( Bootstrap_UnderVoltage_SEQ, MCU_NODIGITAL );	//run pattern		

	namearray( "CB_UV" , NAMEARRAY_APU12ADC,		NC0_APU6_GP , 1 );									//initialize array for measuring Voltage on NC0

	blockread(CX_LSS_VBB2_OUTX_SPU_GP,sizeof(Bootstrap_UnderVoltage_AWG_Data)/sizeof(double));
	namearray( "CB_Thresh" , NAMEARRAY_SP100_VADC,	CX_LSS_VBB2_OUTX_SPU_GP , 1 );								//initialize array for measuring Voltage on CB

	whereat( "CB_UV", 1, (sizeof(Bootstrap_UnderVoltage_AWG_Data)/sizeof(double))/2, Boot_Thresh_Fall );		//search apu for when the Voltage starts
	groupgetresults( result, NUM_SITES );													

	FOR_EACH_SITE( site )
	{
		accum[site].start = (int)result[site].value;
		accum[site].stop = (int)result[site].value;
	}
	groupsetaccumulator( accum, NUM_SITES );

	average( "CB_Thresh", USE_ACCUM, USE_ACCUM );
	groupgetresults( Bootstrap_UV_Fall[1], NUM_SITES );

	whereat( "CB_UV", (sizeof(Bootstrap_UnderVoltage_AWG_Data)/sizeof(double))/2, (sizeof(Bootstrap_UnderVoltage_AWG_Data)/sizeof(double)), Boot_Thresh_Rise );		//search apu for when the Voltage starts
	groupgetresults( result, NUM_SITES );													

	FOR_EACH_SITE( site )
	{
		accum[site].start = (int)result[site].value;
		accum[site].stop = (int)result[site].value;
	}
	groupsetaccumulator( accum, NUM_SITES );

	average( "CB_Thresh", USE_ACCUM, USE_ACCUM );
	groupgetresults( Bootstrap_UV_Rise[1], NUM_SITES );

	msLogResultAll(DSIndex++, Bootstrap_UV_Rise[1] );	//Undervoltage Thresh CB Rise
	msLogResultAll(DSIndex++, Bootstrap_UV_Fall[1] );	//Undervoltage Thresh CB Fall

	FOR_EACH_SITE( site )
	{
		Bootstrap_UV_Hyst[1][site].value = 1000 * (Bootstrap_UV_Rise[1][site].value - Bootstrap_UV_Fall[1][site].value); //calculate hyst (Rise - Fall)

		msLogResult(site, DSIndex, Bootstrap_UV_Hyst[1][site].value);
	}	

	DSIndex++;
	SetSubTestNumber( SubTestNmbr[DSIndex] );

	sp100set(CX_LSS_VBB2_OUTX_SPU_GP, SP_OFF, 0.0, SP_10V, SP_20MA );				//Turn off CB
	lwait(1 MSEC);

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// OUTC

	cbitopen(	CBIT_10_SPU_to_CB,												//connect HS_SPU3GP to CB
				CBIT_13_Connect_SPULS_to_OUTB_Need_to_close_cbit_8_first);		//connect LS_SPU3GP to OUTB

	cbitclose(	CBIT_11_SPU_to_CC,												//connect HS_SPU3GP to CC
				CBIT_14_Connect_SPULS_to_OUTC_Need_to_close_cbit_8_first);		//connect LS_SPU3GP to OUTC

	tmMap.dft_dmux.b.dmux0_sel = 85;					//Mux out vboot_c_ok_ai
	serial.write(tmMap.dft_dmux);

	serial.run();
	lwait(2 MSEC);


	sp100set(CX_LSS_VBB2_OUTX_SPU_GP, SP_FVAWG, 3.6, SP_10V, SP_20MA );				//set CC to 3.6V
	apu12set(NC0_APU6_GP, APU12_FI, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );	//Force current on NC0 to 0 to measure the voltage

	mcuconnect( MCU_CH0, "GROUP%d, GROUP%d", CX_LSS_VBB2_OUTX_SPU_GP, NC0_APU6_GP);

	apu12adcmode( NC0_APU6_GP, APU12_MV, 1 );								//NC0
	sp100adcmode( CX_LSS_VBB2_OUTX_SPU_GP, SP_MV_1X, SP_MI_OFF, 1 );		//CC

	lwait(2 MSEC);

	sp100awgselect( CX_LSS_VBB2_OUTX_SPU_GP, "Bootstrap_UnderVoltage_AWG", 1, 1, (sizeof(Bootstrap_UnderVoltage_AWG_Data)/sizeof(double)) , 0 );

	mcurun( Bootstrap_UnderVoltage_SEQ, MCU_NODIGITAL );	//run pattern		

	namearray( "CC_UV" , NAMEARRAY_APU12ADC,		NC0_APU6_GP , 1 );									//initialize array for measuring Voltage on NC0

	blockread(CX_LSS_VBB2_OUTX_SPU_GP,sizeof(Bootstrap_UnderVoltage_AWG_Data)/sizeof(double));
	namearray( "CC_Thresh" , NAMEARRAY_SP100_VADC,	CX_LSS_VBB2_OUTX_SPU_GP , 1 );						//initialize array for measuring Voltage on CC

	whereat( "CC_UV", 1, (sizeof(Bootstrap_UnderVoltage_AWG_Data)/sizeof(double))/2, Boot_Thresh_Fall );		//search apu for when the Voltage starts
	groupgetresults( result, NUM_SITES );													

	FOR_EACH_SITE( site )
	{
		accum[site].start = (int)result[site].value;
		accum[site].stop = (int)result[site].value;
	}
	groupsetaccumulator( accum, NUM_SITES );

	average( "CC_Thresh", USE_ACCUM, USE_ACCUM );
	groupgetresults( Bootstrap_UV_Fall[2], NUM_SITES );

	whereat( "CC_UV", (sizeof(Bootstrap_UnderVoltage_AWG_Data)/sizeof(double))/2, (sizeof(Bootstrap_UnderVoltage_AWG_Data)/sizeof(double)), Boot_Thresh_Rise );		//search apu for when the Voltage starts
	groupgetresults( result, NUM_SITES );													

	FOR_EACH_SITE( site )
	{
		accum[site].start = (int)result[site].value;
		accum[site].stop = (int)result[site].value;
	}
	groupsetaccumulator( accum, NUM_SITES );

	average( "CC_Thresh", USE_ACCUM, USE_ACCUM );
	groupgetresults( Bootstrap_UV_Rise[2], NUM_SITES );

	msLogResultAll(DSIndex++, Bootstrap_UV_Rise[2] );	//Undervoltage Thresh CC Rise
	msLogResultAll(DSIndex++, Bootstrap_UV_Fall[2] );	//Undervoltage Thresh CC Fall

	FOR_EACH_SITE( site )
	{
		Bootstrap_UV_Hyst[2][site].value = 1000 * (Bootstrap_UV_Rise[2][site].value - Bootstrap_UV_Fall[2][site].value); //calculate hyst (Rise - Fall)

		msLogResult(site, DSIndex, Bootstrap_UV_Hyst[2][site].value);
	}	

	DSIndex++;
	SetSubTestNumber( SubTestNmbr[DSIndex] );

	sp100set(CX_LSS_VBB2_OUTX_SPU_GP, SP_OFF, 0.0, SP_10V, SP_20MA );				//Turn off CB



////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//cleanup

	apu12set(NC0_APU6_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );	//Force current on NC0 to 0 to measure the voltage

	tmMap.dft_ctrl0.b.nc0_dft_en = 0;
	serial.write(tmMap.dft_ctrl0); 

	tmMap.dft_dmux.b.dmux0_sel = 0;					//Mux out vboot_a_ok_ai
	serial.write(tmMap.dft_dmux);

	serial.run();
	lwait(2 MSEC);

	gpropenk(	GPK26_SPUL3_31_to_GND_or_DIF,								//connects SPU3LS from ground
				GPK32_SPUL11_39_to_GND_or_DIF );

	cbitopen(	CBIT_8_Disconnect_OUTX_from_buffers_to_use_other_resources,	//disconnect OUTX from LS_SPU3GP
				CBIT_9_SPU_to_CA,											//disconnect HS_SPU3GP from CA
				CBIT_10_SPU_to_CB,											//disconnect HS_SPU3GP from CB
				CBIT_11_SPU_to_CC,											//disconnect HS_SPU3GP from CC
				CBIT_48_Connect_APU_To_OP_AMP_Loop_And_connect_SPU_to_OUTA,	//disconnect LS_SPU3GP from OUTA
				CBIT_13_Connect_SPULS_to_OUTB_Need_to_close_cbit_8_first,	//disconnect LS_SPU3GP from OUTB
				CBIT_14_Connect_SPULS_to_OUTC_Need_to_close_cbit_8_first);	//disconnect LS_SPU3GP from OUTC

	return SUCCESS;
}
int PLL_3p3V( int &DSIndex)
{
	ACCUMULATOR_STR accum[NUM_SITES];
	RESULTS_STR		result[NUM_SITES],
					V3P3PLL_UV[2][NUM_SITES],
					V3P3A_UV[2][NUM_SITES];

									  //0,8,16,24	1,9,17,25	2,10,18,26	3,11,19,27	4,12,20,28	5,13,21,29	6,14,22,30	7,15,23,31
	unsigned long NVM_REG_Writes[32] = {0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
										0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x10000000, 0x00000000, 0x00000000, 0x00000000, // Setting uvsDisable to 1 to disable UV Shutdown
										0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
										0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000};


	double			V3P3A_Fall_Thresh = 1.4,
					V3P3PLL_Fall_Thresh = 1.5;

	int				site;

	if(0)
	{
		//step 1
		sp100set(VBB1_SPU_GP, SP_FVAWG, 6, SP_10V, SP_200MA );								//set VBB to 12V
		lwait(20 MSEC);

		serial.write(0x84, 0xFEED);
		serial.write(0x84, 0xDACE); 
		serial.run();

		//step 2
		tmMap.ana_test0.b.amux_en = 1;			//Enable analog mux 0 - nFLT 
		serial.write(tmMap.ana_test0);
		serial.run();

		//step 3
		tmMap.ana_test1.b.asel_v3p3 = 7;		//Mux V3p3A onto NC0
		serial.write(tmMap.ana_test1);
		serial.run();		

		//step 4
		tmMap.dft_ctrl0.b.nc1_dft_en = 1;		//Enable DFT on NC1
		serial.write(tmMap.dft_ctrl0);
		serial.run();	

		//step 5
		tmMap.dft_dmux.b.dmux1_sel = 76;		//Select vana_ok_ai
		serial.write(tmMap.dft_dmux);
		serial.run();

		//step 6
		tmMap.ana_test3.b.mosi_tm_en = 1;		//Enable test on MOSI pin to avoid POR if VBB falls
		serial.write(tmMap.ana_test3);
		serial.run();

		cbitclose(	CBIT_26_Connect_APU_to_MOSI_and_disconnect_DPIN );
		lwait(3 MSEC);
		apu12set(	MOSI_OUTA_APU10_GP, APU12_FV, 8.5, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );				//set MOSI to 8.5V 

		sp100adcmode( VBB1_SPU_GP, SP_MV_1X, SP_MI_1X, 1 );				//VBB

		sp100awgselect( VBB1_SPU_GP, "V3p3_UV_VBB_RAMP_NEW_AWG", 1, 1, (sizeof(V3p3_UV_VBB_RAMP_NEW_AWG_Data)/sizeof(double)) , 0 );

		mcurun( V3p3_UV_VBB_RAMP_NEW_SEQ, MCU_NODIGITAL );	//run pattern		
		lwait(1);

	}

	if(0)//if(dsc == AB || dsc == AC || dsc == AD) //Don't have needed test modes on AA
	{
		//step 1
		sp100set(VBB1_SPU_GP, SP_FVAWG, 6, SP_10V, SP_200MA );								//set VBB to 12V
		lwait(20 MSEC);

		//step 2
		serial.write(0x84, 0xFEED);
		serial.write(0x84, 0xDACE); 
		serial.run();

		serial.read(tmMap.hw_password_status);												//2-in Test Mode, 1-in User Mode, 0-in Application Mode
		serial.run();
		serial.dequeue(temp_read_result);

		Write_NVM_Registers(NVM_REG_Writes);											//Change device to analog mode

		sp100set(VBB1_SPU_GP, SP_FVAWG, 0, SP_10V, SP_200MA );								//Power down VBB
		lwait(5 MSEC);
		sp100set(VBB1_SPU_GP, SP_FVAWG, 6, SP_10V, SP_200MA );								//Power up VBB so that the NVM registers take effect
		lwait(20 MSEC);

		//step 2
		serial.write(0x84, 0xFEED);
		serial.write(0x84, 0xDACE); 
		serial.run();

		serial.read(tmMap.hw_password_status);												//2-in Test Mode, 1-in User Mode, 0-in Application Mode
		serial.run();
		serial.dequeue(temp_read_result);

		//step 3
		tmMap.ana_test0.b.amux_en = 1;					//NC0
		serial.write(tmMap.ana_test0);
		serial.run();

		//This needs to be trimmed into the device and removed later
		////step 4
		//tmMap.nvm_cfg_12.b.uvsDisable = 1;
		//serial.write(tmMap.nvm_cfg_12);
		//serial.run();

		//step 5
		tmMap.ana_test1.b.asel_v3p3 = 1; //mux out V3p3/2 on NC0
		serial.write(tmMap.ana_test1);
		serial.run();

		//step 6
		tmMap.dft_ctrl0.b.nc1_dft_en = 1;				
		tmMap.dft_ctrl0.b.nc0_dft_en = 0;				
		serial.write(tmMap.dft_ctrl0); 
		serial.run();

		//step 7
		tmMap.dft_dmux.b.dmux1_sel = 76;				//vana_ok_ai on NC1
		serial.write(tmMap.dft_dmux);
		serial.run();

		//step 8
		tmMap.ana_test3.b.mosi_tm_en = 1;				//Set MOSI pin to be the power supply temporarilly so that we don't have a POR
		serial.write(tmMap.ana_test3);
		serial.run();

		cbitclose(	CBIT_26_Connect_APU_to_MOSI_and_disconnect_DPIN );
		apu12set(	MOSI_OUTA_APU10_GP, APU12_FV, 8.5, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );				//set MOSI to 8.5V 

		mcuconnect( MCU_CH0, "GROUP%d, GROUP%d, GROUP%d", NC0_APU6_GP, NC1_APU7_GP, VBB1_SPU_GP);				//Connect NC0, NC1 and VBB to CLK

//		apu12set(NC1_APU7_GP, APU12_FI, 0.0, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );	
		apu12set(NC1_APU7_GP, APU12_FI, -2.0, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );	
//		apu12set(NC0_APU6_GP, APU12_FV, 0.0, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );	
		lwait(20 MSEC);			

		apu12adcmode( NC1_APU7_GP, APU12_MV, 1 );						//NC1
		sp100adcmode( VBB1_SPU_GP, SP_MV_1X, SP_MI_1X, 1 );				//VBB

		sp100awgselect( VBB1_SPU_GP, "V3p3_UV_VBB_RAMP_AWG", 1, 1, (sizeof(V3p3_UV_VBB_RAMP_AWG_Data)/sizeof(double)) , 0 );

		mcurun( V3p3_UV_VBB_RAMP_SEQ, MCU_NODIGITAL );	//run pattern		

		namearray( "Vana_ok_ai" , NAMEARRAY_APU12ADC,		NC1_APU7_GP , 1 );							//initialize array for measuring Voltage on NC1
//		namearray( "V3p3_NC0"	, NAMEARRAY_APU12ADC,		NC0_APU6_GP , 1 );							//initialize array for measuring Voltage on NC0

		blockread(VBB1_SPU_GP,sizeof(V3p3_UV_VBB_RAMP_AWG_Data)/sizeof(double));
		namearray( "VBB_V3p3_Fall" , NAMEARRAY_SP100_VADC,	VBB1_SPU_GP , 1 );					//initialize array for measuring Voltage on VBB

		whereat( "Vana_ok_ai", 1, (sizeof(V3p3_UV_VBB_RAMP_AWG_Data)/sizeof(double)), V3P3A_Fall_Thresh );	//search apu for when the Voltage starts
		groupgetresults( result, NUM_SITES );													

		FOR_EACH_SITE( site )
		{
			accum[site].start = (int)result[site].value;
			accum[site].stop = (int)result[site].value;
		}
		groupsetaccumulator( accum, NUM_SITES );

		average( "VBB_V3p3_Fall", USE_ACCUM, USE_ACCUM );
		groupgetresults( V3P3PLL_UV[0], NUM_SITES );

		msLogResultAll(DSIndex++, V3P3PLL_UV[0] );	//V3.3 PLL

		sp100set(VBB1_SPU_GP, SP_FVAWG, 6, SP_10V, SP_200MA );								
		lwait(5 MSEC);

		apu12set(	MOSI_OUTA_APU10_GP, APU12_FV, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );				//set MOSI to 0V
		lwait( 2 MSEC);
		apu12set(	MOSI_OUTA_APU10_GP, APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
		apu12set(	NC1_APU7_GP, APU12_OFF, -2.0, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );	
		cbitopen(	CBIT_26_Connect_APU_to_MOSI_and_disconnect_DPIN );
		lwait(3 MSEC);

		serial.write(0x84, 0xFEED);
		serial.write(0x84, 0xDACE); 
		serial.run();

		serial.read(tmMap.hw_password_status);												//2-in Test Mode, 1-in User Mode, 0-in Application Mode
		serial.run();
		serial.dequeue(temp_read_result);

		Clear_NVM_Registers();											//Clear register writes


	}
	if(0)
	{
		average( "VBB_V3p3_Fall", USE_ACCUM, USE_ACCUM );
		groupgetresults( V3P3A_UV[0], NUM_SITES );

		whereat( "VBB_OV_28", (sizeof(V3p3_UV_VBB_RAMP_AWG_Data)/sizeof(double))/2, (sizeof(V3p3_UV_VBB_RAMP_AWG_Data)/sizeof(double)), V3P3A_Fall_Thresh );	//search apu for when the Voltage begins falling
		groupgetresults( result, NUM_SITES );	

//////////////////////////////////////////////////////////////////////////////////////////
// PLL_N = 0

		//step 1
		sp100set(VBB1_SPU_GP, SP_FVAWG, 6, SP_10V, SP_200MA );								//set VBB to 12V

		//step 2
		serial.write(0x84, 0xFEED);
		serial.write(0x84, 0xDACE); 
		serial.run();

		serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
		serial.run();
		serial.dequeue(temp_read_result);

		FOR_EACH_SITE(site)
			ms_trim_cfg0[site].b.pll_n = 0;	
		serial.write(ms_trim_cfg0);
		serial.run();

		//step 3
		tmMap.ana_test0.b.amux_en = 1;					//NC0
		serial.write(tmMap.ana_test0);
		serial.run();

		//step 4
		tmMap.nvm_cfg_12.b.uvsDisable = 1;
		serial.write(tmMap.nvm_cfg_12);
		serial.run();

		//step 5
		tmMap.ana_test1.b.asel_v3p3 = 1; //mux out V3p3/2 on NC0
		serial.write(tmMap.ana_test1);
		serial.run();

		//step 6
		tmMap.dft_ctrl0.b.nc1_dft_en = 1;				
		tmMap.dft_ctrl0.b.nc0_dft_en = 0;				
		serial.write(tmMap.dft_ctrl0); 
		serial.run();

		//step 7
		tmMap.dft_dmux.b.dmux1_sel = 76;				//vana_ok_ai on NC1
		serial.write(tmMap.dft_dmux);
		serial.run();

		mcuconnect( MCU_CH0, "GROUP%d, GROUP%d, GROUP%d", NC0_APU6_GP, NC1_APU7_GP, VBB1_SPU_GP);				//Connect NC0, NC1 and VBB to CLK

		apu12set(NC1_APU7_GP, APU12_FI, 0.0, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );						//Set VREF to 1.7V for the start of the AWG			
		apu12set(NC0_APU6_GP, APU12_FV, 0.0, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );	
		lwait(20 MSEC);			

		apu12adcmode( VREF_APU0_GP, APU12_MV, 1 );						//VREF
		sp100adcmode( VBB1_SPU_GP, SP_MV_1X, SP_MI_1X, 1 );				//VBB

		sp100awgselect( VBB1_SPU_GP, "V3p3_UV_VBB_RAMP_AWG", 1, 1, (sizeof(V3p3_UV_VBB_RAMP_AWG_Data)/sizeof(double)) , 0 );

		mcurun( V3p3_UV_VBB_RAMP_SEQ, MCU_NODIGITAL );	//run pattern		

		namearray( "Vana_ok_ai" , NAMEARRAY_APU12ADC,		NC1_APU7_GP , 1 );							//initialize array for measuring Voltage on NC1
		namearray( "V3p3_NC0"	, NAMEARRAY_APU12ADC,		NC0_APU6_GP , 1 );							//initialize array for measuring Voltage on NC0

		blockread(VBB1_SPU_GP,sizeof(V3p3_UV_VBB_RAMP_AWG_Data)/sizeof(double));
		namearray( "VBB_V3p3_Fall" , NAMEARRAY_SP100_VADC,	VBB1_SPU_GP , 1 );					//initialize array for measuring Voltage on VBB

		whereat( "Vana_ok_ai", 1, (sizeof(V3p3_UV_VBB_RAMP_AWG_Data)/sizeof(double)), V3P3A_Fall_Thresh );	//search apu for when the Voltage starts
		groupgetresults( result, NUM_SITES );													

		FOR_EACH_SITE( site )
		{
			accum[site].start = (int)result[site].value;
			accum[site].stop = (int)result[site].value;
		}
		groupsetaccumulator( accum, NUM_SITES );

		average( "VBB_V3p3_Fall", USE_ACCUM, USE_ACCUM );
		groupgetresults( V3P3A_UV[1], NUM_SITES );

		whereat( "VBB_OV_28", (sizeof(V3p3_UV_VBB_RAMP_AWG_Data)/sizeof(double))/2, (sizeof(V3p3_UV_VBB_RAMP_AWG_Data)/sizeof(double)), V3P3A_Fall_Thresh );	//search apu for when the Voltage begins falling
		groupgetresults( result, NUM_SITES );	

		//Cleanup

		sp100set(VBB1_SPU_GP, SP_FVAWG, 0, SP_10V, SP_200MA );								//set VBB to 12V
		lwait(5 MSEC);
		sp100set(VBB1_SPU_GP, SP_FVAWG, 6, SP_10V, SP_200MA );								//set VBB to 12V
		lwait(15 MSEC);

		serial.write(0x84, 0xFEED);
		serial.write(0x84, 0xDACE); 
		serial.run();

		Clear_NVM_Registers();


	}
	else
	{
		DSIndex+=6;
		SetSubTestNumber( SubTestNmbr[DSIndex] );
	}

	return SUCCESS;
}

int Enter_Testmode()
{
	sp100set(VBB1_SPU_GP, SP_FV, 12, SP_30V, SP_100MA );
	lwait(20 MSEC);
	serial.write(0x84, 0xFEED);
	serial.write(0x84, 0xDACE); 
	serial.run();

	if(0)
	{
		serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
		serial.run();
		serial.dequeue(temp_read_result);
	}
	return SUCCESS;
}
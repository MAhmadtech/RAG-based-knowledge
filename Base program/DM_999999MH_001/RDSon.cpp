#include	"includes.h"

enum Characterization
{
	Disable = 0,
	Enable,
};

int HS_Pullup_RDSON(			int &DSIndex, double VBB_Voltage[3],		double RDSON_SOURCE_ALL[NUM_SITES][9], Characterization enable_or_disable);
int LS_Pullup_RDSON(			int &DSIndex, double VBB_Voltage[3],		double RDSON_SOURCE_ALL[NUM_SITES][9], double RDSON_SINK_ALL[NUM_SITES][9], Characterization enable_or_disable);
// Test Function: RDSon
ETS_PRGFLOW_FUNC RDSon( int DSIndex, LPCTSTR TestLabel )
{
	CPP_TT_LOGGING(1, 1, DSIndex); // CPP_TT_LOGGING(subtest_code, overall_code, ds_index) See funtion for notes on operation. 

    //////////////////////////////////////
    // Update test numbering information
    SetTestNumber( TestNmbr[DSIndex] );
    SetSubTestNumber( SubTestNmbr[DSIndex] );

	int		site=0;
	double	VBB_Voltage[3]					=	{5.0, 12.0, 40.0},			//VBB voltages for each of the VREF tests
			RDSON_SOURCE_ALL[NUM_SITES][9],	
			RDSON_SINK_ALL[NUM_SITES][9];	

	test_block=RDSON_TESTS;


	cbitclose(	CBIT_7_GND_to_SENN_Need_to_close_CBIT_12_as_Well,
				CBIT_8_Disconnect_OUTX_from_buffers_to_use_other_resources,
				CBIT_12_Disconnect_SENP_and_SENN_from_DPINs_and_connect_to_other_resources,
				CBIT_17_Connect_25K_Resistor_to_1ROSC,
				CBIT_33_Connect_a_100Ohm_resistor_between_SENP_and_SENN,
				CBIT_34_Connect_APUs_to_CA_CB_and_CC );
				//CBIT_36_Connect_VBB1_to_22uF_Cap_Disconnect_VBB1_From_VBB2 );	//Connect 22uF cap to VBB
	gprclosek(	GPK7_Connect_SPU_to_VBB1,							//Connect SPU to VBB1
				GPK15_MPU88_90_HIGHSIDE_HCM13_5_LOWSIDE_HCM13_5,	//Connect the low side of the MPU to OUTX
				GPK17_MPU89_91_HIGHSIDE_HCM1_8_LOWSIDE_HCM1_8 );

	HS_Pullup_RDSON(	DSIndex, VBB_Voltage, RDSON_SOURCE_ALL, Disable ); // Enable 40V Characterization tests
	LS_Pullup_RDSON(	DSIndex, VBB_Voltage, RDSON_SOURCE_ALL, RDSON_SINK_ALL, Disable ); //include RDSON_SOURCE_ALL to calculate total RDSON
	//HS_Pullup_RDSON_SPU_TEST(DSIndex, VBB_Voltage, RDSON_SOURCE_ALL); // DO NOT RUN! This damaged a board! Intended to be the same thing using an SPU instead of an MPU

	hcmuxoff( MPUH_HCM12_GP, HCMxA_Relay, HCMUX_WAIT_OFF);	//Connect HS of MPU to VBB

	cbitopen(	CBIT_0_LSS1_and_LSS2_FTG,
				CBIT_7_GND_to_SENN_Need_to_close_CBIT_12_as_Well,
				CBIT_8_Disconnect_OUTX_from_buffers_to_use_other_resources,
				CBIT_12_Disconnect_SENP_and_SENN_from_DPINs_and_connect_to_other_resources,
				CBIT_17_Connect_25K_Resistor_to_1ROSC,
				CBIT_33_Connect_a_100Ohm_resistor_between_SENP_and_SENN,
				CBIT_34_Connect_APUs_to_CA_CB_and_CC );
				//CBIT_36_Connect_VBB1_to_22uF_Cap_Disconnect_VBB1_From_VBB2 );	//Connect 22uF cap to VBB
	gpropenk(	GPK7_Connect_SPU_to_VBB1,							//Disconnect SPU from VBB1
				GPK15_MPU88_90_HIGHSIDE_HCM13_5_LOWSIDE_HCM13_5,	//Disconnect the low side of the MPU from OUTX
				GPK17_MPU89_91_HIGHSIDE_HCM1_8_LOWSIDE_HCM1_8 );

	CPP_TT_LOGGING(1, 0, DSIndex); // CPP_TT_LOGGING(subtest_code, overall_code, ds_index) See funtion for notes on operation. 

    return( msSiteStat( MS_ALL ) ); // Return w/status
} // END_ETS_PRGFLOW_FUNC

int HS_Pullup_RDSON(int &DSIndex, double VBB_Voltage[3], double RDSON_SOURCE_ALL[NUM_SITES][9], Characterization enable_or_disable)
{

	RESULTS_STR RDSON_SOURCE_A[3][NUM_SITES],			//5V, 12V, 40V
				RDSON_SOURCE_B[3][NUM_SITES],			//5V, 12V, 40V
				RDSON_SOURCE_C[3][NUM_SITES],			//5V, 12V, 40V
				RDSON_SOURCE_A_Voltage[3][NUM_SITES],	//5V, 12V, 40V
				RDSON_SOURCE_B_Voltage[3][NUM_SITES],	//5V, 12V, 40V
				RDSON_SOURCE_C_Voltage[3][NUM_SITES];	//5V, 12V, 40V

	double		dUpperClamp = 6.0,	//
				dLowerClamp = -6.0; //

	int			site=0,
				num_cycles;

	dpinforce( "PWM", "0", DIG_HI_3, DIG_LO ); 
	dpinviset( "PWM", DPIN_LOAD, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on PWM (SCK) 
	dpinforce( "GPBUF", "0", DIG_HI_3, DIG_LO );
	dpinviset( "GPBUF", DPIN_LOAD, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on GPBUF (SDS)

	//cbitopen(	CBIT_53_Connect_QMS_to_VBB2_and_APU_to_OUTC,		//Connect Hi side of QMS to VBB
	//			CBIT_29_Connect_QMS_to_OUTA);						//Connect Lo side of QMS to OUTA

	if(enable_or_disable == Disable)
		num_cycles = 2;
	else
		num_cycles = 3;


	for(int i=0; i<num_cycles; i++)
	{
		if(i == 0) //VBB = 5V, CX = 10V
		{
			sp100set( VBB1_SPU_GP, SP_FV, VBB_Voltage[i], SP_10V, SP_2A ); //for VBB = 5V
			apu12set( CA_APU17_GP, APU12_FV, 10.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );				//set CA to 10V
			apu12set( CB_APU18_GP, APU12_FV, 10.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );				//set CB to 10V
			apu12set( CC_UNCONNECT_APU19_GP, APU12_FV, 10.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );		//set CC to 10V
			lwait(20 MSEC);
		}
		if(i == 1) //VBB = 12V, CX = 17V
		{
			sp100set( VBB1_SPU_GP, SP_FV, VBB_Voltage[i], SP_30V, SP_1A ); //for VBB = 12V
			apu12set( CA_APU17_GP, APU12_FV, 17.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );				//set CA to 10V
			apu12set( CB_APU18_GP, APU12_FV, 17.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );				//set CB to 10V
			apu12set( CC_UNCONNECT_APU19_GP, APU12_FV, 17.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );		//set CC to 10V
			lwait(20 MSEC);
		}
		if(i == 2) //VBB = 40V, CX = 45V
		{
			sp100set( VBB1_SPU_GP, SP_FV, VBB_Voltage[i], SP_100V, SP_500MA );								//for VBB = 40V
			apu12set( CA_APU17_GP, APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI ); 				//Turn off APU for CA
			apu12set( CB_APU18_GP, APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI ); 				//Turn off APU for CB
			apu12set( CC_UNCONNECT_APU19_GP, APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );	//Turn off APU for CC
			cbitopen( CBIT_34_Connect_APUs_to_CA_CB_and_CC);												//Disconnect APUs from CX
			cbitclose( CBIT_9_SPU_to_CA);																	//Connect SPU to CA
			sp100set( CX_LSS_VBB2_OUTX_SPU_GP, SP_FV, 45.0, SP_100V, SP_500MA );							//for CA = 45V
			lwait(20 MSEC);

		}
		lwait(500);

	//	Test_Mode_Unlock();	Need to fix this later, below is the temporary method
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

		gprclosek(	GPK19_MPUL88_90_to_GND_or_DIF,		//disconnect low side of MPU from ground (S1 and S3)
					GPK20_MPUL89_91_to_GND_or_DIF,		//disconnect low side of MPU from ground (S2 and S4)
					GPK24_QMSL2_6_to_GND_or_DIF,		//disconnect low side of QMS from ground (S1 and S3)
					GPK30_QMSL3_7_to_GND_or_DIF);		//disconnect low side of QMS from ground (S2 and S4)


		cbitclose(	CBIT_29_Connect_QMS_to_OUTA,						//Connect Lo side of QMS to OUTA
					CBIT_53_Connect_QMS_to_VBB2_and_APU_to_OUTC );		//Connect Hi side of QMS to VBB

		//OUTA

		hcmuxon( MPUH_HCM12_GP, HCMxA_Relay, HCMUX_RESET_ON, HCMUX_WAIT_OFF );	//Connect HS of MPU to VBB 
		hcmuxon( MPU_HCM13_GP, HCMxA_Relay, HCMUX_RESET_ON, HCMUX_WAIT_OFF );	//Connect LS of MPU to OUTA

	// Disable CPU and PDSP
		tmMap.per_enable_set.b.pdsp_en = 0;				// Disable the PDSP
		tmMap.per_enable_set.b.pwm_en = 0;				// Enable the PWM
		serial.write(tmMap.per_enable_set);
		serial.run();

		tmMap.ana_test3.b.pwm_hs_0 = 1;		// ChA, HS Pull-up
		tmMap.ana_test3.b.pwm_hs_1 = 0;		// ChB, HS Pull-up
		tmMap.ana_test3.b.pwm_hs_2 = 0;		// ChC, HS Pull-up
		tmMap.ana_test3.b.pwm_ls_0 = 0;		// ChA, LS Pull-down
		tmMap.ana_test3.b.pwm_ls_1 = 0;		// ChB, LS Pull-down
		tmMap.ana_test3.b.pwm_ls_2 = 0;		// ChC, LS Pull-down
		tmMap.ana_test3.b.pwm_tm_en = 1;	// Enable Gate Control Test Mode
		serial.write(tmMap.ana_test3);
		serial.run();

		tmMap.ftm_ft_en.b.vds_en = 0;				// Disable VDS fault
		serial.write(tmMap.ftm_ft_en);
		serial.run();

		tmMap.per_enable_set.b.pdsp_en = 0;				// Disable the PDSP
		tmMap.per_enable_set.b.pwm_en = 1;				// Enable the PWM
		serial.write(tmMap.per_enable_set);
		serial.run();
		lwait( 10 MSEC);

		// to check if this works, make sure that OUTA is the same voltage as VBB
		qmsset(QMSB_GP, QMS_1V, QMS_10KHZ );
		mpuset( MPU_GP, MPU_FIAWG_LO_CHAN, MPU_40V_4A, 0, dUpperClamp, dLowerClamp );
		qmsadcmode( QMSB_GP, QMS_ADC16 );
		mpuadcmode( MPU_GP, MPU_MV, 1 );							//OUTA
		mpuawgselect( MPU_GP, "MPU_1p5_Ramp_AWG", 1, (sizeof(MPU_1p5_Ramp_AWG_Data)/sizeof(double)), 0 );
		lwait(3 MSEC);

		mcuconnect( MCU_CH0, "GROUP%d, GROUP%d", MPU_GP, QMSB_GP);
		mcurun( MPU_1p5_Ramp_SEQ, MCU_NODIGITAL );	//run pattern		
		namearray( "RDSON_A_QMS" ,	NAMEARRAY_QMS_DSP,	QMSB_GP	, 1 );

		dspaverage( "RDSON_A_QMS", 50, 70);  // find peak current in first half of pattern, DUT should hit limit by now
		groupgetresults( RDSON_SOURCE_A[i], NUM_SITES ); 

		FOR_EACH_SITE(site)
		{
			RDSON_SOURCE_A_Voltage[i][site].value = RDSON_SOURCE_A[i][site].value; //store the voltage of OUTA
			RDSON_SOURCE_A[i][site].value = 1000 * (RDSON_SOURCE_A[i][site].value / 1.5); //calculate the resistance V/I
		}

		//OUTB
		if(enable_or_disable == Enable) //VBB = 40V, CX = 45V
		{
			sp100set( CX_LSS_VBB2_OUTX_SPU_GP, SP_OFF, 0.0, SP_100V, SP_500MA );	//turn off CA
			lwait(1 MSEC);
			cbitopen(CBIT_9_SPU_to_CA);												//Disconnect SPU from CA
			cbitclose(CBIT_10_SPU_to_CB);											//Connect SPU to CB
			sp100set( CX_LSS_VBB2_OUTX_SPU_GP, SP_FV, 45.0, SP_100V, SP_500MA );	//for CB = 45V
			lwait(5 MSEC);
		}

		hcmuxoff( MPU_HCM13_GP, HCMxA_Relay,HCMUX_WAIT_OFF );
		hcmuxon( MPU_HCM13_GP, HCMxB_Relay, HCMUX_RESET_ON, HCMUX_WAIT_OFF );	//Connect LS of MPU to OUTB

		cbitopen(	CBIT_29_Connect_QMS_to_OUTA );						//Disconnect Lo side of QMS to OUTA
		cbitclose(	CBIT_30_Connect_QMS_to_OUTB );						//Connect Lo side of QMS to OUTB
		
	// Disable CPU and PDSP
		tmMap.per_enable_set.b.pdsp_en = 0;				// Disable the PDSP
		tmMap.per_enable_set.b.pwm_en = 0;				// Enable the PWM
		serial.write(tmMap.per_enable_set);
		serial.run();

		tmMap.ana_test3.b.pwm_hs_0 = 0;		// ChA, HS Pull-up
		tmMap.ana_test3.b.pwm_hs_1 = 1;		// ChB, HS Pull-up
		tmMap.ana_test3.b.pwm_hs_2 = 0;		// ChC, HS Pull-up
		tmMap.ana_test3.b.pwm_ls_0 = 0;		// ChA, LS Pull-down
		tmMap.ana_test3.b.pwm_ls_1 = 0;		// ChB, LS Pull-down
		tmMap.ana_test3.b.pwm_ls_2 = 0;		// ChC, LS Pull-down
		tmMap.ana_test3.b.pwm_tm_en = 1;	// Enable Gate Control Test Mode
		serial.write(tmMap.ana_test3);
		serial.run();

		tmMap.ftm_ft_en.b.vds_en = 0;				// Disable VDS fault
		serial.write(tmMap.ftm_ft_en);
		serial.run();

		tmMap.per_enable_set.b.pdsp_en = 0;				// Disable the PDSP
		tmMap.per_enable_set.b.pwm_en = 1;				// Enable the PWM
		serial.write(tmMap.per_enable_set);
		serial.run();

		// to check if this works, make sure that OUTB is the same voltage as VBB
		qmsset(QMSB_GP, QMS_1V, QMS_10KHZ );
		mpuawgselect( MPU_GP, "MPU_1p5_Ramp_AWG", 1, (sizeof(MPU_1p5_Ramp_AWG_Data)/sizeof(double)), 0 );
		mpuset( MPU_GP, MPU_FIAWG_LO_CHAN, MPU_40V_4A, 0, dUpperClamp, dLowerClamp );

		qmsadcmode( QMSB_GP, QMS_ADC16 );
		mpuadcmode( MPU_GP, MPU_MV, 1 );								//OUTB

		mcuconnect( MCU_CH0, "GROUP%d, GROUP%d", MPU_GP, QMSB_GP);
		mcurun( MPU_1p5_Ramp_SEQ, MCU_NODIGITAL );	//run pattern		
		namearray( "RDSON_B_QMS" ,	NAMEARRAY_QMS_DSP,	QMSB_GP	, 1 );

		dspaverage( "RDSON_B_QMS",  50, 70);  // find peak current in first half of pattern, DUT should hit limit by now
		groupgetresults( RDSON_SOURCE_B[i], NUM_SITES ); 

		FOR_EACH_SITE(site)
		{
			RDSON_SOURCE_B_Voltage[i][site].value = RDSON_SOURCE_B[i][site].value; //store the voltage of OUTB
			RDSON_SOURCE_B[i][site].value = 1000 * (RDSON_SOURCE_B[i][site].value / 1.5); //calculate the resistance V/I
		}

		//OUTC
		if(i == 2) //VBB = 40V, CX = 45V
		{
			sp100set( CX_LSS_VBB2_OUTX_SPU_GP, SP_OFF, 0.0, SP_100V, SP_500MA );	//turn off CB
			lwait(1 MSEC);
			cbitopen(CBIT_10_SPU_to_CB);											//Disconnect SPU from CB
			cbitclose(CBIT_11_SPU_to_CC);											//Connect SPU to CC
			sp100set( CX_LSS_VBB2_OUTX_SPU_GP, SP_FV, 45.0, SP_100V, SP_500MA );	//for CC = 45V
			lwait(5 MSEC);
		}

		hcmuxoff( MPU_HCM13_GP, HCMxB_Relay, HCMUX_WAIT_OFF );
		hcmuxon( MPU_HCM13_GP, HCMxC_Relay, HCMUX_RESET_ON, HCMUX_WAIT_OFF );	//Connect LS of MPU to OUTC

		cbitopen(	CBIT_30_Connect_QMS_to_OUTB );						//Disconnect Lo side of QMS to OUTB
		cbitclose(	CBIT_31_Connect_QMS_to_OUTC );						//Connect Lo side of QMS to OUTC

		serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
		serial.run();
		serial.dequeue(temp_read_result);

		// Disable CPU and PDSP
		tmMap.per_enable_set.b.pdsp_en = 0;				// Disable the PDSP
		tmMap.per_enable_set.b.pwm_en = 0;				// Enable the PWM

		serial.write(tmMap.per_enable_set);
		serial.run();

		tmMap.ana_test3.b.pwm_hs_0 = 0;		// ChA, HS Pull-up
		tmMap.ana_test3.b.pwm_hs_1 = 0;		// ChB, HS Pull-up
		tmMap.ana_test3.b.pwm_hs_2 = 1;		// ChC, HS Pull-up
		tmMap.ana_test3.b.pwm_ls_0 = 0;		// ChA, LS Pull-down
		tmMap.ana_test3.b.pwm_ls_1 = 0;		// ChB, LS Pull-down
		tmMap.ana_test3.b.pwm_ls_2 = 0;		// ChC, LS Pull-down
		tmMap.ana_test3.b.pwm_tm_en = 1;	// Enable Gate Control Test Mode
		serial.write(tmMap.ana_test3);
		serial.run();

		tmMap.ftm_ft_en.b.vds_en = 0;				// Disable VDS fault
		serial.write(tmMap.ftm_ft_en);
		serial.run();

		tmMap.per_enable_set.b.pdsp_en = 0;				// Disable the PDSP
		tmMap.per_enable_set.b.pwm_en = 1;				// Enable the PWM
		serial.write(tmMap.per_enable_set);
		serial.run();

		// to check if this works, make sure that OUTC is the same voltage as VBB
		qmsset(QMSB_GP, QMS_1V, QMS_10KHZ );
		mpuset( MPU_GP, MPU_FIAWG_LO_CHAN, MPU_40V_4A, 0, dUpperClamp, dLowerClamp );
		mpuawgselect( MPU_GP, "MPU_1p5_Ramp_AWG", 1, (sizeof(MPU_1p5_Ramp_AWG_Data)/sizeof(double)), 0 );

		qmsadcmode( QMSB_GP, QMS_ADC16 );
		mpuadcmode( MPU_GP, MPU_MV, 1 );								//OUTC

		mcuconnect( MCU_CH0, "GROUP%d, GROUP%d", MPU_GP, QMSB_GP);
		mcurun( MPU_1p5_Ramp_SEQ, MCU_NODIGITAL );	//run pattern		
		namearray( "RDSON_C_QMS" ,	NAMEARRAY_QMS_DSP,	QMSB_GP	, 1 );

		dspaverage( "RDSON_C_QMS",  50, 70);  // find peak current in first half of pattern, DUT should hit limit by now
		groupgetresults( RDSON_SOURCE_C[i], NUM_SITES ); 

		FOR_EACH_SITE(site)
		{
			RDSON_SOURCE_C_Voltage[i][site].value = RDSON_SOURCE_C[i][site].value; //store the voltage of OUTC
			RDSON_SOURCE_C[i][site].value = 1000* (RDSON_SOURCE_C[i][site].value / 1.5); //calculate the resistance V/I
		}

		hcmuxoff( MPU_HCM13_GP, HCMxC_Relay, HCMUX_WAIT_OFF );	//Connect LS of MPU to OUTC

	}

	//Clean up
	mpuset( MPU_GP, MPU_OFF, MPU_40V_4A, 0, dUpperClamp, dLowerClamp );

	qmsset(QMSB_GP, QMS_OFF, QMS_400KHZ );
	qmsadcmode( QMSB_GP, QMS_ADC_OFF );

	if(num_cycles == 3) //VBB = 40V, CX = 45V
	{
		sp100set( CX_LSS_VBB2_OUTX_SPU_GP, SP_OFF, 0.0, SP_100V, SP_500MA );	//turn off CC
		lwait(1 MSEC);
		cbitopen(CBIT_11_SPU_to_CC);											//Disconnect SPU from CC
	}

	gpropenk(	GPK19_MPUL88_90_to_GND_or_DIF,		//reconnect low side of MPU to ground (S1 and S3)
				GPK20_MPUL89_91_to_GND_or_DIF,		//reconnect low side of MPU to ground (S2 and S4)
				GPK24_QMSL2_6_to_GND_or_DIF,		//reconnect low side of QMS to ground (S1 and S3)
				GPK30_QMSL3_7_to_GND_or_DIF);		//reconnect low side of QMS to ground (S2 and S4)

	cbitopen(	CBIT_31_Connect_QMS_to_OUTC,						//Connect Lo side of QMS to OUTC
				CBIT_34_Connect_APUs_to_CA_CB_and_CC,				//Don't need to connect APUs to CX anymore
				CBIT_53_Connect_QMS_to_VBB2_and_APU_to_OUTC );		//Connect Hi side of QMS to VBB

	sp100set( VBB1_SPU_GP, SP_OFF, 0.0, SP_30V, SP_1A ); //for VBB = 38V
	apu12set(CA_APU17_GP, APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI ); //set CA to 10V
	apu12set(CB_APU18_GP, APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI ); //set CB to 10V
	apu12set(CC_UNCONNECT_APU19_GP, APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI ); //set CC to 10V

	tmMap.ana_test3.b.pwm_hs_0 = 0;		// ChA, HS Pull-up
	tmMap.ana_test3.b.pwm_hs_1 = 0;		// ChB, HS Pull-up
	tmMap.ana_test3.b.pwm_hs_2 = 0;		// ChC, HS Pull-up
	tmMap.ana_test3.b.pwm_ls_0 = 0;		// ChA, LS Pull-down
	tmMap.ana_test3.b.pwm_ls_1 = 0;		// ChB, LS Pull-down
	tmMap.ana_test3.b.pwm_ls_2 = 0;		// ChC, LS Pull-down
	tmMap.ana_test3.b.pwm_tm_en = 0;		// Enable Gate Control Test Mode
	serial.write(tmMap.ana_test3);
	serial.run();

	tmMap.per_enable_set.b.pdsp_en = 0;				// Disable the PDSP
	tmMap.per_enable_set.b.pwm_en = 0;				// Enable the PWM
	serial.write(tmMap.per_enable_set);
	serial.run();

	tmMap.ftm_ft_en.b.vds_en = 0;				// Disable VDS fault
	serial.write(tmMap.ftm_ft_en);
	serial.run();


	for(int i=0; i<num_cycles; i++)
	{
		FOR_EACH_SITE(site)
		{
			RDSON_SOURCE_ALL[site][i*3]			= RDSON_SOURCE_A[i][site].value;
			RDSON_SOURCE_ALL[site][(i*3) + 1]	= RDSON_SOURCE_B[i][site].value;
			RDSON_SOURCE_ALL[site][(i*3) + 2]	= RDSON_SOURCE_C[i][site].value;
		}
		msLogResultAll( DSIndex++, RDSON_SOURCE_A[i], NUM_SITES);
		msLogResultAll( DSIndex++, RDSON_SOURCE_B[i], NUM_SITES);
		msLogResultAll( DSIndex++, RDSON_SOURCE_C[i], NUM_SITES);
	}
	if(num_cycles == 2) //40V tests are disabled
	{
		DSIndex+=3;
		SetSubTestNumber( SubTestNmbr[DSIndex] );
	}

	FOR_EACH_SITE(site)
	{

		msLogResult(site, DSIndex,		RDSON_SOURCE_A_Voltage[0][site].value); //VBB = 5V
		msLogResult(site, DSIndex+1,	RDSON_SOURCE_B_Voltage[0][site].value); //VBB = 5V
		msLogResult(site, DSIndex+2,	RDSON_SOURCE_C_Voltage[0][site].value); //VBB = 5V
		msLogResult(site, DSIndex+3,	RDSON_SOURCE_A_Voltage[1][site].value); //VBB = 12V
		msLogResult(site, DSIndex+4,	RDSON_SOURCE_B_Voltage[1][site].value); //VBB = 12V
		msLogResult(site, DSIndex+5,	RDSON_SOURCE_C_Voltage[1][site].value); //VBB = 12V

		if(enable_or_disable == Enable) //40V tests are disabled
		{
			msLogResult(site, DSIndex+6,	RDSON_SOURCE_A_Voltage[2][site].value); //VBB = 40V
			msLogResult(site, DSIndex+7,	RDSON_SOURCE_B_Voltage[2][site].value); //VBB = 40V
			msLogResult(site, DSIndex+8,	RDSON_SOURCE_C_Voltage[2][site].value); //VBB = 40V
		}

	}

	DSIndex+=9;
	SetSubTestNumber( SubTestNmbr[DSIndex] );

	return SUCCESS;
}
int LS_Pullup_RDSON(int &DSIndex, double VBB_Voltage[3], double RDSON_SOURCE_ALL[NUM_SITES][9], double RDSON_SINK_ALL[NUM_SITES][9], Characterization enable_or_disable)
{
	RESULTS_STR RDSON_SINK_A[3][NUM_SITES],			//5V, 12V, 40V
				RDSON_SINK_B[3][NUM_SITES],			//5V, 12V, 40V
				RDSON_SINK_C[3][NUM_SITES],			//5V, 12V, 40V
				RDSON_SINK_A_Voltage[3][NUM_SITES],	//5V, 12V, 40V
				RDSON_SINK_B_Voltage[3][NUM_SITES],	//5V, 12V, 40V
				RDSON_SINK_C_Voltage[3][NUM_SITES];	//5V, 12V, 40V


	double		RDSON_TOTAL_A_B[NUM_SITES],
				RDSON_TOTAL_A_C[NUM_SITES],
				RDSON_TOTAL_B_A[NUM_SITES],
				RDSON_TOTAL_B_C[NUM_SITES],
				RDSON_TOTAL_C_A[NUM_SITES],
				RDSON_TOTAL_C_B[NUM_SITES],

				RDSON_TOTAL_A_B_12V[NUM_SITES],
				RDSON_TOTAL_A_C_12V[NUM_SITES],
				RDSON_TOTAL_B_A_12V[NUM_SITES],
				RDSON_TOTAL_B_C_12V[NUM_SITES],
				RDSON_TOTAL_C_A_12V[NUM_SITES],
				RDSON_TOTAL_C_B_12V[NUM_SITES],

				RDSON_TOTAL_A_B_40V[NUM_SITES],
				RDSON_TOTAL_A_C_40V[NUM_SITES],
				RDSON_TOTAL_B_A_40V[NUM_SITES],
				RDSON_TOTAL_B_C_40V[NUM_SITES],
				RDSON_TOTAL_C_A_40V[NUM_SITES],
				RDSON_TOTAL_C_B_40V[NUM_SITES];

	double		dUpperClamp = 6.0,	//
				dLowerClamp = -6.0; //

	int			site=0,
				num_cycles;


	if(enable_or_disable == Disable)
		num_cycles = 2;
	else
		num_cycles = 3;

	cbitclose(CBIT_52_Connect_APU_to_VBB2_and_QMS_to_LSS2_and_APU_to_OUTB); //Connect High side of QMS to LSS
	lwait(3 MSEC);

	for(int i=0; i<num_cycles; i++)
	{
		if(i == 0) //VBB = 5V
		{
			apu12set(CA_APU17_GP,			APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI ); //turn off CX resources
			apu12set(CB_APU18_GP,			APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI ); //
			apu12set(CC_UNCONNECT_APU19_GP, APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI ); //
			sp100set( VBB1_SPU_GP, SP_FV, VBB_Voltage[i], SP_10V, SP_2A ); //for VBB = 5V
			lwait(20 MSEC);
		}
		if(i == 1) //VBB = 12V
		{
			sp100set( VBB1_SPU_GP, SP_FV, VBB_Voltage[i], SP_30V, SP_1A ); //for VBB = 12V
			lwait(15 MSEC);
		}
		if(i == 2) //VBB = 40V
		{
			sp100set( VBB1_SPU_GP, SP_FV, VBB_Voltage[i], SP_100V, SP_500MA ); //for VBB = 40V

			lwait(15 MSEC);
		}
		lwait(500);

	//	Test_Mode_Unlock();	Need to fix this later, below is the temporary method
		serial.write(0x84, 0xFEED);
		serial.write(0x84, 0xDACE); 
		serial.run();
		lwait(1 MSEC);

		serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
		serial.run();
		serial.dequeue(temp_read_result);

		if(temp_read_result[1] != 2)
			lwait(100);

		gprclosek(	GPK19_MPUL88_90_to_GND_or_DIF,									//disconnect low side of MPU from ground (S1 and S3)
					GPK20_MPUL89_91_to_GND_or_DIF,									//disconnect low side of MPU from ground (S2 and S4)
					GPK24_QMSL2_6_to_GND_or_DIF,									//reconnect low side of QMS to ground (S1 and S3)
					GPK30_QMSL3_7_to_GND_or_DIF);									//reconnect low side of QMS to ground (S2 and S4)

		cbitclose(	//CBIT_0_LSS1_and_LSS2_FTG,										//Disconnect LSS from ground
					CBIT_29_Connect_QMS_to_OUTA);									//Connect Lo side of QMS to OUTA



		//OUTA
		hcmuxon( MPUH_HCM12_GP, HCMxD_Relay, HCMUX_RESET_ON, HCMUX_WAIT_OFF );	//Connect HS of MPU to LSS
		hcmuxon( MPU_HCM13_GP, HCMxA_Relay, HCMUX_RESET_ON, HCMUX_WAIT_OFF );	//Connect LS of MPU to OUTA

	// Disable CPU and PDSP
		tmMap.per_enable_set.b.pdsp_en = 0;				// Disable the PDSP
		tmMap.per_enable_set.b.pwm_en = 0;				// Enable the PWM
		serial.write(tmMap.per_enable_set);
		serial.run();

		tmMap.ana_test3.b.pwm_hs_0 = 0;		// ChA, HS Pull-up
		tmMap.ana_test3.b.pwm_hs_1 = 0;		// ChB, HS Pull-up
		tmMap.ana_test3.b.pwm_hs_2 = 0;		// ChC, HS Pull-up
		tmMap.ana_test3.b.pwm_ls_0 = 1;		// ChA, LS Pull-down
		tmMap.ana_test3.b.pwm_ls_1 = 0;		// ChB, LS Pull-down
		tmMap.ana_test3.b.pwm_ls_2 = 0;		// ChC, LS Pull-down
		tmMap.ana_test3.b.pwm_tm_en = 1;	// Enable Gate Control Test Mode
		serial.write(tmMap.ana_test3);
		serial.run();

		tmMap.ftm_ft_en.b.vds_en = 0;				// Disable VDS fault
		serial.write(tmMap.ftm_ft_en);
		serial.run();

		tmMap.per_enable_set.b.pdsp_en = 0;				// Disable the PDSP
		tmMap.per_enable_set.b.pwm_en = 1;				// Enable the PWM
		serial.write(tmMap.per_enable_set);
		serial.run();
		lwait(10 MSEC);

		// to check if this works, make sure that OUTA is the same voltage as VBB
		qmsset(QMSB_GP, QMS_1V, QMS_10KHZ );
		mpuset( MPU_GP, MPU_FIAWG_LO_CHAN, MPU_40V_4A, 0, dUpperClamp, dLowerClamp );
		qmsadcmode( QMSB_GP, QMS_ADC16 );
		mpuadcmode( MPU_GP, MPU_MV, 1 );								//OUTA
		mpuawgselect( MPU_GP, "MPU_n1p5_Ramp_AWG", 1, (sizeof(MPU_n1p5_Ramp_AWG_Data)/sizeof(double)), 0 );

		mcuconnect( MCU_CH0, "GROUP%d, GROUP%d", MPU_GP, QMSB_GP);
		mcurun( MPU_n1p5_Ramp_SEQ, MCU_NODIGITAL );	//run pattern		
		namearray( "SINK_QMS_A" ,	NAMEARRAY_QMS_DSP,	QMSB_GP	, 1 );

		dspaverage( "SINK_QMS_A",  50, 70);  // find peak current in first half of pattern, DUT should hit limit by now
		groupgetresults( RDSON_SINK_A[i], NUM_SITES ); 

		FOR_EACH_SITE(site)
		{
			RDSON_SINK_A_Voltage[i][site].value = RDSON_SINK_A[i][site].value; //store the voltage of OUTA
			RDSON_SINK_A[i][site].value = 1000 * (RDSON_SINK_A[i][site].value / -1.5); //calculate the resistance V/I
		}

		//OUTB
		hcmuxoff( MPU_HCM13_GP, HCMxA_Relay,HCMUX_WAIT_OFF );
		hcmuxon( MPU_HCM13_GP, HCMxB_Relay, HCMUX_RESET_ON, HCMUX_WAIT_OFF );	//Connect LS of MPU to OUTB

		cbitopen(	CBIT_29_Connect_QMS_to_OUTA );						//Disconnect Lo side of QMS to OUTA
		cbitclose(	CBIT_30_Connect_QMS_to_OUTB );						//Connect Lo side of QMS to OUTB
		
	// Disable CPU and PDSP
		tmMap.per_enable_set.b.pdsp_en = 0;				// Disable the PDSP
		tmMap.per_enable_set.b.pwm_en = 0;				// Enable the PWM
		serial.write(tmMap.per_enable_set);
		serial.run();

		tmMap.ana_test3.b.pwm_hs_0 = 0;		// ChA, HS Pull-up
		tmMap.ana_test3.b.pwm_hs_1 = 0;		// ChB, HS Pull-up
		tmMap.ana_test3.b.pwm_hs_2 = 0;		// ChC, HS Pull-up
		tmMap.ana_test3.b.pwm_ls_0 = 0;		// ChA, LS Pull-down
		tmMap.ana_test3.b.pwm_ls_1 = 1;		// ChB, LS Pull-down
		tmMap.ana_test3.b.pwm_ls_2 = 0;		// ChC, LS Pull-down
		tmMap.ana_test3.b.pwm_tm_en = 1;	// Enable Gate Control Test Mode
		serial.write(tmMap.ana_test3);
		serial.run();

		tmMap.ftm_ft_en.b.vds_en = 0;				// Disable VDS fault
		serial.write(tmMap.ftm_ft_en);
		serial.run();

		tmMap.per_enable_set.b.pdsp_en = 0;				// Disable the PDSP
		tmMap.per_enable_set.b.pwm_en = 1;				// Enable the PWM
		serial.write(tmMap.per_enable_set);
		serial.run();

		// to check if this works, make sure that OUTB is the same voltage as VBB
		qmsset(QMSB_GP, QMS_1V, QMS_10KHZ );
		mpuawgselect( MPU_GP, "MPU_n1p5_Ramp_AWG", 1, (sizeof(MPU_n1p5_Ramp_AWG_Data)/sizeof(double)), 0 );
		mpuset( MPU_GP, MPU_FIAWG_LO_CHAN, MPU_40V_4A, 0, dUpperClamp, dLowerClamp );

		qmsadcmode( QMSB_GP, QMS_ADC16 );
		mpuadcmode( MPU_GP, MPU_MV, 1 );								//OUTA

		mcuconnect( MCU_CH0, "GROUP%d, GROUP%d", MPU_GP, QMSB_GP);
		mcurun( MPU_n1p5_Ramp_SEQ, MCU_NODIGITAL );	//run pattern
		namearray( "SINK_QMS_B" ,	NAMEARRAY_QMS_DSP,	QMSB_GP	, 1 );

		dspaverage( "SINK_QMS_B",  50, 70);  // find peak current in first half of pattern, DUT should hit limit by now
		groupgetresults( RDSON_SINK_B[i], NUM_SITES ); 

		FOR_EACH_SITE(site)
		{
			RDSON_SINK_B_Voltage[i][site].value = RDSON_SINK_B[i][site].value; //store the voltage of OUTB
			RDSON_SINK_B[i][site].value = 1000 * (RDSON_SINK_B[i][site].value / -1.5); //calculate the resistance V/I
		}

		//OUTC
		hcmuxoff( MPU_HCM13_GP, HCMxB_Relay, HCMUX_WAIT_OFF );
		hcmuxon( MPU_HCM13_GP, HCMxC_Relay, HCMUX_RESET_ON, HCMUX_WAIT_OFF );	//Connect LS of MPU to OUTC

		cbitopen(	CBIT_30_Connect_QMS_to_OUTB );						//Disconnect Lo side of QMS to OUTB
		cbitclose(	CBIT_31_Connect_QMS_to_OUTC );						//Connect Lo side of QMS to OUTC

		serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
		serial.run();
		serial.dequeue(temp_read_result);

		// Disable CPU and PDSP
		tmMap.per_enable_set.b.pdsp_en = 0;				// Disable the PDSP
		tmMap.per_enable_set.b.pwm_en = 0;				// Enable the PWM

		serial.write(tmMap.per_enable_set);
		serial.run();

		tmMap.ana_test3.b.pwm_hs_0 = 0;		// ChA, HS Pull-up
		tmMap.ana_test3.b.pwm_hs_1 = 0;		// ChB, HS Pull-up
		tmMap.ana_test3.b.pwm_hs_2 = 0;		// ChC, HS Pull-up
		tmMap.ana_test3.b.pwm_ls_0 = 0;		// ChA, LS Pull-down
		tmMap.ana_test3.b.pwm_ls_1 = 0;		// ChB, LS Pull-down
		tmMap.ana_test3.b.pwm_ls_2 = 1;		// ChC, LS Pull-down
		tmMap.ana_test3.b.pwm_tm_en = 1;	// Enable Gate Control Test Mode
		serial.write(tmMap.ana_test3);
		serial.run();

		tmMap.ftm_ft_en.b.vds_en = 0;				// Disable VDS fault
		serial.write(tmMap.ftm_ft_en);
		serial.run();

		tmMap.per_enable_set.b.pdsp_en = 0;				// Disable the PDSP
		tmMap.per_enable_set.b.pwm_en = 1;				// Enable the PWM
		serial.write(tmMap.per_enable_set);
		serial.run();

		// to check if this works, make sure that OUTC is the same voltage as VBB
		qmsset(QMSB_GP, QMS_1V, QMS_10KHZ );
		mpuawgselect( MPU_GP, "MPU_n1p5_Ramp_AWG", 1, (sizeof(MPU_n1p5_Ramp_AWG_Data)/sizeof(double)), 0 );
		mpuset( MPU_GP, MPU_FIAWG_LO_CHAN, MPU_40V_4A, 0, dUpperClamp, dLowerClamp );

		qmsadcmode( QMSB_GP, QMS_ADC16 );
		mpuadcmode( MPU_GP, MPU_MV, 1 );								//OUTA

		mcuconnect( MCU_CH0, "GROUP%d, GROUP%d", MPU_GP, QMSB_GP);
		mcurun( MPU_n1p5_Ramp_SEQ, MCU_NODIGITAL );	//run pattern		
		namearray( "SINK_QMS_C" ,	NAMEARRAY_QMS_DSP,	QMSB_GP	, 1 );

		dspaverage( "SINK_QMS_C",  50, 70);  // find peak current in first half of pattern, DUT should hit limit by now
		groupgetresults( RDSON_SINK_C[i], NUM_SITES ); 

		FOR_EACH_SITE(site)
		{
			RDSON_SINK_C_Voltage[i][site].value = RDSON_SINK_C[i][site].value; //store the voltage of OUTC
			RDSON_SINK_C[i][site].value = 1000* (RDSON_SINK_C[i][site].value / -1.5); //calculate the resistance V/I
		}

		hcmuxoff( MPU_HCM13_GP, HCMxC_Relay, HCMUX_WAIT_OFF );	//Connect LS of MPU to OUTC

	}

	//Clean up
	mpuset(		MPU_GP, MPU_OFF, MPU_40V_4A, 0, dUpperClamp, dLowerClamp );

	cbitopen(	CBIT_31_Connect_QMS_to_OUTC );									//Disconnect Lo side of QMS from OUTC

	gpropenk(	GPK19_MPUL88_90_to_GND_or_DIF,									//Reconnect low side of MPU to ground (S1 and S3)
				GPK20_MPUL89_91_to_GND_or_DIF,									//Reconnect low side of MPU to ground (S2 and S4)
				GPK24_QMSL2_6_to_GND_or_DIF,									//Reconnect low side of QMS to ground (S1 and S3)
				GPK30_QMSL3_7_to_GND_or_DIF);									//Reconnect low side of QMS to ground (S2 and S4)

	cbitopen(	//CBIT_0_LSS1_and_LSS2_FTG,										//Reconnect LSS to ground
				CBIT_29_Connect_QMS_to_OUTA,									//Disconnect Low side of QMS from OUTA
				CBIT_30_Connect_QMS_to_OUTB,									//Disconnect Low side of QMS from OUTB
				CBIT_31_Connect_QMS_to_OUTC,									//Disconnect Low side of QMS from OUTC
				CBIT_52_Connect_APU_to_VBB2_and_QMS_to_LSS2_and_APU_to_OUTB,	//Disconnect High side of QMS from LSS
				CBIT_53_Connect_QMS_to_VBB2_and_APU_to_OUTC );					//Disconnect High side of QMS from VBB

	sp100set( VBB1_SPU_GP, SP_OFF, 0.0, SP_30V, SP_1A ); //for VBB = 12V

	tmMap.ana_test3.b.pwm_hs_0 = 0;		// ChA, HS Pull-up
	tmMap.ana_test3.b.pwm_hs_1 = 0;		// ChB, HS Pull-up
	tmMap.ana_test3.b.pwm_hs_2 = 0;		// ChC, HS Pull-up
	tmMap.ana_test3.b.pwm_ls_0 = 0;		// ChA, LS Pull-down
	tmMap.ana_test3.b.pwm_ls_1 = 0;		// ChB, LS Pull-down
	tmMap.ana_test3.b.pwm_ls_2 = 0;		// ChC, LS Pull-down
	tmMap.ana_test3.b.pwm_tm_en = 0;		// Enable Gate Control Test Mode
	serial.write(tmMap.ana_test3);
	serial.run();

	tmMap.per_enable_set.b.pdsp_en = 0;				// Disable the PDSP
	tmMap.per_enable_set.b.pwm_en = 0;				// Enable the PWM
	serial.write(tmMap.per_enable_set);
	serial.run();

	tmMap.ftm_ft_en.b.vds_en = 0;				// Disable VDS fault
	serial.write(tmMap.ftm_ft_en);
	serial.run();

	for(int i=0; i<num_cycles; i++)
	{
		FOR_EACH_SITE(site)
		{
			RDSON_SINK_ALL[site][i*3]		= RDSON_SINK_A[i][site].value;
			RDSON_SINK_ALL[site][(i*3) + 1]	= RDSON_SINK_B[i][site].value;
			RDSON_SINK_ALL[site][(i*3) + 2]	= RDSON_SINK_C[i][site].value;
		}
		msLogResultAll( DSIndex++, RDSON_SINK_A[i], NUM_SITES);
		msLogResultAll( DSIndex++, RDSON_SINK_B[i], NUM_SITES);
		msLogResultAll( DSIndex++, RDSON_SINK_C[i], NUM_SITES);
	}
	if(num_cycles == 2)
	{
		DSIndex+=3;
		SetSubTestNumber( SubTestNmbr[DSIndex] );
	}

	FOR_EACH_SITE(site)
	{
		msLogResult(site, DSIndex,		RDSON_SINK_A_Voltage[0][site].value); //VBB = 5V
		msLogResult(site, DSIndex+1,	RDSON_SINK_B_Voltage[0][site].value); //VBB = 5V
		msLogResult(site, DSIndex+2,	RDSON_SINK_C_Voltage[0][site].value); //VBB = 5V
		msLogResult(site, DSIndex+3,	RDSON_SINK_A_Voltage[1][site].value); //VBB = 12V
		msLogResult(site, DSIndex+4,	RDSON_SINK_B_Voltage[1][site].value); //VBB = 12V
		msLogResult(site, DSIndex+5,	RDSON_SINK_C_Voltage[1][site].value); //VBB = 12V

		if(num_cycles == 3)
		{
			msLogResult(site, DSIndex+6,	RDSON_SINK_A_Voltage[2][site].value); //VBB = 40V
			msLogResult(site, DSIndex+7,	RDSON_SINK_B_Voltage[2][site].value); //VBB = 40V
			msLogResult(site, DSIndex+8,	RDSON_SINK_C_Voltage[2][site].value); //VBB = 40V
		}
	}

	DSIndex+=9;
	SetSubTestNumber( SubTestNmbr[DSIndex] );

	FOR_EACH_SITE(site)
	{
		RDSON_TOTAL_A_B[site] = RDSON_SINK_ALL[site][0] + RDSON_SOURCE_ALL[site][1]; //Total RDSON HS to LS, A to B 5V
		RDSON_TOTAL_A_C[site] = RDSON_SINK_ALL[site][0] + RDSON_SOURCE_ALL[site][2]; //Total RDSON HS to LS, A to C 5V
		RDSON_TOTAL_B_A[site] = RDSON_SINK_ALL[site][1] + RDSON_SOURCE_ALL[site][0]; //Total RDSON HS to LS, B to A 5V
		RDSON_TOTAL_B_C[site] = RDSON_SINK_ALL[site][1] + RDSON_SOURCE_ALL[site][2]; //Total RDSON HS to LS, B to C 5V
		RDSON_TOTAL_C_A[site] = RDSON_SINK_ALL[site][2] + RDSON_SOURCE_ALL[site][0]; //Total RDSON HS to LS, C to A 5V
		RDSON_TOTAL_C_B[site] = RDSON_SINK_ALL[site][2] + RDSON_SOURCE_ALL[site][1]; //Total RDSON HS to LS, C to B 5V

		RDSON_TOTAL_A_B_12V[site] = RDSON_SINK_ALL[site][3] + RDSON_SOURCE_ALL[site][4]; //Total RDSON HS to LS, A to B 12V
		RDSON_TOTAL_A_C_12V[site] = RDSON_SINK_ALL[site][3] + RDSON_SOURCE_ALL[site][5]; //Total RDSON HS to LS, A to C 12V
		RDSON_TOTAL_B_A_12V[site] = RDSON_SINK_ALL[site][4] + RDSON_SOURCE_ALL[site][3]; //Total RDSON HS to LS, B to A 12V
		RDSON_TOTAL_B_C_12V[site] = RDSON_SINK_ALL[site][4] + RDSON_SOURCE_ALL[site][5]; //Total RDSON HS to LS, B to C 12V
		RDSON_TOTAL_C_A_12V[site] = RDSON_SINK_ALL[site][5] + RDSON_SOURCE_ALL[site][3]; //Total RDSON HS to LS, C to A 12V
		RDSON_TOTAL_C_B_12V[site] = RDSON_SINK_ALL[site][5] + RDSON_SOURCE_ALL[site][4]; //Total RDSON HS to LS, C to B 12V

		if(num_cycles == 3)
		{		
			RDSON_TOTAL_A_B_40V[site] = RDSON_SINK_ALL[site][6] + RDSON_SOURCE_ALL[site][7]; //Total RDSON HS to LS, A to B 40V
			RDSON_TOTAL_A_C_40V[site] = RDSON_SINK_ALL[site][6] + RDSON_SOURCE_ALL[site][8]; //Total RDSON HS to LS, A to C 40V
			RDSON_TOTAL_B_A_40V[site] = RDSON_SINK_ALL[site][7] + RDSON_SOURCE_ALL[site][6]; //Total RDSON HS to LS, B to A 40V
			RDSON_TOTAL_B_C_40V[site] = RDSON_SINK_ALL[site][7] + RDSON_SOURCE_ALL[site][8]; //Total RDSON HS to LS, B to C 40V
			RDSON_TOTAL_C_A_40V[site] = RDSON_SINK_ALL[site][8] + RDSON_SOURCE_ALL[site][6]; //Total RDSON HS to LS, C to A 40V
			RDSON_TOTAL_C_B_40V[site] = RDSON_SINK_ALL[site][8] + RDSON_SOURCE_ALL[site][7]; //Total RDSON HS to LS, C to B 40V
		}
	}

	FOR_EACH_SITE(site)
	{
		msLogResult(site, DSIndex,		RDSON_TOTAL_A_B[site]);
		msLogResult(site, DSIndex+1,	RDSON_TOTAL_A_C[site]);
		msLogResult(site, DSIndex+2,	RDSON_TOTAL_B_A[site]);
		msLogResult(site, DSIndex+3,	RDSON_TOTAL_B_C[site]);
		msLogResult(site, DSIndex+4,	RDSON_TOTAL_C_A[site]);
		msLogResult(site, DSIndex+5,	RDSON_TOTAL_C_B[site]);

		msLogResult(site, DSIndex+6,	RDSON_TOTAL_A_B_12V[site]);
		msLogResult(site, DSIndex+7,	RDSON_TOTAL_A_C_12V[site]);
		msLogResult(site, DSIndex+8,	RDSON_TOTAL_B_A_12V[site]);
		msLogResult(site, DSIndex+9,	RDSON_TOTAL_B_C_12V[site]);
		msLogResult(site, DSIndex+10,	RDSON_TOTAL_C_A_12V[site]);
		msLogResult(site, DSIndex+11,	RDSON_TOTAL_C_B_12V[site]);
		if(num_cycles == 3)
		{
			msLogResult(site, DSIndex+12,	RDSON_TOTAL_A_B_40V[site]);
			msLogResult(site, DSIndex+13,	RDSON_TOTAL_A_C_40V[site]);
			msLogResult(site, DSIndex+14,	RDSON_TOTAL_B_A_40V[site]);
			msLogResult(site, DSIndex+15,	RDSON_TOTAL_B_C_40V[site]);
			msLogResult(site, DSIndex+16,	RDSON_TOTAL_C_A_40V[site]);
			msLogResult(site, DSIndex+17,	RDSON_TOTAL_C_B_40V[site]);
		}
	}

	DSIndex+=18;
	SetSubTestNumber( SubTestNmbr[DSIndex] );

	hcmuxoff( MPUH_HCM12_GP, HCMxD_Relay, HCMUX_WAIT_OFF );

	return SUCCESS;
}

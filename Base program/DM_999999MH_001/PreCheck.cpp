#include	"includes.h"

int	OUTPUT_STATUS();

// Test Function: PreCheck
ETS_PRGFLOW_FUNC PreCheck( int DSIndex, LPCTSTR TestLabel )
{
	CPP_TT_LOGGING(1, 1, DSIndex); // CPP_TT_LOGGING(subtest_code, overall_code, ds_index) See funtion for notes on operation. 

    //////////////////////////////////////
    // Update test numbering information
    SetTestNumber( TestNmbr[DSIndex] );
    SetSubTestNumber( SubTestNmbr[DSIndex] ); 

	RESULTS_STR PreCheck_I_VBB_12V_OUTX_OFF[NUM_SITES],
				PreCheck_I_VBB_12V_OUTX_ON	[3][NUM_SITES],
				PreCheck_V_VREF				[6][NUM_SITES],
				PreCheck_V_VREG				[8][NUM_SITES]; 
 
	test_block=PRE_CHECK; 

	int VREF_VBB[3] = {5,12,38}; //VBB voltages for each of the VREF tests
	int VREG_VBB[4] = {5,6,12,38}; //VBB voltages for each of the VREG tests
	int Current_Load[2] = {0, -5}; //0mA and 5mA loads for VREF and VREG
	int	dss_divider = (int)(MASTER_CLOCK_FREQ_50MHZ/(FREQ_50KHZ));
	int i,j;
	dpinperiod( dss_divider );

// Standard setup
	cbitclose(	CBIT_7_GND_to_SENN_Need_to_close_CBIT_12_as_Well,
				CBIT_8_Disconnect_OUTX_from_buffers_to_use_other_resources,
				CBIT_12_Disconnect_SENP_and_SENN_from_DPINs_and_connect_to_other_resources,
				CBIT_17_Connect_25K_Resistor_to_1ROSC,
				CBIT_33_Connect_a_100Ohm_resistor_between_SENP_and_SENN );
				//CBIT_36_Connect_VBB1_to_22uF_Cap_Disconnect_VBB1_From_VBB2 );	//Connect 22uF cap to VBB
				//CBIT_41_Connect_APU_to_PWM ); Can't do this until we're in test mode
	gprclosek(	GPK7_Connect_SPU_to_VBB1 );  

	lwait(2 MSEC);

	dpinforce( "PWM", "0", DIG_HI_3, DIG_LO ); 
	dpinviset( "PWM", DPIN_LOAD, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on PWM (SCK) 
	dpinforce( "GPBUF", "0", DIG_HI_3, DIG_LO );
	dpinviset( "GPBUF", DPIN_LOAD, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on GPBUF (SDS)

	sp100set(VBB1_SPU_GP, SP_FV, 12, SP_30V, SP_100MA );
	lwait( 20 MSEC );
	//apu12set(PWM_APU2_GP, APU12_FV, 0.5, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );

	serial.write(0x84, 0xFEED);
	serial.write(0x84, 0xDACE); 
	serial.run();

	//Test_Mode_Unlock(); //Need to fix this later

	//tmMap.system_ctrl.b.cpu_en = 0;				
	//serial.write(tmMap.system_ctrl);
	//serial.run();

	serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
	serial.run();
	serial.dequeue(temp_read_result);

	serial.read(tmMap.ftm_ft_status);
	serial.run();
	serial.dequeue(temp_read_result);
	lwait(1 MSEC);

	sp100mi( VBB1_SPU_GP, SP_MV_1X, SP_MI_1X, 40, 13.0 ); //Measure current going into VBB at 12V when none of the OUTX are turned on
	groupgetresults(PreCheck_I_VBB_12V_OUTX_OFF, NUM_SITES);

	lwait(1 MSEC);
	//Debug test for Federico, we want to measure the current while the output is still at VBB, this only happens briefly after switching from the ls enabled to high side enabled
	//if(0)
	//{
	//	tmMap.system_ctrl.b.cpu_en = 1;					//Enable CPU
	//	tmMap.ana_test3.b.pwm_tm_en = 1;				//Enter PWM Testmode by setting pwm_tm_en to 1
	//	
	//	tmMap.ana_test3.b.pwm_hs_0 = 0;					//When you close the high side, you should see the OUTX go to VBB
	//	tmMap.ana_test3.b.pwm_hs_1 = 0;					//When you close the low side, you should see the OUTX go to 0V
	//	tmMap.ana_test3.b.pwm_hs_2 = 0;

	//	tmMap.ana_test3.b.pwm_ls_0 = 0;					//I think that this turns on OUTA but it might be OUTC, need to check -TB
	//	tmMap.ana_test3.b.pwm_ls_1 = 0;
	//	tmMap.ana_test3.b.pwm_ls_2 = 0;

	//	serial.write(tmMap.ana_test3);
	//	serial.write(tmMap.system_ctrl);
	//	serial.run();
	//	lwait(2 MSEC);

	//	tmMap.ana_test3.b.pwm_ls_0 = 1;
	//	serial.write(tmMap.ana_test3);
	//	serial.run();

	//	tmMap.ana_test3.b.pwm_ls_0 = 0;
	//	tmMap.ana_test3.b.pwm_hs_0 = 1;	
	//	serial.write(tmMap.ana_test3);
	//	serial.run();
	//	lwait(1 MSEC);

	//}

	//NOTE!
	//MAKE SURE THAT YOU DON'T TURN ON THE HIGH SIDE AND LOW SIDE AT THE SAME TIME FOR ONE OUTPUT
	//IE: DON'T DO THIS:	pwm_hs_0 = 1
	//						pwm_ls_0 = 1

	//Additional settings from Federico as of 9/11/2023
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
	lwait(2 MSEC);

	tmMap.ana_test3.b.pwm_ls_0 = 0;
	tmMap.ana_test3.b.pwm_hs_0 = 1;
	serial.write(tmMap.ana_test3);
	serial.run();

	//OUTPUT_STATUS();//will output the current OUTX settings

	sp100mi( VBB1_SPU_GP, SP_MV_1X, SP_MI_1X, 40, 13.0 ); //Measure current going into VBB at 5V with OUTA high
	groupgetresults(PreCheck_I_VBB_12V_OUTX_ON[0], NUM_SITES);

	tmMap.ana_test3.b.pwm_hs_0 = 0;					//When you close the high side, you should see the OUTX go to VBB
	tmMap.ana_test3.b.pwm_hs_1 = 0;					//When you close the low side, you should see the OUTX go to 0V
	tmMap.ana_test3.b.pwm_hs_2 = 0;

	tmMap.ana_test3.b.pwm_ls_0 = 1;					//OutA
	tmMap.ana_test3.b.pwm_ls_1 = 1;					//OutB
	tmMap.ana_test3.b.pwm_ls_2 = 1;					//OutC

	serial.write(tmMap.ana_test3);
	serial.run();
	lwait(2 MSEC);

	tmMap.ana_test3.b.pwm_ls_1 = 0;
	tmMap.ana_test3.b.pwm_hs_1 = 1;
	serial.write(tmMap.ana_test3);
	serial.run();

	//OUTPUT_STATUS();//will output the current OUTX settings

	sp100mi( VBB1_SPU_GP, SP_MV_1X, SP_MI_1X, 40, 13.0 ); //Measure current going into VBB at 5V with OUTB high
	groupgetresults(PreCheck_I_VBB_12V_OUTX_ON[1], NUM_SITES);

	tmMap.ana_test3.b.pwm_hs_0 = 0;					//When you close the high side, you should see the OUTX go to VBB
	tmMap.ana_test3.b.pwm_hs_1 = 0;					//When you close the low side, you should see the OUTX go to 0V
	tmMap.ana_test3.b.pwm_hs_2 = 0;

	tmMap.ana_test3.b.pwm_ls_0 = 1;					//OutA
	tmMap.ana_test3.b.pwm_ls_1 = 1;					//OutB
	tmMap.ana_test3.b.pwm_ls_2 = 1;					//OutC

	serial.write(tmMap.ana_test3);
	serial.run();
	lwait(2 MSEC);

	//OUTPUT_STATUS();//will output the current OUTX settings

	tmMap.ana_test3.b.pwm_ls_2 = 0;
	tmMap.ana_test3.b.pwm_hs_2 = 1;
	serial.write(tmMap.ana_test3);
	serial.run();

	sp100mi( VBB1_SPU_GP, SP_MV_1X, SP_MI_1X, 40, 13.0 ); //Measure current going into VBB at 5V with OUTC high
	groupgetresults(PreCheck_I_VBB_12V_OUTX_ON[2], NUM_SITES);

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

	for(j=0; j<2; j++)//for VREF = 0mA and 5mA
	{
		apu12set(VREF_APU0_GP, APU12_FI, Current_Load[j], APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI ); //Force VREF load to 0mA then 5mA

		for(i=0; i<3; i++)//Each of the voltages for VBB
		{
			sp100set(VBB1_SPU_GP, SP_FV, VREF_VBB[i], SP_100V, SP_100MA ); 
			lwait(3 MSEC);
			apu12mv( VREF_APU0_GP, 20, 13.0 );	//should measure around 1.9Vs
			groupgetresults(PreCheck_V_VREF[i+(3*j)], NUM_SITES); 
		}
	}

	apu12set(VREF_APU0_GP, APU12_OFF, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
	lwait(1 MSEC);

	for(j=0; j<2; j++)//for VREG = 0mA and 5mA
	{
		apu12set(VREG_APU1_GP, APU12_FI, Current_Load[j], APU12_10V, APU12_10MA, APU12_PIN_TO_VI ); //Force VREG to 0mA, the apu is always connected and there is no relay

		for(i=0; i<4; i++)//Each of the voltages for VBB
		{	
			sp100set(VBB1_SPU_GP, SP_FV, VREG_VBB[i], SP_100V, SP_100MA ); 
			lwait(3 MSEC);
			apu12mv( VREG_APU1_GP, 20, 13.0 );	//should measure around 5.5V
			groupgetresults(PreCheck_V_VREG[i+(4*j)], NUM_SITES);
		}
	}

	apu12set(VREG_APU1_GP, APU12_OFF, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
	sp100set(VBB1_SPU_GP, SP_OFF, 0.0, SP_30V, SP_100MA );  
	//apu12set(PWM_APU2_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );

	cbitopen(	CBIT_7_GND_to_SENN_Need_to_close_CBIT_12_as_Well,
				CBIT_8_Disconnect_OUTX_from_buffers_to_use_other_resources,
				CBIT_12_Disconnect_SENP_and_SENN_from_DPINs_and_connect_to_other_resources,
				CBIT_17_Connect_25K_Resistor_to_1ROSC,
				CBIT_33_Connect_a_100Ohm_resistor_between_SENP_and_SENN,
				//CBIT_36_Connect_VBB1_to_22uF_Cap_Disconnect_VBB1_From_VBB2,	//Connect 22uF cap to VBB
				CBIT_41_Connect_APU_to_PWM );
	gpropenk(	GPK7_Connect_SPU_to_VBB1 );  

//	apu12set(CONTACT_ODD_APU, APU12_FV, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );	
//
//	lwait(10 MSEC);  
//	qmsset( QMSA_GP, QMS_5V, QMS_10KHZ );	// QMS on 1.8V VREF
//	lwait(2 MSEC);  
////
//// Now measure I(VBB), I(VBIAS), I(ROSC), and V(VREF) to check the device is functional
//// I(VBB)
//	sp100mi( VBB_SPUD_GP, SP_MV_1X, SP_MI_1X, 40, 13.0 );
//	groupgetresults(precheck_I_vbb_20V, NUM_SITES);
////
//// I(VBIAS)
//	lwait(25 MSEC);	// Needed for current waveform to settle down to DC state
//	apu12mi( VBIAS_APU16_GP, APU12_MI_1X, 40, 13.0 );
//	groupgetresults(precheck_I_vbias_12p5V, NUM_SITES);
//
////
//// V(VREF)
//	qmsmv( QMSA_GP, QMS_PREC, 40, 13.0 );
//	groupgetresults(precheck_V_vref, NUM_SITES);
//// Cleanup
//	qmsset( QMSA_GP, QMS_OFF, QMS_10KHZ );	// QMS on 1.8V VREF
//	
	dpinviset( "PWM", DPIN_OFF, DIG_HI_1p8, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on PWM (SCK) 
	dpinviset( "GPBUF", DPIN_OFF, DIG_HI_1p8, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on GPBUF (SDI) 
	dpinforce( "PWM", "-", DIG_HI_1p8, DIG_LO );
	dpinforce( "GPBUF", "-", DIG_HI_1p8, DIG_LO );
//
//	apu12set(VIN_APU21_GP, APU12_FV, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
//	apu12set(VBIAS_APU16_GP, APU12_FV, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
//	sp100set(VBB_SPUD_GP, SP_FV, 0.0, SP_100V, SP_100MA );
//	lwait(1 MSEC);
//	apu12set(VIN_APU21_GP, APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
//	apu12set(VBIAS_APU16_GP, APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
//	sp100set(VBB_SPUD_GP, SP_OFF, 0.0, SP_100V, SP_100MA );
//	lwait(1 MSEC);
//
//
//	cbitopen(	ROSC_to_NC_or_24p9k_K59, 
//				nFLT_PIN22_to_NC_or_QMSB_K54,
//				VREF_PIN7_to_NC_or_QMSA_K39,
//				VREF_to_NC_or_CAP_K8);  
//	gpropenm(	VBB_PIN11_SPUD_GPM12, 
//				VIN_PIN21_APU21_GPM26); 
//	gpropenk(	VBIAS_PIN16_APU16_GPK17); 

//
// Log results at the end
	msLogResultAll( DSIndex++, PreCheck_I_VBB_12V_OUTX_OFF, NUM_SITES);
	for(i=0; i<3; i++)
		msLogResultAll( DSIndex++, PreCheck_I_VBB_12V_OUTX_ON[i], NUM_SITES);

	for(i=0; i<6; i++)
		msLogResultAll( DSIndex++, PreCheck_V_VREF[i], NUM_SITES);

	for(i=0; i<8; i++)
		msLogResultAll( DSIndex++, PreCheck_V_VREG[i], NUM_SITES);

	if fastBin()	return( msSiteStat( MS_ALL ) );


	CPP_TT_LOGGING(1, 0, DSIndex); // CPP_TT_LOGGING(subtest_code, overall_code, ds_index) See funtion for notes on operation. 

    return( msSiteStat( MS_ALL ) ); // Return w/status
} // END_ETS_PRGFLOW_FUNC

int OUTPUT_STATUS()
{
	int site;

	serial.read(tmMap.ana_test3); 
	serial.run();
	serial.dequeue(temp_read_result);

	FOR_EACH_SITE(site)
	{
		int pwm_tm_en =	(temp_read_result[site] & 0x00002000) >> 13;
		int pwm_hs_2 =	(temp_read_result[site] & 0x00001000) >> 12;
		int pwm_hs_1 =	(temp_read_result[site] & 0x00000800) >> 11;
		int pwm_hs_0 =	(temp_read_result[site] & 0x00000400) >> 10;
		int pwm_ls_2 =	(temp_read_result[site] & 0x00000200) >> 9;
		int pwm_ls_1 =	(temp_read_result[site] & 0x00000100) >> 8;
		int pwm_ls_0 =	(temp_read_result[site] & 0x00000080) >> 7;

		etsprintf("\n\nANA_TEST3_Read_Check Site %d\n",site);
		etsprintf("\npwm_tm_en = %d\n", pwm_tm_en);
		etsprintf("\npwm_hs_2 = %d", pwm_hs_2);
		etsprintf("\npwm_hs_1 = %d", pwm_hs_1);
		etsprintf("\npwm_hs_0 = %d", pwm_hs_0);
		etsprintf("\npwm_ls_2 = %d", pwm_ls_2);
		etsprintf("\npwm_ls_1 = %d", pwm_ls_1);
		etsprintf("\npwm_ls_0 = %d", pwm_ls_0);
	}

	serial.read(tmMap.system_ctrl); 
	serial.run();
	serial.dequeue(temp_read_result);

	FOR_EACH_SITE(site)
	{
		int cpu_en =	(temp_read_result[site] & 0x00000004) >> 2;

		etsprintf("\ncpu_en = %d\n", cpu_en);
	}

tmMap.system_ctrl.b.cpu_en = 1;					//Enable CPU

	return SUCCESS;
}
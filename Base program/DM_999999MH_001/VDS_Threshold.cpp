#include	"includes.h"

int VDS_Thresh(int &DSIndex);
int VDS_Blanking(int &DSIndex);
int VDS_LS_OCP(int &DSIndex);


// Test Function: VDS_Thresh
ETS_PRGFLOW_FUNC VDS_Thresh( int DSIndex, LPCTSTR TestLabel )
{
	CPP_TT_LOGGING(1, 1, DSIndex); // CPP_TT_LOGGING(subtest_code, overall_code, ds_index) See funtion for notes on operation. 

    //////////////////////////////////////
    // Update test numbering information
    SetTestNumber( TestNmbr[DSIndex] );
    SetSubTestNumber( SubTestNmbr[DSIndex] );

	test_block=OVER_CURRENT_PROTECTION_TESTS;
	
	if(1)
	{
		cbitclose(	CBIT_7_GND_to_SENN_Need_to_close_CBIT_12_as_Well,
					CBIT_8_Disconnect_OUTX_from_buffers_to_use_other_resources,
					CBIT_12_Disconnect_SENP_and_SENN_from_DPINs_and_connect_to_other_resources,
					CBIT_16_Connect_APU_to_nFLT_and_disconnect_nFLTBUF,
					CBIT_17_Connect_25K_Resistor_to_1ROSC,
					CBIT_33_Connect_a_100Ohm_resistor_between_SENP_and_SENN, 	//short SENN to SENP
					//CBIT_36_Connect_VBB1_to_22uF_Cap_Disconnect_VBB1_From_VBB2,	//Connect 22uF cap to VBB
					CBIT_49_Connect_VREF_and_VREG_to_GND );

		gprclosek(	GPK7_Connect_SPU_to_VBB1 );
		gprclosem(	GPM3_Connect_SPU_to_nFLT );

		dpinforce( "PWM", "0", DIG_HI_3, DIG_LO ); 
		dpinviset( "PWM", DPIN_LOAD, DIG_HI_3, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on PWM (SCK) 
		dpinforce( "GPBUF", "0", DIG_HI_3, DIG_LO );
		dpinviset( "GPBUF", DPIN_LOAD, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on GPBUF (SDS)

		sp100set(VBB1_SPU_GP, SP_FV, 12, SP_100V, SP_500MA ); //typically power up VBB on the part to 12V 
		apu12set( VREF_APU0_GP, APU12_FV, 1.9, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI ); // Trying to make the device stay in test mode
		dpinforce( "PWM", "1", DIG_HI_3, DIG_LO );
		dpinforce( "GPBUF", "1", DIG_HI_3, DIG_LO );
		lwait(20 MSEC);
		
		VDS_Thresh( DSIndex );
		//VDS_Blanking( DSIndex );
		//VDS_LS_OCP( DSIndex );

		//Cleanup
		apu12set( VREF_APU0_GP, APU12_FV, 1.9, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI ); // Trying to make the device stay in test mode
		lwait(1 MSEC);
		apu12set( VREF_APU0_GP, APU12_OFF, 0.0, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI ); // Trying to make the device stay in test mode


		sp100set( VBB1_SPU_GP, SP_FV, 0.0, SP_100V, SP_500MA ); //Turn off VBB
		lwait(2 MSEC);

		dpinforce( "PWM", "-", DIG_HI_1p8, DIG_LO );
		dpinviset( "PWM", DPIN_OFF, DIG_HI_1p8, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF);	//Pullup on PWM (SCK) 
		dpinforce( "GPBUF", "-", DIG_HI_3, DIG_LO );
		dpinviset( "GPBUF", DPIN_OFF, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on GPBUF (SDS)

		sp100set( VBB1_SPU_GP, SP_OFF, 0.0, SP_100V, SP_500MA ); //Turn off VBB

		gpropenk(	GPK7_Connect_SPU_to_VBB1 );
		gpropenm(	GPM3_Connect_SPU_to_nFLT );

		cbitopen(	CBIT_7_GND_to_SENN_Need_to_close_CBIT_12_as_Well,
					CBIT_8_Disconnect_OUTX_from_buffers_to_use_other_resources,
					CBIT_12_Disconnect_SENP_and_SENN_from_DPINs_and_connect_to_other_resources,
					CBIT_16_Connect_APU_to_nFLT_and_disconnect_nFLTBUF,
					CBIT_17_Connect_25K_Resistor_to_1ROSC,
					CBIT_33_Connect_a_100Ohm_resistor_between_SENP_and_SENN, 	//short SENN to SENP
					//CBIT_36_Connect_VBB1_to_22uF_Cap_Disconnect_VBB1_From_VBB2,	//Connect 22uF cap to VBB
					CBIT_49_Connect_VREF_and_VREG_to_GND );

		CPP_TT_LOGGING(1, 0, DSIndex); // CPP_TT_LOGGING(subtest_code, overall_code, ds_index) See funtion for notes on operation.
	}
	
	return( msSiteStat( MS_ALL ) ); // Return w/status
} // END_ETS_PRGFLOW_FUNC

int VDS_Thresh(int &DSIndex)
{
	RESULTS_STR			result[NUM_SITES],
						VDS_Threshold_chA_LS_Rise[NUM_SITES],		VDS_Threshold_chB_LS_Rise[NUM_SITES],		VDS_Threshold_chC_LS_Rise[NUM_SITES],
						VDS_Threshold_chA_HS_Rise[NUM_SITES],		VDS_Threshold_chB_HS_Rise[NUM_SITES],		VDS_Threshold_chC_HS_Rise[NUM_SITES],
						Over_Current_Protection_LS_chA[NUM_SITES],	Over_Current_Protection_LS_chB[NUM_SITES],	Over_Current_Protection_LS_chC[NUM_SITES],
						Over_Current_Protection_HS_chA[NUM_SITES],	Over_Current_Protection_HS_chB[NUM_SITES],	Over_Current_Protection_HS_chC[NUM_SITES];

	double				VDS_Rise_Thresh = 0.1,	//0.1mV
						VDS_Rise_Thresh_HS = 0.1;

	int					site;

//////////////////////////////////////////////////////////////////////////////////////////
//Low Side OUTA

	//if(temperature == HOT || temperature == COLD)
	//{
	//	sp100set(VBB1_SPU_GP, SP_FV, 0.0, SP_100V, SP_500MA ); //typically power up VBB on the part to 12V 
	//	lwait(10 MSEC);
	//	sp100set(VBB1_SPU_GP, SP_FV, 12, SP_100V, SP_500MA ); //typically power up VBB on the part to 12V
	//	lwait(15 MSEC);

	//	serial.write(0x84, 0xFEED);
	//	serial.write(0x84, 0xDACE); 
	//	serial.run();
	//	lwait(1 MSEC);
	//}

	//serial.write(0x84, 0xFEED);
	//serial.write(0x84, 0xDACE); 
	//serial.run();
	//lwait(1 MSEC);

	//serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
	//serial.run();
	//serial.dequeue(temp_read_result);

	//Write_NVM_Registers(NVM_REG_Writes);			// Enable OCP

	//sp100set( VBB1_SPU_GP, SP_FV, 0.0, SP_10V, SP_2A ); 
	//lwait(30 MSEC);
	sp100set( VBB1_SPU_GP, SP_FV, 10, SP_10V, SP_2A );
	lwait(30 MSEC);

	serial.write(0x84, 0xFEED);
	serial.write(0x84, 0xDACE); 
	serial.run();
	lwait(10 MSEC);

	hcmuxon( MPU_HCM13_GP, HCMxA_Relay, HCMUX_RESET_ON, HCMUX_WAIT_OFF );	//Connect high side of MPU to OUTA

	tmMap.ftm_ft_en.b.vds_en = 0;				// Disable VDS fault
	serial.write(tmMap.ftm_ft_en);
	serial.run();

	if(temperature == HOT || temperature == COLD)
		lwait(30 MSEC);

	serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
	serial.run();
	serial.dequeue(temp_read_result);

	//serial.read(tmMap.nvm_cfg_12);				//Make sure that OCP is set high
	//serial.run();
	//serial.dequeue(temp_read_result);
	//if(temp_read_result[0] != 0x04000000)
	//	lwait( 10000 MSEC );

	serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
	serial.run();
	serial.dequeue(temp_read_result);

	tmMap.dft_ctrl0.b.nc0_dft_en = 1;			// Connect DMUX0 to NC0
	serial.write(tmMap.dft_ctrl0);
	serial.run();

	if(temperature == HOT || temperature == COLD)
		lwait(30 MSEC);

	serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
	serial.run();
	serial.dequeue(temp_read_result);

	tmMap.dft_dmux.b.dmux0_sel = 88;			// digital input: vds_ocp_ls_ai[ 0 ], OUTA
	serial.write(tmMap.dft_dmux);
	serial.run();
	lwait(1 MSEC);

	if(temperature == HOT || temperature == COLD)
		lwait(30 MSEC);

	serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
	serial.run();
	serial.dequeue(temp_read_result);

	tmMap.ana_test3.b.tm_ocp_div3 = 1;			// - Test mode to reduce OCP limit threshold from 6A to 2A. Keeps all half bridges enabled when set to 1
	tmMap.ana_test3.b.pwm_ls_0 = 1;				// - LS OUTA
	tmMap.ana_test3.b.pwm_ls_1 = 1;				// - LS OUTB
	tmMap.ana_test3.b.pwm_ls_2 = 1;				// - LS OUTC
	tmMap.ana_test3.b.pwm_hs_0 = 0;				// - HS OUTA
	tmMap.ana_test3.b.pwm_hs_1 = 0;				// - HS OUTB
	tmMap.ana_test3.b.pwm_hs_2 = 0;				// - HS OUTC
	tmMap.ana_test3.b.pwm_tm_en = 1;			// - Enter PWM test mode
	serial.write(tmMap.ana_test3);
	serial.run();

	if(0)
	{
		tmMap.nvm_cfg_0.b.nfltDis = 0;
		tmMap.nvm_cfg_12.b.ocpEnable = 1;
		serial.write(tmMap.nvm_cfg_0);
		serial.write(tmMap.nvm_cfg_12);
		serial.run();
	}

	if(temperature == HOT || temperature == COLD)
		lwait(30 MSEC);

	serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
	serial.run();
	serial.dequeue(temp_read_result);

	tmMap.ftm_ft_en.b.vds_en = 1;
	serial.write(tmMap.ftm_ft_en);
	serial.run();

	//if(temperature == HOT || temperature == COLD)
	//	lwait(30 MSEC);

	//FOR_EACH_SITE(site)
	//{
	//	if(temp_read_result[site] != 2)
	//	{
	//		sp100set( VBB1_SPU_GP, SP_FV, 0.0, SP_10V, SP_2A ); 
	//		lwait(30 MSEC);
	//		sp100set( VBB1_SPU_GP, SP_FV, 12.0, SP_30V, SP_100MA );
	//		lwait(30 MSEC);

	//		serial.write(0x84, 0xFEED);
	//		serial.write(0x84, 0xDACE); 
	//		serial.run();
	//		lwait(1 MSEC);
	//	}
	//}
	//cbitclose(	CBIT_34_Connect_APUs_to_CA_CB_and_CC);

	mcuconnect( MCU_CH0, "GROUP%d, GROUP%d, GROUP%d", MPU_GP, NC0_APU6_GP, VBB_VREG_SPU_GP);

	apu12set(NC0_APU6_GP, APU12_FI, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI ); //Force current on NC0 to 0 to measure the voltage
	sp100set(VBB_VREG_SPU_GP, SP_FI, 0, SP_30V, SP_100MA ); //Force 0 current on nFLT to measure the voltage when it comes up for the blanking time
	mpuset( MPU_GP, MPU_FIAWG_HI_CHAN, MPU_40V_4A, 0, 4.0, 0 );
	lwait(1 MSEC);

	mpuadcmode( MPU_GP, MPU_MV, 1 );								//OUTA
	apu12adcmode( NC0_APU6_GP, APU12_MV, 1 );						//NC0
	sp100adcmode( VBB_VREG_SPU_GP, SP_MV_1X, SP_MI_OFF, 1 );		//nFLT

	if(temperature == COLD)
	{
		mpuawgselect( MPU_GP, "VDS_Thresh_4A_Cold_Ramp_AWG", 1, (sizeof(VDS_Thresh_3A_Ramp_AWG_Data)/sizeof(double)), 0 );
		lwait(3 MSEC);
		mcurun( VDS_Thresh_4A_Cold_Ramp_SEQ, MCU_NODIGITAL );	//run pattern	
	}
	else
	{
		mpuawgselect( MPU_GP, "VDS_Thresh_3A_Ramp_AWG", 1, (sizeof(VDS_Thresh_3A_Ramp_AWG_Data)/sizeof(double)), 0 );
		lwait(3 MSEC);
		mcurun( VDS_Thresh_3A_Ramp_SEQ, MCU_NODIGITAL );	//run pattern
	}	

	apu12set(NC0_APU6_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI ); //Force current on NC0 to 0 to measure the voltage
	mpuset( MPU_GP, MPU_OFF, MPU_40V_4A, 0, 3.5, 0 );
	lwait(1 MSEC);

	blockread(MPU_GP,sizeof(VDS_Thresh_3A_Ramp_AWG_Data)/sizeof(double));
	blockread(VBB_VREG_SPU_GP,sizeof(VDS_Thresh_3A_Ramp_AWG_Data)/sizeof(double));	//check nFLT for blanking time

	namearray( "OUTA_VDS_Thresh"	, NAMEARRAY_APU12ADC	, NC0_APU6_GP		, 1 );							//initialize array for measuring Voltage on NC0
	namearray( "OUTA_2A_Ramp"		, NAMEARRAY_MPUADC		, MPU_GP			, 1 );

	whereat( "OUTA_VDS_Thresh", 1, 200, VDS_Rise_Thresh );	//search apu for when the Voltage starts
	groupgetresults( result, NUM_SITES );	

	if(result[1].value <= 2)
		lwait(1 MSEC);

	FOR_EACH_SITE( site )
	{
		VDS_Threshold_chA_LS_Rise[site].value = VDS_Thresh_3A_Ramp_AWG_Data[(int)result[site].value];
		msLogResult( site, DSIndex,		VDS_Threshold_chA_LS_Rise[site].value);
	}
	DSIndex++;
	SetSubTestNumber( SubTestNmbr[DSIndex] ); 

//////////////////////////////////////////////////////////////////////////////////////////
//High Side OUTA
	if( dsc == AB || dsc == AC || dsc == AD || dsc == BA)
	{
		serial.write(0x84, 0xFEED);
		serial.write(0x84, 0xDACE); 
		serial.run();
		lwait(1 MSEC);

		tmMap.dft_ctrl0.b.nc0_dft_en = 1;			// Connect DMUX0 to NC0
		serial.write(tmMap.dft_ctrl0);
		serial.run();

		tmMap.dft_dmux.b.dmux0_sel = 91;			// digital input: vds_ocp_hs_ai[ 0 ], OUTA
		serial.write(tmMap.dft_dmux);
		serial.run();
		lwait(1 MSEC);

		tmMap.ana_test3.b.tm_ocp_div3 = 1;			// lower the OCP threshold by 3 and dissipate less power
		serial.write(tmMap.ana_test3);
		serial.run();
		lwait(1 MSEC);

		tmMap.ftm_ft_en.b.vds_en = 1;				
		serial.write(tmMap.ftm_ft_en);
		serial.run();

		cbitclose(	CBIT_9_SPU_to_CA,
					CBIT_48_Connect_APU_To_OP_AMP_Loop_And_connect_SPU_to_OUTA ); //Connect LS of SPU to OUTA

		hcmuxon( MPUH_HCM12_GP, HCMxA_Relay, HCMUX_RESET_ON, HCMUX_WAIT_OFF );	//Connect HS of MPU to VBB 

		gprclosek(	GPK15_MPU88_90_HIGHSIDE_HCM13_5_LOWSIDE_HCM13_5,	//connect LS of MPU to the HCMUX
					GPK17_MPU89_91_HIGHSIDE_HCM1_8_LOWSIDE_HCM1_8,		//connect LS of MPU to the HCMUX
					GPK19_MPUL88_90_to_GND_or_DIF,						//disconnect low side of MPU from ground (S1 and S3)
					GPK20_MPUL89_91_to_GND_or_DIF,						//disconnect low side of MPU from ground (S2 and S4)
					GPK26_SPUL3_31_to_GND_or_DIF,						//disconnect low side of SPU from ground (S1 and S3)
					GPK32_SPUL11_39_to_GND_or_DIF );					//disconnect low side of SPU from ground (S2 and S4)
		lwait(3 MSEC);

		sp100set(OUTA_SPU3_GP, SP_FV, 5, SP_30V, SP_100MA ); //Force 5V between OUTA and CA
		lwait(1 MSEC);

		tmMap.ana_test3.b.pwm_ls_0 = 0;				// - LS OUTA
		tmMap.ana_test3.b.pwm_ls_1 = 1;				// - LS OUTB
		tmMap.ana_test3.b.pwm_ls_2 = 1;				// - LS OUTC
		tmMap.ana_test3.b.pwm_hs_0 = 1;				// - HS OUTA
		tmMap.ana_test3.b.pwm_hs_1 = 0;				// - HS OUTB
		tmMap.ana_test3.b.pwm_hs_2 = 0;				// - HS OUTC
		tmMap.ana_test3.b.pwm_tm_en = 1;			// - Enter PWM test mode
		serial.write(tmMap.ana_test3);
		serial.run();

		serial.read(tmMap.ftm_ft_status); //
		serial.run();
		serial.dequeue(temp_read_result);

		mcuconnect( MCU_CH0, "GROUP%d, GROUP%d, GROUP%d", MPU_GP, NC0_APU6_GP, VBB_VREG_SPU_GP);
		mpuset(	MPU_GP, MPU_FIAWG_HI_CHAN, MPU_40V_4A, 0, 4.0, 0 );
		apu12set( NC0_APU6_GP, APU12_FI, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI ); //Force current on NC0 to 0 to measure the voltage

		lwait(1 MSEC);

		mpuadcmode( MPU_GP, MPU_MV, 1 );								//OUTA
		apu12adcmode( NC0_APU6_GP, APU12_MV, 1 );						//NC0
		sp100adcmode( VBB_VREG_SPU_GP, SP_MV_1X, SP_MI_OFF, 1 );		//nFLT

		if(temperature == COLD)
		{
			mpuawgselect( MPU_GP, "VDS_Thresh_4A_Cold_Ramp_AWG", 1, (sizeof(VDS_Thresh_3A_Ramp_AWG_Data)/sizeof(double)), 0 );
			lwait(3 MSEC);
			mcurun( VDS_Thresh_4A_Cold_Ramp_SEQ, MCU_NODIGITAL );	//run pattern	
		}
		else
		{
			mpuawgselect( MPU_GP, "VDS_Thresh_3A_Ramp_AWG", 1, (sizeof(VDS_Thresh_3A_Ramp_AWG_Data)/sizeof(double)), 0 );
			lwait(3 MSEC);
			mcurun( VDS_Thresh_3A_Ramp_SEQ, MCU_NODIGITAL );	//run pattern
		}

		sp100set(	OUTA_SPU3_GP, SP_OFF, 0, SP_30V, SP_100MA ); //Turn off the 5V between OUTA and CA
		apu12set(	NC0_APU6_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );	//Force current on NC0 to 0 to measure the voltage
		mpuset(		MPU_GP, MPU_OFF, MPU_40V_4A, 0, 3.5, 0 );
		lwait(1 MSEC);

		cbitopen(	CBIT_9_SPU_to_CA,
					CBIT_48_Connect_APU_To_OP_AMP_Loop_And_connect_SPU_to_OUTA ); //Connect LS of SPU to OUTA

		gpropenk(	GPK15_MPU88_90_HIGHSIDE_HCM13_5_LOWSIDE_HCM13_5,	//disconnect LS of MPU from the HCMUX
					GPK17_MPU89_91_HIGHSIDE_HCM1_8_LOWSIDE_HCM1_8,		//disconnect LS of MPU from the HCMUX
					GPK26_SPUL3_31_to_GND_or_DIF,
					GPK32_SPUL11_39_to_GND_or_DIF );

		blockread(MPU_GP,sizeof(VDS_Thresh_3A_Ramp_AWG_Data)/sizeof(double));
		blockread(VBB_VREG_SPU_GP,sizeof(VDS_Thresh_3A_Ramp_AWG_Data)/sizeof(double));

		dspfreedata_all();
		freedata_all();

		namearray( "OUTA_VDS_HS_Thresh"	, NAMEARRAY_APU12ADC		, NC0_APU6_GP		, 1 );					//initialize array for measuring Voltage on NC0
		namearray( "OUTA_HS_1A_Ramp"	, NAMEARRAY_MPUADC			, MPU_GP			, 1 );
		//namearray( "nFLT Voltage"		, NAMEARRAY_SP100_VADC		, VBB_VREG_SPU_GP	, 1 );					//initialize array for measuring Voltage on nFLT

		whereat( "OUTA_VDS_HS_Thresh", 1, 180, VDS_Rise_Thresh_HS );	//search apu for when the Voltage starts
		groupgetresults( result, NUM_SITES );	

		if(result[1].value <= 2)
			lwait(1 MSEC);

		FOR_EACH_SITE( site )
		{
			VDS_Threshold_chA_HS_Rise[site].value = -1 * VDS_Thresh_N1A_Ramp_AWG_Data[(int)result[site].value];
			msLogResult( site, DSIndex,		VDS_Threshold_chA_HS_Rise[site].value);
		}
		DSIndex++;
		SetSubTestNumber( SubTestNmbr[DSIndex] ); 

	}
	else
	{
		DSIndex++;
		SetSubTestNumber( SubTestNmbr[DSIndex] ); 
	}

	hcmuxoff( MPU_HCM13_GP, HCMxA_Relay, HCMUX_WAIT_ON);	//Disconnect high side of MPU from OUTA
	hcmuxoff( MPUH_HCM12_GP, HCMxA_Relay, HCMUX_WAIT_ON);	//Disconnect low side of MPU from VBB
	gpropenk( GPK19_MPUL88_90_to_GND_or_DIF,				//Connect low side of MPU to ground (S1 and S3)
			  GPK20_MPUL89_91_to_GND_or_DIF);				//Connect low side of MPU to ground (S2 and S4)


	lwait(1 MSEC);
//////////////////////////////////////////////////////////////////////////////////////////
//Low Side OUTB
	hcmuxon( MPU_HCM13_GP, HCMxB_Relay, HCMUX_RESET_ON, HCMUX_WAIT_OFF );	//Connect high side of MPU to OUTB

	if( dsc == AB || dsc == AC || dsc == AD || dsc == BA)
	{
		serial.write(0x84, 0xFEED);
		serial.write(0x84, 0xDACE); 
		serial.run();
		lwait(1 MSEC);

		serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
		serial.run();
		serial.dequeue(temp_read_result);

		tmMap.ftm_ft_en.b.vds_en = 0;				// Disable VDS fault
		serial.write(tmMap.ftm_ft_en);
		serial.run();

		tmMap.nvm_cfg_12.b.ocpEnable = 1;			// Enable OCP
		serial.write(tmMap.nvm_cfg_12);
		serial.run();
		lwait(1 MSEC);

		if(temperature == HOT || temperature == COLD)
			lwait(30 MSEC);

		serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
		serial.run();
		serial.dequeue(temp_read_result);

		serial.read(tmMap.nvm_cfg_12);				//Make sure that OCP is set high
		serial.run();
		serial.dequeue(temp_read_result);
		//if(temp_read_result[0] != 0x04000000)
		//	lwait( 10000 MSEC );

		serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
		serial.run();
		serial.dequeue(temp_read_result);

		tmMap.dft_ctrl0.b.nc0_dft_en = 1;			// Connect DMUX0 to NC0
		serial.write(tmMap.dft_ctrl0);
		serial.run();

		serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
		serial.run();
		serial.dequeue(temp_read_result);

	}

	serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
	serial.run();
	serial.dequeue(temp_read_result);


	tmMap.dft_dmux.b.dmux0_sel = 89;			// digital input: vds_ocp_ls_ai[ 1 ], OUTB
	serial.write(tmMap.dft_dmux);
	serial.run();

	tmMap.ana_test3.b.pwm_ls_0 = 1;				// - LS OUTA
	tmMap.ana_test3.b.pwm_ls_1 = 1;				// - LS OUTB
	tmMap.ana_test3.b.pwm_ls_2 = 1;				// - LS OUTC
	tmMap.ana_test3.b.pwm_hs_0 = 0;				// - HS OUTA
	tmMap.ana_test3.b.pwm_hs_1 = 0;				// - HS OUTB
	tmMap.ana_test3.b.pwm_hs_2 = 0;				// - HS OUTC
	tmMap.ana_test3.b.pwm_tm_en = 1;			// - Enter PWM test mode
	serial.write(tmMap.ana_test3);
	serial.run();
	lwait(1 MSEC);

	serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
	serial.run();
	serial.dequeue(temp_read_result);

	mcuconnect( MCU_CH0, "GROUP%d, GROUP%d", MPU_GP, NC0_APU6_GP);

	apu12set(NC0_APU6_GP, APU12_FI, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI ); //Force current on NC0 to 0 to measure the voltage
	mpuset( MPU_GP, MPU_FIAWG_HI_CHAN, MPU_40V_4A, 0, 4.0, 0 );
	mpuadcmode( MPU_GP, MPU_MV, 1 );								//OUTB
	apu12adcmode( NC0_APU6_GP, APU12_MV, 1 );						//NC0

	if(temperature == COLD)
	{
		mpuawgselect( MPU_GP, "VDS_Thresh_4A_Cold_Ramp_AWG", 1, (sizeof(VDS_Thresh_3A_Ramp_AWG_Data)/sizeof(double)), 0 );
		lwait(3 MSEC);
		mcurun( VDS_Thresh_4A_Cold_Ramp_SEQ, MCU_NODIGITAL );	//run pattern	
	}
	else
	{
		mpuawgselect( MPU_GP, "VDS_Thresh_3A_Ramp_AWG", 1, (sizeof(VDS_Thresh_3A_Ramp_AWG_Data)/sizeof(double)), 0 );
		lwait(3 MSEC);
		mcurun( VDS_Thresh_3A_Ramp_SEQ, MCU_NODIGITAL );	//run pattern
	}

	apu12set(NC0_APU6_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI ); //Force current on NC0 to 0 to measure the voltage
	mpuset( MPU_GP, MPU_OFF, MPU_40V_4A, 0, 2.5, 0 );
	lwait(1 MSEC);

	blockread(MPU_GP,sizeof(VDS_Thresh_3A_Ramp_AWG_Data)/sizeof(double));

	namearray( "OUTB_VDS_Thresh" , NAMEARRAY_APU12ADC,		NC0_APU6_GP , 1 );							//initialize array for measuring Voltage on NC0
	namearray( "OUTB_2A_Ramp" , NAMEARRAY_MPUADC,	MPU_GP , 1 );

	whereat( "OUTB_VDS_Thresh", 1, 200, VDS_Rise_Thresh );	//search apu for when the Voltage starts
	groupgetresults( result, NUM_SITES );	

	FOR_EACH_SITE( site )
	{
		VDS_Threshold_chB_LS_Rise[site].value = VDS_Thresh_3A_Ramp_AWG_Data[(int)result[site].value];
		msLogResult( site, DSIndex,		VDS_Threshold_chB_LS_Rise[site].value);
	}
	DSIndex++;
	SetSubTestNumber( SubTestNmbr[DSIndex] ); 

//////////////////////////////////////////////////////////////////////////////////////////
//High Side OUTB
	if( dsc == AB || dsc == AC || dsc == AD || dsc == BA)
	{

		serial.write(0x84, 0xFEED);
		serial.write(0x84, 0xDACE); 
		serial.run();
		lwait(10 MSEC);

		serial.write(0x84, 0xFEED);
		serial.write(0x84, 0xDACE); 
		serial.run();
		lwait(1 MSEC);

		tmMap.dft_ctrl0.b.nc0_dft_en = 1;			// Connect DMUX0 to NC0
		serial.write(tmMap.dft_ctrl0);
		serial.run();

		tmMap.dft_dmux.b.dmux0_sel = 92;			// digital input: vds_ocp_hs_ai[ 1 ], OUTB
		serial.write(tmMap.dft_dmux);
		serial.run();
		lwait(1 MSEC);

		tmMap.ana_test3.b.tm_ocp_div3 = 1;			// lower the OCP threshold by 3 and dissipate less power
		serial.write(tmMap.ana_test3);
		serial.run();
		lwait(1 MSEC);

		tmMap.ftm_ft_en.b.vds_en = 1;				
		serial.write(tmMap.ftm_ft_en);
		serial.run();

		cbitclose(	CBIT_10_SPU_to_CB,
					CBIT_13_Connect_SPULS_to_OUTB_Need_to_close_cbit_8_first ); //Connect LS of SPU to OUTB

		hcmuxon( MPUH_HCM12_GP, HCMxA_Relay, HCMUX_RESET_ON, HCMUX_WAIT_OFF );	//Connect HS of MPU to VBB 

		gprclosek(	GPK15_MPU88_90_HIGHSIDE_HCM13_5_LOWSIDE_HCM13_5,	//connect LS of MPU to the HCMUX
					GPK17_MPU89_91_HIGHSIDE_HCM1_8_LOWSIDE_HCM1_8,		//connect LS of MPU to the HCMUX
					GPK19_MPUL88_90_to_GND_or_DIF,						//disconnect low side of MPU from ground (S1 and S3)
					GPK20_MPUL89_91_to_GND_or_DIF,						//disconnect low side of MPU from ground (S2 and S4)
					GPK26_SPUL3_31_to_GND_or_DIF,
					GPK32_SPUL11_39_to_GND_or_DIF );
		lwait(3 MSEC);



		sp100set(OUTB_SPU3_GP, SP_FV, 5, SP_30V, SP_100MA ); //Force 5V between OUTB and CB
		lwait(1 MSEC);

		tmMap.ana_test3.b.pwm_ls_0 = 1;				// - LS OUTA
		tmMap.ana_test3.b.pwm_ls_1 = 0;				// - LS OUTB
		tmMap.ana_test3.b.pwm_ls_2 = 1;				// - LS OUTC
		tmMap.ana_test3.b.pwm_hs_0 = 0;				// - HS OUTA
		tmMap.ana_test3.b.pwm_hs_1 = 1;				// - HS OUTB
		tmMap.ana_test3.b.pwm_hs_2 = 0;				// - HS OUTC
		tmMap.ana_test3.b.pwm_tm_en = 1;			// - Enter PWM test mode
		serial.write(tmMap.ana_test3);
		serial.run();

		mcuconnect( MCU_CH0, "GROUP%d, GROUP%d, GROUP%d", MPU_GP, NC0_APU6_GP, VBB_VREG_SPU_GP);
		mpuset(	MPU_GP, MPU_FIAWG_HI_CHAN, MPU_40V_4A, 0, 4.0, 0 );
		apu12set( NC0_APU6_GP, APU12_FI, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI ); //Force current on NC0 to 0 to measure the voltage

		lwait(1 MSEC);

		mpuadcmode( MPU_GP, MPU_MV, 1 );								//OUTB
		apu12adcmode( NC0_APU6_GP, APU12_MV, 1 );						//NC0
		sp100adcmode( VBB_VREG_SPU_GP, SP_MV_1X, SP_MI_OFF, 1 );		//nFLT

		if(temperature == COLD)
		{
			mpuawgselect( MPU_GP, "VDS_Thresh_4A_Cold_Ramp_AWG", 1, (sizeof(VDS_Thresh_3A_Ramp_AWG_Data)/sizeof(double)), 0 );
			lwait(3 MSEC);
			mcurun( VDS_Thresh_4A_Cold_Ramp_SEQ, MCU_NODIGITAL );	//run pattern	
		}
		else
		{
			mpuawgselect( MPU_GP, "VDS_Thresh_3A_Ramp_AWG", 1, (sizeof(VDS_Thresh_3A_Ramp_AWG_Data)/sizeof(double)), 0 );
			lwait(3 MSEC);
			mcurun( VDS_Thresh_3A_Ramp_SEQ, MCU_NODIGITAL );	//run pattern
		}

		sp100set(	OUTB_SPU3_GP, SP_OFF, 0, SP_30V, SP_100MA ); //Turn off the 5V between OUTB and CB
		apu12set(	NC0_APU6_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );	//Force current on NC0 to 0 to measure the voltage
		mpuset(		MPU_GP, MPU_OFF, MPU_40V_4A, 0, 3.5, 0 );
		lwait(1 MSEC);

		cbitopen(	CBIT_10_SPU_to_CB,
					CBIT_13_Connect_SPULS_to_OUTB_Need_to_close_cbit_8_first ); //Connect LS of SPU to OUTB

		gpropenk(	GPK26_SPUL3_31_to_GND_or_DIF,
					GPK32_SPUL11_39_to_GND_or_DIF );
		lwait(3 MSEC);

		blockread(MPU_GP,sizeof(VDS_Thresh_3A_Ramp_AWG_Data)/sizeof(double));
		blockread(VBB_VREG_SPU_GP,sizeof(VDS_Thresh_3A_Ramp_AWG_Data)/sizeof(double));

		namearray( "OUTB_VDS_HS_Thresh"	, NAMEARRAY_APU12ADC		, NC0_APU6_GP		, 1 );					//initialize array for measuring Voltage on NC0
		namearray( "OUTB_HS_1A_Ramp"	, NAMEARRAY_MPUADC			, MPU_GP			, 1 );
		//namearray( "nFLT Voltage"		, NAMEARRAY_SP100_VADC		, VBB_VREG_SPU_GP	, 1 );					//initialize array for measuring Voltage on nFLT

		whereat( "OUTB_VDS_HS_Thresh", 1, 180, VDS_Rise_Thresh_HS );	//search apu for when the Voltage starts
		groupgetresults( result, NUM_SITES );	

		if(result[1].value <= 2)
			lwait(1 MSEC);

		FOR_EACH_SITE( site )
		{
			VDS_Threshold_chB_HS_Rise[site].value = -1 * VDS_Thresh_N1A_Ramp_AWG_Data[(int)result[site].value];
			msLogResult( site, DSIndex,		VDS_Threshold_chB_HS_Rise[site].value);
		}
		DSIndex++;
		SetSubTestNumber( SubTestNmbr[DSIndex] ); 

	}
	else
	{
		DSIndex++;
		SetSubTestNumber( SubTestNmbr[DSIndex] ); 
	}

	hcmuxoff(	MPU_HCM13_GP, HCMxB_Relay, HCMUX_WAIT_ON);			//Disconnect high side of MPU from OUTB
	hcmuxoff(	MPUH_HCM12_GP, HCMxA_Relay, HCMUX_WAIT_ON);			//Disconnect low side of MPU from VBB
	gpropenk(	GPK15_MPU88_90_HIGHSIDE_HCM13_5_LOWSIDE_HCM13_5,	//disconnect LS of MPU from the HCMUX
				GPK17_MPU89_91_HIGHSIDE_HCM1_8_LOWSIDE_HCM1_8,		//disconnect LS of MPU from the HCMUX
				GPK19_MPUL88_90_to_GND_or_DIF,						//Connect low side of MPU to ground (S1 and S3)
				GPK20_MPUL89_91_to_GND_or_DIF);						//Connect low side of MPU to ground (S2 and S4)

	lwait(1 MSEC);
//////////////////////////////////////////////////////////////////////////////////////////
//Low Side OUTC
	hcmuxon( MPU_HCM13_GP, HCMxC_Relay, HCMUX_RESET_ON, HCMUX_WAIT_OFF );	//Connect high side of MPU to OUTC

	if( dsc == AB || dsc == AC || dsc == AD || dsc == BA)
	{
		serial.write(0x84, 0xFEED);
		serial.write(0x84, 0xDACE); 
		serial.run();
		lwait(1 MSEC);

		serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
		serial.run();
		serial.dequeue(temp_read_result);

		tmMap.ftm_ft_en.b.vds_en = 0;				// Disable VDS fault
		serial.write(tmMap.ftm_ft_en);
		serial.run();

		tmMap.nvm_cfg_12.b.ocpEnable = 1;			// Enable OCP
		serial.write(tmMap.nvm_cfg_12);
		serial.run();
		lwait(1 MSEC);

		if(temperature == HOT || temperature == COLD)
			lwait(30 MSEC);

		serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
		serial.run();
		serial.dequeue(temp_read_result);

		serial.read(tmMap.nvm_cfg_12);				//Make sure that OCP is set high
		serial.run();
		serial.dequeue(temp_read_result);
		//if(temp_read_result[0] != 0x04000000)
		//	lwait( 10000 MSEC );

		serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
		serial.run();
		serial.dequeue(temp_read_result);

		tmMap.dft_ctrl0.b.nc0_dft_en = 1;			// Connect DMUX0 to NC0
		serial.write(tmMap.dft_ctrl0);
		serial.run();

		serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
		serial.run();
		serial.dequeue(temp_read_result);

	}

	tmMap.dft_dmux.b.dmux0_sel = 90;			// digital input: vds_ocp_ls_ai[ 2 ], OUTC
	serial.write(tmMap.dft_dmux);
	serial.run();

	tmMap.ana_test3.b.pwm_ls_0 = 1;				// - LS OUTA
	tmMap.ana_test3.b.pwm_ls_1 = 1;				// - LS OUTB
	tmMap.ana_test3.b.pwm_ls_2 = 1;				// - LS OUTC
	tmMap.ana_test3.b.pwm_hs_0 = 0;				// - HS OUTA
	tmMap.ana_test3.b.pwm_hs_1 = 0;				// - HS OUTB
	tmMap.ana_test3.b.pwm_hs_2 = 0;				// - HS OUTC
	tmMap.ana_test3.b.pwm_tm_en = 1;			// - Enter PWM test mode
	serial.write(tmMap.ana_test3);
	serial.run();
	lwait(1 MSEC);

	mcuconnect( MCU_CH0, "GROUP%d, GROUP%d", MPU_GP, NC0_APU6_GP);

	apu12set(NC0_APU6_GP, APU12_FI, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI ); //Force current on NC0 to 0 to measure the voltage
	mpuset( MPU_GP, MPU_FIAWG_HI_CHAN, MPU_40V_4A, 0, 4.0, 0 );
	mpuadcmode( MPU_GP, MPU_MV, 1 );								//OUTC
	apu12adcmode( NC0_APU6_GP, APU12_MV, 1 );						//NC0

	if(temperature == COLD)
	{
		mpuawgselect( MPU_GP, "VDS_Thresh_4A_Cold_Ramp_AWG", 1, (sizeof(VDS_Thresh_3A_Ramp_AWG_Data)/sizeof(double)), 0 );
		lwait(3 MSEC);
		mcurun( VDS_Thresh_4A_Cold_Ramp_SEQ, MCU_NODIGITAL );	//run pattern	
	}
	else
	{
		mpuawgselect( MPU_GP, "VDS_Thresh_3A_Ramp_AWG", 1, (sizeof(VDS_Thresh_3A_Ramp_AWG_Data)/sizeof(double)), 0 );
		lwait(3 MSEC);
		mcurun( VDS_Thresh_3A_Ramp_SEQ, MCU_NODIGITAL );	//run pattern
	}

	apu12set(NC0_APU6_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI ); //Force current on NC0 to 0 to measure the voltage
	mpuset( MPU_GP, MPU_OFF, MPU_40V_4A, 0, 2.5, 0 );

	blockread(MPU_GP,sizeof(VDS_Thresh_3A_Ramp_AWG_Data)/sizeof(double));

	namearray( "OUTC_VDS_Thresh" , NAMEARRAY_APU12ADC,		NC0_APU6_GP , 1 );							//initialize array for measuring Voltage on NC0
	namearray( "OUTC_2A_Ramp" , NAMEARRAY_MPUADC,	MPU_GP , 1 );

	whereat( "OUTC_VDS_Thresh", 1, 200, VDS_Rise_Thresh );	//search apu for when the Voltage starts
	groupgetresults( result, NUM_SITES );	

	FOR_EACH_SITE( site )
	{
		VDS_Threshold_chC_LS_Rise[site].value = VDS_Thresh_3A_Ramp_AWG_Data[(int)result[site].value];
		msLogResult( site, DSIndex,		VDS_Threshold_chC_LS_Rise[site].value);
	}
	DSIndex++;
	SetSubTestNumber( SubTestNmbr[DSIndex] );  

//////////////////////////////////////////////////////////////////////////////////////////
//High Side OUTC
	if( dsc == AB || dsc == AC || dsc == AD || dsc == BA)
	{

		serial.write(0x84, 0xFEED);
		serial.write(0x84, 0xDACE); 
		serial.run();
		lwait(10 MSEC);

		serial.write(0x84, 0xFEED);
		serial.write(0x84, 0xDACE); 
		serial.run();
		lwait(10 MSEC);

		serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
		serial.run();
		serial.dequeue(temp_read_result);

		tmMap.dft_ctrl0.b.nc0_dft_en = 1;			// Connect DMUX0 to NC0
		serial.write(tmMap.dft_ctrl0);
		serial.run();

		tmMap.dft_dmux.b.dmux0_sel = 93;			// digital input: vds_ocp_hs_ai[ 2 ], OUTC
		serial.write(tmMap.dft_dmux);
		serial.run();
		lwait(1 MSEC);

		tmMap.ana_test3.b.tm_ocp_div3 = 1;			// lower the OCP threshold by 3 and dissipate less power
		serial.write(tmMap.ana_test3);
		serial.run();
		lwait(1 MSEC);

		tmMap.ftm_ft_en.b.vds_en = 1;				
		serial.write(tmMap.ftm_ft_en);
		serial.run();

		cbitclose(	CBIT_11_SPU_to_CC,					
					CBIT_14_Connect_SPULS_to_OUTC_Need_to_close_cbit_8_first ); //Connect LS of SPU to OUTC

		hcmuxon( MPUH_HCM12_GP, HCMxA_Relay, HCMUX_RESET_ON, HCMUX_WAIT_OFF );	//Connect HS of MPU to VBB 

		gprclosek(	GPK15_MPU88_90_HIGHSIDE_HCM13_5_LOWSIDE_HCM13_5,	//connect LS of MPU to the HCMUX
					GPK17_MPU89_91_HIGHSIDE_HCM1_8_LOWSIDE_HCM1_8,		//connect LS of MPU to the HCMUX
					GPK19_MPUL88_90_to_GND_or_DIF,						//disconnect low side of MPU from ground (S1 and S3)
					GPK20_MPUL89_91_to_GND_or_DIF,						//disconnect low side of MPU from ground (S2 and S4)
					GPK26_SPUL3_31_to_GND_or_DIF,
					GPK32_SPUL11_39_to_GND_or_DIF );
		lwait(3 MSEC);

		sp100set(OUTC_SPU3_GP, SP_FV, 5, SP_30V, SP_100MA ); //Force 5V between OUTC and CC
		lwait(1 MSEC);

		tmMap.ana_test3.b.pwm_ls_0 = 1;				// - LS OUTA
		tmMap.ana_test3.b.pwm_ls_1 = 1;				// - LS OUTB
		tmMap.ana_test3.b.pwm_ls_2 = 0;				// - LS OUTC
		tmMap.ana_test3.b.pwm_hs_0 = 0;				// - HS OUTA
		tmMap.ana_test3.b.pwm_hs_1 = 0;				// - HS OUTB
		tmMap.ana_test3.b.pwm_hs_2 = 1;				// - HS OUTC
		tmMap.ana_test3.b.pwm_tm_en = 1;			// - Enter PWM test mode
		serial.write(tmMap.ana_test3);
		serial.run();

		mcuconnect( MCU_CH0, "GROUP%d, GROUP%d, GROUP%d", MPU_GP, NC0_APU6_GP, VBB_VREG_SPU_GP);
		mpuset(	MPU_GP, MPU_FIAWG_HI_CHAN, MPU_40V_4A, 0, 4.0, 0 );
		apu12set( NC0_APU6_GP, APU12_FI, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI ); //Force current on NC0 to 0 to measure the voltage

		lwait(1 MSEC);

		mpuadcmode( MPU_GP, MPU_MV, 1 );								//OUTC
		apu12adcmode( NC0_APU6_GP, APU12_MV, 1 );						//NC0
		sp100adcmode( VBB_VREG_SPU_GP, SP_MV_1X, SP_MI_OFF, 1 );		//nFLT

		if(temperature == COLD)
		{
			mpuawgselect( MPU_GP, "VDS_Thresh_4A_Cold_Ramp_AWG", 1, (sizeof(VDS_Thresh_3A_Ramp_AWG_Data)/sizeof(double)), 0 );
			lwait(3 MSEC);
			mcurun( VDS_Thresh_4A_Cold_Ramp_SEQ, MCU_NODIGITAL );	//run pattern	
		}
		else
		{
			mpuawgselect( MPU_GP, "VDS_Thresh_3A_Ramp_AWG", 1, (sizeof(VDS_Thresh_3A_Ramp_AWG_Data)/sizeof(double)), 0 );
			lwait(3 MSEC);
			mcurun( VDS_Thresh_3A_Ramp_SEQ, MCU_NODIGITAL );	//run pattern
		}	

		blockread(MPU_GP,sizeof(VDS_Thresh_3A_Ramp_AWG_Data)/sizeof(double));
		blockread(VBB_VREG_SPU_GP,sizeof(VDS_Thresh_3A_Ramp_AWG_Data)/sizeof(double));

		namearray( "OUTC_VDS_HS_Thresh"	, NAMEARRAY_APU12ADC		, NC0_APU6_GP		, 1 );					//initialize array for measuring Voltage on NC0
		namearray( "OUTC_HS_1A_Ramp"	, NAMEARRAY_MPUADC			, MPU_GP			, 1 );
		//namearray( "nFLT Voltage"		, NAMEARRAY_SP100_VADC		, VBB_VREG_SPU_GP	, 1 );					//initialize array for measuring Voltage on nFLT

		whereat( "OUTC_VDS_HS_Thresh", 1, 180, VDS_Rise_Thresh_HS );	//search apu for when the Voltage starts
		groupgetresults( result, NUM_SITES );	

		FOR_EACH_SITE( site )
		{
			VDS_Threshold_chC_HS_Rise[site].value = -1 * VDS_Thresh_N1A_Ramp_AWG_Data[(int)result[site].value];
			if(VDS_Threshold_chC_HS_Rise[site].value <= 2)
				lwait(1);
			msLogResult( site, DSIndex,		VDS_Threshold_chC_HS_Rise[site].value);
		}
		DSIndex++;
		SetSubTestNumber( SubTestNmbr[DSIndex] );

		sp100set(	OUTC_SPU3_GP, SP_OFF, 0, SP_30V, SP_100MA ); //Turn off the 5V between OUTC and CC
		apu12set(	NC0_APU6_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );	//Force current on NC0 to 0 to measure the voltage
		mpuset(		MPU_GP, MPU_OFF, MPU_40V_4A, 0, 3.5, 0 );
		lwait(1 MSEC);

		cbitopen(	CBIT_11_SPU_to_CC,
					CBIT_14_Connect_SPULS_to_OUTC_Need_to_close_cbit_8_first ); //Connect LS of SPU to OUTC

		gpropenk(	GPK15_MPU88_90_HIGHSIDE_HCM13_5_LOWSIDE_HCM13_5,	//disconnect LS of MPU from the HCMUX
					GPK17_MPU89_91_HIGHSIDE_HCM1_8_LOWSIDE_HCM1_8,		//disconnect LS of MPU from the HCMUX
					GPK19_MPUL88_90_to_GND_or_DIF,						//Connect low side of MPU to ground (S1 and S3)
					GPK20_MPUL89_91_to_GND_or_DIF,						//Connect low side of MPU to ground (S2 and S4)
					GPK26_SPUL3_31_to_GND_or_DIF,
					GPK32_SPUL11_39_to_GND_or_DIF );

		hcmuxoff( MPUH_HCM12_GP, HCMxA_Relay, HCMUX_WAIT_ON);	//Disconnect low side of MPU from VBB

		lwait(3 MSEC);

	}
	else
	{
		DSIndex++;
		SetSubTestNumber( SubTestNmbr[DSIndex] ); 
	}

	FOR_EACH_SITE( site )
	{
		Over_Current_Protection_LS_chA[site].value = VDS_Threshold_chA_LS_Rise[site].value * 3;
		Over_Current_Protection_LS_chB[site].value = VDS_Threshold_chB_LS_Rise[site].value * 3;
		Over_Current_Protection_LS_chC[site].value = VDS_Threshold_chC_LS_Rise[site].value * 3;

		if( dsc == AB || dsc == AC || dsc == AD || dsc == BA)
		{
			Over_Current_Protection_HS_chA[site].value = VDS_Threshold_chA_HS_Rise[site].value * 3;
			Over_Current_Protection_HS_chB[site].value = VDS_Threshold_chB_HS_Rise[site].value * 3;
			Over_Current_Protection_HS_chC[site].value = VDS_Threshold_chC_HS_Rise[site].value * 3;
		}
	}
	FOR_EACH_SITE( site )
	{
		msLogResult( site, DSIndex,			Over_Current_Protection_LS_chA[site].value);
		msLogResult( site, DSIndex+1,		Over_Current_Protection_LS_chB[site].value);
		msLogResult( site, DSIndex+2,		Over_Current_Protection_LS_chC[site].value);
		if( dsc == AB || dsc == AC || dsc == AD || dsc == BA)
		{
			msLogResult( site, DSIndex+3,		Over_Current_Protection_HS_chA[site].value);
			msLogResult( site, DSIndex+4,		Over_Current_Protection_HS_chB[site].value);
			msLogResult( site, DSIndex+5,		Over_Current_Protection_HS_chC[site].value);
		}
	}
	DSIndex+=6;
	SetSubTestNumber( SubTestNmbr[DSIndex] ); 

	hcmuxoff( MPU_HCM13_GP, HCMxC_Relay, HCMUX_WAIT_ON);	//Connect high side of MPU to OUTC

	//Cleanup
	sp100set(VBB_VREG_SPU_GP, SP_OFF, 0, SP_30V, SP_100MA ); //Force 0 current on nFLT to measure the voltage when it comes up for the blanking time
	apu12set(NC0_APU6_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI ); //Force current on NC0 to 0 to measure the voltage
	mpuset( MPU_GP, MPU_OFF, MPU_40V_4A, 0, 3.5, 0 );

	cbitopen(	CBIT_34_Connect_APUs_to_CA_CB_and_CC);

	return SUCCESS;
}
int VDS_Blanking(int &DSIndex)
{
	//RESULTS_STR			result[NUM_SITES],
	//					VDS_Blanking_chA_HS[NUM_SITES],		VDS_Blanking_chB_HS[NUM_SITES],		VDS_Blanking_chC_HS[NUM_SITES],
	//					VDS_Blanking_chA_LS[NUM_SITES],		VDS_Blanking_chB_LS[NUM_SITES],		VDS_Blanking_chC_LS[NUM_SITES];

	double				VDS_Rise_Thresh = 0.1,	//0.1mV
						VDS_Rise_Thresh_HS = 0.01;

	int					site;


	if(0)
	{
		sp100set( VBB1_SPU_GP, SP_FV, 10.0, SP_10V, SP_20MA ); 
		lwait(5 MSEC);

		serial.write(0x84, 0xFEED);
		serial.write(0x84, 0xDACE); 
		serial.run();
		lwait(1 MSEC);

		serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
		serial.run();
		serial.dequeue(temp_read_result);

		tmMap.nvm_cfg_0.b.nfltDis = 0;
		tmMap.nvm_cfg_12.b.ocpEnable = 1;
		serial.write(tmMap.nvm_cfg_0);
		serial.write(tmMap.nvm_cfg_12);
		serial.run();

		tmMap.ftm_ft_en.b.vds_en = 1;
		tmMap.ana_test3.b.tm_ocp_div3 = 1;
		serial.write(tmMap.ftm_ft_en);
		serial.write(tmMap.ana_test3);
		serial.run();

		//raise LS of OUTA
		tmMap.ana_test3.b.pwm_ls_0 = 1;		// BIT 7	ChA, LS Pull-up
		tmMap.ana_test3.b.pwm_hs_0 = 0;		// BIT 10	ChA, HS Pull-up
		tmMap.ana_test3.b.pwm_tm_en = 1;	// BIT 13	Enable Gate Control Test Mode
		serial.write(tmMap.ana_test3);
		serial.run();

		gprclosek(	GPK15_MPU88_90_HIGHSIDE_HCM13_5_LOWSIDE_HCM13_5,			//Connect the low side of the MPU to OUTX
					GPK17_MPU89_91_HIGHSIDE_HCM1_8_LOWSIDE_HCM1_8,
					GPK19_MPUL88_90_to_GND_or_DIF,								//disconnect low side of MPU from ground (S1 and S3)
					GPK20_MPUL89_91_to_GND_or_DIF);								//disconnect low side of MPU from ground (S2 and S4)

		hcmuxon( MPU_HCM13_GP, HCMxA_Relay, HCMUX_RESET_ON, HCMUX_WAIT_OFF );	//Connect low side of MPU to OUTA
		hcmuxon( MPUH_HCM12_GP, HCMxD_Relay, HCMUX_RESET_ON, HCMUX_WAIT_OFF );	//Connect HS of MPU to LSS

		//mcuconnect( MCU_CH0, "GROUP%d, GROUP%d, GROUP%d", MPU_GP, nFLT_APU4_GP, VBB_VREG_SPU_GP);
		mcuconnect( MCU_CH0, "GROUP%d, GROUP%d", MPU_GP, nFLT_APU4_GP);

		//sp100set(VBB_VREG_SPU_GP, SP_FI, 0, SP_30V, SP_100MA );
		apu12set(nFLT_APU4_GP, APU12_FI, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI ); //Force current on nFLT to 0 to measure the voltage
		mpuset( MPU_GP, MPU_FIAWG_HI_CHAN, MPU_10V_4A, 0, 4.0, 0 );
		lwait(1 MSEC);
		
		mpuadcmode( MPU_GP, MPU_MV, 1 );								//OUTA
		apu12adcmode( nFLT_APU4_GP, APU12_MV, 1 );						//nFLT
		//sp100adcmode( VBB_VREG_SPU_GP, SP_MV_1X, SP_MI_OFF, 1 );		//VBB	
		
		mpuawgselect( MPU_GP, "VDS_Blank_3A_Step_AWG", 1, (sizeof(VDS_Blank_3A_Step_AWG_Data)/sizeof(double)), 0 );
		lwait(3 MSEC);	
		
		mcurun( VDS_Blank_3A_Step_SEQ, MCU_NODIGITAL );	//run pattern		

		blockread(MPU_GP,sizeof(VDS_Blank_3A_Step_AWG_Data)/sizeof(double));
		//blockread(VBB_VREG_SPU_GP,sizeof(VDS_Thresh_N1A_Ramp_AWG_Data)/sizeof(double));

		namearray( "OUTA_LS_Blank",		NAMEARRAY_MPUADC,	MPU_GP, 1 );
		namearray( "nFLT_Fall",			NAMEARRAY_APU12ADC, nFLT_APU4_GP, 1 );							//initialize array for measuring Voltage on NC0

	}
	if(0)
	{
		serial.write(0x84, 0xFEED);
		serial.write(0x84, 0xDACE); 
		serial.run();
		lwait(1 MSEC);

		serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
		serial.run();
		serial.dequeue(temp_read_result);

		int ee_burn_wait = 10000;		  //0,8,16,24	1,9,17,25	2,10,18,26	3,11,19,27	4,12,20,28	5,13,21,29	6,14,22,30	7,15,23,31
		unsigned long NVM_REG_Writes[32] = {0x00000000, 0x00BFF844, 0x31200B08, 0xFE3082B5, 0x80019C00, 0x000A685A, 0x028B0961, 0x00001185,
											0xFC6B0C20, 0x000E0FC0, 0xF0000047, 0x00170032, 0x04000000, 0x000000F5, 0x0000000C, 0x28453294,		//NVM 12 ocpEnable = 1
											0x00022400, 0x00000000, 0x6ADC0081, 0x16000000, 0x00000000, 0x0F000000, 0x7FFF0000, 0x00000000,
											0x00000000, 0x00000000, 0x00000000, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF};

		Write_NVM_Registers(NVM_REG_Writes);			// Enable OCP

		sp100set( VBB1_SPU_GP, SP_FV, 0.0, SP_10V, SP_2A ); 
		lwait(5 MSEC);
		sp100set( VBB1_SPU_GP, SP_FV, 10, SP_10V, SP_2A );
		lwait(30 MSEC);

		serial.write(0x84, 0xFEED);
		serial.write(0x84, 0xDACE); 
		serial.run();
		lwait(1 MSEC);

		serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
		serial.run();
		serial.dequeue(temp_read_result);

		serial.read(0x1180); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
		serial.run();
		serial.dequeue(temp_read_result);

		serial.read(0x11B0); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
		serial.run();
		serial.dequeue(temp_read_result);

		tmMap.ftm_ft_en.b.vds_en = 1;
		tmMap.ana_test3.b.tm_ocp_div3 = 1;
		serial.write(tmMap.ftm_ft_en);
		serial.write(tmMap.ana_test3);
		serial.run();

		//raise LS of OUTA
		tmMap.ana_test3.b.pwm_ls_0 = 1;		// BIT 7	ChA, LS Pull-up
		tmMap.ana_test3.b.pwm_hs_0 = 0;		// BIT 10	ChA, HS Pull-up
		tmMap.ana_test3.b.pwm_tm_en = 1;	// BIT 13	Enable Gate Control Test Mode
		serial.write(tmMap.ana_test3);
		serial.run();

		hcmuxon( MPU_HCM13_GP, HCMxA_Relay, HCMUX_RESET_ON, HCMUX_WAIT_OFF );	//Connect high side of MPU to OUTA

		//mcuconnect( MCU_CH0, "GROUP%d, GROUP%d, GROUP%d", MPU_GP, nFLT_APU4_GP, VBB_VREG_SPU_GP);
		mcuconnect( MCU_CH0, "GROUP%d, GROUP%d", MPU_GP, nFLT_APU4_GP);

		//sp100set(VBB_VREG_SPU_GP, SP_FI, 0, SP_30V, SP_100MA );
		apu12set(nFLT_APU4_GP, APU12_FI, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI ); //Force current on nFLT to 0 to measure the voltage
		mpuset( MPU_GP, MPU_FIAWG_HI_CHAN, MPU_40V_4A, 0, 4.0, 0 );
		lwait(1 MSEC);
		
		mpuadcmode( MPU_GP, MPU_MV, 1 );								//OUTA
		apu12adcmode( nFLT_APU4_GP, APU12_MV, 1 );						//nFLT
		//sp100adcmode( VBB_VREG_SPU_GP, SP_MV_1X, SP_MI_OFF, 1 );		//VBB	
		
		mpuawgselect( MPU_GP, "VDS_Blank_3A_Step_AWG", 1, (sizeof(VDS_Blank_3A_Step_AWG_Data)/sizeof(double)), 0 );
		lwait(3 MSEC);	
		
		mcurun( VDS_Blank_3A_Step_SEQ, MCU_NODIGITAL );	//run pattern		

		blockread(MPU_GP,sizeof(VDS_Blank_3A_Step_AWG_Data)/sizeof(double));
		//blockread(VBB_VREG_SPU_GP,sizeof(VDS_Thresh_N1A_Ramp_AWG_Data)/sizeof(double));

		namearray( "OUTA_LS_Blank",		NAMEARRAY_MPUADC,	MPU_GP, 1 );
		namearray( "nFLT_Fall",			NAMEARRAY_APU12ADC, nFLT_APU4_GP, 1 );							//initialize array for measuring Voltage on NC0

		Clear_NVM_Registers();	

	}
	//int ee_burn_wait = 10000;		  //0,8,16,24	1,9,17,25	2,10,18,26	3,11,19,27	4,12,20,28	5,13,21,29	6,14,22,30	7,15,23,31
	//unsigned long NVM_REG_Writes[32] = {0xF1288492, 0x00BFF844, 0x31200B08, 0xFE3082B5, 0x80019C00, 0x000A685A, 0x028B0961, 0x00001185,
	//									0xFC6B0C20, 0x000E0FC0, 0xF0000047, 0x00170032, 0x0FD0001C, 0x000000F5, 0x0000000C, 0x28453294,		//NVM 12 ocpEnable = 1
	//									0x00022400, 0x00000000, 0x6ADC0081, 0x16000000, 0x00000000, 0x0F000000, 0x7FFF0000, 0x00000000,
	//									0x00000000, 0x00000000, 0x00000000, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF};

	serial.write(0x84, 0xFEED);
	serial.write(0x84, 0xDACE); 
	serial.run();
	lwait(1 MSEC);

	serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
	serial.run();
	serial.dequeue(temp_read_result);

	//Write_NVM_Registers(NVM_REG_Writes);			// Enable OCP

	//sp100set( VBB1_SPU_GP, SP_FV, 0.0, SP_10V, SP_2A ); 
	//lwait(5 MSEC);
	//sp100set( VBB1_SPU_GP, SP_FV, 10, SP_10V, SP_2A );
	//lwait(30 MSEC);

	//serial.write(0x84, 0xFEED);
	//serial.write(0x84, 0xDACE); 
	//serial.run();
	//lwait(1 MSEC);

	//serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
	//serial.run();
	//serial.dequeue(temp_read_result);

	tmMap.ftm_ft_en.b.vds_en = 1;				// Disable VDS fault
	serial.write(tmMap.ftm_ft_en);
	serial.run();

	tmMap.ana_test3.b.pwm_tm_en = 1;			// - Enter PWM test mode
	tmMap.ana_test3.b.tm_ocp_div3 = 1;			// - Test mode to reduce OCP limit threshold from 6A to 2A. Keeps all half bridges enabled when set to 1
	tmMap.ana_test3.b.pwm_ls_0 = 1;				// - Allows drive the PWM LS Phase 0 independently from this bit, bypassing the PWM logic; Read always as 0
	serial.write(tmMap.ana_test3);
	serial.run();

	serial.read(tmMap.ftm_ft_status); //
	serial.run();
	serial.dequeue(temp_read_result);

	hcmuxon( MPU_HCM13_GP, HCMxA_Relay, HCMUX_RESET_ON, HCMUX_WAIT_OFF );	//Connect high side of MPU to OUTA

	mcuconnect( MCU_CH0, "GROUP%d, GROUP%d, GROUP%d", MPU_GP, nFLT_APU4_GP, VBB_VREG_SPU_GP);
	
	sp100set(VBB_VREG_SPU_GP, SP_FI, 0, SP_30V, SP_100MA );
	apu12set(nFLT_APU4_GP, APU12_FI, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI ); //Force current on nFLT to 0 to measure the voltage
	mpuset( MPU_GP, MPU_FIAWG_HI_CHAN, MPU_40V_4A, 0, 4.0, 0 );
	lwait(1 MSEC);
	
	mpuadcmode( MPU_GP, MPU_MV, 1 );								//OUTA
	apu12adcmode( nFLT_APU4_GP, APU12_MV, 1 );						//nFLT
	sp100adcmode( VBB_VREG_SPU_GP, SP_MV_1X, SP_MI_OFF, 1 );		//VBB	
	
	mpuawgselect( MPU_GP, "VDS_Thresh_3A_Ramp_AWG", 1, (sizeof(VDS_Thresh_3A_Ramp_AWG_Data)/sizeof(double)), 0 );
	lwait(3 MSEC);	
	
	mcurun( VDS_Thresh_3A_Ramp_SEQ, MCU_NODIGITAL );	//run pattern		

	apu12set(nFLT_APU4_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI ); //Turn off nFLT APU
	mpuset( MPU_GP, MPU_OFF, MPU_40V_4A, 0, 3.5, 0 );
	lwait(1 MSEC);

	blockread(MPU_GP,sizeof(VDS_Thresh_3A_Ramp_AWG_Data)/sizeof(double));
	blockread(VBB_VREG_SPU_GP,sizeof(VDS_Thresh_3A_Ramp_AWG_Data)/sizeof(double));

	namearray( "nFLT_Fall"			, NAMEARRAY_APU12ADC	, nFLT_APU4_GP		, 1 );							//initialize array for measuring Voltage on NC0
	namearray( "OUTA_3A_Ramp"		, NAMEARRAY_MPUADC		, MPU_GP			, 1 );

	hcmuxoff( MPU_HCM13_GP, HCMxA_Relay, HCMUX_WAIT_ON);	//Connect high side of MPU to OUTA

	serial.read(tmMap.ftm_ft_status); //
	serial.run();
	serial.dequeue(temp_read_result);

	serial.write(0x84, 0xFEED);
	serial.write(0x84, 0xDACE); 
	serial.run();
	lwait(1 MSEC);

	serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
	serial.run();
	serial.dequeue(temp_read_result);

	Clear_NVM_Registers();											//Clear register writes

//////////////////////////////////////////////////////////////////////////////////////////
//Low Side OUTA

	//if(temperature == HOT || temperature == COLD)
	//{
	//	sp100set(VBB1_SPU_GP, SP_FV, 0.0, SP_100V, SP_500MA ); //typically power up VBB on the part to 12V 
	//	lwait(10 MSEC);
	//	sp100set(VBB1_SPU_GP, SP_FV, 12, SP_100V, SP_500MA ); //typically power up VBB on the part to 12V
	//	lwait(15 MSEC);

	//	serial.write(0x84, 0xFEED);
	//	serial.write(0x84, 0xDACE); 
	//	serial.run();
	//	lwait(1 MSEC);
	//}
	//if(0)
	//{
	//	serial.write(0x84, 0xFEED);
	//	serial.write(0x84, 0xDACE); 
	//	serial.run();
	//	lwait(1 MSEC);

	//	serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
	//	serial.run();
	//	serial.dequeue(temp_read_result);

	//	FOR_EACH_SITE(site)
	//	{
	//		if(temp_read_result[site] != 2)
	//		{
	//			sp100set( VBB1_SPU_GP, SP_FV, 0.0, SP_10V, SP_2A ); 
	//			lwait(30 MSEC);
	//			sp100set( VBB1_SPU_GP, SP_FV, 12.0, SP_30V, SP_100MA );
	//			lwait(30 MSEC);

	//			serial.write(0x84, 0xFEED);
	//			serial.write(0x84, 0xDACE); 
	//			serial.run();
	//			lwait(10 MSEC);
	//		}
	//	}

	//	hcmuxon( MPU_HCM13_GP, HCMxA_Relay, HCMUX_RESET_ON, HCMUX_WAIT_OFF );	//Connect high side of MPU to OUTA

	//	sp100set( VBB1_SPU_GP, SP_FV, 0.0, SP_10V, SP_2A ); 
	//	lwait(30 MSEC);
	//	sp100set( VBB1_SPU_GP, SP_FV, 12.0, SP_30V, SP_100MA );
	//	lwait(30 MSEC);

	//	serial.write(0x84, 0xFEED);
	//	serial.write(0x84, 0xDACE); 
	//	serial.run();
	//	lwait(10 MSEC);
	//	

	//	tmMap.ftm_ft_en.b.vds_en = 0;				// Disable VDS fault
	//	serial.write(tmMap.ftm_ft_en);
	//	serial.run();

	//	if(temperature == HOT || temperature == COLD)
	//		lwait(30 MSEC);

	//	serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
	//	serial.run();
	//	serial.dequeue(temp_read_result);

	//	tmMap.dft_ctrl0.b.nc0_dft_en = 1;			// Connect DMUX0 to NC0
	//	serial.write(tmMap.dft_ctrl0);
	//	serial.run();

	//	if(temperature == HOT || temperature == COLD)
	//		lwait(30 MSEC);

	//	serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
	//	serial.run();
	//	serial.dequeue(temp_read_result);

	//	tmMap.dft_dmux.b.dmux0_sel = 88;			// digital input: vds_ocp_ls_ai[ 0 ], OUTA
	//	serial.write(tmMap.dft_dmux);
	//	serial.run();
	//	lwait(1 MSEC);

	//	if(temperature == HOT || temperature == COLD)
	//		lwait(30 MSEC);

	//	serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
	//	serial.run();
	//	serial.dequeue(temp_read_result);

	//	tmMap.ana_test3.b.tm_ocp_div3 = 1;			// - Test mode to reduce OCP limit threshold from 6A to 2A. Keeps all half bridges enabled when set to 1
	//	tmMap.ana_test3.b.pwm_ls_0 = 1;				// - Allows drive the PWM LS Phase 0 independently from this bit, bypassing the PWM logic; Read always as 0
	//	tmMap.ana_test3.b.pwm_tm_en = 1;			// - Enter PWM test mode
	//	serial.write(tmMap.ana_test3);
	//	serial.run();

	//	if(temperature == HOT || temperature == COLD)
	//		lwait(30 MSEC);

	//	serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
	//	serial.run();
	//	serial.dequeue(temp_read_result);

	//	tmMap.ftm_ft_en.b.vds_en = 1;
	//	serial.write(tmMap.ftm_ft_en);
	//	serial.run();

		//if(temperature == HOT || temperature == COLD)
		//	lwait(30 MSEC);

		//FOR_EACH_SITE(site)
		//{
		//	if(temp_read_result[site] != 2)
		//	{
		//		sp100set( VBB1_SPU_GP, SP_FV, 0.0, SP_10V, SP_2A ); 
		//		lwait(30 MSEC);
		//		sp100set( VBB1_SPU_GP, SP_FV, 12.0, SP_30V, SP_100MA );
		//		lwait(30 MSEC);

		//		serial.write(0x84, 0xFEED);
		//		serial.write(0x84, 0xDACE); 
		//		serial.run();
		//		lwait(1 MSEC);
		//	}
		//}
		//cbitclose(	CBIT_34_Connect_APUs_to_CA_CB_and_CC);


		//mcuconnect( MCU_CH0, "GROUP%d, GROUP%d, GROUP%d", MPU_GP, NC0_APU6_GP, VBB_VREG_SPU_GP);

		//apu12set(NC0_APU6_GP, APU12_FI, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI ); //Force current on NC0 to 0 to measure the voltage
		//sp100set(VBB_VREG_SPU_GP, SP_FI, 0, SP_30V, SP_100MA ); //Force 0 current on nFLT to measure the voltage when it comes up for the blanking time
		//mpuset( MPU_GP, MPU_FIAWG_HI_CHAN, MPU_40V_4A, 0, 4.0, 0 );
		//lwait(1 MSEC);

		//mpuadcmode( MPU_GP, MPU_MV, 1 );								//OUTA
		//apu12adcmode( NC0_APU6_GP, APU12_MV, 1 );						//NC0
		//sp100adcmode( VBB_VREG_SPU_GP, SP_MV_1X, SP_MI_OFF, 1 );		//nFLT

		//mpuawgselect( MPU_GP, "VDS_Blank_3A_Step_AWG", 1, (sizeof(VDS_Blank_3A_Step_AWG_Data)/sizeof(double)), 0 );
		//lwait(3 MSEC);

		//mcurun( VDS_Blank_3A_Step_SEQ, MCU_NODIGITAL );	//run pattern		

		//apu12set(NC0_APU6_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI ); //Force current on NC0 to 0 to measure the voltage
		//mpuset( MPU_GP, MPU_OFF, MPU_40V_4A, 0, 3.5, 0 );
		//lwait(1 MSEC);

		//blockread(MPU_GP,sizeof(VDS_Blank_3A_Step_AWG_Data)/sizeof(double));
		//blockread(VBB_VREG_SPU_GP,sizeof(VDS_Blank_3A_Step_AWG_Data)/sizeof(double));

		//namearray( "OUTA_VDS_Thresh"	, NAMEARRAY_APU12ADC	, NC0_APU6_GP		, 1 );							//initialize array for measuring Voltage on NC0
		//namearray( "OUTA_2A_Ramp"		, NAMEARRAY_MPUADC		, MPU_GP			, 1 );

		//whereat( "OUTA_VDS_Thresh", 1, 180, VDS_Rise_Thresh );	//search apu for when the Voltage starts
		//groupgetresults( result, NUM_SITES );	

		//if(result[1].value <= 2)
		//	lwait(1 MSEC);

		//FOR_EACH_SITE( site )
		//{
		//	VDS_Blanking_chA_LS[site].value = VDS_Blank_3A_Step_AWG_Data[(int)result[site].value];
		//	msLogResult( site, DSIndex,		VDS_Blanking_chA_LS[site].value);
		//}
		//DSIndex++;
		//SetSubTestNumber( SubTestNmbr[DSIndex] ); 

		//if( dsc == AB || dsc == AC || dsc == AD || dsc == BA)
		//{

		//	tmMap.dft_ctrl0.b.nc0_dft_en = 1;			// Connect DMUX0 to NC0
		//	serial.write(tmMap.dft_ctrl0);
		//	serial.run();

		//	tmMap.dft_dmux.b.dmux0_sel = 91;			// digital input: vds_ocp_hs_ai[ 0 ], OUTA
		//	serial.write(tmMap.dft_dmux);
		//	serial.run();
		//	lwait(1 MSEC);

		//	tmMap.ana_test3.b.tm_ocp_div3 = 1;			// lower the OCP threshold by 3 and dissipate less power
		//	serial.write(tmMap.ana_test3);
		//	serial.run();
		//	lwait(1 MSEC);

		//	tmMap.ftm_ft_en.b.vds_en = 1;				
		//	serial.write(tmMap.ftm_ft_en);
		//	serial.run();

		//	cbitclose(	CBIT_34_Connect_APUs_to_CA_CB_and_CC );

		//	apu12set(	CA_APU17_GP, APU12_FV, 17.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );				//set CA to VBB + 5V

		//	tmMap.ana_test3.b.pwm_hs_0 = 1;				// - Allows drive the PWM HS Phase 0 independently from this bit, bypassing the PWM logic; Read always as 0
		//	tmMap.ana_test3.b.pwm_ls_0 = 0;
		//	tmMap.ana_test3.b.pwm_tm_en = 1;			// - Enter PWM test mode
		//	serial.write(tmMap.ana_test3);
		//	serial.run();

		//	mcuconnect( MCU_CH0, "GROUP%d, GROUP%d, GROUP%d", MPU_GP, NC0_APU6_GP, VBB_VREG_SPU_GP);
		//	mpuset(	MPU_GP, MPU_FIAWG_HI_CHAN, MPU_40V_4A, 0, 1.0, 0 );

		//	mpuawgselect( MPU_GP, "VDS_Thresh_N1A_Ramp_AWG", 1, (sizeof(VDS_Thresh_N1A_Ramp_AWG_Data)/sizeof(double)), 0 );
		//	apu12set( NC0_APU6_GP, APU12_FI, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI ); //Force current on NC0 to 0 to measure the voltage

		//	lwait(1 MSEC);

		//	mpuadcmode( MPU_GP, MPU_MV, 1 );								//OUTA
		//	apu12adcmode( NC0_APU6_GP, APU12_MV, 1 );						//NC0
		//	sp100adcmode( VBB_VREG_SPU_GP, SP_MV_1X, SP_MI_OFF, 1 );		//VBB

		//	mcurun( VDS_Thresh_N1A_Ramp_SEQ, MCU_NODIGITAL );	//run pattern		

		//	apu12set(	CA_APU17_GP, APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );	//Turn off CX
		//	apu12set(	NC0_APU6_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );	//Force current on NC0 to 0 to measure the voltage
		//	mpuset(		MPU_GP, MPU_OFF, MPU_40V_4A, 0, 3.5, 0 );
		//	lwait(1 MSEC);

		//	blockread(MPU_GP,sizeof(VDS_Thresh_N1A_Ramp_AWG_Data)/sizeof(double));
		//	blockread(VBB_VREG_SPU_GP,sizeof(VDS_Thresh_N1A_Ramp_AWG_Data)/sizeof(double));

		//	namearray( "OUTA_VDS_HS_Thresh"	, NAMEARRAY_APU12ADC		, NC0_APU6_GP		, 1 );					//initialize array for measuring Voltage on NC0
		//	namearray( "OUTA_HS_1A_Ramp"	, NAMEARRAY_MPUADC			, MPU_GP			, 1 );
		//	//namearray( "VBB_Current"		, NAMEARRAY_SP100_IADC		, VBB_VREG_SPU_GP	, 1 );					//initialize array for measuring Voltage on VREG

		//	whereat( "OUTA_VDS_HS_Thresh", 1, 180, VDS_Rise_Thresh_HS );	//search apu for when the Voltage starts
		//	groupgetresults( result, NUM_SITES );

		//	Clear_NVM_Registers();											//Clear register writes

		//	if(result[1].value <= 2)
		//		lwait(1 MSEC);

		//	FOR_EACH_SITE( site )
		//	{
		//		VDS_Blanking_chA_LS[site].value = VDS_Blank_3A_Step_AWG_Data[(int)result[site].value];
		//		msLogResult( site, DSIndex,		VDS_Blanking_chA_LS[site].value);
		//	}
		//	DSIndex++;
		//	SetSubTestNumber( SubTestNmbr[DSIndex] ); 

		//}
	//	else
	//	{
	//		DSIndex++;
	//		SetSubTestNumber( SubTestNmbr[DSIndex] ); 
	//	}

	//	hcmuxoff( MPU_HCM13_GP, HCMxA_Relay, HCMUX_WAIT_ON);	//Connect high side of MPU to OUTA
	//	lwait(1 MSEC);

	//}
	//if(1)
	//{
		//hcmuxon( MPU_HCM13_GP, HCMxA_Relay, HCMUX_RESET_ON, HCMUX_WAIT_OFF );	//Connect high side of MPU to OUTA

		//sp100set( VBB1_SPU_GP, SP_FV, 0.0, SP_10V, SP_2A ); 
		//lwait(30 MSEC);
		//sp100set( VBB1_SPU_GP, SP_FV, 12.0, SP_30V, SP_100MA );
		//lwait(30 MSEC);

		//serial.write(0x84, 0xFEED);
		//serial.write(0x84, 0xDACE); 
		//serial.run();
		//lwait(10 MSEC);
		//

		//tmMap.ftm_ft_en.b.vds_en = 0;				// Disable VDS fault
		//serial.write(tmMap.ftm_ft_en);
		//serial.run();

		//if(temperature == HOT || temperature == COLD)
		//	lwait(30 MSEC);

		//serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
		//serial.run();
		//serial.dequeue(temp_read_result);

		//tmMap.dft_ctrl0.b.nc0_dft_en = 1;			// Connect DMUX0 to NC0
		//serial.write(tmMap.dft_ctrl0);
		//serial.run();

		//if(temperature == HOT || temperature == COLD)
		//	lwait(30 MSEC);

		//serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
		//serial.run();
		//serial.dequeue(temp_read_result);

		//tmMap.dft_dmux.b.dmux0_sel = 88;			// digital input: vds_ocp_ls_ai[ 0 ], OUTA
		//serial.write(tmMap.dft_dmux);
		//serial.run();
		//lwait(1 MSEC);

		//if(temperature == HOT || temperature == COLD)
		//	lwait(30 MSEC);

		//serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
		//serial.run();
		//serial.dequeue(temp_read_result);

		//tmMap.ana_test3.b.tm_ocp_div3 = 1;			// - Test mode to reduce OCP limit threshold from 6A to 2A. Keeps all half bridges enabled when set to 1
		//tmMap.ana_test3.b.pwm_ls_0 = 1;				// - Allows drive the PWM LS Phase 0 independently from this bit, bypassing the PWM logic; Read always as 0
		//tmMap.ana_test3.b.pwm_tm_en = 1;			// - Enter PWM test mode
		//serial.write(tmMap.ana_test3);
		//serial.run();

		//if(temperature == HOT || temperature == COLD)
		//	lwait(30 MSEC);

		//serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
		//serial.run();
		//serial.dequeue(temp_read_result);

		//tmMap.ftm_ft_en.b.vds_en = 1;
		//serial.write(tmMap.ftm_ft_en);
		//serial.run();

		//mcuconnect( MCU_CH0, "GROUP%d, GROUP%d, GROUP%d", MPU_GP, NC0_APU6_GP, VBB_VREG_SPU_GP);

		//apu12set(NC0_APU6_GP, APU12_FI, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI ); //Force current on NC0 to 0 to measure the voltage
		//sp100set(VBB_VREG_SPU_GP, SP_FI, 0, SP_30V, SP_100MA ); //Force 0 current on nFLT to measure the voltage when it comes up for the blanking time
		//mpuset( MPU_GP, MPU_FIAWG_HI_CHAN, MPU_40V_4A, 0, 4.0, 0 );
		//lwait(1 MSEC);

		//mpuadcmode( MPU_GP, MPU_MV, 1 );								//OUTA
		//apu12adcmode( NC0_APU6_GP, APU12_MV, 1 );						//NC0
		//sp100adcmode( VBB_VREG_SPU_GP, SP_MV_1X, SP_MI_OFF, 1 );		//nFLT

		//mpuawgselect( MPU_GP, "VDS_Blank_3A_Step_AWG", 1, (sizeof(VDS_Blank_3A_Step_AWG_Data)/sizeof(double)), 0 );
		//lwait(3 MSEC);

		//mcurun( VDS_Blank_3A_Step_SEQ, MCU_NODIGITAL );	//run pattern		

		//apu12set(NC0_APU6_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI ); //Force current on NC0 to 0 to measure the voltage
		//mpuset( MPU_GP, MPU_OFF, MPU_40V_4A, 0, 3.5, 0 );
		//lwait(1 MSEC);

		//hcmuxoff( MPU_HCM13_GP, HCMxA_Relay, HCMUX_WAIT_ON);	//Connect high side of MPU to OUTA

	//}

	return SUCCESS;
}
int VDS_LS_OCP(int &DSIndex)
{
//	sp100set(VBB1_SPU_GP, SP_FV, 12, SP_100V, SP_500MA ); //typically power up VBB on the part to 12V
//	lwait(15 MSEC);
//
//	serial.write(0x84, 0xFEED);
//	serial.write(0x84, 0xDACE); 
//	serial.run();
//	lwait(1 MSEC);
//
//	serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
//	serial.run();
//	serial.dequeue(temp_read_result);
//
//	tmMap.per_enable.b.nflt_out_en = 0;		// IO out en on nFLT to disable open drain
//	tmMap.per_enable.b.fg_out_en = 0;		// IO out en on FG to disable open drain
//	serial.write(tmMap.per_enable);
//	serial.run();
//
//	tmMap.pin_ctrl.b.nflt_pup_dis = 1;				//disable nFLT pullup
//	tmMap.pin_ctrl.b.fg_pup_dis = 1;				//disable FGRD pullup
//	serial.write(tmMap.pin_ctrl);
//	serial.run();
//	lwait(500);
//
//	tmMap.per_enable.b.pdsp_en = 0;				// Disable the PDSP
//	tmMap.per_enable.b.pwm_en = 0;				// Enable the PWM
//	serial.write(tmMap.per_enable);
//	serial.run();
//	lwait(500);
//
//	tmMap.ftm_ft_en.b.wd_en = 1;				// Keep the WD enabled
//	serial.write(tmMap.per_enable);
//	serial.run();
//	lwait(500);
//
//	tmMap.pwm_ph_ctrl.b.ph_a_en = 1;			// Enable phase A
//	tmMap.pwm_ph_ctrl.b.ph_b_en = 1;			// Enable phase B
//	tmMap.pwm_ph_ctrl.b.ph_c_en = 1;			// Enable phase C
//	serial.write(tmMap.pwm_ph_ctrl);
//	serial.run();
//	lwait(500);
//
//	tmMap.pwm_period_cfg.b.period = 1023;		// Set period to 1023
//	serial.write(tmMap.pwm_period_cfg);
//	serial.run();
//	lwait(500);
//
//	serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
//	serial.run();
//	serial.dequeue(temp_read_result);
//
//// Setup test modes to measure OCP threshold for channels A, B, and C 
////
//	tmMap.system_ctrl.b.cpu_en = 0;				// disable CPU
//	serial.write(tmMap.system_ctrl);
//	serial.run();
//
//	tmMap.dft_ctrl0.b.nc0_dft_en = 1;			// Connect the dmux to NC0
//	serial.write(tmMap.dft_ctrl0);
//	serial.run();
//
//	tmMap.dft_dmux.b.dmux0_sel = 88;			// Mux out low side comparator A to nFLT (was 47 on AC)		
//	serial.write(tmMap.dft_dmux);
//	serial.run();
//	lwait (500);
//
//	tmMap.pwm_comp1a.b.comp1a = 1023;		// Set Chan A to 0% duty cycle
//	serial.write(tmMap.pwm_comp1a);
//
//	tmMap.pwm_comp1b.b.comp1b = 1023;		// Set Chan B to 0% duty cycle
//	serial.write(tmMap.pwm_comp1b);
//
//	tmMap.pwm_comp1c.b.comp1c = 1023;		// Set Chan C to 0% duty cycle
//	serial.write(tmMap.pwm_comp1c); 
//
//	tmMap.pwm_comp2a.b.comp2a = 0;			// Set Chan A to 0% duty cycle
//	serial.write(tmMap.pwm_comp2a);
//
//	tmMap.pwm_comp2b.b.comp2b = 0;			// Set Chan B to 0% duty cycle
//	serial.write(tmMap.pwm_comp2b);
//
//	tmMap.pwm_comp2c.b.comp2c = 0;			// Set Chan C to 0% duty cycle
//	serial.write(tmMap.pwm_comp2c);
//	
//	tmMap.ftm_ft_en.b.vds_en = 0;			// Disable VDS fault
//	serial.write(tmMap.ftm_ft_en);
//	serial.run();
//
//	gprclosek(	GPK4_Connect_APU_to_OUTA,
//				GPK5_Connect_APU_to_OUTB,
//				GPK6_Connect_APU_to_OUTC ); //Connect OUTX to APUs
//
//	apu12set( OUTA_APU14_GP ,	APU12_FV,	0, APU12_10V, APU12_200MA, APU12_PIN_TO_VI ); //Set the voltage to the comparator to be about half of the voltage of the signal
//	apu12set( OUTB_APU15_GP ,	APU12_FV,	0, APU12_10V, APU12_200MA, APU12_PIN_TO_VI ); //Set the voltage to the comparator to be about half of the voltage of the signal
//	apu12set( OUTC_APU16_GP ,	APU12_FV,	0, APU12_10V, APU12_200MA, APU12_PIN_TO_VI ); //Set the voltage to the comparator to be about half of the voltage of the signal
//
////
//// Enable the PWM
////
//	tmMap.per_enable.b.pdsp_en = 0;			// Disable the PDSP
//	tmMap.per_enable.b.pwm_en = 1;			// Enable the PWM
//	serial.write(tmMap.per_enable);
//	serial.run();
//
//	tmMap.ftm_ft_en.b.wd_en = 1;				// Keep the WD enabled
//	serial.write(tmMap.per_enable);
//	serial.run();
//	lwait(500);
//
//	cbitclose( CBIT_20_Connect_QMS_to_NC0 ); //Connect QMS to NC0
//	lwait(1 MSEC);
//	qmsset( QMSB_GP, QMS_10V, QMS_10KHZ );
//
//	sp100set(VBB1_SPU_GP, SP_FVAWG, 0.0, SP_30V, SP_100MA );
//	apu12set( OUTA_APU14_GP ,	APU12_FV,	0, APU12_10V, APU12_200MA, APU12_PIN_TO_VI ); //Set the voltage to the comparator to be about half of the voltage of the signal
//
//	sp100awgselect( SA_SPUA_GP, "VDS_THOLD_LOW_AWG", 1, 1, (sizeof(VDS_THOLD_LOW_AWG_Data)/sizeof(double)) , 0 );
//	sp100adcmode( SA_SPUA_GP, SP_MV_1X, SP_MI_OFF, 1 );
//	qmsadcmode( QMSB_GP, QMS_ADC16 );
//
//	mcuconnect( MCU_CH0, "GROUP%d", SA_SPUA_GP);
//	mcuconnect( MCU_CH0, "GROUP%d", QMSB_GP);
//	lwait(500);
//
//	mcurun( VDS_THOLD_SEQ, MCU_NODIGITAL );
//	
//	namearray( "vdsA_00_thold_l" , NAMEARRAY_QMS_DSP, QMSB_GP, 1 );
//	lwait(500);
//
//	dspwhereat( "vdsA_00_thold_l", 1, 200, 0.4 );
//	groupgetresults( VDS_thold_LS_00_chA, NUM_SITES );
//	groupgetresults( OCP_thold_LS_00_chA, NUM_SITES );
//
//
//	FOR_EACH_SITE( site )
//	{
//		VDS_thold_LS_00_chA[site].value = VDS_THOLD_LOW_AWG_Data[(int)VDS_thold_LS_00_chA[site].value];
//		OCP_thold_LS_00_chA[site].value = VDS_thold_LS_00_chA[site].value;
//	}
//
//	if(VDS_thold_LS_00_chA[0].value == 0)
//		lwait(1);

	return SUCCESS;
}
//	test_block=OVER_CURRENT_PROTECTION_TESTS;
//     
//	int site; 
//
//	RESULTS_STR VDS_thold_HS_00_chA[NUM_SITES], VDS_thold_HS_00_chB[NUM_SITES], VDS_thold_HS_00_chC[NUM_SITES];
//	RESULTS_STR VDS_thold_HS_01_chA[NUM_SITES], VDS_thold_HS_01_chB[NUM_SITES], VDS_thold_HS_01_chC[NUM_SITES];
//	RESULTS_STR VDS_thold_HS_10_chA[NUM_SITES], VDS_thold_HS_10_chB[NUM_SITES], VDS_thold_HS_10_chC[NUM_SITES];
//	RESULTS_STR VDS_thold_HS_11_chA[NUM_SITES], VDS_thold_HS_11_chB[NUM_SITES], VDS_thold_HS_11_chC[NUM_SITES];
//
//	RESULTS_STR OCP_thold_HS_00_chA[NUM_SITES], OCP_thold_HS_00_chB[NUM_SITES], OCP_thold_HS_00_chC[NUM_SITES];
//	RESULTS_STR OCP_thold_HS_01_chA[NUM_SITES], OCP_thold_HS_01_chB[NUM_SITES], OCP_thold_HS_01_chC[NUM_SITES];
//	RESULTS_STR OCP_thold_HS_10_chA[NUM_SITES], OCP_thold_HS_10_chB[NUM_SITES], OCP_thold_HS_10_chC[NUM_SITES];
//	RESULTS_STR OCP_thold_HS_11_chA[NUM_SITES], OCP_thold_HS_11_chB[NUM_SITES], OCP_thold_HS_11_chC[NUM_SITES];
//
//	RESULTS_STR VDS_thold_LS_00_chA[NUM_SITES], VDS_thold_LS_00_chB[NUM_SITES], VDS_thold_LS_00_chC[NUM_SITES];
//	RESULTS_STR VDS_thold_LS_01_chA[NUM_SITES], VDS_thold_LS_01_chB[NUM_SITES], VDS_thold_LS_01_chC[NUM_SITES];
//	RESULTS_STR VDS_thold_LS_10_chA[NUM_SITES], VDS_thold_LS_10_chB[NUM_SITES], VDS_thold_LS_10_chC[NUM_SITES];
//	RESULTS_STR VDS_thold_LS_11_chA[NUM_SITES], VDS_thold_LS_11_chB[NUM_SITES], VDS_thold_LS_11_chC[NUM_SITES];
//
//	RESULTS_STR OCP_thold_LS_00_chA[NUM_SITES], OCP_thold_LS_00_chB[NUM_SITES], OCP_thold_LS_00_chC[NUM_SITES];
//	RESULTS_STR OCP_thold_LS_01_chA[NUM_SITES], OCP_thold_LS_01_chB[NUM_SITES], OCP_thold_LS_01_chC[NUM_SITES];
//	RESULTS_STR OCP_thold_LS_10_chA[NUM_SITES], OCP_thold_LS_10_chB[NUM_SITES], OCP_thold_LS_10_chC[NUM_SITES];
//	RESULTS_STR OCP_thold_LS_11_chA[NUM_SITES], OCP_thold_LS_11_chB[NUM_SITES], OCP_thold_LS_11_chC[NUM_SITES];
//
//	tmMap.init();
//
//	int	dss_divider = (int)(MASTER_CLOCK_FREQ_50MHZ/(FREQ_50KHZ));
//	dpinperiod( dss_divider );
////
////    _  _ _      _         _    _          _     _            ___   ___ ___       _            _     _          ___ _  _ ___  
////   | || (_)__ _| |_    __(_)__| |___   __| |_ _(_)_ _____   / _ \ / __| _ \   __| |_  ___ _ _| |_  | |_ ___   / __| \| |   \ 
////   | __ | / _` | ' \  (_-< / _` / -_) / _` | '_| \ V / -_) | (_) | (__|  _/  (_-< ' \/ _ \ '_|  _| |  _/ _ \ | (_ | .` | |) |
////   |_||_|_\__, |_||_| /__/_\__,_\___| \__,_|_| |_|\_/\___|  \___/ \___|_|( ) /__/_||_\___/_|  \__|  \__\___/  \___|_|\_|___/ 
////          |___/                                                          |/                                                  
////
//// Standard setup
////	
//	cbitclose(	ROSC_to_NC_or_24p9k_K59, 
//				VREF_to_NC_or_CAP_K8 );
//	cbitclose(	nFLT_PIN22_to_NC_or_QMSB_K54);
//	gprclosem(	VBB_PIN11_SPUD_GPM12, 
//				VIN_PIN21_APU21_GPM26 );
//	gprclosek(	VBIAS_PIN16_APU16_GPK17, 
//				VREF_PIN7_APU7_GPK8 );
////
//// Connect APUs to Sx
////
//	gprclosem(	SA_PIN0_SPUA_GPM1,
//				SB_PIN1_SPUB_GPM2,
//				SC_PIN2_SPUC_GPM3 );
//	lwait(2 MSEC);
//
//	qmsset( QMSB_GP, QMS_10V, QMS_10KHZ );
//	dspfreedata_all();
//
//	dpinviset( "ROSC", DPIN_LOAD, 5, DPIN_8V, DPIN_8UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on ROSC (Test Mode Output)
//
//	dpinforce( "PWM", "0", DIG_HI_3, DIG_LO );
//	dpinviset( "PWM", DPIN_LOAD, DIG_HI_3, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on PWM (SCK) 
//	if(TM_FGRD_pullup == true) //Change Boolean in Continuity
//	{	
//		dpinforce( "GPBUF", "0", DIG_HI_3, DIG_LO );
//		dpinviset( "GPBUF", DPIN_LOAD, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on GPBUF (SDS)
//	}
//
//	apu12set(VBIAS_APU16_GP, APU12_FV, 12.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
//	apu12set(VIN_APU21_GP, APU12_FV, 5.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
//	apu12set(VREF_APU7_GP, APU12_FV, 2.5, APU12_3p6V, APU12_200MA, APU12_PIN_TO_VI );
//	sp100set(VBB_SPUD_GP, SP_FV, 20.0, SP_100V, SP_100MA );
//
//	lwait(1 MSEC);
//	dpinforce( "PWM", "1", DIG_HI_3, DIG_LO );
//	dpinforce( "GPBUF", "1", DIG_HI_3, DIG_LO );
//	lwait(500);
//	Test_Mode_Unlock();
//	lwait(500);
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
////	serial.run();
//
//	tmMap.per_enable.b.pdsp_en = 0;				// Disable the PDSP
//	tmMap.per_enable.b.pwm_en = 0;				// Enable the PWM
//	tmMap.per_enable.b.i2c_en = 1;				// Keep I2C enabled
//	tmMap.per_enable.b.watchdog_en =1;			// keep Watchdog enabled
//	serial.write(tmMap.per_enable);
//	serial.run();
//
//	tmMap.vds_cfg.b.ocp_th_sel = 0;				// Set OCP threshold to 0.5V
//	serial.write(tmMap.vds_cfg);
////	serial.run();
//
//	tmMap.pwm_ph_ctrl.b.ph_a_en = 1;			// Enable phase A
//	tmMap.pwm_ph_ctrl.b.ph_b_en = 1;			// Enable phase B
//	tmMap.pwm_ph_ctrl.b.ph_c_en = 1;			// Enable phase C
//	serial.write(tmMap.pwm_ph_ctrl);
////	serial.run();
//
//	tmMap.pwm_period_cfg.b.period = 128;		// Set period to 1023 (was 128)
//	serial.write(tmMap.pwm_period_cfg);
////	serial.run();
//
//	//serial.read(tmMap.hw_password_ctrl); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
//	//serial.run();
//	//serial.dequeue(temp_read_result);
////
//// Setup test modes to measure OCP threshold for channels A, B, and C
////
//	tmMap.system_ctrl.b.cpu_en = 0;				// disable CPU
//	serial.write(tmMap.system_ctrl);
//	serial.run();
//
////	tmMap.dft_ctrl0.b.cpu_en = 0;				// Disable the CPU
//	tmMap.dft_ctrl0.b.nflt_dft_en = 1;			// Connect DMUX0 to nFLT
//	serial.write(tmMap.dft_ctrl0);
////	serial.run();
//
//	//serial.read(tmMap.hw_password_ctrl); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
//	//serial.run();
//	//serial.dequeue(temp_read_result);
//
//	tmMap.dft_dmux.b.dmux0_sel = 50;			// Mux out high side comparator A to nFLT
//	serial.write(tmMap.dft_dmux);
////	serial.run();
//
//	tmMap.pwm_comp1a.b.comp1a = 64;			// Set Chan A to 100% duty cycle - were all 64s
//	serial.write(tmMap.pwm_comp1a);
////	serial.run();
//
//	tmMap.pwm_comp1b.b.comp1b = 64;			// Set Chan B to 100% duty cycle
//	serial.write(tmMap.pwm_comp1b);
////	serial.run();
//
//	tmMap.pwm_comp1c.b.comp1c = 64;			// Set Chan C to 100% duty cycle
//	serial.write(tmMap.pwm_comp1c);
////	serial.run();
//
//	tmMap.pwm_comp2a.b.comp2a = 64;			// Set Chan A to 100% duty cycle
//	serial.write(tmMap.pwm_comp2a);
////	serial.run();
//
//	tmMap.pwm_comp2b.b.comp2b = 64;			// Set Chan B to 100% duty cycle
//	serial.write(tmMap.pwm_comp2b);
////	serial.run();
//
//	tmMap.pwm_comp2c.b.comp2c = 64;			// Set Chan C to 100% duty cycle
//	serial.write(tmMap.pwm_comp2c);
////	serial.run();
//
//	tmMap.ftm_ft_en.b.vds_en = 0;			// Disable VDS fault
//	serial.write(tmMap.ftm_ft_en);
//	serial.run();							// Now run all the test patterns
//
//	serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
//	serial.run();
//	serial.dequeue(temp_read_result);
////
//// Set Sx to VBB
////
//	sp100set(SA_SPUA_GP, SP_FV, 20.0, SP_100V, SP_100MA );
//	sp100set(SB_SPUB_GP, SP_FV, 20.0, SP_100V, SP_100MA );
//	sp100set(SC_SPUC_GP, SP_FV, 20.0, SP_100V, SP_100MA );
//	lwait(2 MSEC);
////
//// Enable the PWM
////
//	tmMap.per_enable.b.pdsp_en = 0;			// Disable the PDSP
//	tmMap.per_enable.b.pwm_en = 1;			// Enable the PWM
//	tmMap.per_enable.b.i2c_en = 1;			// Keep I2C enabled
//	tmMap.per_enable.b.watchdog_en =1;		// Keep Watchdog enabled
//	serial.write(tmMap.per_enable);
//	serial.run();
//
//	serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
//	serial.run();
//	serial.dequeue(temp_read_result);
//
//	//serial.read(tmMap.hw_password_ctrl); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
//	//serial.run();
//	//serial.dequeue(temp_read_result);
////
////   __   _____  ___   _____ _        _    _      ___ _                       _     _   
////   \ \ / /   \/ __| |_   _| |_  ___| |__| |    / __| |_  __ _ _ _  _ _  ___| |   /_\  
////    \ V /| |) \__ \   | | | ' \/ _ \ / _` |_  | (__| ' \/ _` | ' \| ' \/ -_) |  / _ \ 
////     \_/ |___/|___/   |_| |_||_\___/_\__,_( )  \___|_||_\__,_|_||_|_||_\___|_| /_/ \_\
////                                          |/                                          
//// Ramp down Sx to VBB-4V until the comparator trips. Record trip voltage.
////
//	sp100set(SA_SPUA_GP, SP_FVAWG, 20.0, SP_100V, SP_100MA );
//	sp100awgselect( SA_SPUA_GP, "VDS_THOLD_AWG", 1, 1, (sizeof(VDS_THOLD_AWG_Data)/sizeof(double)) , 0 );
//	sp100adcmode( SA_SPUA_GP, SP_MV_1X, SP_MI_OFF, 1 );
//	qmsadcmode( QMSB_GP, QMS_ADC16 );
//
//	mcumode(MCU_CH0, MCU_CLK, 2500, MCU_CLKA, MCU_TRIGNORMAL, 0.0 );
//
//	mcuconnect( MCU_CH0, "GROUP%d", SA_SPUA_GP);
//	mcuconnect( MCU_CH0, "GROUP%d", QMSB_GP);
//	lwait(500);
//
//	mcurun( VDS_THOLD_SEQ, MCU_NODIGITAL );
//	
//	namearray( "vdsA_00_thold" , NAMEARRAY_QMS_DSP, QMSB_GP, 1 );
//	lwait(500);
//
//	dspwhereat( "vdsA_00_thold", 1, 200, 0.3 );
//	groupgetresults( VDS_thold_HS_00_chA, NUM_SITES );
//	groupgetresults( OCP_thold_HS_00_chA, NUM_SITES );
//
//	FOR_EACH_SITE( site )
//	{
//		VDS_thold_HS_00_chA[site].value = VDS_THOLD_AWG_Data[(int)VDS_thold_HS_00_chA[site].value];
//		OCP_thold_HS_00_chA[site].value = 20 - VDS_thold_HS_00_chA[site].value;
//	}
////
//// Run the 01 setting
////
//	tmMap.per_enable.b.pdsp_en = 0;				// Disable the PDSP
//	tmMap.per_enable.b.pwm_en = 0;				// Enable the PWM
//	tmMap.per_enable.b.i2c_en = 1;				// Keep I2C enabled
//	tmMap.per_enable.b.watchdog_en =1;			// keep Watchdog enabled
//	serial.write(tmMap.per_enable);
//	serial.run();
//
//	tmMap.vds_cfg.b.ocp_th_sel = 1;				// Set OCP threshold to 0.75V, 01 setting
//	serial.write(tmMap.vds_cfg);
////	serial.run();
//
//	tmMap.per_enable.b.pdsp_en = 0;				// Disable the PDSP
//	tmMap.per_enable.b.pwm_en = 1;				// Enable the PWM
//	tmMap.per_enable.b.i2c_en = 1;				// Keep I2C enabled
//	tmMap.per_enable.b.watchdog_en =1;			// keep Watchdog enabled
//	serial.write(tmMap.per_enable);
//	serial.run();
//
//	sp100set(SA_SPUA_GP, SP_FVAWG, 20.0, SP_100V, SP_100MA );
//
//	lwait(500);
//
//	mcurun( VDS_THOLD_SEQ, MCU_NODIGITAL );
//	
//	namearray( "vdsA_01_thold" , NAMEARRAY_QMS_DSP, QMSB_GP, 1 );
//	lwait(500);
//
//	dspwhereat( "vdsA_01_thold", 1, 200, 0.3 );
//	groupgetresults( VDS_thold_HS_01_chA, NUM_SITES );
//	groupgetresults( OCP_thold_HS_01_chA, NUM_SITES );
//
//	FOR_EACH_SITE( site )
//	{
//		VDS_thold_HS_01_chA[site].value = VDS_THOLD_AWG_Data[(int)VDS_thold_HS_01_chA[site].value];
//		OCP_thold_HS_01_chA[site].value = 20 - VDS_thold_HS_01_chA[site].value;
//	}
////
//// Run the 10 setting
////
//	tmMap.per_enable.b.pdsp_en = 0;				// Disable the PDSP
//	tmMap.per_enable.b.pwm_en = 0;				// Enable the PWM
//	tmMap.per_enable.b.i2c_en = 1;				// Keep I2C enabled
//	tmMap.per_enable.b.watchdog_en =1;			// keep Watchdog enabled
//	serial.write(tmMap.per_enable);
//	serial.run();
//
//	tmMap.vds_cfg.b.ocp_th_sel = 2;				// Set OCP threshold to 1.0V, 10 setting
//	serial.write(tmMap.vds_cfg);
////	serial.run();
//
//	tmMap.per_enable.b.pdsp_en = 0;				// Disable the PDSP
//	tmMap.per_enable.b.pwm_en = 1;				// Enable the PWM
//	tmMap.per_enable.b.i2c_en = 1;				// Keep I2C enabled
//	tmMap.per_enable.b.watchdog_en =1;			// keep Watchdog enabled
//	serial.write(tmMap.per_enable);
//	serial.run();
//
//	sp100set(SA_SPUA_GP, SP_FVAWG, 20.0, SP_100V, SP_100MA );
//
//	lwait(500);
//
//	mcurun( VDS_THOLD_SEQ, MCU_NODIGITAL );
//	
//	namearray( "vdsA_10_thold" , NAMEARRAY_QMS_DSP, QMSB_GP, 1 );
//	lwait(500);
//
//	dspwhereat( "vdsA_10_thold", 1, 200, 0.3 );
//	groupgetresults( VDS_thold_HS_10_chA, NUM_SITES );
//	groupgetresults( OCP_thold_HS_10_chA, NUM_SITES );
//
//	FOR_EACH_SITE( site )
//	{
//		VDS_thold_HS_10_chA[site].value = VDS_THOLD_AWG_Data[(int)VDS_thold_HS_10_chA[site].value];
//		OCP_thold_HS_10_chA[site].value = 20 - VDS_thold_HS_10_chA[site].value;
//	}
////
//// Run the 11 setting
////
//	tmMap.per_enable.b.pdsp_en = 0;				// Disable the PDSP
//	tmMap.per_enable.b.pwm_en = 0;				// Enable the PWM
//	tmMap.per_enable.b.i2c_en = 1;				// Keep I2C enabled
//	tmMap.per_enable.b.watchdog_en =1;			// keep Watchdog enabled
//	serial.write(tmMap.per_enable);
//	serial.run();
//
//	tmMap.vds_cfg.b.ocp_th_sel = 3;				// Set OCP threshold to 1.5V, 11 setting
//	serial.write(tmMap.vds_cfg);
////	serial.run();
//
//	tmMap.per_enable.b.pdsp_en = 0;				// Disable the PDSP
//	tmMap.per_enable.b.pwm_en = 1;				// Enable the PWM
//	tmMap.per_enable.b.i2c_en = 1;				// Keep I2C enabled
//	tmMap.per_enable.b.watchdog_en =1;			// keep Watchdog enabled
//	serial.write(tmMap.per_enable);
//	serial.run();
//
//	sp100set(SA_SPUA_GP, SP_FVAWG, 20.0, SP_100V, SP_100MA );
//
//	lwait(500);
//
//	mcurun( VDS_THOLD_SEQ, MCU_NODIGITAL );
//	
//	namearray( "vdsA_11_thold" , NAMEARRAY_QMS_DSP, QMSB_GP, 1 );
//	lwait(500);
//
//	dspwhereat( "vdsA_11_thold", 1, 200, 0.3 );
//	groupgetresults( VDS_thold_HS_11_chA, NUM_SITES );
//	groupgetresults( OCP_thold_HS_11_chA, NUM_SITES );
//
//	FOR_EACH_SITE( site )
//	{
//		VDS_thold_HS_11_chA[site].value = VDS_THOLD_AWG_Data[(int)VDS_thold_HS_11_chA[site].value];
//		OCP_thold_HS_11_chA[site].value = 20 - VDS_thold_HS_11_chA[site].value;
//	}
//// Cleanup
//	tmMap.per_enable.b.pdsp_en = 0;				// Disable the PDSP
//	tmMap.per_enable.b.pwm_en = 0;				// Enable the PWM
//	tmMap.per_enable.b.i2c_en = 1;				// Keep I2C enabled
//	tmMap.per_enable.b.watchdog_en =1;			// keep Watchdog enabled
//	serial.write(tmMap.per_enable);
//	serial.run();
//
//	mcuconnect( MCU_CHLOFF, "GROUP%d",  SA_SPUA_GP);
//	sp100adcmode( SA_SPUA_GP, SP_MV_OFF, SP_MI_OFF, 1 );
//
//// Log the results
//	msLogResultAll( DSIndex++, VDS_thold_HS_00_chA, NUM_SITES);
//	msLogResultAll( DSIndex++, VDS_thold_HS_01_chA, NUM_SITES);
//	msLogResultAll( DSIndex++, VDS_thold_HS_10_chA, NUM_SITES);
//	msLogResultAll( DSIndex++, VDS_thold_HS_11_chA, NUM_SITES);
//	msLogResultAll( DSIndex++, OCP_thold_HS_00_chA, NUM_SITES);
//	msLogResultAll( DSIndex++, OCP_thold_HS_01_chA, NUM_SITES);
//	msLogResultAll( DSIndex++, OCP_thold_HS_10_chA, NUM_SITES);
//	msLogResultAll( DSIndex++, OCP_thold_HS_11_chA, NUM_SITES);
//	if fastBin()	return( msSiteStat( MS_ALL ) );
//
////
////   __   _____  ___   _____ _        _    _      ___ _                       _   ___ 
////   \ \ / /   \/ __| |_   _| |_  ___| |__| |    / __| |_  __ _ _ _  _ _  ___| | | _ )
////    \ V /| |) \__ \   | | | ' \/ _ \ / _` |_  | (__| ' \/ _` | ' \| ' \/ -_) | | _ \
////     \_/ |___/|___/   |_| |_||_\___/_\__,_( )  \___|_||_\__,_|_||_|_||_\___|_| |___/
////                                          |/                                        
////
//	tmMap.vds_cfg.b.ocp_th_sel = 0;				// Set OCP threshold to 0.5V
//	serial.write(tmMap.vds_cfg);
////	serial.run();
//
//	tmMap.dft_dmux.b.dmux0_sel = 51;			// Mux out high side comparator B to nFLT
//	serial.write(tmMap.dft_dmux);
//	serial.run();
////
//// Set Sx to VBB
////
//	sp100set(SA_SPUA_GP, SP_FV, 20.0, SP_100V, SP_100MA );
//	sp100set(SB_SPUB_GP, SP_FV, 20.0, SP_100V, SP_100MA );
//	sp100set(SC_SPUC_GP, SP_FV, 20.0, SP_100V, SP_100MA );
//	lwait(2 MSEC);
////
//// Enable the PWM
////
//	tmMap.per_enable.b.pdsp_en = 0;			// Disable the PDSP
//	tmMap.per_enable.b.pwm_en = 1;			// Enable the PWM
//	tmMap.per_enable.b.i2c_en = 1;			// Keep I2C enabled
//	tmMap.per_enable.b.watchdog_en =1;		// Keep Watchdog enabled
//	serial.write(tmMap.per_enable);
//	serial.run();
////                                          |/                                        
//// Ramp down Sx to VBB-4V until the comparator trips. Record trip voltage.
////
//	sp100set(SB_SPUB_GP, SP_FVAWG, 20.0, SP_100V, SP_100MA );
//	sp100awgselect( SB_SPUB_GP, "VDS_THOLD_AWG", 1, 1, (sizeof(VDS_THOLD_AWG_Data)/sizeof(double)) , 0 );
//	sp100adcmode( SB_SPUB_GP, SP_MV_1X, SP_MI_OFF, 1 );
//
//	mcuconnect( MCU_CH0, "GROUP%d", SB_SPUB_GP);
//	lwait(500);
//
//	mcurun( VDS_THOLD_SEQ, MCU_NODIGITAL );
//	
//	namearray( "vdsB_00_thold" , NAMEARRAY_QMS_DSP, QMSB_GP, 1 );
//	lwait(500);
//
//	dspwhereat( "vdsB_00_thold", 1, 200, 0.3 );
//	groupgetresults( VDS_thold_HS_00_chB, NUM_SITES );
//	groupgetresults( OCP_thold_HS_00_chB, NUM_SITES );
//
//	FOR_EACH_SITE( site )
//	{
//		VDS_thold_HS_00_chB[site].value = VDS_THOLD_AWG_Data[(int)VDS_thold_HS_00_chB[site].value];
//		OCP_thold_HS_00_chB[site].value = 20 - VDS_thold_HS_00_chB[site].value;
//	}
////
//// Run the 01 setting
////
//	tmMap.per_enable.b.pdsp_en = 0;				// Disable the PDSP
//	tmMap.per_enable.b.pwm_en = 0;				// Enable the PWM
//	tmMap.per_enable.b.i2c_en = 1;				// Keep I2C enabled
//	tmMap.per_enable.b.watchdog_en =1;			// keep Watchdog enabled
//	serial.write(tmMap.per_enable);
//	serial.run();
//
//	tmMap.vds_cfg.b.ocp_th_sel = 1;				// Set OCP threshold to 0.75V, 01 setting
//	serial.write(tmMap.vds_cfg);
////	serial.run();
//
//	tmMap.per_enable.b.pdsp_en = 0;				// Disable the PDSP
//	tmMap.per_enable.b.pwm_en = 1;				// Enable the PWM
//	tmMap.per_enable.b.i2c_en = 1;				// Keep I2C enabled
//	tmMap.per_enable.b.watchdog_en =1;			// keep Watchdog enabled
//	serial.write(tmMap.per_enable);
//	serial.run();
//
//	sp100set(SB_SPUB_GP, SP_FVAWG, 20.0, SP_100V, SP_100MA );
//
//	lwait(500);
//
//	mcurun( VDS_THOLD_SEQ, MCU_NODIGITAL );
//	
//	namearray( "vdsB_01_thold" , NAMEARRAY_QMS_DSP, QMSB_GP, 1 );
//	lwait(500);
//
//	dspwhereat( "vdsB_01_thold", 1, 200, 0.3 );
//	groupgetresults( VDS_thold_HS_01_chB, NUM_SITES );
//	groupgetresults( OCP_thold_HS_01_chB, NUM_SITES );
//
//	FOR_EACH_SITE( site )
//	{
//		VDS_thold_HS_01_chB[site].value = VDS_THOLD_AWG_Data[(int)VDS_thold_HS_01_chB[site].value];
//		OCP_thold_HS_01_chB[site].value = 20 - VDS_thold_HS_01_chB[site].value;
//	}
////
//// Run the 10 setting
////
//	tmMap.per_enable.b.pdsp_en = 0;				// Disable the PDSP
//	tmMap.per_enable.b.pwm_en = 0;				// Enable the PWM
//	tmMap.per_enable.b.i2c_en = 1;				// Keep I2C enabled
//	tmMap.per_enable.b.watchdog_en =1;			// keep Watchdog enabled
//	serial.write(tmMap.per_enable);
//	serial.run();
//
//	tmMap.vds_cfg.b.ocp_th_sel = 2;				// Set OCP threshold to 1.0V, 10 setting
//	serial.write(tmMap.vds_cfg);
////	serial.run();
//
//	tmMap.per_enable.b.pdsp_en = 0;				// Disable the PDSP
//	tmMap.per_enable.b.pwm_en = 1;				// Enable the PWM
//	tmMap.per_enable.b.i2c_en = 1;				// Keep I2C enabled
//	tmMap.per_enable.b.watchdog_en =1;			// keep Watchdog enabled
//	serial.write(tmMap.per_enable);
//	serial.run();
//
//	sp100set(SB_SPUB_GP, SP_FVAWG, 20.0, SP_100V, SP_100MA );
//
//	lwait(500);
//
//	mcurun( VDS_THOLD_SEQ, MCU_NODIGITAL );
//	
//	namearray( "vdsB_10_thold" , NAMEARRAY_QMS_DSP, QMSB_GP, 1 );
//	lwait(500);
//
//	dspwhereat( "vdsB_10_thold", 1, 200, 0.3 );
//	groupgetresults( VDS_thold_HS_10_chB, NUM_SITES );
//	groupgetresults( OCP_thold_HS_10_chB, NUM_SITES );
//
//	FOR_EACH_SITE( site )
//	{
//		VDS_thold_HS_10_chB[site].value = VDS_THOLD_AWG_Data[(int)VDS_thold_HS_10_chB[site].value];
//		OCP_thold_HS_10_chB[site].value = 20 - VDS_thold_HS_10_chB[site].value;
//	}
////
//// Run the 11 setting
////
//	tmMap.per_enable.b.pdsp_en = 0;				// Disable the PDSP
//	tmMap.per_enable.b.pwm_en = 0;				// Enable the PWM
//	tmMap.per_enable.b.i2c_en = 1;				// Keep I2C enabled
//	tmMap.per_enable.b.watchdog_en =1;			// keep Watchdog enabled
//	serial.write(tmMap.per_enable);
//	serial.run();
//
//	tmMap.vds_cfg.b.ocp_th_sel = 3;				// Set OCP threshold to 1.5V, 11 setting
//	serial.write(tmMap.vds_cfg);
////	serial.run();
//
//	tmMap.per_enable.b.pdsp_en = 0;				// Disable the PDSP
//	tmMap.per_enable.b.pwm_en = 1;				// Enable the PWM
//	tmMap.per_enable.b.i2c_en = 1;				// Keep I2C enabled
//	tmMap.per_enable.b.watchdog_en =1;			// keep Watchdog enabled
//	serial.write(tmMap.per_enable);
//	serial.run();
//
//	sp100set(SB_SPUB_GP, SP_FVAWG, 20.0, SP_100V, SP_100MA );
//
//	lwait(500);
//
//	mcurun( VDS_THOLD_SEQ, MCU_NODIGITAL );
//	
//	namearray( "vdsB_11_thold" , NAMEARRAY_QMS_DSP, QMSB_GP, 1 );
//	lwait(500);
//
//	dspwhereat( "vdsB_11_thold", 1, 200, 0.3 );
//	groupgetresults( VDS_thold_HS_11_chB, NUM_SITES );
//	groupgetresults( OCP_thold_HS_11_chB, NUM_SITES );
//
//	FOR_EACH_SITE( site )
//	{
//		VDS_thold_HS_11_chB[site].value = VDS_THOLD_AWG_Data[(int)VDS_thold_HS_11_chB[site].value];
//		OCP_thold_HS_11_chB[site].value = 20 - VDS_thold_HS_11_chB[site].value;
//	}
//// Cleanup
//	tmMap.per_enable.b.pdsp_en = 0;				// Disable the PDSP
//	tmMap.per_enable.b.pwm_en = 0;				// Enable the PWM
//	tmMap.per_enable.b.i2c_en = 1;				// Keep I2C enabled
//	tmMap.per_enable.b.watchdog_en =1;			// keep Watchdog enabled
//	serial.write(tmMap.per_enable);
//	serial.run();
//
//	mcuconnect( MCU_CHLOFF, "GROUP%d",  SB_SPUB_GP);
//	sp100adcmode( SB_SPUB_GP, SP_MV_OFF, SP_MI_OFF, 1 );
//
//// Log the results
//	msLogResultAll( DSIndex++, VDS_thold_HS_00_chB, NUM_SITES);
//	msLogResultAll( DSIndex++, VDS_thold_HS_01_chB, NUM_SITES);
//	msLogResultAll( DSIndex++, VDS_thold_HS_10_chB, NUM_SITES);
//	msLogResultAll( DSIndex++, VDS_thold_HS_11_chB, NUM_SITES);
//	msLogResultAll( DSIndex++, OCP_thold_HS_00_chB, NUM_SITES);
//	msLogResultAll( DSIndex++, OCP_thold_HS_01_chB, NUM_SITES);
//	msLogResultAll( DSIndex++, OCP_thold_HS_10_chB, NUM_SITES);
//	msLogResultAll( DSIndex++, OCP_thold_HS_11_chB, NUM_SITES);
//	if fastBin()	return( msSiteStat( MS_ALL ) );
//
////	
////   __   _____  ___   _____ _        _    _      ___ _                       _    ___ 
////   \ \ / /   \/ __| |_   _| |_  ___| |__| |    / __| |_  __ _ _ _  _ _  ___| |  / __|
////    \ V /| |) \__ \   | | | ' \/ _ \ / _` |_  | (__| ' \/ _` | ' \| ' \/ -_) | | (__ 
////     \_/ |___/|___/   |_| |_||_\___/_\__,_( )  \___|_||_\__,_|_||_|_||_\___|_|  \___|
////                                          |/                                         
////
//	tmMap.vds_cfg.b.ocp_th_sel = 0;				// Set OCP threshold to 0.5V
//	serial.write(tmMap.vds_cfg);
////	serial.run();
//
//	tmMap.dft_dmux.b.dmux0_sel = 52;			// Mux out high side comparator C to nFLT
//	serial.write(tmMap.dft_dmux);
////	serial.run();
////
//// Set Sx to VBB
////
//	sp100set(SA_SPUA_GP, SP_FV, 20.0, SP_100V, SP_100MA );
//	sp100set(SB_SPUB_GP, SP_FV, 20.0, SP_100V, SP_100MA );
//	sp100set(SC_SPUC_GP, SP_FV, 20.0, SP_100V, SP_100MA );
//	lwait(2 MSEC);
////
//// Enable the PWM
////
//	tmMap.per_enable.b.pdsp_en = 0;			// Disable the PDSP
//	tmMap.per_enable.b.pwm_en = 1;			// Enable the PWM
//	tmMap.per_enable.b.i2c_en = 1;			// Keep I2C enabled
//	tmMap.per_enable.b.watchdog_en =1;		// Keep Watchdog enabled
//	serial.write(tmMap.per_enable);
//	serial.run();
////                                                                                 
//// Ramp down Sx to VBB-4V until the comparator trips. Record trip voltage.
////
//	sp100set(SC_SPUC_GP, SP_FVAWG, 20.0, SP_100V, SP_100MA );
//	sp100awgselect( SC_SPUC_GP, "VDS_THOLD_AWG", 1, 1, (sizeof(VDS_THOLD_AWG_Data)/sizeof(double)) , 0 );
//	sp100adcmode( SC_SPUC_GP, SP_MV_1X, SP_MI_OFF, 1 );
//
//	mcuconnect( MCU_CH0, "GROUP%d", SC_SPUC_GP);
//	lwait(500);
//
//	mcurun( VDS_THOLD_SEQ, MCU_NODIGITAL );
//	
//	namearray( "vdsC_00_thold" , NAMEARRAY_QMS_DSP, QMSB_GP, 1 );
//	lwait(500);
//
//	dspwhereat( "vdsC_00_thold", 1, 200, 0.3 );
//	groupgetresults( VDS_thold_HS_00_chC, NUM_SITES );
//	groupgetresults( OCP_thold_HS_00_chC, NUM_SITES );
//
//	FOR_EACH_SITE( site )
//	{
//		VDS_thold_HS_00_chC[site].value = VDS_THOLD_AWG_Data[(int)VDS_thold_HS_00_chC[site].value];
//		OCP_thold_HS_00_chC[site].value = 20 - VDS_thold_HS_00_chC[site].value;
//	}
////
//// Run the 01 setting
////
//	tmMap.per_enable.b.pdsp_en = 0;				// Disable the PDSP
//	tmMap.per_enable.b.pwm_en = 0;				// Enable the PWM
//	tmMap.per_enable.b.i2c_en = 1;				// Keep I2C enabled
//	tmMap.per_enable.b.watchdog_en =1;			// keep Watchdog enabled
//	serial.write(tmMap.per_enable);
//	serial.run();
//
//	tmMap.vds_cfg.b.ocp_th_sel = 1;				// Set OCP threshold to 0.75V, 01 setting
//	serial.write(tmMap.vds_cfg);
////	serial.run();
//
//	tmMap.per_enable.b.pdsp_en = 0;				// Disable the PDSP
//	tmMap.per_enable.b.pwm_en = 1;				// Enable the PWM
//	tmMap.per_enable.b.i2c_en = 1;				// Keep I2C enabled
//	tmMap.per_enable.b.watchdog_en =1;			// keep Watchdog enabled
//	serial.write(tmMap.per_enable);
//	serial.run();
//
//	sp100set(SC_SPUC_GP, SP_FVAWG, 20.0, SP_100V, SP_100MA );
//
//	lwait(500);
//
//	mcurun( VDS_THOLD_SEQ, MCU_NODIGITAL );
//	
//	namearray( "vdsC_01_thold" , NAMEARRAY_QMS_DSP, QMSB_GP, 1 );
//	lwait(500);
//
//	dspwhereat( "vdsC_01_thold", 1, 200, 0.3 );
//	groupgetresults( VDS_thold_HS_01_chC, NUM_SITES );
//	groupgetresults( OCP_thold_HS_01_chC, NUM_SITES );
//
//	FOR_EACH_SITE( site )
//	{
//		VDS_thold_HS_01_chC[site].value = VDS_THOLD_AWG_Data[(int)VDS_thold_HS_01_chC[site].value];
//		OCP_thold_HS_01_chC[site].value = 20 - VDS_thold_HS_01_chC[site].value;
//	}
////
//// Run the 10 setting
////
//	tmMap.per_enable.b.pdsp_en = 0;				// Disable the PDSP
//	tmMap.per_enable.b.pwm_en = 0;				// Enable the PWM
//	tmMap.per_enable.b.i2c_en = 1;				// Keep I2C enabled
//	tmMap.per_enable.b.watchdog_en =1;			// keep Watchdog enabled
//	serial.write(tmMap.per_enable);
//	serial.run();
//
//	tmMap.vds_cfg.b.ocp_th_sel = 2;				// Set OCP threshold to 1.0V, 10 setting
//	serial.write(tmMap.vds_cfg);
////	serial.run();
//
//	tmMap.per_enable.b.pdsp_en = 0;				// Disable the PDSP
//	tmMap.per_enable.b.pwm_en = 1;				// Enable the PWM
//	tmMap.per_enable.b.i2c_en = 1;				// Keep I2C enabled
//	tmMap.per_enable.b.watchdog_en =1;			// keep Watchdog enabled
//	serial.write(tmMap.per_enable);
//	serial.run();
//
//	sp100set(SC_SPUC_GP, SP_FVAWG, 20.0, SP_100V, SP_100MA );
//
//	lwait(500);
//
//	mcurun( VDS_THOLD_SEQ, MCU_NODIGITAL );
//	
//	namearray( "vdsC_10_thold" , NAMEARRAY_QMS_DSP, QMSB_GP, 1 );
//	lwait(500);
//
//	dspwhereat( "vdsC_10_thold", 1, 200, 0.3 );
//	groupgetresults( VDS_thold_HS_10_chC, NUM_SITES );
//	groupgetresults( OCP_thold_HS_10_chC, NUM_SITES );
//
//	FOR_EACH_SITE( site )
//	{
//		VDS_thold_HS_10_chC[site].value = VDS_THOLD_AWG_Data[(int)VDS_thold_HS_10_chC[site].value];
//		OCP_thold_HS_10_chC[site].value = 20 - VDS_thold_HS_10_chC[site].value;
//	}
////
//// Run the 11 setting
////
//	tmMap.per_enable.b.pdsp_en = 0;				// Disable the PDSP
//	tmMap.per_enable.b.pwm_en = 0;				// Enable the PWM
//	tmMap.per_enable.b.i2c_en = 1;				// Keep I2C enabled
//	tmMap.per_enable.b.watchdog_en =1;			// keep Watchdog enabled
//	serial.write(tmMap.per_enable);
//	serial.run();
//
//	tmMap.vds_cfg.b.ocp_th_sel = 3;				// Set OCP threshold to 1.5V, 11 setting
//	serial.write(tmMap.vds_cfg);
////	serial.run();
//
//	tmMap.per_enable.b.pdsp_en = 0;				// Disable the PDSP
//	tmMap.per_enable.b.pwm_en = 1;				// Enable the PWM
//	tmMap.per_enable.b.i2c_en = 1;				// Keep I2C enabled
//	tmMap.per_enable.b.watchdog_en =1;			// keep Watchdog enabled
//	serial.write(tmMap.per_enable);
//	serial.run();
//
//	sp100set(SC_SPUC_GP, SP_FVAWG, 20.0, SP_100V, SP_100MA );
//
//	lwait(500);
//
//	mcurun( VDS_THOLD_SEQ, MCU_NODIGITAL );
//	
//	namearray( "vdsC_11_thold" , NAMEARRAY_QMS_DSP, QMSB_GP, 1 );
//	lwait(500);
//
//	dspwhereat( "vdsC_11_thold", 1, 200, 0.3 );
//	groupgetresults( VDS_thold_HS_11_chC, NUM_SITES );
//	groupgetresults( OCP_thold_HS_11_chC, NUM_SITES );
//
//	FOR_EACH_SITE( site )
//	{
//		VDS_thold_HS_11_chC[site].value = VDS_THOLD_AWG_Data[(int)VDS_thold_HS_11_chC[site].value];
//		OCP_thold_HS_11_chC[site].value = 20 - VDS_thold_HS_11_chC[site].value;
//	}
//// Cleanup
//	tmMap.per_enable.b.pdsp_en = 0;				// Disable the PDSP
//	tmMap.per_enable.b.pwm_en = 0;				// Enable the PWM
//	tmMap.per_enable.b.i2c_en = 1;				// Keep I2C enabled
//	tmMap.per_enable.b.watchdog_en =1;			// keep Watchdog enabled
//	serial.write(tmMap.per_enable);
//	serial.run();
//// Cleanup
//	mcuconnect( MCU_CHLOFF, "GROUP%d",  SC_SPUC_GP);
//	mcuconnect( MCU_CHLOFF, "GROUP%d", QMSB_GP);
//	sp100adcmode( SC_SPUC_GP, SP_MV_OFF, SP_MI_OFF, 1 );
//	qmsadcmode( QMSB_GP, QMS_ADC_OFF );
//	qmsset(QMSB_GP, QMS_OFF, QMS_10KHZ );
//	cbitopen(nFLT_PIN22_to_NC_or_QMSB_K54);	// Disconnect QMS from nFLT
//
//	sp100set(SA_SPUA_GP, SP_OFF, 0.0, SP_100V, SP_100MA );
//	sp100set(SB_SPUB_GP, SP_OFF, 0.0, SP_100V, SP_100MA );
//	sp100set(SC_SPUC_GP, SP_OFF, 0.0, SP_100V, SP_100MA );
//
//	dpinforce( "PWM", "-", DIG_HI_1p8, DIG_LO );
//	dpinviset( "PWM", DPIN_OFF, DIG_HI_1p8, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on PWM (SCK) 
//	apu12set(VREF_APU7_GP, APU12_OFF, 0.0, APU12_3p6V, APU12_200MA, APU12_PIN_TO_VI );
//	apu12set(VIN_APU21_GP, APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
//	apu12set(VBIAS_APU16_GP, APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
//	sp100set(VBB_SPUD_GP, SP_OFF, 0.0, SP_100V, SP_100MA );
//	lwait(1 MSEC);
//	cbitopen(	ROSC_to_NC_or_24p9k_K59, 
//				VREF_to_NC_or_CAP_K8 );
//	gpropenm(	VBB_PIN11_SPUD_GPM12, 
//				VIN_PIN21_APU21_GPM26 );
//	gpropenk(	VBIAS_PIN16_APU16_GPK17, 
//				VREF_PIN7_APU7_GPK8 );
////
//// Disconnect SPUs from Sx
////
//	gpropenm(	SA_PIN0_SPUA_GPM1,
//				SB_PIN1_SPUB_GPM2,
//				SC_PIN2_SPUC_GPM3 );
//// Log the results
//	msLogResultAll( DSIndex++, VDS_thold_HS_00_chC, NUM_SITES);
//	msLogResultAll( DSIndex++, VDS_thold_HS_01_chC, NUM_SITES);
//	msLogResultAll( DSIndex++, VDS_thold_HS_10_chC, NUM_SITES);
//	msLogResultAll( DSIndex++, VDS_thold_HS_11_chC, NUM_SITES);
//	msLogResultAll( DSIndex++, OCP_thold_HS_00_chC, NUM_SITES);
//	msLogResultAll( DSIndex++, OCP_thold_HS_01_chC, NUM_SITES);
//	msLogResultAll( DSIndex++, OCP_thold_HS_10_chC, NUM_SITES);
//	msLogResultAll( DSIndex++, OCP_thold_HS_11_chC, NUM_SITES);
//	if fastBin()	return( msSiteStat( MS_ALL ) );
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
//
//
//
//
//
//
//
//
////
////    _                    _    _          _     _            ___   ___ ___       _            _     _        __   _____ ___ 
////   | |   _____ __ __  __(_)__| |___   __| |_ _(_)_ _____   / _ \ / __| _ \   __| |_  ___ _ _| |_  | |_ ___  \ \ / / _ ) _ )
////   | |__/ _ \ V  V / (_-< / _` / -_) / _` | '_| \ V / -_) | (_) | (__|  _/  (_-< ' \/ _ \ '_|  _| |  _/ _ \  \ V /| _ \ _ \
////   |____\___/\_/\_/  /__/_\__,_\___| \__,_|_| |_|\_/\___|  \___/ \___|_|( ) /__/_||_\___/_|  \__|  \__\___/   \_/ |___/___/
////                                                                        |/                                                 
////
//// Standard setup
////	
//	cbitclose(	ROSC_to_NC_or_24p9k_K59, 
//				VREF_to_NC_or_CAP_K8 );
//	cbitclose(	nFLT_PIN22_to_NC_or_QMSB_K54);
//	gprclosem(	VBB_PIN11_SPUD_GPM12, 
//				VIN_PIN21_APU21_GPM26 );
//	gprclosek(	VBIAS_PIN16_APU16_GPK17, 
//				VREF_PIN7_APU7_GPK8 ); 
////
//// Connect APUs to Sx
////
//	gprclosem(	SA_PIN0_SPUA_GPM1,
//				SB_PIN1_SPUB_GPM2,
//				SC_PIN2_SPUC_GPM3 );
//	lwait(2 MSEC);
//
//	qmsset( QMSB_GP, QMS_10V, QMS_10KHZ );
//	dspfreedata_all();
//
//	dpinforce( "PWM", "0", DIG_HI_3, DIG_LO );
//	dpinviset( "PWM", DPIN_LOAD, DIG_HI_3, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on PWM (SCK) 
//	if(TM_FGRD_pullup == true) //Change Boolean in Continuity
//	{	
//		dpinforce( "GPBUF", "0", DIG_HI_3, DIG_LO );
//		dpinviset( "GPBUF", DPIN_LOAD, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on GPBUF (SDS)
//	}
//	apu12set(VBIAS_APU16_GP, APU12_FV, 13.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
//	apu12set(VIN_APU21_GP, APU12_FV, 5.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );	// Was 5V
//	apu12set(VREF_APU7_GP, APU12_FV, 2.5, APU12_3p6V, APU12_200MA, APU12_PIN_TO_VI );
//	sp100set(VBB_SPUD_GP, SP_FV, 20.0, SP_100V, SP_100MA );
//
//	lwait(1 MSEC);
//	dpinforce( "PWM", "1", DIG_HI_3, DIG_LO );
//	dpinforce( "GPBUF", "1", DIG_HI_3, DIG_LO );
//	lwait(500);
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
//	//if(temp_read_result[0] != 1)
//	//	lwait(1 MSEC);
//
//	tmMap.pin_ctrl.b.nflt_pup = 0;				//disable nFLT pullup
//	tmMap.pin_ctrl.b.nbrake_pup = 0;			//disable SENN pullup
//	tmMap.pin_ctrl.b.fgrd_pup = 0;				//disable FGRD pullup
//	serial.write(tmMap.pin_ctrl);
//	serial.run();
//	lwait(500);
//
//	tmMap.per_enable.b.pdsp_en = 0;				// Disable the PDSP
//	tmMap.per_enable.b.pwm_en = 0;				// Enable the PWM
//	tmMap.per_enable.b.i2c_en = 1;				// Keep I2C enabled
//	tmMap.per_enable.b.watchdog_en =1;			// keep Watchdog enabled
//	serial.write(tmMap.per_enable);
//	serial.run();
//	lwait(500);
//
//	tmMap.vds_cfg.b.ocp_th_sel = 0;				// Set OCP threshold to 0.5V
//	serial.write(tmMap.vds_cfg);
//	serial.run();
//	lwait(500);
//
//	tmMap.pwm_ph_ctrl.b.ph_a_en = 1;			// Enable phase A
//	tmMap.pwm_ph_ctrl.b.ph_b_en = 1;			// Enable phase B
//	tmMap.pwm_ph_ctrl.b.ph_c_en = 1;			// Enable phase C
//	serial.write(tmMap.pwm_ph_ctrl);
//	serial.run();
//	lwait(500);
//
//	tmMap.pwm_period_cfg.b.period = 1023;		// Set period to 1023
//	serial.write(tmMap.pwm_period_cfg);
//	serial.run();
//	lwait(500);
//
//	serial.read(tmMap.hw_password_ctrl); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
//	serial.run();
//	serial.dequeue(temp_read_result);
////
//// Setup test modes to measure OCP threshold for channels A, B, and C 
////
//	tmMap.system_ctrl.b.cpu_en = 0;				// disable CPU
//	serial.write(tmMap.system_ctrl);
//	serial.run();
//
////	tmMap.dft_ctrl0.b.cpu_en = 0;				// Disable the CPU
//	tmMap.dft_ctrl0.b.nflt_dft_en = 1;			// Connect DMUX0 to nFLT
//	serial.write(tmMap.dft_ctrl0);
//	serial.run();
//		
//	serial.read(tmMap.dft_ctrl0);
//	serial.run();
//	serial.dequeue(temp_read_result); 
//
//	tmMap.dft_dmux.b.dmux0_sel = 47;			// Mux out low side comparator A to nFLT (was 47 on AC)		
//	serial.write(tmMap.dft_dmux);
//	serial.run();
//	lwait (500);
//
//	tmMap.pwm_comp1a.b.comp1a = 1023;		// Set Chan A to 0% duty cycle
//	serial.write(tmMap.pwm_comp1a);
//
//	tmMap.pwm_comp1b.b.comp1b = 1023;		// Set Chan B to 0% duty cycle
//	serial.write(tmMap.pwm_comp1b);
//
//	tmMap.pwm_comp1c.b.comp1c = 1023;		// Set Chan C to 0% duty cycle
//	serial.write(tmMap.pwm_comp1c); 
//
//	tmMap.pwm_comp2a.b.comp2a = 0;			// Set Chan A to 0% duty cycle
//	serial.write(tmMap.pwm_comp2a);
//
//	tmMap.pwm_comp2b.b.comp2b = 0;			// Set Chan B to 0% duty cycle
//	serial.write(tmMap.pwm_comp2b);
//
//	tmMap.pwm_comp2c.b.comp2c = 0;			// Set Chan C to 0% duty cycle
//	serial.write(tmMap.pwm_comp2c);
//	
//	tmMap.ftm_ft_en.b.vds_en = 0;			// Disable VDS fault
//	serial.write(tmMap.ftm_ft_en);
//	serial.run();
//
////
//// Set Sx to VBB
////
//	sp100set(SA_SPUA_GP, SP_FV, 0.0, SP_30V, SP_100MA );
//	sp100set(SB_SPUB_GP, SP_FV, 0.0, SP_30V, SP_100MA );
//	sp100set(SC_SPUC_GP, SP_FV, 0.0, SP_30V, SP_100MA );
//	lwait(2 MSEC);
////
//// Enable the PWM
////
//	tmMap.per_enable.b.pdsp_en = 0;			// Disable the PDSP
//	tmMap.per_enable.b.pwm_en = 1;			// Enable the PWM
//	tmMap.per_enable.b.i2c_en = 1;			// Keep I2C enabled
//	tmMap.per_enable.b.watchdog_en =1;		// Keep Watchdog enabled
//	serial.write(tmMap.per_enable);
//	serial.run();
//
//	serial.read(tmMap.hw_password_ctrl); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
//	serial.run();
//	serial.dequeue(temp_read_result);
//	//if(temp_read_result[0] == 0)
//	//	lwait(1);
////
////   __   _____  ___   _____ _        _    _      ___ _                       _     _   
////   \ \ / /   \/ __| |_   _| |_  ___| |__| |    / __| |_  __ _ _ _  _ _  ___| |   /_\  
////    \ V /| |) \__ \   | | | ' \/ _ \ / _` |_  | (__| ' \/ _` | ' \| ' \/ -_) |  / _ \ 
////     \_/ |___/|___/   |_| |_||_\___/_\__,_( )  \___|_||_\__,_|_||_|_||_\___|_| /_/ \_\
////                                          |/                                          
//// Ramp down Sx to VBB-4V until the comparator trips. Record trip voltage.
////
//	sp100set(SA_SPUA_GP, SP_FVAWG, 0.0, SP_30V, SP_100MA );
//	sp100awgselect( SA_SPUA_GP, "VDS_THOLD_LOW_AWG", 1, 1, (sizeof(VDS_THOLD_LOW_AWG_Data)/sizeof(double)) , 0 );
//	sp100adcmode( SA_SPUA_GP, SP_MV_1X, SP_MI_OFF, 1 );
//	qmsadcmode( QMSB_GP, QMS_ADC16 );
//
//	mcuconnect( MCU_CH0, "GROUP%d", SA_SPUA_GP);
//	mcuconnect( MCU_CH0, "GROUP%d", QMSB_GP);
//	lwait(500);
//
//	mcurun( VDS_THOLD_SEQ, MCU_NODIGITAL );
//	
//	namearray( "vdsA_00_thold_l" , NAMEARRAY_QMS_DSP, QMSB_GP, 1 );
//	lwait(500);
//
//	dspwhereat( "vdsA_00_thold_l", 1, 200, 0.4 );
//	groupgetresults( VDS_thold_LS_00_chA, NUM_SITES );
//	groupgetresults( OCP_thold_LS_00_chA, NUM_SITES );
//
//
//	FOR_EACH_SITE( site )
//	{
//		VDS_thold_LS_00_chA[site].value = VDS_THOLD_LOW_AWG_Data[(int)VDS_thold_LS_00_chA[site].value];
//		OCP_thold_LS_00_chA[site].value = VDS_thold_LS_00_chA[site].value;
//	}
//
//	if(VDS_thold_LS_00_chA[0].value == 0)
//		lwait(1);
////
//// Run the 01 setting
////
//	tmMap.per_enable.b.pdsp_en = 0;				// Disable the PDSP
//	tmMap.per_enable.b.pwm_en = 0;				// Enable the PWM
//	tmMap.per_enable.b.i2c_en = 1;				// Keep I2C enabled
//	tmMap.per_enable.b.watchdog_en =1;			// keep Watchdog enabled
//	serial.write(tmMap.per_enable);
//	serial.run();
//
//	tmMap.vds_cfg.b.ocp_th_sel = 1;				// Set OCP threshold to 0.75V, 01 setting
//	serial.write(tmMap.vds_cfg);
//	serial.run();
//
//	tmMap.per_enable.b.pdsp_en = 0;				// Disable the PDSP
//	tmMap.per_enable.b.pwm_en = 1;				// Enable the PWM
//	tmMap.per_enable.b.i2c_en = 1;				// Keep I2C enabled
//	tmMap.per_enable.b.watchdog_en =1;			// keep Watchdog enabled
//	serial.write(tmMap.per_enable);
//	serial.run();
//
//	sp100set(SA_SPUA_GP, SP_FVAWG, 0.0, SP_30V, SP_100MA );
//
//	lwait(500);
//
//	mcurun( VDS_THOLD_SEQ, MCU_NODIGITAL );
//	
//	namearray( "vdsA_01_thold_l" , NAMEARRAY_QMS_DSP, QMSB_GP, 1 );
//	lwait(500);
//
//	dspwhereat( "vdsA_01_thold_l", 1, 200, 0.4 );
//	groupgetresults( VDS_thold_LS_01_chA, NUM_SITES );
//	groupgetresults( OCP_thold_LS_01_chA, NUM_SITES );
//
//	FOR_EACH_SITE( site )
//	{
//		VDS_thold_LS_01_chA[site].value = VDS_THOLD_LOW_AWG_Data[(int)VDS_thold_LS_01_chA[site].value];
//		OCP_thold_LS_01_chA[site].value = VDS_thold_LS_01_chA[site].value;
//	}
////
//// Run the 10 setting
////
//	tmMap.per_enable.b.pdsp_en = 0;				// Disable the PDSP
//	tmMap.per_enable.b.pwm_en = 0;				// Enable the PWM
//	tmMap.per_enable.b.i2c_en = 1;				// Keep I2C enabled
//	tmMap.per_enable.b.watchdog_en =1;			// keep Watchdog enabled
//	serial.write(tmMap.per_enable);
//	serial.run();
//
//	tmMap.vds_cfg.b.ocp_th_sel = 2;				// Set OCP threshold to 1.0V, 10 setting
//	serial.write(tmMap.vds_cfg);
//	serial.run();
//
//	tmMap.per_enable.b.pdsp_en = 0;				// Disable the PDSP
//	tmMap.per_enable.b.pwm_en = 1;				// Enable the PWM
//	tmMap.per_enable.b.i2c_en = 1;				// Keep I2C enabled
//	tmMap.per_enable.b.watchdog_en =1;			// keep Watchdog enabled
//	serial.write(tmMap.per_enable);
//	serial.run();
//
//	sp100set(SA_SPUA_GP, SP_FVAWG, 0.0, SP_30V, SP_100MA );
//
//	lwait(500);
//
//	mcurun( VDS_THOLD_SEQ, MCU_NODIGITAL );
//	
//	namearray( "vdsA_10_thold_l" , NAMEARRAY_QMS_DSP, QMSB_GP, 1 );
//	lwait(500);
//
//	dspwhereat( "vdsA_10_thold_l", 1, 200, 0.4 );
//	groupgetresults( VDS_thold_LS_10_chA, NUM_SITES );
//	groupgetresults( OCP_thold_LS_10_chA, NUM_SITES );
//
//	FOR_EACH_SITE( site )
//	{
//		VDS_thold_LS_10_chA[site].value = VDS_THOLD_LOW_AWG_Data[(int)VDS_thold_LS_10_chA[site].value];
//		OCP_thold_LS_10_chA[site].value = VDS_thold_LS_10_chA[site].value;
//	}
//	
////
//// Run the 11 setting
////
//	tmMap.per_enable.b.pdsp_en = 0;				// Disable the PDSP
//	tmMap.per_enable.b.pwm_en = 0;				// Enable the PWM
//	tmMap.per_enable.b.i2c_en = 1;				// Keep I2C enabled
//	tmMap.per_enable.b.watchdog_en =1;			// keep Watchdog enabled
//	serial.write(tmMap.per_enable);
//	serial.run();
//
//	tmMap.vds_cfg.b.ocp_th_sel = 3;				// Set OCP threshold to 1.5V, 11 setting
//	serial.write(tmMap.vds_cfg);
//	serial.run();
//
//	tmMap.per_enable.b.pdsp_en = 0;				// Disable the PDSP
//	tmMap.per_enable.b.pwm_en = 1;				// Enable the PWM
//	tmMap.per_enable.b.i2c_en = 1;				// Keep I2C enabled
//	tmMap.per_enable.b.watchdog_en =1;			// keep Watchdog enabled
//	serial.write(tmMap.per_enable);
//	serial.run();
//
//	sp100set(SA_SPUA_GP, SP_FVAWG, 0.0, SP_30V, SP_100MA );
//
//	lwait(500);
//
//	mcurun( VDS_THOLD_SEQ, MCU_NODIGITAL );
//	
//	namearray( "vdsA_11_thold_l" , NAMEARRAY_QMS_DSP, QMSB_GP, 1 );
//	lwait(500);
//
//	dspwhereat( "vdsA_11_thold_l", 1, 200, 0.4 );
//	groupgetresults( VDS_thold_LS_11_chA, NUM_SITES );
//	groupgetresults( OCP_thold_LS_11_chA, NUM_SITES );
//
//	FOR_EACH_SITE( site )
//	{
//		VDS_thold_LS_11_chA[site].value = VDS_THOLD_LOW_AWG_Data[(int)VDS_thold_LS_11_chA[site].value];
//		OCP_thold_LS_11_chA[site].value = VDS_thold_LS_11_chA[site].value;
//	}
//// Cleanup
//	tmMap.per_enable.b.pdsp_en = 0;				// Disable the PDSP
//	tmMap.per_enable.b.pwm_en = 0;				// Enable the PWM
//	tmMap.per_enable.b.i2c_en = 1;				// Keep I2C enabled
//	tmMap.per_enable.b.watchdog_en =1;			// keep Watchdog enabled
//	serial.write(tmMap.per_enable);
//	serial.run();
//
//	mcuconnect( MCU_CHLOFF, "GROUP%d",  SA_SPUA_GP);
//	sp100adcmode( SA_SPUA_GP, SP_MV_OFF, SP_MI_OFF, 1 );
//
//// Log the results
/////////////uncomment to move logging back to here
//	//msLogResultAll( DSIndex++, VDS_thold_LS_00_chA, NUM_SITES);
//	//msLogResultAll( DSIndex++, VDS_thold_LS_01_chA, NUM_SITES);
//	//msLogResultAll( DSIndex++, VDS_thold_LS_10_chA, NUM_SITES);
//	//msLogResultAll( DSIndex++, VDS_thold_LS_11_chA, NUM_SITES);
//	//msLogResultAll( DSIndex++, OCP_thold_LS_00_chA, NUM_SITES);
//	//msLogResultAll( DSIndex++, OCP_thold_LS_01_chA, NUM_SITES);
//	//msLogResultAll( DSIndex++, OCP_thold_LS_10_chA, NUM_SITES);
//	//msLogResultAll( DSIndex++, OCP_thold_LS_11_chA, NUM_SITES);
//	//if fastBin()	return( msSiteStat( MS_ALL ) );
//
//
////
////   __   _____  ___   _____ _        _    _      ___ _                       _   ___ 
////   \ \ / /   \/ __| |_   _| |_  ___| |__| |    / __| |_  __ _ _ _  _ _  ___| | | _ )
////    \ V /| |) \__ \   | | | ' \/ _ \ / _` |_  | (__| ' \/ _` | ' \| ' \/ -_) | | _ \
////     \_/ |___/|___/   |_| |_||_\___/_\__,_( )  \___|_||_\__,_|_||_|_||_\___|_| |___/
////                                          |/                                        
////
//	tmMap.vds_cfg.b.ocp_th_sel = 0;				// Set OCP threshold to 0.5V
//	serial.write(tmMap.vds_cfg);
//	serial.run();
//
//	tmMap.dft_dmux.b.dmux0_sel = 48;			// Mux out high side comparator B to nFLT
//	serial.write(tmMap.dft_dmux);
//	serial.run();
////
//// Set Sx to VBB
////
//	sp100set(SA_SPUA_GP, SP_FV, 0.0, SP_30V, SP_100MA );
//	sp100set(SB_SPUB_GP, SP_FV, 0.0, SP_30V, SP_100MA );
//	sp100set(SC_SPUC_GP, SP_FV, 0.0, SP_30V, SP_100MA );
//	lwait(2 MSEC);
////
//// Enable the PWM
////
//	tmMap.per_enable.b.pdsp_en = 0;			// Disable the PDSP
//	tmMap.per_enable.b.pwm_en = 1;			// Enable the PWM
//	tmMap.per_enable.b.i2c_en = 1;			// Keep I2C enabled
//	tmMap.per_enable.b.watchdog_en =1;		// Keep Watchdog enabled
//	serial.write(tmMap.per_enable);
//	serial.run();
////                                          |/                                        
//// Ramp down Sx to VBB-4V until the comparator trips. Record trip voltage.
////
//	sp100set(SB_SPUB_GP, SP_FVAWG, 0.0, SP_30V, SP_100MA );
//	sp100awgselect( SB_SPUB_GP, "VDS_THOLD_LOW_AWG", 1, 1, (sizeof(VDS_THOLD_LOW_AWG_Data)/sizeof(double)) , 0 );
//	sp100adcmode( SB_SPUB_GP, SP_MV_1X, SP_MI_OFF, 1 );
//
//	mcuconnect( MCU_CH0, "GROUP%d", SB_SPUB_GP);
//	lwait(500);
//
//	mcurun( VDS_THOLD_SEQ, MCU_NODIGITAL );
//	
//	namearray( "vdsB_00_thold_l" , NAMEARRAY_QMS_DSP, QMSB_GP, 1 );
//	lwait(500);
//
//	dspwhereat( "vdsB_00_thold_l", 1, 200, 0.4 );
//	groupgetresults( VDS_thold_LS_00_chB, NUM_SITES );
//	groupgetresults( OCP_thold_LS_00_chB, NUM_SITES );
//
//	FOR_EACH_SITE( site )
//	{
//		VDS_thold_LS_00_chB[site].value = VDS_THOLD_LOW_AWG_Data[(int)VDS_thold_LS_00_chB[site].value];
//		OCP_thold_LS_00_chB[site].value = VDS_thold_LS_00_chB[site].value;
//	}
////
//// Run the 01 setting
////
//	tmMap.per_enable.b.pdsp_en = 0;				// Disable the PDSP
//	tmMap.per_enable.b.pwm_en = 0;				// Enable the PWM
//	tmMap.per_enable.b.i2c_en = 1;				// Keep I2C enabled
//	tmMap.per_enable.b.watchdog_en =1;			// keep Watchdog enabled
//	serial.write(tmMap.per_enable);
//	serial.run();
//
//	tmMap.vds_cfg.b.ocp_th_sel = 1;				// Set OCP threshold to 0.75V, 01 setting
//	serial.write(tmMap.vds_cfg);
//	serial.run();
//
//	tmMap.per_enable.b.pdsp_en = 0;				// Disable the PDSP
//	tmMap.per_enable.b.pwm_en = 1;				// Enable the PWM
//	tmMap.per_enable.b.i2c_en = 1;				// Keep I2C enabled
//	tmMap.per_enable.b.watchdog_en =1;			// keep Watchdog enabled
//	serial.write(tmMap.per_enable);
//	serial.run();
//
//	sp100set(SB_SPUB_GP, SP_FVAWG, 0.0, SP_30V, SP_100MA );
//
//	lwait(500);
//
//	mcurun( VDS_THOLD_SEQ, MCU_NODIGITAL );
//	
//	namearray( "vdsB_01_thold_l" , NAMEARRAY_QMS_DSP, QMSB_GP, 1 );
//	lwait(500);
//
//	dspwhereat( "vdsB_01_thold_l", 1, 200, 0.4 );
//	groupgetresults( VDS_thold_LS_01_chB, NUM_SITES );
//	groupgetresults( OCP_thold_LS_01_chB, NUM_SITES );
//
//	FOR_EACH_SITE( site )
//	{
//		VDS_thold_LS_01_chB[site].value = VDS_THOLD_LOW_AWG_Data[(int)VDS_thold_LS_01_chB[site].value];
//		OCP_thold_LS_01_chB[site].value = VDS_thold_LS_01_chB[site].value;
//	}
////
//// Run the 10 setting
////
//	tmMap.per_enable.b.pdsp_en = 0;				// Disable the PDSP
//	tmMap.per_enable.b.pwm_en = 0;				// Enable the PWM
//	tmMap.per_enable.b.i2c_en = 1;				// Keep I2C enabled
//	tmMap.per_enable.b.watchdog_en =1;			// keep Watchdog enabled
//	serial.write(tmMap.per_enable);
//	serial.run();
//
//	tmMap.vds_cfg.b.ocp_th_sel = 2;				// Set OCP threshold to 1.0V, 10 setting
//	serial.write(tmMap.vds_cfg);
//	serial.run();
//
//	tmMap.per_enable.b.pdsp_en = 0;				// Disable the PDSP
//	tmMap.per_enable.b.pwm_en = 1;				// Enable the PWM
//	tmMap.per_enable.b.i2c_en = 1;				// Keep I2C enabled
//	tmMap.per_enable.b.watchdog_en =1;			// keep Watchdog enabled
//	serial.write(tmMap.per_enable);
//	serial.run();
//
//	sp100set(SB_SPUB_GP, SP_FVAWG, 0.0, SP_30V, SP_100MA );
//
//	lwait(500);
//
//	mcurun( VDS_THOLD_SEQ, MCU_NODIGITAL );
//	
//	namearray( "vds_10_thold_l" , NAMEARRAY_QMS_DSP, QMSB_GP, 1 );
//	lwait(500);
//
//	dspwhereat( "vds_10_thold_l", 1, 200, 0.4 );
//	groupgetresults( VDS_thold_LS_10_chB, NUM_SITES );
//	groupgetresults( OCP_thold_LS_10_chB, NUM_SITES );
//
//	FOR_EACH_SITE( site )
//	{
//		VDS_thold_LS_10_chB[site].value = VDS_THOLD_LOW_AWG_Data[(int)VDS_thold_LS_10_chB[site].value];
//		OCP_thold_LS_10_chB[site].value = VDS_thold_LS_10_chB[site].value;
//	}
////
//// Run the 11 setting
////
//	tmMap.per_enable.b.pdsp_en = 0;				// Disable the PDSP
//	tmMap.per_enable.b.pwm_en = 0;				// Enable the PWM
//	tmMap.per_enable.b.i2c_en = 1;				// Keep I2C enabled
//	tmMap.per_enable.b.watchdog_en =1;			// keep Watchdog enabled
//	serial.write(tmMap.per_enable);
//	serial.run();
//
//	tmMap.vds_cfg.b.ocp_th_sel = 3;				// Set OCP threshold to 1.5V, 11 setting
//	serial.write(tmMap.vds_cfg);
//	serial.run();
//
//	tmMap.per_enable.b.pdsp_en = 0;				// Disable the PDSP
//	tmMap.per_enable.b.pwm_en = 1;				// Enable the PWM
//	tmMap.per_enable.b.i2c_en = 1;				// Keep I2C enabled
//	tmMap.per_enable.b.watchdog_en =1;			// keep Watchdog enabled
//	serial.write(tmMap.per_enable);
//	serial.run();
//
//	sp100set(SB_SPUB_GP, SP_FVAWG, 0.0, SP_30V, SP_100MA );
//
//	lwait(500);
//
//	mcurun( VDS_THOLD_SEQ, MCU_NODIGITAL );
//	
//	namearray( "vdsB_11_thold_l" , NAMEARRAY_QMS_DSP, QMSB_GP, 1 );
//	lwait(500);
//
//	dspwhereat( "vdsB_11_thold_l", 1, 200, 0.4 );
//	groupgetresults( VDS_thold_LS_11_chB, NUM_SITES );
//	groupgetresults( OCP_thold_LS_11_chB, NUM_SITES );
//
//	FOR_EACH_SITE( site )
//	{
//		VDS_thold_LS_11_chB[site].value = VDS_THOLD_LOW_AWG_Data[(int)VDS_thold_LS_11_chB[site].value];
//		OCP_thold_LS_11_chB[site].value = VDS_thold_LS_11_chB[site].value;
//	}
//// Cleanup
//	tmMap.per_enable.b.pdsp_en = 0;				// Disable the PDSP
//	tmMap.per_enable.b.pwm_en = 0;				// Enable the PWM
//	tmMap.per_enable.b.i2c_en = 1;				// Keep I2C enabled
//	tmMap.per_enable.b.watchdog_en =1;			// keep Watchdog enabled
//	serial.write(tmMap.per_enable);
//	serial.run();
//
//	mcuconnect( MCU_CHLOFF, "GROUP%d",  SB_SPUB_GP);
//	sp100adcmode( SB_SPUB_GP, SP_MV_OFF, SP_MI_OFF, 1 );
//
//// Log the results
//	///////uncomment to move logging back to here
//	//msLogResultAll( DSIndex++, VDS_thold_LS_00_chB, NUM_SITES);
//	//msLogResultAll( DSIndex++, VDS_thold_LS_01_chB, NUM_SITES);
//	//msLogResultAll( DSIndex++, VDS_thold_LS_10_chB, NUM_SITES);
//	//msLogResultAll( DSIndex++, VDS_thold_LS_11_chB, NUM_SITES);
//	//msLogResultAll( DSIndex+4, OCP_thold_LS_00_chB, NUM_SITES);
//	//msLogResultAll( DSIndex+5, OCP_thold_LS_01_chB, NUM_SITES);
//	//msLogResultAll( DSIndex+6, OCP_thold_LS_10_chB, NUM_SITES);
//	//msLogResultAll( DSIndex+7, OCP_thold_LS_11_chB, NUM_SITES);
//	//if fastBin()	return( msSiteStat( MS_ALL ) );
//
//
////	
////   __   _____  ___   _____ _        _    _      ___ _                       _    ___ 
////   \ \ / /   \/ __| |_   _| |_  ___| |__| |    / __| |_  __ _ _ _  _ _  ___| |  / __|
////    \ V /| |) \__ \   | | | ' \/ _ \ / _` |_  | (__| ' \/ _` | ' \| ' \/ -_) | | (__ 
////     \_/ |___/|___/   |_| |_||_\___/_\__,_( )  \___|_||_\__,_|_||_|_||_\___|_|  \___|
////                                          |/                                         
////
//	tmMap.vds_cfg.b.ocp_th_sel = 0;				// Set OCP threshold to 0.5V
//	serial.write(tmMap.vds_cfg);
//	serial.run();
//
//	tmMap.dft_dmux.b.dmux0_sel = 49;			// Mux out high side comparator C to nFLT
//	serial.write(tmMap.dft_dmux);
//	serial.run();
////
//// Set Sx to VBB
////
//	sp100set(SA_SPUA_GP, SP_FV, 0.0, SP_30V, SP_100MA );
//	sp100set(SB_SPUB_GP, SP_FV, 0.0, SP_30V, SP_100MA );
//	sp100set(SC_SPUC_GP, SP_FV, 0.0, SP_30V, SP_100MA );
//	lwait(2 MSEC);
////
//// Enable the PWM
////
//	tmMap.per_enable.b.pdsp_en = 0;			// Disable the PDSP
//	tmMap.per_enable.b.pwm_en = 1;			// Enable the PWM
//	tmMap.per_enable.b.i2c_en = 1;			// Keep I2C enabled
//	tmMap.per_enable.b.watchdog_en =1;		// Keep Watchdog enabled
//	serial.write(tmMap.per_enable);
//	serial.run();
////                                                                                 
//// Ramp down Sx to VBB-4V until the comparator trips. Record trip voltage.
////
//	sp100set(SC_SPUC_GP, SP_FVAWG, 0.0, SP_30V, SP_100MA );
//	sp100awgselect( SC_SPUC_GP, "VDS_THOLD_LOW_AWG", 1, 1, (sizeof(VDS_THOLD_LOW_AWG_Data)/sizeof(double)) , 0 );
//	sp100adcmode( SC_SPUC_GP, SP_MV_1X, SP_MI_OFF, 1 );
//
//	mcuconnect( MCU_CH0, "GROUP%d", SC_SPUC_GP);
//	lwait(500);
//
//	mcurun( VDS_THOLD_SEQ, MCU_NODIGITAL );
//	
//	namearray( "vdsC_00_thold_l" , NAMEARRAY_QMS_DSP, QMSB_GP, 1 );
//	lwait(500);
//
//	dspwhereat( "vdsC_00_thold_l", 1, 200, 0.4 );
//	groupgetresults( VDS_thold_LS_00_chC, NUM_SITES );
//	groupgetresults( OCP_thold_LS_00_chC, NUM_SITES );
//
//	FOR_EACH_SITE( site )
//	{
//		VDS_thold_LS_00_chC[site].value = VDS_THOLD_LOW_AWG_Data[(int)VDS_thold_LS_00_chC[site].value];
//		OCP_thold_LS_00_chC[site].value = VDS_thold_LS_00_chC[site].value;
//	}
////
//// Run the 01 setting
////
//	tmMap.per_enable.b.pdsp_en = 0;				// Disable the PDSP
//	tmMap.per_enable.b.pwm_en = 0;				// Enable the PWM
//	tmMap.per_enable.b.i2c_en = 1;				// Keep I2C enabled
//	tmMap.per_enable.b.watchdog_en =1;			// keep Watchdog enabled
//	serial.write(tmMap.per_enable);
//	serial.run();
//
//	tmMap.vds_cfg.b.ocp_th_sel = 1;				// Set OCP threshold to 0.75V, 01 setting
//	serial.write(tmMap.vds_cfg);
//	serial.run();
//
//	tmMap.per_enable.b.pdsp_en = 0;				// Disable the PDSP
//	tmMap.per_enable.b.pwm_en = 1;				// Enable the PWM
//	tmMap.per_enable.b.i2c_en = 1;				// Keep I2C enabled
//	tmMap.per_enable.b.watchdog_en =1;			// keep Watchdog enabled
//	serial.write(tmMap.per_enable);
//	serial.run();
//
//	sp100set(SC_SPUC_GP, SP_FVAWG, 0.0, SP_30V, SP_100MA );
//
//	lwait(500);
//
//	mcurun( VDS_THOLD_SEQ, MCU_NODIGITAL );
//	
//	namearray( "vdsC_01_thold_l" , NAMEARRAY_QMS_DSP, QMSB_GP, 1 );
//	lwait(500);
//
//	dspwhereat( "vdsC_01_thold_l", 1, 200, 0.4 );
//	groupgetresults( VDS_thold_LS_01_chC, NUM_SITES );
//	groupgetresults( OCP_thold_LS_01_chC, NUM_SITES );
//
//	FOR_EACH_SITE( site )
//	{
//		VDS_thold_LS_01_chC[site].value = VDS_THOLD_LOW_AWG_Data[(int)VDS_thold_LS_01_chC[site].value];
//		OCP_thold_LS_01_chC[site].value = VDS_thold_LS_01_chC[site].value;
//	}
////
//// Run the 10 setting
////
//	tmMap.per_enable.b.pdsp_en = 0;				// Disable the PDSP
//	tmMap.per_enable.b.pwm_en = 0;				// Enable the PWM
//	tmMap.per_enable.b.i2c_en = 1;				// Keep I2C enabled
//	tmMap.per_enable.b.watchdog_en =1;			// keep Watchdog enabled
//	serial.write(tmMap.per_enable);
//	serial.run();
//
//	tmMap.vds_cfg.b.ocp_th_sel = 2;				// Set OCP threshold to 1.0V, 10 setting
//	serial.write(tmMap.vds_cfg);
//	serial.run();
//
//	tmMap.per_enable.b.pdsp_en = 0;				// Disable the PDSP
//	tmMap.per_enable.b.pwm_en = 1;				// Enable the PWM
//	tmMap.per_enable.b.i2c_en = 1;				// Keep I2C enabled
//	tmMap.per_enable.b.watchdog_en =1;			// keep Watchdog enabled
//	serial.write(tmMap.per_enable);
//	serial.run();
//
//	sp100set(SC_SPUC_GP, SP_FVAWG, 0.0, SP_30V, SP_100MA );
//
//	lwait(500);
//
//	mcurun( VDS_THOLD_SEQ, MCU_NODIGITAL );
//	
//	namearray( "vdsC_10_thold_l" , NAMEARRAY_QMS_DSP, QMSB_GP, 1 );
//	lwait(500);
//
//	dspwhereat( "vdsC_10_thold_l", 1, 200, 0.4 );
//	groupgetresults( VDS_thold_LS_10_chC, NUM_SITES );
//	groupgetresults( OCP_thold_LS_10_chC, NUM_SITES );
//
//	FOR_EACH_SITE( site )
//	{
//		VDS_thold_LS_10_chC[site].value = VDS_THOLD_LOW_AWG_Data[(int)VDS_thold_LS_10_chC[site].value];
//		OCP_thold_LS_10_chC[site].value = VDS_thold_LS_10_chC[site].value;
//	}
////
//// Run the 11 setting
////
//	tmMap.per_enable.b.pdsp_en = 0;				// Disable the PDSP
//	tmMap.per_enable.b.pwm_en = 0;				// Enable the PWM
//	tmMap.per_enable.b.i2c_en = 1;				// Keep I2C enabled
//	tmMap.per_enable.b.watchdog_en =1;			// keep Watchdog enabled
//	serial.write(tmMap.per_enable);
//	serial.run();
//
//	tmMap.vds_cfg.b.ocp_th_sel = 3;				// Set OCP threshold to 1.5V, 11 setting
//	serial.write(tmMap.vds_cfg);
//	serial.run();
//
//	tmMap.per_enable.b.pdsp_en = 0;				// Disable the PDSP
//	tmMap.per_enable.b.pwm_en = 1;				// Enable the PWM
//	tmMap.per_enable.b.i2c_en = 1;				// Keep I2C enabled
//	tmMap.per_enable.b.watchdog_en =1;			// keep Watchdog enabled
//	serial.write(tmMap.per_enable);
//	serial.run();
//
//	sp100set(SC_SPUC_GP, SP_FVAWG, 0.0, SP_30V, SP_100MA );
//
//	lwait(500);
//
//	mcurun( VDS_THOLD_SEQ, MCU_NODIGITAL );
//	
//	namearray( "vdsC_11_thold_l" , NAMEARRAY_QMS_DSP, QMSB_GP, 1 );
//	lwait(500);
//
//	dspwhereat( "vdsC_11_thold_l", 1, 200, 0.4 );
//	groupgetresults( VDS_thold_LS_11_chC, NUM_SITES );
//	groupgetresults( OCP_thold_LS_11_chC, NUM_SITES );
//
//	FOR_EACH_SITE( site )
//	{
//		VDS_thold_LS_11_chC[site].value = VDS_THOLD_LOW_AWG_Data[(int)VDS_thold_LS_11_chC[site].value];
//		OCP_thold_LS_11_chC[site].value = VDS_thold_LS_11_chC[site].value;
//	}
//// Cleanup
//	tmMap.per_enable.b.pdsp_en = 0;				// Disable the PDSP
//	tmMap.per_enable.b.pwm_en = 0;				// Enable the PWM
//	tmMap.per_enable.b.i2c_en = 1;				// Keep I2C enabled
//	tmMap.per_enable.b.watchdog_en =1;			// keep Watchdog enabled
//	serial.write(tmMap.per_enable);
//	serial.run();
//// Cleanup
//	mcuconnect( MCU_CHLOFF, "GROUP%d",  SC_SPUC_GP);
//	mcuconnect( MCU_CHLOFF, "GROUP%d", QMSB_GP);
//	mcumode(MCU_CH0, MCU_CLK, 500, MCU_CLKA, MCU_TRIGNORMAL, 0.0 );
//	sp100adcmode( SC_SPUC_GP, SP_MV_OFF, SP_MI_OFF, 1 );
//	qmsadcmode( QMSB_GP, QMS_ADC_OFF );
//	qmsset(QMSB_GP, QMS_OFF, QMS_10KHZ );
//	cbitopen(nFLT_PIN22_to_NC_or_QMSB_K54);	// Disconnect QMS from nFLT
//
//	sp100set(SA_SPUA_GP, SP_OFF, 0.0, SP_30V, SP_100MA );
//	sp100set(SB_SPUB_GP, SP_OFF, 0.0, SP_30V, SP_100MA );
//	sp100set(SC_SPUC_GP, SP_OFF, 0.0, SP_30V, SP_100MA );
//
//	dpinforce( "PWM", "-", DIG_HI_1p8, DIG_LO );
//	dpinviset( "PWM", DPIN_OFF, DIG_HI_1p8, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on PWM (SCK) 
//	apu12set(VREF_APU7_GP, APU12_OFF, 0.0, APU12_3p6V, APU12_200MA, APU12_PIN_TO_VI );
//	apu12set(VIN_APU21_GP, APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
//	apu12set(VBIAS_APU16_GP, APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
//	sp100set(VBB_SPUD_GP, SP_OFF, 0.0, SP_100V, SP_100MA );
//	lwait(1 MSEC);
//
//	cbitopen(	ROSC_to_NC_or_24p9k_K59, 
//				VREF_to_NC_or_CAP_K8 );
//	gpropenm(	VBB_PIN11_SPUD_GPM12, 
//				VIN_PIN21_APU21_GPM26 );
//	gpropenk(	VBIAS_PIN16_APU16_GPK17, 
//				VREF_PIN7_APU7_GPK8 );
////
//// Disconnect SPUs from Sx
////
//	gpropenm(	SA_PIN0_SPUA_GPM1,
//				SB_PIN1_SPUB_GPM2,
//				SC_PIN2_SPUC_GPM3 );
//
//
//
//	//Channels A and B logging here just for debug
//	msLogResultAll( DSIndex++, VDS_thold_LS_00_chA, NUM_SITES);
//	msLogResultAll( DSIndex++, VDS_thold_LS_01_chA, NUM_SITES);
//	msLogResultAll( DSIndex++, VDS_thold_LS_10_chA, NUM_SITES);
//	msLogResultAll( DSIndex++, VDS_thold_LS_11_chA, NUM_SITES);
//	msLogResultAll( DSIndex++, OCP_thold_LS_00_chA, NUM_SITES);
//	msLogResultAll( DSIndex++, OCP_thold_LS_01_chA, NUM_SITES);
//	msLogResultAll( DSIndex++, OCP_thold_LS_10_chA, NUM_SITES);
//	msLogResultAll( DSIndex++, OCP_thold_LS_11_chA, NUM_SITES);
//	msLogResultAll( DSIndex++, VDS_thold_LS_00_chB, NUM_SITES);
//	msLogResultAll( DSIndex++, VDS_thold_LS_01_chB, NUM_SITES);
//	msLogResultAll( DSIndex++, VDS_thold_LS_10_chB, NUM_SITES);
//	msLogResultAll( DSIndex++, VDS_thold_LS_11_chB, NUM_SITES);
//	msLogResultAll( DSIndex++, OCP_thold_LS_00_chB, NUM_SITES);
//	msLogResultAll( DSIndex++, OCP_thold_LS_01_chB, NUM_SITES);
//	msLogResultAll( DSIndex++, OCP_thold_LS_10_chB, NUM_SITES);
//	msLogResultAll( DSIndex++, OCP_thold_LS_11_chB, NUM_SITES);
//
//
//
//
//
//// Log the results
//	msLogResultAll( DSIndex++, VDS_thold_LS_00_chC, NUM_SITES);
//	msLogResultAll( DSIndex++, VDS_thold_LS_01_chC, NUM_SITES);
//	msLogResultAll( DSIndex++, VDS_thold_LS_10_chC, NUM_SITES);
//	msLogResultAll( DSIndex++, VDS_thold_LS_11_chC, NUM_SITES);
//	msLogResultAll( DSIndex++, OCP_thold_LS_00_chC, NUM_SITES);
//	msLogResultAll( DSIndex++, OCP_thold_LS_01_chC, NUM_SITES);
//	msLogResultAll( DSIndex++, OCP_thold_LS_10_chC, NUM_SITES);
//	msLogResultAll( DSIndex++, OCP_thold_LS_11_chC, NUM_SITES);
//    if fastBin()	return( msSiteStat( MS_ALL ) );
//    
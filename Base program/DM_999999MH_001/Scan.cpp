#include	"includes.h"

enum ONOFF
{
	Disable = 0,
	Enable,
};

int STUCK_AT_SCAN(						int &DSIndex);
int DELAY_SCAN(							int &DSIndex);
int IDDQ_SCAN( ONOFF enable_or_disable, int &DSIndex);

// Pre vs Post Iddq testing
double			delta_SHOVE[IDDQ_MAX_MEASUREMENTS][NUM_SITES];


// Test Function: Scan
ETS_PRGFLOW_FUNC Scan( int DSIndex, LPCTSTR TestLabel )
{
	CPP_TT_LOGGING(1, 1, DSIndex); // CPP_TT_LOGGING(subtest_code, overall_code, ds_index) See funtion for notes on operation. 

	//////////////////////////////////////
    // Update test numbering information
    SetTestNumber( TestNmbr[DSIndex] );
    SetSubTestNumber( SubTestNmbr[DSIndex] );

	double			vbb = VBB_NOM;
	double			dig_lo = DIG_LO, 
					dig_hi = DIG_HI_3,
					MISO_comparator_thres = 1.4;
	int				site,
					dss_divider = (int)(MASTER_CLOCK_FREQ_50MHZ/(FREQ_50KHZ));
	
	test_block=SCAN_TESTS;
    
	gprclosek(	GPK7_Connect_SPU_to_VBB1 ); //connect SPU to VBB1
	cbitclose(	CBIT_7_GND_to_SENN_Need_to_close_CBIT_12_as_Well,
				CBIT_12_Disconnect_SENP_and_SENN_from_DPINs_and_connect_to_other_resources,
				CBIT_33_Connect_a_100Ohm_resistor_between_SENP_and_SENN,
				CBIT_19_Connect_NC0BUF_to_NC0_and_Disconnect_APU_and_Connect_QMS_to_nFLT_if_CBIT_16_is_on,	//Connect dpin to NC0
				CBIT_21_Connect_NC1Buffer_to_NC1_and_disconnect_APU );										//Connect dpin to NC1
				//CBIT_36_Connect_VBB1_to_22uF_Cap_Disconnect_VBB1_From_VBB2 );								//Connect 22uF cap to VBB
				//CBIT_49_Connect_VREF_and_VREG_to_GND );

	dpinforce( "PWM", "0", DIG_HI_3, DIG_LO ); 
	dpinviset( "PWM", DPIN_LOAD, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on PWM (SCK) 
	dpinforce( "GPBUF", "0", DIG_HI_3, DIG_LO );
	dpinviset( "GPBUF", DPIN_LOAD, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on GPBUF (SDS)
	dpinviset( "nFLT", DPIN_LOAD, 1.8, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on nFLT to match the 1.8V Push/Pull on NC0 and NC1

	//dpinlevel( "GPBUF",	NULL,	3, 0, 1.6, 0.5, MS_ALL  );

	//dpintimeset( "CS",		NULL,	NULL,	DPIN_TS_NORMAL,	DPIN_FORCE_Z, DPIN_TG_OFF,	DPIN_TG_OFF, DPIN_TG_OFF, DPIN_TG_OFF, MS_ALL ); // 
	//dpintimeset( "MOSI",	NULL,	NULL,	DPIN_TS_NORMAL,	DPIN_FORCE_Z, DPIN_TG_OFF,	DPIN_TG_OFF, DPIN_TG_OFF, DPIN_TG_OFF, MS_ALL ); // 
	//dpintimeset( "NC0",		NULL,	NULL,	DPIN_TS_NORMAL,	DPIN_FORCE_Z, DPIN_TG_OFF,	DPIN_TG_OFF, DPIN_TG_OFF, DPIN_TG_OFF, MS_ALL ); // 
	//dpintimeset( "NC1",		NULL,	NULL,	DPIN_TS_NORMAL,	DPIN_FORCE_Z, DPIN_TG_OFF,	DPIN_TG_OFF, DPIN_TG_OFF, DPIN_TG_OFF, MS_ALL ); // 
	//dpintimeset( "ROSC",	NULL,	NULL,	DPIN_TS_NORMAL,	DPIN_FORCE_Z, DPIN_TG_OFF,	DPIN_TG_OFF, DPIN_TG_OFF, DPIN_TG_OFF, MS_ALL ); // 
	//dpintimeset( "SENN",	NULL,	NULL,	DPIN_TS_NORMAL,	DPIN_FORCE_Z, DPIN_TG_OFF,	DPIN_TG_OFF, DPIN_TG_OFF, DPIN_TG_OFF, MS_ALL ); // 
	//dpintimeset( "SENP",	NULL,	NULL,	DPIN_TS_NORMAL,	DPIN_FORCE_Z, DPIN_TG_OFF,	DPIN_TG_OFF, DPIN_TG_OFF, DPIN_TG_OFF, MS_ALL ); // 
	//dpintimeset( "nFLT",	NULL,	NULL,	DPIN_TS_NORMAL,	DPIN_FORCE_Z, DPIN_TG_OFF,	DPIN_TG_OFF, DPIN_TG_OFF, DPIN_TG_OFF, MS_ALL ); // 


//Step 1, Power on the device
	sp100set( VBB1_SPU_GP, SP_FV, 12, SP_30V, SP_1A ); //typically power up VBB on the part to 12V 
	apu12set( VREF_APU0_GP , APU12_FV, 2.0, APU12_3p6V, APU12_200MA, APU12_PIN_TO_VI );
	apu12set( VREG_APU1_GP , APU12_FV, 5.0, APU12_10V, APU12_200MA, APU12_PIN_TO_VI );		//Added 12/9/2024 to reflect Jama requirements
	lwait( 25 MSEC); //Don't know why but on some testers, the device falls out of testmode if I don't have this included

	if(temperature == HOT)
		lwait(20 MSEC);

	//Step 2, Enter test mode
	serial.write(0x84, 0xFEED);
	serial.write(0x84, 0xDACE); 
	serial.run();
	lwait(10 MSEC);

	tmMap.ana_test0.b.vreg1p8d_zo = 1;		//set internal regulator to high impedance
	serial.write(tmMap.ana_test0);
	serial.run();
	lwait( 1 MSEC);


	serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
	serial.run();
	serial.dequeue(temp_read_result);
	lwait(1 MSEC);

	if(temp_read_result[0] != 2)
		lwait(1);
	//FOR_EACH_SITE(site)
	//while(temp_read_result[site] != 2)
	//{
	//	lwait(1 MSEC);
	//	//Step 2, Enter test mode
	//	serial.write(0x84, 0xFEED);
	//	serial.write(0x84, 0xDACE); 
	//	serial.run();
	//	lwait(10 MSEC);

	//	tmMap.ana_test0.b.vreg1p8d_zo = 1;		//set internal regulator to high impedance
	//	serial.write(tmMap.ana_test0);
	//	serial.run();

	//	serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
	//	serial.run();
	//	serial.dequeue(temp_read_result);
	//}

//Step 4, Disable IOs pull ups for MOSI, CS, and nFLT
	tmMap.pin_ctrl.b.mosi_pup_dis = 1;		//disable IO for MOSI
	tmMap.pin_ctrl.b.cs_pup_dis = 1;		//disable IO for CS
	tmMap.pin_ctrl.b.nflt_pup_dis = 1;		//disable IO for nFLT
	serial.write(tmMap.pin_ctrl);
	serial.run();
	lwait( 1 MSEC);

	//Make sure the device doesn't drop out of test mode after changing voltage
	serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
	serial.run();
	serial.dequeue(temp_read_result);

//Step 5, Configure the IOs in DFT mode (MOSI, ROSC, CS, NC0, NC1, NC2, SENx)
	tmMap.dft_ctrl0.b.mosi_dft_en = 1;		//DFT for MOSI
	tmMap.dft_ctrl0.b.rosc_dft_en = 1;		//DFT for ROSC
	tmMap.dft_ctrl0.b.cs_dft_en = 1;		//DFT for CS
	tmMap.dft_ctrl0.b.nc0_dft_en = 1;		//DFT for NC0
	tmMap.dft_ctrl0.b.nc1_dft_en = 1;		//DFT for NC1
	tmMap.dft_ctrl0.b.nc2_dft_en = 1;		//DFT for NC2
	tmMap.dft_ctrl0.b.nflt_dft_en = 1;		//DFT for nFLT
	tmMap.dft_ctrl0.b.pwm_dft_en = 0;		//DFT for PWM
	tmMap.dft_ctrl0.b.fg_dft_en = 0;		//DFT for FG
	tmMap.dft_ctrl0.b.senx_dft_en = 1;		//DFT for SENx
	serial.write(tmMap.dft_ctrl0);
	serial.run();
	lwait( 1 MSEC);

	//Read back the dft_ctrl10 register
	serial.read(tmMap.dft_ctrl0);
	serial.run();
	serial.dequeue(temp_read_result);

	//Make sure the device doesn't drop out of test mode after changing voltage
	serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
	serial.run();
	serial.dequeue(temp_read_result);

	if(0) //Change to use ROSC for the clock
	{
		tmMap.clkm_ctrl.b.app_clk_sel = 2;		//Set clock to ROSC instead of PLL
		serial.write(tmMap.clkm_ctrl);
		serial.run();		
	}

//Step 6, Enable DFT IP, write 2 pulses on MOSI, Read dft_ctrl0
	tmMap.dft_ctrl0.b.tc_en_req = 1;		//Generate structure test entering request
	serial.write(tmMap.dft_ctrl0);
	serial.run();
	lwait( 1 MSEC);

	dpinforce( "CS", "0", DIG_HI_1p8, DIG_LO );	//two pulses on MOSI pin while keeping CS tied low
	dpinforce( "MOSI", "0", DIG_HI_1p8, DIG_LO , MS_ALL );	// Was 1/0/1/0
	dpinforce( "MOSI", "1", DIG_HI_1p8, DIG_LO );
	dpinforce( "MOSI", "0", DIG_HI_1p8, DIG_LO );
	dpinforce( "MOSI", "1", DIG_HI_1p8, DIG_LO );

//Step 7, Verify that tc_en_req is still set to 1
	serial.read(tmMap.dft_ctrl0); //want to make sure AMUX_EN is set to 1 and ipd_tmux is set to 1
	serial.run();
	serial.dequeue(temp_read_result);

	FOR_EACH_SITE(site)
	{
		int tc_en_req	=	(temp_read_result[site] & 0x00000020) >> 5; //read the tc_en_req
	}

	//Make sure the device doesn't drop out of test mode after changing voltage
	serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
	serial.run();
	serial.dequeue(temp_read_result);

	if(temp_read_result[0] != 2)
		lwait( 3 MSEC );

//Step 8, Set the clock
	//Change dpin period from I2C setting to SCAN setting (I2C runs much slower)
	dss_divider = (int)(MASTER_CLOCK_FREQ_50MHZ/(FREQ_1MHZ)); //Set clock to run at 1MHz

	if(temperature == HOT)
		dss_divider = 50; //Set the clock to run at 1 Mhz

	dpinperiod( dss_divider );
	mcutimeout( 5000000 );	//set vec timeout to 2.5sec, allows for all vectors to run @ 1MHz without timeout
	
	//Can release SENN and SENP from GND because the pullups have been disabled
	cbitopen(	CBIT_7_GND_to_SENN_Need_to_close_CBIT_12_as_Well,
				CBIT_12_Disconnect_SENP_and_SENN_from_DPINs_and_connect_to_other_resources,
				CBIT_33_Connect_a_100Ohm_resistor_between_SENP_and_SENN);
	lwait(3 MSEC);

//Step 9 Run the patterns

	DELAY_SCAN(	DSIndex);
	STUCK_AT_SCAN( DSIndex);
	IDDQ_SCAN( Enable, DSIndex); //Doesn't seem to be working right now. Current is way higher than expected


//Cleanup

	cbitclose(	CBIT_7_GND_to_SENN_Need_to_close_CBIT_12_as_Well,
				CBIT_12_Disconnect_SENP_and_SENN_from_DPINs_and_connect_to_other_resources,
				CBIT_33_Connect_a_100Ohm_resistor_between_SENP_and_SENN);
	lwait(3 MSEC);


	apu12adcmode( VREF_APU0_GP, APU12_ADC_OFF, 1 );
	mcumode( MCU_CH0, MCU_CLK, 500, MCU_CLKA, MCU_TRIGNORMAL, 0.0 );

	dss_divider = (int)(MASTER_CLOCK_FREQ_50MHZ/(FREQ_50KHZ));
	dpinperiod( dss_divider );

	tmMap.ana_test0.b.vreg1p8d_zo = 0;		//set internal regulator to high impedance
	serial.write(tmMap.ana_test0);
	serial.run();
	lwait( 1 MSEC);

	tmMap.pin_ctrl.b.mosi_pup_dis = 0;		//disable IO for MOSI
	tmMap.pin_ctrl.b.cs_pup_dis = 0;		//disable IO for CS
	tmMap.pin_ctrl.b.nflt_pup_dis = 0;		//disable IO for nFLT
	serial.write(tmMap.pin_ctrl);
	serial.run();
	lwait( 1 MSEC);

	tmMap.dft_ctrl0.b.mosi_dft_en = 0;		//DFT for MOSI
	tmMap.dft_ctrl0.b.rosc_dft_en = 0;		//DFT for ROSC
	tmMap.dft_ctrl0.b.cs_dft_en = 0;		//DFT for CS
	tmMap.dft_ctrl0.b.nc0_dft_en = 0;		//DFT for NC0
	tmMap.dft_ctrl0.b.nc1_dft_en = 0;		//DFT for NC1
	tmMap.dft_ctrl0.b.nc2_dft_en = 0;		//DFT for NC2
	tmMap.dft_ctrl0.b.nflt_dft_en = 0;		//DFT for nFLT
	tmMap.dft_ctrl0.b.pwm_dft_en = 0;		//DFT for PWM
	tmMap.dft_ctrl0.b.fg_dft_en = 0;		//DFT for FG
	tmMap.dft_ctrl0.b.senx_dft_en = 0;		//DFT for SENx
	serial.write(tmMap.dft_ctrl0);
	serial.run();
	lwait( 1 MSEC);


	apu12set( VREF_APU0_GP , APU12_OFF, 0, APU12_3p6V, APU12_200MA, APU12_PIN_TO_VI );
	apu12set( VREG_APU1_GP , APU12_OFF, 0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );		//Added 12/9/2024 to reflect Jama requirements
	lwait( 2 MSEC);

	sp100set(VBB1_SPU_GP, SP_FV, 0, SP_30V, SP_100MA ); //typically power up VBB on the part to 12V 
	//apu12set(VREF_APU0_GP , APU12_FV, 0, APU12_3p6V, APU12_200MA, APU12_PIN_TO_VI );
	//apu12set( VREG_APU1_GP , APU12_FV, 0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );		//Added 12/9/2024 to reflect Jama requirements
	lwait(2 MSEC);

	sp100set( VBB1_SPU_GP, SP_OFF, 0, SP_30V, SP_100MA ); //typically power up VBB on the part to 12V 


	cbitopen(	CBIT_7_GND_to_SENN_Need_to_close_CBIT_12_as_Well,
				CBIT_12_Disconnect_SENP_and_SENN_from_DPINs_and_connect_to_other_resources,

				CBIT_19_Connect_NC0BUF_to_NC0_and_Disconnect_APU_and_Connect_QMS_to_nFLT_if_CBIT_16_is_on,	//Disconnect dpin from NC0		
				CBIT_21_Connect_NC1Buffer_to_NC1_and_disconnect_APU,										//Disconnect dpin from NC1
				CBIT_33_Connect_a_100Ohm_resistor_between_SENP_and_SENN,
				//CBIT_36_Connect_VBB1_to_22uF_Cap_Disconnect_VBB1_From_VBB2,								//Connect 22uF cap to VBB
				CBIT_49_Connect_VREF_and_VREG_to_GND );

	gpropenk(	GPK7_Connect_SPU_to_VBB1 ); //connect SPU to VBB1
	lwait(3 MSEC);

	FOR_EACH_SITE(site)
	{
		dpinforce( "MOSI", "-", DIG_HI_1p8, DIG_LO, site );
		dpinviset( "MOSI", DPIN_OFF, DIG_HI_1p8, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, site );	//Pullup on PWM (SCK) 
		dpinforce( "CS", "-", DIG_HI_1p8, DIG_LO, site );
		dpinviset( "CS", DPIN_OFF, DIG_HI_1p8, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, site );	//Pullup on PWM (SCK) 
		dpinforce( "PWM", "-", DIG_HI_1p8, DIG_LO, site );
		dpinviset( "PWM", DPIN_OFF, DIG_HI_1p8, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, site );	//Pullup on PWM (SCK) 
		dpinforce( "GPBUF", "-", DIG_HI_3, DIG_LO );
		dpinviset( "GPBUF", DPIN_OFF, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, site );	//Pullup on GPBUF (SDS)
		dpinforce( "NC0", "-", DIG_HI_3, DIG_LO );
		dpinviset( "NC0", DPIN_OFF, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, site );	//Pullup on NC0 (SDS)
		dpinforce( "NC1", "-", DIG_HI_1p8, DIG_LO, site );
		dpinviset( "NC1", DPIN_OFF, DIG_HI_1p8, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, site );	//Pullup on PWM (SCK) 
		dpinforce( "ROSC", "-", DIG_HI_3, DIG_LO );
		dpinviset( "ROSC", DPIN_OFF, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, site );	//Pullup on GPBUF (SDS)
		dpinforce( "SENN", "-", DIG_HI_3, DIG_LO );
		dpinviset( "SENN", DPIN_OFF, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, site );	//Pullup on NC0 (SDS)
		dpinforce( "SENP", "-", DIG_HI_3, DIG_LO );
		dpinviset( "SENP", DPIN_OFF, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, site );	//Pullup on NC0 (SDS)
		dpinforce( "nFLT", "-", DIG_HI_3, DIG_LO );
		dpinviset( "nFLT", DPIN_OFF, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, site );	//Pullup on NC0 (SDS)
	}

	CPP_TT_LOGGING(1, 0, DSIndex); // CPP_TT_LOGGING(subtest_code, overall_code, ds_index) See funtion for notes on operation.

	return( msSiteStat( MS_ALL ) ); // Return w/status

}

int STUCK_AT_SCAN( int &DSIndex)
{
	int				num_fails[]={0,0,0,0}, 
					num_fails_SO0[]={0,0,0,0},
					num_fails_SO1[]={0,0,0,0},
					num_fails_SO2[]={0,0,0,0},
					site;

	char			data_name[75];
	DPIN_FAILSTR	FailData_SO0[NUM_SITES][5],
					FailData_SO1[NUM_SITES][5],
					FailData_SO2[NUM_SITES][5];

	if( dsc == AA )
	{
		mcurun( MCU_NOANALOG, "SCAN_Stuck_At" ); //Static_AA
	}
	if( dsc == AB )
	{
		mcurun( MCU_NOANALOG, "SCAN_Stuck_At_AB" ); //Static_AB
	}
	if( dsc == AD || dsc == AC )
	{
		mcurun( MCU_NOANALOG, "SCAN_Stuck_At_AD" ); //Static_AD
	}
	if( dsc == BA )
	{
		mcurun( MCU_NOANALOG, "SCAN_Stuck_At_BA" ); //Static_BA
	}

	FOR_EACH_SITE( site )
	{
		//if( 0 ) //plot scan failures
		//{
		//	DPIN_FAILSTR_EX	*Scan_FAIL_SO0 = new DPIN_FAILSTR_EX[0x2000];	//Allocate space dynamically to ensure there is enough memory!
		//	DPIN_FAILSTR_EX	*Scan_FAIL_SO1 = new DPIN_FAILSTR_EX[0x2000];	//Allocate space dynamically to ensure there is enough memory!
		//	DPIN_FAILSTR_EX	*Scan_FAIL_SO2 = new DPIN_FAILSTR_EX[0x2000];	//Allocate space dynamically to ensure there is enough memory!
		//																	//0x2000 is 8192, or 8K, which is the fail vector depth
		//	num_fails_SO0 = dpingetfaildataex( "nFLT",	Scan_FAIL_SO0, 0x2000, site );	
		//	num_fails_SO1 = dpingetfaildataex( "NC0",	Scan_FAIL_SO1, 0x2000, site );	
		//	num_fails_SO2 = dpingetfaildataex( "NC1",	Scan_FAIL_SO2, 0x2000, site );

		//	if(( num_fails_SO0 > 0 ) || ( num_fails_SO1 > 0 ) || ( num_fails_SO2 > 0 ))
		//	{
		//		if( temperature == HOT )
		//			sprintf( data_name, "%s_%s", "Stuck_At", "Hot" );
		//		else if( temperature == COLD )
		//			sprintf( data_name, "%s_%s", "Stuck_At", "Cold" );
		//		else
		//			sprintf( data_name, "%s_%s", "Stuck_At", "Room" );

		//		//RLEV TODO: update this function to work with multiple Scan out pins.  Right now log to 3 different logs for each chain
		//		CreateVectorFailLog( Scan_FAIL_SO0, num_fails, data_name, "nFLT",	"999999", 0 );	
		//		CreateVectorFailLog( Scan_FAIL_SO1, num_fails, data_name, "NC0",	"999999", 0 );	
		//		CreateVectorFailLog( Scan_FAIL_SO2, num_fails, data_name, "NC1",	"999999", 0 );	
		//	}
		//}

		num_fails[site] += dpingetfaildata( "nFLT",	FailData_SO0[site], 5, site );
		num_fails[site] += dpingetfaildata( "NC0",	FailData_SO1[site], 5, site );
		num_fails[site] += dpingetfaildata( "NC1",	FailData_SO2[site], 5, site );

		//if(num_fails > 0)
		//{
		//	int	dss_divider = (int)(MASTER_CLOCK_FREQ_50MHZ/(FREQ_50KHZ));
		//	dpinperiod( dss_divider );

		//	sp100set(VBB1_SPU_GP, SP_FV, 0, SP_30V, SP_100MA ); //turn part off
		//	lwait(2 MSEC);
		//	sp100set(VBB1_SPU_GP, SP_FV, 12, SP_30V, SP_100MA ); //typically power up VBB on the part to 12V 
		//	lwait(25 MSEC);

		//	//Step 2, Enter test mode
		//	serial.write(0x84, 0xFEED);
		//	serial.write(0x84, 0xDACE); 
		//	serial.run();
		//	lwait(1 MSEC);

		//	//Make sure the device doesn't drop out of test mode after changing voltage
		//	serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
		//	serial.run();
		//	serial.dequeue(temp_read_result);

		//	//cbitopen(	CBIT_17_Connect_25K_Resistor_to_1ROSC,						//connect 25K resistor to ROSC
		//	//			CBIT_33_Connect_a_100Ohm_resistor_between_SENP_and_SENN );	//short SENN to SENP

		//	//	apu12set( VREF_APU0_GP , APU12_FV, 2.0, APU12_3p6V, APU12_200MA, APU12_PIN_TO_VI );
		//	//	lwait(5 MSEC);
		//	//Step 3, Force external VREF to 1.9V and set internal regulator to high impedance

		//	tmMap.ana_test0.b.vreg1p8d_zo = 1;		//set internal regulator to high impedance
		//	serial.write(tmMap.ana_test0);
		//	serial.run();
		//	lwait( 1 MSEC);

		//	serial.read(tmMap.ana_test0); 
		//	serial.run();
		//	serial.dequeue(temp_read_result);

		//	serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
		//	serial.run();
		//	serial.dequeue(temp_read_result);

		//	//Step 4, Disable IOs pull ups for MOSI, CS, and nFLT
		//	tmMap.pin_ctrl.b.mosi_pup_dis = 1;		//disable IO for MOSI
		//	tmMap.pin_ctrl.b.cs_pup_dis = 1;		//disable IO for CS
		//	tmMap.pin_ctrl.b.nflt_pup_dis = 1;		//disable IO for nFLT
		//	serial.write(tmMap.pin_ctrl);
		//	serial.run();
		//	lwait( 1 MSEC);

		//	//Make sure the device doesn't drop out of test mode after changing voltage
		//	serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
		//	serial.run();
		//	serial.dequeue(temp_read_result);

		//	//Step 5, Configure the IOs in DFT mode (MOSI, ROSC, CS, NC0, NC1, NC2, SENx)
		//	tmMap.dft_ctrl0.b.mosi_dft_en = 1;		//DFT for MOSI
		//	tmMap.dft_ctrl0.b.rosc_dft_en = 1;		//DFT for ROSC
		//	tmMap.dft_ctrl0.b.cs_dft_en = 1;		//DFT for CS
		//	tmMap.dft_ctrl0.b.nc0_dft_en = 1;		//DFT for NC0
		//	tmMap.dft_ctrl0.b.nc1_dft_en = 1;		//DFT for NC1
		//	tmMap.dft_ctrl0.b.nc2_dft_en = 1;		//DFT for NC2
		//	tmMap.dft_ctrl0.b.nflt_dft_en = 1;		//DFT for nFLT
		//	tmMap.dft_ctrl0.b.pwm_dft_en = 0;		//DFT for PWM
		//	tmMap.dft_ctrl0.b.fg_dft_en = 0;		//DFT for FG
		//	tmMap.dft_ctrl0.b.senx_dft_en = 1;		//DFT for SENx
		//	serial.write(tmMap.dft_ctrl0);
		//	serial.run();
		//	lwait( 1 MSEC);

		//	//Read back the dft_ctrl10 register
		//	serial.read(tmMap.dft_ctrl0);
		//	serial.run();
		//	serial.dequeue(temp_read_result);

		//	//Make sure the device doesn't drop out of test mode after changing voltage
		//	serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
		//	serial.run();
		//	serial.dequeue(temp_read_result);

		//	//Step 6, Enable DFT IP, write 2 pulses on MOSI, Read dft_ctrl0
		//	tmMap.dft_ctrl0.b.tc_en_req = 1;		//Generate structure test entering request
		//	serial.write(tmMap.dft_ctrl0);
		//	serial.run();
		//	lwait( 1 MSEC);

		//	dpinforce( "CS", "0", DIG_HI_1p8, DIG_LO );	//two pulses on MOSI pin while keeping CS tied low
		//	dpinforce( "MOSI", "0", DIG_HI_1p8, DIG_LO );	// Was 1/0/1/0
		//	dpinforce( "MOSI", "1", DIG_HI_1p8, DIG_LO );
		//	dpinforce( "MOSI", "0", DIG_HI_1p8, DIG_LO );
		//	dpinforce( "MOSI", "1", DIG_HI_1p8, DIG_LO );

		//	//Make sure the device doesn't drop out of test mode after changing voltage
		//	serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
		//	serial.run();
		//	serial.dequeue(temp_read_result);

		//	//Step 8, Set the clock
		//	//Change dpin period from I2C setting to SCAN setting (I2C runs much slower)
		//	dss_divider = (int)(MASTER_CLOCK_FREQ_50MHZ/(FREQ_1MHZ)); //Set clock to run at 1MHz

		//	if(temperature == HOT)
		//		dss_divider = 50; //Set the clock to run at 1 Mhz

		//	dpinperiod( dss_divider );
		//	mcutimeout( 5000000 );	//set vec timeout to 2.5sec, allows for all vectors to run @ 1MHz without timeout

		//	num_fails = 0;
		//	if(dsc == AA)
		//	{
		//		mcurun( MCU_NOANALOG, "SCAN_Stuck_At" ); //Static AA
		//	}
		//	if(dsc == AB)
		//	{
		//		mcurun( MCU_NOANALOG, "SCAN_Stuck_At_AB" ); //Static AB
		//	}
		//	if( dsc == AD || dsc == AC )
		//	{
		//		mcurun( MCU_NOANALOG, "SCAN_Stuck_At_AD" ); //Static AD
		//	}

		//	num_fails += dpingetfaildata( "nFLT",	FailData_SO0, 5, site );
		//	num_fails += dpingetfaildata( "NC0",	FailData_SO1, 5, site );
		//	num_fails += dpingetfaildata( "NC1",	FailData_SO2, 5, site );

		//}


		// Scan Stuck At fail count(limited to 5 fails per chain) 
		FOR_EACH_SITE( site )
		{
			msLogResult(site, DSIndex, num_fails[site]);
		}
	}

	DSIndex++;
	SetSubTestNumber( SubTestNmbr[DSIndex] );	

	return SUCCESS;
}
int DELAY_SCAN(	int &DSIndex)
{
	int				num_fails, 
					num_fails_SO0,
					num_fails_SO1,
					num_fails_SO2,
					site;

	char			data_name[75];
	DPIN_FAILSTR	FailData_SO0[5],
					FailData_SO1[5],
					FailData_SO2[5];

	if( dsc == AA )
	{
		mcurun( MCU_NOANALOG, "SCAN_Delay" ); //Dynamic_AA
	}
	if( dsc == AB )
	{
		mcurun( MCU_NOANALOG, "SCAN_Delay_AB" ); //Dynamic_AB
	}
	if( dsc == AD || dsc == AC )
	{
		mcurun( MCU_NOANALOG, "SCAN_Delay_AD" ); //Dynamic_AD
	}
	if( dsc == BA )
	{
		mcurun( MCU_NOANALOG, "SCAN_Delay_BA" ); //Dynamic_BA
	}

	FOR_EACH_SITE( site )
	{
		num_fails = 0;

		if( 0 ) //plot scan fail
		{
			DPIN_FAILSTR_EX	*Scan_FAIL_SO0 = new DPIN_FAILSTR_EX[0x2000];	//Allocate space dynamically to ensure there is enough memory!
			DPIN_FAILSTR_EX	*Scan_FAIL_SO1 = new DPIN_FAILSTR_EX[0x2000];	//Allocate space dynamically to ensure there is enough memory!
			DPIN_FAILSTR_EX	*Scan_FAIL_SO2 = new DPIN_FAILSTR_EX[0x2000];	//Allocate space dynamically to ensure there is enough memory!
																			//0x2000 is 8192, or 8K, which is the fail vector depth
			num_fails_SO0 = dpingetfaildataex( "nFLT",	Scan_FAIL_SO0, 0x2000, site );	
			num_fails_SO1 = dpingetfaildataex( "NC0",	Scan_FAIL_SO1, 0x2000, site );	
			num_fails_SO2 = dpingetfaildataex( "NC1",	Scan_FAIL_SO2, 0x2000, site );

			if(( num_fails_SO0 > 0 ) || ( num_fails_SO1 > 0 ) || ( num_fails_SO2 > 0 ))
			{
				if( temperature == HOT )
					sprintf( data_name, "%s_%s", "Stuck_At", "Hot" );
				else if( temperature == COLD )
					sprintf( data_name, "%s_%s", "Stuck_At", "Cold" );
				else
					sprintf( data_name, "%s_%s", "Stuck_At", "Room" );

				//RLEV TODO: update this function to work with multiple Scan out pins.  Right now log to 3 different logs for each chain
				CreateVectorFailLog( Scan_FAIL_SO0, num_fails, data_name, "nFLT",	"999999", 0 );	
				CreateVectorFailLog( Scan_FAIL_SO1, num_fails, data_name, "NC0",	"999999", 0 );	
				CreateVectorFailLog( Scan_FAIL_SO2, num_fails, data_name, "NC1",	"999999", 0 );	
			}
		}
		num_fails += dpingetfaildata( "nFLT",	FailData_SO0, 5, site );
		num_fails += dpingetfaildata( "NC0",	FailData_SO1, 5, site );
		num_fails += dpingetfaildata( "NC1",	FailData_SO2, 5, site );

		// Scan Stuck At fail count(limited to 5 fails per chain) 
		SetSubTestNumber( SubTestNmbr[DSIndex] );
		msLogResult( site, DSIndex, (double)num_fails );
	}
	DSIndex++;
	SetSubTestNumber( SubTestNmbr[DSIndex] );	

	if( dsc == BA )
	{
		cbitclose(	CBIT_7_GND_to_SENN_Need_to_close_CBIT_12_as_Well,
					CBIT_12_Disconnect_SENP_and_SENN_from_DPINs_and_connect_to_other_resources,
					CBIT_33_Connect_a_100Ohm_resistor_between_SENP_and_SENN);
		lwait(3 MSEC);

		mcurun( MCU_NOANALOG, "SCAN_RESET" ); //Reset device

		lwait(3 MSEC);

		int dss_divider = (int)(MASTER_CLOCK_FREQ_50MHZ/(FREQ_50KHZ));
		dpinperiod( dss_divider );

		dpinforce( "PWM", "0", DIG_HI_3, DIG_LO ); 
		dpinviset( "PWM", DPIN_LOAD, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on PWM (SCK) 
		dpinforce( "GPBUF", "0", DIG_HI_3, DIG_LO );
		dpinviset( "GPBUF", DPIN_LOAD, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on GPBUF (SDS)
		dpinviset( "nFLT", DPIN_LOAD, 1.8, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on nFLT to match the 1.8V Push/Pull on NC0 and NC1

		lwait(10 MSEC);

		serial.write(0x84, 0xFEED);
		serial.write(0x84, 0xDACE); 
		serial.run();
		lwait(1 MSEC);

		serial.write(0x84, 0xFEED);
		serial.write(0x84, 0xDACE); 
		serial.run();
		lwait(50 MSEC);

		serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
		serial.run();
		serial.dequeue(temp_read_result);

	//Step 3, Force external VREF to 1.9V and set internal regulator to high impedance
		tmMap.ana_test0.b.vreg1p8d_zo = 1;		//set internal regulator to high impedance
		serial.write(tmMap.ana_test0);
		serial.run();
		lwait( 1 MSEC);

		serial.read(tmMap.ana_test0); 
		serial.run();
		serial.dequeue(temp_read_result);

		serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
		serial.run();
		serial.dequeue(temp_read_result);

	//Step 4, Disable IOs pull ups for MOSI, CS, and nFLT
		tmMap.pin_ctrl.b.mosi_pup_dis = 1;		//disable IO for MOSI
		tmMap.pin_ctrl.b.cs_pup_dis = 1;		//disable IO for CS
		tmMap.pin_ctrl.b.nflt_pup_dis = 1;		//disable IO for nFLT
		serial.write(tmMap.pin_ctrl);
		serial.run();
		lwait( 1 MSEC);

		//Make sure the device doesn't drop out of test mode after changing voltage
		serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
		serial.run();
		serial.dequeue(temp_read_result);

	//Step 5, Configure the IOs in DFT mode (MOSI, ROSC, CS, NC0, NC1, NC2, SENx)
		tmMap.dft_ctrl0.b.mosi_dft_en = 1;		//DFT for MOSI
		tmMap.dft_ctrl0.b.rosc_dft_en = 1;		//DFT for ROSC
		tmMap.dft_ctrl0.b.cs_dft_en = 1;		//DFT for CS
		tmMap.dft_ctrl0.b.nc0_dft_en = 1;		//DFT for NC0
		tmMap.dft_ctrl0.b.nc1_dft_en = 1;		//DFT for NC1
		tmMap.dft_ctrl0.b.nc2_dft_en = 1;		//DFT for NC2
		tmMap.dft_ctrl0.b.nflt_dft_en = 1;		//DFT for nFLT
		tmMap.dft_ctrl0.b.pwm_dft_en = 0;		//DFT for PWM
		tmMap.dft_ctrl0.b.fg_dft_en = 0;		//DFT for FG
		tmMap.dft_ctrl0.b.senx_dft_en = 1;		//DFT for SENx
		serial.write(tmMap.dft_ctrl0);
		serial.run();
		lwait( 1 MSEC);

		//Read back the dft_ctrl10 register
		serial.read(tmMap.dft_ctrl0);
		serial.run();
		serial.dequeue(temp_read_result);

		//Make sure the device doesn't drop out of test mode after changing voltage
		serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
		serial.run();
		serial.dequeue(temp_read_result);

		if(0) //Change to use ROSC for the clock
		{
			tmMap.clkm_ctrl.b.app_clk_sel = 2;		//Set clock to ROSC instead of PLL
			serial.write(tmMap.clkm_ctrl);
			serial.run();		
		}

	//Step 6, Enable DFT IP, write 2 pulses on MOSI, Read dft_ctrl0
		tmMap.dft_ctrl0.b.tc_en_req = 1;		//Generate structure test entering request
		serial.write(tmMap.dft_ctrl0);
		serial.run();
		lwait( 1 MSEC);

		dpinforce( "CS", "0", DIG_HI_1p8, DIG_LO );	//two pulses on MOSI pin while keeping CS tied low
		dpinforce( "MOSI", "0", DIG_HI_1p8, DIG_LO );	// Was 1/0/1/0
		dpinforce( "MOSI", "1", DIG_HI_1p8, DIG_LO );
		dpinforce( "MOSI", "0", DIG_HI_1p8, DIG_LO );
		dpinforce( "MOSI", "1", DIG_HI_1p8, DIG_LO );

	//Step 7, Verify that tc_en_req is still set to 1
		serial.read(tmMap.dft_ctrl0); //want to make sure AMUX_EN is set to 1 and ipd_tmux is set to 1
		serial.run();
		serial.dequeue(temp_read_result);

		FOR_EACH_SITE(site)
		{
			int tc_en_req	=	(temp_read_result[site] & 0x00000020) >> 5; //read the tc_en_req
		}

		//Make sure the device doesn't drop out of test mode after changing voltage
		serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
		serial.run();
		serial.dequeue(temp_read_result);

	//Step 8, Set the clock
		//Change dpin period from I2C setting to SCAN setting (I2C runs much slower)
		dss_divider = (int)(MASTER_CLOCK_FREQ_50MHZ/(FREQ_1MHZ)); //Set clock to run at 1MHz

		if(temperature == HOT)
			dss_divider = 50; //Set the clock to run at 1 Mhz

		dpinperiod( dss_divider );
		mcutimeout( 5000000 );	//set vec timeout to 2.5sec, allows for all vectors to run @ 1MHz without timeout

		//Can release SENN and SENP from GND because the pullups have been disabled
		cbitopen(	CBIT_7_GND_to_SENN_Need_to_close_CBIT_12_as_Well,
					CBIT_12_Disconnect_SENP_and_SENN_from_DPINs_and_connect_to_other_resources,
					CBIT_33_Connect_a_100Ohm_resistor_between_SENP_and_SENN);
		lwait(3 MSEC);

	}

	return SUCCESS;
}
int IDDQ_SCAN( ONOFF enable_or_disable, int &DSIndex)
{
	RESULTS_STR		I_VREF[NUM_SITES],
					VREF_Shove_2p4V[NUM_SITES],
					Shove_Average_Pre[NUM_SITES],
					Reading_Pre_Shove[36][NUM_SITES],
					Reading_Pre_Shove_AB[173][NUM_SITES],
					Reading_Pre_Shove_AD[173][NUM_SITES],
					Reading_IDDQ_001[1][NUM_SITES],
					Reading_IDDQ_101[1485][NUM_SITES],
					Reading_IDDQ_101_Check[1485],
					Reading_IDDQ_110[1485][NUM_SITES],
					Reading_IDDQ_110_Check[1485],
					Reading_IDDQ_111[1485][NUM_SITES],
					Reading_IDDQ_111_Check[1485],
					Shove_Average_Post[NUM_SITES],
					Reading_Post_Shove[36][NUM_SITES],
					Reading_Post_Shove_AB[173][NUM_SITES],
					//Reading_Post_Shove_AD[173][NUM_SITES],
					Delta_IDDQ[NUM_SITES];

	int				num_fails[NUM_SITES], 
					//num_fails_SO0,
					//num_fails_SO1,
					//num_fails_SO2,
					site,
					start,
					stop;

	//char			data_name[75];
	DPIN_FAILSTR	FailData_SO0[5],
					FailData_SO1[5],
					FailData_SO2[5];

	if( enable_or_disable == Enable)
	{
		if(0)//Check the 
		{
			apu12set(VREF_APU0_GP , APU12_OFF, 0, APU12_3p6V, APU12_200MA, APU12_PIN_TO_VI );

			FOR_EACH_SITE( site )
			{
				//Turn off everything
				dpinforce( "PWM", "-", DIG_HI_1p8, DIG_LO, site );
				dpinviset( "PWM", DPIN_OFF, DIG_HI_1p8, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, site );	//Pullup on PWM (SCK) 
				dpinforce( "GPBUF", "-", DIG_HI_3, DIG_LO, site );
				dpinviset( "GPBUF", DPIN_OFF, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on GPBUF (SDS)
				dpinforce( "MOSI", "-", DIG_HI_3, DIG_LO, site );
				dpinviset( "MOSI", DPIN_OFF, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on MOSI (SDS)
				dpinforce( "NC0", "-", 1.8, DIG_LO, site );
				dpinviset( "NC0", DPIN_OFF, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on NC0 (SDS)
				dpinforce( "NC1", "-", DIG_HI_3, DIG_LO, site );
				dpinviset( "NC1", DPIN_OFF, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on NC1 (SDS)
				dpinforce( "ROSC", "-", DIG_HI_3, DIG_LO, site );
				dpinviset( "ROSC", DPIN_OFF, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on ROSC (SDS)
				dpinforce( "SENN", "-", DIG_HI_3, DIG_LO, site );
				dpinviset( "SENN", DPIN_OFF, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on SENN (SDS)
				dpinforce( "SENP", "-", DIG_HI_3, DIG_LO, site );
				dpinviset( "SENP", DPIN_OFF, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on SENP (SDS)
				dpinforce( "nFLT", "-", DIG_HI_3, DIG_LO, site );
				dpinviset( "nFLT", DPIN_OFF, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on nFLT (SDS)
				dpinforce( "CS", "-", DIG_HI_3, DIG_LO, site );
				dpinviset( "CS", DPIN_OFF, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on CS (SDS)
				dpinviset( "nFLT", DPIN_OFF, 1.8, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on nFLT to match the 1.8V Push/Pull on NC0 and NC1
			}

			sp100set(VBB1_SPU_GP, SP_FV, 0, SP_30V, SP_100MA ); //Power Down 
			lwait( 3 MSEC );
			sp100set( VBB1_SPU_GP, SP_FV, 12, SP_30V, SP_1A ); //typically power up VBB on the part to 12V 

			//Measure IBB

			apu12set(VREF_APU0_GP , APU12_FV, 2, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );	// Was 200mA

			//Measure IBB again

			dpinperiod( 1000 );

			dpinforce( "PWM", "0", DIG_HI_3, DIG_LO ); 
			dpinviset( "PWM", DPIN_LOAD, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on PWM (SCK) 
			dpinforce( "GPBUF", "0", DIG_HI_3, DIG_LO );
			dpinviset( "GPBUF", DPIN_LOAD, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on GPBUF (SDS)
			lwait( 3 MSEC );

			serial.write(0x84, 0xFEED);
			serial.write(0x84, 0xDACE); 
			serial.run();
			lwait(1 MSEC);

			serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
			serial.run();
			serial.dequeue(temp_read_result);

			//measure IBB

			dpinperiod( 50 ); //Return clock back to the required speed.
		}
		apu12set( VREF_APU0_GP , APU12_FV, 1.9, APU12_3p6V, APU12_200MA, APU12_PIN_TO_VI );
		lwait(2 MSEC);
		apu12mi( VREF_APU0_GP, APU12_MI_1X, 400, 13.0 );
		groupgetresults(I_VREF, NUM_SITES);	//Current through VREF before running IDDQ
		msScaleDataAll(-1000, I_VREF, NUM_SITES);								// Convert to uA

		msLogResultAll( DSIndex++, I_VREF, NUM_SITES);							//Log results
		mcuconnect( MCU_CH0, "GROUP%d", VREF_APU0_GP);

	//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	// Perform PreShove IDDQ
		mcuconnect( MCU_CH0, "GROUP%d", VREF_APU0_GP);
		apu12adcmode( VREF_APU0_GP, APU12_MI_1X, 1 );
		mcumode( MCU_CH0, MCU_CLK, 2, MCU_CLKPSQ0, MCU_TRIGNORMAL, 0.0 );
		//mcurun( MCU_NOANALOG, "SCAN_Iddq_NEW" );

		if(0)
		{
			//IDDQ_001
			mcurun( MCU_NOANALOG, "IDDQ_001" );

			blockread( VREF_APU0_GP, 5);
			namearray( "VREF_IDDQ_001" , NAMEARRAY_APU12ADC,	VREF_APU0_GP , 1 );						//initialize array for measuring Voltage on VREF

			for( int j=0; j<1; j++ ) //measure the 1125 current reads
			{
				start = (j*5)+1;
				stop = (j+1)*5;

				average( "VREF_IDDQ_001", start, stop );				//There were 5 measurments taken per IDDQ sequence. We're averaging them here
				groupgetresults( Reading_IDDQ_001[j], NUM_SITES );
				msScaleDataAll(1000, Reading_IDDQ_001[j], NUM_SITES);		//Convert to uA
			}

			//IDDQ_101
			mcurun( MCU_NOANALOG, "IDDQ_101" );

			blockread( VREF_APU0_GP, 7425);
			namearray( "VREF_IDDQ_101" , NAMEARRAY_APU12ADC,	VREF_APU0_GP , 1 );						//initialize array for measuring Voltage on VREF

			for( int j=0; j<1485; j++ ) //measure the 1125 current reads
			{
				start = (j*5)+1;
				stop = (j+1)*5;

				average( "VREF_IDDQ_101", start, stop );				//There were 5 measurments taken per IDDQ sequence. We're averaging them here
				groupgetresults( Reading_IDDQ_101[j], NUM_SITES );
				msScaleDataAll(1000, Reading_IDDQ_101[j], NUM_SITES);		//Convert to uA
			}

			//IDDQ_111
			mcurun( MCU_NOANALOG, "IDDQ_111" );

			blockread( VREF_APU0_GP, 7425);
			namearray( "VREF_IDDQ_111" , NAMEARRAY_APU12ADC,	VREF_APU0_GP , 1 );						//initialize array for measuring Voltage on VREF

			for( int j=0; j<1485; j++ ) //measure the 1125 current reads
			{
				start = (j*5)+1;
				stop = (j+1)*5;

				average( "VREF_IDDQ_111", start, stop );				//There were 5 measurments taken per IDDQ sequence. We're averaging them here
				groupgetresults( Reading_IDDQ_111[j], NUM_SITES );
				msScaleDataAll(1000, Reading_IDDQ_111[j], NUM_SITES);		//Convert to uA
			}

			//IDDQ_110
			mcurun( MCU_NOANALOG, "IDDQ_110" );

			blockread( VREF_APU0_GP, 7425);
			namearray( "VREF_IDDQ_110" , NAMEARRAY_APU12ADC,	VREF_APU0_GP , 1 );						//initialize array for measuring Voltage on VREF

			for( int j=0; j<1485; j++ ) //measure the 1125 current reads
			{
				start = (j*5)+1;
				stop = (j+1)*5;

				average( "VREF_IDDQ_110", start, stop );				//There were 5 measurments taken per IDDQ sequence. We're averaging them here
				groupgetresults( Reading_IDDQ_110[j], NUM_SITES );
				msScaleDataAll(1000, Reading_IDDQ_110[j], NUM_SITES);		//Convert to uA
			}

			FOR_EACH_SITE(site)
			{
				lwait(1 MSEC);
				if(site == 2)
				{
					for( int j=0; j<1485; j++ )
					{
						Reading_IDDQ_101_Check[j].value = Reading_IDDQ_101[j][2].value;
						Reading_IDDQ_110_Check[j].value = Reading_IDDQ_110[j][2].value;
						Reading_IDDQ_111_Check[j].value = Reading_IDDQ_111[j][2].value;
					}
					lwait(1);
				}
			}
			

		}

		if( dsc == AA)
		{
			mcurun( MCU_NOANALOG, "SCAN_Iddq_NEWMAIN_TEST" );
		}
		if( dsc == AB)
		{
			mcurun( MCU_NOANALOG, "SCAN_Iddq_NEWMAIN_TEST_AB" );
		}
		if( dsc == AD || dsc == AC )
		{
			mcurun( MCU_NOANALOG, "SCAN_Iddq_NEWMAIN_TEST_AD" );
		}
		if( dsc == BA )
		{
			mcurun( MCU_NOANALOG, "SCAN_Iddq_NEWMAIN_TEST_BA" );
		}

		FOR_EACH_SITE( site )
		{
			num_fails[site] = 0;

			num_fails[site] += dpingetfaildata( "nFLT",	FailData_SO0, 5, site );
			num_fails[site] += dpingetfaildata( "NC0",	FailData_SO1, 5, site );
			num_fails[site] += dpingetfaildata( "NC1",	FailData_SO2, 5, site );

			// Scan IDDQ fail count(limited to 5 fails per chain) 
			msLogResult( site, DSIndex, (double)num_fails[site] );

		}

		DSIndex++;
		SetSubTestNumber( SubTestNmbr[DSIndex] );

		if(fastBin()) return( msSiteStat( MS_ALL ) );

		//if(num_fails > 5)
		//{
		//	DSIndex += 351; //Just record the number of failures
		//	SetSubTestNumber( SubTestNmbr[DSIndex] );
		//	//msLogResult( site, DSIndex, (double)num_fails );

		//	return( msSiteStat( MS_ALL ) ); // Return w/status
		//}
		//else
		//{
			if(dsc == AA)
			{
				blockread( VREF_APU0_GP, 180);
				namearray( "VREF_IDDQ_PreShove" , NAMEARRAY_APU12ADC,	VREF_APU0_GP , 1 );						//initialize array for measuring Voltage on VREF

				for( int j=0; j<36; j++ ) //measure the 36 vector patterns
				{
					start = (j*5)+1;
					stop = (j+1)*5;

					average( "VREF_IDDQ_PreShove", start, stop );				//There were 5 measurments taken per IDDQ sequence. We're averaging them here
					groupgetresults( Reading_Pre_Shove[j], NUM_SITES );
					msScaleDataAll(1000, Reading_Pre_Shove[j], NUM_SITES);		//Convert to uA
					msLogResultAll( DSIndex++, Reading_Pre_Shove[j] );
				}

				DSIndex += 137; //Just record the number of failures
				SetSubTestNumber( SubTestNmbr[DSIndex] );

				// Log IDDQ Average
				average( "VREF_IDDQ_PreShove", 1, 180 );						//Average all 180 IDDQ measurements
				groupgetresults( Shove_Average_Pre, NUM_SITES );
				msScaleDataAll(1000, Shove_Average_Pre, NUM_SITES);				//Convert to uA			
				msLogResultAll( DSIndex++, Shove_Average_Pre );
			}
			if(dsc == AB)
			{
				blockread( VREF_APU0_GP, 865);
				namearray( "VREF_IDDQ_PreShove" , NAMEARRAY_APU12ADC,	VREF_APU0_GP , 1 );						//initialize array for measuring Voltage on VREF

				for( int j=0; j<173; j++ ) //measure the 173 vector patterns
				{
					start = (j*5)+1;
					stop = (j+1)*5;

					average( "VREF_IDDQ_PreShove", start, stop );				//There were 5 measurments taken per IDDQ sequence. We're averaging them here
					groupgetresults( Reading_Pre_Shove_AB[j], NUM_SITES );
					msScaleDataAll(1000, Reading_Pre_Shove_AB[j], NUM_SITES);		//Convert to uA
					msLogResultAll( DSIndex++, Reading_Pre_Shove_AB[j] );
				}

				// Log IDDQ Average
				average( "VREF_IDDQ_PreShove", 1, 865 );						//Average all 865 IDDQ measurements
				groupgetresults( Shove_Average_Pre, NUM_SITES );
				msScaleDataAll(1000, Shove_Average_Pre, NUM_SITES);				//Convert to uA			
				msLogResultAll( DSIndex++, Shove_Average_Pre );
			}
			if( dsc == AD || dsc == AC )
			{
				blockread( VREF_APU0_GP, 865);
				namearray( "VREF_IDDQ_PreShove" , NAMEARRAY_APU12ADC,	VREF_APU0_GP , 1 );						//initialize array for measuring Voltage on VREF

				for( int j=0; j<173; j++ ) //measure the 173 vector patterns
				{
					start = (j*5)+1;
					stop = (j+1)*5;

					average( "VREF_IDDQ_PreShove", start, stop );				//There were 5 measurments taken per IDDQ sequence. We're averaging them here
					groupgetresults( Reading_Pre_Shove_AD[j], NUM_SITES );
					msScaleDataAll(1000, Reading_Pre_Shove_AD[j], NUM_SITES);		//Convert to uA
					msLogResultAll( DSIndex++, Reading_Pre_Shove_AD[j] );
				}

				// Log IDDQ Average
				average( "VREF_IDDQ_PreShove", 1, 865 );						//Average all 865 IDDQ measurements
				groupgetresults( Shove_Average_Pre, NUM_SITES );
				msScaleDataAll(1000, Shove_Average_Pre, NUM_SITES);				//Convert to uA			
				msLogResultAll( DSIndex++, Shove_Average_Pre );
			}
			if( dsc == BA )
			{
				blockread( VREF_APU0_GP, 855);
				namearray( "VREF_IDDQ_PreShove" , NAMEARRAY_APU12ADC,	VREF_APU0_GP , 1 );						//initialize array for measuring Voltage on VREF

				for( int j=0; j<171; j++ ) //measure the 171 vector patterns
				{
					start = (j*5)+1;
					stop = (j+1)*5;

					average( "VREF_IDDQ_PreShove", start, stop );				//There were 5 measurments taken per IDDQ sequence. We're averaging them here
					groupgetresults( Reading_Pre_Shove_AD[j], NUM_SITES );
					msScaleDataAll(1000, Reading_Pre_Shove_AD[j], NUM_SITES);		//Convert to uA
					msLogResultAll( DSIndex++, Reading_Pre_Shove_AD[j] );
				}

				DSIndex+= 2; //2 less vectors in the BA version
				SetSubTestNumber( SubTestNmbr[DSIndex] );

				// Log IDDQ Average
				average( "VREF_IDDQ_PreShove", 1, 855 );						//Average all 865 IDDQ measurements
				groupgetresults( Shove_Average_Pre, NUM_SITES );
				msScaleDataAll(1000, Shove_Average_Pre, NUM_SITES);				//Convert to uA			
				msLogResultAll( DSIndex++, Shove_Average_Pre );

			}
		//}

	//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	// Perform Shove IDDQ

		//		mcurun( MCU_NOANALOG, "IDDQ_SHOVE_10" );

		//		FOR_EACH_SITE( site )
		//		{
		//			num_fails = 0;

		//			num_fails += dpingetfaildata( "NC1",	FailData_SO0, 5, site ); //Verify the pattern actually went through without errors
		//			num_fails += dpingetfaildata( "NC2",	FailData_SO1, 5, site );
		//			num_fails += dpingetfaildata( "nFLT",	FailData_SO2, 5, site );
		//		}
		//		if(num_fails > 5) //If errors occur, log the amount and quit out of the test
		//		{
		//			DSIndex += 31; //Just record the number of failures
		//			SetSubTestNumber( SubTestNmbr[DSIndex] );
		//			msLogResult( site, DSIndex, (double)num_fails );

		//			return( msSiteStat( MS_ALL ) ); // Return w/status
		//		}
		//	}
		//}
		//else //skip shove
		//{
		//	DSIndex += 10;
		//	SetSubTestNumber( SubTestNmbr[DSIndex] );
		//}

		//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
		// Perform Post-Shove IDDQ

		if(GetUserSwitch( Enable_Shove ))
		{
			apu12set( VREF_APU0_GP , APU12_FV, 2.4, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
			lwait(100 MSEC);
			apu12mi(VREF_APU0_GP, APU12_MI_1X, 40, 13.0 );
			groupgetresults( VREF_Shove_2p4V, NUM_SITES );
			msScaleDataAll(-1000, VREF_Shove_2p4V, NUM_SITES);									// Convert to uA
			msLogResultAll( DSIndex++, VREF_Shove_2p4V, NUM_SITES);								//Log results

			apu12set( VREF_APU0_GP , APU12_FV, 1.9, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
			lwait(2 MSEC);

			mcuconnect( MCU_CH0, "GROUP%d", VREF_APU0_GP);
			apu12adcmode( VREF_APU0_GP, APU12_MI_1X, 1 );
			mcumode( MCU_CH0, MCU_CLK, 2, MCU_CLKPSQ0, MCU_TRIGNORMAL, 0.0 );
			//mcurun( MCU_NOANALOG, "SCAN_Iddq_NEW" );

			if(dsc == AA)
			{
				mcurun( MCU_NOANALOG, "SCAN_Iddq_NEWMAIN_TEST" );

				FOR_EACH_SITE( site )
				{
					num_fails[site] = 0;

					//if( GetUserSwitch(PLOT_SCAN_FAIL) )
					//{
					//	DPIN_FAILSTR_EX	*Scan_FAIL_SO0 = new DPIN_FAILSTR_EX[0x2000];	//Allocate space dynamically to ensure there is enough memory!
					//	DPIN_FAILSTR_EX	*Scan_FAIL_SO1 = new DPIN_FAILSTR_EX[0x2000];	//Allocate space dynamically to ensure there is enough memory!
					//	DPIN_FAILSTR_EX	*Scan_FAIL_SO2 = new DPIN_FAILSTR_EX[0x2000];	//Allocate space dynamically to ensure there is enough memory!
					//																	//0x2000 is 8192, or 8K, which is the fail vector depth
					//	num_fails_SO0 = dpingetfaildataex( "NC1",	Scan_FAIL_SO0, 0x2000, site );	
					//	num_fails_SO1 = dpingetfaildataex( "NC2",	Scan_FAIL_SO1, 0x2000, site );	
					//	num_fails_SO2 = dpingetfaildataex( "nFLT",	Scan_FAIL_SO2, 0x2000, site );

					//	if(( num_fails_SO0 > 0 ) || ( num_fails_SO1 > 0 ) || ( num_fails_SO2 > 0 ))
					//	{
					//		if( temperature == HOT )
					//			sprintf( data_name, "%s_%s", "Stuck_At", "Hot" );
					//		else if( temperature == COLD )
					//			sprintf( data_name, "%s_%s", "Stuck_At", "Cold" );
					//		else
					//			sprintf( data_name, "%s_%s", "Stuck_At", "Room" );

					//		//RLEV TODO: update this function to work with multiple Scan out pins.  Right now log to 3 different logs for each chain
					//		CreateVectorFailLog( Scan_FAIL_SO0, num_fails[site], data_name, "NC1",	"999999", 0 );	
					//		CreateVectorFailLog( Scan_FAIL_SO1, num_fails[site], data_name, "NC2",	"999999", 0 );	
					//		CreateVectorFailLog( Scan_FAIL_SO2, num_fails[stie], data_name, "nFLT",	"999999", 0 );	
					//	}
					//}
					num_fails[site] += dpingetfaildata( "NC1",	FailData_SO0, 5, site );
					num_fails[site] += dpingetfaildata( "NC2",	FailData_SO1, 5, site );
					num_fails[site] += dpingetfaildata( "nFLT",	FailData_SO2, 5, site );

					// Scan IDDQ fail count(limited to 5 fails per chain) 
					msLogResult( site, DSIndex, (double)num_fails[site] );
				}
				DSIndex+= 1;
				SetSubTestNumber( SubTestNmbr[DSIndex] );

				blockread( VREF_APU0_GP, 180);
				namearray( "VREF_IDDQ_PostShove" , NAMEARRAY_APU12ADC,	VREF_APU0_GP , 1 );					//initialize array for measuring Voltage on VREF

				for( int j=0; j<36; j++ ) //measure the 30 vector patterns
				{
					start = (j*5)+1;
					stop = (j+1)*5;

					average( "VREF_IDDQ_PostShove", start, stop );					//There were 5 measurments taken per IDDQ sequence. We're averaging them here
					groupgetresults( Reading_Post_Shove[j], NUM_SITES );
					msScaleDataAll(1000, Reading_Post_Shove[j], NUM_SITES);				// Convert to uA
					msLogResultAll( DSIndex++, Reading_Post_Shove[j] );
				}

				DSIndex += 137; //Just record the number of failures
				SetSubTestNumber( SubTestNmbr[DSIndex] );

				// Log IDDQ Average
				average( "VREF_IDDQ_PostShove", 1, 180 );						//Average all 180 IDDQ measurements
				groupgetresults( Shove_Average_Post, NUM_SITES );
				msScaleDataAll(1000, Shove_Average_Post, NUM_SITES);				//Convert to uA			
				msLogResultAll( DSIndex++, Shove_Average_Post );

				FOR_EACH_SITE(site)
				{
					Delta_IDDQ[site].value = Shove_Average_Post[site].value - Shove_Average_Pre[site].value;
					msLogResult( site, DSIndex, Delta_IDDQ[site].value);
				}

				DSIndex+= 1;
				SetSubTestNumber( SubTestNmbr[DSIndex] );

			}
			if(dsc == AB)
			{
				mcurun( MCU_NOANALOG, "SCAN_Iddq_NEWMAIN_TEST_AB" );

				FOR_EACH_SITE( site )
				{
					num_fails[site] = 0;

					//if( GetUserSwitch(PLOT_SCAN_FAIL) )
					//{
					//	DPIN_FAILSTR_EX	*Scan_FAIL_SO0 = new DPIN_FAILSTR_EX[0x2000];	//Allocate space dynamically to ensure there is enough memory!
					//	DPIN_FAILSTR_EX	*Scan_FAIL_SO1 = new DPIN_FAILSTR_EX[0x2000];	//Allocate space dynamically to ensure there is enough memory!
					//	DPIN_FAILSTR_EX	*Scan_FAIL_SO2 = new DPIN_FAILSTR_EX[0x2000];	//Allocate space dynamically to ensure there is enough memory!
					//																	//0x2000 is 8192, or 8K, which is the fail vector depth
					//	num_fails_SO0 = dpingetfaildataex( "NC1",	Scan_FAIL_SO0, 0x2000, site );	
					//	num_fails_SO1 = dpingetfaildataex( "NC2",	Scan_FAIL_SO1, 0x2000, site );	
					//	num_fails_SO2 = dpingetfaildataex( "nFLT",	Scan_FAIL_SO2, 0x2000, site );

					//	if(( num_fails_SO0 > 0 ) || ( num_fails_SO1 > 0 ) || ( num_fails_SO2 > 0 ))
					//	{
					//		if( temperature == HOT )
					//			sprintf( data_name, "%s_%s", "Stuck_At", "Hot" );
					//		else if( temperature == COLD )
					//			sprintf( data_name, "%s_%s", "Stuck_At", "Cold" );
					//		else
					//			sprintf( data_name, "%s_%s", "Stuck_At", "Room" );

					//		//RLEV TODO: update this function to work with multiple Scan out pins.  Right now log to 3 different logs for each chain
					//		CreateVectorFailLog( Scan_FAIL_SO0, num_fails, data_name, "NC1",	"999999", 0 );	
					//		CreateVectorFailLog( Scan_FAIL_SO1, num_fails, data_name, "NC2",	"999999", 0 );	
					//		CreateVectorFailLog( Scan_FAIL_SO2, num_fails, data_name, "nFLT",	"999999", 0 );	
					//	}
					//}
					num_fails[site] += dpingetfaildata( "nFLT",	FailData_SO0, 5, site );
					num_fails[site] += dpingetfaildata( "NC0",	FailData_SO1, 5, site );
					num_fails[site] += dpingetfaildata( "NC1",	FailData_SO2, 5, site );

					// Scan IDDQ fail count(limited to 5 fails per chain) 
					msLogResult( site, DSIndex, (double)num_fails[site] );
				}

				DSIndex+= 1;
				SetSubTestNumber( SubTestNmbr[DSIndex] );

				blockread( VREF_APU0_GP, 865);
				namearray( "VREF_IDDQ_PostShove" , NAMEARRAY_APU12ADC,	VREF_APU0_GP , 1 );					//initialize array for measuring Voltage on VREF

				for( int j=0; j<173; j++ ) //measure the 30 vector patterns
				{
					start = (j*5)+1;
					stop = (j+1)*5;

					average( "VREF_IDDQ_PostShove", start, stop );					//There were 5 measurments taken per IDDQ sequence. We're averaging them here
					groupgetresults( Reading_Post_Shove_AB[j], NUM_SITES );
					msScaleDataAll(1000, Reading_Post_Shove_AB[j], NUM_SITES);				// Convert to uA
					msLogResultAll( DSIndex++, Reading_Post_Shove_AB[j] );
				}
				// Log IDDQ Average
				average( "VREF_IDDQ_PostShove", 1, 865 );						//Average 865 IDDQ measurements
				groupgetresults( Shove_Average_Post, NUM_SITES );
				msScaleDataAll(1000, Shove_Average_Post, NUM_SITES);				//Convert to uA			
				msLogResultAll( DSIndex++, Shove_Average_Post );


				FOR_EACH_SITE(site)
				{
					Delta_IDDQ[site].value = Shove_Average_Post[site].value - Shove_Average_Pre[site].value;
					msLogResult( site, DSIndex, Delta_IDDQ[site].value);
				}

				DSIndex+= 1;
				SetSubTestNumber( SubTestNmbr[DSIndex] );
			}
			if( dsc == AD || dsc == AC )
			{
				mcurun( MCU_NOANALOG, "SCAN_Iddq_NEWMAIN_TEST_AD" );

				FOR_EACH_SITE( site )
				{
					num_fails[site] = 0;

					//if( GetUserSwitch(PLOT_SCAN_FAIL) )
					//{
					//	DPIN_FAILSTR_EX	*Scan_FAIL_SO0 = new DPIN_FAILSTR_EX[0x2000];	//Allocate space dynamically to ensure there is enough memory!
					//	DPIN_FAILSTR_EX	*Scan_FAIL_SO1 = new DPIN_FAILSTR_EX[0x2000];	//Allocate space dynamically to ensure there is enough memory!
					//	DPIN_FAILSTR_EX	*Scan_FAIL_SO2 = new DPIN_FAILSTR_EX[0x2000];	//Allocate space dynamically to ensure there is enough memory!
					//																	//0x2000 is 8192, or 8K, which is the fail vector depth
					//	num_fails_SO0 = dpingetfaildataex( "NC1",	Scan_FAIL_SO0, 0x2000, site );	
					//	num_fails_SO1 = dpingetfaildataex( "NC2",	Scan_FAIL_SO1, 0x2000, site );	
					//	num_fails_SO2 = dpingetfaildataex( "nFLT",	Scan_FAIL_SO2, 0x2000, site );

					//	if(( num_fails_SO0 > 0 ) || ( num_fails_SO1 > 0 ) || ( num_fails_SO2 > 0 ))
					//	{
					//		if( temperature == HOT )
					//			sprintf( data_name, "%s_%s", "Stuck_At", "Hot" );
					//		else if( temperature == COLD )
					//			sprintf( data_name, "%s_%s", "Stuck_At", "Cold" );
					//		else
					//			sprintf( data_name, "%s_%s", "Stuck_At", "Room" );

					//		//RLEV TODO: update this function to work with multiple Scan out pins.  Right now log to 3 different logs for each chain
					//		CreateVectorFailLog( Scan_FAIL_SO0, num_fails, data_name, "NC1",	"999999", 0 );	
					//		CreateVectorFailLog( Scan_FAIL_SO1, num_fails, data_name, "NC2",	"999999", 0 );	
					//		CreateVectorFailLog( Scan_FAIL_SO2, num_fails, data_name, "nFLT",	"999999", 0 );	
					//	}
					//}
					num_fails[site] += dpingetfaildata( "nFLT",	FailData_SO0, 5, site );
					num_fails[site] += dpingetfaildata( "NC0",	FailData_SO1, 5, site );
					num_fails[site] += dpingetfaildata( "NC1",	FailData_SO2, 5, site );

					// Scan IDDQ fail count(limited to 5 fails per chain) 
					msLogResult( site, DSIndex, (double)num_fails[site] );
				}

				DSIndex+= 1;
				SetSubTestNumber( SubTestNmbr[DSIndex] );

				blockread( VREF_APU0_GP, 865);
				namearray( "VREF_IDDQ_PostShove" , NAMEARRAY_APU12ADC,	VREF_APU0_GP , 1 );					//initialize array for measuring Voltage on VREF

				for( int j=0; j<173; j++ ) //measure the 30 vector patterns
				{
					start = (j*5)+1;
					stop = (j+1)*5;

					average( "VREF_IDDQ_PostShove", start, stop );					//There were 5 measurments taken per IDDQ sequence. We're averaging them here
					groupgetresults( Reading_Post_Shove_AB[j], NUM_SITES );
					msScaleDataAll(1000, Reading_Post_Shove_AB[j], NUM_SITES);				// Convert to uA
					msLogResultAll( DSIndex++, Reading_Post_Shove_AB[j] );
				}
				// Log IDDQ Average
				average( "VREF_IDDQ_PostShove", 1, 865 );						//Average 865 IDDQ measurements
				groupgetresults( Shove_Average_Post, NUM_SITES );
				msScaleDataAll(1000, Shove_Average_Post, NUM_SITES);				//Convert to uA			
				msLogResultAll( DSIndex++, Shove_Average_Post );


				FOR_EACH_SITE(site)
				{
					Delta_IDDQ[site].value = Shove_Average_Post[site].value - Shove_Average_Pre[site].value;
					msLogResult( site, DSIndex, Delta_IDDQ[site].value);
				}

				DSIndex+= 1;
				SetSubTestNumber( SubTestNmbr[DSIndex] );
			}
		}
		else
		{
				DSIndex+= 177;
				SetSubTestNumber( SubTestNmbr[DSIndex] );
		}

	}
	return SUCCESS;
}

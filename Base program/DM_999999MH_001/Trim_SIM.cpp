#include	"includes.h"

enum ONOFF
{
	Disable = 0,
	Enable,
};

// prototypes
int	BG_TRIM_SIM( ONOFF enable_or_disable, double trim_target, int &DSIndex, int wait_time, double BG_Test_Time[NUM_SITES]);
int	IREF_TRIM_SIM( ONOFF enable_or_disable, double trim_target, int &DSIndex, int wait_time, double CSA_Test_Time[NUM_SITES]);
int	RINT_TRIM_SIM( ONOFF enable_or_disable, double trim_target, int &DSIndex, int wait_time, double IREF_Test_Time[NUM_SITES] );
int	PLL_TRIM_SIM( ONOFF enable_or_disable, double trim_target, int &DSIndex, int wait_time, double PLL_Test_Time[NUM_SITES]);
int	CSA_TRIM_SIM( ONOFF enable_or_disable, double trim_target, int &DSIndex, int wait_time, double RINT_Test_Time[NUM_SITES]);
int	VREF_TRIM_SIM( ONOFF enable_or_disable, double trim_target, int &DSIndex, int wait_time, double VREF_Test_Time[NUM_SITES] );
int	TSD_TRIM_SIM( ONOFF enable_or_disable, double trim_target, int &DSIndex, int wait_time, double TSD_Test_Time[NUM_SITES] );

int Readout_RINT(int site);
int Readout_IREF(int site);
int Readout_PLL(int site);
int Readout_CSA(int site);
int All_Sims_IREF(int site, int wait_time);

// Test Function: Trim_Sim
ETS_PRGFLOW_FUNC Trim_Sim( int DSIndex, LPCTSTR TestLabel )
{
	CPP_TT_LOGGING(1, 1, DSIndex); // CPP_TT_LOGGING(subtest_code, overall_code, ds_index) See funtion for notes on operation. 

    SetTestNumber( TestNmbr[DSIndex] );
    SetSubTestNumber( SubTestNmbr[DSIndex] );
	
//.___________..______       __  .___  ___.         _______. __  .___  ___.  __    __   __          ___   .___________. __    ______   .__   __.      _______.
//|           ||   _  \     |  | |   \/   |        /       ||  | |   \/   | |  |  |  | |  |        /   \  |           ||  |  /  __  \  |  \ |  |     /       |
//`---|  |----`|  |_)  |    |  | |  \  /  |       |   (----`|  | |  \  /  | |  |  |  | |  |       /  ^  \ `---|  |----`|  | |  |  |  | |   \|  |    |   (----`
//    |  |     |      /     |  | |  |\/|  |        \   \    |  | |  |\/|  | |  |  |  | |  |      /  /_\  \    |  |     |  | |  |  |  | |  . `  |     \   \    
//    |  |     |  |\  \----.|  | |  |  |  |    .----)   |   |  | |  |  |  | |  `--'  | |  `----./  _____  \   |  |     |  | |  `--'  | |  |\   | .----)   |   
//    |__|     | _| `._____||__| |__|  |__|    |_______/    |__| |__|  |__|  \______/  |_______/__/     \__\  |__|     |__|  \______/  |__| \__| |_______/    
//                                                                                                                                                            
//    
//     
//	if(( location == PROBETEST ) && ((probe_pass == POSTBAKE1 )||(probe_pass == POSTBAKE2 )))
//		return( msSiteStat( MS_ALL ) );
//     
	double		bg_target = 1.200,				//V Bandgap
				iref_target = 10,				//uA reference current
				pll_target = 25.0,				//Need to trim to 25MHz
				csa_target = 1.2,				//Need to trim to 165 C
				vref_target = 1.9,				//Trim to 1.9
				tsd_target = 0.842,				//Need to set this once I hear back from Christy
				rint_target = 25.0;				//Need to make sure that the frequency is about 25MHz

	double		BG_Test_Time[NUM_SITES],
				CSA_Test_Time[NUM_SITES],
				IREF_Test_Time[NUM_SITES],
				PLL_Test_Time[NUM_SITES],
				RINT_Test_Time[NUM_SITES],
				VREF_Test_Time[NUM_SITES],
				TSD_Test_Time[NUM_SITES];

	int			bg_wait = 6000,			//usec
				iref_wait = 3000,		//usec
				pll_wait = 10000,		//usec //Need to lower this later, this is a bandaid fix and we need to find out why the captured data isn't as accurate
				csa_wait = 6000,		//usec
				vref_wait = 2000,		//usec
				tsd_wait = 1000,		//usec
				rint_wait = 10000,		//usec
				loop_count = 0,
				i = 0,
				site;

	bool		PLL_MSB_Loop = TRUE;

	test_block=TRIM_SIMS;

	tmMap.init();
	//userMap.init();

	int	dss_divider = (int)(MASTER_CLOCK_FREQ_50MHZ/(FREQ_50KHZ));
	dpinperiod( dss_divider );
	

	//Setup and power on device
	gprclosek(	GPK7_Connect_SPU_to_VBB1 ); //connect SPU to VBB1
	cbitclose(	CBIT_7_GND_to_SENN_Need_to_close_CBIT_12_as_Well,
				CBIT_12_Disconnect_SENP_and_SENN_from_DPINs_and_connect_to_other_resources,
				CBIT_17_Connect_25K_Resistor_to_1ROSC,							//connect 25K resistor to ROSC
				CBIT_33_Connect_a_100Ohm_resistor_between_SENP_and_SENN, 		//short SENN to SENP
				//CBIT_36_Connect_VBB1_to_22uF_Cap_Disconnect_VBB1_From_VBB2,	//Connect 22uF cap to VBB
				CBIT_49_Connect_VREF_and_VREG_to_GND );

	//cbitclose(	CBIT_17_Connect_25K_Resistor_to_1ROSC,							//connect 25K resistor to ROSC
	//			CBIT_33_Connect_a_100Ohm_resistor_between_SENP_and_SENN, 		//short SENN to SENP
	//			//CBIT_36_Connect_VBB1_to_22uF_Cap_Disconnect_VBB1_From_VBB2,	//Connect 22uF cap to VBB
	//			CBIT_49_Connect_VREF_and_VREG_to_GND );

	//APU6gp is connected by default to NC0

	dpinforce( "PWM", "0", DIG_HI_3, DIG_LO ); 
	dpinviset( "PWM", DPIN_LOAD, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on PWM (SCK) 
	dpinforce( "GPBUF", "0", DIG_HI_3, DIG_LO );
	dpinviset( "GPBUF", DPIN_LOAD, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on GPBUF (SDS)

	lwait(3 MSEC);

	//apu12set( VREF_APU0_GP, APU12_FV, 1.9, APU12_3p6V, APU12_200MA, APU12_PIN_TO_VI );
	//apu12setcapload(VREF_APU0_GP, APU_FV, 2.2, APU12_3p6V, APU12_200MA, 5, APU12_PIN_TO_VI );

	sp100set(VBB1_SPU_GP, SP_FV, 12, SP_30V, SP_1A ); //typically power up VBB on the part to 12V 
	
	lwait(25 MSEC);

	//if(0)
	//{

	//	serial.write(0x84, 0xFEED);
	//	serial.write(0x84, 0xDACE); 
	//	serial.run();
	//	lwait(1 MSEC);

	//	serial.read(tmMap.hw_password_status); //Should read back 2
	//	serial.run();
	//	serial.dequeue(temp_read_result);

	//	tmMap.trim_cfg0.b.i2c_spi_sel = 1;
	//	serial.write(tmMap.trim_cfg0);
	//	serial.run();

	//	serial.read(tmMap.hw_password_status); //Should not read back correctly and we should not be in SPI mode anymore
	//	serial.run();
	//	serial.dequeue(temp_read_result);

	//	dpintimeset( "CS",		NULL,	NULL,	DPIN_TS_NORMAL,	DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL ); // CS
	//	dpintimeset( "PWM",		NULL,	NULL,	DPIN_TS_PCNT,	DPIN_RO, 15,					65,					DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL ); // SCK
	//	dpintimeset( "MOSI",	NULL,	NULL,	DPIN_TS_NORMAL,	DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL ); // MOSI
	//	dpintimeset( "GPBUF",	NULL,	NULL,	DPIN_TS_PCNT,	DPIN_NR, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, 100,				DPIN_IGNORE_TIMING, MS_ALL ); // MISO

	//	dpinlevel(   "CS",		NULL,	3, 0, 1.6, 1.4, MS_ALL );
	//	dpinlevel(   "PWM",		NULL,	3, 0, 1.6, 1.4, MS_ALL  );
	//	dpinlevel(   "GPBUF",	NULL,	3, 0, 1.6, 1.4, MS_ALL  );
	//	dpinlevel(   "MOSI",	NULL,	3, 0, 2.5, 0.5, MS_ALL  );	

	//	dpinrcvset( "GPBUF",	DPIN_RCV_IO, 3.5, 1, MS_ALL );

	//	dpinforce( "CS", "0", DIG_HI_3, DIG_LO ); 
	//	dpinviset( "CS", DPIN_LOAD, DIG_HI_3, DPIN_8V, DPIN_8MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );		//Pullup on CS 
	//	dpinforce( "MOSI", "0", DIG_HI_3, DIG_LO );
	//	dpinviset( "MOSI", DPIN_LOAD, DIG_HI_3, DPIN_8V, DPIN_8MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on MOSI
	//	dpinforce( "PWM", "0", DIG_HI_3, DIG_LO ); 
	//	dpinviset( "PWM", DPIN_LOAD, DIG_HI_3, DPIN_8V, DPIN_8MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );		//Pullup on PWM (SCK)
	//	dpinforce( "GPBUF", "0", DIG_HI_3, DIG_LO );
	//	dpinviset( "GPBUF", DPIN_LOAD, DIG_HI_3, DPIN_8V, DPIN_8MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on GPBUF (MISO)

	//	dpinperiod(50); //1 MHz

	//	cbitclose(CBIT_16_Connect_APU_to_nFLT_and_disconnect_nFLTBUF); //Disconnect nFLT from FG

	//	userspiMap.spi_password_ctrl.bcom.spi_ind_addr = 0xFEED;
	//	serial_spi.write(userspiMap.spi_password_ctrl);
	//	userspiMap.spi_password_ctrl.bcom.spi_ind_addr = 0xDACE;
	//	serial_spi.write(userspiMap.spi_password_ctrl);
	//	serial_spi.run();

	//	serial_spi.read(tmspiMap.spi_hw_password_status);
	//	serial_spi.run();
	//	serial_spi.dequeue(temp_read_result);

	//	serial_spi.read(tmspiMap.spi_trim_cfg0);
	//	serial_spi.run();

	//	tmspiMap.spi_trim_cfg0.b.i2c_spi_sel = 0;
	//	serial_spi.write(tmspiMap.spi_trim_cfg0);
	//	serial_spi.run();

	//	dpinperiod(1000); //50 KHz

	//	cbitopen(CBIT_16_Connect_APU_to_nFLT_and_disconnect_nFLTBUF); //Disconnect nFLT from FG

	//	dpinforce( "CS", "-", DIG_HI_1p8, DIG_LO );
	//	dpinviset( "CS", DPIN_OFF, DIG_HI_1p8, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF);	//Pullup on PWM (SCK) 
	//	dpinforce( "MOSI", "-", DIG_HI_3, DIG_LO );
	//	dpinviset( "MOSI", DPIN_OFF, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on GPBUF (SDS)

	//	dpinforce( "PWM", "0", DIG_HI_3, DIG_LO ); 
	//	dpinviset( "PWM", DPIN_LOAD, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on PWM (SCK) 
	//	dpinforce( "GPBUF", "0", DIG_HI_3, DIG_LO );
	//	dpinviset( "GPBUF", DPIN_LOAD, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on GPBUF (SDS

	//	dpinlevel( "GPBUF",	NULL,	3, 0, 1.6, 0.5, MS_ALL  );
	//	dpinrcvset( "GPBUF",DPIN_RCV_IO, 1.6, 0.5, MS_ALL );

	//	dpintimeset( "GPBUF",	NULL,	NULL,  DPIN_TS_PCNT,	DPIN_NR, 15,	DPIN_IGNORE_TIMING, 50,					DPIN_IGNORE_TIMING, MS_ALL );
	//	dpintimeset( "PWM",		NULL,	NULL,  DPIN_TS_PCNT,	DPIN_RZ, 35,	85,					DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL );

	//	serial.write(0x84, 0xFEED);
	//	serial.write(0x84, 0xDACE); 
	//	serial.run();
	//	lwait(1 MSEC);

	//	serial.write(0x84, 0xFEED);
	//	serial.write(0x84, 0xDACE); 
	//	serial.run();
	//	lwait(1 MSEC);

	//	serial.read(tmMap.hw_password_status); //Should read back 2
	//	serial.run();
	//	serial.dequeue(temp_read_result);

	//}


	if(GetUserSwitch( Force_Trim || temperature == HOT)) //The extra wait is only needed if the part hasn't been trimmed yet
		lwait(25 MSEC);

//	Test_Mode_Unlock();	Need to fix this later, below is the temporary method
	serial.write(0x84, 0xFEED);
	serial.write(0x84, 0xDACE); 
	serial.run();

	serial.write(0x84, 0xFEED);
	serial.write(0x84, 0xDACE); 
	serial.run();

	if(temperature == HOT)
	{
		serial.write(0x84, 0xFEED);
		serial.write(0x84, 0xDACE); 
		serial.run();
	}

	lwait(5 MSEC);

	serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
	serial.run();
	serial.dequeue(temp_read_result);

	//These 4 trims should be performed before working on other trims
	BG_TRIM_SIM		( Enable,	bg_target,		DSIndex, bg_wait, BG_Test_Time);		//calls the function that runs the BG Sims		//Working as of 9/8/2023
	CSA_TRIM_SIM	( Enable,	csa_target,		DSIndex, csa_wait, CSA_Test_Time);		//calls the function that runs the CSA Sims		//Not working right now, need to work with Federico and Christy
	IREF_TRIM_SIM	( Enable,	iref_target,	DSIndex, iref_wait, IREF_Test_Time);	//calls the function that runs the IREF Sims	//Working
	PLL_TRIM_SIM	( Enable,	pll_target,		DSIndex, pll_wait, PLL_Test_Time);		//calls the function that runs the PLL Sims		//Working as of 9/26/2023
	RINT_TRIM_SIM	( Enable,	rint_target,	DSIndex, rint_wait, RINT_Test_Time);	//calls the function that runs the RINT Sims	//Working as of 10/30/2023
	VREF_TRIM_SIM	( Enable,	vref_target,	DSIndex, vref_wait, VREF_Test_Time);	//calls the function that runs the VREF Sims	//Working as of 9/14/2023
	TSD_TRIM_SIM	( Enable,	tsd_target,		DSIndex, tsd_wait, TSD_Test_Time);		//calls the function that runs the TSD Sims		//Not written yet, on hold for now

	SetSubTestNumber( SubTestNmbr[DSIndex] );

	FOR_EACH_SITE(site)
	{
		msLogResult( site, DSIndex,		BG_Test_Time[site]/1000);		//log test time for BG
		msLogResult( site, DSIndex+1,	CSA_Test_Time[site]/1000);		//log test time for CSA
		msLogResult( site, DSIndex+2,	IREF_Test_Time[site]/1000);		//log test time for IREF
		msLogResult( site, DSIndex+3,	PLL_Test_Time[site]/1000);		//log test time for PLL
		msLogResult( site, DSIndex+4,	RINT_Test_Time[site]/1000);		//log test time for RINT
		msLogResult( site, DSIndex+5,	VREF_Test_Time[site]/1000);		//log test time for VREF
		msLogResult( site, DSIndex+6,	TSD_Test_Time[site]/1000);		//log test time for TSD
	}

	DSIndex+=7;
	SetSubTestNumber( SubTestNmbr[DSIndex] );

	CPP_TT_LOGGING(1, 0, DSIndex++); // CPP_TT_LOGGING(subtest_code, overall_code, ds_index) See funtion for notes on operation. 

	sp100set(VBB1_SPU_GP, SP_OFF, 0, SP_30V, SP_100MA ); //typically power up VBB on the part to 12V 
	apu12set( VREF_APU0_GP , APU12_OFF, 0.0, APU12_3p6V, APU12_200MA, APU12_PIN_TO_VI );

	dpinforce( "PWM", "-", DIG_HI_1p8, DIG_LO );
	dpinviset( "PWM", DPIN_OFF, DIG_HI_1p8, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF);	//Pullup on PWM (SCK) 
	dpinforce( "GPBUF", "-", DIG_HI_3, DIG_LO );
	dpinviset( "GPBUF", DPIN_OFF, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on GPBUF (SDS)

	lwait(1 MSEC);
	cbitopen(	CBIT_7_GND_to_SENN_Need_to_close_CBIT_12_as_Well,
				CBIT_12_Disconnect_SENP_and_SENN_from_DPINs_and_connect_to_other_resources,
				CBIT_17_Connect_25K_Resistor_to_1ROSC,
				//CBIT_36_Connect_VBB1_to_22uF_Cap_Disconnect_VBB1_From_VBB2,	//Connect 22uF cap to VBB
				CBIT_49_Connect_VREF_and_VREG_to_GND );

	//cbitopen(	CBIT_17_Connect_25K_Resistor_to_1ROSC,
	//			//CBIT_36_Connect_VBB1_to_22uF_Cap_Disconnect_VBB1_From_VBB2,	//Connect 22uF cap to VBB
	//			CBIT_49_Connect_VREF_and_VREG_to_GND );

	gpropenk(	GPK7_Connect_SPU_to_VBB1 ); //connect SPU to VBB1

    return( msSiteStat( MS_ALL ) ); // Return w/status
} // END_ETS_PRGFLOW_FUNC

int	BG_TRIM_SIM( ONOFF enable_or_disable, double bg_target, int &DSIndex, int bg_wait, double BG_Test_Time[NUM_SITES] )
{
	if( enable_or_disable == Enable )
	{
		mark(0);
		RESULTS_STR	results[NUM_SITES],
					Test_all_values[32][NUM_SITES];

		int			trim_code[NUM_SITES],
					site,
					loop_count = 0,
					i = 0;

		double		sim_bg[6][NUM_SITES],			// holds Vbg for each major carry bit
					trim_error[NUM_SITES],
					sim_error[NUM_SITES],
					BG_Delta[NUM_SITES],
					BG_POST_SIM_Delta[NUM_SITES];

	//	 __             __   __        __      __   __   ___    ___  __          
	//	|__)  /\  |\ | |  \ / _`  /\  |__)    |__) |__) |__  __  |  |__) |  |\/| 
	//	|__) /~~\ | \| |__/ \__> /~~\ |       |    |  \ |___     |  |  \ |  |  | 
	//

		serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
		serial.run();
		serial.dequeue(temp_read_result);



		//serial.read(tmMap.ftm_ft_status);
		//serial.run();
		//serial.dequeue(temp_read_result);
		//lwait(1 MSEC);

		//serial.read(tmMap.ftm_ft_en);
		//serial.run();
		//serial.dequeue(temp_read_result);
		//lwait(1 MSEC);

		//FOR_EACH_SITE(site)
		//{
		//	if(temp_read_result[site] != 2)
		//	{

		//		lwait(1 MSEC);
		//		//serial.write(0x84, 0xFEED);
		//		//serial.write(0x84, 0xDACE); 
		//		//serial.run();
		//		//lwait(10 MSEC);

		//		//serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
		//		//serial.run();
		//		//serial.dequeue(temp_read_result);
		//	}
		//}

														//The AMUX are by default setup to come out of NCX
		tmMap.dft_ctrl0.b.nc0_dft_en = 0;				//Make sure that nc0_dft_en is set to 0 otherwise NC0 is forced to GND
		serial.write(tmMap.dft_ctrl0); 
		tmMap.ana_test0.b.amux_en = 1;					//Enable AMUX0
		serial.write(tmMap.ana_test0); 
		tmMap.ana_test2.b.asel_vbg = 7;					//Mux out bandgap to the AMUX0, we think it should be a 1, but some reason it only works with 7 according to Federico -TB
		serial.write(tmMap.ana_test2); 
		FOR_EACH_SITE(site)
			ms_trim_cfg0[site].b.vbg = 0x0;				//Make sure that the bandgap is set to the default of 0 before running the first sim
		serial.write(ms_trim_cfg0);
		serial.run();
		lwait(bg_wait);

		serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
		serial.run();
		serial.dequeue(temp_read_result);

		apu12set( NC0_APU6_GP , APU12_FI, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
		lwait(5 MSEC);
		apu12mv( NC0_APU6_GP, 20, 13.0);
		groupgetresults( results, NUM_SITES );
		msLogResultAll(DSIndex++, results );	
		if(fastBin()) return( msSiteStat( MS_ALL ) );
		
		FOR_EACH_SITE(site)
			sim_bg[0][site] = results[site].value;

		FOR_EACH_SITE(site)
		{
			BG_Delta[site] = sim_bg[0][site] - bg_target;
			msLogResult(site, DSIndex, BG_Delta[site] * 1000 );
		}

		DSIndex++;
		SetSubTestNumber(SubTestNmbr[DSIndex]);

	//	 __             __   __        __      __           __  
	//	|__)  /\  |\ | |  \ / _`  /\  |__)    /__` |  |\/| /__` 
	//	|__) /~~\ | \| |__/ \__> /~~\ |       .__/ |  |  | .__/ 
	//	                  

		/*******************  RLEV, TTR: Initially, sim all 5 bits and calculate for prod later ****************************/
		//debug for all values. Confirmed that this is working 9/8/2023

		if(1) //setup to test all of the bits
		{
			DSIndex+=6;
			SetSubTestNumber(SubTestNmbr[DSIndex]);

			for(i=0; i<32; i++)
			{
				FOR_EACH_SITE(site)
					ms_trim_cfg0[site].b.vbg = i;
				serial.write(ms_trim_cfg0);
				serial.run();
				lwait(bg_wait);
				apu12mv( NC0_APU6_GP, 30, 13.0);
				groupgetresults( Test_all_values[i], NUM_SITES );

				serial.read(tmMap.trim_cfg0);
				serial.run();
				serial.dequeue(temp_read_result);

				if(i != 0)
				{
					msLogResultAll(DSIndex++, Test_all_values[i] );	
					DSIndex+=1;
					SetSubTestNumber(SubTestNmbr[DSIndex]);
				}
			}

			FOR_EACH_SITE(site)
				trim_error[site] = 99;

			for(int j=0; j<32; j++)
			{
				FOR_EACH_SITE(site)
				{
					sim_error[site] = abs(bg_target - Test_all_values[j][site].value);
					if(sim_error[site] < trim_error[site])
					{
						trim_error[site] = sim_error[site];
						trim_code[site] = j;
					}
				}
			}
			FOR_EACH_SITE(site)
			{
				part_data[site].VBG_code = trim_code[site];
				part_data[site].VBG_trim = trim_code[site];				// Binary code   RLEV TODO: update with actual BG bit positions 
				ms_trim_cfg0[site].b.vbg = trim_code[site];				// The chosen trim code will remain in this register now, 
				msLogResult(site, DSIndex, trim_code[site]);
			}

			DSIndex+=1;
			SetSubTestNumber(SubTestNmbr[DSIndex]);

			if(fastBin()) return( msSiteStat( MS_ALL ) );


		}

	//	if(0)// Original setup that will just do the major carries
	//	{
	//		//BG LSB SIM
	//		FOR_EACH_SITE(site)
	//			ms_trim_cfg0[site].b.vbg = 0x1;
	//		serial.write(ms_trim_cfg0);
	//		serial.run();
	//		lwait(bg_wait);
	//		apu12mv( NC0_APU6_GP, 20, 13.0);
	//		groupgetresults( results, NUM_SITES );
	//		msLogResultAll(DSIndex++, results );	
	//		if(fastBin()) return( msSiteStat( MS_ALL ) );

	//		//BG_2SB_sim
	//		FOR_EACH_SITE(site)
	//		{	
	//			sim_bg[1][site] = results[site].value;	
	//			ms_trim_cfg0[site].b.vbg = 0x2;
	//		}
	//		serial.write(ms_trim_cfg0);
	//		serial.run();
	//		lwait(bg_wait);
	//		apu12mv( NC0_APU6_GP, 20, 13.0);
	//		groupgetresults( results, NUM_SITES );
	//		msLogResultAll(DSIndex++, results );	
	//		if(fastBin()) return( msSiteStat( MS_ALL ) );

	//		//BG_3SB_sim
	//		FOR_EACH_SITE(site)
	//		{	
	//			sim_bg[2][site] = results[site].value;
	//			ms_trim_cfg0[site].b.vbg = 0x4;
	//		}
	//		serial.write(ms_trim_cfg0);
	//		serial.run();
	//		lwait(bg_wait);
	//		apu12mv( NC0_APU6_GP, 20, 13.0);
	//		groupgetresults( results, NUM_SITES );
	//		msLogResultAll(DSIndex++, results );	
	//		if(fastBin()) return( msSiteStat( MS_ALL ) );

	//		//BG_4SB_sim
	//		FOR_EACH_SITE(site)
	//		{	
	//			sim_bg[3][site] = results[site].value;
	//			ms_trim_cfg0[site].b.vbg = 0x8;
	//		}
	//		serial.write(ms_trim_cfg0);
	//		serial.run();
	//		lwait(bg_wait);
	//		apu12mv( NC0_APU6_GP, 20, 13.0);
	//		groupgetresults( results, NUM_SITES );
	//		msLogResultAll(DSIndex++, results );	
	//		if(fastBin()) return( msSiteStat( MS_ALL ) );
	//		
	//		//BG_MSB_sim
	//		FOR_EACH_SITE(site)
	//		{	
	//			sim_bg[4][site] = results[site].value;
	//			ms_trim_cfg0[site].b.vbg = 0x10;
	//		}
	//		serial.write(ms_trim_cfg0);
	//		serial.run();
	//		lwait(bg_wait);
	//		apu12mv( NC0_APU6_GP, 20, 13.0);
	//		groupgetresults( results, NUM_SITES );
	//		msLogResultAll(DSIndex++, results );	
	//		if(fastBin()) return( msSiteStat( MS_ALL ) );

	//		FOR_EACH_SITE(site)
	//		{
	//			sim_bg[5][site] = results[site].value;						//save MSB result from above

	//			trim_error[site] = fabs(sim_bg[site][0] - bg_target);		// initialize error
	//			trim_code[site] = 0;										// initialize trim choice
	//			
	//			//BG_Pretrim_Error
	//			msLogResult(site, DSIndex, trim_error[site] );

	//			for( calc_cnt = 1; calc_cnt < 32; calc_cnt++ )	
	//			{
	//				calc_value[site][calc_cnt] = sim_bg[0][site];

	//				//determine which bits need to be applied to calculated SIM value
	//				if((calc_cnt & 0x1) == 0x1)	//if LSB
	//					calc_value[site][calc_cnt] += (sim_bg[1][site]-sim_bg[0][site]);
	//				if((calc_cnt & 0x2) == 0x2)	//if 2SB
	//					calc_value[site][calc_cnt] += (sim_bg[2][site]-sim_bg[0][site]);
	//				if((calc_cnt & 0x4) == 0x4)	//if 3SB
	//					calc_value[site][calc_cnt] += (sim_bg[3][site]-sim_bg[0][site]);
	//				if((calc_cnt & 0x8) == 0x8)	//if 4SB
	//					calc_value[site][calc_cnt] += (sim_bg[4][site]-sim_bg[0][site]);
	//				if((calc_cnt & 0x10) == 0x10)	//if MSB
	//					calc_value[site][calc_cnt] += (sim_bg[5][site]-sim_bg[0][site]);

	//				sim_error[site] = (calc_value[site][calc_cnt] - bg_target);

	//				msLogResult(site, DSIndex+2*calc_cnt-1, calc_value[site][calc_cnt] );
	//				msLogResult(site, DSIndex+2*calc_cnt, sim_error[site] );

	//				//Update trim code & trim error if current sim value is best
	//				if(fabs(sim_error[site]) < trim_error[site])	
	//				{
	//					trim_code[site] = calc_cnt;						
	//					trim_error[site] = fabs(sim_error[site]);		
	//				}

	//				if(calc_cnt == 31)	
	//				{
	//					//Store temporarily, these will be burned into EEPROM in trim_burn.cpp
	//					part_data[site].VBG_code = trim_code[site];
	//					part_data[site].VBG_trim = trim_code[site];				// Binary code   RLEV TODO: update with actual BG bit positions 
	//					ms_trim_cfg0[site].b.vbg = trim_code[site];				// The chosen trim code will remain in this register now, 


	//					msLogResult(site, DSIndex+2*calc_cnt+1, trim_code[site]);
	//				}
	//				if(fastBin()) return( msSiteStat( MS_ALL ) );

	//			}// end for(int calc_cnt = 0; calc_cnt < 32; calc_cnt++) 
	//		}//end FOR_EACH_SITE()
	//		if(fastBin()) return( msSiteStat( MS_ALL ) );
	//		DSIndex+=64;
	//		SetSubTestNumber(SubTestNmbr[DSIndex]);
	//	}

		//Verify actual SIM result matches calculation
		//BG_MSB_sim
		FOR_EACH_SITE(site)
			ms_trim_cfg0[site].b.vbg = part_data[site].VBG_code;
		serial.write(ms_trim_cfg0);
		serial.run();
		lwait(bg_wait);
		apu12mv( NC0_APU6_GP, 30, 13.0);
		groupgetresults( results, NUM_SITES );
		msLogResultAll(DSIndex++, results );	
		if(fastBin()) return( msSiteStat( MS_ALL ) );

		FOR_EACH_SITE(site)
		{
			BG_POST_SIM_Delta[site] = results[site].value - bg_target;
			msLogResult(site, DSIndex, BG_POST_SIM_Delta[site] * 1000 );
		}

		DSIndex++;
		SetSubTestNumber(SubTestNmbr[DSIndex]);
		
		serial.read(tmMap.trim_cfg0);	
		serial.run();
		serial.dequeue(temp_read_result);

		tmMap.ana_test0.b.amux_en = 0;					//Disable AMUX0
		serial.write(tmMap.ana_test0); 
		tmMap.ana_test2.b.asel_vbg = 0;					//Turn off the Mux VBG
		serial.write(tmMap.ana_test2); 
		serial.run();
		lwait(500);
			
		apu12set( NC0_APU6_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );

		FOR_EACH_SITE(site)
		{
			BG_Test_Time[site] = ltime(0);
		}
		
	}
	else
	{
		DSIndex = DSIndex + 71; //Skip ADC VBB testing data logs
		SetSubTestNumber( SubTestNmbr[DSIndex] );
	}
	return SUCCESS;
}
int	CSA_TRIM_SIM( ONOFF enable_or_disable, double csa_target, int &DSIndex, int csa_wait, double CSA_Test_Time[NUM_SITES] )
{
	if( enable_or_disable == Enable )
	{
		RESULTS_STR	results[NUM_SITES];

		int			calc_cnt,
					trim_code[NUM_SITES],
					site = 0,
					loop_count = 0,
					i = 0;

		//double		sim_csa[8][NUM_SITES],			// holds VSENSE for each major carry bit
		double		trim_error[NUM_SITES],
					sim_error[NUM_SITES],
					calc_value[NUM_SITES][128],
					CSA_Delta[NUM_SITES],
					CSA_POST_SIM_Delta[NUM_SITES];

		//   __   _____ ___ _  _ ___ ___   _       _         ___ ___ __  __ ___ 
		//   \ \ / / __| __| \| / __| __| | |_ _ _(_)_ __   / __|_ _|  \/  / __|
		//    \ V /\__ \ _|| .` \__ \ _|  |  _| '_| | '  \  \__ \| || |\/| \__ \
		//     \_/ |___/___|_|\_|___/___|  \__|_| |_|_|_|_| |___/___|_|  |_|___/

		mark(0);

		serial.write(0x84, 0xFEED);
		serial.write(0x84, 0xDACE); 
		serial.run();
		lwait(10 MSEC);

		serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
		serial.run();
		serial.dequeue(temp_read_result);

		cbitclose(	CBIT_12_Disconnect_SENP_and_SENN_from_DPINs_and_connect_to_other_resources,
					CBIT_20_Connect_QMS_to_NC0,
					CBIT_62_Connect_APU_to_SENN_and_APU_to_SENP);

		qmsset( QMSB_GP, QMS_2V, QMS_10KHZ );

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

		tmMap.sag_cfg.b.csa_gain = 0;						//Set the CSA gain to 10 instead of 20
		serial.write(tmMap.sag_cfg);
		serial.run();

		FOR_EACH_SITE(site)
			ms_trim_cfg0[site].b.vbg = part_data[site].VBG_code;
		serial.write(ms_trim_cfg0);
		serial.run();

		serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
		serial.run();
		serial.dequeue(temp_read_result);

		apu12set( SENP_OUTC_APU12_GP , APU12_FV, 0.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI ); //Set the voltage to the comparator to be about half of the voltage of the signal
		apu12set( SENN_APU13_GP , APU12_FV, 0.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI ); //Set the voltage to the comparator to be about half of the voltage of the signal

		cbitopen(CBIT_7_GND_to_SENN_Need_to_close_CBIT_12_as_Well);
		lwait(3 MSEC);

		qmsmv( QMSB_GP, QMS_PREC, 40, 13.0 );
		groupgetresults( results, NUM_SITES );
		msLogResultAll(DSIndex++, results );

		FOR_EACH_SITE(site)
		{
			CSA_Delta[site] = results[site].value - csa_target;
			msLogResult(site, DSIndex, CSA_Delta[site] * 1000 );
		}

		DSIndex++;
		SetSubTestNumber(SubTestNmbr[DSIndex]);
	
		for( calc_cnt = 1; calc_cnt < 128; calc_cnt++ )	
		{
			tmMap.trim_cfg1.b.csa = calc_cnt;			// 7-bit trim for Current sense Amplifier	
			serial.write(tmMap.trim_cfg1);
			serial.run(); 
			lwait(500);
	
			qmsmv( QMSB_GP, QMS_PREC, 40, 13.0 );
			groupgetresults( results, NUM_SITES );
			msLogResultAll(DSIndex++, results );
	
			FOR_EACH_SITE(site)	// Store all of the CSA values
			{
				if (calc_cnt == 0)
				{
					trim_error[site] = results[site].value - csa_target;			// initialize error
					trim_code[site] = 0;											// initialize trim choice
				}
	
				calc_value[site][calc_cnt] = results[site].value;
	
				// Now calculate the best trim code
				sim_error[site] = (calc_value[site][calc_cnt] - csa_target);
	
				if (fabs(sim_error[site]) < fabs(trim_error[site]))	
				{
					trim_code[site] = calc_cnt;
					trim_error[site] = fabs(sim_error[site]);
				}
	
				if(calc_cnt == 127)	
					{
						//Store temporarily, these will be burned into EEPROM in trim_burn.cpp
						part_data[site].csa_code = trim_code[site];
						part_data[site].csa_trim = trim_code[site];				//binary code   RLEV TODO: update with actual PLL bit positions 
						ms_trim_cfg1[site].b.csa = trim_code[site];				//The chosen trim code will remain in this register now, 
	
						msLogResult(site, DSIndex, trim_code[site] );
					}
			}	// End of FOR_EACH_SITE
		}	// End of for( calc_cnt = 0; calc_cnt < 128; calc_cnt++ )

		DSIndex++;
		SetSubTestNumber(SubTestNmbr[DSIndex]);
	
		////Verify actual SIM result matches calculation
		////CSA Post SIM

		FOR_EACH_SITE(site)
			ms_trim_cfg1[site].b.csa = part_data[site].csa_code;
		serial.write(ms_trim_cfg1);
		serial.run();
	
		lwait(csa_wait);
		qmsmv( QMSB_GP, QMS_PREC, 40, 13.0 );
		groupgetresults( results, NUM_SITES );
		msLogResultAll(DSIndex++, results );
		if(fastBin()) return( msSiteStat( MS_ALL ) );

		FOR_EACH_SITE(site)
		{
			CSA_POST_SIM_Delta[site] = results[site].value - csa_target;
			msLogResult(site, DSIndex, CSA_POST_SIM_Delta[site] * 1000 );
		}

		DSIndex++;
		SetSubTestNumber(SubTestNmbr[DSIndex]);

// Cleanup

		tmMap.dft_ctrl0.b.nc0_dft_en = 0;					//Disable NC0
		serial.write(tmMap.dft_ctrl0);
		tmMap.ana_test0.b.amux_en = 0;						//Enable AMUX0
		serial.write(tmMap.ana_test0); 
		tmMap.ana_test0.b.ipd_tmux = 0;						//Mux out CSA to the AMUX0
		serial.write(tmMap.ana_test0); 
		tmMap.ana_test2.b.asel_ipd = 0;						//Analog mux selection for IPD
		serial.write(tmMap.ana_test2); 
		serial.run();

		cbitclose(CBIT_7_GND_to_SENN_Need_to_close_CBIT_12_as_Well);
		lwait(3 MSEC);

		apu12set( SENP_OUTC_APU12_GP , APU12_OFF, 0.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI ); //Set the voltage to the comparator to be about half of the voltage of the signal
		apu12set( SENN_APU13_GP , APU12_OFF, 0.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI ); //Set the voltage to the comparator to be about half of the voltage of the signal

		qmsset( QMSB_GP, QMS_OFF, QMS_10KHZ );

		cbitopen(	CBIT_20_Connect_QMS_to_NC0,
					CBIT_62_Connect_APU_to_SENN_and_APU_to_SENP);
		lwait(3 MSEC);

		FOR_EACH_SITE(site)
		{
			CSA_Test_Time[site] = ltime(0);
		}
	}


	else
	{
		DSIndex+=130;
		SetSubTestNumber(SubTestNmbr[DSIndex]);
	}
	return SUCCESS;
}
int	IREF_TRIM_SIM( ONOFF enable_or_disable, double iref_target, int &DSIndex, int iref_wait, double IREF_Test_Time[NUM_SITES])
{
	if( enable_or_disable == Enable )
	{
		mark(0);
		RESULTS_STR	results[NUM_SITES];

		int			calc_cnt,
					trim_code[NUM_SITES],
					site,
					loop_count = 0,
					i = 0;

		double		sim_iref[16][NUM_SITES],			// holds IBias for each major carry bit
					trim_error[NUM_SITES],
					sim_error[NUM_SITES],
					calc_value[NUM_SITES][128],
					IREF_Delta[NUM_SITES],
					IREF_POST_SIM_Delta[NUM_SITES];

	//		   __   ___  ___     __   __   ___    ___  __          
	//		| |__) |__  |__     |__) |__) |__  __  |  |__) |  |\/| 
	//		| |  \ |___ |       |    |  \ |___     |  |  \ |  |  | 
			             

														//The AMUX are by default setup to come out of NCX
		tmMap.ana_test0.b.amux_en = 1;					//Enable AMUX0
		serial.write(tmMap.ana_test0); 
		tmMap.ana_test2.b.asel_iref = 1;				//Mux out IREF to the AMUX0
		tmMap.ana_test2.b.asel_ibias = 7;
		serial.write(tmMap.ana_test2); 
		FOR_EACH_SITE(site)
			ms_trim_cfg0[site].b.iref = 0x0;			//Make sure that the iref is set to the default of 0 before running the first sim
		serial.write(ms_trim_cfg0);
		serial.run();
		lwait(iref_wait);

		//Readout_IREF(site); //output the writes to the console
		//All_Sims_IREF(site, iref_wait); //run all simulations if needed

		apu12set(NC0_APU6_GP, APU12_FV, 0.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI ); //Set the voltage on NC0 to be 0V to measure the current
		lwait(3 MSEC);
		//apu12set(NC1_APU7_GP, APU12_FV, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI ); //Set the voltage on NC1 to be 0V to measure the current

		apu12mi(NC0_APU6_GP, APU12_MI_1X, 200, 13.0 );
		qmsset( QMSB_GP, QMS_2V, QMS_10KHZ );
		
		//apu12mi(NC1_APU7_GP, APU12_MI_1X, 21, 10.0 );
		groupgetresults( results, NUM_SITES );
		msScaleDataAll ( -1E3, results, NUM_SITES );	// - mA to uA

		FOR_EACH_SITE( site )								
			sim_iref[0][site] = results[site].value;

		//IB_Pretrim
		msLogResultAll( DSIndex++, results );		// IBias pre-trim value				
		if(fastBin()) return( msSiteStat( MS_ALL ) );

		FOR_EACH_SITE(site)
		{
			IREF_Delta[site] = sim_iref[0][site] - iref_target;
			msLogResult(site, DSIndex, IREF_Delta[site] );
		}

		DSIndex++;
		SetSubTestNumber(SubTestNmbr[DSIndex]);

		if(1) //Method for running every sim
		{
			FOR_EACH_SITE(site)
				trim_error[site] = 99;

			DSIndex+=5;
			SetSubTestNumber(SubTestNmbr[DSIndex]);	

			for(int j=1; j<16; j++)
			{
				//Run through all sims
				FOR_EACH_SITE(site)
					ms_trim_cfg0[site].b.iref = j;
				serial.write(ms_trim_cfg0);
				serial.run();
				lwait(iref_wait);
				apu12mi(NC0_APU6_GP, APU12_MI_1X, 1000, 13.0 );
				groupgetresults( results, NUM_SITES );
				msScaleDataAll ( -1E3, results, NUM_SITES );	// - mA to uA
				msLogResultAll(DSIndex++, results );
				FOR_EACH_SITE(site)
					sim_iref[j][site] = results[site].value;

				DSIndex+=1;
				SetSubTestNumber(SubTestNmbr[DSIndex]);				

			}
			for(int j=0; j<16; j++)
			{
				FOR_EACH_SITE(site)
				{
					sim_error[site] = abs(iref_target - sim_iref[j][site]);
					if(sim_error[site] < trim_error[site])
					{
						trim_error[site] = sim_error[site];
						trim_code[site] = j;
					}
				}
			}
			FOR_EACH_SITE(site)
			{
				part_data[site].IREF_code = trim_code[site];
				part_data[site].IREF_trim = trim_code[site];				//binary code   RLEV TODO: update with actual IREF bit positions 
				ms_trim_cfg0[site].b.iref = trim_code[site];				//The chosen trim code will remain in this register now,
				msLogResult(site, DSIndex, trim_code[site]);
			}

			DSIndex++;
			SetSubTestNumber(SubTestNmbr[DSIndex]);

			if(fastBin()) return( msSiteStat( MS_ALL ) );
		}

		if(0) //Turning off because the values that are coming out from the simulations are not coming out consistently or accurately
		{
		//		   __   ___  ___     __           __  
		//		| |__) |__  |__     /__` |  |\/| /__` 
		//		| |  \ |___ |       .__/ |  |  | .__/ 
				
			//IREF_LSB_sim
			FOR_EACH_SITE(site)
				ms_trim_cfg0[site].b.iref = 0x1;
			serial.write(ms_trim_cfg0);
			serial.run();
			lwait(iref_wait);
			apu12mi(NC0_APU6_GP, APU12_MI_1X, 21, 13.0 );
			groupgetresults( results, NUM_SITES );
			msScaleDataAll ( -1E3, results, NUM_SITES );	// - mA to uA
			msLogResultAll(DSIndex++, results );	
			if(fastBin()) return( msSiteStat( MS_ALL ) );

			//IREF_2SB_sim
			FOR_EACH_SITE(site)
			{	
				sim_iref[1][site] = results[site].value;
				ms_trim_cfg0[site].b.iref = 0x2;
			}
			serial.write(ms_trim_cfg0);
			serial.run();
			lwait(iref_wait);
			apu12mi(NC0_APU6_GP, APU12_MI_1X, 21, 10.0 );
			groupgetresults( results, NUM_SITES );
			msScaleDataAll ( -1E3, results, NUM_SITES );	// - mA to uA
			msLogResultAll(DSIndex++, results );	
			if(fastBin()) return( msSiteStat( MS_ALL ) );

			//IREF_3SB_sim
			FOR_EACH_SITE(site)
			{	
				sim_iref[2][site] = results[site].value;
				ms_trim_cfg0[site].b.iref = 0x4;
			}
			serial.write(ms_trim_cfg0);
			serial.run();
			lwait(iref_wait);
			apu12mi(NC0_APU6_GP, APU12_MI_1X, 21, 10.0 );
			groupgetresults( results, NUM_SITES );
			msScaleDataAll ( -1E3, results, NUM_SITES );	// - mA to uA
			msLogResultAll(DSIndex++, results );	
			if(fastBin()) return( msSiteStat( MS_ALL ) );

			//IREF_MSB_sim
			FOR_EACH_SITE(site)
			{	
				sim_iref[3][site] = results[site].value;
				ms_trim_cfg0[site].b.iref = 0x8;
			}
			serial.write(ms_trim_cfg0);
			serial.run();
			lwait(iref_wait);
			apu12mi(NC0_APU6_GP, APU12_MI_1X, 21, 10.0 );
			groupgetresults( results, NUM_SITES );
			msScaleDataAll ( -1E3, results, NUM_SITES );	// - mA to uA
			msLogResultAll(DSIndex++, results );	
			if(fastBin()) return( msSiteStat( MS_ALL ) );

			FOR_EACH_SITE(site)
			{
				sim_iref[4][site] = results[site].value;					//save MSB result from above

				trim_error[site] = fabs(sim_iref[0][site] - iref_target);		// initialize error
				trim_code[site] = 0;										// initialize trim choice
				
				//IREF_Pretrim_Error
				msLogResult(site, DSIndex, trim_error[site] );

				for( calc_cnt = 1; calc_cnt < 16; calc_cnt++ )	
				{
					calc_value[site][calc_cnt] = sim_iref[0][site];

					//determine which bits need to be applied to calculated SIM value
					if((calc_cnt & 0x1) == 0x1)	//if LSB
						calc_value[site][calc_cnt] += (sim_iref[1][site]-sim_iref[0][site]);
					if((calc_cnt & 0x2) == 0x2)	//if 2SB
						calc_value[site][calc_cnt] += (sim_iref[2][site]-sim_iref[0][site]);
					if((calc_cnt & 0x4) == 0x4)	//if 3SB
						calc_value[site][calc_cnt] += (sim_iref[3][site]-sim_iref[0][site]);
					if((calc_cnt & 0x8) == 0x8)	//if MSB
						calc_value[site][calc_cnt] += (sim_iref[4][site]-sim_iref[0][site]);

					sim_error[site] = (calc_value[site][calc_cnt] - iref_target);

					msLogResult(site, DSIndex+2*calc_cnt-1, calc_value[site][calc_cnt] );
					msLogResult(site, DSIndex+2*calc_cnt, sim_error[site] );

					//Update trim code & trim error if current sim value is best
					if(fabs(sim_error[site]) < trim_error[site])	
					{
						trim_code[site] = calc_cnt;						
						trim_error[site] = fabs(sim_error[site]);		
					}

					if(calc_cnt == 15)	
					{
						//Store temporarily, these will be burned into EEPROM in trim_burn.cpp
						part_data[site].IREF_code = trim_code[site];
						part_data[site].IREF_trim = trim_code[site];				//binary code   RLEV TODO: update with actual IREF bit positions 
						ms_trim_cfg0[site].b.iref = trim_code[site];				//The chosen trim code will remain in this register now, 

						msLogResult(site, DSIndex+2*calc_cnt+1, trim_code[site]);
					}
					if(fastBin()) return( msSiteStat( MS_ALL ) );

				}// end for(int calc_cnt = 0; calc_cnt < 16; calc_cnt++) 
			}//end FOR_EACH_SITE()
			if(fastBin()) return( msSiteStat( MS_ALL ) );
			DSIndex+=32;
			SetSubTestNumber(SubTestNmbr[DSIndex]);

		}

		//Verify actual SIM result matches calculation
		//IREF Post SIM
		FOR_EACH_SITE(site)
			ms_trim_cfg0[site].b.iref = part_data[site].IREF_code;
		serial.write(ms_trim_cfg0);
		serial.run();
		lwait(iref_wait);
		apu12mi(NC0_APU6_GP, APU12_MI_1X, 1000, 13.0 );
		groupgetresults( results, NUM_SITES );
		msScaleDataAll ( -1E3, results, NUM_SITES );	// - mA to uA
		msLogResultAll(DSIndex++, results );	
		if(fastBin()) return( msSiteStat( MS_ALL ) );

		serial.read(tmMap.trim_cfg0);	
		serial.run();
		serial.dequeue(temp_read_result);

		tmMap.ana_test0.b.amux_en = 0;					//Disable AMUX0
		serial.write(tmMap.ana_test0); 
		tmMap.ana_test2.b.asel_vbg = 0;					//Turn off the Mux IREF
		serial.write(tmMap.ana_test2); 
		serial.run();
		lwait(500);

		apu12set(NC0_APU6_GP, APU12_OFF, 0.0, APU12_30V, APU12_100UA, APU12_PIN_TO_VI );

		FOR_EACH_SITE(site)
		{
			IREF_POST_SIM_Delta[site] = results[site].value - iref_target;
			msLogResult(site, DSIndex, IREF_POST_SIM_Delta[site]);
		}

		DSIndex++;
		SetSubTestNumber(SubTestNmbr[DSIndex]);

		FOR_EACH_SITE(site)
		{
			IREF_Test_Time[site] = ltime(0);
		}

	}
	else
	{
		DSIndex = DSIndex + 38; //Skip ADC VBB testing data logs
		SetSubTestNumber( SubTestNmbr[DSIndex] );
	}

	return SUCCESS;
}
int	PLL_TRIM_SIM( ONOFF enable_or_disable, double pll_target, int &DSIndex, int pll_wait, double PLL_Test_Time[NUM_SITES] ) //WIP
{
	if( enable_or_disable == Enable )
	{
		mark(0);

		RESULTS_STR	ontime[129][NUM_SITES],
					offtime[129][NUM_SITES],
					freq_calc[129][NUM_SITES];

		int			trim_code[NUM_SITES],
					site = 0,
					loop_count = 0,
					i = 0;

		double		sim_pll_osc[129][NUM_SITES],			// holds PLL Ref (fine) for each major carry bit
					trim_error[NUM_SITES],
					sim_error[NUM_SITES],
					PLL_Delta[NUM_SITES],
					PLL_POST_SIM_Delta[NUM_SITES];

	                                                                              
	//		 __   __   __       /     __                __   __   ___    ___  __          
	//		|__) /  ` /  \     /     |__) |    |       |__) |__) |__  __  |  |__) |  |\/| 
	//		|  \ \__, \__/    /      |    |___ |___    |    |  \ |___     |  |  \ |  |  | 
			                                                                              			       

		//Readout_PLL(site);
		if(0)
		{
			serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
			serial.run();
			serial.dequeue(temp_read_result);
		}
			
		//OSC REF bits = 0, note VBG & IREF code from above still stored in ms_trim_cfg0, do not overwrite those bits.
		FOR_EACH_SITE(site)
		{
			ms_trim_cfg0[site].b.pll_n = 7;			//Coarse Trim Freq = N x 3.125Mhz; //Need to make sure that the divider is set to 16 for the calculations below. Also make sure to connect the buffer and comp to DPIN 9
			ms_trim_cfg0[site].b.rco_iosc = 0x0;	//fine trim = 0;
		}
		serial.write(ms_trim_cfg0);
		//serial.run();
		//Readout_PLL(site);

		tmMap.ana_test0.b.amux_en = 0;				//Disable AMUX0
		serial.write(tmMap.ana_test0);
		//serial.run();
		//Readout_PLL(site);

		tmMap.dft_ctrl0.b.nc0_dft_en = 1;			//Enabled DMUX0 (NC0)
		serial.write(tmMap.dft_ctrl0);
		//serial.run();
		//Readout_PLL(site);

		tmMap.dft_dmux.b.dmux0_sel = 2;				//application clock divided by 16
		//tmMap.dft_dmux.b.dmux0_sel = 64;			//digital input: atm_pll_clk_ai,
		serial.write(tmMap.dft_dmux);
		//serial.run();
		//Readout_PLL(site);

		tmMap.ana_test1.b.clk_sel = 1;				//1 = pll_clk/10
		serial.write(tmMap.ana_test1);
		//serial.run();
		//Readout_PLL(site);

		//Select PLL or RCO clock //This seems to knock the part out of test mode
		tmMap.clkm_ctrl.b.app_clk_sel = 1;				// Choose PLL clock=1 , not RCO clock=2
		serial.write(tmMap.clkm_ctrl);
		serial.run();
		//Readout_PLL(site); //Reads out the tm writes from the part to make sure that they went through

		apu12set( LSCOMPIN_OUTB_APU11_GP , APU12_FV, 1.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI ); //Set the voltage to the comparator to be about half of the voltage of the signal
		lwait( 1 MSEC );

		cbitclose(	CBIT_19_Connect_NC0BUF_to_NC0_and_Disconnect_APU_and_Connect_QMS_to_nFLT_if_CBIT_16_is_on,	//Connect DPIN to NC0
					CBIT_45_Connect_to_comparator_and_disconnect_DPIN_from_NC0BUF );							//Connect DPIN to comparator

		lwait(pll_wait);

		qtmumode( QTMU_GP, QTMU_TIMER, QTMU_ARMOUTOFF );
		dpinrcvset("NC0", DPIN_RCV_IO, 2.0, 1.0, MS_ALL );	
		qtmustart(QTMU_GP, "NC0", QTMU_RCVL, QTMU_POS, 0, 200, 0.0 );	//Measure the ON time
		qtmustop(QTMU_GP, "NC0", QTMU_RCVL, QTMU_NEG, 0, 200, 0.0 );	//

		qtmuarm( QTMU_GP, "AUTO", 100, QTMU_EDGE, QTMU_POS );
		lwait(pll_wait);
		qtmumt( QTMU_GP, QTMU_READTIME, 400 , -1, -1, 1 ); //Measure ON time
		groupgetresults(ontime[0], NUM_SITES);
		msLogResultAll( DSIndex++, ontime[0] );		// PLL Ref pre-trim value	

		qtmumode( QTMU_GP, QTMU_TIMER, QTMU_ARMOUTOFF );
		dpinrcvset("NC0", DPIN_RCV_IO, 2.0, 1.0, MS_ALL );	
		qtmustart(QTMU_GP, "NC0", QTMU_RCVL, QTMU_NEG, 0, 200, 0.0 );	//Measure the OFF time
		qtmustop(QTMU_GP, "NC0", QTMU_RCVL, QTMU_POS, 0, 200, 0.0 );	

		qtmuarm( QTMU_GP, "AUTO", 1, QTMU_EDGE, QTMU_POS );
		lwait(pll_wait);
		qtmumt( QTMU_GP, QTMU_READTIME, 400 , -1, -1, 1 ); //Measure OFF time
		groupgetresults(offtime[0], NUM_SITES);
		msLogResultAll( DSIndex++, offtime[0] );		// PLL Ref pre-trim value	

		FOR_EACH_SITE(site)
		{
			freq_calc[0][site].value = (1/((offtime[0][site].value + ontime[0][site].value)*1E-3)) * 16; //Calculate the frequency in MHz
			sim_pll_osc[0][site] = freq_calc[0][site].value;
			msLogResult(site, DSIndex, freq_calc[0][site].value );
		}
		if(fastBin()) return( msSiteStat( MS_ALL ) );
		DSIndex++;
		SetSubTestNumber(SubTestNmbr[DSIndex]);

		FOR_EACH_SITE(site)
		{
			PLL_Delta[site] = freq_calc[0][site].value - pll_target;
			msLogResult(site, DSIndex, PLL_Delta[site] );
		}

		DSIndex++;
		SetSubTestNumber(SubTestNmbr[DSIndex]);

		//else
		//{
		//	DSIndex+=1;
		//	SetSubTestNumber(SubTestNmbr[DSIndex]);
		//}

		//		 __   __   __       /     __                __           __                   
		//		|__) /  ` /  \     /     |__) |    |       /__` |  |\/| /__`                  
		//		|  \ \__, \__/    /      |    |___ |___    .__/ |  |  | .__/                  
		//		
		//PLL_LSB_sim//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
		if(1) // measure all PLL codes
		{
			DSIndex+=8;
			SetSubTestNumber(SubTestNmbr[DSIndex]);

			for(int i=1; i<64; i++)
			{

				FOR_EACH_SITE(site)
					ms_trim_cfg0[site].b.rco_iosc = i;	
				serial.write(ms_trim_cfg0);
				serial.run();
				lwait(pll_wait);

				qtmumode( QTMU_GP, QTMU_TIMER, QTMU_ARMOUTOFF );
				dpinrcvset("NC0", DPIN_RCV_IO, 1.5, 1.0, MS_ALL );	
				qtmustart(QTMU_GP, "NC0", QTMU_RCVL, QTMU_POS, 0, 200, 0.0 );	//Measure the ON time
				qtmustop(QTMU_GP, "NC0", QTMU_RCVL, QTMU_NEG, 0, 200, 0.0 );	//

				qtmuarm( QTMU_GP, "AUTO", 20, QTMU_EDGE, QTMU_POS );
				lwait(pll_wait);
				qtmumt( QTMU_GP, QTMU_READTIME, 400 , -1, -1, 1 ); //Measure ON time
				groupgetresults(ontime[i], NUM_SITES);

				qtmumode( QTMU_GP, QTMU_TIMER, QTMU_ARMOUTOFF );
				dpinrcvset("NC0", DPIN_RCV_IO, 1.5, 1.0, MS_ALL );	
				qtmustart(QTMU_GP, "NC0", QTMU_RCVH, QTMU_NEG, 0, 200, 0.0 );	//Measure the OFF time
				qtmustop(QTMU_GP, "NC0", QTMU_RCVH, QTMU_POS, 0, 200, 0.0 );	

				qtmuarm( QTMU_GP, "AUTO", 20, QTMU_EDGE, QTMU_POS );
				lwait(pll_wait);
				qtmumt( QTMU_GP, QTMU_READTIME, 400 , -1, -1, 1 ); //Measure OFF time
				groupgetresults(offtime[i], NUM_SITES);

				FOR_EACH_SITE(site)
				{
					freq_calc[i][site].value = (1/((offtime[i][site].value + ontime[i][site].value)*1E-3)) * 16; //Calculate the frequency in MHz

					if(freq_calc[i][site].value <= 10) //Catch if the part fell out of test mode
						lwait(1 MSEC);
					if(freq_calc[i][site].value >= 45)
						lwait(1 MSEC);

					sim_pll_osc[i][site] = freq_calc[i][site].value;
				}
				if(fastBin()) return( msSiteStat( MS_ALL ) );
				//DSIndex++;
				//SetSubTestNumber(SubTestNmbr[DSIndex]);
			}
			for(int i=127; i>63; i--)
			{

				FOR_EACH_SITE(site)
					ms_trim_cfg0[site].b.rco_iosc = i;	
				serial.write(ms_trim_cfg0);
				serial.run();
				lwait(pll_wait);

				qtmumode( QTMU_GP, QTMU_TIMER, QTMU_ARMOUTOFF );
				dpinrcvset("NC0", DPIN_RCV_IO, 1.5, 1.0, MS_ALL );	
				qtmustart(QTMU_GP, "NC0", QTMU_RCVL, QTMU_POS, 0, 200, 0.0 );	//Measure the ON time
				qtmustop(QTMU_GP, "NC0", QTMU_RCVL, QTMU_NEG, 0, 200, 0.0 );	//

				qtmuarm( QTMU_GP, "AUTO", 20, QTMU_EDGE, QTMU_POS );
				lwait(pll_wait);
				qtmumt( QTMU_GP, QTMU_READTIME, 400 , -1, -1, 1 ); //Measure ON time
				groupgetresults(ontime[i], NUM_SITES);

				qtmumode( QTMU_GP, QTMU_TIMER, QTMU_ARMOUTOFF );
				dpinrcvset("NC0", DPIN_RCV_IO, 1.5, 1.0, MS_ALL );	
				qtmustart(QTMU_GP, "NC0", QTMU_RCVH, QTMU_NEG, 0, 200, 0.0 );	//Measure the OFF time
				qtmustop(QTMU_GP, "NC0", QTMU_RCVH, QTMU_POS, 0, 200, 0.0 );	

				qtmuarm( QTMU_GP, "AUTO", 20, QTMU_EDGE, QTMU_POS );
				lwait(pll_wait);
				qtmumt( QTMU_GP, QTMU_READTIME, 400 , -1, -1, 1 ); //Measure OFF time
				groupgetresults(offtime[i], NUM_SITES);

				FOR_EACH_SITE(site)
				{
					freq_calc[i][site].value = (1/((offtime[i][site].value + ontime[i][site].value)*1E-3)) * 16; //Calculate the frequency in MHz

					if(freq_calc[i][site].value <= 10) //Catch if the part fell out of test mode
						lwait(1 MSEC);
					if(freq_calc[i][site].value >= 45)
						lwait(1 MSEC);

					sim_pll_osc[i][site] = freq_calc[i][site].value;

					if(freq_calc[i][site].value > 40)
					{
						lwait(pll_wait);

						qtmumode( QTMU_GP, QTMU_TIMER, QTMU_ARMOUTOFF );
						dpinrcvset("NC0", DPIN_RCV_IO, 1.5, 1.0, MS_ALL );	
						qtmustart(QTMU_GP, "NC0", QTMU_RCVL, QTMU_POS, 0, 200, 0.0 );	//Measure the ON time
						qtmustop(QTMU_GP, "NC0", QTMU_RCVL, QTMU_NEG, 0, 200, 0.0 );	//

						qtmuarm( QTMU_GP, "AUTO", 100, QTMU_EDGE, QTMU_POS );
						lwait(pll_wait);
						qtmumt( QTMU_GP, QTMU_READTIME, 400 , -1, -1, 1 ); //Measure ON time
						groupgetresults(ontime[i], NUM_SITES);

						qtmumode( QTMU_GP, QTMU_TIMER, QTMU_ARMOUTOFF );
						dpinrcvset("NC0", DPIN_RCV_IO, 1.5, 1.0, MS_ALL );	
						qtmustart(QTMU_GP, "NC0", QTMU_RCVH, QTMU_NEG, 0, 200, 0.0 );	//Measure the OFF time
						qtmustop(QTMU_GP, "NC0", QTMU_RCVH, QTMU_POS, 0, 200, 0.0 );	

						qtmuarm( QTMU_GP, "AUTO", 1, QTMU_EDGE, QTMU_POS );
						lwait(pll_wait);
						qtmumt( QTMU_GP, QTMU_READTIME, 400 , -1, -1, 1 ); //Measure OFF time
						groupgetresults(offtime[i], NUM_SITES);
					}

				}
				if(fastBin()) return( msSiteStat( MS_ALL ) );
				//DSIndex++;
				//SetSubTestNumber(SubTestNmbr[DSIndex]);
			}

			for(int i=1; i<128; i++)
			{
				FOR_EACH_SITE(site)
				{
					msLogResult(site, DSIndex, freq_calc[i][site].value );
				}
				DSIndex+=2;
				SetSubTestNumber(SubTestNmbr[DSIndex]);
			}

			FOR_EACH_SITE(site)
				trim_error[site] = 99;

			for(int j=0; j<128; j++)
			{
				FOR_EACH_SITE(site)
				{
					sim_error[site] = abs(pll_target - freq_calc[j][site].value);
					if(sim_error[site] < trim_error[site])
					{
						trim_error[site] = sim_error[site];
						trim_code[site] = j;
					}
				}
			}
			FOR_EACH_SITE(site)
			{
				part_data[site].RCO_code = trim_code[site];
				part_data[site].RCO_trim = trim_code[site];					//binary code   RLEV TODO: update with actual PLL bit positions 
				ms_trim_cfg0[site].b.rco_iosc = trim_code[site];			//The chosen trim code will remain in this register now, 
				msLogResult(site, DSIndex, trim_code[site]);
			}

		DSIndex++;
		SetSubTestNumber(SubTestNmbr[DSIndex]);

		}

		//if(0) //turning off mode where we only measure major carries and calculate the trim because it's not consistent
		//{
		//	FOR_EACH_SITE(site)
		//		ms_trim_cfg0[site].b.rco_iosc = 0x1;	
		//	serial.write(ms_trim_cfg0);
		//	serial.run();
		//	lwait(pll_wait);

		//	qtmuarm( QTMU_GP, "AUTO", 100, QTMU_EDGE, QTMU_POS );
		//	lwait(pll_wait);
		//	qtmumt( QTMU_GP, QTMU_READTIME, 400 , -1, -1, 1 ); //Measure ON time
		//	groupgetresults(ontime[1], NUM_SITES);

		//	qtmumode( QTMU_GP, QTMU_TIMER, QTMU_ARMOUTOFF );
		//	dpinrcvset("NC0", DPIN_RCV_IO, 2.0, 1.0, MS_ALL );	
		//	qtmustart(QTMU_GP, "NC0", QTMU_RCVL, QTMU_NEG, 0, 200, 0.0 );	//Measure the OFF time
		//	qtmustop(QTMU_GP, "NC0", QTMU_RCVL, QTMU_POS, 0, 200, 0.0 );	

		//	qtmuarm( QTMU_GP, "AUTO", 1, QTMU_EDGE, QTMU_POS );
		//	lwait(pll_wait);
		//	qtmumt( QTMU_GP, QTMU_READTIME, 400 , -1, -1, 1 ); //Measure OFF time
		//	groupgetresults(offtime[1], NUM_SITES);

		//	FOR_EACH_SITE(site)
		//	{
		//		freq_calc[1][site].value = (1/((offtime[1][site].value + ontime[1][site].value)*1E-3)) * 16; //Calculate the frequency in MHz
		//		msLogResult(site, DSIndex, freq_calc[1][site].value );
		//		sim_pll_osc[1][site] = freq_calc[1][site].value;
		//	}
		//	if(fastBin()) return( msSiteStat( MS_ALL ) );
		//	DSIndex++;
		//	SetSubTestNumber(SubTestNmbr[DSIndex]);

		//	//PLL_2SB_sim//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
		//	FOR_EACH_SITE(site)
		//	{	
		//		ms_trim_cfg0[site].b.rco_iosc = 0x2;	
		//	}
		//	serial.write(ms_trim_cfg0);
		//	serial.run();
		//	lwait(pll_wait);

		//	qtmuarm( QTMU_GP, "AUTO", 100, QTMU_EDGE, QTMU_POS );
		//	lwait(pll_wait);
		//	qtmumt( QTMU_GP, QTMU_READTIME, 400 , -1, -1, 1 ); //Measure ON time
		//	groupgetresults(ontime[2], NUM_SITES);

		//	qtmumode( QTMU_GP, QTMU_TIMER, QTMU_ARMOUTOFF );
		//	dpinrcvset("NC0", DPIN_RCV_IO, 2.0, 1.0, MS_ALL );	
		//	qtmustart(QTMU_GP, "NC0", QTMU_RCVL, QTMU_NEG, 0, 200, 0.0 );	//Measure the OFF time
		//	qtmustop(QTMU_GP, "NC0", QTMU_RCVL, QTMU_POS, 0, 200, 0.0 );	

		//	qtmuarm( QTMU_GP, "AUTO", 1, QTMU_EDGE, QTMU_POS );
		//	lwait(pll_wait);
		//	qtmumt( QTMU_GP, QTMU_READTIME, 400 , -1, -1, 1 ); //Measure OFF time
		//	groupgetresults(offtime[2], NUM_SITES);

		//	FOR_EACH_SITE(site)
		//	{
		//		freq_calc[2][site].value = (1/((offtime[2][site].value + ontime[2][site].value)*1E-3)) * 16; //Calculate the frequency in MHz
		//		msLogResult(site, DSIndex, freq_calc[2][site].value );
		//		sim_pll_osc[2][site] = freq_calc[2][site].value;
		//	}
		//	if(fastBin()) return( msSiteStat( MS_ALL ) );
		//	DSIndex++;
		//	SetSubTestNumber(SubTestNmbr[DSIndex]);

		//	//PLL_3SB_sim//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
		//	FOR_EACH_SITE(site)
		//	{	
		//		ms_trim_cfg0[site].b.rco_iosc = 0x4;	
		//	}
		//	serial.write(ms_trim_cfg0);
		//	serial.run();
		//	lwait(pll_wait);

		//	qtmuarm( QTMU_GP, "AUTO", 100, QTMU_EDGE, QTMU_POS );
		//	lwait(pll_wait);
		//	qtmumt( QTMU_GP, QTMU_READTIME, 400 , -1, -1, 1 ); //Measure ON time
		//	groupgetresults(ontime[3], NUM_SITES);

		//	qtmumode( QTMU_GP, QTMU_TIMER, QTMU_ARMOUTOFF );
		//	dpinrcvset("NC0", DPIN_RCV_IO, 2.0, 1.0, MS_ALL );	
		//	qtmustart(QTMU_GP, "NC0", QTMU_RCVL, QTMU_NEG, 0, 200, 0.0 );	//Measure the OFF time
		//	qtmustop(QTMU_GP, "NC0", QTMU_RCVL, QTMU_POS, 0, 200, 0.0 );	

		//	qtmuarm( QTMU_GP, "AUTO", 1, QTMU_EDGE, QTMU_POS );
		//	lwait(pll_wait);
		//	qtmumt( QTMU_GP, QTMU_READTIME, 400 , -1, -1, 1 ); //Measure OFF time
		//	groupgetresults(offtime[3], NUM_SITES);

		//	FOR_EACH_SITE(site)
		//	{
		//		freq_calc[3][site].value = (1/((offtime[3][site].value + ontime[3][site].value)*1E-3)) * 16; //Calculate the frequency in MHz
		//		msLogResult(site, DSIndex, freq_calc[3][site].value );
		//		sim_pll_osc[3][site] = freq_calc[3][site].value;
		//	}
		//	if(fastBin()) return( msSiteStat( MS_ALL ) );
		//	DSIndex++;
		//	SetSubTestNumber(SubTestNmbr[DSIndex]);

		//	//PLL_4SB_sim//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
		//	FOR_EACH_SITE(site)
		//	{	
		//		ms_trim_cfg0[site].b.rco_iosc = 0x8;	
		//	}
		//	serial.write(ms_trim_cfg0);
		//	serial.run();
		//	lwait(pll_wait);

		//	qtmuarm( QTMU_GP, "AUTO", 100, QTMU_EDGE, QTMU_POS );
		//	lwait(pll_wait);
		//	qtmumt( QTMU_GP, QTMU_READTIME, 400 , -1, -1, 1 ); //Measure ON time
		//	groupgetresults(ontime[4], NUM_SITES);

		//	qtmumode( QTMU_GP, QTMU_TIMER, QTMU_ARMOUTOFF );
		//	dpinrcvset("NC0", DPIN_RCV_IO, 2.0, 1.0, MS_ALL );	
		//	qtmustart(QTMU_GP, "NC0", QTMU_RCVL, QTMU_NEG, 0, 200, 0.0 );	//Measure the OFF time
		//	qtmustop(QTMU_GP, "NC0", QTMU_RCVL, QTMU_POS, 0, 200, 0.0 );	

		//	qtmuarm( QTMU_GP, "AUTO", 1, QTMU_EDGE, QTMU_POS );
		//	lwait(pll_wait);
		//	qtmumt( QTMU_GP, QTMU_READTIME, 400 , -1, -1, 1 ); //Measure OFF time
		//	groupgetresults(offtime[4], NUM_SITES);

		//	FOR_EACH_SITE(site)
		//	{
		//		freq_calc[4][site].value = (1/((offtime[4][site].value + ontime[4][site].value)*1E-3)) * 16; //Calculate the frequency in MHz
		//		msLogResult(site, DSIndex, freq_calc[4][site].value );
		//		sim_pll_osc[4][site] = freq_calc[4][site].value;
		//	}
		//	if(fastBin()) return( msSiteStat( MS_ALL ) );
		//	DSIndex++;
		//	SetSubTestNumber(SubTestNmbr[DSIndex]);

		//	//PLL_5SB_sim//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
		//	FOR_EACH_SITE(site)
		//	{	
		//		ms_trim_cfg0[site].b.rco_iosc = 0x10;	
		//	}
		//	serial.write(ms_trim_cfg0);
		//	serial.run();
		//	lwait(pll_wait);

		//	qtmuarm( QTMU_GP, "AUTO", 100, QTMU_EDGE, QTMU_POS );
		//	lwait(pll_wait);
		//	qtmumt( QTMU_GP, QTMU_READTIME, 400 , -1, -1, 1 ); //Measure ON time
		//	groupgetresults(ontime[5], NUM_SITES);

		//	qtmumode( QTMU_GP, QTMU_TIMER, QTMU_ARMOUTOFF );
		//	dpinrcvset("NC0", DPIN_RCV_IO, 2.0, 1.0, MS_ALL );	
		//	qtmustart(QTMU_GP, "NC0", QTMU_RCVL, QTMU_NEG, 0, 200, 0.0 );	//Measure the OFF time
		//	qtmustop(QTMU_GP, "NC0", QTMU_RCVL, QTMU_POS, 0, 200, 0.0 );	

		//	qtmuarm( QTMU_GP, "AUTO", 1, QTMU_EDGE, QTMU_POS );
		//	lwait(pll_wait);
		//	qtmumt( QTMU_GP, QTMU_READTIME, 400 , -1, -1, 1 ); //Measure OFF time
		//	groupgetresults(offtime[5], NUM_SITES);

		//	FOR_EACH_SITE(site)
		//	{
		//		freq_calc[5][site].value = (1/((offtime[5][site].value + ontime[5][site].value)*1E-3)) * 16; //Calculate the frequency in MHz
		//		msLogResult(site, DSIndex, freq_calc[5][site].value );
		//		sim_pll_osc[5][site] = freq_calc[5][site].value;
		//	}	
		//	if(fastBin()) return( msSiteStat( MS_ALL ) );
		//	DSIndex++;
		//	SetSubTestNumber(SubTestNmbr[DSIndex]);

		//	//PLL_6SB_sim//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
		//	FOR_EACH_SITE(site)
		//	{	
		//		ms_trim_cfg0[site].b.rco_iosc = 0x20;	
		//	}
		//	serial.write(ms_trim_cfg0);
		//	serial.run();
		//	lwait(pll_wait);

		//	qtmuarm( QTMU_GP, "AUTO", 100, QTMU_EDGE, QTMU_POS );
		//	lwait(pll_wait);
		//	qtmumt( QTMU_GP, QTMU_READTIME, 400 , -1, -1, 1 ); //Measure ON time
		//	groupgetresults(ontime[6], NUM_SITES);

		//	qtmumode( QTMU_GP, QTMU_TIMER, QTMU_ARMOUTOFF );
		//	dpinrcvset("NC0", DPIN_RCV_IO, 2.0, 1.0, MS_ALL );	
		//	qtmustart(QTMU_GP, "NC0", QTMU_RCVL, QTMU_NEG, 0, 200, 0.0 );	//Measure the OFF time
		//	qtmustop(QTMU_GP, "NC0", QTMU_RCVL, QTMU_POS, 0, 200, 0.0 );	

		//	qtmuarm( QTMU_GP, "AUTO", 1, QTMU_EDGE, QTMU_POS );
		//	lwait(pll_wait);
		//	qtmumt( QTMU_GP, QTMU_READTIME, 400 , -1, -1, 1 ); //Measure OFF time
		//	groupgetresults(offtime[6], NUM_SITES);

		//	FOR_EACH_SITE(site)
		//	{
		//		freq_calc[6][site].value = (1/((offtime[6][site].value + ontime[6][site].value)*1E-3)) * 16; //Calculate the frequency in MHz
		//		msLogResult(site, DSIndex, freq_calc[6][site].value );
		//		sim_pll_osc[6][site] = freq_calc[6][site].value;
		//	}
		//	if(fastBin()) return( msSiteStat( MS_ALL ) );
		//	DSIndex++;
		//	SetSubTestNumber(SubTestNmbr[DSIndex]);

		//	//PLL_MSB_sim//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
		//	FOR_EACH_SITE(site)
		//	{	
		//		ms_trim_cfg0[site].b.rco_iosc = 0x00;
		//	}
		//	serial.write(ms_trim_cfg0);
		//	serial.run();
		//	lwait(2 MSEC); // sometimes gets knocked out of test mode if you don't write a value of 0 before writing the highest trim bit

		//	FOR_EACH_SITE(site)
		//	{	
		//		ms_trim_cfg0[site].b.rco_iosc = 0x40;
		//	}
		//	serial.write(ms_trim_cfg0);
		//	serial.run();
		//	lwait(pll_wait);

		//	qtmuarm( QTMU_GP, "AUTO", 100, QTMU_EDGE, QTMU_POS );
		//	lwait(pll_wait);
		//	qtmumt( QTMU_GP, QTMU_READTIME, 400 , -1, -1, 1 ); //Measure ON time
		//	groupgetresults(ontime[7], NUM_SITES);

		//	qtmumode( QTMU_GP, QTMU_TIMER, QTMU_ARMOUTOFF );
		//	dpinrcvset("NC0", DPIN_RCV_IO, 2.0, 1.0, MS_ALL );	
		//	qtmustart(QTMU_GP, "NC0", QTMU_RCVL, QTMU_NEG, 0, 200, 0.0 );	//Measure the OFF time
		//	qtmustop(QTMU_GP, "NC0", QTMU_RCVL, QTMU_POS, 0, 200, 0.0 );	

		//	qtmuarm( QTMU_GP, "AUTO", 1, QTMU_EDGE, QTMU_POS );
		//	lwait(pll_wait);
		//	qtmumt( QTMU_GP, QTMU_READTIME, 400 , -1, -1, 1 ); //Measure OFF time
		//	groupgetresults(offtime[7], NUM_SITES);

		//	FOR_EACH_SITE(site)
		//	{
		//		freq_calc[7][site].value = (1/((offtime[7][site].value + ontime[7][site].value)*1E-3)) * 16; //Calculate the frequency in MHz
		//		msLogResult(site, DSIndex, freq_calc[7][site].value );
		//		sim_pll_osc[7][site] = freq_calc[7][site].value;
		//	}
		//	if(fastBin()) return( msSiteStat( MS_ALL ) );
		//	DSIndex++;
		//	SetSubTestNumber(SubTestNmbr[DSIndex]);

		//	FOR_EACH_SITE(site)
		//	{
		//		sim_pll_osc[7][site] = freq_calc[7][site].value;						//save MSB result from above

		//		trim_error[site] = fabs(sim_pll_osc[site][0] - pll_target);		// initialize error
		//		trim_code[site] = 0;										// initialize trim choice
		//		
		//		//PLL_Pretrim_Error
		//		msLogResult(site, DSIndex, trim_error[site] );

		//		for( calc_cnt = 1; calc_cnt < 128; calc_cnt++ )	
		//		{
		//			calc_value[site][calc_cnt] = sim_pll_osc[0][site];

		//			//determine which bits need to be applied to calculated SIM value
		//			if((calc_cnt & 0x1) == 0x1)		//if LSB
		//				calc_value[site][calc_cnt] += (sim_pll_osc[1][site]-sim_pll_osc[0][site]);
		//			if((calc_cnt & 0x2) == 0x2)		//if 2SB
		//				calc_value[site][calc_cnt] += (sim_pll_osc[2][site]-sim_pll_osc[0][site]);
		//			if((calc_cnt & 0x4) == 0x4)		//if 3SB
		//				calc_value[site][calc_cnt] += (sim_pll_osc[3][site]-sim_pll_osc[0][site]);
		//			if((calc_cnt & 0x8) == 0x8)		//if 4SB
		//				calc_value[site][calc_cnt] += (sim_pll_osc[4][site]-sim_pll_osc[0][site]);
		//			if((calc_cnt & 0x10) == 0x10)	//if 5SB
		//				calc_value[site][calc_cnt] += (sim_pll_osc[5][site]-sim_pll_osc[0][site]);
		//			if((calc_cnt & 0x20) == 0x20)	//if 6SB
		//				calc_value[site][calc_cnt] += (sim_pll_osc[6][site]-sim_pll_osc[0][site]);
		//			if((calc_cnt & 0x40) == 0x40)	//if MSB
		//				calc_value[site][calc_cnt] += (sim_pll_osc[7][site]-sim_pll_osc[0][site]);	// AJ - was sim_pll_osc[4]

		//			sim_error[site] = (calc_value[site][calc_cnt] - pll_target);

		//			msLogResult(site, DSIndex+2*calc_cnt-1, calc_value[site][calc_cnt] );
		//			msLogResult(site, DSIndex+2*calc_cnt, sim_error[site] );

		//			//Update trim code & trim error if current sim value is best
		//			if(fabs(sim_error[site]) < trim_error[site])	
		//			{
		//				trim_code[site] = calc_cnt;						
		//				trim_error[site] = fabs(sim_error[site]);		
		//			}

		//			if(calc_cnt == 127)	
		//			{
		//				//Store temporarily, these will be burned into EEPROM in trim_burn.cpp
		//				//trim_code[site] = 8; //DELETE THIS LATER, THIS IS A TEMP VALUE					

		//				part_data[site].RCO_code = trim_code[site];
		//				part_data[site].RCO_trim = trim_code[site];					//binary code   RLEV TODO: update with actual PLL bit positions 
		//				ms_trim_cfg0[site].b.rco_iosc = trim_code[site];			//The chosen trim code will remain in this register now, 

		//				msLogResult(site, DSIndex+2*calc_cnt+1, trim_code[site]);
		//			}
		//			if(fastBin()) return( msSiteStat( MS_ALL ) );

		//		}// end for(int calc_cnt = 0; calc_cnt < 128; calc_cnt++) 
		//	}//end FOR_EACH_SITE()
		//	if(fastBin()) return( msSiteStat( MS_ALL ) );
		//	DSIndex+=256;
		//	SetSubTestNumber(SubTestNmbr[DSIndex]);

		//}


		//Verify actual SIM result matches calculation
		//PLL Post SIM
		FOR_EACH_SITE(site)
		{
			ms_trim_cfg0[site].b.rco_iosc = part_data[site].RCO_code;
			//ms_trim_cfg0[site].b.rco_iosc = 8; //Having issues with this, just using this code for now to continue on with development
		}
		serial.write(ms_trim_cfg0);
		serial.run();
		lwait(pll_wait);

		qtmumode( QTMU_GP, QTMU_TIMER, QTMU_ARMOUTOFF );
		dpinrcvset("NC0", DPIN_RCV_IO, 1.5, 1.0, MS_ALL );	
		qtmustart(QTMU_GP, "NC0", QTMU_RCVL, QTMU_POS, 0, 200, 0.0 );	//Measure the ON time
		qtmustop(QTMU_GP, "NC0", QTMU_RCVL, QTMU_NEG, 0, 200, 0.0 );	//

		qtmuarm( QTMU_GP, "AUTO", 20, QTMU_EDGE, QTMU_POS );
		lwait(pll_wait);
		qtmumt( QTMU_GP, QTMU_READTIME, 400 , -1, -1, 1 ); //Measure ON time
		groupgetresults(ontime[128], NUM_SITES);

		qtmumode( QTMU_GP, QTMU_TIMER, QTMU_ARMOUTOFF );
		dpinrcvset("NC0", DPIN_RCV_IO, 1.5, 1.0, MS_ALL );	
		qtmustart(QTMU_GP, "NC0", QTMU_RCVH, QTMU_NEG, 0, 200, 0.0 );	//Measure the OFF time
		qtmustop(QTMU_GP, "NC0", QTMU_RCVH, QTMU_POS, 0, 200, 0.0 );	

		qtmuarm( QTMU_GP, "AUTO", 20, QTMU_EDGE, QTMU_POS );
		lwait(pll_wait);
		qtmumt( QTMU_GP, QTMU_READTIME, 400 , -1, -1, 1 ); //Measure OFF time
		groupgetresults(offtime[128], NUM_SITES);

		FOR_EACH_SITE(site)
		{
			freq_calc[128][site].value = (1/((offtime[128][site].value + ontime[128][site].value)*1E-3)) * 16; //Calculate the frequency in MHz
			msLogResult(site, DSIndex, freq_calc[128][site].value );
		}
		if(fastBin()) return( msSiteStat( MS_ALL ) );
		DSIndex++;
		SetSubTestNumber(SubTestNmbr[DSIndex]);

		FOR_EACH_SITE(site)
		{
			PLL_POST_SIM_Delta[site] = freq_calc[128][site].value - pll_target;
			msLogResult(site, DSIndex, PLL_POST_SIM_Delta[site] * 1000);
		}

		DSIndex++;
		SetSubTestNumber(SubTestNmbr[DSIndex]);

		apu12set( LSCOMPIN_OUTB_APU11_GP , APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI ); //Set the voltage going into the comparator
		lwait( 1 MSEC );

		cbitopen(	CBIT_19_Connect_NC0BUF_to_NC0_and_Disconnect_APU_and_Connect_QMS_to_nFLT_if_CBIT_16_is_on,	//Disconnect DPIN from NC0
					CBIT_45_Connect_to_comparator_and_disconnect_DPIN_from_NC0BUF );							//Disconnect DPIN from comparator

		qtmumode( QTMU_GP , QTMU_OFF, QTMU_ARMOUTOFF ); //Turn off QTMU

		//Turn off PLL MUX
		tmMap.dft_ctrl0.b.nc0_dft_en = 0;		//disable DMUX0 (NC0)
		tmMap.dft_dmux.b.dmux0_sel = 0;			//disable Analog PLL_CLK to DMUX0/NC0
		tmMap.ana_test1.b.clk_sel = 0;			//disable Divide PLL CLK
		serial.write(tmMap.dft_ctrl0);
		serial.write(tmMap.dft_dmux);
		serial.write(tmMap.ana_test1);
		serial.run();

		FOR_EACH_SITE(site)
		{
			PLL_Test_Time[site] = ltime(0);
		}

	}
	else
	{
		DSIndex+=267;
		SetSubTestNumber(SubTestNmbr[DSIndex]);
	}
	return SUCCESS;
}
int	RINT_TRIM_SIM( ONOFF enable_or_disable, double rint_target, int &DSIndex, int rint_wait, double RINT_Test_Time[NUM_SITES] )
{
	if( enable_or_disable == Enable )
	{
		mark(0);

		RESULTS_STR	ontime[33][NUM_SITES],
					offtime[33][NUM_SITES],
					freq_calc[33][NUM_SITES];

		int			trim_code[NUM_SITES],
					site = 0,
					loop_count = 0,
					i = 0;

		double		sim_rint_osc[33][NUM_SITES],			// holds PLL Ref (fine) for each major carry bit
					trim_error[NUM_SITES],
					sim_error[NUM_SITES],
					RINT_Delta[NUM_SITES],
					RINT_POST_SIM_Delta[NUM_SITES];

		//serial.write(0x84, 0xFEED);
		//serial.write(0x84, 0xDACE); 
		//serial.run();
		//lwait(10 MSEC);

		cbitopen( CBIT_17_Connect_25K_Resistor_to_1ROSC );
		lwait(10 MSEC);

		serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
		serial.run();
		serial.dequeue(temp_read_result);

		if(temp_read_result[2] != 2)
		{
			lwait(10 MSEC);

			serial.write(0x84, 0xFEED);
			serial.write(0x84, 0xDACE); 
			serial.run();
			lwait(5 MSEC);
		}



		FOR_EACH_SITE(site)
			ms_trim_cfg0[site].b.vbg = part_data[site].VBG_code;
		serial.write(ms_trim_cfg0);
		serial.run();

		//OSC REF bits = 0, note VBG & IREF code from above still stored in ms_trim_cfg0, do not overwrite those bits.
		FOR_EACH_SITE(site)
		{
			ms_trim_cfg0[site].b.pll_n = 7;			//Coarse Trim Freq = N x 3.125Mhz; //Need to make sure that the divider is set to 16 for the calculations below. Also make sure to connect the buffer and comp to DPIN 9
			ms_trim_cfg0[site].b.rco_rint = 0x0;	//fine trim = 0;
		}
		serial.write(ms_trim_cfg0);

		tmMap.ana_test0.b.amux_en = 0;				//Disable AMUX0
		serial.write(tmMap.ana_test0);

		tmMap.dft_ctrl0.b.nc0_dft_en = 1;			//Enabled DMUX0 (NC0)
		serial.write(tmMap.dft_ctrl0);

		tmMap.dft_dmux.b.dmux0_sel = 2;				//application clock divided by 16
		serial.write(tmMap.dft_dmux);

		tmMap.ana_test1.b.clk_sel = 1;				//1 = pll_clk/10
		serial.write(tmMap.ana_test1);

		tmMap.clkm_ctrl.b.app_clk_sel = 1;			// Choose PLL clock=1 , not RCO clock=2
		serial.write(tmMap.clkm_ctrl);
		serial.run();

		apu12set( LSCOMPIN_OUTB_APU11_GP , APU12_FV, 1.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI ); //Set the voltage to the comparator to be about half of the voltage of the signal
		lwait( 1 MSEC );

		serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
		serial.run();
		serial.dequeue(temp_read_result);

		cbitclose(	CBIT_19_Connect_NC0BUF_to_NC0_and_Disconnect_APU_and_Connect_QMS_to_nFLT_if_CBIT_16_is_on,	//Connect DPIN to NC0
					CBIT_45_Connect_to_comparator_and_disconnect_DPIN_from_NC0BUF );							//Connect DPIN to comparator

		lwait(rint_wait);

		qtmumode( QTMU_GP, QTMU_TIMER, QTMU_ARMOUTOFF );
		dpinrcvset("NC0", DPIN_RCV_IO, 1.5, 1.0, MS_ALL );	
		qtmustart(QTMU_GP, "NC0", QTMU_RCVL, QTMU_POS, 0, 200, 0.0 );	//Measure the ON time
		qtmustop(QTMU_GP, "NC0", QTMU_RCVL, QTMU_NEG, 0, 200, 0.0 );	//

		qtmuarm( QTMU_GP, "AUTO", 20, QTMU_EDGE, QTMU_POS );
		lwait(rint_wait);
		qtmumt( QTMU_GP, QTMU_READTIME, 400 , -1, -1, 1 ); //Measure ON time
		groupgetresults(ontime[0], NUM_SITES);
		//msLogResultAll( DSIndex++, ontime[0] );		// PLL Ref pre-trim value	

		qtmumode( QTMU_GP, QTMU_TIMER, QTMU_ARMOUTOFF );
		dpinrcvset("NC0", DPIN_RCV_IO, 1.5, 1.0, MS_ALL );	
		qtmustart(QTMU_GP, "NC0", QTMU_RCVH, QTMU_NEG, 0, 200, 0.0 );	//Measure the OFF time
		qtmustop(QTMU_GP, "NC0", QTMU_RCVH, QTMU_POS, 0, 200, 0.0 );	

		qtmuarm( QTMU_GP, "AUTO", 20, QTMU_EDGE, QTMU_POS );
		lwait(rint_wait);
		qtmumt( QTMU_GP, QTMU_READTIME, 400 , -1, -1, 1 ); //Measure OFF time
		groupgetresults(offtime[0], NUM_SITES);
		//msLogResultAll( DSIndex++, offtime[0] );		// PLL Ref pre-trim value	

		FOR_EACH_SITE(site)
		{
			freq_calc[0][site].value = (1/((offtime[0][site].value + ontime[0][site].value)*1E-3)) * 16; //Calculate the frequency in MHz
			sim_rint_osc[0][site] = freq_calc[0][site].value;
			msLogResult(site, DSIndex, freq_calc[0][site].value );
		}
		if(fastBin()) return( msSiteStat( MS_ALL ) );
		DSIndex++;
		SetSubTestNumber(SubTestNmbr[DSIndex]);

		FOR_EACH_SITE(site)
		{
			RINT_Delta[site] = freq_calc[0][site].value - rint_target;
			msLogResult(site, DSIndex, RINT_Delta[site] );
		}

		DSIndex++;
		SetSubTestNumber(SubTestNmbr[DSIndex]);

		//		 __         ___     __           __                   
		//		|__) | |\ |  |     /__` |  |\/| /__`                  
		//		|  \ | | \|  |     .__/ |  |  | .__/                  
		//		

		//RINT_LSB_sim//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
		if(1) // measure all PLL codes
		{
			DSIndex+=6;
			SetSubTestNumber(SubTestNmbr[DSIndex]);

			for(int i=1; i<32; i++)
			{
			
				//if(i == 64)
				//{
				//	FOR_EACH_SITE(site)
				//	{	
				//		ms_trim_cfg0[site].b.rco_iosc = 0x00; //device falls out of test mode if you don't write a value of 0 before writing a value of 64
				//	}
				//	serial.write(ms_trim_cfg0);
				//	serial.run();
				//	lwait(2 MSEC);
				//}

				FOR_EACH_SITE(site)
					ms_trim_cfg0[site].b.rco_rint = i;	
				serial.write(ms_trim_cfg0);
				serial.run();
				lwait(rint_wait);

				qtmumode( QTMU_GP, QTMU_TIMER, QTMU_ARMOUTOFF );
				dpinrcvset("NC0", DPIN_RCV_IO, 1.5, 1.0, MS_ALL );	
				qtmustart(QTMU_GP, "NC0", QTMU_RCVL, QTMU_POS, 0, 200, 0.0 );	//Measure the ON time
				qtmustop(QTMU_GP, "NC0", QTMU_RCVL, QTMU_NEG, 0, 200, 0.0 );	//

				qtmuarm( QTMU_GP, "AUTO", 20, QTMU_EDGE, QTMU_POS );
				lwait(rint_wait);
				qtmumt( QTMU_GP, QTMU_READTIME, 400 , -1, -1, 1 ); //Measure ON time
				groupgetresults(ontime[i], NUM_SITES);

				qtmumode( QTMU_GP, QTMU_TIMER, QTMU_ARMOUTOFF );
				dpinrcvset("NC0", DPIN_RCV_IO, 1.5, 1.0, MS_ALL );	
				qtmustart(QTMU_GP, "NC0", QTMU_RCVH, QTMU_NEG, 0, 200, 0.0 );	//Measure the OFF time
				qtmustop(QTMU_GP, "NC0", QTMU_RCVH, QTMU_POS, 0, 200, 0.0 );	

				qtmuarm( QTMU_GP, "AUTO", 20, QTMU_EDGE, QTMU_POS );
				lwait(rint_wait);
				qtmumt( QTMU_GP, QTMU_READTIME, 400 , -1, -1, 1 ); //Measure OFF time
				groupgetresults(offtime[i], NUM_SITES);

				FOR_EACH_SITE(site)
				{
					freq_calc[i][site].value = (1/((offtime[i][site].value + ontime[i][site].value)*1E-3)) * 16; //Calculate the frequency in MHz
					msLogResult(site, DSIndex, freq_calc[i][site].value );
					sim_rint_osc[i][site] = freq_calc[i][site].value;
				}
				DSIndex+=2;
				SetSubTestNumber(SubTestNmbr[DSIndex]);

				if(fastBin()) return( msSiteStat( MS_ALL ) );
				//DSIndex++;
				//SetSubTestNumber(SubTestNmbr[DSIndex]);

			}
			FOR_EACH_SITE(site)
				trim_error[site] = 99;

			for(int j=0; j<32; j++)
			{
				FOR_EACH_SITE(site)
				{
					sim_error[site] = abs(rint_target - freq_calc[j][site].value);
					if(sim_error[site] < trim_error[site])
					{
						trim_error[site] = sim_error[site];
						trim_code[site] = j;
					}
				}
			}
			FOR_EACH_SITE(site)
			{
				part_data[site].RINT_code = trim_code[site];
				part_data[site].RINT_trim = trim_code[site];					//binary code   RLEV TODO: update with actual PLL bit positions 
				ms_trim_cfg0[site].b.rco_rint = trim_code[site];			//The chosen trim code will remain in this register now, 
				msLogResult(site, DSIndex, trim_code[site]);
			}

		DSIndex++;
		SetSubTestNumber(SubTestNmbr[DSIndex]);

		}
                                                                              			       
		//Verify actual SIM result matches calculation
		//PLL Post SIM
		FOR_EACH_SITE(site)
		{
			ms_trim_cfg0[site].b.rco_rint = part_data[site].RINT_code;
		}
		serial.write(ms_trim_cfg0);
		serial.run();
		lwait(rint_wait);

		qtmumode( QTMU_GP, QTMU_TIMER, QTMU_ARMOUTOFF );
		dpinrcvset("NC0", DPIN_RCV_IO, 1.5, 1.0, MS_ALL );	
		qtmustart(QTMU_GP, "NC0", QTMU_RCVL, QTMU_POS, 0, 200, 0.0 );	//Measure the ON time
		qtmustop(QTMU_GP, "NC0", QTMU_RCVL, QTMU_NEG, 0, 200, 0.0 );	//

		qtmuarm( QTMU_GP, "AUTO", 100, QTMU_EDGE, QTMU_POS );
		lwait(rint_wait);
		qtmumt( QTMU_GP, QTMU_READTIME, 400 , -1, -1, 1 ); //Measure ON time
		groupgetresults(ontime[32], NUM_SITES);

		qtmumode( QTMU_GP, QTMU_TIMER, QTMU_ARMOUTOFF );
		dpinrcvset("NC0", DPIN_RCV_IO, 1.5, 1.0, MS_ALL );	
		qtmustart(QTMU_GP, "NC0", QTMU_RCVH, QTMU_NEG, 0, 200, 0.0 );	//Measure the OFF time
		qtmustop(QTMU_GP, "NC0", QTMU_RCVH, QTMU_POS, 0, 200, 0.0 );	

		qtmuarm( QTMU_GP, "AUTO", 1, QTMU_EDGE, QTMU_POS );
		lwait(rint_wait);
		qtmumt( QTMU_GP, QTMU_READTIME, 400 , -1, -1, 1 ); //Measure OFF time
		groupgetresults(offtime[32], NUM_SITES);

		FOR_EACH_SITE(site)
		{
			freq_calc[32][site].value = (1/((offtime[32][site].value + ontime[32][site].value)*1E-3)) * 16; //Calculate the frequency in MHz
			msLogResult(site, DSIndex, freq_calc[32][site].value );
		}
		if(fastBin()) return( msSiteStat( MS_ALL ) );
		DSIndex++;
		SetSubTestNumber(SubTestNmbr[DSIndex]);

		FOR_EACH_SITE(site)
		{
			RINT_POST_SIM_Delta[site] = freq_calc[32][site].value - rint_target;
			msLogResult(site, DSIndex, RINT_POST_SIM_Delta[site] * 1000);
		}

		DSIndex++;
		SetSubTestNumber(SubTestNmbr[DSIndex]);

		RINT_Test_Time[0] = ltime(0);

		apu12set( LSCOMPIN_OUTB_APU11_GP , APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI ); //Set the voltage going into the comparator
		lwait( 1 MSEC );

		cbitopen(	CBIT_19_Connect_NC0BUF_to_NC0_and_Disconnect_APU_and_Connect_QMS_to_nFLT_if_CBIT_16_is_on,	//Disconnect DPIN from NC0
					CBIT_45_Connect_to_comparator_and_disconnect_DPIN_from_NC0BUF );							//Disconnect DPIN from comparator

		qtmumode( QTMU_GP , QTMU_OFF, QTMU_ARMOUTOFF ); //Turn off QTMU

		//Turn off PLL MUX
		tmMap.dft_ctrl0.b.nc0_dft_en = 0;		//disable DMUX0 (NC0)
		tmMap.dft_dmux.b.dmux0_sel = 0;			//disable Analog PLL_CLK to DMUX0/NC0
		tmMap.ana_test1.b.clk_sel = 0;			//disable Divide PLL CLK
		serial.write(tmMap.dft_ctrl0);
		serial.write(tmMap.dft_dmux);
		serial.write(tmMap.ana_test1);
		serial.run();

		FOR_EACH_SITE(site)
		{
			RINT_Test_Time[site] = ltime(0);
		}

	}
	else
	{
		DSIndex = DSIndex + 71; //Skip RINT Testing
		SetSubTestNumber( SubTestNmbr[DSIndex] );
	}

	cbitclose( CBIT_17_Connect_25K_Resistor_to_1ROSC );

	return SUCCESS;
}
int	VREF_TRIM_SIM( ONOFF enable_or_disable, double vref_target, int &DSIndex, int vref_time, double VREF_Test_Time[NUM_SITES] )
{
	if( enable_or_disable == Enable )
	{
		mark(0);

		RESULTS_STR	results[NUM_SITES];

		int			calc_cnt,
					trim_code[NUM_SITES],
					site = 0,
					loop_count = 0,
					i = 0;

		double		sim_vref[4][NUM_SITES],			// holds all measured values of VREG trim
					trim_error[NUM_SITES],
					sim_error[NUM_SITES],
					VREF_Delta[NUM_SITES],
					VREF_POST_SIM_Delta[NUM_SITES];

	//   __      _______  ______ _____    _____  _____  ______ _______ _____  _____ __  __ 
	//   \ \    / /  __ \|  ____/ ____|  |  __ \|  __ \|  ____|__   __|  __ \|_   _|  \/  |
	//    \ \  / /| |__) | |__ | |____   | |__) | |__) | |__     | |  | |__) | | | | \  / |
	//     \ \/ / |  _  /|  __||  ____|  |  ___/|  _  /|  __|    | |  |  _  /  | | | |\/| |
	//      \  /  | | \ \| |___| |       | |    | | \ \| |____   | |  | | \ \ _| |_| |  | |
	//       \/   |_|  \_\______\|       |_|    |_|  \_\______|  |_|  |_|  \_\_____|_|  |_|
	//                                                                                      

		if(0)
		{
			serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
			serial.run();
			serial.dequeue(temp_read_result);
		}

		serial.write(0x84, 0xFEED);
		serial.write(0x84, 0xDACE); 
		serial.run();

		tmMap.system_ctrl.b.cpu_en = 0;      // disable CPU
		serial.write(tmMap.system_ctrl);
		serial.run(); 
		lwait(500);

															//Don't need to MUX VREG out because the pin is already available

		FOR_EACH_SITE(site)
			ms_trim_cfg0[site].b.vref_1p8d = 0;				//Make sure that the VREG is set to the default of 0 before running the first sim
		serial.write(ms_trim_cfg0);
		serial.run();
		lwait(vref_time);

		apu12set( VREF_APU0_GP , APU12_FI, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
		lwait(vref_time);
		apu12mv( VREF_APU0_GP, 20, 13.0);
		groupgetresults( results, NUM_SITES );
		msLogResultAll(DSIndex++, results );	
		if(fastBin()) return( msSiteStat( MS_ALL ) );

		FOR_EACH_SITE(site)
		{	
			sim_vref[0][site] = results[site].value;
		}	

		FOR_EACH_SITE(site)
		{
			VREF_Delta[site] = sim_vref[0][site] - vref_target;
			msLogResult(site, DSIndex, VREF_Delta[site] );
		}

		DSIndex++;
		SetSubTestNumber(SubTestNmbr[DSIndex]);


	//   __      _______  _______ _____     _____ _____ __  __  _____ 
	//   \ \    / /  __ \|  _____/ ____|   / ____|_   _|  \/  |/ ____|
	//    \ \  / /| |__) | |__  | |____   | (___   | | | \  / | (___  
	//     \ \/ / |  _  /|  __|||  ____|   \___ \  | | | |\/| |\___ \ 
	//      \  /  | | \ \| |____| |        ____) |_| |_| |  | |____) |
	//       \/   |_|  \_\_______\|       |_____/|_____|_|  |_|_____/ 
	//                                                               

		//All VREF SIMS
		for(int i=1; i<4; i++)
		{
			FOR_EACH_SITE(site)
				ms_trim_cfg0[site].b.vref_1p8d = i;
			serial.write(ms_trim_cfg0);
			serial.run();
			lwait(vref_time);
			apu12mv( VREF_APU0_GP, 20, 13.0);
			groupgetresults( results, NUM_SITES );
			FOR_EACH_SITE(site)
			{
				sim_vref[i][site] = results[site].value;
			}

			msLogResultAll(DSIndex++, results );
		}
		if(fastBin()) return( msSiteStat( MS_ALL ) );

		FOR_EACH_SITE(site)
		{

			trim_error[site] = fabs(sim_vref[0][site] - vref_target);		// initialize error
			trim_code[site] = 0;											// initialize trim choice

			for( calc_cnt = 0; calc_cnt < 4; calc_cnt++ )	
			{

				sim_error[site] = (sim_vref[calc_cnt][site] - vref_target);

				//Update trim code & trim error if current sim value is best
				if(fabs(sim_error[site]) < trim_error[site])	
				{
					trim_code[site] = calc_cnt;						
					trim_error[site] = fabs(sim_error[site]);		
				}

				if(calc_cnt == 3)	
				{
					//Store temporarily, these will be burned into EEPROM in trim_burn.cpp
					part_data[site].VREF_code = trim_code[site];
					part_data[site].VREF_trim = trim_code[site];				
					ms_trim_cfg0[site].b.vref_1p8d = trim_code[site];				

					msLogResult(site, DSIndex, trim_code[site]);
				}
				if(fastBin()) return( msSiteStat( MS_ALL ) );
			}
		}
		DSIndex++;
		SetSubTestNumber(SubTestNmbr[DSIndex]);		

		FOR_EACH_SITE(site)
			ms_trim_cfg0[site].b.vref_1p8d = part_data[site].VREF_code;
		serial.write(ms_trim_cfg0);
		serial.run();
		lwait(vref_time);
		apu12mv( VREF_APU0_GP, 20, 13.0);
		groupgetresults( results, NUM_SITES );	
		msLogResultAll(DSIndex++, results ); //make sure that this is the correct sim

		apu12set( VREF_APU0_GP , APU12_FV, 1.9, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
		lwait(vref_time);
		apu12set( VREF_APU0_GP , APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );

		lwait(1 MSEC);
	
		serial.write(0x84, 0xFEED);
		serial.write(0x84, 0xDACE); 
		serial.run();

		tmMap.system_ctrl.b.cpu_en = 0;      // disable CPU
		serial.write(tmMap.system_ctrl);
		serial.run(); 
		lwait(500);

		FOR_EACH_SITE(site)
		{
			VREF_POST_SIM_Delta[site] = results[site].value - vref_target;
			msLogResult(site, DSIndex, VREF_POST_SIM_Delta[site]);
		}

		DSIndex++;
		SetSubTestNumber(SubTestNmbr[DSIndex]);

		FOR_EACH_SITE(site)
		{
			VREF_Test_Time[site] = ltime(0);
		}

	}
	else
	{
		DSIndex+=6;
		SetSubTestNumber(SubTestNmbr[DSIndex]);
	}
	return SUCCESS;
}
int	TSD_TRIM_SIM( ONOFF enable_or_disable, double tsd_target, int &DSIndex, int tsd_wait, double TSD_Test_Time[NUM_SITES] )
{
	//    _____ ___ ___    _____ ___ ___ __  __ 
	//   |_   _/ __|   \  |_   _| _ \_ _|  \/  |
	//     | | \__ \ |) |   | | |   /| || |\/| |
	//     |_| |___/___/    |_| |_|_\___|_|  |_|
	//                                          
	if( enable_or_disable == Enable )
	{
		mark(0);

		ACCUMULATOR_STR accum[NUM_SITES];
		RESULTS_STR	results[NUM_SITES],
					TSD_Rise_Results[9][NUM_SITES],
					TSD_Fall_Results[9][NUM_SITES],
					DSM[NUM_SITES];

		double		TSD_Hyst[9][NUM_SITES],
					Temp_Calc[NUM_SITES];

		int			site,
					calc_cnt,
					trim_code[NUM_SITES],
					loop_count = 0,
					i = 0;

		double		sim_tsd[9][NUM_SITES],			// holds the data for all measured TSD Voltages
					TSD_Thresh = 0.1,
					TSD_Fall_Thresh = 1,
					trim_error[NUM_SITES],
					sim_error[NUM_SITES];
					//TSD_Delta[NUM_SITES],
					//TSD_POST_SIM_Delta[NUM_SITES];

		cbitclose(	CBIT_22_Connect_QMS_to_NC1);

		serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
		serial.run();
		serial.dequeue(temp_read_result);

	//	PRETRIM

		//if(0)
		//{
		//	tmMap.dft_ctrl0.b.nc0_dft_en = 0;				//Make sure that nc0_dft_en is set to 0 otherwise NC0 is forced to GND
		//	serial.write(tmMap.dft_ctrl0); 
		//	tmMap.ana_test0.b.amux_en = 1;					//Enable AMUX0
		//	serial.write(tmMap.ana_test0); 
		//	tmMap.ana_test2.b.asel_tsd = 6;					//Mux out bandgap to the AMUX0, we think it should be a 1, but some reason it only works with 7 according to Federico -TB
		//	//tmMap.ana_test2.b.asel_ibias = 7;				//for tempen on VTSDSEL on with IDSC off to bring out 2VBE
		//	serial.write(tmMap.ana_test2); 
		//	serial.run();

		//	apu12set(NC0_APU6_GP, APU12_FI, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
		//	lwait(3 MSEC);
		//}

		FOR_EACH_SITE(site) //Sets the bandgap on the part in case the part falls out of testmode or if the part was power 
			ms_trim_cfg0[site].b.vbg = part_data[site].VBG_code;
		serial.write(ms_trim_cfg0);
		serial.run();
														//The AMUX are by default setup to come out of NCX
		tmMap.dft_ctrl0.b.nc0_dft_en = 0;				//Make sure that nc0_dft_en is set to 0 otherwise NC0 is forced to GND
		tmMap.dft_ctrl0.b.nc1_dft_en = 1;				//Enable DMUX on NC1
		serial.write(tmMap.dft_ctrl0); 

		tmMap.ana_test0.b.amux_en = 1;					//Enable AMUX0
		serial.write(tmMap.ana_test0); 

		tmMap.ana_test2.b.asel_tsd = 6;					//Mux out bandgap to the AMUX0, we think it should be a 1, but some reason it only works with 7 according to Federico -TB
		tmMap.ana_test2.b.asel_ibias = 7;				//for tempen on VTSDSEL on with IDSC off to bring out 2VBE
		serial.write(tmMap.ana_test2); 

		FOR_EACH_SITE(site)
			ms_trim_cfg0[site].b.tsd = 0x0;				//Make sure that the tsd is set to the default of 0 before running the first sim
		serial.write(ms_trim_cfg0);

		tmMap.dft_dmux.b.dmux1_sel = 75;				//Mux out tsd_ok_ai to NC1
		serial.write(tmMap.dft_dmux);

		serial.run();
		lwait(tsd_wait);

		apu12set(NC0_APU6_GP, APU12_FI, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
		lwait(5 MSEC);
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Measure Diode Stack voltage for TSD on NC0

		apu12mv(NC0_APU6_GP, 40, 13.0 );				
		groupgetresults(DSM, NUM_SITES);

		msLogResultAll(DSIndex++, DSM );

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Check for the 40uA current
		apu12set(NC0_APU6_GP, APU12_FV, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
		lwait( 1 MSEC );
		apu12mi(NC0_APU6_GP, APU12_MI_1X, 40, 13.0 );
		groupgetresults(results, NUM_SITES);
		msScaleDataAll( -1000, results, NUM_SITES );	// convert to uA

		msLogResultAll(DSIndex++, results );

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// TSD Measurement 0

		//tmMap.system_ctrl.b.cpu_en = 0;				// disable CPU
		//serial.write(tmMap.system_ctrl);
		//serial.run();

		//tmMap.per_enable.b.pdsp_en = 0;				// Disable the PDSP
		//tmMap.per_enable.b.watchdog_en =1;			// keep Watchdog enabled
		//serial.write(tmMap.per_enable);
		//serial.run();

		tmMap.ana_test2.b.asel_iref = 0;
		tmMap.ana_test2.b.asel_tsd = 5;				//for temp en on VTSDSEL on with IDSC off to bring out 2VBE
		serial.write(tmMap.ana_test2);

		FOR_EACH_SITE(site)
			ms_trim_cfg0[site].b.tsd = 0;			//Make sure that tsd is set to 0 for the start

		serial.write(ms_trim_cfg0);
		serial.run();
		lwait(tsd_wait);

		mcuconnect( MCU_CH0, "GROUP%d, GROUP%d", NC0_APU6_GP, QMSA_GP); //Connect NC0 and NC1 to the clock

		apu12set(NC0_APU6_GP, APU12_FVAWG, 0.5, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI ); //Start the awg at 0.5V on NC0
		apu12set(NC1_APU7_GP, APU12_FI, 0.0, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI ); //Force the current on NC1 to 0V to measure the voltage
		qmsset(QMSA_GP, QMS_2V, QMS_100KHZ );

		apu12awgselect( NC0_APU6_GP, "TSD_Ramp_AWG", 1, (sizeof(TSD_Ramp_AWG_Data)/sizeof(double)), 0 );

		apu12adcmode( NC0_APU6_GP, APU12_MV, 1 );					//NC0
		qmsadcmode( QMSA_GP, QMS_ADC16 );							//QMS0GP to NC1

		mcurun( TSD_Ramp_SEQ, MCU_NODIGITAL );	//run pattern		

		namearray( "NC0_AWG"	, NAMEARRAY_APU12ADC,		NC0_APU6_GP , 1 );							//initialize array for measuring Voltage on NC0
		namearray( "NC1_TSD_OT" , NAMEARRAY_QMS_DSP,		QMSA_GP		, 1 );							//initialize array for measuring Voltage on NC1

		dspwhereat( "NC1_TSD_OT", 1, (sizeof(TSD_Ramp_AWG_Data)/sizeof(double)), TSD_Thresh );	//search apu for when the Voltage starts
		groupgetresults( results, NUM_SITES );

		FOR_EACH_SITE( site )
		{
			accum[site].start = (int)results[site].value;
			accum[site].stop = (int)results[site].value;
		}
		groupsetaccumulator( accum, NUM_SITES );
		average( "NC0_AWG", USE_ACCUM, USE_ACCUM );
		groupgetresults( TSD_Rise_Results[0], NUM_SITES );

		dspwhereat( "NC1_TSD_OT", 100, (sizeof(TSD_Ramp_AWG_Data)/sizeof(double)), TSD_Thresh );	//search apu for when the Voltage starts
		groupgetresults( results, NUM_SITES );

		FOR_EACH_SITE( site )
		{
			accum[site].start = (int)results[site].value;
			accum[site].stop = (int)results[site].value;
		}
		groupsetaccumulator( accum, NUM_SITES );
		average( "NC0_AWG", USE_ACCUM, USE_ACCUM );
		groupgetresults( TSD_Fall_Results[0], NUM_SITES );


		FOR_EACH_SITE(site)
		{	
			sim_tsd[0][site] = TSD_Rise_Results[0][site].value;
		}

		msLogResultAll(DSIndex++, TSD_Rise_Results[0] );
		msLogResultAll(DSIndex++, TSD_Fall_Results[0] );

		FOR_EACH_SITE(site)
		{
			TSD_Hyst[0][site] = abs(TSD_Rise_Results[0][site].value - TSD_Fall_Results[0][site].value); //calculate hyst (Rise - Fall)
			msLogResult(site, DSIndex, TSD_Hyst[0][site]);
		}
		DSIndex++;
		SetSubTestNumber(SubTestNmbr[DSIndex]);

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// SIM_TSD_1 to 7

		for(int i=1; i<8; i++)
		{
			FOR_EACH_SITE(site)
			{	
				ms_trim_cfg0[site].b.tsd = i; //Set the TSD Threshold
			}
			serial.write(ms_trim_cfg0);
			serial.run();

			mcuconnect( MCU_CH0, "GROUP%d, GROUP%d", NC0_APU6_GP, QMSA_GP); //Connect NC0 and NC1 to the clock

			apu12set(NC0_APU6_GP, APU12_FVAWG, 0.5, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI ); //Start the awg at 0.5V on NC0
			apu12set(NC1_APU7_GP, APU12_FI, 0.0, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI ); //Force the current on NC1 to 0V to measure the voltage
			qmsset(QMSA_GP, QMS_2V, QMS_100KHZ );
			lwait( tsd_wait);

			apu12awgselect( NC0_APU6_GP, "TSD_Ramp_AWG", 1, (sizeof(TSD_Ramp_AWG_Data)/sizeof(double)), 0 );

			apu12adcmode( NC0_APU6_GP, APU12_MV, 1 );					//NC0
			qmsadcmode( QMSA_GP, QMS_ADC16 );							//QMS0GP to NC1
			lwait( tsd_wait);

			mcurun( TSD_Ramp_SEQ, MCU_NODIGITAL );	//run pattern		

			namearray( "NC0_AWG"	, NAMEARRAY_APU12ADC,		NC0_APU6_GP , 1 );							//initialize array for measuring Voltage on NC0
			namearray( "NC1_TSD_OT" , NAMEARRAY_QMS_DSP,		QMSA_GP		, 1 );							//initialize array for measuring Voltage on NC1

			dspwhereat( "NC1_TSD_OT", 1, (sizeof(TSD_Ramp_AWG_Data)/sizeof(double)), TSD_Thresh );	//search apu for when the Voltage starts
			groupgetresults( results, NUM_SITES );

			FOR_EACH_SITE( site )
			{
				accum[site].start = (int)results[site].value;
				accum[site].stop = (int)results[site].value;
			}
			groupsetaccumulator( accum, NUM_SITES );

			average( "NC0_AWG", USE_ACCUM, USE_ACCUM );
			groupgetresults( TSD_Rise_Results[i], NUM_SITES );

			dspwhereat( "NC1_TSD_OT", 100, (sizeof(TSD_Ramp_AWG_Data)/sizeof(double)), TSD_Thresh );	//search apu for when the Voltage starts
			groupgetresults( results, NUM_SITES );

			FOR_EACH_SITE( site )
			{
				accum[site].start = (int)results[site].value;
				accum[site].stop = (int)results[site].value;
			}
			groupsetaccumulator( accum, NUM_SITES );
			average( "NC0_AWG", USE_ACCUM, USE_ACCUM );
			groupgetresults( TSD_Fall_Results[i], NUM_SITES );

			FOR_EACH_SITE(site)
			{	
				sim_tsd[i][site] = TSD_Rise_Results[i][site].value;
			}

			msLogResultAll(DSIndex++, TSD_Rise_Results[i] );
			msLogResultAll(DSIndex++, TSD_Fall_Results[i] );

			FOR_EACH_SITE(site)
			{
				TSD_Hyst[i][site] = abs(TSD_Rise_Results[i][site].value - TSD_Fall_Results[i][site].value); //calculate hyst (Rise - Fall)
				msLogResult(site, DSIndex, TSD_Hyst[i][site]);
			}
			DSIndex++;
			SetSubTestNumber(SubTestNmbr[DSIndex]);

		}

		FOR_EACH_SITE(site) //Add in later when we get a trim code we want to target
		{

			trim_error[site] = fabs(TSD_Rise_Results[0][site].value - tsd_target);			// initialize error
			trim_code[site] = 0;														// initialize trim choice

			for( calc_cnt = 1; calc_cnt < 8; calc_cnt++ )	
			{

				sim_error[site] = (TSD_Rise_Results[calc_cnt][site].value - tsd_target);

				//Update trim code & trim error if current sim value is best
				if(fabs(sim_error[site]) < trim_error[site])	
				{
					trim_code[site] = calc_cnt;						
					trim_error[site] = fabs(sim_error[site]);		
				}

				if(calc_cnt == 7)	
				{
					//Store temporarily, these will be burned into EEPROM in trim_burn.cpp
					part_data[site].vreg_ocp_code = trim_code[site];
					part_data[site].vreg_ocp_trim = trim_code[site];				// Binary code   RLEV TODO: update with actual BG bit positions 
					ms_trim_cfg0[site].b.tsd = trim_code[site];						// The chosen trim code will remain in this register now, 


					msLogResult(site, DSIndex, trim_code[site]);
				}
				if(fastBin()) return( msSiteStat( MS_ALL ) );

			}// end for(int calc_cnt = 1; calc_cnt < 4; calc_cnt++) 
		}//end FOR_EACH_SITE()
		DSIndex++;
		SetSubTestNumber(SubTestNmbr[DSIndex]);

		FOR_EACH_SITE(site)
		{	
			ms_trim_cfg0[site].b.tsd = trim_code[site]; //Set the TSD Threshold
		}
		serial.write(ms_trim_cfg0);
		serial.run();

		mcuconnect( MCU_CH0, "GROUP%d, GROUP%d", NC0_APU6_GP, QMSA_GP); //Connect NC0 and NC1 to the clock

		apu12set(NC0_APU6_GP, APU12_FVAWG, 0.5, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI ); //Start the awg at 0.5V on NC0
		apu12set(NC1_APU7_GP, APU12_FI, 0.0, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI ); //Force the current on NC1 to 0V to measure the voltage
		qmsset(QMSA_GP, QMS_2V, QMS_100KHZ );
		lwait( tsd_wait);

		apu12awgselect( NC0_APU6_GP, "TSD_Ramp_AWG", 1, (sizeof(TSD_Ramp_AWG_Data)/sizeof(double)), 0 );

		apu12adcmode( NC0_APU6_GP, APU12_MV, 1 );					//NC0
		qmsadcmode( QMSA_GP, QMS_ADC16 );							//QMS0GP to NC1
		lwait( tsd_wait);

		mcurun( TSD_Ramp_SEQ, MCU_NODIGITAL );	//run pattern		

		namearray( "NC0_AWG"	, NAMEARRAY_APU12ADC,		NC0_APU6_GP , 1 );							//initialize array for measuring Voltage on NC0
		namearray( "NC1_TSD_OT" , NAMEARRAY_QMS_DSP,		QMSA_GP		, 1 );							//initialize array for measuring Voltage on NC1

		dspwhereat( "NC1_TSD_OT", 1, (sizeof(TSD_Ramp_AWG_Data)/sizeof(double)), TSD_Thresh );	//search apu for when the Voltage starts
		groupgetresults( results, NUM_SITES );

		FOR_EACH_SITE( site )
		{
			accum[site].start = (int)results[site].value;
			accum[site].stop = (int)results[site].value;
		}
		groupsetaccumulator( accum, NUM_SITES );

		average( "NC0_AWG", USE_ACCUM, USE_ACCUM );
		groupgetresults( TSD_Rise_Results[8], NUM_SITES );

		dspwhereat( "NC1_TSD_OT", 100, (sizeof(TSD_Ramp_AWG_Data)/sizeof(double)), TSD_Thresh );	//search apu for when the Voltage starts
		groupgetresults( results, NUM_SITES );

		FOR_EACH_SITE( site )
		{
			accum[site].start = (int)results[site].value;
			accum[site].stop = (int)results[site].value;
		}
		groupsetaccumulator( accum, NUM_SITES );
		average( "NC0_AWG", USE_ACCUM, USE_ACCUM );
		groupgetresults( TSD_Fall_Results[8], NUM_SITES );

		FOR_EACH_SITE(site)
		{	
			sim_tsd[8][site] = TSD_Rise_Results[8][site].value;
		}

		msLogResultAll(DSIndex++, TSD_Rise_Results[8] );
		msLogResultAll(DSIndex++, TSD_Fall_Results[8] );

		FOR_EACH_SITE(site)
		{
			TSD_Hyst[8][site] = abs(TSD_Rise_Results[8][site].value - TSD_Fall_Results[8][site].value); //calculate hyst (Rise - Fall)
			msLogResult(site, DSIndex, TSD_Hyst[8][site]);
		}
		DSIndex++;
		SetSubTestNumber(SubTestNmbr[DSIndex]);

		if(fastBin()) return( msSiteStat( MS_ALL ) );

		//if(temperature != ROOM)
		//	lwait(100 MSEC); //added because EECheck.cpp was having issues entering TM at HOT. Might want to debug more for TTR
		apu12set(NC0_APU6_GP, APU12_OFF, 0.0, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI ); //Start the awg at 0.5V on NC0
		apu12set(NC1_APU7_GP, APU12_OFF, 0.0, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI ); //Force the current on NC1 to 0V to measure the voltage
		qmsset(QMSA_GP, QMS_OFF, QMS_100KHZ );

		cbitopen(	CBIT_22_Connect_QMS_to_NC1);
		tmMap.dft_ctrl0.b.nc0_dft_en = 0;				//Make sure that nc0_dft_en is set to 0 otherwise NC0 is forced to GND
		tmMap.dft_ctrl0.b.nc1_dft_en = 0;				//Enable DMUX on NC1
		serial.write(tmMap.dft_ctrl0); 
		tmMap.ana_test0.b.amux_en = 0;					//Enable AMUX0
		serial.write(tmMap.ana_test0); 
		tmMap.ana_test2.b.asel_tsd = 0;					//Mux out bandgap to the AMUX0, we think it should be a 1, but some reason it only works with 7 according to Federico -TB
		tmMap.ana_test2.b.asel_ibias = 0;				//for tempen on VTSDSEL on with IDSC off to bring out 2VBE
		serial.write(tmMap.ana_test2); 
		FOR_EACH_SITE(site)
			ms_trim_cfg0[site].b.tsd = 0x0;				//Right now just setting TSD to 0 because our results aren't matching what the bench is getting
		serial.write(ms_trim_cfg0);
		tmMap.dft_dmux.b.dmux1_sel = 0;				//Mux out tsd_ok_ai to NC1
		serial.write(tmMap.dft_dmux);

		FOR_EACH_SITE(site)
		{
			if (temperature == ROOM)
				Temp_Calc[site] = ((DSM[site].value - TSD_Rise_Results[8][site].value)/0.0039) + 25.0;
			if (temperature == HOT)
				Temp_Calc[site] = ((DSM[site].value - TSD_Rise_Results[8][site].value)/0.0039) + 125.0;
			if (temperature == COLD)
				Temp_Calc[site] = ((DSM[site].value - TSD_Rise_Results[8][site].value)/0.0039) + -40.0;

			msLogResult(site, DSIndex, Temp_Calc[site]);
		}
		DSIndex++;
		SetSubTestNumber(SubTestNmbr[DSIndex]);

		FOR_EACH_SITE(site)
		{
			TSD_Test_Time[site] = ltime(0);
		}
	}
	else
	{
		DSIndex = DSIndex + 40; //Skip TSD Testing
		SetSubTestNumber( SubTestNmbr[DSIndex] );
	}
	return SUCCESS;
}
int Readout_IREF(int site)
{
	 //Active readout of the current trims

	serial.read(tmMap.ana_test0); 
	serial.run();
	serial.dequeue(temp_read_result);

	FOR_EACH_SITE(site)
	{
		int amux_en =	(temp_read_result[site] & 0x0000000F) >> 0;

		etsprintf("\n\nANA_TEST0_Read_Check Site %d\n",site);
		etsprintf("\namux_en = %d", amux_en);
	}
	serial.read(tmMap.ana_test2); 
	serial.run();
	serial.dequeue(temp_read_result);

	FOR_EACH_SITE(site)
	{
		int asel_iref =	(temp_read_result[site] & 0x00000001) >> 0;
		etsprintf("\nasel_iref = %d", asel_iref);
	}

	serial.read(tmMap.trim_cfg0); 
	serial.run();
	serial.dequeue(temp_read_result);

	FOR_EACH_SITE(site)
	{
		int iref =	(temp_read_result[site] & 0x00000078) >> 3;
		etsprintf("\niref = %d\n", iref);
	}

	return SUCCESS;
}
int Readout_PLL(int site)
{
	 //Active readout of the current trims

	serial.read(tmMap.ana_test0); //want to make sure AMUX_EN is set to 0
	serial.run();
	serial.dequeue(temp_read_result);

	FOR_EACH_SITE(site)
	{
		int amux_en =	(temp_read_result[site] & 0x0000000F) >> 0;

		etsprintf("\n\nANA_TEST0_Read_Check Site %d\n",site);
		etsprintf("\namux_en = %d", amux_en);
	}
	serial.read(tmMap.ana_test1); //want to make sure that clk_sel = 1
	serial.run();
	serial.dequeue(temp_read_result);

	FOR_EACH_SITE(site)
	{
		int clk_sel =	(temp_read_result[site] & 0x00000002) >> 1;
		etsprintf("\nclk_sel = %d", clk_sel);
	}

	serial.read(tmMap.trim_cfg0); //want to make sure that pll_n = 8 and rco_iosc = 0
	serial.run();
	serial.dequeue(temp_read_result);

	FOR_EACH_SITE(site)
	{
		int pll_n =		(temp_read_result[site] & 0x7C000000) >> 26;
		int rco_iosc =	(temp_read_result[site] & 0x001FC000) >> 14;
		etsprintf("\npll_n = %d", pll_n);
		etsprintf("\nrco_iosc = %d", rco_iosc);
	}

	serial.read(tmMap.dft_ctrl0); //want to make sure that nc0_dft_en = 1
	serial.run();
	serial.dequeue(temp_read_result);

	FOR_EACH_SITE(site)
	{
		int nc0_dft_en =		(temp_read_result[site] & 0x00001000) >> 12;
		etsprintf("\nnc0_dft_en = %d", nc0_dft_en);
	}

	serial.read(tmMap.dft_dmux); //want to make sure that dmux0_sel = 2 for the clock/16
	serial.run();
	serial.dequeue(temp_read_result);

	FOR_EACH_SITE(site)
	{
		int dmux0_sel =		(temp_read_result[site] & 0x0000007F) >> 0;
		etsprintf("\ndmux0_sel = %d", dmux0_sel);
	}

	serial.read(tmMap.clkm_ctrl); //want to make sure that app_clk_sel = 1
	serial.run();
	serial.dequeue(temp_read_result);

	FOR_EACH_SITE(site)
	{
		int app_clk_sel =		(temp_read_result[site] & 0x00000003) >> 0;
		etsprintf("\napp_clk_sel = %d", app_clk_sel);
	}

	return SUCCESS;
}
int Readout_RINT(int site)
{
	 //Active readout of the current trims

	serial.read(tmMap.ana_test0); //want to make sure AMUX_EN is set to 0
	serial.run();
	serial.dequeue(temp_read_result);

	FOR_EACH_SITE(site)
	{
		int amux_en =	(temp_read_result[site] & 0x0000000F) >> 0;

		etsprintf("\n\nANA_TEST0_Read_Check Site %d\n",site);
		etsprintf("\namux_en = %d", amux_en);
	}
	serial.read(tmMap.ana_test1); //want to make sure that clk_sel = 1
	serial.run();
	serial.dequeue(temp_read_result);

	FOR_EACH_SITE(site)
	{
		int clk_sel =	(temp_read_result[site] & 0x00000002) >> 1;
		etsprintf("\nclk_sel = %d", clk_sel);
	}

	serial.read(tmMap.trim_cfg0); //want to make sure that pll_n = 0 and rco_rint = 0
	serial.run();
	serial.dequeue(temp_read_result);

	FOR_EACH_SITE(site)
	{
		int pll_n =		(temp_read_result[site] & 0x7C000000) >> 26;
		int rco_rint =	(temp_read_result[site] & 0x03E00000) >> 21;
		etsprintf("\npll_n = %d", pll_n);
		etsprintf("\nrco_rint = %d", rco_rint);
	}

	serial.read(tmMap.dft_ctrl0); //want to make sure that nc0_dft_en = 1
	serial.run();
	serial.dequeue(temp_read_result);

	FOR_EACH_SITE(site)
	{
		int nc0_dft_en =		(temp_read_result[site] & 0x00001000) >> 12;
		etsprintf("\nnc0_dft_en = %d", nc0_dft_en);
	}

	serial.read(tmMap.dft_dmux); //want to make sure that dmux0_sel = 1
	serial.run();
	serial.dequeue(temp_read_result);

	FOR_EACH_SITE(site)
	{
		int dmux0_sel =		(temp_read_result[site] & 0x0000007F) >> 0;
		etsprintf("\ndmux0_sel = %d", dmux0_sel);
	}

	serial.read(tmMap.clkm_ctrl); //want to make sure that app_clk_sel = 1
	serial.run();
	serial.dequeue(temp_read_result);

	FOR_EACH_SITE(site)
	{
		int app_clk_sel =		(temp_read_result[site] & 0x00000003) >> 0;
		etsprintf("\napp_clk_sel = %d", app_clk_sel);
	}

	serial.read(tmMap.sys_status); // To dig test mux. Indicates if internal R is selected based on clk_control & iosc_sel.
	serial.run();
	serial.dequeue(temp_read_result);

	FOR_EACH_SITE(site)
	{
		int rco_rint_sel =		(temp_read_result[site] & 0x00000020) >> 5;
		etsprintf("\nrco_rint_sel = %d", rco_rint_sel);
	}

	return SUCCESS;
}
int Readout_CSA(int site)
{
	 //Active readout of the current trims

	serial.read(tmMap.ana_test0); //want to make sure AMUX_EN is set to 1 and ipd_tmux is set to 1
	serial.run();
	serial.dequeue(temp_read_result);

	FOR_EACH_SITE(site)
	{
		int amux_en =	(temp_read_result[site] & 0x0000000F) >> 0;
		int ipd_tmux =	(temp_read_result[site] & 0x00000380) >> 7;

		etsprintf("\n\nANA_TEST0_Read_Check Site %d\n",site);
		etsprintf("\namux_en = %d", amux_en);
		etsprintf("\nipd_tmux = %d", ipd_tmux);
	}
	serial.read(tmMap.trim_cfg1); //want to make sure that csa is set to 0, rmod and rmod_control are set to 1
	serial.run();
	serial.dequeue(temp_read_result);

	FOR_EACH_SITE(site)
	{
		int csa =			(temp_read_result[site] & 0x00001FC0) >> 6;
		int rmod =			(temp_read_result[site] & 0x00100000) >> 20;
		int rmod_control =	(temp_read_result[site] & 0x00200000) >> 21;
		etsprintf("\ncsa = %d", csa);
		etsprintf("\nrmod = %d", rmod);
		etsprintf("\nrmod_control = %d", rmod_control);
	}

	serial.read(tmMap.system_ctrl); //want to make sure that clk_sel = 1
	serial.run();
	serial.dequeue(temp_read_result);

	FOR_EACH_SITE(site)
	{
		int cpu_en =		(temp_read_result[site] & 0x00000004) >> 2;
		etsprintf("\ncpu_en = %d", cpu_en);
	}

	serial.read(tmMap.dft_ctrl0);	//want to make sure that senx_dft_en = 0
	serial.run();
	serial.dequeue(temp_read_result);

	FOR_EACH_SITE(site)
	{
		int senx_dft_en =		(temp_read_result[site] & 0x00000040) >> 6;
		etsprintf("\nsenx_dft_en = %d", senx_dft_en);
	}

	serial.read(tmMap.sag_cfg);	//want to make sure that CSA gain is set to 
	serial.run();
	serial.dequeue(temp_read_result);

	FOR_EACH_SITE(site)
	{
		int csa_gain =		(temp_read_result[site] & 0x00000001) >> 0;
		etsprintf("\ncsa_gain = %d", csa_gain);
	}


	return SUCCESS;
}
int All_Sims_IREF(int site, int iref_wait)
{
	RESULTS_STR	Test_all_values[16][NUM_SITES];

	for(int i=0; i<16; i++) //Measure all individual trims
	{
		FOR_EACH_SITE(site)
			ms_trim_cfg0[site].b.iref = i;
		serial.write(ms_trim_cfg0);
		serial.run();
		lwait(iref_wait);
		apu12mi( NC0_APU6_GP, APU12_MI_1X, 20, 13.0 );
		groupgetresults( Test_all_values[i], NUM_SITES );

		serial.read(tmMap.trim_cfg0);
		serial.run();
		serial.dequeue(temp_read_result);
	}

	return SUCCESS;
}
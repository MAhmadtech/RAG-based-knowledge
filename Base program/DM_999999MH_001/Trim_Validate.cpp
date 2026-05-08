#include	"includes.h"

enum ONOFF
{
	Disable = 0,
	Enable,
};

// prototypes
int	BG_TRIM_Validate( ONOFF enable_or_disable, double trim_target, int &DSIndex, int wait_time);
int	IREF_TRIM_Validate( ONOFF enable_or_disable, double trim_target, int &DSIndex, int wait_time);
int	RINT_TRIM_Validate( ONOFF enable_or_disable, double trim_target, int &DSIndex, int wait_time );
int	PLL_TRIM_Validate( ONOFF enable_or_disable, double trim_target, int &DSIndex, int wait_time);
int	CSA_TRIM_Validate( ONOFF enable_or_disable, double trim_target, int &DSIndex, int wait_time);
int	VREF_TRIM_Validate( ONOFF enable_or_disable, double trim_target, int &DSIndex, int wait_time );
int	TSD_TRIM_Validate( ONOFF enable_or_disable, double trim_target, int &DSIndex, int wait_time );

// Test Function: Trim_Validate
ETS_PRGFLOW_FUNC Trim_Validate( int DSIndex, LPCTSTR TestLabel )
{
	CPP_TT_LOGGING(1, 1, DSIndex); // CPP_TT_LOGGING(subtest_code, overall_code, ds_index) See funtion for notes on operation. 

    //////////////////////////////////////
    // Update test numbering information
    SetTestNumber( TestNmbr[DSIndex] );
    SetSubTestNumber( SubTestNmbr[DSIndex] );

	double		bg_target = 1.200,				//V Bandgap
				iref_target = 10,				//uA reference current
				pll_target = 25,				//Need to trim to 25MHz
				csa_target = 1.2,				//Need to trim to 165 C
				vref_target = 1.9,				//Trim to 1.9
				tsd_target = 0,					//Need to set this once I hear back from Christy
				rint_target = 25.0;				//Need to make sure that the frequency is about 25MHz

	int			bg_wait = 6000,			//usec
				iref_wait = 5000,		//usec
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
				CBIT_17_Connect_25K_Resistor_to_1ROSC,						//connect 25K resistor to ROSC
				CBIT_33_Connect_a_100Ohm_resistor_between_SENP_and_SENN, 	//short SENN to SENP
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

	sp100set(VBB1_SPU_GP, SP_FV, 12, SP_30V, SP_100MA ); //typically power up VBB on the part to 12V 
	
	lwait(500);

	if(temperature == HOT)
		lwait(10 MSEC);

//	Test_Mode_Unlock();	Need to fix this later, below is the temporary method
	serial.write(0x84, 0xFEED);
	serial.write(0x84, 0xDACE); 
	serial.run();
	lwait(10 MSEC);

	if(temperature == HOT)
	{
		serial.write(0x84, 0xFEED);
		serial.write(0x84, 0xDACE); 
		serial.run();
	}

	serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
	serial.run();
	serial.dequeue(temp_read_result);

	FOR_EACH_SITE(site)
	{
		if(temp_read_result[site] != 2)
		{
			serial.write(0x84, 0xFEED);
			serial.write(0x84, 0xDACE); 
			serial.run();
			lwait(10 MSEC);

			serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
			serial.run();
			serial.dequeue(temp_read_result);
		}
	}


	BG_TRIM_Validate	( Enable,	bg_target,		DSIndex, bg_wait);		//calls the function that runs the BG Sims		//Working as of 9/8/2023
	CSA_TRIM_Validate	( Enable,	csa_target,		DSIndex, csa_wait);		//calls the function that runs the CSA Sims		//Not working right now, need to work with Federico and Christy
	IREF_TRIM_Validate	( Enable,	iref_target,	DSIndex, iref_wait);	//calls the function that runs the IREF Sims	//Disabled for now, Unable to mux out the IREF
	PLL_TRIM_Validate	( Enable,	pll_target,		DSIndex, pll_wait);		//calls the function that runs the PLL Sims		//Working as of 9/26/2023
	RINT_TRIM_Validate	( Enable,	rint_target,	DSIndex, rint_wait);	//calls the function that runs the RINT Sims	//Working as of 10/30/2023
	VREF_TRIM_Validate	( Enable,	vref_target,	DSIndex, vref_wait);	//calls the function that runs the VREF Sims	//Working as of 9/14/2023
	TSD_TRIM_Validate	( Enable,	tsd_target,		DSIndex, tsd_wait);		//calls the function that runs the TSD Sims		//Not written yet, on hold for now

	qmsset(QMSA_GP, QMS_OFF, QMS_100KHZ );

	CPP_TT_LOGGING(1, 0, DSIndex); // CPP_TT_LOGGING(subtest_code, overall_code, ds_index) See funtion for notes on operation. 

	apu12setcapload(VREF_APU0_GP, APU12_OFF, 1.9, APU12_3p6V, APU12_200MA, 5, APU12_PIN_TO_VI );
	sp100set(VBB1_SPU_GP, SP_OFF, 0, SP_30V, SP_100MA ); //typically power up VBB on the part to 12V 
	apu12set( VREF_APU0_GP , APU12_OFF, 0.0, APU12_3p6V, APU12_200MA, APU12_PIN_TO_VI );

	dpinforce( "PWM", "-", DIG_HI_1p8, DIG_LO );
	dpinviset( "PWM", DPIN_OFF, DIG_HI_1p8, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF);	//Pullup on PWM (SCK) 
	dpinforce( "GPBUF", "-", DIG_HI_3, DIG_LO );
	dpinviset( "GPBUF", DPIN_OFF, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on GPBUF (SDS)
	lwait(1 MSEC);

	gpropenk(	GPK7_Connect_SPU_to_VBB1 ); //connect SPU to VBB1

	cbitopen( CBIT_49_Connect_VREF_and_VREG_to_GND );
	cbitopen(	CBIT_7_GND_to_SENN_Need_to_close_CBIT_12_as_Well,
				CBIT_12_Disconnect_SENP_and_SENN_from_DPINs_and_connect_to_other_resources,
				CBIT_17_Connect_25K_Resistor_to_1ROSC,
				//CBIT_36_Connect_VBB1_to_22uF_Cap_Disconnect_VBB1_From_VBB2,	//Connect 22uF cap to VBB
				CBIT_49_Connect_VREF_and_VREG_to_GND );

	//cbitopen(	CBIT_17_Connect_25K_Resistor_to_1ROSC,
	//			//CBIT_36_Connect_VBB1_to_22uF_Cap_Disconnect_VBB1_From_VBB2,	//Connect 22uF cap to VBB
	//			CBIT_49_Connect_VREF_and_VREG_to_GND );


    return( msSiteStat( MS_ALL ) ); // Return w/status
} // END_ETS_PRGFLOW_FUNC

int	BG_TRIM_Validate( ONOFF enable_or_disable, double bg_target, int &DSIndex, int bg_wait)
{
	if( enable_or_disable == Enable )
	{
		RESULTS_STR	results[NUM_SITES];

		//	 __             __   __        __      __   __   ___    ___  __          
		//	|__)  /\  |\ | |  \ / _`  /\  |__)    |__) |__) |__  __  |  |__) |  |\/| 
		//	|__) /~~\ | \| |__/ \__> /~~\ |       |    |  \ |___     |  |  \ |  |  | 
		//

														//The AMUX are by default setup to come out of NCX
		tmMap.dft_ctrl0.b.nc0_dft_en = 0;				//Make sure that nc0_dft_en is set to 0 otherwise NC0 is forced to GND
		serial.write(tmMap.dft_ctrl0); 
		tmMap.ana_test0.b.amux_en = 1;					//Enable AMUX0
		serial.write(tmMap.ana_test0); 
		tmMap.ana_test2.b.asel_vbg = 7;					//Mux out bandgap to the AMUX0, we think it should be a 1, but some reason it only works with 7 according to Federico -TB
		serial.write(tmMap.ana_test2); 
		serial.run();
		lwait(bg_wait);

		apu12set( NC0_APU6_GP , APU12_FI, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
		lwait(15 MSEC);
		apu12mv( NC0_APU6_GP, 40, 13.0);
		groupgetresults( results, NUM_SITES );
		msLogResultAll(DSIndex++, results );	
		if(fastBin()) return( msSiteStat( MS_ALL ) );

		tmMap.ana_test0.b.amux_en = 0;					//Disable AMUX0
		serial.write(tmMap.ana_test0); 
		tmMap.ana_test2.b.asel_vbg = 0;					//Turn off the Mux VBG
		serial.write(tmMap.ana_test2); 
		serial.run();
		lwait(500);
			
		apu12set( NC0_APU6_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	}
	else
	{
		DSIndex+=1;
		SetSubTestNumber(SubTestNmbr[DSIndex]);
	}

	return SUCCESS;
}
int	CSA_TRIM_Validate( ONOFF enable_or_disable, double csa_target, int &DSIndex, int csa_wait)
{
	if( enable_or_disable == Enable )
	{

		RESULTS_STR	results[NUM_SITES];

		int			site = 0,
					loop_count = 0,
					i = 0;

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

		apu12set( SENP_OUTC_APU12_GP , APU12_FV, 0.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI ); //Set the voltage to the comparator to be about half of the voltage of the signal
		apu12set( SENN_APU13_GP , APU12_FV, 0.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI ); //Set the voltage to the comparator to be about half of the voltage of the signal
		lwait(10 MSEC);

		cbitopen(CBIT_7_GND_to_SENN_Need_to_close_CBIT_12_as_Well);
		lwait(3 MSEC);

		qmsmv( QMSB_GP, QMS_PREC, 40, 13.0 );
		groupgetresults( results, NUM_SITES );
		msLogResultAll(DSIndex++, results );

		//Cleanup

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

	}
	else
	{
		DSIndex+=1;
		SetSubTestNumber(SubTestNmbr[DSIndex]);
	}

	return SUCCESS;
}
int	IREF_TRIM_Validate( ONOFF enable_or_disable, double iref_target, int &DSIndex, int iref_wait)
{
	int site;

	if( enable_or_disable == Enable )
	{
		RESULTS_STR	results[NUM_SITES];

		serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
		serial.run();
		serial.dequeue(temp_read_result);

		FOR_EACH_SITE(site)
		{
			if(temp_read_result[site] != 2)
			{
				serial.write(0x84, 0xFEED);
				serial.write(0x84, 0xDACE); 
				serial.run();
				lwait(10 MSEC);

				serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
				serial.run();
				serial.dequeue(temp_read_result);
			}
		}		

		tmMap.ana_test0.b.amux_en = 1;					//Enable AMUX0
		serial.write(tmMap.ana_test0); 
		tmMap.ana_test2.b.asel_iref = 1;				//Mux out IREF to the AMUX0
		tmMap.ana_test2.b.asel_ibias = 7;
		serial.write(tmMap.ana_test2); 
		serial.run();
		lwait(iref_wait);

		apu12set(NC0_APU6_GP, APU12_FV, 0.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI ); //Set the voltage on NC0 to be 0V to measure the current
		lwait(iref_wait);
		apu12mi(NC0_APU6_GP, APU12_MI_1X, 500, 13.0 );
		groupgetresults( results, NUM_SITES );
		msScaleDataAll ( -1E3, results, NUM_SITES );	// - mA to uA

		//IB_Post_Trim
		msLogResultAll( DSIndex++, results );				
		if(fastBin()) return( msSiteStat( MS_ALL ) );

		tmMap.ana_test0.b.amux_en = 0;					//Disable AMUX0
		serial.write(tmMap.ana_test0); 
		tmMap.ana_test2.b.asel_vbg = 0;					//Turn off the Mux IREF
		serial.write(tmMap.ana_test2); 
		serial.run();
		lwait(500);

		apu12set(NC0_APU6_GP, APU12_OFF, 0.0, APU12_30V, APU12_100UA, APU12_PIN_TO_VI );

	}
	else
	{
		DSIndex+=1;
		SetSubTestNumber(SubTestNmbr[DSIndex]);
	}

	return SUCCESS;
}
int	PLL_TRIM_Validate( ONOFF enable_or_disable, double pll_target, int &DSIndex, int pll_wait)
{
	if( enable_or_disable == Enable )
	{
		RESULTS_STR	ontime[NUM_SITES],
					offtime[NUM_SITES],
					freq_calc[NUM_SITES];
	
		double		sim_pll_osc[NUM_SITES],
					sim_pll_osc_slow_clock_frequency[NUM_SITES];		

		int site;

		serial.write(ms_trim_cfg0);

		tmMap.ana_test0.b.amux_en = 0;				//Disable AMUX0
		serial.write(tmMap.ana_test0);

		tmMap.dft_ctrl0.b.nc0_dft_en = 1;			//Enabled DMUX0 (NC0)
		serial.write(tmMap.dft_ctrl0);

		tmMap.dft_dmux.b.dmux0_sel = 2;				//application clock divided by 16
		serial.write(tmMap.dft_dmux);

		tmMap.ana_test1.b.clk_sel = 1;				//1 = pll_clk/10
		serial.write(tmMap.ana_test1);

		//Select PLL or RCO clock //This seems to knock the part out of test mode
		tmMap.clkm_ctrl.b.app_clk_sel = 1;				// Choose PLL clock=1 , not RCO clock=2
		serial.write(tmMap.clkm_ctrl);
		serial.run();

		apu12set( LSCOMPIN_OUTB_APU11_GP , APU12_FV, 1.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI ); //Set the voltage to the comparator to be about half of the voltage of the signal
		lwait( 1 MSEC );

		cbitclose(	CBIT_19_Connect_NC0BUF_to_NC0_and_Disconnect_APU_and_Connect_QMS_to_nFLT_if_CBIT_16_is_on,	//Connect DPIN to NC0
					CBIT_45_Connect_to_comparator_and_disconnect_DPIN_from_NC0BUF );							//Connect DPIN to comparator

		lwait(pll_wait);

		qtmumode( QTMU_GP, QTMU_TIMER, QTMU_ARMOUTOFF );
		dpinrcvset("NC0", DPIN_RCV_IO, 1.5, 1.0, MS_ALL );	
		qtmustart(QTMU_GP, "NC0", QTMU_RCVL, QTMU_POS, 0, 200, 0.0 );	//Measure the ON time
		qtmustop(QTMU_GP, "NC0", QTMU_RCVL, QTMU_NEG, 0, 200, 0.0 );	//

		qtmuarm( QTMU_GP, "AUTO", 20, QTMU_EDGE, QTMU_POS );
		lwait(pll_wait);
		qtmumt( QTMU_GP, QTMU_READTIME, 400 , -1, -1, 1 ); //Measure ON time
		groupgetresults(ontime, NUM_SITES);
		msLogResultAll( DSIndex++, ontime );		// PLL Ref Post Trim

		qtmumode( QTMU_GP, QTMU_TIMER, QTMU_ARMOUTOFF );
		dpinrcvset("NC0", DPIN_RCV_IO, 1.5, 1.0, MS_ALL );	
		qtmustart(QTMU_GP, "NC0", QTMU_RCVH, QTMU_NEG, 0, 200, 0.0 );	//Measure the OFF time
		qtmustop(QTMU_GP, "NC0", QTMU_RCVH, QTMU_POS, 0, 200, 0.0 );	

		qtmuarm( QTMU_GP, "AUTO", 20, QTMU_EDGE, QTMU_POS );
		lwait(pll_wait);
		qtmumt( QTMU_GP, QTMU_READTIME, 400 , -1, -1, 1 ); //Measure OFF time
		groupgetresults(offtime, NUM_SITES);
		msLogResultAll( DSIndex++, offtime );		// PLL Ref Post Trim	

		FOR_EACH_SITE(site)
		{
			freq_calc[site].value = (1/((offtime[site].value + ontime[site].value)*1E-3)) * 16; //Calculate the frequency in MHz
			sim_pll_osc_slow_clock_frequency[site] = freq_calc[site].value / 16;
			sim_pll_osc[site] = freq_calc[site].value;
			msLogResult(site, DSIndex, freq_calc[site].value );
			msLogResult(site, DSIndex + 1, sim_pll_osc_slow_clock_frequency[site] );
		}
		if(fastBin()) return( msSiteStat( MS_ALL ) );
		DSIndex+= 2;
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

	}
	else
	{
		DSIndex+=3;
		SetSubTestNumber(SubTestNmbr[DSIndex]);
	}

	return SUCCESS;
}
int	RINT_TRIM_Validate( ONOFF enable_or_disable, double rint_target, int &DSIndex, int rint_wait )
{
	if( enable_or_disable == Enable )
	{
		RESULTS_STR	ontime[NUM_SITES],
					offtime[NUM_SITES],
					freq_calc[NUM_SITES];

		cbitopen( CBIT_17_Connect_25K_Resistor_to_1ROSC );
		lwait(1 MSEC);

		int			site = 0,
					loop_count = 0,
					i = 0;

		double		sim_rint_osc[NUM_SITES],		// holds PLL Ref (fine) for each major carry bit
					sim_rint_osc_slow_clock_frequency[NUM_SITES];

		serial.write(0x84, 0xFEED);
		serial.write(0x84, 0xDACE); 
		serial.run();
		lwait(10 MSEC);

		serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
		serial.run();
		serial.dequeue(temp_read_result);

		FOR_EACH_SITE(site)
		{
			if(temp_read_result[site] != 2)
			{
				serial.write(0x84, 0xFEED);
				serial.write(0x84, 0xDACE); 
				serial.run();
				lwait(10 MSEC);

				serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
				serial.run();
				serial.dequeue(temp_read_result);
			}
		}	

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

		cbitclose(	CBIT_19_Connect_NC0BUF_to_NC0_and_Disconnect_APU_and_Connect_QMS_to_nFLT_if_CBIT_16_is_on,	//Connect DPIN to NC0
					CBIT_45_Connect_to_comparator_and_disconnect_DPIN_from_NC0BUF );							//Connect DPIN to comparator

		lwait(rint_wait);

		qtmumode( QTMU_GP, QTMU_TIMER, QTMU_ARMOUTOFF );
		dpinrcvset("NC0", DPIN_RCV_IO, 1.5, 1.0, MS_ALL );	
		qtmustart(QTMU_GP, "NC0", QTMU_RCVL, QTMU_POS, 0, 200, 0.0 );	//Measure the ON time
		qtmustop(QTMU_GP, "NC0", QTMU_RCVL, QTMU_NEG, 0, 200, 0.0 );	//

		qtmuarm( QTMU_GP, "AUTO", 100, QTMU_EDGE, QTMU_POS );
		lwait(rint_wait);
		qtmumt( QTMU_GP, QTMU_READTIME, 400 , -1, -1, 1 ); //Measure ON time
		groupgetresults(ontime, NUM_SITES);

		qtmumode( QTMU_GP, QTMU_TIMER, QTMU_ARMOUTOFF );
		dpinrcvset("NC0", DPIN_RCV_IO, 1.5, 1.0, MS_ALL );	
		qtmustart(QTMU_GP, "NC0", QTMU_RCVH, QTMU_NEG, 0, 200, 0.0 );	//Measure the OFF time
		qtmustop(QTMU_GP, "NC0", QTMU_RCVH, QTMU_POS, 0, 200, 0.0 );	

		qtmuarm( QTMU_GP, "AUTO", 1, QTMU_EDGE, QTMU_POS );
		lwait(rint_wait);
		qtmumt( QTMU_GP, QTMU_READTIME, 400 , -1, -1, 1 ); //Measure OFF time
		groupgetresults(offtime, NUM_SITES);

		FOR_EACH_SITE(site)
		{
			freq_calc[site].value = (1/((offtime[site].value + ontime[site].value)*1E-3)) * 16; //Calculate the frequency in MHz
			sim_rint_osc_slow_clock_frequency[site] = freq_calc[site].value / 16; //slow clock frequency
			sim_rint_osc[site] = freq_calc[site].value;
			msLogResult(site, DSIndex, freq_calc[site].value );
			msLogResult(site, DSIndex + 1, sim_rint_osc_slow_clock_frequency[site] );
		}
		if(fastBin()) return( msSiteStat( MS_ALL ) );
		DSIndex+= 2;

		apu12set( LSCOMPIN_OUTB_APU11_GP , APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI ); //Set the voltage going into the comparator
		lwait( 1 MSEC );

		cbitopen(	CBIT_19_Connect_NC0BUF_to_NC0_and_Disconnect_APU_and_Connect_QMS_to_nFLT_if_CBIT_16_is_on,	//Disconnect DPIN from NC0
					CBIT_45_Connect_to_comparator_and_disconnect_DPIN_from_NC0BUF );							//Disconnect DPIN from comparator

		qtmumode( QTMU_GP , QTMU_OFF, QTMU_ARMOUTOFF ); //Turn off QTMU

		cbitclose( CBIT_17_Connect_25K_Resistor_to_1ROSC );

	}
	else
	{
		DSIndex+=1;
		SetSubTestNumber(SubTestNmbr[DSIndex]);
	}

	return SUCCESS;
}
int	VREF_TRIM_Validate( ONOFF enable_or_disable, double vref_target, int &DSIndex, int vref_time )
{
	if( enable_or_disable == Enable )
	{
		RESULTS_STR	results[NUM_SITES];

		apu12set( VREF_APU0_GP , APU12_FI, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
		lwait( 2000 );
		apu12mv( VREF_APU0_GP, 20, 13.0);
		groupgetresults( results, NUM_SITES );
		msLogResultAll(DSIndex++, results );	
		if(fastBin()) return( msSiteStat( MS_ALL ) );

		apu12set( VREF_APU0_GP , APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );

	}
	else
	{
		DSIndex+=1;
		SetSubTestNumber(SubTestNmbr[DSIndex]);
	}

	return SUCCESS;
}
int	TSD_TRIM_Validate( ONOFF enable_or_disable, double tsd_target, int &DSIndex, int tsd_wait )
{
	if( enable_or_disable == Enable )
	{
		ACCUMULATOR_STR accum[NUM_SITES];
		RESULTS_STR	results[NUM_SITES],
					TSD_Results[NUM_SITES],
					TSD_Fall_Results[NUM_SITES];

		double		TSD_Hyst[NUM_SITES];

		int			site,
					//calc_cnt,
					//trim_code[NUM_SITES],
					loop_count = 0,
					i = 0;

		double		sim_tsd[NUM_SITES],			// holds the data for all measured TSD Voltages
					TSD_Thresh = 0.1,
					TSD_Fall_Thresh = 1;
					//trim_error[NUM_SITES],
					//sim_error[NUM_SITES],
					//calc_value[NUM_SITES][128];

		cbitclose(	CBIT_22_Connect_QMS_to_NC1);

		tmMap.dft_ctrl0.b.nc0_dft_en = 0;				//Make sure that nc0_dft_en is set to 0 otherwise NC0 is forced to GND
		tmMap.dft_ctrl0.b.nc1_dft_en = 1;				//Enable DMUX on NC1
		serial.write(tmMap.dft_ctrl0); 
		tmMap.ana_test0.b.amux_en = 1;					//Enable AMUX0
		serial.write(tmMap.ana_test0); 
		tmMap.ana_test2.b.asel_tsd = 6;					//Mux out bandgap to the AMUX0, we think it should be a 1, but some reason it only works with 7 according to Federico -TB
		tmMap.ana_test2.b.asel_ibias = 7;				//for tempen on VTSDSEL on with IDSC off to bring out 2VBE
		serial.write(tmMap.ana_test2); 
		tmMap.dft_dmux.b.dmux1_sel = 75;				//Mux out tsd_ok_ai to NC1
		serial.write(tmMap.dft_dmux);

		serial.run();
		lwait(tsd_wait);

		tmMap.ana_test2.b.asel_iref = 0;
		tmMap.ana_test2.b.asel_tsd = 5;				//for temp en on VTSDSEL on with IDSC off to bring out 2VBE
		serial.write(tmMap.ana_test2);

		serial.run();
		lwait(tsd_wait);

		mcuconnect( MCU_CH0, "GROUP%d, GROUP%d", NC0_APU6_GP, QMSA_GP); //Connect NC0 and NC1 to the clock

		apu12set(NC0_APU6_GP, APU12_FVAWG, 0.5, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI ); //Start the awg at 0.5V on NC0
		apu12set(NC1_APU7_GP, APU12_FI, 0.0, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI ); //Force the current on NC1 to 0V to measure the voltage
		qmsset(QMSA_GP, QMS_2V, QMS_100KHZ );

		apu12awgselect( NC0_APU6_GP, "TSD_Ramp_AWG", 1, (sizeof(TSD_Ramp_AWG_Data)/sizeof(double)), 0 );

		apu12adcmode( NC0_APU6_GP, APU12_MV, 1 );					//NC0
		qmsadcmode( QMSA_GP, QMS_ADC16 );							//QMS0GP to NC1
		lwait(tsd_wait);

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
		groupgetresults( TSD_Results, NUM_SITES );

		dspwhereat( "NC1_TSD_OT", 100, (sizeof(TSD_Ramp_AWG_Data)/sizeof(double)), TSD_Thresh );	//search apu for when the Voltage starts
		groupgetresults( results, NUM_SITES );

		FOR_EACH_SITE( site )
		{
			accum[site].start = (int)results[site].value;
			accum[site].stop = (int)results[site].value;
		}
		groupsetaccumulator( accum, NUM_SITES );
		average( "NC0_AWG", USE_ACCUM, USE_ACCUM );
		groupgetresults( TSD_Fall_Results, NUM_SITES );

		FOR_EACH_SITE(site)
		{	
			sim_tsd[site] = TSD_Results[site].value;
		}

		msLogResultAll(DSIndex++, TSD_Results );
		msLogResultAll(DSIndex++, TSD_Fall_Results );

		FOR_EACH_SITE(site)
		{
			TSD_Hyst[site] = abs(TSD_Results[site].value - TSD_Fall_Results[site].value); //calculate hyst (Rise - Fall)
			msLogResult(site, DSIndex, TSD_Hyst[site]);
		}
		DSIndex++;
		SetSubTestNumber(SubTestNmbr[DSIndex]);

		apu12set(NC0_APU6_GP, APU12_OFF, 0.0, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI ); //Start the awg at 0.5V on NC0
		apu12set(NC1_APU7_GP, APU12_OFF, 0.0, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI ); //Force the current on NC1 to 0V to measure the voltage

		cbitopen(	CBIT_22_Connect_QMS_to_NC1);

	}
	else
	{
		DSIndex+=3;
		SetSubTestNumber(SubTestNmbr[DSIndex]);
	}

	return SUCCESS;
}

//    if(( location == PROBETEST ) && ((probe_pass == POSTBAKE1 )||(probe_pass == POSTBAKE2 )))
//		return( msSiteStat( MS_ALL ) );
//     
//	double		bg_target = 1.202,				//V		
//				ib_target = 10,					//uA
//				pll_target = 31.25,				//MHz
//				csa_target = 1.2;				//V
//
//
//	int			bg_wait = 1500,			//usec
//				iref_wait = 1000,		//usec
//				pll_wait = 1000,		//usec
//				csa_wait = 1000;		//usec
//
//	int site;
//
//	RESULTS_STR	results[NUM_SITES];
//	RESULTS_STR	PLL_freq[NUM_SITES];
//	RESULTS_STR ontime[NUM_SITES];
//	RESULTS_STR	offtime[NUM_SITES];
//
//	test_block=TRIM_VALIDATE;
//
//	int	dss_divider = (int)(MASTER_CLOCK_FREQ_50MHZ/(FREQ_50KHZ));
//	dpinperiod( dss_divider );
//	
//	cbitclose(	ROSC_to_NC_or_24p9k_K59, 
//				nFLT_PIN22_to_NC_or_QMSB_K54,
//				VREF_to_NC_or_CAP_K8);
//	gprclosem(	VBB_PIN11_SPUD_GPM12, 
//				VIN_PIN21_APU21_GPM26, 
//				nFLT_PIN22_APU22_GPM27,
//				SENN_PIN20_APU20_GPM25);
//	gprclosek(	VBIAS_PIN16_APU16_GPK17,
//				VREF_PIN7_APU7_GPK8);
//	lwait(2 MSEC);
//
//	dpinforce( "PWM", "0", DIG_HI_3, DIG_LO );
//	dpinviset( "PWM", DPIN_LOAD, DIG_HI_3, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on PWM (SCK) 
//	if(TM_FGRD_pullup == true) //Change Boolean in Continuity
//	{	
//		dpinforce( "GPBUF", "0", DIG_HI_3, DIG_LO );
//		dpinviset( "GPBUF", DPIN_LOAD, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on GPBUF (SDS)
//	} 
//
//	sp100set(VBB_SPUD_GP, SP_FV, 20.0, SP_100V, SP_100MA );
//	apu12set(VBIAS_APU16_GP, APU12_FV, 13.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
//	apu12set(VIN_APU21_GP, APU12_FV, 5.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
//	apu12set(VREF_APU7_GP, APU12_FV, 2.5, APU12_3p6V, APU12_200MA, APU12_PIN_TO_VI );
//	lwait(1 MSEC);
//	dpinforce( "PWM", "1", DIG_HI_3, DIG_LO );
//	dpinforce( "GPBUF", "1", DIG_HI_3, DIG_LO );
//	lwait(500);
//	//RLEV TTR: modify serial.write() to allow for 2 byte writes, can combine TM unlock with following 4 byte writes...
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
//	if(temp_read_result[0] != 2)
// 		lwait(1); 
//
////unsigned long	ms_write_data[NUM_SITES];
//////For debug, write values to trim shadows:
////FOR_EACH_SITE(site)
////	ms_write_data[site] = ms_trim_cfg0[site].frame.fields.content; //671613434;		
////serial.write((int)0x0104, ms_write_data);	//SH0_REG4 trim_cfg0 (ms_trim_cfg0, EE0_Reg4)
////serial.run();
////FOR_EACH_SITE(site)
////	ms_write_data[site] = ms_trim_cfg1[site].frame.fields.content; //64;		
////serial.write((int)0x0108, ms_write_data);	//SH0_REG5 trim_cfg1 (ms_trim_cfg1, EE0_Reg5)
////serial.run();
//
//
//
//
//	//serial.read(0x4004);	//should read 0x03330119
//	//serial.run();
//	//serial.dequeue(temp_read_result);
//
//	serial.read(tmMap.hw_password_status);			//2-in Test Mode, 1-in User Mode, 0-in Application Mode
//	serial.run();
//	serial.dequeue(temp_read_result);
///*	
//	serial.read(tmMap.hw_password_ctrl);			//2-in Test Mode, 1-in User Mode, 0-in Application Mode
//	serial.run();
//	serial.dequeue(temp_read_result);
//*/
//
//	//serial.read(tmMap.trim_cfg0); 
//	//serial.run();
//	//serial.dequeue(temp_read_result);
//
//	tmMap.pin_ctrl.b.nflt_pup = 0;				//disable nFLT pullup
//	tmMap.pin_ctrl.b.pwmspd_pup = 0;			//disable PWM pullup
//	tmMap.pin_ctrl.b.fgrd_pup = 0;				//disable FGRD pullup
//	tmMap.pin_ctrl.b.nbrake_pup = 0;			//disable SENN pullup
//	serial.write(tmMap.pin_ctrl);
//	serial.run();
//	lwait(1 MSEC);
//
//	tmMap.gpio_out_en.b.io_out_en = 0;				//disable open drain driver on FGRD and nFLT
//	serial.write(tmMap.gpio_out_en);
//	serial.run();
//
//	tmMap.analog_test2.b.sply_en_brake = 1;		//send supply rail for switches to measure BG, reg voltages to SENN
//	serial.write(tmMap.analog_test2);
//	serial.run();
//	lwait(1 MSEC);
//
//	//8V supply on SENN is power for internal MUX switch
//	apu12set(SENN_APU20_GP, APU12_FV, 8.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
//	qmsset(nFLT_QMSB_GP, QMS_5V, QMS_10KHZ );
//	lwait(1 MSEC);
//	//
//
//	tmMap.dft_ctrl0.b.amux_en = 1; //enable AMUX0 on nFLT
//	serial.write(tmMap.dft_ctrl0);
//	serial.run();
//
//	tmMap.analog_test2.b.asel_vbg =	1;	//BG to AMUX0 on nFLT
//	serial.write(tmMap.analog_test2);
//	serial.run();
//
//	serial.read(tmMap.analog_test2);
//	serial.run();
//	serial.dequeue(temp_read_result);
//
//	//BG PostTrim
//	lwait(bg_wait);
//	qmsmv( nFLT_QMSB_GP, QMS_PREC, 21, 5 );
//	groupgetresults( post_trim_BG, NUM_SITES );
//
//	//Turn off BG MUX
//	tmMap.analog_test2.b.asel_vbg =	0;			//remove BG from AMUX0
//	tmMap.analog_test2.b.sply_en_brake = 0;		//remove switch supply rail from SENN
//	serial.write(tmMap.analog_test2);
//	serial.run();
//	lwait(500);
//	qmsset(nFLT_QMSB_GP, QMS_OFF, QMS_10KHZ );
//
//	tmMap.dft_ctrl0.b.amux_en = 0; //turn off AMUX0 on nFLT
//	serial.write(tmMap.dft_ctrl0);
//	serial.run();
//
//	msLogResultAll( DSIndex++, post_trim_BG );				
//	if(fastBin()) return( msSiteStat( MS_ALL ) );
//
//	apu12set(SENN_APU20_GP, APU12_FV, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
//	apu12set(SENN_APU20_GP, APU12_FV, 0.0, APU12_30V, APU12_100UA, APU12_PIN_TO_VI );
//
//// AC code
////	tmMap.dft_ctrl0.b.amux1_en = 1;
//// BA code
//	tmMap.dft_ctrl0.b.amux_en = 2; //enable AMUX1 on SENN
//	tmMap.analog_test1.b.asel_iref = 1;
//	serial.write(tmMap.dft_ctrl0);
//	serial.write(tmMap.analog_test1);
//	serial.run();
//	lwait(iref_wait);
//
//	apu12mi(SENN_APU20_GP, APU12_MI_1X, 4000, 10.0 );
//	groupgetresults( results, NUM_SITES );
//	msScaleDataAll ( -1E3, results, NUM_SITES );	// - mA to uA
//	
////	tmMap.dft_ctrl0.b.amux1_en = 0;
//	tmMap.dft_ctrl0.b.amux_en = 0;    //turn off AMUX1 on SENN
//	tmMap.analog_test1.b.asel_iref = 0;
//	serial.write(tmMap.dft_ctrl0);
//	serial.write(tmMap.analog_test1);
//	serial.run();
//
//	msLogResultAll( DSIndex++, results );				
//	if(fastBin()) return( msSiteStat( MS_ALL ) );
//
//
//	apu12set(SENN_APU20_GP, APU12_OFF, 0.0, APU12_30V, APU12_100UA, APU12_PIN_TO_VI );
//
//	//disconnect QMS and APU from nFLT to reduce stray capacitance...
//	cbitopen(nFLT_PIN22_to_NC_or_QMSB_K54);
//	gpropenm(nFLT_PIN22_APU22_GPM27);
//	lwait(2 MSEC);
//	
//	qtmumode( QTMU_GP, QTMU_TIMER, QTMU_ARMOUTOFF );
//	dpinrcvset("nFLT", DPIN_RCV_IO, 1.315, 1, MS_ALL );	
//	qtmustart(QTMU_GP, "nFLT", QTMU_RCVH, QTMU_NEG, 0, 0, 0.0 );
//	qtmustop(QTMU_GP, "nFLT", QTMU_RCVH, QTMU_NEG, 10, 0, 0.0 ); 
//
//	tmMap.dft_ctrl0.b.nflt_dft_en = 1;		//enabled DMUX0 (nFLT)
//	//tmMap.dft_dmux.b.dmux0_sel = 16;		//Analog PLL_CLK to DMUX0/nFLT
//	tmMap.dft_dmux.b.dmux0_sel = 17;		//pll_clk_ai	
//	//tmMap.analog_test1.b.clk_sel = 1;		//Divide PLL CLK by 2
//	serial.write(tmMap.dft_ctrl0);
//	serial.write(tmMap.dft_dmux);
//	serial.write(tmMap.analog_test1);
//	serial.run();
//	lwait(pll_wait);
//
//////DEBUG PLL DUTY CYCLE TEST 
////
////	//setup to move signal from nflt to PWM
////	tmMap.dft_ctrl0.b.nflt_dft_en = 0;		//Disabled DMUX0 (nFLT)
////	serial.write(tmMap.dft_ctrl0);
////	serial.run();
////	lwait(2 MSEC);
////	tmMap.dft_ctrl0.b.pwmspd_dft_en = 1;	//enabled DMUX0 (PWM)
////	tmMap.dft_dmux.b.dmux1_sel = 17;		//Analog PLL_CLK to DMUX1/PWM
////	serial.write(tmMap.dft_dmux);
////	serial.write(tmMap.dft_ctrl0);
////	serial.run();
////	lwait(pll_wait);
////
////
////	tmMap.dft_ctrl0.b.pwmspd_dft_en = 0;	//disabled DMUX0 (PWM)
////	tmMap.dft_dmux.b.dmux2_sel = 17;		//Analog PLL_CLK to DMUX0/FGRD
////	tmMap.dft_ctrl0.b.fgrd_dft_en = 1;		//enabled DMUX0 (FGRD)
////	serial.write(tmMap.dft_ctrl0);
////	serial.write(tmMap.dft_dmux);
////	serial.write(tmMap.analog_test1);
////	serial.run();
////	lwait(pll_wait);
//
//	apu12set(VREF_APU7_GP, APU12_FV, 3.0, APU12_3p6V, APU12_200MA, APU12_PIN_TO_VI );	// Increase the swing on the NFLT pin
//	lwait(1 MSEC);
//
//	qtmuarm( QTMU_GP, "AUTO", 20, QTMU_EDGE, QTMU_POS ); 
//	lwait(pll_wait);
//	qtmumt( QTMU_GP, QTMU_READFREQ, 400 );
//	groupgetresults(PLL_freq, NUM_SITES); //results in kHz
//	
//	msScaleDataAll(10E-3, PLL_freq, NUM_SITES);	//convert to MHz
//
//// Now measure the on-time
//	dpinrcvset("nFLT", DPIN_RCV_IO, 1.34, 1, MS_ALL );	
//	qtmustart(QTMU_GP, "nFLT", QTMU_RCVH, QTMU_POS, 0, 0, 0.0 ); 
//	qtmustop(QTMU_GP, "nFLT", QTMU_RCVH, QTMU_NEG, 0, 10, 0.0 );
//	qtmuarm( QTMU_GP, "AUTO", 2000, QTMU_EDGE, QTMU_POS );
//	lwait(2 MSEC);
//	qtmumt( QTMU_GP, QTMU_READTIME, 400 ); 
//	groupgetresults(ontime, NUM_SITES);
//	groupgetresults(offtime, NUM_SITES);
//
//
//// Now measure the off-time
//	//qtmustart(QTMU_GP, "nFLT", QTMU_RCVH, QTMU_NEG, 0, 0, 0.0 );
//	//qtmustop(QTMU_GP, "nFLT", QTMU_RCVH, QTMU_POS, 1, 10, 0.0 );
//	//qtmuarm( QTMU_GP, "AUTO", 1, QTMU_EDGE, QTMU_POS );
//	//lwait(2 MSEC);
//	//qtmumt( QTMU_GP, QTMU_READTIME, 400 );
//	//groupgetresults(results, NUM_SITES);
//	//groupgetresults(offtime, NUM_SITES);
//	//msScaleDataAll( 1E-3, results, NUM_SITES );	// Convert to uS 
//	//msScaleDataAll( 1E-3, offtime, NUM_SITES );	// Convert to uS
//	//msLogResultAll( DSIndex++, results );	// Datalog the offtime				
//
////Now calulate off-time
//	FOR_EACH_SITE( site )
//	{	
//		offtime[site].value = (1000/(PLL_freq[site].value)) - ontime[site].value;
//	}	
//
//// Now calculate the Duty Cycle
//	FOR_EACH_SITE( site )
//	{
//		results[site].value = 100*(ontime[site].value/(1000/PLL_freq[site].value));	
//	}
//
//	//Turn off PLL MUX
//	tmMap.dft_ctrl0.b.nflt_dft_en = 0;		//disable DMUX0 (nFLT)
//	tmMap.dft_dmux.b.dmux0_sel = 0;			//disable Analog PLL_CLK to DMUX0/nFLT
//	tmMap.analog_test1.b.clk_sel = 0;		//disable Divide PLL CLK by 2
//	serial.write(tmMap.dft_ctrl0);
//	serial.write(tmMap.dft_dmux);
//	serial.write(tmMap.analog_test1);
//	serial.run();
//
////Log Results 
//	msLogResultAll( DSIndex++, PLL_freq );	//PLL_PostTrim
//	msLogResultAll( DSIndex++, ontime);		// PLL_TON_Check	
//	msLogResultAll( DSIndex++, offtime);	// PLL_TOFF_Check
//	//DSIndex++;
//	msLogResultAll( DSIndex++, results );	// Datalog the duty cycle				
//	if(fastBin()) return( msSiteStat( MS_ALL ) );
////
//// Check the RCO Clock
////
//	qtmustart(QTMU_GP, "nFLT", QTMU_RCVH, QTMU_NEG, 0, 250, 0.0 );
//	qtmustop(QTMU_GP, "nFLT", QTMU_RCVH, QTMU_NEG, 20, 0, 0.0 );
//	lwait(500);
//
//	tmMap.dft_ctrl0.b.nflt_dft_en = 1;		//enabled DMUX0 (nFLT)
//	tmMap.dft_dmux.b.dmux0_sel = 18;		//RCO_CLK to DMUX0/nFLT (18)
//	serial.write(tmMap.dft_ctrl0);
//	serial.write(tmMap.dft_dmux);
//	serial.run();
//
//	qtmuarm( QTMU_GP, "AUTO", 1, QTMU_EDGE, QTMU_NEG );
//	lwait(pll_wait);
//	qtmumt( QTMU_GP, QTMU_READFREQ, 400 );
//	groupgetresults(results, NUM_SITES);
//	msScaleDataAll(21E-3, results, NUM_SITES);
//
//	msLogResultAll( DSIndex++, results );				
//	if(fastBin()) return( msSiteStat( MS_ALL ) );
////
//// Clean up the test mode
////
//	tmMap.dft_ctrl0.b.nflt_dft_en = 0;		//disable DMUX0 (nFLT)
//	tmMap.dft_dmux.b.dmux0_sel = 0;			//disable Analog PLL_CLK to DMUX0/nFLT
//	serial.write(tmMap.dft_ctrl0);
//	serial.write(tmMap.dft_dmux);
//	serial.run();
//	//Cleanup your mess....
//	apu12set(SENN_APU20_GP, APU12_FV, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
//	dpinviset( "PWM", DPIN_OFF, DIG_HI_1p8, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on PWM (SCK) 
//	dpinviset( "GPBUF", DPIN_OFF, DIG_HI_1p8, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on GPBUF (SDI) 
//	dpinforce( "PWM", "0", DIG_HI_1p8, DIG_LO );
//	apu12set(VREF_APU7_GP, APU12_FV, 0.0, APU12_3p6V, APU12_200MA, APU12_PIN_TO_VI );
//	apu12set(VIN_APU21_GP, APU12_FV, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
//	apu12set(VBIAS_APU16_GP, APU12_FV, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
//	sp100set(VBB_SPUD_GP, SP_FV, 0.0, SP_100V, SP_100MA );
//	
//	lwait(1 MSEC);
//	
//	
//	apu12set(SENN_APU20_GP, APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
//	apu12set(VREF_APU7_GP, APU12_OFF, 0.0, APU12_3p6V, APU12_200MA, APU12_PIN_TO_VI );
//	apu12set(VIN_APU21_GP, APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
//	apu12set(VBIAS_APU16_GP, APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
//	sp100set(VBB_SPUD_GP, SP_OFF, 0.0, SP_100V, SP_100MA );
//	lwait (3 MSEC);
//
//	cbitopen(	ROSC_to_NC_or_24p9k_K59, 
//				nFLT_PIN22_to_NC_or_QMSB_K54);
//	gpropenm(	VBB_PIN11_SPUD_GPM12, 
//				VIN_PIN21_APU21_GPM26, 
//				nFLT_PIN22_APU22_GPM27,
//				SENN_PIN20_APU20_GPM25);
//	gpropenk(	VBIAS_PIN16_APU16_GPK17,
//				VREF_PIN7_APU7_GPK8);
////
//// Setup to measure CSA output voltage
////
//	dpinviset( "ROSC", DPIN_OFF, 5, DPIN_8V, DPIN_8UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL ); //remove pullup on ROSC because need to measure out of ROSC
//
//	cbitclose(	VREF_to_NC_or_CAP_K8, 
//				ROSC_PIN23_to_NC_or_QMSB_K55);
//	gprclosem(	VBB_PIN11_SPUD_GPM12, 
//				VIN_PIN21_APU21_GPM26,
//				ROSC_PIN23_APU23_GPM28);
//	gprclosek(	VBIAS_PIN16_APU16_GPK17,
//				VREF_PIN7_APU7_GPK8,
//				SENN_PIN15_APU15_GPK16,
//				SENP_PIN17_APU17_GPK18);
//	lwait(2 MSEC);
//
//	qmsset( QMSB_GP, QMS_5V, QMS_10KHZ );
//
//	dpinforce( "PWM", "0", DIG_HI_3, DIG_LO );
//	dpinviset( "PWM", DPIN_LOAD, DIG_HI_3, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on PWM (SCK) 
//	if(TM_FGRD_pullup == true) //Change Boolean in Continuity
//	{	
//		dpinforce( "GPBUF", "0", DIG_HI_3, DIG_LO );
//		dpinviset( "GPBUF", DPIN_LOAD, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on GPBUF (SDS)
//	}
//	
//	sp100set(VBB_SPUD_GP, SP_FV, 48.0, SP_100V, SP_100MA );
//	apu12set(VBIAS_APU16_GP, APU12_FV, 13.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
//	apu12set(VIN_APU21_GP, APU12_FV, 5.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
//	apu12set(VREF_APU7_GP, APU12_FV, 2.5, APU12_3p6V, APU12_200MA, APU12_PIN_TO_VI );
//	lwait(1 MSEC);
//	apu12set(SENP_APU17_GP, APU12_FV, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//	apu12set(SENN_APU15_GP, APU12_FV, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//	apu12set(ROSC_APU23_GP, APU12_FV, 1.2, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );		// Pre-condition ROSC pin
//	lwait(1 MSEC);
//	dpinforce( "PWM", "1", DIG_HI_3, DIG_LO );
//	dpinforce( "GPBUF", "1", DIG_HI_3, DIG_LO );
//	lwait(500);
//
//	Test_Mode_Unlock();
//	tmMap.gpio_out_en.b.io_out_en = 0;				//disable open drain driver on FGRD and nFLT
//	serial.write(tmMap.gpio_out_en);
//	serial.run();
//
//	tmMap.pin_ctrl.b.nflt_pup = 0;				//disable nFLT pullup
//	tmMap.pin_ctrl.b.nbrake_pup = 0;			//disable SENN pullup
//	tmMap.pin_ctrl.b.fgrd_pup = 0;				//disable FGRD pullup
//	serial.write(tmMap.pin_ctrl);
//	serial.run();
//
//	tmMap.per_enable.b.pwm_en = 0;				//disable the PWM
//	tmMap.per_enable.b.adc_en = 1;				//enable ADC
//	tmMap.per_enable.b.i2c_en = 1;				//keep I2C enabled
//	serial.write(tmMap.per_enable);
//	serial.run();
//
//	tmMap.analog_test0.b.ipd_tmux = 4;			//set ipd tmux to choose CSAOUT output
//	serial.write(tmMap.analog_test0); 
//	serial.run();
//
//	tmMap.clock_cfg.b.rmod_control = 1;			//Enable oscillator internal resistor
//	tmMap.clock_cfg.b.rmod = 1;  
//	serial.write(tmMap.clock_cfg); 
//	serial.run();
//
//// AC code
////	tmMap.dft_ctrl0.b.amux2_en = 1;
//// BA code
//	tmMap.dft_ctrl0.b.amux_en = 4;				//Enable analog mux 2 -ROSC
//	tmMap.dft_ctrl0.b.senx_dft_en = 0;			// Enable CSA
//// AC	tmMap.dft_ctrl0.b.cpu_en = 0;				// disable CPU
//	serial.write(tmMap.dft_ctrl0);
//	serial.run();
//
//	tmMap.system_ctrl.b.cpu_en = 0;				// disable CPU
//	serial.write(tmMap.system_ctrl);
//	serial.run();
//
//	//tmMap.sag_cfg.b.gain_config = 0;			// Set CSA Gain to 20 (default)
//	tmMap.sag_cfg.b.gain_config = 1;			// Set CSA Gain to 10
//	serial.write(tmMap.sag_cfg);
//	serial.run();
//
//	serial.read(tmMap.trim_cfg0);
//	serial.run();
//	serial.dequeue(temp_read_result);
//
//	serial.read(tmMap.trim_cfg1);
//	serial.run();
//	serial.dequeue(temp_read_result);
//
//	apu12set(ROSC_APU23_GP, APU12_OFF, 1.2, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );		// Pre-condition ROSC pin
//	lwait(csa_wait);
////
//// Measure Vsense Amp output voltage with CM=0V, Gain=20
////
//	qmsmv( QMSB_GP, QMS_PREC, 40, 13.0 );
//	groupgetresults( post_trim_CSA_0V, NUM_SITES );
//
//// Cleanup
//	qmsset( QMSB_GP, QMS_OFF, QMS_10KHZ );
//
//	dpinforce( "PWM", "-", DIG_HI_1p8, DIG_LO );
//	dpinviset( "PWM", DPIN_OFF, DIG_HI_1p8, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on PWM (SCK) 
//	
//	lwait(1 MSEC);
//
//	apu12set(SENP_APU17_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//	apu12set(SENN_APU15_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//	apu12set(VREF_APU7_GP, APU12_OFF, 0.0, APU12_3p6V, APU12_200MA, APU12_PIN_TO_VI );
//	apu12set(VIN_APU21_GP, APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
//	apu12set(VBIAS_APU16_GP, APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
//	sp100set(VBB_SPUD_GP, SP_OFF, 0.0, SP_100V, SP_100MA );
//
//	cbitopen(	VREF_to_NC_or_CAP_K8, 
//				ROSC_PIN23_to_NC_or_QMSB_K55);
//	gpropenm(	VBB_PIN11_SPUD_GPM12, 
//				VIN_PIN21_APU21_GPM26,
//				ROSC_PIN23_APU23_GPM28);
//	gpropenk(	VBIAS_PIN16_APU16_GPK17,
//				VREF_PIN7_APU7_GPK8,
//				SENN_PIN15_APU15_GPK16,
//				SENP_PIN17_APU17_GPK18);
//
//// Log the results
//	msLogResultAll( DSIndex++, post_trim_CSA_0V );	
//	if(fastBin()) return( msSiteStat( MS_ALL ) );
#include	"includes.h"

enum Characterization
{
	Disable = 0,
	Enable,
};

int Output_Switching_Frequency(int &DSIndex); //Only testing out of OUTA, need customer register writes to make this correct
int Deadtime(int &Dsindex, Characterization enable_or_disable);
int Slew_Rate(int &DSIndex);
int Slew_Rate_2(int &DSIndex);
int OUTX_RISE();
int OUTX_FALL();

// Test Function: GateTiming
ETS_PRGFLOW_FUNC GateTiming( int DSIndex, LPCTSTR TestLabel )
{
	CPP_TT_LOGGING(1, 1, DSIndex); // CPP_TT_LOGGING(subtest_code, overall_code, ds_index) See funtion for notes on operation. 


    //////////////////////////////////////
    // Update test numbering information
    SetTestNumber( TestNmbr[DSIndex] );
    SetSubTestNumber( SubTestNmbr[DSIndex] );

	test_block=GATE_TIMING_TESTS;

	int	dss_divider = (int)(MASTER_CLOCK_FREQ_50MHZ/(FREQ_50KHZ));
		//site;

	dpinperiod( dss_divider );

	gprclosek(	GPK7_Connect_SPU_to_VBB1 );														//connect SPU to VBB1
	cbitclose(	CBIT_7_GND_to_SENN_Need_to_close_CBIT_12_as_Well,								//Connect SENN and SENP to GND
				CBIT_12_Disconnect_SENP_and_SENN_from_DPINs_and_connect_to_other_resources,		//Disconnect SENP and SENN from DPIN buffers so they can be connected to GND
				CBIT_17_Connect_25K_Resistor_to_1ROSC,											//connect 25K resistor to ROSC
				CBIT_33_Connect_a_100Ohm_resistor_between_SENP_and_SENN, 						//short SENN to SENP
				//CBIT_36_Connect_VBB1_to_22uF_Cap_Disconnect_VBB1_From_VBB2,						//Connect 22uF cap to VBB
				CBIT_49_Connect_VREF_and_VREG_to_GND );

	//APU6gp is connected by default to NC0

	dpinforce( "PWM", "0", DIG_HI_3, DIG_LO ); 
	dpinviset( "PWM", DPIN_LOAD, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on PWM (SCK) 
	dpinforce( "GPBUF", "0", DIG_HI_3, DIG_LO );
	dpinviset( "GPBUF", DPIN_LOAD, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on GPBUF (SDS)

	sp100set(VBB1_SPU_GP, SP_FV, 12, SP_100V, SP_500MA ); //typically power up VBB on the part to 12V
	lwait(20 MSEC); 

	serial.write(0x84, 0xFEED);
	serial.write(0x84, 0xDACE); 
	serial.run();
	lwait(1 MSEC);

	serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
	serial.run();
	serial.dequeue(temp_read_result);

	//if(0) //trying to add voltage onto the boot pin through CX to see if that fixes it
	//{
	//	cbitclose(CBIT_34_Connect_APUs_to_CA_CB_and_CC);
	//	apu12set(CA_APU17_GP, APU12_FV, 17.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI ); //set CA to 10V
	//	apu12set(CB_APU18_GP, APU12_FV, 17.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI ); //set CB to 10V
	//	apu12set(CC_UNCONNECT_APU19_GP, APU12_FV, 17.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI ); //set CC to 10V
	//	lwait(1 MSEC);
	//}

	Output_Switching_Frequency(DSIndex);
	Deadtime(DSIndex, Disable);
	//Slew_Rate(DSIndex);
	//Slew_Rate_2(DSIndex);

	//Cleanup

	cbitopen(CBIT_34_Connect_APUs_to_CA_CB_and_CC);
	apu12set(CA_APU17_GP, APU12_OFF, 0.0, APU12_30V, APU12_100MA); //set CA to 10V
	apu12set(CB_APU18_GP, APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI ); //set CB to 10V
	apu12set(CC_UNCONNECT_APU19_GP, APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI ); //set CC to 10V

	apu12set(LSCOMPIN_OUTB_APU11_GP, APU12_FV, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI ); 
	apu12set(LOOP_APU21_GP, APU12_FV, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );			
	lwait(1 MSEC);

	apu12set(LSCOMPIN_OUTB_APU11_GP, APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );  
	apu12set(LOOP_APU21_GP, APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );			

	dpinrcvset( "OUTA", DPIN_OFF, 1.2, 0.3, MS_ALL );

	qtmumode( QTMU_GP , QTMU_OFF, QTMU_ARMOUTOFF ); //Turn on QTMU

	dpinforce( "NC0", "-", DIG_HI_1p8, DIG_LO );
	dpinviset( "NC0", DPIN_OFF, DIG_HI_1p8, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF);	//Pullup on PWM (SCK) 
	dpinforce( "PWM", "-", DIG_HI_1p8, DIG_LO );
	dpinviset( "PWM", DPIN_OFF, DIG_HI_1p8, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF);	//Pullup on PWM (SCK) 
	dpinforce( "GPBUF", "-", DIG_HI_3, DIG_LO );
	dpinviset( "GPBUF", DPIN_OFF, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on GPBUF (SDS)
	dpinforce( "OUTA", "-", DIG_HI_3, DIG_LO );
	dpinviset( "OUTA", DPIN_OFF, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on GPBUF (SDS)
	dpinforce( "OUTB", "-", DIG_HI_3, DIG_LO );
	dpinviset( "OUTB", DPIN_OFF, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on GPBUF (SDS)
	dpinforce( "OUTC", "-", DIG_HI_3, DIG_LO );
	dpinviset( "OUTC", DPIN_OFF, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on GPBUF (SDS)

	Ramp_Powerdown_30V();
	lwait(3 MSEC);
	sp100set(VBB1_SPU_GP, SP_OFF, 0, SP_30V, SP_100MA ); //typically power up VBB on the part to 12V 

	gpropenk(	GPK1_GPBUF_FGBUF_OUTXBUF,
				GPK2_GPBUF_OUTABUF_OUTXBUF,
				GPK3_GPBUF_OUTBBUF_OUTCBUF,
				GPK7_Connect_SPU_to_VBB1 );														//Disconnect SPU to VBB1
	cbitopen(	CBIT_7_GND_to_SENN_Need_to_close_CBIT_12_as_Well,								//Disconnect SENN and SENP to GND
				CBIT_6_Connect_to_comparator_and_disconnect_DPIN_from_GPBUF,
				CBIT_12_Disconnect_SENP_and_SENN_from_DPINs_and_connect_to_other_resources,		//Disconnect SENP and SENN from DPIN buffers so they can be connected to GND
				CBIT_17_Connect_25K_Resistor_to_1ROSC,											//Disconnect 25K resistor to ROSC
				CBIT_19_Connect_NC0BUF_to_NC0_and_Disconnect_APU_and_Connect_QMS_to_nFLT_if_CBIT_16_is_on,
				CBIT_21_Connect_NC1Buffer_to_NC1_and_disconnect_APU,
				CBIT_33_Connect_a_100Ohm_resistor_between_SENP_and_SENN, 						//Open SENN to SENP
				//CBIT_36_Connect_VBB1_to_22uF_Cap_Disconnect_VBB1_From_VBB2,	//Connect 22uF cap to VBB
				CBIT_49_Connect_VREF_and_VREG_to_GND,
				CBIT_59_Connect_to_comparator_and_disconnect_DPIN_from_OUTCBUF);

	CPP_TT_LOGGING(1, 0, DSIndex); // CPP_TT_LOGGING(subtest_code, overall_code, ds_index) See funtion for notes on operation. 

    return( msSiteStat( MS_ALL ) ); // Return w/status
} // END_ETS_PRGFLOW_FUNC

int Output_Switching_Frequency(int &DSIndex)
{
	RESULTS_STR	ontime[3][NUM_SITES],
				offtime[3][NUM_SITES],
				freq_calc[3][NUM_SITES],
				percent_calc[3][NUM_SITES];
	int site,
		period_values[3] = {1673, // 15KHz, 
							1255, // 20KHz, 
							1004}; // 25KHz;

	double	Frequency_Value[3]			=	{15.0,	20.0,	25.0};			//Required frequency ranges

	cbitclose(	CBIT_19_Connect_NC0BUF_to_NC0_and_Disconnect_APU_and_Connect_QMS_to_nFLT_if_CBIT_16_is_on,
				CBIT_21_Connect_NC1Buffer_to_NC1_and_disconnect_APU);

	serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
	serial.run();
	serial.dequeue(temp_read_result);

	serial.write(0x84, 0xFEED);
	serial.write(0x84, 0xDACE); 
	serial.run();
	lwait(1 MSEC);

	// Disable CPU and PDSP
	tmMap.per_enable_set.b.pdsp_en = 0;				// Disable the PDSP
	tmMap.per_enable_set.b.pwm_en = 0;				// Enable the PWM
	serial.write(tmMap.per_enable_set);
	serial.run();

	serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
	serial.run();
	serial.dequeue(temp_read_result);

	// Select PLL or RCO clock
	tmMap.clkm_ctrl.b.app_clk_sel = 1;				// Choose PLL clock, not RCO
	serial.write(tmMap.clkm_ctrl);
	serial.run();

	serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
	serial.run();
	serial.dequeue(temp_read_result);


	// Configure compare points for Phase A - HSON
	tmMap.pwm_comp1a.b.comp1a = 500;
	serial.write(tmMap.pwm_comp1a);
	serial.run();

	tmMap.pwm_comp2a.b.comp2a = 16;	
	serial.write(tmMap.pwm_comp2a);
	serial.run();

	tmMap.pwm_dt_cfg.b.dt_hs = 200;	// Set HS DT
	tmMap.pwm_dt_cfg.b.dt_ls = 200;	// Set LS DT
	serial.write(tmMap.pwm_dt_cfg);
	serial.run();

 	tmMap.dft_dmux.b.dmux0_sel = 18;			// Bring out PWM_HS_A on NC0
 	tmMap.dft_dmux.b.dmux1_sel = 21;			// Bring out PWM_LS_A on NC1
	serial.write(tmMap.dft_dmux);
	serial.run();

	tmMap.pwm_ph_ctrl.b.ph_a_en = 1;			//enable phase A
	serial.write(tmMap.pwm_ph_ctrl);
	serial.run();

	tmMap.ana_test0.b.amux_en = 0;					//Disable AMUX0
	serial.write(tmMap.ana_test0);

	tmMap.dft_ctrl0.b.nc0_dft_en = 1;				//Make sure that nc0_dft_en is set to 0 otherwise NC0 is forced to GND
	tmMap.dft_ctrl0.b.nc1_dft_en = 1;				//Enable DMUX on NC1
	serial.write(tmMap.dft_ctrl0); 

	tmMap.ftm_ft_en.b.vds_en = 0;				// Disable VDS fault
	serial.write(tmMap.ftm_ft_en);
	serial.run();

	serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
	serial.run();
	serial.dequeue(temp_read_result);

	// Enable PWM
	tmMap.per_enable_set.b.pdsp_en = 0;				// Disable the PDSP
	tmMap.per_enable_set.b.pwm_en = 1;				// Enable the PWM
	serial.write(tmMap.per_enable_set);
	serial.run();

	tmMap.ftm_ft_status.b.ot_status = 1;
	tmMap.ftm_ft_status.b.vbb_uv_status = 1;
	tmMap.ftm_ft_status.b.wd_status = 1;
	tmMap.ftm_ft_status.b.sfsm_rst_status = 1;
	tmMap.ftm_ft_status.b.vreg_uv_status = 1;
	serial.write(tmMap.ftm_ft_status);
	serial.run();

	for(int i=0; i<3; i++)
	{
		if(0) // The way we will need to do this eventually
		{
			tmMap.nvm_cfg_1.b.ipdPWMperiod = 6;
			serial.write(tmMap.nvm_cfg_1);
			serial.run();

			userMap.ref_cmd.bcom.ref_cmd = 0x1000;
			serial.write(userMap.ref_cmd);
			serial.run();
			lwait(1 MSEC);
			userMap.ref_cmd.bcom.ref_cmd = 0x0;
			serial.write(userMap.ref_cmd);
			serial.run();

			tmMap.nvm_cfg_11.b.AlignType = 1;
			serial.write(tmMap.nvm_cfg_11);
			serial.run();
		}

		tmMap.pwm_period_cfg.b.period = period_values[i];		//set period to 1645=15KHz, 1233=20KHz, 987=25KHz
		serial.write(tmMap.pwm_period_cfg);
		serial.run();

		lwait(1 MSEC);

		qtmumode( QTMU_GP, QTMU_TIMER, QTMU_ARMOUTOFF );
		dpinrcvset( "OUTA", DPIN_RCV_IO, 1.2, 0.3, MS_ALL );
		qtmustart(QTMU_GP, "OUTA", QTMU_RCVH, QTMU_POS, 0, 100, 0.0 );	//Measure the ON time
		qtmustop(QTMU_GP, "OUTA", QTMU_RCVH, QTMU_NEG, 0, 100, 0.0 );	//

		qtmuarm( QTMU_GP, "AUTO", 10, QTMU_EDGE, QTMU_POS );
		lwait(2 MSEC);
		qtmumt( QTMU_GP, QTMU_READTIME, 4000 , -1, -1, 1 ); //Measure ON time
		groupgetresults(ontime[i], NUM_SITES);

		qtmumode( QTMU_GP, QTMU_TIMER, QTMU_ARMOUTOFF );
		dpinrcvset("OUTA", DPIN_RCV_IO, 1.2, 0.3, MS_ALL );	
		qtmustart(QTMU_GP, "OUTA", QTMU_RCVH, QTMU_NEG, 0, 100, 0.0 );	//Measure the OFF time
		qtmustop(QTMU_GP, "OUTA", QTMU_RCVH, QTMU_POS, 0, 100, 0.0 );	

		qtmuarm( QTMU_GP, "AUTO", 10, QTMU_EDGE, QTMU_POS );
		lwait(2 MSEC);
		qtmumt( QTMU_GP, QTMU_READTIME, 4000 , -1, -1, 1 ); //Measure OFF time
		groupgetresults(offtime[i], NUM_SITES);

		FOR_EACH_SITE(site)
		{
			freq_calc[i][site].value = 1/((offtime[i][site].value + ontime[i][site].value));//Calculate the frequency in kHz
			msScaleDataAll( 1E6, freq_calc[i], NUM_SITES );	// Convert to uS

			percent_calc[i][site].value = 100 * ((Frequency_Value[i] - freq_calc[i][site].value) / Frequency_Value[i]);

			if( i ==0 && (freq_calc[0][site].value <= 14.75 || freq_calc[0][site].value >= 15.25))
			{
				tmMap.pwm_period_cfg.b.period = period_values[i];		//set period to 1645=15KHz, 1233=20KHz, 987=25KHz
				serial.write(tmMap.pwm_period_cfg);
				serial.run();

				lwait(2 MSEC);

				qtmumode( QTMU_GP, QTMU_TIMER, QTMU_ARMOUTOFF );
				dpinrcvset( "OUTA", DPIN_RCV_IO, 1.2, 0.3, MS_ALL );
				qtmustart(QTMU_GP, "OUTA", QTMU_RCVH, QTMU_POS, 0, 100, 0.0 );	//Measure the ON time
				qtmustop(QTMU_GP, "OUTA", QTMU_RCVH, QTMU_NEG, 0, 100, 0.0 );	//

				qtmuarm( QTMU_GP, "AUTO", 10, QTMU_EDGE, QTMU_POS );
				lwait(2 MSEC);
				qtmumt( QTMU_GP, QTMU_READTIME, 4000 , -1, -1, 1 ); //Measure ON time
				groupgetresults(ontime[i], NUM_SITES);

				qtmumode( QTMU_GP, QTMU_TIMER, QTMU_ARMOUTOFF );
				dpinrcvset("OUTA", DPIN_RCV_IO, 1.2, 0.3, MS_ALL );	
				qtmustart(QTMU_GP, "OUTA", QTMU_RCVH, QTMU_NEG, 0, 100, 0.0 );	//Measure the OFF time
				qtmustop(QTMU_GP, "OUTA", QTMU_RCVH, QTMU_POS, 0, 100, 0.0 );	

				qtmuarm( QTMU_GP, "AUTO", 10, QTMU_EDGE, QTMU_POS );
				lwait(2 MSEC);
				qtmumt( QTMU_GP, QTMU_READTIME, 4000 , -1, -1, 1 ); //Measure OFF time
				groupgetresults(offtime[i], NUM_SITES);

				freq_calc[i][site].value = 1/((offtime[i][site].value + ontime[i][site].value));//Calculate the frequency in kHz
				msScaleDataAll( 1E6, freq_calc[i], NUM_SITES );	// Convert to uS
				
				//Calculate percentage
				percent_calc[i][site].value = 100* ((15 - freq_calc[i][site].value)/15);

			}
			if( i == 1 && (freq_calc[1][site].value <= 19.6 || freq_calc[1][site].value >= 20.4))
			{
				tmMap.pwm_period_cfg.b.period = period_values[i];		//set period to 1645=15KHz, 1233=20KHz, 987=25KHz
				serial.write(tmMap.pwm_period_cfg);
				serial.run();

				lwait(2 MSEC);

				qtmumode( QTMU_GP, QTMU_TIMER, QTMU_ARMOUTOFF );
				dpinrcvset( "OUTA", DPIN_RCV_IO, 1.2, 0.3, MS_ALL );
				qtmustart(QTMU_GP, "OUTA", QTMU_RCVH, QTMU_POS, 0, 100, 0.0 );	//Measure the ON time
				qtmustop(QTMU_GP, "OUTA", QTMU_RCVH, QTMU_NEG, 0, 100, 0.0 );	//

				qtmuarm( QTMU_GP, "AUTO", 10, QTMU_EDGE, QTMU_POS );
				lwait(2 MSEC);
				qtmumt( QTMU_GP, QTMU_READTIME, 4000 , -1, -1, 1 ); //Measure ON time
				groupgetresults(ontime[i], NUM_SITES);

				qtmumode( QTMU_GP, QTMU_TIMER, QTMU_ARMOUTOFF );
				dpinrcvset("OUTA", DPIN_RCV_IO, 1.2, 0.3, MS_ALL );	
				qtmustart(QTMU_GP, "OUTA", QTMU_RCVH, QTMU_NEG, 0, 100, 0.0 );	//Measure the OFF time
				qtmustop(QTMU_GP, "OUTA", QTMU_RCVH, QTMU_POS, 0, 100, 0.0 );	

				qtmuarm( QTMU_GP, "AUTO", 10, QTMU_EDGE, QTMU_POS );
				lwait(2 MSEC);
				qtmumt( QTMU_GP, QTMU_READTIME, 4000 , -1, -1, 1 ); //Measure OFF time
				groupgetresults(offtime[i], NUM_SITES);

				freq_calc[i][site].value = 1/((offtime[i][site].value + ontime[i][site].value));//Calculate the frequency in kHz
				msScaleDataAll( 1E6, freq_calc[i], NUM_SITES );	// Convert to uS

				percent_calc[i][site].value = 100* ((20 - freq_calc[i][site].value)/20);

			}
			if( i == 2 && (freq_calc[2][site].value <= 24.6 || freq_calc[2][site].value >= 25.4))
			{
				tmMap.pwm_period_cfg.b.period = period_values[i];		//set period to 1645=15KHz, 1233=20KHz, 987=25KHz
				serial.write(tmMap.pwm_period_cfg);
				serial.run();

				lwait(2 MSEC);

				qtmumode( QTMU_GP, QTMU_TIMER, QTMU_ARMOUTOFF );
				dpinrcvset( "OUTA", DPIN_RCV_IO, 1.2, 0.3, MS_ALL );
				qtmustart(QTMU_GP, "OUTA", QTMU_RCVH, QTMU_POS, 0, 100, 0.0 );	//Measure the ON time
				qtmustop(QTMU_GP, "OUTA", QTMU_RCVH, QTMU_NEG, 0, 100, 0.0 );	//

				qtmuarm( QTMU_GP, "AUTO", 10, QTMU_EDGE, QTMU_POS );
				lwait(2 MSEC);
				qtmumt( QTMU_GP, QTMU_READTIME, 4000 , -1, -1, 1 ); //Measure ON time
				groupgetresults(ontime[i], NUM_SITES);

				qtmumode( QTMU_GP, QTMU_TIMER, QTMU_ARMOUTOFF );
				dpinrcvset("OUTA", DPIN_RCV_IO, 1.2, 0.3, MS_ALL );	
				qtmustart(QTMU_GP, "OUTA", QTMU_RCVH, QTMU_NEG, 0, 100, 0.0 );	//Measure the OFF time
				qtmustop(QTMU_GP, "OUTA", QTMU_RCVH, QTMU_POS, 0, 100, 0.0 );	

				qtmuarm( QTMU_GP, "AUTO", 10, QTMU_EDGE, QTMU_POS );
				lwait(2 MSEC);
				qtmumt( QTMU_GP, QTMU_READTIME, 4000 , -1, -1, 1 ); //Measure OFF time
				groupgetresults(offtime[i], NUM_SITES);

				freq_calc[i][site].value = 1/((offtime[i][site].value + ontime[i][site].value));//Calculate the frequency in kHz
				msScaleDataAll( 1E6, freq_calc[i], NUM_SITES );	// Convert to uS

				percent_calc[i][site].value = 100* ((25 - freq_calc[i][site].value)/25);
			}

			msLogResult(site, DSIndex, percent_calc[i][site].value );
		}
		DSIndex++;
		SetSubTestNumber(SubTestNmbr[DSIndex]);
	}

	return SUCCESS;
}
int Deadtime(int &DSIndex, Characterization enable_or_disable)
{

	//RESULTS_STR DT_HSoff_LSon_chA[2][NUM_SITES], DT_HSoff_LSon_chB[2][NUM_SITES], DT_HSoff_LSon_chC[2][NUM_SITES];
	//RESULTS_STR DT_LSoff_HSon_chA[2][NUM_SITES], DT_LSoff_HSon_chB[2][NUM_SITES], DT_LSoff_HSon_chC[2][NUM_SITES];
	RESULTS_STR DT_HSoff_LSon_chA_tog[3][NUM_SITES], DT_HSoff_LSon_chB_tog[3][NUM_SITES], DT_HSoff_LSon_chC_tog[3][NUM_SITES];
	RESULTS_STR DT_LSoff_HSon_chA_tog[3][NUM_SITES], DT_LSoff_HSon_chB_tog[3][NUM_SITES], DT_LSoff_HSon_chC_tog[3][NUM_SITES];

	double	VBB_Voltage[2]					=	{5.0,	12.0},			//VBB Voltage for Deadtime tests
			CX_Voltage[2]					=	{10.0,	17.0};

	sp100set(VBB1_SPU_GP, SP_FV, 0, SP_30V, SP_1A ); 
	lwait(5 MSEC);
	sp100set(VBB1_SPU_GP, SP_FV, 5, SP_30V, SP_100MA ); //typically power up VBB on the part to 5V 
	lwait(20 MSEC);

	serial.write(0x84, 0xFEED);
	serial.write(0x84, 0xDACE); 
	serial.run();
	lwait(1 MSEC);

	serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
	serial.run();
	serial.dequeue(temp_read_result);

	// Disable CPU and PDSP
	tmMap.per_enable_set.b.pdsp_en = 0;				// Disable the PDSP
	tmMap.per_enable_set.b.pwm_en = 0;				// Disable the PWM
	serial.write(tmMap.per_enable_set);
	serial.run();

	//if(temperature == HOT)
	//	lwait(30 MSEC);

	tmMap.ftm_ft_en.b.vds_en = 0;				// Disable VDS fault
	serial.write(tmMap.ftm_ft_en);
	serial.run();

	//if(temperature == HOT)
	//	lwait(30 MSEC);

	tmMap.ftm_ft_status.b.ot_status = 1;
	tmMap.ftm_ft_status.b.vbb_uv_status = 1;
	tmMap.ftm_ft_status.b.wd_status = 1;
	tmMap.ftm_ft_status.b.sfsm_rst_status = 1;
	tmMap.ftm_ft_status.b.vreg_uv_status = 1;
	serial.write(tmMap.ftm_ft_status);
	serial.run();

		if(temperature == HOT)
			lwait(30 MSEC);

		serial.read(tmMap.pwm_dt_cfg);
		serial.run();
		serial.dequeue(temp_read_result);

		serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
		serial.run();
		serial.dequeue(temp_read_result);

	tmMap.pwm_del_a_ctrl.b.del_a_en = 0;		// Disable EDF for PhaseA
	serial.write(tmMap.pwm_del_a_ctrl);
	serial.run();

	//if(temperature == HOT)
	//	lwait(30 MSEC);

	tmMap.pwm_del_b_ctrl.b.del_b_en = 0;		// Disable EDF for PhaseB
	serial.write(tmMap.pwm_del_b_ctrl);
	serial.run();

	//if(temperature == HOT)
	//	lwait(30 MSEC);

	tmMap.pwm_del_c_ctrl.b.del_c_en = 0;		// Disable EDF for PhaseC
	serial.write(tmMap.pwm_del_c_ctrl);
	serial.run();

	//if(temperature == HOT)
	//	lwait(30 MSEC);

	//set period to 128
	tmMap.pwm_period_cfg.b.period = 1023;		//set period to 1023
	serial.write(tmMap.pwm_period_cfg);
	serial.run();

	tmMap.pwm_ph_ctrl.b.ph_a_en = 1;			//enable phase A
	tmMap.pwm_ph_ctrl.b.ph_b_en = 1;			//enable phase B
	tmMap.pwm_ph_ctrl.b.ph_c_en = 1;			//enable phase C
	serial.write(tmMap.pwm_ph_ctrl);
	serial.run();

	//if(temperature == HOT)
	//	lwait(30 MSEC);

	//serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
	//serial.run();
	//serial.dequeue(temp_read_result);

	tmMap.dft_ctrl0.b.nc0_dft_en = 1;				//Make sure that nc0_dft_en is set to 0 otherwise NC0 is forced to GND
	tmMap.dft_ctrl0.b.nc1_dft_en = 1;				//Enable DMUX on NC1
	serial.write(tmMap.dft_ctrl0); 

	tmMap.dft_dmux.b.dmux0_sel = 18;			// Bring out PWM_HS_A on NC0
	tmMap.dft_dmux.b.dmux1_sel = 21;			// Bring out PWM_LS_A on NC1
	serial.write(tmMap.dft_dmux);
	serial.run();

	//if(temperature == HOT)
	//	lwait(30 MSEC);

	tmMap.per_enable_set.b.pdsp_en = 0;				// Disable the PDSP
	tmMap.per_enable_set.b.pwm_en = 1;				// Enable the PWM
	serial.write(tmMap.per_enable_set);
	serial.run();

	//serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
	//serial.run();
	//serial.dequeue(temp_read_result);

	OUTX_FALL();									//Have the device start with the low side enabled

	cbitclose( 	CBIT_34_Connect_APUs_to_CA_CB_and_CC);		//Connect APUs to CA, CB, and CC

	for(int i=0; i<2; i++)
	{
		sp100set( VBB1_SPU_GP, SP_FV,				VBB_Voltage[i], SP_30V,		SP_100MA );
		apu12set( CA_APU17_GP, APU12_FV,			CX_Voltage[i],	APU12_30V,	APU12_100MA, APU12_PIN_TO_VI ); // Set CA to be VBB + 5
		apu12set( CB_APU18_GP, APU12_FV,			CX_Voltage[i],	APU12_30V,	APU12_100MA, APU12_PIN_TO_VI ); // Set CB to be VBB + 5
		apu12set( CC_UNCONNECT_APU19_GP, APU12_FV,	CX_Voltage[i],	APU12_30V,	APU12_100MA, APU12_PIN_TO_VI ); // Set CC to be VBB + 5
		lwait( 5 MSEC );

		qtmumode( QTMU_GP, QTMU_TIMER, QTMU_ARMOUTOFF );
		if( i == 0)
		{
			dpinrcvset( "OUTA", DPIN_RCV_IO, 0.75, 0.5, MS_ALL );
			dpinrcvset( "OUTB", DPIN_RCV_IO, 0.75, 0.5, MS_ALL );
			dpinrcvset( "OUTC", DPIN_RCV_IO, 0.75, 0.5, MS_ALL );
			dpinrcvset( "NC0", DPIN_RCV_IO, 1.2, 0.45, MS_ALL );
		}
		if( i == 1)
		{
			dpinrcvset( "OUTA", DPIN_RCV_IO, 1.0, 0.5, MS_ALL );
			dpinrcvset( "OUTB", DPIN_RCV_IO, 1.0, 0.5, MS_ALL );
			dpinrcvset( "OUTC", DPIN_RCV_IO, 1.0, 0.5, MS_ALL );
			dpinrcvset( "NC0", DPIN_RCV_IO, 1.2, 0.45, MS_ALL );
		}
/////////////////////////////////////////////////////////////////////////////////
//OUT_A
		qtmustart(	QTMU_GP, "NC0",	 QTMU_RCVL, QTMU_POS, 0, 200, 0.0 ); //Low Side
		qtmustop(	QTMU_GP, "OUTA", QTMU_RCVL, QTMU_POS, 0, 200, 0.0 ); //High Side
		qtmuarm	(	QTMU_GP, "AUTO", 1, QTMU_EDGE, QTMU_POS );	

		OUTX_RISE();

		qtmumt( QTMU_GP, QTMU_READTIME, 2000 , -1, -1, 1 );
		groupgetresults( DT_LSoff_HSon_chA_tog[i], NUM_SITES );

		lwait(1 MSEC);

		qtmustart(	QTMU_GP, "NC0",	 QTMU_RCVH, QTMU_NEG, 0, 200, 0.0 ); //Low Side
		qtmustop(	QTMU_GP, "OUTA", QTMU_RCVH, QTMU_NEG, 0, 200, 0.0 ); //High Side
		qtmuarm	(	QTMU_GP, "AUTO", 1, QTMU_EDGE, QTMU_NEG );	

		OUTX_FALL();

		qtmumt( QTMU_GP, QTMU_READTIME, 2000 , -1, -1, 1 );
		groupgetresults( DT_HSoff_LSon_chA_tog[i], NUM_SITES );
	}

/////////////////////////////////////////////////////////////////////////////////////////
//OUT_B

	for(int i=0; i<2; i++)
	{
		sp100set( VBB1_SPU_GP, SP_FV,				VBB_Voltage[i], SP_30V,		SP_100MA );
		apu12set( CA_APU17_GP, APU12_FV,			CX_Voltage[i],	APU12_30V,	APU12_100MA, APU12_PIN_TO_VI ); // Set CA to be VBB + 5
		apu12set( CB_APU18_GP, APU12_FV,			CX_Voltage[i],	APU12_30V,	APU12_100MA, APU12_PIN_TO_VI ); // Set CB to be VBB + 5
		apu12set( CC_UNCONNECT_APU19_GP, APU12_FV,	CX_Voltage[i],	APU12_30V,	APU12_100MA, APU12_PIN_TO_VI ); // Set CC to be VBB + 5
		lwait( 5 MSEC );

		qtmumode( QTMU_GP, QTMU_TIMER, QTMU_ARMOUTOFF );
		if( i == 0)
		{
			dpinrcvset( "OUTA", DPIN_RCV_IO, 0.75, 0.5, MS_ALL );
			dpinrcvset( "OUTB", DPIN_RCV_IO, 0.75, 0.5, MS_ALL );
			dpinrcvset( "OUTC", DPIN_RCV_IO, 0.75, 0.5, MS_ALL );
			dpinrcvset( "NC0", DPIN_RCV_IO, 1.2, 0.45, MS_ALL );
		}
		if( i == 1)
		{
			dpinrcvset( "OUTA", DPIN_RCV_IO, 1.0, 0.5, MS_ALL );
			dpinrcvset( "OUTB", DPIN_RCV_IO, 1.0, 0.5, MS_ALL );
			dpinrcvset( "OUTC", DPIN_RCV_IO, 1.0, 0.5, MS_ALL );
			dpinrcvset( "NC0", DPIN_RCV_IO, 1.2, 0.45, MS_ALL );
		}

		qtmustart(	QTMU_GP, "NC0",	 QTMU_RCVL, QTMU_POS, 0, 200, 0.0 ); //Low Side
		qtmustop(	QTMU_GP, "OUTB", QTMU_RCVL, QTMU_POS, 0, 200, 0.0 ); //High Side
		qtmuarm	(	QTMU_GP, "AUTO", 1, QTMU_EDGE, QTMU_POS );	

		OUTX_RISE();

		qtmumt( QTMU_GP, QTMU_READTIME, 2000 , -1, -1, 1 );
		groupgetresults( DT_LSoff_HSon_chB_tog[i], NUM_SITES );

		lwait(1 MSEC);

		qtmustart(	QTMU_GP, "NC0",	 QTMU_RCVH, QTMU_NEG, 0, 200, 0.0 ); //Low Side
		qtmustop(	QTMU_GP, "OUTB", QTMU_RCVH, QTMU_NEG, 0, 200, 0.0 ); //High Side
		qtmuarm	(	QTMU_GP, "AUTO", 1, QTMU_EDGE, QTMU_NEG );	

		OUTX_FALL();

		qtmumt( QTMU_GP, QTMU_READTIME, 2000 , -1, -1, 1 );
		groupgetresults( DT_HSoff_LSon_chB_tog[i], NUM_SITES );
	}

/////////////////////////////////////////////////////////////////////////////////////////
//OUT_C

	for(int i=0; i<2; i++)
	{
		sp100set( VBB1_SPU_GP, SP_FV,				VBB_Voltage[i], SP_30V,		SP_100MA );
		apu12set( CA_APU17_GP, APU12_FV,			CX_Voltage[i],	APU12_30V,	APU12_100MA, APU12_PIN_TO_VI ); // Set CA to be VBB + 5
		apu12set( CB_APU18_GP, APU12_FV,			CX_Voltage[i],	APU12_30V,	APU12_100MA, APU12_PIN_TO_VI ); // Set CB to be VBB + 5
		apu12set( CC_UNCONNECT_APU19_GP, APU12_FV,	CX_Voltage[i],	APU12_30V,	APU12_100MA, APU12_PIN_TO_VI ); // Set CC to be VBB + 5
		lwait( 5 MSEC );

		qtmumode( QTMU_GP, QTMU_TIMER, QTMU_ARMOUTOFF );
		if( i == 0)
		{
			dpinrcvset( "OUTA", DPIN_RCV_IO, 0.75, 0.5, MS_ALL );
			dpinrcvset( "OUTB", DPIN_RCV_IO, 0.75, 0.5, MS_ALL );
			dpinrcvset( "OUTC", DPIN_RCV_IO, 0.75, 0.5, MS_ALL );
			dpinrcvset( "NC0", DPIN_RCV_IO, 1.2, 0.45, MS_ALL );
		}
		if( i == 1)
		{
			dpinrcvset( "OUTA", DPIN_RCV_IO, 1.0, 0.5, MS_ALL );
			dpinrcvset( "OUTB", DPIN_RCV_IO, 1.0, 0.5, MS_ALL );
			dpinrcvset( "OUTC", DPIN_RCV_IO, 1.0, 0.5, MS_ALL );
			dpinrcvset( "NC0", DPIN_RCV_IO, 1.2, 0.45, MS_ALL );
		}

		qtmustart(	QTMU_GP, "NC0",	 QTMU_RCVL, QTMU_POS, 0, 200, 0.0 ); //Low Side
		qtmustop(	QTMU_GP, "OUTC", QTMU_RCVL, QTMU_POS, 0, 200, 0.0 ); //High Side
		qtmuarm	(	QTMU_GP, "AUTO", 1, QTMU_EDGE, QTMU_POS );	

		OUTX_RISE();

		qtmumt( QTMU_GP, QTMU_READTIME, 2000 , -1, -1, 1 );
		groupgetresults( DT_LSoff_HSon_chC_tog[i], NUM_SITES );

		if(((DT_LSoff_HSon_chC_tog[0])[0]).value < 672 || ((DT_LSoff_HSon_chC_tog[0])[0]).value > 1844)
			lwait(1);


		lwait(1 MSEC);

		qtmustart(	QTMU_GP, "NC0",	 QTMU_RCVH, QTMU_NEG, 0, 200, 0.0 ); //Low Side
		qtmustop(	QTMU_GP, "OUTC", QTMU_RCVH, QTMU_NEG, 0, 200, 0.0 ); //High Side
		qtmuarm	(	QTMU_GP, "AUTO", 1, QTMU_EDGE, QTMU_NEG );	

		OUTX_FALL();

		qtmumt( QTMU_GP, QTMU_READTIME, 2000 , -1, -1, 1 );
		groupgetresults( DT_HSoff_LSon_chC_tog[i], NUM_SITES );

		if(((DT_HSoff_LSon_chC_tog[0])[0]).value < 672 || ((DT_HSoff_LSon_chC_tog[0])[0]).value > 1844)
		{
			lwait(1 MSEC);
			OUTX_RISE();
			qtmustart(	QTMU_GP, "NC0",	 QTMU_RCVH, QTMU_NEG, 0, 200, 0.0 ); //Low Side
			qtmustop(	QTMU_GP, "OUTC", QTMU_RCVH, QTMU_NEG, 0, 200, 0.0 ); //High Side
			qtmuarm	(	QTMU_GP, "AUTO", 1, QTMU_EDGE, QTMU_NEG );	

			OUTX_FALL();

			qtmumt( QTMU_GP, QTMU_READTIME, 2000 , -1, -1, 1 );
			groupgetresults( DT_HSoff_LSon_chC_tog[i], NUM_SITES );
		}

	}

/////////////////////////////////////////////////////////////////////////////////////////
// 40V tests
//

	if(enable_or_disable == Enable)
	{
// OUTA


	}


/////////////////////////////////////////////////////////////////////////////////////////
// Cleanup

	else
	{
		apu12set( CA_APU17_GP, APU12_FV, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI ); // Set CA to be VBB/2
		apu12set( CB_APU18_GP, APU12_FV, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI ); // Set CB to be VBB/2
		apu12set( CC_UNCONNECT_APU19_GP, APU12_FV, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI ); // Set CC to be VBB/2
		lwait( 1 MSEC );

		apu12set( CA_APU17_GP, APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI ); // Set CA to be VBB/2
		apu12set( CB_APU18_GP, APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI ); // Set CB to be VBB/2
		apu12set( CC_UNCONNECT_APU19_GP, APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI ); // Set CC to be VBB/2
		lwait( 1 MSEC );

		cbitopen( 	CBIT_34_Connect_APUs_to_CA_CB_and_CC);		//Connect APUs to CA, CB, and CC

		qtmumode( QTMU_GP, QTMU_OFF, QTMU_ARMOUTOFF );
	}

	msLogResultAll(DSIndex++, DT_LSoff_HSon_chA_tog[0] ); //5V measurements
	msLogResultAll(DSIndex++, DT_HSoff_LSon_chA_tog[0] ); //5V measurements
	msLogResultAll(DSIndex++, DT_LSoff_HSon_chA_tog[1] ); //12V measurements
	msLogResultAll(DSIndex++, DT_HSoff_LSon_chA_tog[1] ); //12V measurements

	DSIndex+=2;
	SetSubTestNumber( SubTestNmbr[DSIndex] );

	msLogResultAll(DSIndex++, DT_LSoff_HSon_chB_tog[0] ); //5V measurements
	msLogResultAll(DSIndex++, DT_HSoff_LSon_chB_tog[0] ); //5V measurements
	msLogResultAll(DSIndex++, DT_LSoff_HSon_chB_tog[1] ); //12V measurements
	msLogResultAll(DSIndex++, DT_HSoff_LSon_chB_tog[1] ); //12V measurements

	DSIndex+=2;
	SetSubTestNumber( SubTestNmbr[DSIndex] );

	msLogResultAll(DSIndex++, DT_LSoff_HSon_chC_tog[0] ); //5V measurements
	msLogResultAll(DSIndex++, DT_HSoff_LSon_chC_tog[0] ); //5V measurements
	msLogResultAll(DSIndex++, DT_LSoff_HSon_chC_tog[1] ); //12V measurements
	msLogResultAll(DSIndex++, DT_HSoff_LSon_chC_tog[1] ); //12V measurements

	DSIndex+=2;
	SetSubTestNumber( SubTestNmbr[DSIndex] );

	return SUCCESS;
}
int Slew_Rate(int &DSIndex)
{	

												//0,8,16,24	1,9,17,25	2,10,18,26	3,11,19,27	4,12,20,28	5,13,21,29	6,14,22,30	7,15,23,31
	unsigned long NVM_REG_Writes_200nS[32] = {	0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
												0x00000000, 0x00000000, 0x00000000, 0x00000000, 0xF1200B08, 0x00000000, 0x00000000, 0x00000000,
												0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
												0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000};

												//0,8,16,24	1,9,17,25	2,10,18,26	3,11,19,27	4,12,20,28	5,13,21,29	6,14,22,30	7,15,23,31
	unsigned long NVM_REG_Writes_150nS[32] = {	0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
												0x00000000, 0x00000000, 0x00000000, 0x00000000, 0xB1200B08, 0x00000000, 0x00000000, 0x00000000,
												0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
												0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000};

												//0,8,16,24	1,9,17,25	2,10,18,26	3,11,19,27	4,12,20,28	5,13,21,29	6,14,22,30	7,15,23,31
	unsigned long NVM_REG_Writes_100nS[32] = {	0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
												0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x31200B08, 0x00000000, 0x00000000, 0x00000000,
												0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
												0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000};

												//0,8,16,24	1,9,17,25	2,10,18,26	3,11,19,27	4,12,20,28	5,13,21,29	6,14,22,30	7,15,23,31
	unsigned long NVM_REG_Writes_50nS[32] = {	0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
												0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x71200B08, 0x00000000, 0x00000000, 0x00000000,
												0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
												0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000};

	int	dss_divider = (int)(MASTER_CLOCK_FREQ_50MHZ/(FREQ_50KHZ));
	dpinperiod( dss_divider );

//	if(0)
//	{
//
//		RESULTS_STR Slew_HSoff_LSon_chA[8][NUM_SITES], Slew_HSoff_LSon_chB[8][NUM_SITES], Slew_HSoff_LSon_chC[8][NUM_SITES];
//		RESULTS_STR Slew_LSoff_HSon_chA[8][NUM_SITES], Slew_LSoff_HSon_chB[8][NUM_SITES], Slew_LSoff_HSon_chC[8][NUM_SITES];
//
//		//int slew_setting_order[4] = {1,0,2,3}; //This will go in the 50ns, 100ns, 150ns, and 200ns order
//		//	site;
//
//		//unsigned long NVM_REG_Writes[4] = {0x71200B08, 0x31200B08, 0xB1200B08, 0xF1200B08};
//		//unsigned long NVM_REG_Current[NUM_SITES];
//
//		sp100set(VBB1_SPU_GP, SP_FV, 0, SP_30V, SP_1A ); //typically power up VBB on the part to 12V 
//		lwait(5 MSEC);
//		sp100set(VBB1_SPU_GP, SP_FV, 12, SP_30V, SP_100MA ); //typically power up VBB on the part to 12V 
//		lwait(20 MSEC);
//
//		serial.write(0x84, 0xFEED);
//		serial.write(0x84, 0xDACE); 
//		serial.run();
//		lwait(3 MSEC);
//
//		serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
//		serial.run();
//		serial.dequeue(temp_read_result);
//
//		Write_NVM_Registers(NVM_REG_Writes_200nS);			//Change the rise time to be 200nS
//
//		sp100set(VBB1_SPU_GP, SP_FV, 0, SP_30V, SP_1A ); //typically power up VBB on the part to 12V 
//		lwait(5 MSEC);
//		sp100set(VBB1_SPU_GP, SP_FV, 12, SP_30V, SP_100MA ); //typically power up VBB on the part to 12V 
//		lwait(25 MSEC);
//
//		serial.write(0x84, 0xFEED);
//		serial.write(0x84, 0xDACE); 
//		serial.run();
//		lwait(3 MSEC);
//
//		serial.write(0x84, 0xFEED);
//		serial.write(0x84, 0xDACE); 
//		serial.run();
//		lwait(3 MSEC);
//
//		serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
//		serial.run();
//		serial.dequeue(temp_read_result);
//
//		if(1)
//		{
//		// Disable CPU and PDSP
//			tmMap.per_enable_set.b.pdsp_en = 0;				// Disable the PDSP
//			tmMap.per_enable_set.b.pwm_en = 0;				// Enable the PWM
//			serial.write(tmMap.per_enable_set);
//			serial.run();
//
//			tmMap.ftm_ft_en.b.vds_en = 0;				// Disable VDS fault
//			serial.write(tmMap.ftm_ft_en);
//			serial.run();
//
//			tmMap.per_enable_set.b.pdsp_en = 0;				// Disable the PDSP
//			tmMap.per_enable_set.b.pwm_en = 1;				// Enable the PWM
//			serial.write(tmMap.per_enable_set);
//			serial.run();
//			lwait( 10 MSEC);
//		}
//
//	//	if(0)
//	//	{
//	//		// Disable CPU and PDSP
//	//		tmMap.per_enable_set.b.pdsp_en = 0;				// Disable the PDSP
//	//		tmMap.per_enable_set.b.pwm_en = 0;				// Disable the PWM
//	//		serial.write(tmMap.per_enable_set);
//	//		serial.run();
//
//	//		tmMap.ftm_ft_en.b.vds_en = 0;				// Disable VDS fault
//	//		serial.write(tmMap.ftm_ft_en);
//	//		serial.run();
//
//	//		tmMap.ftm_ft_status.b.ot_status = 1;
//	//		tmMap.ftm_ft_status.b.vbb_uv_status = 1;
//	//		tmMap.ftm_ft_status.b.wd_status = 1;
//	//		tmMap.ftm_ft_status.b.sfsm_rst_status = 1;
//	//		tmMap.ftm_ft_status.b.vreg_uv_status = 1;
//	//		serial.write(tmMap.ftm_ft_status);
//	//		serial.run();
//
//	//		serial.read(tmMap.pwm_dt_cfg);
//	//		serial.run();
//	//		serial.dequeue(temp_read_result);
//
//	//		tmMap.pwm_del_a_ctrl.b.del_a_en = 0;		// Disable EDF for PhaseA
//	//		serial.write(tmMap.pwm_del_a_ctrl);
//	//		serial.run();
//
//	//		tmMap.pwm_del_b_ctrl.b.del_b_en = 0;		// Disable EDF for PhaseB
//	//		serial.write(tmMap.pwm_del_b_ctrl);
//	//		serial.run();
//
//	//		tmMap.pwm_del_c_ctrl.b.del_c_en = 0;		// Disable EDF for PhaseC
//	//		serial.write(tmMap.pwm_del_c_ctrl);
//	//		serial.run();
//
//	//		//set period to 128
//	//		tmMap.pwm_period_cfg.b.period = 1023;		//set period to 1023
//	//		serial.write(tmMap.pwm_period_cfg);
//	//		serial.run();
//
//	//		tmMap.pwm_ph_ctrl.b.ph_a_en = 1;			//enable phase A
//	//		tmMap.pwm_ph_ctrl.b.ph_b_en = 1;			//enable phase B
//	//		tmMap.pwm_ph_ctrl.b.ph_c_en = 1;			//enable phase C
//	//		serial.write(tmMap.pwm_ph_ctrl);
//	//		serial.run();
//
//	//		serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
//	//		serial.run();
//	//		serial.dequeue(temp_read_result);
//
//	//		tmMap.dft_ctrl0.b.nc0_dft_en = 1;				//Make sure that nc0_dft_en is set to 0 otherwise NC0 is forced to GND
//	//		tmMap.dft_ctrl0.b.nc1_dft_en = 1;				//Enable DMUX on NC1
//	//		serial.write(tmMap.dft_ctrl0); 
//
// //			tmMap.dft_dmux.b.dmux0_sel = 18;			// Bring out PWM_HS_A on NC0
// //			tmMap.dft_dmux.b.dmux1_sel = 21;			// Bring out PWM_LS_A on NC1
//	//		serial.write(tmMap.dft_dmux);
//	//		serial.run();
//
//	//		tmMap.per_enable_set.b.pdsp_en = 0;				// Disable the PDSP
//	//		tmMap.per_enable_set.b.pwm_en = 1;				// Enable the PWM
//	//		serial.write(tmMap.per_enable_set);
//	//		serial.run();
//	//	}
//
//	//////////////////////////////////////////////////////////////////////////////////////
//	//	//Turn everything off and enable gate control, prime ls high on outx
//
//
//	//	//mcurun( MCU_NOANALOG, "Slew_Fall" ); // Not working right now. TTR later
//	//	//mcurun( MCU_NOANALOG, "Slew_Rise" ); //
//
//		cbitclose( 	CBIT_34_Connect_APUs_to_CA_CB_and_CC);		//Connect APUs to CA, CB, and CC
//
//		apu12set( CA_APU17_GP, APU12_FV, 17.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI ); // Set CA to be VBB/2
//		apu12set( CB_APU18_GP, APU12_FV, 17.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI ); // Set CB to be VBB/2
//		apu12set( CC_UNCONNECT_APU19_GP, APU12_FV, 17.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI ); // Set CC to be VBB/2
//
//		if(0) //Debug
//		{
//			OUTX_FALL();
//			lwait(1 MSEC);
//			OUTX_RISE();
//			lwait(1 MSEC);
//
//			apu12set( CA_APU17_GP, APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI ); // Set CA to be VBB/2
//			apu12set( CB_APU18_GP, APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI ); // Set CB to be VBB/2
//			apu12set( CC_UNCONNECT_APU19_GP, APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI ); // Set CC to be VBB/2
//
//			Clear_NVM_Registers();
//		}
//
//		lwait(3 MSEC);
//		for(int i=0; i<4; i++)
//		{
//
//			//if(0)//old method
//			//{
//			//	tmMap.pwm_cfg.b.slew_sel = slew_setting_order[i]; //50ns 100ns 150ns 200ns
//			//	serial.write(tmMap.pwm_cfg);
//			//	serial.run();		
//
//			//	serial.write((int)0x0001, (unsigned long)0x0660);	//Stop
//			//	serial.run();
//			//	lwait(1 MSEC);
//			//	serial.write((int)0x0001, (unsigned long)0x0000);	//Start
//			//	serial.run();
//			//	lwait(1 MSEC);
//			//	serial.write((int)0x0001, (unsigned long)0x0660);	//Stop
//			//	serial.run();
//			//	lwait(1 MSEC);
//			//	serial.write((int)0x0001, (unsigned long)0x0000);	//Start
//			//	serial.run();
//			//	lwait(1 MSEC);
//			//}
////				if(1)//Christy's Method
////				{
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////200nS
////				tmMap.nvm_cfg_2.b.pwmGDSlewRate = 1; // 200ns
////				serial.write(tmMap.nvm_cfg_2);
////				serial.run();
////
////				serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
////				serial.run();
////				serial.dequeue(temp_read_result); //Verify that you're in test mode.
////
////				serial.write((int)0x1188, (unsigned long)0xF1200B08);	//Should be 200nS 0x11 Write to NVM2 to set the slew time to 3 (Bits 31:30).... Not sure what the other bits are needed for yet.
////				serial.run();
////				lwait(10 MSEC);
////
////				serial.read((unsigned long)0x1188); //Read PLL clock setting
////				serial.run();
////				serial.dequeue(temp_read_result); //Verify that you're in test mode.
////
////				serial.write((int)0x200C, (unsigned long)0x0005F588);	//Trigger transfer settings to shadow
////				serial.run();
////				lwait(1 MSEC);
////
////				serial.write((int)0x20F0, (unsigned long)0x00000154);	//Set Reg EE Timing Offset
////				serial.run();
////				lwait(1 MSEC);			
////
////				serial.read((unsigned long)0x212C); //Read PLL clock setting
////				serial.run();
////				serial.dequeue(temp_read_result); //Verify that you're in test mode.
////
////				serial.write((int)0x212C, (unsigned long)0x00000001);	//Set Reg EE Timing Offset
////				serial.run();
////				lwait(1 MSEC);
////
////				serial.write((int)0x2108, (unsigned long)0x00002380);	//Turn on LS //Falling
////				serial.run();
////				lwait(1 MSEC);				
////
////				serial.write((int)0x2108, (unsigned long)0x00003C00);	//Turn on HS //Rising
////				serial.run();
////				lwait(1 MSEC);
////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////// 50nS
////				serial.write((int)0x1188, (unsigned long)0x71200B08);	//Should be 50nS 0x01
////				serial.run();
////				lwait(1 MSEC);
////
////				serial.write((int)0x200C, (unsigned long)0x0005F588);	//Trigger transfer settings to shadow
////				serial.run();
////				lwait(1 MSEC);
////
////				serial.write((int)0x20F0, (unsigned long)0x00000154);	//Set Reg EE Timing Offset
////				serial.run();
////				lwait(1 MSEC);			
////
////				serial.read((unsigned long)0x212C); //Read PLL clock setting
////				serial.run();
////				serial.dequeue(temp_read_result); //Verify that you're in test mode.
////
////				serial.write((int)0x212C, (unsigned long)0x00000001);	//Set Reg EE Timing Offset
////				serial.run();
////				lwait(1 MSEC);
////
////				serial.write((int)0x2108, (unsigned long)0x00002380);	//Turn on LS //Falling
////				serial.run();
////				lwait(1 MSEC);				
////
////				serial.write((int)0x2108, (unsigned long)0x00003C00);	//Turn on HS //Rising
////				serial.run();
////				lwait(1 MSEC);
////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////// 100nS
////				serial.write((int)0x1188, (unsigned long)0x31200B08);	//Should be 100nS 0x00
////				serial.run();
////				lwait(1 MSEC);
////
////				serial.write((int)0x200C, (unsigned long)0x0005F588);	//Trigger transfer settings to shadow
////				serial.run();
////				lwait(1 MSEC);
////
////				serial.write((int)0x20F0, (unsigned long)0x00000154);	//Set Reg EE Timing Offset
////				serial.run();
////				lwait(1 MSEC);			
////
////				serial.read((unsigned long)0x212C); //Read PLL clock setting
////				serial.run();
////				serial.dequeue(temp_read_result); //Verify that you're in test mode.
////
////				serial.write((int)0x212C, (unsigned long)0x00000001);	//Set Reg EE Timing Offset
////				serial.run();
////				lwait(1 MSEC);
////
////				serial.write((int)0x2108, (unsigned long)0x00002380);	//Turn on LS //Falling
////				serial.run();
////				lwait(1 MSEC);				
////
////				serial.write((int)0x2108, (unsigned long)0x00003C00);	//Turn on HS //Rising
////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////// 150nS
////				serial.write((int)0x1188, (unsigned long)0xB1200B08);	//Should be 150nS 0x10
////				serial.run();
////				lwait(1 MSEC);
////
////				serial.write((int)0x200C, (unsigned long)0x0005F588);	//Trigger transfer settings to shadow
////				serial.run();
////				lwait(1 MSEC);
////
////				serial.write((int)0x20F0, (unsigned long)0x00000154);	//Set Reg EE Timing Offset
////				serial.run();
////				lwait(1 MSEC);			
////
////				serial.read((unsigned long)0x212C); //Read PLL clock setting
////				serial.run();
////				serial.dequeue(temp_read_result); //Verify that you're in test mode.
////
////				serial.write((int)0x212C, (unsigned long)0x00000001);	//Set Reg EE Timing Offset
////				serial.run();
////				lwait(1 MSEC);
////
////				serial.write((int)0x2108, (unsigned long)0x00002380);	//Turn on LS //Falling
////				serial.run();
////				lwait(1 MSEC);				
////
////				serial.write((int)0x2108, (unsigned long)0x00003C00);	//Turn on HS //Rising
////
////			}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//
//			OUTX_FALL();
//			lwait(1 MSEC);
//
//			//mcurun( MCU_NOANALOG, "Slew_Rise" );
//			qtmumode( QTMU_GP, QTMU_TIMER, QTMU_ARMOUTOFF );
//			dpinrcvset( "OUTA", DPIN_RCV_IO, 0.8, 0.2, MS_ALL ); //Need to measure the height of OUTX for 20/80%
//			qtmustart(	QTMU_GP, "OUTA", QTMU_RCVL, QTMU_POS, 0, 20, 0.0 ); //Low Side
//			qtmustop(	QTMU_GP, "OUTA", QTMU_RCVH, QTMU_POS, 0, 20, 0.0 ); //High Side
//			qtmuarm	(	QTMU_GP, "AUTO", 1, QTMU_EDGE, QTMU_POS );
//
//			OUTX_RISE();
//			qtmumt( QTMU_GP, QTMU_READTIME, 2000 , -1, -1, 1 );
//			groupgetresults( Slew_LSoff_HSon_chA[i], NUM_SITES );
//			//qtmuarm	(	QTMU_GP, "AUTO", 1, QTMU_EDGE, QTMU_POS );
//
//			//mcurun( MCU_NOANALOG, "Slew_Fall" );
//			OUTX_FALL();
//			qtmumt( QTMU_GP, QTMU_READTIME, 2000 , -1, -1, 1 );
//			groupgetresults( Slew_HSoff_LSon_chA[i], NUM_SITES );
//
//			dpinrcvset( "OUTB", DPIN_RCV_IO, 0.5, 0.2, MS_ALL ); //Need to measure the height of OUTX for 20/80%
//			qtmustart(	QTMU_GP, "OUTB", QTMU_RCVL, QTMU_POS, 0, 0, 0.0 ); //Low Side
//			qtmustop(	QTMU_GP, "OUTB", QTMU_RCVH, QTMU_POS, 0, 0, 0.0 ); //High Side
//			//qtmuarm	(	QTMU_GP, "AUTO", 1, QTMU_EDGE, QTMU_POS );
//
//			//mcurun( MCU_NOANALOG, "Slew_Rise" );
//			OUTX_RISE();
//			qtmumt( QTMU_GP, QTMU_READTIME, 2000 , -1, -1, 1 );
//			groupgetresults( Slew_LSoff_HSon_chB[i], NUM_SITES );
//
//			//mcurun( MCU_NOANALOG, "Slew_Fall" );
//			OUTX_FALL();
//			qtmumt( QTMU_GP, QTMU_READTIME, 2000 , -1, -1, 1 );
//			groupgetresults( Slew_HSoff_LSon_chB[i], NUM_SITES );
//
//			dpinrcvset( "OUTC", DPIN_RCV_IO, 0.5, 0.2, MS_ALL ); //Need to measure the height of OUTX for 20/80%
//			qtmustart(	QTMU_GP, "OUTC", QTMU_RCVL, QTMU_POS, 0, 0, 0.0 ); //Low Side
//			qtmustop(	QTMU_GP, "OUTC", QTMU_RCVH, QTMU_POS, 0, 0, 0.0 ); //High Side
//			//qtmuarm	(	QTMU_GP, "AUTO", 1, QTMU_EDGE, QTMU_POS );
//
//			//mcurun( MCU_NOANALOG, "Slew_Rise" );
//			OUTX_RISE();
//			qtmumt( QTMU_GP, QTMU_READTIME, 2000 , -1, -1, 1 );
//			groupgetresults( Slew_LSoff_HSon_chC[i], NUM_SITES );
//
//			//mcurun( MCU_NOANALOG, "Slew_Fall" );
//			OUTX_FALL();
//			qtmumt( QTMU_GP, QTMU_READTIME, 2000 , -1, -1, 1 );
//			groupgetresults( Slew_HSoff_LSon_chC[i], NUM_SITES );
//		}
//
//		sp100set(VBB1_SPU_GP, SP_FV, 38, SP_100V, SP_100MA ); //typically power up VBB on the part to 12V 
//
//		apu12set( CA_APU17_GP, APU12_FV, 20.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI ); // Set CA to be VBB/2
//		apu12set( CB_APU18_GP, APU12_FV, 20.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI ); // Set CB to be VBB/2
//		apu12set( CC_UNCONNECT_APU19_GP, APU12_FV, 20.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI ); // Set CC to be VBB/2
//
//		for(int i=0; i<4; i++)
//		{
//
//			//tmMap.pwm_cfg.b.slew_sel = slew_setting_order[i]; //50ns 100ns 150ns 200ns
//			//serial.write(tmMap.ana_test3);
//			//serial.run();
//
//			dpinrcvset( "OUTA", DPIN_RCV_IO, 0.5, 0.2, MS_ALL ); //Need to measure the height of OUTX for 20/80%
//			qtmustart(	QTMU_GP, "OUTA", QTMU_RCVL, QTMU_POS, 0, 0, 0.0 ); //Low Side
//			qtmustop(	QTMU_GP, "OUTA", QTMU_RCVH, QTMU_POS, 0, 0, 0.0 ); //High Side
//
//			mcurun( MCU_NOANALOG, "Slew_Rise" );
//			qtmumt( QTMU_GP, QTMU_READTIME, 2000 , -1, -1, 1 );
//			groupgetresults( Slew_LSoff_HSon_chA[i+4], NUM_SITES );
//			//qtmuarm	(	QTMU_GP, "AUTO", 1, QTMU_EDGE, QTMU_POS );
//
//			mcurun( MCU_NOANALOG, "Slew_Fall" );
//			qtmumt( QTMU_GP, QTMU_READTIME, 2000 , -1, -1, 1 );
//			groupgetresults( Slew_HSoff_LSon_chA[i+4], NUM_SITES );
//
//			dpinrcvset( "OUTB", DPIN_RCV_IO, 0.5, 0.2, MS_ALL ); //Need to measure the height of OUTX for 20/80%
//			qtmustart(	QTMU_GP, "OUTB", QTMU_RCVL, QTMU_POS, 0, 0, 0.0 ); //Low Side
//			qtmustop(	QTMU_GP, "OUTB", QTMU_RCVH, QTMU_POS, 0, 0, 0.0 ); //High Side
//			//qtmuarm	(	QTMU_GP, "AUTO", 1, QTMU_EDGE, QTMU_POS );
//
//			mcurun( MCU_NOANALOG, "Slew_Rise" );
//			qtmumt( QTMU_GP, QTMU_READTIME, 2000 , -1, -1, 1 );
//			groupgetresults( Slew_LSoff_HSon_chB[i+4], NUM_SITES );
//
//			mcurun( MCU_NOANALOG, "Slew_Fall" );
//			qtmumt( QTMU_GP, QTMU_READTIME, 2000 , -1, -1, 1 );
//			groupgetresults( Slew_HSoff_LSon_chB[i+4], NUM_SITES );
//
//			dpinrcvset( "OUTC", DPIN_RCV_IO, 0.5, 0.2, MS_ALL ); //Need to measure the height of OUTX for 20/80%
//			qtmustart(	QTMU_GP, "OUTC", QTMU_RCVL, QTMU_POS, 0, 0, 0.0 ); //Low Side
//			qtmustop(	QTMU_GP, "OUTC", QTMU_RCVH, QTMU_POS, 0, 0, 0.0 ); //High Side
//			//qtmuarm	(	QTMU_GP, "AUTO", 1, QTMU_EDGE, QTMU_POS );
//
//			mcurun( MCU_NOANALOG, "Slew_Rise" );
//			qtmumt( QTMU_GP, QTMU_READTIME, 2000 , -1, -1, 1 );
//			groupgetresults( Slew_LSoff_HSon_chC[i+4], NUM_SITES );
//
//			mcurun( MCU_NOANALOG, "Slew_Fall" );
//			qtmumt( QTMU_GP, QTMU_READTIME, 2000 , -1, -1, 1 );
//			groupgetresults( Slew_HSoff_LSon_chC[i+4], NUM_SITES );
//		}
//
//		//tmMap.ana_test3.b.pwm_hs_0 = 1;		// ChA, HS Pull-up
//		//tmMap.ana_test3.b.pwm_hs_1 = 1;		// ChB, HS Pull-up
//		//tmMap.ana_test3.b.pwm_hs_2 = 1;		// ChC, HS Pull-up
//		//tmMap.ana_test3.b.pwm_ls_0 = 0;		// ChA, LS Pull-down
//		//tmMap.ana_test3.b.pwm_ls_1 = 0;		// ChB, LS Pull-down
//		//tmMap.ana_test3.b.pwm_ls_2 = 0;		// ChC, LS Pull-down
//		//tmMap.ana_test3.b.pwm_tm_en = 1;	// Enable Gate Control Test Mode
//		//serial.write(tmMap.ana_test3);
//		//serial.run();
//
//		//qtmumt( QTMU_GP, QTMU_READTIME, 2000 , -1, -1, 1 );
//		//groupgetresults( DT_LSoff_HSon_chA_tog[i], NUM_SITES );
//		//groupgetresults( DT_LSoff_HSon_chB_tog[i], NUM_SITES );
//		//groupgetresults( DT_LSoff_HSon_chC_tog[i], NUM_SITES );
//
//
//		//dpinrcvset( "OUTA", DPIN_RCV_IO, 1.35, 0.45, MS_ALL );
//
//		//dpinrcvset( "OUTA", DPIN_RCV_IO, 0.5, 0.2, MS_ALL ); //Need to measure the height of OUTX for 20/80%
//		//qtmustart(	QTMU_GP, "OUTA", QTMU_RCVL, QTMU_POS, 0, 0, 0.0 ); //Low Side
//		//qtmustop(	QTMU_GP, "OUTA", QTMU_RCVH, QTMU_POS, 0, 0, 0.0 ); //High Side
//		//qtmuarm	(	QTMU_GP, "AUTO", 1, QTMU_EDGE, QTMU_POS );	
//
//		//dpinrcvset( "OUTB", DPIN_RCV_IO, 0.5, 0.2, MS_ALL ); //Need to measure the height of OUTX for 20/80%
//		//qtmustart(	QTMU_GP, "OUTB", QTMU_RCVL, QTMU_POS, 0, 0, 0.0 ); //Low Side
//		//qtmustop(	QTMU_GP, "OUTB", QTMU_RCVH, QTMU_POS, 0, 0, 0.0 ); //High Side
//		//qtmuarm	(	QTMU_GP, "AUTO", 1, QTMU_EDGE, QTMU_POS );	
//
//		//dpinrcvset( "OUTC", DPIN_RCV_IO, 0.5, 0.2, MS_ALL ); //Need to measure the height of OUTX for 20/80%
//		//qtmustart(	QTMU_GP, "OUTC", QTMU_RCVL, QTMU_POS, 0, 0, 0.0 ); //Low Side
//		//qtmustop(	QTMU_GP, "OUTC", QTMU_RCVH, QTMU_POS, 0, 0, 0.0 ); //High Side
//		//qtmuarm	(	QTMU_GP, "AUTO", 1, QTMU_EDGE, QTMU_POS );	
//
//
//		//tmMap.ana_test3.b.pwm_hs_0 = 0;		// ChA, HS Pull-up
//		//tmMap.ana_test3.b.pwm_hs_1 = 0;		// ChB, HS Pull-up
//		//tmMap.ana_test3.b.pwm_hs_2 = 0;		// ChC, HS Pull-up
//		//tmMap.ana_test3.b.pwm_ls_0 = 1;		// ChA, LS Pull-down
//		//tmMap.ana_test3.b.pwm_ls_1 = 0;		// ChB, LS Pull-down
//		//tmMap.ana_test3.b.pwm_ls_2 = 0;		// ChC, LS Pull-down
//		//tmMap.ana_test3.b.pwm_tm_en = 1;	// Enable Gate Control Test Mode
//		//serial.write(tmMap.ana_test3);
//		//serial.run();
//
//		//groupgetresults( DT_LSoff_HSon_chA_tog[i], NUM_SITES );
//		//groupgetresults( DT_LSoff_HSon_chB_tog[i], NUM_SITES );
//		//groupgetresults( DT_LSoff_HSon_chC_tog[i], NUM_SITES );
//
//		////Pull measurement from QTMU
//		//qtmumt( QTMU_GP, QTMU_READTIME, 2000 , -1, -1, 1 );
//		//groupgetresults( DT_HSoff_LSon_chA_tog[0], NUM_SITES );
//		////msScaleDataAll( 1E-3, DT_LSoff_HSon_chA, NUM_SITES );	// Convert to uS
//
//		//msLogResultAll(DSIndex++, DT_HSoff_LSon_chA_tog[0] );
//
//		sp100set(VBB1_SPU_GP, SP_FV, 0, SP_30V, SP_100MA ); //typically power up VBB on the part to 12V 
//
//		apu12set( CA_APU17_GP, APU12_FV, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI ); // Set CA to be VBB/2
//		apu12set( CB_APU18_GP, APU12_FV, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI ); // Set CB to be VBB/2
//		apu12set( CC_UNCONNECT_APU19_GP, APU12_FV, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI ); // Set CC to be VBB/2
//		lwait(1 MSEC);
//		
//		sp100set(VBB1_SPU_GP, SP_OFF, 0, SP_30V, SP_100MA ); //typically power up VBB on the part to 12V 		
//		apu12set( CA_APU17_GP, APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI ); // Set CA to be VBB/2
//		apu12set( CB_APU18_GP, APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI ); // Set CB to be VBB/2
//		apu12set( CC_UNCONNECT_APU19_GP, APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI ); // Set CC to be VBB/2
//
//
//		cbitopen(	CBIT_34_Connect_APUs_to_CA_CB_and_CC);  //Disconnect APUs from CX
//	}

	return SUCCESS;
}
int Slew_Rate_2(int &DSIndex)
{
												//0,8,16,24	1,9,17,25	2,10,18,26	3,11,19,27	4,12,20,28	5,13,21,29	6,14,22,30	7,15,23,31
	//unsigned long NVM_REG_Writes_200nS[32] = {	0x00000000, 0x00000000, 0xC0000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
	//											0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
	//											0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
	//											0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000};

	//											//0,8,16,24	1,9,17,25	2,10,18,26	3,11,19,27	4,12,20,28	5,13,21,29	6,14,22,30	7,15,23,31
	//unsigned long NVM_REG_Writes_150nS[32] = {	0x00000000, 0x00000000, 0x80000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
	//											0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
	//											0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
	//											0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000};

	//											//0,8,16,24	1,9,17,25	2,10,18,26	3,11,19,27	4,12,20,28	5,13,21,29	6,14,22,30	7,15,23,31
	//unsigned long NVM_REG_Writes_100nS[32] = {	0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
	//											0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
	//											0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
	//											0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000};

	//											//0,8,16,24	1,9,17,25	2,10,18,26	3,11,19,27	4,12,20,28	5,13,21,29	6,14,22,30	7,15,23,31
	//unsigned long NVM_REG_Writes_50nS[32] = {	0x00000000, 0x00000000, 0x40000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
	//											0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
	//											0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
	//											0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000};

	int	dss_divider = (int)(MASTER_CLOCK_FREQ_50MHZ/(FREQ_50KHZ));
	dpinperiod( dss_divider );

	sp100set(VBB1_SPU_GP, SP_FV, 0, SP_30V, SP_1A ); //typically power up VBB on the part to 12V 
	lwait(5 MSEC);
	sp100set(VBB1_SPU_GP, SP_FV, 12, SP_30V, SP_100MA ); //typically power up VBB on the part to 12V 
	lwait(20 MSEC);

	serial.write(0x84, 0xFEED);
	serial.write(0x84, 0xDACE); 
	serial.run();
	lwait(3 MSEC);

	serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
	serial.run();
	serial.dequeue(temp_read_result);

	//if(0)
	//	Write_NVM_Registers(NVM_REG_Writes_50nS);			//Change the rise time to be 200nS

	//if(0)
	//	Write_NVM_Registers(NVM_REG_Writes_100nS);			//Change the rise time to be 200nS

	//if(0)
	//	Write_NVM_Registers(NVM_REG_Writes_150nS);			//Change the rise time to be 200nS

	//if(0)
	//	Write_NVM_Registers(NVM_REG_Writes_200nS);			//Change the rise time to be 200nS

	//if(0)//Shadow Register Version
	//{
	//	//200nS
	//	//serial.write(0x1188, 0xC0000000);
	//	//serial.run();

	//	tmMap.pwm_cfg.b.slew_sel = 3;
	//	serial.write(tmMap.pwm_cfg);
	//	serial.run();

	//	serial.read(tmMap.pwm_cfg);
	//	serial.run();
	//	serial.dequeue(temp_read_result);

	//	serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
	//	serial.run();
	//	serial.dequeue(temp_read_result);

	//	//Start motor
	//	userMap.ref_cmd.bcom.ref_cmd = 0x41DB;
	//	serial.write(userMap.ref_cmd);
	//	serial.run();

	//	serial.read(userMap.ref_cmd);
	//	serial.run();
	//	serial.dequeue(temp_read_result);

	//	//Stop motor
	//	userMap.ref_cmd.bcom.ref_cmd = 0x0;
	//	serial.write(userMap.ref_cmd);
	//	serial.run();

	//	serial.read(userMap.ref_cmd);
	//	serial.run();
	//	serial.dequeue(temp_read_result);
	//}

	if(0)//Shadow Register Version
	{

		cbitclose(	CBIT_8_Disconnect_OUTX_from_buffers_to_use_other_resources,
					CBIT_10_SPU_to_CB,
					CBIT_13_Connect_SPULS_to_OUTB_Need_to_close_cbit_8_first);
		gprclosek(	GPK26_SPUL3_31_to_GND_or_DIF);	
		lwait(3 MSEC);
		sp100set(CX_LSS_VBB2_OUTX_SPU_GP, SP_FV, 5, SP_30V, SP_1MA );				//set CB to 3.6V

////////////////////////////////////////////////////////////////////////////////////////////////////////////
		//100nS, make sure that the low side is high to begin with
		tmMap.ana_test3.b.pwm_ls_0 = 1;		// BIT 8	ChA, LS Pull-up
		tmMap.ana_test3.b.pwm_ls_1 = 1;		// BIT 8	ChB, LS Pull-up
		tmMap.ana_test3.b.pwm_ls_2 = 1;		// BIT 8	ChC, LS Pull-up
		tmMap.ana_test3.b.pwm_hs_0 = 0;		// BIT 11	ChA, HS Pull-up
		tmMap.ana_test3.b.pwm_hs_1 = 0;		// BIT 11	ChB, HS Pull-up
		tmMap.ana_test3.b.pwm_hs_2 = 0;		// BIT 11	ChC, HS Pull-up
		tmMap.ana_test3.b.pwm_tm_en = 1;	// BIT 13	Enable Gate Control Test Mode
		serial.write(tmMap.ana_test3);
		serial.run();

		//OUTA Rise measurement
		tmMap.ana_test3.b.pwm_ls_0 = 1;		// BIT 7	ChA, LS Pull-up
		tmMap.ana_test3.b.pwm_hs_0 = 0;		// BIT 10	ChA, HS Pull-up
		tmMap.ana_test3.b.pwm_tm_en = 1;	// BIT 13	Enable Gate Control Test Mode
		serial.write(tmMap.ana_test3);
		serial.run();

		//OUTA Fall measurement
		tmMap.ana_test3.b.pwm_ls_0 = 1;		// BIT 7	ChA, LS Pull-up
		tmMap.ana_test3.b.pwm_hs_0 = 0;		// BIT 10	ChA, HS Pull-up
		tmMap.ana_test3.b.pwm_tm_en = 1;	// BIT 13	Enable Gate Control Test Mode
		serial.write(tmMap.ana_test3);
		serial.run();

		//OUTB Rise measurement
		tmMap.ana_test3.b.pwm_ls_1 = 1;		// BIT 8	ChB, LS Pull-up
		tmMap.ana_test3.b.pwm_hs_1 = 0;		// BIT 11	ChB, HS Pull-up
		tmMap.ana_test3.b.pwm_tm_en = 1;	// BIT 13	Enable Gate Control Test Mode
		serial.write(tmMap.ana_test3);
		serial.run();

		//OUTB Fall measurement
		tmMap.ana_test3.b.pwm_ls_1 = 1;		// BIT 8	ChB, LS Pull-up
		tmMap.ana_test3.b.pwm_hs_1 = 0;		// BIT 11	ChB, HS Pull-up
		tmMap.ana_test3.b.pwm_tm_en = 1;	// BIT 13	Enable Gate Control Test Mode
		serial.write(tmMap.ana_test3);
		serial.run();

		//OUTC Rise measurement
		tmMap.ana_test3.b.pwm_ls_2 = 1;		// BIT 9	ChC, LS Pull-up
		tmMap.ana_test3.b.pwm_hs_2 = 0;		// BIT 12	ChC, HS Pull-up
		tmMap.ana_test3.b.pwm_tm_en = 1;	// BIT 13	Enable Gate Control Test Mode
		serial.write(tmMap.ana_test3);
		serial.run();

		//OUTC Fall measurement
		tmMap.ana_test3.b.pwm_ls_2 = 1;		// BIT 9	ChC, LS Pull-up
		tmMap.ana_test3.b.pwm_hs_2 = 0;		// BIT 12	ChC, HS Pull-up
		tmMap.ana_test3.b.pwm_tm_en = 1;	// BIT 13	Enable Gate Control Test Mode
		serial.write(tmMap.ana_test3);
		serial.run();

////////////////////////////////////////////////////////////////////////////////////////////////////////////
		//50nS
		serial.write(0x1188, 0x40000000);
		serial.run();

		serial.write(0x2020, 0x08000000);
		serial.run();

		//OUTA Rise measurement
		tmMap.ana_test3.b.pwm_ls_0 = 1;		// BIT 7	ChA, LS Pull-up
		tmMap.ana_test3.b.pwm_hs_0 = 0;		// BIT 10	ChA, HS Pull-up
		tmMap.ana_test3.b.pwm_tm_en = 1;	// BIT 13	Enable Gate Control Test Mode
		serial.write(tmMap.ana_test3);
		serial.run();

		//OUTA Fall measurement
		tmMap.ana_test3.b.pwm_ls_0 = 1;		// BIT 7	ChA, LS Pull-up
		tmMap.ana_test3.b.pwm_hs_0 = 0;		// BIT 10	ChA, HS Pull-up
		tmMap.ana_test3.b.pwm_tm_en = 1;	// BIT 13	Enable Gate Control Test Mode
		serial.write(tmMap.ana_test3);
		serial.run();

		//OUTB Rise measurement
		tmMap.ana_test3.b.pwm_ls_1 = 1;		// BIT 8	ChB, LS Pull-up
		tmMap.ana_test3.b.pwm_hs_1 = 0;		// BIT 11	ChB, HS Pull-up
		tmMap.ana_test3.b.pwm_tm_en = 1;	// BIT 13	Enable Gate Control Test Mode
		serial.write(tmMap.ana_test3);
		serial.run();

		//OUTB Fall measurement
		tmMap.ana_test3.b.pwm_ls_1 = 1;		// BIT 8	ChB, LS Pull-up
		tmMap.ana_test3.b.pwm_hs_1 = 0;		// BIT 11	ChB, HS Pull-up
		tmMap.ana_test3.b.pwm_tm_en = 1;	// BIT 13	Enable Gate Control Test Mode
		serial.write(tmMap.ana_test3);
		serial.run();

		//OUTC Rise measurement
		tmMap.ana_test3.b.pwm_ls_2 = 1;		// BIT 9	ChC, LS Pull-up
		tmMap.ana_test3.b.pwm_hs_2 = 0;		// BIT 12	ChC, HS Pull-up
		tmMap.ana_test3.b.pwm_tm_en = 1;	// BIT 13	Enable Gate Control Test Mode
		serial.write(tmMap.ana_test3);
		serial.run();

		//OUTC Fall measurement
		tmMap.ana_test3.b.pwm_ls_2 = 1;		// BIT 9	ChC, LS Pull-up
		tmMap.ana_test3.b.pwm_hs_2 = 0;		// BIT 12	ChC, HS Pull-up
		tmMap.ana_test3.b.pwm_tm_en = 1;	// BIT 13	Enable Gate Control Test Mode
		serial.write(tmMap.ana_test3);
		serial.run();
		
////////////////////////////////////////////////////////////////////////////////////////////////////////////
		//150nS
		serial.write(0x1188, 0x80000000);
		serial.run();

		serial.write(0x2020, 0x10000000);
		serial.run();

		//OUTA Rise measurement
		tmMap.ana_test3.b.pwm_ls_0 = 1;		// BIT 7	ChA, LS Pull-up
		tmMap.ana_test3.b.pwm_hs_0 = 0;		// BIT 10	ChA, HS Pull-up
		tmMap.ana_test3.b.pwm_tm_en = 1;	// BIT 13	Enable Gate Control Test Mode
		serial.write(tmMap.ana_test3);
		serial.run();

		//OUTA Fall measurement
		tmMap.ana_test3.b.pwm_ls_0 = 1;		// BIT 7	ChA, LS Pull-up
		tmMap.ana_test3.b.pwm_hs_0 = 0;		// BIT 10	ChA, HS Pull-up
		tmMap.ana_test3.b.pwm_tm_en = 1;	// BIT 13	Enable Gate Control Test Mode
		serial.write(tmMap.ana_test3);
		serial.run();

		//OUTB Rise measurement
		tmMap.ana_test3.b.pwm_ls_1 = 1;		// BIT 8	ChB, LS Pull-up
		tmMap.ana_test3.b.pwm_hs_1 = 0;		// BIT 11	ChB, HS Pull-up
		tmMap.ana_test3.b.pwm_tm_en = 1;	// BIT 13	Enable Gate Control Test Mode
		serial.write(tmMap.ana_test3);
		serial.run();

		//OUTB Fall measurement
		tmMap.ana_test3.b.pwm_ls_1 = 1;		// BIT 8	ChB, LS Pull-up
		tmMap.ana_test3.b.pwm_hs_1 = 0;		// BIT 11	ChB, HS Pull-up
		tmMap.ana_test3.b.pwm_tm_en = 1;	// BIT 13	Enable Gate Control Test Mode
		serial.write(tmMap.ana_test3);
		serial.run();

		//OUTC Rise measurement
		tmMap.ana_test3.b.pwm_ls_2 = 1;		// BIT 9	ChC, LS Pull-up
		tmMap.ana_test3.b.pwm_hs_2 = 0;		// BIT 12	ChC, HS Pull-up
		tmMap.ana_test3.b.pwm_tm_en = 1;	// BIT 13	Enable Gate Control Test Mode
		serial.write(tmMap.ana_test3);
		serial.run();

		//OUTC Fall measurement
		tmMap.ana_test3.b.pwm_ls_2 = 1;		// BIT 9	ChC, LS Pull-up
		tmMap.ana_test3.b.pwm_hs_2 = 0;		// BIT 12	ChC, HS Pull-up
		tmMap.ana_test3.b.pwm_tm_en = 1;	// BIT 13	Enable Gate Control Test Mode
		serial.write(tmMap.ana_test3);
		serial.run();

////////////////////////////////////////////////////////////////////////////////////////////////////////////
		//200nS
		serial.write(0x1188, 0xC0000000);
		serial.run();

		serial.write(0x2020, 0x18000000);
		serial.run();

		//OUTA Rise measurement
		tmMap.ana_test3.b.pwm_ls_0 = 1;		// BIT 7	ChA, LS Pull-up
		tmMap.ana_test3.b.pwm_hs_0 = 0;		// BIT 10	ChA, HS Pull-up
		tmMap.ana_test3.b.pwm_tm_en = 1;	// BIT 13	Enable Gate Control Test Mode
		serial.write(tmMap.ana_test3);
		serial.run();

		//OUTA Fall measurement
		tmMap.ana_test3.b.pwm_ls_0 = 1;		// BIT 7	ChA, LS Pull-up
		tmMap.ana_test3.b.pwm_hs_0 = 0;		// BIT 10	ChA, HS Pull-up
		tmMap.ana_test3.b.pwm_tm_en = 1;	// BIT 13	Enable Gate Control Test Mode
		serial.write(tmMap.ana_test3);
		serial.run();

		//OUTB Rise measurement
		tmMap.ana_test3.b.pwm_ls_1 = 1;		// BIT 8	ChB, LS Pull-up
		tmMap.ana_test3.b.pwm_hs_1 = 0;		// BIT 11	ChB, HS Pull-up
		tmMap.ana_test3.b.pwm_tm_en = 1;	// BIT 13	Enable Gate Control Test Mode
		serial.write(tmMap.ana_test3);
		serial.run();

		//OUTB Fall measurement
		tmMap.ana_test3.b.pwm_ls_1 = 1;		// BIT 8	ChB, LS Pull-up
		tmMap.ana_test3.b.pwm_hs_1 = 0;		// BIT 11	ChB, HS Pull-up
		tmMap.ana_test3.b.pwm_tm_en = 1;	// BIT 13	Enable Gate Control Test Mode
		serial.write(tmMap.ana_test3);
		serial.run();

		//OUTC Rise measurement
		tmMap.ana_test3.b.pwm_ls_2 = 1;		// BIT 9	ChC, LS Pull-up
		tmMap.ana_test3.b.pwm_hs_2 = 0;		// BIT 12	ChC, HS Pull-up
		tmMap.ana_test3.b.pwm_tm_en = 1;	// BIT 13	Enable Gate Control Test Mode
		serial.write(tmMap.ana_test3);
		serial.run();

		//OUTC Fall measurement
		tmMap.ana_test3.b.pwm_ls_2 = 1;		// BIT 9	ChC, LS Pull-up
		tmMap.ana_test3.b.pwm_hs_2 = 0;		// BIT 12	ChC, HS Pull-up
		tmMap.ana_test3.b.pwm_tm_en = 1;	// BIT 13	Enable Gate Control Test Mode
		serial.write(tmMap.ana_test3);
		serial.run();
		
////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Cleanup	
		sp100set(CX_LSS_VBB2_OUTX_SPU_GP, SP_FV, 0, SP_30V, SP_1MA );				//set CB to 3.6V
		lwait(1 MSEC);
		sp100set(CX_LSS_VBB2_OUTX_SPU_GP, SP_OFF, 0, SP_30V, SP_1MA );				//set CB to 3.6V
		lwait(1 MSEC);
		cbitopen(	CBIT_8_Disconnect_OUTX_from_buffers_to_use_other_resources,
					CBIT_10_SPU_to_CB,
					CBIT_13_Connect_SPULS_to_OUTB_Need_to_close_cbit_8_first);
		gpropenk(	GPK26_SPUL3_31_to_GND_or_DIF);	
		lwait(3 MSEC);
	

	}

	sp100set(VBB1_SPU_GP, SP_FV, 0, SP_30V, SP_1A ); //typically power up VBB on the part to 12V 
	lwait(5 MSEC);
	sp100set(VBB1_SPU_GP, SP_FV, 12, SP_30V, SP_100MA ); //typically power up VBB on the part to 12V 
	lwait(25 MSEC);

	serial.write(0x84, 0xFEED);
	serial.write(0x84, 0xDACE); 
	serial.run();

	serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
	serial.run();
	serial.dequeue(temp_read_result);

	return SUCCESS;
}
int OUTX_RISE()
{
	//qtmuarm	(	QTMU_GP, "AUTO", 1, QTMU_LEVEL, QTMU_POS );

	tmMap.ana_test3.b.pwm_hs_0 = 1;		// ChA, HS Pull-up
	tmMap.ana_test3.b.pwm_hs_1 = 1;		// ChB, HS Pull-up
	tmMap.ana_test3.b.pwm_hs_2 = 1;		// ChC, HS Pull-up
	tmMap.ana_test3.b.pwm_ls_0 = 0;		// ChA, LS Pull-down
	tmMap.ana_test3.b.pwm_ls_1 = 0;		// ChB, LS Pull-down
	tmMap.ana_test3.b.pwm_ls_2 = 0;		// ChC, LS Pull-down
	tmMap.ana_test3.b.pwm_tm_en = 1;	// Enable Gate Control Test Mode
	serial.write(tmMap.ana_test3);
	serial.run();

	return SUCCESS;
}
int OUTX_FALL()
{
	//qtmuarm	(	QTMU_GP, "AUTO", 1, QTMU_EDGE, QTMU_POS );

	tmMap.ana_test3.b.pwm_hs_0 = 0;		// ChA, HS Pull-up
	tmMap.ana_test3.b.pwm_hs_1 = 0;		// ChB, HS Pull-up
	tmMap.ana_test3.b.pwm_hs_2 = 0;		// ChC, HS Pull-up
	tmMap.ana_test3.b.pwm_ls_0 = 1;		// ChA, LS Pull-down
	tmMap.ana_test3.b.pwm_ls_1 = 1;		// ChB, LS Pull-down
	tmMap.ana_test3.b.pwm_ls_2 = 1;		// ChC, LS Pull-down
	tmMap.ana_test3.b.pwm_tm_en = 1;	// Enable Gate Control Test Mode
	serial.write(tmMap.ana_test3);
	serial.run();

	return SUCCESS;
}
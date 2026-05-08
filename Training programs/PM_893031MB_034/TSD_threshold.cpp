#include	"includes.h"

// Test Function: TSD
ETS_PRGFLOW_FUNC TSD( int DSIndex, LPCTSTR TestLabel )
{
	mark(0);

	if (location == PROBETEST && probepass == POSTBAKE) 
	    return( msSiteStat( MS_ALL ) ); // Return w/status

	if (limits == FT_LIMITS && temperature == ROOM)		//ZB Reduced Room Pass
		return( msSiteStat( MS_ALL ) ); // Return w/status


    //////////////////////////////////////
    // Update test numbering information
    SetTestNumber( TestNmbr[DSIndex] );
    SetSubTestNumber( SubTestNmbr[DSIndex] );

	////if (temperature == COLD_N40 && !GetUserSwitch( CLD_CHARACTERIZE ) )
	////	return( msSiteStat( MS_ALL ) ); // Return w/status

 	int				best_trim_code[NUM_SITES],
					num_tsd_trims = 8,	//8 = num tsd trim setttings
					start_idx,
					stop_idx,
					site,
					tsd_trim_setting;

	double			trim_error[NUM_SITES] = {999, 999, 999, 999},
					calc_value[NUM_SITES][8],
					lsb[NUM_SITES],
					datasheet_vsat_spec = 5, //mA
					//deltaVBE12[NUM_SITES],
					//deltaVBE02[NUM_SITES],
					sim_error[NUM_SITES],
					delta_vdiode_stack,
					//delta_V_Rmux[NUM_SITES],
					//error[NUM_SITES][8],	//8 = num tsd trim setttings
					//Ic0_calibrated[NUM_SITES],
					//Ic1_calibrated[NUM_SITES],
					//Ic2_calibrated[NUM_SITES],
					ln_Ic1_Ic2_ratio,
					//RMux[NUM_SITES],
					//Rs[NUM_SITES],
					//Tamb_delVBE[NUM_SITES],
					//Tamb_SPD_est[NUM_SITES],
					Tamb_5uA_est[NUM_SITES],
					//Tamb_40uA_est[NUM_SITES],
					Tamb_for_TSD_calc[NUM_SITES],
					tsd_v_adj,
					TSD_hyst_V_best[NUM_SITES],
					TSD_falling_V_best[NUM_SITES],
					TSD_rising_V_best[NUM_SITES],
					TSD_tmp_fall_best[NUM_SITES],
					TSD_tmp_rise_best[NUM_SITES],
					TSD_tmp_hyst_best[NUM_SITES],
					TSD_hyst_V[NUM_SITES][8],//8 = num tsd trim setttings
					TSD_falling_V[NUM_SITES][8],//8 = num tsd trim setttings
					TSD_rising_V[NUM_SITES][8],//8 = num tsd trim setttings
					TSD_tmp_fall[NUM_SITES][8],//8 = num tsd trim setttings
					TSD_tmp_rise[NUM_SITES][8],//8 = num tsd trim setttings
					TSD_tmp_hyst[NUM_SITES][8],//8 = num tsd trim setttings
					search_val,					
					tj_conversion_factor = 0.003862,	// mV/C
					vbb;

	double const	Kelvin_to_centigrade = -273.15,
					n			=	1.009,				//emission coefficient for sg6.5 (provided by modeling group)
					q			=	1.6021766*(1E-19),	//charge on electron, Coloumbs
					k			=	1.38064852*(1E-23),	//Boltzmann's constant, m^2*kg/[s^2*K]units immemorable by the human mind
					int_40uA	=	1.435,		//from 893041.Review doc
					slope_40uA	=	-0.004,		// V/C from 893041.Review doc
					Vsim150_5uA =	0.339228,	//
					Vsim125_5uA =	0.4,	//
					Vsim25_5uA =	0.615,	//
					TSD_target	=	172,		//deg C
					//TSD_target	=	170,		//deg C
					Ic0			=	0.008,		//mA, 1.6x Ic1
					Ic1			=	0.005,		//mA, 8x Ic2
					Ic2			=	0.000625;	//mA

	RESULTS_STR		//Ical_678[2*NUM_SITES],
					//Ical_523[2*NUM_SITES],
					results[NUM_SITES],
					tsd_IBias[NUM_SITES],
					//v_double_i[NUM_SITES],
					//vsat[NUM_SITES],
					//VFF1_Ic0[NUM_SITES],
					VFF1_Ic1[NUM_SITES];
					//VFF1_Ic2[NUM_SITES];

	ACCUMULATOR_STR	//tsd_force[NUM_SITES],
					Accum[NUM_SITES];

	ln_Ic1_Ic2_ratio = log(Ic1/Ic2);

	mbits.set(	//FF2_APU_c,
				FF2_QMS_c,
				FF1_APU_c,
				PULLUP_APU_c,
				
				FG_SPU_c,
				PWM_DCHAN_c,
				FG_DCHAN_c,
				
				VBB1_APU_c,
				VCP_SPU_c,
				VBB2_SPU_LO_c,
				_SPUB_GND_c);
	cbitclose( 	FG_TO_PULLUP );
	lwait (2 MSEC);

 	vbb = VBB_MIN;
	vbbmpu	= false;
	
	mclkmode( MCLK_CH0, MCLK_CLOCK, DIVIDER_50KHZ_FROM_20MHZ_MASTER, 0.0 );

	apu12set( GP_PU_APU, APU12_FV, 3.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	apu12setcapload( GP_VBB_APU, APU12_FV, vbb, APU12_10V, APU12_100MA, 1, APU12_PIN_TO_VI );	
	sp100set ( GP_VCP_SPU, SP_FV, 3.8, SP_30V, SP_10MA );

	qmsset( GP_FF2_QMS, QMS_2V, QMS_400KHZ );

	if ( GetUserSwitch( GP1 ) )	//trim
	{
		FOR_EACH_SITE( site )
			payload[site] = eeprom_data[site].VBG_trim | eeprom_data[site].PLL_trim | eeprom_data[site].Ibias_trim;	//load defaults
		serial_write( SHADOW_ANALOG_TRIM, payload, 2 );
	}

	FOR_EACH_SITE( site )
		payload[site] = TEST_CNTRL_UNLOCK_CODE;
	serial_write( TEST_CNTRL_UNLOCK, payload, 2 );
	
	FOR_EACH_SITE( site )									
		payload[site] = TESTMODE_ENABLE;
	serial_write( TEST_CNTRL_1, payload, 2 );

	FOR_EACH_SITE( site )									
		payload[site] = MUXA_TSD;
	serial_write( TEST_MUX, payload, 2 );

	FOR_EACH_SITE( site )									
		payload[site] = MUXA_TSD | TSD_STACK_FF2;
	serial_write( TEST_MUX, payload, 2 );

	FOR_EACH_SITE( site )									
		payload[site] = TSD_DISABLE | 0x0C00;					//Turn off diode stack current, disable TSD from tripping
	serial_write( TEST_CNTRL_3, payload, 2 );

 

	////FOR_EACH_SITE( site )											
	////	payload[site] = MUXA_TSD;
	////serial_write( TEST_MUX, payload, 2 );
	
	apu12set( GP_FF1_APU, APU12_FI, 0.0, APU12_3p6V, APU12_10UA, APU12_PIN_TO_VI );
	lwait( 2 MSEC );

	apu12mv(GP_FF1_APU, 21, 10 );// TSD Diode stack voltage						
	groupgetresults( tsd_v, NUM_SITES );
	// TSD_VTSD
	msLogResultAll( DSIndex++, tsd_v );
	if fastBin()	return( msSiteStat( MS_ALL ) );

	//DSIndex++;
	//SetSubTestNumber( SubTestNmbr[DSIndex] );

	apu12set( GP_FF1_APU, APU12_FV, 0.00, APU12_3p6V, APU12_100UA, APU12_PIN_TO_VI );
	lwait( 1 MS );

	apu12mi(GP_FF1_APU, APU12_MI_1X, 21 , 10 );// TSD current source 
	groupgetresults( tsd_IBias, NUM_SITES );
	msScaleDataAll( 1E3, tsd_IBias, NUM_SITES );
	// TSD_ITSD
	msLogResultAll( DSIndex++, tsd_IBias );
	if fastBin()	return( msSiteStat( MS_ALL ) );					

	apu12set( GP_FF1_APU, APU12_OFF, 0.00, APU12_3p6V, APU12_100UA, APU12_PIN_TO_VI );

	//tsd_v_adj = 2 * Vt * ln( ITSD/(2*ITSD) )	--> constant. 2 for 2 diodes, Vt is the thermal voltage at a given temp, ITSD/(2*ITSD) is difference between two current levels
	//tsd_v_adj = 2 * kT/q * ln( 1/2 )			--> simplified equation, Vt=kT/q, ITSD cancels out leaving 1/2
	//											--> k = Botlzmann's Constant --> 1.38E-23
	//											--> T = Temperature in Kelvin
	//											--> q = Electron Charge --> 1.60E-19
	
	// compute the TMUX resistance
	// Based on the test temperature, determine the diode stack delta  	
	switch(temperature)
	{
		// 150C
		case HOT_150:
		delta_vdiode_stack			= 0.05077;	// [V], Change in TSD diode stack voltage (vtsd) when Ibias is doubled.
			tsd_v_adj				= 0.05077;	// Change in TSD diode stack voltage (vtsd) when Ibias is doubled.
			tj_conversion_factor	= 0.004;
		break;
		//125C
		case HOT_125:
		delta_vdiode_stack			= 0.05077;	// [V], Change in TSD diode stack voltage (vtsd) when Ibias is doubled.
			tsd_v_adj				= 0.05077;	// Change in TSD diode stack voltage (vtsd) when Ibias is doubled.
			tj_conversion_factor	= 0.004;
		break;
		// -40C			
		case COLD_N40:
			delta_vdiode_stack		= 0.027856;	// [V], Change in TSD diode stack voltage (vtsd) when Ibias is doubled.
			tsd_v_adj				= 0.027856;	// Change in TSD diode stack voltage (vtsd) when Ibias is doubled.
			tj_conversion_factor	= 0.004;	//previosly 0.003751;
		break;

		// 25C
		case ROOM:
			delta_vdiode_stack		= 0.036;	// [V], Change in TSD diode stack voltage (vtsd) when Ibias is doubled.
			tsd_v_adj				= 0.036;	// Change in TSD diode stack voltage (vtsd) when Ibias is doubled.
			tj_conversion_factor	= 0.004;	//previously 0.00371;
		break;

		default:
			tsd_v_adj				= 0.036;	// Change in TSD diode stack voltage (vtsd) when Ibias is doubled.
			tj_conversion_factor	= 0.004;	// previosly 0.002700;
		break;
	}
			

	DSIndex+=5;
	SetSubTestNumber( SubTestNmbr[DSIndex] );

	FOR_EACH_SITE( site )									
		payload[site] = TSDI_OFF | TSD_DISABLE | 0x0C00;					//Turn off diode stack current, disable TSD from tripping
	serial_write( TEST_CNTRL_3, payload, 2 );


	//force 5uA into stack, measure voltage
	apu12set (GP_FF1_APU, APU12_FI, Ic1, APU12_3p6V, APU12_100UA, APU12_PIN_TO_VI );
	//FOR_EACH_SITE(site)
	//		apu12set( TEST_APU_map[site], APU12_FI, Ic0_calibrated[site], APU12_3p6V, APU12_100UA, APU12_PIN_TO_VI);
	lwait (2 MSEC);
	qmsmv(GP_FF2_QMS, QMS_PREC, 210, 13 );
	groupgetresults(VFF1_Ic1, NUM_SITES);
	msLogResultAll( DSIndex++, VFF1_Ic1 );
	if fastBin()	return( msSiteStat( MS_ALL ) );

	apu12set (GP_FF1_APU, APU12_OFF, Ic0, APU12_3p6V, APU12_100UA, APU12_PIN_TO_VI );

	DSIndex+=2;
	SetSubTestNumber( SubTestNmbr[DSIndex] );



	FOR_EACH_SITE(site)
	{
		//deltaVBE12[site]  = (Vnflt_Ic1[site].value - Vnflt_Ic2[site].value);

		//deltaVBE02[site] = (VFF1_Ic0[site].value - Vnflt_Ic2[site].value);

		//Rs[site] = 1000*(deltaVBE12[site] - deltaVBE02[site]*(log(Ic1/Ic0)/log(Ic0/Ic2))) / (Ic1 - Ic0 - (Ic0 - Ic2)*(log(Ic1/Ic0)/log(Ic0/Ic2)));  //ohms

		//Tamb_delVBE[site] = (q/(2*n*k*ln_Ic1_Ic2_ratio))*(Vnflt_Ic1[site].value - Vnflt_Ic2[site].value) + Kelvin_to_centigrade; 
		
		//Tamb_SPD_est[site] = (-1*SPD_fimv[site] - 0.7925)/(-0.0017);
	
		if(temperature == HOT_150)
			Tamb_5uA_est[site] = 150 + (Vsim150_5uA - 0.5*VFF1_Ic1[site].value)/0.002;
		else if(temperature == HOT_125)
			Tamb_5uA_est[site] = 125 + (Vsim125_5uA - 0.5*VFF1_Ic1[site].value)/0.002;
		else if(temperature == ROOM)
			Tamb_5uA_est[site] = 25 + (Vsim25_5uA - 0.5*VFF1_Ic1[site].value)/0.002;
		else if(temperature == COLD_N40)
			//Tamb_5uA_est[site] = -40 + (Vsim25_5uA - 0.5*VFF1_Ic1[site].value)/0.002;
			Tamb_5uA_est[site] = -42 + (Vsim25_5uA - 0.5*VFF1_Ic1[site].value)/0.002;
		//Tamb_40uA_est[site] = (tsd_v[site].value - int_40uA)/(slope_40uA);	//from 893041 design 

		Tamb_for_TSD_calc[site] = Tamb_5uA_est[site];

		//msLogResult(site, DSIndex,		1000*deltaVBE12[site]	);	
		//msLogResult(site, DSIndex+1,	1000*deltaVBE02[site]	);
		//msLogResult(site, DSIndex+2,	Tamb_delVBE[site]		);
		//msLogResult(site, DSIndex+3,	Tamb_SPD_est[site]		);
		msLogResult(site, DSIndex+4,	Tamb_5uA_est[site]		);
		//msLogResult(site, DSIndex+5,	Tamb_40uA_est[site]		);
		//msLogResult(site, DSIndex+6,	Tamb_for_TSD_calc[site] );

	}
	if fastBin()	return( msSiteStat( MS_ALL ) );

	DSIndex+=7;	//index for above msLogs...
	SetSubTestNumber( SubTestNmbr[DSIndex] );	




	if ( GetUserSwitch( GP1 ) || GetUserSwitch( GP4 ))		//if trim is enabled
	{
		FOR_EACH_SITE( site )
			payload[site] = TEST_CNTRL_UNLOCK_CODE;
		serial_write( TEST_CNTRL_UNLOCK, payload, 2 );
		
		FOR_EACH_SITE( site )									
			payload[site] = TESTMODE_ENABLE;
		serial_write( TEST_CNTRL_1, payload, 2 );

		FOR_EACH_SITE( site )									
			payload[site] = MUXA_TSD | TSD_STACK_FF2;
		serial_write( TEST_MUX, payload, 2 );

		FOR_EACH_SITE( site )							//Connect DMUX to FG
			payload[site] = TSDI_OFF | 0x4400 | 0x0C00;
		serial_write( 0xA9, payload, 2 );

		FOR_EACH_SITE( site )							//bring out TSD signal to FF2
			payload[site] = (DMUX_TSD<<8) | DMUX_FF2;
		serial_write( TC_TM_DIGMUX, payload, 2 );


		for (tsd_trim_setting = 0; tsd_trim_setting < num_tsd_trims; tsd_trim_setting++ )
		{

			if(characterization || (tsd_trim_setting==0 ||tsd_trim_setting==1 || tsd_trim_setting==2 || tsd_trim_setting==4 ))
			{
				FOR_EACH_SITE( site )											
					payload[site] = tsd_trim_setting;
				serial_write( SHADOW_ANALOG_TRIM_3, payload, 2 );


				apu12set		( GP_FF1_APU, APU12_FVAWG, TSD_AWG_Data[0], APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
				//apu12adcmode	( GP_FF2_APU, APU12_MV, 1 );
				apu12awgselect	( GP_FF1_APU, TSD_AWG, 1, TSD_PTS, 0 );
				
				// Setup QMS to digitize output voltage
				qmsset	( GP_FF2_QMS, QMS_5V, QMS_400KHZ );

				//FOR_EACH_SITE( site )											
				//	payload[site] = eeprom_data[site].TSD_trim;
				//serial_write( SHADOW_TRIM_OCL_SLEW, payload, 2 );

				qmsadcmode	( GP_FF2_QMS, QMS_ADC16);
				//apu12adcmode( GP_FF2_APU , APU12_MV, 1 );

				sp100set( GP_SPU0, SP_FI, 0.0, SP_10V, SP_200UA );	
				sp100adcmode( GP_SPU0, SP_MV_1X, SP_MI_1X, 1 );
				dspmode( GP_SPU0, DSP_SP100, SP100_ON );


				// Connect the clock channel
				mclkchannel(  MCLK_CH0, "GROUP%d, GROUP%d, GROUP%d", GP_FF1_APU, GP_SPU0, GP_FF1_QMS);
				dssforcems	( DSS_ALL_ACTIVE_SITES,	"xxxx ZxZx" );	

				lwait( 1 MS );

				mclkstart		(MCLK_SGL,TSD_SEQ);
				mclkstop		();

				// Get the measured current
				//blockread		( GP_FF2_APU, TSD_PTS );
				//namearray		( TSD_I_CAPT , NAMEARRAY_APU12ADC, GP_FF2_APU, 1 );
				namearray		( TSD_RESP_CAPT, NAMEARRAY_SP100_VADC_DSP, GP_SPU0, 1 );		
				namearray		( TSD_AWG , NAMEARRAY_APU12AWG, GP_FF1_APU, 1 );
				namearray		( TSD_V_CAPT, NAMEARRAY_QMS_DSP, GP_FF2_QMS, 1 );

				if (which_plots[TsdPlots])
				{
					dsp_dsptohost( TSD_RESP_CAPT, TSD_RESP_CAPT, 1, TSD_PTS );

					plotoverlaytitles( "TSD Thresholds", "Time" );
					
					plotoverlay( TSD_AWG, ADD_OVERLAY );
					plotoverlay( TSD_RESP_CAPT, ADD_OVERLAY );
					plotoverlay( TSD_I_CAPT, SHOW_OVERLAY );
				}

				sp100set( GP_SPU0, SP_OFF, 0.0, SP_10V, SP_200UA );	
				// Disconnect the clocks
				mclkchannel(  MCLK_CHLOFF, "GROUP%d, GROUP%d, GROUP%d", GP_FF1_APU, GP_SPU0, GP_FF2_QMS);

				// Shut down the digitizer
				apu12adcmode( GP_FF1_APU , APU12_OFF, 1 );
				qmsadcmode	( GP_FF2_QMS, QMS_ADC_OFF);
				dspmode( GP_SPU0, DSP_SP100, SP100_OFF );

				////start_idx=1;
				////stop_idx=TSD_PTS/2;
				
				start_idx=TSD_PTS/2;
				stop_idx=TSD_PTS;

				search_val=2.9;
				dspwhereat( TSD_RESP_CAPT, start_idx, stop_idx, search_val );
				groupgetresults( results, NUM_SITES);

				FOR_EACH_SITE( site )
				{

					// Falling voltage trip point - check for valid results first
					if (results[site].value < (TSD_PTS/2+6) || results[site].value > TSD_PTS )
					{
						Accum[site].start = 1;
						Accum[site].stop = 1;
					}
					else
					{
						Accum[site].start = (int)results[site].value;
						Accum[site].stop = (int)results[site].value;
					}
				}

				groupsetaccumulator	(Accum, NUM_SITES);
				dspaverage(TSD_V_CAPT, USE_ACCUM, USE_ACCUM);
				groupgetresults		(results, NUM_SITES);
				//msLogResultAll( DSIndex++, results );

				FOR_EACH_SITE( site )
				{
					TSD_falling_V[site][tsd_trim_setting] = results[site].value;
					//msLogResult( site, DSIndex, TSD_falling_V[site][tsd_trim_setting]);
				}

				start_idx=1;
				stop_idx=TSD_PTS/2;

				search_val=2.9; 
				dspwhereat( TSD_RESP_CAPT , start_idx, stop_idx, search_val );
				groupgetresults( results, NUM_SITES );
					
				FOR_EACH_SITE( site )
				{

					// Rising voltage trip point - check for valid results first
					if ( results[site].value<6 || results[site].value>TSD_PTS/2 )
					{
						Accum[site].start = TSD_PTS;
						Accum[site].stop = TSD_PTS;
					}
					else
					{
						Accum[site].start = (int)results[site].value;
						Accum[site].stop = (int)results[site].value;
					}
				}

				groupsetaccumulator	(Accum, NUM_SITES);
				dspaverage(TSD_V_CAPT, USE_ACCUM, USE_ACCUM);
				groupgetresults		(results, NUM_SITES);
				//msLogResultAll( DSIndex++, results );

				FOR_EACH_SITE( site )
				{
					TSD_rising_V[site][tsd_trim_setting] = results[site].value;
					//msLogResult( site, DSIndex, TSD_rising_V[site][tsd_trim_setting]);
					
					TSD_hyst_V[site][tsd_trim_setting] = (TSD_rising_V[site][tsd_trim_setting] - TSD_falling_V[site][tsd_trim_setting]);
					//msLogResult( site, DSIndex+1, TSD_hyst_V[site][tsd_trim_setting]);
				}
				////DSIndex+=2;
				////SetSubTestNumber( SubTestNmbr[DSIndex] );
				////if fastBin()	return( msSiteStat( MS_ALL ) );

			}

		}

		FOR_EACH_SITE(site)
		{
			msLogResult	(site, DSIndex, TSD_rising_V[site][0]);
			msLogResult	(site, DSIndex+1, TSD_rising_V[site][1]);
			msLogResult	(site, DSIndex+2, TSD_rising_V[site][2]);
			msLogResult	(site, DSIndex+3, TSD_rising_V[site][4]);
		}
		DSIndex+=4;
		SetSubTestNumber( SubTestNmbr[DSIndex] );
		if fastBin()	return( msSiteStat( MS_ALL ) );


		for (tsd_trim_setting = 0; tsd_trim_setting < num_tsd_trims; tsd_trim_setting++ )
		{
			FOR_EACH_SITE(site)
			{
				if(!characterization)
				{
					//log TSD falling value
					switch( tsd_trim_setting )
					{		
						case 0:							  
							calc_value[site][tsd_trim_setting] =  TSD_falling_V[site][0];							// pretrim
							break;
						case 1:							  
							calc_value[site][tsd_trim_setting] =  TSD_falling_V[site][1];							// LSB
							break;
						case 2:							  
							calc_value[site][tsd_trim_setting] = TSD_falling_V[site][2];							// 2SB
							break;
						case 3:
							calc_value[site][tsd_trim_setting] =  TSD_falling_V[site][0] 
																+ TSD_falling_V[site][2]-TSD_falling_V[site][0]		// 2SB 
																+ TSD_falling_V[site][1]-TSD_falling_V[site][0];	// LSB
							break;
						case 4:							  
							calc_value[site][tsd_trim_setting] =  TSD_falling_V[site][4];							// 3SB
							break;
						case 5:
							calc_value[site][tsd_trim_setting] =  TSD_falling_V[site][4]							// 3SB
																+ TSD_falling_V[site][1]-TSD_falling_V[site][0];	// LSB
							break;
						case 6:
							calc_value[site][tsd_trim_setting] =  TSD_falling_V[site][4]							// 3SB
																+ TSD_falling_V[site][2]-TSD_falling_V[site][0];	// 2SB
							break;
						case 7:
							calc_value[site][tsd_trim_setting] =  TSD_falling_V[site][4]							// 3SB
																+ TSD_falling_V[site][2]-TSD_falling_V[site][0]		// 2SB
																+ TSD_falling_V[site][1]-TSD_falling_V[site][0];	// LSB
							break;

					}
					TSD_falling_V[site][tsd_trim_setting]=calc_value[site][tsd_trim_setting];

					//log TSD rising value
					switch( tsd_trim_setting )
					{		
						case 0:							  
							calc_value[site][tsd_trim_setting] =  TSD_rising_V[site][0];							// pretrim
							break;
						case 1:							  
							calc_value[site][tsd_trim_setting] =  TSD_rising_V[site][1];							// LSB
							break;
						case 2:							  
							calc_value[site][tsd_trim_setting] = TSD_rising_V[site][2];								// 2SB
							break;
						case 3:
							calc_value[site][tsd_trim_setting] =  TSD_rising_V[site][0] 
																+ TSD_rising_V[site][2]-TSD_rising_V[site][0]		// 2SB 
																+ TSD_rising_V[site][1]-TSD_rising_V[site][0];		// LSB
							break;
						case 4:							  
							calc_value[site][tsd_trim_setting] =  TSD_rising_V[site][4];							// 3SB
							break;
						case 5:
							calc_value[site][tsd_trim_setting] =  TSD_rising_V[site][4]								// 3SB
																+ TSD_rising_V[site][1]-TSD_rising_V[site][0];		// LSB
							break;
						case 6:
							calc_value[site][tsd_trim_setting] =  TSD_rising_V[site][4]								// 3SB
																+ TSD_rising_V[site][2]-TSD_rising_V[site][0];		// 2SB
							break;
						case 7:
							calc_value[site][tsd_trim_setting] =  TSD_rising_V[site][4]								// 3SB
																+ TSD_rising_V[site][2]-TSD_rising_V[site][0]		// 2SB
																+ TSD_rising_V[site][1]-TSD_rising_V[site][0];		// LSB
							break;

					}
					TSD_rising_V[site][tsd_trim_setting]=calc_value[site][tsd_trim_setting];

					//log TSD hysteresis value
					switch( tsd_trim_setting )
					{		
						case 0:							  
							calc_value[site][tsd_trim_setting] =  TSD_hyst_V[site][0];							// pretrim
							break;
						case 1:							  
							calc_value[site][tsd_trim_setting] =  TSD_hyst_V[site][1];							// LSB
							break;
						case 2:							  
							calc_value[site][tsd_trim_setting] = TSD_hyst_V[site][2];							// 2SB
							break;
						case 3:
							calc_value[site][tsd_trim_setting] =  TSD_hyst_V[site][0] 
																+ TSD_hyst_V[site][2]-TSD_hyst_V[site][0]		// 2SB 
																+ TSD_hyst_V[site][1]-TSD_hyst_V[site][0];		// LSB
							break;
						case 4:							  
							calc_value[site][tsd_trim_setting] =  TSD_hyst_V[site][4];							// 3SB
							break;
						case 5:
							calc_value[site][tsd_trim_setting] =  TSD_hyst_V[site][4]							// 3SB
																+ TSD_hyst_V[site][1]-TSD_hyst_V[site][0];		// LSB
							break;
						case 6:
							calc_value[site][tsd_trim_setting] =  TSD_hyst_V[site][4]							// 3SB
																+ TSD_hyst_V[site][2]-TSD_hyst_V[site][0];		// 2SB
							break;
						case 7:
							calc_value[site][tsd_trim_setting] =  TSD_hyst_V[site][4]							// 3SB
																+ TSD_hyst_V[site][2]-TSD_hyst_V[site][0]		// 2SB
																+ TSD_hyst_V[site][1]-TSD_hyst_V[site][0];		// LSB
							break;

					}
					TSD_hyst_V[site][tsd_trim_setting]=calc_value[site][tsd_trim_setting];

				}
				msLogResult( site, DSIndex, TSD_falling_V[site][tsd_trim_setting]);
				msLogResult( site, DSIndex+1, TSD_rising_V[site][tsd_trim_setting]);
				msLogResult( site, DSIndex+2, TSD_hyst_V[site][tsd_trim_setting]);

			}
			DSIndex+=3;
			SetSubTestNumber( SubTestNmbr[DSIndex] );
		}
		if fastBin()	return( msSiteStat( MS_ALL ) );


		FOR_EACH_SITE(site)
		{
			for (tsd_trim_setting = 0; tsd_trim_setting < num_tsd_trims; tsd_trim_setting++ )
			{
				TSD_tmp_fall[site][tsd_trim_setting] = (tsd_v[site].value - TSD_rising_V[site][tsd_trim_setting] )/tj_conversion_factor + Tamb_for_TSD_calc[site]/*Tamb_SPD_est[site]*/ ;	// until correlation
				msLogResult	( site, DSIndex+tsd_trim_setting, TSD_tmp_fall[site][tsd_trim_setting]);
			}
			for (tsd_trim_setting = 0; tsd_trim_setting < num_tsd_trims; tsd_trim_setting++ )
			{
				TSD_tmp_rise[site][tsd_trim_setting] = (tsd_v[site].value - TSD_falling_V[site][tsd_trim_setting] )/tj_conversion_factor + Tamb_for_TSD_calc[site]/*Tamb_SPD_est[site]*/ ;	// until correlation
				msLogResult( site, DSIndex+num_tsd_trims+tsd_trim_setting, TSD_tmp_rise[site][tsd_trim_setting] );
			}
			for (tsd_trim_setting = 0; tsd_trim_setting < num_tsd_trims; tsd_trim_setting++ )
			{
				TSD_tmp_hyst[site][tsd_trim_setting] = TSD_tmp_rise[site][tsd_trim_setting] - TSD_tmp_fall[site][tsd_trim_setting];
				msLogResult( site, DSIndex+2*num_tsd_trims+tsd_trim_setting, TSD_tmp_hyst[site][tsd_trim_setting] );
			}
		}
		DSIndex+=24;
		SetSubTestNumber( SubTestNmbr[DSIndex] );
		if fastBin()	return( msSiteStat( MS_ALL ) );



		FOR_EACH_SITE(site)
		{

			trim_error[site] = fabs(TSD_tmp_rise[site][0] - TSD_target);	// initialize error
			best_trim_code[site] = 0;											// initialize trim choice
			//pre-trim error
			msLogResult(site, DSIndex, trim_error[site] );

			for (tsd_trim_setting = 1; tsd_trim_setting < num_tsd_trims; tsd_trim_setting++ )
			{

				sim_error[site] = (TSD_tmp_rise[site][tsd_trim_setting] - TSD_target);	
				msLogResult( site, DSIndex+tsd_trim_setting, sim_error[site] );

				if(fabs(sim_error[site]) < fabs(trim_error[site]))	// better trim result
				{
					trim_error[site] = fabs(sim_error[site]); //abs(error[site][tsd_trim_setting]);
					best_trim_code[site] = tsd_trim_setting;
				}


				if(tsd_trim_setting == 7)
				{
					msLogResult(site, DSIndex+tsd_trim_setting+1, best_trim_code[site]);
					eeprom_data[site].TSD_trim	= best_trim_code[site];
					eeprom_data[site].TSD_code	= best_trim_code[site];
				}
				if(fastBin()) return( msSiteStat( MS_ALL ) );

			}
		}
		DSIndex+=9;
		SetSubTestNumber( SubTestNmbr[DSIndex] );
		if fastBin()	return( msSiteStat( MS_ALL ) );

		FOR_EACH_SITE( site )
		{
			lsb[site] = TSD_tmp_rise[site][1]-TSD_tmp_rise[site][0];
			msLogResult( site, DSIndex, lsb[site]);
			msLogResult( site, DSIndex+1, (TSD_tmp_rise[site][3]-TSD_tmp_rise[site][4]));
			msLogResult( site, DSIndex+2, TSD_target);
		}
		DSIndex+=3;
		SetSubTestNumber(SubTestNmbr[DSIndex]);

		/////////////////////////
		//Simulate best trim code
		/////////////////////////

		FOR_EACH_SITE( site )											
			payload[site] = best_trim_code[site];
		serial_write( SHADOW_ANALOG_TRIM_3, payload, 2 );

	}
	else //if(limits == FT_LIMITS)	//FT only	//non-trim prgm flow : CI or not hot
	{
		DSIndex+=64;	//skip over trim logs
		SetSubTestNumber( SubTestNmbr[DSIndex] );
	}


		////apu12setcapload( GP_VBB_APU, APU12_FV, 1.0, APU12_10V, APU12_100MA, 1, APU12_PIN_TO_VI );	
		////lwait (8 MSEC);
		////apu12setcapload( GP_VBB_APU, APU12_FV, vbb, APU12_10V, APU12_100MA, 1, APU12_PIN_TO_VI );	
		////apu12set( GP_PU_APU, APU12_FV, 3.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );



		FOR_EACH_SITE( site )
			payload[site] = TEST_CNTRL_UNLOCK_CODE;
		serial_write( TEST_CNTRL_UNLOCK, payload, 2 );
		
		FOR_EACH_SITE( site )									
			payload[site] = TESTMODE_ENABLE;
		serial_write( TEST_CNTRL_1, payload, 2 );

		FOR_EACH_SITE( site )									
			payload[site] = MUXA_TSD | TSD_STACK_FF2;
		serial_write( TEST_MUX, payload, 2 );

		FOR_EACH_SITE( site )							//Connect DMUX to FG
			payload[site] = TSDI_OFF | 0x4400 | 0x0C00;
		serial_write( 0xA9, payload, 2 );

		FOR_EACH_SITE( site )							//bring out TSD signal to FF2
			payload[site] = (DMUX_TSD<<8) | DMUX_FF2;
		serial_write( TC_TM_DIGMUX, payload, 2 );


		apu12set		( GP_FF1_APU, APU12_FVAWG, TSD_AWG_Data[0], APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
		//apu12adcmode	( GP_FF2_APU, APU12_MV, 1 );
		apu12awgselect	( GP_FF1_APU, TSD_AWG, 1, TSD_PTS, 0 );
		
		// Setup QMS to digitize output voltage
		qmsset	( GP_FF2_QMS, QMS_5V, QMS_400KHZ );

		//FOR_EACH_SITE( site )											
		//	payload[site] = eeprom_data[site].TSD_trim;
		//serial_write( SHADOW_TRIM_OCL_SLEW, payload, 2 );

		qmsadcmode	( GP_FF2_QMS, QMS_ADC16);
		//apu12adcmode( GP_FF2_APU , APU12_MV, 1 );

		sp100set( GP_SPU0, SP_FI, 0.0, SP_10V, SP_200UA );	
		sp100adcmode( GP_SPU0, SP_MV_1X, SP_MI_1X, 1 );
		dspmode( GP_SPU0, DSP_SP100, SP100_ON );


		// Connect the clock channel
		mclkchannel(  MCLK_CH0, "GROUP%d, GROUP%d, GROUP%d", GP_FF1_APU, GP_SPU0, GP_FF1_QMS);
		dssforcems	( DSS_ALL_ACTIVE_SITES,	"xxxx ZxZx" );	

		lwait( 1 MS );

		mclkstart		(MCLK_SGL,TSD_SEQ);
		mclkstop		();

		// Get the measured current
		//blockread		( GP_FF2_APU, TSD_PTS );
		//namearray		( TSD_I_CAPT , NAMEARRAY_APU12ADC, GP_FF2_APU, 1 );
		namearray		( TSD_RESP_CAPT, NAMEARRAY_SP100_VADC_DSP, GP_SPU0, 1 );		
		namearray		( TSD_AWG , NAMEARRAY_APU12AWG, GP_FF1_APU, 1 );
		namearray		( TSD_V_CAPT, NAMEARRAY_QMS_DSP, GP_FF2_QMS, 1 );

		if (which_plots[TsdPlots])
		{
			dsp_dsptohost( TSD_RESP_CAPT, TSD_RESP_CAPT, 1, TSD_PTS );

			plotoverlaytitles( "TSD Thresholds", "Time" );
			
			plotoverlay( TSD_AWG, ADD_OVERLAY );
			plotoverlay( TSD_RESP_CAPT, ADD_OVERLAY );
			plotoverlay( TSD_I_CAPT, SHOW_OVERLAY );
		}

		sp100set( GP_SPU0, SP_OFF, 0.0, SP_10V, SP_200UA );	
		// Disconnect the clocks
		mclkchannel(  MCLK_CHLOFF, "GROUP%d, GROUP%d, GROUP%d", GP_FF1_APU, GP_SPU0, GP_FF2_QMS);

		// Shut down the digitizer
		apu12adcmode( GP_FF1_APU , APU12_OFF, 1 );
		qmsadcmode	( GP_FF2_QMS, QMS_ADC_OFF);
		dspmode( GP_SPU0, DSP_SP100, SP100_OFF );

		////start_idx=1;
		////stop_idx=TSD_PTS/2;
		
		start_idx=TSD_PTS/2;
		stop_idx=TSD_PTS;

		search_val=2.9;
		dspwhereat( TSD_RESP_CAPT, start_idx, stop_idx, search_val );
		groupgetresults( results, NUM_SITES);

		FOR_EACH_SITE( site )
		{

			// Falling voltage trip point - check for valid results first
			if (results[site].value < (TSD_PTS/2+6) || results[site].value > TSD_PTS )
			{
				Accum[site].start = 1;
				Accum[site].stop = 1;
			}
			else
			{
				Accum[site].start = (int)results[site].value;
				Accum[site].stop = (int)results[site].value;
			}
		}

		groupsetaccumulator	(Accum, NUM_SITES);
		dspaverage(TSD_V_CAPT, USE_ACCUM, USE_ACCUM);
		groupgetresults		(results, NUM_SITES);
		//msLogResultAll( DSIndex++, results );

		FOR_EACH_SITE( site )
		{
			TSD_falling_V_best[site] = results[site].value;
			msLogResult( site, DSIndex, TSD_falling_V_best[site]);
		}
		DSIndex++;
		SetSubTestNumber( SubTestNmbr[DSIndex] );
		if fastBin()	return( msSiteStat( MS_ALL ) );

		// Find the rising voltage threshold
		////start_idx=TSD_PTS/2;
		////stop_idx=TSD_PTS;

		start_idx=1;
		stop_idx=TSD_PTS/2;

		search_val=2.9; 
		dspwhereat( TSD_RESP_CAPT , start_idx, stop_idx, search_val );
		groupgetresults( results, NUM_SITES );
			
		FOR_EACH_SITE( site )
		{

			// Rising voltage trip point - check for valid results first
			if ( results[site].value<6 || results[site].value>TSD_PTS/2 )
			{
				Accum[site].start = TSD_PTS;
				Accum[site].stop = TSD_PTS;
			}
			else
			{
				Accum[site].start = (int)results[site].value;
				Accum[site].stop = (int)results[site].value;
			}
		}

		groupsetaccumulator	(Accum, NUM_SITES);
		dspaverage(TSD_V_CAPT, USE_ACCUM, USE_ACCUM);
		groupgetresults		(results, NUM_SITES);
		//msLogResultAll( DSIndex++, results );

		FOR_EACH_SITE( site )
		{
			TSD_rising_V_best[site] = results[site].value;
			msLogResult( site, DSIndex, TSD_rising_V_best[site]);
		}
		DSIndex++;
		SetSubTestNumber( SubTestNmbr[DSIndex] );
		if fastBin()	return( msSiteStat( MS_ALL ) );


		FOR_EACH_SITE(site)
		{
			// Initialize the structure
			TSD_hyst_V_best[site] = (TSD_rising_V_best[site] - TSD_falling_V_best[site]);
			// TSD_hysteresis_V
			msLogResult( site, DSIndex, TSD_hyst_V_best[site]);
		}
		DSIndex++;
		SetSubTestNumber( SubTestNmbr[DSIndex] );
		if fastBin()	return( msSiteStat( MS_ALL ) );


		if(temperature!=COLD_N40)
		{

			FOR_EACH_SITE(site)
			{
				TSD_tmp_fall_best[site] = (tsd_v[site].value - TSD_rising_V_best[site] )/tj_conversion_factor + Tamb_for_TSD_calc[site]/*Tamb_SPD_est[site]*/ ;	// until correlation
				msLogResult	( site, DSIndex, TSD_tmp_fall_best[site]);
			}
			DSIndex++;
			SetSubTestNumber( SubTestNmbr[DSIndex] );
			if fastBin()	return( msSiteStat( MS_ALL ) );

			FOR_EACH_SITE(site)
			{
				TSD_tmp_rise_best[site] = (tsd_v[site].value - TSD_falling_V_best[site])/tj_conversion_factor + Tamb_for_TSD_calc[site]/*Tamb_SPD_est[site]*/ ;	// until correlation
				msLogResult( site, DSIndex, TSD_tmp_rise_best[site] );
			}
			DSIndex++;
			SetSubTestNumber( SubTestNmbr[DSIndex] );

			if (location != PROBETEST ) 
			{
				//log measured vs target error %
				FOR_EACH_SITE( site )
				{
					trim_error[site] = (TSD_tmp_rise_best[site] - TSD_target);	// /TSD_target*100;
					msLogResult(site, DSIndex, trim_error[site] );
				}
			}
			DSIndex++;
			SetSubTestNumber( SubTestNmbr[DSIndex] );

			if fastBin()	return( msSiteStat( MS_ALL ) );


			FOR_EACH_SITE(site)
			{
				TSD_tmp_hyst_best[site] = TSD_tmp_rise_best[site] - TSD_tmp_fall_best[site];
				msLogResult( site, DSIndex, TSD_tmp_hyst_best[site]);
			}
			DSIndex++;
			SetSubTestNumber( SubTestNmbr[DSIndex] );
			if fastBin()	return( msSiteStat( MS_ALL ) );

		}
		else
		{
			DSIndex+=3;
			SetSubTestNumber( SubTestNmbr[DSIndex] );
		}


	//////assert fault
	////apu12set( GP_FF1_APU, APU12_FV, TSD_AWG_Data[TSD_AWG_Regions.ptr[1].start], APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
	//////force 5mA on NFLT pullup
	////apu12set( GP_PU_APU, APU12_FI, datasheet_vsat_spec, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );		
	//// 
	////qmsmv( GP_FF2_QMS, QMS_PREC, 40, 13.0 );
	////groupgetresults(vsat, NUM_SITES);
	////msLogResultAll(DSIndex++, vsat, NUM_SITES);
	////if fastBin()	return( msSiteStat( MS_ALL ) );

	DSIndex++;
	SetSubTestNumber( SubTestNmbr[DSIndex] );


	///////////
	// CLEAN UP
	///////////

	/////////////////////////////////////////////////////////////////////////////
	//////Check Ibb at various points on code, investigating bench latch-up issue
	/////////////////////////////////////////////////////////////////////////////
	////if (GetUserSwitch( IBB_CHECK_GP5 ))
	////{
	////	apu12mi(GP_VBB_APU, APU12_MI_1X, 200, 13.0 );
	////	groupgetresults( ibb_ck, NUM_SITES);
	////
	////	msLogResultAll(DSIndex++, ibb_ck);
	////}
	////////////////////////////////////////////////////////////////////////////

	qmsset			( GP_FF2_QMS, QMS_OFF, QMS_400KHZ );
	qmsadcmode		( GP_FF2_QMS, QMS_ADC_OFF);

	apu12set( GP_PU_APU, APU12_OFF, 0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );	

	apu12setcapload( GP_VBB_APU, APU12_FV, 0.0, APU12_10V, APU12_100MA, 3, APU12_PIN_TO_VI );
	apu12set( GP_FF1_APU, APU12_OFF, TSD_AWG_Data[0], APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );

	/////////////////////////////////////////////////////////////////////////	
	//									 _________D7_CTAP
	//									| ________D6_VCP
	//									|| _______D5_RD		
	//									|||	______D4_CP2
	//									||||  ____D3_FG		
	//									|||| | ___D2_OUTC	
	//									|||| || __D1_SPD			
	//					 				|||| ||| _D0_OUTB				
	//					 				|||| ||||
	dssforce	( DRV0_15,   "xxxx xx-x xxxx xx-x" );		
	dssforce	( DRV16_31,  "xxxx xx-x xxxx xx-x" );		

	apu12set( GP_VBB_APU, APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	sp100set ( GP_VCP_SPU, SP_OFF, 0, SP_30V, SP_10MA );
	mclkmode( MCLK_CH0, MCLK_CLOCK, DIVIDER_100KHZ_FROM_20MHZ_MASTER, 0.0 );

	mbits.set(	FF1_QMS_o, 
				FF2_QMS_o, 
				FF1_APU_o,
				FF2_APU_o,
				PULLUP_APU_o,

				PWM_DCHAN_o,
				FG_DCHAN_o,

				VBB1_APU_o,
				VCP_SPU_o,
				FG_SPU_o,
				VBB2_SPU_LO_o,
				_SPUB_GND_o);
	
	cbitopen( FG_TO_PULLUP, FF2_TO_PULLUP );						
	lwait ( 2 MSEC );

	qmsset( GP_TEST_QMS, QMS_OFF, QMS_10KHZ );

	tsd_test_time = ltime(0);

    return( msSiteStat( MS_ALL ) ); // Return w/status
	////////////////////
	// MBIT State
	//
	//	SPD - DCHAN
	//	FG - DCHAN
	//	VREF - open
	//	OUTA - open
	//	OUTB - open
	//	OUTC - open
	//  VBB - APU, SPU_L
	//	CTAP - open
	//	RD - open
	//  VCP - SPU
	/////////////////////

} // END_ETS_PRGFLOW_FUNC

#include	"includes.h"

// Test Function: Vbb_comps
ETS_PRGFLOW_FUNC Vbb_comps( int DSIndex, LPCTSTR TestLabel )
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
////		return( msSiteStat( MS_ALL ) ); // Return w/status

	const int ramp_down	= 0;
	const int ramp_up	= 1;
	const int OutA = 0;
	const int OutB = 1;
	const int OutC = 2;
	const int num_vbb_lvls  = 2;

    double	body_diodeV[NUM_SITES][2][NUM_OUTPUTS][2];		//num sites x vbb_levels x outputs x HS/LS

	char	awg_name[20];
			//output_id[35];


	int		awg_size,
			site,
			i,
			cnt_vbb_lvls,
			//vbb_level,
			ramp_type,
			output_counter,
			//hyst_counter,
			//steady_apu1,
			//steady_apu2,
			valid_index[NUM_SITES] = {1,1,1,1},
			v_range[2] = {SP_10V, SP_100V}; //num vbb levels

	//double		vbbcomp_delay_rising, vbbcomp_delay_falling;

	double awg_start_point[2][2] =	//vbb level x ramp_type

		{	{ VBB_5P5V_10PCT_AWG_Data[0],	VBB_5P5V_90PCT_AWG_Data[0]},
			{ VBB_40V_10PCT_AWG_Data[0],	VBB_40V_90PCT_AWG_Data[0]}
		};
			

	double	//awg_trip_results[2][NUM_MOTOR_TERMINALS][2][NUM_SITES], */
			vbb;
	
	double	period = (1/800E3)*1E9,
			edge1 = 0.5*period,
			edge2 = period;	//doesn't matter for NR format
	
	ACCUMULATOR_STR	Accum[NUM_SITES];

	RESULTS_STR	results[NUM_SITES],
				index[NUM_SITES];	

																				
	vbbmpu	= true;

	/////////////////////////////////////////////////////////////////////////		
	// VBB Comp Thresholds
	/////////////////////////////////////////////////////////////////////////	

	alarmset (  ALARM_CLAMP, OFF );		
	alarmset (  ALARM_OVERRANGE, OFF );

	mbits.set(	VBB1_MPU_c,
				
				PWM_DCHAN_c,
				FG_DCHAN_c,

				OUTA_SPU_c,
				//VBB1_SPU_LO_c,
				//_SPUA_GND_c,


				VCP_SPU_c,
				VBB2_SPU_LO_c,
				_SPUB_GND_c,

				PULLUP_APU_c,
				FF1_QMS_c
										
				//OUTA_APU_c,
				//OUTB_APU_c,
				//OUTC_APU_c
				);	// spu0 l (cbit 8 open defaults to SA)	

	cbitclose ( FF1_TO_PULLUP );
	lwait ( 2 MSEC );

	vbb = VBB_MIN;			
		
	mpuset ( GP_VBB_MPU, MPU_FV_LO_CHAN, MPU_120V_40MA, 0, 0.020, -0.002 );  // to prevent overshoot
	lwait (1 MSEC);
	mpuset ( GP_VBB_MPU, MPU_FV_LO_CHAN, MPU_120V_40MA, vbb, 0.020, -0.002 );
	lwait (4 MSEC);

	apu12set( GP_PU_APU, APU12_FV, FF1_PU_V, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );		
	lwait (1 MSEC);

	if ( GetUserSwitch( GP1 ) )		//if trim is enabled
	{
		FOR_EACH_SITE( site )
			payload[site] = eeprom_data[site].VBG_trim | eeprom_data[site].PLL_trim | eeprom_data[site].Ibias_trim;	//load defaults
		serial_write( SHADOW_ANALOG_TRIM, payload, 2 );
	}

	FOR_EACH_SITE( site )
		payload[site] = TEST_CNTRL_UNLOCK_CODE;
	serial_write( TEST_CNTRL_UNLOCK, payload, 2 );

	FOR_EACH_SITE( site )
		payload[site] = TESTMODE_ENABLE | DISABLE_LOCK;
	serial_write(  TEST_CNTRL_1, payload, 2 );

	FOR_EACH_SITE( site )
		payload[site] = TESTMODE_ENABLE | DISABLE_LOCK | TC_HYST_EN | TC_BEMF_TEST | MUXA_BEMF_Z_A_FALLING;
	serial_write( TEST_CNTRL_1, payload, 2 );

	FOR_EACH_SITE( site )
		payload[site] = MUXA_VBB_COMP;		
	serial_write( TC_TM_DIGMUX, payload, 2 );

	//vcp
	FOR_EACH_SITE ( site )
	{
		Vcp_forced_Vbb4[site]=7;
		Vcp_forced_Vbb12[site]=7;
		sp100set ( SPU_B_map[site], SP_FV, Vcp_forced_Vbb4[site], SP_30V, SP_10MA );
	}
	lwait (4 MSEC);

	sp100adcmode( GP_OUT_SPU, SP_MV_1X, SP_MI_OFF, 1 );
	dspmode( GP_OUT_SPU, DSP_SP100, SP100_ON );
	qmsset( GP_FF1_QMS, QMS_5V, QMS_400KHZ );									
	qmsadcmode( GP_FF1_QMS, QMS_ADC12 );
	mclkmode(MCLK_CH0,MCLK_CLOCK,200,0); //clock to 100khz

	for (cnt_vbb_lvls = 0; cnt_vbb_lvls < num_vbb_lvls; cnt_vbb_lvls++)
	{
		for (output_counter = 0;  output_counter < NUM_MOTOR_TERMINALS; output_counter++)
		{
				//remove OUTB 5.5V measurement and OUTA,C 40V measurements
				if((!(output_counter ==1  && cnt_vbb_lvls == 0)) && (!(output_counter == 0 && cnt_vbb_lvls == 1)) && (!(output_counter == 2 && cnt_vbb_lvls == 1)))
				{
					if(output_counter==0)
					{
						mbits.set(	
									OUTA_SPU_c,
									OUTB_SPU_o,
									OUTC_SPU_o
									);	
					}
					else if(output_counter==1)
					{
						mbits.set(	
									OUTA_SPU_o,
									OUTB_SPU_c,
									OUTC_SPU_o
									);	
					}
					else if(output_counter==2)
					{
						mbits.set(	
									OUTA_SPU_o,
									OUTB_SPU_o,
									OUTC_SPU_c
									);	
					}
					lwait ( 2 MSEC );

					//10% VBB
					FOR_EACH_SITE( site )
					{
						if(output_counter==0)
							payload[site] = TESTMODE_ENABLE | TC_BEMF_TEST | MUXA_BEMF_Z_A_FALLING;
						else if(output_counter==1)
							payload[site] = TESTMODE_ENABLE | TC_BEMF_TEST | MUXA_BEMF_Z_B_FALLING;
						else if(output_counter==2)
							payload[site] = TESTMODE_ENABLE | TC_BEMF_TEST | MUXA_BEMF_Z_C_FALLING;
					}
							
					serial_write( TEST_CNTRL_1, payload, 2 );

					FOR_EACH_SITE( site )
						payload[site] = MUXA_VBB_COMP;
					serial_write( TC_TM_DIGMUX, payload, 2 );


					ramp_type=0;	//10%

					if(cnt_vbb_lvls==1)
					{
						strcpy(awg_name,"VBB 40V 10PCT AWG" );
						awg_size = sizeof(VBB_40V_10PCT_AWG_Data)/sizeof(double);
					}
					else
					{
						strcpy(awg_name,"VBB 5P5V 10PCT AWG" );
						awg_size = sizeof(VBB_5P5V_10PCT_AWG_Data)/sizeof(double);
					}

					mclkchannel( MCLK_CH0, "GROUP%d, GROUP%d", GP_FF1_QMS, GP_OUT_SPU  );

					sp100awgselect( GP_OUT_SPU, awg_name );
					sp100set( GP_OUT_SPU, SP_FVAWG, awg_start_point[cnt_vbb_lvls][0], v_range[0], SP_2MA );
					lwait ( 500 ); 

					mclkstart( MCLK_SGL, VBB_COMP_SEQ);
					mclkstop();

					mclkchannel( MCLK_CHLOFF, "GROUP%d, GROUP%d", GP_FF1_QMS, GP_OUT_SPU  );

					namearray ( VBB_COMP_CAPT, NAMEARRAY_QMS_DSP, GP_FF1_QMS, 1 );
					namearray( VBB_COMP_AWG_CAPT, NAMEARRAY_SP100_VADC_DSP, GP_OUT_SPU, 1 );

					//RAIDEplot1( BEMF_CAPT, BEMF_MV, awg_size, awg_name, output_id );

					dspwhereat( VBB_COMP_CAPT, 1, awg_size, 1.5 );
					groupgetresults( index, NUM_SITES );

					FOR_EACH_SITE(site )
					{
						valid_index[site] = (int)index[site].value;

						if( index[site].value > 0 && index[site].value < awg_size )
						{
							Accum[site].start = valid_index[site]+5;
							Accum[site].stop = valid_index[site]+5;
						}
						else 
						{
							Accum[site].start = 1;	// set index at a Failure Value
							Accum[site].stop = Accum[site].start;
						}
					}	// end of FOR_EACH_SITE(site, NUM_SITES )

					groupsetaccumulator	(Accum, NUM_SITES);
					dspaverage(VBB_COMP_AWG_CAPT, USE_ACCUM, USE_ACCUM);
					groupgetresults		(results, NUM_SITES);
					msLogResultAll( DSIndex++, results );
					if fastBin()	return( msSiteStat( MS_ALL ) );

					/////////////////////
					//Log 10%
					/////////////////////
					FOR_EACH_SITE( site )
					{
						msLogResult(site, DSIndex, 100-100*(vbb-results[site].value)/vbb);	
						msLogResult(site, DSIndex+1,  1000*(vbb*0.1-results[site].value));	
					}

					DSIndex+=2;
					SetSubTestNumber( SubTestNmbr[DSIndex] );
					if fastBin()	return( msSiteStat( MS_ALL ) );

					dspaverage(VBB_COMP_AWG_CAPT, 1, 10);
					groupgetresults	(results, NUM_SITES);

					FOR_EACH_SITE( site )
					{
						body_diodeV[site][cnt_vbb_lvls][output_counter][0]	= results[site].value;
					}

					//90% VBB
					FOR_EACH_SITE( site )
					{
						if(output_counter==0)
							payload[site] = TESTMODE_ENABLE | TC_BEMF_TEST | MUXA_BEMF_Z_A_RISING;	
						else if(output_counter==1)
							payload[site] = TESTMODE_ENABLE | TC_BEMF_TEST | MUXA_BEMF_Z_B_RISING;
						else if(output_counter==2)
							payload[site] = TESTMODE_ENABLE | TC_BEMF_TEST | MUXA_BEMF_Z_C_RISING;
					}						
					serial_write( TEST_CNTRL_1, payload, 2 );

					FOR_EACH_SITE( site )
						payload[site] = MUXA_VBB_COMP;
					serial_write( TC_TM_DIGMUX, payload, 2 );

					ramp_type=1;	//90%

					if(cnt_vbb_lvls==1)
					{
						strcpy(awg_name,"VBB 40V 90PCT AWG" );
						awg_size = sizeof(VBB_40V_90PCT_AWG_Data)/sizeof(double);
					}
					else
					{
						strcpy(awg_name,"VBB 5P5V 90PCT AWG" );
						awg_size = sizeof(VBB_5P5V_90PCT_AWG_Data)/sizeof(double);
					}

					sp100awgselect( GP_OUT_SPU, awg_name );
					if(cnt_vbb_lvls==1)
						sp100set( GP_OUT_SPU, SP_FVAWG, awg_start_point[cnt_vbb_lvls][1], v_range[cnt_vbb_lvls], SP_1MA );
					else
						sp100set( GP_OUT_SPU, SP_FVAWG, awg_start_point[cnt_vbb_lvls][1], v_range[cnt_vbb_lvls], SP_2MA );

					mclkchannel( MCLK_CH0, "GROUP%d, GROUP%d", GP_FF1_QMS, GP_OUT_SPU  );

					lwait ( 500 ); 

					mclkstart( MCLK_SGL, VBB_COMP_SEQ);
					mclkstop();

					//mclkchannel( MCLK_CHLOFF, "GROUP%d, GROUP%d", GP_FF1_QMS, GP_OUT_SPU  );

					namearray ( VBB_COMP_CAPT, NAMEARRAY_QMS_DSP, GP_FF1_QMS, 1 );
					namearray( VBB_COMP_AWG_CAPT, NAMEARRAY_SP100_VADC_DSP, GP_OUT_SPU, 1 );

					//RAIDEplot1( BEMF_CAPT, BEMF_MV, awg_size, awg_name, output_id );
					sp100set( GP_OUT_SPU, SP_OFF, awg_start_point[cnt_vbb_lvls][ramp_type], v_range[cnt_vbb_lvls], SP_10MA );
					mclkchannel( MCLK_CHLOFF, "GROUP%d, GROUP%d", GP_FF1_QMS, GP_OUT_SPU  );

					dspwhereat( VBB_COMP_CAPT, 1, awg_size, FF1_PU_V/2 );
					groupgetresults( index, NUM_SITES );

					FOR_EACH_SITE(site )
					{
						valid_index[site] = (int)index[site].value;

						if( index[site].value > 0 && index[site].value < awg_size )
						{
							Accum[site].start = valid_index[site];
							Accum[site].stop = valid_index[site];
						}
						else 
						{
							Accum[site].start = 1;	// set index at a Failure Value
							Accum[site].stop = Accum[site].start;
						}
					}	// end of FOR_EACH_SITE(site, NUM_SITES )

					groupsetaccumulator	(Accum, NUM_SITES);
					dspaverage(VBB_COMP_AWG_CAPT, USE_ACCUM, USE_ACCUM);
					groupgetresults		(results, NUM_SITES);
					msLogResultAll( DSIndex++, results );
					if fastBin()	return( msSiteStat( MS_ALL ) );

					/////////////////////
					//Log 90%
					/////////////////////
					FOR_EACH_SITE( site )
					{
						msLogResult(site, DSIndex, 100-100*(vbb-results[site].value)/vbb);	
						msLogResult(site, DSIndex+1, 1000*(vbb*0.9-results[site].value));	
					}
					DSIndex+=2;
					SetSubTestNumber( SubTestNmbr[DSIndex] );
					if fastBin()	return( msSiteStat( MS_ALL ) );

					dspaverage(VBB_COMP_AWG_CAPT, awg_size-10, awg_size);
					groupgetresults	(results, NUM_SITES);

					FOR_EACH_SITE( site )
					{
						body_diodeV[site][cnt_vbb_lvls][output_counter][1]	= results[site].value;
					}
				}
				else
				{
					DSIndex+=6;
					SetSubTestNumber( SubTestNmbr[DSIndex] );
				}

		}	//end output_counter loop
		
		if (cnt_vbb_lvls == 0)
		{
			///////////////////////////////////////////////////////////////
			//Swtich from VBB MIN to VBB MAX.
			//Shut off VCP resource.  Ramp VBB MPU.  Turn on VCP resource.
			///////////////////////////////////////////////////////////////	
			//apu12adcmode( awg_apu[OutC], APU12_ADC_OFF, 1 );

			////sp100set ( GP_VCP_SPU, SP_OFF, 3.9, SP_30V, SP_10MA );
			////lwait ( 500 );
			vbb = VBB_MAX;

			mpuset( GP_VBB_MPU, MPU_FV_LO_CHAN, MPU_120V_40MA, vbb-4, 0.030, -0.030 );

			lwait( 500 );
			mpuset( GP_VBB_MPU, MPU_FV_LO_CHAN, MPU_120V_40MA, vbb-2, 0.030, -0.030 );
			lwait( 500 );
			mpuset( GP_VBB_MPU, MPU_FV_LO_CHAN, MPU_120V_40MA, vbb-1, 0.030, -0.030 );
			lwait( 500 );
			mpuset( GP_VBB_MPU, MPU_FV_LO_CHAN, MPU_120V_40MA, vbb, 0.030, -0.030 );
			lwait( 500 );

			DSIndex+=18;
			SetSubTestNumber( SubTestNmbr[DSIndex] );

		}
	}	//end vbb loop

	
	FOR_EACH_SITE( site )
	{
		i=0;

		//VBB=5.5V measurements
		for (output_counter = 0;  output_counter < NUM_MOTOR_TERMINALS; output_counter++)
		{
			if(!(output_counter == 1))
			{
				msLogResult( site, DSIndex+i,	-1*body_diodeV[site][0][output_counter][0] );		//LS diode measurements
				msLogResult( site, DSIndex+i+1,	body_diodeV[site][0][output_counter][1]-5.5 );		//HS diode measurements
			}
			i+=2;
		}

		//VBB=40V measurements
		for (output_counter = 0;  output_counter < NUM_MOTOR_TERMINALS; output_counter++)
		{
			if(!(output_counter == 0) && !(output_counter == 2))
			{
				msLogResult( site, DSIndex+i,	-1*body_diodeV[site][1][output_counter][0] );		//LS diode measurements
				msLogResult( site, DSIndex+i+1,	body_diodeV[site][1][output_counter][1]-40 );		//HS diode measurements
			}
			i+=2;
		}

	}
	if fastBin()	return( msSiteStat( MS_ALL ) );

	DSIndex+=12;
	SetSubTestNumber( SubTestNmbr[DSIndex] );


	///////////
	// CLEAN UP
	///////////
	mclkchannel( MCLK_CHLOFF, "GROUP%d, GROUP%d", GP_FF1_QMS, GP_OUT_SPU  );	
	mclkmode(MCLK_CH0,MCLK_CLOCK,200,0); //clock to 100khz
	//apu12adcmode( awg_apu[OutC], APU12_ADC_OFF, 1 );																				
	
	vbbmpu	= false;

	////FOR_EACH_SITE( site )
	////	payload[site] = TC2_DRV_OUT_CNTRL ;	//tri-states outputs
	////serial_write( TEST_CNTRL_2, payload, 2 );

	/////////////////////////////////////////////////////////////////////////////
	//////Check Ibb at various points on code, investigating bench latch-up issue
	/////////////////////////////////////////////////////////////////////////////
	////if (GetUserSwitch( IBB_CHECK_GP5 ))
	////{
	////	mpumi(GP_VBB_MPU, 200, 13);
	////	groupgetresults( ibb_ck, NUM_SITES);
	////	msScaleDataAll(1000, ibb_ck, NUM_SITES);
	////	msLogResultAll(DSIndex++, ibb_ck);
	////}
	////////////////////////////////////////////////////////////////////////////

	//apu12se/*t( GP_CTAP_APU, APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

	//apu12set( GP_OUTA_APU, APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	//apu12set( GP_OUTB_APU, APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	//apu12set( GP_OUTC_APU, */APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

	sp100set ( GP_VCP_SPU, SP_OFF, 7.1, SP_30V, SP_10MA );

	apu12set( GP_PU_APU, APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );		//NFLT pullup
	lwait ( 500 );

	qmsset( GP_FF1_QMS, QMS_OFF, QMS_100KHZ );								
	qmsadcmode( GP_FF1_QMS, QMS_ADC_OFF );
	dspmode( GP_OUT_SPU, DSP_SP100, SP100_OFF );

	mpuset ( GP_VBB_MPU, MPU_FV_LO_CHAN, MPU_120V_40MA, vbb-20, 0.020, -0.002 );  // to prevent overshoot
	lwait ( 250 );
	mpuset ( GP_VBB_MPU, MPU_FV_LO_CHAN, MPU_120V_40MA, 0, 0.020, -0.002 );  
	lwait (1 MSEC);
	mpuset ( GP_VBB_MPU, MPU_OFF, MPU_120V_40MA, 0.0, 0.020, -0.002 );

	alarmset (  ALARM_OVERRANGE, ON );
	alarmset (  ALARM_CLAMP, ON );

	mbits.set(	VBB1_MPU_o,
				
				PWM_DCHAN_o,
				FG_DCHAN_o,

				OUTA_SPU_o,
				OUTB_SPU_o,
				OUTC_SPU_o,

				VCP_SPU_o,
				VBB2_SPU_LO_o,
				_SPUB_GND_o,

				PULLUP_APU_o,
				FF1_QMS_o	
			);	

	cbitopen ( FF1_TO_PULLUP );
	lwait ( 2 MSEC );

	vbb_comps_test_time = ltime(0);

    return( msSiteStat( MS_ALL ) ); // Return w/status
} // END_ETS_PRGFLOW_FUNC

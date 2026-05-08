#include	"includes.h"

// Test Function: BEMF
ETS_PRGFLOW_FUNC BEMF( int DSIndex, LPCTSTR TestLabel )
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
	const	int hyst0mV		= 0;
	const	int hyst200mV	= 1;
	const	int hyst50mV	= 2;
	const	int	hyst300mV	= 3;
	const	int hyst550mV	= 4;
	const int num_bmf_lvls  = 5;
	const int num_vbb_lvls  = 2;
	const int num_dir		= 2;
	double	bemf_delay_rising, bemf_delay_falling;
	double	vbbcomp_delay_rising, vbbcomp_delay_falling;
	
	int	Bemf_Test_Mode[3][2] =	//num outputs x ramp dir
		{	{	MUXA_BEMF_Z_A_FALLING,	MUXA_BEMF_Z_A_RISING	},
			{	MUXA_BEMF_Z_B_FALLING,	MUXA_BEMF_Z_B_RISING	},
			{	MUXA_BEMF_Z_C_FALLING,	MUXA_BEMF_Z_C_RISING	}
		};

	int	Bemf_Hyst_Sel[5] = //num hyst levels
		{									
			BEMF_0MV_HYST,	//for disabling hyst, use reg TC1 and then any Bemf_Hyst_Sel, doesn't matter
			BEMF_200MV_HYST,								
			BEMF_50MV_HYST,								
			BEMF_300MV_HYST,								
			BEMF_550MV_HYST
		};


	char	awg_name[20],
			output_id[35];

	int	Bemf_Test_Matrix[num_vbb_lvls][num_bmf_lvls] = 
			//	0	5	2	3	5
			//	m	0	0	0	5
			//	V	m	0	0	0
			//		V	m	m	m
			//			V	V	V
		
		////{	{	0,	0,	1,	1,	0	},	//Vbb 5.5V
		////	{	1,	1,	0,	0,	1	}	//Vbb 40V
		{	{	1,	1,	1,	0,	1	},	//Vbb 5.5V
			{	1,	1,	1,	0,	1	}	//Vbb 40V

		};

	int		awg_apu[3],//num outputs
			awg_size,
			bemf_seq,
			dir,
			site,
			cnt_vbb_lvls,
			output_counter,
			hyst_counter,
			steady_apu1,
			steady_apu2,
			valid_index[NUM_SITES] = {1,1,1,1},
			v_range[2] = {APU12_3p6V, APU12_30V}; //num vbb levels

	double awg_start_point[2][5][2] =	//vbb level x hyst_counter x dir
		{	{	{ BEMF_5p5V_FALL_0mV_AWG_Data[0],		BEMF_5p5V_RISE_0mV_AWG_Data[0]   },
				{ BEMF_5p5V_FALL_200mV_AWG_Data[0],	BEMF_5p5V_RISE_200mV_AWG_Data[0]  },
				{ BEMF_5p5V_FALL_50mV_AWG_Data[0],	BEMF_5p5V_RISE_50mV_AWG_Data[0]  },
				{ BEMF_5p5V_FALL_300mV_AWG_Data[0],	BEMF_5p5V_RISE_300mV_AWG_Data[0] },
				{ BEMF_5p5V_FALL_550mV_AWG_Data[0],	BEMF_5p5V_RISE_550mV_AWG_Data[0] }
			},

			{	{ BEMF_40V_FALL_0mV_AWG_Data[0],	BEMF_40V_RISE_0mV_AWG_Data[0]   },
				{ BEMF_40V_FALL_200mV_AWG_Data[0],	BEMF_40V_RISE_200mV_AWG_Data[0]  },
				{ BEMF_40V_FALL_50mV_AWG_Data[0],	BEMF_40V_RISE_50mV_AWG_Data[0]  },
				{ BEMF_40V_FALL_300mV_AWG_Data[0],	BEMF_40V_RISE_300mV_AWG_Data[0] },
				{ BEMF_40V_FALL_550mV_AWG_Data[0],	BEMF_40V_RISE_550mV_AWG_Data[0] }
			}
	};
			

	double	awg_trip_results[2][NUM_MOTOR_TERMINALS][5][2][NUM_SITES], 
			ctap_awg_trip_results[2][NUM_MOTOR_TERMINALS][5][2][NUM_SITES], 

			//vbb lvls x outs x hyst lvls x dir x site
			vbb;
	
	double	period = (1/800E3)*1E9,
			edge1 = 0.5*period,
			edge2 = period,	//doesn't matter for NR format
			rising_edge, falling_edge;
	
	ACCUMULATOR_STR	Accum[NUM_SITES];

	RESULTS_STR	results[NUM_SITES],
				results2[NUM_SITES],
				index[NUM_SITES];	

	vbb = VBB_MIN;			
																						
	vbbmpu	= true;

	/////////////////////////////////////////////////////////////////////////		
	// BEMF Thresholds
	/////////////////////////////////////////////////////////////////////////	

		
	alarmset (  ALARM_OVERRANGE, OFF );

	mbits.set(	VBB1_MPU_c,
				
				PWM_DCHAN_c,
				FG_DCHAN_c,


				VCP_SPU_c,
				VBB2_SPU_LO_c,
				_SPUB_GND_c,

				PULLUP_APU_c,	//left on from uvlo.cpp
				FF1_QMS_c,		//left on from uvlo.cpp
				CTAP_APU_c,		
										
				OUTA_APU_c,
				OUTB_APU_c,
				OUTC_APU_c	);	// spu0 l (cbit 8 open defaults to SA)	

	cbitclose ( FF1_TO_PULLUP );
	lwait ( 2 MSEC );

	mpuset ( GP_VBB_MPU, MPU_FV_LO_CHAN, MPU_120V_40MA, 0, 0.020, -0.002 );  // to prevent overshoot
	lwait (1 MSEC);
	mpuset ( GP_VBB_MPU, MPU_FV_LO_CHAN, MPU_120V_40MA, vbb, 0.020, -0.002 );
	lwait (1 MSEC);
	
	//groupsetaccumulator	(vcp_vbb4, NUM_SITES);
	//sp100set ( GP_VCP_SPU, SP_FV, USE_ACCUM, SP_30V, SP_10MA );
	apu12set( GP_CTAP_APU, APU12_FI, 0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );	
	apu12adcmode( GP_CTAP_APU, APU12_MV, 1 );

	apu12set( GP_PU_APU, APU12_FV, FF1_PU_V, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );		
	lwait (1 MSEC);
	qmsset( GP_FF1_QMS, QMS_5V, QMS_400KHZ );								
	qmsadcmode( GP_FF1_QMS, QMS_ADC12 );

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
		payload[site] = TESTMODE_ENABLE | DISABLE_LOCK | TC_BEMF_TEST | TC_HYST_EN;
	serial_write( TEST_CNTRL_1, payload, 2 );

	FOR_EACH_SITE( site )
		payload[site] = MUX_BEMF_COMP | DMUX_FF1;
	serial_write( TC_TM_DIGMUX, payload, 2 );

	FOR_EACH_SITE( site )
		payload[site] = 0 ;	
	serial_write( TEST_CNTRL_2, payload, 2 );

	//vcp
	FOR_EACH_SITE ( site )
	{
		Vcp_forced_Vbb4[site]=7;
		Vcp_forced_Vbb12[site]=7;
		sp100set ( SPU_B_map[site], SP_FV, Vcp_forced_Vbb4[site], SP_30V, SP_10MA );
	}
	lwait (2 MSEC);

	mclkmode(MCLK_CH0,MCLK_CLOCK,400,0); 

	for (cnt_vbb_lvls = 0; cnt_vbb_lvls < num_vbb_lvls; cnt_vbb_lvls++)
	{
		if(cnt_vbb_lvls==1)
		{
			apu12set( GP_CTAP_APU, APU12_FI, 0, APU12_30V, APU12_1MA, APU12_PIN_TO_VI );	
			DSIndex+=90;
			SetSubTestNumber( SubTestNmbr[DSIndex] );
		}

		for (output_counter = 0;  output_counter < NUM_MOTOR_TERMINALS; output_counter++)
		{
			switch (output_counter)
			{
				case	OutA:
					awg_apu[OutA] = GP_OUTA_APU;
					steady_apu1 = GP_OUTB_APU;
					steady_apu2 = GP_OUTC_APU;
					sprintf(output_id, "OutA ");
					apu12adcmode( awg_apu[OutA], APU12_MV, 1 );
				break;	
				case	OutB:
					awg_apu[OutB] = GP_OUTB_APU;
					steady_apu1 = GP_OUTA_APU;
					steady_apu2 = GP_OUTC_APU;
					sprintf(output_id, "OutB ");
					apu12adcmode( awg_apu[OutA], APU12_ADC_OFF, 1 );
					apu12adcmode( awg_apu[OutB], APU12_MV, 1 );
				break;	
				case	OutC:
					awg_apu[OutC] = GP_OUTC_APU;
					steady_apu1 = GP_OUTA_APU;
					steady_apu2 = GP_OUTB_APU;
					sprintf(output_id, "OutC ");
					apu12adcmode( awg_apu[OutB], APU12_ADC_OFF, 1 );
					apu12adcmode( awg_apu[OutC], APU12_MV, 1 );
				break;	
			}
			for (hyst_counter = 0; hyst_counter < num_bmf_lvls; hyst_counter++)
			{
																	//reduced test matrix for TTR
				if (Bemf_Test_Matrix[cnt_vbb_lvls][hyst_counter] && (characterization || !(output_counter==2 && cnt_vbb_lvls==0) && !(output_counter==0 && cnt_vbb_lvls==1) && !(output_counter==1 && cnt_vbb_lvls==1)))	
				{
					for (dir = ramp_down; dir < num_dir; dir++)
					{

						switch (hyst_counter)
						{
							case	hyst0mV:

									if(cnt_vbb_lvls == 0)
									{
										if (dir == 1)
										{
											bemf_seq = BEMF_5p5V_0MV_SEQ;
											strcpy(awg_name,"BMF5p5 0mV Rise" );
											awg_size = sizeof(BEMF_5p5V_RISE_0mV_AWG_Data)/sizeof(double);
										}
										else
										{
											bemf_seq = BEMF_5p5V_0MV_SEQ;
											strcpy(awg_name,"BMF5p5 0mV Fall" );
											awg_size = sizeof(BEMF_5p5V_FALL_0mV_AWG_Data)/sizeof(double);
										}
									}
									else
									{
										if (dir == 1)
										{
											bemf_seq = BEMF_40V_0MV_SEQ;
											strcpy(awg_name,"BMF40 0mV Rise" );
											awg_size = sizeof(BEMF_40V_RISE_0mV_AWG_Data)/sizeof(double);
										}
										else
										{
											bemf_seq = BEMF_40V_0MV_SEQ;
											strcpy(awg_name,"BMF40 0mV Fall" );
											awg_size = sizeof(BEMF_40V_FALL_0mV_AWG_Data)/sizeof(double);
										}
									}

							break;
							case	hyst200mV:

									if(cnt_vbb_lvls == 0)
									{
										if (dir == 1)
										{
											bemf_seq = BEMF_5p5V_200MV_SEQ;
											strcpy(awg_name,"BMF5p5 200mV Rise" );
											awg_size = sizeof(BEMF_5p5V_RISE_200mV_AWG_Data)/sizeof(double);
										}
										else
										{
											bemf_seq = BEMF_5p5V_200MV_SEQ;
											strcpy(awg_name,"BMF5p5 200mV Fall" );
											awg_size = sizeof(BEMF_5p5V_FALL_200mV_AWG_Data)/sizeof(double);
										}
									}
									else
									{
										if (dir == 1)
										{
											bemf_seq = BEMF_40V_200MV_SEQ;
											strcpy(awg_name,"BMF40 200mV Rise" );
											awg_size = sizeof(BEMF_40V_RISE_200mV_AWG_Data)/sizeof(double);
										}
										else
										{
											bemf_seq = BEMF_40V_200MV_SEQ;
											strcpy(awg_name,"BMF40 200mV Fall" );
											awg_size = sizeof(BEMF_40V_FALL_200mV_AWG_Data)/sizeof(double);
										}
									}

							break;
							case	hyst50mV:

									if(cnt_vbb_lvls == 0)
									{
										if (dir == 1)
										{
											strcpy(awg_name,"BMF5p5 50mV Rise" );
											bemf_seq = BEMF_5p5V_50MV_SEQ;
											awg_size = sizeof(BEMF_5p5V_RISE_50mV_AWG_Data)/sizeof(double);
										}
										else
										{
											strcpy(awg_name,"BMF5p5 50mV Fall" );
											bemf_seq = BEMF_5p5V_50MV_SEQ;
											awg_size = sizeof(BEMF_5p5V_FALL_50mV_AWG_Data)/sizeof(double);
										}
									}
									else
									{
										if (dir == 1)
										{
											strcpy(awg_name,"BMF40 50mV Rise" );
											bemf_seq = BEMF_40V_50MV_SEQ;
											awg_size = sizeof(BEMF_5p5V_RISE_50mV_AWG_Data)/sizeof(double);
										}
										else
										{
											strcpy(awg_name,"BMF40 50mV Fall" );
											bemf_seq = BEMF_40V_50MV_SEQ;
											awg_size = sizeof(BEMF_40V_FALL_50mV_AWG_Data)/sizeof(double);
										}
									}


							break;
							case	hyst300mV:

									if(cnt_vbb_lvls == 0)
									{
										if (dir == 1)
										{
											strcpy(awg_name,"BMF5p5 300mV Rise" );
											bemf_seq = BEMF_5p5V_300MV_SEQ;
											awg_size = sizeof(BEMF_5p5V_RISE_300mV_AWG_Data)/sizeof(double);
										}
										else
										{
											strcpy(awg_name,"BMF5p5 300mV Fall" );
											bemf_seq = BEMF_5p5V_300MV_SEQ;
											awg_size = sizeof(BEMF_5p5V_FALL_300mV_AWG_Data)/sizeof(double);
										}
									}
									else
									{
										if (dir == 1)
										{
											strcpy(awg_name,"BMF40 300mV Rise" );
											bemf_seq = BEMF_40V_300MV_SEQ;
											awg_size = sizeof(BEMF_40V_RISE_300mV_AWG_Data)/sizeof(double);
										}
										else
										{
											strcpy(awg_name,"BMF40 300mV Fall" );
											bemf_seq = BEMF_40V_300MV_SEQ;
											awg_size = sizeof(BEMF_40V_FALL_300mV_AWG_Data)/sizeof(double);
										}
									}


							break;
							case	hyst550mV:

									if(cnt_vbb_lvls == 0)
									{
										if (dir == 1)
										{
											strcpy(awg_name,"BMF5p5 550mV Rise" );
											bemf_seq = BEMF_5p5V_550MV_SEQ;
											awg_size = sizeof(BEMF_5p5V_RISE_550mV_AWG_Data)/sizeof(double);
										}
										else
										{
											strcpy(awg_name,"BMF5p5 550mV Fall" );
											bemf_seq = BEMF_5p5V_550MV_SEQ;
											awg_size = sizeof(BEMF_5p5V_FALL_550mV_AWG_Data)/sizeof(double);
										}
									}
									else
									{
										if (dir == 1)
										{
											strcpy(awg_name,"BMF40 550mV Rise" );
											bemf_seq = BEMF_40V_550MV_SEQ;
											awg_size = sizeof(BEMF_40V_RISE_550mV_AWG_Data)/sizeof(double);
										}
										else
										{
											strcpy(awg_name,"BMF40 550mV Fall" );
											bemf_seq = BEMF_40V_550MV_SEQ;
											awg_size = sizeof(BEMF_40V_FALL_550mV_AWG_Data)/sizeof(double);
										}
									}


							break;
						}


						if(hyst_counter == hyst0mV)
						{
							FOR_EACH_SITE( site )
							{
								if (dir == 1)
								{
									if(output_counter==0)
										payload[site] = TESTMODE_ENABLE | DISABLE_LOCK | TC_HYST_EN | TC_BEMF_TEST | MUXA_BEMF_Z_A_RISING;
									else if(output_counter==1)
										payload[site] = TESTMODE_ENABLE | DISABLE_LOCK | TC_HYST_EN | TC_BEMF_TEST | MUXA_BEMF_Z_B_RISING;
									else if(output_counter==2)
										payload[site] = TESTMODE_ENABLE | DISABLE_LOCK | TC_HYST_EN | TC_BEMF_TEST | MUXA_BEMF_Z_C_RISING;
								}
								else
								{
									if(output_counter==0)
										payload[site] = TESTMODE_ENABLE | DISABLE_LOCK | TC_HYST_EN | TC_BEMF_TEST | MUXA_BEMF_Z_A_FALLING;
									else if(output_counter==1)
										payload[site] = TESTMODE_ENABLE | DISABLE_LOCK | TC_HYST_EN | TC_BEMF_TEST | MUXA_BEMF_Z_B_FALLING;
									else if(output_counter==2)
										payload[site] = TESTMODE_ENABLE | DISABLE_LOCK | TC_HYST_EN | TC_BEMF_TEST | MUXA_BEMF_Z_C_FALLING;
								}
							}
						}
						else
						{
							FOR_EACH_SITE( site )
							{
								if (dir == 1)
								{
									if(output_counter==0)
										payload[site] = TESTMODE_ENABLE | DISABLE_LOCK | TC_HYST_EN | TC_HYST_BEMF_TEST | TC_BEMF_TEST | MUXA_BEMF_Z_A_RISING;
									else if(output_counter==1)
										payload[site] = TESTMODE_ENABLE | DISABLE_LOCK | TC_HYST_EN | TC_HYST_BEMF_TEST | TC_BEMF_TEST | MUXA_BEMF_Z_B_RISING;
									else if(output_counter==2)
										payload[site] = TESTMODE_ENABLE | DISABLE_LOCK | TC_HYST_EN | TC_HYST_BEMF_TEST | TC_BEMF_TEST | MUXA_BEMF_Z_C_RISING;
								}
								else
								{
									if(output_counter==0)
										payload[site] = TESTMODE_ENABLE | DISABLE_LOCK | TC_HYST_EN | TC_HYST_BEMF_TEST | TC_BEMF_TEST | MUXA_BEMF_Z_A_FALLING;
									else if(output_counter==1)
										payload[site] = TESTMODE_ENABLE | DISABLE_LOCK | TC_HYST_EN | TC_HYST_BEMF_TEST | TC_BEMF_TEST | MUXA_BEMF_Z_B_FALLING;
									else if(output_counter==2)
										payload[site] = TESTMODE_ENABLE | DISABLE_LOCK | TC_HYST_EN | TC_HYST_BEMF_TEST | TC_BEMF_TEST | MUXA_BEMF_Z_C_FALLING;
								}
							}
						}
						serial_write( TEST_CNTRL_1, payload, 2 );

						FOR_EACH_SITE( site )
							payload[site] = MUX_BEMF_COMP | DMUX_FF1;	//0xB3, for 10/90%;	
						serial_write( TC_TM_DIGMUX, payload, 2 );

						FOR_EACH_SITE( site )																	
							payload[site] = Bemf_Hyst_Sel[hyst_counter];			
						serial_write( SHADOW_DIGITAL_TRIM_1, payload, 2 );

						mclkchannel( MCLK_CH0, "GROUP%d, GROUP%d, GROUP%d", GP_CTAP_APU, GP_FF1_QMS, awg_apu[output_counter] );	//58us with 3 sites	


						if(hyst_counter == hyst550mV && cnt_vbb_lvls == 0 )
							v_range[cnt_vbb_lvls]=APU12_10V;
						else if(cnt_vbb_lvls == 0 )
							v_range[cnt_vbb_lvls]=APU12_3p6V;

						apu12set( steady_apu1, APU12_FV, vbb/2, v_range[cnt_vbb_lvls], APU12_100MA, APU12_PIN_TO_VI );
						apu12set( steady_apu2, APU12_FV, vbb/2, v_range[cnt_vbb_lvls], APU12_100MA, APU12_PIN_TO_VI );
					

						apu12set( awg_apu[output_counter], APU12_FVAWG, awg_start_point[cnt_vbb_lvls][hyst_counter][dir], v_range[cnt_vbb_lvls], APU12_100MA, APU12_PIN_TO_VI );
						apu12awgselect( awg_apu[output_counter], awg_name);
						lwait ( 100 ); //was 1MSEC

						mclkstart( MCLK_SGL, bemf_seq);
						mclkstop();

						mclkchannel( MCLK_CHLOFF, "GROUP%d, GROUP%d, GROUP%d", GP_CTAP_APU, GP_FF1_QMS, awg_apu[output_counter] );	

						namearray ( BEMF_CAPT, NAMEARRAY_QMS_DSP, GP_FF1_QMS, 1 );
						namearray ( BEMF_CAPT2, NAMEARRAY_APU12ADC, GP_CTAP_APU, 1 );
						//blockread( awg_apu[output_counter], awg_size );
						namearray ( BEMF_MV, NAMEARRAY_APU12ADC, awg_apu[output_counter], 1 );

						RAIDEplot1( BEMF_CAPT, BEMF_MV, awg_size, awg_name, output_id );

						dspwhereat( BEMF_CAPT, 1, awg_size, FF1_PU_V/2 );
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
						average			(BEMF_MV, USE_ACCUM, USE_ACCUM);
						groupgetresults		(results, NUM_SITES);
						msLogResultAll( DSIndex++, results );
						if fastBin()	return( msSiteStat( MS_ALL ) );

						groupsetaccumulator	(Accum, NUM_SITES);
						average			(BEMF_CAPT2, USE_ACCUM, USE_ACCUM);
						groupgetresults		(results2, NUM_SITES);
						msLogResultAll( DSIndex++, results2 );
						if fastBin()	return( msSiteStat( MS_ALL ) );

						FOR_EACH_SITE( site )
						{
							
							/////////////////////
							//Error checking
							/////////////////////
							if( index[site].value > 0 && index[site].value < awg_size )
							{
								awg_trip_results[cnt_vbb_lvls][output_counter][hyst_counter][dir][site] = results[site].value;	
								ctap_awg_trip_results[cnt_vbb_lvls][output_counter][hyst_counter][dir][site] = results2[site].value;	
							}
							else
							{
								awg_trip_results[cnt_vbb_lvls][output_counter][hyst_counter][dir][site]= -9;
								ctap_awg_trip_results[cnt_vbb_lvls][output_counter][hyst_counter][dir][site]= -9;
							}

							/////////////////////
							//Log BEMF thresholds
							/////////////////////
							if(dir)
							{
								awg_trip_results[cnt_vbb_lvls][output_counter][hyst_counter][dir][site] = 
										1000*(awg_trip_results[cnt_vbb_lvls][output_counter][hyst_counter][dir][site] - ctap_awg_trip_results[cnt_vbb_lvls][output_counter][hyst_counter][dir][site]);
							}
							else
							{
								awg_trip_results[cnt_vbb_lvls][output_counter][hyst_counter][dir][site] = 
										1000*(ctap_awg_trip_results[cnt_vbb_lvls][output_counter][hyst_counter][dir][site] - awg_trip_results[cnt_vbb_lvls][output_counter][hyst_counter][dir][site]);
							}

							msLogResult(site, DSIndex, awg_trip_results[cnt_vbb_lvls][output_counter][hyst_counter][dir][site]);	
						}

						DSIndex++;
						SetSubTestNumber( SubTestNmbr[DSIndex] );
						if fastBin()	return( msSiteStat( MS_ALL ) );


					}	//end dir loop
				}	//end if (Bemf_Test_Matrix[cnt_vbb_lvls][hyst_counter])
				else if (!(Bemf_Test_Matrix[cnt_vbb_lvls][hyst_counter]) || (!(characterization) && ((output_counter==2 && cnt_vbb_lvls==0) || (output_counter==0 && cnt_vbb_lvls==1) || (output_counter==1 && cnt_vbb_lvls==1))))
				{
					DSIndex+=6;
					SetSubTestNumber( SubTestNmbr[DSIndex] );
				}			
			}	//end hyst_counter loop
		}	//end output_counter loop
		
		if (cnt_vbb_lvls == 0)
		{
			///////////////////////////////////////////////////////////////
			//Swtich from VBB MIN to VBB MAX.
			//Shut off VCP resource.  Ramp VBB MPU.  Turn on VCP resource.
			///////////////////////////////////////////////////////////////	
			apu12adcmode( awg_apu[OutC], APU12_ADC_OFF, 1 );

			sp100set ( GP_VCP_SPU, SP_OFF, 3.9, SP_30V, SP_10MA );
			lwait ( 500 );
			vbb = VBB_MAX;

			mpuset( GP_VBB_MPU, MPU_FV_LO_CHAN, MPU_120V_40MA, vbb-4, 0.030, -0.030 );

			apu12set(GP_OUTA_APU, APU12_FV, vbb/2, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );	//range change
			apu12set(GP_OUTB_APU, APU12_FV, vbb/2, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
			apu12set(GP_OUTC_APU, APU12_FV, vbb/2, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

			FOR_EACH_SITE ( site )
				sp100set ( SPU_B_map[site], SP_FV, Vcp_forced_Vbb12[site], SP_30V, SP_10MA );
			//groupsetaccumulator	(vcp_vbb12, NUM_SITES);
			//sp100set ( GP_VCP_SPU, SP_FV, USE_ACCUM, SP_30V, SP_10MA );

			lwait( 500 );
			mpuset( GP_VBB_MPU, MPU_FV_LO_CHAN, MPU_120V_40MA, vbb-2, 0.030, -0.030 );
			lwait( 500 );
			mpuset( GP_VBB_MPU, MPU_FV_LO_CHAN, MPU_120V_40MA, vbb-1, 0.030, -0.030 );
			lwait( 500 );
			mpuset( GP_VBB_MPU, MPU_FV_LO_CHAN, MPU_120V_40MA, vbb, 0.030, -0.030 );
			lwait( 500 );

		}
	}	//end vbb loop

	//DSIndex+=30;
	//SetSubTestNumber( SubTestNmbr[DSIndex] );

	//Measure BEMF prop delay rising/falling

	//OUTA
	cbitclose (OUTA_TO_PIN16, OUTB_TO_PIN23, OUTC_TO_PIN26, FF2_TO_PULLUP);
	mbits.set(
			//VCP_SPU_o, 
			OUTA2_DCHAN_c, 
			OUTB2_DCHAN_c, 
			OUTC2_DCHAN_c, 
			OUTA_APU_o,
			OUTA_SPU_c,
			FF1_DCHAN_c);		
	lwait(2 MSEC);

	rising_edge=1.0;
	falling_edge=1.4;
	
	vbb=12;

	sp100set ( GP_OUT_SPU, SP_DRV_16BIT, 0, SP_30V, SP_100MA );
	apu12set( GP_OUTB_APU, APU12_FV, vbb/2, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	apu12set( GP_OUTC_APU, APU12_FV, vbb/2, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	mpuset( GP_VBB_MPU, MPU_FV_LO_CHAN, MPU_40V_40MA, VBB_NOM, 0.030, -0.030 );
	lwait(2 MSEC);

	//dssdrvlevel	( DSS_VPAIR0, 12, 0.0);	
	tmuset( TMU_AUTO, 0, TMU_POS, 0, TMU_1US, 100 );

	FOR_EACH_SITE( site )
		payload[site] = TEST_CNTRL_UNLOCK_CODE;
	serial_write( TEST_CNTRL_UNLOCK, payload, 2 );

	FOR_EACH_SITE( site )
		payload[site] = TESTMODE_ENABLE | DISABLE_LOCK;
	serial_write(  TEST_CNTRL_1, payload, 2 );

	FOR_EACH_SITE( site )
		payload[site] = TESTMODE_ENABLE | TC_BEMF_TEST | TC_HYST_EN | MUXA_BEMF_Z_A_RISING;
	serial_write( TEST_CNTRL_1, payload, 2 );

	FOR_EACH_SITE( site )
		payload[site] = MUX_BEMF_COMP_NS | MUXA_VBB_COMP_NS<<8 | DMUX_FF1 | DMUX_FF2;		//0xCDA2;
	serial_write( TC_TM_DIGMUX, payload, 2 );

	FOR_EACH_SITE( site )							
		payload[site] = 0x100;		//diable bridge output
	serial_write( 0xAA, payload, 2 );

	sp100set ( GP_OUT_SPU, SP_DRV_16BIT, 0, SP_30V, SP_100MA );
	lwait (2 MSEC);

	FOR_EACH_SITE( site )	
	{
		sp100set ( GP_OUT_SPU, SP_DRV_16BIT, 0, SP_30V, SP_100MA );
		tmuxstart	( DCHAN4 + 8*site, vbb/2, TMU_POS );			
		tmuxstop	( DCHAN2 + 8*site, rising_edge, TMU_POS, 0 ); 
		lwait (2 MSEC);
		tmuarm( );
		sp100set ( GP_OUT_SPU, SP_DRV_16BIT, vbb+1, SP_30V, SP_100MA );	
		lwait (2 MSEC);
		bemf_delay_rising = tmumt	( TMUREAD_TIME );		//nsec
		msLogResult( site, DSIndex,	bemf_delay_rising-150);	//fudge factor

		tmuxstart	( DCHAN4 + 8*site, vbb/2, TMU_NEG );			
		tmuxstop	( DCHAN2 + 8*site, falling_edge, TMU_NEG, 0 ); 
		tmuarm( );
		sp100set ( GP_OUT_SPU, SP_DRV_16BIT, 0, SP_30V, SP_100MA );
		lwait (2 MSEC);
		bemf_delay_falling = tmumt	( TMUREAD_TIME );		//nsec
		msLogResult( site, DSIndex+1,	bemf_delay_falling);
	}					
	DSIndex+=2;
	SetSubTestNumber( SubTestNmbr[DSIndex] );
	if fastBin()	return( msSiteStat( MS_ALL ) );

	//removed as part of TTR
	if(characterization)
	{
		//falling
		FOR_EACH_SITE( site )
			payload[site] = TESTMODE_ENABLE | DISABLE_LOCK | TC_HYST_EN | TC_BEMF_TEST | MUXA_BEMF_Z_A_FALLING;
		serial_write( TEST_CNTRL_1, payload, 2 );
		
		sp100set ( GP_OUT_SPU, SP_DRV_16BIT, vbb+1, SP_30V, SP_100MA );
		lwait (2 MSEC);

		FOR_EACH_SITE( site )	
		{
			sp100set ( GP_OUT_SPU, SP_DRV_16BIT, vbb+1, SP_30V, SP_100MA );
			tmuxstart	( DCHAN4 + 8*site, 10.0, TMU_NEG );			
			tmuxstop	( DCHAN2 + 8*site, rising_edge, TMU_POS, 0 ); 
			lwait (2 MSEC);
			tmuarm( );	
			sp100set ( GP_OUT_SPU, SP_DRV_16BIT, 0, SP_30V, SP_100MA );
			lwait (2 MSEC);
			bemf_delay_rising = tmumt	( TMUREAD_TIME );		//nsec
			msLogResult( site, DSIndex,	bemf_delay_rising-150);	//fudge factor

			tmuxstart	( DCHAN4 + 8*site, vbb/2, TMU_POS );			
			tmuxstop	( DCHAN2 + 8*site, falling_edge, TMU_NEG, 0 ); 
			tmuarm( );
			sp100set ( GP_OUT_SPU, SP_DRV_16BIT, vbb+1, SP_30V, SP_100MA );
			lwait (2 MSEC);
			bemf_delay_falling = tmumt	( TMUREAD_TIME );		//nsec
			msLogResult( site, DSIndex+1,	bemf_delay_falling);

		}					
	}
	DSIndex+=2;
	SetSubTestNumber( SubTestNmbr[DSIndex] );
	if fastBin()	return( msSiteStat( MS_ALL ) );

	sp100set ( GP_OUT_SPU, SP_OFF, 0, SP_30V, SP_100MA );

	//OUTB
	apu12set( GP_OUTB_APU, APU12_OFF, vbb/2, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	apu12set( GP_OUTC_APU, APU12_FV, vbb/2, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );

	mbits.set(
			OUTB_APU_o,
			OUTA_APU_c,
			OUTA_SPU_o,	
			OUTB_SPU_c);		
	lwait(2 MSEC);

	apu12set( GP_OUTA_APU, APU12_FV, vbb/2, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	lwait(2 MSEC);

	//removed as part of TTR
	if(characterization)
	{

		FOR_EACH_SITE( site )
			payload[site] = TESTMODE_ENABLE | DISABLE_LOCK | TC_HYST_EN | TC_BEMF_TEST | MUXA_BEMF_Z_B_RISING;
		serial_write( TEST_CNTRL_1, payload, 2 );

		//rising
		//dssforcems(DSS_ALL_ACTIVE_SITES, "0xxx xxxx");		
		sp100set ( GP_OUT_SPU, SP_DRV_16BIT, 0, SP_30V, SP_100MA );
		lwait (2 MSEC);

		FOR_EACH_SITE( site )	
		{
			//dssforcems(DSS_ALL_ACTIVE_SITES, "0xxx xxxx");	
			sp100set ( GP_OUT_SPU, SP_DRV_16BIT, 0, SP_30V, SP_100MA );
			tmuxstart	( DCHAN7 + 8*site, vbb/2, TMU_POS );			
			tmuxstop	( DCHAN2 + 8*site, rising_edge, TMU_POS, 0 ); 
			lwait (2 MSEC);
			tmuarm( );
			//dssforcems(DSS_ALL_ACTIVE_SITES, "1xxx xxxx");		
			sp100set ( GP_OUT_SPU, SP_DRV_16BIT, vbb+1, SP_30V, SP_100MA );
			lwait (2 MSEC);
			bemf_delay_rising = tmumt	( TMUREAD_TIME );		//nsec
			msLogResult( site, DSIndex,	bemf_delay_rising-150);	//fudge factor

			tmuxstart	( DCHAN7 + 8*site, vbb/2, TMU_NEG );			
			tmuxstop	( DCHAN2 + 8*site, falling_edge, TMU_NEG, 0 ); 
			tmuarm( );
			//dssforcems(DSS_ALL_ACTIVE_SITES, "0xxx xxxx");		
			sp100set ( GP_OUT_SPU, SP_DRV_16BIT, 0, SP_30V, SP_100MA );
			lwait (2 MSEC);
			bemf_delay_falling = tmumt	( TMUREAD_TIME );		//nsec
			msLogResult( site, DSIndex+1,	bemf_delay_falling);

		}	
	}
	DSIndex+=2;
	SetSubTestNumber( SubTestNmbr[DSIndex] );
	if fastBin()	return( msSiteStat( MS_ALL ) );


	FOR_EACH_SITE( site )
		payload[site] = TESTMODE_ENABLE | DISABLE_LOCK | TC_HYST_EN | TC_BEMF_TEST | MUXA_BEMF_Z_B_FALLING;
	serial_write( TEST_CNTRL_1, payload, 2 );

	//falling
	//dssforcems(DSS_ALL_ACTIVE_SITES, "1xxx xxxx");		
	sp100set ( GP_OUT_SPU, SP_DRV_16BIT, vbb+1, SP_30V, SP_100MA );
	lwait (2 MSEC);

	FOR_EACH_SITE( site )	
	{
		//dssforcems(DSS_ALL_ACTIVE_SITES, "1xxx xxxx");	
		sp100set ( GP_OUT_SPU, SP_DRV_16BIT, vbb+1, SP_30V, SP_100MA );
		tmuxstart	( DCHAN7 + 8*site, vbb/2, TMU_NEG );			
		tmuxstop	( DCHAN2 + 8*site, rising_edge, TMU_POS, 0 ); 
		lwait (2 MSEC);
		tmuarm( );
		//dssforcems(DSS_ALL_ACTIVE_SITES, "0xxx xxxx");		
		sp100set ( GP_OUT_SPU, SP_DRV_16BIT, 0, SP_30V, SP_100MA );
		lwait (2 MSEC);
		bemf_delay_rising = tmumt	( TMUREAD_TIME );		//nsec
		msLogResult( site, DSIndex,	bemf_delay_rising-150);	//fudge factor

		tmuxstart	( DCHAN7 + 8*site, vbb/2, TMU_POS );			
		tmuxstop	( DCHAN2 + 8*site, falling_edge, TMU_NEG, 0 ); 
		tmuarm( );
		//dssforcems(DSS_ALL_ACTIVE_SITES, "1xxx xxxx");		
		sp100set ( GP_OUT_SPU, SP_DRV_16BIT, vbb+1, SP_30V, SP_100MA );
		lwait (2 MSEC);
		bemf_delay_falling = tmumt	( TMUREAD_TIME );		//nsec
		msLogResult( site, DSIndex+1,	bemf_delay_falling);

	}					
	DSIndex+=2;
	SetSubTestNumber( SubTestNmbr[DSIndex] );
	if fastBin()	return( msSiteStat( MS_ALL ) );


	//OUTC
	apu12set( GP_OUTA_APU, APU12_FV, vbb/2, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	apu12set( GP_OUTC_APU, APU12_OFF, vbb/2, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );

	mbits.set(
			OUTC_APU_o,
			OUTB_APU_c,
			OUTB_SPU_o,
			OUTC_SPU_c);		
	lwait(2 MSEC);

	apu12set( GP_OUTB_APU, APU12_FV, vbb/2, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	lwait(2 MSEC);

	//rising
	FOR_EACH_SITE( site )
		payload[site] = TESTMODE_ENABLE | DISABLE_LOCK | TC_HYST_EN | TC_BEMF_TEST | MUXA_BEMF_Z_C_RISING;
	serial_write( TEST_CNTRL_1, payload, 2 );

	//dssforcems(DSS_ALL_ACTIVE_SITES, "x0xx xxxx");		
	sp100set ( GP_OUT_SPU, SP_DRV_16BIT, 0, SP_30V, SP_100MA );
	lwait (2 MSEC);

	FOR_EACH_SITE( site )	
	{
		//dssforcems(DSS_ALL_ACTIVE_SITES, "x0xx xxxx");	
		sp100set ( GP_OUT_SPU, SP_DRV_16BIT, 0, SP_30V, SP_100MA );
		tmuxstart	( DCHAN6 + 8*site, vbb/2, TMU_POS );			
		tmuxstop	( DCHAN2 + 8*site, rising_edge, TMU_POS, 0 ); 
		lwait (2 MSEC);
		tmuarm( );
		//dssforcems(DSS_ALL_ACTIVE_SITES, "x1xx xxxx");		
		sp100set ( GP_OUT_SPU, SP_DRV_16BIT, vbb+1, SP_30V, SP_100MA );
		lwait (2 MSEC);
		bemf_delay_rising = tmumt	( TMUREAD_TIME );		//nsec
		msLogResult( site, DSIndex,	bemf_delay_rising-150);	//fudge factor

		tmuxstart	( DCHAN6 + 8*site, vbb/2, TMU_NEG );			
		tmuxstop	( DCHAN2 + 8*site, falling_edge, TMU_NEG, 0 ); 
		tmuarm( );
		//dssforcems(DSS_ALL_ACTIVE_SITES, "x0xx xxxx");		
		sp100set ( GP_OUT_SPU, SP_DRV_16BIT, 0, SP_30V, SP_100MA );
		lwait (2 MSEC);
		bemf_delay_falling = tmumt	( TMUREAD_TIME );		//nsec
		msLogResult( site, DSIndex+1,	bemf_delay_falling);

	}					
	DSIndex+=2;
	SetSubTestNumber( SubTestNmbr[DSIndex] );
	if fastBin()	return( msSiteStat( MS_ALL ) );


	//falling
	FOR_EACH_SITE( site )
		payload[site] = TESTMODE_ENABLE | DISABLE_LOCK | TC_HYST_EN | TC_BEMF_TEST | MUXA_BEMF_Z_C_FALLING;
	serial_write( TEST_CNTRL_1, payload, 2 );

	//dssforcems(DSS_ALL_ACTIVE_SITES, "x1xx xxxx");		
	sp100set ( GP_OUT_SPU, SP_DRV_16BIT, vbb+1, SP_30V, SP_100MA );
	lwait (8 MSEC);

	FOR_EACH_SITE( site )	
	{
		//dssforcems(DSS_ALL_ACTIVE_SITES, "x1xx xxxx");	
		sp100set ( GP_OUT_SPU, SP_DRV_16BIT, vbb+1, SP_30V, SP_100MA );
		tmuxstart	( DCHAN6 + 8*site, vbb/2, TMU_NEG );			
		tmuxstop	( DCHAN2 + 8*site, rising_edge, TMU_POS, 0 ); 
		lwait (2 MSEC);
		tmuarm( );
		//dssforcems(DSS_ALL_ACTIVE_SITES, "x0xx xxxx");		
		sp100set ( GP_OUT_SPU, SP_DRV_16BIT, 0, SP_30V, SP_100MA );
		lwait (2 MSEC);
		bemf_delay_rising = tmumt	( TMUREAD_TIME );		//nsec
		msLogResult( site, DSIndex,	bemf_delay_rising-150);	//fudge factor

		tmuxstart	( DCHAN6 + 8*site, vbb/2, TMU_POS );			
		tmuxstop	( DCHAN2 + 8*site, falling_edge, TMU_NEG, 0 ); 
		tmuarm( );
		//dssforcems(DSS_ALL_ACTIVE_SITES, "x1xx xxxx");		
		sp100set ( GP_OUT_SPU, SP_DRV_16BIT, vbb+1, SP_30V, SP_100MA );
		lwait (2 MSEC);
		bemf_delay_falling = tmumt	( TMUREAD_TIME );		//nsec
		msLogResult( site, DSIndex+1,	bemf_delay_falling);

	}					
	DSIndex+=2;
	SetSubTestNumber( SubTestNmbr[DSIndex] );
	if fastBin()	return( msSiteStat( MS_ALL ) );

	if(characterization)
	{
		//vbb comp delays
		mbits.set(
				FF1_DCHAN_o, 
				FF2_DCHAN_c,
				OUTB_APU_c,
				OUTC_APU_c);	
		lwait(2 MSEC);

		rising_edge=0.5;
		falling_edge=1.4;

		//OUTA
		sp100set ( GP_OUT_SPU, SP_OFF, vbb, SP_30V, SP_100MA );
		apu12set( GP_OUTA_APU, APU12_OFF, vbb/2, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
		apu12set( GP_OUTB_APU, APU12_FV, vbb/2, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
		apu12set( GP_OUTC_APU, APU12_FV, vbb/2, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
		
		mbits.set(
				OUTC_SPU_o,
				OUTA_APU_o,
				OUTA_SPU_c);			
		lwait(2 MSEC);

		sp100set ( GP_OUT_SPU, SP_DRV_16BIT, 0, SP_30V, SP_100MA );
		//apu12set( GP_OUTC_APU, APU12_FV, vbb/2, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
		lwait(2 MSEC);

		FOR_EACH_SITE( site )
			payload[site] = TESTMODE_ENABLE | DISABLE_LOCK | TC_HYST_EN | TC_BEMF_TEST | MUXA_BEMF_Z_A_RISING;
		serial_write( TEST_CNTRL_1, payload, 2 );

		//rising
		sp100set ( GP_OUT_SPU, SP_DRV_16BIT, 0, SP_30V, SP_100MA );
		lwait (8 MSEC);

		FOR_EACH_SITE( site )	
		{
			sp100set ( GP_OUT_SPU, SP_DRV_16BIT, 0, SP_30V, SP_100MA );
			tmuxstart	( DCHAN4 + 8*site, vbb*0.9, TMU_POS );			
			tmuxstop	( DCHAN2 + 8*site, rising_edge, TMU_POS, 0 ); 
			lwait (2 MSEC);
			tmuarm( );
			sp100set ( GP_OUT_SPU, SP_DRV_16BIT, vbb+1, SP_30V, SP_100MA );
			lwait (2 MSEC);
			vbbcomp_delay_rising = tmumt	( TMUREAD_TIME );		//nsec
			msLogResult( site, DSIndex,	vbbcomp_delay_rising-100);

			tmuxstart	( DCHAN4 + 8*site, vbb*0.9, TMU_NEG );			
			tmuxstop	( DCHAN2 + 8*site, falling_edge, TMU_NEG, 0 ); 
			tmuarm( );
			sp100set ( GP_OUT_SPU, SP_DRV_16BIT, 0, SP_30V, SP_100MA );
			lwait (2 MSEC);
			vbbcomp_delay_falling = tmumt	( TMUREAD_TIME );		//nsec
			msLogResult( site, DSIndex+1,	vbbcomp_delay_falling);
		}					
		DSIndex+=2;
		SetSubTestNumber( SubTestNmbr[DSIndex] );
		if fastBin()	return( msSiteStat( MS_ALL ) );

		//falling
		FOR_EACH_SITE( site )
			payload[site] = TESTMODE_ENABLE | DISABLE_LOCK | TC_HYST_EN | TC_BEMF_TEST | MUXA_BEMF_Z_A_FALLING;
		serial_write( TEST_CNTRL_1, payload, 2 );

		sp100set ( GP_OUT_SPU, SP_DRV_16BIT, vbb+1, SP_30V, SP_100MA );
		lwait (2 MSEC);

		FOR_EACH_SITE( site )	
		{
			sp100set ( GP_OUT_SPU, SP_DRV_16BIT, vbb+1, SP_30V, SP_100MA );
			tmuxstart	( DCHAN4 + 8*site, vbb*0.1, TMU_NEG );			
			tmuxstop	( DCHAN2 + 8*site, rising_edge, TMU_POS, 0 ); 
			lwait (2 MSEC);
			tmuarm( );
			sp100set ( GP_OUT_SPU, SP_DRV_16BIT, 0, SP_30V, SP_100MA );
			lwait (2 MSEC);
			vbbcomp_delay_rising = tmumt	( TMUREAD_TIME );		//nsec
			msLogResult( site, DSIndex,	vbbcomp_delay_rising-100);

			tmuxstart	( DCHAN4 + 8*site, vbb*0.1, TMU_POS );			
			tmuxstop	( DCHAN2 + 8*site, falling_edge, TMU_NEG, 0 ); 
			tmuarm( );
			sp100set ( GP_OUT_SPU, SP_DRV_16BIT, vbb+1, SP_30V, SP_100MA );
			lwait (2 MSEC);
			vbbcomp_delay_falling = tmumt	( TMUREAD_TIME );		//nsec
			msLogResult( site, DSIndex+1,	vbbcomp_delay_falling);

		}					
		DSIndex+=2;
		SetSubTestNumber( SubTestNmbr[DSIndex] );
		if fastBin()	return( msSiteStat( MS_ALL ) );


		//OUTB	
		sp100set ( GP_OUT_SPU, SP_OFF, 0, SP_30V, SP_100MA );
		apu12set( GP_OUTB_APU, APU12_OFF, vbb/2, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
		////apu12set( GP_OUTC_APU, APU12_FV, vbb/2, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
		////
		mbits.set(
				OUTA_SPU_o,
				OUTB_APU_o,
				OUTB_SPU_c,
				OUTA_APU_c);			
		lwait(2 MSEC);

		apu12set( GP_OUTA_APU, APU12_FV, vbb/2, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
		lwait(2 MSEC);

		FOR_EACH_SITE( site )
			payload[site] = TESTMODE_ENABLE | DISABLE_LOCK | TC_HYST_EN | TC_BEMF_TEST | MUXA_BEMF_Z_B_RISING;
		serial_write( TEST_CNTRL_1, payload, 2 );

		//rising
		//dssforcems(DSS_ALL_ACTIVE_SITES, "0xxx xxxx");		
		sp100set ( GP_OUT_SPU, SP_DRV_16BIT, 0, SP_30V, SP_100MA );
		lwait (8 MSEC);

		FOR_EACH_SITE( site )	
		{
			//dssforcems(DSS_ALL_ACTIVE_SITES, "0xxx xxxx");	
			sp100set ( GP_OUT_SPU, SP_DRV_16BIT, 0, SP_30V, SP_100MA );
			tmuxstart	( DCHAN7 + 8*site, vbb*0.9, TMU_POS );			
			tmuxstop	( DCHAN2 + 8*site, rising_edge, TMU_POS, 0 ); 
			lwait (2 MSEC);
			tmuarm( );
			sp100set ( GP_OUT_SPU, SP_DRV_16BIT, vbb+1, SP_30V, SP_100MA );
			lwait (2 MSEC);
			vbbcomp_delay_rising = tmumt	( TMUREAD_TIME );		//nsec
			msLogResult( site, DSIndex,	vbbcomp_delay_rising-100);

			tmuxstart	( DCHAN7 + 8*site, vbb*0.9, TMU_NEG );			
			tmuxstop	( DCHAN2 + 8*site, falling_edge, TMU_NEG, 0 ); 
			tmuarm( );
			//dssforcems(DSS_ALL_ACTIVE_SITES, "0xxx xxxx");		
			sp100set ( GP_OUT_SPU, SP_DRV_16BIT, 0, SP_30V, SP_100MA );
			lwait (2 MSEC);
			vbbcomp_delay_falling = tmumt	( TMUREAD_TIME );		//nsec
			msLogResult( site, DSIndex+1,	vbbcomp_delay_falling);

		}					
		DSIndex+=2;
		SetSubTestNumber( SubTestNmbr[DSIndex] );
		if fastBin()	return( msSiteStat( MS_ALL ) );


		FOR_EACH_SITE( site )
			payload[site] = TESTMODE_ENABLE | DISABLE_LOCK | TC_HYST_EN | TC_BEMF_TEST | MUXA_BEMF_Z_B_FALLING;
		serial_write( TEST_CNTRL_1, payload, 2 );

		//falling
		sp100set ( GP_OUT_SPU, SP_DRV_16BIT, vbb+1, SP_30V, SP_100MA );
		lwait (8 MSEC);

		FOR_EACH_SITE( site )	
		{
			sp100set ( GP_OUT_SPU, SP_DRV_16BIT, vbb+1, SP_30V, SP_100MA );
			tmuxstart	( DCHAN7 + 8*site, vbb*0.1, TMU_NEG );			
			tmuxstop	( DCHAN2 + 8*site, rising_edge, TMU_POS, 0 ); 
			lwait (2 MSEC);
			tmuarm( );
			//dssforcems(DSS_ALL_ACTIVE_SITES, "0xxx xxxx");		
			sp100set ( GP_OUT_SPU, SP_DRV_16BIT, 0, SP_30V, SP_100MA );
			lwait (2 MSEC);
			vbbcomp_delay_rising = tmumt	( TMUREAD_TIME );		//nsec
			msLogResult( site, DSIndex,	vbbcomp_delay_rising-100);

			tmuxstart	( DCHAN7 + 8*site, vbb*0.1, TMU_POS );			
			tmuxstop	( DCHAN2 + 8*site, falling_edge, TMU_NEG, 0 ); 
			tmuarm( );
			sp100set ( GP_OUT_SPU, SP_DRV_16BIT, vbb+1, SP_30V, SP_100MA );
			lwait (2 MSEC);
			vbbcomp_delay_falling = tmumt	( TMUREAD_TIME );		//nsec
			msLogResult( site, DSIndex+1,	vbbcomp_delay_falling);

		}					
		DSIndex+=2;
		SetSubTestNumber( SubTestNmbr[DSIndex] );
		if fastBin()	return( msSiteStat( MS_ALL ) );


		//OUTC
		////apu12set( GP_OUTA_APU, APU12_FV, vbb/2, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
		apu12set( GP_OUTC_APU, APU12_OFF, vbb/2, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
		sp100set ( GP_OUT_SPU, SP_OFF, 0, SP_30V, SP_100MA );

		mbits.set(
				OUTB_SPU_o,
				OUTC_SPU_c,
				OUTC_APU_o,
				OUTB_APU_c);			
		lwait(2 MSEC);

		apu12set( GP_OUTB_APU, APU12_FV, vbb/2, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
		lwait(2 MSEC);

		//rising
		FOR_EACH_SITE( site )
			payload[site] = TESTMODE_ENABLE | DISABLE_LOCK | TC_HYST_EN | TC_BEMF_TEST | MUXA_BEMF_Z_C_RISING;
		serial_write( TEST_CNTRL_1, payload, 2 );

		//dssforcems(DSS_ALL_ACTIVE_SITES, "x0xx xxxx");		
		sp100set ( GP_OUT_SPU, SP_DRV_16BIT, 0, SP_30V, SP_100MA );
		lwait (8 MSEC);

		FOR_EACH_SITE( site )	
		{
			sp100set ( GP_OUT_SPU, SP_DRV_16BIT, 0, SP_30V, SP_100MA );
			tmuxstart	( DCHAN6 + 8*site, vbb*0.9, TMU_POS );			
			tmuxstop	( DCHAN2 + 8*site, rising_edge, TMU_POS, 0 ); 
			lwait (2 MSEC);
			tmuarm( );
			sp100set ( GP_OUT_SPU, SP_DRV_16BIT, vbb+1, SP_30V, SP_100MA );
			lwait (2 MSEC);
			vbbcomp_delay_rising = tmumt	( TMUREAD_TIME );		//nsec
			msLogResult( site, DSIndex,	vbbcomp_delay_rising-100);

			tmuxstart	( DCHAN6 + 8*site, vbb*0.9, TMU_NEG );			
			tmuxstop	( DCHAN2 + 8*site, falling_edge, TMU_NEG, 0 ); 
			tmuarm( );
			sp100set ( GP_OUT_SPU, SP_DRV_16BIT, 0, SP_30V, SP_100MA );
			lwait (2 MSEC);
			vbbcomp_delay_falling = tmumt	( TMUREAD_TIME );		//nsec
			msLogResult( site, DSIndex+1,	vbbcomp_delay_falling);

		}					
		DSIndex+=2;
		SetSubTestNumber( SubTestNmbr[DSIndex] );
		if fastBin()	return( msSiteStat( MS_ALL ) );


		//falling
		FOR_EACH_SITE( site )
			payload[site] = TESTMODE_ENABLE | DISABLE_LOCK | TC_HYST_EN | TC_BEMF_TEST | MUXA_BEMF_Z_C_FALLING;
		serial_write( TEST_CNTRL_1, payload, 2 );

		sp100set ( GP_OUT_SPU, SP_DRV_16BIT, vbb+1, SP_30V, SP_100MA );
		lwait (8 MSEC);

		FOR_EACH_SITE( site )	
		{
			sp100set ( GP_OUT_SPU, SP_DRV_16BIT, vbb+1, SP_30V, SP_100MA );
			tmuxstart	( DCHAN6 + 8*site, vbb*0.1, TMU_NEG );			
			tmuxstop	( DCHAN2 + 8*site, rising_edge, TMU_POS, 0 ); 
			lwait (2 MSEC);
			tmuarm( );
			sp100set ( GP_OUT_SPU, SP_DRV_16BIT, 0, SP_30V, SP_100MA );
			lwait (2 MSEC);
			vbbcomp_delay_rising = tmumt	( TMUREAD_TIME );		//nsec
			msLogResult( site, DSIndex,	vbbcomp_delay_rising-100);

			tmuxstart	( DCHAN6 + 8*site, vbb*0.1, TMU_POS );			
			tmuxstop	( DCHAN2 + 8*site, falling_edge, TMU_NEG, 0 ); 
			tmuarm( );
			sp100set ( GP_OUT_SPU, SP_DRV_16BIT, vbb+1, SP_30V, SP_100MA );
			lwait (2 MSEC);
			vbbcomp_delay_falling = tmumt	( TMUREAD_TIME );		//nsec
			msLogResult( site, DSIndex+1,	vbbcomp_delay_falling);

		}					
		DSIndex+=2;
		SetSubTestNumber( SubTestNmbr[DSIndex] );
		if fastBin()	return( msSiteStat( MS_ALL ) );

		sp100set ( GP_OUT_SPU, SP_OFF, 0, SP_30V, SP_100MA );
		apu12set( GP_OUTA_APU, APU12_OFF, vbb/2, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
		apu12set( GP_OUTB_APU, APU12_OFF, vbb/2, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
		apu12set( GP_OUTC_APU, APU12_OFF, vbb/2, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
		lwait(2 MSEC);

		dssdrvlevel	( DSS_VPAIR0,	2.85, 0.0);	
		cbitopen (OUTA_TO_PIN16, OUTB_TO_PIN23, OUTC_TO_PIN26 );
		mbits.set(OUTA2_DCHAN_o, OUTB2_DCHAN_o, OUTC2_DCHAN_o, FF1_DCHAN_o, FF2_DCHAN_o);		
		lwait(2 MSEC);
	}
	else
	{
		DSIndex+=12;
		SetSubTestNumber( SubTestNmbr[DSIndex] );
	}
	///////////
	// CLEAN UP
	///////////

	mclkmode(MCLK_CH0,MCLK_CLOCK,200,0); //clock to 100khz
	apu12adcmode( awg_apu[OutC], APU12_ADC_OFF, 1 );																				
	
	vbbmpu	= false;

	FOR_EACH_SITE( site )
		payload[site] = TC2_DRV_OUT_CNTRL ;	//tri-states outputs
	serial_write( TEST_CNTRL_2, payload, 2 );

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

	sp100set ( GP_OUT_SPU, SP_OFF, 0, SP_30V, SP_100MA );
	apu12set( GP_OUTA_APU, APU12_OFF, vbb/2, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	apu12set( GP_OUTB_APU, APU12_OFF, vbb/2, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	apu12set( GP_OUTC_APU, APU12_OFF, vbb/2, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );

	apu12set( GP_CTAP_APU, APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	sp100set ( GP_VCP_SPU, SP_OFF, 7.1, SP_30V, SP_10MA );

	apu12set( GP_PU_APU, APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );		//NFLT pullup
	lwait ( 500 );

	//leave these QMS on for Vbb_comps
	//qmsset( GP_FF1_QMS, QMS_OFF, QMS_100KHZ );	// NFLT 								
	//qmsadcmode( GP_FF1_QMS, QMS_ADC_OFF );

	mpuset ( GP_VBB_MPU, MPU_FV_LO_CHAN, MPU_120V_40MA, 5, 0.020, -0.002 );  // to prevent overshoot
	lwait ( 250 );
	mpuset ( GP_VBB_MPU, MPU_FV_LO_CHAN, MPU_120V_40MA, 0, 0.020, -0.002 );  
	lwait (1 MSEC);
	mpuset ( GP_VBB_MPU, MPU_OFF, MPU_120V_40MA, 0.0, 0.020, -0.002 );

	alarmset (  ALARM_OVERRANGE, ON );

	mbits.set(	VBB1_MPU_o,
				
				PWM_DCHAN_o,
				FG_DCHAN_o,
				FF1_DCHAN_o,

				VCP_SPU_o,
				VBB2_SPU_LO_o,
				_SPUB_GND_o,

				PULLUP_APU_o,	//left on from uvlo.cpp
				FF1_QMS_o,		//left on from uvlo.cpp
				CTAP_APU_o,		
				
				OUTA_SPU_o,
				OUTB_SPU_o,
				OUTC_SPU_o,

				OUTA2_DCHAN_o,
				OUTB2_DCHAN_o,
				OUTC2_DCHAN_o,

				OUTA_APU_o,
				OUTB_APU_o,
				OUTC_APU_o	);	// spu0 l (cbit 8 open defaults to SA)	

	cbitopen (OUTA_TO_PIN16, OUTB_TO_PIN23, OUTC_TO_PIN26, FF2_TO_PULLUP);
	lwait ( 2 MSEC );

	bemf_test_time = ltime(0);

	return( msSiteStat( MS_ALL ) ); // Return w/status

} // END_ETS_PRGFLOW_FUNC



/*=============================================================================================

FUNCTION:			SPI_setup_BEMF_TM_only( int bemf_tm_sel )
				
DESCRIPTION:		Run serial port commands to set up test modes for BEMF test mode selection
					(rise or fall & output choice). 

==============================================================================================*/
void	SPI_setup_BEMF_TM_only (int bemf_tm_sel)
{
	int site;

	FOR_EACH_SITE( site )																	
		payload[site] = bemf_tm_sel;					
	serial_write( TEST_MUX, payload, 2 );

}
/*=============================================================================================

FUNCTION:			SPI_setup( int bemf_tm_sel, int bemf_hyst_sel)
				
DESCRIPTION:		Run serial port commands to set up test modes for BEMF hyst selection,
					and BEMF test mode selection (rise or fall & output choice). 

==============================================================================================*/
void	SPI_setup( int bemf_tm_sel, int bemf_hyst_sel)
{
	int site;

	//FOR_EACH_SITE( site )
	//	payload[site] = TESTMODE_ENABLE | DISABLE_LOCK | TC_BEMF_TEST ;
	//serial_write( TEST_CNTRL_1, payload, 2 );

	FOR_EACH_SITE( site )																	
		payload[site] = bemf_hyst_sel;			
	serial_write( SHADOW_DIGITAL_TRIM_1, payload, 2 );

	FOR_EACH_SITE( site )																	
		payload[site] = bemf_tm_sel;			
	serial_write( TEST_CNTRL_1, payload, 2 );

}

/*=============================================================================================

FUNCTION:			RAIDEplot( char* dataname1, char* dataname2, int awg_pts )
				
DESCRIPTION:		Plot RAIDE data 

==============================================================================================*/
void RAIDEplot( char* dataname1, char* dataname2, int awg_pts )
{
	if (which_plots[BEMF_Plots])
	{
		dsp_dsptohost( dataname1, dataname1, 1, awg_pts );	//BEMF_CAPT
		dsp_dsptohost( dataname2, dataname2, 1, awg_pts );	//BEMF_MV
		
		plotoverlaytitles( "BEMF Vbb 4V, 12V", "Time" );
		plotoverlay( dataname1,	ADD_OVERLAY );
		plotoverlay( dataname2,	SHOW_OVERLAY );
	}

}
/*=============================================================================================

FUNCTION:			RAIDEplot1( char* dataname1, char* dataname2, int awg_pts, char* text, char* out)
				
DESCRIPTION:		Plot RAIDE data, but in this case data2 comes from adc source 

==============================================================================================*/
void RAIDEplot1( char* dataname1, char* dataname2, int awg_pts, char* text, char* out )
{
	if (which_plots[BEMF_Plots])
	{
		char title[40];
		sprintf(title,out); 
		strcat(title, text);
		dsp_dsptohost( dataname1, dataname1, 1, awg_pts );	//BEMF_CAPT
		plotoverlaytitles( title, "Time" );
		plotoverlay( dataname1,	ADD_OVERLAY );
		plotoverlay( dataname2,	SHOW_OVERLAY );
	}

}

#include	"includes.h"

// Test Function: TSD
ETS_PRGFLOW_FUNC TSD( int DSIndex, LPCTSTR TestLabel )
{	

	int _DSIndex = DSIndex;
	char* testName = ConvertTestLabeltoChar(TestLabel);

	SetTestNumber( TestNmbr[DSIndex] );
    SetSubTestNumber( SubTestNmbr[DSIndex] );

	if( location == PROBETEST && probe_pass == POSTBAKE )
		return		( msSiteStat( MS_ALL ) ); 

	CPP_TT_LOGGING_v2(1, 1, _DSIndex,testName); //start TestTime Logging

	if (0)        //GetUserSwitch(GP5) )
	{
		lwait(1000 MS);
	}

	RESULTS_STR	vambient[NUM_SITES],
				vambient_diag[NUM_SITES],
				imax[NUM_SITES],
				vtripHI[NUM_SITES],
				vtripLO[NUM_SITES],
				//tsd_v_2XI[NUM_SITES],
				tsd_I[NUM_SITES],
				TSD_Pre [ NUM_SITES ];

	ACCUMULATOR_STR		accum_HI[NUM_SITES],
						accum_LO[NUM_SITES];
						//tsd_force[NUM_SITES];

	double		conversion_factor_tsd = -0.00392,	// V per degree C, two diode stack
				conversion_factor_twarn = -0.00392,	// V per degree C, two diode stack
				tambient,
				vtripHys[NUM_SITES],
				HI_temp[NUM_SITES],
				LO_temp[NUM_SITES],
				Hys_temp[NUM_SITES],
				TSD_array_rise[NUM_SITES][4],
				target = 175,
				best_fit[NUM_SITES],
				vbb,
				//rmux[NUM_SITES],
				tsd_v_adj,
				tmep_deg_C[NUM_SITES];

	int			avg = 2,
				site, i, j, start, stop,
				code[NUM_SITES],
				n, o, p ,q,
				MinSite_TSD,
				MaxSite_TSD;	
	
	Min_Site_TSD = 999 ,
	Max_Site_TSD = 0;

	lwait (100 MS); 
	if( stop_on_break )
		lwait(1 );

	cbitopen( C51_QMS_MUX,
			  C35_APU_to_SAL_or_CS2P );

	lwait(3 MS);	// Let things settle

	if( location == PACKAGETEST )
	{
		cbitclose(	C1_APU_to_STR_SDI_SCK_or_CS1M_CS2M_CP2 );
	}
	else
	{
		cbitopen(	C1_APU_to_STR_SDI_SCK_or_CS1M_CS2M_CP2 );

	}

	cbitclose(	C31_AMP_INPUTS_to_GND_DIV_or_APU,
				C0_APU_to_DIAG_or_CS1P,
				C11_2p2UF_to_BLEEDER_or_VREG,
				C7_2p2UF_to_BLEEDER_or_VBB ); 
	lwait(3 MS );

	vbb =	VBB_NOM;		//set to a level where Vreg is in Buck mode and CP is off
	sp100set( SPU3_UP4_VBB_S1_GP, SP_FV, vbb, SP_100V, SP_100MA );
	
	// Using QMS on SDO (testmode out)
	qmsset		( QMS0_GP, QMS_10V, QMS_100KHZ );
	qmsadcmode	( QMS0_GP, QMS_ADC12 );

	///////////////////////////////////////////
	//	                         H H H
	//	                         A B C  R
	//	                       E |L|L|L S
	//                         N |A|B|C T
	dpinforce("ParallelPins", "- ------ 1", 5.0, DIG_LO, MS_ALL );	
	lwait(2 MS );

	FOR_EACH_SITE( site )
	{
		payload[site] = VRG_8V | VPT_PHASE_DEFAULT /*| VIO_setting*/;	//set VIO to CAS level
	}
	serial_write( CONFIG_6, payload, CUSTOMER_WRITE, MCU_NOANALOG );
	
	mask_all_faults();

	FOR_EACH_SITE( site )
	{
		payload[site] = 0x0;				
	}
	serial_write( 0x08, payload, CUSTOMER_WRITE );	//write to config 8, default 0s, this reads the status register to clear any latched faults

	/*********************** Use testmode to measure TSD on SAL  *********************/
	//Testmode Access
	cbitopen( C1_APU_to_STR_SDI_SCK_or_CS1M_CS2M_CP2 );
	lwait(3 MS);

	apu12set( APU20_SDI_CS2M_GP , APU12_FV, V_TM, APU_10V, APU12_100MA, PIN_TO_VI );
	lwait(2 MS);

	apu12set( APU20_SDI_CS2M_GP , APU12_FV, 0, APU_10V, APU_10MA, PIN_TO_VI );
	lwait(2 MS); 

	apu12set( APU20_SDI_CS2M_GP , APU12_OFF, 0, APU_10V, APU_10MA, PIN_TO_VI );
	lwait(2 MS); 

	cbitclose( C1_APU_to_STR_SDI_SCK_or_CS1M_CS2M_CP2 );
	lwait(3 MS);

	Test_Mode_Key();	// unlock the test mode registers
	lwait(2 MS); 

	FOR_EACH_SITE( site )
	{
		payload[site] = 0x210;	//TSD on DIAG and ESF=1		
	}
	serial_write( CONTROL, payload, CUSTOMER_WRITE );

	FOR_EACH_SITE( site )
	{
		payload[site] = en_ATB | ANA_TMUX_TSD;	//mux out the TSD on SAL		
	}
	serial_write( TM_R27, payload, TEST_WRITE );

	lwait(2 MS );
	////////////////////////////////////////////////////////////
	// Need to determine at which temp we are at
	////////////////////////////////////////////////////////////
	//tsd_v_adj = 2 * Vt * ln( ITSD/(2*ITSD) )	--> constant 2 for 2 diodes, Vt is the diode constant at a given temp, ITSD/(2*ITSD) is difference between two current levels
	//tsd_v_adj = 2 * kT/q * ln( 1/2 )			--> simplified equation, Vt=kT/q, ITSD cancels out leaving 1/2
	//											--> k = Botlzmann's Constant --> 1.38E-23
	//											--> T = Temperature in Kelvin
	//											--> q = Electron Charge --> 1.60E-19

	if (temperature == ROOM)
	{
		conversion_factor_tsd	=	-0.00392;
		conversion_factor_twarn =	-0.00392;

		tsd_v_adj = 35.6E-3;

		if( Handler2Use == RASCO2000)//MT9510 )
			tambient = 25.0;	//handler runs a little warm
		else
			tambient = 25.0;
	}
	else if (temperature == HOT)
	{
		conversion_factor_tsd	=	-0.003826;
		conversion_factor_twarn =	-0.004000;
		
		tambient = 152.0;

		tsd_v_adj = 50.8E-3;

	}
	else if (temperature == COLD)
	{
		conversion_factor_tsd	=	-0.00392;
		conversion_factor_twarn =	-0.00392;
		tambient = -42.0;

		tsd_v_adj = 27.6E-3;

	}

	////////////////////////////////////////////////////////////
	// First measure the tsd ambient voltage
	////////////////////////////////////////////////////////////
	lwait(2 MS);
	qmsset( QMS2_GP, QMS_5V, QMS_100KHZ );	//diag

	apu12set( APU16_SAL_CS2P_GP, APU12_FI, -0.000, APU12_10V, APU12_100UA, APU12_PIN_TO_VI );	//SAL
	lwait(3 MS);
	apu12mv	( APU16_SAL_CS2P_GP, 42, 10 );
	groupgetresults(vambient, NUM_SITES);
	groupgetresults(TSD_Pre, NUM_SITES);
	msLogResultAll( DSIndex++, vambient, NUM_SITES);
	
	qmsmv( QMS2_GP, QMS_PREC, 21, 5 );
	groupgetresults(vambient_diag, NUM_SITES);
	msLogResultAll( DSIndex++, vambient_diag, NUM_SITES);

	FOR_EACH_SITE( site )
	{
		vambient_diag[site].value -= vambient[site].value;
		msLogResult(site, DSIndex, vambient_diag[site].value );
	}
	DSIndex++;
	SetSubTestNumber( SubTestNmbr[DSIndex] );
	qmsset( QMS2_GP, QMS_OFF, QMS_100KHZ );	//diag

	FOR_EACH_SITE(site)
	{
		tmep_deg_C[site] = (vambient[site].value - 1.440) / conversion_factor_tsd;
		msLogResult(site, DSIndex, tmep_deg_C[site] );
	}
	DSIndex++;
	SetSubTestNumber( SubTestNmbr[DSIndex] );

	////////////////////////////////////////////////////////////////////////////////////////////
	///////////////////     Lessons Learned: Site RTM - Site Shift Alarm    ///////////////////
	////////////////////////////////////////////////////////////////////////////////////////////

	if( (location==PACKAGETEST && temperature==HOT && limits==FT_LIMITS)||
		force_trim_pass ) 	
	{
		FOR_EACH_SITE(site)
			{
				if ( TSD_Pre[site].value < 1.05 && TSD_Pre[site].value > 0.75 )// 
				{
						if(site == 0) arr_TSD [0][u1] = TSD_Pre[0].value;
						if(site == 1) arr_TSD [1][u2] = TSD_Pre[1].value; 
						if(site == 2) arr_TSD [2][u3] = TSD_Pre[2].value; 
						if(site == 3) arr_TSD [3][u4] = TSD_Pre[3].value; 

						iteration_TSD[site]++;
						
							if(site == 0) u1++;
							if(site == 1) u2++;
							if(site == 2) u3++;
							if(site == 3) u4++;
							
						if (iteration_TSD[site] > loopSiteRTM)
								{
								if(site == 0)
								{for (n= 0; n<loopSiteRTM; n++)
								{
								step_val_TSD [0].value += arr_TSD [0][n]; //init TSD_PRE Room, for math of shift site, retest every 200
								ave_step_TSD [0] .value = step_val_TSD [0].value/loopSiteRTM; //average TSD_PRE Room, for math of shift site, retest every 200
								}}
				
								if(site == 1)
								{for (o= 0; o<loopSiteRTM; o++)
								{
								step_val_TSD[1].value += arr_TSD[1][o]; //init TSD_PRE Room, for math of shift site, retest every 200
								ave_step_TSD [1].value = step_val_TSD [1].value/loopSiteRTM; //average TSD_PRE Room, for math of shift site, retest every 200
								}}

								if(site == 2)
								{for (p= 0; p<loopSiteRTM; p++)
								{
								step_val_TSD [2].value += arr_TSD [2][p]; //init TSD_PRE Room, for math of shift site, retest every 200
								ave_step_TSD [2].value = step_val_TSD [2].value/loopSiteRTM; //average TSD_PRE Room, for math of shift site, retest every 200
								}}

								if(site == 3)
								{for (q= 0; q<loopSiteRTM; q++)
								{
								step_val_TSD [3].value += arr_TSD [3][q]; //init TSD_PRE Room, for math of shift site, retest every 200
								ave_step_TSD [3].value = step_val_TSD[3].value/loopSiteRTM; //average TSD_PRE Room, for math of shift site, retest every 200
								}}
			
								if (u1 == loopSiteRTM) u1 = 0;
								if (u2 == loopSiteRTM) u2 = 0;
								if (u3 == loopSiteRTM) u3 = 0;
								if (u4 == loopSiteRTM) u4 = 0;


							if(ave_step_TSD [site].value < Min_Site_TSD )
								{
								Min_Site_TSD = ave_step_TSD [site].value;
								if (site == 0) MinSite_TSD  = 1;
								if (site == 1) MinSite_TSD  = 2;
								if (site == 2) MinSite_TSD  = 3;
								if (site == 3) MinSite_TSD  = 4;
				
								}
							if(ave_step_TSD [site].value > Max_Site_TSD )
								{
								Max_Site_TSD  = ave_step_TSD [site].value;
								if (site == 0) MaxSite_TSD  = 1;
								if (site == 1) MaxSite_TSD  = 2;
								if (site == 2) MaxSite_TSD  = 3;
								if (site == 3) MaxSite_TSD  = 4;
					
								}
		
							Shift_Site_TSD  = (Max_Site_TSD  - Min_Site_TSD );

							if(site ==0)	step_val_TSD [0].value = 0;
							if(site ==1)	step_val_TSD [1].value = 0;
							if(site ==2)	step_val_TSD [2].value = 0;
							if(site ==3)	step_val_TSD [3].value = 0;
						}
						

					if (Shift_Site_TSD > 0.05 ) // 4.5mV per perfomance on bad contact socket validation
					{
						etsMessageBox("CALL THE ATTENTION OF TPE/MPE!!! SITE TO SITE SHIFT HAS BEEN DETECTED [TSD_PRE], Please perform setup validation [e.g Contact/Tester Resource Diag/Cal]. Thank you!",MB_OK);
					}
				}
			}	
		}

	///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

	////////////////////////////////////////////////////////////
	// measure the tsd max current by forcing 0V on TMUX
	////////////////////////////////////////////////////////////
	apu12set( APU16_SAL_CS2P_GP, APU12_FV, 0.0, APU12_10V, APU12_100UA, APU12_PIN_TO_VI );
	lwait(3 MS);
	apu12mi	( APU16_SAL_CS2P_GP, APU12_MI_1X, 21, 10 );	
	groupgetresults(imax, NUM_SITES);

	msScaleDataAll(1E3, imax, NUM_SITES);	// convert from mA to uA
	msLogResultAll( DSIndex++, imax, NUM_SITES);
	if(fastBin()) return( msSiteStat( MS_ALL ) );
	
	apu12set	( APU16_SAL_CS2P_GP, APU12_OFF, 0.0, APU12_10V, APU12_100UA, APU12_PIN_TO_VI );

	lwait(2 MS );
	FOR_EACH_SITE( site )
	{
		payload[site] = en_ATB | tm_frctsd;	//mux out the TSD stack on SAL and disable the diode stack current	
	}
	serial_write( TM_R27, payload, TEST_WRITE );

	lwait(2 MS );
	apu12set( APU16_SAL_CS2P_GP, APU12_FV, 0.0, APU12_10V, APU12_100UA, APU12_PIN_TO_VI );

	//////////////////////////////////////////////////////////////
	//// Rmux
	//////////////////////////////////////////////////////////////

	apu12set( APU16_SAL_CS2P_GP, APU12_FV, 0.0, APU12_10V, APU12_100UA, APU12_PIN_TO_VI );

	lwait(1 MS);
	apu12mi	( APU16_SAL_CS2P_GP, APU12_MI_1X, 21, 10 );	
	groupgetresults(imax, NUM_SITES);

	msScaleDataAll(1E3, imax, NUM_SITES);	// convert from mA to uA
	msLogResultAll( DSIndex++, imax, NUM_SITES);
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	apu12set	( APU16_SAL_CS2P_GP, APU12_OFF, USE_ACCUM, APU12_10V, APU12_100UA, APU12_PIN_TO_VI );

	if( (location==PACKAGETEST && temperature==HOT) ||
		force_trim_pass )
	{
		if( (limits==FT_LIMITS) || force_trim_pass ) 	
		{	
			lwait(2 MS );

			FOR_EACH_SITE( site )
			{
				if( part_data[site].CAS_num == 20222 || part_data[site].CAS_num == 20226 )
					payload[site] = 0x002;	//data to program	//5.0V IO
				else
					payload[site] = 0x000;	//data to program	//3.3V IO
			}
			serial_write( TM_R6, payload, TEST_WRITE );

			FOR_EACH_SITE( site )
			{
				payload[site] = trim_bypass0 | trim_bypass1 | trim_bypass2 | trim_bypass3;	//Enable trim simulations		
			}
			serial_write( TM_R10, payload, TEST_WRITE );

			FOR_EACH_SITE( site )
			{
				payload[site] = part_data[site].OSC_code<<1 | (part_data[site].VBG_trim & 0x0001)<<8;	//shift left account for parity bit
			}
			serial_write( TM_R4, payload, TEST_WRITE );

			FOR_EACH_SITE(site)
			{
				payload[site] = (part_data[site].VBG_trim & 0x0006);
			}
			serial_write( TM_R5, payload, TEST_WRITE );

			start=0;
			stop=6;
			lwait(2 MS );

		}
		else
		{

			start = 4;	//skip trim
			
			if( temperature == HOT )
				stop = 6;	
			else
				stop = 6;
			
			DSIndex += 25;
			SetSubTestNumber(SubTestNmbr[DSIndex]);
		}

		for( i=start; i<stop; i++ )	//0=pretrim, 1=Sim, 2=Sim, 3=Sim, 4=PostTrim, 5=Twarn
		{
			lwait(2 MS );

			if( i == 4 && start!=4 )
			{

				FOR_EACH_SITE( site )
				{
					for( j=0; j<4; j++ )
					{
						if( j==0 )
						{
							best_fit[site] = TSD_array_rise[site][0];
							code[site] = 0;
						}
						else
						{
							if( fabs( best_fit[site] - target ) > fabs( TSD_array_rise[site][j] - target ))
							{
								best_fit[site] = TSD_array_rise[site][j];
								code[site] = j;
							}
						}
					}
				}
				FOR_EACH_SITE( site )
				{
					payload[site] = part_data[site].OSC_code<<1 | (part_data[site].VBG_trim & 0x0001)<<8;	//shift left account for parity bit
				}
				serial_write( TM_R4, payload, TEST_WRITE );

				FOR_EACH_SITE(site)
				{
					payload[site] = (part_data[site].VBG_trim & 0x0006);
				}
				serial_write( TM_R5, payload, TEST_WRITE );
				
				FOR_EACH_SITE( site )
				{
					part_data[site].TSD_code = code[site];
					part_data[site].TSD_trim = code[site];
					msLogResult( site, DSIndex, code[site] );

					payload[site] = part_data[site].TSD_code<<3;	//shift left account for parity bit
				}
				DSIndex++;
				serial_write( TM_R6, payload, TEST_WRITE );
				if(fastBin()) return( msSiteStat( MS_ALL ) );
			}
			else if( i<4 )
			{
				FOR_EACH_SITE( site )
				{
					payload[site] = i<<3;	//shift left account for parity bit
				}
				serial_write( TM_R6, payload, TEST_WRITE );
			}
			////////////////////////////////////////////////////////////
			// Now measure the tsd current from 1V to 0.4 and back
			// to find the upper and lower threshold
			////////////////////////////////////////////////////////////

			FOR_EACH_SITE( site )
			{
				if( i < 5 )
					payload[site] = MUX_TSD_MONITOR | SDO_EN | MUX_ON_SDO;	//mux out the TSD signal on SDO
				else
					payload[site] = MUX_TWARN_MONITOR | SDO_EN | MUX_ON_SDO;	//mux out the TSD signal on SDO
			}
			serial_write( TM_R0, payload, TEST_WRITE );

			lwait(2 MS );

			if( i<5 )
			{	
				apu12set		( APU16_SAL_CS2P_GP, APU12_FVAWG, TSD_AWG_Data[0], APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
				apu12awgselect	( APU16_SAL_CS2P_GP, TSD_AWG );
			}		
			else
			{
				apu12set		( APU16_SAL_CS2P_GP, APU12_FVAWG, TWARN_AWG_Data[0], APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
				apu12awgselect	( APU16_SAL_CS2P_GP, TWARN_AWG );

			}
		
			apu12adcmode	( APU16_SAL_CS2P_GP, APU12_MI_1X, 1 );
			mcuconnect	(MCU_CH0, "GROUP%d, GROUP%d",APU16_SAL_CS2P_GP, QMS0_GP );
			
			lwait( 1 MS );

			mcurun( TSD_SEQ, MCU_NODIGITAL, 1);

			namearray( TSD_FAULT_OUT, NAMEARRAY_QMS_DSP, QMS0_GP,  1 );

			if( i<5)
				namearray( TSD_AWG, NAMEARRAY_APU12AWG, APU16_SAL_CS2P_GP, 1 );
			else
				namearray( TWARN_AWG, NAMEARRAY_APU12AWG, APU16_SAL_CS2P_GP, 1 );
			
			blockread( APU16_SAL_CS2P_GP, AWG_STEP_TSD);
			namearray( "TSD_I", NAMEARRAY_APU12ADC, APU16_SAL_CS2P_GP, 1 );
		
			////////////////////////////////////////////////////////////
			// Plotting stuff
			////////////////////////////////////////////////////////////
			if (which_plots[TSD_PLOTS])
			{
				dsp_dsptohost		( TSD_FAULT_OUT, TSD_FAULT_OUT, 1, AWG_STEP_TSD );
				sprintf				( buff, "TSW Thresholds");
				plotoverlaytitles	( buff, "Time");
				if( i<5 )
					plotoverlay			( TSD_AWG, ADD_OVERLAY);					// The TSD AWG pattern voltage
				else
					plotoverlay			( TWARN_AWG, ADD_OVERLAY);					// The TSD AWG pattern voltage
				plotoverlay			( "TSD_I", ADD_OVERLAY);					// The TSD AWG pattern voltage
				plotoverlay			( TSD_FAULT_OUT, SHOW_OVERLAY);				// The Digitized Fault voltage
			}
			mcuconnect	(MCU_CHLOFF, "GROUP%d, GROUP%d",APU16_SAL_CS2P_GP, QMS0_GP );
			dspwhereat(TSD_FAULT_OUT, 1, AWG_STEP_TSD/2, 3.3/2);	
			groupgetresults(vtripHI, NUM_SITES);

			dspwhereat(TSD_FAULT_OUT, AWG_STEP_TSD/2, AWG_STEP_TSD, 3.3/2);	
			groupgetresults(vtripLO, NUM_SITES);

			FOR_EACH_SITE(site)	// error checking for tsd awg results
			{
				if((vtripHI[site].value + avg > AWG_STEP_TSD/2) || (vtripHI[site].value - avg < 2))
					vtripHI[site].value = AWG_STEP_TSD/2 - avg;
				if((vtripLO[site].value + avg > AWG_STEP_TSD) || (vtripLO[site].value - avg < AWG_STEP_TSD/2+1))
					vtripLO[site].value = AWG_STEP_TSD - avg;

				////////////////////////////////////////////////////////
				// Average to reduce current noise, doesn't affect AWG V
				accum_HI[site].start = (int)(vtripHI[site].value - avg);
				accum_HI[site].stop = accum_HI[site].start + avg;
				accum_LO[site].start = (int)(vtripLO[site].value - avg);
				accum_LO[site].stop = accum_LO[site].start + avg;

			}
			/////////////////////////////////////////////
			// find v threshold and datalog
			groupsetaccumulator(accum_HI, NUM_SITES);
			if( i<5 )
				average(TSD_AWG, USE_ACCUM, USE_ACCUM);
			else
				average(TWARN_AWG, USE_ACCUM, USE_ACCUM);
		
			groupgetresults(vtripHI, NUM_SITES);
			
			average("TSD_I", USE_ACCUM, USE_ACCUM);
			groupgetresults(tsd_I, NUM_SITES);

			FOR_EACH_SITE(site)
			{
				msLogResult( site, DSIndex, vtripHI[site].value );

				if( i<5 )
					HI_temp[site] = tambient + ((vtripHI[site].value - vambient[site].value) / conversion_factor_tsd);
				else
					HI_temp[site] = ((vtripHI[site].value - 1.440) / conversion_factor_twarn);
			
				msLogResult( site, DSIndex+1, HI_temp[site] );
				if( i<4 )
					TSD_array_rise[site][i] = HI_temp[site];
			}
			DSIndex+=2;	
			if(fastBin()) return( msSiteStat( MS_ALL ) );

			/////////////////////////////////////////////
			// find v threshold and datalog
			groupsetaccumulator(accum_LO, NUM_SITES);
			if( i<5 )
				average(TSD_AWG, USE_ACCUM, USE_ACCUM);
			else
				average(TWARN_AWG, USE_ACCUM, USE_ACCUM);
			groupgetresults(vtripLO, NUM_SITES);
			
			average("TSD_I", USE_ACCUM, USE_ACCUM);
			groupgetresults(tsd_I, NUM_SITES);

			FOR_EACH_SITE(site)
			{
				msLogResult( site, DSIndex, vtripLO[site].value );

				if( i<5 )
					LO_temp[site] = tambient + ((vtripLO[site].value - vambient[site].value) / conversion_factor_tsd);
				else
					LO_temp[site] = ((vtripLO[site].value - 1.440) / conversion_factor_twarn);

				msLogResult( site, DSIndex+1, LO_temp[site] );
			}
			DSIndex+=2;	
			if(fastBin()) return( msSiteStat( MS_ALL ) );

			////////////////////////////////////////////////////////////////
			// Calculate & datalog stack voltage and temperature hysteresis
			FOR_EACH_SITE( site )
			{
				vtripHys[site] = vtripLO[site].value - vtripHI[site].value;
				msLogResult( site, DSIndex, vtripHys[site] );

				Hys_temp[site] = HI_temp[site] - LO_temp[site];
				msLogResult( site, DSIndex +1, Hys_temp[site] );
			}
			DSIndex+=2;	
			SetSubTestNumber( SubTestNmbr[DSIndex] );

			apu12set		( APU16_SAL_CS2P_GP, APU12_OFF, TSD_AWG_Data[0], APU12_3p6V, APU12_100UA, APU12_PIN_TO_VI );
		}
	}
	////////////////////////////////////////////////////////////
	// Cleanup
	////////////////////////////////////////////////////////////

	///////////////////////////////////////////
	//	                         H H H
	//	                         A B C  R
	//	                       E |L|L|L S
	//                         N |A|B|C T
	dpinforce("ParallelPins", "- ------ 0", 5.0, DIG_LO, MS_ALL );
	lwait(2 MS);
	
	//vbb =	VBB_MIN;		//set to a level where Vreg is in Buck mode and CP is off
	sp100setcapload( SPU3_UP4_VBB_S1_GP, SP_FV, 30, SP_100V, SP_100MA, 2 );
	lwait(2 MS);
	sp100setcapload( SPU3_UP4_VBB_S1_GP, SP_FV, 20, SP_100V, SP_100MA, 2 );
	lwait(2 MS);
	sp100setcapload( SPU3_UP4_VBB_S1_GP, SP_FV, 10, SP_100V, SP_100MA, 2 );
	lwait(2 MS);
	sp100setcapload( SPU3_UP4_VBB_S1_GP, SP_FV, 0, SP_100V, SP_100MA, 2 );
	lwait(3 MS);
	sp100setcapload( SPU3_UP4_VBB_S1_GP, SP_OFF, 0, SP_100V, SP_100MA, 2 );
	lwait(1 MS);

	qmsadcmode	( QMS0_GP, QMS_ADC_OFF );
	qmsset		( QMS0_GP, QMS_OFF, QMS_100KHZ );
	
	cbitclose(	C1_APU_to_STR_SDI_SCK_or_CS1M_CS2M_CP2 );		

	cbitclose(	C51_QMS_MUX );
	cbitopen(	C11_2p2UF_to_BLEEDER_or_VREG,
				C7_2p2UF_to_BLEEDER_or_VBB );
	lwait(3 MS);	// Let things settle
	
	////////////////////////////////////////////////////////////////////////////////////////////
	///////////////////     Lessons Learned: Site RTM - Site Shift Alarm  Logging   ///////////////////
	////////////////////////////////////////////////////////////////////////////////////////////

	if( (location==PACKAGETEST && temperature==HOT && limits==FT_LIMITS) ||
		force_trim_pass ) 	
	{
		SetSubTestNumber( SubTestNmbr[DSIndex] );
		FOR_EACH_SITE(site)
		{

			if (iteration_TSD[site] > loopSiteRTM)
			{
				msLogResult(site, DSIndex  , ave_step_TSD[site].value );
				msLogResult(site, DSIndex+1  , Min_Site_TSD);
				msLogResult(site, DSIndex+2  , Max_Site_TSD);
				msLogResult(site, DSIndex+3 , Shift_Site_TSD);
				msLogResult(site, DSIndex+4 , MaxSite_TSD);
				msLogResult(site, DSIndex+5 , MinSite_TSD);
			}	
		}
	}
	////////////////////////////////////////////////////////////////////////////////////////////

	CPP_TT_LOGGING_v2(1, 0, _DSIndex, testName); //stop TestTime Logging
	delete[] testName; testName = NULL; // Good practice to prevent dangling pointers.
	
	return( msSiteStat( MS_ALL ) );
} // END_ETS_PRGFLOW_FUNC



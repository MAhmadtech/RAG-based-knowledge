#include	"includes.h"

// Test Function: OCL_IPD
ETS_PRGFLOW_FUNC OCL_IPD( int DSIndex, LPCTSTR TestLabel )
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

	if (location == PROBETEST)
		return( msSiteStat( MS_ALL ) ); // Return w/status

	int oclsel_counter = 0,
	valid_index[NUM_SITES] = {1,1,1,1};

	ACCUMULATOR_STR	Accum[NUM_SITES];
	RESULTS_STR results[NUM_SITES];

	char	plot_buff [50] = "VDS Threshold for Ocl comparator, Ocl_sel = ";
  
	RESULTS_STR	vocl_results[NUM_SITES];


	if (location == PROBETEST)
		return( msSiteStat( MS_ALL ) ); // Return w/status

	int	output_loop, oclsel_loop, site;

	ULONG best_offset_code[NUM_SITES] = {0,0,0,0};

	double	trim_error[NUM_SITES] = {999,999,999,999};

	double	DAC_thresh_nominal[32] = {10.45, 20.51, 30.52, 40.58, 50.47, 60.54, 70.55, 80.62, 90.26, 100.30, 110.30, 120.40, 130.30, 140.40, 150.40, 160.50, 169.60, 179.70, 189.70, 199.80, 209.70, 219.70, 229.80, 
							239.80, 249.50, 259.60, 269.60, 279.70, 289.60, 299.60, 309.70, 319.70};

	double	DAC_ideal[32] = {18.28, 28.33, 38.34, 48.4, 58.28, 68.34, 78.35, 88.41, 98.05, 108.1, 118.1, 128.2, 138.1, 148.1, 158.2, 168.2, 177.4, 187.4, 197.4, 207.5, 217.4, 227.4, 237.5,
									247.5, 257.2, 267.3, 277.3, 287.3, 297.2, 307.3, 317.3, 327.4};

	double	DAC_code[32];
	double	DAC_thresh[32];

	mbits.set ( 
				VBB1_APU_c,	
				PWM_DCHAN_c,
				FG_DCHAN_c,
				FF1_QMS_c
			);		
	lwait ( 2 MSEC );


	apu12set( GP_VBB_APU, APU12_FV, VBB_NOM, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	//sp100set ( GP_VCP_SPU, SP_FV, 7.2, SP_30V, SP_10MA );
	lwait( 2 MSEC );

	//qms on NFLT, measuing mux'd out Vocl comparator
//	qmsset(GP_FF1_QMS, QMS_1V, QMS_400KHZ );
	qmsset(GP_FF1_QMS, QMS_2V, QMS_400KHZ );//Eagle shell fix
	qmsadcmode(GP_FF1_QMS, QMS_ADC12 );

	alarmset( ALARM_OVERRANGE, OFF );	

	//if(characterization)
	if(1)
	{
	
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
			payload[site] = TESTMODE_ENABLE | VDS_OCL_BIT;
		serial_write( TEST_CNTRL_1, payload, 2 );

		FOR_EACH_SITE( site )	//connect OCL DAC to FF1
			payload[site] = 0x002B;	
		serial_write( 0xA8, payload, 2 );

		FOR_EACH_SITE( site )
			payload[site] = 0x0C00;		//for AB DSC, to disable open drains
		serial_write( 0xA9, payload, 2 );


		for (oclsel_loop = 0; oclsel_loop <32; oclsel_loop++)
		{
			
			FOR_EACH_SITE( site )	
				payload[site] = (oclsel_loop << 8 );	
			serial_write( 0xA7, payload, 2 );
			lwait ( 1 MSEC );

			qmsmv( GP_FF1_QMS, QMS_PREC, 52, 10.0 );
			groupgetresults( results, NUM_SITES );

			msScaleDataAll(1000, results, NUM_SITES);	//V to mV
			msLogResultAll( DSIndex++, results);

			FOR_EACH_SITE (site)
				ocl_tmvds[oclsel_loop][site] = results[site].value;

		}

		FOR_EACH_SITE (site)
		{
			for (oclsel_loop = 0; oclsel_loop < 32; oclsel_loop++)
			{
				DAC_code[oclsel_loop]=oclsel_loop;
				DAC_thresh[oclsel_loop]=ocl_tmvds[oclsel_loop][site];
			}
			linear_fit(32, DAC_code, DAC_thresh);
			//best straight line gain
			msLogResult( site, DSIndex, linearity.m);
			//best straight line offset
			msLogResult( site, DSIndex+1, linearity.b);

		}
		DSIndex+=2;
		SetSubTestNumber( SubTestNmbr[DSIndex] );
		if fastBin()	return( msSiteStat( MS_ALL ) );


		//log DNL
		for (oclsel_loop = 0; oclsel_loop < 31; oclsel_loop++)
		{
			FOR_EACH_SITE (site)
				msLogResult( site, DSIndex, (ocl_tmvds[oclsel_loop+1][site]-ocl_tmvds[oclsel_loop][site])/10-1);
			
			DSIndex++;
			SetSubTestNumber( SubTestNmbr[DSIndex] );
			if fastBin()	return( msSiteStat( MS_ALL ) );
		}

		//log INL
		for (oclsel_loop = 0; oclsel_loop < 32; oclsel_loop++)
		{
			FOR_EACH_SITE (site)
				msLogResult( site, DSIndex, abs(DAC_ideal[oclsel_loop]-(ocl_tmvds[oclsel_loop][site])));
			
			DSIndex++;
			SetSubTestNumber( SubTestNmbr[DSIndex] );
			if fastBin()	return( msSiteStat( MS_ALL ) );
		}

	}
	else
	{
		DSIndex+=97;
		SetSubTestNumber( SubTestNmbr[DSIndex] );
	}

	//reset
	apu12set( GP_VBB_APU, APU12_FV, 1.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	lwait (4 MSEC );
	apu12set( GP_VBB_APU, APU12_FV, VBB_NOM, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	lwait (4 MSEC );

	FOR_EACH_SITE( site )
		payload[site] = TEST_CNTRL_UNLOCK_CODE;
	serial_write( TEST_CNTRL_UNLOCK, payload, 2 );
	
	FOR_EACH_SITE( site )								
		payload[site] = 0x0;	//turn off the charge pump
	serial_write( 0xA5, payload, 2 );

	mbits.set ( 
				//LSS1_SPU_c,
				LSS1_APU_c,
				PULLUP_APU_c,
				FF1_QMS_c
				);	
	cbitclose( FF1_TO_PULLUP, LSS1_TO_LOPIN0, VBB1_TO_VBB2 );	
	lwait ( 2 MSEC );

	apu12set( GP_PU_APU, APU12_FV, 3.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );		// check pullup voltage		

	if ( GetUserSwitch( GP1 ) )		//if trim is enabled
	{
		FOR_EACH_SITE( site )
			payload[site] = eeprom_data[site].VBG_trim | eeprom_data[site].PLL_trim | eeprom_data[site].Ibias_trim;	//load defaults
		serial_write( SHADOW_ANALOG_TRIM, payload, 2 );
	}

	FOR_EACH_SITE( site )									
		payload[site] = TESTMODE_ENABLE | VDS_OCL_BIT;
	serial_write( TEST_CNTRL_1, payload, 2 );

	FOR_EACH_SITE( site )					//mux dig signals to FF1
		payload[site] = 0x00BB;	
	serial_write( 0xAC, payload, 2 );		//address 172

	qmsset(GP_FF1_QMS, QMS_5V, QMS_400KHZ );//Eagle shell fix
	qmsadcmode(GP_FF1_QMS, QMS_ADC12 );

	mclkmode( MCLK_CH0, MCLK_CLOCK, DIVIDER_100KHZ_FROM_20MHZ_MASTER, 0.0 );
	apu12setcapload( GP_LSS_APU, APU12_FVAWG, OCL_TMVDS_AWG_Data[0], APU12_3p6V, APU12_10MA, 2,APU12_PIN_TO_VI );
	apu12awgselect( GP_LSS_APU, OCL_TMVDS_AWG );
	apu12adcmode( GP_LSS_APU, APU12_MV, 1 );
	lwait ( 1 MSEC );
	
	for (oclsel_loop = 0; oclsel_loop <32; oclsel_loop++)
	{
			//only check all codes for characterization
			if(characterization || (oclsel_loop == 0 || oclsel_loop == 1 || oclsel_loop == 15 || oclsel_loop == 31))
			{
				mclkchannel( MCLK_CHLOFF, "GROUP%d, GROUP%d", GP_LSS_APU, GP_FF1_QMS );
				lwait ( 1 MSEC );

				if(oclsel_loop>=11 && oclsel_loop <=20)
				{
					apu12setcapload( GP_LSS_APU, APU12_FVAWG, OCL_TMVDS_AWG2_Data[0], APU12_3p6V, APU12_10MA, 2,APU12_PIN_TO_VI );
					apu12awgselect( GP_LSS_APU, OCL_TMVDS_AWG2 );
				}
				else if(oclsel_loop>=21 )
				{
					apu12setcapload( GP_LSS_APU, APU12_FVAWG, OCL_TMVDS_AWG3_Data[0], APU12_3p6V, APU12_10MA, 2,APU12_PIN_TO_VI );
					apu12awgselect( GP_LSS_APU, OCL_TMVDS_AWG3 );
				}

				FOR_EACH_SITE( site )	
					payload[site] = (oclsel_loop << 8 );	
				serial_write( 0xA7, payload, 2 );

				//mclkchannel( MCLK_CH0, "GROUP%d, GROUP%d", GP_SPU0, GP_FF1_QMS);							
				mclkchannel( MCLK_CH0, "GROUP%d, GROUP%d", GP_LSS_APU, GP_FF1_QMS);							
				lwait ( 1 MSEC );

				mclkstart( MCLK_SGL, VDS_OCLSEL_SEQ );	
				mclkstop();

				//namearray( OCL_TMVDS_MV,	NAMEARRAY_SP100_VADC_DSP,	GP_SPU0,	1 );
				namearray( OCL_TMVDS_MV,	NAMEARRAY_APU12ADC,			GP_LSS_APU,	1 );
				namearray( OCL_COMP_CAPT,	NAMEARRAY_QMS_DSP,			GP_FF1_QMS,	1 );

				if (which_plots[OCL_Plots])
				{	
					//namearray( OCL_TMVDS_AWG, NAMEARRAY_SP100_AWG, GP_SPU0, 1 );
					//plotoverlay( OCL_TMVDS_AWG, ADD_OVERLAY );
					
					//dsp_dsptohost( OCL_TMVDS_MV, OCL_TMVDS_MV, 1, OCL_TMVDS_PTS );
					//plotoverlay( OCL_TMVDS_MV, ADD_OVERLAY );

					//strcat (title, plot_buff);		
					//sprintf(title, "%5.0", oclsel_loop);

					//plotoverlaytitles( title, "Time" );
			
					//dsp_dsptohost( OCL_COMP_CAPT, OCL_COMP_CAPT, 1, OCL_TMVDS_PTS );
					//plotoverlay( OCL_COMP_CAPT, SHOW_OVERLAY );
				}

				dspwhereat( OCL_COMP_CAPT, 1, OCL_TMVDS_PTS, 0.4 );
				groupgetresults(vocl_results, NUM_SITES);

				FOR_EACH_SITE( site )
				{
					// check for valid results first
					if ( vocl_results[site].value < 1 || vocl_results[site].value>(OCL_TMVDS_AWG_Regions.ptr[0].stop) )
						vocl_results[site].value=(OCL_TMVDS_AWG_Regions.ptr[1].stop) ;
					
					valid_index[site] = (int)vocl_results[site].value;

					if( vocl_results[site].value > 0 && vocl_results[site].value < (OCL_TMVDS_AWG_Regions.ptr[0].stop) )
					{
						Accum[site].start = valid_index[site];
						Accum[site].stop = valid_index[site];
					}
					else 
					{
						Accum[site].start = 1;	// set index at a Failure Value
						Accum[site].stop = Accum[site].start;
					}

					//ocl_tmvds[output][oclsel_counter][site] = -1*OCL_TMVDS_MV[(int)(vocl_results[site].value)];
				}

				groupsetaccumulator	(Accum, NUM_SITES);
				average			(OCL_TMVDS_MV, USE_ACCUM, USE_ACCUM);
				groupgetresults		(results, NUM_SITES);

				//msScaleDataAll		(-1000, results, NUM_SITES);	//V to mV, and flip sign
				
				FOR_EACH_SITE (site)
					ocl_tmvds[oclsel_counter][site] = 1000*results[site].value;
			}
			oclsel_counter++;	
		}

	//mclkchannel( MCLK_CHLOFF, "GROUP%d, GROUP%d", GP_SPU0, GP_FF1_QMS );
	apu12adcmode( GP_LSS_APU, APU12_ADC_OFF, 1 );
	mclkchannel( MCLK_CHLOFF, "GROUP%d, GROUP%d", GP_LSS_APU, GP_FF1_QMS );
	mclkmode( MCLK_CH0, MCLK_CLOCK, DIVIDER_100KHZ_FROM_20MHZ_MASTER, 0.0 );
	lwait ( 1 MS );

	//////////
	//CLEAN UP
	//////////

	apu12set (GP_LSS_APU, APU12_FV, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	apu12set (GP_LSS_APU, APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	//sp100set( GP_SPU0, SP_OFF, 0.0, SP_30V, SP_20MA );	
	//sp100adcmode(GP_SPU0, SP_MV_OFF, SP_MI_OFF, 1 );

	apu12set( GP_VBB_APU, APU12_FV, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	lwait ( 500 );
	apu12set( GP_VBB_APU, APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

	qmsset(GP_FF1_QMS, QMS_OFF, QMS_400KHZ );
	qmsadcmode(GP_FF1_QMS, QMS_ADC_OFF );

	apu12set (GP_PU_APU, APU12_FV, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	apu12set( GP_PU_APU, APU12_OFF, FF1_PU_V, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );

	mclkchannel( MCLK_CHLOFF, "GROUP%d, GROUP%d", GP_FF1_QMS, GP_OUT_SPU );
	alarmset( ALARM_OVERRANGE, ON);	

	//Clean Up
	cbitopen( FF1_TO_PULLUP, LSS1_TO_LOPIN0, VBB1_TO_VBB2 );
	mbits.set ( 
				////VBB1_APU_c,				
				////VCP_SPU_c,
				////VBB1_SPU_LO_c,
				////_SPUB_GND_c,
				
				VBB1_APU_o,	
				//LSS1_SPU_o,
				LSS1_APU_o,
				PWM_DCHAN_o,
				FG_DCHAN_o,
				PULLUP_APU_o,
				FF1_QMS_o

			);		
	lwait(2 MSEC);

	for (oclsel_loop = 0; oclsel_loop < 32; oclsel_loop++)
	{
			if(characterization || (oclsel_loop == 0 || oclsel_loop == 1 || oclsel_loop == 15 || oclsel_loop == 31))
			{
				FOR_EACH_SITE (site)
					msLogResult( site, DSIndex, ocl_tmvds[oclsel_loop][site]);
			}			
			DSIndex++;
			SetSubTestNumber( SubTestNmbr[DSIndex] );
			if fastBin()	return( msSiteStat( MS_ALL ) );
		////}
	}

	//log error
	for (oclsel_loop = 0; oclsel_loop < 32; oclsel_loop++)
	{

			if(characterization || (oclsel_loop == 0 || oclsel_loop == 1 || oclsel_loop == 15 || oclsel_loop == 31))
			{
				FOR_EACH_SITE (site)
					msLogResult( site, DSIndex, 100*(ocl_tmvds[oclsel_loop][site]-DAC_thresh_nominal[oclsel_loop])/(DAC_thresh_nominal[oclsel_loop]));
			}
			DSIndex++;
			SetSubTestNumber( SubTestNmbr[DSIndex] );
			if fastBin()	return( msSiteStat( MS_ALL ) );
		////}
	}

	for (output_loop = 1; output_loop < 6; output_loop+=2 )
	{	
		for (oclsel_loop = 0; oclsel_loop < 32; oclsel_loop++)
		{

			////FOR_EACH_SITE (site)
			////	msLogResult( site, DSIndex, ocl_tmvds[oclsel_loop][site]/rdson_global[site][1][output_loop]);
			////
			DSIndex++;
			SetSubTestNumber( SubTestNmbr[DSIndex] );
			if fastBin()	return( msSiteStat( MS_ALL ) );
		}
	}

	ocl_test_time = ltime(0);

    return( msSiteStat( MS_ALL ) ); // Return w/status
} // END_ETS_PRGFLOW_FUNC

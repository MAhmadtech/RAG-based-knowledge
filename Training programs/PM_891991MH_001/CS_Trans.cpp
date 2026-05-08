#include		"includes.h"

// Test Function: CS_Trans
ETS_PRGFLOW_FUNC CS_Trans( int DSIndex, LPCTSTR TestLabel )
{

	int _DSIndex = DSIndex;
	char* testName = ConvertTestLabeltoChar(TestLabel);

	if( location == PROBETEST )
		return( msSiteStat( MS_ALL ) );

	if( location == PACKAGETEST && temperature == ROOM && limits == FT_LIMITS && !force_trim_pass )
		return		( msSiteStat( MS_ALL ) );

	CPP_TT_LOGGING_v2(1, 1, _DSIndex,testName); //start TestTime Logging

	SetTestNumber( TestNmbr[DSIndex] );
    SetSubTestNumber( SubTestNmbr[DSIndex] );

	if (0)        //GetUserSwitch(GP5) )
	{
		lwait(1000 MS);
	}
	
	if( stop_on_break )
		lwait(1 );
	
	RESULTS_STR	index1[NUM_SITES],
				index2[NUM_SITES],
				initial_value[NUM_SITES],
				Final_value[NUM_SITES];

	ACCUMULATOR_STR accum[NUM_SITES];

	int		site=0,
			idx,
			transient,
			points,
			qms_group,
			dss_divider;

	double	vreg=8.0,
			ten_pct,
			margin,
			start=0.1,	// microseconds into digitized QMS where DCH steps 50%
			buffer_delay = 0.2, //microseconds of delay due to the delay through buffers on the DUT
			movavg_delay = 0.4, //microseconds of delay due to the delay caused by the smoothing of the movavg function
			slewfall[NUM_SITES][3],
			settlefall[NUM_SITES][3];


	char	*amp[] = {"CSA","CSB","CSC"};
	char	*trans[] = {"rise","fall","overload"};

	unsigned long int	SAO_to_load,
						SAG_to_load;

	////////////////////////////////////////////
	// Transient settling
	////////////////////////////////////////////
	///////////////////////////////////////////
	//	                         H H H
	//	                         A B C  R
	//	                       E |L|L|L S
	//                         N |A|B|C T
	dpinforce("ParallelPins", "0 000000 0", DIG_HI, DIG_LO, MS_ALL );	// Wake	
	lwait(2 MS);

	sp100setcapload(SPU3_UP4_VBB_S1_GP, SP_FV, 0.0, SP_30V, SP_100MA, 2);
	lwait(1 MS );
	sp100set(SPU3_UP4_VBB_S1_GP, SP_OFF, 0.0, SP_30V, SP_100MA);

	cbitclose( C7_2p2UF_to_BLEEDER_or_VBB, C11_2p2UF_to_BLEEDER_or_VREG );
	lwait(3 MS);

	if( location == PACKAGETEST )
	{
		cbitclose(	C10_CSxM_to_AGND_or_APU);
		lwait(3 MS);

		cbitclose(	C23_DPIN_to_K28_or_DIVIDER,
					C36_BUFFER_OUTPUT_MUX,
					C26_BUFFER_OUTPUT_MUX);
		cbitopen(	C28_20X_DIVIDER_to_P_or_BYPASSED );
		lwait(3 MS);
	}
	cbitclose(	C20_QMS_MUX );	//QMS0 to CS1O, QMS2 to CS3O
	cbitopen(	C10_CSxM_to_AGND_or_APU );
	lwait(3 MS);

	dpinforce(DP15_CSAMP_SDO2, "0", 2.0, 1.0, MS_ALL );
	lwait(1 MS);

	sp100set(SPU3_UP4_VBB_S1_GP, SP_FV, 12, SP_30V, SP_100MA);
	lwait(1 MS );
	
	apu12set(APU15_VREG_CP1_GP, APU12_FV, 13.0, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );	// VREG
	///////////////////////////////////////////
	//	                         H H H
	//	                         A B C  R
	//	                       E |L|L|L S
	//                         N |A|B|C T
	dpinforce("ParallelPins", "0 000000 1", DIG_HI, DIG_LO, MS_ALL );	// Wake	
	
	qmsset(QMSall_GP, QMS_2V, QMS_4MHZ );
	qmspedestal ( QMSall_GP, QMS_PED_ON, 1.9, QMS_0p9X );
	qmsadcmode(QMSall_GP, QMS_ADC12 );

	for( idx = 0; idx < 3; idx++)  
	{
		qmspedestal ( QMSall_GP, QMS_PED_ON, 1.9, QMS_0p9X );
		//gain 0f 20
		SAO_to_load = 15<<1;		//offset = 2.5V
		SAG_to_load = 2<<1;		//Av = 20

		/*FOR_EACH_SITE( site )
		{
			payload[site] = SAO_to_load | SAG_to_load;					
		}
		serial_write( CONFIG_7, payload, CUSTOMER_WRITE );	*/
		FOR_EACH_SITE( site )
		{
			payload[site] = SAO_to_load;		
		}
		serial_write( CONFIG_14, payload, CUSTOMER_WRITE );
		
		FOR_EACH_SITE( site )
		{
			payload[site] = SAG_to_load | SAG_to_load<<3 | SAG_to_load<<6 ;		
		}
		serial_write( CONFIG_15, payload, CUSTOMER_WRITE );

		margin=0.04;
		switch (idx)	// measure 3 opamps, don't try to run 1 and 3 in parrallel they will interact 
		{
			case 0:		
				points=	SENSE_DIFF_PTS;	//orig 
				mcuconnect(MCU_CH8, "GROUP%d", QMS0_GP );
				qms_group = QMS0_GP;
				break;
			case 1:		
				cbitclose( C21_QMS_MUX);
				if( location == PACKAGETEST )
					cbitopen( C26_BUFFER_OUTPUT_MUX );	
				lwait(3 MS);
				mcuconnect(MCU_CH8, "GROUP%d", QMS0_GP );
				qms_group = QMS0_GP;
				break;
			case 2:		
				if( location == PACKAGETEST )
				{
					cbitclose( C26_BUFFER_OUTPUT_MUX );	
					cbitopen( C36_BUFFER_OUTPUT_MUX );

					cbitopen(	C10_CSxM_to_AGND_or_APU);
					lwait(3 MS);
				}
				cbitopen( C21_QMS_MUX );	
				lwait(3 MS);
				mcuconnect(MCU_CH8, "GROUP%d", QMS2_GP );
				qms_group = QMS2_GP;
				break;
		}
		lwait(4 MS);

		////////////////////////////////////////////////////
		// Differential input transients settling time
		////////////////////////////////////////////////////
		int counter = 0; //Coach 06/04/18 for repeat 
		for( transient = 0; transient < 3; transient++)  
		{
			REPEAT_SETTLING:
			switch (transient)
			{
				case 0:	
						dpinforce(DP15_CSAMP_SDO2, "0", 0.1, 0.0, MS_ALL );	
						lwait(200);	
						mcurun( SENSE_DIFF_SEQ, "Diff rise", 1 );		//output settling time to within 40mV
				break;
				
				case 1:	
						dpinforce(DP15_CSAMP_SDO2, "1", 0.1, 0.0, MS_ALL );	//output settling time to within 40mV
						lwait(200);	
						mcurun( SENSE_DIFF_SEQ, "Diff fall", 1 );	
				break;
				
				case 2:	
						dpinforce(DP15_CSAMP_SDO2, "1", 1.25, 0, MS_ALL );	//input overload recovery to within 40mV
						lwait(200);	
						mcurun( SENSE_DIFF_SEQ, "Diff recovery", 1 );
				break;
			}
	
			namearray( DIFF_OUT, NAMEARRAY_QMS_DSP, qms_group, 1 );
			dspmovavg( DIFF_OUT, DIFF_OUT_AVG, 1, points, 4 );

			if(which_plots[SENSE_PLOTS])
			{
				dsp_dsptohost(DIFF_OUT, DIFF_OUT, 1, points);
				dsp_dsptohost(DIFF_OUT_AVG, DIFF_OUT_AVG, 1, points);
				sprintf	( buff, "Diff %s %sO", trans[transient], amp[idx]);
				plotsettitles( DIFF_OUT, buff, "Time" , "V" );
				plotoverlay(DIFF_OUT_AVG, ADD_OVERLAY );
				plotoverlay(DIFF_OUT, SHOW_OVERLAY);
			}

			dspaverage(DIFF_OUT_AVG, points-10, points );
			groupgetresults(Final_value, NUM_SITES);

			FOR_EACH_SITE(site)
			{
				accum[site].value1 = Final_value[site].value + margin ;
			}
			groupsetaccumulator(accum, NUM_SITES);

			dspwhereat(DIFF_OUT_AVG,points, 1,  USE_ACCUM );	// last time into the window from above
			groupgetresults(index2, NUM_SITES);
			FOR_EACH_SITE(site)
			{
				if(index2[site].value==FLT_MAX)
				{
					index2[site].value = 0.0;
				}
				accum[site].value1 = Final_value[site].value - margin ;
			}
			groupsetaccumulator(accum, NUM_SITES);

			dspwhereat(DIFF_OUT_AVG,points, 1,  USE_ACCUM );	// last time into the window from below
			groupgetresults(index1, NUM_SITES);
			FOR_EACH_SITE(site)
			{
				if(index1[site].value==FLT_MAX)
				{
					index1[site].value = 0.0;
				}
				if( transient != 2 )	
					index1[site].value = max(index1[site].value,index2[site].value);	// whichever was last
				else
					index1[site].value = index2[site].value;
				//Coach 06/04/18 improve Csense Settling
				if ( (transient != 2) && (index1[site].value > 15) && (counter < 10) )
					{
						counter++;
						goto REPEAT_SETTLING;
					}			
			}
			msScaleDataAll( 1E6/FREQ_10MHZ, index1, NUM_SITES);		// samples to microseconds
			msOffsetDataAll(-start-buffer_delay-movavg_delay, index1, NUM_SITES);				//	when input stepped
			msLogResultAll(DSIndex++, index1, NUM_SITES);			// Differential rising
			
			if( transient == 1)
			{
				FOR_EACH_SITE( site )
				{
					settlefall[site][idx] = index1[site].value;
				}
			}
			
			if(fastBin()) return( msSiteStat( MS_ALL ) );
		}	// end transient (diff rise, fall, recovery)

		////////////////////////////////////////////////////
		// Slew rates
		////////////////////////////////////////////////////
		qmspedestal ( QMSall_GP, QMS_PED_OFF, 1.9, QMS_0p9X );

		//gain 0f 25
		SAO_to_load = 0;		//offset = 0V
		SAG_to_load = 2<<1;		//Av = 20

		/*FOR_EACH_SITE( site )
		{
			payload[site] = SAO_to_load | SAG_to_load;					
		}
		serial_write( CONFIG_7, payload, CUSTOMER_WRITE );	*/
		FOR_EACH_SITE( site )
		{
			payload[site] = SAO_to_load;		
		}
		serial_write( CONFIG_14, payload, CUSTOMER_WRITE );
		
		FOR_EACH_SITE( site )
		{
			payload[site] = SAG_to_load | SAG_to_load<<3 | SAG_to_load<<6 ;		
		}
		serial_write( CONFIG_15, payload, CUSTOMER_WRITE );

		for( transient = 0; transient < 2; transient++)  // rise, fall
		{
			switch (transient)
			{
				case 0:	
						dpinforce(DP15_CSAMP_SDO2, "0", 0.875, 0.0, MS_ALL );	
						lwait(100);	
						mcurun( SENSE_DIFF_SEQ, "Slew rise", 1 );		
				break;
				case 1:	
						dpinforce(DP15_CSAMP_SDO2, "1", 0.875, 0.0, MS_ALL );	
						lwait(100);	
						mcurun( SENSE_DIFF_SEQ, "Slew fall", 1 );		
				break;
			}

			
			namearray( DIFF_OUT, NAMEARRAY_QMS_DSP, qms_group, 1 );
			
			if(which_plots[SENSE_PLOTS])
			{
				dsp_dsptohost(DIFF_OUT, DIFF_OUT, 1, points);
				sprintf	( buff, "Slew %s %sO", trans[transient], amp[idx]);
				plotsettitles( DIFF_OUT, buff, "Time" , "V" );
				plotoverlay(DIFF_OUT, SHOW_OVERLAY);
			}

			dspaverage(DIFF_OUT, 1, 5);	
			groupgetresults(initial_value, NUM_SITES);

			dspaverage(DIFF_OUT, points-10, points );
			groupgetresults(Final_value, NUM_SITES);

			FOR_EACH_SITE(site)
			{
				ten_pct=0.10*(Final_value[site].value-initial_value[site].value);
				
				switch (transient)
				{
					case 0:	accum[site].value1 = initial_value[site].value + ten_pct;	accum[site].value2 = Final_value[site].value - ten_pct;		break;
					case 1:	accum[site].value1 = Final_value[site].value - ten_pct;		accum[site].value2 = initial_value[site].value + ten_pct;	break;
				}
			}
			groupsetaccumulator(accum, NUM_SITES);

			if (transient==0)
				dsprisetime(DIFF_OUT,1, points,  USE_ACCUM , USE_ACCUM );
			else
				dspfalltime(DIFF_OUT,1, points,  USE_ACCUM , USE_ACCUM );
			
			groupgetresults(index1, NUM_SITES);
			msScaleDataAll( 1E6, index1, NUM_SITES);		// microseconds
			FOR_EACH_SITE(site)
			{
				if(index1[site].value==FLT_MAX)
				{
					index1[site].value = 1E-7;
				}
				index1[site].value= ( accum[site].value2 - accum[site].value1 )  / index1[site].value;
				if( transient == 1 )
					index1[site].value*=-1;
			}
			msLogResultAll(DSIndex++, index1, NUM_SITES);			// slew rate
			if(fastBin()) return( msSiteStat( MS_ALL ) );

			if( transient == 1)
			{
				FOR_EACH_SITE( site )
				{
					slewfall[site][idx] = index1[site].value;
				}
			}

		}	// end transient (Slew rise, fall)
	
		if(fastBin()) return( msSiteStat( MS_ALL ) );
		mcuconnect(MCU_CHLOFF, "GROUP%d", qms_group );
	}	// end for(idx...
	
	////////////////////////////////////////////////////
	// Common Mode recovery transient
	////////////////////////////////////////////////////
	cbitclose(	C10_CSxM_to_AGND_or_APU//,
				/*C28_20X_DIVIDER_to_P_or_BYPASSED*/ );
	if( location == PACKAGETEST )
		cbitopen(	C23_DPIN_to_K28_or_DIVIDER );
	lwait(3 MS);
	margin=0.1;

	//qmspedestal ( QMSall_GP, QMS_PED_OFF, 1.9, QMS_0p9X );
	//qmspedestal ( QMSall_GP, QMS_PED_ON, 1.9, QMS_0p9X );

	//gain 0f 20
	SAO_to_load = 9<<1;		//offset = 1V
	SAG_to_load = 2<<1;		//Av = 20

	/*FOR_EACH_SITE( site )
	{
		payload[site] = SAO_to_load | SAG_to_load;					
	}
	serial_write( CONFIG_7, payload, CUSTOMER_WRITE );*/	
	FOR_EACH_SITE( site )
	{
		payload[site] = SAO_to_load;		
	}
	serial_write( CONFIG_14, payload, CUSTOMER_WRITE );
	
	FOR_EACH_SITE( site )
	{
		payload[site] = SAG_to_load | SAG_to_load<<3 | SAG_to_load<<6 ;		
	}
	serial_write( CONFIG_15, payload, CUSTOMER_WRITE );
	
	for( idx = 0; idx < 3; idx++)  
	{
		switch (idx)	// measure 3 opamps, don't try to run 1 and 3 in parrallel they will interact 
		{
			case 0:		
				if( location == PACKAGETEST )
				{
					cbitclose(	C10_CSxM_to_AGND_or_APU);

					cbitclose(	C36_BUFFER_OUTPUT_MUX,
								C26_BUFFER_OUTPUT_MUX );
				}
				lwait(3 MS);
				points=	SENSE_DIFF_PTS/2;
				mcuconnect(MCU_CH8, "GROUP%d", QMS0_GP );
				qms_group = QMS0_GP;
				break;
			case 1:		
				cbitclose( C21_QMS_MUX);	
				if( location == PACKAGETEST )
					cbitopen( C26_BUFFER_OUTPUT_MUX );	
				lwait(3 MS);
				mcuconnect(MCU_CH8, "GROUP%d", QMS0_GP );
				qms_group = QMS0_GP;
				break;
			case 2:		
				if( location == PACKAGETEST )
				{
					cbitclose( C26_BUFFER_OUTPUT_MUX );	
					cbitopen( C36_BUFFER_OUTPUT_MUX );
				}
				cbitopen( C21_QMS_MUX );
				lwait(3 MS);
				mcuconnect(MCU_CH8, "GROUP%d", QMS2_GP );
				qms_group = QMS2_GP;
				break;
		}
		lwait(3 MS);

		dpinforce(DP15_CSAMP_SDO2, "0", 0.25, -1, MS_ALL );	
		lwait(100);	
		mcurun( SENSE_DIFF_SEQ, "CM recovery", 1 );
		
		namearray( DIFF_OUT, NAMEARRAY_QMS_DSP, qms_group, 1 );
				
		if(which_plots[SENSE_PLOTS])
		{
			dsp_dsptohost(DIFF_OUT, DIFF_OUT, 1, points);
			sprintf	( buff, "CM Recovery %sO", amp[idx]);
			plotsettitles( DIFF_OUT, buff, "Time" , "V" );
			plotoverlay(DIFF_OUT, SHOW_OVERLAY);
		}

		dspaverage(DIFF_OUT, points-10, points );
		groupgetresults(Final_value, NUM_SITES);

		FOR_EACH_SITE(site)
		{
			accum[site].value1 = Final_value[site].value + margin;	//failing value
		}
		groupsetaccumulator(accum, NUM_SITES);

		dspwhereat(DIFF_OUT,points, 4/*1*/,  USE_ACCUM );	// last time into the window from above
		groupgetresults(index2, NUM_SITES);
		FOR_EACH_SITE(site)
		{
			if(index2[site].value==FLT_MAX)
			{
				index2[site].value = 0.0;
			}

			accum[site].value1 = Final_value[site].value - margin ;
		}
		groupsetaccumulator(accum, NUM_SITES);

		dspwhereat(DIFF_OUT,points, 4,  USE_ACCUM );	// last time into the window from below
		groupgetresults(index1, NUM_SITES);
		FOR_EACH_SITE(site)
		{
			if(index1[site].value==FLT_MAX)
			{
				index1[site].value = 0.0;
			}
			index1[site].value = max(index1[site].value,index2[site].value);	// whichever was last

		}
		msScaleDataAll( 1E6/FREQ_10MHZ, index1, NUM_SITES);		// samples to microseconds
		msOffsetDataAll(-start-buffer_delay, index1, NUM_SITES);					//	when input stepped
		FOR_EACH_SITE( site )
		{
			index1[site].value = index1[site].value + (2.2/slewfall[site][idx] - settlefall[site][idx]); //remove the time it takes to slew from 5.2V (clamped at 2.2) to 0.0V and the settle time
		}
		msLogResultAll(DSIndex++, index1, NUM_SITES);			// CM Overload recovery
		if(fastBin()) return( msSiteStat( MS_ALL ) );

		mcuconnect(MCU_CHLOFF, "GROUP%d", qms_group );

	}	// end for(idx...

	SenseAmpOffsetCalibrationTime( DSIndex );

	///////////
	// cleanup
	
	///////////////////////////////////////////
	//	                         H H H
	//	                         A B C  R
	//	                       E |L|L|L S
	//                         N |A|B|C T
	dpinforce("ParallelPins", "0 000000 0", DIG_HI, DIG_LO, MS_ALL );	// Wake	
	lwait(2 MS);
	
	dpinforce("DP15_CSAMP_SDO2", "0", 2.5, 0.0, MS_ALL );

	if( location == PACKAGETEST )
	{
		cbitclose(	C10_CSxM_to_AGND_or_APU);

		cbitopen(	C23_DPIN_to_K28_or_DIVIDER, C28_20X_DIVIDER_to_P_or_BYPASSED );
		cbitclose( C36_BUFFER_OUTPUT_MUX );
		lwait(3 MS);
	}

	cbitopen(	C20_QMS_MUX,	//QMS0 to CS1O, QMS2 to CS3O
				C21_QMS_MUX,
				C6_APU_to_RESET_or_CS1O_and_APU_to_EN_or_CS2O,
				C37_APU_to_SBL_or_CS3O);
	lwait(3 MS);

	apu12set( APU15_VREG_CP1_GP, APU12_FV, 5.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	lwait(3 MS);
	apu12set( APU15_VREG_CP1_GP, APU12_FV, 0.5, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	lwait(3 MS);
	apu12set(APU15_VREG_CP1_GP, APU12_OFF, vreg, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );	// VREG
	
	qmsset(QMSall_GP, QMS_OFF, QMS_4MHZ );
	qmspedestal ( QMSall_GP, QMS_PED_OFF, 1.90, QMS_0p9X );
	qmsadcmode(QMSall_GP, QMS_ADC_OFF );
	
	dss_divider = (int)(MASTER_CLOCK_FREQ_50MHZ/FREQ_10MHZ);
	dpinperiod( dss_divider );

	sp100setcapload(SPU3_UP4_VBB_S1_GP, SP_FV, 0.0, SP_30V, SP_100MA, 2);
	lwait(1 MS );
	sp100set(SPU3_UP4_VBB_S1_GP, SP_OFF, 0.0, SP_30V, SP_100MA);

	cbitopen( C10_CSxM_to_AGND_or_APU, C7_2p2UF_to_BLEEDER_or_VBB, C11_2p2UF_to_BLEEDER_or_VREG );
	lwait(3 MS);

	sp100set(SPU3_UP4_VBB_S1_GP, SP_FV, 12, SP_30V, SP_100MA);

	CPP_TT_LOGGING_v2(1, 0, _DSIndex, testName); //stop TestTime Logging
	delete[] testName; testName = NULL; // Good practice to prevent dangling pointers.

    return( msSiteStat( MS_ALL ) ); // Return w/status

} // END_ETS_PRGFLOW_FUNC CS_Trans

int	meas_calibration_time( int &DSIndex, char *data_name )	
{
	int					site;	

	double				delta_pre_post_cal[NUM_SITES],		// pre vs post calibration sense amp offset 
						search_thres = 2.0,					// +/- search threshold for final value in percent	
						calibration_time[NUM_SITES];

	RESULTS_STR			CSx0_avg_pre[NUM_SITES],
						CSx0_avg_post[NUM_SITES], 
						idx_window_upper[NUM_SITES],
						idx_window_lower[NUM_SITES];

	ACCUMULATOR_STR		accum_upper[NUM_SITES],
						accum_lower[NUM_SITES];	

	if( Online )
	{
		dspaverage( data_name, 5, 15 );
	}
	groupgetresults( CSx0_avg_pre, NUM_SITES );

	if( Online )
	{
		dspaverage( data_name, CSENSE_OFFSET_CAP_100uS_PTS+1, CSENSE_OFFSET_CAP_PTS );
	}
	groupgetresults( CSx0_avg_post, NUM_SITES );
	
	// Find the search window thresholds
	FOR_EACH_SITE( site )
	{
		accum_upper[site].value1=(CSx0_avg_post[site].value)*(1+search_thres*0.01);
		accum_lower[site].value1=(CSx0_avg_post[site].value)*(1-search_thres*0.01);
	}

	groupsetaccumulator( accum_upper, NUM_SITES );
	if( Online )
	{
		dspwhereat( data_name , 1, CSENSE_OFFSET_CAP_100uS_PTS, USE_ACCUM );
	}
	groupgetresults( idx_window_upper, NUM_SITES );
	
	groupsetaccumulator( accum_lower, NUM_SITES );
	if( Online )
	{
		dspwhereat( data_name , 1, CSENSE_OFFSET_CAP_100uS_PTS, USE_ACCUM );
	}
	groupgetresults( idx_window_lower, NUM_SITES );

	// If the threshold is found, find the point that is greater (last value)
	FOR_EACH_SITE( site )
	{	
		// If value is not found, set to 1
		if( (idx_window_upper[site].value<1)  || (idx_window_upper[site].value>CSENSE_OFFSET_CAP_PTS) )
			idx_window_upper[site].value=1;

		if( (idx_window_lower[site].value<1)  || (idx_window_lower[site].value>CSENSE_OFFSET_CAP_PTS) )
			idx_window_lower[site].value=1;

		if( idx_window_lower[site].value > idx_window_upper[site].value )
			calibration_time[site]=idx_window_lower[site].value*0.2;		//0.2uS per point
		else
			calibration_time[site]=idx_window_upper[site].value*0.2;		//0.2uS per point

		// pre vs post calibration offset
		delta_pre_post_cal[site]=(CSx0_avg_pre[site].value-CSx0_avg_post[site].value)*1E3;
	}

	// CSenseDC_CS<x>O_Cal_Vout_pre
	msLogResultAll( DSIndex++, CSx0_avg_pre, NUM_SITES );

	// CSenseDC_CS<x>O_Cal_Vout_post
	msLogResultAll( DSIndex++, CSx0_avg_post, NUM_SITES );

	FOR_EACH_SITE( site )
	{
		// CSenseDC_CS<x>_Cal_pre_post_delta
		msLogResult( site, DSIndex, delta_pre_post_cal[site] );		

		// CSenseDC_CS<x>_Offset_Cal_time
		msLogResult( site, DSIndex+1, calibration_time[site] );		
	}
	DSIndex+=2;
    SetSubTestNumber( SubTestNmbr[DSIndex] );

	return SUCCESS;
}

int SenseAmpOffsetCalibrationTime( int &DSIndex )
{
	int					site,
						qms_resource_gp;

	unsigned long int	SAG_to_load;

	qms_resource_gp=QMSall_GP;
	
	// Sense amp offset calibration time
	///////////////////////////////////////////
	//	                         H H H
	//	                         A B C  R
	//	                       E |L|L|L S
	//                         N |A|B|C T
	dpinforce("ParallelPins", "0 000000 0", DIG_HI, DIG_LO, MS_ALL );	// Sleep
	lwait(2 MS);

	// Power down Vbb and Vreg
	apu12set( APU15_VREG_CP1_GP, APU12_FV, 0.5, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	lwait(2 MS);
	apu12set( APU15_VREG_CP1_GP, APU12_OFF, 0, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );	// VREG
	sp100set( SPU3_UP4_VBB_S1_GP, SP_FV, 0.0, SP_100V, SP_100MA);
	lwait(2 MS );

	cbitopen(	C21_QMS_MUX,
				C10_CSxM_to_AGND_or_APU );
	cbitclose(	C20_QMS_MUX,
				23,
				28 );
	lwait(3 MS );//lwait(1 MS );
				
	sp100set( SPU3_UP4_VBB_S1_GP, SP_FV, VBB_NOM, SP_100V, SP_100MA);
	apu12set( APU15_VREG_CP1_GP, APU12_FV, 12.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );	// VREG

	///////////////////////////////////////////
	//	                         H H H
	//	                         A B C  R
	//	                       E |L|L|L S
	//                         N |A|B|C T
	dpinforce("ParallelPins", "0 000000 1", DIG_HI, DIG_LO, MS_ALL );
	lwait(3 MS );

	// Setup the QMS pin CS10
	qmsset( qms_resource_gp, QMS_2V, QMS_4MHZ );
	qmsadcmode( qms_resource_gp, QMS_ADC12 );

	// Set gain to max
	SAG_to_load=7;
	FOR_EACH_SITE( site )
	{
		payload[site] = SAG_to_load | SAG_to_load<<3 | SAG_to_load<<6 ;		
	}
	serial_write( CONFIG_15, payload, CUSTOMER_WRITE );

	// Set offset to 1.65
	FOR_EACH_SITE( site )
	{
		payload[site] =  12<<1;		// Set sense amp offset to 1.65V - QMS is running with 2V range!!!
	}
	serial_write( CONFIG_14, payload, CUSTOMER_WRITE );

	// Capture rate 10MHz w/ 2V range
	dpinperiod( (int)(MASTER_CLOCK_FREQ_50MHZ/(FREQ_10MHZ)));

	// Using PSQ0 for all 4 sites
	mcumode( MCU_CH0, MCU_CLK, 2, MCU_CLKPSQ0, MCU_TRIGNORMAL, 0.0 );
	mcuconnect( MCU_CH0, "GROUP%d", qms_resource_gp );	
	lwait(1 MS );

	mcurun( MCU_NOANALOG, "Sense_1_3_calibration_time" );

	namearray( CSENSE1_OFFSET_CAP, NAMEARRAY_QMS_DSP, QMS0_GP, 1 );
	if( Online )
	{
		namearray( CSENSE3_OFFSET_CAP, NAMEARRAY_QMS_DSP, QMS2_GP, 1 );
	}
	// NOTE: The PSQ is being triggered at 200nS NOT 100nS - the 
	// MCU trigger is every 2 steps of the vector pattern that is running
	// at 10MHz

	// plots
	if( 0 )
	{
		dsp_dsptohost( CSENSE1_OFFSET_CAP, CSENSE1_OFFSET_CAP, 1, CSENSE_OFFSET_CAP_PTS );
		dsp_dsptohost( CSENSE3_OFFSET_CAP, CSENSE3_OFFSET_CAP, 1, CSENSE_OFFSET_CAP_PTS );
		plotoverlay( CSENSE1_OFFSET_CAP, ADD_OVERLAY );
		plotoverlaytitles( "Sense Amp A&C Calibration Time", "time" );
		plotoverlay( CSENSE3_OFFSET_CAP, SHOW_OVERLAY );
	}

	if( Online )
	{
		dspmovavg( CSENSE1_OFFSET_CAP, "CSen1OffCapAvg", 1, CSENSE_OFFSET_CAP_PTS, 4 );
	}
	// Find the calibration time
	meas_calibration_time( DSIndex, "CSen1OffCapAvg" );

	// testing sens amp 3 in parallel with sense amp 1
	if( Online )
	{
		dspmovavg( CSENSE3_OFFSET_CAP, "CSen3OffCapAvg", 1, CSENSE_OFFSET_CAP_PTS, 4 );
	}
	// Find the calibration time
	meas_calibration_time( DSIndex, "CSen3OffCapAvg" );

	mcuconnect( MCU_CHLOFF, "GROUP%d", qms_resource_gp );	

	qmsset( qms_resource_gp, QMS_OFF, QMS_4MHZ );
	qmsadcmode( qms_resource_gp, QMS_ADC_OFF );

	// Now run Sense amp 2
	cbitclose(	C21_QMS_MUX );
	lwait(3 MS );//lwait(1 MS );

	// Setup the QMS pin CS10
	qmsset( QMS0_GP, QMS_2V, QMS_4MHZ );
	qmsadcmode( QMS0_GP, QMS_ADC12 );

	mcuconnect( MCU_CH0, "GROUP%d", QMS0_GP );	
	lwait(100 );

	mcurun( MCU_NOANALOG, "Sense_2_calibration_time" );

	namearray( CSENSE2_OFFSET_CAP, NAMEARRAY_QMS_DSP, QMS0_GP, 1 );

	// plots
	if( 0 )
	{
		dsp_dsptohost( CSENSE2_OFFSET_CAP, CSENSE2_OFFSET_CAP, 1, CSENSE_OFFSET_CAP_PTS );
		plotoverlay( CSENSE2_OFFSET_CAP, SHOW_OVERLAY );
	}

	if( Online )
	{
		dspmovavg( CSENSE2_OFFSET_CAP, "CSen2OffCapAvg", 1, CSENSE_OFFSET_CAP_PTS, 4 );
	}
	// Find the calibraiton time
	meas_calibration_time( DSIndex, "CSen2OffCapAvg" );

	// Turn off QMS and disconnect clock
	mcuconnect( MCU_CHLOFF, "GROUP%d", QMS0_GP );	
	qmsadcmode( QMS0_GP, QMS_ADC_OFF );
	qmsset( QMS0_GP, QMS_OFF, QMS_4MHZ );

	// Reset the clock channel
	mcumode( MCU_CH0, MCU_CLK, int(MASTER_CLOCK_FREQ_50MHZ / 100000), MCU_CLKA, MCU_TRIGNORMAL, 0.0 );
	
	// Reset the dpin freq
	dpinperiod( (int)(MASTER_CLOCK_FREQ_50MHZ/(FREQ_1MHZ)));

	cbitclose(	C21_QMS_MUX,
				C10_CSxM_to_AGND_or_APU );
	cbitopen(	C20_QMS_MUX,
				23,
				28 );
	lwait(3 MS );
	if(fastBin()) return( msSiteStat( MS_ALL ) );
	
	return SUCCESS;
}


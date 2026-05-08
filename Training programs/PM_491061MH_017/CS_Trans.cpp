#include	"includes.h"

// Test Function: CS_Trans
ETS_PRGFLOW_FUNC CS_Trans( int DSIndex, LPCTSTR TestLabel )
{
	SetTestNumber( TestNmbr[DSIndex] );
	SetSubTestNumber( SubTestNmbr[DSIndex] );
	
	RESULTS_STR	index1[NUM_SITES],
				index2[NUM_SITES],
				Final_value[NUM_SITES],
				results[NUM_SITES];

	ACCUMULATOR_STR accum[NUM_SITES];

	int		site,
			idx,
			transient,
			points,
			QMS2_GP = CS1O_QMS_GP,
			QTMU_GP = DIG_QTMU_DIGQTMU_GP,
			oor;

	double	ten_pct,
			ninty_pct,
			margin,
			start=0.1,	// microseconds into digitized QMS where DCH steps 50%
			buffer_delay = 0.1, //microseconds of delay due to the delay through buffers on the DUT
			movavg_delay = 0.4, //microseconds of delay due to the delay caused by the smoothing of the movavg function
			slewfall[NUM_SITES][3],
			settlefall[NUM_SITES][3];


	char	*amp[] = {"CS1","CS2","CS3"};
	char	*trans[] = {"rise","fall","overload"};
	char	buff[100];

	if( product == A491071_5 || product == A491071_3 || product == A491071 || location == PROBETEST )
		return( msSiteStat(MS_ALL));

	cbitopen(  C38_CSXP_CSXM_DISC_OR_COMMON_USRBIT_S4, 	//seperate M and P
				C33_QMSTOMUX_OR_CS2O_CS3O_USRBIT_S4 );
	cbitclose(	C43_CSXPMUXTOBUFFER_OR_DIV_USRBIT_S4,	//divider on output of buffer
				C42_CSXOTOQMS_OR_BUFFER_USRBIT_S4,	//add buffer to CSO
				C41_APUTOCSXO_OR_CP2_CP6_SC_USRBIT_S4 );
				

	dpinforce("CSin", "0", 2.0, 1.0, MS_ALL );
	lwait(3 MSEC);

	qmsset(QMS2_GP, QMS_2V, QMS_4MHZ );
	qmspedestal ( QMS2_GP, QMS_PED_ON, 1.95, QMS_0p9X );
	qmsadcmode(QMS2_GP, QMS_ADC12 );

	//disable VCP
	tmMap.b_chp.b.tm_chp_cs = 1;
	tmMap.b_chp.b.tm_chp_ps = 6;
	serial.write( tmMap.b_chp );
	serial.run();

	for( oor = 0; oor<2; oor++ )
	{
		cbitopen(  C38_CSXP_CSXM_DISC_OR_COMMON_USRBIT_S4, 	//seperate M and P
				C33_QMSTOMUX_OR_CS2O_CS3O_USRBIT_S4 );
		cbitclose(	C60_GNDDISC_OR_CSXM_USRBIT_S4 );
		
		if( oor == 0 )
			apu12set( OOR_APU_GP, APU12_FV, VOOR_MIN, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
		else
			apu12set( OOR_APU_GP, APU12_FV, VOOR_MAX, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );

		for( idx = 0; idx < 3; idx++)  
		{
			qmspedestal ( QMS2_GP, QMS_PED_ON, 1.9, QMS_0p9X );

			custMap.config14.b6.S1G = custMap.config14.b6.S2G = custMap.config14.b6.S3G = 5; //gain of 20
			serial.write( custMap.config14 );
			serial.run();

			margin=0.04;
			switch (idx)
			{
				case 0:	
					cbitclose(	C45_CSBUFFERTOCS2_OR_CS1_CS3_USRBIT_S4,
								C35_QMSDISC_CS2_OR_CS1_CS3_USRBIT_S4 );

					points=	SENSE_DIFF_PTS;	//orig 
					mcuconnect(MCU_CH8, "GROUP%d", QMS2_GP );
					break;
				case 1:		
					cbitopen(	C45_CSBUFFERTOCS2_OR_CS1_CS3_USRBIT_S4,
								C35_QMSDISC_CS2_OR_CS1_CS3_USRBIT_S4);
					cbitclose(	C44_CSBUFFERTOCS1_OR_CS2_CS3_USRBIT_S4,
								C33_QMSTOMUX_OR_CS2O_CS3O_USRBIT_S4 );
					
					mcuconnect(MCU_CH8, "GROUP%d", QMS2_GP );
					break;
				case 2:		
					cbitclose(	C45_CSBUFFERTOCS2_OR_CS1_CS3_USRBIT_S4,
								C35_QMSDISC_CS2_OR_CS1_CS3_USRBIT_S4);

					mcuconnect(MCU_CH8, "GROUP%d", QMS2_GP );
					break;
			}

			lwait(3 MSEC);

			////////////////////////////////////////////////////
			// Differential input transients settling time
			////////////////////////////////////////////////////
			for( transient = 0; transient < 3; transient++)  
			{
				switch (transient)
				{
					case 0:	
							dpinforce("CSin", "0", 0.3, 0.0, MS_ALL );	
							lwait(100);	
							mcurun( SENSE_DIFF_SEQ, "Diff rise", 1 );		//output settling time to within 40mV
					break;
					
					case 1:	
							dpinforce("CSin", "1", 0.3, 0.0, MS_ALL );	//output settling time to within 40mV
							lwait(100);	
							mcurun( SENSE_DIFF_SEQ, "Diff fall", 1 );	
					break;
					
					case 2:	
							alarmset( ALARM_OVERRANGE, OFF );	// Expecting QMS to ovrrange at beginning of capture. This is OK.
							dpinforce("CSin", "1", 1.25, 0, MS_ALL );	//input overload recovery to within 40mV
							lwait(100);	
							mcurun( SENSE_DIFF_SEQ, "Diff recovery", 1 );
					break;
				}

			
				namearray( DIFF_OUT, NAMEARRAY_QMS_DSP, QMS2_GP, 1 );
				dspmovavg( DIFF_OUT, DIFF_OUT_AVG, 1, points, 4 );

				if( drv.Which_Plot(	PLOT_106_SENSE_AMPS) )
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

				if( transient == 2)
					alarmset( ALARM_OVERRANGE, ON );	// Turn alarm back on in order to capture real faults.
					
				if(fastBin()) return( msSiteStat( MS_ALL ) );
			}	// end transient (diff rise, fall, recovery)
		}

		cbitopen( C45_CSBUFFERTOCS2_OR_CS1_CS3_USRBIT_S4, C44_CSBUFFERTOCS1_OR_CS2_CS3_USRBIT_S4, C33_QMSTOMUX_OR_CS2O_CS3O_USRBIT_S4, C35_QMSDISC_CS2_OR_CS1_CS3_USRBIT_S4 );


		////////////////////////////////////////////////////
		// Common Mode recovery transient
		////////////////////////////////////////////////////
		cbitopen( C60_GNDDISC_OR_CSXM_USRBIT_S4, C43_CSXPMUXTOBUFFER_OR_DIV_USRBIT_S4 );
		cbitclose( C38_CSXP_CSXM_DISC_OR_COMMON_USRBIT_S4 );
		
		margin=0.1;
		
		for( idx = 0; idx < 3; idx++)  
		{
			switch (idx)
			{
				case 0:	
					cbitclose(	C45_CSBUFFERTOCS2_OR_CS1_CS3_USRBIT_S4,
								C35_QMSDISC_CS2_OR_CS1_CS3_USRBIT_S4 );

					points=	SENSE_DIFF_PTS/2;	 
					mcuconnect(MCU_CH8, "GROUP%d", QMS2_GP );
					break;
				case 1:		
					cbitopen(	C45_CSBUFFERTOCS2_OR_CS1_CS3_USRBIT_S4,
								C35_QMSDISC_CS2_OR_CS1_CS3_USRBIT_S4);
					cbitclose(	C44_CSBUFFERTOCS1_OR_CS2_CS3_USRBIT_S4,
								C33_QMSTOMUX_OR_CS2O_CS3O_USRBIT_S4 );
					
					mcuconnect(MCU_CH8, "GROUP%d", QMS2_GP );
					break;
				case 2:		
					cbitclose(	C45_CSBUFFERTOCS2_OR_CS1_CS3_USRBIT_S4,
								C35_QMSDISC_CS2_OR_CS1_CS3_USRBIT_S4);

					mcuconnect(MCU_CH8, "GROUP%d", QMS2_GP );
					break;
			}
			lwait(3 MSEC);

			dpinforce("CSin", "0", 0.25, -1, MS_ALL );	
			lwait(100);	

			alarmset( ALARM_OVERRANGE, OFF );
		
			mcurun( SENSE_DIFF_SEQ, "CM recovery", 1 );			
			
			namearray( DIFF_OUT, NAMEARRAY_QMS_DSP, QMS2_GP, 1 );
			alarmset( ALARM_OVERRANGE, ON );		
					
			if( drv.Which_Plot(	PLOT_106_SENSE_AMPS) )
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
				if( index1[site].value < 0 )
					index1[site].value = 0;
			}
			msLogResultAll(DSIndex++, index1, NUM_SITES);			// CM Overload recovery
			if(fastBin()) return( msSiteStat( MS_ALL ) );

			mcuconnect(MCU_CHLOFF, "GROUP%d", QMS2_GP );

		}	// end for(idx...

		cbitopen( C45_CSBUFFERTOCS2_OR_CS1_CS3_USRBIT_S4, C44_CSBUFFERTOCS1_OR_CS2_CS3_USRBIT_S4, C33_QMSTOMUX_OR_CS2O_CS3O_USRBIT_S4, C35_QMSDISC_CS2_OR_CS1_CS3_USRBIT_S4 );
		cbitclose( C43_CSXPMUXTOBUFFER_OR_DIV_USRBIT_S4 );
	}
	
	cbitopen( C38_CSXP_CSXM_DISC_OR_COMMON_USRBIT_S4 );
	cbitclose( C60_GNDDISC_OR_CSXM_USRBIT_S4 );

	
	qmsset(QMS2_GP, QMS_OFF, QMS_4MHZ );
	qmspedestal ( QMS2_GP, QMS_PED_OFF, 1.9, QMS_0p9X );
	qmsadcmode(QMS2_GP, QMS_ADC_OFF );

	////////////////////////////////////////////////////
	// Slew Time
	////////////////////////////////////////////////////
	apu12set( OOR_APU_GP, APU12_FV, 5.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );

	qtmumode( QTMU_GP, QTMU_TIMER, QTMU_ARMOUTOFF );
	cbitopen( C43_CSXPMUXTOBUFFER_OR_DIV_USRBIT_S4 );

	ten_pct = 1.25;	//CSxO Voltage at 10%
	ninty_pct = 2.49; //CSxO Voltage at 90%

	for( idx = 0; idx < 3; idx++)  
	{
		dpinforce("CSin", "0", 0.02, -0.19, MS_ALL );
		switch (idx)
		{
			case 0:	
				cbitclose(	C45_CSBUFFERTOCS2_OR_CS1_CS3_USRBIT_S4,
							C47_DPINTOTPROP_CS2O_OR_CS1O_CS3O_USRBIT_S4 );
				break;
			case 1:		
				cbitopen(	C45_CSBUFFERTOCS2_OR_CS1_CS3_USRBIT_S4,
							C47_DPINTOTPROP_CS2O_OR_CS1O_CS3O_USRBIT_S4);
				cbitclose(	C44_CSBUFFERTOCS1_OR_CS2_CS3_USRBIT_S4,
							C46_DPINTOTPROP_CS1O_OR_CS2O_CS3O_USRBIT_S4 );
				break;
			case 2:		
				cbitclose(	C45_CSBUFFERTOCS2_OR_CS1_CS3_USRBIT_S4,
							C47_DPINTOTPROP_CS2O_OR_CS1O_CS3O_USRBIT_S4);
				break;
		}
		lwait(3 MSEC);

		dpinrcvset("CSout",	 DPIN_RCV_IO, ninty_pct , ten_pct, MS_ALL );

		qtmustart( QTMU_GP, "CSout", QTMU_RCVL, QTMU_POS, 0, QTMU_NOFILTER, 0.0 );
		qtmustop( QTMU_GP, "CSout", QTMU_RCVH, QTMU_POS, 0, QTMU_NOFILTER, 0.0 );

		qtmuarm( QTMU_GP, "AUTO", 1, QTMU_EDGE, QTMU_POS );
		lwait( 1 MS );

		dpinforce("CSin", "1", 0.02, -0.19, MS_ALL );

		qtmumt( QTMU_GP, QTMU_READTIME, 100 );
		groupgetresults( results, NUM_SITES );

		FOR_EACH_SITE( site )
		{						//	Voltage Change		over	time in us
			results[site].value = ( ninty_pct - ten_pct ) / ( results[site].value*1E-3 );
		}

		msLogResultAll( DSIndex++, results );

		qtmuarm( QTMU_GP, "OFF", 1, QTMU_EDGE, QTMU_POS );
		qtmustart( QTMU_GP, "OFF", QTMU_RCVL, QTMU_POS, 0, QTMU_NOFILTER, 0.0 );
		qtmustop( QTMU_GP, "OFF", QTMU_RCVH, QTMU_POS, 0, QTMU_NOFILTER, 0.0 );

	}

	qtmumode( QTMU_GP, QTMU_OFF, QTMU_ARMOUTOFF );
	apu12set( OOR_APU_GP, APU12_FV, VOOR_MIN, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );

	////////////////////////////////////////////
	// cleanup
	////////////////////////////////////////////

	tmMap.b_chp.b.tm_chp_cs = 0;
	tmMap.b_chp.b.tm_chp_ps = 0;
	serial.write( tmMap.b_chp );
	serial.run();

	cbitclose( C38_CSXP_CSXM_DISC_OR_COMMON_USRBIT_S4 );
	cbitopen(	C43_CSXPMUXTOBUFFER_OR_DIV_USRBIT_S4,	
				C42_CSXOTOQMS_OR_BUFFER_USRBIT_S4, 
				C46_DPINTOTPROP_CS1O_OR_CS2O_CS3O_USRBIT_S4,
				C47_DPINTOTPROP_CS2O_OR_CS1O_CS3O_USRBIT_S4,
				C45_CSBUFFERTOCS2_OR_CS1_CS3_USRBIT_S4,
				C44_CSBUFFERTOCS1_OR_CS2_CS3_USRBIT_S4,
				C41_APUTOCSXO_OR_CP2_CP6_SC_USRBIT_S4);
				
	dpinforce("CSin", "-", 2.0, 1.0, MS_ALL );

	qmsset(QMS2_GP, QMS_OFF, QMS_4MHZ );
	qmspedestal ( QMS2_GP, QMS_PED_OFF, 1.9, QMS_0p9X );
	qmsadcmode(QMS2_GP, QMS_ADC_OFF );
	
	return( msSiteStat( MS_ALL ) );
} // END_ETS_PRGFLOW_FUNC CS_Trans


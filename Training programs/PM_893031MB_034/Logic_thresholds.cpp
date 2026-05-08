#include	"includes.h"

// Test Function: Logic_thresholds
ETS_PRGFLOW_FUNC Logic_thresholds( int DSIndex, LPCTSTR TestLabel )
{

	if (!characterization)
		return( msSiteStat( MS_ALL ) ); // Return w/status

    //////////////////////////////////////
    // Update test numbering information
    SetTestNumber( TestNmbr[DSIndex] );
    SetSubTestNumber( SubTestNmbr[DSIndex] );

	int	site;

	//unsigned long int full_payload [NUM_SITES];

	RESULTS_STR	index[NUM_SITES], rising[NUM_SITES], falling[NUM_SITES], hyst[NUM_SITES];

	int valid_index[NUM_SITES] = {1,1,1,1};	

	double	vbb;

	ACCUMULATOR_STR	Accum[NUM_SITES];

	mbits.set(	
				//VBB2_APU_c,			
				//FF1_APU_c,		
				PWM_DCHAN_c,
				FG_DCHAN_c,				  
				PULLUP_APU_c,	//making like ee_check.cpp so we can read xy coords from eeproms

				VBB1_SPU_c,
				//OUTA_SPU_c,
				PWM_APU_c,
				FG_APU_c,
				FF1_QMS_c,
				FF1_APU_c,
				FF2_APU_c
			
				);	
	cbitclose(	FF1_TO_PULLUP, FF2_TO_PULLUP);
	lwait( 2 MSEC );

	vbb = VBB_NOM;
	sp100setcapload( GP_VBB_SPU, SP_FV, vbb, SP_100V, SP_100MA, 5 );
	apu12set( GP_PU_APU, APU12_FV, FF1_PU_V, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );		// check pullup voltage		
//	sp100set ( GP_VCP_SPU, SP_FV, 7.2, SP_30V, SP_10MA );

	lwait(4 MSEC );

//FG logic thresholds

	FOR_EACH_SITE( site )
		payload[site] = TEST_CNTRL_UNLOCK_CODE;
	serial_write( TEST_CNTRL_UNLOCK, payload, 2 );

	FOR_EACH_SITE( site )								
		payload[site] = TESTMODE_ENABLE;	
	serial_write( TEST_CNTRL_1, payload, 2 );

	FOR_EACH_SITE( site )						//FG schmitt output to FF1				
		payload[site] = 0x0084;	
	serial_write( TC_TM_DIGMUX, payload, 2 );

	dssforcems	( DSS_ALL_ACTIVE_SITES,   "ZZZZ ZZZZ");



	apu12set		( GP_FG_APU, APU12_FVAWG, LOGIC_THRESHOLD_AWG_Data[0], APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	apu12awgselect	( GP_FG_APU, LOGIC_THRESHOLD_AWG, 1, LOGIC_THRESHOLD_PTS, 0 );


	// Setup QMS to digitize output voltage
	qmsset	( GP_FF1_QMS, QMS_5V, QMS_400KHZ );
	qmsadcmode	( GP_FF1_QMS, QMS_ADC16);
	apu12adcmode( GP_FG_APU, APU12_MV, 1 );

	mclkmode(MCLK_CH0,MCLK_CLOCK,2000,0); //clock to 10khz
	mclkchannel( MCLK_CH0, "GROUP%d, GROUP%d", GP_FG_APU, GP_FF1_QMS );

	lwait( 1 MSEC );
	
	mclkstart( MCLK_SGL , LOGIC_THRESHOLD_SEQ );			
	mclkstop();

	namearray( FF1_CAPT, NAMEARRAY_QMS_DSP,	GP_FF1_QMS,	1 );
	//blockread( GP_FG_APU, LOGIC_THRESHOLD_PTS );
	namearray ( FG_CAPT, NAMEARRAY_APU12ADC, GP_FG_APU, 1 ); 

	mclkchannel( MCLK_CHLOFF, "GROUP%d, GROUP%d", GP_FG_APU, GP_FF1_QMS );
	apu12set( GP_FG_APU, APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );		
	
	
	dspwhereat( FF1_CAPT, 1, LOGIC_THRESHOLD_PTS/2, 1.0 );
	groupgetresults( index, NUM_SITES);
	
	//initialize results structures
	groupgetresults( falling, NUM_SITES);
	groupgetresults( rising, NUM_SITES);				
	groupgetresults( hyst, NUM_SITES);	

	FOR_EACH_SITE(site )
	{
		valid_index[site] = (int)index[site].value;

		if( index[site].value > 0 && index[site].value < LOGIC_THRESHOLD_PTS )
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
	average			(FG_CAPT, USE_ACCUM, USE_ACCUM);
	groupgetresults		(rising, NUM_SITES);

	dspwhereat( FF1_CAPT, LOGIC_THRESHOLD_PTS-1, LOGIC_THRESHOLD_PTS/2, 1.0);
	groupgetresults( index, NUM_SITES);

	FOR_EACH_SITE(site )
	{
		valid_index[site] = (int)index[site].value;

		if( index[site].value > 0 && index[site].value < LOGIC_THRESHOLD_PTS )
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
	average			(FG_CAPT, USE_ACCUM, USE_ACCUM);
	groupgetresults		(falling, NUM_SITES);

	FOR_EACH_SITE( site )
		hyst[site].value = 1000*(rising[site].value - falling[site].value);

	msLogResultAll( DSIndex++, rising);
	msLogResultAll( DSIndex++, falling);
	msLogResultAll( DSIndex++, hyst);


//PWM logic thresholds


	FOR_EACH_SITE( site )						//PWM schmitt output to FF1				
		payload[site] = 0x0083;	
	serial_write( TC_TM_DIGMUX, payload, 2 );

	dssforcems	( DSS_ALL_ACTIVE_SITES,   "ZZZZ ZZZZ");

	apu12set		( GP_PWM_APU, APU12_FVAWG, LOGIC_THRESHOLD_AWG_Data[0], APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	apu12awgselect	( GP_PWM_APU, LOGIC_THRESHOLD_AWG, 1, LOGIC_THRESHOLD_PTS, 0 );


	// Setup QMS to digitize output voltage
	qmsset	( GP_FF1_QMS, QMS_5V, QMS_400KHZ );
	qmsadcmode	( GP_FF1_QMS, QMS_ADC16);
	apu12adcmode( GP_PWM_APU, APU12_MV, 1 );

	mclkchannel( MCLK_CH0, "GROUP%d, GROUP%d", GP_PWM_APU, GP_FF1_QMS );

	lwait( 1 MSEC );
	
	mclkstart( MCLK_SGL , LOGIC_THRESHOLD_SEQ );			
	mclkstop();

	namearray( FF1_CAPT, NAMEARRAY_QMS_DSP,	GP_FF1_QMS,	1 );
	//blockread( GP_PWM_APU, LOGIC_THRESHOLD_PTS );
	namearray ( PWM_CAPT, NAMEARRAY_APU12ADC, GP_PWM_APU, 1 ); 

	mclkchannel( MCLK_CHLOFF, "GROUP%d, GROUP%d", GP_PWM_APU, GP_FF1_QMS );
	apu12set( GP_PWM_APU, APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );		
	
	
	dspwhereat( FF1_CAPT, 1, LOGIC_THRESHOLD_PTS/2, 1.0 );
	groupgetresults( index, NUM_SITES);
	
	//initialize results structures
	groupgetresults( falling, NUM_SITES);
	groupgetresults( rising, NUM_SITES);				
	groupgetresults( hyst, NUM_SITES);	

	FOR_EACH_SITE(site )
	{
		valid_index[site] = (int)index[site].value;

		if( index[site].value > 0 && index[site].value < LOGIC_THRESHOLD_PTS )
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
	average			(PWM_CAPT, USE_ACCUM, USE_ACCUM);
	groupgetresults		(rising, NUM_SITES);

	dspwhereat( FF1_CAPT, LOGIC_THRESHOLD_PTS-1, LOGIC_THRESHOLD_PTS/2, 1.0);
	groupgetresults( index, NUM_SITES);

	FOR_EACH_SITE(site )
	{
		valid_index[site] = (int)index[site].value;

		if( index[site].value > 0 && index[site].value < LOGIC_THRESHOLD_PTS )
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
	average			(PWM_CAPT, USE_ACCUM, USE_ACCUM);
	groupgetresults		(falling, NUM_SITES);

	FOR_EACH_SITE( site )
		hyst[site].value = 1000*(rising[site].value - falling[site].value);

	msLogResultAll( DSIndex++, rising);
	msLogResultAll( DSIndex++, falling);
	msLogResultAll( DSIndex++, hyst);

//FF2 logic thresholds

	cbitopen(FF2_TO_PULLUP);
	lwait( 2 MSEC );

	FOR_EACH_SITE( site )						//disable FF2 open drain		
		payload[site] = 0x0400;	
	serial_write( TEST_CNTRL_3, payload, 2 );

	FOR_EACH_SITE( site )						//FF2 schmitt output to FF1				
		payload[site] = 0x0082;	
	serial_write( TC_TM_DIGMUX, payload, 2 );

	dssforcems	( DSS_ALL_ACTIVE_SITES,   "ZZZZ ZZZZ");
	apu12set		( GP_FF2_APU, APU12_FVAWG, LOGIC_THRESHOLD_AWG_Data[0], APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	apu12awgselect	( GP_FF2_APU, LOGIC_THRESHOLD_AWG, 1, LOGIC_THRESHOLD_PTS, 0 );

	// Setup QMS to digitize output voltage
	qmsset	( GP_FF1_QMS, QMS_5V, QMS_400KHZ );
	qmsadcmode	( GP_FF1_QMS, QMS_ADC16);
	apu12adcmode( GP_FF2_APU, APU12_MV, 1 );

	mclkchannel( MCLK_CH0, "GROUP%d, GROUP%d", GP_FF2_APU, GP_FF1_QMS );

	lwait( 1 MSEC );
	
	mclkstart( MCLK_SGL , LOGIC_THRESHOLD_SEQ );			
	mclkstop();

	namearray( FF1_CAPT, NAMEARRAY_QMS_DSP,	GP_FF1_QMS,	1 );
	//blockread( GP_FF2_APU, LOGIC_THRESHOLD_PTS );
	namearray ( FF2_CAPT, NAMEARRAY_APU12ADC, GP_FF2_APU, 1 ); 

	mclkchannel( MCLK_CHLOFF, "GROUP%d, GROUP%d", GP_FF2_APU, GP_FF1_QMS );
	apu12set( GP_FF2_APU, APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );		
	
	
	dspwhereat( FF1_CAPT, 1, LOGIC_THRESHOLD_PTS/2, 0.3 );
	groupgetresults( index, NUM_SITES);
	
	//initialize results structures
	groupgetresults( falling, NUM_SITES);
	groupgetresults( rising, NUM_SITES);				
	groupgetresults( hyst, NUM_SITES);	

	FOR_EACH_SITE(site )
	{
		valid_index[site] = (int)index[site].value;

		if( index[site].value > 0 && index[site].value < LOGIC_THRESHOLD_PTS )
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
	average			(FF2_CAPT, USE_ACCUM, USE_ACCUM);
	groupgetresults		(rising, NUM_SITES);

	dspwhereat( FF1_CAPT, LOGIC_THRESHOLD_PTS-1, LOGIC_THRESHOLD_PTS/2, 0.3);
	groupgetresults( index, NUM_SITES);

	FOR_EACH_SITE(site )
	{
		valid_index[site] = (int)index[site].value;

		if( index[site].value > 0 && index[site].value < LOGIC_THRESHOLD_PTS )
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
	average			(FF2_CAPT, USE_ACCUM, USE_ACCUM);
	groupgetresults		(falling, NUM_SITES);

	FOR_EACH_SITE( site )
		hyst[site].value = 1000*(rising[site].value - falling[site].value);

	msLogResultAll( DSIndex++, rising);
	msLogResultAll( DSIndex++, falling);
	msLogResultAll( DSIndex++, hyst);


//FF1 logic thresholds

	mbits.set(	
				FF1_QMS_o,
				FF2_QMS_c
				);
	cbitopen(FF1_TO_PULLUP);
	cbitclose(FF2_TO_PULLUP);
	lwait( 2 MSEC );


	FOR_EACH_SITE( site )						//disable FF1 open drain		
		payload[site] = 0x0800;	
	serial_write( TEST_CNTRL_3, payload, 2 );

	FOR_EACH_SITE( site )						//FF1 schmitt output to FF2			
		payload[site] = 0x8100;	
	serial_write( TC_TM_DIGMUX, payload, 2 );

	dssforcems	( DSS_ALL_ACTIVE_SITES,   "ZZZZ ZZZZ");
	apu12set		( GP_FF1_APU, APU12_FVAWG, LOGIC_THRESHOLD_AWG_Data[0], APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	apu12awgselect	( GP_FF1_APU, LOGIC_THRESHOLD_AWG, 1, LOGIC_THRESHOLD_PTS, 0 );


	// Setup QMS to digitize output voltage
	qmsset	( GP_FF2_QMS, QMS_5V, QMS_400KHZ );
	qmsadcmode	( GP_FF2_QMS, QMS_ADC16);


	//apu12set( GP_FG_APU, APU12_FI, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );		

	//apu12adcmode( GP_VBB_APU, APU12_ADC_OFF, 1 );
	apu12adcmode( GP_FF1_APU, APU12_MV, 1 );

	mclkchannel( MCLK_CH0, "GROUP%d, GROUP%d", GP_FF1_APU, GP_FF2_QMS );

	lwait( 1 MSEC );
	
	mclkstart( MCLK_SGL , LOGIC_THRESHOLD_SEQ );			
	mclkstop();

	namearray( FF2_CAPT, NAMEARRAY_QMS_DSP,	GP_FF2_QMS,	1 );
	//blockread( GP_FF1_APU, LOGIC_THRESHOLD_PTS );
	namearray ( FF1_CAPT, NAMEARRAY_APU12ADC, GP_FF1_APU, 1 ); 

	mclkchannel( MCLK_CHLOFF, "GROUP%d, GROUP%d", GP_FF1_APU, GP_FF2_QMS );
	apu12set( GP_FF1_APU, APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );		
	
	
	dspwhereat( FF2_CAPT, 1, LOGIC_THRESHOLD_PTS/2, 0.3 );
	groupgetresults( index, NUM_SITES);
	
	//initialize results structures
	groupgetresults( falling, NUM_SITES);
	groupgetresults( rising, NUM_SITES);				
	groupgetresults( hyst, NUM_SITES);	

	FOR_EACH_SITE(site )
	{
		valid_index[site] = (int)index[site].value;

		if( index[site].value > 0 && index[site].value < LOGIC_THRESHOLD_PTS )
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
	average			(FF1_CAPT, USE_ACCUM, USE_ACCUM);
	groupgetresults		(rising, NUM_SITES);

	dspwhereat( FF2_CAPT, LOGIC_THRESHOLD_PTS-1, LOGIC_THRESHOLD_PTS/2, 0.3);
	groupgetresults( index, NUM_SITES);

	FOR_EACH_SITE(site )
	{
		valid_index[site] = (int)index[site].value;

		if( index[site].value > 0 && index[site].value < LOGIC_THRESHOLD_PTS )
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
	average			(FF1_CAPT, USE_ACCUM, USE_ACCUM);
	groupgetresults		(falling, NUM_SITES);

	FOR_EACH_SITE( site )
		hyst[site].value = 1000*(rising[site].value - falling[site].value);

	msLogResultAll( DSIndex++, rising);
	msLogResultAll( DSIndex++, falling);
	msLogResultAll( DSIndex++, hyst);


	mclkmode(MCLK_CH0,MCLK_CLOCK,200,0); //clock to 100kHz

	apu12set( GP_PU_APU, APU12_OFF, FF1_PU_V, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );		// check pullup voltage		
	sp100setcapload( GP_VBB_SPU, SP_OFF, vbb, SP_100V, SP_100MA, 5 );
	qmsset(GP_QMS, QMS_OFF, QMS_100KHZ );
	qmsadcmode(GP_QMS, QMS_ADC_OFF );


	mbits.set(	
				//VBB2_APU_c,			
				//FF1_APU_c,		
				PWM_DCHAN_o,
				FG_DCHAN_o,				  
				PULLUP_APU_o,	//making like ee_check.cpp so we can read xy coords from eeproms

				VBB1_SPU_o,
				//OUTA_SPU_c,
				PWM_APU_o,
				FG_APU_o,
				FF1_APU_o,
				FF2_APU_o,
				FF1_QMS_o,
				FF2_QMS_o
			
				);
	cbitopen(FF1_TO_PULLUP, FF2_TO_PULLUP);
	lwait( 2 MSEC );



    return( msSiteStat( MS_ALL ) ); // Return w/status
} // END_ETS_PRGFLOW_FUNC

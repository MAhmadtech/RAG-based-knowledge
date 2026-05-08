#include	"includes.h"
#include	"Charge_Pump.h"

// Test Function: Charge_Pump
ETS_PRGFLOW_FUNC Charge_Pump( int DSIndex, LPCTSTR TestLabel )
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


	double		vbb,
				hyst[NUM_SITES];
								
	RESULTS_STR	freq_results[NUM_SITES],
				index[NUM_SITES],
				results[NUM_SITES],
				rising[NUM_SITES],
				falling[NUM_SITES];

	ACCUMULATOR_STR	accum[NUM_SITES];

	int		site,
			valid_index[NUM_SITES] = {1,1,1,1};

	dspfreedata(FF1_CAPT);
	
	// Config and Powerup ~ Initially force VCP and enter testmode normal operation, then allow CP to free run
	vbb =	VBB_NOM;  		

	mbits.set(	VBB1_APU_o,
				VBB2_MPU_c,
				
				FF2_QMS_c,

				FG_DCHAN_c,
				PWM_DCHAN_c,

				VCP_SPU_c, 
				VBB2_SPU_LO_c,
				_SPUB_GND_c,
 
				PULLUP_APU_c );		// QMS w/ pullup to NFLT; SPU1 from VBB to VCP	

	cbitclose ( FF1_TO_PULLUP, FF2_TO_PULLUP );
	lwait( 2 MSEC );
	
	vbbmpu	= true;


	mpuset( GP_VBB_MPU, MPU_FV_LO_CHAN, MPU_40V_40MA, vbb, 0.030, -0.030 );
	lwait( 2 MSEC );
	
	FOR_EACH_SITE( site )
		payload[site] = TEST_CNTRL_UNLOCK_CODE;
	serial_write( TEST_CNTRL_UNLOCK, payload, 2 );

	FOR_EACH_SITE( site )														
		payload[site] = TESTMODE_ENABLE ;
	serial_write( TEST_CNTRL_1, payload, 2 );	

	FOR_EACH_SITE( site )								
		payload[site] = 0xFF;	//turn on the charge pump
	serial_write( 0xA5, payload, 2 );


	lwait ( 2 MSEC );

	//Read_Serial( EE_ANALOG_TRIM, 2 );		// Need to unlock to read or just write???  0x00BF 1 to unlock

	apu12set( GP_PU_APU, APU12_FV, FF1_PU_V, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );		//NFLT pullup

	sp100set( GP_VCP_SPU, SP_FI, ICPREG_LOAD_200UA, SP_10V, SP_2MA);
	lwait ( 1 MSEC );
	sp100mv( GP_VCP_SPU, SP_MV_1X, SP_MI_1X, 100, 13.0 );
	groupgetresults( results, NUM_SITES);
	
	msLogResultAll( DSIndex++, results);
	if fastBin()	return( msSiteStat( MS_ALL ) );

	// Set Vcp
	FOR_EACH_SITE( site )
	{
		// Error checking
		if( (results[site].value<5.7) || (results[site].value>8.5) )
			results[site].value=7;
		Vcp_forced_Vbb12[site] = results[site].value+0.2;
	}

	vbb =	8;	//CAS calls for Vbb 8V for this line item
	mpuset( GP_VBB_MPU, MPU_FV_LO_CHAN, MPU_40V_40MA, vbb+1, 0.030, -0.030 );	//to remove spike on CP1
	lwait( 1 MSEC );
	mpuset( GP_VBB_MPU, MPU_FV_LO_CHAN, MPU_40V_40MA, vbb, 0.030, -0.030 );
	lwait( 1 MSEC );
	sp100mv( GP_VCP_SPU, SP_MV_1X, SP_MI_1X, 100, 13.0 ); 
	groupgetresults( results, NUM_SITES);

	msLogResultAll( DSIndex++, results);
	if fastBin()	return( msSiteStat( MS_ALL ) );

	FOR_EACH_SITE( site )								
		payload[site] = 0x20;	//turn off the charge pump
	serial_write( 0xAA, payload, 2 );

	// Set Vcp
	FOR_EACH_SITE( site )
	{
		// Error checking
		if( (results[site].value<5.7) || (results[site].value>8.5) )
			results[site].value=7;

		Vcp_forced_Vbb7[site] = results[site].value+0.2;
	}

	sp100set( GP_VCP_SPU, SP_OFF, 7.0, SP_30V, SP_10MA);		
	lwait( 2 MSEC );
	////DSIndex++;
	////SetSubTestNumber( SubTestNmbr[DSIndex] );

	vbb = VBB_MIN;
	mpuset( GP_VBB_MPU, MPU_FV_LO_CHAN, MPU_40V_40MA, vbb, 0.030, -0.030 );
	lwait( 2 MSEC );
	sp100set( GP_VCP_SPU, SP_FVAWG, 7.0, SP_30V, SP_10MA);		
	lwait( 2 MSEC );


	FOR_EACH_SITE( site )
		payload[site] = TEST_CNTRL_UNLOCK_CODE;
	serial_write( TEST_CNTRL_UNLOCK, payload, 2 );

	FOR_EACH_SITE( site )														
		payload[site] = TESTMODE_ENABLE ;
	serial_write( TEST_CNTRL_1, payload, 2 );	


	////FOR_EACH_SITE( site )								
	////	payload[site] = 0x0;	//turn off the charge pump
	////serial_write( 0xA5, payload, 2 );


	FOR_EACH_SITE( site )
		payload[site] = (MUX_CPOK<<8) | DMUX_FF2;
	serial_write( TC_TM_DIGMUX, payload, 2 );


	if ( GetUserSwitch( GP1 ) || GetUserSwitch( GP4 ))		//if trim is enabled
	{
		FOR_EACH_SITE( site )
			payload[site] = eeprom_data[site].VBG_trim | eeprom_data[site].PLL_trim | eeprom_data[site].Ibias_trim;	//load defaults
		serial_write( SHADOW_ANALOG_TRIM, payload, 2 );
	}


	qmsset	(GP_CP1_QMS, QMS_10V, QMS_400KHZ );	
	qmsset (GP_FF1_QMS, QMS_10V, QMS_400KHZ );

	dspmode ( GP_VCP_SPU, DSP_SP100, SP100_VON );
	sp100adcmode ( GP_VCP_SPU, SP_MV_1X, SP_MI_OFF, 1 );
	sp100awgselect (GP_VCP_SPU, VCP_UVLO_AWG);

	mclkchannel( MCLK_CH0, "GROUP%d, GROUP%d",  GP_FF1_QMS, GP_VCP_SPU );		
	mclkmode(MCLK_CH0,MCLK_CLOCK,300,0); 

	qmsadcmode ( GP_FF1_QMS, QMS_ADC12);
	mclkmode(MCLK_CH0,MCLK_CLOCK,400,0); //clock to 50khz

	mclkstart( MCLK_SGL , VCP_UVLO_SEQ );	
	mclkstop();

	namearray( VCP_UVLO_AWG, NAMEARRAY_SP100_AWG, GP_VCP_SPU, 1 );
	namearray( VCP_AWG_CAP, NAMEARRAY_SP100_VADC_DSP, GP_VCP_SPU, 1 );	//  shoudn't need use ideal awg
	namearray( FF1_CAPT, NAMEARRAY_QMS_DSP, GP_FF1_QMS, 1 );

	mclkmode(MCLK_CH0,MCLK_CLOCK,200,0); //clock to 10khz

	// plots
	if (which_plots[CPumpPlots])
	{
		dsp_dsptohost( FF1_CAPT, FF1_CAPT, 1, VCP_UVLO_PTS );
		dsp_dsptohost( VCP_AWG_CAP, VCP_AWG_CAP, 1, VCP_UVLO_PTS );
		plotoverlay( FF1_CAPT, ADD_OVERLAY );
		plotoverlaytitles( "VCP UVLO", "Time" );
		plotoverlay( VCP_UVLO_AWG, ADD_OVERLAY );
		plotoverlay( VCP_AWG_CAP, SHOW_OVERLAY );
	}

	// Falling
	dspwhereat( FF1_CAPT, VCP_UVLO_PTS/2, 10, FF1_PU_V/2 );
	groupgetresults( index, NUM_SITES );

	FOR_EACH_SITE( site )
	{
		if( index[site].value > 0 && index[site].value < (VCP_UVLO_PTS/2 + 1) )
		{
			accum[site].start = (int)index[site].value + 1;
			accum[site].stop = (int)index[site].value + 1;
		}
		else
		{
			accum[site].start = 1;
			accum[site].stop = 1;
		}
	}

	groupsetaccumulator( accum, NUM_SITES );

	dspaverage(VCP_AWG_CAP, USE_ACCUM, USE_ACCUM );
	groupgetresults( falling, NUM_SITES );

	// Rising
	dspwhereat( FF1_CAPT, VCP_UVLO_PTS - 10, VCP_UVLO_PTS/2 ,  FF1_PU_V/2 );
	groupgetresults( index, NUM_SITES );

	FOR_EACH_SITE( site )
	{
		if( index[site].value > (VCP_UVLO_PTS/2 -1) && index[site].value < (VCP_UVLO_PTS-10) )
		{
			accum[site].start = (int)index[site].value;
			accum[site].stop = (int)index[site].value;
		}
		else
		{
			accum[site].start = 1;
			accum[site].stop = 1;
		}
	}

	groupsetaccumulator( accum, NUM_SITES );

	dspaverage(VCP_AWG_CAP, USE_ACCUM, USE_ACCUM );
	groupgetresults( rising, NUM_SITES );

	//80	0	CP_VCP_UVLO_Falling
	//80	1	CP_VCP_UVLO_Rising
	msLogResultAll( DSIndex++, falling );
	msLogResultAll( DSIndex++, rising );
				
	FOR_EACH_SITE(site)
	{
		hyst[site] = (rising[site].value - falling[site].value)*1E3;
		msLogResult(site, DSIndex, hyst[site] );
	}
	DSIndex++;
	SetSubTestNumber(SubTestNmbr[DSIndex]);
	if fastBin()	return( msSiteStat( MS_ALL ) );


	qmsadcmode ( GP_FF1_QMS, QMS_ADC_OFF);
	sp100adcmode ( GP_VCP_SPU, SP_MV_OFF, SP_MI_OFF, 1 );
	dspmode ( GP_VCP_SPU, DSP_SP100, SP100_OFF );
	mclkchannel( MCLK_CHLOFF, "GROUP%d, GROUP%d",  GP_FF1_QMS, GP_VCP_SPU );	
	mclkmode(MCLK_CH0,MCLK_CLOCK,200,0); //clock to 100khz
	apu12set( GP_PU_APU, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );				
	lwait (500);
	cbitopen (FF1_TO_PULLUP, FF2_TO_PULLUP);
	
	mpuset( GP_VBB_MPU, MPU_FV_LO_CHAN, MPU_40V_40MA, 1, 0.030, -0.030 );
	lwait (8 MSEC);
	mpuset( GP_VBB_MPU, MPU_FV_LO_CHAN, MPU_40V_40MA, 6.0, 0.030, -0.030 );		//run at vbb=6 rather than 5.5V to remove spikes on CP2

	////FOR_EACH_SITE( site )														
	////	payload[site] = RESET_PART ;
	////serial_write( TEST_CNTRL_1, payload, 2 );	

	FOR_EACH_SITE( site )
		payload[site] = TEST_CNTRL_UNLOCK_CODE;
	serial_write( TEST_CNTRL_UNLOCK, payload, 2 );

	FOR_EACH_SITE( site )														
		payload[site] = TESTMODE_ENABLE ;
	serial_write( TEST_CNTRL_1, payload, 2 );	

	FOR_EACH_SITE( site )								
		payload[site] = 0xFF;	//turn on the charge pump
	serial_write( 0xA5, payload, 2 );


	mbits.set(	FF1_QMS_o, FF2_QMS_o, CP1_QMS_c	);							

	sp100set( GP_VCP_SPU, SP_FI, -0.020, SP_30V, SP_10MA);		// small load else binormal freq distribution
	alarmset( ALARM_OVERRANGE, OFF );//Turn off alarm to adopt NEW Eagle shell. Changing range in voltage and freq affect the test.
	// Charge Pump Timing
	//qmsset			(GP_CP1_QMS, QMS_10V, QMS_400KHZ );		
	qmsadcmode		(GP_CP1_QMS, QMS_ADC12 );
	qmspedestal		(GP_CP1_QMS, QMS_PED_ON, 6, QMS_0p9X);

	///////////////////////////////////////////////////////////////////////////////////////////////////////////
	//								Connect clocks	-Initialize clocks and divider values					 //	
	///////////////////////////////////////////////////////////////////////////////////////////////////////////
	double			mclk_freq = MASTER_CLOCK_FREQ_20MHZ;		// Reset Clocks and DSS Timing to Default State
	long			mclk_divider = (long)DIVIDER_10MHZ_FROM_20MHZ_MASTER;
	double			sample_rate = 1E6*mclk_freq/mclk_divider;

	///////////////////////////////////////////////////////////////////////////////////////////////////////////
	//								Program clocks															 //	
	///////////////////////////////////////////////////////////////////////////////////////////////////////////

	prog_clocks		(mclk_freq,								// Master clock freq
					MCLK_CH0,
					MCLK_CLOCK,
					mclk_divider);							// MCLK channel, mode, and divider

	mclkchannel( MCLK_CH0, "GROUP%d",  GP_CP1_QMS);		
	lwait(1 MSEC);	
	mclkstart( MCLK_SGL,CPTIME_SEQ );  mclkstop();						

	/////////////////////////////////////////////////////////
	// Analyze data for CP1 
	// Data transfer and name array
	/////////////////////////////////////////////////////////
	namearray		(CP1FreqCap,NAMEARRAY_QMS_DSP,GP_CP1_QMS,1);


	// Remove the load on the pump
	sp100set		(GP_VCP_SPU, SP_OFF, 0, SP_10V, SP_2MA );

	/////////////////////////////////////////////////////////
	// Clean-up qms connections
	/////////////////////////////////////////////////////////
	qmsset			(GP_CP1_QMS, QMS_OFF, QMS_4MHZ );		
	qmsadcmode		(GP_CP1_QMS, QMS_ADC_OFF );

	mbits.set(	CP1_QMS_o, 
				CP2_QMS_c	);		// QMS off CP1 onto CP2


	// Plotting ************************************************
	if (which_plots[CPumpPlots])
	{	
		dsp_dsptohost		(CP1FreqCap, CP1FreqCap, 1, CPTIME_PTS);
		plotoverlaytitles	("Charge Pump Frequency and Levels on CP1 and CP2", "");
		plotoverlay			(CP1FreqCap, SHOW_OVERLAY);
	}

	///////////////////////////////////////////////////////////////
	// Timing Calculations on CP1
	///////////////////////////////////////////////////////////////
	dspaverage		(CP1FreqCap, 1, CPTIME_PTS);
	groupgetresults	(freq_results, NUM_SITES);

	FOR_EACH_SITE(site )
	{
		
		if((freq_results[site].value<10.5 && freq_results[site].value>7.5) || (freq_results[site].value<4.5 && freq_results[site].value>1.5 ) )
			freq_results[site].value=0;
		else
			freq_results[site].value=1;

	}
	msLogResultAll( DSIndex++, freq_results);
	if fastBin() return FAILURE;				// Return if all sites fail

	// Use the DSP routine to calculate the average frequency - returns the value in Hz
	dspavgfreq		(CP1FreqCap, 315, CPTIME_PTS, sample_rate);
	groupgetresults	(freq_results, NUM_SITES);

	// Store the results in kHz
	FOR_EACH_SITE( site )
		cptiming.CP1_frequency[site]= freq_results[site].value*1E-3; // scale to kHz
	
	//===========================================
	// Datalog results on CP1 
	//===========================================
	FOR_EACH_SITE(site )
		msLogResult	(site, DSIndex,		cptiming.CP1_frequency[site]);

	DSIndex++;
	SetSubTestNumber( SubTestNmbr[DSIndex]);
	if fastBin() return FAILURE;				// Return if all sites fail

	///////////////////////////////////////////////////////////////////////////
	// CP2 *******************													
	sp100set( GP_VCP_SPU, SP_FI, -0.020, SP_30V, SP_10MA);		// small load else binormal freq distribution

	// Charge Pump Timing
	qmsset			(GP_CP2_QMS, QMS_10V, QMS_400KHZ );		
	//qmspedestal		(GP_CP1_QMS, QMS_PED_OFF, 6, QMS_0p9X);
	qmspedestal		(GP_CP2_QMS, QMS_PED_ON, 6, QMS_0p9X);
	qmsadcmode		(GP_CP2_QMS, QMS_ADC12 );

	mclkstart( MCLK_SGL,CPTIME_SEQ );  mclkstop();						
	
	/////////////////////////////////////////////////////////
	// Analyze data for CP2 
	// Data transfer and name array
	/////////////////////////////////////////////////////////
	namearray		(CP2FreqCap,NAMEARRAY_QMS_DSP,GP_CP2_QMS,1);

	// Remove the load on the pump
	sp100set		(GP_VCP_SPU, SP_OFF, 0, SP_10V, SP_2MA );		// remove small load 

	/////////////////////////////////////////////////////////
	// Clean-up qms connections
	/////////////////////////////////////////////////////////
	qmsset			(GP_CP2_QMS, QMS_OFF, QMS_4MHZ );		
	qmspedestal		(GP_CP2_QMS, QMS_PED_OFF, 6, QMS_0p9X);
	qmsadcmode		(GP_CP2_QMS, QMS_ADC_OFF );

	mbits.set( CP2_QMS_o);		// QMS off CP2
	alarmset( ALARM_OVERRANGE, ON );

	// Plotting ***************************************************************
	if (which_plots[CPumpPlots])
	{	
		dsp_dsptohost		(CP2FreqCap, CP2FreqCap, 1, CPTIME_PTS);
		plotoverlaytitles	("Charge Pump Frequency and Levels on CP1 and CP2", "");
		plotoverlay			(CP2FreqCap, SHOW_OVERLAY);
	}

	///////////////////////////////////////////////////////////////
	// Timing Calculations on CP2
	///////////////////////////////////////////////////////////////
	dspaverage		(CP2FreqCap, 1, CPTIME_PTS);
	groupgetresults	(freq_results, NUM_SITES);

	FOR_EACH_SITE(site )
	{
		
		if((freq_results[site].value<10.5 && freq_results[site].value>7.5) || (freq_results[site].value<4.5 && freq_results[site].value>1.5 ) )
			freq_results[site].value=0;
		else
			freq_results[site].value=1;

	}
	msLogResultAll( DSIndex++, freq_results);
	if fastBin() return FAILURE;				// Return if all sites fail

	// Use the DSP routine to calculate the average frequency - returns the value in Hz
	dspavgfreq		(CP2FreqCap, 315, CPTIME_PTS, sample_rate);
	groupgetresults	(freq_results, NUM_SITES);

	// Store the results in kHz
	FOR_EACH_SITE( site )
		cptiming.CP2_frequency[site] = freq_results[site].value*1E-3; // scale to kHz

	mclkchannel( MCLK_CHLOFF, "GROUP%d",  GP_CP1_QMS);		

	//===========================================
	// Datalog results on CP2
	//===========================================
	FOR_EACH_SITE(site )
		msLogResult	(site, DSIndex,	cptiming.CP2_frequency[site]);

	DSIndex++;
	SetSubTestNumber( SubTestNmbr[DSIndex]);
	if fastBin() return FAILURE;				// Return if all sites fail

	mclk_freq = MASTER_CLOCK_FREQ_20MHZ;
	mclk_divider = DIVIDER_100KHZ_FROM_20MHZ_MASTER;
	prog_clocks	(	mclk_freq,			// Master clock freq
					MCLK_CH0,			// MCLK channel
					MCLK_CLOCK,			// MCLK mode
					mclk_divider);		// MCLK divider


	FOR_EACH_SITE( site )														
		payload[site] = 0x10 ;
	serial_write( 0xB4, payload, 2 );	

	//don't reduce these delays, due to negative spikes on CP pins
	lwait (8 MSEC);
	vbb = VBB_MIN;
	mpuset( GP_VBB_MPU, MPU_FV_LO_CHAN, MPU_40V_40MA, vbb, 0.030, -0.030 );
	lwait (8 MSEC);
	Cpump_LoadLineRegulation( vbb );

	vbb = VBB_NOM;
	mpuset( GP_VBB_MPU, MPU_FV_LO_CHAN, MPU_40V_40MA, vbb, 0.030, -0.030 );
	lwait(8 MSEC);
	Cpump_LoadLineRegulation( vbb );

	vbb = VBB_MAX;

	Cpump_LoadLineRegulation( vbb );	//spike, cp noise on vbb
	if fastBin()	return( msSiteStat( MS_ALL ) );

	CpumpRegulationMeasurements(DSIndex);
	if fastBin()	return( msSiteStat( MS_ALL ) );

	FOR_EACH_SITE( site )
		payload[site] = TEST_CNTRL_UNLOCK_CODE;
	serial_write( TEST_CNTRL_UNLOCK, payload, 2 );

	FOR_EACH_SITE( site )														
		payload[site] = TESTMODE_ENABLE ;
	serial_write( TEST_CNTRL_1, payload, 2 );	

	FOR_EACH_SITE( site )								
		payload[site] = 0x0;	//turn off the charge pump to remove CP1 spike
	serial_write( 0xA5, payload, 2 );

	///////////
	// CLEAN UP
	///////////
	//apu12set( GP_VREF_APU,	APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );	
	apu12set( GP_PU_APU,	APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );		//NFLT pullup
	
	sp100set(GP_VCP_SPU, SP_OFF, 0, SP_10V, SP_2MA );
	mpuset( GP_VBB_MPU, MPU_OFF, MPU_120V_40MA, 0, 0.030, -0.030 );
	lwait ( 2 MSEC );

	mbits.set(	VBB2_MPU_o,
				
				VCP_SPU_o, 
				VBB1_SPU_LO_o,
				VBB2_SPU_LO_o,
				_SPUB_GND_o,
 
				PULLUP_APU_o,

				FF1_QMS_o,
				CP2_QMS_o,

				PWM_DCHAN_o,
				FG_DCHAN_o );
	lwait ( 2 MSEC );

	cp_test_time = ltime(0);

    return( msSiteStat( MS_ALL ) ); // Return w/status
} // END_ETS_PRGFLOW_FUNC

	

/*=============================================================================================

FUNCTION:			int Cpump_LoadLineRegulation(vbb)				

DESCRIPTION:		This function tests the Charge Pump Load-Line Regulation. 

==============================================================================================*/

void Cpump_LoadLineRegulation(double vbb )
{
	int				site;

	RESULTS_STR		VCPresults[NUM_SITES];

	double			force_value_low = ICPREG_LOAD_200UA,
					force_value_high = ICPREG_LOAD_1MA;
				
	if( temperature == HOT_125 )
	{
		force_value_low *= 0.75;
		force_value_high *= 0.75;
	}

										
	//==================================================
	//  VCP Line - Load Regs
	//==================================================

	//===========================================
	// -200uA level 
	//===========================================
	if ( vbb == VBB_MAX)
	{
		//mpuset( GP_VBB_MPU, MPU_FV_LO_CHAN, MPU_40V_40MA, 0, 0.030, -0.030 );
		//lwait ( 500 );

		FOR_EACH_SITE( site )
			payload[site] = TEST_CNTRL_UNLOCK_CODE;
		serial_write( TEST_CNTRL_UNLOCK, payload, 2 );

		FOR_EACH_SITE( site )														
			payload[site] = TESTMODE_ENABLE ;
		serial_write( TEST_CNTRL_1, payload, 2 );	

		FOR_EACH_SITE( site )								
			payload[site] = 0x0;	//turn off the charge pump to remove CP1 spike
		serial_write( 0xA5, payload, 2 );

		mpuset( GP_VBB_MPU, MPU_FV_LO_CHAN, MPU_120V_40MA, 20, 0.030, -0.030 );
		lwait (500);
		mpuset( GP_VBB_MPU, MPU_FV_LO_CHAN, MPU_120V_40MA, 30, 0.030, -0.030 );
		lwait( 1 MSEC );

		sp100set	(GP_VCP_SPU, SP_FI, force_value_low, SP_10V, SP_2MA );
		lwait( 1 MSEC );
		
		mpuset( GP_VBB_MPU, MPU_FV_LO_CHAN, MPU_120V_40MA, vbb-2, 0.030, -0.030 );
		lwait( 500 );
		mpuset( GP_VBB_MPU, MPU_FV_LO_CHAN, MPU_120V_40MA, vbb-1, 0.030, -0.030 );
		lwait( 500 );

		FOR_EACH_SITE( site )								
			payload[site] = 0xFF;	//turn off the charge pump to remove CP1 spike
		serial_write( 0xA5, payload, 2 );

		if (temperature >= ROOM)
		{
			mpuset( GP_VBB_MPU, MPU_FV_LO_CHAN, MPU_120V_40MA, vbb, 0.030, -0.030 );
			lwait( 500 );
		}
	}
	else
	{
		sp100set		(GP_VCP_SPU, SP_FI, force_value_low, SP_10V, SP_2MA );
		lwait			(1 MSEC);
	}
	sp100mv			(GP_VCP_SPU, SP_MV_1X, SP_MI_1X, 353, 5 );
	groupgetresults	(VCPresults, NUM_SITES );

	FOR_EACH_SITE(site )
	{
		if (vbb == VBB_MIN)
			{
				// Error checking
				if( (VCPresults[site].value<2.5) || (VCPresults[site].value>6.0) )
					VCPresults[site].value=3.7;
				Vcp_forced_Vbb4[site] = VCPresults[site].value+0.2;
				cpregulation.VbbMin_MinLoad[site] = VCPresults[site].value;
			}
		else if (vbb == VBB_NOM)
			cpregulation.VbbNom_MinLoad[site] = VCPresults[site].value;

		else if (vbb == VBB_MAX)
			cpregulation.VbbMax_MinLoad[site] = VCPresults[site].value;
	}

	//===========================================
	// -1.0mA level 
	//===========================================
	sp100clamp( GP_VCP_SPU, SP_NOCLAMP, SP_NOCLAMP, SP_NOCLAMP, SP_NOCLAMP );	
	sp100set		(GP_VCP_SPU, SP_FI, force_value_high, SP_10V, SP_2MA );
	lwait			(1 MSEC);
	sp100mv			(GP_VCP_SPU, SP_MV_1X, SP_MI_1X, 353, 5 );
	groupgetresults	(VCPresults, NUM_SITES );

	FOR_EACH_SITE(site )
	{
		if(vbb == VBB_MIN)
			cpregulation.VbbMin_MaxLoad[site] = VCPresults[site].value;

		else if (vbb == VBB_NOM)
			cpregulation.VbbNom_MaxLoad[site] = VCPresults[site].value;
		
		else if (vbb == VBB_MAX)
			cpregulation.VbbMax_MaxLoad[site] = VCPresults[site].value;
	}
}

/*=============================================================================================

FUNCTION:			CpumpRegulationMeasurements(int &DSIndex)
				
DESCRIPTION:		Extract the Load-Line Regulation Measurements.
					This function also Datalogs the Regulation Values of the Charge Pump
					Modified to save the Regulation Measurements.

==============================================================================================*/

void CpumpRegulationMeasurements(int &DSIndex)
{	

	int site;
	FOR_EACH_SITE(site )
	{
		cpregulation.MinNomLineReg_MinLoad[site] = 1E3*(cpregulation.VbbNom_MinLoad[site] - cpregulation.VbbMin_MinLoad[site]);
		cpregulation.MinNomLineReg_MaxLoad[site] = 1E3*(cpregulation.VbbNom_MaxLoad[site] - cpregulation.VbbMin_MaxLoad[site]);
		cpregulation.MaxNomLineReg_MinLoad[site] = 1E3*(cpregulation.VbbMax_MinLoad[site] - cpregulation.VbbNom_MinLoad[site]);
		cpregulation.MaxNomLineReg_MaxLoad[site] = 1E3*(cpregulation.VbbMax_MaxLoad[site] - cpregulation.VbbNom_MaxLoad[site]);
		cpregulation.MaxMinLineReg_MinLoad[site] = 1E3*(cpregulation.VbbMax_MinLoad[site] - cpregulation.VbbMin_MinLoad[site]);
		cpregulation.MaxMinLineReg_MaxLoad[site] = 1E3*(cpregulation.VbbMax_MaxLoad[site] - cpregulation.VbbMin_MaxLoad[site]);
		cpregulation.LoadReg_MinLine[site] = 1E3*(cpregulation.VbbMin_MinLoad[site] - cpregulation.VbbMin_MaxLoad[site]);
		cpregulation.LoadReg_NomLine[site] = 1E3*(cpregulation.VbbNom_MinLoad[site] - cpregulation.VbbNom_MaxLoad[site]);
		cpregulation.LoadReg_MaxLine[site] = 1E3*(cpregulation.VbbMax_MinLoad[site] - cpregulation.VbbMax_MaxLoad[site]);
	}

	FOR_EACH_SITE(site )
	{
		//80	7	VCP_Ln_4V_Ld_200uA
		msLogResult	(site, DSIndex+0, cpregulation.VbbMin_MinLoad[site]);
		//80	8	VCP_Ln_4V_Ld_1mA
		msLogResult	(site, DSIndex+1, cpregulation.VbbMin_MaxLoad[site]);

		//Rdson during dropout
		msLogResult	(site, DSIndex+2, (cpregulation.VbbMin_MinLoad[site]-cpregulation.VbbMin_MaxLoad[site])/0.0008);
		
		//80	9	VCP_Ln_12V_Ld_200uA
		msLogResult	(site, DSIndex+3, cpregulation.VbbNom_MinLoad[site]);
		//80	10	VCP_Ln_12V_Ld_1mA
		msLogResult	(site, DSIndex+4, cpregulation.VbbNom_MaxLoad[site]);
		//80	11	VCP_Ln_40V_Ld_200uA
		msLogResult	(site, DSIndex+5, cpregulation.VbbMax_MinLoad[site]);
		//80	12	VCP_Ln_40V_Ld_1mA
		msLogResult	(site, DSIndex+6, cpregulation.VbbMax_MaxLoad[site]);

		//80	13	VCP_Vbb_Min_Nom_LineReg_MinLoad	
		msLogResult	(site, DSIndex+7, cpregulation.MinNomLineReg_MinLoad[site]);
		//80	14	VCP_Vbb_Min_Nom_LineReg_MaxLoad
		msLogResult	(site, DSIndex+8, cpregulation.MinNomLineReg_MaxLoad[site]);
		
		//80	15	VCP_Vbb_Max_Nom_LineReg_MinLoad
		msLogResult	(site, DSIndex+9, cpregulation.MaxNomLineReg_MinLoad[site]);
		//80	16	VCP_Vbb_Max_Nom_LineReg_MaxLoad
		msLogResult	(site, DSIndex+10, cpregulation.MaxNomLineReg_MaxLoad[site]);
		
		//80	17	VCP_Vbb_Max_Min_LineReg_MinLoad
		msLogResult	(site, DSIndex+11, cpregulation.MaxMinLineReg_MinLoad[site]);
		//80	18	VCP_Vbb_Max_Min_LineReg_MaxLoad
		msLogResult	(site, DSIndex+12, cpregulation.MaxMinLineReg_MaxLoad[site]);
		
		//80	19	VCP_LoadReg_MinLine
		msLogResult	(site, DSIndex+13, cpregulation.LoadReg_MinLine[site]);		
		//80	20	VCP_LoadReg_NomLine
		msLogResult	(site, DSIndex+14, cpregulation.LoadReg_NomLine[site]);
		//80	21	VCP_LoadReg_MaxLine
		msLogResult	(site, DSIndex+15, cpregulation.LoadReg_MaxLine[site]);
	}
	DSIndex+=16;
	SetSubTestNumber( SubTestNmbr[DSIndex]);
}


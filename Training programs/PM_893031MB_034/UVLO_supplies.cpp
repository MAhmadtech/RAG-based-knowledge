#include	"includes.h"

// Test Function: UVLO
ETS_PRGFLOW_FUNC UVLO( int DSIndex, LPCTSTR TestLabel )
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


	RESULTS_STR	index[NUM_SITES], rising[NUM_SITES], falling[NUM_SITES], hyst[NUM_SITES], results[NUM_SITES],
				no_load_results_minVBB[NUM_SITES], no_load_results_maxVBB[NUM_SITES],
				no_load_results_lowVBB[NUM_SITES], load_results_lowVBB[NUM_SITES],
				load_results_minVBB[NUM_SITES], load_results_maxVBB[NUM_SITES],
				load_reg_minVBB[NUM_SITES], load_reg_maxVBB[NUM_SITES];
				
	
	int		i, site, OutX_peak[NUM_OUTPUTS][NUM_SITES] ;

	int valid_index[NUM_SITES] = {1,1,1,1};	

	double	vbb, OutX_voltage_average[NUM_OUTPUTS][NUM_SITES];


	ACCUMULATOR_STR	Accum[NUM_SITES];


	vbb =	VBB_MIN; 
	
	vbbmpu	= false;
				

	//////////////////////////////////////
    // VBB UVLO ~ 4V
	//////////////////////////////////////							
	mbits.set(	VBB1_APU_c,
				PWM_DCHAN_c,
				FG_DCHAN_c,
				FF1_QMS_c,
				VCP_SPU_c,
				VBB1_SPU_LO_c,
				_SPUA_GND_c,
				_SPUB_GND_c,
				PULLUP_APU_c);
	cbitclose ( FF1_TO_PULLUP );
	lwait( 2 MSEC );

	apu12setcapload( GP_VBB_APU, APU12_FVAWG, VBB_UVLO_Data[0], APU12_10V, APU12_100MA, 2 , APU12_PIN_TO_VI );
	apu12awgselect( GP_VBB_APU, VBB_UVLO );
	apu12adcmode( GP_VBB_APU, APU12_MI_1X, 1 );
	lwait( 2 MSEC );
	FOR_EACH_SITE ( site )
		sp100set ( SPU_B_map[site], SP_FV, Vcp_forced_Vbb4[site], SP_30V, SP_10MA );
	//apu12set( GP_VREF_APU, APU12_FV, 3.3, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );

	apu12set( GP_PU_APU, APU12_FV, 4.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );		//FF1 pullup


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
		payload[site] = TESTMODE_ENABLE;	
	serial_write( TEST_CNTRL_1, payload, 2 );

	FOR_EACH_SITE( site )
		payload[site] = (0x36) | DMUX_FF1;
	serial_write( TC_TM_DIGMUX, payload, 2 );

	alarmset (    ALARM_OVERRANGE, OFF );		// qms2

	// Setup QMS to digitize output voltage
	qmsset			( GP_FF1_QMS, QMS_5V, QMS_400KHZ );
	qmsadcmode		( GP_FF1_QMS, QMS_ADC16);

	mclkchannel( MCLK_CH0, "GROUP%d, GROUP%d", GP_VBB_APU, GP_FF1_QMS );

	lwait( 1 MSEC );
	
	mclkstart( MCLK_SGL , VBB_UVLO_SEQ );			
	mclkstop();

	//blockread( GP_VBB_APU, VBB_UVLO_PTS);
	namearray( VBB_UVLO_CAPT,	NAMEARRAY_APU12ADC,	GP_VBB_APU,		1 );
	namearray( FF1_CAPT,		NAMEARRAY_QMS_DSP,	GP_FF1_QMS,	1 );		//VBB_UVLO digitized awg

	// plots
	if (which_plots[UVLO_Plots])
	{
		dsp_dsptohost( FF1_CAPT, FF1_CAPT, 1, VBB_UVLO_PTS );
		plotoverlaytitles( "VBB 4V UVLO", "Time" );
		plotoverlay( FF1_CAPT, ADD_OVERLAY );
		plotoverlay( VBB_UVLO_CAPT, SHOW_OVERLAY );
	}
	
	dspwhereat( FF1_CAPT, 1, VBB_UVLO_PTS/2, FF1_PU_V/2 );
	groupgetresults( index, NUM_SITES);

	groupgetresults( falling, NUM_SITES);
	groupgetresults( rising, NUM_SITES);				
	groupgetresults( hyst, NUM_SITES);	

	FOR_EACH_SITE( site )
	{
		if( index[site].value > 0 && index[site].value < (VBB_UVLO_PTS/2+1))
			falling[site].value = VBB_UVLO_Data[(int)index[site].value];
		else
			falling[site].value = -99;
	}
	
	dspwhereat( FF1_CAPT, VBB_UVLO_PTS-1, VBB_UVLO_PTS/2, FF1_PU_V/2 );

	groupgetresults( index, NUM_SITES);

	FOR_EACH_SITE( site )
	{																			
		if( index[site].value > (VBB_UVLO_PTS/2 - 1) && index[site].value < VBB_UVLO_PTS )
			rising[site].value = VBB_UVLO_Data[(int)index[site].value];		// point on ideal awg
		else
			rising[site].value = -99;

		hyst[site].value = 1000*(rising[site].value - falling[site].value);
	}

	msLogResultAll( DSIndex++, rising);
	msLogResultAll( DSIndex++, falling);
	msLogResultAll( DSIndex++, hyst);

 	if fastBin()	return( msSiteStat( MS_ALL ) );


	DSIndex+=3;
	SetSubTestNumber( SubTestNmbr[DSIndex] );

	//////////////////////////////////////
    // VBB OVLO 20V
	//////////////////////////////////////	

	dspmode (GP_VCP_SPU, DSP_SP100, SP100_OFF );
	mclkchannel( MCLK_CHLOFF,"GROUP%d, GROUP%d", GP_VBB_APU, GP_FF1_QMS );

	//switch over to SPU
	//apu12set( GP_VREF_APU, APU12_OFF, 0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	sp100set ( GP_VCP_SPU, SP_OFF, 0, SP_30V, SP_10MA );
	apu12setcapload( GP_VBB_APU, APU12_FV, 0, APU12_10V, APU12_100MA, 2 , APU12_PIN_TO_VI );
	lwait (500);
	apu12set( GP_VBB_APU, APU12_OFF, 0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI ); 
	lwait (500);
	
	mbits.set(	VBB1_APU_o,			
				VCP_SPU_o,
				VBB1_SPU_LO_o,
				_SPUA_GND_o,
				_SPUB_GND_o,
				VBB1_SPU_c
				);
	lwait( 2 MSEC );

	qmsset( GP_QMS2, QMS_20V, QMS_400KHZ ); // set QMS for Containment Test FA 6469
	sp100setcapload( GP_VBB_SPU, SP_FVAWG, SPU_OVLO_40V_AWG_Data[0], SP_100V, SP_100MA, 2 );
 	lwait ( 2 MSEC );

/*
////////////////////////Containment Test FA 6469////////////////////////////////////////////////////////////////////////////////////////////  
// Out A Containment Test, FA6469
	mbits.set(	OUTA2_QMS_c);
	cbitclose ( OUTA_TO_BUFFER, OUTA_TO_PIN16 );		//connect load to OutA for screen test for FA#6469
	lwait( 10 MSEC );
	qmsmv( GP_QMS2, QMS_PREC, 800, 13.0 ); // check average voltage of the sample period
	groupgetresults( results, NUM_SITES );
	FOR_EACH_SITE( site )		
	{
		OutX_voltage_average[0][site]= 1000*results[site].value;
	}



	//Check pulse peaks
	mclkstart( MCLK_SGL,VBB_UVLO_SEQ);			
	mclkstop();
	namearray(QMS_DATA, NAMEARRAY_QMS_DSP, GP_QMS2, 1 );
	dsppeak(QMS_DATA, 1, 800, PEAK_HI ); // get peak voltage value
	groupgetresults( results, NUM_SITES );
	FOR_EACH_SITE( site )		// Create P/F test by comparing peak voltage with threshold
	{
		
		if (results[site].value > 2)// AR FROM 10
			OutX_peak[0][site] = 1;
		else
			OutX_peak[0][site] = 0;
	}



	mbits.set(	OUTA2_QMS_o);
	cbitopen ( OUTA_TO_BUFFER, OUTA_TO_PIN16 );	
	lwait( 2 MSEC );

// Out B Containment Test, FA6469
	mbits.set(	OUTB2_QMS_c);
	cbitclose ( OUTB_TO_BUFFER, OUTB_TO_PIN23 );		//connect load to OutB for screen test for FA#6469
	lwait( 10 MSEC );
	qmsmv( GP_QMS2, QMS_PREC, 800, 13.0 ); // check average voltage of the sample period
	groupgetresults( results, NUM_SITES );
	FOR_EACH_SITE( site )		
	{
		OutX_voltage_average[1][site]= 1000*results[site].value;
	}



	//Check pulse peaks
	mclkstart( MCLK_SGL,VBB_UVLO_SEQ);			
	mclkstop();
	namearray(QMS_DATA, NAMEARRAY_QMS_DSP, GP_QMS2, 1 );
	dsppeak(QMS_DATA, 1, 800, PEAK_HI ); // get peak voltage value
	groupgetresults( results, NUM_SITES );
	FOR_EACH_SITE( site )	// Create P/F test by comparing peak voltage with threshold	
	{
		
		if (results[site].value > 10)
			OutX_peak[1][site] = 1;
		else
			OutX_peak[1][site] = 0;
	}





	mbits.set(	OUTB2_QMS_o);
	cbitopen ( OUTB_TO_BUFFER, OUTB_TO_PIN23 );		
	lwait( 2 MSEC );

// Out C Containment Test, FA6469
	mbits.set(	OUTC2_QMS_c);
	cbitclose ( OUTC_TO_BUFFER, OUTC_TO_PIN26 );		//connect load to OutC for screen test for FA#6469
	lwait( 10 MSEC );
	qmsmv( GP_QMS2, QMS_PREC, 1000, 13.0 );   // check average voltage of the sample period
	groupgetresults( results, NUM_SITES );
	FOR_EACH_SITE( site )		
	{
		OutX_voltage_average[2][site]= 1000*results[site].value;
	}
	


	//Check pulse peaks
	mclkstart( MCLK_SGL,VBB_UVLO_SEQ);			
	mclkstop();
	namearray(QMS_DATA, NAMEARRAY_QMS_DSP, GP_QMS2, 1 );
	dsppeak(QMS_DATA, 1, 800, PEAK_HI ); // get peak voltage value
	groupgetresults( results, NUM_SITES );
	FOR_EACH_SITE( site )// Create P/F test by comparing peak voltage with threshold			
	{
		
		if (results[site].value > 2)// AR FROM 10
			OutX_peak[2][site] = 1;
		else
			OutX_peak[2][site] = 0;
	}


	mbits.set(	OUTC2_QMS_o);
	cbitopen ( OUTC_TO_BUFFER, OUTC_TO_PIN26 );		
	lwait( 2 MSEC );


	FOR_EACH_SITE( site )
	{
		for ( i = 0; i < NUM_OUTPUTS; i++ )
		{
			msLogResult( site, DSIndex+i,	OutX_voltage_average[i][site]);
		
		}
	}


	if fastBin()	return( msSiteStat( MS_ALL ) );

	DSIndex += NUM_OUTPUTS;
	SetSubTestNumber( SubTestNmbr[DSIndex] );




		FOR_EACH_SITE( site )
	{
		for ( i = 0; i < NUM_OUTPUTS; i++ )

			msLogResult( site, DSIndex+i,	OutX_peak[i][site]);
		
		}
	}

	if fastBin()	return( msSiteStat( MS_ALL ) );

	DSIndex += NUM_OUTPUTS;
	SetSubTestNumber( SubTestNmbr[DSIndex] );

	qmsset( GP_QMS2, QMS_OFF, QMS_400KHZ );
	lwait( 2 MSEC );

*/
//////////////////////////////////////End of Containment Test, FA 6469///////////////////////////////////////////////////////////////



	dspmode (GP_VBB_SPU, DSP_SP100, SP100_VON );
	sp100adcmode(GP_VBB_SPU, SP_MV_1X, SP_MI_OFF, 1 );
	sp100awgselect(GP_VBB_SPU, SPU_OVLO_40V_AWG);
	lwait( 1 MSEC );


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
		payload[site] = TESTMODE_ENABLE;	
	serial_write( TEST_CNTRL_1, payload, 2 );

	FOR_EACH_SITE( site )
		payload[site] = MUX_VBB_OV | DMUX_FF1;
	serial_write( TC_TM_DIGMUX, payload, 2 );

	lwait( 1 MSEC );
	
	mclkchannel( MCLK_CH0, "GROUP%d, GROUP%d", GP_VBB_SPU, GP_FF1_QMS );

	lwait( 1 MS );
	
	mclkstart( MCLK_SGL , VBB_OVLO_40V_SEQ );			
	mclkstop();

	namearray( VBB_OVLO_MV_CAPT,	NAMEARRAY_SP100_VADC,	GP_VBB_SPU,	1 );
	namearray( VBB_OVLO_40V_CAPT,	NAMEARRAY_QMS_DSP,		GP_FF1_QMS,	1 );		//VBB_UVLO digitized awg
	namearray( SPU_OVLO_40V_AWG,	NAMEARRAY_SP100_AWG,	GP_VBB_SPU, 1 );

	if (which_plots[UVLO_Plots])
	{
		dsp_dsptohost( VBB_OVLO_40V_CAPT, VBB_OVLO_40V_CAPT, 1, VBB_OVLO_40V_PTS );
		
		namearray( SPU_OVLO_40V_AWG, NAMEARRAY_SP100_AWG, GP_VBB_SPU, 1 );

		plotoverlaytitles( "VBB 20V OVLO", "Time" );

		plotoverlay( VBB_OVLO_40V_CAPT, ADD_OVERLAY );
		plotoverlay( SPU_OVLO_40V_AWG, SHOW_OVERLAY );
	}

	mclkchannel( MCLK_CHLOFF, "GROUP%d, GROUP%d", GP_VBB_SPU, GP_FF1_QMS );

	dspwhereat( VBB_OVLO_40V_CAPT, 1, VBB_OVLO_40V_PTS/2, FF1_PU_V/2 );
	groupgetresults( index, NUM_SITES);


	FOR_EACH_SITE( site )
	{
		if( index[site].value > 0 && index[site].value < (VBB_OVLO_40V_PTS/2+1))
			rising[site].value = SPU_OVLO_40V_AWG_Data[(int)index[site].value];
		else
			rising[site].value = -99;
	}
	
	dspwhereat( VBB_OVLO_40V_CAPT, VBB_OVLO_40V_PTS/2, VBB_OVLO_40V_PTS-1, FF1_PU_V );
	groupgetresults( index, NUM_SITES);
	groupgetresults		(hyst, NUM_SITES);

	FOR_EACH_SITE( site )
	{																			
		if( index[site].value > (VBB_OVLO_40V_PTS/2 - 1) && index[site].value < VBB_OVLO_40V_PTS )
			falling[site].value = SPU_OVLO_40V_AWG_Data[(int)index[site].value];		// point on ideal awg
		else
			falling[site].value = -99;

		hyst[site].value = (rising[site].value - falling[site].value);

		//VBB_OVLO_Rising
		msLogResult( site, DSIndex, rising[site].value );
		//VBB_OVLO_Falling
		msLogResult( site, DSIndex+1, falling[site].value );
		//VBB_OVLO_Hysteresis
		msLogResult( site, DSIndex+2, hyst[site].value );
	}
	DSIndex+=3;
	SetSubTestNumber( SubTestNmbr[DSIndex] ); //Fixed Datalog issues
 	if fastBin()	return( msSiteStat( MS_ALL ) );

	sp100setcapload( GP_VBB_SPU, SP_OFF, 1.0, SP_100V, SP_100MA, 2 );

	mbits.set(	FF1_QMS_o,
				FF2_QMS_c,
				FG_APU_c,
				FF1_APU_c,
				FF2_APU_c);
	cbitopen ( FF1_TO_PULLUP );
	cbitclose ( FG_TO_PULLUP, VBB_TO_CAP );
	lwait( 2 MSEC );


//VREGA
	mclkmode(MCLK_CH0,MCLK_CLOCK,1000,0); //clock to 10khz; changd to 20kHz for TTR

	apu12set( GP_FF1_APU, APU12_OFF, 8.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );		//external supply for FF2 analog switches
	sp100setcapload( GP_VBB_SPU, SP_FV, 1.0, SP_100V, SP_100MA, 2 );
	lwait (4 MSEC );
	sp100setcapload( GP_VBB_SPU, SP_FV, VBB_MIN, SP_100V, SP_100MA, 2 );
	lwait (4 MSEC );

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
		payload[site] = TESTMODE_ENABLE;	
	serial_write( TEST_CNTRL_1, payload, 2 );

	FOR_EACH_SITE( site )								
		payload[site] = 0xFF;	//turn on the charge pump
	serial_write( 0xA5, payload, 2 );

	apu12set( GP_FF1_APU, APU12_FV, 8.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );		//external supply for FF2 analog switches
	lwait(4 MSEC);


	FOR_EACH_SITE( site )							//connect VREGA to FF2
		payload[site] = 0x0A00;
	serial_write( 0xA8, payload, 2 );

	FOR_EACH_SITE( site )							//connect VREGA to FF2
		payload[site] = 0xB900;
	serial_write( 0xAC, payload, 2 );

	FOR_EACH_SITE( site )							//connect VREGA UVLO to DMUX2/FG
		payload[site] = 0x5603;
	serial_write( 0xA9, payload, 2 );

	if(characterization)
	{

		lwait (500);
		qmsmv( GP_FF2_QMS, QMS_PREC, 52, 10.0 );
		groupgetresults( no_load_results_minVBB, NUM_SITES );
		msLogResultAll( DSIndex++, no_load_results_minVBB);
		if fastBin() return FAILURE;

		if(characterization)
		{
			sp100setcapload( GP_VBB_SPU, SP_FV, 4.2, SP_100V, SP_100MA, 2 );		//measure Rdson during dropout
			lwait ( 100 MSEC );
			qmsmv( GP_FF2_QMS, QMS_PREC, 52, 10.0 );
			groupgetresults( no_load_results_lowVBB, NUM_SITES );
		}

		sp100setcapload( GP_VBB_SPU, SP_FV, VBB_MAX, SP_100V, SP_100MA, 2 );
		lwait(8 MSEC);
		qmsmv( GP_FF2_QMS, QMS_PREC, 52, 10.0 );
		groupgetresults( no_load_results_maxVBB, NUM_SITES );
		msLogResultAll( DSIndex++, no_load_results_maxVBB);
		if fastBin() return FAILURE;

		FOR_EACH_SITE( site )							//apply load to VREGA
			payload[site] = 0x4;
		serial_write( 0xAA, payload, 2 );

		lwait (500);
		qmsmv( GP_FF2_QMS, QMS_PREC, 52, 10.0 );
		groupgetresults( load_results_maxVBB, NUM_SITES );
		msLogResultAll( DSIndex++, load_results_maxVBB);
		if fastBin() return FAILURE;

		if(characterization)
		{
			sp100setcapload( GP_VBB_SPU, SP_FV, 4.2, SP_100V, SP_100MA, 2 );		//measure Rdson during dropout
			lwait ( 100 MSEC );
			qmsmv( GP_FF2_QMS, QMS_PREC, 52, 10.0 );
			groupgetresults( load_results_lowVBB, NUM_SITES );
		}
		sp100setcapload( GP_VBB_SPU, SP_FV, VBB_MIN, SP_100V, SP_100MA, 2 );
		lwait(8 MSEC);
		qmsmv( GP_FF2_QMS, QMS_PREC, 52, 10.0 );
		groupgetresults( load_results_minVBB, NUM_SITES );
		msLogResultAll( DSIndex++, load_results_minVBB);
		if fastBin() return FAILURE;


		

		groupgetresults( load_reg_minVBB, NUM_SITES );
		groupgetresults( load_reg_maxVBB, NUM_SITES );

		FOR_EACH_SITE( site )
		{
			load_reg_minVBB[site].value = 100*(load_results_minVBB[site].value - no_load_results_minVBB[site].value)/no_load_results_minVBB[site].value;
			load_reg_maxVBB[site].value = 100*(load_results_maxVBB[site].value - no_load_results_maxVBB[site].value)/no_load_results_maxVBB[site].value;
		}

		msLogResultAll( DSIndex++, load_reg_minVBB);
		msLogResultAll( DSIndex++, load_reg_maxVBB);
		if fastBin() return FAILURE;

		FOR_EACH_SITE( site )							//clear load
			payload[site] = 0x0;
		serial_write( 0xAA, payload, 2 );
	}
	else
	{
		DSIndex+=6;
		SetSubTestNumber( SubTestNmbr[DSIndex] );
	}

	dssforcems	( DSS_ALL_ACTIVE_SITES,   "ZZZZ ZZZZ");
	sp100awgselect( GP_VBB_SPU, SPU_VREG_AWG );	
	sp100set( GP_VBB_SPU, SP_FVAWG, SPU_VREG_AWG_Data[0], SP_100V, SP_100MA);
	apu12set( GP_FG_APU, APU12_FI, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );		

	apu12adcmode( GP_VBB_APU, APU12_ADC_OFF, 1 );
	apu12adcmode( GP_FG_APU, APU12_MV, 1 );

	mclkchannel( MCLK_CH0, "GROUP%d, GROUP%d, GROUP%d", GP_VBB_SPU, GP_FG_APU, GP_FF2_QMS );

	lwait( 1 MSEC );
	
	mclkstart( MCLK_SGL , VBB_UVLO_SEQ );			
	mclkstop();

	//blockread( GP_VBB_APU, VBB_UVLO_PTS);
	//namearray( VBB_UVLO_CAPT,	NAMEARRAY_APU12ADC,	GP_VBB_APU,		1 );

	namearray( SPU_VREG_AWG, NAMEARRAY_SP100_AWG, GP_VBB_SPU, 1 );
	namearray( FF1_CAPT, NAMEARRAY_QMS_DSP,	GP_FF2_QMS,	1 );
	//blockread( GP_FG_APU, VBB_UVLO_PTS );
	namearray ( FG_CAPT, NAMEARRAY_APU12ADC, GP_FG_APU, 1 ); 

	mclkchannel( MCLK_CHLOFF, "GROUP%d, GROUP%d, GROUP%d", GP_VBB_SPU, GP_FG_APU, GP_FF2_QMS );
	apu12set( GP_FG_APU, APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );	
	
	// plots
	if (which_plots[UVLO_Plots])
	{
		dsp_dsptohost( FF1_CAPT, FF1_CAPT, 1, VBB_UVLO_PTS );
		plotoverlaytitles( "VBB 4V UVLO", "Time" );
		plotoverlay( FF1_CAPT, ADD_OVERLAY );
		plotoverlay( VBB_UVLO_CAPT, SHOW_OVERLAY );
	}
	
	whereat( FG_CAPT, 1, VBB_UVLO_PTS/2, 3.9 );
	groupgetresults( index, NUM_SITES);


	FOR_EACH_SITE(site )
	{
		valid_index[site] = (int)index[site].value;

		if( index[site].value > 0 && index[site].value < VBB_UVLO_PTS )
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
	dspaverage			(FF1_CAPT, USE_ACCUM, USE_ACCUM);
	groupgetresults		(falling, NUM_SITES);

	whereat( FG_CAPT, VBB_UVLO_PTS-1, VBB_UVLO_PTS/2, 3.9 );
	groupgetresults( index, NUM_SITES);


	FOR_EACH_SITE(site )
	{
		valid_index[site] = (int)index[site].value;

		if( index[site].value > 0 && index[site].value < VBB_UVLO_PTS )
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
	dspaverage			(FF1_CAPT, USE_ACCUM, USE_ACCUM);
	groupgetresults		(rising, NUM_SITES);



	FOR_EACH_SITE( site )																		
		hyst[site].value = 1000*(rising[site].value - falling[site].value);

	//DSIndex+=3;
	msLogResultAll( DSIndex++, rising);
	msLogResultAll( DSIndex++, falling);
	msLogResultAll( DSIndex++, hyst);

	if(characterization)
	{
		FOR_EACH_SITE(site)
		{
			// log Rdson during dropout value
			msLogResult( site, DSIndex, (no_load_results_lowVBB[site].value-load_results_lowVBB[site].value)/(load_results_lowVBB[site].value/1645));
		}
	}
	DSIndex++;
	SetSubTestNumber( SubTestNmbr[DSIndex] );
 	if fastBin()	return( msSiteStat( MS_ALL ) );


//VREGD
	apu12set( GP_FF1_APU, APU12_OFF, 8.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );		//external supply for FF2 analog switches
	sp100setcapload( GP_VBB_SPU, SP_FV, 1.0, SP_100V, SP_100MA, 2 );
	lwait (4 MSEC );
	sp100setcapload( GP_VBB_SPU, SP_FV, VBB_MIN, SP_100V, SP_100MA, 2 );
	lwait (4 MSEC );

	if ( GetUserSwitch( GP1 ) )		//if trim is enabled
	{
		FOR_EACH_SITE( site )								
			payload[site] = eeprom_data[site].VBG_trim | eeprom_data[site].PLL_trim | eeprom_data[site].Ibias_trim;	//load defaults
		serial_write( SHADOW_ANALOG_TRIM, payload, 2 );
	}

	FOR_EACH_SITE( site )								
		payload[site] = 0xFF;	//turn on the charge pump
	serial_write( 0xA5, payload, 2 );

	FOR_EACH_SITE( site )
		payload[site] = TEST_CNTRL_UNLOCK_CODE;
	serial_write( TEST_CNTRL_UNLOCK, payload, 2 );

	FOR_EACH_SITE( site )								
		payload[site] = TESTMODE_ENABLE;	
	serial_write( TEST_CNTRL_1, payload, 2 );

	apu12set( GP_FF1_APU, APU12_FV, 8.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );		//external supply for FF2 analog switches
	lwait(4 MSEC);

	////FOR_EACH_SITE( site )							//override internal logic reset, enable TM supply, connect DMUX2 to FG	
	////	payload[site] = 0x4203;
	////serial_write( 0xA9, payload, 2 );	

	FOR_EACH_SITE( site )							//connect VREGD to FF2
		payload[site] = 0x0B00;
	serial_write( 0xA8, payload, 2 );

	FOR_EACH_SITE( site )							//connect VDD fault flag to FG
		payload[site] = 0xB700;
	serial_write( 0xAC, payload, 2 );

	FOR_EACH_SITE( site )							//connect VREGD UVLO to DMUX2/FG
		payload[site] = 0x5603;
	serial_write( 0xA9, payload, 2 );

	if(characterization)
	{

		lwait (500);
		qmsmv( GP_FF2_QMS, QMS_PREC, 52, 10.0 );
		groupgetresults( no_load_results_minVBB, NUM_SITES );
		msLogResultAll( DSIndex++, no_load_results_minVBB);
		if fastBin() return FAILURE;

		if(characterization)
		{
			sp100setcapload( GP_VBB_SPU, SP_FV, 3.3, SP_100V, SP_100MA, 2 );		//measure Rdson during dropout
			lwait ( 100 MSEC );
			qmsmv( GP_FF2_QMS, QMS_PREC, 52, 10.0 );
			groupgetresults( no_load_results_lowVBB, NUM_SITES );
		}
		sp100setcapload( GP_VBB_SPU, SP_FV, VBB_MAX, SP_100V, SP_100MA, 2 );
		lwait(8 MSEC);
		qmsmv( GP_FF2_QMS, QMS_PREC, 52, 10.0 );
		groupgetresults( no_load_results_maxVBB, NUM_SITES );
		msLogResultAll( DSIndex++, no_load_results_maxVBB);
		if fastBin() return FAILURE;

		FOR_EACH_SITE( site )							//apply load to VREGA
			payload[site] = 0x4;
		serial_write( 0xAA, payload, 2 );

		lwait (500);
		qmsmv( GP_FF2_QMS, QMS_PREC, 52, 10.0 );
		groupgetresults(  load_results_maxVBB, NUM_SITES );
		msLogResultAll( DSIndex++,  load_results_maxVBB);
		if fastBin() return FAILURE;

		if(characterization)
		{
			sp100setcapload( GP_VBB_SPU, SP_FV, 3.3, SP_100V, SP_100MA, 2 );		//measure Rdson during dropout
			lwait ( 100 MSEC );
			qmsmv( GP_FF2_QMS, QMS_PREC, 52, 10.0 );
			groupgetresults( load_results_lowVBB, NUM_SITES );
		}

		sp100setcapload( GP_VBB_SPU, SP_FV, VBB_MIN, SP_100V, SP_100MA, 2 );
		lwait(8 MSEC);
		qmsmv( GP_FF2_QMS, QMS_PREC, 52, 10.0 );
		groupgetresults( load_results_minVBB, NUM_SITES );
		msLogResultAll( DSIndex++, load_results_minVBB);
		if fastBin() return FAILURE;



		groupgetresults( load_reg_minVBB, NUM_SITES );
		groupgetresults( load_reg_maxVBB, NUM_SITES );

		FOR_EACH_SITE( site )
		{
			load_reg_minVBB[site].value = 100*(load_results_minVBB[site].value - no_load_results_minVBB[site].value)/no_load_results_minVBB[site].value;
			load_reg_maxVBB[site].value = 100*(load_results_maxVBB[site].value - no_load_results_maxVBB[site].value)/no_load_results_maxVBB[site].value;
		}

		msLogResultAll( DSIndex++, load_reg_minVBB);
		msLogResultAll( DSIndex++, load_reg_maxVBB);
		if fastBin() return FAILURE;


		FOR_EACH_SITE( site )							//clear load
			payload[site] = 0x0;
		serial_write( 0xAA, payload, 2 );
	}
	else
	{
		DSIndex+=6;
		SetSubTestNumber( SubTestNmbr[DSIndex] );
	}
	dssforcems	( DSS_ALL_ACTIVE_SITES,   "ZZZZ ZZZZ");
	sp100awgselect( GP_VBB_SPU, SPU_VREG_AWG );	
	sp100set( GP_VBB_SPU, SP_FVAWG, SPU_VREG_AWG_Data[0], SP_100V, SP_100MA);
	apu12set( GP_FG_APU, APU12_FI, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );		


	apu12adcmode( GP_VBB_APU, APU12_ADC_OFF, 1 );
	apu12adcmode( GP_FG_APU, APU12_MV, 1 );

	mclkchannel( MCLK_CH0, "GROUP%d, GROUP%d, GROUP%d", GP_VBB_SPU, GP_FG_APU, GP_FF2_QMS );

	lwait( 1 MSEC );
	
	mclkstart( MCLK_SGL , VBB_UVLO_SEQ );			
	mclkstop();

	//blockread( GP_VBB_APU, VBB_UVLO_PTS);
	//namearray( VBB_UVLO_CAPT,	NAMEARRAY_APU12ADC,	GP_VBB_APU,		1 );
	namearray( FF1_CAPT, NAMEARRAY_QMS_DSP,	GP_FF2_QMS,	1 );
	//blockread( GP_FG_APU, VBB_UVLO_PTS );
	namearray ( FG_CAPT, NAMEARRAY_APU12ADC, GP_FG_APU, 1 ); 

	mclkchannel( MCLK_CHLOFF, "GROUP%d, GROUP%d, GROUP%d", GP_VBB_SPU, GP_FG_APU, GP_FF2_QMS );
	apu12set( GP_FG_APU, APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );		

	// plots
	if (which_plots[UVLO_Plots])
	{
		dsp_dsptohost( FF1_CAPT, FF1_CAPT, 1, VBB_UVLO_PTS );
		plotoverlaytitles( "VBB 4V UVLO", "Time" );
		plotoverlay( FF1_CAPT, ADD_OVERLAY );
		plotoverlay( VBB_UVLO_CAPT, SHOW_OVERLAY );
	}
	

	whereat( FG_CAPT, 1, VBB_UVLO_PTS/2, 3.9 );
	groupgetresults( index, NUM_SITES);

	FOR_EACH_SITE(site )
	{
		valid_index[site] = (int)index[site].value;

		if( index[site].value > 0 && index[site].value < VBB_UVLO_PTS )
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
	dspaverage			(FF1_CAPT, USE_ACCUM, USE_ACCUM);
	groupgetresults		(falling, NUM_SITES);

	////FOR_EACH_SITE( site )
	////{
	////	if( index[site].value > 0 && index[site].value < (VBB_UVLO_PTS/2+1))
	////		falling[site] = dspaverage(FF1_CAPT, index[site].value, index[site].value);//VBB_UVLO_Data[(int)index[site].value];
	////	else
	////		falling[site] = -99;
	////}
	
	whereat( FG_CAPT, VBB_UVLO_PTS-1, VBB_UVLO_PTS/2, 3.9 );
	groupgetresults( index, NUM_SITES);


	FOR_EACH_SITE(site )
	{
		valid_index[site] = (int)index[site].value;

		if( index[site].value > 0 && index[site].value < VBB_UVLO_PTS )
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
	dspaverage			(FF1_CAPT, USE_ACCUM, USE_ACCUM);
	groupgetresults		(rising, NUM_SITES);
	groupgetresults		(hyst, NUM_SITES);

	FOR_EACH_SITE( site )
	{																			
		hyst[site].value = 1000*(rising[site].value - falling[site].value);
	}

	msLogResultAll( DSIndex++, rising);
	msLogResultAll( DSIndex++, falling);
	msLogResultAll( DSIndex++, hyst);

	if(characterization)
	{
		FOR_EACH_SITE(site)
		{
			// log Rdson during dropout value
			msLogResult( site, DSIndex, (no_load_results_lowVBB[site].value-load_results_lowVBB[site].value)/(load_results_lowVBB[site].value/1645));
		}
	}
	DSIndex++;
	SetSubTestNumber( SubTestNmbr[DSIndex] );
 	if fastBin()	return( msSiteStat( MS_ALL ) );


//VREGP

	apu12set( GP_FF1_APU, APU12_OFF, 8.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );		//external supply for FF2 analog switches
	sp100setcapload( GP_VBB_SPU, SP_FV, 1.0, SP_100V, SP_100MA, 2 );
	lwait (4 MSEC );
	sp100setcapload( GP_VBB_SPU, SP_FV, VBB_MIN, SP_100V, SP_100MA, 2 );
	lwait (4 MSEC );

	if ( GetUserSwitch( GP1 ) )		//if trim is enabled
	{
		FOR_EACH_SITE( site )								
			payload[site] = eeprom_data[site].VBG_trim | eeprom_data[site].PLL_trim | eeprom_data[site].Ibias_trim;	//load defaults
		serial_write( SHADOW_ANALOG_TRIM, payload, 2 );
	}

	FOR_EACH_SITE( site )								
		payload[site] = 0xFF;	//turn on the charge pump
	serial_write( 0xA5, payload, 2 );

	FOR_EACH_SITE( site )
		payload[site] = TEST_CNTRL_UNLOCK_CODE;
	serial_write( TEST_CNTRL_UNLOCK, payload, 2 );

	FOR_EACH_SITE( site )								
		payload[site] = TESTMODE_ENABLE;	
	serial_write( TEST_CNTRL_1, payload, 2 );

	apu12set( GP_FF1_APU, APU12_FV, 8.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );		//external supply for FF2 analog switches
	lwait(4 MSEC);

	FOR_EACH_SITE( site )							//connect VREGA to FF2
		payload[site] = 0x0C00;
	serial_write( 0xA8, payload, 2 );

	FOR_EACH_SITE( site )							//connect VREGP fault flag to FG
		payload[site] = 0x8B00;
	serial_write( 0xAC, payload, 2 );

	FOR_EACH_SITE( site )							//connect VREGA UVLO to DMUX2/FG
		payload[site] = 0x5603;
	serial_write( 0xA9, payload, 2 );

	if(characterization)
	{
		lwait (500);
		qmsmv( GP_FF2_QMS, QMS_PREC, 52, 10.0 );
		groupgetresults(  no_load_results_minVBB, NUM_SITES );
		msLogResultAll( DSIndex++,  no_load_results_minVBB);
		if fastBin() return FAILURE;

		if(characterization)
		{
			sp100setcapload( GP_VBB_SPU, SP_FV, 3.3, SP_100V, SP_100MA, 2 );		//measure Rdson during dropout
			lwait ( 100 MSEC );
			qmsmv( GP_FF2_QMS, QMS_PREC, 52, 10.0 );
			groupgetresults( no_load_results_lowVBB, NUM_SITES );
		}

		sp100setcapload( GP_VBB_SPU, SP_FV, VBB_MAX, SP_100V, SP_100MA, 2 );
		lwait(8 MSEC);
		qmsmv( GP_FF2_QMS, QMS_PREC, 52, 10.0 );
		groupgetresults( no_load_results_maxVBB, NUM_SITES );
		msLogResultAll( DSIndex++, no_load_results_maxVBB);
		if fastBin() return FAILURE;

		FOR_EACH_SITE( site )							//apply load to VREGA
			payload[site] = 0x4;
		serial_write( 0xAA, payload, 2 );

		lwait (500);
		qmsmv( GP_FF2_QMS, QMS_PREC, 52, 10.0 );
		groupgetresults( load_results_maxVBB, NUM_SITES );
		msLogResultAll( DSIndex++, load_results_maxVBB);
		if fastBin() return FAILURE;

		if(characterization)
		{
			sp100setcapload( GP_VBB_SPU, SP_FV, 3.3, SP_100V, SP_100MA, 2 );		//measure Rdson during dropout
			lwait ( 100 MSEC );
			qmsmv( GP_FF2_QMS, QMS_PREC, 52, 10.0 );
			groupgetresults( load_results_lowVBB, NUM_SITES );
		}

		sp100setcapload( GP_VBB_SPU, SP_FV, VBB_MIN, SP_100V, SP_100MA, 2 );
		lwait(8 MSEC);
		qmsmv( GP_FF2_QMS, QMS_PREC, 52, 10.0 );
		groupgetresults( load_results_minVBB, NUM_SITES );
		msLogResultAll( DSIndex++, load_results_minVBB);
		if fastBin() return FAILURE;


		groupgetresults( load_reg_minVBB, NUM_SITES );
		groupgetresults( load_reg_maxVBB, NUM_SITES );

		FOR_EACH_SITE( site )
		{
			load_reg_minVBB[site].value = 100*(load_results_minVBB[site].value - no_load_results_minVBB[site].value)/no_load_results_minVBB[site].value;
			load_reg_maxVBB[site].value = 100*(load_results_maxVBB[site].value - no_load_results_maxVBB[site].value)/no_load_results_maxVBB[site].value;
		}

		msLogResultAll( DSIndex++, load_reg_minVBB);
		msLogResultAll( DSIndex++, load_reg_maxVBB);
		if fastBin() return FAILURE;


		FOR_EACH_SITE( site )							//clear load
			payload[site] = 0x0;
		serial_write( 0xAA, payload, 2 );
	}
	else
	{
		DSIndex+=6;
		SetSubTestNumber( SubTestNmbr[DSIndex] );
	}

	dssforcems	( DSS_ALL_ACTIVE_SITES,   "ZZZZ ZZZZ");
	sp100awgselect( GP_VBB_SPU, SPU_VREG_AWG );	
	sp100set( GP_VBB_SPU, SP_FVAWG, SPU_VREG_AWG_Data[0], SP_100V, SP_100MA);
	apu12set( GP_FG_APU, APU12_FI, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );		

	apu12adcmode( GP_VBB_APU, APU12_ADC_OFF, 1 );
	apu12adcmode( GP_FG_APU, APU12_MV, 1 );

	mclkchannel( MCLK_CH0, "GROUP%d, GROUP%d, GROUP%d", GP_VBB_SPU, GP_FG_APU, GP_FF2_QMS );

	lwait( 1 MSEC );
	
	mclkstart( MCLK_SGL , VBB_UVLO_SEQ );			
	mclkstop();

	namearray( FF1_CAPT, NAMEARRAY_QMS_DSP,	GP_FF2_QMS,	1 );
	//blockread( GP_FG_APU, VBB_UVLO_PTS );
	namearray ( FG_CAPT, NAMEARRAY_APU12ADC, GP_FG_APU, 1 ); 

	mclkchannel( MCLK_CHLOFF, "GROUP%d, GROUP%d, GROUP%d", GP_VBB_SPU, GP_FG_APU, GP_FF2_QMS );
	apu12set( GP_FG_APU, APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );		
	
	// plots
	if (which_plots[UVLO_Plots])
	{
		dsp_dsptohost( FF1_CAPT, FF1_CAPT, 1, VBB_UVLO_PTS );
		plotoverlaytitles( "VBB 4V UVLO", "Time" );
		plotoverlay( FF1_CAPT, ADD_OVERLAY );
		plotoverlay( VBB_UVLO_CAPT, SHOW_OVERLAY );
	}
	
	whereat( FG_CAPT, 1, VBB_UVLO_PTS/2, 3.9 );
	groupgetresults( index, NUM_SITES);

	FOR_EACH_SITE(site )
	{
		valid_index[site] = (int)index[site].value;

		if( index[site].value > 0 && index[site].value < VBB_UVLO_PTS )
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
	dspaverage			(FF1_CAPT, USE_ACCUM, USE_ACCUM);
	groupgetresults		(falling, NUM_SITES);

	whereat( FG_CAPT, VBB_UVLO_PTS-1, VBB_UVLO_PTS/2, 3.9 );
	groupgetresults( index, NUM_SITES);

	FOR_EACH_SITE(site )
	{
		valid_index[site] = (int)index[site].value;

		if( index[site].value > 0 && index[site].value < VBB_UVLO_PTS )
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
	dspaverage			(FF1_CAPT, USE_ACCUM, USE_ACCUM);
	groupgetresults		(rising, NUM_SITES);
	groupgetresults		(hyst, NUM_SITES);

	FOR_EACH_SITE( site )
		hyst[site].value = 1000*(rising[site].value - falling[site].value);

	msLogResultAll( DSIndex++, rising);
	msLogResultAll( DSIndex++, falling);
	msLogResultAll( DSIndex++, hyst);

	if(characterization)
	{
		FOR_EACH_SITE(site)
		{
			// log Rdson during dropout value
			msLogResult( site, DSIndex, (no_load_results_lowVBB[site].value-load_results_lowVBB[site].value)/(load_results_lowVBB[site].value/3292));
		}
	}
	DSIndex++;
	SetSubTestNumber( SubTestNmbr[DSIndex] );
 	if fastBin()	return( msSiteStat( MS_ALL ) );


//VBG

	apu12set( GP_FF1_APU, APU12_OFF, 8.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );		//external supply for FF2 analog switches
	sp100setcapload( GP_VBB_SPU, SP_FV, 1.0, SP_100V, SP_100MA, 2 );
	lwait (4 MSEC );
	sp100setcapload( GP_VBB_SPU, SP_FV, VBB_MIN, SP_100V, SP_100MA, 2 );
	lwait (4 MSEC );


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
		payload[site] = TESTMODE_ENABLE;	
	serial_write( TEST_CNTRL_1, payload, 2 );

	FOR_EACH_SITE( site )								
		payload[site] = 0xFF;	//turn on the charge pump
	serial_write( 0xA5, payload, 2 );


	apu12set( GP_FF1_APU, APU12_FV, 8.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );		//external supply for FF2 analog switches
	lwait(4 MSEC);


	FOR_EACH_SITE( site )							//connect VREGA to FF2
		payload[site] = 0x0900;
	serial_write( 0xA8, payload, 2 );

	FOR_EACH_SITE( site )							//connect VBG to FF2
		payload[site] = 0x8A00;
	serial_write( 0xAC, payload, 2 );

	FOR_EACH_SITE( site )							//connect VREGA UVLO to DMUX2/FG
		payload[site] = 0x5603;
	serial_write( 0xA9, payload, 2 );


	lwait (500);
	qmsmv( GP_FF2_QMS, QMS_PREC, 52, 10.0 );
	groupgetresults( results, NUM_SITES );
	msLogResultAll( DSIndex++, results);
	if fastBin() return FAILURE;

	sp100setcapload( GP_VBB_SPU, SP_FV, VBB_MAX, SP_100V, SP_100MA, 2 );
	lwait(8 MSEC);
	qmsmv( GP_FF2_QMS, QMS_PREC, 52, 10.0 );
	groupgetresults( results, NUM_SITES );
	msLogResultAll( DSIndex++, results);
	if fastBin() return FAILURE;

	sp100setcapload( GP_VBB_SPU, SP_FV, VBB_MIN, SP_100V, SP_100MA, 2 );
	lwait(8 MSEC);


	if(characterization)
	{

		dssforcems	( DSS_ALL_ACTIVE_SITES,   "ZZZZ ZZZZ");
		sp100awgselect( GP_VBB_SPU, SPU_VREG2_AWG );	
		sp100set( GP_VBB_SPU, SP_FVAWG, SPU_VREG2_AWG_Data[0], SP_100V, SP_100MA);
		apu12set( GP_FG_APU, APU12_FI, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );		

		apu12adcmode( GP_VBB_APU, APU12_ADC_OFF, 1 );
		apu12adcmode( GP_FG_APU, APU12_MV, 1 );

		mclkchannel( MCLK_CH0, "GROUP%d, GROUP%d, GROUP%d", GP_VBB_SPU, GP_FG_APU, GP_FF2_QMS );

		lwait( 1 MSEC );

		//if (temperature == COLD_N40 || temperature == HOT_150) 
			mclkmode(MCLK_CH0, MCLK_CLOCK, DIVIDER_1KHZ_FROM_20MHZ_MASTER, 0.0);
		
		mclkstart( MCLK_SGL , VBB_UVLO_SEQ );			
		mclkstop();

		namearray( SPU_VREG2_AWG, NAMEARRAY_SP100_AWG, GP_VBB_SPU, 1 );
		namearray( FF1_CAPT, NAMEARRAY_QMS_DSP,	GP_FF2_QMS,	1 );
		//blockread( GP_FG_APU, VBB_UVLO_PTS );
		namearray ( FG_CAPT, NAMEARRAY_APU12ADC, GP_FG_APU, 1 ); 

		mclkchannel( MCLK_CHLOFF, "GROUP%d, GROUP%d, GROUP%d", GP_VBB_SPU, GP_FG_APU, GP_FF2_QMS );
		apu12set( GP_FG_APU, APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );		

		// plots
		if (which_plots[UVLO_Plots])
		{
			dsp_dsptohost( FF1_CAPT, FF1_CAPT, 1, VBB_UVLO_PTS );
			plotoverlaytitles( "VBB 4V UVLO", "Time" );
			plotoverlay( FF1_CAPT, ADD_OVERLAY );
			plotoverlay( VBB_UVLO_CAPT, SHOW_OVERLAY );
		}

		whereat( FG_CAPT, 1, VBB_UVLO_PTS/2, 3.97 );
		groupgetresults( index, NUM_SITES);

		FOR_EACH_SITE(site )
		{
			valid_index[site] = (int)index[site].value;

			if( index[site].value > 0 && index[site].value < VBB_UVLO_PTS )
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
		dspaverage			(FF1_CAPT, USE_ACCUM, USE_ACCUM);
		groupgetresults		(falling, NUM_SITES);

		whereat( FG_CAPT, VBB_UVLO_PTS-1, VBB_UVLO_PTS/2, 3.97 );
		groupgetresults( index, NUM_SITES);


		FOR_EACH_SITE(site )
		{
			valid_index[site] = (int)index[site].value;

			if( index[site].value > 0 && index[site].value < VBB_UVLO_PTS )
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
		dspaverage			(FF1_CAPT, USE_ACCUM, USE_ACCUM);
		groupgetresults		(rising, NUM_SITES);
		groupgetresults		(hyst, NUM_SITES);

		FOR_EACH_SITE( site )
			hyst[site].value = 1000*(rising[site].value - falling[site].value);

		msLogResultAll( DSIndex++, rising);
		msLogResultAll( DSIndex++, falling);
		msLogResultAll( DSIndex++, hyst);
 		if fastBin()	return( msSiteStat( MS_ALL ) );
	}
	else
	{
		DSIndex += 3;
		SetSubTestNumber( SubTestNmbr[DSIndex] );
	}


//7V reg
	mbits.set(	FF2_QMS_o, FF1_QMS_c);
	cbitclose ( FF2_TO_PULLUP );
	lwait( 2 MSEC );

	apu12set( GP_FF1_APU, APU12_OFF, 8.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );		//external supply for FF2 analog switches
	sp100setcapload( GP_VBB_SPU, SP_FV, 1.0, SP_100V, SP_100MA, 2 );
	lwait (4 MSEC );
	sp100setcapload( GP_VBB_SPU, SP_FV, VBB_MIN, SP_100V, SP_100MA, 2 );
	lwait (4 MSEC );
	cbitclose ( FF2_TO_PULLUP );
	lwait ( 2 MSEC );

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
		payload[site] = TESTMODE_ENABLE;	
	serial_write( TEST_CNTRL_1, payload, 2 );

	FOR_EACH_SITE( site )
		payload[site] = 0x0800;		//for AB DSC, to disable FF1 open drains
	serial_write( 0xA9, payload, 2 );

	FOR_EACH_SITE( site )						
		payload[site] = 0x8000 | (0x3A << 8);	//MUXA_VREG7_ATT; //bring out fault flag to FF2
	serial_write( 0xAC, payload, 2 );	
	lwait(4 MSEC);

	FOR_EACH_SITE( site )							//connect VREG7ATT to FF1
		payload[site] = 0x26;
	serial_write( 0xA8, payload, 2 );

	if(characterization)
	{
		qmsmv( GP_FF1_QMS, QMS_PREC, 52, 10.0 );
		groupgetresults( no_load_results_minVBB, NUM_SITES );
		msScaleDataAll( 7.09/1.206, no_load_results_minVBB, NUM_SITES);
		msLogResultAll( DSIndex++, no_load_results_minVBB);
		if fastBin() return FAILURE;

		sp100setcapload( GP_VBB_SPU, SP_FV, VBB_MAX, SP_100V, SP_100MA, 2 );
		lwait(8 MSEC);
		qmsmv( GP_FF1_QMS, QMS_PREC, 52, 10.0 );
		groupgetresults( no_load_results_maxVBB, NUM_SITES );
		msScaleDataAll( 7.09/1.206, no_load_results_maxVBB, NUM_SITES);
		msLogResultAll( DSIndex++, no_load_results_maxVBB);
		if fastBin() return FAILURE;

		FOR_EACH_SITE( site )							//apply load to VREG7
			payload[site] = 0x8;
		serial_write( 0xAA, payload, 2 );

		lwait (500);
		qmsmv( GP_FF1_QMS, QMS_PREC, 52, 10.0 );
		groupgetresults( load_results_maxVBB, NUM_SITES );
		msScaleDataAll( 7.09/1.206, load_results_maxVBB, NUM_SITES);
		msLogResultAll( DSIndex++, load_results_maxVBB);
		if fastBin() return FAILURE;

		sp100setcapload( GP_VBB_SPU, SP_FV, VBB_MIN, SP_100V, SP_100MA, 10 );
		lwait ( 30 MSEC );			//long wait needed here
		qmsmv( GP_FF1_QMS, QMS_PREC, 52, 10.0 );
		groupgetresults( load_results_minVBB, NUM_SITES );
		msScaleDataAll( 7.09/1.206, load_results_minVBB, NUM_SITES);
		msLogResultAll( DSIndex++, load_results_minVBB);
		if fastBin() return FAILURE;

		groupgetresults( load_reg_minVBB, NUM_SITES );
		groupgetresults( load_reg_maxVBB, NUM_SITES );

		FOR_EACH_SITE( site )
		{
			load_reg_minVBB[site].value = 100*(load_results_minVBB[site].value - no_load_results_minVBB[site].value)/no_load_results_minVBB[site].value;
			load_reg_maxVBB[site].value = 100*(load_results_maxVBB[site].value - no_load_results_maxVBB[site].value)/no_load_results_maxVBB[site].value;
		}

		msLogResultAll( DSIndex++, load_reg_minVBB);
		msLogResultAll( DSIndex++, load_reg_maxVBB);
		if fastBin() return FAILURE;


		FOR_EACH_SITE( site )							//clear load
			payload[site] = 0x0;
		serial_write( 0xAA, payload, 2 );

	}
	else
	{
		DSIndex+=6;
		SetSubTestNumber( SubTestNmbr[DSIndex] );
	}

	dssforcems	( DSS_ALL_ACTIVE_SITES,   "ZZZZ ZZZZ");
	sp100awgselect( GP_VBB_SPU, SPU_VREG7_AWG );	
	sp100set( GP_VBB_SPU, SP_FVAWG, SPU_VREG7_AWG_Data[0], SP_100V, SP_100MA);
	apu12set( GP_FF2_APU, APU12_FI, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );	


	apu12adcmode( GP_VBB_APU, APU12_ADC_OFF, 1 );
	apu12adcmode( GP_FF2_APU, APU12_MV, 1 );

	mclkchannel( MCLK_CH0, "GROUP%d, GROUP%d, GROUP%d", GP_VBB_SPU, GP_FF2_APU, GP_FF1_QMS );

	lwait( 1 MSEC );
	
	mclkstart( MCLK_SGL , VBB_UVLO_SEQ );			
	mclkstop();

	namearray( SPU_VREG7_AWG, NAMEARRAY_SP100_AWG, GP_VBB_SPU, 1 );
	namearray( FF1_CAPT, NAMEARRAY_QMS_DSP,	GP_FF1_QMS,	1 );
	//blockread( GP_FF2_APU, VBB_UVLO_PTS );
	namearray ( FF2_CAPT, NAMEARRAY_APU12ADC, GP_FF2_APU, 1 ); 

	mclkchannel( MCLK_CHLOFF, "GROUP%d, GROUP%d, GROUP%d", GP_VBB_SPU, GP_FF2_APU, GP_FF1_QMS );
	apu12adcmode( GP_FF2_APU, APU12_ADC_OFF, 1 );
	qmsset( GP_FF1_QMS, QMS_OFF, QMS_400KHZ );
	qmsadcmode( GP_FF1_QMS, QMS_ADC_OFF);

	// plots
	if (which_plots[UVLO_Plots])
	{
		dsp_dsptohost( FF1_CAPT, FF1_CAPT, 1, VBB_UVLO_PTS );
		plotoverlaytitles( "VBB 4V UVLO", "Time" );
		plotoverlay( FF1_CAPT, ADD_OVERLAY );
		plotoverlay( VBB_UVLO_CAPT, SHOW_OVERLAY );
	}
	
	whereat( FF2_CAPT, 1, VBB_UVLO_PTS/2, 3.95 );
	groupgetresults( index, NUM_SITES);


	FOR_EACH_SITE(site )
	{
		valid_index[site] = (int)index[site].value;

		if( index[site].value > 0 && index[site].value < VBB_UVLO_PTS )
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
	dspaverage			(FF1_CAPT, USE_ACCUM, USE_ACCUM);
	groupgetresults		(falling, NUM_SITES);
	
	whereat( FF2_CAPT, VBB_UVLO_PTS-1, VBB_UVLO_PTS/2, 3.95 );
	groupgetresults( index, NUM_SITES);


	FOR_EACH_SITE(site )
	{
		valid_index[site] = (int)index[site].value;

		if( index[site].value > 0 && index[site].value < VBB_UVLO_PTS )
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
	dspaverage			(FF1_CAPT, USE_ACCUM, USE_ACCUM);
	groupgetresults		(rising, NUM_SITES);


	FOR_EACH_SITE( site )
		hyst[site].value = 1000*(rising[site].value - falling[site].value);

	msScaleDataAll( 7.09/1.206, rising, NUM_SITES);
	msScaleDataAll( 7.09/1.206, falling, NUM_SITES);
	msScaleDataAll( 7.09/1.206, hyst, NUM_SITES);

	msLogResultAll( DSIndex++, rising);
	msLogResultAll( DSIndex++, falling);
	msLogResultAll( DSIndex++, hyst);

	////FOR_EACH_SITE(site)
	////{
	////	// log Rdson during dropout value
	////	msLogResult( site, DSIndex, (no_load_results_minVBB[site].value-load_results_minVBB[site].value)/0.002);
	////}
	DSIndex++;
	SetSubTestNumber( SubTestNmbr[DSIndex] );
 	if fastBin()	return( msSiteStat( MS_ALL ) );


	///////////
	// CLEAN UP
	///////////
	mclkmode(MCLK_CH0,MCLK_CLOCK,200,0); //clock to 100khz

	apu12set( GP_FF1_APU, APU12_OFF, 8.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );		//FF1 pullup
	apu12set( GP_FF2_APU, APU12_OFF, 8.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );		//FF1 pullup
	apu12set( GP_PU_APU, APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );		//FF1 pullup
	//apu12set( GP_VREF_APU, APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );		// 2.8V typical
	
	sp100setcapload( GP_VBB_SPU, SP_FV, 0.0, SP_100V, SP_100MA, 5 );
	
	qmsset			( GP_FF1_QMS, QMS_OFF, QMS_400KHZ );
	qmsadcmode		( GP_FF1_QMS, QMS_ADC_OFF);

	mclkchannel( MCLK_CHLOFF, "GROUP%d, GROUP%d", GP_VBB_SPU, GP_FF1_QMS );

	sp100adcmode( GP_VBB_SPU, SP_MV_OFF, SP_MI_OFF, 1 );
	sp100set( GP_VBB_SPU, SP_OFF, 0.0, SP_100V, SP_100MA );

	dspmode (GP_VBB_SPU, DSP_SP100, SP100_OFF );
	
	mclkmode( MCLK_CH0, MCLK_CLOCK, DIVIDER_100KHZ_FROM_20MHZ_MASTER, 0.0 );
	lwait( 1 MSEC );

	mbits.set(	
				PWM_DCHAN_o,
				FG_DCHAN_o,
				FF1_QMS_o,
				FF2_QMS_o,
				VBB1_SPU_o,
				FF1_APU_o,
				FF2_APU_o,
				FG_APU_o,
				PULLUP_APU_o);
	cbitopen ( FF1_TO_PULLUP, FF2_TO_PULLUP, FG_TO_PULLUP, VBB_TO_CAP );
	lwait( 2 MSEC );

	alarmset (    ALARM_OVERRANGE, ON );		// qms2

	uvlo_test_time = ltime(0);

    return( msSiteStat( MS_ALL ) ); // Return w/status
} // END_ETS_PRGFLOW_FUNC

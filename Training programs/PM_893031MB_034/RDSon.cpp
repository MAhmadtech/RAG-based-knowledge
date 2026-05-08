#include	"includes.h"

// Test Function: RDSon
ETS_PRGFLOW_FUNC RDSon( int DSIndex, LPCTSTR TestLabel )
{
	mark(0);

	if (location == PROBETEST)
		return( msSiteStat( MS_ALL ) ); // Return w/status

    //////////////////////////////////////
    // Update test numbering information
    SetTestNumber( TestNmbr[DSIndex] );
    SetSubTestNumber( SubTestNmbr[DSIndex] );

	double	Irdson = 1.5,	//Amps
			vds			[NUM_SITES][RDSON_VBB_LEVELS][NUM_OUTPUTS*2],
			rdson		[NUM_SITES][RDSON_VBB_LEVELS][NUM_OUTPUTS*2],
			R_metal		[NUM_SITES][NUM_OUTPUTS*2],
			R_bond		[NUM_SITES],
			R_lead		[NUM_SITES],
			R1			[NUM_SITES],
			R2			[NUM_SITES],
			R3			[NUM_SITES],
			vbb;
		
	if (limits == FT_LIMITS && temperature == ROOM)
		Irdson = 0.1;	//Room Only

	RESULTS_STR	results[NUM_SITES], results2[NUM_SITES];

	int		src_A = 0,
			src_B = 1,
			src_C = 2,
			snk_A = 3,
			snk_B = 4,
			snk_C = 5,
			vbb_level = 0,
			vbb_min = 0,
			vbb_nom = 1,
			vbb_nom_tied = 2,
			cnt_vbb_lvls,
			i,
			site;

	const int num_vbb_lvls  = 2;

	vbbmpu	= false;

	mbits.set ( VBB1_APU_c,
				
				//VREF_PIN22_APU_c,
		
				PWM_DCHAN_c,
				FG_DCHAN_c,

				OUTA_SPU_c,			//spu1 to output
				_SPUA_GND_c,		//dis spu low side from ground
				VBB1_SPU_LO_c,		//reference spu to vbb1

				OUTA2_SPU_c,		//spu2 to output
				_SPUB_GND_c,		//dis spu low side from ground
				VBB2_SPU_LO_c,		//reference spu to vbb2


				////OUTA_QMS_c,			//qms to ouptut
				////OUTA2_QMS_c,		//qms to ouptut
				////_QMSA_GND_c,		//dis qms low side from ground
				////_QMSB_GND_c,		//dis qms low side from ground
				////VBB1_QMS_LO_c,		//reference qms to vbb
				////VBB2_QMS_LO_c,		//reference qms to vbb

				VCP_APU_c,
				BUS1A_GND_c,		
				BUS2A_GND_c,
				BUS1B_GND_c,
				BUS2B_GND_c		

				);

	cbitclose (OUTA_TO_PIN16, OUTB_TO_PIN23, OUTC_TO_PIN26 );
	cbitclose( VBB1_TO_VBB2);
	lwait(2 MSEC);

	qmsset(GP_QMS, QMS_1V, QMS_400KHZ );
	qmsadcmode(GP_QMS, QMS_ADC16 );
	qmsset(GP_QMS2, QMS_1V, QMS_400KHZ );
	qmsadcmode(GP_QMS2, QMS_ADC16 );

	alarmset( ALARM_OVERRANGE, OFF );	//disable overrange due to low QMS range

	mclkmode(MCLK_CH0,MCLK_CLOCK,400,0); //clock to 50khz (cannot be reduced for TTR)

	FOR_EACH_SITE( site )
		R_lead[site]=3.5;

	for (cnt_vbb_lvls = 0; cnt_vbb_lvls < num_vbb_lvls; cnt_vbb_lvls++)
	{


		if(cnt_vbb_lvls == 0)
		{
			vbb_level = 0;
			vbb = VBB_MIN;
		}
		else 
		{
			if(cnt_vbb_lvls == 1)
				vbb_level = 1;		
			else
			{
				vbb_level = 2;		
				//cbitopen( VBB1_TO_VBB2);
				lwait(2 MSEC);
			}
			vbb = VBB_NOM;

			mbits.set ( 

				OUTA_SPU_c,			//spu1 to output
				VBB1_SPU_LO_c,		//reference spu to vbb1

				OUTA2_SPU_c,		//spu2 to output
				VBB2_SPU_LO_c		//reference spu to vbb2

				////OUTA_QMS_c,			//qms to ouptut
				////OUTA2_QMS_c,		//qms to ouptut
				////VBB1_QMS_LO_c,		//reference qms to vbb	
				////VBB2_QMS_LO_c		//reference qms to vbb	
			);


		}
		cbitopen ( LSS1_TO_LOPIN0, LSS2_TO_LOPIN5 );
		lwait ( 2 MSEC );

		///////////////////////
		//OutA Source
		///////////////////////
		apu12setcapload( GP_VBB_APU, APU12_FV, 0, APU12_30V, APU12_100MA, 4, APU12_PIN_TO_VI );
		lwait (4 MSEC );
		apu12setcapload( GP_VBB_APU, APU12_FV, 5.5, APU12_30V, APU12_100MA, 4, APU12_PIN_TO_VI );
		lwait ( 1 MSEC );
		apu12set( GP_VCP_APU, APU12_FV, 13, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );
		lwait ( 1 MSEC );

		////if ( GetUserSwitch( GP1 ) )		//if trim is enabled
		////{
		////	FOR_EACH_SITE( site )				
		////		payload[site] = eeprom_data[site].VBG_trim | eeprom_data[site].PLL_trim | eeprom_data[site].Ibias_trim;
		////	serial_write( SHADOW_ANALOG_TRIM, payload, 2 );
		////}
			
		FOR_EACH_SITE( site )
			payload[site] = TEST_CNTRL_UNLOCK_CODE;
		serial_write( TEST_CNTRL_UNLOCK, payload, 2 );

		FOR_EACH_SITE( site )
			payload[site] = TESTMODE_ENABLE ;			
		serial_write( TEST_CNTRL_1, payload, 2 );

		FOR_EACH_SITE( site )
			payload[site] = TC2_DRV_OUT_CNTRL | TC2_HS_OUTA ;			
		serial_write( TEST_CNTRL_2, payload, 2 );

		//CODE8 IBIAS Trim added for IOCP Failure at Room///

		//write Ibias code 8
		if (limits == FT_LIMITS && temperature == ROOM)
		{
			FOR_EACH_SITE( site )
			payload[site] = AT_IBIAS_MSB;
			serial_write( SHADOW_ANALOG_TRIM, payload, 2 );
		}

		///////////////////////////////////////////////////

		apu12setcapload( GP_VBB_APU, APU12_FV, vbb, APU12_30V, APU12_100MA, 4, APU12_PIN_TO_VI );
		lwait ( 1 MSEC );
		apu12set( GP_VCP_APU, APU12_FV, vbb+7.5, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );
		lwait ( 1 MSEC );


		//OUT referenced to VBB1
		if (limits == FT_LIMITS && temperature == ROOM)
			sp100awgselect( GP_OUT_SPU, RDSON_SRC_AWG_100mA ); //Room FT Only ZB
		else
			sp100awgselect( GP_OUT_SPU, RDSON_SRC_AWG );
		//sp100awgselect( GP_OUT_SPU, RDSON_SRC_AWG );
		sp100set( GP_OUT_SPU, SP_FIAWG, 0.0, SP_10V, SP_2A );	
		sp100adcmode(GP_OUT_SPU, SP_MV_10X, SP_MI_1X, 1 );
		dspmode( GP_OUT_SPU, DSP_SP100, SP100_ON );

		////sp100awgselect( GP_OUT2_SPU, RDSON_SRC_AWG );
		////sp100set( GP_OUT2_SPU, SP_FIAWG, 0.0, SP_10V, SP_2A );	
		////sp100adcmode(GP_OUT2_SPU, SP_MV_10X, SP_MI_1X, 1 );
		////dspmode( GP_OUT2_SPU, DSP_SP100, SP100_ON );

		mclkchannel( MCLK_CH0, "GROUP%d", GP_OUT_SPU);
		//mclkchannel( MCLK_CH0, "GROUP%d, GROUP%d", GP_OUT2_SPU, GP_QMS2 );
		lwait( 1 MS );			

		mclkstart( MCLK_SGL, RDSON_SEQ );
		mclkstop();

		namearray(RDSON_SPU_CAPT, NAMEARRAY_SP100_VADC_DSP, GP_OUT_SPU,1 );	
		dspaverage( RDSON_SPU_CAPT, 35, 40 );	//  vds @1.6A
		groupgetresults( results, NUM_SITES );
		msScaleDataAll( -1E3, results, NUM_SITES );		// mOhm src
		mclkchannel( MCLK_CHLOFF, "GROUP%d", GP_OUT_SPU);

		//OUT referenced to VBB2
		////sp100awgselect( GP_OUT_SPU, RDSON_SRC_AWG );
		////sp100set( GP_OUT_SPU, SP_FIAWG, 0.0, SP_10V, SP_2A );	
		////sp100adcmode(GP_OUT_SPU, SP_MV_10X, SP_MI_1X, 1 );
		////dspmode( GP_OUT_SPU, DSP_SP100, SP100_ON );

		if (limits == FT_LIMITS && temperature == ROOM)
			sp100awgselect( GP_OUT2_SPU, RDSON_SRC_AWG_100mA ); //Room FT Only ZB
		else
			sp100awgselect( GP_OUT2_SPU, RDSON_SRC_AWG );
		//sp100awgselect( GP_OUT2_SPU, RDSON_SRC_AWG );
		sp100set( GP_OUT2_SPU, SP_FIAWG, 0.0, SP_10V, SP_2A );	
		sp100adcmode(GP_OUT2_SPU, SP_MV_10X, SP_MI_1X, 1 );
		dspmode( GP_OUT2_SPU, DSP_SP100, SP100_ON );

		mclkchannel( MCLK_CH0, "GROUP%d", GP_OUT2_SPU);
		//mclkchannel( MCLK_CH0, "GROUP%d, GROUP%d", GP_OUT2_SPU, GP_QMS2 );
		lwait( 1 MS );			

		mclkstart( MCLK_SGL, RDSON_SEQ );
		mclkstop();


		//namearray("RDSON_SPU_I", NAMEARRAY_SP100_IADC_DSP, GP_OUT_SPU, 1 );					
		namearray(RDSON_SPU_CAPT, NAMEARRAY_SP100_VADC_DSP, GP_OUT2_SPU,1 );		
		//namearray(RDSON_CAPT , NAMEARRAY_QMS_DSP, GP_QMS2, 1 );
		dspaverage( RDSON_SPU_CAPT, 35, 40 );	//  vds @1.6A
		groupgetresults( results2, NUM_SITES );
		msScaleDataAll( -1E3, results2, NUM_SITES );		// mOhm src

		mclkchannel( MCLK_CHLOFF, "GROUP%d", GP_OUT2_SPU);

		FOR_EACH_SITE( site )
		{			
			R_metal[site][src_A]	= (results2[site].value - results[site].value)/(Irdson/2);
			R_bond[site] = (VBB_resistance[site].value - R_metal[site][src_A]-2*R_lead[site])/2;
			R1[site] = R_bond[site] + R_lead[site];
			R2[site] = R_metal[site][src_A]+ R_bond[site] + R_lead[site];
			R3[site] = results[site].value/(Irdson/2) - R1[site];
			vds[site][vbb_level][src_A]	= results2[site].value;
			rdson[site][vbb_level][src_A]	= R3[site] + (R1[site] * R2[site] / (R1[site]+R2[site]));			//Rmeas-R1 + R1||R2
			rdson_global[site][vbb_level][src_A] = rdson[site][vbb_level][src_A];
		}

		if (which_plots[RdsOn_Plots])
		{
			dsp_dsptohost( RDSON_SPU_CAPT,	RDSON_SPU_CAPT,	1, RDSON_PTS );
			//dsp_dsptohost( RDSON_CAPT,		RDSON_CAPT,		1, RDSON_PTS );

			namearray(RDSON_SRC_AWG, NAMEARRAY_SP100_AWG, GP_OUT2_SPU, 1 );

			plotoverlaytitles( "RdsOn Source2 Vbb 4V", "Time" );
			
			plotoverlay( RDSON_SRC_AWG, ADD_OVERLAY );
			plotoverlay( RDSON_SPU_CAPT, ADD_OVERLAY );
			plotoverlay( RDSON_CAPT, SHOW_OVERLAY );
		}

		apu12set( GP_VCP_APU, APU12_OFF, vbb+7.5, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );
		lwait ( 2 MSEC );
		sp100set( GP_OUT_SPU, SP_OFF, 0.0, SP_10V, SP_2A );
		sp100set( GP_OUT2_SPU, SP_OFF, 0.0, SP_10V, SP_2A );
		apu12setcapload( GP_VBB_APU, APU12_FV, 0, APU12_30V, APU12_100MA, 4, APU12_PIN_TO_VI );
		lwait ( 1 MSEC );
		
		mbits.set ( OUTA_SPU_o,
					OUTA2_SPU_o,
					OUTA_QMS_o,
					OUTA2_QMS_o);

		///////////////////////
		//OutB Source
		///////////////////////

		if(characterization || cnt_vbb_lvls > 0 || (limits == FT_LIMITS && temperature == ROOM) )
		{
			mbits.set ( 
						OUTB_SPU_c,
						OUTB2_SPU_c,
						OUTB_QMS_c,
						OUTB2_QMS_c);
			lwait ( 2 MSEC );

			apu12setcapload( GP_VBB_APU, APU12_FV, 5.5, APU12_30V, APU12_100MA, 4, APU12_PIN_TO_VI );
			lwait ( 1 MSEC );
			apu12set( GP_VCP_APU, APU12_FV, 13, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );
			lwait ( 1 MSEC );

			////if ( GetUserSwitch( GP1 ) )		//if trim is enabled
			////{
			////	FOR_EACH_SITE( site )				
			////		payload[site] = eeprom_data[site].VBG_trim | eeprom_data[site].PLL_trim | eeprom_data[site].Ibias_trim;
			////	serial_write( SHADOW_ANALOG_TRIM, payload, 2 );
			////}
			FOR_EACH_SITE( site )
				payload[site] = TEST_CNTRL_UNLOCK_CODE;
			serial_write( TEST_CNTRL_UNLOCK, payload, 2 );

			FOR_EACH_SITE( site )
				payload[site] = TESTMODE_ENABLE ;			
			serial_write( TEST_CNTRL_1, payload, 2 );

			FOR_EACH_SITE( site )
				payload[site] = TC2_DRV_OUT_CNTRL | TC2_HS_OUTB ;			
			serial_write( TEST_CNTRL_2, payload, 2 );

			//CODE8 IBIAS Trim added for IOCP Failure at Room///

			//write Ibias code 8
			if (limits == FT_LIMITS && temperature == ROOM)
			{
				FOR_EACH_SITE( site )
				payload[site] = AT_IBIAS_MSB;
				serial_write( SHADOW_ANALOG_TRIM, payload, 2 );
			}

			///////////////////////////////////////////////////

			apu12setcapload( GP_VBB_APU, APU12_FV, vbb, APU12_30V, APU12_100MA, 4, APU12_PIN_TO_VI );
			lwait ( 1 MSEC );
			apu12set( GP_VCP_APU, APU12_FV, vbb+7.5, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );
			lwait ( 1 MSEC );

			if (limits == FT_LIMITS && temperature == ROOM)
				sp100awgselect( GP_OUT_SPU, RDSON_SRC_AWG_100mA ); //Room FT Only ZB
			else
				sp100awgselect( GP_OUT_SPU, RDSON_SRC_AWG );
			//sp100awgselect( GP_OUT_SPU, RDSON_SRC_AWG );
			sp100set( GP_OUT_SPU, SP_FIAWG, 0.0, SP_10V, SP_2A );	
			sp100adcmode(GP_OUT_SPU, SP_MV_10X, SP_MI_1X, 1 );
			dspmode( GP_OUT_SPU, DSP_SP100, SP100_ON );

			mclkchannel( MCLK_CH0, "GROUP%d", GP_OUT_SPU);

			//OUT referenced to VBB2
			mclkstart( MCLK_SGL, RDSON_SEQ );
			mclkstop();
					
			//namearray("RDSON_SPU_I", NAMEARRAY_SP100_IADC_DSP, GP_OUT2_SPU, 1 );			
			namearray(RDSON_SPU_CAPT, NAMEARRAY_SP100_VADC_DSP, GP_OUT_SPU, 1 );			
			//namearray(RDSON_CAPT , NAMEARRAY_QMS_DSP, GP_QMS2, 1 );
			dspaverage( RDSON_SPU_CAPT, 35, 40 );	//  vds @1.6A
			groupgetresults( results, NUM_SITES );
			msScaleDataAll( -1E3, results, NUM_SITES );		// mOhm src

			mclkchannel( MCLK_CHLOFF, "GROUP%d", GP_OUT_SPU );

			if (limits == FT_LIMITS && temperature == ROOM)
				sp100awgselect( GP_OUT2_SPU, RDSON_SRC_AWG_100mA ); //Room FT Only ZB
			else
				sp100awgselect( GP_OUT2_SPU, RDSON_SRC_AWG );
			//sp100awgselect( GP_OUT2_SPU, RDSON_SRC_AWG );
			sp100set( GP_OUT2_SPU, SP_FIAWG, 0.0, SP_10V, SP_2A );	
			sp100adcmode(GP_OUT2_SPU, SP_MV_10X, SP_MI_1X, 1 );
			dspmode( GP_OUT2_SPU, DSP_SP100, SP100_ON );

			mclkchannel( MCLK_CH0, "GROUP%d", GP_OUT2_SPU);

			//OUT referenced to VBB2
			mclkstart( MCLK_SGL, RDSON_SEQ );
			mclkstop();
					
			//namearray("RDSON_SPU_I", NAMEARRAY_SP100_IADC_DSP, GP_OUT2_SPU, 1 );			
			namearray(RDSON_SPU_CAPT, NAMEARRAY_SP100_VADC_DSP, GP_OUT2_SPU, 1 );			
			//namearray(RDSON_CAPT , NAMEARRAY_QMS_DSP, GP_QMS2, 1 );
			dspaverage( RDSON_SPU_CAPT, 35, 40 );	//  vds @1.6A
			groupgetresults( results2, NUM_SITES );
			msScaleDataAll( -1E3, results2, NUM_SITES );		// mOhm src

			mclkchannel( MCLK_CHLOFF, "GROUP%d, GROUP%d", GP_OUT_SPU, GP_OUT2_SPU );

			//Coach src OutB
			int rdson_srcB_offset[3][4] = { 0,0,/*62*/0,0, ////COLD
											0,0,0,0, //ROOM
										    0,0,/*62*/0,0, //HOT_127C
								 		  };				  
 

			FOR_EACH_SITE( site )
			{

				R_metal[site][src_B]	= (results2[site].value - results[site].value)/(Irdson/2);
				R_bond[site] = (VBB_resistance[site].value - R_metal[site][src_B]-2*R_lead[site])/2;
				R1[site] = R_bond[site] + R_lead[site];
				R2[site] = R_metal[site][src_B]+ R_bond[site] + R_lead[site];
				R3[site] = results[site].value/(Irdson/2) - R1[site];
				vds[site][vbb_level][src_B]	= results2[site].value;
				rdson[site][vbb_level][src_B]	= R3[site] + (R1[site] * R2[site] / (R1[site]+R2[site]));			//Rmeas-R1 + R1||R2
				if ( package == ET_32)
				{
					rdson[site][vbb_level][src_B] = rdson[site][vbb_level][src_B]-rdson_srcB_offset[temperature-1][site];//Coach
				}
				////////due to HW modification requiring shorting of pins 12 & 13
				//////if ( package == ET_32 && temperature == HOT_125)
				//////	rdson[site][vbb_level][src_B]	-= 100; 
				//////else if ( package == ET_32 && temperature == ROOM)
				//////	rdson[site][vbb_level][src_B]	-= 85; 

				rdson_global[site][vbb_level][src_B] = rdson[site][vbb_level][src_B];

			}

			if (which_plots[RdsOn_Plots])
			{
				dsp_dsptohost( RDSON_SPU_CAPT,	RDSON_SPU_CAPT,	1, RDSON_PTS );
				//dsp_dsptohost( RDSON_CAPT,		RDSON_CAPT,		1, RDSON_PTS );

				namearray(RDSON_SRC_AWG, NAMEARRAY_SP100_AWG, GP_OUT2_SPU, 1 );

				plotoverlaytitles( "RdsOn Source2 Vbb 4V", "Time" );
				
				plotoverlay( RDSON_SRC_AWG, ADD_OVERLAY );
				plotoverlay( RDSON_SPU_CAPT, ADD_OVERLAY );
				plotoverlay( RDSON_CAPT, SHOW_OVERLAY );
			}


			apu12set( GP_VCP_APU, APU12_OFF, vbb+7.5, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );
			lwait ( 2 MSEC );
			sp100set( GP_OUT_SPU, SP_OFF, 0.0, SP_10V, SP_2A );
			sp100set( GP_OUT2_SPU, SP_OFF, 0.0, SP_10V, SP_2A );
			apu12setcapload( GP_VBB_APU, APU12_FV, 0, APU12_30V, APU12_100MA, 4, APU12_PIN_TO_VI );
			lwait ( 1 MSEC );


			mbits.set ( OUTB_SPU_o,
						OUTB2_SPU_o,
						OUTB_QMS_o,
						OUTB2_QMS_o);
			lwait ( 2 MSEC );

		}

		///////////////////////
		//OutC Source
		///////////////////////

		if(characterization || cnt_vbb_lvls > 0 || (limits == FT_LIMITS && temperature == ROOM))
		{
			mbits.set ( 
						OUTC_SPU_c,
						OUTC2_SPU_c,
						OUTC_QMS_c,
						OUTC2_QMS_c);
			lwait ( 2 MSEC );

			apu12setcapload( GP_VBB_APU, APU12_FV, 5.5, APU12_30V, APU12_100MA, 4, APU12_PIN_TO_VI );
			lwait ( 1 MSEC );
			apu12set( GP_VCP_APU, APU12_FV, 13, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );
			lwait ( 1 MSEC );

			////if ( GetUserSwitch( GP1 ) )		//if trim is enabled
			////{
			////	FOR_EACH_SITE( site )				
			////		payload[site] = eeprom_data[site].VBG_trim | eeprom_data[site].PLL_trim | eeprom_data[site].Ibias_trim;
			////	serial_write( SHADOW_ANALOG_TRIM, payload, 2 );
			////}

			FOR_EACH_SITE( site )
				payload[site] = TEST_CNTRL_UNLOCK_CODE;
			serial_write( TEST_CNTRL_UNLOCK, payload, 2 );

			FOR_EACH_SITE( site )
				payload[site] = TESTMODE_ENABLE ;			
			serial_write( TEST_CNTRL_1, payload, 2 );

			FOR_EACH_SITE( site )
				payload[site] = TC2_DRV_OUT_CNTRL | TC2_HS_OUTC ;			
			serial_write( TEST_CNTRL_2, payload, 2 );

			//CODE8 IBIAS Trim added for IOCP Failure at Room///

			//write Ibias code 8
			if (limits == FT_LIMITS && temperature == ROOM)
			{
				FOR_EACH_SITE( site )
				payload[site] = AT_IBIAS_MSB;
				serial_write( SHADOW_ANALOG_TRIM, payload, 2 );
			}

			///////////////////////////////////////////////////

			apu12setcapload( GP_VBB_APU, APU12_FV, vbb, APU12_30V, APU12_100MA, 4, APU12_PIN_TO_VI );
			lwait ( 1 MSEC );
			apu12set( GP_VCP_APU, APU12_FV, vbb+7.5, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );
			lwait ( 1 MSEC );

			if (limits == FT_LIMITS && temperature == ROOM)
				sp100awgselect( GP_OUT_SPU, RDSON_SRC_AWG_100mA ); //Room FT Only ZB
			else
				sp100awgselect( GP_OUT_SPU, RDSON_SRC_AWG );
			//sp100awgselect( GP_OUT_SPU, RDSON_SRC_AWG );
			sp100set( GP_OUT_SPU, SP_FIAWG, 0.0, SP_10V, SP_2A );
			sp100adcmode(GP_OUT_SPU, SP_MV_10X, SP_MI_1X, 1 );
			dspmode( GP_OUT_SPU, DSP_SP100, SP100_ON );

			mclkchannel( MCLK_CH0, "GROUP%d", GP_OUT_SPU );
			lwait( 1 MS );		

			//OUT referenced to VBB2
			mclkstart( MCLK_SGL, RDSON_SEQ );
			mclkstop();
					
			//namearray("RDSON_SPU_I", NAMEARRAY_SP100_IADC_DSP, GP_OUT2_SPU, 1 );			
			namearray(RDSON_SPU_CAPT, NAMEARRAY_SP100_VADC_DSP, GP_OUT_SPU, 1 );			
			//namearray(RDSON_CAPT , NAMEARRAY_QMS_DSP, GP_QMS2, 1 );
			dspaverage( RDSON_SPU_CAPT, 35, 40 );	//  vds @1.6A
			groupgetresults( results, NUM_SITES );
			msScaleDataAll( -1E3, results, NUM_SITES );		// mOhm src

			mclkchannel( MCLK_CHLOFF, "GROUP%d", GP_OUT_SPU );


			if (limits == FT_LIMITS && temperature == ROOM)
				sp100awgselect( GP_OUT2_SPU, RDSON_SRC_AWG_100mA ); //Room FT Only ZB
			else
				sp100awgselect( GP_OUT2_SPU, RDSON_SRC_AWG );
			//sp100awgselect( GP_OUT2_SPU, RDSON_SRC_AWG );
			sp100set( GP_OUT2_SPU, SP_FIAWG, 0.0, SP_10V, SP_2A );	
			sp100adcmode(GP_OUT2_SPU, SP_MV_10X, SP_MI_1X, 1 );
			dspmode( GP_OUT2_SPU, DSP_SP100, SP100_ON );

			mclkchannel( MCLK_CH0, "GROUP%d", GP_OUT2_SPU );
			lwait( 1 MS );		

			//OUT referenced to VBB2
			mclkstart( MCLK_SGL, RDSON_SEQ );
			mclkstop();
							
			namearray(RDSON_SPU_CAPT, NAMEARRAY_SP100_VADC_DSP, GP_OUT2_SPU, 1 );			
			//namearray(RDSON_CAPT , NAMEARRAY_QMS_DSP, GP_QMS2, 1 );
			dspaverage( RDSON_SPU_CAPT, 35, 40 );	//  vds @1.6A
			groupgetresults( results2, NUM_SITES );
			msScaleDataAll( -1E3, results2, NUM_SITES );		// mOhm src

			mclkchannel( MCLK_CHLOFF, "GROUP%d, GROUP%d", GP_OUT_SPU, GP_OUT2_SPU );

			FOR_EACH_SITE( site )
			{

				R_metal[site][src_C]	= (results[site].value - results2[site].value)/(Irdson/2);
				R_bond[site] = (VBB_resistance[site].value - R_metal[site][src_C]-2*R_lead[site])/2;
				R1[site] = R_bond[site] + R_lead[site];
				R2[site] = R_metal[site][src_C]+ R_bond[site] + R_lead[site];
				R3[site] = results2[site].value/(Irdson/2) - R1[site];
				vds[site][vbb_level][src_C]	= results2[site].value;
				rdson[site][vbb_level][src_C]	= R3[site] + (R1[site] * R2[site] / (R1[site]+R2[site]));			//Rmeas-R1 + R1||R2
				rdson_global[site][vbb_level][src_C] = rdson[site][vbb_level][src_C];

			}


			apu12set( GP_VCP_APU, APU12_OFF, vbb+7.5, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );
			lwait ( 2 MSEC );
			sp100set( GP_OUT_SPU, SP_OFF, 0.0, SP_10V, SP_2A );
			apu12setcapload( GP_VBB_APU, APU12_FV, 0, APU12_30V, APU12_100MA, 4, APU12_PIN_TO_VI );
			lwait ( 1 MSEC );
		}

		mbits.set(	OUTC_SPU_o,
					OUTC2_SPU_o,
					OUTC_QMS_o,
					OUTC2_QMS_o,
					VBB1_SPU_LO_o,
					VBB2_SPU_LO_o,
					//VBB1_QMS_LO_o,
					//VBB2_QMS_LO_o,
					LSS1_SPU_LO_c,
					LSS2_SPU_LO_c
					//LSS1_QMS_LO_c,
					//LSS2_QMS_LO_c,
					//_SPUA_GND_o
					);

		cbitclose ( LSS1_TO_LOPIN0, LSS2_TO_LOPIN5 );

		///////////////////////
		//OutA Sink
		///////////////////////
		
		if(characterization || cnt_vbb_lvls > 0 || (limits == FT_LIMITS && temperature == ROOM))
		{
			mbits.set(	
						LSS1_BUS_o,
						LSS2_BUS_c,

						OUTA_SPU_c,
						OUTA2_SPU_c,

						OUTA_QMS_c,
						OUTA2_QMS_c);

			cbitclose ( LSS1_TO_LOPIN0, LSS2_TO_LOPIN5 );
			lwait ( 2 MSEC );


			apu12setcapload( GP_VBB_APU, APU12_FV, 5.5, APU12_30V, APU12_100MA, 4, APU12_PIN_TO_VI );
			////apu12set( GP_VCP_APU, APU12_FV, 13, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );
			lwait (4 MSEC );

			FOR_EACH_SITE( site )
				payload[site] = TEST_CNTRL_UNLOCK_CODE;
			serial_write( TEST_CNTRL_UNLOCK, payload, 2 );

			FOR_EACH_SITE( site )
				payload[site] = TESTMODE_ENABLE ;			
			serial_write( TEST_CNTRL_1, payload, 2 );

			FOR_EACH_SITE( site )
				payload[site] = TC2_DRV_OUT_CNTRL | TC2_LS_OUTA ;			
			serial_write( TEST_CNTRL_2, payload, 2 );

			//CODE8 IBIAS Trim added for IOCP Failure at Room///

			//write Ibias code 8
			if (limits == FT_LIMITS && temperature == ROOM)
			{
				FOR_EACH_SITE( site )
				payload[site] = AT_IBIAS_MSB;
				serial_write( SHADOW_ANALOG_TRIM, payload, 2 );
			}	

			///////////////////////////////////////////////////

			apu12setcapload( GP_VBB_APU, APU12_FV, vbb, APU12_30V, APU12_100MA, 4, APU12_PIN_TO_VI );
			lwait (4 MSEC );
			apu12set( GP_VCP_APU, APU12_FV, vbb+7.5, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );
			lwait (4 MSEC );

			////if ( GetUserSwitch( GP1 ) )		//if trim is enabled
			////{
			////	FOR_EACH_SITE( site )				
			////		payload[site] = eeprom_data[site].VBG_trim | eeprom_data[site].PLL_trim | eeprom_data[site].Ibias_trim;
			////	serial_write( SHADOW_ANALOG_TRIM, payload, 2 );
			////}



			//execute twice for now due to test mode issues
			FOR_EACH_SITE( site )
				payload[site] = TEST_CNTRL_UNLOCK_CODE;
			serial_write( TEST_CNTRL_UNLOCK, payload, 2 );

			FOR_EACH_SITE( site )
				payload[site] = TESTMODE_ENABLE ;			
			serial_write( TEST_CNTRL_1, payload, 2 );
///rhyan
		//	sync();
			FOR_EACH_SITE( site )
				payload[site] = TC2_DRV_OUT_CNTRL | TC2_LS_OUTA ;			
			serial_write( TEST_CNTRL_2, payload, 2 );

		//	sync();


			///rhyan//
			//CODE8 IBIAS Trim added for IOCP Failure at Room///

			//write Ibias code 8
			if (limits == FT_LIMITS && temperature == ROOM)
			{
				FOR_EACH_SITE( site )
				payload[site] = AT_IBIAS_MSB;
				serial_write( SHADOW_ANALOG_TRIM, payload, 2 );
			}

			///////////////////////////////////////////////////

			apu12setcapload( GP_VBB_APU, APU12_FV, vbb, APU12_30V, APU12_100MA, 4, APU12_PIN_TO_VI );
			lwait (4 MSEC );
			apu12set( GP_VCP_APU, APU12_FV, vbb+7.5, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );
			lwait (4 MSEC );


			if (limits == FT_LIMITS && temperature == ROOM)
				sp100awgselect( GP_OUT_SPU, RDSON_SNK_AWG_100mA ); //Room FT Only ZB
			else
				sp100awgselect( GP_OUT_SPU, RDSON_SNK_AWG );
			//sp100awgselect( GP_OUT_SPU, RDSON_SNK_AWG );
			sp100set( GP_OUT_SPU, SP_FIAWG, 0.0, SP_10V, SP_2A );	
			sp100adcmode(GP_OUT_SPU, SP_MV_10X, SP_MI_1X, 1 );
			dspmode( GP_OUT_SPU, DSP_SP100, SP100_ON );
			mclkchannel( MCLK_CH0, "GROUP%d", GP_OUT_SPU );


			mclkstart( MCLK_SGL, RDSON_SEQ );
			mclkstop();

					
			//namearray("RDSON_SPU_I", NAMEARRAY_SP100_IADC_DSP, GP_OUT2_SPU, 1 );	
			namearray(RDSON_SPU_CAPT, NAMEARRAY_SP100_VADC_DSP, GP_OUT_SPU, 1 );				
			//namearray(RDSON_CAPT , NAMEARRAY_QMS_DSP, GP_OUT_QMS, 1 );
			dspaverage( RDSON_SPU_CAPT, 35, 40 );	//  vds @1.6A
			groupgetresults( results, NUM_SITES );
			msScaleDataAll( 1E3, results, NUM_SITES );		// mOhm src

			mclkchannel( MCLK_CHLOFF, "GROUP%d", GP_OUT_SPU );
			mbits.set(	
						LSS1_BUS_c,
						LSS2_BUS_o
						);
			lwait ( 2 MSEC );

			if (limits == FT_LIMITS && temperature == ROOM)
				sp100awgselect( GP_OUT2_SPU, RDSON_SNK_AWG_100mA ); //Room FT Only ZB
			else
				sp100awgselect( GP_OUT2_SPU, RDSON_SNK_AWG );
			//sp100awgselect( GP_OUT2_SPU, RDSON_SNK_AWG );
			sp100set( GP_OUT2_SPU, SP_FIAWG, 0.0, SP_10V, SP_2A );	
			sp100adcmode(GP_OUT2_SPU, SP_MV_10X, SP_MI_1X, 1 );
			dspmode( GP_OUT2_SPU, DSP_SP100, SP100_ON );

			mclkchannel( MCLK_CH0, "GROUP%d", GP_OUT2_SPU );

			mclkstart( MCLK_SGL, RDSON_SEQ );
			mclkstop();
				
			//namearray("RDSON_SPU_I", NAMEARRAY_SP100_IADC_DSP, GP_OUT2_SPU, 1 );	
			//namearray(RDSON_SPU_CAPT, NAMEARRAY_SP100_VADC_DSP, GP_OUT_SPU, 1 );	
			namearray(RDSON_SPU_CAPT, NAMEARRAY_SP100_VADC_DSP, GP_OUT2_SPU, 1 );			
			//namearray(RDSON_CAPT , NAMEARRAY_QMS_DSP, GP_OUT_QMS, 1 );
			dspaverage( RDSON_SPU_CAPT, 35, 40 );	//  vds @1.6A
			groupgetresults( results2, NUM_SITES );
			msScaleDataAll( 1E3, results2, NUM_SITES );		// mOhm src

			mclkchannel( MCLK_CHLOFF, "GROUP%d, GROUP%d, GROUP%d", GP_OUT_QMS, GP_OUT_SPU, GP_OUT2_SPU );



			FOR_EACH_SITE( site )
			{

				R_metal[site][snk_A]	= (results2[site].value - results[site].value)/(Irdson/2);
				R_bond[site] = (LSS_resistance[site].value - R_metal[site][snk_A]-2*R_lead[site])/2;
				R1[site] = R_bond[site] + R_lead[site];
				R2[site] = R_metal[site][snk_A]+ R_bond[site] + R_lead[site];
				R3[site] = results[site].value/(Irdson/2) - R1[site];
				vds[site][vbb_level][snk_A]	= results2[site].value;
				rdson[site][vbb_level][snk_A]	= R3[site] + (R1[site] * R2[site] / (R1[site]+R2[site]));			//Rmeas-R1 + R1||R2
				rdson_global[site][vbb_level][snk_A] = rdson[site][vbb_level][snk_A];
			}

			if (which_plots[RdsOn_Plots])
			{
				dsp_dsptohost( RDSON_SPU_CAPT,	RDSON_SPU_CAPT,	1, RDSON_PTS );
				//dsp_dsptohost( RDSON_CAPT,		RDSON_CAPT,		1, RDSON_PTS );

				namearray(RDSON_SRC_AWG, NAMEARRAY_SP100_AWG, GP_OUT2_SPU, 1 );

				plotoverlaytitles( "RdsOn Sink2 Vbb 4V", "Time" );
				
				plotoverlay( RDSON_SRC_AWG, ADD_OVERLAY );
				plotoverlay( RDSON_SPU_CAPT, ADD_OVERLAY );
				plotoverlay( RDSON_CAPT, SHOW_OVERLAY );
			}

			apu12set( GP_VCP_APU, APU12_OFF, vbb+7.5, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );
			lwait ( 2 MSEC );
			sp100set( GP_OUT_SPU, SP_OFF, 0.0, SP_10V, SP_2A );
			sp100set( GP_OUT2_SPU, SP_OFF, 0.0, SP_10V, SP_2A );
			apu12setcapload( GP_VBB_APU, APU12_FV, 0, APU12_30V, APU12_100MA, 4, APU12_PIN_TO_VI );
			lwait ( 1 MSEC );
			
			mbits.set ( OUTA_SPU_o,
						OUTA2_SPU_o,
						OUTA_QMS_o,
						OUTA2_QMS_o);
		}

		///////////////////////
		//OutB Sink
		///////////////////////

		mbits.set ( 
					LSS1_BUS_o,
					LSS2_BUS_c,
					OUTB_SPU_c,
					OUTB2_SPU_c,
					OUTB_QMS_c,
					OUTB2_QMS_c );
		lwait ( 2 MSEC );

		apu12setcapload( GP_VBB_APU, APU12_FV, 5.5, APU12_30V, APU12_100MA, 4, APU12_PIN_TO_VI );
		lwait ( 1 MSEC );
		apu12set( GP_VCP_APU, APU12_FV, 13, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );
		lwait ( 1 MSEC );

		////if ( GetUserSwitch( GP1 ) )		//if trim is enabled
		////{
		////	FOR_EACH_SITE( site )				
		////		payload[site] = eeprom_data[site].VBG_trim | eeprom_data[site].PLL_trim | eeprom_data[site].Ibias_trim;
		////	serial_write( SHADOW_ANALOG_TRIM, payload, 2 );
		////}

		FOR_EACH_SITE( site )
			payload[site] = TEST_CNTRL_UNLOCK_CODE;
		serial_write( TEST_CNTRL_UNLOCK, payload, 2 );

		FOR_EACH_SITE( site )
			payload[site] = TESTMODE_ENABLE ;			
		serial_write( TEST_CNTRL_1, payload, 2 );

		FOR_EACH_SITE( site )
			payload[site] = TC2_DRV_OUT_CNTRL | TC2_LS_OUTB ;			
		serial_write( TEST_CNTRL_2, payload, 2 );

		//CODE8 IBIAS Trim added for IOCP Failure at Room///

		//write Ibias code 8
		if (limits == FT_LIMITS && temperature == ROOM)
		{
			FOR_EACH_SITE( site )
			payload[site] = AT_IBIAS_MSB;
			serial_write( SHADOW_ANALOG_TRIM, payload, 2 );
		}

		///////////////////////////////////////////////////

		apu12setcapload( GP_VBB_APU, APU12_FV, vbb, APU12_30V, APU12_100MA, 4, APU12_PIN_TO_VI );
		lwait ( 1 MSEC );
		apu12set( GP_VCP_APU, APU12_FV, vbb+7.5, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );
		lwait ( 1 MSEC );

		if (limits == FT_LIMITS && temperature == ROOM)
			sp100awgselect( GP_OUT_SPU, RDSON_SNK_AWG_100mA ); //Room FT Only ZB
		else
			sp100awgselect( GP_OUT_SPU, RDSON_SNK_AWG );
		//sp100awgselect( GP_OUT_SPU, RDSON_SNK_AWG );
		sp100set( GP_OUT_SPU, SP_FIAWG, 0.0, SP_10V, SP_2A );	
		sp100adcmode(GP_OUT_SPU, SP_MV_10X, SP_MI_1X, 1 );
		dspmode( GP_OUT_SPU, DSP_SP100, SP100_ON );

		mclkchannel( MCLK_CH0, "GROUP%d", GP_OUT_SPU);

		mclkstart( MCLK_SGL, RDSON_SEQ );
		mclkstop();
				
		//namearray("RDSON_SPU_I", NAMEARRAY_SP100_IADC_DSP, GP_OUT2_SPU, 1 );	
		namearray(RDSON_SPU_CAPT, NAMEARRAY_SP100_VADC_DSP, GP_OUT_SPU, 1 );	
		namearray(RDSON_SNK_AWG, NAMEARRAY_SP100_AWG, GP_OUT_SPU, 1 ); //----- New: for debug----.
		//namearray(RDSON_CAPT , NAMEARRAY_QMS_DSP, GP_QMS2, 1 );
		dspaverage( RDSON_SPU_CAPT, 35, 40 );	//  vds @1.6A
		groupgetresults( results, NUM_SITES );
		msScaleDataAll( 1E3, results, NUM_SITES );		// mOhm src

		mclkchannel( MCLK_CHLOFF, "GROUP%d", GP_OUT_SPU);


		if (limits == FT_LIMITS && temperature == ROOM)
			sp100awgselect( GP_OUT2_SPU, RDSON_SNK_AWG_100mA ); //Room FT Only ZB
		else
			sp100awgselect( GP_OUT2_SPU, RDSON_SNK_AWG );
		//sp100awgselect( GP_OUT2_SPU, RDSON_SNK_AWG );
		sp100set( GP_OUT2_SPU, SP_FIAWG, 0.0, SP_10V, SP_2A );	
		sp100adcmode(GP_OUT2_SPU, SP_MV_10X, SP_MI_1X, 1 );
		dspmode( GP_OUT2_SPU, DSP_SP100, SP100_ON );

		mclkchannel( MCLK_CH0, "GROUP%d", GP_OUT2_SPU);
		mbits.set(	
					LSS1_BUS_c,
					LSS2_BUS_o
					);
		lwait(2 MSEC);

		mclkstart( MCLK_SGL, RDSON_SEQ );
		mclkstop();
				
		//namearray("RDSON_SPU_I", NAMEARRAY_SP100_IADC_DSP, GP_OUT2_SPU, 1 );	
		namearray(RDSON_SPU_CAPT, NAMEARRAY_SP100_VADC_DSP, GP_OUT2_SPU, 1 );		
		
		//namearray(RDSON_SNK_AWG, NAMEARRAY_SP100_AWG, GP_OUT2_SPU, 1 ); //----- New: for debug----.

		//namearray(RDSON_CAPT , NAMEARRAY_QMS_DSP, GP_QMS2, 1 );
		dspaverage( RDSON_SPU_CAPT, 35, 40 );	//  vds @1.6A
		groupgetresults( results2, NUM_SITES );
		msScaleDataAll( 1E3, results2, NUM_SITES );		// mOhm src

		mclkchannel( MCLK_CHLOFF, "GROUP%d", GP_OUT2_SPU);
		//Coach sink Out B
		int rdson_sinkB_offset[3][4] = {0,0,0,0, //COLD
										0,0,0,0, //ROOM
										0,0,0,0  //HOT
										};
			
		FOR_EACH_SITE( site )
		{
				R_metal[site][snk_B]	= (results2[site].value - results[site].value)/(Irdson/2);
				R_bond[site] = (LSS_resistance[site].value - R_metal[site][snk_B]-2*R_lead[site])/2;
				R1[site] = R_bond[site] + R_lead[site];
				R2[site] = R_metal[site][snk_B]+ R_bond[site] + R_lead[site];
				R3[site] = results[site].value/(Irdson/2) - R1[site];
				vds[site][vbb_level][snk_B]	= results2[site].value;
				rdson[site][vbb_level][snk_B]	= R3[site] + (R1[site] * R2[site] / (R1[site]+R2[site]));			//Rmeas-R1 + R1||R2

				//////////due to HW modification requiring shorting of pins 12 & 13
				////////if ( package == ET_32 && temperature == HOT_125)
				////////	rdson[site][vbb_level][snk_B]	-= 100; 
				////////else if ( package == ET_32 && temperature == ROOM)
				////////	rdson[site][vbb_level][snk_B]	-= 85; 

				if ( package == ET_32)		//Coach
					{
						rdson[site][vbb_level][snk_B] = rdson[site][vbb_level][snk_B]-rdson_sinkB_offset[temperature-1][site];
					}
				rdson_global[site][vbb_level][snk_B] = rdson[site][vbb_level][snk_B];

		}

		if (which_plots[RdsOn_Plots])
		{
			dsp_dsptohost( RDSON_SPU_CAPT,	RDSON_SPU_CAPT,	1, RDSON_PTS );
			//dsp_dsptohost( RDSON_CAPT,		RDSON_CAPT,		1, RDSON_PTS );

			namearray(RDSON_SRC_AWG, NAMEARRAY_SP100_AWG, GP_OUT2_SPU, 1 );

			plotoverlaytitles( "RdsOn Sink2 Vbb 4V", "Time" );
			
			plotoverlay( RDSON_SRC_AWG, ADD_OVERLAY );
			plotoverlay( RDSON_SPU_CAPT, ADD_OVERLAY );
			plotoverlay( RDSON_CAPT, SHOW_OVERLAY );
		}

		apu12set( GP_VCP_APU, APU12_OFF, vbb+7.5, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );
		lwait ( 2 MSEC );
		sp100set( GP_OUT_SPU, SP_OFF, 0.0, SP_10V, SP_2A );
		sp100set( GP_OUT2_SPU, SP_OFF, 0.0, SP_10V, SP_2A );
		apu12setcapload( GP_VBB_APU, APU12_FV, 0, APU12_30V, APU12_100MA, 4, APU12_PIN_TO_VI );
		lwait ( 1 MSEC );

		mbits.set ( OUTB_SPU_o,
					OUTB2_SPU_o,
					OUTB_QMS_o,
					OUTB2_QMS_o);

		///////////////////////
		//OutC Sink
		///////////////////////

		if(characterization || cnt_vbb_lvls > 0 || (limits == FT_LIMITS && temperature == ROOM))
		{
			mbits.set (
						LSS1_BUS_o,
						LSS2_BUS_c,
						OUTC_SPU_c,
						OUTC2_SPU_c,
						OUTC_QMS_c,
						OUTC2_QMS_c);
			lwait ( 2 MSEC );

			apu12setcapload( GP_VBB_APU, APU12_FV, 5.5, APU12_30V, APU12_100MA, 4, APU12_PIN_TO_VI );
			lwait ( 1 MSEC );
			apu12set( GP_VCP_APU, APU12_FV, 13, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );
			lwait ( 1 MSEC );

			////if ( GetUserSwitch( GP1 ) )		//if trim is enabled
			////{
			////	FOR_EACH_SITE( site )				
			////		payload[site] = eeprom_data[site].VBG_trim | eeprom_data[site].PLL_trim | eeprom_data[site].Ibias_trim;
			////	serial_write( SHADOW_ANALOG_TRIM, payload, 2 );
			////}
			FOR_EACH_SITE( site )
				payload[site] = TEST_CNTRL_UNLOCK_CODE;
			serial_write( TEST_CNTRL_UNLOCK, payload, 2 );

			FOR_EACH_SITE( site )
				payload[site] = TESTMODE_ENABLE ;			
			serial_write( TEST_CNTRL_1, payload, 2 );

			FOR_EACH_SITE( site )
				payload[site] = TC2_DRV_OUT_CNTRL | TC2_LS_OUTC ;			
			serial_write( TEST_CNTRL_2, payload, 2 );

			apu12setcapload( GP_VBB_APU, APU12_FV, vbb, APU12_30V, APU12_100MA, 4, APU12_PIN_TO_VI );
			lwait ( 1 MSEC );
			apu12set( GP_VCP_APU, APU12_FV, vbb+7.5, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );
			lwait ( 1 MSEC );

			if (limits == FT_LIMITS && temperature == ROOM)
				sp100awgselect( GP_OUT_SPU, RDSON_SNK_AWG_100mA ); //Room FT Only ZB
			else
				sp100awgselect( GP_OUT_SPU, RDSON_SNK_AWG );
			//sp100awgselect( GP_OUT_SPU, RDSON_SNK_AWG );
			sp100set( GP_OUT_SPU, SP_FIAWG, 0.0, SP_10V, SP_2A );	
			sp100adcmode(GP_OUT_SPU, SP_MV_10X, SP_MI_1X, 1 );
			dspmode( GP_OUT_SPU, DSP_SP100, SP100_ON );

			mclkchannel( MCLK_CH0, "GROUP%d", GP_OUT_SPU);
			mclkstart( MCLK_SGL, RDSON_SEQ );
			mclkstop();

			//namearray("RDSON_SPU_I", NAMEARRAY_SP100_IADC_DSP, GP_OUT2_SPU, 1 );	
			namearray(RDSON_SPU_CAPT, NAMEARRAY_SP100_VADC_DSP, GP_OUT_SPU, 1 );			
			//namearray(RDSON_CAPT , NAMEARRAY_QMS_DSP, GP_QMS2, 1 );
			dspaverage( RDSON_SPU_CAPT, 35, 40 );	//  vds @1.6A
			groupgetresults( results, NUM_SITES );
			msScaleDataAll( 1E3, results, NUM_SITES );		// mOhm src

			mclkchannel( MCLK_CHLOFF, "GROUP%d", GP_OUT_SPU );

			if (limits == FT_LIMITS && temperature == ROOM)
				sp100awgselect( GP_OUT2_SPU, RDSON_SNK_AWG_100mA ); //Room FT Only ZB
			else
				sp100awgselect( GP_OUT2_SPU, RDSON_SNK_AWG );
			//sp100awgselect( GP_OUT2_SPU, RDSON_SNK_AWG );
			sp100set( GP_OUT2_SPU, SP_FIAWG, 0.0, SP_10V, SP_2A );	
			sp100adcmode(GP_OUT2_SPU, SP_MV_10X, SP_MI_1X, 1 );
			dspmode( GP_OUT2_SPU, DSP_SP100, SP100_ON );

			mclkchannel( MCLK_CH0, "GROUP%d", GP_OUT2_SPU );
			mbits.set(	
						LSS1_BUS_c,
						LSS2_BUS_o
						);
			lwait(2 MSEC);

			mclkstart( MCLK_SGL, RDSON_SEQ );
			mclkstop();

			//namearray("RDSON_SPU_I", NAMEARRAY_SP100_IADC_DSP, GP_OUT2_SPU, 1 );	
			namearray(RDSON_SPU_CAPT, NAMEARRAY_SP100_VADC_DSP, GP_OUT2_SPU, 1 );			
			//namearray(RDSON_CAPT , NAMEARRAY_QMS_DSP, GP_QMS2, 1 );
			dspaverage( RDSON_SPU_CAPT, 35, 40 );	//  vds @1.6A
			groupgetresults( results2, NUM_SITES );
			msScaleDataAll( 1E3, results2, NUM_SITES );		// mOhm src

			mclkchannel( MCLK_CHLOFF, "GROUP%d, GROUP%d", GP_OUT_SPU, GP_OUT2_SPU );


			FOR_EACH_SITE( site )
			{

				R_metal[site][snk_C]	= (results[site].value - results2[site].value)/(Irdson/2);
				R_bond[site] = (LSS_resistance[site].value - R_metal[site][snk_C]-2*R_lead[site])/2;
				R1[site] = R_bond[site] + R_lead[site];
				R2[site] = R_metal[site][snk_C]+ R_bond[site] + R_lead[site];
				R3[site] = results2[site].value/(Irdson/2) - R1[site];
				vds[site][vbb_level][snk_C]	= results2[site].value;
				rdson[site][vbb_level][snk_C]	= R3[site] + (R1[site] * R2[site] / (R1[site]+R2[site]));			//Rmeas-R1 + R1||R2
				rdson_global[site][vbb_level][snk_C] = rdson[site][vbb_level][snk_C];

			}

			if (which_plots[RdsOn_Plots])
			{
				dsp_dsptohost( RDSON_SPU_CAPT,	RDSON_SPU_CAPT,	1, RDSON_PTS );
				//dsp_dsptohost( RDSON_CAPT,		RDSON_CAPT,		1, RDSON_PTS );

				namearray(RDSON_SRC_AWG, NAMEARRAY_SP100_AWG, GP_OUT2_SPU, 1 );

				plotoverlaytitles( "RdsOn Sink2 Vbb 4V", "Time" );
				
				plotoverlay( RDSON_SRC_AWG, ADD_OVERLAY );
				plotoverlay( RDSON_SPU_CAPT, ADD_OVERLAY );
				plotoverlay( RDSON_CAPT, SHOW_OVERLAY );
			}

			apu12set( GP_VCP_APU, APU12_OFF, vbb+7.5, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );
			lwait ( 2 MSEC );
			sp100set( GP_OUT_SPU, SP_OFF, 0.0, SP_10V, SP_2A );
			sp100set( GP_OUT2_SPU, SP_OFF, 0.0, SP_10V, SP_2A );
			apu12setcapload( GP_VBB_APU, APU12_FV, 0, APU12_30V, APU12_100MA, 4, APU12_PIN_TO_VI );
			lwait ( 1 MSEC );
		}

		mbits.set ( 
					OUTC_SPU_o,
					OUTC2_SPU_o,
					OUTC_QMS_o,
					OUTC2_QMS_o,

					LSS1_SPU_LO_o,
					LSS2_SPU_LO_o,
					LSS1_QMS_LO_o,
					LSS2_QMS_LO_o,
					_SPUA_GND_c
				);
		lwait ( 2 MSEC );

	}



	if(limits == FT_LIMITS && temperature == ROOM)
	{
		DSIndex+=6;
		SetSubTestNumber( SubTestNmbr[DSIndex] );
	}

	FOR_EACH_SITE( site )
	{
		if(characterization || (limits == FT_LIMITS && temperature == ROOM)) //Room testing skip over 1.5A datalogs to the 100mA 
		{
			for ( i = 0; i < NUM_OUTPUTS*2; i++ )
				msLogResult( site, DSIndex+i,	rdson[site][0][i] );
		}
		else
		{
			for ( i = 0; i < NUM_OUTPUTS*2; i++ )
			{
				if(i==0 || i==4)			//measure only OUTA source and OUTB sink at 5.5V
					msLogResult( site, DSIndex+i,	rdson[site][0][i] );
			}
		}
	}
	if fastBin()	return( msSiteStat( MS_ALL ) );

	if(limits == FT_LIMITS && temperature == ROOM)
	{
		DSIndex-=6;
		SetSubTestNumber( SubTestNmbr[DSIndex] );
	}

	DSIndex += (NUM_OUTPUTS*2)*2;			//index over 1.5A and 100mA datalog sets (6 Each)
	SetSubTestNumber( SubTestNmbr[DSIndex] );

	
	//90	7	CAS_Rdson_Sum_SrcA_SnkB_Vbb4V
	//90	8	CAS_Rdson_Sum_SrcA_SnkC_Vbb4V
	//90	9	CAS_Rdson_Sum_SrcB_SnkA_Vbb4V
	//90	10	CAS_Rdson_Sum_SrcB_SnkC_Vbb4V
	//90	11	CAS_Rdson_Sum_SrcC_SnkA_Vbb4V
	//90	12	CAS_Rdson_Sum_SrcC_SnkB_Vbb4V

	FOR_EACH_SITE( site )
	{
		//msLogResult( site, DSIndex,		rdson[site][vbb_min][src_A] + rdson[site][vbb_min][snk_B] );
		msLogResult( site, DSIndex,	rdson[site][vbb_min][src_A] + rdson[site][vbb_min][snk_B] );
		//msLogResult( site, DSIndex+2,	rdson[site][vbb_min][src_A] + rdson[site][vbb_min][snk_C] );
		if(characterization)
		{
			msLogResult( site, DSIndex+1,	rdson[site][vbb_min][src_A] + rdson[site][vbb_min][snk_C] );
		//msLogResult( site, DSIndex+4,	rdson[site][vbb_min][src_B] + rdson[site][vbb_min][snk_A] );
			msLogResult( site, DSIndex+2,	rdson[site][vbb_min][src_B] + rdson[site][vbb_min][snk_A] );
		//msLogResult( site, DSIndex+6,	rdson[site][vbb_min][src_B] + rdson[site][vbb_min][snk_C] );
			msLogResult( site, DSIndex+3,	rdson[site][vbb_min][src_B] + rdson[site][vbb_min][snk_C] );
		//msLogResult( site, DSIndex+8,	rdson[site][vbb_min][src_C] + rdson[site][vbb_min][snk_A] );
			msLogResult( site, DSIndex+4,	rdson[site][vbb_min][src_C] + rdson[site][vbb_min][snk_A] );
		//msLogResult( site, DSIndex+10,	rdson[site][vbb_min][src_C] + rdson[site][vbb_min][snk_B] );
			msLogResult( site, DSIndex+5,	rdson[site][vbb_min][src_C] + rdson[site][vbb_min][snk_B] );
		}
	}
	DSIndex+=NUM_OUTPUTS*2;
	SetSubTestNumber( SubTestNmbr[DSIndex] );
	if fastBin()	return( msSiteStat( MS_ALL ) );

	DSIndex += NUM_OUTPUTS;
	SetSubTestNumber( SubTestNmbr[DSIndex] );

	if(limits == FT_LIMITS && temperature == ROOM) //Room testing skip over 1.5A datalogs to the 100mA 
	{
		DSIndex += 6;
		SetSubTestNumber( SubTestNmbr[DSIndex] );
	}

	FOR_EACH_SITE( site )
	{
		for ( i = 0; i < NUM_OUTPUTS*2; i++ )
			msLogResult( site, DSIndex+i,	rdson[site][vbb_nom][i] );
	}
	if fastBin()	return( msSiteStat( MS_ALL ) );

	if(!(limits == FT_LIMITS && temperature == ROOM)) //non Room testing skip over 100mA datalogs
	{
		DSIndex += 6;
		SetSubTestNumber( SubTestNmbr[DSIndex] );
	}

	DSIndex += NUM_OUTPUTS*2;
	SetSubTestNumber( SubTestNmbr[DSIndex] );

	FOR_EACH_SITE( site )
	{
		//msLogResult( site, DSIndex,		rdson[site][vbb_nom][src_A] + rdson[site][vbb_nom][snk_B] );
		msLogResult( site, DSIndex,	rdson[site][vbb_nom][src_A] + rdson[site][vbb_nom][snk_B] );
		//msLogResult( site, DSIndex+2,	rdson[site][vbb_nom][src_A] + rdson[site][vbb_nom][snk_C] );
		msLogResult( site, DSIndex+1,	rdson[site][vbb_nom][src_A] + rdson[site][vbb_nom][snk_C] );
		//msLogResult( site, DSIndex+4,	rdson[site][vbb_nom][src_B] + rdson[site][vbb_nom][snk_A] );
		msLogResult( site, DSIndex+2,	rdson[site][vbb_nom][src_B] + rdson[site][vbb_nom][snk_A] );
		//msLogResult( site, DSIndex+6,	rdson[site][vbb_nom][src_B] + rdson[site][vbb_nom][snk_C] );
		msLogResult( site, DSIndex+3,	rdson[site][vbb_nom][src_B] + rdson[site][vbb_nom][snk_C] );
		//msLogResult( site, DSIndex+8,	rdson[site][vbb_nom][src_C] + rdson[site][vbb_nom][snk_A] );
		msLogResult( site, DSIndex+4,	rdson[site][vbb_nom][src_C] + rdson[site][vbb_nom][snk_A] );
		//msLogResult( site, DSIndex+10,	rdson[site][vbb_nom][src_C] + rdson[site][vbb_nom][snk_B] );
		msLogResult( site, DSIndex+5,	rdson[site][vbb_nom][src_C] + rdson[site][vbb_nom][snk_B] );
	}
	DSIndex+=NUM_OUTPUTS*2;
	SetSubTestNumber( SubTestNmbr[DSIndex] );
	if fastBin()	return( msSiteStat( MS_ALL ) );


	DSIndex += NUM_OUTPUTS;
	SetSubTestNumber( SubTestNmbr[DSIndex] );


	///////////
	// CLEAN UP
	///////////
	alarmset( ALARM_OVERRANGE, ON );

	mclkmode(MCLK_CH0,MCLK_CLOCK,200,0); //clock to 100khz

	sp100adcmode(GP_OUT_SPU, SP_MV_OFF, SP_MI_OFF, 1 );
	sp100adcmode(GP_OUT2_SPU, SP_MV_OFF, SP_MI_OFF, 1 );
	dspmode( GP_OUT_SPU, DSP_SP100, SP100_OFF );
	dspmode( GP_OUT2_SPU, DSP_SP100, SP100_OFF );	

	apu12setcapload( GP_VBB_APU, APU12_OFF, 0, APU12_30V, APU12_100MA, 4, APU12_PIN_TO_VI );
	
	mclkchannel( MCLK_CHLOFF, "GROUP%d, GROUP%d, GROUP%d", GP_OUT_SPU, GP_OUT2_SPU, GP_QMS );

	qmsset(GP_QMS, QMS_OFF, QMS_100KHZ );
	qmsadcmode(GP_QMS, QMS_ADC_OFF );

	qmsset(GP_QMS2, QMS_OFF, QMS_100KHZ );
	qmsadcmode(GP_QMS2, QMS_ADC_OFF );

	mbits.set ( VBB1_APU_o,
				
				//VREF_PIN22_APU_o,
		
				PWM_DCHAN_o,
				FG_DCHAN_o,

				OUTC_SPU_o,
				OUTC2_SPU_o,
				OUTC_QMS_o,
				OUTC2_QMS_o,

				OUTA_SPU_o,
				OUTA2_SPU_o,
				OUTA_QMS_o,
				OUTA2_QMS_o,

				OUTB_QMS_o,
				OUTB2_QMS_o,

				LSS1_SPU_LO_o,
				LSS2_SPU_LO_o,
				VBB2_SPU_LO_o,
				LSS1_QMS_LO_o,
				LSS2_QMS_LO_o,

				_SPUA_GND_o,		
				_SPUB_GND_o,	
				_QMSA_GND_o,		//dis qms low side from ground
				_QMSB_GND_o,		//dis qms low side from ground
				VBB1_QMS_LO_o,	//reference qms to vbb
				VBB2_QMS_LO_o,	//reference qms to vbb

				VCP_APU_o,
				BUS1A_o,		
				BUS2A_o,
				BUS1B_o,		
				BUS2B_o,
				BUS1A_GND_o,		
				BUS2A_GND_o,
				BUS1B_GND_o,
				BUS2B_GND_o,
				LSS1_BUS_o,
				LSS2_BUS_o

				);
	cbitopen ( VBB1_TO_VBB2, LSS1_TO_LOPIN0, LSS2_TO_LOPIN5, OUTA_TO_PIN16, OUTB_TO_PIN23, OUTC_TO_PIN26 );
	lwait ( 2 MSEC );

	rdson_test_time = ltime(0);

    return( msSiteStat( MS_ALL ) ); // Return w/status	
} // END_ETS_PRGFLOW_FUNC











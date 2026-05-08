#include	"includes.h"

// Test Function: VDS_Monitor
ETS_PRGFLOW_FUNC VDS_Monitor( int DSIndex, LPCTSTR TestLabel )
{
	mark(0);

	if (location == PROBETEST && probepass == POSTBAKE) 
	    return( msSiteStat( MS_ALL ) ); // Return w/status

     //////////////////////////////////////
    // Update test numbering information
    SetTestNumber( TestNmbr[DSIndex] );
    SetSubTestNumber( SubTestNmbr[DSIndex] );

	if (location == PROBETEST)
		return( msSiteStat( MS_ALL ) ); // Return w/status

	int	site, bit, /*vbb_level,	*/valid_index[NUM_SITES] = {1,1,1,1}, best_gain_code[NUM_SITES] = {12,12,12,12};


	double		sim_OCP_HS[NUM_SITES][32],						// holds Ibias for each bit sim combo
				sim_OCP_LS[NUM_SITES][32],						// holds Ibias for each bit sim combo
				OCP_HS_target = 1050,
				//OCP_LS_target = 1200,
				OCP_LS_target = 1250,//JMV- from 1200 to 1250 to improve CPK at Cold
				Iocp[NUM_OUTPUTS],
				hs_lsb[NUM_SITES],
				ls_lsb[NUM_SITES],
				trim_error[NUM_SITES] = {999,999,999,999},
				sim_error[NUM_SITES],
				calc_value[NUM_SITES][16],
				vbb;

		
		int		src_A = 0,
				src_B = 1,
				src_C = 2,
				snk_A = 3,
				snk_B = 4,
				snk_C = 5,		
				calc_cnt,
				trim_code[NUM_SITES];

	//RESULTS_STR	results[NUM_SITES];


	ULONG best_offset_code[NUM_SITES] = {0,0,0,0};

	ACCUMULATOR_STR	Accum[NUM_SITES];

	RESULTS_STR	resultsA[NUM_SITES],
				resultsA_2[NUM_SITES],
				resultsA_minVBB[NUM_SITES],
				resultsA_maxVBB[NUM_SITES],
				resultsA_minVBB_2[NUM_SITES],
				resultsA_maxVBB_2[NUM_SITES],
				resultsB[NUM_SITES],
				resultsB_2[NUM_SITES],
				resultsC[NUM_SITES],
				resultsC_2[NUM_SITES],
				LSS_Comp_resultsA[NUM_SITES],
				LSS_Comp_resultsB[NUM_SITES],
				LSS_Comp_resultsC[NUM_SITES],
				
				gatescreen_preI_OutA_HS[NUM_SITES],
				gatescreen_preI_OutB_HS[NUM_SITES],
				gatescreen_preI_OutC_HS[NUM_SITES],


				gatescreen_preSHOVEI_OutA_HS[NUM_SITES],
				gatescreen_preSHOVEI_OutB_HS[NUM_SITES],
				gatescreen_preSHOVEI_OutC_HS[NUM_SITES],

				gatescreen_SHOVEI_OutA_HS[NUM_SITES],
				gatescreen_SHOVEI_OutB_HS[NUM_SITES],
				gatescreen_SHOVEI_OutC_HS[NUM_SITES],

				gatescreen_postSHOVEI_OutA_HS[NUM_SITES],
				gatescreen_postSHOVEI_OutB_HS[NUM_SITES],
				gatescreen_postSHOVEI_OutC_HS[NUM_SITES],

				gatescreen_postI_OutA_HS[NUM_SITES],
				gatescreen_postI_OutB_HS[NUM_SITES],
				gatescreen_postI_OutC_HS[NUM_SITES],

				gatescreen_deltaI_OutA_HS[NUM_SITES],
				gatescreen_deltaI_OutB_HS[NUM_SITES],
				gatescreen_deltaI_OutC_HS[NUM_SITES],

				gatescreen_preI_LS[NUM_SITES],
				gatescreen_preSHOVEI_LS[NUM_SITES],
				gatescreen_SHOVEI_LS[NUM_SITES],
				gatescreen_postSHOVEI_LS[NUM_SITES],
				gatescreen_postI_LS[NUM_SITES],
				gatescreen_deltaI_LS[NUM_SITES];
				//vocl_results[NUM_SITES];



	//qmsset(GP_FF1_QMS, QMS_OFF, QMS_100KHZ );
	//qmsadcmode(GP_FF1_QMS, QMS_ADC_OFF );


	qmsset(GP_FF1_QMS, QMS_5V, QMS_400KHZ );//Fix Eagle shell 2016
	qmsadcmode(GP_FF1_QMS, QMS_ADC12 );


	mbits.set ( 

				VBB2_SPU_c,
				VCP_SPU_c,

				VBB2_SPU_LO_c,
				_SPUB_GND_c,

				PULLUP_APU_c,

				OUTA_APU_c,
				OUTB_APU_c,
				OUTC_APU_c,
				PWM_DCHAN_c,		
				FG_DCHAN_c,
				FF1_QMS_c
				);
	cbitclose( FF1_TO_PULLUP );
	//cbitclose( TEST_TO_NC_OR_PU_K7 );
	lwait ( 2 MSEC );		


	////////
	//OCP
	////////

	//vbb
	vbb = VBB_NOM;
	sp100setcapload( GP_VBB2_SPU, SP_FV, vbb, SP_100V, SP_100MA, 1 );
	
	//vcp
	sp100setcapload( GP_VCP_SPU, SP_FV, 6.0, SP_10V, SP_20MA, 1 );

	apu12set( GP_PU_APU, APU12_FV, 2.5, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	//mclkmode(MCLK_CH0,MCLK_CLOCK,400,0); //clock to 50khz

	FOR_EACH_SITE( site )
		payload[site] = TEST_CNTRL_UNLOCK_CODE;
	serial_write( TEST_CNTRL_UNLOCK, payload, 2 );

	FOR_EACH_SITE( site )
		payload[site] = TESTMODE_ENABLE;
	serial_write( TEST_CNTRL_1, payload, 2 );

	if (limits == FT_LIMITS && temperature == HOT_125)
	{
		sp100mi( GP_VCP_SPU, SP_MV_1X, SP_MI_10X, 21, 10.0 );
		groupgetresults( gatescreen_preI_OutA_HS, NUM_SITES );

		//perform HS gatescreen 
		apu12set( GP_OUT_APU, APU12_FV, vbb, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );	

		FOR_EACH_SITE( site )
			payload[site] = TC2_DRV_OUT_CNTRL | TC2_HS_OUTA | TC2_HS_OUTB | TC2_HS_OUTC ;			
		serial_write( TEST_CNTRL_2, payload, 2 );

		lwait(10 MSEC);

		sp100mi( GP_VCP_SPU, SP_MV_1X, SP_MI_10X, 81, 10.0 );
		groupgetresults( gatescreen_preSHOVEI_OutA_HS, NUM_SITES );

		//elevate gate voltage
		sp100setcapload( GP_VCP_SPU, SP_FV, 8.0, SP_10V, SP_20MA, 1 );
		lwait(50 MSEC);

		sp100mi( GP_VCP_SPU, SP_MV_1X, SP_MI_10X, 21, 10.0 );
		groupgetresults( gatescreen_SHOVEI_OutA_HS, NUM_SITES );
		lwait(10 MSEC);

		//post measurement
		sp100setcapload( GP_VCP_SPU, SP_FV, 6.0, SP_10V, SP_20MA, 1 );
		lwait(10 MSEC);

		sp100mi( GP_VCP_SPU, SP_MV_1X, SP_MI_10X, 81, 10.0 );
		groupgetresults( gatescreen_postSHOVEI_OutA_HS, NUM_SITES );

		FOR_EACH_SITE( site )
			payload[site] = 0;			
		serial_write( TEST_CNTRL_2, payload, 2 );

		lwait(10 MSEC);

		sp100mi( GP_VCP_SPU, SP_MV_1X, SP_MI_10X, 21, 10.0 );
		groupgetresults( gatescreen_postI_OutA_HS, NUM_SITES );

		groupgetresults( gatescreen_deltaI_OutA_HS, NUM_SITES );

		FOR_EACH_SITE( site )
		{
			//gatescreen_deltaI_OutA_HS[site].value = gatescreen_postI_OutA_HS[site].value-gatescreen_preI_OutA_HS[site].value;
			gatescreen_deltaI_OutA_HS[site].value = gatescreen_postSHOVEI_OutA_HS[site].value-gatescreen_preSHOVEI_OutA_HS[site].value;//CHANGES FROM J.DEAR
			//gatescreen_deltaI_OutB_HS[site].value = gatescreen_postI_OutB_HS[site].value-gatescreen_preI_OutB_HS[site].value;
			//gatescreen_deltaI_OutC_HS[site].value = gatescreen_postI_OutC_HS[site].value-gatescreen_preI_OutC_HS[site].value;
		}
		apu12set( GP_OUT_APU, APU12_OFF, vbb, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );	 //CHANGES FROM J. DEAR

/*		mbits.set ( 
					LSS1_MPU_c
					);*/
		mbits.set ( 
					OUTA_APU_o,
					OUTB_APU_o,
					OUTC_APU_o,
					LSS1_MPU_c,
					OUTA_BUS_c,
					OUTB_BUS_c,
					OUTC_BUS_c,
					BUSA_c,
					BUSB_c,
					BUS1A_GND_o,		
					BUS2A_GND_o,
					BUS1B_GND_o,
					BUS2B_GND_o,
					LSS1_BUS_c
					);
		cbitclose( LSS1_TO_LOPIN0 );
		lwait ( 3 MSEC );		

		mpuset( GP_LSS_MPU, MPU_FV_LO_CHAN, MPU_10V_4MA, 0, 0.003, -0.003 );
		sp100setcapload( GP_VCP_SPU, SP_FV, 7.0, SP_10V, SP_20MA, 1 );

		//perform LS gatescreen 
/*		FOR_EACH_SITE( site )
			payload[site] = TC2_DRV_OUT_CNTRL ;			
		serial_write( TEST_CNTRL_2, payload, 2 );

		FOR_EACH_SITE( site )
			payload[site] = 0x0100;
		serial_write( TEST_SIG_SEL_3, payload, 2 );//CHANGES FROM J. DEAR
*/
		FOR_EACH_SITE( site )								
			payload[site] = 0x0;	//disable the charge pump
		serial_write( 0xA5, payload, 2 );
/*		lwait(3 MSEC);

		apu12set( GP_OUT_APU, APU12_FV, 0, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );	

		FOR_EACH_SITE( site )
			payload[site] = 0;			
		serial_write( TEST_CNTRL_2, payload, 2 );//CHANGES FROM J. DEAR
*/
		lwait(10 MSEC);

		mpumi(GP_LSS_MPU, 100, 13);
		groupgetresults( gatescreen_preI_LS, NUM_SITES );

		//enable gatescreen
		FOR_EACH_SITE( site )
			payload[site] = TC2_DRV_OUT_CNTRL | TC2_LS_OUTA | TC2_LS_OUTB | TC2_LS_OUTC ;			
		serial_write( TEST_CNTRL_2, payload, 2 );

		FOR_EACH_SITE( site )
		//	payload[site] = EE_TM_VREF_OUT_IREAD;	
			payload[site] = EE_TM_VREF_OUT_IREAD;	//CHANGES FROM J. DEAR
		serial_write( TEST_SIG_SEL_3, payload, 2 );

		lwait(5 MSEC);

		mpumi(GP_LSS_MPU, 100, 13);
		groupgetresults( gatescreen_preSHOVEI_LS, NUM_SITES );

		FOR_EACH_SITE( site )
			payload[site] = SHOVE_VREG7;			
		serial_write( TEST_SIG_SEL_3, payload, 2 );

		lwait(50 MSEC);

		mpumi(GP_LSS_MPU, 100, 13);
		groupgetresults( gatescreen_SHOVEI_LS, NUM_SITES );

		FOR_EACH_SITE( site )
		//	payload[site] = EE_TM_VREF_OUT_IREAD;	
			payload[site] = EE_TM_VREF_OUT_IREAD;	//CHANGES FROM J. DEAR		
		serial_write( TEST_SIG_SEL_3, payload, 2 );

		lwait(10 MSEC);
		mpumi(GP_LSS_MPU, 100, 13);
		groupgetresults( gatescreen_postSHOVEI_LS, NUM_SITES );

		FOR_EACH_SITE( site )
			payload[site] =  0;		//CHANGES FROM J. DEAR	
//		serial_write( TEST_SIG_SEL_3, payload, 2 ); //CHANGES FROM J. DEAR
		serial_write( TEST_CNTRL_2, payload, 2 );

		FOR_EACH_SITE( site )
			payload[site] = 0;			
//		serial_write( TEST_CNTRL_2, payload, 2 );
		serial_write( TEST_SIG_SEL_3, payload, 2 ); //CHANGES FROM J. DEAR

		lwait(10 MSEC);

		//post measurement
		mpumi(GP_LSS_MPU, 100, 13);
		groupgetresults( gatescreen_postI_LS, NUM_SITES );
		groupgetresults( gatescreen_deltaI_LS, NUM_SITES );

		FOR_EACH_SITE( site )
			gatescreen_deltaI_LS[site].value = gatescreen_postSHOVEI_LS[site].value-gatescreen_preSHOVEI_LS[site].value;

		//convert to uA
		msScaleDataAll ( 1E3, gatescreen_preI_OutA_HS, NUM_SITES );
		msScaleDataAll ( 1E3, gatescreen_preSHOVEI_OutA_HS, NUM_SITES );
		msScaleDataAll ( 1E3, gatescreen_SHOVEI_OutA_HS, NUM_SITES );
		msScaleDataAll ( 1E3, gatescreen_postSHOVEI_OutA_HS, NUM_SITES );
		msScaleDataAll ( 1E3, gatescreen_postI_OutA_HS, NUM_SITES );
		msScaleDataAll ( 1E3, gatescreen_deltaI_OutA_HS, NUM_SITES );

		msScaleDataAll ( 1E6, gatescreen_preI_LS, NUM_SITES );
		msScaleDataAll ( 1E6, gatescreen_preSHOVEI_LS, NUM_SITES );
		msScaleDataAll ( 1E6, gatescreen_SHOVEI_LS, NUM_SITES );
		msScaleDataAll ( 1E6, gatescreen_postSHOVEI_LS, NUM_SITES );
		msScaleDataAll ( 1E6, gatescreen_postI_LS, NUM_SITES );
		msScaleDataAll ( 1E6, gatescreen_deltaI_LS, NUM_SITES );


		msLogResultAll( DSIndex++, gatescreen_preI_OutA_HS );
		msLogResultAll( DSIndex++, gatescreen_preSHOVEI_OutA_HS );
		msLogResultAll( DSIndex++, gatescreen_SHOVEI_OutA_HS );
		msLogResultAll( DSIndex++, gatescreen_postSHOVEI_OutA_HS );
		msLogResultAll( DSIndex++, gatescreen_postI_OutA_HS );
		msLogResultAll( DSIndex++, gatescreen_deltaI_OutA_HS );

		msLogResultAll( DSIndex++, gatescreen_preI_LS );
		msLogResultAll( DSIndex++, gatescreen_preSHOVEI_LS );
		msLogResultAll( DSIndex++, gatescreen_SHOVEI_LS );
		msLogResultAll( DSIndex++, gatescreen_postSHOVEI_LS );
		msLogResultAll( DSIndex++, gatescreen_postI_LS );
		msLogResultAll( DSIndex++, gatescreen_deltaI_LS );
		if fastBin() return FAILURE;

		mpuset( GP_LSS_MPU, MPU_OFF, MPU_10V_400UA, 0, 0.0003, -0.0003 );
//		apu12set( GP_OUT_APU, APU12_OFF, 0, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );	//CHANGES FROM J. DEAR
		lwait(5 MSEC);

/*		mbits.set ( 
					LSS1_MPU_o
					);*/
		mbits.set ( 
					OUTA_APU_c,
					OUTB_APU_c,
					OUTC_APU_c,
					LSS1_MPU_o,
					OUTA_BUS_o,
					OUTB_BUS_o,
					OUTC_BUS_o,
					BUSA_o,
					BUSB_o,
					BUS1A_GND_o,		
					BUS2A_GND_o,
					BUS1B_GND_o,
					BUS2B_GND_o,	
					LSS1_BUS_o,
					LO_PIN0_BUS_o
					);//CHANGES FROM J. DEAR
		cbitopen( LSS1_TO_LOPIN0 );
		lwait ( 20 MSEC );	
	}
	else
	{
		DSIndex+=12;
		SetSubTestNumber( SubTestNmbr[DSIndex] );
	}

	alarmset( ALARM_OVERRANGE, OFF );	

	FOR_EACH_SITE( site )
		payload[site] = 0x0100;
	serial_write( 0xAA, payload, 2 );

	FOR_EACH_SITE( site )
		payload[site] = 0x00A9;
	serial_write( 0xAC, payload, 2 );


	if ( GetUserSwitch( GP1 ) || GetUserSwitch( GP4 ))		//if trim is enabled
	{

		if ( GetUserSwitch( GP1 ) )
		{
			FOR_EACH_SITE( site )
				payload[site] = eeprom_data[site].VBG_trim | eeprom_data[site].PLL_trim | eeprom_data[site].Ibias_trim;	//load defaults
			serial_write( SHADOW_ANALOG_TRIM, payload, 2 );
			lwait ( 1 MS );
		}

		////////////////////
		//OUT_A low side OCP
		////////////////////
		apu12set( GP_OUTA_APU, APU12_FVAWG, VDS_LOW_1_Data[0], APU12_10V, APU12_10MA, APU12_PIN_TO_VI );			
		apu12adcmode( GP_OUTA_APU, APU12_MV, 1 );
		apu12awgselect	( GP_OUTA_APU, VDS_LOW_1 );

		for (bit = 0; bit < 16; bit++)
		{	
			if(characterization || (bit==0 || bit==1 || bit==2 || bit==4 || bit==8))
			{
				//mclkchannel( MCLK_CHLOFF, "GROUP%d, GROUP%d", GP_SPU0, GP_FF1_QMS );
				lwait (4 MSEC );		//remove for TTR

				FOR_EACH_SITE( site )
					payload[site] = bit;	//eeprom_data[site].VBG_trim;
				serial_write( SHADOW_ANALOG_TRIM_2, payload, 2 );
				lwait( 1 MSEC );  // was 35, 5

				mclkchannel( MCLK_CH0, "GROUP%d, GROUP%d", GP_FF1_QMS, GP_OUTA_APU );
				lwait( 1 MSEC );

				mclkstart( MCLK_SGL, VDS_LOW_1_SEQ );
				mclkstop();

				namearray( VDS_CAPT , NAMEARRAY_QMS_DSP, GP_FF1_QMS, 1 );
				namearray( VDS_LOW_1 , NAMEARRAY_APU12AWG, GP_OUTA_APU, 1 );
				//blockread( GP_OUTA_APU, VDS_LOW_1_PTS );
				namearray ( VDS_AWG_MV, NAMEARRAY_APU12ADC, GP_OUTA_APU, 1 );

				mclkchannel( MCLK_CHLOFF, "GROUP%d, GROUP%d", GP_FF1_QMS, GP_OUTA_APU );
				lwait( 1 MSEC );

				dspwhereat( VDS_CAPT, VDS_LOW_1_Regions.ptr[0].start+1, VDS_LOW_1_Regions.ptr[0].stop+1, 0.4);
				groupgetresults( resultsA, NUM_SITES );

				FOR_EACH_SITE( site )
				{
					if( resultsA[site].value >0 && resultsA[site].value < (VDS_LOW_1_Regions.ptr[0].stop) )
					{
						Accum[site].start = (int)resultsA[site].value+2;
						Accum[site].stop = (int)resultsA[site].value+2;		
					}
					else
					{
						Accum[site].start = 1;	// set index at a Failure Value
						Accum[site].stop = Accum[site].start;
					}
				}

				groupsetaccumulator	(Accum, NUM_SITES);
				//average				(VDS_AWG_MV, USE_ACCUM, USE_ACCUM);
				average				(VDS_LOW_1, USE_ACCUM, USE_ACCUM);
				groupgetresults		(resultsA, NUM_SITES);
				msScaleDataAll		(1000, resultsA, NUM_SITES);

				if (which_plots[OCL_Plots])
					VDS_RAIDE_plot( VDS_CAPT, VDS_AWG_MV, VDS_LOW_1_PTS, "OUT_A Low Side OCP" );

				FOR_EACH_SITE (site)
					sim_OCP_LS[site][bit] = resultsA[site].value;

				if (bit == 0)
					msLogResultAll		(DSIndex++, resultsA);

			}
			//if fastBin()	return( msSiteStat( MS_ALL ) );

		}


		////////////////////
		//OUT_B low side OCP
		////////////////////
		mclkchannel( MCLK_CHLOFF, "GROUP%d, GROUP%d", GP_FF1_QMS, GP_OUTA_APU );
		lwait( 1 MSEC );


		FOR_EACH_SITE( site )
			payload[site] = 0;	//eeprom_data[site].VBG_trim;
		serial_write( SHADOW_ANALOG_TRIM_2, payload, 2 );

		////////FOR_EACH_SITE( site )
		////////	payload[site] = TC_TM_VDS | TC_TM_DIGMUX | MUX_FAULT_LS_B;
		////////serial_write( TEST_CNTRL_3, payload, 2 );
		FOR_EACH_SITE( site )
			payload[site] = 0x00AA;
		serial_write( 0xAC, payload, 2 );


		apu12adcmode( GP_OUTA_APU, APU12_ADC_OFF, 1 );
		apu12set( GP_OUTA_APU, APU12_OFF, VDS_LOW_1_Data[0], APU12_10V, APU12_10MA, APU12_PIN_TO_VI );			
		
		apu12set( GP_OUTB_APU, APU12_FVAWG, VDS_LOW_1_Data[0], APU12_10V, APU12_10MA, APU12_PIN_TO_VI );			
		apu12adcmode( GP_OUTB_APU, APU12_MV, 1 );
		apu12awgselect	( GP_OUTB_APU, VDS_LOW_1 );

		mclkchannel( MCLK_CH0, "GROUP%d, GROUP%d", GP_FF1_QMS, GP_OUTB_APU );
		lwait( 1 MSEC );

		mclkstart( MCLK_SGL, VDS_LOW_1_SEQ );
		mclkstop();

		namearray( VDS_CAPT , NAMEARRAY_QMS_DSP, GP_FF1_QMS, 1 );
		namearray( VDS_LOW_1 , NAMEARRAY_APU12AWG, GP_OUTB_APU, 1 );
		//blockread( GP_OUTB_APU, VDS_LOW_1_PTS );
		namearray ( VDS_AWG_MV, NAMEARRAY_APU12ADC, GP_OUTB_APU, 1 );

		dspwhereat( VDS_CAPT, VDS_LOW_1_Regions.ptr[0].start+1, VDS_LOW_1_Regions.ptr[0].stop+1, 0.4);
		groupgetresults( resultsB, NUM_SITES );

		FOR_EACH_SITE( site )
		{
			if( resultsB[site].value >0 && resultsB[site].value < (VDS_LOW_1_Regions.ptr[0].stop) )
			{
				Accum[site].start = (int)resultsB[site].value+2;
				Accum[site].stop = (int)resultsB[site].value+2;		
			}
			else
			{
				Accum[site].start = 1;	// set index at a Failure Value
				Accum[site].stop = Accum[site].start;
			}
		}

		groupsetaccumulator	(Accum, NUM_SITES);
		//average				(VDS_AWG_MV, USE_ACCUM, USE_ACCUM);
		average				(VDS_LOW_1, USE_ACCUM, USE_ACCUM);
		groupgetresults		(resultsB, NUM_SITES);
		msScaleDataAll		(1000, resultsB, NUM_SITES);

		if (which_plots[OCL_Plots])
			VDS_RAIDE_plot( VDS_CAPT, VDS_AWG_MV, VDS_LOW_1_PTS, "OUT_B Low Side OCP" );

		msLogResultAll		(DSIndex++, resultsB, NUM_SITES);
		if fastBin()	return( msSiteStat( MS_ALL ) );


		////////////////////
		//OUT_C low side OCP
		////////////////////
		mclkchannel( MCLK_CHLOFF, "GROUP%d, GROUP%d", GP_FF1_QMS, GP_OUTB_APU );
		lwait( 1 MSEC );

		////FOR_EACH_SITE( site )
		////	payload[site] = TC_TM_VDS | TC_TM_DIGMUX | MUX_FAULT_LS_C;
		////serial_write( TEST_CNTRL_3, payload, 2 );

		FOR_EACH_SITE( site )
			payload[site] = 0x00AB;
		serial_write( 0xAC, payload, 2 );

		apu12adcmode( GP_OUTB_APU, APU12_ADC_OFF, 1 );
		apu12set( GP_OUTB_APU, APU12_OFF, VDS_LOW_1_Data[0], APU12_10V, APU12_10MA, APU12_PIN_TO_VI );			
		
		apu12set( GP_OUTC_APU, APU12_FVAWG, VDS_LOW_1_Data[0], APU12_10V, APU12_10MA, APU12_PIN_TO_VI );			
		apu12adcmode( GP_OUTC_APU, APU12_MV, 1 );
		apu12awgselect	( GP_OUTC_APU, VDS_LOW_1 );

		mclkchannel( MCLK_CH0, "GROUP%d, GROUP%d", GP_FF1_QMS, GP_OUTC_APU );
		lwait( 1 MSEC );

		mclkstart( MCLK_SGL, VDS_LOW_1_SEQ );
		mclkstop();

		namearray( VDS_CAPT , NAMEARRAY_QMS_DSP, GP_FF1_QMS, 1 );
		namearray( VDS_LOW_1 , NAMEARRAY_APU12AWG, GP_OUTC_APU, 1 );
		//blockread( GP_OUTC_APU, VDS_LOW_1_PTS );
		namearray ( VDS_AWG_MV, NAMEARRAY_APU12ADC, GP_OUTC_APU, 1 );


		mclkchannel( MCLK_CHLOFF, "GROUP%d, GROUP%d", GP_FF1_QMS, GP_OUTC_APU );
		lwait( 1 MSEC );

		dspwhereat( VDS_CAPT, VDS_LOW_1_Regions.ptr[0].start+1, VDS_LOW_1_Regions.ptr[0].stop+1, 0.4);
		groupgetresults( resultsC, NUM_SITES );

		FOR_EACH_SITE( site )
		{
			if( resultsC[site].value >0 && resultsC[site].value < (VDS_LOW_1_Regions.ptr[0].stop) )
			{
				Accum[site].start = (int)resultsC[site].value+2;
				Accum[site].stop = (int)resultsC[site].value+2;		
			}
			else
			{
				Accum[site].start = 1;	// set index at a Failure Value
				Accum[site].stop = Accum[site].start;
			}
		}

		groupsetaccumulator	(Accum, NUM_SITES);
		//average				(VDS_AWG_MV, USE_ACCUM, USE_ACCUM);
		average				(VDS_LOW_1, USE_ACCUM, USE_ACCUM);
		groupgetresults		(resultsC, NUM_SITES);
		msScaleDataAll		(1000, resultsC, NUM_SITES);

		if (which_plots[OCL_Plots])
			VDS_RAIDE_plot( VDS_CAPT, VDS_AWG_MV, VDS_LOW_1_PTS, "OUT_C Low Side OCP" );

		msLogResultAll		(DSIndex++, resultsC, NUM_SITES);
		if fastBin()	return( msSiteStat( MS_ALL ) );


		//////////////////////////////
		//Translate to Iocp - low side
		//////////////////////////////
		FOR_EACH_SITE(site)
		{
			Iocp[outA] = resultsA[site].value / rdson_global[site][1][snk_A];

			if(location == PACKAGETEST && package == LP_20)
				Iocp[outA] *= 1.05;	//scaling factor based on bench-ATE correlation
			else if(location == PACKAGETEST && package == ET_32)
				Iocp[outA] *= 1.12;	//scaling factor based on bench-ATE correlation

			msLogResult(site, DSIndex, Iocp[outA]);

			Iocp[outB] = resultsB[site].value / rdson_global[site][1][snk_B];

			if(location == PACKAGETEST && package == LP_20)
				Iocp[outB] *= 1.15;	//scaling factor based on bench-ATE correlation
			else if(location == PACKAGETEST && package == ET_32)
				Iocp[outB] *= 1.3;	//scaling factor based on bench-ATE correlation

			msLogResult(site, DSIndex+1, Iocp[outB]);

			Iocp[outC] = resultsC[site].value / rdson_global[site][1][snk_C];

			if(location == PACKAGETEST && package == LP_20)
				Iocp[outC] *= 1.05;	//scaling factor based on bench-ATE correlation
			else if(location == PACKAGETEST && package == ET_32)
				Iocp[outC] *= 1.05;	//scaling factor based on bench-ATE correlation

			msLogResult(site, DSIndex+2, Iocp[outC]);
		}
		DSIndex+=3;
		SetSubTestNumber( SubTestNmbr[DSIndex] );
		if fastBin()	return( msSiteStat( MS_ALL ) );

		FOR_EACH_SITE(site)
		{
			msLogResult	(site, DSIndex, sim_OCP_LS[site][1]);
			msLogResult	(site, DSIndex+1, sim_OCP_LS[site][2]);
			msLogResult	(site, DSIndex+2, sim_OCP_LS[site][4]);
			msLogResult	(site, DSIndex+3, sim_OCP_LS[site][8]);
		}
		DSIndex+=4;
		SetSubTestNumber( SubTestNmbr[DSIndex] );
		if fastBin()	return( msSiteStat( MS_ALL ) );


			
			FOR_EACH_SITE(site)
			{
				trim_error[site] = fabs(sim_OCP_LS[site][0] - OCP_LS_target);			// initialize error
				trim_code[site] = 0;										// initialize trim choice
				//21	8	IBias_Pretrim_Error
				msLogResult(site, DSIndex, trim_error[site] );

				for(calc_cnt = 1; calc_cnt < LS_VDS_SIMS; calc_cnt++)
				{
					if(!characterization)
					{
						switch( calc_cnt )
						{		
							case 1:							  
								calc_value[site][calc_cnt] =  sim_OCP_LS[site][1];							// LSB
								break;
							case 2:							  
								calc_value[site][calc_cnt] =  sim_OCP_LS[site][2];							// 2SB
								break;
							case 3:
								calc_value[site][calc_cnt] =  sim_OCP_LS[site][0] 
															+ sim_OCP_LS[site][2]-sim_OCP_LS[site][0]		// 2SB 
															+ sim_OCP_LS[site][1]-sim_OCP_LS[site][0];		// LSB
								break;
							case 4:							  
								calc_value[site][calc_cnt] =  sim_OCP_LS[site][4];							// 3SB
								break;
							case 5:
								calc_value[site][calc_cnt] =  sim_OCP_LS[site][0] 
															+ sim_OCP_LS[site][4]-sim_OCP_LS[site][0]		// 3SB
															+ sim_OCP_LS[site][1]-sim_OCP_LS[site][0];		// LSB
								break;
							case 6:
								calc_value[site][calc_cnt] =  sim_OCP_LS[site][0] 
															+ sim_OCP_LS[site][4]-sim_OCP_LS[site][0]		// 3SB
															+ sim_OCP_LS[site][2]-sim_OCP_LS[site][0];		// 2SB
								break;
							case 7:
								calc_value[site][calc_cnt] =  sim_OCP_LS[site][0] 
															+ sim_OCP_LS[site][4]-sim_OCP_LS[site][0]		// 3SB 
															+ sim_OCP_LS[site][2]-sim_OCP_LS[site][0]		// 2SB
															+ sim_OCP_LS[site][1]-sim_OCP_LS[site][0];		// LSB
								break;
							case 8:							  // 4SB
								calc_value[site][calc_cnt] =  sim_OCP_LS[site][8];							// 4SB
								break;
							case 9:
								calc_value[site][calc_cnt] =  sim_OCP_LS[site][0] 
															+ sim_OCP_LS[site][8]-sim_OCP_LS[site][0]		// 4SB 
															+ sim_OCP_LS[site][1]-sim_OCP_LS[site][0];		// LSB
								break;
							case 10:
								calc_value[site][calc_cnt] =  sim_OCP_LS[site][0] 
															+ sim_OCP_LS[site][8]-sim_OCP_LS[site][0]		// 4SB
															+ sim_OCP_LS[site][2]-sim_OCP_LS[site][0];		// 2SB
								break;
							case 11:
								calc_value[site][calc_cnt] =  sim_OCP_LS[site][0] 
															+ sim_OCP_LS[site][8]-sim_OCP_LS[site][0]		// 4SB
															+ sim_OCP_LS[site][2]-sim_OCP_LS[site][0]		// 2SB
															+ sim_OCP_LS[site][1]-sim_OCP_LS[site][0];		// 1SB
								break;
							case 12:
								calc_value[site][calc_cnt] =  sim_OCP_LS[site][0] 
															+ sim_OCP_LS[site][8]-sim_OCP_LS[site][0]		// 4SB
															+ sim_OCP_LS[site][4]-sim_OCP_LS[site][0];		// 3SB		 
								break;						 
							case 13:						 
								calc_value[site][calc_cnt] =  sim_OCP_LS[site][0] 
															+ sim_OCP_LS[site][8]-sim_OCP_LS[site][0]		// 4SB
															+ sim_OCP_LS[site][4]-sim_OCP_LS[site][0]		// 3SB
															+ sim_OCP_LS[site][1]-sim_OCP_LS[site][0];		// 1SB			 
								break;						 
							case 14:						 
								calc_value[site][calc_cnt] =  sim_OCP_LS[site][0] 
															+ sim_OCP_LS[site][8]-sim_OCP_LS[site][0]		// 4SB
															+ sim_OCP_LS[site][4]-sim_OCP_LS[site][0]		// 3SB
															+ sim_OCP_LS[site][2]-sim_OCP_LS[site][0];		// 2SB			 
								break;						 
							case 15:						 
								calc_value[site][calc_cnt] =  sim_OCP_LS[site][0] 
															+ sim_OCP_LS[site][8]-sim_OCP_LS[site][0]		// 4SB
															+ sim_OCP_LS[site][4]-sim_OCP_LS[site][0]		// 3SB
															+ sim_OCP_LS[site][2]-sim_OCP_LS[site][0]		// 2SB
															+ sim_OCP_LS[site][1]-sim_OCP_LS[site][0];		// LSB			 
								break;		
						}
					}

					if(characterization)
						calc_value[site][calc_cnt]=sim_OCP_LS[site][calc_cnt];

					sim_error[site] = (calc_value[site][calc_cnt] - OCP_LS_target);										
					msLogResult(site, DSIndex+calc_cnt, sim_error[site] );

					if(fabs(sim_error[site]) < fabs(trim_error[site]) && (calc_cnt < (16)))	// better trim result
					{
						trim_code[site] = calc_cnt;						// update trim choice
						trim_error[site] = fabs(sim_error[site]);				// update error
					}

					if(calc_cnt == 15)
					{
						//trim_code[site] = 15;
						eeprom_data[site].LS_Vds_sensor_code = trim_code[site];

						//Trim_Code
						//msLogResult(site, DSIndex+calc_cnt+1, trim_code[site]);
						msLogResult(site, DSIndex+calc_cnt+1, trim_code[site]);

						eeprom_data[site].LS_Vds_sensor_trim =	(trim_code[site] & AT_LS_VDS_MSB) | 
																(trim_code[site] & AT_LS_VDS_3SB) | 
																(trim_code[site] & AT_LS_VDS_2SB) | 
																(trim_code[site] & AT_LS_VDS_LSB);
					}
					if(fastBin()) return( msSiteStat( MS_ALL ) );

				}// end for(int calc_cnt = 0; calc_cnt < 4; calc_cnt++) 
			}

		DSIndex+=17;
		SetSubTestNumber( SubTestNmbr[DSIndex] );
		if(fastBin()) return( msSiteStat( MS_ALL ) );

		FOR_EACH_SITE( site )
		{
			ls_lsb[site] = sim_OCP_LS[site][1]-sim_OCP_LS[site][0];
			msLogResult( site, DSIndex, ls_lsb[site]);
			msLogResult( site, DSIndex+1, (calc_value[site][7]-calc_value[site][8]));
			//msLogResult( site, DSIndex, 1000*(ls_lsb[site]/rdson_global[site][1][(1+outA)*2+5]));
			msLogResult( site, DSIndex+2, OCP_LS_target);
		}
		DSIndex+=3;
		SetSubTestNumber(SubTestNmbr[DSIndex]);


		FOR_EACH_SITE( site )
			payload[site] = eeprom_data[site].LS_Vds_sensor_trim ;	
		serial_write( SHADOW_ANALOG_TRIM_2, payload, 2 );

	}
	else
	{
		DSIndex+=30;
		SetSubTestNumber( SubTestNmbr[DSIndex] );
	}

	////////////////////
	//OUT_A low side OCP Post trim
	////////////////////

	if(characterization)
	{

		//test at VBB min
		vbb = VBB_MIN;
		sp100setcapload( GP_VBB2_SPU, SP_FV, vbb, SP_100V, SP_100MA, 5 );
		lwait(8 MSEC);

		apu12set( GP_OUTA_APU, APU12_FVAWG, VDS_LOW_1_Data[0], APU12_10V, APU12_10MA, APU12_PIN_TO_VI );			
		apu12adcmode( GP_OUTA_APU, APU12_MV, 1 );
		apu12awgselect	( GP_OUTA_APU, VDS_LOW_1 );

		mclkmode( MCLK_CH0, MCLK_CLOCK, DIVIDER_25KHZ_FROM_20MHZ_MASTER, 0.0 );
		mclkchannel( MCLK_CH0, "GROUP%d, GROUP%d", GP_FF1_QMS, GP_OUTA_APU );
		lwait( 1 MSEC );

		mclkstart( MCLK_SGL, VDS_LOW_1_SEQ );
		mclkstop();

		namearray( VDS_CAPT , NAMEARRAY_QMS_DSP, GP_FF1_QMS, 1 );
		namearray( VDS_LOW_1 , NAMEARRAY_APU12AWG, GP_OUTA_APU, 1 );
		//blockread( GP_OUTA_APU, VDS_LOW_1_PTS );
		namearray ( VDS_AWG_MV, NAMEARRAY_APU12ADC, GP_OUTA_APU, 1 );

		mclkchannel( MCLK_CHLOFF, "GROUP%d, GROUP%d", GP_FF1_QMS, GP_OUTA_APU );

		dspwhereat( VDS_CAPT, VDS_LOW_1_Regions.ptr[0].start+1, VDS_LOW_1_Regions.ptr[0].stop+1, 0.4);
		groupgetresults( resultsA_minVBB, NUM_SITES );

		FOR_EACH_SITE( site )
		{
			if( resultsA_minVBB[site].value >0 && resultsA_minVBB[site].value < (VDS_LOW_1_Regions.ptr[0].stop) )
			{
				Accum[site].start = (int)resultsA_minVBB[site].value+2;
				Accum[site].stop = (int)resultsA_minVBB[site].value+2;		
			}
			else
			{
				Accum[site].start = 1;	// set index at a Failure Value
				Accum[site].stop = Accum[site].start;
			}
		}

		groupsetaccumulator	(Accum, NUM_SITES);
		//average				(VDS_AWG_MV, USE_ACCUM, USE_ACCUM);
		average				(VDS_LOW_1, USE_ACCUM, USE_ACCUM);
		groupgetresults		(resultsA_minVBB, NUM_SITES);
		msScaleDataAll		(1000, resultsA_minVBB, NUM_SITES);

		//test at VBB max
		vbb = VBB_MAX;
		sp100setcapload( GP_VBB2_SPU, SP_FV, vbb, SP_100V, SP_100MA, 5 );
		lwait(8 MSEC);

		apu12set( GP_OUTA_APU, APU12_FVAWG, VDS_LOW_1_Data[0], APU12_10V, APU12_10MA, APU12_PIN_TO_VI );			
		apu12adcmode( GP_OUTA_APU, APU12_MV, 1 );
		apu12awgselect	( GP_OUTA_APU, VDS_LOW_1 );

		mclkchannel( MCLK_CH0, "GROUP%d, GROUP%d", GP_FF1_QMS, GP_OUTA_APU );
		lwait( 1 MSEC );

		mclkstart( MCLK_SGL, VDS_LOW_1_SEQ );
		mclkstop();

		namearray( VDS_CAPT , NAMEARRAY_QMS_DSP, GP_FF1_QMS, 1 );
		namearray( VDS_LOW_1 , NAMEARRAY_APU12AWG, GP_OUTA_APU, 1 );
		//blockread( GP_OUTA_APU, VDS_LOW_1_PTS );
		namearray ( VDS_AWG_MV, NAMEARRAY_APU12ADC, GP_OUTA_APU, 1 );

		mclkchannel( MCLK_CHLOFF, "GROUP%d, GROUP%d", GP_FF1_QMS, GP_OUTA_APU );

		dspwhereat( VDS_CAPT, VDS_LOW_1_Regions.ptr[0].start+1, VDS_LOW_1_Regions.ptr[0].stop+1, 0.4);
		groupgetresults( resultsA_maxVBB, NUM_SITES );

		FOR_EACH_SITE( site )
		{
			if( resultsA_maxVBB[site].value >0 && resultsA_maxVBB[site].value < (VDS_LOW_1_Regions.ptr[0].stop) )
			{
				Accum[site].start = (int)resultsA_maxVBB[site].value+2;
				Accum[site].stop = (int)resultsA_maxVBB[site].value+2;		
			}
			else
			{
				Accum[site].start = 1;	// set index at a Failure Value
				Accum[site].stop = Accum[site].start;
			}
		}

		groupsetaccumulator	(Accum, NUM_SITES);
		//average				(VDS_AWG_MV, USE_ACCUM, USE_ACCUM);
		average				(VDS_LOW_1, USE_ACCUM, USE_ACCUM);
		groupgetresults		(resultsA_maxVBB, NUM_SITES);
		msScaleDataAll		(1000, resultsA_maxVBB, NUM_SITES);
		if fastBin()	return( msSiteStat( MS_ALL ) );

		vbb = VBB_NOM;
		sp100setcapload( GP_VBB2_SPU, SP_FV, vbb, SP_100V, SP_100MA, 1 );
		mclkmode( MCLK_CH0, MCLK_CLOCK, DIVIDER_100KHZ_FROM_20MHZ_MASTER, 0.0 );
		lwait(8 MSEC);

	}


	apu12set( GP_OUTA_APU, APU12_FVAWG, VDS_LOW_1_Data[0], APU12_10V, APU12_10MA, APU12_PIN_TO_VI );			
	apu12adcmode( GP_OUTA_APU, APU12_MV, 1 );
	apu12awgselect	( GP_OUTA_APU, VDS_LOW_1 );
		
	////FOR_EACH_SITE( site )
	////	payload[site] = bit;	//eeprom_data[site].VBG_trim;
	////serial_write( SHADOW_ANALOG_TRIM_2, payload, 2 );
	////lwait( 1 MSEC );  // was 35, 5

	mclkchannel( MCLK_CH0, "GROUP%d, GROUP%d", GP_FF1_QMS, GP_OUTA_APU );
	lwait( 1 MSEC );

	mclkstart( MCLK_SGL, VDS_LOW_1_SEQ );
	mclkstop();

	namearray( VDS_CAPT , NAMEARRAY_QMS_DSP, GP_FF1_QMS, 1 );
	namearray( VDS_LOW_1 , NAMEARRAY_APU12AWG, GP_OUTA_APU, 1 );
	//blockread( GP_OUTA_APU, VDS_LOW_1_PTS );
	namearray ( VDS_AWG_MV, NAMEARRAY_APU12ADC, GP_OUTA_APU, 1 );

	mclkchannel( MCLK_CHLOFF, "GROUP%d, GROUP%d", GP_FF1_QMS, GP_OUTA_APU );

	dspwhereat( VDS_CAPT, VDS_LOW_1_Regions.ptr[0].start+1, VDS_LOW_1_Regions.ptr[0].stop+1, 0.4);
	groupgetresults( resultsA, NUM_SITES );

	FOR_EACH_SITE( site )
	{
		if( resultsA[site].value >0 && resultsA[site].value < (VDS_LOW_1_Regions.ptr[0].stop) )
		{
			Accum[site].start = (int)resultsA[site].value+2;
			Accum[site].stop = (int)resultsA[site].value+2;		
		}
		else
		{
			Accum[site].start = 1;	// set index at a Failure Value
			Accum[site].stop = Accum[site].start;
		}
	}

	groupsetaccumulator	(Accum, NUM_SITES);
	//average				(VDS_AWG_MV, USE_ACCUM, USE_ACCUM);
	average				(VDS_LOW_1, USE_ACCUM, USE_ACCUM);
	groupgetresults		(resultsA, NUM_SITES);
	msScaleDataAll		(1000, resultsA, NUM_SITES);

	if (which_plots[OCL_Plots])
		VDS_RAIDE_plot( VDS_CAPT, VDS_AWG_MV, VDS_LOW_1_PTS, "OUT_A Low Side OCP" );

	//FOR_EACH_SITE (site)
	//	sim_OCP_HS[bit*4][site] =resultsA;

	if(characterization)
		msLogResultAll		(DSIndex++, resultsA_minVBB, NUM_SITES);
	else
	{
		DSIndex++;
		SetSubTestNumber(SubTestNmbr[DSIndex]);
	}


	msLogResultAll		(DSIndex++, resultsA, NUM_SITES);

	if(characterization)
		msLogResultAll		(DSIndex++, resultsA_maxVBB, NUM_SITES);
	else
	{
		DSIndex++;
		SetSubTestNumber(SubTestNmbr[DSIndex]);
	}
	if fastBin()	return( msSiteStat( MS_ALL ) );



	mbits.set ( 
			OUTA_BUS_c,
			LSS1_BUS_c,
			BUSA_c,
			BUSB_c,
			BUS1A_GND_o,		
			BUS2A_GND_o,
			BUS1B_GND_o,
			BUS2B_GND_o	
			);
	cbitclose( LSS1_TO_LOPIN0 );
	lwait(2 MSEC);

	////////////////////
	//OUT_A LSS Comparator
	////////////////////
	apu12set( GP_OUTA_APU, APU12_FVAWG, VDS_LOW_1_Data[0], APU12_10V, APU12_10MA, APU12_PIN_TO_VI );			
	mclkchannel( MCLK_CH0, "GROUP%d, GROUP%d", GP_FF1_QMS, GP_OUTA_APU );
	lwait( 1 MSEC );

	mclkstart( MCLK_SGL, VDS_LOW_1_SEQ );
	mclkstop();

	namearray( VDS_CAPT , NAMEARRAY_QMS_DSP, GP_FF1_QMS, 1 );
	namearray( VDS_LOW_1 , NAMEARRAY_APU12AWG, GP_OUTA_APU, 1 );
	//blockread( GP_OUTA_APU, VDS_LOW_1_PTS );
	namearray ( VDS_AWG_MV, NAMEARRAY_APU12ADC, GP_OUTA_APU, 1 );

	dspwhereat( VDS_CAPT, VDS_LOW_1_Regions.ptr[0].start+1, VDS_LOW_1_Regions.ptr[0].stop+1, 0.4);
	groupgetresults( LSS_Comp_resultsA, NUM_SITES );

	FOR_EACH_SITE( site )
	{
		if( LSS_Comp_resultsA[site].value >0 && LSS_Comp_resultsA[site].value < (VDS_LOW_1_Regions.ptr[0].stop) )
		{
			Accum[site].start = (int)LSS_Comp_resultsA[site].value;
			Accum[site].stop = (int)LSS_Comp_resultsA[site].value;		
		}
		else
		{
			Accum[site].start = 1;	// set index at a Failure Value
			Accum[site].stop = Accum[site].start;
		}
	}

	groupsetaccumulator	(Accum, NUM_SITES);
	average				(VDS_AWG_MV, USE_ACCUM, USE_ACCUM);
	groupgetresults		(LSS_Comp_resultsA, NUM_SITES);
	msScaleDataAll		(1000, LSS_Comp_resultsA, NUM_SITES);

	mbits.set ( 
			OUTA_BUS_o
			);
	cbitopen( LSS1_TO_LOPIN0 );
	lwait(2 MSEC);

	////////////////////
	//OUT_B low side OCP
	////////////////////
	mclkchannel( MCLK_CHLOFF, "GROUP%d, GROUP%d", GP_FF1_QMS, GP_OUTA_APU );
	lwait( 1 MSEC );

	////////FOR_EACH_SITE( site )
	////////	payload[site] = TC_TM_VDS | TC_TM_DIGMUX | MUX_FAULT_LS_B;
	////////serial_write( TEST_CNTRL_3, payload, 2 );
	FOR_EACH_SITE( site )
		payload[site] = 0x00AA;
	serial_write( 0xAC, payload, 2 );


	apu12adcmode( GP_OUTA_APU, APU12_ADC_OFF, 1 );
	apu12set( GP_OUTA_APU, APU12_OFF, VDS_LOW_1_Data[0], APU12_10V, APU12_10MA, APU12_PIN_TO_VI );			
	
	apu12set( GP_OUTB_APU, APU12_FVAWG, VDS_LOW_1_Data[0], APU12_10V, APU12_10MA, APU12_PIN_TO_VI );			
	apu12adcmode( GP_OUTB_APU, APU12_MV, 1 );
	apu12awgselect	( GP_OUTB_APU, VDS_LOW_1 );

	mclkchannel( MCLK_CH0, "GROUP%d, GROUP%d", GP_FF1_QMS, GP_OUTB_APU );
	lwait( 1 MSEC );

	mclkstart( MCLK_SGL, VDS_LOW_1_SEQ );
	mclkstop();

	namearray( VDS_CAPT , NAMEARRAY_QMS_DSP, GP_FF1_QMS, 1 );
	namearray( VDS_LOW_1 , NAMEARRAY_APU12AWG, GP_OUTB_APU, 1 );
	//blockread( GP_OUTB_APU, VDS_LOW_1_PTS );
	namearray ( VDS_AWG_MV, NAMEARRAY_APU12ADC, GP_OUTB_APU, 1 );

	mclkchannel( MCLK_CHLOFF, "GROUP%d, GROUP%d", GP_FF1_QMS, GP_OUTB_APU );

	dspwhereat( VDS_CAPT, VDS_LOW_1_Regions.ptr[0].start+1, VDS_LOW_1_Regions.ptr[0].stop+1, 0.4);
	groupgetresults( resultsB, NUM_SITES );

	FOR_EACH_SITE( site )
	{
		if( resultsB[site].value >0 && resultsB[site].value < (VDS_LOW_1_Regions.ptr[0].stop) )
		{
			Accum[site].start = (int)resultsB[site].value+2;
			Accum[site].stop = (int)resultsB[site].value+2;		
		}
		else
		{
			Accum[site].start = 1;	// set index at a Failure Value
			Accum[site].stop = Accum[site].start;
		}
	}

	groupsetaccumulator	(Accum, NUM_SITES);
	//average				(VDS_AWG_MV, USE_ACCUM, USE_ACCUM);
	average				(VDS_LOW_1, USE_ACCUM, USE_ACCUM);
	groupgetresults		(resultsB, NUM_SITES);
	msScaleDataAll		(1000, resultsB, NUM_SITES);

	if (which_plots[OCL_Plots])
		VDS_RAIDE_plot( VDS_CAPT, VDS_AWG_MV, VDS_LOW_1_PTS, "OUT_B Low Side OCP" );

	msLogResultAll		(DSIndex++, resultsB, NUM_SITES);
	if fastBin()	return( msSiteStat( MS_ALL ) );


	if(characterization)
	{
		////////////////////
		//OUT_B LSS Comp
		////////////////////

		mbits.set ( 
				OUTB_BUS_c
				);
		cbitclose( LSS1_TO_LOPIN0 );
		lwait(2 MSEC);


		FOR_EACH_SITE( site )
			payload[site] = 0x00AA;
		serial_write( 0xAC, payload, 2 );


		////apu12adcmode( GP_OUTA_APU, APU12_ADC_OFF, 1 );
		//apu12set( GP_OUTA_APU, APU12_OFF, VDS_LOW_1_Data[0], APU12_10V, APU12_10MA, APU12_PIN_TO_VI );			
		
		apu12set( GP_OUTB_APU, APU12_FVAWG, VDS_LOW_1_Data[0], APU12_10V, APU12_10MA, APU12_PIN_TO_VI );			
		//apu12adcmode( GP_OUTB_APU, APU12_MV, 1 );
		//apu12awgselect	( GP_OUTB_APU, VDS_LOW_1 );

		mclkchannel( MCLK_CH0, "GROUP%d, GROUP%d", GP_FF1_QMS, GP_OUTB_APU );
		lwait( 1 MSEC );

		mclkstart( MCLK_SGL, VDS_LOW_1_SEQ );
		mclkstop();

		namearray( VDS_CAPT , NAMEARRAY_QMS_DSP, GP_FF1_QMS, 1 );
		namearray( VDS_LOW_1 , NAMEARRAY_APU12AWG, GP_OUTB_APU, 1 );
		//blockread( GP_OUTB_APU, VDS_LOW_1_PTS );
		namearray ( VDS_AWG_MV, NAMEARRAY_APU12ADC, GP_OUTB_APU, 1 );

		mclkchannel( MCLK_CHLOFF, "GROUP%d, GROUP%d", GP_FF1_QMS, GP_OUTB_APU );

		dspwhereat( VDS_CAPT, VDS_LOW_1_Regions.ptr[0].start+1, VDS_LOW_1_Regions.ptr[0].stop+1, 0.4);
		groupgetresults( LSS_Comp_resultsB, NUM_SITES );

		FOR_EACH_SITE( site )
		{
			if( LSS_Comp_resultsB[site].value >0 && LSS_Comp_resultsB[site].value < (VDS_LOW_1_Regions.ptr[0].stop) )
			{
				Accum[site].start = (int)LSS_Comp_resultsB[site].value;
				Accum[site].stop = (int)LSS_Comp_resultsB[site].value;		
			}
			else
			{
				Accum[site].start = 1;	// set index at a Failure Value
				Accum[site].stop = Accum[site].start;
			}
		}

		groupsetaccumulator	(Accum, NUM_SITES);
		average				(VDS_AWG_MV, USE_ACCUM, USE_ACCUM);
		groupgetresults		(LSS_Comp_resultsB, NUM_SITES);
		msScaleDataAll		(1000, LSS_Comp_resultsB, NUM_SITES);

		mbits.set ( 
				OUTB_BUS_o
				);
		cbitopen( LSS1_TO_LOPIN0 );
		lwait(2 MSEC);

	}

	////////////////////
	//OUT_C low side OCP
	////////////////////

	////FOR_EACH_SITE( site )
	////	payload[site] = TC_TM_VDS | TC_TM_DIGMUX | MUX_FAULT_LS_C;
	////serial_write( TEST_CNTRL_3, payload, 2 );

	FOR_EACH_SITE( site )
		payload[site] = 0x00AB;
	serial_write( 0xAC, payload, 2 );

	apu12adcmode( GP_OUTB_APU, APU12_ADC_OFF, 1 );
	apu12set( GP_OUTB_APU, APU12_OFF, VDS_LOW_1_Data[0], APU12_10V, APU12_10MA, APU12_PIN_TO_VI );			
	
	apu12set( GP_OUTC_APU, APU12_FVAWG, VDS_LOW_1_Data[0], APU12_10V, APU12_10MA, APU12_PIN_TO_VI );			
	apu12adcmode( GP_OUTC_APU, APU12_MV, 1 );
	apu12awgselect	( GP_OUTC_APU, VDS_LOW_1 );

	mclkchannel( MCLK_CH0, "GROUP%d, GROUP%d", GP_FF1_QMS, GP_OUTC_APU );
	lwait( 1 MSEC );

	mclkstart( MCLK_SGL, VDS_LOW_1_SEQ );
	mclkstop();

	namearray( VDS_CAPT , NAMEARRAY_QMS_DSP, GP_FF1_QMS, 1 );
	namearray( VDS_LOW_1 , NAMEARRAY_APU12AWG, GP_OUTC_APU, 1 );
	//blockread( GP_OUTC_APU, VDS_LOW_1_PTS );
	namearray ( VDS_AWG_MV, NAMEARRAY_APU12ADC, GP_OUTC_APU, 1 );

	mclkchannel( MCLK_CHLOFF, "GROUP%d, GROUP%d", GP_FF1_QMS, GP_OUTC_APU );
	lwait( 1 MSEC );

	dspwhereat( VDS_CAPT, VDS_LOW_1_Regions.ptr[0].start+1, VDS_LOW_1_Regions.ptr[0].stop+1, 0.4);
	groupgetresults( resultsC, NUM_SITES );

	FOR_EACH_SITE( site )
	{
		if( resultsC[site].value >0 && resultsC[site].value < (VDS_LOW_1_Regions.ptr[0].stop) )
		{
			Accum[site].start = (int)resultsC[site].value+2;
			Accum[site].stop = (int)resultsC[site].value+2;		
		}
		else
		{
			Accum[site].start = 1;	// set index at a Failure Value
			Accum[site].stop = Accum[site].start;
		}
	}

	groupsetaccumulator	(Accum, NUM_SITES);
	//average				(VDS_AWG_MV, USE_ACCUM, USE_ACCUM);
	average				(VDS_LOW_1, USE_ACCUM, USE_ACCUM);
	groupgetresults		(resultsC, NUM_SITES);
	msScaleDataAll		(1000, resultsC, NUM_SITES);

	if (which_plots[OCL_Plots])
		VDS_RAIDE_plot( VDS_CAPT, VDS_AWG_MV, VDS_LOW_1_PTS, "OUT_C Low Side OCP" );

	msLogResultAll		(DSIndex++, resultsC, NUM_SITES);
	if fastBin()	return( msSiteStat( MS_ALL ) );

	if(characterization)
	{
		////////////////////
		//OUT_C LSS Comp
		////////////////////

		mbits.set ( 
				OUTC_BUS_c
				);
		cbitclose( LSS1_TO_LOPIN0 );
		lwait(2 MSEC);


		FOR_EACH_SITE( site )
			payload[site] = 0x00AB;
		serial_write( 0xAC, payload, 2 );

		//apu12adcmode( GP_OUTB_APU, APU12_ADC_OFF, 1 );
		//apu12set( GP_OUTB_APU, APU12_OFF, VDS_LOW_1_Data[0], APU12_10V, APU12_1MA, APU12_PIN_TO_VI );			
		
		apu12set( GP_OUTC_APU, APU12_FVAWG, VDS_LOW_1_Data[0], APU12_10V, APU12_10MA, APU12_PIN_TO_VI );			
		//apu12adcmode( GP_OUTC_APU, APU12_MV, 1 );
		//apu12awgselect	( GP_OUTC_APU, VDS_LOW_1 );

		mclkchannel( MCLK_CH0, "GROUP%d, GROUP%d", GP_FF1_QMS, GP_OUTC_APU );
		lwait( 1 MSEC );

		mclkstart( MCLK_SGL, VDS_LOW_1_SEQ );
		mclkstop();

		namearray( VDS_CAPT , NAMEARRAY_QMS_DSP, GP_FF1_QMS, 1 );
		namearray( VDS_LOW_1 , NAMEARRAY_APU12AWG, GP_OUTC_APU, 1 );
		//blockread( GP_OUTC_APU, VDS_LOW_1_PTS );
		namearray ( VDS_AWG_MV, NAMEARRAY_APU12ADC, GP_OUTC_APU, 1 );

		mclkchannel( MCLK_CHLOFF, "GROUP%d, GROUP%d", GP_FF1_QMS, GP_OUTC_APU );
		lwait( 1 MSEC );

		dspwhereat( VDS_CAPT, VDS_LOW_1_Regions.ptr[0].start+1, VDS_LOW_1_Regions.ptr[0].stop+1, 0.6 );
		groupgetresults( LSS_Comp_resultsC, NUM_SITES );

		FOR_EACH_SITE( site )
		{
			if( LSS_Comp_resultsC[site].value >0 && LSS_Comp_resultsC[site].value < (VDS_LOW_1_Regions.ptr[0].stop) )
			{
				Accum[site].start = (int)LSS_Comp_resultsC[site].value;
				Accum[site].stop = (int)LSS_Comp_resultsC[site].value;		
			}
			else
			{
				Accum[site].start = 1;	// set index at a Failure Value
				Accum[site].stop = Accum[site].start;
			}
		}

		groupsetaccumulator	(Accum, NUM_SITES);
		average				(VDS_AWG_MV, USE_ACCUM, USE_ACCUM);
		groupgetresults		(LSS_Comp_resultsC, NUM_SITES);
		msScaleDataAll		(1000, LSS_Comp_resultsC, NUM_SITES);

		mbits.set ( 
				OUTC_BUS_o,
				LSS1_BUS_o,
				BUS1A_GND_o,		
				BUS2A_GND_o,
				BUS1B_GND_o,
				BUS2B_GND_o	
				);
		cbitopen( LSS1_TO_LOPIN0 );
		lwait(2 MSEC);
	}


	//log measured vs target error %
	FOR_EACH_SITE( site )
	{
		trim_error[site] = (resultsA[site].value - OCP_LS_target);	// /OCP_LS_target*100;
		msLogResult(site, DSIndex, trim_error[site] );

		trim_error[site] = (resultsB[site].value - OCP_LS_target);	// /OCP_LS_target*100;
		msLogResult(site, DSIndex+1, trim_error[site] );

		trim_error[site] = (resultsC[site].value - OCP_LS_target);	// /OCP_LS_target*100;
		msLogResult(site, DSIndex+2, trim_error[site] );
	}
	DSIndex+=3;
	SetSubTestNumber( SubTestNmbr[DSIndex] );
	if fastBin()	return( msSiteStat( MS_ALL ) );

	//////////////////////////////
	//Translate to Iocp - low side
	//////////////////////////////
	FOR_EACH_SITE(site)
	{
		if(characterization)
		{
			Iocp[outA] = resultsA_minVBB[site].value / rdson_global[site][1][snk_A];

			if(location == PACKAGETEST && package == LP_20)
				Iocp[outA] *= 1.05;	//scaling factor based on bench-ATE correlation
			else if(location == PACKAGETEST && package == ET_32)
				Iocp[outA] *= 1.12;	//scaling factor based on bench-ATE correlation

			msLogResult(site, DSIndex, Iocp[outA]);
		}
		Iocp[outA] = resultsA[site].value / rdson_global[site][1][snk_A];

		if(location == PACKAGETEST && package == LP_20)
			Iocp[outA] *= 1.05;	//scaling factor based on bench-ATE correlation
		else if(location == PACKAGETEST && package == ET_32)
			Iocp[outA] *= 1.12;	//scaling factor based on bench-ATE correlation

		msLogResult(site, DSIndex+1, Iocp[outA]);

		if(characterization)
		{
			Iocp[outA] = resultsA_maxVBB[site].value / rdson_global[site][1][snk_A];

			if(location == PACKAGETEST && package == LP_20)
				Iocp[outA] *= 1.05;	//scaling factor based on bench-ATE correlation
			else if(location == PACKAGETEST && package == ET_32)
				Iocp[outA] *= 1.12;	//scaling factor based on bench-ATE correlation

			msLogResult(site, DSIndex+2, Iocp[outA]);
		}

		Iocp[outB] = resultsB[site].value / rdson_global[site][1][snk_B];

		if(location == PACKAGETEST && package == LP_20)
			Iocp[outB] *= 1.15;	//scaling factor based on bench-ATE correlation
		else if(location == PACKAGETEST && package == ET_32)
			Iocp[outB] *= 1.30;	//scaling factor based on bench-ATE correlation

		msLogResult(site, DSIndex+3, Iocp[outB]);

		Iocp[outC] = resultsC[site].value / rdson_global[site][1][snk_C];

		if(location == PACKAGETEST && package == LP_20)
			Iocp[outC] *= 1.05;	//scaling factor based on bench-ATE correlation
		else if(location == PACKAGETEST && package == ET_32)
			Iocp[outC] *= 1.05;	//scaling factor based on bench-ATE correlation

		msLogResult(site, DSIndex+4, Iocp[outC]);

	}
	DSIndex+=5;
	SetSubTestNumber( SubTestNmbr[DSIndex] );
	if fastBin()	return( msSiteStat( MS_ALL ) );


	msLogResultAll		(DSIndex++, LSS_Comp_resultsA, NUM_SITES);

	//log LSS comparator wrt bandgap (comparator offset)

	if (limits == FT_LIMITS && temperature == ROOM) //ZB Reduced Room Pass. Skip wrt BG test due to Trim_BG.cpp removal.
	{
		DSIndex++;
	}
	else
	{
		FOR_EACH_SITE(site)
			msLogResult(site, DSIndex, LSS_Comp_resultsA[site].value-BG_results[site].value*1000);
		DSIndex++;
	}

	SetSubTestNumber( SubTestNmbr[DSIndex] );
	if fastBin()	return( msSiteStat( MS_ALL ) );

	if(characterization)
	{
		msLogResultAll		(DSIndex++, LSS_Comp_resultsB, NUM_SITES);
		msLogResultAll		(DSIndex++, LSS_Comp_resultsC, NUM_SITES);
	}
	else
	{
		DSIndex+=2;
		SetSubTestNumber( SubTestNmbr[DSIndex] );
	}
	if fastBin()	return( msSiteStat( MS_ALL ) );

	//apu12set( GP_PU_APU, APU12_OFF, 2.5, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	//lwait(10 MSEC);
	//mpuset( GP_VBB_MPU, MPU_FV_LO_CHAN, MPU_10V_40MA, 2.5, 0.04, -0.04 );

	mbits.set ( 
				_APU_A_GND_c
				);
	lwait(5 MSEC);

	mbits.set ( 
				LO_PIN2_APU_c
				);
	lwait(5 MSEC);


	if ( GetUserSwitch( GP1 ) || GetUserSwitch( GP4 )) 
	{
		/////////////////////
		//OUT_A high side OCP
		////////////////////

		if ( GetUserSwitch( GP1 ) )
		{
			FOR_EACH_SITE( site )
				payload[site] = eeprom_data[site].VBG_trim | eeprom_data[site].PLL_trim | eeprom_data[site].Ibias_trim;	//load defaults
			serial_write( SHADOW_ANALOG_TRIM, payload, 2 );
			lwait ( 1 MS );
		}

		FOR_EACH_SITE( site )
			payload[site] = 0x00A6;
		serial_write( 0xAC, payload, 2 );


		mbits.set ( 
					_APU_A_GND_c,
					LO_PIN2_APU_c
					);
		lwait(3 MSEC);

		apu12adcmode( GP_OUTC_APU, APU12_ADC_OFF, 1 );
		apu12set( GP_OUTC_APU, APU12_OFF, VDS_LOW_1_Data[0], APU12_30V, APU12_1MA, APU12_PIN_TO_VI );			
		
		apu12setcapload( GP_OUTA_APU, APU12_FVAWG, VDS_HIGH_1_Data[0], APU12_3p6V, APU12_10MA, 1 , APU12_PIN_TO_VI );	
		apu12adcmode( GP_OUTA_APU, APU12_MV, 1 );
		apu12awgselect	( GP_OUTA_APU, VDS_HIGH_1 );

		for (bit = 0; bit < 16; bit++)
		{		

			if(characterization || (bit==0 || bit==1 || bit==2 || bit==4 || bit==8))
			{
				FOR_EACH_SITE( site )
					payload[site] = bit<<4;	//eeprom_data[site].VBG_trim;
				serial_write( SHADOW_ANALOG_TRIM_2, payload, 2 );
				lwait( 1 MSEC );  // was 35, 5

				mclkchannel( MCLK_CH0, "GROUP%d, GROUP%d", GP_FF1_QMS, GP_OUTA_APU );
				lwait( 1 MSEC );

				mclkstart( MCLK_SGL, VDS_HIGH_SEQ );
				mclkstop();

				namearray( VDS_CAPT , NAMEARRAY_QMS_DSP, GP_FF1_QMS, 1 );
				namearray( VDS_HIGH_1, NAMEARRAY_APU12AWG, GP_OUTA_APU, 1 );
				//blockread( GP_OUTA_APU, VDS_HIGH_1_PTS );
				namearray( VDS_AWG_MV, NAMEARRAY_APU12ADC, GP_OUTA_APU, 1 );

				duplicate(VDS_AWG_MV, VDS_AWG_MV_DUP, 2, VDS_HIGH_1_PTS);
				subtract(VDS_AWG_MV, VDS_AWG_MV_DUP, VDS_AWG_MV_SLOPE, 1, VDS_HIGH_1_PTS-1);
				scale(VDS_AWG_MV_SLOPE, VDS_AWG_MV_SLOPE, 1, VDS_HIGH_1_PTS-1, 1000);

				mclkchannel( MCLK_CHLOFF, "GROUP%d, GROUP%d", GP_FF1_QMS, GP_OUTA_APU );
				lwait( 1 MSEC );


				//whereat(VDS_AWG_MV_SLOPE, 10, VDS_HIGH_1_PTS-1-1, -1.0 );
				dspwhereat( VDS_CAPT, VDS_HIGH_1_Regions.ptr[0].start+1, VDS_HIGH_1_Regions.ptr[0].stop+1, 2.0);
				groupgetresults( resultsA, NUM_SITES );

				FOR_EACH_SITE( site )
				{
					if( resultsA[site].value >0 && resultsA[site].value < (VDS_HIGH_1_Regions.ptr[0].stop) )
					{
						Accum[site].start = (int)resultsA[site].value+2;
						Accum[site].stop = (int)resultsA[site].value+2;		
					}
					else
					{
						Accum[site].start = 1;	// set index at a Failure Value
						Accum[site].stop = Accum[site].start;
					}
				}

				groupsetaccumulator	(Accum, NUM_SITES);
				average				(VDS_AWG_MV, USE_ACCUM, USE_ACCUM);
				//average				(VDS_HIGH, USE_ACCUM, USE_ACCUM);
				groupgetresults		(resultsA, NUM_SITES);
				msScaleDataAll		(-1000, resultsA, NUM_SITES);


				dspwhereat( VDS_CAPT, VDS_HIGH_1_Regions.ptr[1].start+1, VDS_HIGH_1_Regions.ptr[1].stop+1, 2.0);
				groupgetresults( resultsA_2, NUM_SITES );

				FOR_EACH_SITE( site )
				{
					if( resultsA_2[site].value >0 && resultsA_2[site].value < (VDS_HIGH_1_Regions.ptr[1].stop) )
					{
						Accum[site].start = (int)resultsA_2[site].value-2;
						Accum[site].stop = (int)resultsA_2[site].value-2;		
					}
					else
					{
						Accum[site].start = 1;	// set index at a Failure Value
						Accum[site].stop = Accum[site].start;
					}
				}

				groupsetaccumulator	(Accum, NUM_SITES);
				average				(VDS_AWG_MV, USE_ACCUM, USE_ACCUM);
				//average				(VDS_HIGH, USE_ACCUM, USE_ACCUM);
				groupgetresults		(resultsA_2, NUM_SITES);
				msScaleDataAll		(-1000, resultsA_2, NUM_SITES);

				FOR_EACH_SITE( site )
				{
					resultsA[site].value+=resultsA_2[site].value;
					resultsA[site].value/=2;

				}

				if (which_plots[OCL_Plots])
					VDS_RAIDE_plot( VDS_CAPT, VDS_AWG_MV, VDS_HIGH_1_PTS, "OUT_A High Side OCP" );

				FOR_EACH_SITE (site)
					sim_OCP_HS[site][bit] = resultsA[site].value;

				if (bit == 0)
					msLogResultAll		(DSIndex++, resultsA);
			}
		}



		/////////////////////
		//OUT_B high side OCP
		/////////////////////
		mclkchannel( MCLK_CHLOFF, "GROUP%d, GROUP%d", GP_FF1_QMS, GP_OUTA_APU );
		lwait( 1 MSEC );

		FOR_EACH_SITE( site )
			payload[site] = 0<<4;	//eeprom_data[site].VBG_trim;
		serial_write( SHADOW_ANALOG_TRIM_2, payload, 2 );
		lwait( 1 MSEC );  

		////FOR_EACH_SITE( site )
		////	payload[site] = TC_TM_VDS | TC_TM_DIGMUX | MUX_FAULT_HS_B;
		////serial_write( TEST_CNTRL_3, payload, 2 );
		FOR_EACH_SITE( site )
			payload[site] = 0x00A7;
		serial_write( 0xAC, payload, 2 );

		apu12adcmode( GP_OUTA_APU, APU12_ADC_OFF, 1 );
		apu12setcapload( GP_OUTA_APU, APU12_FV, VDS_LOW_1_Data[0], APU12_30V, APU12_1MA, 1 , APU12_PIN_TO_VI );	
		apu12set( GP_OUTA_APU, APU12_OFF, 0, APU12_30V, APU12_1MA, APU12_PIN_TO_VI);

		apu12setcapload( GP_OUTB_APU, APU12_FVAWG, VDS_HIGH_1_Data[0], APU12_3p6V, APU12_10MA, 1 , APU12_PIN_TO_VI );			
		apu12adcmode( GP_OUTB_APU, APU12_MV, 1 );
		apu12awgselect	( GP_OUTB_APU, VDS_HIGH_1 );

		mclkchannel( MCLK_CH0, "GROUP%d, GROUP%d", GP_FF1_QMS, GP_OUTB_APU );
		lwait( 1 MSEC );

		mclkstart( MCLK_SGL, VDS_HIGH_SEQ );
		mclkstop();

		namearray( VDS_CAPT , NAMEARRAY_QMS_DSP, GP_FF1_QMS, 1 );
		namearray( VDS_HIGH_1, NAMEARRAY_APU12AWG, GP_OUTB_APU, 1 );
		//blockread( GP_OUTB_APU, VDS_HIGH_1_PTS );
		namearray( VDS_AWG_MV, NAMEARRAY_APU12ADC, GP_OUTB_APU, 1 );

		duplicate(VDS_AWG_MV, VDS_AWG_MV_DUP, 2, VDS_HIGH_1_PTS);
		subtract(VDS_AWG_MV, VDS_AWG_MV_DUP, VDS_AWG_MV_SLOPE, 1, VDS_HIGH_1_PTS-1);
		scale(VDS_AWG_MV_SLOPE, VDS_AWG_MV_SLOPE, 1, VDS_HIGH_1_PTS-1, 1000);

		//whereat(VDS_AWG_MV_SLOPE, 10, VDS_HIGH_1_PTS-1-1, -1.0 );
		dspwhereat( VDS_CAPT, VDS_HIGH_1_Regions.ptr[0].start+1, VDS_HIGH_1_Regions.ptr[0].stop+1, 2.0);
		groupgetresults( resultsB, NUM_SITES );

		FOR_EACH_SITE( site )
		{
			if( resultsB[site].value >0 && resultsB[site].value < (VDS_HIGH_1_Regions.ptr[0].stop) )
			{
				Accum[site].start = (int)resultsB[site].value+2;
				Accum[site].stop = (int)resultsB[site].value+2;		
			}
			else
			{
				Accum[site].start = 1;	// set index at a Failure Value
				Accum[site].stop = Accum[site].start;
			}
		}

		groupsetaccumulator	(Accum, NUM_SITES);
		average				(VDS_AWG_MV, USE_ACCUM, USE_ACCUM);
		//average				(VDS_HIGH, USE_ACCUM, USE_ACCUM);
		groupgetresults		(resultsB, NUM_SITES);
		msScaleDataAll		(-1000, resultsB, NUM_SITES);


		dspwhereat( VDS_CAPT, VDS_HIGH_1_Regions.ptr[1].start+1, VDS_HIGH_1_Regions.ptr[1].stop+1, 2.0);
		groupgetresults( resultsB_2, NUM_SITES );

		FOR_EACH_SITE( site )
		{
			if( resultsB_2[site].value >0 && resultsB_2[site].value < (VDS_HIGH_1_Regions.ptr[1].stop) )
			{
				Accum[site].start = (int)resultsB_2[site].value-2;
				Accum[site].stop = (int)resultsB_2[site].value-2;		
			}
			else
			{
				Accum[site].start = 1;	// set index at a Failure Value
				Accum[site].stop = Accum[site].start;
			}
		}

		groupsetaccumulator	(Accum, NUM_SITES);
		average				(VDS_AWG_MV, USE_ACCUM, USE_ACCUM);
		//average				(VDS_HIGH, USE_ACCUM, USE_ACCUM);
		groupgetresults		(resultsB_2, NUM_SITES);
		msScaleDataAll		(-1000, resultsB_2, NUM_SITES);

		FOR_EACH_SITE( site )
		{
			resultsB[site].value+=resultsB_2[site].value;
			resultsB[site].value/=2;

		}

		if (which_plots[OCL_Plots])
			VDS_RAIDE_plot( VDS_CAPT, VDS_AWG_MV, VDS_HIGH_1_PTS, "OUT_B High Side OCP" );

		msLogResultAll		(DSIndex++, resultsB, NUM_SITES);
		if fastBin()	return( msSiteStat( MS_ALL ) );


		/////////////////////
		//OUT_C high side OCP
		/////////////////////
		mclkchannel( MCLK_CHLOFF, "GROUP%d, GROUP%d", GP_FF1_QMS, GP_OUTB_APU );
		lwait( 1 MSEC );

		////FOR_EACH_SITE( site )
		////	payload[site] = TC_TM_VDS | TC_TM_DIGMUX | MUX_FAULT_HS_C;
		////serial_write( TEST_CNTRL_3, payload, 2 );
		FOR_EACH_SITE( site )
			payload[site] = 0x00A8;
		serial_write( 0xAC, payload, 2 );


		apu12adcmode( GP_OUTB_APU, APU12_ADC_OFF, 1 );
		apu12setcapload( GP_OUTB_APU, APU12_FV, VDS_LOW_1_Data[0], APU12_30V, APU12_1MA, 1 , APU12_PIN_TO_VI );	
		apu12set( GP_OUTB_APU, APU12_OFF, 0, APU12_30V, APU12_1MA, APU12_PIN_TO_VI);

		apu12setcapload( GP_OUTC_APU, APU12_FVAWG, VDS_HIGH_1_Data[0], APU12_3p6V, APU12_10MA, 1 , APU12_PIN_TO_VI );				
		apu12adcmode( GP_OUTC_APU, APU12_MV, 1 );
		apu12awgselect( GP_OUTC_APU, VDS_HIGH_1 );

		mclkchannel( MCLK_CH0, "GROUP%d, GROUP%d", GP_FF1_QMS, GP_OUTC_APU );
		lwait( 1 MSEC );

		mclkstart( MCLK_SGL, VDS_HIGH_SEQ );
		mclkstop();

		namearray( VDS_CAPT , NAMEARRAY_QMS_DSP, GP_FF1_QMS, 1 );
		namearray( VDS_HIGH_1, NAMEARRAY_APU12AWG, GP_OUTC_APU, 1 );
		//blockread( GP_OUTC_APU, VDS_HIGH_1_PTS );
		namearray( VDS_AWG_MV, NAMEARRAY_APU12ADC, GP_OUTC_APU, 1 );

		duplicate(VDS_AWG_MV, VDS_AWG_MV_DUP, 2, VDS_HIGH_1_PTS);
		subtract(VDS_AWG_MV, VDS_AWG_MV_DUP, VDS_AWG_MV_SLOPE, 1, VDS_HIGH_1_PTS-1);
		scale(VDS_AWG_MV_SLOPE, VDS_AWG_MV_SLOPE, 1, VDS_HIGH_1_PTS-1, 1000);

		mclkchannel( MCLK_CHLOFF, "GROUP%d, GROUP%d", GP_FF1_QMS, GP_OUTC_APU );
		lwait( 1 MSEC );


		//whereat(VDS_AWG_MV_SLOPE, 10, VDS_HIGH_1_PTS-1-1, -1.0 );
		dspwhereat( VDS_CAPT, VDS_HIGH_1_Regions.ptr[0].start+1, VDS_HIGH_1_Regions.ptr[0].stop+1, 2.0);
		groupgetresults( resultsC, NUM_SITES );

		FOR_EACH_SITE( site )
		{
			if( resultsC[site].value >0 && resultsC[site].value < (VDS_HIGH_1_Regions.ptr[0].stop) )
			{
				Accum[site].start = (int)resultsC[site].value+2;
				Accum[site].stop = (int)resultsC[site].value+2;		
			}
			else
			{
				Accum[site].start = 1;	// set index at a Failure Value
				Accum[site].stop = Accum[site].start;
			}
		}

		groupsetaccumulator	(Accum, NUM_SITES);
		average				(VDS_AWG_MV, USE_ACCUM, USE_ACCUM);
		//average				(VDS_HIGH, USE_ACCUM, USE_ACCUM);
		groupgetresults		(resultsC, NUM_SITES);
		msScaleDataAll		(-1000, resultsC, NUM_SITES);


		dspwhereat( VDS_CAPT, VDS_HIGH_1_Regions.ptr[1].start+1, VDS_HIGH_1_Regions.ptr[1].stop+1, 2.0);
		groupgetresults( resultsC_2, NUM_SITES );

		FOR_EACH_SITE( site )
		{
			if( resultsC_2[site].value >0 && resultsC_2[site].value < (VDS_HIGH_1_Regions.ptr[1].stop) )
			{
				Accum[site].start = (int)resultsC_2[site].value-2;
				Accum[site].stop = (int)resultsC_2[site].value-2;		
			}
			else
			{
				Accum[site].start = 1;	// set index at a Failure Value
				Accum[site].stop = Accum[site].start;
			}
		}

		groupsetaccumulator	(Accum, NUM_SITES);
		average				(VDS_AWG_MV, USE_ACCUM, USE_ACCUM);
		//average				(VDS_HIGH, USE_ACCUM, USE_ACCUM);
		groupgetresults		(resultsC_2, NUM_SITES);
		msScaleDataAll		(-1000, resultsC_2, NUM_SITES);

		FOR_EACH_SITE( site )
		{
			resultsC[site].value+=resultsC_2[site].value;
			resultsC[site].value/=2;

		}

		if (which_plots[OCL_Plots])
			VDS_RAIDE_plot( VDS_CAPT, VDS_AWG_MV, VDS_HIGH_1_PTS, "OUT_C High Side OCP" );

		msLogResultAll		(DSIndex++, resultsC, NUM_SITES);
		if fastBin()	return( msSiteStat( MS_ALL ) );

		////////////////////////////
		//////Translate to Iocp - high side
		////////////////////////////
		FOR_EACH_SITE(site)
		{
			////if (temperature < ROOM )
			////{
			////	for ( int output = 0; output < 3; output++ )
			////		rdson_global[site][0][output] = 0.7*rdson_global[site][0][output];	//fudge factor.  Bench cold HS OCP = 5.4A.  TTE 13DEC2017, OutC, cold = 4.1.  4.1/5.4 = 0.76
			////}
			////if (temperature >= ROOM )
			////{
			////	for ( int output = 0; output < 3; output++ )
			////		rdson_global[site][0][output] = 0.85*rdson_global[site][0][output];	//fudge factor.  Bench cold HS OCP = 5.4A.  TTE 13DEC2017, OutC, cold = 4.1.  4.1/5.4 = 0.76
			////}

			Iocp[outA] = sim_OCP_HS[site][0] / rdson_global[site][1][src_A];

			if(location == PACKAGETEST && package == LP_20)
				Iocp[outA] *= 1.2;	//scaling factor based on bench-ATE correlation
			else if(location == PACKAGETEST && package == ET_32)
				Iocp[outA] *= 1.25;	//scaling factor based on bench-ATE correlation

			msLogResult(site, DSIndex, Iocp[outA]);

			Iocp[outB] = resultsB[site].value / rdson_global[site][1][src_B];

			if(location == PACKAGETEST && package == LP_20)
				Iocp[outB] *= 1.42;	//scaling factor based on bench-ATE correlation
			else if(location == PACKAGETEST && package == ET_32)
				Iocp[outB] *= 1.32;	//scaling factor based on bench-ATE correlation

			msLogResult(site, DSIndex+1, Iocp[outB]);

			Iocp[outC] = resultsC[site].value / rdson_global[site][1][src_C];

			if(location == PACKAGETEST && package == LP_20)
				Iocp[outC] *= 1.2;	//scaling factor based on bench-ATE correlation
			else if(location == PACKAGETEST && package == ET_32)
				Iocp[outC] *= 1.22;	//scaling factor based on bench-ATE correlation

			msLogResult(site, DSIndex+2, Iocp[outC]);
		}
		DSIndex+=3;
		SetSubTestNumber( SubTestNmbr[DSIndex] );
		if fastBin()	return( msSiteStat( MS_ALL ) );

		FOR_EACH_SITE(site)
		{
			msLogResult	(site, DSIndex, sim_OCP_HS[site][1]);
			msLogResult	(site, DSIndex+1, sim_OCP_HS[site][2]);
			msLogResult	(site, DSIndex+2, sim_OCP_HS[site][4]);
			msLogResult	(site, DSIndex+3, sim_OCP_HS[site][8]);
		}
		DSIndex+=4;
		SetSubTestNumber( SubTestNmbr[DSIndex] );
		if fastBin()	return( msSiteStat( MS_ALL ) );


			
			FOR_EACH_SITE(site)
			{
				trim_error[site] = fabs(sim_OCP_HS[site][0] - OCP_HS_target);			// initialize error
				trim_code[site] = 0;										// initialize trim choice
				//21	8	IBias_Pretrim_Error
				msLogResult(site, DSIndex, trim_error[site] );

				for(calc_cnt = 1; calc_cnt < HS_VDS_SIMS; calc_cnt++)
				{
					
					if(!characterization)
					{
						switch( calc_cnt )
						{		
							case 1:							  
								calc_value[site][calc_cnt] =  sim_OCP_HS[site][1];							// LSB
								break;
							case 2:							  
								calc_value[site][calc_cnt] =  sim_OCP_HS[site][2];							// 2SB
								break;
							case 3:
								calc_value[site][calc_cnt] =  sim_OCP_HS[site][0] 
															+ sim_OCP_HS[site][2]-sim_OCP_HS[site][0]		// 2SB 
															+ sim_OCP_HS[site][1]-sim_OCP_HS[site][0];		// LSB
								break;
							case 4:							  
								calc_value[site][calc_cnt] =  sim_OCP_HS[site][4];							// 3SB
								break;
							case 5:
								calc_value[site][calc_cnt] =  sim_OCP_HS[site][0] 
															+ sim_OCP_HS[site][4]-sim_OCP_HS[site][0]		// 3SB
															+ sim_OCP_HS[site][1]-sim_OCP_HS[site][0];		// LSB
								break;
							case 6:
								calc_value[site][calc_cnt] =  sim_OCP_HS[site][0] 
															+ sim_OCP_HS[site][4]-sim_OCP_HS[site][0]		// 3SB
															+ sim_OCP_HS[site][2]-sim_OCP_HS[site][0];		// 2SB
								break;
							case 7:
								calc_value[site][calc_cnt] =  sim_OCP_HS[site][0] 
															+ sim_OCP_HS[site][4]-sim_OCP_HS[site][0]		// 3SB 
															+ sim_OCP_HS[site][2]-sim_OCP_HS[site][0]		// 2SB
															+ sim_OCP_HS[site][1]-sim_OCP_HS[site][0];		// LSB
								break;
							case 8:							  // 4SB
								calc_value[site][calc_cnt] =  sim_OCP_HS[site][8];							// 4SB
								break;
							case 9:
								calc_value[site][calc_cnt] =  sim_OCP_HS[site][0] 
															+ sim_OCP_HS[site][8]-sim_OCP_HS[site][0]		// 4SB 
															+ sim_OCP_HS[site][1]-sim_OCP_HS[site][0];		// LSB
								break;
							case 10:
								calc_value[site][calc_cnt] =  sim_OCP_HS[site][0] 
															+ sim_OCP_HS[site][8]-sim_OCP_HS[site][0]		// 4SB
															+ sim_OCP_HS[site][2]-sim_OCP_HS[site][0];		// 2SB
								break;
							case 11:
								calc_value[site][calc_cnt] =  sim_OCP_HS[site][0] 
															+ sim_OCP_HS[site][8]-sim_OCP_HS[site][0]		// 4SB
															+ sim_OCP_HS[site][2]-sim_OCP_HS[site][0]		// 2SB
															+ sim_OCP_HS[site][1]-sim_OCP_HS[site][0];		// 1SB
								break;
							case 12:
								calc_value[site][calc_cnt] =  sim_OCP_HS[site][0] 
															+ sim_OCP_HS[site][8]-sim_OCP_HS[site][0]		// 4SB
															+ sim_OCP_HS[site][4]-sim_OCP_HS[site][0];		// 3SB		 
								break;						 
							case 13:						 
								calc_value[site][calc_cnt] =  sim_OCP_HS[site][0] 
															+ sim_OCP_HS[site][8]-sim_OCP_HS[site][0]		// 4SB
															+ sim_OCP_HS[site][4]-sim_OCP_HS[site][0]		// 3SB
															+ sim_OCP_HS[site][1]-sim_OCP_HS[site][0];		// 1SB			 
								break;						 
							case 14:						 
								calc_value[site][calc_cnt] =  sim_OCP_HS[site][0] 
															+ sim_OCP_HS[site][8]-sim_OCP_HS[site][0]		// 4SB
															+ sim_OCP_HS[site][4]-sim_OCP_HS[site][0]		// 3SB
															+ sim_OCP_HS[site][2]-sim_OCP_HS[site][0];		// 2SB			 
								break;						 
							case 15:						 
								calc_value[site][calc_cnt] =  sim_OCP_HS[site][0] 
															+ sim_OCP_HS[site][8]-sim_OCP_HS[site][0]		// 4SB
															+ sim_OCP_HS[site][4]-sim_OCP_HS[site][0]		// 3SB
															+ sim_OCP_HS[site][2]-sim_OCP_HS[site][0]		// 2SB
															+ sim_OCP_HS[site][1]-sim_OCP_HS[site][0];		// LSB			 
								break;		
						}
					}
					if(characterization)
						calc_value[site][calc_cnt]=sim_OCP_HS[site][calc_cnt];
					
					sim_error[site] = (calc_value[site][calc_cnt] - OCP_HS_target);													
					msLogResult(site, DSIndex+calc_cnt, sim_error[site] );

					if(fabs(sim_error[site]) < fabs(trim_error[site]))	// better trim result
					{
						trim_code[site] = calc_cnt;						// update trim choice
						trim_error[site] = fabs(sim_error[site]);				// update error
					}

					if(calc_cnt == 15)
					{
						//trim_code[site] = 7;
						eeprom_data[site].HS_Vds_sensor_code = trim_code[site];

						//Trim_Code
						//msLogResult(site, DSIndex+calc_cnt+1, trim_code[site]);
						msLogResult(site, DSIndex+calc_cnt+1, trim_code[site]);

						eeprom_data[site].HS_Vds_sensor_trim =	((trim_code[site]<<4) & AT_HS_VDS_MSB) | 
																((trim_code[site]<<4) & AT_HS_VDS_3SB) | 
																((trim_code[site]<<4) & AT_HS_VDS_2SB) | 
																((trim_code[site]<<4) & AT_HS_VDS_LSB);
					}
					if(fastBin()) return( msSiteStat( MS_ALL ) );

				}// end for(int calc_cnt = 0; calc_cnt < 4; calc_cnt++) 
			}

		DSIndex+=17;
		SetSubTestNumber( SubTestNmbr[DSIndex] );
		if(fastBin()) return( msSiteStat( MS_ALL ) );

		FOR_EACH_SITE( site )
		{
			hs_lsb[site] = sim_OCP_HS[site][1]-sim_OCP_HS[site][0];
			msLogResult( site, DSIndex, hs_lsb[site]);
			msLogResult( site, DSIndex+1, (calc_value[site][7]-calc_value[site][8]));
			//msLogResult( site, DSIndex, 1000*(hs_lsb[site]/rdson_global[site][1][(1+outA)*2+5]));
			msLogResult( site, DSIndex+2, OCP_HS_target);
		}
		DSIndex+=3;
		SetSubTestNumber(SubTestNmbr[DSIndex]);


		FOR_EACH_SITE( site )
			payload[site] = eeprom_data[site].HS_Vds_sensor_trim ;	
		serial_write( SHADOW_ANALOG_TRIM_2, payload, 2 );
	

	}
	else
	{
		DSIndex+=30;
		SetSubTestNumber( SubTestNmbr[DSIndex] );
	}


	//post-trim
	FOR_EACH_SITE( site )
		payload[site] = 0x00A6;
	serial_write( 0xAC, payload, 2 );

	FOR_EACH_SITE( site )								
		payload[site] = 0x0;	//disable the charge pump
	serial_write( 0xA5, payload, 2 );


	if(characterization)
	{
		//measure at min VBB
		vbb = VBB_MIN;
		sp100setcapload( GP_VBB2_SPU, SP_FV, vbb, SP_100V, SP_100MA, 10 );
		
		lwait(8 MSEC);
		apu12adcmode( GP_OUTC_APU, APU12_ADC_OFF, 1 );
		apu12set( GP_OUTC_APU, APU12_OFF, VDS_LOW_1_Data[0], APU12_30V, APU12_1MA, APU12_PIN_TO_VI );			
		
		apu12setcapload( GP_OUTA_APU, APU12_FVAWG, VDS_HIGH_1_Data[0], APU12_3p6V, APU12_10MA, 1 , APU12_PIN_TO_VI );		
		apu12adcmode( GP_OUTA_APU, APU12_MV, 1 );
		apu12awgselect	( GP_OUTA_APU, VDS_HIGH_1);

		mclkmode( MCLK_CH0, MCLK_CLOCK, DIVIDER_25KHZ_FROM_20MHZ_MASTER, 0.0 );
		mclkchannel( MCLK_CH0, "GROUP%d, GROUP%d", GP_FF1_QMS, GP_OUTA_APU );
		lwait( 1 MSEC );

		mclkstart( MCLK_SGL, VDS_HIGH_SEQ );
		mclkstop();

		namearray( VDS_CAPT , NAMEARRAY_QMS_DSP, GP_FF1_QMS, 1 );
		namearray( VDS_HIGH_1, NAMEARRAY_APU12AWG, GP_OUTA_APU, 1 );
		//blockread( GP_OUTA_APU, VDS_HIGH_1_PTS );
		namearray( VDS_AWG_MV, NAMEARRAY_APU12ADC, GP_OUTA_APU, 1 );

		duplicate(VDS_AWG_MV, VDS_AWG_MV_DUP, 2, VDS_HIGH_1_PTS);
		subtract(VDS_AWG_MV, VDS_AWG_MV_DUP, VDS_AWG_MV_SLOPE, 1, VDS_HIGH_1_PTS-1);
		scale(VDS_AWG_MV_SLOPE, VDS_AWG_MV_SLOPE, 1, VDS_HIGH_1_PTS-1, 1000);


		//whereat(VDS_AWG_MV_SLOPE, 10, VDS_HIGH_1_PTS-1-1, -1.0 );
		dspwhereat( VDS_CAPT, VDS_HIGH_1_Regions.ptr[0].start+1, VDS_HIGH_1_Regions.ptr[0].stop+1, 2.0);
		groupgetresults( resultsA_minVBB, NUM_SITES );

		FOR_EACH_SITE( site )
		{
			if( resultsA_minVBB[site].value >0 && resultsA_minVBB[site].value < (VDS_HIGH_1_Regions.ptr[0].stop) )
			{
				Accum[site].start = (int)resultsA_minVBB[site].value+2;
				Accum[site].stop = (int)resultsA_minVBB[site].value+2;		
			}
			else
			{
				Accum[site].start = 1;	// set index at a Failure Value
				Accum[site].stop = Accum[site].start;
			}
		}

		groupsetaccumulator	(Accum, NUM_SITES);
		average				(VDS_AWG_MV, USE_ACCUM, USE_ACCUM);
		groupgetresults		(resultsA_minVBB, NUM_SITES);
		msScaleDataAll		(-1000, resultsA_minVBB, NUM_SITES);

		dspwhereat( VDS_CAPT, VDS_HIGH_1_Regions.ptr[1].start+1, VDS_HIGH_1_Regions.ptr[1].stop+1, 2.0);
		groupgetresults( resultsA_minVBB_2, NUM_SITES );

		FOR_EACH_SITE( site )
		{
			if( resultsA_minVBB_2[site].value >0 && resultsA_minVBB_2[site].value < (VDS_HIGH_1_Regions.ptr[1].stop) )
			{
				Accum[site].start = (int)resultsA_minVBB_2[site].value-2;
				Accum[site].stop = (int)resultsA_minVBB_2[site].value-2;		
			}
			else
			{
				Accum[site].start = 1;	// set index at a Failure Value
				Accum[site].stop = Accum[site].start;
			}
		}

		groupsetaccumulator	(Accum, NUM_SITES);
		average				(VDS_AWG_MV, USE_ACCUM, USE_ACCUM);
		//average				(VDS_HIGH, USE_ACCUM, USE_ACCUM);
		groupgetresults		(resultsA_minVBB_2, NUM_SITES);
		msScaleDataAll		(-1000, resultsA_minVBB_2, NUM_SITES);

		FOR_EACH_SITE( site )
		{
			resultsA_minVBB[site].value+=resultsA_minVBB_2[site].value;
			resultsA_minVBB[site].value/=2;

		}


		//measure at VBB=30V
		vbb = 30;
		sp100setcapload( GP_VBB2_SPU, SP_FV, vbb, SP_100V, SP_100MA, 10 );
		lwait(8 MSEC);

		apu12setcapload( GP_OUTA_APU, APU12_FVAWG, VDS_HIGH_1_Data[0], APU12_3p6V, APU12_10MA, 1 , APU12_PIN_TO_VI );	
		apu12adcmode( GP_OUTA_APU, APU12_MV, 1 );
		apu12awgselect	( GP_OUTA_APU, VDS_HIGH_1 );

		mclkchannel( MCLK_CH0, "GROUP%d, GROUP%d", GP_FF1_QMS, GP_OUTA_APU );
		lwait( 1 MSEC );

		mclkstart( MCLK_SGL, VDS_HIGH_SEQ );
		mclkstop();

		namearray( VDS_CAPT , NAMEARRAY_QMS_DSP, GP_FF1_QMS, 1 );
		namearray( VDS_HIGH_1, NAMEARRAY_APU12AWG, GP_OUTA_APU, 1 );
		//blockread( GP_OUTA_APU, VDS_HIGH_1_PTS );
		namearray( VDS_AWG_MV, NAMEARRAY_APU12ADC, GP_OUTA_APU, 1 );

		duplicate(VDS_AWG_MV, VDS_AWG_MV_DUP, 2, VDS_HIGH_1_PTS);
		subtract(VDS_AWG_MV, VDS_AWG_MV_DUP, VDS_AWG_MV_SLOPE, 1, VDS_HIGH_1_PTS-1);
		scale(VDS_AWG_MV_SLOPE, VDS_AWG_MV_SLOPE, 1, VDS_HIGH_1_PTS-1, 1000);

		//whereat(VDS_AWG_MV_SLOPE, 10, VDS_HIGH_1_PTS-1-1, -1.0 );
		dspwhereat( VDS_CAPT, VDS_HIGH_1_Regions.ptr[0].start+1, VDS_HIGH_1_Regions.ptr[0].stop+1, 2.0);
		groupgetresults( resultsA_maxVBB, NUM_SITES );

		FOR_EACH_SITE( site )
		{
			if( resultsA_maxVBB[site].value >0 && resultsA_maxVBB[site].value < (VDS_HIGH_1_Regions.ptr[0].stop) )
			{
				Accum[site].start = (int)resultsA_maxVBB[site].value+2;
				Accum[site].stop = (int)resultsA_maxVBB[site].value+2;		
			}
			else
			{
				Accum[site].start = 1;	// set index at a Failure Value
				Accum[site].stop = Accum[site].start;
			}
		}

		groupsetaccumulator	(Accum, NUM_SITES);
		average				(VDS_AWG_MV, USE_ACCUM, USE_ACCUM);
		groupgetresults		(resultsA_maxVBB, NUM_SITES);
		msScaleDataAll		(-1000, resultsA_maxVBB, NUM_SITES);

		dspwhereat( VDS_CAPT, VDS_HIGH_1_Regions.ptr[1].start+1, VDS_HIGH_1_Regions.ptr[1].stop+1, 2.0);
		groupgetresults( resultsA_maxVBB_2, NUM_SITES );

		FOR_EACH_SITE( site )
		{
			if( resultsA_maxVBB_2[site].value >0 && resultsA_maxVBB_2[site].value < (VDS_HIGH_1_Regions.ptr[1].stop) )
			{
				Accum[site].start = (int)resultsA_maxVBB_2[site].value-2;
				Accum[site].stop = (int)resultsA_maxVBB_2[site].value-2;		
			}
			else
			{
				Accum[site].start = 1;	// set index at a Failure Value
				Accum[site].stop = Accum[site].start;
			}
		}

		groupsetaccumulator	(Accum, NUM_SITES);
		average				(VDS_AWG_MV, USE_ACCUM, USE_ACCUM);
		//average				(VDS_HIGH, USE_ACCUM, USE_ACCUM);
		groupgetresults		(resultsA_maxVBB_2, NUM_SITES);
		msScaleDataAll		(-1000, resultsA_maxVBB_2, NUM_SITES);

		FOR_EACH_SITE( site )
		{
			resultsA_maxVBB[site].value+=resultsA_maxVBB_2[site].value;
			resultsA_maxVBB[site].value/=2;

		}


		vbb = VBB_NOM;
		sp100setcapload( GP_VBB2_SPU, SP_FV, vbb, SP_100V, SP_100MA, 10 );
		mclkmode( MCLK_CH0, MCLK_CLOCK, DIVIDER_100KHZ_FROM_20MHZ_MASTER, 0.0 );
		lwait(8 MSEC);

	}


	apu12adcmode( GP_OUTC_APU, APU12_ADC_OFF, 1 );
	apu12set( GP_OUTC_APU, APU12_OFF, VDS_LOW_1_Data[0], APU12_30V, APU12_1MA, APU12_PIN_TO_VI );			

	apu12setcapload( GP_OUTA_APU, APU12_FVAWG, VDS_HIGH_1_Data[0], APU12_3p6V, APU12_10MA, 1 , APU12_PIN_TO_VI );	
	apu12adcmode( GP_OUTA_APU, APU12_MV, 1 );
	apu12awgselect	( GP_OUTA_APU, VDS_HIGH_1 );

	mclkchannel( MCLK_CH0, "GROUP%d, GROUP%d", GP_FF1_QMS, GP_OUTA_APU );

	//mclkchannel( MCLK_CH0, "GROUP%d", GP_OUTA_APU );
	//mclkchannel( MCLK_CH1, "GROUP%d", GP_FF1_QMS );
	//mclkmode( MCLK_CH1, MCLK_CLOCK, 100, 0.0 );
	//mclkchannel( MCLK_CH1, "GROUP%d", GP_FF1_QMS, GP_OUTA_APU );
	lwait( 1 MSEC );

	mclkstart( MCLK_SGL, VDS_HIGH_SEQ );
	mclkstop();

	namearray( VDS_CAPT , NAMEARRAY_QMS_DSP, GP_FF1_QMS, 1 );
	namearray( VDS_HIGH_1 , NAMEARRAY_APU12AWG, GP_OUTA_APU, 1 );
	//blockread( GP_OUTA_APU, VDS_HIGH_1_PTS );
	namearray( VDS_AWG_MV, NAMEARRAY_APU12ADC, GP_OUTA_APU, 1 );

	duplicate(VDS_AWG_MV, VDS_AWG_MV_DUP, 2, VDS_HIGH_1_PTS);
	subtract(VDS_AWG_MV, VDS_AWG_MV_DUP, VDS_AWG_MV_SLOPE, 1, VDS_HIGH_1_PTS-1);
	scale(VDS_AWG_MV_SLOPE, VDS_AWG_MV_SLOPE, 1, VDS_HIGH_1_PTS-1, 1000);

	//whereat(VDS_AWG_MV_SLOPE, 10, VDS_HIGH_1_PTS-1-1, -1.0 );
	dspwhereat( VDS_CAPT, VDS_HIGH_1_Regions.ptr[0].start+1, VDS_HIGH_1_Regions.ptr[0].stop+1, 2.0);
	groupgetresults( resultsA, NUM_SITES );

	FOR_EACH_SITE( site )
	{
		if( resultsA[site].value >0 && resultsA[site].value < (VDS_HIGH_1_Regions.ptr[0].stop) )
		{
			Accum[site].start = (int)resultsA[site].value+2;
			Accum[site].stop = (int)resultsA[site].value+2;		
		}
		else
		{
			Accum[site].start = 1;	// set index at a Failure Value
			Accum[site].stop = Accum[site].start;
		}
	}

	groupsetaccumulator	(Accum, NUM_SITES);
	average				(VDS_AWG_MV, USE_ACCUM, USE_ACCUM);
	//average				(VDS_HIGH, USE_ACCUM, USE_ACCUM);
	groupgetresults		(resultsA, NUM_SITES);
	msScaleDataAll		(-1000, resultsA, NUM_SITES);


	dspwhereat( VDS_CAPT, VDS_HIGH_1_Regions.ptr[1].start+1, VDS_HIGH_1_Regions.ptr[1].stop+1, 2.0);
	groupgetresults( resultsA_2, NUM_SITES );

	FOR_EACH_SITE( site )
	{
		if( resultsA_2[site].value >0 && resultsA_2[site].value < (VDS_HIGH_1_Regions.ptr[1].stop) )
		{
			Accum[site].start = (int)resultsA_2[site].value-2;
			Accum[site].stop = (int)resultsA_2[site].value-2;		
		}
		else
		{
			Accum[site].start = 1;	// set index at a Failure Value
			Accum[site].stop = Accum[site].start;
		}
	}

	groupsetaccumulator	(Accum, NUM_SITES);
	average				(VDS_AWG_MV, USE_ACCUM, USE_ACCUM);
	//average				(VDS_HIGH, USE_ACCUM, USE_ACCUM);
	groupgetresults		(resultsA_2, NUM_SITES);
	msScaleDataAll		(-1000, resultsA_2, NUM_SITES);

	FOR_EACH_SITE( site )
	{
		resultsA[site].value+=resultsA_2[site].value;
		resultsA[site].value/=2;

	}


	if (which_plots[OCL_Plots])
		VDS_RAIDE_plot( VDS_CAPT, VDS_AWG_MV, VDS_HIGH_1_PTS, "OUT_A High Side OCP" );

		//FOR_EACH_SITE (site)
		//	sim_OCP_LS[bit*4][site] =resultsA;

	if(characterization)
		msLogResultAll		(DSIndex++, resultsA_minVBB, NUM_SITES);
	else
	{
		DSIndex++;
		SetSubTestNumber(SubTestNmbr[DSIndex]);
	}

	msLogResultAll		(DSIndex++, resultsA, NUM_SITES);

	if(characterization)
		msLogResultAll		(DSIndex++, resultsA_maxVBB, NUM_SITES);
	else
	{
		DSIndex++;
		SetSubTestNumber(SubTestNmbr[DSIndex]);
	}
	if fastBin()	return( msSiteStat( MS_ALL ) );

	/////////////////////
	//OUT_B high side OCP
	/////////////////////
	mclkchannel( MCLK_CHLOFF, "GROUP%d, GROUP%d", GP_FF1_QMS, GP_OUTA_APU );
	lwait( 1 MSEC );

	////FOR_EACH_SITE( site )
	////	payload[site] = TC_TM_VDS | TC_TM_DIGMUX | MUX_FAULT_HS_B;
	////serial_write( TEST_CNTRL_3, payload, 2 );
	FOR_EACH_SITE( site )
		payload[site] = 0x00A7;
	serial_write( 0xAC, payload, 2 );

	apu12adcmode( GP_OUTA_APU, APU12_ADC_OFF, 1 );
	apu12setcapload( GP_OUTA_APU, APU12_FV, VDS_HIGH_1_Data[0], APU12_30V, APU12_1MA, 1 , APU12_PIN_TO_VI );	
	apu12set( GP_OUTA_APU, APU12_OFF, 0, APU12_30V, APU12_1MA, APU12_PIN_TO_VI);

	apu12setcapload( GP_OUTB_APU, APU12_FVAWG, VDS_HIGH_1_Data[0], APU12_3p6V, APU12_10MA, 1 , APU12_PIN_TO_VI );	
	apu12adcmode( GP_OUTB_APU, APU12_MV, 1 );
	apu12awgselect	( GP_OUTB_APU, VDS_HIGH_1 );

	mclkchannel( MCLK_CH0, "GROUP%d, GROUP%d", GP_FF1_QMS, GP_OUTB_APU );
	lwait( 1 MSEC );

	mclkstart( MCLK_SGL, VDS_HIGH_SEQ );
	mclkstop();

	namearray( VDS_CAPT , NAMEARRAY_QMS_DSP, GP_FF1_QMS, 1 );
	namearray( VDS_HIGH_1, NAMEARRAY_APU12AWG, GP_OUTB_APU, 1 );
	//blockread( GP_OUTB_APU, VDS_HIGH_1_PTS );
	namearray( VDS_AWG_MV, NAMEARRAY_APU12ADC, GP_OUTB_APU, 1 );

	duplicate(VDS_AWG_MV, VDS_AWG_MV_DUP, 2, VDS_HIGH_1_PTS);
	subtract(VDS_AWG_MV, VDS_AWG_MV_DUP, VDS_AWG_MV_SLOPE, 1, VDS_HIGH_1_PTS-1);
	scale(VDS_AWG_MV_SLOPE, VDS_AWG_MV_SLOPE, 1, VDS_HIGH_1_PTS-1, 1000);

	//whereat(VDS_AWG_MV_SLOPE, 10, VDS_HIGH_1_PTS-1, -1.0 );
	dspwhereat( VDS_CAPT, VDS_HIGH_1_Regions.ptr[0].start+1, VDS_HIGH_1_Regions.ptr[0].stop+1, 2.0);
	groupgetresults( resultsB, NUM_SITES );

	FOR_EACH_SITE( site )
	{
		if( resultsB[site].value >0 && resultsB[site].value < (VDS_HIGH_1_Regions.ptr[0].stop) )
		{
			Accum[site].start = (int)resultsB[site].value+2;
			Accum[site].stop = (int)resultsB[site].value+2;		
		}
		else
		{
			Accum[site].start = 1;	// set index at a Failure Value
			Accum[site].stop = Accum[site].start;
		}
	}

	groupsetaccumulator	(Accum, NUM_SITES);
	average				(VDS_AWG_MV, USE_ACCUM, USE_ACCUM);
	//average				(VDS_HIGH, USE_ACCUM, USE_ACCUM);
	groupgetresults		(resultsB, NUM_SITES);
	msScaleDataAll		(-1000, resultsB, NUM_SITES);


	dspwhereat( VDS_CAPT, VDS_HIGH_1_Regions.ptr[1].start+1, VDS_HIGH_1_Regions.ptr[1].stop+1, 2.0);
	groupgetresults( resultsB_2, NUM_SITES );

	FOR_EACH_SITE( site )
	{
		if( resultsB_2[site].value >0 && resultsB_2[site].value < (VDS_HIGH_1_Regions.ptr[1].stop) )
		{
			Accum[site].start = (int)resultsB_2[site].value-2;
			Accum[site].stop = (int)resultsB_2[site].value-2;		
		}
		else
		{
			Accum[site].start = 1;	// set index at a Failure Value
			Accum[site].stop = Accum[site].start;
		}
	}

	groupsetaccumulator	(Accum, NUM_SITES);
	average				(VDS_AWG_MV, USE_ACCUM, USE_ACCUM);
	//average				(VDS_HIGH, USE_ACCUM, USE_ACCUM);
	groupgetresults		(resultsB_2, NUM_SITES);
	msScaleDataAll		(-1000, resultsB_2, NUM_SITES);

	FOR_EACH_SITE( site )
	{
		resultsB[site].value+=resultsB_2[site].value;
		resultsB[site].value/=2;

	}


	if (which_plots[OCL_Plots])
		VDS_RAIDE_plot( VDS_CAPT, VDS_AWG_MV, VDS_HIGH_1_PTS, "OUT_B High Side OCP" );

	msLogResultAll		(DSIndex++, resultsB, NUM_SITES);
	if fastBin()	return( msSiteStat( MS_ALL ) );

	/////////////////////
	//OUT_C high side OCP
	/////////////////////
	mclkchannel( MCLK_CHLOFF, "GROUP%d, GROUP%d", GP_FF1_QMS, GP_OUTB_APU );
	lwait( 1 MSEC );

	////FOR_EACH_SITE( site )
	////	payload[site] = TC_TM_VDS | TC_TM_DIGMUX | MUX_FAULT_HS_C;
	////serial_write( TEST_CNTRL_3, payload, 2 );
	FOR_EACH_SITE( site )
		payload[site] = 0x00A8;
	serial_write( 0xAC, payload, 2 );


	apu12adcmode( GP_OUTB_APU, APU12_ADC_OFF, 1 );
	apu12setcapload( GP_OUTB_APU, APU12_FV, VDS_HIGH_1_Data[0], APU12_30V, APU12_1MA, 1 , APU12_PIN_TO_VI );	
	apu12set( GP_OUTB_APU, APU12_OFF, 0, APU12_30V, APU12_1MA, APU12_PIN_TO_VI);

	apu12setcapload( GP_OUTC_APU, APU12_FVAWG, VDS_HIGH_1_Data[0], APU12_3p6V, APU12_10MA, 1 , APU12_PIN_TO_VI );			
	apu12adcmode( GP_OUTC_APU, APU12_MV, 1 );
	apu12awgselect( GP_OUTC_APU, VDS_HIGH_1 );

	mclkchannel( MCLK_CH0, "GROUP%d, GROUP%d", GP_FF1_QMS, GP_OUTC_APU );
	lwait( 1 MSEC );

	mclkstart( MCLK_SGL, VDS_HIGH_SEQ );
	mclkstop();

	namearray( VDS_CAPT , NAMEARRAY_QMS_DSP, GP_FF1_QMS, 1 );
	namearray( VDS_HIGH_1, NAMEARRAY_APU12AWG, GP_OUTC_APU, 1 );
	//blockread( GP_OUTC_APU, VDS_HIGH_1_PTS );
	namearray( VDS_AWG_MV, NAMEARRAY_APU12ADC, GP_OUTC_APU, 1 );

	duplicate(VDS_AWG_MV, VDS_AWG_MV_DUP, 2, VDS_HIGH_1_PTS);
	subtract(VDS_AWG_MV, VDS_AWG_MV_DUP, VDS_AWG_MV_SLOPE, 1, VDS_HIGH_1_PTS-1);
	scale(VDS_AWG_MV_SLOPE, VDS_AWG_MV_SLOPE, 1, VDS_HIGH_1_PTS-1, 1000);

	//whereat(VDS_AWG_MV_SLOPE, 10, VDS_HIGH_1_PTS-1, -1.0 );
	dspwhereat( VDS_CAPT, VDS_HIGH_1_Regions.ptr[0].start+1, VDS_HIGH_1_Regions.ptr[0].stop+1, 2.0);
	groupgetresults( resultsC, NUM_SITES );

	FOR_EACH_SITE( site )
	{
		if( resultsC[site].value >0 && resultsC[site].value < (VDS_HIGH_1_Regions.ptr[0].stop) )
		{
			Accum[site].start = (int)resultsC[site].value+2;
			Accum[site].stop = (int)resultsC[site].value+2;		
		}
		else
		{
			Accum[site].start = 1;	// set index at a Failure Value
			Accum[site].stop = Accum[site].start;
		}
	}

	groupsetaccumulator	(Accum, NUM_SITES);
	average				(VDS_AWG_MV, USE_ACCUM, USE_ACCUM);
	//average				(VDS_HIGH, USE_ACCUM, USE_ACCUM);
	groupgetresults		(resultsC, NUM_SITES);
	msScaleDataAll		(-1000, resultsC, NUM_SITES);


	dspwhereat( VDS_CAPT, VDS_HIGH_1_Regions.ptr[1].start+1, VDS_HIGH_1_Regions.ptr[1].stop+1, 2.0);
	groupgetresults( resultsC_2, NUM_SITES );

	FOR_EACH_SITE( site )
	{
		if( resultsC_2[site].value >0 && resultsC_2[site].value < (VDS_HIGH_1_Regions.ptr[1].stop) )
		{
			Accum[site].start = (int)resultsC_2[site].value-2;
			Accum[site].stop = (int)resultsC_2[site].value-2;		
		}
		else
		{
			Accum[site].start = 1;	// set index at a Failure Value
			Accum[site].stop = Accum[site].start;
		}
	}

	groupsetaccumulator	(Accum, NUM_SITES);
	average				(VDS_AWG_MV, USE_ACCUM, USE_ACCUM);
	//average				(VDS_HIGH, USE_ACCUM, USE_ACCUM);
	groupgetresults		(resultsC_2, NUM_SITES);
	msScaleDataAll		(-1000, resultsC_2, NUM_SITES);

	FOR_EACH_SITE( site )
	{
		resultsC[site].value+=resultsC_2[site].value;
		resultsC[site].value/=2;

	}


	if (which_plots[OCL_Plots])
		VDS_RAIDE_plot( VDS_CAPT, VDS_AWG_MV, VDS_HIGH_1_PTS, "OUT_C High Side OCP" );

	msLogResultAll		(DSIndex++, resultsC, NUM_SITES);
	if fastBin()	return( msSiteStat( MS_ALL ) );


	//log measured vs target error
	FOR_EACH_SITE( site )
	{
		trim_error[site] = (resultsA[site].value - OCP_HS_target);	// /OCP_HS_target*100;
		msLogResult(site, DSIndex, trim_error[site] );

		trim_error[site] = (resultsB[site].value - OCP_HS_target);	// /OCP_HS_target*100;
		msLogResult(site, DSIndex+1, trim_error[site] );

		trim_error[site] = (resultsC[site].value - OCP_HS_target);	// /OCP_HS_target*100;
		msLogResult(site, DSIndex+2, trim_error[site] );
	}
	DSIndex+=3;
	SetSubTestNumber( SubTestNmbr[DSIndex] );
	if fastBin()	return( msSiteStat( MS_ALL ) );

	////////////////////////////
	//////Translate to Iocp - high side
	////////////////////////////
	if(characterization)
	{
		FOR_EACH_SITE(site)
		{
			Iocp[outA] = resultsA_minVBB[site].value / rdson_global[site][1][src_A];

			if(location == PACKAGETEST && package == LP_20)
				Iocp[outA] *= 1.2;	//scaling factor based on bench-ATE correlation
			else if(location == PACKAGETEST && package == ET_32)
				Iocp[outA] *= 1.25;	//scaling factor based on bench-ATE correlation

			msLogResult(site, DSIndex, Iocp[outA]);
		}
	}
	DSIndex++;
	SetSubTestNumber( SubTestNmbr[DSIndex] );
	if fastBin()	return( msSiteStat( MS_ALL ) );

	FOR_EACH_SITE(site)
	{
		Iocp[outA] = resultsA[site].value / rdson_global[site][1][src_A];

		if(location == PACKAGETEST && package == LP_20)
			Iocp[outA] *= 1.2;	//scaling factor based on bench-ATE correlation
		else if(location == PACKAGETEST && package == ET_32)
			Iocp[outA] *= 1.25;	//scaling factor based on bench-ATE correlation

		msLogResult(site, DSIndex, Iocp[outA]);
	}
	DSIndex++;
	SetSubTestNumber( SubTestNmbr[DSIndex] );
	if fastBin()	return( msSiteStat( MS_ALL ) );

	if(characterization)
	{
		FOR_EACH_SITE(site)
		{
			Iocp[outA] = resultsA_maxVBB[site].value / rdson_global[site][1][src_A];

			if(location == PACKAGETEST && package == LP_20)
				Iocp[outA] *= 1.2;	//scaling factor based on bench-ATE correlation
			else if(location == PACKAGETEST && package == ET_32)
				Iocp[outA] *= 1.25;	//scaling factor based on bench-ATE correlation

			msLogResult(site, DSIndex, Iocp[outA]);
		}
	}
	DSIndex++;
	SetSubTestNumber( SubTestNmbr[DSIndex] );
	if fastBin()	return( msSiteStat( MS_ALL ) );

	FOR_EACH_SITE(site)
	{
		Iocp[outB] = resultsB[site].value / rdson_global[site][1][src_B];

		if(location == PACKAGETEST && package == LP_20)
			Iocp[outB] *= 1.32;	//scaling factor based on bench-ATE correlation
		else if(location == PACKAGETEST && package == ET_32)
			Iocp[outB] *= 1.42;	//scaling factor based on bench-ATE correlation

		msLogResult(site, DSIndex, Iocp[outB]);

		Iocp[outC] = resultsC[site].value / rdson_global[site][1][src_C];

		if(location == PACKAGETEST && package == LP_20)
			Iocp[outC] *= 1.2;	//scaling factor based on bench-ATE correlation
		else if(location == PACKAGETEST && package == ET_32)
			Iocp[outC] *= 1.22;	//scaling factor based on bench-ATE correlation

		msLogResult(site, DSIndex+1, Iocp[outC]);

	}
	DSIndex+=2;
	SetSubTestNumber( SubTestNmbr[DSIndex] );
	if fastBin()	return( msSiteStat( MS_ALL ) );


	mclkchannel( MCLK_CHLOFF, "GROUP%d, GROUP%d", GP_FF1_QMS, GP_OUTC_APU );
	lwait ( 2 MSEC );


	///////////
	//CLEAN UP
	///////////

	//qmsset(GP_TEST_QMS, QMS_OFF, QMS_400KHZ );
	//qmsadcmode(GP_TEST_QMS, QMS_ADC_OFF );

	qmsset(GP_FF1_QMS, QMS_OFF, QMS_100KHZ );
	qmsadcmode(GP_FF1_QMS, QMS_ADC_OFF );

	mclkchannel( MCLK_CHLOFF, "GROUP%d, GROUP%d", GP_FF1_QMS, GP_OUTC_APU );
	lwait( 1 MSEC );

	apu12adcmode( GP_OUTC_APU, APU12_ADC_OFF, 1 );
	apu12setcapload( GP_OUTC_APU, APU12_FV, VDS_LOW_1_Data[0], APU12_30V, APU12_1MA, 1 , APU12_PIN_TO_VI );	
	apu12set( GP_OUTC_APU, APU12_OFF, 0, APU12_30V, APU12_1MA, APU12_PIN_TO_VI);

	apu12set( GP_PU_APU, APU12_OFF, FF1_PU_V, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );

	sp100set ( GP_VCP_SPU, SP_OFF, 0, SP_30V, SP_10MA );

	sp100setcapload( GP_SPU0, SP_FV, 0, SP_100V, SP_100MA, 1 );
	sp100setcapload( GP_SPU0, SP_OFF, 0, SP_100V, SP_100MA, 1 );
	
	//cbitopen ( TEST_TO_NC_OR_PU_K7 );

	mbits.set ( 

				_APU_A_GND_o,
				LO_PIN2_APU_o,

				VBB2_SPU_o,
				VCP_SPU_o,

				VBB2_SPU_LO_o,
				_SPUB_GND_o,

				PULLUP_APU_o,

				OUTA_APU_o,
				OUTB_APU_o,
				OUTC_APU_o,

				BUSA_o,
				BUSB_o,
				LSS1_BUS_o,

				PWM_DCHAN_o,		
				FG_DCHAN_o,

				FF1_QMS_o
				);
	cbitopen( FF1_TO_PULLUP );

	lwait ( 2 MSEC );

	alarmset( ALARM_OVERRANGE, ON );	
	alarmset (  ALARM_CLAMP, ON );

	ocp_test_time = ltime(0);

    return( msSiteStat( MS_ALL ) ); // Return w/status
} // END_ETS_PRGFLOW_FUNC


/*====================================================================================================

FUNCTION:			VDS_RAIDE_plot( char* dataname1, char* dataname2, int awg_pts, const char* title )
				
DESCRIPTION:		Plot RAIDE data, but in this case data2 comes from adc source 

======================================================================================================*/
void VDS_RAIDE_plot( char* dataname1, char* dataname2, int awg_pts, const char* title )
{
	if (which_plots[OCP_Plots])
	{
		dsp_dsptohost( dataname1, dataname1, 1, awg_pts );
		plotoverlaytitles( title, "Time" );
		plotoverlay( dataname1,	ADD_OVERLAY );
		plotoverlay( dataname2,	SHOW_OVERLAY );
	}

}
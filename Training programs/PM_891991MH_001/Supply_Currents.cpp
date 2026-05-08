#include		"includes.h"	
//#include		"PM_891991MH_001_Supply_Currents.h"

// Test Function: Supply_Currents
ETS_PRGFLOW_FUNC Supply_Currents( int DSIndex, LPCTSTR TestLabel )
{
	int _DSIndex = DSIndex;
	char* testName = ConvertTestLabeltoChar(TestLabel);

	CPP_TT_LOGGING_v2(1, 1, _DSIndex,testName); //start TestTime Logging

	//////////////////////////////////////
	// Update test numbering information
	SetTestNumber( TestNmbr[DSIndex] );
    SetSubTestNumber( SubTestNmbr[DSIndex] );

	//resetting Stop On Fail variable
	SetTestMainVariable(STOP_ON_FAIL, SOF_state);

	if (0)        //GetUserSwitch(GP5) )
	{
		lwait(1000 MS);
	}

	int		i, /*j,*/
			n=1,
			site,
			start[] = {481, 1013, 1640, 2742, 3744 },
			stop[] = {501, 1033, 1660, 2762, 3764 };
			

	double	vbb[5] = {VBB_MIN_OPERATE, VBB_MIN, VBB_NOM, VBB_HI_SLEEP, VBB_MAX};
	double	CBootV	=	14.0, 
			vreg	=	14.0;

	RESULTS_STR Ibb_results[NUM_SITES],
				IBRG_results[NUM_SITES],
				IVRG_results[NUM_SITES];

	if( Post_Sup )
	{
		if( ((location == PROBETEST		&& probe_pass == PREBAKE	) ||
			(location == PACKAGETEST	&& temperature != HOT		) ||
			(location == PACKAGETEST	&& limits == CI_LIMITS		)) &&
			!force_trim_pass )
				return		( msSiteStat( MS_ALL ) );	//skip SHOVE testing
	}

	if( stop_on_break )
		lwait(1 );

	if( (location == PROBETEST) /*&& (PrbHardSelect==DIRECTDOCK_2637) */&& Post_Sup ) 
	{
		cbitopen(C35_APU_to_SAL_or_CS2P);
		lwait(3 MS);
	}

	maton(MTX_SPU0H_GP,MTX1_VBRG_GP,FALSE);	// SPU0H to VBRG

	gprclosem(	GPM_UP4_SPU_GP);			// SPU3H to VBB
	lwait(3 MS);
	cbitclose(	C2_APU_to_Sx,
				C4_APU_to_SDO_or_CS3P,
				C47_APU_to_SCK_or_CP2,		// disconnect APUs from SPI
				C31_AMP_INPUTS_to_GND_DIV_or_APU,
				C12_VBRG_to_VBB_or_MTX1,
				C1_APU_to_STR_SDI_SCK_or_CS1M_CS2M_CP2,
				C9_APU_to_CP1_or_VREG,
				C48_DPIN_to_HC_LC,
				C45_DPIN_to_HB_LB,
				C22_DPIN_to_HA_LA,
				C8_DPIN_to_RESET_EN,
				C35_APU_to_SAL_or_CS2P,
				C11_2p2UF_to_BLEEDER_or_VREG );
	lwait(3 MS);

	apu12set( APU_LSSX_GP, APU12_FV, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	apu12set( APU_Sx_GP, APU12_FV, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );

	mask_all_faults();
	Read_Serial( DIAG_0 );
	Read_Serial( DIAG_1 );
	Read_Serial( DIAG_2 );
	Read_Serial( STATUS );

	FOR_EACH_SITE( site )
	{
		payload[site] = 0x080;	
	}
	serial_write( CONFIG_5, payload, CUSTOMER_WRITE );
	
	if( Post_Sup )
	{
		sp100set( SPU3_UP4_VBB_S1_GP, SP_FV, 0.0, SP_100V, SP_10MA );
		sp100set( SPU0_MTX_VBRG_UP1_CA_GP, SP_FV, 0.0, SP_100V, SP_10MA );
		//apu12set( APU15_VREG_CP1_GP, APU12_FV, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
		lwait(25 MS );
		//apu12set( APU15_VREG_CP1_GP, APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
		sp100set( SPU3_UP4_VBB_S1_GP, SP_FV, 0.0, SP_100V, SP_1MA );
		sp100set( SPU0_MTX_VBRG_UP1_CA_GP, SP_FV, 0.0, SP_100V, SP_1MA );
		lwait(7 MS );
	}


	///////////////////////////////////////////
	//	                         H H H
	//	                         A B C  R
	//	                       E |L|L|L S
	//                         N |A|B|C T
	dpinforce("ParallelPins", "0 000000 0", 5.0, DIG_LO, MS_ALL );	// Sleep  
	alarmset	( ALARM_OVERRANGE, OFF );

	// VBB @ 4.5V
	sp100set( SPU3_UP4_VBB_S1_GP, SP_FV, VBB_MIN_OPERATE+0.2, SP_100V, SP_1MA );
	sp100clamp( SPU3_UP4_VBB_S1_GP , SP_NOCLAMP, SP_NOCLAMP, SP_NOCLAMP, SP_NOCLAMP );

	// VBRG @ 4.5V
	sp100set( SPU0_MTX_VBRG_UP1_CA_GP, SP_FV, VBB_MIN_OPERATE+0.2, SP_100V, SP_1MA );

	/*if( Post_Sup )
		lwait(150 MS);*/
	/*if( location == PROBETEST )
		lwait(50 MS );*/

// ********************************************************************************
// *********************                                    ***********************
// *********************   Sleep Mode Bias Currents		    ***********************
// *********************                                    ***********************
// ********************************************************************************
	dspmode( SPU3_UP4_VBB_S1_GP, DSP_SP100, SP100_ION );
	dspmode( SPU0_MTX_VBRG_UP1_CA_GP, DSP_SP100, SP100_ION );
	sp100adcmode( SPU3_UP4_VBB_S1_GP, SP_MV_OFF, SP_MI_10X, 1 );
	sp100adcmode( SPU0_MTX_VBRG_UP1_CA_GP, SP_MV_OFF, SP_MI_10X, 1 );
	//mcumode( MCU_CH0, MCU_CLK, 1000, MCU_CLKA, MCU_TRIGNORMAL, 0.0 ); //need to slow down awg/digitizer to settle down current meas	
	mcuconnect( MCU_CH0, "GROUP%d, GROUP%d", SPU3_UP4_VBB_S1_GP, SPU0_MTX_VBRG_UP1_CA_GP );
	
	sp100set( SPU3_UP4_VBB_S1_GP, SP_FVAWG, VBB_MIN_OPERATE+0.2, SP_100V, SP_1MA ); //orig
	sp100set( SPU0_MTX_VBRG_UP1_CA_GP, SP_FVAWG, VBB_MIN_OPERATE+0.2, SP_100V, SP_1MA ); //orig
	//sp100set( SPU3_UP4_VBB_S1_GP, SP_FVAWG, VBB_MIN_OPERATE+0.2, SP_100V, SP_100MA ); //Coach 
	//sp100set( SPU0_MTX_VBRG_UP1_CA_GP, SP_FVAWG, VBB_MIN_OPERATE+0.2, SP_100V, SP_100MA );//Coach 
	sp100awgselect( SPU3_UP4_VBB_S1_GP, SUP_AWG );
	sp100awgselect( SPU0_MTX_VBRG_UP1_CA_GP, SUP_AWG );
	lwait(2 MS );	
	mcurun( SUP_SEQ, MCU_NODIGITAL, 1 );
	
	namearray ( SUP_AWG, NAMEARRAY_SP100_AWG, SPU3_UP4_VBB_S1_GP, 1 );//Coach
	namearray( "VBB SLEEP", NAMEARRAY_SP100_IADC_DSP, SPU3_UP4_VBB_S1_GP, 1 );
	namearray( "VBRG SLEEP", NAMEARRAY_SP100_IADC_DSP, SPU0_MTX_VBRG_UP1_CA_GP, 1 );
	//namearray( SUP_AWG, NAMEARRAY_SP100_AWG, SPU3_UP4_VBB_S1_GP, 1 );

	for(i = 0; i < 5; i++)	// will be measured for four voltage settings of VBB
	{
	 	dspaverage( "VBB SLEEP", start[i], stop[i] );
	 	groupgetresults( Ibb_results, NUM_SITES);
	 	msScaleDataAll(1E3, Ibb_results, NUM_SITES);
		msLogResultAll(DSIndex++, Ibb_results);
		if(fastBin()) return( msSiteStat( MS_ALL ) );
		
		dspaverage(  "VBRG SLEEP", start[i], stop[i] );
	 	groupgetresults( IBRG_results, NUM_SITES);
	 	msScaleDataAll(1E3, IBRG_results, NUM_SITES);
		msLogResultAll(DSIndex++, IBRG_results);
		if(fastBin()) return( msSiteStat( MS_ALL ) );
		
		if( Post_Sup )
		{
			FOR_EACH_SITE( site )
			{
				ibb_sleep_post[site][i] = Ibb_results[site].value;
				ibrg_sleep_post[site][i] = IBRG_results[site].value;

			}
		}
		else
		{
			FOR_EACH_SITE( site )
			{
				ibb_sleep_pre[site][i] = Ibb_results[site].value;
				ibrg_sleep_pre[site][i] = IBRG_results[site].value;

			}
		}
		
		
	}
	//cbitopen( C9_APU_to_CP1_or_VREG );	 //Coach 
// ********************************************************************************
// *********************                                    ***********************
// *********************   Active Mode Bias Currents		***********************
// *********************                                    ***********************
// ********************************************************************************
	//mcumode( MCU_CH0, MCU_CLK, int(MASTER_CLOCK_FREQ_50MHZ / 66666), MCU_CLKA, MCU_TRIGNORMAL, 0.0 );	//capture at 66kHz to get repeatable results



	sp100set( SPU3_UP4_VBB_S1_GP,	SP_FV, VBB_MIN, SP_100V, SP_100MA );
	sp100set( SPU0_MTX_VBRG_UP1_CA_GP,	SP_FV, VBB_MIN, SP_100V, SP_1MA );
	// bias opamps
	apu12set( APU_CSxP_GP,	APU12_FV, 1.3, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	apu12set( APU_CSxM_GP,	APU12_FV, 0.3, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );

	///////////////////////////////////////////
	//	                         H H H
	//	                         A B C  R
	//	                       E |L|L|L S
	//                         N |A|B|C T
	dpinforce("ParallelPins", "0 000000 1", 5.0, DIG_LO, MS_ALL );	// Wake  
	lwait(3 MS);	

	// Force Vreg to 8V setting
	FOR_EACH_SITE( site )
	{
		payload[site] = VRG_8V | VPT_PHASE_DEFAULT /*| VIO_setting*/;
	}
	serial_write( CONFIG_6, payload, CUSTOMER_WRITE );
	mask_all_faults();
	
	sp100set( SPU3_UP4_VBB_S1_GP, SP_FVAWG, VBB_MIN_OPERATE+0.4, SP_100V, SP_100MA );
	sp100set( SPU0_MTX_VBRG_UP1_CA_GP, SP_FVAWG, VBB_MIN_OPERATE+0.4, SP_100V, SP_1MA );
	sp100awgselect( SPU3_UP4_VBB_S1_GP, SUP_WAKE_AWG );
	sp100awgselect( SPU0_MTX_VBRG_UP1_CA_GP, SUP_AWG );
	sp100adcmode( SPU3_UP4_VBB_S1_GP, SP_MV_OFF, SP_MI_1X, 1 );
	sp100adcmode( SPU0_MTX_VBRG_UP1_CA_GP, SP_MV_OFF, SP_MI_1X, 1 );
	lwait(2 MS );
	mcurun( SUP_WAKE_SEQ, MCU_NODIGITAL, 1 );
		
	namearray( "VBB Wake", NAMEARRAY_SP100_IADC_DSP, SPU3_UP4_VBB_S1_GP, 1 );
	namearray( "VBRG Wake", NAMEARRAY_SP100_IADC_DSP, SPU0_MTX_VBRG_UP1_CA_GP, 1 );
	//namearray( SUP_AWG, NAMEARRAY_SP100_AWG, SPU3_UP4_VBB_S1_GP, 1 );

	for(i = 0; i < 5; i++)	// will be measured for four voltage settings of VBB
	{
	 	dspaverage( "VBB Wake", start[i], stop[i] );
	 	groupgetresults( Ibb_results, NUM_SITES);
		msLogResultAll(DSIndex++, Ibb_results);
		if(fastBin()) return( msSiteStat( MS_ALL ) );
		
		dspaverage(  "VBRG Wake", start[i], stop[i] );
	 	groupgetresults( IBRG_results, NUM_SITES);
	 	msScaleDataAll(1E3, IBRG_results, NUM_SITES);
		msLogResultAll(DSIndex++, IBRG_results);
		if(fastBin()) return( msSiteStat( MS_ALL ) );
		
		if( Post_Sup )
		{
			FOR_EACH_SITE( site )
			{
				ibb_wake_post[site][i] = Ibb_results[site].value;
				ibrg_wake_post[site][i] = IBRG_results[site].value;
			}
		}
		else
		{
			FOR_EACH_SITE( site )
			{
				ibb_wake_pre[site][i] = Ibb_results[site].value;
				ibrg_wake_pre[site][i] = IBRG_results[site].value;
			}
		}
		
		if( !Post_Sup && i == 2 )	//measure LSSx and Sx currents
		{
			/*sp100set( SPU3_UP4_VBB_S1_GP, SP_FV, VBB_NOM, SP_100V, SP_100MA );
			sp100set( SPU0_MTX_VBRG_UP1_CA_GP, SP_FV, VBB_NOM, SP_100V, SP_1MA );
			lwait(1 MS );
			
			apu12mi( APU_LSSX_GP , APU12_MI_1X, 63, 11 );
			groupgetresults( LSSx_pre, NUM_SITES*3 );
			msScaleDataAll(1E3, LSSx_pre, NUM_SITES*3);
		
			for( j=0; j<3; j++ )
			{
				msLogResultAll(DSIndex++, LSSx_pre, NUM_SITES*3, j, 3);
			}
			if(fastBin()) return( msSiteStat( MS_ALL ) );

			apu12mi( APU_Sx_GP , APU12_MI_1X, 252, 11 );
			groupgetresults( Sx_pre, NUM_SITES*3 );				
			msScaleDataAll(1E3, Sx_pre, NUM_SITES*3);
			
			for( j=0; j<3; j++ )
			{
				msLogResultAll(DSIndex++, Sx_pre, NUM_SITES*3, j, 3);
			}	
			if(fastBin()) return( msSiteStat( MS_ALL ) );
			
			sp100set( SPU3_UP4_VBB_S1_GP,	SP_FV, 0.8*VBB_MAX, SP_100V, SP_100MA );
			lwait(1 MS);
			sp100set( SPU3_UP4_VBB_S1_GP,	SP_FV, 0.95*VBB_MAX, SP_100V, SP_100MA );
			sp100set( SPU0_MTX_VBRG_UP1_CA_GP,	SP_FV, 0.9*VBB_MAX, SP_100V, SP_1MA );
			lwait(1 MS);
			sp100set( SPU3_UP4_VBB_S1_GP,	SP_FV, VBB_MAX, SP_100V, SP_100MA );
			sp100set( SPU0_MTX_VBRG_UP1_CA_GP,	SP_FV, VBB_MAX, SP_100V, SP_1MA );*/
			DSIndex+=6;
			SetSubTestNumber(SubTestNmbr[DSIndex]);
		}
		
		
		
	}
	
	apu12set( APU15_VREG_CP1_GP, APU12_FV, 12, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	lwait(2 MS );

	apu12mi( APU15_VREG_CP1_GP, APU12_MI_1X, 63, 11 );
	groupgetresults(IVRG_results, NUM_SITES);
	msLogResultAll(DSIndex++, IVRG_results, NUM_SITES);

	apu12set( APU15_VREG_CP1_GP, APU12_FV, 5.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	lwait(2 MS);
	apu12set( APU15_VREG_CP1_GP, APU12_FV, 0.5, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	lwait(2 MS);
	apu12set( APU15_VREG_CP1_GP, APU12_OFF, 12, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

	if( Post_Sup )
	{
		FOR_EACH_SITE( site )
		{
			ivrg_wake_post[site] = IVRG_results[site].value;
		}
	}
	else
	{
		FOR_EACH_SITE( site )
		{
			ivrg_wake_pre[site] = IVRG_results[site].value;
		}
	}


	if( Post_Sup )
	{
		FOR_EACH_SITE( site )
		{
			msLogResult( site, DSIndex,   ibb_sleep_post[site][0] - ibb_sleep_pre[site][0] );
			msLogResult( site, DSIndex+1, ibrg_sleep_post[site][0] - ibrg_sleep_pre[site][0] );
			msLogResult( site, DSIndex+2, ibb_sleep_post[site][1] - ibb_sleep_pre[site][1] );
			msLogResult( site, DSIndex+3, ibrg_sleep_post[site][1] - ibrg_sleep_pre[site][1] );
			msLogResult( site, DSIndex+4, ibb_sleep_post[site][2] - ibb_sleep_pre[site][2] );
			msLogResult( site, DSIndex+5, ibrg_sleep_post[site][2] - ibrg_sleep_pre[site][2] );
			msLogResult( site, DSIndex+6, ibb_sleep_post[site][3] - ibb_sleep_pre[site][3] );
			msLogResult( site, DSIndex+7, ibrg_sleep_post[site][3] - ibrg_sleep_pre[site][3] );
			msLogResult( site, DSIndex+8, ibb_sleep_post[site][4] - ibb_sleep_pre[site][4] );
			msLogResult( site, DSIndex+9, ibrg_sleep_post[site][4] - ibrg_sleep_pre[site][4] );
			
			msLogResult( site, DSIndex+10, ibb_wake_post[site][0] - ibb_wake_pre[site][0] );
			msLogResult( site, DSIndex+11, ibrg_wake_post[site][0] - ibrg_wake_pre[site][0] );
			msLogResult( site, DSIndex+12, ibb_wake_post[site][1] - ibb_wake_pre[site][1] );
			msLogResult( site, DSIndex+13, ibrg_wake_post[site][1] - ibrg_wake_pre[site][1] );
			msLogResult( site, DSIndex+14, ibb_wake_post[site][2] - ibb_wake_pre[site][2] );
			msLogResult( site, DSIndex+15, ibrg_wake_post[site][2] - ibrg_wake_pre[site][2] );
			msLogResult( site, DSIndex+16, ibb_wake_post[site][3] - ibb_wake_pre[site][3] );
			msLogResult( site, DSIndex+17, ibrg_wake_post[site][3] - ibrg_wake_pre[site][3] );
			msLogResult( site, DSIndex+18, ibb_wake_post[site][4] - ibb_wake_pre[site][4] );
			msLogResult( site, DSIndex+19, ibrg_wake_post[site][4] - ibrg_wake_pre[site][4] );

			msLogResult( site, DSIndex+20, ivrg_wake_post[site] - ivrg_wake_pre[site] );

		}
		DSIndex+=21;
	}

	// Spike Analysis -  18 Feb 2026
	// SCL positive
	/// Redduced Vbrg/Vbb before putting the device into sleep mode 
	sp100set( SPU3_UP4_VBB_S1_GP,	SP_FV, VBB_MIN_OPERATE, SP_100V, SP_100MA );
	sp100set( SPU0_MTX_VBRG_UP1_CA_GP,	SP_FV, VBB_MIN_OPERATE, SP_100V, SP_1MA );

	dspmode( SPU3_UP4_VBB_S1_GP, DSP_SP100, SP100_OFF );
	dspmode( SPU0_MTX_VBRG_UP1_CA_GP, DSP_SP100, SP100_OFF );
	sp100adcmode( SPU3_UP4_VBB_S1_GP, SP_MV_OFF, SP_MI_OFF, 1 );
	sp100adcmode( SPU0_MTX_VBRG_UP1_CA_GP, SP_MV_OFF, SP_MI_OFF, 1 );
	mcuconnect( MCU_CHLOFF, "GROUP%d, GROUP%d", SPU3_UP4_VBB_S1_GP, SPU0_MTX_VBRG_UP1_CA_GP );

	//// ch0 100KHz for AWG Patterns
	mcumode( MCU_CH0, MCU_CLK, int(MASTER_CLOCK_FREQ_50MHZ / 100000), MCU_CLKA, MCU_TRIGNORMAL, 0.0 );

	///////////////////////////////////////////////////////////
	// Cleanup
	///////////////////////////////////////////////////////////

	///////////////////////////////////////////
	//	                         H H H
	//	                         A B C  R
	//	                       E |L|L|L S
	//                         N |A|B|C T
	dpinforce("ParallelPins", "0 000000 0", DIG_HI, DIG_LO, MS_ALL );	// Sleep  
	lwait(2 MS);
	
	alarmset	( ALARM_OVERRANGE, OFF );

	//sp100set( SPU3_UP4_VBB_S1_GP,	SP_FV, VBB_MIN_OPERATE, SP_100V, SP_100MA );
	//sp100set( SPU0_MTX_VBRG_UP1_CA_GP,	SP_FV, VBB_MIN_OPERATE, SP_100V, SP_1MA );
	// bias opamps
	apu12set( APU_CSxP_GP,	APU12_FV, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	apu12set( APU_CSxM_GP,	APU12_FV, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );

	sp100set( SPU3_UP4_VBB_S1_GP,	SP_OFF, VBB_MIN_OPERATE, SP_100V, SP_100MA );
	sp100set( SPU0_MTX_VBRG_UP1_CA_GP,	SP_OFF, VBB_MIN_OPERATE, SP_100V, SP_1MA );
	// bias opamps
	apu12set( APU_CSxP_GP,	APU12_OFF, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	apu12set( APU_CSxM_GP,	APU12_OFF, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	
	apu12set( APU_LSSX_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	apu12set( APU_Sx_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );


	matoff(MTX_SPU0H_GP,MTX1_VBRG_GP,FALSE);	// SPU0H to VBRG

	cbitopen( C12_VBRG_to_VBB_or_MTX1,
				C35_APU_to_SAL_or_CS2P);

	cbitclose(	C10_CSxM_to_AGND_or_APU,
				C57_Sx_to_PGND,				//Sx to gnd);
				C58_LSSx_to_PGND);			//LSSx to gnd
	lwait(3 MS);
	if(Post_Sup == TRUE)
		Post_Sup = FALSE;
	else
		Post_Sup = TRUE;

	CPP_TT_LOGGING_v2(1, 0, _DSIndex, testName); //stop TestTime Logging
	delete[] testName; testName = NULL; // Good practice to prevent dangling pointers.
	
	return( msSiteStat( MS_ALL ) ); // Return w/status   End of Bias Current
} // END_ETS_PRGFLOW_FUNC


// Test Function: Supply_Gate_post
ETS_PRGFLOW_FUNC Supply_Gate_post( int DSIndex, LPCTSTR TestLabel )
{
    //int j/*, site*/;
    
	return		( msSiteStat( MS_ALL ) );
	//////////////////////////////////////
    // Update test numbering information
    SetTestNumber( TestNmbr[DSIndex] );
    SetSubTestNumber( SubTestNmbr[DSIndex] );
    
 //   ///////////////////////////////////////////
	////	                         H H H
	////	                         A B C  R
	////	                       E |L|L|L S
	////                         N |A|B|C T
	//dpinforce("ParallelPins", "0 000000 0", DIG_HI, DIG_LO, MS_ALL );	// Wake  
 //   lwait(1 MS );
 //   
 //   cbitopen( C57_Sx_to_PGND,	
	//		  C58_LSSx_to_PGND );
	//	

	//cbitopen(	C26_BUFFER_OUTPUT_MUX,
	//			C28_20X_DIVIDER_to_P_or_BYPASSED,
	//			C36_BUFFER_OUTPUT_MUX );

	//cbitclose( C2_APU_to_Sx );
	//
	//lwait(2 MS );
	//
	//apu12set( APU_LSSX_GP, APU12_FV, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	//apu12set( APU_Sx_GP, APU12_FV, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	//
	/////////////////////////////////////////////
	////	                         H H H
	////	                         A B C  R
	////	                       E |L|L|L S
	////                         N |A|B|C T
	//dpinforce("ParallelPins", "0 000000 1", DIG_HI, DIG_LO, MS_ALL );	// Wake  
	//lwait(25 MS);
	//
	//apu12mi( APU_LSSX_GP , APU12_MI_1X, 63, 11 );
	//groupgetresults( LSSx_post, NUM_SITES*3 );
	//msScaleDataAll(1E3, LSSx_post, NUM_SITES*3);

	//for( j=0; j<3; j++ )
	//{
	//	msLogResultAll(DSIndex++, LSSx_post, NUM_SITES*3, j, 3);
	//}
	//if(fastBin()) return( msSiteStat( MS_ALL ) );


	//apu12mi( APU_Sx_GP , APU12_MI_1X, 63, 11 );
	//groupgetresults( Sx_post, NUM_SITES*3 );				
	//msScaleDataAll(1E3, Sx_post, NUM_SITES*3);

	//for( j=0; j<3; j++ )
	//{
	//	msLogResultAll(DSIndex++, Sx_post, NUM_SITES*3, j, 3);
	//}	
 //	if(fastBin()) return( msSiteStat( MS_ALL ) );

 //   ///////////////////////////////////////////
	////	                         H H H
	////	                         A B C  R
	////	                       E |L|L|L S
	////                         N |A|B|C T
	//dpinforce("ParallelPins", "0 000000 0", DIG_HI, DIG_LO, MS_ALL );	// Wake  
 //   lwait(1 MS );
 //
 //	apu12set( APU_LSSX_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	//apu12set( APU_Sx_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
 //	lwait(2 MS );
 // 
 //   cbitclose( C57_Sx_to_PGND,	
	//		  C58_LSSx_to_PGND );
	//		  
	//cbitopen( C2_APU_to_Sx );
	//
	//for( j=0; j<3; j++ )
	//{
	//	FOR_EACH_SITE( site )
	//	{
	//		msLogResult( site, DSIndex, LSSx_post[site*3+j].value - LSSx_pre[site*3].value );
	//	}
	//	DSIndex++;
	//}	
	//if(fastBin()) return( msSiteStat( MS_ALL ) );
	//
	//for( j=0; j<3; j++ )
	//{
	//	FOR_EACH_SITE( site )
	//	{
	//		msLogResult( site, DSIndex, Sx_post[site*3+j].value - Sx_pre[site*3].value );
	//	}
	//	DSIndex++;
	//}	
	  
    return( msSiteStat( MS_ALL ) ); // Return w/status
} // END_ETS_PRGFLOW_FUNC

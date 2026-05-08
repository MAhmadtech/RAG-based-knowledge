#include		"includes.h"

// Test Function: In_Logic_Cur
ETS_PRGFLOW_FUNC In_Logic_Cur( int DSIndex, LPCTSTR TestLabel )
{
	int _DSIndex = DSIndex;
	char* testName = ConvertTestLabeltoChar(TestLabel);

	CPP_TT_LOGGING_v2(1, 1, _DSIndex,testName); //start TestTime Logging

	if( stop_on_break )
		lwait(1 );

	RESULTS_STR	results_0V[NUM_SITES*11],
				results_0V_STR[NUM_SITES],
				results_5V[NUM_SITES*11],
				results_50V[NUM_SITES*8],
				results[NUM_SITES];

	int i, site;

	double		resistance[NUM_SITES][11];

	SetTestNumber( TestNmbr[DSIndex] );
    SetSubTestNumber( SubTestNmbr[DSIndex] );

	if (0)        //GetUserSwitch(GP5) )
	{
		lwait(1000 MS);
	}

	///////////////////////////////////////////
	//	                         H H H
	//	                         A B C  R
	//	                       E |L|L|L S
	//                         N |A|B|C T
	dpinforce("ParallelPins", "- ------ 1", 5.0, DIG_LO, MS_ALL ); 	//don't know what VIO is programmed yet, assume 5.0V
	lwait(20 MS );

	Read_Serial( STATUS );
	Read_Serial( STATUS );
	//FOR_EACH_SITE( site )
	//{
	//	payload[site] = VRG_8V | VPT_PHASE_DEFAULT /*| VIO_setting*/;	//set VIO to CAS level
	//}
	//serial_write( CONFIG_6, payload, CUSTOMER_WRITE, MCU_NOANALOG );

	//lwait(1 MS );
	///////////////////////////////////////////
	//	                         H H H
	//	                         A B C  R
	//	                       E |L|L|L S
	//                         N |A|B|C T
	dpinforce("ParallelPins", "- ------ -", DIG_HI, DIG_LO, MS_ALL ); 	
	lwait(100 );
	
	gprclosem(	GPM_UP4_SPU_GP);			// SPU3H to VBB

	cbitopen(	C1_APU_to_STR_SDI_SCK_or_CS1M_CS2M_CP2 );	//disconnect DPINs to Reset, Enable, Hx, and Lx
	cbitclose(	C38_MPUHL_QMS_to_MTX );
	lwait(3 MS);

	cbitopen(	C48_DPIN_to_HC_LC,
				C45_DPIN_to_HB_LB,
				C22_DPIN_to_HA_LA,
				C8_DPIN_to_RESET_EN,
				/*C4_APU_to_SDO_or_CS3P,*/
				C47_APU_to_SCK_or_CP2 );		// connect APUs to SPI

	cbitclose(	C3_APU0to11LFS_to_AGND_DGS_or_MPUHFS ); //float APU0-11L on MPU
	lwait(3 MS);

	sp100setcapload(SPU3_UP4_VBB_S1_GP, SP_FV, VBB_MAX, SP_100V, SP_100MA, 5);

	mpuset( MPU_GP , MPU_FV_LO_CHAN, MPU_120V_4MA, 0.0, 0.004, -0.004 );
	apu12set( APU_I_LGC_GP, APU12_FV, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	lwait(1 MS );

	apu12mi( APU_I_LGC_GP, APU12_MI_1X, 21, 10 );
	groupgetresults( results_0V, NUM_SITES*11 );
	msScaleDataAll( 1E3, results_0V, NUM_SITES*11 );
	for(i=0;i<11;i++)
		msLogResultAll( DSIndex++, results_0V , NUM_SITES*11, i, 11 );
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	//apu12set( APU_I_LGC_GP, APU12_OFF, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );

	//cbitclose(	C1_APU_to_STR_SDI_SCK_or_CS1M_CS2M_CP2/*,
	//			C4_APU_to_SDO_or_CS3P*/ );		// connect APUs to SPI
	//lwait(2 MS );
	
	//apu12set( APU_I_LGC_GP, APU12_FV, DIG_HI, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	//apu12set( APU17_STR_CS1M_GP, APU12_OFF, DIG_HI, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	//apu12set( APU19_SCK_CP2_GP, APU12_OFF, DIG_HI, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	//apu12set( APU20_SDI_CS2M_GP, APU12_OFF, DIG_HI, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );

	//lwait(3 MS );
	//
	//FOR_EACH_SITE( site )
	//{
	//	payload[site] = VRG_11V | VPT_PHASE_DEFAULT /*| VIO_setting*/;	//set VIO to CAS level
	//}
	//serial_write( CONFIG_6, payload, CUSTOMER_WRITE, MCU_NOANALOG );

	//apu12set( APU17_STR_CS1M_GP, APU12_FV,  0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	//apu12set( APU19_SCK_CP2_GP, APU12_FV, DIG_HI, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	//apu12set( APU20_SDI_CS2M_GP, APU12_FV, DIG_HI, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );

	apu12set( APU_I_LGC_GP, APU12_FV, DIG_HI, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	lwait(1 MS );

	apu12set( APU17_STR_CS1M_GP, APU12_FV, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	lwait(3 MS );

	apu12mi( APU17_STR_CS1M_GP, APU12_MI_1X, 21, 10 );
	groupgetresults( results_0V_STR, NUM_SITES );
	msScaleDataAll( 1E3, results_0V_STR, NUM_SITES );
	msLogResultAll( DSIndex++, results_0V_STR );
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	cbitclose(	C1_APU_to_STR_SDI_SCK_or_CS1M_CS2M_CP2/*,
				C4_APU_to_SDO_or_CS3P*/ );		// connect APUs to SPI
	lwait(3 MS );
	
	//apu12set( APU_I_LGC_GP, APU12_FV, DIG_HI, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	//apu12set( APU17_STR_CS1M_GP, APU12_OFF, DIG_HI, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	//apu12set( APU19_SCK_CP2_GP, APU12_OFF, DIG_HI, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	//apu12set( APU20_SDI_CS2M_GP, APU12_OFF, DIG_HI, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );

	//lwait(1 MS );
	//
	//FOR_EACH_SITE( site )
	//{
	//	payload[site] = VRG_8V | VPT_PHASE_DEFAULT /*| VIO_setting*/;	//set VIO to CAS level
	//}
	//serial_write( CONFIG_6, payload, CUSTOMER_WRITE, MCU_NOANALOG );

	//apu12set( APU17_STR_CS1M_GP, APU12_FV, DIG_HI, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	//apu12set( APU19_SCK_CP2_GP, APU12_FV, DIG_HI, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	//apu12set( APU20_SDI_CS2M_GP, APU12_FV, DIG_HI, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );

	//apu12set( APU_I_LGC_GP, APU12_FV, DIG_HI, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	lwait(1 MS );

	cbitopen(	C1_APU_to_STR_SDI_SCK_or_CS1M_CS2M_CP2);		// connect APUs to SPI
	lwait(3 MS);

	apu12set( APU17_STR_CS1M_GP, APU12_FV, DIG_HI, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	lwait(15 MS );

	apu12mi( APU_I_LGC_GP, APU12_MI_1X, 21, 10 );
	groupgetresults( results_5V, NUM_SITES*11 );
	msScaleDataAll( 1E3, results_5V, NUM_SITES*11 );
	for(i=0;i<11;i++)
		msLogResultAll( DSIndex++, results_5V , NUM_SITES*11, i, 11 );
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	FOR_EACH_SITE( site )
	{
		for(i=0;i<11;i++)	
		{
			if( i==0 )
				resistance[site][i] = DIG_HI / (-1*results_0V_STR[site].value);
			else
				resistance[site][i] = DIG_HI / (results_5V[i+site*11].value - results_0V[i+site*11].value );

			resistance[site][i]*=1E3;
			msLogResult( site, DSIndex+i, resistance[site][i] );
		}
	}
	DSIndex+=11;

	if(fastBin()) return( msSiteStat( MS_ALL ) );

	apu12setcapload( APU_I_LGC_GP, APU12_FV, 0.0, APU12_10V, APU12_1MA, 2, APU12_PIN_TO_VI );
	
	for( i=1; i<=10; i++ )
	{
		mpuset( MPU_GP , MPU_FV_LO_CHAN, MPU_120V_4MA, i*5, 0.004, -0.004 );
		lwait(100 );
	}
	
	lwait(3 MS );
	mpumv( MPU_GP, 21, 10 );

	groupgetresults( results, NUM_SITES);

	apu12mi( APU_I_LGC_50V_GP, APU12_MI_1X, 21, 10 );
	groupgetresults( results_50V, NUM_SITES*8 );
	msScaleDataAll( 1E3, results_50V, NUM_SITES*8 );
	for(i=0;i<8;i++)
	{
		FOR_EACH_SITE( site )
		{
			if( results[site].value < 49 )
			//if(0)
			{
				results_50V[0 + site*8].value = -9;	//if MPU doesn't reach 50V fail 
				results_50V[1 + site*8].value = -9;	//if MPU doesn't reach 50V fail 
				results_50V[2 + site*8].value = -9;	//if MPU doesn't reach 50V fail 
				results_50V[3 + site*8].value = -9;	//if MPU doesn't reach 50V fail 
				results_50V[4 + site*8].value = -9;	//if MPU doesn't reach 50V fail 
				results_50V[5 + site*8].value = -9;	//if MPU doesn't reach 50V fail 
				results_50V[6 + site*8].value = -9;	//if MPU doesn't reach 50V fail 
				results_50V[7 + site*8].value = -9;	//if MPU doesn't reach 50V fail 
			}
		}
		
		msLogResultAll( DSIndex++, results_50V , NUM_SITES*8, i, 8 );
	}
	if(fastBin()) return( msSiteStat( MS_ALL ) );
	
	for( i=9; i>=0; i-- )
	{
		mpuset( MPU_GP , MPU_FV_LO_CHAN, MPU_120V_4MA, i*5, 0.004, -0.004 );
		lwait(100 );
	}	
	
	mpuset( MPU_GP , MPU_FV_LO_CHAN, MPU_120V_4MA, 0.0, 0.004, -0.004 );
	apu12set( APU_I_LGC_GP, APU12_FV, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	lwait(1 MS );
	mpuset( MPU_GP , MPU_OFF, MPU_120V_4MA, 0.0, 0.004, -0.004 );
	apu12set( APU_I_LGC_GP, APU12_OFF, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );

	sp100setcapload(SPU3_UP4_VBB_S1_GP, SP_OFF, VBB_NOM, SP_100V, SP_100MA, 5);
	lwait(10 MS);
	//Read_Serial( STATUS );

	cbitclose(	C10_CSxM_to_AGND_or_APU,
				C4_APU_to_SDO_or_CS3P,
				C47_APU_to_SCK_or_CP2 ); 		// disconnect APUs to SPI

	cbitclose(	C1_APU_to_STR_SDI_SCK_or_CS1M_CS2M_CP2 );
	cbitopen(	C38_MPUHL_QMS_to_MTX, C31_AMP_INPUTS_to_GND_DIV_or_APU );
	lwait(3 MS);

	cbitclose(	C28_20X_DIVIDER_to_P_or_BYPASSED,
				C48_DPIN_to_HC_LC,
				C45_DPIN_to_HB_LB,
				C22_DPIN_to_HA_LA,
				C8_DPIN_to_RESET_EN );
	cbitopen(	C3_APU0to11LFS_to_AGND_DGS_or_MPUHFS ); //float APU0-11L on MPU
	lwait(3 MS);

	CPP_TT_LOGGING_v2(1, 0, _DSIndex, testName); //stop TestTime Logging
	delete[] testName; testName = NULL; // Good practice to prevent dangling pointers.

	return( msSiteStat( MS_ALL ) ); // Return w/status
} // END_ETS_PRGFLOW_FUNC

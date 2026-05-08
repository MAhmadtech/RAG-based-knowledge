#include		"includes.h"	
#include		"Scan.h"	

// Test Function: Scan
ETS_PRGFLOW_FUNC Scan( int DSIndex, LPCTSTR TestLabel )
{
	int _DSIndex = DSIndex;
	char* testName = ConvertTestLabeltoChar(TestLabel);

	if( location == PROBETEST && probe_pass == PREBAKE)
		return		( msSiteStat( MS_ALL ) );

	if( (location == PACKAGETEST && temperature == ROOM && limits == FT_LIMITS) &&
		!force_trim_pass )
		return		( msSiteStat( MS_ALL ) );

	CPP_TT_LOGGING_v2(1, 1, _DSIndex,testName); //start TestTime Logging

	//////////////////////////////////////
	// Update test numbering information
	SetTestNumber( TestNmbr[DSIndex] );
    SetSubTestNumber( SubTestNmbr[DSIndex] );
	
	if (0)        //GetUserSwitch(GP5) )
	{
		lwait(1000 MS);
	}

	if( stop_on_break )
		lwait(1 );

	DPIN_FAILSTR	FailData[5];
	RESULTS_STR		//Offset[NUM_SITES], 
					//Reading[NUM_SITES], 
					//IDDq_SR[NUM_SITES], 
					Zero_Current[NUM_SITES], 
					IDDq_V[NUM_SITES], 
					Cal_V[NUM_SITES], 
					//IDDq_nA[NUM_SITES],
					IDDq_Cal_Res[NUM_SITES];

	int				dss_divider, i, j, site, num_fails,  
					QMS_list[] = { 0, 1, 4, 5 }, start, stop, /*num_runs, */ num_meas;//, enable_shove_delta;

	char			sequence[50];//, data_name[75];

	double			resistor, leakage, IDDq_Delta[NUM_SITES*10];
	bool			shove;

	//if( (location == PROBETEST		&& probe_pass == PREBAKE	) ||
	//	(location == PACKAGETEST	&& temperature != HOT		) ||
	//	(location == PACKAGETEST	&& limits == CI_LIMITS		)	)
	//{
	//	if( !Post_Scan )
	//	{
	//		Post_Scan = TRUE;
	//		return		( msSiteStat( MS_ALL ) );	//skip SHOVE testing
	//	}
	//	enable_shove_delta = 0;
	//}
	//else
	//{
	//	enable_shove_delta = 1;
	//}

	if( Post_Scan )
	{
		num_meas = 20;
		shove = false;
	}
	else
	{
		num_meas = 10;
		shove = true;
	}	

	if( temperature == HOT )
		resistor = 2000; //2K Ohm (ACA)
	else if ( temperature == ROOM )
		resistor = 2000; //2K Ohm (ACA)
	else if ( temperature == COLD )
		resistor = 2800000; //2.8Meg Ohm (ACA)

	//cbitclose(	C51_QMS_MUX	);		
	lwait(1 MS);	// Let things settle
	
	mcutimeout( 2000000 );
	////////////////////////////////////////////////////////
	// Set the target frequency from Cadence
	//if( location == PACKAGETEST )
	//{
	//	cbitclose( C34_SDO_to_QMS_DPIN_or_DPIN_via_BUFFER );
		dss_divider = (int)(MASTER_CLOCK_FREQ_50MHZ/(FREQ_5MHZ));	
	//}
	//else
	//{
	//	if( PrbHardSelect==CANTILEVELER_2508 )
	//		dss_divider = (int)(MASTER_CLOCK_FREQ_50MHZ/(FREQ_1MHZ));	//need to back off for now, need to add a buffer to SDO
	//	else
	//		dss_divider = (int)(MASTER_CLOCK_FREQ_50MHZ/(FREQ_5MHZ));	// trial w/ vertical card J. Butland
	//}

	dpinperiod( dss_divider );
	dpinlevel( DP13_GHX, NULL, DIG_HI, DIG_LO, RCV_HI, RCV_LO, MS_ALL );
	dpinlevel( DP14_GLX_SBL, NULL, DIG_HI, DIG_LO, RCV_HI, RCV_LO, MS_ALL );

	sp100setcapload( SPU3_UP4_VBB_S1_GP, SP_FV, 0.0, SP_100V, SP_100MA, 2 );
	lwait(5 MS);	//PLL and VBB settling
	
	cbitopen(	C10_CSxM_to_AGND_or_APU);
	lwait(3 MS);

	cbitclose(	C34_SDO_to_QMS_DPIN_or_DPIN_via_BUFFER,
				C4_APU_to_SDO_or_CS3P,
				C0_APU_to_DIAG_or_CS1P,
				C6_APU_to_RESET_or_CS1O_and_APU_to_EN_or_CS2O,
				C35_APU_to_SAL_or_CS2P,
				C37_APU_to_SBL_or_CS3O,
				C39_APU_to_SCL_or_CS3M,
				C7_2p2UF_to_BLEEDER_or_VBB,
				//C11_2p2UF_to_BLEEDER_or_VREG,
				C44_DPIN_to_GHx_GLx_CSAMP_or_SAL_SBL_SCL ); 
	lwait(3 MS);
	cbitclose(	C31_AMP_INPUTS_to_GND_DIV_or_APU,
				C51_QMS_MUX,
				C57_Sx_to_PGND /*Rluo edit*/ );
	lwait(3 MS);

	gprclosek(	18,
				GPK17_DPU13_SAL_COMP );

	lwait(3 MS );

	qmsset(QMS0_GP, QMS_2V, QMS_4MHZ );
	qmspedestal( QMS0_GP, QMS_PED_ON, 1.9, QMS_0p9X );	//-0.1V to 3.9V Range of QMS


	//////////////////////////////////////
	// Power-up the DUT
	sp100setcapload( SPU3_UP4_VBB_S1_GP, SP_FV, 12, SP_30V, SP_100MA, 2 );
	apu12set(APU15_VREG_CP1_GP, APU12_FV, 15, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );
	lwait(3 MS);
	///////////////////////////////////////////
	//	                         H H H
	//	                         A B C  R
	//	                       E |L|L|L S
	//                         N |A|B|C T
	dpinforce("ParallelPins", "- ------ 1", DIG_HI, DIG_LO, MS_ALL );	
	dpinforce("DP13_GHX", "1", 2.0, DIG_LO, MS_ALL );
	lwait(1 MS );

	FOR_EACH_SITE( site )
	{
		payload[site] = VRG_11V;	//set VIO to CAS level
	}
	serial_write( CONFIG_6, payload, CUSTOMER_WRITE, MCU_NOANALOG );
	/*********************** Use testmode*********************/
	//Testmode Access
	cbitopen(	C1_APU_to_STR_SDI_SCK_or_CS1M_CS2M_CP2 );
	lwait(3 MS);

	apu12set( APU20_SDI_CS2M_GP , APU12_FV, V_TM, APU_10V, APU_100MA, PIN_TO_VI );
	lwait(5 MS);

	apu12set( APU20_SDI_CS2M_GP , APU12_FV, 0, APU_10V, APU_10MA, PIN_TO_VI );
	lwait(1 MS); 
	
	apu12set( APU20_SDI_CS2M_GP , APU12_OFF, 0, APU_10V, APU_10MA, PIN_TO_VI );

	cbitclose( C1_APU_to_STR_SDI_SCK_or_CS1M_CS2M_CP2 );
	lwait(3 MS);

	Test_Mode_Key();	// unlock the test mode registers

	//if( temperature == COLD )	
	//	num_runs = STATIC_NOMINAL_VOLTAGE;	//don't run IDDq at COLD
	//else
	//	num_runs = IDDQ_NOMINAL_VOLTAGE;

	//if( !Post_Scan )
	//	num_runs = IDDQ_SHOVE_TEST;

	////////////////////////////////////////////////////////////////
	/*************************Integrity****************************/
	////////////////////////////////////////////////////////////////

	FOR_EACH_SITE( site )
	{
		payload[site] = 0x0000 | tm_uvlo; //tm_gvs3[0], default 3.2V;
	}
	serial_write( TM_R30, payload, TEST_WRITE );

	FOR_EACH_SITE( site )
	{
		payload[site] = scan_mode;		//Scan mode for integrityy
	}
	serial_write( TM_R31, payload, TEST_WRITE );

	sprintf( sequence, "Scan_Integrity_new" );

	mcurun		(/*DEBUG_SEG*/MCU_NOANALOG, sequence); //run pattern		
	
	FOR_EACH_SITE(site)
	{
		num_fails = dpingetfaildata( DP4_SDO, FailData, 1, site ); //Fail count in first scan chain
		msLogResult(site, DSIndex, num_fails);
		num_fails = dpingetfaildata( DP15_CSAMP_SDO2, FailData, 1, site); //Fail count in sceond scan chain
		msLogResult(site, DSIndex+1, num_fails);
	}
	DSIndex+=2;  
	SetSubTestNumber( SubTestNmbr[DSIndex] );
	if(fastBin()) return( msSiteStat( MS_ALL ) );
	lwait(3 MS);

	/**********************End of Integrity***********************/
	
	if(Post_Scan)
	{
		///////////////////////////////////////////////////////////////
		/**********************Static Scan****************************/
		///////////////////////////////////////////////////////////////
		//if(temperature == ROOM)
		if(temperature == HOT)//move to HOT
		{
			sprintf( sequence, "Scan_Static_New" );
			mcurun		(/*DEBUG_SEG*/MCU_NOANALOG, sequence); //run pattern		

			FOR_EACH_SITE(site)
			{
				num_fails = dpingetfaildata( DP4_SDO, FailData, 1, site ); //Fail count in first scan chain
				msLogResult(site, DSIndex, num_fails);
				num_fails = dpingetfaildata( DP15_CSAMP_SDO2, FailData, 1, site); //Fail count in sceond scan chain
				msLogResult(site, DSIndex+1, num_fails);
			}

		}
		DSIndex+=2;  
		SetSubTestNumber( SubTestNmbr[DSIndex] );
		if(fastBin()) return( msSiteStat( MS_ALL ) );

		/***********************End of Static Scan********************/
		

		/*************************Power Cycle*****************************/
		///////////////////////////////////////////
		//	                         H H H
		//	                         A B C  R
		//	                       E |L|L|L S
		//                         N |A|B|C T
		dpinforce("ParallelPins", "- ------ 0", DIG_HI, DIG_LO, MS_ALL );
		lwait(1 MS );
		sp100setcapload( SPU3_UP4_VBB_S1_GP, SP_FV, 0.0, SP_100V, SP_100MA, 2 ); // Power-off
		lwait(1 MS);
		sp100setcapload( SPU3_UP4_VBB_S1_GP, SP_FV, VBB_NOM, SP_30V, SP_100MA, 2 ); // Power-up
		lwait(3 MS);

		/////////////////////////////////////////////////////////////////
		/*********************Dynamic Scan******************************/
		/////////////////////////////////////////////////////////////////

		///////////////////////////////////////////
		//	                         H H H
		//	                         A B C  R
		//	                       E |L|L|L S
		//                         N |A|B|C T
		dpinforce("ParallelPins", "- ------ 1", DIG_HI, DIG_LO, MS_ALL );
		lwait(1 MS );

		FOR_EACH_SITE( site )
		{
			payload[site] = VRG_8V;	//set VIO to CAS level
		}
		serial_write( CONFIG_6, payload, CUSTOMER_WRITE, MCU_NOANALOG );
		/*********************** Use testmode*********************/
		//Testmode Access
		cbitopen(	C1_APU_to_STR_SDI_SCK_or_CS1M_CS2M_CP2 );
		lwait(3 MS);

		apu12set( APU20_SDI_CS2M_GP , APU12_FV, V_TM, APU_10V, APU_10MA, PIN_TO_VI );
		lwait(5 MS);

		apu12set( APU20_SDI_CS2M_GP , APU12_FV, 0, APU_10V, APU_10MA, PIN_TO_VI );
		lwait(1 MS); 
		
		apu12set( APU20_SDI_CS2M_GP , APU12_OFF, 0, APU_10V, APU_10MA, PIN_TO_VI );

		cbitclose( C1_APU_to_STR_SDI_SCK_or_CS1M_CS2M_CP2 );
		lwait(3 MS);

		Test_Mode_Key();	// unlock the test mode registers

		/**********************Scan Setup*************************/

		FOR_EACH_SITE( site )
		{
			payload[site] = trim_bypass0;	//Enable trim simulations		
		}
		serial_write( TM_R10, payload, TEST_WRITE );

		FOR_EACH_SITE( site )
		{
			payload[site] = part_data[site].OSC_code<<1 | (part_data[site].VBG_trim & 0x0001)<<8;	//shift left account for parity bit
		}
		serial_write( TM_R4, payload, TEST_WRITE );

		FOR_EACH_SITE(site)
		{
			payload[site] = (part_data[site].VBG_trim & 0x0006);
		}
		serial_write( TM_R5, payload, TEST_WRITE );
		
		FOR_EACH_SITE( site )
		{
			payload[site] = 0x0000; //tm_gvs3[0], default 3.2V;
		}
		serial_write( TM_R30, payload, TEST_WRITE );

		FOR_EACH_SITE( site )
		{
			payload[site] = scan_mode | scan_dly_mode | scan_los_en;
		}
		serial_write( TM_R31, payload, TEST_WRITE );

		sprintf( sequence, "Dynamic_Scan" );
		mcurun		(/*DEBUG_SEG*/MCU_NOANALOG, sequence); //run pattern	

		FOR_EACH_SITE(site)
		{
			num_fails = dpingetfaildata( DP4_SDO, FailData, 1, site ); //Fail count in first scan chain
			msLogResult(site, DSIndex, num_fails);
			num_fails = dpingetfaildata( DP15_CSAMP_SDO2, FailData, 1, site); //Fail count in sceond scan chain
			msLogResult(site, DSIndex+1, num_fails);
		}

		DSIndex+=2;  
		SetSubTestNumber( SubTestNmbr[DSIndex] );
		if(fastBin()) return( msSiteStat( MS_ALL ) );

		/***********************End of Dynamic Scan********************/
	}
	else
	{
		DSIndex+=4;  
		SetSubTestNumber( SubTestNmbr[DSIndex] );
	}

	/***********************Power Cycle*****************************/
	///////////////////////////////////////////
	//	                         H H H
	//	                         A B C  R
	//	                       E |L|L|L S
	//                         N |A|B|C T
	dpinforce("ParallelPins", "- ------ 0", DIG_HI, DIG_LO, MS_ALL );
	lwait(1 MS );
	sp100setcapload( SPU3_UP4_VBB_S1_GP, SP_FV, 0.0, SP_100V, SP_100MA, 2 ); // Power-off
	lwait(1 MS);
	sp100setcapload( SPU3_UP4_VBB_S1_GP, SP_FV, VBB_NOM, SP_100V, SP_100MA, 2 ); // Power-up
	lwait(3 MS);

	/////////////////////////////////////////////////////////////////
	/*************************** IDDq ******************************/
	/////////////////////////////////////////////////////////////////

	///////////////////////////////////////////
	//	                         H H H
	//	                         A B C  R
	//	                       E |L|L|L S
	//                         N |A|B|C T
	dpinforce("ParallelPins", "- ------ 1", DIG_HI, DIG_LO, MS_ALL );
	
	FOR_EACH_SITE( site )
	{
		payload[site] = VRG_8V;	//set VIO to CAS level
	}
	serial_write( CONFIG_6, payload, CUSTOMER_WRITE, MCU_NOANALOG );
	/*********************** Use testmode*********************/
	//Testmode Access
	cbitopen(	C1_APU_to_STR_SDI_SCK_or_CS1M_CS2M_CP2 );
	lwait(3 MS);

	apu12set( APU20_SDI_CS2M_GP , APU12_FV, V_TM, APU_10V, APU_10MA, PIN_TO_VI );
	lwait(2 MS);

	apu12set( APU20_SDI_CS2M_GP , APU12_FV, 0, APU_10V, APU_10MA, PIN_TO_VI );
	lwait(2 MS); 
	
	apu12set( APU20_SDI_CS2M_GP , APU12_OFF, 0, APU_10V, APU_10MA, PIN_TO_VI );
	lwait(2 MS); 

	cbitclose( C1_APU_to_STR_SDI_SCK_or_CS1M_CS2M_CP2 );
	lwait(3 MS);

	Test_Mode_Key();	// unlock the test mode registers
	lwait(2 MS);

	/***************************Scan Setup*******************************/	

	FOR_EACH_SITE( site )
	{
		payload[site] = scan_mode | scan_iddq_mode | tm_iddq_res_2 | tm_iddq_res_1 | tm_iddq_res_0;	
	}
	serial_write( TM_R31, payload, TEST_WRITE );

	lwait(3 MS);
	
	//Clock HA to 01 State for zero current
	dpinforce( "DP6_HA", "0", DIG_HI, DIG_LO, MS_ALL );
	lwait(1 MS);
	dpinforce( "DP6_HA", "1", DIG_HI, DIG_LO, MS_ALL );
	lwait(1 MS);

	qmsmv( QMS0_GP, QMS_OFFSET12, 52, 10 );
	groupgetresults( Zero_Current, NUM_SITES );
	//
	//Clock HA to 10 state for IDDq current
	dpinforce( "DP6_HA", "0", DIG_HI, DIG_LO, MS_ALL );
	lwait(1 MS);
	dpinforce( "DP6_HA", "1", DIG_HI, DIG_LO, MS_ALL );
	lwait(1 MS);

	qmsmv( QMS0_GP, QMS_OFFSET12, 52, 10 );
	groupgetresults( IDDq_V, NUM_SITES );

	//Clock HA to 11 state for Cal voltage
	dpinforce( "DP6_HA", "0", DIG_HI, DIG_LO, MS_ALL );
	lwait(1 MS);
	dpinforce( "DP6_HA", "1", DIG_HI, DIG_LO, MS_ALL );
	lwait(1 MS);

	qmsmv( QMS0_GP, QMS_OFFSET12, 52, 10 );
	groupgetresults( Cal_V, NUM_SITES );

	SetSubTestNumber(SubTestNmbr[DSIndex]);

	//Clock HA to 00 default state
	dpinforce( "DP6_HA", "0", DIG_HI, DIG_LO, MS_ALL );
	lwait(1 MS);
	dpinforce( "DP6_HA", "1", DIG_HI, DIG_LO, MS_ALL );
	lwait(1 MS);

	FOR_EACH_SITE(site)
	{
		IDDq_Cal_Res[site].value = (resistor * (IDDq_V[site].value - Cal_V[site].value)) / 0.160;
	}

	dpinperiod( dss_divider );

	apu12set(APU15_VREG_CP1_GP, APU12_FV, 15, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );

	FOR_EACH_SITE(site)
	{
		if( site == 0 || site ==1 )
		{
			mcumode	(MCU_CH0, MCU_CLK, 2, MCU_CLKPSQ0, MCU_TRIGNORMAL, 0.0 );
			mcuconnect( MCU_CH0,"QMS%d", QMS_list[site] );	//QMS 0\1 are on same clk channel
		}
		else
		{
			mcumode	(MCU_CH1, MCU_CLK, 2, MCU_CLKPSQ2, MCU_TRIGNORMAL, 0.0 );
			mcuconnect( MCU_CH1,"QMS%d", QMS_list[site] );	//QMS 4\5 are on same clk channel
		}
	}
	qmsadcmode( QMS0_GP, QMS_ADC12);

	if(Post_Scan)
		sprintf( sequence, "Scan_Iddq_new" );
	else
		sprintf( sequence, "Scan_Iddq_new_pre" );


	mcurun		(/*DEBUG_SEG*/MCU_NOANALOG, sequence);
	namearray( "IDDq", NAMEARRAY_QMS_DSP, QMS0_GP, 1 );


	FOR_EACH_SITE(site)
	{
		num_fails = dpingetfaildata( DP4_SDO, FailData, 1, site );
		msLogResult(site, DSIndex, num_fails);
		num_fails = dpingetfaildata( DP15_CSAMP_SDO2, FailData, 1, site);
		msLogResult(site, DSIndex+1, num_fails);
	}
	DSIndex+=2;  
	SetSubTestNumber( SubTestNmbr[DSIndex] );
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	msLogResultAll( DSIndex++, Zero_Current );
	msLogResultAll( DSIndex++, IDDq_V );
	msLogResultAll( DSIndex++, Cal_V );
	if(fastBin()) return( msSiteStat( MS_ALL ) );
	SetSubTestNumber( SubTestNmbr[DSIndex] );

	for( j=0; j<num_meas; j++ )
	{
		start = j*IDDQ_POINTS_PER_MEASUREMENT+1;
		stop = start + 24;

		dspaverage( "IDDq", start, stop );
		groupgetresults( Zero_Current, NUM_SITES );
			
		msLogResultAll( DSIndex++, Zero_Current );
		if(fastBin()) return( msSiteStat( MS_ALL ) );

		start = j*IDDQ_POINTS_PER_MEASUREMENT+25;
		stop = start + 24;

		dspaverage( "IDDq", start, stop );
		groupgetresults( IDDq_V, NUM_SITES );

		msLogResultAll( DSIndex++, IDDq_V );
		if(fastBin()) return( msSiteStat( MS_ALL ) );

		start = j*IDDQ_POINTS_PER_MEASUREMENT+50;
		stop = start + 24;

		dspaverage( "IDDq", start, stop );
		groupgetresults( Cal_V, NUM_SITES );

		msLogResultAll( DSIndex++, Cal_V );
		if(fastBin()) return( msSiteStat( MS_ALL ) );
		
		FOR_EACH_SITE( site )
		{
			leakage = 20 * (IDDq_Cal_Res[site].value / resistor ) * ((Zero_Current[site].value-IDDq_V[site].value)/(IDDq_V[site].value-Cal_V[site].value));//make nA
			msLogResult( site, DSIndex, leakage );

			if(shove)
			{
				IDDq_Pre[j*4 + site].value = leakage;
			}
			else if(j < 10)
			{
				IDDq_Delta[10*site + j] = leakage - IDDq_Pre[j*4 + site].value;
			}
		}
		DSIndex++;
		SetSubTestNumber( SubTestNmbr[DSIndex] );
	}
	
	/************************End of IDDq ***********************/

	if( shove )
	{
		
		/***********************Power Cycle*****************************/
		///////////////////////////////////////////
		//	                         H H H
		//	                         A B C  R
		//	                       E |L|L|L S
		//                         N |A|B|C T
		dpinforce("ParallelPins", "- ------ 0", DIG_HI, DIG_LO, MS_ALL );
		lwait(1 MS );
		sp100setcapload( SPU3_UP4_VBB_S1_GP, SP_FV, 0.0, SP_100V, SP_100MA, 2 ); // Power-off
		lwait(1 MS);
		sp100setcapload( SPU3_UP4_VBB_S1_GP, SP_FV, VBB_NOM, SP_30V, SP_100MA, 2 ); // Power-up
		lwait(3 MS);
		
		/******************************SHOVE********************************/

		///////////////////////////////////////////
		//	                         H H H
		//	                         A B C  R
		//	                       E |L|L|L S
		//                         N |A|B|C T
		dpinforce("ParallelPins", "- ------ 1", DIG_HI, DIG_LO, MS_ALL );
		lwait(1 MS );

		FOR_EACH_SITE( site )
		{
			payload[site] = VRG_8V;	//set VIO to CAS level
		}
		serial_write( CONFIG_6, payload, CUSTOMER_WRITE, MCU_NOANALOG );
		/*********************** Use testmode*********************/
		//Testmode Access
		cbitopen(	C1_APU_to_STR_SDI_SCK_or_CS1M_CS2M_CP2 );
		lwait(3 MS);

		apu12set( APU20_SDI_CS2M_GP , APU12_FV, V_TM, APU_10V, APU_10MA, PIN_TO_VI );
		lwait(5 MS);

		apu12set( APU20_SDI_CS2M_GP , APU12_FV, 0, APU_10V, APU_10MA, PIN_TO_VI );
		lwait(1 MS); 
		
		apu12set( APU20_SDI_CS2M_GP , APU12_OFF, 0, APU_10V, APU_10MA, PIN_TO_VI );

		cbitclose( C1_APU_to_STR_SDI_SCK_or_CS1M_CS2M_CP2 );
		lwait(3 MS);

		Test_Mode_Key();	// unlock the test mode registers

		/***************************Setup*******************************/

		FOR_EACH_SITE( site )
		{
			payload[site] = tm_GVS3_3 | tm_GVS3_2 | tm_GVS3_1 ;	//tm_gvs3[14], designed shoved voltage = 5.290V	
		}
		serial_write( TM_R30, payload, TEST_WRITE );
		
		FOR_EACH_SITE( site )
		{
			payload[site] = scan_mode | scan_iddq_mode;		
		}
		serial_write( TM_R31, payload, TEST_WRITE );
		
		sprintf( sequence, "Scan_Iddq_new_NoRead" );

		mcurun		(/*DEBUG_SEG*/MCU_NOANALOG, sequence);

		//we don't need to check SO during SHOVE

		////FOR_EACH_SITE(site)
		////{
		////	num_fails = dpingetfaildata( DP4_SDO, FailData, 1, site );
		////	msLogResult(site, DSIndex, num_fails);
		////	num_fails = dpingetfaildata( DP15_CSAMP_SDO2, FailData, 1, site);
		////	msLogResult(site, DSIndex+1, num_fails);
		////}
		DSIndex+=2;  
		SetSubTestNumber( SubTestNmbr[DSIndex] );
		if(fastBin()) return( msSiteStat( MS_ALL ) );

		Post_Scan = true;
		/***********************End of SHOVE*****************************/
	}
	else
	{

		DSIndex+=4*(40-num_meas);
		SetSubTestNumber( SubTestNmbr[DSIndex] );

		FOR_EACH_SITE( site )
		{		
			for( i=0; i<10; i++ )
			{
				msLogResult( site,	DSIndex+i, IDDq_Delta[site*10+i]);	//GL Pullup
			}		
		}
		DSIndex+=10;
		SetSubTestNumber( SubTestNmbr[DSIndex] );
		if(fastBin()) return( msSiteStat( MS_ALL ) );
	}

	/***********************Power Cycle*****************************/
	///////////////////////////////////////////
	//	                         H H H
	//	                         A B C  R
	//	                       E |L|L|L S
	//                         N |A|B|C T
	dpinforce("ParallelPins", "- ------ 0", DIG_HI, DIG_LO, MS_ALL );
	lwait(1 MS );
	sp100setcapload( SPU3_UP4_VBB_S1_GP, SP_FV, 0.0, SP_100V, SP_100MA, 2 ); // Power-off
	lwait(1 MS);
	apu12set(APU15_VREG_CP1_GP, APU12_FV, 0.5, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	lwait(2 MS);
	apu12set(APU15_VREG_CP1_GP, APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	//sp100setcapload( SPU3_UP4_VBB_S1_GP, SP_FV, VBB_NOM, SP_30V, SP_100MA, 2 ); // Power-up
	lwait(3 MS);
	sp100setcapload( SPU3_UP4_VBB_S1_GP, SP_OFF, 0.0, SP_100V, SP_100MA, 2 ); // Power-off
	lwait(1 MS);

	qmsset		( QMS0_GP, QMS_OFF, QMS_100KHZ );
	qmspedestal	( QMS0_GP, QMS_PED_OFF, 1.9, QMS_0p9X );	//-0.1V to 3.9V Range of QMS
	qmsadcmode	( QMS0_GP, QMS_ADC_OFF);

	///////////////////////////////////////////
	//	                         H H H
	//	                         A B C  R
	//	                       E |L|L|L S
	//                         N |A|B|C T
	dpinforce("ParallelPins", "- ------ 0", DIG_HI, DIG_LO, MS_ALL );
	dpinforce("DP13_GHX", "-", 1.5, DIG_LO, MS_ALL );

	cbitopen(	C51_QMS_MUX	);		
	lwait(3 MS);	// Let things settle
				 
	////////////////////////////////////////////////////////
	// Set the target frequency from Cadence
	dss_divider = (int)(MASTER_CLOCK_FREQ_50MHZ/(FREQ_10MHZ));
	dpinperiod( dss_divider );
	lwait(25 MS);	//PLL settling

	//////////////////////////////////////
	// Power-up the DUT

	//sp100setcapload( SPU3_UP4_VBB_S1_GP, SP_FV, 0.0, SP_100V, SP_100MA, 10 );
	//lwait(1 MS);

	//////////////////////////////////////
	// Power-up the DUT
	/*if (location == PROBETEST && PrbHardSelect==DIRECTDOCK_2637) 
	{*/
	cbitopen(	37,
				C34_SDO_to_QMS_DPIN_or_DPIN_via_BUFFER,
				C7_2p2UF_to_BLEEDER_or_VBB,
				C11_2p2UF_to_BLEEDER_or_VREG,
				C6_APU_to_RESET_or_CS1O_and_APU_to_EN_or_CS2O,
				44 );
	lwait(3 MS);
		
	gpropenk(	18,
				17 );

	lwait(3 MS );
	//sp100set( SPU3_UP4_VBB_S1_GP, SP_FV, 0.0, SP_100V, SP_1MA );
	apu12set( APU9_DIAG_CS1P_GP , APU_OFF, 0, APU_10V, APU_1MA, PIN_TO_VI );
	apu12set( APU17_STR_CS1M_GP , APU_OFF, 0, APU_10V, APU_1MA, PIN_TO_VI );
	mcutimeout( 1000000 );	//default

	// Set the rest of the clock channels to the default 1 MHz
	for( j=MCU_CH0; j<=MCU_CH15; j++)
		mcumode( j, MCU_CLK, int(MASTER_CLOCK_FREQ_50MHZ / 1000000), MCU_CLKA, MCU_TRIGNORMAL, 0.0 );

	// ch0 100KHz for AWG Patterns
	mcumode( MCU_CH0, MCU_CLK, int(MASTER_CLOCK_FREQ_50MHZ / 100000), MCU_CLKA, MCU_TRIGNORMAL, 0.0 );
	// ch1 100KHz for HCM Patterns 1kHz
	mcumode( MCU_CH1, MCU_CLK, 50000, MCU_CLKB, MCU_TRIGNORMAL, 0.0 );
	// ch8 10MHz for CS transients
	mcumode( MCU_CH8, MCU_CLK, int(MASTER_CLOCK_FREQ_50MHZ / FREQ_10MHZ), MCU_CLKA, MCU_TRIGNORMAL, 0.0 );

	FOR_EACH_SITE( site )
		mcuconnect( MCU_CHLOFF,"QMS%d", QMS_list[site] );

	CPP_TT_LOGGING_v2(1, 0, _DSIndex, testName); //stop TestTime Logging
	delete[] testName; testName = NULL; // Good practice to prevent dangling pointers.

	return( msSiteStat( MS_ALL ) ); // Return w/status   End of Bias Current Sleep
} // END_ETS_PRGFLOW_FUNC

// Creates a text file that design can use to pinpoint failures
// Function parameters:	DPIN fail structure, number of failures, test type (Logic scan, integrity,...), SDO pin name, device number, DPIN board number
void	CreateVectorFailLog( DPIN_FAILSTR_EX pFailData[], int numfails, char *test_type, char *pin_name, char *device_num, int DPIN_board)
{
	long int		y2k_year_correction;
	int				actual_val;
	int				loop_idx;
	int				position;
	char			datestamp[10];
	char			DataFile[100];
	char			temp_buff[50];
	char			year[4];
	char			month[4];
	char			day[4];
	char			open_message[100];
	char			file_entry[300];
	char			temp[2];

	temp[0] = '\0';	//initialize
	temp[1] = '\0';	//set the null

	ofstream		myfile;

	time_t			lt;
	tm				*time_ptr;

	lt = time(NULL);
	time_ptr = localtime(&lt);															

	y2k_year_correction = time_ptr->tm_year - 100;										// years from 1900

	if (y2k_year_correction < 10)	sprintf(year, "%s%d", "0", y2k_year_correction);
	else							sprintf(year, "%d",	y2k_year_correction);
	if (time_ptr->tm_mon+1 < 10)	sprintf(month, "%s%d", "0", time_ptr->tm_mon+1);	// months since Jan, 0-11
	else							sprintf(month, "%d",	time_ptr->tm_mon+1);
	if (time_ptr->tm_mday < 10)		sprintf(day, "%s%d", "0", time_ptr->tm_mday);		// day of the month, 1-31
	else							sprintf(day, "%d",	time_ptr->tm_mday);
	
	// Store the time and date
	sprintf(datestamp, "_%s_%s_%s", month, day, year);

	// Create the data file name
	sprintf( temp_buff, test_type); 
	// Store in default location...
	sprintf( DataFile, "U:\\Users\\rtrotte\\4911\\SCAN\\ate_files\\testerfails_%s%s%s", test_type, datestamp,".txt");

	// Open a new file for writing
	myfile.open (DataFile);

	// Check to make sure file is open, otherwise exit out
	if( !myfile.is_open() ) 
	{
		sprintf( open_message, "Error opening text file %s in default directory location (or program run location).", DataFile );
		etsMessageBox( open_message, MB_OK );
		return;
	}
	// Start dumping fail data into file - limit to size of array - we don't want to create infinite loop....
	if ( numfails< 0x28004)
	{
		for( loop_idx=0; loop_idx<numfails; loop_idx++ )
		{
			// Check the value - if expected low, then it should be high and vice versa
			if( (pFailData[loop_idx].expect[DPIN_board]) > 0 )
				actual_val=0;
			else
				actual_val=1;

			temp[0] = pFailData[loop_idx].label[0];

			if( temp[0] < '0' || temp[0] > '9' )
			{
				for( position=1; position<50; position++ )	//loop for 50 times, this should be more than enough space...
				{
					pFailData[loop_idx].label[position-1] = pFailData[loop_idx].label[position];
				}
			}

			for( position=0; position<50; position++ )	//loop for 50 times, this should be more than enough space...
			{
				temp[0] = pFailData[loop_idx].label[position];

				if( strcmp( temp, "_")==0 )
					pFailData[loop_idx].label[position] = '.';
			}

			// Create the line item entry, then send it to file
			sprintf(file_entry, "Chip %s Pad %s Pattern %s offset %d Value %d\n", device_num, pin_name,  pFailData[loop_idx].label, pFailData[loop_idx].label_offset-1, actual_val);	//in converter 1.6.1-1 the offset was changed so subtract 1 to match up
			myfile << file_entry;
		}
	}
	// Close the file
	myfile.close();

	return;
}
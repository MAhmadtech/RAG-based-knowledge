#include	"includes.h"
#include	"SCAN.h"

// Test Function: SCAN	//copied from DM5946MB002 on 08jul15
ETS_PRGFLOW_FUNC SCAN( int DSIndex, LPCTSTR TestLabel )
{
	mark(2);
	
	//i2cmode( I2C_66KHZ );
	if (location == PROBETEST && probepass == POSTBAKE) 
	    return( msSiteStat( MS_ALL ) ); // Return w/status

	if (limits == FT_LIMITS && temperature == ROOM)		//ZB Reduced Room Pass
		return( msSiteStat( MS_ALL ) ); // Return w/status


    //////////////////////////////////////
    // Update test numbering information
    SetTestNumber( TestNmbr[DSIndex] );
    SetSubTestNumber( SubTestNmbr[DSIndex] );


	RESULTS_STR		IDDQ_Vref[NUM_SITES],
					IDDQ_viddq[NUM_SITES],
					IDDQ_Vcal[NUM_SITES],
					SCAN_INTEG_FirstStep_results[NUM_SITES],
					SCAN_INTEG_FirstVec_results[NUM_SITES],
					SCAN_INTEG_StepFails_results[NUM_SITES],
					SCAN_INTEG_VecFails_results[NUM_SITES],
					SCAN_INTEG_run_error_results[NUM_SITES],
					SCAN_FAIL_FirstStep_results[NUM_SITES],
					SCAN_FAIL_FirstVec_results[NUM_SITES],
					SCAN_FAIL_StepFails_results[NUM_SITES],
					SCAN_FAIL_VecFails_results[NUM_SITES],
					SCAN_FAIL_run_error_results[NUM_SITES],
					SCAN_DYNAMIC1_FirstStep_results[NUM_SITES],
					SCAN_DYNAMIC1_FirstVec_results[NUM_SITES],
					SCAN_DYNAMIC1_StepFails_results[NUM_SITES],
					SCAN_DYNAMIC1_VecFails_results[NUM_SITES],
					SCAN_DYNAMIC1_run_error_results[NUM_SITES],
					SCAN_LOGIC1_FirstStep_results[NUM_SITES],
					SCAN_LOGIC1_FirstVec_results[NUM_SITES],
					SCAN_LOGIC1_StepFails_results[NUM_SITES],
					SCAN_LOGIC1_VecFails_results[NUM_SITES],
					SCAN_LOGIC1_run_error_results[NUM_SITES],		
					SCAN_IDDQ_FirstStep_results[NUM_SITES],
					SCAN_IDDQ_FirstVec_results[NUM_SITES],
					SCAN_IDDQ_StepFails_results[NUM_SITES],
					SCAN_IDDQ_VecFails_results[NUM_SITES],
					SCAN_IDDQ_run_error_results[NUM_SITES],
					VIDDQ[IDDQ_VECS_RAN ][NUM_SITES];

	VECFAIL_STR		iddq_handshake_data;

	unsigned int	data_mask[NUM_SITES],
					Rinternal;

    int				i,
					Iddq_run_errors, 
					handshake_fail,
					site;


//	RESULTS_STR	viddq[NUM_SITES];

	double	iddq[IDDQ_VECS_RAN][NUM_SITES],
			pre_shove_iddq[15][NUM_SITES],
			pre_post_delta,
			Rint,
			Vshove = 1.5*3.3;	//4.95V, per PRC-002443 Advanced Methodologies for Enhanced Defect Detection, and EEPROM definitions

	data_mask[0] = 0x0008;	//dchan 3			FG is Open Drain	pullup on?		
	data_mask[1] = 0x0800;	//dchan 11
	data_mask[2] = 0x0008;	//dchan 19
	data_mask[3] = 0x0800;	//dchan 27

	dpsset( DPS_PS0, 3.6 );		
	dpsset( DPS_PS1, 1.0 );		// sets SDO comp thresh

	ScanSetup(0);
	
	int	integ_return, fail_return, logic1_return, dynamic1_return, iddq_return;		

	integ_return = mbits.FPGAScanRunLogic(SCAN_START, SCAN_STOP, 0, SCAN_INTEG_run_error_results, SCAN_INTEG_FirstStep_results, SCAN_INTEG_FirstVec_results, SCAN_INTEG_StepFails_results, SCAN_INTEG_VecFails_results );

	msLogResultAll(DSIndex++, SCAN_INTEG_run_error_results);
	msLogResultAll(DSIndex++, SCAN_INTEG_FirstVec_results);
	msLogResultAll(DSIndex++, SCAN_INTEG_FirstStep_results);
	msLogResultAll(DSIndex++, SCAN_INTEG_StepFails_results);
	msLogResultAll(DSIndex++, SCAN_INTEG_VecFails_results);
	if fastBin() return FAILURE;
	
	fail_return = mbits.FPGAScanResetScan();
	fail_return = mbits.FPGAScanRunLogic(SCAN_FAIL_START, SCAN_FAIL_STOP, 0, SCAN_FAIL_run_error_results, SCAN_FAIL_FirstStep_results, SCAN_FAIL_FirstVec_results, SCAN_FAIL_StepFails_results, SCAN_FAIL_VecFails_results );

	msLogResultAll(DSIndex++, SCAN_FAIL_run_error_results);
	msLogResultAll(DSIndex++, SCAN_FAIL_FirstVec_results);
	msLogResultAll(DSIndex++, SCAN_FAIL_FirstStep_results);
	msLogResultAll(DSIndex++, SCAN_FAIL_StepFails_results);
	msLogResultAll(DSIndex++, SCAN_FAIL_VecFails_results);
	if fastBin() return FAILURE;


	////////
	// IDDQ
	////////

	//////////
	// SHOVE
	//////////
	if ((limits == FT_LIMITS) && (temperature >= ROOM))
	{
			// POR to lose scan mode, re-enable test modes
			//apu12setcapload( GP_VREF_APU, APU12_FV, 0, APU12_10V, APU12_100MA, 1, APU12_PIN_TO_VI );
			//apu12set( GP_VREF_APU, APU12_OFF, 0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
			apu12setcapload( GP_VBB_APU, APU12_OFF, VBB_MIN, APU12_30V, APU12_100MA, 2, APU12_PIN_TO_VI );
			sp100set ( GP_VCP_SPU, SP_OFF, 7, SP_30V, SP_10MA );
			apu12set ( GP_PU_APU, APU12_OFF, FF1_PU_V, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );

			// Must reconnect SPI port to change Testmode to IDDQ!!
			mbits.FPGAScanClearMode(SITE_A_NR);	

			dssforcems ( DSS_ALL_ACTIVE_SITES, "---- ----");
			
			////cbitopen(	SPD_FORCE_DIS_K1,			//K1~break F SPD
			////			FG_TO_PULLUP,			//K3~FG pu
			////			FG_TO_PIN15_OR_BUFFER_K4,	//K4~FG buff
			////			FG_NFLT_FORCE_DIS_K5,		//K5~break F on FG and NFLT
			////			OUTC_TO_PIN2_OR_BUFFER_K6	//K6~SE		break F
			////			);		//neg spike on vbb here, -1.05V, <5ns
			////lwait ( 2 MSEC );

			////mbits.DUT_i2c();
			////gpropenm(	SPD_SCAN_CLK_TO_DIRECT_OR_BUFF_GPM1,	//GPM1~SClk buf
			////			OUTB_SHIFT_EN_TO_DIRECT_OR_BUFF_GPM2,	//GPM2~SE buf
			////			OUTC_SCAN_SDI_TO_DIRECT_OR_BUFF_GPM3);	//GPM3~SDI buf
			////mbits.DUT_i2c_off();

			cbitopen(	FG_TO_PULLUP,
						PWM_TO_BUFFER,
						FG_TO_BUFFER
						);	
			lwait ( 2 MSEC );

			//Power up
			apu12setcapload( GP_VBB_APU, APU12_FV, VBB_NOM, APU12_30V, APU12_100MA, 2, APU12_PIN_TO_VI );			
			sp100set ( GP_VCP_SPU, SP_FV, 7, SP_30V, SP_10MA );
			apu12set (GP_PU_APU, APU12_FV, 2.5, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
			//Set Power supply to 200mV above nominal
			//apu12setcapload( GP_VREF_APU, APU12_FV, 3.5, APU12_10V, APU12_100MA, 2 , APU12_PIN_TO_VI );//Set Power supply voltage to 200mV above nom per 6.5.3.5 AsicSpec.

			mbits.set( 
				
				PIN28_DCHAN_c,	//get DC4 to unused mpin
				PIN28_BUS_c,	//get DC4 to bus,

				OUTA_BUS_c,	//get OUTA/IQSTR to bus

				BUS2A_c,		//get any bussed mpins 8-15 to bus2A
				BUS2B_c,		//get any bussed mpins 24-31 to bus2B
						
				BUSA_TO_BUSB_c	//connect A & B buses
				//now DC4 is on MPIN13
			);
			
			dssforcems(DSS_ALL_ACTIVE_SITES, "---0 ----");

			////if ( limits == FT_LIMITS && temperature == ROOM )	
			////{
			////	FOR_EACH_SITE( site )
			////		payload[site] = eeprom_data[site].VBG_trim | eeprom_data[site].PLL_trim | eeprom_data[site].Ibias_trim;	//load defaults
			////	serial_write( SHADOW_ANALOG_TRIM, payload, 2 );
			////}

			FOR_EACH_SITE( site )
				payload[site] = TEST_CNTRL_UNLOCK_CODE;
			serial_write( TEST_CNTRL_UNLOCK, payload, 2 );

			FOR_EACH_SITE( site )									
				payload[site] = TESTMODE_ENABLE;
			serial_write( TEST_CNTRL_1, payload, 2 );


			//Set RES[2:0] = scanControl[8:6] = Register 190(BEh) to the appropriate resistor value. 
			//The resistor value selected should ideally drop <100mV at the expected IDDq background current value.
			switch (temperature)
			{
				case ROOM:
					Rinternal = IDDQ_RES_80K;		break;
				case COLD_N40:
				case COLD_0:	
					Rinternal = IDDQ_RES_250K;		break;
				case HOT_125:
					Rinternal = IDDQ_RES_80K;		break;
				case HOT_150:
					Rinternal = IDDQ_RES_80K;		break;
			}
			
			switch (Rinternal)		//Rint [kohms]
			{
				case IDDQ_RES_3M:		Rint = 3000;	break;
				case IDDQ_RES_2P99M:	Rint = 2999;	break;
				case IDDQ_RES_900K:		Rint = 900;		break;
				case IDDQ_RES_250K:		Rint = 250;		break;
				case IDDQ_RES_80K:		Rint = 80;		break;
				case IDDQ_RES_25K:		Rint = 25;		break;
				case IDDQ_RES_8K:		Rint = 8;		break;
				case IDDQ_RES_2K:		Rint = 2;		break;
			}
			
			FOR_EACH_SITE( site )
				msLogResult( site, DSIndex, Rint );
			if fastBin() return FAILURE;

			DSIndex++;
			SetSubTestNumber( SubTestNmbr[DSIndex] );

			FOR_EACH_SITE( site )
				payload[site] = Rinternal;		
			serial_write( SCAN_CNTRL, payload, 2 );

			//Set TMIDDQ=1, scanControl[5] = Register 190(BEh)
			FOR_EACH_SITE( site )															
				payload[site] = Rinternal | TM_IDDQ ;		
			serial_write( SCAN_CNTRL, payload, 2 );

			//Set SCANMODE=1 (scanControl[0]=1)
			FOR_EACH_SITE( site )															
				payload[site] = SLEEP_CLK | Rinternal | TM_IDDQ | SCAN_MODE;		
			serial_write( SCAN_CNTRL, payload, 2 );	//VREF spikes here, 3.7V, <10us

			FOR_EACH_SITE( site )
				payload[site] = 0x0C00;		//for AB DSC, to disable open drains
			serial_write( 0xA9, payload, 2 );

			qmsset( GP_FF1_QMS, QMS_5V, QMS_400KHZ );
			 
			////cbitclose(	SPD_FORCE_DIS_K1,			//K1~break F SPD
			////			FG_TO_PULLUP,			//K3~FG pu
			////			FG_TO_PIN15_OR_BUFFER_K4,	//K4~FG buff
			////			FG_NFLT_FORCE_DIS_K5,		//K5~break F on FG and NFLT
			////			OUTC_TO_PIN2_OR_BUFFER_K6	//K6~SE		break F
			////			//OUTB_TO_PIN8_OR_BUFFER_K13	//K13~SDI	break F
			////			);  
			////
			////mbits.DUT_i2c();
			////gprclosem(	SPD_SCAN_CLK_TO_DIRECT_OR_BUFF_GPM1,	//GPM1~SClk buf
			////			OUTB_SHIFT_EN_TO_DIRECT_OR_BUFF_GPM2,	//GPM2~SE buf
			////			OUTC_SCAN_SDI_TO_DIRECT_OR_BUFF_GPM3);	//GPM3~SDI buf
			////mbits.DUT_i2c_off();

			cbitclose(	FG_TO_PULLUP,
						//PWM_TO_BUFFER,
						FG_TO_BUFFER
						);	
			lwait ( 2 MSEC );

			mbits.FPGAScanSetMode(SITE_A_NR);
			lwait ( 2 MSEC );	
			
			vecselect( IDDQ, VEC_NOINITIAL );				

			mclkset(20.0); 	
			mclkmode( MCLK_ALL, MCLK_CLOCK, 200, 0.0 );	//default to 100KHz		20M/200 = 100kHz

			long	dig_divider = (long)( (double)IDDQ_DIG_PERIOD/(1.0/20.0));//everything done in us
			tgmode(dig_divider,0);		
			lwait (2 MSEC );

			// Takes you up to the first measure point in the first vector
			Iddq_run_errors = mbits.FPGAScanSetupIddq(IDDQ_START, IDDQ_STOP, 0, 10000 );
			// Execute the ADC & vector pattern, the vector pattern will handshake with the FPGA to advance the scan vectors as the measurements are made

			dssforcems(DSS_ALL_ACTIVE_SITES, "xxx1 xxxx");		//MEASREF state
			lwait (500);
		    qmsmv( GP_FF1_QMS, QMS_PREC, 52, 10.0 );
	
			groupgetresults( IDDQ_Vref, NUM_SITES );
			msLogResultAll( DSIndex++, IDDQ_Vref);
			if fastBin() return FAILURE;

			dssforcems(DSS_ALL_ACTIVE_SITES, "xxx0 xxxx");		//Force IQSTR low...
			lwait (500);
			dssforcems(DSS_ALL_ACTIVE_SITES, "xxx1 xxxx");		//...then high.  Now MEASDIDDQ state
			lwait (500);
			qmsmv( GP_FF1_QMS, QMS_PREC, 52, 10.0 );
			groupgetresults( IDDQ_viddq, NUM_SITES );
			
			dssforcems(DSS_ALL_ACTIVE_SITES, "xxx0 xxxx");		//MEASREF state again (just passing through)
			lwait (500);
			
			dssforcems(DSS_ALL_ACTIVE_SITES, "xxx1 xxxx");		//MEASCAL state
			lwait (500);
			qmsmv( GP_FF1_QMS, QMS_PREC, 52, 10.0 );
			groupgetresults( IDDQ_Vcal, NUM_SITES );
			msLogResultAll( DSIndex++, IDDQ_Vcal);
			if fastBin() return FAILURE;

			dssforcems(DSS_ALL_ACTIVE_SITES, "xxx0 xxxx");		//REFOFF state
			lwait (50);
			dssforcems(DSS_ALL_ACTIVE_SITES, "xxx1 xxxx");		//DEFAULT state
			lwait (50);
			dssforcems(DSS_ALL_ACTIVE_SITES, "xxx0 xxxx");		//DEFAULT state with IQSTR low for next vector...

			dssforcems(DSS_ALL_ACTIVE_SITES, "xxx1 xxxx");	
			lwait (50);
			dssforcems(DSS_ALL_ACTIVE_SITES, "xxx0 xxxx");		
			lwait (50);
			dssforcems(DSS_ALL_ACTIVE_SITES, "xxx1 xxxx");		
			lwait (50);
			dssforcems(DSS_ALL_ACTIVE_SITES, "xxx0 xxxx");		
			lwait (2 MSEC);

			FOR_EACH_SITE(site)
				pre_shove_iddq[0][site] = 20*(2/Rint)*(IDDQ_Vref[site].value - IDDQ_viddq[site].value)/(IDDQ_Vref[site].value - IDDQ_Vcal[site].value);	// calculation in uA
				
			//Below lines for debug of adc vs dss timing
			//apu12set( GP_NC_APU, APU12_FVAWG, 0.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
			//apu12awgselect( GP_NC_APU, NC_AWG );
			//mclkchannel( MCLK_CH1, "GROUP%d", GP_NC_APU );

			qmsadcmode( GP_FF1_QMS, QMS_ADC16 );

			mclkchannel( MCLK_CH1, "GROUP%d", GP_FF1_QMS );
			mclkmode( MCLK_CH1, MCLK_CLOCK, 200, 0.0 );
			
			vecselect( PRESHOVE, VEC_NOINITIAL );
			lwait ( 2 MSEC );

			mclkstart( MCLK_SGL, PRE_SHOVE_SEQ );	//~25ms
			mclkstop();

			namearray("IDDQ", NAMEARRAY_QMS_DSP, GP_FF1_QMS, 1 );

			//if using timing debug awg...
			//apu12set( GP_NC_APU, APU12_OFF, 0.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
			//mclkchannel( MCLK_CHLOFF, "GROUP%d", GP_NC_APU );
			
			mclkchannel( MCLK_CHLOFF, "GROUP%d", GP_FF1_QMS );


			/////////////////////////////////////////////////////
			// Verify the FPGA command did not return any errors
			/////////////////////////////////////////////////////
			
			FOR_EACH_SITE(site)
				msLogResult( site, DSIndex, Iddq_run_errors );	//FPGA_run_errors

			DSIndex++;
			SetSubTestNumber( SubTestNmbr[DSIndex] );

			if fastBin() return FAILURE;


			///////////////////////////////////////////////
			// Verify the Iddq vectors shifted in correctly
			///////////////////////////////////////////////
			handshake_fail = vecfailstat(&iddq_handshake_data);

			FOR_EACH_SITE(site)
				msLogResult( site, DSIndex, handshake_fail );	//FPGA_handshake

			DSIndex++;
			SetSubTestNumber( SubTestNmbr[DSIndex] );

			if fastBin() return FAILURE;

			iddq_return = mbits.FPGAScanGetIddqErrors(SCAN_IDDQ_run_error_results,SCAN_IDDQ_FirstStep_results,SCAN_IDDQ_FirstVec_results,SCAN_IDDQ_StepFails_results,SCAN_IDDQ_VecFails_results);
			
			msLogResultAll(DSIndex++, SCAN_IDDQ_run_error_results);
			msLogResultAll(DSIndex++, SCAN_IDDQ_FirstVec_results);
			msLogResultAll(DSIndex++, SCAN_IDDQ_FirstStep_results);
			msLogResultAll(DSIndex++, SCAN_IDDQ_StepFails_results);
			msLogResultAll(DSIndex++, SCAN_IDDQ_VecFails_results);
			
			if fastBin() return FAILURE;

			//Log Viddq first vector
			msLogResultAll( DSIndex++, IDDQ_viddq);

			//Log Viddq rest of vector set
			for( i=1; i<(15); i++ )
			{
				dspaverage( "IDDQ", (i-1)*5+6, (i-1)*5+10 );	//average pts (6, 10), (11, 15),...
				groupgetresults( VIDDQ[i], NUM_SITES );
				msLogResultAll(DSIndex++, VIDDQ[i]);
			}
			if fastBin() return FAILURE;

			//Log Iddq first vector
			FOR_EACH_SITE(site)
				msLogResult(site, DSIndex, 1000*pre_shove_iddq[0][site]); //uA to nA
			
			DSIndex++;
			SetSubTestNumber( SubTestNmbr[DSIndex] );
			
			if fastBin() return FAILURE;

			//Log Iddq rest of vector set
			for( i = 1; i < (15); i++ )
			{
				FOR_EACH_SITE( site )
				{
					pre_shove_iddq[i][site] = 20*(2/Rint)*(IDDQ_Vref[site].value - VIDDQ[i][site].value)/( IDDQ_Vref[site].value- IDDQ_Vcal[site].value);
					msLogResult( site, DSIndex+i-1, 1000*pre_shove_iddq[i][site]);	//scaled from uA to nA
				}
			}
			DSIndex+=(15-1);
			SetSubTestNumber( SubTestNmbr[DSIndex] );
			if fastBin() return FAILURE;

			////////
			// SHOVE
			////////

			cbitopen(	FG_TO_PULLUP,
						PWM_TO_BUFFER,
						FG_TO_BUFFER
						);	
			lwait ( 2 MSEC );

			// Must reconnect SPI port to change Testmode to IDDQ!!
			mbits.FPGAScanClearMode(SITE_A_NR);	

			dssforcems ( DSS_ALL_ACTIVE_SITES, "---- ----");

			tgmode(25,0);

			////////Set Power supply voltage to 1.5x the 3.3V logic
			////////apu12setcapload( GP_VREF_APU, APU12_FV, Vshove, APU12_10V, APU12_100MA, 3, APU12_PIN_TO_VI );
			//////FOR_EACH_SITE( site )															
			//////	payload[site] = SLEEP_CLK | Rinternal | TM_IDDQ | SCAN_MODE | IDDQ_SHOVE;		
			//////serial_write( SCAN_CNTRL, payload, 2 );	//VREF spikes here, 3.7V, <10us

			////////////////////////////////////////////////////////////////////////////////////////////////////
			////////  !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
			////////	NOW AT ELEVATED VOLTAGE ON VREF - DON'T BREAK BETWEEN HERE AND VREF_APU = OFF COMMAND!!!!!
			////////  !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
			////////////////////////////////////////////////////////////////////////////////////////////////////
			//////mbits.FPGAScanSetMode(SITE_A_NR);
			//////lwait (4 MSEC );	
			//////vecselect( SHOVE, VEC_NOINITIAL );	//like the iddq vector, but without settling times or qms measurement times 


			//////mclkstart( MCLK_SGL, DSS_SEQ );	//84ms
			//////mclkstop();

			//////// POR to lose scan mode, re-enable test modes
			//////apu12set( GP_OUTA_APU, APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
			//////mclkchannel( MCLK_CHLOFF, "GROUP%d GROUP%d", GP_FF1_QMS, GP_OUTA_APU );
			//////qmsadcmode( GP_FF1_QMS, QMS_ADC_OFF );

			//////tgmode(25,0);
	
	}	//end SHOVE
	else
	{
		DSIndex+=40;	//skip to just before Scan iddq run errors
		SetSubTestNumber( SubTestNmbr[DSIndex] );
	}

	/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	//  !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
	//	FT PROG FLOW HAS ELEVATED VOLTAGE ON VREF - DON'T BREAK BETWEEN APU VREF FV @Vshove AND THE VREF_APU = OFF COMMAND BELOW!!!!!
	//  !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
	/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

	// POR to lose scan mode, re-enable test modes
	//apu12setcapload( GP_VREF_APU, APU12_FV, 0, APU12_10V, APU12_100MA, 1, APU12_PIN_TO_VI );
	//apu12set( GP_VREF_APU, APU12_OFF, 0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	apu12setcapload( GP_VBB_APU, APU12_OFF, VBB_MIN, APU12_30V, APU12_100MA, 2, APU12_PIN_TO_VI );
	sp100set ( GP_VCP_SPU, SP_OFF, 7, SP_30V, SP_10MA );
	apu12set ( GP_PU_APU, APU12_OFF, FF1_PU_V, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );

	// Must reconnect SPI port to change Testmode to IDDQ!!
	mbits.FPGAScanClearMode(SITE_A_NR);	

	dssforcems ( DSS_ALL_ACTIVE_SITES, "---- ----");
	
	cbitopen(	FG_TO_PULLUP,
				PWM_TO_BUFFER,
				FG_TO_BUFFER
				);	
	lwait ( 2 MSEC );


	////cbitopen(	SPD_FORCE_DIS_K1,			//K1~break F SPD
	////			FG_TO_PULLUP,			//K3~FG pu
	////			FG_TO_PIN15_OR_BUFFER_K4,	//K4~FG buff
	////			FG_NFLT_FORCE_DIS_K5,		//K5~break F on FG and NFLT
	////			OUTC_TO_PIN2_OR_BUFFER_K6	//K6~SE		break F
	////			);		//neg spike on vbb here, -1.05V, <5ns
	////lwait ( 2 MSEC );
	////mbits.DUT_i2c();
	////gpropenm(	SPD_SCAN_CLK_TO_DIRECT_OR_BUFF_GPM1,	//GPM1~SClk buf
	////			OUTB_SHIFT_EN_TO_DIRECT_OR_BUFF_GPM2,	//GPM2~SE buf
	////			OUTC_SCAN_SDI_TO_DIRECT_OR_BUFF_GPM3);	//GPM3~SDI buf
	////mbits.DUT_i2c_off();

	////lwait ( 2 MSEC );

	//Power up
	sp100set ( GP_VCP_SPU, SP_FV, 7, SP_30V, SP_10MA );
	apu12set (GP_PU_APU, APU12_FV, 2.5, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	//Set Power supply to 200mV above nominal
	//apu12setcapload( GP_VREF_APU, APU12_FV, 3.5, APU12_10V, APU12_100MA, 2 , APU12_PIN_TO_VI );//Set Power supply voltage to 200mV above nom per 6.5.3.5 AsicSpec.

	mbits.set( 
		
		PIN28_DCHAN_c,	//get DC4 to unused mpin
		PIN28_BUS_c,	//get DC4 to bus,

		OUTA_BUS_c,	//get OUTA/IQSTR to bus

		BUS2A_c,		//get any bussed mpins 8-15 to bus2A
		BUS2B_c,		//get any bussed mpins 24-31 to bus2B
				
		BUSA_TO_BUSB_c	//connect A & B buses
		//now DC4 is on MPIN13
	);
	lwait(2 MSEC);

	dssforcems(DSS_ALL_ACTIVE_SITES, "---0 ----");

	////if( limits == FT_LIMITS && temperature == ROOM )	
	////{
	////	FOR_EACH_SITE( site )
	////		payload[site] = eeprom_data[site].VBG_trim | eeprom_data[site].PLL_trim | eeprom_data[site].Ibias_trim;	//load defaults
	////	serial_write( SHADOW_ANALOG_TRIM, payload, 2 );
	////}
	apu12setcapload( GP_VBB_APU, APU12_FV, VBB_NOM, APU12_30V, APU12_100MA, 5, APU12_PIN_TO_VI );		

	FOR_EACH_SITE( site )
		payload[site] = TEST_CNTRL_UNLOCK_CODE;
	serial_write( TEST_CNTRL_UNLOCK, payload, 2 );

	FOR_EACH_SITE( site )									
		payload[site] = TESTMODE_ENABLE;
	serial_write( TEST_CNTRL_1, payload, 2 );

	FOR_EACH_SITE( site )
		payload[site] = 0x0C00;		//for AB DSC, to disable open drains
	serial_write( 0xA9, payload, 2 );

	//Set RES[2:0] = scanControl[8:6] = Register 190(BEh) to the appropriate resistor value. 
	//The resistor value selected should ideally drop <100mV at the expected IDDq background current value.
	switch (temperature)
	{
		case ROOM:
			Rinternal = IDDQ_RES_80K;		break;
		case COLD_N40:
		case COLD_0:	
			Rinternal = IDDQ_RES_250K;		break;
		case HOT_125:
			Rinternal = IDDQ_RES_80K;		break;
		case HOT_150:
			Rinternal = IDDQ_RES_80K;		break;
	}
	
	switch (Rinternal)		//Rint [kohms]
	{
		case IDDQ_RES_3M:		Rint = 3000;	break;
		case IDDQ_RES_2P99M:	Rint = 2999;	break;
		case IDDQ_RES_900K:		Rint = 900;		break;
		case IDDQ_RES_250K:		Rint = 250;		break;
		case IDDQ_RES_80K:		Rint = 80;		break;
		case IDDQ_RES_25K:		Rint = 25;		break;
		case IDDQ_RES_8K:		Rint = 8;		break;
		case IDDQ_RES_2K:		Rint = 2;		break;
	}
	
	FOR_EACH_SITE( site )
		msLogResult( site, DSIndex, Rint );
	if fastBin() return FAILURE;

	DSIndex++;
	SetSubTestNumber( SubTestNmbr[DSIndex] );

	FOR_EACH_SITE( site )
		payload[site] = Rinternal  ;		
	serial_write( SCAN_CNTRL, payload, 2 );

	//Set TMIDDQ=1, scanControl[5] = Register 190(BEh)
	FOR_EACH_SITE( site )															
		payload[site] = Rinternal | TM_IDDQ ;		
	serial_write( SCAN_CNTRL, payload, 2 );

	//Set SCANMODE=1 (scanControl[0]=1)
	FOR_EACH_SITE( site )															
		payload[site] = SLEEP_CLK | Rinternal | TM_IDDQ | SCAN_MODE;		
	serial_write( SCAN_CNTRL, payload, 2 );	//VREF spikes here, 3.7V, <10us

	qmsset( GP_FF1_QMS, QMS_5V, QMS_400KHZ );
	 
	////cbitclose(	SPD_FORCE_DIS_K1,			//K1~break F SPD
	////			FG_TO_PULLUP,			//K3~FG pu
	////			FG_TO_PIN15_OR_BUFFER_K4,	//K4~FG buff
	////			FG_NFLT_FORCE_DIS_K5,		//K5~break F on FG and NFLT
	////			OUTC_TO_PIN2_OR_BUFFER_K6	//K6~SE		break F
	////			//OUTB_TO_PIN8_OR_BUFFER_K13	//K13~SDI	break F
	////			);  
	////
	////mbits.DUT_i2c();
	////gprclosem(	SPD_SCAN_CLK_TO_DIRECT_OR_BUFF_GPM1,	//GPM1~SClk buf
	////			OUTB_SHIFT_EN_TO_DIRECT_OR_BUFF_GPM2,	//GPM2~SE buf
	////			OUTC_SCAN_SDI_TO_DIRECT_OR_BUFF_GPM3);	//GPM3~SDI buf
	////mbits.DUT_i2c_off();

	cbitclose(	FG_TO_PULLUP,
				//PWM_TO_BUFFER,
				FG_TO_BUFFER
				);	
	lwait ( 2 MSEC );

	mbits.FPGAScanSetMode(SITE_A_NR);
	lwait ( 2 MSEC );	
	
	vecselect( IDDQ, VEC_NOINITIAL );				

	mclkset(20.0); 	
	mclkmode( MCLK_ALL, MCLK_CLOCK, 200, 0.0 );	//default to 100KHz		20M/200 = 100kHz

	long	dig_divider = (long)( (double)IDDQ_DIG_PERIOD/(1.0/20.0));//everything done in us
	tgmode(dig_divider,0);		
	lwait (2 MSEC );

	// Takes you up to the first measure point in the first vector
	Iddq_run_errors = mbits.FPGAScanSetupIddq(IDDQ_START, IDDQ_STOP, 0, 10000 );
	// Execute the ADC & vector pattern, the vector pattern will handshake with the FPGA to advance the scan vectors as the measurements are made

	dssforcems(DSS_ALL_ACTIVE_SITES, "xxx1 xxxx");		//MEASREF state
	lwait (500);
	qmsmv( GP_FF1_QMS, QMS_PREC, 52, 10.0 );
	groupgetresults( IDDQ_Vref, NUM_SITES );
	msLogResultAll( DSIndex++, IDDQ_Vref);
	if fastBin() return FAILURE;

	dssforcems(DSS_ALL_ACTIVE_SITES, "xxx0 xxxx");		//Force IQSTR low...
	lwait (500);
	dssforcems(DSS_ALL_ACTIVE_SITES, "xxx1 xxxx");		//...then high.  Now MEASDIDDQ state
	lwait (500);
	qmsmv( GP_FF1_QMS, QMS_PREC, 52, 10.0 );
	groupgetresults( IDDQ_viddq, NUM_SITES );
	
	dssforcems(DSS_ALL_ACTIVE_SITES, "xxx0 xxxx");		//MEASREF state again (just passing through)
	lwait (500);
	
	dssforcems(DSS_ALL_ACTIVE_SITES, "xxx1 xxxx");		//MEASCAL state
	lwait (500);
	qmsmv( GP_FF1_QMS, QMS_PREC, 52, 10.0 );
	groupgetresults( IDDQ_Vcal, NUM_SITES );
	msLogResultAll( DSIndex++, IDDQ_Vcal);
	if fastBin() return FAILURE;

	dssforcems(DSS_ALL_ACTIVE_SITES, "xxx0 xxxx");		//REFOFF state
	lwait (50);
	dssforcems(DSS_ALL_ACTIVE_SITES, "xxx1 xxxx");		//DEFAULT state
	lwait (50);
	dssforcems(DSS_ALL_ACTIVE_SITES, "xxx0 xxxx");		//DEFAULT state with IQSTR low for next vector...

	dssforcems(DSS_ALL_ACTIVE_SITES, "xxx1 xxxx");	
	lwait (50);
	dssforcems(DSS_ALL_ACTIVE_SITES, "xxx0 xxxx");		
	lwait (50);
	dssforcems(DSS_ALL_ACTIVE_SITES, "xxx1 xxxx");		
	lwait (50);
	dssforcems(DSS_ALL_ACTIVE_SITES, "xxx0 xxxx");		
	lwait (2 MSEC);

	FOR_EACH_SITE(site)
		iddq[0][site] = 20*(2/Rint)*(IDDQ_Vref[site].value - IDDQ_viddq[site].value)/(IDDQ_Vref[site].value - IDDQ_Vcal[site].value);	// calculation in uA
		
	//Below lines for debug of adc vs dss timing
	//apu12set( GP_NC_APU, APU12_FVAWG, 0.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
	//apu12awgselect( GP_NC_APU, NC_AWG );
	//mclkchannel( MCLK_CH1, "GROUP%d", GP_NC_APU );

	qmsadcmode( GP_FF1_QMS, QMS_ADC16 );

	mclkchannel( MCLK_CH1, "GROUP%d", GP_FF1_QMS );
	mclkmode( MCLK_CH1, MCLK_CLOCK, 200, 0.0 );
	
	vecselect( IDDQ, VEC_NOINITIAL );
	lwait ( 2 MSEC );

	mclkstart( MCLK_SGL, IDDQ_SEQ );	//~250ms
	mclkstop();

	namearray("IDDQ", NAMEARRAY_QMS_DSP, GP_FF1_QMS, 1 );

	//if using timing debug awg...
	//apu12set( GP_NC_APU, APU12_OFF, 0.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
	//mclkchannel( MCLK_CHLOFF, "GROUP%d", GP_NC_APU );
	
	mclkchannel( MCLK_CHLOFF, "GROUP%d", GP_FF1_QMS );


	/////////////////////////////////////////////////////
	// Verify the FPGA command did not return any errors
	/////////////////////////////////////////////////////
	
	FOR_EACH_SITE(site)
		msLogResult( site, DSIndex, Iddq_run_errors );	//FPGA_run_errors

	DSIndex++;
	SetSubTestNumber( SubTestNmbr[DSIndex] );

	if fastBin() return FAILURE;


	///////////////////////////////////////////////
	// Verify the Iddq vectors shifted in correctly
	///////////////////////////////////////////////
	handshake_fail = vecfailstat(&iddq_handshake_data);

	FOR_EACH_SITE(site)
		msLogResult( site, DSIndex, handshake_fail );	//FPGA_handshake

	DSIndex++;
	SetSubTestNumber( SubTestNmbr[DSIndex] );

	if fastBin() return FAILURE;

	iddq_return = mbits.FPGAScanGetIddqErrors(SCAN_IDDQ_run_error_results,SCAN_IDDQ_FirstStep_results,SCAN_IDDQ_FirstVec_results,SCAN_IDDQ_StepFails_results,SCAN_IDDQ_VecFails_results);
	
	msLogResultAll(DSIndex++, SCAN_IDDQ_run_error_results);
	msLogResultAll(DSIndex++, SCAN_IDDQ_FirstVec_results);
	msLogResultAll(DSIndex++, SCAN_IDDQ_FirstStep_results);
	msLogResultAll(DSIndex++, SCAN_IDDQ_StepFails_results);
	msLogResultAll(DSIndex++, SCAN_IDDQ_VecFails_results);
	
	if fastBin() return FAILURE;

	//Log Viddq first vector
	msLogResultAll( DSIndex++, IDDQ_viddq);

	//Log Viddq rest of vector set
	for( i=1; i<(IDDQ_VECS_RAN); i++ )
	{
		dspaverage( "IDDQ", (i-1)*5+6, (i-1)*5+10 );	//average pts (6, 10), (11, 15),...
		groupgetresults( VIDDQ[i], NUM_SITES );
		msLogResultAll(DSIndex++, VIDDQ[i]);
	}
	if fastBin() return FAILURE;

	//Log Iddq first vector
	FOR_EACH_SITE(site)
		msLogResult(site, DSIndex, 1000*iddq[0][site]); //uA to nA
	
	DSIndex++;
	SetSubTestNumber( SubTestNmbr[DSIndex] );
	
	if fastBin() return FAILURE;

	//Log Iddq rest of vector set
	for( i = 1; i < (IDDQ_VECS_RAN); i++ )
	{
		FOR_EACH_SITE( site )
		{
			iddq[i][site] = 20*(2/Rint)*(IDDQ_Vref[site].value - VIDDQ[i][site].value)/( IDDQ_Vref[site].value- IDDQ_Vcal[site].value);
			msLogResult( site, DSIndex+i-1, 1000*iddq[i][site]);	//scaled from uA to nA
		}
	}
	DSIndex+=(IDDQ_VECS_RAN-1);
	SetSubTestNumber( SubTestNmbr[DSIndex] );
	if fastBin() return FAILURE;


	if ((limits == FT_LIMITS) && (temperature >= ROOM))	//...then we SHOVED, so log the pre/post iddq deltas
	{
		for (int delta_shove_calcs = 0; delta_shove_calcs < 15; delta_shove_calcs++)
		{
			FOR_EACH_SITE(site)
			{
				pre_post_delta = iddq[delta_shove_calcs][site] - pre_shove_iddq[delta_shove_calcs][site];
				msLogResult( site, DSIndex, pre_post_delta);
			}
			
			DSIndex++;
			SetSubTestNumber( SubTestNmbr[DSIndex] );
		}
		if fastBin()	return FAILURE;

	}
	else	//...skip over pre/post iddq delta logs
	{
		DSIndex+=15;
		SetSubTestNumber( SubTestNmbr[DSIndex] );
	}

	// POR to lose scan mode, re-enable test modes
	apu12set( GP_OUTA_APU, APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	mclkchannel( MCLK_CHLOFF, "GROUP%d GROUP%d", GP_FF1_QMS, GP_OUTA_APU );
	qmsadcmode( GP_FF1_QMS, QMS_ADC_OFF );

	//apu12set( GP_VREF_APU, APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	apu12setcapload( GP_VBB_APU, APU12_OFF, VBB_MIN, APU12_30V, APU12_100MA, 2, APU12_PIN_TO_VI );	
	sp100set ( GP_VCP_SPU, SP_OFF, 7, SP_30V, SP_10MA );
	apu12set ( GP_PU_APU, APU12_OFF, FF1_PU_V, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	// Must reconnect SPI port to change Testmode to IDDQ!!
	mbits.FPGAScanClearMode(SITE_A_NR);	
	
	mbits.set(
		PIN28_DCHAN_o,	
		PIN28_BUS_o,	

		OUTA_BUS_o,

		BUS2A_o,		
		BUS2B_o,		
				
		BUSA_TO_BUSB_o
		
		//NC_PIN31_APU_o
		);

	dssforcems ( DSS_ALL_ACTIVE_SITES, "---- ----");
	
	////cbitopen(	SPD_FORCE_DIS_K1,			//K1~break F SPD
	////			FG_TO_PULLUP,			//K3~FG pu
	////			FG_TO_PIN15_OR_BUFFER_K4,	//K4~FG buff
	////			FG_NFLT_FORCE_DIS_K5,		//K5~break F on FG and NFLT
	////			OUTC_TO_PIN2_OR_BUFFER_K6	//K6~SE		break F
	////			//OUTB_TO_PIN8_OR_BUFFER_K13	//K13~SDI	break F
	////			);  
	////
	////mbits.DUT_i2c();
	////gpropenm(	SPD_SCAN_CLK_TO_DIRECT_OR_BUFF_GPM1,	//GPM1~SClk buf
	////			OUTB_SHIFT_EN_TO_DIRECT_OR_BUFF_GPM2,	//GPM2~SE buf
	////			OUTC_SCAN_SDI_TO_DIRECT_OR_BUFF_GPM3);	//GPM3~SDI buf
	////mbits.DUT_i2c_off();
	tgmode(25,0);	

	lwait ( 2 MSEC );

	////////////////////
	// STATIC SCAN SETUP
	////////////////////
	
	

	
	ScanSetup(0);
	
	logic1_return = mbits.FPGAScanRunLogic(LOGIC_START, LOGIC_STOP, 0, SCAN_LOGIC1_run_error_results, SCAN_LOGIC1_FirstStep_results, SCAN_LOGIC1_FirstVec_results, SCAN_LOGIC1_StepFails_results, SCAN_LOGIC1_VecFails_results );

	msLogResultAll(DSIndex++, SCAN_LOGIC1_run_error_results);
	msLogResultAll(DSIndex++, SCAN_LOGIC1_FirstVec_results);
	msLogResultAll(DSIndex++, SCAN_LOGIC1_FirstStep_results);
	msLogResultAll(DSIndex++, SCAN_LOGIC1_StepFails_results);
	msLogResultAll(DSIndex++, SCAN_LOGIC1_VecFails_results);
	if fastBin() return FAILURE;
	logic1_return = mbits.FPGAScanResetScan();


	///////////////
	// Dynamic Scan
	///////////////

	sp100set ( GP_VCP_SPU, SP_OFF, 0, SP_30V, SP_10MA );
	apu12setcapload( GP_VBB_APU, APU12_FV, 0.0, APU12_30V, APU12_100MA, 2, APU12_PIN_TO_VI );

	dssforcems ( DSS_ALL_ACTIVE_SITES, "---- ----");
	
	mbits.FPGAScanClearMode(SITE_A_NR);
	
	////cbitopen(	//SPD_FORCE_DIS_K1,			//K1~break F SPD
	////			//FG_TO_PULLUP,			//K3~FG pu
	////			FG_TO_PIN15_OR_BUFFER_K4,	//K4~FG buff
	////			//FG_NFLT_FORCE_DIS_K5,		//K5~break F on FG and NFLT
	////			OUTC_TO_PIN2_OR_BUFFER_K6	//K6~SE		break F
	////			//OUTB_TO_PIN8_OR_BUFFER_K13	//K13~SDI	break F
	////			);  
	////
	////mbits.DUT_i2c();
	////gpropenm(	SPD_SCAN_CLK_TO_DIRECT_OR_BUFF_GPM1,	//GPM1~SClk buf
	////			OUTB_SHIFT_EN_TO_DIRECT_OR_BUFF_GPM2,	//GPM2~SE buf
	////			OUTC_SCAN_SDI_TO_DIRECT_OR_BUFF_GPM3);	//GPM3~SDI buf
	////mbits.DUT_i2c_off();

	////lwait (2 MSEC);

	apu12setcapload( GP_VBB_APU, APU12_FV, VBB_NOM, APU12_30V, APU12_100MA, 5, APU12_PIN_TO_VI );
	sp100set ( GP_VCP_SPU, SP_FV, 7, SP_30V, SP_10MA );
	//apu12set( GP_VREF_APU, APU12_FV, 3.3, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );

	ScanSetup(1);

	////FOR_EACH_SITE( site )
	////	payload[site] = TEST_CNTRL_UNLOCK_CODE;
	////serial_write( TEST_CNTRL_UNLOCK, payload, 2 );
	////

	////FOR_EACH_SITE( site )
	////	payload[site] = TESTMODE_ENABLE;
	////serial_write( TEST_CNTRL_1, payload, 2 );

	////FOR_EACH_SITE( site )															
	////	payload[site] = SCAN_ATSPEED | SCAN_MODE  ;//payload[site] = SCAN_CLK_BOOST1 | SCAN_ATSPEED | SCAN_MODE  ;
	////serial_write( SCAN_CNTRL, payload, 2 );	


	///////////////////////
	//set hardware for scan
	///////////////////////
	
	dssforcems ( DSS_ALL_ACTIVE_SITES, "---- ----");

	////cbitclose(	FG_TO_PIN15_OR_BUFFER_K4,	//K4~FG buff
	////			OUTC_TO_PIN2_OR_BUFFER_K6	//K6~SE		break F
	////			);  
	////
	////mbits.DUT_i2c();
	////gprclosem(	SPD_SCAN_CLK_TO_DIRECT_OR_BUFF_GPM1,	//GPM1~SClk buf
	////			//OUTB_SHIFT_EN_TO_DIRECT_OR_BUFF_GPM2,	//GPM2~SE buf
	////			OUTC_SCAN_SDI_TO_DIRECT_OR_BUFF_GPM3);	//GPM3~SDI buf
	////mbits.DUT_i2c_off();

	mbits.FPGAScanSetMode(SITE_A_NR);
	lwait (2 MSEC);

	dynamic1_return = mbits.FPGAScanResetScan();
	lwait (2 MSEC);

	dynamic1_return = mbits.FPGAScanRunLogic(DYNAMIC_START, DYNAMIC_STOP, 0, SCAN_DYNAMIC1_run_error_results, SCAN_DYNAMIC1_FirstStep_results, SCAN_DYNAMIC1_FirstVec_results, SCAN_DYNAMIC1_StepFails_results, SCAN_DYNAMIC1_VecFails_results );
	dynamic1_return = mbits.FPGAScanResetScan();

	msLogResultAll(DSIndex++, SCAN_DYNAMIC1_run_error_results);
	msLogResultAll(DSIndex++, SCAN_DYNAMIC1_FirstVec_results);
	msLogResultAll(DSIndex++, SCAN_DYNAMIC1_FirstStep_results);
	msLogResultAll(DSIndex++, SCAN_DYNAMIC1_StepFails_results);
	msLogResultAll(DSIndex++, SCAN_DYNAMIC1_VecFails_results);
	if fastBin() return FAILURE;



	///////////
	// CLEAN UP
	///////////
	//apu12set( GP_VREF_APU, APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	sp100set ( GP_VCP_SPU, SP_OFF, 0, SP_30V, SP_10MA );
	apu12setcapload( GP_VBB_APU, APU12_FV, 0.0, APU12_30V, APU12_100MA, 2, APU12_PIN_TO_VI );

	qmsset( GP_FF1_QMS, QMS_OFF, QMS_10KHZ );

	dssforcems ( DSS_ALL_ACTIVE_SITES, "---- ----");
	
	mbits.FPGAScanClearMode(SITE_A_NR);
		
		////cbitopen(	SPD_FORCE_DIS_K1,			//K1~break F SPD
		////			FG_TO_PULLUP,			//K3~FG pu
		////			FG_TO_PIN15_OR_BUFFER_K4,	//K4~FG buff
		////			FG_NFLT_FORCE_DIS_K5,		//K5~break F on FG and NFLT
		////			OUTC_TO_PIN2_OR_BUFFER_K6	//K6~SE		break F
		////			);  //neg spike here on vbb, -1.05V, <5ns
	
		////mbits.DUT_i2c();
		////gpropenm(	SPD_SCAN_CLK_TO_DIRECT_OR_BUFF_GPM1,	//GPM1~SClk buf
		////			//OUTB_SHIFT_EN_TO_DIRECT_OR_BUFF_GPM2,	//GPM2~SE buf
		////			OUTC_SCAN_SDI_TO_DIRECT_OR_BUFF_GPM3);	//GPM3~SDI buf	//OUT_C neg spike here, -2.26V, ~5ns
		////mbits.DUT_i2c_off();
		////lwait (2 MSEC);

	apu12setcapload( GP_VBB_APU, APU12_OFF, 0.0, APU12_30V, APU12_100MA, 2, APU12_PIN_TO_VI );
	apu12set (GP_PU_APU, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	
	mbits.set(	SCAN_VIH_PS0_o,
				VBB1_APU_o,
				VCP_SPU_o,
				LO_PIN3_SPU_o,
				_SPUB_GND_o,

				PWM_DCHAN_o,
				FG_DCHAN_o,

				PULLUP_APU_o,
				FF1_QMS_o
				//TEST_PIN7_QMS_o
				);
				
	cbitopen(	FG_TO_PULLUP,
				FG_PWM_REMOVE_FORCE,
				FF2_REMOVE_FORCE,
				OUTA_REMOVE_FORCE,
				OUTB_REMOVE_FORCE,
				OUTA_IN_TO_BUFFER,
				OUTB_IN_TO_BUFFER,
				FF2_IN_TO_BUFFER,
				PWM_TO_BUFFER,
				FG_TO_BUFFER
				);	
	lwait ( 2 MSEC );
	
	scan_test_time = ltime(2);
	//i2cmode( I2C_466KHZ );
	return( msSiteStat( MS_ALL ) ); // Return w/status

} // END_ETS_PRGFLOW_FUNC


void ScanSetup (int scan_type)
{
	int site;

	mbits.set( SCAN_VIH_PS0_c);
	lwait( 2 MSEC );

	// Connect FG pullup to readback Scan SDO and Vref APU as vref must be forced externally during scan !!!!!!! *************
	dssforcems ( DSS_ALL_ACTIVE_SITES, "0000 0000");

	cbitopen(	FG_TO_PULLUP,
				////FG_PWM_REMOVE_FORCE,
				////FF2_REMOVE_FORCE,
				////OUTA_REMOVE_FORCE,
				////OUTB_REMOVE_FORCE,
				////OUTA_IN_TO_BUFFER,
				////OUTB_IN_TO_BUFFER,
				////FF2_TO_BUFFER,
				PWM_TO_BUFFER,
				FG_TO_BUFFER
				);	

	mbits.set(	VBB1_APU_c,
				//VCP_SPU_c,
				//LO_PIN3_SPU_c,
				//_SPUB_GND_c,

				PWM_DCHAN_c,
				FG_DCHAN_c,

				PULLUP_APU_c,
				FF1_QMS_c
				//TEST_PIN7_QMS_c
				);
				

	lwait ( 2 MSEC );

	apu12setcapload( GP_VBB_APU, APU12_FV, VBB_NOM, APU12_30V, APU12_100MA, 2, APU12_PIN_TO_VI );			
	sp100set ( GP_VCP_SPU, SP_FV, 7, SP_30V, SP_10MA );
	apu12set (GP_PU_APU, APU12_FV, 2.5, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );		
	//apu12set (GP_PU_APU, APU12_FV, 2.5, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );	
	//apu12setcapload( GP_VREF_APU, APU12_FV, 3.3, APU12_10V, APU12_100MA, 2 , APU12_PIN_TO_VI );
	
	if ( GetUserSwitch( GP1 ))		//if trim is enabled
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
		payload[site] = 0x0;	//turn off the charge pump
	serial_write( 0xA5, payload, 2 );

	FOR_EACH_SITE( site )															
		payload[site] = (scan_type<<1 & SCAN_ATSPEED) | SCAN_MODE  ;//dynamic or static
	serial_write( SCAN_CNTRL, payload, 2 );	


	/////////////////////////////////////////////////////////////////////////		
	//										  ____D3_FG		Scan SDO
	//										 | ___D2_OUTC	Scan SDI
	//										 || __D1_SPD	Scan CLK		
	//					 					 ||| _D0_OUTB	Scan EN			
	//					 					 ||||
	dssforcems ( DSS_ALL_ACTIVE_SITES, "---- ----");
	
	////cbitclose(	SPD_FORCE_DIS_K1,			//K1~break F SPD
	////			FG_TO_PULLUP,			//K3~FG pu
	////			FG_TO_PIN15_OR_BUFFER_K4,	//K4~FG buff
	////			FG_NFLT_FORCE_DIS_K5,		//K5~break F on FG and NFLT
	////			OUTC_TO_PIN2_OR_BUFFER_K6	//K6~SE		break F
	////			//OUTB_TO_PIN8_OR_BUFFER_K13	//K13~SDI	break F
	////			);  
	
	cbitclose(	FG_TO_PULLUP,
				FG_PWM_REMOVE_FORCE,
				FF2_REMOVE_FORCE,
				OUTA_REMOVE_FORCE,
				OUTB_REMOVE_FORCE,
				//OUTB_IN_TO_BUFFER,
				//FF2_IN_TO_BUFFER,
				//PWM_TO_BUFFER,
				FG_TO_BUFFER
				);	
	lwait (2 MSEC);

	mbits.FPGAScanSetMode(SITE_A_NR);
	lwait ( 2 MSEC );
}
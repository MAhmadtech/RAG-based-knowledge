#include	"includes.h"
// Test Function: Continuity

ETS_PRGFLOW_FUNC Continuity( int DSIndex, LPCTSTR TestLabel )
{

	int _DSIndex = DSIndex;
	char* testName = ConvertTestLabeltoChar(TestLabel);

	CPP_TT_LOGGING_v2(1, 1, _DSIndex,testName); //start TestTime Logging  

	RESULTS_STR		AGND_results[NUM_SITES], 
					EPAD_results[NUM_SITES], 
					VBB_results[NUM_SITES], 
					VBRG_results[NUM_SITES],
					CP1_results[NUM_SITES],
					APU_ALL_LV_results[NUM_SITES*12],
					APU_ALL_HV_results[NUM_SITES*12],
					APU_SxL_ALL_results[NUM_SITES*3],
					SPU_ALL_results[NUM_SITES*3],
					DPU_ALL_results[NUM_SITES*13],
					MPU_results[NUM_SITES],
					APU_ODD_results[NUM_SITES*13],
					SPU_ODD_results[NUM_SITES],
					DPU_ODD_results[NUM_SITES*7],
					APU_EVEN_results[NUM_SITES*11],
					SPU_EVEN_results[NUM_SITES*2],
					DPU_EVEN_results[NUM_SITES*9],
					//Cap_MI[NUM_SITES],
					//Cap_MV[NUM_SITES],
					Gate_Leak_results[NUM_SITES*3],
					SDO_results[NUM_SITES];

	bool			enable_temp_sensor_meas=true;
	double			vdiode	= 99,
					ipin		= 99,
					vcont		= -0.2,	
					icont		= -1.0,	
					icont_epad,
					r_dpin		= 0.0499, // K ohms to multiply by mA
					stop_on_break = false,
					vbrg_leak_pos	= 50*0.75,
					Cx_leak_pos		= 15,	
					CP1_leak_pos	= 1.5,	
					CP2_leak_pos	= 2,	
					GHxleak_pos		= 7,	
					Sx_leak_pos		= 7,	
					Vbb_leak_pos	= 42,
					Vreg_leak_pos	= 1,	
					LogicIn_HV_pos	= 43.5, 
					Diag_HV_pos		= 9,	
					GLx_HV_pos		= 1,	
					LSSx_pos		= 1,	
					SPI_leak_pos	= 1,	
					SDO_leak_pos	= 1,
					SxL_leak_pos	= 0.5,	
					CSxM_leak_pos	= 1,	
					CSxP_leak_pos	= 1,	
					CSxO_leak_pos	= 1;	

					// New contact test leakage - set voltage here!!!!
					if( temperature == HOT )
					{
						vbrg_leak_pos	= 50*0.75,
						Cx_leak_pos		= 5,	
						CP1_leak_pos	= 1.5,	
						CP2_leak_pos	= 2,	
						GHxleak_pos		= 7,	
						Sx_leak_pos		= 7,	
						Vbb_leak_pos	= 42,
						Vreg_leak_pos	= 1,
						LogicIn_HV_pos	= 43.5,
						Diag_HV_pos		= 9,
						GLx_HV_pos		= 1,
						LSSx_pos		= 1,
						SPI_leak_pos	= 0.5,
						//SDO_leak_pos	= 1,
						SxL_leak_pos	= 0.5,
						CSxM_leak_pos	= 1,
						CSxP_leak_pos	= 1,
						CSxO_leak_pos	= 1;
					}

	LPCTSTR			ID_Station;
	//LPCTSTR			DUT_SN;
	char			tmp_buf[20];
	int				ID, site, i;

	//since real bad things can happen if a part fails contact we are overriding the SOF variable......
	SOF_state = GetTestMainVariable(STOP_ON_FAIL);

	if( stop_on_break )
		lwait(1 );

	icont_epad = 0.03;	// room or cold

	if( temperature == HOT )
		vcont	= -0.1;

	SetTestNumber( TestNmbr[DSIndex] );
    SetSubTestNumber( SubTestNmbr[DSIndex] );

	if(0) //20260127 Eval only. Quick board check dependent on unit present in test site for F/S nodes to be shorted at intended kelvin point. Check path from APU to DPIN to see path integrity
	{
		RESULTS_STR sdo_check[NUM_SITES];
		RESULTS_STR sdi_check[NUM_SITES];
		RESULTS_STR str_check[NUM_SITES];
		RESULTS_STR sck_check[NUM_SITES];
		
		//SDO
		cbitopen(C4_APU_to_SDO_or_CS3P);
		cbitclose(C34_SDO_to_QMS_DPIN_or_DPIN_via_BUFFER);
		lwait(3 MS);
		apu12set( APU21_SDO_CS3P_GP, APU12_FV, 6, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
		dpinviset( "DP4_SDO", DPIN_FI, 0.0, DPIN_8V, DPIN_32MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );
		lwait(3 MS);
		dpinmv( "DP4_SDO", 4000, 13.0, MS_ALL );
		groupgetresults( sdo_check, NUM_SITES );
		dpinviset( "DP4_SDO", DPIN_OFF, 0.0, DPIN_8V, DPIN_32MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );

		FOR_EACH_SITE(site)
			etsprintf("S0%d SDO_AP_FV_06V, SDO_DP_MV: %.6f\n", site + 1, sdo_check[site].value);
		
		apu12set( APU21_SDO_CS3P_GP, APU12_OFF, 0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
		lwait(3 MS);
		cbitopen(C34_SDO_to_QMS_DPIN_or_DPIN_via_BUFFER);

		//SDI
		cbitopen(C1_APU_to_STR_SDI_SCK_or_CS1M_CS2M_CP2);
		lwait(3 MS);
		apu12set( APU20_SDI_CS2M_GP, APU12_FV, 1, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
		dpinviset( "DP3_SDI", DPIN_FI, 0.0, DPIN_8V, DPIN_32MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );
		lwait(3 MS);
		dpinmv( "DP3_SDI", 4000, 13.0, MS_ALL );
		groupgetresults( sdi_check, NUM_SITES );
		dpinviset( "DP3_SDI", DPIN_OFF, 0.0, DPIN_8V, DPIN_32MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );

		FOR_EACH_SITE(site)
			etsprintf("S0%d SDI_AP_FV_01V, SDI_DP_MV: %.6f\n", site + 1, sdi_check[site].value);
		
		apu12set( APU20_SDI_CS2M_GP, APU12_OFF, 0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
		lwait(3 MS);
		
		//STR
		apu12set( APU17_STR_CS1M_GP, APU12_FV, 1, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
		dpinviset( "DP1_STR", DPIN_FI, 0.0, DPIN_8V, DPIN_32MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );
		lwait(3 MS);
		dpinmv( "DP1_STR", 4000, 13.0, MS_ALL );
		groupgetresults( str_check, NUM_SITES );
		dpinviset( "DP1_STR", DPIN_OFF, 0.0, DPIN_8V, DPIN_32MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );

		FOR_EACH_SITE(site)
			etsprintf("S0%d STR_AP_FV_01V, STR_DP_MV: %.6f\n", site + 1, str_check[site].value);
		
		apu12set( APU17_STR_CS1M_GP, APU12_OFF, 0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
		lwait(3 MS);

		//SCK
		apu12set( APU19_SCK_CP2_GP, APU12_FV, 1, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
		dpinviset( "DP2_SCK", DPIN_FI, 0.0, DPIN_8V, DPIN_32MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );
		lwait(3 MS);
		dpinmv( "DP2_SCK", 4000, 13.0, MS_ALL );
		groupgetresults( sck_check, NUM_SITES );
		dpinviset( "DP2_SCK", DPIN_OFF, 0.0, DPIN_8V, DPIN_32MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );

		FOR_EACH_SITE(site)
			etsprintf("S0%d SCK_AP_FV_01V, SCK_DP_MV: %.6f\n", site + 1, sck_check[site].value);
		
		apu12set( APU19_SCK_CP2_GP, APU12_OFF, 0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
		lwait(3 MS);
	}

	if (0)        //GetUserSwitch(GP5) )
	{
		lwait(1000 MS);
	}

	////if(	Post_Cont)
	////{
	////	dpinforce("ALLPins", "-R", DIG_HI, DIG_LO, MS_ALL );	
	////	
	////	cbita_open( 0xffff );
	////	cbitb_open( 0xffff );
	////	cbitc_open( 0xffff );
	////	cbitd_open( 0xffff );
	////	gprclear();
	////	lwait(3 MS);
	////	return( msSiteStat( MS_ALL ) );
	////}

	//TTR skip post cont at Probe cold and FT hot, turning off resources
	if(	Post_Cont && 
		Test_Coverage_Matrix[TTR_POST_CONT][test_location_temp] && test_location_temp == PROBE_COLD )
	{
		dpinforce("ALLPins", "-R", DIG_HI, DIG_LO, MS_ALL );	

		sp100setcapload( SPU3_UP4_VBB_S1_GP, SP_FV, 0.0, SP_100V, SP_100MA, 2 );
		lwait( 1 MS );
		apu12setcapload(APU15_VREG_CP1_GP, APU12_FV, 0.0, APU12_30V, APU12_10MA, 2, APU12_PIN_TO_VI );	// VREG
		lwait(1 MS );

		sp100setcapload( SPU3_UP4_VBB_S1_GP, SP_OFF, 0.0, SP_100V, SP_100MA, 2 );
		apu12setcapload(APU15_VREG_CP1_GP, APU12_OFF, 0.0, APU12_30V, APU12_10MA, 2, APU12_PIN_TO_VI );	// VREG

		hcmuxon( HCMUX_ALL, HCMxD_Relay, HCMUX_RESET_ON, HCMUX_WAIT_OFF );	// VBB, CP1, CP2, Vreg
		hcmuxon( MPU_HCM1_GP, HCMUX_FS_ALL, HCMUX_RESET_ON, HCMUX_WAIT_OFF );	// CA, CB, CC, VBB
		lwait(1 MS );
		mpuset( MPU_GP , MPU_FV_LO_CHAN, MPU_10V_4MA, 0.0, 0.004, -0.004 );
		lwait(1 MS );
		mpuset( MPU_GP , MPU_OFF, MPU_10V_4MA, 0.0, 0.004, -0.004 );
		hcmuxoff( HCMUX_ALL, HCMUX_FS_ALL, HCMUX_WAIT_OFF );
		
		cbita_open( 0xffff );
		cbitb_open( 0xffff );
		cbitc_open( 0xffff );
		cbitd_open( 0xffff );
		cbitclose(63);//enable gpr's
		gprclear();
		lwait(3 MS);

		if( location == PROBETEST )
		{
			apu12set( APU9_DIAG_CS1P_GP , APU_FV, 0, APU_10V, APU_1MA, PIN_TO_VI );
			apu12set( APU17_STR_CS1M_GP , APU_FV, 0, APU_10V, APU_1MA, PIN_TO_VI );
		
			apu12set( APU_CSxP_GP , APU_OFF, 0, APU_10V, APU_1MA, PIN_TO_VI );
			apu12set( APU_CSxM_GP , APU_OFF, 0, APU_10V, APU_1MA, PIN_TO_VI );
		}

		return( msSiteStat( MS_ALL ));
	}

	if( Post_Cont == FALSE)
	{
		SetTestMainVariable(STOP_ON_FAIL, 1);

		// Initial contact tests - reset trim code and variables
		FOR_EACH_SITE( site )
		{
			part_data[site].VBG_trim = 0;
			part_data[site].VBG_code = 0;

			part_data[site].OSC_trim = 0;
			part_data[site].OSC_code = 0;	

			part_data[site].TSD_trim = 0;
			part_data[site].TSD_code = 0;	

			part_data[site].CS1TCT_trim = 0;
			part_data[site].CS1TCT_code = 0;	

			part_data[site].CS2TCT_trim = 0;
			part_data[site].CS2TCT_code = 0;	

			part_data[site].CS3TCT_trim = 0;
			part_data[site].CS3TCT_code = 0;

			part_data[site].probe_lot_number = 0;
			part_data[site].probe_wafer_number = 0;
			part_data[site].probe_x_loc = 0;
			part_data[site].probe_y_loc = 0;

			part_data[site].itest = 0;
			part_data[site].eepost_status = 0;
			part_data[site].ptest = 0;
			part_data[site].ee_revision = 0;

		}

		// get Eagle number
		ID_Station = GetTestMainVariable( STATION_ID );

        if( strncmp( ID_Station, "<not specified>", strlen("<not specified>") ) == SUCCESS )
			Eagle_SN = -1;
        else
        {
            sscanf_s( ID_Station, "%5s%i", tmp_buf, _countof(tmp_buf), &ID );
            
            if( ID == 0 )
				sscanf_s( ID_Station, "%6s%i", tmp_buf, _countof(tmp_buf), &ID );

            Eagle_SN = ID;
        }
		///////////////////////////////////////////////
		// System ID, PIB ID & rev, [Probe Card ID & rev]
		///////////////////////////////////////////////
		FOR_EACH_SITE( site )
		{
			// ID_Eagle
			msLogResult( site, DSIndex, Eagle_SN );
			//msLogResult( site, DSIndex+1, dut_sn);

			// LOG HW INFO in Log Header
			char	Log_BDID[1000];
			if( Online )
				sprintf( Log_BDID, "TED-%s REV%s SN%d", EEPROM_FT.readback_TED, EEPROM_FT.readback_rev, EEPROM_FT.readback_SN_num_int);
			else
				sprintf( Log_BDID, "TED-%s REV%s SN%d", EEPROM_FT.readback_TED, "xxxx", 0);

			SetTestMainVariable( DUT_BOARD_ID, Log_BDID );


			// ID_PIB_SN
			msLogResult( site, DSIndex+3, EEPROM_FT.readback_SN_num_int );
			// ID_PIB_Match
			msLogResult( site, DSIndex+4, EEPROM_FT.TED_match );

		}
		
		if ( Handler2Use == RASCO2000 && (cas == A891991_5_EV || cas == A891991_3_EV) ) //CAS 20226/20227
		{
			double RASCO_Temp[] = {0.0, 0.0, 0.0, 0.0};

			// New method
			char response[1000];
			drv.handler_lib->User_request(":TEMP:ACTUAL?",response);
			ConvertRascoTempString(response, RASCO_Temp, sizeof(RASCO_Temp)/sizeof(double));
			// end new method (old drv function may be added in future driver release)


			FOR_EACH_SITE( site )
			{
				msLogResult(site, DSIndex+5 ,RASCO_Temp[site]);
			}
		}
		
		DSIndex+=7;
		SetSubTestNumber(SubTestNmbr[DSIndex]);
		if(fastBin()) return( msSiteStat( MS_ALL ) );

	}	// end if (!PostContinuity)
	else
	{
		dpinforce("ALLPins", "-R", DIG_HI, DIG_LO, MS_ALL );	

		sp100setcapload( SPU3_UP4_VBB_S1_GP, SP_FV, 0.0, SP_100V, SP_100MA, 2 );
		lwait( 1 MS );
		apu12setcapload(APU15_VREG_CP1_GP, APU12_FV, 0.0, APU12_30V, APU12_10MA, 2, APU12_PIN_TO_VI );	// VREG
		lwait(1 MS );

		sp100setcapload( SPU3_UP4_VBB_S1_GP, SP_OFF, 0.0, SP_100V, SP_100MA, 2 );
		apu12setcapload(APU15_VREG_CP1_GP, APU12_OFF, 0.0, APU12_30V, APU12_10MA, 2, APU12_PIN_TO_VI );	// VREG

		hcmuxon( HCMUX_ALL, HCMxD_Relay, HCMUX_RESET_ON, HCMUX_WAIT_OFF );	// VBB, CP1, CP2, Vreg
		hcmuxon( MPU_HCM1_GP, HCMUX_FS_ALL, HCMUX_RESET_ON, HCMUX_WAIT_OFF );	// CA, CB, CC, VBB
		lwait(1 MS );
		mpuset( MPU_GP , MPU_FV_LO_CHAN, MPU_10V_4MA, 0.0, 0.004, -0.004 );
		lwait(1 MS );
		mpuset( MPU_GP , MPU_OFF, MPU_10V_4MA, 0.0, 0.004, -0.004 );
		hcmuxoff( HCMUX_ALL, HCMUX_FS_ALL, HCMUX_WAIT_OFF );
		
		cbita_open( 0xffff );
		cbitb_open( 0xffff );
		cbitc_open( 0xffff );
		cbitd_open( 0xffff );
		cbitclose(63);//enable gpr's
		gprclear();
		lwait(3 MS);

		if( location == PROBETEST )
		{
			apu12set( APU9_DIAG_CS1P_GP , APU_OFF, 0, APU_10V, APU_1MA, PIN_TO_VI );
			apu12set( APU17_STR_CS1M_GP , APU_OFF, 0, APU_10V, APU_1MA, PIN_TO_VI );
		
			apu12set( APU_CSxP_GP , APU_OFF, 0, APU_10V, APU_1MA, PIN_TO_VI );
			apu12set( APU_CSxM_GP , APU_OFF, 0, APU_10V, APU_1MA, PIN_TO_VI );
		}
	}
	
	// This will measure the temperature of the PC board in Probe at HOT
	// NOTE: This is not intended for production!
	if( Post_Cont == FALSE)
	{
		// OS_ProbeCard_Temp_ComponentSide
		// OS_ProbeCard_Temp_ChamberSide
		// Temp_Sensor_Chk( DSIndex );

		DSIndex+=2;
		SetSubTestNumber(SubTestNmbr[DSIndex]);
	}	

	alarmset( ALARM_CLAMP, OFF );
	alarmset( ALARM_OVERRANGE, OFF );
	alarmset( ALARM_KELVIN, OFF );
	alarmset( ALARM_TEMPERATURE, OFF );

	//if( location == PROBETEST )
	//	cbitclose( C12_VBRG_to_VBB_or_MTX1 );	//remove VBRG from VBB

	//Check PAD and AGND first

	// TTR, skip AGND and EPAD at post cont for FT cold and Probe Room (since the other two are skipped)
	if( Post_Cont && 
		Test_Coverage_Matrix[TTR_POST_CONT][test_location_temp] )
	{	
		DSIndex+=2;
		SetSubTestNumber(SubTestNmbr[DSIndex]);
	}
	else
	{
		if( location == PACKAGETEST )
			cbitclose(	C54_APU_to_LSSB_or_AGND, 
						C13_APU_to_LSSA_or_EPAD );
		else
		{
			apu12kelvinmode( -1, APU12_KELVIN_ON );

			if( Handler2Use==HANDTEST ) 
				cbitclose(	C10_CSxM_to_AGND_or_APU,
							C54_APU_to_LSSB_or_AGND );

			else
				cbitclose(	C54_APU_to_LSSB_or_AGND);
		}
		lwait(3 MS );

		
		apu12set( APU13_LSSB_AGND_GP, APU12_FI, icont, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );

		if( location == PACKAGETEST )
			//apu12set( APU12_LSSA_EPAD_GP, APU12_FI, icont_epad, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );
			apu12set( APU12_LSSA_EPAD_GP, APU12_FI, icont_epad, APU12_30V, APU12_1MA, APU12_PIN_TO_VI );

		lwait(3 MS );
		apu12mv( APU13_LSSB_AGND_GP, 21, 11 );
	//	apu12mv( APU13_LSSB_AGND_GP, 200, 11 );
		groupgetresults( AGND_results, NUM_SITES );
		msScaleDataAll( 1E3, AGND_results, NUM_SITES );

		// the package parts have the grounds shorted so you won't see a diode
		if( location==PROBETEST )	
		{
			FOR_EACH_SITE( site )
			{
				AGND_results[site].value= -600;
			}
		}
		
		// OS_PRE_9_AGND_FI
		msLogResultAll( DSIndex++, AGND_results );
		if(fastBin()) return( msSiteStat( MS_ALL ) );

		if( location == PACKAGETEST )
		{
			apu12mv( APU12_LSSA_EPAD_GP, 21, 11 );
			groupgetresults( EPAD_results, NUM_SITES );
			// OS_PRE_49_EPAD_FI
			msLogResultAll( DSIndex++, EPAD_results );
			if(fastBin()) return( msSiteStat( MS_ALL ) );
		}
		else
			SetSubTestNumber(SubTestNmbr[++DSIndex]);

		apu12set( APU13_LSSB_AGND_GP, APU12_FV, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );

		if( location == PACKAGETEST )
			apu12set( APU12_LSSA_EPAD_GP, APU12_FV, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );

		lwait(1 MS );
		apu12set( APU13_LSSB_AGND_GP, APU12_OFF, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );

		if( location == PACKAGETEST )
			apu12set( APU12_LSSA_EPAD_GP, APU12_OFF, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );

		if( location == PACKAGETEST )
			cbitopen( C54_APU_to_LSSB_or_AGND, C13_APU_to_LSSA_or_EPAD, C55_DGS_to_AGND_or_PGND);
		else
		{
			cbitopen(	C54_APU_to_LSSB_or_AGND );
		}
		lwait(3 MS );
	}

	//check contact on VBB with APU
	lwait(7 MS);

	// Short Vbrg to GND via MTX (adjacent pin shorting check)
	//maton( MTX_SPU0L_GP, MTX1_VBRG_GP, FALSE ); 
	gprclosem( GPM_UP4_APU_GP );
	lwait(3 MS );

	apu12set( APU23_VBB_VOOS_GP, APU12_FI, icont, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );

	lwait(3 MS );
	apu12mv( APU23_VBB_VOOS_GP, 21, 11 );
	groupgetresults( VBB_results, NUM_SITES );

	// OS_PRE_7_VBB_FI
	msLogResultAll( DSIndex++, VBB_results );
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	if( !Post_Cont )
		store_contact_data( type_FIMV, cont_pre_VBB, VBB_results );
	else
		store_contact_data( type_FIMV, cont_post_VBB, VBB_results );

	// run  neg leakage on VBB - need low clamp value, but it will require long wait with 0.1uF cap - should take about 30uS
	apu12set( APU23_VBB_VOOS_GP, APU12_FV, vcont, APU12_10V, APU12_1MA, APU12_PIN_TO_VI ); 

	lwait(5 MS);
	apu12mi( APU23_VBB_VOOS_GP, APU12_MI_1X, 52, 10 ); 
	
   	groupgetresults( VBB_results, NUM_SITES );
	msScaleDataAll( 1E3, VBB_results, NUM_SITES);

	// OS_PRE_7_VBB_FV_NEG
	msLogResultAll( DSIndex++, VBB_results );
	if(fastBin()) return( msSiteStat( MS_ALL ) );
	
	if( !Post_Cont )
		store_contact_data( type_FVMI_neg, cont_pre_VBB, VBB_results );
	else
		store_contact_data( type_FVMI_neg, cont_post_VBB, VBB_results );

	//apu12set( APU23_VBB_VOOS_GP, APU12_FV, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI ); //Coach 
	apu12set( APU23_VBB_VOOS_GP, APU12_OFF, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	lwait(3 MS );

	//Run VBRG contact with VBB (APU) ground
	matoff( MTX_SPU0L_GP, MTX1_VBRG_GP, FALSE ); 
	//maton( MTX_SPU0H_GP, MTX1_VBRG_GP, FALSE );
	maton( MTX_SPU2H_GP, MTX1_VBRG_GP, FALSE );
	cbitclose( C12_VBRG_to_VBB_or_MTX1 );
	lwait(3 MS );

	//sp100set( SPU0_MTX_VBRG_UP1_CA_GP, SP_FI, icont, SP_10V, SP_2MA );
	sp100set( SPU2_MTX_VREG_UP3_CC_GP, SP_FI, icont, SP_10V, SP_2MA );
	lwait(3 MS );
	
	//sp100mv(SPU0_MTX_VBRG_UP1_CA_GP , SP_MV_1X, SP_MI_1X, 21, 11 );
	sp100mv(SPU2_MTX_VREG_UP3_CC_GP , SP_MV_1X, SP_MI_1X, 21, 11 );
	groupgetresults( VBRG_results, NUM_SITES );

	// OS_PRE_8_VBRG_FI
	msLogResultAll( DSIndex++, VBRG_results );
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	if( !Post_Cont )
		store_contact_data( type_FIMV, cont_pre_VBRG, VBRG_results );
	else
		store_contact_data( type_FIMV, cont_post_VBRG, VBRG_results );

	apu12set( APU23_VBB_VOOS_GP, APU12_OFF, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	//sp100set( SPU0_MTX_VBRG_UP1_CA_GP, SP_FV, 0.0, SP_10V, SP_2MA );
	sp100set( SPU2_MTX_VREG_UP3_CC_GP, SP_FV, 0.0, SP_10V, SP_2MA );
	lwait(3 MS );

	//Run Leakage on VBRG force 0V
	//sp100set( SPU0_MTX_VBRG_UP1_CA_GP, SP_FV, vcont, SP_10V, SP_2MA );
	sp100set( SPU2_MTX_VREG_UP3_CC_GP, SP_FV, vcont, SP_10V, SP_2MA );
	lwait(3 MS );

	//sp100mi( SPU0_MTX_VBRG_UP1_CA_GP, SP_MV_1X, SP_MI_1X, 21, 11 );
	sp100mi( SPU2_MTX_VREG_UP3_CC_GP, SP_MV_1X, SP_MI_1X, 21, 11 );
	groupgetresults( VBRG_results, NUM_SITES );
	msScaleDataAll( 1E3, VBRG_results, NUM_SITES);

	// OS_PRE_8_VBRG_FV_NEG
	msLogResultAll( DSIndex++, VBRG_results );
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	if( !Post_Cont )
		store_contact_data( type_FVMI_neg, cont_pre_VBRG, VBRG_results );
	else
		store_contact_data( type_FVMI_neg, cont_post_VBRG, VBRG_results );

	//sp100set( SPU0_MTX_VBRG_UP1_CA_GP, SP_FV, vbrg_leak_pos, SP_100V, SP_1MA );
	sp100set( SPU2_MTX_VREG_UP3_CC_GP, SP_FV, vbrg_leak_pos, SP_100V, SP_1MA );
	lwait(3 MS );

	//sp100mi( SPU0_MTX_VBRG_UP1_CA_GP, SP_MV_1X, SP_MI_1X, 21, 11 );
	sp100mi( SPU2_MTX_VREG_UP3_CC_GP, SP_MV_1X, SP_MI_1X, 21, 11 );
	groupgetresults( VBRG_results, NUM_SITES );
	msScaleDataAll( 1E3, VBRG_results, NUM_SITES);

	// OS_PRE_8_VBRG_FV_POS
	//msLogResultAll( DSIndex++, VBRG_results );
	SetSubTestNumber( SubTestNmbr[++DSIndex]);
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	if( !Post_Cont )
		store_contact_data( type_FVMI_pos, cont_pre_VBRG, VBRG_results );
	else
		store_contact_data( type_FVMI_pos, cont_post_VBRG, VBRG_results );

	//sp100set( SPU0_MTX_VBRG_UP1_CA_GP, SP_FV, 0.0, SP_10V, SP_2MA );
	sp100set( SPU2_MTX_VREG_UP3_CC_GP, SP_FV, 0.0, SP_10V, SP_2MA );
	lwait(3 MS );

	// Then, tie VBB to VBRG on SPU and force 0V
	//sp100set( SPU0_MTX_VBRG_UP1_CA_GP, SP_OFF, 0.0, SP_10V, SP_2MA );
	sp100set( SPU2_MTX_VREG_UP3_CC_GP, SP_OFF, 0.0, SP_10V, SP_2MA );
	apu12set( APU23_VBB_VOOS_GP, APU12_OFF, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	
	cbitopen( C12_VBRG_to_VBB_or_MTX1 );
	lwait(3 MS);
//	matoff( MTX_SPU0H_GP, MTX1_VBRG_GP, FALSE );
	matoff( MTX_SPU2H_GP, MTX1_VBRG_GP, FALSE );
	gpropenm( GPM_UP4_APU_GP );
	gprclosem( GPM_UP4_SPU_GP );
	lwait(3 MS );

	sp100set( SPU3_UP4_VBB_S1_GP, SP_FV, 0.0, SP_10V, SP_200MA );

	//Run Contact on other pins (-1mA)
	gprclosem(	GPM_UP1_SPU_GP,
				GPM_UP2_SPU_GP,
				GPM_UP3_SPU_GP );
	lwait(3 MS ); //added settling from 3mS to stabilize CA

	hcmuxon( MPU_HCM3_GP, HCMxD_Relay , HCMUX_RESET_ON, HCMUX_WAIT_OFF );
	lwait(3 MS ); //added settling from 3mS to stabilize CA

	cbitclose(	C1_APU_to_STR_SDI_SCK_or_CS1M_CS2M_CP2,
				C48_DPIN_to_HC_LC,
				C45_DPIN_to_HB_LB,
				C22_DPIN_to_HA_LA,
				C8_DPIN_to_RESET_EN,
				C6_APU_to_RESET_or_CS1O_and_APU_to_EN_or_CS2O,
				C0_APU_to_DIAG_or_CS1P,
				C2_APU_to_Sx,
				C4_APU_to_SDO_or_CS3P,
				C5_APU_to_HA_LA_or_GHA_GLA,
				C31_AMP_INPUTS_to_GND_DIV_or_APU,
				C35_APU_to_SAL_or_CS2P );
	lwait(3 MS);
	cbitclose(	C37_APU_to_SBL_or_CS3O,
				C39_APU_to_SCL_or_CS3M,
				C40_DIAG_to_APU_QMS_or_DPIN,
				C42_APU_to_NC_VOOS,
				C44_DPIN_to_GHx_GLx_CSAMP_or_SAL_SBL_SCL,
				C47_APU_to_SCK_or_CP2,
				C52_APU_to_HB_LB_or_GHB_GLB,
				C53_APU_to_HC_LC_or_GHC_GLC );
	lwait(7 MS ); //added settling from 3mS to stabilize CA

	sp100set( SPU_CONT_ALL_GP, SP_FV, 0, SP_10V, SP_20MA );
	lwait(7 MS );
	sp100set( SPU_CONT_ALL_GP, SP_OFF, 0, SP_10V, SP_20MA );
	lwait(7 MS );
	//dpinviset( "No_SxL", DPIN_FI, icont, DPIN_10V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );
	//apu12set( APU_CONT_ALL_LV_GP, APU12_FI, icont, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	//apu12set( APU_CONT_ALL_HV_GP, APU12_FI, -0.26, APU12_30V, APU12_1MA, APU12_PIN_TO_VI );

	//hcmuxon( MPUH_HCM0_GP, HCMUX_FS_3, HCMUX_RESET_ON, HCMUX_WAIT_OFF );
	//mpuset( MPU_GP , MPU_FV_LO_CHAN, MPU_10V_40MA, 0.0, 0.04, -0.04 );

	// Force GHx to GND - negative current on Cx should forward bias body diode of hi side GHx
	//apu12set( APU_GHX_GP, APU12_FV, 0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );

	sp100set( SPU_CONT_ALL_GP, SP_FI, icont, SP_10V, SP_2MA );
	//mpuset( MPU_GP, MPU_FI_LO_CHAN, MPU_10V_4MA, icont/1E3, 5, -5 );
	lwait(10 MS );	//was 7	//reduced from 100ms JD 4/21/25
	
	////sp100mv(SPU_CONT_ALL_GP , SP_MV_1X, SP_MI_1X, 500, 13 ); 
	////lwait(7 MS );
	sp100mv(SPU_CONT_ALL_GP , SP_MV_1X, SP_MI_1X, 500, 13 ); //remeasure, to get stable reading
	lwait(7 MS );
	groupgetresults( SPU_ALL_results, NUM_SITES*3 );

	//apu12set( APU_GHX_GP, APU12_OFF, 0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	//mpuset( MPU_GP , MPU_OFF, MPU_10V_40MA, 0.0, 0.04, -0.04 );
	//hcmuxoff( MPUH_HCM0_GP, HCMUX_FS_3, HCMUX_WAIT_OFF);

	// OS_PRE_2_CA_FI
	// OS_PRE_45_CB_FI
	// OS_PRE_40_CC_FI
	for(i=0;i<3;i++)
	{
		//etsprintf("1 %d%d \n", TestNmbr[DSIndex], SubTestNmbr[DSIndex]);
		msLogResultAll( DSIndex++, SPU_ALL_results, NUM_SITES*3, i, 3 );
	}
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	store_contact_data_SPU_CONT_ALL( SPU_ALL_results );

	sp100set( SPU_CONT_ALL_GP, SP_FI, 0.0, SP_10V, SP_2MA );
	apu12set( APU_CONT_ALL_LV_GP, APU12_FV, 0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	lwait(7 MS);
	apu12set( APU_CONT_ALL_LV_GP, APU12_FI, icont, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	lwait(7 MS);

	//CS1O,		CS3O,		CS1P,		CS3M,		CS2M,		CS3P,		CS2O,		CS2P,		CS1M,		CP2,		VOOS,	
	apu12mv( APU_CONT_ALL_LV_GP, 21, 11 );
	groupgetresults( APU_ALL_LV_results, NUM_SITES*11 );
	
	//break out CP1 separately
	apu12set( APU19_SCK_CP2_GP, APU12_OFF, 0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	lwait(1 MS);
	apu12set( APU19_SCK_CP2_GP, APU12_FV, 0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	lwait(3 MS);
	apu12set( APU15_VREG_CP1_GP, APU12_FI, icont, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	lwait(5 MS);
	apu12mv( APU15_VREG_CP1_GP, 50, 11 );// was 21
	groupgetresults( CP1_results, NUM_SITES );

	////FOR_EACH_SITE( site )
	////{
	////	APU_ALL_LV_results[site*12+3].value = CP1_results[site].value;
	////}

	// OS_PRE_35_CS1O_FI
	// OS_PRE_29_CS3O_FI
	// OS_PRE_33_CS1P_FI
	// OS_PRE_28_CS3M_FI
	// OS_PRE_31_CS2M_FI
	// OS_PRE_27_CS3P_FI
	// OS_PRE_32_CS2O_FI
	// OS_PRE_30_CS2P_FI
	// OS_PRE_34_CS1M_FI
	// OS_PRE_4_CP2_FI
	// OS_PRE_10_VOOS_FI	
	// OS_PRE_5_CP1_FI
	for(i=0;i<11;i++)
	{
		//etsprintf("2 %d.%d \n", TestNmbr[DSIndex], SubTestNmbr[DSIndex]);
		msLogResultAll( DSIndex++, APU_ALL_LV_results , NUM_SITES*11, i, 11 );
	}
	msLogResultAll( DSIndex++, CP1_results, NUM_SITES );
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	store_contact_data_APU_CONT_ALL_LV( APU_ALL_LV_results );

	//cbitopen(C2_APU_to_Sx, C52_APU_to_HB_LB_or_GHB_GLB);	//evaluate open connection to see fail signature of site 4 compared to known good sites
	lwait(3 MS);

	RESULTS_STR temp1[NUM_SITES];
	if(0) //experiment continuity test APU group 1 at a time
	{
		apu12set( APU_CONT_ALL_HV_GP, APU12_OFF, 0.0, APU12_30V, APU12_1MA, APU12_PIN_TO_VI );
		
		//APU4_GHB_HB_GP
		apu12set( APU4_GHB_HB_GP, APU12_FI, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
		apu12set( APU4_GHB_HB_GP, APU12_FI, -0.26, APU12_30V, APU12_1MA, APU12_PIN_TO_VI );
		lwait(7 MS);
		apu12mv( APU4_GHB_HB_GP, 100, 4000 );
		groupgetresults( temp1, NUM_SITES );
		//FOR_EACH_SITE(site)
			//etsprintf("APU4_GHB_HB_GP Results: %.6f\n", temp1[site].value);
		apu12set( APU4_GHB_HB_GP, APU12_FI, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
		apu12set( APU4_GHB_HB_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );

		//APU11_CB_SB_GP
		apu12set( APU11_CB_SB_GP, APU12_FI, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
		apu12set( APU11_CB_SB_GP, APU12_FI, -0.26, APU12_30V, APU12_1MA, APU12_PIN_TO_VI );
		lwait(7 MS);
		apu12mv( APU11_CB_SB_GP, 100, 4000 );
		groupgetresults( temp1, NUM_SITES );
		//FOR_EACH_SITE(site)
			//etsprintf("APU11_CB_SB_GP Results: %.6f\n", temp1[site].value);
		apu12set( APU11_CB_SB_GP, APU12_FI, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
		apu12set( APU11_CB_SB_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );

		apu12set( APU_CONT_ALL_HV_GP, APU12_OFF, 0.0, APU12_30V, APU12_1MA, APU12_PIN_TO_VI );
	}
	//cbitclose(C59_GHx_to_CAP);
	//lwait(3000);
//apu12set( APU19_SCK_CP2_GP, APU12_FI, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//apu12set( APU_CONT_ALL_LV_GP, APU12_FI, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//apu12set( APU_CONT_ALL_HV_GP, APU12_FI, -0.26, APU12_30V, APU12_1MA, APU12_PIN_TO_VI );
//lwait(7 MS);
//
//apu12mv( APU_CONT_ALL_HV_GP, 21, 11 );
//groupgetresults( APU_ALL_HV_results, NUM_SITES*12 );

// OS_PRE_47_GLA_FI
// OS_PRE_43_GHB_FI
// OS_PRE_38_GLC_FI
// OS_PRE_1_SA_FI
// OS_PRE_41_LSSB_FI
// OS_PRE_39_SC_FI
// OS_PRE_48_GHA_FI
// OS_PRE_42_GLB_FI
// OS_PRE_38_GHC_FI
// OS_PRE_44_SB_FI
// OS_PRE_46_LSSA_FI
// OS_PRE_36_LSSC_FI
//for(i=0;i<12;i++)
//{
//	etsprintf("3 %d.%d \n", TestNmbr[DSIndex], SubTestNmbr[DSIndex]);
//	msLogResultAll( DSIndex++, APU_ALL_HV_results, NUM_SITES*12, i, 12 );
//}
//apu12set( APU_CONT_ALL_HV_GP, APU12_FI, 0.0, APU12_30V, APU12_1MA, APU12_PIN_TO_VI );

	// *** New code to reduce min voltage on LSSx, Sx, GLx and GHx pins
	
	RESULTS_STR			Sx_FIMV[NUM_SITES*3],
						LSSx_FIMV[NUM_SITES*3],
						GHx_FIMV[NUM_SITES*3],
						GLx_FIMV[NUM_SITES*3];

	apu12set( APU15_VREG_CP1_GP, APU12_FV, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	lwait(3 MS);
	apu12set( APU19_SCK_CP2_GP, APU12_FI, -1.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	apu12set( APU_CONT_ALL_LV_GP, APU12_FV, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );


	// Testing Sx pins
	apu12set( APU_LSSX_GP, APU12_FV, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	apu12set( APU_GHX_GP, APU12_FV, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	apu12set( APU_GLX_GP, APU12_FV, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	apu12set( APU_Sx_GP, APU12_FI, 1.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	lwait(7 MS);
	apu12mv( APU_Sx_GP, 52, 10.0 );
	groupgetresults( Sx_FIMV, NUM_SITES*3 );

	// Testing LSSx pins
	apu12set( APU_Sx_GP, APU12_FV, 0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	apu12set( APU_LSSX_GP, APU12_FI, 1.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	lwait(7 MS);
	apu12mv( APU_LSSX_GP, 52, 10.0 );
	groupgetresults( LSSx_FIMV, NUM_SITES*3 );

	// Testing GHx pins
	apu12set( APU_LSSX_GP, APU12_FV, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	apu12set( APU_GHX_GP, APU12_FI, -1.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	lwait(7 MS);
	apu12mv( APU_GHX_GP, 52, 10.0 );
	groupgetresults( GHx_FIMV, NUM_SITES*3 );

	// Testing GLx pins
	apu12set( APU_GHX_GP, APU12_FV, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	apu12set( APU_GLX_GP, APU12_FI, -1.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	lwait(7 MS);
	apu12mv( APU_GLX_GP, 52, 10.0 );
	groupgetresults( GLx_FIMV, NUM_SITES*3 );

	apu12set( APU_GLX_GP, APU12_FV, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	// At this point SSx, Sx, GLx and GHx pins are all forcing 0V


	// OS_PRE_1_SA_FI
	// OS_PRE_44_SB_FI
	// OS_PRE_39_SC_FI
	for(i=0;i<3;i++)
		msLogResultAll( DSIndex++, Sx_FIMV, NUM_SITES*3, i, 3 );

	// OS_PRE_46_LSSA_FI
	// OS_PRE_41_LSSB_FI
	// OS_PRE_36_LSSC_FI
	for(i=0;i<3;i++)
		msLogResultAll( DSIndex++, Sx_FIMV, NUM_SITES*3, i, 3 );
			
	// OS_PRE_48_GHA_FI
	// OS_PRE_43_GHB_FI
	// OS_PRE_38_GHC_FI
	for(i=0;i<3;i++)
		msLogResultAll( DSIndex++, GHx_FIMV, NUM_SITES*3, i, 3 );

	// OS_PRE_47_GLA_FI
	// OS_PRE_42_GLB_FI
	// OS_PRE_38_GLC_FI
	for(i=0;i<3;i++)
		msLogResultAll( DSIndex++, GLx_FIMV, NUM_SITES*3, i, 3 );

	if(fastBin()) return( msSiteStat( MS_ALL ) );

	store_contact_data_APU_CONT_ALL_HV( APU_ALL_HV_results );

	apu12set( APU_GLX_GP, APU12_OFF, 0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	apu12set( APU3_GLA_LA_GP, APU12_FV, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	mpuset( MPU_GP, MPU_FI_LO_CHAN, MPU_10V_4MA, -2.0/1E3, 5, -5 );
	lwait(3 MS);

	mpumv( MPU_GP, 21, 11 );
	groupgetresults( MPU_results, NUM_SITES );

	apu12set( APU5_GLB_LB_GP, APU12_FV, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	apu12set( APU7_GLC_LC_GP, APU12_FV, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );


	// OS_PRE_3_Vreg_FI
	msLogResultAll( DSIndex++, MPU_results );
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	if( !Post_Cont )
		store_contact_data( type_FIMV, cont_pre_Vreg, MPU_results );
	else
		store_contact_data( type_FIMV, cont_post_Vreg, MPU_results );
	
	mpuset( MPU_GP, MPU_FV_LO_CHAN, MPU_10V_4MA, 0.0, 0.004, -0.004 );
	dpinviset( "No_SxL", DPIN_FV, 0.0, DPIN_8V, DPIN_32MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );
	lwait(3 MS);
	dpinviset( "No_SxL", DPIN_OFF, 0.0, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );
	lwait(3 MS);
	//dpinviset( "No_SxL", DPIN_FI, icont, DPIN_10V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );
	dpinviset( "No_SxL", DPIN_FI, icont, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );//Pilot Lot Yield Improvement,use minimum voltage range
	lwait(50 MS); //was 20MS

	dpinmv( "No_SxL", 50, 13.0, MS_ALL ); //original
	groupgetresults( DPU_ALL_results, NUM_SITES*13 );
	FOR_EACH_SITE( site )
	{
		for(i=0;i<13;i++)
			DPU_ALL_results[i*NUM_SITES+site].value -= icont*r_dpin;
	}

	//test SDO separately
	apu12set( APU_CONT_ALL_LV_GP, APU12_OFF, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	apu12set( APU15_VREG_CP1_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	cbitopen( C4_APU_to_SDO_or_CS3P );
	lwait(3 MS );
	
	apu12set( APU21_SDO_CS3P_GP , APU12_FI, icont, APU12_10V, APU12_1MA);
	lwait(2 MS );
	apu12mv( APU21_SDO_CS3P_GP, 21, 11 );
	groupgetresults( SDO_results, NUM_SITES);

	apu12set( APU21_SDO_CS3P_GP, APU12_OFF, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );

	FOR_EACH_SITE(site)
	{
		DPU_ALL_results[16+site].value = SDO_results[site].value;
	}

	dpinviset( "No_SxL", DPIN_FI, 0.0, DPIN_10V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );
	lwait(3 MS);

	// OS_PRE_17_DIAG_FI
	// OS_PRE_13_STR_FI
	// OS_PRE_14_SCK_FI
	// OS_PRE_15_SDI_FI
	// OS_PRE_16_SDO_FI
	// OS_PRE_11_Enable_FI
	// OS_PRE_18_HA_FI
	// OS_PRE_19_LA_FI
	// OS_PRE_20_HB_FI
	// OS_PRE_21_LB_FI
	// OS_PRE_22_HC_FI
	// OS_PRE_23_LC_FI
	// OS_PRE_12_Reset_FI

	for(i=0;i<13;i++)
		msLogResultAll( DSIndex++, DPU_ALL_results , NUM_SITES*13, i*NUM_SITES, 1 );
	if(fastBin()) return( msSiteStat( MS_ALL ) );
		
	store_contact_data_DPU_CONT_ALL( DPU_ALL_results );

	apu12set( APU_CONT_ALL_LV_GP, APU12_OFF, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	apu12set( APU15_VREG_CP1_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	apu12set( APU_CONT_ALL_HV_GP, APU12_OFF, 0.0, APU12_30V, APU12_1MA, APU12_PIN_TO_VI );
	//apu12set( APU_CONT_ALL_HV_GP, APU12_OFF, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	sp100set( SPU_CONT_ALL_GP, SP_OFF, 0.0, SP_10V, SP_2MA );
	dpinviset( "No_SxL", DPIN_OFF, 0.0, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );
	mpuset( MPU_GP, MPU_OFF, MPU_10V_4MA, 0.0, 0.004, -0.004 );
	lwait(2 MS );

	////////////////////////////////////////////////////////
	// SxL Pins
	////////////////////////////////////////////////////////

	cbitopen(	C35_APU_to_SAL_or_CS2P,
				C37_APU_to_SBL_or_CS3O,
				C39_APU_to_SCL_or_CS3M );
	lwait(3 MS);

	apu12set( APU_SxL_GP, APU12_FI, icont, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	lwait(3 MS );
	
	//SAL,		SBL,		SCL,	
	apu12mv( APU_SxL_GP, 21, 11 );
	groupgetresults( APU_SxL_ALL_results, NUM_SITES*3 );

	// OS_PRE_24_SAL_FI
	// OS_PRE_25_SBL_FI
	// OS_PRE_26_SCL_FI
	for(i=0;i<3;i++)
		msLogResultAll( DSIndex++, APU_SxL_ALL_results , NUM_SITES*3, i, 3 );
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	apu12set( APU_SxL_GP, APU12_OFF, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	
	cbitclose(	C35_APU_to_SAL_or_CS2P,
				C37_APU_to_SBL_or_CS3O,
				C39_APU_to_SCL_or_CS3M );

	cbitopen(	C11_2p2UF_to_BLEEDER_or_VREG );
	lwait(3 MS);

	////////////////////////////////////////////////////////
	// New HV leakage on Cx pins 
	////////////////////////////////////////////////////////

	// Inserted tests here - all CX pins are connected to SPU (needed for HV leakage test)
	// Why not? 
	sp100set( SPU_CONT_ALL_GP, SP_FV, Cx_leak_pos, SP_30V, SP_1MA );
	lwait(20 MS );
	sp100mi( SPU_CONT_ALL_GP , SP_MV_1X, SP_MI_10X, 50, 11 );		// 100uA effective range
	groupgetresults( SPU_ALL_results, NUM_SITES*3 );
	msScaleDataAll( 1E3, SPU_ALL_results, NUM_SITES*3 );	//Datalog in uA

	sp100set( SPU_CONT_ALL_GP, SP_FV, 0.0, SP_10V, SP_2MA );

	// OS_PRE_2_CA_FV_POS
	// OS_PRE_45_CB_FV_POS
	// OS_PRE_40_CC_FV_POS
	for(i=0;i<3;i++)
		msLogResultAll( DSIndex++, SPU_ALL_results, NUM_SITES*3, i, 3 );
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	store_contact_data_SPU_CONT_ALL_POS_FV( SPU_ALL_results );

	

	//Run Leakage on all other pins with VBB\VBRG tied
	//Odd Pins

	gprclosek( GPK18 );
	lwait(3 MS);
	apu12set( APU_CONT_ODD_GP, APU12_FV, vcont, APU12_10V, APU12_100UA, APU12_PIN_TO_VI );
	sp100set( SPU_CONT_ODD_GP, SP_FV, vcont, SP_10V, SP_20UA );
	dpinviset( "OddPins", DPIN_FV, vcont, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );
	mpuset( MPU_GP, MPU_FV_LO_CHAN, MPU_10V_400UA, vcont, 0.0004, -0.0004 );
	lwait(7 MS );
	
	apu12mi( APU_CONT_ODD_GP, APU12_MI_1X, 105, 11 );
	groupgetresults( APU_ODD_results, NUM_SITES*13 );
	msScaleDataAll( 1E3, APU_ODD_results, NUM_SITES*13);
	//CS1O,		GLA,	GHB,	GLC,	CS3O,	CS1P,	SA,		LSSB,	CP1,	CS3M,	CS2M,	CS3P,	SC

	// OS_PRE_35_CS1O_FV_NEG
	// OS_PRE_47_GLA_FV_NEG
	// OS_PRE_43_GHB_FV_NEG
	// OS_PRE_37_GLC_FV_NEG
	// OS_PRE_29_CS3O_FV_NEG
	// OS_PRE_33_CS1P_FV_NEG
	// OS_PRE_1_SA_FV_NEG
	// OS_PRE_41_LSSB_FV_NEG
	// OS_PRE_5_CP1_FV_NEG
	// OS_PRE_28_CS3M_FV_NEG
	// OS_PRE_31_CS2M_FV_NEG
	// OS_PRE_27_CS3P_FV_NEG
	// OS_PRE_39_SC_FV_NEG
	for(i=0;i<13;i++)
		msLogResultAll( DSIndex++, APU_ODD_results , NUM_SITES*13, i, 13 );
	if(fastBin()) return( msSiteStat( MS_ALL ) );
	
	store_contact_data_APU_CONT_ODD( APU_ODD_results );

	sp100mi(SPU_CONT_ODD_GP , SP_MV_1X, SP_MI_1X, 21, 11 );
	groupgetresults( SPU_ODD_results, NUM_SITES );
	msScaleDataAll( 1E3, SPU_ODD_results, NUM_SITES);

	// OS_PRE_45_CB_FV_NEG
	msLogResultAll( DSIndex++, SPU_ODD_results );
	if(fastBin()) return( msSiteStat( MS_ALL ) );
	
	if( Post_Cont )
		store_contact_data( type_FVMI_neg, cont_post_CB, SPU_ODD_results );
	else
		store_contact_data( type_FVMI_neg, cont_pre_CB, SPU_ODD_results );

	mpumi( MPU_GP, 84, 11 );	//VREG
	groupgetresults( MPU_results, NUM_SITES );
	msScaleDataAll( 1E6, MPU_results, NUM_SITES);

	// OS_PRE_3_Vreg_FV_NEG
	msLogResultAll( DSIndex++, MPU_results );
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	if( Post_Cont )
		store_contact_data( type_FVMI_neg, cont_post_Vreg, MPU_results );
	else
		store_contact_data( type_FVMI_neg, cont_pre_Vreg, MPU_results );

	dpinmi( "OddPins", 21, 13.0, MS_ALL );
	groupgetresults( DPU_ODD_results, NUM_SITES*7 );

	// OS_PRE_13_STR_FV_NEG
	// OS_PRE_15_SDI_FV_NEG
	// OS_PRE_11_Enable_FV_NEG
	// OS_PRE_19_LA_FV_NEG
	// OS_PRE_21_LB_FV_NEG
	// OS_PRE_23_LC_FV_NEG
	// OS_PRE_25_SBL_FV_NEG
	for(i=0;i<7;i++)
		msLogResultAll( DSIndex++, DPU_ODD_results , NUM_SITES*7, i*NUM_SITES, 1 );
	if(fastBin()) return( msSiteStat( MS_ALL ) );
		
	store_contact_data_DPU_CONT_ODD( DPU_ODD_results );

	apu12set( APU_CONT_ODD_GP, APU12_FV, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	sp100set( SPU_CONT_ODD_GP, SP_FV, 0.0, SP_10V, SP_2MA );
	dpinviset( "OddPins", DPIN_FV, 0.0, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );
	mpuset( MPU_GP, MPU_FV_LO_CHAN, MPU_10V_400UA, 0.0, 0.0004, -0.0004 );
	lwait(1 MS );

	gpropenk( GPK18 );
	lwait(3 MS);

	//Even Pins
	apu12set( APU_CONT_EVEN_GP, APU12_FV, vcont, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	sp100set( SPU_CONT_EVEN_GP, SP_FV, vcont, SP_10V, SP_2MA );
	dpinviset( "EvenPins", DPIN_FV, vcont, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );
	lwait(25 MS );
//Golf fixed unstable
	if( temperature == COLD )//CP2 need more 25MS wait time
		lwait(25 MS );

	apu12mi( APU_CONT_EVEN_GP, APU12_MI_1X, 105 , 11 );
//**
	groupgetresults( APU_EVEN_results, NUM_SITES*11 );
	msScaleDataAll( 1E3, APU_EVEN_results, NUM_SITES*11);
	//CS2O,		GHA,	GLB,	GHC,	SB,		LSSA,	LSSC,	CS2P,	CS1M,	CP2,	VOOS,	

	// OS_PRE_32_CS2O_FV_NEG
	// OS_PRE_48_GHA_FV_NEG
	// OS_PRE_42_GLB_FV_NEG
	// OS_PRE_38_GHC_FV_NEG
	// OS_PRE_44_SB_FV_NEG
	// OS_PRE_46_LSSA_FV_NEG
	// OS_PRE_36_LSSC_FV_NEG
	// OS_PRE_30_CS2P_FV_NEG
	// OS_PRE_34_CS1M_FV_NEG
	// OS_PRE_4_CP2_FV_NEG
	// OS_PRE_10_VOOS_FV_NEG
	for(i=0;i<11;i++)
		msLogResultAll( DSIndex++, APU_EVEN_results , NUM_SITES*11, i, 11 );
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	store_contact_data_APU_CONT_EVEN( APU_EVEN_results );

	sp100mi(SPU_CONT_EVEN_GP , SP_MV_1X, SP_MI_1X, 210, 11 );
	groupgetresults( SPU_EVEN_results, NUM_SITES*2 );
	msScaleDataAll( 1E3, SPU_EVEN_results, NUM_SITES*2);

	// OS_PRE_2_CA_FV_NEG
	// OS_PRE_40_CC_FV_NEG
	for(i=0;i<2;i++)
		msLogResultAll( DSIndex++, SPU_EVEN_results , NUM_SITES*2, i, 2 );	
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	store_contact_data_Cx_FV( SPU_EVEN_results );

	lwait(3 MS );
	dpinmi( "EvenPins", 150, 13.0, MS_ALL ); //was 21 samples
	groupgetresults( DPU_EVEN_results, NUM_SITES*9 );
	msScaleDataAll( 1E3, DPU_EVEN_results, NUM_SITES*9);

	//Test SDO Seperately
	dpinviset( "EvenPins", DPIN_FV, 0.0, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );
	cbitopen( C4_APU_to_SDO_or_CS3P );
	lwait(3 MS );
	
	apu12set( APU21_SDO_CS3P_GP , APU12_FV, vcont, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	lwait(2 MS );
	apu12mi( APU21_SDO_CS3P_GP, APU12_MI_1X, 40, 13.0 );
	groupgetresults( SDO_results, NUM_SITES);
	msScaleDataAll( 1E3, SDO_results, NUM_SITES);

	apu12set( APU21_SDO_CS3P_GP, APU12_FV, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );

	FOR_EACH_SITE(site)
	{
		DPU_EVEN_results[8+site].value = SDO_results[site].value;
	}

	// OS_PRE_17_DIAG_FV_NEG
	// OS_PRE_14_SCK_FV_NEG
	// OS_PRE_16_SDO_FV_NEG
	// OS_PRE_18_HA_FV_NEG
	// OS_PRE_20_HB_FV_NEG
	// OS_PRE_22_HC_FV_NEG
	// OS_PRE_12_Reset_FV_NEG
	// OS_PRE_24_SAL_FV_NEG
	// OS_PRE_26_SCL_FV_NEG
	for(i=0;i<9;i++)
		msLogResultAll( DSIndex++, DPU_EVEN_results , NUM_SITES*9, i*NUM_SITES, 1 );
	if(fastBin()) return( msSiteStat( MS_ALL ) );
	
	store_contact_data_DPU_CONT_EVEN( DPU_EVEN_results );

	apu12set( APU_CONT_EVEN_GP, APU12_FV, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	sp100set( SPU_CONT_EVEN_GP, SP_FV, 0.0, SP_10V, SP_2MA );
	//dpinviset( "EvenPins", DPIN_FV, 0.0, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );
	mpuset( MPU_GP, MPU_FV_LO_CHAN, MPU_10V_400UA, 0.0, 0.0004, -0.0004 );
	
	lwait(1 MS );
	
	apu12set( APU_CONT_ALL_GP, APU12_OFF, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	sp100set( SPU_CONT_ALL_GP, SP_OFF, 0.0, SP_10V, SP_2MA );
	dpinforce("ALLPins", "-R", DIG_HI, DIG_LO, MS_ALL );
	dpinviset( "ALLPins", DPIN_OFF, 0.0, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	
	mpuset( MPU_GP, MPU_OFF, MPU_10V_400UA, 0.0, 0.0004, -0.0004 );
	
	lwait(2 MS );

	////////////////////////////////////////////////////////////////////////////////////////////////////////////
	// Gate Leakage Tests
	////////////////////////////////////////////////////////////////////////////////////////////////////////////
	
	//TTR, run Gate leakage only at pre probe room
	if((!Post_Cont && test_location_temp == PROBE_ROOM) || !(Test_Coverage_Matrix[TTR_CONTINUITY][test_location_temp]))
	{	
		//Gate to Sx\LSSx
		vcont = 0.1;
		apu12set( APU_Sx_GP, APU12_FV, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
		apu12set( APU_LSSX_GP, APU12_FV, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
		apu12set( APU_GHX_GP, APU12_FV, -1*vcont, APU12_10V, APU12_100UA, APU12_PIN_TO_VI );
		apu12set( APU_GLX_GP, APU12_FV, -1*vcont, APU12_10V, APU12_100UA, APU12_PIN_TO_VI );
		lwait(1 MS );

		apu12mi( APU_GHX_GP, APU12_MI_1X, 21 , 11 );
		groupgetresults( Gate_Leak_results, NUM_SITES*3 );
		msScaleDataAll( 1E3, Gate_Leak_results, NUM_SITES*3);

		// OS_PRE_48_GHA_n0.1V_to_1_SA_0V
		// OS_PRE_43_GHB_n0.1V_to_42_SB_0V
		// OS_PRE_38_GHC_n0.1V_to_39_SC_0V
		for(i=0;i<3;i++)
		{
			msLogResultAll( DSIndex++, Gate_Leak_results , NUM_SITES*3, i, 3 );
		}
		if(fastBin()) return( msSiteStat( MS_ALL ) );
		
		apu12mi( APU_GLX_GP, APU12_MI_1X, 21 , 11 );
		groupgetresults( Gate_Leak_results, NUM_SITES*3 );
		msScaleDataAll( 1E3, Gate_Leak_results, NUM_SITES*3);

		// OS_PRE_47_GLA_n0.1V_to_46_LSSA_0V
		// OS_PRE_42_GLB_n0.1V_to_41_LSSB_0V
		// OS_PRE_37_GLC_n0.1V_to_36_LSSC_0V
		for(i=0;i<3;i++)
		{
			msLogResultAll( DSIndex++, Gate_Leak_results , NUM_SITES*3, i, 3 );
		}
		if(fastBin()) return( msSiteStat( MS_ALL ) );	

		apu12set( APU_GHX_GP, APU12_FV, vcont, APU12_10V, APU12_100UA, APU12_PIN_TO_VI );
		apu12set( APU_GLX_GP, APU12_FV, vcont, APU12_10V, APU12_100UA, APU12_PIN_TO_VI );
		lwait(1 MS );

		apu12mi( APU_GHX_GP, APU12_MI_1X, 21 , 11 );
		groupgetresults( Gate_Leak_results, NUM_SITES*3 );
		msScaleDataAll( 1E3, Gate_Leak_results, NUM_SITES*3);

		// OS_PRE_48_GHA_0.1V_to_1_SA_0V
		// OS_PRE_43_GHB_0.1V_to_42_SB_0V
		// OS_PRE_38_GHC_0.1V_to_39_SC_0V
		for(i=0;i<3;i++)
		{
			msLogResultAll( DSIndex++, Gate_Leak_results , NUM_SITES*3, i, 3 );
		}
		if(fastBin()) return( msSiteStat( MS_ALL ) );
		
		apu12mi( APU_GLX_GP, APU12_MI_1X, 21 , 11 );
		groupgetresults( Gate_Leak_results, NUM_SITES*3 );
		msScaleDataAll( 1E3, Gate_Leak_results, NUM_SITES*3);

		// OS_PRE_47_GLA_0.1V_to_46_LSSA_0V
		// OS_PRE_42_GLB_0.1V_to_41_LSSB_0V
		// OS_PRE_37_GLC_0.1V_to_36_LSSC_0V
		for(i=0;i<3;i++)
		{
			msLogResultAll( DSIndex++, Gate_Leak_results , NUM_SITES*3, i, 3 );
		}
		if(fastBin()) return( msSiteStat( MS_ALL ) );	

		apu12set( APU_Sx_GP, APU12_OFF, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
		apu12set( APU_LSSX_GP, APU12_OFF, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );

		//Gate to Vreg\Cx
		mpuset( MPU_GP, MPU_FV_LO_CHAN, MPU_10V_4MA, 0.0, 0.001, -0.001 );	//vreg
		sp100set( SPU_CONT_ALL_GP, SP_FV, 0.0, SP_10V, SP_2MA );	//Cx
		apu12set( APU_GHX_GP, APU12_FV, -1*vcont, APU12_10V, APU12_100UA, APU12_PIN_TO_VI );
		apu12set( APU_GLX_GP, APU12_FV, -1*vcont, APU12_10V, APU12_100UA, APU12_PIN_TO_VI );
		lwait(1 MS );

		apu12mi( APU_GHX_GP, APU12_MI_1X, 21 , 11 );
		groupgetresults( Gate_Leak_results, NUM_SITES*3 );
		msScaleDataAll( 1E3, Gate_Leak_results, NUM_SITES*3);

		// OS_PRE_48_GHA_n0.1V_to_1_CA_0V
		// OS_PRE_43_GHB_n0.1V_to_42_CB_0V
		// OS_PRE_38_GHC_n0.1V_to_39_CC_0V
		for(i=0;i<3;i++)
		{
			msLogResultAll( DSIndex++, Gate_Leak_results , NUM_SITES*3, i, 3 );
		}
		if(fastBin()) return( msSiteStat( MS_ALL ) );
		
		apu12mi( APU_GLX_GP, APU12_MI_1X, 21 , 11 );
		groupgetresults( Gate_Leak_results, NUM_SITES*3 );
		msScaleDataAll( 1E3, Gate_Leak_results, NUM_SITES*3);

		// OS_PRE_47_GLA_n0.1V_to_3_Vreg_0V
		// OS_PRE_42_GLB_n0.1V_to_3_Vreg_0V
		// OS_PRE_37_GLC_n0.1V_to_3_Vreg_0V
		for(i=0;i<3;i++)
		{
			msLogResultAll( DSIndex++, Gate_Leak_results , NUM_SITES*3, i, 3 );
		}
		if(fastBin()) return( msSiteStat( MS_ALL ) );	

		apu12set( APU_GHX_GP, APU12_FV, vcont, APU12_10V, APU12_100UA, APU12_PIN_TO_VI );
		apu12set( APU_GLX_GP, APU12_FV, vcont, APU12_10V, APU12_100UA, APU12_PIN_TO_VI );
		lwait(1 MS );

		apu12mi( APU_GHX_GP, APU12_MI_1X, 21 , 11 );
		groupgetresults( Gate_Leak_results, NUM_SITES*3 );
		msScaleDataAll( 1E3, Gate_Leak_results, NUM_SITES*3);

		// OS_PRE_48_GHA_0.1V_to_1_CA_0V
		// OS_PRE_43_GHB_0.1V_to_42_CB_0V
		// OS_PRE_38_GHC_0.1V_to_39_CC_0V
		for(i=0;i<3;i++)
		{
			msLogResultAll( DSIndex++, Gate_Leak_results , NUM_SITES*3, i, 3 );
		}
		if(fastBin()) return( msSiteStat( MS_ALL ) );
		
		apu12mi( APU_GLX_GP, APU12_MI_1X, 21 , 11 );
		groupgetresults( Gate_Leak_results, NUM_SITES*3 );
		msScaleDataAll( 1E3, Gate_Leak_results, NUM_SITES*3);

		// OS_PRE_47_GLA_0.1V_to_3_Vreg_0V
		// OS_PRE_42_GLB_0.1V_to_3_Vreg_0V
		// OS_PRE_37_GLC_0.1V_to_3_Vreg_0V
		for(i=0;i<3;i++)
		{
			msLogResultAll( DSIndex++, Gate_Leak_results , NUM_SITES*3, i, 3 );
		}
		if(fastBin()) return( msSiteStat( MS_ALL ) );	

		//Gate to Vreg\Cx biased
		mpuset( MPU_GP, MPU_FV_LO_CHAN, MPU_10V_4MA, 1.0, 0.001, -0.001 );	//vreg
		sp100set( SPU_CONT_ALL_GP, SP_FV, 1.0, SP_10V, SP_2MA );	//Cx
		apu12set( APU_GHX_GP, APU12_FV, 0.0, APU12_10V, APU12_100UA, APU12_PIN_TO_VI );
		apu12set( APU_GLX_GP, APU12_FV, 0.0, APU12_10V, APU12_100UA, APU12_PIN_TO_VI );
		lwait(10 MS );

		if( temperature == HOT )//Pilot Lot Yield Improvement
			lwait(10 MS );

		//apu12mi( APU_GHX_GP, APU12_MI_1X, 21 , 11 );
		apu12mi( APU_GHX_GP, APU12_MI_1X, 42 , 11 );//Pilot Lot Yield Improvement
		groupgetresults( Gate_Leak_results, NUM_SITES*3 );
		msScaleDataAll( 1E3, Gate_Leak_results, NUM_SITES*3);

		// OS_PRE_48_GHA_0V_to_1_CA_1V
		// OS_PRE_43_GHB_0V_to_42_CB_1V
		// OS_PRE_38_GHC_0V_to_39_CC_1V
		for(i=0;i<3;i++)
		{
			msLogResultAll( DSIndex++, Gate_Leak_results , NUM_SITES*3, i, 3 );
		}
		if(fastBin()) return( msSiteStat( MS_ALL ) );

		if( temperature == HOT )//Pilot Lot Yield Improvement
			lwait(5 MS );
		
		//apu12mi( APU_GLX_GP, APU12_MI_1X, 21 , 11 );
		apu12mi( APU_GLX_GP, APU12_MI_1X, 42 , 11 );//Pilot Lot Yield Improvement
		groupgetresults( Gate_Leak_results, NUM_SITES*3 );
		msScaleDataAll( 1E3, Gate_Leak_results, NUM_SITES*3);

		// OS_PRE_47_GLA_0V_to_3_Vreg_1V
		// OS_PRE_42_GLB_0V_to_3_Vreg_1V
		// OS_PRE_37_GLC_0V_to_3_Vreg_1V
		for(i=0;i<3;i++)
		{
			msLogResultAll( DSIndex++, Gate_Leak_results , NUM_SITES*3, i, 3 );
		}
		if(fastBin()) return( msSiteStat( MS_ALL ) );	

		apu12set( APU_GHX_GP, APU12_FV, 0.0, APU12_10V, APU12_100UA, APU12_PIN_TO_VI );
		apu12set( APU_GLX_GP, APU12_FV, 0.0, APU12_10V, APU12_100UA, APU12_PIN_TO_VI );

		mpuset( MPU_GP, MPU_FV_LO_CHAN, MPU_10V_4MA, 0.0, 0.001, -0.001 );	//vreg
		sp100set( SPU_CONT_ALL_GP, SP_FV, 0.0, SP_10V, SP_2MA );	//Cx
		lwait(1 MS );
		mpuset( MPU_GP, MPU_OFF, MPU_10V_4MA, 0.0, 0.001, -0.001 );	//vreg
		sp100set( SPU_CONT_ALL_GP, SP_OFF, 0.0, SP_10V, SP_2MA );	//Cx
		apu12set( APU_GHX_GP, APU12_OFF, 0.0, APU12_10V, APU12_100UA, APU12_PIN_TO_VI );
		apu12set( APU_GLX_GP, APU12_OFF, 0.0, APU12_10V, APU12_100UA, APU12_PIN_TO_VI );

	}
	else
	{
		DSIndex+=30;
		SetSubTestNumber( SubTestNmbr[DSIndex] );
	}
	
	if( location == PROBETEST )
		apu12kelvinmode( -1, APU12_KELVIN_OFF );

	cbitopen(	C48_DPIN_to_HC_LC,
				C45_DPIN_to_HB_LB,
				C22_DPIN_to_HA_LA,
				C8_DPIN_to_RESET_EN,
				C6_APU_to_RESET_or_CS1O_and_APU_to_EN_or_CS2O,
				C0_APU_to_DIAG_or_CS1P,
				C2_APU_to_Sx,
				C4_APU_to_SDO_or_CS3P,
				C5_APU_to_HA_LA_or_GHA_GLA,
				C31_AMP_INPUTS_to_GND_DIV_or_APU,
				C35_APU_to_SAL_or_CS2P );
	lwait(3 MS);
	cbitopen(	C1_APU_to_STR_SDI_SCK_or_CS1M_CS2M_CP2,
				C37_APU_to_SBL_or_CS3O,
				C39_APU_to_SCL_or_CS3M,
				C40_DIAG_to_APU_QMS_or_DPIN,
				C42_APU_to_NC_VOOS,
				C44_DPIN_to_GHx_GLx_CSAMP_or_SAL_SBL_SCL,
				C47_APU_to_SCK_or_CP2,
				C52_APU_to_HB_LB_or_GHB_GLB,
				C53_APU_to_HC_LC_or_GHC_GLC );
	lwait(3 MS);
	gpropenm(	GPM_UP1_SPU_GP,
				GPM_UP2_SPU_GP,
				GPM_UP3_SPU_GP );
	lwait(3 MS);
	hcmuxoff( MPU_HCM3_GP, HCMxD_Relay , HCMUX_WAIT_OFF);
	lwait(3 MS );

	sp100set( SPU3_UP4_VBB_S1_GP, SP_OFF, 0.0, SP_10V, SP_20MA );
	
	/////////////////////////////////////////////////////////////////
	// New HV contact tests
	/////////////////////////////////////////////////////////////////

	cbitclose( C38_MPUHL_QMS_to_MTX );
	lwait(3 MS);
	maton(MTX_SPU0H_GP, MTX2_MPU88A_H_HCM_GP, FALSE );
	lwait(3 MS );

	meas_HV_leak_CPx( DSIndex, CP1_leak_pos, CP2_leak_pos );
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	meas_HV_leak_GHx_Sx( DSIndex, GHxleak_pos );
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	matoff(MTX_SPU0H_GP, MTX2_MPU88A_H_HCM_GP, FALSE );
	cbitopen( C38_MPUHL_QMS_to_MTX );
	lwait(3 MS );
		
	meas_HV_leak_Vbb_Vreg( DSIndex, Vbb_leak_pos, Vreg_leak_pos );
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	meas_HV_leak_APU_float( DSIndex, LogicIn_HV_pos, Diag_HV_pos );
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	meas_HV_leak_GLx_LSSx( DSIndex, GLx_HV_pos, LSSx_pos );
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	meas_HV_SPI_DPIN( DSIndex, SPI_leak_pos/*, SDO_leak_pos*/ );
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	meas_HV_leak_SxL( DSIndex, SxL_leak_pos );
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	meas_HV_leak_CSAmp( DSIndex, CSxM_leak_pos, CSxP_leak_pos, CSxO_leak_pos );
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	/////////////////////////////////////////////////////////////////
	// End of new HV contact tests
	/////////////////////////////////////////////////////////////////


	/////////////////////////////////////////////////////////////////
	// Delta Leakage tests
	/////////////////////////////////////////////////////////////////

		
	if(Post_Cont)
	{
		////////////Negative Voltage Tests
		Delta_Leak_Test(	DSIndex,	type_FVMI_neg,	cont_pre_CS1O,		cont_post_CS1O		);
		Delta_Leak_Test(	DSIndex,	type_FVMI_neg,	cont_pre_GLA,		cont_post_GLA		);
		Delta_Leak_Test(	DSIndex,	type_FVMI_neg,	cont_pre_GHB,		cont_post_GHB		);
		Delta_Leak_Test(	DSIndex,	type_FVMI_neg,	cont_pre_GLC,		cont_post_GLC		);
		Delta_Leak_Test(	DSIndex,	type_FVMI_neg,	cont_pre_CS3O,		cont_post_CS3O		);
		Delta_Leak_Test(	DSIndex,	type_FVMI_neg,	cont_pre_CS1P,		cont_post_CS1P		);
		Delta_Leak_Test(	DSIndex,	type_FVMI_neg,	cont_pre_SA,		cont_post_SA		);
		Delta_Leak_Test(	DSIndex,	type_FVMI_neg,	cont_pre_LSSB,		cont_post_LSSB		);
		Delta_Leak_Test(	DSIndex,	type_FVMI_neg,	cont_pre_CP1,		cont_post_CP1		);
		Delta_Leak_Test(	DSIndex,	type_FVMI_neg,	cont_pre_CS3M,		cont_post_CS3M		);
		Delta_Leak_Test(	DSIndex,	type_FVMI_neg,	cont_pre_CS2M,		cont_post_CS2M		);
		Delta_Leak_Test(	DSIndex,	type_FVMI_neg,	cont_pre_CS3P,		cont_post_CS3P		);
		Delta_Leak_Test(	DSIndex,	type_FVMI_neg,	cont_pre_SC,		cont_post_SC		);
		Delta_Leak_Test(	DSIndex,	type_FVMI_neg,	cont_pre_CB,		cont_post_CB		);
		Delta_Leak_Test(	DSIndex,	type_FVMI_neg,	cont_pre_Vreg,		cont_post_Vreg		);
		Delta_Leak_Test(	DSIndex,	type_FVMI_neg,	cont_pre_STR,		cont_post_STR		);
		Delta_Leak_Test(	DSIndex,	type_FVMI_neg,	cont_pre_SDI,		cont_post_SDI		);
		Delta_Leak_Test(	DSIndex,	type_FVMI_neg,	cont_pre_EN,		cont_post_EN		);
		Delta_Leak_Test(	DSIndex,	type_FVMI_neg,	cont_pre_LA,		cont_post_LA		);
		Delta_Leak_Test(	DSIndex,	type_FVMI_neg,	cont_pre_LB,		cont_post_LB		);
		Delta_Leak_Test(	DSIndex,	type_FVMI_neg,	cont_pre_LC,		cont_post_LC		);
		Delta_Leak_Test(	DSIndex,	type_FVMI_neg,	cont_pre_SBL,		cont_post_SBL		);
		Delta_Leak_Test(	DSIndex,	type_FVMI_neg,	cont_pre_CS2O,		cont_post_CS2O		);
		Delta_Leak_Test(	DSIndex,	type_FVMI_neg,	cont_pre_GHA,		cont_post_GHA		);
		Delta_Leak_Test(	DSIndex,	type_FVMI_neg,	cont_pre_GLB,		cont_post_GLB		);
		Delta_Leak_Test(	DSIndex,	type_FVMI_neg,	cont_pre_GHC,		cont_post_GHC		);
		Delta_Leak_Test(	DSIndex,	type_FVMI_neg,	cont_pre_SB,		cont_post_SB		);
		Delta_Leak_Test(	DSIndex,	type_FVMI_neg,	cont_pre_LSSA,		cont_post_LSSA		);
		Delta_Leak_Test(	DSIndex,	type_FVMI_neg,	cont_pre_LSSC,		cont_post_LSSC		);
		Delta_Leak_Test(	DSIndex,	type_FVMI_neg,	cont_pre_CS2P,		cont_post_CS2P		);
		Delta_Leak_Test(	DSIndex,	type_FVMI_neg,	cont_pre_CS1M,		cont_post_CS1M		);
		Delta_Leak_Test(	DSIndex,	type_FVMI_neg,	cont_pre_CP2,		cont_post_CP2		);
		Delta_Leak_Test(	DSIndex,	type_FVMI_neg,	cont_pre_VOOS,		cont_post_VOOS		);
		Delta_Leak_Test(	DSIndex,	type_FVMI_neg,	cont_pre_CA,		cont_post_CA		);
		Delta_Leak_Test(	DSIndex,	type_FVMI_neg,	cont_pre_CC,		cont_post_CC		);
		Delta_Leak_Test(	DSIndex,	type_FVMI_neg,	cont_pre_DIAG,		cont_post_DIAG		);
		Delta_Leak_Test(	DSIndex,	type_FVMI_neg,	cont_pre_SCK,		cont_post_SCK		);
		Delta_Leak_Test(	DSIndex,	type_FVMI_neg,	cont_pre_SDO,		cont_post_SDO		);
		Delta_Leak_Test(	DSIndex,	type_FVMI_neg,	cont_pre_HA,		cont_post_HA		);
		Delta_Leak_Test(	DSIndex,	type_FVMI_neg,	cont_pre_HB,		cont_post_HB		);
		Delta_Leak_Test(	DSIndex,	type_FVMI_neg,	cont_pre_HC,		cont_post_HC		);
		Delta_Leak_Test(	DSIndex,	type_FVMI_neg,	cont_pre_RESET,		cont_post_RESET		);
		Delta_Leak_Test(	DSIndex,	type_FVMI_neg,	cont_pre_SAL,		cont_post_SAL		);
		Delta_Leak_Test(	DSIndex,	type_FVMI_neg,	cont_pre_SCL,		cont_post_SCL		);
		if(fastBin()) return( msSiteStat( MS_ALL ) );

			////////////Positive Voltage Tests
		Delta_Leak_Test(	DSIndex,	type_FVMI_pos,	cont_pre_CP1,		cont_post_CP1		);
		Delta_Leak_Test(	DSIndex,	type_FVMI_pos,	cont_pre_CP2,		cont_post_CP2		);
		Delta_Leak_Test(	DSIndex,	type_FVMI_pos,	cont_pre_GHA,		cont_post_GHA		);
		Delta_Leak_Test(	DSIndex,	type_FVMI_pos,	cont_pre_GHB,		cont_post_GHB		);
		Delta_Leak_Test(	DSIndex,	type_FVMI_pos,	cont_pre_GHC,		cont_post_GHC		);
		Delta_Leak_Test(	DSIndex,	type_FVMI_pos,	cont_pre_SA,		cont_post_SA		);
		Delta_Leak_Test(	DSIndex,	type_FVMI_pos,	cont_pre_SB,		cont_post_SB		);
		Delta_Leak_Test(	DSIndex,	type_FVMI_pos,	cont_pre_SC,		cont_post_SC		);
		DSIndex++;
		SetSubTestNumber( SubTestNmbr[DSIndex] );
		Delta_Leak_Test(	DSIndex,	type_FVMI_pos,	cont_pre_Vreg,		cont_post_Vreg		);
		Delta_Leak_Test(	DSIndex,	type_FVMI_pos,	cont_pre_RESET,		cont_post_RESET		);
		Delta_Leak_Test(	DSIndex,	type_FVMI_pos,	cont_pre_EN,		cont_post_EN		);
		Delta_Leak_Test(	DSIndex,	type_FVMI_pos,	cont_pre_HA,		cont_post_HA		);
		Delta_Leak_Test(	DSIndex,	type_FVMI_pos,	cont_pre_LA,		cont_post_LA		);
		Delta_Leak_Test(	DSIndex,	type_FVMI_pos,	cont_pre_HB,		cont_post_HB		);
		Delta_Leak_Test(	DSIndex,	type_FVMI_pos,	cont_pre_LB,		cont_post_LB		);
		Delta_Leak_Test(	DSIndex,	type_FVMI_pos,	cont_pre_HC,		cont_post_HC		);
		Delta_Leak_Test(	DSIndex,	type_FVMI_pos,	cont_pre_LC,		cont_post_LC		);
		Delta_Leak_Test(	DSIndex,	type_FVMI_pos,	cont_pre_DIAG,		cont_post_DIAG		);
		Delta_Leak_Test(	DSIndex,	type_FVMI_pos,	cont_pre_GLA,		cont_post_GLA		);
		Delta_Leak_Test(	DSIndex,	type_FVMI_pos,	cont_pre_GLB,		cont_post_GLB		);
		Delta_Leak_Test(	DSIndex,	type_FVMI_pos,	cont_pre_GLC,		cont_post_GLC		);
		Delta_Leak_Test(	DSIndex,	type_FVMI_pos,	cont_pre_LSSA,		cont_post_LSSA		);
		Delta_Leak_Test(	DSIndex,	type_FVMI_pos,	cont_pre_LSSB,		cont_post_LSSB		);
		Delta_Leak_Test(	DSIndex,	type_FVMI_pos,	cont_pre_LSSC,		cont_post_LSSC		);
		Delta_Leak_Test(	DSIndex,	type_FVMI_pos,	cont_pre_STR,		cont_post_STR		);
		Delta_Leak_Test(	DSIndex,	type_FVMI_pos,	cont_pre_SCK,		cont_post_SCK		);
		Delta_Leak_Test(	DSIndex,	type_FVMI_pos,	cont_pre_SDI,		cont_post_SDI		);
		Delta_Leak_Test(	DSIndex,	type_FVMI_pos,	cont_pre_SDO,		cont_post_SDO		);
		Delta_Leak_Test(	DSIndex,	type_FVMI_pos,	cont_pre_SAL,		cont_post_SAL		);
		Delta_Leak_Test(	DSIndex,	type_FVMI_pos,	cont_pre_SBL,		cont_post_SBL		);
		Delta_Leak_Test(	DSIndex,	type_FVMI_pos,	cont_pre_SCL,		cont_post_SCL		);
		Delta_Leak_Test(	DSIndex,	type_FVMI_pos,	cont_pre_CS1M,		cont_post_CS1M		);
		Delta_Leak_Test(	DSIndex,	type_FVMI_pos,	cont_pre_CS3M,		cont_post_CS3M		);
		Delta_Leak_Test(	DSIndex,	type_FVMI_pos,	cont_pre_CS2M,		cont_post_CS2M		);
		Delta_Leak_Test(	DSIndex,	type_FVMI_pos,	cont_pre_CS1P,		cont_post_CS1P		);
		Delta_Leak_Test(	DSIndex,	type_FVMI_pos,	cont_pre_CS2P,		cont_post_CS2P		);
		Delta_Leak_Test(	DSIndex,	type_FVMI_pos,	cont_pre_CS3P,		cont_post_CS3P		);
		Delta_Leak_Test(	DSIndex,	type_FVMI_pos,	cont_pre_CS1O,		cont_post_CS1O		);
		Delta_Leak_Test(	DSIndex,	type_FVMI_pos,	cont_pre_CS2O,		cont_post_CS2O		);
		Delta_Leak_Test(	DSIndex,	type_FVMI_pos,	cont_pre_CS3O,		cont_post_CS3O		);
		Delta_Leak_Test(	DSIndex,	type_FVMI_pos,	cont_pre_CA,		cont_post_CA		);
		Delta_Leak_Test(	DSIndex,	type_FVMI_pos,	cont_pre_CB,		cont_post_CB		);
		Delta_Leak_Test(	DSIndex,	type_FVMI_pos,	cont_pre_CC,		cont_post_CC		);
		if(fastBin()) return( msSiteStat( MS_ALL ) );

		/////////////////////////////////////////////////////////////////
		// End of Delta Leakage tests
		/////////////////////////////////////////////////////////////////
	}
	

	if(Post_Cont == TRUE)
	{
		Post_Cont = FALSE;

		if( location == PACKAGETEST && temperature == HOT )
			drv.LogTime(25,AD_DEBUG);	
		else
			drv.LogTime(20, AD_DEBUG);

	}	
	else
	{
		lwait(2 MS );
		gprclosem( GPM_UP4_SPU_GP );
		lwait(3 MS );

		Post_Cont = TRUE;
	}

	CPP_TT_LOGGING_v2(1, 0, _DSIndex, testName); //stop TestTime Logging
	delete[] testName; testName = NULL; // Good practice to prevent dangling pointers.

	return( msSiteStat( MS_ALL ) );

} // END_ETS_PRGFLOW_FUNC


	
// ***********************************************************
// Stores simple contact test results for one pin only
// ***********************************************************
int	store_contact_data( CONTACT_TEST_TYPE type, CONTACT_PIN_DATA data_struct[], RESULTS_STR	results[] )
{
	int				site;

	FOR_EACH_SITE( site )
	{
		if( type==type_FIMV )
			data_struct[site].FIMV = results[site].value;
		else if ( type==type_FVMI_neg )
			data_struct[site].FVMI_negV = results[site].value;
		else
			data_struct[site].FVMI_posV = results[site].value;
	}

	return SUCCESS;
}

// ***********************************************************
// Stores contact test for SPU_CONT_ALL grouping
// ***********************************************************
int	store_contact_data_SPU_CONT_ALL( RESULTS_STR results[] )
{
	int				site;

	FOR_EACH_SITE( site )
	{
		if( Post_Cont )
		{
			cont_post_CA[site].FIMV = results[site*3].value;
			cont_post_CB[site].FIMV = results[site*3+1].value;
			cont_post_CC[site].FIMV = results[site*3+2].value;
		}
		else
		{
			cont_pre_CA[site].FIMV = results[site*3].value;	
			cont_pre_CB[site].FIMV = results[site*3+1].value;	
			cont_pre_CC[site].FIMV = results[site*3+2].value;	
		}
	}

	return SUCCESS;
}


// ***********************************************************
// Stores contact test for GHx grouping
// ***********************************************************
int	store_contact_data_APU_GHx_Sx_ALL( RESULTS_STR results_GHx[], RESULTS_STR results_Sx[] )
{
	int				site;

	FOR_EACH_SITE( site )
	{
		if( Post_Cont )
		{
			cont_post_GHA[site].FVMI_posV = results_GHx[site*3].value;
			cont_post_GHB[site].FVMI_posV = results_GHx[site*3+1].value;
			cont_post_GHC[site].FVMI_posV = results_GHx[site*3+2].value;
			cont_post_SA[site].FVMI_posV = results_Sx[site*3].value;
			cont_post_SB[site].FVMI_posV = results_Sx[site*3+1].value;
			cont_post_SC[site].FVMI_posV = results_Sx[site*3+2].value;
		}
		else
		{
			cont_pre_GHA[site].FVMI_posV = results_GHx[site*3].value;	
			cont_pre_GHB[site].FVMI_posV = results_GHx[site*3+1].value;	
			cont_pre_GHC[site].FVMI_posV = results_GHx[site*3+2].value;	
			cont_pre_SA[site].FVMI_posV = results_Sx[site*3].value;
			cont_pre_SB[site].FVMI_posV = results_Sx[site*3+1].value;
			cont_pre_SC[site].FVMI_posV = results_Sx[site*3+2].value;
		}
	}

	return SUCCESS;
}

// ***********************************************************
// Stores contact test for APU_CONT_ALL_LV grouping
// ***********************************************************
int	store_contact_data_APU_CONT_ALL_LV(  RESULTS_STR results[] )
{
	int				site;

	FOR_EACH_SITE( site )
	{
		if( Post_Cont )
		{
			cont_post_CS1O[site].FIMV = results[site*12].value;
			cont_post_CS3O[site].FIMV = results[site*12+1].value;
			cont_post_CS1P[site].FIMV = results[site*12+2].value;
			cont_post_CP1[site].FIMV = results[site*12+3].value;
			cont_post_CS3M[site].FIMV = results[site*12+4].value;
			cont_post_CS2M[site].FIMV = results[site*12+5].value;
			cont_post_CS3P[site].FIMV = results[site*12+6].value;
			cont_post_CS2O[site].FIMV = results[site*12+7].value;
			cont_post_CS2P[site].FIMV = results[site*12+8].value;
			cont_post_CS1M[site].FIMV = results[site*12+9].value;
			cont_post_CP2[site].FIMV = results[site*12+10].value;
			cont_post_VOOS[site].FIMV = results[site*12+11].value;
		}
		else
		{
			cont_pre_CS1O[site].FIMV = results[site*12].value;
			cont_pre_CS3O[site].FIMV = results[site*12+1].value;
			cont_pre_CS1P[site].FIMV = results[site*12+2].value;
			cont_pre_CP1[site].FIMV = results[site*12+3].value;
			cont_pre_CS3M[site].FIMV = results[site*12+4].value;
			cont_pre_CS2M[site].FIMV = results[site*12+5].value;
			cont_pre_CS3P[site].FIMV = results[site*12+6].value;
			cont_pre_CS2O[site].FIMV = results[site*12+7].value;
			cont_pre_CS2P[site].FIMV = results[site*12+8].value;
			cont_pre_CS1M[site].FIMV = results[site*12+9].value;
			cont_pre_CP2[site].FIMV = results[site*12+10].value;
			cont_pre_VOOS[site].FIMV = results[site*12+11].value;
		}
	}

	return SUCCESS;
}

// ***********************************************************
// Stores contact test for APU_CONT_ALL_HV grouping
// ***********************************************************
int	store_contact_data_APU_CONT_ALL_HV( RESULTS_STR results[] )
{
	int				site;

	FOR_EACH_SITE( site )
	{
		if( Post_Cont )
		{
			cont_post_GLA[site].FIMV = results[site*12].value;
			cont_post_GHB[site].FIMV = results[site*12+1].value;
			cont_post_GLC[site].FIMV = results[site*12+2].value;
			cont_post_SA[site].FIMV = results[site*12+3].value;
			cont_post_LSSB[site].FIMV = results[site*12+4].value;
			cont_post_SC[site].FIMV = results[site*12+5].value;
			cont_post_GHA[site].FIMV = results[site*12+6].value;
			cont_post_GLB[site].FIMV = results[site*12+7].value;
			cont_post_GHC[site].FIMV = results[site*12+8].value;
			cont_post_SB[site].FIMV = results[site*12+9].value;
			cont_post_LSSA[site].FIMV = results[site*12+10].value;
			cont_post_LSSC[site].FIMV = results[site*12+11].value;
		}
		else
		{
			cont_pre_GLA[site].FIMV = results[site*12].value;
			cont_pre_GHB[site].FIMV = results[site*12+1].value;
			cont_pre_GLC[site].FIMV = results[site*12+2].value;
			cont_pre_SA[site].FIMV = results[site*12+3].value;
			cont_pre_LSSB[site].FIMV = results[site*12+4].value;
			cont_pre_SC[site].FIMV = results[site*12+5].value;
			cont_pre_GHA[site].FIMV = results[site*12+6].value;
			cont_pre_GLB[site].FIMV = results[site*12+7].value;
			cont_pre_GHC[site].FIMV = results[site*12+8].value;
			cont_pre_SB[site].FIMV = results[site*12+9].value;
			cont_pre_LSSA[site].FIMV = results[site*12+10].value;
			cont_pre_LSSC[site].FIMV = results[site*12+11].value;
		}
	}

	return SUCCESS;
}

// ***********************************************************
// Stores contact test for DPU_CONT_ALL grouping
// ***********************************************************
int	store_contact_data_DPU_CONT_ALL(  RESULTS_STR results[] )
{
	int				site;

	FOR_EACH_SITE( site )
	{
		if( Post_Cont )
		{
			cont_post_DIAG[site].FIMV	= results[site].value;
			cont_post_STR[site].FIMV	= results[site+4].value;
			cont_post_SCK[site].FIMV	= results[site+8].value;
			cont_post_SDI[site].FIMV	= results[site+12].value;
			cont_post_SDO[site].FIMV	= results[site+16].value;
			cont_post_EN[site].FIMV		= results[site+20].value;
			cont_post_HA[site].FIMV		= results[site+24].value;
			cont_post_LA[site].FIMV		= results[site+28].value;
			cont_post_HB[site].FIMV		= results[site+32].value;
			cont_post_LB[site].FIMV		= results[site+36].value;
			cont_post_HC[site].FIMV		= results[site+40].value;
			cont_post_LC[site].FIMV		= results[site+44].value;
			cont_post_RESET[site].FIMV	= results[site+48].value;
			cont_post_SAL[site].FIMV	= results[site+52].value;
			cont_post_SBL[site].FIMV	= results[site+56].value;
			cont_post_SCL[site].FIMV	= results[site+60].value;
		}
		else
		{
			cont_pre_DIAG[site].FIMV	= results[site].value;
			cont_pre_STR[site].FIMV		= results[site+4].value;
			cont_pre_SCK[site].FIMV		= results[site+8].value;
			cont_pre_SDI[site].FIMV		= results[site+12].value;
			cont_pre_SDO[site].FIMV		= results[site+16].value;
			cont_pre_EN[site].FIMV		= results[site+20].value;
			cont_pre_HA[site].FIMV		= results[site+24].value;
			cont_pre_LA[site].FIMV		= results[site+28].value;
			cont_pre_HB[site].FIMV		= results[site+32].value;
			cont_pre_LB[site].FIMV		= results[site+36].value;
			cont_pre_HC[site].FIMV		= results[site+40].value;
			cont_pre_LC[site].FIMV		= results[site+44].value;
			cont_pre_RESET[site].FIMV	= results[site+48].value;
			cont_pre_SAL[site].FIMV		= results[site+52].value;
			cont_pre_SBL[site].FIMV		= results[site+56].value;
			cont_pre_SCL[site].FIMV		= results[site+60].value;
		}
	}

	return SUCCESS;
}

// ***********************************************************
// Stores contact test for APU_CONT_ODD grouping
// ***********************************************************
int	store_contact_data_APU_CONT_ODD( RESULTS_STR results[] )
{
	int				site;

	FOR_EACH_SITE( site )
	{
		if( Post_Cont )
		{
			cont_post_CS1O[site].FVMI_negV	= results[site*13].value;
			cont_post_GLA[site].FVMI_negV	= results[site*13+1].value;
			cont_post_GHB[site].FVMI_negV	= results[site*13+2].value;
			cont_post_GLC[site].FVMI_negV	= results[site*13+3].value;
			cont_post_CS3O[site].FVMI_negV	= results[site*13+4].value;
			cont_post_CS1P[site].FVMI_negV	= results[site*13+5].value;
			cont_post_SA[site].FVMI_negV	= results[site*13+6].value;
			cont_post_LSSB[site].FVMI_negV	= results[site*13+7].value;
			cont_post_CP1[site].FVMI_negV	= results[site*13+8].value;
			cont_post_CS3M[site].FVMI_negV	= results[site*13+9].value;
			cont_post_CS2M[site].FVMI_negV	= results[site*13+10].value;
			cont_post_CS3P[site].FVMI_negV	= results[site*13+11].value;
			cont_post_SC[site].FVMI_negV	= results[site*13+12].value;
		}
		else
		{
			cont_pre_CS1O[site].FVMI_negV	= results[site*13].value;
			cont_pre_GLA[site].FVMI_negV	= results[site*13+1].value;
			cont_pre_GHB[site].FVMI_negV	= results[site*13+2].value;
			cont_pre_GLC[site].FVMI_negV	= results[site*13+3].value;
			cont_pre_CS3O[site].FVMI_negV	= results[site*13+4].value;
			cont_pre_CS1P[site].FVMI_negV	= results[site*13+5].value;
			cont_pre_SA[site].FVMI_negV		= results[site*13+6].value;
			cont_pre_LSSB[site].FVMI_negV	= results[site*13+7].value;
			cont_pre_CP1[site].FVMI_negV	= results[site*13+8].value;
			cont_pre_CS3M[site].FVMI_negV	= results[site*13+9].value;
			cont_pre_CS2M[site].FVMI_negV	= results[site*13+10].value;
			cont_pre_CS3P[site].FVMI_negV	= results[site*13+11].value;
			cont_pre_SC[site].FVMI_negV		= results[site*13+12].value;
		}
	}
	return SUCCESS;
}

// ***********************************************************
// Stores contact test for DPU_CONT_ODD grouping
// ***********************************************************
int	store_contact_data_DPU_CONT_ODD( RESULTS_STR results[] )
{
	int				site;

	FOR_EACH_SITE( site )
	{
		if( Post_Cont )
		{
			cont_post_STR[site].FVMI_negV = results[site].value;
			cont_post_SDI[site].FVMI_negV = results[site+4].value;
			cont_post_EN[site].FVMI_negV  = results[site+8].value;
			cont_post_LA[site].FVMI_negV  = results[site+12].value;
			cont_post_LB[site].FVMI_negV  = results[site+16].value;
			cont_post_LC[site].FVMI_negV  = results[site+20].value;
			cont_post_SBL[site].FVMI_negV = results[site+24].value;
		}
		else
		{
			cont_pre_STR[site].FVMI_negV = results[site].value;
			cont_pre_SDI[site].FVMI_negV = results[site+4].value;
			cont_pre_EN[site].FVMI_negV  = results[site+8].value;
			cont_pre_LA[site].FVMI_negV  = results[site+12].value;
			cont_pre_LB[site].FVMI_negV  = results[site+16].value;
			cont_pre_LC[site].FVMI_negV  = results[site+20].value;
			cont_pre_SBL[site].FVMI_negV = results[site+24].value;
		}
	}
	return SUCCESS;
}

// ***********************************************************
// Stores contact test for APU_EVEN_ODD grouping
// ***********************************************************
int	store_contact_data_APU_CONT_EVEN( RESULTS_STR results[] )
{
	int				site;

	FOR_EACH_SITE( site )
	{
		if( Post_Cont )
		{
			cont_post_CS2O[site].FVMI_negV	= results[site*11].value;
			cont_post_GHA[site].FVMI_negV	= results[site*11+1].value;
			cont_post_GLB[site].FVMI_negV	= results[site*11+2].value;
			cont_post_GHC[site].FVMI_negV	= results[site*11+3].value;
			cont_post_SB[site].FVMI_negV	= results[site*11+4].value;
			cont_post_LSSA[site].FVMI_negV	= results[site*11+5].value;
			cont_post_LSSC[site].FVMI_negV	= results[site*11+6].value;
			cont_post_CS2P[site].FVMI_negV	= results[site*11+7].value;
			cont_post_CS1M[site].FVMI_negV	= results[site*11+8].value;
			cont_post_CP2[site].FVMI_negV	= results[site*11+9].value;
			cont_post_VOOS[site].FVMI_negV	= results[site*11+10].value;
		}
		else
		{
			cont_pre_CS2O[site].FVMI_negV	= results[site*11].value;
			cont_pre_GHA[site].FVMI_negV	= results[site*11+1].value;
			cont_pre_GLB[site].FVMI_negV	= results[site*11+2].value;
			cont_pre_GHC[site].FVMI_negV	= results[site*11+3].value;
			cont_pre_SB[site].FVMI_negV		= results[site*11+4].value;
			cont_pre_LSSA[site].FVMI_negV	= results[site*11+5].value;
			cont_pre_LSSC[site].FVMI_negV	= results[site*11+6].value;
			cont_pre_CS2P[site].FVMI_negV	= results[site*11+7].value;
			cont_pre_CS1M[site].FVMI_negV	= results[site*11+8].value;
			cont_pre_CP2[site].FVMI_negV	= results[site*11+9].value;
			cont_pre_VOOS[site].FVMI_negV	= results[site*11+10].value;
		}
	}
	return SUCCESS;
}

// ***********************************************************
// Stores contact test for SPU_EVEN_ODD grouping
// ***********************************************************
int	store_contact_data_SPU_CONT_EVEN( RESULTS_STR results[] )
{
	int				site;

	FOR_EACH_SITE( site )
	{
		if( Post_Cont )
		{
			cont_post_CS2O[site].FIMV = results[site*12].value;
			cont_post_GHA[site].FIMV = results[site*12+1].value;
		}
		else
		{
			cont_pre_CS2O[site].FIMV = results[site*12].value;
			cont_pre_GHA[site].FIMV = results[site*12+1].value;

		}
	}
	return SUCCESS;
}

// ***********************************************************
// Stores contact test for DPU_EVEN_EVEN grouping
// ***********************************************************
int	store_contact_data_DPU_CONT_EVEN( RESULTS_STR results[] )
{
	int				site;

	FOR_EACH_SITE( site )
	{
		if( Post_Cont )
		{
			cont_post_DIAG[site].FVMI_negV  = results[site].value;
			cont_post_SCK[site].FVMI_negV   = results[site+4].value;
			cont_post_SDO[site].FVMI_negV   = results[site+8].value;
			cont_post_HA[site].FVMI_negV    = results[site+12].value;
			cont_post_HB[site].FVMI_negV    = results[site+16].value;
			cont_post_HC[site].FVMI_negV    = results[site+20].value;
			cont_post_RESET[site].FVMI_negV = results[site+24].value;
			cont_post_SAL[site].FVMI_negV   = results[site+28].value;
			cont_post_SCL[site].FVMI_negV	= results[site+32].value; 
		}
		else
		{
			cont_pre_DIAG[site].FVMI_negV	= results[site].value;
			cont_pre_SCK[site].FVMI_negV	= results[site+4].value;
			cont_pre_SDO[site].FVMI_negV	= results[site+8].value;
			cont_pre_HA[site].FVMI_negV		= results[site+12].value;
			cont_pre_HB[site].FVMI_negV		= results[site+16].value;
			cont_pre_HC[site].FVMI_negV		= results[site+20].value;
			cont_pre_RESET[site].FVMI_negV	= results[site+24].value;
			cont_pre_SAL[site].FVMI_negV	= results[site+28].value;
			cont_pre_SCL[site].FVMI_negV	= results[site+32].value;
		}
	}
	return SUCCESS;
}

// ***********************************************************
// Stores contact test for SPU_CONT_ALL grouping
// ***********************************************************
int	store_contact_data_SPU_CONT_ALL_POS_FV( RESULTS_STR results[] )
{
	int				site;

	FOR_EACH_SITE( site )
	{
		if( Post_Cont )
		{
			cont_post_CA[site].FVMI_posV = results[site*3].value;
			cont_post_CB[site].FVMI_posV = results[site*3+1].value;
			cont_post_CC[site].FVMI_posV = results[site*3+2].value;
		}
		else
		{
			cont_pre_CA[site].FVMI_posV = results[site*3].value;	
			cont_pre_CB[site].FVMI_posV = results[site*3+1].value;	
			cont_pre_CC[site].FVMI_posV = results[site*3+2].value;	
		}
	}

	return SUCCESS;
}

// ***********************************************************
// Stores contact test for APU_HV_FLOAT grouping
// ***********************************************************
int	store_contact_data_APU_CONT_HV_FLOAT( RESULTS_STR results[],  RESULTS_STR resultsDIAG[] )
{
	int				site;

	FOR_EACH_SITE( site )
	{
		if( Post_Cont )
		{
			cont_post_RESET[site].FVMI_posV = results[site*8].value;
			cont_post_EN[site].FVMI_posV = results[site*8+1].value;
			cont_post_HA[site].FVMI_posV = results[site*8+2].value;
			cont_post_LA[site].FVMI_posV = results[site*8+3].value;
			cont_post_HB[site].FVMI_posV = results[site*8+4].value;
			cont_post_LB[site].FVMI_posV = results[site*8+5].value;
			cont_post_HC[site].FVMI_posV = results[site*8+6].value;
			cont_post_LC[site].FVMI_posV = results[site*8+7].value;
			cont_post_DIAG[site].FVMI_posV = resultsDIAG[site].value;
		}
		else
		{
			cont_pre_RESET[site].FVMI_posV = results[site*8].value;
			cont_pre_EN[site].FVMI_posV = results[site*8+1].value;
			cont_pre_HA[site].FVMI_posV = results[site*8+2].value;
			cont_pre_LA[site].FVMI_posV = results[site*8+3].value;
			cont_pre_HB[site].FVMI_posV = results[site*8+4].value;
			cont_pre_LB[site].FVMI_posV = results[site*8+5].value;
			cont_pre_HC[site].FVMI_posV = results[site*8+6].value;
			cont_pre_LC[site].FVMI_posV = results[site*8+7].value;
			cont_pre_DIAG[site].FVMI_posV = resultsDIAG[site].value;
		}
	}
	return SUCCESS;
}


// ***********************************************************
// Stores contact test for APU_HV_FLOAT grouping
// ***********************************************************
int	store_contact_data_APU_GLx_LSSx_HV( RESULTS_STR GLx_results[], RESULTS_STR LSSx_results[] )
{
	int				site;

	FOR_EACH_SITE( site )
	{
		if( Post_Cont )
		{
			cont_post_GLA[site].FVMI_posV	= GLx_results[site*3].value;
			cont_post_GLB[site].FVMI_posV	= GLx_results[site*3+1].value;
			cont_post_GLC[site].FVMI_posV	= GLx_results[site*3+2].value;
											
			cont_post_LSSA[site].FVMI_posV	= LSSx_results[site*3].value;
			cont_post_LSSB[site].FVMI_posV	= LSSx_results[site*3+1].value;
			cont_post_LSSC[site].FVMI_posV	= LSSx_results[site*3+2].value;
		}
		else
		{
			cont_pre_GLA[site].FVMI_posV	= GLx_results[site*3].value;
			cont_pre_GLB[site].FVMI_posV	= GLx_results[site*3+1].value;
			cont_pre_GLC[site].FVMI_posV	= GLx_results[site*3+2].value;

			cont_pre_LSSA[site].FVMI_posV	= LSSx_results[site*3].value;
			cont_pre_LSSB[site].FVMI_posV	= LSSx_results[site*3+1].value;
			cont_pre_LSSC[site].FVMI_posV	= LSSx_results[site*3+2].value;
		}
	}
	return SUCCESS;
}

// ***********************************************************
// Stores contact test for APU_HV_FLOAT grouping
// ***********************************************************
int	store_contact_data_SPI_HV( RESULTS_STR SPI_HV_leak[] )
{
	int				site;

	FOR_EACH_SITE( site )
	{
		if( Post_Cont )
		{
			cont_post_STR[site].FVMI_posV = SPI_HV_leak[site].value;
			cont_post_SCK[site].FVMI_posV = SPI_HV_leak[4+site].value;
			cont_post_SDI[site].FVMI_posV = SPI_HV_leak[8+site].value;
			cont_post_SDO[site].FVMI_posV = SPI_HV_leak[12+site].value;
		}
		else
		{
			cont_pre_STR[site].FVMI_posV = SPI_HV_leak[site].value;
			cont_pre_SCK[site].FVMI_posV = SPI_HV_leak[4+site].value;
			cont_pre_SDI[site].FVMI_posV = SPI_HV_leak[8+site].value;
			cont_pre_SDO[site].FVMI_posV = SPI_HV_leak[12+site].value;
		}
	}
	return SUCCESS;
}


int	store_contact_data_APU_SxL_HV( RESULTS_STR SxL_HV_leak[] )
{
	int				site;

	FOR_EACH_SITE( site )
	{
		if( Post_Cont )
		{
			cont_post_SAL[site].FVMI_posV = SxL_HV_leak[site*3].value;
			cont_post_SBL[site].FVMI_posV = SxL_HV_leak[site*3+1].value;
			cont_post_SCL[site].FVMI_posV = SxL_HV_leak[site*3+2].value;
		}
		else
		{
			cont_pre_SAL[site].FVMI_posV = SxL_HV_leak[site*3].value;
			cont_pre_SBL[site].FVMI_posV = SxL_HV_leak[site*3+1].value;
			cont_pre_SCL[site].FVMI_posV = SxL_HV_leak[site*3+2].value;
		}
	}
	return SUCCESS;
}

int	store_contact_data_CSAmp_HV( RESULTS_STR CSM_HV_leak[], RESULTS_STR CSP_HV_leak[], RESULTS_STR CSO_HV_leak[] )
{
	int				site;

	FOR_EACH_SITE( site )
	{
		if( Post_Cont )
		{
			cont_post_CS1M[site].FVMI_posV = CSM_HV_leak[site*3].value;
			cont_post_CS2M[site].FVMI_posV = CSM_HV_leak[site*3+1].value;
			cont_post_CS3M[site].FVMI_posV = CSM_HV_leak[site*3+2].value;

			cont_post_CS1P[site].FVMI_posV = CSP_HV_leak[site*3].value;
			cont_post_CS2P[site].FVMI_posV = CSP_HV_leak[site*3+1].value;
			cont_post_CS3P[site].FVMI_posV = CSP_HV_leak[site*3+2].value;

			cont_post_CS1O[site].FVMI_posV = CSO_HV_leak[site*3].value;
			cont_post_CS2O[site].FVMI_posV = CSO_HV_leak[site*3+1].value;
			cont_post_CS3O[site].FVMI_posV = CSO_HV_leak[site*3+2].value;
		}
		else
		{
			cont_pre_CS1M[site].FVMI_posV = CSM_HV_leak[site*3].value;
			cont_pre_CS2M[site].FVMI_posV = CSM_HV_leak[site*3+1].value;
			cont_pre_CS3M[site].FVMI_posV = CSM_HV_leak[site*3+2].value;
										  
			cont_pre_CS1P[site].FVMI_posV = CSP_HV_leak[site*3].value;
			cont_pre_CS2P[site].FVMI_posV = CSP_HV_leak[site*3+1].value;
			cont_pre_CS3P[site].FVMI_posV = CSP_HV_leak[site*3+2].value;
										  
			cont_pre_CS1O[site].FVMI_posV = CSO_HV_leak[site*3].value;
			cont_pre_CS2O[site].FVMI_posV = CSO_HV_leak[site*3+1].value;
			cont_pre_CS3O[site].FVMI_posV = CSO_HV_leak[site*3+2].value;
		}
	}
	return SUCCESS;
}

int store_contact_data_Cx_FV( RESULTS_STR results[] )
{
	int				site;

	FOR_EACH_SITE( site )
	{
		if( Post_Cont )
		{
			cont_post_CA[site].FVMI_negV = results[site*2].value;
			cont_post_CC[site].FVMI_negV = results[site*2+1].value;
		}
		else
		{
			cont_pre_CA[site].FVMI_negV = results[site*2].value;	
			cont_pre_CC[site].FVMI_negV = results[site*2+1].value;	
		}
	}
	return SUCCESS;
}

int	meas_HV_leak_CPx( int &DSIndex, double cp1_V, double cp2_V )
{
	RESULTS_STR				CP1_HV_leak[NUM_SITES],
							CP2_HV_leak[NUM_SITES];

	cbitclose(	C1_APU_to_STR_SDI_SCK_or_CS1M_CS2M_CP2,
				C47_APU_to_SCK_or_CP2 );
	if( location == PROBETEST )
		cbitopen( C47_APU_to_SCK_or_CP2 );
	lwait(3 MS);
	hcmuxon( MPUH_HCM2_GP, HCMxD_Relay, HCMUX_RESET_ON, HCMUX_WAIT_ON );	// CP1
	lwait(3 MS );				

	apu12set( APU19_SCK_CP2_GP, APU12_FV, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//	sp100set( SPU0_MTX_VBRG_UP1_CA_GP, SP_FV, cp1_V, SP_100V, SP_100MA );
	if( temperature != HOT )	//Golf fixed for Room
	{
		if(0) //try using APU
		{
			cbitclose( C9_APU_to_CP1_or_VREG );
			lwait(3 MS);
			apu12set( APU15_VREG_CP1_GP, APU12_FV, cp1_V, APU12_30V, APU12_1MA, APU12_PIN_TO_VI );
			lwait(15 MS );
			apu12mi( APU15_VREG_CP1_GP, APU12_MI_10X, 100, 11);
			groupgetresults( CP1_HV_leak, NUM_SITES );
			msScaleDataAll( 1E3, CP1_HV_leak, NUM_SITES );
		}
		else
		{
			sp100set( SPU0_MTX_VBRG_UP1_CA_GP, SP_FV, cp1_V, SP_30V, SP_1MA );
		//	sp100set( SPU0_MTX_VBRG_UP1_CA_GP, SP_FV, 1.2, SP_30V, SP_10MA );//RoomCold
			lwait(15 MS );
			sp100mi( SPU0_MTX_VBRG_UP1_CA_GP, SP_MV_1X, SP_MI_10X, 100, 11.0 );
			groupgetresults( CP1_HV_leak, NUM_SITES );
			msScaleDataAll( 1E3, CP1_HV_leak, NUM_SITES );
		}
	}
		else
//Hot	
		{
	sp100set( SPU0_MTX_VBRG_UP1_CA_GP, SP_FV, cp1_V, SP_30V, SP_1MA );
	lwait(10 MS );
	sp100mi( SPU0_MTX_VBRG_UP1_CA_GP, SP_MV_1X, SP_MI_100X, 100, 11.0 );
	groupgetresults( CP1_HV_leak, NUM_SITES );
	msScaleDataAll( 1E3, CP1_HV_leak, NUM_SITES );
		}		
	// Set CP1 to same voltage as CP2 - no voltage across cap.  Setting CP1 to 0V will forward 
	// bias diode between CP2 and CP1
	sp100set( SPU0_MTX_VBRG_UP1_CA_GP, SP_FV, cp2_V, SP_100V, SP_10MA );

	// OS_PRE_4_CP1_FV_POS
	msLogResultAll( DSIndex++, CP1_HV_leak, NUM_SITES );
	if(fastBin()) return( FAILURE );

	if( Post_Cont )
		store_contact_data( type_FVMI_pos, cont_post_CP1, CP1_HV_leak );
	else
		store_contact_data( type_FVMI_pos, cont_pre_CP1, CP1_HV_leak );

////if( temperature == HOT )
////	{
	apu12set( APU19_SCK_CP2_GP, APU12_FV, cp2_V, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	lwait(7 MS );
	apu12mi( APU19_SCK_CP2_GP , APU12_MI_10X, 120, 11 );
	groupgetresults( CP2_HV_leak, NUM_SITES );
	msScaleDataAll( 1E3, CP2_HV_leak, NUM_SITES );
	////}
	////else
	////apu12mi( APU19_SCK_CP2_GP , APU12_MI_10X, 1000, 1000 );
	////groupgetresults( CP2_HV_leak, NUM_SITES );
	////msScaleDataAll( 1E3, CP2_HV_leak, NUM_SITES );
		
	//sp100set( SPU0_MTX_VBRG_UP1_CA_GP, SP_OFF, 0, SP_100V, SP_1MA );

	// OS_PRE_4_CP2_FV_POS
	msLogResultAll( DSIndex++, CP2_HV_leak, NUM_SITES );
	if(fastBin()) return( FAILURE );

	if( Post_Cont )
		store_contact_data( type_FVMI_pos, cont_post_CP2, CP2_HV_leak );
	else
		store_contact_data( type_FVMI_pos, cont_pre_CP2, CP2_HV_leak );
	
	if(0) //try using APU
	{
		//turn off APU, eval codes
		apu12set( APU15_VREG_CP1_GP, APU12_OFF, 0.0, APU12_30V, APU12_1MA, APU12_PIN_TO_VI );
		lwait(3 MS);
		cbitopen( C9_APU_to_CP1_or_VREG );
		lwait(3 MS);
	}

	apu12set( APU19_SCK_CP2_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	lwait(2 MS);
	sp100set( SPU0_MTX_VBRG_UP1_CA_GP, SP_OFF, 0, SP_100V, SP_10MA );
	
	hcmuxoff( MPUH_HCM2_GP, HCMxD_Relay, HCMUX_WAIT_OFF);		// CP1
	cbitopen(	C1_APU_to_STR_SDI_SCK_or_CS1M_CS2M_CP2,
				C47_APU_to_SCK_or_CP2 );
	lwait(3 MS );

	return 1;
}

int	meas_HV_leak_GHx_Sx( int &DSIndex, double Vforce )
{
	RESULTS_STR				GHx_HV_leak[NUM_SITES*3],
							Sx_HV_leak[NUM_SITES*3];
							//GHB_HV_leak[NUM_SITES],
							//GHC_HV_leak[NUM_SITES];

	cbitclose(	C2_APU_to_Sx,
				C49_HCM_to_SX_or_LSSX,
				C58_LSSx_to_PGND,	
				C5_APU_to_HA_LA_or_GHA_GLA,
				C52_APU_to_HB_LB_or_GHB_GLB,
				C53_APU_to_HC_LC_or_GHC_GLC );
	lwait(3 MS);
	gprclosem(	GPM_UP1_SPU_GP,
				GPM_UP2_SPU_GP,
				GPM_UP3_SPU_GP );
	lwait(3 MS );				

	sp100set( SPU3_UP4_VBB_S1_GP , SP_FV, Vforce, SP_10V, SP_20MA );
	sp100set( SPU_CONT_ALL_GP , SP_FV, Vforce, SP_10V, SP_20MA );
	// To prevent the active and passive turn on from kicking in, force Sx to same voltage
	apu12set( APU_Sx_GP , APU12_FV, Vforce, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	apu12set( APU_GHX_GP , APU12_FV, Vforce, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	lwait(2 MS );

	apu12mi( APU_GHX_GP , APU12_MI_1X, 21, 11.0 );
	groupgetresults( GHx_HV_leak, NUM_SITES*3 );
	msScaleDataAll( 1E3, GHx_HV_leak, NUM_SITES*3 );
		
	for( int i=0; i<3; i++ )
	{
		// OS_PRE_48_GHA_FV_POS
		// OS_PRE_43_GHB_FV_POS
		// OS_PRE_38_GHC_FV_POS
		msLogResultAll( DSIndex++, GHx_HV_leak, NUM_SITES*3, i, 3 );
	}

	apu12set( APU_GHX_GP , APU12_FV, Vforce, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	apu12set( APU_Sx_GP , APU12_FV, Vforce, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	lwait(10 MS );

	apu12mi( APU_Sx_GP , APU12_MI_10X, 21, 11.0 );
	groupgetresults( Sx_HV_leak, NUM_SITES*3 );
	msScaleDataAll( 1E3, Sx_HV_leak, NUM_SITES*3 );
		
	sp100set( SPU3_UP4_VBB_S1_GP , SP_OFF, 0, SP_10V, SP_20MA );
	sp100set( SPU_CONT_ALL_GP, SP_OFF, 0, SP_10V, SP_20MA );
	apu12set( APU_GHX_GP , APU12_OFF, 0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	apu12set( APU_Sx_GP , APU12_OFF, 0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	
	for( i=0; i<3; i++ )
	{
		// OS_PRE_1_SA_FV_POS
		// OS_PRE_44_SB_FV_POS
		// OS_PRE_39_SC_FV_POS
		msLogResultAll( DSIndex++, Sx_HV_leak, NUM_SITES*3, i, 3 );
	}

	store_contact_data_APU_GHx_Sx_ALL( GHx_HV_leak, Sx_HV_leak );
	
	gpropenm(	GPM_UP1_SPU_GP,
				GPM_UP2_SPU_GP,
				GPM_UP3_SPU_GP );
	lwait(3 MS);
	cbitopen(	C2_APU_to_Sx,
				C58_LSSx_to_PGND,
				C49_HCM_to_SX_or_LSSX,	
				C5_APU_to_HA_LA_or_GHA_GLA,
				C52_APU_to_HB_LB_or_GHB_GLB,
				C53_APU_to_HC_LC_or_GHC_GLC );
	lwait(3 MS );

	return 1;
}

int	meas_HV_leak_Vbb_Vreg( int &DSIndex, double Vbb_leak_pos, double Vreg_leak_pos )
{
	RESULTS_STR				//Vbb_HV_leak[NUM_SITES],
							Vreg_HV_leak[NUM_SITES];

	gprclosem( GPM_UP4_SPU_GP );
	cbitclose( C57_Sx_to_PGND,	
			   C58_LSSx_to_PGND );
	lwait(3 MS);
	maton( MTX_SPU0H_GP, MTX0_VREG_GP, FALSE );
	lwait(3 MS );

	sp100set( SPU3_UP4_VBB_S1_GP, SP_FV, Vbb_leak_pos, SP_100V, SP_1MA );
	sp100set( SPU0_MTX_VBRG_UP1_CA_GP, SP_FV, Vreg_leak_pos, SP_10V, SP_2MA );
	lwait(10 MS );
	if( temperature == (COLD&Post_Cont))
		lwait(30 MS );
	
	sp100mi( SPU0_MTX_VBRG_UP1_CA_GP, SP_MV_1X, SP_MI_100X, 210, 11 );
	groupgetresults( Vreg_HV_leak, NUM_SITES );
	msScaleDataAll( 1E3, Vreg_HV_leak, NUM_SITES );		

	sp100set( SPU3_UP4_VBB_S1_GP, SP_OFF, 0, SP_100V, SP_1MA );
	sp100set( SPU0_MTX_VBRG_UP1_CA_GP, SP_OFF, 0, SP_100V, SP_1MA );

	// OS_PRE_7_VBB_FV_POS
	SetSubTestNumber( SubTestNmbr[++DSIndex]);
	
	// OS_PRE_3_Vreg_FV_POS
	msLogResultAll( DSIndex++, Vreg_HV_leak, NUM_SITES );

	if( Post_Cont )
	{
		store_contact_data( type_FVMI_pos, cont_pre_Vreg, Vreg_HV_leak );
	}
	else
	{
		store_contact_data( type_FVMI_pos, cont_post_Vreg, Vreg_HV_leak );
	}	

	gpropenm( GPM_UP4_SPU_GP );
	lwait(3 MS);
	matoff( MTX_SPU0H_GP, MTX0_VREG_GP, FALSE );
	cbitopen( C57_Sx_to_PGND,	
			   C58_LSSx_to_PGND );
	lwait(3 MS );

	return 1;
}


int	meas_HV_leak_APU_float( int &DSIndex, double Vforce, double Vforce_Diag)
{
	RESULTS_STR				APU_float_HV_leak[NUM_SITES*8],
							Diag_HV_leak[NUM_SITES];
							//APU_float_HV_leak_all[NUM_SITES*9];

	gprclosem( GPM_UP4_SPU_GP );
	cbitclose(	C3_APU0to11LFS_to_AGND_DGS_or_MPUHFS );
	lwait(3 MS );
	
	sp100set( SPU3_UP4_VBB_S1_GP, SP_FV, 0, SP_10V, SP_20MA );

	mpuset( MPU_GP, MPU_FV_LO_CHAN, MPU_120V_40MA, Vforce, 0.04, -0.04 );

	apu12set( APU_CONT_FLOAT_HV_GP , APU12_FV, 0.0, APU12_3p6V, APU12_100UA, APU12_PIN_TO_VI );
	lwait(7 MS );

	apu12mi( APU_CONT_FLOAT_HV_GP , APU12_MI_1X, 21, 11 );	
	groupgetresults( APU_float_HV_leak, NUM_SITES*8 );
	msScaleDataAll( 1E3, APU_float_HV_leak, NUM_SITES*8 );
		
	// OS_PRE_12_Reset_FV_POS
	// OS_PRE_11_Enable_FV_POS
	// OS_PRE_18_HA_FV_POS
	// OS_PRE_19_LA_FV_POS
	// OS_PRE_20_HB_FV_POS
	// OS_PRE_21_LB_FV_POS
	// OS_PRE_22_HC_FV_POS
	// OS_PRE_23_LC_FV_POS
	for(int i=0;i<8;i++)	
		msLogResultAll( DSIndex++, APU_float_HV_leak , NUM_SITES*8, i, 8 );
	
	///SEPARATE DIAG PIN
	mpuset( MPU_GP, MPU_FV_LO_CHAN, MPU_120V_40MA, Vforce_Diag, 0.04, -0.04 );
	apu12set( APU_CONT_DIAG_HV_GP , APU12_FV, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
	lwait(7 MS );

	apu12mi( APU_CONT_DIAG_HV_GP , APU12_MI_10X, 26, 11.0 );	
	groupgetresults( Diag_HV_leak, NUM_SITES );
	msScaleDataAll( 1E3, Diag_HV_leak, NUM_SITES );
	mpuset( MPU_GP, MPU_FV_LO_CHAN, MPU_120V_40MA, 0, 0.04, -0.04 );//Kua: Fixed spike at CS2O by dischage here	
	// OS_PRE_17_DIAG_FV_POS
	msLogResultAll( DSIndex++, Diag_HV_leak, NUM_SITES, 0, 1 );

	apu12set( APU_CONT_FLOAT_HV_GP, APU12_OFF, 0.0, APU12_3p6V, APU12_100UA, APU12_PIN_TO_VI );
	apu12set( APU_CONT_DIAG_HV_GP, APU12_OFF, 0.0, APU12_3p6V, APU12_100UA, APU12_PIN_TO_VI );
	mpuset( MPU_GP, MPU_OFF, MPU_120V_40MA, Vforce, 0.04, -0.04 );
	sp100set( SPU3_UP4_VBB_S1_GP, SP_OFF, 0, SP_10V, SP_20MA );
	////SEPARATE DIAG PIN

	if(fastBin()) return( msSiteStat( MS_ALL ) );

	cbitopen(	C3_APU0to11LFS_to_AGND_DGS_or_MPUHFS );
	gpropenm( GPM_UP4_SPU_GP );

	lwait(3 MS );

	store_contact_data_APU_CONT_HV_FLOAT( APU_float_HV_leak, Diag_HV_leak) ;	

	return 1;
}

int	meas_HV_leak_GLx_LSSx( int &DSIndex, double Vforce_GLx, double Vforce_LSSx )
{
	RESULTS_STR				GLx_HV_leak[NUM_SITES*3],
							LSSx_HV_leak[NUM_SITES*3];

	cbitclose(	C5_APU_to_HA_LA_or_GHA_GLA,
				C52_APU_to_HB_LB_or_GHB_GLB,	
				C53_APU_to_HC_LC_or_GHC_GLC	);
	lwait(3 MS);
	maton( MTX_SPU0H_GP, MTX0_VREG_GP, FALSE );
	gprclosem( GPM_UP4_SPU_GP );
	lwait(3 MS );
	
	sp100set( SPU0_MTX_VBRG_UP1_CA_GP, SP_FV, Vforce_GLx, SP_10V, SP_2MA );
	sp100set( SPU3_UP4_VBB_S1_GP, SP_FV, Vforce_GLx, SP_10V, SP_2MA );
	
	
	apu12set( APU_GLX_GP , APU12_FV, Vforce_GLx, APU12_30V, APU12_1MA, APU12_PIN_TO_VI );
	apu12set( APU_LSSX_GP , APU12_FV, Vforce_LSSx, APU12_30V, APU12_1MA, APU12_PIN_TO_VI );
	lwait(7 MS );

	apu12mi( APU_GLX_GP , APU12_MI_10X, 21, 11.0 );	// 100uA effective range
	groupgetresults( GLx_HV_leak, NUM_SITES*3 );
	msScaleDataAll( 1E3, GLx_HV_leak, NUM_SITES*3 );

	apu12mi( APU_LSSX_GP , APU12_MI_10X, 21, 11.0 );	// 100uA effective range
	groupgetresults( LSSx_HV_leak, NUM_SITES*3 );
	msScaleDataAll( 1E3, LSSx_HV_leak, NUM_SITES*3 );

	apu12set( APU_GLX_GP, APU12_OFF, 0.0, APU12_30V, APU12_1MA, APU12_PIN_TO_VI );
	apu12set( APU_LSSX_GP, APU12_OFF, 0.0, APU12_30V, APU12_1MA, APU12_PIN_TO_VI );
	
	sp100set( SPU0_MTX_VBRG_UP1_CA_GP, SP_OFF, 0, SP_10V, SP_2MA );
	sp100set( SPU3_UP4_VBB_S1_GP, SP_OFF, 0, SP_10V, SP_2MA );
			
	// OS_PRE_47_GLA_FV_POS
	// OS_PRE_43_GLB_FV_POS
	// OS_PRE_38_GLC_FV_POS
	for(int i=0;i<3;i++)	
		msLogResultAll( DSIndex++, GLx_HV_leak , NUM_SITES*3, i, 3 );
	
	// OS_PRE_46_LSSA_FV_POS
	// OS_PRE_41_LSSB_FV_POS
	// OS_PRE_36_LSSC_FV_POS
	for( i=0;i<3;i++)	
		msLogResultAll( DSIndex++, LSSx_HV_leak , NUM_SITES*3, i, 3 );


	cbitopen(	C5_APU_to_HA_LA_or_GHA_GLA,
				C52_APU_to_HB_LB_or_GHB_GLB,	
				C53_APU_to_HC_LC_or_GHC_GLC	);
	lwait(3 MS);
	matoff( MTX_SPU0H_GP, MTX0_VREG_GP, FALSE );
	gpropenm( GPM_UP4_SPU_GP );
	lwait(3 MS );

	store_contact_data_APU_GLx_LSSx_HV( GLx_HV_leak, LSSx_HV_leak );

	return 1;
}



int	meas_HV_SPI_DPIN( int &DSIndex, double Vforce )
{
	RESULTS_STR		SPI_HV_leak[NUM_SITES*4], SDO_HV_leak[NUM_SITES];
	int site;

	dpinviset( "SPIPins" , DPIN_FV, Vforce, DPIN_10V, DPIN_128UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );
	lwait(7 MS );
		
	dpinmi( "SPIPins" , 52, 50.0, MS_ALL );//More sample 100 fix unstable issue
	groupgetresults( SPI_HV_leak , NUM_SITES*4 );
	msScaleDataAll( 1E3, SPI_HV_leak, NUM_SITES*4 );

	dpinviset( "SPIPins" , DPIN_OFF, 0, DPIN_10V, DPIN_128UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );

	//check SDO with APU rather than DPIN
	apu12set( APU21_SDO_CS3P_GP , APU12_FV, Vforce, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
	lwait(7 MS );

	apu12mi( APU21_SDO_CS3P_GP , APU12_MI_10X, 21, 11.0 );	// 100uA effective range
	groupgetresults( SDO_HV_leak, NUM_SITES );

	apu12set( APU21_SDO_CS3P_GP , APU12_OFF, Vforce, APU12_3p6V, APU12_100UA, APU12_PIN_TO_VI );
	lwait(7 MS );

	msScaleDataAll( 1E3, SDO_HV_leak, NUM_SITES );

	FOR_EACH_SITE( site )
	{
		SPI_HV_leak[NUM_SITES*3+site].value = SDO_HV_leak[site].value;
	}
	// OS_PRE_13_STR_FV_POS
	// OS_PRE_14_SCK_FV_POS
	// OS_PRE_15_SDI_FV_POS
	// OS_PRE_16_SDO_FV_POS
	for(int i=0;i<4;i++)
		msLogResultAll( DSIndex++, SPI_HV_leak , NUM_SITES*4, i*NUM_SITES, 1 );

	store_contact_data_SPI_HV( SPI_HV_leak) ;

	return 1;
}

int	meas_HV_leak_SxL( int &DSIndex, double Vforce )
{
	RESULTS_STR				SxL_HV_leak[NUM_SITES*3];
	
	apu12set( APU_SxL_GP , APU12_FV, Vforce, APU12_30V, APU12_1MA, APU12_PIN_TO_VI );
	lwait(2 MS );

	apu12mi( APU_SxL_GP , APU12_MI_10X, 52, 10.0 );	// 100uA effective range
	groupgetresults( SxL_HV_leak, NUM_SITES*3 );
	msScaleDataAll( 1E3, SxL_HV_leak, NUM_SITES*3 );

	apu12set( APU_SxL_GP, APU12_OFF, 0.0, APU12_30V, APU12_1MA, APU12_PIN_TO_VI );
			
	// OS_PRE_24_SAL_FV_POS
	// OS_PRE_25_SBL_FV_POS
	// OS_PRE_26_SCL_FV_POS
	for(int i=0;i<3;i++)	
		msLogResultAll( DSIndex++, SxL_HV_leak , NUM_SITES*3, i, 3 );
	
	store_contact_data_APU_SxL_HV( SxL_HV_leak );

	return 1;
}

int	meas_HV_leak_CSAmp( int &DSIndex, double VforceCSM, double VforceCSP, double VforceCSO )
{
	RESULTS_STR				CSM_HV_leak[NUM_SITES*3],
							CSP_HV_leak[NUM_SITES*3],
							CSO_HV_leak[NUM_SITES*3];
	
	cbitclose(	C0_APU_to_DIAG_or_CS1P,
				C1_APU_to_STR_SDI_SCK_or_CS1M_CS2M_CP2,
				C4_APU_to_SDO_or_CS3P,
				C6_APU_to_RESET_or_CS1O_and_APU_to_EN_or_CS2O,
				C31_AMP_INPUTS_to_GND_DIV_or_APU,
				C35_APU_to_SAL_or_CS2P,
				C37_APU_to_SBL_or_CS3O,
				C39_APU_to_SCL_or_CS3M ) ;
	lwait(3 MS );

	apu12set( APU_CSxM_GP , APU12_FV, VforceCSM, APU12_30V, APU12_1MA, APU12_PIN_TO_VI );
	apu12set( APU_CSxP_GP , APU12_FV, VforceCSP, APU12_30V, APU12_1MA, APU12_PIN_TO_VI );
	lwait(2 MS );

	apu12mi( APU_CSxM_GP , APU12_MI_10X, 100, 10.0 );	// 100uA effective range
	groupgetresults( CSM_HV_leak, NUM_SITES*3 );
	msScaleDataAll( 1E3, CSM_HV_leak, NUM_SITES*3 );

	apu12mi( APU_CSxP_GP , APU12_MI_10X, 100, 10.0 );	// 100uA effective range
	groupgetresults( CSP_HV_leak, NUM_SITES*3 );
	msScaleDataAll( 1E3, CSP_HV_leak, NUM_SITES*3 );

	// OS_PRE_34_CS1M_FV_POS
	// OS_PRE_28_CS3M_FV_POS
	// OS_PRE_31_CS2M_FV_POS
	for(int i=0;i<3;i++)	
		msLogResultAll( DSIndex++, CSM_HV_leak , NUM_SITES*3, i, 3 );

	// OS_PRE_33_CS1P_FV_POS
	// OS_PRE_30_CS2P_FV_POS
	// OS_PRE_27_CS3P_FV_POS
	for(i=0;i<3;i++)	
		msLogResultAll( DSIndex++, CSP_HV_leak , NUM_SITES*3, i, 3 );

	
	apu12set( APU_CSxM_GP, APU12_OFF, 0.0, APU12_30V, APU12_1MA, APU12_PIN_TO_VI );
	apu12set( APU_CSxP_GP, APU12_OFF, 0.0, APU12_30V, APU12_1MA, APU12_PIN_TO_VI );

	//Moved to measure CSxO separately from CSxM and CSxP. Orig code placement commented out above
	apu12setcapload( APU_CSxO_GP, APU12_FV, VforceCSO, APU12_3p6V, APU12_100UA, 5, APU12_PIN_TO_VI );
	//apu12set( APU_CSxO_GP , APU12_FV, VforceCSO, APU12_30V, APU12_1MA, APU12_PIN_TO_VI );
	lwait(10 MS );

	apu12mi( APU_CSxO_GP , APU12_MI_10X, 52, 10.0 );	// 100uA effective range
	groupgetresults( CSO_HV_leak, NUM_SITES*3 );
	msScaleDataAll( 1E3, CSO_HV_leak, NUM_SITES*3 );

	// OS_PRE_35_CS1O_FV_POS
	// OS_PRE_32_CS2O_FV_POS
	// OS_PRE_29_CS3O_FV_POS
	for(i=0;i<3;i++)	
		msLogResultAll( DSIndex++, CSO_HV_leak , NUM_SITES*3, i, 3 );

	apu12set( APU_CSxO_GP, APU12_OFF, 0.0, APU12_30V, APU12_1MA, APU12_PIN_TO_VI );

	store_contact_data_CSAmp_HV( CSM_HV_leak, CSP_HV_leak, CSO_HV_leak );

	cbitopen(	C0_APU_to_DIAG_or_CS1P,
				C11_2p2UF_to_BLEEDER_or_VREG,
				C1_APU_to_STR_SDI_SCK_or_CS1M_CS2M_CP2,
				C4_APU_to_SDO_or_CS3P,
				C6_APU_to_RESET_or_CS1O_and_APU_to_EN_or_CS2O,
				C31_AMP_INPUTS_to_GND_DIV_or_APU,
				C35_APU_to_SAL_or_CS2P,
				C37_APU_to_SBL_or_CS3O,
				C39_APU_to_SCL_or_CS3M ) ;
	lwait(3 MS );


	return 1;
}  

// ***********************************************************
// Calculates and datalogs delta leakage tests
// ***********************************************************
int Delta_Leak_Test(int &DSIndex, CONTACT_TEST_TYPE type, CONTACT_PIN_DATA pre_struct[], CONTACT_PIN_DATA post_struct[])
	{	int		site;
		double post_leak[NUM_SITES];
		double pre_leak[NUM_SITES];
		RESULTS_STR Delta_Leak_results[NUM_SITES];

		FOR_EACH_SITE( site )
		{
			if(type == type_FVMI_neg)
			{
				post_leak[site] = post_struct[site].FVMI_negV;
				pre_leak[site] = pre_struct[site].FVMI_negV;		
			}
			else
			{
				post_leak[site] = post_struct[site].FVMI_posV;
				pre_leak[site] = pre_struct[site].FVMI_posV;
			}

			Delta_Leak_results[site].value = post_leak[site] - pre_leak[site];
			msLogResult( site, DSIndex, Delta_Leak_results[site].value );
		}

		DSIndex++;
		SetTestNumber( TestNmbr[DSIndex] );
		return SUCCESS;
	}

#include	"includes.h"

// Test Function: Contact
ETS_PRGFLOW_FUNC Contact( int DSIndex, LPCTSTR TestLabel )
{
	mark(0);


    //////////////////////////////////////
    // Update test numbering information
    SetTestNumber( TestNmbr[DSIndex] );
    SetSubTestNumber( SubTestNmbr[DSIndex] );


	RESULTS_STR		contact_lss1_vbb1_fimv[NUM_SITES*2],
					contact_lss1_vbb1_fvmi[NUM_SITES*2],
					contact_lss2_vbb2_fimv[NUM_SITES*2],
					contact_lss2_vbb2_fvmi[NUM_SITES*2],
					contact_out_fimv[NUM_SITES*3],
					contact_out_fvmi[NUM_SITES*3],
					//contact_outc_fimv[NUM_SITES],
					//contact_outc_fvmi[NUM_SITES],
					contact_even_fimv[NUM_SITES*4],
					contact_even_fvmi[NUM_SITES*4],
					contact_odd_fimv[NUM_SITES*3],
					contact_odd_fvmi[NUM_SITES*3],
					contact_cp1_fimv[NUM_SITES],
					contact_cp1_fvmi[NUM_SITES],

					contact_pos_lss1_vbb1_fvmi[NUM_SITES*2],
					contact_pos_lss2_vbb2_fvmi[NUM_SITES*2],
					contact_pos_out_fvmi[NUM_SITES*3],
					contact_pos_even_fvmi[NUM_SITES*4],					
					contact_pos_odd_fvmi[NUM_SITES*3],
					contact_pos_cp1_fvmi[NUM_SITES],

					contact_pad[ NUM_SITES ];
	int				i,idx, site;

	double			rpad[NUM_SITES];

	vbbmpu	= false;
	

	//since real bad things can happen if a part fails contact we are overriding the SOF variable......
	SOF_state = GetTestMainVariable(STOP_ON_FAIL);

	if( !PostContinuity )
	{
		SetTestMainVariable(STOP_ON_FAIL, 1);
		bemf_test_time=0;
		cp_test_time=0;
		contact_test_time=0;
		post_contact_test_time=0;
		timing_test_time=0;
		eeprom_check_test_time=0;
		eeprom_program_test_time=0;
		scan_test_time=0;
		ocl_test_time=0;
		rdson_test_time=0;
		currents_test_time=0;
		bandgap_test_time=0;
		ibias_test_time=0;
		pll_test_time=0;
		tsd_test_time=0;
		uvlo_test_time=0;
		vbb_comps_test_time=0;
		ocp_test_time=0;
	}
	


	for( i=0; i<NUM_SITES; i++ )
	{
		eeprom_data[i].VBG_trim = 0x0;
		eeprom_data[i].PLL_trim = 0x0;
		eeprom_data[i].Ibias_trim = 0x0;
		//eeprom_data[i].Iocl_gain_trim = 0x0;
		//eeprom_data[i].Iocl_offset_trim = 0x0;
		eeprom_data[i].HS_Vds_sensor_trim = 0x0;
		eeprom_data[i].LS_Vds_sensor_trim = 0x0;
		eeprom_data[i].HS_slew_trim = 0x0;
		eeprom_data[i].LS_slew_trim = 0x0;
	}

	if( test_count > 50 )
		test_count = 0;
	else
		test_count++;

	if( test_count == 0 )
	{
		mbits.get_eprom_short( DUT_TED, 1, 0 );
	}

	if( !PostContinuity )
	{
		FOR_EACH_SITE( site )
		{
			//Eagle_SN
			msLogResult( site, DSIndex, mbits.eeprom_get_SN(MOAAB_EAGLE_ID) );

			//Apps_Status
			if(mbits.eeprom_ted_match(MB_EEPROM) )
				msLogResult( site, DSIndex+1, 1 ); 
			else
				msLogResult( site, DSIndex+1, 1 );

			//DUT_Status
			if( location != PROBETEST )
			{
				if( mbits.eeprom_ted_match(DUT_RASCO_EEPROM)  )
					msLogResult( site, DSIndex+2, 1 );
				else
					msLogResult( site, DSIndex+2, 1 );
			}

		}
		DSIndex+=3;
		SetSubTestNumber(SubTestNmbr[DSIndex]);


	}

	if fastBin()	return FAILURE;

	alarmset( ALARM_KELVIN, OFF );
	alarmset( ALARM_CLAMP, OFF );
	alarmset( ALARM_OVERRANGE, OFF );

	if (location == PROBETEST && PostContinuity)	//due to negative spike on CP2 at probe
		lwait(20 MSEC);

	//////////////////////
	//LSS & VBB fimv, fvmi
	//per datasheet pin diagrams, 
	//should ground OUTx & CP1 while checking VBB 
	//////////////////////
	mbits.set(	//GP_CONTACT1
				VBB1_APU_c,	
				LSS1_APU_c,

				//OUTA_BUS_c,	
				OUTB_BUS_c,
				OUTC_BUS_c,
				CP1_BUS_c,

				//look for shorts on 2 adjacent pins
				VCP_BUS_c,	
				NC_BUS_c,

				//look for shorts to exposed pad
				EPAD_BUS_c,	
				
				//bring buses to ground
				BUS1A_GND_c,		
				BUS2A_GND_c,
				BUS1B_GND_c,
				BUS2B_GND_c					
				);
	cbitclose (VBB1_TO_VBB2, LSS1_TO_LOPIN0, LSS2_TO_LOPIN5);
	lwait ( 2 MSEC );

	apu12set( GP_CONTACT1,	APU12_FI, -2,	APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
	lwait( 1 MSEC );
	apu12mv( GP_CONTACT1, 41, 10.0);
	groupgetresults( contact_lss1_vbb1_fimv, NUM_SITES*2);
	//1	3	OS_pre_p10_LSS_fimv_apu2
	//1	4	OS_pre_p7_VBB_fimv_apu7
	for ( idx = 0; idx < 2; idx++)				// Log Results
		msLogResultAll( DSIndex++, contact_lss1_vbb1_fimv, NUM_SITES*2, idx, 2 );
	if fastBin() return FAILURE;
	SetSubTestNumber( SubTestNmbr[DSIndex] );

	mbits.set(
				BUS1A_GND_o,		
				BUS2A_GND_o,
				BUS1B_GND_o,
				BUS2B_GND_o					
				);
	lwait ( 2 MSEC );


	apu12set( GP_CONTACT1,	APU12_FV, -0.15,	APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
	if ( package == ET_32 ) //Coach
		apu12set( GP_CONTACT1,	APU12_FV, -0.14,	APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
	else
		apu12set( GP_CONTACT1,	APU12_FV, -0.15,	APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
	lwait ( 1 MSEC );
	apu12mi(GP_CONTACT1, APU12_MI_1X, 41, 10.0 );
    //apu12mi(GP_CONTACT1, APU12_MI_1X, 3999, 100 );
	groupgetresults( contact_lss1_vbb1_fvmi, NUM_SITES*2);
	msScaleDataAll ( 1E3, contact_lss1_vbb1_fvmi, NUM_SITES*2);	//mA to uA
	apu12set( GP_CONTACT1,	APU12_OFF, -0.15,	APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
	lwait ( 2 MSEC );

	if( !PostContinuity )
	{
		groupgetresults( pre_contact_neg_lss1_vbb1_fvmi, NUM_SITES*2);
		msScaleDataAll ( 1E3, pre_contact_neg_lss1_vbb1_fvmi, NUM_SITES*2);	//mA to uA
	}
	apu12set( GP_CONTACT1,	APU12_FV, 1.5,	APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
	lwait ( 1 MSEC );
	apu12mi(GP_CONTACT1, APU12_MI_1X, 41, 10.0 );
	groupgetresults( contact_pos_lss1_vbb1_fvmi, NUM_SITES*2);
	msScaleDataAll ( 1E3, contact_pos_lss1_vbb1_fvmi, NUM_SITES*2);	//mA to uA

	if( !PostContinuity )
	{
		groupgetresults( pre_contact_pos_lss1_vbb1_fvmi, NUM_SITES*2);
		msScaleDataAll ( 1E3, pre_contact_pos_lss1_vbb1_fvmi, NUM_SITES*2);	//mA to uA
	}

	//1	5	OS_pre_p10_LSS_fvmi_apu2
	//1	6	OS_pre_p7_VBB_fvmi_apu7
	for ( idx = 0; idx < 2; idx++)				// Log Results
		msLogResultAll( DSIndex++, contact_lss1_vbb1_fvmi, NUM_SITES*2, idx, 2 );
	if fastBin() return FAILURE;
	SetSubTestNumber( SubTestNmbr[DSIndex] );

	for ( idx = 0; idx < 2; idx++)				// Log Results
		msLogResultAll( DSIndex++, contact_pos_lss1_vbb1_fvmi, NUM_SITES*2, idx, 2 );
	if fastBin() return FAILURE;
	SetSubTestNumber( SubTestNmbr[DSIndex] );


	apu12set( GP_CONTACT1,	APU12_OFF, 0.0,	APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );

	mbits.set(	//GP_CONTACT1
				VBB1_APU_o,	
				LSS1_APU_o,

				VBB2_APU_c,	
				LSS2_APU_c,

				BUS1A_GND_c,		
				BUS2A_GND_c,
				BUS1B_GND_c,
				BUS2B_GND_c	
			
				);
	lwait ( 2 MSEC );

	apu12set( GP_CONTACT2,	APU12_FI, -2,	APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
	lwait( 1 MSEC );
	apu12mv( GP_CONTACT2, 41, 10.0);
	groupgetresults( contact_lss2_vbb2_fimv, NUM_SITES*2);

	//1	3	OS_pre_p10_LSS_fimv_apu2
	//1	4	OS_pre_p7_VBB_fimv_apu7
	for ( idx = 0; idx < 2; idx++)				// Log Results
		msLogResultAll( DSIndex++, contact_lss2_vbb2_fimv, NUM_SITES*2, idx, 2 );
	if fastBin() return FAILURE;
	SetSubTestNumber( SubTestNmbr[DSIndex] );

	mbits.set(
				BUS1A_GND_o,		
				BUS2A_GND_o,
				BUS1B_GND_o,
				BUS2B_GND_o					
				);
	lwait ( 2 MSEC );

	
	apu12set( GP_CONTACT2,	APU12_FV, -0.15,APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
	lwait ( 1 MSEC );
	apu12mi(GP_CONTACT2, APU12_MI_1X, 41, 10.0 );
	groupgetresults( contact_lss2_vbb2_fvmi, NUM_SITES*2);
	msScaleDataAll ( 1E3, contact_lss2_vbb2_fvmi, NUM_SITES*2);	//mA to uA
	apu12set( GP_CONTACT2,	APU12_OFF, -0.15,	APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
	lwait ( 2 MSEC );

	if( !PostContinuity )
	{
		groupgetresults( pre_contact_neg_lss2_vbb2_fvmi, NUM_SITES*2);
		msScaleDataAll ( 1E3,  pre_contact_neg_lss2_vbb2_fvmi, NUM_SITES*2);	//mA to uA
	}

	apu12set( GP_CONTACT2,	APU12_FV, 1.5,	APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
	lwait ( 1 MSEC );
	apu12mi(GP_CONTACT2, APU12_MI_1X, 41, 10.0 );
	groupgetresults( contact_pos_lss2_vbb2_fvmi, NUM_SITES*2);
	msScaleDataAll ( 1E3, contact_pos_lss2_vbb2_fvmi, NUM_SITES*2);	//mA to uA

	if( !PostContinuity )
	{
		groupgetresults( pre_contact_pos_lss2_vbb2_fvmi, NUM_SITES*2);
		msScaleDataAll ( 1E3,  pre_contact_pos_lss2_vbb2_fvmi, NUM_SITES*2);	//mA to uA
	}

	//1	5	OS_pre_p10_LSS_fvmi_apu2
	//1	6	OS_pre_p7_VBB_fvmi_apu7
	for ( idx = 0; idx < 2; idx++)				// Log Results
		msLogResultAll( DSIndex++, contact_lss2_vbb2_fvmi, NUM_SITES*2, idx, 2 );
	if fastBin() return FAILURE;
	SetSubTestNumber( SubTestNmbr[DSIndex] );

	for ( idx = 0; idx < 2; idx++)				// Log Results
		msLogResultAll( DSIndex++, contact_pos_lss2_vbb2_fvmi, NUM_SITES*2, idx, 2 );
	if fastBin() return FAILURE;
	SetSubTestNumber( SubTestNmbr[DSIndex] ); 

	apu12set( GP_CONTACT2,	APU12_OFF, 0.0,	APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );



	if (location != PROBETEST && !PostContinuity)
	{
		//measure VBB and LSS resistances for Rdson measurements
		mbits.set(	

					VBB2_APU_o,	
					VBB1_APU_c,	
					LSS2_APU_c,

					_APU_A_GND_c,
					_APU_B_GND_c,

					VBB2_APU_LO_c,
					LSS1_APU_LO_c				
					);
		cbitclose (VBB1_TO_VBB2, LSS1_TO_LOPIN0, LSS2_TO_LOPIN5);
		lwait ( 2 MSEC );

		apu12set( GP_VBB1_APU,	APU12_FI, 200,	APU12_10V, APU12_200MA, APU12_PIN_TO_VI );
		apu12set( GP_LSS2_APU,	APU12_FI, 200,	APU12_10V, APU12_200MA, APU12_PIN_TO_VI );

		//sp100set( GP_VBB1_SPU, SP_FI, 0.1, SP_10V, SP_200MA );	
		//sp100set( GP_LSS2_SPU, SP_FI, 0.1, SP_10V, SP_200MA );	
		lwait ( 2 MSEC );

		apu12mv(  GP_VBB1_APU, 41, 10.0);
		//sp100mv( GP_VBB1_SPU, SP_MV_1X, SP_MI_1X, 100, 13.0 );
		groupgetresults( VBB_resistance, NUM_SITES);
		msScaleDataAll ( 5E3, VBB_resistance, NUM_SITES);	//mV to mOhms
		msLogResultAll( DSIndex++, VBB_resistance);

		apu12mv(  GP_LSS2_APU, 41, 10.0);
		//sp100mv( GP_VBB1_SPU, SP_MV_1X, SP_MI_1X, 100, 13.0 );
		groupgetresults( LSS_resistance, NUM_SITES);
		msScaleDataAll ( 5E3, LSS_resistance, NUM_SITES);	//mV to mOhms
		msLogResultAll( DSIndex++, LSS_resistance);
		if fastBin()	return( msSiteStat( MS_ALL ) );

		apu12set( GP_VBB1_APU,	APU12_OFF, 100,	APU12_10V, APU12_200MA, APU12_PIN_TO_VI );
		apu12set( GP_LSS2_APU,	APU12_OFF, 100,	APU12_10V, APU12_200MA, APU12_PIN_TO_VI );

		mbits.set(	

					VBB1_APU_o,	
					LSS2_APU_o,
					LSS2_APU_o,

					_APU_A_GND_o,
					_APU_B_GND_o,

					VBB2_APU_LO_o,
					LSS1_APU_LO_o
				
					);
		cbitopen (VBB1_TO_VBB2, LSS1_TO_LOPIN0, LSS2_TO_LOPIN5);
		lwait ( 2 MSEC );
	}
	else if (!PostContinuity)
	{
		DSIndex+=2;
		SetSubTestNumber(SubTestNmbr[DSIndex]);
	}


	/////////////////
	//OUTx fimv, fvmi
	//per datasheet pin diagrams, 
	//should ground LSS while checking OUTx
	/////////////////
	mbits.set(		
				VBB2_APU_o,	
				LSS2_APU_o,
		
				//take OUTx from ground
				OUTA_BUS_o,	
				OUTB_BUS_o,
				OUTC_BUS_o,
				//OUTx to APUs
				OUTA_APU_c,	
				OUTB_APU_c,
				OUTC_APU_c,
				
				VBB1_BUS_c,	
				LSS1_BUS_c,
				VBB2_BUS_c,	
				LSS2_BUS_c,

				CTAP_BUS_c,

				BUS1A_GND_c,		
				BUS2A_GND_c,
				BUS1B_GND_c,
				BUS2B_GND_c		

				// EVEN pins  to ground
				//CP1_BUS_c,	
				//VCP_BUS_c,
				////NFLT_PIN17_BUS_c,
				////FG_BUS_c
				
				//PAD already grounded
				//PAD_PIN11_BUS_c,	

				//NC_PIN31_BUS_c,
				);
	cbitopen (LSS1_TO_LOPIN0, LSS2_TO_LOPIN5);
	lwait ( 2 MSEC );
	
	//apu12set( GP_OUTC_APU,	APU12_FV, 0.0,	APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );	//ground OUTC, since it is adjacent to OUTB
	//lwait ( 500 );
	apu12set( GP_OUT_APU, APU12_FI, -2,	APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
	//lwait( 1 MSEC );
	apu12mv( GP_OUT_APU, 41, 10.0);
	//apu12mv( GP_OUT_APU, 3999, 100.0);
	groupgetresults( contact_out_fimv, NUM_SITES*3);
	//1	7	OS_pre_p9_OUTA_fimv_apu4
	//1	8	OS_pre_p9_OUTB_fimv_apu3
	for ( idx = 0; idx < 3; idx++)				// Log Results
		msLogResultAll( DSIndex++, contact_out_fimv, NUM_SITES*3, idx, 3 );
	if fastBin() return FAILURE;
	SetSubTestNumber( SubTestNmbr[DSIndex] ); 



	mbits.set(
				BUS1A_GND_o,		
				BUS2A_GND_o,
				BUS1B_GND_o,
				BUS2B_GND_o					
				);
	lwait ( 2 MSEC );


	apu12set( GP_OUT_APU, APU12_FV, -0.15, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
	lwait ( 1 MSEC );
	apu12mi(GP_OUT_APU,	APU12_MI_1X, 41, 10.0 );
	groupgetresults( contact_out_fvmi, NUM_SITES*3);
	msScaleDataAll ( 1E3, contact_out_fvmi, NUM_SITES*3);	//mA to uA
	apu12set( GP_OUT_APU, APU12_OFF, -0.15, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
	lwait ( 2 MSEC );

	if( !PostContinuity )
	{
		groupgetresults( pre_contact_neg_out_fvmi, NUM_SITES*3);
		msScaleDataAll ( 1E3, pre_contact_neg_out_fvmi, NUM_SITES*3);	//mA to uA
	}

	apu12set( GP_OUT_APU, APU12_FV, 1.5, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
	lwait ( 1 MSEC );
	apu12mi(GP_OUT_APU,	APU12_MI_1X, 41, 10.0 );
	groupgetresults(  contact_pos_out_fvmi, NUM_SITES*3);
	msScaleDataAll ( 1E3, contact_pos_out_fvmi, NUM_SITES*3);	//mA to uA

	if( !PostContinuity )
	{
		groupgetresults( pre_contact_pos_out_fvmi, NUM_SITES*3);
		msScaleDataAll ( 1E3, pre_contact_pos_out_fvmi, NUM_SITES*3);	//mA to uA
	}

	//1	9	OS_pre_p9_OUTA_fvmi_apu4
	//1	10	OS_pre_p11_OUTB_fvmi_apu3
	for ( idx = 0; idx < 3; idx++)				// Log Results
		msLogResultAll( DSIndex++, contact_out_fvmi, NUM_SITES*3, idx, 3 );
	if fastBin() return FAILURE;
	SetSubTestNumber( SubTestNmbr[DSIndex] ); 

	for ( idx = 0; idx < 3; idx++)				// Log Results
		msLogResultAll( DSIndex++, contact_pos_out_fvmi, NUM_SITES*3, idx, 3 );
	if fastBin() return FAILURE;
	SetSubTestNumber( SubTestNmbr[DSIndex] ); 

	////apu12set( GP_OUT_AB_APU,	APU12_FV, 0.0,	APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );	//ground OUTB, since it is adjacent to OUTC
	////lwait ( 500 );
	////apu12set( GP_OUTC_APU,		APU12_FI, -2,	APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
	////lwait( 1 MSEC );
	////apu12mv( GP_OUTC_APU, 21, 10.0 );
	////groupgetresults( contact_outc_fimv, NUM_SITES);
	//////1	11	OS_pre_p12_OUTC_fimv_apu0
	////msLogResultAll( DSIndex++, contact_outc_fimv);
	////if fastBin()	return( msSiteStat( MS_ALL ) );

	////apu12set( GP_OUTC_APU,		APU12_FV,-0.15,	APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
	////lwait ( 1 MSEC );
	////apu12mi(GP_OUTC_APU,		APU12_MI_1X, 21, 10.0 );
	////groupgetresults( contact_outc_fvmi, NUM_SITES);
	////msScaleDataAll ( 1E3, contact_outc_fvmi, NUM_SITES);	//mA to uA
	//////1	12	OS_pre_p12_OUTC_fvmi_apu0
	////msLogResultAll( DSIndex++, contact_outc_fvmi);
	//if fastBin()	return( msSiteStat( MS_ALL ) );

	//////////////////////
	//ODD pin fimv, fvmi
	//CP1, FF2, FG, CTAP
	//////////////////////
	apu12set( GP_OUT_APU,	APU12_OFF, 0.0,	APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );	
	//apu12set( GP_OUTC_APU,		APU12_OFF, 0.0,	APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
	lwait ( 500 );
	mbits.set(	// OUTx back to ground
				CTAP_BUS_o,
				CP1_BUS_o,
				VCP_BUS_o,

				OUTA_BUS_c,	
				OUTB_BUS_c,
				OUTC_BUS_c,
				// OUTx from APUs
				OUTA_APU_o,	
				OUTB_APU_o,
				OUTC_APU_o,
				
				VBB1_BUS_o,	
				LSS1_BUS_o,
				VBB2_BUS_o,	
				LSS2_BUS_o,
				// EVEN pins (already) to ground 
				//CP1_BUS_c,
				//VCP_BUS_c,
				//NFLT_PIN17_BUS_c,
				//FG_BUS_c,
				CP2_BUS_c,
				PWM_BUS_c,
				FF1_BUS_c,
				VCP_BUS_c,

				BUS1A_GND_c,		
				BUS2A_GND_c,
				BUS1B_GND_c,
				BUS2B_GND_c,	

				// ODD pins to APUs
				CP1_APU_c,
				FF2_APU_c,
				FG_APU_c,
				CTAP_APU_c);

	lwait ( 2 MSEC );


	apu12set( GP_CONTACT_ODD,	APU12_FI, -2,	APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
	apu12set( GP_CP1_APU,	APU12_FI, -2,	APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
	lwait( 1 MSEC );
	apu12mv( GP_CONTACT_ODD, 41, 10);
	groupgetresults( contact_odd_fimv, NUM_SITES*3);

	apu12mv( GP_CP1_APU, 41, 10);
	groupgetresults( contact_cp1_fimv, NUM_SITES);
	//1	13	OS_pre_p5_CP2_fimv_apu7
	//1	14	OS_pre_p15_VREF_fimv_apu8
	//1	15	OS_pre_p17_TEST_fimv_apu2
	//1	16	OS_pre_p19_SPD_fimv_apu1

	msLogResultAll	(DSIndex++, contact_cp1_fimv, NUM_SITES);
	if fastBin() return FAILURE;
	SetSubTestNumber( SubTestNmbr[DSIndex] ); 

	for ( idx = 0; idx < 3; idx++)				// Log Results
		msLogResultAll( DSIndex++, contact_odd_fimv, NUM_SITES*3, idx, 3 );
	if fastBin() return FAILURE;
	SetSubTestNumber( SubTestNmbr[DSIndex] ); 


	mbits.set(
				BUS1A_GND_o,		
				BUS2A_GND_o,
				BUS1B_GND_o,
				BUS2B_GND_o					
				);
	lwait ( 2 MSEC );


	if ( package == ET_32 ) //Coach
	apu12set( GP_CONTACT_ODD, APU12_FV, -0.08, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
	else
	apu12set( GP_CONTACT_ODD, APU12_FV, -0.15, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
	apu12set( GP_CP1_APU, APU12_FV, -0.15, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
	lwait (4 MSEC );
	apu12mi(GP_CONTACT_ODD, APU12_MI_1X, 41, 10.0 );
	groupgetresults( contact_odd_fvmi, NUM_SITES*3);
	msScaleDataAll ( 1E3, contact_odd_fvmi, NUM_SITES*3);	//mA to uA

	if( !PostContinuity )
	{
		groupgetresults( pre_contact_neg_odd_fvmi, NUM_SITES*3);
		msScaleDataAll ( 1E3, pre_contact_neg_odd_fvmi, NUM_SITES*3);	//mA to uA
	}

	apu12mi(GP_CP1_APU,	APU12_MI_1X, 41, 10.0 );
	groupgetresults( contact_cp1_fvmi, NUM_SITES);
	msScaleDataAll ( 1E3, contact_cp1_fvmi, NUM_SITES);		//mA to uA

	if( !PostContinuity )
	{
		groupgetresults( pre_contact_neg_cp1_fvmi, NUM_SITES);
		msScaleDataAll ( 1E3, pre_contact_neg_cp1_fvmi, NUM_SITES);	//mA to uA
	}

	apu12set( GP_CONTACT_ODD, APU12_OFF, -0.15,	APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
	apu12set( GP_CP1_APU, APU12_OFF, -0.15, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
	lwait(2 MSEC);

	apu12set( GP_CP1_APU, APU12_FV, 1, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	
	if ( package == ET_32 ) //say
	apu12set( GP_CP1_APU, APU12_FV, 1.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	else
	apu12set( GP_CP1_APU, APU12_FV, 1.5, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );//JMV - change force voltage from 1V to 1.5V. 
	lwait (4 MSEC );
	apu12mi(GP_CP1_APU,	APU12_MI_10X, 41, 10.0 );
	groupgetresults( contact_pos_cp1_fvmi, NUM_SITES);
	msScaleDataAll ( 1E3, contact_pos_cp1_fvmi, NUM_SITES);	//mA to uA

	if( !PostContinuity )
	{
		groupgetresults( pre_contact_pos_cp1_fvmi, NUM_SITES);
		msScaleDataAll ( 1E3, pre_contact_pos_cp1_fvmi, NUM_SITES);	//mA to uA
	}

	apu12set( GP_CP1_APU, APU12_FV, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	apu12set( GP_CP1_APU, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );

	apu12set( GP_FF2_APU, APU12_FV, 9.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	apu12set( GP_FG_APU, APU12_FV, 9.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	apu12set( GP_CTAP_APU, APU12_FV, 2.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	lwait(8 MSEC);
	apu12mi(GP_CONTACT_ODD,	APU12_MI_1X, 41, 10.0 );
	groupgetresults( contact_pos_odd_fvmi, NUM_SITES*3);
	msScaleDataAll ( 1E3, contact_pos_odd_fvmi, NUM_SITES*3);	//mA to uA

	if( !PostContinuity )
	{
		groupgetresults( pre_contact_pos_odd_fvmi, NUM_SITES*3);
		msScaleDataAll ( 1E3, pre_contact_pos_odd_fvmi, NUM_SITES*3);	//mA to uA
	}

	//1	17	OS_pre_p5_CP2_fvmi_apu7
	//1	18	OS_pre_p15_VREF_fvmi_apu8
	//1	19	OS_pre_p17_TEST_fvmi_apu2
	//1	20	OS_pre_p19_SPD_fvmi_apu1

	msLogResultAll		(DSIndex++, contact_cp1_fvmi, NUM_SITES);
	if fastBin() return FAILURE;
	SetSubTestNumber( SubTestNmbr[DSIndex] ); 

	for ( idx = 0; idx < 3; idx++)				// Log Results
		msLogResultAll( DSIndex++, contact_odd_fvmi, NUM_SITES*3, idx, 3 );
	if fastBin() return FAILURE;
	SetSubTestNumber( SubTestNmbr[DSIndex] ); 

	msLogResultAll		(DSIndex++, contact_pos_cp1_fvmi, NUM_SITES);
	if fastBin() return FAILURE;
	SetSubTestNumber( SubTestNmbr[DSIndex] ); 

	for ( idx = 0; idx < 3; idx++)				// Log Results
		msLogResultAll( DSIndex++, contact_pos_odd_fvmi, NUM_SITES*3, idx, 3);
	if fastBin() return FAILURE;
	SetSubTestNumber( SubTestNmbr[DSIndex] ); 


	/////////////////////
	//EVEN pin fimv, fvmi
	//CP2, PWM, FF1, VCP
	/////////////////////

	apu12set( GP_CP1_APU, APU12_OFF, 10.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	apu12set( GP_FF2_APU, APU12_OFF, 9.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	apu12set( GP_FG_APU, APU12_OFF, 9.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	apu12set( GP_CTAP_APU, APU12_OFF, 2.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	//apu12set( GP_CONTACT_ODD,	APU12_OFF, 0.0,	APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );

	mbits.set(	//VBB_MPU_o,
				//VBB_BUS_c,

				//ODD pins from APUs
				CP1_APU_o,
				FF2_APU_o,
				FG_APU_o,
				CTAP_APU_o,

				//OUTx from buses
				//OUTA_BUS_o,	
				//OUTB_BUS_o,
				//OUTC_BUS_o,

				// EVEN pins to APUs
				CP2_BUS_o,
				PWM_BUS_o,
				FF1_BUS_o,
				VCP_BUS_o,

				CP2_APU_c,
				PWM_APU_c,
				FF1_APU_c,
				VCP_APU_c,

				BUS1A_GND_c,		
				BUS2A_GND_c,
				BUS1B_GND_c,
				BUS2B_GND_c,

				// ODD pins to GND
				CP1_BUS_c,
				FF2_BUS_c,
				FG_BUS_c,
				CTAP_BUS_c);
				
	lwait ( 2 MSEC );

	apu12set( GP_CONTACT_EVEN,	APU12_FI, -2,	APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
	lwait( 1 MSEC );
	apu12mv( GP_CONTACT_EVEN, 41, 10.0 );
	groupgetresults( contact_even_fimv, NUM_SITES*4);
	//1	21	OS_pre_p4_CP1_fimv_apu9
	//1	22	OS_pre_p6_VCP_fimv_apu11
	//1	23	OS_pre_p18_NFLT_fimv_apu6
	//1	24	OS_pre_p20_FG_fimv_apu5
	for ( idx = 0; idx < 4; idx++)				// Log Results
		msLogResultAll( DSIndex++, contact_even_fimv, NUM_SITES*4, idx, 4 );
	if fastBin() return FAILURE;
	SetSubTestNumber( SubTestNmbr[DSIndex] ); 


	mbits.set(
				BUS1A_GND_o,		
				BUS2A_GND_o,
				BUS1B_GND_o,
				BUS2B_GND_o					
				);
	lwait ( 2 MSEC );


	apu12set( GP_CONTACT_EVEN,	APU12_FV,-0.15,	APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
	lwait ( 1 MSEC );
	apu12mi(GP_CONTACT_EVEN, APU12_MI_1X, 41, 10.0 );
	groupgetresults( contact_even_fvmi, NUM_SITES*4);
	msScaleDataAll ( 1E3, contact_even_fvmi, NUM_SITES*4);	//mA to uA
	apu12set( GP_CONTACT_EVEN,	APU12_OFF,-0.15,	APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
	lwait(2 MSEC);

	if( !PostContinuity )
	{
		groupgetresults( pre_contact_neg_even_fvmi, NUM_SITES*4);
		msScaleDataAll ( 1E3, pre_contact_neg_even_fvmi, NUM_SITES*4);	//mA to uA
	}

	apu12set( GP_CP2_APU, APU12_FV, 1.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	apu12set( GP_PWM_APU, APU12_FV, 6.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	apu12set( GP_FF1_APU, APU12_FV, 6.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	apu12set( GP_VCP_APU, APU12_FV, 9.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );

	lwait (4 MSEC );
	apu12mi(GP_CONTACT_EVEN, APU12_MI_1X, 41, 10.0 );
	groupgetresults( contact_pos_even_fvmi, NUM_SITES*4);
	msScaleDataAll ( 1E3, contact_pos_even_fvmi, NUM_SITES*4);	//mA to uA

	if( !PostContinuity )
	{
		groupgetresults( pre_contact_pos_even_fvmi, NUM_SITES*4);
		msScaleDataAll ( 1E3, pre_contact_pos_even_fvmi, NUM_SITES*4);	//mA to uA
	}

	//1	25	OS_pre_p4_CP1_fvmi_apu9
	//1	26	OS_pre_p6_VCP_fvmi_apu11
	//1	27	OS_pre_p18_NFLT_fvmi_apu6
	//1	28	OS_pre_p20_FG_fvmi_apu5
	for ( idx = 0; idx < 4; idx++)				// Log Results
		msLogResultAll( DSIndex++, contact_even_fvmi, NUM_SITES*4, idx, 4 );
	if fastBin() return FAILURE;
	SetSubTestNumber( SubTestNmbr[DSIndex] ); 

	for ( idx = 0; idx < 4; idx++)				// Log Results
		msLogResultAll( DSIndex++, contact_pos_even_fvmi, NUM_SITES*4, idx, 4 );
	if fastBin() return FAILURE;
	SetSubTestNumber( SubTestNmbr[DSIndex] ); 

	
	////////////
	//Clean Up
	///////////
	apu12set( GP_VCP_APU, APU12_OFF, 2.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	apu12set( GP_CP2_APU, APU12_OFF, 10.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	apu12set( GP_PWM_APU, APU12_OFF, 9.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	apu12set( GP_FF1_APU, APU12_OFF, 9.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );


	//apu12set( GP_CONTACT_EVEN,	APU12_OFF, 0.0,	APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
	mbits.set(	
				// OUTx from ground
				OUTA_BUS_o,	
				OUTB_BUS_o,
				OUTC_BUS_o,
					
				// EVEN pins from APUs  
				CP2_APU_o,
				PWM_APU_o,
				FF1_APU_o,
				VCP_APU_o,

				// ODD pins from ground				
				CP1_BUS_o,
				FF2_BUS_o,
				FG_BUS_o,
				CTAP_BUS_o,
				EPAD_BUS_o,	

				//buses back from ground
				BUS1A_GND_o,		
				BUS2A_GND_o,
				BUS1B_GND_o,
				BUS2B_GND_o
				);


	if(( !PostContinuity )  && ( location == PACKAGETEST ))
	{
		mbits.set( EPAD_BUS_o,	EPAD_APU_c );
		cbitclose ( PAD_TO_PIN11 );
		lwait ( 2 MSEC );

		double ipad = 0.025;		// 25uA
		// Thermal pad check	
		apu12set( GP_EPAD_APU, APU12_FI, ipad, APU12_10V, APU12_100UA, APU12_PIN_TO_VI );		// same apu as OUTA   
		lwait (1 MSEC);
		apu12mv (GP_EPAD_APU, 21,10 );
		groupgetresults( contact_pad, NUM_SITES);

		FOR_EACH_SITE(site)
		{
			rpad[site] = (contact_pad[site].value / ipad);		// V/mA=kOhm
	
			//OS_PRE_PAD_FI
			msLogResult	( site, DSIndex, rpad[site]);
		}
		
	
		apu12set( GP_EPAD_APU, APU12_OFF, 0.0, APU12_10V, APU12_100UA, APU12_PIN_TO_VI );
		lwait( 1 MSEC );

		mbits.set( EPAD_APU_o );	
		cbitopen ( PAD_TO_PIN11 );
		lwait( 2 MSEC );

		DSIndex++;
		if fastBin() return FAILURE;
	}
	else if(( PostContinuity ))
	{

		FOR_EACH_SITE(site)
		{
			for ( idx = 0; idx < 2; idx++)	
				delta_contact_neg_lss1_vbb1_fvmi[2*site+idx].value = contact_lss1_vbb1_fvmi[2*site+idx].value - pre_contact_neg_lss1_vbb1_fvmi[2*site+idx].value;
				
			for ( idx = 0; idx < 2; idx++)	
				delta_contact_neg_lss2_vbb2_fvmi[2*site+idx].value = contact_lss2_vbb2_fvmi[2*site+idx].value - pre_contact_neg_lss2_vbb2_fvmi[2*site+idx].value;

			for ( idx = 0; idx < 3; idx++)	
				delta_contact_neg_out_fvmi[3*site+idx].value = contact_out_fvmi[3*site+idx].value - pre_contact_neg_out_fvmi[3*site+idx].value;

			for ( idx = 0; idx < 3; idx++)	
				delta_contact_neg_odd_fvmi[3*site+idx].value = contact_odd_fvmi[3*site+idx].value - pre_contact_neg_odd_fvmi[3*site+idx].value;

			delta_contact_neg_cp1_fvmi[site].value = contact_cp1_fvmi[site].value - pre_contact_neg_cp1_fvmi[site].value;

			for ( idx = 0; idx < 4; idx++)	
				delta_contact_neg_even_fvmi[4*site+idx].value = contact_even_fvmi[4*site+idx].value - pre_contact_neg_even_fvmi[4*site+idx].value;


			for ( idx = 0; idx < 2; idx++)	
				delta_contact_pos_lss1_vbb1_fvmi[2*site+idx].value = contact_pos_lss1_vbb1_fvmi[2*site+idx].value - pre_contact_pos_lss1_vbb1_fvmi[2*site+idx].value;

			for ( idx = 0; idx < 2; idx++)	
				delta_contact_pos_lss2_vbb2_fvmi[2*site+idx].value = contact_pos_lss2_vbb2_fvmi[2*site+idx].value - pre_contact_pos_lss2_vbb2_fvmi[2*site+idx].value;

			for ( idx = 0; idx < 3; idx++)	
				delta_contact_pos_out_fvmi[3*site+idx].value = contact_pos_out_fvmi[3*site+idx].value - pre_contact_pos_out_fvmi[3*site+idx].value;

			for ( idx = 0; idx < 3; idx++)	
				delta_contact_pos_odd_fvmi[3*site+idx].value = contact_pos_odd_fvmi[3*site+idx].value - pre_contact_pos_odd_fvmi[3*site+idx].value;

			delta_contact_pos_cp1_fvmi[site].value = contact_pos_cp1_fvmi[site].value - pre_contact_pos_cp1_fvmi[site].value;

			for ( idx = 0; idx < 4; idx++)	
				delta_contact_pos_even_fvmi[4*site+idx].value = contact_pos_even_fvmi[4*site+idx].value - pre_contact_pos_even_fvmi[4*site+idx].value;
			
			for ( idx = 0; idx < 2; idx++)	
				msLogResult( site, DSIndex+idx, delta_contact_neg_lss1_vbb1_fvmi[2*site+idx].value);
			for ( idx = 0; idx < 2; idx++)	
				msLogResult( site, DSIndex+2+idx, delta_contact_pos_lss1_vbb1_fvmi[2*site+idx].value);
			for ( idx = 0; idx < 2; idx++)	
				msLogResult( site, DSIndex+4+idx, delta_contact_neg_lss2_vbb2_fvmi[2*site+idx].value);
			for ( idx = 0; idx < 2; idx++)	
				msLogResult( site, DSIndex+6+idx, delta_contact_pos_lss2_vbb2_fvmi[2*site+idx].value);
			for ( idx = 0; idx < 3; idx++)	
				msLogResult( site, DSIndex+8+idx, delta_contact_neg_out_fvmi[3*site+idx].value);
			for ( idx = 0; idx < 3; idx++)	
				msLogResult( site, DSIndex+11+idx, delta_contact_pos_out_fvmi[3*site+idx].value);
			msLogResult( site, DSIndex+14, delta_contact_neg_cp1_fvmi[site].value);
			for ( idx = 0; idx < 3; idx++)	
				msLogResult( site, DSIndex+15+idx, delta_contact_neg_odd_fvmi[3*site+idx].value);
			msLogResult( site, DSIndex+18, delta_contact_pos_cp1_fvmi[site].value);
			for ( idx = 0; idx < 3; idx++)	
				msLogResult( site, DSIndex+19+idx, delta_contact_pos_odd_fvmi[3*site+idx].value);
			for ( idx = 0; idx < 4; idx++)	
				msLogResult( site, DSIndex+22+idx, delta_contact_neg_even_fvmi[4*site+idx].value);
			for ( idx = 0; idx < 4; idx++)	
				msLogResult( site, DSIndex+26+idx, delta_contact_pos_even_fvmi[4*site+idx].value);		
/*


			for ( idx = 0; idx < 2; idx++)	
				msLogResult( site, DSIndex+idx, delta_contact_neg_lss1_vbb1_fvmi[2*site+idx].value);

			for ( idx = 0; idx < 2; idx++)	
				msLogResult( site, DSIndex+2+idx, delta_contact_neg_lss2_vbb2_fvmi[2*site+idx].value);

			for ( idx = 0; idx < 3; idx++)	
				msLogResult( site, DSIndex+4+idx, delta_contact_neg_out_fvmi[3*site+idx].value);

			for ( idx = 0; idx < 3; idx++)	
				msLogResult( site, DSIndex+7+idx, delta_contact_neg_out_fvmi[3*site+idx].value);

			msLogResult( site, DSIndex+10, delta_contact_neg_cp1_fvmi[site].value);

			for ( idx = 0; idx < 4; idx++)	
				msLogResult( site, DSIndex+11+idx, delta_contact_neg_out_fvmi[4*site+idx].value);


			for ( idx = 0; idx < 2; idx++)	
				msLogResult( site, DSIndex+15+idx, delta_contact_pos_lss1_vbb1_fvmi[2*site+idx].value);

			for ( idx = 0; idx < 2; idx++)	
				msLogResult( site, DSIndex+17+idx, delta_contact_pos_lss2_vbb2_fvmi[2*site+idx].value);

			for ( idx = 0; idx < 3; idx++)	
				msLogResult( site, DSIndex+19+idx, delta_contact_pos_out_fvmi[3*site+idx].value);

			for ( idx = 0; idx < 3; idx++)	
				msLogResult( site, DSIndex+22+idx, delta_contact_pos_out_fvmi[3*site+idx].value);

			msLogResult( site, DSIndex+25, delta_contact_pos_cp1_fvmi[site].value);

			for ( idx = 0; idx < 4; idx++)	
				msLogResult( site, DSIndex+26+idx, delta_contact_pos_out_fvmi[4*site+idx].value);
*/
		}

		DSIndex+=30;
		SetSubTestNumber(SubTestNmbr[DSIndex]);
		if fastBin() return FAILURE;

	}
	else
	{
		mbits.set( EPAD_APU_o );
		DSIndex++;		
	}


	Clear_Alarms();
	alarmset( ALARM_ALL, ON );
	alarmset( ALARM_TEMPERATURE, OFF );

	for( i=0; i<NUM_SITES; i++ )
	{
		if( msSiteStat( i ) )
			sitemap[i] = 1;
		else
			sitemap[i] = 0;
	}	

	if( PostContinuity )
		post_contact_test_time = ltime(0);
	else
		contact_test_time = ltime(0);

	//Test Time log
	if( !PostContinuity )
		PostContinuity = true;
  

    return( msSiteStat( MS_ALL ) ); // Return w/status



} // END_ETS_PRGFLOW_FUNC



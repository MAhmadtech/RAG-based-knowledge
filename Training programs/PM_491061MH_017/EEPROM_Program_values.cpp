#include	"includes.h"
#define	EEPROM_WAIT_IN_MS	(int)(4000*1.6)

// Test Function: EEPROM_Program_values
ETS_PRGFLOW_FUNC EEPROM_Program_values( int DSIndex, LPCTSTR TestLabel )
{
	SetTestNumber( TestNmbr[DSIndex] );
	SetSubTestNumber( SubTestNmbr[DSIndex] );

	int					site, i;
	unsigned long int	data[NUM_SITES][16], compare[NUM_SITES][16];
	double				vreg;
	BOOL				forceTrim;
	RESULTS_STR			VppMeas[NUM_SITES],
						marginVolts[NUM_SITES];

	testmode6	ms_eedata0[NUM_SITES];
	testmode7	ms_eedata1[NUM_SITES];
	testmode8	ms_eedata2[NUM_SITES];
	testmode9	ms_eedata3[NUM_SITES];

	bool	reprogram_EEPROM_row[16] = {true, true, false, false, false, false, false, false, false, false, false, false, false, true, false, false};

	forceTrim = GetUserSwitch(FORCE_TRIM);

	//if( temperature == HOT )
	//	setSPIHalfSpeed();
	
	// Power cycle
	//if( 0 )
	//{
	//	//apu12setcapload( VBB_APU_GP, APU12_FV, VBB_NOM, APU12_30V, APU12_100MA, Tramp( VBB_EEPROM, 16, 2.3), APU12_PIN_TO_VI );	//these are trim passes

	//	//Power cycle part to get trim into analog circuits
	//	vreg = 14.5;
	//	apu12set(VREG_APU_GP, APU12_OFF, 0, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );
	//	apu12setcapload( VBB_APU_GP, APU12_FV, 0.0, APU12_30V, APU12_100MA, Tramp( VBB_EEPROM, 12, 2.3), APU12_PIN_TO_VI );
	//	if( product == A491061 )
	//		apu12set( VIO_APU_GP, APU12_FV, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );

	//	lwait( 1 MS );
	//	
	//	apu12setcapload( VBB_APU_GP, APU12_FV, VBB_NOM, APU12_30V, APU12_100MA, Tramp( VBB_NOM, 12, 2.3), APU12_PIN_TO_VI );
	//	apu12set(VREG_APU_GP, APU12_FV, vreg, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );
	//	if( product == A491061 )
	//		apu12set( VIO_APU_GP, APU12_FV, VIO_MIN, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );

	//	dpinforce( "Enable", "1", DIG_HI, DIG_LO, MS_ALL );
	//	lwait( 5 MS );
	//	Test_Mode_Key();
	//}
	apu12set( VREG_APU_GP, APU12_OFF, 15.5, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	dpinviset( "GHx", DPIN_OFF, DIG_HI*0.5, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );
	cbitclose( C17_SDOTOQMS_OR_BUFFER_GP );
	lwait( T_RELAY_CLOSE );
	if( (product == A491071_5 || product == A491071_3 || product == A491071) && location == PROBETEST && probe_pass != PREBAKE )
	{
		apu12set( RESETN_APU_GP, APU12_FV, DIG_HI, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
		lwait( 5 MS );
		Test_Mode_Key();
	}

	if( (location == PROBETEST ) 
		|| (location == PACKAGETEST && temperature==HOT && limits==FT_LIMITS ) 
		|| (location == PACKAGETEST && temperature==COLD && limits==FT_LIMITS )	
		|| forceTrim )												
	{
		if ( temperature == COLD )
		{
			//Power cycle part to get trim into analog circuits
			apu12set(VREG_APU_GP, APU12_OFF, 15.5, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
			apu12setcapload( VBB_APU_GP, APU12_FV, 0.0, APU12_30V, APU12_100MA, Tramp( VBB_EEPROM, 12, 2.3), APU12_PIN_TO_VI );
			if( product == A491061 )
				apu12set( VIO_APU_GP, APU12_FV, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );

			tmMap.reset();
			dpinforce( "STRn", "1",3.3, 0.0, MS_ALL );			//per GA 11/30/17 hold STRn hi through power-up before test mode, prevent false frame
			lwait( 1 MS );
			
			apu12setcapload( VBB_APU_GP, APU12_FV, VBB_NOM, APU12_30V, APU12_100MA, Tramp( VBB_NOM, 12, 2.3), APU12_PIN_TO_VI );

			if( product == A491061 )
				apu12set( VIO_APU_GP, APU12_FV, VIO_MIN, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );

			apu12setcapload( VREG_APU_GP, APU12_FV, 15.5, APU12_30V, APU12_100MA, 1.5*Tramp( 15.5, 100, 2.3), APU12_PIN_TO_VI );




			//////////////////////////////////////
			// Power-up the DUT
			//////////////////////////////////////
			if( product == A491061 )
				dpinforce( "Enable", "1", DIG_HI, DIG_LO, MS_ALL );
			else
			{
				apu12set( RESETN_APU_GP, APU12_FV, DIG_HI, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
				apu12set( POK_APU_GP, APU12_FV, DIG_HI, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
				dpinforce( "Enable", "1", DIG_HI, DIG_LO, MS_ALL );
			}

			lwait( 1 MS );
			Test_Mode_Key();	// unlock the test mode registers
			lwait( 1 MS );
			Disable_QnA_WD();
			/*lwait( 10 MS );*/

		}
		FOR_EACH_SITE( site )
		{
			part_data[site].EEPROM_revision = 1;

			part_data[site].test_operation_code = 5;								// production shouldn't have another trim pass that writes this code to EEPROM

			if (location == PROBETEST && (probe_pass == POSTBAKE1 || probe_pass == PREBAKE)) 
				part_data[site].test_operation_code = 1;
			else if( location == PROBETEST && probe_pass == POSTBAKE2 )
				part_data[site].test_operation_code = 2;
			else if (location == PACKAGETEST && limits==FT_LIMITS )
			{
				if( (temperature == HOT) || forceTrim )
					part_data[site].test_operation_code = 3;
				else if( temperature == COLD )
					part_data[site].test_operation_code = 4;	
			}

			if( part_data[site].test_insertion_count < 15 )	//don't increment beyond the bitspace in the EEPROM
				part_data[site].test_insertion_count++;	
			
			msLogResult( site, DSIndex,   part_data[site].probe_lot_number );
			msLogResult( site, DSIndex+1, part_data[site].test_operation_code );
			msLogResult( site, DSIndex+2, part_data[site].test_insertion_count );
			msLogResult( site, DSIndex+3, part_data[site].probe_wafer_number );
			msLogResult( site, DSIndex+4, part_data[site].probe_x_loc );
			msLogResult( site, DSIndex+5, part_data[site].probe_y_loc );
		}
		DSIndex += 6;
		SetSubTestNumber( SubTestNmbr[DSIndex] );
		if(fastBin()) return( msSiteStat( MS_ALL ) );
	}
	else
	{
		DSIndex += 6;
		SetSubTestNumber( SubTestNmbr[DSIndex] );
	}

	bool writeAll = true;															// assuming EEPROM is already cleared
	FOR_EACH_SITE( site )
	{
		//MFG Data		
		data[site][0] = part_data[site].EEPROM_revision | part_data[site].probe_x_loc<<6 | part_data[site].probe_y_loc<<14 | part_data[site].test_insertion_count<<22;
		data[site][1] = part_data[site].probe_wafer_number | part_data[site].probe_lot_number<<6 | part_data[site].test_operation_code<<22;
		data[site][2] = part_data[site].EEtest<<7 | part_data[site].CAS_num<<10;
		data[site][3] = 0;	//unused MFG row

		//SPI Register Defaults
		data[site][4] = get_register_default( 0, CUSTOMER_WRITE ) | get_register_default( 1, CUSTOMER_WRITE )<<9 | get_register_default( 7, CUSTOMER_WRITE )<<18;
		data[site][5] = get_register_default( 2, CUSTOMER_WRITE ) | get_register_default( 3, CUSTOMER_WRITE )<<9 | get_register_default( 8, CUSTOMER_WRITE )<<18;
		data[site][6] = get_register_default( 4, CUSTOMER_WRITE ) | get_register_default( 5, CUSTOMER_WRITE )<<9 | get_register_default( 9, CUSTOMER_WRITE )<<18;
		data[site][7] = get_register_default( 6, CUSTOMER_WRITE ) | get_register_default( 13, CUSTOMER_WRITE )<<9 | get_register_default( 10, CUSTOMER_WRITE )<<18;
		data[site][8] = get_register_default( 14, CUSTOMER_WRITE ) | get_register_default( 18, CUSTOMER_WRITE )<<9 | get_register_default( 11, CUSTOMER_WRITE )<<18;
		data[site][9] = get_register_default( 19, CUSTOMER_WRITE ) | get_register_default( 25, CUSTOMER_WRITE )<<9 | get_register_default( 12, CUSTOMER_WRITE )<<18;
		data[site][10] = get_register_default( 26, CUSTOMER_WRITE ) | get_register_default( 27, CUSTOMER_WRITE )<<9;
		data[site][11] = get_register_default( 31, CUSTOMER_WRITE );

		//Trim Registers
		part_data[site].syn_trim = 1;
		data[site][12] = part_data[site].SLEWT_trim;
		data[site][13] = part_data[site].CS3TCT_trim | part_data[site].CS2TCT_trim<<8 | part_data[site].CS1TCT_trim<<16;
		data[site][14] = part_data[site].OSC_trim | part_data[site].VBG_trim<<7 | part_data[site].TSD_trim<<12 | part_data[site].VDS_L_trim<<16 | part_data[site].VDS_H_trim<<20 | part_data[site].syn_trim<<24;
		data[site][15] = 0;	//unused row
	}

	// Added J. Butland 4/12/2020 - Missing SDO comparator reference level
	dpinviset( "GHx", DPIN_LOAD, DIG_HI*0.5, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Reference for SDO Buffer, 500 Ohm R pullup to Voltage source

	dpinperiod( (int)(MASTER_CLOCK_FREQ_50MHZ/(FREQ_5MHZ)) );

	if ((location==PACKAGETEST	&& temperature==HOT && limits==FT_LIMITS) 
		|| location == PROBETEST
		|| ( location == PACKAGETEST && temperature==COLD && limits==FT_LIMITS)	
		|| forceTrim )											
	{
		apu12setcapload( VBB_APU_GP, APU12_FV, VBB_EEPROM, APU12_30V, APU12_100MA, Tramp( VBB_EEPROM, 16, 2.3), APU12_PIN_TO_VI );	//these are trim passes
	
		// Prepare to measure Vpp on the SDO pin
		cbitclose( C48_SDODISC_OR_QMS_GP,
				   C34_QMSDISC_OR_SDO_GP );
		qmsset( SDO_QMS_GP, QMS_5V, QMS_10KHZ );

		DWELL_MARK
		mcuconnect( MCU_CH0, "GROUP%d", SDO_QMS_GP );
		qmsadcmode( SDO_QMS_GP, QMS_ADC16 );
		tmMap.dtmux.b.tmux_sel = NULL;						// no digital signals out SDO
		serial.write( tmMap.dtmux );

		tmMap.ext_test0.frame.fields.content =
			tmMap.ext_test1.frame.fields.content = NULL;	// clear any previous analog signal being MUXed out
		serial.write( tmMap.ext_test0 );
		serial.write( tmMap.ext_test1 );

		tmMap.ext_test1.b.tm_vppfb =						// route the VPP voltage out the test-mux
			tmMap.ext_test1.b.tm_en_atb = true;
		serial.write( tmMap.ext_test1 );
		//serial.run();
		serial.run( (char *)NULL, "queuedIO_" );
		DWELL_UNTIL( T_RELAY_CLOSE );

		////////////////////////////////////////////////////////
		// Write Trim Data
		////////////////////////////////////////////////////////
		int ee_start, ee_stop;
		int row_to_erase;
		if(temperature==COLD && limits==FT_LIMITS)	//Only erase, reprogram EEPROM row 13
		{
			ee_start=0;
			ee_stop=16;
			FOR_EACH_SITE( site )
			{
				ms_eedata0[site].b.ee_data_trim_data7_0 = 0;
				ms_eedata1[site].b.ee_data_trim_data15_8 = 0;
				ms_eedata2[site].b.ee_data_trim_data23_16 = 0;
				ms_eedata3[site].b.ee_data_trim_data31_24 = 0;
			}


			for(i=0; i<3; i++)
			{
				if(i==0)
					row_to_erase=0;
				else if(i==1)
					row_to_erase=1;
				else if(i==2)
					row_to_erase=13;
				else//should not run
					row_to_erase=99;
				
				for(int j=0; j<2; j++)//erase each row twice
				{
					tmMap.eectrl0.b.auto_save = 0;
					serial.write( tmMap.eectrl0 );
					serial.run();
					lwait( 500 );

					tmMap.eeconf0.b.dis_ecc	= 1;		//disable ECC for erase
					tmMap.eeconf0.b.dis_inv = 1;		//disable the inversaion of bit 30 and 31
					tmMap.eectrl0.b.ee_blockmode = 0;	//blockmode single
					tmMap.eectrl0.b.ee_addr_trim_addr = row_to_erase;

					tmMap.eectrl0.b.auto_save = 1;	//erase
					serial.write( ms_eedata0 );
					serial.write( ms_eedata1 );
					serial.write( ms_eedata2 );
					serial.write( ms_eedata3 );
					serial.write( tmMap.eeconf0 );
					serial.write( tmMap.eectrl0 );
					serial.run();
					lwait( 500 );
				}
			}
			//Return blockmode and auto_save to their defaults.
			tmMap.eectrl0.b.ee_blockmode = 0;
			tmMap.eectrl0.b.auto_save = 0;
			serial.write( tmMap.eectrl0 );
			//serial.run();
			serial.run( (char *)NULL, "queuedIO_" );
		}
		else
		{
			ee_start=-1;
			ee_stop=16;
			for(i=0; i<16; i++)
				reprogram_EEPROM_row[i]=true;

		}
		/*lwait( 10 MS );*/
		for(i=ee_start; i<ee_stop; i++ )
		{
			if( i == -1 )
			{
				FOR_EACH_SITE( site )
				{
					ms_eedata0[site].b.ee_data_trim_data7_0 = 0;
					ms_eedata1[site].b.ee_data_trim_data15_8 = 0;
					ms_eedata2[site].b.ee_data_trim_data23_16 = 0;
					ms_eedata3[site].b.ee_data_trim_data31_24 = 0;
				}

				tmMap.eeconf0.b.dis_ecc	= 1;		//disable ECC for erase
				tmMap.eeconf0.b.dis_inv = 1;		//disable the inversaion of bit 30 and 31
				tmMap.eectrl0.b.ee_blockmode = 3;	//blockmode all
			}
			else if(reprogram_EEPROM_row[i])
			{
				FOR_EACH_SITE( site )
				{
					ms_eedata0[site].b.ee_data_trim_data7_0		=  data[site][i] & 0x000000FF;
					ms_eedata1[site].b.ee_data_trim_data15_8	= (data[site][i] & 0x0000FF00)>>8;
					ms_eedata2[site].b.ee_data_trim_data23_16	= (data[site][i] & 0x00FF0000)>>16;
					ms_eedata3[site].b.ee_data_trim_data31_24	= (data[site][i] & 0x03000000)>>24;
				}

				tmMap.eeconf0.b.dis_ecc	= 0;		//enable ECC
				tmMap.eeconf0.b.dis_inv = 0;		//enable the inversaion of bit 30 and 31
				tmMap.eectrl0.b.ee_blockmode = 0;	//blockmode single
				tmMap.eectrl0.b.ee_addr_trim_addr = i;
			}
			if( i==-1 || reprogram_EEPROM_row[i])
			{
			serial.write( ms_eedata0 );
			serial.write( ms_eedata1 );
			serial.write( ms_eedata2 );
			serial.write( ms_eedata3 );
			serial.write( tmMap.eeconf0 );
			serial.write( tmMap.eectrl0 );

			if( i == -1 )
				tmMap.eectrl0.b.auto_save = 1;	//erase
			else
				tmMap.eectrl0.b.auto_save = 2;	//write

			serial.write( tmMap.eectrl0 );

			if( i == 1  )	// Capturing Vpp
			{
				cbitopen( C16_SDOTODPIN_OR_BUFFER_GP );	// Disconnect digital buffer when measuring Vpp.
				lwait( T_RELAY_OPEN );
				//serial.run( VPP_SEQ );
					serial.run( VPP_SEQ, "queuedIO_" );
			}
			else
				//serial.run( );
					serial.run( (char *)NULL, "queuedIO_" );

				lwait( 500 );

			//serial.run( (i == 1)? VPP_SEQ : MCU_NOANALOG );		// only need to capture Vpp once
			lwait( EEPROM_WAIT_IN_MS );

			if( i == 1 )
			{
				cbitclose( C16_SDOTODPIN_OR_BUFFER_GP );	// Re-connect buffer for SPI reads.
				lwait( T_RELAY_CLOSE );
			}

			//Return blockmode and auto_save to their defaults.
			tmMap.eectrl0.b.ee_blockmode = 0;
			tmMap.eectrl0.b.auto_save = 0;
			serial.write( tmMap.eectrl0 );
			//serial.run();
				serial.run( (char *)NULL, "queuedIO_" );
				lwait( 500 );

			if( i == 1 )
			{
				namearray( "Vpp", NAMEARRAY_QMS_DSP, SDO_QMS_GP, 1 );
				dspaverage( "Vpp", 1, 50 );
				groupgetresults( VppMeas, NUM_SITES );

				msScaleDataAll( 12.3, VppMeas, NUM_SITES );
				msLogResultAll( DSIndex, VppMeas, NUM_SITES );
			}
		}
		}
		tmMap.ext_test1.b.tm_vppfb =				// clear our signal from the analog bus
			tmMap.ext_test1.b.tm_en_atb = false;
		serial.write( tmMap.ext_test1 );
		//serial.run();
		serial.run( (char *)NULL, "queuedIO_" );

		DWELL_MARK
		cbitopen( C48_SDODISC_OR_QMS_GP,
				  C17_SDOTOQMS_OR_BUFFER_GP,
				  C34_QMSDISC_OR_SDO_GP );
		qmsadcmode( SDO_QMS_GP, QMS_ADC_OFF );
		mcuconnect( MCU_CH0, "GROUP%d", SDO_QMS_GP );
		qmsset( SDO_QMS_GP, QMS_OFF, QMS_10KHZ );
		DWELL_UNTIL( T_RELAY_OPEN );
	}

	SetSubTestNumber( SubTestNmbr[++DSIndex] );

	////////////////////////////////////////////////////////
	// Read all address
	////////////////////////////////////////////////////////
	tmMap.eeconf0.b.dis_ecc	= 0;		//enable ECC for read	changed from 1 to 0 to fix margin failures 21May2020
	tmMap.eeconf0.b.tm_vread = 3;		//Vread external, which is the HVP DAC
	tmMap.eeconf0.b.ee_hvp_en = 1;		//enable HVP DAC for Margin
	tmMap.eectrl1.b.ee_hvp_code = temperature == COLD ? 6 : 7;	//2.8V

	// prepare to measure HVP DAC voltage
	tmMap.dtmux.b.tmux_sel = NULL;						// no digital signals out SDO
	serial.write( tmMap.dtmux );

	tmMap.ext_test0.frame.fields.content =
		tmMap.ext_test1.frame.fields.content = NULL;	// clear any previous analog signal being MUXed out
	serial.write( tmMap.ext_test0 );
	serial.write( tmMap.ext_test1 );

	tmMap.ext_test1.b.tm_vppfb =						// route the VPP voltage out the test-mux
		tmMap.ext_test1.b.tm_en_atb = true;
	serial.write( tmMap.ext_test1 );

	serial.write( tmMap.eeconf0 );
	serial.write( tmMap.eectrl1 );

	serial.run( (char *)NULL, "queuedIO_" );


	cbitclose( C48_SDODISC_OR_QMS_GP,
			   C34_QMSDISC_OR_SDO_GP );
	DWELL_MARK
	cbitopen( C16_SDOTODPIN_OR_BUFFER_GP );	// Disconnect digital buffer when measuring Vpp.
	qmsset( SDO_QMS_GP, QMS_5V, QMS_10KHZ );
	DWELL_UNTIL( T_RELAY_BOTH );

	qmsmv( SDO_QMS_GP, QMS_PREC, 126, 5 );
	groupgetresults(marginVolts, NUM_SITES);

	msScaleDataAll( 12.3, marginVolts, NUM_SITES );
	msLogResultAll( DSIndex++, marginVolts, NUM_SITES );
	SetSubTestNumber( SubTestNmbr[DSIndex] );


	cbitclose( C16_SDOTODPIN_OR_BUFFER_GP );
	DWELL_MARK
	cbitopen( C48_SDODISC_OR_QMS_GP,
			  C34_QMSDISC_OR_SDO_GP );
	qmsset( SDO_QMS_GP, QMS_OFF, QMS_10KHZ );
	DWELL_UNTIL( T_RELAY_OPEN );

	tmMap.ext_test1.b.tm_vppfb =				// clear our signal from the analog bus
		tmMap.ext_test1.b.tm_en_atb = false;
	serial.write( tmMap.ext_test1 );
	serial.run();
	//lwait( 10 MS );

	eepromQuickRead( DSIndex, true, false );

	for( i=0; i<16; i++ )
	{
		FOR_EACH_SITE( site )
		{
			part_data[site].Register_data_compare[i] = part_data[site].Register_data[i];
		}
	}

	tmMap.eeconf0.b.tm_vread = 1;		//Vread external, which is the HVP DAC
	tmMap.eeconf0.b.ee_hvp_en = 0;		//enable HVP DAC for Margin
	tmMap.eectrl1.b.ee_hvp_code = temperature == COLD ? 1 : 0;	//0.0V

	serial.write( tmMap.eeconf0 );
	serial.write( tmMap.eectrl1 );
	eepromQuickRead( DSIndex, true, false );
	
	for( i=0; i<16; i++ )
	{
		FOR_EACH_SITE(site)
		{						//				Margin High								Margin Low
								// -------------------------------------	---------------------------------
			compare[site][i] = part_data[site].Register_data_compare[i] ^ part_data[site].Register_data[i]; // XOR the two
			msLogResult( site, DSIndex, compare[site][i] );
		}
		DSIndex++;
	}
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	for( i = 0; i < 16; i++ )
	{
		FOR_EACH_SITE(site)
		{					// Programmed Data		Data that was read back
							// ----------------		---------------------------------
			compare[site][i] = data[site][i]	^	(part_data[site].Register_data[i] & 0x3FFFFFF); // XOR the two
			msLogResult( site, DSIndex, compare[site][i] );
		}	
		DSIndex++;
	}
	if(fastBin()) return( msSiteStat( MS_ALL ) );
	
	FOR_EACH_SITE(site)
	{
		part_data[site].SLEWT_trim				=	 part_data[site].Register_data[12]	& 0x0000007F;
		part_data[site].CS1TCT_trim				=	 part_data[site].Register_data[13]	& 0x000000FF;
		part_data[site].CS2TCT_trim				=	(part_data[site].Register_data[13]	& 0x0000FF00) >>  8;
		part_data[site].CS3TCT_trim				=	(part_data[site].Register_data[13]	& 0x00FF0000) >> 16;
		part_data[site].OSC_trim				=	 part_data[site].Register_data[14]	& 0x0000007F;
		part_data[site].VBG_trim				=	(part_data[site].Register_data[14]	& 0x00000F80) >>  7;
		part_data[site].TSD_trim				=	(part_data[site].Register_data[14]	& 0x0000F000) >> 12;
		part_data[site].VDS_L_trim				=	(part_data[site].Register_data[14]	& 0x000F0000) >> 16;
		part_data[site].VDS_H_trim				=	(part_data[site].Register_data[14]	& 0x00F00000) >> 20;
		part_data[site].syn_trim				=	(part_data[site].Register_data[14]	& 0x01000000) >> 24;
			
		part_data[site].EEPROM_revision			=	 part_data[site].Register_data[0]	& 0x000003F;
		part_data[site].probe_x_loc				=	(part_data[site].Register_data[0]	& 0x0003FC0) >>  6;
		part_data[site].probe_y_loc				=	(part_data[site].Register_data[0]	& 0x03FC000) >> 14;
		part_data[site].test_insertion_count	=	(part_data[site].Register_data[0]	& 0x3C00000) >> 22;

		part_data[site].probe_wafer_number		=	 part_data[site].Register_data[1]	& 0x000003F;
		part_data[site].probe_lot_number		=	(part_data[site].Register_data[1]	& 0x03FFFC0) >>  6;
		part_data[site].test_operation_code		= 	(part_data[site].Register_data[1]	& 0x3C000C0) >> 22;

		part_data[site].CAS_num					=	(part_data[site].Register_data[2]	& 0x0FFFC00) >> 10;

		part_data[site].EEtest					=	(part_data[site].Register_data[2]	& 0x0000380) >> 7;

		if( part_data[site].EEtest == 15 )	//first pass probe or retest of die that failed Bake retention
		{
			part_data[site].previously_passed_read_ones = 0;
			part_data[site].previously_passed_read_zeros = 0;
		}
		else if ( part_data[site].EEtest == 1 )	//die passed 1st pass retention testing already but not second
		{
			part_data[site].previously_passed_read_ones = 1;
			part_data[site].previously_passed_read_zeros = 0;
		}
		else if ( part_data[site].EEtest == 2 )	//second pass retest of die that passed both Bake retentions
		{
			part_data[site].previously_passed_read_ones = 1;
			part_data[site].previously_passed_read_zeros = 1;
		}
	}

	// Restore the DPIN period frequemcy
	dpinperiod( (int)(MASTER_CLOCK_FREQ_50MHZ/(FREQ_10MHZ)) );

	if( (location == PROBETEST && probe_pass != PREBAKE )						// At 2nd pass Probe
	|| (location == PACKAGETEST && temperature == HOT && limits==FT_LIMITS)	// or hot FT
	|| forceTrim )											// or trimming			
	{
		apu12setcapload( VBB_APU_GP, APU12_FV, VBB_NOM, APU12_30V, APU12_100MA, Tramp( VBB_EEPROM, 16, 2.3), APU12_PIN_TO_VI );	//these are trim passes

		//Power cycle part to get trim into analog circuits
		vreg = 14.5;
		apu12set(VREG_APU_GP, APU12_OFF, 0, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );
		apu12setcapload( VBB_APU_GP, APU12_FV, 0.0, APU12_30V, APU12_100MA, Tramp( VBB_EEPROM, 12, 2.3), APU12_PIN_TO_VI );
		if( product == A491061 )
			apu12set( VIO_APU_GP, APU12_FV, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );

		lwait( 1 MS );
	
		apu12setcapload( VBB_APU_GP, APU12_FV, VBB_NOM, APU12_30V, APU12_100MA, Tramp( VBB_NOM, 12, 2.3), APU12_PIN_TO_VI );
		apu12set(VREG_APU_GP, APU12_FV, vreg, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );
		if( product == A491061 )
			apu12set( VIO_APU_GP, APU12_FV, VIO_MIN, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );

		//////////////////////////////////////
		// Power-up the DUT
		//////////////////////////////////////
		if( product == A491061 )
			dpinforce( "Enable", "1", DIG_HI, DIG_LO, MS_ALL );
		else
			apu12set( RESETN_APU_GP, APU12_FV, DIG_HI, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );

		dpinforce( "STRn", "1", DIG_HI, DIG_LO, MS_ALL );
		lwait( 1 MS );
		Test_Mode_Key();	// unlock the test mode registers
		lwait( 1 MS );
	}

	if( temperature == HOT )
		setSPIDefaultSpeed();

	//Joe
	dpinviset( "GHx", DPIN_OFF, DIG_HI*0.5, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL ); //Reference for SDO Buffer, 500 Ohm R pullup to Voltage source
	tmMap.reset();


	return( msSiteStat( MS_ALL ) );													// Return w/status
} // END_ETS_PRGFLOW_FUNC

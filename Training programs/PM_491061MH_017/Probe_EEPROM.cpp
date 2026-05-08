#include	"includes.h"
#define	EEPROM_WAIT_IN_MS	(int)(4000*1.6)

// Test Function: PreBake_Check
ETS_PRGFLOW_FUNC PreBake_Check( int DSIndex, LPCTSTR TestLabel )
{
	SetTestNumber( TestNmbr[DSIndex] );
	SetSubTestNumber( SubTestNmbr[DSIndex] );

	int	site, i;

	unsigned long result;
	unsigned long int	data[NUM_SITES][16], compare[NUM_SITES][16];
	
	testmode6	ms_eedata0[NUM_SITES];
	testmode7	ms_eedata1[NUM_SITES];
	testmode8	ms_eedata2[NUM_SITES];
	testmode9	ms_eedata3[NUM_SITES];

	if( (location == PROBETEST && probe_pass == POSTBAKE2) || location == PACKAGETEST )
		 return( msSiteStat( MS_ALL ) ); // Return w/status

	apu12set(VREG_APU_GP, APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	apu12setcapload( VBB_APU_GP, APU12_FV, 0.0, APU12_30V, APU12_100MA, Tramp( VBB_EEPROM, 12, 2.3), APU12_PIN_TO_VI );
	if( product == A491061 )
		apu12set( VIO_APU_GP, APU12_FV, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );

	tmMap.reset();
	cbitclose( C16_SDOTODPIN_OR_BUFFER_GP );
	dpinforce( "STRn", "1",3.3, 0.0, MS_ALL );			//per GA 11/30/17 hold STRn hi through power-up before test mode, prevent false frame
	lwait( 3 MS );
	
	apu12setcapload( VBB_APU_GP, APU12_FV, VBB_NOM, APU12_30V, APU12_100MA, Tramp( VBB_NOM, 12, 2.3), APU12_PIN_TO_VI );
	apu12set(VREG_APU_GP, APU12_FV, VREG_NOM, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	if( product == A491061 )
		apu12set( VIO_APU_GP, APU12_FV, VIO_MIN, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );


	//////////////////////////////////////
	// Power-up the DUT
	//////////////////////////////////////
	if( product == A491061 )
		dpinforce( "Enable", "1", DIG_HI, DIG_LO, MS_ALL );
	else
	{
		apu12set( RESETN_APU_GP, APU12_FV, DIG_HI, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	}

	lwait( 1 MS );
	Test_Mode_Key();	// unlock the test mode registers
	lwait( 1 MS );

	apu12setcapload( VBB_APU_GP, APU12_FV, VBB_EEPROM, APU12_30V, APU12_100MA, Tramp( VBB_EEPROM, 16, 2.3), APU12_PIN_TO_VI );	//these are trim passes
	
	if( probe_pass == PREBAKE )
	{
		tmMap.eedata0.b.ee_data_trim_data7_0 = 0xFF;
		tmMap.eedata1.b.ee_data_trim_data15_8 = 0xFF;
		tmMap.eedata2.b.ee_data_trim_data23_16 = 0xFF;
		tmMap.eedata3.b.ee_data_trim_data31_24 = 0xFF;
		
		tmMap.eeconf0.b.dis_ecc	= 1;		//disable ECC for erase
		tmMap.eeconf0.b.dis_inv = 1;		//disable the inversaion of bit 30 and 31
		tmMap.eectrl0.b.ee_blockmode = 3;	//blockmode all
		tmMap.eectrl0.b.auto_save = 2;		//program all rows
	}
	else // POSTBAKE1
	{
		tmMap.eedata0.b.ee_data_trim_data7_0 = 0;
		tmMap.eedata1.b.ee_data_trim_data15_8 = 0;
		tmMap.eedata2.b.ee_data_trim_data23_16 = 0;
		tmMap.eedata3.b.ee_data_trim_data31_24 = 0;
		
		tmMap.eeconf0.b.dis_ecc	= 1;		//disable ECC for erase
		tmMap.eeconf0.b.dis_inv = 1;		//disable the inversaion of bit 30 and 31
		tmMap.eectrl0.b.ee_blockmode = 3;	//blockmode all
		tmMap.eectrl0.b.auto_save = 1;		//erase all rows
	}

	serial.write( tmMap.eedata0 );
	serial.write( tmMap.eedata1 );
	serial.write( tmMap.eedata2 );
	serial.write( tmMap.eedata3 );
	serial.write( tmMap.eeconf0 );
	serial.write( tmMap.eectrl0 );

	
	serial.write( tmMap.eectrl0 );

	serial.run();
	lwait( EEPROM_WAIT_IN_MS );

	tmMap.eectrl0.b.ee_blockmode = 0;
	tmMap.eectrl0.b.auto_save = 0;
	serial.write( tmMap.eectrl0 );
	serial.run();


	if( probe_pass == PREBAKE )
	{
		Read_All_EEPROM( DSIndex, false );

		FOR_EACH_SITE( site )
		{
			result = Check_Data( 11, 11, site );	//Check 1s
			msLogResult( site, DSIndex, result );
		}
		DSIndex++;
		if(fastBin()) return( msSiteStat( MS_ALL ) );
	}
	else
		SetSubTestNumber(SubTestNmbr[++DSIndex]);

	if( probe_pass == POSTBAKE1 )
	{
		FOR_EACH_SITE( site )
		{
			//MFG Data
			data[site][0] = 0x0;
			data[site][1] = 0x0 | part_data[site].test_operation_code<<22;
			data[site][2] = 0x0 | part_data[site].EEtest<<7;
			data[site][3] = 0x0;

			//SPI Register Defaults
			data[site][4] = 0x0;
			data[site][5] = 0x0;
			data[site][6] = 0x0;
			data[site][7] = 0x0;
			data[site][8] = 0x0;
			data[site][9] = 0x0;
			data[site][10] = 0x0;
			data[site][11] = 0x0;

			//Trim Registers
			data[site][12] = 0x0;
			data[site][13] = 0x0;
			data[site][14] = 0x0;
			data[site][15] = 0x0;
		}

		////////////////////////////////////////////////////////
		// Write Trim Data
		////////////////////////////////////////////////////////
		for(i=1; i<3; i++ ) //only need to write rows 1 and 2
		{
			FOR_EACH_SITE( site )
			{
				ms_eedata0[site].b.ee_data_trim_data7_0		=  data[site][i] & 0x000000FF;
				ms_eedata1[site].b.ee_data_trim_data15_8	= (data[site][i] & 0x0000FF00)>>8;
				ms_eedata2[site].b.ee_data_trim_data23_16	= (data[site][i] & 0x00FF0000)>>16;
				ms_eedata3[site].b.ee_data_trim_data31_24	= (data[site][i] & 0x03000000)>>24;
			}

			tmMap.eeconf0.b.dis_ecc	= 1;		//disable ECC
			tmMap.eeconf0.b.dis_inv = 1;		//disable the inversaion of bit 30 and 31
			tmMap.eectrl0.b.ee_blockmode = 0;	//blockmode single
			tmMap.eectrl0.b.ee_addr_trim_addr = i;
			serial.write( ms_eedata0 );
			serial.write( ms_eedata1 );
			serial.write( ms_eedata2 );
			serial.write( ms_eedata3 );
			serial.write( tmMap.eeconf0 );
			serial.write( tmMap.eectrl0 );

			tmMap.eectrl0.b.auto_save = 2;	//write

			serial.write( tmMap.eectrl0 );

			serial.run();
			lwait( EEPROM_WAIT_IN_MS );

			tmMap.eectrl0.b.ee_blockmode = 0;
			tmMap.eectrl0.b.auto_save = 0;
			serial.write( tmMap.eectrl0 );
			serial.run();
		}

		Read_All_EEPROM( DSIndex, false );

		for(i = 0; i < 16 ; i++)
			FOR_EACH_SITE( site )
			{
								// Programmed Data		Data that was read back
								// ----------------		---------------------------------
				compare[site][i] = data[site][i]	^	part_data[site].Register_data[i]; // XOR the two
				msLogResult( site, DSIndex+i, compare[site][i] );
			}
		DSIndex+=16;
		if(fastBin()) return( msSiteStat( MS_ALL ) );
	}

	apu12setcapload( VBB_APU_GP, APU12_FV, VBB_NOM, APU12_30V, APU12_100MA, Tramp( VBB_EEPROM, 16, 2.3), APU12_PIN_TO_VI );	//these are trim passes

    return( msSiteStat( MS_ALL ) ); // Return w/status
} // END_ETS_PRGFLOW_FUNC

#include	"includes.h"
// Test Function: EE_Program
ETS_PRGFLOW_FUNC EE_Program( int DSIndex, LPCTSTR TestLabel )
{
	mark(0);

    //////////////////////////////////////
    // Update test numbering information
    SetTestNumber( TestNmbr[DSIndex] );
    SetSubTestNumber( SubTestNmbr[DSIndex] );

	
	////if (location == PROBETEST)
	////	return( msSiteStat( MS_ALL ) ); // Return w/status

	if (limits == FT_LIMITS && temperature == ROOM)		//ZB Reduced Room Pass
		return( msSiteStat( MS_ALL ) ); // Return w/status

 /////////////////////////////////////////////////////////



////////////////////////////////////////////////////////////


	int					site, i;
	unsigned long int	datalog;

	int  margin_low[NUM_SITES][EEPROM_REGs],
		 margin_high[NUM_SITES][EEPROM_REGs];

	//RESULTS_STR	start[NUM_SITES], stop[NUM_SITES], CP_pulse_peak[NUM_SITES];

	LPCTSTR	LotNumber_lpctstr, 
			SubLotNumber_lpctstr;
	char	Fab[] = "~", 
			Test[] = "~", 
			split1[] = "~", 
			split2[] = "~", 
			w_check[] = "~",
			ft_mode[] = "~",
			ft_temp[] = "~",
			hyphen1[] = "~",
			hyphen2[] = "~",
			TempC[] = "~";

	char	*Fab_ptr = Fab, 
			*Test_ptr = Test, 
			*split1_ptr = split1, 
			*split2_ptr = split2, 
			*w_check_ptr = w_check,
			*ft_mode_ptr = ft_mode,
			*ft_temp_ptr = ft_temp,
			*hyphen1_ptr = hyphen1,
			*hyphen2_ptr = hyphen2,
			*TempC_ptr = TempC;


	unsigned long int	LotNumber, wafer;
	int		w_check_int, format_error, *x, *y, format_check;

	mbits.set(	VBB1_APU_c,
				//TEST_PIN7_APU_c,
				//FF1_APU_c,
				FF1_QMS_c,
				PWM_DCHAN_c,
				FG_DCHAN_c,
				PULLUP_APU_c,
				
				VCP_SPU_c,
				_SPUB_GND_c,		//dis spu low side from ground
				VBB2_SPU_LO_c	//reference spu to vbb);
			);

	cbitclose(	FG_TO_PULLUP,
				VBB_TO_CAP);
	lwait ( 2 MSEC );
	
	apu12setcapload( GP_VBB_APU, APU12_FV, VBB_NOM+3, APU12_30V, APU12_100MA, 4, APU12_PIN_TO_VI );		 
	FOR_EACH_SITE ( site )
		sp100set ( SPU_B_map[site], SP_FV, Vcp_forced_Vbb12[site], SP_30V, SP_10MA );

	qmsset( GP_QMS, QMS_5V, QMS_10KHZ );
	apu12set (GP_PU_APU, APU12_FV, 3.3, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	lwait(4 MS );	//wait for LOGIC to load data from EEPROM to avoid conflicts.   was 35


	if (location == PROBETEST && probepass == PREBAKE) 
	{

		FOR_EACH_SITE( site )
			payload[site] = TEST_CNTRL_UNLOCK_CODE;
		serial_write( TEST_CNTRL_UNLOCK, payload, 2 );

		FOR_EACH_SITE( site )
		{
			payload[site] = TESTMODE_ENABLE ;
		}
		serial_write( TEST_CNTRL_1, payload, 2 );


		FOR_EACH_SITE( site )
			payload[site] = MUXA_EECP | MUXA_ENABLE;
		serial_write( TEST_MUX, payload, 2 );

		FOR_EACH_SITE( site )
			payload[site] = 0x0C00;		//for AB DSC, to disable open drains
		serial_write( 0xA9, payload, 2 );

		FOR_EACH_SITE( site )
			payload[site] = UNLOCK_TRIM_WRITE;
		serial_write( TRIM_UNLOCK, payload, 2 );

		FOR_EACH_SITE( site )
		{
			payload[site] = ECC_DISABLE | THREE_BYTE;// | NOCLEAR_EE_CNTL_ONSTARTBIT;
		}
		serial_write( I2C_CNTRL, payload, 2 );

		FOR_EACH_SITE( site )
		{
			payload[site] = EE_TM_VREAD_High; 
		}
		serial_write( EE_ADD_MODE, payload, 3 );

		//AVC-11: Write all 0s then 1s for retention conditioning
		EE_Block_Erase( EE_BLOCK_ALL, 3);

		FOR_EACH_SITE( site )		
			payload[site] = 0xFFFFFF;

		EE_Block_Program( EE_BLOCK_ALL, payload, 3 );		//program twice to be safe
		EE_Block_Program( EE_BLOCK_ALL, payload, 3 );

		//read all addresses with margin high and ensure correct values
		read_serial_all( READ_16 );

		DSIndex+=103;
		SetSubTestNumber(SubTestNmbr[DSIndex]);	

		for( i=0; i<EEPROM_REGs; i++ )
		{
			FOR_EACH_SITE(site)
			{
				datalog = eeprom_data[site].Register_data[i] - 0x3FFFFF;
				msLogResult(site, DSIndex+i, datalog );
			}
		}
		DSIndex+=EEPROM_REGs;
		SetSubTestNumber(SubTestNmbr[DSIndex]);	

	}
	else if (location == PROBETEST && probepass == POSTBAKE) 
	{

		//read_probe_info( DSIndex );

		DSIndex+=71;
		SetSubTestNumber(SubTestNmbr[DSIndex]);


		if(online)
		//if(0)
		{
			LotNumber_lpctstr = GetTestMainVariable( LOT_NUMBER );
			SubLotNumber_lpctstr = GetTestMainVariable( SUBLOT_NUMBER );
			format_error = sscanf( LotNumber_lpctstr, "%d %c %c %c %c", &LotNumber, Fab_ptr, Test_ptr, split1_ptr, split2_ptr );
			format_check = format_error - 5;

			format_error = sscanf( SubLotNumber_lpctstr, "%c %d", w_check_ptr, &wafer );
			if( format_error == 2 )
			{
				w_check_int = lot_letters_to_int( w_check );	//this should always be "W"/87 in probe
			}
			else
			{
				w_check_int = 126;
				wafer = 126;
			}
			
			x = drv.get_X_coordinate_array();
			y = drv.get_Y_coordinate_array();

			FOR_EACH_SITE( site )
			{
				eeprom_data[site].probe_lot= LotNumber % 100000;	//truncate the first two digits (year code)
				eeprom_data[site].wafer_number = wafer;
				
				if(x[site]>=0 && x[site]>=0 && x[site]<256 && x[site]<256)
				{
					eeprom_data[site].X_loc_EE = x[site];
					eeprom_data[site].Y_loc_EE = y[site];
				}
				else
				{
					eeprom_data[site].X_loc_EE = 0;
					eeprom_data[site].Y_loc_EE = 0;
				}
			
				eeprom_data[site].test_inserts = 1;
				eeprom_data[site].eeprom_rev = 4;
				//EE_data[site].probe_w_check = w_check_int;
			}
		}
		else
		{
			FOR_EACH_SITE( site )
			{
				eeprom_data[site].probe_lot = 0;
				eeprom_data[site].wafer_number = 0;
				eeprom_data[site].X_loc_EE = 0;
				eeprom_data[site].Y_loc_EE = 0;
				eeprom_data[site].test_inserts = 1;
				eeprom_data[site].eeprom_rev = 4;
			}
		}

		FOR_EACH_SITE( site )
			payload[site] = TEST_CNTRL_UNLOCK_CODE;
		serial_write( TEST_CNTRL_UNLOCK, payload, 2 );

		FOR_EACH_SITE( site )
			payload[site] = TESTMODE_ENABLE;	// | ECC_ENABLE;
		serial_write( TEST_CNTRL_1, payload, 2 );

		////FOR_EACH_SITE( site )
		////	payload[site] = ECC_DISABLE; //| THREE_BYTE;// | NOCLEAR_EE_CNTL_ONSTARTBIT;
		////serial_write( I2C_CNTRL, payload, 2 );



		FOR_EACH_SITE( site )
			payload[site] = MUXA_EECP | MUXA_ENABLE;
		serial_write( TEST_MUX, payload, 2 );

		FOR_EACH_SITE( site )
			payload[site] = UNLOCK_TRIM_WRITE;
		serial_write( TRIM_UNLOCK, payload, 2 );

		FOR_EACH_SITE( site )
			payload[site] = ECC_DISABLE | THREE_BYTE;// | NOCLEAR_EE_CNTL_ONSTARTBIT;
		serial_write( I2C_CNTRL, payload, 2 );


		FOR_EACH_SITE( site )
			payload[site] = 0x0C00;		//for AB DSC, to disable open drains
		serial_write( 0xA9, payload, 3 );

		//AVC-21: write "0001" to ptest and "001" to etest indicating passing postbake test
		FOR_EACH_SITE( site )
		{  
			eeprom_data[site].Register_data[0]	= (eeprom_data[site].wafer_number << 6 | eeprom_data[site].eeprom_rev | (eeprom_data[site].test_inserts) << 12);	//15:12 test insertions, 11:6 wafer, 5:0 eeprom_rev		//5931 was (eeprom_data[site].X_loc_EE | eeprom_data[site].Y_loc_EE)	;  //probe data  
			eeprom_data[site].Register_data[1]	= (eeprom_data[site].X_loc_EE | eeprom_data[site].Y_loc_EE);	//15:8 y die loc, 7:0 x die loc
			eeprom_data[site].Register_data[2]	= (eeprom_data[site].probe_lot);//15:0 wafer lot num (3-7th characters)
			//eeprom_data[site].Register_data[3]	= (EE_return_data[site]) & (0x0001 << 12) | (EE_return_data[site]) & (0x001 << 9);	//0x0000;	//(eeprom_data[site].last_op << 12 );	//skipped	//15:12 last operation, 11:9 post-bake P/F	
			eeprom_data[site].Register_data[3]	= (0x001 << 12) | (0x001 << 9);	//0x0000;	//(eeprom_data[site].last_op << 12 );	//skipped	//15:12 last operation, 11:9 post-bake P/F	
		}

		FOR_EACH_SITE( site )
		{
			for( i=0; i<EEPROM_REGs; i++ )
			{
				if(i<4)
					eeprom_data[site].Register_data_compare[i] = eeprom_data[site].Register_data[i];
				else
					eeprom_data[site].Register_data_compare[i] = 0;	//0x3FFFFF;
			}
		}

		//clear EEPROM
		//AVC-4 : Erase the entire eeprom.
		EE_Block_Erase( EE_BLOCK_ALL, 3, CP_SEQ);
		EE_Block_Erase( EE_BLOCK_ALL, 3, CP_SEQ);


		FOR_EACH_SITE( site )
			payload[site] = 0;
		serial_write( EE_ADD_MODE, payload, 3 );


		for( i=0; i<4; i++ )			
		{
			FOR_EACH_SITE( site )
				payload[site] = eeprom_data[site].Register_data_compare[i];
			EE_Program( i, payload, 3, DSS_SEQ );
			EE_Program( i, payload, 3, DSS_SEQ );
		};

		FOR_EACH_SITE( site )				// Lock trim writes
			payload[site] = 0x00;
		serial_write( TRIM_UNLOCK, payload, 3 );

		FOR_EACH_SITE( site )
			payload[site] = ECC_DISABLE | THREE_BYTE;
		serial_write( I2C_CNTRL, payload, 3 );

		//AVC-22: margin all registers
		for (int margining = 0; margining <3; margining++)
		{

			switch (margining)
			{
				case 0:
					FOR_EACH_SITE( site )					//////////////////////////////////////////
						payload[site] = EE_TM_VREAD_Nom;	//AVC-41 Read addresses with no margining
				break;										//////////////////////////////////////////				
				case 1:
					FOR_EACH_SITE( site )					///////////////////////////////////////////		
						payload[site] = EE_TM_VREAD_Low;	//AVC-43 Read addresses with low margining
				break;										///////////////////////////////////////////
				case 2:
					FOR_EACH_SITE( site )					////////////////////////////////////////////
						payload[site] = EE_TM_VREAD_High;	//AVC-42 Read addresses with high margining 
				break;										////////////////////////////////////////////
			}
			serial_write( EE_ADD_MODE, payload, 3 );

			lwait( 2 MSEC );

			read_serial_all( READ_16 );

			FOR_EACH_SITE(site)
			{
				for( i=0; i<EEPROM_REGs; i++ )
				{	
					datalog = eeprom_data[site].Register_data_compare[i] - eeprom_data[site].Register_data[i];

					if (margining == 1)
						margin_low[site][i] = datalog;
					if (margining == 2)
						margin_high[site][i] = datalog;
					msLogResult(site, DSIndex+i, datalog );
				}
			}
			DSIndex+=EEPROM_REGs;
			SetSubTestNumber(SubTestNmbr[DSIndex]);
			if fastBin()	return( msSiteStat( MS_ALL ) );
		}
	

		////////////////////////////////////////////
		//AVC-44 Datalog the difference: Hi minus Lo
		////////////////////////////////////////////
		for( i=0; i<EEPROM_REGs; i++ )
		{
			FOR_EACH_SITE(site)
			{
				datalog = margin_low[site][i] - margin_high[site][i];
				msLogResult(site, DSIndex+i, datalog );	//15.267	EE_CHECK_Margin_Delta_Reg_0

			}
		}
		DSIndex+=EEPROM_REGs;
		SetSubTestNumber(SubTestNmbr[DSIndex]);
		if fastBin()	return( msSiteStat( MS_ALL ) );

	}
	else if( GetUserSwitch( GP1 ))		//if trim is enabled
	{
		//DSIndex+=37;
		//SetSubTestNumber(SubTestNmbr[DSIndex]);	
		
		set_programming();

		FOR_EACH_SITE( site )
			payload[site] = TEST_CNTRL_UNLOCK_CODE;
		serial_write( TEST_CNTRL_UNLOCK, payload, 2 );


		FOR_EACH_SITE( site )
			payload[site] = TESTMODE_ENABLE;	// | ECC_ENABLE;
		serial_write( TEST_CNTRL_1, payload, 2 );
		

		FOR_EACH_SITE( site )
			payload[site] = MUXA_EECP | MUXA_ENABLE;
		serial_write( TEST_MUX, payload, 2 );


		FOR_EACH_SITE( site )
			payload[site] = UNLOCK_TRIM_WRITE;
		serial_write( TRIM_UNLOCK, payload, 2 );

		FOR_EACH_SITE( site )
			payload[site] = 0x0C00;		//for AB DSC, to disable open drains
		serial_write( 0xA9, payload, 2 );

		for( i=0; i<EEPROM_REGs; i++ )	
		{
			FOR_EACH_SITE( site )
			{
				payload[site] = eeprom_data[site].Register_data[i];
			}
			EE_Program( i, payload, 2, DSS_SEQ );
			EE_Program( i, payload, 2, DSS_SEQ );		//program 2x to fix margining issue
		}

		FOR_EACH_SITE( site )
			payload[site] = TEST_CNTRL_UNLOCK_CODE;
		serial_write( TEST_CNTRL_UNLOCK, payload, 2 );

		FOR_EACH_SITE( site )
			payload[site] = TESTMODE_ENABLE; 
		serial_write( TEST_CNTRL_1, payload, 2 );

		FOR_EACH_SITE( site )
			payload[site] = ECC_DISABLE | THREE_BYTE;//THREE_BYTE;// | NOCLEAR_EE_CNTL_ONSTARTBIT;
		serial_write( I2C_CNTRL, payload, 2 );

		//resend unlock trim write, size set to 3
		FOR_EACH_SITE( site )
			payload[site] = UNLOCK_TRIM_WRITE;
		serial_write( TRIM_UNLOCK, payload, 3 );

		FOR_EACH_SITE( site )
		{
			for( i=0; i<EEPROM_REGs; i++ )
			{
				eeprom_data[site].Register_data[i] = add_ham( eeprom_data[site].Register_data[i] & 0x00FFFF ); //do not get ECC
				eeprom_data[site].Register_data_compare[i] = eeprom_data[site].Register_data[i];
			}
		}

		read_serial_all( READ_16 );

		//Log read back data...
		FOR_EACH_SITE(site)
		{
			for( i=0; i<EEPROM_REGs; i++ )
			{	
				datalog = eeprom_data[site].Register_data[i];
				msLogResult(site, DSIndex+i, datalog );
			}
		}
		DSIndex+=EEPROM_REGs;
		if fastBin()	return( msSiteStat( MS_ALL ) );

		//Log read back data's delta from expected
		FOR_EACH_SITE(site)
		{
			for( i=0; i<EEPROM_REGs; i++ )
			{	
				datalog = eeprom_data[site].Register_data_compare[i] - eeprom_data[site].Register_data[i];
				msLogResult(site, DSIndex+i, datalog );
			}
		}
		DSIndex+=EEPROM_REGs;
		if fastBin()	return( msSiteStat( MS_ALL ) );


		// try power cycle
		apu12setcapload( GP_VBB_APU, APU12_FV, 1.0, APU12_30V, APU12_100MA, 4, APU12_PIN_TO_VI );		
		lwait(8 MSEC);
		apu12setcapload( GP_VBB_APU, APU12_FV, VBB_NOM, APU12_30V, APU12_100MA, 4, APU12_PIN_TO_VI );		
		lwait(2 MSEC);

		read_die_info( DSIndex );

		if(fastBin()) return( msSiteStat( MS_ALL ) );

		// try power cycle
		apu12setcapload( GP_VBB_APU, APU12_FV, 1.0, APU12_30V, APU12_100MA, 4, APU12_PIN_TO_VI );		
		lwait(20 MSEC);				//do not reduce this delay, required to reset part
		apu12setcapload( GP_VBB_APU, APU12_FV, VBB_NOM, APU12_30V, APU12_100MA, 4, APU12_PIN_TO_VI );		
		lwait(4 MSEC);

		FOR_EACH_SITE( site )
			payload[site] = TEST_CNTRL_UNLOCK_CODE;
		serial_write( TEST_CNTRL_UNLOCK, payload, 2 );


		FOR_EACH_SITE( site )
			payload[site] = TESTMODE_ENABLE;	// | ECC_ENABLE;
		serial_write( TEST_CNTRL_1, payload, 2 );

		FOR_EACH_SITE( site )
			payload[site] = ECC_DISABLE | THREE_BYTE;// | NOCLEAR_EE_CNTL_ONSTARTBIT;
		serial_write( I2C_CNTRL, payload, 2 );

		FOR_EACH_SITE( site )
			payload[site] = 0x0C00;		//for AB DSC, to disable open drains
		serial_write( 0xA9, payload, 3 );


		////FOR_EACH_SITE( site )
		////	payload[site] = TEST_CNTRL_UNLOCK_CODE;
		////serial_write( TEST_CNTRL_UNLOCK, payload, 2 );

		////FOR_EACH_SITE( site )
		////	payload[site] = LOAD_LOGIC_FROM_EEPROM ;
		////serial_write( I2C_CNTRL, payload, 2 );

		////FOR_EACH_SITE( site )
		////	payload[site] = ECC_DISABLE | THREE_BYTE;// | NOCLEAR_EE_CNTL_ONSTARTBIT;
		////serial_write( I2C_CNTRL, payload, 2 );

		//////reload running parameters from EEPROM
		DSIndex+=7;
		SetSubTestNumber(SubTestNmbr[DSIndex]);

		for( i=7; i<EEPROM_REGs; i++ )				
		{

			lwait( 1 MS );
			Read_Serial( i+64, 3 );	//shadow register? Not for 0-7

			FOR_EACH_SITE(site)
			{
				datalog = EE_return_data[site] - (eeprom_data[site].Register_data[i] & 0xFFFF);	//this does not have the HAM data
				msLogResult(site, DSIndex, datalog );
			}
			DSIndex++;
			if fastBin()	return( msSiteStat( MS_ALL ) );
		}

		////DSIndex+=7;
		////SetSubTestNumber(SubTestNmbr[DSIndex]);

		FOR_EACH_SITE( site )				// Lock trim writes
			payload[site] = 0x00;
		serial_write( TRIM_UNLOCK, payload, 3 );

		FOR_EACH_SITE( site )
			payload[site] = ECC_DISABLE | THREE_BYTE;
		serial_write( I2C_CNTRL, payload, 3 );


		//AVC-22: margin all registers
		for (int margining = 0; margining <3; margining++)
		{

			switch (margining)
			{
				case 0:
					FOR_EACH_SITE( site )					//////////////////////////////////////////
						payload[site] = EE_TM_VREAD_Nom;	//AVC-41 Read addresses with no margining
				break;										//////////////////////////////////////////				
				case 1:
					FOR_EACH_SITE( site )					///////////////////////////////////////////		
						payload[site] = EE_TM_VREAD_Low;	//AVC-43 Read addresses with low margining
				break;										///////////////////////////////////////////
				case 2:
					FOR_EACH_SITE( site )					////////////////////////////////////////////
						payload[site] = EE_TM_VREAD_High;	//AVC-42 Read addresses with high margining 
				break;										////////////////////////////////////////////
			}
			serial_write( EE_ADD_MODE, payload, 3 );

			lwait( 2 MSEC );

			read_serial_all( READ_16 );

			FOR_EACH_SITE(site)
			{
				for( i=0; i<EEPROM_REGs; i++ )
				{	
					datalog = eeprom_data[site].Register_data_compare[i] - eeprom_data[site].Register_data[i];

					if (margining == 1)
						margin_low[site][i] = datalog;
					if (margining == 2)
						margin_high[site][i] = datalog;
					msLogResult(site, DSIndex+i, datalog );
				}
			}
			DSIndex+=EEPROM_REGs;
			SetSubTestNumber(SubTestNmbr[DSIndex]);
			if fastBin()	return( msSiteStat( MS_ALL ) );
		}
	
		////////////////////////////////////////////
		//AVC-44 Datalog the difference: Hi minus Lo
		////////////////////////////////////////////
		for( i=0; i<EEPROM_REGs; i++ )
		{
			FOR_EACH_SITE(site)
			{
				datalog = margin_low[site][i] - margin_high[site][i];
				msLogResult(site, DSIndex+i, datalog );	//15.267	EE_CHECK_Margin_Delta_Reg_0

			}
		}
		DSIndex+=EEPROM_REGs;
		SetSubTestNumber(SubTestNmbr[DSIndex]);
		if fastBin()	return( msSiteStat( MS_ALL ) );


		Read_Serial( ECC_ERROR_STATUS, 3 );

		FOR_EACH_SITE(site)             // C00 is single or multibit error
        {
			if	((EE_return_data[site] & 0x0400)>>9 == 0 )   // from EEPROM access3.doc
					datalog = 0;   
			//else if
			//	(((EE_return_data[site] & 0x0400)>>9 != 0 ) && (EE_return_data[site] & 0x0007) > 14 )// addresses only 0 to 31
			//		datalog = 0;        
			else
					datalog = (EE_return_data[site]& 0x0007);    // address with error

			msLogResult(site, DSIndex, datalog );
         }
        DSIndex++;
		SetSubTestNumber(SubTestNmbr[DSIndex]);
		if fastBin() return( msSiteStat( MS_ALL ) );
	}
	else
	{
		DSIndex+=71;								
		SetSubTestNumber(SubTestNmbr[DSIndex]);
	}

	//**************************** CI ***************************************
	if(     ( location == PACKAGETEST   &&  limits == CI_LIMITS  && temperature >= ROOM  && !GetUserSwitch( GP4 )))
	{	
		//apu12setcapload( GP_NFLT_APU, APU_FV, 4.3, APU_10V, APU_10MA, 2, PIN_TO_VI );

		for (int margining = 0; margining <3; margining++)
		{
			set_programming();			

			FOR_EACH_SITE( site )
			{
				for( i=0; i<EEPROM_REGs; i++ )
				{
					eeprom_data[site].Register_data[i] = add_ham( eeprom_data[site].Register_data[i] );
					eeprom_data[site].Register_data_compare[i] = eeprom_data[site].Register_data[i];
				}
			}
		

			FOR_EACH_SITE( site )
				payload[site] = TESTMODE_ENABLE;
			serial_write( TEST_CNTRL_1, payload, 2 );

			FOR_EACH_SITE( site )
			{
				payload[site] = ECC_DISABLE | THREE_BYTE;// | NOCLEAR_EE_CNTL_ONSTARTBIT;
			}
			serial_write( I2C_CNTRL, payload, 2 );

			FOR_EACH_SITE( site )
				payload[site] = 0x0C00;		//for AB DSC, to disable open drains
			serial_write( 0xA9, payload, 3 );

			switch (margining)
			{
				case 0:
					FOR_EACH_SITE( site )					//////////////////////////////////////////
						payload[site] = EE_TM_VREAD_Nom;	//AVC-41 Read addresses with no margining
				break;										//////////////////////////////////////////				
				case 1:
					FOR_EACH_SITE( site )					///////////////////////////////////////////		
						payload[site] = EE_TM_VREAD_Low;	//AVC-43 Read addresses with low margining
				break;										///////////////////////////////////////////
				case 2:
					FOR_EACH_SITE( site )					////////////////////////////////////////////
						payload[site] = EE_TM_VREAD_EXT;	//AVC-42 Read addresses with high margining 
				break;										////////////////////////////////////////////
			}
			serial_write( EE_ADD_MODE, payload, 3 );

			lwait( 2 MSEC );

			read_serial_all( READ_16 );

			FOR_EACH_SITE(site)
			{
				for( i=0; i<EEPROM_REGs; i++ )
				{	
					datalog = eeprom_data[site].Register_data_compare[i] - eeprom_data[site].Register_data[i];
					if (margining == 1)
						margin_low[site][i] = datalog;
					if (margining == 2)
						margin_high[site][i] = datalog;
					msLogResult(site, DSIndex+i, datalog );
				}
			}
			DSIndex+=EEPROM_REGs;
			SetSubTestNumber(SubTestNmbr[DSIndex]);
			if fastBin()	return( msSiteStat( MS_ALL ) );
		}
	

		////////////////////////////////////////////
		//AVC-44 Datalog the difference: Hi minus Lo
		////////////////////////////////////////////
		for( i=0; i<EEPROM_REGs; i++ )
		{
			FOR_EACH_SITE(site)
			{
				datalog = margin_low[site][i] - margin_high[site][i];
				msLogResult(site, DSIndex+i, datalog );	//15.267	EE_CHECK_Margin_Delta_Reg_0

			}
		}
		DSIndex+=EEPROM_REGs;
		SetSubTestNumber(SubTestNmbr[DSIndex]);
		if fastBin()	return( msSiteStat( MS_ALL ) );

	}//end if CI

	///////////
	// CLEAN UP
	///////////
	FOR_EACH_SITE( site )
		payload[site] = TEST_CNTRL_UNLOCK_CODE;
	serial_write( TEST_CNTRL_UNLOCK, payload, 2 );

	FOR_EACH_SITE( site )														
		payload[site] = TESTMODE_ENABLE ;
	serial_write( TEST_CNTRL_1, payload, 2 );	

	FOR_EACH_SITE( site )								
		payload[site] = 0x0;	//turn off the charge pump to remove CP1 spike
	serial_write( 0xA5, payload, 2 );

	sp100set ( GP_VCP_SPU, SP_OFF, 7, SP_30V, SP_10MA );
	apu12set (GP_PU_APU, APU12_OFF, 3.3, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	apu12setcapload( GP_VBB_APU, APU12_FV, 0.0, APU12_30V, APU12_100MA, 4, APU12_PIN_TO_VI );
	lwait(8 MSEC);	//to remove negative Vbb spike
	//apu12set( GP_TEST_APU , APU12_OFF, 0.0, APU_10V, APU_10MA, PIN_TO_VI );
	apu12setcapload( GP_VBB_APU, APU12_OFF, 0.0, APU12_30V, APU12_100MA, 4, APU12_PIN_TO_VI );
	qmsset( GP_QMS, QMS_OFF, QMS_10KHZ );


	mbits.set(	VBB1_APU_o,
				//TEST_PIN7_APU_o,
				//FF1_APU_o,
				FF1_QMS_o,
				PWM_DCHAN_o,
				FG_DCHAN_o,
				PULLUP_APU_o,
				VCP_SPU_o,
				_SPUB_GND_o,		//dis spu low side from ground
				VBB2_SPU_LO_o	//reference spu to vbb);
			);
	cbitopen(	FG_TO_PULLUP,
				VBB_TO_CAP );
	lwait ( 2 MSEC );
	
	eeprom_program_test_time = ltime(0);

///Containment Activity ///5/29/2024

//if (limits == CI_LIMITS && temperature == COLD_0)		//Skip containment if Room FT
if (limits == CI_LIMITS && temperature == COLD_N40)		//Skip containment if Room FT
	{
		DSIndex+= 64;
		SetSubTestNumber(SubTestNmbr[DSIndex]);
	}
	mbits.set(	VBB1_APU_o,			
				VCP_SPU_o,
				VBB1_SPU_LO_o,
				_SPUA_GND_o,
				_SPUB_GND_o,
				VBB1_SPU_c
				);
	lwait( 2 MSEC );

	qmsset( GP_QMS2, QMS_20V, QMS_400KHZ ); // set QMS for Containment Test FA 6469
	sp100setcapload( GP_VBB_SPU, SP_FVAWG, SPU_OVLO_40V_AWG_Data[0], SP_100V, SP_100MA, 2 );
 	lwait ( 2 MSEC );

/// START CONTAINMENT ////
////////////////////////Containment Test FA 6469////////////////////////////////////////////////////////////////////////////////////////////  
// Out A Containment Test, FA6469
	
     RESULTS_STR	index[NUM_SITES], rising[NUM_SITES], falling[NUM_SITES], hyst[NUM_SITES], results[NUM_SITES],
				no_load_results_minVBB[NUM_SITES], no_load_results_maxVBB[NUM_SITES],
				no_load_results_lowVBB[NUM_SITES], load_results_lowVBB[NUM_SITES],
				load_results_minVBB[NUM_SITES], load_results_maxVBB[NUM_SITES],
				load_reg_minVBB[NUM_SITES], load_reg_maxVBB[NUM_SITES];
				
	
	//int		i, site, OutX_peak[NUM_OUTPUTS][NUM_SITES] ;
     int       	  OutX_peak[NUM_OUTPUTS][NUM_SITES] ;

	int valid_index[NUM_SITES] = {1,1,1,1};	

	double	vbb, OutX_voltage_average[NUM_OUTPUTS][NUM_SITES];


    mbits.set(	OUTA2_QMS_c);
	cbitclose ( OUTA_TO_BUFFER, OUTA_TO_PIN16 );		//connect load to OutA for screen test for FA#6469
	lwait( 10 MSEC );
	qmsmv( GP_QMS2, QMS_PREC, 800, 13.0 ); // check average voltage of the sample period
	groupgetresults( results, NUM_SITES );
	FOR_EACH_SITE( site )		
	{
		OutX_voltage_average[0][site]= 1000*results[site].value;
	}



	//Check pulse peaks
	mclkstart( MCLK_SGL,VBB_UVLO_SEQ);			
	mclkstop();
	namearray(QMS_DATA, NAMEARRAY_QMS_DSP, GP_QMS2, 1 );
	dsppeak(QMS_DATA, 1, 800, PEAK_HI ); // get peak voltage value
	groupgetresults( results, NUM_SITES );
	FOR_EACH_SITE( site )		// Create P/F test by comparing peak voltage with threshold
	{
		
		if (results[site].value > 2)// AR FROM 10
			OutX_peak[0][site] = 1;
		else
			OutX_peak[0][site] = 0;
	}



	mbits.set(	OUTA2_QMS_o);
	cbitopen ( OUTA_TO_BUFFER, OUTA_TO_PIN16 );	
	lwait( 2 MSEC );

// Out B Containment Test, FA6469
	mbits.set(	OUTB2_QMS_c);
	cbitclose ( OUTB_TO_BUFFER, OUTB_TO_PIN23 );		//connect load to OutB for screen test for FA#6469
	lwait( 10 MSEC );
	qmsmv( GP_QMS2, QMS_PREC, 800, 13.0 ); // check average voltage of the sample period
	groupgetresults( results, NUM_SITES );
	FOR_EACH_SITE( site )		
	{
		OutX_voltage_average[1][site]= 1000*results[site].value;
	}



	//Check pulse peaks
	mclkstart( MCLK_SGL,VBB_UVLO_SEQ);			
	mclkstop();
	namearray(QMS_DATA, NAMEARRAY_QMS_DSP, GP_QMS2, 1 );
	dsppeak(QMS_DATA, 1, 800, PEAK_HI ); // get peak voltage value
	groupgetresults( results, NUM_SITES );
	FOR_EACH_SITE( site )	// Create P/F test by comparing peak voltage with threshold	
	{
		
		if (results[site].value > 10)
			OutX_peak[1][site] = 1;
		else
			OutX_peak[1][site] = 0;
	}





	mbits.set(	OUTB2_QMS_o);
	cbitopen ( OUTB_TO_BUFFER, OUTB_TO_PIN23 );		
	lwait( 2 MSEC );

// Out C Containment Test, FA6469
	mbits.set(	OUTC2_QMS_c);
	cbitclose ( OUTC_TO_BUFFER, OUTC_TO_PIN26 );		//connect load to OutC for screen test for FA#6469
	lwait( 10 MSEC );
	qmsmv( GP_QMS2, QMS_PREC, 1000, 13.0 );   // check average voltage of the sample period
	groupgetresults( results, NUM_SITES );
	FOR_EACH_SITE( site )		
	{
		OutX_voltage_average[2][site]= 1000*results[site].value;
	}
	


	//Check pulse peaks
	mclkstart( MCLK_SGL,VBB_UVLO_SEQ);			
	mclkstop();
	namearray(QMS_DATA, NAMEARRAY_QMS_DSP, GP_QMS2, 1 );
	dsppeak(QMS_DATA, 1, 800, PEAK_HI ); // get peak voltage value
	groupgetresults( results, NUM_SITES );
	FOR_EACH_SITE( site )// Create P/F test by comparing peak voltage with threshold			
	{
		
		if (results[site].value > 2)// AR FROM 10
			OutX_peak[2][site] = 1;
		else
			OutX_peak[2][site] = 0;
	}


	mbits.set(	OUTC2_QMS_o);
	cbitopen ( OUTC_TO_BUFFER, OUTC_TO_PIN26 );		
	lwait( 2 MSEC );


	FOR_EACH_SITE( site )
	{
		for ( i = 0; i < NUM_OUTPUTS; i++ )
		{
			msLogResult( site, DSIndex+i,	OutX_voltage_average[i][site]);
		
		}
	}


	if fastBin()	return( msSiteStat( MS_ALL ) );

	DSIndex += NUM_OUTPUTS;
	SetSubTestNumber( SubTestNmbr[DSIndex] );




		FOR_EACH_SITE( site )
	{
		for ( i = 0; i < NUM_OUTPUTS; i++ )
		{
			msLogResult( site, DSIndex+i,	OutX_peak[i][site]);
		
		}
	}

	if fastBin()	return( msSiteStat( MS_ALL ) );

	DSIndex += NUM_OUTPUTS;
	SetSubTestNumber( SubTestNmbr[DSIndex] );

	qmsset( GP_QMS2, QMS_OFF, QMS_400KHZ );
	lwait( 2 MSEC );

    
//Clean up for containment test//

	qmsset( GP_QMS2, QMS_OFF, QMS_400KHZ ); // set QMS for Containment Test FA 6469
	sp100setcapload( GP_VBB_SPU, SP_FV, 0, SP_100V, SP_100MA, 2 );
	sp100setcapload( GP_VBB_SPU, SP_OFF, 0, SP_100V, SP_100MA, 2 );

	mbits.set(	VBB1_SPU_o );

 	lwait ( 2 MSEC );

return( msSiteStat( MS_ALL ) ); // Return w/status

//}
//////////////////////////////////////End of Containment Test, FA 6469///////////////////////////////////////////////////////////////

///////////////////////END ////////////////




} // END_ETS_PRGFLOW_FUNC

unsigned long int add_ham( unsigned long int data )			// Check array numbering
{
	unsigned long int bitwise_array[22], return_data;
	int	i;

	for(i=0; i<16; i++ )
		bitwise_array[i] = (data & (unsigned long int)pow(2.0, i)) >> i;


	bitwise_array[16] = bitwise_array[0] ^ bitwise_array[1] ^ bitwise_array[3] ^ bitwise_array[4] ^ bitwise_array[6] ^ bitwise_array[8] ^ bitwise_array[10] ^ bitwise_array[11] ^ bitwise_array[13] ^ bitwise_array[15];
	
	bitwise_array[17] = bitwise_array[0] ^ bitwise_array[2] ^ bitwise_array[3] ^ bitwise_array[5] ^ bitwise_array[6] ^ bitwise_array[9] ^ bitwise_array[10] ^ bitwise_array[12] ^ bitwise_array[13];

	bitwise_array[18] = bitwise_array[1] ^ bitwise_array[2] ^ bitwise_array[3] ^ bitwise_array[7] ^ bitwise_array[8] ^ bitwise_array[9] ^ bitwise_array[10] ^ bitwise_array[14] ^ bitwise_array[15];

	bitwise_array[19] = bitwise_array[4] ^ bitwise_array[5] ^ bitwise_array[6] ^ bitwise_array[7] ^ bitwise_array[8] ^ bitwise_array[9] ^ bitwise_array[10];

	bitwise_array[20] = bitwise_array[11] ^ bitwise_array[12] ^ bitwise_array[13] ^ bitwise_array[14] ^ bitwise_array[15];

	bitwise_array[21] = 0;

	// need to add array checks for 21 to 23?

	for(i=0; i<21; i++ )		//5941   and 31
		bitwise_array[21] ^= bitwise_array[i];

	return_data = data;

	for(i=16; i<22; i++)
		return_data |= (bitwise_array[i] << i);		// figure above out

	return( return_data );

}

int	lot_letters_to_int( char letter[] )
{
	unsigned int temp;

	if( (int)letter[0] > 64 && (int)letter[0] < 91 )
		temp = (int)letter[0] - 65; //subtract ASCII Code for "A" (65) from the value if its a capital letter
	else if ((int)letter[0] > 96 && (int)letter[0] < 123 )
		temp = (int)letter[0] - 97; //subtract ASCII Code for "a" (97) from the value if its not a capital letter
	else
		temp = 126; //error code

	return( temp );
}


unsigned long int	array_to_int( unsigned long int digital_output[32], int start, int end )
{
	unsigned int temp;
	int bit, idx;

	temp=0;
	//FOR_EACH_SITE(site, NUM_SITES)
	//{
		//serial_EE_readback_data[site]=0; //reset data
		idx=0;
		for (bit = start; bit <= end; bit++)
		{	
			if(digital_output[bit]==1)
				temp = temp + (int)pow(2, (double)idx);
			
			idx++;
		}
	//}

	return( temp );
}

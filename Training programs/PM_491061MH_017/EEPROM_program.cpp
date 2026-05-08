#include	"includes.h"

#define	NO_ENTRY	'~'
#define NUM_EEPROM_ERASE_CYCLES	5
#define	EEPROM_WAIT_IN_MS	(int)(4000*1.6)

int	lot_letter2int( char* letter );

// Test Function: EEPROM_program
ETS_PRGFLOW_FUNC EEPROM_program( int DSIndex, LPCTSTR TestLabel )
{
	SetTestNumber( TestNmbr[DSIndex] );
	SetSubTestNumber( SubTestNmbr[DSIndex] );

	int		i, 
			odd_even, 
			blockmode, 
			site,
			num_fails,   
			w_check_int, 
			format_error, 
			*x, *y,
			loops,
			row,
			even,
			odd,
			register_num[6][3] = {  { 0, 1, 7 },
									{ 2, 3, 8 },
									{ 4, 5, 9 },
									{ 6, 13, 10 },
									{ 14, 18, 11 },
									{ 19, 25, 12 } },
			dsidx;
									
	unsigned int	eraseCount,
					registerPointer,
					result;
	unsigned long int data[NUM_SITES], error[NUM_SITES], eepromData[NUM_SITES][16];
	double	vbb, 
			vreg,
			failed_loop[NUM_SITES];
  
	DPIN_FAILSTR FailData[5];
	
	LPCTSTR	LotNumber_lpctstr, 
			SubLotNumber_lpctstr;
	char	Fab[]	  = { NO_ENTRY, NULL }, *Fab_ptr	  = Fab, 
			Test[]	  = { NO_ENTRY, NULL }, *Test_ptr	  = Test, 
			split1[]  = { NO_ENTRY, NULL }, *split1_ptr  = split1, 
			split2[]  = { NO_ENTRY, NULL }, *split2_ptr  = split2, 
			w_check[] = { NO_ENTRY, NULL }, *w_check_ptr = w_check,
			ft_mode[] = { NO_ENTRY, NULL }, *ft_mode_ptr = ft_mode,
			ft_temp[] = { NO_ENTRY, NULL }, *ft_temp_ptr = ft_temp;

	unsigned long int LotNumber, Fab_int, Test_int, split1_int, split2_int, wafer;
	unsigned long int data_test[NUM_SITES][8], mask_production_data = 0x3FFFFF;
	testmode6	ms_eedata0[NUM_SITES];
	testmode7	ms_eedata1[NUM_SITES];
	testmode8	ms_eedata2[NUM_SITES];
	testmode9	ms_eedata3[NUM_SITES];

	LotNumber_lpctstr = GetTestMainVariable( LOT_NUMBER );
	SubLotNumber_lpctstr = GetTestMainVariable( SUBLOT_NUMBER );

	//if( temperature == HOT )
	//	setSPIHalfSpeed();

	// This
	dpinperiod( (int)(MASTER_CLOCK_FREQ_50MHZ/(FREQ_5MHZ)) );

	dpinviset( "GHx", DPIN_LOAD, DIG_HI*0.5, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Reference for SDO Buffer, 500 Ohm R pullup to Voltage source

	if( product == A491071_5 || product == A491071_3 || product == A491071 )
	{
		apu12set( RESETN_APU_GP, APU12_FV, DIG_HI, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
		lwait( 5 MS );
		Test_Mode_Key();
	}



	if( (location == PROBETEST /*&& probe_pass != PREBAKE*/ )						// At 2nd pass Probe
		|| (location == PACKAGETEST && temperature == HOT && limits==FT_LIMITS)	// or hot FT
		|| GetUserSwitch(FORCE_TRIM) )											// or trimming			
	{
		apu12setcapload( VBB_APU_GP, APU12_FV, VBB_EEPROM, APU12_30V, APU12_100MA, Tramp( VBB_EEPROM, 16, 2.3), APU12_PIN_TO_VI );	//these are trim passes
		lwait( 5 MS );

		///////////////////////////////////////
		// Scan lot number into part_data array
		///////////////////////////////////////

		if( location == PACKAGETEST )
			format_error = sscanf( LotNumber_lpctstr, "%c %c %d %c %c %c %c", ft_mode_ptr, ft_temp_ptr, &LotNumber, Fab_ptr, Test_ptr, split1_ptr, split2_ptr );
		else
			format_error = sscanf( LotNumber_lpctstr, "%d %c %c %c %c", &LotNumber, Fab_ptr, Test_ptr, split1_ptr, split2_ptr );

		if( (format_error == 5 && location == PROBETEST) || (format_error == 7 && location == PACKAGETEST) )
		{
			Fab_int    = lot_letter2int( Fab );
			Test_int   = lot_letter2int( Test );
			split1_int = lot_letter2int( split1 );
			split2_int = lot_letter2int( split2 );
		}
		else
		{
			Fab_int	   = 
			Test_int   = 
			split1_int = 
			split2_int = 
			LotNumber  = NO_ENTRY;
		}
	}
	
	if( location == PROBETEST  )
	{
		format_error = sscanf( SubLotNumber_lpctstr, "%c %d", w_check_ptr, &wafer );
		if( format_error == 2 )
			w_check_int = lot_letter2int( w_check );							// this should always be "W"/87 in probe
		else
			w_check_int = wafer = NO_ENTRY;

	
		if ( Handler2Use == TELP8GPIB )										// if possible,
		{
			x = drv.get_X_coordinate_array();								// get coordinates from prober.
			y = drv.get_Y_coordinate_array();
			FOR_EACH_SITE( site )
			{
				if( x[site] == 0xcdcdcdcd || x[site] == -1 )
					part_data[site].probe_x_loc = 999;
				else
					part_data[site].probe_x_loc = x[site];
					
				if( y[site] == 0xcdcdcdcd || y[site] == -1 )
					part_data[site].probe_y_loc = 999;
				else
					part_data[site].probe_y_loc = y[site];				
				
				part_data[site].probe_lot_number    = LotNumber % 100000;		// truncate year off
			}
		}
		else
		{
			FOR_EACH_SITE( site )
			{
				part_data[site].probe_x_loc = 200+site;
				part_data[site].probe_y_loc = 200-site;
				part_data[site].probe_lot_number    = LotNumber % 100000;		// truncate year off
			}
		
		}
		

		FOR_EACH_SITE( site )
		{
			part_data[site].previously_passed_read_ones = 0;					// assume it has not, until read proves otherwise
			part_data[site].previously_passed_read_zeros = 0;					// assume it has not, until read proves otherwise
			part_data[site].probe_wafer_number = wafer;
			part_data[site].test_insertion_count = 0;
			part_data[site].CAS_num = cas;
		}
	}

	if ( GetUserSwitch(SET_FAKE_XY_IN_FT) )
	{
		time_t rawtime;
		struct tm * timeinfo;

		time (&rawtime);
		timeinfo = localtime (&rawtime);

		FOR_EACH_SITE( site )
		{	
			// Serial Number for Blind Units
			// Note:	I prefix the Probe Lot Number with all 1s to denote that this is a fake serial number,
			//			Doing this allows the data to be clear in the datacache library.
			// Probe Lot Number --> 16 bits --> 15:9 ='111 1111',	8:5 = Month (0-11),		0:4 Day (0-31)
			// Probe Wafer		-->  6 bits --> 5:0	  = Hour of Day (0-23)
			// Probe X Loc		-->  8 bits --> 7:0   = Minute of Hour (0-59)
			// Probe Y Loc		-->  8 bits --> 7:2   = Second of Minute (0-59),	1:0 = site number
			
			part_data[site].probe_lot_number	= 0xFE00 | timeinfo->tm_mon<<5 | timeinfo->tm_mday;

			part_data[site].probe_wafer_number	= timeinfo->tm_hour+1;

			part_data[site].probe_x_loc			= timeinfo->tm_min+1;
			part_data[site].probe_y_loc			= ((timeinfo->tm_sec+1)<<2) | site;
			part_data[site].CAS_num				= cas;
		}
	}
	////////////////////////////////////////////////////////
	// Read all address
	////////////////////////////////////////////////////////

	tmMap.eeconf0.b.dis_ecc	= 0;		//disable ECC for erase
	
	if( location == PROBETEST && probe_pass == POSTBAKE1 )	//read all 1s
	{
		tmMap.eeconf0.b.tm_vread = 3;		//Vread external, which is the HVP DAC
		tmMap.eeconf0.b.ee_hvp_en = 1;		//enable HVP DAC for Margin
		tmMap.eectrl1.b.ee_hvp_code = 7;	//3.37V

		tmMap.eeconf0.b.dis_ecc	= 1;		//disable ECC for erase
		tmMap.eeconf0.b.dis_inv = 1;		//disable the inversaion of bit 30 and 31

		serial.write( tmMap.eeconf0 );
		serial.write( tmMap.eectrl1 );
	}
	else if( location == PROBETEST && probe_pass == POSTBAKE2 )	//read all 0s
	{
		tmMap.eeconf0.b.tm_vread = 3;		//Vread external, which is the HVP DAC
		tmMap.eeconf0.b.ee_hvp_en = 1;		//enable HVP DAC for Margin
		tmMap.eectrl1.b.ee_hvp_code = 0;	//0.0V

		tmMap.eeconf0.b.dis_ecc	= 1;		//disable ECC for erase
		tmMap.eeconf0.b.dis_inv = 1;		//disable the inversaion of bit 30 and 31

		serial.write( tmMap.eeconf0 );
		serial.write( tmMap.eectrl1 );
	}
	else
	{
		// Force default state.
		tmMap.eeconf0.b.tm_vread = 0;
		tmMap.eeconf0.b.ee_hvp_en = 0;
		tmMap.eeconf0.b.ee_speed = 0;
		tmMap.eeconf0.b.dis_inv = 0;
		serial.write( tmMap.eeconf0 );
	}

	serial.run();

	Read_All_EEPROM( DSIndex, true );

	tmMap.eeconf0.b.tm_vread = 0;		
	tmMap.eeconf0.b.ee_hvp_en = 0;		
	tmMap.eectrl1.b.ee_hvp_code = 0;	
	tmMap.eeconf0.b.dis_ecc	= 0;		
	tmMap.eeconf0.b.dis_inv = 0;		

	serial.write( tmMap.eeconf0 );
	serial.write( tmMap.eectrl1 );
	serial.run();

	if( ((location == PROBETEST && probe_pass != PREBAKE ) || location == PACKAGETEST) && !GetUserSwitch(CLEAR_EEPROM) && !GetUserSwitch(SET_FAKE_XY_IN_FT))
	{
		FOR_EACH_SITE(site)
		{
			if( location == PACKAGETEST )
			{
				part_data[site].SLEWT_trim				=	 part_data[site].Register_data[12]	& 0x0000007F;
				part_data[site].CS3TCT_trim				=	 part_data[site].Register_data[13]	& 0x000000FF;
				part_data[site].CS2TCT_trim				=	(part_data[site].Register_data[13]	& 0x0000FF00) >>  8;
				part_data[site].CS1TCT_trim				=	(part_data[site].Register_data[13]	& 0x00FF0000) >> 16;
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
				
				part_data[site].CAS_num					=	(part_data[site].Register_data[2]	& 0x0FFFC00) >> 10;

			}


			part_data[site].test_operation_code		= 	(part_data[site].Register_data[1]	& 0x3C000C0) >> 22;
			part_data[site].EEtest					=	(part_data[site].Register_data[2]	& 0x0000380) >> 7;


			if( part_data[site].EEtest == 7 && part_data[site].test_operation_code<=2 )	//first pass probe or retest of die that failed Bake retention
			{
				part_data[site].previously_passed_read_ones = 0;
				part_data[site].previously_passed_read_zeros = 0;
			}
			else if ( part_data[site].EEtest == 1 && part_data[site].test_operation_code<=2 )	//die passed 1st pass retention testing already but not second
			{
				part_data[site].previously_passed_read_ones = 1;
				part_data[site].previously_passed_read_zeros = 0;
			}
			else if ( part_data[site].EEtest == 2 && part_data[site].test_operation_code==2)	//second pass retest of die that passed both Bake retentions
			{
				part_data[site].previously_passed_read_ones = 1;
				part_data[site].previously_passed_read_zeros = 1;
			}
			else
			{
				part_data[site].previously_passed_read_ones = 0;
				part_data[site].previously_passed_read_zeros = 0;
			}

			// AMTC
			part_data[site].previously_passed_read_ones = 1;
			part_data[site].previously_passed_read_zeros = 1;

			msLogResult( site, DSIndex,	   part_data[site].SLEWT_trim );
			msLogResult( site, DSIndex+1,  part_data[site].CS1TCT_trim );
			msLogResult( site, DSIndex+2,  part_data[site].CS2TCT_trim );
			msLogResult( site, DSIndex+3,  part_data[site].CS3TCT_trim );
			msLogResult( site, DSIndex+4,  part_data[site].OSC_trim );
			msLogResult( site, DSIndex+5,  part_data[site].VBG_trim );
			msLogResult( site, DSIndex+6,  part_data[site].TSD_trim );
			msLogResult( site, DSIndex+7,  part_data[site].VDS_L_trim );
			msLogResult( site, DSIndex+8,  part_data[site].VDS_H_trim );
			msLogResult( site, DSIndex+9,  part_data[site].syn_trim );
			msLogResult( site, DSIndex+10, part_data[site].EEPROM_revision );
			msLogResult( site, DSIndex+11, part_data[site].probe_x_loc );
			msLogResult( site, DSIndex+12, part_data[site].probe_y_loc );
			msLogResult( site, DSIndex+13, part_data[site].test_insertion_count );
			msLogResult( site, DSIndex+14, part_data[site].probe_wafer_number );
			msLogResult( site, DSIndex+15, part_data[site].probe_lot_number );
			msLogResult( site, DSIndex+16, part_data[site].test_operation_code );
			msLogResult( site, DSIndex+17, part_data[site].CAS_num );
			msLogResult( site, DSIndex+18, part_data[site].EEtest );
			msLogResult( site, DSIndex+19, part_data[site].previously_passed_read_ones );
			msLogResult( site, DSIndex+20, part_data[site].previously_passed_read_zeros );
		}
		DSIndex += 21;
		SetSubTestNumber( SubTestNmbr[DSIndex] );
	}
	else if( GetUserSwitch(SET_FAKE_XY_IN_FT))	//needed for datacache
	{
		dsidx = DSIndex;
		FOR_EACH_SITE( site) 
		{
			SetSubTestNumber( SubTestNmbr[DSIndex] );
			DSIndex+=11;
			SetSubTestNumber( SubTestNmbr[DSIndex] );
			msLogResult( site, DSIndex, part_data[site].probe_x_loc );
			msLogResult( site, DSIndex+1, part_data[site].probe_y_loc );
			DSIndex+=3;
			SetSubTestNumber( SubTestNmbr[DSIndex] );
			msLogResult( site, DSIndex, part_data[site].probe_wafer_number );
			msLogResult( site, DSIndex+1, part_data[site].probe_lot_number );
			DSIndex = dsidx;
		}
		DSIndex += 21;
		SetSubTestNumber( SubTestNmbr[DSIndex] );
	}
	else
	{
		DSIndex += 21;
		SetSubTestNumber( SubTestNmbr[DSIndex] );
	}
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	////////////////////////////////////////////////////////
	// Erase EEPROM
	////////////////////////////////////////////////////////
	if( (location == PROBETEST && probe_pass == PREBAKE)						// 1st pass Probe
		|| GetUserSwitch(CLEAR_EEPROM) ) 										// or manually requested to clear
	{
		////////////////////////////////////////////
		// EEPROM Break In
		////////////////////////////////////////////
// sbk
#if 0
		tmMap.eectrl0.b.ee_addr_trim_addr = 0;
		tmMap.eectrl0.b.auto_save = 0;
		tmMap.eectrl0.b.ee_blockmode = 0;
		serial.write( tmMap.eectrl0 );
		serial.run();

		tmMap.eeconf0.b.dis_ecc	= 1;		//disable ECC for erase
		tmMap.eeconf0.b.dis_inv = 1;		//disable the inversaion of bit 30 and 31
//		tmMap.eeconf0.b.ee_hvp_en = 1;		//enable HVP DAC for Margin
		serial.write( tmMap.eeconf0 );
		serial.run();

//		tmMap.eectrl1.b.ee_hvp_code = 8;	//4.75V
//		tmMap.eectrl1.b.ee_en = true;
//		tmMap.eectrl1.b.ee_rd = false;

		tmMap.eedata0.b.ee_data_trim_data7_0 = 0xab;
		tmMap.eedata1.b.ee_data_trim_data15_8 = 0xcd;
		tmMap.eedata2.b.ee_data_trim_data23_16 = 0xEF;
		tmMap.eedata3.b.ee_data_trim_data31_24 = 0x69;
		serial.write( tmMap.eedata0 );
		serial.run();
		serial.write( tmMap.eedata1 );
		serial.run();
		serial.write( tmMap.eedata2 );
		serial.run();
		serial.write( tmMap.eedata3 );
		serial.run();

		tmMap.eectrl0.b.auto_save = 0;
		serial.write( tmMap.eectrl0 );

//		tmMap.eectrl1.b.ee_en = false;
//		tmMap.eectrl1.b.ee_rd = false;
		serial.run();

		lwait( EEPROM_WAIT_IN_MS );

		Read_All_EEPROM( DSIndex, false, true );
// sbk
#endif
		/*tmMap.ext_test1.b.tm_en_atb = true;
		tmMap.ext_test1.b.tm_vppfb = true;
		serial.write( tmMap.ext_test1 );
		serial.run();	*/

		for( i=0; i<NUM_EEPROM_ERASE_CYCLES*2+1; i++ )	//even number erase, odd number write ==> 5x cycle requirement
		{
			if( i%2 == 0 )
			{
				tmMap.eedata0.b.ee_data_trim_data7_0 = 0;
				tmMap.eedata1.b.ee_data_trim_data15_8 = 0;
				tmMap.eedata2.b.ee_data_trim_data23_16 = 0;
				tmMap.eedata3.b.ee_data_trim_data31_24 = 0;
			}
			else
			{
				tmMap.eedata0.b.ee_data_trim_data7_0 = 0xFF;
				tmMap.eedata1.b.ee_data_trim_data15_8 = 0xFF;
				tmMap.eedata2.b.ee_data_trim_data23_16 = 0xFF;
				tmMap.eedata3.b.ee_data_trim_data31_24 = 0xFF;
			}

			tmMap.eeconf0.b.dis_ecc	= 1;		//disable ECC for erase
			tmMap.eeconf0.b.dis_inv = 1;		//disable the inversaion of bit 30 and 31
			tmMap.eectrl0.b.ee_blockmode = 3;	//blockmode all

			serial.write( tmMap.eedata0 );
			//serial.run();
			serial.run( (char *)NULL, "Twc_queuedIO_" );//John
			serial.write( tmMap.eedata1 );
			//serial.run();
			serial.run( (char *)NULL, "Twc_queuedIO_" );//John
			serial.write( tmMap.eedata2 );
			//serial.run();
			serial.run( (char *)NULL, "Twc_queuedIO_" );//John
			serial.write( tmMap.eedata3 );
			//serial.run();
			serial.run( (char *)NULL, "Twc_queuedIO_" );//John
			serial.write( tmMap.eeconf0 );
			//serial.run();
			serial.run( (char *)NULL, "Twc_queuedIO_" );//John
			serial.write( tmMap.eectrl0 );

			//serial.run();
			serial.run( (char *)NULL, "Twc_queuedIO_" );//John
			lwait( 1 MS );

			if( i%2 == 0 )
				tmMap.eectrl0.b.auto_save = 1;	//erase all rows
			else
				tmMap.eectrl0.b.auto_save = 2;	//write all rows

			serial.write( tmMap.eectrl0 );

			//serial.run();
			serial.run( (char *)NULL, "Twc_queuedIO_" );
			lwait( EEPROM_WAIT_IN_MS );

			tmMap.eectrl0.b.auto_save = 0;
			serial.write( tmMap.eectrl0 );
			//serial.run();
			//lwait (5 MS);
			serial.run( (char *)NULL, "Twc_queuedIO_" );
//			Read_All_EEPROM( DSIndex, false,true);//debug
			Read_All_EEPROM( DSIndex, false);
		}

		////////////////////////////////////////////////////////
		// Read all address
		////////////////////////////////////////////////////////
		Read_All_EEPROM( DSIndex, false );

		FOR_EACH_SITE( site )
		{
			result = Check_Data( 00, 00, site );	//Check 0s
			msLogResult( site, DSIndex, result );
		}
		DSIndex++;
		if(fastBin()) return( msSiteStat( shutdown(MS_ALL) ) );

		tmMap.eeconf0.b.dis_ecc	= 0;		
		tmMap.eeconf0.b.dis_inv = 0;	
		tmMap.eectrl0.b.ee_blockmode = 0;
		serial.write( tmMap.eeconf0 );
		serial.write( tmMap.eectrl0 );
		//serial.run();
		serial.run( (char *)NULL, "Twc_queuedIO_" );


		////////////////////////////////////////////
		// EEPROM Checkerboard
		////////////////////////////////////////////
		for( i=0; i<2; i++ )
		{
			if( i%2 == 0 )
			{
				tmMap.eedata0.b.ee_data_trim_data7_0 = 0x55;
				tmMap.eedata1.b.ee_data_trim_data15_8 = 0x55;
				tmMap.eedata2.b.ee_data_trim_data23_16 = 0x55;
				tmMap.eedata3.b.ee_data_trim_data31_24 = 0x55;
				odd = 1;
			}
			else
			{
				tmMap.eedata0.b.ee_data_trim_data7_0 = 0xAA;
				tmMap.eedata1.b.ee_data_trim_data15_8 = 0xAA;
				tmMap.eedata2.b.ee_data_trim_data23_16 = 0xAA;
				tmMap.eedata3.b.ee_data_trim_data31_24 = 0xAA;
				odd = 2;
			}
			tmMap.eeconf0.b.dis_ecc	= 1;		//disable ECC for erase
			tmMap.eeconf0.b.dis_inv = 1;		//disable the inversaion of bit 30 and 31
			tmMap.eectrl0.b.ee_blockmode = 1;	//blockmode odd

			serial.write( tmMap.eedata0 );
			serial.write( tmMap.eedata1 );
			serial.write( tmMap.eedata2 );
			serial.write( tmMap.eedata3 );
			serial.write( tmMap.eeconf0 );
			serial.write( tmMap.eectrl0 );

			//serial.run();
			serial.run( (char *)NULL, "Twc_queuedIO_" );
			lwait( 1 MS );

			tmMap.eectrl0.b.auto_save = 3;	//erase + program
			serial.write( tmMap.eectrl0 );

			//serial.run();
			serial.run( (char *)NULL, "Twc_queuedIO_" );
			lwait( EEPROM_WAIT_IN_MS );

			tmMap.eectrl0.b.auto_save = 0;	//reset auto-save or will erase what was just written when configuring for the next write.
			serial.write( tmMap.eectrl0 );

			//serial.run();
			serial.run( (char *)NULL, "Twc_queuedIO_" );
			lwait( 1 MS );

			if( i%2 == 0 )
			{
				tmMap.eedata0.b.ee_data_trim_data7_0 = 0xAA;
				tmMap.eedata1.b.ee_data_trim_data15_8 = 0xAA;
				tmMap.eedata2.b.ee_data_trim_data23_16 = 0xAA;
				tmMap.eedata3.b.ee_data_trim_data31_24 = 0xAA;
				even = 2;
			}
			else
			{
				tmMap.eedata0.b.ee_data_trim_data7_0 = 0x55;
				tmMap.eedata1.b.ee_data_trim_data15_8 = 0x55;
				tmMap.eedata2.b.ee_data_trim_data23_16 = 0x55;
				tmMap.eedata3.b.ee_data_trim_data31_24 = 0x55;
				even = 1;
			}
			tmMap.eeconf0.b.dis_ecc	= 1;		//disable ECC for erase
			tmMap.eeconf0.b.dis_inv = 1;		//disable the inversaion of bit 30 and 31
			tmMap.eectrl0.b.ee_blockmode = 2;	//blockmode even

			serial.write( tmMap.eedata0 );
			serial.write( tmMap.eedata1 );
			serial.write( tmMap.eedata2 );
			serial.write( tmMap.eedata3 );
			serial.write( tmMap.eeconf0 );
			serial.write( tmMap.eectrl0 );

			//serial.run();
			serial.run( (char *)NULL, "Twc_queuedIO_" );
			lwait( 1 MS );

			tmMap.eectrl0.b.auto_save = 3;	//erase + program
			serial.write( tmMap.eectrl0 );

			//serial.run();
			serial.run( (char *)NULL, "Twc_queuedIO_" );
			lwait( EEPROM_WAIT_IN_MS );

			tmMap.eectrl0.b.auto_save = 0;	//reset auto-save or will erase what was just written when configuring for the next write.
			serial.write( tmMap.eectrl0 );
			//serial.run();
			serial.run( (char *)NULL, "Twc_queuedIO_" );
			lwait( 1 MS );

			////////////////////////////////////////////////////////
			// Read all address
			////////////////////////////////////////////////////////
			tmMap.eeconf0.b.tm_vread = 3;		//Vread external, which is the HVP DAC
			tmMap.eeconf0.b.ee_hvp_en = 1;		//enable HVP DAC for Margin
			tmMap.eectrl1.b.ee_hvp_code = 7;	//3.37V

			serial.write( tmMap.eeconf0 );
			serial.write( tmMap.eectrl1 );
			Read_All_EEPROM( DSIndex, false, false );

			FOR_EACH_SITE( site )
			{
				result = Check_Data( even, odd, site );
				msLogResult( site, DSIndex, result );
			}
			DSIndex++;
			if(fastBin()) return( msSiteStat( shutdown(MS_ALL) ) );

			tmMap.eeconf0.b.tm_vread = 3;		//Vread external, which is the HVP DAC
			tmMap.eeconf0.b.ee_hvp_en = 1;		//enable HVP DAC for Margin
			tmMap.eectrl1.b.ee_hvp_code = 0;	//0.0V

			serial.write( tmMap.eeconf0 );
			serial.write( tmMap.eectrl1 );
			Read_All_EEPROM( DSIndex, false, false );

			FOR_EACH_SITE( site )
			{
				result = Check_Data( even, odd, site );
				msLogResult( site, DSIndex, result );
			}
			DSIndex++;
			if(fastBin()) return( msSiteStat( shutdown(MS_ALL) ) );
		}
		
		tmMap.eeconf0.b.tm_vread = 0;		
		tmMap.eeconf0.b.ee_hvp_en = 0;		
		tmMap.eeconf0.b.dis_ecc	= 0;		
		tmMap.eeconf0.b.dis_inv = 0;	
		tmMap.eectrl0.b.ee_blockmode = 0;
		serial.write( tmMap.eeconf0 );
		serial.write( tmMap.eectrl0 );
		serial.run( );

	}
	else
	{
		DSIndex+=5;
		SetSubTestNumber(SubTestNmbr[DSIndex]);
	}

	if( !GetUserSwitch(CLEAR_EEPROM)  )
	{
		FOR_EACH_SITE(site)
		{
			if( location == PROBETEST && probe_pass != PREBAKE )
			{
				if( probe_pass == POSTBAKE1 && part_data[site].previously_passed_read_ones == 0 )
				{
					result = Check_Data( 11, 11, site );	//Check 1s

					if( result == 0 )
						part_data[site].previously_passed_read_ones = 1;
					else
						part_data[site].previously_passed_read_ones = 0;
				}

				if( probe_pass == POSTBAKE2 && part_data[site].previously_passed_read_zeros == 0 )
				{
					//ignore the test operation bit and the EEtest bits, we already checked that they are valid
					part_data[site].Register_data[1] = part_data[site].Register_data[1] & 0xFC3FFFFF;
					part_data[site].Register_data[2] = part_data[site].Register_data[2] & 0xFFFFFC7F;

					result = Check_Data( 0, 0, site );	//Check 0s

					if( result == 0 )
						part_data[site].previously_passed_read_zeros = 1;
					else
						part_data[site].previously_passed_read_zeros = 0;
				}
			}
			if( (location == PROBETEST && probe_pass != PREBAKE) || location == PACKAGETEST )
				msLogResult( site, DSIndex, part_data[site].previously_passed_read_ones );
			if(fastBin()) return( msSiteStat( shutdown(MS_ALL) ) );

			if( (location == PROBETEST && probe_pass == POSTBAKE2) || location == PACKAGETEST )
				msLogResult( site, DSIndex+1, part_data[site].previously_passed_read_zeros );
			if(fastBin()) return( msSiteStat( shutdown(MS_ALL) ) );

			if( location == PROBETEST && probe_pass == POSTBAKE1 )
			{
				if( part_data[site].previously_passed_read_ones == 1)	
					part_data[site].EEtest = 0x1;	//pass 1st bake and still at 1st bake
				else
					part_data[site].EEtest = 0x7;	//fail 1st bake, ok to retest
			}
			else if( location == PROBETEST && probe_pass == POSTBAKE2 )
			{
				if( part_data[site].previously_passed_read_zeros == 1 && (part_data[site].EEtest == 0x01 || part_data[site].EEtest== 0x02 )) 
					part_data[site].EEtest = 0x2;	//pass 2nd bake and previously passed 1st bake
				else
					part_data[site].EEtest = part_data[site].EEtest;	// at 2nd pass but didn't pass 1st bake, do nothing (shouldn't get here as dlog is above)
			}
			else
				part_data[site].EEtest = part_data[site].EEtest; //prebake or final test, do nothing
		}
		DSIndex+=2;
		SetSubTestNumber(SubTestNmbr[DSIndex]);
	}
	else
	{
		DSIndex+=2;
		SetSubTestNumber(SubTestNmbr[DSIndex]);
	}


	if( (location == PROBETEST  )
	|| (location == PACKAGETEST && temperature == HOT && limits==FT_LIMITS)	// or hot FT
	|| GetUserSwitch(FORCE_TRIM) )											// or trimming			
	{
		///////////////////////////////////////////////////////////
		// Load the array with Valid Data
		///////////////////////////////////////////////////////////
		for(i=-1; i<16; i++ )
		{
			switch( i )
			{
				case -1:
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
				break;
				case 0:
					FOR_EACH_SITE( site )
					{
						ms_eedata0[site].b.ee_data_trim_data7_0 = part_data[site].EEPROM_revision | ((part_data[site].probe_x_loc & 0x3)<<6);
						ms_eedata1[site].b.ee_data_trim_data15_8 = ((part_data[site].probe_x_loc & 0xFC)>>2 | ((part_data[site].probe_y_loc & 0x3)<<6));
						ms_eedata2[site].b.ee_data_trim_data23_16 = ((part_data[site].probe_y_loc & 0xFC)>>2) | ((part_data[site].test_insertion_count & 0x3)<<6);
						ms_eedata3[site].b.ee_data_trim_data31_24 = (part_data[site].test_insertion_count & 0xC)>>2;
					}

					tmMap.eeconf0.b.dis_ecc	= 0;		//enable ECC 
					tmMap.eeconf0.b.dis_inv = 0;		//enable the inversaion of bit 30 and 31
					tmMap.eectrl0.b.ee_blockmode = 0;	//blockmode all
				break;

				case 1:
					FOR_EACH_SITE( site )
					{
						ms_eedata0[site].b.ee_data_trim_data7_0 = part_data[site].probe_wafer_number | ((part_data[site].probe_lot_number & 0x3)<<6);
						ms_eedata1[site].b.ee_data_trim_data15_8 = (part_data[site].probe_lot_number & 0x3FC)>>2;
						ms_eedata2[site].b.ee_data_trim_data23_16 = ((part_data[site].probe_lot_number & 0xFC00)>>10) & ((part_data[site].test_operation_code & 0x3)<<6);
						ms_eedata3[site].b.ee_data_trim_data31_24 = (part_data[site].test_operation_code & 0xC)>>2;
					}

					tmMap.eeconf0.b.dis_ecc	= 0;		//enable ECC 
					tmMap.eeconf0.b.dis_inv = 0;		//enable the inversaion of bit 30 and 31
					tmMap.eectrl0.b.ee_blockmode = 0;	//blockmode all
				break;

				case 2:
					FOR_EACH_SITE( site )
					{
						ms_eedata0[site].b.ee_data_trim_data7_0 = (part_data[site].EEtest & 0x1)<<7;
						ms_eedata1[site].b.ee_data_trim_data15_8 = ((part_data[site].EEtest & 0x6)>>1) | ((part_data[site].CAS_num & 0x3F)<<6);
						ms_eedata2[site].b.ee_data_trim_data23_16 = (part_data[site].CAS_num & 0x3FC0)>>6;
						ms_eedata3[site].b.ee_data_trim_data31_24 = (part_data[site].CAS_num & 0xC000)>>14;
					}

					tmMap.eeconf0.b.dis_ecc	= 0;		//enable ECC 
					tmMap.eeconf0.b.dis_inv = 0;		//enable the inversaion of bit 30 and 31
					tmMap.eectrl0.b.ee_blockmode = 0;	//blockmode all
				break;
			
				case 3:
					FOR_EACH_SITE( site )
					{
						ms_eedata0[site].b.ee_data_trim_data7_0 = 0;
						ms_eedata1[site].b.ee_data_trim_data15_8 = 0;
						ms_eedata2[site].b.ee_data_trim_data23_16 = 0;
						ms_eedata3[site].b.ee_data_trim_data31_24 = 0;
					}

					tmMap.eeconf0.b.dis_ecc	= 0;		//enable ECC 
					tmMap.eeconf0.b.dis_inv = 0;		//enable the inversaion of bit 30 and 31
					tmMap.eectrl0.b.ee_blockmode = 0;	//blockmode all
				break;

				case 4:
				case 5:
				case 6:
				case 7:
				case 8:
				case 9:
					FOR_EACH_SITE( site )
					{
						ms_eedata0[site].b.ee_data_trim_data7_0 = get_register_default( register_num[i-4][0], CUSTOMER_WRITE ) & 0x0FF;
						ms_eedata1[site].b.ee_data_trim_data15_8 = ((get_register_default( register_num[i-4][0], CUSTOMER_WRITE ) & 0x100)>>8) | ((get_register_default( register_num[i-4][1], CUSTOMER_WRITE ) & 0x07F)<<1);
						ms_eedata2[site].b.ee_data_trim_data23_16 = ((get_register_default( register_num[i-4][1], CUSTOMER_WRITE ) & 0x180)>>7) | ((get_register_default( register_num[i-4][2], CUSTOMER_WRITE ) & 0x03F)<<2);
						ms_eedata3[site].b.ee_data_trim_data31_24 = ((get_register_default( register_num[i-4][2], CUSTOMER_WRITE ) & 0x0C0)>>6);
					}

					tmMap.eeconf0.b.dis_ecc	= 0;		//enable ECC 
					tmMap.eeconf0.b.dis_inv = 0;		//enable the inversaion of bit 30 and 31
					tmMap.eectrl0.b.ee_blockmode = 0;	//blockmode all
				break;

				case 10:
					FOR_EACH_SITE( site )
					{
						ms_eedata0[site].b.ee_data_trim_data7_0 = get_register_default( 26, CUSTOMER_WRITE ) & 0x0FF;
						ms_eedata1[site].b.ee_data_trim_data15_8 = ((get_register_default( 26, CUSTOMER_WRITE ) & 0x100)>>8) | ((get_register_default( 27, CUSTOMER_WRITE ) & 0x07F)<<1);
						ms_eedata2[site].b.ee_data_trim_data23_16 = (get_register_default( 27, CUSTOMER_WRITE ) & 0x180)>>7;
						ms_eedata3[site].b.ee_data_trim_data31_24 = 0;
					}

					tmMap.eeconf0.b.dis_ecc	= 0;		//enable ECC 
					tmMap.eeconf0.b.dis_inv = 0;		//enable the inversaion of bit 30 and 31
					tmMap.eectrl0.b.ee_blockmode = 0;	//blockmode all
				break;

				case 11:
					FOR_EACH_SITE( site )
					{
						ms_eedata0[site].b.ee_data_trim_data7_0 = get_register_default( 31, CUSTOMER_WRITE ) & 0x0FF;
						ms_eedata1[site].b.ee_data_trim_data15_8 = (get_register_default( 31, CUSTOMER_WRITE ) & 0x100)>>8;
						ms_eedata2[site].b.ee_data_trim_data23_16 = 0;
						ms_eedata3[site].b.ee_data_trim_data31_24 = 0;
					}

					tmMap.eeconf0.b.dis_ecc	= 0;		//enable ECC 
					tmMap.eeconf0.b.dis_inv = 0;		//enable the inversaion of bit 30 and 31
					tmMap.eectrl0.b.ee_blockmode = 0;	//blockmode all
				break;

				default: //case 12-15		// these are the trim registers, default to 0 at this point in the program for probe and FT
					FOR_EACH_SITE( site )
					{
						ms_eedata0[site].b.ee_data_trim_data7_0 = 0;
						ms_eedata1[site].b.ee_data_trim_data15_8 = 0;
						ms_eedata2[site].b.ee_data_trim_data23_16 = 0;
						ms_eedata3[site].b.ee_data_trim_data31_24 = 0;
					}

					tmMap.eeconf0.b.dis_ecc	= 0;		//enable ECC 
					tmMap.eeconf0.b.dis_inv = 0;		//enable the inversaion of bit 30 and 31
					tmMap.eectrl0.b.ee_blockmode = 0;	//blockmode all
				break;

			}

			tmMap.eectrl0.b.ee_addr_trim_addr = i;
			
			serial.write( ms_eedata0 );
			serial.write( ms_eedata1 );
			serial.write( ms_eedata2 );
			serial.write( ms_eedata3 );

			serial.run();
			lwait( 1 MSEC );

			serial.write( tmMap.eeconf0 );
			serial.write( tmMap.eectrl0 );

			if( i == -1 )
				tmMap.eectrl0.b.auto_save = 1;	//erase
			else
				tmMap.eectrl0.b.auto_save = 2;	//write

			serial.write( tmMap.eectrl0 );

			serial.run();
			lwait( EEPROM_WAIT_IN_MS );

			tmMap.eectrl0.b.ee_blockmode = 0;
			tmMap.eectrl0.b.auto_save = 0;
			serial.write( tmMap.eectrl0 );
			serial.run();
			lwait( 1 MSEC );
		}
	}

	if( (location == PROBETEST && probe_pass != PREBAKE )						// At 2nd pass Probe
	|| (location == PACKAGETEST && temperature == HOT && limits==FT_LIMITS)	// or hot FT
	|| GetUserSwitch(FORCE_TRIM) || temperature == COLD )											// or trimming			
	{
		apu12setcapload( VBB_APU_GP, APU12_FV, VBB_NOM, APU12_30V, APU12_100MA, Tramp( VBB_EEPROM, 16, 2.3), APU12_PIN_TO_VI );	//these are trim passes

		//Power cycle part to get trim into analog circuits
		vreg = 14.5;
		apu12set(VREG_APU_GP, APU12_OFF, vreg, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );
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
	
	//if( temperature == HOT )
	//	setSPIDefaultSpeed();

	// Set the clock speed back to 10MHz
	dpinperiod( (int)(MASTER_CLOCK_FREQ_50MHZ/(FREQ_10MHZ)) );

	tmMap.reset();

    return( msSiteStat( MS_ALL ) ); // Return w/status
} // END_ETS_PRGFLOW_FUNC

int	lot_letter2int( char* letter )
{
	int chr = *letter;

	if( inrange( 'A', chr, 'Z') ) return chr - 'A';
	if( inrange( 'a', chr, 'z') ) return chr - 'a';
	return NO_ENTRY;	//error code;
}

void Read_All_EEPROM( int &DSIndex, bool dlog, bool debug )
{
	int	i, j, start, stop, site;
	unsigned long int	temp;

	tmMap.int_test0.b.tm_treg_rd_sel = 1; 
	tmMap.eectrl0.b.auto_save = 0;
	serial.write( tmMap.int_test0 );

	for( i=0; i<16; i++ )
	{
		tmMap.eectrl0.b.ee_addr_trim_addr = i;
		serial.write( tmMap.eectrl0 );
		//serial.run();
		serial.run( (char *)NULL, "Twc_queuedIO_" );
		lwait( 1 MS );

		tmMap.eectrl1.b.ee_en = 1;
		tmMap.eectrl1.b.ee_rd = 1;
		serial.write( tmMap.eectrl1 );
		//serial.run();
		serial.run( (char *)NULL, "Twc_queuedIO_" );
		lwait( 1 MS );

		serial.read( tmMap.eedata0 );
		serial.read( tmMap.eedata1 );
		serial.read( tmMap.eedata2 );
		serial.read( tmMap.eedata3 );

		tmMap.eectrl0.b.ee_addr_trim_addr = 0;
		serial.write( tmMap.eectrl0 );
		tmMap.eectrl1.b.ee_rd = 0;
		tmMap.eectrl1.b.ee_en = 0;
		serial.write( tmMap.eectrl1 );

		//if( i==3 || i==7 || i==11 || i==15 )
		//{
			//serial.run();
		serial.run( (char *)NULL, "Twc_queuedIO_" );

			//loop from 0-3, 4-7, 8-11, 12-15
			start = i-3;
			stop = i+1;
			//for( j=start; j<stop; j++ )
			//{
			j=i;
				FOR_EACH_SITE( site )
				{
					temp = serial.dequeue(site);
					part_data[site].Register_data[j]  = ((temp&0x1FE)>>1);
					temp = serial.dequeue(site);
					part_data[site].Register_data[j] |= ((temp&0x1FE)>>1)<<8;
					temp = serial.dequeue(site);
					part_data[site].Register_data[j] |= ((temp&0x1FE)>>1)<<16;
					temp = serial.dequeue(site);
					part_data[site].Register_data[j] |= ((temp&0x1FE)>>1)<<24;
				}
			//}
		//}
	}
	
	if( dlog )
	{
		for( i=0; i<16; i++ )
		{
			FOR_EACH_SITE( site )
			{
				msLogResult( site, DSIndex, (part_data[site].Register_data[i] & 0xFC000000)>>26 );	//log the ECC
				msLogResult( site, DSIndex+1, part_data[site].Register_data[i] & 0x03FFFFFF );		//log the data 
			}
			DSIndex+=2;
			SetSubTestNumber(SubTestNmbr[DSIndex]);
			if( fastBin()) return;
		}
	}

	if( debug )
	{
		for( i=0; i<16; i++ )
		{
			FOR_EACH_SITE( site )
			{
				etsprintf("EEPROM Location %d: %08lx \n", i, part_data[site].Register_data[i]);
			}
		}
	}

	return;
}
unsigned long int Check_Data( int expect_even, int expect_odd, int site )
{
	int i, result;
	unsigned long int	expected_value[2];

	result=0;
	if( expect_even == 11 )
		expected_value[0] = 0xFFFFFFFF; //32 bits of 1s
	else if( expect_even == 0 )
		expected_value[0] = 0;	//32 bits of 0s
	else if( expect_even == 1 )
		expected_value[0] = 0x55555555;	//010101...
	else if( expect_even == 2 )
		expected_value[0] = 0xAAAAAAAA; //101010...
	else
		expected_value[0] = 0;

	if( expect_odd == 11 )
		expected_value[1] = 0xFFFFFFFF; //32 bits of 1s
	else if( expect_odd == 0 )
		expected_value[1] = 0;	//32 bits of 0s
	else if( expect_odd == 1 )
		expected_value[1] = 0x55555555;	//010101...
	else if( expect_odd == 2 )
		expected_value[1] = 0xAAAAAAAA; //101010...
	else
		expected_value[1] = 0;

	for(i=0; i<16; i++ )
	{
		if( i%2 == 0 )
			result +=  expected_value[0] ^ part_data[site].Register_data[i];	//XOR the expected with the Real
		else
			result +=  expected_value[1] ^ part_data[site].Register_data[i];	//XOR the expected with the Real
	}

	return( result );
}
void eepromQuickRead( int &DSIndex, bool dlog, bool debug )
{
	__int64 capturedBits[512];	//8 bits per readback register X 4 readback registers X 16 EEPROM rows

	short int site;



	//Run EEPROM read pattern
	mcurun( MCU_NOANALOG, "ReadAllEEPROM" );

	//Extract data
	FOR_EACH_SITE( site )
	{
		const unsigned short int totalNumberBits = 512;

		__int64 capturedBits[512];	//8 bits per readback register X 4 readback registers X 16 EEPROM rows

		__int64 * pCapturedBits;

		

		int captCnt = dpingetcapturedata( "SDO", DPIN_CAPTDATA, totalNumberBits, capturedBits, site );

		pCapturedBits = &capturedBits[0];
		for ( unsigned short int eepromRow = 0; eepromRow < 0x10; eepromRow++ )
		{
			part_data[site].Register_data[eepromRow] = 0;
			for ( unsigned short int eepromWord = 0; eepromWord < 4; eepromWord++ )
			{
				const unsigned short int bitsPerWord = 8;

				unsigned short int eepromRowWord;

				
				eepromRowWord = 0;
				for ( unsigned short int bitPointer = 0; bitPointer < bitsPerWord; bitPointer++ )
					eepromRowWord |= ((UWORD) (*pCapturedBits++) & 0x1) << (bitsPerWord - bitPointer - 1);

				part_data[site].Register_data[eepromRow] |= (eepromRowWord & 0xFF) << (bitsPerWord * eepromWord);
			}		
		}
	}

	if( dlog )
	{
		for( unsigned short int i=0; i<16; i++ )
		{
			FOR_EACH_SITE( site )
			{
				msLogResult( site, DSIndex, (part_data[site].Register_data[i] & 0xFC000000)>>26 );	//log the ECC
				msLogResult( site, DSIndex+1, part_data[site].Register_data[i] & 0x03FFFFFF );		//log the data 
			}
			DSIndex+=2;
			SetSubTestNumber(SubTestNmbr[DSIndex]);
			if( fastBin()) return;
		}
	}

	if( debug )
	{
		for( unsigned short int i=0; i<16; i++ )
		{
			FOR_EACH_SITE( site )
			{
				etsprintf("EEPROM Location %d: %08lx \n", i, part_data[site].Register_data[i]);
			}
		}
	}

	return;
}
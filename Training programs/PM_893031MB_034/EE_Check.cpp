#include	"includes.h"
// Test Function: EE_Check
ETS_PRGFLOW_FUNC EE_Check( int DSIndex, LPCTSTR TestLabel )
{
	mark(0);
    //////////////////////////////////////
    // Update test numbering information
    SetTestNumber( TestNmbr[DSIndex] );
    SetSubTestNumber( SubTestNmbr[DSIndex] );
	
	//resetting Stop On Fail variable
	SetTestMainVariable(STOP_ON_FAIL,SOF_state);

	////if (location == PROBETEST)
	////	return( msSiteStat( MS_ALL ) ); // Return w/status
	
	//if (limits == FT_LIMITS && temperature == ROOM)		//ZB Reduced Room Pass
	//	return( msSiteStat( MS_ALL ) ); // Return w/status

	RESULTS_STR	start[NUM_SITES], stop[NUM_SITES], CP_pulse_peak[NUM_SITES];

	int	i, site;
	int endurance_check[NUM_SITES], datalog;
	double	vbb;
	
	mbits.set(	VBB1_APU_c,
				//FF1_APU_c,
				FF1_QMS_c,
				PWM_DCHAN_c,
				FG_DCHAN_c,
				PULLUP_APU_c,

				VCP_SPU_c,
				_SPUB_GND_c,		//dis spu low side from ground
				VBB2_SPU_LO_c	//reference spu to vbb);
				);

	dspfreedata_all();

	cbitclose(	FG_TO_PULLUP, 
				VBB_TO_CAP );
	lwait ( 2 MSEC );

	vbb =	VBB_NOM; 
	apu12setcapload( GP_VBB_APU, APU12_FV, VBB_NOM+3 , APU12_30V, APU12_100MA, 4 , APU12_PIN_TO_VI );		// vbb=12V  
	sp100set ( GP_VCP_SPU, SP_FV, 7.2, SP_30V, SP_10MA );

	apu12set (GP_PU_APU, APU12_FV, 3.3, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	lwait(4 MS );	//wait for LOGIC to load data from EEPROM to avoid conflicts.   was 35

	mclkchannel( MCLK_CHLOFF, "GROUP%d, GROUP%d", GP_FF1_QMS, GP_QMS );

	qmsset( GP_QMS, QMS_5V, QMS_10KHZ );

	/////////////////////////////////////////////////////////////////////////		
	//										  ____D3_nFAULT	Scan SDO	(old: FG)
	//										 | ___D2_FG		Scan SDI	(old: OUTC)
	//										 || __D1_SPD	Scan CLK	(old: SPD)	
	//					 					 ||| _D0_BRAKE	Scan EN		(old: OUTB)			
	//					 					 ||||
	////dssforce	( DRV0_15,   "xxxx xx1x xxxx xx1x" );		//wake the part up
	////dssforce	( DRV16_31,  "xxxx xx1x xxxx xx1x" );		//wake the part up	
	////lwait ( 2500 );	//pause despikes nFLT
	
	//apu12setcapload( GP_FF1_APU, APU_FV, 4.3, APU_10V, APU_10MA, 2, PIN_TO_VI );		// why exactly?  read ext???
	
	lwait(4 MS );	//wait for LOGIC to load data from EEPROM to avoid conflicts.  was 35


	if (location == PROBETEST && probepass == PREBAKE) 
	{

		DSIndex+=23;
		SetSubTestNumber( SubTestNmbr[DSIndex] );

		FOR_EACH_SITE( site )
			payload[site] = TEST_CNTRL_UNLOCK_CODE;
		serial_write( TEST_CNTRL_UNLOCK, payload, 2 );

		FOR_EACH_SITE( site )
			payload[site] = TESTMODE_ENABLE ;
		serial_write( TEST_CNTRL_1, payload, 2 );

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
			payload[site] = 0x0;	//22 bits of 0s
		serial_write( EE_DATA_IN, payload, 3 );

		FOR_EACH_SITE( site )
			payload[site] = 0x0C00;		//for AB DSC, to disable open drains
		serial_write( 0xA9, payload, 3 );

		//AVC-4 : Erase the entire eeprom.
		EE_Block_Erase( EE_BLOCK_ALL, 3, CP_SEQ);

		dspwhereat( EE_CP_CHECK, 1, 750, 0.5 );
		groupgetresults( start, NUM_SITES);

		dspwhereat( EE_CP_CHECK, 1500, 750, 0.5 );
		groupgetresults( stop, NUM_SITES);

		//AVC-3 : Log EEPROM CP HW pulse amplitude and width
		FOR_EACH_SITE( site )
		{
			msLogResult( site, DSIndex, (stop[site].value-start[site].value)/100);
		}
		DSIndex++;
		SetSubTestNumber( SubTestNmbr[DSIndex] );

		dspaverage(EE_CP_CHECK, 500, 700);
		groupgetresults	(CP_pulse_peak, NUM_SITES);
		msLogResultAll( DSIndex++, 		CP_pulse_peak );
		if(fastBin()) return( msSiteStat( MS_ALL ) );

		FOR_EACH_SITE( site )
			payload[site] = 0;
		serial_write( TEST_MUX, payload, 2 );

		//AVC-5 : Write/Erase the entire EEPROM (4X)
		FOR_EACH_SITE( site )		
			payload[site] = 0xFFFFFF;

		EE_Block_Program( EE_BLOCK_ALL, payload, 3 );
		EE_Block_Erase( EE_BLOCK_ALL, 3);
		EE_Block_Program( EE_BLOCK_ALL, payload, 3 );
		EE_Block_Erase( EE_BLOCK_ALL, 3);
		EE_Block_Program( EE_BLOCK_ALL, payload, 3 );
		EE_Block_Erase( EE_BLOCK_ALL, 3);
		EE_Block_Program( EE_BLOCK_ALL, payload, 3 );

		EE_Block_Erase( EE_BLOCK_ALL, 3);
		EE_Block_Erase( EE_BLOCK_ALL, 3);

		//AVC-7/8: Write/read checkerboard & inverse checkerboard
		checkerboard( DSIndex, 0x2AAAAA, 0x155555 );

		EE_Block_Erase( EE_BLOCK_ODD, 3);
		EE_Block_Erase( EE_BLOCK_EVEN, 3);


		sp100setcapload( GP_VBB_SPU, SP_FV, 0, SP_100V, SP_100MA, 5 );
		lwait(8 MSEC);
		apu12setcapload( GP_VBB_APU, APU12_FV, VBB_NOM, APU12_30V, APU12_100MA, 4 , APU12_PIN_TO_VI );		// vbb=12V  
		lwait(8 MSEC);
	}
	else if (location == PROBETEST && probepass == POSTBAKE) 
	{

		FOR_EACH_SITE( site )
			payload[site] = TEST_CNTRL_UNLOCK_CODE;
		serial_write( TEST_CNTRL_UNLOCK, payload, 2 );


		FOR_EACH_SITE( site )
			payload[site] = TESTMODE_ENABLE;	// | ECC_ENABLE;
		serial_write( TEST_CNTRL_1, payload, 2 );

		FOR_EACH_SITE( site )
		{
			payload[site] = ECC_DISABLE | TWO_BYTE;// | THREE_BYTE;// | NOCLEAR_EE_CNTL_ONSTARTBIT;
		}
		serial_write( I2C_CNTRL, payload, 2 );

		//AVC-14 Read PTEST, EETEST values
		Read_Serial( EE_DEVICE_INFO_3, 2 );		

		FOR_EACH_SITE( site )
			payload[site] = ECC_DISABLE | THREE_BYTE;// | NOCLEAR_EE_CNTL_ONSTARTBIT;
		serial_write( I2C_CNTRL, payload, 2 );


		//AVC-15 Read postbake pattern (all 1) with margin high
		FOR_EACH_SITE( site )
			payload[site] = EE_TM_VREAD_High;
		serial_write( EE_ADD_MODE, payload, 3 );


		FOR_EACH_SITE( site )
		{

			eeprom_data[site].ptest	= (EE_return_data[site] & 0xF000) >> 12;	
			eeprom_data[site].etest	= (EE_return_data[site] & 0x0E00) >> 9;	

			//procced with endurance check (first postbake test)
			if(eeprom_data[site].ptest == 15 && eeprom_data[site].etest == 7)
				endurance_check[site]=1;
			//die previously passed endurance and may be retested without retest of endurance testing (multipass of reject)
			else if(eeprom_data[site].ptest == 0 && eeprom_data[site].etest == 1)
				endurance_check[site]=0;
			//die previously passed endurance and may be retested without retest of endurance testing (multipass of bin1)
			else if(eeprom_data[site].ptest == 1 && eeprom_data[site].etest == 1)
				endurance_check[site]=0;
			//wrong program selected
			else
				endurance_check[site]=-1;

			msLogResult(site, DSIndex, eeprom_data[site].ptest );
			msLogResult(site, DSIndex+1, eeprom_data[site].etest );
			//msLogResult(site, DSIndex+22, endurance_check[site] );
		}
		DSIndex+=2;
		SetSubTestNumber(SubTestNmbr[DSIndex]);
		if(fastBin()) return( msSiteStat( MS_ALL ) );

		DSIndex+=20;
		SetSubTestNumber(SubTestNmbr[DSIndex]);

		FOR_EACH_SITE( site )
			msLogResult(site, DSIndex, endurance_check[site] );
		
		DSIndex+=35;
		SetSubTestNumber(SubTestNmbr[DSIndex]);
		if(fastBin()) return( msSiteStat( MS_ALL ) );

		FOR_EACH_SITE( site )
		{
			if(endurance_check[site]) 
			{
				read_serial_all( READ_16 );		

				for( i=0; i<EEPROM_REGs; i++ )
				{	
					if (i==3)
						datalog = (eeprom_data[site].Register_data[i] &  0x3FF01F) - 0x3FF01F;			//skip ptest and etest registers
					else
						datalog = (eeprom_data[site].Register_data[i] &  0x3FFFFF) - 0x3FFFFF;	
						
					msLogResult(site, DSIndex+i, datalog );
				}
				
			}
		}
		DSIndex+=EEPROM_REGs;
		SetSubTestNumber(SubTestNmbr[DSIndex]);
		if(fastBin()) return( msSiteStat( MS_ALL ) );

	}



	if ( GetUserSwitch( GP1 ))		//if trim is enabled
	{
		
		//AVC-29 - read back die level ID's and any probe trimmed values.  Store in software.
		//Datalog X/Y coordinates, probe lot number & wafer number.
		read_die_info(DSIndex);	

		FOR_EACH_SITE( site )
			payload[site] = TEST_CNTRL_UNLOCK_CODE;
		serial_write( TEST_CNTRL_UNLOCK, payload, 2 );

		FOR_EACH_SITE( site )
			payload[site] = TESTMODE_ENABLE ;
		serial_write( TEST_CNTRL_1, payload, 2 );

		FOR_EACH_SITE( site )
			payload[site] = UNLOCK_TRIM_WRITE;
		serial_write( TRIM_UNLOCK, payload, 2 );

		FOR_EACH_SITE( site )
			payload[site] = ECC_DISABLE | THREE_BYTE;// | NOCLEAR_EE_CNTL_ONSTARTBIT;
		serial_write( I2C_CNTRL, payload, 2 );

		//resend unlock trim write, size set to 3
		FOR_EACH_SITE( site )
			payload[site] = UNLOCK_TRIM_WRITE;
		serial_write( TRIM_UNLOCK, payload, 3 );

		//EE_Block_Erase( EE_BLOCK_ALL, 3);
		//EE_Block_Erase( EE_BLOCK_ALL, 3);
		EE_Erase(0, DSS_SEQ);
		EE_Erase(4, DSS_SEQ);
		EE_Erase(7, DSS_SEQ);
		EE_Erase(8, DSS_SEQ);
		EE_Erase(9, DSS_SEQ);
		EE_Erase(10, DSS_SEQ);
		EE_Erase(11, DSS_SEQ);
		EE_Erase(12, DSS_SEQ);
		EE_Erase(13, DSS_SEQ);
		EE_Erase(14, DSS_SEQ);
		EE_Erase(15, DSS_SEQ);


		FOR_EACH_SITE( site )
		{
			if(GetUserSwitch( GP1 )&& eeprom_data[site].test_inserts<15)
				eeprom_data[site].test_inserts++;
			
			payload[site] = (eeprom_data[site].wafer_number << 6 | eeprom_data[site].eeprom_rev |eeprom_data[site].test_inserts << 12);
		}
		EE_Program( 0, payload, 3, DSS_SEQ );

		if(fastBin()) return( msSiteStat( MS_ALL ) );

	}	


	if ( !GetUserSwitch(GP1) && (limits == CI_LIMITS))
	{
		read_die_info(DSIndex);	
		if(fastBin()) return( msSiteStat( MS_ALL ) );

		DSIndex+= 98;	
		SetSubTestNumber(SubTestNmbr[DSIndex]);
		EE_verify_CI( DSIndex );
		if(fastBin()) return( msSiteStat( MS_ALL ) );
	}

	if (limits == FT_LIMITS && temperature == ROOM) //EEProm Die Info for Ambient FT Reduced Pass
	{
			read_die_info(DSIndex);	
		if(fastBin()) return( msSiteStat( MS_ALL ) );
	}

	////apu12setcapload( GP_NFLT_APU , APU_FV, 0.0, APU_10V, APU_10MA, 2, PIN_TO_VI );
	////lwait( 1 MS );
	////apu12set( GP_NFLT_APU , APU_OFF, 0.0, APU_10V, APU_10MA, PIN_TO_VI );

	// FG(SDA) pullup disconnect
	apu12set (GP_PU_APU, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	lwait(1 MSEC);

	cbitopen(FG_TO_PULLUP );

	dssforcems (DSS_ALL_ACTIVE_SITES, "---- ----");

	sp100set( GP_VCP_SPU, SP_OFF, 7.2, SP_30V, SP_10MA );
	lwait ( 1 MSEC);
	apu12setcapload( GP_VBB_APU, APU12_FV, 0.0 , APU12_30V, APU12_100MA, 4 , APU12_PIN_TO_VI );
	apu12set( GP_VBB_APU, APU12_OFF, 0.0 , APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	lwait( 1 MS );

	cbitopen( VBB_TO_CAP );
	qmsset( GP_QMS, QMS_OFF, QMS_10KHZ );

	mbits.set( VBB1_APU_o,
				//FF1_APU_o,
				FF1_QMS_o,
				PWM_DCHAN_o,
				FG_DCHAN_o,
				PULLUP_APU_o,

				VCP_SPU_o,
				_SPUB_GND_o,		//dis spu low side from ground
				VBB2_SPU_LO_o	//reference spu to vbb);

				);
	lwait(2 MSEC);

	eeprom_check_test_time = ltime(0);

    return( msSiteStat( MS_ALL ) ); // Return w/status
} // END_ETS_PRGFLOW_FUNC

void	checkerboard( int &ds_idx, unsigned long int even_data, unsigned long int odd_data )
{
	unsigned long int datalog[NUM_SITES];
	int	site, i;



	//write checkerboard
	FOR_EACH_SITE( site )
	{
		payload[site] = even_data;
	}
	EE_Block_Program( EE_BLOCK_EVEN, payload, 3 );

	FOR_EACH_SITE( site )
	{
		payload[site] = odd_data;
	}
	EE_Block_Program( EE_BLOCK_ODD, payload, 3 );

	//read checkerboard
	read_serial_all( READ_16 );

	for( i=0; i<EEPROM_REGs; i++ )
	{
		FOR_EACH_SITE(site)
		{
			if( i%2==0 )
				datalog[site] = eeprom_data[site].Register_data[i] - even_data;
			else
				datalog[site] = eeprom_data[site].Register_data[i]  - odd_data;

			if(datalog[site]!=0)
				datalog[site]=datalog[site];

			msLogResult(site, ds_idx, datalog[site] );
		}
		ds_idx++;
	}
	//ds_idx+=EEPROM_REGs;
	SetSubTestNumber(SubTestNmbr[ds_idx]);
	if fastBin() return;

	EE_Block_Erase( EE_BLOCK_ALL, 3);

	//write inverse checkerboard
	FOR_EACH_SITE( site )
	{
		payload[site] = even_data;
	}
	EE_Block_Program( EE_BLOCK_ODD, payload, 3 );

	FOR_EACH_SITE( site )
	{
		payload[site] = odd_data;
	}
	EE_Block_Program( EE_BLOCK_EVEN, payload, 3 );

	//read inverse checkerboard
	read_serial_all( READ_16 );

	for( i=0; i<EEPROM_REGs; i++ )
	{
		FOR_EACH_SITE(site)
		{
			if( i%2==0 )
				datalog[site] = eeprom_data[site].Register_data[i] - odd_data;
			else
				datalog[site] = eeprom_data[site].Register_data[i]  - even_data;

			msLogResult(site, ds_idx, datalog[site] );
		}
		ds_idx++;
	}
	//ds_idx+=EEPROM_REGs;
	SetSubTestNumber(SubTestNmbr[ds_idx]);
	if fastBin() return;

}
void	EE_wc( int &ds_idx, unsigned long int data )
{
	unsigned long int datalog;
	int	site, i;

	FOR_EACH_SITE( site )
	{
		payload[site] = data;	//22 bits of 1s
	}

	EE_Block_Program( EE_BLOCK_ALL, payload, 3 );	//worst case pattern

	FOR_EACH_SITE( site )
	{
		payload[site] = EE_TM_VREAD_EXT;//?????????????
	}

	serial_write( EE_ADD_MODE, payload, 3 );

	read_serial_all( READ_16 );

	for( i=0; i<EEPROM_REGs; i++ )
	{

		FOR_EACH_SITE(site)
		{
			datalog = eeprom_data[site].Register_data[i] - data;
			msLogResult(site, ds_idx+i, datalog );
		}
	}
	ds_idx+=EEPROM_REGs;

	if fastBin()	return;
}

void EE_verify( int &ds_idx, unsigned long int data, unsigned long int margin )
{
	unsigned long int datalog;
	int	site, i;

	apu12setcapload( GP_VBB_APU, APU12_FV, 1.0, APU12_30V, APU12_100MA, 4, APU12_PIN_TO_VI );		
	lwait(8 MSEC);
	apu12setcapload( GP_VBB_APU, APU12_FV, VBB_NOM, APU12_30V, APU12_100MA, 4, APU12_PIN_TO_VI );		
	lwait(2 MSEC);

	FOR_EACH_SITE( site )
		payload[site] = TEST_CNTRL_UNLOCK_CODE;
	serial_write( TEST_CNTRL_UNLOCK, payload, 2 );

	FOR_EACH_SITE( site )
		payload[site] = TESTMODE_ENABLE;
	serial_write( TEST_CNTRL_1, payload, 2 );

	FOR_EACH_SITE( site )
		payload[site] = margin;
	serial_write( EE_ADD_MODE, payload, 3 );

	FOR_EACH_SITE( site )
	{
		payload[site] = /*ECC_DISABLE | */THREE_BYTE;
	}
	serial_write( I2C_CNTRL, payload, 2 );

	FOR_EACH_SITE( site )
		for( i=0; i<EEPROM_REGs; i++ )
		{
			eeprom_data[site].Register_data[i] = add_ham( data );
			eeprom_data[site].Register_data_compare[i] = eeprom_data[site].Register_data[i];
		}
	read_serial_all( READ_16 );		// now read 32

	FOR_EACH_SITE(site)
		for( i=0; i<EEPROM_REGs; i++ )
		{	
			datalog = eeprom_data[site].Register_data_compare[i] - eeprom_data[site].Register_data[i];
			if (i==4)
				datalog = eeprom_data[site].Register_data[i] - eeprom_data[site].Register_data_compare[i];
			msLogResult(site, ds_idx+i, datalog );	//EE_CHECK_Read_Erase_Reg_0..., 
		}
	
	ds_idx+=EEPROM_REGs;
	if fastBin() return ;

	//AVC-31 : Write back pertinent data (die level ID's, any probe (or room FT) trimmed values)
	FOR_EACH_SITE( site )
	{
		eeprom_data[site].Register_data[0] = (eeprom_data[site].wafer_number << 6 | eeprom_data[site].eeprom_rev |eeprom_data[site].test_inserts << 12);  
		eeprom_data[site].Register_data[1] = (eeprom_data[site].X_loc_EE | eeprom_data[site].Y_loc_EE);		
		eeprom_data[site].Register_data[2] = (eeprom_data[site].probe_lot);		
		eeprom_data[site].Register_data[3] = (eeprom_data[site].last_op << 12 );

		eeprom_data[site].Register_data[7] = (eeprom_data[site].HS_Vds_sensor_trim | eeprom_data[site].LS_Vds_sensor_trim | eeprom_data[site].HS_slew_trim | eeprom_data[site].LS_slew_trim );
		eeprom_data[site].Register_data[8] = eeprom_data[site].TSD_trim;
		//eeprom_data[site].Register_data[4] = (eeprom_data[site].cas_num_int );  //Don't write this back here.  We may want to change the CAS #.  Write this in EE_program.cpp		
			//eeprom_data[site].Register_data[28] =  (eeprom_data[site].Iocl_gain_trim | eeprom_data[site].Iocl_offset_trim);
		eeprom_data[site].Register_data[15] =  (eeprom_data[site].Ibias_trim | eeprom_data[site].VBG_trim | eeprom_data[site].PLL_trim);
	}

	////FOR_EACH_SITE( site )	//!!!need this or can't write back
	////	payload[site] = TESTMODE_ENABLE | TWO_BYTE | ECC_ENABLE;
	////serial_write( TEST_CNTRL_1, payload, 3 );

	////FOR_EACH_SITE( site )
	////	payload[site] = TEST_CNTRL_UNLOCK_CODE;
	////serial_write( TEST_CNTRL_UNLOCK, payload, 2 );

	////FOR_EACH_SITE( site )
	////{
	////	payload[site] = TESTMODE_ENABLE; 
	////}
	////serial_write( TEST_CNTRL_1, payload, 2 );

	////FOR_EACH_SITE( site )
	////{
	////	payload[site] = ECC_DISABLE | TWO_BYTE;
	////}
	////serial_write( I2C_CNTRL, payload, 2 );


	FOR_EACH_SITE( site )
		payload[site] = MUXA_EECP | MUXA_ENABLE;
	serial_write( TEST_MUX, payload, 2 );


	FOR_EACH_SITE( site )
		payload[site] = UNLOCK_TRIM_WRITE;
	serial_write( TRIM_UNLOCK, payload, 2 );
	lwait ( 1 MSEC );

	for( i=0; i<8; i++ )	//register 0 - 7, just the manufacturing data and probe's trim results	
	{
		FOR_EACH_SITE( site )
			payload[site] = eeprom_data[site].Register_data[i];
		EE_Program( i, payload, 2, DSS_SEQ );
	}

	//FOR_EACH_SITE( site )
	//	payload[site] = eeprom_data[site].Register_data[28];
	//EE_Program( 28, payload, 2, DSS_SEQ );

	////if ( temperature > ROOM )
	////{
	////	FOR_EACH_SITE( site )
	////		payload[site] = eeprom_data[site].Register_data[15];
	////	EE_Program( 15, payload, 2, DSS_SEQ );

	////	//if here @ room, then GP2=room trimming
	////	//and then we'll retrim so no need to write probe trim data back
	////}

	////FOR_EACH_SITE( site )
	////	payload[site] = TESTMODE_ENABLE | THREE_BYTE | ECC_DISABLE;
	////serial_write( TEST_CNTRL_1, payload, 2 );
	FOR_EACH_SITE( site )
	{
		payload[site] = TESTMODE_ENABLE; 
	}
	serial_write( TEST_CNTRL_1, payload, 2 );

	FOR_EACH_SITE( site )
	{
		payload[site] = ECC_DISABLE | THREE_BYTE;
	}
	serial_write( I2C_CNTRL, payload, 2 );


	FOR_EACH_SITE( site )
	{
		for( i=0; i<EEPROM_REGs; i++ )
		{
			eeprom_data[site].Register_data[i] = add_ham( eeprom_data[site].Register_data[i] );
			eeprom_data[site].Register_data_compare[i] = eeprom_data[site].Register_data[i];
		}
	}

	read_serial_all( READ_16 );
	//for debug

	////FOR_EACH_SITE( site )
	////	payload[site] = TESTMODE_ENABLE | TWO_BYTE | ECC_ENABLE;
	////serial_write( TEST_CNTRL_1, payload, 3 );

	FOR_EACH_SITE( site )
	{
		payload[site] = 0;
	}
	serial_write( I2C_CNTRL, payload, 2 );

	FOR_EACH_SITE(site)
		for( i=0; i<EEPROM_REGs; i++ )
		{	
			datalog = eeprom_data[site].Register_data_compare[i] - eeprom_data[site].Register_data[i];
			//msLogResult(site, DSIndex+i, datalog );
		}
		
	//DSIndex+=EEPROM_REGs;
	//if fastBin()	return( msSiteStat( MS_ALL ) );

	FOR_EACH_SITE( site )
		payload[site] = 0x0;
	serial_write( TEST_MUX, payload, 2 );

}
void read_die_info( int &ds_idx )
{
	//AVC-29 - read back die level ID's and any probe trimmed values.  Store in software.
	//Datalog X/Y coordinates, probe lot number & wafer number.
	int	site;

	FOR_EACH_SITE( site )
		payload[site] = TEST_CNTRL_UNLOCK_CODE;
	serial_write( TEST_CNTRL_UNLOCK, payload, 2 );


	FOR_EACH_SITE( site )
		payload[site] = TESTMODE_ENABLE;	// | ECC_ENABLE;
	serial_write( TEST_CNTRL_1, payload, 2 );

	FOR_EACH_SITE( site )
		payload[site] = ECC_DISABLE | THREE_BYTE;// | NOCLEAR_EE_CNTL_ONSTARTBIT;
	serial_write( I2C_CNTRL, payload, 2 );


	Read_Serial( EE_ANALOG_TRIM, 3 );		// Need to unlock to read or just write???  0x00BF 1 to unlock

	FOR_EACH_SITE( site )
	{
		eeprom_data[site].Ibias_trim	= EE_return_data[site] & 0x01E0;	
		eeprom_data[site].VBG_trim		= EE_return_data[site] & 0x001F;
		eeprom_data[site].PLL_trim		= EE_return_data[site] & 0x7E00;

		eeprom_data[site].Ibias_code		= (EE_return_data[site] & 0x01E0) >> 5;		

		if( eeprom_data[site].Ibias_code > 15 )		// 2^4=16
			eeprom_data[site].Ibias_code -= 32;

		eeprom_data[site].VBG_code		= (EE_return_data[site] & 0x001F);

		if( eeprom_data[site].VBG_code > 31 )		// 2^5=32
			eeprom_data[site].VBG_code -= 64;

		eeprom_data[site].PLL_code		= (EE_return_data[site] & 0x7E00) >> 9;

		if( eeprom_data[site].PLL_code > 63 )		// 2^6=64
			eeprom_data[site].PLL_code -= 128;

	}

	Read_Serial( EE_ANALOG_TRIM_2, 3 );		// Need to unlock to read or just write???  0x00BF 1 to unlock

	FOR_EACH_SITE( site )
	{
		eeprom_data[site].HS_Vds_sensor_trim	= EE_return_data[site] & 0x00F0;	
		eeprom_data[site].LS_Vds_sensor_trim	= EE_return_data[site] & 0x000F;
		eeprom_data[site].HS_slew_trim			= EE_return_data[site] & 0xF000;
		eeprom_data[site].LS_slew_trim			= EE_return_data[site] & 0x0F00;

		eeprom_data[site].HS_Vds_sensor_code		= (EE_return_data[site] & 0x00F0) >> 4;		

		if( eeprom_data[site].HS_Vds_sensor_code > 15 )		// 2^4=16
			eeprom_data[site].HS_Vds_sensor_code -= 32;

		eeprom_data[site].LS_Vds_sensor_code		= (EE_return_data[site] & 0x000F);

		if( eeprom_data[site].LS_Vds_sensor_code > 15 )		// 2^4=16
			eeprom_data[site].LS_Vds_sensor_code -= 32;

		eeprom_data[site].HS_slew_code		= (EE_return_data[site] & 0xF000) >> 12;		

		if( eeprom_data[site].HS_slew_code > 15 )		// 2^4=16
			eeprom_data[site].HS_slew_code -= 32;

		eeprom_data[site].LS_slew_code		= (EE_return_data[site] & 0x0F00) >> 8;

		if( eeprom_data[site].LS_slew_code > 31 )		// 2^4=16
			eeprom_data[site].LS_slew_code -= 32;

	}

	Read_Serial( EE_ANALOG_TRIM_3, 3 );		// Need to unlock to read or just write???  0x00BF 1 to unlock

	FOR_EACH_SITE( site )
	{
		eeprom_data[site].TSD_trim	= EE_return_data[site] & 0x0007;
		eeprom_data[site].TSD_code	= EE_return_data[site] & 0x0007;	

		if( eeprom_data[site].TSD_code > 7 )		// 2^3=8
			eeprom_data[site].TSD_code -= 8;

	}

	Read_Serial( 9, 3 );

	FOR_EACH_SITE( site )
		eeprom_data[site].Reg9	= EE_return_data[site] & 0xFFFF;

	Read_Serial( 10, 3 );

	FOR_EACH_SITE( site )
		eeprom_data[site].Reg10	= EE_return_data[site] & 0xFFFF;

	Read_Serial( 11, 3 );

	FOR_EACH_SITE( site )
		eeprom_data[site].Reg11	= EE_return_data[site] & 0xFFFF;

	Read_Serial( 12, 3 );

	FOR_EACH_SITE( site )
		eeprom_data[site].Reg12	= EE_return_data[site] & 0xFFFF;

	Read_Serial( 13, 3 );

	FOR_EACH_SITE( site )
		eeprom_data[site].Reg13	= EE_return_data[site] & 0xFFFF;

	Read_Serial( 14, 3 );

	FOR_EACH_SITE( site )
		eeprom_data[site].Reg14	= EE_return_data[site] & 0xFFFF;

	Read_Serial( 15, 3 );

	FOR_EACH_SITE( site )
		eeprom_data[site].Reg15	= EE_return_data[site] & 0xFFFF;

	//read serial number
	Read_Serial( 5, 3 );		// Need to unlock to read or just write???  0x00BF 1 to unlock

	FOR_EACH_SITE( site )
	{
		eeprom_data[site].serial_counter = EE_return_data[site] & 0x0FFF;
		//eeprom_data[site].TSD_code	= EE_return_data[site] & 0x0007;	

		//if( eeprom_data[site].TSD_code > 7 )		// 2^3=8
		//	eeprom_data[site].TSD_code -= 8;

	}

	// *******************************************************************************************************
	// *******************************************************************************************************

	Read_Serial( EE_DEVICE_INFO_0, 3 );			// reg 0 wafer num		11:6 2^6=64 in binary

	FOR_EACH_SITE( site )
	{
		eeprom_data[site].wafer_reg0	= EE_return_data[site] & 0xFFFF;	// 

		eeprom_data[site].wafer_number	= (eeprom_data[site].wafer_reg0 & 0x0FC0) >> 6;      
		eeprom_data[site].eeprom_rev	= (eeprom_data[site].wafer_reg0 & 0x003F);      
		eeprom_data[site].test_inserts	= (eeprom_data[site].wafer_reg0 & 0xF000) >> 12 ;      
	}
	// *******************************************************************************************************
	// *******************************************************************************************************

	Read_Serial( EE_DEVICE_INFO_1, 3 );			// reg 1  y x coordinates 

	FOR_EACH_SITE( site )
	{
		eeprom_data[site].wafer_reg1	= EE_return_data[site]	& 0xFFFF;	//  0xFFFF
		
		eeprom_data[site].X_loc_EE		= EE_return_data[site]	& 0x00FF;
		eeprom_data[site].Y_loc_EE		= EE_return_data[site]	& 0xFF00;

		eeprom_data[site].x_loc_int		= EE_return_data[site]	& 0x00FF;
		eeprom_data[site].y_loc_int		= (EE_return_data[site]	& 0xFF00) >> 8;
	}

    FOR_EACH_SITE(site)
		msLogXYCoords(site, eeprom_data[site].x_loc_int, eeprom_data[site].y_loc_int);

	// *******************************************************************************************************
	// *******************************************************************************************************

	Read_Serial( EE_DEVICE_INFO_2, 3 );			// reg 2 probe lot 3rd-7th digits  

	FOR_EACH_SITE( site )
	{
		eeprom_data[site].wafer_reg2	= EE_return_data[site] & 0xFFFF;		// 2^16=65536
		eeprom_data[site].probe_lot	= (eeprom_data[site].wafer_reg2 & 0xFFFF);	// How encoded???
	}
	// *******************************************************************************************************
	// *******************************************************************************************************

	Read_Serial( EE_DEVICE_INFO_3, 3 );			// reg 3 last operation ID ~ 15:12

	FOR_EACH_SITE( site )
	{
		eeprom_data[site].wafer_reg3	= EE_return_data[site] & 0xFFFF;		 
		eeprom_data[site].ptest	= (eeprom_data[site].wafer_reg3 & 0xF000) >> 12;		
		eeprom_data[site].etest	= (eeprom_data[site].wafer_reg3 & 0x0E00) >> 9;		
	}
	// *******************************************************************************************************
	// *******************************************************************************************************

	Read_Serial( EE_DEVICE_INFO_4, 3 );			// reg 4 CAS/ cust ID

	FOR_EACH_SITE( site )
	{
		eeprom_data[site].wafer_reg4	= EE_return_data[site] & 0xFFFF;		 
		eeprom_data[site].cas_num_int = eeprom_data[site].wafer_reg4 & 0xFFFF;			
	}
	// *******************************************************************************************************
	// *******************************************************************************************************

	FOR_EACH_SITE( site )										
	{
			
		msLogResult( site, ds_idx, eeprom_data[site].ptest );			
		msLogResult( site, ds_idx+1, eeprom_data[site].etest);	
		msLogResult( site, ds_idx+2, eeprom_data[site].cas_num_int );		
		msLogResult( site, ds_idx+3, eeprom_data[site].probe_lot );			
		msLogResult( site, ds_idx+4, eeprom_data[site].wafer_number);		
		msLogResult( site, ds_idx+5, eeprom_data[site].x_loc_int );
		msLogResult( site, ds_idx+6, eeprom_data[site].y_loc_int );
		msLogResult( site, ds_idx+7, eeprom_data[site].serial_counter );
		msLogResult( site, ds_idx+8, eeprom_data[site].PLL_code );
		msLogResult( site, ds_idx+9, eeprom_data[site].VBG_code );
		msLogResult( site, ds_idx+10, eeprom_data[site].Ibias_code );
		msLogResult( site, ds_idx+11, eeprom_data[site].HS_Vds_sensor_code );
		msLogResult( site, ds_idx+12, eeprom_data[site].LS_Vds_sensor_code );
		msLogResult( site, ds_idx+13, eeprom_data[site].HS_slew_code );
		msLogResult( site, ds_idx+14, eeprom_data[site].LS_slew_code );
		msLogResult( site, ds_idx+15, eeprom_data[site].TSD_code );
		msLogResult( site, ds_idx+16, eeprom_data[site].Reg9 );
		msLogResult( site, ds_idx+17, eeprom_data[site].Reg10 );
		msLogResult( site, ds_idx+18, eeprom_data[site].Reg11 );
		msLogResult( site, ds_idx+19, eeprom_data[site].Reg12 );
		msLogResult( site, ds_idx+20, eeprom_data[site].Reg13 );
		msLogResult( site, ds_idx+21, eeprom_data[site].Reg14 );
		//msLogResult( site, ds_idx+22, eeprom_data[site].Reg15 );
	}	
	ds_idx+=22;
	SetSubTestNumber(SubTestNmbr[ds_idx]);
	
	//////Log previously store Iocl params above, but keep as zero's so we can re-trim, hot or room. (cold flow doesn't get here)
	////if ((temperature > ROOM) && (limits != CI_LIMITS))
	////{
	////	FOR_EACH_SITE(site)
	////	{
	////		eeprom_data[site].Iocl_gain_trim = 0x00;
	////		eeprom_data[site].Iocl_offset_trim = 0x00;

	////		eeprom_data[site].Iocl_gain_code = 0x00;
	////		eeprom_data[site].Iocl_offset_code = 0x00;
	////	}
	////}
	////if ((temperature == ROOM) && GetUserSwitch(ROOM_FT_TRIM_GP1) && (limits != CI_LIMITS))
	////{
	////	FOR_EACH_SITE(site)
	////	{
	////		eeprom_data[site].Iocl_gain_trim = 0x00;
	////		eeprom_data[site].Iocl_offset_trim = 0x00;

	////		eeprom_data[site].Iocl_gain_code = 0x00;
	////		eeprom_data[site].Iocl_offset_code = 0x00;
	////	}
	////}
	//below changed 7.19
	//if ((temperature == ROOM) && GetUserSwitch(ROOM_FT_TRIM_GP1) && (limits != CI_LIMITS))	//...then we're going to retrim, so keep these empty
	//{
	//	FOR_EACH_SITE(site)
	//	{
	//		eeprom_data[site].Ibias_trim	= 0x00;	
	//		eeprom_data[site].VBG_trim		= 0x00;
	//		eeprom_data[site].PLL_trim		= 0x00;

	//		eeprom_data[site].Ibias_code	= 0x00;		
	//		eeprom_data[site].VBG_code		= 0x00;
	//		eeprom_data[site].PLL_code		= 0x00;		
	//	}
	//}
	//...else at hot, rewrite these codes to the eeproms.
	if fastBin() return;

}
void EE_verify_CI( int &ds_idx )
{
	//unsigned long int datalog, margin_low[NUM_SITES][EEPROM_REGs], margin_high[NUM_SITES][EEPROM_REGs];

	int	site;

	//set to 3 BYTE words
	////FOR_EACH_SITE( site )
	////{
	////	payload[site] = TESTMODE_ENABLE | THREE_BYTE | ECC_DISABLE;
	////}
	FOR_EACH_SITE( site )
	{
		payload[site] = ECC_DISABLE | THREE_BYTE;
	}
	serial_write( I2C_CNTRL, payload, 2 );


	serial_write( TEST_CNTRL_1, payload, 2 );

	FOR_EACH_SITE( site )
	{
		payload[site] = EE_TM_VREAD_Low;
	}

	serial_write( EE_ADD_MODE, payload, 3 );

	read_serial_all( READ_16 );

	////for( i=0; i<EEPROM_REGs; i++ )
	////{

	////	FOR_EACH_SITE(site)
	////	{
	////		datalog = eeprom_data[site].Register_data[i];
	////		margin_low[site][i] = datalog;
	////		msLogResult(site, ds_idx+i, datalog );	//15.203	EE_CHECK_Margin_Low_Reg_0
	////	}
	////}
	ds_idx+=EEPROM_REGs;
	SetSubTestNumber(SubTestNmbr[ds_idx]);
	if fastBin() return;

	FOR_EACH_SITE( site )
	{
		payload[site] = EE_TM_VREAD_EXT;
		//payload[site] = EE_TM_VREAD_Low;
		//payload[site] = EE_TM_VREAD_High;
	}

	serial_write( EE_ADD_MODE, payload, 3 );

	read_serial_all( READ_16 );

	////for( i=0; i<EEPROM_REGs; i++ )
	////{
	////	FOR_EACH_SITE(site)
	////	{
	////		datalog = eeprom_data[site].Register_data[i];
	////		margin_high[site][i] = datalog;
	////		msLogResult(site, ds_idx+i, datalog );	//15.235	EE_CHECK_Margin_High_Reg_0
	////	}
	////}
	ds_idx+=EEPROM_REGs;
	SetSubTestNumber(SubTestNmbr[ds_idx]);

	////for( i=0; i<EEPROM_REGs; i++ )
	////{
	////	FOR_EACH_SITE(site)
	////	{
	////		datalog = margin_low[site][i] - margin_high[site][i];
	////		msLogResult(site, ds_idx+i, datalog );	//15.267	EE_CHECK_Margin_Delta_Reg_0

	////	}
	////}
	ds_idx+=EEPROM_REGs;
	SetSubTestNumber(SubTestNmbr[ds_idx]);
	if fastBin()	return;

}

void read_probe_info( int &ds_idx )
{
	int	site;

///*	FOR_EACH_SITE( site )
//	{
//		payload[site] = TESTMODE_ENABLE | ECC_DISABLE;
//	}
//	serial_write( TEST_CNTRL_1, payload, 2 );	*/		

	FOR_EACH_SITE( site )									
		payload[site] = TESTMODE_ENABLE;
	serial_write( TEST_CNTRL_1, payload, 2 );

	FOR_EACH_SITE( site )
	{
		payload[site] = ECC_DISABLE;
	}
	serial_write( I2C_CNTRL, payload, 2 );

	// **************************************************************************************************************
	Read_Serial( EE_DEVICE_INFO_1, 2 );			// reg 0 wafer num		11:6 2^6=64 in binary

	FOR_EACH_SITE( site )
	{
		eeprom_data[site].wafer_reg0	= EE_return_data[site] & 0xFFFF;	// 

		eeprom_data[site].wafer_number	= (eeprom_data[site].wafer_reg0 & 0x0FC0) >> 6;      
		eeprom_data[site].eeprom_rev	= (eeprom_data[site].wafer_reg0 & 0x003F);      
		eeprom_data[site].test_inserts	= (eeprom_data[site].wafer_reg0 & 0xF000) >> 12 ;      
	}
	// *******************************************************************************************************
	// *******************************************************************************************************

	Read_Serial( EE_DEVICE_INFO_2, 2 );			// reg 1  y x coordinates 

	FOR_EACH_SITE( site )
	{
		eeprom_data[site].wafer_reg1	= EE_return_data[site] & 0xFFFF;	//  0xFFFF
		
		eeprom_data[site].X_loc_EE		= EE_return_data[site] & 0x00FF;
		eeprom_data[site].Y_loc_EE		= EE_return_data[site] & 0xFF00;

		eeprom_data[site].x_loc_int		= EE_return_data[site] & 0x00FF;
		eeprom_data[site].y_loc_int		= (EE_return_data[site] & 0xFF00) >> 8;
	}
	// *******************************************************************************************************
	// *******************************************************************************************************

	Read_Serial( EE_DEVICE_INFO_3, 2 );			// reg 2 probe lot 3rd-7th digits  

	FOR_EACH_SITE( site )
	{
		eeprom_data[site].wafer_reg2	= EE_return_data[site] & 0xFFFF;		// 2^16=65536

		eeprom_data[site].probe_lot	= (eeprom_data[site].wafer_reg2 & 0xFFFF);	// How encoded???
	}
	// *******************************************************************************************************
	// *******************************************************************************************************

	Read_Serial( EE_DEVICE_INFO_4, 2 );			// reg 3 last operation ID ~ 15:12

	FOR_EACH_SITE( site )
	{
		eeprom_data[site].wafer_reg3	= EE_return_data[site] & 0xFFFF;		 

		eeprom_data[site].last_op	= (eeprom_data[site].wafer_reg3 & 0xF000) >> 12;		
	}
	// *******************************************************************************************************
	// *******************************************************************************************************

	Read_Serial( EE_DEVICE_INFO_5, 2 );			// reg 4 CAS/ cust ID

	FOR_EACH_SITE( site )
	{
		eeprom_data[site].wafer_reg4	= EE_return_data[site] & 0xFFFF;		 

		eeprom_data[site].cas_num_int = eeprom_data[site].wafer_reg4 & 0xFFFF;			
	}
	// *************************************************************************************************************/

	FOR_EACH_SITE( site )
	{
		msLogResult( site, ds_idx,	 eeprom_data[site].probe_lot );			
		msLogResult( site, ds_idx+1, eeprom_data[site].wafer_number);		
		msLogResult( site, ds_idx+2, eeprom_data[site].x_loc_int );
		msLogResult( site, ds_idx+3, eeprom_data[site].y_loc_int );
	}	
	ds_idx+=4;
	SetSubTestNumber(SubTestNmbr[ds_idx]);
}
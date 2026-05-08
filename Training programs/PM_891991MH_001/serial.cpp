#include	"includes.h"

/*==========================================================================
FUNCTION:		load_serial()
				
DESCRIPTION		writes a word to the serial buss
===========================================================================*/
void Test_Mode_Key()
{
	mcurun( MCU_NOANALOG, "TestModeKey" );
}
/*==========================================================================
FUNCTION:		load_serial()
				
DESCRIPTION		writes a word to the serial buss
===========================================================================*/
void load_serial( unsigned long int payload [], char* analog_seq, bool Initial_Write )	// write to serial register
{
	int				i=0, site,
					length;

	INT64			wData[NUM_SITES][50];

	length = 16;
	
	FOR_EACH_SITE( site )
	{
		for (i=0; i<length; i++)
		{	
			wData[site][i]	= (payload[site] & (int)pow(2, double(length-1-i)))>>(length-1-i);
		}
	}

	FOR_EACH_SITE(site)
	{		// always writing to all pins is actually needed
		if( Initial_Write )
			dpinvecblockwrite( DP3_SDI, "load_serial_16_5V", DPIN_DRVDATA, 2, length, wData[site], site );	//forced to 5V logic level for 'unknown' state of die		
		else
			dpinvecblockwrite( DP3_SDI, "load_serial_16", DPIN_DRVDATA, 2, length, wData[site], site );		//uses VIO as logic level as set by CAS
	}
	
	if( Initial_Write )
		mcurun( analog_seq, "load_serial_16_5V" );	//forced to 5V logic level for 'unknown' state of die
	else
		mcurun( analog_seq, "load_serial_16" );		//uses VIO as logic level as set by CAS
	
}
/*==========================================================================
FUNCTION:		mask_all_faults()
				
DESCRIPTION		writes a word to the serial buss
===========================================================================*/
void mask_all_faults()
{
	mcurun( MCU_NOANALOG, "mask_all_faults" );
}

/*==========================================================================
FUNCTION:		serial_write()
				
DESCRIPTION		writes a word to the serial buss
===========================================================================*/
void serial_write( unsigned long int reg_address, unsigned long int payload [], bool Testmode, char* analog_seq, bool Initial_Write )	// write to serial register
{
	unsigned long int full_payload [NUM_SITES];
	int	site, i;
	unsigned long int parity[NUM_SITES];

	int length = 16;

	FOR_EACH_SITE( site )
	{
		full_payload[site] = (reg_address << 11)| 0x400 | payload[site];	//0x400 is Write bit

		parity[site] = 0;
		for( i=0; i<length; i++  )
		{
			parity[site] ^= (full_payload[site] & (unsigned long int)pow(2.0, i)) >> i;
		}

		if( !Testmode )
			parity[site] ^= 0x1;	//switch from even parity for TestMode writes to odd parity for Customer writes

		full_payload[site] |= parity[site];

	}

	load_serial( full_payload, analog_seq, Initial_Write );	// write to serial register

}

/*==========================================================================
FUNCTION:		read_serial()
				
DESCRIPTION		writes a word to the serial buss
===========================================================================*/
void Read_Serial( unsigned long int address )	// write to serial register
{
	int				i=0, site,
					length,
					//dss_divider,
					capture_length;

	INT64	wData[NUM_SITES][50];
	INT64	rcvdata[NUM_SITES][25];

	//if( location == PACKAGETEST )
	//{
	//	//cbitclose( C34_SDO_to_QMS_DPIN_or_DPIN_via_BUFFER );	//don't flip this here, it wastes lot of test time
	//	dss_divider = (int)(MASTER_CLOCK_FREQ_50MHZ/(FREQ_10MHZ /*FREQ_5MHZ*/));
	//	dpinperiod( dss_divider );
	//}
	//else if( (location == PROBETEST) && (PrbHardSelect==DIRECTDOCK_2637) )
	//{
	//	//cbitclose( C34_SDO_to_QMS_DPIN_or_DPIN_via_BUFFER );	//don't flip this here, it wastes lot of test time
	//	dss_divider = (int)(MASTER_CLOCK_FREQ_50MHZ/(FREQ_5MHZ /*FREQ_5MHZ*/));
	//	dpinperiod( dss_divider );
	//}
	//else
	//{
	//	//cbitclose( C51_QMS_MUX );	//disconnect QMS from SDO
	//	dss_divider = (int)(MASTER_CLOCK_FREQ_50MHZ/(FREQ_1MHZ));
	//	dpinperiod( dss_divider );
	//}

	//lwait(500 );

	length = 16;	

	if( address != STATUS )
	{
		capture_length = 9;

		FOR_EACH_SITE( site )
		{
			for (i=0; i</*6*/length; i++)
			{	
				/*wData[site][i]	= (((address<<11)) & (int)pow(2, double(length-1-i)))>>(length-1-i);*/

				if( i < 6 )
					wData[site][i]	= (((address<<11)) & (int)pow(2, double(length-1-i)))>>(length-1-i);
				else if ( i < 15 )
					wData[site][i]	= 0;
				else
				{
					if ( address == DIAG_0 )
						wData[site][i]	= 0;
					else if ( address == DIAG_1 )
						wData[site][i]	= 1;
					else if ( address == DIAG_2 )
						wData[site][i]	= 1;
					else
						wData[site][i]	= 0;
				}

			}
		}

		FOR_EACH_SITE(site)
		{		// always writing to all pins is actually needed
			dpinvecblockwrite( DP3_SDI, "read_serial_16", DPIN_DRVDATA, 2, /*6*/length, wData[site], site );			
		}

		mcurun( MCU_NOANALOG, "read_serial_16" );	

		
	}
	else
	{
		capture_length = 15;

		mcurun( MCU_NOANALOG, "read_status_16" );
	}

	FOR_EACH_SITE(site)
	{		// always writing to all pins is actually needed
		dpingetcapturedata( DP4_SDO, DPIN_CAPTDATA, capture_length, rcvdata[site], site );

		part_data[site].register_readback = 0;

		for( i=capture_length; i>0; i-- )
			part_data[site].register_readback |= (rcvdata[site][i-1] << (capture_length-i));
	}




	//if( location == PACKAGETEST )
	//	cbitopen( C34_SDO_to_QMS_DPIN_or_DPIN_via_BUFFER );
	
	/*dss_divider = (int)(MASTER_CLOCK_FREQ_50MHZ/(FREQ_10MHZ));
	dpinperiod( dss_divider );*/




}

/*==========================================================================
FUNCTION:		read_serialx4()
				
DESCRIPTION		reads all 4 EEREAD registers in one pattern
===========================================================================*/
void Read_Serialx4( )	// write to serial register
{
	int				i=0, site,
					//dss_divider,
					capture_length = 32,
					shift[] = {  7,  6,  5,  4,  3,  2,  1,  0,
								15, 14, 13, 12, 11, 10,  9,  8,
								23, 22, 21, 20, 19, 18, 17, 16,
								31, 30, 29, 28, 27, 26, 25, 24 };

	INT64	rcvdata[NUM_SITES][32];

	//if( location == PACKAGETEST )
	//{
	//	//cbitclose( C34_SDO_to_QMS_DPIN_or_DPIN_via_BUFFER );	//don't flip this here, it wastes lot of test time
	//	dss_divider = (int)(MASTER_CLOCK_FREQ_50MHZ/(FREQ_10MHZ /*FREQ_5MHZ*/));
	//	dpinperiod( dss_divider );
	//}
	//else if( (location == PROBETEST) && (PrbHardSelect==DIRECTDOCK_2637) )
	//{
	//	//cbitclose( C34_SDO_to_QMS_DPIN_or_DPIN_via_BUFFER );	//don't flip this here, it wastes lot of test time
	//	dss_divider = (int)(MASTER_CLOCK_FREQ_50MHZ/(FREQ_5MHZ/*FREQ_5MHZ*/));
	//	dpinperiod( dss_divider );
	//}
	//else
	//{
	//	//cbitclose( C51_QMS_MUX );	//disconnect QMS from SDO
	//	dss_divider = (int)(MASTER_CLOCK_FREQ_50MHZ/(FREQ_1MHZ));
	//	dpinperiod( dss_divider );
	//}

	//lwait(500 );

	mcurun( MCU_NOANALOG, "read_serial_16x4" );	

	FOR_EACH_SITE(site)
	{		// always writing to all pins is actually needed
		dpingetcapturedata( DP4_SDO, DPIN_CAPTDATA, capture_length, rcvdata[site], site );

		part_data[site].register_readback = 0;

		for( i=0; i<capture_length; i++ )
			part_data[site].register_readback |= (rcvdata[site][i] << shift[i]);
	}

	//if( location == PACKAGETEST )
	//	cbitopen( C34_SDO_to_QMS_DPIN_or_DPIN_via_BUFFER );
	
	/*dss_divider = (int)(MASTER_CLOCK_FREQ_50MHZ/(FREQ_10MHZ));
	dpinperiod( dss_divider );*/
}
/*==========================================================================
FUNCTION:		read_serialx4x16()
				
DESCRIPTION		reads all 4 EEREAD registers in one pattern
===========================================================================*/
void Read_Serialx4x16( )	// write to serial register
{
	int				i=0, site, reg=0,
					capture_length = 32,
					shift[] = {  7,  6,  5,  4,  3,  2,  1,  0,
								15, 14, 13, 12, 11, 10,  9,  8,
								23, 22, 21, 20, 19, 18, 17, 16,
								31, 30, 29, 28, 27, 26, 25, 24 };

	INT64	rcvdata[NUM_SITES][32*23];

	mcurun( MCU_NOANALOG, "read_serial_16x4x16" );	

	FOR_EACH_SITE(site)
	{		
		dpingetcapturedata( DP4_SDO, DPIN_CAPTDATA, capture_length*23, rcvdata[site], site );

		lwait(3 MS);

		for( reg=0; reg<23;reg++)
		{
			part_data[site].register_readback = 0;
			for( i=0; i<capture_length; i++ )
			{
				part_data[site].register_readback |= (rcvdata[site][i+reg*capture_length] << shift[i]);
			}
			part_data[site].Register_data[reg] = part_data[site].register_readback;
		}
	}
}
#include	"includes.h"

/*==========================================================================
FUNCTION:		load_serial()
				
DESCRIPTION		writes a word to the serial buss
===========================================================================*/
void load_serial( unsigned long int payload [], int size, int seq )	// write to serial register
{
	int				i=0, site,
					length;

	unsigned int	wData1[125],
					wData2[125],
					bitmask,
					count = 0,
					write_length,
					data_offset,
					data[NUM_SITES],
					temp;

	double	period = (1/800E3)*1E9,	// 1250
			edge1 = 0.5*period,		// 625
			edge2 = period;	//doesn't matter for NR format				

	if( size == 2 )
		length = 24;	//16 data + 8 register address
	else if ( size == 3 )
		length = 32;	//24 data + 8 register address
	else if( size == -1 )
		length = 24;	//16 data + 8 register address
	else
		length = 1;

	data[0] = 0x0008;	//dchan 3						
	data[1] = 0x0800;	//dchan 11
	data[2] = 0x0008;	//dchan 19
	data[3] = 0x0800;	//dchan 27

	for (i=0; i<125; i++)
	{
		wData1[i]	= 0x0000;
		wData2[i]	= 0x0000;
	}

	FOR_EACH_SITE( site )								
	{
		count=0;
		for (i=0; i<length; i++)
		{	
			temp = payload[site] & (int)pow(2, double(length-1-i));

			if (temp > 0)
			{
				if( site == 0 || site == 1 )
				{
					wData1[count]	+= data[site];	//first while clock low
					wData1[count+1]	+= data[site];	//keep while clock high
				}
				
				if( site == 2 || site == 3 )
				{
					wData2[count]	+= data[site];
					wData2[count+1]	+= data[site];
				}
			}

			if( i == 7 || i == 15 || i==23)		//ack bits
			{					
				wData1[count+2]	+= 0;	//first while clock low
				wData1[count+3]	+= 0;	//keep while clock high

				wData2[count+2]	+= 0;
				wData2[count+3]	+= 0;
				
				count+=2;
			}
			count+=2;					// keep track of number of bits
		}
	}

	data_offset = 21;						
	write_length = count;	//should be 2byte=54 or 3byte=70
	//bitmask = 0x8888;
	bitmask = 0x0808;

	if(count>0)
	{

		if( size == 2 )
			vecselect	( WRITE_2BYTE, VEC_DEFAULT);
		else if (size == 3)
			vecselect	( WRITE_3BYTE, VEC_DEFAULT);
		else if (size == -1)
			vecselect	( WRITE_SPECIAL, VEC_DEFAULT);
		else return;


		vecblockwrite	( DRV0_15,  data_offset, count, wData1, bitmask, 0 );
		vecblockwrite	( DRV16_31,  data_offset, count, wData2, bitmask, 0 );

		tgtiming		( DSS_DRV, TG12, edge1, edge2 );
		tgtiming		( DSS_DRV, TG13, edge1, edge2 );
		tgtiming		( DSS_DRV, TG14, edge1, edge2 );
		tgtiming		( DSS_DRV, TG15, edge1, edge2 );

		if( seq == CP_SEQ )													
		{
			mclkchannel( MCLK_CH0, "GROUP%d", GP_FF1_QMS );		
			qmsadcmode	( GP_FF1_QMS, QMS_ADC16);
		}


		mclkstart		( MCLK_SGL,seq); 
		mclkstop		( );

		tgtiming		( DSS_DRV, TG12, TG_OFF, TG_OFF );
		tgtiming		( DSS_DRV, TG13, TG_OFF, TG_OFF );
		tgtiming		( DSS_DRV, TG14, TG_OFF, TG_OFF );
		tgtiming		( DSS_DRV, TG15, TG_OFF, TG_OFF );

		if( seq == CP_SEQ )
		{
			namearray( EE_CP_CHECK, NAMEARRAY_QMS_DSP, GP_FF1_QMS, 1 );
			mclkchannel( MCLK_CHLOFF, "GROUP%d", GP_FF1_QMS );		
			qmsadcmode	( GP_FF1_QMS, QMS_ADC_OFF);
		}	

	// NOTE: This  vecselect() call is very important! 
	// It is required to prevent DCHAN channels from being clocked
	// when making an mclkstart() call after this function. 
	// This disconnects the dchan pins from the clock and prevents any 
	// "pipeline" data from propagating out onto the DUT pins.
	// This bug has been reported and acknowledged by ETS.
	// but the DSS hardware is unlikely to be redesigned/repaired.
		vecselect	( DSS_NORM, VEC_NOINITIAL);

	}
}

/*==========================================================================
FUNCTION:		serial_write()
				
DESCRIPTION		writes a word to the serial buss
===========================================================================*/
void serial_write( unsigned long int reg_address, unsigned long int payload [], int size, int seq )	// write to serial register
{
	unsigned long int full_payload [NUM_SITES];
	int	site;

	FOR_EACH_SITE( site )
	{
		full_payload[site] = (reg_address << size*8) | payload[site];
	}
//rhyan//
	load_serial( full_payload, size, seq );	// write to serial register
//rhyan//
}
/*==========================================================================
FUNCTION:		EE_Program()
				
DESCRIPTION		writes a word to the serial buss
===========================================================================*/
void EE_Program( unsigned long int reg_address, unsigned long int payload [], int size, int seq )
{
	unsigned long int full_payload [NUM_SITES];
	int	site;

	//Load the Data In to the EE Data In Register
	FOR_EACH_SITE( site )
	{
		full_payload[site] = (EE_DATA_IN << size*8) | payload[site];					
	}
	load_serial( full_payload, size );	// write to serial register

	//Write the register address to the part
	FOR_EACH_SITE( site )
	{
		full_payload[site] = (EE_ADDRESS << size*8) | reg_address;		// 5 bit address???
	}
	load_serial( full_payload, size );	// write to serial register

	//Tell the part to program
	FOR_EACH_SITE( site )
	{
		full_payload[site] = (EE_CNTRL << size*8) | (EE_ENABLE | EE_PROGRAM);			
	}

	load_serial( full_payload, size, seq );	// write to serial register

	if( seq != CP_SEQ )
		lwait( 12 MS );	// was 15
}

/*==========================================================================
FUNCTION:		EE_Block_Program()
				
DESCRIPTION		writes a word to the serial buss
===========================================================================*/
void EE_Block_Program( unsigned long int mode, unsigned long int payload [], int size, int seq )
{
	unsigned long int full_payload [NUM_SITES];							
	int	site;

	//Load the Data In to the EE Data In Register
	FOR_EACH_SITE( site )
	{
		full_payload[site] = (EE_DATA_IN << size*8) | payload[site];
	}
	load_serial( full_payload, size );	// write to serial register

	//Write the register address to the part
	FOR_EACH_SITE( site )
	{
		full_payload[site] = (EE_ADD_MODE << size*8) | mode;
	}
	load_serial( full_payload, size );	// write to serial register

	//Tell the part to program
	FOR_EACH_SITE( site )
	{
		full_payload[site] = (EE_CNTRL << size*8) | (EE_ENABLE | EE_PROGRAM);
	}
	load_serial( full_payload, size, seq );	// write to serial register

	lwait( 12 MS );	// was 15
}
/*==========================================================================
FUNCTION:		EE_Erase()
				
DESCRIPTION		writes a word to the serial buss
===========================================================================*/
void EE_Erase( unsigned long int reg_address, int seq )
{
	unsigned long int full_payload [NUM_SITES];							
	int	site, size = 3;//2;

	//Load the Data In to the EE Data In Register
	FOR_EACH_SITE( site )
	{
		full_payload[site] = (EE_DATA_IN << size*8) | 0x0;
	}
	load_serial( full_payload, size );	// write to serial register

	//Write the register address to the part
	FOR_EACH_SITE( site )
	{
		//full_payload[site] = (EE_ADD_MODE << size*8) | reg_address;
		full_payload[site] = (EE_ADDRESS << size*8) | reg_address;
	}
	load_serial( full_payload, size );	// write to serial register

	//Tell the part to erase
	FOR_EACH_SITE( site )
	{
		full_payload[site] = (EE_CNTRL << size*8) | (EE_ENABLE | EE_ERASE);
	}
	load_serial( full_payload, size, seq );	// write to serial register

	lwait( 12 MS );	// was 15
}
/*==========================================================================
FUNCTION:		EE_Block_Erase()
				
DESCRIPTION		writes a word to the serial buss
===========================================================================*/
void EE_Block_Erase( unsigned long int mode, int size, int seq )
{
	unsigned long int full_payload [NUM_SITES];								
	int	site;

	//Load the Data In to the EE Data In Register
	FOR_EACH_SITE( site )
	{
		full_payload[site] = (EE_DATA_IN << size*8) | 0x0;
	}
	load_serial( full_payload, size );	// write to serial register

	//Write the register address to the part
	FOR_EACH_SITE( site )
	{
		full_payload[site] = (EE_ADD_MODE << size*8) | mode;
	}
	load_serial( full_payload, size );	// write to serial register

	//Tell the part to erase
	FOR_EACH_SITE( site )
	{
		full_payload[site] = (EE_CNTRL << size*8) | (EE_ENABLE | EE_ERASE);
	}
	load_serial( full_payload, size, seq );	// write to serial register

	lwait( 12 MS );		// Write Pulse  was 15

	// Clear voltage  but leave enabled?
	FOR_EACH_SITE( site )
	{
		full_payload[site] = (EE_CNTRL << size*8) | EE_ENABLE ;
	}
	load_serial( full_payload, size );	// write to serial register

}
/*==========================================================================
FUNCTION:		read_serial()
				
DESCRIPTION		reads a word from the serial buss
===========================================================================*/
void Read_Serial( unsigned long int address , int size )	// Read serial register					
{
	int				i=0, site,
					length,
					shift[] = { 3, 11, 3, 11 },														
					location[] = {	62,		64,		66,		68,		70,		72,		74,		76,			
									80,		82,		84,		86,		88,		90,		92,		94,
									98,		100,	102,	104,	106,	108,	110,	112 },		//offset by 1 negative due to vecblockread offset?
					start;

	unsigned int	wData1[24],
					wData2[24],
					bitmask,
					count = 0,
					write_length,
					data_offset,
					data[NUM_SITES],
					temp;

	unsigned int	data1[120], data2[120];

	double	period = (1/800E3)*1E9,
			edge1 = 0.5*period,
			edge2 = period,	//doesn't matter for NR format
			read_edge = 0.9*period;	

	length = 8;

	data[0] = 0x0008;	//dchan 3
	data[1] = 0x0800;	//dchan 11
	data[2] = 0x0008;	//dchan 19
	data[3] = 0x0800;	//dchan 27

	for (i=0; i<24; i++)
	{
		wData1[i]	= 0x0000;
		wData2[i]	= 0x0000;
	}

	FOR_EACH_SITE( site )
	{
		count=0;
		for (i=0; i<length; i++)
		{
			temp = address & (int)pow(2, double(length-1-i));

			if (temp > 0)
			{
				if( site == 0 || site == 1 )
				{
					wData1[count]	+= data[site];
					wData1[count+1]	+= data[site];
				}
				
				if( site == 2 || site == 3 )
				{
					wData2[count]	+= data[site];
					wData2[count+1]	+= data[site];
				}
			}
			count+=2;					// keep track of number of bits
		}
	}

	data_offset = 21;						
	write_length = count;	//should be 16
	bitmask = 0x0808;

	if( size == 2 )
		vecselect	( READ_2BYTE, VEC_DEFAULT);
	else if (size == 3)
		vecselect	( READ_3BYTE, VEC_DEFAULT);
	else return;

	vecblockwrite	( DRV0_15,  data_offset, count, wData1, bitmask, 0 );
	vecblockwrite	( DRV16_31,  data_offset, count, wData2, bitmask, 0 );

	tgtiming		( DSS_DRV, TG12, edge1, edge2 );
	tgtiming		( DSS_DRV, TG13, edge1, edge2 );
	tgtiming		( DSS_DRV, TG14, edge1, edge2 );
	tgtiming		( DSS_DRV, TG15, edge1, edge2 );

	tgtiming		( DSS_RCV, TGRCV0_3, read_edge, read_edge );
	tgtiming		( DSS_RCV, TGRCV4_7, read_edge, read_edge );
	tgtiming		( DSS_RCV, TGRCV8_11, read_edge, read_edge );
	tgtiming		( DSS_RCV, TGRCV12_15, read_edge, read_edge );
	tgtiming		( DSS_RCV, TGRCV16_19, read_edge, read_edge );
	tgtiming		( DSS_RCV, TGRCV20_23, read_edge, read_edge );
	tgtiming		( DSS_RCV, TGRCV24_27, read_edge, read_edge );
	tgtiming		( DSS_RCV, TGRCV28_31, read_edge, read_edge );

	mclkstart		( MCLK_SGL,DSS_SEQ); 
	mclkstop		( );

	tgtiming		( DSS_DRV, TG12, TG_OFF, TG_OFF );
	tgtiming		( DSS_DRV, TG13, TG_OFF, TG_OFF );
	tgtiming		( DSS_DRV, TG14, TG_OFF, TG_OFF );
	tgtiming		( DSS_DRV, TG15, TG_OFF, TG_OFF );

	tgtiming		( DSS_RCV, TGRCV0_3, TG_OFF, TG_OFF );
	tgtiming		( DSS_RCV, TGRCV4_7, TG_OFF, TG_OFF );
	tgtiming		( DSS_RCV, TGRCV8_11, TG_OFF, TG_OFF );
	tgtiming		( DSS_RCV, TGRCV12_15, TG_OFF, TG_OFF );
	tgtiming		( DSS_RCV, TGRCV16_19, TG_OFF, TG_OFF );
	tgtiming		( DSS_RCV, TGRCV20_23, TG_OFF, TG_OFF );
	tgtiming		( DSS_RCV, TGRCV24_27, TG_OFF, TG_OFF );
	tgtiming		( DSS_RCV, TGRCV28_31, TG_OFF, TG_OFF );

	if( size == 2 )
	{
		vecblockread(  RCV0_15, 1, 100, data1, 0x0808, 0 );	
		vecblockread(  RCV16_31, 1, 100, data2, 0x0808, 0 );
	}
	else if (size == 3)
	{
		vecblockread(  RCV0_15, 1, 118, data1, 0x0808, 0 );	
		vecblockread(  RCV16_31, 1, 118, data2, 0x0808, 0 );
	}
	else return;	

	FOR_EACH_SITE( site )
	{
		EE_return_data[site] = 0;

		if (size == 2)
			start = 0;
		else
			start = 2;	//only 22 bits in 3 byte read

		for( i = start; i<(size*8); i++ )
		{
			if( site == 0 || site == 1 )
			{
				EE_return_data[site] += ((data1[location[i]]&data[site])>>shift[site])*(int)pow( 2.0, (size*8-1)-i );
			}
			else
			{
				EE_return_data[site] += ((data2[location[i]]&data[site])>>shift[site])*(int)pow( 2.0, (size*8-1)-i );				
			}
		}
	}

	// NOTE: This  vecselect() call is very important! 
	// It is required to prevent DCHAN channels from being clocked
	// when making an mclkstart() call after this function. 
	// This disconnects the dchan pins from the clock and prevents any 
	// "pipeline" data from propagating out onto the DUT pins.
	// This bug has been reported and acknowledged by ETS.
	// but the DSS hardware is unlikely to be redesigned/repaired.
	vecselect	( DSS_NORM, VEC_NOINITIAL);
}
/*==========================================================================
FUNCTION:		read_serial_all( EE_TYPE type )
				
DESCRIPTION		reads all words from the serial buss
===========================================================================*/
void read_serial_all( EE_TYPE type )	// write to serial register
{
	int				i=0, site,
					length,
					shift[] = { 3, 11, 3, 11 },
					location[] = {					66,		68,		70,		72,		74,		76,
									80,		82,		84,		86,		88,		90,		92,		94,
									98,		100,	102,	104,	106,	108,	110,	112 },	//offset by 1 negative due to vecblockread offset?
					register_offset = 120,
					register_count;

	unsigned int	count = 0,
					data[NUM_SITES];

	unsigned int	data1[2000], data2[2000];

	double	period = (1/800E3)*1E9,
			edge1 = 0.5*period,
			edge2 = period,	//doesn't matter for NR format
			read_edge = 0.9*period;	

	length = 8;

	data[0] = 0x0008;	//dchan 3
	data[1] = 0x0800;	//dchan 11
	data[2] = 0x0008;	//dchan 19
	data[3] = 0x0800;	//dchan 27

	if( type == READ_16 )
		vecselect	( READ_ALL_32_EE_REGISTERS, VEC_DEFAULT);
	else if (type == COMPARE_CHECKERBOARD)
		vecselect	( READ_ALL_20_CHECKERBOARD, VEC_DEFAULT);
	else if (type == COMPARE_REVERSE_CHECKERBOARD)
		vecselect	( READ_ALL_20_REVERSECHECKERBOARD, VEC_DEFAULT);
	else if (type == COMPARE_HIGH)
		vecselect	( READ_ALL_20_HIGH, VEC_DEFAULT);
	else if (type == COMPARE_LOW)
		vecselect	( READ_ALL_20_LOW, VEC_DEFAULT);
	else return;

	tgtiming		( DSS_DRV, TG12, edge1, edge2 );
	tgtiming		( DSS_DRV, TG13, edge1, edge2 );
	tgtiming		( DSS_DRV, TG14, edge1, edge2 );
	tgtiming		( DSS_DRV, TG15, edge1, edge2 );

	tgtiming		( DSS_RCV, TGRCV0_3, read_edge, read_edge );
	tgtiming		( DSS_RCV, TGRCV4_7, read_edge, read_edge );
	tgtiming		( DSS_RCV, TGRCV8_11, read_edge, read_edge );
	tgtiming		( DSS_RCV, TGRCV12_15, read_edge, read_edge );
	tgtiming		( DSS_RCV, TGRCV16_19, read_edge, read_edge );
	tgtiming		( DSS_RCV, TGRCV20_23, read_edge, read_edge );
	tgtiming		( DSS_RCV, TGRCV24_27, read_edge, read_edge );
	tgtiming		( DSS_RCV, TGRCV28_31, read_edge, read_edge );

	mclkstart		( MCLK_SGL,DSS_SEQ); 
	mclkstop		( );

	tgtiming		( DSS_DRV, TG12, TG_OFF, TG_OFF );
	tgtiming		( DSS_DRV, TG13, TG_OFF, TG_OFF );
	tgtiming		( DSS_DRV, TG14, TG_OFF, TG_OFF );
	tgtiming		( DSS_DRV, TG15, TG_OFF, TG_OFF );

	tgtiming		( DSS_RCV, TGRCV0_3, TG_OFF, TG_OFF );
	tgtiming		( DSS_RCV, TGRCV4_7, TG_OFF, TG_OFF );
	tgtiming		( DSS_RCV, TGRCV8_11, TG_OFF, TG_OFF );
	tgtiming		( DSS_RCV, TGRCV12_15, TG_OFF, TG_OFF );
	tgtiming		( DSS_RCV, TGRCV16_19, TG_OFF, TG_OFF );
	tgtiming		( DSS_RCV, TGRCV20_23, TG_OFF, TG_OFF );
	tgtiming		( DSS_RCV, TGRCV24_27, TG_OFF, TG_OFF );
	tgtiming		( DSS_RCV, TGRCV28_31, TG_OFF, TG_OFF );

	vecblockread(  RCV0_15, 1, 1918, data1, 0x0808, 0 );
	vecblockread(  RCV16_31, 1, 1918, data2, 0x0808, 0 );

	FOR_EACH_SITE( site )
	{
		EE_return_data[site] = 0;
		if( type == READ_16 )
		{
			for( register_count = 0; register_count < EEPROM_REGs; register_count++ )
			{
				EE_return_data[site] = 0;
				for( i = 0; i<22; i++ )							
				{
					if( site == 0 || site == 1 )
					{
						EE_return_data[site] += ((data1[location[i]+register_offset*register_count]&data[site])>>shift[site])*(int)pow( 2.0, 21-i );
					}
					else
					{
						EE_return_data[site] += ((data2[location[i]+register_offset*register_count]&data[site])>>shift[site])*(int)pow( 2.0, 21-i );				
					}
				}
 				eeprom_data[site].Register_data[register_count] = EE_return_data[site];
			}
			
		}
		else
		{

		}
	}

	// NOTE: This  vecselect() call is very important! 
	// It is required to prevent DCHAN channels from being clocked
	// when making an mclkstart() call after this function. 
	// This disconnects the dchan pins from the clock and prevents any 
	// "pipeline" data from propagating out onto the DUT pins.
	// This bug has been reported and acknowledged by ETS.
	// but the DSS hardware is unlikely to be redesigned/repaired.
	vecselect	( DSS_NORM, VEC_NOINITIAL);
}
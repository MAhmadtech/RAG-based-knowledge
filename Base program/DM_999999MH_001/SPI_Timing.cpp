#include	"includes.h"

// Test Function: SPI_Timing
ETS_PRGFLOW_FUNC SPI_Timing( int DSIndex, LPCTSTR TestLabel )
{

	//int					site;

	//RESULTS_STR			Clock_High_Time_A[NUM_SITES],
	//					Clock_Low_Time_B[NUM_SITES],
	//					Slave_Select_Lead_Time_To_SCK_Low_C[NUM_SITES],
	//					Slave_Select_Lag_Time_From_SCK_High_D[NUM_SITES],
	//					Slave_Select_High_Time_E[NUM_SITES],
	//					Data_Out_Enable_Time_F[NUM_SITES],
	//					Data_Out_Disable_Time_G[NUM_SITES],
	//					Data_Out_Valid_Time_From_Clock_Falling_H[NUM_SITES],
	//					Data_Out_Hold_Time_From_Clock_Falling_J[NUM_SITES],
	//					Data_In_Setup_Time_From_Clock_Rising_K[NUM_SITES],
	//					Data_In_Hold_Time_From_Clock_Rising_L[NUM_SITES],
	//					SCK_High_From_SSEL_Rising_M[NUM_SITES],
	//					SCK_High_To_SSEL_Falling_N[NUM_SITES];

    //////////////////////////////////////
    // Update test numbering information
    SetTestNumber( TestNmbr[DSIndex] );
    SetSubTestNumber( SubTestNmbr[DSIndex] );
		
	userMap.reset();
	tmMap.reset();
	
	/////////////////////////////////////////
	dpinforce("ALL_DPINS", "--------------", 5.0, DIG_LO, MS_ALL );	//Turn everything off

	//MOSI,		PWM,	FG,		CS
	//	|		 |		 |		 |
	//MOSI,		SCK,	MISO,	CS

	dpinperiod( 25 );

	gprclosek(	GPK7_Connect_SPU_to_VBB1 ); //connect SPU to VBB1
	sp100set(VBB1_SPU_GP, SP_FV, 12.0, SP_30V, SP_100MA ); //typically power up VBB on the part to 12V 
	lwait(15 MSEC);

	// Need to put the device into testmode
	dpinforce( "PWM", "0", DIG_HI_3, DIG_LO ); 
	dpinviset( "PWM", DPIN_LOAD, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on PWM (SCK) 
	dpinforce( "GPBUF", "0", DIG_HI_3, DIG_LO );
	dpinviset( "GPBUF", DPIN_LOAD, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on GPBUF (SDS)

	serial.write(0x84, 0xFEED);
	serial.write(0x84, 0xDACE); 
	serial.run();
	lwait(1 MSEC);

	serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
	serial.run();
	serial.dequeue(temp_read_result);

	tmMap.nvm_cfg_3.b.seEn = 1;		
	serial.write(tmMap.nvm_cfg_3);
	serial.run();

	serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
	serial.run();
	serial.dequeue(temp_read_result);

	//FOR_EACH_SITE(site)
	//	ms_trim_cfg0[site].b.i2c_spi_sel = 1;
	//serial.write(ms_trim_cfg0);
	//serial.run();

	cbitclose(	CBIT_16_Connect_APU_to_nFLT_and_disconnect_nFLTBUF,
				CBIT_60_Connect_APU_to_FG_and_or_nFLT );

	dpinforce( "CS", "0", DIG_HI_3, DIG_LO ); 
	dpinviset( "CS", DPIN_LOAD, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on PWM (SCK) 
	dpinforce( "MOSI", "0", DIG_HI_3, DIG_LO );
	dpinviset( "MOSI", DPIN_LOAD, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on GPBUF (SDS)
	lwait(1 MSEC);

	dpinrcvset( "PWM", DPIN_RCV_IO, 1.6, 1.4, MS_ALL );
	dpinrcvset( "GPBUF", DPIN_RCV_IO, 1.6, 1.4, MS_ALL );
	dpinrcvset( "CS", DPIN_RCV_IO, 1.6, 1.4, MS_ALL );
	dpinrcvset( "MOSI", DPIN_RCV_IO, 1.6, 1.4, MS_ALL );

	apu12set( VBB2_NFLT_FG_APU23_GP, APU12_FV, 5.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
		


if(0)
{
	dpintimeset( "CS",		"SPI_Timing_Write",	"SPI_CS_T1",			DPIN_TS_NORMAL,	DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL ); // CS

	dpintimeset( "PWM",		"SPI_Timing_Write",	"SPI_PWM_T1",			DPIN_TS_PCNT,	DPIN_NR, 40,					DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL ); // PWM
	dpintimeset( "PWM",		"SPI_Timing_Write",	"SPI_PWM_T2",			DPIN_TS_PCNT,	DPIN_NR, 0,						DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL ); // PWM
	dpintimeset( "PWM",		"SPI_Timing_Write",	"SPI_PWM_T3",			DPIN_TS_PCNT,	DPIN_NR, 60,					DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL ); // PWM

	dpintimeset( "MOSI",	"SPI_Timing_Write",	"SPI_MOSI_T1",			DPIN_TS_PCNT,	DPIN_NR, 70,					DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, MS_ALL ); // MOSI
	dpintimeset( "MOSI",	"SPI_Timing_Write",	"SPI_MOSI_T2",			DPIN_TS_PCNT,	DPIN_NR, 20,					DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, MS_ALL ); // MOSI

	dpintimeset( "GPBUF",	"SPI_Timing_Write",	"DefaultTimesetOut",	DPIN_TS_NORMAL,	DPIN_NR, 0,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL ); // MISO

	dpinlevel(   "CS",		"SPI_Timing_Write",	3, 0, 1.6, 1.4, MS_ALL );
	dpinlevel(   "PWM",		"SPI_Timing_Write",	3, 0, 1.6, 1.4, MS_ALL  );
	dpinlevel(   "GPBUF",	"SPI_Timing_Write",	3, 0, 1.6, 1.4, MS_ALL  );
	dpinlevel(   "MOSI",	"SPI_Timing_Write",	3, 0, 1.6, 1.4, MS_ALL  );	

	dpintimeset( "CS",		"SPI_Timing_Read",	"SPI_CS_T1",			DPIN_TS_NORMAL,	DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL ); // CS

	dpintimeset( "PWM",		"SPI_Timing_Read",	"SPI_PWM_T1",			DPIN_TS_PCNT,	DPIN_NR, 40,					DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL ); // PWM
	dpintimeset( "PWM",		"SPI_Timing_Read",	"SPI_PWM_T2",			DPIN_TS_PCNT,	DPIN_NR, 0,						DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL ); // PWM
	dpintimeset( "PWM",		"SPI_Timing_Read",	"SPI_PWM_T3",			DPIN_TS_PCNT,	DPIN_NR, 60,					DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL ); // PWM

	dpintimeset( "MOSI",	"SPI_Timing_Read",	"SPI_MOSI_T1",			DPIN_TS_PCNT,	DPIN_NR, 70,					DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, MS_ALL ); // MOSI
	dpintimeset( "MOSI",	"SPI_Timing_Read",	"SPI_MOSI_T2",			DPIN_TS_PCNT,	DPIN_NR, 20,					DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, MS_ALL ); // MOSI

	dpintimeset( "GPBUF",	"SPI_Timing_Read",	"DefaultTimesetOut",	DPIN_TS_NORMAL,	DPIN_NR, 0,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL ); // MISO

	dpinlevel(   "CS",		"SPI_Timing_Read",	3, 0, 1.6, 1.4, MS_ALL );
	dpinlevel(   "PWM",		"SPI_Timing_Read",	3, 0, 1.6, 1.4, MS_ALL  );
	dpinlevel(   "GPBUF",	"SPI_Timing_Read",	3, 0, 1.6, 1.4, MS_ALL  );
	dpinlevel(   "MOSI",	"SPI_Timing_Read",	3, 0, 1.6, 1.4, MS_ALL  );	

	dpintimeset( "CS",		"SPI_Timing_RW",	"SPI_CS_T1",			DPIN_TS_NORMAL,	DPIN_NF, DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL ); // CS

	dpintimeset( "PWM",		"SPI_Timing_RW",	"SPI_PWM_T1",			DPIN_TS_PCNT,	DPIN_NR, 40,					DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL ); // PWM
	dpintimeset( "PWM",		"SPI_Timing_RW",	"SPI_PWM_T2",			DPIN_TS_PCNT,	DPIN_NR, 0,						DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL ); // PWM
	dpintimeset( "PWM",		"SPI_Timing_RW",	"SPI_PWM_T3",			DPIN_TS_PCNT,	DPIN_NR, 60,					DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL ); // PWM

	dpintimeset( "MOSI",	"SPI_Timing_RW",	"SPI_MOSI_T1",			DPIN_TS_PCNT,	DPIN_NR, 70,					DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, MS_ALL ); // MOSI
	dpintimeset( "MOSI",	"SPI_Timing_RW",	"SPI_MOSI_T2",			DPIN_TS_PCNT,	DPIN_NR, 20,					DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, MS_ALL ); // MOSI

	dpintimeset( "GPBUF",	"SPI_Timing_RW",	"DefaultTimesetOut",	DPIN_TS_NORMAL,	DPIN_NR, 0,	DPIN_IGNORE_TIMING,	DPIN_IGNORE_TIMING, DPIN_IGNORE_TIMING, MS_ALL ); // MISO

	dpinlevel(   "CS",		"SPI_Timing_RW",	5, 0, 2.6, 2.4, MS_ALL );
	dpinlevel(   "PWM",		"SPI_Timing_RW",	3, 0, 1.6, 1.4, MS_ALL  );
	dpinlevel(   "GPBUF",	"SPI_Timing_RW",	3, 0, 1.6, 1.4, MS_ALL  );
	dpinlevel(   "MOSI",	"SPI_Timing_RW",	3, 0, 1.6, 1.4, MS_ALL  );	


}


////////////////////////////////////////////////////////////////////////////////////////

//	qtmumode( QTMU_GP, QTMU_TIMER, QTMU_ARMOUTOFF );
//	qtmustart(QTMU_GP, "PWM", QTMU_RCVH, QTMU_POS, 1, 100, 0.0 );	//Ignore the initial hold and look for the first actual clock rise time
//	qtmustop(QTMU_GP, "PWM", QTMU_RCVH, QTMU_NEG, 0, 100, 0.0 );	//Set the stop to the first drop on the low side
//
//	qtmuarm( QTMU_GP, "AUTO", 10, QTMU_EDGE, QTMU_POS );
//	mcurun( MCU_NOANALOG, "SPI_Timing_Write" );
//	lwait(2 MSEC);
//	qtmumt( QTMU_GP, QTMU_READTIME, 4000 , -1, -1, 1 ); //Measure ON time
//	groupgetresults(Clock_High_Time_A, NUM_SITES);
//
//////////////////////////////////////////////////////////////////////////////////////////
//
//	qtmumode( QTMU_GP, QTMU_TIMER, QTMU_ARMOUTOFF );
//	qtmustart(QTMU_GP, "PWM", QTMU_RCVL, QTMU_NEG, 0, 100, 0.0 );	//Ignore the initial hold and look for the first actual clock rise time
//	qtmustop(QTMU_GP, "PWM", QTMU_RCVL, QTMU_POS, 0, 100, 0.0 );	//Set the stop to the first drop on the low side
//
//	qtmuarm( QTMU_GP, "AUTO", 10, QTMU_EDGE, QTMU_POS );
//	mcurun( MCU_NOANALOG, "SPI_Timing_Write" );
//	lwait(2 MSEC);
//	qtmumt( QTMU_GP, QTMU_READTIME, 4000 , -1, -1, 1 ); //Measure ON time
//	groupgetresults(Clock_Low_Time_B, NUM_SITES);
//
//	qtmumode( QTMU_GP, QTMU_TIMER, QTMU_ARMOUTOFF );
//	qtmustart(QTMU_GP, "PWM", QTMU_RCVL, QTMU_NEG, 0, 100, 0.0 );	//Ignore the initial hold and look for the first actual clock rise time
//	qtmustop(QTMU_GP, "PWM", QTMU_RCVL, QTMU_POS, 0, 100, 0.0 );	//Set the stop to the first drop on the low side
//
//	qtmuarm( QTMU_GP, "AUTO", 10, QTMU_EDGE, QTMU_POS );
//	mcurun( MCU_NOANALOG, "SPI_Timing_Write" );
//	lwait(2 MSEC);
//	qtmumt( QTMU_GP, QTMU_READTIME, 4000 , -1, -1, 1 ); //Measure ON time
//	groupgetresults(Clock_Low_Time_B, NUM_SITES);
//
//	mcurun( MCU_NOANALOG, "SPI_Timing_Read" );
//	mcurun( MCU_NOANALOG, "SPI_Timing_0XFEED" );

	apu12set( VBB2_NFLT_FG_APU23_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );

	cbitopen(	CBIT_16_Connect_APU_to_nFLT_and_disconnect_nFLTBUF,
				CBIT_60_Connect_APU_to_FG_and_or_nFLT );

	dpinforce( "PWM", "-", DIG_HI_1p8, DIG_LO );
	dpinviset( "PWM", DPIN_OFF, DIG_HI_1p8, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF);	//Pullup on PWM (SCK) 
	dpinforce( "GPBUF", "-", DIG_HI_3, DIG_LO );
	dpinviset( "GPBUF", DPIN_OFF, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on GPBUF (SDS)
	dpinforce( "CS", "-", DIG_HI_3, DIG_LO );
	dpinviset( "CS", DPIN_OFF, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on GPBUF (SDS)
	dpinforce( "MOSI", "-", DIG_HI_3, DIG_LO );
	dpinviset( "MOSI", DPIN_OFF, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on GPBUF (SDS)

	//flow.test_block_count++;		
	return( msSiteStat( MS_ALL ) );
}

//int	pulse_filter( int &DSIndex, int phase )
//{
//	int				site,
//					test_num,
//					thres_count,
//					count,
//					results[NUM_SITES][4];
//	const char		*ptr_filter_val;
//	string 			label;
//	string 			sub_string;
//	string 			search_string;
//	string 			label_filter_val;
//	DPIN_FAILSTR_EX pData_xxx[576];
//
//	// Intialize
//	for( test_num=0; test_num<4;  test_num++ )
//	{
//		for( site=0; site<NUM_SITES; site++ )
//			results[site][test_num]=-1;
//	}
//
//	FOR_EACH_SITE( site ) 
//	{
//		if( Online )
//		{
//			count = dpingetfaildataex( "DPIN_Out_GP", pData_xxx, 576, site);
//			thres_count=0;
//			for( int idx=0; idx<count; idx++ )
//			{
//				switch( thres_count )
//				{
//				case 0:
//					if( phase==0 )
//						search_string =  "LA_In_filter_H";
//					else if( phase==1 )
//						search_string =  "LB_In_filter_H";
//					else
//						search_string =  "LC_In_filter_H";
//					break;	
//				case 1:
//					if( phase==0 )
//						search_string =  "LA_In_filter_L";
//					else if( phase==1 )
//						search_string =  "LB_In_filter_L";
//					else
//						search_string =  "LC_In_filter_L";
//					break;
//				case 2:
//					if( phase==0 )
//						search_string =  "HA_In_filter_H";
//					else if( phase==1 )
//						search_string =  "HB_In_filter_H";
//					else
//						search_string =  "HC_In_filter_H";
//					break;
//				case 3:
//					if( phase==0 )
//						search_string =  "HA_In_filter_L";
//					else if( phase==1 )
//						search_string =  "HB_In_filter_L";
//					else
//						search_string =  "HC_In_filter_L";
//					break;
//				default:
//					idx=count+1;  //exit the loop, found all 4 thresholds
//					break;
//				
//				}
//				label = pData_xxx[idx].label;
//				sub_string = label.substr(0, 14);
//
//				if( sub_string.compare(search_string)==0 )
//				{
//					label_filter_val = label.substr( 15, 2 );
//					
//					// If we haven't found the first value, store it
//					if( results[site][thres_count]==-1 )
//					{
//						ptr_filter_val=label_filter_val.c_str();
//						results[site][thres_count]=atoi(ptr_filter_val);
//						// Move on to the next threshold
//						thres_count++;
//					}
//				} // end of if( sub_string.compare(search_string)==0 )				
//			}	// end of for( int idx=0; idx<count; idx++ )
//		}	// end of if Online
//	}	// end of FOR_EACH_SITE( 
//
//	// Datalog the results
//	for( int idx=0; idx<4;  idx++ )
//	{	
//		// SPI_Timing_L<phase>_pulse_hi_filter			where <phase> is channel A, B or C
//		// SPI_Timing_L<phase>_pulse_lo_filter			where <phase> is channel A, B or C
//		// SPI_Timing_H<phase>_pulse_hi_filter			where <phase> is channel A, B or C
//		// SPI_Timing_H<phase>_pulse_lo_filter			where <phase> is channel A, B or C
//		FOR_EACH_SITE( site )
//			msLogResult( site, DSIndex, (double)(results[site][idx]) );
//		SetSubTestNumber( SubTestNmbr[++DSIndex] );
//	}
//
//	return 1;
//}
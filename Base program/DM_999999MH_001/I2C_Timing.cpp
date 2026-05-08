#include	"includes.h"

// Test Function: I2C_Timing
ETS_PRGFLOW_FUNC I2C_Timing( int DSIndex, LPCTSTR TestLabel )
{
    //////////////////////////////////////
    // Update test numbering information
    SetTestNumber( TestNmbr[DSIndex] );
    SetSubTestNumber( SubTestNmbr[DSIndex] );


	int					site;

	RESULTS_STR			SCL_Clock_TON[NUM_SITES],
						SCL_Clock_TOFF[NUM_SITES],
						SCL_Clock_Freequency[NUM_SITES],
						Bus_Free_Time_Between_Stop_Start[NUM_SITES],
						Hold_Time_Start[NUM_SITES],
						Setup_Time_For_Start[NUM_SITES],
						SCL_Low_Time[NUM_SITES],
						SCL_High_Time[NUM_SITES],
						Data_Setup_Time[NUM_SITES],
						Data_Hold_Time[NUM_SITES],
						Setup_Time_For_Stop_Condition[NUM_SITES],
						SDA_Rise_Time[NUM_SITES],
						SDA_Fall_Time[NUM_SITES],
						SCL_Rise_Time[NUM_SITES],
						SCL_Fall_Time[NUM_SITES];


	gprclosek(	GPK7_Connect_SPU_to_VBB1 ); //connect SPU to VBB1
	sp100set(VBB1_SPU_GP, SP_FV, 12.0, SP_30V, SP_100MA ); //typically power up VBB on the part to 12V 
	lwait(15 MSEC);

	dpinperiod( 125 ); //Set I2C clock frequency to be 400KHz, Need to verify that the read comes back as 2

	dpinforce( "PWM", "0", DIG_HI_3, DIG_LO ); 
	dpinviset( "PWM", DPIN_LOAD, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on PWM (SCK) 
	dpinforce( "GPBUF", "0", DIG_HI_3, DIG_LO );
	dpinviset( "GPBUF", DPIN_LOAD, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on GPBUF (SDS)

	lwait(5 MSEC);

	serial.write(0x84, 0xFEED);
	serial.write(0x84, 0xDACE); 
	serial.run();
	lwait(10 MSEC);

	serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
	serial.run();
	serial.dequeue(temp_read_result);

	FOR_EACH_SITE(site)
	{
		if(temp_read_result[site] == 2)
		{

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//SCL Clock Ontime

			dpinrcvset( "PWM", DPIN_RCV_IO, 2.6, 1.5, MS_ALL );
			dpinrcvset( "GPBUF", DPIN_RCV_IO, 2.6, 1.5, MS_ALL );

			qtmumode( QTMU_GP, QTMU_TIMER, QTMU_ARMOUTOFF );
			qtmustart(QTMU_GP, "PWM", QTMU_RCVH, QTMU_POS, 0, 0, 0.0 );	
			qtmustop(QTMU_GP, "PWM", QTMU_RCVH, QTMU_NEG, 0, 0, 0.0 );

			qtmuarm( QTMU_GP, "AUTO", 1, QTMU_EDGE, QTMU_POS );

			serial.write(0x84, 0xFEED);
			serial.write(0x84, 0xDACE); 
			serial.run();
			lwait(1 MSEC);

			qtmumt( QTMU_GP, QTMU_READTIME, 4000 , -1, -1, 1 );
			groupgetresults(SCL_Clock_TON, NUM_SITES);

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//SCL Clock Offtime

			dpinrcvset( "PWM", DPIN_RCV_IO, 2.6, 1.5, MS_ALL );
			dpinrcvset( "GPBUF", DPIN_RCV_IO, 2.6, 1.5, MS_ALL );

			qtmumode( QTMU_GP, QTMU_TIMER, QTMU_ARMOUTOFF );
			qtmustart(QTMU_GP, "PWM", QTMU_RCVH, QTMU_NEG, 1, 0, 0.0 );	
			qtmustop(QTMU_GP, "PWM", QTMU_RCVH, QTMU_POS, 0, 0, 0.0 );

			qtmuarm( QTMU_GP, "AUTO", 1, QTMU_EDGE, QTMU_NEG );

			serial.write(0x84, 0xFEED);
			serial.write(0x84, 0xDACE); 
			serial.run();
			lwait(1 MSEC);

			qtmumt( QTMU_GP, QTMU_READTIME, 4000 , -1, -1, 1 );
			groupgetresults(SCL_Clock_TOFF, NUM_SITES);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//Calculate Frequency from On/Off time

			FOR_EACH_SITE(site)
			{
				SCL_Clock_Freequency[site].value = (1/(SCL_Clock_TOFF[site].value + SCL_Clock_TON[site].value)); //Calculate the frequency in KHz
			}
			msScaleDataAll( 1E6, SCL_Clock_Freequency, NUM_SITES );	// Convert to kHz, should be greater than 400Khz

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//Bus_Free_Time_Between_Stop_Start ( 70% of final SDA pulse rise to 70% of SDA fall pulse )

			qtmumode( QTMU_GP, QTMU_TIMER, QTMU_ARMOUTOFF );
			qtmustart(QTMU_GP, "GPBUF", QTMU_RCVH, QTMU_POS, 0, 100, 0.0 );	//Need to find out how many I need to skip here
			qtmustop(QTMU_GP, "GPBUF", QTMU_RCVH, QTMU_NEG, 0, 100, 0.0 );	//

			qtmuarm( QTMU_GP, "AUTO", 10, QTMU_EDGE, QTMU_NEG );

			serial.write(0x84, 0xFEED);
			serial.write(0x84, 0xDACE); 
			serial.run();
			lwait(1 MSEC);

			qtmumt( QTMU_GP, QTMU_READTIME, 4000 , -1, -1, 1 );
			groupgetresults(Bus_Free_Time_Between_Stop_Start, NUM_SITES);

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//Hold_Time_Start ( 30% of first SDA pulse fall to 70% of SCL fall pulse )

			qtmumode( QTMU_GP, QTMU_TIMER, QTMU_ARMOUTOFF );
			qtmustart(QTMU_GP, "GPBUF", QTMU_RCVL, QTMU_NEG, 0, 100, 0.0 );	// Should be on the first pulse, don't think I need to hold off on any
			qtmustop(QTMU_GP, "PWM", QTMU_RCVH, QTMU_NEG, 0, 100, 0.0 );	//

			qtmuarm( QTMU_GP, "AUTO", 10, QTMU_EDGE, QTMU_NEG );

			serial.write(0x84, 0xFEED);
			serial.write(0x84, 0xDACE); 
			serial.run();
			lwait(1 MSEC);

			qtmumt( QTMU_GP, QTMU_READTIME, 4000 , -1, -1, 1 );
			groupgetresults(Hold_Time_Start, NUM_SITES);

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//Setup_Time_For_Start ( 70% of first SCL pulse Rise to 70% of SDA fall pulse )

			qtmumode( QTMU_GP, QTMU_TIMER, QTMU_ARMOUTOFF );
			qtmustart(QTMU_GP, "PWM", QTMU_RCVH, QTMU_POS, 0, 100, 0.0 );	// I think this can be during any clock signal?
			qtmustop(QTMU_GP, "GPBUF", QTMU_RCVH, QTMU_NEG, 0, 100, 0.0 );	//

			qtmuarm( QTMU_GP, "AUTO", 10, QTMU_EDGE, QTMU_NEG );

			serial.write(0x84, 0xFEED);
			serial.write(0x84, 0xDACE); 
			serial.run();
			lwait(1 MSEC);

			qtmumt( QTMU_GP, QTMU_READTIME, 4000 , -1, -1, 1 );
			groupgetresults(Setup_Time_For_Start, NUM_SITES);

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//SCL_Low_Time ( 30% of SCL falling to 30% of SCL rising pulse )

			qtmumode( QTMU_GP, QTMU_TIMER, QTMU_ARMOUTOFF );
			qtmustart(QTMU_GP, "PWM", QTMU_RCVL, QTMU_NEG, 0, 100, 0.0 );	// 
			qtmustop(QTMU_GP, "PWM", QTMU_RCVL, QTMU_POS, 0, 100, 0.0 );	//

			qtmuarm( QTMU_GP, "AUTO", 10, QTMU_EDGE, QTMU_NEG );

			serial.write(0x84, 0xFEED);
			serial.write(0x84, 0xDACE); 
			serial.run();
			lwait(1 MSEC);

			qtmumt( QTMU_GP, QTMU_READTIME, 4000 , -1, -1, 1 );
			groupgetresults(SCL_Low_Time, NUM_SITES);

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//SCL_High_Time ( 70% of SCL rising to 70% of SCL falling pulse )

			qtmumode( QTMU_GP, QTMU_TIMER, QTMU_ARMOUTOFF );
			qtmustart(QTMU_GP, "PWM", QTMU_RCVH, QTMU_POS, 0, 100, 0.0 );	// 
			qtmustop(QTMU_GP, "PWM", QTMU_RCVH, QTMU_NEG, 0, 100, 0.0 );	//

			qtmuarm( QTMU_GP, "AUTO", 10, QTMU_EDGE, QTMU_NEG );

			serial.write(0x84, 0xFEED);
			serial.write(0x84, 0xDACE); 
			serial.run();
			lwait(1 MSEC);

			qtmumt( QTMU_GP, QTMU_READTIME, 4000 , -1, -1, 1 );
			groupgetresults(SCL_High_Time, NUM_SITES);

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//Data_Setup_Time ( 30% of SDA falling to 30% of SCL rising pulse )

			qtmumode( QTMU_GP, QTMU_TIMER, QTMU_ARMOUTOFF );
			qtmustart(QTMU_GP, "GPBUF", QTMU_RCVL, QTMU_NEG, 0, 100, 0.0 );	// 
			qtmustop(QTMU_GP, "PWM", QTMU_RCVL, QTMU_POS, 0, 100, 0.0 );	//

			qtmuarm( QTMU_GP, "AUTO", 10, QTMU_EDGE, QTMU_NEG );

			serial.write(0x84, 0xFEED);
			serial.write(0x84, 0xDACE); 
			serial.run();
			lwait(1 MSEC);

			qtmumt( QTMU_GP, QTMU_READTIME, 4000 , -1, -1, 1 );
			groupgetresults(Data_Setup_Time, NUM_SITES);

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//Data_Hold_Time ( 30% of SCL falling to 30% of SDA rising pulse )

			qtmumode( QTMU_GP, QTMU_TIMER, QTMU_ARMOUTOFF );
			qtmustart(QTMU_GP, "PWM", QTMU_RCVL, QTMU_NEG, 0, 100, 0.0 );	// 
			qtmustop(QTMU_GP, "GPBUF", QTMU_RCVL, QTMU_POS, 0, 100, 0.0 );	//

			qtmuarm( QTMU_GP, "AUTO", 10, QTMU_EDGE, QTMU_NEG );

			serial.write(0x84, 0xFEED);
			serial.write(0x84, 0xDACE); 
			serial.run();
			lwait(1 MSEC);

			qtmumt( QTMU_GP, QTMU_READTIME, 4000 , -1, -1, 1 );
			groupgetresults(Data_Hold_Time, NUM_SITES);

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//Setup_Time_For_Stop_Condition ( 70% of SCL falling to 30% of SDA rising pulse on the final signal?)

			qtmumode( QTMU_GP, QTMU_TIMER, QTMU_ARMOUTOFF );
			qtmustart(QTMU_GP, "PWM", QTMU_RCVH, QTMU_POS, 0, 100, 0.0 );	// 
			qtmustop(QTMU_GP, "GPBUF", QTMU_RCVL, QTMU_NEG, 0, 100, 0.0 );	//

			qtmuarm( QTMU_GP, "AUTO", 10, QTMU_EDGE, QTMU_NEG );

			serial.write(0x84, 0xFEED);
			serial.write(0x84, 0xDACE); 
			serial.run();
			lwait(1 MSEC);

			qtmumt( QTMU_GP, QTMU_READTIME, 4000 , -1, -1, 1 );
			groupgetresults(Setup_Time_For_Stop_Condition, NUM_SITES);

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//SDA_Rise_Time ( 30% of an SDA signal to 70% of an SDA signal)

			qtmumode( QTMU_GP, QTMU_TIMER, QTMU_ARMOUTOFF );
			qtmustart(QTMU_GP, "GPBUF", QTMU_RCVL, QTMU_POS, 0, 100, 0.0 );	// 
			qtmustop(QTMU_GP, "GPBUF", QTMU_RCVH, QTMU_POS, 0, 100, 0.0 );	//

			qtmuarm( QTMU_GP, "AUTO", 10, QTMU_EDGE, QTMU_NEG );

			serial.write(0x84, 0xFEED);
			serial.write(0x84, 0xDACE); 
			serial.run();
			lwait(1 MSEC);

			qtmumt( QTMU_GP, QTMU_READTIME, 4000 , -1, -1, 1 );
			groupgetresults(SDA_Rise_Time, NUM_SITES);

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//SDA_Fall_Time ( 70% of SDA falling to 30% of SDA falling )

			qtmumode( QTMU_GP, QTMU_TIMER, QTMU_ARMOUTOFF );
			qtmustart(QTMU_GP, "GPBUF", QTMU_RCVH, QTMU_NEG, 0, 100, 0.0 );	// 
			qtmustop(QTMU_GP, "GPBUF", QTMU_RCVL, QTMU_NEG, 0, 100, 0.0 );	//

			qtmuarm( QTMU_GP, "AUTO", 10, QTMU_EDGE, QTMU_NEG );

			serial.write(0x84, 0xFEED);
			serial.write(0x84, 0xDACE); 
			serial.run();
			lwait(1 MSEC);

			qtmumt( QTMU_GP, QTMU_READTIME, 4000 , -1, -1, 1 );
			groupgetresults(SDA_Fall_Time, NUM_SITES);

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//SCL_Rise_Time ( 30% of an SCL signal to 70% of an SCL signal)

			qtmumode( QTMU_GP, QTMU_TIMER, QTMU_ARMOUTOFF );
			qtmustart(QTMU_GP, "GPBUF", QTMU_RCVL, QTMU_POS, 0, 100, 0.0 );	// 
			qtmustop(QTMU_GP, "GPBUF", QTMU_RCVH, QTMU_POS, 0, 100, 0.0 );	//

			qtmuarm( QTMU_GP, "AUTO", 10, QTMU_EDGE, QTMU_NEG );

			serial.write(0x84, 0xFEED);
			serial.write(0x84, 0xDACE); 
			serial.run();
			lwait(1 MSEC);

			qtmumt( QTMU_GP, QTMU_READTIME, 4000 , -1, -1, 1 );
			groupgetresults(SCL_Rise_Time, NUM_SITES);

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//SCL_Fall_Time ( 70% of SCL falling to 30% of SCL falling )

			qtmumode( QTMU_GP, QTMU_TIMER, QTMU_ARMOUTOFF );
			qtmustart(QTMU_GP, "GPBUF", QTMU_RCVH, QTMU_NEG, 0, 100, 0.0 );	// 
			qtmustop(QTMU_GP, "GPBUF", QTMU_RCVL, QTMU_NEG, 0, 100, 0.0 );	//

			qtmuarm( QTMU_GP, "AUTO", 10, QTMU_EDGE, QTMU_NEG );

			serial.write(0x84, 0xFEED);
			serial.write(0x84, 0xDACE); 
			serial.run();
			lwait(1 MSEC);

			qtmumt( QTMU_GP, QTMU_READTIME, 4000 , -1, -1, 1 );
			groupgetresults(SCL_Fall_Time, NUM_SITES);

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

		}//End of timing test loop
	}//End of for each site loop

	FOR_EACH_SITE(site)
		msLogResult(site, DSIndex, SCL_Clock_Freequency[site].value );

						//SCL_Clock_Freequency[NUM_SITES],
						//Bus_Free_Time_Between_Stop_Start[NUM_SITES],
						//Hold_Time_Start[NUM_SITES],
						//Setup_Time_For_Start[NUM_SITES],
						//SCL_Low_Time[NUM_SITES],
						//SCL_High_Time[NUM_SITES],
						//Data_Setup_Time[NUM_SITES],
						//Data_Hold_Time[NUM_SITES],
						//Setup_Time_For_Stop_Condition[NUM_SITES],
						//SDA_Rise_Time[NUM_SITES],
						//SDA_Fall_Time[NUM_SITES],
						//SCL_Rise_Time[NUM_SITES],
						//SCL_Fall_Time[NUM_SITES];

	dpinperiod( 1000 ); //Set I2C clock frequency back to the default speed

	qtmumode( QTMU_GP, QTMU_OFF, QTMU_ARMOUTOFF );

	sp100set(VBB1_SPU_GP, SP_OFF, 0.0, SP_30V, SP_100MA ); //typically power up VBB on the part to 12V 
	gpropenk(	GPK7_Connect_SPU_to_VBB1 ); //connect SPU to VBB1


    return( msSiteStat( MS_ALL ) ); // Return w/status
} // END_ETS_PRGFLOW_FUNC

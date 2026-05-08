#include	"includes.h"
// Test Function: PreBake_Check
ETS_PRGFLOW_FUNC PreBake_Check( int DSIndex, LPCTSTR TestLabel )
{

	int _DSIndex = DSIndex;
	char* testName = ConvertTestLabeltoChar(TestLabel);
    //////////////////////////////////////
    // Update test numbering information
    SetTestNumber( TestNmbr[DSIndex] );
    SetSubTestNumber( SubTestNmbr[DSIndex] );

	if (0)        //GetUserSwitch(GP5) )
	{
		lwait(1000 MS);
	}
	if( location == PACKAGETEST )
		return( msSiteStat( MS_ALL ) ); // Return w/status


	CPP_TT_LOGGING_v2(1, 1, _DSIndex,testName); //start TestTime Logging

	DPIN_FAILSTR	FailData[5];
	int		/*i,*/ site, num_fails;//, dss_divider;
	double vbb;
	//unsigned long int	data[NUM_SITES];

	dpinperiod( (int)(MASTER_CLOCK_FREQ_50MHZ/(FREQ_5MHZ)) );		//run at 5MHz rather than 10MHz to prevent EEPROM readback issues
	lwait(3 MS);

    if( stop_on_break )
		lwait(1 );

	cbitclose(	C4_APU_to_SDO_or_CS3P,
				C0_APU_to_DIAG_or_CS1P,
				C35_APU_to_SAL_or_CS2P,
				C39_APU_to_SCL_or_CS3M,
				C34_SDO_to_QMS_DPIN_or_DPIN_via_BUFFER ); 
	cbitclose(	C31_AMP_INPUTS_to_GND_DIV_or_APU );

	lwait(3 MS );

	vbb = VBB_EEPROM;
	sp100set( SPU3_UP4_VBB_S1_GP, SP_FV, vbb, SP_100V, SP_100MA );


	apu12set( APU0_RESET_CS1O_GP, APU12_FV, 3.3, APU12_10V, APU12_1MA); //Use APU to wake device
	dpinforce("DP12_RST", "1", 1.5, DIG_LO, MS_ALL ); 

	//Testmode Access
	cbitopen( C1_APU_to_STR_SDI_SCK_or_CS1M_CS2M_CP2 );
	lwait(3 MS);

	apu12set( APU20_SDI_CS2M_GP , APU12_FV, V_TM, APU_10V, APU12_100MA, PIN_TO_VI );
	lwait(2 MS);

	apu12set( APU20_SDI_CS2M_GP , APU12_FV, 0, APU_10V, APU_10MA, PIN_TO_VI );
	lwait(2 MS); 

	apu12set( APU20_SDI_CS2M_GP , APU12_OFF, 0, APU_10V, APU_10MA, PIN_TO_VI );
	lwait(2 MS); 

	cbitclose( C1_APU_to_STR_SDI_SCK_or_CS1M_CS2M_CP2 );
	lwait(3 MS);

	Test_Mode_Key();	// unlock the test mode registers
	lwait(2 MS);
	
	FOR_EACH_SITE( site )
	{
		payload[site] = treg_rd_sel;	//set readbacks to be from Test Registers not Customer Registers
	}
	serial_write( TM_R2, payload, TEST_WRITE );

	//dss_divider = (int)(MASTER_CLOCK_FREQ_50MHZ/(FREQ_1MHZ));	
	//dpinperiod( dss_divider );
	//lwait(3 MS);

	if( probe_pass == PREBAKE )
	{
		mcurun		( MCU_NOANALOG,"PreBake_EEProg" );

		FOR_EACH_SITE(site)
		{
			num_fails = dpingetfaildata( DP4_SDO, FailData, 1, site );
			msLogResult(site, DSIndex, num_fails);
		}
		DSIndex++;  
	}
	
	/*dss_divider = (int)(MASTER_CLOCK_FREQ_50MHZ/(FREQ_10MHZ));	
	dpinperiod( dss_divider );
	lwait(3 MS);*/

	apu12set( APU0_RESET_CS1O_GP, APU12_FV, 0, APU12_10V, APU12_1MA); //Use APU to wake device
	apu12set( APU0_RESET_CS1O_GP, APU12_OFF, 0, APU12_10V, APU12_1MA); //Use APU to wake device
	dpinforce("DP12_RST", "-", 1.5, DIG_LO, MS_ALL );
	
	vbb = 0.0;
	sp100set( SPU3_UP4_VBB_S1_GP, SP_FV, vbb, SP_100V, SP_100MA );
	lwait(1 MS );
	sp100set( SPU3_UP4_VBB_S1_GP, SP_OFF, vbb, SP_100V, SP_100MA );

	//if( (location == PROBETEST) /*&& (PrbHardSelect==DIRECTDOCK_2637)*/ ) 
	//{
	//	apu12set( APU9_DIAG_CS1P_GP , APU12_OFF, 0.0, APU_10V, APU_10MA, PIN_TO_VI );
	//	apu12set( APU16_SAL_CS2P_GP , APU12_OFF, 0.0, APU_10V, APU_10MA, PIN_TO_VI );
	//	apu12set( APU17_STR_CS1M_GP , APU12_OFF, 0.0, APU_10V, APU_10MA, PIN_TO_VI );
	//	apu12set( APU18_SCL_CS3M_GP , APU12_OFF, 0.0, APU_10V, APU_10MA, PIN_TO_VI );
	//	apu12set( APU20_SDI_CS2M_GP , APU12_OFF, 0.0, APU_10V, APU_10MA, PIN_TO_VI );
	//	apu12set( APU21_SDO_CS3P_GP , APU12_OFF, 0.0, APU_10V, APU_10MA, PIN_TO_VI );

	//}

	cbitopen(	C10_CSxM_to_AGND_or_APU,
				C4_APU_to_SDO_or_CS3P,
				C0_APU_to_DIAG_or_CS1P,
				C35_APU_to_SAL_or_CS2P,
				C39_APU_to_SCL_or_CS3M,
				C34_SDO_to_QMS_DPIN_or_DPIN_via_BUFFER ); 
	cbitclose(	C31_AMP_INPUTS_to_GND_DIV_or_APU );
	lwait(3 MS);
  
	dpinperiod( (int)(MASTER_CLOCK_FREQ_50MHZ/(FREQ_10MHZ)) );	
	lwait(3 MS);

	CPP_TT_LOGGING_v2(1, 0, _DSIndex, testName); //stop TestTime Logging
	delete[] testName; testName = NULL; // Good practice to prevent dangling pointers.

    return( msSiteStat( MS_ALL ) ); // Return w/status
} // END_ETS_PRGFLOW_FUNC

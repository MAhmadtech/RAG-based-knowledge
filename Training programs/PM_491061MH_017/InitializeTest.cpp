#include	"includes.h"

// Test Function: InitTest
ETS_PRGFLOW_FUNC InitTest( int DSIndex, LPCTSTR TestLabel )
{
    //////////////////////////////////////
    // Update test numbering information
    SetTestNumber( TestNmbr[DSIndex] );
    SetSubTestNumber( SubTestNmbr[DSIndex] );
    
	alarmstat( 2, NULL, 1 );

	custMap.init();			// clear the register-images...
	tmMap.init();

	// Cleaning up sloppiness with APUs
	// Should not have to do this here - Move to shutdown when program is more stable.

	dpinforce( "Enable", "0", DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL );
	apu12set( VIO_APU_GP, APU12_FV, 0.0, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );
	apu12set( OOR_APU_GP, APU12_FV, 0.0, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );
	apu12set( ENABLE_APU_GP, APU12_FV, 0.0, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );
	apu12set( VBB_APU_GP, APU12_FV, 0.0, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );

	lwait( 5 MSEC );

	dpinforce( "Enable", "-", DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL );
	apu12set( VIO_APU_GP, APU12_OFF, 0.0, APU12_30V, APU12_1MA, APU12_PIN_TO_VI );
	apu12set( OOR_APU_GP, APU12_OFF, 0.0, APU12_30V, APU12_1MA, APU12_PIN_TO_VI );
	apu12set( ENABLE_APU_GP, APU12_OFF, 0.0, APU12_30V, APU12_1MA, APU12_PIN_TO_VI );
	apu12set( VBB_APU_GP, APU12_OFF, 0.0, APU12_30V, APU12_1MA, APU12_PIN_TO_VI );

	RESULTS_STR results[NUM_SITES];

	Datalog_TED(DSIndex); 

	setSPIDefaultSpeed();

	for( int i=0; i<NUM_SITES; i++ )
	{
		OM_data_491061[i].reset();
		OM_data_491071[i].reset();
	}

	isPostOM = false;

     
    return( msSiteStat( MS_ALL ) ); // Return w/status
} // END_ETS_PRGFLOW_FUNC

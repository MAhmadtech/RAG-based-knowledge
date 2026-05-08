#include	"includes.h"

// Test Function: Gate_Stress
ETS_PRGFLOW_FUNC Gate_Stress( int DSIndex, LPCTSTR TestLabel )
{
    //////////////////////////////////////
    // Update test numbering information
    SetTestNumber( TestNmbr[DSIndex] );
    SetSubTestNumber( SubTestNmbr[DSIndex] );
     
    /////////////////////////
    // Make connections
    //     SAMPLE: hvmatonl( VinConnections );
     
    /////////////////////////
    // Apply test condition
    //     SAMPLE: fssset( GP_FSS, FSS_FV, Force[DSIndex], FSS_100MA, FSS_NOCLAMP, FSS_NOCLAMP );
     
    /////////////////////////
    // Take measurements
    //     SAMPLE: fssmi( GP_FSS, 50, 300 );
     
    /////////////////////////
    // Log the results
    msLogResultAll( DSIndex );
     
    /////////////////////////
    // Clean Up Code
    //     SAMPLE: fssset( GP_FSS, FSS_OFF, 0.0, FSS_100MA, FSS_NOCLAMP, FSS_NOCLAMP );
    //             hvmatclr();
     
    return( msSiteStat( MS_ALL ) ); // Return w/status
} // END_ETS_PRGFLOW_FUNC

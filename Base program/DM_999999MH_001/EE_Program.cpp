#include	"includes.h"

// Test Function: EE_Program
ETS_PRGFLOW_FUNC EE_Program( int DSIndex, LPCTSTR TestLabel )
{
	

    //////////////////////////////////////
    // Update test numbering information
    SetTestNumber( TestNmbr[DSIndex] );
    SetSubTestNumber( SubTestNmbr[DSIndex] );
     
    /////////////////////////
    // Your code here
    /////////////////////////    
     
	

    return( msSiteStat( MS_ALL ) ); // Return w/status
} // END_ETS_PRGFLOW_FUNC

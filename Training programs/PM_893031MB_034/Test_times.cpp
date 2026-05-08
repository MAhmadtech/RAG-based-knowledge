#include "includes.h"

// Test Function: TestTimes
ETS_PRGFLOW_FUNC TestTimes( int DSIndex, LPCTSTR TestLabel )
{
    //////////////////////////////////////
    // Update test numbering information
    SetTestNumber( TestNmbr[DSIndex] );
    SetSubTestNumber( SubTestNmbr[DSIndex] );
     

	int site;
	
	if(1)
	{
		FOR_EACH_SITE( site )
		{
			msLogResult( site, DSIndex, contact_test_time/1000);
			msLogResult( site, DSIndex+1, currents_test_time/1000);
			msLogResult( site, DSIndex+2, eeprom_check_test_time/1000);
			msLogResult( site, DSIndex+3, bandgap_test_time/1000);
			msLogResult( site, DSIndex+4, ibias_test_time/1000);
			msLogResult( site, DSIndex+5, pll_test_time/1000);
			msLogResult( site, DSIndex+6, tsd_test_time/1000);
			msLogResult( site, DSIndex+7, scan_test_time/1000);
			msLogResult( site, DSIndex+8, cp_test_time/1000);
			msLogResult( site, DSIndex+9, uvlo_test_time/1000);
			msLogResult( site, DSIndex+10, bemf_test_time/1000);
			msLogResult( site, DSIndex+11, vbb_comps_test_time/1000);
			msLogResult( site, DSIndex+12, timing_test_time/1000);
			msLogResult( site, DSIndex+13, rdson_test_time/1000);
			msLogResult( site, DSIndex+14, ocp_test_time/1000);
			msLogResult( site, DSIndex+15, ocl_test_time/1000);
			msLogResult( site, DSIndex+16,  eeprom_program_test_time/1000);
			msLogResult( site, DSIndex+17,  post_contact_test_time/1000);
		}
	}
	else
	{
		  DSIndex+=18;
		  SetSubTestNumber( SubTestNmbr[DSIndex] );     
	}
	mbits.dlog_eeprom(1);
	
	if( location == PROBETEST && probepass == PREBAKE)
		drv.LogTime( 5.5);
	else if ( location == PROBETEST && probepass == POSTBAKE) 
		drv.LogTime( 1.0);
	else
		drv.LogTime( 14, AD_DEBUG );

    return( msSiteStat( MS_ALL ) ); // Return w/status
} // END_ETS_PRGFLOW_FUNC

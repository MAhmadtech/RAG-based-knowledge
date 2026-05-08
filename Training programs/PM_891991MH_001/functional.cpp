/****************************************************************************
*																			*
*		Source title:	Functional.cpp										*
*																			*
*		 Written by:	Mike Manley											*
*	Last Modified by:														*
*				Date:	03/25/02											*
*		Current Rev:	2.00												*
*																			*
*		Description:	This function tests the truth tables in the spec	*
*																			*
*	Revision History:														*
*																			*
*	 11/6/07	1.00	-													*
*																			*
*																			*
****************************************************************************/
#include	"includes.h"

// Test Function: Func
ETS_PRGFLOW_FUNC Func( int DSIndex, LPCTSTR TestLabel )
{
    //////////////////////////////////////
    // Update test numbering information
    SetTestNumber( TestNmbr[DSIndex] );
    SetSubTestNumber( SubTestNmbr[DSIndex] );

/*	double Vbb[] = { 5.5, 14 };
    unsigned long step[1024], data[1024];
	int site, num_fails = 0;
	double divider =	  MASTER_CLOCK_FREQ_50MHZ/(50 KHZ);
	double period =		( 1.0/(50 KHZ))*1E9;						// max period in nanoseconds
	tgmode				( divider,0);								// mclk/Divider set dss freq
	cbitclose(GHA_DCHAN_OPEN_CBIT0_GP, GHB_DCHAN_OPEN_CBIT1_GP);

	tgtiming			( DSS_RCV,TG14, 0.5*period,	0.95*period);	// Enable timing
	//tgtiming			( DSS_RCV,TG6, 0.5*period,	0.95*period);	// Enable timing
	dssrcvlevel( 7/2 );

	lwait(100);
	mclkchannel(MCLK_CHLOFF, "ALL");

	vecselect(FUNCTIONAL, VEC_NOINITIAL);

	for( int i = 0 ; i < 2; i++)
	{
		mpuset(VBB_MPU10_GP, MPU_FV_LO_CHAN, MPU_120V_400MA, Vbb[i], 0.4, -.04 );
		lwait( 1 MSEC);
		mclkstart( MCLK_SGL, DSS_SEQ ); mclkstop();


		
		
	
		FOR_EACH_SITE(site, NUM_SITES)
		{
			num_fails = 0;
			num_fails = vecfailstatms(site, step, data);
			msLogResult(site, DSIndex, num_fails);
		}
		DSIndex++;
		//                 01245
		//				   RAABB
		//				   SHLHL
		dpinforce(LGC_DRV,"1xxxx", lgc_hi, lgc_lo, MS_ALL);
		//dssforcems( DSS_ALL_ACTIVE_SITES , "xxxx xxxx xxx- ---1" );
	}

	tgtiming			( DSS_RCV,TG14, TG_OFF,	TG_OFF);	// Enable timing
	//tgtiming			( DSS_RCV,TG6, TG_OFF,	TG_OFF);	// Enable timing
	cbitopen(GHA_DCHAN_OPEN_CBIT0_GP, GHB_DCHAN_OPEN_CBIT1_GP);
    vecselect(VEC_NOTAG, VEC_DEFAULT);*/
     
    return( msSiteStat( MS_ALL ) ); // Return w/status
} // END_ETS_PRGFLOW_FUNC

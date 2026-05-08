/*****************************************************************************
*                                                                            *
*				4937 Test Program											 *		
*				ETS-364 Solution											 *
*				Single Phase Pre-Driver										 *											
*                                                                            *
*       Source title:   Scan.cpp											 *
*        Description:	Boundary Scan tests									 *
*         Written by:   Larry Ziegler                                        *
*            Created:   10/8/10												 *
*   Last Modified by:   Wasim Quddus										 *
*						For use for the 4960/4937 (3-Phase MOSFET Driver)    *
*																			 *
*                                                                            *
*****************************************************************************/

#include		"includes.h"	

// Test Function: Logic_Func
ETS_PRGFLOW_FUNC Logic_Func( int DSIndex, LPCTSTR TestLabel )
{
	//////////////////////////////////////
	// Update test numbering information
	SetTestNumber( TestNmbr[DSIndex] );
    SetSubTestNumber( SubTestNmbr[DSIndex] );

//return( msSiteStat( MS_ALL ) ); // To skip
	int				site,
					num_fails;
//					SDO_expect;

	double			vreg = 13.0;

	DPIN_FAILSTR_EX	FailData[5];

//	RESULTS_STR		Func[NUM_SITES];

	vdd =VDD_NOM;

	cbitclose(C1_APU1_TO_SCK_OR_VBBK);	// disconnect apu from SCK
	////////////////////////////////////////////////////////
	// Assuming MCU is set 50 MHz, but will work at 25
	dpinperiod(50);
	
	//////////////////////////////////////
	// Power-up the DUT
	apu12set(APU16_VDD_GP,  APU12_FV, vdd, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	dpinforce( DP12_RST, "1", vdd, DPIN_IGNORE_LEVEL, MS_ALL );
//	CP_off(); ////	load_serial("0100 0000 0000 0111");// CP Off, lock disabled
	apu12set(APU0_STRN_VREGK_GP,  APU12_FV, vreg, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );
	apu12set(APU1_SCK_VBBK_GP,  APU12_FV, 14.0, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );		// VBB
	lwait (2 MSEC);
	
	////////////////////////////////////////////////////////
	// Run the digital pattern "Readback"
	mcurun		(MCU_NOANALOG, "Readback", 1);

	FOR_EACH_SITE(site, NUM_SITES)
	{
		////////////////////////////////////////////////////
		// Get the first 5 failing steps for "Readback"
		// Note that the first passed parameter order is inverted from the returned bit ordereing...
		// The character parameters are passed LSB-->MSB, while &FailData returns the bits MSB-->LSB
		//	The DPIN_FAILSTR_EX structure is comprised of the following elements:
		//	int    fail_step;        // The failing step based on current sheet
		//	int    ram_step;         // The ram address of the failing step
		//	WORD   loop_count;       // The loop count at the failing step
		//	WORD   num_pins;         // The number of pins contained in expect and actual
		//	INT64  expect[8];        // The expected data for the failing step   (256 pins max)
		//	INT64  actual[8];        // The actual data for the failing step     (256 pins max)
		//	char   label[100];       // The nearest preceding label at the failing step
		//	int    label_offset;     // The offset to the step number of the nearest preceding label
		//	UINT64 step_count;       // The global step count of the failure	
		////////////////////////////////////////////////////
		num_fails = dpingetfaildataex("DP3_SDO", &FailData[0], 5, site);

		//Log first failing step
		msLogResult(site, DSIndex+0, FailData[0].fail_step);

/*		//Log first failing step expected
		msLogResult(site, DSIndex+1, FailData[0].expect[0]);	// The 3 pins are all in the lowest byte, ordered MSB-->LSB

		//Log first failing step actual (bad!)
		msLogResult(site, DSIndex+2, FailData[0].actual[0]);	// The 3 pins are all in the lowest byte, ordered MSB-->LSB

		//Log first failing step label
		if ( msSiteStat(site) )
			msLogString(site, DLogDesc[DSIndex+3], FailData[0].label, "Label");

		//Log first failing step offset from label
		msLogResult(site, DSIndex+4, FailData[0].label_offset);

		////////////////////////////////////////////////////
		// Decode the above failing data to extract the specific
		//	pin info for each pin the first failing step only

		//Log SDO info
		SDO_expect = FailData[0].expect[0] & 0x03;	// SDO actual data is two-bit encoded into the LSB
		SDO_actual = FailData[0].actual[0] & 0x03;	// See help file for dpingetfaildataex() for decoding
		SDO_result = FAIL;	// Initialize
		if (SDO_expect == 0x0 || SDO_expect == 0x1 || SDO_expect == 0x3)	// L, M, H
			if (SDO_expect == SDO_actual)
				SDO_result = PASS;
		if (SDO_expect == 0x2)	// Don't Care
				SDO_result = PASS;
		msLogResult(site, DSIndex+5, SDO_result);

		//Log TACHO info
		TACHO_expect = (FailData[0].expect[0] & 0x0c)>>2;	// TACHO actual data is two-bit encoded into the middle bit position
		TACHO_actual = (FailData[0].actual[0] & 0x0c)>>2;	// See help file for dpingetfaildataex() for decoding
		TACHO_result = FAIL;	// Initialize
		if (TACHO_expect == 0x0 || TACHO_expect == 0x1 || TACHO_expect == 0x3)	// L, M, H
			if (TACHO_expect == TACHO_actual)
				TACHO_result = PASS;
		if (TACHO_expect == 0x2)	// Don't Care
				TACHO_result = PASS;
		msLogResult(site, DSIndex+6, TACHO_result);

		//Log DIAG info
		DIAG_expect = (FailData[0].expect[0] & 0x30)>>4;	// DIAG actual data is two-bit encoded into the MSB
		DIAG_actual = (FailData[0].actual[0] & 0x30)>>4;	// See help file for dpingetfaildataex() for decoding
		DIAG_result = FAIL;	// Initialize
		if (DIAG_expect == 0x0 || DIAG_expect == 0x1 || DIAG_expect == 0x3)	// L, M, H
			if (DIAG_expect == DIAG_actual)
				DIAG_result = PASS;
		if (DIAG_expect == 0x2)	// Don't Care
				DIAG_result = PASS;
			msLogResult(site, DSIndex+7, DIAG_result);

		//Pass/Fail status of this site
		if (num_fails == 0)
			msLogResult(site, DSIndex+8, 0);	// Pass = No failures
		else
			msLogResult(site, DSIndex+8, 1);	// Fail = >0 failures
*/
	}
	DSIndex++;  
	SetSubTestNumber( SubTestNmbr[DSIndex] );
	if(fastBin()) goto CleanUp;


	////////////////////////////////////////////////////////
	// Cleanup
	CleanUp:
	dpinforce( DP12_RST, "0", vdd, DPIN_IGNORE_LEVEL, MS_ALL );
	apu12set	( APU1_SCK_VBBK_GP,		APU12_OFF, NULL, APU12_30V, APU12_1MA,  APU12_PIN_TO_VI );	// VBB
	apu12set	( APU0_STRN_VREGK_GP,	APU12_OFF, NULL, APU12_10V, APU12_1MA,  APU12_PIN_TO_VI );	// VREG
	apu12set	( APU16_VDD_GP,			APU12_OFF, NULL, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );

	dpinrcvset	( DP6_TACHO,DPIN_OFF);
	dpinrcvset	( DP7_DIAG, DPIN_OFF);
	dpinrcvset	( DP3_SDO,	DPIN_OFF);
	
	dpinforce	( DP1_SCK,	"-", DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL );
	dpinforce	( DP0_STRn,	"-", DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL );
	dpinforce	(DP12_RST,"-", DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL );
	dpinforce	( DP4_PWM,	"-", DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL );
	dpinforce	( DP2_SDI,	"-", DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL );
	dpinforce	( DP6_TACHO,"-", DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL );
	dpinforce	( DP7_DIAG,	"-", DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL );
	dpinforce	( DP3_SDO,	"-", DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL );

	cbitopen	(C1_APU1_TO_SCK_OR_VBBK, C53_0P1UFCAP_TO_APU20_OR_1KRES);	// reconnect apu to SCK

	return( msSiteStat( MS_ALL ) ); // Return w/status   End of Bias Current Sleep
} // END_ETS_PRGFLOW_FUNC

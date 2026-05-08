#include	"includes.h"
// Test Function: OutLogic
ETS_PRGFLOW_FUNC OutLogic( int DSIndex, LPCTSTR TestLabel )
{

	int _DSIndex = DSIndex;
	char* testName = ConvertTestLabeltoChar(TestLabel);

	if( location == PROBETEST && probe_pass == POSTBAKE )
		return		( msSiteStat( MS_ALL ) );

	if( (location == PACKAGETEST && temperature == ROOM && limits == FT_LIMITS) &&
		!force_trim_pass )
		return		( msSiteStat( MS_ALL ) );

	CPP_TT_LOGGING_v2(1, 1, _DSIndex,testName); //start TestTime Logging
    
	//////////////////////////////////////
    // Update test numbering information
    SetTestNumber( TestNmbr[DSIndex] );
    SetSubTestNumber( SubTestNmbr[DSIndex] );

	if (0)        //GetUserSwitch(GP5) )
	{
		lwait(1000 MS);
	}

	if( stop_on_break )
		lwait(1 );

	RESULTS_STR	leakage_lo[NUM_SITES*2],
				leakage_hi[NUM_SITES*2],
				//leakage_SxL_lo[NUM_SITES*3],
				//leakage_SxL_hi[NUM_SITES*3],
				VOL[NUM_SITES*5],
				VOH[NUM_SITES*4];

	ACCUMULATOR_STR	apu_force[NUM_SITES*2];

	int site, i;

	double vreg = 8.0;

	if( location == PACKAGETEST )
	{
		cbitclose(	C10_CSxM_to_AGND_or_APU);
		cbitclose(	C26_BUFFER_OUTPUT_MUX,
					C36_BUFFER_OUTPUT_MUX );
		lwait(3 MS);
	}
	
	cbitclose(	C2_APU_to_Sx,
				C31_AMP_INPUTS_to_GND_DIV_or_APU );
	lwait(3 MS);
	cbitopen(	C0_APU_to_DIAG_or_CS1P,
				C4_APU_to_SDO_or_CS3P,
				C35_APU_to_SAL_or_CS2P,
				C37_APU_to_SBL_or_CS3O,
				C39_APU_to_SCL_or_CS3M,
				C57_Sx_to_PGND,
				C58_LSSx_to_PGND,
				C12_VBRG_to_VBB_or_MTX1,
				C44_DPIN_to_GHx_GLx_CSAMP_or_SAL_SBL_SCL );

	lwait(15 MS );

	apu12set( APU_Sx_GP , APU12_FV, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	sp100setcapload( SPU3_UP4_VBB_S1_GP, SP_FV, VBB_HI, SP_100V, SP_100MA, 5 );
	//apu12set(APU15_VREG_CP1_GP,  APU12_FV, vreg, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );
	lwait(3 MS );

	///////////////////////////////////////////
	//	                         H H H
	//	                         A B C  R
	//	                       E |L|L|L S
	//                         N |A|B|C T
	dpinforce("ParallelPins", "- ------ 0", DIG_HI, DIG_LO, MS_ALL );	// Wake 
	lwait(1 MS );
	///////////////////////////////////////////
	//	                         H H H
	//	                         A B C  R
	//	                       E |L|L|L S
	//                         N |A|B|C T
	dpinforce("ParallelPins", "- ------ 1", DIG_HI, DIG_LO, MS_ALL );	// Wake 

	lwait(3 MS );

	FOR_EACH_SITE( site )
	{
		payload[site] = 0x3FE; //0x7E;	//Mask all Faults
	}
	serial_write( 0x19, payload, CUSTOMER_WRITE );

	FOR_EACH_SITE( site )
	{
		payload[site] = 0x3FE; //0x37E;	//Mask all Faults except VBB UVLO\OVLO, this allows DIAG to go low when we want							
	}
	serial_write( 0x1A, payload, CUSTOMER_WRITE );

	FOR_EACH_SITE( site )
	{
		payload[site] = 0x0FE; //0x1C0;	//Mask all Faults		
	}
	serial_write( 0x1B, payload, CUSTOMER_WRITE );
	//mask_all_faults();
	

	//FOR_EACH_SITE( site )
	//{
	//	payload[site] = 0x0FE; //0x1C0;	//Mask all Faults		
	//}
	//serial_write( 0x1B, payload, CUSTOMER_WRITE );

	FOR_EACH_SITE( site )
	{
		payload[site] = VPT_PHASE_DEFAULT /*| VIO_setting*/ | VRG_11V;			
	}
	serial_write( CONFIG_6, payload, CUSTOMER_WRITE );

	//mask_all_faults();
	lwait(3 MS );
   
    //////////////////////////////////////////////
	// Leakage
	//////////////////////////////////////////////

	//SDO and DIAG should be tristated already
	
	apu12set( APU_OUT_LGC_LKG_GP , APU12_FV, 0.0, APU12_10V, APU12_100UA, APU12_PIN_TO_VI );
	lwait(15 MS );
	apu12mi( APU_OUT_LGC_LKG_GP , APU12_MI_1X, 21, 10 );
	groupgetresults( leakage_lo, NUM_SITES*2 );
	msScaleDataAll( 1E3, leakage_lo, NUM_SITES*2 );

	for(i=0;i<2;i++)
		msLogResultAll( DSIndex++, leakage_lo , NUM_SITES*2, i, 2 );
	if(fastBin()) return( msSiteStat( MS_ALL ) );


	FOR_EACH_SITE( site )
	{
		for(i=0;i<2;i++)
		{
			if( i == 1 )
				{	
					apu_force[site*2+i].value1 = 6.0;	//DIAG is higher spec change from 6.5 to 6V
					//if (temperature == 3) apu_force[site*2+i].value1 = 6.25;	//DIAG is higher //Coach decrease DIAG for COLD
					//else apu_force[site*2+i].value1 = 6.3;	//DIAG is higher
				}
			else
				apu_force[site*2+i].value1 = DIG_HI-0.2;	//need to be below the internal VDD regulator
		}
	}
	groupsetaccumulator( apu_force, NUM_SITES*2 );

	apu12set( APU_OUT_LGC_LKG_GP , APU12_FV, USE_ACCUM, APU12_10V, APU12_100UA, APU12_PIN_TO_VI );
	
	lwait(7 MS );
	apu12mi( APU_OUT_LGC_LKG_GP , APU12_MI_1X, 21, 10 );
	groupgetresults( leakage_hi, NUM_SITES*2 );
	msScaleDataAll( 1E3, leakage_hi, NUM_SITES*2 );

	for(i=0;i<2;i++)
		msLogResultAll( DSIndex++, leakage_hi , NUM_SITES*2, i, 2 );
	if(fastBin()) return( msSiteStat( MS_ALL ) );
	
	apu12set( APU_OUT_LGC_LKG_GP , APU12_OFF, 0.0, APU12_10V, APU12_100UA, APU12_PIN_TO_VI );

	///////////////////////////////////////////////
	// VOH \ VOL
	///////////////////////////////////////////////
	Read_Serial(STATUS);
	///////////////////////////////////////////
	//	                         H H H
	//	                         A B C  R
	//	                       E |L|L|L S
	//                         N |A|B|C T
	dpinforce("ParallelPins", "1 -1-1-1 1", DIG_HI, DIG_LO, MS_ALL );	// Wake 

	//VOL
	sp100setcapload( SPU3_UP4_VBB_S1_GP, SP_FV, 40, SP_100V, SP_100MA, 2 );	//this should cause OVLO fault and pull DIAG low
	///////////////////////////////////////////
	//	                  S S S S
	//					  T C D D
	//                    R K I O
	dpinforce("SPIPins", "0 1 0 -", DIG_HI, DIG_LO, MS_ALL );
	dpinforce("SPIPins", "0 0 0 -", DIG_HI, DIG_LO, MS_ALL );
	dpinforce("SPIPins", "0 1 0 -", DIG_HI, DIG_LO, MS_ALL );
	dpinforce("SPIPins", "0 0 0 -", DIG_HI, DIG_LO, MS_ALL );
	dpinforce("SPIPins", "0 1 0 -", DIG_HI, DIG_LO, MS_ALL );	//this clocks out Serial Error which should be low
	
	apu12set( APU_OUT_LGC_VOL_GP , APU12_FI, 1, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	lwait(1 MS );
	apu12mv( APU_OUT_LGC_VOL_GP, 21, 10 );
	groupgetresults( VOL, NUM_SITES*5 );

	for(i=0;i<5;i++)
		msLogResultAll( DSIndex++, VOL , NUM_SITES*5, i, 5 );
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	//VOH

	sp100setcapload( SPU3_UP4_VBB_S1_GP, SP_FV, 10, SP_100V, SP_100MA, 2 );
	apu12set( APU_OUT_LGC_VOL_GP , APU12_OFF, 1, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );

	///////////////////////////////////////////
	//	                  S E S S
	//					  T C D D
	//                    R K I O
	dpinforce("SPIPins", "1 1 0 -", DIG_HI, DIG_LO, MS_ALL );	//clear the previous write
	dpinforce("SPIPins", "0 1 0 -", DIG_HI, DIG_LO, MS_ALL );	//clock out FF which will be high because of the serial error
	
	///////////////////////////////////////////
	//	                         H H H
	//	                         A B C  R
	//	                       E |L|L|L S
	//                         N |A|B|C T
	dpinforce("ParallelPins", "1 1-1-1- 1", DIG_HI, DIG_LO, MS_ALL );	
	
	apu12set( APU_Sx_GP, APU12_FV, 10, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );	//this should bring the SxL pins high

	apu12set( APU_OUT_VOH_GP , APU12_FI, -1, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	lwait(1 MS );
	apu12mv( APU_OUT_VOH_GP, 21, 10 );
	groupgetresults( VOH, NUM_SITES*4 );

	if( cas == A891991_5_JP || cas == A891991_5_EV )
	{
		DSIndex+=4;
		SetSubTestNumber(SubTestNmbr[DSIndex]);
	}

	for(i=0;i<4;i++)
		msLogResultAll( DSIndex++, VOH , NUM_SITES*4, i, 4 );
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	if( cas == A891991_3_JP || cas == A891991_3_EV )
	{
		DSIndex+=4;
		SetSubTestNumber(SubTestNmbr[DSIndex]);
	}

	apu12set( APU_OUT_VOH_GP , APU12_OFF, -1, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	
	apu12set( APU_Sx_GP , APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );

	sp100setcapload( SPU3_UP4_VBB_S1_GP, SP_FV, VBB_MIN, SP_100V, SP_100MA, 2 );

	///////////////////////////////////////////
	//	                         H H H
	//	                         A B C  R
	//	                       E |L|L|L S
	//                         N |A|B|C T
	dpinforce("ParallelPins", "- ------ 1", DIG_HI, DIG_LO, MS_ALL );

	///////////////////////////////////////////////
	// SxL Leakage
	///////////////////////////////////////////////

	cbitclose(	C1_APU_to_STR_SDI_SCK_or_CS1M_CS2M_CP2 );
	cbitclose(	C0_APU_to_DIAG_or_CS1P); 

	cbitclose(	C10_CSxM_to_AGND_or_APU);
	lwait(3 MS);

	cbitopen(	C10_CSxM_to_AGND_or_APU,
				C26_BUFFER_OUTPUT_MUX,
				C28_20X_DIVIDER_to_P_or_BYPASSED,
				C36_BUFFER_OUTPUT_MUX );
	lwait(3 MS);

	dpinforce("ParallelPins", "- ------ 0", DIG_HI, DIG_LO, MS_ALL );		
	lwait(2 MS);
	
	cbitopen(	C2_APU_to_Sx,
				C57_Sx_to_PGND,
				C58_LSSx_to_PGND );
	lwait(3 MS);
	cbitclose(	C0_APU_to_DIAG_or_CS1P,
				C4_APU_to_SDO_or_CS3P,
				C35_APU_to_SAL_or_CS2P,
				C37_APU_to_SBL_or_CS3O,
				C39_APU_to_SCL_or_CS3M,
				C57_Sx_to_PGND,
				C26_BUFFER_OUTPUT_MUX,
				C28_20X_DIVIDER_to_P_or_BYPASSED,
				C36_BUFFER_OUTPUT_MUX );

	lwait(3 MS );

	CPP_TT_LOGGING_v2(1, 0, _DSIndex, testName); //stop TestTime Logging
	delete[] testName; testName = NULL; // Good practice to prevent dangling pointers.

    return( msSiteStat( MS_ALL ) ); // Return w/status
} // END_ETS_PRGFLOW_FUNC

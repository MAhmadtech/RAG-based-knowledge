/*==========================================================================
FUNCTION:		LockTestModes

SOURCE TITLE:	Lock_Test_Modes.cpp
				
DESCRIPTION:	lock test modes, then blow lock bit

CREATED: 		7 May 2012 by D. Katz
				
STATUS: 		coding
===========================================================================*/
#include	"includes.h"
// Test Function: LockTestModes
ETS_PRGFLOW_FUNC LockTestModes( int DSIndex, LPCTSTR TestLabel )
{
    //////////////////////////////////////
    // Update test numbering information
    SetTestNumber( TestNmbr[DSIndex] );
    SetSubTestNumber( SubTestNmbr[DSIndex] );
     
	RESULTS_STR	results[NUM_SITES],
				results2[NUM_SITES];

	double		vdd =VDD_NOM,
				vreg=14.0,
				lockidiff[NUM_SITES];

	int			site,
//				temph,
				lockout,
				hamming_code[NUM_SITES],
				trim_debug,
				LB_Blown[NUM_SITES],
				fuses_were[NUM_SITES],
				fuses_changed[NUM_SITES],
				h0_map[NUM_SITES],
				h1_map[NUM_SITES],
				h2_map[NUM_SITES],
				h3_map[NUM_SITES],
				h4_map[NUM_SITES];

	bool		zap_map[NUM_SITES]={FALSE,FALSE,FALSE,FALSE},
				lb_zap_map[NUM_SITES]={FALSE,FALSE,FALSE,FALSE};

//	trim_debug = 0;	// normal - full sim & trim iff hot FT
//	trim_debug = 1;	// full sim every time, but never trim
	trim_debug = 2;	// full sim, & trim every time unless PBF or a BG bit is blown
	dpinforce(DP12_RST, "0", DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL );// Sleep  
	
	/////////////////////////
	// Setup
	cbitclose(
				C0_APU0_to_DIAG_or_CSAP,
				C1_APU1_2_3_to_SPI_IN_or_AMPS,
				C4_APU4_to_SDO_or_CSCP,
				C6_APU6_to_RESET_or_OPAP,
				C7_5UF_to_BLEEDER_or_VBB,
				C10_CSAM_CSCM_to_DGS_or_SERVO,
				C11_5UF_to_BLEEDER_or_VREG,
				C31_AMP_INPUTS_to_CLOSED_LOOP_FEEDBACK_or_SERVO,
				C39_OPAM_to_NORMAL_or_UNITY_GAIN
				);
	gprclosem(
				GPM2_UP1_UP9_FLT_OR_APU10_APU58,
				GPM18_UP5_UP13_FLT_OR_APU34_APU82
				);
	hcmuxon( MPU_HCM1_GP, HCMxD_Relay, HCMUX_RESET_ON, HCMUX_WAIT_OFF );	// MPU to VBB
	mcuset(MCU_MAIN, 50);
	dpinperiod(50);
	lwait(3 MSEC);
	
	if	((temperature==COLD)	// in the right (last) pass, cold FT (will be room after cold probe is in place, then maybe just hot?)
			&&(limits==FT_LIMITS)
			&&(FALSE)	// uncommented to block lockout
		)
		lockout=TRUE;
	else 
		lockout=FALSE;

	//////////////////////////////////////
	// Power-up the DUT
//	apu12set(APU16_VDD_GP,  APU12_FV, vdd, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	alarmset( ALARM_OVERRANGE, OFF );
	dpinforce	( DP4_SDO,	"-", DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL );
//	dpinforce	( DP6_AHI,	"-", DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL );
	lwait(200);
	mpuset( MPU88_VBB_GP, MPU_FV_HI_CHAN, MPU_40V_40MA, 14, 0.04, -0.04 );	// vbb up
	lwait(1 MSEC);
	apu12set(APU21_VREG_SC_GP,  APU12_FV, vreg, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	dpinforce	( DP12_RST,	"1", vdd, 0.0, MS_ALL );
	apu12set		( APU0_DIAG_CSAP_GP,	 APU12_FV, 10, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );	
	apu12set		( APU1_STR_CSAO_CSAM_GP,	 APU12_FV, 10, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	lwait	(2000);
	alarmset( ALARM_OVERRANGE, ON );

//	customer_load_serial(0, "00 0000 0000");


	FOR_EACH_SITE(site, NUM_SITES)
	{
		fuses_were[site] = fuses[site];
	}
	Unlock_testregs();
	
	CP_off(); 

	test_mode_load_serial(2, "0000 0000 0000");
//	test_mode_load_serial(0, "0001 1110 0011");//ham status 0
//	test_mode_load_serial(0, "0001 1110 0100");//ham status 1
//	test_mode_load_serial(0, "0000 0000 0000");

	DSIndex++;  //add a check here to see if hamming is correct to start off with.


/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////Blow the lock out the test modes bit////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/*	if((trim_debug==2) || ((trim_debug==0) && (temperature==HOT) && (limits==FT_LIMITS)) && (GetUserSwitch(GP3)))
	{
		test_mode_load_serial(7, "0000 0000 0101");
		test_mode_load_serial(7, "0001 0000 0101");
		test_mode_load_serial(7, "0000 0000 0101"); //turn on high voltage
	
		test_mode_load_serial(7, "0000 0000 0100");
		test_mode_load_serial(7, "0100 0000 0100");
		test_mode_load_serial(7, "0000 0000 0100"); //set the bit for TM disable
	
		test_mode_load_serial(7, "0000 0000 0111");
		test_mode_load_serial(7, "0001 0000 0111");
		test_mode_load_serial(7, "0000 0000 0111"); //set the zap command
	
		test_mode_load_serial(7, "0000 0000 0101");
		test_mode_load_serial(7, "0001 0000 0101");
		test_mode_load_serial(7, "0000 0000 0101"); //turn on high voltage
	
		test_mode_load_serial(7, "0000 0000 0000");
		test_mode_load_serial(7, "0001 0000 0000");
		test_mode_load_serial(7, "0100 0000 0000");	//set bit back to 0
		test_mode_load_serial(7, "0000 0000 0000"); //turn on normal mode


		FOR_EACH_SITE(site, NUM_SITES)
		{
			fuses[site] = fuses[site] + 0x0400; //now that you blew this bit add it to the fuse map.
			fuses_were[site] = fuses[site];
		}
		//add a test in here to say whether or not you blew the disable test mode fuses.
	}*/
	DSIndex++;
///////////////////////////////////////////////////////////////////////////////////////
/////////////hamming codes/////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////

	FOR_EACH_SITE(site, NUM_SITES)
	{
		h0_map[site] = (((fuses[site]>>10)^(fuses[site]>>8)^(fuses[site]>>6)^(fuses[site]>>4)^(fuses[site]>>3)^(fuses[site]>>1)^(fuses[site]>>0))& 1);
		h1_map[site] = (((fuses[site]>>10)^(fuses[site]>>9)^(fuses[site]>>6)^(fuses[site]>>5)^(fuses[site]>>3)^(fuses[site]>>2)^(fuses[site]>>0))& 1);
		h2_map[site] = (((fuses[site]>>10)^(fuses[site]>>9)^(fuses[site]>>8)^(fuses[site]>>7)^(fuses[site]>>3)^(fuses[site]>>2)^(fuses[site]>>1))& 1);
		h3_map[site] = (((fuses[site]>>10)^(fuses[site]>>9)^(fuses[site]>>8)^(fuses[site]>>7)^(fuses[site]>>6)^(fuses[site]>>5)^(fuses[site]>>4))& 1);
		h4_map[site] = (~((h3_map[site])^(h2_map[site])^(h1_map[site])^(h0_map[site])^(fuses[site]>>10)^(fuses[site]>>9)^(fuses[site]>>8)^(fuses[site]>>7)^(fuses[site]>>6)^(fuses[site]>>5)^(fuses[site]>>4)^(fuses[site]>>3)^(fuses[site]>>2)^(fuses[site]>>1)^(fuses[site]>>0))& 1);
		hamming_code[site]=(h0_map[site]*1)+(h1_map[site]*2)+(h2_map[site]*4)+(h3_map[site]*8)+(h4_map[site]*16);
		msLogResult( site, DSIndex, hamming_code[site] );
	}
	DSIndex++;

	if	(	(trim_debug==2)	    // Either set for unconditional trim
		||	((trim_debug==0)	// or, trim permitted
			&&(temperature==HOT)	// in the right pass, hot FT
			&&(limits==FT_LIMITS)
		)	)
	/*********************** Zap the chosen fuses **********************/
	{

//blow H0///////////////////////////////////////////////////////////////////////
		FOR_EACH_SITE(site, NUM_SITES)			
			if	((trim_state[site]< 2) && (h0_map[site]==1) && (fuses_were[site] < 0x0800))  
			{
				zap_map[site]=TRUE;
				fuses[site] = fuses[site] + 0x0800; //now that you blew this bit add it to the fuse map.
			}
			else
				zap_map[site]=FALSE;
			
		zap_serial("0000 0000 0101", zap_map);	
		zap_serial("0001 0000 0101", zap_map);	
		zap_serial("0000 0000 0101", zap_map);	// pre trim state
		zap_serial("0000 0000 1000", zap_map);	
		zap_serial("0100 0000 1000", zap_map);	
		zap_serial("0000 0000 1000", zap_map);	// Set the bit
		zap_serial("0000 0000 0111", zap_map);	
		zap_serial("0001 0000 0111", zap_map);	
		zap_serial("0000 0000 0111", zap_map);	// blows the fuse
		zap_serial("0000 0000 0101", zap_map);  
		zap_serial("0001 0000 0101", zap_map);  
		zap_serial("0000 0000 0101", zap_map);  // post trim state
//blow H1///////////////////////////////////////////////////////////////////////
		FOR_EACH_SITE(site, NUM_SITES)			
			if	((trim_state[site]< 2) && (h1_map[site]==1) && (fuses_were[site] < 0x0800))  
			{
				zap_map[site]=TRUE;
				fuses[site] = fuses[site] + 0x1000; //now that you blew this bit add it to the fuse map.
			}
			else
				zap_map[site]=FALSE;
			
		zap_serial("0000 0000 0101", zap_map);	
		zap_serial("0001 0000 0101", zap_map);	
		zap_serial("0000 0000 0101", zap_map);	// pre trim state
		zap_serial("0000 0001 0000", zap_map);	
		zap_serial("0100 0001 0000", zap_map);	
		zap_serial("0000 0001 0000", zap_map);	// Set the bit
		zap_serial("0000 0000 0111", zap_map);	
		zap_serial("0001 0000 0111", zap_map);	
		zap_serial("0000 0000 0111", zap_map);	// blows the fuse
		zap_serial("0000 0000 0101", zap_map);  
		zap_serial("0001 0000 0101", zap_map);  
		zap_serial("0000 0000 0101", zap_map);  // post trim state			
//blow H2///////////////////////////////////////////////////////////////////////
		FOR_EACH_SITE(site, NUM_SITES)			
			if	((trim_state[site]< 2) && (h2_map[site]==1) && (fuses_were[site] < 0x0800))  
			{
				zap_map[site]=TRUE;
				fuses[site] = fuses[site] + 0x2000; //now that you blew this bit add it to the fuse map.
			}
			else
				zap_map[site]=FALSE;
			
		zap_serial("0000 0000 0101", zap_map);	
		zap_serial("0001 0000 0101", zap_map);	
		zap_serial("0000 0000 0101", zap_map);	// pre trim state
		zap_serial("0000 0010 0000", zap_map);	
		zap_serial("0100 0010 0000", zap_map);	
		zap_serial("0000 0010 0000", zap_map);	// Set the bit
		zap_serial("0000 0000 0111", zap_map);	
		zap_serial("0001 0000 0111", zap_map);	
		zap_serial("0000 0000 0111", zap_map);	// blows the fuse
		zap_serial("0000 0000 0101", zap_map);  
		zap_serial("0001 0000 0101", zap_map);  
		zap_serial("0000 0000 0101", zap_map);  // post trim state			
//blow H3////////////////////////////////////////////////////////////////////////
		FOR_EACH_SITE(site, NUM_SITES)			
			if	((trim_state[site]< 2) && (h3_map[site]==1) && (fuses_were[site] < 0x0800))  
			{
				zap_map[site]=TRUE;
				fuses[site] = fuses[site] + 0x4000; //now that you blew this bit add it to the fuse map.
			}
			else
				zap_map[site]=FALSE;
			
		zap_serial("0000 0000 0101", zap_map);	
		zap_serial("0001 0000 0101", zap_map);	
		zap_serial("0000 0000 0101", zap_map);	// pre trim state
		zap_serial("0000 0100 0000", zap_map);	
		zap_serial("0100 0100 0000", zap_map);	
		zap_serial("0000 0100 0000", zap_map);	// Set the bit
		zap_serial("0000 0000 0111", zap_map);	
		zap_serial("0001 0000 0111", zap_map);	
		zap_serial("0000 0000 0111", zap_map);	// blows the fuse
		zap_serial("0000 0000 0101", zap_map);  
		zap_serial("0001 0000 0101", zap_map);  
		zap_serial("0000 0000 0101", zap_map);  // post trim state			
//blow H4////////////////////////////////////////////////////////////////////////
		FOR_EACH_SITE(site, NUM_SITES)			
			if	((trim_state[site]< 2) && (h4_map[site]==1) && (fuses_were[site] < 0x0800))  
			{
				zap_map[site]=TRUE;
				fuses[site] = fuses[site] + 0x8000; //now that you blew this bit add it to the fuse map.
			}
			else
				zap_map[site]=FALSE;
			
		zap_serial("0000 0000 0101", zap_map);	
		zap_serial("0001 0000 0101", zap_map);	
		zap_serial("0000 0000 0101", zap_map);	// pre trim state
		zap_serial("0000 1000 0000", zap_map);	
		zap_serial("0100 1000 0000", zap_map);	
		zap_serial("0000 1000 0000", zap_map);	// Set the bit
		zap_serial("0000 0000 0111", zap_map);	
		zap_serial("0001 0000 0111", zap_map);	
		zap_serial("0000 0000 0111", zap_map);	// blows the fuse
		zap_serial("0000 0000 0101", zap_map);  
		zap_serial("0001 0000 0101", zap_map);  
		zap_serial("0000 0000 0101", zap_map);  // post trim state

		test_mode_load_serial(7, "0000 0000 0000");   
		test_mode_load_serial(7, "0001 0000 0000");   
		test_mode_load_serial(7, "0100 0000 0000"); //set bits back to zero  
		test_mode_load_serial(7, "0000 0000 0000");   //shut off high voltage mode after trimming
												
	}	// end if OK to blow fuses

	mpuset( MPU88_VBB_GP, MPU_FV_HI_CHAN, MPU_40V_40MA, 11, 0.04, -0.04 );	// vbb down
	lwait(2000);
////////// blow metal lockbit////////////////////////////////////////////////////////// 
	test_mode_load_serial(7, "0000 0000 0101");
	test_mode_load_serial(7, "0001 0000 0101");
	test_mode_load_serial(7, "0000 0000 0101"); //turn on high voltage
	lwait(2000);
	mpumi(MPU88_VBB_GP, 300, 13.0 );
	groupgetresults( results, NUM_SITES );

	test_mode_load_serial(7, "0000 0000 0111");
	test_mode_load_serial(7, "0001 0000 0111");
	test_mode_load_serial(7, "0000 0000 0111");//turn on zap with no fuses selected to measure differance.
	lwait(2000);
	mpumi(MPU88_VBB_GP, 300, 13.0 );
	groupgetresults( results2, NUM_SITES );

	test_mode_load_serial(7, "0000 0000 0101");
	test_mode_load_serial(7, "0001 0000 0101");
	test_mode_load_serial(7, "0000 0000 0101"); //turn on high voltage

//calculate to see if lock bit is blown, initial//
	FOR_EACH_SITE(site, NUM_SITES)
	{
		lockidiff[site] = 1E3*(results2[site].value - results[site].value);  //subtract, change to milliamps
		if (lockidiff[site] > 0.150){
			LB_Blown[site] = 0;
			lb_zap_map[site] =1;}
		else{
			LB_Blown[site] = 1;	
			lb_zap_map[site] =0;}
		msLogResult(site, DSIndex , LB_Blown[site] );
	}
	DSIndex++;
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	if(location == PACKAGETEST && GetUserSwitch(GP4))
	{
		mpuset( MPU88_VBB_GP, MPU_FV_HI_CHAN, MPU_40V_40MA, 14.5, 0.04, -0.04 );	// vbb up
		lwait(2000);
		zap_serial("0000 0000 1101", lb_zap_map);	
		zap_serial("0001 0000 1101", lb_zap_map);	
		zap_serial("0000 0000 1101", lb_zap_map);	// blows the metal fuse
		lwait(1000);
		mpuset( MPU88_VBB_GP, MPU_FV_HI_CHAN, MPU_40V_40MA, 11, 0.04, -0.04 );	// vbb up
	}

	test_mode_load_serial(7, "0000 0000 0101");
	test_mode_load_serial(7, "0001 0000 0101");
	test_mode_load_serial(7, "0000 0000 0101");//high voltage

	test_mode_load_serial(7, "0000 0000 0000");
	test_mode_load_serial(7, "0001 0000 0000");
	test_mode_load_serial(7, "0000 0000 0000");//shut down high voltage

	test_mode_load_serial(7, "0000 0000 0101");
	test_mode_load_serial(7, "0001 0000 0101");
	test_mode_load_serial(7, "0000 0000 0101");//high voltage again
	lwait(2000);
	mpumi(MPU88_VBB_GP, 300, 13.0 );
	groupgetresults( results, NUM_SITES );

	test_mode_load_serial(7, "0000 0000 0111");
	test_mode_load_serial(7, "0001 0000 0111");
	test_mode_load_serial(7, "0000 0000 0111");//zap condition
	lwait(2000);
	mpumi(MPU88_VBB_GP, 300, 13.0 );
	groupgetresults( results2, NUM_SITES );

	test_mode_load_serial(7, "0000 0000 0101");
	test_mode_load_serial(7, "0001 0000 0101");
	test_mode_load_serial(7, "0000 0000 0101"); //high voltage

	test_mode_load_serial(7, "0000 0000 0000");
	test_mode_load_serial(7, "0001 0000 0000");
	test_mode_load_serial(7, "0000 0000 0000"); //shut down high voltage

//calculate to see if lock bit is blown, final time//	
	FOR_EACH_SITE(site, NUM_SITES)
	{
		lockidiff[site] = 1E3*(results2[site].value - results[site].value);  //subtract, change to milliamps
		if (lockidiff[site] > 0.150)
			LB_Blown[site] = 0;
		else
			LB_Blown[site] = 1;	
	}

	mpuset( MPU88_VBB_GP, MPU_FV_HI_CHAN, MPU_40V_40MA, trim_vbb, 0.04, -0.04 );	// vbb up
	lwait(2000);

//	dpinforce(DP12_RST, "0", DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL );// Sleep  
//	lwait		( 1000 );
//	dpinforce(DP12_RST, "1", DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL );// Sleep  
//	lwait		( 1000 );
//	Unlock_testregs();
//	CP_off(); 
//	test_mode_load_serial(2, "0000 0000 0000");
	test_mode_load_serial(0, "0000 1000 0000");   //SDO set to high impedance

	Measure_Fuses (DSIndex);
	SetSubTestNumber( SubTestNmbr[DSIndex] );
	qmsset	( QMS0_GP, QMS_OFF, QMS_100KHZ );

	FOR_EACH_SITE(site, NUM_SITES)
	{
		if(fuses[site]!=fuse_map[site])
			fuses_changed[site] = fuses[site];
		else
			fuses_changed[site] = 0;

		msLogResult(site, DSIndex , fuses_changed[site] );  //log the calculated vs actual fuse status
	
		fuses_changed[site] = (hamming_code[site])^(fuse_map[site]>>11); 

		msLogResult(site, DSIndex+1 , fuses_changed[site] );  //log check the calculated hamming vs actual hamming.
		msLogResult(site, DSIndex+2 , LB_Blown[site] );  //log the post lock bit status
	}
	if(fastBin()) return( msSiteStat( MS_ALL ) );
	DSIndex+=2;
//	test_mode_load_serial(0, "0000 0000 0000"); //shut down high voltage



		     
    /////////////////////////
    // Clean Up Code
	dpinforce	( DP12_RST,	"0", vdd, 0.0, MS_ALL );
	cbitopen(
				C0_APU0_to_DIAG_or_CSAP,
				C7_5UF_to_BLEEDER_or_VBB,
				C11_5UF_to_BLEEDER_or_VREG
				);
//	apu12set(APU16_VDD_GP,		APU12_FV, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	apu12set(APU21_VREG_SC_GP,  APU12_OFF, vreg, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	mpuset( MPU88_VBB_GP, MPU_FV_HI_CHAN, MPU_40V_400MA, 1.0, 0.4, -0.4 );	// vbb up
//	apu12set(APU4_SDO_CSCP_GP,	APU12_OFF, 1.0, APU12_3p6V, APU12_100UA, APU12_PIN_TO_VI );
	apu12set(APU6_RESET_OPAP_GP,APU12_OFF, 1.0, APU12_3p6V, APU12_100UA, APU12_PIN_TO_VI );
	apu12set( APU0_DIAG_CSAP_GP,	 APU12_OFF, 10, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );	
	apu12set( APU1_STR_CSAO_CSAM_GP,	 APU12_OFF, 10, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//	apu12set(APU16_VDD_GP,		APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	mpuset( MPU88_VBB_GP, MPU_OFF, MPU_40V_400MA, 1.0, 0.4, -0.4 );	// vbb up
	dpinforce	( DP12_RST,	"-", DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL );
	dpinforce	( DP1_STR,	"-", DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL );
	dpinforce	( DP2_SCK,	"-", DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL );
	dpinforce	( DP3_SDI,	"-", DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL );
	dpinforce	( DP4_SDO,	"-", DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL );
	dpinforce	( DP6_AHI,	"-", DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL );
	cbitopen(
				C1_APU1_2_3_to_SPI_IN_or_AMPS,
				C4_APU4_to_SDO_or_CSCP,
				C6_APU6_to_RESET_or_OPAP,
				C10_CSAM_CSCM_to_DGS_or_SERVO,
				C31_AMP_INPUTS_to_CLOSED_LOOP_FEEDBACK_or_SERVO,
				C39_OPAM_to_NORMAL_or_UNITY_GAIN
				);
	gpropenm(
				GPM2_UP1_UP9_FLT_OR_APU10_APU58,
				GPM18_UP5_UP13_FLT_OR_APU34_APU82
				);
	hcmuxclr();
		
    return( msSiteStat( MS_ALL ) ); // Return w/status
} // END_ETS_PRGFLOW_FUNC

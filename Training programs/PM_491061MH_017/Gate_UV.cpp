#include	"includes.h"

// Test Function: GateUV
ETS_PRGFLOW_FUNC GateUV( int DSIndex, LPCTSTR TestLabel )
{
	SetTestNumber( TestNmbr[DSIndex] );
	SetSubTestNumber( SubTestNmbr[DSIndex] );

	//if( stop_on_break )
	//	lwait( 1 );
	//
	//ACCUMULATOR_STR accum[NUM_SITES];

	//RESULTS_STR	index[NUM_SITES],
	//			falling[NUM_SITES],
	//			rising[NUM_SITES];

	//if( location == PROBETEST )
	//	return( msSiteStat( MS_ALL ) );

	//int				dss_divider,
	//				output,
	//				site,
	//				Gate_SPU = SPU2_MTX_VREG_UP3_CC_GP;

	//double			vbb			= VBB_NOM,
	//				vreg		= 8.0;

	//char			*ph[] = {"GLA","GLB","GLC","GHA","GHB","GHC"};

	//sp100set( SPU3_UP4_VBB_S1_GP, SP_FV, 0.0, SP_100V, SP_100MA );
	//lwait( 1 MS );

	//gprclosem (	GPM_MPUtoGNDorDIFF_GP,			// Float MPU\HCM lines
	//			GPM_HCM15toH_onlyorH_and_L_GP,
	//			GPM_HCM13toH_onlyorH_and_L_GP );		
	//gprclosek(  GPK_SPU2toGNDorDIFF_GP );			// float SPU2

	//cbitclose(	C38_MTXtoMPUHLorIGandDIAG,
	//			C7_2p2UFtoBLEEDERorVBB,
	//			C11_2p2UFtoBLEEDERorVREG);

	//cbitopen( A4911C20_QMStoK51orMTX, A4911C51_QMS_MUX  );
	//								   	
	//maton(MTX_SPU2L_GP,MTX3_MPU88A_L_DIF_HCM_GP, FALSE );
	//maton(MTX_SPU2H_GP,MTX2_MPU88A_H_HCM_GP, FALSE );

	//lwait(3 MSEC);	// for CBIT relays

	//sp100set( SPU3_UP4_VBB_S1_GP, SP_FV, vbb, SP_100V, SP_100MA );
	//lwait	( 2 MS );
	//apu12set(A4911APU15_VREG_CP1_GP, APU12_FV, vreg, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

	//dpinforce(DP15_GLC_CS /*4911 CSAMP*/, "0", 2.5, 0.0, MS_ALL );
	//	
	/////////////////////////////////////////////
	////	                         H H H
	////	                         A B C  R
	////	                       E |L|L|L S
	////                         N |A|B|C T
	//dpinforce("ParallelPins", "0 000000 1", DIG_HI, DIG_LO, MS_ALL );	// Wake 

	//mcuconnect	(MCU_CH0, "GROUP%d, GROUP%d",Gate_SPU, QMS0_GP );

	//qmsset		( QMS0_GP, QMS_5V, QMS_100KHZ );
	//qmsadcmode	( QMS0_GP, QMS_ADC16 );

	//serialIO->write( CONFIG_6, VRG_11V | VPT_PHASE_DEFAULT, CUSTOMER_WRITE );
	//serialIO->write( 0x19, 0x7E, CUSTOMER_WRITE );		//Mask all Faults
	//serialIO->write( 0x1A, 0x37E, CUSTOMER_WRITE );	//Mask all Faults	
	//serialIO->write( 0x1B, 0x3C0, CUSTOMER_WRITE );	//Mask all Faults
	//serialIO->run();

	/////////////////////////////////////////////
	////	                         H H H
	////	                         A B C  R
	////	                       E |L|L|L S
	////                         N |A|B|C T
	//dpinforce("ParallelPins", "1 000000 1", DIG_HI, DIG_LO, MS_ALL );	// Wake 
	//
	//if( location == PACKAGETEST )
	//{
	//	cbitclose(	A4911C1_APUtoSTR_SDI_SCKorCS1M_CS2M_CP2 );
	//}
	//else
	//{
	//	cbitopen(	A4911C1_APUtoSTR_SDI_SCKorCS1M_CS2M_CP2 );

	//}

	//cbitclose(	A4911C31_AMP_INPUTStoGND_DIVorAPU,
	//			A4911C0_APUtoDIAGorCS1P );
	//cbitopen(	A4911C10_CSxMtoAGNDorAPU ); 

	////dpinforce(DP15_GLC_CS /*4911 CSAMP*/, "1", 2.5, 0.0, MS_ALL );	//with 4x buffer, this brings CS1x to 10V for TM
	//apu12set( A4911APU9_DIAG_CS1P_GP , APU_FV, 10, APU_10V, APU_1MA, PIN_TO_VI );
	//apu12set( A4911APU17_STR_CS1M_GP , APU_FV, 10, APU_10V, APU_1MA, PIN_TO_VI );	
	//lwait	(1 MS);

	//dss_divider = (int)(MASTER_CLOCK_FREQ_50MHZ/(FREQ_5MHZ));	
	//dpinperiod( dss_divider );
	//Test_Mode_Key();																// unlock the test mode registers
	//dss_divider = (int)(MASTER_CLOCK_FREQ_50MHZ/(FREQ_10MHZ));	
	//dpinperiod( dss_divider );

	//apu12set( A4911APU9_DIAG_CS1P_GP , APU_FV, 0, APU_10V, APU_1MA, PIN_TO_VI );
	//apu12set( A4911APU17_STR_CS1M_GP , APU_FV, 0, APU_10V, APU_1MA, PIN_TO_VI );	

	//cbitopen(	A4911C31_AMP_INPUTStoGND_DIVorAPU ); 
	//
	//apu12set( A4911APU9_DIAG_CS1P_GP , APU_OFF, 0, APU_10V, APU_1MA, PIN_TO_VI );
	//apu12set( A4911APU17_STR_CS1M_GP , APU_OFF, 0, APU_10V, APU_1MA, PIN_TO_VI );	
	//
	//for( output = 0; output < 6; output++)
	//{
	//	switch (output)
	//	{
	//		case 0:	
	//			hcmuxon( MPUH_HCM2_GP, HCMxA_Relay, HCMUX_RESET_ON, HCMUX_WAIT_OFF );	// GLA
	//			hcmuxon( MPU_HCM3_GP, HCMxD_Relay, HCMUX_RESET_ON, HCMUX_WAIT_ON );		// VREG 

	//			serialIO->write( TM_R0, MUX_VGS_UV_ALO | SDO_EN | MUX_ON_SDO, TEST_WRITE );
	//			serialIO->run();

	//			///////////////////////////////////////////
	//			//	                         H H H
	//			//	                         A B C  R
	//			//	                       E |L|L|L S
	//			//                         N |A|B|C T
	//			dpinforce("ParallelPins", "1 010000 1", DIG_HI, DIG_LO, MS_ALL );	// Wake 

	//		break;
	//		
	//		case 1:	
	//			hcmuxon( MPUH_HCM2_GP, HCMxB_Relay, HCMUX_RESET_ON, HCMUX_WAIT_ON );		// GLB
	//			
	//			serialIO->write( TM_R0, MUX_VGS_UV_BLO | SDO_EN | MUX_ON_SDO, TEST_WRITE );
	//			serialIO->run();

	//			///////////////////////////////////////////
	//			//	                         H H H
	//			//	                         A B C  R
	//			//	                       E |L|L|L S
	//			//                         N |A|B|C T
	//			dpinforce("ParallelPins", "1 000100 1", DIG_HI, DIG_LO, MS_ALL );	// Wake 

	//		break;
	//		
	//		case 2:	
	//			hcmuxon( MPUH_HCM2_GP, HCMxC_Relay, HCMUX_RESET_ON, HCMUX_WAIT_ON );		// GLC

	//			serialIO->write( TM_R0, MUX_VGS_UV_CLO | SDO_EN | MUX_ON_SDO, TEST_WRITE );
	//			serialIO->run();

	//			///////////////////////////////////////////
	//			//	                         H H H
	//			//	                         A B C  R
	//			//	                       E |L|L|L S
	//			//                         N |A|B|C T
	//			dpinforce("ParallelPins", "1 000001 1", DIG_HI, DIG_LO, MS_ALL );	// Wake 


	//		break;

	//		case 3:	
	//			hcmuxoff( HCMUX_ALL, HCMUX_FS_ALL, HCMUX_WAIT_OFF );

	//			hcmuxon( MPUH_HCM0_GP, HCMxA_Relay, HCMUX_RESET_ON, HCMUX_WAIT_OFF );	// GHA
	//			hcmuxon( MPU_HCM1_GP, HCMxA_Relay, HCMUX_RESET_ON, HCMUX_WAIT_ON );		// CA
	//			
	//			serialIO->write( TM_R0, MUX_VGS_UV_AHI | SDO_EN | MUX_ON_SDO, TEST_WRITE );
	//			serialIO->run();
	//
	//			///////////////////////////////////////////
	//			//	                         H H H
	//			//	                         A B C  R
	//			//	                       E |L|L|L S
	//			//                         N |A|B|C T
	//			dpinforce("ParallelPins", "1 100000 1", DIG_HI, DIG_LO, MS_ALL );	// Wake 

	//		break;
	//		
	//		case 4:	
	//			
	//			hcmuxon( MPUH_HCM0_GP, HCMxB_Relay, HCMUX_RESET_ON, HCMUX_WAIT_OFF );	// GHB
	//			hcmuxon( MPU_HCM1_GP, HCMxB_Relay, HCMUX_RESET_ON, HCMUX_WAIT_ON );	// CB

	//			serialIO->write( TM_R0, MUX_VGS_UV_BHI | SDO_EN | MUX_ON_SDO, TEST_WRITE );
	//			serialIO->run();

	//			///////////////////////////////////////////
	//			//	                         H H H
	//			//	                         A B C  R
	//			//	                       E |L|L|L S
	//			//                         N |A|B|C T
	//			dpinforce("ParallelPins", "1 001000 1", DIG_HI, DIG_LO, MS_ALL );	// Wake 
	//		break;

	//		case 5:	
	//			
	//			hcmuxon( MPUH_HCM0_GP, HCMxC_Relay, HCMUX_RESET_ON, HCMUX_WAIT_OFF );	// GHC
	//			hcmuxon( MPU_HCM1_GP, HCMxC_Relay, HCMUX_RESET_ON, HCMUX_WAIT_ON );	// CC

	//			serialIO->write( TM_R0, MUX_VGS_UV_CHI | SDO_EN | MUX_ON_SDO, TEST_WRITE );
	//			serialIO->run();

	//			///////////////////////////////////////////
	//			//	                         H H H
	//			//	                         A B C  R
	//			//	                       E |L|L|L S
	//			//                         N |A|B|C T
	//			dpinforce("ParallelPins", "1 000010 1", DIG_HI, DIG_LO, MS_ALL );	// Wake 

	//		break;
	//	}

	//	sp100set(Gate_SPU, SP_FVAWG, 0.0, SP_10V, SP_2A );
	//	sp100clamp( Gate_SPU, 100, 100, 25, 25 ); //Full 10V, but limit to 500mA
	//	sp100awgselect(Gate_SPU, GATE_UV_AWG );
	//	
	//	mcurun		( GATEUV_SEQ, MCU_NODIGITAL, 1 );
	//	
	//	namearray	( GATE_UV_CAP, NAMEARRAY_QMS_DSP, QMS0_GP, 1 );

	//	if (drv.Which_Plot( UV_PLOTS ))
	//	{
	//		plotoverlay	( GATE_UV_AWG,ADD_OVERLAY);
	//		sprintf				( buff, "Gate UV AWG %s", ph[output]);	
	//		plotoverlaytitles	( buff, "Time");
	//		dsp_dsptohost(GATE_UV_CAP,GATE_UV_CAP,1,GATE_UV_PTS);
	//		plotoverlay	( GATE_UV_CAP, SHOW_OVERLAY);
	//	} 
	//	
	//	dspwhereat(GATE_UV_CAP, 1, GATE_UV_PTS/*/2*/, 0.5);
	//	groupgetresults(index, NUM_SITES);
	//	FOR_EACH_SITE(site)
	//	{
	//		if(index[site].value == FLT_MAX||index[site].value == 0)
	//		{
	//			index[site].value = 1; 
	//		}
	//		accum[site].start = (int)index[site].value;
	//		accum[site].stop = (int)index[site].value;
	//	}
	//	groupsetaccumulator(accum, NUM_SITES);
	//	average(GATE_UV_AWG, USE_ACCUM, USE_ACCUM);
	//	groupgetresults(falling, NUM_SITES);
	//	msLogResultAll(DSIndex++, falling, NUM_SITES);
	//	if(fastBin()) return( msSiteStat( MS_ALL ) );

	//	//dspwhereat(GATE_UV_CAP, GATE_UV_PTS/2, GATE_UV_PTS, 2.9);
	//	//groupgetresults(index, NUM_SITES);
	//	//FOR_EACH_SITE(site)
	//	//{
	//	//	if(index[site].value == FLT_MAX||index[site].value == 0)
	//	//	{
	//	//		index[site].value = 1; 
	//	//	}
	//	//	accum[site].start = (int)index[site].value;
	//	//	accum[site].stop = (int)index[site].value;
	//	//}
	//	//groupsetaccumulator(accum, NUM_SITES);
	//	//average(GATE_UV_AWG, USE_ACCUM, USE_ACCUM);
	//	//groupgetresults(rising, NUM_SITES);
	//	//msLogResultAll(DSIndex++,rising,NUM_SITES);
	//	//if(fastBin()) return( msSiteStat( MS_ALL ) );

	//	//// Hysteresis calculation
	//	//FOR_EACH_SITE(site)
	//	//{
	//	//	msLogResult(site, DSIndex, ((rising[site].value - falling[site].value)*1E3));
	//	//}
	//	//DSIndex++;
	//	DSIndex+=2;
	//	SetSubTestNumber(SubTestNmbr[DSIndex]);

	//	sp100set(Gate_SPU, SP_OFF, 0.0, SP_10V, SP_200MA );

	//	
	//	if (fastBin()) return( msSiteStat( MS_ALL ) );	

	//}

	/////////////////////////////////////////////
	////	                         H H H
	////	                         A B C  R
	////	                       E |L|L|L S
	////                         N |A|B|C T
	//dpinforce("ParallelPins", "0 000000 0", DIG_HI, DIG_LO, MS_ALL );	// Sleep

	//sp100set(Gate_SPU,SP_OFF, 0.0, SP_10V, SP_20UA );
	//sp100clamp( Gate_SPU, 100, 100, 100, 100 ); //Full 10V, but limit to 500mA

	//apu12set(A4911APU15_VREG_CP1_GP, APU12_OFF, vreg, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );


	//gpropenm (	GPM_MPUtoGNDorDIFF_GP,			// Float MPU\HCM lines
	//			GPM_HCM15toH_onlyorH_and_L_GP,
	//			GPM_HCM13toH_onlyorH_and_L_GP );	

	//gpropenk(	GPK_SPU2toGNDorDIFF_GP );			// float SPU2 

	//cbitopen(	C38_MTXtoMPUHLorIGandDIAG,	//MPU\QMS to MTX
	//			A4911C20_QMStoK51orMTX,		
	//			A4911C51_QMS_MUX,
	//			C7_2p2UFtoBLEEDERorVBB,
	//			C11_2p2UFtoBLEEDERorVREG );		
	//cbitclose(	C57_SxtoPGND, A4911C58_LSSxtoPGND  );

	//hcmuxoff( HCMUX_ALL, HCMUX_FS_ALL, HCMUX_WAIT_OFF );

	//matoff(MTX_SPU2L_GP,MTX3_MPU88A_L_DIF_HCM_GP, FALSE );
	//matoff(MTX_SPU2H_GP,MTX2_MPU88A_H_HCM_GP, FALSE );

	//mcuconnect	(MCU_CHLOFF, "GROUP%d, GROUP%d",Gate_SPU, QMS0_GP );

	//qmsset		( QMS0_GP, QMS_OFF, QMS_100KHZ );
	//qmsadcmode	( QMS0_GP, QMS_ADC_OFF );
	
    return( msSiteStat( MS_ALL ) ); // Return w/status
} // END_ETS_PRGFLOW_FUNC

#include	"includes.h"

int			gate_peakI_rev1( int &DSIndex );			// Old version - Do not use for production
int			gate_peakI_rev2( int &DSIndex );			// Updated version

// Test Function: Gate_Currents
ETS_PRGFLOW_FUNC Gate_Currents( int DSIndex, LPCTSTR TestLabel )
{
	int			site;
	// This will switch between the old and new versions of the peak current tests
	bool		rev2_code_enable=true;

	int _DSIndex = DSIndex;
	char* testName = ConvertTestLabeltoChar(TestLabel);

	//if(temperature == ROOM && limits == FT_LIMITS)
	//{
	//	return( msSiteStat( MS_ALL ) ); // Return w/status
	//}
	if(location == PROBETEST)
	{
		return( msSiteStat( MS_ALL ) ); // Return w/status
	}

	CPP_TT_LOGGING_v2(1, 1, _DSIndex,testName); //start TestTime Logging

    // Update test numbering information
    SetTestNumber( TestNmbr[DSIndex] );
    SetSubTestNumber( SubTestNmbr[DSIndex] );

	// Used for the OnFailSite() routine
	FOR_EACH_SITE( site )
		gate_peakI_active[site]=true;

	// New or Old code...
	if( rev2_code_enable )
		gate_peakI_rev2( DSIndex );
	else
		gate_peakI_rev1( DSIndex );

	FOR_EACH_SITE( site )
		gate_peakI_active[site]=false;


	CPP_TT_LOGGING_v2(1, 0, _DSIndex, testName); //stop TestTime Logging
	delete[] testName; testName = NULL; // Good practice to prevent dangling pointers.

    return( msSiteStat( MS_ALL ) ); // Return w/status


} // END_ETS_PRGFLOW_FUNC


int	gate_peakI_rev1( int &DSIndex )
{

	if (0)        //GetUserSwitch(GP5) )
	{
		lwait(1000 MS);
	}

	RESULTS_STR		GH_Peak_Pull_Up_I[NUM_SITES], 
					GH_Peak_Pull_Down_I[NUM_SITES];
	RESULTS_STR		GL_Peak_Pull_Up_I[NUM_SITES], 
					GL_Peak_Pull_Down_I[NUM_SITES];	

	int	phase,
		site;

	cbitclose(	C7_2p2UF_to_BLEEDER_or_VBB,
				C9_APU_to_CP1_or_VREG,
				C11_2p2UF_to_BLEEDER_or_VREG,
				C22_DPIN_to_HA_LA,
				C41_GHX_to_HCM_or_DPIN,
				C43_DPIN_CSO_MUX,
				C44_DPIN_to_GHx_GLx_CSAMP_or_SAL_SBL_SCL,
				C45_DPIN_to_HB_LB,
				C48_DPIN_to_HC_LC,
				C58_LSSx_to_PGND);
	lwait(3 MS);

	cbitopen(	C14_K15_to_NC_GHB_or_GHA_GHC,
				C16_K17_to_NC_GLB_or_GLA_GLC,
				C26_BUFFER_OUTPUT_MUX,
				C36_BUFFER_OUTPUT_MUX );
	lwait(3 MS);
	
	gprclosem(	GPM_UP4_SPU_GP,
				GPM_HCM15_to_H_only_or_H_and_L_GP,
				GPM_MPU_to_GND_or_DIFF_GP,
				GPK_QMS0_to_GND_or_DIFF_GP,
				GPM_UP1_SPU_GP,
				GPM_UP2_SPU_GP,
				GPM_UP3_SPU_GP );
	lwait(3 MS);

	gprclosek(	GPK19_APU44_FLT_APU32,
				GPK26_SPU3L_GND_SPU3LDIF,
				GPK_QMS0_to_GND_or_DIFF_GP );

	lwait(3 MS );
	
	dspfreedata_all();
				
	sp100set(SPU3_UP4_VBB_S1_GP, SP_FV, 12, SP_100V, SP_500MA);	

	///////////////////////////////////////////
	//	                         H H H
	//	                         A B C  R
	//	                       E |L|L|L S
	//                         N |A|B|C T
	dpinforce("ParallelPins", "1 000000 1", 5.0, DIG_LO, MS_ALL );	// Wake
	lwait(3 MS );

	FOR_EACH_SITE( site )
	{
		payload[site] = VRG_11V /*| VIO_setting*/;				
	}
	serial_write( CONFIG_6, payload, CUSTOMER_WRITE, NULL );

	mask_all_faults();
   
	FOR_EACH_SITE( site )
	{
		payload[site] = 0x0;				
	}
	serial_write( SOF_0, payload, CUSTOMER_WRITE );

	FOR_EACH_SITE( site )
	{
		payload[site] = 0x0;			
	}
	serial_write( SOF_1, payload, CUSTOMER_WRITE );

	apu12setcapload(APU22_CC_SC_GP, APU12_FV, 12.0, APU12_30V, APU12_100MA, 1.0, APU12_PIN_TO_VI);

	for(phase=0; phase<NUM_PHASES; phase++)
	{

		/////////////////////////////////////////////
		//	GHx Pull Up Current
		/////////////////////////////////////////////

		//hcmuxon(MPUH_HCM0_GP, phase == 0 ? HCMxA_Relay : HCMxA_F_Relay, HCMUX_RESET_ON, HCMUX_WAIT_ON );
		hcmuxon(MPUH_HCM0_GP, HCMxA_F_Relay, HCMUX_RESET_ON, HCMUX_WAIT_ON );
		hcmuxon(MPU_HCM3_GP, HCMxA_Relay, HCMUX_RESET_ON, HCMUX_WAIT_ON );
		lwait(3 MS );

		switch (phase)
		{
			case(GATEA):	
	
				break;
			case(GATEB):
	
				gprclosek(20);
				lwait(3 MS );
				break;
			case(GATEC):
	
				gprclosek(20);
				gprclosek(23);
				lwait(3 MS );
				break;
		} // end switch (phase)

		mpuset( MPU_GP, MPU_FV_HI_CHAN, MPU_40V_40A, 10, 7.5, -7.5 );

		Read_Serial( DIAG_0 );
		Read_Serial( DIAG_1 );
		Read_Serial( DIAG_2 );
		Read_Serial( STATUS );
		lwait(3 MS );

		switch (phase)
		{
			case(GATEA):	

				///////////////////////////////////////////
				//	                         H H H
				//	                         A B C  R
				//	                       E |L|L|L S
				//                         N |A|B|C T
				dpinforce("ParallelPins", "1 100000 1", DIG_HI, DIG_LO, MS_ALL );	// Start with Ahi
				lwait(3 MS );
				break;
			case(GATEB):
				///////////////////////////////////////////
				//	                         H H H
				//	                         A B C  R
				//	                       E |L|L|L S
				//                         N |A|B|C T
				dpinforce("ParallelPins", "1 001000 1", DIG_HI, DIG_LO, MS_ALL );	// Start with Bhi
				lwait(3 MS );
				break;
			case(GATEC):
				///////////////////////////////////////////
				//	                         H H H
				//	                         A B C  R
				//	                       E |L|L|L S
				//                         N |A|B|C T
				dpinforce("ParallelPins", "1 000010 1", DIG_HI, DIG_LO, MS_ALL );	// Start with Chi
				lwait(3 MS );
				break;
		} // end switch (phase)

		qmsset( QMS0_GP, QMS_2V, QMS_4MHZ );
		qmsadcmode(QMS0_GP, QMS_ADC12);
		lwait(3 MS);
		
		mcumode(MCU_CH0, MCU_CLK, 5, MCU_CLKA, MCU_TRIGNORMAL, 0);
		mcuconnect(MCU_CH0, "GROUP%d", QMS0_GP);

		lwait(7 MS);
		mcurun("1p5k sequence", "ShortLow");

		namearray("GHPUP", NAMEARRAY_QMS_DSP, QMS0_GP, 1);
		dsppeak("GHPUP", 1, 150, PEAK_HI);
		groupgetresults(GH_Peak_Pull_Up_I, NUM_SITES);
		msScaleDataAll(-1E3, GH_Peak_Pull_Up_I, NUM_SITES);
		msLogResultAll(DSIndex++, GH_Peak_Pull_Up_I, NUM_SITES);

		///////////////////////////////////////////////////////
		//	GHx Pull Down Peak Current
		///////////////////////////////////////////////////////
		qmsadcmode(QMS0_GP, QMS_ADC_OFF);
		mcuconnect	( MCU_CHLOFF,  "GROUP%d", QMS0_GP  );
		qmsset(QMS0_GP, QMS_OFF, QMS_4MHZ );
		lwait(3 MS );

		switch (phase)
		{
			case(GATEA):	
				///////////////////////////////////////////
				//	                         H H H
				//	                         A B C  R
				//	                       E |L|L|L S
				//                         N |A|B|C T
				dpinforce("ParallelPins", "1 000000 1", DIG_HI, DIG_LO, MS_ALL );	
				lwait(3 MS );
				break;
			case(GATEB):
				///////////////////////////////////////////
				//	                         H H H
				//	                         A B C  R
				//	                       E |L|L|L S
				//                         N |A|B|C T
				dpinforce("ParallelPins", "1 000000 1", DIG_HI, DIG_LO, MS_ALL );	
				lwait(3 MS );
				break;
			case(GATEC):
				///////////////////////////////////////////
				//	                         H H H
				//	                         A B C  R
				//	                       E |L|L|L S
				//                         N |A|B|C T
				dpinforce("ParallelPins", "1 000000 1", DIG_HI, DIG_LO, MS_ALL );	
				lwait(3 MS );
				break;
		} // end switch (phase)

		mpuset( MPU_GP, MPU_FV_HI_CHAN, MPU_40V_40A, 0.0, 7.5, -7.5 );
		mpuset( MPU_GP, MPU_OFF, MPU_40V_40A, 0.0, 7.5, -7.5 );

		hcmuxon(MPUH_HCM0_GP, HCMxA_Relay, HCMUX_RESET_ON, HCMUX_WAIT_ON );
		hcmuxoff(MPU_HCM3_GP, HCMxA_Relay, HCMUX_WAIT_ON );
		lwait(3 MS);

		gpropenm(GPM_MPU_to_GND_or_DIFF_GP);
		lwait(3 MS);

		mpuset( MPU_GP, MPU_FV_HI_CHAN, MPU_40V_40A, 12, 7.5, -7.5 );

		qmsset( QMS0_GP, QMS_2V, QMS_4MHZ );
		qmsadcmode(QMS0_GP, QMS_ADC12);
		
		mcumode(MCU_CH0, MCU_CLK, 5, MCU_CLKA, MCU_TRIGNORMAL, 0);
		mcuconnect(MCU_CH0, "GROUP%d", QMS0_GP);

		mcurun( "1p5k sequence", "ShortHigh" );

		namearray("GHPDN", NAMEARRAY_QMS_DSP, QMS0_GP, 1 );
		dsppeak("GHPDN", 1,150, PEAK_LO);
		groupgetresults(GH_Peak_Pull_Down_I, NUM_SITES);
		msScaleDataAll(-1E3, GH_Peak_Pull_Down_I, NUM_SITES);
		msLogResultAll(DSIndex++, GH_Peak_Pull_Down_I, NUM_SITES);

		qmsadcmode(QMS0_GP, QMS_ADC_OFF);
		mcuconnect	( MCU_CHLOFF,  "GROUP%d", QMS0_GP  );
		qmsset(QMS0_GP, QMS_OFF, QMS_4MHZ );

		mpuset( MPU_GP, MPU_FV_HI_CHAN, MPU_40V_40A, 0.0, 7.5, -7.5 );
		mpuset( MPU_GP, MPU_OFF, MPU_40V_40A, 0.0, 7.5, -7.5 );

		hcmuxoff(MPUH_HCM0_GP, HCMxA_Relay, HCMUX_WAIT_ON );
	
		gprclosem(GPM_MPU_to_GND_or_DIFF_GP);
		lwait(3 MS);

	}//end of for(phase)

	gpropenk(	20,
				23 );

	gprclosek( 22 );

	cbitclose( 49, C10_CSxM_to_AGND_or_APU );
	lwait(3 MS);

	//apu12set( APU15_VREG_CP1_GP , APU12_FV, 12, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

	for(phase=0; phase<NUM_PHASES; phase++)
	{

		/////////////////////////////////////////////
		//	GLx Pull Up Current
		/////////////////////////////////////////////

		hcmuxon(MPUH_HCM0_GP, HCMxA_F_Relay, HCMUX_RESET_ON, HCMUX_WAIT_ON );
		hcmuxon(MPU_HCM3_GP, HCMxA_Relay, HCMUX_RESET_ON, HCMUX_WAIT_ON );
		lwait(3 MS );

		switch (phase)
		{
			case(GATEA):	
	
				break;
			case(GATEB):
	
				gprclosek(20);
				lwait(3 MS );
				break;
			case(GATEC):
	
				gprclosek(20);
				gprclosek(23);
				lwait(3 MS );
				break;
		} // end switch (phase)

		mpuset( MPU_GP, MPU_FV_HI_CHAN, MPU_40V_40A, 10, 7.5, -7.5 );

		Read_Serial( DIAG_0 );
		Read_Serial( DIAG_1 );
		Read_Serial( DIAG_2 );
		Read_Serial( STATUS );
		lwait(3 MS );

		switch (phase)
		{
			case(GATEA):	

				///////////////////////////////////////////
				//	                         H H H
				//	                         A B C  R
				//	                       E |L|L|L S
				//                         N |A|B|C T
				dpinforce("ParallelPins", "1 010000 1", DIG_HI, DIG_LO, MS_ALL );	// Start with LAhi
				lwait(3 MS );
				break;
			case(GATEB):
				///////////////////////////////////////////
				//	                         H H H
				//	                         A B C  R
				//	                       E |L|L|L S
				//                         N |A|B|C T
				dpinforce("ParallelPins", "1 000100 1", DIG_HI, DIG_LO, MS_ALL );	// Start with LBhi
				lwait(3 MS );
				break;
			case(GATEC):
				///////////////////////////////////////////
				//	                         H H H
				//	                         A B C  R
				//	                       E |L|L|L S
				//                         N |A|B|C T
				dpinforce("ParallelPins", "1 000001 1", DIG_HI, DIG_LO, MS_ALL );	// Start with LChi
				lwait(3 MS );
				break;
		} // end switch (phase)

		qmsset( QMS0_GP, QMS_2V, QMS_4MHZ );
		qmsadcmode(QMS0_GP, QMS_ADC12);
		lwait(3 MS);
		
		mcumode(MCU_CH0, MCU_CLK, 5, MCU_CLKA, MCU_TRIGNORMAL, 0);
		mcuconnect(MCU_CH0, "GROUP%d", QMS0_GP);

		lwait(7 MS);
		mcurun("1p5k sequence", "ShortLow");

		namearray("GHPUP", NAMEARRAY_QMS_DSP, QMS0_GP, 1);
		dsppeak("GHPUP", 1, 150, PEAK_HI);
		groupgetresults(GL_Peak_Pull_Up_I, NUM_SITES);
		msScaleDataAll(-1E3, GL_Peak_Pull_Up_I, NUM_SITES);
		msLogResultAll(DSIndex++, GL_Peak_Pull_Up_I, NUM_SITES);

		qmsadcmode(QMS0_GP, QMS_ADC_OFF);
		mcuconnect	( MCU_CHLOFF,  "GROUP%d", QMS0_GP  );
		qmsset(QMS0_GP, QMS_OFF, QMS_4MHZ );
		lwait(3 MS );

		mpuset( MPU_GP, MPU_FV_HI_CHAN, MPU_40V_40A, 0.0, 7.5, -7.5 );
		mpuset( MPU_GP, MPU_OFF, MPU_40V_40A, 0.0, 7.5, -7.5 );

		switch (phase)
		{
			case(GATEA):	
				///////////////////////////////////////////
				//	                         H H H
				//	                         A B C  R
				//	                       E |L|L|L S
				//                         N |A|B|C T
				dpinforce("ParallelPins", "1 000000 1", DIG_HI, DIG_LO, MS_ALL );	
				lwait(3 MS );
				break;
			case(GATEB):
				///////////////////////////////////////////
				//	                         H H H
				//	                         A B C  R
				//	                       E |L|L|L S
				//                         N |A|B|C T
				dpinforce("ParallelPins", "1 000000 1", DIG_HI, DIG_LO, MS_ALL );	
				lwait(3 MS );
				break;
			case(GATEC):
				///////////////////////////////////////////
				//	                         H H H
				//	                         A B C  R
				//	                       E |L|L|L S
				//                         N |A|B|C T
				dpinforce("ParallelPins", "1 000000 1", DIG_HI, DIG_LO, MS_ALL );	
				lwait(3 MS );
				break;
		} // end switch (phase)

		hcmuxon(MPUH_HCM0_GP, HCMxA_Relay, HCMUX_RESET_ON, HCMUX_WAIT_ON );
		hcmuxoff(MPU_HCM3_GP, HCMxA_Relay, HCMUX_WAIT_ON );
		lwait(3 MS);

		mpuset( MPU_GP, MPU_FV_HI_CHAN, MPU_40V_40A, 12, 7.5, -7.5 );

		qmsset( QMS0_GP, QMS_2V, QMS_4MHZ );
		qmsadcmode(QMS0_GP, QMS_ADC12);
		
		mcumode(MCU_CH0, MCU_CLK, 5, MCU_CLKA, MCU_TRIGNORMAL, 0);
		mcuconnect(MCU_CH0, "GROUP%d", QMS0_GP);

		mcurun( "1p5k sequence", "ShortHigh" );

		namearray("GHPDN", NAMEARRAY_QMS_DSP, QMS0_GP, 1 );
		dsppeak("GHPDN", 1,150, PEAK_LO);
		groupgetresults(GL_Peak_Pull_Down_I, NUM_SITES);
		msScaleDataAll(-1E3, GL_Peak_Pull_Down_I, NUM_SITES);
		msLogResultAll(DSIndex++, GL_Peak_Pull_Down_I, NUM_SITES);

		qmsadcmode(QMS0_GP, QMS_ADC_OFF);
		mcuconnect	( MCU_CHLOFF,  "GROUP%d", QMS0_GP  );
		qmsset(QMS0_GP, QMS_OFF, QMS_4MHZ );

		mpuset( MPU_GP, MPU_FV_HI_CHAN, MPU_40V_40A, 0.0, 7.5, -7.5 );
		mpuset( MPU_GP, MPU_OFF, MPU_40V_40A, 0.0, 7.5, -7.5 );

		hcmuxoff(MPUH_HCM0_GP, HCMxA_Relay, HCMUX_WAIT_ON );
	
		gprclosem(GPM_MPU_to_GND_or_DIFF_GP);
		lwait(3 MS);
	}

	hcmuxoff(MPUH_HCM0_GP, HCMxA_Relay, HCMUX_WAIT_ON );
	hcmuxoff(MPU_HCM3_GP, HCMxA_Relay, HCMUX_WAIT_ON );
	//DSIndex+=6;
	//SetSubTestNumber(SubTestNmbr[DSIndex]);

	sp100set(SPU3_UP4_VBB_S1_GP, SP_FV, 0, SP_100V, SP_500MA);	
	sp100set(SPU3_UP4_VBB_S1_GP, SP_OFF, 0, SP_100V, SP_500MA);	

	sp100set(SPU0_MTX_VBRG_UP1_CA_GP,SP_FV, 0, SP_10V, SP_2MA );	
	sp100set(SPU0_MTX_VBRG_UP1_CA_GP,SP_OFF, 0, SP_10V, SP_2MA );	

	sp100set(SPU1_UP2_CB_GP,SP_FV, 0, SP_10V, SP_2MA );	
	sp100set(SPU1_UP2_CB_GP,SP_OFF, 0, SP_10V, SP_2MA );	

	sp100set(SPU2_MTX_VREG_UP3_CC_GP,SP_FV, 0, SP_10V, SP_2MA );	
	sp100set(SPU2_MTX_VREG_UP3_CC_GP,SP_OFF, 0, SP_10V, SP_2MA );	

	apu12set(APU22_CC_SC_GP, APU12_FV, 0, APU12_30V, APU12_1MA, APU12_PIN_TO_VI);
	apu12set( APU22_CC_SC_GP, APU12_OFF, -0, APU12_30V, APU12_1MA, APU12_PIN_TO_VI );
    /////////////////////////////////////////////////
    // Clean Up Code
	/////////////////////////////////////////////////

	cbitopen(	C9_APU_to_CP1_or_VREG,
				C22_DPIN_to_HA_LA,
				C41_GHX_to_HCM_or_DPIN,
				C43_DPIN_CSO_MUX,
				C44_DPIN_to_GHx_GLx_CSAMP_or_SAL_SBL_SCL,
				C45_DPIN_to_HB_LB,
				C48_DPIN_to_HC_LC,
				C58_LSSx_to_PGND );
	lwait(3 MS);
	
	gpropenm(	GPM_HCM15_to_H_only_or_H_and_L_GP,
				GPM_MPU_to_GND_or_DIFF_GP,
				GPK_QMS0_to_GND_or_DIFF_GP,
				GPM_UP1_SPU_GP,
				GPM_UP2_SPU_GP,
				GPM_UP3_SPU_GP );
	lwait(3 MS);

	gpropenk(	GPK19_APU44_FLT_APU32,
				GPK26_SPU3L_GND_SPU3LDIF,
				GPK_QMS0_to_GND_or_DIFF_GP );
	lwait(3 MS);

	gpropenk(	20,
				22,
				23 );
	lwait(3 MS);

	cbitopen( 49 );

	cbitopen(	C14_K15_to_NC_GHB_or_GHA_GHC,
				C16_K17_to_NC_GLB_or_GLA_GLC );
	lwait(3 MS);


	return SUCCESS;
}



int	gate_peakI_rev2( int &DSIndex )
{
	bool			enable_Raide_plots=false;

	int				phase,
					site;

	double			Vboot=12.0,
					Vbb=12.0,
					Vcc_89500=12.0,
					Vreg=12.0;

	char			plotdataname[50];

	RESULTS_STR		GH_Peak_Pull_Up_I[NUM_SITES], 
					GH_Peak_Pull_Down_I[NUM_SITES];
	RESULTS_STR		GL_Peak_Pull_Up_I[NUM_SITES], 
					GL_Peak_Pull_Down_I[NUM_SITES];	


	// Spike Analysis -  17 Feb 2026
	// EN negative 
	// Set EN pin high be closing relays below...
	///////////////////////////////////////////
	//	                         H H H
	//	                         A B C  R
	//	                       E |L|L|L S
	//                         N |A|B|C T
	dpinforce("ParallelPins", "1 000000 0", 5.0, DIG_LO, MS_ALL );	

	cbitopen(	C14_K15_to_NC_GHB_or_GHA_GHC,
				C16_K17_to_NC_GLB_or_GLA_GLC,
				C26_BUFFER_OUTPUT_MUX,
				C36_BUFFER_OUTPUT_MUX );
	lwait(3 MS);
	cbitclose(	C7_2p2UF_to_BLEEDER_or_VBB,
				C9_APU_to_CP1_or_VREG,
				C11_2p2UF_to_BLEEDER_or_VREG,
				C22_DPIN_to_HA_LA,
				C41_GHX_to_HCM_or_DPIN,
				C43_DPIN_CSO_MUX,
				C44_DPIN_to_GHx_GLx_CSAMP_or_SAL_SBL_SCL,
				C45_DPIN_to_HB_LB,
				C48_DPIN_to_HC_LC,
				C58_LSSx_to_PGND);
	lwait(3 MS);
	gprclosem(	GPM_UP4_SPU_GP,
				GPM_HCM15_to_H_only_or_H_and_L_GP,
				GPK_QMS0_to_GND_or_DIFF_GP,
				GPM_UP1_SPU_GP,
				GPM_UP2_SPU_GP,
				GPM_UP3_SPU_GP );
	lwait(3 MS);

	gprclosek(	GPK19_APU44_FLT_APU32,
				GPK26_SPU3L_GND_SPU3LDIF,
				GPK_QMS0_to_GND_or_DIFF_GP );

	lwait(3 MS );
	
	dspfreedata_all();
				
	sp100set(SPU3_UP4_VBB_S1_GP, SP_FV, Vbb, SP_100V, SP_500MA);	

	///////////////////////////////////////////
	//	                         H H H
	//	                         A B C  R
	//	                       E |L|L|L S
	//                         N |A|B|C T
	dpinforce("ParallelPins", "1 000000 1", 5.0, DIG_LO, MS_ALL );	// Wake
	lwait(3 MS );

	FOR_EACH_SITE( site )
	{
		payload[site] = VRG_11V;				// Other option is VRG_8V	
	}
	serial_write( CONFIG_6, payload, CUSTOMER_WRITE, NULL );

	mask_all_faults();
   
	FOR_EACH_SITE( site )
	{
		payload[site] = 0x0;				
	}
	serial_write( SOF_0, payload, CUSTOMER_WRITE );

	FOR_EACH_SITE( site )
	{
		payload[site] = 0x0;			
	}
	serial_write( SOF_1, payload, CUSTOMER_WRITE );

	// Force input of the 89500 low
	dpinforce( "FETDrvIn", "00", DIG_HI, DIG_LO , MS_ALL );

	// Powerup 89500 gate driver
	apu12setcapload( APU22_CC_SC_GP, APU12_FV, Vcc_89500, APU12_30V, APU12_100MA, 1.0, APU12_PIN_TO_VI);

	// Only need to connect HCM to Drain of xQ1 and Source of xQ3 once
	hcmuxon(MPUH_HCM0_GP, HCMxA_Relay, HCMUX_RESET_ON, HCMUX_WAIT_ON );		// Drain of xQ1
	hcmuxon(MPU_HCM3_GP, HCMxA_Relay, HCMUX_RESET_ON, HCMUX_WAIT_ON );		// Source of xQ2
	lwait(3 MS );

	for(phase=0; phase<NUM_PHASES; phase++)
	{
		/////////////////////////////////////////////
		//	GHx Pull Up Current
		/////////////////////////////////////////////

		switch (phase)
		{
			case(GATEA):	
	
				break;
			case(GATEB):
	
				gprclosek(20);
				lwait(3 MS );
				break;
			case(GATEC):
	
				gprclosek(20);
				gprclosek(23);
				lwait(3 MS );
				break;
		} // end switch (phase)

		// Powerup gate shhorting circuit once, leave powered up - 89500 gate drive will turn on/off power to 891991
		if( phase==GATEA )
			mpuset( MPU_GP, MPU_FV_HI_CHAN, MPU_40V_40A, Vboot, 5.0, -5.0/* 7.5, -7.5 */ );

		switch (phase)
		{
			case(GATEA):	
				sprintf( plotdataname, "GHA Pullup max current" );
				// Force CA pin using SPU
				sp100set( SPU0_MTX_VBRG_UP1_CA_GP, SP_FV, Vboot, SP_30V, SP_1A );
				lwait( 1 MS );

				///////////////////////////////////////////
				//	                         H H H
				//	                         A B C  R
				//	                       E |L|L|L S
				//                         N |A|B|C T
				dpinforce("ParallelPins", "1 100000 1", DIG_HI, DIG_LO, MS_ALL );	// Start with Ahi
				lwait(3 MS );
				break;
			case(GATEB):
				sprintf( plotdataname, "GHB Pullup max current" );
				// Force CB pin using SPU
				sp100set( SPU1_UP2_CB_GP, SP_FV, Vboot, SP_30V, SP_1A );
				lwait( 1 MS );


				///////////////////////////////////////////
				//	                         H H H
				//	                         A B C  R
				//	                       E |L|L|L S
				//                         N |A|B|C T
				dpinforce("ParallelPins", "1 001000 1", DIG_HI, DIG_LO, MS_ALL );	// Start with Bhi
				lwait(3 MS );
				break;
			case(GATEC):
				sprintf( plotdataname, "GHC Pullup max current" );
				// Cleanup from previous test
				mcuconnect( MCU_CHLOFF, "GROUP%d", SPU2_MTX_VREG_UP3_CC_GP );

				// Force CC pin using SPU
				sp100set( SPU2_MTX_VREG_UP3_CC_GP, SP_FV, Vboot, SP_30V, SP_1A );
				lwait( 1 MS );

				///////////////////////////////////////////
				//	                         H H H
				//	                         A B C  R
				//	                       E |L|L|L S
				//                         N |A|B|C T
				dpinforce("ParallelPins", "1 000010 1", DIG_HI, DIG_LO, MS_ALL );	// Start with Chi
				lwait(3 MS );
				break;
		} // end switch (phase)


		Read_Serial( DIAG_0 );
		Read_Serial( DIAG_1 );
		Read_Serial( DIAG_2 );
		Read_Serial( STATUS );
		lwait(3 MS );

		qmsset( QMS0_GP, QMS_2V, QMS_4MHZ );
		qmsadcmode(QMS0_GP, QMS_ADC12);
		lwait(3 MS);
		
		mcumode(MCU_CH0, MCU_CLK, 5, MCU_CLKA, MCU_TRIGNORMAL, 0);
		mcuconnect(MCU_CH0, "GROUP%d", QMS0_GP);

		lwait(7 MS);
		mcurun("PeakI_Analog_Seq", "ShortLowV2");

		namearray("GHPUP", NAMEARRAY_QMS_DSP, QMS0_GP, 1);
		//20260217 eval
		if(phase == GATEA) dspduplicate("GHPUP", "GHPUP_A", 1, PEAKI_NUM_CAP_PTS);
		if(phase == GATEB) dspduplicate("GHPUP", "GHPUP_B", 1, PEAKI_NUM_CAP_PTS);
		if(phase == GATEC) dspduplicate("GHPUP", "GHPUP_C", 1, PEAKI_NUM_CAP_PTS);

		dspaverage( "GHPUP", 45, 70 );
		groupgetresults(GH_Peak_Pull_Up_I, NUM_SITES);
		// Scale factor for this computed --> Rsense = 0.11 ohm || 1.0ohm = 0.1 ohms
		// Ipeak = Vmeas / 0.1 or Vmeas * 10 (value in A)
		// Ipeak = Vmeas / 0.1 or Vmeas * 1E4 (value in mA)
		msScaleDataAll( -1E4, GH_Peak_Pull_Up_I, NUM_SITES);

		// Plots
		if( enable_Raide_plots )
		{
			dsp_dsptohost( "GHPUP", "GHPUP", 1, PEAKI_NUM_CAP_PTS );
			plotsettitles( "GHPUP", plotdataname, "time", "voltage" );
			plotoverlay( "GHPUP", SHOW_OVERLAY );
		}

		// Turn off the boot resource before binning out the device
		switch (phase)
		{
			case(GATEA):	
				// CA pin
				sp100set( SPU0_MTX_VBRG_UP1_CA_GP, SP_OFF, 0, SP_30V, SP_1A );
				break;
			case(GATEB):
				// CB pin
				sp100set( SPU1_UP2_CB_GP, SP_OFF, 0, SP_30V, SP_1A );
				break;
			case(GATEC):
				// CAC pin
				sp100set( SPU2_MTX_VREG_UP3_CC_GP, SP_OFF, 0, SP_30V, SP_1A );
				break;
		}

		qmsadcmode(QMS0_GP, QMS_ADC_OFF);
		mcuconnect	( MCU_CHLOFF,  "GROUP%d", QMS0_GP  );
		qmsset(QMS0_GP, QMS_OFF, QMS_4MHZ );
		lwait(3 MS );

		// Pullup_Peak_Source_Current_GHA
		// Pullup_Peak_Source_Current_GHB
		// Pullup_Peak_Source_Current_GHC
		msLogResultAll(DSIndex++, GH_Peak_Pull_Up_I, NUM_SITES);

		///////////////////////////////////////////////////////
		//	GHx Pull Down Peak Current
		///////////////////////////////////////////////////////
		switch (phase)
		{
			case(GATEA):	
				sprintf( plotdataname, "GHA Pulldown max current" );
				///////////////////////////////////////////
				//	                         H H H
				//	                         A B C  R
				//	                       E |L|L|L S
				//                         N |A|B|C T
				dpinforce("ParallelPins", "1 000000 1", DIG_HI, DIG_LO, MS_ALL );	
				lwait(3 MS );
				break;
			case(GATEB):
				sprintf( plotdataname, "GHB Pulldown max current" );
				///////////////////////////////////////////
				//	                         H H H
				//	                         A B C  R
				//	                       E |L|L|L S
				//                         N |A|B|C T
				dpinforce("ParallelPins", "1 000000 1", DIG_HI, DIG_LO, MS_ALL );	
				lwait(3 MS );
				break;
			case(GATEC):
				sprintf( plotdataname, "GHC Pulldown max current" );
				///////////////////////////////////////////
				//	                         H H H
				//	                         A B C  R
				//	                       E |L|L|L S
				//                         N |A|B|C T
				dpinforce("ParallelPins", "1 000000 1", DIG_HI, DIG_LO, MS_ALL );	
				lwait(3 MS );
				break;
		} // end switch (phase)

		//mpuset( MPU_GP, MPU_FV_HI_CHAN, MPU_40V_40A, 12, 7.5, -7.5 );
		//lwait(3 MS);

		qmsset( QMS0_GP, QMS_2V, QMS_4MHZ );
		qmsadcmode(QMS0_GP, QMS_ADC12);
		
		mcumode(MCU_CH0, MCU_CLK, 5, MCU_CLKA, MCU_TRIGNORMAL, 0);
		mcuconnect(MCU_CH0, "GROUP%d", QMS0_GP);

		mcurun( "PeakI_Analog_Seq", "ShortHighV2" );

		namearray("GHPDN", NAMEARRAY_QMS_DSP, QMS0_GP, 1 );
		//20260217 eval
		if(phase == GATEA) dspduplicate("GHPDN", "GHPDN_A", 1, PEAKI_NUM_CAP_PTS);
		if(phase == GATEB) dspduplicate("GHPDN", "GHPDN_B", 1, PEAKI_NUM_CAP_PTS);
		if(phase == GATEC) dspduplicate("GHPDN", "GHPDN_C", 1, PEAKI_NUM_CAP_PTS);

		// Find the clamp or max current
		dspaverage( "GHPDN", 45, 70 );  // was 200 to 315
		//dspaverage( "GHPDN", 30, 85 );
		groupgetresults(GH_Peak_Pull_Down_I, NUM_SITES);
		// Scale factor for this computed --> Rsense = 0.11 ohm || 1.0ohm = 0.1 ohms
		// Ipeak = Vmeas / 0.1 or Vmeas * 10 (value in A)
		// Ipeak = Vmeas / 0.1 or Vmeas * 1E4 (value in mA)
		msScaleDataAll( -1E4, GH_Peak_Pull_Down_I, NUM_SITES);

		// Plots
		if( enable_Raide_plots )
		{
			dsp_dsptohost( "GHPDN", "GHPDN", 1, PEAKI_NUM_CAP_PTS );
			plotsettitles( "GHPDN", plotdataname, "time", "voltage" );
			plotoverlay( "GHPDN", SHOW_OVERLAY );
		}

		qmsadcmode(QMS0_GP, QMS_ADC_OFF);
		mcuconnect	( MCU_CHLOFF,  "GROUP%d", QMS0_GP  );
		qmsset(QMS0_GP, QMS_OFF, QMS_4MHZ );

		// Pulldown_Peak_Sink_Current_GHA
		// Pulldown_Peak_Sink_Current_GHB
		// Pulldown_Peak_Sink_Current_GHC
		msLogResultAll(DSIndex++, GH_Peak_Pull_Down_I, NUM_SITES);

	}//end of for(phase)

	gpropenk(	20,
				23 );

	gprclosek( 22 );
	// New ** Added - disconnect SPU2 (site 1) from UPIN3/CC
	gpropenm( 	GPM_UP1_SPU_GP,
				GPM_UP2_SPU_GP,
				GPM_UP3_SPU_GP );

	// New **  Connect SPU2 via MTX to Vreg
	maton( MTX_SPU2H_GP, MTX0_VREG_GP, FALSE );
	cbitclose(	49, 
				C10_CSxM_to_AGND_or_APU );
	gpropenm( 	GPM_MPU_to_GND_or_DIFF_GP );			// Connect MPUL to GND
	gprclosem(	GPM_HCM15_to_H_only_or_H_and_L_GP );
	lwait(3 MS);

	// All outputs are low here

	// Drop down Shorting FET circuit power supply 12V to 9V 
	mpuset( MPU_GP, MPU_FV_HI_CHAN, MPU_40V_40A, Vreg, 5.0, -5.0/* 7.5, -7.5 */ );

	// New ** Need to force Vreg with SPU to keep Vreg from collapsing 
	sp100set( SPU2_MTX_VREG_UP3_CC_GP, SP_FV, Vreg, SP_30V, SP_1A );

	for(phase=0; phase<NUM_PHASES; phase++)
	{
		/////////////////////////////////////////////
		//	GLx Pull Up Current
		/////////////////////////////////////////////

		hcmuxon(MPUH_HCM0_GP, HCMxA_Relay, HCMUX_RESET_ON, HCMUX_WAIT_ON );	  // Connect MPU to the Drain of xQ1
		lwait(3 MS );

		switch (phase)
		{
			case(GATEA):	
	
				break;
			case(GATEB):
	
				gprclosek(20);
				lwait(3 MS );
				break;
			case(GATEC):
	
				gprclosek(20);
				gprclosek(23);
				lwait(3 MS );
				break;
		} // end switch (phase)

		switch (phase)
		{
			case(GATEA):	
				sprintf( plotdataname, "GLA Pullup max current" );
				///////////////////////////////////////////
				//	                         H H H
				//	                         A B C  R
				//	                       E |L|L|L S
				//                         N |A|B|C T
				dpinforce("ParallelPins", "1 010000 1", DIG_HI, DIG_LO, MS_ALL );	// Start with LAhi
				lwait(3 MS );
				break;
			case(GATEB):
				sprintf( plotdataname, "GLB Pullup max current" );
				///////////////////////////////////////////
				//	                         H H H
				//	                         A B C  R
				//	                       E |L|L|L S
				//                         N |A|B|C T
				dpinforce("ParallelPins", "1 000100 1", DIG_HI, DIG_LO, MS_ALL );	// Start with LBhi
				lwait(3 MS );
				break;
			case(GATEC):
				sprintf( plotdataname, "GLC Pullup max current" );
				///////////////////////////////////////////
				//	                         H H H
				//	                         A B C  R
				//	                       E |L|L|L S
				//                         N |A|B|C T
				dpinforce("ParallelPins", "1 000001 1", DIG_HI, DIG_LO, MS_ALL );	// Start with LChi
				lwait(3 MS );
				break;
		} // end switch (phase)

		Read_Serial( DIAG_0 );
		Read_Serial( DIAG_1 );
		Read_Serial( DIAG_2 );
		Read_Serial( STATUS );
		lwait(3 MS );

		qmsset( QMS0_GP, QMS_2V, QMS_4MHZ );
		qmsadcmode(QMS0_GP, QMS_ADC12);
		lwait(3 MS);
		
		mcumode(MCU_CH0, MCU_CLK, 5, MCU_CLKA, MCU_TRIGNORMAL, 0);
		mcuconnect(MCU_CH0, "GROUP%d", QMS0_GP);

 		lwait(7 MS);
		mcurun("PeakI_Analog_Seq", "ShortLowV2");

		namearray("GLPUP", NAMEARRAY_QMS_DSP, QMS0_GP, 1);
		//20260217 eval
		if(phase == GATEA) dspduplicate("GLPUP", "GLPUP_A", 1, PEAKI_NUM_CAP_PTS);
		if(phase == GATEB) dspduplicate("GLPUP", "GLPUP_B", 1, PEAKI_NUM_CAP_PTS);
		if(phase == GATEC) dspduplicate("GLPUP", "GLPUP_C", 1, PEAKI_NUM_CAP_PTS);

		// Plots
		if( enable_Raide_plots )
		{
			dsp_dsptohost( "GLPUP", "GLPUP", 1, PEAKI_NUM_CAP_PTS );
			plotsettitles( "GLPUP", plotdataname, "time", "voltage" );
			plotoverlay( "GLPUP", SHOW_OVERLAY );
		}

		// Find the clamp or max current
		dspaverage( "GLPUP",  45, 70 );
		groupgetresults(GL_Peak_Pull_Up_I, NUM_SITES);
		// Scale factor for this computed --> Rsense = 0.11 ohm || 1.0ohm = 0.1 ohms
		// Ipeak = Vmeas / 0.1 or Vmeas * 10 (value in A)
		// Ipeak = Vmeas / 0.1 or Vmeas * 1E4 (value in mA)
		msScaleDataAll( -1E4, GL_Peak_Pull_Up_I, NUM_SITES);

		qmsadcmode(QMS0_GP, QMS_ADC_OFF);
		mcuconnect	( MCU_CHLOFF,  "GROUP%d", QMS0_GP  );
		qmsset(QMS0_GP, QMS_OFF, QMS_4MHZ );
		lwait(3 MS );

		// Pullup_Peak_Source_Current_GLA
		// Pullup_Peak_Source_Current_GLB
		// Pullup_Peak_Source_Current_GLC
		msLogResultAll(DSIndex++, GL_Peak_Pull_Up_I, NUM_SITES);

		switch (phase)
		{
			case(GATEA):	
				sprintf( plotdataname, "GLA Pulldown max current" );
				///////////////////////////////////////////
				//	                         H H H
				//	                         A B C  R
				//	                       E |L|L|L S
				//                         N |A|B|C T
				dpinforce("ParallelPins", "1 000000 1", DIG_HI, DIG_LO, MS_ALL );	
				lwait(3 MS );
				break;
			case(GATEB):
				sprintf( plotdataname, "GLB Pulldown max current" );
				///////////////////////////////////////////
				//	                         H H H
				//	                         A B C  R
				//	                       E |L|L|L S
				//                         N |A|B|C T
				dpinforce("ParallelPins", "1 000000 1", DIG_HI, DIG_LO, MS_ALL );	
				lwait(3 MS );
				break;
			case(GATEC):
				sprintf( plotdataname, "GLC Pulldown max current" );
				///////////////////////////////////////////
				//	                         H H H
				//	                         A B C  R
				//	                       E |L|L|L S
				//                         N |A|B|C T
				dpinforce("ParallelPins", "1 000000 1", DIG_HI, DIG_LO, MS_ALL );	
				lwait(3 MS );
				break;
		} // end switch (phase)

		lwait(3 MS);

		qmsset( QMS0_GP, QMS_2V, QMS_4MHZ );
		qmsadcmode(QMS0_GP, QMS_ADC12);
		
		mcumode(MCU_CH0, MCU_CLK, 5, MCU_CLKA, MCU_TRIGNORMAL, 0);
		mcuconnect(MCU_CH0, "GROUP%d", QMS0_GP);

		if( phase==GATEC )
			sync();
		mcurun( "PeakI_Analog_Seq", "ShortHighV2" );

		namearray("GLPDN", NAMEARRAY_QMS_DSP, QMS0_GP, 1 );
		//20260217 eval
		if(phase == GATEA) dspduplicate("GLPDN", "GLPDN_A", 1, PEAKI_NUM_CAP_PTS);
		if(phase == GATEB) dspduplicate("GLPDN", "GLPDN_B", 1, PEAKI_NUM_CAP_PTS);
		if(phase == GATEC) dspduplicate("GLPDN", "GLPDN_C", 1, PEAKI_NUM_CAP_PTS);

		// Plots
		if( enable_Raide_plots )
		{
			dsp_dsptohost( "GLPDN", "GLPDN", 1, PEAKI_NUM_CAP_PTS );
			plotsettitles( "GLPDN", plotdataname, "time", "voltage" );
			plotoverlay( "GLPDN", SHOW_OVERLAY );
		}

		// Find the clamp or max current
		dspaverage( "GLPDN", 45, 70 );
		groupgetresults(GL_Peak_Pull_Down_I, NUM_SITES);
		// Scale factor for this computed --> Rsense = 0.11 ohm || 1.0ohm = 0.1 ohms
		// Ipeak = Vmeas / 0.1 or Vmeas * 10 (value in A)
		// Ipeak = Vmeas / 0.1 or Vmeas * 1E4 (value in mA)
		msScaleDataAll( -1E4, GL_Peak_Pull_Down_I, NUM_SITES);

		qmsadcmode(QMS0_GP, QMS_ADC_OFF);
		mcuconnect	( MCU_CHLOFF,  "GROUP%d", QMS0_GP  );
		qmsset(QMS0_GP, QMS_OFF, QMS_4MHZ );

		// Pulldown_Peak_Sink_Current_GLA
		// Pulldown_Peak_Sink_Current_GLB
		// Pulldown_Peak_Sink_Current_GLC
		msLogResultAll(DSIndex++, GL_Peak_Pull_Down_I, NUM_SITES);
	}


	mpuset( MPU_GP, MPU_FV_HI_CHAN, MPU_40V_40A, 0.0, 2.0, -2.0/*7.5, -7.5*/ );
	lwait( 1 MS );
	mpuset( MPU_GP, MPU_OFF, MPU_40V_40A, 0.0, 2.0, -2.0/*7.5, -7.5*/ );

	apu12set(APU22_CC_SC_GP, APU12_FV, 0, APU12_30V, APU12_1MA, APU12_PIN_TO_VI);
	apu12set( APU22_CC_SC_GP, APU12_OFF, 0, APU12_30V, APU12_1MA, APU12_PIN_TO_VI );
	lwait( 1 MS );

	///////////////////////////////////////////
	//	                         H H H
	//	                         A B C  R
	//	                       E |L|L|L S
	//                         N |A|B|C T
	dpinforce("ParallelPins", "0 000000 1", DIG_HI, DIG_LO, MS_ALL );	
				
	/// *** New Turn off Vreg first
	sp100set(SPU2_MTX_VREG_UP3_CC_GP,SP_OFF, 0, SP_30V, SP_1A );	
	lwait( 1 MS );

	hcmuxoff(MPUH_HCM0_GP, HCMxA_Relay, HCMUX_WAIT_ON );
	hcmuxoff(MPU_HCM3_GP, HCMxA_Relay, HCMUX_WAIT_ON );
	sp100set(SPU3_UP4_VBB_S1_GP, SP_FV, 0, SP_100V, SP_500MA);
	lwait( 5 MS );
	sp100set(SPU3_UP4_VBB_S1_GP, SP_OFF, 0, SP_100V, SP_500MA);	

	// Discharge the Vreg cap
	sp100set(SPU2_MTX_VREG_UP3_CC_GP,SP_FV, 0, SP_30V, SP_100MA );	
	lwait( 5 MS );
	sp100set(SPU2_MTX_VREG_UP3_CC_GP,SP_OFF, 0, SP_30V, SP_100MA );	

    /////////////////////////////////////////////////
    // Clean Up Code
	/////////////////////////////////////////////////

	cbitopen(	C9_APU_to_CP1_or_VREG,
				C22_DPIN_to_HA_LA,
				C41_GHX_to_HCM_or_DPIN,
				C43_DPIN_CSO_MUX,
				C44_DPIN_to_GHx_GLx_CSAMP_or_SAL_SBL_SCL,
				C45_DPIN_to_HB_LB,
				C48_DPIN_to_HC_LC,
				C58_LSSx_to_PGND );
	lwait(3 MS);
	
	gpropenm(	GPM_HCM15_to_H_only_or_H_and_L_GP,
				GPM_MPU_to_GND_or_DIFF_GP,
				GPK_QMS0_to_GND_or_DIFF_GP);
	lwait(3 MS);
	matoff( MTX_SPU2H_GP, MTX0_VREG_GP, FALSE );

	gpropenk(	GPK19_APU44_FLT_APU32,
				GPK26_SPU3L_GND_SPU3LDIF,
				GPK_QMS0_to_GND_or_DIFF_GP );
	lwait(3 MS);

	gpropenk(	20,
				22,
				23 );
	lwait(3 MS);

	cbitopen( 49 );

	cbitopen(	C14_K15_to_NC_GHB_or_GHA_GHC,
				C16_K17_to_NC_GLB_or_GLA_GLC );
	lwait(3 MS);

	///////////////////////////////////////////
	//	                         H H H
	//	                         A B C  R
	//	                       E |L|L|L S
	//                         N |A|B|C T
	dpinforce("ParallelPins", "0 000000 0", DIG_HI, DIG_LO, MS_ALL );	
	
	return SUCCESS;
}
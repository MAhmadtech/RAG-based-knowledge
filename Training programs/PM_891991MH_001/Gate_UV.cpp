#include		"includes.h"
extern int		QMTU_list[NUM_SITES] = { QTMU0, QTMU1, QTMU2, QTMU3 };

// Test Function: GateUV
ETS_PRGFLOW_FUNC GateUV( int DSIndex, LPCTSTR TestLabel )
{

	int _DSIndex = DSIndex;
	char* testName = ConvertTestLabeltoChar(TestLabel);

	SetTestNumber( TestNmbr[DSIndex] );
    SetSubTestNumber( SubTestNmbr[DSIndex] );

	if (0)        //GetUserSwitch(GP5) )
	{
		lwait(1000 MS);
	}
		
	if( location == PROBETEST  /*&& probe_pass == POSTBAKE*/ )
		return( msSiteStat( MS_ALL ) );

	if( location == PACKAGETEST && temperature == ROOM && limits == FT_LIMITS && !force_trim_pass )
		return		( msSiteStat( MS_ALL ) );

	if( stop_on_break )
		lwait(1 );

	CPP_TT_LOGGING_v2(1, 1, _DSIndex,testName); //start TestTime Logging
	
	ACCUMULATOR_STR accum[NUM_SITES];

	RESULTS_STR	index[NUM_SITES],
				falling[NUM_SITES];
				//rising[NUM_SITES];


	int				output,
					site,
					Gate_SPU = SPU2_MTX_VREG_UP3_CC_GP;

	double			vbb			= VBB_NOM,
					vreg		= 12.0;

	char			*ph[] = {"GLA","GLB","GLC","GHA","GHB","GHC"};


	///////////////////////////////////////////
	//	                         H H H
	//	                         A B C  R
	//	                       E |L|L|L S
	//                         N |A|B|C T
	dpinforce("ParallelPins", "0 000000 0", DIG_HI, DIG_LO, MS_ALL );

	apu12set( APU15_VREG_CP1_GP, APU12_FV, 0.5, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	lwait(2 MS);

	sp100set( SPU3_UP4_VBB_S1_GP, SP_FV, 0.0, SP_100V, SP_100MA );
	apu12set(APU15_VREG_CP1_GP, APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	lwait(1 MS );

	gprclosem (	GPM_MPU_to_GND_or_DIFF_GP,			// Float MPU\HCM lines
				GPM_HCM15_to_H_only_or_H_and_L_GP,
				GPM_HCM13_to_H_only_or_H_and_L_GP );		
	gprclosek(  GPK_SPU2_to_GND_or_DIFF_GP );			// float SPU2
	lwait(3 MS);

	cbitclose(	C38_MPUHL_QMS_to_MTX,
				C7_2p2UF_to_BLEEDER_or_VBB,
				C11_2p2UF_to_BLEEDER_or_VREG );
	lwait(3 MS);

	cbitopen( C20_QMS_MUX, C51_QMS_MUX,
			C31_AMP_INPUTS_to_GND_DIV_or_APU);
	lwait(3 MS);

	cbitclose(	C1_APU_to_STR_SDI_SCK_or_CS1M_CS2M_CP2 );
	cbitclose(C0_APU_to_DIAG_or_CS1P );
	lwait(3 MS);
							   	
	maton(MTX_SPU2L_GP,MTX3_MPU88A_L_DIF_HCM_GP, FALSE );
	maton(MTX_SPU2H_GP,MTX2_MPU88A_H_HCM_GP, FALSE );

	lwait(3 MS);	// for CBIT relays

	//sp100set( SPU3_UP4_VBB_S1_GP, SP_FV, vbb, SP_100V, SP_500MA );
	
	sp100set( SPU3_UP4_VBB_S1_GP, SP_FV, vbb, SP_100V, SP_100MA );
	
	lwait( 2 MS );
	apu12set(APU15_VREG_CP1_GP, APU12_FV, vreg, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

	dpinforce("DP15_CSAMP_SDO2", "0", 2.5, 0.0, MS_ALL );
		
	///////////////////////////////////////////
	//	                         H H H
	//	                         A B C  R
	//	                       E |L|L|L S
	//                         N |A|B|C T
	dpinforce("ParallelPins", "1 000000 1", DIG_HI, DIG_LO, MS_ALL );	// Wake 
	lwait(2 MS );//

	mcuconnect	(MCU_CH0, "GROUP%d, GROUP%d",Gate_SPU, QMS0_GP );

	qmsset		( QMS0_GP, QMS_5V, QMS_100KHZ );
	qmsadcmode	( QMS0_GP, QMS_ADC16 );

	FOR_EACH_SITE( site )
	{
		payload[site] = VRG_11V /*| VIO_setting*/ | VPT_PHASE_DEFAULT;
	}
	serial_write( CONFIG_6, payload, CUSTOMER_WRITE );

	//FOR_EACH_SITE( site )
	//{
	//	payload[site] = 0x7E;	//Mask all Faults
	//}
	//serial_write( 0x19, payload, CUSTOMER_WRITE );

	//FOR_EACH_SITE( site )
	//{
	//	payload[site] = 0x37E;	//Mask all Faults					
	//}
	//serial_write( 0x1A, payload, CUSTOMER_WRITE );

	//FOR_EACH_SITE( site )
	//{
	//	payload[site] = 0x3C0;	//Mask all Faults					
	//}
	//serial_write( 0x1B, payload, CUSTOMER_WRITE );
	mask_all_faults();
	//lwait(2 MS);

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
	//lwait(2 MS);

	//Testmode Access
	cbitopen( C1_APU_to_STR_SDI_SCK_or_CS1M_CS2M_CP2 );
	lwait(3 MS);

	apu12set( APU20_SDI_CS2M_GP , APU12_FV, V_TM, APU_10V, APU12_100MA, PIN_TO_VI );
	lwait(2 MS);

	apu12set( APU20_SDI_CS2M_GP , APU12_FV, 0, APU_10V, APU_10MA, PIN_TO_VI );
	lwait(2 MS); 

	apu12set( APU20_SDI_CS2M_GP , APU12_OFF, 0, APU_10V, APU_10MA, PIN_TO_VI );
	lwait(2 MS); 

	cbitclose( C1_APU_to_STR_SDI_SCK_or_CS1M_CS2M_CP2 );
	lwait(3 MS);

	Test_Mode_Key();	// unlock the test mode registers
	lwait(2 MS);
	
	for( output = 0; output < 6; output++)
	{
		switch (output)
		{
			case 0:	
				
				hcmuxon( MPUH_HCM2_GP, HCMxA_Relay, HCMUX_RESET_ON, HCMUX_WAIT_OFF );	// GLA
				hcmuxon( MPU_HCM3_GP, HCMxD_Relay, HCMUX_RESET_ON, HCMUX_WAIT_ON );		// VREG 

				FOR_EACH_SITE( site )
				{
					payload[site] = MUX_VGS_UV_ALO | SDO_EN | MUX_ON_SDO;	
				}
				serial_write( TM_R0, payload, TEST_WRITE );

				///////////////////////////////////////////
				//	                         H H H
				//	                         A B C  R
				//	                       E |L|L|L S
				//                         N |A|B|C T
				dpinforce("ParallelPins", "1 010000 1", DIG_HI, DIG_LO, MS_ALL );	// Wake 

			break;
			
			case 1:	

				hcmuxon( MPUH_HCM2_GP, HCMxB_Relay, HCMUX_RESET_ON, HCMUX_WAIT_ON );		// GLB
				
				FOR_EACH_SITE( site )
				{
					payload[site] = MUX_VGS_UV_BLO | SDO_EN | MUX_ON_SDO;	
				}
				serial_write( TM_R0, payload, TEST_WRITE );

				///////////////////////////////////////////
				//	                         H H H
				//	                         A B C  R
				//	                       E |L|L|L S
				//                         N |A|B|C T
				dpinforce("ParallelPins", "1 000100 1", DIG_HI, DIG_LO, MS_ALL );	// Wake 

			break;
			
			case 2:	

				hcmuxon( MPUH_HCM2_GP, HCMxC_Relay, HCMUX_RESET_ON, HCMUX_WAIT_ON );		// GLC

				FOR_EACH_SITE( site )
				{
					payload[site] = MUX_VGS_UV_CLO | SDO_EN | MUX_ON_SDO;	
				}
				serial_write( TM_R0, payload, TEST_WRITE );

				///////////////////////////////////////////
				//	                         H H H
				//	                         A B C  R
				//	                       E |L|L|L S
				//                         N |A|B|C T
				dpinforce("ParallelPins", "1 000001 1", DIG_HI, DIG_LO, MS_ALL );	// Wake 

			break;

			case 3:	

				hcmuxoff( HCMUX_ALL, HCMUX_FS_ALL, HCMUX_WAIT_OFF );

				hcmuxon( MPUH_HCM0_GP, HCMxA_Relay, HCMUX_RESET_ON, HCMUX_WAIT_OFF );	// GHA
				hcmuxon( MPU_HCM1_GP, HCMxA_Relay, HCMUX_RESET_ON, HCMUX_WAIT_ON );		// CA
				
				FOR_EACH_SITE( site )
				{
					payload[site] = MUX_VGS_UV_AHI | SDO_EN | MUX_ON_SDO;	
				}
				serial_write( TM_R0, payload, TEST_WRITE );
	
				///////////////////////////////////////////
				//	                         H H H
				//	                         A B C  R
				//	                       E |L|L|L S
				//                         N |A|B|C T
				dpinforce("ParallelPins", "1 100000 1", DIG_HI, DIG_LO, MS_ALL );	// Wake 

			break;
			
			case 4:	
				
				hcmuxon( MPUH_HCM0_GP, HCMxB_Relay, HCMUX_RESET_ON, HCMUX_WAIT_OFF );	// GHB
				hcmuxon( MPU_HCM1_GP, HCMxB_Relay, HCMUX_RESET_ON, HCMUX_WAIT_ON );	// CB

				FOR_EACH_SITE( site )
				{
					payload[site] = MUX_VGS_UV_BHI | SDO_EN | MUX_ON_SDO;	
				}
				serial_write( TM_R0, payload, TEST_WRITE );

				///////////////////////////////////////////
				//	                         H H H
				//	                         A B C  R
				//	                       E |L|L|L S
				//                         N |A|B|C T
				dpinforce("ParallelPins", "1 001000 1", DIG_HI, DIG_LO, MS_ALL );	// Wake 
			break;

			case 5:	

				hcmuxon( MPUH_HCM0_GP, HCMxC_Relay, HCMUX_RESET_ON, HCMUX_WAIT_OFF );	// GHC
				hcmuxon( MPU_HCM1_GP, HCMxC_Relay, HCMUX_RESET_ON, HCMUX_WAIT_ON );	// CC

				FOR_EACH_SITE( site )
				{
					payload[site] = MUX_VGS_UV_CHI | SDO_EN | MUX_ON_SDO;	
				}
				serial_write( TM_R0, payload, TEST_WRITE );

				///////////////////////////////////////////
				//	                         H H H
				//	                         A B C  R
				//	                       E |L|L|L S
				//                         N |A|B|C T
				dpinforce("ParallelPins", "1 000010 1", DIG_HI, DIG_LO, MS_ALL );	// Wake 

			break;
		}
		
		////Read_Serial( DIAG_0 );
		////Read_Serial( DIAG_1 );
		Read_Serial( DIAG_2 );
		////Read_Serial( STATUS );
	
		sp100set(Gate_SPU, SP_FVAWG, 0.0, SP_10V, SP_2A );
		sp100clamp( Gate_SPU, 100, 100, 40, 40 ); //Full 10V, but limit to 500mA
		sp100awgselect(Gate_SPU, GATE_UV_AWG );

		mcurun		( GATEUV_SEQ, MCU_NODIGITAL, 1 );

		namearray	( GATE_UV_CAP, NAMEARRAY_QMS_DSP, QMS0_GP, 1 );
		namearray	( GATE_UV_AWG, NAMEARRAY_SP100_AWG, Gate_SPU, 1 );

		if (which_plots[UV_PLOTS])
		{
			plotoverlay	( GATE_UV_AWG,ADD_OVERLAY);
			sprintf				( buff, "Gate UV AWG %s", ph[output]);	
			plotoverlaytitles	( buff, "Time");
			dsp_dsptohost(GATE_UV_CAP,GATE_UV_CAP,1,GATE_UV_PTS);
			plotoverlay	( GATE_UV_CAP, SHOW_OVERLAY);
		} 
		
		dspwhereat(GATE_UV_CAP, 1, GATE_UV_PTS/*/2*/, 0.5);
		groupgetresults(index, NUM_SITES);
		FOR_EACH_SITE(site)
		{
			if(index[site].value == FLT_MAX||index[site].value == 0)
			{
				index[site].value = 1; 
			}
			accum[site].start = (int)index[site].value;
			accum[site].stop = (int)index[site].value;
		}
		groupsetaccumulator(accum, NUM_SITES);
		average(GATE_UV_AWG, USE_ACCUM, USE_ACCUM);
		groupgetresults(falling, NUM_SITES);
		msLogResultAll(DSIndex++, falling, NUM_SITES);
		if(fastBin()) return( msSiteStat( MS_ALL ) );

		/*dspwhereat(GATE_UV_CAP, GATE_UV_PTS/2, GATE_UV_PTS, 2.9);
		groupgetresults(index, NUM_SITES);
		FOR_EACH_SITE(site)
		{
			if(index[site].value == FLT_MAX||index[site].value == 0)
			{
				index[site].value = 1; 
			}
			accum[site].start = (int)index[site].value;
			accum[site].stop = (int)index[site].value;
		}
		groupsetaccumulator(accum, NUM_SITES);
		average(GATE_UV_AWG, USE_ACCUM, USE_ACCUM);
		groupgetresults(rising, NUM_SITES);
		msLogResultAll(DSIndex++,rising,NUM_SITES);
		if(fastBin()) return( msSiteStat( MS_ALL ) );*/

		//// Hysteresis calculation
		//FOR_EACH_SITE(site)
		//{
		//	msLogResult(site, DSIndex, ((rising[site].value - falling[site].value)*1E3));
		//}
		//DSIndex++;
		DSIndex+=2;
		SetSubTestNumber(SubTestNmbr[DSIndex]);
	
		sp100set(Gate_SPU, SP_OFF, 0.0, SP_10V, SP_200MA );
		///////////////////////////////////////////
		//	                         H H H
		//	                         A B C  R
		//	                       E |L|L|L S
		//                         N |A|B|C T
		dpinforce("ParallelPins", "1 000000 1", DIG_HI, DIG_LO, MS_ALL );	// Wake 
		lwait(1 MS );
		
		if (fastBin()) return( msSiteStat( MS_ALL ) );	

	}

	///////////////////////////////////////////
	//	                         H H H
	//	                         A B C  R
	//	                       E |L|L|L S
	//                         N |A|B|C T
	dpinforce("ParallelPins", "0 000000 0", DIG_HI, DIG_LO, MS_ALL );	// Sleep
	lwait(2 MS);

	sp100set(Gate_SPU,SP_OFF, 0.0, SP_10V, SP_20UA );
	sp100clamp( Gate_SPU, 100, 100, 100, 100 ); //Full 10V, but limit to 500mA

	meas_VGS_fault_qual_time( DSIndex );

	
	apu12set( APU15_VREG_CP1_GP, APU12_FV, 5.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	lwait(2 MS);
	apu12set( APU15_VREG_CP1_GP, APU12_FV, 0.5, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	lwait(2 MS);	
	apu12set(APU15_VREG_CP1_GP, APU12_OFF, vreg, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );


	gpropenm (	GPM_MPU_to_GND_or_DIFF_GP,			// Float MPU\HCM lines
				GPM_HCM15_to_H_only_or_H_and_L_GP,
				GPM_HCM13_to_H_only_or_H_and_L_GP );	

	gpropenk(	GPK_SPU2_to_GND_or_DIFF_GP );			// float SPU2 
	lwait(3 MS);

	cbitopen(	C38_MPUHL_QMS_to_MTX,	//MPU\QMS to MTX
				C20_QMS_MUX,		
				C51_QMS_MUX,
				C7_2p2UF_to_BLEEDER_or_VBB,
				C11_2p2UF_to_BLEEDER_or_VREG );		
	cbitclose(	C57_Sx_to_PGND, C58_LSSx_to_PGND  );
	lwait(3 MS);

	hcmuxoff( HCMUX_ALL, HCMUX_FS_ALL, HCMUX_WAIT_OFF );

	matoff(MTX_SPU2L_GP,MTX3_MPU88A_L_DIF_HCM_GP, FALSE );
	matoff(MTX_SPU2H_GP,MTX2_MPU88A_H_HCM_GP, FALSE );

	mcuconnect	(MCU_CHLOFF, "GROUP%d, GROUP%d",Gate_SPU, QMS0_GP );

	qmsset		( QMS0_GP, QMS_OFF, QMS_100KHZ );
	qmsadcmode	( QMS0_GP, QMS_ADC_OFF );

	CPP_TT_LOGGING_v2(1, 0, _DSIndex, testName); //stop TestTime Logging
	delete[] testName; testName = NULL; // Good practice to prevent dangling pointers.
	
    return( msSiteStat( MS_ALL ) ); // Return w/status
} // END_ETS_PRGFLOW_FUNC

int	meas_VGS_fault_qual_time( int &DSIndex )
{
	int				site,
					count,
					idx;

	char			*output_chan[]	= {	DP13_GHX, DP14_GLX_SBL };

	RESULTS_STR		Vgs_qual_time[NUM_SITES], Vgs_qual_time_A[NUM_SITES];


	///////////////////////////////////////////
	//	                         H H H
	//	                         A B C  R
	//	                       E |L|L|L S
	//                         N |A|B|C T
	dpinforce("ParallelPins", "1 000000 1", DIG_HI, DIG_LO, MS_ALL );	// Wake 
	dpinforce( DP14_GLX_SBL, "-", DIG_HI, DIG_LO, MS_ALL );

	hcmuxclr();

	FOR_EACH_SITE( site )
	{
		payload[site] = VRG_11V /*| VIO_setting*/ | VPT_PHASE_DEFAULT;
	}
	serial_write( CONFIG_6, payload, CUSTOMER_WRITE );
	
	FOR_EACH_SITE( site )
	{
		payload[site] = 0;		// set dead time to 0uS
	}
	serial_write( CONFIG_0, payload, CUSTOMER_WRITE );

	lwait(2 MS);

	cbitopen(	C46_GLX_to_HCM_or_DPIN,
				C14_K15_to_NC_GHB_or_GHA_GHC,
				C44_DPIN_to_GHx_GLx_CSAMP_or_SAL_SBL_SCL );
	lwait(3 MS);
	cbitclose(	C41_GHX_to_HCM_or_DPIN,
				C28_20X_DIVIDER_to_P_or_BYPASSED,
				C15_NC_GHB_or_GHA_GHC_to_DPIN );
	lwait(3 MS );//lwait(1 MS );

	for( int output = 0; output < 6; output++)
	{
		count=0;
remeasure:	
		switch( output )
		{
			case 0:
				idx=0;
				cbitclose(	C15_NC_GHB_or_GHA_GHC_to_DPIN);
				cbitopen(	C14_K15_to_NC_GHB_or_GHA_GHC);
				lwait(3 MS);

				// Float SPU from Vreg to GLA
				hcmuxon( MPUH_HCM2_GP, HCMxA_Relay, HCMUX_RESET_ON, HCMUX_WAIT_OFF );	// GLA
				hcmuxon( MPU_HCM3_GP, HCMxD_Relay, HCMUX_RESET_ON, HCMUX_WAIT_ON );		// VREG 
				lwait(3 MS );

				mask_all_faults();

				FOR_EACH_SITE( site )
				{
					payload[site] = 0x380;	// Mask all Faults except all VGS				
				}
				serial_write( MASK_0, payload, CUSTOMER_WRITE );

				lwait(3 MS );

				// Clear fault
				Read_Serial( STATUS );
				Read_Serial( STATUS );
				Read_Serial( DIAG_0 );
				Read_Serial( DIAG_1 );
				Read_Serial( DIAG_2 );

				///////////////////////////////////////////
				//	                         H H H
				//	                         A B C  R
				//	                       E |L|L|L S
				//                         N |A|B|C T
				dpinforce("ParallelPins", "1 011000 1", DIG_HI, DIG_LO, MS_ALL );

				// Set the slew currents to min value for GLx and max for GHx
				FOR_EACH_SITE( site )
				{
					payload[site] = 0x22;			
				}
				serial_write( CONFIG_12, payload, CUSTOMER_WRITE );
				serial_write( CONFIG_13, payload, CUSTOMER_WRITE );
				lwait(3 MS );
				FOR_EACH_SITE( site )
				{
					payload[site] = 0x1FE;			
				}
				serial_write( CONFIG_9, payload, CUSTOMER_WRITE );
				serial_write( CONFIG_10, payload, CUSTOMER_WRITE );

				lwait(3 MS );

				// At this point the GLx or GHx output measured should be on...
				// Next step is to create a fault, then try and clear the fault with gate shorted to LSSx or Sx
				break;
	
			case 1:
				idx=0;
				cbitopen(	C15_NC_GHB_or_GHA_GHC_to_DPIN);
				cbitclose(	C14_K15_to_NC_GHB_or_GHA_GHC)	;
				lwait(3 MS);
				// Float SPU from Vreg to GLB
				hcmuxon( MPUH_HCM2_GP, HCMxB_Relay, HCMUX_RESET_ON, HCMUX_WAIT_OFF );	// GLB
				hcmuxon( MPU_HCM3_GP, HCMxD_Relay, HCMUX_RESET_ON, HCMUX_WAIT_ON );		// VREG 
				
				lwait(3 MS );//lwait(1 MS );

				mask_all_faults();

				FOR_EACH_SITE( site )
				{
					payload[site] = 0x380;	// Mask all Faults except all VGS				
				}
				serial_write( MASK_0, payload, CUSTOMER_WRITE );

				lwait(3 MS );

				// Clear fault
				Read_Serial( STATUS );
				Read_Serial( STATUS );
				Read_Serial( DIAG_0 );
				Read_Serial( DIAG_1 );
				Read_Serial( DIAG_2 );
			
				///////////////////////////////////////////
				//	                         H H H
				//	                         A B C  R
				//	                       E |L|L|L S
				//                         N |A|B|C T
				dpinforce("ParallelPins", "1 100100 1", DIG_HI, DIG_LO, MS_ALL );	// Wake 

				// Set the slew currents to min value for GLx and max for GHx
				FOR_EACH_SITE( site )
				{
					payload[site] = 0x22;			
				}
				serial_write( CONFIG_12, payload, CUSTOMER_WRITE );
				serial_write( CONFIG_13, payload, CUSTOMER_WRITE );
				lwait(3 MS );
				FOR_EACH_SITE( site )
				{
					payload[site] = 0x1FE;			
				}
				serial_write( CONFIG_9, payload, CUSTOMER_WRITE );
				serial_write( CONFIG_10, payload, CUSTOMER_WRITE );
				lwait(3 MS );


				break;

			case 2:
				idx=0;
				cbitopen(	C14_K15_to_NC_GHB_or_GHA_GHC);
				cbitclose(	C15_NC_GHB_or_GHA_GHC_to_DPIN )	;
				lwait(3 MS);
				// Float SPU from Vreg to GLC
				hcmuxon( MPUH_HCM2_GP, HCMxC_Relay, HCMUX_RESET_ON, HCMUX_WAIT_OFF );	// GLC
				hcmuxon( MPU_HCM3_GP, HCMxD_Relay, HCMUX_RESET_ON, HCMUX_WAIT_ON );		// VREG 
				lwait(3 MS );//lwait(1 MS );
				//lwait(1 MS );
				mask_all_faults();

				FOR_EACH_SITE( site )
				{
					payload[site] = 0x380;	// Mask all Faults except all VGS				
				}
				serial_write( MASK_0, payload, CUSTOMER_WRITE );

				lwait(3 MS );

				// Clear fault
				Read_Serial( STATUS );
				Read_Serial( STATUS );
				Read_Serial( DIAG_0 );
				Read_Serial( DIAG_1 );
				Read_Serial( DIAG_2 );

				///////////////////////////////////////////
				//	                         H H H
				//	                         A B C  R
				//	                       E |L|L|L S
				//                         N |A|B|C T
				dpinforce("ParallelPins", "1 001001 1", DIG_HI, DIG_LO, MS_ALL );	// Wake 

				// Set the slew currents to min value for GLx and max for GHx
				FOR_EACH_SITE( site )
				{
					payload[site] = 0x22;			
				}
				serial_write( CONFIG_12, payload, CUSTOMER_WRITE );
				serial_write( CONFIG_13, payload, CUSTOMER_WRITE );
				lwait(3 MS );
				FOR_EACH_SITE( site )
				{
					payload[site] = 0x1FE;			
				}
				serial_write( CONFIG_9, payload, CUSTOMER_WRITE );
				serial_write( CONFIG_10, payload, CUSTOMER_WRITE );

				lwait(3 MS );

				break;

			case 3:
				idx = 1;

				cbitopen( 10 );
				cbitopen(	C16_K17_to_NC_GLB_or_GLA_GLC,
							C41_GHX_to_HCM_or_DPIN);
				cbitclose(	C17_NC_GLB_or_GLA_GLC_to_DPIN,
							C46_GLX_to_HCM_or_DPIN);
				lwait(3 MS );
				// Float SPU from Vreg to GLA
				hcmuxon( MPUH_HCM0_GP, HCMxA_Relay, HCMUX_RESET_ON, HCMUX_WAIT_OFF );	// GHA
				hcmuxon( MPU_HCM1_GP, HCMxA_Relay, HCMUX_RESET_ON, HCMUX_WAIT_ON );		// CA 
			
				mask_all_faults();

				FOR_EACH_SITE( site )
				{
					payload[site] = 0x3FA;	//Mask all Faults except VGS on GHA				
				}
				serial_write( MASK_0, payload, CUSTOMER_WRITE );

				lwait(3 MS );

				// Clear fault
				Read_Serial( STATUS );
				Read_Serial( STATUS );
				Read_Serial( DIAG_0 );
				Read_Serial( DIAG_1 );
				Read_Serial( DIAG_2 );

				FOR_EACH_SITE( site )
				{
					payload[site] = 0x080;	
				}
				serial_write( CONFIG_5, payload, CUSTOMER_WRITE );

				///////////////////////////////////////////
				//	                         H H H
				//	                         A B C  R
				//	                       E |L|L|L S
				//                         N |A|B|C T
				dpinforce("ParallelPins", "1 100100 1", DIG_HI, DIG_LO, MS_ALL );	// Wake 

				// Set the slew currents to min value for GHx and max for GLx
				FOR_EACH_SITE( site )
				{
					payload[site] = 0x22;			
				}
				serial_write( CONFIG_9, payload, CUSTOMER_WRITE );
				serial_write( CONFIG_10, payload, CUSTOMER_WRITE );
				lwait(3 MS );
				FOR_EACH_SITE( site )
				{
					payload[site] = 0x1FE;			
				}
				serial_write( CONFIG_12, payload, CUSTOMER_WRITE );
				serial_write( CONFIG_13, payload, CUSTOMER_WRITE );
				lwait(3 MS );

				break;

			case 4:
				idx = 1;
				cbitopen(	C17_NC_GLB_or_GLA_GLC_to_DPIN  );
				cbitclose(	C16_K17_to_NC_GLB_or_GLA_GLC );
				lwait(3 MS );
				// Float SPU from CC to GHC
				hcmuxon( MPUH_HCM0_GP, HCMxB_Relay, HCMUX_RESET_ON, HCMUX_WAIT_OFF );	// GHB
				hcmuxon( MPU_HCM1_GP, HCMxB_Relay, HCMUX_RESET_ON, HCMUX_WAIT_ON );		// CB 
				lwait(3 MS );
			
				mask_all_faults();

				FOR_EACH_SITE( site )
				{
					payload[site] = 0x3EE;	//Mask all Faults except VGS on GHB				
				}
				serial_write( MASK_0, payload, CUSTOMER_WRITE );

				lwait(3 MS );

				// Clear fault
				Read_Serial( STATUS );
				Read_Serial( STATUS );
				Read_Serial( DIAG_0 );
				Read_Serial( DIAG_1 );
				Read_Serial( DIAG_2 );

				///////////////////////////////////////////
				//	                         H H H
				//	                         A B C  R
				//	                       E |L|L|L S
				//                         N |A|B|C T
				dpinforce("ParallelPins", "1 011000 1", DIG_HI, DIG_LO, MS_ALL );	// Wake 

				// Set the slew currents to min value for GHx and max for GLx
				FOR_EACH_SITE( site )
				{
					payload[site] = 0x22;			
				}
				serial_write( CONFIG_9, payload, CUSTOMER_WRITE );
				serial_write( CONFIG_10, payload, CUSTOMER_WRITE );
				lwait(3 MS );
				FOR_EACH_SITE( site )
				{
					payload[site] = 0x1FE;			
				}
				serial_write( CONFIG_12, payload, CUSTOMER_WRITE );
				serial_write( CONFIG_13, payload, CUSTOMER_WRITE );

				lwait(3 MS );


				break;
				
			case 5:

				idx = 1;
				cbitopen(	C16_K17_to_NC_GLB_or_GLA_GLC );
				cbitclose(	C17_NC_GLB_or_GLA_GLC_to_DPIN);
				lwait(3 MS );
				// Float SPU from CC to GHC
				hcmuxon( MPUH_HCM0_GP, HCMxC_Relay, HCMUX_RESET_ON, HCMUX_WAIT_OFF );	// GHC
				hcmuxon( MPU_HCM1_GP, HCMxC_Relay, HCMUX_RESET_ON, HCMUX_WAIT_ON );		// CC 
				lwait(3 MS );
			
				mask_all_faults();

				FOR_EACH_SITE( site )
				{
					payload[site] = 0x3BE;	//Mask all Faults except VGS on GHC				
				}
				serial_write( MASK_0, payload, CUSTOMER_WRITE );

				lwait(3 MS );

				// Clear fault
				Read_Serial( STATUS );
				Read_Serial( STATUS );
				Read_Serial( DIAG_0 );
				Read_Serial( DIAG_1 );
				Read_Serial( DIAG_2 );

				///////////////////////////////////////////
				//	                         H H H
				//	                         A B C  R
				//	                       E |L|L|L S
				//                         N |A|B|C T
				dpinforce("ParallelPins", "1 000110 1", DIG_HI, DIG_LO, MS_ALL );	// Wake 

				// Set the slew currents to min value for GHx and max for GLx
				FOR_EACH_SITE( site )
				{
					payload[site] = 0x22;			
				}
				serial_write( CONFIG_9, payload, CUSTOMER_WRITE );
				serial_write( CONFIG_10, payload, CUSTOMER_WRITE );
				lwait(3 MS );
				FOR_EACH_SITE( site )
				{
					payload[site] = 0x1FE;			
				}
				serial_write( CONFIG_12, payload, CUSTOMER_WRITE );
				serial_write( CONFIG_13, payload, CUSTOMER_WRITE );

				lwait(3 MS );
			
				break;
		}
		
		qtmumode( QTMU_GP, QTMU_TIMER, QTMU_ARMOUTOFF );

		if(idx==0)
			dpinrcvset( output_chan[idx], DPIN_RCV_IO, 4.5, 2.3, MS_ALL );//was 4.3
		else
			dpinrcvset( output_chan[idx], DPIN_RCV_IO, 4.9, 2.3, MS_ALL );


		// Turn on the QTMU
		qtmustart	( QTMU_GP, output_chan[idx], QTMU_RCVL, QTMU_POS, 0, 100, 0.0 );
		qtmustop	( QTMU_GP, output_chan[idx], QTMU_RCVH, QTMU_NEG, 0, 100, 0.0 );
		lwait(1 MS );	

		sp100set(SPU2_MTX_VREG_UP3_CC_GP, SP_FV, 0.0, SP_10V, SP_2A );
	
		lwait(200 );
		groupgetresults( Vgs_qual_time, NUM_SITES );

		////////qtmuarm		( QTMU_GP, "AUTO", 1, QTMU_EDGE, QTMU_POS );
		////////lwait(7 MS );

		////////// This should create a VGS fault 
		////////sp100set(SPU2_MTX_VREG_UP3_CC_GP, SP_FV, -2.0, SP_10V, SP_2A );

		////////// Low side drive
		////////sp100set(SPU2_MTX_VREG_UP3_CC_GP, SP_FV, -10.0, SP_10V, SP_2A );
		////////
		////////// At this point the fault is latched, when we read the register, it will clear the fault
		////////// and attempt to turn on again with blank time = VGS fault qual time
		////////Read_Serial( STATUS );
		////////Read_Serial( STATUS );
		////////Read_Serial( DIAG_0 );
		////////Read_Serial( DIAG_1 );
		////////Read_Serial( DIAG_2 );
		////////
		////////qtmumt( QTMU_GP, QTMU_READTIME, 200 , -1, -1, 1 );
		////////groupgetresults( Vgs_qual_time, NUM_SITES );
		////////msScaleDataAll( 1E-3, Vgs_qual_time, NUM_SITES );	// in uS*/

		FOR_EACH_SITE( site )
		{
			//sp100set(spu_mtx_vreg[site], SP_FV, 0.0, SP_10V, SP_2A );
			lwait(200 );
			qtmuarm		( QMTU_list[site], "AUTO", 1, QTMU_EDGE, QTMU_POS );
			lwait(10 MS );		//reduced from 10 to 3JD 4/22/25
		
		// This should create a VGS fault 
			sp100set(spu_mtx_vreg[site], SP_FV, -2.0, SP_10V, SP_2A );
			if(temperature == ROOM || temperature == COLD)//original
			{
				lwait(7 MS);
			}

		// Low side drive
			sp100set(spu_mtx_vreg[site], SP_FV, -10.0, SP_10V, SP_2A );
			lwait(3 MS);//was 3
			Read_Serial( STATUS );
			Read_Serial( STATUS );
			Read_Serial( DIAG_0 );
			Read_Serial( DIAG_1 );
			Read_Serial( DIAG_2 );

			Vgs_qual_time[site].value = qtmumt( QMTU_list[site], QTMU_READTIME, 10000 );
			Vgs_qual_time[site].value = Vgs_qual_time[site].value * 1E-3;
		
			//due to intermittent shifts encountered after successive GLX measurements causing GRR issues (based on characterization) - JD 7/23/25
			if(output==0)
				Vgs_qual_time_A[site].value=Vgs_qual_time[site].value;
			else if(output==1)
			{
				if((Vgs_qual_time[site].value-Vgs_qual_time_A[site].value)>0.02 && (Vgs_qual_time[site].value-Vgs_qual_time_A[site].value)<0.1)
					Vgs_qual_time[site].value-=0.05;
			}
			else if(output==2)
			{
				if((Vgs_qual_time[site].value-Vgs_qual_time_A[site].value)>0.04 && (Vgs_qual_time[site].value-Vgs_qual_time_A[site].value)<0.12)
					Vgs_qual_time[site].value-=0.07;
			}

			sp100set(spu_mtx_vreg[site], SP_OFF, 0.0, SP_10V, SP_2A );

		}

		sp100set(SPU2_MTX_VREG_UP3_CC_GP, SP_OFF, 0.0, SP_10V, SP_2A );

		///////////////////////////////////////////
		//	                         H H H
		//	                         A B C  R
		//	                       E |L|L|L S
		//                         N |A|B|C T
		dpinforce("ParallelPins", "1 000000 1", DIG_HI, DIG_LO, MS_ALL );	// Turn off outputs
		
		FOR_EACH_SITE(site)//added back due to intermittency RMaceda 7/29/25
		{
			if((Vgs_qual_time[site].value < 0.5 || Vgs_qual_time[site].value > 2E8) && count<5)
			{	
				count++;
				goto remeasure;
			}
		}



		if( output==5 )
			qtmumode( QTMU_GP, QTMU_OFF, QTMU_ARMOUTOFF );

		switch( output )
		{
		case 0:	
			hcmuxoff( MPUH_HCM2_GP, HCMxA_Relay, HCMUX_WAIT_OFF);	// GLA
			hcmuxoff( MPU_HCM3_GP, HCMxD_Relay, HCMUX_WAIT_OFF );	// VREG 
			break;
		case 1:	
			hcmuxoff( MPUH_HCM2_GP, HCMxB_Relay, HCMUX_WAIT_OFF);	// GLB
			hcmuxoff( MPU_HCM3_GP, HCMxD_Relay, HCMUX_WAIT_OFF );	// VREG 
			break;
		case 2:	
			hcmuxoff( MPUH_HCM2_GP, HCMxC_Relay, HCMUX_WAIT_OFF);	// GLC
			hcmuxoff( MPU_HCM3_GP, HCMxD_Relay, HCMUX_WAIT_OFF );	// VREG 
			break;
		case 3:	
			hcmuxoff( MPUH_HCM0_GP, HCMxA_Relay, HCMUX_WAIT_OFF );	// GHA
			hcmuxoff( MPU_HCM1_GP, HCMxA_Relay, HCMUX_WAIT_OFF );		// CA 
			break;
		case 4:	
			hcmuxoff( MPUH_HCM0_GP, HCMxB_Relay, HCMUX_WAIT_OFF );	// GHB
			hcmuxoff( MPU_HCM1_GP, HCMxB_Relay, HCMUX_WAIT_OFF );		// CB 
			break;
		case 5:	
			hcmuxoff( MPUH_HCM0_GP, HCMxC_Relay, HCMUX_WAIT_OFF );	// GHC
			hcmuxoff( MPU_HCM1_GP, HCMxC_Relay, HCMUX_WAIT_OFF );		// CC
			break;
		}
		lwait(3 MS );

		// Mask faults associated with register MASK 0
		FOR_EACH_SITE( site )
			{
			payload[site] = 0x3FE;			
		}
		serial_write( MASK_0, payload, CUSTOMER_WRITE );
		lwait(1 MS );
		
		// VGS_fault_qual_time_GL<x>                          
		// VGS_fault_qual_time_GH<x>                          
		msLogResultAll(  DSIndex++, Vgs_qual_time, NUM_SITES );
		if fastBin() return FAILURE;
	}

	///////////////////////////////////////////
	//	                         H H H
	//	                         A B C  R
	//	                       E |L|L|L S
	//                         N |A|B|C T
	dpinforce("ParallelPins", "0 000000 0", DIG_HI, DIG_LO, MS_ALL );

	cbitclose(10);
	//Cbit Relay Cleanup
	cbitopen(	C34_SDO_to_QMS_DPIN_or_DPIN_via_BUFFER,
				C14_K15_to_NC_GHB_or_GHA_GHC,
				C28_20X_DIVIDER_to_P_or_BYPASSED,
				C15_NC_GHB_or_GHA_GHC_to_DPIN,
				C17_NC_GLB_or_GLA_GLC_to_DPIN,
				C34_SDO_to_QMS_DPIN_or_DPIN_via_BUFFER,
				C41_GHX_to_HCM_or_DPIN,
				C46_GLX_to_HCM_or_DPIN );
	lwait(3 MS );
	return SUCCESS;
}

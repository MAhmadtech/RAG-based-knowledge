#include	"includes.h"

// Test Function: Bootstrap
ETS_PRGFLOW_FUNC Bootstrap( int DSIndex, LPCTSTR TestLabel )
{
	int _DSIndex = DSIndex;
	char* testName = ConvertTestLabeltoChar(TestLabel);

	SetTestNumber( TestNmbr[DSIndex] );
    SetSubTestNumber( SubTestNmbr[DSIndex] );

	if (0)        //GetUserSwitch(GP5) )
	{
		lwait(1000 MS);
	}
	
	if( location == PROBETEST  && probe_pass == POSTBAKE )
		return( msSiteStat( MS_ALL ) );

	//if( location == PACKAGETEST && temperature == ROOM && limits == FT_LIMITS )
	//	return		( msSiteStat( MS_ALL ) );

	CPP_TT_LOGGING_v2(1, 1, _DSIndex,testName); //start TestTime Logging
	
	if( stop_on_break )
		lwait(1 );
	
	double	vbb		= VBB_MIN,
			lgc_hi	= 5.0,
			lgc_lo	= 0.0,
			vreg	= 12.0,		// must be high enough so I-limit AWG
			ds_index_temp;		 
									// doesn't drag things too far below GND
	RESULTS_STR vdboot10ma[NUM_SITES],
				vdboot50ma[NUM_SITES],
				vdboot100ma[NUM_SITES],
				vdboot150ma[NUM_SITES],
				rdboot[NUM_SITES],
				ilim_13v[NUM_SITES];

	int			start,
				stop,
				segment_size	= AWG_STEP_D / 4,
				site,
				Vreg_SPU = SPU0_MTX_VBRG_UP1_CA_GP,
				Vboot_SPU = SPU2_MTX_VREG_UP3_CC_GP;
	char		data_name[50];

	gprclosem (	GPM_MPU_to_GND_or_DIFF_GP );		// Float MPU\HCM lines
	gprclosek(  GPK_SPU2_to_GND_or_DIFF_GP,			// float SPU2
				GPK_QMS2_to_GND_or_DIFF_GP );		// float QMS2
	lwait(3 MS);

	cbitclose(	C38_MPUHL_QMS_to_MTX,	//MPU\QMS to MTX
				C20_QMS_MUX,		//QMS2 to MTX
				C21_QMS_MUX );		//QMS2 to MTX

//------------------------------------------------
	//-----Adding VBB and VREG capa
	cbitclose(	C7_2p2UF_to_BLEEDER_or_VBB ,		// 2.2 uf cap on VBB, VREG
			C11_2p2UF_to_BLEEDER_or_VREG 
				);
//-------------------------------------------------
	lwait(3 MS);

	maton(MTX_SPU0H_GP,MTX3_MPU88A_L_DIF_HCM_GP, FALSE );
	maton(MTX_SPU2L_GP,MTX3_MPU88A_L_DIF_HCM_GP, FALSE );
	maton(MTX_SPU2L_GP,MTX0_VREG_GP, FALSE );			//	VREG
	maton(MTX_SPU2H_GP,MTX2_MPU88A_H_HCM_GP, FALSE );	//	HCM for Cx
	
	if (Offline)
		alarmset( ALARM_OVERRANGE, OFF );

	///////////////////////////////////////////
	//	                         H H H
	//	                         A B C  R
	//	                       E |L|L|L S
	//                         N |A|B|C T
	dpinforce("ParallelPins", "- ------ 1", DIG_HI, DIG_LO, MS_ALL );	// Wake 

	vbb = VBB_MIN;
	sp100set( SPU3_UP4_VBB_S1_GP, SP_FV, vbb, SP_100V, SP_100MA );
	lwait(5 MS);//additional delay for power up 
	//----------------------------------------------------------------------
	// set up the spu to force a current AWG and digitize voltage
	//----------------------------------------------------------------------

	sp100set( Vreg_SPU, SP_FV, vreg, SP_30V, SP_100MA);
	lwait(5 MS);//additional delay for vreg setup

	sp100set( Vboot_SPU, SP_FIAWG, 0.0, SP_10V, SP_200MA);//turn on spu to force current AWG =0mA
	sp100awgselect	( Vboot_SPU, DIODE_R_I_AWG, 1, 1,  AWG_STEP_D, 0 );
	sp100filter( Vboot_SPU, SP_VFILTER_300KHZ, SP_IFILTER_300KHZ, SP_ACFILTER_1KHZ_OFF );
	lwait(3 MS);//additional delay for load current setup

//	sp100set( Vboot_SPU, SP_FIAWG, -10.0, SP_10V, SP_200MA);//turn on spu to force current AWG = -10mA
//	lwait(3 MS);//additional delay for load current

	qmsset		( QMS2_GP, QMS_5V, QMS_100KHZ );
	qmsadcmode	( QMS2_GP, QMS_ADC16 );

	lwait(1 MS);

	mcuconnect	( MCLK_CH0, "GROUP%d, GROUP%d", Vboot_SPU, QMS2_GP );
	namearray	( DIODE_R_I_AWG, NAMEARRAY_SP100_AWG, Vboot_SPU, 1 );

	//----------------------------------------------------------------------
	// Determine the bootstrap diode forward voltage and its impedance
	//----------------------------------------------------------------------
	for(int Cx = 0; Cx < 3; Cx++)
	{
		switch (Cx)
		{
			case 0:				
				hcmuxon( MPU_HCM1_GP, HCMxA_Relay, HCMUX_RESET_ON, HCMUX_WAIT_ON );	// CA				
				plotoverlaytitles( "Bootstrap VForward A", "Time" );
			break;

			case 1:		
				hcmuxon( MPU_HCM1_GP, HCMxB_Relay, HCMUX_RESET_ON, HCMUX_WAIT_ON );	// CB
				plotoverlaytitles( "Bootstrap VForward B", "Time" );
			break;					
			case 2:				  
				hcmuxon( MPU_HCM1_GP, HCMxC_Relay, HCMUX_RESET_ON, HCMUX_WAIT_ON );	// CC
				plotoverlaytitles( "Bootstrap VForward C", "Time" );
			break;
		}

		lwait( 3 MS);//add delay for matrix

		sp100set( Vboot_SPU, SP_FIAWG, -10.0, SP_10V, SP_200MA);
		lwait( 5 MS);//add delay for load current stability

		mcurun( DIODE_I_SEQ, MCU_NODIGITAL, 1 );

		switch (Cx)
		{
			case 0:				
				namearray( DIODE_V_OUTA, NAMEARRAY_QMS_DSP, QMS2_GP, 1 );
				sprintf(data_name, DIODE_V_OUTA );
			break;

			case 1:		
				namearray( DIODE_V_OUTB, NAMEARRAY_QMS_DSP, QMS2_GP, 1 );
				sprintf(data_name, DIODE_V_OUTB );
				break;					
			case 2:				  
				namearray( DIODE_V_OUTC, NAMEARRAY_QMS_DSP, QMS2_GP, 1 );
				sprintf(data_name, DIODE_V_OUTC );
				break;
		}
		if (which_plots[BOOTSTRAP_PLOTS])
		{
			dsp_dsptohost	( data_name,data_name,1,AWG_STEP_D);
			plotoverlay		( DIODE_R_I_AWG,ADD_OVERLAY);
			plotoverlay		( data_name,SHOW_OVERLAY);
		} 

		start = 0+5;
		stop = (int)(AWG_STEP_D/4.0);
		dspaverage( data_name, start, stop );
		groupgetresults(vdboot10ma, NUM_SITES);
		msScaleDataAll(-1, vdboot10ma, NUM_SITES);
		msLogResultAll(DSIndex++, vdboot10ma, NUM_SITES);// 19.1 Bootstrap VDbootA 10 mA
		if(fastBin()) return( msSiteStat( MS_ALL ) );


		start = (int)(AWG_STEP_D/4.0) + 5;
		stop = (int)(AWG_STEP_D/2.0);
		dspaverage( data_name, start, stop );
		groupgetresults(vdboot50ma, NUM_SITES);
		msScaleDataAll(-1, vdboot50ma, NUM_SITES);// 19.5 Bootstrap RDbootB
		msLogResultAll(DSIndex++, vdboot50ma, NUM_SITES);// 19.2 Bootstrap VDbootA 50 mA
		if(fastBin()) return( msSiteStat( MS_ALL ) );

		start = (int)(AWG_STEP_D/2.0) + 5;
		stop = (int)(AWG_STEP_D*3.0/4.0);
		dspaverage( data_name, start, stop );
		groupgetresults(vdboot100ma, NUM_SITES);
		msScaleDataAll(-1, vdboot100ma, NUM_SITES);
		msLogResultAll(DSIndex++, vdboot100ma, NUM_SITES);// 19.3 Bootstrap VDbootA 100 mA
		if(fastBin()) return( msSiteStat( MS_ALL ) );

		start = (int)(AWG_STEP_D*3.0/4.0) + 5;
		stop = AWG_STEP_D-1;
		dspaverage( data_name, start, stop );
		groupgetresults(vdboot150ma, NUM_SITES);
		msScaleDataAll(-1, vdboot150ma, NUM_SITES);
		msLogResultAll(DSIndex++, vdboot150ma, NUM_SITES);// 19.4 Bootstrap VDbootA 150 mA
		if(fastBin()) return( msSiteStat( MS_ALL ) );

		ds_index_temp = DSIndex;

		FOR_EACH_SITE(site)
		{
			DSIndex = (int)ds_index_temp;
			rdboot[site].value = (vdboot150ma[site].value - vdboot50ma[site].value) / 0.1;
			msLogResult(site, DSIndex, rdboot[site].value);// 19.5 Bootstrap RDbootA 
		}
		DSIndex++;
		SetSubTestNumber( SubTestNmbr[DSIndex] );
		if fastBin() return msSiteStat( MS_ALL );	

	}	// end Cx loop
	mcuconnect	( MCLK_CHLOFF,  "GROUP%d", QMS2_GP );
	//----------------------------------------------------------------------
	// Determine the bootstrap diode current limit
	// set up the SPU to force a Voltage AWG and digitize current
	//----------------------------------------------------------------------

	sp100set		( Vboot_SPU, SP_FVAWG, 0.0, SP_30V, SP_1A);	// spu force voltage AWG
	sp100awgselect	( Vboot_SPU, DIODE_LIM_V_AWG, 1, 1);
	sp100adcmode	( Vboot_SPU, SP_MV_OFF, SP_MI_1X, 1 );
	dspmode			( Vboot_SPU, DSP_SP100, SP100_ION );
	namearray		( DIODE_LIM_V_AWG, NAMEARRAY_SP100_AWG, Vboot_SPU, 1 );

	//----------------------------------------------------------------------
	// Determine the bootstrap ilimit
	//----------------------------------------------------------------------
	for(int Cx = 0; Cx < 3; Cx++)
	{
		switch (Cx)
		{
			case 0:				
				hcmuxon( MPU_HCM1_GP, HCMxA_Relay, HCMUX_RESET_ON, HCMUX_WAIT_ON );	// CA
				plotoverlaytitles( "Bootstrap Current Limit A", "Time" );
			break;

			case 1:		
				hcmuxon( MPU_HCM1_GP, HCMxB_Relay, HCMUX_RESET_ON, HCMUX_WAIT_ON );	// CB
				plotoverlaytitles( "Bootstrap Current Limit B", "Time" );
			break;					
			case 2:				  
				hcmuxon( MPU_HCM1_GP, HCMxC_Relay, HCMUX_RESET_ON, HCMUX_WAIT_ON );	// CC
				plotoverlaytitles( "Bootstrap Current Limit C", "Time" );
			break;
		}

		lwait( 1 MS);
		mcurun		( DIODE_V_SEQ, MCU_NODIGITAL, 1 );

		namearray( DIODE_I_OUTA, NAMEARRAY_SP100_IADC_DSP, Vboot_SPU, 1 );

		if (which_plots[BOOTSTRAP_PLOTS])
		{
			dsp_dsptohost	(DIODE_I_OUTA,DIODE_I_OUTA,1,AWG_STEP_DV);
			plotoverlay		( DIODE_LIM_V_AWG,ADD_OVERLAY);
			plotoverlay		( DIODE_I_OUTA,SHOW_OVERLAY);
		} 

		start = 30;
		stop = AWG_STEP_DV - 10;	// V goes back down starting after 10 before end
		dspaverage( DIODE_I_OUTA, start, stop );
		groupgetresults(ilim_13v, NUM_SITES);
		msScaleDataAll( -1, ilim_13v, NUM_SITES );	//invert to match datasheet
		msLogResultAll(DSIndex++, ilim_13v, NUM_SITES);// 130.30 Bootstrap ILim BootA 12V
		if fastBin() return msSiteStat( MS_ALL );	
	}	// end Cx loop

	//----------------------------------------------------------------------
	// Cleanup
	//----------------------------------------------------------------------
	mcuconnect	( MCLK_CH0, "GROUP%d", Vboot_SPU );
	///////////////////////////////////////////
	//	                         H H H
	//	                         A B C  R
	//	                       E |L|L|L S
	//                         N |A|B|C T
	dpinforce("ParallelPins", "- ------ 0", DIG_HI, DIG_LO, MS_ALL );	// Sleep
	
	dspmode( Vboot_SPU, DSP_SP100, SP100_OFF );
	sp100filter( Vboot_SPU, SP_VFILTER_19KHZ, SP_IFILTER_19KHZ, SP_ACFILTER_1KHZ_OFF );

	vbb = VBB_MIN;
	sp100set( SPU3_UP4_VBB_S1_GP, SP_FV, 0.0, SP_100V, SP_100MA );
	sp100set( Vboot_SPU, SP_OFF, -10.0, SP_10V, SP_200MA);
	sp100set( Vreg_SPU, SP_OFF, vreg, SP_30V, SP_10MA);
	lwait(1 MS );
	sp100set( SPU3_UP4_VBB_S1_GP, SP_FV, vbb, SP_100V, SP_100MA );

	matsiteclr( -1 );
	hcmuxoff( MPU_HCM1_GP, HCMUX_FS_ALL, HCMUX_WAIT_OFF );
	
	if (Offline)
		alarmset( ALARM_OVERRANGE, ON );

	qmsset		( QMS2_GP, QMS_OFF, QMS_100KHZ );
	qmsadcmode	( QMS2_GP, QMS_ADC_OFF );
	
	gpropenm (	GPM_MPU_to_GND_or_DIFF_GP );		// Float MPU\HCM lines
	gpropenk(  GPK_SPU2_to_GND_or_DIFF_GP,			// float SPU2
				GPK_QMS2_to_GND_or_DIFF_GP );		// float QMS2
	lwait(3 MS);

	cbitopen(	C38_MPUHL_QMS_to_MTX,	//MPU\QMS to MTX
				C20_QMS_MUX,		//QMS2 to MTX
				C21_QMS_MUX );		//QMS2 to MTX


//------------------------------------------------
	//-----Adding VBB and VREG capa
	cbitopen(	C7_2p2UF_to_BLEEDER_or_VBB ,		// 2.2 uf cap on VBB, VREG
				C11_2p2UF_to_BLEEDER_or_VREG 
				);
//-------------------------------------------------

	lwait(3 MS);

	CPP_TT_LOGGING_v2(1, 0, _DSIndex, testName); //stop TestTime Logging
	delete[] testName; testName = NULL; // Good practice to prevent dangling pointers.

	return( msSiteStat( MS_ALL ) );
} // END_ETS_PRGFLOW_FUNC
	//gprclosem(	GPM_UP4_SPU_GP);			// SPU3H to VBB
	//cbitclose(	C57_Sx_to_PGND,				//Sx to gnd
	//				C58_LSSx_to_PGND,			//LSSx to gnd
	//				C1_APU_to_STR_SDI_SCK_or_CS1M_CS2M_CP2,
	//				C4_APU_to_SDO_or_CS3P,
	//				C47_APU_to_SCK_or_CP2,		// disconnect APUs from SPI
	//				C28_20X_DIVIDER_to_P_or_BYPASSED,	//P and M tied
	//				C10_CSxM_to_AGND_or_APU,			//M grounded
	//				C9_APU_to_CP1_or_VREG);


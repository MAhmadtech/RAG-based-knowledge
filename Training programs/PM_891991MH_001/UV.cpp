#include	"includes.h"

// Test Function: UV
ETS_PRGFLOW_FUNC UV( int DSIndex, LPCTSTR TestLabel )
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


	if( stop_on_break )
		lwait(1 );
	CPP_TT_LOGGING_v2(1, 1, _DSIndex,testName); //start TestTime Logging

	////////////////////////////////////////////////////////////
	// Declare / initialize local function variables
	////////////////////////////////////////////////////////////
	ACCUMULATOR_STR accum[NUM_SITES];

	//DPIN_FAILSTR	FailData[5];

	RESULTS_STR	index[NUM_SITES],
				falling[NUM_SITES],
				//falling2[NUM_SITES],
				rising[NUM_SITES],
				//Log_POR_VBB[NUM_SITES],
				VDDUV_Rise[NUM_SITES],
				VDDUV_Fall[NUM_SITES];
	
	double			vbb			= VBB_MIN,
					vSx,
					vreg = 12,
					//max_load[NUM_SITES][3], 
					Log_POR[NUM_SITES];

	int				phase,
					site,
					size,
					i = 0,
					QMS_list[] = { 0, 1, 4, 5 }, 
					SPU_list[] = { SPU3,  SPU11,  SPU31,  SPU39 },
					APU_list[] = { APU16,  APU40,  APU64,  APU88 },
					APU_STR_list[] = { APU17,APU41,APU65,APU89 },
					APU_SDO_list[] = { APU21,APU45,APU69,APU93 };
					//failstep[NUM_SITES],
					//count;

	char	*ph[] = {"A","B","C"}, 
			*por[] = {"Logic", "Analog"},
			*VBB_POR_AWG_NAME[] = 
			{	VBB_POR_AWG,
				VBB_POR_AWG_RISE
			};

	sp100setcapload( SPU3_UP4_VBB_S1_GP, SP_FV, 0.0, SP_100V, SP_100MA, 2 );

	cbitclose(	C1_APU_to_STR_SDI_SCK_or_CS1M_CS2M_CP2 );
	cbitclose(	/*C31_AMP_INPUTS_to_GND_DIV_or_APU,*/
				C0_APU_to_DIAG_or_CS1P,
				C38_MPUHL_QMS_to_MTX); 
	lwait(3 MS);

	gprclosem(	GPM_HCM15_to_H_only_or_H_and_L_GP,
				GPM_MPU_to_GND_or_DIFF_GP );	//  HCM via MPU88A to MTX2,3 for SPU2
	gprclosek(	GPK_SPU2_to_GND_or_DIFF_GP );	// float SPU2
	lwait(3 MS);
	cbitopen (	C57_Sx_to_PGND,
				C51_QMS_MUX,
				C10_CSxM_to_AGND_or_APU );

	cbitclose(	C7_2p2UF_to_BLEEDER_or_VBB,		// 2.2 uf cap on VBB, VREG
				C11_2p2UF_to_BLEEDER_or_VREG );
	lwait(3 MS);


	maton(MTX_SPU0H_GP,MTX3_MPU88A_L_DIF_HCM_GP, FALSE );
	maton(MTX_SPU2L_GP,MTX3_MPU88A_L_DIF_HCM_GP, FALSE );
	maton(MTX_SPU2H_GP,MTX2_MPU88A_H_HCM_GP, FALSE );	//	HCM for Cx
	hcmuxon( MPU_HCM1_GP, HCMxA_Relay, HCMUX_RESET_ON, HCMUX_WAIT_ON );	// CA
	hcmuxon( MPU_HCM3_GP, HCMxA_Relay, HCMUX_RESET_ON, HCMUX_WAIT_ON );	// SA

	lwait(1 MS );

	vSx = 0.0;
	sp100set	(SPU0_MTX_VBRG_UP1_CA_GP, SP_FV, vSx, SP_10V, SP_20MA);

	lwait(1 MS );


	////////////////////////////////////////////////////////////
	// VREG UVLO
	////////////////////////////////////////////////////////////

	qmsset		( QMS0_GP, QMS_5V, QMS_400KHZ );
	qmsadcmode	( QMS0_GP, QMS_ADC16 );

	for(int VRUx = 0; VRUx < 2; VRUx++)// two vreg uvlo settings for 4911
	{
		switch (VRUx)
		{
			case 0:		
				sp100setcapload( SPU3_UP4_VBB_S1_GP, SP_FV, vbb, SP_100V, SP_500MA, 2 );

				///////////////////////////////////////////
				//	                         H H H
				//	                         A B C  R
				//	                       E |L|L|L S
				//                         N |A|B|C T
				dpinforce("ParallelPins", "- ------ 1", DIG_HI, DIG_LO, MS_ALL );

				//lwait(2 MS );
				lwait(7 MS );
				
				FOR_EACH_SITE( site )
				{
					payload[site] = VPT_PHASE_DEFAULT | VRG_8V /*| VIO_setting*/;			
				}
				serial_write( CONFIG_6, payload, CUSTOMER_WRITE );

				Read_Serial( CONFIG_6 );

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

				FOR_EACH_SITE( site )
				{
					payload[site] = MUX_VREG_UV | SDO_EN | MUX_ON_SDO;	//mux out VregUV on SDO
				}
				serial_write( TM_R0, payload, TEST_WRITE );

				apu12set(APU15_VREG_CP1_GP, APU12_FVAWG, VRG0_UV_AWG_Data[0], APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
				apu12awgselect	(APU15_VREG_CP1_GP, VRG0_UV_AWG );

				FOR_EACH_SITE( site )
				{
					payload[site] = VREG_CP_OFF;
				}
				serial_write( TM_R3, payload, TEST_WRITE );
				
				mcuconnect( MCU_CH0, "GROUP%d, GROUP%d", APU15_VREG_CP1_GP, QMS0_GP );
				namearray( VRG0_UV_AWG, NAMEARRAY_APU12AWG, APU15_VREG_CP1_GP, 1 );
				lwait(1 MS );
				mcurun( VRG0_UV_SEQ ,MCU_NODIGITAL,1);                   //response of fault pin of 6.3V

				size = (sizeof(VRG0_UV_AWG_Data)/sizeof(double));

			break;

			case 1:	
				///////////////////////////////////////////
				//	                         H H H
				//	                         A B C  R
				//	                       E |L|L|L S
				//                         N |A|B|C T
				dpinforce("ParallelPins", "- ------ 0", DIG_HI, DIG_LO, MS_ALL );
				
				lwait(1 MS );

				sp100setcapload( SPU3_UP4_VBB_S1_GP, SP_FV, 0.0, SP_100V, SP_100MA, 2 );
				lwait(1 MS );

				sp100setcapload( SPU3_UP4_VBB_S1_GP, SP_FV, vbb, SP_100V, SP_500MA, 2 ); 

				///////////////////////////////////////////
				//	                         H H H
				//	                         A B C  R
				//	                       E |L|L|L S
				//                         N |A|B|C T
				dpinforce("ParallelPins", "- ------ 1", DIG_HI, DIG_LO, MS_ALL );

				lwait(7 MS );
				
				FOR_EACH_SITE( site )
				{
					payload[site] = VPT_PHASE_DEFAULT | VRG_11V /*| VIO_setting*/;			
				}
				serial_write( CONFIG_6, payload, CUSTOMER_WRITE );

				Read_Serial( CONFIG_6 );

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
				
				FOR_EACH_SITE( site )
				{
					payload[site] = MUX_VREG_UV | SDO_EN | MUX_ON_SDO;	//mux out VregUV on SDO
				}
				serial_write( TM_R0, payload, TEST_WRITE );
			  
				apu12set(APU15_VREG_CP1_GP, APU12_FVAWG, VRG1_UV_AWG_Data[0], APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
				apu12awgselect	(APU15_VREG_CP1_GP, VRG1_UV_AWG );	

				FOR_EACH_SITE( site )
				{
					payload[site] = VREG_CP_OFF;
				}
				serial_write( TM_R3, payload, TEST_WRITE );
				
				mcuconnect( MCU_CH0, "GROUP%d, GROUP%d", APU15_VREG_CP1_GP, QMS0_GP );
				lwait(1 MS );
				namearray( VRG1_UV_AWG, NAMEARRAY_APU12AWG, APU15_VREG_CP1_GP, 1 );
				mcurun( VRG1_UV_SEQ ,MCU_NODIGITAL,1);                   //response of fault pin of 6.3V

				size = (sizeof(VRG1_UV_AWG_Data)/sizeof(double));

			break;					
		}


		////////////////////////////////////////////////////////////
		//	Transfer the results
		////////////////////////////////////////////////////////////
		namearray		( UV_Resp, NAMEARRAY_QMS_DSP, QMS0_GP, 1 );		



		////////////////////////////////////////////////////////////
		//	Plot the results 
		////////////////////////////////////////////////////////////

		if (which_plots[UV_PLOTS])
		{
			sprintf				( buff, "Vreg Under Voltage Thresh / Hys");	
			plotoverlaytitles	( buff, "Time");
			switch (VRUx)
			{
				case 0:		
					plotoverlay			( VRG0_UV_AWG, ADD_OVERLAY);
				break;
				case 1:		
					plotoverlay			( VRG1_UV_AWG, ADD_OVERLAY);
				break;
			}
			dsp_dsptohost		( UV_Resp, UV_Resp,1, size);
			plotoverlay			( UV_Resp,  SHOW_OVERLAY);
		}
		
		mcuconnect( MCU_CHLOFF, "GROUP%d, GROUP%d", APU15_VREG_CP1_GP, QMS0_GP );
		
		dspwhereat(UV_Resp, 1,size/2, 0.5);
		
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
		switch (VRUx)
		{
			case 0:		
				average(VRG0_UV_AWG, USE_ACCUM, USE_ACCUM);
			break;
			case 1:		
				average(VRG1_UV_AWG, USE_ACCUM, USE_ACCUM);
			break;
		}
		groupgetresults(falling, NUM_SITES);
		msLogResultAll(DSIndex++, falling, NUM_SITES);// Vreg falling threshold voltage out SDO 
		if(fastBin()) return( msSiteStat( MS_ALL ) );

		dspwhereat(UV_Resp, size/2, size-1, 2.9);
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
		switch (VRUx)
		{
			case 0:		
				average(VRG0_UV_AWG, USE_ACCUM, USE_ACCUM);
			break;
			case 1:		
				average(VRG1_UV_AWG, USE_ACCUM, USE_ACCUM);
			break;
		}
		groupgetresults(rising, NUM_SITES);
		msLogResultAll(DSIndex++, rising, NUM_SITES);// Vreg rising threshold voltage out of SDO
		if(fastBin()) return( msSiteStat( MS_ALL ) );

		FOR_EACH_SITE(site)
		{
			msLogResult(site, DSIndex, (rising[site].value - falling[site].value)*1E3);// hyst
		}
		DSIndex++;
		if(fastBin()) return( msSiteStat( MS_ALL ) );

		
		apu12set( APU15_VREG_CP1_GP, APU12_FV, 5.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
		lwait(2 MS);
		apu12set( APU15_VREG_CP1_GP, APU12_FV, 0.5, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
		lwait(2 MS);		
		apu12set(APU15_VREG_CP1_GP, APU12_OFF, VRG1_UV_AWG_Data[0], APU12_10V, APU12_100MA, APU12_PIN_TO_VI );

	}//end of vrx loop

	vbb			= VBB_NOM;
	sp100setcapload( SPU3_UP4_VBB_S1_GP, SP_FV, vbb, SP_100V, SP_100MA, 2 );


	////////////////////////////////////////////////////////////
	// VREG OVLO
	////////////////////////////////////////////////////////////
	FOR_EACH_SITE( site )
	{
		payload[site] = MUX_VREG_OV | SDO_EN | MUX_ON_SDO;	//mux out VregUV on SDO
	}
	serial_write( TM_R0, payload, TEST_WRITE );

	apu12set(APU15_VREG_CP1_GP, APU12_FVAWG, VREG_OV_AWG_Data[0], APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	apu12awgselect	(APU15_VREG_CP1_GP, VREG_OV_AWG );
	
	size = (sizeof(VREG_OV_AWG_Data)/sizeof(double));
	mcuconnect( MCU_CH0, "GROUP%d, GROUP%d", APU15_VREG_CP1_GP, QMS0_GP );
	
	namearray	( VREG_OV_AWG, NAMEARRAY_APU12AWG, APU15_VREG_CP1_GP, 1 );
	mcurun		( VREG_OV_SEQ ,MCU_NODIGITAL,1);                 

	////////////////////////////////////////////////////////////
	//	Transfer the results
	////////////////////////////////////////////////////////////
	namearray( OV_Resp, NAMEARRAY_QMS_DSP, QMS0_GP, 1 );		

	
	////////////////////////////////////////////////////////////
	//	Plot the results in RAIDE
	////////////////////////////////////////////////////////////

	if (which_plots[UV_PLOTS])
	{
		sprintf				( buff, "Vreg Over Voltage Thresh / Hys");	
		plotoverlaytitles	( buff, "Time");
		plotoverlay			( VREG_OV_AWG, ADD_OVERLAY);
		dsp_dsptohost		( OV_Resp, OV_Resp,1, size);
		plotoverlay			( OV_Resp,  SHOW_OVERLAY);
	}
	mcuconnect( MCU_CHLOFF, "GROUP%d, GROUP%d", APU15_VREG_CP1_GP, QMS0_GP );	
	
	dspwhereat(OV_Resp, 1,size/2, 0.5);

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
	average(VREG_OV_AWG, USE_ACCUM, USE_ACCUM);
	groupgetresults(rising, NUM_SITES);
	msLogResultAll(DSIndex++, rising, NUM_SITES);// Vreg falling threshold voltage out SDO 
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	dspwhereat(OV_Resp, size/2, size-1, 2.9);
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
	average(VREG_OV_AWG, USE_ACCUM, USE_ACCUM);
	groupgetresults(falling, NUM_SITES);

	msLogResultAll(DSIndex++, falling, NUM_SITES);// Vreg rising threshold voltage out of DIAG
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	FOR_EACH_SITE(site)
	{
		msLogResult(site, DSIndex, (rising[site].value - falling[site].value)*1E3);// hyst
	}
	DSIndex++;
	if(fastBin()) return( msSiteStat( MS_ALL ) );

//	===================================== Bootstrap UVLOs ======================================
	///////////////////////////////////////////
	//	                         H H H
	//	                         A B C  R
	//	                       E |L|L|L S
	//                         N |A|B|C T
	dpinforce("ParallelPins", "- ------ 0", DIG_HI, DIG_LO, MS_ALL );

	sp100setcapload( SPU3_UP4_VBB_S1_GP, SP_FV, 0.0, SP_100V, SP_100MA, 2 );
	vreg =11;
	apu12set(APU15_VREG_CP1_GP, APU12_FV, vreg, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	hcmuxoff( HCMUX_ALL , HCMUX_FS_ALL, HCMUX_WAIT_ON );
	lwait(1 MS );

	sp100setcapload( SPU3_UP4_VBB_S1_GP, SP_FV, vbb, SP_100V, SP_100MA, 2 );

	///////////////////////////////////////////
	//	                         H H H
	//	                         A B C  R
	//	                       E |L|L|L S
	//                         N |A|B|C T
	dpinforce("ParallelPins", "- ------ 1", DIG_HI, DIG_LO, MS_ALL );

	lwait(1 MS );
	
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

	FOR_EACH_SITE( site )
	{
		payload[site] = 0x370;	//Mask all Faults					
	}
	serial_write( MASK_2, payload, CUSTOMER_WRITE );

	
	FOR_EACH_SITE( site )
	{
		payload[site] = VPT_PHASE_DEFAULT | VRG_11V /*| VIO_setting*/;			
	}
	serial_write( CONFIG_6, payload, CUSTOMER_WRITE );

	////vreg = 8;
	////apu12set(APU15_VREG_CP1_GP, APU12_FV, vreg, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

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


	////////////////////////////////////////////////////////////
	// Set up to force AWG on Cx pin and digitize the fault output
	////////////////////////////////////////////////////////////
	vSx = vbb;

	//sp100set	(SPU0_MTX_VBRG_UP1_CA_GP, SP_FV, vSx, SP_30V, SP_100MA);					//Sx
	//sp100set	(SPU2_MTX_VREG_UP3_CC_GP, SP_FVAWG, BOOT_UV_AWG_Data[0], SP_30V, SP_100MA );	//Cx
	//sp100awgselect( SPU2_MTX_VREG_UP3_CC_GP, BOOT_UV_AWG ); //apply 11V awg on top of Sx
	//apu12set(APU15_VREG_CP1_GP, APU12_FV, vreg, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

	//FOR_EACH_SITE( site )	//..not sure if this is necessary as Cx is above Vreg anyway, may interfere with other Cx pins not powered up.
	//{
	//	payload[site] = DIS_BOOT_CHARGE;	//Disable the Boot Diode from Vreg
	//}
	//serial_write( TM_R29, payload, TEST_WRITE );
	//
	//FOR_EACH_SITE( site )
	//{
	//	payload[site] = CP_DISABLE;	//Disable the Top Off Charge Pump
	//}
	//serial_write( TM_R2, payload, TEST_WRITE );
	//
	//FOR_EACH_SITE( site )
	//{
	//	payload[site] = VPT_PHASE_DEFAULT | VRG_11V | VIO_setting;			
	//}
	//serial_write( CONFIG_6, payload, CUSTOMER_WRITE );

	/*FOR_EACH_SITE( site )
	{
		payload[site] = 0x0;			
	}
	serial_write( SOF_0, payload, CUSTOMER_WRITE );
	serial_write( SOF_1, payload, CUSTOMER_WRITE );*/

	size = (sizeof(BOOT_UV_AWG_Data)/sizeof(double));
	for (phase = 0;	phase < 3;	phase++)
	{

		switch (phase)
		{
			case 0:
				FOR_EACH_SITE( site )
				{
					payload[site] = MUX_BOOTSTRAP_UV_A | SDO_EN | MUX_ON_SDO;	//mux out VregUV on SDO
				}
				serial_write( TM_R0, payload, TEST_WRITE );
	
				// Spike Analysis -  17 Feb 2026
				// SA negative referenced to CA 
				// Connect SA pin to GND before connecting HCMUX
				cbitclose( C57_Sx_to_PGND );
				lwait( 2 MS );
				hcmuxon( MPU_HCM1_GP, HCMxA_Relay, HCMUX_RESET_ON, HCMUX_WAIT_ON );	// CA
				hcmuxon( MPU_HCM3_GP, HCMxA_Relay, HCMUX_RESET_ON, HCMUX_WAIT_ON );	// SA
				cbitopen( C57_Sx_to_PGND );
				lwait( 2 MS );

				break;
			
			case 1:
				FOR_EACH_SITE( site )
				{
					payload[site] = MUX_BOOTSTRAP_UV_B | SDO_EN | MUX_ON_SDO;	//mux out VregUV on SDO
				}
				serial_write( TM_R0, payload, TEST_WRITE );

				// Spike Analysis -  17 Feb 2026
				// SB negative referenced to CB 
				// Connect SB pin to GND before connecting HCMUX
				cbitclose( C57_Sx_to_PGND );
				lwait( 2 MS );
				hcmuxon( MPU_HCM1_GP, HCMxB_Relay, HCMUX_RESET_ON, HCMUX_WAIT_ON );	// CB
				hcmuxon( MPU_HCM3_GP, HCMxB_Relay, HCMUX_RESET_ON, HCMUX_WAIT_ON );	// SB
				cbitopen( C57_Sx_to_PGND );
				lwait( 2 MS );
				break;
			
			case 2:
				FOR_EACH_SITE( site )
				{
					payload[site] = MUX_BOOTSTRAP_UV_C | SDO_EN | MUX_ON_SDO;	//mux out VregUV on SDO
				}
				serial_write( TM_R0, payload, TEST_WRITE );

				// Spike Analysis -  17 Feb 2026
				// SC negative referenced to CC 
				// Connect SC pin to GND before connecting HCMUX
				cbitclose( C57_Sx_to_PGND );
				lwait( 2 MS );
				hcmuxon( MPU_HCM1_GP, HCMxC_Relay, HCMUX_RESET_ON, HCMUX_WAIT_ON );	// CC
				hcmuxon( MPU_HCM3_GP, HCMxC_Relay, HCMUX_RESET_ON, HCMUX_WAIT_ON );	// SC
				cbitopen( C57_Sx_to_PGND );
				lwait( 2 MS );
				break;
		}

		/*for(int GHX_Logic = 0; GHX_Logic < 2; GHX_Logic++)
		{*/
			vSx = vbb;
			lwait(2 MS );
			sp100set	(SPU0_MTX_VBRG_UP1_CA_GP, SP_FV, vSx, SP_30V, SP_100MA);					//Sx
			sp100set	(SPU2_MTX_VREG_UP3_CC_GP, SP_FVAWG, BOOT_UV_AWG_Data[0], SP_30V, SP_100MA );	//Cx
			sp100awgselect( SPU2_MTX_VREG_UP3_CC_GP, BOOT_UV_AWG ); //apply 11V awg on top of Sx
			//apu12set(APU15_VREG_CP1_GP, APU12_FV, vreg, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
			lwait(2 MS );
			//if(GHX_Logic==0)	// GHx OFF
			//{
			//	///////////////////////////////////////////
			//	//	                         H H H
			//	//	                         A B C  R
			//	//	                       E |L|L|L S
			//	//                         N |A|B|C T
			//	dpinforce("ParallelPins", "0 ------ 1", DIG_HI, DIG_LO, MS_ALL );
			//}
			//else
			//{	
				switch (phase)
				{
					case 0:	
						///////////////////////////////////////////
						//	                         H H H
						//	                         A B C  R
						//	                       E |L|L|L S
						//                         N |A|B|C T
						dpinforce("ParallelPins", "1 1----- 1", DIG_HI, DIG_LO, MS_ALL );
						break;
					case 1:	
						///////////////////////////////////////////
						//	                         H H H
						//	                         A B C  R
						//	                       E |L|L|L S
						//                         N |A|B|C T
						dpinforce("ParallelPins", "1 --1--- 1", DIG_HI, DIG_LO, MS_ALL );
						break;
					case 2:
						///////////////////////////////////////////
						//	                         H H H
						//	                         A B C  R
						//	                       E |L|L|L S
						//                         N |A|B|C T
						dpinforce("ParallelPins", "1 ----1- 1", DIG_HI, DIG_LO, MS_ALL );
						break;	
				}//	end switch(phase)
			//}	// end else, GHX_Logic==1


			Read_Serial( DIAG_0 );
			Read_Serial( DIAG_1 );
			Read_Serial( DIAG_2 );
			Read_Serial( STATUS );
			mask_all_faults();
			FOR_EACH_SITE( site )
			{
				payload[site] = 0x370;	//Mask all Faults					
			}
			serial_write( MASK_2, payload, CUSTOMER_WRITE );

			mcuconnect	(MCU_CH0, "GROUP%d, GROUP%d", SPU2_MTX_VREG_UP3_CC_GP, QMS0_GP);
			lwait(1 MS );

			if( phase == 0 )
				namearray( BOOT_UV_AWG, NAMEARRAY_SP100AWG, SPU2_MTX_VREG_UP3_CC_GP, 1 );	

			mcurun			( BOOT_UV_SEQ ,MCU_NODIGITAL,1);

			////////////////////////////////////////////////////////////
			//	Transfer the results
			////////////////////////////////////////////////////////////
			namearray		( CXUV_SDO_MV, NAMEARRAY_QMS_DSP, QMS0_GP, 1 );

			////////////////////////////////////////////////////////////
			//	Plot the results in RAIDE
			////////////////////////////////////////////////////////////

			if (which_plots[UV_PLOTS])
			{
				//sprintf				( buff, "Boot %c UV GH%c=%d",*ph[phase],*ph[phase],GHX_Logic);
				sprintf				( buff, "Boot %c UV",*ph[phase],*ph[phase]);
				plotoverlaytitles	( buff, "Time");
				plotoverlay			( BOOT_UV_AWG, ADD_OVERLAY);
				dsp_dsptohost		( CXUV_SDO_MV, CXUV_SDO_MV,1, size);
				plotoverlay			( CXUV_SDO_MV,  SHOW_OVERLAY);
			}


			//if (GHX_Logic == 0)
			//{
				dspwhereat(CXUV_SDO_MV, size/2, size, 2.9);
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
				average(BOOT_UV_AWG, USE_ACCUM, USE_ACCUM);
				groupgetresults(rising, NUM_SITES);
				msLogResultAll(DSIndex++,rising,NUM_SITES);
				msScaleDataAll(100/vreg, rising, NUM_SITES);	// % of vreg
				msLogResultAll(DSIndex++, rising, NUM_SITES);
				if(fastBin()) return( msSiteStat( MS_ALL ) );
			/*}*/

			/*if (GHX_Logic == 1)
			{*/
				dspwhereat(CXUV_SDO_MV, 1, size/2, 0.5);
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
				average(BOOT_UV_AWG, USE_ACCUM, USE_ACCUM);
				groupgetresults(falling, NUM_SITES);
				//groupgetresults(falling2, NUM_SITES);	
				msLogResultAll(DSIndex++, falling, NUM_SITES);
				msScaleDataAll(100/vreg, falling, NUM_SITES);	// % of vreg
				msLogResultAll(DSIndex++, falling, NUM_SITES);
				if(fastBin()) return( msSiteStat( MS_ALL ) );

				

				
			/*}*/

			
			
			// Hysteresis calculation
			FOR_EACH_SITE(site)
			{
				msLogResult(site, DSIndex, ((rising[site].value - falling[site].value)*(vreg/100)*1E3));	// back to V then mV
				msLogResult(site, DSIndex+1, (rising[site].value - falling[site].value));	// % of VREG
				//max_load[site][phase] = falling2[site].value / (Tocp[site][phase]*1E-3);	//max static load before UVLO trips
				//msLogResult(site, DSIndex+2, max_load[site][phase]);
			}
			DSIndex+=3;
			SetSubTestNumber( SubTestNmbr[DSIndex] );
			///////////////////////////////////////////
			//	                         H H H
			//	                         A B C  R
			//	                       E |L|L|L S
			//                         N |A|B|C T
			dpinforce("ParallelPins", "0 ------ 1", DIG_HI, DIG_LO, MS_ALL );

			sp100set	(SPU0_MTX_VBRG_UP1_CA_GP, SP_OFF, vSx, SP_30V, SP_100MA);					//Sx
			sp100set	(SPU2_MTX_VREG_UP3_CC_GP, SP_OFF, BOOT_UV_AWG_Data[0], SP_30V, SP_100MA );	//Cx

			lwait(2 MS );

			hcmuxoff( MPU_HCM1_GP , HCMxA_Relay, HCMUX_WAIT_ON );
			lwait(100 );
			hcmuxoff( MPU_HCM1_GP , HCMxB_Relay, HCMUX_WAIT_ON );
			lwait(100 );
			hcmuxoff( MPU_HCM1_GP , HCMxC_Relay, HCMUX_WAIT_ON );
			lwait(100 );

			
			hcmuxoff( MPU_HCM3_GP , HCMxA_Relay, HCMUX_WAIT_ON );
			lwait(100 );
			hcmuxoff( MPU_HCM3_GP , HCMxB_Relay, HCMUX_WAIT_ON );
			lwait(100 );
			hcmuxoff( MPU_HCM3_GP , HCMxC_Relay, HCMUX_WAIT_ON );
			lwait(100 );

		//}	// End of for() for GHX logic levels

		mcuconnect	(MCU_CHLOFF, "GROUP%d, GROUP%d", SPU2_MTX_VREG_UP3_CC_GP, QMS0_GP);
	}	// End for(phase)

	vbb=12;
	vreg =12;
	apu12set(APU15_VREG_CP1_GP, APU12_FV, vreg, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

	/////////////////////////////////////////////////////////////////////////////////////////////
	// Boot OV
	/////////////////////////////////////////////////////////////////////////////////////////////
	sp100set	(SPU2_MTX_VREG_UP3_CC_GP, SP_FVAWG, BOOT_OV_AWG_Data[0], SP_30V, SP_100MA );	//Cx
	sp100awgselect( SPU2_MTX_VREG_UP3_CC_GP, BOOT_OV_AWG ); //apply 11V awg on top of Sx

	size = (sizeof(BOOT_OV_AWG_Data)/sizeof(double));
	
	///////////////////////////////////////////
	//	                         H H H
	//	                         A B C  R
	//	                       E |L|L|L S
	//                         N |A|B|C T
	dpinforce("ParallelPins", "- ------ 1", DIG_HI, DIG_LO, MS_ALL );
	
	for (phase = 0;	phase < 3;	phase++)
	{
		switch (phase)
		{
			case 0:
				FOR_EACH_SITE( site )
				{
					payload[site] = MUX_BOOTSTRAP_OV_A | SDO_EN | MUX_ON_SDO;	//mux out VregUV on SDO
				}
				serial_write( TM_R0, payload, TEST_WRITE );

				hcmuxon( MPU_HCM1_GP, HCMxA_Relay, HCMUX_RESET_ON, HCMUX_WAIT_ON );	// CA
				hcmuxon( MPU_HCM3_GP, HCMxA_Relay, HCMUX_RESET_ON, HCMUX_WAIT_ON );	// SA
				break;
			
			case 1:
				FOR_EACH_SITE( site )
				{
					payload[site] = MUX_BOOTSTRAP_OV_B | SDO_EN | MUX_ON_SDO;	//mux out VregUV on SDO
				}
				serial_write( TM_R0, payload, TEST_WRITE );

				hcmuxon( MPU_HCM1_GP, HCMxB_Relay, HCMUX_RESET_ON, HCMUX_WAIT_ON );	// CB
				hcmuxon( MPU_HCM3_GP, HCMxB_Relay, HCMUX_RESET_ON, HCMUX_WAIT_ON );	// SB
				break;
			
			case 2:
				FOR_EACH_SITE( site )
				{
					payload[site] = MUX_BOOTSTRAP_OV_C | SDO_EN | MUX_ON_SDO;	//mux out VregUV on SDO
				}
				serial_write( TM_R0, payload, TEST_WRITE );

				hcmuxon( MPU_HCM1_GP, HCMxC_Relay, HCMUX_RESET_ON, HCMUX_WAIT_ON );	// CC
				hcmuxon( MPU_HCM3_GP, HCMxC_Relay, HCMUX_RESET_ON, HCMUX_WAIT_ON );	// SC
				break;
		}

		mcuconnect	(MCU_CH0, "GROUP%d, GROUP%d", SPU2_MTX_VREG_UP3_CC_GP, QMS0_GP);
		lwait(100 );

		if( phase == 0 )
			namearray( BOOT_OV_AWG, NAMEARRAY_SP100AWG, SPU2_MTX_VREG_UP3_CC_GP, 1 );	

		mcurun( BOOT_OV_SEQ ,MCU_NODIGITAL,1);

		////////////////////////////////////////////////////////////
		//	Transfer the results
		////////////////////////////////////////////////////////////
		namearray( CXOV_SDO_MV, NAMEARRAY_QMS_DSP, QMS0_GP, 1 );

		////////////////////////////////////////////////////////////
		//	Plot the results in RAIDE
		////////////////////////////////////////////////////////////

		if (which_plots[UV_PLOTS])
		{
			sprintf				( buff, "Boot %c OV",*ph[phase]);	
			plotoverlaytitles	( buff, "Time");
			plotoverlay			( BOOT_OV_AWG, ADD_OVERLAY);
			dsp_dsptohost		( CXOV_SDO_MV, CXOV_SDO_MV,1, size);
			plotoverlay			( CXOV_SDO_MV,  SHOW_OVERLAY);
		}

		dspwhereat(CXOV_SDO_MV, size/2, size - 1, 0.5);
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
		average(BOOT_OV_AWG, USE_ACCUM, USE_ACCUM);
		groupgetresults(falling, NUM_SITES);
		msLogResultAll(DSIndex++, falling, NUM_SITES);
		if(fastBin()) return( msSiteStat( MS_ALL ) );

		DSIndex+=2;
		SetSubTestNumber(SubTestNmbr[DSIndex]);
		
		mcuconnect	(MCU_CHLOFF, "GROUP%d, GROUP%d", SPU2_MTX_VREG_UP3_CC_GP, QMS0_GP);
	}	// End for(phase)

	sp100set	(SPU2_MTX_VREG_UP3_CC_GP,	SP_OFF, 0.0, SP_10V, SP_20MA);
	sp100set	(SPU0_MTX_VBRG_UP1_CA_GP,	SP_OFF, 0.0, SP_10V, SP_20MA);

	hcmuxoff( MPU_HCM1_GP , HCMxC_Relay, HCMUX_WAIT_ON );
	lwait(100 );
	hcmuxoff( MPU_HCM3_GP , HCMxC_Relay, HCMUX_WAIT_ON );
	lwait(100 );

	cbitclose( C31_AMP_INPUTS_to_GND_DIV_or_APU );
	lwait(3 MS);

	////////////////////////////////////////////////////////////////////////////////////////////////////////
	// VBB UVLO
	////////////////////////////////////////////////////////////////////////////////////////////////////////
	size = (sizeof(VBB_UV_AWG_Data)/sizeof(double));

	sp100setcapload( SPU3_UP4_VBB_S1_GP, SP_FVAWG, VBB_UV_AWG_Data[0]+2, SP_100V, SP_500MA, 2 );	//this is needed to prevent the part from hitting UVLO before pattern
	sp100setcapload( SPU3_UP4_VBB_S1_GP, SP_FVAWG, VBB_UV_AWG_Data[0], SP_100V, SP_500MA, 2 );
	sp100awgselect( SPU3_UP4_VBB_S1_GP, VBB_UV_AWG );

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
	
	FOR_EACH_SITE( site )
	{
		payload[site] = MUX_VBB_UV | SDO_EN | MUX_ON_SDO;	//mux out VregUV on SDO
	}
	serial_write( TM_R0, payload, TEST_WRITE );

	mcuconnect	(MCU_CH0, "GROUP%d, GROUP%d", SPU3_UP4_VBB_S1_GP, QMS0_GP);

	lwait( 100);

	namearray		( VBB_UV_AWG, NAMEARRAY_SP100AWG, SPU3_UP4_VBB_S1_GP, 1 );
	mcurun			( VBB_UV_SEQ ,MCU_NODIGITAL,1);                   //

	////////////////////////////////////////////////////////////
	//	Transfer the results
	////////////////////////////////////////////////////////////
	namearray( VBBUVLO_RES, NAMEARRAY_QMS_DSP, QMS0_GP, 1 );

	////////////////////////////////////////////////////////////
	//	Plot the results in RAIDE
	////////////////////////////////////////////////////////////
	if (which_plots[UV_PLOTS])
	{
		sprintf				( buff, "VBB Under Voltage Thresh / Hys");	
		plotoverlaytitles	( buff, "Time");
		dsp_dsptohost		( VBBUVLO_RES, VBBUVLO_RES,1, size);
		plotoverlay			( VBB_UV_AWG, ADD_OVERLAY);
		plotoverlay( VBBUVLO_RES,  SHOW_OVERLAY );
	}
	mcuconnect	(MCU_CHLOFF, "GROUP%d, GROUP%d", SPU3_UP4_VBB_S1_GP, QMS0_GP);

	/////////////////////////////////////////////
	//	Find & datalog falling threshold
	/////////////////////////////////////////////
	dspwhereat(VBBUVLO_RES, 1, size/2, 0.5);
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
	average(VBB_UV_AWG, USE_ACCUM, USE_ACCUM);
	groupgetresults(falling, NUM_SITES);
	msLogResultAll(DSIndex++, falling, NUM_SITES);// Vreg falling threshold voltage out DIAG 
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	/////////////////////////////////////////////
	//	Find & datalog rising threshold
	/////////////////////////////////////////////
	dspwhereat(VBBUVLO_RES, size/2,size-1, 2.9);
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
	average(VBB_UV_AWG, USE_ACCUM, USE_ACCUM);
	groupgetresults(rising, NUM_SITES);
	msLogResultAll(DSIndex++, rising, NUM_SITES);// Vreg rising threshold voltage out of DIAG
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	FOR_EACH_SITE(site)
	{
		msLogResult(site, DSIndex, (rising[site].value - falling[site].value)*1E3);// hyst
	}
	DSIndex++;
	SetSubTestNumber( SubTestNmbr[DSIndex] );
	if(fastBin()) return( msSiteStat( MS_ALL ) );
	
	////////////////////////////////////////////////////////////////////////////////////////////////////////
	// VBB OVLO
	////////////////////////////////////////////////////////////////////////////////////////////////////////
	size = (sizeof(VBB_OV_AWG_Data)/sizeof(double));

	sp100setcapload( SPU3_UP4_VBB_S1_GP, SP_FVAWG, VBB_OV_AWG_Data[0], SP_100V, SP_100MA, 5 );
	sp100awgselect( SPU3_UP4_VBB_S1_GP, VBB_OV_AWG );

	FOR_EACH_SITE( site )
	{
		payload[site] = MUX_VBB_OV | SDO_EN | MUX_ON_SDO;	//mux out VregUV on SDO
	}
	serial_write( TM_R0, payload, TEST_WRITE );

	mcuconnect	(MCU_CH0, "GROUP%d, GROUP%d", SPU3_UP4_VBB_S1_GP, QMS0_GP);

	lwait( 100);

	namearray		( VBB_OV_AWG, NAMEARRAY_SP100AWG, SPU3_UP4_VBB_S1_GP, 1 );
	mcurun			( VBB_OV_SEQ ,MCU_NODIGITAL,1);                   //

	////////////////////////////////////////////////////////////
	//	Transfer the results
	////////////////////////////////////////////////////////////
	namearray( VBBOVLO_RES, NAMEARRAY_QMS_DSP, QMS0_GP, 1 );

	////////////////////////////////////////////////////////////
	//	Plot the results in RAIDE
	////////////////////////////////////////////////////////////
	if (which_plots[UV_PLOTS])
	{
		sprintf				( buff, "VBB Under Voltage Thresh / Hys");	
		plotoverlaytitles	( buff, "Time");
		dsp_dsptohost		( VBBOVLO_RES, VBBOVLO_RES,1, size);
		plotoverlay			( VBB_OV_AWG, ADD_OVERLAY);
		plotoverlay( VBBOVLO_RES,  SHOW_OVERLAY );
	}
	mcuconnect	(MCU_CHLOFF, "GROUP%d, GROUP%d", SPU3_UP4_VBB_S1_GP, QMS0_GP);

	/////////////////////////////////////////////
	//	Find & datalog rising threshold
	/////////////////////////////////////////////
	dspwhereat(VBBOVLO_RES, 1, size/2, 0.5);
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
	average(VBB_OV_AWG, USE_ACCUM, USE_ACCUM);
	groupgetresults(rising, NUM_SITES);
	msLogResultAll(DSIndex++, rising, NUM_SITES);// Vreg rising threshold voltage out of DIAG
	if(fastBin()) return( msSiteStat( MS_ALL ) );
	
	/////////////////////////////////////////////
	//	Find & datalog falling threshold
	/////////////////////////////////////////////
	dspwhereat(VBBOVLO_RES,  size/2,size-1, 2.9);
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
	average(VBB_OV_AWG, USE_ACCUM, USE_ACCUM);
	groupgetresults(falling, NUM_SITES);
	msLogResultAll(DSIndex++, falling, NUM_SITES);// Vreg falling threshold voltage out DIAG 
	if(fastBin()) return( msSiteStat( MS_ALL ) );
	
	FOR_EACH_SITE(site)
	{
		msLogResult(site, DSIndex, rising[site].value - falling[site].value);// hyst
	}
	DSIndex++;
	SetSubTestNumber( SubTestNmbr[DSIndex] );
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	sp100setcapload( SPU3_UP4_VBB_S1_GP, SP_FVAWG, 0.0, SP_100V, SP_100MA, 2 );

	////////////////////////////////////////////////////////////////////////////////////////////////////////
	// VBB POR
	////////////////////////////////////////////////////////////////////////////////////////////////////////

	size = (sizeof(VBB_POR_AWG_Data)/sizeof(double));

	sp100setcapload( SPU3_UP4_VBB_S1_GP, SP_FVAWG, 4.5, SP_100V, SP_500MA, 10 );

	lwait(3 MS );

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

	lwait(3 MS );

	FOR_EACH_SITE( site )
	{
		payload[site] = 0x0000; //tm_gvs3
	}
	serial_write( TM_R30, payload, TEST_WRITE );

	lwait(3 MS );

	FOR_EACH_SITE( site )
	{
		payload[site] = tm_power_uv_1;
	}
	serial_write( TM_R26, payload, TEST_WRITE );

	lwait(3 MS );

	dpinforce( "DP5_EN", "1", DIG_HI, DIG_LO, MS_ALL ); //assert Scan Reset via Enable Pin
	lwait(100 );
	dpinforce( "DP5_EN", "0", DIG_HI, DIG_LO, MS_ALL ); 
	lwait(3 MS);

	sp100setcapload( SPU3_UP4_VBB_S1_GP, SP_FVAWG, VBB_POR_AWG_Data[0], SP_100V, SP_500MA, 5 );
	sp100awgselect( SPU3_UP4_VBB_S1_GP, VBB_POR_AWG );
	sp100adcmode( SPU3_UP4_VBB_S1_GP, SP_MV_OFF, SP_MI_1X, 1 );
	dspmode( SPU3_UP4_VBB_S1_GP, DSP_SP100, SP100_ION );
	
	mcuconnect	(MCU_CH0, "GROUP%d, GROUP%d", SPU3_UP4_VBB_S1_GP, QMS0_GP);

	lwait( 1 MS);

	namearray		( VBB_POR_AWG, NAMEARRAY_SP100AWG, SPU3_UP4_VBB_S1_GP, 1 );
	mcurun			( VBB_POR_SEQ ,MCU_NODIGITAL,1);

	////////////////////////////////////////////////////////////
	//	Transfer the results
	////////////////////////////////////////////////////////////
	namearray( VBBUVLO_RES, NAMEARRAY_QMS_DSP, QMS0_GP, 1 );
	namearray( VBB_I_POR, NAMEARRAY_SP100_IADC_DSP, SPU3_UP4_VBB_S1_GP, 1 );

	////////////////////////////////////////////////////////////
	//	Plot the results in RAIDE
	////////////////////////////////////////////////////////////
	if (which_plots[UV_PLOTS])
	{
		sprintf				( buff, "VBB POR %s Thresh / Hys", por[i]);	
		plotoverlaytitles	( buff, "Time");
		dsp_dsptohost		( VBBUVLO_RES, VBBUVLO_RES,1, size);
		plotoverlay			( VBB_POR_AWG, ADD_OVERLAY);
		plotoverlay( VBBUVLO_RES,  SHOW_OVERLAY );

		dsp_dsptohost	(VBB_I_POR,VBB_I_POR,1,size);
		plotoverlay		( VBB_I_POR,SHOW_OVERLAY);
	}
	mcuconnect	(MCU_CHLOFF, "GROUP%d, GROUP%d", SPU3_UP4_VBB_S1_GP, QMS0_GP);	
	dspmode( SPU3_UP4_VBB_S1_GP, DSP_SP100, SP100_OFF );
	/////////////////////////////////////////////
	//	Find & datalog falling threshold
	/////////////////////////////////////////////
	dspwhereat(VBBUVLO_RES, 1, size, 0.2);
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
	average(VBB_POR_AWG, USE_ACCUM, USE_ACCUM);

	groupgetresults(falling, NUM_SITES);
	msLogResultAll(DSIndex++, falling, NUM_SITES);// Vreg falling threshold voltage out DIAG 
	FOR_EACH_SITE( site )
	{
		Log_POR[site] = falling[site].value;
	}

	/////////////////////////////////////////////
	//	Find & datalog rising threshold
	/////////////////////////////////////////////
	if ( temperature == HOT )
		dspwhereat(VBB_I_POR, size/2, size, 7.5);
	else
		dspwhereat(VBB_I_POR, size/2, size, 7);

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
	average(VBB_POR_AWG, USE_ACCUM, USE_ACCUM);

	groupgetresults(rising, NUM_SITES);
	msLogResultAll(DSIndex++, rising, NUM_SITES);

	// Hysteresis calculation
	FOR_EACH_SITE(site)
	{
		msLogResult(site, DSIndex, ((rising[site].value - falling[site].value)*1E3));
	}
	DSIndex++;

	if(fastBin()) return( msSiteStat( MS_ALL ) );


	apu12set( APU9_DIAG_CS1P_GP , APU_FV, 0, APU_10V, APU_1MA, PIN_TO_VI );
	apu12set( APU17_STR_CS1M_GP , APU_FV, 0, APU_10V, APU_1MA, PIN_TO_VI );	
	//dpinforce("DP15_CSAMP_SDO2", "0", 2.5, 0.0, MS_ALL );	//with 4x buffer, this brings CS1x to 10V for TMd
	sp100setcapload( SPU3_UP4_VBB_S1_GP, SP_FVAWG, 0.0, SP_100V, SP_100MA, 2 );

	DSIndex+=3;
	SetSubTestNumber(SubTestNmbr[DSIndex]);

	////////////////////////////////////////////////////////////////////////////////////////////////////////
	// VDD UV
	////////////////////////////////////////////////////////////////////////////////////////////////////////
	apu12set( APU15_VREG_CP1_GP, APU12_FV, 5.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	lwait(2 MS);
	apu12set( APU15_VREG_CP1_GP, APU12_FV, 0.5, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	lwait(2 MS);	
	apu12set(APU15_VREG_CP1_GP, APU12_OFF, vreg, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	///////////////////////////////////////////
	//	                         H H H
	//	                         A B C  R
	//	                       E |L|L|L S
	//                         N |A|B|C T
	dpinforce("ParallelPins", "- ------ 0", DIG_HI, DIG_LO, MS_ALL );

	cbitclose(	C51_QMS_MUX, 
				C44_DPIN_to_GHx_GLx_CSAMP_or_SAL_SBL_SCL,
				C34_SDO_to_QMS_DPIN_or_DPIN_via_BUFFER );
	cbitopen(	C1_APU_to_STR_SDI_SCK_or_CS1M_CS2M_CP2,
				C4_APU_to_SDO_or_CS3P );
	gprclosek(	GPK17_DPU13_SAL_COMP );
	lwait(3 MS );
	sp100setcapload( SPU3_UP4_VBB_S1_GP, SP_FV, 12, SP_30V, SP_100MA, 2 );
	//apu12set(APU15_VREG_CP1_GP, APU12_FV, vreg, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

	lwait(1 MS );

	///////////////////////////////////////////
	//	                         H H H
	//	                         A B C  R
	//	                       E |L|L|L S
	//                         N |A|B|C T
	dpinforce("ParallelPins", "- ------ 1", DIG_HI, DIG_LO, MS_ALL );
	dpinforce("DP13_GHX", "1", 1.98, DIG_LO, MS_ALL );

	lwait(2 MS);
	
	//Testmode Access
	cbitopen( C1_APU_to_STR_SDI_SCK_or_CS1M_CS2M_CP2 );
	lwait(3 MS);

	apu12set( APU20_SDI_CS2M_GP , APU12_FV, V_TM, APU_10V, APU12_100MA, PIN_TO_VI );
	lwait(2 MS);

	apu12set( APU20_SDI_CS2M_GP , APU12_FV, 0, APU_10V, APU_10MA, PIN_TO_VI );
	lwait(2 MS); 

	apu12set( APU20_SDI_CS2M_GP , APU12_OFF, 0, APU_10V, APU_10MA, PIN_TO_VI );
	lwait(2 MS); 

	//cbitclose( C1_APU_to_STR_SDI_SCK_or_CS1M_CS2M_CP2 );
	lwait(3 MS);

	Test_Mode_Key();	// unlock the test mode registers
	lwait(2 MS);

	FOR_EACH_SITE( site )
	{
		payload[site] = 0x0000; //tm_gvs3
	}
	serial_write( TM_R30, payload, TEST_WRITE );

	lwait(3 MS );

	FOR_EACH_SITE( site )
	{
		payload[site] = tm_power_uv_0 | tm_power_uv_1;
	}
	serial_write( TM_R26, payload, TEST_WRITE );

	lwait(3 MS );

	FOR_EACH_SITE( site )
	{
		payload[site] = en_ATB;	//ATB Enable		
	}
	serial_write( TM_R27, payload, TEST_WRITE );

	lwait(3 MS );

	apu12set( APU16_SAL_CS2P_GP , APU12_FVAWG, 1.2, APU12_10V, APU12_200MA, APU12_PIN_TO_VI );

	lwait(3 MS);

	FOR_EACH_SITE( site )
	{
		payload[site] = tm_VIOUV;	
	}
	serial_write( TM_R28, payload, TEST_WRITE );

	lwait(3 MS );

	FOR_EACH_SITE(site)
	{
		mcumode( MCU_CH0, MCU_CLK, int(MASTER_CLOCK_FREQ_50MHZ / 10000), MCU_CLKA, MCU_TRIGNORMAL, 0.0 );
		mcuconnect( MCU_CH0,"APU12_%d, APU12_%d, APU12_%d", APU_list[site], APU_STR_list[site], APU_SDO_list[site]  );
	}

	apu12set(APU17_STR_CS1M_GP, APU12_FI, 0.0, APU12_10V, APU12_100UA, APU12_PIN_TO_VI );
	apu12adcmode( APU17_STR_CS1M_GP, APU12_MV, 1 );

	apu12set(APU21_SDO_CS3P_GP, APU12_FI, 0.0, APU12_10V, APU12_100UA, APU12_PIN_TO_VI );
	apu12adcmode( APU21_SDO_CS3P_GP, APU12_MV, 1 );


	size = (sizeof(VDDUV_3V_Data)/sizeof(double));
	apu12set( APU16_SAL_CS2P_GP , APU12_FVAWG, VDDUV_3V_Data[0], APU12_10V, APU12_200MA, APU12_PIN_TO_VI );
	apu12awgselect	(APU16_SAL_CS2P_GP, VDDUV_3V );
	namearray( VDDUV_3V, NAMEARRAY_APU12AWG, APU16_SAL_CS2P_GP, 1 );

	mcurun( VDDUV_3V_Seq, MCU_NODIGITAL,1);  

	blockread( APU21_SDO_CS3P_GP, (sizeof(VDDUV_3V_Data)/sizeof(double)) );
	namearray	( "VDDUV_SDO", NAMEARRAY_APU12ADC, APU21_SDO_CS3P_GP, 1 );		

	blockread( APU17_STR_CS1M_GP, (sizeof(VDDUV_3V_Data)/sizeof(double)) );
	namearray ( "VDDUV_STR", NAMEARRAY_APU12ADC, APU17_STR_CS1M_GP, 1 );

		
	////plotoverlaytitles(  "VDDUV Threhold", "Time" );

	////plotoverlay( "VDDUV_SDO", ADD_OVERLAY );
	////plotoverlay( "VDDUV_STR", SHOW_OVERLAY );
	
	whereat		("VDDUV_SDO", 1, size/2, 1.5);			//Coach 06/04/18 Improve Resetn_Sleep_Threshold_Rise		
	groupgetresults	(VDDUV_Fall, NUM_SITES);

	//////////////////// Fall_Thrsh //////////////
	FOR_EACH_SITE(site)
	{	
		if(VDDUV_Fall[site].value < 2 || VDDUV_Fall[site].value > (size/2))
			VDDUV_Fall[site].value = 2;

		accum[site].start = (int)VDDUV_Fall[site].value-1;
		accum[site].stop  = accum[site].start;
	}

	groupsetaccumulator(accum, NUM_SITES);
	average("VDDUV_STR",USE_ACCUM, USE_ACCUM);
	groupgetresults(VDDUV_Fall, NUM_SITES);

	if( cas == A891991_5_JP || cas == A891991_5_EV )
	{
		DSIndex+=3;
		SetSubTestNumber(SubTestNmbr[DSIndex]);
	}

	msLogResultAll(DSIndex++, VDDUV_Fall );

	//////////////////// Rise_Thrsh //////////////
	whereat		("VDDUV_SDO", size, size/2, 1.5);			//Coach 06/04/18 Improve Resetn_Sleep_Threshold_Rise
	groupgetresults	(VDDUV_Rise, NUM_SITES);

	FOR_EACH_SITE(site)
	{	
		if(VDDUV_Rise[site].value < size/2 || VDDUV_Rise[site].value > (size))
			VDDUV_Rise[site].value = 2;

		accum[site].start = (int)VDDUV_Rise[site].value-1;
		accum[site].stop  = accum[site].start;
	}

	groupsetaccumulator(accum, NUM_SITES);
	average("VDDUV_STR",USE_ACCUM, USE_ACCUM);
	groupgetresults(VDDUV_Rise, NUM_SITES);
	msLogResultAll(DSIndex++, VDDUV_Rise );
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	FOR_EACH_SITE( site )
	{
		//msLogResult(site, DSIndex, rising[site].value);
		//msLogResult(site, DSIndex, (rising[site].value - falling[site].value)*1E3);// hyst
		msLogResult(site, DSIndex, (VDDUV_Rise[site].value - VDDUV_Fall[site].value)*1E3);// hyst	//Coach 05/21/18 fix VDD_Hys for 5V
	}

	DSIndex++;
	SetSubTestNumber(SubTestNmbr[DSIndex]);
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	apu12set( APU16_SAL_CS2P_GP , APU12_OFF, 1.2, APU12_10V, APU12_200MA, APU12_PIN_TO_VI );
	apu12set(APU17_STR_CS1M_GP, APU12_OFF, 0.0, APU12_10V, APU12_100UA, APU12_PIN_TO_VI );
	apu12set(APU21_SDO_CS3P_GP, APU12_OFF, 0.0, APU12_10V, APU12_100UA, APU12_PIN_TO_VI );




	//for( count = 0; count<2; count++)
	//{
	//	if( cas == A891991_3 )
	//	{
	//		if( count == 0 )
	//		{
	//			if( temperature == COLD )
	//			{
	//				size = (sizeof(VDDUV_3V_Data)/sizeof(double));
	//				sp100set( SPU3_UP4_VBB_S1_GP, SP_FVAWG, VDD3F_UV_COLD_Data[0], SP_10V, SP_200MA );	//this is needed to prevent the part from hitting UVLO before pattern
	//				apu12set( APU16_SAL_CS2P_GP , APU12_FVAWG, VDDUV_3V_Data[0], APU12_10V, APU12_200MA, APU12_PIN_TO_VI );
	//				sp100awgselect( SPU3_UP4_VBB_S1_GP, VDD3F_UV_COLD );
	//			}
	//			else if ( temperature == HOT )
	//			{
	//				size = (sizeof(VDD3F_UV_HOT_Data)/sizeof(double));
	//				sp100set( SPU3_UP4_VBB_S1_GP, SP_FVAWG, VDD3F_UV_HOT_Data[0], SP_10V, SP_200MA );	//this is needed to prevent the part from hitting UVLO before pattern
	//				sp100awgselect( SPU3_UP4_VBB_S1_GP, VDD3F_UV_HOT );
	//				namearray(VDD3F_UV_HOT, NAMEARRAY_SP100_AWG, SPU3_UP4_VBB_S1_GP, 1 );		//Coach for debugging VDD UV
	//			}
	//			else
	//			{
	//				size = (sizeof(VDD3F_UV_Data)/sizeof(double));
	//				sp100set( SPU3_UP4_VBB_S1_GP, SP_FVAWG, VDD3F_UV_Data[0], SP_10V, SP_200MA );	//this is needed to prevent the part from hitting UVLO before pattern
	//				sp100awgselect( SPU3_UP4_VBB_S1_GP, VDD3F_UV );
	//			}
	//		}
	//		else
	//		{
	//			if( temperature == COLD )
	//			{
	//				size = (sizeof(VDD3R_UV_COLD_Data)/sizeof(double));
	//				sp100set( SPU3_UP4_VBB_S1_GP, SP_FVAWG, VDD3R_UV_COLD_Data[0], SP_10V, SP_200MA );	//this is needed to prevent the part from hitting UVLO before pattern
	//				sp100awgselect( SPU3_UP4_VBB_S1_GP, VDD3R_UV_COLD );
	//			}
	//			else if ( temperature == HOT )
	//			{
	//				size = (sizeof(VDD3R_UV_HOT_Data)/sizeof(double));
	//				sp100set( SPU3_UP4_VBB_S1_GP, SP_FVAWG, VDD3R_UV_HOT_Data[0], SP_10V, SP_200MA );	//this is needed to prevent the part from hitting UVLO before pattern
	//				sp100awgselect( SPU3_UP4_VBB_S1_GP, VDD3R_UV_HOT );
	//			}
	//			else
	//			{
	//				size = (sizeof(VDD3R_UV_Data)/sizeof(double));
	//				sp100set( SPU3_UP4_VBB_S1_GP, SP_FVAWG, VDD3R_UV_Data[0], SP_10V, SP_200MA );	//this is needed to prevent the part from hitting UVLO before pattern
	//				sp100awgselect( SPU3_UP4_VBB_S1_GP, VDD3R_UV );
	//			}
	//		}
	//	}
	//	else
	//	{
	//		if( count == 0 )
	//		{
	//			size = (sizeof(VDD5F_UV_Data)/sizeof(double));
	//			sp100set( SPU3_UP4_VBB_S1_GP, SP_FVAWG, VDD5F_UV_Data[0], SP_10V, SP_200MA );	//this is needed to prevent the part from hitting UVLO before pattern
	//			sp100awgselect( SPU3_UP4_VBB_S1_GP, VDD5F_UV );
	//			DSIndex+=3;
	//			SetSubTestNumber(SubTestNmbr[DSIndex]);
	//		}
	//		else
	//		{
	//			size = (sizeof(VDD5R_UV_Data)/sizeof(double));
	//			sp100set( SPU3_UP4_VBB_S1_GP, SP_FVAWG, VDD5R_UV_Data[0], SP_10V, SP_200MA );	//this is needed to prevent the part from hitting UVLO before pattern
	//			sp100awgselect( SPU3_UP4_VBB_S1_GP, VDD5R_UV );
	//		}
	//	}

	//	lwait(1 MS);

	//	if( count == 0 )
	//		mcurun( MCU_NOANALOG, "VDD_UV_F",1);      
	//	else
	//		mcurun( MCU_NOANALOG, "VDD_UV_R",1);      
 //          

	//	////////////////////////////////////////////////////////////
	//	//	Transfer the results
	//	////////////////////////////////////////////////////////////
	//	namearray( VDDUV_RES, NAMEARRAY_QMS_DSP, QMS0_GP, 1 );

	//	FOR_EACH_SITE( site )
	//	{
	//		dpingetfaildata( DP4_SDO, FailData, 1, site );

	//		failstep[site] = size - FailData[0].loop_count;
	//	
	//	}

	//	/////////////////////////////////////////////
	//	//	Find & datalog falling threshold
	//	/////////////////////////////////////////////
	//	FOR_EACH_SITE(site)
	//	{
	//		if( failstep[site] > 0 && failstep[site] < size )
	//		{
	//			if(count == 0 )
	//			{
	//				accum[site].start = failstep[site]-1;
	//				accum[site].stop = failstep[site];
	//			}
	//			else
	//			{
	//				accum[site].start = failstep[site];
	//				accum[site].stop = failstep[site]+1;
	//			}
	//		}
	//		else
	//		{
	//			accum[site].start = 1;
	//			accum[site].stop = 1;
	//		}
	//	}
	//	groupsetaccumulator(accum, NUM_SITES);
	//	dspaverage(VDDUV_RES, USE_ACCUM, USE_ACCUM);
	//	
	//	if( count == 0 )
	//	{
	//		groupgetresults(falling, NUM_SITES);
	//		FOR_EACH_SITE(site)
	//		{
	//			if( accum[site].start == 1 )
	//				falling[site].value = 0;
	//		}
	//		//msScaleDataAll( 4, falling, NUM_SITES );
	//		msLogResultAll(DSIndex++, falling, NUM_SITES);
	//		if(fastBin()) return( msSiteStat( MS_ALL ) );
	//	}
	//	else
	//	{
	//		groupgetresults(rising, NUM_SITES);
	//		//msScaleDataAll( 4, rising, NUM_SITES );
	//		FOR_EACH_SITE(site)
	//		{
	//			if( accum[site].start == 1 )
	//				rising[site].value = 0;
	//		}

	//		if( cas == A891991_3 )
	//		{
	//			if( temperature == COLD )
	//				namearray(VDD3R_UV_COLD, NAMEARRAY_SP100_AWG, SPU3_UP4_VBB_S1_GP, 1 );
	//			else if( temperature == HOT )
	//				namearray(VDD3R_UV_HOT, NAMEARRAY_SP100_AWG, SPU3_UP4_VBB_S1_GP, 1 );
	//			else
	//				namearray(VDD3R_UV, NAMEARRAY_SP100_AWG, SPU3_UP4_VBB_S1_GP, 1 ); 

	//			FOR_EACH_SITE(site)
	//			{
	//				accum[site].value1 = Log_POR[site];
	//			}
	//			groupsetaccumulator(accum, NUM_SITES);
	//			
	//			if( temperature == COLD )
	//				whereat( VDD3R_UV_COLD, 1, size, USE_ACCUM );
	//			else if( temperature == HOT )
	//				whereat( VDD3R_UV_HOT, 1, size, USE_ACCUM );
	//			else
	//				whereat( VDD3R_UV, 1, size, USE_ACCUM ); 
	//			
	//			groupgetresults( index, NUM_SITES);

	//			FOR_EACH_SITE(site)
	//			{
	//				if( index[site].value > 0 && index[site].value < size )
	//				{
	//					accum[site].start = (int) index[site].value;
	//					accum[site].stop = (int) index[site].value;
	//				}
	//				else
	//				{
	//					if( temperature == COLD && Log_POR[site] < 3.40 )
	//					{
	//						accum[site].start = 1;
	//						accum[site].stop = 1;
	//					}
	//					else if( temperature == HOT && Log_POR[site] < 3.40)
	//					{
	//						accum[site].start = 1;
	//						accum[site].stop = 1;
	//					}	
	//					else if( temperature == ROOM && Log_POR[site] < 3.46)
	//					{
	//						accum[site].start = 1;
	//						accum[site].stop = 1;
	//					}	
	//					else
	//					{
	//						accum[site].start = size-1;	//Coach Orig no -1
	//						accum[site].stop = size-1; //Coach Orig no -1
	//					}

	//				}
	//			}
	//			groupsetaccumulator(accum, NUM_SITES);
	//			dspaverage(VDDUV_RES, USE_ACCUM, USE_ACCUM);
	//			groupgetresults( Log_POR_VBB, NUM_SITES );

	//			FOR_EACH_SITE( site )
	//			{
	//				if( rising[site].value > 2.85 )	//threshold worked
	//				{
	//					msLogResult(site, DSIndex, rising[site].value);
	//					msLogResult(site, DSIndex+1, (rising[site].value - falling[site].value)*1E3);// hyst
	//				}
	//				else if ( Log_POR_VBB[site].value < 2.85 ) //threshold isn't in spec or didn't work but POR is below
	//				{
	//					msLogResult(site, DSIndex, rising[site].value);
	//					msLogResult(site, DSIndex, (rising[site].value - falling[site].value)*1E3);// hyst
	//				}
	//				//else don't datalog, since POR will mask the UV

	//			}
	//			DSIndex+=2;
	//			if(fastBin()) return( msSiteStat( MS_ALL ) );
	//		}
	//		else
	//		{
	//			FOR_EACH_SITE( site )
	//			{
	//				msLogResult(site, DSIndex, rising[site].value);
	//				//msLogResult(site, DSIndex, (rising[site].value - falling[site].value)*1E3);// hyst
	//				msLogResult(site, DSIndex+1, (rising[site].value - falling[site].value)*1E3);// hyst	//Coach 05/21/18 fix VDD_Hys for 5V
	//			}
	//			DSIndex+=2;

	//			if(fastBin()) return( msSiteStat( MS_ALL ) );
	//		}
	//	}

	//	if( cas == A891991_3 && count == 0 )
	//	{
	//		if( temperature == ROOM )
	//		{
	//			sp100set( SPU3_UP4_VBB_S1_GP, SP_FVAWG, VDD3F_UV_Data[0], SP_10V, SP_200MA );
	//			lwait(7 MS );

	//			Test_Mode_Key();	// unlock the test mode registers

	//			//apu12set( APU9_DIAG_CS1P_GP , APU_FV, 0, APU_10V, APU_10MA, PIN_TO_VI );
	//			//apu12set( APU17_STR_CS1M_GP , APU_FV, 0, APU_10V, APU_10MA, PIN_TO_VI );	
	//			
	//			FOR_EACH_SITE( site )
	//			{
	//				payload[site] = 0x0000; //tm_gvs3
	//			}
	//			serial_write( TM_R30, payload, TEST_WRITE );

	//			FOR_EACH_SITE( site )
	//			{
	//				payload[site] = tm_power_uv_0 | tm_power_uv_1;
	//			}
	//			serial_write( TM_R26, payload, TEST_WRITE );

	//			FOR_EACH_SITE( site )
	//			{
	//				payload[site] = scan_mode;
	//			}
	//			serial_write( TM_R31, payload, TEST_WRITE );

	//			FOR_EACH_SITE( site )
	//			{
	//				sp100set( SPU_list[site], SP_FVAWG, (VDD3F_UV_Data[0] - falling[site].value)/2+falling[site].value, SP_10V, SP_200MA );	//halfway
	//				lwait(1 MS );
	//				sp100set( SPU_list[site], SP_FVAWG, (VDD3F_UV_Data[0] - falling[site].value)/4+falling[site].value, SP_10V, SP_200MA );	//3/4 there
	//				lwait(1 MS );
	//				sp100set( SPU_list[site], SP_FVAWG, (VDD3F_UV_Data[0] - falling[site].value)/8+falling[site].value, SP_10V, SP_200MA );	//7/8 there
	//				lwait(1 MS );
	//				sp100set( SPU_list[site], SP_FVAWG, falling[site].value-0.005, SP_10V, SP_200MA ); //just below
	//				lwait(1 MS );
	//				sp100set( SPU_list[site], SP_FVAWG, VDD3R_UV_Data[0], SP_10V, SP_200MA ); //start of rising
	//				lwait(1 MS );
	//			}
	//		}
	//		else if ( temperature == HOT )
	//		{
	//			sp100set( SPU3_UP4_VBB_S1_GP, SP_FVAWG, VDD3F_UV_HOT_Data[0], SP_10V, SP_200MA );
	//			lwait(7 MS );

	//			Test_Mode_Key();	// unlock the test mode registers

	//			//apu12set( APU9_DIAG_CS1P_GP , APU_FV, 0, APU_10V, APU_10MA, PIN_TO_VI );
	//			//apu12set( APU17_STR_CS1M_GP , APU_FV, 0, APU_10V, APU_10MA, PIN_TO_VI );	
	//			
	//			FOR_EACH_SITE( site )
	//			{
	//				payload[site] = 0x0000; //tm_gvs3
	//			}
	//			serial_write( TM_R30, payload, TEST_WRITE );

	//			FOR_EACH_SITE( site )
	//			{
	//				payload[site] = tm_power_uv_0 | tm_power_uv_1;
	//			}
	//			serial_write( TM_R26, payload, TEST_WRITE );

	//			FOR_EACH_SITE( site )
	//			{
	//				payload[site] = scan_mode;
	//			}
	//			serial_write( TM_R31, payload, TEST_WRITE );

	//			FOR_EACH_SITE( site )
	//			{
	//				sp100set( SPU_list[site], SP_FVAWG, (VDD3F_UV_HOT_Data[0] - falling[site].value)/2+falling[site].value, SP_10V, SP_200MA );	//halfway
	//				lwait(1 MS );
	//				sp100set( SPU_list[site], SP_FVAWG, (VDD3F_UV_HOT_Data[0] - falling[site].value)/4+falling[site].value, SP_10V, SP_200MA );	//3/4 there
	//				lwait(1 MS );
	//				sp100set( SPU_list[site], SP_FVAWG, (VDD3F_UV_HOT_Data[0] - falling[site].value)/8+falling[site].value, SP_10V, SP_200MA );	//7/8 there
	//				lwait(1 MS );
	//				sp100set( SPU_list[site], SP_FVAWG, falling[site].value-0.005, SP_10V, SP_200MA ); //just below
	//				lwait(1 MS );
	//				sp100set( SPU_list[site], SP_FVAWG, VDD3R_UV_HOT_Data[0], SP_10V, SP_200MA ); //start of rising
	//				lwait(1 MS );
	//			}
	//		}
	//		else
	//		{
	//			sp100set( SPU3_UP4_VBB_S1_GP, SP_FVAWG, VDD3F_UV_COLD_Data[0], SP_10V, SP_200MA );
	//			lwait(7 MS );

	//			Test_Mode_Key();	// unlock the test mode registers

	//			//apu12set( APU9_DIAG_CS1P_GP , APU_FV, 0, APU_10V, APU_10MA, PIN_TO_VI );
	//			//apu12set( APU17_STR_CS1M_GP , APU_FV, 0, APU_10V, APU_10MA, PIN_TO_VI );	
	//			
	//			FOR_EACH_SITE( site )
	//			{
	//				payload[site] = 0x0000; //tm_gvs3
	//			}
	//			serial_write( TM_R30, payload, TEST_WRITE );

	//			FOR_EACH_SITE( site )
	//			{
	//				payload[site] = tm_power_uv_0 | tm_power_uv_1;
	//			}
	//			serial_write( TM_R26, payload, TEST_WRITE );

	//			FOR_EACH_SITE( site )
	//			{
	//				payload[site] = scan_mode;
	//			}
	//			serial_write( TM_R31, payload, TEST_WRITE );

	//			FOR_EACH_SITE( site )
	//			{
	//				sp100set( SPU_list[site], SP_FVAWG, (VDD3F_UV_COLD_Data[0] - falling[site].value)/2+falling[site].value, SP_10V, SP_200MA );	//halfway
	//				lwait(1 MS );
	//				sp100set( SPU_list[site], SP_FVAWG, (VDD3F_UV_COLD_Data[0] - falling[site].value)/4+falling[site].value, SP_10V, SP_200MA );	//3/4 there
	//				lwait(1 MS );
	//				sp100set( SPU_list[site], SP_FVAWG, (VDD3F_UV_COLD_Data[0] - falling[site].value)/8+falling[site].value, SP_10V, SP_200MA );	//7/8 there
	//				lwait(1 MS );
	//				sp100set( SPU_list[site], SP_FVAWG, falling[site].value-0.005, SP_10V, SP_200MA );
	//				lwait(1 MS );
	//				sp100set( SPU_list[site], SP_FVAWG, VDD3R_UV_COLD_Data[0], SP_10V, SP_200MA );
	//				lwait(1 MS );
	//			}
	//		}


	//	}

	//}
	
	apu12set( APU9_DIAG_CS1P_GP , APU_FV, 0, APU_10V, APU_10MA, PIN_TO_VI );
	//apu12set( APU17_STR_CS1M_GP , APU_FV, 0, APU_10V, APU_10MA, PIN_TO_VI );	
	//dpinviset( DP14_SBL, DPIN_OFF, 0.0, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//500 Ohm resitive pulldown
	//dpinviset( DP15_SCL, DPIN_OFF, 0.0, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//500 Ohm resitive pulldown
	//dpinviset( DP4_SDO, DPIN_OFF, 0.0, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//500 Ohm resitive pulldown

	// ch0 100KHz for AWG Patterns
	mcumode( MCU_CH0, MCU_CLK, int(MASTER_CLOCK_FREQ_50MHZ / 100000), MCU_CLKA, MCU_TRIGNORMAL, 0.0 );
	// ch1 100KHz for HCM Patterns 1kHz
	mcumode( MCU_CH1, MCU_CLK, 50000, MCU_CLKB, MCU_TRIGNORMAL, 0.0 );
	// ch8 10MHz for CS transients
	mcumode( MCU_CH8, MCU_CLK, int(MASTER_CLOCK_FREQ_50MHZ / FREQ_10MHZ), MCU_CLKA, MCU_TRIGNORMAL, 0.0 );

	FOR_EACH_SITE( site )
		mcuconnect( MCU_CHLOFF,"SP100_%d QMS%d", SPU_list[site], QMS_list[site] );
	
	mcuconnect( MCU_CHLOFF,"GROUP%d GROUP%d", APU15_VREG_CP1_GP, APU19_SCK_CP2_GP );
	
	if( cas == A891991_5_JP || cas == A891991_5_EV )
	{
		DSIndex+=3;
		SetSubTestNumber(SubTestNmbr[DSIndex]);
	}

	/////////////////////////////////////////////////////////////////
	// Cleanup
	////////////////////////////////////////////////////////////////
	dpinforce("DP13_GHX", "-", 1.98, DIG_LO, MS_ALL );
	qmsset		( QMS0_GP, QMS_OFF, QMS_400KHZ );
	qmsadcmode	( QMS0_GP, QMS_ADC_OFF );
	sp100setcapload( SPU3_UP4_VBB_S1_GP, SP_FV, 0.0, SP_100V, SP_100MA, 2 );
	sp100set	(SPU0_MTX_VBRG_UP1_CA_GP, SP_OFF, vSx, SP_10V, SP_20MA);
	
	apu12set( APU15_VREG_CP1_GP, APU12_FV, 5.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	lwait(2 MS);
	apu12set( APU15_VREG_CP1_GP, APU12_FV, 0.5, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	lwait(2 MS);	
	apu12set(APU15_VREG_CP1_GP, APU12_OFF, vreg, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

	///////////////////////////////////////////
	//	                         H H H
	//	                         A B C  R
	//	                       E |L|L|L S
	//                         N |A|B|C T
	dpinforce("ParallelPins", "0 000000 0", DIG_HI, DIG_LO, MS_ALL );	// Wake

	lwait(2 MS );
	
	cbitopen(	C38_MPUHL_QMS_to_MTX, C44_DPIN_to_GHx_GLx_CSAMP_or_SAL_SBL_SCL,
				C34_SDO_to_QMS_DPIN_or_DPIN_via_BUFFER,
				C44_DPIN_to_GHx_GLx_CSAMP_or_SAL_SBL_SCL);
	lwait(3 MS);
	gpropenm(	GPM_HCM15_to_H_only_or_H_and_L_GP,
				GPM_MPU_to_GND_or_DIFF_GP );	//  HCM via MPU88A to MTX2,3 for SPU2
	gpropenk(	GPK_SPU2_to_GND_or_DIFF_GP,
				GPK17_DPU13_SAL_COMP );	// float SPU2
	lwait(3 MS);
	cbitclose (	C57_Sx_to_PGND,
				C51_QMS_MUX,
				C1_APU_to_STR_SDI_SCK_or_CS1M_CS2M_CP2,
				C4_APU_to_SDO_or_CS3P);
	lwait(3 MS);

	matoff(MTX_SPU0H_GP,MTX3_MPU88A_L_DIF_HCM_GP, FALSE );
	matoff(MTX_SPU2L_GP,MTX3_MPU88A_L_DIF_HCM_GP, FALSE );
	matoff(MTX_SPU2H_GP,MTX2_MPU88A_H_HCM_GP, FALSE );	//	HCM for Cx
	hcmuxoff( MPU_HCM1_GP, HCMUX_FS_ALL, HCMUX_WAIT_ON );	// CA
	hcmuxoff( MPU_HCM3_GP, HCMUX_FS_ALL, HCMUX_WAIT_ON );	// SA

	lwait(1 MS );

	cbitopen(	C31_AMP_INPUTS_to_GND_DIV_or_APU,
				C7_2p2UF_to_BLEEDER_or_VBB,		// 2.2 uf cap on VBB, VREG
				C11_2p2UF_to_BLEEDER_or_VREG );
	lwait(3 MS );

	sp100setcapload( SPU3_UP4_VBB_S1_GP, SP_FV, VBB_NOM, SP_100V, SP_100MA, 2 );
	
	apu12set( APU9_DIAG_CS1P_GP , APU_OFF, 0, APU_10V, APU_1MA, PIN_TO_VI );
	apu12set( APU17_STR_CS1M_GP , APU_OFF, 0, APU_10V, APU_1MA, PIN_TO_VI );	

	CPP_TT_LOGGING_v2(1, 0, _DSIndex, testName); //stop TestTime Logging
	delete[] testName; testName = NULL; // Good practice to prevent dangling pointers.

	return( msSiteStat( MS_ALL ) );
} // END_ETS_PRGFLOW_FUNC


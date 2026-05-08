#include	"includes.h"


// Test Function: OpenLoad
ETS_PRGFLOW_FUNC OpenLoad( int DSIndex, LPCTSTR TestLabel )
{
	int _DSIndex = DSIndex;
	char* testName = ConvertTestLabeltoChar(TestLabel);
    //////////////////////////////////////
    // Update test numbering information
    SetTestNumber( TestNmbr[DSIndex] );
    SetSubTestNumber( SubTestNmbr[DSIndex] );
   
	if (0)        //GetUserSwitch(GP5) )
	{
		lwait(1000 MS);
	}

	if( location == PROBETEST  && probe_pass == POSTBAKE )
		return( msSiteStat( MS_ALL ) );

	if( location == PACKAGETEST && temperature == ROOM && limits == FT_LIMITS && !force_trim_pass )
		return		( msSiteStat( MS_ALL ) );

	CPP_TT_LOGGING_v2(1, 1, _DSIndex,testName); //start TestTime Logging

	if( stop_on_break )
		lwait(1 );

	RESULTS_STR	Sx_current[3][NUM_SITES], YO_Current[NUM_SITES], Rise_Thrsh[NUM_SITES], initial[NUM_SITES], tripped[NUM_SITES], SB_V[NUM_SITES];

	ACCUMULATOR_STR	accum[NUM_SITES],
					apu_force_val[NUM_SITES*3],
					apu_force_SB[NUM_SITES];

	double calc_thresh[NUM_SITES], RiseThresh_stored[NUM_SITES][2];

	int	ol_level, /*i,*/ site, output, awg_group, csamp, level, cap_group, valid[NUM_SITES];

	char awg_name[50];
	sp100setcapload(SPU3_UP4_VBB_S1_GP, SP_FV, 0.0, SP_100V, SP_100MA, 2 );
	lwait(1 MS );
	/////////////////////////////////////////////////////
	// Off State Open Load
	/////////////////////////////////////////////////////
	cbitclose(	C6_APU_to_RESET_or_CS1O_and_APU_to_EN_or_CS2O,
				C2_APU_to_Sx,
				C37_APU_to_SBL_or_CS3O,
				C7_2p2UF_to_BLEEDER_or_VBB,
				C11_2p2UF_to_BLEEDER_or_VREG);

	cbitopen( C57_Sx_to_PGND );
	lwait(3 MS );

	sp100set(SPU3_UP4_VBB_S1_GP, SP_FV, VBB_NOM, SP_100V, SP_500MA );
	lwait(1 MS );
	
	///////////////////////////////////////////
	//	                         H H H
	//	                         A B C  R
	//	                       E |L|L|L S
	//                         N |A|B|C T
	dpinforce("ParallelPins", "1 000000 1", DIG_HI, DIG_LO, MS_ALL );

	apu12set( APU_Sx_GP , APU12_FV, 0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );

	FOR_EACH_SITE( site )
	{
		payload[site] =  0x018;	//YOP=11
	}
	serial_write( VERIFY_COMMAND_1, payload, CUSTOMER_WRITE );

	cbitopen( C51_QMS_MUX );	//QMS to SDO
	lwait(3 MS );

	qmsset		( QMS0_GP, QMS_5V, QMS_100KHZ );
	qmsadcmode	( QMS0_GP, QMS_ADC16 );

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
	
	for( output=0; output<2; output++ )
	{
		switch(output)
		{
		case 0:
			awg_group = APU10_CA_SA_GP;
			
			FOR_EACH_SITE( site )
			{
				payload[site] = MUX_OLA_OFFSTATE | SDO_EN | MUX_ON_SDO;	
			}
			serial_write( TM_R0, payload, TEST_WRITE );
			
			break;
		case 1:
			awg_group = APU22_CC_SC_GP;
			
			FOR_EACH_SITE( site )
			{
				payload[site] = MUX_OLC_OFFSTATE | SDO_EN | MUX_ON_SDO;	
			}
			serial_write( TM_R0, payload, TEST_WRITE );
	
			break;
		}

		mcuconnect	( MCU_CH0, "GROUP%d GROUP%d", awg_group, QMS0_GP );

		apu12set(awg_group, APU12_FVAWG, OL_AWG_Data[0], APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
		apu12awgselect( awg_group, OL_AWG );

		namearray( OL_AWG, NAMEARRAY_APU12AWG, awg_group, 1 );
		
		mcurun		( OL_OFF_SEQ ,MCU_NODIGITAL );
		namearray	( OL_CAPT, NAMEARRAY_QMS_DSP, QMS0_GP, 1 );				
		
		if (which_plots[OPENLOAD_PLOTS])
		{
			dsp_dsptohost(OL_CAPT, OL_CAPT, 1, (sizeof(OL_AWG_Data)/sizeof(double)) );
			
			plotoverlaytitles(  "OffState Open Load", "Time" );

			plotoverlay( OL_CAPT, ADD_OVERLAY );
			plotoverlay( OL_AWG, SHOW_OVERLAY );
		}// end if (which_plots[V_IN_PLOTS])
		
		dspwhereat		(OL_CAPT, 1, (sizeof(OL_AWG_Data)/sizeof(double))-1, 0.1);
		groupgetresults	(Rise_Thrsh, NUM_SITES);

		//////////////////// Rise_Thrsh //////////////
		FOR_EACH_SITE(site)
		{	
			if(Rise_Thrsh[site].value < 2 || Rise_Thrsh[site].value > (sizeof(OL_AWG_Data)/sizeof(double)))
				Rise_Thrsh[site].value = 1;

			accum[site].start = (int)Rise_Thrsh[site].value;
			accum[site].stop  = accum[site].start;
		}

		groupsetaccumulator(accum, NUM_SITES);
		average(OL_AWG,USE_ACCUM, USE_ACCUM);
		groupgetresults(Rise_Thrsh, NUM_SITES);
		msLogResultAll(DSIndex++, Rise_Thrsh );
		if(fastBin()) return( msSiteStat( MS_ALL ) );

		FOR_EACH_SITE( site )
		{
			RiseThresh_stored[site][output] = Rise_Thrsh[site].value;
			
			if( output == 0 )
			{
				apu_force_val[site*3].value1 = Rise_Thrsh[site].value; //SA
			}
			else
			{
				apu_force_val[site*3 + 2].value1	= Rise_Thrsh[site].value; //SC

				apu_force_val[site*3 + 1].value1	= 3; //SB
			}
		}

		apu12set(awg_group, APU12_FV, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
		mcuconnect	( MCU_CHLOFF, "GROUP%d GROUP%d", awg_group, QMS0_GP );
	}
	
	lwait(1 MS );
	apu12set( APU_Sx_GP , APU12_OFF, 0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );

	cbitclose(	C31_AMP_INPUTS_to_GND_DIV_or_APU,
				C0_APU_to_DIAG_or_CS1P,
				C35_APU_to_SAL_or_CS2P,
				C39_APU_to_SCL_or_CS3M );
	lwait(3 MS);

	apu12set( APU_CSxP_GP , APU_FV, 0.0, APU_10V, APU_1MA, PIN_TO_VI );
	apu12set( APU_CSxM_GP , APU_FV, 0.0, APU_10V, APU_1MA, PIN_TO_VI );
	lwait(1 MS );
	
	ol_level=1;
	//for( ol_level=0; ol_level<2; ol_level++ )
	//{
	DSIndex+=6;
	SetSubTestNumber(SubTestNmbr[DSIndex]);

		if( ol_level == 1 )
		{
			groupsetaccumulator( apu_force_val, NUM_SITES*3 );
			apu12set( APU_Sx_GP, APU12_FV, USE_ACCUM, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
			apu12set( APU11_CB_SB_GP, APU12_FV, 3.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
		
		}
		else
		{
			apu12set( APU_Sx_GP, APU12_FV, 1.7, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
			apu12set( APU11_CB_SB_GP, APU12_FV, 3.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
		}

		FOR_EACH_SITE( site )
		{
			payload[site] = OLI_0;
		}
		serial_write( CONFIG_5, payload, CUSTOMER_WRITE );

		if( temperature == COLD )
			lwait(50 MS );
		else
			lwait(15 MS );

		apu12mi( APU10_CA_SA_GP, APU12_MI_1X, 21, 10 );
		groupgetresults( Sx_current[0], NUM_SITES );
		apu12mi( APU11_CB_SB_GP, APU12_MI_1X, 21, 10 );
		groupgetresults( Sx_current[1], NUM_SITES );
		apu12mi( APU22_CC_SC_GP, APU12_MI_1X, 21, 10 );
		groupgetresults( Sx_current[2], NUM_SITES );

		FOR_EACH_SITE( site )
		{
			Sx_current[0][site].value	*= 1E3;	//scale SA to uA
												//leave SB in mA
			Sx_current[2][site].value	*= 1E3;	//scale SC to uA									
		}	

		/*for(i=0;i<3;i++)
			msLogResultAll( DSIndex++, Sx_current, NUM_SITES*3, i, 3 );*/
		
		msLogResultAll( DSIndex++, Sx_current[0] );
		msLogResultAll( DSIndex++, Sx_current[1] );
		msLogResultAll( DSIndex++, Sx_current[2] );
	
		if(fastBin()) return( msSiteStat( MS_ALL ) );

		FOR_EACH_SITE( site )
		{
			payload[site] = OLI_1;
		}
		serial_write( CONFIG_5, payload, CUSTOMER_WRITE );

		if( temperature == COLD )
			lwait(50 MS );
		/*else
			lwait(15 MS );*/

		apu12mi( APU10_CA_SA_GP, APU12_MI_1X, 21, 10 );
		groupgetresults( Sx_current[0], NUM_SITES );
		apu12mi( APU11_CB_SB_GP, APU12_MI_1X, 21, 10 );
		groupgetresults( Sx_current[1], NUM_SITES );
		apu12mi( APU22_CC_SC_GP, APU12_MI_1X, 21, 10 );
		groupgetresults( Sx_current[2], NUM_SITES );
		
		FOR_EACH_SITE( site )
		{
			Sx_current[0][site].value	*= 1E3;	//scale SA to uA
												//leave SB in mA
			Sx_current[2][site].value	*= 1E3;	//scale SC to uA	
												
		}	

		/*for(i=0;i<3;i++)
			msLogResultAll( DSIndex++, Sx_current, NUM_SITES*3, i, 3 );*/
		
		msLogResultAll( DSIndex++, Sx_current[0] );
		msLogResultAll( DSIndex++, Sx_current[1] );
		msLogResultAll( DSIndex++, Sx_current[2] );
	//}

	apu12set( APU11_CB_SB_GP, APU12_FV, 3.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	apu12set( APU_Sx_GP, APU12_FV, USE_ACCUM, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	apu12set( APU_Sx_GP, APU12_FV, USE_ACCUM, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	////////////////////////////////////////////////////////////////
	//Offstate Threshold Delta to SB
	////////////////////////////////////////////////////////////////

	FOR_EACH_SITE( site )
	{
		apu_force_SB[site].value1 = (-1.0)*( Sx_current[0][site].value + Sx_current[2][site].value ) / 1E3;	//back to mA
	}
	groupsetaccumulator( apu_force_SB, NUM_SITES );
	
	apu12set( APU11_CB_SB_GP, APU12_FI, USE_ACCUM, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	lwait(1 MS );
	apu12mv( APU11_CB_SB_GP, 21, 10 );
	groupgetresults( SB_V, NUM_SITES );

	FOR_EACH_SITE( site )
	{
		RiseThresh_stored[site][0] -= SB_V[site].value;
		msLogResult( site, DSIndex, RiseThresh_stored[site][0] );

		RiseThresh_stored[site][1] -= SB_V[site].value;
		msLogResult( site, DSIndex+1, RiseThresh_stored[site][1] );
	}
	DSIndex+=2;
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	apu12set( APU11_CB_SB_GP, APU12_FV, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	
	//groupsetaccumulator( apu_force_val, NUM_SITES*3 );


	////////////////////////////////////////////////////////////////
	//YO Currents
	////////////////////////////////////////////////////////////////
	apu12set( APU_Sx_GP, APU12_FV, 1.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );

	FOR_EACH_SITE( site )
	{
		payload[site] =  0x004;	//YOP=00, YO1 active, ISU (pullup on Phase A)	
	}
	serial_write( VERIFY_COMMAND_1, payload, CUSTOMER_WRITE );

	lwait(3 MS );

	apu12mi( APU10_CA_SA_GP, APU12_MI_1X, 21, 10 );
	groupgetresults( YO_Current, NUM_SITES );
	msScaleDataAll( 1E3, YO_Current, NUM_SITES );
	msLogResultAll( DSIndex++, YO_Current );
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	apu12set( APU_Sx_GP, APU12_FV, 3.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );

	FOR_EACH_SITE( site )
	{
		payload[site] =  0x002;	//YOP=00, YO2 active, ISD (pulldown on Phase A)	
	}
	serial_write( VERIFY_COMMAND_1, payload, CUSTOMER_WRITE );

	lwait(3 MS );

	apu12mi( APU10_CA_SA_GP, APU12_MI_1X, 21, 10 );
	groupgetresults( YO_Current, NUM_SITES );
	msLogResultAll( DSIndex++, YO_Current );
	if(fastBin()) return( msSiteStat( MS_ALL ) );
	
	apu12set( APU_Sx_GP, APU12_FV, 1.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );

	FOR_EACH_SITE( site )
	{
		payload[site] =  0x00C;	//YOP=01, YO1 active, ISU (pullup on Phase B)	
	}
	serial_write( VERIFY_COMMAND_1, payload, CUSTOMER_WRITE );

	lwait(3 MS );

	apu12mi( APU11_CB_SB_GP, APU12_MI_1X, 21, 10 );
	groupgetresults( YO_Current, NUM_SITES );
	msScaleDataAll( 1E3, YO_Current, NUM_SITES );
	msLogResultAll( DSIndex++, YO_Current );
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	apu12set( APU_Sx_GP, APU12_FV, 3.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );

	FOR_EACH_SITE( site )
	{
		payload[site] =  0x00A;	//YOP=01, YO2 active, ISD (pullup on Phase B)	
	}
	serial_write( VERIFY_COMMAND_1, payload, CUSTOMER_WRITE );

	lwait(3 MS );

	apu12mi( APU11_CB_SB_GP, APU12_MI_1X, 21, 10 );
	groupgetresults( YO_Current, NUM_SITES );
	msLogResultAll( DSIndex++, YO_Current );
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	apu12set( APU_Sx_GP, APU12_FV, 1.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );

	FOR_EACH_SITE( site )
	{
		payload[site] =  0x014;	//YOP=10, YO1 active, ISU (pullup on Phase C)	
	}
	serial_write( VERIFY_COMMAND_1, payload, CUSTOMER_WRITE );

	lwait(3 MS );

	apu12mi( APU22_CC_SC_GP, APU12_MI_1X, 21, 10 );
	groupgetresults( YO_Current, NUM_SITES );
	msScaleDataAll( 1E3, YO_Current, NUM_SITES );
	msLogResultAll( DSIndex++, YO_Current );
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	apu12set( APU_Sx_GP, APU12_FV, 3.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );

	FOR_EACH_SITE( site )
	{
		payload[site] =  0x012;	//YOP=10, YO2 active, ISD (pulldown on Phase C)	
	}
	serial_write( VERIFY_COMMAND_1, payload, CUSTOMER_WRITE );

	lwait(3 MS );

	apu12mi( APU22_CC_SC_GP, APU12_MI_1X, 21, 10 );
	groupgetresults( YO_Current, NUM_SITES );
	msLogResultAll( DSIndex++, YO_Current );
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	apu12set( APU_Sx_GP , APU12_FV, 0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );


	cbitopen(	C2_APU_to_Sx,
				C10_CSxM_to_AGND_or_APU );
	cbitclose(	C57_Sx_to_PGND );
	lwait(3 MS);

	apu12set( APU_Sx_GP , APU12_OFF, 0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );

   	/////////////////////////////////////////////////////
	// On State Open Load
	/////////////////////////////////////////////////////  

	sp100set(SPU3_UP4_VBB_S1_GP, SP_FV, VBB_NOM, SP_100V, SP_500MA );
	///////////////////////////////////////////
	//	                         H H H
	//	                         A B C  R
	//	                       E |L|L|L S
	//                         N |A|B|C T
	dpinforce("ParallelPins", "1 000000 1", DIG_HI, DIG_LO, MS_ALL );
	
	//Testmode Access
	cbitopen( C1_APU_to_STR_SDI_SCK_or_CS1M_CS2M_CP2 );
	lwait(3 MS);

	apu12set( APU20_SDI_CS2M_GP , APU12_FV, V_TM, APU_10V, APU12_100MA, PIN_TO_VI );
	lwait(2 MS);

	apu12set( APU20_SDI_CS2M_GP , APU12_FV, 0, APU_10V, APU_1MA, PIN_TO_VI );
	lwait(2 MS);  

	cbitclose( C1_APU_to_STR_SDI_SCK_or_CS1M_CS2M_CP2 );
	lwait(3 MS);

	Test_Mode_Key();	// unlock the test mode registers
	lwait(2 MS);

	cbitclose( C18_CS1M_CS2M_to_NC_or_DGS,	
			   C19_CS3M_to_NC_or_DGS	);
	lwait(3 MS);

	for( csamp=0; csamp<3; csamp++ )
	{
		for( level=0; level<6; level++ )
		{
			/////////////////////////////////////////////
			////	                         H H H
			////	                         A B C  R
			////	                       E |L|L|L S
			////                         N |A|B|C T
			//dpinforce("ParallelPins", "0 000000 0", DIG_HI, DIG_LO, MS_ALL );

			//sp100set(SPU3_UP4_VBB_S1_GP, SP_FV, 0.0, SP_100V, SP_100MA );
			//lwait(1 MS );
			//sp100set(SPU3_UP4_VBB_S1_GP, SP_FV, VBB_NOM, SP_100V, SP_100MA );

			/////////////////////////////////////////////
			////	                         H H H
			////	                         A B C  R
			////	                       E |L|L|L S
			////                         N |A|B|C T
			//dpinforce("ParallelPins", "0 000000 1", DIG_HI, DIG_LO, MS_ALL );
			//lwait(1 MS );

			//FOR_EACH_SITE( site )
			//{
			//	payload[site] = 0x7E;	//Mask all Faults
			//}
			//serial_write( MASK_0, payload, CUSTOMER_WRITE );

			//FOR_EACH_SITE( site )
			//{
			//	payload[site] = 0x37E;	//Mask all Faults					
			//}
			//serial_write( MASK_1, payload, CUSTOMER_WRITE );

			//FOR_EACH_SITE( site )
			//{
			//	payload[site] = 0x3C0;	//Mask all Faults					
			//}
			//serial_write( MASK_2, payload, CUSTOMER_WRITE );
			mask_all_faults();

			if( level < 3 )
			{
				FOR_EACH_SITE( site )
				{
					if( level == 0 )
						payload[site] = 0x210;	//AOL=1, OLT 200mV on CSxO, 20mV on CSxP target threshold (this is the spec line item)
					else if ( level == 1 )
						payload[site] = 0x214;	//AOL=1, OLT 250mV on CSxO, 25mV on CSxP target threshold
					else
						payload[site] = 0x21E;	//AOL=1, OLT 375mV on CSxO, 37.5mV on CSxP target threshold
				}
				serial_write( CONFIG_5, payload, CUSTOMER_WRITE );
			}
			else
			{
				FOR_EACH_SITE( site )
				{
					if( level == 3 )
						payload[site] = 0x040;	//OCT 900mV on CSxO, 90mV on CSxP target threshold
					//payload[site] = 0x080;	//OCT 900mV on CSxO, 90mV on CSxP target threshold
					else if ( level == 4 )
						payload[site] = 0x200;	//OCT 2700mV on CSxO, 270mV on CSxP target threshold
					else
						payload[site] = 0x3C0;	//OCT 4800mV on CSxO, 480mV on CSxP target threshold
				}
				serial_write( CONFIG_1, payload, CUSTOMER_WRITE );
			}


			//apu12set( APU9_DIAG_CS1P_GP , APU_FV, 10, APU_10V, APU_1MA, PIN_TO_VI );
			//apu12set( APU17_STR_CS1M_GP , APU_FV, 10, APU_10V, APU_1MA, PIN_TO_VI );
			//apu12set( APU9_DIAG_CS1P_GP , APU_FI, 2, APU_10V, APU_10MA, PIN_TO_VI );
			//apu12set( APU17_STR_CS1M_GP , APU_FI, 2, APU_10V, APU_10MA, PIN_TO_VI );
			//lwait(1 MS);

			//Test_Mode_Key();	// unlock the test mode registers

			//apu12set( APU9_DIAG_CS1P_GP , APU_FV, 0.0, APU_10V, APU_10MA, PIN_TO_VI );
			//apu12set( APU17_STR_CS1M_GP , APU_FV, 0.0, APU_10V, APU_10MA, PIN_TO_VI );

			switch(csamp)
			{
			case 0:

				awg_group = APU9_DIAG_CS1P_GP;
				cap_group = APU0_RESET_CS1O_GP;
			
				///////////////////////////////////////////
				//	                         H H H
				//	                         A B C  R
				//	                       E |L|L|L S
				//                         N |A|B|C T
				//dpinforce("ParallelPins", "1 010000 1", DIG_HI, DIG_LO, MS_ALL );

				FOR_EACH_SITE( site )
				{
					if( level < 3 )
						payload[site] = MUX_OLA_ONSTATE | SDO_EN | MUX_ON_SDO;	
					else
						payload[site] = MUX_OC_CSA | SDO_EN | MUX_ON_SDO;
				}
				serial_write( TM_R0, payload, TEST_WRITE );

			break;
			case 1:
				awg_group = APU16_SAL_CS2P_GP;
				cap_group = APU1_EN_CS2O_GP;
			
				///////////////////////////////////////////
				//	                         H H H
				//	                         A B C  R
				//	                       E |L|L|L S
				//                         N |A|B|C T
				//dpinforce("ParallelPins", "1 000100 1", DIG_HI, DIG_LO, MS_ALL );

				FOR_EACH_SITE( site )
				{
					if( level < 3 )
						payload[site] = MUX_OLB_ONSTATE | SDO_EN | MUX_ON_SDO;	
					else
						payload[site] = MUX_OC_CSB | SDO_EN | MUX_ON_SDO;
				}
				serial_write( TM_R0, payload, TEST_WRITE );

				break;
			case 2:
				awg_group = APU21_SDO_CS3P_GP;
				cap_group = APU8_SBL_CS3O_GP;
				///////////////////////////////////////////
				//	                         H H H
				//	                         A B C  R
				//	                       E |L|L|L S
				//                         N |A|B|C T
				//dpinforce("ParallelPins", "1 000001 1", DIG_HI, DIG_LO, MS_ALL );

				FOR_EACH_SITE( site )
				{
					if( level < 3 )
						payload[site] = MUX_OLC_ONSTATE | SDO_EN | MUX_ON_SDO;	
					else
						payload[site] = MUX_OC_CSC | SDO_EN | MUX_ON_SDO;	
				}
				serial_write( TM_R0, payload, TEST_WRITE );
				break;
			}
			
			mcuconnect	( MCU_CH0, "GROUP%d GROUP%d, GROUP%d", awg_group, QMS0_GP, cap_group );

			if( level < 5 )
				apu12set(cap_group, APU12_FI, 0.0, APU12_3p6V, APU12_100UA, APU12_PIN_TO_VI );
			else
				apu12set(cap_group, APU12_FI, 0.0, APU12_10V, APU12_100UA, APU12_PIN_TO_VI );

			apu12adcmode( cap_group, APU12_MV, 1 );


			switch( level )
			{
				case 0:
				case 1:
				case 2:
					FOR_EACH_SITE( site )
					{
						payload[site] = 10<<1;		//offset = 1.25V
					}
					//serial_write( CONFIG_7, payload, CUSTOMER_WRITE );
					serial_write( CONFIG_14, payload, CUSTOMER_WRITE );
					FOR_EACH_SITE( site )
					{
						payload[site] = 0;		// gain =10;
					}
					serial_write( CONFIG_15, payload, CUSTOMER_WRITE );
					apu12set(awg_group, APU12_FVAWG, OL_ON_AWG_Data[0], APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
					apu12awgselect( awg_group, OL_ON_AWG );
					namearray( OL_ON_AWG, NAMEARRAY_APU12AWG, awg_group, 1 );
					sprintf( awg_name, OL_ON_AWG );
				break;
				case 3:
					FOR_EACH_SITE( site )
					{
						payload[site] = 0;		//offset = 0V, gain =10;
					}
					//serial_write( CONFIG_7, payload, CUSTOMER_WRITE );
					serial_write( CONFIG_14, payload, CUSTOMER_WRITE );
					serial_write( CONFIG_15, payload, CUSTOMER_WRITE );
					apu12set(awg_group, APU12_FVAWG, OC_AWG_90MV_Data[0], APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );	
					apu12awgselect( awg_group, OC_AWG_90MV , 0, 0, 0 );
					namearray( OC_AWG_90MV, NAMEARRAY_APU12AWG, awg_group, 1 );
					sprintf( awg_name, OC_AWG_90MV );
				break;
				case 4:
					FOR_EACH_SITE( site )
					{
						payload[site] = 0;		//offset = 0V, gain =10;
					}
					//serial_write( CONFIG_7, payload, CUSTOMER_WRITE );
					serial_write( CONFIG_14, payload, CUSTOMER_WRITE );
					serial_write( CONFIG_15, payload, CUSTOMER_WRITE );
					apu12set(awg_group, APU12_FVAWG, OC_AWG_270MV_Data[0], APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
					apu12awgselect( awg_group, OC_AWG_270MV );
					namearray( OC_AWG_270MV, NAMEARRAY_APU12AWG, awg_group, 1 );
					sprintf( awg_name, OC_AWG_270MV );
					break;
				case 5:
					FOR_EACH_SITE( site )
					{
						payload[site] = 0;		//offset = 0V, gain =10;
					}
					//serial_write( CONFIG_7, payload, CUSTOMER_WRITE );
					serial_write( CONFIG_14, payload, CUSTOMER_WRITE );
					serial_write( CONFIG_15, payload, CUSTOMER_WRITE );
					apu12set(awg_group, APU12_FVAWG, OC_AWG_480MV_Data[0], APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
					apu12awgselect( awg_group, OC_AWG_480MV );
					namearray( OC_AWG_480MV, NAMEARRAY_APU12AWG, awg_group, 1 );
					sprintf( awg_name, OC_AWG_480MV );
					break;
			}
				
			lwait(1 MS );
			
			mcurun		( OL_ON_SEQ ,MCU_NODIGITAL );
			namearray	( "OL_CAPT_ORG", NAMEARRAY_QMS_DSP, QMS0_GP, 1 );		

			blockread( cap_group, (sizeof(OL_ON_AWG_Data)/sizeof(double)) );
			namearray ( "OL_CAP_CSO_ORG", NAMEARRAY_APU12ADC, cap_group, 1 );
		
			dspmovavg( "OL_CAPT_ORG", OL_CAPT_CS, 1, (sizeof(OL_ON_AWG_Data)/sizeof(double))-1, 4 ); 
			movavg( "OL_CAP_CSO_ORG", OL_CAPT_CSO, 1, (sizeof(OL_ON_AWG_Data)/sizeof(double))-1, 4 );

			//if(1) //Coach 
			if ( which_plots[OPENLOAD_PLOTS])
			{
				dsp_dsptohost("OL_CAPT_ORG", "OL_CAPT_ORG", 1, (sizeof(OL_ON_AWG_Data)/sizeof(double)) );
				dsp_dsptohost(OL_CAPT_CS, OL_CAPT_CS, 1, (sizeof(OL_ON_AWG_Data)/sizeof(double)) );

				if( level < 3 )
					plotoverlaytitles(  "OnState Open Load", "Time" );
				else
					plotoverlaytitles(  "OverCurrent", "Time" );

				plotoverlay( "OL_CAPT_ORG", ADD_OVERLAY );
				plotoverlay( OL_CAPT_CS, ADD_OVERLAY );
				plotoverlay( "OL_CAP_CSO_ORG", ADD_OVERLAY );
				plotoverlay( OL_CAPT_CSO, ADD_OVERLAY );
				plotoverlay( awg_name, SHOW_OVERLAY );
			}// end if (which_plots[V_IN_PLOTS])
		
				
			//dspwhereat		(OL_CAPT_CS, 1, (sizeof(OL_ON_AWG_Data)/sizeof(double))-1, 2.9);
			if( level < 3)
				dspwhereat		(OL_CAPT_CS,(sizeof(OL_ON_AWG_Data)/sizeof(double))-10, 1,  DIG_HI-0.3);
			else
				dspwhereat		(OL_CAPT_CS,(sizeof(OL_ON_AWG_Data)/sizeof(double))-10, 1,  0.5);

			groupgetresults	(Rise_Thrsh, NUM_SITES);

			//////////////////// Rise_Thrsh //////////////
			FOR_EACH_SITE(site)
			{	
				if( (Rise_Thrsh[site].value) < 2 || (Rise_Thrsh[site].value+3) > (sizeof(OL_ON_AWG_Data)/sizeof(double)))
					Rise_Thrsh[site].value = 2;

				if( level < 3)
				{
					accum[site].start = (int)Rise_Thrsh[site].value-1;
					accum[site].stop  = accum[site].start;
				}
				else
				{
					accum[site].start = (int)Rise_Thrsh[site].value+3;
					accum[site].stop  = accum[site].start;
				}
			}

			groupsetaccumulator(accum, NUM_SITES);

			//if( level >= 3 )
			//{

			//	average(awg_name,USE_ACCUM, USE_ACCUM);
			//	groupgetresults(Rise_Thrsh, NUM_SITES);
			//	msLogResultAll(DSIndex++, Rise_Thrsh );			//V on CSP	
			//	if(fastBin()) return( msSiteStat( MS_ALL ) );

			//	average(OL_CAPT_CSO,USE_ACCUM, USE_ACCUM);
			//	groupgetresults(Rise_Thrsh, NUM_SITES);		//V on CSO
			//	

			//}
			//else
			//{
				average(OL_CAPT_CSO,USE_ACCUM, USE_ACCUM);
				groupgetresults(Rise_Thrsh, NUM_SITES);
				msScaleDataAll(1E3, Rise_Thrsh, NUM_SITES );	//scale to mV

				FOR_EACH_SITE( site )
				{
					if( level <3 )
						calc_thresh[site] = ( Rise_Thrsh[site].value - (VOOS_offset_1p25V[site]*1E3) - (cs_offset_error_1p25V[site][csamp]*1E3) ) / cs_gain_10x[site][csamp];
					else
						calc_thresh[site] = ( Rise_Thrsh[site].value ) / cs_gain_10x[site][csamp];
					
					if( level >=3 )
						calc_thresh[site] /= 1E3;

					msLogResult( site, DSIndex, calc_thresh[site] );
					
					Rise_Thrsh[site].value = calc_thresh[site]*cs_gain_10x[site][csamp];

				}
				DSIndex++;
				if(fastBin()) return( msSiteStat( MS_ALL ) );
			/*}*/

			msLogResultAll(DSIndex++, Rise_Thrsh );			//V on CSO
		
			if(fastBin()) return( msSiteStat( MS_ALL ) );
			
			apu12adcmode( cap_group, APU12_ADC_OFF, 1 );
			apu12set(cap_group, APU12_OFF, 0.0, APU12_3p6V, APU12_100UA, APU12_PIN_TO_VI );
			
			apu12set(awg_group, APU12_FV, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
			mcuconnect	( MCU_CHLOFF, "GROUP%d GROUP%d GROUP%d", awg_group, QMS0_GP, cap_group );

		}
	}
	
	apu12set( APU_CSxM_GP , APU_OFF, 0.0, APU_10V, APU_1MA, PIN_TO_VI );
	lwait(3 MS );

	cbitopen( C18_CS1M_CS2M_to_NC_or_DGS,	
			   C19_CS3M_to_NC_or_DGS	);
	lwait(3 MS );	
	
	apu12set( APU_CSxM_GP , APU_FV, 0.0, APU_10V, APU_1MA, PIN_TO_VI );
	lwait(3 MS );	
	/////////////////////////////////////////////////////////////
	// CS Open Test
	/////////////////////////////////////////////////////////////
	for( csamp=0; csamp<3; csamp++ )
	{
		FOR_EACH_SITE( site )
		{
			if( csamp == 0 )
				payload[site] = MUX_CSA_DISC | SDO_EN | MUX_ON_SDO;	
			else if( csamp == 1 )
				payload[site] = MUX_CSB_DISC | SDO_EN | MUX_ON_SDO;	
			else
				payload[site] = MUX_CSC_DISC | SDO_EN | MUX_ON_SDO;	
		}
		serial_write( TM_R0, payload, TEST_WRITE );

		lwait(1 MS );
		qmsmv( QMS0_GP , QMS_PREC, 21, 5 );
		groupgetresults( initial, NUM_SITES);
		
		if( csamp == 0 )
			apu12set( APU9_DIAG_CS1P_GP , APU_OFF, 0.0, APU_10V, APU_1MA, PIN_TO_VI );
		else if ( csamp == 1 )
			apu12set( APU16_SAL_CS2P_GP , APU_OFF, 0.0, APU_10V, APU_1MA, PIN_TO_VI );
		else
			apu12set( APU21_SDO_CS3P_GP , APU_OFF, 0.0, APU_10V, APU_1MA, PIN_TO_VI );

		lwait(1 MS );
		qmsmv( QMS0_GP , QMS_PREC, 21, 5 );
		groupgetresults( tripped, NUM_SITES);

		FOR_EACH_SITE( site )
		{
			valid[site] = 0;

			if( initial[site].value > 0.2 )
				valid[site]++;

			if( tripped[site].value < 2.5 )
				valid[site]+=10;

			msLogResult(site, DSIndex, valid[site] );
		}
		DSIndex++;

		if( csamp == 0 )
			apu12set( APU9_DIAG_CS1P_GP , APU_FV, 0.0, APU_10V, APU_1MA, PIN_TO_VI );
		else if ( csamp == 1 )
			apu12set( APU16_SAL_CS2P_GP , APU_FV, 0.0, APU_10V, APU_1MA, PIN_TO_VI );
		else
			apu12set( APU21_SDO_CS3P_GP , APU_FV, 0.0, APU_10V, APU_1MA, PIN_TO_VI );

		lwait(1 MS );
		qmsmv( QMS0_GP , QMS_PREC, 21, 5 );
		groupgetresults( initial, NUM_SITES);

		if( csamp == 0 )
			apu12set( APU17_STR_CS1M_GP , APU_OFF, 0.0, APU_10V, APU_1MA, PIN_TO_VI );
		else if ( csamp == 1 )
			apu12set( APU20_SDI_CS2M_GP , APU_OFF, 0.0, APU_10V, APU_1MA, PIN_TO_VI );
		else
			apu12set( APU18_SCL_CS3M_GP , APU_OFF, 0.0, APU_10V, APU_1MA, PIN_TO_VI );

		lwait(1 MS );
		qmsmv( QMS0_GP , QMS_PREC, 21, 5 );
		groupgetresults( tripped, NUM_SITES);

		FOR_EACH_SITE( site )
		{
			valid[site] = 0;

			if( initial[site].value > 0.2 )
				valid[site]++;

			if( tripped[site].value < 2.5 )
				valid[site]+=10;

			msLogResult(site, DSIndex, valid[site] );
		}
		DSIndex++;

		if( csamp == 0 )
			apu12set( APU17_STR_CS1M_GP , APU_FV, 0.0, APU_10V, APU_1MA, PIN_TO_VI );
		else if ( csamp == 1 )
			apu12set( APU20_SDI_CS2M_GP , APU_FV, 0.0, APU_10V, APU_1MA, PIN_TO_VI );
		else
			apu12set( APU18_SCL_CS3M_GP , APU_FV, 0.0, APU_10V, APU_1MA, PIN_TO_VI );

	}

	meas_open_load_timeout( DSIndex );

	cbitopen(	C10_CSxM_to_AGND_or_APU,
				C6_APU_to_RESET_or_CS1O_and_APU_to_EN_or_CS2O,
				C31_AMP_INPUTS_to_GND_DIV_or_APU,
				C0_APU_to_DIAG_or_CS1P,
				C35_APU_to_SAL_or_CS2P,
				C39_APU_to_SCL_or_CS3M,
				C37_APU_to_SBL_or_CS3O );
	lwait(3 MS);

	apu12set( APU_CSxP_GP , APU_OFF, 0.0, APU_10V, APU_1MA, PIN_TO_VI );
	apu12set( APU_CSxM_GP , APU_OFF, 0.0, APU_10V, APU_1MA, PIN_TO_VI );

	///////////////////////////////////////////
	//	                         H H H
	//	                         A B C  R
	//	                       E |L|L|L S
	//                         N |A|B|C T
	dpinforce("ParallelPins", "0 000000 0", DIG_HI, DIG_LO, MS_ALL );

	sp100setcapload(SPU3_UP4_VBB_S1_GP, SP_FV, 0.0, SP_100V, SP_500MA, 2 );
	lwait(1 MS );
	sp100set(SPU3_UP4_VBB_S1_GP, SP_OFF, 0.0, SP_100V, SP_500MA );

	CPP_TT_LOGGING_v2(1, 0, _DSIndex, testName); //stop TestTime Logging
	delete[] testName; testName = NULL; // Good practice to prevent dangling pointers.

    return( msSiteStat( MS_ALL ) ); // Return w/status
} // END_ETS_PRGFLOW_FUNC


int	meas_open_load_timeout( int &DSIndex )
{
	int				site;
					//count,
					//idx;

	double			step_time=0.5,		   // mS
					OL_timeout[NUM_SITES] = { -1, -1, -1, -1 };
	
	RESULTS_STR		QTMU_results[NUM_SITES];


	cbitclose(	C34_SDO_to_QMS_DPIN_or_DPIN_via_BUFFER,
				C40_DIAG_to_APU_QMS_or_DPIN );
	if(location == PROBETEST )
	{
		cbitopen(	C34_SDO_to_QMS_DPIN_or_DPIN_via_BUFFER  );
	}
	lwait(3 MS );//lwait(1 MS );

	dpinviset( DP0_DIAG, DPIN_LOAD, 3.3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	

	// mask fault
	mask_all_faults();

	Read_Serial( DIAG_1 );	
	Read_Serial( DIAG_0 );	//clear fault
	Read_Serial( DIAG_2 );	//clear fault

	// See table 4 of datasheet - this should be valid open load condition when LC is set high...
	///////////////////////////////////////////
	//	                         H H H
	//	                         A B C  R
	//	                       E |L|L|L S
	//                         N |A|B|C T
	dpinforce("ParallelPins", "1 001000 1", DIG_HI, DIG_LO, MS_ALL );

	// AOL=0 at this point, so timer should not start yet....

	// pull-up on Sense pin
	apu12set( APU_CSxP_GP , APU_FV, 0, APU_10V, APU_1MA, PIN_TO_VI );

	// Turn on the AOL bit, set OLT=400mV
	FOR_EACH_SITE( site )
	{
		payload[site] = AOL_CONFIG5 | OLT3_CONFIG5;			
	}
	serial_write( CONFIG_5, payload, CUSTOMER_WRITE );

	// Set the sense amp offset to 0
	FOR_EACH_SITE( site )
	{
		payload[site] = 0;			
	}
	serial_write( CONFIG_14, payload, CUSTOMER_WRITE );

	// Set the sense amp gain to 20
	FOR_EACH_SITE( site )
	{
		payload[site] = S3G1_CONFIG15 | S2G1_CONFIG15 | S1G1_CONFIG15;			
	}
	serial_write( CONFIG_15, payload, CUSTOMER_WRITE );

	qtmumode( QTMU_GP, QTMU_TIMER, QTMU_ARMOUTOFF );
	dpinrcvset(DP11_LC, DPIN_RCV_IO, 2.0, 0.8, MS_ALL );
	dpinrcvset(DP0_DIAG, DPIN_RCV_IO, 3.3*0.85, 3.3*0.15, MS_ALL );
	qtmustart( QTMU_GP, DP11_LC, QTMU_RCVL, QTMU_POS, 0, QTMU_NOFILTER, 0.0 );
	qtmustop( QTMU_GP, DP0_DIAG, QTMU_RCVH, QTMU_NEG, 0, QTMU_NOFILTER, 0.0 );

	qtmuarm( QTMU_GP, "AUTO", 1, QTMU_EDGE, QTMU_POS );
	lwait(2 MS );

	// ...See table 4 of datasheet - this should be valid open load condition
	///////////////////////////////////////////
	//	                         H H H
	//	                         A B C  R
	//	                       E |L|L|L S
	//                         N |A|B|C T
	dpinforce("ParallelPins", "1 001001 1", DIG_HI, DIG_LO, MS_ALL );

	qtmumt( QTMU_GP, QTMU_READTIME, 120000);
	groupgetresults( QTMU_results, NUM_SITES );
	msScaleDataAll( 1E-6, QTMU_results, NUM_SITES );		//convert to mS

	qtmumode( QTMU_GP, QTMU_OFF, QTMU_ARMOUTOFF );

	// OL_Timeout
	msLogResultAll( DSIndex++, QTMU_results, NUM_SITES );

	// Now check the OL bit in DIAG register 2
	//Read_Serial( DIAG_2 );

	//FOR_EACH_SITE( site )
	//{
	//	part_data[site].register_readback = part_data[site].register_readback & 0x1; //AND with OL bit

	//	// OL_Timout_DIAG2_reg_chk
	//	if( part_data[site].register_readback == 0x1)
	//		msLogResult( site, DSIndex, 1 );	//log passing value
	//	else
	//		msLogResult( site, DSIndex, 0 );
	//}
	SetSubTestNumber(SubTestNmbr[DSIndex]);

	cbitopen(	C34_SDO_to_QMS_DPIN_or_DPIN_via_BUFFER,
				C40_DIAG_to_APU_QMS_or_DPIN);
	lwait(3 MS );
	return SUCCESS;
}

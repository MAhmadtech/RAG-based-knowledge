#include		"includes.h"

// Test Function: Gate_Slew_Currents
ETS_PRGFLOW_FUNC Gate_Slew_Currents( int DSIndex, LPCTSTR TestLabel )
{

	int _DSIndex = DSIndex;
	char* testName = ConvertTestLabeltoChar(TestLabel);

    //////////////////////////////////////
    // Update test numbering information
    SetTestNumber( TestNmbr[DSIndex] );
    SetSubTestNumber( SubTestNmbr[DSIndex] );
   
	if( location == PROBETEST  && probe_pass == POSTBAKE )
		return( msSiteStat( MS_ALL ) );

	CPP_TT_LOGGING_v2(1, 1, _DSIndex,testName); //start TestTime Logging

	//if( location == PACKAGETEST && temperature == ROOM && limits == FT_LIMITS )
	//	return		( msSiteStat( MS_ALL ) );

	if (0)        //GetUserSwitch(GP5) )
	{
		lwait(1000 MS);
	}

   	if( stop_on_break )
		lwait(1 );

	int				GLx_output,
					GHx_output,
					site,
					Ref_SPU = SPU0_MTX_VBRG_UP1_CA_GP,
					Gate_SPU = SPU2_MTX_VREG_UP3_CC_GP;
					//vreg_setting;
	unsigned int	i_level;

	double			vbb			= VBB_NOM,
					vreg		= 9.0,	// was 13.0V
					i_max = 150;		// mA, spec condition
					//rdson[NUM_SITES],
					//pulldown;

	char			//*rdson_resp[11],
					*ph[] = {"A","B","C"},
					*up_dn[] = {"up","down"};

	RESULTS_STR results[NUM_SITES];//, results3[3*NUM_SITES], results4[3*NUM_SITES];
	sp100setcapload( SPU3_UP4_VBB_S1_GP, SP_FV, 0.0, SP_100V, SP_100MA,2 );
	lwait(1 MS );
	sp100set (SPU3_UP4_VBB_S1_GP, SP_OFF, 0.0, SP_100V, SP_100MA );

	cbitclose(	C49_HCM_to_SX_or_LSSX,
				C11_2p2UF_to_BLEEDER_or_VREG,
				C2_APU_to_Sx,
				C38_MPUHL_QMS_to_MTX,	//MPU\QMS to MTX
				C31_AMP_INPUTS_to_GND_DIV_or_APU,
				C0_APU_to_DIAG_or_CS1P,
				58);
	cbitopen(	C10_CSxM_to_AGND_or_APU, C31_AMP_INPUTS_to_GND_DIV_or_APU);
	lwait(3 MS);

	gprclosem (	GPM_MPU_to_GND_or_DIFF_GP,			// Float MPU\HCM lines
				GPM_HCM15_to_H_only_or_H_and_L_GP,
				GPM_HCM13_to_H_only_or_H_and_L_GP );		
	gprclosek(  GPK_SPU2_to_GND_or_DIFF_GP);			// float SPU2
	lwait(3 MS);

	maton(MTX_SPU0H_GP,MTX3_MPU88A_L_DIF_HCM_GP, FALSE );
	maton(MTX_SPU2L_GP,MTX3_MPU88A_L_DIF_HCM_GP, FALSE );
	maton(MTX_SPU2H_GP,MTX2_MPU88A_H_HCM_GP, FALSE );

	lwait(3 MS);	// for CBIT relays

	sp100set( SPU3_UP4_VBB_S1_GP, SP_FV, vbb, SP_30V, SP_1A );
	sp100clamp( SPU3_UP4_VBB_S1_GP , SP_NOCLAMP, SP_NOCLAMP, 50, 50 );
	//sp100set( SPU3_UP4_VBB_S1_GP, SP_FV, vbb, SP_100V, SP_100MA );
	lwait( 2 MS );

	///////////////////////////////////////////
	//	                         H H H
	//	                         A B C  R
	//	                       E |L|L|L S
	//                         N |A|B|C T
	dpinforce("ParallelPins", "0 000000 1", DIG_HI, DIG_LO, MS_ALL );	// Wake 
	lwait(8 MS );

	/*for( vreg_setting=0; vreg_setting<2; vreg_setting++ )
	{*/
	DSIndex+=360;
	SetSubTestNumber(SubTestNmbr[DSIndex]);
		FOR_EACH_SITE( site )
		{
			/*if( vreg_setting == 0 )
			{
				payload[site] = VRG_11V | VPT_PHASE_DEFAULT;
				vreg = 11;
				
			}
			else
			{*/
				payload[site] = VRG_8V /*| VIO_setting*/ | VPT_PHASE_DEFAULT;
				vreg = 8.6;
			/*}*/
		}
		serial_write( CONFIG_6, payload, CUSTOMER_WRITE );

		apu12set( APU15_VREG_CP1_GP, APU12_FV, vreg, APU12_10V, APU12_200MA, APU12_PIN_TO_VI );
		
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
			payload[site] = 0x040;	//Set DT to not be 0				
		}
		serial_write( CONFIG_0, payload, CUSTOMER_WRITE );

		///////////////////////////////////////////
		//	                         H H H
		//	                         A B C  R
		//	                       E |L|L|L S
		//                         N |A|B|C T
		dpinforce("ParallelPins", "1 000000 1", DIG_HI, DIG_LO, MS_ALL );	// Wake 
		lwait(8 MS );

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
			payload[site] = 0x1FE; // set THR and THF to non-zero
		}
		serial_write( CONFIG_8, payload, CUSTOMER_WRITE );
	
		FOR_EACH_SITE( site )
		{					
			payload[site] = 0x1FE; // set TLR and TLF to non-zero
		}
		serial_write( CONFIG_11, payload, CUSTOMER_WRITE );

		FOR_EACH_SITE( site )
		{
			payload[site] = tm_driverH_highZ | tm_driverL_highZ | td_IXX1STATE;
		}
		serial_write( TM_R25, payload, TEST_WRITE );

		mask_all_faults();

		FOR_EACH_SITE( site )
		{
			payload[site] = 0x0;
		}
		serial_write( SOF_0, payload, CUSTOMER_WRITE );
		serial_write( SOF_1, payload, CUSTOMER_WRITE );

		lwait(10 MS);

		////////////////////////////////////////
		//	LOW SIDE (GLx) IL Falling
		////////////////////////////////////////
		for( GLx_output = 0; GLx_output < 3; GLx_output++) 
		{
			switch (GLx_output)
			{
				case 0:	
					hcmuxon( MPUH_HCM2_GP, HCMxA_Relay, HCMUX_RESET_ON, HCMUX_WAIT_OFF );	// GLA
					hcmuxon( MPU_HCM3_GP, HCMxA_Relay, HCMUX_RESET_ON, HCMUX_WAIT_ON );		// LSSA	
				break;
				
				case 1:	
					hcmuxon( MPUH_HCM2_GP, HCMxB_Relay, HCMUX_RESET_ON, HCMUX_WAIT_OFF );	// GLB
					hcmuxon( MPU_HCM3_GP, HCMxB_Relay, HCMUX_RESET_ON, HCMUX_WAIT_ON );		// LSSB
				break;
				
				case 2:	
					hcmuxon( MPUH_HCM2_GP, HCMxC_Relay, HCMUX_RESET_ON, HCMUX_WAIT_OFF );	// GLC
					hcmuxon( MPU_HCM3_GP, HCMxC_Relay, HCMUX_RESET_ON, HCMUX_WAIT_ON );		// LSSC	
				break;
			}
			lwait(4 MS );

			for( i_level=1; i_level<16; i_level++ )
			{	

				if( i_level == 1 || (i_level == 2 && GetUserSwitch(GP2)) || (i_level == 4 && GetUserSwitch(GP2)) || (i_level == 8 && GetUserSwitch(GP2)) || i_level == 15 )		//reduced measurements for TTR	
				{
				
					FOR_EACH_SITE( site )
					{					//ILR1		//ILF1
						payload[site] = 0x01<<5 | i_level<<1;
					}
					serial_write( CONFIG_12, payload, CUSTOMER_WRITE );
					lwait(1 MS);

					////Read_Serial( DIAG_0 );
					////Read_Serial( DIAG_1 );
					Read_Serial( DIAG_2 );
					//Read_Serial( DIAG_2 );
					Read_Serial( STATUS );
					////Read_Serial( STATUS );

					switch (GLx_output)
					{
						case 0:	
							///////////////////////////////////////////
							//	                         H H H
							//	                         A B C  R
							//	                       E |L|L|L S
							//                         N |A|B|C T
							dpinforce("ParallelPins", "1 010000 1", DIG_HI, DIG_LO, MS_ALL );	// Wake 	
							dpinforce("ParallelPins", "1 000000 1", DIG_HI, DIG_LO, MS_ALL );	// Wake 
						break;
						
						case 1:	
							///////////////////////////////////////////
							//	                         H H H
							//	                         A B C  R
							//	                       E |L|L|L S
							//                         N |A|B|C T
							dpinforce("ParallelPins", "1 000100 1", DIG_HI, DIG_LO, MS_ALL );	// Wake
							dpinforce("ParallelPins", "1 000000 1", DIG_HI, DIG_LO, MS_ALL );	// Wake				
							break;
						
						case 2:	
							///////////////////////////////////////////
							//	                         H H H
							//	                         A B C  R
							//	                       E |L|L|L S
							//                         N |A|B|C T
							dpinforce("ParallelPins", "1 000001 1", DIG_HI, DIG_LO, MS_ALL );	// Wake	
							dpinforce("ParallelPins", "1 000000 1", DIG_HI, DIG_LO, MS_ALL );	// Wake					
							break;
					}	
					lwait(10 MS );//was 2
					/*sp100mi( Gate_SPU, SP_MV_1X, SP_MI_1X, 21, 11 );
					groupgetresults ( results, NUM_SITES );
					msLogResultAll (DSIndex++, results );
					if(fastBin()) return( msSiteStat( MS_ALL ) );*/
					SetSubTestNumber(SubTestNmbr[++DSIndex]);

					sp100set( Gate_SPU, SP_FV, vreg-1.0, SP_30V, SP_1A );	
					sp100clamp( Gate_SPU, SP_NOCLAMP, SP_NOCLAMP, 10, 10 );
					//lwait(7 MS );
					lwait(10 MS );//was 5

					sp100mi( Gate_SPU, SP_MV_1X, SP_MI_1X, 50, 11 );
					groupgetresults ( results, NUM_SITES );

					////FOR_EACH_SITE( site )
					////{
					////	if(( i_level == 1 && results[site].value>10) || (i_level == 15 && results[site].value<10))
					////	{
					////		lwait(2500 MS);
					////		Read_Serial( DIAG_2 );

					////		switch (GLx_output)
					////		{
					////			case 0:	
					////				///////////////////////////////////////////
					////				//	                         H H H
					////				//	                         A B C  R
					////				//	                       E |L|L|L S
					////				//                         N |A|B|C T
					////				dpinforce("ParallelPins", "1 010000 1", DIG_HI, DIG_LO, MS_ALL );	// Wake 	
					////				dpinforce("ParallelPins", "1 000000 1", DIG_HI, DIG_LO, MS_ALL );	// Wake 
					////			break;
					////			
					////			case 1:	
					////				///////////////////////////////////////////
					////				//	                         H H H
					////				//	                         A B C  R
					////				//	                       E |L|L|L S
					////				//                         N |A|B|C T
					////				dpinforce("ParallelPins", "1 000100 1", DIG_HI, DIG_LO, MS_ALL );	// Wake
					////				dpinforce("ParallelPins", "1 000000 1", DIG_HI, DIG_LO, MS_ALL );	// Wake				
					////				break;
					////			
					////			case 2:	
					////				///////////////////////////////////////////
					////				//	                         H H H
					////				//	                         A B C  R
					////				//	                       E |L|L|L S
					////				//                         N |A|B|C T
					////				dpinforce("ParallelPins", "1 000001 1", DIG_HI, DIG_LO, MS_ALL );	// Wake	
					////				dpinforce("ParallelPins", "1 000000 1", DIG_HI, DIG_LO, MS_ALL );	// Wake					
					////				break;
					////		}	
					////		lwait(10 MS );//was 2

					////		sp100mi( Gate_SPU, SP_MV_1X, SP_MI_1X, 50, 11 );
					////		groupgetresults ( results, NUM_SITES );

					////	}
					////}


					msLogResultAll (DSIndex++, results );
					if(fastBin()) return( msSiteStat( MS_ALL ) );
				}
				else
				{
					DSIndex+=2;
					SetSubTestNumber(SubTestNmbr[DSIndex]);
				}
			}

				sp100set( Gate_SPU, SP_OFF, 0.0, SP_30V, SP_1A );
				sp100clamp( Gate_SPU, SP_NOCLAMP, SP_NOCLAMP, SP_NOCLAMP, SP_NOCLAMP );//Nick
			
				//dpinforce("ParallelPins", "0 000000 1", DIG_HI, DIG_LO, MS_ALL );	// Wake	
				lwait(1 MS );

		}	// end GLx_output pulldown loop
		hcmuxoff( HCMUX_ALL, HCMUX_FS_ALL, HCMUX_WAIT_ON );
		lwait(3 MS );


		////////////////////////////////////////
		//	LOW SIDE (GLx) IL Rising
		////////////////////////////////////////
		for( GLx_output = 0; GLx_output < 3; GLx_output++)
		{
			switch (GLx_output)
			{
				case 0:	
					hcmuxon( MPUH_HCM2_GP, HCMxA_Relay, HCMUX_RESET_ON, HCMUX_WAIT_OFF );	// GLA
					hcmuxon( MPU_HCM3_GP, HCMxD_Relay, HCMUX_RESET_ON, HCMUX_WAIT_ON );		// VREG
				break;
			
				case 1:	
					hcmuxon( MPUH_HCM2_GP, HCMxB_Relay, HCMUX_RESET_ON, HCMUX_WAIT_ON );		// GLB
					//hcmuxon( MPU_HCM3_GP, HCMxD_Relay, HCMUX_RESET_ON, HCMUX_WAIT_ON );		// VREG 
					break;
				
				case 2:	
					hcmuxon( MPUH_HCM2_GP, HCMxC_Relay, HCMUX_RESET_ON, HCMUX_WAIT_ON );		// GLC
					//hcmuxon( MPU_HCM3_GP, HCMxD_Relay, HCMUX_RESET_ON, HCMUX_WAIT_ON );		// VREG
				break;
			}
			//lwait(3 MS );
			lwait(3 MS );

			for( i_level=1; i_level<16; i_level++ )
			{
				if( i_level == 1 || (i_level == 2 && GetUserSwitch(GP2)) || (i_level == 4 && GetUserSwitch(GP2)) || (i_level == 8 && GetUserSwitch(GP2)) || i_level == 15 )		//reduced measurements for TTR
				{

					FOR_EACH_SITE( site )
					{					//ILR1		//ILF1
						payload[site] = i_level<<5 | 0x01<<1;
					}
					serial_write( CONFIG_12, payload, CUSTOMER_WRITE );
					lwait(1 MS);

					////Read_Serial( DIAG_0 );
					////Read_Serial( DIAG_1 );
					Read_Serial( DIAG_2 );
					Read_Serial( STATUS );
					////Read_Serial( STATUS );
					
					switch (GLx_output)
					{
						case 0:	
							///////////////////////////////////////////
							//	                         H H H
							//	                         A B C  R
							//	                       E |L|L|L S
							//                         N |A|B|C T
							dpinforce("ParallelPins", "1 000000 1", DIG_HI, DIG_LO, MS_ALL );	// Wake 
							dpinforce("ParallelPins", "1 010000 1", DIG_HI, DIG_LO, MS_ALL );	// Wake 
						break;
					
						case 1:	
							///////////////////////////////////////////
							//	                         H H H
							//	                         A B C  R
							//	                       E |L|L|L S
							//                         N |A|B|C T
							dpinforce("ParallelPins", "1 000000 1", DIG_HI, DIG_LO, MS_ALL );	// Wake				
							dpinforce("ParallelPins", "1 000100 1", DIG_HI, DIG_LO, MS_ALL );	// Wake
							break;
						
						case 2:	
							///////////////////////////////////////////
							//	                         H H H
							//	                         A B C  R
							//	                       E |L|L|L S
							//                         N |A|B|C T
							dpinforce("ParallelPins", "1 000000 1", DIG_HI, DIG_LO, MS_ALL );	// Wake		
							dpinforce("ParallelPins", "1 000001 1", DIG_HI, DIG_LO, MS_ALL );	// Wake	
							break;
					}	
					//Read_Serial( DIAG_0 );
					//Read_Serial( DIAG_1 );
					Read_Serial( DIAG_2 );
					Read_Serial( STATUS );
					//Read_Serial( STATUS );
					/*lwait(1 MS );
					sp100mi( Gate_SPU, SP_MV_1X, SP_MI_1X, 21, 11 );
					groupgetresults ( results, NUM_SITES );
					msLogResultAll (DSIndex++, results );
					if(fastBin()) return( msSiteStat( MS_ALL ) );*/
					SetSubTestNumber(SubTestNmbr[++DSIndex]);

					//sp100set( Gate_SPU, SP_FV, -1, SP_30V, SP_1A );	//1V below Vreg
					sp100set( Gate_SPU, SP_FV, -1*(vreg-3), SP_30V, SP_1A );	//3V above ground
					sp100clamp( Gate_SPU, SP_NOCLAMP, SP_NOCLAMP, 10, 10 );//Nick

					//sp100set( Gate_SPU, SP_FV, -1*(vreg-3), SP_30V, SP_1A );	//3V above ground
					//lwait(7 MS );
					lwait(5 MS );

					sp100mi( Gate_SPU, SP_MV_1X, SP_MI_1X, 50, 11 );
					groupgetresults ( results, NUM_SITES );


			//Meas again when fail
			bool again = false;
			FOR_EACH_SITE(site)
			{
				if(results[site].value > 0) again= true;
			}
					if (again == true)
						{
							Read_Serial( DIAG_2 );
							Read_Serial( DIAG_2 );

							switch (GLx_output)
							{
								case 0:	
									///////////////////////////////////////////
									//	                         H H H
									//	                         A B C  R
									//	                       E |L|L|L S
									//                         N |A|B|C T
									dpinforce("ParallelPins", "1 000000 1", DIG_HI, DIG_LO, MS_ALL );	// Wake 
									dpinforce("ParallelPins", "1 010000 1", DIG_HI, DIG_LO, MS_ALL );	// Wake 
								break;
							
								case 1:	
									///////////////////////////////////////////
									//	                         H H H
									//	                         A B C  R
									//	                       E |L|L|L S
									//                         N |A|B|C T
									dpinforce("ParallelPins", "1 000000 1", DIG_HI, DIG_LO, MS_ALL );	// Wake				
									dpinforce("ParallelPins", "1 000100 1", DIG_HI, DIG_LO, MS_ALL );	// Wake
									break;
								
								case 2:	
									///////////////////////////////////////////
									//	                         H H H
									//	                         A B C  R
									//	                       E |L|L|L S
									//                         N |A|B|C T
									dpinforce("ParallelPins", "1 000000 1", DIG_HI, DIG_LO, MS_ALL );	// Wake		
									dpinforce("ParallelPins", "1 000001 1", DIG_HI, DIG_LO, MS_ALL );	// Wake	
									break;
							}	

							Read_Serial( DIAG_2 );
							Read_Serial( DIAG_2 );
							
							lwait(3 MS );

							sp100mi( Gate_SPU, SP_MV_1X, SP_MI_1X, 21, 11 );
							groupgetresults ( results, NUM_SITES );			
					}
					// Try again end

					msLogResultAll (DSIndex++, results );
					if(fastBin()) return( msSiteStat( MS_ALL ) );
				}
				else
				{
					DSIndex+=2;
					SetSubTestNumber(SubTestNmbr[DSIndex]);
				}
			}
			sp100set( Gate_SPU, SP_OFF, 0.0, SP_30V, SP_1A );
			sp100clamp( Gate_SPU, SP_NOCLAMP, SP_NOCLAMP, SP_NOCLAMP, SP_NOCLAMP );//Nick
			lwait(3 MS );

			dpinforce("ParallelPins", "0 000000 1", DIG_HI, DIG_LO, MS_ALL );	// Wake	
			lwait(1 MS );
			
			
		}	// end GLx_output pullup loop
		hcmuxoff( HCMUX_ALL, HCMUX_FS_ALL, HCMUX_WAIT_ON );
		lwait(3 MS ); 


		////////////////////////////////
		//	HIGH SIDE (GHx) IL Falling
		////////////////////////////////
		for( GHx_output = 0; GHx_output < 3; GHx_output++)
		{
			switch (GHx_output)
			{
				case 0:	
					hcmuxon( MPUH_HCM0_GP, HCMxA_Relay, HCMUX_RESET_ON, HCMUX_WAIT_OFF );	// GHA
					hcmuxon( MPU_HCM3_GP, HCMxA_Relay, HCMUX_RESET_ON, HCMUX_WAIT_ON );		// SA
				break;
				
				case 1:	
					hcmuxon( MPUH_HCM0_GP, HCMxB_Relay, HCMUX_RESET_ON, HCMUX_WAIT_OFF );	// GHB
					hcmuxon( MPU_HCM3_GP, HCMxB_Relay, HCMUX_RESET_ON, HCMUX_WAIT_ON );		// SB
				break;

				case 2:	
					hcmuxon( MPUH_HCM0_GP, HCMxC_Relay, HCMUX_RESET_ON, HCMUX_WAIT_OFF );	// GHC
					hcmuxon( MPU_HCM3_GP, HCMxC_Relay, HCMUX_RESET_ON, HCMUX_WAIT_ON );		// SC
				break;
			}
			lwait(3 MS );
			
			for( i_level=1; i_level<16; i_level++ )
			{
				if( i_level == 1 || (i_level == 2 && GetUserSwitch(GP2)) || (i_level == 4 && GetUserSwitch(GP2)) || (i_level == 8 && GetUserSwitch(GP2)) || i_level == 15 )		//reduced measurements for TTR
				{
					
					FOR_EACH_SITE( site )
					{					//IHR1		//IHF1
						payload[site] = 0x01<<5 | i_level<<1;
					}
					serial_write( CONFIG_9, payload, CUSTOMER_WRITE );

					////Read_Serial( DIAG_0 );
					////Read_Serial( DIAG_1 );
					Read_Serial( DIAG_2 );
					Read_Serial( STATUS );
					////Read_Serial( STATUS );
				
					switch (GHx_output)
					{
						case 0:	
							///////////////////////////////////////////
							//	                         H H H
							//	                         A B C  R
							//	                       E |L|L|L S
							//                         N |A|B|C T
							dpinforce("ParallelPins", "1 100000 1", DIG_HI, DIG_LO, MS_ALL );	// Wake
							dpinforce("ParallelPins", "1 000000 1", DIG_HI, DIG_LO, MS_ALL );	// Wake 
						break;
						
						case 1:	
							///////////////////////////////////////////
							//	                         H H H
							//	                         A B C  R
							//	                       E |L|L|L S
							//                         N |A|B|C T
							dpinforce("ParallelPins", "1 001000 1", DIG_HI, DIG_LO, MS_ALL );	// Wake				
							dpinforce("ParallelPins", "1 000000 1", DIG_HI, DIG_LO, MS_ALL );	// Wake
							break;
						
						case 2:	
							///////////////////////////////////////////
							//	                         H H H
							//	                         A B C  R
							//	                       E |L|L|L S
							//                         N |A|B|C T
							dpinforce("ParallelPins", "1 000010 1", DIG_HI, DIG_LO, MS_ALL );	// Wake
							dpinforce("ParallelPins", "1 000000 1", DIG_HI, DIG_LO, MS_ALL );	// Wake	
							break;
					}	

					/*sp100mi( Gate_SPU, SP_MV_1X, SP_MI_1X, 21, 11 );
					groupgetresults ( results, NUM_SITES );
					msLogResultAll (DSIndex++, results );
					if(fastBin()) return( msSiteStat( MS_ALL ) );*/
					SetSubTestNumber(SubTestNmbr[++DSIndex]);

					//sp100set( Gate_SPU, SP_FV, 1, SP_30V, SP_1A );	//1V above Sx
					sp100set( Gate_SPU, SP_FV, vreg-1, SP_30V, SP_1A );	//1V below Cx (it should be approx Vreg)
					sp100clamp( Gate_SPU, SP_NOCLAMP, SP_NOCLAMP, 10, 10 );//Nick
					lwait(5 MS );

					sp100mi( Gate_SPU, SP_MV_1X, SP_MI_1X, 21, 11 );
					groupgetresults ( results, NUM_SITES );
					msLogResultAll (DSIndex++, results );
					if(fastBin()) return( msSiteStat( MS_ALL ) );
				}
				else
				{
					DSIndex+=2;
					SetSubTestNumber(SubTestNmbr[DSIndex]);
				}
			}
			sp100set( Gate_SPU, SP_OFF, 0.0, SP_30V, SP_1A );	
			sp100clamp( Gate_SPU, SP_NOCLAMP, SP_NOCLAMP, SP_NOCLAMP, SP_NOCLAMP );//Nick
			lwait(1 MS );
			dpinforce("ParallelPins", "0 000000 1", DIG_HI, DIG_LO, MS_ALL );	// Wake	
			lwait(3 MS );
	

		}	// end GHx_output loop
		hcmuxoff( HCMUX_ALL, HCMUX_FS_ALL, HCMUX_WAIT_ON );
		lwait(3 MS ); 

		////////////////////////////////////////
		//	HIGH SIDE (GHx) IL Rising
		////////////////////////////////////////
		for( GHx_output = 0; GHx_output < 3; GHx_output++)
		{
			switch (GHx_output)
			{
				case 0:	
					hcmuxon( MPUH_HCM0_GP, HCMxA_Relay, HCMUX_RESET_ON, HCMUX_WAIT_OFF );	// GHA
					hcmuxon( MPU_HCM1_GP, HCMxA_Relay, HCMUX_RESET_ON, HCMUX_WAIT_ON );		// CA
				break;
				
				case 1:	
					hcmuxon( MPUH_HCM0_GP, HCMxB_Relay, HCMUX_RESET_ON, HCMUX_WAIT_ON );	// GHB
					hcmuxon( MPU_HCM1_GP, HCMxB_Relay, HCMUX_RESET_ON, HCMUX_WAIT_ON );	// CB
				break;
				case 2:	
					hcmuxon( MPUH_HCM0_GP, HCMxC_Relay, HCMUX_RESET_ON, HCMUX_WAIT_ON );	// GHC
					hcmuxon( MPU_HCM1_GP, HCMxC_Relay, HCMUX_RESET_ON, HCMUX_WAIT_ON );	// CC
				break;
			}
			lwait(3 MS );

			for( i_level=1; i_level<16; i_level++ )
			{
				if( i_level == 1 || (i_level == 2 && GetUserSwitch(GP2)) || (i_level == 4 && GetUserSwitch(GP2)) || (i_level == 8 && GetUserSwitch(GP2)) || i_level == 15 )		//reduced measurements for TTR
				{					
					
					FOR_EACH_SITE( site )
					{					//IHR1		//IHF1
						payload[site] = i_level<<5 | 0x01<<1;
					}

					serial_write( CONFIG_9, payload, CUSTOMER_WRITE );

					////Read_Serial( DIAG_0 );
					////Read_Serial( DIAG_1 );
					Read_Serial( DIAG_2 );
					//Read_Serial( DIAG_2 );
					Read_Serial( STATUS );
				
					switch (GHx_output)
					{
						case 0:	
							///////////////////////////////////////////
							//	                         H H H
							//	                         A B C  R
							//	                       E |L|L|L S
							//                         N |A|B|C T
							dpinforce("ParallelPins", "1 000000 1", DIG_HI, DIG_LO, MS_ALL );	// Wake 
							dpinforce("ParallelPins", "1 100000 1", DIG_HI, DIG_LO, MS_ALL );	// Wake 
						break;
					
						case 1:	
							///////////////////////////////////////////
							//	                         H H H
							//	                         A B C  R
							//	                       E |L|L|L S
							//                         N |A|B|C T
							dpinforce("ParallelPins", "1 000000 1", DIG_HI, DIG_LO, MS_ALL );	// Wake				
							dpinforce("ParallelPins", "1 001000 1", DIG_HI, DIG_LO, MS_ALL );	// Wake
							break;
						
						case 2:	
							///////////////////////////////////////////
							//	                         H H H
							//	                         A B C  R
							//	                       E |L|L|L S
							//                         N |A|B|C T
							dpinforce("ParallelPins", "1 000000 1", DIG_HI, DIG_LO, MS_ALL );	// Wake					
							dpinforce("ParallelPins", "1 000010 1", DIG_HI, DIG_LO, MS_ALL );	// Wake	
							break;
					}	
					////Read_Serial( DIAG_0 );
					////Read_Serial( DIAG_1 );
					Read_Serial( DIAG_2 );
					Read_Serial( STATUS );

					/*sp100mi( Gate_SPU, SP_MV_1X, SP_MI_1X, 21, 11 );
					groupgetresults ( results, NUM_SITES );
					msLogResultAll (DSIndex++, results );
					if(fastBin()) return( msSiteStat( MS_ALL ) );*/
					SetSubTestNumber(SubTestNmbr[++DSIndex]);

					//sp100set( Gate_SPU, SP_FV, -1, SP_30V, SP_1A );	//1V below Vreg
					sp100set( Gate_SPU, SP_FV, -1*(vreg-1), SP_30V, SP_1A );	//1V above ground
					sp100clamp( Gate_SPU, SP_NOCLAMP, SP_NOCLAMP, 10, 10 );//Nick
					lwait(5 MS );

					sp100mi( Gate_SPU, SP_MV_1X, SP_MI_1X, 21, 11 );
					groupgetresults ( results, NUM_SITES );

//Meas again when fail
bool again = false;
	FOR_EACH_SITE(site)
	{
		if(results[site].value > 0) again= true;
	}
			if (again == true)
				{	
					Read_Serial( DIAG_0 );
					Read_Serial( DIAG_1 );
					Read_Serial( DIAG_2 );
					Read_Serial( DIAG_2 );
					Read_Serial( STATUS );
				
					switch (GHx_output)
					{
						case 0:	
							///////////////////////////////////////////
							//	                         H H H
							//	                         A B C  R
							//	                       E |L|L|L S
							//                         N |A|B|C T
							dpinforce("ParallelPins", "1 000000 1", DIG_HI, DIG_LO, MS_ALL );	// Wake 
							dpinforce("ParallelPins", "1 100000 1", DIG_HI, DIG_LO, MS_ALL );	// Wake 
						break;
					
						case 1:	
							///////////////////////////////////////////
							//	                         H H H
							//	                         A B C  R
							//	                       E |L|L|L S
							//                         N |A|B|C T
							dpinforce("ParallelPins", "1 000000 1", DIG_HI, DIG_LO, MS_ALL );	// Wake				
							dpinforce("ParallelPins", "1 001000 1", DIG_HI, DIG_LO, MS_ALL );	// Wake
							break;
						
						case 2:	
							///////////////////////////////////////////
							//	                         H H H
							//	                         A B C  R
							//	                       E |L|L|L S
							//                         N |A|B|C T
							dpinforce("ParallelPins", "1 000000 1", DIG_HI, DIG_LO, MS_ALL );	// Wake					
							dpinforce("ParallelPins", "1 000010 1", DIG_HI, DIG_LO, MS_ALL );	// Wake	
							break;
					}	
					Read_Serial( DIAG_0 );
					Read_Serial( DIAG_1 );
					Read_Serial( DIAG_2 );
					Read_Serial( DIAG_2 );
					Read_Serial( STATUS );
					/*sp100mi( Gate_SPU, SP_MV_1X, SP_MI_1X, 21, 11 );
					groupgetresults ( results, NUM_SITES );
					msLogResultAll (DSIndex++, results );
					if(fastBin()) return( msSiteStat( MS_ALL ) );*/
					//SetSubTestNumber(SubTestNmbr[++DSIndex]);

					//sp100set( Gate_SPU, SP_FV, -1*(vreg-1), SP_30V, SP_1A );	//1V above ground
					//lwait(7 MS );
					lwait(3 MS );

					sp100mi( Gate_SPU, SP_MV_1X, SP_MI_1X, 21, 11 );
					groupgetresults ( results, NUM_SITES );

			}
// Try again end

					msLogResultAll (DSIndex++, results );
					if(fastBin()) return( msSiteStat( MS_ALL ) );
				}
				else
				{
					DSIndex+=2;
					SetSubTestNumber(SubTestNmbr[DSIndex]);
				}
			}
			

			sp100set( Gate_SPU, SP_OFF, 0.0, SP_30V, SP_1A );
			sp100clamp( Gate_SPU, SP_NOCLAMP, SP_NOCLAMP, SP_NOCLAMP, SP_NOCLAMP );//Nick

			lwait(1 MS );
			dpinforce("ParallelPins", "0 000000 1", DIG_HI, DIG_LO, MS_ALL );	// Wake	
			lwait(3 MS );
			

			
			if (fastBin()) return( msSiteStat( MS_ALL ) );	
		}	// end GHx_output loop
		hcmuxoff( HCMUX_ALL, HCMUX_FS_ALL, HCMUX_WAIT_ON );


	//}//Vreg loop

	///////////////////////////////////////////
	//	                         H H H
	//	                         A B C  R
	//	                       E |L|L|L S
	//                         N |A|B|C T
	dpinforce("ParallelPins", "0 000000 0", DIG_HI, DIG_LO, MS_ALL );	// Sleep
	lwait(2 MS);
		
	////////////////////////////////////////////////////////
	// Discharge Cx to 0
	////////////////////////////////////////////////////////
	hcmuxoff(MPUH_HCM0_GP, HCMxC_Relay, HCMUX_WAIT_OFF );					// GHC
	hcmuxon( MPU_HCM1_GP, HCMxA_Relay, HCMUX_RESET_OFF, HCMUX_WAIT_OFF );	// CA
	hcmuxon( MPU_HCM1_GP, HCMxB_Relay, HCMUX_RESET_OFF, HCMUX_WAIT_OFF );	// CB
	hcmuxon( MPU_HCM1_GP, HCMxC_Relay, HCMUX_RESET_OFF, HCMUX_WAIT_ON );	// CC
	sp100set(Ref_SPU,SP_FV, 0.0, SP_10V, SP_20MA );
	lwait(1 MS);
	sp100set(Ref_SPU,SP_OFF, 0.0, SP_10V, SP_20UA );
	
	gpropenm (	GPM_MPU_to_GND_or_DIFF_GP,			// Float MPU\HCM lines
				GPM_HCM15_to_H_only_or_H_and_L_GP,
				GPM_HCM13_to_H_only_or_H_and_L_GP );		
	gpropenk(	GPK_SPU2_to_GND_or_DIFF_GP );		// float SPU2
	lwait(3 MS);

	cbitopen(	C49_HCM_to_SX_or_LSSX,
				C38_MPUHL_QMS_to_MTX );	//MPU\QMS to MTX
	lwait(3 MS);

	hcmuxoff( HCMUX_ALL, HCMUX_FS_ALL, HCMUX_WAIT_OFF );

	matoff(MTX_SPU0H_GP,MTX3_MPU88A_L_DIF_HCM_GP, FALSE );
	matoff(MTX_SPU2L_GP,MTX3_MPU88A_L_DIF_HCM_GP, FALSE );
	matoff(MTX_SPU2H_GP,MTX2_MPU88A_H_HCM_GP, FALSE );

	apu12set( APU15_VREG_CP1_GP, APU12_FV, 5.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	lwait(2 MS);
	apu12set( APU15_VREG_CP1_GP, APU12_FV, 0.5, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	lwait(2 MS);	
	
	apu12set(APU15_VREG_CP1_GP, APU12_OFF, 0.0, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );	// VREG


	//sp100setcapload( SPU3_UP4_VBB_S1_GP, SP_FV, 0.0, SP_100V, SP_100MA,2 );
	sp100clamp( SPU3_UP4_VBB_S1_GP , SP_NOCLAMP, SP_NOCLAMP, SP_NOCLAMP, SP_NOCLAMP );
	lwait(1 MS );
	//sp100set (SPU3_UP4_VBB_S1_GP, SP_OFF, 0.0, SP_100V, SP_100MA );

	apu12set( APU_Sx_GP, APU12_OFF, 0.0, APU12_10V, APU12_200MA, APU12_PIN_TO_VI );	//optorelay to ground is not strong enough to hold Sx at ground
	apu12set( APU_LSSX_GP, APU12_OFF, 0.0, APU12_10V, APU12_200MA, APU12_PIN_TO_VI );	//optorelay to ground is not strong enough to hold LSSx at ground

	cbitopen(	C11_2p2UF_to_BLEEDER_or_VREG,
				C2_APU_to_Sx,
				C31_AMP_INPUTS_to_GND_DIV_or_APU,
				C0_APU_to_DIAG_or_CS1P );   
	lwait(3 MS );

	sp100setcapload( SPU3_UP4_VBB_S1_GP, SP_FV, vbb, SP_100V, SP_100MA,2 );
	lwait(5 MS );
	CPP_TT_LOGGING_v2(1, 0, _DSIndex, testName); //stop TestTime Logging
	delete[] testName; testName = NULL; // Good practice to prevent dangling pointers.

    return( msSiteStat( MS_ALL ) ); // Return w/status
} // END_ETS_PRGFLOW_FUNC

#include		"includes.h"

// Test Function: CS_Trim
ETS_PRGFLOW_FUNC CS_Trim( int DSIndex, LPCTSTR TestLabel )
{
	bool			drift_spec_bypass=master_test_bypass;			 // Not for production - debug only, set to false for production
	int _DSIndex = DSIndex;
	char* testName = ConvertTestLabeltoChar(TestLabel);

	CPP_TT_LOGGING_v2(1, 1, _DSIndex,testName); //start TestTime Logging


	//////////////////////////////////////
    // Update test numbering information
    SetTestNumber( TestNmbr[DSIndex] );
    SetSubTestNumber( SubTestNmbr[DSIndex] );

	if (0)        //GetUserSwitch(GP5) )
	{
		lwait(1000 MS);
	}

	if(0)
		return( msSiteStat( MS_ALL ) );
     
	if( stop_on_break )
		lwait(1 );

	RESULTS_STR	VOOS_offset[NUM_SITES],
				vout_1[NUM_SITES],
				vout_2[NUM_SITES],
				vin_1[NUM_SITES],
				vin_2[NUM_SITES],
				cs_input_vid[3][NUM_SITES],
				CS_Pre [ NUM_SITES ];

	double d_cs_input_vid[3][NUM_SITES];//for datalogging cs_input_VID
	char *_testName;//msLogData for VID requires pointer

	int		site,
			qms_in, 
			qms_out, 
			csamp,
			i,
			temp_difference,
			n, o, p ,q,
			MinSite_CS,
			MaxSite_CS,
			CSxP_APU[] = {	APU9_DIAG_CS1P_GP,
							APU16_SAL_CS2P_GP,
							APU21_SDO_CS3P_GP	},
			CSxM_APU[] = {	APU17_STR_CS1M_GP,
							APU20_SDI_CS2M_GP,
							APU18_SCL_CS3M_GP	},
			best_code[NUM_SITES][3],
							//	 0,  1,  2,  3,  4,  5,  6,  7
			code_enable[64] = {  1,  1,  1,  1,  1,  1,  1,  1,		//0-7
								 1,  1,  1,  1,  1,  1,  1,  1,		//8-15
								 1,  1,  1,  1,  1,  1,  1,  1,		//16-23
								 1,  1,  1,	 1,  1,  1,  1,  1,		//24-31
								 1,  1,  1,  1,  1,  1,  1,  1,		//32-39
								 1,  1,  1,  1,  1,  1,  1,  1,		//40-47
								 1,  1,  1,  1,  1,  1,  1,  1,		//48-55
								 1,  1,  1,  1,  1,  1,  1,  1  };	//56-63
			//	The above array is the full simulation minus the redundant steps, the below array only includes the codes that are used. If you need more range, use the above array.
							//	 0,  1,  2,  3,  4,  5,  6,  7
			//code_enable[64] = {  1,  1,  0,  0,  1,  1,  0,  0,		//0-7
			//					 1,  1,  0,  0,  1,  1,  0,  0,		//8-15
			//					 1,  0,  0,  0,  0,  0,  0,  0,		//16-23
			//					 0,  0,  0,  0,  0,  0,  0,  0,		//24-31
			//					 1,  1,  0,  0,  1,  1,  0,  0,		//32-39
			//					 1,  1,  0,  0,  1,  1,  0,  0,		//40-47
			//					 1,  0,  0,  0,  0,  0,  0,  0,		//48-55
			//					 0,  0,  0,  0,  0,  0,  0,  0,  };	//56-63
								

	double	vin,
			vreg=12,
			expected_offset = 2.5,
			expected_gain = 20,
			gain_calc[NUM_SITES][3], 
			gain_calc_from_hot[NUM_SITES][3],
			offset_calc[NUM_SITES][3],
			offset_error[NUM_SITES][3][64],
			offset_error_from_hot[NUM_SITES][3][64],
			//offset_error_from_hot[NUM_SITES][3][64],//changed offset array from '36' to '64'
			least_offset[NUM_SITES],
			vid_1, vid_2,
			mVperDegC[NUM_SITES][3][64],
			best_fit[NUM_SITES][3],
			code_display[NUM_SITES][3],
			VOOS_offset_fromHot[NUM_SITES];

	Min_Site_CS = 9999 ,
	Max_Site_CS = 0;

	unsigned long int	SAO_to_load, SAG_to_load;

	if( location == PACKAGETEST )
	{
		cbitclose(	C1_APU_to_STR_SDI_SCK_or_CS1M_CS2M_CP2 );
	}
	else
	{
		cbitopen(	C1_APU_to_STR_SDI_SCK_or_CS1M_CS2M_CP2 );

	}

	cbitopen(	C31_AMP_INPUTS_to_GND_DIV_or_APU,
				C0_APU_to_DIAG_or_CS1P
				/*C10_CSxM_to_AGND_or_APU*/);
	lwait(3 MS);
		
	cbitclose(	C36_BUFFER_OUTPUT_MUX,
				C26_BUFFER_OUTPUT_MUX);	
	lwait(3 MS);

	if(temperature==ROOM)
	{
		//temp_difference = 150 - 25; //Room DOE
		temp_difference = 152 - 25; //Room DOE
	}
	else {
		//temp_difference = 150 - (-42); //Prod flow Cold trim
		temp_difference = 152 - (-42); //Prod flow Cold trim
	}
	 
	if( (location==PACKAGETEST && temperature!=COLD && limits==FT_LIMITS) ||  	// trim at Hot and Cold FT only (GP9 for Hot and Room Trim DOE)
		force_trim_pass )
	{

		if( location == PACKAGETEST )
		{
			cbitclose(	C6_APU_to_RESET_or_CS1O_and_APU_to_EN_or_CS2O );
			cbitclose(	C23_DPIN_to_K28_or_DIVIDER );
		}
		else
		{
			cbitclose( C6_APU_to_RESET_or_CS1O_and_APU_to_EN_or_CS2O );
		}
		lwait(3 MS);
		cbitclose(	C0_APU_to_DIAG_or_CS1P,					
					C35_APU_to_SAL_or_CS2P,		
					C37_APU_to_SBL_or_CS3O,
					C39_APU_to_SCL_or_CS3M,
					C31_AMP_INPUTS_to_GND_DIV_or_APU,
					C4_APU_to_SDO_or_CS3P);
		lwait(3 MS);
					
		
		
	   
		///////////////////////////////////////////
		//	                         H H H
		//	                         A B C  R
		//	                       E |L|L|L S
		//                         N |A|B|C T
		dpinforce("ParallelPins", "0 000000 0", DIG_HI, DIG_LO, MS_ALL );	// Sleep
		lwait(2 MS);
		
		sp100set(SPU3_UP4_VBB_S1_GP, SP_FV, 0.0, SP_30V, SP_100MA);
		apu12set(APU15_VREG_CP1_GP, APU12_FV, 0.5, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );	// VREG
		lwait(1 MS );
		sp100set(SPU3_UP4_VBB_S1_GP, SP_OFF, 0.0, SP_30V, SP_100MA);
		apu12set(APU15_VREG_CP1_GP, APU12_OFF, 0.0, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );	// VREG
		
		cbitclose( C7_2p2UF_to_BLEEDER_or_VBB, C11_2p2UF_to_BLEEDER_or_VREG );
		lwait(3 MS);

		vin=0.0;
		lwait(3 MS);	// Let relays settle
		apu12set(APU_CSxP_GP, APU12_FV, vin, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
		//apu12set(APU_CSxM_GP, APU12_FV, vin, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );


		////////////////////////////////////////////
		//	Power up
		////////////////////////////////////////////
		sp100set(SPU3_UP4_VBB_S1_GP, SP_FV, VBB_NOM, SP_30V, SP_100MA);
		lwait(1 MS );
		apu12set(APU15_VREG_CP1_GP, APU12_FV, vreg, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );	// VREG

		///////////////////////////////////////////
		//	                         H H H
		//	                         A B C  R
		//	                       E |L|L|L S
		//                         N |A|B|C T
		dpinforce("ParallelPins", "0 000000 1", 5.0, DIG_LO, MS_ALL );	// Wake
		lwait(1 MS );

		FOR_EACH_SITE( site )
		{
			payload[site] = VRG_8V | VPT_PHASE_DEFAULT /*| VIO_setting*/;	//set VIO to CAS level
		}
		serial_write( CONFIG_6, payload, CUSTOMER_WRITE, MCU_NOANALOG );

		lwait(1 MS);

		cbitclose( C21_QMS_MUX, C51_QMS_MUX, C24_QMS_MUX ); //QMS to VOOS
		lwait(3 MS);

		SAG_to_load = 2<<1;	//shift SAG left by 1 bit (bits 3-1 in serial register)		2=Gain of 20
		SAO_to_load = 15<<1;//shift SAG left by 5 bits (bits 8-5 in serial register)	15=offset of 2.5V

		/*FOR_EACH_SITE( site )
		{
			payload[site] = SAO_to_load | SAG_to_load;		
		}
		serial_write( CONFIG_7, payload, CUSTOMER_WRITE );*/
		FOR_EACH_SITE( site )
		{
			payload[site] = SAO_to_load;		
		}
		serial_write( CONFIG_14, payload, CUSTOMER_WRITE );
		
		FOR_EACH_SITE( site )
		{
			payload[site] = SAG_to_load | SAG_to_load<<3 | SAG_to_load<<6 ;		
		}
		serial_write( CONFIG_15, payload, CUSTOMER_WRITE );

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

		//  *** FT to CI Differences ***
		// Added TM write to turn off Cpump
		FOR_EACH_SITE( site )
		{
			payload[site] = VREG_CP_OFF;
		}
		serial_write( TM_R3, payload, TEST_WRITE );

		if(limits == FT_LIMITS)
		{

			FOR_EACH_SITE( site )
			{
				payload[site] = trim_bypass0;	//Enable trim simulations
			}
			serial_write( TM_R10, payload, TEST_WRITE );

			FOR_EACH_SITE( site )
			{
				if( part_data[site].CAS_num == 20222 || part_data[site].CAS_num == 20226 )
					payload[site] = 0x002;	//data to program	//5.0V IO
				else
					payload[site] = 0x000;	//data to program	//3.3V IO
			}
			serial_write( TM_R6, payload, TEST_WRITE );

			
			FOR_EACH_SITE( site )
			{
				payload[site] = part_data[site].OSC_trim<<1 | (part_data[site].VBG_trim & 0x0001)<<8;	//shift left account for parity bit
			}
			serial_write( TM_R4, payload, TEST_WRITE );

			Read_Serial(TM_R25);

			lwait(1 MS);

			FOR_EACH_SITE(site)
			{
				payload[site] = (part_data[site].VBG_trim & 0x0006) | (part_data[site].bias_trim<<3);		// Ibias shift left by 2 bit + parity
			}
			serial_write( TM_R5, payload, TEST_WRITE );
			lwait(1 MS);

		}

		qmsset(QMS2_GP, QMS_5V, QMS_10KHZ );
		//qmsset(QMS2_GP, QMS_2V, QMS_10KHZ );
		//qmspedestal( QMS2_GP, QMS_PED_ON, 1.9, QMS_0p9X );	//-0.1V to 3.9V Range of QMS
		lwait(3 MS );
		//qmsmv( QMS2_GP, QMS_OFFSET12, 126, 5 );
		qmsmv( QMS2_GP, QMS_HIPREC, 500, 13 );

		groupgetresults( VOOS_offset, NUM_SITES );
		groupgetresults( CS_Pre, NUM_SITES );
		msScaleDataAll( 1E3, VOOS_offset, NUM_SITES );
		msScaleDataAll( 1E3, CS_Pre, NUM_SITES );
		msLogResultAll(DSIndex++, VOOS_offset );	
		if(fastBin()) return( msSiteStat( MS_ALL ) ); 
////////////////////////////////////////////////////////////////////////////////////////////
///////////////////     Lessons Learned: Site RTM - Site Shift Alarm    ///////////////////
////////////////////////////////////////////////////////////////////////////////////////////



	if ((location==PACKAGETEST && temperature==HOT && limits==FT_LIMITS  ) ||  (location==PACKAGETEST && temperature==ROOM && limits==FT_LIMITS  )	)
	
	{
		FOR_EACH_SITE(site)
			{
				if ( CS_Pre[site].value < 2880 && CS_Pre[site].value > 2118 )// 
				{
						if(site == 0) arr_CS [0][v1] = CS_Pre[0].value;
						if(site == 1) arr_CS [1][v2] = CS_Pre[1].value; 
						if(site == 2) arr_CS [2][v3] = CS_Pre[2].value; 
						if(site == 3) arr_CS [3][v4] = CS_Pre[3].value; 

						iteration_CS[site]++;
						
							if(site == 0) v1++;
							if(site == 1) v2++;
							if(site == 2) v3++;
							if(site == 3) v4++;
							
						if (iteration_CS[site] > loopSiteRTM)
								{
								if(site == 0)
								{for (n= 0; n<loopSiteRTM; n++)
								{
								step_val_CS [0].value += arr_CS [0][n]; //init CS_PRE Room, for math of shift site, retest every 200
								ave_step_CS [0] .value = step_val_CS [0].value/loopSiteRTM; //average CS_PRE Room, for math of shift site, retest every 200
								}}
				
								if(site == 1)
								{for (o= 0; o<loopSiteRTM; o++)
								{
								step_val_CS[1].value += arr_CS[1][o]; //init CS_PRE Room, for math of shift site, retest every 200
								ave_step_CS [1].value = step_val_CS [1].value/loopSiteRTM; //average CS_PRE Room, for math of shift site, retest every 200
								}}

								if(site == 2)
								{for (p= 0; p<loopSiteRTM; p++)
								{
								step_val_CS [2].value += arr_CS [2][p]; //init CS_PRE Room, for math of shift site, retest every 200
								ave_step_CS [2].value = step_val_CS [2].value/loopSiteRTM; //average CS_PRE Room, for math of shift site, retest every 200
								}}

								if(site == 3)
								{for (q= 0; q<loopSiteRTM; q++)
								{
								step_val_CS [3].value += arr_CS [3][q]; //init CS_PRE Room, for math of shift site, retest every 200
								ave_step_CS [3].value = step_val_CS[3].value/loopSiteRTM; //average CS_PRE Room, for math of shift site, retest every 200
								}}
			
								if (v1 == loopSiteRTM) v1 = 0;
								if (v2 == loopSiteRTM) v2 = 0;
								if (v3 == loopSiteRTM) v3 = 0;
								if (v4 == loopSiteRTM) v4 = 0;


							if(ave_step_CS [site].value < Min_Site_CS )
								{
								Min_Site_CS = ave_step_CS [site].value;
								if (site == 0) MinSite_CS  = 1;
								if (site == 1) MinSite_CS  = 2;
								if (site == 2) MinSite_CS  = 3;
								if (site == 3) MinSite_CS  = 4;
				
								}
							if(ave_step_CS [site].value > Max_Site_CS )
								{
								Max_Site_CS  = ave_step_CS [site].value;
								if (site == 0) MaxSite_CS  = 1;
								if (site == 1) MaxSite_CS  = 2;
								if (site == 2) MaxSite_CS  = 3;
								if (site == 3) MaxSite_CS  = 4;
					
								}
		
							Shift_Site_CS  = (Max_Site_CS  - Min_Site_CS );

							if(site ==0)	step_val_CS [0].value = 0;
							if(site ==1)	step_val_CS [1].value = 0;
							if(site ==2)	step_val_CS [2].value = 0;
							if(site ==3)	step_val_CS [3].value = 0;
						}
						

					if (Shift_Site_CS > 20 ) // 4.5mV per perfomance on bad contact socket validation
					{
						etsMessageBox("CALL THE ATTENTION OF TPE/MPE!!! SITE TO SITE SHIFT HAS BEEN DETECTED [CS_PRE], Please perform setup validation [e.g Contact/Tester Resource Diag/Cal]. Thank you!",MB_OK);
					}
				}


			}	
		}

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


		cbitopen( C21_QMS_MUX, C51_QMS_MUX, C24_QMS_MUX );
		lwait(3 MS);

		// Disable calibration for trim code selection
		FOR_EACH_SITE( site )
		{
			payload[site] = (tm_ENFORCE_0 | tm_ENFORCE_1 | tm_ENFORCE_2) & 0x380;   //td_FORCEVAL[] = 0
		}
		serial_write( TM_R21, payload, TEST_WRITE );

		if( location == PACKAGETEST )
		{
			cbitclose(	C1_APU_to_STR_SDI_SCK_or_CS1M_CS2M_CP2 );
		}

		cbitclose(  C18_CS1M_CS2M_to_NC_or_DGS, C19_CS3M_to_NC_or_DGS );
		lwait(3 MS);
	
		qmsset(QMS2_GP, QMS_OFF, QMS_10KHZ );
		//qmspedestal( QMS2_GP, QMS_PED_OFF, 1.9, QMS_0p9X );	//-0.1V to 3.9V Range of QMS
	
		for( csamp = 0; csamp<3; csamp++ )
		{
			SAG_to_load = 2<<1;	//shift SAG left by 1 bit (bits 3-1 in serial register)		2=Gain of 20
			SAO_to_load = 15<<1;//shift SAG left by 5 bits (bits 8-5 in serial register)	15=offset of 2.5V

			FOR_EACH_SITE( site )
			{
				least_offset[site] = 100;
			}

			FOR_EACH_SITE( site )
			{
				payload[site] = SAO_to_load;		
			}
			serial_write( CONFIG_14, payload, CUSTOMER_WRITE );
			
			FOR_EACH_SITE( site )
			{
				payload[site] = SAG_to_load | SAG_to_load<<3 | SAG_to_load<<6 ;		
			}
			serial_write( CONFIG_15, payload, CUSTOMER_WRITE );
			
			//FOR_EACH_SITE( site )
			//{
			//	payload[site] = 0x0;	//sets td_FORCEVAL to 0
			//}
			//serial_write( TM_R21, payload, TEST_WRITE );

			FOR_EACH_SITE( site )
			{
				payload[site] = (tm_ENFORCE_0 | tm_ENFORCE_1 | tm_ENFORCE_2) & 0x380;	//turns off the auto cal
			}
			serial_write( TM_R24, payload, TEST_WRITE );


			FOR_EACH_SITE( site )
			{
				payload[site] = trim_bypass0;	//Enable trim simulations
			}
			serial_write( TM_R10, payload, TEST_WRITE );

			FOR_EACH_SITE( site )
			{
				payload[site] = part_data[site].OSC_trim<<1 | (part_data[site].VBG_trim & 0x0001)<<8;	//shift left account for parity bit
			}
			serial_write( TM_R4, payload, TEST_WRITE );

			FOR_EACH_SITE(site)
			{
				payload[site] = (part_data[site].VBG_trim & 0x0006) | (part_data[site].bias_trim<<3);		// Ibias shift left by 2 bit + parity
			}
			serial_write( TM_R5, payload, TEST_WRITE );


			FOR_EACH_SITE( site )
			{
				if( part_data[site].CAS_num == 20222 || part_data[site].CAS_num == 20226 )
					payload[site] = 0x002;	//data to program	//5.0V IO
				else
					payload[site] = 0x000;	//data to program	//3.3V IO
			}
			serial_write( TM_R6, payload, TEST_WRITE );
			
			//FOR_EACH_SITE( site )
			//{
			//	payload[site] = 0;
			//}
			//serial_write( TM_R5, payload, TEST_WRITE );


			////////##VID Measurement##
			////////input offset measurement through CSP-CSM -feb26'2025
			if (csamp == 0 )	{cbitclose(C29_QMSH_L_to_MUX_or_CS1); gprclosek(GPK_QMS2_to_GND_or_DIFF_GP); }
			if (csamp == 1 )	{cbitclose(C32_QMSH_L_to_MUX_or_CS2); gprclosek(GPK_QMS2_to_GND_or_DIFF_GP); }
			if (csamp == 2 )	{cbitclose(C27_QMSH_L_to_MUX_or_CS3); gprclosek(GPK_QMS0_to_GND_or_DIFF_GP); } 
			lwait(3 MS );

			qmsset(QMS0_GP, QMS_0p5V, QMS_10KHZ );
			qmsset(QMS2_GP, QMS_0p5V, QMS_10KHZ );
			lwait(3 MS );

			//////if (csamp == 0 || csamp == 1 ) qmsmv( QMS2_GP, QMS_HIPREC, 500, 10 );	
			//////if (csamp == 2 ) qmsmv( QMS0_GP, QMS_HIPREC, 500, 10 );	
			//////groupgetresults(cs_input_vid[csamp], NUM_SITES);

			qmsset(QMS0_GP, QMS_5V, QMS_10KHZ );
			qmsset(QMS2_GP, QMS_5V, QMS_10KHZ );

			//////
			////////if (csamp == 0 )	{cbitopen(C29_QMSH_L_to_MUX_or_CS1); gpropenk(GPK_QMS2_to_GND_or_DIFF_GP); } //transferred cleanup to after Gain Test
			////////if (csamp == 1 )	{cbitopen(C32_QMSH_L_to_MUX_or_CS2); gpropenk(GPK_QMS2_to_GND_or_DIFF_GP); } //transferred cleanup to after Gain Test
			////////if (csamp == 2 )	{cbitopen(C27_QMSH_L_to_MUX_or_CS3); gpropenk(GPK_QMS0_to_GND_or_DIFF_GP); }  //transferred cleanup to after Gain Test
			////////lwait(3 MS );
			////////##VID Measurement End##

			switch( csamp )
			{
				case 0:
					qms_in = QMS2_GP;
					qms_out = QMS0_GP;

					qmsset(qms_out, QMS_5V, QMS_10KHZ );
					qmsset(qms_in, QMS_0p5V, QMS_10KHZ );

					//gprclosek( GPK_QMS2_to_GND_or_DIFF_GP );		//float the QMS across the input
					//lwait(3 MS);

					cbitclose( C20_QMS_MUX );
					lwait(3 MS);

					break;
			
				case 1:
					qms_in = QMS2_GP;
					qms_out = QMS0_GP;

					qmsset(qms_out, QMS_5V, QMS_10KHZ );
					qmsset(qms_in, QMS_0p5V, QMS_10KHZ );

					cbitopen( C29_QMSH_L_to_MUX_or_CS1 );
					cbitclose( C21_QMS_MUX );
					lwait(3 MS);

					break;
				case 2:
					qms_in = QMS0_GP;
					qms_out = QMS2_GP;
		
					qmsset(qms_out, QMS_5V, QMS_10KHZ );
					qmsset(qms_in, QMS_0p5V, QMS_10KHZ );				

					gpropenk( GPK_QMS2_to_GND_or_DIFF_GP );			//Ground the QMS on the output
					lwait(3 MS);

					cbitopen( C32_QMSH_L_to_MUX_or_CS2, C21_QMS_MUX );
					lwait(3 MS);
				
					FOR_EACH_SITE( site )
					{
						payload[site] = trim_bypass0 | trim_bypass1| trim_bypass2 | trim_bypass3;	//Enable trim simulations
					}
					serial_write( TM_R10, payload, TEST_WRITE );

					FOR_EACH_SITE( site )
					{
						payload[site] = 0;
					}
					serial_write( TM_R4, payload, TEST_WRITE );

					FOR_EACH_SITE( site )
					{
						payload[site] = 0;	
					}
					serial_write( TM_R5, payload, TEST_WRITE );

					break;
			}

			lwait(2 MS );
			vid_1 = (1 - expected_offset)/expected_gain + vin;	//voltage to get 1V on output		add in CxM voltage
			vid_2 = (4 - expected_offset)/expected_gain + vin;	//voltage to get 4V on output		add in CxM voltage
					
			apu12set(CSxP_APU[csamp], APU12_FV, vid_1, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
			//apu12set(CSxP_APU[csamp], APU12_FV, vid_1, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
			lwait(1 MS );
			
			qmsmv( qms_out, QMS_HIPREC, 200, 13 );
			groupgetresults(vout_1, NUM_SITES);
			
			
			qmsmv( qms_in, QMS_HIPREC, 200, 13 );
			groupgetresults(vin_1, NUM_SITES);
					
			 apu12set(CSxP_APU[csamp], APU12_FV, vid_2, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
			//apu12set(CSxP_APU[csamp], APU12_FV, vid_2, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
			lwait(1 MS );
			
			qmsmv( qms_out, QMS_HIPREC, 200, 13 );
			groupgetresults(vout_2, NUM_SITES);
			
			qmsmv( qms_in, QMS_HIPREC, 200, 13 );
			groupgetresults(vin_2, NUM_SITES);

			apu12set(CSxP_APU[csamp], APU12_FV, vid_1, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );	//setup for simulations
			//apu12set(APU_CSxM_GP, APU12_FV, vin, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
		
			FOR_EACH_SITE( site )
			{
				gain_calc[site][csamp] = ( vout_2[site].value - vout_1[site].value ) / ( vin_2[site].value - vin_1[site].value );	
				//offset_calc[site][csamp] = vout_1[site].value - vin_1[site].value*gain_calc[site][csamp];

				//offset_calc[site][csamp] *= 1E3; //mV
				
				//offset_error[site][csamp][0] = offset_calc[site][csamp] - VOOS_offset[site].value;

			}
			
			msLogResultAll(DSIndex++, vout_1 );
			msLogResultAll(DSIndex++, vout_2 );
			
			FOR_EACH_SITE( site )
			{
				//msLogResult( site, DSIndex, offset_calc[site][csamp] );
				msLogResult( site, DSIndex/*+1*/, gain_calc[site][csamp] );
				//msLogResult( site, DSIndex+2, offset_error[site][csamp][0] );
			}
			DSIndex+=1;
			if(fastBin()) return( msSiteStat( MS_ALL ) ); 
	
			if (csamp == 0 )	{cbitopen(C29_QMSH_L_to_MUX_or_CS1); gpropenk(GPK_QMS2_to_GND_or_DIFF_GP); }
			if (csamp == 1 )	{cbitopen(C32_QMSH_L_to_MUX_or_CS2); gpropenk(GPK_QMS2_to_GND_or_DIFF_GP); }
			if (csamp == 2 )	{cbitopen(C27_QMSH_L_to_MUX_or_CS3); gpropenk(GPK_QMS0_to_GND_or_DIFF_GP); } 
			lwait(3 MS );
			//////
			apu12set(CSxP_APU[csamp], APU12_OFF, vid_1, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );	//setup for simulations
			cbitopen( C31_AMP_INPUTS_to_GND_DIV_or_APU );
			lwait(3 MS);

			if( csamp == 0 || csamp == 1 || csamp == 2)
			{
				SAG_to_load = 0<<1;	//shift SAG left by 1 bit (bits 3-1 in serial register)		0=Gain of 10	- this reduces noise on CSxO
				SAO_to_load = 15<<1;//shift SAG left by 5 bits (bits 8-5 in serial register)	15=offset of 2.5V

				/*FOR_EACH_SITE( site )
				{
					payload[site] = SAO_to_load | SAG_to_load;		
				}
				serial_write( CONFIG_7, payload, CUSTOMER_WRITE );*/
				FOR_EACH_SITE( site )
				{
					payload[site] = SAO_to_load;		
				}
				serial_write( CONFIG_14, payload, CUSTOMER_WRITE );
				
				FOR_EACH_SITE( site )
				{
					payload[site] = SAG_to_load | SAG_to_load<<3 | SAG_to_load<<6 ;		
				}
				serial_write( CONFIG_15, payload, CUSTOMER_WRITE );


				//##VID Measurement##
				cbitopen(C18_CS1M_CS2M_to_NC_or_DGS, C19_CS3M_to_NC_or_DGS);			//VID FIX  START- gsy 1/16
				cbitclose(C10_CSxM_to_AGND_or_APU);

				//input offset measurement through CSP-CSM -feb26'2025
				if (csamp == 0 )	{cbitclose(C29_QMSH_L_to_MUX_or_CS1); gprclosek(GPK_QMS2_to_GND_or_DIFF_GP); }
				if (csamp == 1 )	{cbitclose(C32_QMSH_L_to_MUX_or_CS2); gprclosek(GPK_QMS2_to_GND_or_DIFF_GP); }
				if (csamp == 2 )	{cbitclose(C27_QMSH_L_to_MUX_or_CS3); gprclosek(GPK_QMS0_to_GND_or_DIFF_GP); } 
				lwait(3 MS );

				qmsset(QMS0_GP, QMS_0p5V, QMS_10KHZ );
				qmsset(QMS2_GP, QMS_0p5V, QMS_10KHZ );
				lwait(3 MS );

				if (csamp == 0 || csamp == 1 ) qmsmv( QMS2_GP, QMS_HIPREC, 1000, 10 );	
				if (csamp == 2 ) qmsmv( QMS0_GP, QMS_HIPREC, 1000, 10 );	
				groupgetresults(cs_input_vid[csamp], NUM_SITES);

				qmsset(QMS0_GP, QMS_5V, QMS_10KHZ );
				qmsset(QMS2_GP, QMS_5V, QMS_10KHZ );

				
				if (csamp == 0 )	{cbitopen(C29_QMSH_L_to_MUX_or_CS1); gpropenk(GPK_QMS2_to_GND_or_DIFF_GP); } //transferred cleanup to after Gain Test
				if (csamp == 1 )	{cbitopen(C32_QMSH_L_to_MUX_or_CS2); gpropenk(GPK_QMS2_to_GND_or_DIFF_GP); } //transferred cleanup to after Gain Test
				if (csamp == 2 )	{cbitopen(C27_QMSH_L_to_MUX_or_CS3); gpropenk(GPK_QMS0_to_GND_or_DIFF_GP); }  //transferred cleanup to after Gain Test
				lwait(3 MS );

				cbitclose(C18_CS1M_CS2M_to_NC_or_DGS, C19_CS3M_to_NC_or_DGS);			//VID FIX END - gsy 1/16
				cbitopen(C10_CSxM_to_AGND_or_APU);

				//##VID Measurement End##


				for( i=0; i<64; i++ )
				{

					if( code_enable[i] )
					{
						switch( csamp )
						{
							case 0:	//CS1

								FOR_EACH_SITE( site )
								{
									payload[site] = trim_bypass0;	//Enable trim simulations
								}
								serial_write( TM_R10, payload, TEST_WRITE );

								FOR_EACH_SITE( site )
								{
									if( part_data[site].CAS_num == 20222 || part_data[site].CAS_num == 20226 )
										payload[site] = 0x002;	//data to program	//5.0V IO
									else
										payload[site] = 0x000;	//data to program	//3.3V IO
								}
								serial_write( TM_R6, payload, TEST_WRITE );

								
								FOR_EACH_SITE( site )
								{
									payload[site] = part_data[site].OSC_trim<<1 | (part_data[site].VBG_trim & 0x0001)<<8;	//shift left account for parity bit
								}
								serial_write( TM_R4, payload, TEST_WRITE );

								Read_Serial(TM_R25);

								lwait(1 MS);

								FOR_EACH_SITE(site)
								{
									payload[site] = (part_data[site].VBG_trim & 0x0006) | (part_data[site].bias_trim<<3);		// Ibias shift left by 2 bit + parity
								}
								serial_write( TM_R5, payload, TEST_WRITE );
								lwait(1 MS);

								FOR_EACH_SITE( site )
								{
									payload[site] = trim_bypass1;	//Enable trim simulations
								}
								serial_write( TM_R10, payload, TEST_WRITE );
								lwait(1 MS);

								FOR_EACH_SITE( site )
								{
									payload[site] = i<<1;	//add 1 for parity bit
								}
								serial_write( TM_R4, payload, TEST_WRITE );
			
								lwait(3 MS);
							break;

							case 1:

								FOR_EACH_SITE( site )
								{
									payload[site] = trim_bypass0;	//Enable trim simulations
								}
								serial_write( TM_R10, payload, TEST_WRITE );
								lwait(1 MS);

								FOR_EACH_SITE( site )
								{
									if( part_data[site].CAS_num == 20222 || part_data[site].CAS_num == 20226 )
										payload[site] = 0x002;	//data to program	//5.0V IO
									else
										payload[site] = 0x000;	//data to program	//3.3V IO
								}
								serial_write( TM_R6, payload, TEST_WRITE );
								lwait(1 MS);
				
								FOR_EACH_SITE( site )
								{
									payload[site] = part_data[site].OSC_trim<<1 | (part_data[site].VBG_trim & 0x0001)<<8;	//shift left account for parity bit
								}
								serial_write( TM_R4, payload, TEST_WRITE );
								lwait(1 MS);

								FOR_EACH_SITE(site)
								{
									payload[site] = (part_data[site].VBG_trim & 0x0006) | (part_data[site].bias_trim<<3);		// Ibias shift left by 2 bit + parity
								}
								serial_write( TM_R5, payload, TEST_WRITE );
								lwait(1 MS);

								FOR_EACH_SITE( site )
								{
									payload[site] = trim_bypass1;	//Enable trim simulations
								}
								serial_write( TM_R10, payload, TEST_WRITE );
								lwait(1 MS);

								FOR_EACH_SITE( site )
								{
									payload[site] = (i & 0x3) << 7;	//add 1 for parity bit
								}
								serial_write( TM_R4, payload, TEST_WRITE );
								lwait(1 MS);

								FOR_EACH_SITE( site )
								{
									payload[site] = ((i & 0x3C)>>2) << 1;	//add 1 for parity bit
								}
								serial_write( TM_R5, payload, TEST_WRITE );	
								lwait(1 MS);							

							break;

							case 2:
								FOR_EACH_SITE( site )
								{
									payload[site] = trim_bypass0;	//Enable trim simulations
								}
								serial_write( TM_R10, payload, TEST_WRITE );
								lwait(1 MS);

								FOR_EACH_SITE( site )
								{
									if( part_data[site].CAS_num == 20222 || part_data[site].CAS_num == 20226 )
										payload[site] = 0x002;	//data to program	//5.0V IO
									else
										payload[site] = 0x000;	//data to program	//3.3V IO
								}
								serial_write( TM_R6, payload, TEST_WRITE );
								lwait(1 MS);
				
								FOR_EACH_SITE( site )
								{
									payload[site] = part_data[site].OSC_trim<<1 | (part_data[site].VBG_trim & 0x0001)<<8;	//shift left account for parity bit
								}
								serial_write( TM_R4, payload, TEST_WRITE );
								lwait(1 MS);

								FOR_EACH_SITE(site)
								{
									payload[site] = (part_data[site].VBG_trim & 0x0006) | (part_data[site].bias_trim<<3);		// Ibias shift left by 2 bit + parity
								}
								serial_write( TM_R5, payload, TEST_WRITE );
								lwait(1 MS);
								FOR_EACH_SITE( site )
								{
									payload[site] = trim_bypass1;	//Enable trim simulations
								}
								serial_write( TM_R10, payload, TEST_WRITE );
								lwait(1 MS);

								FOR_EACH_SITE( site )
								{
									payload[site] = (i&0x0F)<<5;	//lower 4 bits in positions 8:5
								}
								serial_write( TM_R5, payload, TEST_WRITE );
								lwait(1 MS);

								FOR_EACH_SITE( site )
								{
									payload[site] = ((i&0x30)>>4)<<1;	//upper 2 bits in positions 2:1
								}
								serial_write( TM_R6, payload, TEST_WRITE );
								lwait(1 MS);
							break;
						}
	
						lwait(2 MS );

						qmsmv( qms_out, QMS_HIPREC, 200, 13 );	//126, 5
						groupgetresults(vout_1, NUM_SITES);

						/*qmsmv( qms_in, QMS_HIPREC, 126, 5 );
						groupgetresults(vin_1, NUM_SITES);*/

						//FOR_EACH_SITE( site )
						//	vout_1[site].value -= cs_input_vid[csamp][site].value * gain_calc[site][csamp];

						FOR_EACH_SITE( site )
							vout_1[site].value -= cs_input_vid[csamp][site].value * 10;//SAG =0 Gain of 10, subtract measured vid from vout
						
						FOR_EACH_SITE( site )
						{
							offset_calc[site][csamp] = vout_1[site].value /*- vin_1[site].value*gain_calc[site][csamp]*/;
							//offset_calc[site][csamp] = vout_1[site].value - cs_input_vid[csamp][site].value*gain_calc[site][csamp]; //added to prepare for Input VID
							offset_calc[site][csamp] *= 1E3; //mV
							offset_error[site][csamp][i] = offset_calc[site][csamp] - VOOS_offset[site].value;

							msLogResult( site, DSIndex,		offset_calc[site][csamp] );
							msLogResult( site, DSIndex+1,	offset_error[site][csamp][i] );

							if( GetUserSwitch(GP1) )
							{
								if(fabs( offset_error[site][csamp][i] ) < fabs( least_offset[site] ))
								{
									least_offset[site] = offset_error[site][csamp][i];
									best_code[site][csamp] = i;
								}
							}

						}
						DSIndex+=2;

					}
					else
					{
						FOR_EACH_SITE( site )
						{
							if(temperature == HOT )
								offset_error[site][csamp][i] = 99;	//not measured
							else
								offset_error[site][csamp][i] = -99;	//not measured

							if( i==2 && csamp==0)
								offset_error[site][csamp][i] = VOOS_offset[site].value;
						}

						DSIndex+=2;
						SetSubTestNumber(SubTestNmbr[DSIndex]);

					}
				}
			}
			else
			{
				DSIndex+=126;
				SetSubTestNumber(SubTestNmbr[DSIndex]);
			}
			
			apu12set(CSxP_APU[csamp], APU12_FV, vin, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );	//setup for simulations
			cbitclose( C31_AMP_INPUTS_to_GND_DIV_or_APU );
			lwait(3 MS);

			apu12set(APU_CSxP_GP, APU12_FV, vin, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
			//apu12set(APU_CSxM_GP, APU12_FV, vin, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );

		}//end of csamp loop

		if( GetUserSwitch(GP1) )
		{
			FOR_EACH_SITE(site)
			{
				part_data[site].CS1TCT_trim		= best_code[site][0];
				part_data[site].CS2TCT_trim		= best_code[site][1];
				part_data[site].CS3TCT_trim		= best_code[site][2];			
			}
		}

		if ( temperature==HOT || temperature==ROOM ) 	//Write Data and Burn SN only at HOT
		{
			//append_data_to_file( offset_error );
			//burn_Serial( DSIndex );	//x, y, lot, and wafer are programmed already
			DSIndex+=2;
			SetSubTestNumber(SubTestNmbr[DSIndex]);
			
			//send_data_to_database( offset_error, gain_calc );
			
		}
		else
		{
			DSIndex+=2;
			SetSubTestNumber(SubTestNmbr[DSIndex]);
		}

		if( temperature == ROOM ) //Measure drift at Room
		{
			DSIndex+=33;
			SetSubTestNumber(SubTestNmbr[DSIndex]);			

			tdc_get_data_from_database( offset_error_from_hot, gain_calc_from_hot, VOOS_offset_fromHot );

			FOR_EACH_SITE( site )
			{
				for( csamp = 0; csamp<3; csamp++ )
				{
					for( i=0; i<64; i++ )
					{
						if( code_enable[i] )
						{
							mVperDegC[site][csamp][i] = ((offset_error[site][csamp][i]/10) - (offset_error_from_hot[site][csamp][i]/10))/temp_difference;	//divide by gain then 194 degrees (150 to -40)
						
							if( i==0 )
							{
								best_code[site][csamp] = i;
								best_fit[site][csamp] = mVperDegC[site][csamp][i];
							}
							else if( fabs( best_fit[site][csamp] ) > fabs(mVperDegC[site][csamp][i]) )
							{
								best_code[site][csamp] = i;
								best_fit[site][csamp] = mVperDegC[site][csamp][i];
							}
						}
						/*else if (i == 2 && csamp == 0)
						{
							VOOS_offset_fromHot[site] = offset_error_from_hot[site][0][2];

						}*/
					}
				}
				
				for( csamp = 0; csamp<3; csamp++ )
				{
					if( best_code[site][csamp] == 0 )
						code_display[site][csamp] = 0.1;
					else if( best_code[site][csamp] == 32 )
						code_display[site][csamp] = -0.1;
					else if( best_code[site][csamp] < 32 )
						code_display[site][csamp] = best_code[site][csamp];
					else
						code_display[site][csamp] = best_code[site][csamp]*-1 + 32;
				
					if(!drift_spec_bypass)
					{
						msLogResult( site, DSIndex+csamp*10, code_display[site][csamp] );
						msLogResult( site, DSIndex+csamp*10+1, offset_error_from_hot[site][csamp][best_code[site][csamp]] );	//output offset Hot
						msLogResult( site, DSIndex+csamp*10+2, offset_error[site][csamp][best_code[site][csamp]] );	//output offset Cold
						msLogResult( site, DSIndex+csamp*10+3, best_fit[site][csamp] );	//output offset
						msLogResult( site, DSIndex+csamp*10+4, offset_error_from_hot[site][csamp][best_code[site][csamp]]/10 );	//Vios (hot)
						msLogResult( site, DSIndex+csamp*10+5, offset_error[site][csamp][best_code[site][csamp]]/10 );	//Vios (cold)
						msLogResult( site, DSIndex+csamp*10+6, best_fit[site][csamp]*1E3 );	//Vios delta in uV/degC
						msLogResult( site, DSIndex+csamp*10+7, gain_calc_from_hot[site][csamp] );
						msLogResult( site, DSIndex+csamp*10+8, gain_calc[site][csamp] );
						msLogResult( site, DSIndex+csamp*10+9, (gain_calc_from_hot[site][csamp] - gain_calc[site][csamp])/gain_calc[site][csamp] * 1000000 / temp_difference ); //convert to ppm/degC
					}

				}
				msLogResult(site, DSIndex+30, VOOS_offset[site].value-2500 );	//mV
				if(!drift_spec_bypass)
				{
					msLogResult(site, DSIndex+31, (VOOS_offset_fromHot[site]-2.500) );	//mV
					msLogResult(site, DSIndex+32, ((VOOS_offset_fromHot[site]-2.500) - (VOOS_offset[site].value-2.500)) / temp_difference );	//uV
				}
				//msLogResult(site, DSIndex+31, VOOS_offset_fromHot[site]-2500 );	//mV
				//msLogResult(site, DSIndex+32, (VOOS_offset_fromHot[site]*1E3 - VOOS_offset[site].value*1E3) / temp_difference );	//uV
				

				part_data[site].CS1TCT_code = best_code[site][0];
				part_data[site].CS2TCT_code = best_code[site][1];
				part_data[site].CS3TCT_code = best_code[site][2];

				part_data[site].CS1TCT_trim		= best_code[site][0];
				part_data[site].CS2TCT_trim		= best_code[site][1];
				/*part_data[site].CS2TCT_trim_R9	= best_code[site][1]&0x03;
				part_data[site].CS2TCT_trim_R10	= best_code[site][1]&0x3C;*/
				part_data[site].CS3TCT_trim		= best_code[site][2];
		
			}
			DSIndex+=30;

		}
		else
		{
			DSIndex+=30;
			SetSubTestNumber(SubTestNmbr[DSIndex]);
		}
		
		///////////////////////////////////////////
		//	                         H H H
		//	                         A B C  R
		//	                       E |L|L|L S
		//                         N |A|B|C T
		dpinforce("ParallelPins", "0 000000 0", DIG_HI, DIG_LO, MS_ALL );	// Sleep
		lwait(2 MS);

		apu12set(APU_CSxP_GP, APU12_OFF, vin, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
		//apu12set(APU_CSxM_GP, APU12_OFF, vin, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );

		apu12set( APU15_VREG_CP1_GP, APU12_FV, 5.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
		lwait(2 MS);
		apu12set( APU15_VREG_CP1_GP, APU12_FV, 0.5, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
		lwait(2 MS);		
		
		apu12set(APU15_VREG_CP1_GP, APU12_OFF, vreg, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );	// VREG

		gpropenk(	GPK_QMS2_to_GND_or_DIFF_GP,			
					GPK_QMS0_to_GND_or_DIFF_GP );	
		lwait(3 MS);

		if( location == PACKAGETEST )
		{
			cbitopen(	C23_DPIN_to_K28_or_DIVIDER );
		}
	
		cbitopen(	C6_APU_to_RESET_or_CS1O_and_APU_to_EN_or_CS2O,
					C0_APU_to_DIAG_or_CS1P,				
					C35_APU_to_SAL_or_CS2P,		
					C37_APU_to_SBL_or_CS3O,
					C39_APU_to_SCL_or_CS3M,
					C31_AMP_INPUTS_to_GND_DIV_or_APU,
					C32_QMSH_L_to_MUX_or_CS2,
					C21_QMS_MUX,
					C27_QMSH_L_to_MUX_or_CS3,
					C29_QMSH_L_to_MUX_or_CS1,
					C20_QMS_MUX,
					C32_QMSH_L_to_MUX_or_CS2, 
					C21_QMS_MUX,
					C18_CS1M_CS2M_to_NC_or_DGS, 
					C19_CS3M_to_NC_or_DGS );
		lwait(3 MS);

		sp100set(SPU3_UP4_VBB_S1_GP, SP_FV, 0.0, SP_30V, SP_100MA);

		cbitopen( C7_2p2UF_to_BLEEDER_or_VBB, C11_2p2UF_to_BLEEDER_or_VREG );
		lwait(3 MS);


		qmsset(qms_out, QMS_OFF, QMS_10KHZ );
		qmsset(qms_in, QMS_OFF, QMS_10KHZ );		
	} //End of if ((location==PACKAGETEST && temperature!=ROOM && limits==FT_LIMITS) || (location==PACKAGETEST && temperature==HOT && limits==CI_LIMITS)) 	
	else if( temperature == COLD || temperature == ROOM)
	{
		cbitclose(	C6_APU_to_RESET_or_CS1O_and_APU_to_EN_or_CS2O );
		cbitclose(	C23_DPIN_to_K28_or_DIVIDER );
		lwait(3 MS);
		cbitclose(	C0_APU_to_DIAG_or_CS1P,					
					C35_APU_to_SAL_or_CS2P,		
					C37_APU_to_SBL_or_CS3O,
					C39_APU_to_SCL_or_CS3M,
					C31_AMP_INPUTS_to_GND_DIV_or_APU,
					C4_APU_to_SDO_or_CS3P );	

		lwait(3 MS );
	   
		///////////////////////////////////////////
		//	                         H H H
		//	                         A B C  R
		//	                       E |L|L|L S
		//                         N |A|B|C T
		dpinforce("ParallelPins", "0 000000 0", DIG_HI, DIG_LO, MS_ALL );	// Sleep
		lwait(2 MS);
		
		sp100set(SPU3_UP4_VBB_S1_GP, SP_FV, 0.0, SP_30V, SP_100MA);
		apu12set(APU15_VREG_CP1_GP, APU12_FV, 0.5, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );	// VREG
		lwait(1 MS );
		sp100set(SPU3_UP4_VBB_S1_GP, SP_OFF, 0.0, SP_30V, SP_100MA);
		apu12set(APU15_VREG_CP1_GP, APU12_OFF, 0.0, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );	// VREG

		lwait(1 MS );
		
		cbitclose( C7_2p2UF_to_BLEEDER_or_VBB, C11_2p2UF_to_BLEEDER_or_VREG );
		lwait(3 MS);

		vin=0.0;
		lwait(3 MS);	// Let relays settle
		apu12set(APU_CSxP_GP, APU12_FV, vin, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
		//apu12set(APU_CSxM_GP, APU12_FV, vin, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );

		sp100set(SPU3_UP4_VBB_S1_GP, SP_FV, VBB_NOM, SP_30V, SP_100MA);
		lwait(1 MS );
		////////////////////////////////////////////
		//	Power up
		////////////////////////////////////////////
		apu12set(APU15_VREG_CP1_GP, APU12_FV, vreg, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );	// VREG

		vin=0.0;
		lwait(3 MS);	// Let relays settle
		apu12set(APU_CSxP_GP, APU12_FV, vin, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );

		
		///////////////////////////////////////////
		//	                         H H H
		//	                         A B C  R
		//	                       E |L|L|L S
		//                         N |A|B|C T
		dpinforce("ParallelPins", "0 000000 1", DIG_HI, DIG_LO, MS_ALL );	// Wake

		//sp100set(SPU3_UP4_VBB_S1_GP, SP_FV, VBB_NOM, SP_30V, SP_100MA);

		lwait(2 MS);

		FOR_EACH_SITE( site )
		{
			payload[site] = VRG_8V | VPT_PHASE_DEFAULT /*| VIO_setting*/;	//set VIO to CAS level
		}
		serial_write( CONFIG_6, payload, CUSTOMER_WRITE, MCU_NOANALOG );

		cbitclose( C21_QMS_MUX, C51_QMS_MUX, C24_QMS_MUX ); //QMS to VOOS
		lwait(3 MS);

		SAG_to_load = 2<<1;	//shift SAG left by 1 bit (bits 3-1 in serial register)		2=Gain of 20
		SAO_to_load = 15<<1;//shift SAG left by 5 bits (bits 8-5 in serial register)	15=offset of 2.5V

		/*FOR_EACH_SITE( site )
		{
			payload[site] = SAO_to_load | SAG_to_load;		
		}
		serial_write( CONFIG_7, payload, CUSTOMER_WRITE );*/
		FOR_EACH_SITE( site )
		{
			payload[site] = SAO_to_load;		
		}
		serial_write( CONFIG_14, payload, CUSTOMER_WRITE );
		
		FOR_EACH_SITE( site )
		{
			payload[site] = SAG_to_load | SAG_to_load<<3 | SAG_to_load<<6 ;		
		}
		serial_write( CONFIG_15, payload, CUSTOMER_WRITE );

		qmsset(QMS2_GP, QMS_5V, QMS_10KHZ );
		//qmsset(QMS2_GP, QMS_2V, QMS_10KHZ );
		//qmspedestal( QMS2_GP, QMS_PED_ON, 1.9, QMS_0p9X );	//-0.1V to 3.9V Range of QMS
		lwait(3 MS );
		//qmsmv( QMS2_GP, QMS_OFFSET12, 126, 5 );
		qmsmv( QMS2_GP, QMS_HIPREC, 500, 13 );

		groupgetresults( VOOS_offset, NUM_SITES );
		msScaleDataAll( 1E3, VOOS_offset, NUM_SITES );
		//msLogResultAll(DSIndex++, VOOS_offset );	
		DSIndex++;
		if(fastBin()) return( msSiteStat( MS_ALL ) ); 
		
		cbitopen( C21_QMS_MUX, C51_QMS_MUX, C24_QMS_MUX );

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

		Test_Mode_Key();	// unlock the test mode registers
					
		////FOR_EACH_SITE( site )
		////{
		////	payload[site] = 0x0; //td_FORCEVAL[] = 0
		////}
		////serial_write( TM_R21, payload, TEST_WRITE );

		FOR_EACH_SITE( site )
		{
			//payload[site] = tm_ENFORCE_0 | tm_ENFORCE_1 | tm_ENFORCE_2;	//turns off the auto cal
			payload[site] = (tm_ENFORCE_0 | tm_ENFORCE_1 | tm_ENFORCE_2) & 0x380;	//turns off the auto cal
		}
		serial_write( TM_R24, payload, TEST_WRITE );

		cbitclose(  C18_CS1M_CS2M_to_NC_or_DGS, C19_CS3M_to_NC_or_DGS );
		lwait(3 MS);
	
		qmsset(QMS2_GP, QMS_OFF, QMS_10KHZ );
		//qmspedestal( QMS2_GP, QMS_PED_OFF, 1.9, QMS_0p9X );	//-0.1V to 3.9V Range of QMS
	
		for( csamp = 0; csamp<3; csamp++ )
		{
			SAG_to_load = 2<<1;	//shift SAG left by 1 bit (bits 3-1 in serial register)		2=Gain of 20
			SAO_to_load = 15<<1;//shift SAG left by 5 bits (bits 8-5 in serial register)	15=offset of 2.5V

			/*FOR_EACH_SITE( site )
			{
				payload[site] = SAO_to_load | SAG_to_load;		
			}
			serial_write( CONFIG_7, payload, CUSTOMER_WRITE );*/
			FOR_EACH_SITE( site )
			{
				payload[site] = SAO_to_load;		
			}
			serial_write( CONFIG_14, payload, CUSTOMER_WRITE );
			
			FOR_EACH_SITE( site )
			{
				payload[site] = SAG_to_load | SAG_to_load<<3 | SAG_to_load<<6 ;		
			}
			serial_write( CONFIG_15, payload, CUSTOMER_WRITE );


			switch( csamp )
			{
				case 0:
					qms_in = QMS2_GP;
					qms_out = QMS0_GP;

					qmsset(qms_out, QMS_5V, QMS_10KHZ );
					qmsset(qms_in, QMS_0p5V, QMS_10KHZ );

					gprclosek( GPK_QMS2_to_GND_or_DIFF_GP );		//float the QMS across the input
					lwait(3 MS);

					cbitclose( C29_QMSH_L_to_MUX_or_CS1, C20_QMS_MUX );
					lwait(3 MS);

					break;
			
				case 1:
					qms_in = QMS2_GP;
					qms_out = QMS0_GP;

					qmsset(qms_out, QMS_5V, QMS_10KHZ );
					qmsset(qms_in, QMS_0p5V, QMS_10KHZ );

					cbitopen( C29_QMSH_L_to_MUX_or_CS1 );
					cbitclose( C32_QMSH_L_to_MUX_or_CS2, C21_QMS_MUX );
					lwait(3 MS);
					
					break;
				case 2:
					qms_in = QMS0_GP;
					qms_out = QMS2_GP;
		
					qmsset(qms_out, QMS_5V, QMS_10KHZ );
					qmsset(qms_in, QMS_0p5V, QMS_10KHZ );				

					gpropenk( GPK_QMS2_to_GND_or_DIFF_GP );			//Ground the QMS on the output
					gprclosek( GPK_QMS0_to_GND_or_DIFF_GP );		//float the QMS across the input
					lwait(3 MS);

					cbitopen( C32_QMSH_L_to_MUX_or_CS2, C21_QMS_MUX );
					cbitclose( C27_QMSH_L_to_MUX_or_CS3 );
					lwait(3 MS);

					break;
			}

			lwait(2 MS );

			vid_1 = (1 - expected_offset)/expected_gain + vin;	//voltage to get 1V on output		add in CxM voltage
			vid_2 = (4 - expected_offset)/expected_gain + vin;	//voltage to get 4V on output		add in CxM voltage
					
			apu12set(CSxP_APU[csamp], APU12_FV, vid_1, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
			//apu12set(CSxP_APU[csamp], APU12_FV, vid_1, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
			lwait(1 MS );
			
			qmsmv( qms_out, QMS_HIPREC, 200, 13 );
			groupgetresults(vout_1, NUM_SITES);

			qmsmv( qms_in, QMS_HIPREC, 200, 13);
			groupgetresults(vin_1, NUM_SITES);
					
			apu12set(CSxP_APU[csamp], APU12_FV, vid_2, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
			//apu12set(CSxP_APU[csamp], APU12_FV, vid_2, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
			lwait(1 MS );
			
			qmsmv( qms_out, QMS_HIPREC, 200, 13 );
			groupgetresults(vout_2, NUM_SITES);
			
			qmsmv( qms_in, QMS_HIPREC, 200, 13 );
			groupgetresults(vin_2, NUM_SITES);

			apu12set(CSxP_APU[csamp], APU12_FV, vid_1, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );	//setup for simulations
			//apu12set(APU_CSxM_GP, APU12_FV, vin, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
		
			FOR_EACH_SITE( site )
			{
				gain_calc[site][csamp] = ( vout_2[site].value - vout_1[site].value ) / ( vin_2[site].value - vin_1[site].value );	
				//offset_calc[site][csamp] = vout_1[site].value - vin_1[site].value*gain_calc[site][csamp];

				//offset_calc[site][csamp] *= 1E3; //mV
				
				//offset_error[site][csamp][0] = offset_calc[site][csamp] - VOOS_offset[site].value;

			}
			
			/*msLogResultAll(DSIndex++, vout_1 );
			msLogResultAll(DSIndex++, vout_2 );*/
			//DSIndex+=2
			/*FOR_EACH_SITE( site )
			{
				//msLogResult( site, DSIndex, offset_calc[site][csamp] );
				msLogResult( site, DSIndex/*+1*///, gain_calc[site][csamp] );
				//msLogResult( site, DSIndex+2, offset_error[site][csamp][0] );
			//}
			DSIndex+=3;
			if(fastBin()) return( msSiteStat( MS_ALL ) ); 
	
			apu12set(CSxP_APU[csamp], APU12_OFF, vid_1, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );	//setup for simulations
			cbitopen( C31_AMP_INPUTS_to_GND_DIV_or_APU );
			lwait(3 MS);

			if( csamp == 0 || csamp == 1 || csamp == 2)
			{
				SAG_to_load = 0<<1;	//shift SAG left by 1 bit (bits 3-1 in serial register)		0=Gain of 10	- this reduces noise on CSxO
				SAO_to_load = 15<<1;//shift SAG left by 5 bits (bits 8-5 in serial register)	15=offset of 2.5V

				/*FOR_EACH_SITE( site )
				{
					payload[site] = SAO_to_load | SAG_to_load;		
				}
				serial_write( CONFIG_7, payload, CUSTOMER_WRITE );*/
				FOR_EACH_SITE( site )
				{
					payload[site] = SAO_to_load;		
				}
				serial_write( CONFIG_14, payload, CUSTOMER_WRITE );
				
				FOR_EACH_SITE( site )
				{
					payload[site] = SAG_to_load | SAG_to_load<<3 | SAG_to_load<<6 ;		
				}
				serial_write( CONFIG_15, payload, CUSTOMER_WRITE );



				//##VID Measurement##

				cbitopen(C18_CS1M_CS2M_to_NC_or_DGS, C19_CS3M_to_NC_or_DGS);			//VID FIX  START- gsy 1/16
				cbitclose(C10_CSxM_to_AGND_or_APU);

				//input offset measurement through CSP-CSM -feb26'2025
				if (csamp == 0 )	{cbitclose(C29_QMSH_L_to_MUX_or_CS1); gprclosek(GPK_QMS2_to_GND_or_DIFF_GP); }
				if (csamp == 1 )	{cbitclose(C32_QMSH_L_to_MUX_or_CS2); gprclosek(GPK_QMS2_to_GND_or_DIFF_GP); }
				if (csamp == 2 )	{cbitclose(C27_QMSH_L_to_MUX_or_CS3); gprclosek(GPK_QMS0_to_GND_or_DIFF_GP); } 
				lwait(3 MS );

				qmsset(QMS0_GP, QMS_0p5V, QMS_10KHZ );
				qmsset(QMS2_GP, QMS_0p5V, QMS_10KHZ );
				lwait(3 MS );

				if (csamp == 0 || csamp == 1 ) qmsmv( QMS2_GP, QMS_HIPREC,1000, 10 );	
				if (csamp == 2 ) qmsmv( QMS0_GP, QMS_HIPREC, 1000, 10 );	
				groupgetresults(cs_input_vid[csamp], NUM_SITES);

				qmsset(QMS0_GP, QMS_5V, QMS_10KHZ );
				qmsset(QMS2_GP, QMS_5V, QMS_10KHZ );

				
				if (csamp == 0 )	{cbitopen(C29_QMSH_L_to_MUX_or_CS1); gpropenk(GPK_QMS2_to_GND_or_DIFF_GP); }
				if (csamp == 1 )	{cbitopen(C32_QMSH_L_to_MUX_or_CS2); gpropenk(GPK_QMS2_to_GND_or_DIFF_GP); }
				if (csamp == 2 )	{cbitopen(C27_QMSH_L_to_MUX_or_CS3); gpropenk(GPK_QMS0_to_GND_or_DIFF_GP); }
				lwait(3 MS );

				cbitclose(C18_CS1M_CS2M_to_NC_or_DGS, C19_CS3M_to_NC_or_DGS);			//VID FIX END - gsy 1/16
				cbitopen(C10_CSxM_to_AGND_or_APU);

				//##VID Measurement End##

				i=0;
				
				lwait(2 MS );

				qmsmv( qms_out, QMS_HIPREC, 200, 13 );	//126, 5
				groupgetresults(vout_1, NUM_SITES);

				/*qmsmv( qms_in, QMS_HIPREC, 126, 5 );
				groupgetresults(vin_1, NUM_SITES);*/

				FOR_EACH_SITE( site )
						vout_1[site].value -= cs_input_vid[csamp][site].value * 10;//SAG =0 Gain of 10, subtract measured vid from vout
				
				FOR_EACH_SITE( site )
				{
					offset_calc[site][csamp] = vout_1[site].value /*- vin_1[site].value*gain_calc[site][csamp]*/;
					offset_calc[site][csamp] *= 1E3; //mV
					offset_error[site][csamp][i] = offset_calc[site][csamp] - VOOS_offset[site].value;
				}
				DSIndex+=2;//2
			}
			DSIndex+=126;
			SetSubTestNumber(SubTestNmbr[DSIndex]);
			
			apu12set(CSxP_APU[csamp], APU12_FV, vin, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );	//setup for simulations
			cbitclose( C31_AMP_INPUTS_to_GND_DIV_or_APU );
			lwait(3 MS);

			apu12set(APU_CSxP_GP, APU12_FV, vin, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
			//apu12set(APU_CSxM_GP, APU12_FV, vin, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );

		}//end of csamp loop

		DSIndex+=2;
		SetSubTestNumber(SubTestNmbr[DSIndex]);

		if(temperature == ROOM)
		{
			DSIndex+=33;
			SetSubTestNumber(SubTestNmbr[DSIndex]);
		}

		tdc_get_data_from_database( offset_error_from_hot, gain_calc_from_hot, VOOS_offset_fromHot ); //coach
		//get_data_from_database(	offset_error_from_hot, gain_calc_from_hot );

		FOR_EACH_SITE( site )
		{
			for( csamp = 0; csamp<3; csamp++ )
			{
				if( csamp == 0 )
					best_code[site][csamp] = part_data[site].CS1TCT_trim;
				else if ( csamp == 1 )
					best_code[site][csamp] = part_data[site].CS2TCT_trim;
				else
					best_code[site][csamp] = part_data[site].CS3TCT_trim;

				if( best_code[site][csamp] == 0 )
					code_display[site][csamp] = 0.1;
				else if( best_code[site][csamp] == 32 )
					code_display[site][csamp] = -0.1;
				else if( best_code[site][csamp] < 32 )
					code_display[site][csamp] = best_code[site][csamp];
				else
					code_display[site][csamp] = best_code[site][csamp]*-1 + 32;

				//VOOS_offset_fromHot[site] = offset_error_from_hot[site][0][2];

				mVperDegC[site][csamp][0] = ((offset_error[site][csamp][0]/10) - (offset_error_from_hot[site][csamp][best_code[site][csamp]]/10))/temp_difference;	//divide by gain then 194 degrees (150 to -40)
					
				
				if(!drift_spec_bypass)
				{
					msLogResult( site, DSIndex+csamp*10,	code_display[site][csamp] );
					msLogResult( site, DSIndex+csamp*10+1,	offset_error_from_hot[site][csamp][best_code[site][csamp]] );	//output offset Hot
					msLogResult( site, DSIndex+csamp*10+2,	offset_error[site][csamp][0] );	//output offset Cold
					msLogResult( site, DSIndex+csamp*10+3,	mVperDegC[site][csamp][0] );	//output offset
					msLogResult( site, DSIndex+csamp*10+4,	offset_error_from_hot[site][csamp][best_code[site][csamp]]/10 );	//Vios (hot)
					msLogResult( site, DSIndex+csamp*10+5,	offset_error[site][csamp][0]/10 );	//Vios (cold)
					msLogResult( site, DSIndex+csamp*10+6,	mVperDegC[site][csamp][0]*1E3 );	//Vios delta in uV/degC
					msLogResult( site, DSIndex+csamp*10+7,	gain_calc_from_hot[site][csamp] );
					msLogResult( site, DSIndex+csamp*10+8,	gain_calc[site][csamp] );
					msLogResult( site, DSIndex+csamp*10+9, (gain_calc_from_hot[site][csamp] - gain_calc[site][csamp])/gain_calc[site][csamp] * 1000000 / temp_difference ); //convert to ppm/degC
				}
			}
			
			msLogResult(site, DSIndex+30, VOOS_offset[site].value -2500 );	//mV
			
			if(!drift_spec_bypass)
			{
				msLogResult(site, DSIndex+31, (VOOS_offset_fromHot[site]-2.500) );	//mV
				msLogResult(site, DSIndex+32, ((VOOS_offset_fromHot[site]-2.500) - (VOOS_offset[site].value-2.500)) / temp_difference );	//uV
			}
			//msLogResult(site, DSIndex+31, VOOS_offset_fromHot[site] -2500 );	//mV
			//msLogResult(site, DSIndex+32, (VOOS_offset_fromHot[site]*1E3 - VOOS_offset[site].value*1E3) / temp_difference );	//uV
		}

		DSIndex+=33;
		SetSubTestNumber(SubTestNmbr[DSIndex]);
	}
	//else if( temperature == ROOM && limits==CI_LIMITS)
	//{
	//	mark( 0 );
	//	get_data_from_database(	offset_error_from_hot, gain_calc_from_hot );	//debug usage only
	//	long time = ltime( 0 );
	//	double timed = time;
	//	timed /= 1E3;	//to mS
	//	int timei = timed;
 //		etsprintf("%i\n", timei);

	//}

		
		///////////////////////////////////////////
		//	                         H H H
		//	                         A B C  R
		//	                       E |L|L|L S
		//                         N |A|B|C T
		dpinforce("ParallelPins", "0 000000 0", DIG_HI, DIG_LO, MS_ALL );	// Sleep
		lwait(2 MS);

		apu12set(APU_CSxP_GP, APU12_OFF, 0.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
		//apu12set(APU_CSxM_GP, APU12_OFF, vin, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );

		apu12set( APU15_VREG_CP1_GP, APU12_FV, 5.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
		lwait(2 MS);
		apu12set( APU15_VREG_CP1_GP, APU12_FV, 0.5, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
		lwait(2 MS);

		apu12set(APU15_VREG_CP1_GP, APU12_OFF, vreg, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );	// VREG

		gpropenk(	GPK_QMS2_to_GND_or_DIFF_GP,			
					GPK_QMS0_to_GND_or_DIFF_GP );	
		lwait(3 MS);

		if( location == PACKAGETEST )
		{
			cbitopen(	C23_DPIN_to_K28_or_DIVIDER );
			lwait(3 MS);
		}
	
		cbitopen(	C6_APU_to_RESET_or_CS1O_and_APU_to_EN_or_CS2O,
					C0_APU_to_DIAG_or_CS1P,				
					C35_APU_to_SAL_or_CS2P,		
					C37_APU_to_SBL_or_CS3O,
					C39_APU_to_SCL_or_CS3M,
					C31_AMP_INPUTS_to_GND_DIV_or_APU,
					C32_QMSH_L_to_MUX_or_CS2,
					C21_QMS_MUX,
					C27_QMSH_L_to_MUX_or_CS3,
					C29_QMSH_L_to_MUX_or_CS1,
					C20_QMS_MUX,
					C32_QMSH_L_to_MUX_or_CS2, 
					C21_QMS_MUX,
					C18_CS1M_CS2M_to_NC_or_DGS, 
					C19_CS3M_to_NC_or_DGS );
		lwait(3 MS);

		sp100set(SPU3_UP4_VBB_S1_GP, SP_FV, 0.0, SP_30V, SP_100MA);

		cbitopen( C7_2p2UF_to_BLEEDER_or_VBB, C11_2p2UF_to_BLEEDER_or_VREG );
		lwait(3 MS);

		qmsset(-1, QMS_OFF, QMS_10KHZ );
	
	//if( temperature == COLD && limits == FT_LIMITS)
	//{
	//	/*if( location == PACKAGETEST )
	//	{*/
	//		cbitclose(	C6_APU_to_RESET_or_CS1O_and_APU_to_EN_or_CS2O );
	//		cbitclose(	C23_DPIN_to_K28_or_DIVIDER );
	//	/*}
	//	else
	//	{
	//		cbitclose( C6_APU_to_RESET_or_CS1O_and_APU_to_EN_or_CS2O );
	//	}*/

	//	cbitclose(	C0_APU_to_DIAG_or_CS1P,					
	//				C35_APU_to_SAL_or_CS2P,		
	//				C37_APU_to_SBL_or_CS3O,
	//				C39_APU_to_SCL_or_CS3M,
	//				C31_AMP_INPUTS_to_GND_DIV_or_APU,
	//				C4_APU_to_SDO_or_CS3P );	

	//	lwait(1 MS );
	//   
	//	///////////////////////////////////////////
	//	//	                         H H H
	//	//	                         A B C  R
	//	//	                       E |L|L|L S
	//	//                         N |A|B|C T
	//	dpinforce("ParallelPins", "0 000000 0", DIG_HI, DIG_LO, MS_ALL );	// Sleep
	//	
	//	sp100set(SPU3_UP4_VBB_S1_GP, SP_FV, 0.0, SP_30V, SP_100MA);
	//	apu12set(APU15_VREG_CP1_GP, APU12_FV, 0.0, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );	// VREG
	//	lwait(1 MS );
	//	sp100set(SPU3_UP4_VBB_S1_GP, SP_OFF, 0.0, SP_30V, SP_100MA);
	//	apu12set(APU15_VREG_CP1_GP, APU12_OFF, 0.0, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );	// VREG

	//	lwait(1 MS );
	//	
	//	cbitclose( C7_2p2UF_to_BLEEDER_or_VBB, C11_2p2UF_to_BLEEDER_or_VREG );

	//	vin=0.0;
	//	lwait(3 MS);	// Let relays settle
	//	apu12set(APU_CSxP_GP, APU12_FV, vin, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
	//	//apu12set(APU_CSxM_GP, APU12_FV, vin, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );

	//	sp100set(SPU3_UP4_VBB_S1_GP, SP_FV, VBB_NOM, SP_30V, SP_100MA);
	//	lwait(1 MS );
	//	////////////////////////////////////////////
	//	//	Power up
	//	////////////////////////////////////////////
	//	apu12set(APU15_VREG_CP1_GP, APU12_FV, vreg, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );	// VREG

	//	vin=0.0;
	//	lwait(3 MS);	// Let relays settle
	//	apu12set(APU_CSxP_GP, APU12_FV, vin, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );

	//	
	//	///////////////////////////////////////////
	//	//	                         H H H
	//	//	                         A B C  R
	//	//	                       E |L|L|L S
	//	//                         N |A|B|C T
	//	dpinforce("ParallelPins", "0 000000 1", DIG_HI, DIG_LO, MS_ALL );	// Wake

	//	//sp100set(SPU3_UP4_VBB_S1_GP, SP_FV, VBB_NOM, SP_30V, SP_100MA);

	//	lwait(2 MS);

	//	FOR_EACH_SITE( site )
	//	{
	//		payload[site] = VRG_8V | VPT_PHASE_DEFAULT /*| VIO_setting*/;	//set VIO to CAS level
	//	}
	//	serial_write( CONFIG_6, payload, CUSTOMER_WRITE, MCU_NOANALOG );

	//	cbitclose( C21_QMS_MUX, C51_QMS_MUX, C24_QMS_MUX ); //QMS to VOOS

	//	SAG_to_load = 2<<1;	//shift SAG left by 1 bit (bits 3-1 in serial register)		2=Gain of 20
	//	SAO_to_load = 15<<1;//shift SAG left by 5 bits (bits 8-5 in serial register)	15=offset of 2.5V

	//	/*FOR_EACH_SITE( site )
	//	{
	//		payload[site] = SAO_to_load | SAG_to_load;		
	//	}
	//	serial_write( CONFIG_7, payload, CUSTOMER_WRITE );*/
	//	FOR_EACH_SITE( site )
	//	{
	//		payload[site] = SAO_to_load;		
	//	}
	//	serial_write( CONFIG_14, payload, CUSTOMER_WRITE );
	//	
	//	FOR_EACH_SITE( site )
	//	{
	//		payload[site] = SAG_to_load | SAG_to_load<<3 | SAG_to_load<<6 ;		
	//	}
	//	serial_write( CONFIG_15, payload, CUSTOMER_WRITE );

	//	qmsset(QMS2_GP, QMS_5V, QMS_10KHZ );
	//	//qmsset(QMS2_GP, QMS_2V, QMS_10KHZ );
	//	//qmspedestal( QMS2_GP, QMS_PED_ON, 1.9, QMS_0p9X );	//-0.1V to 3.9V Range of QMS
	//	lwait(3 MS );
	//	//qmsmv( QMS2_GP, QMS_OFFSET12, 126, 5 );
	//	qmsmv( QMS2_GP, QMS_HIPREC, 126, 5 );

	//	groupgetresults( VOOS_offset, NUM_SITES );
	//	msScaleDataAll( 1E3, VOOS_offset, NUM_SITES );
	//	//msLogResultAll(DSIndex++, VOOS_offset );	
	//	DSIndex++;
	//	if(fastBin()) return( msSiteStat( MS_ALL ) ); 
	//	
	//	cbitopen( C21_QMS_MUX, C51_QMS_MUX, C24_QMS_MUX );

	//	//Testmode Access
	//	cbitopen( C1_APU_to_STR_SDI_SCK_or_CS1M_CS2M_CP2 );
	//	lwait(2 MS);

	//	apu12set( APU20_SDI_CS2M_GP , APU12_FV, V_TM, APU_10V, APU12_100MA, PIN_TO_VI );
	//	lwait(2 MS);

	//	apu12set( APU20_SDI_CS2M_GP , APU12_FV, 0, APU_10V, APU_10MA, PIN_TO_VI );
	//	lwait(2 MS); 

	//	apu12set( APU20_SDI_CS2M_GP , APU12_OFF, 0, APU_10V, APU_10MA, PIN_TO_VI );
	//	lwait(2 MS); 

	//	cbitclose( C1_APU_to_STR_SDI_SCK_or_CS1M_CS2M_CP2 );
	//	lwait(2 MS);

	//	Test_Mode_Key();	// unlock the test mode registers
	//	lwait(2 MS);
	//				
	//	FOR_EACH_SITE( site )
	//	{
	//		payload[site] = 0x0; //td_FORCEVAL[] = 0
	//	}
	//	serial_write( TM_R21, payload, TEST_WRITE );

	//	FOR_EACH_SITE( site )
	//	{
	//		payload[site] = tm_ENFORCE_0 | tm_ENFORCE_1 | tm_ENFORCE_2;	//turns off the auto cal
	//	}
	//	serial_write( TM_R24, payload, TEST_WRITE );

	//	cbitclose(  C18_CS1M_CS2M_to_NC_or_DGS, C19_CS3M_to_NC_or_DGS );
	//
	//	qmsset(QMS2_GP, QMS_OFF, QMS_10KHZ );
	//	//qmspedestal( QMS2_GP, QMS_PED_OFF, 1.9, QMS_0p9X );	//-0.1V to 3.9V Range of QMS
	//
	//	for( csamp = 0; csamp<3; csamp++ )
	//	{
	//		SAG_to_load = 2<<1;	//shift SAG left by 1 bit (bits 3-1 in serial register)		2=Gain of 20
	//		SAO_to_load = 15<<1;//shift SAG left by 5 bits (bits 8-5 in serial register)	15=offset of 2.5V

	//		/*FOR_EACH_SITE( site )
	//		{
	//			payload[site] = SAO_to_load | SAG_to_load;		
	//		}
	//		serial_write( CONFIG_7, payload, CUSTOMER_WRITE );*/
	//		FOR_EACH_SITE( site )
	//		{
	//			payload[site] = SAO_to_load;		
	//		}
	//		serial_write( CONFIG_14, payload, CUSTOMER_WRITE );
	//		
	//		FOR_EACH_SITE( site )
	//		{
	//			payload[site] = SAG_to_load | SAG_to_load<<3 | SAG_to_load<<6 ;		
	//		}
	//		serial_write( CONFIG_15, payload, CUSTOMER_WRITE );

	//		switch( csamp )
	//		{
	//			case 0:
	//				qms_in = QMS2_GP;
	//				qms_out = QMS0_GP;

	//				qmsset(qms_out, QMS_5V, QMS_10KHZ );
	//				qmsset(qms_in, QMS_0p5V, QMS_10KHZ );

	//				gprclosek( GPK_QMS2_to_GND_or_DIFF_GP );		//float the QMS across the input
	//				//gpropenk( GPK_QMS0_to_GND_or_DIFF_GP );		//Ground the QMS on the output (default, don't need to call)

	//				cbitclose( C29_QMSH_L_to_MUX_or_CS1, C20_QMS_MUX );

	//				break;
	//		
	//			case 1:
	//				qms_in = QMS2_GP;
	//				qms_out = QMS0_GP;

	//				qmsset(qms_out, QMS_5V, QMS_10KHZ );
	//				qmsset(qms_in, QMS_0p5V, QMS_10KHZ );

	//				//gprclosek( GPK_QMS2_to_GND_or_DIFF_GP );		//float the QMS across the input (no change from CS1)
	//				//gpropenk( GPK_QMS0_to_GND_or_DIFF_GP );		//Ground the QMS on the output	(no change from CS1)

	//				cbitopen( C29_QMSH_L_to_MUX_or_CS1 );
	//				cbitclose( C32_QMSH_L_to_MUX_or_CS2, C21_QMS_MUX );
	//				
	//				break;
	//			case 2:
	//				qms_in = QMS0_GP;
	//				qms_out = QMS2_GP;
	//	
	//				qmsset(qms_out, QMS_5V, QMS_10KHZ );
	//				qmsset(qms_in, QMS_0p5V, QMS_10KHZ );				

	//				gpropenk( GPK_QMS2_to_GND_or_DIFF_GP );			//Ground the QMS on the output
	//				gprclosek( GPK_QMS0_to_GND_or_DIFF_GP );		//float the QMS across the input

	//				cbitopen( C32_QMSH_L_to_MUX_or_CS2, C21_QMS_MUX );
	//				cbitclose( C27_QMSH_L_to_MUX_or_CS3 );

	//				break;
	//		}

	//		lwait(2 MS );

	//		vid_1 = (1 - expected_offset)/expected_gain + vin;	//voltage to get 1V on output		add in CxM voltage
	//		vid_2 = (4 - expected_offset)/expected_gain + vin;	//voltage to get 4V on output		add in CxM voltage
	//				
	//		apu12set(CSxP_APU[csamp], APU12_FV, vid_1, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
	//		//apu12set(CSxP_APU[csamp], APU12_FV, vid_1, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
	//		lwait(1 MS );
	//		
	//		qmsmv( qms_out, QMS_HIPREC, 126, 5 );
	//		groupgetresults(vout_1, NUM_SITES);

	//		qmsmv( qms_in, QMS_HIPREC, 126, 10 );
	//		groupgetresults(vin_1, NUM_SITES);
	//				
	//		apu12set(CSxP_APU[csamp], APU12_FV, vid_2, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
	//		//apu12set(CSxP_APU[csamp], APU12_FV, vid_2, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
	//		lwait(1 MS );
	//		
	//		qmsmv( qms_out, QMS_HIPREC, 126, 5 );
	//		groupgetresults(vout_2, NUM_SITES);
	//		
	//		qmsmv( qms_in, QMS_HIPREC, 126, 10 );
	//		groupgetresults(vin_2, NUM_SITES);

	//		apu12set(CSxP_APU[csamp], APU12_FV, vid_1, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );	//setup for simulations
	//		//apu12set(APU_CSxM_GP, APU12_FV, vin, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
	//	
	//		FOR_EACH_SITE( site )
	//		{
	//			gain_calc[site][csamp] = ( vout_2[site].value - vout_1[site].value ) / ( vin_2[site].value - vin_1[site].value );	
	//			//offset_calc[site][csamp] = vout_1[site].value - vin_1[site].value*gain_calc[site][csamp];

	//			//offset_calc[site][csamp] *= 1E3; //mV
	//			
	//			//offset_error[site][csamp][0] = offset_calc[site][csamp] - VOOS_offset[site].value;

	//		}
	//		
	//		/*msLogResultAll(DSIndex++, vout_1 );
	//		msLogResultAll(DSIndex++, vout_2 );*/
	//		//DSIndex+=2
	//		/*FOR_EACH_SITE( site )
	//		{
	//			//msLogResult( site, DSIndex, offset_calc[site][csamp] );
	//			msLogResult( site, DSIndex/*+1*///, gain_calc[site][csamp] );
	//			//msLogResult( site, DSIndex+2, offset_error[site][csamp][0] );
	//		//}
	//		//DSIndex+=3;
	//		if(fastBin()) return( msSiteStat( MS_ALL ) ); 
	//
	//		apu12set(CSxP_APU[csamp], APU12_OFF, vid_1, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );	//setup for simulations
	//		cbitopen( C31_AMP_INPUTS_to_GND_DIV_or_APU );

	//		if( csamp == 0 || csamp == 1 || csamp == 2)
	//		{
	//			SAG_to_load = 0<<1;	//shift SAG left by 1 bit (bits 3-1 in serial register)		0=Gain of 10	- this reduces noise on CSxO
	//			SAO_to_load = 15<<1;//shift SAG left by 5 bits (bits 8-5 in serial register)	15=offset of 2.5V

	//			/*FOR_EACH_SITE( site )
	//			{
	//				payload[site] = SAO_to_load | SAG_to_load;		
	//			}
	//			serial_write( CONFIG_7, payload, CUSTOMER_WRITE );*/
	//			FOR_EACH_SITE( site )
	//			{
	//				payload[site] = SAO_to_load;		
	//			}
	//			serial_write( CONFIG_14, payload, CUSTOMER_WRITE );
	//			
	//			FOR_EACH_SITE( site )
	//			{
	//				payload[site] = SAG_to_load | SAG_to_load<<3 | SAG_to_load<<6 ;		
	//			}
	//			serial_write( CONFIG_15, payload, CUSTOMER_WRITE );

	//			i=0;
	//			
	//			lwait(7 MS );

	//			qmsmv( qms_out, QMS_HIPREC, 126, 5 );	//126, 5
	//			groupgetresults(vout_1, NUM_SITES);

	//			/*qmsmv( qms_in, QMS_HIPREC, 126, 5 );
	//			groupgetresults(vin_1, NUM_SITES);*/
	//			
	//			FOR_EACH_SITE( site )
	//			{
	//				offset_calc[site][csamp] = vout_1[site].value /*- vin_1[site].value*gain_calc[site][csamp]*/;
	//				offset_calc[site][csamp] *= 1E3; //mV
	//				offset_error[site][csamp][i] = offset_calc[site][csamp] - VOOS_offset[site].value;
	//			}
	//			//DSIndex+=2;//2
	//		}
	//		//DSIndex+=126;
	//		SetSubTestNumber(SubTestNmbr[DSIndex]);
	//		
	//		apu12set(CSxP_APU[csamp], APU12_FV, vin, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );	//setup for simulations
	//		cbitclose( C31_AMP_INPUTS_to_GND_DIV_or_APU );

	//		apu12set(APU_CSxP_GP, APU12_FV, vin, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
	//		//apu12set(APU_CSxM_GP, APU12_FV, vin, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );

	//	}//end of csamp loop

	//	DSIndex+=2;
	//	SetSubTestNumber(SubTestNmbr[DSIndex]);
	//	tdc_get_data_from_database( offset_error_from_hot, gain_calc_from_hot, VOOS_offset_fromHot ); //coach
	//	//get_data_from_database(	offset_error_from_hot, gain_calc_from_hot );

	//	FOR_EACH_SITE( site )
	//	{
	//		for( csamp = 0; csamp<3; csamp++ )
	//		{
	//			if( csamp == 0 )
	//				best_code[site][csamp] = part_data[site].CS1TCT_trim;
	//			else if ( csamp == 1 )
	//				best_code[site][csamp] = part_data[site].CS2TCT_trim;
	//			else
	//				best_code[site][csamp] = part_data[site].CS3TCT_trim;

	//			if( best_code[site][csamp] == 0 )
	//				code_display[site][csamp] = 0.1;
	//			else if( best_code[site][csamp] == 32 )
	//				code_display[site][csamp] = -0.1;
	//			else if( best_code[site][csamp] < 32 )
	//				code_display[site][csamp] = best_code[site][csamp];
	//			else
	//				code_display[site][csamp] = best_code[site][csamp]*-1 + 32;

	//			//VOOS_offset_fromHot[site] = offset_error_from_hot[site][0][2];

	//			mVperDegC[site][csamp][0] = ((offset_error[site][csamp][0]/10) - (offset_error_from_hot[site][csamp][best_code[site][csamp]]/10))/194;	//divide by gain then 194 degrees (150 to -40)
	//				
	//			msLogResult( site, DSIndex+csamp*10,	code_display[site][csamp] );
	//			msLogResult( site, DSIndex+csamp*10+1,	offset_error_from_hot[site][csamp][best_code[site][csamp]] );	//output offset Hot
	//			msLogResult( site, DSIndex+csamp*10+2,	offset_error[site][csamp][0] );	//output offset Cold
	//			msLogResult( site, DSIndex+csamp*10+3,	mVperDegC[site][csamp][0] );	//output offset
	//			msLogResult( site, DSIndex+csamp*10+4,	offset_error_from_hot[site][csamp][best_code[site][csamp]]/10 );	//Vios (hot)
	//			msLogResult( site, DSIndex+csamp*10+5,	offset_error[site][csamp][0]/10 );	//Vios (cold)
	//			msLogResult( site, DSIndex+csamp*10+6,	mVperDegC[site][csamp][0]*1E3 );	//Vios delta in uV/degC
	//			msLogResult( site, DSIndex+csamp*10+7,	gain_calc_from_hot[site][csamp] );
	//			msLogResult( site, DSIndex+csamp*10+8,	gain_calc[site][csamp] );
	//			msLogResult( site, DSIndex+csamp*10+9, (gain_calc_from_hot[site][csamp] - gain_calc[site][csamp])/gain_calc[site][csamp] * 1000000 / 194 ); //convert to ppm/degC
	//		}
	//		
	//		msLogResult(site, DSIndex+30, VOOS_offset[site].value -2500 );	//mV
	//		
	//		msLogResult(site, DSIndex+31, (VOOS_offset_fromHot[site]-2.500) );	//mV
	//		msLogResult(site, DSIndex+32, ((VOOS_offset_fromHot[site]-2.500) - (VOOS_offset[site].value-2.500)) / 194 );	//uV
	//		//msLogResult(site, DSIndex+31, VOOS_offset_fromHot[site] -2500 );	//mV
	//		//msLogResult(site, DSIndex+32, (VOOS_offset_fromHot[site]*1E3 - VOOS_offset[site].value*1E3) / 194 );	//uV
	//	}
	//	if(fastBin()) return( msSiteStat( MS_ALL ) );
	//}
	

		
		///////////////////////////////////////////
		//	                         H H H
		//	                         A B C  R
		//	                       E |L|L|L S
		//                         N |A|B|C T
		dpinforce("ParallelPins", "0 000000 0", DIG_HI, DIG_LO, MS_ALL );	// Sleep
		lwait(2 MS);

		apu12set(APU_CSxP_GP, APU12_OFF, 0.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
		//apu12set(APU_CSxM_GP, APU12_OFF, vin, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );

		apu12set( APU15_VREG_CP1_GP, APU12_FV, 5.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
		lwait(2 MS);
		apu12set( APU15_VREG_CP1_GP, APU12_FV, 0.5, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
		lwait(2 MS);		
		
		apu12set(APU15_VREG_CP1_GP, APU12_OFF, vreg, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );	// VREG

		gpropenk(	GPK_QMS2_to_GND_or_DIFF_GP,			
					GPK_QMS0_to_GND_or_DIFF_GP );	
		lwait(3 MS);

		if( location == PACKAGETEST )
		{
			cbitopen(	C23_DPIN_to_K28_or_DIVIDER );
			lwait(3 MS);
		}
	
		cbitopen(	C6_APU_to_RESET_or_CS1O_and_APU_to_EN_or_CS2O,
					C0_APU_to_DIAG_or_CS1P,				
					C35_APU_to_SAL_or_CS2P,		
					C37_APU_to_SBL_or_CS3O,
					C39_APU_to_SCL_or_CS3M,
					C31_AMP_INPUTS_to_GND_DIV_or_APU,
					C32_QMSH_L_to_MUX_or_CS2,
					C21_QMS_MUX,
					C27_QMSH_L_to_MUX_or_CS3,
					C29_QMSH_L_to_MUX_or_CS1,
					C20_QMS_MUX,
					C32_QMSH_L_to_MUX_or_CS2, 
					C21_QMS_MUX,
					C18_CS1M_CS2M_to_NC_or_DGS, 
					C19_CS3M_to_NC_or_DGS );
		lwait(3 MS);

		sp100set(SPU3_UP4_VBB_S1_GP, SP_FV, 0.0, SP_30V, SP_100MA);

		cbitopen( C7_2p2UF_to_BLEEDER_or_VBB, C11_2p2UF_to_BLEEDER_or_VREG );
		lwait(3 MS);

		qmsset(-1, QMS_OFF, QMS_10KHZ );

////////////////////////////////////////////////////////////////////////////////////////////
///////////////////     Lessons Learned: Site RTM - Site Shift Alarm  Logging   ///////////////////
////////////////////////////////////////////////////////////////////////////////////////////
	
	if( (location==PACKAGETEST && temperature==HOT && limits==FT_LIMITS  ) ||  
		(location==PACKAGETEST && temperature==ROOM && limits==FT_LIMITS  ) ||
		force_trim_pass	)
	{
	
		if(temperature==HOT) DSIndex+=36;
		else
			DSIndex+=3;

		SetSubTestNumber( SubTestNmbr[DSIndex] );

		FOR_EACH_SITE(site)
		{

			if (iteration_CS[site] > loopSiteRTM)
			{
				msLogResult(site, DSIndex  , ave_step_CS[site].value );
				msLogResult(site, DSIndex+1  , Min_Site_CS);
				msLogResult(site, DSIndex+2  , Max_Site_CS);
				msLogResult(site, DSIndex+3 , Shift_Site_CS);
				msLogResult(site, DSIndex+4 , MaxSite_CS);
				msLogResult(site, DSIndex+5 , MinSite_CS);
			}	
	
		}
	}

	DSIndex+=6;
	SetSubTestNumber( SubTestNmbr[DSIndex] ); //#AA: Added for vid_offset monitoring

	if ( (location==PACKAGETEST && temperature==HOT && limits==CI_LIMITS))
		return( msSiteStat( MS_ALL ) );
	else
	{
		for (int dlogx = 0; dlogx < 3; dlogx++) 
		{
			msScaleDataAll( 1E3, cs_input_vid[dlogx], NUM_SITES);
		}
		FOR_EACH_SITE(site)
		{
			for (int dlogx = 0; dlogx < 3; dlogx++) 
			{
				d_cs_input_vid[dlogx][site] = cs_input_vid[dlogx][site].value;
				if (dlogx == 0) _testName = "CS_VID_CSA";
				else if (dlogx == 1) _testName = "CS_VID_CSB";
				else if (dlogx == 2) _testName = "CS_VID_CSC";
				msLogData( site, _testName, 5.2, -10, 10,d_cs_input_vid[dlogx][site] , "mV" );
			}
		}
	 }
	CPP_TT_LOGGING_v2(1, 0, _DSIndex, testName); //stop TestTime Logging
	delete[] testName; testName = NULL; // Good practice to prevent dangling pointers.

    return( msSiteStat( MS_ALL ) ); // Return w/status
} // END_ETS_PRGFLOW_FUNC

//void	append_data_to_file( double	offset_array[NUM_SITES][3][64] )	//[site][csamp][sim_value]
//{
//	int	site, csamp, i;
//	unsigned long int	XY;
//	char	data[50], filename[100], file_partial[50];
//	//LPCTSTR Lot_Number;
//
//	//Lot_Number = GetTestMainVariable(LOT_NUMBER);
//	
//	FOR_EACH_SITE( site )
//	{
//		sprintf( file_partial, "%s_%i", part_data[site].probe_lot_full, part_data[site].probe_wafer_number );
//		sprintf( filename, "U:\\Users\\rtrotte\\4911\\CSTrim\\ate_files\\%s.csv", file_partial /*Lot_Number*/ );
//
//		ofstream	datafile;
//		datafile.open( filename, ios::out | ios::app );
//
//		if( datafile.good() )
//		{
//
//			XY = (part_data[site].probe_y_loc << 8) | part_data[site].probe_x_loc;
//			sprintf( data, "SN %u, \n", XY /*part_data[site].serial_number*/ ); 
//			datafile << data;
//
//			for( csamp=0; csamp<3; csamp++ )
//			{
//				if( csamp == 0 )
//					sprintf( data, "CS1, \n" );
//				else if( csamp == 1 )
//					sprintf( data, "CS2, \n" ); 
//				else
//					sprintf( data, "CS3, \n" ); 
//
//				datafile << data;
//
//				for( i=0; i<64; i++ )
//				{
//					sprintf( data, "%9.6f, ", offset_array[site][csamp][i] ); 
//					datafile << data;
//				}
//				sprintf( data, "\n" ); 
//				datafile << data;
//			}
//		}
//		datafile.close();
//	}
//
//	
//}
//void	burn_Serial( int &dsIdx )
//{
//	unsigned long int	data[NUM_SITES], error[NUM_SITES];
//	int	site;
//
//	sp100set(SPU3_UP4_VBB_S1_GP, SP_FV, VBB_HI, SP_30V, SP_100MA);
//	lwait(1 MS );
//
//	FOR_EACH_SITE( site )
//	{
//		payload[site] = 0x88;	//this sets wrap_bypass and ee_en_inv
//	}
//	serial_write( 0x0A, payload, TEST_WRITE );
//
//	FOR_EACH_SITE( site )
//	{
//		payload[site] = 15<<1;	//address to program	load SN to address 15 for now
//	}
//	serial_write( 0x08, payload, TEST_WRITE );
//
//	FOR_EACH_SITE( site )
//	{
//		payload[site] = (part_data[site].serial_number&0x000000FF)<<1;
//	}
//	serial_write( TM_R4, payload, TEST_WRITE );
//
//	FOR_EACH_SITE( site )
//	{
//		payload[site] = ((part_data[site].serial_number&0x0000FF00)>>8)<<1;
//	}
//	serial_write( TM_R5, payload, TEST_WRITE );
//
//	FOR_EACH_SITE( site )
//	{
//		payload[site] = ((part_data[site].serial_number&0x00FF0000)>>16)<<1;
//	}
//	serial_write( TM_R6, payload, TEST_WRITE );
//	
//	FOR_EACH_SITE( site )
//	{
//		payload[site] = 0;
//	}
//	serial_write( TM_R7, payload, TEST_WRITE );
//
//	FOR_EACH_SITE( site )
//	{
//		payload[site] = 0x004;	//sets auto_wr
//	}
//	serial_write( 0x0D, payload, TEST_WRITE );
//	lwait(40 MS );
//	FOR_EACH_SITE( site )
//	{
//		payload[site] = 0x000;	//clears auto_wr
//	}
//	serial_write( 0x0D, payload, TEST_WRITE );
//	lwait(40 MS );
//
//	FOR_EACH_SITE( site )
//	{
//		payload[site] = 0x80;	//this clears wrap_bypass and leaves ee_en_inv set
//	}
//	serial_write( 0x0A, payload, TEST_WRITE );
//
//	FOR_EACH_SITE( site )
//	{
//		payload[site] = READ_TEST_REGS;	//set readbacks to be from Test Registers not Customer Registers
//	}
//	serial_write( TM_R2, payload, TEST_WRITE );
//
//	FOR_EACH_SITE(site)
//	{
//		data[site] = 0;
//	}
//	
//	FOR_EACH_SITE( site )
//	{
//		payload[site] = 0x08;	//this sets wrap_bypass
//	}
//	serial_write( 0x0A, payload, TEST_WRITE );
//
//	FOR_EACH_SITE( site )
//	{
//		payload[site] = 15<<1;	//address to read
//	}
//	serial_write( 0x08, payload, TEST_WRITE );
//
//	FOR_EACH_SITE( site )
//	{
//		payload[site] = 0x12;	//sets ee_en and ee_rd
//	}
//	serial_write( 0x09, payload, TEST_WRITE );
//
//	Read_Serial( 4 );
//	
//	FOR_EACH_SITE(site)
//	{
//		data[site] = part_data[site].register_readback;
//	}
//	
//	Read_Serial( 5 );
//
//	FOR_EACH_SITE(site)
//	{
//		data[site] |= (part_data[site].register_readback<<8);
//	}
//
//	Read_Serial( 6 );
//	
//	FOR_EACH_SITE(site)
//	{
//		data[site] |= (part_data[site].register_readback<<16);
//	}
//	
//	Read_Serial( 7 );
//
//	FOR_EACH_SITE(site)
//	{
//		data[site] |= (part_data[site].register_readback<<24);
//	}
//
//	FOR_EACH_SITE(site)
//	{
//		error[site] = (data[site] & 0x03FFFFFF ) ^ part_data[site].serial_number;
//		msLogResult( site, dsIdx, part_data[site].serial_number );
//		msLogResult( site, dsIdx+1, error[site] );
//
//	}
//	dsIdx+=2;
//
//	sp100set(SPU3_UP4_VBB_S1_GP, SP_FV, VBB_NOM, SP_30V, SP_100MA);
//	lwait(1 MS );
//}

//void	get_data_from_file( double offset_error_from_hot[3][64], int site /*, int SN*/ )
//{
//	int	csamp, i;
//	unsigned long int	sn_read, XY;
//	char	data[50], filename[100], sn_text[10], file_partial[50];
//	//LPCTSTR Lot_Number;
//	BOOL	not_found = TRUE;
//
//	XY = (part_data[site].probe_y_loc << 8) | part_data[site].probe_x_loc;
//	//Lot_Number = GetTestMainVariable(LOT_NUMBER);
//	sprintf( file_partial, "%s_%i", part_data[site].probe_lot_full, part_data[site].probe_wafer_number );
//	sprintf( filename, "U:\\Users\\rtrotte\\4911\\CSTrim\\ate_files\\%s.csv", file_partial /*Lot_Number*/ );
//		
//	ifstream	datafile;
//	datafile.open( filename, ios::in );
//	sn_read = -1;
//	sprintf(sn_text, "dft");
//
//	if( datafile.good() )
//	{
//		while( datafile.getline( data, 50, ',' ) && not_found)	// first input should be the SN
//		{
//			sscanf( data, "%s %u",  &sn_text, &sn_read );
//					
//			if( sn_read ==  XY /*SN*/ && strcmp(sn_text, "SN" )==0 )
//			{
//				not_found = FALSE;
//
//				for( csamp=0; csamp<3; csamp++ )
//				{
//					if( datafile.getline( data, 50, ',' )  )	//not EOF	- should be "CS<x>"
//					{
//						for( i=0; i<64; i++ )
//						{		
//							if( datafile.getline( data, 50, ',' ) ) //not EOF
//								offset_error_from_hot[csamp][i] = atof(data);
//							else
//								offset_error_from_hot[csamp][i] = -999.99;
//						}
//					}
//				}
//			}
//			else	//scan past that SNs data
//			{
//				for( csamp=0; csamp<3; csamp++ )
//				{
//					if( datafile.getline( data, 50, ',' )  )	//not EOF	- should be "CS<x>"
//					{
//						for( i=0; i<64; i++ )
//						{		
//							datafile.getline( data, 50, ',' );
//						}
//					}
//				}
//			}
//
//		}
//	}
//
//	if( not_found )	//if reached the EOF and didn't find the SN then load with -999.99
//	{
//		for( csamp=0; csamp<3; csamp++ )
//		{
//			for( i=0; i<64; i++ )
//			{		
//				offset_error_from_hot[csamp][i] = -999.99;
//			}
//		}
//	}
//
//	datafile.close();
//
//}

//void	send_data_to_database(double offset_array[NUM_SITES][3][64], double gain[NUM_SITES][3])
//{
//	int i, j, site;
//
//	FOR_EACH_SITE(site)
//	{
//		CTrim491X trim491x( part_data[site].probe_lot_full, 150, part_data[site].probe_wafer_number, part_data[site].probe_x_loc, part_data[site].probe_y_loc);
//		
//		for( i = 0; i  < 3; i++)
//				trim491x.SetGainValue(i, gain[site][i]);
//
//		for( i = 0; i  < 3; i++)
//			for( j = 0; j  < 64; j++)
//				trim491x.SetSimValue(i,j,offset_array[site][i][j]);
//
//		trim491x.AddRecord();
//
//	}
//
//}
//void	get_data_from_database(double offset_array[NUM_SITES][3][64], double gain[NUM_SITES][3])
//{
//
//	int i, j, site;
//
//	FOR_EACH_SITE(site)
//	{
//		CTrim491X trim491x( part_data[site].probe_lot_full, 150, part_data[site].probe_wafer_number, part_data[site].probe_x_loc, part_data[site].probe_y_loc, true);
//
//		for( i = 0; i  < 3; i++)
//				gain[site][i] = trim491x.GetGainValue( i );
//
//		for( i = 0; i  < 3; i++)
//			for( j = 0; j  < 64; j++)
//				offset_array[site][i][j] = trim491x.GetSimValue(i,j);
//	}
//
//
//
//}
void	tdc_get_data_from_database(double offset_array[NUM_SITES][3][64], double gain[NUM_SITES][3], double Voos[NUM_SITES] )
//void	tdc_get_data_from_database(double offset_array[NUM_SITES][3][64], double gain[NUM_SITES][3], double Voos[NUM_SITES] )//changed offset array from '36' to '64'
{
	int i, j, site, status;//, device_cnt;
	const int	test_number		= 68,		//test number of CSTrim Block
		subtest_Voos		=  0,		//subtest number of VOOS data
		subtest_gain[ ]		={ 3, 134, 265 },	//subtest number of gain for each amplifier
		//subtest_gain[ ]		={ 3, 78, 153 },	
		subtest_offset_start[ ]	={ 5, 136, 267 },	//subtest number of offset code 0
		//subtest_offset_start[ ]	={ 5, 80, 155 },	
		subtest_offset_increment 	= 2,		//increment of subtest number between datalogs
		subtest_offset_count	= 64;		//number of datapoints for offset for each amplifier

	FOR_EACH_SITE(site)
	{

		#if defined DATACACHE_ENABLED
			//tdc.SetEtsTestNumber(test_number, subtest_Voos );
			//tdc.SetCacheDeviceNumber(part_data[site].probe_wafer_number, part_data[site].probe_lot_number, part_data[site].probe_x_loc, part_data[site].probe_y_loc );
			//Voos[site] = tdc.GetTestResult( );

			//Updated code for datacache rev 3
			
			status = tdc.SelectDUTData(part_data[site].probe_lot_number, part_data[site].probe_wafer_number, part_data[site].probe_x_loc, part_data[site].probe_y_loc );
			Voos[site] = tdc.GetDUTData( test_number, subtest_Voos);

		#endif	

 		for( i = 0; i  < 3; i++)
		{
			#if defined DATACACHE_ENABLED
				//tdc.SetEtsTestNumber(test_number, subtest_gain[i] );
				//tdc.SetCacheDeviceNumber(part_data[site].probe_wafer_number, part_data[site].probe_lot_number, part_data[site].probe_x_loc, part_data[site].probe_y_loc );
				//gain[site][i] = tdc.GetTestResult( );

			//Updated code for datacache rev 3
			gain[site][i] = tdc.GetDUTData( test_number, subtest_gain[i]);
			
			#else	
				gain[site][i] =0;
			#endif
		}

		for( i = 0; i  < 3; i++)
		{
			for( j = 0; j  < subtest_offset_count; j++)
			{
				#if defined DATACACHE_ENABLED
					//tdc.SetEtsTestNumber(test_number, subtest_offset_start[i]+ subtest_offset_increment*j );
					//tdc.SetCacheDeviceNumber(part_data[site].probe_wafer_number, part_data[site].probe_lot_number, part_data[site].probe_x_loc, part_data[site].probe_y_loc );
					//offset_array[site][i][j] = tdc.GetTestResult( )*1E3;

					//Updated code for datacache rev 3 
					offset_array[site][i][j] = tdc.GetDUTData( test_number, subtest_offset_start[i]+ subtest_offset_increment*j)*1E3;
					

					if( offset_array[site][i][j] == 0.0 )
						offset_array[site][i][j] = -99.99;
				#else
					offset_array[site][i][j] = 0;
				#endif
			}
		}
	}

}


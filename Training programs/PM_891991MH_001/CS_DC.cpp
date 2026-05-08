#include		"includes.h"

// Test Function: CS_DC
ETS_PRGFLOW_FUNC CS_DC( int DSIndex, LPCTSTR TestLabel )
{
	int _DSIndex = DSIndex;
	char* testName = ConvertTestLabeltoChar(TestLabel);

	
	if( location == PROBETEST  && probe_pass == POSTBAKE )
		return( msSiteStat( MS_ALL ) );
			
	if( location == PACKAGETEST && temperature == ROOM && limits == FT_LIMITS  && !force_trim_pass )
		return		( msSiteStat( MS_ALL ) );
	
	if( stop_on_break )
		lwait(1 );

	CPP_TT_LOGGING_v2(1, 1, _DSIndex,testName); //start TestTime Logging

	SetTestNumber( TestNmbr[DSIndex] );
    SetSubTestNumber( SubTestNmbr[DSIndex] );

	if (0)        //GetUserSwitch(GP5) )
	{
		lwait(1000 MS);
	}

	RESULTS_STR	results3[NUM_SITES*3],
				results4[NUM_SITES*3],
				voffset[NUM_SITES],
				ibiasmrslts[NUM_SITES*3],
				ibiasprslts[NUM_SITES*3],
				csamp_reslts[4][NUM_SITES],
				vout_1[NUM_SITES], 
				//vout_2[NUM_SITES], 
				vin_0[NUM_SITES], 
				vin_1[NUM_SITES], 
				vin_2[NUM_SITES], 
				vin_3[NUM_SITES],
				gnd_offset[NUM_SITES];
				//cs_input_vid[3][NUM_SITES];

	ACCUMULATOR_STR	accum_apu[NUM_SITES*3];

	int		site,
			sag,
			sao,
			vcsp_cnt,
			vcsm_step,
			try_again,
			i,
			levels,
			qms_in, qms_out, csamp,
			start, stop,
			CSxP_APU[] = {	APU9_DIAG_CS1P_GP,
							APU16_SAL_CS2P_GP,
							APU21_SDO_CS3P_GP	},
			CSxM_APU[] = {	APU17_STR_CS1M_GP,
							APU20_SDI_CS2M_GP,
							APU18_SCL_CS3M_GP	};

	double	vo,
			vin,
			//vcm,
			vreg=11.0,
			g,
			av[3],
			nonl[3],
			acm[3],
			cmrr[3],
			csm_cmrr_m1_offp1[4]= {-1.000,	-1.000,	-1.000,	-1.000},
			csp_cmrr_m1_offp1[4]= {-0.980,	-0.910,	-0.610,	-0.530},
			csm_cmrr_m1_off2p5[4]= {-0.780,	-0.850,	-1.000,	-1.000},
			csp_cmrr_m1_off2p5[4]= {-1.000,	-1.000,	-0.850,	-0.770},
			csm_cmrr_2p0_offp1[4]= {1.980,	1.910,	1.610,	1.530},
			csp_cmrr_2p0_offp1[4]= {2.000,	2.000,	2.000,	2.000},
			csm_cmrr_2p0_off2p5[4]= {2.000,	2.000,	1.850,	1.770},				
			csp_cmrr_2p0_off2p5[4]= {1.780,	1.850,	2.000,	2.000},
			csm_cmrr_step[2]= {0,1},
			//vid_1, 
			//vid_2, 
			//gain_calc[NUM_SITES][3], 
			offset_calc[NUM_SITES][3], 
			sao_data[NUM_SITES][3][8][16], 
			expected_delta[16] = { 0, 0.25, 0.5, 0.85, 1.0, 1.25, 1.5, 1.75, 2.0, 2.1, 2.2, 2.3, 2.4, 2.4, 2.5, 2.5 },
			voffset_VOOS[NUM_SITES][8][16],
			dlog_offset_delta,
			dlog_VIOS,
			sao_values[] = { 2.5, 2.25, 2.0, 1.65, 1.5, 1.25, 1.0, 0.75, 0.5, 0.4, 0.3, 0.2, 0.1, 0 },
			gain_values[] = { 10, 15, 20, 25, 30, 35, 40, 50 },
			ibias_V[] = { -1.8, 0.0, 1.2, 2.0 },
			//diff1, diff2,
			cmro_p[] = { 0.1, 0.2 };
			//cmro_data_out[NUM_SITES][3][2],
			//cmro_data_in[NUM_SITES][3][2],
			//cmro_offset[NUM_SITES][3];
			//cmro_gain[NUM_SITES][3];
	
	unsigned long int	SAO_to_load, SAG_to_load;

	vcsp_cnt=0,
	vcsm_step=0;
	
	if( location == PACKAGETEST )
	{
		cbitclose(	C6_APU_to_RESET_or_CS1O_and_APU_to_EN_or_CS2O,
					C23_DPIN_to_K28_or_DIVIDER);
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
				C1_APU_to_STR_SDI_SCK_or_CS1M_CS2M_CP2);	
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
	lwait(2 MS );
	sp100set(SPU3_UP4_VBB_S1_GP, SP_OFF, 0.0, SP_30V, SP_100MA);
	apu12set(APU15_VREG_CP1_GP, APU12_OFF, 0.0, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );	// VREG

	cbitclose( C7_2p2UF_to_BLEEDER_or_VBB, C11_2p2UF_to_BLEEDER_or_VREG );

	vin=0.0;
	lwait(3 MS);	// Let relays settle

	/*apu12set(APU_CSxP_GP, APU12_FV, vin, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
	apu12set(APU_CSxM_GP, APU12_FV, vin, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );

	apu12set(APU_CSxP_GP, APU12_OFF, vin, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
	apu12set(APU_CSxM_GP, APU12_OFF, vin, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );*/

	////////////////////////////////////////////
	//	Power up
	////////////////////////////////////////////
	apu12set(APU15_VREG_CP1_GP, APU12_FV, vreg, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );	// VREG
	
	///////////////////////////////////////////
	//	                         H H H
	//	                         A B C  R
	//	                       E |L|L|L S
	//                         N |A|B|C T
	dpinforce("ParallelPins", "0 000000 1", DIG_HI, DIG_LO, MS_ALL );	// Wake

	sp100set(SPU3_UP4_VBB_S1_GP, SP_FV, VBB_NOM, SP_30V, SP_100MA);

	lwait(1 MS);

	cbitclose( C21_QMS_MUX, C51_QMS_MUX, C24_QMS_MUX ); //QMS to VOOS
	lwait(3 MS);
	
	qmsset(QMS2_GP, QMS_5V, QMS_10KHZ );

	
	//disable_TopOff_Charge_Pump();

	//qmspedestal( QMS2_GP, QMS_PED_ON, 1.9, QMS_0p9X );	//-0.1V to 3.9V Range of QMS

//	for( sag = 0; sag< 8; sag++)  
//	{
		sag = 0;
		SAG_to_load = sag<<1;	//shift SAG left by 1 bit (bits 3-1 in serial register)
		for( sao = 0; sao< 14; sao++)  
		{
				//for TTR
				if( (sao == 12 ) || (sao == 0) || (sao == 5 ) )
				{
					if (sao<13)
						SAO_to_load = (15-sao)<<1;		//shift SAG left by 1 bits (bits 4-1 in serial register)
					else
						SAO_to_load = 0;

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

					Read_Serial( CONFIG_14 );
					
					FOR_EACH_SITE( site )
					{
						payload[site] = SAG_to_load | SAG_to_load<<3 | SAG_to_load<<6 ;		
					}
					serial_write( CONFIG_15, payload, CUSTOMER_WRITE );
				
				//	lwait(2 MS ); // was 1 MS //comment out debug RLM
					lwait(3 MS ); // was 1 MS
					qmsmv( QMS2_GP, QMS_HIPREC, 1100, 13); //AJUSTED DUE TO GRR ISSUES, DO NOT REDUCE JDear 9/18/25
					
					groupgetresults(voffset, NUM_SITES );
					msLogResultAll(DSIndex++, voffset );	
					if(fastBin()) return( msSiteStat( MS_ALL ) ); 

					FOR_EACH_SITE( site )
					{
						voffset_VOOS[site][sag][sao] = voffset[site].value;
					}
				}
				else
				{
					DSIndex++;
					SetSubTestNumber(SubTestNmbr[DSIndex]);
				}
		}
//	}
	DSIndex+=14*7;
	SetSubTestNumber(SubTestNmbr[DSIndex]);

	//qmspedestal( QMS2_GP, QMS_PED_OFF, 1.9, QMS_0p9X );	//-0.1V to 3.9V Range of QMS
	qmsset(QMS2_GP, QMS_OFF, QMS_400KHZ );

	cbitopen( C21_QMS_MUX, C51_QMS_MUX, C24_QMS_MUX, C31_AMP_INPUTS_to_GND_DIV_or_APU );
	cbitclose(  C18_CS1M_CS2M_to_NC_or_DGS, C19_CS3M_to_NC_or_DGS );
	lwait(3 MS);

	for( csamp = 0; csamp<3; csamp++ )
	{
		//##VID Measurement##
		//input offset measurement through CSP-CSM -feb26'2025
		//VID input offset measurements not needed in CS_DC
		/*if (csamp == 0 )	{cbitclose(C29_QMSH_L_to_MUX_or_CS1); gprclosek(GPK_QMS2_to_GND_or_DIFF_GP); }
		if (csamp == 1 )	{cbitclose(C32_QMSH_L_to_MUX_or_CS2); gprclosek(GPK_QMS2_to_GND_or_DIFF_GP); }
		if (csamp == 2 )	{cbitclose(C27_QMSH_L_to_MUX_or_CS3); gprclosek(GPK_QMS0_to_GND_or_DIFF_GP); } 
		lwait(3 MS );

		qmsset(QMS0_GP, QMS_0p5V, QMS_10KHZ );
		qmsset(QMS2_GP, QMS_0p5V, QMS_10KHZ );
		lwait(3 MS );

		if (csamp == 0 || csamp == 1 ) qmsmv( QMS2_GP, QMS_HIPREC, 500, 10 );	
		if (csamp == 2 ) qmsmv( QMS0_GP, QMS_HIPREC, 500, 10 );	
		groupgetresults(cs_input_vid[csamp], NUM_SITES);



		if (csamp == 0 )	{cbitopen(C29_QMSH_L_to_MUX_or_CS1); gpropenk(GPK_QMS2_to_GND_or_DIFF_GP); }
		if (csamp == 1 )	{cbitopen(C32_QMSH_L_to_MUX_or_CS2); gpropenk(GPK_QMS2_to_GND_or_DIFF_GP); }
		if (csamp == 2 )	{cbitopen(C27_QMSH_L_to_MUX_or_CS3); gpropenk(GPK_QMS0_to_GND_or_DIFF_GP); } 
		lwait(3 MS );*/

		qmsset(QMS0_GP, QMS_5V, QMS_10KHZ );
		qmsset(QMS2_GP, QMS_5V, QMS_10KHZ );
		//##VID Measurement End##


		switch( csamp )
		{
			//apu12set(CSxM_APU[csamp], APU12_OFF, vid_1, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );

			case 0:
				qms_in = QMS2_GP;
				qms_out = QMS0_GP;

				cbitclose( C20_QMS_MUX );
				lwait(3 MS);
				
				break;
			
			case 1:
				qms_in = QMS2_GP;
				qms_out = QMS0_GP;

				cbitopen( C29_QMSH_L_to_MUX_or_CS1 );
				cbitclose( C21_QMS_MUX );
				lwait(3 MS);

				break;
			case 2:
				qms_in = QMS0_GP;
				qms_out = QMS2_GP;
	
				gpropenk( GPK_QMS2_to_GND_or_DIFF_GP );			//Ground the QMS on the output
				lwait(3 MS);

				cbitopen( C32_QMSH_L_to_MUX_or_CS2, C21_QMS_MUX );
				lwait(3 MS);
				break;
		}
		
		//FOR_EACH_SITE( site )
		//{
		//	payload[site] = 0x380;	//set the calibration bits	
		//}
		//serial_write( CONFIG_14, payload, CUSTOMER_WRITE );

		for( sag = 0; sag< 8; sag++)  
		{
			SAG_to_load = sag<<1;	//shift SAG left by 1 bit (bits 3-1 in serial register)

			for( sao = 0; sao< 14; sao++)  
			{
				if( (sag == 0 && sao == 12 ) /*|| (sag == 1 && sao == 5 )*/ || (sag == 2 && sao == 0) ||
				/*	(sag == 3 && sao == 12 ) || (sag == 4 && sao == 5 ) || (sag == 5 && sao == 0) ||
					(sag == 6 && sao == 12 ) ||*/ (sag == 7 && sao == 5 ) || (sag == 0 && sao == 5) )
				{

					//CS_exit_testmode();

					if (sao<13)
						SAO_to_load = (15-sao)<<1;		//shift SAO left by 1 bits (bits 4-2 in serial register)
					else
						SAO_to_load = 0;
					
					FOR_EACH_SITE( site )
					{
						payload[site] = SAO_to_load;		
					}
					serial_write( CONFIG_14, payload, CUSTOMER_WRITE );
					lwait(2 MS );

					FOR_EACH_SITE( site )
					{
						payload[site] = SAG_to_load | SAG_to_load << 3 | SAG_to_load << 6;	//load for all three amplifiers		
					}
					serial_write( CONFIG_15, payload, CUSTOMER_WRITE );
					//lwait(2 MS );

					FOR_EACH_SITE( site )
					{
						if( csamp == 0 )
							payload[site] = SAO_to_load | 0x080;		
						else if( csamp == 1 )
							payload[site] = SAO_to_load | 0x100;	
						else
							payload[site] = SAO_to_load | 0x200;			
					}
					serial_write( CONFIG_14, payload, CUSTOMER_WRITE );
					lwait(5 MS );


					//***Add char only not logged jdb 20240904***
					//RESULTS_STR	vout_1_char[NUM_SITES];
					//lwait(2 MS );
					////qmsmv( qms_out, QMS_HIPREC, 200, 10 ); // was 126, comment out RMACEDA DEBUG
					//qmsmv( qms_out, QMS_HIPREC, 512, 10 );
					//groupgetresults(vout_1_char, NUM_SITES);
					//***Add char only not logged***

	/*				FOR_EACH_SITE( site )
					{
						payload[site] = SAO_to_load;		
					}
					serial_write( CONFIG_14, payload, CUSTOMER_WRITE );*/


					//CS_setup_testmode( csamp, vin );

					//vid_1 = (1 - sao_values[sao])/gain_values[sag] /*+ vin*/;	//voltage to get 1V on output	add in CxM voltage
					//vid_2 = (3 - sao_values[sao])/gain_values[sag] /*+ vin*/; //voltage to get 3V on output		add in CxM voltage

					//apu12set(CSxP_APU[csamp], APU12_FV, vid_1, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
					//lwait(1 MS );

					lwait(5 MS );
					//qmsmv( qms_out, QMS_HIPREC, 200, 10 ); // was 126, comment out RMACEDA DEBUG
					qmsmv( qms_out, QMS_HIPREC, 1100, 13 );
					groupgetresults(vout_1, NUM_SITES);

					//FOR_EACH_SITE( site )
					//	vout_1[site].value -= (cs_input_vid[csamp][site].value * gain_values[sag]);


					//qmsmv( qms_in, QMS_HIPREC, 126, 5 );
					//groupgetresults(vin_1, NUM_SITES);
					try_again = 0;

					FOR_EACH_SITE( site )
					{
						if( sag == 0 && sao == 5 )
						{
							sao_data[site][csamp][sag][sao] = vout_1[site].value;
							//cs_gain_10x[site][csamp]			= gain_calc[site][csamp];
							cs_offset_error_1p25V[site][csamp]	= (sao_data[site][csamp][sag][sao] - voffset_VOOS[site][0][sao]) / gain_values[sag];

							if((1000*cs_offset_error_1p25V[site][csamp])>0.9 || (1000*cs_offset_error_1p25V[site][csamp])<-0.9 )
								try_again = 1;	
						}
	
					}

					if(try_again)
					{

						FOR_EACH_SITE( site )
						{
							payload[site] = SAO_to_load;		
						}
						serial_write( CONFIG_14, payload, CUSTOMER_WRITE );
						lwait(2 MS );

						FOR_EACH_SITE( site )
						{
							if( csamp == 0 )
								payload[site] = SAO_to_load | 0x080;		
							else if( csamp == 1 )
								payload[site] = SAO_to_load | 0x100;	
							else
								payload[site] = SAO_to_load | 0x200;			
						}
						serial_write( CONFIG_14, payload, CUSTOMER_WRITE );
						lwait(5 MS );

						qmsmv( qms_out, QMS_HIPREC, 512, 10 );
						groupgetresults(vout_1, NUM_SITES);

						FOR_EACH_SITE( site )
						{
							sao_data[site][csamp][sag][sao] = vout_1[site].value;
							cs_offset_error_1p25V[site][csamp]	= (sao_data[site][csamp][sag][sao] - voffset_VOOS[site][0][sao]) / gain_values[sag];

							if((1000*cs_offset_error_1p25V[site][csamp])>0.9 || (1000*cs_offset_error_1p25V[site][csamp])<-0.9 )
								vout_1[site].value = vout_1[site].value;
						}


						
					}
					

							
					//apu12set(CSxP_APU[csamp], APU12_FV, vid_2, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
					//lwait(1 MS );

					//qmsmv( qms_out, QMS_HIPREC, 126, 5 );
					//groupgetresults(vout_2, NUM_SITES);
					
					//qmsmv( qms_in, QMS_HIPREC, 126, 5 );
					//groupgetresults(vin_2, NUM_SITES);

					//apu12set(APU_CSxP_GP, APU12_FV, vin, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
	//				apu12set(APU_CSxM_GP, APU12_FV, vin, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
					
					FOR_EACH_SITE( site )
					{
						//gain_calc[site][csamp] = ( vout_2[site].value - vout_1[site].value ) / ( vin_2[site].value - vin_1[site].value );	
						offset_calc[site][csamp] = vout_1[site].value /*- vin_1[site].value*gain_calc[site][csamp]*/;
						//offset_calc[site][csamp] = vout_1[site].value - cs_input_vid[csamp][site].value*gain_calc[site][csamp]; //added to prepare for Input VID
					}
					
					//msLogResultAll(DSIndex++, vout_1 );
					//msLogResultAll(DSIndex++, vout_2 );
					DSIndex+=2;
					SetSubTestNumber(SubTestNmbr[DSIndex]);
					
					FOR_EACH_SITE( site )
					{
						if( sao == 13 )
							offset_calc[site][csamp]*=1E3;	//this one is datalogged in mV
						
						msLogResult( site, DSIndex, offset_calc[site][csamp] );
						//msLogResult( site, DSIndex+1, gain_calc[site][csamp] );
						//msLogResult( site, DSIndex+2, (1-gain_calc[site][csamp]/gain_values[sag])*100 );	//gain error

						sao_data[site][csamp][sag][sao] = offset_calc[site][csamp];

						if( sag == 0 && sao == 5 )
						{
							//cs_gain_10x[site][csamp]			= gain_calc[site][csamp];
							cs_offset_error_1p25V[site][csamp]	= (sao_data[site][csamp][sag][sao] - voffset_VOOS[site][0][sao]) / gain_values[sag];

							if((1000*cs_offset_error_1p25V[site][csamp])>1 )
								cs_offset_error_1p25V[site][csamp]=cs_offset_error_1p25V[site][csamp];

							VOOS_offset_1p25V[site]				= voffset_VOOS[site][0][sao];
						}

					}
					DSIndex+=3;
					SetSubTestNumber(SubTestNmbr[DSIndex]);
					if(fastBin()) return( msSiteStat( MS_ALL ) ); 


				}
				else
				{
					DSIndex+=5;
					SetSubTestNumber(SubTestNmbr[DSIndex]);
				}

			}	
		}//end of sag loop
		//apu12set(CSxM_APU[csamp], APU12_FV, 0.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
	}//end of csamp loop

	qmsset(qms_out, QMS_OFF, QMS_4MHZ );

	qmsset(qms_in, QMS_OFF, QMS_4MHZ );

	gpropenk(	GPK_QMS2_to_GND_or_DIFF_GP,			
				GPK_QMS0_to_GND_or_DIFF_GP );		

	cbitopen( C32_QMSH_L_to_MUX_or_CS2, C21_QMS_MUX, C27_QMSH_L_to_MUX_or_CS3 );
	lwait(3 MS);
	
	//CS_exit_testmode();

	for( csamp = 0; csamp<3; csamp++ )
	{
		for( sag = 0; sag< 8; sag++)  
		{
			for( sao = 0; sao< 13; sao++)  
			{
				if( (sag == 0 && sao == 12 ) /*|| (sag == 1 && sao == 5 )*/ || (sag == 2 && sao == 0) ||
				/*	(sag == 3 && sao == 12 ) || (sag == 4 && sao == 5 ) || (sag == 5 && sao == 0) ||
					(sag == 6 && sao == 12 ) ||*/ (sag == 7 && sao == 5 ) || (sag == 0 && sao == 5) )
				{
					FOR_EACH_SITE(site )
					{
						dlog_offset_delta = sao_data[site][csamp][sag][sao] - voffset_VOOS[site][0][sao] /*voffset_VOOS[site][sag][sao]*/;
						msLogResult( site, DSIndex, dlog_offset_delta*1E3);
					}
					DSIndex++;
				}
				else
				{
					DSIndex++;
					SetSubTestNumber(SubTestNmbr[DSIndex]);
				}
			}
		}
	}
	if(fastBin()) return( msSiteStat( MS_ALL )); 

	for( csamp = 0; csamp<3; csamp++ )
	{
		for( sag = 0; sag< 8; sag++)  
		{
			for( sao = 0; sao< 13; sao++)  
			{
				if( (sag == 0 && sao == 12 ) /*|| (sag == 1 && sao == 5 )*/ || (sag == 2 && sao == 0) ||
				/*	(sag == 3 && sao == 12 ) || (sag == 4 && sao == 5 ) || (sag == 5 && sao == 0) ||
					(sag == 6 && sao == 12 ) ||*/ (sag == 7 && sao == 5 ) || (sag == 0 && sao == 5) )
				{
					FOR_EACH_SITE(site )
					{
						dlog_VIOS = (sao_data[site][csamp][sag][sao] - voffset_VOOS[site][0][sao]) / gain_values[sag] ;

						msLogResult( site, DSIndex, dlog_VIOS*1E3);
					}
					DSIndex++;
				}
				else
				{
					DSIndex++;
					SetSubTestNumber(SubTestNmbr[DSIndex]);
				}
			}
		}
	}
	if(fastBin()) return( msSiteStat( MS_ALL )); 

	apu12set(APU_CSxP_GP, APU12_FV, 0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
	cbitclose( C31_AMP_INPUTS_to_GND_DIV_or_APU );
	lwait(3 MS);

	//dynamic range tests
	for( csamp = 0; csamp<3; csamp++ )
	{
		switch( csamp )
		{
			case 0:
				qms_in = QMS2_GP;
				qms_out = QMS0_GP;

				qmsset(qms_out, QMS_10V, QMS_400KHZ );
				qmsset(qms_in, QMS_0p5V, QMS_400KHZ );
				//qmspedestal( qms_out, QMS_PED_ON, 1.9, QMS_0p9X );

				gprclosek( GPK_QMS2_to_GND_or_DIFF_GP );		//float the QMS across the input
				gpropenk( GPK_QMS0_to_GND_or_DIFF_GP );		//Ground the QMS on the output (default, don't need to call)
				lwait(3 MS);

				cbitclose( C29_QMSH_L_to_MUX_or_CS1, C20_QMS_MUX );
				lwait(3 MS);

				break;
			
			case 1:
				qms_in = QMS2_GP;
				qms_out = QMS0_GP;

				qmsset(qms_out, QMS_10V, QMS_400KHZ );
				qmsset(qms_in, QMS_0p5V, QMS_400KHZ );

				cbitopen( C29_QMSH_L_to_MUX_or_CS1 );
				cbitclose( C32_QMSH_L_to_MUX_or_CS2, C21_QMS_MUX );
				lwait(3 MS);

				break;
			case 2:
				qms_in = QMS0_GP;
				qms_out = QMS2_GP;
	
				qmsset(qms_out, QMS_10V, QMS_400KHZ );
				qmsset(qms_in, QMS_0p5V, QMS_400KHZ );				
				//qmspedestal( qms_out, QMS_PED_ON, 1.9, QMS_0p9X );

				gpropenk( GPK_QMS2_to_GND_or_DIFF_GP );			//Ground the QMS on the output
				gprclosek( GPK_QMS0_to_GND_or_DIFF_GP );		//float the QMS across the input
				lwait(3 MS);

				cbitopen( C32_QMSH_L_to_MUX_or_CS2, C21_QMS_MUX );
				cbitclose( C27_QMSH_L_to_MUX_or_CS3 );
				lwait(3 MS);
				break;
		}
		lwait(2 MS );
		qmsmv( qms_in, QMS_PREC, 126,5 );	//measure the offset between forcing 0V and AGND. it may be very small, but gained by up to 50X it gets big 
		groupgetresults(gnd_offset, NUM_SITES);	//CSXM is tied to AGND, but CSxP and CSxO are referenced to DGS, a 1mV difference will cause 50mV difference on CSxO

		for( sag = 0; sag< 8; sag++)  
		{
			SAG_to_load = sag<<1;	//shift SAG left by 1 bit (bits 3-1 in serial register)
			FOR_EACH_SITE( site )
			{
				payload[site] = 0;	//SAO = 0			
			}
			serial_write( CONFIG_14, payload, CUSTOMER_WRITE );

			FOR_EACH_SITE( site )
			{
				payload[site] = SAG_to_load | SAG_to_load<<3 | SAG_to_load<<6 ;		
			}
			serial_write( CONFIG_15, payload, CUSTOMER_WRITE );

			if( sag == 0 )
			{
				start = 0;
				stop = 4;
			}
			else
			{
				start = 1;
				stop = 3;
			}

			for(vcsp_cnt=start; vcsp_cnt<stop; vcsp_cnt++)
			{					
				if (vcsp_cnt==0 || vcsp_cnt==1)
					apu12set(APU_CSxO_GP, APU12_FI, 0.100, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
				if (vcsp_cnt==2 || vcsp_cnt==3)
					apu12set(APU_CSxO_GP, APU12_FI, -0.100, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
				
				FOR_EACH_SITE( site )
				{
					if( vcsp_cnt == 0 )
						accum_apu[site].value1 /*vid_1*/ = 0.1/gain_values[sag] - gnd_offset[site].value/*+ vin*/;	//voltage to get 0.3V on output	add in Cx1M voltage
					else if ( vcsp_cnt == 1 )
						accum_apu[site].value1 /*vid_1*/ = 1.0/gain_values[sag] - gnd_offset[site].value/*+ vin*/;	//voltage to get 1V on output	add in Cx1M voltage
					else if ( vcsp_cnt == 2 )
						accum_apu[site].value1 /*vid_1*/ = 4.0/gain_values[sag] - gnd_offset[site].value/*+ vin*/;	//voltage to get 4V on output	add in Cx1M voltage
					else
						accum_apu[site].value1 /*vid_1*/ = 5.0/gain_values[sag] - gnd_offset[site].value/*+ vin*/;	//voltage to get 4.8V on output	add in Cx1M voltage
				}
				groupsetaccumulator( accum_apu, NUM_SITES );
				apu12set(CSxP_APU[csamp], APU12_FV, USE_ACCUM, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );

				lwait(1 MS);
				qmsmv( qms_out, QMS_PREC, 126, 5 ); 
				groupgetresults(csamp_reslts[vcsp_cnt], NUM_SITES);	
		
				if( sag != 0 && vcsp_cnt == 1 )
					SetSubTestNumber(SubTestNmbr[++DSIndex]);

				msLogResultAll(DSIndex++, csamp_reslts[vcsp_cnt] );
				if(fastBin()) return( msSiteStat( MS_ALL ) );

				if( sag != 0 && vcsp_cnt == 2 )
					SetSubTestNumber(SubTestNmbr[++DSIndex]);
			
				qmsmv( qms_in, QMS_PREC, 126, 5 );

				if( vcsp_cnt == 0 )
					groupgetresults(vin_0, NUM_SITES);
				else if( vcsp_cnt == 1 )
					groupgetresults(vin_1, NUM_SITES);
				else if( vcsp_cnt == 2 )
					groupgetresults(vin_2, NUM_SITES);
				else if( vcsp_cnt == 3 )
					groupgetresults(vin_3, NUM_SITES);

				apu12set(APU_CSxP_GP, APU12_FV, vin, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
//				apu12set(APU_CSxM_GP, APU12_FV, vin, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
				
			}

			FOR_EACH_SITE(site )
			{
				av[csamp] = (csamp_reslts[2][site].value-csamp_reslts[1][site].value)/(vin_2[site].value - vin_1[site].value);
				
				if( sag == 0 )
					nonl[csamp]= ((vin_2[site].value-vin_1[site].value)*(csamp_reslts[3][site].value-csamp_reslts[0][site].value))/((vin_3[site].value-vin_0[site].value)*(csamp_reslts[2][site].value-csamp_reslts[1][site].value))-1;
			
				msLogResult( site, DSIndex,		av[csamp] );	
				msLogResult( site, DSIndex+1,	((av[csamp]-gain_values[sag])/gain_values[sag])*100 );
				if( sag == 0 )
					msLogResult( site, DSIndex+2,	nonl[csamp]*100 );

				if( sag == 0 )
					cs_gain_10x[site][csamp] = av[csamp];
			
			}	// end FOR_EACH_SITE			
			DSIndex+=3;
			SetSubTestNumber(SubTestNmbr[DSIndex]);
			if(fastBin()) return( msSiteStat( MS_ALL ) );

		}//end of sag loop
		//qmspedestal( qms_out, QMS_PED_OFF, 1.9, QMS_0p9X );
	}
	gpropenk(	GPK_QMS2_to_GND_or_DIFF_GP,			
				GPK_QMS0_to_GND_or_DIFF_GP );		
	lwait(3 MS);

	cbitopen( C32_QMSH_L_to_MUX_or_CS2, C21_QMS_MUX, C27_QMSH_L_to_MUX_or_CS3, C29_QMSH_L_to_MUX_or_CS1, C27_QMSH_L_to_MUX_or_CS3 );
	cbitopen(  C18_CS1M_CS2M_to_NC_or_DGS, C19_CS3M_to_NC_or_DGS );
	lwait(3 MS);
	
	apu12set(APU_CSxP_GP, APU12_FV, vin, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
	apu12set(APU_CSxM_GP, APU12_FV, vin, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );

	//////////////// for CMrange
	//for( csamp = 0; csamp<3; csamp++ )
	//{		
	//	switch( csamp )
	//	{
	//		case 0:
	//			qms_in = QMS2_GP;
	//			qms_out = QMS0_GP;

	//			qmsset(qms_out, QMS_5V, QMS_400KHZ );
	//			//qmsset(qms_in, QMS_0p5V, QMS_400KHZ );

	//			gprclosek( GPK_QMS2_to_GND_or_DIFF_GP );		//float the QMS across the input
	//			//gpropenk( GPK_QMS0_to_GND_or_DIFF_GP );		//Ground the QMS on the output (default, don't need to call)

	//			cbitclose( /*C29_QMSH_L_to_MUX_or_CS1,*/ C20_QMS_MUX );
	//			break;
	//		
	//		case 1:
	//			qms_in = QMS2_GP;
	//			qms_out = QMS0_GP;

	//			qmsset(qms_out, QMS_5V, QMS_400KHZ );
	//			//qmsset(qms_in, QMS_0p5V, QMS_400KHZ );

	//			//gprclosek( GPK_QMS2_to_GND_or_DIFF_GP );		//float the QMS across the input (no change from CS1)
	//			//gpropenk( GPK_QMS0_to_GND_or_DIFF_GP );		//Ground the QMS on the output	(no change from CS1)

	//			//cbitopen( C29_QMSH_L_to_MUX_or_CS1 );
	//			cbitclose( /*C32_QMSH_L_to_MUX_or_CS2, */C21_QMS_MUX );

	//			break;
	//		case 2:
	//			qms_in = QMS0_GP;
	//			qms_out = QMS2_GP;
	//
	//			qmsset(qms_out, QMS_5V, QMS_400KHZ );
	//			//qmsset(qms_in, QMS_0p5V, QMS_400KHZ );				

	//			gpropenk( GPK_QMS2_to_GND_or_DIFF_GP );			//Ground the QMS on the output
	//			gprclosek( GPK_QMS0_to_GND_or_DIFF_GP );		//float the QMS across the input

	//			cbitopen( /*C32_QMSH_L_to_MUX_or_CS2,*/ C21_QMS_MUX );
	//			//cbitclose( C27_QMSH_L_to_MUX_or_CS3 );
	//			break;
	//	}

	//	for( vcm = 0; vcm< 2; vcm++)	
	//	{
	//		//for( sao = 0; sao< 2; sao++)  
	//		//{
	//			sao=0;
	//			for( vcsp_cnt =0; vcsp_cnt<4; vcsp_cnt++)
	//			{
	//				switch (sao) 
	//				{
	//					case 0:			//SAO=3 SAG=0
	//						SAO_to_load = (3)<<5;		//shift SAG left by 5 bits (bits 8-5 in serial register)
	//						FOR_EACH_SITE( site )
	//						{
	//							payload[site] = SAO_to_load;	//SAG = 0			
	//						}
	//						serial_write( CONFIG_7, payload, CUSTOMER_WRITE );
	//					
	//						if (vcm==0)
	//						{
	//							apu12set(CSxM_APU[csamp], APU12_FV, csm_cmrr_m1_offp1[vcsp_cnt], APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
	//							apu12set(CSxP_APU[csamp], APU12_FV, csp_cmrr_m1_offp1[vcsp_cnt], APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
	//							diff1 = (csp_cmrr_m1_offp1[2] - csm_cmrr_m1_offp1[2]) - (csp_cmrr_m1_offp1[1] - csm_cmrr_m1_offp1[1]);
	//							diff2 = (csp_cmrr_m1_offp1[3] - csm_cmrr_m1_offp1[3]) - (csp_cmrr_m1_offp1[0] - csm_cmrr_m1_offp1[0]);
	//						}
	//						else
	//						{
	//							apu12set(CSxM_APU[csamp], APU12_FV, csm_cmrr_2p0_offp1[vcsp_cnt], APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
	//							apu12set(CSxP_APU[csamp], APU12_FV, csp_cmrr_2p0_offp1[vcsp_cnt], APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
	//							diff1 = (csp_cmrr_2p0_offp1[2] - csm_cmrr_2p0_offp1[2]) - (csp_cmrr_2p0_offp1[1] - csm_cmrr_2p0_offp1[1]);
	//							diff2 = (csp_cmrr_2p0_offp1[3] - csm_cmrr_2p0_offp1[3]) - (csp_cmrr_2p0_offp1[0] - csm_cmrr_2p0_offp1[0]);
	//						}
	//						break;   // Offset sao3 or 100mv with gain of 10

	//					case 1:		//SAO =15
	//						SAO_to_load = (15)<<5;		//shift SAG left by 5 bits (bits 8-5 in serial register)
	//						FOR_EACH_SITE( site )
	//						{
	//							payload[site] = SAO_to_load;	//SAG = 0			
	//						}
	//						serial_write( CONFIG_7, payload, CUSTOMER_WRITE );
	//						if (vcm==0)
	//						{
	//							apu12set(CSxM_APU[csamp], APU12_FV, csm_cmrr_m1_off2p5[vcsp_cnt], APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
	//							apu12set(CSxP_APU[csamp], APU12_FV, csp_cmrr_m1_off2p5[vcsp_cnt], APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
	//							diff1 = (csp_cmrr_m1_off2p5[2] - csm_cmrr_m1_off2p5[2]) - (csp_cmrr_m1_off2p5[1] - csm_cmrr_m1_off2p5[1]);
	//							diff2 = (csp_cmrr_m1_off2p5[3] - csm_cmrr_m1_off2p5[3]) - (csp_cmrr_m1_off2p5[0] - csm_cmrr_m1_off2p5[0]);

	//						}
	//						else
	//						{
	//							apu12set(CSxM_APU[csamp], APU12_FV, csm_cmrr_2p0_off2p5[vcsp_cnt], APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
	//							apu12set(CSxP_APU[csamp], APU12_FV, csp_cmrr_2p0_off2p5[vcsp_cnt], APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
	//							diff1 = (csp_cmrr_2p0_off2p5[2] - csm_cmrr_2p0_off2p5[2]) - (csp_cmrr_2p0_off2p5[1] - csm_cmrr_2p0_off2p5[1]);
	//							diff2 = (csp_cmrr_2p0_off2p5[3] - csm_cmrr_2p0_off2p5[3]) - (csp_cmrr_2p0_off2p5[0] - csm_cmrr_2p0_off2p5[0]);
	//						}
	//						break;   // Offset sao15 or 2.5V with gain of 10
	//  				}
	//		
	//				qmsset(qms_out, QMS_5V, QMS_400KHZ );
	//				lwait(3 MS);
	//				qmsmv( qms_out, QMS_HIPREC, 126, 5 );
	//				groupgetresults(csamp_reslts[vcsp_cnt], NUM_SITES);					
	//				
	//				msLogResultAll(DSIndex++, csamp_reslts[vcsp_cnt] );

	//				/*qmsmv( qms_in, QMS_PREC, 126, 5 );
	//				if( vcsp_cnt == 0 )
	//					groupgetresults(vin_0, NUM_SITES);
	//				else if( vcsp_cnt == 1 )
	//					groupgetresults(vin_1, NUM_SITES);
	//				else if( vcsp_cnt == 2 )
	//					groupgetresults(vin_2, NUM_SITES);
	//				else if( vcsp_cnt == 3 )
	//					groupgetresults(vin_3, NUM_SITES);*/

	//				apu12set(APU_CSxP_GP, APU12_FV, vin, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
	//				apu12set(APU_CSxM_GP, APU12_FV, vin, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );

	//
	//			}

 //				FOR_EACH_SITE(site )
	//			{
	//				av[csamp] = (csamp_reslts[2][site].value-csamp_reslts[1][site].value)/(diff1);
	//				nonl[csamp]= ((diff1)*(csamp_reslts[3][site].value-csamp_reslts[0][site].value))/((diff2)*(csamp_reslts[2][site].value-csamp_reslts[1][site].value))-1;
	//				
	//				msLogResult( site, DSIndex,		av[csamp] );	
	//				msLogResult( site, DSIndex+1,	nonl[csamp]*100 );// Sx -5V
	//			
	//			}	// end FOR_EACH_SITE
	//						
	//			DSIndex+=2;
	//			if(fastBin()) return( msSiteStat( MS_ALL ) );
	//			SetSubTestNumber( SubTestNmbr[DSIndex] );
	//		//}//end of sao loop
	//		DSIndex+=6;
	//		SetSubTestNumber(SubTestNmbr[DSIndex]);
	//	}
	//}
	//if(fastBin()) return( msSiteStat( MS_ALL ) );

	//gpropenk(	GPK_QMS2_to_GND_or_DIFF_GP,			
	//			GPK_QMS0_to_GND_or_DIFF_GP );		

	//cbitopen( C32_QMSH_L_to_MUX_or_CS2, C21_QMS_MUX, C27_QMSH_L_to_MUX_or_CS3 );

	//SAO_to_load = 15<<5;	//default case
	//SAG_to_load = 2<<1;		//default case

	//FOR_EACH_SITE( site )
	//{
	//	payload[site] = SAO_to_load | SAG_to_load;					
	//}
	//serial_write( CONFIG_7, payload, CUSTOMER_WRITE );	
	DSIndex+= 24*3;
	SetSubTestNumber(SubTestNmbr[DSIndex]);
	////////////////////////////////////////////////////////////
	//	ibias 
	////////////////////////////////////////////////////////////


	cbitopen(	C26_BUFFER_OUTPUT_MUX,
				C28_20X_DIVIDER_to_P_or_BYPASSED,
				C36_BUFFER_OUTPUT_MUX );

	cbitopen(	C10_CSxM_to_AGND_or_APU);
	lwait(3 MS);

	for( levels = 0; levels<4; levels++ )
	{
		apu12set(APU_CSxM_GP, APU12_FV, ibias_V[levels], APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
		//lwait(1 MS);
		apu12set(APU_CSxP_GP, APU12_FV, ibias_V[levels], APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
		lwait(1 MS);
		apu12mi( APU_CSxP_GP, APU12_MI_1X, 21 , 10 );
		groupgetresults(ibiasprslts, NUM_SITES*3);
		msScaleDataAll( 1000, ibiasprslts, NUM_SITES*3 );//ibiasp
		for( i=0; i<3; i++ )
			msLogResultAll(DSIndex++, ibiasprslts, NUM_SITES*3, i, 3 );
		if(fastBin()) return( msSiteStat( MS_ALL ) );
		
		//lwait(1 MS);
		apu12mi( APU_CSxM_GP, APU12_MI_1X, 21 , 10 );//ibiasm with lo gain low offset programmed
		groupgetresults(ibiasmrslts, NUM_SITES*3);
		msScaleDataAll( 1000, ibiasmrslts, NUM_SITES*3 );
		for( i=0; i<3; i++ )
			msLogResultAll(DSIndex++, ibiasmrslts, NUM_SITES*3, i, 3 );
		if(fastBin()) return( msSiteStat( MS_ALL ) );
		
		////////////////////////////////////////////////////////////
		//	Datalog gain with offset
		////////////////////////////////////////////////////////////

		FOR_EACH_SITE(site )
		{
			msLogResult( site, DSIndex,(ibiasprslts[site*3].value - ibiasmrslts[site*3].value));
			msLogResult( site, DSIndex+1,(ibiasprslts[site*3+1].value - ibiasmrslts[site*3+1].value));
			msLogResult( site, DSIndex+2,(ibiasprslts[site*3+2].value - ibiasmrslts[site*3+2].value));
		}
		DSIndex+=3;
	}

	DSIndex = DSIndex + 9;
	SetSubTestNumber(SubTestNmbr[DSIndex]);

	//cbitclose(	C10_CSxM_to_AGND_or_APU);
	lwait(3 MS);

	cbitclose(	C26_BUFFER_OUTPUT_MUX,
				C28_20X_DIVIDER_to_P_or_BYPASSED,
				C36_BUFFER_OUTPUT_MUX );
	lwait(3 MS);

	////////////////////////////////////////////////////
	// Output sink DC
	////////////////////////////////////////////////////
	SAO_to_load = 11<<1;	//1.5V
	SAG_to_load = 2<<1;		//20

	/*FOR_EACH_SITE( site )
	{
		payload[site] = SAO_to_load | SAG_to_load;					
	}
	serial_write( CONFIG_7, payload, CUSTOMER_WRITE );	*/
	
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

	//lwait(1 MS );
	apu12set(APU_CSxP_GP, APU12_FV, vin, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	apu12set(APU_CSxM_GP, APU12_FV, vin, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	cbitopen( C31_AMP_INPUTS_to_GND_DIV_or_APU );	//short M to P and GND
	lwait(3 MS);
	
	apu12set(APU_CSxO_GP, APU12_FI, -0.01, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );	
	lwait(3 MS);
	apu12mv( APU_CSxO_GP, 21, 10 );
	groupgetresults(results3,NUM_SITES*3);

	FOR_EACH_SITE( site )
	{
		for( i=0; i<3; i++ )
		{
			if( results3[site*3+i].value > 0 && results3[site*3+i].value < 5.5 )
			{
				accum_apu[site*3+i].value1 = results3[site*3+i].value + 0.02;	//force 10mV more than output
			}
			else
				accum_apu[site*3+i].value1 = 0.0;
		}
	}
	groupsetaccumulator( accum_apu, NUM_SITES*3 );
	
	apu12set(APU_CSxO_GP, APU12_FV, USE_ACCUM, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );	
	lwait(1 MS);
	apu12mi(APU_CSxO_GP,APU12_MI_1X,21, 10 );
	groupgetresults(results3,NUM_SITES*3);
	msScaleDataAll(1E3, results3, NUM_SITES*3);
	for( i=0; i<3; i++ )
		msLogResultAll(DSIndex++, results3, NUM_SITES*3, i, 3 );
	if(fastBin()) return( msSiteStat( MS_ALL ) );
	cbitclose( C31_AMP_INPUTS_to_GND_DIV_or_APU );
	lwait(3 MS);

	////////////////////////////////////////////////////
	// Output sink DC (boosted)
	////////////////////////////////////////////////////
	SAO_to_load = 11<<1;	//1.5V
	SAG_to_load = 1<<1;		//20

	/*FOR_EACH_SITE( site )
	{
		payload[site] = SAO_to_load | SAG_to_load;					
	}
	serial_write( CONFIG_7, payload, CUSTOMER_WRITE );	*/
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
	//lwait(1 MS );

	apu12set(APU_CSxP_GP, APU12_FV, vin-0.05, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	apu12set(APU_CSxM_GP, APU12_FV, vin, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	vo=1.5;
	apu12set(APU_CSxO_GP, APU12_FV, vo, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );	
	lwait(1 MS);
	apu12mi(APU_CSxO_GP,APU12_MI_1X,21, 10 );
	groupgetresults(results3,NUM_SITES*3);
	for( i=0; i<3; i++ )
		msLogResultAll(DSIndex++, results3, NUM_SITES*3, i, 3 );
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	////////////////////////////////////////////////////
	// Output source DC
	////////////////////////////////////////////////////
	SAO_to_load = 13<<1;		//2.0V
	SAG_to_load = 2<<1;			//20
	
	//FOR_EACH_SITE( site )
	//{
	//	payload[site] = SAO_to_load | SAG_to_load;					
	//}
	//serial_write( CONFIG_7, payload, CUSTOMER_WRITE );	
	//lwait(1 MS );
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

	apu12set(APU_CSxP_GP, APU12_FV, vin, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	apu12set(APU_CSxM_GP, APU12_FV, vin, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	vo=1.5;
	apu12set(APU_CSxO_GP, APU12_FV, vo, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );	
	lwait(1 MS );
	apu12mi(APU_CSxO_GP,APU12_MI_1X,21, 10 );
	groupgetresults(results4,NUM_SITES*3);
	for( i=0; i<3; i++ )
		msLogResultAll(DSIndex++, results4, NUM_SITES*3, i, 3 );
	if(fastBin()) return( msSiteStat( MS_ALL ) );
	

	////////////////////////////////////////////////////
	// Output Clamp Test
	////////////////////////////////////////////////////
	apu12set(APU_CSxP_GP, APU12_FV, 0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	apu12set(APU_CSxM_GP, APU12_FV, 0.5, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );	//high enough to rail comparator
	apu12set(APU_CSxO_GP, APU12_FI, 0.1 /*2*/, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );

	lwait(1 MS );

	apu12mv( APU_CSxO_GP, 21, 10 );
	groupgetresults(results4,NUM_SITES*3);
	for( i=0; i<3; i++ )
		msLogResultAll(DSIndex++, results4, NUM_SITES*3, i, 3 );
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	apu12set(APU_CSxP_GP, APU12_FV, 0.5, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );	//high enough to rail comparator
	apu12set(APU_CSxM_GP, APU12_FV, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );	
	apu12set(APU_CSxO_GP, APU12_FI, -0.1/*-2*/, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );

	lwait(1 MS );

	apu12mv( APU_CSxO_GP, 21, 10 );
	groupgetresults(results4,NUM_SITES*3);
	for( i=0; i<3; i++ )
		msLogResultAll(DSIndex++, results4, NUM_SITES*3, i, 3 );
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	FOR_EACH_SITE( site )
	{
		for( i=0; i<3; i++ )
			accum_apu[site*3 + i].value1 = results4[site*3 + i].value;

	}
	groupsetaccumulator( accum_apu, NUM_SITES*3);

	apu12set(APU_CSxO_GP, APU12_FV, USE_ACCUM, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	lwait(1 MS );
	apu12mi( APU_CSxO_GP, APU12_MI_1X, 21, 10 );
	groupgetresults(results4,NUM_SITES*3);
	for( i=0; i<3; i++ )
		msLogResultAll(DSIndex++, results4, NUM_SITES*3, i, 3 );
	if(fastBin()) return( msSiteStat( MS_ALL ) );
	
	apu12set(APU_CSxO_GP, APU12_OFF, 0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );


	//this starts the new CMRR tests
	apu12set(APU_CSxP_GP, APU12_OFF, 0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	apu12set(APU_CSxM_GP, APU12_OFF, 0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );	
	
	if( location == PACKAGETEST )
	{
		cbitclose(	C23_DPIN_to_K28_or_DIVIDER,
					C28_20X_DIVIDER_to_P_or_BYPASSED);
	}

	cbitopen(	C31_AMP_INPUTS_to_GND_DIV_or_APU );
	cbitopen( C32_QMSH_L_to_MUX_or_CS2, C29_QMSH_L_to_MUX_or_CS1, C27_QMSH_L_to_MUX_or_CS3 );
	cbitclose( C10_CSxM_to_AGND_or_APU );
	lwait(3 MS);
	apu12set(APU_CSxM_GP, APU12_FV, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );	
	//this starts the new CMRR tests
	for( csamp = 0; csamp<3; csamp++ )
	{		
		switch( csamp )
		{
			case 0:
				qms_in = QMS2_GP;
				qms_out = QMS0_GP;

				qmsset(qms_out, QMS_5V, QMS_400KHZ );
				qmsset(qms_in, QMS_0p5V, QMS_400KHZ );

				gprclosek( GPK_QMS2_to_GND_or_DIFF_GP );		//float the QMS across the input
				lwait(3 MS);

				cbitclose( /*C29_QMSH_L_to_MUX_or_CS1, */C20_QMS_MUX );
				lwait(3 MS);
				break;
			
			case 1:
				qms_in = QMS2_GP;
				qms_out = QMS0_GP;

				qmsset(qms_out, QMS_5V, QMS_400KHZ );
				qmsset(qms_in, QMS_0p5V, QMS_400KHZ );

				cbitclose( /*C32_QMSH_L_to_MUX_or_CS2,*/ C21_QMS_MUX );
				lwait(3 MS);

				break;
			case 2:
				qms_in = QMS0_GP;
				qms_out = QMS2_GP;
	
				qmsset(qms_out, QMS_5V, QMS_400KHZ );
				qmsset(qms_in, QMS_0p5V, QMS_400KHZ );				

				gpropenk( GPK_QMS2_to_GND_or_DIFF_GP );			//Ground the QMS on the output
				gprclosek( GPK_QMS0_to_GND_or_DIFF_GP );		//float the QMS across the input
				lwait(3 MS);

				cbitopen( /*C32_QMSH_L_to_MUX_or_CS2,*/ C21_QMS_MUX );
				lwait(3 MS);
				break;
		}
		for( sag = 0; sag< 8; sag++)  
		{
			if( /*sag == 0 ||*/ sag == 2 /*|| sag == 7*/ )
			{

				switch (sag)	
				{
					case 0:		  g=10;break;		
					case 1:		  g=15;break;		
					case 2:		  g=20;break;		
					case 3:		  g=25;break;		
					case 4:		  g=30;break;		
					case 5:		  g=35;break;		
					case 6:		  g=40;break;		
					case 7:		  g=50;break;		
				}
				
				SAO_to_load = 15<<1;	
				SAG_to_load = sag<<1;		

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

				for(vcsm_step =0; vcsm_step<2; vcsm_step++)
				{					
					apu12set(CSxM_APU[csamp], APU12_FV, csm_cmrr_step[vcsm_step], APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
					//qmsset(qms_out, QMS_5V, QMS_400KHZ );
					lwait(1 MS);
					qmsmv( qms_out, QMS_PREC, 126, 13 );//5 to 13
					groupgetresults(csamp_reslts[vcsm_step], NUM_SITES);
				}

				if(fastBin()) return( msSiteStat( MS_ALL ) );
				
				FOR_EACH_SITE(site )
				{
					acm[csamp]=(csamp_reslts[0][site].value-csamp_reslts[1][site].value);
					if(fabs(acm[csamp]/g)<1e-6)
						acm[csamp]=g*1e-6;
					//			-20Log10( Ad / deltaVo(cm) * 1)		Ad = differetial gain, deltaVo(cm) = delta on output for VCM step, 1 = VCM step size (1V)
					cmrr[csamp]=20.0*log10(g/fabs(acm[csamp])*1);//vcm step works here as 1-0
					
					msLogResult( site, DSIndex,		csamp_reslts[1][site].value);
					msLogResult( site, DSIndex+1,	acm[csamp]*1000 );	//datalog as nono or micro remember
					msLogResult( site, DSIndex+2,	cmrr[csamp]);
				
				}	// end FOR_EACH_SITE
				DSIndex+=3;
				if(fastBin()) return( msSiteStat( MS_ALL ) );
			}
			else
			{
				DSIndex+=3;
				SetSubTestNumber(SubTestNmbr[DSIndex]);
			}
		}//end of sag loop
	}
	gpropenk(	GPK_QMS2_to_GND_or_DIFF_GP,			
				GPK_QMS0_to_GND_or_DIFF_GP );	
	lwait(3 MS);

	cbitopen( C32_QMSH_L_to_MUX_or_CS2, C21_QMS_MUX, C27_QMSH_L_to_MUX_or_CS3 );
	lwait(3 MS);

	//this starts the new PSRR tests
	apu12set(APU_CSxP_GP, APU12_OFF, 0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	apu12set(APU_CSxM_GP, APU12_OFF, 0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );	
	
	if( location == PACKAGETEST )
		cbitclose(	C23_DPIN_to_K28_or_DIVIDER,
					C28_20X_DIVIDER_to_P_or_BYPASSED );

	cbitopen(	C31_AMP_INPUTS_to_GND_DIV_or_APU );
	cbitopen( C32_QMSH_L_to_MUX_or_CS2, C29_QMSH_L_to_MUX_or_CS1, C27_QMSH_L_to_MUX_or_CS3 );
	lwait(3 MS);
	apu12set(APU_CSxM_GP, APU12_FV, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );	
	sp100setcapload(SPU3_UP4_VBB_S1_GP, SP_FV, VBB_MIN, SP_100V, SP_100MA, 3);

	apu12set( APU15_VREG_CP1_GP, APU12_FV, 0.5, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	lwait(2 MS);
	apu12set(APU15_VREG_CP1_GP, APU12_OFF, vreg, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );	// VREG
	lwait(2 MS);

	for( csamp = 0; csamp<3; csamp++ )
	{		
		switch( csamp )
		{
			case 0:
				qms_in = QMS2_GP;
				qms_out = QMS0_GP;

				qmsset(qms_out, QMS_5V, QMS_400KHZ );
				qmsset(qms_in, QMS_0p5V, QMS_400KHZ );

				gprclosek( GPK_QMS2_to_GND_or_DIFF_GP );		//float the QMS across the input
				lwait(3 MS);

				cbitclose( /*C29_QMSH_L_to_MUX_or_CS1, */C20_QMS_MUX );
				lwait(3 MS);
				break;
			
			case 1:
				qms_in = QMS2_GP;
				qms_out = QMS0_GP;

				qmsset(qms_out, QMS_5V, QMS_400KHZ );
				qmsset(qms_in, QMS_0p5V, QMS_400KHZ );

				cbitclose( /*C32_QMSH_L_to_MUX_or_CS2,*/ C21_QMS_MUX );
				lwait(3 MS);

				break;
			case 2:
				qms_in = QMS0_GP;
				qms_out = QMS2_GP;
	
				qmsset(qms_out, QMS_5V, QMS_400KHZ );
				qmsset(qms_in, QMS_0p5V, QMS_400KHZ );				

				gpropenk( GPK_QMS2_to_GND_or_DIFF_GP );			//Ground the QMS on the output
				gprclosek( GPK_QMS0_to_GND_or_DIFF_GP );		//float the QMS across the input
				lwait(3 MS);

				cbitopen( /*C32_QMSH_L_to_MUX_or_CS2,*/ C21_QMS_MUX );
				lwait(3 MS);
				break;
		}
		
		g=20;
					
		SAO_to_load = 11<<1;	//1.5 on output
		SAG_to_load = 2<<1;		//gain of 20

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

		for(vcsm_step =0; vcsm_step<2; vcsm_step++)
		{		
			if( vcsm_step == 0 )
				sp100setcapload(SPU3_UP4_VBB_S1_GP, SP_FV, VBB_MIN, SP_100V, SP_100MA, 3);
			else
				sp100setcapload(SPU3_UP4_VBB_S1_GP, SP_FV, VBB_MAX, SP_100V, SP_100MA, 3);
			
			/*lwait(2 MS );
			qmsset(qms_out, QMS_5V, QMS_400KHZ );*/
			lwait(2 MS);
			qmsmv( qms_out, QMS_PREC, 512, 13 );//5 to 13 //was 126 samples
			groupgetresults(csamp_reslts[vcsm_step], NUM_SITES);
		}

			if(fastBin()) return( msSiteStat( MS_ALL ) );
			
			FOR_EACH_SITE(site )
			{
				acm[csamp]=(csamp_reslts[0][site].value-csamp_reslts[1][site].value);
				if(fabs(acm[csamp]/g)<1e-6)
					acm[csamp]=g*1e-6;
						//	-20log10(	(delta VBB /		deltaVo(ps)) * Ad ) deltaVo(ps) = delta on output for PS step, Ad = differetial gain
				cmrr[csamp]=20.0*log10((VBB_MAX-VBB_MIN)/fabs(acm[csamp])*g);
				
				msLogResult( site, DSIndex,		csamp_reslts[1][site].value);
				msLogResult( site, DSIndex+1,	acm[csamp]*1000 );	//datalog as nono or micro remember
				msLogResult( site, DSIndex+2,	cmrr[csamp]);
			
			}	// end FOR_EACH_SITE
			DSIndex+=3;
			if(fastBin()) return( msSiteStat( MS_ALL ) );
	}

	DSIndex+=18; // skip CSenseDC_CSA_CMRO_Offset until CSenseDC_CSB_Offset_Cal_time 

	SetSubTestNumber(SubTestNmbr[DSIndex]); //#AA: Added for vid_offset monitoring
//	for (int dlogx = 0; dlogx < 3; dlogx++) 
//	{
//		msScaleDataAll( 1E3, cs_input_vid[dlogx], NUM_SITES);
//		msLogResultAll( DSIndex++, cs_input_vid[dlogx], NUM_SITES);
//	}


	gpropenk(	GPK_QMS2_to_GND_or_DIFF_GP,			
				GPK_QMS0_to_GND_or_DIFF_GP );	
	lwait(3 MS);

	cbitopen( C32_QMSH_L_to_MUX_or_CS2, C21_QMS_MUX, C27_QMSH_L_to_MUX_or_CS3 );
	lwait(3 MS);

	sp100setcapload(SPU3_UP4_VBB_S1_GP, SP_FV, VBB_NOM, SP_100V, SP_100MA, 3);
	apu12set(APU15_VREG_CP1_GP, APU12_FV, vreg, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );	// VREG

	DSIndex+=6;
	SetSubTestNumber(SubTestNmbr[DSIndex]);

	qmsset(qms_out, QMS_OFF, QMS_400KHZ );
	qmsset(qms_in,	QMS_OFF, QMS_400KHZ);

	//SenseAmpOffsetCalibrationTime( DSIndex );

	///////////
	//Cleanup
	///////////
	///////////////////////////////////////////
	//	                         H H H
	//	                         A B C  R
	//	                       E |L|L|L S
	//                         N |A|B|C T
	dpinforce("ParallelPins", "0 000000 0", DIG_HI, DIG_LO, MS_ALL );	// Sleep
	lwait(2 MS);

	apu12set( APU15_VREG_CP1_GP, APU12_FV, 5.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	lwait(2 MS);
	apu12set( APU15_VREG_CP1_GP, APU12_FV, 0.5, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	lwait(2 MS);

	apu12set(APU_CSxM_GP, APU12_OFF, vin, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
	apu12set(APU15_VREG_CP1_GP, APU12_OFF, vreg, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );	// VREG
	lwait(1 MS );

	if( location == PACKAGETEST )
	{
		cbitopen(	C23_DPIN_to_K28_or_DIVIDER,
					C28_20X_DIVIDER_to_P_or_BYPASSED );
		lwait(3 MS);
	}

	cbitopen(	C6_APU_to_RESET_or_CS1O_and_APU_to_EN_or_CS2O,
				C0_APU_to_DIAG_or_CS1P,			
				C35_APU_to_SAL_or_CS2P,		
				C37_APU_to_SBL_or_CS3O,
				C39_APU_to_SCL_or_CS3M,
				C31_AMP_INPUTS_to_GND_DIV_or_APU ); 
	lwait(3 MS);
	cbitopen( C7_2p2UF_to_BLEEDER_or_VBB, C11_2p2UF_to_BLEEDER_or_VREG );
	lwait(3 MS);

	qmsset(qms_out, QMS_OFF, QMS_400KHZ );
	qmsset(qms_in, QMS_OFF, QMS_400KHZ );

	CPP_TT_LOGGING_v2(1, 0, _DSIndex, testName); //stop TestTime Logging
	delete[] testName; testName = NULL; // Good practice to prevent dangling pointers.

    return( msSiteStat( MS_ALL ) ); // Return w/status

} // END_ETS_PRGFLOW_FUNC CS_DC

void	CS_exit_testmode()
{

	///////////////////////////////////////////
	//	                         H H H
	//	                         A B C  R
	//	                       E |L|L|L S
	//                         N |A|B|C T
	dpinforce("ParallelPins", "0 000000 0", DIG_HI, DIG_LO, MS_ALL );	// Sleep
	lwait(2 MS);

	sp100set(SPU3_UP4_VBB_S1_GP, SP_FV, 0.0, SP_30V, SP_100MA);
	lwait(500 );
	sp100set(SPU3_UP4_VBB_S1_GP, SP_FV, VBB_NOM, SP_30V, SP_100MA);

	///////////////////////////////////////////
	//	                         H H H
	//	                         A B C  R
	//	                       E |L|L|L S
	//                         N |A|B|C T
	dpinforce("ParallelPins", "0 000000 1", DIG_HI, DIG_LO, MS_ALL );	// Sleep

	lwait(1 MS );

}

void	CS_setup_testmode( int csamp, double vin )
{
	int site;

	if( csamp == 0 )
	{
		cbitopen(	C29_QMSH_L_to_MUX_or_CS1 );
		lwait(3 MS);
	}

	apu12set(APU_CSxP_GP, APU12_FV, 10, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	apu12set(APU_CSxM_GP, APU12_FV, 10, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );

	Test_Mode_Key();	// unlock the test mode registers

	apu12set(APU_CSxP_GP, APU12_FV, vin, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
	apu12set(APU_CSxM_GP, APU12_FV, vin, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );

	FOR_EACH_SITE( site )
	{
		payload[site] = 0x0; //td_FORCEVAL[] = 0
	}
	serial_write( TM_R21, payload, TEST_WRITE );

	FOR_EACH_SITE( site )
	{
		if( csamp == 0 )
			payload[site] = MUX_CSA_NOCAL;	//this muxes out a comparator, but more importantly turns off the auto cal
		else if( csamp == 1 )
			payload[site] = MUX_CSB_NOCAL;	//this muxes out a comparator, but more importantly turns off the auto cal
		else if( csamp == 2 )
			payload[site] = MUX_CSC_NOCAL;	//this muxes out a comparator, but more importantly turns off the auto cal
		else
			payload[site] = 0;

	}
	serial_write( TM_R0, payload, TEST_WRITE );

	if( csamp == 0 )
	{
		cbitclose(	C29_QMSH_L_to_MUX_or_CS1 );
		lwait(3 MS );
	}


}


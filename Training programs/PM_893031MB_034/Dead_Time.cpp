#include	"includes.h"

// Test Function: Dead_Time
ETS_PRGFLOW_FUNC Dead_Time( int DSIndex, LPCTSTR TestLabel )
{
	mark(0);

	if (location == PROBETEST && probepass == POSTBAKE) 
	    return( msSiteStat( MS_ALL ) ); // Return w/status
	
	if (limits == FT_LIMITS && temperature == ROOM)		//ZB Reduced Room Pass
		return( msSiteStat( MS_ALL ) ); // Return w/status

    //////////////////////////////////////
    // Update test numbering information
    SetTestNumber( TestNmbr[DSIndex] );
    SetSubTestNumber( SubTestNmbr[DSIndex] );

	if (location == PROBETEST)
		return( msSiteStat( MS_ALL ) ); // Return w/status


	double		//sim_bg[NUM_SITES][6],						
				hs_slew_target = 100,	
				ls_slew_target = 100,	
				trim_error[NUM_SITES],
				hs_lsb[NUM_SITES],
				ls_lsb[NUM_SITES],
				sim_error[NUM_SITES],
				calc_value[16][NUM_SITES],
				vbb, 
				Delta_Code7_Code8_LSon[NUM_OUTPUTS][NUM_SITES],
				Delta_Code7_Code8_LSoff[NUM_OUTPUTS][NUM_SITES],
				Delta_Code7_Code8_HSon[NUM_OUTPUTS][NUM_SITES],
				Delta_Code7_Code8_HSoff[NUM_OUTPUTS][NUM_SITES],
				Code7_LSon[NUM_OUTPUTS][NUM_SITES],
				Code7_LSoff[NUM_OUTPUTS][NUM_SITES],
				Code7_HSon [NUM_OUTPUTS][NUM_SITES],
				Code7_HSoff	[NUM_OUTPUTS][NUM_SITES],
				Code8_LSon[NUM_OUTPUTS][NUM_SITES],
				Code8_LSoff[NUM_OUTPUTS][NUM_SITES],
				Code8_HSon [NUM_OUTPUTS][NUM_SITES],
				Code8_HSoff	[NUM_OUTPUTS][NUM_SITES];

	int			trim_code[NUM_SITES],
				site;

	cbitclose(	OUTA_TO_BUFFER,		
				OUTB_TO_BUFFER,	
				OUTC_TO_BUFFER,
				OUTA_REMOVE_FORCE,		
				OUTB_REMOVE_FORCE,	
				FG_PWM_REMOVE_FORCE,
				FF1_TO_PULLUP,
				FF1_TO_BUFFER,
				FF1_REMOVE_FORCE,
				FF2_TO_PULLUP,
				FF2_TO_BUFFER,
				FF2_REMOVE_FORCE,
				VBB_TO_CAP);

 	mbits.set(	VBB1_MPU_c,

				//VCP_APU_c,
				VCP_SPU_c,		//spu2 to output
				_SPUB_GND_c,		//dis spu low side from ground
				VBB2_SPU_LO_c,		//reference spu to vbb2

				//VCP_SPU_c, 
				//VBB1_SPU_LO_c,
				//_SPUB_GND_c,

				OUTA_BUFFER_DCHAN_c,
				OUTB_BUFFER_DCHAN_c,
				OUTC_BUFFER_DCHAN_c,

				PWM_DCHAN_c,
				FG_DCHAN_c,

				OUTA_LOAD_SPU_c,
				OUTB_LOAD_SPU_c,     
				
				FF1_DCHAN_c,

				//////Normally NFLT MPIN 17 uses dchan 5, 
				//////but dc5 gets used OUTB_BUFFER_OUTPUT.
				//////Get unused MPIN 16 to DCHAN0
				////PIN16_DCHAN_c,		//Get unused MPIN 16 to DCHAN4.
				////PIN16_BUS_c,		//Get this unused mpin to bus.
				////NFLT_PIN17_BUS_c,	//Get NFLT to bus also.

				//PIN29_APU_c);
				PULLUP_APU_c );

	lwait( 2 MSEC );
	FA = 0;
	vbbmpu	= true;

	vbb = VBB_NOM;
	mpuset( GP_VBB_MPU, MPU_FV_LO_CHAN, MPU_40V_4A, vbb, 0.5, -0.5 );
	lwait(4 MSEC );

	FOR_EACH_SITE ( site )
	{
		Vcp_forced_Vbb12[site]=8;
		//apu12set( VCP_APU_map[site], APU12_FV, vbb + Vcp_forced_Vbb12[site], APU12_30V, APU12_100MA, APU12_PIN_TO_VI );		
		sp100set ( SPU_B_map[site], SP_FV, Vcp_forced_Vbb12[site], SP_30V, SP_10MA );
	}
		//sp100set ( SPU_B_map[site], SP_FV, Vcp_forced_Vbb12[site], SP_30V, SP_10MA );

	apu12set( GP_PU_APU, APU12_FV, FF1_PU_V, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );		// FF1 pullup			
	//sp100set( GP_PU_SPU, SP_FV, 3.3, SP_10V, SP_200MA );
	lwait( 2 MSEC );

	if ( GetUserSwitch( GP1 ) )		//if trim is enabled
	{
		FOR_EACH_SITE( site )
			payload[site] = eeprom_data[site].VBG_trim | eeprom_data[site].PLL_trim | eeprom_data[site].Ibias_trim;	//load defaults
		serial_write( SHADOW_ANALOG_TRIM, payload, 2 );
	}

	FOR_EACH_SITE( site )
		payload[site] = TEST_CNTRL_UNLOCK_CODE;
	serial_write( TEST_CNTRL_UNLOCK, payload, 2 );

	FOR_EACH_SITE( site )								
		payload[site] = TESTMODE_ENABLE;					
	serial_write( TEST_CNTRL_1, payload, 2 );

	////FOR_EACH_SITE( site )								
	////	payload[site] = 0xFF;	//turn on the charge pump
	////serial_write( 0xA5, payload, 2 );

	tmuset( TMU_AUTO, 0, TMU_POS, 0, TMU_1US, 100 );

	if ( GetUserSwitch( GP1 ) )		//if trim is enabled
	{

		FOR_EACH_SITE( site )
			payload[site] = 0x0;			
		serial_write( SHADOW_ANALOG_TRIM_2, payload, 2 );

		SlewMeas ( DCHAN5, OUT_B, 0, vbb );
		SlewMeas ( DCHAN6, OUT_A, 0, vbb );

		////SlewMeas ( DCHAN5, OUT_B, 0, vbb );		//reduced to only running these tests once for TTR
		////SlewMeas ( DCHAN6, OUT_A, 0, vbb );

		////SlewMeas ( DCHAN5, OUT_B, 0, vbb );
		////SlewMeas ( DCHAN6, OUT_A, 0, vbb );



		FOR_EACH_SITE(site)
		{
			//if ( package == ET_32 ) //Coach
			//	outputtiming.LSon[0][site]+=10;	
			//else
				outputtiming.LSon[0][site]+=20;		//fudge factor
			
			msLogResult( site, DSIndex,		outputtiming.LSon[0][site]);
			msLogResult( site, DSIndex+1,	outputtiming.LSoff[0][site]);	
			msLogResult( site, DSIndex+2,	outputtiming.HSon[0][site]);
			msLogResult( site, DSIndex+3,	outputtiming.HSoff[0][site]);		//add in fudge factor based on bench correlation
		}
		DSIndex+=4;
		SetSubTestNumber( SubTestNmbr[DSIndex] ); //Test 85.5
		if fastBin()	return( msSiteStat( MS_ALL ) );


		if(characterization)
		{
			for (int i = 1; i < SLEW_TRIMS; i++)
			{
					lwait(4 MSEC);

					FOR_EACH_SITE( site )
					{
						payload[site] = (i<<12) | 
										(i<<8);
					}
				
					serial_write( SHADOW_ANALOG_TRIM_2, payload, 2 );

					SlewMeas ( DCHAN5, OUT_B, i, vbb );

			}


			for (int i = 1; i < SLEW_TRIMS; i++)
			{
					lwait(4 MSEC);

					FOR_EACH_SITE( site )
					{
						payload[site] = (i<<12) | 
										(i<<8);
					}
				
					serial_write( SHADOW_ANALOG_TRIM_2, payload, 2 );

					SlewMeas ( DCHAN6, OUT_A, i, vbb );
			}
		}


		FOR_EACH_SITE( site )
		{
			//LS
			trim_error[site] = fabs(outputtiming.LSon[0][site] - ls_slew_target);			// initialize error
			trim_code[site] = 0;															// initialize trim choice

			for (int calc_cnt = 1; calc_cnt < SLEW_TRIMS; calc_cnt++)
			{

					if(!characterization)
					{
						//lookup table from DE
						switch( calc_cnt )
						{		
							case 1:							  
								calc_value[calc_cnt][site] =  outputtiming.LSon[0][site]*0.94;	
								break;
							case 2:							  
								calc_value[calc_cnt][site] =  outputtiming.LSon[0][site]*0.87;			
								break;
							case 3:
								calc_value[calc_cnt][site] =  outputtiming.LSon[0][site]*0.82;
								break;
							case 4:							  
								calc_value[calc_cnt][site] =  outputtiming.LSon[0][site]*0.78;						
								break;
							case 5:
								calc_value[calc_cnt][site] =  outputtiming.LSon[0][site]*0.73;
								break;
							case 6:
								calc_value[calc_cnt][site] =  outputtiming.LSon[0][site]*0.69; 
								break;
							case 7:
								calc_value[calc_cnt][site] =  outputtiming.LSon[0][site]*0.66; 
								break;
							case 8:							
								calc_value[calc_cnt][site] =  outputtiming.LSon[0][site]*1.75;				
								break;
							case 9:
								calc_value[calc_cnt][site] =  outputtiming.LSon[0][site]*1.59; 
								break;
							case 10:
								calc_value[calc_cnt][site] =  outputtiming.LSon[0][site]*1.46; 
								break;
							case 11:
								calc_value[calc_cnt][site] =  outputtiming.LSon[0][site]*1.36; 
								break;
							case 12:
								calc_value[calc_cnt][site] =  outputtiming.LSon[0][site]*1.28; 
								break;						 
							case 13:						 
								calc_value[calc_cnt][site] =  outputtiming.LSon[0][site]*1.22; 	 
								break;						 
							case 14:						 
								calc_value[calc_cnt][site] =  outputtiming.LSon[0][site]*1.13; 		 
								break;						 
							case 15:						 
								calc_value[calc_cnt][site] =  outputtiming.LSon[0][site]*1.06; 	 
								break;		
						}
					}

				if(characterization)
					calc_value[calc_cnt][site]=outputtiming.LSon[calc_cnt][site];

				sim_error[site] = (calc_value[calc_cnt][site] - ls_slew_target);						
				msLogResult( site, DSIndex+calc_cnt-1,	calc_value[calc_cnt][site]);

				if(fabs(sim_error[site]) < trim_error[site])	// better trim result
				{
					trim_code[site] = calc_cnt;						// update trim choice
					trim_error[site] = fabs(sim_error[site]);	// update error
				}


				if(calc_cnt == 15)
				{
					if(!characterization)
						ls_lsb[site] = abs(calc_value[1][site]-outputtiming.LSon[0][site]);
					else
						ls_lsb[site] = abs(outputtiming.LSon[1][site]-outputtiming.LSon[0][site]);

					eeprom_data[site].LS_slew_code = trim_code[site];
					eeprom_data[site].LS_slew_trim =(trim_code[site]<<8 & LS_SLEW_MSB) | 
													(trim_code[site]<<8 & LS_SLEW_3SB) | 
													(trim_code[site]<<8 & LS_SLEW_2SB) | 
													(trim_code[site]<<8 & LS_SLEW_LSB);

					msLogResult( site, DSIndex+15,	  eeprom_data[site].LS_slew_code);
					msLogResult( site, DSIndex+16, ls_lsb[site]);
					msLogResult( site, DSIndex+17, (calc_value[8][site]-calc_value[7][site]));
					msLogResult( site, DSIndex+18, ls_slew_target);
				}
				if(fastBin()) return( msSiteStat( MS_ALL ) );
			}
		}

		DSIndex+=19; 
		SetSubTestNumber(SubTestNmbr[DSIndex]); //test 85.24

		FOR_EACH_SITE( site )
		{

			trim_error[site] = fabs(outputtiming.HSon[0][site] - hs_slew_target);			// initialize error
			trim_code[site] = 0;															// initialize trim choice

			//HS
			for (int calc_cnt = 1; calc_cnt < SLEW_TRIMS; calc_cnt++)
			{

					if(!characterization)
					{
						//lookup table from DE
						switch( calc_cnt )
						{		
							case 1:							  
								calc_value[calc_cnt][site] =  outputtiming.HSon[0][site]*0.94;	
								break;
							case 2:							  
								calc_value[calc_cnt][site] =  outputtiming.HSon[0][site]*0.87;			
								break;
							case 3:
								calc_value[calc_cnt][site] =  outputtiming.HSon[0][site]*0.82;
								break;
							case 4:							  
								calc_value[calc_cnt][site] =  outputtiming.HSon[0][site]*0.77;						
								break;
							case 5:
								calc_value[calc_cnt][site] =  outputtiming.HSon[0][site]*0.74;
								break;
							case 6:
								calc_value[calc_cnt][site] =  outputtiming.HSon[0][site]*0.69; 
								break;
							case 7:
								calc_value[calc_cnt][site] =  outputtiming.HSon[0][site]*0.66; 
								break;
							case 8:							
								calc_value[calc_cnt][site] =  outputtiming.HSon[0][site]*1.75;				
								break;
							case 9:
								calc_value[calc_cnt][site] =  outputtiming.HSon[0][site]*1.57; 
								break;
							case 10:
								calc_value[calc_cnt][site] =  outputtiming.HSon[0][site]*1.43; 
								break;
							case 11:
								calc_value[calc_cnt][site] =  outputtiming.HSon[0][site]*1.34; 
								break;
							case 12:
								calc_value[calc_cnt][site] =  outputtiming.HSon[0][site]*1.27; 
								break;						 
							case 13:						 
								calc_value[calc_cnt][site] =  outputtiming.HSon[0][site]*1.21; 	 
								break;						 
							case 14:						 
								calc_value[calc_cnt][site] =  outputtiming.HSon[0][site]*1.13; 		 
								break;						 
							case 15:						 
								calc_value[calc_cnt][site] =  outputtiming.HSon[0][site]*1.06; 	 
								break;		
						}
					}

				if(characterization)
					calc_value[calc_cnt][site]=outputtiming.HSon[calc_cnt][site];

				sim_error[site] = (calc_value[calc_cnt][site] - hs_slew_target);						
				msLogResult( site, DSIndex+calc_cnt-1,	calc_value[calc_cnt][site]);

				if(fabs(sim_error[site]) < trim_error[site])	// better trim result
				{
					trim_code[site] = calc_cnt;						// update trim choice
					trim_error[site] = fabs(sim_error[site]);	// update error
				}

				if(calc_cnt == 15)
				{

					if(!characterization)
						hs_lsb[site] = abs(calc_value[1][site]-outputtiming.HSon[0][site]);
					else
						hs_lsb[site] = abs(outputtiming.HSon[1][site]-outputtiming.HSon[0][site]);

					eeprom_data[site].HS_slew_code = trim_code[site];
					eeprom_data[site].HS_slew_trim =(trim_code[site]<<12 & HS_SLEW_MSB) | 
													(trim_code[site]<<12 & HS_SLEW_3SB) | 
													(trim_code[site]<<12 & HS_SLEW_2SB) | 
													(trim_code[site]<<12 & HS_SLEW_LSB);

					msLogResult( site, DSIndex+15, eeprom_data[site].HS_slew_code);
					msLogResult( site, DSIndex+16, hs_lsb[site]);
					msLogResult( site, DSIndex+17, (calc_value[8][site]-calc_value[7][site]));
					msLogResult( site, DSIndex+18, hs_slew_target);
				}
			}

		}
		DSIndex+=19;
		SetSubTestNumber(SubTestNmbr[DSIndex]); //Test 85.43

		FOR_EACH_SITE( site )
			payload[site] = eeprom_data[site].HS_slew_trim | eeprom_data[site].LS_slew_trim;
		serial_write( SHADOW_ANALOG_TRIM_2, payload, 2 );

 		mbits.set(	OUTB_LOAD_SPU_o );
		lwait( 2 MSEC );

	}
	else
	{
		DSIndex+=42;
		SetSubTestNumber(SubTestNmbr[DSIndex]);
	}

//////////////Check Codes////////////////////
int	CodeChecks[NUM_SITES];
	FOR_EACH_SITE(site)
	{
	if((eeprom_data[site].HS_slew_code ==8)|(eeprom_data[site].HS_slew_code ==9)|(eeprom_data[site].HS_slew_code ==10))
		{CodeChecks[site] = 1;}
	else
		{CodeChecks[site] = 0;}	 }
	
	

	FOR_EACH_SITE(site)
	{
		msLogResult(site, DSIndex, CodeChecks[site]);  
	}
	DSIndex+=1;
	SetSubTestNumber( SubTestNmbr[DSIndex] ); //TEST 85.49	

	FOR_EACH_SITE(site)
	{
	if((eeprom_data[site].LS_slew_code ==8)|(eeprom_data[site].LS_slew_code ==9)|(eeprom_data[site].LS_slew_code ==10))
		{CodeChecks[site] = 1;}
	else
		{CodeChecks[site] = 0;}	 }
	
	

	FOR_EACH_SITE(site)
	{
		msLogResult(site, DSIndex, CodeChecks[site]);  
	}
	DSIndex+=1;
	SetSubTestNumber( SubTestNmbr[DSIndex] ); //TEST 85.49	


//////////////////////////////////////////////
	SlewMeas ( DCHAN6, OUT_A, -1, vbb );

	FOR_EACH_SITE(site)
	{
		msLogResult( site, DSIndex,		outputtiming.LSon_trimmed[OUT_A][site]);

		trim_error[site] = (outputtiming.LSon_trimmed[OUT_A][site] - ls_slew_target);	// /ls_slew_target*100;
		msLogResult(site, DSIndex+1, trim_error[site] );

		msLogResult( site, DSIndex+2,	outputtiming.LSoff_trimmed[OUT_A][site]);
		msLogResult( site, DSIndex+3,	outputtiming.HSon_trimmed[OUT_A][site]);

		trim_error[site] = (outputtiming.HSon_trimmed[OUT_A][site] - hs_slew_target);	// /hs_slew_target*100;
		msLogResult(site, DSIndex+4, trim_error[site] );

		msLogResult( site, DSIndex+5,	outputtiming.HSoff_trimmed[OUT_A][site]);
	}
	DSIndex+=6;
	SetSubTestNumber( SubTestNmbr[DSIndex] ); //TEST 85.49

	///RHYAN///
	

//////////////////////////////////////////////////////Containment Slew Delta Measurement Code 7 and Code 8 OutA///////////////////

 int OUTA = 0;
	FA = 1;
double Res;
	eeprom_data[site].HS_slew_code = trim_code[site];
	eeprom_data[site].HS_slew_trim =(trim_code[site]<<12 & HS_SLEW_MSB) | 
									(trim_code[site]<<12 & HS_SLEW_3SB) | 
									(trim_code[site]<<12 & HS_SLEW_2SB) | 
									(trim_code[site]<<12 & HS_SLEW_LSB);
	eeprom_data[site].LS_slew_code = trim_code[site];
	eeprom_data[site].LS_slew_trim =(trim_code[site]<<8 & LS_SLEW_MSB) | 
									(trim_code[site]<<8 & LS_SLEW_3SB) | 
									(trim_code[site]<<8 & LS_SLEW_2SB) | 
									(trim_code[site]<<8 & LS_SLEW_LSB);

	FOR_EACH_SITE( site )
	{
		payload[site] = (8<<12) |(8<<8);	   ////////Code 8
	}
				
	serial_write( SHADOW_ANALOG_TRIM_2, payload, 2 );

	SlewMeas ( DCHAN6, OUT_A, -1, 12 );
	FOR_EACH_SITE(site)
	{

		Code8_LSon[OUTA][site] = outputtiming.LSon_trimmed[OUT_A][site];	// /ls_slew_target*100;
		Res =	outputtiming.LSon_trimmed[OUT_A][site];
		msLogResult(site, DSIndex,Code8_LSon[OUTA][site] );  
		Code8_LSoff[OUTA][site] = outputtiming.LSoff_trimmed[OUT_A][site];	// /ls_slew_target*100;
		msLogResult(site, DSIndex+1, Code8_LSoff[OUTA][site] );

		Code8_HSon[OUTA][site] = outputtiming.HSon_trimmed[OUT_A][site];	// /ls_slew_target*100;
		msLogResult(site, DSIndex+2, Code8_HSon[OUTA][site] );
		Code8_HSoff[OUTA][site] = outputtiming.HSoff_trimmed[OUT_A][site];	// /ls_slew_target*100;
		msLogResult(site, DSIndex+3, Code8_HSoff[OUTA][site] );

	}

	

	DSIndex+=4;
	SetSubTestNumber( SubTestNmbr[DSIndex] ); //TEST 85.49
	FOR_EACH_SITE( site )
	{
		payload[site] = (7<<12) |(7<<8);	   ////////////Code 7
	}
				
	serial_write( SHADOW_ANALOG_TRIM_2, payload, 2 );

	SlewMeas ( DCHAN6, OUT_A, -1, 12 );
	FOR_EACH_SITE(site)
	{

//Spike//
		Code7_LSon[OUTA][site] = outputtiming.LSon_trimmed[OUT_A][site];	// /ls_slew_target*100;
		msLogResult(site, DSIndex, Code7_LSon[OUTA][site] );  
		Code7_LSoff[OUTA][site] = outputtiming.LSoff_trimmed[OUT_A][site];	// /ls_slew_target*100;
		msLogResult(site, DSIndex+1, Code7_LSoff[OUTA][site] );
		Code7_HSon[OUTA][site] = outputtiming.HSon_trimmed[OUT_A][site];	// /ls_slew_target*100;
		msLogResult(site, DSIndex+2, Code7_HSon[OUTA][site] );
		Code7_HSoff[OUTA][site] = outputtiming.HSoff_trimmed[OUT_A][site];	// /ls_slew_target*100;
		msLogResult(site, DSIndex+3, Code7_HSoff[OUTA][site] );
	}
	DSIndex+=4;
	SetSubTestNumber( SubTestNmbr[DSIndex] ); //TEST 85.49

	 FOR_EACH_SITE(site)
	{
		

		Delta_Code7_Code8_LSon[OUTA][site]= (Code8_LSon[OUTA][site] -Code7_LSon[OUTA][site]);   	// /ls_slew_target*100;
		msLogResult(site, DSIndex, Delta_Code7_Code8_LSon[OUTA][site]);  

		

		Delta_Code7_Code8_LSoff[OUTA][site]= (Code8_LSoff[OUTA][site] -Code7_LSoff[OUTA][site]);  	// /ls_slew_target*100;
		msLogResult(site, DSIndex+1, Delta_Code7_Code8_LSoff[OUTA][site]);  

			
		Delta_Code7_Code8_HSon[OUTA][site]= (Code8_HSon[OUTA][site] -Code7_HSon[OUTA][site]);   	// /ls_slew_target*100;
		msLogResult(site, DSIndex+2, Delta_Code7_Code8_HSon[OUTA][site]);  
		Delta_Code7_Code8_HSoff[OUTA][site]= (Code8_HSoff[OUTA][site] -Code7_HSoff[OUTA][site]);   	// /ls_slew_target*100;
		msLogResult(site, DSIndex+3, Delta_Code7_Code8_HSoff[OUTA][site]);  
			
		

		
	}
	 
	DSIndex+=4;	
	SetSubTestNumber( SubTestNmbr[DSIndex] ); //TEST 85.49
	FOR_EACH_SITE( site )
			payload[site] = eeprom_data[site].HS_slew_trim | eeprom_data[site].LS_slew_trim;
		serial_write( SHADOW_ANALOG_TRIM_2, payload, 2 );
	 FA =  0;

	

   ///////////////////////////////////////////////////////
	
	if fastBin()	return( msSiteStat( MS_ALL ) );



	/////////////////////
	//Out A, prop delay
	/////////////////////
	////FOR_EACH_SITE( site )
	////	payload[site] = 0;			
	////serial_write( SHADOW_ANALOG_TRIM_2, payload, 2 );

	ToutpdMeas( DCHAN6, OUT_A, vbb );
	FOR_EACH_SITE(site)
	{
		msLogResult( site, DSIndex,		outputtiming.Tdelay_LSon[OUT_A][site]);
		msLogResult( site, DSIndex+1,	outputtiming.Tdelay_LSoff[OUT_A][site]);
		msLogResult( site, DSIndex+2,	outputtiming.Tdelay_HSon[OUT_A][site]);
		msLogResult( site, DSIndex+3,	outputtiming.Tdelay_HSoff[OUT_A][site]);
	}
	DSIndex+=4; //TEST 85.49
	SetSubTestNumber( SubTestNmbr[DSIndex] );
	if fastBin()	return( msSiteStat( MS_ALL ) );

	if(characterization)
	{
		vbb = 5.5;
		mpuset( GP_VBB_MPU, MPU_FV_LO_CHAN, MPU_40V_4A, vbb, 0.5, -0.5 );
		lwait(8 MSEC);

		ToutpdMeas( DCHAN6, OUT_A, 5.5 );

		vbb = VBB_NOM;
		mpuset( GP_VBB_MPU, MPU_FV_LO_CHAN, MPU_40V_4A, vbb, 0.5, -0.5 );
		lwait(8 MSEC);

		FOR_EACH_SITE(site)
		{
			msLogResult( site, DSIndex,		outputtiming.Tdelay_LSon[OUT_A][site]);
			//msLogResult( site, DSIndex+1,	outputtiming.Tdelay_LSoff[OUT_A][site]);
			msLogResult( site, DSIndex+2,	outputtiming.Tdelay_HSon[OUT_A][site]);
			//msLogResult( site, DSIndex+3,	outputtiming.Tdelay_HSoff[OUT_A][site]);
		}
	}
	DSIndex+=4; //TEST 85.57
	SetSubTestNumber( SubTestNmbr[DSIndex] );
	if fastBin()	return( msSiteStat( MS_ALL ) );

	///////////////////////////////////////////////////
	//Power down outputs so we can move spu from A to B
	///////////////////////////////////////////////////
	FOR_EACH_SITE ( site )
	{
		Vcp_forced_Vbb12[site]=8;
		//apu12set( VCP_APU_map[site], APU12_FV, vbb + Vcp_forced_Vbb12[site], APU12_30V, APU12_100MA, APU12_PIN_TO_VI );		
		sp100set ( SPU_B_map[site], SP_OFF, Vcp_forced_Vbb12[site], SP_30V, SP_10MA );
	}	
	//apu12set( GP_VCP_APU, APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );	
	lwait ( 2 MSEC );

	mpuset( GP_VBB_MPU, MPU_OFF, MPU_40V_4A, vbb, 0.5, -0.5 );
	lwait( 2 MSEC );

	mbits.set ( OUTA_LOAD_SPU_o,
				OUTB_LOAD_SPU_c);
	lwait ( 2 MSEC );
	
	//////////
	//Power up
	//////////
	mpuset( GP_VBB_MPU, MPU_FV_LO_CHAN, MPU_40V_4A, vbb, 0.5, -0.5 );
	lwait( 2 MSEC );

	FOR_EACH_SITE ( site )
	{
		Vcp_forced_Vbb12[site]=8;
		//apu12set( VCP_APU_map[site], APU12_FV, vbb + Vcp_forced_Vbb12[site], APU12_30V, APU12_100MA, APU12_PIN_TO_VI );		
		sp100set ( SPU_B_map[site], SP_FV, Vcp_forced_Vbb12[site], SP_30V, SP_10MA );
	}

	//FOR_EACH_SITE ( site )
	//	sp100set ( SPU_B_map[site], SP_FV, Vcp_forced_Vbb12[site], SP_30V, SP_10MA );

		//apu12set( VCP_APU_map[site], APU12_FV, vbb + Vcp_forced_Vbb12[site], APU12_30V, APU12_100MA, APU12_PIN_TO_VI );		

	if(characterization)
	{
		if ( GetUserSwitch( GP1 ) )		//if trim is enabled
		{
			FOR_EACH_SITE( site )
				payload[site] = eeprom_data[site].VBG_trim | eeprom_data[site].PLL_trim | eeprom_data[site].Ibias_trim;	//load defaults
			serial_write( SHADOW_ANALOG_TRIM, payload, 2 );

			FOR_EACH_SITE( site )
				payload[site] = eeprom_data[site].HS_slew_trim | eeprom_data[site].LS_slew_trim;
			serial_write( SHADOW_ANALOG_TRIM_2, payload, 2 );
		}

		SlewMeas ( DCHAN5, OUT_B, -1, vbb );
		
		FOR_EACH_SITE(site)
		{
			
			msLogResult( site, DSIndex,		outputtiming.LSon_trimmed[OUT_B][site]);
			trim_error[site] = (outputtiming.LSon_trimmed[OUT_B][site] - ls_slew_target);	// /ls_slew_target*100;

			msLogResult(site, DSIndex+1, trim_error[site] );

			msLogResult( site, DSIndex+2,	outputtiming.LSoff_trimmed[OUT_B][site]);
			msLogResult( site, DSIndex+3,	outputtiming.HSon_trimmed[OUT_B][site]);
			trim_error[site] = (outputtiming.HSon_trimmed[OUT_B][site] - hs_slew_target);	// /hs_slew_target*100;
			msLogResult(site, DSIndex+4, trim_error[site] );

			msLogResult( site, DSIndex+5,	outputtiming.HSoff_trimmed[OUT_B][site]);
		}
	}
	DSIndex+=6; //TEST 85.63
	SetSubTestNumber( SubTestNmbr[DSIndex] );
	if fastBin()	return( msSiteStat( MS_ALL ) );


	//post-trim	  ////////////
  ////////////////////Turned on Slew Tests for OutB due to FA issues///////////////////////////////////////////////
	FA = 1;
	if(FA ==1)
	{
	
		vbb = 12;
		mpuset( GP_VBB_MPU, MPU_FV_LO_CHAN, MPU_40V_4A, vbb, 0.5, -0.5 );
		lwait(8 MSEC);

		SlewMeas ( DCHAN5, OUT_B, -1,  12);

		vbb = VBB_NOM;
		mpuset( GP_VBB_MPU, MPU_FV_LO_CHAN, MPU_40V_4A, vbb, 0.5, -0.5 );
		lwait(8 MSEC);

		FOR_EACH_SITE(site)
		{
			msLogResult( site, DSIndex,		outputtiming.LSon_trimmed[OUT_B][site]);
			msLogResult( site, DSIndex+1,	outputtiming.LSoff_trimmed[OUT_B][site]);
			msLogResult( site, DSIndex+2,	outputtiming.HSon_trimmed[OUT_B][site]);
			msLogResult( site, DSIndex+3,	outputtiming.HSoff_trimmed[OUT_B][site]);
		}
	}
	DSIndex+=4; //TEST 85.67
	SetSubTestNumber( SubTestNmbr[DSIndex] );
	FA =0;

	
	//////////////////////////////////////////////////////Containment Slew Delta Measurement Code 7 and Code 8 OutB//////////////////
 int OUTB = 1;
 FA =  1;

	FOR_EACH_SITE( site )
	{
		payload[site] = (8<<12) |(8<<8);
	}
				
	serial_write( SHADOW_ANALOG_TRIM_2, payload, 2 );

	SlewMeas ( DCHAN5, OUT_B, -1,  12);
	FOR_EACH_SITE(site)
	{

		Code8_LSon[OUTB][site] = outputtiming.LSon_trimmed[OUT_B][site];	// /ls_slew_target*100;
		Res =	outputtiming.LSon_trimmed[OUT_B][site];
		msLogResult(site, DSIndex,Code8_LSon[OUTB][site] );  
		Code8_LSoff[OUTB][site] = outputtiming.LSoff_trimmed[OUT_B][site];	// /ls_slew_target*100;
		msLogResult(site, DSIndex+1, Code8_LSoff[OUTB][site] );
		Code8_HSon[OUTB][site] = outputtiming.HSon_trimmed[OUT_B][site];	// /ls_slew_target*100;
		msLogResult(site, DSIndex+2, Code8_HSon[OUTB][site] );
		Code8_HSoff[OUTB][site] = outputtiming.HSoff_trimmed[OUT_B][site];	// /ls_slew_target*100;
		msLogResult(site, DSIndex+3, Code8_HSoff[OUTB][site] );
	}
	DSIndex+=4;
	SetSubTestNumber( SubTestNmbr[DSIndex] ); //TEST 85.49
	FOR_EACH_SITE( site )
	{
		payload[site] = (7<<12) |(7<<8);
	}
				
	serial_write( SHADOW_ANALOG_TRIM_2, payload, 2 );

	SlewMeas ( DCHAN5, OUT_B, -1,  12);
	FOR_EACH_SITE(site)
	{

		Code7_LSon[OUTB][site] = outputtiming.LSon_trimmed[OUT_B][site];	// /ls_slew_target*100;
		msLogResult(site, DSIndex, Code7_LSon[OUTB][site] );  
		Code7_LSoff[OUTB][site] = outputtiming.LSoff_trimmed[OUT_B][site];	// /ls_slew_target*100;
		msLogResult(site, DSIndex+1, Code7_LSoff[OUTB][site] );
		Code7_HSon[OUTB][site] = outputtiming.HSon_trimmed[OUT_B][site];	// /ls_slew_target*100;
		msLogResult(site, DSIndex+2, Code7_HSon[OUTB][site] );
		Code7_HSoff[OUTB][site] = outputtiming.HSoff_trimmed[OUT_B][site];	// /ls_slew_target*100;
		msLogResult(site, DSIndex+3, Code7_HSoff[OUTB][site] );
	}
	DSIndex+=4;
	SetSubTestNumber( SubTestNmbr[DSIndex] ); //TEST 85.49
	 FOR_EACH_SITE(site)
	{

		Delta_Code7_Code8_LSon[OUTB][site]= (Code8_LSon[OUTB][site] -Code7_LSon[OUTB][site]);   	// /ls_slew_target*100;
		msLogResult(site, DSIndex, Delta_Code7_Code8_LSon[OUTB][site]);  
		Delta_Code7_Code8_LSoff[OUTB][site]= (Code8_LSoff[OUTB][site] -Code7_LSoff[OUTB][site]);  	// /ls_slew_target*100;
		msLogResult(site, DSIndex+1, Delta_Code7_Code8_LSoff[OUTB][site]);  
		Delta_Code7_Code8_HSon[OUTB][site]= (Code8_HSon[OUTB][site] -Code7_HSon[OUTB][site]);   	// /ls_slew_target*100;
		msLogResult(site, DSIndex+2, Delta_Code7_Code8_HSon[OUTB][site]);  
		Delta_Code7_Code8_HSoff[OUTB][site]= (Code8_HSoff[OUTB][site] -Code7_HSoff[OUTB][site]);   	// /ls_slew_target*100;
		msLogResult(site, DSIndex+3, Delta_Code7_Code8_HSoff[OUTB][site]);  
	}
	DSIndex+=4;	
	SetSubTestNumber( SubTestNmbr[DSIndex] ); //TEST 85.49
	FOR_EACH_SITE( site )	  //////////TRIM BACK to og valuestored in EEPROM
		payload[site] = eeprom_data[site].HS_slew_trim | eeprom_data[site].LS_slew_trim;
	serial_write( SHADOW_ANALOG_TRIM_2, payload, 2 );

    FA =  0;
	 /////////////////////////////
	if fastBin()	return( msSiteStat( MS_ALL ) );

	/////////////////////
	//Out B, prop delay
	/////////////////////
	////FOR_EACH_SITE( site )
	////	payload[site] = 0;			
	////serial_write( SHADOW_ANALOG_TRIM_2, payload, 2 );
	//////////////////////////////Turned on TDLY OutB tests for FA; ////////////////////
	FA = 1;
	if(FA ==1)
	{
		ToutpdMeas( DCHAN5, OUT_B, vbb );
		FOR_EACH_SITE(site)
		{
			msLogResult( site, DSIndex,		outputtiming.Tdelay_LSon[OUT_B][site]);
			msLogResult( site, DSIndex+1,	outputtiming.Tdelay_LSoff[OUT_B][site]);
			msLogResult( site, DSIndex+2,	outputtiming.Tdelay_HSon[OUT_B][site]);
			msLogResult( site, DSIndex+3,	outputtiming.Tdelay_HSoff[OUT_B][site]);
		}
	}
	DSIndex+=4; //TEST 85.71
	SetSubTestNumber( SubTestNmbr[DSIndex] );
	if fastBin()	return( msSiteStat( MS_ALL ) );


	///////////////////////////////////////////////////
	//Power down outputs so we can move spu from B to C
	///////////////////////////////////////////////////
	//apu12set( GP_VCP_APU, APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	FOR_EACH_SITE ( site )
	{
		Vcp_forced_Vbb12[site]=8;
		//apu12set( VCP_APU_map[site], APU12_FV, vbb + Vcp_forced_Vbb12[site], APU12_30V, APU12_100MA, APU12_PIN_TO_VI );		
		sp100set ( SPU_B_map[site], SP_FV, Vcp_forced_Vbb12[site], SP_30V, SP_10MA );
	}
	lwait ( 2 MSEC );

	mpuset( GP_VBB_MPU, MPU_OFF, MPU_40V_4A, vbb, 0.5, -0.5 );
	lwait( 2 MSEC );

	mbits.set ( OUTB_LOAD_SPU_o,
				OUTC_LOAD_SPU_c);
	lwait ( 2 MSEC );

	//////////
	//Power up
	//////////
	mpuset( GP_VBB_MPU, MPU_FV_LO_CHAN, MPU_40V_4A, vbb, 0.5, -0.5 );
	lwait( 2 MSEC );

	//FOR_EACH_SITE ( site )
	//	apu12set( VCP_APU_map[site], APU12_FV, vbb + Vcp_forced_Vbb12[site], APU12_30V, APU12_100MA, APU12_PIN_TO_VI );		
		//sp100set ( SPU_B_map[site], SP_FV, Vcp_forced_Vbb12[site], SP_30V, SP_10MA );

	//sp100set( GP_PU_SPU, SP_FV, FF1_PU_V, SP_10V, SP_200MA );//apu12set( GP_PU_APU, APU12_FV, 3.3, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );		// NFLT pullup			
	lwait( 2 MSEC );
	
	if ( GetUserSwitch( GP1 ) )		//if trim is enabled
	{
		FOR_EACH_SITE( site )
			payload[site] = eeprom_data[site].VBG_trim | eeprom_data[site].PLL_trim | eeprom_data[site].Ibias_trim;	//load defaults
		serial_write( SHADOW_ANALOG_TRIM, payload, 2 );

		FOR_EACH_SITE( site )
			payload[site] = eeprom_data[site].HS_slew_trim | eeprom_data[site].LS_slew_trim;
		serial_write( SHADOW_ANALOG_TRIM_2, payload, 2 );
	}

	/////////////////////
	//Out C, slew bits 00
	/////////////////////
	////FOR_EACH_SITE( site )
	////	payload[site] = 0x0 ;			
	////serial_write( SHADOW_DIGITAL_TRIM_1, payload, 2 );
	
	SlewMeas ( DCHAN7, OUT_C, -1, vbb );
	
	FOR_EACH_SITE(site)
	{
		msLogResult( site, DSIndex,		outputtiming.LSon_trimmed[OUT_C][site]);
		trim_error[site] = (outputtiming.LSon_trimmed[OUT_C][site] - ls_slew_target);	// /ls_slew_target*100;
		msLogResult(site, DSIndex+1, trim_error[site] );

		msLogResult( site, DSIndex+2,	outputtiming.LSoff_trimmed[OUT_C][site]);
		msLogResult( site, DSIndex+3,	outputtiming.HSon_trimmed[OUT_C][site]);
		trim_error[site] = (outputtiming.HSon_trimmed[OUT_C][site] - hs_slew_target);	// /hs_slew_target*100;
		msLogResult(site, DSIndex+4, trim_error[site] );

		msLogResult( site, DSIndex+5,	outputtiming.HSoff_trimmed[OUT_C][site]);
	}
	DSIndex+=6;
	SetSubTestNumber( SubTestNmbr[DSIndex] ); //TEST 85.77
//////////////////////////////////////////////////////Containment Slew Delta Measurement Code 7 and Code 8 OutB//////////////////
 int OUTC = 2;
  FA =  1;
	FOR_EACH_SITE( site )
	{
		payload[site] = (8<<12) |(8<<8);
	}
				
	serial_write( SHADOW_ANALOG_TRIM_2, payload, 2 );

	SlewMeas ( DCHAN7, OUT_C, -1, 12);
	FOR_EACH_SITE(site)
	{

		Code8_LSon[OUTC][site] = outputtiming.LSon_trimmed[OUT_C][site];	// /ls_slew_target*100;
		Res =	outputtiming.LSon_trimmed[OUT_C][site];
		msLogResult(site, DSIndex,Code8_LSon[OUTC][site] );  
		Code8_LSoff[OUTC][site] = outputtiming.LSoff_trimmed[OUT_C][site];	// /ls_slew_target*100;
		msLogResult(site, DSIndex+1, Code8_LSoff[OUTC][site] );
		Code8_HSon[OUTC][site] = outputtiming.HSon_trimmed[OUT_C][site];	// /ls_slew_target*100;
		msLogResult(site, DSIndex+2, Code8_HSon[OUTC][site] );
		Code8_HSoff[OUTC][site] = outputtiming.HSoff_trimmed[OUT_C][site];	// /ls_slew_target*100;
		msLogResult(site, DSIndex+3, Code8_HSoff[OUTC][site] );
	}
	DSIndex+=4;
	SetSubTestNumber( SubTestNmbr[DSIndex] ); //TEST 85.49
	FOR_EACH_SITE( site )
	{
		payload[site] = (7<<12) |(7<<8);
	}
				
	serial_write( SHADOW_ANALOG_TRIM_2, payload, 2 );

	SlewMeas ( DCHAN7, OUT_C, -1, 12 );
	FOR_EACH_SITE(site)
	{

		Code7_LSon[OUTC][site] = outputtiming.LSon_trimmed[OUT_C][site];	// /ls_slew_target*100;
		msLogResult(site, DSIndex, Code7_LSon[OUTC][site] );  
		Code7_LSoff[OUTC][site] = outputtiming.LSoff_trimmed[OUT_C][site];	// /ls_slew_target*100;
		msLogResult(site, DSIndex+1, Code7_LSoff[OUTC][site] );
		Code7_HSon[OUTC][site] = outputtiming.HSon_trimmed[OUT_C][site];	// /ls_slew_target*100;
		msLogResult(site, DSIndex+2, Code7_HSon[OUTC][site] );
		Code7_HSoff[OUTC][site] = outputtiming.HSoff_trimmed[OUT_C][site];	// /ls_slew_target*100;
		msLogResult(site, DSIndex+3, Code7_HSoff[OUTC][site] );
	}
	DSIndex+=4;
	SetSubTestNumber( SubTestNmbr[DSIndex] ); //TEST 85.49
	 FOR_EACH_SITE(site)
	{

		Delta_Code7_Code8_LSon[OUTC][site]= (Code8_LSon[OUTC][site] -Code7_LSon[OUTC][site]);   	// /ls_slew_target*100;
		msLogResult(site, DSIndex, Delta_Code7_Code8_LSon[OUTC][site]);  
		Delta_Code7_Code8_LSoff[OUTC][site]= (Code8_LSoff[OUTC][site] -Code7_LSoff[OUTC][site]);  	// /ls_slew_target*100;
		msLogResult(site, DSIndex+1, Delta_Code7_Code8_LSoff[OUTC][site]);  
		Delta_Code7_Code8_HSon[OUTC][site]= (Code8_HSon[OUTC][site] -Code7_HSon[OUTC][site]);   	// /ls_slew_target*100;
		msLogResult(site, DSIndex+2, Delta_Code7_Code8_HSon[OUTC][site]);  
		Delta_Code7_Code8_HSoff[OUTC][site]= (Code8_HSoff[OUTC][site] -Code7_HSoff[OUTC][site]);   	// /ls_slew_target*100;
		msLogResult(site, DSIndex+3, Delta_Code7_Code8_HSoff[OUTC][site]);  
	}
	DSIndex+=4;	
	SetSubTestNumber( SubTestNmbr[DSIndex] ); //TEST 85.49
	if fastBin()	return( msSiteStat( MS_ALL ) );
   	FOR_EACH_SITE( site )
			payload[site] = eeprom_data[site].HS_slew_trim | eeprom_data[site].LS_slew_trim;
		serial_write( SHADOW_ANALOG_TRIM_2, payload, 2 );
	FA =  0;
	///////////////////////////////////////////////////////
	/////////////////////
	//Out C, prop delay
	/////////////////////
	////FOR_EACH_SITE( site )
	////	payload[site] = 0;			
	////serial_write( SHADOW_ANALOG_TRIM_2, payload, 2 );

	ToutpdMeas( DCHAN7, OUT_C, vbb );
	FOR_EACH_SITE(site)
	{
		msLogResult( site, DSIndex,		outputtiming.Tdelay_LSon[OUT_C][site]);
		msLogResult( site, DSIndex+1,	outputtiming.Tdelay_LSoff[OUT_C][site]);
		msLogResult( site, DSIndex+2,	outputtiming.Tdelay_HSon[OUT_C][site]);
		msLogResult( site, DSIndex+3,	outputtiming.Tdelay_HSoff[OUT_C][site]);
	}
	DSIndex+=4;
	SetSubTestNumber( SubTestNmbr[DSIndex] );
	if fastBin()	return( msSiteStat( MS_ALL ) );


	//////////
	//CLEAN UP
	//////////
	tmuset		( TMU_AUTO, 0, TMU_POS, 0, TMU_4US, 100 );

	sp100set( GP_PU_SPU, SP_OFF, 0.0, SP_10V, SP_200MA );//apu12set( GP_PU_APU, APU12_OFF, 3.3, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );			
	apu12set( GP_PU_APU, APU12_OFF, FF1_PU_V, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );		// FF1 pullup			

	FOR_EACH_SITE ( site )
	{
		Vcp_forced_Vbb12[site]=7;
		//apu12set( VCP_APU_map[site], APU12_FV, vbb + Vcp_forced_Vbb12[site], APU12_30V, APU12_100MA, APU12_PIN_TO_VI );		
		sp100set ( SPU_B_map[site], SP_OFF, Vcp_forced_Vbb12[site], SP_30V, SP_10MA );
	}
	//apu12set( GP_VCP_APU, APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );//sp100set ( GP_VCP_SPU, SP_OFF, 0.0, SP_30V, SP_10MA );
	lwait ( 2 MSEC );

	mpuset( GP_VBB_MPU, MPU_OFF, MPU_40V_4A, vbb, 0.5, -0.5 );
	lwait( 2 MSEC );


 	mbits.set(	VBB1_MPU_o,

				VCP_APU_o,
				VCP_SPU_o,			//spu2 to output
				_SPUB_GND_o,		//dis spu low side from ground
				VBB2_SPU_LO_o,		//reference spu to vbb2

				OUTA_BUFFER_DCHAN_o,
				OUTB_BUFFER_DCHAN_o,
				OUTC_BUFFER_DCHAN_o,

				PWM_DCHAN_o,
				FG_DCHAN_o,

				FF1_DCHAN_o,

				OUTC_LOAD_SPU_o,
	
				////PIN16_DCHAN_o,		
				////PIN16_BUS_o,		
				////NFLT_PIN17_BUS_o,	

				PIN29_SPU_o,
				PULLUP_APU_o );

	cbitopen(	OUTA_TO_BUFFER,		
				OUTB_TO_BUFFER,	
				OUTC_TO_BUFFER,
				OUTA_REMOVE_FORCE,		
				OUTB_REMOVE_FORCE,	
				FG_PWM_REMOVE_FORCE,
				FF1_TO_PULLUP,
				FF1_TO_BUFFER,
				FF1_REMOVE_FORCE,
				FF2_TO_PULLUP,
				FF2_TO_BUFFER,
				FF2_REMOVE_FORCE,
				VBB_TO_CAP);
	lwait ( 2 MSEC );

	vbbmpu	= false;
				
	timing_test_time = ltime(0);

	return( msSiteStat( MS_ALL ) ); // Return w/status
} // END_ETS_PRGFLOW_FUNC


/*========================================================================================================

FUNCTION:			void	ToutpdMeas( int s1_dchan, short phase, short slew, double vbb_val );			

DESCRIPTION:		This function tests output prop delay times

==========================================================================================================*/

void ToutpdMeas( int s1_dchan, short phase, double vbb_val )
{
	int		ls_on,
			hs_on,
			REF_sig,
			site;
	
	double	hi_on_thresh1 = 6.15,	//10%
			hi_on_thresh2 = 6.15,	//90%
			//hi_off_thresh1 = 11.3,	//90%
			hi_off_thresh1 = 9,	//90%
			hi_off_thresh2 = 6.55,	//10%
			ff1_rising = 0.5,
			ff1_falling = 1.0,
			//12V thresh:
			lo_on_thresh1 = 5.8,
			lo_on_thresh2 = 1.15,
			lo_off_thresh1 = 0.5,
			lo_off_thresh2 = 5.45,
			result_ls_off,
			result_ls_on,
			result_hs_off,
			result_hs_on;

	if(vbb_val==5.5)
	{
		hi_on_thresh1 = 2.8;	//10%
		hi_on_thresh2 = 3.0;	//90%
		hi_off_thresh1 = 5.0;	//90%
		hi_off_thresh2 = 2.8;	//10%
		ff1_rising = 0.5;
		ff1_falling = 1.0;
		//12V thresh:
		lo_on_thresh1 = 2.45;
		lo_on_thresh2 = 0.5;
		lo_off_thresh1 = 0.5;
		lo_off_thresh2 = 2.6;
	}

	switch (phase)
	{
		case 0:
			ls_on = TC2_LS_OUTA;
			hs_on = TC2_HS_OUTA;
			REF_sig = 0x4F;
			break;
		case 1:
			ls_on = TC2_LS_OUTB;
			hs_on = TC2_HS_OUTB;
			REF_sig = 0x50;
			break;
		case 2:
			ls_on = TC2_LS_OUTC;
			hs_on = TC2_HS_OUTC;
			REF_sig = 0x51;
			break;
	}


	//Don't breakpoint while highs or low-sides are on.
	//Set them after the output OFF test modes are set.
	//Pulling ~240mA, 120mA per 50ohm 1W resistor.
	//After some derating at heat, power dis might not be high enough.
	
	FOR_EACH_SITE( site )
	{
		payload[0] = 0;
		payload[1] = 0;
		payload[2] = 0;
		payload[3] = 0;
	
		//////////////////////////////////////
		// LSon rising to OUTA falling
		//////////////////////////////////////

		tmuxstart	( 2 + 8*site, ff1_falling, TMU_NEG );			
		tmuxstop	( s1_dchan + 8*site, lo_on_thresh1, TMU_NEG, 0 );
		
		sp100setcapload(SPU_A_map[site] , SP_FV, vbb_val, SP_30V, SP_1A , 0.5 );
		

		payload[site] = REF_sig | DMUX_FF1;
		serial_write( TC_TM_DIGMUX, payload, 2 );

		tmuarm		( );
		lwait( 1 MS );


		//payload[site] = 0x0100;	
		//serial_write( 0xAA, payload, 2 );		//adress 170

		//payload[site] = (ls_on_sig) | DMUX_FF1;
		//serial_write( TC_TM_DIGMUX, payload, 2 );

		///||||	don't break between these serial_writes ||||///
		///VVVV	or output current is on for too long    VVVV///	

		///Rhyan//


		payload[site] = TC2_DRV_OUT_CNTRL | ls_on;
//sync();
		serial_write( TEST_CNTRL_2, payload, 2 );
sync();
		payload[site] = TC2_DRV_OUT_CNTRL;	
		serial_write( TEST_CNTRL_2, payload, 2 );
		sp100setcapload(SPU_A_map[site] , SP_OFF, vbb_val, SP_30V, SP_1A , 0.5 );	
		///^^^^	don't break between these serial_writes ^^^^///
		///^^^^	or output current is on for too long   ^^^^///

		result_ls_on = tmumt	( TMUREAD_TIME );					//nsec
		outputtiming.Tdelay_LSon[phase][site] = result_ls_on;	
		

		payload[site] = 0x0;	
		serial_write( 0xAA, payload, 2 );		//adress 170

		//////////////////////////////////////
		// LSoff  
		//////////////////////////////////////
		sp100setcapload(SPU_A_map[site] , SP_FV, vbb_val, SP_30V, SP_1A , 0.5 );

		///||||	don't break between these serial_writes ||||///
		///VVVV	or output current is on for too long    VVVV///
		payload[site] = TC2_DRV_OUT_CNTRL | ls_on;			
		serial_write( TEST_CNTRL_2, payload, 2 );
		lwait (2 MSEC); //Coach; updated from 10MSEC to 2MSEC by JD for TTR 
		//tmuxstart	( 2 + 8*site, ff1_rising, TMU_POS );			
		//tmuxstop	( s1_dchan + 8*site, lo_off_thresh1, TMU_POS, 0 ); //KMT

		tmuxstart	( 2 + 8*site, 1.5, TMU_POS );			
		tmuxstop	( s1_dchan + 8*site, 1.5, TMU_POS, 0 );
		tmuarm( );
		payload[site] = TC2_DRV_OUT_CNTRL;			
		serial_write( TEST_CNTRL_2, payload, 2 );
		//sp100setcapload(SPU_A_map[site] , SP_OFF, vbb_val, SP_30V, SP_1A , 1 );	
		///^^^^	don't break between these serial_writes ^^^^///
		///^^^^	or output current is on for too long   ^^^^///

		result_ls_off = tmumt	( TMUREAD_TIME );						//nsec
		result_ls_off-=30;		//based on correlation

		//------ Chet added retest again due to repeatability issue -----//
		bool again=false;
		int repeat = 5;
		if((result_ls_off<10)||(result_ls_off>300))again = true;
		if(again==true)
		{
			for(int loop=0;loop<repeat;loop++)
			{
				
				///||||	don't break between these serial_writes ||||///
				///VVVV	or output current is on for too long    VVVV///
		
				payload[site] = TC2_DRV_OUT_CNTRL | ls_on;			
				serial_write( TEST_CNTRL_2, payload, 2 );
				lwait (2 MSEC); //Coach; updated from 10MSEC to 2MSEC by JD for TTR
				//tmuxstart	( 2 + 8*site, ff1_rising, TMU_POS );			
				//tmuxstop	( s1_dchan + 8*site, lo_off_thresh1, TMU_POS, 0 ); //KMT
				tmuxstart	( 2 + 8*site, 1.5, TMU_POS );			
				tmuxstop	( s1_dchan + 8*site, 1.5, TMU_POS, 0 );
				tmuarm( );
				payload[site] = TC2_DRV_OUT_CNTRL;			
				serial_write( TEST_CNTRL_2, payload, 2 );

				//sp100setcapload(SPU_A_map[site] , SP_OFF, vbb_val, SP_30V, SP_1A , 1 );	
				///^^^^	don't break between these serial_writes ^^^^///
				///^^^^	or output current is on for too long   ^^^^///

				result_ls_off = tmumt	( TMUREAD_TIME );						//nsec
				result_ls_off-=30;		//based on correlation
		
				if((result_ls_off>10)||(result_ls_off<300))
				{
					loop = repeat;	
				}
			}			
		}
		outputtiming.Tdelay_LSoff[phase][site] =	result_ls_off;	//nsec
		sp100setcapload(SPU_A_map[site] , SP_OFF, vbb_val, SP_30V, SP_1A, 0.5 );	

		//////////////////////////////////////
		// HSon
		//////////////////////////////////////
		tmuxstart	( 2 + 8*site, ff1_falling, TMU_NEG);			
		tmuxstop	( s1_dchan + 8*site, hi_on_thresh2, TMU_POS, 0  );
		
		sp100setcapload(SPU_A_map[site] , SP_FV, vbb_val, SP_30V, SP_1A, 0.5 );

		tmuarm ( );
		lwait( 1 MS );


		///||||	don't break between these serial_writes ||||///
		///VVVV	or output current is on for too long    VVVV///
		payload[site] = TC2_DRV_OUT_CNTRL | hs_on;			
		serial_write( TEST_CNTRL_2, payload, 2 );
		payload[site] = TC2_DRV_OUT_CNTRL;			
		serial_write( TEST_CNTRL_2, payload, 2 );
		sp100setcapload(SPU_A_map[site] , SP_OFF, vbb_val, SP_30V, SP_1A , 0.5 );	
		///^^^^	don't break between these serial_writes ^^^^///
		///^^^^	or output current is on for too long   ^^^^///

		result_hs_on = tmumt	( TMUREAD_TIME );				//nsec
		outputtiming.Tdelay_HSon[phase][site] =	result_hs_on;	
				

		//////////////////////////////////////
		// HSoff  
		//////////////////////////////////////
		sp100setcapload(SPU_A_map[site] , SP_FV, vbb_val, SP_30V, SP_1A , 0.5 );

		///||||	don't break between these serial_writes ||||///
		///VVVV	or output current is on for too long    VVVV///
		payload[site] = TC2_DRV_OUT_CNTRL | hs_on;			
		serial_write( TEST_CNTRL_2, payload, 2 );
		tmuxstart	( 2 + 8*site, ff1_falling, TMU_POS);	
		//tmuxstop	( s1_dchan + 8*site, hi_off_thresh1, TMU_NEG, 0 );
		tmuxstop	( s1_dchan + 8*site, 11.0, TMU_NEG, 0 );
		tmuarm( );
		payload[site] = TC2_DRV_OUT_CNTRL;
		serial_write( TEST_CNTRL_2, payload, 2 );
		sp100setcapload(SPU_A_map[site] , SP_OFF, vbb_val, SP_30V, SP_1A , 0.5 );		
		///^^^^	don't break between these serial_writes ^^^^///
		///^^^^	or output current is on for too long   ^^^^///

		result_hs_off = tmumt	( TMUREAD_TIME );				//nsec
		result_hs_off-=30;	//based on correlation
		outputtiming.Tdelay_HSoff[phase][site] = result_hs_off;	//nsec		

	}
}

void	SlewMeas( int s1_dchan, short phase, short slew, double vbb_val)
{
	int		ls_on,
			hs_on,
			ls_on_sig,
			hs_on_sig,
			site;
	
	double	hi_on_thresh1,// = 6.55,	//10%
			hi_on_thresh2,// = 10.9,	//90%
			hi_off_thresh1,// = 10.9,	//90%
			hi_off_thresh2,// = 6.55,	//10%
			//4V thresh:
			//lo_on_thresh1 = 2.3,
			//lo_on_thresh2 = 0.4,
			//lo_off_thresh1 = 0.4,
			//lo_off_thresh2 = 2.3,
			
			//12V thresh:
			lo_on_thresh1 = 5.3,
			lo_on_thresh2 = 1.2,
			//lo_off_thresh1 = 0.5, //KMT
			//lo_off_thresh2 = 5.75,
			lo_off_thresh1 = 1.5,
			lo_off_thresh2 = 5.4,
			result_ls_off,
			result_ls_on,
			result_hs_off,
			result_hs_on;

	switch (package)
	{
		case LP_20:
			hi_on_thresh1 = 6.5;	//10%
			hi_on_thresh2 = 10.8;	//90%
			//hi_off_thresh1 = 11.3;//90% //KMT
			hi_off_thresh1 = 9;
			hi_off_thresh2 = 6.05;	//10%
			break;
		case ET_32:
			hi_on_thresh1	= 6.5;	//10%
			hi_on_thresh2	= 10.8; //90%
			hi_off_thresh1	= 11.3;//90%
			hi_off_thresh2	= 6.05;	//10%
			break;
	}
	if (FA == 1){	  ///////////Slew Meas for Code sim FA Dec2024
		lo_on_thresh1 = 5.4;
		lo_on_thresh2 = 1.2;}
	

	if(vbb_val==5.5)
	{
		switch (package)
		{
			case LP_20:
				hi_on_thresh1 = 3.2;	//10%
				hi_on_thresh2 = 4.9;	//90%
				hi_off_thresh1 = 5.2;	//90%
				hi_off_thresh2 = 2.8;	//10%
				break;
			case ET_32:
				hi_on_thresh1	= 3.2;	//10%
				hi_on_thresh2	= 4.9;	//90%
				hi_off_thresh1	= 5.2;	//90%
				hi_off_thresh2	= 2.8;	//10%
				break;
		}

		lo_on_thresh1 = 2.5;
		lo_on_thresh2 = 0.5;
		lo_off_thresh1 = 0.3;
		lo_off_thresh2 = 2.5;
	}
	switch (phase)
	{
		case 0:
			ls_on = TC2_LS_OUTA;
			hs_on = TC2_HS_OUTA;
			ls_on_sig = 0x85;
			hs_on_sig = 0x82;
			break;
		case 1:
			ls_on = TC2_LS_OUTB;
			hs_on = TC2_HS_OUTB;
			ls_on_sig = 0x86;
			hs_on_sig = 0x83;
			break;
		case 2:
			ls_on = TC2_LS_OUTC;
			hs_on = TC2_HS_OUTC;
			ls_on_sig = 0x87;
			hs_on_sig = 0x84;
			break;
	}

	//Don't breakpoint while highs or low-sides are on.
	//Set them after the output OFF test modes are set.
	//Pulling ~240mA, 120mA per 50ohm 1W resistor.
	//After some derating at heat, power dis might not be high enough.
	
	FOR_EACH_SITE( site )
	{
		payload[0] = 0;
		payload[1] = 0;
		payload[2] = 0;
		payload[3] = 0;
	
////Rhyan///
			//////////////////////////////////////
			// LSon rising to OUTA falling
			//////////////////////////////////////

		//sync();///Rhyan
			tmuxstart	( s1_dchan + 8*site, lo_on_thresh1, TMU_NEG );			
			tmuxstop	( s1_dchan + 8*site, lo_on_thresh2, TMU_NEG, 0 );


			
			
			sp100setcapload(SPU_A_map[site] , SP_FV, vbb_val, SP_30V, SP_1A , 0.5 );	  //high

			//payload[site] = (ls_on_sig) | DMUX_FF1;
			//serial_write( TC_TM_DIGMUX, payload, 2 );
			////payload[site] = LS_SLEW_MSB | HS_SLEW_MSB;			
			////serial_write( SHADOW_ANALOG_TRIM_2, payload, 2 );

			tmuarm		( );
			lwait( 1 MS );

			///||||	don't break between these serial_writes ||||///
			///VVVV	or output current is on for too long    VVVV///	
		

			payload[site] = TC2_DRV_OUT_CNTRL | ls_on;			
			serial_write( TEST_CNTRL_2, payload, 2 );
			payload[site] = TC2_DRV_OUT_CNTRL;			
			serial_write( TEST_CNTRL_2, payload, 2 );

sp100setcapload(SPU_A_map[site] , SP_OFF, vbb_val, SP_30V, SP_1A , 0.5 );	

		

			/// Rhyan
			///^^^^	don't break between these serial_writes ^^^^///
			///^^^^	or output current is on for too long   ^^^^///
			result_ls_on = tmumt	( TMUREAD_TIME );		//nsec

		if(phase==0 || slew ==-1)
		{
			if(slew==-1)
				outputtiming.LSon_trimmed[phase][site] = result_ls_on;		//post-trim	
			//else if (slew == -2)
			//	outputtiming.LSon_trimmed_code8[phase][site] = result_ls_on;	

			else
				outputtiming.LSon[slew][site] =	result_ls_on;		//sim

			//only measure off time for pre & post trims
			if(slew<=0)
			{

				//	sync();


				//////////////////////////////////////
				// LSoff  
				//////////////////////////////////////

				
				sp100setcapload(SPU_A_map[site] , SP_FV, vbb_val, SP_30V, SP_1A , 0.5 );

				///||||	don't break between these serial_writes ||||///
				///VVVV	or output current is on for too long    VVVV///
				payload[site] = TC2_DRV_OUT_CNTRL | ls_on;			//down
				serial_write( TEST_CNTRL_2, payload, 2 );		  
				tmuxstart	( s1_dchan + 8*site, lo_off_thresh1, TMU_POS );	
				tmuxstop	( s1_dchan + 8*site, lo_off_thresh2, TMU_POS, 0 ); 
				//tmuxstart	( s1_dchan + 8*site, 1.5, TMU_POS ); //Threshold changed to 1.5 KMT
				//tmuxstop	( s1_dchan + 8*site, 5.4, TMU_POS, 0 ); 
			
				tmuarm( );
				payload[site] = TC2_DRV_OUT_CNTRL;			///up 
				serial_write( TEST_CNTRL_2, payload, 2 );
				sp100setcapload(SPU_A_map[site] , SP_OFF, vbb_val, SP_30V, SP_1A , 0.5 );	  //down
				///^^^^	don't break between these serial_writes ^^^^///
				///^^^^	or output current is on for too long   ^^^^///
				result_ls_off = tmumt	( TMUREAD_TIME );		//nsec
				//fudge factor on OUTB
				if(phase==1)
					result_ls_off+=40;

				if(slew==-1)
					outputtiming.LSoff_trimmed[phase][site] = result_ls_off;		//post-trim	
				//else if (slew == -2)
				//outputtiming.LSoff_trimmed_code8[phase][site] = result_ls_on;	
				else 
					outputtiming.LSoff[slew][site] =	result_ls_off;// + 75;//ns			//sim
			}

		}


			//////////////////////////////////////
			// HSon
			//////////////////////////////////////
			tmuxstart	( s1_dchan + 8*site, hi_on_thresh1, TMU_POS);			
			tmuxstop	( s1_dchan + 8*site, hi_on_thresh2, TMU_POS, 0  );
			
			sp100setcapload(SPU_A_map[site] , SP_FV, vbb_val, SP_30V, SP_1A , 0.5 );

			if(slew==-1)
			{

				lwait( 1 MS );

				///||||	don't break between these serial_writes ||||///
				///VVVV	or output current is on for too long    VVVV///
				payload[site] = TC2_DRV_OUT_CNTRL | hs_on;			
				serial_write( TEST_CNTRL_2, payload, 2 );
				payload[site] = TC2_DRV_OUT_CNTRL;			
				serial_write( TEST_CNTRL_2, payload, 2 );

				lwait( 1 MS );

				///||||	don't break between these serial_writes ||||///
				///VVVV	or output current is on for too long    VVVV///
				payload[site] = TC2_DRV_OUT_CNTRL | hs_on;			
				serial_write( TEST_CNTRL_2, payload, 2 );
				payload[site] = TC2_DRV_OUT_CNTRL;			
				serial_write( TEST_CNTRL_2, payload, 2 );

			}

			tmuarm ( );
			lwait( 1 MS );

			///||||	don't break between these serial_writes ||||///
			///VVVV	or output current is on for too long    VVVV///
			payload[site] = TC2_DRV_OUT_CNTRL | hs_on;			
			serial_write( TEST_CNTRL_2, payload, 2 );
			payload[site] = TC2_DRV_OUT_CNTRL;			
			serial_write( TEST_CNTRL_2, payload, 2 );
			sp100setcapload(SPU_A_map[site] , SP_OFF, vbb_val, SP_30V, SP_1A , 0.5 );	

			///^^^^	don't break between these serial_writes ^^^^///
			///^^^^	or output current is on for too long   ^^^^///
			result_hs_on = tmumt	( TMUREAD_TIME );		//nsec		
				
			//fudge factor on OUTB
			if(phase==1)
				result_hs_on+=40;


		if(phase==1 || slew==-1)
		{
			if(slew==-1)
				outputtiming.HSon_trimmed[phase][site] = result_hs_on;		//post-trim	
			else
				outputtiming.HSon[slew][site] =	result_hs_on;		//sim

			
			//only measure off time for pre & post trims
			if(slew<=0)
			{
				//////////////////////////////////////
				// HSoff  
				//////////////////////////////////////
				sp100setcapload(SPU_A_map[site] , SP_FV, vbb_val, SP_30V, SP_1A , 0.5 );

				///||||	don't break between these serial_writes ||||///
				///VVVV	or output current is on for too long    VVVV///
				payload[site] = TC2_DRV_OUT_CNTRL | hs_on;			
				serial_write( TEST_CNTRL_2, payload, 2 );
				tmuxstart	( s1_dchan + 8*site, hi_off_thresh1, TMU_NEG);	
			//	tmuxstart	( s1_dchan + 8*site, 9, TMU_NEG); //Changed Threshold to 9 			
				tmuxstop	( s1_dchan + 8*site, hi_off_thresh2, TMU_NEG, 0 );
				tmuarm( );
				payload[site] = TC2_DRV_OUT_CNTRL;
				serial_write( TEST_CNTRL_2, payload, 2 );
				sp100setcapload(SPU_A_map[site] , SP_OFF, vbb_val, SP_30V, SP_1A , 0.5 );		
				///^^^^	don't break between these serial_writes ^^^^///
				///^^^^	or output current is on for too long   ^^^^///

				result_hs_off = tmumt	( TMUREAD_TIME );		//nsec
	
				if(slew==-1)
					outputtiming.HSoff_trimmed[phase][site] = result_hs_off;		//post-trim	
				else
					outputtiming.HSoff[slew][site] =	result_hs_off;	//KMT TEST 85.4		//sim

			}
		}
	}
}

void	SlewMeas_atmu( int s1_dchan, short phase, short slew, double vbb_val)
{
	int		ls_on,
			hs_on,
			side,
			site;

	double			dTempData1[NUM_SITES];
//					dTempData2[NUM_SITES],
//					dTempData3[NUM_SITES],
//					dTempData4[NUM_SITES],
//					dTempData5[NUM_SITES],
//					dTempData6[NUM_SITES],
//					dTempData7[NUM_SITES],
//					dTempData8[NUM_SITES];
	
//	double			start_level,	stop_level;

	RESULTS_STR		Falling_A	[NUM_SITES];
//	RESULTS_STR		Falling_B	[NUM_SITES];
//	RESULTS_STR		Falling_C	[NUM_SITES];
//	RESULTS_STR		Rising_A	[NUM_SITES];
//	RESULTS_STR		Rising_B	[NUM_SITES];
//	RESULTS_STR		Rising_C	[NUM_SITES];
//	RESULTS_STR		MD_HL_schmitt_delay	[NUM_SITES];
//	RESULTS_STR		OC_HL_schmitt_delay	[NUM_SITES];

	double	hi_on_thresh1,// = 6.55,	//10%
			hi_on_thresh2,// = 10.9,	//90%
			hi_off_thresh1,// = 10.9,	//90%
			hi_off_thresh2,// = 6.55,	//10%
			//4V thresh:
			//lo_on_thresh1 = 2.3,
			//lo_on_thresh2 = 0.4,
			//lo_off_thresh1 = 0.4,
			//lo_off_thresh2 = 2.3,
			
			//12V thresh:
			lo_on_thresh1 = 5.4,
			lo_on_thresh2 = 1.2,
			lo_off_thresh1 = 1.2,
			lo_off_thresh2 = 5.4
//			result_ls_off,
//			result_ls_on,
//			result_hs_off,
//			result_hs_on
;

	switch (package)
	{
		case LP_20:
			hi_on_thresh1 = 6.55;	//10%
			hi_on_thresh2 = 10.9;	//90%
			hi_off_thresh1 = 10.9;	//90%
			hi_off_thresh2 = 6.55;	//10%
			break;
		case ET_32:
			hi_on_thresh1	= 6.55;	//10%
			hi_on_thresh2	= 10.75;//90%
			hi_off_thresh1	= 10.75;//90%
			hi_off_thresh2	= 6.55;	//10%
			break;
	}

	switch (phase)
	{
		case 0:
			ls_on = TC2_LS_OUTA;
			hs_on = TC2_HS_OUTA;
			side = ATMU_SIDEA;
			break;
		case 1:
			ls_on = TC2_LS_OUTB;
			hs_on = TC2_HS_OUTB;
			side = ATMU_SIDEA;
			break;
		case 2:
			ls_on = TC2_LS_OUTC;
			hs_on = TC2_HS_OUTC;
			side = ATMU_SIDEB;
			break;
	}

	//Don't breakpoint while highs or low-sides are on.
	//Set them after the output OFF test modes are set.
	//Pulling ~240mA, 120mA per 50ohm 1W resistor.
	//After some derating at heat, power dis might not be high enough.
	
	atmu.InitCompDAC();
	atmu.ResetGP2 ( side );		
	atmu.ATMUMode ( GP2_MODE1, side );

	FOR_EACH_SITE( site )
	{
		payload[0] = 0;
		payload[1] = 0;
		payload[2] = 0;
		payload[3] = 0;
	
		//////////////////////////////////////
		// LSon rising to OUTA falling
		//////////////////////////////////////
		//tmuxstart	( s1_dchan + 8*site, lo_on_thresh1, TMU_NEG );			
		//tmuxstop	( s1_dchan + 8*site, lo_on_thresh2, TMU_NEG, 0 );
		atmu.ATMUSetStart( side, lo_on_thresh1, ATMU_FALLING_EDGE );
		atmu.ATMUSetStop1( side, lo_on_thresh2, ATMU_FALLING_EDGE );

		atmu.ATMUMeasure( GP2_START_TO_STOP1, 1 , side );
		lwait (100);
		
		sp100setcapload(SPU_A_map[site] , SP_FV, vbb_val, SP_30V, SP_1A , 1 );
	
		lwait( 1 MS );

		///||||	don't break between these serial_writes ||||///
		///VVVV	or output current is on for too long    VVVV///	
		payload[site] = TC2_DRV_OUT_CNTRL | ls_on | TC2_CP_SLP;			
		serial_write( TEST_CNTRL_2, payload, 2 );
		payload[site] = TC2_DRV_OUT_CNTRL | TC2_CP_SLP;			
		serial_write( TEST_CNTRL_2, payload, 2 );
		sp100setcapload(SPU_A_map[site] , SP_OFF, vbb_val, SP_30V, SP_1A , 1 );	
		///^^^^	don't break between these serial_writes ^^^^///
		///^^^^	or output current is on for too long   ^^^^///

		//result_ls_on = tmumt	( TMUREAD_TIME );		//nsec
		//outputtiming.LSon[phase][slew][site] =	result_ls_on;		//nsec
		atmu.ATMUResults( dTempData1, side );
		prepareRESULTS_STR( 1, NUM_SITES, Falling_A );

		FOR_EACH_SITE( site )
		{
			Falling_A[site].value = dTempData1[site];
			outputtiming.LSon[slew][site] = Falling_A[site].value;
		}


		//////////////////////////////////////
		// LSoff  
		//////////////////////////////////////
		//sp100setcapload(SPU_A_map[site] , SP_FV, vbb_val, SP_30V, SP_1A , 1 );

		/////||||	don't break between these serial_writes ||||///
		/////VVVV	or output current is on for too long    VVVV///
		//payload[site] = TC2_DRV_OUT_CNTRL | ls_on | TC2_CP_SLP;			
		//serial_write( TEST_CNTRL_2, payload, 2 );
		//tmuxstart	( s1_dchan + 8*site, lo_off_thresh1, TMU_POS );			
		//tmuxstop	( s1_dchan + 8*site, lo_off_thresh2, TMU_POS, 0 ); 
		//tmuarm( );
		//payload[site] = TC2_DRV_OUT_CNTRL | TC2_CP_SLP;			
		//serial_write( TEST_CNTRL_2, payload, 2 );
		//sp100setcapload(SPU_A_map[site] , SP_OFF, vbb_val, SP_30V, SP_1A , 1 );	
		/////^^^^	don't break between these serial_writes ^^^^///
		/////^^^^	or output current is on for too long   ^^^^///

		//result_ls_off = tmumt	( TMUREAD_TIME );		//nsec
		//outputtiming.LSoff[phase][slew][site] =	result_ls_off;		//nsec
		//

		////////////////////////////////////////
		//// HSon
		////////////////////////////////////////
		//tmuxstart	( s1_dchan + 8*site, hi_on_thresh1, TMU_POS);			
		//tmuxstop	( s1_dchan + 8*site, hi_off_thresh1, TMU_POS, 0  );
		//
		//sp100setcapload(SPU_A_map[site] , SP_FV, vbb_val, SP_30V, SP_1A , 1 );
		//tmuarm ( );
		//lwait( 1 MS );

		/////||||	don't break between these serial_writes ||||///
		/////VVVV	or output current is on for too long    VVVV///
		//payload[site] = TC2_DRV_OUT_CNTRL | hs_on | TC2_CP_SLP;			
		//serial_write( TEST_CNTRL_2, payload, 2 );
		//payload[site] = TC2_DRV_OUT_CNTRL | TC2_CP_SLP;			
		//serial_write( TEST_CNTRL_2, payload, 2 );
		//sp100setcapload(SPU_A_map[site] , SP_OFF, vbb_val, SP_30V, SP_1A , 1 );	
		/////^^^^	don't break between these serial_writes ^^^^///
		/////^^^^	or output current is on for too long   ^^^^///

		//result_hs_on = tmumt	( TMUREAD_TIME );		//nsec
		//outputtiming.HSon[phase][slew][site] =	result_hs_on;		//nsec
		//		

		////////////////////////////////////////
		//// HSoff  
		////////////////////////////////////////
		//sp100setcapload(SPU_A_map[site] , SP_FV, vbb_val, SP_30V, SP_1A , 1 );

		/////||||	don't break between these serial_writes ||||///
		/////VVVV	or output current is on for too long    VVVV///
		//payload[site] = TC2_DRV_OUT_CNTRL | hs_on | TC2_CP_SLP;			
		//serial_write( TEST_CNTRL_2, payload, 2 );
		//tmuxstart	( s1_dchan + 8*site, hi_off_thresh1, TMU_NEG);			
		//tmuxstop	( s1_dchan + 8*site, hi_off_thresh2, TMU_NEG, 0 );
		//tmuarm( );
		//payload[site] = TC2_DRV_OUT_CNTRL | TC2_CP_SLP;
		//serial_write( TEST_CNTRL_2, payload, 2 );
		//sp100setcapload(SPU_A_map[site] , SP_OFF, vbb_val, SP_30V, SP_1A , 1 );		
		/////^^^^	don't break between these serial_writes ^^^^///
		/////^^^^	or output current is on for too long   ^^^^///

		//result_hs_off = tmumt	( TMUREAD_TIME );		//nsec
		//outputtiming.HSoff[phase][slew][site] =	result_hs_off;		//nsec

	}
}
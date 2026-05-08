#include	"includes.h"

// Test Function: Trim_IBias
ETS_PRGFLOW_FUNC Trim_IBias( int DSIndex, LPCTSTR TestLabel )
{
	mark(0);

	if (location == PROBETEST && probepass == POSTBAKE) 
	    return( msSiteStat( MS_ALL ) ); // Return w/status

	if (limits == FT_LIMITS && temperature == ROOM)		//ZB Reduced Cold Pass
		return( msSiteStat( MS_ALL ) ); // Return w/status

    //////////////////////////////////////
    // Update test numbering information
    SetTestNumber( TestNmbr[DSIndex] );
    SetSubTestNumber( SubTestNmbr[DSIndex] );
     

	double		sim_Ib[NUM_SITES][IBIAS_SIMS],						// holds Ibias for each bit sim combo
				Ib_target = 10.0,
				lsb[NUM_SITES],
				trim_error[NUM_SITES],
				sim_error[NUM_SITES],
				calc_value[NUM_SITES][IBIAS_SIMS],
				vbb;

	int			calc_cnt,
				trim_code[NUM_SITES],
				site;

	RESULTS_STR	results[NUM_SITES];

	vbb =	VBB_NOM; 
				
	mbits.set(	FF1_APU_c,
				FF2_QMS_c,
				//VREF_PIN22_APU_c,
				PWM_DCHAN_c,
				FG_DCHAN_c);

	lwait( 2 MSEC );																
	sp100setcapload( GP_VBB_SPU, SP_FV, vbb, SP_100V, SP_100MA, 4);

	FOR_EACH_SITE( site )
		payload[site] = TEST_CNTRL_UNLOCK_CODE;
	serial_write( TEST_CNTRL_UNLOCK, payload, 2 );
	
	FOR_EACH_SITE( site )									
		payload[site] = TESTMODE_ENABLE;
	serial_write( TEST_CNTRL_1, payload, 2 );

	FOR_EACH_SITE( site )						
		payload[site] = MUXA_IBIAS;
	serial_write( TEST_MUX, payload, 2 );	

	FOR_EACH_SITE( site )
		payload[site] = 0x0C00;		//for AB DSC, to disable open drains
	serial_write( 0xA9, payload, 2 );

	apu12set(GP_FF1_APU, APU12_FV, 0.0, APU12_3p6V, APU12_100UA, APU12_PIN_TO_VI );
	lwait (4 MSEC );

	if ( GetUserSwitch( GP1 ) || GetUserSwitch( GP4 ))		//if trim is enabled
	{

		FOR_EACH_SITE( site )
			payload[site] = eeprom_data[site].VBG_trim;
		serial_write( SHADOW_ANALOG_TRIM, payload, 2 );
		lwait( 1 MSEC );  // was 35, 5


		//Pretrim	
		apu12mi(GP_FF1_APU, APU12_MI_1X, 100, 13.0 );
		groupgetresults( results, NUM_SITES );
		msScaleDataAll( -1E3, results, NUM_SITES ); //mA to uA
		FOR_EACH_SITE( site )
		{
			if(results[site].value > 20 || results[site].value < 0)
				results[site].value = -9;

			sim_Ib[site][0] = results[site].value;
		}
		msLogResultAll( DSIndex++, results );// Ibias pre-trim value				
		if(fastBin()) return( msSiteStat( MS_ALL ) );


		//IBias_LSB_sim
		FOR_EACH_SITE( site )
			payload[site] = AT_IBIAS_LSB;
		serial_write( SHADOW_ANALOG_TRIM, payload, 2 );				
		lwait( 2 MSEC );
		apu12mi(GP_FF1_APU, APU12_MI_1X, 100, 13.0 );
		groupgetresults( results, NUM_SITES );
		msScaleDataAll( -1E3, results, NUM_SITES ); //mA to uA
		FOR_EACH_SITE( site )
		{
			if(results[site].value > 20 || results[site].value < 0)
				results[site].value = -9;

			sim_Ib[site][SB1] = results[site].value;
			lsb[site] = sim_Ib[site][SB1]-sim_Ib[site][0];
		}
		msLogResultAll(DSIndex++, results );	// IBias LSB Sim
		if(fastBin()) return( msSiteStat( MS_ALL ) );


		//IBias_2SB_sim
		FOR_EACH_SITE( site )
			payload[site] = AT_IBIAS_2SB;
		serial_write( SHADOW_ANALOG_TRIM, payload, 2 );
		lwait( 2 MSEC );
		apu12mi(GP_FF1_APU, APU12_MI_1X, 100, 13.0 );
		groupgetresults( results, NUM_SITES );
		msScaleDataAll( -1E3, results, NUM_SITES ); //mA to uA
		FOR_EACH_SITE( site )
		{
			if(results[site].value > 20 || results[site].value < 0)
				results[site].value = -9;

			sim_Ib[site][SB2] = results[site].value;
		}
		msLogResultAll(DSIndex++, results );	// IBias 2SB Sim
		if(fastBin()) return( msSiteStat( MS_ALL ) );


		//////IBias_LSB+2SB_sim
		////FOR_EACH_SITE( site )
		////	payload[site] = AT_IBIAS_LSB |AT_IBIAS_2SB;
		////serial_write( SHADOW_ANALOG_TRIM, payload, 2 );				
		////lwait( 2 MSEC );
		////apu12mi(GP_FF1_APU, APU12_MI_1X, 100, 13.0 );
		////groupgetresults( results, NUM_SITES );
		////msScaleDataAll( -1E3, results, NUM_SITES ); //mA to uA
		////FOR_EACH_SITE( site )
		////{
		////	if(results[site].value > 20 || results[site].value < 0)
		////		results[site].value = -9;

		////	sim_Ib[site][LSB+SSB] = results[site].value;
		////}
		////msLogResultAll(DSIndex++, results );
		////if(fastBin()) return( msSiteStat( MS_ALL ) );


		//IBias_3SB_sim
		FOR_EACH_SITE( site )
			payload[site] = AT_IBIAS_3SB;
		serial_write( SHADOW_ANALOG_TRIM, payload, 2 );
		lwait( 2 MSEC );
		apu12mi(GP_FF1_APU, APU12_MI_1X, 100, 13.0 );
		groupgetresults( results, NUM_SITES );
		msScaleDataAll( -1E3, results, NUM_SITES ); //mA to uA
		FOR_EACH_SITE( site )
		{
			if(results[site].value > 20 || results[site].value < 0)
				results[site].value = -9;

			sim_Ib[site][SB3] = results[site].value;
		}
		msLogResultAll(DSIndex++, results );	
		if(fastBin()) return( msSiteStat( MS_ALL ) );
	
		//IBias_MSB_sim
		FOR_EACH_SITE( site )
			payload[site] = AT_IBIAS_MSB;
		serial_write( SHADOW_ANALOG_TRIM, payload, 2 );
		lwait( 2 MSEC );
		apu12mi(GP_FF1_APU, APU12_MI_1X, 100, 13.0 );
		groupgetresults( results, NUM_SITES );
		msScaleDataAll( -1E3, results, NUM_SITES ); //mA to uA
		FOR_EACH_SITE( site )
		{
			if(results[site].value > 20 || results[site].value < 0)
				results[site].value = -9;

			sim_Ib[site][SB4] = results[site].value;
		}
		msLogResultAll(DSIndex++, results );	// IBias MSB Sim
		if(fastBin()) return( msSiteStat( MS_ALL ) );
	

		//////IBias_MSB+LSB_sim
		////FOR_EACH_SITE( site )
		////	payload[site] = AT_IBIAS_MSB |AT_IBIAS_LSB;
		////serial_write( SHADOW_ANALOG_TRIM, payload, 2 );				
		////lwait( 2 MSEC );
		////apu12mi(GP_FF1_APU, APU12_MI_1X, 100, 13.0 );
		////groupgetresults( results, NUM_SITES );
		////msScaleDataAll( -1E3, results, NUM_SITES ); //mA to uA
		////FOR_EACH_SITE( site )
		////{
		////	if(results[site].value > 20 || results[site].value < 0)
		////		results[site].value = -9;

		////	sim_Ib[site][MSB+LSB] = results[site].value;
		////}
		////msLogResultAll(DSIndex++, results );
		////if(fastBin()) return( msSiteStat( MS_ALL ) );


		//////IBias_MSB+2SB_sim
		////FOR_EACH_SITE( site )
		////	payload[site] = AT_IBIAS_MSB |AT_IBIAS_2SB;
		////serial_write( SHADOW_ANALOG_TRIM, payload, 2 );				
		////lwait( 2 MSEC );
		////apu12mi(GP_FF1_APU, APU12_MI_1X, 100, 13.0 );
		////groupgetresults( results, NUM_SITES );
		////msScaleDataAll( -1E3, results, NUM_SITES ); //mA to uA
		////FOR_EACH_SITE( site )
		////{
		////	if(results[site].value > 20 || results[site].value < 0)
		////		results[site].value = -9;

		////	sim_Ib[site][MSB+SSB] = results[site].value;
		////}
		////msLogResultAll(DSIndex++, results );	
		////if(fastBin()) return( msSiteStat( MS_ALL ) );


		//////IBias_MSB+2SB+LSB_sim
		////FOR_EACH_SITE( site )
		////	payload[site] = AT_IBIAS_MSB |AT_IBIAS_2SB | AT_IBIAS_LSB;
		////serial_write( SHADOW_ANALOG_TRIM, payload, 2 );				
		////lwait( 2 MSEC );
		////apu12mi(GP_FF1_APU, APU12_MI_1X, 100, 13.0 );
		////groupgetresults( results, NUM_SITES );
		////msScaleDataAll( -1E3, results, NUM_SITES ); //mA to uA
		////FOR_EACH_SITE( site )
		////{
		////	if(results[site].value > 20 || results[site].value < 0)
		////		results[site].value = -9;

		////	sim_Ib[site][MSB+SSB+LSB] = results[site].value;
		////}
		////msLogResultAll(DSIndex++, results );	
		////if(fastBin()) return( msSiteStat( MS_ALL ) );


		// *******************  Initially, sim all 3 bits and calculate other 5 ******************** END *******
		// ************* Long Term    Sim bg and use historical bitweights to calculate other 7 codes *************BEGIN********
		
			//FOR_EACH_SITE( site )
			//{
			//	sim_bg[site][1] = sim_bg[site][0]*(1+BG_LSB);
			//	sim_bg[site][2] = sim_bg[site][0]*(1+BG_2SB);
			//	sim_bg[site][3] = sim_bg[site][0]*(1+BG_MSB);
			//}
			//DSIndex+=3;
			//SetSubTestNumber(SubTestNmbr[DSIndex]);
		
		// ************* Long Term    Sim bg and use historical bitweights to calculate other 7 codes ************END*******
		/******************** Trim Calculation for each state and pick best trim code **********************/
		
		FOR_EACH_SITE(site)
		{
			trim_error[site] = fabs(sim_Ib[site][0] - Ib_target);			// initialize error
			trim_code[site] = 0;										// initialize trim choice
			//21	8	IBias_Pretrim_Error
			msLogResult(site, DSIndex, trim_error[site] );

			for(calc_cnt = 1; calc_cnt < IBIAS_SIMS; calc_cnt++)
			{
				switch( calc_cnt )
				{		
					case 1:							  
						calc_value[site][calc_cnt] =  sim_Ib[site][1];						// LSB
						break;
					case 2:							  
						calc_value[site][calc_cnt] =  sim_Ib[site][2];						// 2SB
						break;
					case 3:
						calc_value[site][calc_cnt] =  sim_Ib[site][0] 
													+ sim_Ib[site][2]-sim_Ib[site][0]		// 2SB 
													+ sim_Ib[site][1]-sim_Ib[site][0];		// LSB
						break;
					case 4:							  
						calc_value[site][calc_cnt] =  sim_Ib[site][3];						// 3SB
						break;
					case 5:
						calc_value[site][calc_cnt] =  sim_Ib[site][0] 
													+ sim_Ib[site][3]-sim_Ib[site][0]		// 3SB
													+ sim_Ib[site][1]-sim_Ib[site][0];		// LSB
						break;
					case 6:
						calc_value[site][calc_cnt] =  sim_Ib[site][0] 
													+ sim_Ib[site][3]-sim_Ib[site][0]		// 3SB
													+ sim_Ib[site][2]-sim_Ib[site][0];		// 2SB
						break;
					case 7:
						calc_value[site][calc_cnt] =  sim_Ib[site][0] 
													+ sim_Ib[site][3]-sim_Ib[site][0]		// 3SB 
													+ sim_Ib[site][2]-sim_Ib[site][0]		// 2SB
													+ sim_Ib[site][1]-sim_Ib[site][0];		// LSB
						break;
					case 8:							  // 4SB
						calc_value[site][calc_cnt] =  sim_Ib[site][4];						// 4SB
						break;
					case 9:
						calc_value[site][calc_cnt] =  sim_Ib[site][0] 
													+ sim_Ib[site][4]-sim_Ib[site][0]		// 4SB 
													+ sim_Ib[site][1]-sim_Ib[site][0];		// LSB
						break;
					case 10:
						calc_value[site][calc_cnt] =  sim_Ib[site][0] 
													+ sim_Ib[site][4]-sim_Ib[site][0]		// 4SB
													+ sim_Ib[site][2]-sim_Ib[site][0];		// 2SB
						break;
					case 11:
						calc_value[site][calc_cnt] =  sim_Ib[site][0] 
													+ sim_Ib[site][4]-sim_Ib[site][0]		// 4SB
													+ sim_Ib[site][2]-sim_Ib[site][0]		// 2SB
													+ sim_Ib[site][1]-sim_Ib[site][0];		// 1SB
						break;
					case 12:
						calc_value[site][calc_cnt] =  sim_Ib[site][0] 
													+ sim_Ib[site][4]-sim_Ib[site][0]		// 4SB
													+ sim_Ib[site][3]-sim_Ib[site][0];		// 3SB		 
						break;						 
					case 13:						 
						calc_value[site][calc_cnt] =  sim_Ib[site][0] 
													+ sim_Ib[site][4]-sim_Ib[site][0]		// 4SB
													+ sim_Ib[site][3]-sim_Ib[site][0]		// 3SB
													+ sim_Ib[site][1]-sim_Ib[site][0];		// 1SB			 
						break;						 
					case 14:						 
						calc_value[site][calc_cnt] =  sim_Ib[site][0] 
													+ sim_Ib[site][4]-sim_Ib[site][0]		// 4SB
													+ sim_Ib[site][3]-sim_Ib[site][0]		// 3SB
													+ sim_Ib[site][2]-sim_Ib[site][0];		// 2SB			 
						break;						 
					case 15:						 
						calc_value[site][calc_cnt] =  sim_Ib[site][0] 
													+ sim_Ib[site][4]-sim_Ib[site][0]		// 4SB
													+ sim_Ib[site][3]-sim_Ib[site][0]		// 3SB
													+ sim_Ib[site][2]-sim_Ib[site][0]		// 2SB
													+ sim_Ib[site][1]-sim_Ib[site][0];		// LSB			 
						break;		
				}

				sim_error[site] = (calc_value[site][calc_cnt] - Ib_target);						
				msLogResult(site, DSIndex+calc_cnt, sim_error[site] );

				if(fabs(sim_error[site]) < fabs(trim_error[site]))	// better trim result
				{
					trim_code[site] = calc_cnt;						// update trim choice
					trim_error[site] = fabs(sim_error[site]);				// update error
				}

				if(calc_cnt == 15)
				{
					//trim_code[site]=7;
					eeprom_data[site].Ibias_code = trim_code[site];

					//Trim_Code
					msLogResult(site, DSIndex+calc_cnt+1, trim_code[site]);
					eeprom_data[site].Ibias_trim =	(trim_code[site]<<5 & AT_IBIAS_MSB) | 
													(trim_code[site]<<5 & AT_IBIAS_3SB) | 
													(trim_code[site]<<5 & AT_IBIAS_2SB) | 
													(trim_code[site]<<5 & AT_IBIAS_LSB);
				}
				if(fastBin()) return( msSiteStat( MS_ALL ) );

			}// end for(int calc_cnt = 0; calc_cnt < 4; calc_cnt++) 
		}
		if(fastBin()) return( msSiteStat( MS_ALL ) );
		DSIndex+=17;

		FOR_EACH_SITE( site )
		{
			msLogResult( site, DSIndex, 1000*lsb[site]);
			msLogResult( site, DSIndex+1, (calc_value[site][7]-calc_value[site][8]));
			msLogResult( site, DSIndex+2, Ib_target);
		}
		DSIndex+=3;
		SetSubTestNumber(SubTestNmbr[DSIndex]);

		FOR_EACH_SITE( site )
			payload[site] = eeprom_data[site].VBG_trim | eeprom_data[site].Ibias_trim;	
		serial_write( SHADOW_ANALOG_TRIM, payload, 2 );
	
	}
	else
	{
		DSIndex+=25;
		SetSubTestNumber(SubTestNmbr[DSIndex]);
	}


	//IBias_Posttrim
	apu12mi(GP_FF1_APU, APU12_MI_1X, 100, 13.0 );
	groupgetresults( results, NUM_SITES );
	msScaleDataAll( -1E3, results, NUM_SITES ); //mA to uA
	FOR_EACH_SITE( site )
	{
		if(results[site].value > 20 || results[site].value < 0)
			results[site].value = -9;

		sim_Ib[site][3] = results[site].value;
	}
	msLogResultAll(DSIndex++, results );
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	//log measured vs target error %
	FOR_EACH_SITE( site )
	{
		trim_error[site] = (results[site].value - Ib_target);	// /Ib_target*100;
		msLogResult(site, DSIndex, 1000*trim_error[site] );
	}
	DSIndex++;

	//PTAT bias measurement
	FOR_EACH_SITE( site )						
		payload[site] = MUXA_PTAT;
	serial_write( TEST_MUX, payload, 2 );	

	apu12mi(GP_FF1_APU, APU12_MI_1X, 100, 13.0 );
	groupgetresults( results, NUM_SITES );
	msScaleDataAll( -1E3, results, NUM_SITES ); //mA to uA
	msLogResultAll(DSIndex++, results );
	if(fastBin()) return( msSiteStat( MS_ALL ) );




	// Clean Up Code
	//////apu12set( GP_VREF_APU, APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );

	mclkmode(MCLK_CH0, MCLK_CLOCK, DIVIDER_100KHZ_FROM_20MHZ_MASTER, 0.0);


	/////////////////////////////////////////////////////////////////////////							
	//										   ____D3_FG		
	//										  | ___D2_OUTC	
	//										  || __D1_PWM			
	//					 					  ||| _D0_OUTB				
	//					 					  ||||
	dssforcems	( DSS_ALL_ACTIVE_SITES,	"xxxx xx1x" );

	apu12set(GP_FF1_APU, APU12_FV, 0.0, APU12_3p6V, APU12_100UA, APU12_PIN_TO_VI );
	sp100setcapload( GP_VBB_SPU, SP_FV, 0, SP_100V, SP_100MA, 4);
	
	apu12set(GP_FF1_APU, APU12_OFF, 0.0, APU12_3p6V, APU12_100UA, APU12_PIN_TO_VI );
	sp100set(GP_VBB_SPU, SP_OFF, 0, SP_100V, SP_100MA);

	mbits.set(	
				FF1_APU_o,
				VBB1_SPU_o,
				FF2_QMS_o,
				//VREF_PIN22_APU_c,
				PWM_DCHAN_o,
				FG_DCHAN_o);
	lwait(2 MSEC);

	ibias_test_time = ltime(0);

    return( msSiteStat( MS_ALL ) ); // Return w/status
} // END_ETS_PRGFLOW_FUNC

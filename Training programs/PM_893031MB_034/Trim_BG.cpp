#include	"includes.h"

// Test Function: Trim_BG
ETS_PRGFLOW_FUNC Trim_BG( int DSIndex, LPCTSTR TestLabel )
{
	mark(0);

	if (location == PROBETEST && probepass == POSTBAKE) 
	    return( msSiteStat( MS_ALL ) ); // Return w/status

	if (limits == FT_LIMITS && temperature == ROOM) //zb Reduced Room FT
		return( msSiteStat( MS_ALL ) ); // Return w/status

    //////////////////////////////////////
    // Update test numbering information
    SetTestNumber( TestNmbr[DSIndex] );
    SetSubTestNumber( SubTestNmbr[DSIndex] );


	double		sim_bg[NUM_SITES][6],						// holds VBG for each bit sim combo
				bg_target = 1.205,							//room trim target
				trim_error[NUM_SITES],
				lsb[NUM_SITES],
				sim_error[NUM_SITES],
				calc_value[NUM_SITES][32],
				vbb;

	int			calc_cnt,
				trim_code[NUM_SITES],
				site;

	RESULTS_STR	results[NUM_SITES];

	vbb =	VBB_NOM; 
				
	mbits.set(	VBB1_SPU_c,
				FF1_QMS_c,
				//FF1_QMS_c,						
				//VREF_PIN22_APU_c,
				PWM_DCHAN_c,
				FG_DCHAN_c);
	lwait( 2 MSEC );

	sp100setcapload( GP_VBB_SPU, SP_FV, VBB_MIN, SP_100V, SP_100MA, 4);
	
	qmsset( GP_FF1_QMS, QMS_5V, QMS_10KHZ );
	 
	FOR_EACH_SITE( site )
		payload[site] = TEST_CNTRL_UNLOCK_CODE;
	serial_write( TEST_CNTRL_UNLOCK, payload, 2 );
	

	FOR_EACH_SITE( site )									
		payload[site] = TESTMODE_ENABLE;
	serial_write( TEST_CNTRL_1, payload, 2 );


	FOR_EACH_SITE( site )						
		payload[site] = MUXA_VBG;
	serial_write( TEST_MUX, payload, 2 );	


	FOR_EACH_SITE( site )
		payload[site] = 0x0C00;		//for AB DSC, to disable open drains
	serial_write( 0xA9, payload, 2 );


	if ( GetUserSwitch( GP1 ) || GetUserSwitch( GP4 ))		//if trim is enabled
	{

		//BG_pretrim
		FOR_EACH_SITE( site )
			payload[site] = 0;
		
		serial_write( SHADOW_ANALOG_TRIM, payload, 2 );

		lwait( 5 MSEC );  // was 35, 5
	
		qmsmv( GP_FF1_QMS, QMS_PREC, 200, 5 );
		groupgetresults( results, NUM_SITES );

		FOR_EACH_SITE( site )
		{
			if(results[site].value > 2 || results[site].value < 0)
				results[site].value = -9;

			sim_bg[site][0] = results[site].value;
		}

		//BG_Pretrim
		msLogResultAll( DSIndex++, results );// VBG pre-trim value				
		if(fastBin()) return( msSiteStat( MS_ALL ) );




		// *******************  Initially, sim all 3 bits and calculate other 5 ********************Begin ********

		//BG_LSB_sim
		FOR_EACH_SITE( site )
			payload[site] = AT_VBG_LSB;
		
		serial_write( SHADOW_ANALOG_TRIM, payload, 2 );				

		lwait( 2 MS );
		qmsmv( GP_FF1_QMS, QMS_PREC, 200, 5 );
		groupgetresults( results, NUM_SITES );

		FOR_EACH_SITE( site )
		{
			if(results[site].value > 2 || results[site].value < 0)
				results[site].value = -9;

			sim_bg[site][SB1] = results[site].value;
			lsb[site] = sim_bg[site][SB1]-sim_bg[site][0];

			if(abs(1000*lsb[site])>3)
				lsb[site]=lsb[site];
		}

		msLogResultAll(DSIndex++, results );	// VBG LSB Sim
		if(fastBin()) return( msSiteStat( MS_ALL ) );



		//BG_2SB_sim
		FOR_EACH_SITE( site )
			payload[site] = AT_VBG_2SB;
		
		serial_write( SHADOW_ANALOG_TRIM, payload, 2 );

		lwait( 2 MS );
		qmsmv( GP_FF1_QMS, QMS_PREC, 200, 5 );
		groupgetresults( results, NUM_SITES );

		FOR_EACH_SITE( site )
		{
			if(results[site].value > 2 || results[site].value < 0)
				results[site].value = -9;

			sim_bg[site][SB2] = results[site].value;
		}

		msLogResultAll(DSIndex++, results );	// VBG 3SB Sim
		if(fastBin()) return( msSiteStat( MS_ALL ) );


		//BG_3SB_sim
		FOR_EACH_SITE( site )
			payload[site] = AT_VBG_3SB;
		
		serial_write( SHADOW_ANALOG_TRIM, payload, 2 );

		lwait( 2 MS );
		qmsmv( GP_FF1_QMS, QMS_PREC, 200, 5 );
		groupgetresults( results, NUM_SITES );

		FOR_EACH_SITE( site )
		{
			if(results[site].value > 2 || results[site].value < 0)
				results[site].value = -9;

			sim_bg[site][SB3] = results[site].value;
		}

		msLogResultAll(DSIndex++, results );	// VBG 2SB Sim
		if(fastBin()) return( msSiteStat( MS_ALL ) );


		//BG_4SB_sim
		FOR_EACH_SITE( site )
			payload[site] = AT_VBG_4SB;
		
		serial_write( SHADOW_ANALOG_TRIM, payload, 2 );

		lwait( 2 MS );
		qmsmv( GP_FF1_QMS, QMS_PREC, 200, 5 );
		groupgetresults( results, NUM_SITES );

		FOR_EACH_SITE( site )
		{
			if(results[site].value > 2 || results[site].value < 0)
				results[site].value = -9;

			sim_bg[site][SB4] = results[site].value;
		}

		msLogResultAll(DSIndex++, results );	// VBG 2SB Sim
		if(fastBin()) return( msSiteStat( MS_ALL ) );




		//BG_MSB_sim
		FOR_EACH_SITE( site )
			payload[site] = AT_VBG_MSB;
		
		serial_write( SHADOW_ANALOG_TRIM, payload, 2 );

		lwait( 2 MS );
		qmsmv( GP_FF1_QMS, QMS_PREC, 200, 5 );
		groupgetresults( results, NUM_SITES );

		FOR_EACH_SITE( site )
		{
			if(results[site].value > 2 || results[site].value < 0)
				results[site].value = -9;

			sim_bg[site][SB5] = results[site].value;
		}

		msLogResultAll(DSIndex++, results );	// VBG MSB Sim
		if(fastBin()) return( msSiteStat( MS_ALL ) );
	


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
			trim_error[site] = fabs(sim_bg[site][0] - bg_target);			// initialize error
			trim_code[site] = 0;										// initialize trim choice
			//BG_Pretrim_Error
			msLogResult(site, DSIndex, 1000*trim_error[site] );


			for(calc_cnt = 1; calc_cnt < 32; calc_cnt++)
			{

				switch( calc_cnt )
				{		
					case 1:							  
						calc_value[site][calc_cnt] =  sim_bg[site][1];						// LSB
						break;
					case 2:							  
						calc_value[site][calc_cnt] =  sim_bg[site][2];						// 2SB
						break;
					case 3:
						calc_value[site][calc_cnt] =  sim_bg[site][0] 
													+ sim_bg[site][2]-sim_bg[site][0]		// 2SB 
													+ sim_bg[site][1]-sim_bg[site][0];		// LSB
						break;
					case 4:							  
						calc_value[site][calc_cnt] =  sim_bg[site][3];						// 3SB
						break;
					case 5:
						calc_value[site][calc_cnt] =  sim_bg[site][0] 
													+ sim_bg[site][3]-sim_bg[site][0]		// 3SB
													+ sim_bg[site][1]-sim_bg[site][0];		// LSB
						break;
					case 6:
						calc_value[site][calc_cnt] =  sim_bg[site][0] 
													+ sim_bg[site][3]-sim_bg[site][0]		// 3SB
													+ sim_bg[site][2]-sim_bg[site][0];		// 2SB
						break;
					case 7:
						calc_value[site][calc_cnt] =  sim_bg[site][0] 
													+ sim_bg[site][3]-sim_bg[site][0]		// 3SB 
													+ sim_bg[site][2]-sim_bg[site][0]		// 2SB
													+ sim_bg[site][1]-sim_bg[site][0];		// LSB
						break;
					case 8:							  // 4SB
						calc_value[site][calc_cnt] =  sim_bg[site][4];						// 4SB
						break;
					case 9:
						calc_value[site][calc_cnt] =  sim_bg[site][0] 
													+ sim_bg[site][4]-sim_bg[site][0]		// 4SB 
													+ sim_bg[site][1]-sim_bg[site][0];		// LSB
						break;
					case 10:
						calc_value[site][calc_cnt] =  sim_bg[site][0] 
													+ sim_bg[site][4]-sim_bg[site][0]		// 4SB
													+ sim_bg[site][2]-sim_bg[site][0];		// 2SB
						break;
					case 11:
						calc_value[site][calc_cnt] =  sim_bg[site][0] 
													+ sim_bg[site][4]-sim_bg[site][0]		// 4SB
													+ sim_bg[site][2]-sim_bg[site][0]		// 2SB
													+ sim_bg[site][1]-sim_bg[site][0];		// 1SB
						break;
					case 12:
						calc_value[site][calc_cnt] =  sim_bg[site][0] 
													+ sim_bg[site][4]-sim_bg[site][0]		// 4SB
													+ sim_bg[site][3]-sim_bg[site][0];		// 3SB		 
						break;						 
					case 13:						 
						calc_value[site][calc_cnt] =  sim_bg[site][0] 
													+ sim_bg[site][4]-sim_bg[site][0]		// 4SB
													+ sim_bg[site][3]-sim_bg[site][0]		// 3SB
													+ sim_bg[site][1]-sim_bg[site][0];		// 1SB			 
						break;						 
					case 14:						 
						calc_value[site][calc_cnt] =  sim_bg[site][0] 
													+ sim_bg[site][4]-sim_bg[site][0]		// 4SB
													+ sim_bg[site][3]-sim_bg[site][0]		// 3SB
													+ sim_bg[site][2]-sim_bg[site][0];		// 2SB			 
						break;						 
					case 15:						 
						calc_value[site][calc_cnt] =  sim_bg[site][0] 
													+ sim_bg[site][4]-sim_bg[site][0]		// 4SB
													+ sim_bg[site][3]-sim_bg[site][0]		// 3SB
													+ sim_bg[site][2]-sim_bg[site][0]		// 2SB
													+ sim_bg[site][1]-sim_bg[site][0];		// LSB			 
						break;		
					case 16:							  // 4SB
						calc_value[site][calc_cnt] =  sim_bg[site][5];						// 5SB
						break;
					case 17:
						calc_value[site][calc_cnt] =  sim_bg[site][0] 
													+ sim_bg[site][5]-sim_bg[site][0]		// 5SB 
													+ sim_bg[site][1]-sim_bg[site][0];		// LSB
						break;
					case 18:
						calc_value[site][calc_cnt] =  sim_bg[site][0] 
													+ sim_bg[site][5]-sim_bg[site][0]		// 5SB
													+ sim_bg[site][2]-sim_bg[site][0];		// 2SB
						break;
					case 19:
						calc_value[site][calc_cnt] =  sim_bg[site][0] 
													+ sim_bg[site][5]-sim_bg[site][0]		// 5SB 
													+ sim_bg[site][2]-sim_bg[site][0]		// 2SB
													+ sim_bg[site][1]-sim_bg[site][0];		// LSB
						break;
					case 20:
						calc_value[site][calc_cnt] =  sim_bg[site][0] 
													+ sim_bg[site][5]-sim_bg[site][0]		// 5SB 
													+ sim_bg[site][3]-sim_bg[site][0];		// 3SB
						break;
					case 21:
						calc_value[site][calc_cnt] =  sim_bg[site][0] 
													+ sim_bg[site][5]-sim_bg[site][0]		// 5SB 
													+ sim_bg[site][3]-sim_bg[site][0]		// 3SB
													+ sim_bg[site][1]-sim_bg[site][0];		// LSB
						break;
					case 22:
						calc_value[site][calc_cnt] =  sim_bg[site][0] 
													+ sim_bg[site][5]-sim_bg[site][0]		// 5SB 
													+ sim_bg[site][3]-sim_bg[site][0]		// 3SB
													+ sim_bg[site][2]-sim_bg[site][0];		// 2SB
						break;
					case 23:
						calc_value[site][calc_cnt] =  sim_bg[site][0] 
													+ sim_bg[site][5]-sim_bg[site][0]		// 5SB 
													+ sim_bg[site][3]-sim_bg[site][0]		// 3SB
													+ sim_bg[site][2]-sim_bg[site][0]		// 2SB
													+ sim_bg[site][1]-sim_bg[site][0];		// LSB
						break;
					case 24:
						calc_value[site][calc_cnt] =  sim_bg[site][0] 
													+ sim_bg[site][5]-sim_bg[site][0]		// 5SB
													+ sim_bg[site][4]-sim_bg[site][0];		// 4SB		 
						break;						 
					case 25:						 
						calc_value[site][calc_cnt] =  sim_bg[site][0] 
													+ sim_bg[site][5]-sim_bg[site][0]		// 5SB
													+ sim_bg[site][4]-sim_bg[site][0]		// 4SB
													+ sim_bg[site][1]-sim_bg[site][0];		// LSB			 
						break;						 
					case 26:						 
						calc_value[site][calc_cnt] =  sim_bg[site][0] 
													+ sim_bg[site][5]-sim_bg[site][0]		// 5SB
													+ sim_bg[site][4]-sim_bg[site][0]		// 4SB
													+ sim_bg[site][2]-sim_bg[site][0];		// 2SB			 
						break;							 
					case 27:						 
						calc_value[site][calc_cnt] =  sim_bg[site][0] 
													+ sim_bg[site][5]-sim_bg[site][0]		// 5SB
													+ sim_bg[site][4]-sim_bg[site][0]		// 4SB
													+ sim_bg[site][2]-sim_bg[site][0]		// 2SB			 
													+ sim_bg[site][1]-sim_bg[site][0];		// LSB	
						break;	
					case 28:						 
						calc_value[site][calc_cnt] =  sim_bg[site][0] 
													+ sim_bg[site][5]-sim_bg[site][0]		// 5SB
													+ sim_bg[site][4]-sim_bg[site][0]		// 4SB
													+ sim_bg[site][3]-sim_bg[site][0];		// 3SB			 
						break;	
					case 29:						 
						calc_value[site][calc_cnt] =  sim_bg[site][0] 
													+ sim_bg[site][5]-sim_bg[site][0]		// 5SB
													+ sim_bg[site][4]-sim_bg[site][0]		// 4SB
													+ sim_bg[site][3]-sim_bg[site][0]		// 3SB			 
													+ sim_bg[site][1]-sim_bg[site][0];		// LSB		
						break;	
					case 30:						 
						calc_value[site][calc_cnt] =  sim_bg[site][0] 
													+ sim_bg[site][5]-sim_bg[site][0]		// 5SB
													+ sim_bg[site][4]-sim_bg[site][0]		// 4SB
													+ sim_bg[site][3]-sim_bg[site][0]		// 3SB			 
													+ sim_bg[site][2]-sim_bg[site][0];		// 2SB		
						break;	
					case 31:						 
						calc_value[site][calc_cnt] =  sim_bg[site][0] 
													+ sim_bg[site][5]-sim_bg[site][0]		// 5SB
													+ sim_bg[site][4]-sim_bg[site][0]		// 4SB
													+ sim_bg[site][3]-sim_bg[site][0]		// 3SB			 
													+ sim_bg[site][2]-sim_bg[site][0]		// 2SB		
													+ sim_bg[site][1]-sim_bg[site][0];		// LSB	
						break;	

				}

				sim_error[site] = (calc_value[site][calc_cnt] - bg_target);
				
				//BG_Code1_Error
				//BG_Code2_Error
				//BG_Code3_Error
				//BG_Coden4_Error
				//BG_Coden3_Error
				//BG_Coden2_Error
				//BG_Coden1_Error
				msLogResult(site, DSIndex+calc_cnt, 1000*sim_error[site] );

				if(fabs(sim_error[site]) < trim_error[site])	// better trim result
				{
					trim_code[site] = calc_cnt;						// update trim choice
					trim_error[site] = fabs(sim_error[site]);				// update error
				}

				if(calc_cnt == 31)
				{
					eeprom_data[site].VBG_code = trim_code[site];
					msLogResult(site, DSIndex+calc_cnt+1, trim_code[site]);
					eeprom_data[site].VBG_trim =	(trim_code[site] & AT_VBG_MSB) | 
													(trim_code[site] & AT_VBG_4SB) | 	
													(trim_code[site] & AT_VBG_3SB) | 
													(trim_code[site] & AT_VBG_2SB) | 
													(trim_code[site] & AT_VBG_LSB);
				}
				if(fastBin()) return( msSiteStat( MS_ALL ) );

			}// end for(int calc_cnt = 0; calc_cnt < 4; calc_cnt++) 
		}
		if(fastBin()) return( msSiteStat( MS_ALL ) );
		DSIndex+=33;

		FOR_EACH_SITE( site )
		{
			msLogResult( site, DSIndex, 1000*lsb[site]);
			msLogResult( site, DSIndex+1, 1000*(calc_value[site][16]-calc_value[site][15]));
			msLogResult( site, DSIndex+2, bg_target);
		}
		DSIndex+=3;
		SetSubTestNumber(SubTestNmbr[DSIndex]);
		
		FOR_EACH_SITE( site )
			payload[site] = eeprom_data[site].VBG_trim;// | eeprom_data[site].PLL_trim | eeprom_data[site].Ibias_trim;	
		serial_write( SHADOW_ANALOG_TRIM, payload, 2 );
	}
	else
	{
		DSIndex+=42;
		SetSubTestNumber(SubTestNmbr[DSIndex]);
	}

	qmsmv( GP_FF1_QMS, QMS_PREC, 200, 5 );
	groupgetresults( results, NUM_SITES );
	groupgetresults( BG_results, NUM_SITES );

	FOR_EACH_SITE( site )
	{
		if(results[site].value > 2 || results[site].value < 0)
			results[site].value = -9;

		sim_bg[site][5] = results[site].value;
	}

	//BG_Posttrim
	msLogResultAll(DSIndex++, results );
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	if (location != PROBETEST ) 
	{
		//log measured vs target error %
		FOR_EACH_SITE( site )
		{
			trim_error[site] = (results[site].value - bg_target);	// /bg_target*100;
			msLogResult(site, DSIndex, 1000*trim_error[site] );
		}
	}
	DSIndex++;

	//check vbok margin
	FOR_EACH_SITE( site )									
		payload[site] = VBOK;
	serial_write( TEST_CNTRL_3, payload, 2 );

	lwait(2 MSEC);

	qmsmv( GP_FF1_QMS, QMS_PREC, 21, 5 );
	groupgetresults( results, NUM_SITES );

	FOR_EACH_SITE( site )
	{
		if(results[site].value >1.1 || results[site].value < 1.3)
			results[site].value = 0;
		else
			results[site].value = 1;
	}

	msLogResultAll(DSIndex++, results );
	if(fastBin()) return( msSiteStat( MS_ALL ) );



	// Clean Up Code
	mclkmode(MCLK_CH0, MCLK_CLOCK, DIVIDER_100KHZ_FROM_20MHZ_MASTER, 0.0);

	/////////////////////////////////////////////////////////////////////////		
	/////////////////////////////////////////////////////////////////////////		
	//										  ____D3_FG		
	//										 | ___D2_OUTC	
	//										 || __D1_PWM			
	//					 					 ||| _D0_OUTB				
	//					 					 ||||
	//dssforce	( DRV0_15,   "xxxx xx-x xxxx xx-x" );		
	//dssforce	( DRV16_31,  "xxxx xx-x xxxx xx-x" );		
	
	/////////////////////////////////////////////////////////////////////////							
	//										   ____D3_FG		
	//										  | ___D2_OUTC	
	//										  || __D1_PWM			
	//					 					  ||| _D0_OUTB				
	//					 					  ||||
	dssforcems	( DSS_ALL_ACTIVE_SITES,	"xxxx ----" );

	qmsset( GP_FF1_QMS, QMS_OFF, QMS_10KHZ );
	
	sp100setcapload( GP_VBB_SPU, SP_FV, 0, SP_100V, SP_100MA, 4);
	sp100set( GP_VBB_SPU, SP_OFF, 0, SP_100V, SP_100MA);

	mbits.set(	FF1_QMS_o
				//FF1_QMS_o,						
				//VREF_PIN22_APU_o
				);

	//cbitopen( VBB_TO_CAP );
	lwait(2 MSEC);

	////////////////////
	// MBIT State
	//
	//	PWM - DCHAN
	//	FG - DCHAN
	//	VREF - open
	//	OUTA - open
	//	OUTB - open
	//	OUTC - open
	//  VBB - SPU, SPU2_L
	//  VCP - SPU2
	/////////////////////

	bandgap_test_time = ltime(0);

    return( msSiteStat( MS_ALL ) ); // Return w/status
} // END_ETS_PRGFLOW_FUNC



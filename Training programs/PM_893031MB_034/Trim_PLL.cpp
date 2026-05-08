#include	"includes.h"

// Test Function: Trim_PLL
ETS_PRGFLOW_FUNC Trim_PLL( int DSIndex, LPCTSTR TestLabel )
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


	double		sim_osc[NUM_SITES][64],//[2^PLL_TRIM_BITS],	
				//osc_target = 3.125*0.975,		//for AA customer samples
				osc_target = 3.08,				//updated from 3.125 to 3.08 to improve CPK at ROOM/COLD
				lsb[NUM_SITES],
				trim_error[NUM_SITES],
				sim_error[NUM_SITES],
				freq_array[3],
				freq,
				freq_ref,
				pll_pc,
				vbb,
				calc_value[NUM_SITES][64];//[2^PLL_TRIM_BITS];

	int			i,j,sort_i,
				ds_idx,
				pll_bit,
				site,
				calc_cnt,
				trim_code[NUM_SITES],
				disp_code,
				disp_code_log[NUM_SITES];

	
	unsigned long int	pll_code[64] = 
										{	0x0,														//0
										AT_PLL_LSB,														//1
										AT_PLL_2SB,														//2
										AT_PLL_LSB | AT_PLL_2SB,										//3
										AT_PLL_3SB,														//4
										AT_PLL_3SB | AT_PLL_LSB,										//5
										AT_PLL_3SB | AT_PLL_2SB,										//6
										AT_PLL_3SB | AT_PLL_2SB | AT_PLL_LSB,							//7
										AT_PLL_4SB,														//8
										AT_PLL_4SB | AT_PLL_LSB,										//9
										AT_PLL_4SB | AT_PLL_2SB,										//10
										AT_PLL_4SB | AT_PLL_2SB | AT_PLL_LSB,							//11
										AT_PLL_4SB | AT_PLL_3SB,										//12
										AT_PLL_4SB | AT_PLL_3SB | AT_PLL_LSB,							//13
										AT_PLL_4SB | AT_PLL_3SB | AT_PLL_2SB,							//14
										AT_PLL_4SB | AT_PLL_3SB | AT_PLL_2SB | AT_PLL_LSB,				//15
										AT_PLL_5SB ,													//16
										AT_PLL_5SB | AT_PLL_LSB,										//17
										AT_PLL_5SB | AT_PLL_2SB,										//18
										AT_PLL_5SB | AT_PLL_LSB | AT_PLL_2SB,							//19
										AT_PLL_5SB | AT_PLL_3SB,										//20
										AT_PLL_5SB | AT_PLL_3SB | AT_PLL_LSB,							//21
										AT_PLL_5SB | AT_PLL_3SB | AT_PLL_2SB,							//22
										AT_PLL_5SB | AT_PLL_3SB | AT_PLL_2SB | AT_PLL_LSB,				//23
										AT_PLL_5SB | AT_PLL_4SB,										//24
										AT_PLL_5SB | AT_PLL_4SB | AT_PLL_LSB,							//25
										AT_PLL_5SB | AT_PLL_4SB | AT_PLL_2SB,							//26
										AT_PLL_5SB | AT_PLL_4SB | AT_PLL_2SB | AT_PLL_LSB,				//27
										AT_PLL_5SB | AT_PLL_4SB | AT_PLL_3SB,							//28
										AT_PLL_5SB | AT_PLL_4SB | AT_PLL_3SB | AT_PLL_LSB,				//29
										AT_PLL_5SB | AT_PLL_4SB | AT_PLL_3SB | AT_PLL_2SB,				//30
										AT_PLL_5SB | AT_PLL_4SB | AT_PLL_3SB | AT_PLL_2SB | AT_PLL_LSB, //31
										AT_PLL_MSB,														//32
										AT_PLL_MSB | AT_PLL_LSB,										//33
										AT_PLL_MSB | AT_PLL_2SB,										//34
										AT_PLL_MSB | AT_PLL_LSB | AT_PLL_2SB,							//35
										AT_PLL_MSB | AT_PLL_3SB,										//36
										AT_PLL_MSB | AT_PLL_3SB | AT_PLL_LSB,							//37
										AT_PLL_MSB | AT_PLL_3SB | AT_PLL_2SB,							//38
										AT_PLL_MSB | AT_PLL_3SB | AT_PLL_2SB | AT_PLL_LSB,				//39
										AT_PLL_MSB | AT_PLL_4SB,										//40
										AT_PLL_MSB | AT_PLL_4SB | AT_PLL_LSB,							//41
										AT_PLL_MSB | AT_PLL_4SB | AT_PLL_2SB,							//42
										AT_PLL_MSB | AT_PLL_4SB | AT_PLL_2SB | AT_PLL_LSB,				//43
										AT_PLL_MSB | AT_PLL_4SB | AT_PLL_3SB,							//44
										AT_PLL_MSB | AT_PLL_4SB | AT_PLL_3SB | AT_PLL_LSB,				//45
										AT_PLL_MSB | AT_PLL_4SB | AT_PLL_3SB | AT_PLL_2SB,				//46
										AT_PLL_MSB | AT_PLL_4SB | AT_PLL_3SB | AT_PLL_2SB | AT_PLL_LSB,	//47
										AT_PLL_MSB | AT_PLL_5SB ,										//48
										AT_PLL_MSB | AT_PLL_5SB | AT_PLL_LSB,							//49
										AT_PLL_MSB | AT_PLL_5SB | AT_PLL_2SB,							//50
										AT_PLL_MSB | AT_PLL_5SB | AT_PLL_LSB | AT_PLL_2SB,				//51
										AT_PLL_MSB | AT_PLL_5SB | AT_PLL_3SB,							//52
										AT_PLL_MSB | AT_PLL_5SB | AT_PLL_3SB | AT_PLL_LSB,				//53
										AT_PLL_MSB | AT_PLL_5SB | AT_PLL_3SB | AT_PLL_2SB,				//54
										AT_PLL_MSB | AT_PLL_5SB | AT_PLL_3SB | AT_PLL_2SB | AT_PLL_LSB,	//55
										AT_PLL_MSB | AT_PLL_5SB | AT_PLL_4SB,							//56
										AT_PLL_MSB | AT_PLL_5SB | AT_PLL_4SB | AT_PLL_LSB,				//57
										AT_PLL_MSB | AT_PLL_5SB | AT_PLL_4SB | AT_PLL_2SB,				//58
										AT_PLL_MSB | AT_PLL_5SB | AT_PLL_4SB | AT_PLL_2SB | AT_PLL_LSB,	//59
										AT_PLL_MSB | AT_PLL_5SB | AT_PLL_4SB | AT_PLL_3SB,				//60
										AT_PLL_MSB | AT_PLL_5SB | AT_PLL_4SB | AT_PLL_3SB | AT_PLL_LSB,	//61
										AT_PLL_MSB | AT_PLL_5SB | AT_PLL_4SB | AT_PLL_3SB | AT_PLL_2SB,	//62
										AT_PLL_MSB | AT_PLL_5SB | AT_PLL_4SB | AT_PLL_3SB | AT_PLL_2SB | AT_PLL_LSB 	//63
										};


	/******************** Power Up and Measure Pre-Trim PLL **********************/
	vbb =	VBB_NOM; 

	cbitclose(	FF1_TO_BUFFER,
				FF1_TO_PULLUP
			);			// ES_QS    K0~RD pullup, K5~break F on FG and RD, K1~break F SPD, GPM4~RD buffer out

	mbits.set(
				PULLUP_APU_c, 
				VBB1_SPU_c,
				VBB1_QMS_c,
				PWM_DCHAN_c,
				FG_DCHAN_c,
				FF1_DCHAN_c
			);							
	lwait( 2 MSEC );

	sp100setcapload( GP_VBB_SPU, SP_FV, vbb, SP_100V, SP_100MA, 4 );
	apu12set( GP_PU_APU, APU12_FV, 2.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );		// check pullup voltage			
	lwait(4 MSEC );	

	////////FOR_EACH_SITE( site )
	////////	payload[site] = 0xF;
	////////serial_write( 0xA5, payload, 2 );

	FOR_EACH_SITE( site )
		payload[site] = TEST_CNTRL_UNLOCK_CODE;
	serial_write( TEST_CNTRL_UNLOCK, payload, 2 );

	////FOR_EACH_SITE( site )						
	////	payload[site] = (DMUX_CLK_FB) | DMUX_FF1;
	////serial_write( TC_TM_DIGMUX, payload, 2 );	

	lwait(4 MSEC);

	////FOR_EACH_SITE( site )						
	////	payload[site] = 0x00FF;
	////serial_write( 0xA5, payload, 2 );	
	////lwait(4 MSEC);

///*	FOR_EACH_SITE( site )								
//		payload[site] = MUX_PLLCLK;					
//	serial_write( TEST_CNTRL_3, payload, 2 );	*/	


	if ( GetUserSwitch( GP1 ) || GetUserSwitch( GP4 ))		//if trim is enabled
	{
		FOR_EACH_SITE( site )
			eeprom_data[site].PLL_trim = 0x00;

		FOR_EACH_SITE( site )
			payload[site] = eeprom_data[site].VBG_trim | eeprom_data[site].Ibias_trim;	//load defaults
		
		serial_write( SHADOW_ANALOG_TRIM, payload, 2 );
		dssforcems	( DSS_ALL_ACTIVE_SITES,	"xxxx xZxx" );
		
		FOR_EACH_SITE( site )						
			payload[site] = 0;		
		serial_write( TC_TM_DIGMUX, payload, 2 );	


		FOR_EACH_SITE( site )											
		{					
			payload[site] = (DMUX_CLK_FB) | DMUX_FF1;		//mux out PLL one site at a time
			serial_write( TC_TM_DIGMUX, payload, 2 );	
			lwait( 100 );  

			for(i=0;i<3;i++)
				freq_array[i]=1000;

			for(i=0;i<3;i++)
			{
				tmuset		( TMU_AUTO, 0, TMU_POS, 0, TMU_5MS, 200 );
				tmuxstart	( Dchan_FF1_map[site], 1.0, TMU_NEG );						 						 
				tmuxstop	( Dchan_FF1_map[site], 1.1, TMU_NEG, 200 );				
				tmuarm		( );
				lwait( 500 );  
				freq =	tmumt	( TMUREAD_TIME );
				lwait( 500 );  
				freq /= 200;	//for holdoff
				freq = 1/freq;	//convert to frequency from period
				freq *= 1E3;	//convert to MHz

				for(sort_i=0;sort_i<3;sort_i++)
				{				
					if(freq<freq_array[sort_i])
					{
						for(j=2;j>sort_i;j--)
						{		
							freq_array[j]=freq_array[j-1];	//sorted array
						}
						freq_array[sort_i]=freq;
						sort_i=3;
					}
				}
			}
			
			freq=freq_array[1];		//take median value

			if(freq > 6 || freq < 0.25)
			{
				freq = -9;
			}
			sim_osc[site][0] = freq;

			payload[site] = 0;		//mux out PLL one site at a time
			serial_write( TC_TM_DIGMUX, payload, 2 );	
			lwait( 2 MSEC );  

			//PLL_Pretrim
			msLogResult(site, DSIndex, freq);	// pretrim
			if(fastBin()) return( msSiteStat( MS_ALL ) );
		}
		DSIndex++;
		SetSubTestNumber( SubTestNmbr[DSIndex] );

		//To sim each bit separately:
		//for (int bit = 0; bit < PLL_TRIM_BITS; bit++)
		//for (int bit = 0; bit < 64; bit++)
		for (int bit = 0; bit < PLL_TRIM_BITS; bit++)
		{

			pll_bit = (int)(pow(2.0,bit));
			//pll_bit = bit;
			FOR_EACH_SITE( site )
				payload[site] = eeprom_data[site].VBG_trim | 
								eeprom_data[site].Ibias_trim |
								(pll_bit<<9);
			serial_write( SHADOW_ANALOG_TRIM, payload, 2 );
			lwait( 3 MSEC ); 

			FOR_EACH_SITE( site )											
				payload[site] = 0x0;

			FOR_EACH_SITE( site )											
			{

				payload[site] = (DMUX_CLK_FB) | DMUX_FF1;		//mux out PLL one site at a time
				serial_write( TC_TM_DIGMUX, payload, 2 );	
				lwait( 100 );  

				for(i=0;i<3;i++)
					freq_array[i]=1000;

				for(i=0;i<3;i++)
				{
					tmuset		( TMU_AUTO, 0, TMU_POS, 0, TMU_5MS, 200 );
					tmuxstart	( Dchan_FF1_map[site], 1.0, TMU_NEG );						 					 
					tmuxstop	( Dchan_FF1_map[site], 1.1, TMU_NEG, 200 );
					tmuarm		( );
					lwait( 500 );  
					freq =	tmumt	( TMUREAD_TIME );
					lwait( 500 );  
					freq /= 200;	//for holdoff
					freq = 1/freq;	//convert to frequency from period
					freq *= 1E3;	//convert to MHz
					lwait( 200 );  
					for(sort_i=0;sort_i<3;sort_i++)
					{				
						if(freq<freq_array[sort_i])
						{
							for(j=2;j>sort_i;j--)
							{		
								freq_array[j]=freq_array[j-1];	//sorted array
							}
							freq_array[sort_i]=freq;
							sort_i=3;
						}
					}
				}
				freq=freq_array[1];		//take median value
				sim_osc[site][bit+1] = freq;

				payload[site] = 0;		//mux out PLL one site at a time
				serial_write( TC_TM_DIGMUX, payload, 2 );	

				msLogResult(site, DSIndex, freq);
				if(fastBin()) return( msSiteStat( MS_ALL ) );

				if(bit==0)
				{
					lsb[site] = sim_osc[site][1]-sim_osc[site][0];
					if((lsb[site])>.03 || (lsb[site])<.01)
						lsb[site]=lsb[site];
				}

			}
			DSIndex++;
			SetSubTestNumber( SubTestNmbr[DSIndex] );
		}


		/******************** Trim Calculation for each state and pick best trim code **********************/
			

		FOR_EACH_SITE(site)
		{
			trim_error[site] = (sim_osc[site][0] - osc_target);			// initialize error
			trim_code[site] = 0;										// initialize trim choice
			//PLL_Pretrim_Error
			msLogResult(site, DSIndex, trim_error[site]);
			disp_code_log[site] = 0;
			
			
			for(calc_cnt = 1; calc_cnt < 64; calc_cnt++)
			{
				calc_value[site][calc_cnt] =  sim_osc[site][calc_cnt];
				disp_code = calc_cnt;
				switch( calc_cnt )
				{
				case 1:							  
					calc_value[site][calc_cnt] =  sim_osc[site][1];						// LSB
					disp_code = 1;
					break;
				case 2:							  
					calc_value[site][calc_cnt] =  sim_osc[site][2];						// 2SB
					disp_code = 2;
					break;
				case 3:
					calc_value[site][calc_cnt] =  sim_osc[site][0] 
												+ sim_osc[site][2]-sim_osc[site][0]		// 2SB 
												+ sim_osc[site][1]-sim_osc[site][0];	// LSB
					disp_code = 3;
					break;
				case 4:							  
					calc_value[site][calc_cnt] =  sim_osc[site][3];						// 3SB
					disp_code = 4;
					break;
				case 5:
					calc_value[site][calc_cnt] =  sim_osc[site][0] 
												+ sim_osc[site][3]-sim_osc[site][0]		// 3SB
												+ sim_osc[site][1]-sim_osc[site][0];	// LSB
					disp_code = 5;
					break;
				case 6:
					calc_value[site][calc_cnt] =  sim_osc[site][0] 
												+ sim_osc[site][3]-sim_osc[site][0]		// 3SB
												+ sim_osc[site][2]-sim_osc[site][0];	// 2SB
					disp_code = 6;
					break;
				case 7:
					calc_value[site][calc_cnt] =  sim_osc[site][0] 
												+ sim_osc[site][3]-sim_osc[site][0]		// 3SB 
												+ sim_osc[site][2]-sim_osc[site][0]		// 2SB
												+ sim_osc[site][1]-sim_osc[site][0];	// LSB
					disp_code = 7;
					break;
				case 8:							  // 4SB
					calc_value[site][calc_cnt] =  sim_osc[site][4];						// 4SB
					disp_code = 8;
					break;
				case 9:
					calc_value[site][calc_cnt] =  sim_osc[site][0] 
												+ sim_osc[site][4]-sim_osc[site][0]		// 4SB 
												+ sim_osc[site][1]-sim_osc[site][0];	// LSB
					disp_code = 9;
					break;
				case 10:
					calc_value[site][calc_cnt] =  sim_osc[site][0] 
												+ sim_osc[site][4]-sim_osc[site][0]		// 4SB
												+ sim_osc[site][2]-sim_osc[site][0];	// 2SB
					disp_code = 10;
					break;
				case 11:
					calc_value[site][calc_cnt] =  sim_osc[site][0] 
												+ sim_osc[site][4]-sim_osc[site][0]		// 4SB
												+ sim_osc[site][2]-sim_osc[site][0]		// 2SB
												+ sim_osc[site][1]-sim_osc[site][0];	// 1SB
					disp_code = 11;
					break;
				case 12:
					calc_value[site][calc_cnt] =  sim_osc[site][0] 
												+ sim_osc[site][4]-sim_osc[site][0]		// 4SB
												+ sim_osc[site][3]-sim_osc[site][0];	// 3SB
					disp_code = 12;				 
					break;						 
				case 13:						 
					calc_value[site][calc_cnt] =  sim_osc[site][0] 
												+ sim_osc[site][4]-sim_osc[site][0]		// 4SB
												+ sim_osc[site][3]-sim_osc[site][0]		// 3SB
												+ sim_osc[site][1]-sim_osc[site][0];	// 1SB
					disp_code = 13;				 
					break;						 
				case 14:						 
					calc_value[site][calc_cnt] =  sim_osc[site][0] 
												+ sim_osc[site][4]-sim_osc[site][0]		// 4SB
												+ sim_osc[site][3]-sim_osc[site][0]		// 3SB
												+ sim_osc[site][2]-sim_osc[site][0];	// 2SB
					disp_code = 14;				 
					break;						 
				case 15:						 
					calc_value[site][calc_cnt] =  sim_osc[site][0] 
												+ sim_osc[site][4]-sim_osc[site][0]		// 4SB
												+ sim_osc[site][3]-sim_osc[site][0]		// 3SB
												+ sim_osc[site][2]-sim_osc[site][0]		// 2SB
												+ sim_osc[site][1]-sim_osc[site][0];	// LSB
					disp_code = 15;				 
					break;											 
				case 16:						  // 5SB
					calc_value[site][calc_cnt] =  sim_osc[site][5];						// 5SB
					disp_code = 16;
					break;
				case 17:
					calc_value[site][calc_cnt] =  sim_osc[site][0]
												+ sim_osc[site][5]-sim_osc[site][0]		// 5SB
												+ sim_osc[site][1]-sim_osc[site][0];	// LSB
					disp_code = 17;
					break;
				case 18:
					calc_value[site][calc_cnt] =  sim_osc[site][0] 
												+ sim_osc[site][5]-sim_osc[site][0]		// 5SB
												+ sim_osc[site][2]-sim_osc[site][0];	// 2SB
					disp_code = 18;
					break;
				case 19:
					calc_value[site][calc_cnt] =  sim_osc[site][0] 
												+ sim_osc[site][5]-sim_osc[site][0]		// 5SB
												+ sim_osc[site][2]-sim_osc[site][0]		// 2SB
												+ sim_osc[site][1]-sim_osc[site][0];	// LSB
					disp_code = 19;
					break;
				case 20:
					calc_value[site][calc_cnt] =  sim_osc[site][0] 
												+ sim_osc[site][5]-sim_osc[site][0]		// 5SB
												+ sim_osc[site][3]-sim_osc[site][0];	// 3SB
					disp_code = 20;
					break;
				case 21:
					calc_value[site][calc_cnt] =  sim_osc[site][0] 
												+ sim_osc[site][5]-sim_osc[site][0]		// 5SB
												+ sim_osc[site][3]-sim_osc[site][0]		// 3SB
												+ sim_osc[site][1]-sim_osc[site][0];	// 1SB
					disp_code = 21;
					break;
				case 22:
					calc_value[site][calc_cnt] =  sim_osc[site][0] 
												+ sim_osc[site][5]-sim_osc[site][0]		// 5SB
												+ sim_osc[site][3]-sim_osc[site][0]		// 3SB 
												+ sim_osc[site][2]-sim_osc[site][0];	// 2SB
					disp_code = 22;
					break;
				case 23:
					calc_value[site][calc_cnt] =  sim_osc[site][0] 
												+ sim_osc[site][5]-sim_osc[site][0]		// 5SB
												+ sim_osc[site][3]-sim_osc[site][0]		// 3SB
												+ sim_osc[site][2]-sim_osc[site][0]		// 2SB
												+ sim_osc[site][1]-sim_osc[site][0];	// 1SB
					disp_code = 23;
					break;
				case 24:
					calc_value[site][calc_cnt] =  sim_osc[site][0]						
												+ sim_osc[site][5]-sim_osc[site][0]		// 5SB
												+ sim_osc[site][4]-sim_osc[site][0];	// 4SB
					disp_code = 24;
					break;
				case 25:
					calc_value[site][calc_cnt] =  sim_osc[site][0] 
												+ sim_osc[site][5]-sim_osc[site][0]		// 5SB
												+ sim_osc[site][4]-sim_osc[site][0]		// 4SB
												+ sim_osc[site][1]-sim_osc[site][0];	// LSB
					disp_code = 25;
					break;
				case 26:
					calc_value[site][calc_cnt] =  sim_osc[site][0] 
												+ sim_osc[site][5]-sim_osc[site][0]		// 5SB
												+ sim_osc[site][4]-sim_osc[site][0]		// 4SB
												+ sim_osc[site][2]-sim_osc[site][0];	// 2SB
					disp_code = 26;
					break;
				case 27:
					calc_value[site][calc_cnt] =  sim_osc[site][0] 
												+ sim_osc[site][5]-sim_osc[site][0]		// 5SB
												+ sim_osc[site][4]-sim_osc[site][0]		// 4SB
												+ sim_osc[site][2]-sim_osc[site][0]		// 2SB
												+ sim_osc[site][1]-sim_osc[site][0];	// 1SB
					disp_code = 27;
					break;
				case 28:
					calc_value[site][calc_cnt] =  sim_osc[site][0] 
												+ sim_osc[site][5]-sim_osc[site][0]		// 5SB 
												+ sim_osc[site][4]-sim_osc[site][0]		// 4SB
												+ sim_osc[site][3]-sim_osc[site][0];	// 3SB
					disp_code = 28;
					break;
				case 29:
					calc_value[site][calc_cnt] =  sim_osc[site][0] 
												+ sim_osc[site][5]-sim_osc[site][0]		// 5SB
												+ sim_osc[site][4]-sim_osc[site][0]		// 4SB
												+ sim_osc[site][3]-sim_osc[site][0]		// 3SB
												+ sim_osc[site][1]-sim_osc[site][0];	// 1SB
					disp_code = 29;
					break;
				case 30:
					calc_value[site][calc_cnt] =  sim_osc[site][0] 
												+ sim_osc[site][5]-sim_osc[site][0]		// 5SB
												+ sim_osc[site][4]-sim_osc[site][0]		// 4SB
												+ sim_osc[site][3]-sim_osc[site][0]		// 3SB
												+ sim_osc[site][2]-sim_osc[site][0];	// 2SB
					disp_code = 30;
					break;
				case 31:
					calc_value[site][calc_cnt] =  sim_osc[site][0]
												+ sim_osc[site][5]-sim_osc[site][0]		// 5SB
												+ sim_osc[site][4]-sim_osc[site][0]		// 4SB
												+ sim_osc[site][3]-sim_osc[site][0]		// 3SB
												+ sim_osc[site][2]-sim_osc[site][0]		// 2SB
												+ sim_osc[site][1]-sim_osc[site][0];	// 1SB
					disp_code = 31;
					break;
				case 32:							 
					calc_value[site][calc_cnt] =  sim_osc[site][6];						// 6SB
					disp_code = 32;
					break;
				case 33:							  
					calc_value[site][calc_cnt] =  sim_osc[site][0]
												+ sim_osc[site][6]-sim_osc[site][0]		// 6SB
												+ sim_osc[site][1]-sim_osc[site][0];	// LSB
					disp_code = 33;
					break;
				case 34:
					calc_value[site][calc_cnt] =  sim_osc[site][0]
												+ sim_osc[site][6]-sim_osc[site][0]		// 6SB
												+ sim_osc[site][2]-sim_osc[site][0];	// 2SB
					disp_code = 34;
					break;
				case 35:							  
					calc_value[site][calc_cnt] =  sim_osc[site][0]
												+ sim_osc[site][6]-sim_osc[site][0]		// 6SB
												+ sim_osc[site][2]-sim_osc[site][0]		// 2SB
												+ sim_osc[site][1]-sim_osc[site][0];	// LSB
												
					disp_code = 35;
					break;
				case 36:
					calc_value[site][calc_cnt] =  sim_osc[site][0] 
												+ sim_osc[site][6]-sim_osc[site][0]		// 6SB
												+ sim_osc[site][3]-sim_osc[site][0];	// 3SB
					disp_code = 36;
					break;
				case 37:
					calc_value[site][calc_cnt] =  sim_osc[site][0] 
												+ sim_osc[site][6]-sim_osc[site][0]		// 6SB
												+ sim_osc[site][3]-sim_osc[site][0]		// 3SB
												+ sim_osc[site][1]-sim_osc[site][0];	// LSB
					disp_code = 37;
					break;
				case 38:
					calc_value[site][calc_cnt] =  sim_osc[site][0] 
												+ sim_osc[site][6]-sim_osc[site][0]		// 6SB
												+ sim_osc[site][3]-sim_osc[site][0]		// 3SB
												+ sim_osc[site][2]-sim_osc[site][0];	// 2SB
					disp_code = 38;
					break;
				case 39:							 
					calc_value[site][calc_cnt] =  sim_osc[site][0] 
												+ sim_osc[site][6]-sim_osc[site][0]		// 6SB
												+ sim_osc[site][3]-sim_osc[site][0]		// 3SB
												+ sim_osc[site][2]-sim_osc[site][0]		// 2SB
												+ sim_osc[site][1]-sim_osc[site][0];	// LSB
					disp_code = 39;
					break;
				case 40:
					calc_value[site][calc_cnt] =  sim_osc[site][0]
												+ sim_osc[site][6]-sim_osc[site][0]		// 6SB
												+ sim_osc[site][4]-sim_osc[site][0];	// 4SB 
					disp_code = 40;
					break;
				case 41:
					calc_value[site][calc_cnt] =  sim_osc[site][0] 
												+ sim_osc[site][6]-sim_osc[site][0]		// 6SB
												+ sim_osc[site][4]-sim_osc[site][0]		// 4SB 
												+ sim_osc[site][1]-sim_osc[site][0];	// LSB
					disp_code = 41;
					break;
				case 42:
					calc_value[site][calc_cnt] =  sim_osc[site][0] 
												+ sim_osc[site][6]-sim_osc[site][0]		// 6SB
												+ sim_osc[site][4]-sim_osc[site][0]		// 4SB
												+ sim_osc[site][2]-sim_osc[site][0];	// 2SB
					disp_code = 42;
					break;
				case 43:
				calc_value[site][calc_cnt] =  sim_osc[site][0] 
												+ sim_osc[site][6]-sim_osc[site][0]		// 6SB
												+ sim_osc[site][4]-sim_osc[site][0]		// 4SB
												+ sim_osc[site][2]-sim_osc[site][0]		// 2SB
												+ sim_osc[site][1]-sim_osc[site][0];	// 1SB
					disp_code = 43;				 
					break;						 
				case 44:						 
					calc_value[site][calc_cnt] =  sim_osc[site][0]
												+ sim_osc[site][6]-sim_osc[site][0]		// 6SB
												+ sim_osc[site][4]-sim_osc[site][0]		// 4SB
												+ sim_osc[site][3]-sim_osc[site][0];	// 3SB
					disp_code = 44;				 
					break;						 
				case 45:						 
					calc_value[site][calc_cnt] =  sim_osc[site][0]
												+ sim_osc[site][6]-sim_osc[site][0]		// 6SB
												+ sim_osc[site][4]-sim_osc[site][0]		// 4SB
												+ sim_osc[site][3]-sim_osc[site][0]		// 3SB
												+ sim_osc[site][1]-sim_osc[site][0];	// 1SB
					disp_code = 45;				 
					break;						 
				case 46:						 
					calc_value[site][calc_cnt] =  sim_osc[site][0]
												+ sim_osc[site][6]-sim_osc[site][0]		// 6SB
												+ sim_osc[site][4]-sim_osc[site][0]		// 4SB
												+ sim_osc[site][3]-sim_osc[site][0]		// 3SB
												+ sim_osc[site][2]-sim_osc[site][0];	// 2SB
					disp_code = 46;				 
					break;											 
				case 47:						  
					calc_value[site][calc_cnt] =  sim_osc[site][0]
												+ sim_osc[site][6]-sim_osc[site][0]		// 6SB
												+ sim_osc[site][4]-sim_osc[site][0]		// 4SB
												+ sim_osc[site][3]-sim_osc[site][0]		// 3SB
												+ sim_osc[site][2]-sim_osc[site][0]		// 2SB
												+ sim_osc[site][1]-sim_osc[site][0];	// LSB
					disp_code = 47;
					break;
				case 48:
					calc_value[site][calc_cnt] =  sim_osc[site][0]
												+ sim_osc[site][6]-sim_osc[site][0]		// 6SB
												+ sim_osc[site][5]-sim_osc[site][0];	// 5SB
					disp_code = 48;
					break;
				case 49:
					calc_value[site][calc_cnt] =  sim_osc[site][0]
												+ sim_osc[site][6]-sim_osc[site][0]		// 6SB
												+ sim_osc[site][5]-sim_osc[site][0]		// 5SB
												+ sim_osc[site][1]-sim_osc[site][0];	// LSB
					disp_code = 49;
					break;
				case 50:
					calc_value[site][calc_cnt] =  sim_osc[site][0]
												+ sim_osc[site][6]-sim_osc[site][0]		// 6SB
												+ sim_osc[site][5]-sim_osc[site][0]		// 5SB
												+ sim_osc[site][2]-sim_osc[site][0];	// 2SB
					disp_code = 50;
					break;
				case 51:
					calc_value[site][calc_cnt] =  sim_osc[site][0] 
												+ sim_osc[site][6]-sim_osc[site][0]		// 6SB
												+ sim_osc[site][5]-sim_osc[site][0]		// 5SB
												+ sim_osc[site][2]-sim_osc[site][0]		// 2SB
												+ sim_osc[site][1]-sim_osc[site][0];	// 1SB
					disp_code = 51;
					break;
				case 52:
					calc_value[site][calc_cnt] =  sim_osc[site][0]
												+ sim_osc[site][6]-sim_osc[site][0]		// 6SB
												+ sim_osc[site][5]-sim_osc[site][0]		// 5SB
												+ sim_osc[site][3]-sim_osc[site][0];	// 3SB
					disp_code = 52;
					break;
				case 53:
					calc_value[site][calc_cnt] =  sim_osc[site][0] 
												+ sim_osc[site][6]-sim_osc[site][0]		// 6SB
												+ sim_osc[site][5]-sim_osc[site][0]		// 5SB
												+ sim_osc[site][3]-sim_osc[site][0]		// 3SB 
												+ sim_osc[site][1]-sim_osc[site][0];	// LSB
					disp_code = 53;
					break;
				case 54:
					calc_value[site][calc_cnt] =  sim_osc[site][0] 
												+ sim_osc[site][6]-sim_osc[site][0]		// 6SB
												+ sim_osc[site][5]-sim_osc[site][0]		// 5SB
												+ sim_osc[site][3]-sim_osc[site][0]		// 3SB 
												+ sim_osc[site][2]-sim_osc[site][0];	// 2SB
					disp_code = 54;
					break;
				case 55:
					calc_value[site][calc_cnt] =  sim_osc[site][0] 
												+ sim_osc[site][6]-sim_osc[site][0]		// 6SB
												+ sim_osc[site][5]-sim_osc[site][0]		// 5SB
												+ sim_osc[site][3]-sim_osc[site][0]		// 3SB
												+ sim_osc[site][2]-sim_osc[site][0]		// 2SB
												+ sim_osc[site][1]-sim_osc[site][0];	// 1SB
					disp_code = 55;
					break;
				case 56:
					calc_value[site][calc_cnt] =  sim_osc[site][0]
												+ sim_osc[site][6]-sim_osc[site][0]		// 6SB
												+ sim_osc[site][5]-sim_osc[site][0]		// 5SB
												+ sim_osc[site][4]-sim_osc[site][0];	// 4SB
					disp_code = 56;
					break;
				case 57:
					calc_value[site][calc_cnt] =  sim_osc[site][0] 
												+ sim_osc[site][6]-sim_osc[site][0]		// 6SB
												+ sim_osc[site][5]-sim_osc[site][0]		// 5SB
												+ sim_osc[site][4]-sim_osc[site][0]		// 4SB
												+ sim_osc[site][1]-sim_osc[site][0];	// LSB
					disp_code = 57;
					break;
				case 58:
					calc_value[site][calc_cnt] =  sim_osc[site][0]
												+ sim_osc[site][6]-sim_osc[site][0]		// 6SB
												+ sim_osc[site][5]-sim_osc[site][0]		// 5SB
												+ sim_osc[site][4]-sim_osc[site][0]		// 4SB
												+ sim_osc[site][2]-sim_osc[site][0];	// 2SB
					disp_code = 58;
					break;
				case 59:
					calc_value[site][calc_cnt] =  sim_osc[site][0]
												+ sim_osc[site][6]-sim_osc[site][0]		// 6SB
												+ sim_osc[site][5]-sim_osc[site][0]		// 5SB
												+ sim_osc[site][4]-sim_osc[site][0]		// 4SB
												+ sim_osc[site][2]-sim_osc[site][0]		// 2SB
												+ sim_osc[site][1]-sim_osc[site][0];	// 1SB
					disp_code = 59;
					break;
				case 60:
					calc_value[site][calc_cnt] =  sim_osc[site][0]
												+ sim_osc[site][6]-sim_osc[site][0]		// 6SB
												+ sim_osc[site][5]-sim_osc[site][0]		// 5SB 
												+ sim_osc[site][4]-sim_osc[site][0]		// 4SB
												+ sim_osc[site][3]-sim_osc[site][0];	// 3SB
					disp_code = 60;
					break;
				case 61:
					calc_value[site][calc_cnt] =  sim_osc[site][0]
												+ sim_osc[site][6]-sim_osc[site][0]		// 6SB
												+ sim_osc[site][5]-sim_osc[site][0]		// 5SB
												+ sim_osc[site][4]-sim_osc[site][0]		// 4SB
												+ sim_osc[site][3]-sim_osc[site][0]		// 3SB
												+ sim_osc[site][1]-sim_osc[site][0];	// 1SB
					disp_code = 61;
					break;
				case 62:
					calc_value[site][calc_cnt] =  sim_osc[site][0]
												+ sim_osc[site][6]-sim_osc[site][0]		// 6SB
												+ sim_osc[site][5]-sim_osc[site][0]		// 5SB
												+ sim_osc[site][4]-sim_osc[site][0]		// 4SB
												+ sim_osc[site][3]-sim_osc[site][0]		// 3SB
												+ sim_osc[site][2]-sim_osc[site][0];	// 2SB
					disp_code = 62;
					break;
				case 63:
					calc_value[site][calc_cnt] =  sim_osc[site][0]
												+ sim_osc[site][6]-sim_osc[site][0]		// 6SB
												+ sim_osc[site][5]-sim_osc[site][0]		// 5SB
												+ sim_osc[site][4]-sim_osc[site][0]		// 4SB
												+ sim_osc[site][3]-sim_osc[site][0]		// 3SB
												+ sim_osc[site][2]-sim_osc[site][0]		// 2SB
												+ sim_osc[site][1]-sim_osc[site][0];	// 1SB
					disp_code = 63;
					break;
			}

				ds_idx = DSIndex+(calc_cnt*2-1);
				msLogResult(site, ds_idx, calc_value[site][calc_cnt]);

				sim_error[site] = (calc_value[site][calc_cnt] - osc_target);
				//PLL_Code_X_Error
				ds_idx = DSIndex+(calc_cnt*2);
				msLogResult(site, ds_idx, sim_error[site]);

				sim_error[site] = (calc_value[site][calc_cnt] - osc_target);

				//don't trim is trim error is within 20kHz
				if((fabs(trim_error[site])>0.02) && (fabs(sim_error[site]) < fabs(trim_error[site]))	&& (calc_cnt < (64))) // better trim result for code 63 and below
				{
					trim_code[site] = calc_cnt;				// update trim choice
					trim_error[site] = sim_error[site];		// update error
					disp_code_log[site] = disp_code;
				}

				if(calc_cnt == (63))	//if it's the last one...
				{
					//PLL_Trim_Code
					msLogResult(site, ds_idx+1, disp_code_log[site]);	// final result		
					if(fastBin()) return( msSiteStat( MS_ALL ) );

					eeprom_data[site].PLL_trim = pll_code[trim_code[site]];
					eeprom_data[site].PLL_code = trim_code[site];
				}

			}// end for(int calc_cnt = 0; calc_cnt < 64 calc_cnt++) 
		}
		if fastBin()	return( msSiteStat( MS_ALL ) );

		DSIndex+=128;
		SetSubTestNumber( SubTestNmbr[DSIndex] );

		FOR_EACH_SITE( site )
		{
			msLogResult( site, DSIndex, 1000*lsb[site]);
			msLogResult( site, DSIndex+1, (calc_value[site][31]-calc_value[site][32]));
			msLogResult( site, DSIndex+2, osc_target);
		}
		DSIndex+=3;
		SetSubTestNumber(SubTestNmbr[DSIndex]);

		FOR_EACH_SITE( site )
			payload[site] = eeprom_data[site].VBG_trim | eeprom_data[site].PLL_trim | eeprom_data[site].Ibias_trim;
		serial_write( SHADOW_ANALOG_TRIM, payload, 2 );
		
	}	//end of 'if( limits == FT_LIMITS && temperature == ROOM )
	else
	{
		DSIndex+=138;									
		SetSubTestNumber(SubTestNmbr[DSIndex]);
	}


	if (location == PACKAGETEST && temperature == COLD_N40)	//to improve repeatability at COLD
		lwait(1000 MSEC);


	//********************** Use testmode to measure PLL feedback on FF1 ********************/
	FOR_EACH_SITE( site )
	{

		payload[site] = (DMUX_CLK_FB) | DMUX_FF1;		//mux out PLL one site at a time
		serial_write( TC_TM_DIGMUX, payload, 2 );	
		lwait( 100 );  

		for(i=0;i<3;i++)
			freq_array[i]=1000;

		for(i=0;i<3;i++)
		{
			tmuset		( TMU_AUTO, 0, TMU_POS, 0, TMU_5MS, 200 );
			tmuxstart	( Dchan_FF1_map[site], 1.0, TMU_NEG );
			tmuxstop	( Dchan_FF1_map[site], 1.1, TMU_NEG, 200 );
			tmuarm		( );
			lwait( 500 );  
			freq =	tmumt	( TMUREAD_TIME );
			lwait( 500 );  
			freq /= 200;	//for holdoff
			freq = 1/freq;	//convert to frequency from period
			freq *= 1E3;	//convert to MHz
			for(sort_i=0;sort_i<3;sort_i++)
			{				
				if(freq<freq_array[sort_i])
				{
					for(j=2;j>sort_i;j--)
					{		
						freq_array[j]=freq_array[j-1];	//sorted array
					}
					freq_array[sort_i]=freq;
					sort_i=3;
				}
			}
		}
		freq=freq_array[1];		//take median value

		if(freq > 6 || freq < 0.25)
		{
			freq = -9;
		}
		
		payload[site] = 0;		//mux out PLL one site at a time
		serial_write( TC_TM_DIGMUX, payload, 2 );	

		//PLL_Posttrim
		msLogResult(site, DSIndex, freq);	// posttrim

		////if( (limits == FT_LIMITS && temperature == HOT_125) || ( GetUserSwitch(ROOM_FT_TRIM_GP1) && temperature == ROOM ))
		////{
			pll_pc = (freq - osc_target);	///osc_target*100;
			//pll_pc = (freq - 3.125)/3.125*100;

			//convert to kHz
			msLogResult(site, DSIndex+1, 1000*pll_pc );
		////}
		
		freq = (freq*8.0/1020.0)*1000;	//motor frequency in kHz
		msLogResult(site, DSIndex+2, freq );

	}
	DSIndex+=3;
	SetSubTestNumber( SubTestNmbr[DSIndex] );
	if fastBin()	return( msSiteStat( MS_ALL ) );


	//********************** Use testmode to measure PLL reference on FF1 ********************/

	FOR_EACH_SITE( site )						
		payload[site] = (DMUX_CLK_REF) | DMUX_FF1;
	serial_write( TC_TM_DIGMUX, payload, 2 );	

	FOR_EACH_SITE( site )								
		payload[site] = 0xFF;	//turn on the charge pump
	serial_write( 0xA5, payload, 2 );
	lwait( 2 MSEC );  

	FOR_EACH_SITE( site )
	{
		tmuset		( TMU_AUTO, 0, TMU_POS, 0, TMU_5MS, 200 );
		tmuxstart	( Dchan_FF1_map[site], 1.0, TMU_NEG );
		tmuxstop	( Dchan_FF1_map[site], 1.1, TMU_NEG, 100 );
		tmuarm		( );

		freq_ref =	tmumt	( TMUREAD_TIME );
		freq_ref /= 100;	//for holdoff
		period_phz[site] = freq_ref;
		freq_ref = 1/freq_ref;	//convert to frequency from period
		freq_ref *= 1E3;	//convert to MHz

		if(freq_ref > 6 || freq_ref < 0.25)
		{
			freq_ref = -9;
		}
		
		//PLL_Posttrim
		msLogResult(site, DSIndex, freq_ref);	// posttrim
	}
	DSIndex++;
	SetSubTestNumber( SubTestNmbr[DSIndex] );
	if(fastBin()) return( msSiteStat( MS_ALL ) );



	tmuset		( TMU_OFF, 0, TMU_POS, 0, TMU_1US, 200 );
	tmuxstart	( 7, 2.0, TMU_POS );		//park on unused channel~ was 1 for 5941
	tmuxstop	( 7, 2.0, TMU_POS, 100 );	//park on unused channel

	// Posttrim IBB tests

	sp100set( GP_VBB_SPU, SP_FVAWG, 0, SP_100V, SP_100MA );
	lwait ( 1 MSEC );

	apu12set( GP_PU_APU, APU12_OFF, FF1_PU_V, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	cbitopen(	FF1_TO_PULLUP);
	lwait ( 2 MSEC ); 

	sp100awgselect( GP_VBB_SPU, VBB_IBB_AWG );
	sp100set( GP_VBB_SPU, SP_FVAWG, VBB_NOM, SP_100V, SP_100MA );

	sp100adcmode( GP_VBB_SPU, SP_MV_OFF, SP_MI_1X, 1 );
	dspmode( GP_VBB_SPU, DSP_SP100, SP100_ON );
	

	FOR_EACH_SITE( site )								
		payload[site] = 0x0;	//turn off the charge pump to remove CP1 spike
	serial_write( 0xA5, payload, 2 );




	cbitopen(	FF1_TO_BUFFER,
				FF1_TO_PULLUP);		
	lwait( 2 MSEC );

	mbits.set(	PULLUP_APU_o,
				FF1_DCHAN_o,
				PWM_DCHAN_o,
				FG_DCHAN_o,
				VBB1_QMS_o);
	lwait ( 2 MSEC );		

	sp100set( GP_VBB_SPU, SP_FV, 0.0, SP_100V, SP_100MA );
	sp100adcmode( GP_VBB_SPU, SP_MV_OFF, SP_MI_OFF, 1 );
	dspmode( GP_VBB_SPU, DSP_SP100, SP100_OFF );
	sp100set( GP_VBB_SPU, SP_OFF, 0.0, SP_100V, SP_100MA );
						

	/////////////////////////////////////////////////////////////////////////	
	//									 _________D7_CTAP
	//									| ________D6_VCP
	//									|| _______D5_RD		
	//									|||	______D4_CP2
	//									||||  ____D3_FG		
	//									|||| | ___D2_OUTC	
	//									|||| || __D1_SPD			
	//					 				|||| ||| _D0_OUTB				
	//					 				|||| ||||
	dssforcems	( DSS_ALL_ACTIVE_SITES, "xxxx xx-x" );

	mbits.set(	//PWM_DCHAN_o,	//leave on for adc.cpp
				//FG_DCHAN_o,	//leave on for adc.cpp
				VBB1_SPU_o,
				VBB1_QMS_o);
	lwait(2 MSEC);

	pll_test_time = ltime(0);

	return( msSiteStat( MS_ALL ) ); // Return w/status
	
} // END_ETS_PRGFLOW_FUNC
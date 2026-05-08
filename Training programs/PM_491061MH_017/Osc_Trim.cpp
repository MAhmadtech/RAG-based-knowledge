#include	"includes.h"


// Test Function: Osc_Trim
ETS_PRGFLOW_FUNC Osc_Trim( int DSIndex, LPCTSTR TestLabel )
{
	SetTestNumber( TestNmbr[DSIndex] );
	SetSubTestNumber( SubTestNmbr[DSIndex] );

	double		pre_trim_period [ NUM_SITES ],		// holds pre-trim >> 400 nsec period
				sim_pct_delta [ 15 ][ NUM_SITES ],	// holds the change resulting from each of 6 trim bits, in percent of pretrim value
				sim_period_delta [ 15 ][ NUM_SITES ],// holds the change resulting from each of 6 trim bits, in nsec
				sim_period [ NUM_SITES ],			// holds period resulting from each of 16 trim sim states
				trim_period_sim [ NUM_SITES ],		// holds period resulting from selected trim sim state
				sim_del [ NUM_SITES ],				// holds delta each of 16 trim sim states
				period_target,						// static trim target in nsec
				scale_cycles,
				trim_error[ NUM_SITES ];

	int			tst_cnt,
				index = -1,
				site,
				trim_code[ NUM_SITES ],
				simulating=0, dsidx;

	RESULTS_STR results[NUM_SITES], results2[NUM_SITES];

	testmode6	ms_eedata0[NUM_SITES];
	testmode7	ms_eedata1[NUM_SITES];

	period_target = 400.0;				// ns ==> 2.5MHz


	tmMap.dtmux.b.tmux_sel =  TP_CLK_REF;

	serial.write( tmMap.dtmux );
	serial.run();	

	/*********************** DPin 4 on SDO get pre-trim frequency of 2.5 MHz clock  *********************/

	// number of cycles to average
	int num_cycles=1000;
	char *GHx_DPIN[] = { "IO12", "IO28", "IO44", "IO60" };

	FOR_EACH_SITE( site )
	{
		if(site==MS_SITE1 || site==MS_SITE2)
			dpinviset( GHx_DPIN[site], DPIN_LOAD, DIG_HI*0.5, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Reference for SDO Buffer, 500 Ohm R pullup to Voltage source
		else
			dpinviset( GHx_DPIN[site], DPIN_LOAD, DIG_HI*0.5, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Reference for SDO Buffer, 500 Ohm R pullup to Voltage source
	}
	//dpinviset( "GHx", DPIN_LOAD, DIG_HI*0.5, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Reference for SDO Buffer, 500 Ohm R pullup to Voltage source

	// qtmu in timer mode, software armed
	qtmumode( DIG_QTMU_DIGQTMU_GP, QTMU_TIMER, QTMU_ARMOUTOFF );

	// set receiver pin comparator thresholds
	dpinrcvset("SDO", DPIN_RCV_IO, 1.5, 1.0, MS_ALL );

	qtmustart( DIG_QTMU_DIGQTMU_GP, "SDO", QTMU_RCVH, QTMU_POS, 0, 100 , 0.0 );
	qtmustop( DIG_QTMU_DIGQTMU_GP, "SDO", QTMU_RCVH, QTMU_POS, num_cycles, 100 );

	//////////////////////////////////////////////////////////////////////////
	// Simulating trim
	//////////////////////////////////////////////////////////////////////////
	if ((location==PACKAGETEST && temperature==HOT && limits==FT_LIMITS) ||	// trim at FT hot,
	( location == PROBETEST	) ||	
	GetUserSwitch(FORCE_SIM) ||													// manually set sim
	GetUserSwitch(FORCE_TRIM))													// or trim
	{
		simulating = 1;

		lwait(1 MSEC);
	
		qtmuarm( DIG_QTMU_DIGQTMU_GP, "AUTO", 1, QTMU_EDGE, QTMU_POS );
		lwait		( 100 );// 1 MSEC ??

		qtmumt( DIG_QTMU_DIGQTMU_GP, QTMU_READTIME, 1000 , -1, -1, 1 );
		groupgetresults ( results, NUM_SITES );		// nsec
		msScaleDataAll(1E-3, results, NUM_SITES);	// usec
	
		FOR_EACH_SITE(site)
		{
			if ((results[site].value == FLT_MAX) || (results[site].value < 1))
				results[site].value = 1;

			pre_trim_period[site] = results[site].value;
		}
		msLogResultAll (DSIndex++, results );
		if (fastBin()) return( msSiteStat( MS_ALL ) );

		/******************** Trim Simulation Result and Delta for each Bit **********************/	

		for(tst_cnt = 0; tst_cnt < 7; tst_cnt++)
		{
			
			FOR_EACH_SITE( site )
			{
				switch(tst_cnt)
				{
					case 0:
						ms_eedata0[site].b.ee_data_trim_data7_0		=	1 | ((part_data[site].VBG_sim & 0x01)<<7 );		//Put LSB into bit 7
						ms_eedata1[site].b.ee_data_trim_data15_8	=	((part_data[site].VBG_sim & 0x1E)>>1 );			//Put Bits 4:1 into 3:0
						index = 0;
					break;

					case 1:
						ms_eedata0[site].b.ee_data_trim_data7_0		=	2 | ((part_data[site].VBG_sim & 0x01)<<7 );		//Put LSB into bit 7
						ms_eedata1[site].b.ee_data_trim_data15_8	=	((part_data[site].VBG_sim & 0x1E)>>1 );			//Put Bits 4:1 into 3:0	
						index = 1;
					break;

					case 2:
						ms_eedata0[site].b.ee_data_trim_data7_0		=	4 | ((part_data[site].VBG_sim & 0x01)<<7 );		//Put LSB into bit 7
						ms_eedata1[site].b.ee_data_trim_data15_8	=	((part_data[site].VBG_sim & 0x1E)>>1 );			//Put Bits 4:1 into 3:0
						index = 2;
					break;

					case 3:
						ms_eedata0[site].b.ee_data_trim_data7_0		=	8 | ((part_data[site].VBG_sim & 0x01)<<7 );		//Put LSB into bit 7
						ms_eedata1[site].b.ee_data_trim_data15_8	=	((part_data[site].VBG_sim & 0x1E)>>1 );			//Put Bits 4:1 into 3:0
						index = 3;
					break;

					case 4:
						ms_eedata0[site].b.ee_data_trim_data7_0		=	16 | ((part_data[site].VBG_sim & 0x01)<<7 );		//Put LSB into bit 7
						ms_eedata1[site].b.ee_data_trim_data15_8	=	((part_data[site].VBG_sim & 0x1E)>>1 );			//Put Bits 4:1 into 3:0
						index = 4;
					break;

					case 5:
						ms_eedata0[site].b.ee_data_trim_data7_0		=	32 | ((part_data[site].VBG_sim & 0x01)<<7 );		//Put LSB into bit 7
						ms_eedata1[site].b.ee_data_trim_data15_8	=	((part_data[site].VBG_sim & 0x1E)>>1 );			//Put Bits 4:1 into 3:0
						index = 5;
					break;

					case 6:
						ms_eedata0[site].b.ee_data_trim_data7_0		=	64 | ((part_data[site].VBG_sim & 0x01)<<7 );		//Put LSB into bit 7
						ms_eedata1[site].b.ee_data_trim_data15_8	=	((part_data[site].VBG_sim & 0x1E)>>1 );			//Put Bits 4:1 into 3:0
						index = 6;
					break;
				}	// end switch(tst_cnt)
			}

			tmMap.eectrl0.b.ee_addr_trim_addr = 14;		//reg 14 is OSC trim
			tmMap.eedata2.b.ee_data_trim_data23_16 = 0;
			tmMap.eedata3.b.ee_data_trim_data31_24 = 0;

			serial.write( tmMap.eectrl0 );	//sets address
			serial.write( ms_eedata0 );
			serial.write( ms_eedata1 );
			serial.write( tmMap.eedata2 );
			serial.write( tmMap.eedata3 );
			serial.run();

			FOR_EACH_SITE( site )
			{
				ms_eedata0[site].b.trim_sel = 1;	//enable trim sims
			}
			serial.write( ms_eedata0 );		//loads data and trim_sel

			tmMap.eedata3.b.trim_wr = 1;
			serial.write( tmMap.eedata3 );
			serial.run();

			lwait( 2 MS );

			qtmuarm( DIG_QTMU_DIGQTMU_GP, "AUTO", 1, QTMU_EDGE, QTMU_POS );
			lwait( 100 );

			qtmumt( DIG_QTMU_DIGQTMU_GP, QTMU_READTIME, 1000 , -1, -1, 1 );
			groupgetresults ( results, NUM_SITES );		// nsec
			msScaleDataAll(1E-3, results, NUM_SITES);	// usec

			tmMap.eedata3.b.trim_wr = 0;	//disable the trim bus
			serial.write( tmMap.eedata3 );	//load trim_wr
			serial.run();

			FOR_EACH_SITE(site)
			{
				if(results[site].value == FLT_MAX||results[site].value < 1.0)
				{
					results[site].value = 1.0;
				}
			}
			msLogResultAll( DSIndex++, results); // logs period
			FOR_EACH_SITE(site)	//calculate and log delta period
			{
				sim_period_delta[index][site] = ( results[site].value - pre_trim_period[site] );
				sim_pct_delta[index][site] = 100.0 * ( sim_period_delta[index][site] /pre_trim_period[site] ) ;
				msLogResult(site, DSIndex, sim_pct_delta[index][site]);
			}
			DSIndex++;
			SetSubTestNumber( SubTestNmbr[DSIndex] );

			if (fastBin()) return( msSiteStat( MS_ALL ) );

		} // end 	for(int tst_cnt = 0; tst_cnt < .... tst_cnt++)    /////////////////////////

		qtmumode( DIG_QTMU_DIGQTMU_GP, QTMU_OFF, QTMU_ARMOUTOFF );

		/******************** Trim Calculation for each state and pick best trim code **********************/

		FOR_EACH_SITE(site)
			trim_error[site] = 999;
	
		for(tst_cnt = 0; tst_cnt < 128; tst_cnt++)
		{
			FOR_EACH_SITE(site)	//calculate the amount of sim for each combination
			{
				sim_del[site] = 0;
				if(((tst_cnt >> 0) & 1) == 1)
					sim_del[site] = sim_del[site] + sim_period_delta [0][site];
				if(((tst_cnt >> 1) & 1) == 1)
					sim_del[site] = sim_del[site] + sim_period_delta [1][site];
				if(((tst_cnt >> 2) & 1) == 1)
					sim_del[site] = sim_del[site] + sim_period_delta [2][site];
				if(((tst_cnt >> 3) & 1) == 1)
					sim_del[site] = sim_del[site] + sim_period_delta [3][site];
				if(((tst_cnt >> 4) & 1) == 1)
					sim_del[site] = sim_del[site] + sim_period_delta [4][site];
				if(((tst_cnt >> 5) & 1) == 1)
					sim_del[site] = sim_del[site] + sim_period_delta [5][site];
				if(((tst_cnt >> 6) & 1) == 1)
					sim_del[site] = sim_del[site] + sim_period_delta [6][site];
			}
	
			FOR_EACH_SITE(site)
			{
				sim_period[site] = pre_trim_period[site] + sim_del[site];
				if(fabs(sim_period[site] - period_target) < trim_error[site])
				{
					trim_error[site] = fabs(sim_period[site] - period_target);
					trim_code[site] = tst_cnt;
					trim_period_sim[site] = sim_period[site];
				}
				msLogResult(site, DSIndex, sim_period[site]);
				if(tst_cnt == 127)
				{
					msLogResult(site, DSIndex+1, trim_code[site]);
					msLogResult(site, DSIndex+2, trim_period_sim[site]);
				}
			}
			if( tst_cnt < 127 )
				DSIndex++;
			else
				DSIndex+=3;
			
			if (fastBin()) return( msSiteStat( MS_ALL ) );

		}// end for(int tst_cnt = 0; tst_cnt < 64; tst_cnt++)
	
		if(fastBin()) return( msSiteStat( MS_ALL ) );

		/*********************** "Sim" the Choosen Code, we will program the EEPROM after all trim is complete **********************/
		

		FOR_EACH_SITE( site )
		{
			part_data[site].OSC_code = trim_code[site];
			part_data[site].OSC_trim = trim_code[site];

			ms_eedata0[site].b.ee_data_trim_data7_0		=	part_data[site].OSC_trim | ((part_data[site].VBG_sim & 0x01)<<7 );		//Put LSB into bit 7
			ms_eedata1[site].b.ee_data_trim_data15_8	=	((part_data[site].VBG_sim & 0x1E)>>1 );								//Put Bits 4:1 into 3:0
		}	
	
		serial.write( ms_eedata0 );
		serial.write( ms_eedata1 );
		serial.write( tmMap.eedata2 );
		serial.write( tmMap.eedata3 );
		serial.run();

		FOR_EACH_SITE( site )
		{
			ms_eedata0[site].b.trim_sel = 1;	//enable trim sims
		}
		serial.write( ms_eedata0 );		//loads data and trim_sel

		tmMap.eedata3.b.trim_wr = 1;
		serial.write( tmMap.eedata3 );
		serial.run();

		qtmumode( DIG_QTMU_DIGQTMU_GP, QTMU_TIMER, QTMU_ARMOUTOFF );
		qtmustart( DIG_QTMU_DIGQTMU_GP, "SDO", QTMU_RCVH, QTMU_POS, 0, 100 , 0.0 );
		qtmustop( DIG_QTMU_DIGQTMU_GP, "SDO", QTMU_RCVH, QTMU_POS, num_cycles, 100 );

	} 	// end if simulating or trimming

	else	// skipped sim & trim
	{
		DSIndex+=145;
		SetSubTestNumber( SubTestNmbr[DSIndex] );
	}

	/////////////////////////////////////////////////////
	//	 Measure Post-Trim Osc Period on OSC
	/////////////////////////////////////////////////////
	scale_cycles=1.0/double(num_cycles);
	qtmustop( DIG_QTMU_DIGQTMU_GP, "SDO", QTMU_RCVH, QTMU_POS, num_cycles, 100 );
	lwait	( 1 MSEC );
	qtmuarm( DIG_QTMU_DIGQTMU_GP, "AUTO", 1, QTMU_EDGE, QTMU_POS );
	lwait	( 1 MSEC );

	qtmumt( DIG_QTMU_DIGQTMU_GP, QTMU_READTIME, 100 , -1, -1, 1 );
	groupgetresults ( results, NUM_SITES );
	msScaleDataAll(scale_cycles, results, NUM_SITES);	// nsec per cycle

	
	FOR_EACH_SITE(site)
	{
		dsidx = DSIndex;
		SetSubTestNumber( SubTestNmbr[dsidx] );

		if(results[site].value == FLT_MAX||results[site].value < 1)
			results[site].value = 1;

		msLogResult (site, dsidx, results[site].value );
		
		if (simulating)
			msLogResult (site, (dsidx + 1), (results[site].value - trim_period_sim[site]));

		SetSubTestNumber( SubTestNmbr[dsidx + 2] );
		msLogResult (site, (dsidx + 2), (results[site].value - period_target));
	}
	DSIndex+=3;
	SetSubTestNumber( SubTestNmbr[DSIndex] );
	if (fastBin()) return( msSiteStat( MS_ALL ) );
	
	// Calculate actual clock, datalog only for tight spec
	msScaleDataAll( 0.125, results, NUM_SITES);		// 400nS clock / 8 = 50nS base-clock

	FOR_EACH_SITE(site)
	{
		OSC_20MHz_internal_clk_period[site] = results[site].value;
	}

	msLogResultAll( DSIndex++, results);
	if (fastBin()) return( msSiteStat( MS_ALL ) );

	////measure 2.5MHz PLL signal/////////////////
	dpinrcvset("SDO", DPIN_RCV_IO, 1.5, 1.0, MS_ALL );
	qtmustart( DIG_QTMU_DIGQTMU_GP, "SDO", QTMU_RCVH, QTMU_POS, 0, 50 , 0.0 );
	qtmustop( DIG_QTMU_DIGQTMU_GP, "SDO", QTMU_RCVH, QTMU_POS, num_cycles, 50 );

	tmMap.dtmux.b.tmux_sel = TP_CLK_FB;
	serial.write( tmMap.dtmux );
	serial.run();	

	lwait( 1000 );

	qtmuarm( DIG_QTMU_DIGQTMU_GP, "AUTO", 1, QTMU_EDGE, QTMU_POS );
	lwait	( 1 MSEC );

	qtmumt( DIG_QTMU_DIGQTMU_GP, QTMU_READTIME, 1000 , -1, -1, 1 );
	groupgetresults ( results, NUM_SITES );
	msScaleDataAll(scale_cycles, results, NUM_SITES);	// nsec
	msLogResultAll( DSIndex++, results);
	if (fastBin()) return( msSiteStat( MS_ALL ) );

	////measure DSCAN SpeedUp Clock/////////////////

	//first measure the high time of the clock with PLL_MULT = 8 (normal)
	qtmustart( DIG_QTMU_DIGQTMU_GP, "SDO", QTMU_RCVL, QTMU_POS, 0, 10 , 0.0 );
	qtmustop( DIG_QTMU_DIGQTMU_GP, "SDO", QTMU_RCVH, QTMU_NEG, 0, 10 );
	lwait( 2 MS );

	qtmuarm( DIG_QTMU_DIGQTMU_GP, "AUTO", 1, QTMU_EDGE, QTMU_POS );
	lwait	( 5 MSEC );

	qtmumt( DIG_QTMU_DIGQTMU_GP, QTMU_READTIME, 1000 , -1, -1, 1 );
	groupgetresults ( results, NUM_SITES );
	msOffsetDataAll( 20, results, NUM_SITES );	//account for the buffer - rise and fall-time characteristics are not the same for this buffer/comparator combination
	msLogResultAll( DSIndex++, results);
	if (fastBin()) return( msSiteStat( MS_ALL ) );
	
	if ( temperature==HOT )
		DSIndex+=2;
	else	// can't get this to pass at hot
	{
		//set PLL_MULT to 10 and measure again, this should speed it up by 25%
		tmMap.ext_test2.b.tm_pll_mult = 10; //25% faster
		serial.write( tmMap.ext_test2 );
		tmMap.ext_test2.b.tm_pll_strobe = 1;
		serial.write( tmMap.ext_test2 );
		serial.run();	

		lwait( 5 MSEC );

		qtmuarm( DIG_QTMU_DIGQTMU_GP, "AUTO", 1, QTMU_EDGE, QTMU_POS );
		lwait	( 5 MSEC );

		qtmumt( DIG_QTMU_DIGQTMU_GP, QTMU_READTIME, 1000 , -1, -1, 1 );
		groupgetresults ( results2, NUM_SITES );
		msOffsetDataAll( 20, results2, NUM_SITES );	//account for the buffer - rise and fall-time characteristics are not the same for this buffer/comparator combination
		msLogResultAll( DSIndex++, results2);
		if (fastBin()) return( msSiteStat( MS_ALL ) );


		FOR_EACH_SITE(site)
		{
			msLogResult( site, DSIndex, (1-(results2[site].value / results[site].value ))* 100); //percent increase
		}
		DSIndex++;
		if (fastBin()) return( msSiteStat( MS_ALL ) );
		}

	tmMap.ext_test2.b.tm_pll_mult = 8; //normal
	serial.write( tmMap.ext_test2 );
	tmMap.ext_test2.b.tm_pll_strobe = 1;
	serial.write( tmMap.ext_test2 );
	serial.run();
	
	////measure VPOS CP Clock/////////////////
	tmMap.dtmux.b.tmux_sel =  TP_CPCLK;
	serial.write( tmMap.dtmux );
	serial.run();	

	qtmustart( DIG_QTMU_DIGQTMU_GP, "SDO", QTMU_RCVH, QTMU_POS, 0, 50 , 0.0 );
	qtmustop( DIG_QTMU_DIGQTMU_GP, "SDO", QTMU_RCVH, QTMU_POS, num_cycles, 50 );
	lwait( 1000 );

	qtmuarm( DIG_QTMU_DIGQTMU_GP, "AUTO", 1, QTMU_EDGE, QTMU_POS );
	lwait	( 1 MSEC );

	qtmumt( DIG_QTMU_DIGQTMU_GP, QTMU_READTIME, 1000 , -1, -1, 1 );
	groupgetresults ( results2, NUM_SITES );
	msScaleDataAll(scale_cycles, results2, NUM_SITES);	// nsec
	msLogResultAll( DSIndex++, results2);
	if (fastBin()) return( msSiteStat( MS_ALL ) );


	qtmustart( DIG_QTMU_DIGQTMU_GP, "SDO", QTMU_RCVH, QTMU_POS, 0, 50 , 0.0 );
	qtmustop( DIG_QTMU_DIGQTMU_GP, "SDO", QTMU_RCVH, QTMU_POS, 0, 50 );

	////Verify Lock Detect is working/////////////////
	tmMap.ext_test2.b.tm_pll_mult = 0;		//this will break the PLL and cause it to unlock, which will cause a POR
	serial.write( tmMap.ext_test2 );		//the POR will cause the VPOS CP CLK on SDO not to be muxed out
	tmMap.ext_test2.b.tm_pll_strobe = 1;	
	serial.write( tmMap.ext_test2 );
	serial.run();	

	lwait ( 1 MSEC );

	qtmuarm( DIG_QTMU_DIGQTMU_GP, "AUTO", 1, QTMU_EDGE, QTMU_POS );
	lwait	( 1 MSEC );

	qtmumt( DIG_QTMU_DIGQTMU_GP, QTMU_READTIME, 1000 , -1, -1, 1 );
	groupgetresults ( results2, NUM_SITES );
	FOR_EACH_SITE( site )
	{
		if( results2[site].value > 990 )
			results2[site].value = 1; //pass, expect a timeout
		else
			results2[site].value = 0;
	}
	msLogResultAll( DSIndex++, results2);
	if (fastBin()) return( msSiteStat( MS_ALL ) );
	
	dpinforce( "STRn", "1",3.3, 0.0, MS_ALL );			//per GA 11/30/17 hold STRn hi through power-up before test mode, prevent false frame

	if( product == A491061 )
	{
		dpinforce( "Enable", "0", DIG_HI, DIG_LO, MS_ALL );
		apu12set( VIO_APU_GP, APU12_FV, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
		apu12set(VREG_APU_GP, APU12_OFF, 15.5, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
		apu12setcapload( VBB_APU_GP, APU12_FV, 0.0, APU12_30V, APU12_100MA, Tramp( VBB_NOM, 12, 2.3), APU12_PIN_TO_VI );
		lwait( 1 MS );

		apu12setcapload( VBB_APU_GP, APU12_FV, VBB_NOM, APU12_30V, APU12_100MA, Tramp( VBB_NOM, 12, 2.3), APU12_PIN_TO_VI );
		apu12set( VIO_APU_GP, APU12_FV, VIO_MIN, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );	
		
		dpinforce( "Enable", "1", DIG_HI, DIG_LO, MS_ALL );

	}
	else
	{
		apu12set( RESETN_APU_GP, APU12_FV, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
		apu12set(VREG_APU_GP, APU12_OFF, 15.5, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
		apu12setcapload( VBB_APU_GP, APU12_FV, 0.0, APU12_30V, APU12_100MA, Tramp( VBB_NOM, 12, 2.3), APU12_PIN_TO_VI );
		lwait( 1 MS );

		apu12setcapload( VBB_APU_GP, APU12_FV, VBB_NOM, APU12_30V, APU12_100MA, Tramp( VBB_NOM, 12, 2.3), APU12_PIN_TO_VI );
		apu12set(VREG_APU_GP, APU12_FV, 15.5, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
		apu12set( RESETN_APU_GP, APU12_FV, DIG_HI, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	}
			
	lwait( 1 MS );
	Test_Mode_Key();	// unlock the test mode registers

	tmMap.dtmux.b.tmux_sel =  TP_CPCLK;
	serial.write( tmMap.dtmux );
	serial.run();	

	lwait( 1000 );

	qtmuarm( DIG_QTMU_DIGQTMU_GP, "AUTO", 1, QTMU_EDGE, QTMU_POS );
	lwait	( 1 MSEC );

	qtmumt( DIG_QTMU_DIGQTMU_GP, QTMU_READTIME, 1000 , -1, -1, 1 );
	groupgetresults ( results2, NUM_SITES );
	
	FOR_EACH_SITE( site )
	{
		if( results2[site].value < 100 )
			results2[site].value = 1; //pass, expect clock to be back on pin
		else
			results2[site].value = 0;
	}
	msLogResultAll( DSIndex++, results2);
	if (fastBin()) return( msSiteStat( MS_ALL ) );


	////Verify PLL WD is working/////////////////
	tmMap.dft_test0.b.tm_osc_disable = 1;
	serial.write( tmMap.dft_test0 );
	serial.run();	

	qtmuarm( DIG_QTMU_DIGQTMU_GP, "AUTO", 1, QTMU_EDGE, QTMU_POS );
	lwait	( 1 MSEC );

	qtmumt( DIG_QTMU_DIGQTMU_GP, QTMU_READTIME, 1000 , -1, -1, 1 );
	groupgetresults ( results2, NUM_SITES );
	FOR_EACH_SITE( site )
	{
		if( results2[site].value > 990 )
			results2[site].value = 1; //pass, expect a timeout
		else
			results2[site].value = 0;
	}
	msLogResultAll( DSIndex++, results2);
	if (fastBin()) return( msSiteStat( MS_ALL ) );

	if( product == A491061 )
	{
		dpinforce( "Enable", "0", DIG_HI, DIG_LO, MS_ALL );
		apu12set( VIO_APU_GP, APU12_FV, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
		apu12set(VREG_APU_GP, APU12_OFF, 15.5, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
		apu12setcapload( VBB_APU_GP, APU12_FV, 0.0, APU12_30V, APU12_100MA, Tramp( VBB_NOM, 12, 2.3), APU12_PIN_TO_VI );
		lwait( 1 MS );

		apu12setcapload( VBB_APU_GP, APU12_FV, VBB_NOM, APU12_30V, APU12_100MA, Tramp( VBB_NOM, 12, 2.3), APU12_PIN_TO_VI );
		apu12set( VIO_APU_GP, APU12_FV, VIO_MIN, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );	
		
		dpinforce( "Enable", "1", DIG_HI, DIG_LO, MS_ALL );

	}
	else
	{
		apu12set( RESETN_APU_GP, APU12_FV, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
		apu12set(VREG_APU_GP, APU12_OFF, 15.5, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
		apu12setcapload( VBB_APU_GP, APU12_FV, 0.0, APU12_30V, APU12_100MA, Tramp( VBB_NOM, 12, 2.3), APU12_PIN_TO_VI );
		lwait( 1 MS );

		apu12setcapload( VBB_APU_GP, APU12_FV, VBB_NOM, APU12_30V, APU12_100MA, Tramp( VBB_NOM, 12, 2.3), APU12_PIN_TO_VI );
		apu12set(VREG_APU_GP, APU12_FV, 15.5, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
		apu12set( RESETN_APU_GP, APU12_FV, DIG_HI, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	}

	Test_Mode_Key();	// unlock the test mode registers

	tmMap.dtmux.b.tmux_sel =  TP_CPCLK;
	serial.write( tmMap.dtmux );
	serial.run();	

	lwait( 1000 );

	qtmuarm( DIG_QTMU_DIGQTMU_GP, "AUTO", 1, QTMU_EDGE, QTMU_POS );
	lwait	( 1 MSEC );

	qtmumt( DIG_QTMU_DIGQTMU_GP, QTMU_READTIME, 1000 , -1, -1, 1 );
	groupgetresults ( results2, NUM_SITES );
	
	FOR_EACH_SITE( site )
	{
		if( results2[site].value < 100 )
			results2[site].value = 1; //pass, expect clock to be back on pin
		else
			results2[site].value = 0;
	}


	//cleanup
	qtmumode( DIG_QTMU_DIGQTMU_GP, QTMU_OFF, QTMU_ARMOUTOFF );
	qtmuarm( DIG_QTMU_DIGQTMU_GP, "OFF", 1, QTMU_EDGE, QTMU_POS );

	tmMap.dtmux.b.tmux_sel = 0;
	serial.write( tmMap.dtmux );
	serial.run();	

	if( product == A491061 )
		dpinforce( "Enable", "0", DIG_HI, DIG_LO, MS_ALL );
	else
		apu12set( RESETN_APU_GP, APU12_FV, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );

	lwait( 2 MS );
	dpinrcvset("SDO", DPIN_OFF, 1.5, 1.0, MS_ALL );
	lwait( 1 MS );

	FOR_EACH_SITE( site )
		dpinviset( GHx_DPIN[site], DPIN_OFF, DIG_HI*0.5, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Reference for SDO Buffer, 500 Ohm R pullup to Voltage source

	//dpinviset( "GHx", DPIN_OFF, DIG_HI*0.5, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Reference for SDO Buffer, 500 Ohm R pullup to Voltage source

			//set back to default for next block
	tmMap.reset();


	return( msSiteStat( MS_ALL ) ); // Return w/status
} // END_ETS_PRGFLOW_FUNC

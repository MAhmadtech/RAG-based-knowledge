#include	"includes.h"

static namesetEntry_t	names106[] = 
{
	{ NAME_APU12,	VBB_APU_GP,		"VBB"		},
	{ NAME_APU12,	VREG_APU_GP,	"VREG"		},
	{ NAME_QMS,		SDO_QMS_GP,		"TMux Out"	}		// (incomplete)
};

static namesetEntry_t	names107[] =
{
	{ NAME_APU12,	RESETN_APU_GP,	"RESETn"	},
	{ NAME_APU12,	VBB_APU_GP,		"VBB"		},
	{ NAME_APU12,	VREG_APU_GP,	"VREG"		},
	{ NAME_APU12,	RESETN_APU_GP,	"RESETn"	},
	{ NAME_APU12,	ENABLE_APU_GP,	"ENABLE"	},
	{ NAME_APU12,	POK_APU_GP,		"POK"		},
	{ NAME_QMS,		SDO_QMS_GP,		"TMux Out"	}
};

// Test Function: bg_Trim
ETS_PRGFLOW_FUNC bg_Trim( int DSIndex, LPCTSTR TestLabel )
{
	SetTestNumber( TestNmbr[DSIndex] );
	SetSubTestNumber( SubTestNmbr[DSIndex] );

	double		pre_trim_bg [ NUM_SITES ],			// holds pre-trim band gap voltage from testmode
				post_trim_bg [ NUM_SITES ],			// holds prost-trim band gap voltage from testmode
				sim_bg_delta [ 5 ][ NUM_SITES ],	// holds the change resulting from each of 3 trim bits
				sim_bg,								// holds simulated BG for calc in for_each_site loop
				trim_bg_sim [ NUM_SITES ],			// selected simulated BG 
				calc_del [ NUM_SITES ],				// holds dela each of 16 calculated trim states
				bg_target,
				trim_error[ NUM_SITES ],
				vbb,
				vreg = 14.5;

	int			site,
				tst_cnt,
				trim_code[ NUM_SITES ],
				i, 
				max_count, dsidx;

	bool	show_sdo = FALSE;

	RESULTS_STR results[NUM_SITES];

	testmode6	ms_eedata0[NUM_SITES];
	testmode7	ms_eedata1[NUM_SITES];


	vbb=VBB_NOM;

	cbitclose( C48_SDODISC_OR_QMS_GP, C34_QMSDISC_OR_SDO_GP );
	cbitopen( C16_SDOTODPIN_OR_BUFFER_GP ); //remove Digital Buffer)
	
	qmsset( SDO_QMS_GP, QMS_2V, QMS_100KHZ );
	apu12setcapload( VBB_APU_GP, APU12_FV, VBB_NOM, APU12_30V, APU12_100MA, Tramp( VBB_NOM, 100, 2.3), APU12_PIN_TO_VI );
	apu12set(VREG_APU_GP, APU12_FV, vreg, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );
	dpinforce( "SPI_BUS", "1ZZ-", DIG_HI, DIG_LO );
	if( product == A491061 )
		//apu12set( VIO_APU_GP, APU12_FV, VIO_MIN, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
		apu12setcapload( VIO_APU_GP, APU12_FV, VIO_MIN, APU12_10V, APU12_100MA, Tramp( 2.5, 100, 0.1), APU12_PIN_TO_VI );

	lwait( 10 MSEC );

	custMap.reset();
	tmMap.reset();											// power-up: clear/initialize the shadow-registers

	//////////////////////////////////////
	// Power-up the DUT
	if( product == A491061 )
	{
		namesetl( names106, _countof(names106) );
		dpinforce( "Enable", "1", DIG_HI, DIG_LO, MS_ALL );
	}
	else
	{
		namesetl( names107, _countof(names107) );
		apu12set( RESETN_APU_GP, APU12_FV, DIG_HI, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	}
	lwait( 5 MS );

	show_sdo = FALSE;

	tmMap.ext_test1.b.tm_en_atb = true;
	serial.write( tmMap.ext_test1 );
	tmMap.ext_test0.b.tm_bg = 1;
	serial.write( tmMap.ext_test0 );
	serial.run();

	if ( temperature==HOT )
		bg_target=1.203;
	else
		bg_target=1.205;	// room trim

	if ((location==PACKAGETEST	&& temperature==HOT && limits==FT_LIMITS) ||	// trim in FT hot,
	( location == PROBETEST	) ||												// at probe for SCAN testing,
	 GetUserSwitch(FORCE_SIM) ||												// manually set sim
	 GetUserSwitch(FORCE_TRIM))													// or trim
	{

		lwait( 2 MS );
		qmsmv( SDO_QMS_GP, QMS_HIPREC, 105, 6 );		 //measure the pre trim bandgap
		groupgetresults ( results, NUM_SITES );

		msLogResultAll (DSIndex++, results );
		if(fastBin()) return( msSiteStat( MS_ALL ) );
		
		FOR_EACH_SITE(site)
		{
			pre_trim_bg[site] = results[site].value;
		}
				
		/***************** measure 5 trim bits.  Use test mode for trim **************/
		/***************** mux out Band Gap to SDO for all measurements **************/

		
		tmMap.eectrl0.b.ee_addr_trim_addr = 14;		//reg 14 is BG trim
		tmMap.eedata3.b.trim_wr = 0;
		tmMap.eedata0.b.trim_sel = 0;
	
		/******************** Trim Simulation Result and Delta for each Bit **********************/
		for( tst_cnt = 2 /*0*/; tst_cnt < 5; tst_cnt++)	//only 3 bits implemented
		{	
			FOR_EACH_SITE( site )
			{
				switch(tst_cnt)
				{
					case 0:
						ms_eedata0[site].b.ee_data_trim_data7_0		=	1<<7;	//Put LSB into bit 7
						ms_eedata1[site].b.ee_data_trim_data15_8	=	0;		//Put Bits 4:1 into 3:0
					break;

					case 1:
						ms_eedata0[site].b.ee_data_trim_data7_0		=	0;		//Put LSB into bit 7
						ms_eedata1[site].b.ee_data_trim_data15_8	=	1;		//Put Bits 4:1 into 3:0	
					break;

					case 2:
						ms_eedata0[site].b.ee_data_trim_data7_0		=	0;		//Put LSB into bit 7
						ms_eedata1[site].b.ee_data_trim_data15_8	=	2;		//Put Bits 4:1 into 3:0
					break;

					case 3:
						ms_eedata0[site].b.ee_data_trim_data7_0		=	0;		//Put LSB into bit 7
						ms_eedata1[site].b.ee_data_trim_data15_8	=	4;		//Put Bits 4:1 into 3:0
					break;

					case 4:
						ms_eedata0[site].b.ee_data_trim_data7_0		=	0;		//Put LSB into bit 7
						ms_eedata1[site].b.ee_data_trim_data15_8	=	8;		//Put Bits 4:1 into 3:0
					break;

				}	// end switch(tst_cnt)

			}

			tmMap.eedata2.b.ee_data_trim_data23_16 = 0;
			tmMap.eedata3.b.ee_data_trim_data31_24 = 0;

			serial.write( tmMap.eectrl0 );	//sets address
			serial.write( ms_eedata0 );		//loads data
			serial.write( ms_eedata1 );		//loads data
			serial.write( tmMap.eedata2 );
			serial.write( tmMap.eedata3 );
		
			FOR_EACH_SITE( site )
			{
				ms_eedata0[site].b.trim_sel = 1;	//enable trim sims
			}
			serial.write( ms_eedata0 );		//loads data and trim_sel

			tmMap.eedata3.b.trim_wr = 1;	//enable the trim bus
			serial.write( tmMap.eedata3 );	//load trim_wr
			serial.run();

			lwait(2 MS);
			qmsmv( SDO_QMS_GP, QMS_HIPREC, 4000 /*210*/, 5.5 );
			groupgetresults ( results, NUM_SITES );

			tmMap.eedata3.b.trim_wr = 0;	//disable the trim bus
			serial.write( tmMap.eedata3 );	//load trim_wr
			serial.run();

			FOR_EACH_SITE(site)			
			{
				if(results[site].value > 2||results[site].value < 0)
					results[site].value = 0;
				sim_bg = results[site].value;
				sim_bg_delta[tst_cnt][ site ] = sim_bg - pre_trim_bg[site];
				msLogResult(site, DSIndex, 1000*(sim_bg - pre_trim_bg[site]));
				msLogResult(site, DSIndex+1, sim_bg);
			}
			DSIndex+=2;
			SetSubTestNumber( SubTestNmbr[DSIndex] );

		} // end for tst_cnt 5 bits
		DSIndex+=4;	//for two bits not implemented
		if(fastBin()) return( msSiteStat( MS_ALL ) );


		/******************** Trim Calculation for each state and pick best trim code **********************/
		FOR_EACH_SITE(site)
			trim_error[site] = 99;
	
		for(tst_cnt = 0; tst_cnt < 32; tst_cnt++)
		{
			FOR_EACH_SITE(site)	//calculate the amount of sim for each combination
			{
				if( tst_cnt == 0 || tst_cnt == 4 || tst_cnt == 8 || tst_cnt == 12 || tst_cnt == 16 || tst_cnt == 20 || tst_cnt == 24 || tst_cnt == 28 )
				{
					calc_del[site] = 0;
					if(((tst_cnt >> 0) & 1) == 1)
						calc_del[site] = calc_del[site] + sim_bg_delta [0][site];
					if(((tst_cnt >> 1) & 1) == 1)
						calc_del[site] = calc_del[site] + sim_bg_delta [1][site];
					if(((tst_cnt >> 2) & 1) == 1)
						calc_del[site] = calc_del[site] + sim_bg_delta [2][site];
					if(((tst_cnt >> 3) & 1) == 1)
						calc_del[site] = calc_del[site] + sim_bg_delta [3][site];
					if(((tst_cnt >> 4) & 1) == 1)
						calc_del[site] = calc_del[site] + sim_bg_delta [4][site];

					sim_bg = pre_trim_bg[site] + calc_del[site];
					if(fabs(sim_bg - bg_target) < trim_error[site])
					{
						trim_error[site] = fabs(sim_bg - bg_target);
						trim_code[site] = tst_cnt;
						trim_bg_sim[site] = sim_bg;
					}
					msLogResult(site, DSIndex, sim_bg);
				}

				if(tst_cnt ==31)
				{
					msLogResult(site, DSIndex+1, trim_code[site]);
					msLogResult(site, DSIndex+2, trim_bg_sim[site]);
				}
				if(fastBin()) return( msSiteStat( MS_ALL ) );
			}


			DSIndex++;

			if(tst_cnt == 31)
				DSIndex+=2;	// for trim_code, trim_BG

			SetSubTestNumber( SubTestNmbr[DSIndex] );
		}// end for(int tst_cnt = 0; tst_cnt < 8; tst_cnt++) 

		/*********************** "Sim" the Choosen Code, we will programm the EEPROM after all trim is complete **********************/
		if(fastBin()) return( msSiteStat( MS_ALL ) );


		FOR_EACH_SITE( site )
		{
			part_data[site].VBG_code = trim_code[site];	
			part_data[site].VBG_trim = trim_code[site] /*^ 0xC*/;	// no need to invert the lower two bits - already done inside the device
			part_data[site].VBG_sim = trim_code[site];

			ms_eedata0[site].b.ee_data_trim_data7_0		=	((part_data[site].VBG_sim & 0x01)<<7 );		//Put LSB into bit 7
			ms_eedata1[site].b.ee_data_trim_data15_8	=	((part_data[site].VBG_sim & 0x1E)>>1 );		//Put Bits 4:1 into 3:0
		}	
	
		serial.write( ms_eedata0 );
		serial.write( ms_eedata1 );
		serial.write( tmMap.eedata2 );
		serial.write( tmMap.eedata3 );
		
		FOR_EACH_SITE( site )
		{
			ms_eedata0[site].b.trim_sel = 1;	//enable trim sims
		}
		serial.write( ms_eedata0 );		//loads data and trim_sel

		tmMap.eedata3.b.trim_wr = 1;	//enable the trim bus
		serial.write( tmMap.eedata3 );	//load trim_wr
		serial.run();
		
	}
	else
	{
		DSIndex+=45;
		SetSubTestNumber(SubTestNmbr[DSIndex]);
	}

	/*********************** Use testmode to measure BandGap on SDO  *********************/
	lwait(2 MS );
	qmsmv( SDO_QMS_GP, QMS_HIPREC, 210, 6.0 );
	groupgetresults ( results, NUM_SITES );

	FOR_EACH_SITE(site)
	{
		dsidx = DSIndex;
		SetSubTestNumber(SubTestNmbr[dsidx]);

		if(results[site].value > 2||results[site].value < 0)
		{
			results[site].value = -9;
		}
		msLogResult (site, dsidx, results[site].value );
		post_trim_bg[site] = results[site].value;
		if ((location==PACKAGETEST	&& temperature==HOT && limits==FT_LIMITS) ||	// trim in FT hot,
		( location == PROBETEST	) ||												// at probe for SCAN testing,
		 GetUserSwitch(FORCE_SIM) ||												// manually set sim
		 GetUserSwitch(FORCE_TRIM))													// or trim
			msLogResult (site, dsidx + 1, (results[site].value - trim_bg_sim[site])*1E3 );

		SetSubTestNumber(SubTestNmbr[dsidx + 2]);
		msLogResult (site, dsidx + 2, (results[site].value - bg_target)*1E3 );
	}
	DSIndex+=3;
	SetSubTestNumber(SubTestNmbr[DSIndex]);
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	///////////////// verify that Bandgap has enough Margin, if it resets its BAD
	tmMap.ext_test0.b.tm_refok = 1;
	serial.write( tmMap.ext_test0 );
	serial.run();

	lwait(2 MS );
	qmsmv( SDO_QMS_GP, QMS_HIPREC, 210, 6.0 );
	groupgetresults ( results, NUM_SITES );

	FOR_EACH_SITE(site)
	{
		if(results[site].value > 2||results[site].value < 0.5)
			results[site].value = 0;
		else
			results[site].value = 1;
		msLogResult (site, DSIndex, results[site].value );
	}
	DSIndex++;
	if(fastBin()) return( msSiteStat( MS_ALL ) );
	
	tmMap.ext_test0.b.tm_refok = 0;
	tmMap.ext_test0.b.tm_bg = 0;
	serial.write( tmMap.ext_test0 );
	serial.run();

	/////////////////////////////////////////////////////////////////
	// Measure the internal Supply Voltages
	/////////////////////////////////////////////////////////////////
	if( product == A491061 )
	{
		for( i=0; i<2; i++ )
		{
			if( i==0 )
			{
				tmMap.ext_test0.b.tm_vposd_atb = 0;
				tmMap.ext_test0.b.tm_vposa_atb = 1;
			}
			else
			{
				tmMap.ext_test0.b.tm_vposa_atb = 0;
				tmMap.ext_test0.b.tm_vposd_atb = 1;
			}
			
			serial.write( tmMap.ext_test0 );
			serial.run();

			//apu12set( VIO_APU_GP, APU12_FV, 3.3, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
			apu12setcapload( VIO_APU_GP, APU12_FV, 3.3, APU12_10V, APU12_100MA, Tramp( 2.5, 100, 0.1), APU12_PIN_TO_VI );
		
			lwait(temperature == HOT ? 10 MS : 3 MS );

			qmsmv( SDO_QMS_GP, QMS_HIPREC, 350, 6.0 );
			groupgetresults ( results, NUM_SITES );
			msScaleDataAll( 2, results, NUM_SITES );
			msLogResultAll (DSIndex++, results );
			if(fastBin()) return( msSiteStat( MS_ALL ) );

			apu12set( VIO_APU_GP, APU12_FV, 5.5, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );

			lwait(3 MS );

			qmsmv( SDO_QMS_GP, QMS_HIPREC, 350, 6.0 );
			groupgetresults ( results, NUM_SITES );
			msScaleDataAll( 2, results, NUM_SITES );
			msLogResultAll (DSIndex++, results );
			if(fastBin()) return( msSiteStat( MS_ALL ) );

			tmMap.ext_test0.b.tm_vposa_atb = 0;
			tmMap.ext_test0.b.tm_vposd_atb = 0;
			serial.write( tmMap.ext_test0 );
			serial.run();
				
			//apu12set( VIO_APU_GP, APU12_FV, 3.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
			apu12setcapload( VIO_APU_GP, APU12_FV, 3.0, APU12_10V, APU12_100MA, Tramp( 2.5, 100, 0.1), APU12_PIN_TO_VI );

			lwait( 10 MSEC );
		}
		DSIndex+=5; 
		SetSubTestNumber(SubTestNmbr[DSIndex]);

	}
	else //49107
	{
		DSIndex+=4; 
		SetSubTestNumber(SubTestNmbr[DSIndex]);

		for( i=0; i<2; i++ )
		{
			if( i==0 )
			{
				tmMap.ext_test0.b.tm_vposd_atb = 0;
				tmMap.ext_test0.b.tm_vposa_atb = 1;
			}
			else
			{
				tmMap.ext_test0.b.tm_vposa_atb = 0;
				tmMap.ext_test0.b.tm_vposd_atb = 1;
			}
				
			serial.write( tmMap.ext_test0 );
			serial.run();
			lwait(3 MS );

			qmsmv( SDO_QMS_GP, QMS_HIPREC, 350, 6.0 );
			groupgetresults ( results, NUM_SITES );
			msScaleDataAll( 2/*4*/, results, NUM_SITES );		// MATCHING THE '106 MULTIPLIER [SBK]
			msLogResultAll (DSIndex++, results );
			if(fastBin()) return( msSiteStat( MS_ALL ) );
		}

		tmMap.ext_test0.b.tm_vposd_atb = 0;
		tmMap.ext_test1.b.tm_en_atb = false;
		tmMap.dtmux.b.tmux_sel = TP_STR_N;
		serial.write( tmMap.ext_test0 );
		serial.write( tmMap.ext_test1 );
		serial.write( tmMap.dtmux );

		qmsset( SDO_QMS_GP, QMS_10V, QMS_100KHZ );

		for( i=0; i<3; i++ )
		{
			if( i==0)
			{
				apu12set( VBB_APU_GP , APU12_FV, 4.5, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
				custMap.config6.b7.VLR = 0;
				serial.write( custMap.config6 );
				serial.run();
			}
			else if( i==1 )
			{
				apu12set( VBB_APU_GP , APU12_FV, 5.5, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
				lwait( 1 MS );
				custMap.config6.b7.VLR = 1;
				serial.write( custMap.config6 );
				serial.run();
			}
			else
			{
				apu12set( VBB_APU_GP, APU12_FV, 4.5, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
				lwait( 1 MS );
			}

			lwait(3 MS );

			qmsmv( SDO_QMS_GP, QMS_HIPREC, 350, 6.0 );
			groupgetresults ( results, NUM_SITES );
			msLogResultAll (DSIndex++, results );
			if(fastBin()) return( msSiteStat( MS_ALL ) );

			if( i==2)
			{
				FOR_EACH_SITE( site )
				{
					msLogResult( site, DSIndex, 1000*(4.5 - results[site].value) );
				}
				DSIndex++;
			}
			if(fastBin()) return( msSiteStat( MS_ALL ) );
		}

		tmMap.dtmux.b.tmux_sel = 0;
		serial.write( tmMap.dtmux );
		custMap.config6.b7.VLR = 0;
		serial.write( custMap.config6 );
	}

	tmMap.eedata3.b.trim_wr = 0;	//disable the trim bus
	serial.write( tmMap.eedata3 );	//load trim_wr

	tmMap.ext_test1.b.tm_en_atb = 0;
	serial.write( tmMap.ext_test1 );
	serial.run();

	/////////////////////////////////////
	// Return to default conditions

	apu12set( VBB_APU_GP , APU12_FV, VBB_NOM, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

	if( product == A491061 )
		dpinforce( "Enable", "Z", DIG_HI, DIG_LO, MS_ALL );
	else
	{
		apu12set( RESETN_APU_GP, APU12_FV, DIG_HI, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
		apu12set( POK_APU_GP, APU12_FV, DIG_LO, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	}
	
	lwait( 10 MS );

	cbitopen( C48_SDODISC_OR_QMS_GP, C34_QMSDISC_OR_SDO_GP );
	cbitclose( C16_SDOTODPIN_OR_BUFFER_GP ); //remove Digital Buffer)

	custMap.config6.b6.VLM = 0;
	tmMap.reset();
		
	qmsset( SDO_QMS_GP, QMS_OFF, QMS_100KHZ );

	return( msSiteStat( MS_ALL ) ); // Return w/status
} // END_ETS_PRGFLOW_FUNC


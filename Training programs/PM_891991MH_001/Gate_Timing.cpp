#include	"includes.h"

// Test Function: Gate_Timing
ETS_PRGFLOW_FUNC Gate_Timing( int DSIndex, LPCTSTR TestLabel )
{

	int _DSIndex = DSIndex;
	char* testName = ConvertTestLabeltoChar(TestLabel);

	SetTestNumber( TestNmbr[DSIndex] );
	SetSubTestNumber( SubTestNmbr[DSIndex] );

	if (0)        //GetUserSwitch(GP5) )
	{
		lwait(1000 MS);
	}

	if( stop_on_break )
		lwait(1 );

	if( location == PROBETEST  && probe_pass == POSTBAKE )
		return( msSiteStat( MS_ALL ) );

	if( location == PACKAGETEST && temperature == ROOM && limits == FT_LIMITS && !force_trim_pass )
		return		( msSiteStat( MS_ALL ) );

	CPP_TT_LOGGING_v2(1, 1, _DSIndex,testName); //start TestTime Logging

	RESULTS_STR results[NUM_SITES],
				qual_time[NUM_SITES];
	DPIN_FAILSTR FailData[25];

	double	vbb			= 12.0,
			vreg		= 12.0,	//this helps charge the boot pins...
			gate_hi,
			gate_lo,
			prop_mtch_min[NUM_SITES],
			prop_mtch_max[NUM_SITES], 
			avg_time[NUM_SITES],
			t_on[NUM_SITES][6],
			t_off[NUM_SITES][6],
			//peak_current_on[NUM_SITES],
			//peak_current_off[NUM_SITES],
			scale_toff[NUM_SITES][2]	=	{	{	1.309,	0.984	},		//bench correlation data
												{	1.480,	1.098	},
												{	1.853,	1.366	},
												{	1.801,	1.314	}	},
			scale_ton[NUM_SITES][2]		=	{	{	0.845,	0.872	},
												{	0.869,	0.897	},
												{	1.020,	1.011	},
												{	0.999,	0.977	}	},
			prop_delay_input_RCVH,
			prop_delay_input_RCVL;

	char	start_DCgp[30],
			stop_DCgp[30],
			Dpat1[50],
			psq[10];

	int tst_cnt,
		site,
		phase,
		//dt_code,
		qtmu_polarity1,
		qtmu_polarity2, i, num_fails,
		//stop,
		QMS_list[] = { 2, 3, 6, 7 };

	double	prp_dly[NUM_SITES][16];// prop delay data 

	double	Lgc_hi_thres,
			Lgc_lo_thres;

	///////////////////////////////////////////
	//	                         H H H
	//	                         A B C  R
	//	                       E |L|L|L S
	//                         N |A|B|C T
	dpinforce("ParallelPins", "0 000000 0", DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL );	// Sleep 
	
	sp100setcapload( SPU3_UP4_VBB_S1_GP, SP_FV, 0.0, SP_100V, SP_100MA, 2 );
	lwait( 2 MS );

	cbitclose( C6_APU_to_RESET_or_CS1O_and_APU_to_EN_or_CS2O );
	cbitclose(	C11_2p2UF_to_BLEEDER_or_VREG,
				C41_GHX_to_HCM_or_DPIN,
				C46_GLX_to_HCM_or_DPIN,
				C5_APU_to_HA_LA_or_GHA_GLA,
				C52_APU_to_HB_LB_or_GHB_GLB,
				C53_APU_to_HC_LC_or_GHC_GLC,
				31);
	lwait(3 MS);

	apu12set(APU15_VREG_CP1_GP, APU12_FV, vreg, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	sp100set( SPU3_UP4_VBB_S1_GP, SP_FV, vbb, SP_100V, SP_100MA );
	lwait( 5 MS );

	///////////////////////////////////////////
	//	                         H H H
	//	                         A B C  R
	//	                       E |L|L|L S
	//                         N |A|B|C T
	dpinforce("ParallelPins", "1 000000 1", DIG_HI, DIG_LO, MS_ALL );	// Wake

	lwait(3 MS);//need wait time

	qtmumode( QTMU_GP, QTMU_TIMER, QTMU_ARMOUTOFF );

	////////////////////////////////////////  Overcurrent Qual Time Starts Here ////////////////////////////////
	gate_hi = 0.80*vreg/2;
	gate_lo = 0.20*vreg/2;
	prop_delay_input_RCVH = 2.0;
	prop_delay_input_RCVL = 0.8;

	cbitclose(	C0_APU_to_DIAG_or_CS1P,
				C4_APU_to_SDO_or_CS3P,
				C18_CS1M_CS2M_to_NC_or_DGS,
				C19_CS3M_to_NC_or_DGS,
				C35_APU_to_SAL_or_CS2P);

	lwait(3 MS);

	FOR_EACH_SITE( site )
	{
		payload[site] = VRG_11V /*| VIO_setting*/;				
	}
	serial_write( CONFIG_6, payload, CUSTOMER_WRITE );

	FOR_EACH_SITE( site )
	{
		payload[site] = OCQ_CONFIG0;			
	}
	serial_write( CONFIG_0, payload, CUSTOMER_WRITE );

	FOR_EACH_SITE( site )
	{
		payload[site] = TOC0_CONFIG1 | TOC1_CONFIG1 | TOC2_CONFIG1 | TOC3_CONFIG1 /*| 0x040*/;			
	}
	serial_write( CONFIG_1, payload, CUSTOMER_WRITE ); 

	apu12set( APU_CSxP_GP, APU12_FV, 0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );

	dpinrcvset( DP13_GHX , DPIN_RCV_IO, gate_hi, gate_lo, MS_ALL );
	dpinrcvset( DP14_GLX_SBL , DPIN_RCV_IO, gate_hi, gate_lo, MS_ALL );

	FOR_EACH_SITE( site )
	{
		payload[site] = 0x080;	
	}
	serial_write( CONFIG_5, payload, CUSTOMER_WRITE );

	mask_all_faults();

	for(tst_cnt = 0; tst_cnt<6; tst_cnt++)
	{
		lwait(2 MS );

		Read_Serial( DIAG_0 );
		Read_Serial( DIAG_1 );
		Read_Serial( DIAG_2 );
		Read_Serial( STATUS );

		switch(tst_cnt)
		{
			case 0:		// GHA blank
				cbitclose(	C14_K15_to_NC_GHB_or_GHA_GHC,
							C16_K17_to_NC_GLB_or_GLA_GLC );
				lwait(3 MS);
				sprintf ( start_DCgp, DP13_GHX );
				sprintf ( stop_DCgp, DP13_GHX );
				apu12set( APU9_DIAG_CS1P_GP, APU12_FV, 1.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );	// default threshold should be 45mV on CSP
				break;
			case 1:		// GLA blank
				sprintf ( start_DCgp, DP14_GLX_SBL );
				sprintf ( stop_DCgp, DP14_GLX_SBL );
				apu12set( APU9_DIAG_CS1P_GP, APU12_FV, 1.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );	// default threshold should be 45mV on CSP
				break;
			case 2:		// GHB blank
				cbitopen(	C14_K15_to_NC_GHB_or_GHA_GHC,
							C16_K17_to_NC_GLB_or_GLA_GLC );
				cbitclose(	C15_NC_GHB_or_GHA_GHC_to_DPIN,
							C17_NC_GLB_or_GLA_GLC_to_DPIN );
				lwait(3 MS );//lwait(1 MS );
				apu12set( APU16_SAL_CS2P_GP, APU12_FV, 1.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );	// default threshold should be 45mV on CSP
				sprintf ( start_DCgp, DP13_GHX );
				sprintf ( stop_DCgp, DP13_GHX );
				break;
			case 3:		// GLB blank
				apu12set( APU16_SAL_CS2P_GP, APU12_FV, 1.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );	// default threshold should be 45mV on CSP
				sprintf ( start_DCgp, DP14_GLX_SBL );
				sprintf ( stop_DCgp, DP14_GLX_SBL );
				break;
			case 4:		// GHC blank
				cbitclose(	C14_K15_to_NC_GHB_or_GHA_GHC,
							C16_K17_to_NC_GLB_or_GLA_GLC );
				lwait(3 MS );//lwait(1 MS );
				apu12set( APU21_SDO_CS3P_GP, APU12_FV, 1.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );	// default threshold should be 45mV on CSP
				sprintf ( start_DCgp, DP13_GHX );
				sprintf ( stop_DCgp, DP13_GHX );
				break;
			case 5:		// GLC blank
				apu12set( APU21_SDO_CS3P_GP, APU12_FV, 1.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );	// default threshold should be 45mV on CSP
				sprintf ( start_DCgp, DP14_GLX_SBL );
				sprintf ( stop_DCgp, DP14_GLX_SBL );
				break;
		}// end of switch(tst_cnt)

		qtmustart	( QTMU_GP, start_DCgp, QTMU_RCVH, QTMU_POS, 0, 100, 0.0 );
		qtmustop	( QTMU_GP, stop_DCgp, QTMU_RCVL, QTMU_NEG, 0, 100, 0.0 );
		qtmuarm( QTMU_GP, "AUTO", 1, QTMU_EDGE, QTMU_POS );
		lwait(4 MS );

		switch(tst_cnt)
		{
			case 0:		// GHA blank

				///////////////////////////////////////////
				//	                         H H H
				//	                         A B C  R
				//	                       E |L|L|L S
				//                         N |A|B|C T
				dpinforce("ParallelPins", "1 100000 1", DIG_HI, DIG_LO, MS_ALL );
				apu12set( APU9_DIAG_CS1P_GP, APU12_FV, 0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );	
				break;
			case 1:		// GLA blank
				///////////////////////////////////////////
				//	                         H H H
				//	                         A B C  R
				//	                       E |L|L|L S
				//                         N |A|B|C T
				dpinforce("ParallelPins", "1 010000 1", DIG_HI, DIG_LO, MS_ALL );
				apu12set( APU9_DIAG_CS1P_GP, APU12_FV, 0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );	
				break;
			case 2:		// GHB blank
				///////////////////////////////////////////
				//	                         H H H
				//	                         A B C  R
				//	                       E |L|L|L S
				//                         N |A|B|C T
				dpinforce("ParallelPins", "1 001000 1", DIG_HI, DIG_LO, MS_ALL );
				apu12set( APU16_SAL_CS2P_GP, APU12_FV, 0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );	// default threshold should be 45mV on CSP
				break;
			case 3:		// GLB blank
				///////////////////////////////////////////
				//	                         H H H
				//	                         A B C  R
				//	                       E |L|L|L S
				//                         N |A|B|C T
				dpinforce("ParallelPins", "1 000100 1", DIG_HI, DIG_LO, MS_ALL );
				apu12set( APU16_SAL_CS2P_GP, APU12_FV, 0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );	// default threshold should be 45mV on CSP
				break;
			case 4:		// GHC blank
				///////////////////////////////////////////
				//	                         H H H
				//	                         A B C  R
				//	                       E |L|L|L S
				//                         N |A|B|C T
				dpinforce("ParallelPins", "1 000010 1", DIG_HI, DIG_LO, MS_ALL );
				apu12set( APU21_SDO_CS3P_GP, APU12_FV, 0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );	// default threshold should be 45mV on CSP
				break;
			case 5:		// GLC blank
				///////////////////////////////////////////
				//	                         H H H
				//	                         A B C  R
				//	                       E |L|L|L S
				//                         N |A|B|C T
				dpinforce("ParallelPins", "1 000001 1", DIG_HI, DIG_LO, MS_ALL );
				apu12set( APU21_SDO_CS3P_GP, APU12_FV, 0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );	// default threshold should be 45mV on CSP
				break;
		}//end of switch(tst_cnt)

		qtmumt( QTMU_GP, QTMU_READTIME, 1000 , -1, -1, 1 );
		groupgetresults( qual_time, NUM_SITES );
		msScaleDataAll( 1E-3, qual_time, NUM_SITES );	// convert to uS

		// Timing_OC_Qual_time_GH<x>
		// Timing_OC_Qual_time_GL<x>
		msLogResultAll( DSIndex++, qual_time, NUM_SITES );
		if(fastBin()) return( msSiteStat( MS_ALL ) );

		// All outputs low before resetting the latch!!!
		///////////////////////////////////////////
		//	                         H H H
		//	                         A B C  R
		//	                       E |L|L|L S
		//                         N |A|B|C T
		dpinforce("ParallelPins", "1 000000 1", DIG_HI, DIG_LO, MS_ALL );
	}//end of for(tst_cnt < 6)

	apu12set( APU_CSxP_GP, APU12_OFF, 0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );	// default threshold should be 45mV on CSP
	lwait(100 );

	///////////////////////////////////////////
	//	                         H H H
	//	                         A B C  R
	//	                       E |L|L|L S
	//                         N |A|B|C T
	dpinforce("ParallelPins", "1 000000 0", DIG_HI, DIG_LO, MS_ALL );
	lwait(100 );

	cbitopen( 	C0_APU_to_DIAG_or_CS1P,
				C4_APU_to_SDO_or_CS3P,
				C18_CS1M_CS2M_to_NC_or_DGS,
				C35_APU_to_SAL_or_CS2P,
				C31_AMP_INPUTS_to_GND_DIV_or_APU,
				C19_CS3M_to_NC_or_DGS,
				C14_K15_to_NC_GHB_or_GHA_GHC,
				C16_K17_to_NC_GLB_or_GLA_GLC,
				C15_NC_GHB_or_GHA_GHC_to_DPIN,
				C17_NC_GLB_or_GLA_GLC_to_DPIN );

	cbitclose(	57 );
	lwait(3 MS );

	////////////////////////////////////////  Prop Delay Starts Here ///////////////////////////////////////////	
	dpinforce("ParallelPins", "1 000000 1", DIG_HI, DIG_LO, MS_ALL );
	lwait(2 MS );

	mask_all_faults();

	Read_Serial( DIAG_0 );
	Read_Serial( DIAG_1 );
	Read_Serial( DIAG_2 );
	Read_Serial( STATUS );

	FOR_EACH_SITE( site )
	{
		payload[site] = BOOT_MANAGE_OFF | DT0;				
	}
	serial_write( CONFIG_0, payload, CUSTOMER_WRITE );

	FOR_EACH_SITE( site )
	{
		payload[site] = VRG_11V /*| VIO_setting*/ | VPT_PHASE_DEFAULT;				
	}
	serial_write( CONFIG_6, payload, CUSTOMER_WRITE );

	mask_all_faults();

	gate_hi = 4.95;//0.95*vreg/2;
	gate_lo = 0.1;//0.15*vreg/2;

	for( int DT=0; DT<2; DT++ )
	{
		if( DT==1 )
		{
			FOR_EACH_SITE( site )
			{
				payload[site] = BOOT_MANAGE_OFF | DT5;				
			}
			serial_write( CONFIG_0, payload, CUSTOMER_WRITE );
		}
	

		for(tst_cnt = 0; tst_cnt <6; tst_cnt++) // Three Drivers, Hi and Lo
		{
			if( cas == A891991_3_JP || cas == A891991_3_EV )
			{
				Lgc_hi_thres = 3.3*0.80;
				Lgc_lo_thres = 3.3*0.20;
			}
			else
			{
				Lgc_hi_thres = 5.0*0.80;
				Lgc_lo_thres = 5.0*0.20;
			}

			switch(tst_cnt)
			{
				case 0:		// AHi to GHA
					cbitclose(	C14_K15_to_NC_GHB_or_GHA_GHC,
								C16_K17_to_NC_GLB_or_GLA_GLC);
					cbitopen(	C15_NC_GHB_or_GHA_GHC_to_DPIN,
								C17_NC_GLB_or_GLA_GLC_to_DPIN);
					lwait(3 MS);

					sprintf ( start_DCgp, DP6_HA );
					sprintf ( stop_DCgp, DP13_GHX );
				break;

				case 1:		// ALo to GLA
					sprintf ( start_DCgp, DP7_LA );
					sprintf ( stop_DCgp, DP14_GLX_SBL );
				break;

				case 2:// BHi to GHB
					cbitclose(	C15_NC_GHB_or_GHA_GHC_to_DPIN,
								C17_NC_GLB_or_GLA_GLC_to_DPIN);
					cbitopen(	C14_K15_to_NC_GHB_or_GHA_GHC,
								C16_K17_to_NC_GLB_or_GLA_GLC);
					lwait(3 MS );

					sprintf ( start_DCgp, DP8_HB );
					sprintf ( stop_DCgp, DP13_GHX );
				break;

				case 3:// BLo to GLB
					sprintf ( start_DCgp, DP9_LB );
					sprintf ( stop_DCgp, DP14_GLX_SBL );
				break;

				case 4:// CHi to GHC
					cbitclose(	C14_K15_to_NC_GHB_or_GHA_GHC,
								C16_K17_to_NC_GLB_or_GLA_GLC);
					lwait(3 MS);

					sprintf ( start_DCgp, DP10_HC );
					sprintf ( stop_DCgp, DP13_GHX );
				break;

				case 5:// CLo to GLC 
					sprintf ( start_DCgp, DP11_LC );
					sprintf ( stop_DCgp, DP14_GLX_SBL );

					qtmu_polarity1=QTMU_POS;
					qtmu_polarity2=QTMU_NEG;
				break;

			}// end switch

			// Rise to Rise 
			dpinrcvset(start_DCgp, DPIN_RCV_IO,Lgc_hi_thres, Lgc_lo_thres, MS_ALL );
			dpinrcvset(stop_DCgp, DPIN_RCV_IO, gate_hi, gate_lo, MS_ALL );

			qtmustart( QTMU_GP, start_DCgp, QTMU_RCVH, QTMU_POS, 0, QTMU_NOFILTER, 0.0 );
			qtmustop( QTMU_GP, stop_DCgp, QTMU_RCVL, QTMU_POS, 0, QTMU_NOFILTER, 0.0 );

			lwait( 1 MS);
			FOR_EACH_SITE( site )
			{
				sprintf( psq, "PSQ%d", site );
				qtmuarm( site, psq, 1, QTMU_EDGE, QTMU_POS );
			}
			lwait( 5 MS );

			switch( tst_cnt )
			{
			case 0:
				mcurun(MCU_NOANALOG, "PHA_Rise" );
				break;
			case 1:
				mcurun(MCU_NOANALOG, "PLA_Rise" );
				break;
			case 2:
				mcurun(MCU_NOANALOG, "PHB_Rise" );
				break;
			case 3:
				mcurun(MCU_NOANALOG, "PLB_Rise" );
				break;
			case 4:
				mcurun(MCU_NOANALOG, "PHC_Rise" );
				break;
			case 5:
				mcurun(MCU_NOANALOG, "PLC_Rise" );
				break;
			}
			
			for( i=1; i<=10; i++ )
			{
				qtmumt( QTMU_GP, QTMU_READTIME, 100, -1, -1, i );
				lwait( 1 MS );
				groupgetresults( results, NUM_SITES );

				FOR_EACH_SITE( site )
				{
					if( i==1 )
						avg_time[site] = results[site].value;
					else
						avg_time[site] += results[site].value;

					if( i==10 )
						avg_time[site] /= 10;						

				}
			}
		
			if( DT == 0 )
			{
				FOR_EACH_SITE(site)
				{
					prp_dly[site][2*tst_cnt] = results[site].value;
				}
			}

			msLogResultAll(DSIndex++, results );
			if(fastBin()) return( msSiteStat( MS_ALL ) );

			// Fall to Fall 

			qtmustart( QTMU_GP, start_DCgp, QTMU_RCVL, QTMU_NEG, 0, QTMU_NOFILTER, 0.0 );
			qtmustop( QTMU_GP, stop_DCgp, QTMU_RCVH, QTMU_NEG, 0, QTMU_NOFILTER, 0.0 );

			lwait( 1 MS);

			FOR_EACH_SITE( site )
			{
				sprintf( psq, "PSQ%d", site );
				qtmuarm( site, psq, 1, QTMU_EDGE, QTMU_POS );
			}
			lwait( 1000 );

			switch( tst_cnt )
			{
			case 0:
				mcurun(MCU_NOANALOG, "PHA_Fall" );
				break;
			case 1:
				mcurun(MCU_NOANALOG, "PLA_Fall" );
				break;
			case 2:
				mcurun(MCU_NOANALOG, "PHB_Fall" );
				break;
			case 3:
				mcurun(MCU_NOANALOG, "PLB_Fall" );
				break;
			case 4:
				mcurun(MCU_NOANALOG, "PHC_Fall" );
				break;
			case 5:
				mcurun(MCU_NOANALOG, "PLC_Fall" );
				break;
			}
			
			for( i=1; i<=10; i++ )
			{
				qtmumt( QTMU_GP, QTMU_READTIME, 100, -1, -1, i );
				lwait( 1 MS );
				groupgetresults( results, NUM_SITES );

				FOR_EACH_SITE( site )
				{
					if( i==1 )
						avg_time[site] = results[site].value;
					else
						avg_time[site] += results[site].value;

					if( i==10 )
						avg_time[site] /= 10;						

				}
			}
			
			if( DT == 0 )
			{
				FOR_EACH_SITE(site)
				{
					prp_dly[site][2*tst_cnt+1] = results[site].value;
				}
			}
			msLogResultAll(DSIndex++, results );
			if(fastBin()) return( msSiteStat( MS_ALL ) );
			
			qtmuarm( 0, "OFF", 1, QTMU_EDGE, QTMU_POS );
			qtmuarm( 1, "OFF", 1, QTMU_EDGE, QTMU_POS );
			qtmuarm( 2, "OFF", 1, QTMU_EDGE, QTMU_POS );
			qtmuarm( 3, "OFF", 1, QTMU_EDGE, QTMU_POS );
			
			qtmustart( QTMU_GP, "OFF", QTMU_RCVL, QTMU_NEG, 0, QTMU_NOFILTER, 0.0 );
			qtmustop( QTMU_GP, "OFF", QTMU_RCVH, QTMU_NEG, 0, QTMU_NOFILTER, 0.0 );

		}// end for(tst_cnt = 0; tst_cnt < 6; tst_cnt++)	
		

		
	}

	FOR_EACH_SITE( site )
	{
		payload[site] = BOOT_MANAGE_OFF | DT0;				
	}
	serial_write( CONFIG_0, payload, CUSTOMER_WRITE );
	////////////////////////////// Prop Match Calc and Datalog  ///////////////////////////////////
		
	for(tst_cnt = 0; tst_cnt < 4; tst_cnt++)	//High Rise, High Fall, Low Rise, Low Fall
	{
		FOR_EACH_SITE(site)
		{
			prop_mtch_min[site] = 200;
			prop_mtch_max[site] = -20;

			for (phase=0; phase<3;phase++)
			{
				if (prop_mtch_min[site] > prp_dly[site][tst_cnt+ 4*phase])
					prop_mtch_min[site] = prp_dly[site][tst_cnt+ 4*phase];
				if (prop_mtch_max[site] < prp_dly[site][tst_cnt+ 4*phase])
					prop_mtch_max[site] = prp_dly[site][tst_cnt+ 4*phase];
			}
			results[site].value = prop_mtch_max[site]-prop_mtch_min[site];
		}
		msLogResultAll(DSIndex++, results );	// Range of A-B-C
		if(fastBin()) return( msSiteStat( MS_ALL ) );
	}	// end Range of A-B-C

	for(tst_cnt = 0; tst_cnt < 3; tst_cnt++)	
	{
		FOR_EACH_SITE(site)
		{
			results[site].value=prp_dly[site][4*tst_cnt]-prp_dly[site][4*tst_cnt+2];	// GH-GL rise
		}
		msLogResultAll(DSIndex++, results );
		if(fastBin()) return( msSiteStat( MS_ALL ) );
		FOR_EACH_SITE(site)
		{
			results[site].value=prp_dly[site][4*tst_cnt+1]-prp_dly[site][4*tst_cnt+3];	// GH-GL fall
		}
		msLogResultAll(DSIndex++, results );
		if(fastBin()) return( msSiteStat( MS_ALL ) );
	}

	for(tst_cnt = 0; tst_cnt < 6; tst_cnt++)	
	{
		FOR_EACH_SITE(site)
		{
			results[site].value=prp_dly[site][2*tst_cnt]-prp_dly[site][2*tst_cnt+1];	// Gx rise - Gx fall
		}
		msLogResultAll(DSIndex++, results );

		if(fastBin()) return( msSiteStat( MS_ALL ) );
	}


	/////////////////////////////////////// Gate Rise Fall Times Starts Here ///////////////////////////////////	
	
	///////////////////////////////////////////
	//	                         H H H
	//	                         A B C  R
	//	                       E |L|L|L S
	//                         N |A|B|C T
	dpinforce("ParallelPins", "0 000000 1", DIG_HI, DIG_LO, MS_ALL );	// Disable outputs to switch caps in

	cbitclose(	C59_GHx_to_CAP,
				C60_GLx_to_CAP );
	lwait(3 MS);

	//	gate_hi = 4;	//0.8*vreg/2;
	//gate_lo = 0.05*vreg/2;
	//gate_lo = 0.1;

	//double start_low = 3.3*0.2, start_high = 3.3*0.8;

	if (temperature == COLD)
		gate_hi = 4.5;	//0.8*vreg/2;
	else gate_hi = 4;

//	if (temperature == COLD)
//		gate_lo = 0.6; //gate_lo = 0.05*vreg/2;
//	else gate_lo = 0.1;

//	if (temperature == COLD)
//		gate_lo = 0.3; //gate_lo = 0.05*vreg/2;   
//	else gate_lo = 0.1;

//Changed cold gate_lo threshold for QFP CAS=20222 only JOMILA 28FEB2026
	if (cas == A891991_5_JP){
		if (temperature == COLD)
			gate_lo = 0.3; //gate_lo = 0.05*vreg/2;   
		else gate_lo = 0.1;
	}else{
		if (temperature == COLD)
			gate_lo = 0.6; //gate_lo = 0.05*vreg/2;
		else gate_lo = 0.1;
	}


	for(tst_cnt = 0; tst_cnt < 6; tst_cnt++)
	{
		switch(tst_cnt)
		{
		case 0:// GHA
				cbitopen(	C15_NC_GHB_or_GHA_GHC_to_DPIN );
				cbitclose(	C14_K15_to_NC_GHB_or_GHA_GHC );
				lwait(3 MS );

			///////////////////////////////////////////
			//	                         H H H
			//	                         A B C  R
			//	                       E |L|L|L S
			//                         N |A|B|C T
			dpinforce("ParallelPins", "1 100000 1", DIG_HI, DIG_LO, MS_ALL );	// Start with ahi
			sprintf ( start_DCgp, DP13_GHX );
			sprintf ( stop_DCgp, DP13_GHX );
							/////////////
							//    H H H
							//    A B C  R
							//  E |L|L|L S
							//  N |A|B|C T
			sprintf (Dpat1,    "1 100000 1" );// Fall
			break;

		case 1:// GHB
				cbitclose(	C15_NC_GHB_or_GHA_GHC_to_DPIN );
				cbitopen(	C14_K15_to_NC_GHB_or_GHA_GHC );
				lwait(3 MS );
			///////////////////////////////////////////
			//	                         H H H
			//	                         A B C  R
			//	                       E |L|L|L S
			//                         N |A|B|C T
			dpinforce("ParallelPins", "1 001000 1", DIG_HI, DIG_LO, MS_ALL );	// Start with bhi
			sprintf ( start_DCgp, DP13_GHX );
			sprintf ( stop_DCgp, DP13_GHX );
							/////////////
							//    H H H
							//    A B C  R
							//  E |L|L|L S
							//  N |A|B|C T
			sprintf (Dpat1,    "1 001000 1" );// Fall
			break;

		case 2:// GHC
				cbitclose(	C14_K15_to_NC_GHB_or_GHA_GHC );
				lwait(3 MS );
			///////////////////////////////////////////
			//	                         H H H
			//	                         A B C  R
			//	                       E |L|L|L S
			//                         N |A|B|C T
			dpinforce("ParallelPins", "1 000010 1", DIG_HI, DIG_LO, MS_ALL );	// Start with chi
			sprintf ( start_DCgp, DP13_GHX );
			sprintf ( stop_DCgp, DP13_GHX );
							/////////////
							//    H H H
							//    A B C  R
							//  E |L|L|L S
							//  N |A|B|C T
			sprintf (Dpat1,    "1 000010 1" );// Fall
			break;

		case 3:// GLA
				cbitopen(	C17_NC_GLB_or_GLA_GLC_to_DPIN);
				cbitclose(	C16_K17_to_NC_GLB_or_GLA_GLC);
				lwait(3 MS );
			///////////////////////////////////////////
			//	                         H H H
			//	                         A B C  R
			//	                       E |L|L|L S
			//                         N |A|B|C T
			dpinforce("ParallelPins", "1 010000 1", DIG_HI, DIG_LO, MS_ALL );	// Start with chi
			sprintf ( start_DCgp, DP14_GLX_SBL );
			sprintf ( stop_DCgp, DP14_GLX_SBL );
							/////////////
							//    H H H
							//    A B C  R
							//  E |L|L|L S
							//  N |A|B|C T
			sprintf (Dpat1,    "1 010000 1" );// Fall
			break;
		case 4:// GLB
				cbitclose(	C17_NC_GLB_or_GLA_GLC_to_DPIN);
				cbitopen(	C16_K17_to_NC_GLB_or_GLA_GLC);
				lwait(3 MS );
			///////////////////////////////////////////
			//	                         H H H
			//	                         A B C  R
			//	                       E |L|L|L S
			//                         N |A|B|C T
			dpinforce("ParallelPins", "1 000100 1", DIG_HI, DIG_LO, MS_ALL );	// Start with chi
			sprintf ( start_DCgp, DP14_GLX_SBL );
			sprintf ( stop_DCgp, DP14_GLX_SBL );
							/////////////
							//    H H H
							//    A B C  R
							//  E |L|L|L S
							//  N |A|B|C T
			sprintf (Dpat1,    "1 000100 1" );// Fall
			break;
		case 5:// GLC
				cbitclose(	C16_K17_to_NC_GLB_or_GLA_GLC);
				lwait(3 MS );
			///////////////////////////////////////////
			//	                         H H H
			//	                         A B C  R
			//	                       E |L|L|L S
			//                         N |A|B|C T
			dpinforce("ParallelPins", "1 000001 1", DIG_HI, DIG_LO, MS_ALL );	// Start with chi
			sprintf ( start_DCgp, DP14_GLX_SBL );
			sprintf ( stop_DCgp, DP14_GLX_SBL );
							/////////////
							//    H H H
							//    A B C  R
							//  E |L|L|L S
							//  N |A|B|C T
			sprintf (Dpat1,    "1 000001 1" );// Fall
			break;
		}// end switch

		
		dpinrcvset(start_DCgp, DPIN_RCV_IO, gate_hi, gate_lo, MS_ALL );
		dpinrcvset(stop_DCgp, DPIN_RCV_IO, gate_hi, gate_lo, MS_ALL );

		dpinlevel( start_DCgp, NULL, 1.0, -1.0, gate_hi, gate_lo, MS_ALL );
		qtmustart( QTMU_GP, start_DCgp, QTMU_RCVH, QTMU_NEG, 0, 3201, 0.0 );
		dpinlevel( stop_DCgp, NULL, 1.0, -1.0, gate_hi, gate_lo, MS_ALL );
		qtmustop( QTMU_GP, stop_DCgp, QTMU_RCVL, QTMU_NEG, 0, QTMU_NOFILTER, 0.0 );
		lwait( 5 MS);

		qtmuarm( QTMU_GP, "AUTO", 1, QTMU_EDGE, QTMU_POS );
		lwait( 100 );

		///////////////////////////////////////////
		//	                         H H H
		//	                         A B C  R
		//	                       E |L|L|L S
		//                         N |A|B|C T
		dpinforce("ParallelPins", "1 000000 1", DIG_HI, DIG_LO, MS_ALL );	// Wake	
		lwait( 1 MS);
		qtmumt( QTMU_GP, QTMU_READTIME, 10, -1, -1, 1 );
		
		groupgetresults( results, NUM_SITES );

		FOR_EACH_SITE( site )	//scale data to match bench data
		{
			if( tst_cnt < 3 )
				results[site].value *= scale_toff[site][0];
			else
				results[site].value *= scale_toff[site][1];

			//fudge factor for EV package
			if( cas == A891991_5_EV || cas == A891991_3_EV )
			{
			
				if(site==0) results[site].value+=20;
				else if(site==1) results[site].value+=0;
				else if(site==2) results[site].value-=40;
				else if(site==3) results[site].value-=25;

			}
		}


		msLogResultAll(DSIndex++, results );
		if(fastBin()) return( msSiteStat( MS_ALL ) );

		FOR_EACH_SITE( site )
		{
			if( results[site].value > 0 )
				t_off[site][tst_cnt] = results[site].value;
			else	
				t_off[site][tst_cnt] = 1;
				
		}

		qtmustart( QTMU_GP, start_DCgp, QTMU_RCVL, QTMU_POS, 0, QTMU_NOFILTER, 0.0 );
		qtmustop( QTMU_GP, stop_DCgp, QTMU_RCVH, QTMU_POS, 0, QTMU_NOFILTER, 0.0 );
		lwait( 1 MS);

		qtmuarm( QTMU_GP, "AUTO", 1, QTMU_EDGE, QTMU_POS );
		lwait( 100 );

		dpinforce("ParallelPins",Dpat1, DIG_HI, DIG_LO, MS_ALL);

		qtmumt( QTMU_GP, QTMU_READTIME, 10, -1, -1, 1 );
		lwait( 1 MS);
		groupgetresults( results, NUM_SITES );


		FOR_EACH_SITE( site )	//scale data to match bench data
		{
			if( tst_cnt < 3 )
				results[site].value *= scale_ton[site][0];
			else
				results[site].value *= scale_ton[site][1];

			if( cas == A891991_5_EV || cas == A891991_3_EV )
			{
			
				//fudge factor for EV package
				if(site==0) results[site].value+=0;
				else if(site==1) results[site].value+=5;
				else if(site==2) results[site].value-=30;
				else if(site==3) results[site].value-=20;

			}
		}

															
		msLogResultAll(DSIndex++, results );
		if(fastBin()) return( msSiteStat( MS_ALL ) );

		FOR_EACH_SITE( site )
		{
			if( results[site].value > 0 )
				t_on[site][tst_cnt] = results[site].value;
			else	
				t_on[site][tst_cnt] = 1;
		}
				
	}// end for(tst_cnt = 0; tst_cnt < 6; tst_cnt++)

	
	/////////////////////////////////////// Gate Dead Times Starts Here ///////////////////////////////////	

	///////////////////////////////////////////
	//	                         H H H
	//	                         A B C  R
	//	                       E |L|L|L S
	//                         N |A|B|C T
 	dpinforce("ParallelPins", "0 000000 1", DIG_HI, DIG_LO, MS_ALL );	// Disable outputs to switch caps in

	FOR_EACH_SITE( site )
	{
		payload[site] = BOOT_MANAGE_OFF | DT5;				
	}
	serial_write( CONFIG_0, payload, CUSTOMER_WRITE );

	cbitopen(	C59_GHx_to_CAP,
				C60_GLx_to_CAP );

	cbitopen(	C59_GHx_to_CAP,
				C60_GLx_to_CAP );
	
	lwait(3 MS);

	gate_hi = 4;
	gate_lo = 1;

	for(tst_cnt = 0; tst_cnt < 6; tst_cnt++)
	{

		apu12setcapload( APU15_VREG_CP1_GP, APU12_FV, 12, APU12_30V, APU12_10MA, 1, APU12_PIN_TO_VI );
		//apu12set(APU15_VREG_CP1_GP, APU12_FV, vreg, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

		switch(tst_cnt)
		{
		case 0:// GHA off to GLA on DT5
				cbitopen(	C15_NC_GHB_or_GHA_GHC_to_DPIN,
							C17_NC_GLB_or_GLA_GLC_to_DPIN);
				cbitclose(	C14_K15_to_NC_GHB_or_GHA_GHC,
							C16_K17_to_NC_GLB_or_GLA_GLC);
				lwait(3 MS );

			///////////////////////////////////////////
			//	                         H H H
			//	                         A B C  R
			//	                       E |L|L|L S
			//                         N |A|B|C T
			dpinforce("ParallelPins", "1 100000 1", DIG_HI, DIG_LO, MS_ALL );	// Start with HAhi
			sprintf ( start_DCgp, DP13_GHX );
			sprintf ( stop_DCgp, DP14_GLX_SBL );
			sprintf (Dpat1,    "DT_GHAoff_GLAon" );// Fall
			break;

		case 1:// GLA off to GHA on DT5
			///////////////////////////////////////////
			//	                         H H H
			//	                         A B C  R
			//	                       E |L|L|L S
			//                         N |A|B|C T
			dpinforce("ParallelPins", "1 010000 1", DIG_HI, DIG_LO, MS_ALL );	// Start with LAhi
			sprintf ( start_DCgp, DP14_GLX_SBL );
			sprintf ( stop_DCgp, DP13_GHX );
			sprintf (Dpat1,    "DT_GLAoff_GHAon" );// Fall
			break;

		case 2:// GHB off to GLB on DT5
				cbitclose(	C15_NC_GHB_or_GHA_GHC_to_DPIN,
							C17_NC_GLB_or_GLA_GLC_to_DPIN);
				cbitopen(	C14_K15_to_NC_GHB_or_GHA_GHC,
							C16_K17_to_NC_GLB_or_GLA_GLC);
				lwait(3 MS );
			///////////////////////////////////////////
			//	                         H H H
			//	                         A B C  R
			//	                       E |L|L|L S
			//                         N |A|B|C T
			dpinforce("ParallelPins", "1 001000 1", DIG_HI, DIG_LO, MS_ALL );	// Start with HBi
			sprintf ( start_DCgp, DP13_GHX );
			sprintf ( stop_DCgp, DP14_GLX_SBL );
			sprintf (Dpat1,    "DT_GHBoff_GLBon" );// Fall
			break;

		case 3:// GLB off to GHB on DT5
			///////////////////////////////////////////
			//	                         H H H
			//	                         A B C  R
			//	                       E |L|L|L S
			//                         N |A|B|C T
			dpinforce("ParallelPins", "1 000100 1", DIG_HI, DIG_LO, MS_ALL );	// Start with LBhi
			sprintf ( start_DCgp, DP14_GLX_SBL );
			sprintf ( stop_DCgp, DP13_GHX );
			sprintf (Dpat1,    "DT_GLBoff_GHBon" );// Fall
			break;
		case 4:// GHC off to GLC on DT5
				cbitclose(	C14_K15_to_NC_GHB_or_GHA_GHC,
							C16_K17_to_NC_GLB_or_GLA_GLC);
				lwait(3 MS );
			///////////////////////////////////////////
			//	                         H H H
			//	                         A B C  R
			//	                       E |L|L|L S
			//                         N |A|B|C T
			dpinforce("ParallelPins", "1 000010 1", DIG_HI, DIG_LO, MS_ALL );	// Start with HChi
			sprintf ( start_DCgp, DP13_GHX );
			sprintf ( stop_DCgp, DP14_GLX_SBL );
			sprintf (Dpat1,    "DT_GHCoff_GLCon" );// Fall
			break;
		case 5:// GLC off to GHC on DT5
			///////////////////////////////////////////
			//	                         H H H
			//	                         A B C  R
			//	                       E |L|L|L S
			//                         N |A|B|C T
			dpinforce("ParallelPins", "1 000001 1", DIG_HI, DIG_LO, MS_ALL );	// Start with LChi
			sprintf ( start_DCgp, DP14_GLX_SBL );
			sprintf ( stop_DCgp, DP13_GHX );
			sprintf (Dpat1,    "DT_GLCoff_GHCon" );// Fall
			break;
		}// end switch(tst_cnt) ends here

		dpinrcvset(start_DCgp, DPIN_RCV_IO, gate_hi, gate_lo, MS_ALL );
		dpinrcvset(stop_DCgp, DPIN_RCV_IO, gate_hi, gate_lo, MS_ALL );

		qtmustart( QTMU_GP, start_DCgp, QTMU_RCVL, QTMU_NEG, 0, 300, 0.0 );
		qtmustop( QTMU_GP, stop_DCgp, QTMU_RCVH, QTMU_POS, 0, 300, 0.0 );
		lwait( 5 MS);

		qtmuarm( QTMU_GP, "AUTO", 1, QTMU_EDGE, QTMU_POS );
		lwait( 100 );
		
		mcurun(MCU_NOANALOG, Dpat1);
		lwait( 1 MS);
		qtmumt( QTMU_GP, QTMU_READTIME, 100 );
		
		groupgetresults( results, NUM_SITES );

		msScaleDataAll( 0.001 , results, NUM_SITES); //nS to uS	
		msLogResultAll(DSIndex++, results );
		if(fastBin()) return( msSiteStat( MS_ALL ) );

	}//for(tst_cnt = 6) ends here

	///////////////////////////////////////////
	//	                         H H H
	//	                         A B C  R
	//	                       E |L|L|L S
	//                         N |A|B|C T
	dpinforce("ParallelPins", "0 000000 0", DIG_HI, DIG_LO, MS_ALL ); 

	/*apu12set(APU15_VREG_CP1_GP, APU12_FV, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	lwait(3 MS );
	apu12set(APU15_VREG_CP1_GP, APU12_OFF, vreg, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );*/

	cbitopen( 	C59_GHx_to_CAP,
				C60_GLx_to_CAP );
	lwait(3 MS);

	cbitopen(	C15_NC_GHB_or_GHA_GHC_to_DPIN,
				C17_NC_GLB_or_GLA_GLC_to_DPIN);
	cbitclose(	C14_K15_to_NC_GHB_or_GHA_GHC,
				C16_K17_to_NC_GLB_or_GLA_GLC);
	lwait(3 MS ); 

	/////////////////////////////////
	// Reset to Gate On
	/////////////////////////////////
	
	//for( i=0; i<2; i++ )
	//{
	//	apu12set(APU15_VREG_CP1_GP, APU12_FV, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	//	lwait(3 MS );
	//	apu12set(APU15_VREG_CP1_GP, APU12_OFF, vreg, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

	//	if( i==1 )
	//	{
	//		cbitclose( C40_DIAG_to_APU_QMS_or_DPIN );	//dpin to DIAG
	//		lwait(7 MS );
	//		dpinviset( DP0_DIAG, DPIN_LOAD, DIG_HI, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//500 Ohm pullup
	//	}


	//	///////////////////////////////////////////
	//	//	                         H H H
	//	//	                         A B C  R
	//	//	                       E |L|L|L S
	//	//                         N |A|B|C T
	//	dpinforce("ParallelPins", "1 010000 0", DIG_HI, DIG_LO, MS_ALL ); //Sleep

	//	dpinrcvset(DP12_RST, DPIN_RCV_IO, Lgc_hi_thres, Lgc_lo_thres, MS_ALL );
	//	if( i==0 )
	//		dpinrcvset(DP14_GLX_SBL, DPIN_RCV_IO, gate_hi, gate_lo, MS_ALL );
	//	else
	//		dpinrcvset(DP0_DIAG, DPIN_RCV_IO, RCV_HI, RCV_LO, MS_ALL );

	//	qtmustart( QTMU_GP, DP12_RST, QTMU_RCVH, QTMU_POS, 0, QTMU_NOFILTER, 0.0 );
	//	if( i== 0 )
	//		qtmustop( QTMU_GP, DP14_GLX_SBL, QTMU_RCVH, QTMU_POS, 0, QTMU_NOFILTER, 0.0 );
	//	else
	//		qtmustop( QTMU_GP, DP0_DIAG, QTMU_RCVL, QTMU_POS, 0, QTMU_NOFILTER, 0.0 );

	//	lwait( 1 MS);

	//	qtmuarm( QTMU_GP, "AUTO", 1, QTMU_EDGE, QTMU_POS );
	//	lwait( 100 );
	//	///////////////////////////////////////////
	//	//	                         H H H
	//	//	                         A B C  R
	//	//	                       E |L|L|L S
	//	//                         N |A|B|C T
	//	//dpinforce("ParallelPins", "1 010000 1", DIG_HI, DIG_LO, MS_ALL );	// LA=EN=RST=1
	//	dpinforce("ParallelPins", "1 000001 1", DIG_HI, DIG_LO, MS_ALL );	// LA=EN=RST=1

	//	qtmumt( QTMU_GP, QTMU_READTIME, 50000, -1, -1, 1 );
	//	groupgetresults( results, NUM_SITES );
	//	msScaleDataAll( 1E-6, results, NUM_SITES );	//scale from nS to mS
	//
	//	if( i==1 )
	//	{
	//		msScaleDataAll( (22.0/2.2)*(200.0/420.0), results, NUM_SITES );	 //scale the ATE 2.2uF cap to the spec 22uF cap

	//		dpinviset( DP0_DIAG, DPIN_OFF, 3.3, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//500 Ohm pullup
	//		lwait(3 MS );
	//		cbitopen( C40_DIAG_to_APU_QMS_or_DPIN );	//dpin to DIAG
	//		lwait(3 MS );
	//		dpinrcvset(DP0_DIAG, DPIN_OFF, RCV_HI, 0.9, MS_ALL );
	//	}

	//	msLogResultAll(DSIndex++, results );
	//	if(fastBin()) return( msSiteStat( MS_ALL ) );

	//	if ( i== 0 && temperature == HOT )	//can't measure the RESET to DIAG time at HOT due to TW being set on powerup, so estimate it.
	//	{
	//		msScaleDataAll( (22/2.2)*(200.0/420.0)*0.33, results, NUM_SITES );	 //scale the ATE 2.2uF cap to the spec 22uF cap
	//		msLogResultAll(DSIndex++, results );
	//		if(fastBin()) return( msSiteStat( MS_ALL ) );
	//		i=3;
	//	}

	//	///////////////////////////////////////////
	//	//	                         H H H
	//	//	                         A B C  R
	//	//	                       E |L|L|L S
	//	//                         N |A|B|C T
	//	dpinforce("ParallelPins", "0 000000 0", DIG_HI, DIG_LO, MS_ALL ); //Sleep

	//}

	apu12set(APU15_VREG_CP1_GP, APU12_FV, 0.5, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	lwait(3 MS );
	apu12set(APU15_VREG_CP1_GP, APU12_OFF, vreg, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

	cbitclose(	C38_MPUHL_QMS_to_MTX, //QMS to MTX
				C20_QMS_MUX,
				C21_QMS_MUX );
	lwait(3 MS);
	gpropenm(	GPM8_HCM14_HCM15_MPU88H_OR_MPU88L,
				GPM16_HCM2_HCM3_MPU89H_OR_MPU89L); 
	lwait(3 MS);
	//maton(MTX_SPU2L_GP,MTX2_MPU88A_H_HCM_GP, FALSE );		//connect MTX2 to MTX0 via SPU2_L_Diff connection
	//maton(MTX_SPU2L_GP,MTX0_VREG_GP, FALSE );			//this puts QMS_H on Vreg
	hcmuxon( MPU_HCM3_GP, HCMxD_Relay, HCMUX_RESET_ON, HCMUX_WAIT_ON );	 //MPU to VREG

	FOR_EACH_SITE(site)
	{
		if( site == 0 || site ==1 )
		{
			mcumode	(MCU_CH0, MCU_CLK, 2, MCU_CLKPSQ0, MCU_TRIGNORMAL, 0.0 );
			mcuconnect( MCU_CH0,"QMS%d", QMS_list[site] );	//QMS 0\1 are on same clk channel
		}
		else
		{
			mcumode	(MCU_CH1, MCU_CLK, 2, MCU_CLKPSQ2, MCU_TRIGNORMAL, 0.0 );
			mcuconnect( MCU_CH1,"QMS%d", QMS_list[site] );	//QMS 4\5 are on same clk channel
		}
	}

	qmsset( QMS2_GP, QMS_10V, QMS_400KHZ );
	qmsadcmode( QMS2_GP , QMS_ADC16 );
	qmspedestal(QMS2_GP, QMS_PED_ON, 5.0, QMS_0p9X );
	lwait(1 MS );

	mcurun( MCU_NOANALOG, "Resetn_Rising", 1 );

	namearray( "Resetn Vreg", NAMEARRAY_QMS_DSP, QMS2_GP, 1 );
	
	dspwhereat("Resetn Vreg", 1, 2500, 6.7 );	//part power up to 8V Vreg, reads EEPROM, them loads 11V setting, part is awake when VREG0 UV is satisfied

	groupgetresults( results, NUM_SITES);
	msScaleDataAll( 0.005 , results, NUM_SITES);	//0.05ms per point
	msLogResultAll(DSIndex++, results );
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	msScaleDataAll( (22.0/2.2)*(200.0/420.0), results, NUM_SITES );	 //scale the ATE 2.2uF cap to the spec 22uF cap
	msLogResultAll(DSIndex++, results );
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	dpinforce("ParallelPins", "0 000000 0", DIG_HI, DIG_LO, MS_ALL );	// LA=EN=RST=1
	lwait(2 MS );

	cbitopen(	C38_MPUHL_QMS_to_MTX, //QMS to MTX
				C20_QMS_MUX,
				C21_QMS_MUX );
	lwait(3 MS);
	gprclosem(	GPM8_HCM14_HCM15_MPU88H_OR_MPU88L,
				GPM16_HCM2_HCM3_MPU89H_OR_MPU89L); 
	lwait(3 MS);

	hcmuxoff( MPU_HCM3_GP, HCMxD_Relay, HCMUX_RESET_ON);	 //MPU to VREG
	qmsset( QMS2_GP, QMS_OFF, QMS_4MHZ );
	qmsadcmode( QMS2_GP , QMS_ADC_OFF );
	qmspedestal(QMS2_GP, QMS_PED_OFF, 1.99, QMS_0p9X );


	///////////////////////////////////////////
	//	                         H H H
	//	                         A B C  R
	//	                       E |L|L|L S
	//                         N |A|B|C T
	dpinforce("ParallelPins", "1 010000 1", DIG_HI, DIG_LO, MS_ALL );	// LA=EN=RST=1

	/////////////////////////////////
	// Reset to Gate off
	/////////////////////////////////
	lwait(2 MS );
	mask_all_faults();
	lwait(2 MS );

	dpinrcvset(DP12_RST, DPIN_RCV_IO, Lgc_hi_thres, Lgc_lo_thres, MS_ALL );
	dpinrcvset(DP14_GLX_SBL, DPIN_RCV_IO, gate_hi, gate_lo, MS_ALL );
	qtmustart( QTMU_GP, DP12_RST, QTMU_RCVL, QTMU_NEG, 0, QTMU_NOFILTER, 0.0 );
	qtmustop( QTMU_GP, DP14_GLX_SBL, QTMU_RCVL, QTMU_NEG, 0, QTMU_NOFILTER, 0.0 );
	lwait( 1 MS);

	qtmuarm( QTMU_GP, "AUTO", 1, QTMU_EDGE, QTMU_POS );
	lwait( 100 );
	///////////////////////////////////////////
	//	                         H H H
	//	                         A B C  R
	//	                       E |L|L|L S
	//                         N |A|B|C T
	dpinforce("ParallelPins", "1 010000 0", DIG_HI, DIG_LO, MS_ALL );	// Sleep

	qtmumt( QTMU_GP, QTMU_READTIME, 100, -1, -1, 1 );
	groupgetresults( results, NUM_SITES );
	msScaleDataAll( 1E-3, results, NUM_SITES );	//scale from nS to uS
	msLogResultAll(DSIndex++, results );
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	/////////////////////////////////
	// EN to Gate On
	/////////////////////////////////

	///////////////////////////////////////////
	//	                         H H H
	//	                         A B C  R
	//	                       E |L|L|L S
	//                         N |A|B|C T
	dpinforce("ParallelPins", "0 010000 1", DIG_HI, DIG_LO, MS_ALL ); 

	lwait(2 MS );

	mask_all_faults();
	lwait(2 MS );

	dpinrcvset(DP5_EN, DPIN_RCV_IO, Lgc_hi_thres, Lgc_lo_thres, MS_ALL );
	dpinrcvset(DP14_GLX_SBL, DPIN_RCV_IO, gate_hi, gate_lo, MS_ALL );
	qtmustart( QTMU_GP, DP5_EN, QTMU_RCVH, QTMU_POS, 0, QTMU_NOFILTER, 0.0 );
	qtmustop( QTMU_GP, DP14_GLX_SBL, QTMU_RCVH, QTMU_POS, 0, QTMU_NOFILTER, 0.0 );
	lwait( 1 MS);

	qtmuarm( QTMU_GP, "AUTO", 1, QTMU_EDGE, QTMU_POS );
	lwait( 100 );

	///////////////////////////////////////////
	//	                         H H H
	//	                         A B C  R
	//	                       E |L|L|L S
	//                         N |A|B|C T
	dpinforce("ParallelPins", "1 010000 1", DIG_HI, DIG_LO, MS_ALL );	// LA=EN=RST=1

	qtmumt( QTMU_GP, QTMU_READTIME, 10, -1, -1, 1 );
	groupgetresults( results, NUM_SITES );
	msLogResultAll(DSIndex++, results );
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	/////////////////////////////////
	// Enable to Gate off
	/////////////////////////////////

	dpinrcvset(DP5_EN, DPIN_RCV_IO, Lgc_hi_thres, Lgc_lo_thres, MS_ALL );
	dpinrcvset(DP14_GLX_SBL, DPIN_RCV_IO, gate_hi, gate_lo, MS_ALL );
	qtmustart( QTMU_GP, DP5_EN, QTMU_RCVL, QTMU_NEG, 0, QTMU_NOFILTER, 0.0 );
	qtmustop( QTMU_GP, DP14_GLX_SBL, QTMU_RCVL, QTMU_NEG, 0, QTMU_NOFILTER, 0.0 );
	lwait( 1 MS);

	qtmuarm( QTMU_GP, "AUTO", 1, QTMU_EDGE, QTMU_POS );
	lwait( 100 );
	///////////////////////////////////////////
	//	                         H H H
	//	                         A B C  R
	//	                       E |L|L|L S
	//                         N |A|B|C T
	dpinforce("ParallelPins", "0 010000 1", DIG_HI, DIG_LO, MS_ALL );

	qtmumt( QTMU_GP, QTMU_READTIME, 10, -1, -1, 1 );
	groupgetresults( results, NUM_SITES );
	msLogResultAll(DSIndex++, results );
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	///////////////////////////////////////////
	//Enable Time Out
	///////////////////////////////////////////
	FOR_EACH_SITE( site )
	{
		payload[site] = EWD_CONFIG6;
	}	
	serial_write( CONFIG_6, payload, CUSTOMER_WRITE );

	qtmustart( QTMU_GP, DP5_EN, QTMU_RCVL, QTMU_POS, 0, QTMU_NOFILTER, 0.0 );
	qtmustop( QTMU_GP, DP14_GLX_SBL, QTMU_RCVL, QTMU_NEG, 0, QTMU_NOFILTER, 0.0 );	

	qtmuarm(QTMU_GP, "AUTO", 1, QTMU_EDGE, QTMU_POS);
	lwait(4 MS );

	///////////////////////////////////////////
	//	                         H H H
	//	                         A B C  R
	//	                       E |L|L|L S
	//                         N |A|B|C T
	dpinforce("ParallelPins", "1 010000 1", DIG_HI, DIG_LO, MS_ALL );	

	qtmumt( QTMU_GP, QTMU_READTIME, 120000, -1, -1, 1 );
	groupgetresults( results, NUM_SITES );
	msScaleDataAll(	1E-6, results, NUM_SITES );
	msLogResultAll(DSIndex++, results );
	if(fastBin()) return( msSiteStat( MS_ALL ) );	
	/////////////////////////////////////////////////////////////////////////////////
	//	Reset Pin Timing (Pulse Width)
	/////////////////////////////////////////////////////////////////////////////////
	dpinforce("ParallelPins", "0 000000 0", DIG_HI, DIG_LO, MS_ALL );	
	lwait(2 MS );
	dpinforce("ParallelPins", "1 000000 1", DIG_HI, DIG_LO, MS_ALL );	

	cbitclose( C40_DIAG_to_APU_QMS_or_DPIN, C46_GLX_to_HCM_or_DPIN );	//dpin to DIAG
	lwait(3 MS );
	dpinviset( DP0_DIAG, DPIN_LOAD, DIG_HI, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//500 Ohm pullup

	FOR_EACH_SITE( site )
	{
		payload[site] = 0x040;	//Mask TSD for hot test				
	}
	serial_write( MASK_2, payload, CUSTOMER_WRITE );


	mcurun( MCU_NOANALOG, "DIAG_reset" );

	dpinviset( DP0_DIAG, DPIN_OFF, 3.3, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//500 Ohm pullup
	lwait(1 MS );
	cbitopen( C40_DIAG_to_APU_QMS_or_DPIN );	//dpin to DIAG
	lwait(7 MS );

	FOR_EACH_SITE(site)
	{
		num_fails = dpingetfaildata( DP0_DIAG, FailData, 1, site );
		msLogResult( site, DSIndex, num_fails );
	}
	DSIndex++;

	//Cleanup
	dpinforce("ParallelPins", "0 000000 0", DIG_HI, DIG_LO, MS_ALL );	
	lwait(2 MS);
	dpinlevel( DP13_GHX, NULL, DIG_HI, DIG_LO, RCV_HI, RCV_LO, MS_ALL );
	dpinlevel( DP14_GLX_SBL, NULL, DIG_HI, DIG_LO, RCV_HI, RCV_LO, MS_ALL );
	sp100setcapload( SPU3_UP4_VBB_S1_GP, SP_FV, 0.0, SP_100V, SP_100MA, 2 );
	lwait( 2 MS );

	cbitopen( C6_APU_to_RESET_or_CS1O_and_APU_to_EN_or_CS2O );


	cbitopen(	C11_2p2UF_to_BLEEDER_or_VREG,
				C41_GHX_to_HCM_or_DPIN,
				C46_GLX_to_HCM_or_DPIN,
				C5_APU_to_HA_LA_or_GHA_GLA,
				C52_APU_to_HB_LB_or_GHB_GLB,
				C53_APU_to_HC_LC_or_GHC_GLC );

	lwait( 5 MS );

	sp100set( SPU3_UP4_VBB_S1_GP, SP_OFF, vbb, SP_100V, SP_100MA );
	lwait( 2 MS );
	qtmumode( QTMU_GP, QTMU_OFF, QTMU_ARMOUTOFF );

	CPP_TT_LOGGING_v2(1, 0, _DSIndex, testName); //stop TestTime Logging
	delete[] testName; testName = NULL; // Good practice to prevent dangling pointers.

	return( msSiteStat( MS_ALL ) );
} // END_ETS_PRGFLOW_FUNC

	//gprclosem(	GPM_UP4_SPU_GP);			// SPU3H to VBB
	//cbitclose(	C57_Sx_to_PGND,				//Sx to gnd
	//				C58_LSSx_to_PGND,			//LSSx to gnd
	//				C1_APU_to_STR_SDI_SCK_or_CS1M_CS2M_CP2,
	//				C4_APU_to_SDO_or_CS3P,
	//				C47_APU_to_SCK_or_CP2,		// disconnect APUs from SPI
	//				C28_20X_DIVIDER_to_P_or_BYPASSED,	//P and M tied
	//				C10_CSxM_to_AGND_or_APU,			//M grounded
	//				C9_APU_to_CP1_or_VREG);

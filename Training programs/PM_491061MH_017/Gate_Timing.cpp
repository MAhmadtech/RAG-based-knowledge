#include	"includes.h"

// Test Function: Gate_Timing
ETS_PRGFLOW_FUNC Gate_Timing( int DSIndex, LPCTSTR TestLabel )
{
	SetTestNumber( TestNmbr[DSIndex] );
	SetSubTestNumber( SubTestNmbr[DSIndex] );

	if( location == PROBETEST )
		return( msSiteStat( MS_ALL ) );

	RESULTS_STR results[NUM_SITES],
				fallTimeResults[NUM_SITES],
				riseTimeResults[NUM_SITES];
	DPIN_FAILSTR	FailData[4];

	double	vreg		= 15.5,
			VIO,
			gate_very_hi,
			gate_hi,
			gate_rise,
			gate_mid,
			gate_fall,
			gate_lo,
			prop_mtch_min[NUM_SITES],
			prop_mtch_max[NUM_SITES], 
			avg_time[NUM_SITES],
			ipeak,
			dv,
			cdv;

	char	*start_DCgp, *stop_DCgp, *Dpat1,
			psq[] = { "PSQn" };

	int tst_cnt,
		site,
		phase,
		i,
		QTMU_GP = DIG_QTMU_DIGQTMU_GP,
		dsidx;

	double	prp_dly[NUM_SITES][12],// prop delay data, using 12 //High Rise, High Fall, Low Rise, Low Fall x 3 phases
			prp_adj[NUM_SITES][12],
			prp_adj_06[NUM_SITES][12]=// prop delay adjustments for layout
	{	-58.4, -53.0, -58.4, -53.0, -58.4, -53.0, -58.4, -53.0, -58.4, -53.0, -58.4, -53.0, 
		-58.4, -53.0, -58.4, -53.0, -58.4, -53.0, -58.4, -53.0, -58.4, -53.0, -58.4, -53.0, 
		-58.4, -53.0, -58.4, -53.0, -58.4, -53.0, -58.4, -53.0, -58.4, -53.0, -58.4, -53.0,
		-58.4, -53.0, -58.4, -53.0, -58.4, -53.0, -58.4, -53.0, -58.4, -53.0, -58.4, -53.0,
	}, 
			prp_adj_07[NUM_SITES][12]=// prop delay adjustments for layout
	{	0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 
		0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 
		0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
		0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
	}, 	
		num_fails;

	
	double	Lgc_hi_thres,
			Lgc_lo_thres;

	const double	riseTimeHighThresh = 8.0,
					riseTimeLowThresh = 2.0,
					gateSupplyVoltage = 11.0;
					//Ativoot comment out
					//iSourceCorrelationFactor = 2.3,
					//iSinkCorrelationFactor = 2.5;
	double iSourceCorrelationFactor[3] = {1.6,2.3,2.3};		//Ativoot
	double iSinkCorrelationFactor[3] = {1.3,2.5,2.5};		//Ativoot

	//if ( (temperature == HOT) || (temperature == COLD) )
	//	setSPIHalfSpeed();
	

	dpinviset( "GHx", DPIN_OFF, DIG_HI*0.5, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Reference for SDO Buffer, 500 Ohm R pullup to Voltage source

	// Need to test gate timing at min and max VBB settings
	apu12set(VBB_APU_GP, APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	gpropenm(GPM_UP2_APU_GP); 
	lwait (3 MS);

	sp100set(VBB_SPU_GP, SP_FV, 0.0, SP_100V, SP_10MA );	// Spike Vbb neg, range change to 10mA
	gprclosem(GPM_UP2_SPUB_GP);
	lwait (3 MS);

	sp100set(VBB_SPU_GP, SP_FV, VBB_NOM, SP_100V, SP_100MA );
	lwait (1 MS);


	if( product == A491061 )
	{
		dpinforce( "Enable", "1", DIG_HI, DIG_LO, MS_ALL );

		VIO = 3.0;
	}
	else
	{
		apu12set( RESETN_APU_GP, APU12_FV, DIG_HI, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
		apu12set( POK_APU_GP, APU12_FV, DIG_HI, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
		dpinforce( "Enable", "1", DIG_HI, DIG_LO, MS_ALL );

		custMap.config6.b7.VLR = 0;
		serial.write( custMap.config6 );

		VIO = 3.3;
	}

	FOR_EACH_SITE( site )
	{
		for ( i=0; i < 12 ; i++ )
			prp_adj[site][i] = ( product == A491061 ? prp_adj_06[site][i] : prp_adj_07[site][i] );
	}

	cbitclose(	C21_GHXTOAPU_HCM_OR_DPIN_GP,
				C22_GLXTOAPU_HCM_OR_DPIN_GP	);
	cbitopen( C6_DPINTOGXYDIV_OR_DIRECT_GP );

	Disable_QnA_WD();

	custMap.Mask0.frame.fields.content = 0xFFF;	//mask all faults
	custMap.Mask1.frame.fields.content = 0xFFF; //mask all faults
	custMap.Mask2.frame.fields.content = 0xFFF; //mask all faults
	custMap.SOFault0.frame.fields.content = 0;	//do not stop on fault
	custMap.SOFault1.frame.fields.content = 0;	//do not stop on fault
	custMap.config7.bcom.THF = 0;
	custMap.config7.bcom.THR = 0;
	custMap.config8.bcom.IHF1 = 0;
	custMap.config8.bcom.IHR1 = 0;
	custMap.config9.bcom.IHF2 = 0;
	custMap.config9.bcom.IHR2 = 0;
	custMap.config10.bcom.TLF = 0;
	custMap.config10.bcom.TLR = 0;
	
	serial.write( custMap.Mask0 );
	serial.write( custMap.Mask1 );
	serial.write( custMap.Mask2 );
	serial.write( custMap.SOFault0 );
	serial.write( custMap.SOFault1 );
	serial.write( custMap.config7 );
	serial.write( custMap.config8 );
	serial.write( custMap.config9 );
	serial.write( custMap.config10 );
	
	serial.run();
	lwait( 2 MS );

	qtmumode( QTMU_GP, QTMU_TIMER, QTMU_ARMOUTOFF );

	//bool	bTestThisVbb	[] = {true,		true};
	//double	dVbbSetting		[] = {VBB_MIN,	VBB_MAX};

	bool	bTestThisVbb	[] = {true,		true};
	double	dVbbSetting		[] = {5.5,	VBB_MAX};

	int total_vbb_level = sizeof(bTestThisVbb)/sizeof(bool);
	int vbb_cnt = 0;

	// short Vreg to Cx
	hcmuxon( MPUX_3_HCM_GP, HCM_VREG_RELAY,	HCMUX_RESET_ON, HCMUX_WAIT_ON );

	// set gate supply voltage to 11.0 Volts
	apu12set( VREG_APU_GP, APU12_FV, gateSupplyVoltage, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

	for (vbb_cnt = 0; vbb_cnt < total_vbb_level; vbb_cnt++)
	{
		if (bTestThisVbb [vbb_cnt])
		{
			sp100set(VBB_SPU_GP, SP_FV, dVbbSetting[vbb_cnt], SP_100V, SP_100MA );
			lwait (3 MS);

			////////////////////////////////////////  Prop Delay Starts Here ///////////////////////////////////////////	


			gate_hi = riseTimeHighThresh/2;
			gate_mid= gateSupplyVoltage/4;
			gate_lo = riseTimeLowThresh/2;

			for( int DT=0; DT<2; DT++ )
			{
				if( DT==1 )
					custMap.config0.bcom.DT = 1;
				else
					custMap.config0.bcom.DT = 0;

				serial.write( custMap.config0 );
				serial.run( );

				for(tst_cnt = 0; tst_cnt <6; tst_cnt++) // Three Drivers, Hi and Lo
				{
					Lgc_hi_thres = VIO*0.80;
					Lgc_lo_thres = VIO*0.20;

					switch(tst_cnt)
					{
					case 0:		// HA to GHA
						cbitclose(	C7_DPINMUXTOSDO_GHB_OR_GHA_GHC_GP, C9_DPINMUXTOGLB_OR_GLA_GLC_GP  );
						cbitopen(	C8_DPINMUXTOSDO_GHA_OR_GHB_GHC_GP, C10_DPINMUXTOGLA_OR_GLB_GLC_GP );
						hcmuxon( MPUX_1_HCM_GP, HCM_CA_OR_SA_RELAY, HCMUX_RESET_ON, HCMUX_WAIT_ON );		// Short the Cx pins to Vreg.
						lwait( 2 MS );
						start_DCgp = "HA";
						stop_DCgp = "GHx";
						break;

					case 1:		// LA to GLA
						start_DCgp = "LA";
						stop_DCgp = "GLx";
						break;

					case 2:		// HB to GHB
						cbitopen(	C7_DPINMUXTOSDO_GHB_OR_GHA_GHC_GP, C9_DPINMUXTOGLB_OR_GLA_GLC_GP  );
						cbitclose(	C8_DPINMUXTOSDO_GHA_OR_GHB_GHC_GP, C10_DPINMUXTOGLA_OR_GLB_GLC_GP );
						hcmuxon( MPUX_1_HCM_GP, HCM_CB_OR_SB_RELAY, HCMUX_RESET_ON, HCMUX_WAIT_ON );		// Short the Cx pins to Vreg.
						lwait ( 2 MSEC );

						start_DCgp = "HB";
						stop_DCgp = "GHx";
						break;

					case 3:		// LB to GLB
						start_DCgp = "LB";
						stop_DCgp = "GLx";
						break;

					case 4:		// HC to GHC
						cbitclose(	C7_DPINMUXTOSDO_GHB_OR_GHA_GHC_GP, C9_DPINMUXTOGLB_OR_GLA_GLC_GP  );
						hcmuxon( MPUX_1_HCM_GP, HCM_CC_OR_SC_RELAY, HCMUX_RESET_ON, HCMUX_WAIT_ON );		// Short the Cx pins to Vreg.
						lwait( 2 MSEC);

						start_DCgp = "HC";
						stop_DCgp = "GHx";
						break;

					case 5:		// LC to GLC 
						start_DCgp = "LC";
						stop_DCgp = "GLx";
						break;

					}// end switch

					// Rise to Rise 
					dpinrcvset(start_DCgp, DPIN_RCV_IO,Lgc_hi_thres, Lgc_lo_thres, MS_ALL );
					dpinrcvset(stop_DCgp, DPIN_RCV_IO, gate_mid, gate_mid-0.1, MS_ALL );

					qtmustart( QTMU_GP, start_DCgp, QTMU_RCVH, QTMU_POS, 0, QTMU_NOFILTER, 0.0 );
					qtmustop( QTMU_GP, stop_DCgp, QTMU_RCVL, QTMU_POS, 0, QTMU_NOFILTER, 0.0 );

					lwait		( 2 MSEC);
					FOR_EACH_SITE( site )
					{
						psq[_countof("PSQ")-1] = '0'+site;
						qtmuarm( site, psq, 1, QTMU_EDGE, QTMU_POS );
					}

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

					FOR_EACH_SITE(site)
					{
						avg_time[site]+=prp_adj[site][2*tst_cnt];
						msLogResult(site, DSIndex, avg_time[site]);
						if( DT == 0 )
							prp_dly[site][2*tst_cnt] = avg_time[site];
					}
					if(fastBin()) return( msSiteStat( MS_ALL ) );
					DSIndex++;

					// Fall to Fall 
					qtmustart( QTMU_GP, start_DCgp, QTMU_RCVL, QTMU_NEG, 0, QTMU_NOFILTER, 0.0 );
					qtmustop( QTMU_GP, stop_DCgp, QTMU_RCVH, QTMU_NEG, 0, QTMU_NOFILTER, 0.0 );

					FOR_EACH_SITE( site )
					{
						psq[_countof("PSQ")-1] = '0'+site;
						qtmuarm( site, psq, 1, QTMU_EDGE, QTMU_POS );
					}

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
						lwait		( 1 MSEC );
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

					FOR_EACH_SITE(site)
					{
						avg_time[site]+=prp_adj[site][2*tst_cnt+1];
						msLogResult(site, DSIndex, avg_time[site]);
						if( DT == 0 )
							prp_dly[site][2*tst_cnt+1] = avg_time[site];
					}
					if(fastBin()) return( msSiteStat( MS_ALL ) );
					DSIndex++;

					qtmuarm( 0, "OFF", 1, QTMU_EDGE, QTMU_POS );
					qtmuarm( 1, "OFF", 1, QTMU_EDGE, QTMU_POS );
					qtmuarm( 2, "OFF", 1, QTMU_EDGE, QTMU_POS );
					qtmuarm( 3, "OFF", 1, QTMU_EDGE, QTMU_POS );

					qtmustart( QTMU_GP, "OFF", QTMU_RCVL, QTMU_NEG, 0, QTMU_NOFILTER, 0.0 );
					qtmustop( QTMU_GP, "OFF", QTMU_RCVH, QTMU_NEG, 0, QTMU_NOFILTER, 0.0 );

				}// end for(tst_cnt = 0; tst_cnt < 6; tst_cnt++)	
			}

			cbitopen(	C7_DPINMUXTOSDO_GHB_OR_GHA_GHC_GP, C9_DPINMUXTOGLB_OR_GLA_GLC_GP, C8_DPINMUXTOSDO_GHA_OR_GHB_GHC_GP, C10_DPINMUXTOGLA_OR_GLB_GLC_GP  );


			custMap.config0.bcom.DT = 0;
			serial.write( custMap.config0 );
			serial.run( );

			////////////////////////////// Prop Match Calc and Datalog  ///////////////////////////////////

			for(tst_cnt = 0; tst_cnt < 4; tst_cnt++)	//High Rise, High Fall, Low Rise, Low Fall
			{
				FOR_EACH_SITE(site)
				{
					prop_mtch_min[site] = 200;
					prop_mtch_max[site] = -20;

					for (phase = 0; phase < 3; phase++)
					{
						if( tst_cnt <2 )
						{
							if (prop_mtch_min[site] > prp_dly[site][tst_cnt+ 2*phase])
								prop_mtch_min[site] = prp_dly[site][tst_cnt+ 2*phase];
							if (prop_mtch_max[site] < prp_dly[site][tst_cnt+ 2*phase])
								prop_mtch_max[site] = prp_dly[site][tst_cnt+ 2*phase];
						}
						else
						{
							if (prop_mtch_min[site] > prp_dly[site][tst_cnt+ 2*phase + 4])
								prop_mtch_min[site] = prp_dly[site][tst_cnt+ 2*phase + 4];
							if (prop_mtch_max[site] < prp_dly[site][tst_cnt+ 2*phase + 4])
								prop_mtch_max[site] = prp_dly[site][tst_cnt+ 2*phase + 4];
						}

					}
					results[site].value = prop_mtch_max[site]-prop_mtch_min[site];
					msLogResult(site, DSIndex, results[site].value );	// Range of A-B-C
				}
				//msLogResultAll(DSIndex++, results );	// Range of A-B-C
				SetTestNumber( TestNmbr[++DSIndex] );
				if(fastBin()) return( msSiteStat( MS_ALL ) );
			}	// end Range of A-B-C

			for(tst_cnt = 0; tst_cnt < 3; tst_cnt++)	
			{
				FOR_EACH_SITE(site)
				{
					results[site].value=prp_dly[site][4*tst_cnt]-prp_dly[site][4*tst_cnt+2];	// GH-GL rise
					msLogResult(site, DSIndex, results[site].value );	
				}
				//msLogResultAll(DSIndex++, results );
				SetTestNumber( TestNmbr[++DSIndex] );
				if(fastBin()) return( msSiteStat( MS_ALL ) );
				FOR_EACH_SITE(site)
				{
					results[site].value=prp_dly[site][4*tst_cnt+1]-prp_dly[site][4*tst_cnt+3];	// GH-GL fall
					msLogResult(site, DSIndex, results[site].value );	
				}
				SetTestNumber( TestNmbr[++DSIndex] );
				//msLogResultAll(DSIndex++, results );
				if(fastBin()) return( msSiteStat( MS_ALL ) );
			}

			for(tst_cnt = 0; tst_cnt < 6; tst_cnt++)	
			{
				FOR_EACH_SITE(site)
				{
					results[site].value=prp_dly[site][2*tst_cnt]-prp_dly[site][2*tst_cnt+1];	// Gx rise - Gx fall
					msLogResult(site, DSIndex, results[site].value );	
				}
				SetTestNumber( TestNmbr[++DSIndex] );
				//msLogResultAll(DSIndex++, results );
				if(fastBin()) return( msSiteStat( MS_ALL ) );
			}
		}
		else
		{
			DSIndex += 40;
			SetTestNumber( TestNmbr[DSIndex] );
		}
	}

	// return to default conditions
	hcmuxoff( MPUX_1_HCM_GP, HCM_CC_OR_SC_RELAY, HCMUX_WAIT_ON );
	hcmuxoff( MPUX_3_HCM_GP, HCM_VREG_RELAY, HCMUX_WAIT_ON );
	lwait(2 MSEC);

	apu12set( VREG_APU_GP, APU12_FV, 14.5, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

	/////////////////////////////////////// Dead Time section begins Here ///////////////////////////////////	
	//  BY T.A.

	// will do three conditions in CI: DT = 1 (b'00001), 32 (b'10000) and  63 (b'11111)

	// Can easily skip or add back one or two DT settings

	sp100set(VBB_SPU_GP, SP_FV, VBB_NOM, SP_100V, SP_100MA );
	lwait (3 MSEC);


	bool bTestThisDT	[] = {true, true, true};
	int	 iDTSetting		[] = {1, 32, 63};
	
	int total_cnt = sizeof(bTestThisDT)/sizeof(bool);

	int dt_cnt =0;

	for (dt_cnt = 0; dt_cnt < total_cnt; dt_cnt++)
	{
		// Either do this DT or skip datalogging
		if (bTestThisDT[dt_cnt])
		{
			// DT.1 Enable dead time in the DUT
			custMap.config0.bcom.DT = iDTSetting[dt_cnt];
			serial.write( custMap.config0 );
			serial.run( );

			// DT.2 Setting up the QTMU thresholds
			gate_hi = 0.75*vreg/2;
			gate_lo = 0.15*vreg/2;


			// DT.3 Measuring the actual dead time, will do
			// GHx on - off transit to GLx off - on, then
			// GLx on - off transit to GHx off - on

			RESULTS_STR	rsDT_GHAoff_GLAon	[NUM_SITES];
			RESULTS_STR	rsDT_GHBoff_GLBon	[NUM_SITES];
			RESULTS_STR	rsDT_GHCoff_GLCon	[NUM_SITES];

			RESULTS_STR	rsDT_GLAoff_GHAon	[NUM_SITES];
			RESULTS_STR	rsDT_GLBoff_GHBon	[NUM_SITES];
			RESULTS_STR	rsDT_GLCoff_GHCon	[NUM_SITES];


			for(tst_cnt = 0; tst_cnt <6; tst_cnt++) // Three Drivers,
			{
				//////////////////////
				// DT.3.1 GHx off - GLx on
				//////////////////////

				// DT.3.1.1 wiring DPINs to GHx and GLx
				// tst_cnt 0 - GHA/GLA
				// tst_cnt 1 - GHB/GLB
				// tst_cnt 2 - GHC/GLC

				switch(tst_cnt)
				{
					// tst_cnt 0 - GHA/GLA
				case 0:
					// D12 to GHA, D13 to GLA
					cbitclose(	C7_DPINMUXTOSDO_GHB_OR_GHA_GHC_GP, C9_DPINMUXTOGLB_OR_GLA_GLC_GP  );
					cbitopen(	C8_DPINMUXTOSDO_GHA_OR_GHB_GHC_GP, C10_DPINMUXTOGLA_OR_GLB_GLC_GP );
					lwait( 2 MS );

					//////////////////////////////////////
					//	                           H H H
					//	                           A B C
					//	                           |L|L|L
					//							   |A|B|C
					dpinforce("GATE_CONTROL_ALL", "100000", DIG_HI, DIG_LO, MS_ALL );
					start_DCgp = "GHx";
					stop_DCgp = "GLx";

					break;

				case 1:
					// D12 to GHB, D13 to GLB
					cbitopen(	C7_DPINMUXTOSDO_GHB_OR_GHA_GHC_GP, C9_DPINMUXTOGLB_OR_GLA_GLC_GP  );
					cbitclose(	C8_DPINMUXTOSDO_GHA_OR_GHB_GHC_GP, C10_DPINMUXTOGLA_OR_GLB_GLC_GP );
					lwait ( 2 MSEC );
					//////////////////////////////////////
					//	                           H H H
					//	                           A B C
					//	                           |L|L|L
					//							   |A|B|C
					dpinforce("GATE_CONTROL_ALL", "001000", DIG_HI, DIG_LO, MS_ALL );
					start_DCgp = "GHx";
					stop_DCgp = "GLx";
					break;

				case 2:
					// D12 to GHC, D13 to GLC
					cbitclose(	C7_DPINMUXTOSDO_GHB_OR_GHA_GHC_GP, C9_DPINMUXTOGLB_OR_GLA_GLC_GP  );
					cbitclose(	C8_DPINMUXTOSDO_GHA_OR_GHB_GHC_GP, C10_DPINMUXTOGLA_OR_GLB_GLC_GP );
					lwait( 2 MSEC);
					//////////////////////////////////////
					//	                           H H H
					//	                           A B C
					//	                           |L|L|L
					//							   |A|B|C
					dpinforce("GATE_CONTROL_ALL", "000010", DIG_HI, DIG_LO, MS_ALL );
					start_DCgp = "GHx";
					stop_DCgp = "GLx";
				} // end of DPIN muxing

				// DT3.1.2 the actual QTMU measurement

				// Set the triggering thresholds to the values defined above
				dpinrcvset(start_DCgp, DPIN_RCV_IO, gate_hi, gate_lo, MS_ALL );  
				dpinrcvset(stop_DCgp, DPIN_RCV_IO, gate_hi, gate_lo, MS_ALL );  

				// GHx off, going from high to low
				qtmustart( QTMU_GP, start_DCgp, QTMU_RCVH, QTMU_NEG, 0, QTMU_NOFILTER, 0.0 );
				//qtmustart( QTMU_GP, start_DCgp, QTMU_RCVL, QTMU_NEG, 0, QTMU_NOFILTER, 0.0 );

				// GLx on, going from low to high
				qtmustop( QTMU_GP, stop_DCgp, QTMU_RCVL, QTMU_POS, 0, QTMU_NOFILTER, 0.0 );
				//qtmustop( QTMU_GP, stop_DCgp, QTMU_RCVH, QTMU_POS, 0, QTMU_NOFILTER, 0.0 );

				qtmuarm( QTMU_GP, "AUTO", 1, QTMU_EDGE, QTMU_POS );

				switch( tst_cnt )
				{
				case 0:
					mcurun(MCU_NOANALOG, "DT_GHAoff_GLAon" );
					break;
				case 1:
					mcurun(MCU_NOANALOG, "DT_GHBoff_GLBon" );
					break;
				case 2:
					mcurun(MCU_NOANALOG, "DT_GHCoff_GLCon" );
					break;
				}

				qtmumt( QTMU_GP, QTMU_READTIME, 10, -1, -1, 1 );

				switch( tst_cnt )
				{
				case 0:
					groupgetresults( rsDT_GHAoff_GLAon, NUM_SITES );	
					break;	
				case 1:
					groupgetresults( rsDT_GHBoff_GLBon, NUM_SITES );	
					break;
				case 2:
					groupgetresults( rsDT_GHCoff_GLCon, NUM_SITES );	
					break;
				}

				//////////////////////
				// DT.3.2 GLx off - GHx on
				//////////////////////

				switch(tst_cnt)
				{
					// tst_cnt 0 - GHA/GLA
				case 0:			
					//////////////////////////////////////
					//	                           H H H
					//	                           A B C
					//	                           |L|L|L
					//							   |A|B|C
					dpinforce("GATE_CONTROL_ALL", "010000", DIG_HI, DIG_LO, MS_ALL );
					start_DCgp = "GLx";
					stop_DCgp = "GHx";
					break;

				case 1:
					//////////////////////////////////////
					//	                           H H H
					//	                           A B C
					//	                           |L|L|L
					//							   |A|B|C
					dpinforce("GATE_CONTROL_ALL", "000100", DIG_HI, DIG_LO, MS_ALL );
					start_DCgp = "GLx";
					stop_DCgp = "GHx";
					break;

				case 2:
					//////////////////////////////////////
					//	                           H H H
					//	                           A B C
					//	                           |L|L|L
					//							   |A|B|C
					dpinforce("GATE_CONTROL_ALL", "000001", DIG_HI, DIG_LO, MS_ALL );
					start_DCgp = "GLx";
					stop_DCgp = "GHx";
				} // end of DPIN muxing

				// DT3.2.2 the actual QTMU measurement

				// Set the triggering thresholds to the values defined above
				dpinrcvset(start_DCgp, DPIN_RCV_IO, gate_hi, gate_lo, MS_ALL );  
				dpinrcvset(stop_DCgp, DPIN_RCV_IO, gate_hi, gate_lo, MS_ALL );  

				// GLx off, going from high to low
				qtmustart( QTMU_GP, start_DCgp, QTMU_RCVH, QTMU_NEG, 0, QTMU_NOFILTER, 0.0 );
				//qtmustart( QTMU_GP, start_DCgp, QTMU_RCVL, QTMU_NEG, 0, QTMU_NOFILTER, 0.0 );

				// GHx on, going from low to high
				qtmustop( QTMU_GP, stop_DCgp, QTMU_RCVL, QTMU_POS, 0, QTMU_NOFILTER, 0.0 );
				//qtmustop( QTMU_GP, stop_DCgp, QTMU_RCVH, QTMU_POS, 0, QTMU_NOFILTER, 0.0 );

				qtmuarm( QTMU_GP, "AUTO", 1, QTMU_EDGE, QTMU_POS );

				switch( tst_cnt )
				{
				case 0:
					mcurun(MCU_NOANALOG, "DT_GLAoff_GHAon" );
					break;
				case 1:
					mcurun(MCU_NOANALOG, "DT_GLBoff_GHBon" );
					break;
				case 2:
					mcurun(MCU_NOANALOG, "DT_GLCoff_GHCon" );
					break;
				}

				qtmumt( QTMU_GP, QTMU_READTIME, 10, -1, -1, 1 );

				switch( tst_cnt )
				{
				case 0:
					groupgetresults( rsDT_GLAoff_GHAon, NUM_SITES );	
					break;
				case 1:
					groupgetresults( rsDT_GLBoff_GHBon, NUM_SITES );	
					break;
				case 2:
					groupgetresults( rsDT_GLCoff_GHCon, NUM_SITES );	
					break;
				}
			}

			msLogResultAll(DSIndex++,rsDT_GHAoff_GLAon);
			msLogResultAll(DSIndex++,rsDT_GHBoff_GLBon);
			msLogResultAll(DSIndex++,rsDT_GHCoff_GLCon);

			msLogResultAll(DSIndex++,rsDT_GLAoff_GHAon);
			msLogResultAll(DSIndex++,rsDT_GLBoff_GHBon);
			msLogResultAll(DSIndex++,rsDT_GLCoff_GHCon);
		}
		else
		{
			DSIndex += 6;
		}

	} // end of for (dt_cnt = 0

	/////////////////////////////////////// Dead Time section ends Here ///////////////////////////////////	

	/////////////////////////////////////// Gate Rise Fall Times Starts Here ///////////////////////////////////	
	cbitclose(	C56_CAPDISC_OR_GHX_GP, C58_CAPDISC_OR_GLX_GP );

	// Short the Cx pins to Vreg.
	hcmuxon( MPUX_3_HCM_GP, HCM_VREG_RELAY,	HCMUX_RESET_ON, HCMUX_WAIT_ON );
	lwait(2 MSEC);

	apu12set( VREG_APU_GP, APU12_FV, gateSupplyVoltage, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

	gate_hi = riseTimeHighThresh/2.0;		// end of turn-on time
	gate_lo = riseTimeLowThresh/2.0;

	double start_low = VIO*0.2, start_high = VIO*0.8;


	for (vbb_cnt = 0; vbb_cnt < total_vbb_level; vbb_cnt++)
	{
		if (bTestThisVbb [vbb_cnt])
		{
			sp100set(VBB_SPU_GP, SP_FV, dVbbSetting[vbb_cnt], SP_100V, SP_100MA );
			lwait (3 MS);

			for(tst_cnt = 0; tst_cnt < 6; tst_cnt++)
			{
				switch(tst_cnt)
				{
				case 0:// GHA
					cbitclose(	C7_DPINMUXTOSDO_GHB_OR_GHA_GHC_GP, C9_DPINMUXTOGLB_OR_GLA_GLC_GP  );
					cbitopen(	C8_DPINMUXTOSDO_GHA_OR_GHB_GHC_GP, C10_DPINMUXTOGLA_OR_GLB_GLC_GP );
					hcmuxon( MPUX_1_HCM_GP, HCM_CA_OR_SA_RELAY, HCMUX_RESET_ON, HCMUX_WAIT_ON );		// Short the Cx pins to Vreg.
					lwait( 2 MS );

					//////////////////////////////////////
					//	                           H H H
					//	                           A B C
					//	                           |L|L|L
					//							   |A|B|C
					dpinforce("GATE_CONTROL_ALL", "100000", DIG_HI, DIG_LO, MS_ALL );
					start_DCgp = "GHx";
					stop_DCgp = "GHx";
					//////////////////////////////////////
					//	                       H H H
					//	                       A B C
					//	                       |L|L|L
					//                         |A|B|C
					Dpat1 =					  "100000";// Fall
					break;
				case 1:// GLA
					//////////////////////////////////////
					//	                           H H H
					//	                           A B C
					//	                           |L|L|L
					//							   |A|B|C
					dpinforce("GATE_CONTROL_ALL", "010000", DIG_HI, DIG_LO, MS_ALL );
					start_DCgp = "GLx";
					stop_DCgp = "GLx";
					//////////////////////////////////////
					//	                       H H H
					//	                       A B C
					//	                       |L|L|L
					//                         |A|B|C
					Dpat1 =					  "010000";// Fall
					break;

				case 2:// GHB
					cbitopen(	C7_DPINMUXTOSDO_GHB_OR_GHA_GHC_GP, C9_DPINMUXTOGLB_OR_GLA_GLC_GP  );
					cbitclose(	C8_DPINMUXTOSDO_GHA_OR_GHB_GHC_GP, C10_DPINMUXTOGLA_OR_GLB_GLC_GP );
					hcmuxon( MPUX_1_HCM_GP, HCM_CB_OR_SB_RELAY, HCMUX_RESET_ON, HCMUX_WAIT_ON );		// Short the Cx pins to Vreg.
					lwait ( 2 MSEC );
					//////////////////////////////////////
					//	                           H H H
					//	                           A B C
					//	                           |L|L|L
					//							   |A|B|C
					dpinforce("GATE_CONTROL_ALL", "001000", DIG_HI, DIG_LO, MS_ALL );
					start_DCgp = "GHx";
					stop_DCgp = "GHx";
					//////////////////////////////////////
					//	                       H H H
					//	                       A B C
					//	                       |L|L|L
					//                         |A|B|C
					Dpat1 =					  "001000";// Fall
					break;
				case 3:// GLB
					//////////////////////////////////////
					//	                           H H H
					//	                           A B C
					//	                           |L|L|L
					//							   |A|B|C
					dpinforce("GATE_CONTROL_ALL", "000100", DIG_HI, DIG_LO, MS_ALL );
					start_DCgp = "GLx";
					stop_DCgp = "GLx";
					//////////////////////////////////////
					//	                       H H H
					//	                       A B C
					//	                       |L|L|L
					//                         |A|B|C
					Dpat1 =					  "000100";// Fall
					break;

				case 4:// GHC
					cbitclose(	C7_DPINMUXTOSDO_GHB_OR_GHA_GHC_GP, C9_DPINMUXTOGLB_OR_GLA_GLC_GP  );
					hcmuxon( MPUX_1_HCM_GP, HCM_CC_OR_SC_RELAY, HCMUX_RESET_ON, HCMUX_WAIT_ON );		// Short the Cx pins to Vreg.
					lwait( 2 MSEC);
					//////////////////////////////////////
					//	                           H H H
					//	                           A B C
					//	                           |L|L|L
					//							   |A|B|C
					dpinforce("GATE_CONTROL_ALL", "000010", DIG_HI, DIG_LO, MS_ALL );
					start_DCgp = "GHx";
					stop_DCgp = "GHx";
					//////////////////////////////////////
					//	                       H H H
					//	                       A B C
					//	                       |L|L|L
					//                         |A|B|C
					Dpat1 =					  "000010";// Fall
					break;
				case 5:// GLC
					//////////////////////////////////////
					//	                           H H H
					//	                           A B C
					//	                           |L|L|L
					//							   |A|B|C
					dpinforce("GATE_CONTROL_ALL", "000001", DIG_HI, DIG_LO, MS_ALL );
					start_DCgp = "GLx";
					stop_DCgp = "GLx";
					//////////////////////////////////////
					//	                       H H H
					//	                       A B C
					//	                       |L|L|L
					//                         |A|B|C
					Dpat1 =					  "000001";// Fall
					break;
				}// end switch

				lwait(1 MS);	
				// Measure fall time
				dpinrcvset(start_DCgp, DPIN_RCV_IO, gate_hi-0.2, gate_lo+0.2, MS_ALL );		//AMTC; Adjust timing
				qtmustart( QTMU_GP, start_DCgp, QTMU_RCVH, QTMU_NEG, 0, QTMU_NOFILTER, 0.0 );
				qtmustop( QTMU_GP, stop_DCgp, QTMU_RCVL, QTMU_NEG, 0, QTMU_NOFILTER, 0.0 );

				qtmuarm( QTMU_GP, "AUTO", 1, QTMU_EDGE, QTMU_POS );

				//////////////////////////////////////
				//	                           H H H
				//	                           A B C
				//	                           |L|L|L
				//							   |A|B|C
				dpinforce("GATE_CONTROL_ALL", "000000", DIG_HI, DIG_LO, MS_ALL );
				lwait		( 1 MSEC);

				qtmumt( QTMU_GP, QTMU_READTIME, 10, -1, -1, 1 );
				groupgetresults( fallTimeResults, NUM_SITES );	
				//msScaleDataAll( 30.0/33.0, fallTimeResults, NUM_SITES );		//the board has a 33nF cap, but the spec is 30nF
				FOR_EACH_SITE( site )
				{
					fallTimeResults[site].value *= 30.0/GxyCapValue[site][tst_cnt]; //the board has a 33nF cap, but the spec is 30nF
				}
				msLogResultAll(DSIndex++, fallTimeResults );
				if(fastBin()) return( msSiteStat( MS_ALL ) );

				FOR_EACH_SITE( site )
				{
					if (fallTimeResults[site].value < 1.0)
						fallTimeResults[site].value = 10.0;
					else if (fallTimeResults[site].value > 1000)
						fallTimeResults[site].value = 1000;

					//dv = 2* (gate_hi-gate_lo);
					dv = 2* ((gate_hi-0.2)-(gate_lo+0.2));//JMV DEBUG
					cdv=30*dv;	// A = 33 nF*dv/nsec --> Note 33nF cap has already been scaled to spec 30nF
					
					//ipeak = 1E3 * cdv * iSinkCorrelationFactor / fallTimeResults[site].value;
					ipeak = 1E3 * cdv * iSinkCorrelationFactor[temperature-1] / fallTimeResults[site].value;
		
					msLogResult(site, DSIndex, ipeak);
				}
				DSIndex++;

				// Measure rise time
				if(temperature== COLD)
				{	
					dpinrcvset(start_DCgp, DPIN_RCV_IO, gate_hi /*+0.35*/, gate_lo, MS_ALL );				//Ativoot: To avoid some noise at site4
				}
				else
				{
					dpinrcvset(start_DCgp, DPIN_RCV_IO, gate_hi /*+0.15*/, gate_lo, MS_ALL );				//Ativoot: To avoid some noise at site4
				}
				
				qtmustart( QTMU_GP, start_DCgp, QTMU_RCVL, QTMU_POS, 0, QTMU_NOFILTER, 0.0 );
				qtmustop( QTMU_GP, stop_DCgp, QTMU_RCVH, QTMU_POS, 0, QTMU_NOFILTER, 0.0 );

				qtmuarm( QTMU_GP, "AUTO", 1, QTMU_EDGE, QTMU_POS );

				dpinforce("GATE_CONTROL_ALL", Dpat1, DIG_HI, DIG_LO, MS_ALL);

				qtmumt( QTMU_GP, QTMU_READTIME, 10, -1, -1, 1 );

				groupgetresults( riseTimeResults, NUM_SITES );
				//msScaleDataAll( 30.0/33.0, fallTimeResults, NUM_SITES );		//the board has a 33nF cap, but the spec is 30nF
				FOR_EACH_SITE( site )
				{
					riseTimeResults[site].value *= 30.0/GxyCapValue[site][tst_cnt]; //the board has a 33nF cap, but the spec is 30nF
				}
				msLogResultAll(DSIndex++, riseTimeResults );

				if(fastBin()) return( msSiteStat( MS_ALL ) );

				FOR_EACH_SITE( site )
				{
					if (riseTimeResults[site].value < 1.0)
						riseTimeResults[site].value = 10.0;
					else if (riseTimeResults[site].value > 1000)
						riseTimeResults[site].value = 1000;

					dv = 2* (gate_hi-gate_lo);
					cdv=30*dv;	// A = 33 nF*dv/nsec --> Note 33nF cap has already been scaled to spec 30nF
					
					//	ipeak = -1E3 * cdv * iSourceCorrelationFactor / riseTimeResults[site].value;
					ipeak = -1E3 * cdv * iSourceCorrelationFactor[temperature-1] / riseTimeResults[site].value;
					msLogResult(site, DSIndex, ipeak);
				}
			    SetSubTestNumber( SubTestNmbr[++DSIndex] );

				dpinforce("GATE_CONTROL_ALL", "000000", DIG_HI, DIG_LO, MS_ALL );
				lwait		( 1 MSEC);

			}// end for(tst_cnt = 0; tst_cnt < 6; tst_cnt++)
		}
		else
		{
			DSIndex += 24;
		}
	}

	// Return to default conditions
	hcmuxoff( MPUX_1_HCM_GP, HCM_CC_OR_SC_RELAY, HCMUX_WAIT_ON );
	hcmuxoff( MPUX_3_HCM_GP, HCM_VREG_RELAY, HCMUX_WAIT_ON );
	lwait(2 MSEC);

	apu12set( VREG_APU_GP, APU12_FV, 14.5, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

	sp100set(VBB_SPU_GP, SP_FV, VBB_NOM, SP_100V, SP_100MA );
	lwait (3 MSEC);

	if(fastBin()) return( msSiteStat( MS_ALL ) );
	cbitopen(	C7_DPINMUXTOSDO_GHB_OR_GHA_GHC_GP, C9_DPINMUXTOGLB_OR_GLA_GLC_GP, C8_DPINMUXTOSDO_GHA_OR_GHB_GHC_GP, C10_DPINMUXTOGLA_OR_GLB_GLC_GP,
				C56_CAPDISC_OR_GHX_GP, C58_CAPDISC_OR_GLX_GP );
	cbitclose( C6_DPINTOGXYDIV_OR_DIRECT_GP );

	apu12set(VREG_APU_GP, APU12_OFF, vreg, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	apu12setcapload( VBB_APU_GP, APU12_FV, 0.0, APU12_30V, APU12_100MA, Tramp( VBB_EEPROM, 12, 2.3), APU12_PIN_TO_VI );
	if( product == A491061 )
		apu12set( VIO_APU_GP, APU12_FV, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );

	tmMap.reset();
	dpinforce( "STRn", "1",3.3, 0.0, MS_ALL );			//per GA 11/30/17 hold STRn hi through power-up before test mode, prevent false frame
	lwait( 1 MS );
	
	if( product == A491071_5 || product == A491071_3 || product == A491071)
	{
		cbitclose( C45_CSBUFFERTOCS2_OR_CS1_CS3_GP );	//dpin to RESETn
		lwait( 3 MS );
		dpinforce( "CSin", "0", DIG_HI, DIG_LO, MS_ALL );
		apu12set( RESETN_APU_GP, APU12_OFF, DIG_HI, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	}

	apu12setcapload( VBB_APU_GP, APU12_FV, VBB_NOM, APU12_30V, APU12_100MA, Tramp( VBB_NOM, 12, 2.3), APU12_PIN_TO_VI );
	apu12setcapload( VREG_APU_GP, APU12_FV, vreg, APU12_30V, APU12_100MA, 1.5*Tramp( vreg, 100, 2.3), APU12_PIN_TO_VI );
	if( product == A491061 )
		apu12set( VIO_APU_GP, APU12_FV, VIO_MIN, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );

	//////////////////////////////////////
	// Power-up the DUT
	//////////////////////////////////////



	if( product == A491061 )
		dpinforce( "Enable", "1", DIG_HI, DIG_LO, MS_ALL );
	else
	{
		dpinforce( "CSin", "1", DIG_HI, DIG_LO, MS_ALL );
		apu12set( POK_APU_GP, APU12_FV, DIG_HI, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
		dpinforce( "Enable", "1", DIG_HI, DIG_LO, MS_ALL );

	}

	lwait( 1 MS );
	Test_Mode_Key();	// unlock the test mode registers

	dpinforce("GATE_CONTROL_ALL", "------", DIG_HI, DIG_LO, MS_ALL );
	Disable_QnA_WD();

	if ( product == A491071_5 )
	{
		custMap.config6.b7.VLR = 0;
		serial.write( custMap.config6 );
		serial.run();
	}
	
	///////////////////////////////////
	//  Enable\Reset Timing
	///////////////////////////////////

	//////////////////////////////////////
	//	                           H H H
	//	                           A B C
	//	                           |L|L|L
	//							   |A|B|C
	dpinforce("GATE_CONTROL_ALL", "100000", DIG_HI, DIG_LO, MS_ALL );	//turn HA on
	lwait(5 MS );

	custMap.Mask1.bcom.AHO = 0;
	custMap.Mask2.bcom.TW = 1;			// mask temperature warning fault
	serial.write( custMap.Mask1 );		//cause VDS Fault (latched)
	serial.write( custMap.Mask2 );

	custMap.SOFault0.frame.fields.content = 0xFFF;
	custMap.SOFault1.frame.fields.content = 0xFFF;
	serial.write( custMap.SOFault0 );
	serial.write( custMap.SOFault1 );

	tmMap.dtmux.b.tmux_sel = TP_SDI;	//need SDO high
	serial.write( tmMap.dtmux );

	if( product == A491061 )
	{
		custMap.config0.b6.GTS = 1;
		serial.write( custMap.config0 );
	}

	serial.run();
	lwait(1 MS );

	//////////////////////////////////////
	//	                           H H H
	//	                           A B C
	//	                           |L|L|L
	//							   |A|B|C
	dpinforce("GATE_CONTROL_ALL", "000000", DIG_HI, DIG_LO, MS_ALL );	//turn HA off
	lwait(1 MS );

	//if( product == A491071)
	//{
	//	cbitclose( C45_CSBUFFERTOCS2_OR_CS1_CS3_GP );	//dpin to RESETn
	//	lwait( 3 MS );
	//	dpinforce( "CSin", "1", DIG_HI, DIG_LO, MS_ALL );
	//	apu12set( RESETN_APU_GP, APU12_OFF, DIG_HI, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	//}
	cbitclose( C12_DIAGTOAPU_OR_DPIN_GP,  C16_SDOTODPIN_OR_BUFFER_GP);
	lwait( 5 MS );
	dpinviset( "GHx", DPIN_LOAD, DIG_HI*0.5, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Reference for SDO Buffer, 500 Ohm R pullup to Voltage source
	dpinviset( "DIAG", DPIN_LOAD, 3.3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );
	dpinviset( "CSout", DPIN_LOAD, 0.0, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );
	
	lwait(2 MSEC);	
	apu12set(VREG_APU_GP, APU12_FV, 10, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	lwait(2 MSEC);	
	apu12set(VREG_APU_GP, APU12_FV, 5, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	lwait(2 MSEC);	
	apu12set(VREG_APU_GP, APU12_FV, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	lwait(2 MSEC);	
	apu12set(VREG_APU_GP, APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	lwait(2 MSEC);	//AMTC

	dpinrcvset("SDO", DPIN_RCV_IO, 4.5, 0.5, MS_ALL );	
	if( product == A491061 )
		qtmustart( QTMU_GP, "Enable", QTMU_RCVH, QTMU_NEG, 0, 100 , 0.0 );
	else
		qtmustart( QTMU_GP, "CSin", QTMU_RCVH, QTMU_NEG, 0, 100 , 0.0 );	//CSin is mapped to reset

	qtmustop( QTMU_GP, "SDO", QTMU_RCVH, QTMU_NEG, 0, 100 , 0.0 );
	qtmuarm	( QTMU_GP, "TMU_Arm", 1, QTMU_EDGE, QTMU_POS );
	lwait( 1 MS );

	if( product == A491061 )											//this does pulse width for EN\Reset and Shutdown Time
		mcurun( MCU_NOANALOG, "Wake_Shutdown_Timing_49106", 1 );
	else
		mcurun( MCU_NOANALOG, "Wake_Shutdown_Timing_49107", 1 );

	if( product == A491071_5 || product == A491071_3 || product == A491071 )
		SetSubTestNumber(SubTestNmbr[++DSIndex]);

	FOR_EACH_SITE( site )
	{
		num_fails = dpingetfaildata( "SDO", FailData, 4, site );
		num_fails += dpingetfaildata( "DIAG", FailData, 4, site );

		if( num_fails == 1 && temperature == HOT )	//diag is always low at Hot
		{
//			if( FailData[0].fail_step == 22 )
			 if( (FailData[0].fail_step == 22) || (FailData[0].fail_step == 8) )	//John
				num_fails--;	//don't count this one

		}

		msLogResult( site, DSIndex, num_fails );
	}
	DSIndex++;
	
	if( product == A491061 )
		SetSubTestNumber(SubTestNmbr[++DSIndex]);
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	qtmumt( QTMU_GP, QTMU_READTIME, 500 );
	groupgetresults( results, NUM_SITES);
	msScaleDataAll( 1E-3, results, NUM_SITES );	//scale to us
	msLogResultAll( DSIndex++, results );
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	if(product == A491071_5 || product == A491071_3 || product == A491071 )
		dpinforce( "CSin", "0", DIG_HI, DIG_LO, MS_ALL );
	else
	{
		custMap.config0.b6.GTS = 1;
		serial.write( custMap.config0 );
		serial.run();
		lwait(1 MS );
		dpinforce( "Enable", "0", DIG_HI, DIG_LO, MS_ALL );
	}
	
	apu12set(VREG_APU_GP, APU12_FV, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	lwait( 1 MS );
	dpinviset( "CSout", DPIN_OFF, 0.0, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );

	//wake from sleep...
	apu12set(VREG_APU_GP, APU12_FI, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	mcuconnect( MCU_CH0, "GROUP%d", VREG_APU_GP );
	apu12adcmode(VREG_APU_GP, APU12_MV, 1 );

	mcurun( WakeUpTimeSEQ, "WakeupTime" );

	blockread( VREG_APU_GP, 550 );
	namearray( "WakeUpCapt", NAMEARRAY_APU12ADC, VREG_APU_GP, 1 );

	whereat( "WakeUpCapt", 1, 550, 10.2 );	//see where Vreg crosses UV
	groupgetresults( results, NUM_SITES);
	msScaleDataAll( 0.01, results, NUM_SITES ); // 10us per point
	msScaleDataAll( 22.0/2.3, results, NUM_SITES ); //scale for 2.2uF+0.1uF cap to 22uF
	msLogResultAll( DSIndex++, results );
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	apu12setcapload( VREG_APU_GP, APU12_FV, 15.5, APU12_30V, APU12_100MA, 1.5*Tramp( 15.5, 100, 2.3), APU12_PIN_TO_VI );
	mcuconnect( MCU_CHLOFF, "GROUP%d", VREG_APU_GP );
	apu12adcmode(VREG_APU_GP, APU12_ADC_OFF, 1 );

	dpinviset( "DIAG", DPIN_OFF, 3.3, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );
	cbitopen( C12_DIAGTOAPU_OR_DPIN_GP );
	if( product == A491071_5 || product == A491071_3 || product == A491071 )
		apu12set( RESETN_APU_GP, APU12_FV, DIG_HI, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	lwait( 1 MS );

	Test_Mode_Key();	// unlock the test mode registers

	if( product == A491071_5 || product == A491071_3 || product == A491071 )
	{
		custMap.Mask0.frame.fields.content = 0xFFF;	//mask all faults
		custMap.Mask1.frame.fields.content = 0xFFF; //mask all faults
		custMap.Mask2.frame.fields.content = 0xFFF; //mask all faults
		custMap.SOFault0.frame.fields.content = 0;	//do not stop on fault
		custMap.SOFault1.frame.fields.content = 0;	//do not stop on fault
		custMap.config7.bcom.THF = 0;
		custMap.config7.bcom.THR = 0;
		custMap.config8.bcom.IHF1 = 0;
		custMap.config8.bcom.IHR1 = 0;
		custMap.config9.bcom.IHF2 = 0;
		custMap.config9.bcom.IHR2 = 0;
		custMap.config10.bcom.TLF = 0;
		custMap.config10.bcom.TLR = 0;

		custMap.config6.b7.VLR = 0;
		
		serial.write( custMap.config6 );
		serial.write( custMap.Mask0 );
		serial.write( custMap.Mask1 );
		serial.write( custMap.Mask2 );
		serial.write( custMap.SOFault0 );
		serial.write( custMap.SOFault1 );
		serial.write( custMap.config7 );
		serial.write( custMap.config8 );
		serial.write( custMap.config9 );
		serial.write( custMap.config10 );
		
		serial.run();

		Disable_QnA_WD();

		//POK to GLA off
		cbitclose(	C44_CSBUFFERTOCS1_OR_CS2_CS3_GP,	//dpin to POK
					C6_DPINTOGXYDIV_OR_DIRECT_GP,		//dpin to GLA
					C9_DPINMUXTOGLB_OR_GLA_GLC_GP );
		cbitopen( C45_CSBUFFERTOCS2_OR_CS1_CS3_GP );

		apu12set( POK_APU_GP, APU12_OFF, DIG_HI, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
		dpinforce( "CSin", "1", DIG_HI, DIG_LO, MS_ALL );
		dpinforce( "LA", "1", DIG_HI, DIG_LO, MS_ALL );		//GLA should be on at this point

		dpinrcvset("CSin", DPIN_RCV_IO, 2.5, 0.5, MS_ALL );	
		dpinrcvset("GLx", DPIN_RCV_IO, 4.5, 0.5, MS_ALL );	
		qtmustart( QTMU_GP, "CSin", QTMU_RCVH, QTMU_NEG, 0, 100 , 0.0 );
		qtmustop( QTMU_GP, "GLx", QTMU_RCVH, QTMU_NEG, 0, 100 , 0.0 );
		qtmuarm	( QTMU_GP, "Auto", 1, QTMU_EDGE, QTMU_POS );
		lwait( 1 MS );

		dpinforce( "CSin", "0", DIG_HI, DIG_LO, MS_ALL );
		lwait( 1 MS );
		qtmumt( QTMU_GP, QTMU_READTIME, 500 );
		groupgetresults( results, NUM_SITES);
		msScaleDataAll( 1E-3, results, NUM_SITES );	//scale to us
		msLogResultAll( DSIndex++, results );
		if(fastBin()) return( msSiteStat( MS_ALL ) );

		dpinforce( "CSin", "1", DIG_HI, DIG_LO, MS_ALL );

		//Enable to GLA off
		
		dpinrcvset("Enable", DPIN_RCV_IO, 2.5, 0.5, MS_ALL );	
		dpinrcvset("GLx", DPIN_RCV_IO, 4.5, 0.5, MS_ALL );	
		qtmustart( QTMU_GP, "Enable", QTMU_RCVH, QTMU_NEG, 0, 100 , 0.0 );
		qtmustop( QTMU_GP, "GLx", QTMU_RCVH, QTMU_NEG, 0, 100 , 0.0 );
		qtmuarm	( QTMU_GP, "Auto", 1, QTMU_EDGE, QTMU_POS );
		lwait( 1 MS );

		dpinforce( "Enable", "0", DIG_HI, DIG_LO, MS_ALL );
		lwait( 1 MS );
		qtmumt( QTMU_GP, QTMU_READTIME, 500 );
		groupgetresults( results, NUM_SITES);
		msScaleDataAll( 1E-3, results, NUM_SITES );	//scale to us
		msLogResultAll( DSIndex++, results );
		if(fastBin()) return( msSiteStat( MS_ALL ) );

		//Enable Timeout

		custMap.SOFault0.b7.FEWD = 1;
		serial.write( custMap.SOFault0 );

		custMap.config6.b7.EWD = 1;	//turn on Enable Timout
		serial.write(custMap.config6);
		serial.run();

		dpinrcvset("Enable", DPIN_RCV_IO, 2.5, 0.5, MS_ALL );	
		dpinrcvset("GLx", DPIN_RCV_IO, 4.5, 0.5, MS_ALL );	
		qtmustart( QTMU_GP, "Enable", QTMU_RCVH, QTMU_POS, 0, 100 , 0.0 );
		qtmustop( QTMU_GP, "GLx", QTMU_RCVH, QTMU_NEG, 0, 100 , 0.0 );
		qtmuarm	( QTMU_GP, "Auto", 1, QTMU_EDGE, QTMU_POS );
		lwait( 5 MS );

		dpinforce( "Enable", "1", DIG_HI, DIG_LO, MS_ALL );
		lwait( 5 MS );
		qtmumt( QTMU_GP, QTMU_READTIME, 250000 , -1, -1, 1 );
		groupgetresults( results, NUM_SITES);
		msScaleDataAll( 1E-6, results, NUM_SITES );	//scale to ms
		msLogResultAll( DSIndex++, results );
		if(fastBin()) return( msSiteStat( MS_ALL ) );

		custMap.SOFault0.b7.FEWD = 0;
		serial.write( custMap.SOFault0 );
		custMap.config6.b7.EWD = 0;	//turn on Enable Timout
		serial.write(custMap.config6);
		serial.run();


		dpinforce( "Enable", "1", DIG_HI, DIG_LO, MS_ALL );

		cbitopen(	C44_CSBUFFERTOCS1_OR_CS2_CS3_GP,
					C6_DPINTOGXYDIV_OR_DIRECT_GP,
					C9_DPINMUXTOGLB_OR_GLA_GLC_GP );
		cbitclose( C45_CSBUFFERTOCS2_OR_CS1_CS3_GP );

	}

	qtmustart( DIG_QTMU_DIGQTMU_GP, "OFF", QTMU_RCVH, QTMU_NEG, 0, 100 , 0.0 );
	qtmustop( DIG_QTMU_DIGQTMU_GP, "OFF", QTMU_RCVH, QTMU_NEG, 0, 100 , 0.0 );
	qtmuarm	( DIG_QTMU_DIGQTMU_GP, "OFF", 1, QTMU_EDGE, QTMU_POS );
	qtmumode( QTMU_GP, QTMU_OFF, QTMU_ARMOUTOFF );

	sp100set(VBB_SPU_GP, SP_OFF, 0.0, SP_100V, SP_100MA );
	gpropenm(GPM_UP2_SPUB_GP);
	lwait (3 MS);

	apu12set(VBB_APU_GP, APU12_FV, 0.0, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );	// Spike Vbb neg, range change to 10mA
	gprclosem(GPM_UP2_APU_GP); 
	lwait (3 MS);

	apu12set(VBB_APU_GP, APU12_FV, VBB_NOM, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	lwait (1 MS);

	dpinviset( "GHx", DPIN_LOAD, DIG_HI*0.5, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Reference for SDO Buffer, 500 Ohm R pullup to Voltage source

	//if( (temperature == HOT) || (temperature == COLD) )
	//	setSPIDefaultSpeed();

	return( msSiteStat( MS_ALL ) );
} // END_ETS_PRGFLOW_FUNC
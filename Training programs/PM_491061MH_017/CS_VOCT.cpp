#include	"includes.h"

// Test Function: CS_VOCT
ETS_PRGFLOW_FUNC CS_VOCT( int DSIndex, LPCTSTR TestLabel )
{
	SetTestNumber( TestNmbr[DSIndex] );
	SetSubTestNumber( SubTestNmbr[DSIndex] );

	int	csamp, csp_apu_gp[3] = {CS1P_APU_GP, CS2P_APU_GP, CS3P_APU_GP },
		clock_channel[NUM_SITES] = { MCU_CH2, MCU_CH3, MCU_CH4, MCU_CH5 },
		psq_select[NUM_SITES] = { MCU_CLKPSQ0, MCU_CLKPSQ1, MCU_CLKPSQ2, MCU_CLKPSQ3 },
		APU_P_array[3] = { CS1P_APU_GP,		CS2P_APU_GP,		CS3P_APU_GP },
		APU_O_array[3]= { CS1O_APU_GP,		CS2O_APU_GP,		CS3O_APU_GP },
		APU_P_array_s[3][NUM_SITES] = {
							{ CS1P_APU_S1,		CS1P_APU_S2,		CS1P_APU_S3,		CS1P_APU_S4 },
							{ CS2P_APU_S1,		CS2P_APU_S2,		CS2P_APU_S3,		CS2P_APU_S4 },
							{ CS3P_APU_S1,		CS3P_APU_S2,		CS3P_APU_S3,		CS3P_APU_S4 }
						},
		APU_O_array_s[3][NUM_SITES] = {
							{ CS1O_APU_S1,		CS1O_APU_S2,		CS1O_APU_S3,		CS1O_APU_S4 },
							{ CS2O_APU_S1,		CS2O_APU_S2,		CS2O_APU_S3,		CS2O_APU_S4 },
							{ CS3O_APU_S1,		CS3O_APU_S2,		CS3O_APU_S3,		CS3O_APU_S4 }
						},
		site, num_fails;

	ACCUMULATOR_STR		OL1[NUM_SITES], OL2[NUM_SITES], OL3[NUM_SITES], OC1[NUM_SITES], OC2[NUM_SITES];
	DPIN_FAILSTR		FailData[5];
	RESULTS_STR			results[NUM_SITES];
	char *digital_pattern[3] = 	{ "OLandOC_CS1", "OLandOC_CS2", "OLandOC_CS3" };

	if( product == A491071_5 || product == A491071_3 || product == A491071 )			// No CS amps on the '107
		return( msSiteStat( MS_ALL ) );

	if( location == PROBETEST && probe_pass != PREBAKE )
		return( msSiteStat( MS_ALL ) );
//-------------------------------------------------------------------------------------------------------------
// Protect from previous function(s) that set the whereat and haven't cleared them yet while under development
apu12setwhereat( SDO_APU_GP , -1, -1, 0.0, APU12_BELOW_THRESH, -1, -1, 0.0, APU12_BELOW_THRESH );
//-------------------------------------------------------------------------------------------------------------

	////////////////////////////////////////////////////
	// On State Open Load and Over Current via CSamp
	////////////////////////////////////////////////////

	cbitopen( C38_CSXP_CSXM_DISC_OR_COMMON_GP  );
	cbitclose( C37_CSXPTOAPU_OR_DIV_GP );

	lwait( T_RELAY_BOTH );

	apu12set( CSPINPUTS_DRIVE_GP, APU12_FV, 0.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
	apu12set( OOR_APU_GP, APU12_FV, VOOR_MAX, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );

	custMap.config14.b6.S1G = custMap.config14.b6.S2G = custMap.config14.b6.S3G = 0;
	serial.write( custMap.config14 );
	serial.run();

	for( csamp = 0; csamp<3; csamp++ )
	{	
		apu12set( APU_P_array[csamp], APU12_FVAWG, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
		apu12awgselect( APU_P_array[csamp], OL_OC_AWG );
			
		apu12set( APU_O_array[csamp], APU12_FI, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
		apu12adcmode( APU_O_array[csamp], APU12_MV, 1 );

		FOR_EACH_SITE( site )
		{
			mcumode	(clock_channel[site], MCU_CLK, 2, psq_select[site], MCU_TRIGNORMAL, 0.0 );
			mcuconnect( clock_channel[site], "APU12_%d, APU12_%d", APU_P_array_s[csamp][site], APU_O_array_s[csamp][site]);
		}

		mcurun(MCU_NOANALOG, digital_pattern[csamp] );
	
		blockread( APU_O_array[csamp], 274 + 216 + 216 + 224 + 320 );
		namearray( OL_OC_CAPT_CSO, NAMEARRAY_APU12ADC, APU_O_array[csamp], 1 );
		
		//if( csamp == 0 )
		//	namearray( OL_OC_AWG, NAMEARRAY_APU12AWG, CS1P_APU_GP, 1 );	//only need to do this once

		apu12set( APU_P_array[csamp], APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );

		apu12set( APU_O_array[csamp], APU12_OFF, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
		apu12adcmode( APU_O_array[csamp], APU12_ADC_OFF, 1 );
		
		FOR_EACH_SITE( site )
		{
			mcumode( clock_channel[site], MCU_CLK, int(MASTER_CLOCK_FREQ_50MHZ / FREQ_100KHZ), MCU_CLKA, MCU_TRIGNORMAL, 0.0 );
			mcuconnect( MCU_CHLOFF, "APU12_%d, APU12_%d", APU_P_array_s[csamp][site], APU_O_array_s[csamp][site]);
		}

		FOR_EACH_SITE( site )
		{
			num_fails = dpingetfaildata( "SDO", FailData, 5, site );

			if( num_fails == 5 )
			{
				OL1[site].start = OL1[site].stop = 274 - FailData[0].loop_count;
				OL2[site].start = OL2[site].stop = 274 + 216 - FailData[1].loop_count;
				OL3[site].start = OL3[site].stop = 274 + 216 + 216 - FailData[2].loop_count;
				OC1[site].start = OC1[site].stop = 274 + 216 + 216 + 224 - FailData[3].loop_count;
				OC2[site].start = OC2[site].stop = 274 + 216 + 216 + 224 + 320 - FailData[4].loop_count;

			}
			else
			{
				OL1[site].start = OL1[site].start = 1;
				OL2[site].start = OL2[site].start = 1;
				OL3[site].start = OL3[site].start = 1;
				OC1[site].start = OC1[site].start = 1;
				OC2[site].start = OC2[site].start = 1;

			}
		}


			
		if( drv.Which_Plot(	PLOT_106_SENSE_AMPS) )
		{
			double	locationA[NUM_SITES][1], 
					locationB[NUM_SITES][1], 
					locationC[NUM_SITES][1],
					locationD[NUM_SITES][1],
					locationE[NUM_SITES][1];

			PLOT_ANNOT_STR	paStruct[NUM_SITES];
	 
			paStruct[0].color = 0; //Red
			paStruct[1].color = 3; //Yellow
			paStruct[2].color = 5; //White
			paStruct[3].color = 6; //Grey

			paStruct[0].lineType = paStruct[1].lineType = paStruct[2].lineType = paStruct[3].lineType = 1;

			sprintf_s( paStruct[0].lineText, 32, "|t Site 1");
			sprintf_s( paStruct[1].lineText, 32, "|H Site 2");
			sprintf_s( paStruct[2].lineText, 32, "|b Site 3");
			sprintf_s( paStruct[3].lineText, 32, "|h Site 4");
			
			 for( site =MS_SITE1; site<NUM_SITES;site++)
			 {
				if(msSiteStat(site))
				{
					locationA[site][0] = OL1[site].start;
					locationB[site][0] = OL2[site].start;
					locationC[site][0] = OL3[site].start;
					locationD[site][0] = OC1[site].start;
					locationE[site][0] = OC2[site].start;
				}
				else
				{
					locationA[site][0] = 1;
					locationB[site][0] = 274;
					locationC[site][0] = 274+216;
					locationD[site][0] = 274+216+216;
					locationE[site][0] = 274+216+216+224;
				}
			 }

			plotsetunits( OL_OC_CAPT_CSO,PLOT_SAMPLES, NULL );	//to get the annotation lines below, this has to be samples

			if( csamp == 0 )
				plotsettitles( "OL_OC_CAPT_CSO", "Open Load CS1", "Volts", "Samples" );
			else if( csamp == 1 )
				plotsettitles( "OL_OC_CAPT_CSO", "Open Load CS2", "Volts", "Samples" );
			else
				plotsettitles( "OL_OC_CAPT_CSO", "Open Load CS3", "Volts", "Samples" );
			
			plotsetannotation(OL_OC_CAPT_CSO, PLOT_VERTICAL_LINES, PLOT_ANNOTATE_ON, locationA[0], 1, &paStruct[0] );
			plotsetannotation(OL_OC_CAPT_CSO, PLOT_VERTICAL_LINES, PLOT_ANNOTATE_ON, locationA[1], 1, &paStruct[1] );
			plotsetannotation(OL_OC_CAPT_CSO, PLOT_VERTICAL_LINES, PLOT_ANNOTATE_ON, locationA[2], 1, &paStruct[2] );
			plotsetannotation(OL_OC_CAPT_CSO, PLOT_VERTICAL_LINES, PLOT_ANNOTATE_ON, locationA[3], 1, &paStruct[3] );

			plotsetannotation(OL_OC_CAPT_CSO, PLOT_VERTICAL_LINES, PLOT_ANNOTATE_ON, locationB[0], 1, &paStruct[0] );
			plotsetannotation(OL_OC_CAPT_CSO, PLOT_VERTICAL_LINES, PLOT_ANNOTATE_ON, locationB[1], 1, &paStruct[1] );
			plotsetannotation(OL_OC_CAPT_CSO, PLOT_VERTICAL_LINES, PLOT_ANNOTATE_ON, locationB[2], 1, &paStruct[2] );
			plotsetannotation(OL_OC_CAPT_CSO, PLOT_VERTICAL_LINES, PLOT_ANNOTATE_ON, locationB[3], 1, &paStruct[3] );

			plotsetannotation(OL_OC_CAPT_CSO, PLOT_VERTICAL_LINES, PLOT_ANNOTATE_ON, locationC[0], 1, &paStruct[0] );
			plotsetannotation(OL_OC_CAPT_CSO, PLOT_VERTICAL_LINES, PLOT_ANNOTATE_ON, locationC[1], 1, &paStruct[1] );
			plotsetannotation(OL_OC_CAPT_CSO, PLOT_VERTICAL_LINES, PLOT_ANNOTATE_ON, locationC[2], 1, &paStruct[2] );
			plotsetannotation(OL_OC_CAPT_CSO, PLOT_VERTICAL_LINES, PLOT_ANNOTATE_ON, locationC[3], 1, &paStruct[3] );

			plotsetannotation(OL_OC_CAPT_CSO, PLOT_VERTICAL_LINES, PLOT_ANNOTATE_ON, locationD[0], 1, &paStruct[0] );
			plotsetannotation(OL_OC_CAPT_CSO, PLOT_VERTICAL_LINES, PLOT_ANNOTATE_ON, locationD[1], 1, &paStruct[1] );
			plotsetannotation(OL_OC_CAPT_CSO, PLOT_VERTICAL_LINES, PLOT_ANNOTATE_ON, locationD[2], 1, &paStruct[2] );
			plotsetannotation(OL_OC_CAPT_CSO, PLOT_VERTICAL_LINES, PLOT_ANNOTATE_ON, locationD[3], 1, &paStruct[3] );

			plotsetannotation(OL_OC_CAPT_CSO, PLOT_VERTICAL_LINES, PLOT_ANNOTATE_ON, locationE[0], 1, &paStruct[0] );
			plotsetannotation(OL_OC_CAPT_CSO, PLOT_VERTICAL_LINES, PLOT_ANNOTATE_ON, locationE[1], 1, &paStruct[1] );
			plotsetannotation(OL_OC_CAPT_CSO, PLOT_VERTICAL_LINES, PLOT_ANNOTATE_ON, locationE[2], 1, &paStruct[2] );
			plotsetannotation(OL_OC_CAPT_CSO, PLOT_VERTICAL_LINES, PLOT_ANNOTATE_ON, locationE[3], 1, &paStruct[3] );

			plotoverlay( OL_OC_CAPT_CSO, SHOW_OVERLAY );

			plotsetannotation(OL_OC_CAPT_CSO, PLOT_VERTICAL_LINES, PLOT_ANNOTATE_CLEAR, locationA[0], 1, &paStruct[0] );
			plotsetannotation(OL_OC_CAPT_CSO, PLOT_VERTICAL_LINES, PLOT_ANNOTATE_CLEAR, locationA[1], 1, &paStruct[1] );
			plotsetannotation(OL_OC_CAPT_CSO, PLOT_VERTICAL_LINES, PLOT_ANNOTATE_CLEAR, locationA[2], 1, &paStruct[2] );
			plotsetannotation(OL_OC_CAPT_CSO, PLOT_VERTICAL_LINES, PLOT_ANNOTATE_CLEAR, locationA[3], 1, &paStruct[3] );

			plotsetannotation(OL_OC_CAPT_CSO, PLOT_VERTICAL_LINES, PLOT_ANNOTATE_CLEAR, locationB[0], 1, &paStruct[0] );
			plotsetannotation(OL_OC_CAPT_CSO, PLOT_VERTICAL_LINES, PLOT_ANNOTATE_CLEAR, locationB[1], 1, &paStruct[1] );
			plotsetannotation(OL_OC_CAPT_CSO, PLOT_VERTICAL_LINES, PLOT_ANNOTATE_CLEAR, locationB[2], 1, &paStruct[2] );
			plotsetannotation(OL_OC_CAPT_CSO, PLOT_VERTICAL_LINES, PLOT_ANNOTATE_CLEAR, locationB[3], 1, &paStruct[3] );

			plotsetannotation(OL_OC_CAPT_CSO, PLOT_VERTICAL_LINES, PLOT_ANNOTATE_CLEAR, locationC[0], 1, &paStruct[0] );
			plotsetannotation(OL_OC_CAPT_CSO, PLOT_VERTICAL_LINES, PLOT_ANNOTATE_CLEAR, locationC[1], 1, &paStruct[1] );
			plotsetannotation(OL_OC_CAPT_CSO, PLOT_VERTICAL_LINES, PLOT_ANNOTATE_CLEAR, locationC[2], 1, &paStruct[2] );
			plotsetannotation(OL_OC_CAPT_CSO, PLOT_VERTICAL_LINES, PLOT_ANNOTATE_CLEAR, locationC[3], 1, &paStruct[3] );

			plotsetannotation(OL_OC_CAPT_CSO, PLOT_VERTICAL_LINES, PLOT_ANNOTATE_CLEAR, locationD[0], 1, &paStruct[0] );
			plotsetannotation(OL_OC_CAPT_CSO, PLOT_VERTICAL_LINES, PLOT_ANNOTATE_CLEAR, locationD[1], 1, &paStruct[1] );
			plotsetannotation(OL_OC_CAPT_CSO, PLOT_VERTICAL_LINES, PLOT_ANNOTATE_CLEAR, locationD[2], 1, &paStruct[2] );
			plotsetannotation(OL_OC_CAPT_CSO, PLOT_VERTICAL_LINES, PLOT_ANNOTATE_CLEAR, locationD[3], 1, &paStruct[3] );

			plotsetannotation(OL_OC_CAPT_CSO, PLOT_VERTICAL_LINES, PLOT_ANNOTATE_CLEAR, locationE[0], 1, &paStruct[0] );
			plotsetannotation(OL_OC_CAPT_CSO, PLOT_VERTICAL_LINES, PLOT_ANNOTATE_CLEAR, locationE[1], 1, &paStruct[1] );
			plotsetannotation(OL_OC_CAPT_CSO, PLOT_VERTICAL_LINES, PLOT_ANNOTATE_CLEAR, locationE[2], 1, &paStruct[2] );
			plotsetannotation(OL_OC_CAPT_CSO, PLOT_VERTICAL_LINES, PLOT_ANNOTATE_CLEAR, locationE[3], 1, &paStruct[3] );	

			plotsettitles( "OL_OC_CAPT_CSO", NULL, NULL, NULL );
		}

		groupsetaccumulator( OL1, NUM_SITES );
		average( OL_OC_CAPT_CSO, USE_ACCUM, USE_ACCUM );
		groupgetresults( results, NUM_SITES );
		msScaleDataAll( 1E3, results, NUM_SITES );
		FOR_EACH_SITE( site )
		{
			results[site].value -= VOOS_value[site][1]*1e3;
		}
		msLogResultAll( DSIndex++, results );
		if(fastBin()) return( msSiteStat( MS_ALL ) );;

		groupsetaccumulator( OL2, NUM_SITES );
		average( OL_OC_CAPT_CSO, USE_ACCUM, USE_ACCUM );
		groupgetresults( results, NUM_SITES );
		msScaleDataAll( 1E3, results, NUM_SITES );
		FOR_EACH_SITE( site )
		{
			results[site].value -= VOOS_value[site][1]*1e3;
		}		msLogResultAll( DSIndex++, results );
		if(fastBin()) return( msSiteStat( MS_ALL ) );;

		groupsetaccumulator( OL3, NUM_SITES );
		average( OL_OC_CAPT_CSO, USE_ACCUM, USE_ACCUM );
		groupgetresults( results, NUM_SITES );
		msScaleDataAll( 1E3, results, NUM_SITES );
		FOR_EACH_SITE( site )
		{
			results[site].value -= VOOS_value[site][1]*1e3;
		}		msLogResultAll( DSIndex++, results );
		if(fastBin()) return( msSiteStat( MS_ALL ) );;

		groupsetaccumulator( OC1, NUM_SITES );
		average( OL_OC_CAPT_CSO, USE_ACCUM, USE_ACCUM );
		groupgetresults( results, NUM_SITES );
		FOR_EACH_SITE( site )
		{
			results[site].value -= (VOOS_value[site][1]/**1E-3*/);
		}		msLogResultAll( DSIndex++, results );
		if(fastBin()) return( msSiteStat( MS_ALL ) );;

		groupsetaccumulator( OC2, NUM_SITES );
		average( OL_OC_CAPT_CSO, USE_ACCUM, USE_ACCUM );
		groupgetresults( results, NUM_SITES );
		FOR_EACH_SITE( site )
		{
			results[site].value -= (VOOS_value[site][1]/**1E-3*/);
		}		msLogResultAll( DSIndex++, results );
		if(fastBin()) return( msSiteStat( MS_ALL ) );;

	}

	apu12set( CSPINPUTS_DRIVE_GP, APU12_OFF, 0.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
	apu12set( OOR_APU_GP, APU12_FV, VOOR_MIN, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	cbitclose( C38_CSXP_CSXM_DISC_OR_COMMON_GP  );
	cbitopen( C37_CSXPTOAPU_OR_DIV_GP );

	lwait( T_RELAY_BOTH );

return( msSiteStat( MS_ALL ) ); // Return w/status
	//not debugged yet

	///////////////////////////
	// Open Load Timeout
	///////////////////////////
	int	QTMU_GP = DIG_QTMU_DIGQTMU_GP;

	custMap.config5.b6.AOL = 1;	//enable open load
	serial.write(custMap.config6);

	tmMap.dtmux.b.tmux_sel = MON_OL1_ON;
	serial.write( tmMap.dtmux );

	serial.run();

	Disable_QnA_WD();

	dpinrcvset("LB", DPIN_RCV_IO, 2.5, 0.5, MS_ALL );	
	dpinrcvset("SDO", DPIN_RCV_IO, 2.5, 0.5, MS_ALL );	
	qtmustart( QTMU_GP, "LB", QTMU_RCVH, QTMU_POS, 0, 100 , 0.0 );
	qtmustop( QTMU_GP, "SDO", QTMU_RCVL, QTMU_POS, 0, 100 , 0.0 );
	qtmuarm	( QTMU_GP, "Auto", 1, QTMU_EDGE, QTMU_POS );
	lwait( 1 MS );

	//////////////////////////////////////
	//	                           H H H
	//	                           A B C
	//	                           |L|L|L
	//							   |A|B|C
	dpinforce("GATE_CONTROL_ALL", "100100", DIG_HI, DIG_LO, MS_ALL );	//enable 1 high side and 1 low side on different phases
	
	lwait( 1 MS );
	qtmumt( QTMU_GP, QTMU_READTIME, 500 );
	groupgetresults( results, NUM_SITES);
	msScaleDataAll( 1E-6, results, NUM_SITES );	//scale to ms
	//msLogResultAll( DSIndex++, results );
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	//////////////////////////////////////
	//	                           H H H
	//	                           A B C
	//	                           |L|L|L
	//							   |A|B|C
	dpinforce("GATE_CONTROL_ALL", "------", DIG_HI, DIG_LO, MS_ALL );

	custMap.config5.b6.AOL = 0;	//make sure it is off
	serial.write(custMap.config6);
	serial.run();

	dpinrcvset("STRn", DPIN_OFF, 2.5, 0.5, MS_ALL );	
	dpinrcvset("SDO", DPIN_OFF, 2.5, 0.5, MS_ALL );	
	qtmustart( QTMU_GP, "OFF", QTMU_RCVH, QTMU_POS, 0, 100 , 0.0 );
	qtmustop( QTMU_GP, "OFF", QTMU_RCVL, QTMU_POS, 0, 100 , 0.0 );
	qtmuarm	( QTMU_GP, "OFF", 1, QTMU_EDGE, QTMU_POS );


    return( msSiteStat( MS_ALL ) ); // Return w/status
} // END_ETS_PRGFLOW_FUNC

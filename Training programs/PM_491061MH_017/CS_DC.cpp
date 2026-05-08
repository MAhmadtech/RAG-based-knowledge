#include	"includes.h"

void	meas_calibration_time( int &DSIndex, char *data_name );

void	SenseAmpOffsetCalibrationTime( int &DSIndex );
void initializeResultsStructure(RESULTS_STR* results );

// Sense Amp offset calibration time
#define		CSENSE1_OFFSET_CAP				"CS1OffCalCap"
#define		CSENSE2_OFFSET_CAP				"CS2OffCalCap"
#define		CSENSE3_OFFSET_CAP				"CS3OffCalCap"

#define		CSENSE_OFFSET_CAP_100uS_PTS		500
#define		CSENSE_OFFSET_CAP_FINAL_PTS		50
#define		CSENSE_OFFSET_CAP_PTS			CSENSE_OFFSET_CAP_100uS_PTS+CSENSE_OFFSET_CAP_FINAL_PTS

// Test Function: CS_DC
ETS_PRGFLOW_FUNC CS_DC( int DSIndex, LPCTSTR TestLabel )
{

	SetTestNumber( TestNmbr[DSIndex] );
	SetSubTestNumber( SubTestNmbr[DSIndex] );

	if( location == PROBETEST && probe_pass != PREBAKE 
			|| product == A491071_5 || product == A491071_3 || product == A491071 )				// No CS amps on the '107
		return( msSiteStat( MS_ALL ) );

	RESULTS_STR	results[NUM_SITES],
				results_CS0[NUM_SITES*3],
				ibiasmrslts[NUM_SITES*3],
				ibiasprslts[NUM_SITES*3],
				csamp_reslts[4][NUM_SITES],
				vout_1[NUM_SITES],
				vout_2[NUM_SITES],
				vin_1[NUM_SITES],
				vin_2[NUM_SITES],
				VOOS_offset[2][NUM_SITES],
				CSgain[3][2][NUM_SITES];	// CS Amplifier X common mode voltage X site

	ACCUMULATOR_STR	accum_apu[NUM_SITES*3];

	int		site,
			sag,
			sao,
			vcsm_step,
			i,
			levels,
			csamp,
			CSxP_APU[] = {	CS1P_APU_GP,		//APU	12
							CS2P_APU_GP,		//		15
							CS3P_APU_GP	},		//		19
			CSxM_APU[] = {	CS1M_APU_GP,		//		13
							CS2M_APU_GP,		//		17
							CS3M_APU_GP	},		//		20
			QMS2_GP = CS1O_QMS_GP,
			QMS0_GP = CS1P_QMS_GP,
			commonModeLevel;

	static const double
			ibias_V[] =				 { -1.8, -1.5, -1, -0.5,  2.0 },
			gain[] =				 { 7.5, 10, 12.5, 15, 17.5, 20, 22.5, 25 },
			csm_cmrr_step[2] =		 { 0.0, 1.0 };

	double	default_gain = 12.5,
			VOOR_level[2] =			 { VOOR_MIN, VOOR_MAX },
			acm[3],
			cmrr[3],
			vid_1,
			vid_2,
			gain_calc[NUM_SITES][3],
			gain_7p5[NUM_SITES][3],
			gain_20[NUM_SITES][3],
			vid,
			gain_error,
			commonModeVoltage[] =	{ -1.8, -1.5, -1, -0.5, 2.0, 0.0 },
			VioFromHot;

	const int testNumber = 200,
				subtestOffset = 1,
				subtestIncrement = 3;

	int subTest, numberCommonModeLevels;


	////////////////////////////////////////////
	//	Power up
	////////////////////////////////////////////
	if( product == A491061 )
		dpinforce( "Enable", "1", DIG_HI, DIG_LO, MS_ALL );
	
	alarmset( ALARM_OVERRANGE, OFF );
	
	//cbitopen( C16_SDOTODPIN_OR_BUFFER_USRBIT_S4 );	//remove buffer from SDO
	//cbitclose( C48_SDODISC_OR_QMS_USRBIT_S4, C34_QMSDISC_OR_SDO_USRBIT_S4, C39_CSXDISC_OR_SNUBBER_USRBIT_S4,  //connect QMS to SDO
	//			C38_CSXP_CSXM_DISC_OR_COMMON_USRBIT_S4 );
	//lwait (2 MSEC);

	//custMap.config14.b6.S1G = custMap.config14.b6.S2G = custMap.config14.b6.S3G = 2; //gain of 12.5
	//serial.write( custMap.config14 );

	//tmMap.ext_test1.b.tm_cs_atb = 0x7;		// current-sense analog test-bus = 111b
	//tmMap.ext_test1.b.tm_en_atb = true;
	//serial.write( tmMap.ext_test1 );
	//serial.run();

	//qmsset(QMS0_GP, QMS_2V, QMS_10KHZ );
	//qmspedestal( QMS0_GP, QMS_PED_ON, 1.9, QMS_0p9X );	//-0.1V to 3.9V Range of QMS
	////measure OOS for each VOOR level
	//for( sao=0; sao<2; sao++ )
	//{
	//	apu12set( OOR_APU_GP, APU12_FV, VOOR_level[sao], APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	//	lwait (20 MSEC);
	//	qmsmv( QMS0_GP, QMS_OFFSET12, 126, 5 );
	//	groupgetresults( VOOS_offset[sao], NUM_SITES );	//store for later
	//}

	//tmMap.ext_test1.b.tm_cs_atb = 0x0;
	//tmMap.ext_test1.b.tm_en_atb = false;
	//serial.write( tmMap.dtmux );
	//serial.run();

	//cbitclose( C16_SDOTODPIN_OR_BUFFER_USRBIT_S4 );	//remove buffer from SDO
	//cbitopen( C48_SDODISC_OR_QMS_USRBIT_S4, C34_QMSDISC_OR_SDO_USRBIT_S4 ); //connect QMS to SDO
	//
	//qmspedestal( QMS0_GP, QMS_PED_OFF, 1.9, QMS_0p9X );	//-0.1V to 3.9V Range of QMS
	//qmsset(QMS0_GP, QMS_OFF, QMS_10KHZ );

	//lwait (2 MSEC);

	groupgetresults( VOOS_offset[0], NUM_SITES );	//store for later
	groupgetresults( VOOS_offset[1], NUM_SITES );	//store for later

	FOR_EACH_SITE( site )
	{
			VOOS_offset[0][site].value = VOOS_value[site][0]/**1E-3*/;
			VOOS_offset[1][site].value = VOOS_value[site][1]/**1E-3*/;
	}
	
	gprclosek( GPK_QMS0TOGNDORDIFF_GP );	//float QMS0
	qmsset(QMS2_GP, QMS_5V, QMS_10KHZ );
	qmsset(QMS0_GP, QMS_0p5V, QMS_10KHZ );

	cbitclose( C38_CSXP_CSXM_DISC_OR_COMMON_USRBIT_S4 ); // Short CS amplifier inputs together.
	cbitopen( C60_GNDDISC_OR_CSXM_GP ); // Disconnect inputs from ground so they can be driven with APU.

	subTest = subtestOffset;

	numberCommonModeLevels = sizeof(commonModeVoltage) / sizeof(commonModeVoltage[0]);

	for( sao=0; sao<2; sao++ )
	{
		for( csamp=0; csamp<3; csamp++ )
		{
			switch( csamp )
			{
				case 0:
					cbitopen( C30_QMSTOMUX_OR_CS2_USRBIT_S4, C33_QMSTOMUX_OR_CS2O_CS3O_USRBIT_S4 );
					cbitclose( C31_QMSTOMUX_OR_CS1_USRBIT_S4, C35_QMSDISC_CS2_OR_CS1_CS3_USRBIT_S4 );	//QMS 0 to CS1M\P, QMS 2 to CS1O
					break;
			
				case 1:
					cbitopen( C31_QMSTOMUX_OR_CS1_USRBIT_S4, C35_QMSDISC_CS2_OR_CS1_CS3_USRBIT_S4 );
					cbitclose( C30_QMSTOMUX_OR_CS2_USRBIT_S4, C33_QMSTOMUX_OR_CS2O_CS3O_USRBIT_S4 );		//QMS 0 to CS2M\P, QMS 2 to CS2O
					break;

				case 2:
					cbitopen( C30_QMSTOMUX_OR_CS2_USRBIT_S4 );
					cbitclose( C29_QMSTOMUX_OR_CS3_USRBIT_S4, C33_QMSTOMUX_OR_CS2O_CS3O_USRBIT_S4, C35_QMSDISC_CS2_OR_CS1_CS3_USRBIT_S4 );	//QMS 0 to CS3M\P, QMS 2 to CS3O
					break;
			}
			lwait (3 MS);
			
			apu12set( OOR_APU_GP, APU12_FV, VOOR_level[sao], APU12_10V, APU12_100MA, APU12_PIN_TO_VI );

			for( commonModeLevel = 0; commonModeLevel < numberCommonModeLevels; commonModeLevel++ )
			{
				apu12set(CSxP_APU[csamp], APU12_FV, commonModeVoltage[commonModeLevel], APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
				lwait( 4 MSEC );

				tmMap.fscal.b.tm_cst_force = 0x7 /*111*/;
				tmMap.fscal.b.tm_cst_force_val = 0;
				serial.write( tmMap.fscal );
				serial.run();

				lwait( 5 MS );
				
				qmsmv( QMS2_GP, QMS_HIPREC, 126, 5 );	//126, 5
				groupgetresults(results, NUM_SITES);		//uncal'ed

				FOR_EACH_SITE( site )
				{
					results[site].value = ((results[site].value - VOOS_offset[sao][site].value) / default_gain)*1E3;	//mV

				}
				msLogResultAll( DSIndex++, results );
				if(fastBin()) return( msSiteStat( MS_ALL ) ); 
				 
				tmMap.fscal.b.tm_cst_force = 0;
				tmMap.fscal.b.tm_cst_force_val = 0;
				serial.write( tmMap.fscal );
				serial.run();

				if( csamp == 0 )
				{
					custMap.config13.b6.S1C = 0;
					serial.write( custMap.config13 );
					custMap.config13.b6.S1C = 1;
					serial.write( custMap.config13 );
				}
				else if( csamp == 1 )
				{
					custMap.config13.b6.S2C = 0;
					serial.write( custMap.config13 );
					custMap.config13.b6.S2C = 1;
					serial.write( custMap.config13 );
				}
				else
				{
					custMap.config13.b6.S3C = 0;
					serial.write( custMap.config13 );
					custMap.config13.b6.S3C = 1;
					serial.write( custMap.config13 );
				}
				serial.run();
				lwait( 5 MS );
				
				qmsmv( QMS2_GP, QMS_HIPREC, 126, 5 );	//126, 5
				groupgetresults(results, NUM_SITES);		//cal'ed
				
				FOR_EACH_SITE( site )
				{
					results[site].value = ((results[site].value - VOOS_offset[sao][site].value) / default_gain)*1E3;	//mV

				}
				msLogResultAll( DSIndex++, results );
				SetSubTestNumber( SubTestNmbr[DSIndex] );
				if(fastBin()) return( msSiteStat( MS_ALL ) ); 
				
				// JAA: Added for vio drift over temperature.
				if (temperature == COLD)
				{
					FOR_EACH_SITE( site )
					{
						tdc.SelectDUTData(part_data[site].probe_lot_number, part_data[site].probe_wafer_number, part_data[site].probe_x_loc, part_data[site].probe_y_loc );
						VioFromHot =  tdc.GetDUTData(testNumber, subTest );
						msLogResult( site, DSIndex, (results[site].value - VioFromHot)*1E3/194.0);	// Convert to uV and divide by temperature difference (194 deg.)
					}
					subTest += subtestIncrement;
				}
				DSIndex++;
				SetSubTestNumber( SubTestNmbr[DSIndex] );
			}
		}
	}

	cbitopen( C29_QMSTOMUX_OR_CS3_USRBIT_S4, C35_QMSDISC_CS2_OR_CS1_CS3_USRBIT_S4, C38_CSXP_CSXM_DISC_OR_COMMON_USRBIT_S4);
	apu12set( OOR_APU_GP, APU12_FV, VOOR_level[0], APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	lwait( 1 MS );

	custMap.config5.bcom.CPM = 3;		// Disable charge pump while performing gain tests.
	serial.write( custMap.config5 );
	serial.run();

	qmsset(QMS2_GP, QMS_10V, QMS_10KHZ );	// Forcing common mode from APU causes oscillation. Need to increase range in order to avoid alarms.

	cbitopen( C38_CSXP_CSXM_DISC_OR_COMMON_USRBIT_S4 );
	cbitclose( C39_CSXDISC_OR_SNUBBER_USRBIT_S4 );//Filter cap between sense amp inputs
	for( csamp = 0; csamp<3; csamp++ )
		apu12set(CSxM_APU[csamp], APU12_FV, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );

	for( csamp = 0; csamp<3; csamp++ )
	{
		for( sag = 0; sag< 8; sag++) 
		{

			switch( csamp )
			{
				case 0:
					cbitopen(	C30_QMSTOMUX_OR_CS2_USRBIT_S4, C38_CSXP_CSXM_DISC_OR_COMMON_USRBIT_S4, C33_QMSTOMUX_OR_CS2O_CS3O_USRBIT_S4 );	//open short between CSM and CSP
					cbitclose( C31_QMSTOMUX_OR_CS1_USRBIT_S4, C35_QMSDISC_CS2_OR_CS1_CS3_USRBIT_S4 );	//QMS 0 to CS1M\P, QMS 2 to CS1O
					break;
			
				case 1:
					cbitopen( C31_QMSTOMUX_OR_CS1_USRBIT_S4, C35_QMSDISC_CS2_OR_CS1_CS3_USRBIT_S4, C38_CSXP_CSXM_DISC_OR_COMMON_USRBIT_S4 );
					cbitclose( C30_QMSTOMUX_OR_CS2_USRBIT_S4, C33_QMSTOMUX_OR_CS2O_CS3O_USRBIT_S4 );		//QMS 0 to CS2M\P, QMS 2 to CS2O
					break;
				case 2:
					cbitopen( C30_QMSTOMUX_OR_CS2_USRBIT_S4, C38_CSXP_CSXM_DISC_OR_COMMON_USRBIT_S4 );
					cbitclose( C33_QMSTOMUX_OR_CS2O_CS3O_USRBIT_S4, C29_QMSTOMUX_OR_CS3_USRBIT_S4, C35_QMSDISC_CS2_OR_CS1_CS3_USRBIT_S4 );	//QMS 0 to CS3M\P, QMS 2 to CS3O
					break;
			}
			custMap.config14.b6.S1G = custMap.config14.b6.S2G = custMap.config14.b6.S3G = sag;
			serial.write( custMap.config14 );
			serial.run();

			lwait( 2 MS );
			//vid_1 = (1 - VOOS_offset[0][site].value)/gain[sag];	//voltage to get 1V on output
			//vid_2 = (2 - VOOS_offset[0][site].value)/gain[sag];	//voltage to get 2V on output

			for( commonModeLevel = 0; commonModeLevel < numberCommonModeLevels; commonModeLevel++ )
			{

				if (sag == 0)	// Gain of 7.5
						if (commonModeLevel == 1)
							initializeResultsStructure( CSgain[csamp][0] );	// Common mode voltage of -1.5
						else if (commonModeLevel == 4)
							initializeResultsStructure( CSgain[csamp][1] ); // Common mode voltage of 2.0

				FOR_EACH_SITE(site)
				{
					accum_apu[site].value1 = commonModeVoltage[commonModeLevel] + (1 - VOOS_offset[0][site].value)/gain[sag];	//voltage to get 1V on output
				}
				groupsetaccumulator( accum_apu, NUM_SITES );

				apu12set(CSxM_APU[csamp], APU12_FV, commonModeVoltage[commonModeLevel], APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
				apu12set(CSxP_APU[csamp], APU12_FV, USE_ACCUM, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
				lwait( 4 MS );
				
				qmsmv( QMS2_GP, QMS_HIPREC, 244 /*252*/, 5 );
				groupgetresults(vout_1, NUM_SITES);
				
				qmsmv( QMS0_GP, QMS_HIPREC, 244 /*252*/, 5 );
				groupgetresults(vin_1, NUM_SITES);
						
				FOR_EACH_SITE(site)
				{
					accum_apu[site].value1 = commonModeVoltage[commonModeLevel] + (2 - VOOS_offset[0][site].value)/gain[sag];	//voltage to get 2V on output
				}
				groupsetaccumulator( accum_apu, NUM_SITES );

				apu12set(CSxP_APU[csamp], APU12_FV, USE_ACCUM, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
				lwait( 4 MS );
				
				qmsmv( QMS2_GP, QMS_HIPREC, 244 /*252*/, 5 );
				groupgetresults(vout_2, NUM_SITES);
				
				qmsmv( QMS0_GP, QMS_HIPREC, 244 /*252*/, 5 );
				groupgetresults(vin_2, NUM_SITES);

				apu12set(CSxP_APU[csamp], APU12_FV, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );	//setup for simulations
			
				FOR_EACH_SITE( site )
				{
					vid_1 = (1 - VOOS_offset[0][site].value)/gain[sag];	//differential voltage to get 1V on output
					vid_2 = (2 - VOOS_offset[0][site].value)/gain[sag];	//differential voltage to get 2V on output

					gain_calc[site][csamp] = ( vout_2[site].value - vout_1[site].value ) / ( vin_2[site].value - vin_1[site].value );	

					msLogResult( site, DSIndex, gain_calc[site][csamp] );
					
					gain_error = ((gain_calc[site][csamp]-gain[sag])/gain[sag])*100;	//percent of ideal
					
					msLogResult( site, DSIndex+1, gain_error );

					if( sag == 0 )
					{
						gain_7p5[site][csamp] = gain_calc[site][csamp];
						if (commonModeLevel == 1)
							CSgain[csamp][0][site].value = gain_calc[site][csamp];	// Store for gain drift calculation later
						else if (commonModeLevel == 4)
							CSgain[csamp][1][site].value = gain_calc[site][csamp];	// Store for gain drift calculation later
					}
					else if( sag == 5 )
						gain_20[site][csamp] = gain_calc[site][csamp];
				}
				DSIndex+=2;
				SetSubTestNumber( SubTestNmbr[DSIndex] );
				if(fastBin()) return( msSiteStat( MS_ALL ) ); 

			}
	
			apu12set(CSxP_APU[csamp], APU12_FV, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
			apu12set(CSxM_APU[csamp], APU12_FV, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );

//			cbitclose(	C38_CSXP_CSXM_DISC_OR_COMMON_USRBIT_S4 );	// short between CSM and CSP
			cbitopen( C29_QMSTOMUX_OR_CS3_USRBIT_S4, C35_QMSDISC_CS2_OR_CS1_CS3_USRBIT_S4, C33_QMSTOMUX_OR_CS2O_CS3O_USRBIT_S4 );	//QMS 0 to CS3M\P, QMS 2 to CS3O
		}
	}

	for (csamp = 0; csamp < 3; csamp++ )
	{
		apu12set(CSxP_APU[csamp], APU12_OFF, vid_1, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );	//setup for simulations
		apu12set(CSxM_APU[csamp], APU12_OFF, 0.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
	}
	cbitopen( C39_CSXDISC_OR_SNUBBER_USRBIT_S4 );//Filter cap between sense amp inputs	

	qmsset(QMS2_GP, QMS_5V, QMS_10KHZ );	// Return to previous condition.

	custMap.config5.bcom.CPM = 0;		// Charge pump back to default.
	serial.write( custMap.config5 );
	serial.run();

	////////////////////////////////////////////////////////////
	//	ibias
	////////////////////////////////////////////////////////////
	cbitopen(	C38_CSXP_CSXM_DISC_OR_COMMON_USRBIT_S4, // short between CSM and CSP
				C60_GNDDISC_OR_CSXM_USRBIT_S4 );		// CSM to Ground

	numberCommonModeLevels = sizeof(ibias_V) / sizeof(ibias_V[0]);
	for( levels = 0; levels<numberCommonModeLevels; levels++ )
	{
		apu12set(CSMINPUTS_DRIVE_GP, APU12_FV, ibias_V[levels], APU12_3p6V, APU12_100UA, APU12_PIN_TO_VI );
		apu12set(CSPINPUTS_DRIVE_GP, APU12_FV, ibias_V[levels], APU12_3p6V, APU12_100UA, APU12_PIN_TO_VI );
		lwait (1 MSEC);
		apu12mi( CSPINPUTS_DRIVE_GP, APU12_MI_1X, 84,11 );
		groupgetresults(ibiasprslts, NUM_SITES*3);
		msScaleDataAll( 1000, ibiasprslts, NUM_SITES*3 );//ibiasp

		for( i=0; i<3; i++ )
			msLogResultAll(DSIndex++, ibiasprslts, NUM_SITES*3, i, 3 );
		if(fastBin()) return( msSiteStat( MS_ALL ) );
	
		apu12mi( CSMINPUTS_DRIVE_GP, APU12_MI_1X, 84,11 );//ibiasm with lo gain low offset programmed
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
	apu12set(CSMINPUTS_DRIVE_GP, APU12_OFF, ibias_V[levels], APU12_3p6V, APU12_100UA, APU12_PIN_TO_VI );
	lwait (1 MS );
	cbitclose(	C60_GNDDISC_OR_CSXM_USRBIT_S4 );		// CSM to Ground


	////////////////////////////////////////////////////
	// Output sink DC
	////////////////////////////////////////////////////
	apu12set( OOR_APU_GP, APU12_FV, VOOR_level[1], APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	custMap.config14.b6.S1G = custMap.config14.b6.S2G = custMap.config14.b6.S3G = 2;	//default value
	serial.write( custMap.config14 );
	serial.run();

	apu12set(CSMINPUTS_DRIVE_GP, APU12_FV, 0, APU12_3p6V, APU12_100UA, APU12_PIN_TO_VI );
	apu12set(CSPINPUTS_DRIVE_GP, APU12_FV, 0.0, APU12_3p6V, APU12_100UA, APU12_PIN_TO_VI );

	apu12set(CSO_OUTPUTS_GP, APU12_FI, -0.01, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	lwait( 5 MSEC);
	
	apu12mv( CSO_OUTPUTS_GP, 21, 10 );
	groupgetresults(results_CS0,NUM_SITES*3);

	FOR_EACH_SITE( site )
	{
		for(i=0; i<3; i++ )
		{
			if( results_CS0[site*3+i].value > 0 && results_CS0[site*3+i].value < 5.5 )
				accum_apu[site*3+i].value1 = results_CS0[site*3+i].value + 0.01;	//force 10mV more than output
			else
				accum_apu[site].value1 = 0.0;
		}
	}
	groupsetaccumulator( accum_apu, NUM_SITES*3 );

	apu12set(CSO_OUTPUTS_GP, APU12_FV, USE_ACCUM, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );

	lwait( 1 MSEC);
	apu12mi(CSO_OUTPUTS_GP,APU12_MI_1X,21, 10 );
	groupgetresults(results_CS0,NUM_SITES*3);
	msScaleDataAll(1E3, results_CS0, NUM_SITES*3);
	for(i=0; i<3; i++ )
		msLogResultAll(DSIndex++, results_CS0, NUM_SITES*3, i, 3);
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	////////////////////////////////////////////////////
	// Output sink DC (boosted)
	////////////////////////////////////////////////////
	vid = (1.5 - VOOR_level[1]/2)/gain[1];
	
	apu12set(CSMINPUTS_DRIVE_GP, APU12_FV, 0.0, APU12_3p6V, APU12_100UA, APU12_PIN_TO_VI );
	apu12set(CSPINPUTS_DRIVE_GP, APU12_FV, vid, APU12_3p6V, APU12_100UA, APU12_PIN_TO_VI );

	apu12set(CSO_OUTPUTS_GP, APU12_FV, 2.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );

	lwait( 1 MSEC);
	apu12mi(CSO_OUTPUTS_GP,APU12_MI_1X,21, 10 );
	groupgetresults(results_CS0,NUM_SITES*3);
	for(i=0; i<3; i++ )
		msLogResultAll(DSIndex++, results_CS0, NUM_SITES*3, i, 3);
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	////////////////////////////////////////////////////
	// Output source DC
	////////////////////////////////////////////////////
	
	apu12set(CSO_OUTPUTS_GP, APU12_FV, 1.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );

	lwait( 1 MSEC);
	apu12mi(CSO_OUTPUTS_GP,APU12_MI_1X,21, 10 );
	groupgetresults(results_CS0,NUM_SITES*3);
	for(i=0; i<3; i++ )
		msLogResultAll(DSIndex++, results_CS0, NUM_SITES*3, i, 3);	
	if(fastBin()) return( msSiteStat( MS_ALL ) );
	
	////////////////////////////////////////////////////
	// VOH \ VOL
	////////////////////////////////////////////////////
	VOOR_level[0] = VOOR_NOM;
	for( sao=1; sao>=0; sao-- )
	{
		apu12set( OOR_APU_GP, APU12_FV, VOOR_level[sao], APU12_10V, APU12_100MA, APU12_PIN_TO_VI );

		////////////////////////////////////////////////////
		// VOH 
		////////////////////////////////////////////////////
		apu12set(CSO_OUTPUTS_GP, APU12_FI, -0.1, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );

		apu12set(CSMINPUTS_DRIVE_GP, APU12_FV, 0.0, APU12_3p6V, APU12_100UA, APU12_PIN_TO_VI );
		apu12set(CSPINPUTS_DRIVE_GP, APU12_FV, 1.0, APU12_3p6V, APU12_100UA, APU12_PIN_TO_VI );

		lwait( 1 MSEC);
		apu12mv( CSO_OUTPUTS_GP, 21, 10);
		groupgetresults(results_CS0,NUM_SITES*3);
		for(i=0; i<3; i++ )
			msLogResultAll(DSIndex++, results_CS0, NUM_SITES*3, i, 3);	
		if(fastBin()) return( msSiteStat( MS_ALL ) );

		////////////////////////////////////////////////////
		// VOL
		////////////////////////////////////////////////////
		apu12set(CSO_OUTPUTS_GP, APU12_FI, 0.1, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );

		apu12set(CSMINPUTS_DRIVE_GP, APU12_FV, 0.0, APU12_3p6V, APU12_100UA, APU12_PIN_TO_VI );
		apu12set(CSPINPUTS_DRIVE_GP, APU12_FV, -1.0, APU12_3p6V, APU12_100UA, APU12_PIN_TO_VI );

		lwait( 1 MSEC);
		apu12mv( CSO_OUTPUTS_GP, 21, 10);
		groupgetresults(results_CS0,NUM_SITES*3);
		for(i=0; i<3; i++ )
			msLogResultAll(DSIndex++, results_CS0, NUM_SITES*3, i, 3);
		if(fastBin()) return( msSiteStat( MS_ALL ) );

		apu12set(CSO_OUTPUTS_GP, APU12_OFF, 0.1, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );

		apu12set(CSMINPUTS_DRIVE_GP, APU12_FV, 0.0, APU12_3p6V, APU12_100UA, APU12_PIN_TO_VI );
		apu12set(CSPINPUTS_DRIVE_GP, APU12_FV, 0.0, APU12_3p6V, APU12_100UA, APU12_PIN_TO_VI );
	}
	VOOR_level[0] = VOOR_MIN;

	////////////////////////////////////////////////////
	// CMRR
	////////////////////////////////////////////////////
	apu12set(CSPINPUTS_DRIVE_GP, APU12_OFF, 0.0, APU12_3p6V, APU12_100UA, APU12_PIN_TO_VI );
	cbitclose( C38_CSXP_CSXM_DISC_OR_COMMON_USRBIT_S4 );	//short M and P together and use M to drive both
	cbitopen( C60_GNDDISC_OR_CSXM_USRBIT_S4 );

	// Perform CMRR and PSRR measurements at gain of 20
	custMap.config14.b6.S1G = custMap.config14.b6.S2G = custMap.config14.b6.S3G = 5;
	serial.write( custMap.config14 );
	serial.run();

	for( sao=0; sao<2; sao++)
	{
		apu12set( OOR_APU_GP, APU12_FV, VOOR_level[sao], APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
		cbitopen( C33_QMSTOMUX_OR_CS2O_CS3O_USRBIT_S4 );

		for(csamp=0; csamp<3; csamp++)
		{	
			switch( csamp )
			{
				case 0:
					cbitclose( C35_QMSDISC_CS2_OR_CS1_CS3_USRBIT_S4 );	// QMS 2 to CS1O
					break;
		
				case 1:
					cbitopen( C35_QMSDISC_CS2_OR_CS1_CS3_USRBIT_S4 );
					cbitclose( C33_QMSTOMUX_OR_CS2O_CS3O_USRBIT_S4 );	// QMS 2 to CS2O
					break;
				case 2:
					cbitclose( C35_QMSDISC_CS2_OR_CS1_CS3_USRBIT_S4 );	// QMS 2 to CS3O
					break;
			}	

			for(vcsm_step =0; vcsm_step<2; vcsm_step++)
			{				
				apu12set(CSxM_APU[csamp], APU12_FV, csm_cmrr_step[vcsm_step], APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
				lwait(2 MSEC);
				qmsmv( QMS2_GP, QMS_PREC, 126, 5 );
				groupgetresults(csamp_reslts[vcsm_step], NUM_SITES);
			}

			if(fastBin()) return( msSiteStat( MS_ALL ) );
		
			FOR_EACH_SITE(site )
			{
				acm[csamp]=(csamp_reslts[0][site].value-csamp_reslts[1][site].value)/csm_cmrr_step[1];
				msLogResult( site, DSIndex,		csamp_reslts[0][site].value);
				msLogResult( site, DSIndex+1,	csamp_reslts[1][site].value);
				msLogResult( site, DSIndex+2,	acm[csamp]*1000 );	//datalog as mV/V
				if(fabs(acm[csamp]/gain_20[site][csamp])<1e-6)
					acm[csamp]=gain_20[site][csamp]*1e-6;
				//			-20Log10( Ad / Acm * 0.2)		// Ad = differential gain, Acm = common mode gain, csm_cmrr_step[1] = VCM step size (1.0V)
				cmrr[csamp]=20.0*log10(gain_20[site][csamp]/fabs(acm[csamp])*csm_cmrr_step[1]);
				msLogResult( site, DSIndex+3,	cmrr[csamp]);
			}
			DSIndex+=4;
			if(fastBin()) return( msSiteStat( MS_ALL ) );
		}
	}
	apu12set( OOR_APU_GP, APU12_FV, VOOR_MIN, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	apu12set(CSMINPUTS_DRIVE_GP, APU12_OFF, 0.0, APU12_3p6V, APU12_100UA, APU12_PIN_TO_VI );
	cbitopen( C35_QMSDISC_CS2_OR_CS1_CS3_USRBIT_S4 );
	cbitclose( C60_GNDDISC_OR_CSXM_USRBIT_S4 );

	////////////////////////////////////////////////////
	// PSRR
	////////////////////////////////////////////////////
	for(csamp=0; csamp<3; csamp++)
	{	
		cbitopen( C33_QMSTOMUX_OR_CS2O_CS3O_USRBIT_S4 );
		switch( csamp )
		{
			case 0:
				cbitclose( C35_QMSDISC_CS2_OR_CS1_CS3_USRBIT_S4 );	// QMS 2 to CS1O
				break;
	
			case 1:
				cbitopen( C35_QMSDISC_CS2_OR_CS1_CS3_USRBIT_S4 );
				cbitclose( C33_QMSTOMUX_OR_CS2O_CS3O_USRBIT_S4 );	// QMS 2 to CS2O
				break;
			case 2:
				cbitclose( C35_QMSDISC_CS2_OR_CS1_CS3_USRBIT_S4 );	// QMS 2 to CS3O
				break;
		}
	
		for(vcsm_step =0; vcsm_step<2; vcsm_step++)
		{	
			if( vcsm_step == 0 )
				apu12setcapload( VBB_APU_GP, APU12_FV, VBB_MIN, APU12_30V, APU12_100MA, Tramp( 30-VBB_NOM, 100, 2.3), APU12_PIN_TO_VI );
			else
				apu12setcapload( VBB_APU_GP, APU12_FV, 30, APU12_30V, APU12_100MA, Tramp( 30-VBB_MIN, 100, 2.3), APU12_PIN_TO_VI );

			lwait(1 MSEC);
			qmsmv( QMS2_GP, QMS_PREC, 126, 5 );
			groupgetresults(csamp_reslts[vcsm_step], NUM_SITES);
		}

		if(fastBin()) return( msSiteStat( MS_ALL ) );
	
		FOR_EACH_SITE(site )
		{
			acm[csamp]=(csamp_reslts[0][site].value-csamp_reslts[1][site].value);
			msLogResult( site, DSIndex,		csamp_reslts[0][site].value);
			msLogResult( site, DSIndex+1,		csamp_reslts[1][site].value);
			msLogResult( site, DSIndex+2,	acm[csamp]*1000 );	//datalog as nono or micro remember
			if(fabs(acm[csamp]/gain_20[site][csamp])<1e-6)
				acm[csamp]=gain_20[site][csamp]*1e-6;
					//	-20log10(	(delta VBB /		deltaVo(ps)) * Ad ) deltaVo(ps) = delta on output for PS step, Ad = differetial gainSel
			cmrr[csamp]=20.0*log10((30-VBB_MIN)/fabs(acm[csamp])*gain[5]);	// measurement is made at gain of 20 which is gain setting 5
			msLogResult( site, DSIndex+3,	cmrr[csamp]);
		}
		DSIndex+=4;
		if(fastBin()) return( msSiteStat( MS_ALL ) );
	}
	
	apu12setcapload( VBB_APU_GP, APU12_FV, VBB_NOM, APU12_30V, APU12_100MA, Tramp( VBB_MAX-VBB_NOM, 100, 2.3), APU12_PIN_TO_VI );
	cbitopen( C35_QMSDISC_CS2_OR_CS1_CS3_USRBIT_S4 );	// QMS 2 to CS3O
	
	qmsset(QMS2_GP, QMS_OFF, QMS_10KHZ );
	qmsset(QMS0_GP, QMS_OFF, QMS_10KHZ );
	gpropenk( GPK_QMS0TOGNDORDIFF_GP );	//float QMS0
	cbitopen( C39_CSXDISC_OR_SNUBBER_USRBIT_S4 );

	// Return to default gain
	custMap.config14.b6.S1G = custMap.config14.b6.S2G = custMap.config14.b6.S3G = 2;	//default value
	serial.write( custMap.config14 );
	serial.run();

	////////////////////////////////////////////////////
	// CS Disconnect
	////////////////////////////////////////////////////

	//-------------------------------------------------------------------------------------------------------------
	// Protect from previous function(s) that set the whereat and haven't cleared them yet while under development
	apu12setwhereat( CS3P_APU_GP , -1, -1, 0.0, APU12_BELOW_THRESH, -1, -1, 0.0, APU12_BELOW_THRESH );
	//-------------------------------------------------------------------------------------------------------------

	cbitopen( C60_GNDDISC_OR_CSXM_USRBIT_S4, C38_CSXP_CSXM_DISC_OR_COMMON_GP );
	cbitclose( C17_SDOTOQMS_OR_BUFFER_GP, C48_SDODISC_OR_QMS_GP, C34_QMSDISC_OR_SDO_GP );
	lwait( 1 MS );

	apu12set(CSPINPUTS_DRIVE_GP, APU12_FV, CSDis.dAWGArray[0], APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	apu12set(CSMINPUTS_DRIVE_GP, APU12_FV, CSDis.dAWGArray[0], APU12_10V, APU12_1MA, APU12_PIN_TO_VI );

	int csx_apu[] = {	CS1M_APU_GP,
						CS1P_APU_GP,
						CS2M_APU_GP,
						CS2P_APU_GP,
						CS3M_APU_GP,
						CS3P_APU_GP };

	int testmode[] = {	MON_CS_DISC1,
						MON_CS_DISC2,
						MON_CS_DISC3 },
		start, stop;

	double	dRisingV;

	RESULTS_STR			cs_ds_results[NUM_SITES], cs_ds_i[NUM_SITES];
	ACCUMULATOR_STR		accum[NUM_SITES];

	qmsset( QMS0_GP, QMS_5V, QMS_400KHZ );
	qmsadcmode( QMS0_GP, QMS_ADC16 );

	for( i=0; i<6; i++ )
	{
		apu12set(csx_apu[i], APU12_FVAWG, CSDis.dAWGArray[0], APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
		apu12awgselect( csx_apu[i], CSDis.cAwgName );
		apu12adcmode( csx_apu[i],  APU12_MI_10X, 1 );
		mcuconnect( MCU_CH0, "GROUP%d, GROUP%d", csx_apu[i], QMS0_GP );

		if( i%2 == 0 )	//only on even runs
		{
			tmMap.dtmux.b.tmux_sel = testmode[ (int)floor( (double)i/2.0 ) ]; 
			serial.write( tmMap.dtmux );
			serial.run();
		}

		lwait(1 MS );

		mcurun( CSDis.cSeq, MCU_NODIGITAL );

		namearray( "CSDis_Resp", NAMEARRAY_QMS_DSP, QMS0_GP, 1 );
		blockread( csx_apu[i], CSDis.iTotalNumPts );
		namearray( "CSDis_Iin", NAMEARRAY_APU12ADC, csx_apu[i], 1 );

		dspwhereat("CSDis_Resp" , CSDis.iSegmentStartPt[0], CSDis.iSegmentStopPt[0], 1.5 );
		groupgetresults( cs_ds_results, NUM_SITES );

		FOR_EACH_SITE (site)
		{
			start = CSDis.iSegmentStartPt[0] + 5;
			stop = CSDis.iSegmentStopPt[0] - 5;

			if ( (cs_ds_results[site].value > start) && (cs_ds_results[site].value < stop) )
			{
				dRisingV = CSDis.AWGLoopUp (cs_ds_results[site].value);
				accum[site].start = (int)cs_ds_results[site].value - 5;
				accum[site].stop = (int)cs_ds_results[site].value + 5;
			}
			else
			{
				dRisingV = -99.0;
				accum[site].start = start;
				accum[site].stop = stop;
			}
			
			msLogResult( site, DSIndex, dRisingV );

		}
		DSIndex++;
		if(fastBin()) return( msSiteStat( MS_ALL ) );

		groupsetaccumulator( accum, NUM_SITES );
		average( "CSDis_Iin", USE_ACCUM, USE_ACCUM );
		groupgetresults( cs_ds_i, NUM_SITES );
		msScaleDataAll( 1E3, cs_ds_i, NUM_SITES );
		msLogResultAll( DSIndex++, cs_ds_i );
		if(fastBin()) return( msSiteStat( MS_ALL ) );

		apu12set(csx_apu[i], APU12_FV, CSDis.dAWGArray[0], APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
		mcuconnect( MCU_CHLOFF, "GROUP%d, GROUP%d", csx_apu[i], QMS0_GP );

	}

	tmMap.dtmux.b.tmux_sel = 0; 
	serial.write( tmMap.dtmux );
	serial.run();

	qmsadcmode( QMS0_GP, QMS_ADC_OFF );
	qmsset( QMS0_GP, QMS_OFF, QMS_400KHZ );

	apu12set(CSPINPUTS_DRIVE_GP, APU12_FV, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	apu12set(CSMINPUTS_DRIVE_GP, APU12_FV, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	lwait( 1 MS );
	apu12set(CSPINPUTS_DRIVE_GP, APU12_OFF, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	apu12set(CSMINPUTS_DRIVE_GP, APU12_OFF, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	lwait( 1 MS );

	cbitclose( C60_GNDDISC_OR_CSXM_USRBIT_S4, C38_CSXP_CSXM_DISC_OR_COMMON_GP );
	cbitopen( C17_SDOTOQMS_OR_BUFFER_GP, C48_SDODISC_OR_QMS_GP, C34_QMSDISC_OR_SDO_GP );

	SenseAmpOffsetCalibrationTime( DSIndex );	//not yet debugged


	////////////////////////////////////////////////////
	// Cleanup
	////////////////////////////////////////////////////

	dpinforce( "Enable", "0", DIG_HI, DIG_LO, MS_ALL );
	alarmset( ALARM_OVERRANGE, ON );

	/***********************************/
	/*** Gain Drift Over Temperature ***/
	/***********************************/

	if (temperature == COLD)
	{
		const int	testNumber = 200,
					subTestNumber[3][2] =	{{ 110, 116 },
											 { 206, 212 },
											 { 302, 308 }};

		SetSubTestNumber(SubTestNmbr[DSIndex]);
		for (unsigned short int amplifier = 0; amplifier < 3; amplifier++)
			for (unsigned short int cmLevel = 0; cmLevel < 2; cmLevel++)
			{
				RESULTS_STR gainDrift[NUM_SITES];
				RESULTS_STR gainFromHot_dlog[NUM_SITES];

				initializeResultsStructure(gainDrift);
				initializeResultsStructure(gainFromHot_dlog);

				FOR_EACH_SITE( site )
				{
					double gainFromHot;


					gainFromHot = tdc.SelectDUTData(part_data[site].probe_lot_number, part_data[site].probe_wafer_number, part_data[site].probe_x_loc, part_data[site].probe_y_loc );
					gainFromHot = tdc.GetDUTData(testNumber, subTestNumber[amplifier][cmLevel]);
					/*gainFromHot = tdc.GetSelectedDUTData(part_data[site].probe_lot_number, part_data[site].probe_wafer_number, part_data[site].probe_x_loc, part_data[site].probe_y_loc,
															testNumber, subTestNumber[amplifier][cmLevel]);*/
					gainDrift[site].value = ((gainFromHot - CSgain[amplifier][cmLevel][site].value)/CSgain[amplifier][cmLevel][site].value) * 1000000.0 / 194.0; //convert to ppm/degC
					gainFromHot_dlog[site].value =gainFromHot;
				}
				msLogResultAll( DSIndex++, gainDrift );
				msLogResultAll( DSIndex++, gainFromHot_dlog );
			}
	}
	else
		DSIndex+=12;

    return( msSiteStat( MS_ALL ) ); // Return w/status

} // END_ETS_PRGFLOW_FUNC CS_DC

void	meas_calibration_time( int &DSIndex, char *data_name )	
{
	int					site;	

	double				delta_pre_post_cal[NUM_SITES],		// pre vs post calibration sense amp offset 
						search_thres = 2.0,					// +/- search threshold for final value in percent	
						calibration_time[NUM_SITES];

	RESULTS_STR			CSx0_avg_pre[NUM_SITES],
						CSx0_avg_post[NUM_SITES], 
						idx_window_upper[NUM_SITES],
						idx_window_lower[NUM_SITES];

	ACCUMULATOR_STR		accum_upper[NUM_SITES],
						accum_lower[NUM_SITES];	

	dspaverage( data_name, 2, 11 );
	groupgetresults( CSx0_avg_pre, NUM_SITES );

	dspaverage( data_name, CSENSE_OFFSET_CAP_100uS_PTS+1, CSENSE_OFFSET_CAP_PTS );
	groupgetresults( CSx0_avg_post, NUM_SITES );
	
	// Find the search window thresholds
	FOR_EACH_SITE( site )
	{
		accum_upper[site].value1=(CSx0_avg_post[site].value)*(1+search_thres*0.01);
		accum_lower[site].value1=(CSx0_avg_post[site].value)*(1-search_thres*0.01);
	}

	groupsetaccumulator( accum_upper, NUM_SITES );
	dspwhereat( data_name , 1, CSENSE_OFFSET_CAP_100uS_PTS, USE_ACCUM );
	groupgetresults( idx_window_upper, NUM_SITES );
	
	groupsetaccumulator( accum_lower, NUM_SITES );
	dspwhereat( data_name , 1, CSENSE_OFFSET_CAP_100uS_PTS, USE_ACCUM );
	groupgetresults( idx_window_lower, NUM_SITES );

	// If the threshold is found, find the point that is greater (last value)
	FOR_EACH_SITE( site )
	{	
		// If value is not found, set to 1
		if( (idx_window_upper[site].value<1)  || (idx_window_upper[site].value>CSENSE_OFFSET_CAP_PTS) )
			idx_window_upper[site].value=1;

		if( (idx_window_lower[site].value<1)  || (idx_window_lower[site].value>CSENSE_OFFSET_CAP_PTS) )
			idx_window_lower[site].value=1;

		if( idx_window_lower[site].value > idx_window_upper[site].value )
			calibration_time[site]=idx_window_lower[site].value*0.2;		//0.2uS per point
		else
			calibration_time[site]=idx_window_upper[site].value*0.2;		//0.2uS per point

		// pre vs post calibration offset
		delta_pre_post_cal[site]=(CSx0_avg_pre[site].value-CSx0_avg_post[site].value)*1E3;
	}

	// CSenseDC_CS<x>O_Cal_Vout_pre
	msLogResultAll( DSIndex++, CSx0_avg_pre, NUM_SITES );

	// CSenseDC_CS<x>O_Cal_Vout_post
	msLogResultAll( DSIndex++, CSx0_avg_post, NUM_SITES );

	FOR_EACH_SITE( site )
	{
		// CSenseDC_CS<x>_Cal_pre_post_delta
		msLogResult( site, DSIndex, delta_pre_post_cal[site] );		

		// CSenseDC_CS<x>_Offset_Cal_time
		msLogResult( site, DSIndex+1, calibration_time[site] );		
	}
	DSIndex+=2;
    SetSubTestNumber( SubTestNmbr[DSIndex] );

}

void SenseAmpOffsetCalibrationTime( int &DSIndex )
{
	int					site,
						qms_resource_gp;

	qms_resource_gp=	CS1O_QMS_GP;	//same QMS on all three channels

	dpinforce( "Enable", "0", DIG_HI, DIG_LO, MS_ALL );

	// Power down Vbb and VIO
	apu12set(VREG_APU_GP, APU12_OFF, 0.0, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );
	apu12setcapload( VBB_APU_GP, APU12_FV, 0.0, APU12_30V, APU12_100MA, Tramp( VBB_NOM, 100, 2.3), APU12_PIN_TO_VI );
	apu12setcapload( VIO_APU_GP, APU12_FV, 0.0, APU12_10V, APU12_100MA, 2, APU12_PIN_TO_VI );

	cbitclose( C35_QMSDISC_CS2_OR_CS1_CS3_GP ); //QMS to CS1O
	lwait( 3 MSEC );
				
	apu12setcapload( VBB_APU_GP, APU12_FV, VBB_NOM, APU12_30V, APU12_100MA, Tramp( VBB_NOM, 100, 2.3), APU12_PIN_TO_VI );
	apu12set(VREG_APU_GP, APU12_FV, VREG_NOM, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );
	dpinforce( "SPI_BUS", "1ZZ-", DIG_HI, DIG_LO );
	if( product == A491061 )
		apu12set( VIO_APU_GP, APU12_FV, VIO_MIN, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );

	custMap.reset();
	tmMap.reset();											// power-up: clear/initialize the shadow-registers

	//////////////////////////////////////
	// Power-up the DUT
	if( product == A491061 )
	{
		dpinforce( "Enable", "1", DIG_HI, DIG_LO, MS_ALL );
	}
	else
	{
		apu12set( RESETN_APU_GP, APU12_FV, DIG_HI, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	}
	lwait( 5 MS );

	Test_Mode_Key();
	
	// Setup the QMS pin CS10
	qmsset( qms_resource_gp, QMS_2V, QMS_4MHZ );
	qmsadcmode( qms_resource_gp, QMS_ADC12 );

	// Set gain to max
	custMap.config14.b6.S1G = custMap.config14.b6.S2G = custMap.config14.b6.S3G = 7;
	serial.write( custMap.config14 );
	serial.run();
	
	// 491061 has fixed offset based on VOOS. VOOS=3.0V so VOOS=1.5V

	// Capture rate 10MHz w/ 2V range
	dpinperiod( (int)(MASTER_CLOCK_FREQ_50MHZ/(FREQ_10MHZ)));

	// Using PSQ0 for all 4 sites
	mcumode( MCU_CH0, MCU_CLK, 2, MCU_CLKPSQ0, MCU_TRIGNORMAL, 0.0 );
	mcuconnect( MCU_CH0, "GROUP%d", qms_resource_gp );	

	lwait( 1 MSEC );

	mcurun( MCU_NOANALOG, "Sense_1_calibration_time" );

	namearray( CSENSE1_OFFSET_CAP, NAMEARRAY_QMS_DSP, qms_resource_gp, 1 );
	
	// NOTE: The PSQ is being triggered at 200nS NOT 100nS - the 
	// MCU trigger is every 2 steps of the vector pattern that is running
	// at 10MHz

	// plots
	if( 0 )
	{
		dsp_dsptohost( CSENSE1_OFFSET_CAP, CSENSE1_OFFSET_CAP, 1, CSENSE_OFFSET_CAP_PTS );
		plotoverlay( CSENSE1_OFFSET_CAP, SHOW_OVERLAY );
	}

	dspmovavg( CSENSE1_OFFSET_CAP, "CSen1OffCapAvg", 1, CSENSE_OFFSET_CAP_PTS, 4 );

	//-------------------------- To improve running yield ----------------------------------------------//
	//-----------------Ativoot: --> Add this to rerun muc due to device fail every first time --------//
	if( product == A491061 )
	{
		bool retest_again = false;
		RESULTS_STR	CSENSE1_OFFSET_CAP_results[NUM_SITES];
		dspwhereat(CSENSE1_OFFSET_CAP,1,150,1.48);
		groupgetresults(CSENSE1_OFFSET_CAP_results,NUM_SITES);
		FOR_EACH_SITE( site )
		{	
			if((CSENSE1_OFFSET_CAP_results[site].value < 50) || (CSENSE1_OFFSET_CAP_results[site].value > 150))
			{
				retest_again = true;
			}
		}
		if(retest_again)
		{
				dpinforce( "Enable", "0", DIG_HI, DIG_LO, MS_ALL );

				// Power down Vbb and VIO
				apu12set(VREG_APU_GP, APU12_OFF, 0.0, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );
				apu12setcapload( VBB_APU_GP, APU12_FV, 0.0, APU12_30V, APU12_100MA, Tramp( VBB_NOM, 100, 2.3), APU12_PIN_TO_VI );
				apu12setcapload( VIO_APU_GP, APU12_FV, 0.0, APU12_10V, APU12_100MA, 2, APU12_PIN_TO_VI );

				cbitclose( C35_QMSDISC_CS2_OR_CS1_CS3_GP ); //QMS to CS1O
				lwait( 3 MSEC );
							
				apu12setcapload( VBB_APU_GP, APU12_FV, VBB_NOM, APU12_30V, APU12_100MA, Tramp( VBB_NOM, 100, 2.3), APU12_PIN_TO_VI );
				apu12set(VREG_APU_GP, APU12_FV, VREG_NOM, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );
				dpinforce( "SPI_BUS", "1ZZ-", DIG_HI, DIG_LO );
				if( product == A491061 )
					apu12set( VIO_APU_GP, APU12_FV, VIO_MIN, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );

				custMap.reset();
				tmMap.reset();											// power-up: clear/initialize the shadow-registers

				//////////////////////////////////////
				// Power-up the DUT
				if( product == A491061 )
				{
					dpinforce( "Enable", "1", DIG_HI, DIG_LO, MS_ALL );
				}
				else
				{
					apu12set( RESETN_APU_GP, APU12_FV, DIG_HI, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
				}
				lwait( 5 MS );

				Test_Mode_Key();
				
				// Setup the QMS pin CS10
				qmsset( qms_resource_gp, QMS_2V, QMS_4MHZ );
				qmsadcmode( qms_resource_gp, QMS_ADC12 );

				// Set gain to max
				custMap.config14.b6.S1G = custMap.config14.b6.S2G = custMap.config14.b6.S3G = 7;
				serial.write( custMap.config14 );
				serial.run();
				
				// 491061 has fixed offset based on VOOS. VOOS=3.0V so VOOS=1.5V

				// Capture rate 10MHz w/ 2V range
				dpinperiod( (int)(MASTER_CLOCK_FREQ_50MHZ/(FREQ_10MHZ)));

				// Using PSQ0 for all 4 sites
				mcumode( MCU_CH0, MCU_CLK, 2, MCU_CLKPSQ0, MCU_TRIGNORMAL, 0.0 );
				mcuconnect( MCU_CH0, "GROUP%d", qms_resource_gp );	

				lwait( 1 MSEC );

				mcurun( MCU_NOANALOG, "Sense_1_calibration_time" );

				namearray( CSENSE1_OFFSET_CAP, NAMEARRAY_QMS_DSP, qms_resource_gp, 1 );
				
				// NOTE: The PSQ is being triggered at 200nS NOT 100nS - the 
				// MCU trigger is every 2 steps of the vector pattern that is running
				// at 10MHz

				// plots
				if( 0 )
				{
					dsp_dsptohost( CSENSE1_OFFSET_CAP, CSENSE1_OFFSET_CAP, 1, CSENSE_OFFSET_CAP_PTS );
					plotoverlay( CSENSE1_OFFSET_CAP, SHOW_OVERLAY );
				}


		}
	}
	//------------------Ativoot addd end --------------------------//

	// Find the calibraiton time
	meas_calibration_time( DSIndex, "CSen1OffCapAvg" );
	if(fastBin()) return;

	// Now run Sense amp 2
	cbitclose(	C33_QMSTOMUX_OR_CS2O_CS3O_GP );
	cbitopen( C35_QMSDISC_CS2_OR_CS1_CS3_GP );
	lwait( 3 MSEC );

	mcurun( MCU_NOANALOG, "Sense_2_calibration_time" );

	namearray( CSENSE2_OFFSET_CAP, NAMEARRAY_QMS_DSP, qms_resource_gp, 1 );

	// plots
	if( 0 )
	{
		dsp_dsptohost( CSENSE2_OFFSET_CAP, CSENSE2_OFFSET_CAP, 1, CSENSE_OFFSET_CAP_PTS );
		plotoverlay( CSENSE2_OFFSET_CAP, SHOW_OVERLAY );
	}

	dspmovavg( CSENSE2_OFFSET_CAP, "CSen2OffCapAvg", 1, CSENSE_OFFSET_CAP_PTS, 4 );

	// Find the calibraiton time
	meas_calibration_time( DSIndex, "CSen2OffCapAvg" );

	// Now run Sense amp 3
	cbitclose( C35_QMSDISC_CS2_OR_CS1_CS3_GP );
	lwait( 3 MSEC );

	mcurun( MCU_NOANALOG, "Sense_3_calibration_time" );

	namearray( CSENSE3_OFFSET_CAP, NAMEARRAY_QMS_DSP, qms_resource_gp, 1 );

	// plots
	if( 0 )
	{
		dsp_dsptohost( CSENSE3_OFFSET_CAP, CSENSE2_OFFSET_CAP, 1, CSENSE_OFFSET_CAP_PTS );
		plotoverlay( CSENSE3_OFFSET_CAP, SHOW_OVERLAY );
	}

	dspmovavg( CSENSE3_OFFSET_CAP, "CSen3OffCapAvg", 1, CSENSE_OFFSET_CAP_PTS, 4 );

	// Find the calibraiton time
	meas_calibration_time( DSIndex, "CSen3OffCapAvg" );

	// Turn off QMS and disconnect clock
	mcuconnect( MCU_CHLOFF, "GROUP%d", qms_resource_gp );	
	qmsadcmode( qms_resource_gp, QMS_ADC_OFF );
	qmsset( qms_resource_gp, QMS_OFF, QMS_4MHZ );

	// Reset the clock channel
	mcumode( MCU_CH0, MCU_CLK, int(MASTER_CLOCK_FREQ_50MHZ / FREQ_100KHZ), MCU_CLKA, MCU_TRIGNORMAL, 0.0 );
	
	// Reset the dpin freq
	dpinperiod( (int)(MASTER_CLOCK_FREQ_50MHZ/(FREQ_10MHZ)));

	cbitopen(	C33_QMSTOMUX_OR_CS2O_CS3O_GP, C35_QMSDISC_CS2_OR_CS1_CS3_GP );

	custMap.config14.reset();
	serial.write( custMap.config14 );
	serial.run();
	
}
void initializeResultsStructure(RESULTS_STR* results )
{
	int site;


	FOR_EACH_SITE(site)
	{
		results[site].resource = 0;
		results[site].site = site;
		results[site].value = 0.0;
		results[site].PassFail = 0;
	}
	else
	{
		results[site].resource = 0;
		results[site].site = -2;
		results[site].value = 0.0;
		results[site].PassFail = 0;
	}
}
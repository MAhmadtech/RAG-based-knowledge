#include	"includes.h"

// Test Function: vpos_tests
ETS_PRGFLOW_FUNC vpos_tests( int DSIndex, LPCTSTR TestLabel )
{
	const double testMuxDivideRatio = 2.0;
	const double vreg = 14.5;

	const int vposLevelMax = 0xb;	// Adjust this based on where OV trip point is.
	const int vposLevelStart = 0x6;

	int vposLevel, site, dsIndexTemp;

	double	minVposd[NUM_SITES]		= {0.0, 0.0, 0.0, 0.0},
			minVposLevel[NUM_SITES]	= {0.0, 0.0, 0.0, 0.0},
			vposCodeAtOV[NUM_SITES]	= {0.0, 0.0, 0.0, 0.0};

	bool	testFailed[NUM_SITES]	= {false, false, false, false};

	RESULTS_STR vposd[NUM_SITES], vposOVCompOut[NUM_SITES], vposdAtOV[NUM_SITES];

	testmode31	dftTest1Register[NUM_SITES];

	if( location == PROBETEST && probe_pass != PREBAKE )
		return( msSiteStat( MS_ALL ) );

    //////////////////////////////////////
    // Update test numbering information
    SetTestNumber( TestNmbr[DSIndex] );
    SetSubTestNumber( SubTestNmbr[DSIndex] );

	//////////////////////////////
	// Make connections.
	cbitclose( C48_SDODISC_OR_QMS_GP, C34_QMSDISC_OR_SDO_GP );
	cbitopen( C16_SDOTODPIN_OR_BUFFER_GP ); //remove Digital Buffer)

	tmMap.ext_test1.b.tm_en_atb = 0;
	serial.write( tmMap.ext_test1 );

	tmMap.dtmux.b.tmux_sel = MON_VPOS_OV;
	serial.write( tmMap.dtmux );

	serial.run();

	qmsset( SDO_QMS_GP, QMS_10V, QMS_100KHZ );

	lwait( 3 MSEC );

	apu12set(VIO_APU_GP, APU12_FV, VIO_MAX, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

	// Loop for each code and monitor Vpos OV comparator.
	for ( vposLevel = vposLevelStart; vposLevel <= vposLevelMax; vposLevel++ )
	{
		tmMap.dft_test1.b.tm_vpos = vposLevel;
		serial.write( tmMap.dft_test1 );
		serial.run();

		lwait( 5 MSEC );

		//apu12mv( SDO_APU_GP, 4000, 13.0 );

		qmsmv( SDO_QMS_GP, QMS_HIPREC, 350, 6.0 );

		groupgetresults ( vposOVCompOut, NUM_SITES );
		msScaleDataAll( testMuxDivideRatio, vposOVCompOut, NUM_SITES );

		FOR_EACH_SITE (site)
			if ( (vposCodeAtOV[site] == 0.0) && (vposOVCompOut[site].value > 1.0) )
				vposCodeAtOV[site] = (double)vposLevel;
	}

	FOR_EACH_SITE (site)
		if ( (vposCodeAtOV[site] == 0.0) )
		{
			vposCodeAtOV[site] = (double)vposLevelStart;
			testFailed[site] = true;
		}

	// Clear test mux when done.
	tmMap.dtmux.b.tmux_sel = 0;
	serial.write( tmMap.dtmux );

	// Measure vposd voltage at OV trip point.

	// Enter test mode to bring out VPOSd on SDO
	tmMap.ext_test1.b.tm_en_atb = true;
	serial.write( tmMap.ext_test1 );
	tmMap.ext_test0.b.tm_vposd_atb = 1;
	tmMap.ext_test0.b.tm_vposa_atb = 0;
	serial.write( tmMap.ext_test0 );

	FOR_EACH_SITE (site)
		dftTest1Register[site].b.tm_vpos = (int)vposCodeAtOV[site];
	serial.write( dftTest1Register );
	serial.run();

	qmsset( SDO_QMS_GP, QMS_5V, QMS_100KHZ );

	lwait( 5 MSEC );

	//apu12mv( SDO_APU_GP, 4000, 13.0 );

	qmsmv( SDO_QMS_GP, QMS_HIPREC, 350, 6.0 );

	groupgetresults ( vposdAtOV, NUM_SITES );
	msScaleDataAll( testMuxDivideRatio, vposdAtOV, NUM_SITES );	
	//AMTC: use correction factor at site2 base on GRR result for 491071:
	if( product == A491071_5 || product == A491071_3 || product == A491071 )
	{
		vposdAtOV[1].value = vposdAtOV[1].value - 1.18;
	}
	FOR_EACH_SITE( site )
		vposdAtOV[site].value = testFailed[site] ? -99.0 : vposdAtOV[site].value;
     
    // Now, measure POR.

	// Use DPIN VI to provide a resistive load to SDO; connect APU to SDO.
	//cbitclose( C16_SDOTODPIN_OR_BUFFER_USRBIT_S1 );

	dpinviset( "SDO", DPIN_LOAD, 0.1, DPIN_8V, DPIN_8UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );

	
    /////////////////////////
    // Apply test condition

	for ( vposLevel = 0x6; vposLevel > 0x0; vposLevel-- )
	{
		tmMap.dft_test1.b.tm_vpos = vposLevel;
		serial.write( tmMap.dft_test1 );
		serial.run();

		lwait( 5 MSEC );

		qmsmv( SDO_QMS_GP, QMS_HIPREC, 350, 6.0 );

		groupgetresults ( vposd, NUM_SITES );
		msScaleDataAll( testMuxDivideRatio, vposd, NUM_SITES );

		FOR_EACH_SITE (site)
			if ( vposd[site].value > 1.0 )
			{
				minVposd[site] = vposd[site].value;
				minVposLevel[site] = (double)vposLevel;
			}
	}

	FOR_EACH_SITE ( site )
		minVposd[site] = minVposLevel[site] == 1.0 ? -99.0 : minVposd[site];
     

    /////////////////////////
    // Clean Up Code
	dpinviset( "SDO", DPIN_OFF, 0.0, DPIN_8V, DPIN_32MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );

	tmMap.ext_test1.b.tm_en_atb = false;
	serial.write( tmMap.ext_test1 );
	tmMap.ext_test0.b.tm_vposd_atb = 0;
	serial.write( tmMap.ext_test0 );

	serial.run();

	apu12set(VIO_APU_GP, APU12_FV, VIO_MIN, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

	cbitopen( C48_SDODISC_OR_QMS_GP, C14_APUTOEPAD_OR_SDO_GP );

	qmsset( SDO_QMS_GP, QMS_OFF, QMS_100KHZ );

	// Device has been reset - need to re-enter test mode.
	Test_Mode_Key();
	lwait( 1 MSEC );

	tmMap.reset();
	custMap.reset();

    /////////////////////////
    // Log the results
	dsIndexTemp = DSIndex;
	FOR_EACH_SITE (site)
	{
		DSIndex = dsIndexTemp;

		msLogResult(site, DSIndex++, vposdAtOV[site].value);
		msLogResult(site, DSIndex++, vposCodeAtOV[site]);
		msLogResult(site, DSIndex++, minVposd[site]);
		msLogResult(site, DSIndex++, minVposLevel[site]);
	}
     
    return( msSiteStat( MS_ALL ) ); // Return w/status
} // END_ETS_PRGFLOW_FUNC

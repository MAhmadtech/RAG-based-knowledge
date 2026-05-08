#include "includes.h"

//==============================================================================
// ETS_PRGFLOW_FUNC: CODPeakMeasurement
// Perform Capacitor On Die (COD) peak measurement test to verify
// capacitor characteristics and performance under specified conditions.
//==============================================================================
ETS_PRGFLOW_FUNC CODPeakMeasurement( int DSIndex, LPCTSTR TestLabel )
{
    CPP_TT_LOGGING(1, 1, DSIndex);

    //--------------------------------------------------------------------------
    // SETUP - Test numbering and variable declarations
    //--------------------------------------------------------------------------
    SetTestNumber   ( TestNmbr[DSIndex]    );
    SetSubTestNumber( SubTestNmbr[DSIndex] );

    int site = 0;

    // Test parameters
    const double VDD_SUPPLY = 3.3;            // V   Supply voltage
    const double CHARGE_CURRENT = 0.1;        // A   Charging current
    const double CHARGE_TIME_MS = 10.0;        // ms  Charge duration
    const double MEAS_DELAY_MS = 1.0;          // ms  Measurement delay
    const double PEAK_THRESHOLD_MIN = 0.5;     // V   Minimum expected peak
    const double PEAK_THRESHOLD_MAX = 2.0;     // V   Maximum expected peak

    // Result structures
    RESULTS_STR COD_Peak_Rise[NUM_SITES];
    RESULTS_STR COD_Peak_Fall[NUM_SITES];
    RESULTS_STR COD_Peak_Hyst[NUM_SITES];

    //--------------------------------------------------------------------------
    // SETUP - Connect resources and configure pins
    //--------------------------------------------------------------------------
    // Connect COD measurement pins and AWG
    cbitclose(  CBIT_AWG_to_APU26,
                CBIT_MEAS_to_APU27,
                CBIT_TRIG_to_APU28 );

    lwait(3 MSEC);

    // Configure AWG output pin for COD stimulation
    apu12set( AWG_APU26_GP, APU12_FV, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );

    // Configure measurement pin for COD sensing
    apu12set( MEAS_APU27_GP, APU12_MV, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );

    // Configure trigger pin
    apu12set( TRIG_APU28_GP, APU12_FV, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );

    lwait(5 MSEC);

    //--------------------------------------------------------------------------
    // STIMULUS - Apply COD test sequence
    //--------------------------------------------------------------------------
    // Apply supply voltage
    apu12set( AWG_APU26_GP, APU12_FV, VDD_SUPPLY, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );

    lwait( CHARGE_TIME_MS MSEC );

    //--------------------------------------------------------------------------
    // MEASUREMENT - Capture COD peak values
    //--------------------------------------------------------------------------
    // Measure rising edge peak using single qmsmv() call
    qmsmv( MEAS_APU27_GP, COD_Peak_Rise, NUM_SITES );
    groupgetresults( COD_Peak_Rise, NUM_SITES );

    lwait( MEAS_DELAY_MS MSEC );

    // Measure falling edge peak using single qmsmv() call
    qmsmv( MEAS_APU27_GP, COD_Peak_Fall, NUM_SITES );
    groupgetresults( COD_Peak_Fall, NUM_SITES );

    //--------------------------------------------------------------------------
    // EVALUATION - Calculate hysteresis and check pass/fail
    //--------------------------------------------------------------------------
    FOR_EACH_SITE( site )
    {
        // Calculate hysteresis
        COD_Peak_Hyst[site].value = COD_Peak_Rise[site].value - COD_Peak_Fall[site].value;

        // Log results
        msLogResult( site, DSIndex,     COD_Peak_Rise[site].value );  // Rising peak
        msLogResult( site, DSIndex + 1, COD_Peak_Fall[site].value );  // Falling peak
        msLogResult( site, DSIndex + 2, COD_Peak_Hyst[site].value );  // Hysteresis
    }

    //--------------------------------------------------------------------------
    // CLEANUP - Power down all pins, release relays and CBITs
    //--------------------------------------------------------------------------
    apu12set( AWG_APU26_GP, APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
    apu12set( MEAS_APU27_GP, APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
    apu12set( TRIG_APU28_GP, APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );

    gprclosek(  GPM_QMSB_TEMP_H_Tree,
                GPM_QMSB_TEMP_L_Tree    );

    cbitopen(   CBIT_AWG_to_APU26,
                CBIT_MEAS_to_APU27,
                CBIT_TRIG_to_APU28        );

    CPP_TT_LOGGING(1, 0, DSIndex);

    return( msSiteStat( MS_ALL ) );
}

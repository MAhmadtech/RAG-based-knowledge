#include "includes.h"

//==============================================================================
// ETS_PRGFLOW_FUNC: ComplexAWGRampGeneration
// Generate complex AWG ramp patterns including linear ramps, exponential
// decay, and hold phases with precise timing and voltage control.
//==============================================================================
ETS_PRGFLOW_FUNC ComplexAWGRampGeneration( int DSIndex, LPCTSTR TestLabel )
{
    CPP_TT_LOGGING(1, 1, DSIndex);

    //--------------------------------------------------------------------------
    // SETUP - Test numbering and variable declarations
    //--------------------------------------------------------------------------
    SetTestNumber   ( TestNmbr[DSIndex]    );
    SetSubTestNumber( SubTestNmbr[DSIndex] );

    int site = 0;

    // Test parameters
    const int NUM_REPEATS = 3;                  // Number of repeat cycles
    const int NUM_RAMP_POINTS = 10;             // Number of ramp points
    const double RAMP_START_VOLTAGE = 0.0;      // V  Ramp start voltage
    const double RAMP_END_VOLTAGE = 5.0;        // V  Ramp end voltage
    const double DECAY_START_VOLTAGE = 5.0;      // V  Decay start voltage
    const double DECAY_END_VOLTAGE = 0.5;        // V  Decay end voltage
    const double HOLD_VOLTAGE = 2.5;            // V  Hold voltage
    const double RAMP_TIME_MS = 100.0;          // ms  Ramp duration
    const double DECAY_TIME_MS = 200.0;         // ms  Decay duration
    const double HOLD_TIME_MS = 50.0;           // ms  Hold duration

    // Result structures
    RESULTS_STR Ramp_Measurements[NUM_REPEATS][NUM_RAMP_POINTS][NUM_SITES];
    RESULTS_STR Hold_Measurements[NUM_REPEATS][NUM_SITES];
    RESULTS_STR Decay_Measurements[NUM_REPEATS][NUM_RAMP_POINTS][NUM_SITES];

    //--------------------------------------------------------------------------
    // SETUP - Connect resources and configure pins
    //--------------------------------------------------------------------------
    // Connect AWG, measurement, trigger, and sync pins
    cbitclose(  CBIT_AWG_to_APU26,
                CBIT_MEAS_to_APU27,
                CBIT_TRIG_to_APU28,
                CBIT_SYNC_to_APU29 );

    lwait(3 MSEC);

    // Configure AWG output pin
    apu12set( AWG_APU26_GP, APU12_FV, RAMP_START_VOLTAGE, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );

    // Configure measurement pin
    apu12set( MEAS_APU27_GP, APU12_MV, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );

    // Configure trigger pin
    apu12set( TRIG_APU28_GP, APU12_FV, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );

    // Configure sync pin
    apu12set( SYNC_APU29_GP, APU12_FV, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );

    lwait(5 MSEC);

    //--------------------------------------------------------------------------
    // STIMULUS + MEASUREMENT - Generate and measure complex ramp patterns
    //--------------------------------------------------------------------------
    for(int repeat = 0; repeat < NUM_REPEATS; repeat++)
    {
        SetSubTestNumber( SubTestNmbr[DSIndex] );

        //------------------------------------------------------------------
        // Phase 1: Linear Ramp Up
        //------------------------------------------------------------------
        for(int point = 0; point < NUM_RAMP_POINTS; point++)
        {
            double voltage = RAMP_START_VOLTAGE + 
                           (RAMP_END_VOLTAGE - RAMP_START_VOLTAGE) * point / (NUM_RAMP_POINTS - 1);
            
            // Apply ramp voltage
            apu12set( AWG_APU26_GP, APU12_FV, voltage, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
            lwait( (RAMP_TIME_MS / NUM_RAMP_POINTS) MSEC );

            // Measure response using single qmsmv() call
            qmsmv( MEAS_APU27_GP, Ramp_Measurements[repeat][point], NUM_SITES );
            groupgetresults( Ramp_Measurements[repeat][point], NUM_SITES );
        }

        //------------------------------------------------------------------
        // Phase 2: Hold Phase
        //------------------------------------------------------------------
        apu12set( AWG_APU26_GP, APU12_FV, HOLD_VOLTAGE, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
        lwait( HOLD_TIME_MS MSEC );

        // Measure hold voltage using single qmsmv() call
        qmsmv( MEAS_APU27_GP, Hold_Measurements[repeat], NUM_SITES );
        groupgetresults( Hold_Measurements[repeat], NUM_SITES );

        //------------------------------------------------------------------
        // Phase 3: Exponential Decay
        //------------------------------------------------------------------
        for(int point = 0; point < NUM_RAMP_POINTS; point++)
        {
            double decay_factor = (double)point / (NUM_RAMP_POINTS - 1);
            double voltage = DECAY_START_VOLTAGE * exp(-3.0 * decay_factor) + 
                           DECAY_END_VOLTAGE * (1.0 - exp(-3.0 * decay_factor));
            
            // Apply decay voltage
            apu12set( AWG_APU26_GP, APU12_FV, voltage, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
            lwait( (DECAY_TIME_MS / NUM_RAMP_POINTS) MSEC );

            // Measure response using single qmsmv() call
            qmsmv( MEAS_APU27_GP, Decay_Measurements[repeat][point], NUM_SITES );
            groupgetresults( Decay_Measurements[repeat][point], NUM_SITES );
        }

        // Reset to start voltage for next repeat
        apu12set( AWG_APU26_GP, APU12_FV, RAMP_START_VOLTAGE, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
        lwait(10 MSEC );
    }

    //--------------------------------------------------------------------------
    // EVALUATION - Log all results and check pass/fail criteria
    //--------------------------------------------------------------------------
    DSIndex += (NUM_REPEATS * (NUM_RAMP_POINTS * 2 + 1));
    SetSubTestNumber( SubTestNmbr[DSIndex] );

    FOR_EACH_SITE( site )
    {
        bool all_tests_passed = true;

        // Log ramp measurements
        for(int repeat = 0; repeat < NUM_REPEATS; repeat++)
        {
            for(int point = 0; point < NUM_RAMP_POINTS; point++)
            {
                int data_index = DSIndex + (repeat * (NUM_RAMP_POINTS * 2 + 1)) + point;
                msLogResult( site, data_index, Ramp_Measurements[repeat][point][site].value );
            }

            // Log hold measurement
            int hold_index = DSIndex + (repeat * (NUM_RAMP_POINTS * 2 + 1)) + NUM_RAMP_POINTS;
            msLogResult( site, hold_index, Hold_Measurements[repeat][site].value );

            // Log decay measurements
            for(int point = 0; point < NUM_RAMP_POINTS; point++)
            {
                int decay_index = DSIndex + (repeat * (NUM_RAMP_POINTS * 2 + 1)) + NUM_RAMP_POINTS + 1 + point;
                msLogResult( site, decay_index, Decay_Measurements[repeat][point][site].value );
            }
        }
    }

    //--------------------------------------------------------------------------
    // CLEANUP - Power down all pins, release relays and CBITs
    //--------------------------------------------------------------------------
    apu12set( AWG_APU26_GP, APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
    apu12set( MEAS_APU27_GP, APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
    apu12set( TRIG_APU28_GP, APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
    apu12set( SYNC_APU29_GP, APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );

    gprclosek(  GPM_QMSB_TEMP_H_Tree,
                GPM_QMSB_TEMP_L_Tree    );

    cbitopen(   CBIT_AWG_to_APU26,
                CBIT_MEAS_to_APU27,
                CBIT_TRIG_to_APU28,
                CBIT_SYNC_to_APU29        );

    CPP_TT_LOGGING(1, 0, DSIndex);

    return( msSiteStat( MS_ALL ) );
}

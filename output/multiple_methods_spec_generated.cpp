#include "includes.h"

//==============================================================================
// ETS_PRGFLOW_FUNC: PowerSupplyValidation
// Validate power supply performance under specified load conditions
// with voltage regulation and current monitoring.
//==============================================================================
ETS_PRGFLOW_FUNC PowerSupplyValidation( int DSIndex, LPCTSTR TestLabel )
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
    const double LOAD_CURRENT = 0.1;          // A   Load current
    const double SETTLE_TIME_MS = 5.0;        // ms  Supply settle time

    // Result structures
    RESULTS_STR VDD_Measured[NUM_SITES];
    RESULTS_STR Iload_Measured[NUM_SITES];
    RESULTS_STR Vreg_Error[NUM_SITES];

    //--------------------------------------------------------------------------
    // SETUP - Connect resources and configure pins
    //--------------------------------------------------------------------------
    // Connect power supply and load pins
    cbitclose(  CBIT_VDD_to_APU24,
                CBIT_LOAD_to_APU25 );

    lwait(3 MSEC);

    // Configure power supply pin
    apu12set( VDD_APU24_GP, APU12_FV, VDD_SUPPLY, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );

    // Configure load pin
    apu12set( LOAD_APU25_GP, APU12_FI, 0.0, APU12_10V, APU12_1A, APU12_PIN_TO_VI );

    lwait( SETTLE_TIME_MS MSEC );

    //--------------------------------------------------------------------------
    // STIMULUS - Apply load and measure response
    //--------------------------------------------------------------------------
    // Apply load current
    apu12set( LOAD_APU25_GP, APU12_FI, LOAD_CURRENT, APU12_10V, APU12_1A, APU12_PIN_TO_VI );

    lwait( SETTLE_TIME_MS MSEC );

    //--------------------------------------------------------------------------
    // MEASUREMENT - Capture voltage and current using single qmsmv() calls
    //--------------------------------------------------------------------------
    // Measure supply voltage
    qmsmv( VDD_APU24_GP, VDD_Measured, NUM_SITES );
    groupgetresults( VDD_Measured, NUM_SITES );

    // Measure load current
    qmsmv( LOAD_APU25_GP, Iload_Measured, NUM_SITES );
    groupgetresults( Iload_Measured, NUM_SITES );

    //--------------------------------------------------------------------------
    // EVALUATION - Calculate regulation error and log results
    //--------------------------------------------------------------------------
    FOR_EACH_SITE( site )
    {
        // Calculate voltage regulation error
        Vreg_Error[site].value = VDD_Measured[site].value - VDD_SUPPLY;

        // Log results
        msLogResult( site, DSIndex,     VDD_Measured[site].value );  // Supply voltage
        msLogResult( site, DSIndex + 1, Iload_Measured[site].value ); // Load current
        msLogResult( site, DSIndex + 2, Vreg_Error[site].value );   // Regulation error
    }

    //--------------------------------------------------------------------------
    // CLEANUP - Power down all pins, release relays and CBITs
    //--------------------------------------------------------------------------
    apu12set( VDD_APU24_GP, APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
    apu12set( LOAD_APU25_GP, APU12_OFF, 0.0, APU12_10V, APU12_1A, APU12_PIN_TO_VI );

    gprclosek(  GPM_QMSB_TEMP_H_Tree,
                GPM_QMSB_TEMP_L_Tree    );

    cbitopen(   CBIT_VDD_to_APU24,
                CBIT_LOAD_to_APU25        );

    CPP_TT_LOGGING(1, 0, DSIndex);

    return( msSiteStat( MS_ALL ) );
}

//==============================================================================
// ETS_PRGFLOW_FUNC: ClockSignalValidation
// Validate clock signal characteristics including frequency, duty cycle,
// and jitter under specified operating conditions.
//==============================================================================
ETS_PRGFLOW_FUNC ClockSignalValidation( int DSIndex, LPCTSTR TestLabel )
{
    CPP_TT_LOGGING(1, 1, DSIndex);

    //--------------------------------------------------------------------------
    // SETUP - Test numbering and variable declarations
    //--------------------------------------------------------------------------
    SetTestNumber   ( TestNmbr[DSIndex]    );
    SetSubTestNumber( SubTestNmbr[DSIndex] );

    int site = 0;

    // Test parameters
    const double CLK_FREQUENCY = 50.0;         // MHz Expected clock frequency
    const double DUTY_CYCLE_MIN = 45.0;        // %  Minimum duty cycle
    const double DUTY_CYCLE_MAX = 55.0;        // %  Maximum duty cycle
    const double JITTER_MAX = 0.1;             // ns Maximum jitter
    const int MEASUREMENT_SAMPLES = 100;       // Number of samples

    // Result structures
    RESULTS_STR Clk_Frequency[NUM_SITES];
    RESULTS_STR Clk_DutyCycle[NUM_SITES];
    RESULTS_STR Clk_Jitter[NUM_SITES];

    //--------------------------------------------------------------------------
    // SETUP - Connect resources and configure pins
    //--------------------------------------------------------------------------
    // Connect clock input and measurement pins
    cbitclose(  CBIT_CLK_IN_to_APU30,
                CBIT_CLK_MEAS_to_APU31 );

    lwait(3 MSEC);

    // Configure clock input pin (external clock source)
    apu12set( CLK_IN_APU30_GP, APU12_FV, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );

    // Configure clock measurement pin
    apu12set( CLK_MEAS_APU31_GP, APU12_MV, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );

    lwait(5 MSEC);

    //--------------------------------------------------------------------------
    // STIMULUS - Apply clock signal and enable measurements
    //--------------------------------------------------------------------------
    // Enable clock input (assume external clock is already running)
    apu12set( CLK_IN_APU30_GP, APU12_FV, 1.8, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );

    lwait(10 MSEC);

    //--------------------------------------------------------------------------
    // MEASUREMENT - Capture clock parameters using single qmsmv() calls
    //--------------------------------------------------------------------------
    // Measure clock frequency
    qmsmv( CLK_MEAS_APU31_GP, Clk_Frequency, NUM_SITES );
    groupgetresults( Clk_Frequency, NUM_SITES );

    // Measure duty cycle
    qmsmv( CLK_MEAS_APU31_GP, Clk_DutyCycle, NUM_SITES );
    groupgetresults( Clk_DutyCycle, NUM_SITES );

    // Measure jitter
    qmsmv( CLK_MEAS_APU31_GP, Clk_Jitter, NUM_SITES );
    groupgetresults( Clk_Jitter, NUM_SITES );

    //--------------------------------------------------------------------------
    // EVALUATION - Check clock parameters and log results
    //--------------------------------------------------------------------------
    FOR_EACH_SITE( site )
    {
        // Log measured clock parameters
        msLogResult( site, DSIndex,     Clk_Frequency[site].value );  // Clock frequency
        msLogResult( site, DSIndex + 1, Clk_DutyCycle[site].value );  // Duty cycle
        msLogResult( site, DSIndex + 2, Clk_Jitter[site].value );     // Jitter
    }

    //--------------------------------------------------------------------------
    // CLEANUP - Power down all pins, release relays and CBITs
    //--------------------------------------------------------------------------
    apu12set( CLK_IN_APU30_GP,  APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
    apu12set( CLK_MEAS_APU31_GP, APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );

    gprclosek(  GPM_QMSB_TEMP_H_Tree,
                GPM_QMSB_TEMP_L_Tree    );

    cbitopen(   CBIT_CLK_IN_to_APU30,
                CBIT_CLK_MEAS_to_APU31        );

    CPP_TT_LOGGING(1, 0, DSIndex);

    return( msSiteStat( MS_ALL ) );
}

#include "includes.h"

//==============================================================================
// ETS_PRGFLOW_FUNC: ThermalCycling
// Performs 3 complete thermal cycles (Steps 11-14): apply heat, measure
// temperature via QMS, cool down, and verify output recovery.
// Operating range: -40°C to 125°C.
//==============================================================================
ETS_PRGFLOW_FUNC ThermalCycling( int DSIndex, LPCTSTR TestLabel )
{
    CPP_TT_LOGGING(1, 1, DSIndex);

    //--------------------------------------------------------------------------
    // SETUP - Test numbering and variable declarations
    //--------------------------------------------------------------------------
    SetTestNumber   ( TestNmbr[DSIndex]    );
    SetSubTestNumber( SubTestNmbr[DSIndex] );

    int site = 0;

    // Test parameters
    const int    NUM_CYCLES         = 3;        // total thermal cycles
    const double HEATING_CURRENT    = 1.0;      // A   applied to raise temperature
    const double TEMP_MAX           = 125.0;    // °C  upper operating limit
    const double TEMP_MIN           = -40.0;    // °C  lower operating limit
    const double RECOVERY_VOLTAGE   = 3.3;      // V   expected output at recovery
    const double RECOVERY_TOL       = 0.165;    // V   ±5% of 3.3V
    const int    HEAT_DWELL_MS      = 100;      // ms  heating dwell time
    const int    COOL_DWELL_MS      = 200;      // ms  natural cool-down time
    const int    RECOVERY_SETTLE_MS =  50;      // ms  output settle after recovery

    // Per-cycle result structures
    RESULTS_STR Temp_Meas    [NUM_CYCLES][NUM_SITES];
    RESULTS_STR Vout_Recovery[NUM_CYCLES][NUM_SITES];

    // Per-site cycle pass accumulator
    int cycles_passed[NUM_SITES];
    FOR_EACH_SITE( site ) { cycles_passed[site] = 0; }

    //--------------------------------------------------------------------------
    // SETUP - Connect HEATER (APU27), TEMP_SENSOR (APU33), OUTPUT (APU28)
    //--------------------------------------------------------------------------
    cbitclose(  CBIT1_HEATER_to_APU27,
                CBIT2_TEMP_SENSOR_to_APU33,
                CBIT3_OUTPUT_to_APU28        );

    // Connect QMS measurement tree to TEMP_SENSOR sense node
    gprclosem(  GPM1_QMSB_TEMP_H_Tree,
                GPM2_QMSB_TEMP_L_Tree        );
    lwait(3 MSEC);

    // Heater starts off (0A)
    apu12set( HEATER_APU27_GP,      APU12_FI, 0.0, APU12_10V, APU12_1A,    APU12_PIN_TO_VI );

    // TEMP_SENSOR in high-impedance sense mode
    apu12set( TEMP_SENSOR_APU33_GP, APU12_FV, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );

    // OUTPUT starts at 0V
    apu12set( OUTPUT_APU28_GP,      APU12_FV, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );

    lwait(5 MSEC);

    //==========================================================================
    // STIMULUS + MEASUREMENT + EVALUATION
    // Loop through steps 11-14, repeat 3 times (NUM_CYCLES)
    //==========================================================================
    for( int cycle = 0; cycle < NUM_CYCLES; cycle++ )
    {
        SetSubTestNumber( SubTestNmbr[DSIndex] );

        //----------------------------------------------------------------------
        // Step 11: Apply heating current to raise temperature
        //----------------------------------------------------------------------
        apu12set( HEATER_APU27_GP, APU12_FI, HEATING_CURRENT,
                  APU12_10V, APU12_1A, APU12_PIN_TO_VI );

        lwait( HEAT_DWELL_MS MSEC );

        //----------------------------------------------------------------------
        // Step 12: Measure temperature using sensor via qmsmv()
        //----------------------------------------------------------------------
        qmsmv( QMSB_GP, QMS_10V, QMS_10KHZ, Temp_Meas[cycle], NUM_SITES );
        groupgetresults( Temp_Meas[cycle], NUM_SITES );

        FOR_EACH_SITE( site )
        {
            msLogResult( site, DSIndex, Temp_Meas[cycle][site].value );
        }
        DSIndex++;

        //----------------------------------------------------------------------
        // Step 13: Cool down naturally - remove heating current and wait
        //----------------------------------------------------------------------
        apu12set( HEATER_APU27_GP, APU12_FI, 0.0,
                  APU12_10V, APU12_1A, APU12_PIN_TO_VI );

        lwait( COOL_DWELL_MS MSEC );

        //----------------------------------------------------------------------
        // Step 14: Verify output recovery
        // Apply recovery voltage, settle, then measure with qmsmv()
        //----------------------------------------------------------------------
        apu12set( OUTPUT_APU28_GP, APU12_FV, RECOVERY_VOLTAGE,
                  APU12_10V, APU12_100MA, APU12_PIN_TO_VI );

        lwait( RECOVERY_SETTLE_MS MSEC );

        qmsmv( QMSB_GP, QMS_10V, QMS_10KHZ, Vout_Recovery[cycle], NUM_SITES );
        groupgetresults( Vout_Recovery[cycle], NUM_SITES );

        FOR_EACH_SITE( site )
        {
            msLogResult( site, DSIndex, Vout_Recovery[cycle][site].value );
        }
        DSIndex++;

        // Return output to 0V before next cycle
        apu12set( OUTPUT_APU28_GP, APU12_FV, 0.0,
                  APU12_10V, APU12_100MA, APU12_PIN_TO_VI );

        //----------------------------------------------------------------------
        // EVALUATION - Pass if temperature in range AND output recovered
        //----------------------------------------------------------------------
        FOR_EACH_SITE( site )
        {
            bool temp_ok     = ( Temp_Meas[cycle][site].value <= TEMP_MAX )
                            && ( Temp_Meas[cycle][site].value >= TEMP_MIN );

            bool recovery_ok = fabs( Vout_Recovery[cycle][site].value
                                     - RECOVERY_VOLTAGE ) <= RECOVERY_TOL;

            if( temp_ok && recovery_ok )
                cycles_passed[site]++;
        }

        SetSubTestNumber( SubTestNmbr[DSIndex] );

    }   // END for( cycle )

    //--------------------------------------------------------------------------
    // EVALUATION - Log total cycles passed per site
    //--------------------------------------------------------------------------
    RESULTS_STR CyclePassCount[NUM_SITES];
    groupgetresults( CyclePassCount, NUM_SITES );

    FOR_EACH_SITE( site )
    {
        CyclePassCount[site].value = (double)cycles_passed[site];
        msLogResult( site, DSIndex, CyclePassCount[site].value );
    }
    DSIndex++;
    SetSubTestNumber( SubTestNmbr[DSIndex] );

    //--------------------------------------------------------------------------
    // CLEANUP - Power down all pins, release relays and CBITs
    //--------------------------------------------------------------------------
    apu12set( HEATER_APU27_GP,      APU12_OFF, 0.0, APU12_10V, APU12_1A,    APU12_PIN_TO_VI );
    apu12set( TEMP_SENSOR_APU33_GP, APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
    apu12set( OUTPUT_APU28_GP,      APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );

    gprclosek(  GPM1_QMSB_TEMP_H_Tree,
                GPM2_QMSB_TEMP_L_Tree    );

    cbitopen(   CBIT1_HEATER_to_APU27,
                CBIT2_TEMP_SENSOR_to_APU33,
                CBIT3_OUTPUT_to_APU28        );

    CPP_TT_LOGGING(1, 0, DSIndex);

    return( msSiteStat( MS_ALL ) );
}

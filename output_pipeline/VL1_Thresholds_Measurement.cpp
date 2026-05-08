#include "testmethod.hpp"
#include "tmMap.h"
#include "serial.h"
#include "sp100.h"
#include "qms.h"
#include "relay.h"
#include "dpinforce.h"

//============================================================
// Test Method: VL1 Thresholds Measurement
// Measures the VL1 rising and falling threshold voltages
// on the Main Bus Monitor
//============================================================
ETS_PRGFLOW_FUNC VL1_Thresholds_Measurement(ETS_PRGFLOW_ARGS)
{
    //------------------------------------------------------------
    // SETUP
    //------------------------------------------------------------

    // Close relays to connect VBB supply to APU
    cbitclose(  CBIT1_VBB_to_APU );

    // Close relays to connect SPI digital pins
    cbitclose(  CBIT37_SCLK_to_DPIN,
                CBIT38_SDATA_to_DPIN );

    // Close relays to connect ENA and DISB digital pins
    cbitclose(  CBIT30_ENA_to_DPIN,
                CBIT31_DISB_to_DPIN );

    // Connect MISO/ATB to QMS measurement bus
    gprclosem(  GPM20_QMSBH_Tree,
                GPM21_QMSBH_Tree,
                GPM22_QMSBH_Tree );

    lwait(3 MSEC);

    // Configure VBB supply - main bus supply
    sp100set( VBB_SP100_GP, SP100_FV, 12.0, SP100_30V, SP100_500MA );
    lwait(5 MSEC);

    // Assert ENA high to enable device
    dpinforce( ENA_DPIN_GP, DPINFORCE_HIGH );
    lwait(1 MSEC);

    // De-assert DISB (active low disable - set high for normal operation)
    dpinforce( DISB_DPIN_GP, DPINFORCE_HIGH );
    lwait(1 MSEC);

    // Enter test mode via SPI sequence
    Test_Mode_Key();

    // Configure supply control register - enable ATB on MISO
    tmMap.tm_supa.b.tm_en_atb_miso = 1;
    tmMap.tm_supa.b.tm_hiz_miso    = 1;
    serial.write( tmMap.tm_supa );

    // Configure MISO MUX to route VL1 comparator output to MISO ATB
    tmMap.tm_miso_mux.b.tm_miso_mux_sel = 0x01;   // select VL1 threshold monitor
    serial.write( tmMap.tm_miso_mux );

    // Override POR to keep device in known state
    tmMap.tm_por_override.b.tm_por_ovrd_en = 1;
    serial.write( tmMap.tm_por_override );

    serial.run();
    lwait(2 MSEC);

    //------------------------------------------------------------
    // STIMULUS & MEASUREMENT - VL1 Rising Threshold
    //------------------------------------------------------------

    // Ramp VBB from 0V upward to find VL1 rising threshold
    // Start below expected threshold
    sp100set( VBB_SP100_GP, SP100_FV, 0.5, SP100_30V, SP100_500MA );
    lwait(2 MSEC);

    // Configure QMS for voltage measurement on MISO ATB
    qmsadcmode( QMSB_GP, QMS_ADC16 );

    // Sweep VBB upward in fine steps to capture VL1 rising threshold
    double vbb_step_rise = 0.0;
    double vl1_rise_threshold[NUM_SITES];
    bool   vl1_rise_found[NUM_SITES];

    FOR_EACH_SITE(site)
    {
        vl1_rise_threshold[site] = 0.0;
        vl1_rise_found[site]     = false;
    }

    for(int step = 1; step <= 120; step++)
    {
        vbb_step_rise = 0.5 + (step * 0.05);   // sweep 0.55V to 6.5V in 50mV steps

        sp100set( VBB_SP100_GP, SP100_FV, vbb_step_rise, SP100_30V, SP100_500MA );
        lwait(1 MSEC);

        // Measure MISO ATB output (comparator output toggles at threshold)
        qmsmv( QMSB_GP, QMS_ADC16 );
        groupgetresults( miso_voltage_rise, NUM_SITES );

        FOR_EACH_SITE(site)
        {
            // Comparator output transitions high when VBB crosses VL1 rising threshold
            if( (!vl1_rise_found[site]) && (miso_voltage_rise[site].value > 1.5) )
            {
                vl1_rise_threshold[site] = vbb_step_rise;
                vl1_rise_found[site]     = true;
            }
        }
    }

    //------------------------------------------------------------
    // STIMULUS & MEASUREMENT - VL1 Falling Threshold
    //------------------------------------------------------------

    // Start from above threshold and ramp down to find VL1 falling threshold
    sp100set( VBB_SP100_GP, SP100_FV, 6.5, SP100_30V, SP100_500MA );
    lwait(2 MSEC);

    double vbb_step_fall = 0.0;
    double vl1_fall_threshold[NUM_SITES];
    bool   vl1_fall_found[NUM_SITES];

    FOR_EACH_SITE(site)
    {
        vl1_fall_threshold[site] = 0.0;
        vl1_fall_found[site]     = false;
    }

    for(int step = 1; step <= 120; step++)
    {
        vbb_step_fall = 6.5 - (step * 0.05);   // sweep 6.45V down to 0.5V in 50mV steps

        sp100set( VBB_SP100_GP, SP100_FV, vbb_step_fall, SP100_30V, SP100_500MA );
        lwait(1 MSEC);

        // Measure MISO ATB output
        qmsmv( QMSB_GP, QMS_ADC16 );
        groupgetresults( miso_voltage_fall, NUM_SITES );

        FOR_EACH_SITE(site)
        {
            // Comparator output transitions low when VBB crosses VL1 falling threshold
            if( (!vl1_fall_found[site]) && (miso_voltage_fall[site].value < 1.5) )
            {
                vl1_fall_threshold[site] = vbb_step_fall;
                vl1_fall_found[site]     = true;
            }
        }
    }

    //------------------------------------------------------------
    // EVALUATION - VL1 Thresholds
    //------------------------------------------------------------

    // Define specification limits for VL1 thresholds
    const double VL1_RISE_MIN = 1.80;   // V - minimum rising threshold
    const double VL1_RISE_MAX = 2.20;   // V - maximum rising threshold
    const double VL1_FALL_MIN = 1.60;   // V - minimum falling threshold
    const double VL1_FALL_MAX = 2.10;   // V - maximum falling threshold
    const double VL1_HYS_MIN  = 0.050;  // V - minimum hysteresis
    const double VL1_HYS_MAX  = 0.400;  // V - maximum hysteresis

    double vl1_hysteresis[NUM_SITES];

    FOR_EACH_SITE(site)
    {
        vl1_hysteresis[site] = vl1_rise_threshold[site] - vl1_fall_threshold[site];

        // Log VL1 rising threshold result
        datalog_result( "VL1_Rise_Threshold",
                        vl1_rise_threshold[site],
                        VL1_RISE_MIN,
                        VL1_RISE_MAX,
                        "V",
                        site );

        // Log VL1 falling threshold result
        datalog_result( "VL1_Fall_Threshold",
                        vl1_fall_threshold[site],
                        VL1_FALL_MIN,
                        VL1_FALL_MAX,
                        "V",
                        site );

        // Log VL1 hysteresis result
        datalog_result( "VL1_Hysteresis",
                        vl1_hysteresis[site],
                        VL1_HYS_MIN,
                        VL1_HYS_MAX,
                        "V",
                        site );
    }

    //------------------------------------------------------------
    // CLEANUP
    //------------------------------------------------------------

    // Turn off QMS ADC
    qmsadcmode( QMSB_GP, QMS_ADC_OFF );

    // De-assert digital pins
    dpinforce( ENA_DPIN_GP,  DPINFORCE_OFF );
    dpinforce( DISB_DPIN_GP, DPINFORCE_OFF );

    // Turn off VBB supply
    sp100set( VBB_SP100_GP, SP100_OFF, 0.0, SP100_30V, SP100_500MA );
    lwait(2 MSEC);

    // Open QMS relay tree - mirror of gprclosem in setup
    gprclosek(  GPM20_QMSBH_Tree,
                GPM21_QMSBH_Tree,
                GPM22_QMSBH_Tree );

    // Open digital pin relays - mirror of cbitclose in setup
    cbitopen(   CBIT30_ENA_to_DPIN,
                CBIT31_DISB_to_DPIN );

    cbitopen(   CBIT37_SCLK_to_DPIN,
                CBIT38_SDATA_to_DPIN );

    // Open VBB relay - mirror of cbitclose in setup
    cbitopen(   CBIT1_VBB_to_APU );

    lwait(1 MSEC);
}


//============================================================
// Test Method: VL2 Thresholds Measurement
// Measures the VL2 rising and falling threshold voltages
// on the Main Bus Monitor
//============================================================
ETS_PRGFLOW_FUNC VL2_Thresholds_Measurement(ETS_PRGFLOW_ARGS)
{
    //------------------------------------------------------------
    // SETUP
    //------------------------------------------------------------

    // Close relays to connect VBB supply to APU
    cbitclose(  CBIT1_VBB_to_APU );

    // Close relays to connect SPI digital pins
    cbitclose(  CBIT37_SCLK_to_DPIN,
                CBIT38_SDATA_to_DPIN );

    // Close relays to connect ENA and DISB digital pins
    cbitclose(  CBIT30_ENA_to_DPIN,
                CBIT31_DISB_to_DPIN );

    // Connect MISO/ATB to QMS measurement bus
    gprclosem(  GPM20_QMSBH_Tree,
                GPM21_QMSBH_Tree,
                GPM22_QMSBH_Tree );

    lwait(3 MSEC);

    // Configure VBB supply - main bus supply
    sp100set( VBB_SP100_GP, SP100_FV, 12.0, SP100_30V, SP100_500MA );
    lwait(5 MSEC);

    // Assert ENA high to enable device
    dpinforce( ENA_DPIN_GP, DPINFORCE_HIGH );
    lwait(1 MSEC);

    // De-assert DISB (active low disable - set high for normal operation)
    dpinforce( DISB_DPIN_GP, DPINFORCE_HIGH );
    lwait(1 MSEC);

    // Enter test mode via SPI sequence
    Test_Mode_Key();

    // Configure supply control register - enable ATB on MISO
    tmMap.tm_supa.b.tm_en_atb_miso = 1;
    tmMap.tm_supa.b.tm_hiz_miso    = 1;
    serial.write( tmMap.tm_supa );

    // Configure MISO MUX to route VL2 comparator output to MISO ATB
    tmMap.tm_miso_mux.b.tm_miso_mux_sel = 0x02;   // select VL2 threshold monitor
    serial.write( tmMap.tm_miso_mux );

    // Override POR to keep device in known state
    tmMap.tm_por_override.b.tm_por_ovrd_en = 1;
    serial.write( tmMap.tm_por_override );

    serial.run();
    lwait(2 MSEC);

    //------------------------------------------------------------
    // STIMULUS & MEASUREMENT - VL2 Rising Threshold
    //------------------------------------------------------------

    // Ramp VBB from 0V upward to find VL2 rising threshold
    // Start below expected threshold
    sp100set( VBB_SP100_GP, SP100_FV, 0.5, SP100_30V, SP100_500MA );
    lwait(2 MSEC);

    // Configure QMS for voltage measurement on MISO ATB
    qmsadcmode( QMSB_GP, QMS_ADC16 );

    // Sweep VBB upward in fine steps to capture VL2 rising threshold
    double vbb_step_rise = 0.0;
    double vl2_rise_threshold[NUM_SITES];
    bool   vl2_rise_found[NUM_SITES];

    FOR_EACH_SITE(site)
    {
        vl2_rise_threshold[site] = 0.0;
        vl2_rise_found[site]     = false;
    }

    for(int step = 1; step <= 200; step++)
    {
        vbb_step_rise = 0.5 + (step * 0.05);   // sweep 0.55V to 10.5V in 50mV steps

        sp100set( VBB_SP100_GP, SP100_FV, vbb_step_rise, SP100_30V, SP100_500MA );
        lwait(1 MSEC);

        // Measure MISO ATB output (comparator output toggles at threshold)
        qmsmv( QMSB_GP, QMS_ADC16 );
        groupgetresults( miso_voltage_rise, NUM_SITES );

        FOR_EACH_SITE(site)
        {
            // Comparator output transitions high when VBB crosses VL2 rising threshold
            if( (!vl2_rise_found[site]) && (miso_voltage_rise[site].value > 1.5) )
            {
                vl2_rise_threshold[site] = vbb_step_rise;
                vl2_rise_found[site]     = true;
            }
        }
    }

    //------------------------------------------------------------
    // STIMULUS & MEASUREMENT - VL2 Falling Threshold
    //------------------------------------------------------------

    // Start from above threshold and ramp down to find VL2 falling threshold
    sp100set( VBB_SP100_GP, SP100_FV, 10.5, SP100_30V, SP100_500MA );
    lwait(2 MSEC);

    double vbb_step_fall = 0.0;
    double vl2_fall_threshold[NUM_SITES];
    bool   vl2_fall_found[NUM_SITES];

    FOR_EACH_SITE(site)
    {
        vl2_fall_threshold[site] = 0.0;
        vl2_fall_found[site]     = false;
    }

    for(int step = 1; step <= 200; step++)
    {
        vbb_step_fall = 10.5 - (step * 0.05);   // sweep 10.45V down to 0.5V in 50mV steps

        sp100set( VBB_SP100_GP, SP100_FV, vbb_step_fall, SP100_30V, SP100_500MA );
        lwait(1 MSEC);

        // Measure MISO ATB output
        qmsmv( QMSB_GP, QMS_ADC16 );
        groupgetresults( miso_voltage_fall, NUM_SITES );

        FOR_EACH_SITE(site)
        {
            // Comparator output transitions low when VBB crosses VL2 falling threshold
            if( (!vl2_fall_found[site]) && (miso_voltage_fall[site].value < 1.5) )
            {
                vl2_fall_threshold[site] = vbb_step_fall;
                vl2_fall_found[site]     = true;
            }
        }
    }

    //------------------------------------------------------------
    // EVALUATION - VL2 Thresholds
    //------------------------------------------------------------

    // Define specification limits for VL2 thresholds
    const double VL2_RISE_MIN = 3.60;   // V - minimum rising threshold
    const double VL2_RISE_MAX = 4.40;   // V - maximum rising threshold
    const double VL2_FALL_MIN = 3.40;   // V - minimum falling threshold
    const double VL2_FALL_MAX = 4.20;   // V - maximum falling threshold
    const double VL2_HYS_MIN  = 0.050;  // V - minimum hysteresis
    const double VL2_HYS_MAX  = 0.500;  // V - maximum hysteresis

    double vl2_hysteresis[NUM_SITES];

    FOR_EACH_SITE(site)
    {
        vl2_hysteresis[site] = vl2_rise_threshold[site] - vl2_fall_threshold[site];

        // Log VL2 rising threshold result
        datalog_result( "VL2_Rise_Threshold",
                        vl2_rise_threshold[site],
                        VL2_RISE_MIN,
                        VL2_RISE_MAX,
                        "V",
                        site );

        // Log VL2 falling threshold result
        datalog_result( "VL2_Fall_Threshold",
                        vl2_fall_threshold[site],
                        VL2_FALL_MIN,
                        VL2_FALL_MAX,
                        "V",
                        site );

        // Log VL2 hysteresis result
        datalog_result( "VL2_Hysteresis",
                        vl2_hysteresis[site],
                        VL2_HYS_MIN,
                        VL2_HYS_MAX,
                        "V",
                        site );
    }

    //------------------------------------------------------------
    // CLEANUP
    //------------------------------------------------------------

    // Turn off QMS ADC
    qmsadcmode( QMSB_GP, QMS_ADC_OFF );

    // De-assert digital pins
    dpinforce( ENA_DPIN_GP,  DPINFORCE_OFF );
    dpinforce( DISB_DPIN_GP, DPINFORCE_OFF );

    // Turn off VBB supply
    sp100set( VBB_SP100_GP, SP100_OFF, 0.0, SP100_30V, SP100_500MA );
    lwait(2 MSEC);

    // Open QMS relay tree - mirror of gprclosem in setup
    gprclosek(  GPM20_QMSBH_Tree,
                GPM21_QMSBH_Tree,
                GPM22_QMSBH_Tree );

    // Open digital pin relays - mirror of cbitclose in setup
    cbitopen(   CBIT30_ENA_to_DPIN,
                CBIT31_DISB_to_DPIN );

    cbitopen(   CBIT37_SCLK_to_DPIN,
                CBIT38_SDATA_to_DPIN );

    // Open VBB relay - mirror of cbitclose in setup
    cbitopen(   CBIT1_VBB_to_APU );

    lwait(1 MSEC);
}
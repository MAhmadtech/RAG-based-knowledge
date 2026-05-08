#include "testmethod.hpp"
#include "tmMap.h"
#include "serial.h"
#include "ets_prgflow.h"

// ============================================================
// Test Method: NAD Bias Current Measurement
// Section 10.2.1
// ============================================================
ETS_PRGFLOW_FUNC(NAD_Bias_Current_Measurement)
{
    // --------------------------------------------------------
    // SETUP
    // --------------------------------------------------------

    // Close relays to connect VBB to APU and analog test bus
    cbitclose(  CBIT1_VBB_to_APU,
                CBIT2_NC_ATB_to_APU );

    // Connect digital control pins
    cbitclose(  CBIT37_ENA_to_DPIN,
                CBIT38_DISB_to_DPIN,
                CBIT39_SCLK_to_DPIN,
                CBIT40_SDATA_to_DPIN );

    // Connect MISO measurement path to QMS
    gprclosem(  GPM20_QMSBH_Tree,
                GPM21_QMSBH_Tree,
                GPM22_QMSBH_Tree );

    lwait(3 MSEC);

    // Configure VBB power supply (APU25)
    sp100set( VBB_APU_GP, SP100_FV, 12.0, SP100_30V, SP100_100MA, SP100_PIN_TO_VI );
    lwait(5 MSEC);

    // Configure digital pins for ENA and DISB
    dpinforce( ENA_DPIN_GP,  DPIN_HIGH );
    dpinforce( DISB_DPIN_GP, DPIN_LOW  );
    lwait(1 MSEC);

    // Enter test mode
    Test_Mode_Key();

    // Configure test mode registers for NAD bias current measurement
    // Enable ATB on NC_ATB pin
    tmMap.treg_12.b.tm_en_atb1 = 1;
    serial.write(tmMap.treg_12);

    // Select NAD bias current output on ATB
    tmMap.treg_09.b.tm_nad_bias_atb_sel = 1;
    serial.write(tmMap.treg_09);

    // Enable MISO as ATB output for measurement
    tmMap.treg_12.b.tm_hiz_miso    = 1;
    tmMap.treg_12.b.tm_en_atb_miso = 1;
    serial.write(tmMap.treg_12);

    // Configure MISO MUX to route NAD bias current signal
    tmMap.treg_13.b.tm_miso_mux_sel = 1;
    serial.write(tmMap.treg_13);

    // Override POR to ensure stable operation
    tmMap.treg_31.b.tm_por_override = 1;
    serial.write(tmMap.treg_31);

    serial.run();
    lwait(2 MSEC);

    // --------------------------------------------------------
    // STIMULUS
    // --------------------------------------------------------

    // Force OUT1 (APU27) to provide bias reference voltage
    sp100set( OUT1_APU_GP, SP100_FV, 1.2, SP100_10V, SP100_10MA, SP100_PIN_TO_VI );
    lwait(2 MSEC);

    // Configure QMS for current measurement via MISO ATB path
    qmsadcmode( QMSB_GP, QMS_ADC16 );
    lwait(1 MSEC);

    // --------------------------------------------------------
    // MEASUREMENT
    // --------------------------------------------------------

    // Measure NAD bias current through MISO ATB (APU32)
    // Use qmsmv to capture voltage across known sense element
    double nad_bias_voltage[NUM_SITES];
    double nad_bias_current[NUM_SITES];

    qmsmv( QMSB_GP, nad_bias_voltage, NUM_SITES );
    lwait(1 MSEC);

    groupgetresults( nad_bias_voltage, NUM_SITES );

    // --------------------------------------------------------
    // EVALUATION
    // --------------------------------------------------------

    // NAD bias current specification:
    //   Typical: 10 uA
    //   Min:      8 uA
    //   Max:     12 uA
    // Convert measured voltage to current (assuming 100k sense resistor on ATB)
    const double SENSE_RESISTOR_OHMS = 100000.0;
    const double NAD_IBIAS_MIN_A     = 8.0e-6;
    const double NAD_IBIAS_MAX_A     = 12.0e-6;

    FOR_EACH_SITE(site)
    {
        nad_bias_current[site] = nad_bias_voltage[site] / SENSE_RESISTOR_OHMS;

        if ( nad_bias_current[site] < NAD_IBIAS_MIN_A ||
             nad_bias_current[site] > NAD_IBIAS_MAX_A )
        {
            site_fail(site);
        }

        datalog_result( "NAD_Bias_Current_uA",
                        nad_bias_current[site] * 1.0e6,
                        NAD_IBIAS_MIN_A * 1.0e6,
                        NAD_IBIAS_MAX_A * 1.0e6,
                        site );
    }

    // --------------------------------------------------------
    // CLEANUP
    // --------------------------------------------------------

    // Power down stimulus supply
    sp100set( OUT1_APU_GP, SP100_OFF, 0.0, SP100_10V, SP100_10MA, SP100_PIN_TO_VI );

    // Power down VBB
    sp100set( VBB_APU_GP, SP100_OFF, 0.0, SP100_30V, SP100_100MA, SP100_PIN_TO_VI );

    // Release digital pins
    dpinforce( ENA_DPIN_GP,  DPIN_LOW );
    dpinforce( DISB_DPIN_GP, DPIN_LOW );

    // Disable QMS ADC
    qmsadcmode( QMSB_GP, QMS_ADC_OFF );

    // Open QMS relay tree (mirror of gprclosem)
    gprclosek(  GPM20_QMSBH_Tree,
                GPM21_QMSBH_Tree,
                GPM22_QMSBH_Tree );

    // Open all relays closed in setup (mirror order)
    cbitopen(   CBIT39_SCLK_to_DPIN,
                CBIT40_SDATA_to_DPIN,
                CBIT37_ENA_to_DPIN,
                CBIT38_DISB_to_DPIN );

    cbitopen(   CBIT1_VBB_to_APU,
                CBIT2_NC_ATB_to_APU );
}


// ============================================================
// Test Method: VREF_NTC Accuracy Measurement
// Section 10.3.1
// ============================================================
ETS_PRGFLOW_FUNC(VREF_NTC_Accuracy_Measurement)
{
    // --------------------------------------------------------
    // SETUP
    // --------------------------------------------------------

    // Close relays to connect VBB and TEMP_SENSOR ATB to APU
    cbitclose(  CBIT1_VBB_to_APU,
                CBIT3_TEMP_SENSOR_to_APU );

    // Connect digital control pins for SPI interface
    cbitclose(  CBIT37_ENA_to_DPIN,
                CBIT38_DISB_to_DPIN,
                CBIT39_SCLK_to_DPIN,
                CBIT40_SDATA_to_DPIN );

    // Connect MISO measurement path to QMS
    gprclosem(  GPM20_QMSBH_Tree,
                GPM21_QMSBH_Tree,
                GPM22_QMSBH_Tree );

    lwait(3 MSEC);

    // Configure VBB power supply (APU25)
    sp100set( VBB_APU_GP, SP100_FV, 12.0, SP100_30V, SP100_100MA, SP100_PIN_TO_VI );
    lwait(5 MSEC);

    // Assert ENA, deassert DISB
    dpinforce( ENA_DPIN_GP,  DPIN_HIGH );
    dpinforce( DISB_DPIN_GP, DPIN_LOW  );
    lwait(1 MSEC);

    // Enter test mode
    Test_Mode_Key();

    // Enable TEMP_SENSOR ATB path (APU33)
    tmMap.treg_12.b.tm_en_atb1 = 1;
    serial.write(tmMap.treg_12);

    // Select VREF_NTC on ATB mux
    tmMap.treg_09.b.tm_ntc_vref_atb_sel = 1;
    serial.write(tmMap.treg_09);

    // Route VREF_NTC to MISO for measurement
    tmMap.treg_12.b.tm_hiz_miso    = 1;
    tmMap.treg_12.b.tm_en_atb_miso = 1;
    serial.write(tmMap.treg_12);

    // Configure MISO MUX to select NTC reference voltage path
    tmMap.treg_13.b.tm_miso_mux_sel = 2;
    serial.write(tmMap.treg_13);

    // Override POR for stable measurement
    tmMap.treg_31.b.tm_por_override = 1;
    serial.write(tmMap.treg_31);

    serial.run();
    lwait(2 MSEC);

    // --------------------------------------------------------
    // STIMULUS
    // --------------------------------------------------------

    // No external stimulus required; VREF_NTC is internally generated
    // Allow internal reference to settle
    lwait(5 MSEC);

    // Configure QMS for voltage measurement
    qmsadcmode( QMSB_GP, QMS_ADC16 );
    lwait(1 MSEC);

    // --------------------------------------------------------
    // MEASUREMENT
    // --------------------------------------------------------

    // Measure VREF_NTC voltage via MISO ATB (APU32)
    double vref_ntc_voltage[NUM_SITES];

    qmsmv( QMSB_GP, vref_ntc_voltage, NUM_SITES );
    lwait(1 MSEC);

    groupgetresults( vref_ntc_voltage, NUM_SITES );

    // --------------------------------------------------------
    // EVALUATION
    // --------------------------------------------------------

    // VREF_NTC specification:
    //   Typical: 1.200 V
    //   Min:     1.164 V  (-3% accuracy)
    //   Max:     1.236 V  (+3% accuracy)
    const double VREF_NTC_TYP_V = 1.200;
    const double VREF_NTC_MIN_V = 1.164;
    const double VREF_NTC_MAX_V = 1.236;

    FOR_EACH_SITE(site)
    {
        if ( vref_ntc_voltage[site] < VREF_NTC_MIN_V ||
             vref_ntc_voltage[site] > VREF_NTC_MAX_V )
        {
            site_fail(site);
        }

        // Calculate accuracy error in percent
        double accuracy_pct = ( (vref_ntc_voltage[site] - VREF_NTC_TYP_V) /
                                  VREF_NTC_TYP_V ) * 100.0;

        datalog_result( "VREF_NTC_V",
                        vref_ntc_voltage[site],
                        VREF_NTC_MIN_V,
                        VREF_NTC_MAX_V,
                        site );

        datalog_result( "VREF_NTC_Accuracy_pct",
                        accuracy_pct,
                        -3.0,
                         3.0,
                        site );
    }

    // --------------------------------------------------------
    // CLEANUP
    // --------------------------------------------------------

    // Power down VBB
    sp100set( VBB_APU_GP, SP100_OFF, 0.0, SP100_30V, SP100_100MA, SP100_PIN_TO_VI );

    // Release digital pins
    dpinforce( ENA_DPIN_GP,  DPIN_LOW );
    dpinforce( DISB_DPIN_GP, DPIN_LOW );

    // Disable QMS ADC
    qmsadcmode( QMSB_GP, QMS_ADC_OFF );

    // Open QMS relay tree (mirror of gprclosem)
    gprclosek(  GPM20_QMSBH_Tree,
                GPM21_QMSBH_Tree,
                GPM22_QMSBH_Tree );

    // Open all relays closed in setup (mirror order)
    cbitopen(   CBIT39_SCLK_to_DPIN,
                CBIT40_SDATA_to_DPIN,
                CBIT37_ENA_to_DPIN,
                CBIT38_DISB_to_DPIN );

    cbitopen(   CBIT1_VBB_to_APU,
                CBIT3_TEMP_SENSOR_to_APU );
}
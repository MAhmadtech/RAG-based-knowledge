#include "testmethod.hpp"
#include "tmMap.h"
#include "serial.h"
#include "ets_prgflow.h"

// ============================================================
// Test Method: NTC Interface - VREF_NTC Accuracy Measurement
// Section 10.3.1
// ============================================================
ETS_PRGFLOW_FUNC(VREF_NTC_Accuracy_Measurement)
{
    // --------------------------------------------------------
    // SETUP
    // --------------------------------------------------------

    // Close relays to connect VBB to APU and analog test bus
    cbitclose(  CBIT1_VBB_to_APU,
                CBIT2_NC_ATB_to_APU );

    // Close relays to connect SPI digital pins
    cbitclose(  CBIT37_SCLK_to_DPIN,
                CBIT38_SDATA_to_DPIN,
                CBIT30_ENA_to_DPIN,
                CBIT31_DISB_to_DPIN );

    // Connect MISO measurement path to QMS
    gprclosem(  GPM20_QMSBH_Tree,
                GPM21_QMSBH_Tree,
                GPM22_QMSBH_Tree );

    lwait(3 MSEC);

    // Power up VBB supply
    sp100set( VBB_APU, SP100_FV, 12.0, SP100_30V, SP100_100MA );
    lwait(5 MSEC);

    // Assert ENA high to enable device
    dpinforce( ENA_DPIN, DPINFORCE_HIGH );
    lwait(2 MSEC);

    // Enter test mode via SPI sequence
    Test_Mode_Key();

    // Configure MISO as analog test bus output for VREF_NTC
    tmMap.treg_12.b.tm_hiz_miso   = 1;
    tmMap.treg_12.b.tm_en_atb_miso = 1;
    serial.write(tmMap.treg_12);

    // Select VREF_NTC on MISO multiplexer (address 13)
    tmMap.tm_miso_mux.b.miso_mux_sel = 0x01;   // Select VREF_NTC channel
    serial.write(tmMap.tm_miso_mux);

    // Enable supply control register (address 12)
    tmMap.tm_supa.b.supa_en = 1;
    serial.write(tmMap.tm_supa);

    // Override POR to keep device in known state (address 31)
    tmMap.tm_por_override.b.por_ovrd = 1;
    serial.write(tmMap.tm_por_override);

    serial.run();
    lwait(5 MSEC);

    // --------------------------------------------------------
    // STIMULUS
    // --------------------------------------------------------

    // Force NC_ATB / TEMP_SENSOR pin to known bias for NTC reference
    sp100set( NC_ATB_APU, SP100_FV, 1.0, SP100_10V, SP100_10MA );
    lwait(2 MSEC);

    // --------------------------------------------------------
    // MEASUREMENT
    // --------------------------------------------------------

    // Measure VREF_NTC voltage via MISO analog test bus using QMS
    double vref_ntc_result[NUM_SITES];
    qmsmv( MISO_APU, vref_ntc_result, NUM_SITES );
    lwait(1 MSEC);

    groupgetresults( vref_ntc_result, NUM_SITES );

    // --------------------------------------------------------
    // EVALUATION
    // --------------------------------------------------------

    // VREF_NTC specification: nominal 1.2V, tolerance +/-3%
    const double VREF_NTC_NOM  = 1.200;   // V
    const double VREF_NTC_MIN  = 1.164;   // V  (-3%)
    const double VREF_NTC_MAX  = 1.236;   // V  (+3%)

    FOR_EACH_SITE(site)
    {
        double measured = vref_ntc_result[site];

        if( measured >= VREF_NTC_MIN && measured <= VREF_NTC_MAX )
        {
            site_pass(site);
        }
        else
        {
            site_fail(site);
        }

        datalog_result( site,
                        "VREF_NTC_Accuracy",
                        measured,
                        VREF_NTC_MIN,
                        VREF_NTC_MAX,
                        "V" );
    }

    // --------------------------------------------------------
    // CLEANUP
    // --------------------------------------------------------

    // Turn off NTC bias stimulus
    sp100set( NC_ATB_APU, SP100_OFF, 0.0, SP100_10V, SP100_10MA );

    // Deassert ENA
    dpinforce( ENA_DPIN, DPINFORCE_LOW );
    lwait(1 MSEC);

    // Power down VBB
    sp100set( VBB_APU, SP100_OFF, 0.0, SP100_30V, SP100_100MA );

    // Open QMS relay path (mirror of gprclosem)
    gprclosek(  GPM20_QMSBH_Tree,
                GPM21_QMSBH_Tree,
                GPM22_QMSBH_Tree );

    // Open digital pin relays (mirror of cbitclose)
    cbitopen(   CBIT37_SCLK_to_DPIN,
                CBIT38_SDATA_to_DPIN,
                CBIT30_ENA_to_DPIN,
                CBIT31_DISB_to_DPIN );

    // Open supply and ATB relays (mirror of cbitclose)
    cbitopen(   CBIT1_VBB_to_APU,
                CBIT2_NC_ATB_to_APU );

    lwait(2 MSEC);
}


// ============================================================
// Test Method: Supplies Testing - Power Up Time Measurement
// Section 10.4.1
// ============================================================
ETS_PRGFLOW_FUNC(Supply_PowerUp_Time_Measurement)
{
    // --------------------------------------------------------
    // SETUP
    // --------------------------------------------------------

    // Close relays to connect VBB supply and output measurement pins
    cbitclose(  CBIT1_VBB_to_APU,
                CBIT2_OUT1_to_APU,
                CBIT3_OUT2_to_APU );

    // Close relays for SPI digital control pins
    cbitclose(  CBIT37_SCLK_to_DPIN,
                CBIT38_SDATA_to_DPIN,
                CBIT30_ENA_to_DPIN,
                CBIT31_DISB_to_DPIN );

    // Connect output measurement path to QMS for timing capture
    gprclosem(  GPM20_QMSBH_Tree,
                GPM21_QMSBH_Tree,
                GPM22_QMSBH_Tree );

    lwait(3 MSEC);

    // Pre-configure digital pins to known de-asserted state
    dpinforce( ENA_DPIN,  DPINFORCE_LOW );
    dpinforce( DISB_DPIN, DPINFORCE_HIGH );
    lwait(1 MSEC);

    // --------------------------------------------------------
    // STIMULUS
    // --------------------------------------------------------

    // Step 1: Apply VBB supply - record T0 start reference
    sp100set( VBB_APU, SP100_FV, 12.0, SP100_30V, SP100_100MA );
    lwait(1 MSEC);

    // Step 2: Assert ENA to initiate power-up sequence
    dpinforce( ENA_DPIN, DPINFORCE_HIGH );

    // Record approximate software timestamp for power-up initiation
    // Hardware timing captured via QMS ADC waveform below
    lwait(1 MSEC);

    // Step 3: Configure QMS ADC to capture output voltage ramp over time
    qmsadcmode( QMSB_GP, QMS_ADC16 );

    // Connect OUT1 to QMS measurement channel
    mcuconnect( MCU_CH0, "GROUP%d", OUT1_APU_GP );
    mcuconnect( MCU_CH0, "GROUP%d", QMSB_GP );
    lwait(500);

    // Run MCU sequence to capture power-up waveform
    mcurun( PowerUp_SEQ, MCU_NODIGITAL );
    lwait(10 MSEC);

    // --------------------------------------------------------
    // MEASUREMENT
    // --------------------------------------------------------

    // Capture OUT1 voltage waveform during power-up
    namearray( "PowerUp_OUT1", NAMEARRAY_QMS_DSP, QMSB_GP, 1 );
    lwait(500);

    // Find the time index where OUT1 crosses 90% of nominal output (e.g. 90% of 5.0V = 4.5V)
    const double VOUT_NOMINAL    = 5.0;    // V
    const double VOUT_90PCT      = 0.9 * VOUT_NOMINAL;   // 4.5 V threshold

    whereat( "PowerUp_OUT1", 1, POWERUP_WAVEFORM_SAMPLES, VOUT_90PCT );

    double powerup_index[NUM_SITES];
    groupgetresults( powerup_index, NUM_SITES );

    // Convert sample index to time (us) based on ADC sample period
    const double ADC_SAMPLE_PERIOD_US = 10.0;   // 10 us per sample (adjust per hardware config)
    double powerup_time_us[NUM_SITES];

    FOR_EACH_SITE(site)
    {
        if( powerup_index[site] == FLT_MAX || powerup_index[site] <= 0.0 )
        {
            // Threshold never crossed - assign worst-case sentinel
            powerup_time_us[site] = 99999.0;
        }
        else
        {
            powerup_time_us[site] = powerup_index[site] * ADC_SAMPLE_PERIOD_US;
        }
    }

    // Also measure final settled output voltage
    double vout_settled[NUM_SITES];
    qmsmv( OUT1_APU, vout_settled, NUM_SITES );
    lwait(1 MSEC);
    groupgetresults( vout_settled, NUM_SITES );

    // --------------------------------------------------------
    // EVALUATION
    // --------------------------------------------------------

    // Power-up time specification: must reach 90% of VOUT within 500 us
    const double POWERUP_TIME_MAX_US = 500.0;   // us

    // Output voltage specification at settled state
    const double VOUT_MIN = 4.75;   // V
    const double VOUT_MAX = 5.25;   // V

    FOR_EACH_SITE(site)
    {
        bool time_pass    = ( powerup_time_us[site] <= POWERUP_TIME_MAX_US );
        bool voltage_pass = ( vout_settled[site] >= VOUT_MIN &&
                              vout_settled[site] <= VOUT_MAX );

        if( time_pass && voltage_pass )
        {
            site_pass(site);
        }
        else
        {
            site_fail(site);
        }

        datalog_result( site,
                        "PowerUp_Time_us",
                        powerup_time_us[site],
                        0.0,
                        POWERUP_TIME_MAX_US,
                        "us" );

        datalog_result( site,
                        "PowerUp_VOUT_Settled",
                        vout_settled[site],
                        VOUT_MIN,
                        VOUT_MAX,
                        "V" );
    }

    // --------------------------------------------------------
    // CLEANUP
    // --------------------------------------------------------

    // Disconnect MCU channels
    mcuconnect( MCU_CHLOFF, "GROUP%d, GROUP%d", OUT1_APU_GP, QMSB_GP );

    // Disable QMS ADC
    qmsadcmode( QMSB_GP, QMS_ADC_OFF );

    // Deassert ENA and assert DISB to disable device
    dpinforce( ENA_DPIN,  DPINFORCE_LOW );
    dpinforce( DISB_DPIN, DPINFORCE_HIGH );
    lwait(1 MSEC);

    // Power down VBB supply
    sp100set( VBB_APU, SP100_OFF, 0.0, SP100_30V, SP100_100MA );

    // Open QMS relay path (mirror of gprclosem)
    gprclosek(  GPM20_QMSBH_Tree,
                GPM21_QMSBH_Tree,
                GPM22_QMSBH_Tree );

    // Open digital pin relays (mirror of cbitclose)
    cbitopen(   CBIT37_SCLK_to_DPIN,
                CBIT38_SDATA_to_DPIN,
                CBIT30_ENA_to_DPIN,
                CBIT31_DISB_to_DPIN );

    // Open supply and output relays (mirror of cbitclose)
    cbitopen(   CBIT1_VBB_to_APU,
                CBIT2_OUT1_to_APU,
                CBIT3_OUT2_to_APU );

    lwait(2 MSEC);
}
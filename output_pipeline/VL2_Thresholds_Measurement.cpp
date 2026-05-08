#include "ets_core.h"
#include "apu12.h"
#include "qms.h"
#include "mcu.h"
#include "serial.h"
#include "cbit.h"
#include "gpr.h"
#include "sp100.h"
#include "dpinforce.h"

//============================================================
// TEST METHOD: VL2 Thresholds Measurement (Section 10.1.2)
//============================================================
ETS_PRGFLOW_FUNC VL2_Thresholds_Measurement(ETS_PRGFLOW_PARMS &parms)
{
    //----------------------------------------------------------
    // SETUP
    //----------------------------------------------------------
    // Configure power supplies
    sp100set("VDD",    3.3,  SP100_FV, 0.1, SP100_RANGE_AUTO);
    sp100set("VSS",    0.0,  SP100_FV, 0.1, SP100_RANGE_AUTO);
    sp100set("VL2",    0.0,  SP100_FV, 0.05, SP100_RANGE_AUTO);

    // Close relays for VL2 threshold measurement path
    cbitclose("VL2_RELAY");
    cbitclose("DUT_POWER_RELAY");

    // Connect measurement group
    gprclosem("VL2_MEAS_GROUP", "VL2_PIN");

    // Allow supplies to settle
    lwait(5000); // 5 ms settle

    // Configure digital pins to initial state
    dpinforce("VL2_IN",  DPINFORCE_LOW,  DPINFORCE_RANGE_3V3);
    dpinforce("VL2_EN",  DPINFORCE_HIGH, DPINFORCE_RANGE_3V3);

    lwait(2000); // 2 ms

    //----------------------------------------------------------
    // STIMULUS - AWG ramp on VL2 pin to sweep threshold
    //----------------------------------------------------------
    // Step 1: Configure APU12 for AWG forced-voltage mode
    apu12set("VL2_PIN", APU12_FVAWG, 0.0, 5.0, 0.05, APU12_PIN_TO_VI);

    // Step 2: Select AWG pattern for VL2 threshold ramp
    //         Pattern "VL2_RAMP" has SIZE=256 points, 0V to 3.3V
    apu12awgselect("VL2_PIN", "VL2_RAMP", 1, 256, 0);

    // Step 3: Set APU12 ADC measurement mode
    apu12adcmode("VL2_PIN", APU12_MV, 1);

    // Step 4: Set QMS ADC mode
    qmsadcmode(QMSB_GP, QMS_ADC16);

    // Step 5: Connect MCU channel to VL2 measurement group
    mcuconnect(MCU_CH0, "VL2_MEAS_GROUP", "VL2_PIN");

    // Step 6: Run MCU sequence for VL2 threshold capture
    mcurun("VL2_THRESH_SEQ", MCU_NODIGITAL);

    //----------------------------------------------------------
    // MEASUREMENT - Capture VL2 threshold crossing point
    //----------------------------------------------------------
    // Locate threshold crossing: target = 1.65V (midpoint of 3.3V swing)
    whereat("DMUX", 1, 256, 1.65);

    // Collect measured results
    double vl2_vil = 0.0;
    double vl2_vih = 0.0;

    groupgetresults("VL2_MEAS_GROUP", &vl2_vil, 1);
    groupgetresults("VL2_MEAS_GROUP", &vl2_vih, 2);

    //----------------------------------------------------------
    // EVALUATION - Compare against VL2 threshold specifications
    //----------------------------------------------------------
    // VIL specification: 0.0V to 0.8V
    // VIH specification: 2.0V to 3.3V
    double vil_lo =  0.0;
    double vil_hi =  0.8;
    double vih_lo =  2.0;
    double vih_hi =  3.3;

    int vil_pass = (vl2_vil >= vil_lo && vl2_vil <= vil_hi) ? 1 : 0;
    int vih_pass = (vl2_vih >= vih_lo && vl2_vih <= vih_hi) ? 1 : 0;

    datalog_result("VL2_VIL", vl2_vil, vil_lo, vil_hi, "V");
    datalog_result("VL2_VIH", vl2_vih, vih_lo, vih_hi, "V");

    if (!vil_pass || !vih_pass)
    {
        parms.test_status = ETS_FAIL;
    }
    else
    {
        parms.test_status = ETS_PASS;
    }

    //----------------------------------------------------------
    // CLEANUP - Release resources, mirror setup exactly
    //----------------------------------------------------------
    dpinforce("VL2_EN",  DPINFORCE_LOW, DPINFORCE_RANGE_3V3);
    dpinforce("VL2_IN",  DPINFORCE_LOW, DPINFORCE_RANGE_3V3);

    // Open relays in exact reverse order of setup
    gprclosek("VL2_MEAS_GROUP", "VL2_PIN");
    cbitopen("DUT_POWER_RELAY");
    cbitopen("VL2_RELAY");

    // Power down supplies
    sp100set("VL2",    0.0, SP100_FV, 0.05, SP100_RANGE_AUTO);
    sp100set("VDD",    0.0, SP100_FV, 0.1,  SP100_RANGE_AUTO);
    sp100set("VSS",    0.0, SP100_FV, 0.1,  SP100_RANGE_AUTO);

    return;
}


//============================================================
// TEST METHOD: NAD Bias Current Measurement (Section 10.2.1)
//============================================================
ETS_PRGFLOW_FUNC NAD_Bias_Current_Measurement(ETS_PRGFLOW_PARMS &parms)
{
    //----------------------------------------------------------
    // SETUP
    //----------------------------------------------------------
    // Configure power supplies for NAD bias test
    sp100set("VDD",      3.3,  SP100_FV, 0.1,   SP100_RANGE_AUTO);
    sp100set("VSS",      0.0,  SP100_FV, 0.1,   SP100_RANGE_AUTO);
    sp100set("NAD_VBIAS",1.65, SP100_FV, 0.005, SP100_RANGE_AUTO);

    // Close relays for NAD bias current measurement path
    cbitclose("NAD_BIAS_RELAY");
    cbitclose("DUT_POWER_RELAY");

    // Connect measurement group for NAD bias current
    gprclosem("NAD_BIAS_GROUP", "NAD_BIAS_PIN");

    // Allow supplies to settle
    lwait(5000); // 5 ms settle

    // Configure digital pins
    dpinforce("NAD_EN",   DPINFORCE_HIGH, DPINFORCE_RANGE_3V3);
    dpinforce("NAD_MODE", DPINFORCE_LOW,  DPINFORCE_RANGE_3V3);

    lwait(2000); // 2 ms stabilisation

    //----------------------------------------------------------
    // STIMULUS - AWG sweep for NAD bias current characterisation
    //----------------------------------------------------------
    // Step 1: Configure APU12 for AWG forced-voltage / measure-current
    apu12set("NAD_BIAS_PIN", APU12_FVAWG, 0.0, 5.0, 0.01, APU12_PIN_TO_VI);

    // Step 2: Select AWG pattern for NAD bias voltage sweep
    //         Pattern "NAD_BIAS_SWEEP" sweeps 0V to 3.3V in 128 steps
    apu12awgselect("NAD_BIAS_PIN", "NAD_BIAS_SWEEP", 1, 128, 0);

    // Step 3: Set APU12 ADC to measure current
    apu12adcmode("NAD_BIAS_PIN", APU12_MI, 1);

    // Step 4: Set QMS ADC mode
    qmsadcmode(QMSB_GP, QMS_ADC16);

    // Step 5: Connect MCU channel to NAD bias measurement group
    mcuconnect(MCU_CH0, "NAD_BIAS_GROUP", "NAD_BIAS_PIN");

    // Step 6: Run MCU sequence for NAD bias current capture
    mcurun("NAD_BIAS_SEQ", MCU_NODIGITAL);

    //----------------------------------------------------------
    // MEASUREMENT - Capture NAD bias current
    //----------------------------------------------------------
    // Target bias voltage = 1.65V (nominal operating point)
    whereat("DMUX", 1, 128, 1.65);

    double nad_ibias = 0.0;
    groupgetresults("NAD_BIAS_GROUP", &nad_ibias, 1);

    // Convert to microamps for datalog
    double nad_ibias_uA = nad_ibias * 1.0e6;

    //----------------------------------------------------------
    // EVALUATION - Compare against NAD bias current specification
    //----------------------------------------------------------
    // NAD Bias Current specification: 1 uA to 100 uA
    double ibias_lo_uA =   1.0;
    double ibias_hi_uA = 100.0;

    int ibias_pass = (nad_ibias_uA >= ibias_lo_uA &&
                      nad_ibias_uA <= ibias_hi_uA) ? 1 : 0;

    datalog_result("NAD_IBIAS_uA", nad_ibias_uA, ibias_lo_uA, ibias_hi_uA, "uA");

    if (!ibias_pass)
    {
        parms.test_status = ETS_FAIL;
    }
    else
    {
        parms.test_status = ETS_PASS;
    }

    //----------------------------------------------------------
    // CLEANUP - Release resources, mirror setup exactly
    //----------------------------------------------------------
    dpinforce("NAD_MODE", DPINFORCE_LOW, DPINFORCE_RANGE_3V3);
    dpinforce("NAD_EN",   DPINFORCE_LOW, DPINFORCE_RANGE_3V3);

    // Open relays in exact reverse order of setup
    gprclosek("NAD_BIAS_GROUP", "NAD_BIAS_PIN");
    cbitopen("DUT_POWER_RELAY");
    cbitopen("NAD_BIAS_RELAY");

    // Power down supplies
    sp100set("NAD_VBIAS", 0.0, SP100_FV, 0.005, SP100_RANGE_AUTO);
    sp100set("VDD",       0.0, SP100_FV, 0.1,   SP100_RANGE_AUTO);
    sp100set("VSS",       0.0, SP100_FV, 0.1,   SP100_RANGE_AUTO);

    return;
}
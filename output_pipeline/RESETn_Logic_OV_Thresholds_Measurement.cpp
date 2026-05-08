#include "ets.h"
#include "apu12.h"
#include "qms.h"
#include "mcu.h"
#include "sp100.h"
#include "dpin.h"
#include "cbit.h"
#include "gpr.h"
#include "tmMap.h"

using namespace std;

// Test 10.5.23 RESETn Logic OV Thresholds Measurement
ETS_PRGFLOW_FUNC RESETn_Logic_OV_Thresholds_Measurement(int entry)
{
    double meas_v;
    int result;
    
    // SETUP - Configure pins, power supplies, and initial conditions
    sp100set(VDD_3V3, 3.3, SP100_V, SP100_10V, SP100_I_100MA, SP100_PIN_TO_VI);
    sp100set(VDD_1V8, 1.8, SP100_V, SP100_10V, SP100_I_100MA, SP100_PIN_TO_VI);
    
    dpinforce(RESETn_PIN, LOGIC_0, DPIN_VLH, 0.0, 0.0, 0.0);
    dpinforce(DIAG_PIN, LOGIC_0, DPIN_OFF, 0.0, 0.0, 0.0);
    
    cbitclose(CBIT_AWG_MUX_RESETn);
    cbitclose(CBIT_AWG_ENABLE);
    gprclosem(GPR_AWG_PATH, 1);
    
    // STIMULUS - Apply AWG ramp and capture threshold
    apu12set(RESETn_PIN, APU12_FVAWG, 0.0, APU12_6V, APU12_I_10MA, APU12_PIN_TO_VI);
    apu12awgselect(RESETn_PIN, "RESETn_OV_RAMP", 1, AWG_SIZE_RESETn, 0);
    apu12adcmode(RESETn_PIN, APU12_MV, 1);
    
    qmsadcmode(QMSB_GP, QMS_ADC16);
    
    mcuconnect(MCU_CH0, "RESETn_OV_GROUP", RESETn_PIN);
    mcurun("RESETn_OV_CAPTURE", MCU_NODIGITAL);
    
    // MEASUREMENT - Capture voltage at threshold crossing
    whereat("DMUX", 1, AWG_SIZE_RESETn, &meas_v);
    
    // EVALUATION - Compare results against specifications
    double spec_min = 3.60;
    double spec_max = 4.20;
    
    if ((meas_v >= spec_min) && (meas_v <= spec_max)) {
        result = TM_PASS;
    } else {
        result = TM_FAIL;
    }
    
    groupgetresults("RESETn_OV_Threshold", meas_v, spec_min, spec_max, "V", result);
    
    // CLEANUP - Release resources and reset pins
    gprclosek(GPR_AWG_PATH, 1);
    cbitopen(CBIT_AWG_ENABLE);
    cbitopen(CBIT_AWG_MUX_RESETn);
    
    dpinforce(RESETn_PIN, LOGIC_0, DPIN_OFF, 0.0, 0.0, 0.0);
    
    sp100set(VDD_3V3, 0.0, SP100_V, SP100_10V, SP100_I_100MA, SP100_PIN_TO_VI);
    sp100set(VDD_1V8, 0.0, SP100_V, SP100_10V, SP100_I_100MA, SP100_PIN_TO_VI);
    
    return result;
}

// Test 10.5.24 DIAG Logic OV Thresholds Measurement
ETS_PRGFLOW_FUNC DIAG_Logic_OV_Thresholds_Measurement(int entry)
{
    double meas_v;
    int result;
    
    // SETUP - Configure pins, power supplies, and initial conditions
    sp100set(VDD_3V3, 3.3, SP100_V, SP100_10V, SP100_I_100MA, SP100_PIN_TO_VI);
    sp100set(VDD_1V8, 1.8, SP100_V, SP100_10V, SP100_I_100MA, SP100_PIN_TO_VI);
    
    dpinforce(RESETn_PIN, LOGIC_0, DPIN_OFF, 0.0, 0.0, 0.0);
    dpinforce(DIAG_PIN, LOGIC_0, DPIN_VLH, 0.0, 0.0, 0.0);
    
    cbitclose(CBIT_AWG_MUX_DIAG);
    cbitclose(CBIT_AWG_ENABLE);
    gprclosem(GPR_AWG_PATH, 1);
    
    // STIMULUS - Apply AWG ramp and capture threshold
    apu12set(DIAG_PIN, APU12_FVAWG, 0.0, APU12_6V, APU12_I_10MA, APU12_PIN_TO_VI);
    apu12awgselect(DIAG_PIN, "DIAG_OV_RAMP", 1, AWG_SIZE_DIAG, 0);
    apu12adcmode(DIAG_PIN, APU12_MV, 1);
    
    qmsadcmode(QMSB_GP, QMS_ADC16);
    
    mcuconnect(MCU_CH0, "DIAG_OV_GROUP", DIAG_PIN);
    mcurun("DIAG_OV_CAPTURE", MCU_NODIGITAL);
    
    // MEASUREMENT - Capture voltage at threshold crossing
    whereat("DMUX", 1, AWG_SIZE_DIAG, &meas_v);
    
    // EVALUATION - Compare results against specifications
    double spec_min = 3.60;
    double spec_max = 4.20;
    
    if ((meas_v >= spec_min) && (meas_v <= spec_max)) {
        result = TM_PASS;
    } else {
        result = TM_FAIL;
    }
    
    groupgetresults("DIAG_OV_Threshold", meas_v, spec_min, spec_max, "V", result);
    
    // CLEANUP - Release resources and reset pins
    gprclosek(GPR_AWG_PATH, 1);
    cbitopen(CBIT_AWG_ENABLE);
    cbitopen(CBIT_AWG_MUX_DIAG);
    
    dpinforce(DIAG_PIN, LOGIC_0, DPIN_OFF, 0.0, 0.0, 0.0);
    
    sp100set(VDD_3V3, 0.0, SP100_V, SP100_10V, SP100_I_100MA, SP100_PIN_TO_VI);
    sp100set(VDD_1V8, 0.0, SP100_V, SP100_10V, SP100_I_100MA, SP100_PIN_TO_VI);
    
    return result;
}
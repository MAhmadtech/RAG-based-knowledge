#include "ets_core.h"
#include "apu12.h"
#include "mcu.h"
#include "awgloader.h"

//============================================================
// AWG PATTERN LOADER: VL2_RAMP
// Ramps VL2 pin from 0.0V to 3.3V in 256 linear steps
// Used by: VL2_Thresholds_Measurement (Section 10.1.2)
//============================================================
void awgloader_VL2_RAMP(void)
{
    // Load VL2 ramp waveform data into AWG hardware
    // Pattern name: "VL2_RAMP"
    // Points: 256, Range: 0.0V to 3.3V, Step: ~12.9 mV/step
    awgload("VL2_RAMP",
            VL2_RAMP_Regions,
            VL2_RAMP_Data,
            VL2_RAMP_REGION_COUNT,
            VL2_RAMP_DATA_SIZE);
}

//============================================================
// MCU SEQUENCE: VL2_THRESH_SEQ
// Triggers AWG ramp and captures ADC samples at each step
// Used by: VL2_Thresholds_Measurement (Section 10.1.2)
//============================================================
void mcusequence_VL2_THRESH_SEQ(void)
{
    mcuseq_begin("VL2_THRESH_SEQ");

        // Arm AWG pattern on VL2_PIN channel
        mcuseq_arm(MCU_CH0);

        // Trigger AWG to start ramp
        mcuseq_trigger(MCU_CH0);

        // Wait for AWG ramp to complete (256 steps)
        mcuseq_wait(MCU_CH0, 256);

        // Capture ADC results for all 256 ramp points
        mcuseq_capture(MCU_CH0, 256);

    mcuseq_end("VL2_THRESH_SEQ");
}


//============================================================
// AWG PATTERN LOADER: NAD_BIAS_SWEEP
// Sweeps NAD_BIAS_PIN from 0.0V to 3.3V in 128 linear steps
// Used by: NAD_Bias_Current_Measurement (Section 10.2.1)
//============================================================
void awgloader_NAD_BIAS_SWEEP(void)
{
    // Load NAD bias sweep waveform data into AWG hardware
    // Pattern name: "NAD_BIAS_SWEEP"
    // Points: 128, Range: 0.0V to 3.3V, Step: ~25.98 mV/step
    awgload("NAD_BIAS_SWEEP",
            NAD_BIAS_SWEEP_Regions,
            NAD_BIAS_SWEEP_Data,
            NAD_BIAS_SWEEP_REGION_COUNT,
            NAD_BIAS_SWEEP_DATA_SIZE);
}

//============================================================
// MCU SEQUENCE: NAD_BIAS_SEQ
// Triggers AWG sweep and captures ADC current samples at each step
// Used by: NAD_Bias_Current_Measurement (Section 10.2.1)
//============================================================
void mcusequence_NAD_BIAS_SEQ(void)
{
    mcuseq_begin("NAD_BIAS_SEQ");

        // Arm AWG pattern on NAD_BIAS_PIN channel
        mcuseq_arm(MCU_CH0);

        // Trigger AWG to start voltage sweep
        mcuseq_trigger(MCU_CH0);

        // Wait for AWG sweep to complete (128 steps)
        mcuseq_wait(MCU_CH0, 128);

        // Capture ADC current results for all 128 sweep points
        mcuseq_capture(MCU_CH0, 128);

    mcuseq_end("NAD_BIAS_SEQ");
}
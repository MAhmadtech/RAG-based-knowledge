#include "ets.h"
#include "apu12.h"
#include "mcu.h"
#include "main_awg.h"

// MCU Sequence for RESETn OV Threshold Detection
void mcusequence_RESETn_OV_CAPTURE()
{
    mcuwrite(MCU_CH0, MCU_OP_INIT, 0, 0);
    mcuwrite(MCU_CH0, MCU_OP_WAIT_TRIG, 0, 0);
    mcuwrite(MCU_CH0, MCU_OP_CAPTURE, 0, 0);
    mcuwrite(MCU_CH0, MCU_OP_END, 0, 0);
}

// MCU Sequence for DIAG OV Threshold Detection
void mcusequence_DIAG_OV_CAPTURE()
{
    mcuwrite(MCU_CH0, MCU_OP_INIT, 0, 0);
    mcuwrite(MCU_CH0, MCU_OP_WAIT_TRIG, 0, 0);
    mcuwrite(MCU_CH0, MCU_OP_CAPTURE, 0, 0);
    mcuwrite(MCU_CH0, MCU_OP_END, 0, 0);
}

// AWG Pattern Loader for RESETn
void awgloader_RESETn_OV_RAMP()
{
    apu12awgload(RESETn_PIN, RESETn_OV_RAMP_Regions, RESETn_OV_RAMP_Data, AWG_SIZE_RESETn);
}

// AWG Pattern Loader for DIAG
void awgloader_DIAG_OV_RAMP()
{
    apu12awgload(DIAG_PIN, DIAG_OV_RAMP_Regions, DIAG_OV_RAMP_Data, AWG_SIZE_DIAG);
}
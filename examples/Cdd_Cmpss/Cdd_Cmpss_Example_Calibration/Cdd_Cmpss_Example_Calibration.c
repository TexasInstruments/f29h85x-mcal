/*********************************************************************************************************************
 *  COPYRIGHT
 *  ------------------------------------------------------------------------------------------------------------------
 *  \verbatim
 *
 *   TEXAS INSTRUMENTS TEXT FILE LICENSE
 *
 *   Copyright (c) 2026 Texas Instruments Incorporated
 *
 *   All rights reserved not granted herein.
 *
 *   Limited License.
 *
 *   Texas Instruments Incorporated grants a world-wide, royalty-free, non-exclusive
 *   license under copyrights and patents it now or hereafter owns or controls to
 *   make, have made, use, import, offer to sell and sell ("Utilize") this software
 *   subject to the terms herein. With respect to the foregoing patent license,
 *   such license is granted solely to the extent that any such patent is necessary
 *   to Utilize the software alone. The patent license shall not apply to any
 *   combinations which include this software, other than combinations with devices
 *   manufactured by or for TI ("TI Devices"). No hardware patent is licensed hereunder.
 *
 *   Redistributions must preserve existing copyright notices and reproduce this license
 *   (including the above copyright notice and the disclaimer and (if applicable) source
 *   code license limitations below) in the documentation and/or other materials provided
 *   with the distribution.
 *
 *   Redistribution and use in binary form, without modification, are permitted provided
 *   that the following conditions are met:
 *
 *      * No reverse engineering, decompilation, or disassembly of this software is
 *        permitted with respect to any software provided in binary form.
 *      * Any redistribution and use are licensed by TI for use only with TI Devices.
 *      * Nothing shall obligate TI to provide you with source code for the software
 *        licensed and provided to you in object code.
 *
 *   If software source code is provided to you, modification and redistribution of the
 *   source code are permitted provided that the following conditions are met:
 *
 *      * Any redistribution and use of the source code, including any resulting derivative
 *        works, are licensed by TI for use only with TI Devices.
 *      * Any redistribution and use of any object code compiled from the source code
 *        and any resulting derivative works, are licensed by TI for use only with TI Devices.
 *
 *   Neither the name of Texas Instruments Incorporated nor the names of its suppliers
 *   may be used to endorse or promote products derived from this software without
 *   specific prior written permission.
 *
 *   DISCLAIMER.
 *
 *   THIS SOFTWARE IS PROVIDED BY TI AND TI'S LICENSORS "AS IS" AND ANY EXPRESS OR IMPLIED
 *   WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY
 *   AND FITNESS FOR A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL TI AND TI'S
 *   LICENSORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
 *   CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE
 *   GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER
 *   CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
 *   (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE,
 *   EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 *
 *  \endverbatim
 *  ------------------------------------------------------------------------------------------------------------------
 *  FILE DESCRIPTION
 *  ------------------------------------------------------------------------------------------------------------------
 *  File:       Cdd_Cmpss_Example_Calibration.c
 *  Generator:  None
 *
 *  Description:  This example sweeps the DAC value (0-4095) to find the trip point for a known
 *  input voltage on CMPIN1P, with and without hysteresis, to demonstrate hysteresis window.
 *
 *  Setup required for the example:
 *  - Apply a stable voltage < VDD/2 to CMPIN1P (AIO173) (e.g. via voltage divider or signal generator)
 *
 *********************************************************************************************************************/

/*********************************************************************************************************************
 * Header Files
 *********************************************************************************************************************/
#include "Mcal_Lib.h"
#include "EcuM.h"
#include "AppUtils.h"
#include "dac.h"
#include "DeviceSupport.h"
#include "Cdd_Cmpss.h"
#include "Std_Types.h"

/*********************************************************************************************************************
 * Version Check (if required)
 *********************************************************************************************************************/

/*********************************************************************************************************************
 * Local Preprocessor #define Constants
 *********************************************************************************************************************/
/* Out of the valid 12-bit DAC code range (0-4095), so it can never collide with a genuine trip code, including a
 * trip that occurs exactly at code 0. */
#define CDD_CMPSS_EXAMPLE_DAC_TRIP_NOT_FOUND ((uint16)0xFFFFU)

/* Acceptance band for the measured HYS_1X hysteresis window, centered on the nominal 12 LSB spec with margin for
 * DAC/comparator quantization and analog noise on the stimulus path. */
#define CDD_CMPSS_EXAMPLE_HYS_DELTA_MIN_LSB ((uint16)6U)
#define CDD_CMPSS_EXAMPLE_HYS_DELTA_MAX_LSB ((uint16)24U)

/*********************************************************************************************************************
 * Local Preprocessor #define Macros
 *********************************************************************************************************************/

/*********************************************************************************************************************
 * Local Type Declarations
 *********************************************************************************************************************/

/*********************************************************************************************************************
 * Exported Object Definitions
 *********************************************************************************************************************/

/*********************************************************************************************************************
 * Local Object Definitions
 *********************************************************************************************************************/

/*********************************************************************************************************************
 *  Local Function Prototypes
 *********************************************************************************************************************/
static uint16 RunCalibrationSweep(Cdd_Cmpss_HysLevelType HysLevel, boolean *Failed);

/*********************************************************************************************************************
 *  Local Inline Function Definitions and Function-Like Macros
 *********************************************************************************************************************/

/*********************************************************************************************************************
 *  External Functions Definition
 *********************************************************************************************************************/
int main(void)
{
    uint16           dac_no_hys;
    uint16           dac_hys_1x;
    uint16           delta;
    float32          voltage_no_hys;
    float32          voltage_hys_1x;
    float32          delta_mv;
    volatile boolean loop_running = TRUE;
    boolean          testPassed   = TRUE;

    EcuM_Init();
    DeviceSupport_Init();
    AppUtils_Init(200000000U); /* 200 MHz CPU clock */
    AppUtils_Printf("Cdd_Cmpss_Example_Calibration example started\r\n");
    AppUtils_Printf("=============================================\r\n\r\n");
    AppUtils_Printf("Hardware setup (on-board BufDac option):\r\n");
    AppUtils_Printf("  - Connect jumper: 3.3V -> ADCINB0 (VDAC reference)\r\n");
    AppUtils_Printf("  - Connect wire:   DACOUTA/ADCINA0 -> AIO173 (CMPIN1P)\r\n");
    AppUtils_Printf("  OR apply an external voltage < VDD/2 to CMPIN1P (AIO173)\r\n\r\n");

    /* Enable on-board buffered DAC A to provide the analog stimulus voltage.
     * DACOUTA is wired to CMPIN1P - set ~1.0 V (below midscale) as starting input. */
    DAC_setReferenceVoltage(DACA_BASE, DAC_REF_VDAC);
    DAC_setLoadMode(DACA_BASE, DAC_LOAD_SYSCLK);
    DAC_setGainMode(DACA_BASE, DAC_GAIN_ONE);
    DAC_enableOutput(DACA_BASE);
    McalLib_DelayUsec(10U);               /* power-up settling before the DAC output is valid */
    DAC_setShadowValue(DACA_BASE, 1200U); /* ~0.97 V with 3.3 V VDAC reference */
    AppUtils_Printf("BufDac initialised. DACOUTA set to ~1.0 V on CMPIN1P (AIO173)\r\n\r\n");

    Cdd_Cmpss_Init(NULL_PTR);
    if (E_NOT_OK == Cdd_Cmpss_SetModuleEnable(Cdd_CmpssConf_CddCmpssHwInstance_CddCmpssHwInstance_0, TRUE))
    {
        testPassed = FALSE;
    }

    /* Allow DAC to settle after enabling */
    McalLib_DelayUsec(500U);

    dac_no_hys = RunCalibrationSweep(CDD_CMPSS_HYS_NONE, &testPassed);
    if (CDD_CMPSS_EXAMPLE_DAC_TRIP_NOT_FOUND == dac_no_hys)
    {
        testPassed = FALSE;
        AppUtils_Printf("HYS_NONE  trip DAC = NOT FOUND (comparator never latched across the full DAC sweep)\r\n");
    }
    else
    {
        voltage_no_hys = ((float32)dac_no_hys / 4095.0F) * 3.3F; /* Assuming VDDA = 3.3V */
        AppUtils_Printf("HYS_NONE  trip DAC = %u (%.3fV)\r\n", dac_no_hys, voltage_no_hys);
    }

    dac_hys_1x = RunCalibrationSweep(CDD_CMPSS_HYS_1X, &testPassed);
    if (CDD_CMPSS_EXAMPLE_DAC_TRIP_NOT_FOUND == dac_hys_1x)
    {
        testPassed = FALSE;
        AppUtils_Printf("HYS_1X    trip DAC = NOT FOUND (comparator never latched across the full DAC sweep)\r\n");
    }
    else
    {
        voltage_hys_1x = ((float32)dac_hys_1x / 4095.0F) * 3.3F;
        AppUtils_Printf("HYS_1X    trip DAC = %u (%.3fV)\r\n", dac_hys_1x, voltage_hys_1x);
    }

    /* The hysteresis window is only meaningful if both sweeps actually located a trip point; a missing trip
     * usually means the stimulus wiring described in the header is not connected. */
    if ((CDD_CMPSS_EXAMPLE_DAC_TRIP_NOT_FOUND == dac_no_hys) || (CDD_CMPSS_EXAMPLE_DAC_TRIP_NOT_FOUND == dac_hys_1x))
    {
        testPassed = FALSE;
        AppUtils_Printf("Hysteresis window = N/A (one or both trip points were not found)\r\n\r\n");
    }
    else
    {
        /* Calculate hysteresis window - ternary guards against unsigned subtraction underflow */
        delta    = (dac_no_hys >= dac_hys_1x) ? (dac_no_hys - dac_hys_1x) : (dac_hys_1x - dac_no_hys);
        delta_mv = ((float32)delta / 4095.0F) * 3.3F * 1000.0F;
        AppUtils_Printf("Hysteresis window = %u DAC codes (~%.1f mV)\r\n", delta, delta_mv);
        AppUtils_Printf("  (HYS_1X hysteresis is nominally 12 LSB)\r\n\r\n");

        if ((delta < CDD_CMPSS_EXAMPLE_HYS_DELTA_MIN_LSB) || (delta > CDD_CMPSS_EXAMPLE_HYS_DELTA_MAX_LSB))
        {
            testPassed = FALSE;
            AppUtils_Printf("Hysteresis window %u LSB is outside the expected %u-%u LSB tolerance band\r\n\r\n", delta,
                            CDD_CMPSS_EXAMPLE_HYS_DELTA_MIN_LSB, CDD_CMPSS_EXAMPLE_HYS_DELTA_MAX_LSB);
        }
    }

    if (E_NOT_OK == Cdd_Cmpss_SetModuleEnable(Cdd_CmpssConf_CddCmpssHwInstance_CddCmpssHwInstance_0, FALSE))
    {
        testPassed = FALSE;
    }
    Cdd_Cmpss_DeInit();

    AppUtils_Printf("Calibration complete. Remove hardware connections.\r\n");

    if (testPassed == TRUE)
    {
        AppUtils_Printf("\nCdd_Cmpss_Example_Calibration Example PASSED\n");
    }
    else
    {
        AppUtils_Printf("\nCdd_Cmpss_Example_Calibration Example FAILED\n");
    }

    while (TRUE == loop_running)
    {
        /* Idle here; the calibration results printed above remain available for inspection with a debugger. */
    }

    return 0;
}

/*********************************************************************************************************************
 *  Local Functions Definition
 *********************************************************************************************************************/
static uint16 RunCalibrationSweep(Cdd_Cmpss_HysLevelType HysLevel, boolean *Failed)
{
    uint16               coarse_trip;
    boolean              coarse_found;
    uint16               dac_code;
    uint16               result;
    boolean              sweep_done;
    Cdd_Cmpss_StatusType status;

    if (E_NOT_OK == Cdd_Cmpss_SetHysteresis(Cdd_CmpssConf_CddCmpssHwInstance_CddCmpssHwInstance_0, HysLevel))
    {
        *Failed = TRUE;
    }
    McalLib_DelayUsec(100U);

    /* Coarse sweep: step the DAC code down from 4095 to 0 in increments of 16 to locate the
     * approximate trip region before refining the result. Code 0 is always evaluated on the final
     * iteration (rather than being skipped once dac_code drops below 16) so a trip point located in
     * the lowest coarse step is not missed. */
    coarse_trip  = 0U;
    coarse_found = FALSE;
    dac_code     = 4095U;
    sweep_done   = FALSE;
    do
    {
        if (E_NOT_OK ==
            Cdd_Cmpss_SetDacValue(Cdd_CmpssConf_CddCmpssHwInstance_CddCmpssHwInstance_0, CDD_CMPSS_SIDE_HIGH, dac_code))
        {
            *Failed = TRUE;
        }
        McalLib_DelayUsec(1U);
        if (E_NOT_OK ==
            Cdd_Cmpss_ClearLatch(Cdd_CmpssConf_CddCmpssHwInstance_CddCmpssHwInstance_0, CDD_CMPSS_SIDE_HIGH))
        {
            *Failed = TRUE;
        }
        McalLib_DelayUsec(1U);
        if (E_NOT_OK == Cdd_Cmpss_GetStatus(Cdd_CmpssConf_CddCmpssHwInstance_CddCmpssHwInstance_0, &status))
        {
            *Failed = TRUE;
        }
        if (TRUE == status.HighLatchStatus)
        {
            coarse_trip  = dac_code;
            coarse_found = TRUE;
            sweep_done   = TRUE;
        }
        else if (dac_code == 0U)
        {
            sweep_done = TRUE;
        }
        else if (dac_code < 16U)
        {
            dac_code = 0U;
        }
        else
        {
            dac_code -= 16U;
        }
    } while (FALSE == sweep_done);

    if (FALSE == coarse_found)
    {
        result = CDD_CMPSS_EXAMPLE_DAC_TRIP_NOT_FOUND;
    }
    else
    {
        /* Fine sweep: start one coarse step above the detected trip point, where the comparator is
         * known not to trip, then decrement by 1 to locate the exact trip code. */
        uint16 fine_start = (coarse_trip <= (4095U - 16U)) ? (coarse_trip + 16U) : 4095U;
        dac_code          = fine_start;
        result            = coarse_trip;
        sweep_done        = FALSE;
        while ((dac_code > 0U) && (FALSE == sweep_done))
        {
            if (E_NOT_OK == Cdd_Cmpss_SetDacValue(Cdd_CmpssConf_CddCmpssHwInstance_CddCmpssHwInstance_0,
                                                  CDD_CMPSS_SIDE_HIGH, dac_code))
            {
                *Failed = TRUE;
            }
            McalLib_DelayUsec(1U);
            if (E_NOT_OK ==
                Cdd_Cmpss_ClearLatch(Cdd_CmpssConf_CddCmpssHwInstance_CddCmpssHwInstance_0, CDD_CMPSS_SIDE_HIGH))
            {
                *Failed = TRUE;
            }
            McalLib_DelayUsec(1U);
            if (E_NOT_OK == Cdd_Cmpss_GetStatus(Cdd_CmpssConf_CddCmpssHwInstance_CddCmpssHwInstance_0, &status))
            {
                *Failed = TRUE;
            }
            if (TRUE == status.HighLatchStatus)
            {
                result     = dac_code;
                sweep_done = TRUE;
            }
            else
            {
                dac_code--;
            }
        }
    }

    return result;
}

/*********************************************************************************************************************
 *  End of File: Cdd_Cmpss_Example_Calibration.c
 *********************************************************************************************************************/

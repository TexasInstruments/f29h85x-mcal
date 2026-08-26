/*********************************************************************************************************************
 *  COPYRIGHT
 *  ------------------------------------------------------------------------------------------------------------------
 *  \verbatim
 *
 *   TEXAS INSTRUMENTS TEXT FILE LICENSE
 *
 *   Copyright (c) 2026 Texas Instruments Incorporated
 *
 *   All rights not granted herein.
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
 *  File:       Cdd_Cmpss_Example_RampGenerator.c
 *  Generator:  None
 *
 *  Description:  This example demonstrates CMPSS1's ramp generator: a descending RAMPHSTS threshold
 *  synchronized to EPWM1's SYNCPER pulse, driving the DAC via DacSource=RAMP, together with a runtime
 *  double-buffered update through SetRampShadow() and a Low-ramp cross-trigger through
 *  ConfigRampXTrigger(). The trip stimulus is generated internally by the on-board Buffered DAC A
 *  (wired to CMPIN1P), so the example is fully self-contained and requires no external signal source.
 *
 *  Setup required for the example:
 *  - Wire DACOUTA/ADCINA0 to AIO173 (CMPIN1P)
 *  - Wire 3.3 V to ADCINB0 (VDAC reference)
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
#include "Cdd_Pwm.h"
#include "Std_Types.h"

/*********************************************************************************************************************
 * Version Check (if required)
 *********************************************************************************************************************/

/*********************************************************************************************************************
 * Local Preprocessor #define Constants
 *********************************************************************************************************************/
/* RAMPCLK = SYSCLK / (CLKDIV + 1) = 200 MHz / 13 ~= 15.38 MHz.
 * TBCLK = EPWMCLK / prescaler = (SYSCLK/2) / 4 = 25 MHz.
 * EPWMxSYNCPER period (up-down, TBPRD=60000) = 2*60000 / 25 MHz = 4.8 ms.
 * Crossing time for CDD_CMPSS_RAMPGEN_DAC_STIMULUS = 1100 is ~3.11 ms (see that macro's comment).
 * The comparator-trip lockout fires at the crossing and reloads RAMPHSTS back to RAMPHREFA
 * ~1.7 ms before the natural EPWMxSYNCPER boundary, so the lockout -- not the natural reload --
 * ends every descent, and exactly one crossing fits per period.
 * HighLatchStatus is the reliable crossing observable: one lockout cycle (~3 ms) is faster than
 * the UART-paced poll loop, so RAMPHSTS is already reloaded by the time any poll reads it. */
#define CDD_CMPSS_RAMPGEN_EPWM_PRESCALE   (CDD_PWM_CLOCK_DIVIDER_4)
#define CDD_CMPSS_RAMPGEN_EPWM_HSPRESCALE (CDD_PWM_HSCLOCK_DIVIDER_1)
#define CDD_CMPSS_RAMPGEN_EPWM_PERIOD     ((uint16)60000U)

#define CDD_CMPSS_RAMPGEN_REFVAL  ((uint16)65525U)
#define CDD_CMPSS_RAMPGEN_STEPVAL ((uint16)1U)
#define CDD_CMPSS_RAMPGEN_CLKDIV  ((uint8)12U)

/* BufDac stimulus level for the ramp crossing demonstration.
 *
 * The ramp register (RAMPHSTS) maps to the comparator DAC at a 4:1 scale (RAMPHSTS >> 4 equals
 * the DAC code the comparator uses). The ramp descends from REFVAL at STEPVAL codes per RAMPCLK
 * tick, where RAMPCLK = SYSCLK / (CLKDIV + 1) = 200 MHz / 13 ~= 15.38 MHz.
 *
 * Required constraints for a valid stimulus value S (in BufDac codes, 12-bit range 0..4095):
 *
 *   1. S < REFVAL >> 4 = 65525 >> 4 = 4095        (below the ramp's starting DAC code)
 *   2. S > 0                                        (above the DAC floor)
 *   3. Crossing time < EPWM period (one trip per period):
 *        crossing_time = (REFVAL - S*16) / RAMPCLK
 *                      = (65525 - S*16) / 15.38e6
 *        EPWM_period   = 2 * TBPRD / TBCLK
 *                      = 2 * 60000 / (EPWMCLK / prescaler)
 *                      = 2 * 60000 / (100 MHz / 4) = 4.8 ms
 *        Constraint:  (65525 - S*16) / 15.38e6 < 4.8e-3
 *                  => S > (65525 - 73846) / 16  => always satisfied for S > 0
 *
 * S = 1100 yields crossing_time = (65525 - 17600) / 15.38e6 ~= 3.11 ms, leaving ~1.69 ms margin
 * before the EPWM period boundary. It is far enough above 0 to avoid the DAC's nonlinearity floor
 * and far enough below 4095 that the descent is long enough to be observable. */
#define CDD_CMPSS_RAMPGEN_DAC_STIMULUS ((uint16)1100U)

/* Board-to-board offset between a BufDac code and the CMPSS DAC code it crosses is small (see the
 * 500->~550, 3500->~3550 ratio above) -- a measured crossing this far from the stimulus code means
 * the BufDac output is not actually at the intended level (e.g. its VDAC reference is missing),
 * not normal board variation. */
#define CDD_CMPSS_RAMPGEN_CROSSING_MIN ((uint16)900U)
#define CDD_CMPSS_RAMPGEN_CROSSING_MAX ((uint16)1400U)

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
static void ConfigureEpwmSyncSource(void);

/*********************************************************************************************************************
 *  Local Inline Function Definitions and Function-Like Macros
 *********************************************************************************************************************/

/*********************************************************************************************************************
 *  External Functions Definition
 *********************************************************************************************************************/
int main(void)
{
    Cdd_Cmpss_SingleDacCfgType     dac_cfg;
    Cdd_Cmpss_RampCfgType          ramp_cfg;
    Cdd_Cmpss_RampShadowParamsType shadow_params;
    Cdd_Cmpss_RampActiveParamsType active_params;
    Cdd_Cmpss_StatusType           status;
    uint16                         ramp_count;
    uint16                         ramp_count_min;
    uint16                         low_ramp_baseline;
    uint8                          i;
    uint16                         sweep_thresh;
    uint16                         crossing;
    volatile boolean               loop_running = TRUE;
    boolean                        testPassed   = TRUE;

    EcuM_Init();
    DeviceSupport_Init();
    AppUtils_Init(200000000U);

    AppUtils_Printf("Cdd_Cmpss_Example_RampGenerator example started\r\n");
    AppUtils_Printf("======================================================\r\n\r\n");
    AppUtils_Printf("Hardware setup:\r\n");
    AppUtils_Printf("  - DACOUTA wired to AIO173 (CMPIN1P)\r\n");
    AppUtils_Printf("  - 3.3V wired to ADCINB0 (VDAC reference)\r\n");
    AppUtils_Printf("  - Trip stimulus is generated on-board; no external signal needed\r\n\r\n");

    ConfigureEpwmSyncSource();

    DAC_setReferenceVoltage(DACA_BASE, DAC_REF_VDAC);
    DAC_setLoadMode(DACA_BASE, DAC_LOAD_SYSCLK);
    DAC_setGainMode(DACA_BASE, DAC_GAIN_ONE);
    DAC_enableOutput(DACA_BASE);
    McalLib_DelayUsec(10U); /* power-up settling before the DAC output is valid */
    DAC_setShadowValue(DACA_BASE, CDD_CMPSS_RAMPGEN_DAC_STIMULUS);

    Cdd_Cmpss_Init(NULL_PTR);
    if (E_NOT_OK == Cdd_Cmpss_SetModuleEnable(Cdd_CmpssConf_CddCmpssHwInstance_CddCmpssHwInstance_0, TRUE))
    {
        testPassed = FALSE;
    }
    McalLib_DelayUsec(500U);

    /* Calibrate where the fixed BufDac stimulus actually crosses the CMPSS internal DAC's code
     * scale on this run, before arming the ramp (DacSource is still SHADOW here, the static
     * default -- Phase 1 below switches it to RAMP). Do NOT assume a fixed BufDac-to-CMPSS-DAC
     * scale factor: the actual ratio can vary between boards, so the print below measures the
     * crossing point directly on this hardware rather than relying on a ratio derived elsewhere
     * (500->~550, 3500->~3550). */
    McalLib_DelayUsec(500U);
    crossing = 0xFFFFU; /* sentinel: no crossing found within the swept range */
    for (sweep_thresh = 100U; sweep_thresh <= 4000U; sweep_thresh += 100U)
    {
        dac_cfg.InitValue   = sweep_thresh;
        dac_cfg.DacSource   = CDD_CMPSS_DAC_SOURCE_SHADOW;
        dac_cfg.InitValueDE = 0U;
        if (E_NOT_OK ==
            Cdd_Cmpss_ConfigDac(Cdd_CmpssConf_CddCmpssHwInstance_CddCmpssHwInstance_0, CDD_CMPSS_SIDE_HIGH, &dac_cfg))
        {
            testPassed = FALSE;
        }
        McalLib_DelayUsec(200U);
        if (E_NOT_OK == Cdd_Cmpss_GetStatus(Cdd_CmpssConf_CddCmpssHwInstance_CddCmpssHwInstance_0, &status))
        {
            testPassed = FALSE;
        }
        if (FALSE == status.HighCompStatus)
        {
            crossing = sweep_thresh;
            break;
        }
    }
    if (0xFFFFU == crossing)
    {
        testPassed = FALSE;
        AppUtils_Printf(
            "Calibration: BufDac=%u never crossed the CMPSS DAC threshold anywhere in the "
            "100-4000 sweep range -- FAIL: check the DACOUTA-to-CMPIN1P wiring\r\n\r\n",
            (uint32)CDD_CMPSS_RAMPGEN_DAC_STIMULUS);
    }
    else if ((crossing < CDD_CMPSS_RAMPGEN_CROSSING_MIN) || (crossing > CDD_CMPSS_RAMPGEN_CROSSING_MAX))
    {
        /* A crossing this far from the stimulus code is not board-to-board offset (see the
         * 500->~550, 3500->~3550 ratio documented on CDD_CMPSS_RAMPGEN_DAC_STIMULUS above) -- it
         * indicates the BufDac output is not actually at the intended stimulus level, e.g. its
         * VDAC reference (ADCINB0) is not supplying the expected 3.3V. */
        testPassed = FALSE;
        AppUtils_Printf(
            "Calibration: BufDac=%u crosses the CMPSS DAC threshold at %u, outside the expected "
            "%u-%u range -- FAIL: check the VDAC reference wiring (3.3V to ADCINB0)\r\n\r\n",
            (uint32)CDD_CMPSS_RAMPGEN_DAC_STIMULUS, (uint32)crossing, (uint32)CDD_CMPSS_RAMPGEN_CROSSING_MIN,
            (uint32)CDD_CMPSS_RAMPGEN_CROSSING_MAX);
    }
    else
    {
        AppUtils_Printf("Calibration: BufDac=%u crosses the CMPSS DAC threshold at ~%u\r\n\r\n",
                        (uint32)CDD_CMPSS_RAMPGEN_DAC_STIMULUS, (uint32)crossing);
    }

    /* ================================================================= */
    /* PHASE 1: Configure and arm the ramp generator */
    /* ================================================================= */
    AppUtils_Printf("Phase 1: Configure ramp, arm DacSource=RAMP\r\n");

    /* Comparator-trip lockout: drive the stimulus BELOW the ramp's starting DAC code (65525 >> 4 =
     * 4095) before arming, or COMPHSTS's rising edge halts RAMPSTS at RAMPHREFA and the ramp never
     * visibly moves. */
    DAC_setShadowValue(DACA_BASE, 0U);

    ramp_cfg.Enable  = TRUE;
    ramp_cfg.Dir     = CDD_CMPSS_RAMP_DIR_DECREMENT;
    ramp_cfg.Source  = CDD_CMPSS_SOURCE_EPWM1;
    ramp_cfg.RefVal  = CDD_CMPSS_RAMPGEN_REFVAL;
    ramp_cfg.StepVal = CDD_CMPSS_RAMPGEN_STEPVAL;
    ramp_cfg.ClkDiv  = CDD_CMPSS_RAMPGEN_CLKDIV;
    ramp_cfg.Delay   = 0U;
    ramp_cfg.LoadSel = CDD_CMPSS_RAMP_LOAD_FROM_ACTIVE;
    if (E_NOT_OK ==
        Cdd_Cmpss_ConfigRamp(Cdd_CmpssConf_CddCmpssHwInstance_CddCmpssHwInstance_0, CDD_CMPSS_SIDE_HIGH, &ramp_cfg))
    {
        testPassed = FALSE;
    }

    dac_cfg.InitValue   = 0U;
    dac_cfg.DacSource   = CDD_CMPSS_DAC_SOURCE_RAMP;
    dac_cfg.InitValueDE = 0U;
    if (E_NOT_OK ==
        Cdd_Cmpss_ConfigDac(Cdd_CmpssConf_CddCmpssHwInstance_CddCmpssHwInstance_0, CDD_CMPSS_SIDE_HIGH, &dac_cfg))
    {
        testPassed = FALSE;
    }

    /* Arming is complete -- restore the stimulus so the descending ramp threshold sweeps down
     * through it during Phase 2, per this file's stated design (see the #define comment above). */
    DAC_setShadowValue(DACA_BASE, CDD_CMPSS_RAMPGEN_DAC_STIMULUS);

    if (E_NOT_OK == Cdd_Cmpss_GetRampActiveParams(Cdd_CmpssConf_CddCmpssHwInstance_CddCmpssHwInstance_0,
                                                  CDD_CMPSS_SIDE_HIGH, &active_params))
    {
        testPassed = FALSE;
    }
    AppUtils_Printf("  Active RefVal=%u StepVal=%u ClkDiv=%u\r\n", (uint32)active_params.RefVal,
                    (uint32)active_params.StepVal, (uint32)active_params.ClkDiv);

    if (E_NOT_OK == Cdd_Cmpss_GetRampStatus(Cdd_CmpssConf_CddCmpssHwInstance_CddCmpssHwInstance_0, CDD_CMPSS_SIDE_HIGH,
                                            &ramp_count))
    {
        testPassed = FALSE;
    }
    AppUtils_Printf("  RAMPHSTS before first sync = %u (DAC code %u)\r\n\r\n", (uint32)ramp_count,
                    (uint32)(ramp_count >> 4U));

    /* ================================================================= */
    /* PHASE 2: Observe the ramp decrementing and reloading on every sync */
    /* ================================================================= */
    AppUtils_Printf("Phase 2: Polling RAMPHSTS across EPWM1's sync period\r\n");
    if (E_NOT_OK == Cdd_Cmpss_ClearLatch(Cdd_CmpssConf_CddCmpssHwInstance_CddCmpssHwInstance_0, CDD_CMPSS_SIDE_HIGH))
    {
        testPassed = FALSE;
    }
    ramp_count_min = 0xFFFFU;
    for (i = 0U; i < 40U; i++)
    {
        /* Read both values back-to-back, before any printf -- AppUtils_Printf()'s multi-ms UART
         * transmission time would otherwise decouple the ramp-counter snapshot from the
         * comparator-status snapshot, letting the ramp move well past the point ramp_count was
         * captured before HighCompStatus is even read. */
        if (E_NOT_OK == Cdd_Cmpss_GetRampStatus(Cdd_CmpssConf_CddCmpssHwInstance_CddCmpssHwInstance_0,
                                                CDD_CMPSS_SIDE_HIGH, &ramp_count))
        {
            testPassed = FALSE;
        }
        if (E_NOT_OK == Cdd_Cmpss_GetStatus(Cdd_CmpssConf_CddCmpssHwInstance_CddCmpssHwInstance_0, &status))
        {
            testPassed = FALSE;
        }

        if (ramp_count < ramp_count_min)
        {
            ramp_count_min = ramp_count;
        }
        if (ramp_count > (CDD_CMPSS_RAMPGEN_REFVAL - 10U))
        {
            AppUtils_Printf("  RAMPHSTS=%u  <- reload to RefVal on EPWM1SYNCPER\r\n", (uint32)ramp_count);
        }
        else
        {
            AppUtils_Printf("  RAMPHSTS=%u\r\n", (uint32)ramp_count);
        }
        if (TRUE == status.HighCompStatus)
        {
            AppUtils_Printf("    -> comparator tripped (DAC code %u <= stimulus)\r\n", (uint32)(ramp_count >> 4U));
        }
        McalLib_DelayUsec(2000U);
    }
    AppUtils_Printf("  Minimum RAMPHSTS observed this phase: %u\r\n", (uint32)ramp_count_min);

    /* COMPHLATCH is a genuine sticky SR-latch (set by the filter's live output going high, cleared
     * only by ClearLatch()/InitFilter()/sync-clear -- it never auto-clears just because the live
     * signal later drops back low). The comparator-trip lockout forces an early RAMPSTS<-RAMPHREFA
     * reload the instant a trip occurs, which can clip the crossing to well under one 2 ms poll
     * interval -- easy for the per-sample HighCompStatus check above to miss entirely.
     * HighLatchStatus catches it regardless of how brief the live crossing was, since it stays set
     * across the whole phase once tripped even once. */
    if (E_NOT_OK == Cdd_Cmpss_GetStatus(Cdd_CmpssConf_CddCmpssHwInstance_CddCmpssHwInstance_0, &status))
    {
        testPassed = FALSE;
    }
    if (TRUE == status.HighLatchStatus)
    {
        AppUtils_Printf(
            "  HighLatchStatus after this phase: 1 -- PASS: the ramp crossed the "
            "stimulus threshold at least once. The crossing-to-lockout-reload window is\r\n"
            "  faster than this phase's 2 ms poll interval, so the live per-sample check\r\n"
            "  above may show no \"-> comparator tripped\" line even on a passing run --\r\n"
            "  the latch, not the live poll, is the reliable signal for this phase.\r\n\r\n");
    }
    else
    {
        testPassed = FALSE;
        AppUtils_Printf(
            "  HighLatchStatus after this phase: 0 -- FAIL: the ramp never crossed the "
            "stimulus threshold. Consider lowering CDD_CMPSS_RAMPGEN_DAC_STIMULUS toward\r\n"
            "  the deeper end of the ramp's proven-reachable range.\r\n\r\n");
    }

    /* ================================================================= */
    /* PHASE 3: Live shadow update via SetRampShadow() */
    /* ================================================================= */
    AppUtils_Printf("Phase 3: SetRampShadow() double-buffering\r\n");

    if (E_NOT_OK == Cdd_Cmpss_GetRampActiveParams(Cdd_CmpssConf_CddCmpssHwInstance_CddCmpssHwInstance_0,
                                                  CDD_CMPSS_SIDE_HIGH, &active_params))
    {
        testPassed = FALSE;
    }
    AppUtils_Printf("  Active RefVal=%u StepVal=%u BEFORE update\r\n", (uint32)active_params.RefVal,
                    (uint32)active_params.StepVal);

    /* Vary RefVal as well as StepVal -- checking only one field can't distinguish "the whole
     * shadow-load mechanism works" from "this one field happened to read back correctly." */
    shadow_params.RefVal  = 40000U;
    shadow_params.StepVal = 4U; /* faster decrement */
    shadow_params.Delay   = 0U;
    shadow_params.ClkDiv  = CDD_CMPSS_RAMPGEN_CLKDIV;
    if (E_NOT_OK == Cdd_Cmpss_SetRampShadow(Cdd_CmpssConf_CddCmpssHwInstance_CddCmpssHwInstance_0, CDD_CMPSS_SIDE_HIGH,
                                            &shadow_params))
    {
        testPassed = FALSE;
    }

    if (E_NOT_OK == Cdd_Cmpss_GetRampActiveParams(Cdd_CmpssConf_CddCmpssHwInstance_CddCmpssHwInstance_0,
                                                  CDD_CMPSS_SIDE_HIGH, &active_params))
    {
        testPassed = FALSE;
    }
    AppUtils_Printf(
        "  Active RefVal=%u StepVal=%u immediately after SetRampShadow (should still be "
        "the OLD values -- shadow not yet loaded)\r\n",
        (uint32)active_params.RefVal, (uint32)active_params.StepVal);

    /* Shadow loads into active on the next EPWMnSYNCPER. This phase's period is ~4.8 ms (TBCLK =
     * (SYSCLK/2)/4 = 25 MHz, TBPRD=60000, up-down mode); wait 6 ms, deliberately longer than the
     * nominal period rather than equal to it, so the intervening EPWMnSYNCPER has unambiguously
     * already occurred by the time the readback below happens. */
    McalLib_DelayUsec(6000U);
    if (E_NOT_OK == Cdd_Cmpss_GetRampActiveParams(Cdd_CmpssConf_CddCmpssHwInstance_CddCmpssHwInstance_0,
                                                  CDD_CMPSS_SIDE_HIGH, &active_params))
    {
        testPassed = FALSE;
    }
    if ((40000U == active_params.RefVal) && (4U == active_params.StepVal))
    {
        AppUtils_Printf(
            "  Active RefVal=%u StepVal=%u AFTER next sync -- PASS: both fields loaded "
            "from shadow into active\r\n\r\n",
            (uint32)active_params.RefVal, (uint32)active_params.StepVal);
    }
    else
    {
        testPassed = FALSE;
        AppUtils_Printf(
            "  Active RefVal=%u StepVal=%u AFTER next sync -- FAIL: expected "
            "RefVal=40000 StepVal=4, at least one field did not load from shadow\r\n\r\n",
            (uint32)active_params.RefVal, (uint32)active_params.StepVal);
    }

    /* ================================================================= */
    /* PHASE 4: Cross-trigger the Low ramp from the High ramp */
    /* ================================================================= */
    AppUtils_Printf("Phase 4: ConfigRampXTrigger - Low ramp triggered by High ramp end-of-ramp\r\n");

    /* "End of ramp" (EOR) for cross-trigger purposes is the COMPHSTS rising edge itself -- the same
     * comparator-trip lockout event already exercised in Phases 1-3 (RAMPLOADSEL is documented as
     * "selected on a comparator trip event" in Cdd_Cmpss_RampLoadSelType) -- not the ramp counter
     * free-running down to a literal zero. RAMPHSTS never reaches zero in this example in the first
     * place: the lockout always reloads it once it crosses the BufDac stimulus, well before zero.
     * Leave both the stimulus and the High ramp's EPWM1 period exactly as Phases 1-3 left them --
     * the High ramp keeps crossing the stimulus and re-triggering the lockout every ~4.8 ms period,
     * so a COMPHSTS edge (the EOR event the Low ramp's cross-trigger below depends on) is already
     * occurring regularly with no reconfiguration needed here. */
    ramp_cfg.Enable  = TRUE;
    ramp_cfg.Dir     = CDD_CMPSS_RAMP_DIR_DECREMENT;
    ramp_cfg.Source  = CDD_CMPSS_SOURCE_EPWM1;
    ramp_cfg.RefVal  = CDD_CMPSS_RAMPGEN_REFVAL;
    ramp_cfg.StepVal = CDD_CMPSS_RAMPGEN_STEPVAL;
    ramp_cfg.ClkDiv  = CDD_CMPSS_RAMPGEN_CLKDIV;
    ramp_cfg.Delay   = 0U;
    ramp_cfg.LoadSel = CDD_CMPSS_RAMP_LOAD_FROM_ACTIVE;
    if (E_NOT_OK ==
        Cdd_Cmpss_ConfigRamp(Cdd_CmpssConf_CddCmpssHwInstance_CddCmpssHwInstance_0, CDD_CMPSS_SIDE_LOW, &ramp_cfg))
    {
        testPassed = FALSE;
    }

    /* The ramp's load/decrement state machine only engages once DACSOURCE=1 for the side it
     * drives -- ConfigRamp() alone does not switch this, so the Low DAC must also be armed with
     * DacSource=RAMP here, mirroring Phase 1's High-side sequence. */
    dac_cfg.InitValue   = 0U;
    dac_cfg.DacSource   = CDD_CMPSS_DAC_SOURCE_RAMP;
    dac_cfg.InitValueDE = 0U;
    if (E_NOT_OK ==
        Cdd_Cmpss_ConfigDac(Cdd_CmpssConf_CddCmpssHwInstance_CddCmpssHwInstance_0, CDD_CMPSS_SIDE_LOW, &dac_cfg))
    {
        testPassed = FALSE;
    }

    if (E_NOT_OK == Cdd_Cmpss_ConfigRampXTrigger(Cdd_CmpssConf_CddCmpssHwInstance_CddCmpssHwInstance_0,
                                                 CDD_CMPSS_XTRIG_RAMPL_BY_RAMPH))
    {
        testPassed = FALSE;
    }

    if (E_NOT_OK ==
        Cdd_Cmpss_GetRampStatus(Cdd_CmpssConf_CddCmpssHwInstance_CddCmpssHwInstance_0, CDD_CMPSS_SIDE_LOW, &ramp_count))
    {
        testPassed = FALSE;
    }
    low_ramp_baseline = ramp_count;
    AppUtils_Printf(
        "  Low RAMPLSTS immediately after enabling cross-trigger = %u (holds at reset\r\n"
        "  value until the High ramp completes an end-of-ramp cycle)\r\n",
        (uint32)ramp_count);

    /* Once cross-triggered, the Low ramp free-runs on the same fast lockout-reload cycle the High
     * ramp itself exhibits in Phase 2 (each cycle reloads RAMPLSTS back to RefVal, the same value
     * as low_ramp_baseline, then decrements again) -- a single snapshot taken at an arbitrary
     * instant has real odds of coincidentally landing on a reload edge and reading back RefVal even
     * though the cross-trigger is genuinely firing. Poll and track the minimum observed value across
     * the worst-case window instead, mirroring Phase 2's ramp_count_min technique for the same class
     * of fast-cycling register. */
    ramp_count_min = 0xFFFFU;
    for (i = 0U; i < 25U; i++)
    {
        if (E_NOT_OK == Cdd_Cmpss_GetRampStatus(Cdd_CmpssConf_CddCmpssHwInstance_CddCmpssHwInstance_0,
                                                CDD_CMPSS_SIDE_LOW, &ramp_count))
        {
            testPassed = FALSE;
        }
        if (ramp_count < ramp_count_min)
        {
            ramp_count_min = ramp_count;
        }
        McalLib_DelayUsec(2000U);
    }
    if (ramp_count_min < CDD_CMPSS_RAMPGEN_REFVAL)
    {
        AppUtils_Printf(
            "  Low RAMPLSTS minimum observed after enabling cross-trigger = %u (baseline was %u) "
            "-- PASS: moved off its reset baseline, the cross-trigger genuinely fired\r\n\r\n",
            (uint32)ramp_count_min, (uint32)low_ramp_baseline);
    }
    else
    {
        testPassed = FALSE;
        AppUtils_Printf(
            "  Low RAMPLSTS minimum observed after enabling cross-trigger = %u (baseline was %u) "
            "-- FAIL: still at its reset baseline, the cross-trigger did not fire\r\n\r\n",
            (uint32)ramp_count_min, (uint32)low_ramp_baseline);
    }

    if (E_NOT_OK == Cdd_Cmpss_SetModuleEnable(Cdd_CmpssConf_CddCmpssHwInstance_CddCmpssHwInstance_0, FALSE))
    {
        testPassed = FALSE;
    }
    Cdd_Cmpss_DeInit();
    AppUtils_Printf("Example complete.\r\n");

    if (testPassed == TRUE)
    {
        AppUtils_Printf("\nCdd_Cmpss_Example_RampGenerator Example PASSED\n");
    }
    else
    {
        AppUtils_Printf("\nCdd_Cmpss_Example_RampGenerator Example FAILED\n");
    }

    while (TRUE == loop_running)
    {
        /* Spin forever -- results observable via debugger/UART */
    }

    return 0;
}

/*********************************************************************************************************************
 *  Local Functions Definition
 *********************************************************************************************************************/
static void ConfigureEpwmSyncSource(void)
{
    Cdd_Pwm_SetTimeBaseCounter(CddPwmConf_CddPwmHwUnitConfig_CddPwmHwUnitConfig_0, 0U);
    Cdd_Pwm_SetClockPrescaler(CddPwmConf_CddPwmHwUnitConfig_CddPwmHwUnitConfig_0, CDD_CMPSS_RAMPGEN_EPWM_PRESCALE,
                              CDD_CMPSS_RAMPGEN_EPWM_HSPRESCALE);
    Cdd_Pwm_SetTimeBaseCounterMode(CddPwmConf_CddPwmHwUnitConfig_CddPwmHwUnitConfig_0, CDD_PWM_COUNTER_MODE_UP_DOWN);
    Cdd_Pwm_SetTimeBasePeriod(CddPwmConf_CddPwmHwUnitConfig_CddPwmHwUnitConfig_0, CDD_CMPSS_RAMPGEN_EPWM_PERIOD);

    /* EPWMxSYNCPER -- the signal CMPSS's TRIGSYNC / COMPDACHCTL[RAMPSOURCE] actually consumes -- is
     * produced by a mux that is completely separate from EPWMxSYNCOUT. EPWMxSYNCOUT is the one
     * driven by TBCTL[SWFSYNC]/SYNCOUTEN (what Cdd_Pwm_ForceSyncPulse() and
     * Cdd_Pwm_ConfigureSyncOutPulseSource() control) and feeds EPWM-to-EPWM chaining (EPWMxSYNCI);
     * it has no path to CMPSS. EPWMxSYNCPER is selected only by HRPCTL[PWMSYNCSEL] from a genuine
     * TBCTR match (CTR=PRD or CTR=zero) -- there is no software-force bit for it. The buffered DAC
     * is synchronized from this same signal. Select CTR=zero so EPWMxSYNCPER pulses once per
     * up-down cycle. */
    Cdd_Pwm_HrpwmSetSyncPulseSource(CddPwmConf_CddPwmHwUnitConfig_CddPwmHwUnitConfig_0,
                                    CDD_PWM_HRPWM_PWMSYNC_SOURCE_ZERO);
}

/*********************************************************************************************************************
 *  End of File: Cdd_Cmpss_Example_RampGenerator.c
 *********************************************************************************************************************/

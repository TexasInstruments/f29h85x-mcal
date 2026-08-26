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
 *  File:       Cdd_Cmpss_Example_RuntimeConfig.c
 *  Generator:  None
 *
 *  Description:  This example demonstrates CMPSS1's runtime reconfiguration APIs: ConfigComparator(),
 *  ConfigDac() with GetDacActiveValue() readback, ConfigFilter() (contrasting a loose vs. strict
 *  majority-vote window against the same bouncing stimulus), ConfigSyncClear(), ApplyLock() (proving a
 *  locked write is silently ignored by hardware). The trip stimulus is
 *  generated internally by the on-board Buffered DAC A (wired to CMPIN1P), so the example is fully
 *  self-contained and requires no external signal source.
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
#define CDD_CMPSS_RUNTIMECFG_EPWM_PRESCALE   (CDD_PWM_CLOCK_DIVIDER_4)
#define CDD_CMPSS_RUNTIMECFG_EPWM_HSPRESCALE (CDD_PWM_HSCLOCK_DIVIDER_1)
#define CDD_CMPSS_RUNTIMECFG_EPWM_PERIOD     ((uint16)60000U)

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
    Cdd_Cmpss_StatusType        status;
    Cdd_Cmpss_CompCfgType       comp_cfg;
    Cdd_Cmpss_SingleDacCfgType  dac_cfg;
    uint16                      active_value;
    Cdd_Cmpss_FilterCfgType     filt_cfg;
    Cdd_Cmpss_CompOutputCfgType out_cfg;
    uint8                       burst;
    uint16                      sweep_thresh;
    uint16                      crossing_low;
    uint16                      crossing_high;
    uint16                      working_thresh;
    volatile boolean            loop_running = TRUE;
    boolean                     testPassed   = TRUE;
    boolean                     invert_false_status;
    boolean                     calibration_valid;
    boolean                     before_lock_status;

    EcuM_Init();
    DeviceSupport_Init();
    AppUtils_Init(200000000U);

    AppUtils_Printf("Cdd_Cmpss_Example_RuntimeConfig example started\r\n");
    AppUtils_Printf("======================================================\r\n\r\n");
    AppUtils_Printf("Hardware setup:\r\n");
    AppUtils_Printf("  - DACOUTA wired to AIO173 (CMPIN1P)\r\n");
    AppUtils_Printf("  - 3.3V wired to ADCINB0 (VDAC reference)\r\n");
    AppUtils_Printf("  - Trip stimulus is generated on-board; no external signal needed\r\n\r\n");

    {
        Std_VersionInfoType version_info;
        Cdd_Cmpss_GetVersionInfo(&version_info);
        AppUtils_Printf("CDD_CMPSS driver version: %u.%u.%u (vendor %u, module %u)\r\n\r\n",
                        (uint32)version_info.sw_major_version, (uint32)version_info.sw_minor_version,
                        (uint32)version_info.sw_patch_version, (uint32)version_info.vendorID,
                        (uint32)version_info.moduleID);
    }

    Cdd_Cmpss_Init(NULL_PTR);
    if (E_NOT_OK == Cdd_Cmpss_SetModuleEnable(Cdd_CmpssConf_CddCmpssHwInstance_CddCmpssHwInstance_0, TRUE))
    {
        testPassed = FALSE;
    }
    DAC_setReferenceVoltage(DACA_BASE, DAC_REF_VDAC);
    DAC_setLoadMode(DACA_BASE, DAC_LOAD_SYSCLK);
    DAC_setGainMode(DACA_BASE, DAC_GAIN_ONE);
    DAC_enableOutput(DACA_BASE);
    McalLib_DelayUsec(10U); /* power-up settling before the DAC output is valid */
    DAC_setShadowValue(DACA_BASE, 500U);
    McalLib_DelayUsec(500U);

    /* ================================================================= */
    /* PHASE 1: Runtime comparator reconfiguration */
    /* ================================================================= */
    AppUtils_Printf("Phase 1: ConfigComparator() - flip Invert at runtime, observe trip polarity\r\n");
    /* BufDac (the external buffered DAC driving CMPIN1P) is set to 3500 codes, well above the
     * CMPSS internal threshold DAC's value at this point in the sequence -- still 0, its
     * Init-time default for the high comparator, since ConfigDac() has not been called yet --
     * so the comparator trips HIGH with Invert=FALSE below. */
    DAC_setShadowValue(DACA_BASE, 3500U);

    comp_cfg.Source  = CDD_CMPSS_COMP_SOURCE_DAC;
    comp_cfg.Invert  = FALSE;
    comp_cfg.AsyncEn = FALSE;
    if (E_NOT_OK == Cdd_Cmpss_ConfigComparator(Cdd_CmpssConf_CddCmpssHwInstance_CddCmpssHwInstance_0,
                                               CDD_CMPSS_SIDE_HIGH, &comp_cfg))
    {
        testPassed = FALSE;
    }
    McalLib_DelayUsec(200U); /* let the filter's live output settle to the new Invert setting before reading it */
    if (E_NOT_OK == Cdd_Cmpss_GetStatus(Cdd_CmpssConf_CddCmpssHwInstance_CddCmpssHwInstance_0, &status))
    {
        testPassed = FALSE;
    }
    AppUtils_Printf("  Invert=FALSE: HighCompStatus=%u\r\n", (uint32)status.HighCompStatus);
    invert_false_status = status.HighCompStatus;

    comp_cfg.Invert = TRUE;
    if (E_NOT_OK == Cdd_Cmpss_ConfigComparator(Cdd_CmpssConf_CddCmpssHwInstance_CddCmpssHwInstance_0,
                                               CDD_CMPSS_SIDE_HIGH, &comp_cfg))
    {
        testPassed = FALSE;
    }
    McalLib_DelayUsec(200U);
    if (E_NOT_OK == Cdd_Cmpss_GetStatus(Cdd_CmpssConf_CddCmpssHwInstance_CddCmpssHwInstance_0, &status))
    {
        testPassed = FALSE;
    }
    AppUtils_Printf("  Invert=TRUE:  HighCompStatus=%u (should flip vs. above)\r\n\r\n", (uint32)status.HighCompStatus);
    if (status.HighCompStatus == invert_false_status)
    {
        testPassed = FALSE;
    }

    comp_cfg.Invert = FALSE; /* restore for the remaining phases */
    if (E_NOT_OK == Cdd_Cmpss_ConfigComparator(Cdd_CmpssConf_CddCmpssHwInstance_CddCmpssHwInstance_0,
                                               CDD_CMPSS_SIDE_HIGH, &comp_cfg))
    {
        testPassed = FALSE;
    }

    /* ================================================================= */
    /* PHASE 2: Runtime DAC reconfiguration */
    /* ================================================================= */
    AppUtils_Printf("Phase 2: ConfigDac() + GetDacActiveValue()\r\n");
    dac_cfg.InitValue   = 1000U;
    dac_cfg.DacSource   = CDD_CMPSS_DAC_SOURCE_SHADOW;
    dac_cfg.InitValueDE = 0U;
    if (E_NOT_OK ==
        Cdd_Cmpss_ConfigDac(Cdd_CmpssConf_CddCmpssHwInstance_CddCmpssHwInstance_0, CDD_CMPSS_SIDE_HIGH, &dac_cfg))
    {
        testPassed = FALSE;
    }
    if (E_NOT_OK == Cdd_Cmpss_GetDacActiveValue(Cdd_CmpssConf_CddCmpssHwInstance_CddCmpssHwInstance_0,
                                                CDD_CMPSS_SIDE_HIGH, &active_value))
    {
        testPassed = FALSE;
    }
    AppUtils_Printf("  Configured InitValue=1000, active DAC register reads back %u\r\n\r\n", (uint32)active_value);
    if (1000U != active_value)
    {
        testPassed = FALSE;
    }

    /* ================================================================= */
    /* PHASE 3: Runtime filter reconfiguration - prove majority-vote filtering */
    /* ================================================================= */
    AppUtils_Printf("Phase 3: ConfigFilter() - loose vs. strict majority-vote filtering\r\n");

    /* Calibrate the DAC threshold by bracketing BOTH BufDac stimulus levels independently, before
     * trusting any filter/latch result below. BufDac and the CMPSS internal threshold DAC are two
     * independent physical DACs joined only by an external jumper wire (DACOUTA/ADCINA0 -> AIO173);
     * using the midpoint between two measured crossing points, rather than a fixed or
     * single-endpoint-derived threshold, keeps the working threshold correct regardless of any
     * fixed offset or gain mismatch between the two DACs. */
    crossing_low = 4095U;
    DAC_setShadowValue(DACA_BASE, 500U);
    McalLib_DelayUsec(500U);
    for (sweep_thresh = 50U; sweep_thresh <= 4000U; sweep_thresh += 50U)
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
            crossing_low = sweep_thresh;
            break;
        }
    }

    crossing_high = 4095U;
    DAC_setShadowValue(DACA_BASE, 3500U);
    McalLib_DelayUsec(500U);
    for (sweep_thresh = 50U; sweep_thresh <= 4000U; sweep_thresh += 50U)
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
            crossing_high = sweep_thresh;
            break;
        }
    }

    AppUtils_Printf("  Calibration sweep: BufDac=500 crosses at ~%u, BufDac=3500 crosses at ~%u\r\n",
                    (uint32)crossing_low, (uint32)crossing_high);

    /* Midpoint between the two measured crossing points -- genuinely between where the two
     * stimulus levels separate, verified (not assumed) by the raw check below. If the two
     * crossing points did not separate by more than one sweep step, fall back to the lower
     * crossing point; the raw check will make that failure visible either way. */
    if (crossing_high > (uint16)(crossing_low + 50U))
    {
        working_thresh = (uint16)(crossing_low + ((crossing_high - crossing_low) / 2U));
    }
    else
    {
        working_thresh = crossing_low;
    }

    calibration_valid = TRUE;
    if (4095U == working_thresh)
    {
        /* Neither sweep above found a HighCompStatus=0 crossing, so working_thresh is still
         * pinned at its 4095 sentinel -- the internal threshold DAC would be driven to the top
         * of its 12-bit range, above both BufDac stimulus levels, and could never be tripped by
         * either one. */
        testPassed        = FALSE;
        calibration_valid = FALSE;
        AppUtils_Printf(
            "  ERROR: calibration sweep found no crossing point; working_thresh is pinned at "
            "the DAC code maximum (4095) and cannot trip on either stimulus level.\r\n\r\n");
    }

    dac_cfg.InitValue   = working_thresh;
    dac_cfg.DacSource   = CDD_CMPSS_DAC_SOURCE_SHADOW;
    dac_cfg.InitValueDE = 0U;
    if (E_NOT_OK ==
        Cdd_Cmpss_ConfigDac(Cdd_CmpssConf_CddCmpssHwInstance_CddCmpssHwInstance_0, CDD_CMPSS_SIDE_HIGH, &dac_cfg))
    {
        testPassed = FALSE;
    }
    McalLib_DelayUsec(200U);
    AppUtils_Printf("  Working threshold for this phase set to %u\r\n", (uint32)working_thresh);

    DAC_setShadowValue(DACA_BASE, 500U);
    McalLib_DelayUsec(500U);
    if (E_NOT_OK == Cdd_Cmpss_GetStatus(Cdd_CmpssConf_CddCmpssHwInstance_CddCmpssHwInstance_0, &status))
    {
        testPassed = FALSE;
    }
    AppUtils_Printf("  Raw comparator check: BufDac=500  -> HighCompStatus=%u (expect 0)\r\n",
                    (uint32)status.HighCompStatus);
    if (FALSE != status.HighCompStatus)
    {
        testPassed        = FALSE;
        calibration_valid = FALSE;
    }
    DAC_setShadowValue(DACA_BASE, 3500U);
    McalLib_DelayUsec(500U);
    if (E_NOT_OK == Cdd_Cmpss_GetStatus(Cdd_CmpssConf_CddCmpssHwInstance_CddCmpssHwInstance_0, &status))
    {
        testPassed = FALSE;
    }
    AppUtils_Printf(
        "  Raw comparator check: BufDac=3500 -> HighCompStatus=%u (expect 1 -- if this "
        "reads 0, the calibration sweep above did not find a usable threshold and the "
        "filter/latch results below are not meaningful)\r\n\r\n",
        (uint32)status.HighCompStatus);
    if (TRUE != status.HighCompStatus)
    {
        testPassed        = FALSE;
        calibration_valid = FALSE;
    }

    if (TRUE == calibration_valid)
    {
        /* FiltInSel=0 selects the comparator's own output as the filter input -- the only value
         * observable in this self-contained example. Values 1-7 select an external EXT_FILTIN signal,
         * which needs wiring this example doesn't have; SetFilterInput() is still exercised here so the
         * API itself is demonstrated even though the value doesn't change from its Init-time default. */
        if (E_NOT_OK ==
            Cdd_Cmpss_SetFilterInput(Cdd_CmpssConf_CddCmpssHwInstance_CddCmpssHwInstance_0, CDD_CMPSS_SIDE_HIGH, 0U))
        {
            testPassed = FALSE;
        }

        /* Loose filter: 4-sample window, majority of 3.
         * ClkPrescale=39 (divisor 40) gives a 200 ns sample period at 200 MHz SYSCLK -- chosen so the
         * loose filter's ~3-sample (~0.6 us) trip time and the strict filter's ~9-sample (~1.8 us) trip
         * time straddle an achievable microsecond-scale burst pulse width below. A much smaller
         * prescale (e.g. a 25 ns sample period) makes both filters saturate within a few hundred
         * nanoseconds regardless of window size -- far faster than any burst pulse a
         * McalLib_DelayUsec() loop can produce -- so no burst timing could show a loose-vs-strict
         * contrast at that rate; the sample clock must stay slow enough for the two filters' trip
         * times to remain distinguishable at the microsecond-scale burst widths used below. */
        filt_cfg.Enable      = TRUE;
        filt_cfg.FiltInSel   = 0U;
        filt_cfg.SampWin     = 3U;
        filt_cfg.Thresh      = 2U;
        filt_cfg.ClkPrescale = 39U;
        if (E_NOT_OK == Cdd_Cmpss_ConfigFilter(Cdd_CmpssConf_CddCmpssHwInstance_CddCmpssHwInstance_0,
                                               CDD_CMPSS_SIDE_HIGH, &filt_cfg))
        {
            testPassed = FALSE;
        }
        if (E_NOT_OK ==
            Cdd_Cmpss_InitFilter(Cdd_CmpssConf_CddCmpssHwInstance_CddCmpssHwInstance_0, CDD_CMPSS_SIDE_HIGH))
        {
            testPassed = FALSE;
        }

        /* CTRIP/CTRIPOUT routing must be configured after the filter is initialized, or the
         * routed output can reflect a stale/uninitialized filter state. */
        out_cfg.CtripSel    = CDD_CMPSS_TRIP_SEL_FILTER;
        out_cfg.CtripoutSel = CDD_CMPSS_TRIP_SEL_FILTER;
        if (E_NOT_OK == Cdd_Cmpss_ConfigOutputs(Cdd_CmpssConf_CddCmpssHwInstance_CddCmpssHwInstance_0,
                                                CDD_CMPSS_SIDE_HIGH, &out_cfg))
        {
            testPassed = FALSE;
        }
        McalLib_DelayUsec(200U); /* let the FILINIT seed settle before trusting the filter's state */

        AppUtils_Printf("  Loose filter (SampWin=3, Thresh=2): driving brief bouncing pulses\r\n");
        for (burst = 0U; burst < 6U; burst++)
        {
            /* High dwell ~1 us -- past the loose filter's ~3-sample trip point, short of the strict
             * filter's ~9-sample trip point at the 200 ns/sample rate above. Low dwell ~50 us -- kept
             * well beyond the strict filter's 16-sample window depth even if the true sample rate runs
             * slower than the 200 ns nominally computed from ClkPrescale, so each pulse is fully
             * flushed from the window before the next one arrives (no cross-bounce accumulation toward
             * the strict filter's majority across iterations). */
            DAC_setShadowValue(DACA_BASE, 3500U);
            McalLib_DelayUsec(1U);
            DAC_setShadowValue(DACA_BASE, 500U);
            McalLib_DelayUsec(50U);
        }
        if (E_NOT_OK == Cdd_Cmpss_GetStatus(Cdd_CmpssConf_CddCmpssHwInstance_CddCmpssHwInstance_0, &status))
        {
            testPassed = FALSE;
        }
        AppUtils_Printf(
            "  After bouncing burst: HighLatchStatus=%u (loose filter lets brief blips "
            "through)\r\n\r\n",
            (uint32)status.HighLatchStatus);
        if (FALSE == status.HighLatchStatus)
        {
            testPassed = FALSE;
        }
        if (E_NOT_OK ==
            Cdd_Cmpss_ClearLatch(Cdd_CmpssConf_CddCmpssHwInstance_CddCmpssHwInstance_0, CDD_CMPSS_SIDE_HIGH))
        {
            testPassed = FALSE;
        }
        McalLib_DelayUsec(200U);

        /* Strict filter: 16-sample window, majority of 9 -- needs a genuine sustained majority.
         * ClkPrescale=799 (divisor 800, ~4 us/sample nominally at 200 MHz) is used instead of the
         * loose filter's divisor of 40 because the filter's actual sample period does not track the
         * ClkPrescale-derived nominal value exactly -- other stages in the clock path between SYSCLK
         * and the filter's sample clock can make the achieved sample rate faster than the ~200 ns
         * nominally computed from ClkPrescale=39. This much larger prescale keeps the window's real
         * duration safely longer than any 1 us blip regardless of that margin, while the 2000 us
         * sustained-change hold below still comfortably clears the 9-sample majority. */
        filt_cfg.SampWin     = 15U;
        filt_cfg.Thresh      = 8U;
        filt_cfg.ClkPrescale = 799U;
        if (E_NOT_OK == Cdd_Cmpss_ConfigFilter(Cdd_CmpssConf_CddCmpssHwInstance_CddCmpssHwInstance_0,
                                               CDD_CMPSS_SIDE_HIGH, &filt_cfg))
        {
            testPassed = FALSE;
        }
        if (E_NOT_OK ==
            Cdd_Cmpss_InitFilter(Cdd_CmpssConf_CddCmpssHwInstance_CddCmpssHwInstance_0, CDD_CMPSS_SIDE_HIGH))
        {
            testPassed = FALSE;
        }
        McalLib_DelayUsec(200U); /* let the FILINIT seed settle before trusting the filter's state */

        AppUtils_Printf("  Strict filter (SampWin=15, Thresh=8): driving the SAME bouncing pulses\r\n");
        for (burst = 0U; burst < 6U; burst++)
        {
            DAC_setShadowValue(DACA_BASE, 3500U);
            McalLib_DelayUsec(1U);
            DAC_setShadowValue(DACA_BASE, 500U);
            McalLib_DelayUsec(50U);
        }
        if (E_NOT_OK == Cdd_Cmpss_GetStatus(Cdd_CmpssConf_CddCmpssHwInstance_CddCmpssHwInstance_0, &status))
        {
            testPassed = FALSE;
        }
        AppUtils_Printf(
            "  After bouncing burst: HighLatchStatus=%u (strict filter should reject the "
            "blips)\r\n",
            (uint32)status.HighLatchStatus);
        if (TRUE == status.HighLatchStatus)
        {
            testPassed = FALSE;
        }

        DAC_setShadowValue(DACA_BASE, 3500U);
        McalLib_DelayUsec(2000U); /* sustained -- long enough to build a real majority */
        if (E_NOT_OK == Cdd_Cmpss_GetStatus(Cdd_CmpssConf_CddCmpssHwInstance_CddCmpssHwInstance_0, &status))
        {
            testPassed = FALSE;
        }
        AppUtils_Printf(
            "  After a SUSTAINED level change: HighLatchStatus=%u (strict filter trips on "
            "genuine, sustained input)\r\n\r\n",
            (uint32)status.HighLatchStatus);
        if (FALSE == status.HighLatchStatus)
        {
            testPassed = FALSE;
        }
        if (E_NOT_OK ==
            Cdd_Cmpss_ClearLatch(Cdd_CmpssConf_CddCmpssHwInstance_CddCmpssHwInstance_0, CDD_CMPSS_SIDE_HIGH))
        {
            testPassed = FALSE;
        }
        DAC_setShadowValue(DACA_BASE, 500U);
    }
    else
    {
        AppUtils_Printf(
            "  Skipping loose/strict filter tests -- the calibration gate above did not find a "
            "usable threshold.\r\n\r\n");
    }

    /* ================================================================= */
    /* PHASE 4: ConfigSyncClear() - automatic latch clear on EPWMnSYNCPER */
    /* ================================================================= */
    AppUtils_Printf("Phase 4: ConfigSyncClear() - latch clears automatically, no ClearLatch() call\r\n");
    ConfigureEpwmSyncSource();

    if (E_NOT_OK ==
        Cdd_Cmpss_ConfigSyncClear(Cdd_CmpssConf_CddCmpssHwInstance_CddCmpssHwInstance_0, CDD_CMPSS_SIDE_HIGH, TRUE))
    {
        testPassed = FALSE;
    }
    McalLib_DelayUsec(200U);

    DAC_setShadowValue(DACA_BASE, 3500U);
    McalLib_DelayUsec(2000U);
    DAC_setShadowValue(DACA_BASE, 500U);
    McalLib_DelayUsec(200U);
    if (E_NOT_OK == Cdd_Cmpss_GetStatus(Cdd_CmpssConf_CddCmpssHwInstance_CddCmpssHwInstance_0, &status))
    {
        testPassed = FALSE;
    }
    AppUtils_Printf("  Latch set: HighLatchStatus=%u\r\n", (uint32)status.HighLatchStatus);

    /* EPWMCLK = SYSCLK / 2 = 100 MHz (SYSCLK is 200 MHz, per the AppUtils_Init() call above), and
     * TBCLK = EPWMCLK / (CLKDIV * HSPCLKDIV) = 100 MHz / 4 = 25 MHz for the
     * CDD_CMPSS_RUNTIMECFG_EPWM_PRESCALE / CDD_CMPSS_RUNTIMECFG_EPWM_HSPRESCALE setting used by
     * ConfigureEpwmSyncSource() above. One full up-down period is 2 * TBPRD / TBCLK =
     * 2 * 60000 / 25 MHz ~= 4.8 ms. The 6 ms wait below is deliberately longer than that nominal
     * period, with margin, to guarantee at least one EPWMnSYNCPER pulse has occurred by the time
     * the latch is read back. */
    McalLib_DelayUsec(6000U);
    if (E_NOT_OK == Cdd_Cmpss_GetStatus(Cdd_CmpssConf_CddCmpssHwInstance_CddCmpssHwInstance_0, &status))
    {
        testPassed = FALSE;
    }
    AppUtils_Printf(
        "  After one EPWM1 sync period, no explicit ClearLatch(): HighLatchStatus=%u "
        "(should now be clear)\r\n\r\n",
        (uint32)status.HighLatchStatus);
    if (FALSE != status.HighLatchStatus)
    {
        testPassed = FALSE;
    }

    if (E_NOT_OK ==
        Cdd_Cmpss_ConfigSyncClear(Cdd_CmpssConf_CddCmpssHwInstance_CddCmpssHwInstance_0, CDD_CMPSS_SIDE_HIGH, FALSE))
    {
        testPassed = FALSE;
    }

    /* ================================================================= */
    /* PHASE 5: ApplyLock() - prove a genuinely-locked write is silently ignored */
    /* ================================================================= */
    AppUtils_Printf("Phase 5: ApplyLock(COMPCTL) - subsequent ConfigComparator() writes are ignored\r\n");

    /* COMPCTL is chosen here (not DACCTL) because ConfigComparator()'s Source/Invert/AsyncEn bits
     * all live entirely within COMPCTL, and COMPLOCK.COMPCTL locks write-access to the whole
     * COMPCTL register with no split like DACCTL's -- so this is a genuinely and fully locked
     * write, observable via the same live HighCompStatus readback Phase 1 already used to prove
     * the Invert bit's un-locked effect. */
    comp_cfg.Source  = CDD_CMPSS_COMP_SOURCE_DAC;
    comp_cfg.Invert  = FALSE;
    comp_cfg.AsyncEn = FALSE;
    if (E_NOT_OK == Cdd_Cmpss_ConfigComparator(Cdd_CmpssConf_CddCmpssHwInstance_CddCmpssHwInstance_0,
                                               CDD_CMPSS_SIDE_HIGH, &comp_cfg))
    {
        testPassed = FALSE;
    }
    McalLib_DelayUsec(200U);
    if (E_NOT_OK == Cdd_Cmpss_GetStatus(Cdd_CmpssConf_CddCmpssHwInstance_CddCmpssHwInstance_0, &status))
    {
        testPassed = FALSE;
    }
    AppUtils_Printf("  Before lock: Invert=FALSE, HighCompStatus=%u\r\n", (uint32)status.HighCompStatus);
    before_lock_status = status.HighCompStatus;

    if (E_NOT_OK == Cdd_Cmpss_ApplyLock(Cdd_CmpssConf_CddCmpssHwInstance_CddCmpssHwInstance_0, CDD_CMPSS_LOCK_COMPCTL))
    {
        testPassed = FALSE;
    }

    comp_cfg.Invert = TRUE;
    /* returns E_OK -- no software lock check */
    if (E_NOT_OK == Cdd_Cmpss_ConfigComparator(Cdd_CmpssConf_CddCmpssHwInstance_CddCmpssHwInstance_0,
                                               CDD_CMPSS_SIDE_HIGH, &comp_cfg))
    {
        testPassed = FALSE;
    }
    McalLib_DelayUsec(200U);
    if (E_NOT_OK == Cdd_Cmpss_GetStatus(Cdd_CmpssConf_CddCmpssHwInstance_CddCmpssHwInstance_0, &status))
    {
        testPassed = FALSE;
    }
    AppUtils_Printf(
        "  After lock: attempted Invert=TRUE, HighCompStatus=%u (should NOT flip vs. above --\r\n"
        "  the write to COMPCTL was silently ignored by hardware)\r\n\r\n",
        (uint32)status.HighCompStatus);
    if (status.HighCompStatus != before_lock_status)
    {
        testPassed = FALSE;
    }

    if (E_NOT_OK ==
        Cdd_Cmpss_ApplyLock(Cdd_CmpssConf_CddCmpssHwInstance_CddCmpssHwInstance_0,
                            (uint8)(CDD_CMPSS_LOCK_COMPHYSCTL | CDD_CMPSS_LOCK_DACCTL | CDD_CMPSS_LOCK_CTRIP)))
    {
        testPassed = FALSE;
    }

    /* Cleanup: DeInit still runs, but its own COMPCTL write is also silently ignored now that
     * COMPCTL is locked -- this is expected behavior, not a bug in this example. */
    if (E_NOT_OK == Cdd_Cmpss_SetModuleEnable(Cdd_CmpssConf_CddCmpssHwInstance_CddCmpssHwInstance_0, FALSE))
    {
        testPassed = FALSE;
    }
    Cdd_Cmpss_DeInit();
    AppUtils_Printf("Example complete.\r\n");

    if (testPassed == TRUE)
    {
        AppUtils_Printf("\nCdd_Cmpss_Example_RuntimeConfig Example PASSED\n");
    }
    else
    {
        AppUtils_Printf("\nCdd_Cmpss_Example_RuntimeConfig Example FAILED\n");
    }

    while (TRUE == loop_running)
    {
        /* Spin forever */
    }

    return 0;
}

/*********************************************************************************************************************
 *  Local Functions Definition
 *********************************************************************************************************************/
static void ConfigureEpwmSyncSource(void)
{
    Cdd_Pwm_SetTimeBaseCounter(CddPwmConf_CddPwmHwUnitConfig_CddPwmHwUnitConfig_0, 0U);
    Cdd_Pwm_SetClockPrescaler(CddPwmConf_CddPwmHwUnitConfig_CddPwmHwUnitConfig_0, CDD_CMPSS_RUNTIMECFG_EPWM_PRESCALE,
                              CDD_CMPSS_RUNTIMECFG_EPWM_HSPRESCALE);
    Cdd_Pwm_SetTimeBaseCounterMode(CddPwmConf_CddPwmHwUnitConfig_CddPwmHwUnitConfig_0, CDD_PWM_COUNTER_MODE_UP_DOWN);
    Cdd_Pwm_SetTimeBasePeriod(CddPwmConf_CddPwmHwUnitConfig_CddPwmHwUnitConfig_0, CDD_CMPSS_RUNTIMECFG_EPWM_PERIOD);

    /* EPWMxSYNCPER -- the signal CMPSS's TRIGSYNC / COMPDACHCTL[RAMPSOURCE] actually consumes --
     * is produced by a mux that is completely separate from EPWMxSYNCOUT. EPWMxSYNCOUT is the one
     * driven by TBCTL[SWFSYNC]/SYNCOUTEN (what Cdd_Pwm_ForceSyncPulse() and
     * Cdd_Pwm_ConfigureSyncOutPulseSource() control) and feeds EPWM-to-EPWM chaining (EPWMxSYNCI);
     * it has no path to CMPSS. EPWMxSYNCPER is selected only by HRPCTL[PWMSYNCSEL] from a genuine
     * TBCTR match (CTR=PRD or CTR=zero) -- there is no software-force bit for it. The buffered DAC
     * is synchronized from this same EPWMxSYNCPER signal. Select CTR=zero so EPWMxSYNCPER pulses
     * once per up-down cycle. */
    Cdd_Pwm_HrpwmSetSyncPulseSource(CddPwmConf_CddPwmHwUnitConfig_CddPwmHwUnitConfig_0,
                                    CDD_PWM_HRPWM_PWMSYNC_SOURCE_ZERO);
}

/*********************************************************************************************************************
 *  End of File: Cdd_Cmpss_Example_RuntimeConfig.c
 *********************************************************************************************************************/

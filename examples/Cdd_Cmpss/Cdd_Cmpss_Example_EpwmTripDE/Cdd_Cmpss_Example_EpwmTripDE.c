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
 *  File:       Cdd_Cmpss_Example_EpwmTripDE.c
 *  Generator:  None
 *
 *  Description:  This example demonstrates CMPSS1 driving EPWM1 trip zone protection with
 *  four progressively richer modes: async trip, filtered trip, filtered+hysteresis, and
 *  Diode Emulation (DE) mode. The trip stimulus is generated internally by the on-board
 *  Buffered DAC A (wired to CMPIN1P), so the example is fully self-contained and requires
 *  no external signal source.
 *
 *  Setup required for the example:
 *  - Wire DACOUTA/ADCINA0 to AIO173 (CMPIN1P)
 *  - Wire 3.3 V to ADCINB0 (VDAC reference)
 *  - Optionally monitor GPIO0/GPIO1 (EPWM1A/1B) and GPIO4 (CTRIPOUT1H) on oscilloscope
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

#define CDD_CMPSS_EPWM_PERIOD ((uint16)500U) /* Up-down period: 500 ticks @ 100 MHz = 10 µs period */
/* Slow TBCLK to CLKDIV=128 (781.25 kHz, 1 tick = 1.28 us); period = 1200 ticks (~1.54 ms),
 * window = 1000 ticks (~1.28 ms) -- comfortably longer than the 500 us DAC settling time, so
 * COMPHSTS can be sampled while the blanking window is still active. */
#define CDD_CMPSS_EPWM_BLANK_PERIOD ((uint16)1200U) /* slow-clock period for Phase 1B */
#define CDD_CMPSS_EPWM_BLANK_WINDOW ((uint16)1000U) /* blanking window length in slow ticks */
#define CDD_CMPSS_EPWM_CMPA         ((uint16)125U)  /* CMPA = 25% duty */
#define CDD_CMPSS_EPWM_CMPB         ((uint16)375U)  /* CMPB = 75% (PWM1B 50% duty centred) */

/* On-board Buffered DAC A codes used as the self-contained CMPIN1P stimulus (see
 * DAC_setShadowValue()), eliminating any dependency on external test equipment.
 * DAC_LOW sits below the main comparator threshold (2048, VDD/2); DAC_HIGH sits above it
 * for phases 1-3. DAC_DE_MID sits strictly between the main threshold (2048) and the DE-mode
 * threshold (3072, 75% of VDDA): a stimulus above both thresholds would trip regardless of
 * whether the DE-mode swap actually took effect, so only a value in this window can show that
 * the comparator is genuinely using the higher DE threshold instead of the main one. */
#define CDD_CMPSS_EPWM_DAC_LOW  ((uint16)500U)  /* ~0.40 V - below VDD/2 */
#define CDD_CMPSS_EPWM_DAC_HIGH ((uint16)3500U) /* ~2.82 V - above VDD/2 */
#define CDD_CMPSS_EPWM_DAC_DE_MID                                 \
    ((uint16)2560U) /* ~2.06 V - above the main threshold (2048), \
                     * below the DE threshold (3072) */

/* 1x hysteresis adds a 12 LSB dead band below the main threshold (2048): once tripped, the
 * comparator does not release until the input drops below 2048 - 12 = 2036. DAC_HYS_HIGH and
 * DAC_HYS_LOW straddle that dead band closely enough that a broken/ignored SetHysteresis() call
 * - which would release the comparator as soon as the input crosses back below 2048 - produces
 * observably different behaviour from a genuinely active 12 LSB band. */
#define CDD_CMPSS_EPWM_DAC_HYS_HIGH ((uint16)2054U) /* ~1.66 V - above the main threshold (2048) */
#define CDD_CMPSS_EPWM_DAC_HYS_LOW                                \
    ((uint16)2042U) /* ~1.65 V - below 2048, still above the 2036 \
                     * hysteresis release point */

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
static void ConfigureEpwm(void);
static void TripDetectionLoop(uint8 max_trips);

/*********************************************************************************************************************
 *  Local Inline Function Definitions and Function-Like Macros
 *********************************************************************************************************************/

/*********************************************************************************************************************
 *  External Functions Definition
 *********************************************************************************************************************/
void Cdd_Pwm_Hw0Notification(void)
{
    static uint32 count = 0U;
    if (count < 0xFFFFFFFFU)
    {
        count++;
    }
}

void Cdd_Pwm_TripNotification(uint16 TripZoneFlag)
{
    static uint32 count = 0U;
    (void)TripZoneFlag;
    if (count < 0xFFFFFFFFU)
    {
        count++;
    }

    /* Clear the CMPSS latch here, in the trip-zone ISR callback, rather than in the
     * polling loop in TripDetectionLoop(), which only observes trip status for
     * reporting purposes. */
    (void)Cdd_Cmpss_ClearLatch(Cdd_CmpssConf_CddCmpssHwInstance_CddCmpssHwInstance_0, CDD_CMPSS_SIDE_HIGH);
}

int main(void)
{
    Cdd_Cmpss_CompOutputCfgType out_cfg;
    Cdd_Cmpss_StatusType        status;
    uint8                       i;
    volatile boolean            loop_running = TRUE;
    boolean                     testPassed   = TRUE;

    EcuM_Init();

    DeviceSupport_Init();

    AppUtils_Init(200000000U);

    AppUtils_Printf("Cdd_Cmpss_Example_EpwmTripDE example started\r\n");
    AppUtils_Printf("=============================================\r\n\r\n");
    AppUtils_Printf("Hardware setup:\r\n");
    AppUtils_Printf("  - DACOUTA wired to AIO173 (CMPIN1P)\r\n");
    AppUtils_Printf("  - 3.3V wired to ADCINB0 (VDAC reference)\r\n");
    AppUtils_Printf("  - Trip stimulus is generated on-board; no external signal needed\r\n");
    AppUtils_Printf("  - Optionally monitor GPIO0/GPIO1 (EPWM1A/1B) on oscilloscope\r\n");
    AppUtils_Printf("  - Optionally monitor GPIO4 (CTRIPOUT1H) on oscilloscope\r\n\r\n");

    /* EcuM_Init already called Cdd_Pwm_Init() and Cdd_Xbar_Init(). */
    ConfigureEpwm();

    /* Enable on-board Buffered DAC A as the analog trip stimulus.
     * Hardware wiring: 3.3V -> ADCINB0 (VDAC ref), DACOUTA/ADCINA0 -> AIO173 (CMPIN1P).
     * Start below the CMPSS DAC threshold (midscale = 2048 codes → ~1.65V),
     * then drive above it to trigger the comparator trip and EPWM trip zone action. */
    DAC_setReferenceVoltage(DACA_BASE, DAC_REF_VDAC);
    DAC_setLoadMode(DACA_BASE, DAC_LOAD_SYSCLK);
    DAC_setGainMode(DACA_BASE, DAC_GAIN_ONE);
    DAC_enableOutput(DACA_BASE);
    McalLib_DelayUsec(10U);                                /* power-up settling before the DAC output is valid */
    DAC_setShadowValue(DACA_BASE, CDD_CMPSS_EPWM_DAC_LOW); /* below CMPSS threshold, no trip yet */

    Cdd_Cmpss_Init(NULL_PTR);
    if (E_NOT_OK == Cdd_Cmpss_SetModuleEnable(Cdd_CmpssConf_CddCmpssHwInstance_CddCmpssHwInstance_0, TRUE))
    {
        testPassed = FALSE;
    }

    /* Allow DAC to settle after enabling */
    McalLib_DelayUsec(500U);

    /* ================================================================= */
    /* PHASE 1: Async Trip */
    /* ================================================================= */
    out_cfg.CtripSel    = CDD_CMPSS_TRIP_SEL_ASYNC;
    out_cfg.CtripoutSel = CDD_CMPSS_TRIP_SEL_ASYNC;
    if (E_NOT_OK ==
        Cdd_Cmpss_ConfigOutputs(Cdd_CmpssConf_CddCmpssHwInstance_CddCmpssHwInstance_0, CDD_CMPSS_SIDE_HIGH, &out_cfg))
    {
        testPassed = FALSE;
    }
    AppUtils_Printf("Phase 1: Async Trip (lowest latency)\r\n");
    AppUtils_Printf("  Driving BufDac stimulus above/below VDD/2 to trip and clear\r\n");
    TripDetectionLoop(5); /* 5 trips or 5s timeout */
    AppUtils_Printf("\r\n");

    /* ================================================================= */
    /* PHASE 1B: Blanking Demonstration */
    /* ================================================================= */
    /* Real gate-drive stages see a brief burst of switching noise on CMPIN1P
     * right when the high-side switch turns on (leading-edge ringing from the
     * simulated gate turn-on transient above). EPWMnBLANK-based blanking masks
     * the comparator's filter output for a hardware-defined EPWM window so
     * that transient cannot generate a false trip. CDD_CMPSS_SOURCE_EPWM1
     * selects EPWM1BLANK (EPWM1 is the same instance driving this example -
     * matches the DEACTIVE source used in Phase 4 below). */
    if (E_NOT_OK == Cdd_Cmpss_ConfigBlankingSource(Cdd_CmpssConf_CddCmpssHwInstance_CddCmpssHwInstance_0,
                                                   CDD_CMPSS_SIDE_HIGH, CDD_CMPSS_SOURCE_EPWM1))
    {
        testPassed = FALSE;
    }
    if (E_NOT_OK ==
        Cdd_Cmpss_SetBlankingEnable(Cdd_CmpssConf_CddCmpssHwInstance_CddCmpssHwInstance_0, CDD_CMPSS_SIDE_HIGH, TRUE))
    {
        testPassed = FALSE;
    }

    /* BLANKEN extends the CMPSS LATCHCLR pulse for the duration of the EPWMBLANK window, but
     * LATCHCLR must first be armed to fire every PWM cycle. Enable sync-clear (HSYNCCLREN) so
     * EPWM1's EPWMSYNCPER event triggers LATCHCLR automatically, then BLANKEN extends it. Also
     * enable EPWM1's sync-out pulse on TBCTR=0 so EPWMSYNCPER is actually generated. */
    Cdd_Pwm_ConfigureSyncOutPulseSource(CddPwmConf_CddPwmHwUnitConfig_CddPwmHwUnitConfig_0,
                                        CDD_PWM_SYNC_OUT_PULSE_ON_CNTR_ZERO, TRUE);
    if (E_NOT_OK ==
        Cdd_Cmpss_ConfigSyncClear(Cdd_CmpssConf_CddCmpssHwInstance_CddCmpssHwInstance_0, CDD_CMPSS_SIDE_HIGH, TRUE))
    {
        testPassed = FALSE;
    }

    /* Slow TBCLK to CLKDIV=128 (781.25 kHz, 1 tick = 1.28 us) and extend the blanking window to
     * 1000 ticks (~1.28 ms) so the window remains active well past the 500 us DAC settling time.
     * This guarantees COMPHSTS is sampled while the blanking window is still asserting. */
    Cdd_Pwm_SetClockPrescaler(CddPwmConf_CddPwmHwUnitConfig_CddPwmHwUnitConfig_0, CDD_PWM_CLOCK_DIVIDER_128,
                              CDD_PWM_HSCLOCK_DIVIDER_1);
    Cdd_Pwm_SetTimeBasePeriod(CddPwmConf_CddPwmHwUnitConfig_CddPwmHwUnitConfig_0, CDD_CMPSS_EPWM_BLANK_PERIOD);
    Cdd_Pwm_SetDigitalCompareWindowLength(CddPwmConf_CddPwmHwUnitConfig_CddPwmHwUnitConfig_0,
                                          CDD_CMPSS_EPWM_BLANK_WINDOW);

    AppUtils_Printf("Phase 1B: Blanking enabled (EPWM1BLANK masks comparator during gate turn-on)\r\n");
    Cdd_Pwm_ConfigureTripZoneInterrupt(CddPwmConf_CddPwmHwUnitConfig_CddPwmHwUnitConfig_0, CDD_PWM_TZ_INTERRUPT_OST,
                                       FALSE);
    DAC_setShadowValue(DACA_BASE, CDD_CMPSS_EPWM_DAC_HIGH);
    McalLib_DelayUsec(600U); /* DAC settle; still inside the ~1.28 ms blanking window */
    if (E_NOT_OK == Cdd_Cmpss_GetStatus(Cdd_CmpssConf_CddCmpssHwInstance_CddCmpssHwInstance_0, &status))
    {
        testPassed = FALSE;
    }
    AppUtils_Printf("  HighComp=%u (blanking active)\r\n", (uint32)status.HighCompStatus);
    if (TRUE == status.HighCompStatus)
    {
        AppUtils_Printf("  ERROR: comparator tripped despite an active blanking window\r\n");
        testPassed = FALSE;
    }

    /* Restore fast clock, original window length, and disable sync-clear. */
    Cdd_Pwm_SetClockPrescaler(CddPwmConf_CddPwmHwUnitConfig_CddPwmHwUnitConfig_0, CDD_PWM_CLOCK_DIVIDER_1,
                              CDD_PWM_HSCLOCK_DIVIDER_1);
    Cdd_Pwm_SetTimeBasePeriod(CddPwmConf_CddPwmHwUnitConfig_CddPwmHwUnitConfig_0, CDD_CMPSS_EPWM_PERIOD);
    Cdd_Pwm_SetDigitalCompareWindowLength(CddPwmConf_CddPwmHwUnitConfig_CddPwmHwUnitConfig_0, 490U);
    if (E_NOT_OK ==
        Cdd_Cmpss_ConfigSyncClear(Cdd_CmpssConf_CddCmpssHwInstance_CddCmpssHwInstance_0, CDD_CMPSS_SIDE_HIGH, FALSE))
    {
        testPassed = FALSE;
    }

    if (E_NOT_OK ==
        Cdd_Cmpss_SetBlankingEnable(Cdd_CmpssConf_CddCmpssHwInstance_CddCmpssHwInstance_0, CDD_CMPSS_SIDE_HIGH, FALSE))
    {
        testPassed = FALSE;
    }

    /* Same stimulus, blanking removed: trip still visible (stimulus still above threshold). */
    McalLib_DelayUsec(500U);
    if (E_NOT_OK == Cdd_Cmpss_GetStatus(Cdd_CmpssConf_CddCmpssHwInstance_CddCmpssHwInstance_0, &status))
    {
        testPassed = FALSE;
    }
    AppUtils_Printf("  HighComp=%u (blanking disabled, same stimulus)\r\n", (uint32)status.HighCompStatus);
    if (FALSE == status.HighCompStatus)
    {
        AppUtils_Printf("  ERROR: comparator did not trip once blanking was removed\r\n");
        testPassed = FALSE;
    }
    AppUtils_Printf("Phase 1B: Blanking disabled\r\n\r\n");

    DAC_setShadowValue(DACA_BASE, CDD_CMPSS_EPWM_DAC_LOW); /* known baseline for Phase 2 */
    McalLib_DelayUsec(500U); /* comparator/filter propagation before clearing the flag this phase set while masked */
    Cdd_Pwm_ClearTripZoneFlag(CddPwmConf_CddPwmHwUnitConfig_CddPwmHwUnitConfig_0, CDD_PWM_TZ_FLAG_OST);
    Cdd_Pwm_ConfigureTripZoneInterrupt(CddPwmConf_CddPwmHwUnitConfig_CddPwmHwUnitConfig_0, CDD_PWM_TZ_INTERRUPT_OST,
                                       TRUE);

    /* ================================================================= */
    /* PHASE 2: Filtered Trip */
    /* ================================================================= */
    out_cfg.CtripSel    = CDD_CMPSS_TRIP_SEL_FILTER;
    out_cfg.CtripoutSel = CDD_CMPSS_TRIP_SEL_FILTER;
    if (E_NOT_OK ==
        Cdd_Cmpss_ConfigOutputs(Cdd_CmpssConf_CddCmpssHwInstance_CddCmpssHwInstance_0, CDD_CMPSS_SIDE_HIGH, &out_cfg))
    {
        testPassed = FALSE;
    }
    /* flush sample window */
    if (E_NOT_OK == Cdd_Cmpss_InitFilter(Cdd_CmpssConf_CddCmpssHwInstance_CddCmpssHwInstance_0, CDD_CMPSS_SIDE_HIGH))
    {
        testPassed = FALSE;
    }
    AppUtils_Printf("Phase 2: Filtered Trip (SampWin=16, Thresh=9)\r\n");
    AppUtils_Printf("  Driving BufDac stimulus above/below VDD/2 to trip and clear\r\n");
    TripDetectionLoop(5);
    AppUtils_Printf("\r\n");

    /* ================================================================= */
    /* PHASE 3: Filtered + Hysteresis */
    /* ================================================================= */
    if (E_NOT_OK == Cdd_Cmpss_SetHysteresis(Cdd_CmpssConf_CddCmpssHwInstance_CddCmpssHwInstance_0, CDD_CMPSS_HYS_1X))
    {
        testPassed = FALSE;
    }
    AppUtils_Printf("Phase 3: Filtered + 1X Hysteresis (~12 LSB dead band)\r\n");
    AppUtils_Printf("  Driving BufDac stimulus across the threshold and into the dead band to confirm\r\n");
    AppUtils_Printf("  the comparator holds tripped instead of releasing at 2048\r\n");

    /* This phase holds the stimulus above threshold across several static delays, observed only
     * via Cdd_Cmpss_GetStatus() polling, not the TZ interrupt/notification path -- same hazard
     * Phase 4 below guards against for the same reason: mask OST first, or the ISR's unconditional
     * TZFLG clear immediately re-latches and re-fires while the input is still asserted, stalling
     * the core. */
    Cdd_Pwm_ConfigureTripZoneInterrupt(CddPwmConf_CddPwmHwUnitConfig_CddPwmHwUnitConfig_0, CDD_PWM_TZ_INTERRUPT_OST,
                                       FALSE);

    DAC_setShadowValue(DACA_BASE, CDD_CMPSS_EPWM_DAC_LOW); /* below the dead band, untripped baseline */
    McalLib_DelayUsec(500U);
    if (E_NOT_OK == Cdd_Cmpss_GetStatus(Cdd_CmpssConf_CddCmpssHwInstance_CddCmpssHwInstance_0, &status))
    {
        testPassed = FALSE;
    }
    AppUtils_Printf("  Baseline (below dead band): HighComp=%u\r\n", (uint32)status.HighCompStatus);

    DAC_setShadowValue(DACA_BASE, CDD_CMPSS_EPWM_DAC_HYS_HIGH); /* above 2048, trips regardless of hysteresis */
    McalLib_DelayUsec(500U);
    if (E_NOT_OK == Cdd_Cmpss_GetStatus(Cdd_CmpssConf_CddCmpssHwInstance_CddCmpssHwInstance_0, &status))
    {
        testPassed = FALSE;
    }
    AppUtils_Printf("  Above threshold: HighComp=%u\r\n", (uint32)status.HighCompStatus);
    if (FALSE == status.HighCompStatus)
    {
        AppUtils_Printf("  ERROR: comparator did not trip above the main threshold\r\n");
        testPassed = FALSE;
    }

    DAC_setShadowValue(DACA_BASE, CDD_CMPSS_EPWM_DAC_HYS_LOW); /* below 2048, still inside the dead band */
    McalLib_DelayUsec(500U);
    if (E_NOT_OK == Cdd_Cmpss_GetStatus(Cdd_CmpssConf_CddCmpssHwInstance_CddCmpssHwInstance_0, &status))
    {
        testPassed = FALSE;
    }
    AppUtils_Printf("  Inside dead band: HighComp=%u\r\n", (uint32)status.HighCompStatus);
    if (FALSE == status.HighCompStatus)
    {
        AppUtils_Printf("  ERROR: comparator released inside the dead band -- hysteresis is not active\r\n");
        testPassed = FALSE;
    }

    DAC_setShadowValue(DACA_BASE, CDD_CMPSS_EPWM_DAC_LOW); /* below the 2036 release point */
    McalLib_DelayUsec(500U);
    if (E_NOT_OK == Cdd_Cmpss_GetStatus(Cdd_CmpssConf_CddCmpssHwInstance_CddCmpssHwInstance_0, &status))
    {
        testPassed = FALSE;
    }
    AppUtils_Printf("  Below dead band: HighComp=%u\r\n", (uint32)status.HighCompStatus);
    if (TRUE == status.HighCompStatus)
    {
        AppUtils_Printf("  ERROR: comparator did not release below the hysteresis release point\r\n");
        testPassed = FALSE;
    }
    Cdd_Pwm_ClearTripZoneFlag(CddPwmConf_CddPwmHwUnitConfig_CddPwmHwUnitConfig_0, CDD_PWM_TZ_FLAG_OST);
    Cdd_Pwm_ConfigureTripZoneInterrupt(CddPwmConf_CddPwmHwUnitConfig_CddPwmHwUnitConfig_0, CDD_PWM_TZ_INTERRUPT_OST,
                                       TRUE);
    AppUtils_Printf("\r\n");

    /* ================================================================= */
    /* PHASE 4: Diode Emulation Mode */
    /* ================================================================= */
    if (E_NOT_OK == Cdd_Cmpss_SetHysteresis(Cdd_CmpssConf_CddCmpssHwInstance_CddCmpssHwInstance_0, CDD_CMPSS_HYS_NONE))
    {
        testPassed = FALSE;
    }
    out_cfg.CtripSel    = CDD_CMPSS_TRIP_SEL_ASYNC;
    out_cfg.CtripoutSel = CDD_CMPSS_TRIP_SEL_ASYNC;
    if (E_NOT_OK ==
        Cdd_Cmpss_ConfigOutputs(Cdd_CmpssConf_CddCmpssHwInstance_CddCmpssHwInstance_0, CDD_CMPSS_SIDE_HIGH, &out_cfg))
    {
        testPassed = FALSE;
    }
    if (E_NOT_OK ==
        Cdd_Cmpss_SetDacValueDE(Cdd_CmpssConf_CddCmpssHwInstance_CddCmpssHwInstance_0, CDD_CMPSS_SIDE_HIGH, 3072U))
    {
        testPassed = FALSE;
    }

    if (E_NOT_OK ==
        Cdd_Cmpss_ConfigDEActiveSource(Cdd_CmpssConf_CddCmpssHwInstance_CddCmpssHwInstance_0, CDD_CMPSS_SOURCE_EPWM1))
    {
        testPassed = FALSE;
    }

    /* CMPSS DE mode only loads DACHVALS2 into the active DAC register when the selected
     * EPWMn.DEACTIVE signal is actually asserted - it is not a static one-time swap.
     * DEACTIVE is produced by EPWM's own Diode-Emulation-Logic (DEL) block (DECTL register).
     * Enable the DEL block, select OST mode, and force DEACTIVE asserted so the CMPSS
     * comparator uses the DE-mode threshold for the duration of this phase. */
    Cdd_Pwm_ConfigureDiodeEmulationMode(CddPwmConf_CddPwmHwUnitConfig_CddPwmHwUnitConfig_0, TRUE);
    Cdd_Pwm_SetDiodeEmulationMode(CddPwmConf_CddPwmHwUnitConfig_CddPwmHwUnitConfig_0, CDD_PWM_DIODE_EMULATION_OST);
    Cdd_Pwm_ForceDiodeEmulationActive(CddPwmConf_CddPwmHwUnitConfig_CddPwmHwUnitConfig_0);

    if (E_NOT_OK == Cdd_Cmpss_SetDEModeEnable(Cdd_CmpssConf_CddCmpssHwInstance_CddCmpssHwInstance_0, TRUE))
    {
        testPassed = FALSE;
    }

    AppUtils_Printf("Phase 4: DE Mode\r\n");
    AppUtils_Printf("  Main threshold = 2048 (VDD/2)\r\n");
    AppUtils_Printf("  DE   threshold = 3072 (75%% of VDDA)\r\n");
    AppUtils_Printf("  Driving BufDac stimulus strictly between the two thresholds partway through --\r\n");
    AppUtils_Printf("  HighComp must stay 0 if DE mode is genuinely using the 3072 threshold\r\n\r\n");

    /* This phase sustains the stimulus above threshold for several seconds (observed
     * only via Cdd_Cmpss_GetStatus() polling below, not the TZ interrupt/notification
     * path), so mask the OST interrupt first -- otherwise the ISR's unconditional
     * TZFLG clear would immediately re-latch and re-fire while the input is still
     * asserted, stalling the core the same way a sustained TripDetectionLoop pulse
     * would. */
    Cdd_Pwm_ConfigureTripZoneInterrupt(CddPwmConf_CddPwmHwUnitConfig_CddPwmHwUnitConfig_0, CDD_PWM_TZ_INTERRUPT_OST,
                                       FALSE);

    /* Phases 1-3 leave the CMPSS latch set (TripDetectionLoop masks the OST interrupt for
     * the whole pulse-check-clear sequence, so Cdd_Pwm_TripNotification() -- the only
     * caller of Cdd_Cmpss_ClearLatch() -- never runs). Clear it explicitly so this phase's
     * HighLatch column starts from a clean, observable baseline. */
    if (E_NOT_OK == Cdd_Cmpss_ClearLatch(Cdd_CmpssConf_CddCmpssHwInstance_CddCmpssHwInstance_0, CDD_CMPSS_SIDE_HIGH))
    {
        testPassed = FALSE;
    }

    /* Three-step stimulus sweep:
     *   Step 1 (i=0-2): stimulus below both thresholds -- HighComp must stay 0
     *   Step 2 (i=3-6): stimulus between main (2048) and DE (3072) -- HighComp must stay 0
     *                   (would read 1 if DE swap did not take effect)
     *   Step 3 (i=7-9): stimulus above DE threshold (3500 > 3072) -- HighComp must go 1
     *                   (confirms the comparator CAN trip, just not below the DE threshold) */
    AppUtils_Printf("  Stimulus     HighComp  HighLatch\r\n");
    AppUtils_Printf("  ----------   --------  ---------\r\n");
    for (i = 0; i < 10U; i++)
    {
        if (3U == i)
        {
            DAC_setShadowValue(DACA_BASE, CDD_CMPSS_EPWM_DAC_DE_MID);
        }
        else if (7U == i)
        {
            DAC_setShadowValue(DACA_BASE, CDD_CMPSS_EPWM_DAC_HIGH); /* above DE threshold */
            if (E_NOT_OK ==
                Cdd_Cmpss_ClearLatch(Cdd_CmpssConf_CddCmpssHwInstance_CddCmpssHwInstance_0, CDD_CMPSS_SIDE_HIGH))
            {
                testPassed = FALSE;
            }
        }
        else
        {
            /* no stimulus change this iteration */
        }

        McalLib_DelayUsec(500000U); /* 500 ms settle */

        if (E_NOT_OK == Cdd_Cmpss_GetStatus(Cdd_CmpssConf_CddCmpssHwInstance_CddCmpssHwInstance_0, &status))
        {
            testPassed = FALSE;
        }

        if (i < 3U)
        {
            AppUtils_Printf("  below 2048   %u         %u\r\n", (uint32)status.HighCompStatus,
                            (uint32)status.HighLatchStatus);
            if (TRUE == status.HighCompStatus)
            {
                AppUtils_Printf("  ERROR: unexpected trip below main threshold\r\n");
                testPassed = FALSE;
            }
        }
        else if (i < 7U)
        {
            AppUtils_Printf("  2048..3072   %u         %u\r\n", (uint32)status.HighCompStatus,
                            (uint32)status.HighLatchStatus);
            if (TRUE == status.HighCompStatus)
            {
                AppUtils_Printf("  ERROR: tripped between thresholds -- DE swap to 3072 did not take effect\r\n");
                testPassed = FALSE;
            }
        }
        else
        {
            AppUtils_Printf("  above 3072   %u         %u\r\n", (uint32)status.HighCompStatus,
                            (uint32)status.HighLatchStatus);
            if (FALSE == status.HighCompStatus)
            {
                AppUtils_Printf("  ERROR: no trip above DE threshold -- comparator not responding\r\n");
                testPassed = FALSE;
            }
        }
    }

    DAC_setShadowValue(DACA_BASE, CDD_CMPSS_EPWM_DAC_LOW);
    if (E_NOT_OK == Cdd_Cmpss_SetDEModeEnable(Cdd_CmpssConf_CddCmpssHwInstance_CddCmpssHwInstance_0, FALSE))
    {
        testPassed = FALSE;
    }

    Cdd_Pwm_ConfigureDiodeEmulationMode(CddPwmConf_CddPwmHwUnitConfig_CddPwmHwUnitConfig_0, FALSE);

    /* ================================================================= */
    /* Cleanup */
    /* ================================================================= */
    if (E_NOT_OK == Cdd_Cmpss_SetModuleEnable(Cdd_CmpssConf_CddCmpssHwInstance_CddCmpssHwInstance_0, FALSE))
    {
        testPassed = FALSE;
    }
    Cdd_Cmpss_DeInit();

    AppUtils_Printf("Example complete.\r\n");

    if (testPassed == TRUE)
    {
        AppUtils_Printf("\nCdd_Cmpss_Example_EpwmTripDE Example PASSED\n");
    }
    else
    {
        AppUtils_Printf("\nCdd_Cmpss_Example_EpwmTripDE Example FAILED\n");
    }

    while (TRUE == loop_running)
    {
        /* Spin forever - results observable via debugger */
    }

    return 0;
}

/*********************************************************************************************************************
 *  Local Functions Definition
 *********************************************************************************************************************/
static void ConfigureEpwm(void)
{
    /* Stop time base clock before configuring to avoid partial writes */
    Cdd_Pwm_SetTimeBaseCounter(CddPwmConf_CddPwmHwUnitConfig_CddPwmHwUnitConfig_0, 0U);
    Cdd_Pwm_SetClockPrescaler(CddPwmConf_CddPwmHwUnitConfig_CddPwmHwUnitConfig_0, CDD_PWM_CLOCK_DIVIDER_1,
                              CDD_PWM_HSCLOCK_DIVIDER_1);
    Cdd_Pwm_SetTimeBaseCounterMode(CddPwmConf_CddPwmHwUnitConfig_CddPwmHwUnitConfig_0, CDD_PWM_COUNTER_MODE_UP_DOWN);
    Cdd_Pwm_SetTimeBasePeriod(CddPwmConf_CddPwmHwUnitConfig_CddPwmHwUnitConfig_0, CDD_CMPSS_EPWM_PERIOD);

    Cdd_Pwm_SetCounterCompareValue(CddPwmConf_CddPwmHwUnitConfig_CddPwmHwUnitConfig_0, CDD_PWM_COUNTER_COMPARE_A,
                                   CDD_CMPSS_EPWM_CMPA);
    Cdd_Pwm_SetCounterCompareShadowLoadMode(CddPwmConf_CddPwmHwUnitConfig_CddPwmHwUnitConfig_0,
                                            CDD_PWM_COUNTER_COMPARE_A, CDD_PWM_COMP_LOAD_ON_CNTR_ZERO);
    Cdd_Pwm_SetCounterCompareValue(CddPwmConf_CddPwmHwUnitConfig_CddPwmHwUnitConfig_0, CDD_PWM_COUNTER_COMPARE_B,
                                   CDD_CMPSS_EPWM_CMPB);
    Cdd_Pwm_SetCounterCompareShadowLoadMode(CddPwmConf_CddPwmHwUnitConfig_CddPwmHwUnitConfig_0,
                                            CDD_PWM_COUNTER_COMPARE_B, CDD_PWM_COMP_LOAD_ON_CNTR_ZERO);

    /* Action Qualifier: PWM1A symmetric output (stays running, not affected by trip) */
    Cdd_Pwm_SetActionQualifierAction(CddPwmConf_CddPwmHwUnitConfig_CddPwmHwUnitConfig_0, CDD_PWM_OUTPUT_A,
                                     CDD_PWM_AQ_OUTPUT_HIGH, CDD_PWM_AQ_OUTPUT_ON_TIMEBASE_UP_CMPA);
    Cdd_Pwm_SetActionQualifierAction(CddPwmConf_CddPwmHwUnitConfig_CddPwmHwUnitConfig_0, CDD_PWM_OUTPUT_A,
                                     CDD_PWM_AQ_OUTPUT_LOW, CDD_PWM_AQ_OUTPUT_ON_TIMEBASE_DOWN_CMPA);

    /* Action Qualifier: PWM1B - will be tripped HIGH when CMPSS trip fires */
    Cdd_Pwm_SetActionQualifierAction(CddPwmConf_CddPwmHwUnitConfig_CddPwmHwUnitConfig_0, CDD_PWM_OUTPUT_B,
                                     CDD_PWM_AQ_OUTPUT_HIGH, CDD_PWM_AQ_OUTPUT_ON_TIMEBASE_UP_CMPB);
    Cdd_Pwm_SetActionQualifierAction(CddPwmConf_CddPwmHwUnitConfig_CddPwmHwUnitConfig_0, CDD_PWM_OUTPUT_B,
                                     CDD_PWM_AQ_OUTPUT_LOW, CDD_PWM_AQ_OUTPUT_ON_TIMEBASE_DOWN_CMPB);

    /* Trip Zone: TZB = HIGH on OST; TZA = disabled (PWM1A unaffected by trip) */
    Cdd_Pwm_SetTripZoneAction(CddPwmConf_CddPwmHwUnitConfig_CddPwmHwUnitConfig_0, CDD_PWM_TZ_ACTION_EVENT_TZB,
                              CDD_PWM_TZ_ACTION_HIGH);
    Cdd_Pwm_SetTripZoneAction(CddPwmConf_CddPwmHwUnitConfig_CddPwmHwUnitConfig_0, CDD_PWM_TZ_ACTION_EVENT_TZA,
                              CDD_PWM_TZ_ACTION_DISABLE);

    /* Digital Compare: DCBH high triggers DCBEVT1 → OST trip */
    Cdd_Pwm_SetTripZoneDigitalCompareEventCondition(CddPwmConf_CddPwmHwUnitConfig_CddPwmHwUnitConfig_0,
                                                    CDD_PWM_TZ_DC_OUTPUT_B1, CDD_PWM_TZ_EVENT_DCXH_HIGH);
    Cdd_Pwm_ConfigureDigitalCompareTripCombinationInput(CddPwmConf_CddPwmHwUnitConfig_CddPwmHwUnitConfig_0,
                                                        CDD_PWM_DC_COMBINATIONAL_TRIPIN4, CDD_PWM_DC_TYPE_DCBH, TRUE);
    Cdd_Pwm_ConfigureTripZoneSignals(CddPwmConf_CddPwmHwUnitConfig_CddPwmHwUnitConfig_0, CDD_PWM_TZ_SIGNAL_DCBEVT1,
                                     TRUE);

    /* DC event source: use unfiltered XBAR signal directly (CMPSS filter used instead) */
    Cdd_Pwm_SetDigitalCompareEventSource(CddPwmConf_CddPwmHwUnitConfig_CddPwmHwUnitConfig_0, CDD_PWM_OUTPUT_B,
                                         CDD_PWM_DC_EVENT_1, CDD_PWM_DC_EVENT_SOURCE_ORIG_SIGNAL);

    /* EPWM1BLANK (BLANKWDW): the blanking window that CMPSS Phase 1B gates against. A real
     * leading-edge blanking window is 100 ns-2 us -- far shorter than this DAC-driven stimulus
     * can be resolved to, since the on-board DAC and comparator/filter propagation already need
     * ~500 us to settle (50x this 10 us PWM period). Re-arm at every TBCTR=0 and cover 490 of
     * the 500 TBCLK ticks so the window is active almost continuously, letting the software-timed
     * stimulus hold land inside a genuinely armed hardware window regardless of exact timing. */
    /* The DC filter block (DCFCTL.SRCSEL) must be pointed at DCBEVT1 -- the same signal
     * feeding the OST trip -- so that the blanking window gates the correct path. */
    Cdd_Pwm_SetDigitalCompareFilterInput(CddPwmConf_CddPwmHwUnitConfig_CddPwmHwUnitConfig_0,
                                         CDD_PWM_DC_WINDOW_SOURCE_DCBEVT1);
    Cdd_Pwm_SetDigitalCompareBlankingEvent(CddPwmConf_CddPwmHwUnitConfig_CddPwmHwUnitConfig_0,
                                           CDD_PWM_DC_WINDOW_START_TBCTR_ZERO);
    Cdd_Pwm_SetDigitalCompareWindowOffset(CddPwmConf_CddPwmHwUnitConfig_CddPwmHwUnitConfig_0, 0U);
    Cdd_Pwm_SetDigitalCompareWindowLength(CddPwmConf_CddPwmHwUnitConfig_CddPwmHwUnitConfig_0, 490U);
    Cdd_Pwm_ConfigureDigitalCompareBlankingWindow(CddPwmConf_CddPwmHwUnitConfig_CddPwmHwUnitConfig_0, TRUE);

    /* Clear any pre-existing trip flags before starting */
    Cdd_Pwm_ClearTripZoneFlag(CddPwmConf_CddPwmHwUnitConfig_CddPwmHwUnitConfig_0, CDD_PWM_TZ_FLAG_OST);

    /* Enable the OST trip-zone interrupt and the notification-dispatch flag so
     * Cdd_Pwm_TripNotification() (registered as the TZ callback in the Tresos config)
     * fires on a trip. OST is the correct source here because the trip zone action
     * configured above is TZB=HIGH on OST (fed by DCBEVT1), i.e. this example is a
     * one-shot protection trip, not cycle-by-cycle. */
    Cdd_Pwm_ConfigureTripZoneInterrupt(CddPwmConf_CddPwmHwUnitConfig_CddPwmHwUnitConfig_0, CDD_PWM_TZ_INTERRUPT_OST,
                                       TRUE);
    Cdd_Pwm_ConfigureTripZoneNotification(CddPwmConf_CddPwmHwUnitConfig_CddPwmHwUnitConfig_0, TRUE);
}

static void TripDetectionLoop(uint8 max_trips)
{
    uint8            trips = 0U;
    uint16           tz_flag;
    McalLib_TickType timeoutTicks;
    McalLib_TickType startTime;
    McalLib_TickType elapsedTime;

    timeoutTicks = McalLib_GetTimerTickFromUs(5000000U).tickCounter; /* 5 second timeout */
    McalLib_GetCounterValue(&startTime);

    while (trips < max_trips)
    {
        /* Mask the OST interrupt before pulsing the stimulus. Cdd_Pwm_ProcessTripZoneIsr()
         * clears TZFLG.OST unconditionally on every entry; if the comparator input is still
         * above threshold at that instant, the flag re-latches immediately and the interrupt
         * re-fires before mainline code regains control, stalling the core indefinitely.
         * Masking the interrupt guarantees the pulse-then-release sequence below always
         * completes regardless of how the hardware re-arms the flag. */
        Cdd_Pwm_ConfigureTripZoneInterrupt(CddPwmConf_CddPwmHwUnitConfig_CddPwmHwUnitConfig_0, CDD_PWM_TZ_INTERRUPT_OST,
                                           FALSE);

        DAC_setShadowValue(DACA_BASE, CDD_CMPSS_EPWM_DAC_HIGH);
        McalLib_DelayUsec(500U); /* DAC settle + comparator/filter propagation */
        DAC_setShadowValue(DACA_BASE, CDD_CMPSS_EPWM_DAC_LOW);
        McalLib_DelayUsec(500U); /* comparator deasserts before the flag is serviced */

        /* Check and clear the flag while the interrupt is still masked. Re-enabling the
         * interrupt first would let Cdd_Pwm_ProcessTripZoneIsr() race ahead and clear
         * TZFLG.OST via its own unconditional clear before this poll ever ran, always
         * reading back zero even though a trip genuinely occurred. */
        tz_flag = Cdd_Pwm_GetTripZoneFlagStatus(CddPwmConf_CddPwmHwUnitConfig_CddPwmHwUnitConfig_0);
        if ((tz_flag & (uint16)CDD_PWM_TZ_FLAG_OST) != 0U)
        {
            trips++;
            AppUtils_Printf("  TRIP %u detected\r\n", (uint32)trips);
            Cdd_Pwm_ClearTripZoneFlag(CddPwmConf_CddPwmHwUnitConfig_CddPwmHwUnitConfig_0, CDD_PWM_TZ_FLAG_OST);
            McalLib_GetCounterValue(&startTime);
        }
        else
        {
            McalLib_GetElapsedValue(&startTime, &elapsedTime);
            if (elapsedTime >= timeoutTicks)
            {
                AppUtils_Printf("  Timeout - no trip detected in 5 s\r\n");

                /* The interrupt was masked at the top of this iteration and must be re-armed
                 * before leaving the loop, or every phase after a timeout runs with the OST
                 * trip-zone interrupt permanently disabled. */
                Cdd_Pwm_ConfigureTripZoneInterrupt(CddPwmConf_CddPwmHwUnitConfig_CddPwmHwUnitConfig_0,
                                                   CDD_PWM_TZ_INTERRUPT_OST, TRUE);
                break;
            }
        }

        /* Re-enable the interrupt now that the flag is already clear (or was never set) --
         * safe at this point since nothing is pending to immediately re-trigger it. */
        Cdd_Pwm_ConfigureTripZoneInterrupt(CddPwmConf_CddPwmHwUnitConfig_CddPwmHwUnitConfig_0, CDD_PWM_TZ_INTERRUPT_OST,
                                           TRUE);
        McalLib_DelayUsec(10000U);
    }

    /* Leave the stimulus low so the next phase starts from a known baseline. */
    DAC_setShadowValue(DACA_BASE, CDD_CMPSS_EPWM_DAC_LOW);
}

/*********************************************************************************************************************
 *  End of File: Cdd_Cmpss_Example_EpwmTripDE.c
 *********************************************************************************************************************/

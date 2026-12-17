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
 *   * No reverse engineering, decompilation, or disassembly of this software is
 *     permitted with respect to any software provided in binary form.
 *   * Any redistribution and use are licensed by TI for use only with TI Devices.
 *   * Nothing shall obligate TI to provide you with source code for the software
 *     licensed and provided to you in object code.
 *
 *   If software source code is provided to you, modification and redistribution of the
 *   source code are permitted provided that the following conditions are met:
 *
 *   * Any redistribution and use of the source code, including any resulting derivative
 *     works, are licensed by TI for use only with TI Devices.
 *   * Any redistribution and use of any object code compiled from the source code
 *     and any resulting derivative works, are licensed by TI for use only with TI Devices.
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
 *  File:         Mcal_Cpu1_Driverlib_Cpu3_Example_c29x3.c
 *  Generator:    None
 *
 *  Description:  CPU3 SDK entry point for the Mcal_Cpu1_Driverlib_Cpu3_Example example.
 *
 *  DATA FLOW OVERVIEW (CPU3 side):
 *  ---------------------------------------------------------------------------
 *  CPU3 receives PWM configuration updates from CPU1 over IPC (inter-processor
 *  communication). The 4-byte IPC payload encodes: period[hi,lo] |
 *  dutyCyclePercent[hi,lo] (big-endian uint16 values).
 *
 *  1. Ipc_Hal_UserCallbackFunction_1_1() fires when CPU1 transmits new config.
 *     It decodes period and duty cycle and applies them to all three ePWM
 *     modules (shadow registers latch at the next period boundary).
 *
 *  2. After applying, it re-arms the eCAP interrupt so that the next PWM
 *     cycle is captured with the NEW settings.
 *
 *  3. INT_myECAP0_ISR() captures the PWM waveform timestamps (rising/falling
 *     edges), computes the measured period and duty cycle percent, and packs
 *     them into a 4-byte IPC buffer transmitted back to CPU1 for verification.
 *
 *  This closes the loop: PCAN -> CAN -> CPU1 -> IPC -> CPU3 -> ePWM -> eCAP
 *  -> IPC -> CPU1 (verification).
 *********************************************************************************************************************/

/*********************************************************************************************************************
 * Header Files
 *********************************************************************************************************************/
#include "board.h"
#include "ipc_hal.h"
#include "ipc_hal_cfg.h"

/*********************************************************************************************************************
 * Version Check (if required)
 *********************************************************************************************************************/

/*********************************************************************************************************************
 * Local Preprocessor #define Constants
 *********************************************************************************************************************/

/*********************************************************************************************************************
 * Local Preprocessor #define Macros
 *********************************************************************************************************************/

#define EPWM_TIMER_TBPRD 2000U
#define EPWM_MAX_CMPA    1950U
#define EPWM_MIN_CMPA    50U
#define EPWM_MAX_CMPB    1950U
#define EPWM_MIN_CMPB    50U

#define EPWM_CMP_UP   1U
#define EPWM_CMP_DOWN 0U

/* ECAP capture defines */
#define ECAP_CAPTURE_EVENT_1 1U
#define ECAP_CAPTURE_EVENT_2 2U
#define ECAP_CAPTURE_EVENT_3 3U
#define ECAP_CAPTURE_EVENT_4 4U

/*********************************************************************************************************************
 * Local Type Declarations
 *********************************************************************************************************************/
typedef struct
{
    uint32_t epwmModule;
    uint16_t epwmCompADirection;
    uint16_t epwmCompBDirection;
    uint16_t epwmTimerIntCount;
    uint16_t epwmMaxCompA;
    uint16_t epwmMinCompA;
    uint16_t epwmMaxCompB;
    uint16_t epwmMinCompB;
} epwmInformation;

typedef struct
{
    uint32_t epwmDutyCycle;
    uint16_t epwmTimerCount;
} epwmTimeConfig;

/*********************************************************************************************************************
 * Exported Object Definitions
 *********************************************************************************************************************/

/*********************************************************************************************************************
 * Local Object Definitions
 *********************************************************************************************************************/
epwmInformation epwm1Info;
epwmInformation epwm2Info;
epwmInformation epwm3Info;

epwmTimeConfig epwmGlobal;

/* ECAP capture variables */
volatile uint32_t ecap1Cap1Count        = 0U; /* Rising edge 1 */
volatile uint32_t ecap1Cap2Count        = 0U; /* Falling edge 1 */
volatile uint32_t ecap1Cap3Count        = 0U; /* Rising edge 2 */
volatile uint32_t ecap1Cap4Count        = 0U; /* Falling edge 2 */
volatile uint32_t ecap1Period           = 0U; /* Period measurement (ECAP timer counts) */
volatile uint32_t ecap1DutyCycle        = 0U; /* Duty cycle measurement (high time, ECAP timer counts) */
volatile uint32_t ecap1DutyCyclePercent = 0U;

/*********************************************************************************************************************
 * Local Function Prototypes
 *********************************************************************************************************************/
void initEPWM1(void);
void initEPWM2(void);
void initEPWM3(void);

void updateTimerPeriod(epwmTimeConfig *epwmTimeInfo);
void updateDutyCycle(epwmTimeConfig *epwmTimeInfo);
void updatePwm(epwmTimeConfig *epwmTimeInfo);

void appInit(void);

/*********************************************************************************************************************
 *  Local Inline Function Definitions and Function-Like Macros
 *********************************************************************************************************************/

/*********************************************************************************************************************
 * External Functions Definition
 *********************************************************************************************************************/

int main(void)
{
    /* Initialize device clock, peripheral clocks and interrupts */
    Device_init();

    /* Initialize SysConfig Settings */
    Board_init();

    appInit();

    /* Enable PIPE Global Interrupt (for INTs and RTINTs) and INT enable in CPU. */
    ENINT;
    Interrupt_enableGlobal();

    IPC_HAL_sync(Ipc_Cpu1);

    /* IDLE loop */
    for (;;)
    {
    }
}

/*********************************************************************************************************************
 * Local Functions Definition
 *********************************************************************************************************************/

/* initEPWM1 - Configure ePWM1 */
void initEPWM1()
{
    epwm1Info.epwmCompADirection = EPWM_CMP_UP;
    epwm1Info.epwmCompBDirection = EPWM_CMP_DOWN;
    epwm1Info.epwmTimerIntCount  = 0U;
    epwm1Info.epwmModule         = myEPWM1_BASE;
    epwm1Info.epwmMaxCompA       = EPWM_MAX_CMPA;
    epwm1Info.epwmMinCompA       = EPWM_MIN_CMPA;
    epwm1Info.epwmMaxCompB       = EPWM_MAX_CMPB;
    epwm1Info.epwmMinCompB       = EPWM_MIN_CMPB;
}

/* initEPWM2 - Configure ePWM2 */
void initEPWM2()
{
    epwm2Info.epwmCompADirection = EPWM_CMP_UP;
    epwm2Info.epwmCompBDirection = EPWM_CMP_DOWN;
    epwm2Info.epwmTimerIntCount  = 0U;
    epwm2Info.epwmModule         = myEPWM2_BASE;
    epwm2Info.epwmMaxCompA       = EPWM_MAX_CMPA;
    epwm2Info.epwmMinCompA       = EPWM_MIN_CMPA;
    epwm2Info.epwmMaxCompB       = EPWM_MAX_CMPB;
    epwm2Info.epwmMinCompB       = EPWM_MIN_CMPB;
}

/* initEPWM3 - Configure ePWM3 */
void initEPWM3()
{
    epwm3Info.epwmCompADirection = EPWM_CMP_UP;
    epwm3Info.epwmCompBDirection = EPWM_CMP_DOWN;
    epwm3Info.epwmTimerIntCount  = 0U;
    epwm3Info.epwmModule         = myEPWM3_BASE;
    epwm3Info.epwmMaxCompA       = EPWM_MAX_CMPA;
    epwm3Info.epwmMinCompA       = EPWM_MIN_CMPA;
    epwm3Info.epwmMaxCompB       = EPWM_MAX_CMPB;
    epwm3Info.epwmMinCompB       = EPWM_MIN_CMPB;
}

/* Update PWM config values */
void updatePwm(epwmTimeConfig *epwmGlobal)
{
    updateTimerPeriod(epwmGlobal);
    updateDutyCycle(epwmGlobal);
}

/* Update PWM time period values */
void updateTimerPeriod(epwmTimeConfig *epwmGlobal)
{
    EPWM_setTimeBasePeriod(myEPWM1_BASE, epwmGlobal->epwmTimerCount);
    EPWM_setTimeBasePeriod(myEPWM2_BASE, epwmGlobal->epwmTimerCount);
    EPWM_setTimeBasePeriod(myEPWM3_BASE, epwmGlobal->epwmTimerCount);
}

/* Update PWM duty cycle values */
void updateDutyCycle(epwmTimeConfig *epwmGlobal)
{
    EPWM_setCounterCompareValue(myEPWM1_BASE, EPWM_COUNTER_COMPARE_A,
                                epwmGlobal->epwmTimerCount * epwmGlobal->epwmDutyCycle / 100);
    EPWM_setCounterCompareValue(myEPWM1_BASE, EPWM_COUNTER_COMPARE_B,
                                epwmGlobal->epwmTimerCount * epwmGlobal->epwmDutyCycle / 100);
    EPWM_setCounterCompareValue(myEPWM2_BASE, EPWM_COUNTER_COMPARE_A,
                                epwmGlobal->epwmTimerCount * epwmGlobal->epwmDutyCycle / 100);
    EPWM_setCounterCompareValue(myEPWM2_BASE, EPWM_COUNTER_COMPARE_B,
                                epwmGlobal->epwmTimerCount * epwmGlobal->epwmDutyCycle / 100);
    EPWM_setCounterCompareValue(myEPWM3_BASE, EPWM_COUNTER_COMPARE_A,
                                epwmGlobal->epwmTimerCount * epwmGlobal->epwmDutyCycle / 100);
    EPWM_setCounterCompareValue(myEPWM3_BASE, EPWM_COUNTER_COMPARE_B,
                                epwmGlobal->epwmTimerCount * epwmGlobal->epwmDutyCycle / 100);
}

/* Initialize and update app specific configs */
void appInit()
{
    /* Assign the interrupt service routines to ePWM interrupts */
    Interrupt_register(INT_EPWM1, &epwm1ISR);
    Interrupt_register(INT_EPWM2, &epwm2ISR);
    Interrupt_register(INT_EPWM3, &epwm3ISR);
    Interrupt_register(INT_ECAP1, &INT_myECAP0_ISR);

    /* Disable sync(Freeze clock to PWM as well) */
    SysCtl_disablePeripheral(SYSCTL_PERIPH_CLK_TBCLKSYNC);

    initEPWM1();
    initEPWM2();
    initEPWM3();

    epwmGlobal.epwmDutyCycle  = 50;
    epwmGlobal.epwmTimerCount = 2000;

    /* Enable sync and clock to PWM */
    SysCtl_enablePeripheral(SYSCTL_PERIPH_CLK_TBCLKSYNC);
}

/*********************************************************************************************************************
 * Local ISR Functions Definition
 *********************************************************************************************************************/

/* epwm1ISR - ePWM 1 ISR */
void epwm1ISR(void)
{
    /* Clear INT flag for this timer */
    EPWM_clearEventTriggerInterruptFlag(myEPWM1_BASE);
}

/* epwm2ISR - ePWM 2 ISR */
void epwm2ISR(void)
{
    /* Clear INT flag for this timer */
    EPWM_clearEventTriggerInterruptFlag(myEPWM2_BASE);
}

/* epwm3ISR - ePWM 3 ISR */
void epwm3ISR(void)
{
    /* Clear INT flag for this timer */
    EPWM_clearEventTriggerInterruptFlag(myEPWM3_BASE);
}

/* Ipc ISR - Receive time period and duty cycle from CPU 1 */
void Ipc_Hal_UserCallbackFunction_1_1(const IPC_InfoType ipcData)
{
    uint16_t period;
    uint16_t dutyCycle;

    /* Validate data length - need 4 bytes (period high, period low, duty high, duty low).
     * The IPC payload format (big-endian):
     *   DataPtr[0] = period high byte
     *   DataPtr[1] = period low byte
     *   DataPtr[2] = dutyCyclePercent high byte
     *   DataPtr[3] = dutyCyclePercent low byte
     *
     * These values originated from a PCAN CAN frame received by CPU1 and
     * relayed over IPC from CPU1 to CPU3. */
    if (ipcData.Length < 4U)
    {
        return;
    }

    /* Decode big-endian 16-bit values from IPC payload. */
    period    = ((uint16_t)ipcData.DataPtr[0] << 8) | (uint16_t)ipcData.DataPtr[1];
    dutyCycle = ((uint16_t)ipcData.DataPtr[2] << 8) | (uint16_t)ipcData.DataPtr[3];

    /* Clamp duty cycle to 0-100% range and update the global PWM configuration.
     * This shared struct is consumed by updatePwm() which programs all three
     * ePWM modules. */
    epwmGlobal.epwmTimerCount = period;
    epwmGlobal.epwmDutyCycle  = (dutyCycle > 100U) ? 100U : dutyCycle;

    /* Apply new PWM settings to all three ePWM modules.
     * Shadow registers (CMPA/CMPB) load at the next period boundary (TBCTR=0),
     * so the outputs won't change mid-cycle. */
    updatePwm(&epwmGlobal);

    /* Enable ECAP interrupt to capture the PWM cycle with NEW settings.
     * Note: Shadow registers (CMPA/CMPB) load at the next period boundary (TBCTR=0).
     * The first capture after this callback will measure the OLD cycle if we enable
     * ECAP immediately. We rely on the 1ms delay in the ECAP ISR to let one full
     * PWM period complete before capturing.
     *
     * The eCAP ISR will then measure the resulting waveform and transmit the
     * measured values back to CPU1 over IPC for end-to-end verification. */
    ECAP_enableInterrupt(myECAP0_BASE, ECAP_ISR_SOURCE_CAPTURE_EVENT_4);
}

/* ECAP ISR - Captures PWM waveform measurements and echoes them back to CPU1.
 *
 * This ISR closes the verification loop:
 *   CPU1 (requested config) -> CPU3 (applied to ePWM) -> eCAP (measured) ->
 *   IPC transmit -> CPU1 (verification callback compares against original).
 *
 * The measured period and duty cycle percent are packed into a 4-byte IPC
 * payload (big-endian uint16 values) and transmitted back to CPU1, where
 * CddIpcRxChannelConfig_2_Rxindication() compares them with the values that
 * were originally sent over CAN. */
void INT_myECAP0_ISR(void)
{
    uint8_t txData[4];

    /* Delay ~1ms so that one full PWM period completes after the shadow
     * registers latched. This ensures eCAP captures the NEW cycle, not the
     * one that was in flight when the config was applied. */
    DEVICE_DELAY_US(1000U);

    /* Capture the four eCAP event timestamps:
     *   CAP1 = rising edge 1, CAP2 = falling edge 1, CAP3 = rising edge 2,
     *   CAP4 = falling edge 2.
     * Period = time between two consecutive rising edges (approximated here
     *   as CAP2 since the counter resets on event 4).
     * Duty cycle (high time) = CAP2 - CAP1 (falling edge minus rising edge). */
    ecap1Cap1Count = ECAP_getEventTimeStamp(myECAP0_BASE, ECAP_EVENT_1);
    ecap1Cap2Count = ECAP_getEventTimeStamp(myECAP0_BASE, ECAP_EVENT_2);
    ecap1Cap3Count = ECAP_getEventTimeStamp(myECAP0_BASE, ECAP_EVENT_3);
    ecap1Cap4Count = ECAP_getEventTimeStamp(myECAP0_BASE, ECAP_EVENT_4);

    /* Calculate period and duty cycle from ECAP timestamps.
     * The duty cycle percent is computed in floating point for arithmetic
     * precision, then explicitly cast to uint32_t because the result must be
     * packed into individual bytes for transmission over CAN/IPC. Bitwise
     * shifts are not valid on float types, so the brackets and cast ensure
     * the output is always a consistent integer value before byte packing. */
    ecap1Period           = ecap1Cap2Count;
    ecap1DutyCycle        = ecap1Cap2Count - ecap1Cap1Count;
    ecap1DutyCyclePercent = (uint32_t)(((float)ecap1DutyCycle / (float)ecap1Period) * 100.0f);

    /* Clamp the measured duty cycle to the valid range [0, 100] before inverting.
     * Measurement jitter can push the computed value slightly above 100. */
    if (ecap1DutyCyclePercent > 100U)
    {
        ecap1DutyCyclePercent = 100U;
    }

    ecap1DutyCyclePercent = 100U - ecap1DutyCyclePercent;

    /* Pack the measured values into big-endian bytes for IPC transmission:
     *   txData[0] = period high byte
     *   txData[1] = period low byte
     *   txData[2] = dutyCyclePercent high byte
     *   txData[3] = dutyCyclePercent low byte
     *
     * The period is divided by 4 because the eCAP timer runs at SYSCLK/4. */
    txData[0] = (uint8_t)(((ecap1Period + 2U) / 4U) >> 8U) & 0xFFU;
    txData[1] = (uint8_t)((ecap1Period + 2U) / 4U) & 0xFFU;
    txData[2] = (uint8_t)(ecap1DutyCyclePercent >> 8U) & 0xFFU;
    txData[3] = (uint8_t)(ecap1DutyCyclePercent & 0xFFU);

    /* Clear eCAP interrupt flags and re-arm the capture module so it is ready
     * for the next PWM configuration update from CPU1. */
    ECAP_clearInterrupt(myECAP0_BASE, ECAP_ISR_SOURCE_CAPTURE_EVENT_4);
    ECAP_clearGlobalInterrupt(myECAP0_BASE);
    ECAP_reArm(myECAP0_BASE);
    ECAP_disableInterrupt(myECAP0_BASE, ECAP_ISR_SOURCE_CAPTURE_EVENT_4);

    /* Transmit the measured (period, dutyCyclePercent) back to CPU1 over IPC.
     * CPU1's Rx indication callback will compare these echoed values against
     * the original CAN config to verify end-to-end correctness. */
    IPC_InfoType newIpcData = {txData, 4};
    IPC_HAL_transmit(IPC_HAL_TX_CH1, &newIpcData);
}

/*********************************************************************************************************************
 *  End of File: Mcal_Cpu1_Driverlib_Cpu3_Example_c29x3.c
 *********************************************************************************************************************/

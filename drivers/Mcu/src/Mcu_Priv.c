/*********************************************************************************************************************
 *  COPYRIGHT
 *  ------------------------------------------------------------------------------------------------------------------
 *  \verbatim
 *
 *   TEXAS INSTRUMENTS TEXT FILE LICENSE
 *
 *   Copyright (c) 2025 Texas Instruments Incorporated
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
 *  File:       Mcu_priv.c
 *  Generator:  None
 *
 *  Description:  This file contains controller dependent local functions and private functions
 *                to be used in Mcu.c
 *********************************************************************************************************************/

/*********************************************************************************************************************
 * Header Files
 *********************************************************************************************************************/
#include "Mcu_Priv.h"

/*********************************************************************************************************************
 * Version Check (if required)
 *********************************************************************************************************************/

/*********************************************************************************************************************
 * Local Preprocessor #define Constants
 *********************************************************************************************************************/

/*********************************************************************************************************************
 * Local Preprocessor #define Macros
 *********************************************************************************************************************/

/* Macro used to add wait cycles to allow load capacitors to charge */
#define MCU_XTAL_CHARGE_DELAY __asm(" NOP #5");

/* SIMRESET Key */
#define SYSCTL_SIMRESET_KEY ((uint16)0xA5A5U)

/* Delay for 1 ms while the XTAL powers up */
#define MCU_XTAL_WAIT_CNT_1MS (2500U)

/* Shift constants for RAM section fill pattern */
#define MCU_RAM_FILL_SHIFT_8U  (8U)
#define MCU_RAM_FILL_SHIFT_16U (16U)
#define MCU_RAM_FILL_SHIFT_24U (24U)
#define MCU_RAM_FILL_SHIFT_32U (32U)
#define MCU_RAM_FILL_SHIFT_40U (40U)
#define MCU_RAM_FILL_SHIFT_48U (48U)
#define MCU_RAM_FILL_SHIFT_56U (56U)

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

/** \brief Configures the MCan clock source & divider values.
 *
 * \param[in] MCanClkCfg Pointer to MCan Clock config parameters.
 * \pre None
 * \post None
 * \return None
 * \retval None
 *
 *********************************************************************************************************************/
static FUNC(void, MCU_CODE) Mcu_SetMCanClock(const Mcu_MCanClkConfigType* MCanClkCfg);

/** \brief Configures the Lin clock divider value.
 *
 * \param[in] LinClkCfg Pointer to Lin Clock config parameters.
 * \pre None
 * \post None
 * \return None
 * \retval None
 *
 *********************************************************************************************************************/
static FUNC(void, MCU_CODE) Mcu_SetLinClock(const Mcu_LinClkConfigType* LinClkCfg);

/** \brief Configures the Cpu timer2 clock source & divider values.
 *
 * \param[in] CpuTimerClkCfg Pointer to Cpu Timer Clock config parameters.
 * \pre None
 * \post None
 * \return None
 * \retval None
 *
 *********************************************************************************************************************/
static FUNC(void, MCU_CODE) Mcu_SetCpuTimerClock(const Mcu_CpuTimerClkConfigType* CpuTimerClkCfg);

/** \brief Configures the XCLKOUT source & divider values.
 *
 * \param[in] ExternalClkOutCfg Pointer to XCLKOUT config parameters.
 * \pre None
 * \post None
 * \return None
 * \retval None
 *
 *********************************************************************************************************************/
static FUNC(void, MCU_CODE) Mcu_SetExternalClockOutput(const Mcu_ExternalClkOutConfigType* ExternalClkOutCfg);

/** \brief Configures the Ethercat clock divider values.
 *
 * \param[in] EthercatClkCfg Pointer to Ethercat config parameters.
 * \pre None
 * \post None
 * \return None
 * \retval None
 *
 *********************************************************************************************************************/
static FUNC(void, MCU_CODE) Mcu_SetEthercatClock(const Mcu_EthercatClkConfigType* EthercatClkCfg);

/** \brief Configures the HSM clock divider values.
 *
 * \param[in] HsmClkDiv HSM clock divider.
 * \pre None
 * \post None
 * \return None
 * \retval None
 *
 *********************************************************************************************************************/
static FUNC(void, MCU_CODE) Mcu_SetHsmClock(Mcu_HsmClockDiv HsmClkDiv);

/** \brief Configures the EPWM clock divider values.
 *
 * \param[in] EpwmClkDiv EPWM clock divider.
 * \pre None
 * \post None
 * \return None
 * \retval None
 *
 *********************************************************************************************************************/
static FUNC(void, MCU_CODE) Mcu_SetEpwmClock(Mcu_EPWMClkDivider EpwmClkDiv);

/** \brief Configures the EMIF clock divider values.
 *
 * \param[in] EmifClkDiv EMIF clock divider.
 * \pre None
 * \post None
 * \return None
 * \retval None
 *
 *********************************************************************************************************************/
static FUNC(void, MCU_CODE) Mcu_SetEmifClock(Mcu_EMIFClkDivider EmifClkDiv);

/** \brief Enables a peripheral clock gating
 *
 * Peripherals are enabled with this function.  At power-up, all peripherals
 * are disabled; they must be enabled in order to operate or respond to
 * register reads/writes.
 *
 * Note that there should be atleast 5 cycles delay between enabling the
 * peripheral clock and accessing the peripheral registers. The delay should be
 * added by the user if the peripheral is accessed immediately after this
 * function call.
 *
 * Use asm(" RPT #5 || NOP"); to add 5 cycle delay post this function call.
 *
 * \param[in] PeripheralClkConfigPtr points to config of which peripherals to enable.
 * \pre None
 * \post None
 * \return None
 * \retval None
 *
 *********************************************************************************************************************/
static FUNC(void, MCU_CODE) Mcu_DeviceEnablePeripherals(Mcu_PeripheralClkRegConfigPtrType PeripheralClkConfigPtr);

/** \brief Resets a peripheral
 *
 * This function uses the SOFTPRESx registers to reset a specified peripheral
 *
 * \param[in] PeripheralResetConfigPtr points to config of which peripherals to reset.
 * \pre None
 * \post None
 * \return None
 * \retval None
 *
 *********************************************************************************************************************/
static FUNC(void, MCU_CODE) Mcu_DeviceResetPeripherals(Mcu_PeripheralResetRegConfigPtrType PeripheralResetConfigPtr);

/** \brief Resets all peripherals
 *
 * This function uses the SOFTPRESx registers to reset all peripherals
 *
 * \pre None
 * \post None
 * \return None
 * \retval None
 *
 *********************************************************************************************************************/
static FUNC(void, MCU_CODE) Mcu_DeviceResetAllPeripherals(void);

/** \brief Selects the oscillator to be used for the clocking of the device.
 *
 * This function configures the oscillator to be used in the clocking of the
 * device. The OscSource parameter may take a value of
 * MCU_CLKSRC_OSC2, MCU_CLKSRC_OSC1, MCU_CLKSRC_XTAL, MCU_CLKSRC_XTAL_SE.
 *
 * \param[in] OscSource is the oscillator source to be configured.
 * \pre None
 * \post None
 * \return None
 * \retval None
 *
 *********************************************************************************************************************/
static FUNC(void, MCU_CODE) Mcu_SelectOscSource(Mcu_ClkSourceIdType OscSource);

/** \brief Configures the external oscillator for the clocking of the device.
 *
 * This function configures the external oscillator (XTAL) to be used for the
 * clocking of the device in crystal mode. It follows the procedure to turn on
 * the oscillator, wait for it to power up, and select it as the source of the
 * system clock.
 *
 * Please note that this function blocks while it waits for the XTAL to power
 * up. If the XTAL does not manage to power up properly, the function will
 * loop for a long time. It is recommended that modify this function to
 * add an appropriate timeout and error-handling procedure.
 *
 * \pre None
 * \post None
 * \return None
 * \retval None
 *
 *********************************************************************************************************************/
static FUNC(void, MCU_CODE) Mcu_SelectXTAL(void);

/** \brief Configures the external oscillator for the clocking of the device in single-ended mode.
 *
 * This function configures the external oscillator (XTAL) to be used for the
 * clocking of the device in single-ended mode. It follows the procedure to
 * turn on the oscillator, wait for it to power up, and select it as the
 * source of the system clock.
 *
 * Please note that this function blocks while it waits for the XTAL to power
 * up. If the XTAL does not manage to power up properly, the function will
 * loop for a long time. It is recommended that modify this function to
 * add an appropriate timeout and error-handling procedure.
 *
 * \pre None
 * \post None
 * \return None
 * \retval None
 *
 *********************************************************************************************************************/
static FUNC(void, MCU_CODE) Mcu_SelectXTALSingleEnded(void);

/** \brief Wait for the X1 clock to saturate
 *
 * \pre None
 * \post None
 * \return None
 * \retval None
 *
 *********************************************************************************************************************/
static FUNC(void, MCU_CODE) Mcu_PollX1Counter(void);

#if (STD_ON == MCU_CFG_DEV_ERROR_DETECT)
/** \brief Checks the Xtal frequency range
 *
 * \param[in] ClockConfigPtr Points to clock configuration settings
 * \pre None
 * \post None
 * \return boolean type
 * \retval TRUE if a failure is detected
 *         FALSE if a failure isn't detected
 *
 *********************************************************************************************************************/
static FUNC(boolean, MCU_CODE) Mcu_XtalFreqRangeCheck(Mcu_ClockConfigPtrType ClockConfigPtr);

/** \brief Checks the Pll settings ranges
 *
 * \param[in] ClockConfigPtr Points to clock configuration settings
 * \pre None
 * \post None
 * \return boolean type
 * \retval TRUE if a failure is detected
 *         FALSE if a failure isn't detected
 *
 *********************************************************************************************************************/
static FUNC(boolean, MCU_CODE) Mcu_PllSettingsRangeCheck(Mcu_ClockConfigPtrType ClockConfigPtr);

/** \brief Checks the Derived clock frequency ranges
 *
 * \param[in] CalClockPtr Points to calculated output clock values
 * \pre None
 * \post None
 * \return boolean type
 * \retval TRUE if a failure is detected
 *         FALSE if a failure isn't detected
 *
 *********************************************************************************************************************/
static FUNC(boolean, MCU_CODE) Mcu_DerivedClockFreqRangeCheck(const Mcu_CalClkValueType* CalClockPtr);
#endif /*MCU_CFG_DEV_ERROR_DETECT*/

/** \brief Converts the controller specific reset reason to AUTOSAR format.
 *
 * \param[in] RawResetType Reset Reason
 * \pre None
 * \post None
 * \return Mcu_ResetType
 * \retval Returns Reset reason defined.
 *
 *********************************************************************************************************************/
static FUNC(Mcu_ResetType, MCU_CODE) Mcu_ConvertFirstGroup(Mcu_RawResetType RawResetType);

/** \brief Converts the controller specific reset reason to AUTOSAR format.
 *
 * \param[in] RawResetType Reset Reason
 * \pre None
 * \post None
 * \return Mcu_ResetType
 * \retval Returns Reset reason defined.
 *
 *********************************************************************************************************************/
static FUNC(Mcu_ResetType, MCU_CODE) Mcu_ConvertSecondGroup(Mcu_RawResetType RawResetType);

/** \brief Configures ANAREFCTL — analog reference source and voltage selection.
 *
 * \param[in] AnalogRefABMode    ADC-A/B reference source  (FALSE=internal, TRUE=external)
 * \param[in] AnalogRefCDEMode   ADC-C/D/E reference source (FALSE=internal, TRUE=external)
 * \param[in] AnalogRefABVoltage ADC-A/B internal ref voltage (FALSE=3.3V range, TRUE=2.5V range)
 * \param[in] AnalogRefCDEVoltage ADC-C/D/E internal ref voltage (FALSE=3.3V range, TRUE=2.5V range)
 * \pre None
 * \post None
 * \return None
 * \retval None
 *
 *********************************************************************************************************************/
static FUNC(void, MCU_CODE) Mcu_ConfigureAnaRefCtl(boolean AnalogRefABMode, boolean AnalogRefCDEMode,
                                                   boolean AnalogRefABVoltage, boolean AnalogRefCDEVoltage);

/** \brief Configures VREGCTL — VMON mask enable and VREG power-down.
 *
 * \param[in] VMONMaskEnable VMON mask enable (TRUE=enabled)
 * \param[in] VREGPowerDown  VREG power-down (TRUE=powered down)
 * \pre None
 * \post None
 * \return None
 * \retval None
 *
 *********************************************************************************************************************/
static FUNC(void, MCU_CODE) Mcu_ConfigureVRegCtl(boolean VMONMaskEnable, boolean VREGPowerDown);

/** \brief Configures VMONCTL — Brown-Out Reset Level disable.
 *
 * \param[in] BORLDisable FALSE=BORL enabled (reset default), TRUE=BORL disabled
 * \pre None
 * \post None
 * \return None
 * \retval None
 *
 *********************************************************************************************************************/
static FUNC(void, MCU_CODE) Mcu_ConfigureVMonCtl(boolean BORLDisable);

/** \brief Configures TSNSCTL — temperature sensor enable/disable.
 *
 * \param[in] TemperatureSensorEnable TRUE=temperature sensor enabled
 * \pre None
 * \post None
 * \return None
 * \retval None
 *
 *********************************************************************************************************************/
static FUNC(void, MCU_CODE) Mcu_ConfigureTsnsCtl(boolean TemperatureSensorEnable);

/*********************************************************************************************************************
 *  Exported Inline Function Definitions and Function-Like Macros
 *********************************************************************************************************************/

/*********************************************************************************************************************
 *  Local Inline Function Definitions and Function-Like Macros
 *********************************************************************************************************************/

/** \brief Get the missing clock detection Failure Status
 *
 * A failure means the oscillator clock is missing
 *
 * \pre None
 * \post None
 * \return boolean type
 * \retval TRUE if a failure is detected
 * \retval FALSE if a failure isn't detected
 *
 *********************************************************************************************************************/
LOCAL_INLINE FUNC(boolean, MCU_CODE) Mcu_IsMCDClockFailureDetected(void);

/** \brief Reset the missing clock detection logic after clock failure
 *
 * \pre None
 * \post None
 * \return None
 * \retval None
 *
 *********************************************************************************************************************/
LOCAL_INLINE FUNC(void, MCU_CODE) Mcu_ResetMCD(void);

/** \brief Sets up PLLSYSCLK divider
 *
 * This function sets up the PLLSYSCLK divider. There is only one
 * divider that scales PLLSYSCLK to generate the system clock.
 *
 * The divider parameter can have one value from the set below:
 *     0x0 = /1
 *     0x1 = /2
 *     0x2 = /4 (default on reset)
 *     0x3 = /6
 *     0x4 = /8
 *    ......
 *     0x3F =/126
 *
 * \param[in] divider is the value that configures the divider.
 * \pre None
 * \post None
 * \return None
 * \retval None
 *
 *********************************************************************************************************************/
LOCAL_INLINE FUNC(void, MCU_CODE) Mcu_SetPLLSysClk(uint16 divider);

/** \brief Enters IDLE mode.
 *
 * This function puts the device into IDLE mode.
 * The CPU clock is gated while all peripheral clocks are left running.
 * Any enabled interrupt will wake the CPU up from IDLE mode.
 *
 * \pre None
 * \post None
 * \return None
 * \retval None
 *
 *********************************************************************************************************************/
LOCAL_INLINE FUNC(void, MCU_CODE) Mcu_EnterIdleMode(void);

/** \brief Enters STANDBY mode.
 *
 * This function puts the device into STANDBY mode. This will gate both the
 * CPU clock and any peripheral clocks derived from SYSCLK. The watchdog is
 * left active, and an NMI or an optional watchdog interrupt will wake the
 * CPU subsystem from STANDBY mode.
 *
 * GPIOs may be configured to wake the CPU subsystem.
 *
 * The CPU will receive an interrupt (WAKEINT) on wakeup.
 *
 * \pre None
 * \post None
 * \return None
 * \retval None
 *
 *********************************************************************************************************************/
LOCAL_INLINE FUNC(void, MCU_CODE) Mcu_EnterStandbyMode(void);

/** \brief Sets the number of cycles to qualify an input on waking from STANDBY mode.
 *
 * This function sets the number of OSCCLK clock cycles used to qualify the
 * selected inputs when waking from STANDBY mode. The cycles parameter
 * should be between 2 and 65 cycles inclusive.
 *
 * \param[in] cycles is the number of OSCCLK cycles.
 * \pre None
 * \post None
 * \return None
 * \retval None
 *
 *********************************************************************************************************************/
LOCAL_INLINE FUNC(void, MCU_CODE) Mcu_SetStandbyQualificationPeriod(uint16 cycles);

/** \brief Enable the device to wake from STANDBY mode upon a watchdog interrupt.
 *
 * In order to use this option, Need to configure the watchdog to generate an interrupt.
 *
 * \pre None
 * \post None
 * \return None
 * \retval None
 *
 *********************************************************************************************************************/
LOCAL_INLINE FUNC(void, MCU_CODE) Mcu_EnableWatchdogStandbyWakeup(void);

/** \brief Disable the device from waking from STANDBY mode upon a watchdog interrupt.
 *
 * \pre None
 * \post None
 * \return None
 * \retval None
 *
 *********************************************************************************************************************/
LOCAL_INLINE FUNC(void, MCU_CODE) Mcu_DisableWatchdogStandbyWakeup(void);

/** \brief Poll the Registers for Sync Busy
 *
 * \param[in] mask the register value that needs to be polled
 * \pre None
 * \post None
 * \return None
 * \retval None
 *
 *********************************************************************************************************************/
LOCAL_INLINE FUNC(void, MCU_CODE) Mcu_PollSyncBusy(uint32 mask);

#define MCU_START_SEC_CODE
#include "Mcu_MemMap.h"

/*********************************************************************************************************************
 *  External Functions Definition
 *********************************************************************************************************************/

FUNC(void, MCU_CODE)
Mcu_Priv_ConfigurePeripherals(P2CONST(Mcu_PeripheralConfigType, AUTOMATIC, MCU_APPL_CONST) PeripheralConfig)
{
    VAR(uint32, AUTOMATIC) periph_idx                                                 = 0U;
    P2CONST(Mcu_PeripheralRegEntryType, AUTOMATIC, MCU_APPL_CONST) config_entries_ptr = NULL_PTR;

    if (PeripheralConfig->PeripheralConfigCount > 0U)
    {
        config_entries_ptr = PeripheralConfig->PeripheralConfigEntries;

        for (periph_idx = 0U; periph_idx < PeripheralConfig->PeripheralConfigCount; periph_idx++)
        {
            /* Write peripheral configuration value to register */
            *((volatile uint32*)config_entries_ptr[periph_idx].RegAddr) = config_entries_ptr[periph_idx].RegValue;
        }
    }
}

FUNC(void, MCU_CODE) Mcu_Priv_ConfigureLockstep(boolean LockstepEnable)
{
    /* Configure CPU1 Lockstep (LSEN register)
     */
    if ((boolean)TRUE == LockstepEnable)
    {
        HWREG(DEVCFG_BASE + SYSCTL_O_LSEN) |= SYSCTL_LSEN_ENABLE;
    }
    else
    {
        HWREG(DEVCFG_BASE + SYSCTL_O_LSEN) &= ~SYSCTL_LSEN_ENABLE;
    }
}

/*
 * Design: MCAL-21820
 */
FUNC(void, MCU_CODE) Mcu_Priv_SelectInternalTestNode(Mcu_ASysCtlTestNodeType TestNode)
{
    /* Write TESTSEL bits [5:0] together with KEY field [31:16] = 0xA5A5 in a single write,
     * as required by the hardware to enable the write to TESTSEL. */
    HWREG(ANALOGSUBSYS_BASE + ASYSCTL_O_INTERNALTESTCTL) =
        ((uint32)0xA5A5UL << ASYSCTL_INTERNALTESTCTL_KEY_S) | ((uint32)TestNode & ASYSCTL_INTERNALTESTCTL_TESTSEL_M);
}

/*
 * Design: MCAL-21820
 */
FUNC(void, MCU_CODE)
Mcu_Priv_ConfigADCGlobalSOC(VAR(uint32, AUTOMATIC) BaseAddr, VAR(uint8, AUTOMATIC) AdcSelect)
{
    /* Write ADCSOCFRCGBSEL to select which ADC instances participate in the global software
     * trigger. This register holds only the ADC instance select bits (ADCA-ADCE); the SOC
     * trigger mask belongs in the separate ADCSOCFRCGB register (see Mcu_Priv_ForceADCGlobalSOC). */
    HWREG(BaseAddr + ASYSCTL_O_ADCSOCFRCGBSEL) = (uint32)AdcSelect;
}

/*
 * Design: MCAL-21820
 */
FUNC(void, MCU_CODE) Mcu_Priv_ForceADCGlobalSOC(VAR(uint32, AUTOMATIC) BaseAddr, VAR(uint32, AUTOMATIC) SocMask)
{
    /* Write ADCSOCFRCGB to simultaneously trigger the selected SOCs across all ADC instances
     * configured via ADCSOCFRCGBSEL. */
    HWREG(BaseAddr + ASYSCTL_O_ADCSOCFRCGB) = (uint32)SocMask;
}

/*
 * Design: MCAL-21820
 */
FUNC(void, MCU_CODE) Mcu_Priv_CommitASysCtlLock(VAR(Mcu_ASysCtlLockType, AUTOMATIC) LockMask)
{
    /* The Mcu_ASysCtlLockType enum values are defined to match the hardware register bit positions
     * exactly (see hw_asysctl.h ASYSCTL_LOCK_* defines), so no bit translation is required.
     * Cast directly and OR into the lock register. */
    if (0U != (uint32)LockMask)
    {
        HWREG(ANALOGSUBSYS_BASE + ASYSCTL_O_LOCK) |= (uint32)LockMask;
    }
}

/*
 * Design: MCAL-21820
 */
FUNC(void, MCU_CODE) Mcu_Priv_ConfigEPWMXLink(VAR(uint32, AUTOMATIC) EPWMXLinkMask)
{
    /* Enable XLINK for the specified ePWM instances.
     * Read-modify-write to preserve existing XLINK configuration for other instances. */
    HWREG(DEVCFG_BASE + SYSCTL_O_EPWMXLINKCFG) |= EPWMXLinkMask;
}

/*
 * Design: MCAL-21820
 */
FUNC(void, MCU_CODE)
Mcu_Priv_ConfigureASysCtl(P2CONST(Mcu_ASysCtlConfigType, AUTOMATIC, MCU_APPL_CONST) ASysCtlConfig)
{
    if (NULL_PTR == ASysCtlConfig)
    {
        /* Nothing to configure */
    }
    else
    {
        /* Step 1: Configure ANAREFCTL — analog reference source and voltage selection. */
        Mcu_ConfigureAnaRefCtl(ASysCtlConfig->AnalogRefABMode, ASysCtlConfig->AnalogRefCDEMode,
                               ASysCtlConfig->AnalogRefABVoltage, ASysCtlConfig->AnalogRefCDEVoltage);

        /* Step 2: Configure VREGCTL — VMON mask enable and VREG power-down. */
        Mcu_ConfigureVRegCtl(ASysCtlConfig->VMONMaskEnable, ASysCtlConfig->VREGPowerDown);

        /* Step 3: Configure VMONCTL — Brown-Out Reset Level disable. */
        Mcu_ConfigureVMonCtl(ASysCtlConfig->BORLDisable);

        /* Step 4: Configure TSNSCTL — temperature sensor enable/disable. */
        Mcu_ConfigureTsnsCtl(ASysCtlConfig->TemperatureSensorEnable);

        /* Step 5: Configure INTERNALTESTCTL — internal test node selection. */
        Mcu_Priv_SelectInternalTestNode(ASysCtlConfig->InternalTestNodeSelect);
    }
}

/*
 * Design: MCAL-21820
 */
FUNC(void, MCU_CODE)
Mcu_Priv_ConfigureCMPSSASysCtl(P2CONST(Mcu_CMPSSASysCtlConfigType, AUTOMATIC, MCU_APPL_CONST) CMPSSASysCtlConfig)
{
    if (NULL_PTR == CMPSSASysCtlConfig)
    {
        /* Nothing to configure */
    }
    else
    {
        /* Write mux select registers — must be written before lock bits are applied */
        HWREG(ANALOGSUBSYS_BASE + ASYSCTL_O_CMPHPMXSEL)  = CMPSSASysCtlConfig->CMPHPMuxSelect;
        HWREG(ANALOGSUBSYS_BASE + ASYSCTL_O_CMPHPMXSEL1) = CMPSSASysCtlConfig->CMPHPMuxSelect1;
        HWREG(ANALOGSUBSYS_BASE + ASYSCTL_O_CMPLPMXSEL)  = CMPSSASysCtlConfig->CMPLPMuxSelect;
        HWREG(ANALOGSUBSYS_BASE + ASYSCTL_O_CMPLPMXSEL1) = CMPSSASysCtlConfig->CMPLPMuxSelect1;
        HWREG(ANALOGSUBSYS_BASE + ASYSCTL_O_CMPHNMXSEL)  = CMPSSASysCtlConfig->CMPHNMuxSelect;
        HWREG(ANALOGSUBSYS_BASE + ASYSCTL_O_CMPLNMXSEL)  = CMPSSASysCtlConfig->CMPLNMuxSelect;
    }
}

/*
 * Design: MCAL-21921
 */
#if (STD_ON == MCU_CFG_DEV_ERROR_DETECT)
FUNC(Std_ReturnType, MCU_CODE)
Mcu_InitClockParamCheck(Mcu_ClockConfigPtrType ClockConfigPtr, const Mcu_CalClkValueType* CalClockPtr)
{
    VAR(Std_ReturnType, AUTOMATIC) return_value = (Std_ReturnType)E_NOT_OK;

    /* Check the External Clock Frequency Range,PLL settings and System Clock divider  */
    if ((TRUE == Mcu_XtalFreqRangeCheck(ClockConfigPtr)) || (TRUE == Mcu_PllSettingsRangeCheck(ClockConfigPtr)) ||
        (MCU_SYSCLKDIV_MAX < ClockConfigPtr->Mcu_SysClkDiv)) /* System clock Divider Max Range: 126U */
    {
        /* Invalid Parameters */
    }
    else
    {
        /* Derived clocks and range checks */
        if ((TRUE == Mcu_DerivedClockFreqRangeCheck(CalClockPtr)))
        {
            /* Invalid Parameters */
        }
        else
        {
            return_value = (Std_ReturnType)E_OK;
        }
    }

    return (return_value);
}
#endif /*MCU_CFG_DEV_ERROR_DETECT*/

/*
 * Design: MCAL-21920
 */
FUNC(Std_ReturnType, MCU_CODE) Mcu_SetClock(Mcu_ClockConfigPtrType ClockConfigPtr)
{
    VAR(Std_ReturnType, AUTOMATIC) return_value = (Std_ReturnType)E_NOT_OK;
    VAR(uint16, AUTOMATIC) osc_clksrc_sel       = (uint16)0U;
    VAR(uint16, AUTOMATIC) sys_clk_div          = (uint16)0U;
#if (STD_OFF == MCU_CFG_NO_PLL)
    VAR(uint32, AUTOMATIC) pll_mult = (uint32)0U;
    VAR(uint32, AUTOMATIC) mult     = (uint32)0U;
    VAR(uint16, AUTOMATIC) pll_en   = (uint16)0U;
#endif

    /* Don't proceed to the PLL initialization if an MCD failure is detected. */
    if ((boolean)TRUE == (boolean)Mcu_IsMCDClockFailureDetected())
    {
        /* MCD failure detected. Returning FALSE. Need to clear the MCD error. */
        Mcu_ResetMCD();
    }
    else
    {
        /* Bypass PLL */
        HWREGH(DEVCFG_BASE + SYSCTL_O_SYSPLLCTL1) &= (uint16)~SYSCTL_SYSPLLCTL1_PLLCLKEN;

        /* Delay of at least 120 OSCCLK cycles required post PLL bypass */
        McalLib_Delay((uint32)28U);

        Mcu_PollSyncBusy(SYSCTL_SYNCBUSY_SYSPLLCTL1);

        /* Derive the current and previous oscillator clock source values */
        osc_clksrc_sel = (uint16)(HWREGH(DEVCFG_BASE + SYSCTL_O_CLKSRCCTL1) & (uint16)SYSCTL_CLKSRCCTL1_OSCCLKSRCSEL_M);

        if ((osc_clksrc_sel == (uint16)MCU_CLKSRC_XTAL) &&
            ((HWREGH(DEVCFG_BASE + SYSCTL_O_XTALCR) & (uint16)SYSCTL_XTALCR_SE) != 0U))
        {
            osc_clksrc_sel = (uint16)MCU_CLKSRC_XTAL_SE;
        }

        /* Check if the oscillator clock source has changed */
        if (osc_clksrc_sel != (uint16)ClockConfigPtr->Mcu_ClockSourceId)
        {
            /* Turn off PLL */
            HWREGH(DEVCFG_BASE + SYSCTL_O_SYSPLLCTL1) &= (uint16)~SYSCTL_SYSPLLCTL1_PLLEN;

            /* Delay of at least 60 OSCCLK cycles required between powerdown to powerup of PLL */
            McalLib_Delay((uint32)14U);

            Mcu_PollSyncBusy(SYSCTL_SYNCBUSY_SYSPLLCTL1);

            /* Configure oscillator source */
            Mcu_SelectOscSource(ClockConfigPtr->Mcu_ClockSourceId);

            /* Delay of at least 300 OSCCLK cycles */
            McalLib_Delay((uint32)73U);
        }
        else
        {
            /* Do Nothing */
        }

        /* Set dividers to /1 to ensure the fastest PLL configuration */
        Mcu_SetPLLSysClk((uint16)0U);

        Mcu_PollSyncBusy(SYSCTL_SYNCBUSY_SYSCLKDIVSEL);

#if (STD_OFF == MCU_CFG_NO_PLL)
        /* Based on Errata Revision B(MCD: Missing Clock Detect Should be Disabled When the PLL is Enabled
         * (PLLCLKEN = 1)
         * if MCD is left enabled while the PLL is active, it may generate false missing clock
         * detections, potentially causing unintended system resets or clock switching behavior*/
        HWREGH(DEVCFG_BASE + SYSCTL_O_MCDCR) |= SYSCTL_MCDCR_MCLKOFF;

        /* Get the PLL multiplier settings from config */
        pll_mult = (((uint32)ClockConfigPtr->Mcu_PllIntMult) << (uint8)SYSCTL_SYSPLLMULT_IMULT_S);

        pll_mult |= (((uint32)ClockConfigPtr->Mcu_PllRefDiv - (uint32)1U) << (uint8)SYSCTL_SYSPLLMULT_REFDIV_S);

        pll_mult |= (((uint32)ClockConfigPtr->Mcu_PllOutDiv - (uint32)1U) << (uint8)SYSCTL_SYSPLLMULT_ODIV_S);

        /* Get the PLL multipliers currently programmed */
        mult = ((HWREG(DEVCFG_BASE + SYSCTL_O_SYSPLLMULT) & (uint32)SYSCTL_SYSPLLMULT_IMULT_M) >>
                (uint32)SYSCTL_SYSPLLMULT_IMULT_S);

        mult |= (HWREG(DEVCFG_BASE + SYSCTL_O_SYSPLLMULT) & (uint32)SYSCTL_SYSPLLMULT_REFDIV_M);

        mult |= (HWREG(DEVCFG_BASE + SYSCTL_O_SYSPLLMULT) & (uint32)SYSCTL_SYSPLLMULT_ODIV_M);

        pll_en = (HWREGH(DEVCFG_BASE + SYSCTL_O_SYSPLLCTL1) & (uint16)SYSCTL_SYSPLLCTL1_PLLEN);

        /* Lock PLL only if the multipliers need an update or PLL needs to be powered on / enabled
         */
        if ((mult != pll_mult) || (pll_en != (uint16)1U))
        {
            /* Turn off PLL */
            HWREGH(DEVCFG_BASE + SYSCTL_O_SYSPLLCTL1) &= (uint16)~SYSCTL_SYSPLLCTL1_PLLEN;

            /* Delay of at least 60 OSCCLK cycles required between powerdown to powerup of PLL */
            McalLib_Delay((uint32)14U);

            Mcu_PollSyncBusy(SYSCTL_SYNCBUSY_SYSPLLCTL1);

            /* Write multiplier, which automatically turns on the PLL */
            HWREG(DEVCFG_BASE + SYSCTL_O_SYSPLLMULT) = pll_mult;

            Mcu_PollSyncBusy(SYSCTL_SYNCBUSY_SYSPLLMULT);

            /* Enable/ turn on PLL */
            HWREGH(DEVCFG_BASE + SYSCTL_O_SYSPLLCTL1) |= ((uint16)SYSCTL_SYSPLLCTL1_PLLEN);

            Mcu_PollSyncBusy(SYSCTL_SYNCBUSY_SYSPLLCTL1);

            return_value = (Std_ReturnType)E_OK;
        }
        else
        {
            /* Re-Lock of PLL not needed since the multipliers are not updated */
            return_value = (Std_ReturnType)E_OK;
        }

#else
        /* No PLL configuration required */
        return_value = (Std_ReturnType)E_OK;
#endif /*MCU_CFG_NO_PLL*/

        /* Set the divider to user value */
        if ((uint16)ClockConfigPtr->Mcu_SysClkDiv > (uint16)0U)
        {
            sys_clk_div = ((uint16)ClockConfigPtr->Mcu_SysClkDiv - (uint16)1U);
        }

        /* Set the PLL Sys Clock divider */
        Mcu_SetPLLSysClk(sys_clk_div);

        Mcu_PollSyncBusy(SYSCTL_SYNCBUSY_SYSCLKDIVSEL);

        for (uint32 i = 0; i < ClockConfigPtr->Mcu_MCanInstancesCount; i++)
        {
            /* Configure the clocks needed for MCan. */
            Mcu_SetMCanClock(&(ClockConfigPtr->Mcu_MCanClkConfig[i]));
        }

        for (uint32 i = 0; i < ClockConfigPtr->Mcu_LinInstancesCount; i++)
        {
            /* Configure the clocks needed for Lin. */
            Mcu_SetLinClock(&(ClockConfigPtr->Mcu_LinClkConfig[i]));
        }

        /* Configure the clocks needed for Cpu Timers. */
        Mcu_SetCpuTimerClock(&(ClockConfigPtr->Mcu_CpuTimerClkConfig));

        /* Configure the XCLKOUT feature */
        Mcu_SetExternalClockOutput(&(ClockConfigPtr->Mcu_ExternalClkOutConfig));

        /* Configure the Ethercat clock feature */
        Mcu_SetEthercatClock(&(ClockConfigPtr->Mcu_EthercatClkConfig));

        /* Configure the HSM clock divider */
        Mcu_SetHsmClock(ClockConfigPtr->Mcu_HsmClkDiv);

        /* Configure the EPWM clock divider */
        Mcu_SetEpwmClock(ClockConfigPtr->Mcu_EpwmClkDiv);

        /* Configure the EMIF clock divider */
        Mcu_SetEmifClock(ClockConfigPtr->Mcu_EmifClkDiv);

        /* Reset the all peripherals */
        Mcu_DeviceResetAllPeripherals();

        /* Enable clocks to peripherals */
        Mcu_DeviceEnablePeripherals(ClockConfigPtr->Mcu_PeripheralClkConfigPtr);

        /* Sets the appropriate reset bit for unused peripherals and clears the reset bits for the
         * remaining peripherals. */
        Mcu_DeviceResetPeripherals(ClockConfigPtr->Mcu_PeripheralResetConfigPtr);
    }
    return (return_value);
}

/*
 * Design: MCAL-21922
 */
FUNC(void, MCU_CODE) Mcu_EnablePll(void)
{
    VAR(uint16, AUTOMATIC) sys_clk_div = (uint16)0U;

    /* Read configured divider */
    sys_clk_div = (HWREGH(DEVCFG_BASE + SYSCTL_O_SYSCLKDIVSEL) & (uint16)(SYSCTL_SYSCLKDIVSEL_PLLSYSCLKDIV_M));

    /* Set divider to produce slower output frequency to limit current increase */
    if (sys_clk_div > (uint16)(MCU_SYSCLKDIV_MAX - 4U))
    {
        Mcu_SetPLLSysClk(sys_clk_div);
    }
    else
    {
        Mcu_SetPLLSysClk(sys_clk_div + 4U);
    }

    Mcu_PollSyncBusy(SYSCTL_SYNCBUSY_SYSCLKDIVSEL);

    /* Enable PLLSYSCLK is fed from system PLL clock */
    HWREGH(DEVCFG_BASE + SYSCTL_O_SYSPLLCTL1) |= ((uint16)SYSCTL_SYSPLLCTL1_PLLCLKEN);

    /* ~200 PLLSYSCLK delay to allow voltage regulator to stabilize
        prior to increasing entire system clock frequency. */
    McalLib_Delay((uint32)48U);

    Mcu_PollSyncBusy(SYSCTL_SYNCBUSY_SYSPLLCTL1);

    /* Set the PLL Sys Clock divider */
    Mcu_SetPLLSysClk(sys_clk_div);

    Mcu_PollSyncBusy(SYSCTL_SYNCBUSY_SYSCLKDIVSEL);
}

/*
 * Design: MCAL-21923
 */
FUNC(uint16, MCU_CODE) Mcu_IsPllLocked(void)
{
    return (HWREGH(DEVCFG_BASE + SYSCTL_O_SYSPLLSTS) & (uint16)SYSCTL_SYSPLLSTS_LOCKS);
}

/*
 * Design: MCAL-21924
 */
FUNC(Mcu_RawResetType, MCU_CODE) Mcu_GetResetCause(void)
{
    VAR(Mcu_RawResetType, AUTOMATIC) reset_causes = (uint32)0U;

    const McalLib_BromStatus* const bootrom_status = McalLib_BootRomStructure();

    reset_causes =
        bootrom_status->ResetCause & (SYSCTL_RESC_POR | SYSCTL_RESC_XRSN | SYSCTL_RESC_WDRSN | SYSCTL_RESC_NMIWDRSN |
                                      SYSCTL_RESC_ECAT_RESET_OUT | SYSCTL_RESC_SIMRESET_XRSN | SYSCTL_RESC_ESMRESET);

    /* Return the reset reasons. */
    return (reset_causes);
}

/*
 * Design: MCAL-21925
 */
FUNC(Mcu_ResetType, MCU_CODE) Mcu_ConvertResetReason(Mcu_RawResetType RawResetType)
{
    VAR(Mcu_ResetType, AUTOMATIC) reset_reason = MCU_RESET_UNDEFINED;

    reset_reason = Mcu_ConvertFirstGroup(RawResetType);

    /* if reset reason is not validated and converted from first group POR, WDRS and SIMRESET */
    if (reset_reason == MCU_RESET_UNDEFINED)
    {
        /* cehck if reset reason is validated and converted from second group XRS, NMIWDRS and ESM
         * resets */
        reset_reason = Mcu_ConvertSecondGroup(RawResetType);
    }

    return reset_reason;
}

/*
 * Design: MCAL-21926
 */
FUNC(void, MCU_CODE) Mcu_ClearReset(Mcu_RawResetType RawResetType)
{
    HWREG(CPUSYS_BASE + SYSCTL_O_RESCCLR) = RawResetType;
}

/*
 * Design: MCAL-21927
 */
FUNC(void, MCU_CODE) Mcu_PerformControllerReset(void)
{
    /* Clear Boot info Reg7 used to sync HSM and C29 boot rom */
    HWREG(DEVCFG_BASE + SYSCTL_O_SOC_SECURE_BOOT_INFO_REG7) = MCU_SOC_SECURE_BOOT_INFO_CLEAR_VALUE;

    /* Perform Simulated External Reset */
    HWREG(CPUSYS_BASE + SYSCTL_O_SIMRESET) =
        ((uint32)SYSCTL_SIMRESET_KEY << SYSCTL_SIMRESET_KEY_S) | (uint32)SYSCTL_SIMRESET_XRSN;
}

/*
 * Design: MCAL-21929
 */
#if (STD_ON == MCU_CFG_DEV_ERROR_DETECT)
FUNC(Std_ReturnType, MCU_CODE) Mcu_SetModeParamCheck(Mcu_ModeConfigPtrType ModeConfigPtr)
{
    VAR(Std_ReturnType, AUTOMATIC) return_value = (Std_ReturnType)E_NOT_OK;

    if (((uint8)MCU_MODE_MAX <= (uint8)ModeConfigPtr->Mcu_LowPowerMode) ||
        (((uint8)MCU_STANDBY_MODE == (uint8)ModeConfigPtr->Mcu_LowPowerMode) &&
         ((MCU_STANDBY_QUALPERIOD_MIN > ModeConfigPtr->Mcu_QualPeriod) ||
          (MCU_STANDBY_QUALPERIOD_MAX < ModeConfigPtr->Mcu_QualPeriod))))
    {
        /* Invalid Parameters */
    }
    else
    {
        return_value = (Std_ReturnType)E_OK;
    }

    return (return_value);
}
#endif /*MCU_CFG_DEV_ERROR_DETECT*/

/*
 * Design: MCAL-21928
 */
FUNC(void, MCU_CODE) Mcu_EnterLowPowerMode(Mcu_ModeConfigPtrType ModeConfigPtr)
{
    switch (ModeConfigPtr->Mcu_LowPowerMode)
    {
        case MCU_IDLE_MODE:
            /* Enter Low Power Mode */
            Mcu_EnterIdleMode();
            break;

        case MCU_STANDBY_MODE:
            /* Configure the Qualification Period for GPIO wakeup */
            Mcu_SetStandbyQualificationPeriod(ModeConfigPtr->Mcu_QualPeriod);

            /* Enable Watchdog Wakeup if needed */
            if (TRUE == ModeConfigPtr->Mcu_EnableWDWakeup)
            {
                Mcu_EnableWatchdogStandbyWakeup();
            }
            else
            {
                Mcu_DisableWatchdogStandbyWakeup();
            }

            /* Enter Low Power Mode */
            Mcu_EnterStandbyMode();
            break;

        default:
            /* Do Nothing */
            break;
    }
}

/*
 * Design: MCAL-28522
 */
FUNC(void, MCU_CODE) Mcu_FillRamSection(Mcu_RamConfigPtrType RamSectionConfigPtr)
{
    /* RAM destination pointer */
    P2VAR(uint8, AUTOMATIC, MCU_APPL_DATA) ram_destination = NULL_PTR;

    /* Local word counter */
    VAR(uint32, MCU_VAR) section_size     = 0U;
    VAR(uint8, MCU_VAR) section_writeSize = 0U;
    VAR(uint32, MCU_VAR) num_iterations   = 0U;
    VAR(uint32, MCU_VAR) i                = 0U;

    /* Write buffer pointers for different sizes */
    P2VAR(uint8, AUTOMATIC, MCU_APPL_DATA) write_buffer_8   = NULL_PTR;
    P2VAR(uint16, AUTOMATIC, MCU_APPL_DATA) write_buffer_16 = NULL_PTR;
    P2VAR(uint32, AUTOMATIC, MCU_APPL_DATA) write_buffer_32 = NULL_PTR;
    P2VAR(uint64, AUTOMATIC, MCU_APPL_DATA) write_buffer_64 = NULL_PTR;

    /* Replicated default values for wider writes - calculated during declaration using config directly */
    VAR(uint16, MCU_VAR)
    default_value_16 = (uint16)((uint16)RamSectionConfigPtr->Mcu_RamDefaultValue |
                                ((uint16)RamSectionConfigPtr->Mcu_RamDefaultValue << MCU_RAM_FILL_SHIFT_8U));
    VAR(uint32, MCU_VAR)
    default_value_32 = (uint32)((uint32)RamSectionConfigPtr->Mcu_RamDefaultValue |
                                ((uint32)RamSectionConfigPtr->Mcu_RamDefaultValue << MCU_RAM_FILL_SHIFT_8U) |
                                ((uint32)RamSectionConfigPtr->Mcu_RamDefaultValue << MCU_RAM_FILL_SHIFT_16U) |
                                ((uint32)RamSectionConfigPtr->Mcu_RamDefaultValue << MCU_RAM_FILL_SHIFT_24U));
    VAR(uint64, MCU_VAR)
    default_value_64 = (uint64)((uint64)RamSectionConfigPtr->Mcu_RamDefaultValue |
                                ((uint64)RamSectionConfigPtr->Mcu_RamDefaultValue << MCU_RAM_FILL_SHIFT_8U) |
                                ((uint64)RamSectionConfigPtr->Mcu_RamDefaultValue << MCU_RAM_FILL_SHIFT_16U) |
                                ((uint64)RamSectionConfigPtr->Mcu_RamDefaultValue << MCU_RAM_FILL_SHIFT_24U) |
                                ((uint64)RamSectionConfigPtr->Mcu_RamDefaultValue << MCU_RAM_FILL_SHIFT_32U) |
                                ((uint64)RamSectionConfigPtr->Mcu_RamDefaultValue << MCU_RAM_FILL_SHIFT_40U) |
                                ((uint64)RamSectionConfigPtr->Mcu_RamDefaultValue << MCU_RAM_FILL_SHIFT_48U) |
                                ((uint64)RamSectionConfigPtr->Mcu_RamDefaultValue << MCU_RAM_FILL_SHIFT_56U));

    /* Load the RAM Section Base address from the configuration */
    ram_destination = RamSectionConfigPtr->Mcu_RamSectionBaseAddress;

    /* Load the Section Size & Section Write size from configuration*/
    section_size      = RamSectionConfigPtr->Mcu_RamSectionBytes;
    section_writeSize = RamSectionConfigPtr->Mcu_RamSectionWriteSize;

    /*  Calculate the number of iterations required to fill the entire RAM section */
    num_iterations = (section_size / section_writeSize);

    switch (section_writeSize)
    {
        case 1U:
            /* section_writeSize == 1U */
            write_buffer_8 = ram_destination;
            for (i = 0U; i < num_iterations; i++)
            {
                write_buffer_8[i] = RamSectionConfigPtr->Mcu_RamDefaultValue;
            }
            break;

        case 2U:
            /* section_writeSize == 2U */
            write_buffer_16 = (uint16*)ram_destination;
            for (i = 0U; i < num_iterations; i++)
            {
                write_buffer_16[i] = default_value_16;
            }
            break;

        case 4U:
            /* section_writeSize == 4U */
            write_buffer_32 = (uint32*)ram_destination;
            for (i = 0U; i < num_iterations; i++)
            {
                write_buffer_32[i] = default_value_32;
            }
            break;

        case 8U:
            /* section_writeSize == 8U */
            write_buffer_64 = (uint64*)ram_destination;
            for (i = 0U; i < num_iterations; i++)
            {
                write_buffer_64[i] = default_value_64;
            }
            break;

        default:
            /* Do Nothing */
            break;
    }
}

#if (STD_ON == MCU_CLOCK_CONFIG_LOCK_CRITICAL_REGISTERS)
FUNC(void, MCU_CODE) Mcu_LockClockConfigRegisters(void)
{
    HWREG(DEVCFG_BASE + SYSCTL_O_CLKCFGLOCK1) = 0xFFFFFFFFU;
}
#endif /*MCU_CLOCK_CONFIG_LOCK_CRITICAL_REGISTERS*/

#if (STD_ON == MCU_CPU_PERIPHERAL_CONFIG_LOCK_CRITICAL_REGISTERS)
FUNC(void, MCU_CODE) Mcu_LockCpuPeripheralConfigRegisters(void)
{
    HWREG(CPUPERCFG_BASE + SYSCTL_O_CPUPERCFGLOCK1) = 0xFFFFFFFFU;
}
#endif /*MCU_CPU_PERIPHERAL_CONFIG_LOCK_CRITICAL_REGISTERS*/

#if (STD_ON == MCU_CPU_SYSTEM_LOCK_CRITICAL_REGISTERS)
FUNC(void, MCU_CODE) Mcu_LockCpuSysRegisters(void)
{
    /* LOCK LPMCR Register */
    VAR(uint32, AUTOMATIC) reg = ((uint32)(CPUSYS_BASE + SYSCTL_O_CPUSYSLOCK1) | 0x2U);
    HWREG((uint32)reg)         = (uint32)reg & 0xFFFFFFFFU;
}
#endif /*MCU_CPU_SYSTEM_LOCK_CRITICAL_REGISTERS*/

/*********************************************************************************************************************
 *  Local Functions Definition
 *********************************************************************************************************************/

static FUNC(void, MCU_CODE) Mcu_ConfigureAnaRefCtl(boolean AnalogRefABMode, boolean AnalogRefCDEMode,
                                                   boolean AnalogRefABVoltage, boolean AnalogRefCDEVoltage)
{
    /* Configure ANAREFCTL — analog reference source and voltage selection.
     * Build the register value from the four independent bit fields:
     *   bit 0  (ANAREFABSEL)     : ADC-A/B reference source   (FALSE=internal, TRUE=external)
     *   bit 1  (ANAREFCDESEL)    : ADC-C/D/E reference source  (FALSE=internal, TRUE=external)
     *   bit 8  (ANAREFAB_2P5SEL) : ADC-A/B internal ref voltage (FALSE=3.3V range, TRUE=2.5V range)
     *   bit 9  (ANAREFCDE_2P5SEL): ADC-C/D/E internal ref voltage (FALSE=3.3V range, TRUE=2.5V range)
     *
     * Note: If switching between internal and external reference modes, the user must allow
     * adequate time for the external capacitor to charge to the new voltage before using
     * the ADC or buffered DAC.
     */
    VAR(uint32, AUTOMATIC) regVal = HWREG(ANALOGSUBSYS_BASE + ASYSCTL_O_ANAREFCTL);

    if ((boolean)TRUE == AnalogRefABMode)
    {
        regVal |= ASYSCTL_ANAREFCTL_ANAREFABSEL;
    }
    else
    {
        regVal &= ~(uint32)ASYSCTL_ANAREFCTL_ANAREFABSEL;
    }

    if ((boolean)TRUE == AnalogRefCDEMode)
    {
        regVal |= ASYSCTL_ANAREFCTL_ANAREFCDESEL;
    }
    else
    {
        regVal &= ~(uint32)ASYSCTL_ANAREFCTL_ANAREFCDESEL;
    }

    if ((boolean)TRUE == AnalogRefABVoltage)
    {
        regVal |= ASYSCTL_ANAREFCTL_ANAREFAB_2P5SEL;
    }
    else
    {
        regVal &= ~(uint32)ASYSCTL_ANAREFCTL_ANAREFAB_2P5SEL;
    }

    if ((boolean)TRUE == AnalogRefCDEVoltage)
    {
        regVal |= ASYSCTL_ANAREFCTL_ANAREFCDE_2P5SEL;
    }
    else
    {
        regVal &= ~(uint32)ASYSCTL_ANAREFCTL_ANAREFCDE_2P5SEL;
    }

    HWREG(ANALOGSUBSYS_BASE + ASYSCTL_O_ANAREFCTL) = regVal;
}

static FUNC(void, MCU_CODE) Mcu_ConfigureVRegCtl(boolean VMONMaskEnable, boolean VREGPowerDown)
{
    /* Configure VREGCTL — VMON mask enable and VREG power-down.
     *   bit 15 (ENMASK)    : VMON mask enable
     *   bit 0  (PWRDNVREG) : VREG power-down
     */
    VAR(uint32, AUTOMATIC) regVal = HWREG(ANALOGSUBSYS_BASE + ASYSCTL_O_VREGCTL);

    if ((boolean)TRUE == VMONMaskEnable)
    {
        regVal |= ASYSCTL_VREGCTL_ENMASK;
    }
    else
    {
        regVal &= ~(uint32)ASYSCTL_VREGCTL_ENMASK;
    }

    if ((boolean)TRUE == VREGPowerDown)
    {
        regVal |= ASYSCTL_VREGCTL_PWRDNVREG;
    }
    else
    {
        regVal &= ~(uint32)ASYSCTL_VREGCTL_PWRDNVREG;
    }

    HWREG(ANALOGSUBSYS_BASE + ASYSCTL_O_VREGCTL) = regVal;
}

static FUNC(void, MCU_CODE) Mcu_ConfigureVMonCtl(boolean BORLDisable)
{
    /* Configure VMONCTL — Brown-Out Reset Level disable.
     *   bit 8 (BORLVMONDIS) : FALSE=BORL enabled (reset default), TRUE=BORL disabled
     */
    VAR(uint32, AUTOMATIC) regVal = HWREG(ANALOGSUBSYS_BASE + ASYSCTL_O_VMONCTL);

    if ((boolean)TRUE == BORLDisable)
    {
        regVal |= ASYSCTL_VMONCTL_BORLVMONDIS;
    }
    else
    {
        regVal &= ~(uint32)ASYSCTL_VMONCTL_BORLVMONDIS;
    }

    HWREG(ANALOGSUBSYS_BASE + ASYSCTL_O_VMONCTL) = regVal;
}

static FUNC(void, MCU_CODE) Mcu_ConfigureTsnsCtl(boolean TemperatureSensorEnable)
{
    /* Configure TSNSCTL — temperature sensor enable/disable.
     *   bit 0 (ENABLE) : TRUE=temperature sensor enabled
     */
    if ((boolean)TRUE == TemperatureSensorEnable)
    {
        HWREG(ANALOGSUBSYS_BASE + ASYSCTL_O_TSNSCTL) |= ASYSCTL_TSNSCTL_ENABLE;
    }
    else
    {
        HWREG(ANALOGSUBSYS_BASE + ASYSCTL_O_TSNSCTL) &= ~(uint32)ASYSCTL_TSNSCTL_ENABLE;
    }
}

/*
 * Design: MCAL-28523
 */
static FUNC(Mcu_ResetType, MCU_CODE) Mcu_ConvertFirstGroup(Mcu_RawResetType RawResetType)
{
    VAR(Mcu_ResetType, AUTOMATIC) reset_reason = MCU_RESET_UNDEFINED;

    /* Power On Reset */
    if ((uint32)SYSCTL_RESC_POR == ((uint32)SYSCTL_RESC_POR & RawResetType))
    {
        reset_reason = MCU_POWER_ON_RESET;
    }
    /* Watchdog reset */
    else if ((uint32)SYSCTL_RESC_WDRSN == ((uint32)SYSCTL_RESC_WDRSN & RawResetType))
    {
        reset_reason = MCU_WATCHDOG_RESET;
    }
    /* Simulation of External Reset */
    else if (((uint32)SYSCTL_RESC_SIMRESET_XRSN == ((uint32)SYSCTL_RESC_SIMRESET_XRSN & RawResetType)))
    {
        reset_reason = MCU_SW_RESET;
    }
    else
    {
        /* Do Nothing*/
    }

    return reset_reason;
}

/*
 * Design: MCAL-28524
 */
static FUNC(Mcu_ResetType, MCU_CODE) Mcu_ConvertSecondGroup(Mcu_RawResetType RawResetType)
{
    VAR(Mcu_ResetType, AUTOMATIC) reset_reason = MCU_RESET_UNDEFINED;

    /* External Reset */
    if ((uint32)SYSCTL_RESC_XRSN == ((uint32)SYSCTL_RESC_XRSN & RawResetType))
    {
        reset_reason = MCU_EXTERNAL_RESET;
    }
    /* NMI Watchdog reset */
    else if ((uint32)SYSCTL_RESC_NMIWDRSN == ((uint32)SYSCTL_RESC_NMIWDRSN & RawResetType))
    {
        reset_reason = MCU_ESM_NMI_WATCHDOG_RESET;
    }

    /* ESM reset */
    else if ((uint32)SYSCTL_RESC_ESMRESET == ((uint32)SYSCTL_RESC_ESMRESET & RawResetType))
    {
        reset_reason = MCU_ESM_RESET;
    }
    else
    {
        /* Do Nothing*/
    }

    return reset_reason;
}

/*
 * Design: MCAL-28525
 */
static FUNC(void, MCU_CODE) Mcu_SetMCanClock(const Mcu_MCanClkConfigType* MCanClkCfg)
{
    VAR(uint8, AUTOMATIC) bitpos               = (uint8)0U;
    VAR(Mcu_MCANInstance, AUTOMATIC) mcan_inst = MCanClkCfg->Mcu_MCanInstance;
    VAR(Mcu_MCanClkSrc, AUTOMATIC) clksrc      = MCanClkCfg->Mcu_MCanClkSource;
    VAR(Mcu_MCANClkDivider, AUTOMATIC) divider = MCanClkCfg->Mcu_MCanClkDiv;

    /* Configure the clock divider */
    bitpos = 5U * (uint8)mcan_inst;
    HWREG(DEVCFG_BASE + SYSCTL_O_MCANCLKDIVSEL) =
        (HWREG(DEVCFG_BASE + SYSCTL_O_MCANCLKDIVSEL) & ~(SYSCTL_MCANCLKDIVSEL_MCANACLKDIV_M << bitpos)) |
        ((uint32)divider << bitpos);

    Mcu_PollSyncBusy(SYSCTL_SYNCBUSY_MCANCLKDIVSEL);

    /* Configure the clock source */
    bitpos = (uint8)((SYSCTL_CLKSRCCTL2_MCANABCLKSEL_S) + (2U * (uint8)mcan_inst));
    HWREG(DEVCFG_BASE + SYSCTL_O_CLKSRCCTL2) =
        (HWREG(DEVCFG_BASE + SYSCTL_O_CLKSRCCTL2) & ~(0x3U << bitpos)) | ((uint32)clksrc << bitpos);

    Mcu_PollSyncBusy(SYSCTL_SYNCBUSY_CLKSRCCTL2);
}

/*
 * Design: MCAL-28526
 */
static FUNC(void, MCU_CODE) Mcu_SetLinClock(const Mcu_LinClkConfigType* LinClkCfg)
{
    VAR(Mcu_LINInstance, AUTOMATIC) lin_inst  = LinClkCfg->Mcu_LinInstance;
    VAR(Mcu_LINClkDivider, AUTOMATIC) divider = LinClkCfg->Mcu_LinClkDiv;

    if (lin_inst == (Mcu_LINInstance)MCU_LIN_A)
    {
        /* Configure the LinA clock divider */
        HWREG(DEVCFG_BASE + SYSCTL_O_PERCLKDIVSEL) =
            (HWREG(DEVCFG_BASE + SYSCTL_O_PERCLKDIVSEL) & ~SYSCTL_PERCLKDIVSEL_LINACLKDIV_M) |
            (((uint32)divider << SYSCTL_PERCLKDIVSEL_LINACLKDIV_S) & SYSCTL_PERCLKDIVSEL_LINACLKDIV_M);

        Mcu_PollSyncBusy(SYSCTL_SYNCBUSY_PERCLKDIVSEL);
    }

    if (lin_inst == (Mcu_LINInstance)MCU_LIN_B)
    {
        /* Configure the LinB clock divider */
        HWREG(DEVCFG_BASE + SYSCTL_O_PERCLKDIVSEL) =
            (HWREG(DEVCFG_BASE + SYSCTL_O_PERCLKDIVSEL) & ~SYSCTL_PERCLKDIVSEL_LINBCLKDIV_M) |
            (((uint32)divider << SYSCTL_PERCLKDIVSEL_LINBCLKDIV_S) & SYSCTL_PERCLKDIVSEL_LINBCLKDIV_M);

        Mcu_PollSyncBusy(SYSCTL_SYNCBUSY_PERCLKDIVSEL);
    }
}

/*
 * Design: MCAL-28527
 */
static FUNC(void, MCU_CODE) Mcu_SetCpuTimerClock(const Mcu_CpuTimerClkConfigType* CpuTimerClkCfg)
{
    /* Select Cpu Timer 2 Clock Source */
    HWREGH(CPUSYS_BASE + SYSCTL_O_TMR2CLKCTL) =
        (HWREGH(CPUSYS_BASE + SYSCTL_O_TMR2CLKCTL) & (uint16) ~(SYSCTL_TMR2CLKCTL_TMR2CLKSRCSEL_M)) |
        (((uint16)(CpuTimerClkCfg->Mcu_CpuTimer2ClkSource) << (uint16)SYSCTL_TMR2CLKCTL_TMR2CLKSRCSEL_S) &
         (uint16)SYSCTL_TMR2CLKCTL_TMR2CLKSRCSEL_M);

    Mcu_PollSyncBusy(SYSCTL_SYNCBUSY_CPU2TMR2CTL);

    /* Set Cpu Timer 2 Clock Divider */
    HWREGH(CPUSYS_BASE + SYSCTL_O_TMR2CLKCTL) =
        (HWREGH(CPUSYS_BASE + SYSCTL_O_TMR2CLKCTL) & (uint16) ~(SYSCTL_TMR2CLKCTL_TMR2CLKPRESCALE_M)) |
        ((((uint16)CpuTimerClkCfg->Mcu_CpuTimer2ClkDiv - (uint16)1U) << (uint16)SYSCTL_TMR2CLKCTL_TMR2CLKPRESCALE_S) &
         (uint16)SYSCTL_TMR2CLKCTL_TMR2CLKPRESCALE_M);

    Mcu_PollSyncBusy(SYSCTL_SYNCBUSY_CPU2TMR2CTL);
}

/*
 * Design: MCAL-28528
 */
static FUNC(void, MCU_CODE) Mcu_SetExternalClockOutput(const Mcu_ExternalClkOutConfigType* ExternalClkOutCfg)
{
    if ((boolean)TRUE == ExternalClkOutCfg->Mcu_ExternalClockOut)
    {
        /* Select External Clock Output Source */
        HWREGH(DEVCFG_BASE + SYSCTL_O_CLKSRCCTL3) =
            (HWREGH(DEVCFG_BASE + SYSCTL_O_CLKSRCCTL3) & (uint16) ~(SYSCTL_CLKSRCCTL3_XCLKOUTSEL_M)) |
            (((uint16)(ExternalClkOutCfg->Mcu_ExternalClockOutSource) << (uint16)SYSCTL_CLKSRCCTL3_XCLKOUTSEL_S) &
             (uint16)SYSCTL_CLKSRCCTL3_XCLKOUTSEL_M);

        Mcu_PollSyncBusy(SYSCTL_SYNCBUSY_CLKSRCCTL3);

        /* Set External Clock Output Divider */
        HWREGH(DEVCFG_BASE + SYSCTL_O_XCLKOUTDIVSEL) =
            (HWREGH(DEVCFG_BASE + SYSCTL_O_XCLKOUTDIVSEL) & (uint16) ~(SYSCTL_XCLKOUTDIVSEL_XCLKOUTDIV_M)) |
            (((uint16)(ExternalClkOutCfg->Mcu_ExternalClkOutDiv) << (uint16)SYSCTL_XCLKOUTDIVSEL_XCLKOUTDIV_S) &
             (uint16)SYSCTL_XCLKOUTDIVSEL_XCLKOUTDIV_M);

        Mcu_PollSyncBusy(SYSCTL_SYNCBUSY_XCLKOUTDIVSEL);
    }
}

/*
 * Design: MCAL-28529
 */
static FUNC(void, MCU_CODE) Mcu_SetEthercatClock(const Mcu_EthercatClkConfigType* EthercatClkCfg)
{
    /* Select Ethercat Clock divder and enable/disable flag */
    HWREGH(DEVCFG_BASE + SYSCTL_O_ETHERCATCLKCTL) =
        (uint16)((uint16)((uint16)(HWREGH(DEVCFG_BASE + SYSCTL_O_ETHERCATCLKCTL) &
                                   (uint16) ~(SYSCTL_ETHERCATCLKCTL_PHYCLKEN)) |
                          (uint16)SYSCTL_ETHERCATCLKCTL_ECATDIV_M) |
                 (uint16)((uint16)EthercatClkCfg->Mcu_EthercatClkDiv << (uint16)SYSCTL_ETHERCATCLKCTL_ECATDIV_S)) |
        (uint16)EthercatClkCfg->Mcu_EthercatPhyClkEnable;

    Mcu_PollSyncBusy(SYSCTL_SYNCBUSY_ETHERCATCLKCTL);
}

/*
 * Design: MCAL-28530
 */
static FUNC(void, MCU_CODE) Mcu_SetHsmClock(Mcu_HsmClockDiv HsmClkDiv)
{
    /* Select Hsm Clock divder */
    HWREG(DEVCFG_BASE + SYSCTL_O_HSMCLKDIVSEL) =
        (HWREG(DEVCFG_BASE + SYSCTL_O_HSMCLKDIVSEL) & (uint32)~SYSCTL_HSMCLKDIVSEL_HSMCLKDIV_M) |
        ((uint32)HsmClkDiv << (uint32)SYSCTL_HSMCLKDIVSEL_HSMCLKDIV_S);
}

/*
 * Design: MCAL-28531
 */
static FUNC(void, MCU_CODE) Mcu_SetEpwmClock(Mcu_EPWMClkDivider EpwmClkDiv)
{
    /* Select Epwm Clock divder  */
    HWREGH(DEVCFG_BASE + SYSCTL_O_PERCLKDIVSEL) =
        (HWREGH(DEVCFG_BASE + SYSCTL_O_PERCLKDIVSEL) & (uint16)~SYSCTL_PERCLKDIVSEL_EPWMCLKDIV_M) |
        ((uint16)EpwmClkDiv & (uint16)SYSCTL_PERCLKDIVSEL_EPWMCLKDIV_M);

    Mcu_PollSyncBusy(SYSCTL_SYNCBUSY_PERCLKDIVSEL);
}

/*
 * Design: MCAL-28532
 */
static FUNC(void, MCU_CODE) Mcu_SetEmifClock(Mcu_EMIFClkDivider EmifClkDiv)
{
    /* Select Emif Clock divder  */
    HWREG(DEVCFG_BASE + SYSCTL_O_PERCLKDIVSEL) =
        (HWREG(DEVCFG_BASE + SYSCTL_O_PERCLKDIVSEL) & ~SYSCTL_PERCLKDIVSEL_EMIF1CLKDIV_M) |
        ((uint32)EmifClkDiv << SYSCTL_PERCLKDIVSEL_EMIF1CLKDIV_S);

    Mcu_PollSyncBusy(SYSCTL_SYNCBUSY_PERCLKDIVSEL);
}

/*
 * Design: MCAL-28533
 */
static FUNC(void, MCU_CODE) Mcu_SelectOscSource(Mcu_ClkSourceIdType OscSource)
{
    /* Select the specified source. */
    switch (OscSource)
    {
        case MCU_CLKSRC_OSC2:
            /* Clk Src = INTOSC2 */
            HWREGH(DEVCFG_BASE + SYSCTL_O_CLKSRCCTL1) &= (uint16)~SYSCTL_CLKSRCCTL1_OSCCLKSRCSEL_M;

            Mcu_PollSyncBusy(SYSCTL_SYNCBUSY_CLKSRCCTL1);
            break;

        case MCU_CLKSRC_OSC1:
            /* Clk Src = INTOSC1 */
            HWREGH(DEVCFG_BASE + SYSCTL_O_CLKSRCCTL1) =
                (uint16)(HWREGH(DEVCFG_BASE + SYSCTL_O_CLKSRCCTL1) & (uint16)~SYSCTL_CLKSRCCTL1_OSCCLKSRCSEL_M) |
                (uint16)MCU_CLKSRC_OSC1;

            Mcu_PollSyncBusy(SYSCTL_SYNCBUSY_CLKSRCCTL1);
            break;

        case MCU_CLKSRC_XTAL:
            /* Select XTAL in crystal mode and wait for it to power up */
            Mcu_SelectXTAL();
            break;

        case MCU_CLKSRC_XTAL_SE:
            /* Select XTAL in single-ended mode and wait for it to power up */
            Mcu_SelectXTALSingleEnded();
            break;

        default:
            /* Do nothing. Not a valid oscSource value. */
            break;
    }
}

/*
 * Design: MCAL-28534
 */
static FUNC(void, MCU_CODE) Mcu_SelectXTAL(void)
{
    VAR(uint16, AUTOMATIC) loop_count = (uint16)0U;

    /* Enable XOSC pads initialization and set X1, X2 high */
    HWREGH(DEVCFG_BASE + SYSCTL_O_XTALCR2) |= (uint16)(SYSCTL_XTALCR2_FEN | SYSCTL_XTALCR2_XIF | SYSCTL_XTALCR2_XOF);

    /* Wait for few cycles to allow load capacitors to charge */
    MCU_XTAL_CHARGE_DELAY;

    /* Turn on XTAL and select crystal mode */
    HWREGH(DEVCFG_BASE + SYSCTL_O_XTALCR) &= (uint16)~SYSCTL_XTALCR_OSCOFF;
    HWREGH(DEVCFG_BASE + SYSCTL_O_XTALCR) &= (uint16)~SYSCTL_XTALCR_SE;

    Mcu_PollSyncBusy(SYSCTL_SYNCBUSY_XTALCR);

    /*  Wait for the X1 clock to saturate */
    Mcu_PollX1Counter();

    /* Select XTAL as the oscillator source */
    HWREGH(DEVCFG_BASE + SYSCTL_O_CLKSRCCTL1) =
        ((uint16)(HWREGH(DEVCFG_BASE + SYSCTL_O_CLKSRCCTL1) & ((uint16)~SYSCTL_CLKSRCCTL1_OSCCLKSRCSEL_M)) |
         ((uint16)MCU_CLKSRC_XTAL));

    Mcu_PollSyncBusy(SYSCTL_SYNCBUSY_CLKSRCCTL1);

    /* If a missing clock failure was detected, try waiting for the X1 counter
    to saturate again. Consider modifying this code to add a 10ms timeout */
    /* TI_COVERAGE_GAP_START
     * Gap Type: Branch/Statement/MC-DC
     * Rationale: Unable to simulate mcddetect in test. The `while` loop condition evaluates
     * Mcu_IsMCDClockFailureDetected(), which reads the `MCLKSTS` status bit of the `SYSCTL_O_MCDCR`
     * hardware register. A Missing Clock Detection (MCD) failure can only be triggered by a genuine
     * crystal oscillator failure and cannot be injected in the test environment.
     * Effect on this Unit: The `Mcu_IsMCDClockFailureDetected()` function has been verified by code
     * review to correctly read the `SYSCTL_MCDCR_MCLKSTS` bit, and the recovery sequence inside the loop
     * follows the hardware reference manual procedure. The unit will detect an invalid clock condition and
     * move to a user-defined error handling condition as intended. */
    while (((boolean)TRUE == (boolean)Mcu_IsMCDClockFailureDetected()) && (loop_count < (uint16)4U))
    /* TI_COVERAGE_GAP_STOP */
    {
        /* Clear the MCD failure */
        Mcu_ResetMCD();

        /* Wait for the X1 clock to saturate */
        Mcu_PollX1Counter();

        /*  Select XTAL as the oscillator source */
        HWREGH(DEVCFG_BASE + SYSCTL_O_CLKSRCCTL1) =
            ((uint16)(HWREGH(DEVCFG_BASE + SYSCTL_O_CLKSRCCTL1) & ((uint16)~SYSCTL_CLKSRCCTL1_OSCCLKSRCSEL_M)) |
             ((uint16)MCU_CLKSRC_XTAL));

        Mcu_PollSyncBusy(SYSCTL_SYNCBUSY_CLKSRCCTL1);

        loop_count++;
    }

    /* TI_COVERAGE_GAP_START
     * Gap Type: Branch/Statement
     * Rationale: Unable to simulate mcddetect in test. The `if` block is the final persistent-failure guard: if the
     * crystal still fails to start after four recovery attempts, `MCAL_LIB_EMUSTOP0` halts execution. This condition
     * requires a physically defective or absent crystal oscillator and cannot be simulated in the test environment.
     * Effect on this Unit: The `Mcu_IsMCDClockFailureDetected()` function has been verified by code review to
     * correctly read the `SYSCTL_MCDCR_MCLKSTS` bit. The unit will detect an invalid clock condition and move to a
     * user-defined error handling condition as intended. */
    if ((boolean)TRUE == (boolean)Mcu_IsMCDClockFailureDetected())
    {
        /* If code is stuck here, it means crystal has not started.
        Replace crystal or update code below to take necessary actions if crystal is bad
        Replace the EMUSTOP0 with an appropriate error-handling routine. */
        MCAL_LIB_EMUSTOP0;
    }
    /* TI_COVERAGE_GAP_STOP */
}

/*
 * Design: MCAL-28535
 */
static FUNC(void, MCU_CODE) Mcu_SelectXTALSingleEnded(void)
{
    VAR(uint16, AUTOMATIC) loop_count = (uint16)0U;

    /* Enable XOSC pads initialization and set X1, X2 high */
    HWREGH(DEVCFG_BASE + SYSCTL_O_XTALCR2) |= (uint16)(SYSCTL_XTALCR2_FEN | SYSCTL_XTALCR2_XIF | SYSCTL_XTALCR2_XOF);

    /* Wait for few cycles to allow load capacitors to charge */
    MCU_XTAL_CHARGE_DELAY;

    /* Turn on XTAL and select single ended mode */
    HWREGH(DEVCFG_BASE + SYSCTL_O_XTALCR) &= ((uint16)~SYSCTL_XTALCR_OSCOFF);
    HWREGH(DEVCFG_BASE + SYSCTL_O_XTALCR) |= ((uint16)SYSCTL_XTALCR_SE);

    Mcu_PollSyncBusy(SYSCTL_SYNCBUSY_XTALCR);

    /*  Wait for the X1 clock to saturate */
    Mcu_PollX1Counter();

    /* Select XTAL SE as the oscillator source */
    HWREGH(DEVCFG_BASE + SYSCTL_O_CLKSRCCTL1) =
        ((uint16)(HWREGH(DEVCFG_BASE + SYSCTL_O_CLKSRCCTL1) & ((uint16)~SYSCTL_CLKSRCCTL1_OSCCLKSRCSEL_M)) |
         ((uint16)MCU_CLKSRC_XTAL));

    Mcu_PollSyncBusy(SYSCTL_SYNCBUSY_CLKSRCCTL1);

    /* If a missing clock failure was detected, try waiting for the X1 counter
    to saturate again. Consider modifying this code to add a 10ms timeout */
    /* TI_COVERAGE_GAP_START
     * Gap Type: Branch/Statement/MC-DC
     * Rationale: Unable to simulate mcddetect in test. The `while` loop condition evaluates
     * Mcu_IsMCDClockFailureDetected(), which reads the `MCLKSTS` status bit of the `SYSCTL_O_MCDCR`
     * hardware register. A Missing Clock Detection (MCD) failure can only be triggered by a genuine
     * crystal oscillator failure and cannot be injected in the test environment.
     * Effect on this Unit: The `Mcu_IsMCDClockFailureDetected()` function has been verified by code
     * review to correctly read the `SYSCTL_MCDCR_MCLKSTS` bit, and the recovery sequence inside the loop
     * follows the hardware reference manual procedure. The unit will detect an invalid clock condition and
     * move to a user-defined error handling condition as intended. */
    while (((boolean)TRUE == (boolean)Mcu_IsMCDClockFailureDetected()) && (loop_count < (uint16)4U))
    /* TI_COVERAGE_GAP_STOP */
    {
        /* Clear the MCD failure */
        Mcu_ResetMCD();

        /* Wait for the X1 clock to saturate */
        Mcu_PollX1Counter();

        /*  Select XTAL SE as the oscillator source */
        HWREGH(DEVCFG_BASE + SYSCTL_O_CLKSRCCTL1) =
            ((uint16)(HWREGH(DEVCFG_BASE + SYSCTL_O_CLKSRCCTL1) & ((uint16)~SYSCTL_CLKSRCCTL1_OSCCLKSRCSEL_M)) |
             ((uint16)MCU_CLKSRC_XTAL_SE));

        loop_count++;
    }

    /* TI_COVERAGE_GAP_START
     * Gap Type: Branch/Statement
     * Rationale: Unable to simulate mcddetect in test. The `if` block is the final persistent-failure guard: if the
     * crystal still fails to start after four recovery attempts, `MCAL_LIB_EMUSTOP0` halts execution. This condition
     * requires a physically defective or absent crystal oscillator and cannot be simulated in the test environment.
     * Effect on this Unit: The `Mcu_IsMCDClockFailureDetected()` function has been verified by code review to
     * correctly read the `SYSCTL_MCDCR_MCLKSTS` bit. The unit will detect an invalid clock condition and move to a
     * user-defined error handling condition as intended. */
    if ((boolean)TRUE == (boolean)Mcu_IsMCDClockFailureDetected())
    {
        /* If code is stuck here, it means crystal has not started.
        Replace crystal or update code below to take necessary actions if crystal is bad
        Replace the EMUSTOP0 with an appropriate error-handling routine. */
        MCAL_LIB_EMUSTOP0;
    }
    /* TI_COVERAGE_GAP_STOP */
}

/*
 * Design: MCAL-28538
 */
/* Due to a known hardware issue in this silicon revision, the X1CNT clear
 * operation does not function correctly.
 *
 * Original intended sequence:
 *  - Wait for X1CNT register to saturate (0x7FF)
 *  - Clear X1CNT
 *  - Repeat until saturation is observed multiple times
 * As a workaround, a fixed delay of 1 ms is introduced to allow sufficient crystal power up*/

static FUNC(void, MCU_CODE) Mcu_PollX1Counter(void)
{
    /*
     * Delay for 1 ms while the XTAL powers up
     *
     * 2500 loops, 4 cycles per loop + 11 cycles overhead = 10011 cycles
     */
    McalLib_Delay(MCU_XTAL_WAIT_CNT_1MS);
}

/*
 * Design: MCAL-28539
 */
static FUNC(void, MCU_CODE) Mcu_DeviceEnablePeripherals(Mcu_PeripheralClkRegConfigPtrType PeripheralClkConfigPtr)
{
    /* Turn on the module clock. */
    HWREG(CPUPERCFG_BASE + SYSCTL_O_PCLKCR0)  = PeripheralClkConfigPtr->Mcu_PeripheralClk0Reg;
    HWREG(CPUPERCFG_BASE + SYSCTL_O_PCLKCR1)  = PeripheralClkConfigPtr->Mcu_PeripheralClk1Reg;
    HWREG(CPUPERCFG_BASE + SYSCTL_O_PCLKCR2)  = PeripheralClkConfigPtr->Mcu_PeripheralClk2Reg;
    HWREG(CPUPERCFG_BASE + SYSCTL_O_PCLKCR3)  = PeripheralClkConfigPtr->Mcu_PeripheralClk3Reg;
    HWREG(CPUPERCFG_BASE + SYSCTL_O_PCLKCR4)  = PeripheralClkConfigPtr->Mcu_PeripheralClk4Reg;
    HWREG(CPUPERCFG_BASE + SYSCTL_O_PCLKCR6)  = PeripheralClkConfigPtr->Mcu_PeripheralClk6Reg;
    HWREG(CPUPERCFG_BASE + SYSCTL_O_PCLKCR7)  = PeripheralClkConfigPtr->Mcu_PeripheralClk7Reg;
    HWREG(CPUPERCFG_BASE + SYSCTL_O_PCLKCR8)  = PeripheralClkConfigPtr->Mcu_PeripheralClk8Reg;
    HWREG(CPUPERCFG_BASE + SYSCTL_O_PCLKCR9)  = PeripheralClkConfigPtr->Mcu_PeripheralClk9Reg;
    HWREG(CPUPERCFG_BASE + SYSCTL_O_PCLKCR10) = PeripheralClkConfigPtr->Mcu_PeripheralClk10Reg;
    HWREG(CPUPERCFG_BASE + SYSCTL_O_PCLKCR13) = PeripheralClkConfigPtr->Mcu_PeripheralClk13Reg;
    HWREG(CPUPERCFG_BASE + SYSCTL_O_PCLKCR14) = PeripheralClkConfigPtr->Mcu_PeripheralClk14Reg;
    HWREG(CPUPERCFG_BASE + SYSCTL_O_PCLKCR16) = PeripheralClkConfigPtr->Mcu_PeripheralClk16Reg;
    HWREG(CPUPERCFG_BASE + SYSCTL_O_PCLKCR17) = PeripheralClkConfigPtr->Mcu_PeripheralClk17Reg;
    HWREG(CPUPERCFG_BASE + SYSCTL_O_PCLKCR18) = PeripheralClkConfigPtr->Mcu_PeripheralClk18Reg;
    HWREG(CPUPERCFG_BASE + SYSCTL_O_PCLKCR19) = PeripheralClkConfigPtr->Mcu_PeripheralClk19Reg;
    HWREG(CPUPERCFG_BASE + SYSCTL_O_PCLKCR20) = PeripheralClkConfigPtr->Mcu_PeripheralClk20Reg;
    HWREG(CPUPERCFG_BASE + SYSCTL_O_PCLKCR21) = PeripheralClkConfigPtr->Mcu_PeripheralClk21Reg;
    HWREG(CPUPERCFG_BASE + SYSCTL_O_PCLKCR23) = PeripheralClkConfigPtr->Mcu_PeripheralClk23Reg;
    HWREG(CPUPERCFG_BASE + SYSCTL_O_PCLKCR25) = PeripheralClkConfigPtr->Mcu_PeripheralClk25Reg;
    HWREG(CPUPERCFG_BASE + SYSCTL_O_PCLKCR27) = PeripheralClkConfigPtr->Mcu_PeripheralClk27Reg;
    HWREG(CPUPERCFG_BASE + SYSCTL_O_PCLKCR28) = PeripheralClkConfigPtr->Mcu_PeripheralClk28Reg;
    HWREG(CPUPERCFG_BASE + SYSCTL_O_PCLKCR30) = PeripheralClkConfigPtr->Mcu_PeripheralClk30Reg;
    HWREG(CPUPERCFG_BASE + SYSCTL_O_PCLKCR32) = PeripheralClkConfigPtr->Mcu_PeripheralClk32Reg;
}

static FUNC(void, MCU_CODE) Mcu_DeviceResetPeripherals(Mcu_PeripheralResetRegConfigPtrType PeripheralResetConfigPtr)
{
    /* Reset the peripheral. */
    HWREG(CPUPERCFG_BASE + SYSCTL_O_SOFTPRES0)  = PeripheralResetConfigPtr->Mcu_PeripheralReset0Reg;
    HWREG(CPUPERCFG_BASE + SYSCTL_O_SOFTPRES1)  = PeripheralResetConfigPtr->Mcu_PeripheralReset1Reg;
    HWREG(CPUPERCFG_BASE + SYSCTL_O_SOFTPRES2)  = PeripheralResetConfigPtr->Mcu_PeripheralReset2Reg;
    HWREG(CPUPERCFG_BASE + SYSCTL_O_SOFTPRES3)  = PeripheralResetConfigPtr->Mcu_PeripheralReset3Reg;
    HWREG(CPUPERCFG_BASE + SYSCTL_O_SOFTPRES4)  = PeripheralResetConfigPtr->Mcu_PeripheralReset4Reg;
    HWREG(CPUPERCFG_BASE + SYSCTL_O_SOFTPRES6)  = PeripheralResetConfigPtr->Mcu_PeripheralReset6Reg;
    HWREG(CPUPERCFG_BASE + SYSCTL_O_SOFTPRES7)  = PeripheralResetConfigPtr->Mcu_PeripheralReset7Reg;
    HWREG(CPUPERCFG_BASE + SYSCTL_O_SOFTPRES8)  = PeripheralResetConfigPtr->Mcu_PeripheralReset8Reg;
    HWREG(CPUPERCFG_BASE + SYSCTL_O_SOFTPRES9)  = PeripheralResetConfigPtr->Mcu_PeripheralReset9Reg;
    HWREG(CPUPERCFG_BASE + SYSCTL_O_SOFTPRES10) = PeripheralResetConfigPtr->Mcu_PeripheralReset10Reg;
    HWREG(CPUPERCFG_BASE + SYSCTL_O_SOFTPRES13) = PeripheralResetConfigPtr->Mcu_PeripheralReset13Reg;
    HWREG(CPUPERCFG_BASE + SYSCTL_O_SOFTPRES14) = PeripheralResetConfigPtr->Mcu_PeripheralReset14Reg;
    HWREG(CPUPERCFG_BASE + SYSCTL_O_SOFTPRES16) = PeripheralResetConfigPtr->Mcu_PeripheralReset16Reg;
    HWREG(CPUPERCFG_BASE + SYSCTL_O_SOFTPRES17) = PeripheralResetConfigPtr->Mcu_PeripheralReset17Reg;
    HWREG(CPUPERCFG_BASE + SYSCTL_O_SOFTPRES18) = PeripheralResetConfigPtr->Mcu_PeripheralReset18Reg;
    HWREG(CPUPERCFG_BASE + SYSCTL_O_SOFTPRES19) = PeripheralResetConfigPtr->Mcu_PeripheralReset19Reg;
    HWREG(CPUPERCFG_BASE + SYSCTL_O_SOFTPRES20) = PeripheralResetConfigPtr->Mcu_PeripheralReset20Reg;
    HWREG(CPUPERCFG_BASE + SYSCTL_O_SOFTPRES21) = PeripheralResetConfigPtr->Mcu_PeripheralReset21Reg;
    HWREG(CPUPERCFG_BASE + SYSCTL_O_SOFTPRES23) = PeripheralResetConfigPtr->Mcu_PeripheralReset23Reg;
    HWREG(CPUPERCFG_BASE + SYSCTL_O_SOFTPRES25) = PeripheralResetConfigPtr->Mcu_PeripheralReset25Reg;
    HWREG(CPUPERCFG_BASE + SYSCTL_O_SOFTPRES27) = PeripheralResetConfigPtr->Mcu_PeripheralReset27Reg;
    HWREG(CPUPERCFG_BASE + SYSCTL_O_SOFTPRES28) = PeripheralResetConfigPtr->Mcu_PeripheralReset28Reg;
    HWREG(CPUPERCFG_BASE + SYSCTL_O_SOFTPRES30) = PeripheralResetConfigPtr->Mcu_PeripheralReset30Reg;
    HWREG(CPUPERCFG_BASE + SYSCTL_O_SOFTPRES32) = PeripheralResetConfigPtr->Mcu_PeripheralReset32Reg;
}

static FUNC(void, MCU_CODE) Mcu_DeviceResetAllPeripherals(void)
{
    /* Reset all peripherals. */
    HWREG(CPUPERCFG_BASE + SYSCTL_O_SOFTPRES0)  = (uint32)0xFFFFFFFFU;
    HWREG(CPUPERCFG_BASE + SYSCTL_O_SOFTPRES1)  = (uint32)0xFFFFFFFFU;
    HWREG(CPUPERCFG_BASE + SYSCTL_O_SOFTPRES2)  = (uint32)0xFFFFFFFFU;
    HWREG(CPUPERCFG_BASE + SYSCTL_O_SOFTPRES3)  = (uint32)0xFFFFFFFFU;
    HWREG(CPUPERCFG_BASE + SYSCTL_O_SOFTPRES4)  = (uint32)0xFFFFFFFFU;
    HWREG(CPUPERCFG_BASE + SYSCTL_O_SOFTPRES6)  = (uint32)0xFFFFFFFFU;
    HWREG(CPUPERCFG_BASE + SYSCTL_O_SOFTPRES7)  = (uint32)0xFFFFFFFFU;
    HWREG(CPUPERCFG_BASE + SYSCTL_O_SOFTPRES8)  = (uint32)0xFFFFFFFFU;
    HWREG(CPUPERCFG_BASE + SYSCTL_O_SOFTPRES9)  = (uint32)0xFFFFFFFFU;
    HWREG(CPUPERCFG_BASE + SYSCTL_O_SOFTPRES10) = (uint32)0xFFFFFFFFU;
    HWREG(CPUPERCFG_BASE + SYSCTL_O_SOFTPRES13) = (uint32)0xFFFFFFFFU;
    HWREG(CPUPERCFG_BASE + SYSCTL_O_SOFTPRES14) = (uint32)0xFFFFFFFFU;
    HWREG(CPUPERCFG_BASE + SYSCTL_O_SOFTPRES16) = (uint32)0xFFFFFFFFU;
    HWREG(CPUPERCFG_BASE + SYSCTL_O_SOFTPRES17) = (uint32)0xFFFFFFFFU;
    HWREG(CPUPERCFG_BASE + SYSCTL_O_SOFTPRES18) = (uint32)0xFFFFFFFFU;
    HWREG(CPUPERCFG_BASE + SYSCTL_O_SOFTPRES19) = (uint32)0xFFFFFFFFU;
    HWREG(CPUPERCFG_BASE + SYSCTL_O_SOFTPRES20) = (uint32)0xFFFFFFFFU;
    HWREG(CPUPERCFG_BASE + SYSCTL_O_SOFTPRES21) = (uint32)0xFFFFFFFFU;
    HWREG(CPUPERCFG_BASE + SYSCTL_O_SOFTPRES23) = (uint32)0xFFFFFFFFU;
    HWREG(CPUPERCFG_BASE + SYSCTL_O_SOFTPRES25) = (uint32)0xFFFFFFFFU;
    HWREG(CPUPERCFG_BASE + SYSCTL_O_SOFTPRES27) = (uint32)0xFFFFFFFFU;
    HWREG(CPUPERCFG_BASE + SYSCTL_O_SOFTPRES28) = (uint32)0xFFFFFFFFU;
    HWREG(CPUPERCFG_BASE + SYSCTL_O_SOFTPRES30) = (uint32)0xFFFFFFFFU;
    HWREG(CPUPERCFG_BASE + SYSCTL_O_SOFTPRES32) = (uint32)0xFFFFFFFFU;
}

#if (STD_ON == MCU_CFG_DEV_ERROR_DETECT)
/*
 * Design: MCAL-28540
 */
static FUNC(boolean, MCU_CODE) Mcu_XtalFreqRangeCheck(Mcu_ClockConfigPtrType ClockConfigPtr)
{
    VAR(boolean, AUTOMATIC) status = FALSE;

    /* CLK SRC = XTAL    and XTAL    MAX Freq Range : 20 MHz  */
    /* CLK SRC = XTAL_SE and XTAL_SE MAX Freq Range : 25 MHz  */
    if ((((MCU_CLKSRC_XTAL == ClockConfigPtr->Mcu_ClockSourceId) &&
          ((MCU_EXTCLKFREQ_XTAL_MIN > ClockConfigPtr->Mcu_ExternalClkFreq) ||
           (MCU_EXTCLKFREQ_XTAL_MAX < ClockConfigPtr->Mcu_ExternalClkFreq))) ||
         ((MCU_CLKSRC_XTAL_SE == ClockConfigPtr->Mcu_ClockSourceId) &&
          ((MCU_EXTCLKFREQ_XTAL_SE_MIN > ClockConfigPtr->Mcu_ExternalClkFreq) ||
           (MCU_EXTCLKFREQ_XTAL_SE_MAX < ClockConfigPtr->Mcu_ExternalClkFreq)))))
    {
        /* Invalid Parameters */
        status = TRUE;
    }
    return status;
}

/*
 * Design: MCAL-28541
 */
static FUNC(boolean, MCU_CODE) Mcu_PllSettingsRangeCheck(Mcu_ClockConfigPtrType ClockConfigPtr)
{
    VAR(boolean, AUTOMATIC) status = FALSE;

#if (STD_OFF == MCU_CFG_NO_PLL)
    /* Check the PLL settings */
    /* Note: MCU_PLLINTMULT_MAX check is not needed as Mcu_PllIntMult is uint8 type (max value 255U) */
    if ((MCU_PLLREFDIV_MAX < ClockConfigPtr->Mcu_PllRefDiv) || /* Reference Divider Max Range: 32U */
        (MCU_PLLOUTDIV_MAX < ClockConfigPtr->Mcu_PllOutDiv))   /* Output Divider Max Range: 32U */
    {
        /* Invalid Parameters */
        status = TRUE;
    }
#endif /*MCU_CFG_NO_PLL*/

    return status;
}

/*
 * Design: MCAL-28542
 */
static FUNC(boolean, MCU_CODE) Mcu_DerivedClockFreqRangeCheck(const Mcu_CalClkValueType* CalClockPtr)
{
    VAR(boolean, AUTOMATIC) status = FALSE;

#if (STD_OFF == MCU_CFG_NO_PLL)
    if (((MCU_PLLINTCLK_MIN > CalClockPtr->pll_int_clk) ||
         (MCU_PLLINTCLK_MAX < CalClockPtr->pll_int_clk)) || /* Internal clock range: 2-25 MHz */
        ((MCU_PLLVCOCLK_MIN > CalClockPtr->pll_vco_clk) ||
         (MCU_PLLVCOCLK_MAX < CalClockPtr->pll_vco_clk)) || /* Vco clock range: 220-600 MHz */
        ((MCU_PLLRAWCLK_MIN > CalClockPtr->pll_raw_clk) ||
         (MCU_PLLRAWCLK_MAX < CalClockPtr->pll_raw_clk))) /* PLL Raw clock range: 6-400 MHz */
    {
        /* Invalid Parameters */
        status = TRUE;
    }
#endif /*MCU_CFG_NO_PLL*/

    /* Check Freq ranges */
    if (((MCU_SYSCLK_MIN > CalClockPtr->sys_clk) ||
         (MCU_SYSCLK_MAX < CalClockPtr->sys_clk))) /* System clock range: 2-200 MHz */
    {
        /* Invalid Parameters */
        status = TRUE;
    }

    return status;
}
#endif /*MCU_CFG_DEV_ERROR_DETECT*/

/*
 * Design: MCAL-35337
 */
#if (STD_ON == MCU_CFG_INIT_CLOCK_API)
FUNC(void, MCU_CODE) Mcu_CalculateClocks(Mcu_ClockConfigPtrType ClockConfigPtr, Mcu_CalClkValueType* CalClockValue)
{
    /* Get Clock Source Frequency from Internal Osciallator */
    if ((MCU_CLKSRC_OSC2 == ClockConfigPtr->Mcu_ClockSourceId) ||
        (MCU_CLKSRC_OSC1 == ClockConfigPtr->Mcu_ClockSourceId))
    {
        CalClockValue->input_clock = MCU_OSC_CLK_FREQ; /* 10 MHz */
    }
    else
    {
        /* Get Clock Source Frequency from External Oscillator 20 or 25 MHz */
        CalClockValue->input_clock = ClockConfigPtr->Mcu_ExternalClkFreq;
    }

#if (STD_OFF == MCU_CFG_NO_PLL)
    /* Get Internal Clock = (Osc clock / Reference Divider) */
    CalClockValue->pll_int_clk =
        (CalClockValue->input_clock / (uint32)(ClockConfigPtr->Mcu_PllRefDiv)); /* ex: Internal Clock = (10MHz / 1) */

    /* Get Vco Clock = (Internal clock / Integer Multipler) */
    CalClockValue->pll_vco_clk =
        (CalClockValue->pll_int_clk * (uint32)(ClockConfigPtr->Mcu_PllIntMult)); /* ex: Vco Clock  = (10MHz * 40) */

    /* Get Pll RAW Clock = (Vco clock / Output Divider) */
    CalClockValue->pll_raw_clk =
        (CalClockValue->pll_vco_clk / (uint32)(ClockConfigPtr->Mcu_PllOutDiv)); /* ex: Pll Raw Clock  = (400 MHz / 2) */
#else
    CalClockValue->pll_raw_clk = CalClockValue->input_clock;
#endif /*MCU_CFG_NO_PLL*/

    /* System clock = (Pll Raw clock / Sys clock divider )*/
    CalClockValue->sys_clk =
        (CalClockValue->pll_raw_clk / (uint32)(ClockConfigPtr->Mcu_SysClkDiv)); /* ex: System Clock  = (200 MHz / 1) */
}
#endif

/*********************************************************************************************************************
 *  Local Functions Definition
 *********************************************************************************************************************/
/*
 * Design: MCAL-28543
 */
LOCAL_INLINE FUNC(boolean, MCU_CODE) Mcu_IsMCDClockFailureDetected(void)
{
    /* Check the status bit to determine failure */
    return ((HWREGH(DEVCFG_BASE + SYSCTL_O_MCDCR) & (uint16)SYSCTL_MCDCR_MCLKSTS) != (uint16)0U);
}

/*
 * Design: MCAL-28544
 */
LOCAL_INLINE FUNC(void, MCU_CODE) Mcu_ResetMCD(void)
{
    /* reset missing clock detection control register */
    HWREGH(DEVCFG_BASE + SYSCTL_O_MCDCR) |= (uint16)SYSCTL_MCDCR_MCLKCLR;
}

/*
 * Design: MCAL-28545
 */
LOCAL_INLINE FUNC(void, MCU_CODE) Mcu_SetPLLSysClk(uint16 divider)
{
    HWREGH(DEVCFG_BASE + SYSCTL_O_SYSCLKDIVSEL) = divider;
}

/*
 * Design: MCAL-28546
 */
LOCAL_INLINE FUNC(void, MCU_CODE) Mcu_EnterIdleMode(void)
{
    /* Configure the device to go into IDLE mode when IDLE is executed. */
    HWREG(CPUSYS_BASE + SYSCTL_O_LPMCR) =
        (HWREG(CPUSYS_BASE + SYSCTL_O_LPMCR) & ~(uint32)SYSCTL_LPMCR_LPM_M) | MCU_LPM_IDLE;

    /* IDLE Instruction for putting processor into a low-power mode */
    MCAL_LIB_IDLE;
}

/*
 * Design: MCAL-28547
 */
LOCAL_INLINE FUNC(void, MCU_CODE) Mcu_EnterStandbyMode(void)
{
    /* Configure the device to go into STANDBY mode when IDLE is executed. */
    HWREG(CPUSYS_BASE + SYSCTL_O_LPMCR) =
        (HWREG(CPUSYS_BASE + SYSCTL_O_LPMCR) & ~(uint32)SYSCTL_LPMCR_LPM_M) | MCU_LPM_STANDBY;

    /* IDLE Instruction for putting processor into a low-power mode */
    MCAL_LIB_IDLE;
}

/*
 * Design: MCAL-28548
 */
LOCAL_INLINE FUNC(void, MCU_CODE) Mcu_SetStandbyQualificationPeriod(uint16 cycles)
{
    /* Set the standby qualification period */
    HWREGH(CPUSYS_BASE + SYSCTL_O_LPMCR) = (HWREGH(CPUSYS_BASE + SYSCTL_O_LPMCR) & (uint16)~SYSCTL_LPMCR_QUALSTDBY_M) |
                                           (uint16)((cycles - (uint16)2U) << SYSCTL_LPMCR_QUALSTDBY_S);
}

/*
 * Design: MCAL-28549
 */
LOCAL_INLINE FUNC(void, MCU_CODE) Mcu_EnableWatchdogStandbyWakeup(void)
{
    /* Set the bit enables the watchdog to wake up the device from STANDBY. */
    HWREGH(CPUSYS_BASE + SYSCTL_O_LPMCR) |= (uint16)SYSCTL_LPMCR_WDINTE;
}

/*
 * Design: MCAL-28550
 */
LOCAL_INLINE FUNC(void, MCU_CODE) Mcu_DisableWatchdogStandbyWakeup(void)
{
    /* Clear the bit enables the watchdog to wake up the device from STANDBY.*/
    HWREGH(CPUSYS_BASE + SYSCTL_O_LPMCR) &= (uint16)~SYSCTL_LPMCR_WDINTE;
}

LOCAL_INLINE FUNC(void, MCU_CODE) Mcu_PollSyncBusy(uint32 mask)
{
    VAR(uint32, AUTOMATIC) timeoutCnt = (uint32)0U;

    /* Wait for BUSY bit to clear */
    while ((HWREG(DEVCFG_BASE + SYSCTL_O_SYNCBUSY) & mask) == mask)
    {
        if (timeoutCnt >= SYSCTL_SYNCBUSY_TIMEOUT_CYCLES)
        {
            break;
        }

        timeoutCnt++;
    }
}

#define MCU_STOP_SEC_CODE
#include "Mcu_MemMap.h"

/*********************************************************************************************************************
 *  External Functions Definition
 *********************************************************************************************************************/

/*********************************************************************************************************************
 *  End of File: Mcu_Priv.c
 *********************************************************************************************************************/

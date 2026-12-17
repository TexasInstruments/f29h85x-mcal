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
 *  File:       Cdd_Cmpss_Priv.h
 *  Generator:  None
 *
 *  Description:  Private header for the CDD CMPSS driver.
 *                Contains hardware-layer constants derived from hw_cmpss.h bitmasks,
 *                and prototypes for all Priv_ functions implemented in Cdd_Cmpss_Priv.c.
 *                Not part of the public API - included only by Cdd_Cmpss.c and Cdd_Cmpss_Priv.c.
 *********************************************************************************************************************/

#ifndef CDD_CMPSS_PRIV_H
#define CDD_CMPSS_PRIV_H

#ifdef __cplusplus
extern "C" {
#endif

/*********************************************************************************************************************
 * Header Files
 *********************************************************************************************************************/
#include "Cdd_Cmpss.h"
#include "hw_cmpss.h"
#include "hw_types.h"
#include "hw_memmap.h"
#if (STD_ON == CDD_CMPSS_DEV_ERROR_DETECT)
#include "Det.h"
#endif

/*********************************************************************************************************************
 * Version Check (if required)
 *********************************************************************************************************************/

/*********************************************************************************************************************
 * Exported Preprocessor #define Constants
 *********************************************************************************************************************/

/** \brief Maximum 12-bit DAC value (derived from DACHVALS register mask) */
#define CDD_CMPSS_DAC_VALUE_MAX (CMPSS_DACHVALS_DACVAL_M)

/** \brief Maximum 13-bit ramp delay value (derived from RAMPHDLYS register mask) */
#define CDD_CMPSS_RAMP_DELAY_MAX (CMPSS_RAMPHDLYS_DELAY_M)

/** \brief Maximum ramp clock divider value (4-bit field, derived from RAMPHCTLS mask) */
#define CDD_CMPSS_RAMP_CLKDIV_MAX (CMPSS_RAMPHCTLS_RAMPCLKDIV_M)

/** \brief Maximum filter sample window register value (6-bit field in CTRIPHFILCTL) */
#define CDD_CMPSS_FILTER_SAMPWIN_MAX ((uint8)((uint8)(CMPSS_CTRIPHFILCTL_SAMPWIN_M >> CMPSS_CTRIPHFILCTL_SAMPWIN_S)))

/** \brief Maximum filter threshold register value (6-bit field in CTRIPHFILCTL) */
#define CDD_CMPSS_FILTER_THRESH_MAX ((uint8)((uint8)(CMPSS_CTRIPHFILCTL_THRESH_M >> CMPSS_CTRIPHFILCTL_THRESH_S)))

/** \brief Scaling factor that converts the majority-vote requirement Thresh > SampWin/2 into the
 *   integer comparison (Thresh * CDD_CMPSS_FILTER_THRESH_MULTIPLIER) > SampWin, avoiding a division.
 *   When DET is enabled, a configuration is rejected when (Thresh * CDD_CMPSS_FILTER_THRESH_MULTIPLIER)
 *   <= SampWin (equality is also invalid because the TRM requires a strict inequality) or when
 *   Thresh > SampWin.
 *   The all-zero setting (Thresh == 0 and SampWin == 0) is the filter bypass and is accepted. */
#define CDD_CMPSS_FILTER_THRESH_MULTIPLIER (2U)

/** \brief Maximum 8-bit upper filter prescale value (from CTRIPHFILCLKCTL2) */
#define CDD_CMPSS_FILTER_PRESCALE_UPPER_MAX (CMPSS_CTRIPHFILCLKCTL2_CLKPRESCALEU_M)

/** \brief Maximum 24-bit combined filter clock prescale value */
#define CDD_CMPSS_FILTER_CLK_PRESCALE_MAX (0x00FFFFFFUL)

/** \brief Mask for the lower 16 bits of the combined 24-bit filter clock prescale value, written to
 *   CTRIPxFILCLKCTL. */
#define CDD_CMPSS_CLKPRESCALE_LOWER16_M (0xFFFFU)

/** \brief Right-shift amount to isolate the upper 8 bits of the combined 24-bit filter clock
 *   prescale value before writing to CTRIPxFILCLKCTL2. */
#define CDD_CMPSS_CLKPRESCALE_UPPER16_SHIFT (16U)

/** \brief Maximum filter input select value (3-bit field) */
#define CDD_CMPSS_FILTER_INPUT_MAX (7U)

/** \brief Highest FiltInSel value confirmed to have a physical Input Xbar route on this device
 *   family (0=internal comparator output, 1=EXT_FILTIN_H/L via Input Xbar). Values 2 through
 *   CDD_CMPSS_FILTER_INPUT_MAX are defined by the CMPSS register field's bit width but have no
 *   known crossbar route on F29H85x/F29P58x/F29P32x. */
#define CDD_CMPSS_FILTER_INPUT_SUPPORTED_MAX (1U)

/** \brief Maximum hysteresis level (0=none, 1=1x, ..., 4=4x; values 5-15 are undefined) */
#define CDD_CMPSS_HYS_LEVEL_MAX (4U)

/*********************************************************************************************************************
 * Exported Preprocessor #define Macros
 *********************************************************************************************************************/

/** \brief Decode the 4-bit RAMPSOURCE/BLANKSOURCE register field from a device-scoped
 *   Cdd_Cmpss_EpwmSourceType value. The enum's ordinal is 0-indexed by physical EPWM number
 *   (0=EPWM1, ...); the register field only spans EPWM1-16 within whichever group
 *   CDD_CMPSS_EPWM_SOURCE_TO_USEL selects, hence the modulo. */
#define CDD_CMPSS_EPWM_SOURCE_TO_REGVAL(src) ((uint8)(((uint32)(src)) % 16U))

/** \brief Decode the RAMPSOURCEUSEL/BLANKSOURCEUSEL group-select bit from a device-scoped
 *   Cdd_Cmpss_EpwmSourceType value: FALSE selects EPWM1-16, TRUE selects EPWM17-32. */
#define CDD_CMPSS_EPWM_SOURCE_TO_USEL(src) ((((uint32)(src)) >= 16U) ? TRUE : FALSE)

/*********************************************************************************************************************
 * Exported Type Declarations
 *********************************************************************************************************************/

/*********************************************************************************************************************
 * Exported Object Declarations
 *********************************************************************************************************************/

/*********************************************************************************************************************
 *  Exported Function Prototypes
 *********************************************************************************************************************/

/** \brief Perform the complete hardware initialisation sequence for one CMPSS instance.
 *
 *  Order of operations: clear COMPDACE, configure comp/hys/DAC/ramp shadows, initialise
 *  filters, then write CTRIP routing.  Does NOT call WriteLock - caller does that via
 *  ApplyLock().
 *
 *  \param[in] InstCfg  Pointer to the per-instance configuration.
 *  \pre None
 *  \post None
 *  \return None
 *  \retval None
 *********************************************************************************************************************/
FUNC(void, CDD_CMPSS_CODE)
Cdd_Cmpss_Priv_InitHwInstance(P2CONST(Cdd_Cmpss_HwInstanceCfgType, AUTOMATIC, CDD_CMPSS_CONST) InstCfg);

/** \brief RMW COMPCTL routing bits (CTRIPHSEL/CTRIPOUTHSEL or CTRIPLSEL/CTRIPOUTLSEL) for one side.
 *
 *  \param[in] BaseAddr  CMPSS instance base address.
 *  \param[in] Side      CDD_CMPSS_SIDE_HIGH or CDD_CMPSS_SIDE_LOW.
 *  \param[in] Cfg       Pointer to output routing configuration.
 *  \pre None
 *  \post None
 *  \return None
 *  \retval None
 *********************************************************************************************************************/
FUNC(void, CDD_CMPSS_CODE)
Cdd_Cmpss_Priv_WriteCompOutputs(VAR(uint32, AUTOMATIC) BaseAddr, VAR(Cdd_Cmpss_CompSideType, AUTOMATIC) Side,
                                P2CONST(Cdd_Cmpss_CompOutputCfgType, AUTOMATIC, CDD_CMPSS_CONST) Cfg);

/** \brief RMW COMPCTL source/invert/async bits for one comparator side.
 *
 *  \param[in] BaseAddr  CMPSS instance base address.
 *  \param[in] Side      CDD_CMPSS_SIDE_HIGH or CDD_CMPSS_SIDE_LOW.
 *  \param[in] CompCfg   Pointer to single-side comparator configuration.
 *  \pre None
 *  \post None
 *  \return None
 *  \retval None
 *********************************************************************************************************************/
FUNC(void, CDD_CMPSS_CODE)
Cdd_Cmpss_Priv_RMWCompSide(VAR(uint32, AUTOMATIC) BaseAddr, VAR(Cdd_Cmpss_CompSideType, AUTOMATIC) Side,
                           P2CONST(Cdd_Cmpss_CompCfgType, AUTOMATIC, CDD_CMPSS_CONST) CompCfg);

/** \brief Write the comparator hysteresis level (COMPHYSCTL[3:0]) for the instance.
 *
 *  \param[in] BaseAddr  CMPSS instance base address.
 *  \param[in] Level     Hysteresis level (CDD_CMPSS_HYS_NONE through CDD_CMPSS_HYS_4X).
 *  \pre None
 *  \post None
 *  \return None
 *  \retval None
 *********************************************************************************************************************/
FUNC(void, CDD_CMPSS_CODE)
Cdd_Cmpss_Priv_WriteHysteresis(VAR(uint32, AUTOMATIC) BaseAddr, VAR(Cdd_Cmpss_HysLevelType, AUTOMATIC) Level);

/** \brief RMW DAC source bit in COMPDACHCTL or COMPDACLCTL for one side.
 *
 *  \param[in] BaseAddr  CMPSS instance base address.
 *  \param[in] Side      CDD_CMPSS_SIDE_HIGH or CDD_CMPSS_SIDE_LOW.
 *  \param[in] DacCfg    Pointer to single-side DAC configuration.
 *  \pre None
 *  \post None
 *  \return None
 *  \retval None
 *********************************************************************************************************************/
FUNC(void, CDD_CMPSS_CODE)
Cdd_Cmpss_Priv_RMWDacCtl(VAR(uint32, AUTOMATIC) BaseAddr, VAR(Cdd_Cmpss_CompSideType, AUTOMATIC) Side,
                         P2CONST(Cdd_Cmpss_SingleDacCfgType, AUTOMATIC, CDD_CMPSS_CONST) DacCfg);

/** \brief Build and write the High DAC control and value registers.
 *
 *  Writes COMPDACHCTL (DAC source, ramp source/dir/load, DacRef, SwLoadSel, FreeSoft, blanking),
 *  COMPDACHCTL2 (DE, blanking/ramp upper group, xtrig), DACHVALS, DACHVALS2.
 *  Does NOT set COMPDACE.
 *
 *  \param[in] BaseAddr  CMPSS instance base address.
 *  \param[in] InstCfg   Pointer to the per-instance configuration.
 *  \pre None
 *  \post None
 *  \return None
 *  \retval None
 *********************************************************************************************************************/
FUNC(void, CDD_CMPSS_CODE)
Cdd_Cmpss_Priv_WriteHighDacRegs(VAR(uint32, AUTOMATIC) BaseAddr,
                                P2CONST(Cdd_Cmpss_HwInstanceCfgType, AUTOMATIC, CDD_CMPSS_CONST) InstCfg);

/** \brief Build and write the Low DAC control and value registers.
 *
 *  Writes COMPDACLCTL (DAC source, ramp source/dir/load, blanking),
 *  COMPDACLCTL2 (blanking/ramp upper group), DACLVALS, DACLVALS2.
 *  Note: Low DAC has no SELREF or SWLOADSEL bits; no FREESOFT.
 *
 *  \param[in] BaseAddr    CMPSS instance base address.
 *  \param[in] DacCfg      Pointer to Low single-side DAC configuration.
 *  \param[in] BlankCfg    Pointer to Low single-side blanking configuration.
 *  \param[in] LowRampCfg  Pointer to Low ramp configuration.
 *  \pre None
 *  \post None
 *  \return None
 *  \retval None
 *********************************************************************************************************************/
FUNC(void, CDD_CMPSS_CODE)
Cdd_Cmpss_Priv_WriteLowDacRegs(VAR(uint32, AUTOMATIC) BaseAddr,
                               P2CONST(Cdd_Cmpss_SingleDacCfgType, AUTOMATIC, CDD_CMPSS_CONST) DacCfg,
                               P2CONST(Cdd_Cmpss_SingleBlankCfgType, AUTOMATIC, CDD_CMPSS_CONST) BlankCfg,
                               P2CONST(Cdd_Cmpss_RampCfgType, AUTOMATIC, CDD_CMPSS_CONST) LowRampCfg);

/** \brief Write all four ramp shadow registers for one side.
 *
 *  High side: RAMPHREFS, RAMPHSTEPVALS, RAMPHCTLS, RAMPHDLYS.
 *  Low  side: RAMPLREFS, RAMPLSTEPVALS, RAMPLCTLS, RAMPLDLYS.
 *
 *  \param[in] BaseAddr  CMPSS instance base address.
 *  \param[in] Side      CDD_CMPSS_SIDE_HIGH or CDD_CMPSS_SIDE_LOW.
 *  \param[in] Params    Pointer to ramp shadow parameters (RefVal/StepVal/ClkDiv/Delay).
 *  \pre None
 *  \post None
 *  \return None
 *  \retval None
 *********************************************************************************************************************/
FUNC(void, CDD_CMPSS_CODE)
Cdd_Cmpss_Priv_WriteRampShadow(VAR(uint32, AUTOMATIC) BaseAddr, VAR(Cdd_Cmpss_CompSideType, AUTOMATIC) Side,
                               P2CONST(Cdd_Cmpss_RampShadowParamsType, AUTOMATIC, CDD_CMPSS_CONST) Params);

/** \brief Write filter FILTINSEL, SAMPWIN, THRESH and clock prescale registers (no FILINIT).
 *
 *  Does NOT set FILINIT - caller must call Cdd_Cmpss_Priv_TriggerFilterInit() after this function.
 *
 *  \param[in] BaseAddr   CMPSS instance base address.
 *  \param[in] Side       CDD_CMPSS_SIDE_HIGH or CDD_CMPSS_SIDE_LOW.
 *  \param[in] FilterCfg  Pointer to filter configuration.
 *  \pre None
 *  \post None
 *  \return None
 *  \retval None
 *********************************************************************************************************************/
FUNC(void, CDD_CMPSS_CODE)
Cdd_Cmpss_Priv_WriteFilterParams(VAR(uint32, AUTOMATIC) BaseAddr, VAR(Cdd_Cmpss_CompSideType, AUTOMATIC) Side,
                                 P2CONST(Cdd_Cmpss_FilterCfgType, AUTOMATIC, CDD_CMPSS_CONST) FilterCfg);

/** \brief Set FILINIT W1S and clear the associated latch.
 *
 *  \param[in] BaseAddr  CMPSS instance base address.
 *  \param[in] Side      CDD_CMPSS_SIDE_HIGH or CDD_CMPSS_SIDE_LOW.
 *  \pre None
 *  \post None
 *  \return None
 *  \retval None
 *********************************************************************************************************************/
FUNC(void, CDD_CMPSS_CODE)
Cdd_Cmpss_Priv_TriggerFilterInit(VAR(uint32, AUTOMATIC) BaseAddr, VAR(Cdd_Cmpss_CompSideType, AUTOMATIC) Side);

/** \brief Validate filter configuration parameters.
 *
 *  Checks: FiltInSel <= CDD_CMPSS_FILTER_INPUT_SUPPORTED_MAX, SampWin <= CDD_CMPSS_FILTER_SAMPWIN_MAX,
 *          Thresh <= CDD_CMPSS_FILTER_THRESH_MAX, SampWin/2 < Thresh <= SampWin (Thresh == SampWin == 0
 *          is the filter bypass and is accepted),
 *          ClkPrescale <= CDD_CMPSS_FILTER_CLK_PRESCALE_MAX.
 *
 *  \param[in] FilterCfg  Pointer to filter configuration to validate.
 *  \pre None
 *  \post None
 *  \return E_OK if all checks pass, E_NOT_OK if any check fails.
 *  \retval E_OK     All filter configuration parameters are within range.
 *  \retval E_NOT_OK At least one filter configuration parameter is out of range.
 *********************************************************************************************************************/
FUNC(Std_ReturnType, CDD_CMPSS_CODE)
Cdd_Cmpss_Priv_ValidateFilterCfg(P2CONST(Cdd_Cmpss_FilterCfgType, AUTOMATIC, CDD_CMPSS_CONST) FilterCfg);

/** \brief Validate ramp configuration parameters.
 *
 *  Checks: Delay <= CDD_CMPSS_RAMP_DELAY_MAX, ClkDiv <= CDD_CMPSS_RAMP_CLKDIV_MAX. Source is not
 *          checked here - it is a device-scoped Cdd_Cmpss_EpwmSourceType enum, same as Dir.
 *
 *  \param[in] RampCfg    Pointer to ramp configuration to validate.
 *  \pre None
 *  \post None
 *  \return E_OK if all checks pass, E_NOT_OK if any check fails.
 *  \retval E_OK     All ramp configuration parameters are within range.
 *  \retval E_NOT_OK At least one ramp configuration parameter is out of range.
 *********************************************************************************************************************/
FUNC(Std_ReturnType, CDD_CMPSS_CODE)
Cdd_Cmpss_Priv_ValidateRampCfg(P2CONST(Cdd_Cmpss_RampCfgType, AUTOMATIC, CDD_CMPSS_CONST) RampCfg);

/** \brief Validate DAC configuration parameters.
 *
 *  Checks: InitValue <= CDD_CMPSS_DAC_VALUE_MAX, InitValueDE <= CDD_CMPSS_DAC_VALUE_MAX.
 *
 *  \param[in] DacCfg     Pointer to DAC configuration to validate.
 *  \pre None
 *  \post None
 *  \return E_OK if all checks pass, E_NOT_OK if any check fails.
 *  \retval E_OK     All DAC configuration parameters are within range.
 *  \retval E_NOT_OK At least one DAC configuration parameter is out of range.
 *********************************************************************************************************************/
FUNC(Std_ReturnType, CDD_CMPSS_CODE)
Cdd_Cmpss_Priv_ValidateDacCfg(P2CONST(Cdd_Cmpss_SingleDacCfgType, AUTOMATIC, CDD_CMPSS_CONST) DacCfg);

/** \brief Cross-check ramp direction (RAMPDIR) against comparator invert (COMPXINV) for one side.
 *
 *  Ramp decrement mode requires RAMPDIR=0 AND COMPXINV=0; ramp increment mode requires
 *  RAMPDIR=1 AND COMPXINV=1. A mismatch is silently wrong hardware behaviour (the trip
 *  fires at the wrong point in the ramp cycle) with no hardware error indication, so this is
 *  enforced in software via a DET cross-check; the driver does not auto-set COMPXINV.
 *
 *  Called from Cdd_Cmpss_ConfigRamp() (Cdd_Cmpss.c), where Invert is read from the live
 *  COMPCTL register via Cdd_Cmpss_Priv_ReadCompInvert() - nothing has been written yet by
 *  that call.
 *
 *  \param[in] Dir        Requested/configured ramp direction for this side.
 *  \param[in] Invert     Current (or configured) comparator invert state for the same side.
 *  \pre None
 *  \post None
 *  \return E_OK if RAMPDIR and COMPXINV are consistent, E_NOT_OK otherwise.
 *  \retval E_OK     RAMPDIR and COMPXINV are consistent.
 *  \retval E_NOT_OK RAMPDIR and COMPXINV are inconsistent.
 *********************************************************************************************************************/
FUNC(Std_ReturnType, CDD_CMPSS_CODE)
Cdd_Cmpss_Priv_CheckRampDirInvert(VAR(Cdd_Cmpss_RampDirType, AUTOMATIC) Dir, VAR(boolean, AUTOMATIC) Invert);

/** \brief Cross-check the async bypass enable (ASYNCLEN/ASYNCHEN) against trip routing
 *  (CTRIPxSEL/CTRIPOUTxSEL) for one side.
 *
 *  The async bit only has an observable effect when CTRIPxSEL or CTRIPOUTxSEL selects the
 *  latched digital filter path (CDD_CMPSS_TRIP_SEL_LATCHED) - it
 *  ORs the raw async comparator output into that latched-filter OR-gate. If AsyncEn is TRUE
 *  while neither routing field is LATCHED, the bit is a silent hardware no-op with no error
 *  indication, so this is enforced in software via a DET cross-check; the driver does not
 *  auto-select LATCHED routing.
 *
 *  Called from both Cdd_Cmpss_ConfigComparator() and Cdd_Cmpss_ConfigOutputs() (Cdd_Cmpss.c),
 *  where the field not being written by that call is read from the live COMPCTL register via
 *  Cdd_Cmpss_Priv_ReadAsyncEn() / Cdd_Cmpss_Priv_ReadCompOutputSel() - nothing has been written
 *  yet by that call.
 *
 *  \param[in] AsyncEn     Requested/configured async bypass enable for this side.
 *  \param[in] CtripSel    Requested/configured (or current) CTRIPx routing for the same side.
 *  \param[in] CtripoutSel Requested/configured (or current) CTRIPOUTx routing for the same side.
 *  \pre None
 *  \post None
 *  \return E_OK if AsyncEn is FALSE or at least one routing field is LATCHED, E_NOT_OK otherwise.
 *  \retval E_OK     AsyncEn is FALSE, or at least one routing field is LATCHED.
 *  \retval E_NOT_OK AsyncEn is TRUE and neither routing field is LATCHED.
 *********************************************************************************************************************/
FUNC(Std_ReturnType, CDD_CMPSS_CODE)
Cdd_Cmpss_Priv_CheckAsyncEnCtripSel(VAR(boolean, AUTOMATIC) AsyncEn, VAR(Cdd_Cmpss_TripSelType, AUTOMATIC) CtripSel,
                                    VAR(Cdd_Cmpss_TripSelType, AUTOMATIC) CtripoutSel);

/** \brief RMW COMPDACE bit in COMPCTL - enables/disables the CMPSS module.
 *
 *  \param[in] BaseAddr  CMPSS instance base address.
 *  \param[in] Enable    TRUE to set COMPDACE, FALSE to clear it.
 *  \pre None
 *  \post None
 *  \return None
 *  \retval None
 *********************************************************************************************************************/
FUNC(void, CDD_CMPSS_CODE)
Cdd_Cmpss_Priv_RMWModuleEnable(VAR(uint32, AUTOMATIC) BaseAddr, VAR(boolean, AUTOMATIC) Enable);

/** \brief Write the DAC shadow value register (DACHVALS or DACLVALS) for one side.
 *
 *  \param[in] BaseAddr  CMPSS instance base address.
 *  \param[in] Side      CDD_CMPSS_SIDE_HIGH or CDD_CMPSS_SIDE_LOW.
 *  \param[in] Value     12-bit DAC value (0-4095).
 *  \pre None
 *  \post None
 *  \return None
 *  \retval None
 *********************************************************************************************************************/
FUNC(void, CDD_CMPSS_CODE)
Cdd_Cmpss_Priv_WriteDacShadow(VAR(uint32, AUTOMATIC) BaseAddr, VAR(Cdd_Cmpss_CompSideType, AUTOMATIC) Side,
                              VAR(uint16, AUTOMATIC) Value);

/** \brief Read the DAC active value register (DACHVALA or DACLVALA) for one side.
 *
 *  \param[in] BaseAddr  CMPSS instance base address.
 *  \param[in] Side      CDD_CMPSS_SIDE_HIGH or CDD_CMPSS_SIDE_LOW.
 *  \pre None
 *  \post None
 *  \return 12-bit active DAC value (0-4095).
 *  \retval None
 *********************************************************************************************************************/
FUNC(uint16, CDD_CMPSS_CODE)
Cdd_Cmpss_Priv_ReadDacActive(VAR(uint32, AUTOMATIC) BaseAddr, VAR(Cdd_Cmpss_CompSideType, AUTOMATIC) Side);

/** \brief Write the DE-mode secondary DAC shadow register (DACHVALS2 or DACLVALS2) for one side.
 *
 *  \param[in] BaseAddr  CMPSS instance base address.
 *  \param[in] Side      CDD_CMPSS_SIDE_HIGH or CDD_CMPSS_SIDE_LOW.
 *  \param[in] Value     12-bit DAC value (0-4095).
 *  \pre None
 *  \post None
 *  \return None
 *  \retval None
 *********************************************************************************************************************/
FUNC(void, CDD_CMPSS_CODE)
Cdd_Cmpss_Priv_WriteDacShadowDE(VAR(uint32, AUTOMATIC) BaseAddr, VAR(Cdd_Cmpss_CompSideType, AUTOMATIC) Side,
                                VAR(uint16, AUTOMATIC) Value);

/** \brief Set the comparator filter latch-clear bit (W1S on COMPSTSCLR) for one side.
 *
 *  \param[in] BaseAddr  CMPSS instance base address.
 *  \param[in] Side      CDD_CMPSS_SIDE_HIGH clears HLATCHCLR; CDD_CMPSS_SIDE_LOW clears LLATCHCLR.
 *  \pre None
 *  \post None
 *  \return None
 *  \retval None
 *********************************************************************************************************************/
FUNC(void, CDD_CMPSS_CODE)
Cdd_Cmpss_Priv_SetLatchClear(VAR(uint32, AUTOMATIC) BaseAddr, VAR(Cdd_Cmpss_CompSideType, AUTOMATIC) Side);

/** \brief RMW the ramp control fields (RAMPSOURCE/RAMPLOADSEL/RAMPDIR in COMPDACxCTL and
 *  RAMPSOURCEUSEL in COMPDACxCTL2) for one side. FreeSoft is NOT touched (module-level field).
 *
 *  \param[in] BaseAddr  CMPSS instance base address.
 *  \param[in] Side      CDD_CMPSS_SIDE_HIGH or CDD_CMPSS_SIDE_LOW.
 *  \param[in] RampCfg   Pointer to ramp configuration.
 *  \pre None
 *  \post None
 *  \return None
 *  \retval None
 *********************************************************************************************************************/
FUNC(void, CDD_CMPSS_CODE)
Cdd_Cmpss_Priv_RMWRampCtl(VAR(uint32, AUTOMATIC) BaseAddr, VAR(Cdd_Cmpss_CompSideType, AUTOMATIC) Side,
                          P2CONST(Cdd_Cmpss_RampCfgType, AUTOMATIC, CDD_CMPSS_CONST) RampCfg);

/** \brief RMW the XTRIGCFG field in COMPDACHCTL2 (ramp cross-trigger configuration).
 *
 *  \param[in] BaseAddr  CMPSS instance base address.
 *  \param[in] XtrigCfg  Cross-trigger configuration enum value.
 *  \pre None
 *  \post None
 *  \return None
 *  \retval None
 *********************************************************************************************************************/
FUNC(void, CDD_CMPSS_CODE)
Cdd_Cmpss_Priv_RMWXtrigCfg(VAR(uint32, AUTOMATIC) BaseAddr, VAR(Cdd_Cmpss_XtrigCfgType, AUTOMATIC) XtrigCfg);

/** \brief Read the four ramp active parameter registers for one side.
 *
 *  \param[in]  BaseAddr   CMPSS instance base address.
 *  \param[in]  Side       CDD_CMPSS_SIDE_HIGH or CDD_CMPSS_SIDE_LOW.
 *  \param[out] ParamsPtr  Pointer to receive active ramp parameters.
 *  \pre None
 *  \post None
 *  \return None
 *  \retval None
 *********************************************************************************************************************/
FUNC(void, CDD_CMPSS_CODE)
Cdd_Cmpss_Priv_ReadRampActiveParams(VAR(uint32, AUTOMATIC) BaseAddr, VAR(Cdd_Cmpss_CompSideType, AUTOMATIC) Side,
                                    P2VAR(Cdd_Cmpss_RampActiveParamsType, AUTOMATIC, CDD_CMPSS_APPL_DATA) ParamsPtr);

/** \brief Read the ramp current counter register (RAMPHSTS or RAMPLSTS) for one side.
 *
 *  \param[in] BaseAddr  CMPSS instance base address.
 *  \param[in] Side      CDD_CMPSS_SIDE_HIGH or CDD_CMPSS_SIDE_LOW.
 *  \pre None
 *  \post None
 *  \return 16-bit ramp counter value.
 *  \retval None
 *********************************************************************************************************************/
FUNC(uint16, CDD_CMPSS_CODE)
Cdd_Cmpss_Priv_ReadRampStatus(VAR(uint32, AUTOMATIC) BaseAddr, VAR(Cdd_Cmpss_CompSideType, AUTOMATIC) Side);

/** \brief RMW the FILTINSEL field in CTRIPHFILCTL or CTRIPLFILCTL for one side.
 *
 *  \param[in] BaseAddr     CMPSS instance base address.
 *  \param[in] Side         CDD_CMPSS_SIDE_HIGH or CDD_CMPSS_SIDE_LOW.
 *  \param[in] FilterInput  Filter input select value (0-7).
 *  \pre None
 *  \post None
 *  \return None
 *  \retval None
 *********************************************************************************************************************/
FUNC(void, CDD_CMPSS_CODE)
Cdd_Cmpss_Priv_RMWFilterInput(VAR(uint32, AUTOMATIC) BaseAddr, VAR(Cdd_Cmpss_CompSideType, AUTOMATIC) Side,
                              VAR(uint8, AUTOMATIC) FilterInput);

/** \brief RMW the HSYNCCLREN/LSYNCCLREN bit in COMPSTSCLR for one side.
 *
 *  \param[in] BaseAddr  CMPSS instance base address.
 *  \param[in] Side      CDD_CMPSS_SIDE_HIGH or CDD_CMPSS_SIDE_LOW.
 *  \param[in] Enable    TRUE to enable sync-clear, FALSE to disable.
 *  \pre None
 *  \post None
 *  \return None
 *  \retval None
 *********************************************************************************************************************/
FUNC(void, CDD_CMPSS_CODE)
Cdd_Cmpss_Priv_RMWSyncClearEnable(VAR(uint32, AUTOMATIC) BaseAddr, VAR(Cdd_Cmpss_CompSideType, AUTOMATIC) Side,
                                  VAR(boolean, AUTOMATIC) Enable);

/** \brief RMW the BLANKSOURCE field (COMPDACxCTL) and BLANKSOURCEUSEL bit (COMPDACxCTL2) for one side.
 *
 *  \param[in] BaseAddr    CMPSS instance base address.
 *  \param[in] Side        CDD_CMPSS_SIDE_HIGH or CDD_CMPSS_SIDE_LOW.
 *  \param[in] Source      Blanking source index (0-15).
 *  \param[in] UpperGroup  TRUE to select EPWM17-32 upper group (BLANKSOURCEUSEL=1).
 *  \pre None
 *  \post None
 *  \return None
 *  \retval None
 *********************************************************************************************************************/
FUNC(void, CDD_CMPSS_CODE)
Cdd_Cmpss_Priv_RMWBlankCfg(VAR(uint32, AUTOMATIC) BaseAddr, VAR(Cdd_Cmpss_CompSideType, AUTOMATIC) Side,
                           VAR(uint8, AUTOMATIC) Source, VAR(boolean, AUTOMATIC) UpperGroup);

/** \brief RMW the BLANKEN bit in COMPDACxCTL for one side.
 *
 *  \param[in] BaseAddr  CMPSS instance base address.
 *  \param[in] Side      CDD_CMPSS_SIDE_HIGH or CDD_CMPSS_SIDE_LOW.
 *  \param[in] Enable    TRUE to enable blanking, FALSE to disable.
 *  \pre None
 *  \post None
 *  \return None
 *  \retval None
 *********************************************************************************************************************/
FUNC(void, CDD_CMPSS_CODE)
Cdd_Cmpss_Priv_RMWBlankEnable(VAR(uint32, AUTOMATIC) BaseAddr, VAR(Cdd_Cmpss_CompSideType, AUTOMATIC) Side,
                              VAR(boolean, AUTOMATIC) Enable);

/** \brief RMW the DEACTIVESEL field in COMPDACHCTL2 (Diode Emulation active source).
 *
 *  \param[in] BaseAddr  CMPSS instance base address.
 *  \param[in] Source    DEACTIVE signal index (0-31).
 *  \pre None
 *  \post None
 *  \return None
 *  \retval None
 *********************************************************************************************************************/
FUNC(void, CDD_CMPSS_CODE)
Cdd_Cmpss_Priv_RMWDeActiveSource(VAR(uint32, AUTOMATIC) BaseAddr, VAR(uint8, AUTOMATIC) Source);

/** \brief RMW the DEENABLE bit in COMPDACHCTL2 (Diode Emulation mode enable).
 *
 *  \param[in] BaseAddr  CMPSS instance base address.
 *  \param[in] Enable    TRUE to enable DE mode, FALSE to disable.
 *  \pre None
 *  \post None
 *  \return None
 *  \retval None
 *********************************************************************************************************************/
FUNC(void, CDD_CMPSS_CODE)
Cdd_Cmpss_Priv_RMWDeModeEnable(VAR(uint32, AUTOMATIC) BaseAddr, VAR(boolean, AUTOMATIC) Enable);

/** \brief Write the COMPLOCK register with the requested lock bits, masked against the valid
 *  COMPLOCK_* bit positions. A zero (or, with DET disabled, an out-of-range) LockMask resolves to
 *  a zero hardware mask and is treated as a no-op - the register is not written, since COMPLOCK
 *  is write-once and a zero write would not clear an already-set lock bit anyway.
 *
 *  \param[in] BaseAddr  CMPSS instance base address.
 *  \param[in] LockMask  OR-combination of Cdd_Cmpss_LockMaskType values.
 *  \pre None
 *  \post None
 *  \return None
 *  \retval None
 *********************************************************************************************************************/
FUNC(void, CDD_CMPSS_CODE)
Cdd_Cmpss_Priv_WriteLock(VAR(uint32, AUTOMATIC) BaseAddr, VAR(uint8, AUTOMATIC) LockMask);

/** \brief Clear COMPCTL to 0 (clears COMPDACE and all routing fields) - used by DeInit.
 *
 *  \param[in] BaseAddr  CMPSS instance base address.
 *  \pre None
 *  \post None
 *  \return None
 *  \retval None
 *********************************************************************************************************************/
FUNC(void, CDD_CMPSS_CODE) Cdd_Cmpss_Priv_ClearCompCtl(VAR(uint32, AUTOMATIC) BaseAddr);

/** \brief Read the COMPXINV bit (COMPHINV or COMPLINV) from COMPCTL for one side.
 *
 *  Used by Cdd_Cmpss_ConfigRamp() to feed Cdd_Cmpss_Priv_CheckRampDirInvert() with the current
 *  comparator invert state - no register write is performed here.
 *
 *  \param[in] BaseAddr  CMPSS instance base address.
 *  \param[in] Side      CDD_CMPSS_SIDE_HIGH or CDD_CMPSS_SIDE_LOW.
 *  \pre None
 *  \post None
 *  \return TRUE if the invert bit is set, FALSE otherwise.
 *  \retval TRUE  The invert bit is set.
 *  \retval FALSE The invert bit is clear.
 *********************************************************************************************************************/
FUNC(boolean, CDD_CMPSS_CODE)
Cdd_Cmpss_Priv_ReadCompInvert(VAR(uint32, AUTOMATIC) BaseAddr, VAR(Cdd_Cmpss_CompSideType, AUTOMATIC) Side);

/** \brief Read the ASYNCLEN/ASYNCHEN bit from COMPCTL for one side.
 *
 *  Used by Cdd_Cmpss_ConfigOutputs() to feed Cdd_Cmpss_Priv_CheckAsyncEnCtripSel() with the
 *  current async bypass enable state - no register write is performed here.
 *
 *  \param[in] BaseAddr  CMPSS instance base address.
 *  \param[in] Side      CDD_CMPSS_SIDE_HIGH or CDD_CMPSS_SIDE_LOW.
 *  \pre None
 *  \post None
 *  \return TRUE if the async enable bit is set, FALSE otherwise.
 *  \retval TRUE  The async enable bit is set.
 *  \retval FALSE The async enable bit is clear.
 *********************************************************************************************************************/
FUNC(boolean, CDD_CMPSS_CODE)
Cdd_Cmpss_Priv_ReadAsyncEn(VAR(uint32, AUTOMATIC) BaseAddr, VAR(Cdd_Cmpss_CompSideType, AUTOMATIC) Side);

/** \brief Read the CTRIPxSEL/CTRIPOUTxSEL routing fields from COMPCTL for one side.
 *
 *  Used by Cdd_Cmpss_ConfigComparator() to feed Cdd_Cmpss_Priv_CheckAsyncEnCtripSel() with the
 *  current trip routing state - no register write is performed here.
 *
 *  \param[in] BaseAddr  CMPSS instance base address.
 *  \param[in] Side      CDD_CMPSS_SIDE_HIGH or CDD_CMPSS_SIDE_LOW.
 *  \pre None
 *  \post None
 *  \return Current CtripSel/CtripoutSel routing for the requested side.
 *  \retval None
 *********************************************************************************************************************/
FUNC(Cdd_Cmpss_CompOutputCfgType, CDD_CMPSS_CODE)
Cdd_Cmpss_Priv_ReadCompOutputSel(VAR(uint32, AUTOMATIC) BaseAddr, VAR(Cdd_Cmpss_CompSideType, AUTOMATIC) Side);

/** \brief Read COMPSTS and populate the runtime status structure.
 *
 *  \param[in]  BaseAddr   CMPSS instance base address.
 *  \param[out] StatusPtr  Pointer to status structure to populate.
 *  \pre None
 *  \post None
 *  \return None
 *  \retval None
 *********************************************************************************************************************/
FUNC(void, CDD_CMPSS_CODE)
Cdd_Cmpss_Priv_ReadStatus(VAR(uint32, AUTOMATIC) BaseAddr,
                          P2VAR(Cdd_Cmpss_StatusType, AUTOMATIC, CDD_CMPSS_APPL_DATA) StatusPtr);

/*********************************************************************************************************************
 *  Exported Inline Function Definitions and Function-Like Macros
 *********************************************************************************************************************/

#ifdef __cplusplus
}
#endif

#endif /* CDD_CMPSS_PRIV_H */

/*********************************************************************************************************************
 *  End of File: Cdd_Cmpss_Priv.h
 *********************************************************************************************************************/

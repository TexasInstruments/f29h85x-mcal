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
 *  File:       Cdd_Cmpss.h
 *  Generator:  None
 *
 *  Description:  Public API header for the CDD CMPSS (Comparator Subsystem) MCAL driver.
 *                Provides enums, configuration structs, service IDs, DET error codes,
 *                and function prototypes for F29H85x CMPSS instances.
 *********************************************************************************************************************/

#ifndef CDD_CMPSS_H
#define CDD_CMPSS_H

/**
 *  \defgroup CDD_CMPSS Cdd_Cmpss API GUIDE Header file
 *  @{
 */

#ifdef __cplusplus
extern "C" {
#endif

/*********************************************************************************************************************
 * Header Files
 *********************************************************************************************************************/
#include "Std_Types.h"
#include "Cdd_Cmpss_Cfg.h"

/*********************************************************************************************************************
 * Version Check (if required)
 *********************************************************************************************************************/

/*********************************************************************************************************************
 * Exported Preprocessor #define Constants
 *********************************************************************************************************************/

/*********************************************************************************************************************
 * CDD CMPSS Software Version
 *********************************************************************************************************************/

/** \brief Driver implementation major version */
#define CDD_CMPSS_SW_MAJOR_VERSION (1U)
/** \brief Driver implementation minor version */
#define CDD_CMPSS_SW_MINOR_VERSION (0U)
/** \brief Driver implementation patch version */
#define CDD_CMPSS_SW_PATCH_VERSION (0U)

/*********************************************************************************************************************
 * AUTOSAR Release Version for CDD CMPSS
 *********************************************************************************************************************/

/** \brief AUTOSAR major version specification implemented by CDD_CMPSS driver */
#define CDD_CMPSS_AR_RELEASE_MAJOR_VERSION (4U)
/** \brief AUTOSAR minor version specification implemented by CDD_CMPSS driver */
#define CDD_CMPSS_AR_RELEASE_MINOR_VERSION (3U)
/** \brief AUTOSAR patch version specification implemented by CDD_CMPSS driver */
#define CDD_CMPSS_AR_RELEASE_REVISION_VERSION (1U)

/*********************************************************************************************************************
 * CDD CMPSS Vendor Specific Information
 *********************************************************************************************************************/

/** \brief Texas Instruments Vendor ID */
#define CDD_CMPSS_VENDOR_ID ((uint16)44U)
/** \brief CDD CMPSS Driver Module ID */
#define CDD_CMPSS_MODULE_ID ((uint16)255U)
/** \brief CDD CMPSS Instance ID */
#define CDD_CMPSS_INSTANCE_ID ((uint8)0U)

/*********************************************************************************************************************
 * DET Error Codes
 *********************************************************************************************************************/

/* Design: MCAL-CMPSS-D001 */
/** \brief API service used without prior module initialization */
#define CDD_CMPSS_E_UNINIT ((uint8)0x00U)
/* Design: MCAL-CMPSS-D002 */
/** \brief Init called on an already-initialized driver */
#define CDD_CMPSS_E_ALREADY_INITIALIZED ((uint8)0x01U)
/* Design: MCAL-CMPSS-D003 */
/** \brief API service called with invalid pointer argument (NULL_PTR) */
#define CDD_CMPSS_E_PARAM_POINTER ((uint8)0x02U)
/* Design: MCAL-CMPSS-D005 */
/** \brief API service called with out-of-range parameter value */
#define CDD_CMPSS_E_PARAM_VALUE ((uint8)0x04U)
/* Design: MCAL-CMPSS-D006 */
/** \brief API service called with invalid Side parameter */
#define CDD_CMPSS_E_PARAM_SIDE ((uint8)0x05U)

/*********************************************************************************************************************
 * Service IDs
 *********************************************************************************************************************/

/** \brief Cdd_Cmpss_GetVersionInfo() service ID */
#define CDD_CMPSS_SID_GET_VERSION_INFO ((uint8)0x00U)
/** \brief Cdd_Cmpss_Init() service ID */
#define CDD_CMPSS_SID_INIT ((uint8)0x01U)
/** \brief Cdd_Cmpss_DeInit() service ID */
#define CDD_CMPSS_SID_DEINIT ((uint8)0x02U)
/** \brief Cdd_Cmpss_GetStatus() service ID */
#define CDD_CMPSS_SID_GET_STATUS ((uint8)0x03U)
/** \brief Cdd_Cmpss_SetModuleEnable() service ID */
#define CDD_CMPSS_SID_SET_MODULE_ENABLE ((uint8)0x04U)
/** \brief Cdd_Cmpss_ConfigComparator() service ID */
#define CDD_CMPSS_SID_CONFIG_COMPARATOR ((uint8)0x05U)
/** \brief Cdd_Cmpss_SetHysteresis() service ID */
#define CDD_CMPSS_SID_SET_HYSTERESIS ((uint8)0x06U)
/** \brief Cdd_Cmpss_ConfigDac() service ID */
#define CDD_CMPSS_SID_CONFIG_DAC ((uint8)0x07U)
/** \brief Cdd_Cmpss_SetDacValue() service ID */
#define CDD_CMPSS_SID_SET_DAC_VALUE ((uint8)0x08U)
/** \brief Cdd_Cmpss_GetDacActiveValue() service ID */
#define CDD_CMPSS_SID_GET_DAC_ACTIVE_VALUE ((uint8)0x09U)
/** \brief Cdd_Cmpss_SetDacValueDE() service ID */
#define CDD_CMPSS_SID_SET_DAC_VALUE_DE ((uint8)0x0AU)
/** \brief Cdd_Cmpss_ConfigRamp() service ID */
#define CDD_CMPSS_SID_CONFIG_RAMP ((uint8)0x0BU)
/** \brief Cdd_Cmpss_SetRampShadow() service ID */
#define CDD_CMPSS_SID_SET_RAMP_SHADOW ((uint8)0x0CU)
/** \brief Cdd_Cmpss_GetRampActiveParams() service ID */
#define CDD_CMPSS_SID_GET_RAMP_ACTIVE_PARAMS ((uint8)0x0DU)
/** \brief Cdd_Cmpss_GetRampStatus() service ID */
#define CDD_CMPSS_SID_GET_RAMP_STATUS ((uint8)0x0EU)
/** \brief Cdd_Cmpss_ConfigRampXTrigger() service ID */
#define CDD_CMPSS_SID_CONFIG_RAMP_XTRIGGER ((uint8)0x0FU)
/** \brief Cdd_Cmpss_ConfigFilter() service ID */
#define CDD_CMPSS_SID_CONFIG_FILTER ((uint8)0x10U)
/** \brief Cdd_Cmpss_SetFilterInput() service ID */
#define CDD_CMPSS_SID_SET_FILTER_INPUT ((uint8)0x11U)
/** \brief Cdd_Cmpss_ClearLatch() service ID */
#define CDD_CMPSS_SID_CLEAR_LATCH ((uint8)0x12U)
/** \brief Cdd_Cmpss_ConfigSyncClear() service ID */
#define CDD_CMPSS_SID_CONFIG_SYNC_CLEAR ((uint8)0x13U)
/** \brief Cdd_Cmpss_ConfigBlankingSource() service ID */
#define CDD_CMPSS_SID_CONFIG_BLANKING_SOURCE ((uint8)0x14U)
/** \brief Cdd_Cmpss_SetBlankingEnable() service ID */
#define CDD_CMPSS_SID_SET_BLANKING_ENABLE ((uint8)0x15U)
/** \brief Cdd_Cmpss_ConfigDEActiveSource() service ID */
#define CDD_CMPSS_SID_CONFIG_DE_ACTIVE_SOURCE ((uint8)0x16U)
/** \brief Cdd_Cmpss_SetDEModeEnable() service ID */
#define CDD_CMPSS_SID_SET_DE_MODE_ENABLE ((uint8)0x17U)
/** \brief Cdd_Cmpss_ApplyLock() service ID */
#define CDD_CMPSS_SID_APPLY_LOCK ((uint8)0x18U)
/** \brief Cdd_Cmpss_ConfigOutputs() service ID */
#define CDD_CMPSS_SID_CONFIG_OUTPUTS ((uint8)0x19U)
/** \brief Cdd_Cmpss_InitFilter() service ID */
#define CDD_CMPSS_SID_INIT_FILTER ((uint8)0x1AU)

/*********************************************************************************************************************
 * Exported Preprocessor #define Macros
 *********************************************************************************************************************/

/*********************************************************************************************************************
 * Exported Type Declarations
 *********************************************************************************************************************/

/** \brief Lock-mask bit values for the Cdd_Cmpss_ApplyLock() LockMask parameter (bitwise-ORable).
 *  Values mirror hw_cmpss.h's CMPSS_COMPLOCK_* register bit positions — this public header cannot
 *  include the device-specific hw_cmpss.h, so the match is verified at compile time in Cdd_Cmpss.c
 *  instead of aliasing the register header directly. */
typedef enum
{
    CDD_CMPSS_LOCK_COMPCTL    = 0x01U, /*!< Lock mask for COMPCTL register group */
    CDD_CMPSS_LOCK_COMPHYSCTL = 0x02U, /*!< Lock mask for COMPHYSCTL register group */
    /*!< Lock mask for DAC control registers (COMPDACHCTL, COMPDACHCTL2, COMPDACLCTL, COMPDACLCTL2).
     *   Covers only the COMPDACxCTL control register(s) — does NOT lock the DAC or ramp shadow VALUE
     *   registers (DACHVALS/DACHVALS2/DACLVALS/DACLVALS2, RAMPxREFS/RAMPxSTEPVALS/RAMPxCTLS/RAMPxDLYS),
     *   which remain writable regardless of this bit. */
    CDD_CMPSS_LOCK_DACCTL = 0x04U,
    CDD_CMPSS_LOCK_CTRIP  = 0x08U /*!< Lock mask for filter/trip control registers */
} Cdd_Cmpss_LockMaskType;

/** \brief Hysteresis level applied to both High and Low comparators */
typedef enum
{
    CDD_CMPSS_HYS_NONE = 0U, /*!< No hysteresis */
    CDD_CMPSS_HYS_1X   = 1U, /*!< 12 LSB typical (1 LSB = VDAC_REF/4096; scales with DAC reference) */
    CDD_CMPSS_HYS_2X   = 2U, /*!< 24 LSB typical */
    CDD_CMPSS_HYS_3X   = 3U, /*!< 36 LSB typical */
    CDD_CMPSS_HYS_4X   = 4U  /*!< 48 LSB typical */
} Cdd_Cmpss_HysLevelType;

/** \brief Comparator input source selection */
typedef enum
{
    CDD_CMPSS_COMP_SOURCE_DAC = 0U, /*!< Internal 12-bit DAC drives the negative comparator input */
    CDD_CMPSS_COMP_SOURCE_PIN = 1U  /*!< External pin (CMPIN1H/CMPIN1L) drives the input */
} Cdd_Cmpss_CompSourceType;

/** \brief Trip output signal source (applies to CTRIPHSEL, CTRIPOUTHSEL, CTRIPLSEL, CTRIPOUTLSEL) */
typedef enum
{
    CDD_CMPSS_TRIP_SEL_ASYNC   = 0U, /*!< Asynchronous comparator output — lowest latency */
    CDD_CMPSS_TRIP_SEL_SYNC    = 1U, /*!< Synchronous output — latched to SYSCLK edge */
    CDD_CMPSS_TRIP_SEL_FILTER  = 2U, /*!< Digital filter output */
    CDD_CMPSS_TRIP_SEL_LATCHED = 3U  /*!< Latched filter output — held until cleared via COMPSTSCLR */
} Cdd_Cmpss_TripSelType;

/** \brief DAC source — selects whether the DAC drives a static value or a ramp generator value */
typedef enum
{
    CDD_CMPSS_DAC_SOURCE_SHADOW = 0U, /*!< DAC value from shadow register (DACHVALS/DACLVALS) */
    CDD_CMPSS_DAC_SOURCE_RAMP   = 1U  /*!< DAC value from ramp generator output */
} Cdd_Cmpss_DacSourceType;

/** \brief DAC voltage reference selection. Physically implemented as one field in the High DAC's
 *  control register, but it applies to BOTH the High and Low DAC — there is no independent
 *  per-side reference select; the Low DAC has no reference-select bit of its own. */
typedef enum
{
    CDD_CMPSS_DAC_REF_VDDA     = 0U, /*!< Internal analog supply VDDA */
    CDD_CMPSS_DAC_REF_VDAC_EXT = 1U  /*!< External VDAC_REF pin */
} Cdd_Cmpss_DacRefType;

/** \brief Shadow-to-active register load trigger. Physically implemented as one field in the
 *  High DAC's control register, but it applies to BOTH the High and Low DAC shadow registers —
 *  there is no independent per-side load trigger.
 *
 *  \note CDD_CMPSS_DAC_LOAD_SYNCPER depends on the ramp-source EPWM instance (HighRampCfg.Source)
 *  already having a non-zero TBPRD. If that EPWM's period has not yet been configured (via
 *  Cdd_Pwm) when this load trigger takes effect, EPWMSYNCPER is held level-high and the DAC
 *  shadow register loads immediately on every write regardless of this setting — silently
 *  behaving as CDD_CMPSS_DAC_LOAD_SYSCLK until the EPWM is configured. Configure the referenced
 *  EPWM's period via Cdd_Pwm before Cdd_Cmpss_Init() when using SYNCPER mode. */
typedef enum
{
    CDD_CMPSS_DAC_LOAD_SYSCLK  = 0U, /*!< Load from shadow on next SYSCLK cycle */
    CDD_CMPSS_DAC_LOAD_SYNCPER = 1U  /*!< Load from shadow on EPWMnSYNCPER event */
} Cdd_Cmpss_DacLoadSelType;

/** \brief Ramp generator counting direction */
typedef enum
{
    CDD_CMPSS_RAMP_DIR_DECREMENT = 0U, /*!< Ramp decrements from reference value toward zero */
    CDD_CMPSS_RAMP_DIR_INCREMENT = 1U  /*!< Ramp increments from zero toward reference value */
} Cdd_Cmpss_RampDirType;

/** \brief Ramp reference reload source, selected on a comparator trip event (RAMPLOADSEL) */
typedef enum
{
    CDD_CMPSS_RAMP_LOAD_FROM_ACTIVE = 0U, /*!< Reload ramp reference from active register (RAMPHREFA) on trip */
    CDD_CMPSS_RAMP_LOAD_FROM_SHADOW = 1U  /*!< Reload ramp reference from shadow register (RAMPHREFS) on trip */
} Cdd_Cmpss_RampLoadSelType;

/** \brief Ramp cross-trigger configuration (XTRIGCFG in COMPDACHCTL2) */
typedef enum
{
    CDD_CMPSS_XTRIG_INDEPENDENT    = 0U, /*!< High ramp and Low ramp operate independently */
    CDD_CMPSS_XTRIG_RAMPL_BY_RAMPH = 1U, /*!< Low ramp triggered by High ramp end-of-ramp */
    CDD_CMPSS_XTRIG_RAMPH_BY_RAMPL = 2U, /*!< High ramp triggered by Low ramp end-of-ramp */
    CDD_CMPSS_XTRIG_INVALID        = 3U  /*!< Sentinel for range validation — not a valid operational value */
} Cdd_Cmpss_XtrigCfgType;

/** \brief Ramp emulation control (FREESOFT in COMPDACHCTL) — behaviour when emulation halts */
typedef enum
{
    CDD_CMPSS_FREESOFT_STOP        = 0U, /*!< Ramp stops immediately on emulation halt */
    CDD_CMPSS_FREESOFT_RUN_TO_ZERO = 1U, /*!< Ramp completes current cycle then stops */
    CDD_CMPSS_FREESOFT_FREE_RUN    = 2U  /*!< Ramp continues free-running during emulation halt */
} Cdd_Cmpss_FreeSoftType;

/** \brief Comparator side selector — used by SetRampShadow to distinguish High from Low */
typedef enum
{
    CDD_CMPSS_SIDE_HIGH    = 0U, /*!< High comparator / High ramp side */
    CDD_CMPSS_SIDE_LOW     = 1U, /*!< Low comparator / Low ramp side */
    CDD_CMPSS_SIDE_INVALID = 2U  /*!< Sentinel for range validation — not a valid operational value */
} Cdd_Cmpss_CompSideType;

/*********************************************************************************************************************
 * Configuration Structure Types
 *********************************************************************************************************************/

/** \brief Single-side comparator configuration — maps to COMPCTL source/invert/async fields only.
 *  Routing fields (CtripSel / CtripoutSel) are in Cdd_Cmpss_CompOutputCfgType. */
typedef struct
{
    Cdd_Cmpss_CompSourceType Source;  /*!< Comparator input source (DAC or external pin) */
    boolean                  Invert;  /*!< TRUE: invert comparator output before routing */
    boolean                  AsyncEn; /*!< TRUE: OR the raw async comparator output into the
                                       *   latched-filter path. Only has an observable effect
                                       *   if this side's CtripSel or CtripoutSel (see
                                       *   Cdd_Cmpss_CompOutputCfgType) is set to
                                       *   CDD_CMPSS_TRIP_SEL_LATCHED — otherwise it is a
                                       *   hardware no-op. Cdd_Cmpss_ConfigComparator() and
                                       *   Cdd_Cmpss_ConfigOutputs() DET-reject a combination
                                       *   that would leave this precondition unmet. */
} Cdd_Cmpss_CompCfgType;

/** \brief Trip output routing configuration — maps to CTRIPHSEL/CTRIPOUTHSEL (or CTRIPLSEL/CTRIPOUTLSEL) */
typedef struct
{
    Cdd_Cmpss_TripSelType CtripSel;    /*!< CTRIPH/CTRIPL signal source selection */
    Cdd_Cmpss_TripSelType CtripoutSel; /*!< CTRIPOUTH/CTRIPOUTL signal source selection */
} Cdd_Cmpss_CompOutputCfgType;

/** \brief Single-side DAC configuration — maps to COMPDACHCTL/COMPDACLCTL, DACHVALS/DACLVALS.
 *  DacRef and SwLoadSel are module-level fields in Cdd_Cmpss_HwInstanceCfgType. */
typedef struct
{
    uint16                  InitValue;   /*!< DAC threshold shadow value (0–CDD_CMPSS_DAC_VALUE_MAX, 12-bit) */
    Cdd_Cmpss_DacSourceType DacSource;   /*!< DAC source: static shadow or ramp output */
    uint16                  InitValueDE; /*!< DE-mode secondary shadow value (0–CDD_CMPSS_DAC_VALUE_MAX).
                                          *   Swapped in on both the High and Low DAC simultaneously when
                                          *   DeModeCfg.Enable is set and the selected DEACTIVE signal
                                          *   asserts — DE mode is module-level, not per-side. */
} Cdd_Cmpss_SingleDacCfgType;

/** \brief Single-side blanking configuration — maps to BLANKEN/BLANKSOURCE fields */
typedef struct
{
    boolean                  Enable; /*!< TRUE: enable blanking on this comparator output */
    Cdd_Cmpss_EpwmSourceType Source; /*!< EPWM whose SYNCPER blanks this comparator output, from the
                                      *   device-scoped choices generated in Cdd_Cmpss_Cfg.h */
} Cdd_Cmpss_SingleBlankCfgType;

/** \brief Ramp generator configuration — used for both High and Low ramps.
 *  FreeSoft is now a module-level field in Cdd_Cmpss_HwInstanceCfgType. */
typedef struct
{
    boolean                   Enable;  /*!< Not read by the driver — whether the ramp drives the DAC is
                                        *   controlled entirely by the corresponding SingleDacCfgType.DacSource.
                                        *   Present only for structural symmetry; has no effect. */
    Cdd_Cmpss_RampDirType     Dir;     /*!< Ramp direction: decrement or increment */
    Cdd_Cmpss_EpwmSourceType  Source;  /*!< EPWM whose SYNCPER triggers this ramp, from the
                                        *   device-scoped choices generated in Cdd_Cmpss_Cfg.h */
    uint16                    RefVal;  /*!< Ramp reference/start value (shadow register) */
    uint16                    StepVal; /*!< Ramp step value per RAMPCLK tick (shadow register) */
    uint8                     ClkDiv;  /*!< Ramp clock divider (0–CDD_CMPSS_RAMP_CLKDIV_MAX;
                                        *   RAMPCLK = SYSCLK / (ClkDiv + 1)) */
    uint16                    Delay;   /*!< Ramp start delay in RAMPCLK cycles
                                        *   (0–CDD_CMPSS_RAMP_DELAY_MAX, 13-bit) */
    Cdd_Cmpss_RampLoadSelType LoadSel; /*!< Ramp reload trigger: from active or shadow reference on trip */
} Cdd_Cmpss_RampCfgType;

/** \brief Digital filter configuration — maps to CTRIPHFILCTL / CTRIPLFILCTL and clock registers */
typedef struct
{
    boolean Enable;      /*!< TRUE: filter is active (guard — does not map to a single bit) */
    uint8   FiltInSel;   /*!< Filter input select (0=comparator output,
                          *   1=EXT_FILTIN_H/L signal via Input Xbar - the only value with a
                          *   confirmed physical route on this device family; see
                          *   CDD_CMPSS_FILTER_INPUT_SUPPORTED_MAX) */
    uint8   SampWin;     /*!< Sample window — REGISTER VALUE 0–CDD_CMPSS_FILTER_SAMPWIN_MAX (0-indexed);
                          *   actual samples = SampWin+1.
                          *   \note Unlike the F29H85x SDK which uses 1-indexed counts (1–64), this
                          *         driver uses the raw register value directly. */
    uint8   Thresh;      /*!< Majority threshold — REGISTER VALUE 0–CDD_CMPSS_FILTER_THRESH_MAX (0-indexed);
                          *   actual threshold = Thresh+1.
                          *   Cdd_Cmpss_Init() requires Thresh > SampWin/2 to satisfy majority voting and
                          *   raises a DET error if this condition is not met. */
    uint32  ClkPrescale; /*!< Divides SYSCLK down to set the filter's internal sample-clock rate
                          *   (24-bit combined value; stored internally as two register halves) */
} Cdd_Cmpss_FilterCfgType;

/** \brief Diode Emulation (DE) mode configuration. Physically implemented as DEENABLE/DEACTIVESEL
 *  fields in the High DAC's control register (COMPDACHCTL2), but — like DacRef/SwLoadSel/FreeSoft —
 *  it applies to BOTH the High and Low DAC: enabling DE mode swaps both DACHVALA and DACLVALA to
 *  their respective InitValueDE shadow value while the selected DEACTIVE signal is asserted. */
typedef struct
{
    boolean                  Enable;    /*!< TRUE: enable DE mode for BOTH DAC channels (module-level, not per-side) */
    Cdd_Cmpss_EpwmSourceType ActiveSel; /*!< EPWM whose DEACTIVE signal trips DE mode, from the device-scoped
                                         *   choices generated in Cdd_Cmpss_Cfg.h; shared by both channels */
} Cdd_Cmpss_DeModeCfgType;

/** \brief Per-instance hardware configuration — one entry per configured CMPSS instance.
 *
 *  BaseAddress is populated from the ResourceAllocator reference in Cfg.c and is not user-configurable.
 *  Register locking is not part of this structure — call Cdd_Cmpss_ApplyLock() explicitly after Init()
 *  if locking is required. DacRef, SwLoadSel and FreeSoft are module-level controls that apply to both
 *  comparator sides, not per-side settings. */
typedef struct
{
    uint32                       BaseAddress;   /*!< Hardware base address (populated from RA ref) */
    Cdd_Cmpss_HysLevelType       HysLevel;      /*!< Hysteresis level for both comparators */
    Cdd_Cmpss_XtrigCfgType       XtrigCfg;      /*!< Ramp cross-trigger configuration */
    Cdd_Cmpss_DacRefType         DacRef;        /*!< Voltage reference for BOTH DACs (see Cdd_Cmpss_DacRefType) */
    Cdd_Cmpss_DacLoadSelType     SwLoadSel;     /*!< Shadow-to-active load trigger for BOTH DACs */
    Cdd_Cmpss_FreeSoftType       FreeSoft;      /*!< Emulation-halt behavior for BOTH ramp generators */
    Cdd_Cmpss_CompCfgType        HighCompCfg;   /*!< High comparator source/invert/async fields */
    Cdd_Cmpss_CompCfgType        LowCompCfg;    /*!< Low comparator source/invert/async fields */
    Cdd_Cmpss_CompOutputCfgType  HighOutputCfg; /*!< High comparator trip routing (written after filter init) */
    Cdd_Cmpss_CompOutputCfgType  LowOutputCfg;  /*!< Low comparator trip routing (written after filter init) */
    Cdd_Cmpss_SingleDacCfgType   HighDacCfg;    /*!< High DAC value and source */
    Cdd_Cmpss_SingleDacCfgType   LowDacCfg;     /*!< Low DAC value and source */
    Cdd_Cmpss_RampCfgType        HighRampCfg;   /*!< High ramp generator configuration */
    Cdd_Cmpss_RampCfgType        LowRampCfg;    /*!< Low ramp generator configuration */
    Cdd_Cmpss_FilterCfgType      HighFilterCfg; /*!< High digital filter configuration */
    Cdd_Cmpss_FilterCfgType      LowFilterCfg;  /*!< Low digital filter configuration */
    Cdd_Cmpss_SingleBlankCfgType HighBlankCfg;  /*!< High comparator blanking configuration */
    Cdd_Cmpss_SingleBlankCfgType LowBlankCfg;   /*!< Low comparator blanking configuration */
    Cdd_Cmpss_DeModeCfgType      DeModeCfg;     /*!< Diode Emulation mode configuration */
} Cdd_Cmpss_HwInstanceCfgType;

/** \brief Top-level driver configuration structure — passed to Cdd_Cmpss_Init() */
typedef struct Cdd_Cmpss_ConfigTag
{
    uint8                              InstanceCount; /*!< Number of entries in InstCfg[] array */
    const Cdd_Cmpss_HwInstanceCfgType *InstCfg;       /*!< Pointer to per-instance config array */
} Cdd_Cmpss_ConfigType;

/*********************************************************************************************************************
 * Runtime Types
 *********************************************************************************************************************/

/** \brief Status information read from the COMPSTS register */
typedef struct
{
    boolean HighCompStatus;  /*!< Current High filter output state (COMPHSTS bit) */
    boolean HighLatchStatus; /*!< Latched High filter output (COMPHLATCH bit) */
    boolean LowCompStatus;   /*!< Current Low filter output state (COMPLSTS bit) */
    boolean LowLatchStatus;  /*!< Latched Low filter output (COMPLLATCH bit) */
} Cdd_Cmpss_StatusType;

/** \brief Runtime ramp shadow update parameters — used by Cdd_Cmpss_SetRampShadow().
 *
 *  All four fields map to shadow registers loaded atomically into their ACTIVE counterparts on the next
 *  EPWMnSYNCPER event. The four shadow registers are written as separate, unprotected register writes;
 *  if a SYNCPER event can occur between them, the ACTIVE registers could load a partial mix of old and
 *  new values. Callers for whom that partial-update behaviour is unacceptable are responsible for
 *  ensuring all four writes complete before the next SYNCPER. */
typedef struct
{
    uint16 RefVal;  /*!< Ramp reference (start) value shadow (RAMPHREFS / RAMPLREFS, 0-65535) */
    uint16 StepVal; /*!< Ramp step value shadow (RAMPHSTEPVALS / RAMPLSTEPVALS, 0-65535) */
    uint16 Delay;   /*!< Ramp start delay shadow in RAMPCLK cycles (RAMPHDLYS / RAMPLDLYS,
                     *   0-CDD_CMPSS_RAMP_DELAY_MAX) */
    uint8  ClkDiv;  /*!< Ramp clock divider shadow (RAMPHCTLS / RAMPLCTLS bits [3:0],
                     *   0-CDD_CMPSS_RAMP_CLKDIV_MAX).
                     *   RAMPCLK = SYSCLK / (ClkDiv + 1) */
} Cdd_Cmpss_RampShadowParamsType;

/** \brief Ramp active parameter readback. All fields reflect what the hardware is using in the CURRENT
 *  ramp cycle (loaded from shadow at last EPWMnSYNCPER). Use to verify that a shadow update was
 *  correctly loaded before enabling PWM switching. */
typedef struct
{
    uint16 RefVal;  /*!< Active reference value (RAMPHREFA / RAMPLREFA offset 0x10/0x50) */
    uint16 StepVal; /*!< Active step value (RAMPHSTEPVALA / RAMPLSTEPVALA) */
    uint16 Delay;   /*!< Active start delay in RAMPCLK cycles (RAMPHDLYA / RAMPLDLYA) */
    uint8  ClkDiv;  /*!< Active clock divider (RAMPHCTLA / RAMPLCTLA bits [3:0]) */
} Cdd_Cmpss_RampActiveParamsType;

/*********************************************************************************************************************
 * Exported Object Declarations
 *********************************************************************************************************************/

/*********************************************************************************************************************
 *  Exported Function Prototypes
 *********************************************************************************************************************/

/* --- Lifecycle APIs (always compiled in) --- */

#if (STD_ON == CDD_CMPSS_GET_VERSION_INFO_API)
/* Design: MCAL-CMPSS-D009 */
/** \brief Service to return the version information of the CDD CMPSS driver.
 *
 *  This service returns the version information of the Cmpss module.
 *
 *  \param[out] VersionInfoPtr  Pointer to Std_VersionInfoType structure to fill.
 *  \pre  This API is available only if CDD_CMPSS_GET_VERSION_INFO_API is STD_ON.
 *  \post None
 *  \return None
 *  \retval None
 *********************************************************************************************************************/
FUNC(void, CDD_CMPSS_CODE)
Cdd_Cmpss_GetVersionInfo(P2VAR(Std_VersionInfoType, AUTOMATIC, CDD_CMPSS_APPL_DATA) VersionInfoPtr);
#endif /* CDD_CMPSS_GET_VERSION_INFO_API */

/* Design: MCAL-CMPSS-D010 */
/** \brief Initialize all configured CMPSS instances.
 *
 *  \param[in] ConfigPtr  Pointer to the top-level driver configuration.
 *  \pre  Module must be in UNINIT state.
 *  \pre  If any instance's SwLoadSel is CDD_CMPSS_DAC_LOAD_SYNCPER, the EPWM referenced by that
 *        instance's HighRampCfg.Source must already have a non-zero period configured via
 *        Cdd_Pwm — otherwise EPWMSYNCPER is held level-high and the DAC shadow value loads
 *        immediately on every write regardless of SwLoadSel (see Cdd_Cmpss_DacLoadSelType).
 *  \post Module transitions to INIT state.
 *********************************************************************************************************************/
FUNC(void, CDD_CMPSS_CODE)
Cdd_Cmpss_Init(P2CONST(Cdd_Cmpss_ConfigType, AUTOMATIC, CDD_CMPSS_CONST) ConfigPtr);

/* Design: MCAL-CMPSS-D011 */
/** \brief Deinitialize all configured CMPSS instances.
 *
 *  Disables all CMPSS module instances and returns the driver to the uninitialized state.
 *  \pre  Module must be in INIT state.
 *  \post Module transitions to UNINIT state.
 *********************************************************************************************************************/
FUNC(void, CDD_CMPSS_CODE) Cdd_Cmpss_DeInit(void);

/* Design: MCAL-CMPSS-D012 */
/** \brief Read the current comparator output and latched-output status for both sides.
 *
 *  \param[in]  InstanceId  Symbolic name of the target CMPSS instance (the
 *                          Cdd_CmpssConf_CddCmpssHwInstance_<name> constant generated for that instance).
 *  \param[out] StatusPtr   Pointer to status structure to populate.
 *  \return E_OK on success, E_NOT_OK on DET error.
 *********************************************************************************************************************/
FUNC(Std_ReturnType, CDD_CMPSS_CODE)
Cdd_Cmpss_GetStatus(VAR(uint8, AUTOMATIC) InstanceId,
                    P2VAR(Cdd_Cmpss_StatusType, AUTOMATIC, CDD_CMPSS_APPL_DATA) StatusPtr);

/* --- Runtime APIs (always compiled in — no API switches except GetVersionInfo) --- */

/* Design: MCAL-CMPSS-D013 */
/** \brief Enable or disable the CMPSS module at runtime.
 *
 *  \note If COMPLOCK.COMPCTL is set, hardware silently ignores this write. Cdd_Cmpss_ApplyLock()
 *        is the only function that manages COMPLOCK; there is no runtime lock-check or E_LOCKED
 *        return.
 *
 *  \param[in] InstanceId  Symbolic name of the target CMPSS instance (the
 *                         Cdd_CmpssConf_CddCmpssHwInstance_<name> constant generated for that instance).
 *  \param[in] Enable      TRUE to enable the module, FALSE to disable it.
 *  \return E_OK on success, E_NOT_OK on DET error.
 *********************************************************************************************************************/
FUNC(Std_ReturnType, CDD_CMPSS_CODE)
Cdd_Cmpss_SetModuleEnable(VAR(uint8, AUTOMATIC) InstanceId, VAR(boolean, AUTOMATIC) Enable);

/* Design: MCAL-CMPSS-D014 */
/** \brief Reconfigure comparator source, inversion, and async settings for one side at runtime.
 *
 *  \note If COMPLOCK.COMPCTL is set, hardware silently ignores this write. Cdd_Cmpss_ApplyLock()
 *        is the only function that manages COMPLOCK; there is no runtime lock-check or E_LOCKED
 *        return.
 *  \note If CompCfg->AsyncEn is TRUE, this side's CURRENT CtripSel/CtripoutSel (as last set by
 *        Cdd_Cmpss_ConfigOutputs(), or CDD_CMPSS_TRIP_SEL_ASYNC if never set) must already select
 *        CDD_CMPSS_TRIP_SEL_LATCHED on at least one of the two, or this call is DET-rejected with
 *        CDD_CMPSS_E_PARAM_VALUE — AsyncEn is a hardware no-op otherwise. Call
 *        Cdd_Cmpss_ConfigOutputs() with LATCHED routing first if the async path is required.
 *
 *  \param[in] InstanceId  Symbolic name of the target CMPSS instance (the
 *                         Cdd_CmpssConf_CddCmpssHwInstance_<name> constant generated for that instance).
 *  \param[in] Side        CDD_CMPSS_SIDE_HIGH or CDD_CMPSS_SIDE_LOW.
 *  \param[in] CompCfg     Pointer to single-side comparator configuration.
 *  \return E_OK on success, E_NOT_OK on DET error.
 *********************************************************************************************************************/
FUNC(Std_ReturnType, CDD_CMPSS_CODE)
Cdd_Cmpss_ConfigComparator(VAR(uint8, AUTOMATIC) InstanceId, VAR(Cdd_Cmpss_CompSideType, AUTOMATIC) Side,
                           P2CONST(Cdd_Cmpss_CompCfgType, AUTOMATIC, CDD_CMPSS_APPL_CONST) CompCfg);

/* Design: MCAL-CMPSS-D015 */
/** \brief Set the comparator hysteresis level at runtime.
 *
 *  Applies the selected hysteresis window symmetrically to both the High and Low comparators.
 *
 *  \note If COMPLOCK.COMPHYSCTL is set, hardware silently ignores this write. Cdd_Cmpss_ApplyLock()
 *        is the only function that manages COMPLOCK; there is no runtime lock-check or E_LOCKED
 *        return.
 *
 *  \param[in] InstanceId  Symbolic name of the target CMPSS instance (the
 *                         Cdd_CmpssConf_CddCmpssHwInstance_<name> constant generated for that instance).
 *  \param[in] Level       Hysteresis level (CDD_CMPSS_HYS_NONE through CDD_CMPSS_HYS_4X).
 *  \return E_OK on success, E_NOT_OK on DET error.
 *********************************************************************************************************************/
FUNC(Std_ReturnType, CDD_CMPSS_CODE)
Cdd_Cmpss_SetHysteresis(VAR(uint8, AUTOMATIC) InstanceId, VAR(Cdd_Cmpss_HysLevelType, AUTOMATIC) Level);

/* Design: MCAL-CMPSS-D016 */
/** \brief Reconfigure DAC source for one side at runtime (DacRef/SwLoadSel are module-level).
 *
 *  Updates this side's DAC source selection and both threshold shadow values in a single call.
 *
 *  \note COMPLOCK.DACCTL locks write-access to the COMPDACxCTL/COMPDACxCTL2 control register(s)
 *        only — if that bit is set, the DACSOURCE write is hardware-ignored, but the shadow
 *        register write (InitValue/InitValueDE) is NOT covered by this lock and always takes
 *        effect. Cdd_Cmpss_ApplyLock() is the only function that manages COMPLOCK; there is no
 *        runtime lock-check or E_LOCKED return.
 *
 *  \param[in] InstanceId  Symbolic name of the target CMPSS instance (the
 *                         Cdd_CmpssConf_CddCmpssHwInstance_<name> constant generated for that instance).
 *  \param[in] Side        CDD_CMPSS_SIDE_HIGH or CDD_CMPSS_SIDE_LOW.
 *  \param[in] DacCfg      Pointer to single-side DAC configuration.
 *  \return E_OK on success, E_NOT_OK on DET error.
 *********************************************************************************************************************/
FUNC(Std_ReturnType, CDD_CMPSS_CODE)
Cdd_Cmpss_ConfigDac(VAR(uint8, AUTOMATIC) InstanceId, VAR(Cdd_Cmpss_CompSideType, AUTOMATIC) Side,
                    P2CONST(Cdd_Cmpss_SingleDacCfgType, AUTOMATIC, CDD_CMPSS_APPL_CONST) DacCfg);

/* Design: MCAL-CMPSS-D017 */
/** \brief Write the DAC threshold value for one side.
 *
 *  \note DACHVALS/DACLVALS are shadow VALUE registers, not COMPDACxCTL control registers.
 *        COMPLOCK.DACCTL locks only the COMPDACxCTL/COMPDACxCTL2 control register(s) — it does
 *        not cover this register, so this write is never blocked by that lock (or any other
 *        COMPLOCK bit). Cdd_Cmpss_ApplyLock() is the only function that manages COMPLOCK.
 *
 *  \param[in] InstanceId  Symbolic name of the target CMPSS instance (the
 *                         Cdd_CmpssConf_CddCmpssHwInstance_<name> constant generated for that instance).
 *  \param[in] Side        CDD_CMPSS_SIDE_HIGH or CDD_CMPSS_SIDE_LOW.
 *  \param[in] Value       12-bit DAC value (0–CDD_CMPSS_DAC_VALUE_MAX).
 *  \return E_OK on success, E_NOT_OK on DET error.
 *********************************************************************************************************************/
FUNC(Std_ReturnType, CDD_CMPSS_CODE)
Cdd_Cmpss_SetDacValue(VAR(uint8, AUTOMATIC) InstanceId, VAR(Cdd_Cmpss_CompSideType, AUTOMATIC) Side,
                      VAR(uint16, AUTOMATIC) Value);

/* Design: MCAL-CMPSS-D018 */
/** \brief Read the current active DAC value for one side.
 *
 *  \param[in]  InstanceId  Symbolic name of the target CMPSS instance (the
 *                          Cdd_CmpssConf_CddCmpssHwInstance_<name> constant generated for that instance).
 *  \param[in]  Side        CDD_CMPSS_SIDE_HIGH or CDD_CMPSS_SIDE_LOW.
 *  \param[out] ValuePtr    Pointer to receive the active DAC value (0–CDD_CMPSS_DAC_VALUE_MAX).
 *  \return E_OK on success, E_NOT_OK on DET error.
 *********************************************************************************************************************/
FUNC(Std_ReturnType, CDD_CMPSS_CODE)
Cdd_Cmpss_GetDacActiveValue(VAR(uint8, AUTOMATIC) InstanceId, VAR(Cdd_Cmpss_CompSideType, AUTOMATIC) Side,
                            P2VAR(uint16, AUTOMATIC, CDD_CMPSS_APPL_DATA) ValuePtr);

/* Design: MCAL-CMPSS-D019 */
/** \brief Write the DE-mode secondary DAC threshold value for one side.
 *
 *  \note DACHVALS2/DACLVALS2 are shadow VALUE registers, not COMPDACxCTL control registers.
 *        COMPLOCK.DACCTL locks only the COMPDACxCTL/COMPDACxCTL2 control register(s) — it does
 *        not cover this register, so this write is never blocked by that lock (or any other
 *        COMPLOCK bit). Cdd_Cmpss_ApplyLock() is the only function that manages COMPLOCK.
 *
 *  \param[in] InstanceId  Symbolic name of the target CMPSS instance (the
 *                         Cdd_CmpssConf_CddCmpssHwInstance_<name> constant generated for that instance).
 *  \param[in] Side        CDD_CMPSS_SIDE_HIGH or CDD_CMPSS_SIDE_LOW.
 *  \param[in] Value       12-bit DAC value (0–CDD_CMPSS_DAC_VALUE_MAX).
 *  \return E_OK on success, E_NOT_OK on DET error.
 *********************************************************************************************************************/
FUNC(Std_ReturnType, CDD_CMPSS_CODE)
Cdd_Cmpss_SetDacValueDE(VAR(uint8, AUTOMATIC) InstanceId, VAR(Cdd_Cmpss_CompSideType, AUTOMATIC) Side,
                        VAR(uint16, AUTOMATIC) Value);

/* Design: MCAL-CMPSS-D020 */
/** \brief Reconfigure the ramp generator for one side at runtime (FreeSoft is module-level).
 *
 *  Updates this side's ramp direction, trigger source, and reload behavior together with its
 *  reference, step, delay, and clock-divider shadow values in one call.
 *
 *  \note COMPLOCK.DACCTL locks write-access to the COMPDACxCTL/COMPDACxCTL2 control register(s)
 *        only — if that bit is set, the control-field write is hardware-ignored, but the shadow
 *        register writes are NOT covered by this lock and always take effect.
 *        Cdd_Cmpss_ApplyLock() is the only function that manages COMPLOCK; there is no runtime
 *        lock-check or E_LOCKED return.
 *
 *  \param[in] InstanceId  Symbolic name of the target CMPSS instance (the
 *                         Cdd_CmpssConf_CddCmpssHwInstance_<name> constant generated for that instance).
 *  \param[in] Side        CDD_CMPSS_SIDE_HIGH or CDD_CMPSS_SIDE_LOW.
 *  \param[in] RampCfg     Pointer to ramp configuration.
 *  \return E_OK on success, E_NOT_OK on DET error.
 *********************************************************************************************************************/
FUNC(Std_ReturnType, CDD_CMPSS_CODE)
Cdd_Cmpss_ConfigRamp(VAR(uint8, AUTOMATIC) InstanceId, VAR(Cdd_Cmpss_CompSideType, AUTOMATIC) Side,
                     P2CONST(Cdd_Cmpss_RampCfgType, AUTOMATIC, CDD_CMPSS_APPL_CONST) RampCfg);

/* Design: MCAL-CMPSS-D021 */
/** \brief Update the ramp generator's reference, step, delay, and clock-divider values for one side
 *  at runtime.
 *
 *  \note RAMPxREFS/RAMPxSTEPVALS/RAMPxCTLS/RAMPxDLYS are shadow VALUE registers, not COMPDACxCTL
 *        control registers. COMPLOCK.DACCTL locks only the COMPDACxCTL/COMPDACxCTL2 control
 *        register(s) — it does not cover these registers, so this write is never blocked by that
 *        lock (or any other COMPLOCK bit). Cdd_Cmpss_ApplyLock() is the only function that manages
 *        COMPLOCK.
 *
 *  \param[in] InstanceId  Symbolic name of the target CMPSS instance (the
 *                         Cdd_CmpssConf_CddCmpssHwInstance_<name> constant generated for that instance).
 *  \param[in] Side        CDD_CMPSS_SIDE_HIGH or CDD_CMPSS_SIDE_LOW.
 *  \param[in] Params      Pointer to shadow update parameters.
 *  \return E_OK on success, E_NOT_OK on DET error.
 *********************************************************************************************************************/
FUNC(Std_ReturnType, CDD_CMPSS_CODE)
Cdd_Cmpss_SetRampShadow(VAR(uint8, AUTOMATIC) InstanceId, VAR(Cdd_Cmpss_CompSideType, AUTOMATIC) Side,
                        P2CONST(Cdd_Cmpss_RampShadowParamsType, AUTOMATIC, CDD_CMPSS_APPL_CONST) Params);

/* Design: MCAL-CMPSS-D022 */
/** \brief Read the ramp generator's currently active reference, step, delay, and clock-divider
 *  values for one side.
 *
 *  \param[in]  InstanceId  Symbolic name of the target CMPSS instance (the
 *                          Cdd_CmpssConf_CddCmpssHwInstance_<name> constant generated for that instance).
 *  \param[in]  Side        CDD_CMPSS_SIDE_HIGH or CDD_CMPSS_SIDE_LOW.
 *  \param[out] ParamsPtr   Pointer to receive active ramp parameters.
 *  \return E_OK on success, E_NOT_OK on DET error.
 *********************************************************************************************************************/
FUNC(Std_ReturnType, CDD_CMPSS_CODE)
Cdd_Cmpss_GetRampActiveParams(VAR(uint8, AUTOMATIC) InstanceId, VAR(Cdd_Cmpss_CompSideType, AUTOMATIC) Side,
                              P2VAR(Cdd_Cmpss_RampActiveParamsType, AUTOMATIC, CDD_CMPSS_APPL_DATA) ParamsPtr);

/* Design: MCAL-CMPSS-D023 */
/** \brief Read the current ramp counter value for one side.
 *
 *  \param[in]  InstanceId  Symbolic name of the target CMPSS instance (the
 *                          Cdd_CmpssConf_CddCmpssHwInstance_<name> constant generated for that instance).
 *  \param[in]  Side        CDD_CMPSS_SIDE_HIGH or CDD_CMPSS_SIDE_LOW.
 *  \param[out] CountPtr    Pointer to receive the 16-bit ramp counter value.
 *  \return E_OK on success, E_NOT_OK on DET error.
 *********************************************************************************************************************/
FUNC(Std_ReturnType, CDD_CMPSS_CODE)
Cdd_Cmpss_GetRampStatus(VAR(uint8, AUTOMATIC) InstanceId, VAR(Cdd_Cmpss_CompSideType, AUTOMATIC) Side,
                        P2VAR(uint16, AUTOMATIC, CDD_CMPSS_APPL_DATA) CountPtr);

/* Design: MCAL-CMPSS-D024 */
/** \brief Configure the ramp cross-trigger configuration.
 *
 *  \note If COMPLOCK.DACCTL is set, hardware silently ignores this write. Cdd_Cmpss_ApplyLock()
 *        is the only function that manages COMPLOCK; there is no runtime lock-check or E_LOCKED
 *        return.
 *
 *  \param[in] InstanceId  Symbolic name of the target CMPSS instance (the
 *                         Cdd_CmpssConf_CddCmpssHwInstance_<name> constant generated for that instance).
 *  \param[in] XtrigCfg    Cross-trigger configuration enum value.
 *  \return E_OK on success, E_NOT_OK on DET error.
 *********************************************************************************************************************/
FUNC(Std_ReturnType, CDD_CMPSS_CODE)
Cdd_Cmpss_ConfigRampXTrigger(VAR(uint8, AUTOMATIC) InstanceId, VAR(Cdd_Cmpss_XtrigCfgType, AUTOMATIC) XtrigCfg);

/* Design: MCAL-CMPSS-D025 */
/** \brief Reconfigure the digital filter parameters for one side.
 *
 *  Updates this side's filter input selection, sample window, and majority threshold. Does not
 *  restart the filter — call Cdd_Cmpss_InitFilter() afterward to complete initialization.
 *
 *  \note If COMPLOCK.CTRIP is set, hardware silently ignores this write. Cdd_Cmpss_ApplyLock()
 *        is the only function that manages COMPLOCK; there is no runtime lock-check or E_LOCKED
 *        return.
 *
 *  \param[in] InstanceId  Symbolic name of the target CMPSS instance (the
 *                         Cdd_CmpssConf_CddCmpssHwInstance_<name> constant generated for that instance).
 *  \param[in] Side        CDD_CMPSS_SIDE_HIGH or CDD_CMPSS_SIDE_LOW.
 *  \param[in] FilterCfg   Pointer to filter configuration.
 *  \return E_OK on success, E_NOT_OK on DET error.
 *********************************************************************************************************************/
FUNC(Std_ReturnType, CDD_CMPSS_CODE)
Cdd_Cmpss_ConfigFilter(VAR(uint8, AUTOMATIC) InstanceId, VAR(Cdd_Cmpss_CompSideType, AUTOMATIC) Side,
                       P2CONST(Cdd_Cmpss_FilterCfgType, AUTOMATIC, CDD_CMPSS_APPL_CONST) FilterCfg);

/* Design: MCAL-CMPSS-D026 */
/** \brief Set the filter input source for one side.
 *
 *  \note If COMPLOCK.CTRIP is set, hardware silently ignores this write. Cdd_Cmpss_ApplyLock()
 *        is the only function that manages COMPLOCK; there is no runtime lock-check or E_LOCKED
 *        return.
 *
 *  \param[in] InstanceId   Symbolic name of the target CMPSS instance (the
 *                          Cdd_CmpssConf_CddCmpssHwInstance_<name> constant generated for that instance).
 *  \param[in] Side         CDD_CMPSS_SIDE_HIGH or CDD_CMPSS_SIDE_LOW.
 *  \param[in] FilterInput  Filter input select value; see CDD_CMPSS_FILTER_INPUT_SUPPORTED_MAX for the
 *                          device-supported range.
 *  \return E_OK on success, E_NOT_OK on DET error.
 *********************************************************************************************************************/
FUNC(Std_ReturnType, CDD_CMPSS_CODE)
Cdd_Cmpss_SetFilterInput(VAR(uint8, AUTOMATIC) InstanceId, VAR(Cdd_Cmpss_CompSideType, AUTOMATIC) Side,
                         VAR(uint8, AUTOMATIC) FilterInput);

/* Design: MCAL-CMPSS-D027 */
/** \brief Clear the comparator filter latch for one side.
 *
 *  \param[in] InstanceId  Symbolic name of the target CMPSS instance (the
 *                         Cdd_CmpssConf_CddCmpssHwInstance_<name> constant generated for that instance).
 *  \param[in] Side        Selects which comparator side's latched output is cleared.
 *  \return E_OK on success, E_NOT_OK on DET error.
 *********************************************************************************************************************/
FUNC(Std_ReturnType, CDD_CMPSS_CODE)
Cdd_Cmpss_ClearLatch(VAR(uint8, AUTOMATIC) InstanceId, VAR(Cdd_Cmpss_CompSideType, AUTOMATIC) Side);

/* Design: MCAL-CMPSS-D028 */
/** \brief Enable or disable automatic latch clear on EPWMnSYNCPER for one side.
 *
 *  Selects whether this side's output latch is cleared automatically on every EPWMnSYNCPER event.
 *
 *  \note None of the four COMPLOCK bits (COMPCTL, COMPHYSCTL, DACCTL, CTRIP) cover this setting;
 *        it is therefore never blocked by any COMPLOCK bit. Cdd_Cmpss_ApplyLock() is the only
 *        function that manages COMPLOCK.
 *
 *  \param[in] InstanceId  Symbolic name of the target CMPSS instance (the
 *                         Cdd_CmpssConf_CddCmpssHwInstance_<name> constant generated for that instance).
 *  \param[in] Side        CDD_CMPSS_SIDE_HIGH or CDD_CMPSS_SIDE_LOW.
 *  \param[in] Enable      TRUE to enable sync-clear, FALSE to disable.
 *  \return E_OK on success, E_NOT_OK on DET error.
 *********************************************************************************************************************/
FUNC(Std_ReturnType, CDD_CMPSS_CODE)
Cdd_Cmpss_ConfigSyncClear(VAR(uint8, AUTOMATIC) InstanceId, VAR(Cdd_Cmpss_CompSideType, AUTOMATIC) Side,
                          VAR(boolean, AUTOMATIC) Enable);

/* Design: MCAL-CMPSS-D029 */
/** \brief Configure which EPWM blanks one comparator side.
 *
 *  Selects which EPWM instance's SYNCPER signal blanks this comparator side's output.
 *
 *  \note If COMPLOCK.DACCTL is set, hardware silently ignores this write. Cdd_Cmpss_ApplyLock()
 *        is the only function that manages COMPLOCK; there is no runtime lock-check or E_LOCKED
 *        return.
 *
 *  \param[in] InstanceId  Symbolic name of the target CMPSS instance (the
 *                         Cdd_CmpssConf_CddCmpssHwInstance_<name> constant generated for that instance).
 *  \param[in] Side        CDD_CMPSS_SIDE_HIGH or CDD_CMPSS_SIDE_LOW.
 *  \param[in] Source      EPWM whose SYNCPER blanks this comparator output, from the device-scoped
 *                         choices generated in Cdd_Cmpss_Cfg.h.
 *  \return E_OK on success, E_NOT_OK on DET error.
 *********************************************************************************************************************/
FUNC(Std_ReturnType, CDD_CMPSS_CODE)
Cdd_Cmpss_ConfigBlankingSource(VAR(uint8, AUTOMATIC) InstanceId, VAR(Cdd_Cmpss_CompSideType, AUTOMATIC) Side,
                               VAR(Cdd_Cmpss_EpwmSourceType, AUTOMATIC) Source);

/* Design: MCAL-CMPSS-D030 */
/** \brief Enable or disable blanking for one comparator side.
 *
 *  Enables or disables output blanking for this comparator side.
 *
 *  \note If COMPLOCK.DACCTL is set, hardware silently ignores this write. Cdd_Cmpss_ApplyLock()
 *        is the only function that manages COMPLOCK; there is no runtime lock-check or E_LOCKED
 *        return.
 *
 *  \param[in] InstanceId  Symbolic name of the target CMPSS instance (the
 *                         Cdd_CmpssConf_CddCmpssHwInstance_<name> constant generated for that instance).
 *  \param[in] Side        CDD_CMPSS_SIDE_HIGH or CDD_CMPSS_SIDE_LOW.
 *  \param[in] Enable      TRUE to enable blanking, FALSE to disable.
 *  \return E_OK on success, E_NOT_OK on DET error.
 *********************************************************************************************************************/
FUNC(Std_ReturnType, CDD_CMPSS_CODE)
Cdd_Cmpss_SetBlankingEnable(VAR(uint8, AUTOMATIC) InstanceId, VAR(Cdd_Cmpss_CompSideType, AUTOMATIC) Side,
                            VAR(boolean, AUTOMATIC) Enable);

/* Design: MCAL-CMPSS-D031 */
/** \brief Configure the Diode Emulation active source — module-level, applies to BOTH DAC channels.
 *
 *  \note If COMPLOCK.DACCTL is set, hardware silently ignores this write. Cdd_Cmpss_ApplyLock()
 *        is the only function that manages COMPLOCK; there is no runtime lock-check or E_LOCKED
 *        return.
 *
 *  \param[in] InstanceId  Symbolic name of the target CMPSS instance (the
 *                         Cdd_CmpssConf_CddCmpssHwInstance_<name> constant generated for that instance).
 *  \param[in] Source      EPWM whose DEACTIVE signal trips DE mode, from the device-scoped choices
 *                         generated in Cdd_Cmpss_Cfg.h.
 *  \return E_OK on success, E_NOT_OK on DET error.
 *********************************************************************************************************************/
FUNC(Std_ReturnType, CDD_CMPSS_CODE)
Cdd_Cmpss_ConfigDEActiveSource(VAR(uint8, AUTOMATIC) InstanceId, VAR(Cdd_Cmpss_EpwmSourceType, AUTOMATIC) Source);

/* Design: MCAL-CMPSS-D032 */
/** \brief Enable or disable Diode Emulation mode — module-level, applies to BOTH DAC channels.
 *
 *  \note If COMPLOCK.DACCTL is set, hardware silently ignores this write. Cdd_Cmpss_ApplyLock()
 *        is the only function that manages COMPLOCK; there is no runtime lock-check or E_LOCKED
 *        return.
 *
 *  \param[in] InstanceId  Symbolic name of the target CMPSS instance (the
 *                         Cdd_CmpssConf_CddCmpssHwInstance_<name> constant generated for that instance).
 *  \param[in] Enable      TRUE to enable DE mode, FALSE to disable.
 *  \return E_OK on success, E_NOT_OK on DET error.
 *********************************************************************************************************************/
FUNC(Std_ReturnType, CDD_CMPSS_CODE)
Cdd_Cmpss_SetDEModeEnable(VAR(uint8, AUTOMATIC) InstanceId, VAR(boolean, AUTOMATIC) Enable);

/* Design: MCAL-CMPSS-D033 */
/** \brief Apply write-protection locks to the CMPSS instance's configuration registers (write-once —
 *  cannot be cleared until device reset).
 *
 *  \param[in] InstanceId  Symbolic name of the target CMPSS instance (the
 *                         Cdd_CmpssConf_CddCmpssHwInstance_<name> constant generated for that instance).
 *  \param[in] LockMask    OR-combination of Cdd_Cmpss_LockMaskType values.
 *  \return E_OK on success, E_NOT_OK on DET error.
 *********************************************************************************************************************/
FUNC(Std_ReturnType, CDD_CMPSS_CODE)
Cdd_Cmpss_ApplyLock(VAR(uint8, AUTOMATIC) InstanceId, VAR(uint8, AUTOMATIC) LockMask);

/* Design: MCAL-CMPSS-D034 */
/** \brief Configure trip output routing for one comparator side.
 *
 *  Must be called after the filter has been initialized via Cdd_Cmpss_InitFilter().
 *
 *  \note If COMPLOCK.COMPCTL is set, hardware silently ignores this write. Cdd_Cmpss_ApplyLock()
 *        is the only function that manages COMPLOCK; there is no runtime lock-check or E_LOCKED
 *        return.
 *  \note If this side's async bypass (AsyncEn, see Cdd_Cmpss_ConfigComparator()) is CURRENTLY
 *        enabled, CompOutputCfg must set CtripSel or CtripoutSel to CDD_CMPSS_TRIP_SEL_LATCHED
 *        on at least one of the two, or this call is DET-rejected with CDD_CMPSS_E_PARAM_VALUE —
 *        leaving AsyncEn enabled with neither field LATCHED would make it a hardware no-op.
 *        Call Cdd_Cmpss_ConfigComparator() with AsyncEn=FALSE first if non-latched routing is
 *        required.
 *
 *  \param[in] InstanceId     Symbolic name of the target CMPSS instance (the
 *                            Cdd_CmpssConf_CddCmpssHwInstance_<name> constant generated for that instance).
 *  \param[in] Side           CDD_CMPSS_SIDE_HIGH or CDD_CMPSS_SIDE_LOW.
 *  \param[in] CompOutputCfg  Pointer to output routing configuration.
 *  \return E_OK on success, E_NOT_OK on DET error.
 *********************************************************************************************************************/
FUNC(Std_ReturnType, CDD_CMPSS_CODE)
Cdd_Cmpss_ConfigOutputs(VAR(uint8, AUTOMATIC) InstanceId, VAR(Cdd_Cmpss_CompSideType, AUTOMATIC) Side,
                        P2CONST(Cdd_Cmpss_CompOutputCfgType, AUTOMATIC, CDD_CMPSS_APPL_CONST) CompOutputCfg);

/* Design: MCAL-CMPSS-D035 */
/** \brief Initialize the digital filter for one side and clear the associated latch.
 *
 *  Must be called after Cdd_Cmpss_ConfigFilter() to complete the filter initialization sequence.
 *  Restarts the digital filter's majority-vote state and clears this side's output latch in one
 *  call.
 *
 *  \note COMPLOCK.CTRIP locks write-access to CTRIPxFILTCTL/CTRIPxFILCLKCTLx only — if that bit is
 *        set, the FILINIT write is hardware-ignored, but COMPSTSCLR is not covered by any
 *        COMPLOCK bit, so the latch-clear write always takes effect regardless of lock state.
 *        Cdd_Cmpss_ApplyLock() is the only function that manages COMPLOCK; there is no runtime
 *        lock-check or E_LOCKED return.
 *
 *  \param[in] InstanceId  Symbolic name of the target CMPSS instance (the
 *                         Cdd_CmpssConf_CddCmpssHwInstance_<name> constant generated for that instance).
 *  \param[in] Side        CDD_CMPSS_SIDE_HIGH or CDD_CMPSS_SIDE_LOW.
 *  \return E_OK on success, E_NOT_OK on DET error.
 *********************************************************************************************************************/
FUNC(Std_ReturnType, CDD_CMPSS_CODE)
Cdd_Cmpss_InitFilter(VAR(uint8, AUTOMATIC) InstanceId, VAR(Cdd_Cmpss_CompSideType, AUTOMATIC) Side);

/*********************************************************************************************************************
 *  Exported Inline Function Definitions and Function-Like Macros
 *********************************************************************************************************************/

#ifdef __cplusplus
}
#endif

/**
 *  @}
 */

#endif /* CDD_CMPSS_H */

/*********************************************************************************************************************
 *  End of File: Cdd_Cmpss.h
 *********************************************************************************************************************/

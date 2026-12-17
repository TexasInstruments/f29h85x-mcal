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
 *  File:       Cdd_Cmpss_Cfg.h
 *  Generator:  Elektrobit Tresos
 *
 *  Description:  This file contains generated configuration header file 
 *********************************************************************************************************************/

#ifndef CDD_CMPSS_CFG_H
#define CDD_CMPSS_CFG_H

#ifdef __cplusplus
extern "C" {
#endif


/*********************************************************************************************************************
 * Header Files
 *********************************************************************************************************************/
#include "Std_Types.h"

/*********************************************************************************************************************
 * Version Check (if required)
 *********************************************************************************************************************/

/*********************************************************************************************************************
 * Exported Preprocessor #define Constants
 *********************************************************************************************************************/
#ifndef DOXYGEN_SHOULD_SKIP_THIS

/** \brief CDD CMPSS configuration major version */
#define CDD_CMPSS_CFG_MAJOR_VERSION         (1U)
/** \brief CDD CMPSS configuration minor version */
#define CDD_CMPSS_CFG_MINOR_VERSION         (0U)
/** \brief CDD CMPSS configuration patch version */
#define CDD_CMPSS_CFG_PATCH_VERSION         (1U)


/* Design: MCAL-42166, MCAL-42184 */
/** \brief Enable/Disable Development Error Detection */
#define CDD_CMPSS_DEV_ERROR_DETECT          (STD_ON)

/* Design: MCAL-42185 */
/** \brief Enable/Disable GetVersionInfo API */
#define CDD_CMPSS_GET_VERSION_INFO_API      (STD_ON)

/** \brief Pre-compile configuration variant */
#define CDD_CMPSS_PRE_COMPILE_VARIANT       (STD_ON)

/** \brief Pre compile variant configuration */
#define CDD_CMPSS_PRE_COMPILE_VARIANT_CONFIG Cdd_Cmpss_Config

/** \brief Number of configured CMPSS hardware instances */
#define CDD_CMPSS_HW_INSTANCE_COUNT         ((uint8)1U)
#endif /* DOXYGEN_SHOULD_SKIP_THIS */

/*********************************************************************************************************************
 * Exported Preprocessor #define Macros
 *********************************************************************************************************************/

#define Cdd_CmpssConf_CddCmpssHwInstance_CddCmpssHwInstance_0          0U


/*********************************************************************************************************************
 * Exported Type Declarations
 *********************************************************************************************************************/

/** \brief EPWM source identifiers for CMPSS ramp, blanking, and DE-active selectors.
 *         One enumerator per EPWM instance available on the device, numbered 1-based
 *         (CDD_CMPSS_SOURCE_EPWM1 .. CDD_CMPSS_SOURCE_EPWMn). */
typedef enum
{
    CDD_CMPSS_SOURCE_EPWM1 = 0U,
    CDD_CMPSS_SOURCE_EPWM2 = 1U,
    CDD_CMPSS_SOURCE_EPWM3 = 2U,
    CDD_CMPSS_SOURCE_EPWM4 = 3U,
    CDD_CMPSS_SOURCE_EPWM5 = 4U,
    CDD_CMPSS_SOURCE_EPWM6 = 5U,
    CDD_CMPSS_SOURCE_EPWM7 = 6U,
    CDD_CMPSS_SOURCE_EPWM8 = 7U,
    CDD_CMPSS_SOURCE_EPWM9 = 8U,
    CDD_CMPSS_SOURCE_EPWM10 = 9U,
    CDD_CMPSS_SOURCE_EPWM11 = 10U,
    CDD_CMPSS_SOURCE_EPWM12 = 11U,
    CDD_CMPSS_SOURCE_EPWM13 = 12U,
    CDD_CMPSS_SOURCE_EPWM14 = 13U,
    CDD_CMPSS_SOURCE_EPWM15 = 14U,
    CDD_CMPSS_SOURCE_EPWM16 = 15U,
    CDD_CMPSS_SOURCE_EPWM17 = 16U,
    CDD_CMPSS_SOURCE_EPWM18 = 17U,
} Cdd_Cmpss_EpwmSourceType;

/** \brief Forward declaration of the CMPSS configuration structure */
struct Cdd_Cmpss_ConfigTag;

/*********************************************************************************************************************
 * Exported Object Declarations
 *********************************************************************************************************************/

/** \brief Pre-compile configuration object - defined in Cdd_Cmpss_Cfg.c */
extern CONST(struct Cdd_Cmpss_ConfigTag, CDD_CMPSS_CONFIG_DATA) Cdd_Cmpss_Config;

/*********************************************************************************************************************
 *  Exported Function Prototypes
 *********************************************************************************************************************/

/*********************************************************************************************************************
 *  Exported Inline Function Definitions and Function-Like Macros
 *********************************************************************************************************************/

#ifdef __cplusplus
}
#endif

#endif /* CDD_CMPSS_CFG_H */

/*********************************************************************************************************************
 *  End of File: Cdd_Cmpss_Cfg.h
 *********************************************************************************************************************/

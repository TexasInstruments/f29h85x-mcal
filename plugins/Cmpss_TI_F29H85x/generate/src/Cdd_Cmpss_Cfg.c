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
 *  File:       Cdd_Cmpss_Cfg.c
 *  Generator:  Elektrobit Tresos
 *
 *  Description:  This file contains generated configuration data
 *********************************************************************************************************************/

/*
 * Design: DR-181, DR-182, DR-183, DR-184, DR-185, DR-186, DR-187, DR-188, DR-189, DR-190
 * Design: DR-191, DR-192, DR-193, DR-194, DR-195, DR-196, DR-197, DR-198, DR-199, DR-200
 * Design: DR-201, DR-202, DR-203, DR-204, DR-205, DR-206, DR-207, DR-208, DR-209, DR-210
 * Design: DR-211, DR-212, DR-213, DR-214, DR-215, DR-216, DR-217, DR-218, DR-219, DR-220
 * Design: DR-221, DR-222, DR-223, DR-224, DR-225, DR-226, DR-227, DR-228, DR-229, DR-230
 * Design: DR-231
 */

[!AUTOSPACING!]

/*********************************************************************************************************************
 * Header Files
 *********************************************************************************************************************/
#include "Cdd_Cmpss.h"
#include "hw_memmap.h"

/*********************************************************************************************************************
 * Version Check (if required)
 *********************************************************************************************************************/
[!SELECT "as:modconf('Cdd_Cmpss/Cdd')[as:path(node:dtos(.))='/TI_F29H85x/Cdd_Cmpss/Cdd']"!]
#if ((CDD_CMPSS_SW_MAJOR_VERSION != ([!"substring-before($moduleSoftwareVer,'.')"!]U)) || \
     (CDD_CMPSS_SW_MINOR_VERSION != ([!"substring-before(substring-after($moduleSoftwareVer,'.'),'.')"!]U)))
#error "Version numbers of Cdd_Cmpss_Cfg.c and Cdd_Cmpss.h are inconsistent!"
#endif

#if ((CDD_CMPSS_CFG_MAJOR_VERSION != ([!"substring-before($moduleSoftwareVer,'.')"!]U)) || \
     (CDD_CMPSS_CFG_MINOR_VERSION != ([!"substring-before(substring-after($moduleSoftwareVer,'.'),'.')"!]U)))
#error "Version numbers of Cdd_Cmpss_Cfg.c and Cdd_Cmpss_Cfg.h are inconsistent!"
#endif
[!ENDSELECT!]

/*********************************************************************************************************************
 * Local Preprocessor #define Constants
 *********************************************************************************************************************/

/*********************************************************************************************************************
 * Local Preprocessor #define Macros
 *********************************************************************************************************************/

/*********************************************************************************************************************
 * Local Type Declarations
 *********************************************************************************************************************/

/*********************************************************************************************************************
 * Exported Object Definitions
 *********************************************************************************************************************/

[!SELECT "as:modconf('Cdd_Cmpss/Cdd')[as:path(node:dtos(.))='/TI_F29H85x/Cdd_Cmpss/Cdd']"!]
#define CDD_CMPSS_START_SEC_CONFIG_DATA
#include "Cdd_Cmpss_MemMap.h"

[!VAR "NumInstances" = "num:i(count(CddCmpssConfigSet/CddCmpssHwInstance/*))"!]

/* Forward declaration — the initialized array is defined below under Local Object Definitions */
static CONST(Cdd_Cmpss_HwInstanceCfgType, CDD_CMPSS_CONFIG_DATA) Cdd_Cmpss_InstCfg[[!"$NumInstances"!]U];

/* Top-level pre-compile configuration object */
CONST(struct Cdd_Cmpss_ConfigTag, CDD_CMPSS_CONFIG_DATA) Cdd_Cmpss_Config =
{
    .InstanceCount = [!"$NumInstances"!]U,
    .InstCfg       = Cdd_Cmpss_InstCfg
};

#define CDD_CMPSS_STOP_SEC_CONFIG_DATA
#include "Cdd_Cmpss_MemMap.h"

/*********************************************************************************************************************
 * Local Object Definitions
 *********************************************************************************************************************/

#define CDD_CMPSS_START_SEC_CONFIG_DATA
#include "Cdd_Cmpss_MemMap.h"

/* Per-instance hardware configuration array */
static CONST(Cdd_Cmpss_HwInstanceCfgType, CDD_CMPSS_CONFIG_DATA)
    Cdd_Cmpss_InstCfg[[!"$NumInstances"!]U] =
{
[!VAR "InstIdx" = "0"!]
[!LOOP "CddCmpssConfigSet/CddCmpssHwInstance/*"!]
[!IF "$InstIdx > 0"!]
,
[!ENDIF!]
    /* Instance [!"$InstIdx"!]: [!"node:name(.)"!] */
    {
        [!IF "node:refvalid(CddCmpssHwInstanceRef)"!]
        .BaseAddress = (uint32)([!"node:value(node:ref(CddCmpssHwInstanceRef)/BaseAddr)"!]),
        [!ELSE!]
        [!ERROR!]CddCmpssHwInstance "[!"node:name(.)"!]" (array index [!"$InstIdx"!]) has an unresolved CddCmpssHwInstanceRef - no BaseAddr allocation found in the ResourceAllocator for this instance. Assign a valid ResourceAllocator CMPSS instance to CddCmpssHwInstanceRef before generating.[!ENDERROR!]
        [!ENDIF!]
        [!IF "node:refvalid(CddCmpssHwInstanceRef)"!]
        [!IF "not(node:exists(concat(node:path(node:ref(CddCmpssHwInstanceRef)),'/CMPSSHPMuxSelect')))"!]
        [!ERROR!]CddCmpssHwInstance "[!"node:name(.)"!]" (array index [!"$InstIdx"!]): the ResourceAllocator instance referenced by CddCmpssHwInstanceRef has no CMPSSHPMuxSelect entry - the autocalculated HP mux value fell back to a default instead of resolving. Verify the ResourceAllocator resource file for this device/package defines CMPSSHPMuxSelect for this CMPSS instance.[!ENDERROR!]
        [!ENDIF!]
        [!IF "not(node:exists(concat(node:path(node:ref(CddCmpssHwInstanceRef)),'/CMPSSLPMuxSelect')))"!]
        [!ERROR!]CddCmpssHwInstance "[!"node:name(.)"!]" (array index [!"$InstIdx"!]): the ResourceAllocator instance referenced by CddCmpssHwInstanceRef has no CMPSSLPMuxSelect entry - the autocalculated LP mux value fell back to a default instead of resolving. Verify the ResourceAllocator resource file for this device/package defines CMPSSLPMuxSelect for this CMPSS instance.[!ENDERROR!]
        [!ENDIF!]
        [!IF "not(node:exists(concat(node:path(node:ref(CddCmpssHwInstanceRef)),'/CMPSSHNMuxSelect')))"!]
        [!ERROR!]CddCmpssHwInstance "[!"node:name(.)"!]" (array index [!"$InstIdx"!]): the ResourceAllocator instance referenced by CddCmpssHwInstanceRef has no CMPSSHNMuxSelect entry - the autocalculated HN mux value fell back to a default instead of resolving. Verify the ResourceAllocator resource file for this device/package defines CMPSSHNMuxSelect for this CMPSS instance.[!ENDERROR!]
        [!ENDIF!]
        [!IF "not(node:exists(concat(node:path(node:ref(CddCmpssHwInstanceRef)),'/CMPSSLNMuxSelect')))"!]
        [!ERROR!]CddCmpssHwInstance "[!"node:name(.)"!]" (array index [!"$InstIdx"!]): the ResourceAllocator instance referenced by CddCmpssHwInstanceRef has no CMPSSLNMuxSelect entry - the autocalculated LN mux value fell back to a default instead of resolving. Verify the ResourceAllocator resource file for this device/package defines CMPSSLNMuxSelect for this CMPSS instance.[!ENDERROR!]
        [!ENDIF!]
        [!ENDIF!]
        .HysLevel    = [!"CddCmpssHysteresis"!],
        .XtrigCfg    = [!"CddCmpssXtrigCfg"!],
        .DacRef      = [!"CddCmpssCommonDacCfg/CddCmpssDacRef"!],
        .SwLoadSel   = [!"CddCmpssCommonDacCfg/CddCmpssSwLoadSel"!],
        .FreeSoft    = [!"CddCmpssCommonRampCfg/CddCmpssFreesoft"!],

        .HighCompCfg =
        {
            .Source  = [!"CddCmpssHighCompCfg/CddCmpssSource"!],
            .Invert  = [!IF "CddCmpssHighCompCfg/CddCmpssInvert"!]TRUE[!ELSE!]FALSE[!ENDIF!],
            .AsyncEn = [!IF "CddCmpssHighCompCfg/CddCmpssAsyncEn"!]TRUE[!ELSE!]FALSE[!ENDIF!]
        },

        .LowCompCfg =
        {
            .Source  = [!"CddCmpssLowCompCfg/CddCmpssSource"!],
            .Invert  = [!IF "CddCmpssLowCompCfg/CddCmpssInvert"!]TRUE[!ELSE!]FALSE[!ENDIF!],
            .AsyncEn = [!IF "CddCmpssLowCompCfg/CddCmpssAsyncEn"!]TRUE[!ELSE!]FALSE[!ENDIF!]
        },

        .HighOutputCfg =
        {
            .CtripSel    = [!"CddCmpssHighOutputCfg/CddCmpssCtripSel"!],
            .CtripoutSel = [!"CddCmpssHighOutputCfg/CddCmpssCtripoutSel"!]
        },

        .LowOutputCfg =
        {
            .CtripSel    = [!"CddCmpssLowOutputCfg/CddCmpssCtripSel"!],
            .CtripoutSel = [!"CddCmpssLowOutputCfg/CddCmpssCtripoutSel"!]
        },

        .HighDacCfg =
        {
            .InitValue   = [!"num:i(CddCmpssHighDacCfg/CddCmpssInitValue)"!]U,
            .DacSource   = [!"CddCmpssHighDacCfg/CddCmpssDacSource"!],
            .InitValueDE = [!"num:i(CddCmpssHighDacCfg/CddCmpssInitValueDE)"!]U
        },

        .LowDacCfg =
        {
            .InitValue   = [!"num:i(CddCmpssLowDacCfg/CddCmpssInitValue)"!]U,
            .DacSource   = [!"CddCmpssLowDacCfg/CddCmpssDacSource"!],
            .InitValueDE = [!"num:i(CddCmpssLowDacCfg/CddCmpssInitValueDE)"!]U
        },

        .HighRampCfg =
        {
            .Enable     = [!IF "CddCmpssHighRampCfg/CddCmpssHighRampEnable"!]TRUE[!ELSE!]FALSE[!ENDIF!],
            .Dir        = [!"CddCmpssHighRampCfg/CddCmpssHighRampDir"!],
            .Source     = CDD_CMPSS_SOURCE_[!"substring-before(CddCmpssHighRampCfg/CddCmpssHighRampSource,'SYNCPER')"!],
            .RefVal     = [!"num:i(CddCmpssHighRampCfg/CddCmpssHighRampRefVal)"!]U,
            .StepVal    = [!"num:i(CddCmpssHighRampCfg/CddCmpssHighRampStepVal)"!]U,
            .ClkDiv     = [!"num:i(CddCmpssHighRampCfg/CddCmpssHighRampClkDiv)"!]U,
            .Delay      = [!"num:i(CddCmpssHighRampCfg/CddCmpssHighRampDelay)"!]U,
            .LoadSel    = [!"CddCmpssHighRampCfg/CddCmpssHighRampLoadSel"!]
        },

        .LowRampCfg =
        {
            .Enable     = [!IF "CddCmpssLowRampCfg/CddCmpssLowRampEnable"!]TRUE[!ELSE!]FALSE[!ENDIF!],
            .Dir        = [!"CddCmpssLowRampCfg/CddCmpssLowRampDir"!],
            .Source     = CDD_CMPSS_SOURCE_[!"substring-before(CddCmpssLowRampCfg/CddCmpssLowRampSource,'SYNCPER')"!],
            .RefVal     = [!"num:i(CddCmpssLowRampCfg/CddCmpssLowRampRefVal)"!]U,
            .StepVal    = [!"num:i(CddCmpssLowRampCfg/CddCmpssLowRampStepVal)"!]U,
            .ClkDiv     = [!"num:i(CddCmpssLowRampCfg/CddCmpssLowRampClkDiv)"!]U,
            .Delay      = [!"num:i(CddCmpssLowRampCfg/CddCmpssLowRampDelay)"!]U,
            .LoadSel    = [!"CddCmpssLowRampCfg/CddCmpssLowRampLoadSel"!]
        },

        .HighFilterCfg =
        {
            .Enable      = [!IF "CddCmpssHighFilterCfg/CddCmpssHighFilterEnable"!]TRUE[!ELSE!]FALSE[!ENDIF!],
            .FiltInSel   = [!IF "CddCmpssHighFilterCfg/CddCmpssHighFiltInSel = 'CDD_CMPSS_FILTIN_EXT_FILTIN_H'"!]1[!ELSE!]0[!ENDIF!]U,
            .SampWin     = [!"num:i(CddCmpssHighFilterCfg/CddCmpssHighSampWin)"!]U,
            .Thresh      = [!"num:i(CddCmpssHighFilterCfg/CddCmpssHighThresh)"!]U,
            .ClkPrescale = [!"num:i(CddCmpssHighFilterCfg/CddCmpssHighClkPrescale)"!]U
        },

        .LowFilterCfg =
        {
            .Enable      = [!IF "CddCmpssLowFilterCfg/CddCmpssLowFilterEnable"!]TRUE[!ELSE!]FALSE[!ENDIF!],
            .FiltInSel   = [!IF "CddCmpssLowFilterCfg/CddCmpssLowFiltInSel = 'CDD_CMPSS_FILTIN_EXT_FILTIN_L'"!]1[!ELSE!]0[!ENDIF!]U,
            .SampWin     = [!"num:i(CddCmpssLowFilterCfg/CddCmpssLowSampWin)"!]U,
            .Thresh      = [!"num:i(CddCmpssLowFilterCfg/CddCmpssLowThresh)"!]U,
            .ClkPrescale = [!"num:i(CddCmpssLowFilterCfg/CddCmpssLowClkPrescale)"!]U
        },

        .HighBlankCfg =
        {
            .Enable     = [!IF "CddCmpssHighBlankCfg/CddCmpssBlankEnable"!]TRUE[!ELSE!]FALSE[!ENDIF!],
            .Source     = CDD_CMPSS_SOURCE_[!"substring-before(CddCmpssHighBlankCfg/CddCmpssBlankSource,'BLANK')"!]
        },

        .LowBlankCfg =
        {
            .Enable     = [!IF "CddCmpssLowBlankCfg/CddCmpssBlankEnable"!]TRUE[!ELSE!]FALSE[!ENDIF!],
            .Source     = CDD_CMPSS_SOURCE_[!"substring-before(CddCmpssLowBlankCfg/CddCmpssBlankSource,'BLANK')"!]
        },

        .DeModeCfg =
        {
            .Enable    = [!IF "CddCmpssDeModeCfg/CddCmpssDEEnable"!]TRUE[!ELSE!]FALSE[!ENDIF!],
            .ActiveSel = CDD_CMPSS_SOURCE_[!"substring-before(CddCmpssDeModeCfg/CddCmpssDEActiveSel,'DEACTIVE')"!]
        }
    }
[!VAR "InstIdx" = "$InstIdx + 1"!]
[!ENDLOOP!]
};

#define CDD_CMPSS_STOP_SEC_CONFIG_DATA
#include "Cdd_Cmpss_MemMap.h"

[!ENDSELECT!]

/*********************************************************************************************************************
 *  Local Function Prototypes
 *********************************************************************************************************************/

/*********************************************************************************************************************
 *  Local Inline Function Definitions and Function-Like Macros
 *********************************************************************************************************************/

/*********************************************************************************************************************
 *  External Functions Definition
 *********************************************************************************************************************/

/*********************************************************************************************************************
 *  Local Functions Definition
 *********************************************************************************************************************/

/*********************************************************************************************************************
 *  End of File: Cdd_Cmpss_Cfg.c
 *********************************************************************************************************************/

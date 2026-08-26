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


/*********************************************************************************************************************
 * Header Files
 *********************************************************************************************************************/
#include "Cdd_Cmpss.h"
#include "hw_memmap.h"

/*********************************************************************************************************************
 * Version Check (if required)
 *********************************************************************************************************************/
#if ((CDD_CMPSS_SW_MAJOR_VERSION != (1U)) || \
     (CDD_CMPSS_SW_MINOR_VERSION != (0U)))
#error "Version numbers of Cdd_Cmpss_Cfg.c and Cdd_Cmpss.h are inconsistent!"
#endif

#if ((CDD_CMPSS_CFG_MAJOR_VERSION != (1U)) || \
     (CDD_CMPSS_CFG_MINOR_VERSION != (0U)))
#error "Version numbers of Cdd_Cmpss_Cfg.c and Cdd_Cmpss_Cfg.h are inconsistent!"
#endif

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

#define CDD_CMPSS_START_SEC_CONFIG_DATA
#include "Cdd_Cmpss_MemMap.h"


/* Forward declaration — the initialized array is defined below under Local Object Definitions */
static CONST(Cdd_Cmpss_HwInstanceCfgType, CDD_CMPSS_CONFIG_DATA) Cdd_Cmpss_InstCfg[1U];

/* Top-level pre-compile configuration object */
CONST(struct Cdd_Cmpss_ConfigTag, CDD_CMPSS_CONFIG_DATA) Cdd_Cmpss_Config =
{
    .InstanceCount = 1U,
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
    Cdd_Cmpss_InstCfg[1U] =
{
    /* Instance 0.0: CddCmpssHwInstance_0 */
    {
        .BaseAddress = (uint32)(CMPSS1_BASE_FRAME(0U)),
        .HysLevel    = CDD_CMPSS_HYS_NONE,
        .XtrigCfg    = CDD_CMPSS_XTRIG_INDEPENDENT,
        .DacRef      = CDD_CMPSS_DAC_REF_VDDA,
        .SwLoadSel   = CDD_CMPSS_DAC_LOAD_SYSCLK,
        .FreeSoft    = CDD_CMPSS_FREESOFT_STOP,

        .HighCompCfg =
        {
            .Source  = CDD_CMPSS_COMP_SOURCE_DAC,
            .Invert  =FALSE,
            .AsyncEn =FALSE        },

        .LowCompCfg =
        {
            .Source  = CDD_CMPSS_COMP_SOURCE_DAC,
            .Invert  =FALSE,
            .AsyncEn =FALSE        },

        .HighOutputCfg =
        {
            .CtripSel    = CDD_CMPSS_TRIP_SEL_LATCHED,
            .CtripoutSel = CDD_CMPSS_TRIP_SEL_LATCHED
        },

        .LowOutputCfg =
        {
            .CtripSel    = CDD_CMPSS_TRIP_SEL_ASYNC,
            .CtripoutSel = CDD_CMPSS_TRIP_SEL_ASYNC
        },

        .HighDacCfg =
        {
            .InitValue   = 4095U,
            .DacSource   = CDD_CMPSS_DAC_SOURCE_SHADOW,
            .InitValueDE = 0U
        },

        .LowDacCfg =
        {
            .InitValue   = 0U,
            .DacSource   = CDD_CMPSS_DAC_SOURCE_SHADOW,
            .InitValueDE = 0U
        },

        .HighRampCfg =
        {
            .Enable     =FALSE,
            .Dir        = CDD_CMPSS_RAMP_DIR_DECREMENT,
            .Source     = CDD_CMPSS_SOURCE_EPWM1,
            .RefVal     = 0U,
            .StepVal    = 0U,
            .ClkDiv     = 0U,
            .Delay      = 0U,
            .LoadSel    = CDD_CMPSS_RAMP_LOAD_FROM_ACTIVE
        },

        .LowRampCfg =
        {
            .Enable     =FALSE,
            .Dir        = CDD_CMPSS_RAMP_DIR_DECREMENT,
            .Source     = CDD_CMPSS_SOURCE_EPWM1,
            .RefVal     = 0U,
            .StepVal    = 0U,
            .ClkDiv     = 0U,
            .Delay      = 0U,
            .LoadSel    = CDD_CMPSS_RAMP_LOAD_FROM_ACTIVE
        },

        .HighFilterCfg =
        {
            .Enable      =FALSE,
            .FiltInSel   =0U,
            .SampWin     = 0U,
            .Thresh      = 0U,
            .ClkPrescale = 0U
        },

        .LowFilterCfg =
        {
            .Enable      =FALSE,
            .FiltInSel   =0U,
            .SampWin     = 0U,
            .Thresh      = 0U,
            .ClkPrescale = 0U
        },

        .HighBlankCfg =
        {
            .Enable     =FALSE,
            .Source     = CDD_CMPSS_SOURCE_EPWM1
        },

        .LowBlankCfg =
        {
            .Enable     =FALSE,
            .Source     = CDD_CMPSS_SOURCE_EPWM1
        },

        .DeModeCfg =
        {
            .Enable    =FALSE,
            .ActiveSel = CDD_CMPSS_SOURCE_EPWM1
        }
    }
};

#define CDD_CMPSS_STOP_SEC_CONFIG_DATA
#include "Cdd_Cmpss_MemMap.h"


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

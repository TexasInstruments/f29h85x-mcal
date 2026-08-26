/*********************************************************************************************************************
 *  COPYRIGHT
 *  ------------------------------------------------------------------------------------------------------------------
 *  \verbatim
 *
 *   TEXAS INSTRUMENTS TEXT FILE LICENSE
 *
 *   Copyright (c) 2024 Texas Instruments Incorporated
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
 *  File:       Det.c
 *  Generator:  None
 *
 *  Description:  Development Error Tracer source file.
 *                This source code is for reference only, it should not be used as-is in a 
 *                typical customer applications
 *********************************************************************************************************************/

/*********************************************************************************************************************
 * Header Files
 *********************************************************************************************************************/
#include "Det.h"
#ifndef SKIP_APPUTILS
#include "AppUtils.h"
#endif

/*********************************************************************************************************************
 * Version Check (if required)
 *********************************************************************************************************************/
/* AUTOSAR version information check has to match definition in header file */
#if ((DET_AR_RELEASE_MAJOR_VERSION != (0x04U)) || \
     (DET_AR_RELEASE_MINOR_VERSION != (0x03U)) || \
     (DET_AR_RELEASE_REVISION_VERSION != (0x01U)))
    #error "DET: AUTOSAR Version Numbers of DET are different"
#endif

/* Vendor specific version information is BCD coded */
#if ((DET_SW_MAJOR_VERSION != (1U)) || (DET_SW_MINOR_VERSION != (0U)))
    #error "Version numbers of Det.c and Det.h are inconsistent!"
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

/*********************************************************************************************************************
 * Local Object Definitions
 *********************************************************************************************************************/

/*********************************************************************************************************************
 *  Local Function Prototypes
 *********************************************************************************************************************/

/*********************************************************************************************************************
 *  Local Inline Function Definitions and Function-Like Macros
 *********************************************************************************************************************/

/*********************************************************************************************************************
 *  External Functions Definition
 *********************************************************************************************************************/
#define DET_START_SEC_CODE
#include "Det_MemMap.h"

FUNC(Std_ReturnType, DET_CODE) Det_ReportError(VAR(uint16, DET_DATA) ModuleId, VAR(uint8, DET_DATA) InstanceId, \
VAR(uint8, DET_DATA) ApiId, VAR(uint8, DET_DATA) ErrorId)
{
#ifndef SKIP_APPUTILS
    AppUtils_Printf(" Module ID         : %u\n\r", ModuleId);
    AppUtils_Printf(" Instance ID       : %u\n\r", InstanceId);
    AppUtils_Printf(" Api Id            : %u\n\r", ApiId);
    AppUtils_Printf(" ErrorId           : %u\n\r", ErrorId);
    AppUtils_Printf(" \n\r");
#endif
    while(1);
    return E_OK;
}

FUNC(Std_ReturnType, DET_CODE) Det_ReportRuntimeError(VAR(uint16, DET_DATA) ModuleId, VAR(uint8, DET_DATA) InstanceId, \
VAR(uint8, DET_DATA) ApiId, VAR(uint8, DET_DATA) ErrorId)
{
#ifndef SKIP_APPUTILS
    /* System Integrator may implement additional handling for this Run time Error */
    AppUtils_Printf(" Module ID         : %u\n\r", ModuleId);
    AppUtils_Printf(" Instance ID       : %u\n\r", InstanceId);
    AppUtils_Printf(" Api Id            : %u\n\r", ApiId);
    AppUtils_Printf(" ErrorId           : %u\n\r", ErrorId);
    AppUtils_Printf(" \n\r");
#endif
    return E_OK;
}

FUNC(Std_ReturnType, DET_CODE) Det_ReportTransientFault(VAR(uint16, DET_DATA) ModuleId, VAR(uint8, DET_DATA) InstanceId, \
VAR(uint8, DET_DATA) ApiId, VAR(uint8, DET_DATA) FaultId)
{
#ifndef SKIP_APPUTILS
    /* System Integrator may implement additional handling for this Transient Fault */
    AppUtils_Printf(" Module Id         : %u\n\r", ModuleId);
    AppUtils_Printf(" Instance Id       : %u\n\r", InstanceId);
    AppUtils_Printf(" Api Id            : %u\n\r", ApiId);
    AppUtils_Printf(" Fault Id          : %u\n\r", FaultId);
    AppUtils_Printf(" \n\r");
#endif
    return (E_OK);
}

#define DET_STOP_SEC_CODE
#include "Det_MemMap.h"

/*********************************************************************************************************************
 *  Local Functions Definition
 *********************************************************************************************************************/

/*********************************************************************************************************************
 *  End of File: Det.c
 *********************************************************************************************************************/

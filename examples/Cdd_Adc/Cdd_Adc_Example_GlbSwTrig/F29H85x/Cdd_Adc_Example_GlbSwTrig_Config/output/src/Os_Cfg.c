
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
 *  File:       Os_Cfg.c
 *  Generator:  Elektrobit Tresos
 *
 *  Description:  Os configuration source file.
 *********************************************************************************************************************/

/*********************************************************************************************************************
 * Header Files
 *********************************************************************************************************************/
#include "Std_Types.h"
#include "Mcal_Lib_Cpu.h"
#include "Os.h"

/*********************************************************************************************************************
 * Version Check (if required)
 *********************************************************************************************************************/
#if ((OS_SW_MAJOR_VERSION != (1U)) || (OS_SW_MINOR_VERSION != (0U)))
  #error "Version numbers of Os_Cfg.c and Os.h are inconsistent!"
#endif

#if ( (OS_CFG_MAJOR_VERSION != (1U)) \
    ||(OS_CFG_MINOR_VERSION != (0U)))
  #error "Version numbers of Os_Cfg.c and Os_Cfg.h are inconsistent!"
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
#define OS_START_SEC_CODE
#include "Os_MemMap.h"


#define OS_STOP_SEC_CODE
#include "Os_MemMap.h"

#define OS_START_SEC_CONFIG_DATA
#include "Os_MemMap.h"

/* Os configuration structure */
CONST(struct Os_ConfigType_s, OS_CONFIG_DATA) Os_Config =
{
    .isr_cfg =
    {
        
        [0] =
        {
            .int_id = (Os_IntIdType)87U,
            .int_priority = (Os_IntPriorityType)255U,
            .int_category = (Os_IntCategoryType)CATEGORY_1,
            .int_funcptr = (Os_IsrFuncPtrType)Cdd_Adc_ADCA_Int1Isr,
            .isr_funcptr = (Os_IsrFuncPtrType)Cdd_Adc_ADCA_Int1Isr,
            .link_owner = (uint8)2U,
        },

        [1] =
        {
            .int_id = (Os_IntIdType)88U,
            .int_priority = (Os_IntPriorityType)1U,
            .int_category = (Os_IntCategoryType)CATEGORY_1,
            .int_funcptr = (Os_IsrFuncPtrType)Cdd_Adc_ADCA_Int2Isr,
            .isr_funcptr = (Os_IsrFuncPtrType)Cdd_Adc_ADCA_Int2Isr,
            .link_owner = (uint8)2U,
        },

        [2] =
        {
            .int_id = (Os_IntIdType)92U,
            .int_priority = (Os_IntPriorityType)255U,
            .int_category = (Os_IntCategoryType)CATEGORY_1,
            .int_funcptr = (Os_IsrFuncPtrType)Cdd_Adc_ADCB_Int1Isr,
            .isr_funcptr = (Os_IsrFuncPtrType)Cdd_Adc_ADCB_Int1Isr,
            .link_owner = (uint8)2U,
        },

        [3] =
        {
            .int_id = (Os_IntIdType)93U,
            .int_priority = (Os_IntPriorityType)2U,
            .int_category = (Os_IntCategoryType)CATEGORY_1,
            .int_funcptr = (Os_IsrFuncPtrType)Cdd_Adc_ADCB_Int2Isr,
            .isr_funcptr = (Os_IsrFuncPtrType)Cdd_Adc_ADCB_Int2Isr,
            .link_owner = (uint8)2U,
        },

        [4] =
        {
            .int_id = (Os_IntIdType)97U,
            .int_priority = (Os_IntPriorityType)255U,
            .int_category = (Os_IntCategoryType)CATEGORY_1,
            .int_funcptr = (Os_IsrFuncPtrType)Cdd_Adc_ADCC_Int1Isr,
            .isr_funcptr = (Os_IsrFuncPtrType)Cdd_Adc_ADCC_Int1Isr,
            .link_owner = (uint8)2U,
        },

        [5] =
        {
            .int_id = (Os_IntIdType)98U,
            .int_priority = (Os_IntPriorityType)3U,
            .int_category = (Os_IntCategoryType)CATEGORY_1,
            .int_funcptr = (Os_IsrFuncPtrType)Cdd_Adc_ADCC_Int2Isr,
            .isr_funcptr = (Os_IsrFuncPtrType)Cdd_Adc_ADCC_Int2Isr,
            .link_owner = (uint8)2U,
        },

        [6] =
        {
            .int_id = (Os_IntIdType)102U,
            .int_priority = (Os_IntPriorityType)255U,
            .int_category = (Os_IntCategoryType)CATEGORY_1,
            .int_funcptr = (Os_IsrFuncPtrType)Cdd_Adc_ADCD_Int1Isr,
            .isr_funcptr = (Os_IsrFuncPtrType)Cdd_Adc_ADCD_Int1Isr,
            .link_owner = (uint8)2U,
        },

        [7] =
        {
            .int_id = (Os_IntIdType)107U,
            .int_priority = (Os_IntPriorityType)255U,
            .int_category = (Os_IntCategoryType)CATEGORY_1,
            .int_funcptr = (Os_IsrFuncPtrType)Cdd_Adc_ADCE_Int1Isr,
            .isr_funcptr = (Os_IsrFuncPtrType)Cdd_Adc_ADCE_Int1Isr,
            .link_owner = (uint8)2U,
        },

        [8] =
        {
            .int_id = (Os_IntIdType)86U,
            .int_priority = (Os_IntPriorityType)12U,
            .int_category = (Os_IntCategoryType)CATEGORY_1,
            .int_funcptr = (Os_IsrFuncPtrType)Cdd_Adc_ADCA_PpbEvtIntIsr,
            .isr_funcptr = (Os_IsrFuncPtrType)Cdd_Adc_ADCA_PpbEvtIntIsr,
            .link_owner = (uint8)2U,
        }
    },

    .threshold = (Os_ThresholdType)25U,
    .nmi_cfg = &Os_NmiConfig,
};

const Os_NmiCfgType Os_NmiConfig =
{
    .nmi_callback = (Os_NmiCallbackType)NULL_PTR
};

#define OS_STOP_SEC_CONFIG_DATA
#include "Os_MemMap.h"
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
 
/*********************************************************************************************************************
 *  Local Functions Definition
 *********************************************************************************************************************/

/*********************************************************************************************************************
 *  End of File: Os_Cfg.c
 *********************************************************************************************************************/

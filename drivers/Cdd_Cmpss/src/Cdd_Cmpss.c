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
 *  File:       Cdd_Cmpss.c
 *  Generator:  None
 *
 *  Description:  Public API function bodies for the CDD CMPSS driver.
 *                Contains Init, DeInit, GetVersionInfo, and all runtime APIs.
 *                DET error checks and state validation are performed here before
 *                delegating to private hardware-layer functions in Cdd_Cmpss_Priv.c.
 *********************************************************************************************************************/

/*********************************************************************************************************************
 * Header Files
 *********************************************************************************************************************/
#include "Cdd_Cmpss.h"
#include "Cdd_Cmpss_Priv.h"
#include "SchM_Cdd_Cmpss.h"
#if (STD_ON == CDD_CMPSS_DEV_ERROR_DETECT)
#include "Det.h"
#endif

/*********************************************************************************************************************
 * Version Check (if required)
 *********************************************************************************************************************/

#if ((CDD_CMPSS_AR_RELEASE_MAJOR_VERSION != (4U)) || (CDD_CMPSS_AR_RELEASE_MINOR_VERSION != (3U)) || \
     (CDD_CMPSS_AR_RELEASE_REVISION_VERSION != (1U)))
#error "CDD_CMPSS: AUTOSAR Version Numbers of Cdd_Cmpss.c are different!"
#endif

#if ((CDD_CMPSS_SW_MAJOR_VERSION != (1U)) || (CDD_CMPSS_SW_MINOR_VERSION != (0U)))
#error "CDD_CMPSS: SW Version Numbers of Cdd_Cmpss.c and Cdd_Cmpss.h are not matching!"
#endif

#if ((CDD_CMPSS_CFG_MAJOR_VERSION != (1U)) || (CDD_CMPSS_CFG_MINOR_VERSION != (0U)))
#error "CDD_CMPSS: SW Version Numbers of Cdd_Cmpss.c and Cdd_Cmpss_Cfg.h are not matching!"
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

/* Design: MCAL-42164 */
/* Driver initialisation flag */
#define CDD_CMPSS_START_SEC_VAR_INIT_BOOLEAN
#include "Cdd_Cmpss_MemMap.h"
static VAR(boolean, CDD_CMPSS_VAR_INIT) Cdd_Cmpss_IsInitialized = FALSE;
#define CDD_CMPSS_STOP_SEC_VAR_INIT_BOOLEAN
#include "Cdd_Cmpss_MemMap.h"

/* Design: MCAL-42165 */
/* Pointer to active driver configuration */
#define CDD_CMPSS_START_SEC_VAR_INIT_PTR
#include "Cdd_Cmpss_MemMap.h"
static P2CONST(Cdd_Cmpss_ConfigType, CDD_CMPSS_VAR_INIT, CDD_CMPSS_CONST) Cdd_Cmpss_CfgPtr = NULL_PTR;
#define CDD_CMPSS_STOP_SEC_VAR_INIT_PTR
#include "Cdd_Cmpss_MemMap.h"

/*********************************************************************************************************************
 *  Local Function Prototypes
 *********************************************************************************************************************/
/* Design: MCAL-42237 */

#if (STD_ON == CDD_CMPSS_DEV_ERROR_DETECT)
/** \brief Validate driver init state and bounds-check InstanceId, reporting DET errors as needed.
 *
 *  \param[in] InstanceId  Configuration-array index to validate against CDD_CMPSS_HW_INSTANCE_COUNT.
 *  \param[in] ServiceId   Service ID of the calling function (for DET reporting).
 *  \pre None
 *  \post None
 *  \return E_OK if all checks pass, E_NOT_OK if any DET error was reported.
 *  \retval E_OK     Driver is initialized and InstanceId is in range.
 *  \retval E_NOT_OK Driver is not initialized, or InstanceId is out of range.
 *********************************************************************************************************************/
static FUNC(Std_ReturnType, CDD_CMPSS_CODE)
    Cdd_Cmpss_ValidateInitAndInstanceId(VAR(uint8, AUTOMATIC) InstanceId, VAR(uint8, AUTOMATIC) ServiceId);
#endif

/*********************************************************************************************************************
 *  Local Inline Function Definitions and Function-Like Macros
 *********************************************************************************************************************/

/*********************************************************************************************************************
 *  External Functions Definition
 *********************************************************************************************************************/

#define CDD_CMPSS_START_SEC_CODE
#include "Cdd_Cmpss_MemMap.h"

/* Design: MCAL-42009, MCAL-42010 */
#if (STD_ON == CDD_CMPSS_GET_VERSION_INFO_API)
FUNC(void, CDD_CMPSS_CODE)
Cdd_Cmpss_GetVersionInfo(P2VAR(Std_VersionInfoType, AUTOMATIC, CDD_CMPSS_APPL_DATA) VersionInfoPtr)
{
#if (STD_ON == CDD_CMPSS_DEV_ERROR_DETECT)
    if (NULL_PTR == VersionInfoPtr)
    {
        (void)Det_ReportError(CDD_CMPSS_MODULE_ID, CDD_CMPSS_INSTANCE_ID, CDD_CMPSS_SID_GET_VERSION_INFO,
                              CDD_CMPSS_E_PARAM_POINTER);
    }
    else
#endif
    {
        VersionInfoPtr->vendorID         = CDD_CMPSS_VENDOR_ID;
        VersionInfoPtr->moduleID         = CDD_CMPSS_MODULE_ID;
        VersionInfoPtr->instanceID       = CDD_CMPSS_INSTANCE_ID;
        VersionInfoPtr->sw_major_version = CDD_CMPSS_SW_MAJOR_VERSION;
        VersionInfoPtr->sw_minor_version = CDD_CMPSS_SW_MINOR_VERSION;
        VersionInfoPtr->sw_patch_version = CDD_CMPSS_SW_PATCH_VERSION;
    }
}
#endif /* CDD_CMPSS_GET_VERSION_INFO_API */

/* Design: MCAL-42011, MCAL-42012, MCAL-42013 */
FUNC(void, CDD_CMPSS_CODE)
Cdd_Cmpss_Init(P2CONST(Cdd_Cmpss_ConfigType, AUTOMATIC, CDD_CMPSS_CONST) ConfigPtr)
{
    uint8 inst_idx;
    P2CONST(Cdd_Cmpss_ConfigType, AUTOMATIC, CDD_CMPSS_CONST) config_ptr = NULL_PTR;

#if (STD_ON == CDD_CMPSS_PRE_COMPILE_VARIANT)
    if (NULL_PTR == ConfigPtr)
    {
        config_ptr = &CDD_CMPSS_PRE_COMPILE_VARIANT_CONFIG;
    }
#else
    if (NULL_PTR != ConfigPtr)
    {
        config_ptr = ConfigPtr;
    }
#endif /* CDD_CMPSS_PRE_COMPILE_VARIANT */

#if (STD_ON == CDD_CMPSS_DEV_ERROR_DETECT)
    if (TRUE == Cdd_Cmpss_IsInitialized)
    {
        (void)Det_ReportError(CDD_CMPSS_MODULE_ID, CDD_CMPSS_INSTANCE_ID, CDD_CMPSS_SID_INIT,
                              CDD_CMPSS_E_ALREADY_INITIALIZED);
    }
    else if (NULL_PTR == config_ptr)
    {
        (void)Det_ReportError(CDD_CMPSS_MODULE_ID, CDD_CMPSS_INSTANCE_ID, CDD_CMPSS_SID_INIT,
                              CDD_CMPSS_E_PARAM_POINTER);
    }
    else
#endif
    {
        /* Instance configurations are already validated by EB Tresos at configuration time;
         * Init only loads them onto the hardware. */
        Cdd_Cmpss_CfgPtr        = config_ptr;
        Cdd_Cmpss_IsInitialized = TRUE;

        for (inst_idx = 0U; inst_idx < config_ptr->InstanceCount; inst_idx++)
        {
            Cdd_Cmpss_Priv_InitHwInstance(&config_ptr->InstCfg[inst_idx]);
        }
    }
}

/* Design: MCAL-42014, MCAL-42015 */
FUNC(void, CDD_CMPSS_CODE) Cdd_Cmpss_DeInit(void)
{
    uint8 inst_idx;

#if (STD_ON == CDD_CMPSS_DEV_ERROR_DETECT)
    if (FALSE == Cdd_Cmpss_IsInitialized)
    {
        (void)Det_ReportError(CDD_CMPSS_MODULE_ID, CDD_CMPSS_INSTANCE_ID, CDD_CMPSS_SID_DEINIT, CDD_CMPSS_E_UNINIT);
    }
    else
#endif
    {
        /* Write 0 to COMPCTL on each configured instance (clears COMPDACE, source, invert, async and
         * CTRIP routing). During initialization Cdd_Cmpss_CfgPtr is
         * always set to the active configuration (pre-compile or post-build), so checking
         * IsInitialized above is sufficient - no separate CfgPtr NULL check is needed here.
         * If COMPLOCK.COMPCTL is set, the hardware ignores this write and the lock persists
         * until the next device reset. */
        for (inst_idx = 0U; inst_idx < Cdd_Cmpss_CfgPtr->InstanceCount; inst_idx++)
        {
            Cdd_Cmpss_Priv_ClearCompCtl(Cdd_Cmpss_CfgPtr->InstCfg[inst_idx].BaseAddress);
        }

        Cdd_Cmpss_CfgPtr        = NULL_PTR;
        Cdd_Cmpss_IsInitialized = FALSE;
    }
}

/* Design: MCAL-42016, MCAL-42017, MCAL-42018, MCAL-42019 */
FUNC(Std_ReturnType, CDD_CMPSS_CODE)
Cdd_Cmpss_GetStatus(VAR(uint8, AUTOMATIC) InstanceId,
                    P2VAR(Cdd_Cmpss_StatusType, AUTOMATIC, CDD_CMPSS_APPL_DATA) StatusPtr)
{
    Std_ReturnType ret = E_NOT_OK;

#if (STD_ON == CDD_CMPSS_DEV_ERROR_DETECT)
    if (E_OK != Cdd_Cmpss_ValidateInitAndInstanceId(InstanceId, CDD_CMPSS_SID_GET_STATUS))
    {
        /* ret = E_NOT_OK already */
    }
    else if (NULL_PTR == StatusPtr)
    {
        (void)Det_ReportError(CDD_CMPSS_MODULE_ID, CDD_CMPSS_INSTANCE_ID, CDD_CMPSS_SID_GET_STATUS,
                              CDD_CMPSS_E_PARAM_POINTER);
        /* ret = E_NOT_OK already */
    }
    else
#endif
    {
        Cdd_Cmpss_Priv_ReadStatus(Cdd_Cmpss_CfgPtr->InstCfg[InstanceId].BaseAddress, StatusPtr);

        ret = E_OK;
    }

    return ret;
}

/* Design: MCAL-42020, MCAL-42021, MCAL-42022 */
FUNC(Std_ReturnType, CDD_CMPSS_CODE)
Cdd_Cmpss_SetModuleEnable(VAR(uint8, AUTOMATIC) InstanceId, VAR(boolean, AUTOMATIC) Enable)
{
    Std_ReturnType ret = E_NOT_OK;

#if (STD_ON == CDD_CMPSS_DEV_ERROR_DETECT)
    if (E_OK != Cdd_Cmpss_ValidateInitAndInstanceId(InstanceId, CDD_CMPSS_SID_SET_MODULE_ENABLE))
    {
        /* ret = E_NOT_OK already */
    }
    else
#endif
    {
        SchM_Enter_Cdd_Cmpss_CDD_CMPSS_EXCLUSIVE_AREA_0();
        Cdd_Cmpss_Priv_RMWModuleEnable(Cdd_Cmpss_CfgPtr->InstCfg[InstanceId].BaseAddress, Enable);
        SchM_Exit_Cdd_Cmpss_CDD_CMPSS_EXCLUSIVE_AREA_0();

        ret = E_OK;
    }

    return ret;
}

/* Design: MCAL-42023, MCAL-42024, MCAL-42025, MCAL-42026, MCAL-42027, MCAL-42028 */
FUNC(Std_ReturnType, CDD_CMPSS_CODE)
Cdd_Cmpss_ConfigComparator(VAR(uint8, AUTOMATIC) InstanceId, VAR(Cdd_Cmpss_CompSideType, AUTOMATIC) Side,
                           P2CONST(Cdd_Cmpss_CompCfgType, AUTOMATIC, CDD_CMPSS_APPL_CONST) CompCfg)
{
    Std_ReturnType ret = E_NOT_OK;
#if (STD_ON == CDD_CMPSS_DEV_ERROR_DETECT)
    Cdd_Cmpss_CompOutputCfgType output_sel;
    boolean                     async_en_check_failed = FALSE;
#endif

#if (STD_ON == CDD_CMPSS_DEV_ERROR_DETECT)
    if (E_OK != Cdd_Cmpss_ValidateInitAndInstanceId(InstanceId, CDD_CMPSS_SID_CONFIG_COMPARATOR))
    {
        /* ret = E_NOT_OK already */
    }
    else if (CDD_CMPSS_SIDE_INVALID <= Side)
    {
        (void)Det_ReportError(CDD_CMPSS_MODULE_ID, CDD_CMPSS_INSTANCE_ID, CDD_CMPSS_SID_CONFIG_COMPARATOR,
                              CDD_CMPSS_E_PARAM_SIDE);
        /* ret = E_NOT_OK already */
    }
    else if (NULL_PTR == CompCfg)
    {
        (void)Det_ReportError(CDD_CMPSS_MODULE_ID, CDD_CMPSS_INSTANCE_ID, CDD_CMPSS_SID_CONFIG_COMPARATOR,
                              CDD_CMPSS_E_PARAM_POINTER);
        /* ret = E_NOT_OK already */
    }
    else
#endif
    {
        SchM_Enter_Cdd_Cmpss_CDD_CMPSS_EXCLUSIVE_AREA_0();

#if (STD_ON == CDD_CMPSS_DEV_ERROR_DETECT)
        /* AsyncEn/CtripSel cross-check - read the CURRENT trip routing from hardware and reject
         * if AsyncEn would be a silent no-op against it. Reading the routing bits and, on success,
         * writing them below must stay inside the same exclusive area - otherwise a concurrent
         * config call could change the routing between this read and the write, making the check
         * meaningless. DET reporting itself needs no such atomicity and is deferred until after
         * the lock is released, below. */
        output_sel = Cdd_Cmpss_Priv_ReadCompOutputSel(Cdd_Cmpss_CfgPtr->InstCfg[InstanceId].BaseAddress, Side);

        if (E_OK != Cdd_Cmpss_Priv_CheckAsyncEnCtripSel(CompCfg->AsyncEn, output_sel.CtripSel, output_sel.CtripoutSel))
        {
            async_en_check_failed = TRUE;
            /* ret = E_NOT_OK already */
        }
        else
#endif
        {
            /* RMW source/invert/async bits only - routing bits preserved */
            Cdd_Cmpss_Priv_RMWCompSide(Cdd_Cmpss_CfgPtr->InstCfg[InstanceId].BaseAddress, Side, CompCfg);

            ret = E_OK;
        }

        SchM_Exit_Cdd_Cmpss_CDD_CMPSS_EXCLUSIVE_AREA_0();

#if (STD_ON == CDD_CMPSS_DEV_ERROR_DETECT)
        if (TRUE == async_en_check_failed)
        {
            (void)Det_ReportError(CDD_CMPSS_MODULE_ID, CDD_CMPSS_INSTANCE_ID, CDD_CMPSS_SID_CONFIG_COMPARATOR,
                                  CDD_CMPSS_E_PARAM_VALUE);
        }
#endif
    }

    return ret;
}

/* Design: MCAL-42029, MCAL-42030, MCAL-42031, MCAL-42032 */
FUNC(Std_ReturnType, CDD_CMPSS_CODE)
Cdd_Cmpss_SetHysteresis(VAR(uint8, AUTOMATIC) InstanceId, VAR(Cdd_Cmpss_HysLevelType, AUTOMATIC) Level)
{
    Std_ReturnType ret = E_NOT_OK;

#if (STD_ON == CDD_CMPSS_DEV_ERROR_DETECT)
    if (E_OK != Cdd_Cmpss_ValidateInitAndInstanceId(InstanceId, CDD_CMPSS_SID_SET_HYSTERESIS))
    {
        /* ret = E_NOT_OK already */
    }
    else if ((uint8)Level > CDD_CMPSS_HYS_LEVEL_MAX)
    {
        (void)Det_ReportError(CDD_CMPSS_MODULE_ID, CDD_CMPSS_INSTANCE_ID, CDD_CMPSS_SID_SET_HYSTERESIS,
                              CDD_CMPSS_E_PARAM_VALUE);
        /* ret = E_NOT_OK already */
    }
    else
#endif
    {
        SchM_Enter_Cdd_Cmpss_CDD_CMPSS_EXCLUSIVE_AREA_0();
        Cdd_Cmpss_Priv_WriteHysteresis(Cdd_Cmpss_CfgPtr->InstCfg[InstanceId].BaseAddress, Level);
        SchM_Exit_Cdd_Cmpss_CDD_CMPSS_EXCLUSIVE_AREA_0();

        ret = E_OK;
    }

    return ret;
}

/* Design: MCAL-42033, MCAL-42034, MCAL-42035, MCAL-42036, MCAL-42037, MCAL-42038, MCAL-42039 */
FUNC(Std_ReturnType, CDD_CMPSS_CODE)
Cdd_Cmpss_ConfigDac(VAR(uint8, AUTOMATIC) InstanceId, VAR(Cdd_Cmpss_CompSideType, AUTOMATIC) Side,
                    P2CONST(Cdd_Cmpss_SingleDacCfgType, AUTOMATIC, CDD_CMPSS_APPL_CONST) DacCfg)
{
    Std_ReturnType ret = E_NOT_OK;

#if (STD_ON == CDD_CMPSS_DEV_ERROR_DETECT)
    if (E_OK != Cdd_Cmpss_ValidateInitAndInstanceId(InstanceId, CDD_CMPSS_SID_CONFIG_DAC))
    {
        /* ret = E_NOT_OK already */
    }
    else if (CDD_CMPSS_SIDE_INVALID <= Side)
    {
        (void)Det_ReportError(CDD_CMPSS_MODULE_ID, CDD_CMPSS_INSTANCE_ID, CDD_CMPSS_SID_CONFIG_DAC,
                              CDD_CMPSS_E_PARAM_SIDE);
        /* ret = E_NOT_OK already */
    }
    else if (NULL_PTR == DacCfg)
    {
        (void)Det_ReportError(CDD_CMPSS_MODULE_ID, CDD_CMPSS_INSTANCE_ID, CDD_CMPSS_SID_CONFIG_DAC,
                              CDD_CMPSS_E_PARAM_POINTER);
        /* ret = E_NOT_OK already */
    }
    else
#endif
    {
#if (STD_ON == CDD_CMPSS_DEV_ERROR_DETECT)
        if (E_OK != Cdd_Cmpss_Priv_ValidateDacCfg(DacCfg))
        {
            (void)Det_ReportError(CDD_CMPSS_MODULE_ID, CDD_CMPSS_INSTANCE_ID, CDD_CMPSS_SID_CONFIG_DAC,
                                  CDD_CMPSS_E_PARAM_VALUE);
            /* ret = E_NOT_OK already */
        }
        else
#endif
        {
            /* Both writes below share COMPDACHCTL/COMPDACLCTL and DACxVALS/DACxVALS2 with
             * Cdd_Cmpss_ConfigRamp() and Cdd_Cmpss_SetDacValue()/SetDacValueDE() - keep them under
             * one exclusive-area acquisition, not two. */
            SchM_Enter_Cdd_Cmpss_CDD_CMPSS_EXCLUSIVE_AREA_0();

            /* RMW DacSource bit only - DacRef and SwLoadSel are module-level, not touched here */
            Cdd_Cmpss_Priv_RMWDacCtl(Cdd_Cmpss_CfgPtr->InstCfg[InstanceId].BaseAddress, Side, DacCfg);

            /* Update DAC shadow value registers */
            Cdd_Cmpss_Priv_WriteDacShadow(Cdd_Cmpss_CfgPtr->InstCfg[InstanceId].BaseAddress, Side, DacCfg->InitValue);
            Cdd_Cmpss_Priv_WriteDacShadowDE(Cdd_Cmpss_CfgPtr->InstCfg[InstanceId].BaseAddress, Side,
                                            DacCfg->InitValueDE);

            SchM_Exit_Cdd_Cmpss_CDD_CMPSS_EXCLUSIVE_AREA_0();

            ret = E_OK;
        }
    }

    return ret;
}

/* Design: MCAL-42040, MCAL-42041, MCAL-42042, MCAL-42043, MCAL-42044 */
FUNC(Std_ReturnType, CDD_CMPSS_CODE)
Cdd_Cmpss_SetDacValue(VAR(uint8, AUTOMATIC) InstanceId, VAR(Cdd_Cmpss_CompSideType, AUTOMATIC) Side,
                      VAR(uint16, AUTOMATIC) Value)
{
    Std_ReturnType ret = E_NOT_OK;

#if (STD_ON == CDD_CMPSS_DEV_ERROR_DETECT)
    if (E_OK != Cdd_Cmpss_ValidateInitAndInstanceId(InstanceId, CDD_CMPSS_SID_SET_DAC_VALUE))
    {
        /* ret = E_NOT_OK already */
    }
    else if (CDD_CMPSS_SIDE_INVALID <= Side)
    {
        (void)Det_ReportError(CDD_CMPSS_MODULE_ID, CDD_CMPSS_INSTANCE_ID, CDD_CMPSS_SID_SET_DAC_VALUE,
                              CDD_CMPSS_E_PARAM_SIDE);
        /* ret = E_NOT_OK already */
    }
    else if (Value > (uint16)CDD_CMPSS_DAC_VALUE_MAX)
    {
        (void)Det_ReportError(CDD_CMPSS_MODULE_ID, CDD_CMPSS_INSTANCE_ID, CDD_CMPSS_SID_SET_DAC_VALUE,
                              CDD_CMPSS_E_PARAM_VALUE);
        /* ret = E_NOT_OK already */
    }
    else
#endif
    {
        SchM_Enter_Cdd_Cmpss_CDD_CMPSS_EXCLUSIVE_AREA_0();
        Cdd_Cmpss_Priv_WriteDacShadow(Cdd_Cmpss_CfgPtr->InstCfg[InstanceId].BaseAddress, Side, Value);
        SchM_Exit_Cdd_Cmpss_CDD_CMPSS_EXCLUSIVE_AREA_0();

        ret = E_OK;
    }

    return ret;
}

/* Design: MCAL-42045, MCAL-42046, MCAL-42047, MCAL-42048, MCAL-42049 */
FUNC(Std_ReturnType, CDD_CMPSS_CODE)
Cdd_Cmpss_GetDacActiveValue(VAR(uint8, AUTOMATIC) InstanceId, VAR(Cdd_Cmpss_CompSideType, AUTOMATIC) Side,
                            P2VAR(uint16, AUTOMATIC, CDD_CMPSS_APPL_DATA) ValuePtr)
{
    Std_ReturnType ret = E_NOT_OK;

#if (STD_ON == CDD_CMPSS_DEV_ERROR_DETECT)
    if (E_OK != Cdd_Cmpss_ValidateInitAndInstanceId(InstanceId, CDD_CMPSS_SID_GET_DAC_ACTIVE_VALUE))
    {
        /* ret = E_NOT_OK already */
    }
    else if (CDD_CMPSS_SIDE_INVALID <= Side)
    {
        (void)Det_ReportError(CDD_CMPSS_MODULE_ID, CDD_CMPSS_INSTANCE_ID, CDD_CMPSS_SID_GET_DAC_ACTIVE_VALUE,
                              CDD_CMPSS_E_PARAM_SIDE);
        /* ret = E_NOT_OK already */
    }
    else if (NULL_PTR == ValuePtr)
    {
        (void)Det_ReportError(CDD_CMPSS_MODULE_ID, CDD_CMPSS_INSTANCE_ID, CDD_CMPSS_SID_GET_DAC_ACTIVE_VALUE,
                              CDD_CMPSS_E_PARAM_POINTER);
        /* ret = E_NOT_OK already */
    }
    else
#endif
    {
        *ValuePtr = Cdd_Cmpss_Priv_ReadDacActive(Cdd_Cmpss_CfgPtr->InstCfg[InstanceId].BaseAddress, Side);

        ret = E_OK;
    }

    return ret;
}

/* Design: MCAL-42050, MCAL-42051, MCAL-42052, MCAL-42053, MCAL-42054 */
FUNC(Std_ReturnType, CDD_CMPSS_CODE)
Cdd_Cmpss_SetDacValueDE(VAR(uint8, AUTOMATIC) InstanceId, VAR(Cdd_Cmpss_CompSideType, AUTOMATIC) Side,
                        VAR(uint16, AUTOMATIC) Value)
{
    Std_ReturnType ret = E_NOT_OK;

#if (STD_ON == CDD_CMPSS_DEV_ERROR_DETECT)
    if (E_OK != Cdd_Cmpss_ValidateInitAndInstanceId(InstanceId, CDD_CMPSS_SID_SET_DAC_VALUE_DE))
    {
        /* ret = E_NOT_OK already */
    }
    else if (CDD_CMPSS_SIDE_INVALID <= Side)
    {
        (void)Det_ReportError(CDD_CMPSS_MODULE_ID, CDD_CMPSS_INSTANCE_ID, CDD_CMPSS_SID_SET_DAC_VALUE_DE,
                              CDD_CMPSS_E_PARAM_SIDE);
        /* ret = E_NOT_OK already */
    }
    else if (Value > (uint16)CDD_CMPSS_DAC_VALUE_MAX)
    {
        (void)Det_ReportError(CDD_CMPSS_MODULE_ID, CDD_CMPSS_INSTANCE_ID, CDD_CMPSS_SID_SET_DAC_VALUE_DE,
                              CDD_CMPSS_E_PARAM_VALUE);
        /* ret = E_NOT_OK already */
    }
    else
#endif
    {
        SchM_Enter_Cdd_Cmpss_CDD_CMPSS_EXCLUSIVE_AREA_0();
        Cdd_Cmpss_Priv_WriteDacShadowDE(Cdd_Cmpss_CfgPtr->InstCfg[InstanceId].BaseAddress, Side, Value);
        SchM_Exit_Cdd_Cmpss_CDD_CMPSS_EXCLUSIVE_AREA_0();

        ret = E_OK;
    }

    return ret;
}

/* Design: MCAL-42055, MCAL-42056, MCAL-42057, MCAL-42058, MCAL-42059, MCAL-42060, MCAL-42061 */
FUNC(Std_ReturnType, CDD_CMPSS_CODE)
Cdd_Cmpss_ConfigRamp(VAR(uint8, AUTOMATIC) InstanceId, VAR(Cdd_Cmpss_CompSideType, AUTOMATIC) Side,
                     P2CONST(Cdd_Cmpss_RampCfgType, AUTOMATIC, CDD_CMPSS_APPL_CONST) RampCfg)
{
    Std_ReturnType                 ret = E_NOT_OK;
    Cdd_Cmpss_RampShadowParamsType shadow_params;
#if (STD_ON == CDD_CMPSS_DEV_ERROR_DETECT)
    boolean ramp_check_failed = FALSE;
#endif

#if (STD_ON == CDD_CMPSS_DEV_ERROR_DETECT)
    if (E_OK != Cdd_Cmpss_ValidateInitAndInstanceId(InstanceId, CDD_CMPSS_SID_CONFIG_RAMP))
    {
        /* ret = E_NOT_OK already */
    }
    else if (CDD_CMPSS_SIDE_INVALID <= Side)
    {
        (void)Det_ReportError(CDD_CMPSS_MODULE_ID, CDD_CMPSS_INSTANCE_ID, CDD_CMPSS_SID_CONFIG_RAMP,
                              CDD_CMPSS_E_PARAM_SIDE);
        /* ret = E_NOT_OK already */
    }
    else if (NULL_PTR == RampCfg)
    {
        (void)Det_ReportError(CDD_CMPSS_MODULE_ID, CDD_CMPSS_INSTANCE_ID, CDD_CMPSS_SID_CONFIG_RAMP,
                              CDD_CMPSS_E_PARAM_POINTER);
        /* ret = E_NOT_OK already */
    }
    else
#endif
    {
        /* The ramp-direction/invert cross-check below reads live COMPCTL state and only commits
         * to COMPDACxCTL/ramp-shadow registers if it passes - the whole read-decide-write sequence
         * must stay inside one exclusive-area acquisition, or a concurrent write could invalidate
         * the check between the read and the commit (and RMWRampCtl/WriteRampShadow also share
         * registers with Cdd_Cmpss_ConfigDac()/SetRampShadow()). DET reporting itself needs no such
         * atomicity and is deferred until after the lock is released, below. */
        SchM_Enter_Cdd_Cmpss_CDD_CMPSS_EXCLUSIVE_AREA_0();

#if (STD_ON == CDD_CMPSS_DEV_ERROR_DETECT)
        if (E_OK != Cdd_Cmpss_Priv_ValidateRampCfg(RampCfg))
        {
            ramp_check_failed = TRUE;
            /* ret = E_NOT_OK already */
        }
        else if (E_OK != Cdd_Cmpss_Priv_CheckRampDirInvert(
                             RampCfg->Dir,
                             Cdd_Cmpss_Priv_ReadCompInvert(Cdd_Cmpss_CfgPtr->InstCfg[InstanceId].BaseAddress, Side)))
        {
            ramp_check_failed = TRUE;
            /* ret = E_NOT_OK already */
        }
        else
#endif
        {
            /* Update ramp control register - FreeSoft is NOT touched (module-level field) */
            Cdd_Cmpss_Priv_RMWRampCtl(Cdd_Cmpss_CfgPtr->InstCfg[InstanceId].BaseAddress, Side, RampCfg);

            /* Write all four shadow registers via shared helper */
            shadow_params.RefVal  = RampCfg->RefVal;
            shadow_params.StepVal = RampCfg->StepVal;
            shadow_params.ClkDiv  = RampCfg->ClkDiv;
            shadow_params.Delay   = RampCfg->Delay;
            Cdd_Cmpss_Priv_WriteRampShadow(Cdd_Cmpss_CfgPtr->InstCfg[InstanceId].BaseAddress, Side, &shadow_params);

            ret = E_OK;
        }

        SchM_Exit_Cdd_Cmpss_CDD_CMPSS_EXCLUSIVE_AREA_0();

#if (STD_ON == CDD_CMPSS_DEV_ERROR_DETECT)
        if (TRUE == ramp_check_failed)
        {
            (void)Det_ReportError(CDD_CMPSS_MODULE_ID, CDD_CMPSS_INSTANCE_ID, CDD_CMPSS_SID_CONFIG_RAMP,
                                  CDD_CMPSS_E_PARAM_VALUE);
        }
#endif
    }

    return ret;
}

/* Design: MCAL-42097, MCAL-42098, MCAL-42099, MCAL-42100 */
FUNC(Std_ReturnType, CDD_CMPSS_CODE)
Cdd_Cmpss_ClearLatch(VAR(uint8, AUTOMATIC) InstanceId, VAR(Cdd_Cmpss_CompSideType, AUTOMATIC) Side)
{
    Std_ReturnType ret = E_NOT_OK;

#if (STD_ON == CDD_CMPSS_DEV_ERROR_DETECT)
    if (E_OK != Cdd_Cmpss_ValidateInitAndInstanceId(InstanceId, CDD_CMPSS_SID_CLEAR_LATCH))
    {
        /* ret = E_NOT_OK already */
    }
    else if (CDD_CMPSS_SIDE_INVALID <= Side)
    {
        (void)Det_ReportError(CDD_CMPSS_MODULE_ID, CDD_CMPSS_INSTANCE_ID, CDD_CMPSS_SID_CLEAR_LATCH,
                              CDD_CMPSS_E_PARAM_SIDE);
        /* ret = E_NOT_OK already */
    }
    else
#endif
    {
        SchM_Enter_Cdd_Cmpss_CDD_CMPSS_EXCLUSIVE_AREA_0();
        Cdd_Cmpss_Priv_SetLatchClear(Cdd_Cmpss_CfgPtr->InstCfg[InstanceId].BaseAddress, Side);
        SchM_Exit_Cdd_Cmpss_CDD_CMPSS_EXCLUSIVE_AREA_0();

        ret = E_OK;
    }

    return ret;
}

/* Design: MCAL-42062, MCAL-42063, MCAL-42064, MCAL-42065, MCAL-42066, MCAL-42067, MCAL-42068 */
FUNC(Std_ReturnType, CDD_CMPSS_CODE)
Cdd_Cmpss_SetRampShadow(VAR(uint8, AUTOMATIC) InstanceId, VAR(Cdd_Cmpss_CompSideType, AUTOMATIC) Side,
                        P2CONST(Cdd_Cmpss_RampShadowParamsType, AUTOMATIC, CDD_CMPSS_APPL_CONST) Params)
{
    Std_ReturnType ret = E_NOT_OK;

#if (STD_ON == CDD_CMPSS_DEV_ERROR_DETECT)
    if (E_OK != Cdd_Cmpss_ValidateInitAndInstanceId(InstanceId, CDD_CMPSS_SID_SET_RAMP_SHADOW))
    {
        /* ret = E_NOT_OK already */
    }
    else if (CDD_CMPSS_SIDE_INVALID <= Side)
    {
        (void)Det_ReportError(CDD_CMPSS_MODULE_ID, CDD_CMPSS_INSTANCE_ID, CDD_CMPSS_SID_SET_RAMP_SHADOW,
                              CDD_CMPSS_E_PARAM_SIDE);
        /* ret = E_NOT_OK already */
    }
    else if (NULL_PTR == Params)
    {
        (void)Det_ReportError(CDD_CMPSS_MODULE_ID, CDD_CMPSS_INSTANCE_ID, CDD_CMPSS_SID_SET_RAMP_SHADOW,
                              CDD_CMPSS_E_PARAM_POINTER);
        /* ret = E_NOT_OK already */
    }
    else if (Params->Delay > (uint16)CDD_CMPSS_RAMP_DELAY_MAX)
    {
        (void)Det_ReportError(CDD_CMPSS_MODULE_ID, CDD_CMPSS_INSTANCE_ID, CDD_CMPSS_SID_SET_RAMP_SHADOW,
                              CDD_CMPSS_E_PARAM_VALUE);
        /* ret = E_NOT_OK already */
    }
    else if (Params->ClkDiv > (uint8)CDD_CMPSS_RAMP_CLKDIV_MAX)
    {
        (void)Det_ReportError(CDD_CMPSS_MODULE_ID, CDD_CMPSS_INSTANCE_ID, CDD_CMPSS_SID_SET_RAMP_SHADOW,
                              CDD_CMPSS_E_PARAM_VALUE);
        /* ret = E_NOT_OK already */
    }
    else
#endif
    {
        SchM_Enter_Cdd_Cmpss_CDD_CMPSS_EXCLUSIVE_AREA_0();
        Cdd_Cmpss_Priv_WriteRampShadow(Cdd_Cmpss_CfgPtr->InstCfg[InstanceId].BaseAddress, Side, Params);
        SchM_Exit_Cdd_Cmpss_CDD_CMPSS_EXCLUSIVE_AREA_0();

        ret = E_OK;
    }

    return ret;
}

/* Design: MCAL-42069, MCAL-42070, MCAL-42071, MCAL-42072, MCAL-42073 */
FUNC(Std_ReturnType, CDD_CMPSS_CODE)
Cdd_Cmpss_GetRampActiveParams(VAR(uint8, AUTOMATIC) InstanceId, VAR(Cdd_Cmpss_CompSideType, AUTOMATIC) Side,
                              P2VAR(Cdd_Cmpss_RampActiveParamsType, AUTOMATIC, CDD_CMPSS_APPL_DATA) ParamsPtr)
{
    Std_ReturnType ret = E_NOT_OK;

#if (STD_ON == CDD_CMPSS_DEV_ERROR_DETECT)
    if (E_OK != Cdd_Cmpss_ValidateInitAndInstanceId(InstanceId, CDD_CMPSS_SID_GET_RAMP_ACTIVE_PARAMS))
    {
        /* ret = E_NOT_OK already */
    }
    else if (CDD_CMPSS_SIDE_INVALID <= Side)
    {
        (void)Det_ReportError(CDD_CMPSS_MODULE_ID, CDD_CMPSS_INSTANCE_ID, CDD_CMPSS_SID_GET_RAMP_ACTIVE_PARAMS,
                              CDD_CMPSS_E_PARAM_SIDE);
        /* ret = E_NOT_OK already */
    }
    else if (NULL_PTR == ParamsPtr)
    {
        (void)Det_ReportError(CDD_CMPSS_MODULE_ID, CDD_CMPSS_INSTANCE_ID, CDD_CMPSS_SID_GET_RAMP_ACTIVE_PARAMS,
                              CDD_CMPSS_E_PARAM_POINTER);
        /* ret = E_NOT_OK already */
    }
    else
#endif
    {
        /* RAMPxREFA/STEPVALA/DLYA/CTLA are hardware-computed active-value registers with no
         * software writer anywhere in the driver - the ramp generator peripheral updates them
         * autonomously. SchM_Enter/Exit only blocks other software tasks, not the peripheral
         * itself, so it cannot make this 4-register read atomic; no lock is used here, matching
         * Cdd_Cmpss_GetStatus()/GetDacActiveValue()/GetRampStatus(), which read the same class of
         * hardware-autonomous register. */
        Cdd_Cmpss_Priv_ReadRampActiveParams(Cdd_Cmpss_CfgPtr->InstCfg[InstanceId].BaseAddress, Side, ParamsPtr);

        ret = E_OK;
    }

    return ret;
}

/* Design: MCAL-42074, MCAL-42075, MCAL-42076, MCAL-42077, MCAL-42078 */
FUNC(Std_ReturnType, CDD_CMPSS_CODE)
Cdd_Cmpss_GetRampStatus(VAR(uint8, AUTOMATIC) InstanceId, VAR(Cdd_Cmpss_CompSideType, AUTOMATIC) Side,
                        P2VAR(uint16, AUTOMATIC, CDD_CMPSS_APPL_DATA) CountPtr)
{
    Std_ReturnType ret = E_NOT_OK;

#if (STD_ON == CDD_CMPSS_DEV_ERROR_DETECT)
    if (E_OK != Cdd_Cmpss_ValidateInitAndInstanceId(InstanceId, CDD_CMPSS_SID_GET_RAMP_STATUS))
    {
        /* ret = E_NOT_OK already */
    }
    else if (CDD_CMPSS_SIDE_INVALID <= Side)
    {
        (void)Det_ReportError(CDD_CMPSS_MODULE_ID, CDD_CMPSS_INSTANCE_ID, CDD_CMPSS_SID_GET_RAMP_STATUS,
                              CDD_CMPSS_E_PARAM_SIDE);
        /* ret = E_NOT_OK already */
    }
    else if (NULL_PTR == CountPtr)
    {
        (void)Det_ReportError(CDD_CMPSS_MODULE_ID, CDD_CMPSS_INSTANCE_ID, CDD_CMPSS_SID_GET_RAMP_STATUS,
                              CDD_CMPSS_E_PARAM_POINTER);
        /* ret = E_NOT_OK already */
    }
    else
#endif
    {
        *CountPtr = Cdd_Cmpss_Priv_ReadRampStatus(Cdd_Cmpss_CfgPtr->InstCfg[InstanceId].BaseAddress, Side);

        ret = E_OK;
    }

    return ret;
}

/* Design: MCAL-42079, MCAL-42080, MCAL-42081, MCAL-42082 */
FUNC(Std_ReturnType, CDD_CMPSS_CODE)
Cdd_Cmpss_ConfigRampXTrigger(VAR(uint8, AUTOMATIC) InstanceId, VAR(Cdd_Cmpss_XtrigCfgType, AUTOMATIC) XtrigCfg)
{
    Std_ReturnType ret = E_NOT_OK;

#if (STD_ON == CDD_CMPSS_DEV_ERROR_DETECT)
    if (E_OK != Cdd_Cmpss_ValidateInitAndInstanceId(InstanceId, CDD_CMPSS_SID_CONFIG_RAMP_XTRIGGER))
    {
        /* ret = E_NOT_OK already */
    }
    else if (CDD_CMPSS_XTRIG_INVALID <= XtrigCfg)
    {
        (void)Det_ReportError(CDD_CMPSS_MODULE_ID, CDD_CMPSS_INSTANCE_ID, CDD_CMPSS_SID_CONFIG_RAMP_XTRIGGER,
                              CDD_CMPSS_E_PARAM_VALUE);
        /* ret = E_NOT_OK already */
    }
    else
#endif
    {
        SchM_Enter_Cdd_Cmpss_CDD_CMPSS_EXCLUSIVE_AREA_0();
        Cdd_Cmpss_Priv_RMWXtrigCfg(Cdd_Cmpss_CfgPtr->InstCfg[InstanceId].BaseAddress, XtrigCfg);
        SchM_Exit_Cdd_Cmpss_CDD_CMPSS_EXCLUSIVE_AREA_0();

        ret = E_OK;
    }

    return ret;
}

/* Design: MCAL-42083, MCAL-42084, MCAL-42085, MCAL-42086, MCAL-42087, MCAL-42088, MCAL-42089, MCAL-42090, MCAL-42091 */
FUNC(Std_ReturnType, CDD_CMPSS_CODE)
Cdd_Cmpss_ConfigFilter(VAR(uint8, AUTOMATIC) InstanceId, VAR(Cdd_Cmpss_CompSideType, AUTOMATIC) Side,
                       P2CONST(Cdd_Cmpss_FilterCfgType, AUTOMATIC, CDD_CMPSS_APPL_CONST) FilterCfg)
{
    Std_ReturnType ret = E_NOT_OK;

#if (STD_ON == CDD_CMPSS_DEV_ERROR_DETECT)
    if (E_OK != Cdd_Cmpss_ValidateInitAndInstanceId(InstanceId, CDD_CMPSS_SID_CONFIG_FILTER))
    {
        /* ret = E_NOT_OK already */
    }
    else if (CDD_CMPSS_SIDE_INVALID <= Side)
    {
        (void)Det_ReportError(CDD_CMPSS_MODULE_ID, CDD_CMPSS_INSTANCE_ID, CDD_CMPSS_SID_CONFIG_FILTER,
                              CDD_CMPSS_E_PARAM_SIDE);
        /* ret = E_NOT_OK already */
    }
    else if (NULL_PTR == FilterCfg)
    {
        (void)Det_ReportError(CDD_CMPSS_MODULE_ID, CDD_CMPSS_INSTANCE_ID, CDD_CMPSS_SID_CONFIG_FILTER,
                              CDD_CMPSS_E_PARAM_POINTER);
        /* ret = E_NOT_OK already */
    }
    else
#endif
    {
#if (STD_ON == CDD_CMPSS_DEV_ERROR_DETECT)
        if (E_OK != Cdd_Cmpss_Priv_ValidateFilterCfg(FilterCfg))
        {
            (void)Det_ReportError(CDD_CMPSS_MODULE_ID, CDD_CMPSS_INSTANCE_ID, CDD_CMPSS_SID_CONFIG_FILTER,
                                  CDD_CMPSS_E_PARAM_VALUE);
            /* ret = E_NOT_OK already */
        }
        else
#endif
        {
            /* Write filter parameters (FILTINSEL + SAMPWIN + THRESH + prescale) - NO FILINIT.
             * Caller must call Cdd_Cmpss_InitFilter() afterward to pulse FILINIT and load the new
             * settings into the active filter; without that call the filter keeps running with its
             * previous configuration. All 3 registers below are written as one atomic group - a
             * concurrent InitFilter()/SetFilterInput() call must never observe a partially-updated
             * set of filter registers. */
            SchM_Enter_Cdd_Cmpss_CDD_CMPSS_EXCLUSIVE_AREA_0();
            Cdd_Cmpss_Priv_WriteFilterParams(Cdd_Cmpss_CfgPtr->InstCfg[InstanceId].BaseAddress, Side, FilterCfg);
            SchM_Exit_Cdd_Cmpss_CDD_CMPSS_EXCLUSIVE_AREA_0();

            ret = E_OK;
        }
    }

    return ret;
}

/* Design: MCAL-42092, MCAL-42093, MCAL-42094, MCAL-42095, MCAL-42096 */
FUNC(Std_ReturnType, CDD_CMPSS_CODE)
Cdd_Cmpss_SetFilterInput(VAR(uint8, AUTOMATIC) InstanceId, VAR(Cdd_Cmpss_CompSideType, AUTOMATIC) Side,
                         VAR(uint8, AUTOMATIC) FilterInput)
{
    Std_ReturnType ret = E_NOT_OK;

#if (STD_ON == CDD_CMPSS_DEV_ERROR_DETECT)
    if (E_OK != Cdd_Cmpss_ValidateInitAndInstanceId(InstanceId, CDD_CMPSS_SID_SET_FILTER_INPUT))
    {
        /* ret = E_NOT_OK already */
    }
    else if (CDD_CMPSS_SIDE_INVALID <= Side)
    {
        (void)Det_ReportError(CDD_CMPSS_MODULE_ID, CDD_CMPSS_INSTANCE_ID, CDD_CMPSS_SID_SET_FILTER_INPUT,
                              CDD_CMPSS_E_PARAM_SIDE);
        /* ret = E_NOT_OK already */
    }
    else if (FilterInput > CDD_CMPSS_FILTER_INPUT_SUPPORTED_MAX)
    {
        (void)Det_ReportError(CDD_CMPSS_MODULE_ID, CDD_CMPSS_INSTANCE_ID, CDD_CMPSS_SID_SET_FILTER_INPUT,
                              CDD_CMPSS_E_PARAM_VALUE);
        /* ret = E_NOT_OK already */
    }
    else
#endif
    {
        SchM_Enter_Cdd_Cmpss_CDD_CMPSS_EXCLUSIVE_AREA_0();
        Cdd_Cmpss_Priv_RMWFilterInput(Cdd_Cmpss_CfgPtr->InstCfg[InstanceId].BaseAddress, Side, FilterInput);
        SchM_Exit_Cdd_Cmpss_CDD_CMPSS_EXCLUSIVE_AREA_0();

        ret = E_OK;
    }

    return ret;
}

/* Design: MCAL-42101, MCAL-42102, MCAL-42103, MCAL-42104 */
FUNC(Std_ReturnType, CDD_CMPSS_CODE)
Cdd_Cmpss_ConfigSyncClear(VAR(uint8, AUTOMATIC) InstanceId, VAR(Cdd_Cmpss_CompSideType, AUTOMATIC) Side,
                          VAR(boolean, AUTOMATIC) Enable)
{
    Std_ReturnType ret = E_NOT_OK;

#if (STD_ON == CDD_CMPSS_DEV_ERROR_DETECT)
    if (E_OK != Cdd_Cmpss_ValidateInitAndInstanceId(InstanceId, CDD_CMPSS_SID_CONFIG_SYNC_CLEAR))
    {
        /* ret = E_NOT_OK already */
    }
    else if (CDD_CMPSS_SIDE_INVALID <= Side)
    {
        (void)Det_ReportError(CDD_CMPSS_MODULE_ID, CDD_CMPSS_INSTANCE_ID, CDD_CMPSS_SID_CONFIG_SYNC_CLEAR,
                              CDD_CMPSS_E_PARAM_SIDE);
        /* ret = E_NOT_OK already */
    }
    else
#endif
    {
        SchM_Enter_Cdd_Cmpss_CDD_CMPSS_EXCLUSIVE_AREA_0();
        Cdd_Cmpss_Priv_RMWSyncClearEnable(Cdd_Cmpss_CfgPtr->InstCfg[InstanceId].BaseAddress, Side, Enable);
        SchM_Exit_Cdd_Cmpss_CDD_CMPSS_EXCLUSIVE_AREA_0();

        ret = E_OK;
    }

    return ret;
}

/* Design: MCAL-42105, MCAL-42106, MCAL-42107, MCAL-42108, MCAL-42109 */
FUNC(Std_ReturnType, CDD_CMPSS_CODE)
Cdd_Cmpss_ConfigBlankingSource(VAR(uint8, AUTOMATIC) InstanceId, VAR(Cdd_Cmpss_CompSideType, AUTOMATIC) Side,
                               VAR(Cdd_Cmpss_EpwmSourceType, AUTOMATIC) Source)
{
    Std_ReturnType ret         = E_NOT_OK;
    uint8          reg_source  = CDD_CMPSS_EPWM_SOURCE_TO_REGVAL(Source);
    boolean        upper_group = CDD_CMPSS_EPWM_SOURCE_TO_USEL(Source);

#if (STD_ON == CDD_CMPSS_DEV_ERROR_DETECT)
    if (E_OK != Cdd_Cmpss_ValidateInitAndInstanceId(InstanceId, CDD_CMPSS_SID_CONFIG_BLANKING_SOURCE))
    {
        /* ret = E_NOT_OK already */
    }
    else if (CDD_CMPSS_SIDE_INVALID <= Side)
    {
        (void)Det_ReportError(CDD_CMPSS_MODULE_ID, CDD_CMPSS_INSTANCE_ID, CDD_CMPSS_SID_CONFIG_BLANKING_SOURCE,
                              CDD_CMPSS_E_PARAM_SIDE);
        /* ret = E_NOT_OK already */
    }
    else
#endif
    {
        SchM_Enter_Cdd_Cmpss_CDD_CMPSS_EXCLUSIVE_AREA_0();
        Cdd_Cmpss_Priv_RMWBlankCfg(Cdd_Cmpss_CfgPtr->InstCfg[InstanceId].BaseAddress, Side, reg_source, upper_group);
        SchM_Exit_Cdd_Cmpss_CDD_CMPSS_EXCLUSIVE_AREA_0();

        ret = E_OK;
    }

    return ret;
}

/* Design: MCAL-42110, MCAL-42111, MCAL-42112, MCAL-42113 */
FUNC(Std_ReturnType, CDD_CMPSS_CODE)
Cdd_Cmpss_SetBlankingEnable(VAR(uint8, AUTOMATIC) InstanceId, VAR(Cdd_Cmpss_CompSideType, AUTOMATIC) Side,
                            VAR(boolean, AUTOMATIC) Enable)
{
    Std_ReturnType ret = E_NOT_OK;

#if (STD_ON == CDD_CMPSS_DEV_ERROR_DETECT)
    if (E_OK != Cdd_Cmpss_ValidateInitAndInstanceId(InstanceId, CDD_CMPSS_SID_SET_BLANKING_ENABLE))
    {
        /* ret = E_NOT_OK already */
    }
    else if (CDD_CMPSS_SIDE_INVALID <= Side)
    {
        (void)Det_ReportError(CDD_CMPSS_MODULE_ID, CDD_CMPSS_INSTANCE_ID, CDD_CMPSS_SID_SET_BLANKING_ENABLE,
                              CDD_CMPSS_E_PARAM_SIDE);
        /* ret = E_NOT_OK already */
    }
    else
#endif
    {
        SchM_Enter_Cdd_Cmpss_CDD_CMPSS_EXCLUSIVE_AREA_0();
        Cdd_Cmpss_Priv_RMWBlankEnable(Cdd_Cmpss_CfgPtr->InstCfg[InstanceId].BaseAddress, Side, Enable);
        SchM_Exit_Cdd_Cmpss_CDD_CMPSS_EXCLUSIVE_AREA_0();

        ret = E_OK;
    }

    return ret;
}

/* Design: MCAL-42114, MCAL-42115, MCAL-42116, MCAL-42117 */
FUNC(Std_ReturnType, CDD_CMPSS_CODE)
Cdd_Cmpss_ConfigDEActiveSource(VAR(uint8, AUTOMATIC) InstanceId, VAR(Cdd_Cmpss_EpwmSourceType, AUTOMATIC) Source)
{
    Std_ReturnType ret = E_NOT_OK;

#if (STD_ON == CDD_CMPSS_DEV_ERROR_DETECT)
    if (E_OK != Cdd_Cmpss_ValidateInitAndInstanceId(InstanceId, CDD_CMPSS_SID_CONFIG_DE_ACTIVE_SOURCE))
    {
        /* ret = E_NOT_OK already */
    }
    else
#endif
    {
        /* DEACTIVESEL is a direct 5-bit field spanning the enum's full device-scoped ordinal range
         * (no group/USEL bit, unlike RAMPSOURCE/BLANKSOURCE) - the ordinal is the register value. */
        SchM_Enter_Cdd_Cmpss_CDD_CMPSS_EXCLUSIVE_AREA_0();
        Cdd_Cmpss_Priv_RMWDeActiveSource(Cdd_Cmpss_CfgPtr->InstCfg[InstanceId].BaseAddress, (uint8)Source);
        SchM_Exit_Cdd_Cmpss_CDD_CMPSS_EXCLUSIVE_AREA_0();

        ret = E_OK;
    }

    return ret;
}

/* Design: MCAL-42118, MCAL-42119, MCAL-42120 */
FUNC(Std_ReturnType, CDD_CMPSS_CODE)
Cdd_Cmpss_SetDEModeEnable(VAR(uint8, AUTOMATIC) InstanceId, VAR(boolean, AUTOMATIC) Enable)
{
    Std_ReturnType ret = E_NOT_OK;

#if (STD_ON == CDD_CMPSS_DEV_ERROR_DETECT)
    if (E_OK != Cdd_Cmpss_ValidateInitAndInstanceId(InstanceId, CDD_CMPSS_SID_SET_DE_MODE_ENABLE))
    {
        /* ret = E_NOT_OK already */
    }
    else
#endif
    {
        /* RMW: COMPDACHCTL2 also holds DEACTIVESEL, XTRIGCFG, BLANKSOURCEUSEL - preserve them */
        SchM_Enter_Cdd_Cmpss_CDD_CMPSS_EXCLUSIVE_AREA_0();
        Cdd_Cmpss_Priv_RMWDeModeEnable(Cdd_Cmpss_CfgPtr->InstCfg[InstanceId].BaseAddress, Enable);
        SchM_Exit_Cdd_Cmpss_CDD_CMPSS_EXCLUSIVE_AREA_0();

        ret = E_OK;
    }

    return ret;
}

/* Design: MCAL-42121, MCAL-42122, MCAL-42123, MCAL-42124, MCAL-42125 */
FUNC(Std_ReturnType, CDD_CMPSS_CODE)
Cdd_Cmpss_ApplyLock(VAR(uint8, AUTOMATIC) InstanceId, VAR(uint8, AUTOMATIC) LockMask)
{
    Std_ReturnType ret = E_NOT_OK;

#if (STD_ON == CDD_CMPSS_DEV_ERROR_DETECT)
    if (E_OK != Cdd_Cmpss_ValidateInitAndInstanceId(InstanceId, CDD_CMPSS_SID_APPLY_LOCK))
    {
        /* ret = E_NOT_OK already */
    }
    else if (0U == LockMask)
    {
        (void)Det_ReportError(CDD_CMPSS_MODULE_ID, CDD_CMPSS_INSTANCE_ID, CDD_CMPSS_SID_APPLY_LOCK,
                              CDD_CMPSS_E_PARAM_VALUE);
        /* ret = E_NOT_OK already */
    }
    else if (0U != ((uint8)(LockMask) & (uint8)(~((uint8)CDD_CMPSS_LOCK_COMPCTL | (uint8)CDD_CMPSS_LOCK_COMPHYSCTL |
                                                  (uint8)CDD_CMPSS_LOCK_DACCTL | (uint8)CDD_CMPSS_LOCK_CTRIP))))
    {
        (void)Det_ReportError(CDD_CMPSS_MODULE_ID, CDD_CMPSS_INSTANCE_ID, CDD_CMPSS_SID_APPLY_LOCK,
                              CDD_CMPSS_E_PARAM_VALUE);
        /* ret = E_NOT_OK already */
    }
    else
#endif
    {
        /* Valid mask bits already verified by DET guard above; write all requested bits. */
        SchM_Enter_Cdd_Cmpss_CDD_CMPSS_EXCLUSIVE_AREA_0();
        Cdd_Cmpss_Priv_WriteLock(Cdd_Cmpss_CfgPtr->InstCfg[InstanceId].BaseAddress, LockMask);
        SchM_Exit_Cdd_Cmpss_CDD_CMPSS_EXCLUSIVE_AREA_0();

        ret = E_OK;
    }

    return ret;
}

/* Design: MCAL-42126, MCAL-42127, MCAL-42128, MCAL-42129, MCAL-42130, MCAL-42028 */
FUNC(Std_ReturnType, CDD_CMPSS_CODE)
Cdd_Cmpss_ConfigOutputs(VAR(uint8, AUTOMATIC) InstanceId, VAR(Cdd_Cmpss_CompSideType, AUTOMATIC) Side,
                        P2CONST(Cdd_Cmpss_CompOutputCfgType, AUTOMATIC, CDD_CMPSS_APPL_CONST) CompOutputCfg)
{
    Std_ReturnType ret = E_NOT_OK;
#if (STD_ON == CDD_CMPSS_DEV_ERROR_DETECT)
    boolean async_en;
    boolean async_en_check_failed = FALSE;
#endif

#if (STD_ON == CDD_CMPSS_DEV_ERROR_DETECT)
    if (E_OK != Cdd_Cmpss_ValidateInitAndInstanceId(InstanceId, CDD_CMPSS_SID_CONFIG_OUTPUTS))
    {
        /* ret = E_NOT_OK already */
    }
    else if (CDD_CMPSS_SIDE_INVALID <= Side)
    {
        (void)Det_ReportError(CDD_CMPSS_MODULE_ID, CDD_CMPSS_INSTANCE_ID, CDD_CMPSS_SID_CONFIG_OUTPUTS,
                              CDD_CMPSS_E_PARAM_SIDE);
        /* ret = E_NOT_OK already */
    }
    else if (NULL_PTR == CompOutputCfg)
    {
        (void)Det_ReportError(CDD_CMPSS_MODULE_ID, CDD_CMPSS_INSTANCE_ID, CDD_CMPSS_SID_CONFIG_OUTPUTS,
                              CDD_CMPSS_E_PARAM_POINTER);
        /* ret = E_NOT_OK already */
    }
    else
#endif
    {
        SchM_Enter_Cdd_Cmpss_CDD_CMPSS_EXCLUSIVE_AREA_0();

#if (STD_ON == CDD_CMPSS_DEV_ERROR_DETECT)
        /* AsyncEn/CtripSel cross-check - read the CURRENT async bypass enable from hardware
         * and reject if it would leave AsyncEn as a silent no-op against the new routing. The
         * read and the write below must stay inside the same exclusive area, or a concurrent
         * config call could change AsyncEn between the check and the commit. DET reporting itself
         * needs no such atomicity and is deferred until after the lock is released, below. */
        async_en = Cdd_Cmpss_Priv_ReadAsyncEn(Cdd_Cmpss_CfgPtr->InstCfg[InstanceId].BaseAddress, Side);

        if (E_OK != Cdd_Cmpss_Priv_CheckAsyncEnCtripSel(async_en, CompOutputCfg->CtripSel, CompOutputCfg->CtripoutSel))
        {
            async_en_check_failed = TRUE;
            /* ret = E_NOT_OK already */
        }
        else
#endif
        {
            Cdd_Cmpss_Priv_WriteCompOutputs(Cdd_Cmpss_CfgPtr->InstCfg[InstanceId].BaseAddress, Side, CompOutputCfg);

            ret = E_OK;
        }

        SchM_Exit_Cdd_Cmpss_CDD_CMPSS_EXCLUSIVE_AREA_0();

#if (STD_ON == CDD_CMPSS_DEV_ERROR_DETECT)
        if (TRUE == async_en_check_failed)
        {
            (void)Det_ReportError(CDD_CMPSS_MODULE_ID, CDD_CMPSS_INSTANCE_ID, CDD_CMPSS_SID_CONFIG_OUTPUTS,
                                  CDD_CMPSS_E_PARAM_VALUE);
        }
#endif
    }

    return ret;
}

/* Design: MCAL-42131, MCAL-42132, MCAL-42133, MCAL-42134 */
FUNC(Std_ReturnType, CDD_CMPSS_CODE)
Cdd_Cmpss_InitFilter(VAR(uint8, AUTOMATIC) InstanceId, VAR(Cdd_Cmpss_CompSideType, AUTOMATIC) Side)
{
    Std_ReturnType ret = E_NOT_OK;

#if (STD_ON == CDD_CMPSS_DEV_ERROR_DETECT)
    if (E_OK != Cdd_Cmpss_ValidateInitAndInstanceId(InstanceId, CDD_CMPSS_SID_INIT_FILTER))
    {
        /* ret = E_NOT_OK already */
    }
    else if (CDD_CMPSS_SIDE_INVALID <= Side)
    {
        (void)Det_ReportError(CDD_CMPSS_MODULE_ID, CDD_CMPSS_INSTANCE_ID, CDD_CMPSS_SID_INIT_FILTER,
                              CDD_CMPSS_E_PARAM_SIDE);
        /* ret = E_NOT_OK already */
    }
    else
#endif
    {
        SchM_Enter_Cdd_Cmpss_CDD_CMPSS_EXCLUSIVE_AREA_0();
        Cdd_Cmpss_Priv_TriggerFilterInit(Cdd_Cmpss_CfgPtr->InstCfg[InstanceId].BaseAddress, Side);
        SchM_Exit_Cdd_Cmpss_CDD_CMPSS_EXCLUSIVE_AREA_0();

        ret = E_OK;
    }

    return ret;
}

/*********************************************************************************************************************
 *  Local Functions Definition
 *********************************************************************************************************************/

#if (STD_ON == CDD_CMPSS_DEV_ERROR_DETECT)
static FUNC(Std_ReturnType, CDD_CMPSS_CODE)
    Cdd_Cmpss_ValidateInitAndInstanceId(VAR(uint8, AUTOMATIC) InstanceId, VAR(uint8, AUTOMATIC) ServiceId)
{
    VAR(Std_ReturnType, AUTOMATIC) ret_val = E_NOT_OK;

    if (FALSE == Cdd_Cmpss_IsInitialized)
    {
        (void)Det_ReportError(CDD_CMPSS_MODULE_ID, CDD_CMPSS_INSTANCE_ID, ServiceId, CDD_CMPSS_E_UNINIT);
    }
    else if (InstanceId >= CDD_CMPSS_HW_INSTANCE_COUNT)
    {
        (void)Det_ReportError(CDD_CMPSS_MODULE_ID, CDD_CMPSS_INSTANCE_ID, ServiceId, CDD_CMPSS_E_PARAM_VALUE);
    }
    else
    {
        ret_val = E_OK;
    }

    return ret_val;
}
#endif /* CDD_CMPSS_DEV_ERROR_DETECT */

#define CDD_CMPSS_STOP_SEC_CODE
#include "Cdd_Cmpss_MemMap.h"

/*********************************************************************************************************************
 *  End of File: Cdd_Cmpss.c
 *********************************************************************************************************************/

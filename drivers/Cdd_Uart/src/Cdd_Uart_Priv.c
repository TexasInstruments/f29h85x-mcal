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
 *  File:         Cdd_Uart_Priv.c
 *  Generator:    None
 *
 *  Description:  This file contains the UART MCAL driver private API's definitions specific to
 *device
 *********************************************************************************************************************/

/*********************************************************************************************************************
 * Header Files
 *********************************************************************************************************************/

#include "hw_types.h"
#include "hw_uart.h"
#include "Cdd_Uart.h"
#include "Cdd_Uart_Priv.h"

/*********************************************************************************************************************
 * Version Check (if required)
 *********************************************************************************************************************/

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
 * Local Object Definitions
 *********************************************************************************************************************/

#define CDD_UART_START_SEC_VAR_INIT_UNSPECIFIED
#include "Cdd_Uart_MemMap.h"
/* UART driver object */
P2VAR(Cdd_Uart_ObjectType, CDD_UART_VAR_INIT, CDD_UART_VAR_INIT) Cdd_Uart_ObjPtr = NULL_PTR;
#define CDD_UART_STOP_SEC_VAR_INIT_UNSPECIFIED
#include "Cdd_Uart_MemMap.h"

/*********************************************************************************************************************
 *  Local Function Prototypes
 *********************************************************************************************************************/

/** \brief This function will configure the UART control register.
 *
 * \param[in] UartHwUnitObj Pointer to UART HW unit object.
 * \pre None
 * \post None
 * \return None
 * \retval None
 *
 *****************************************************************************/
static FUNC(void, CDD_UART_CODE)
    Cdd_Uart_CfgCtl(P2VAR(Cdd_Uart_ObjectType, AUTOMATIC, CDD_UART_APPL_DATA) UartHwUnitObj);

/** \brief This function will configure the UART buad rate divisors.
 *
 * \param[in] UartHwUnitObj Pointer to UART HW unit object.
 * \pre None
 * \post None
 * \return None
 * \retval None
 *
 *****************************************************************************/
static FUNC(void, CDD_UART_CODE)
    Cdd_Uart_CfgBrd(P2VAR(Cdd_Uart_ObjectType, AUTOMATIC, CDD_UART_APPL_DATA) UartHwUnitObj);

/** \brief This function will configure the UART Line control register.
 *
 * \param[in] UartHwUnitObj Pointer to UART HW unit object.
 * \pre None
 * \post None
 * \return None
 * \retval None
 *
 *****************************************************************************/
static FUNC(void, CDD_UART_CODE)
    Cdd_Uart_CfgLineCtl(P2VAR(Cdd_Uart_ObjectType, AUTOMATIC, CDD_UART_APPL_DATA) UartHwUnitObj);

/** \brief This function maps the Uart instance Id to HW unit Id.
 *
 * \param[in] UartInstId Uart Instance Id.
 * \pre None
 * \post None
 * \return None
 * \retval None
 *
 *****************************************************************************/
static FUNC(uint8, CDD_UART_CODE) Cdd_Uart_GetHwUnitId(Cdd_Uart_Instance UartInstId);

/*********************************************************************************************************************
 *  Local Inline Function Definitions and Function-Like Macros
 *********************************************************************************************************************/

/*********************************************************************************************************************
 *  External Functions Definition
 *********************************************************************************************************************/

#define CDD_UART_START_SEC_CODE
#include "Cdd_Uart_MemMap.h"

/*
 * Design: MCAL-38910
 */
FUNC(void, CDD_UART_CODE)
Cdd_Uart_SetObj(P2VAR(Cdd_Uart_ObjectType, AUTOMATIC, CDD_UART_APPL_DATA) UartHwUnitObj)
{
    Cdd_Uart_ObjPtr = UartHwUnitObj;
}

/*
 * Design: MCAL-38911
 */
FUNC(void, CDD_UART_CODE)
Cdd_Uart_HwUnitInit(P2VAR(Cdd_Uart_ObjectType, AUTOMATIC, CDD_UART_APPL_DATA) UartHwUnitObj)
{
    uint32 uartBaseAddr = UartHwUnitObj->Cdd_Uart_HwUnitCfg->Cdd_Uart_BaseAddr;

    /* Stop UART, disable Write and Read */
    HWREG(uartBaseAddr + UART_O_CTL) &= ~(UART_CTL_UARTEN | UART_CTL_TXE | UART_CTL_RXE);

    /* Configure UART control */
    Cdd_Uart_CfgCtl(UartHwUnitObj);

    /* Configure UART baudrate */
    Cdd_Uart_CfgBrd(UartHwUnitObj);

    /*
     *  IMP - Make sure Line Control configuration is done after Baudrate configuration
     */
    /* Configure UART Line Control */
    Cdd_Uart_CfgLineCtl(UartHwUnitObj);

    /* Enable UART */
    HWREG(uartBaseAddr + UART_O_CTL) |= UART_CTL_UARTEN;
}

/*
 * Design: MCAL-38913
 */
FUNC(Std_ReturnType, CDD_UART_CODE)
Cdd_Uart_IsWriteBusy(P2VAR(Cdd_Uart_ObjectType, AUTOMATIC, CDD_UART_APPL_DATA) UartHwUnitObj)
{
    uint32         uartBaseAddr = UartHwUnitObj->Cdd_Uart_HwUnitCfg->Cdd_Uart_BaseAddr;
    uint32         fifoStatus   = HWREG(uartBaseAddr + UART_O_FR);
    Std_ReturnType rev_val      = E_OK;

    if (TRUE == UartHwUnitObj->Cdd_Uart_HwUnitCfg->Cdd_Uart_WriteEnable)
    {
        if ((NULL_PTR != UartHwUnitObj->Cdd_Uart_WriteTransaction.Cdd_Uart_WriteBuf) ||
            (UART_FR_TXFE != (fifoStatus & UART_FR_TXFE)))
        {
            rev_val = E_NOT_OK;
        }
    }

    return rev_val;
}

/*
 * Design: MCAL-38914
 */
FUNC(Std_ReturnType, CDD_UART_CODE)
Cdd_Uart_IsReadBusy(P2VAR(Cdd_Uart_ObjectType, AUTOMATIC, CDD_UART_APPL_DATA) UartHwUnitObj)
{
    uint32         uartBaseAddr = UartHwUnitObj->Cdd_Uart_HwUnitCfg->Cdd_Uart_BaseAddr;
    uint32         fifoStatus   = HWREG(uartBaseAddr + UART_O_FR);
    Std_ReturnType rev_val      = E_OK;

    if (TRUE == UartHwUnitObj->Cdd_Uart_HwUnitCfg->Cdd_Uart_ReadEnable)
    {
        if ((NULL_PTR != UartHwUnitObj->Cdd_Uart_ReadTransaction.Cdd_Uart_ReadBuf) ||
            (UART_FR_RXFE != (fifoStatus & UART_FR_RXFE)))
        {
            rev_val = E_NOT_OK;
        }
    }

    return rev_val;
}

/*
 * Design: MCAL-38915
 */
FUNC(void, CDD_UART_CODE)
Cdd_Uart_PrivFlushReadFifo(P2VAR(Cdd_Uart_ObjectType, AUTOMATIC, CDD_UART_APPL_DATA) UartHwUnitObj)
{
    uint8  depth        = 0U;
    uint32 uartBaseAddr = UartHwUnitObj->Cdd_Uart_HwUnitCfg->Cdd_Uart_BaseAddr;

    /* Flush the RX fifo */
    for (depth = 0U; depth < CDD_UART_FIFO_DEPTH; depth++)
    {
        (void)HWREGB(uartBaseAddr + UART_O_DR);
    }
}

/*
 * Design: MCAL-38912
 */
FUNC(void, CDD_UART_CODE)
Cdd_Uart_HwUnitDeinit(P2VAR(Cdd_Uart_ObjectType, AUTOMATIC, CDD_UART_APPL_DATA) UartHwUnitObj)
{
    uint32 uartBaseAddr = UartHwUnitObj->Cdd_Uart_HwUnitCfg->Cdd_Uart_BaseAddr;

    /* Stop UART, disable Write and Read */
    HWREG(uartBaseAddr + UART_O_CTL) &= ~(UART_CTL_UARTEN | UART_CTL_TXE | UART_CTL_RXE);
}

/*
 * Design: MCAL-38916
 */
FUNC(void, CDD_UART_CODE)
Cdd_Uart_ConfigWriteTrans(P2VAR(Cdd_Uart_WriteTransactionType, AUTOMATIC, CDD_UART_APPL_DATA) UartWriteTrans,
                          P2CONST(Cdd_Uart_DataBufferType, AUTOMATIC, CDD_UART_APPL_DATA) SrcBufferPtr, uint32 Count)
{
    UartWriteTrans->Cdd_Uart_WriteBuf       = SrcBufferPtr;
    UartWriteTrans->Cdd_Uart_WriteCount     = Count;
    UartWriteTrans->Cdd_Uart_CurrWriteCount = 0U;
}

/*
 * Design: MCAL-38917
 */
FUNC(void, CDD_UART_CODE)
Cdd_Uart_ConfigReadTrans(P2VAR(Cdd_Uart_ReadTransactionType, AUTOMATIC, CDD_UART_APPL_DATA) UartReadTrans,
                         P2VAR(Cdd_Uart_DataBufferType, AUTOMATIC, CDD_UART_APPL_DATA) DestBufferPtr, uint32 Count)
{
    UartReadTrans->Cdd_Uart_ReadBuf       = DestBufferPtr;
    UartReadTrans->Cdd_Uart_ReadCount     = Count;
    UartReadTrans->Cdd_Uart_CurrReadCount = 0U;
}

/*
 * Design: MCAL-38918
 */
FUNC(void, CDD_UART_CODE)
Cdd_Uart_PushWriteFifo(P2VAR(Cdd_Uart_ObjectType, AUTOMATIC, CDD_UART_APPL_DATA) UartHwUnitObj)
{
    uint8                          depth        = 0U;
    uint32                         uartBaseAddr = UartHwUnitObj->Cdd_Uart_HwUnitCfg->Cdd_Uart_BaseAddr;
    const Cdd_Uart_DataBufferType *srcAddr      = UartHwUnitObj->Cdd_Uart_WriteTransaction.Cdd_Uart_WriteBuf;

    /* Write bytes until Write fifo is FULL or write count is over */
    for (depth = 0U; depth < CDD_UART_FIFO_DEPTH; depth++)
    {
        if ((UART_FR_TXFF != (HWREG(uartBaseAddr + UART_O_FR) & UART_FR_TXFF)) &&
            (UartHwUnitObj->Cdd_Uart_WriteTransaction.Cdd_Uart_CurrWriteCount <
             UartHwUnitObj->Cdd_Uart_WriteTransaction.Cdd_Uart_WriteCount))
        {
            HWREGB(uartBaseAddr + UART_O_DR) =
                *(srcAddr + UartHwUnitObj->Cdd_Uart_WriteTransaction.Cdd_Uart_CurrWriteCount);
            UartHwUnitObj->Cdd_Uart_WriteTransaction.Cdd_Uart_CurrWriteCount++;
        }
        else
        {
            break;
        }
    }

    /* Check if all bytes written */
    if (UartHwUnitObj->Cdd_Uart_WriteTransaction.Cdd_Uart_CurrWriteCount ==
        UartHwUnitObj->Cdd_Uart_WriteTransaction.Cdd_Uart_WriteCount)
    {
        Cdd_Uart_ConfigWriteTrans(&UartHwUnitObj->Cdd_Uart_WriteTransaction, NULL_PTR, 0U);

        if (NULL_PTR != UartHwUnitObj->Cdd_Uart_HwUnitCfg->Cdd_Uart_WriteCompleteCb)
        {
            UartHwUnitObj->Cdd_Uart_HwUnitCfg->Cdd_Uart_WriteCompleteCb();
        }
    }
}

/*
 * Design: MCAL-38919
 */
FUNC(void, CDD_UART_CODE)
Cdd_Uart_PullReadFifo(P2VAR(Cdd_Uart_ObjectType, AUTOMATIC, CDD_UART_APPL_DATA) UartHwUnitObj)
{
    uint8                    depth        = 0U;
    uint32                   uartBaseAddr = UartHwUnitObj->Cdd_Uart_HwUnitCfg->Cdd_Uart_BaseAddr;
    Cdd_Uart_DataBufferType *dstAddr      = UartHwUnitObj->Cdd_Uart_ReadTransaction.Cdd_Uart_ReadBuf;

    /* Read bytes until Read fifo is EMPTY or read count is over */
    for (depth = 0U; depth < CDD_UART_FIFO_DEPTH; depth++)
    {
        if ((UART_FR_RXFE != (HWREG(uartBaseAddr + UART_O_FR) & UART_FR_RXFE)) &&
            (UartHwUnitObj->Cdd_Uart_ReadTransaction.Cdd_Uart_CurrReadCount <
             UartHwUnitObj->Cdd_Uart_ReadTransaction.Cdd_Uart_ReadCount))
        {
            *(dstAddr + UartHwUnitObj->Cdd_Uart_ReadTransaction.Cdd_Uart_CurrReadCount) =
                HWREGB(uartBaseAddr + UART_O_DR);
            UartHwUnitObj->Cdd_Uart_ReadTransaction.Cdd_Uart_CurrReadCount++;
        }
        else
        {
            break;
        }
    }

    /* Check if all bytes read */
    if (UartHwUnitObj->Cdd_Uart_ReadTransaction.Cdd_Uart_CurrReadCount ==
        UartHwUnitObj->Cdd_Uart_ReadTransaction.Cdd_Uart_ReadCount)
    {
        Cdd_Uart_ConfigReadTrans(&UartHwUnitObj->Cdd_Uart_ReadTransaction, NULL_PTR, 0U);

        if (NULL_PTR != UartHwUnitObj->Cdd_Uart_HwUnitCfg->Cdd_Uart_ReadCompleteCb)
        {
            UartHwUnitObj->Cdd_Uart_HwUnitCfg->Cdd_Uart_ReadCompleteCb();
        }
    }
}

/*
 * Design: MCAL-38920
 */
FUNC(Std_ReturnType, CDD_UART_CODE)
Cdd_Uart_CheckParam(P2VAR(Cdd_Uart_ObjectType, AUTOMATIC, CDD_UART_APPL_DATA) UartHwUnitObj,
                    P2CONST(Cdd_Uart_DataBufferType, AUTOMATIC, CDD_UART_APPL_DATA) BufferPtr, uint32 Count)
{
    Std_ReturnType ret_value = E_OK;

    if ((NULL_PTR == UartHwUnitObj) || (NULL_PTR == BufferPtr) || (0U == Count))
    {
        ret_value = E_NOT_OK;
    }
    else if (NULL_PTR == UartHwUnitObj->Cdd_Uart_HwUnitCfg)
    {
        ret_value = E_NOT_OK;
    }
    else
    {
        /* Do nothing */
    }

    return ret_value;
}

/*
 * Design: MCAL-38921
 */
FUNC(void, CDD_UART_CODE)
Cdd_Uart_EnableWriteIntr(P2VAR(Cdd_Uart_ObjectType, AUTOMATIC, CDD_UART_APPL_DATA) UartHwUnitObj, boolean Enable)
{
    uint32 uartBaseAddr = UartHwUnitObj->Cdd_Uart_HwUnitCfg->Cdd_Uart_BaseAddr;

    if (TRUE == Enable)
    {
        HWREG(uartBaseAddr + UART_O_IM) |= UART_IM_TXIM;
    }
    else
    {
        HWREG(uartBaseAddr + UART_O_IM) &= ~(UART_IM_TXIM);
    }
}

/*
 * Design: MCAL-38922
 */
FUNC(void, CDD_UART_CODE)
Cdd_Uart_EnableReadIntr(P2VAR(Cdd_Uart_ObjectType, AUTOMATIC, CDD_UART_APPL_DATA) UartHwUnitObj, boolean Enable)
{
    uint32 uartBaseAddr = UartHwUnitObj->Cdd_Uart_HwUnitCfg->Cdd_Uart_BaseAddr;

    if (TRUE == Enable)
    {
        HWREG(uartBaseAddr + UART_O_IM) |=
            (UART_IM_RXIM | UART_IM_BEIM | UART_IM_FEIM | UART_IM_OEIM | UART_IM_PEIM | UART_IM_RTIM);
    }
    else
    {
        HWREG(uartBaseAddr + UART_O_IM) &=
            ~(UART_IM_RXIM | UART_IM_BEIM | UART_IM_FEIM | UART_IM_OEIM | UART_IM_PEIM | UART_IM_RTIM);
    }
}

/*
 * Design: MCAL-38923
 */
FUNC(Std_ReturnType, CDD_UART_CODE)
Cdd_Uart_CheckReadErrors(P2VAR(Cdd_Uart_ObjectType, AUTOMATIC, CDD_UART_APPL_DATA) UartHwUnitObj)
{
    uint32         uartBaseAddr = UartHwUnitObj->Cdd_Uart_HwUnitCfg->Cdd_Uart_BaseAddr;
    Std_ReturnType ret_value    = E_OK;
    uint8          errBits      = CDD_UART_NO_ERROR;
    uint32         readStatusReg;

    readStatusReg = HWREG(uartBaseAddr + UART_O_RSR);
    errBits       = (uint8)(readStatusReg & (UART_RSR_BE | UART_RSR_FE | UART_RSR_OE | UART_RSR_PE));

    if (0U != errBits)
    {
        /* Store the detected errors*/
        UartHwUnitObj->Cdd_Uart_Error = errBits;
        /*Return NOT OK if any error occurred*/
        ret_value = E_NOT_OK;
    }

    return ret_value;
}

/*
 * Design: MCAL-38924
 */
FUNC(void, CDD_UART_CODE)
Cdd_Uart_WriteInterruptHandler(P2VAR(Cdd_Uart_ObjectType, AUTOMATIC, CDD_UART_APPL_DATA) UartHwUnitObj)
{
    if (NULL_PTR != UartHwUnitObj->Cdd_Uart_WriteTransaction.Cdd_Uart_WriteBuf)
    {
        /* Push to Write fifo */
        Cdd_Uart_PushWriteFifo(UartHwUnitObj);
    }

    if (NULL_PTR == UartHwUnitObj->Cdd_Uart_WriteTransaction.Cdd_Uart_WriteBuf)
    {
        /* Disable Write interrupt */
        Cdd_Uart_EnableWriteIntr(UartHwUnitObj, FALSE);
    }
}

/*
 * Design: MCAL-38925
 */
FUNC(void, CDD_UART_CODE)
Cdd_Uart_ReadInterruptHandler(P2VAR(Cdd_Uart_ObjectType, AUTOMATIC, CDD_UART_APPL_DATA) UartHwUnitObj)
{
    if (NULL_PTR != UartHwUnitObj->Cdd_Uart_ReadTransaction.Cdd_Uart_ReadBuf)
    {
        /* Pull from Read fifo */
        Cdd_Uart_PullReadFifo(UartHwUnitObj);
    }

    if (NULL_PTR == UartHwUnitObj->Cdd_Uart_ReadTransaction.Cdd_Uart_ReadBuf)
    {
        /* Disable Read interrupt */
        Cdd_Uart_EnableReadIntr(UartHwUnitObj, FALSE);
    }
}

/*
 * Design: MCAL-38926
 */
FUNC(void, CDD_UART_CODE)
Cdd_Uart_ErrorInterruptHandler(P2VAR(Cdd_Uart_ObjectType, AUTOMATIC, CDD_UART_APPL_DATA) UartHwUnitObj)
{
    uint32 uartBaseAddr = UartHwUnitObj->Cdd_Uart_HwUnitCfg->Cdd_Uart_BaseAddr;

    /* Clear error status */
    HWREG(uartBaseAddr + UART_O_ECR) = CDD_UART_ECR_CLEAR_ALL;

    /* Cancel current read transaction  */
    Cdd_Uart_ConfigReadTrans(&UartHwUnitObj->Cdd_Uart_ReadTransaction, NULL_PTR, 0U);

    /* Disable Read interrupt */
    Cdd_Uart_EnableReadIntr(UartHwUnitObj, FALSE);

    /* Flush read fifo */
    Cdd_Uart_PrivFlushReadFifo(UartHwUnitObj);

    /* Error callback */
    if (NULL_PTR != UartHwUnitObj->Cdd_Uart_HwUnitCfg->Cdd_Uart_ErrorCb)
    {
        UartHwUnitObj->Cdd_Uart_HwUnitCfg->Cdd_Uart_ErrorCb();
    }
}

/*
 * Design: MCAL-38927,MCAL-38896
 */
FUNC(void, CDD_UART_CODE) Cdd_Uart_ProcessISR(Cdd_Uart_Instance UartInstId)
{
    uint8                HwUnitId      = Cdd_Uart_GetHwUnitId(UartInstId);
    Cdd_Uart_ObjectType *UartHwUnitObj = &Cdd_Uart_ObjPtr[HwUnitId];
    uint32               uartBaseAddr  = UartHwUnitObj->Cdd_Uart_HwUnitCfg->Cdd_Uart_BaseAddr;
    uint32               uartIntStatus = HWREG(uartBaseAddr + UART_O_MIS);

    /* Clear interrupts */
    HWREG(uartBaseAddr + UART_O_ICR)         = uartIntStatus;
    HWREG(uartBaseAddr + UART_O_GLB_INT_CLR) = UART_GLB_INT_CLR_INT_FLG_CLR;

    /* Error interrupt */
    if (0U != (uartIntStatus & (UART_IM_FEIM | UART_IM_PEIM | UART_IM_BEIM | UART_IM_OEIM)))
    {
        /* Read the error to update the Errorstatus pointer */
        (void)Cdd_Uart_CheckReadErrors(UartHwUnitObj);
        /* Error Handler */
        Cdd_Uart_ErrorInterruptHandler(UartHwUnitObj);
    }
    else if (0U != (uartIntStatus & (UART_MIS_RXMIS | UART_MIS_RTMIS)))
    {
        /* RX interrupt or read timeout */
        Cdd_Uart_ReadInterruptHandler(UartHwUnitObj);
    }
    else
    {
        /* Do nothing */
    }

    /* TX interrupt */
    if (UART_MIS_TXMIS == (uartIntStatus & UART_MIS_TXMIS))
    {
        Cdd_Uart_WriteInterruptHandler(UartHwUnitObj);
    }
}

/*********************************************************************************************************************
 *  Local Functions Definition
 *********************************************************************************************************************/

static FUNC(void, CDD_UART_CODE)
    Cdd_Uart_CfgCtl(P2VAR(Cdd_Uart_ObjectType, AUTOMATIC, CDD_UART_APPL_DATA) UartHwUnitObj)
{
    uint32 uartBaseAddr = UartHwUnitObj->Cdd_Uart_HwUnitCfg->Cdd_Uart_BaseAddr;

    /* Enable Write */
    if (TRUE == UartHwUnitObj->Cdd_Uart_HwUnitCfg->Cdd_Uart_WriteEnable)
    {
        HWREG(uartBaseAddr + UART_O_CTL) |= UART_CTL_TXE;
    }

    /* Enable Read */
    if (TRUE == UartHwUnitObj->Cdd_Uart_HwUnitCfg->Cdd_Uart_ReadEnable)
    {
        HWREG(uartBaseAddr + UART_O_CTL) |= UART_CTL_RXE;
    }

    /* Loopback Enable */
    if (TRUE == UartHwUnitObj->Cdd_Uart_HwUnitCfg->Cdd_Uart_LoopbackEnable)
    {
        HWREG(uartBaseAddr + UART_O_CTL) |= UART_CTL_LBE;
    }
    else
    {
        HWREG(uartBaseAddr + UART_O_CTL) &= ~(UART_CTL_LBE);
    }
}

static FUNC(void, CDD_UART_CODE)
    Cdd_Uart_CfgBrd(P2VAR(Cdd_Uart_ObjectType, AUTOMATIC, CDD_UART_APPL_DATA) UartHwUnitObj)
{
    uint32 uartBaseAddr = UartHwUnitObj->Cdd_Uart_HwUnitCfg->Cdd_Uart_BaseAddr;
    uint32 uartFbrDiv   = UartHwUnitObj->Cdd_Uart_HwUnitCfg->Cdd_Uart_BaudRateCfg;

    /* Baudrate configuration */
    if (UartHwUnitObj->Cdd_Uart_HwUnitCfg->Cdd_Uart_HighSpeedEnable == TRUE)
    {
        /* Enable high speed mode */
        HWREG(uartBaseAddr + UART_O_CTL) |= UART_CTL_HSE;
    }
    else
    {
        /* Disable high speed mode */
        HWREG(uartBaseAddr + UART_O_CTL) &= ~(UART_CTL_HSE);
    }
    /*
     *  BRD = (IBRD + FBRD) = UartSysClk/(ClkDiv * BaudRate), ClkDiv = 16 if HSE = 0, ClkDiv = 8 if
     * HSE = 1 IBRD is 16 bits and FBRD is 6 bits 'uartFbrDiv' is fixed point with 6 binary points
     * hence it is multiplied by 64
     */

    HWREG(uartBaseAddr + UART_O_IBRD) = ((uartFbrDiv / 64U) << UART_IBRD_DIVINT_S) & UART_IBRD_DIVINT_M;
    HWREG(uartBaseAddr + UART_O_FBRD) = ((uartFbrDiv % 64U) << UART_FBRD_DIVFRAC_S) & UART_FBRD_DIVFRAC_M;
}

static FUNC(void, CDD_UART_CODE)
    Cdd_Uart_CfgLineCtl(P2VAR(Cdd_Uart_ObjectType, AUTOMATIC, CDD_UART_APPL_DATA) UartHwUnitObj)
{
    uint32 uartBaseAddr = UartHwUnitObj->Cdd_Uart_HwUnitCfg->Cdd_Uart_BaseAddr;

    /* Read current LCRH value once; all bit manipulations use the local
     * variable and a single register write is performed at the end. */
    uint32 lcrh = HWREG(uartBaseAddr + UART_O_LCRH);

    /* Fifo enable/disable */
    if (TRUE == UartHwUnitObj->Cdd_Uart_HwUnitCfg->Cdd_Uart_FifoEnable)
    {
        lcrh |= UART_LCRH_FEN;

        /* Write and Read fifo level */
        HWREG(uartBaseAddr + UART_O_IFLS) =
            ((((uint32)UartHwUnitObj->Cdd_Uart_HwUnitCfg->Cdd_Uart_WriteFifoLvl << UART_IFLS_TXIFLSEL_S) &
              UART_IFLS_TXIFLSEL_M) |
             (((uint32)UartHwUnitObj->Cdd_Uart_HwUnitCfg->Cdd_Uart_ReadFifoLvl << UART_IFLS_RXIFLSEL_S) &
              UART_IFLS_RXIFLSEL_M));
    }
    else
    {
        lcrh &= ~(UART_LCRH_FEN);
    }

    /*
     * Configure parity (PEN, EPS, SPS bits of UARTLCRH).
     *
     * The Cdd_Uart_ParityMode enum encodes the EPS (bit 2) and SPS (bit 7)
     * register values directly, so all four parity modes are applied with a
     * single masked write — no if/else chain needed:
     *
     *   lcrh = (lcrh & ~(SPS|EPS)) | PEN | (uint32)ParityMode
     *
     * Mode mapping:
     *   ODD        (0x00): EPS=0, SPS=0 — normal odd parity
     *   EVEN       (0x04): EPS=1, SPS=0 — normal even parity
     *   STICK_ZERO (0x84): EPS=1, SPS=1 — parity bit always 0
     *   STICK_ONE  (0x80): EPS=0, SPS=1 — parity bit always 1
     *
     * PEN is always set separately via UART_LCRH_PEN when parity is enabled.
     */
    if (TRUE == UartHwUnitObj->Cdd_Uart_HwUnitCfg->Cdd_Uart_ParityEnable)
    {
        lcrh = (lcrh & ~(UART_LCRH_SPS | UART_LCRH_EPS)) | UART_LCRH_PEN |
               (uint32)UartHwUnitObj->Cdd_Uart_HwUnitCfg->Cdd_Uart_ParityMode;
    }
    else
    {
        /* Parity disabled: clear PEN, EPS and SPS */
        lcrh &= ~(UART_LCRH_PEN | UART_LCRH_SPS | UART_LCRH_EPS);
    }

    /* Word length */
    lcrh &= ~(UART_LCRH_WLEN_M);
    lcrh |=
        (((uint32)UartHwUnitObj->Cdd_Uart_HwUnitCfg->Cdd_Uart_WordLengthCfg << UART_LCRH_WLEN_S) & UART_LCRH_WLEN_M);

    /* Stop bits */
    if (CDD_UART_STOP_BITS_1 == UartHwUnitObj->Cdd_Uart_HwUnitCfg->Cdd_Uart_StopBitsCfg)
    {
        lcrh &= ~(UART_LCRH_STP2);
    }
    else
    {
        lcrh |= UART_LCRH_STP2;
    }

    /* Write all LCRH bits in a single register write */
    HWREG(uartBaseAddr + UART_O_LCRH) = lcrh;
}

static FUNC(uint8, CDD_UART_CODE) Cdd_Uart_GetHwUnitId(Cdd_Uart_Instance UartInstId)
{
    uint8                HwUnitId      = 0U;
    uint8                hwUnit        = 0U;
    Cdd_Uart_ObjectType *UartHwUnitObj = NULL_PTR;

    for (hwUnit = 0U; hwUnit < CDD_UART_MAX_NUM_HWUNIT; hwUnit++)
    {
        UartHwUnitObj = &Cdd_Uart_ObjPtr[hwUnit];

        if (UartHwUnitObj->Cdd_Uart_HwUnitCfg->Cdd_Uart_InstanceId == UartInstId)
        {
            HwUnitId = hwUnit;
            break;
        }
    }

    return HwUnitId;
}

#define CDD_UART_STOP_SEC_CODE
#include "Cdd_Uart_MemMap.h"

/*********************************************************************************************************************
 *  End of File: Cdd_Uart_Priv.c
 *********************************************************************************************************************/

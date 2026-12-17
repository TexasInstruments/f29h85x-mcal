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
#if (STD_ON == CDD_UART_DMA_SUPPORTED)
/** \brief Interrupts kept enabled during a Read DMA transfer: only the error interrupts.
 * RTIM/RXIM are excluded while DMA owns the FIFO, and restored together once DMA ends or
 * fails to start. */
#define CDD_UART_DMA_READ_AUX_IM_MASK (UART_IM_BEIM | UART_IM_FEIM | UART_IM_OEIM | UART_IM_PEIM)
#endif /* (STD_ON == CDD_UART_DMA_SUPPORTED) */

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

#if (STD_ON == CDD_UART_DMA_SUPPORTED)
#define CDD_UART_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "Cdd_Uart_MemMap.h"
/* Cdd_Dma channel busy flags, one per Cdd_Dma channel ID. */
static VAR(boolean, CDD_UART_VAR_NO_INIT) Cdd_Uart_DmaChBusy[CDD_DMA_CHANNEL_COUNT];
#define CDD_UART_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "Cdd_Uart_MemMap.h"
#endif /* (STD_ON == CDD_UART_DMA_SUPPORTED) */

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

#if (STD_ON == CDD_UART_DMA_SUPPORTED)
/** \brief Returns the Cdd_Dma channel ID configured for the given direction of a HW unit.
 *
 * \param[in] UartHwUnitObj Pointer to UART HW unit object.
 * \param[in] IsRead TRUE for Read direction, FALSE for Write direction.
 * \pre None
 * \post None
 * \return uint8
 * \retval Cdd_Dma channel ID of the direction (CDD_UART_DMA_CHANNEL_INVALID if the direction does not use DMA)
 *
 *****************************************************************************/
static FUNC(uint8, CDD_UART_CODE)
    Cdd_Uart_DmaGetChannelId(P2CONST(Cdd_Uart_ObjectType, AUTOMATIC, CDD_UART_APPL_DATA) UartHwUnitObj, boolean IsRead);

/** \brief Stops the Cdd_Dma channel only if it is still running.
 *
 * \param[in] ChannelId Cdd_Dma channel ID.
 * \pre None
 * \post The channel is not running
 * \return None
 * \retval None
 *
 *****************************************************************************/
static FUNC(void, CDD_UART_CODE) Cdd_Uart_DmaStopIfRunning(uint8 ChannelId);
#endif /* (STD_ON == CDD_UART_DMA_SUPPORTED) */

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

#if (STD_ON == CDD_UART_DMA_SUPPORTED)
    /* RXDMAE/TXDMAE/DMAERR off initially; enabled per-transaction in Cdd_Uart_DmaStartChannelTransfer(). */
    HWREG(uartBaseAddr + UART_O_DMACTL) &= ~(UART_DMACTL_RXDMAE | UART_DMACTL_TXDMAE | UART_DMACTL_DMAERR);
#endif /* (STD_ON == CDD_UART_DMA_SUPPORTED) */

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
#if (STD_ON == CDD_UART_DMA_SUPPORTED)
    UartWriteTrans->Cdd_Uart_DmaActive   = FALSE;
    UartWriteTrans->Cdd_Uart_DmaElements = 0U;
#endif /* (STD_ON == CDD_UART_DMA_SUPPORTED) */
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
#if (STD_ON == CDD_UART_DMA_SUPPORTED)
    UartReadTrans->Cdd_Uart_DmaActive   = FALSE;
    UartReadTrans->Cdd_Uart_DmaElements = 0U;
#endif /* (STD_ON == CDD_UART_DMA_SUPPORTED) */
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

        /* Disable Write interrupt before invoking the completion callback so the
         * callback runs with the interrupt disabled, preventing re-entrancy. */
        Cdd_Uart_EnableWriteIntr(UartHwUnitObj, FALSE);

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

        /* Disable Read interrupt before invoking the completion callback so the
         * callback runs with the interrupt disabled, preventing re-entrancy. */
        Cdd_Uart_EnableReadIntr(UartHwUnitObj, FALSE);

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
}

/*
 * Design: MCAL-38926
 */
FUNC(void, CDD_UART_CODE)
Cdd_Uart_ErrorInterruptHandler(P2VAR(Cdd_Uart_ObjectType, AUTOMATIC, CDD_UART_APPL_DATA) UartHwUnitObj)
{
    uint32 uartBaseAddr = UartHwUnitObj->Cdd_Uart_HwUnitCfg->Cdd_Uart_BaseAddr;

#if (STD_ON == CDD_UART_DMA_SUPPORTED)
    /* A UART receive error can happen while RX DMA is still running. DMAERR is set for every RX
     * DMA transfer, so the UART hardware automatically stops generating further
     * RTDMA receive requests the moment this error occurs. The RTDMA channel still needs to be
     * explicitly stopped and reset by software, and the driver's own DmaActive/DmaElements
     * state needs to be cleared too, and is a no-op if no RX DMA phase is currently active.  */
    Cdd_Uart_DmaAbortChannelTransfer(UartHwUnitObj, TRUE);
#endif /* (STD_ON == CDD_UART_DMA_SUPPORTED) */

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

#if (STD_ON == CDD_UART_DMA_SUPPORTED)

FUNC(uint32, CDD_UART_CODE) Cdd_Uart_DmaCalcEligibleBytes(uint8 ThresholdBytes, uint32 Count)
{
    uint32 dmaElements = 0U;

    if (Count >= (uint32)ThresholdBytes)
    {
        /* Largest multiple of ThresholdBytes that is <= Count */
        dmaElements = (Count / (uint32)ThresholdBytes) * (uint32)ThresholdBytes;
    }

    return dmaElements;
}

FUNC(Std_ReturnType, CDD_UART_CODE) Cdd_Uart_DmaCheckTransferSize(uint8 ThresholdBytes, uint32 DmaEligibleBytes)
{
    Std_ReturnType retVal = E_OK;

    /* DmaEligibleBytes is an exact multiple of ThresholdBytes (see Cdd_Uart_DmaCalcEligibleBytes()), so the division
     * gives the RTDMA transfer size (number of bursts). Reject it if it exceeds CDD_DMA_MAX_TRANSFER_SIZE.
     * ThresholdBytes is never 0 here: the configurator always generates a non-zero value (2..14) for a direction that
     * has DMA enabled, and this function is only called for such a direction. */
    if ((DmaEligibleBytes / (uint32)ThresholdBytes) > (uint32)CDD_DMA_MAX_TRANSFER_SIZE)
    {
        retVal = E_NOT_OK;
    }

    return retVal;
}

FUNC(Std_ReturnType, CDD_UART_CODE)
Cdd_Uart_DmaConfigWriteChannel(P2VAR(Cdd_Uart_ObjectType, AUTOMATIC, CDD_UART_APPL_DATA) UartHwUnitObj,
                               uint32 DmaElements)
{
    Cdd_Dma_ChannelParamsType  chParams;
    Cdd_Dma_TransferParamsType xferParams;
    uint32                     uartDrAddr = UartHwUnitObj->Cdd_Uart_HwUnitCfg->Cdd_Uart_BaseAddr + UART_O_DR;
    /* Source address = start of the write buffer + bytes already sent by earlier DMA transfers of this write. */
    uint32                     srcAddr = (uint32)UartHwUnitObj->Cdd_Uart_WriteTransaction.Cdd_Uart_WriteBuf +
                     UartHwUnitObj->Cdd_Uart_WriteTransaction.Cdd_Uart_CurrWriteCount;
    Std_ReturnType retVal = E_OK;

    retVal |= Cdd_Dma_ClearPeripheralEventTrigger(UartHwUnitObj->Cdd_Uart_HwUnitCfg->Cdd_Uart_DmaWriteChannelId);

    /* UARTDR is 8-bit wide */
    chParams.DataSize   = CDD_DMA_CHANNEL_DATASIZE_MODE_8;
    chParams.WrDataSize = CDD_DMA_CHANNEL_WR_DATASIZE_MODE_8;
    /* One-shot disabled: one burst per Write FIFO threshold trigger, needing TransferSize
     * triggers to complete.
     * Continuous disabled: channel stops after TransferSize bursts and must be re-armed by
     * Cdd_Dma_StartChannelTransfer() for the next Cdd_Uart_Write() call. */
    chParams.OneShotMode    = CDD_DMA_ONESHOT_MODE_DISABLED;
    chParams.ContinuousMode = CDD_DMA_CONTINUOUS_MODE_DISABLED;
    /* The RTDMA channel end-of-transfer interrupt is the completion signal: it fires only after all TransferSize
     * bursts have been moved, and reaches this driver through Cdd_Uart_DmaWriteChannelCompleteNotify(), which must be
     * configured as the CddDmaChIntNotification of the referenced Cdd_Dma channel. The UART's own DMATXRIS dma_done
     * flag is not used. */
    chParams.ChannelIntEnable         = CDD_DMA_CHANNEL_INTERRUPT_ENABLED;
    chParams.ChIntMode                = CDD_DMA_INT_END_OF_TRANSFER;
    chParams.OverflowIntEnable        = CDD_DMA_OVERFLOW_INTERRUPT_DISABLED;
    chParams.PeripheralEvntTrigEnable = CDD_DMA_PERI_EVT_TRIG_ENABLED;
    chParams.PeripheralEventTrigSrc   = UartHwUnitObj->Cdd_Uart_HwUnitCfg->Cdd_Uart_DmaWritePeriEvtTriggerSrc;
    retVal |= Cdd_Dma_SetChannelProperties(UartHwUnitObj->Cdd_Uart_HwUnitCfg->Cdd_Uart_DmaWriteChannelId, chParams);

    /* BurstSize = Cdd_Uart_DmaWriteThresholdBytes = empty slots in the Write FIFO when the trigger
     * fires, i.e. bytes DMA can safely push in one burst. Pre-computed as the complement of
     * the fill-level threshold (16 - 16*fraction).
     * TransferSize is the RTDMA burst count. DmaElements is a byte count that is an exact
     * multiple of ThresholdBytes, so dividing by BurstSize yields the exact number of bursts
     * needed to move DmaElements bytes in total. */
    xferParams.TransferSizeProperties.BurstSize =
        (uint16)UartHwUnitObj->Cdd_Uart_HwUnitCfg->Cdd_Uart_DmaWriteThresholdBytes;
    xferParams.TransferSizeProperties.TransferSize =
        DmaElements / (uint32)UartHwUnitObj->Cdd_Uart_HwUnitCfg->Cdd_Uart_DmaWriteThresholdBytes;
    /* Src step 1: advances through the write buffer one byte at a time.
     * Dest step 0: UARTDR is a single fixed register address. */
    xferParams.SrcStepSize.SrcBurstStep          = (sint16)1;
    xferParams.SrcStepSize.SrcTransferStep       = (sint16)1;
    xferParams.DestStepSize.DestBurstStep        = (sint16)0;
    xferParams.DestStepSize.DestTransferStep     = (sint16)0;
    xferParams.SrcAddress                        = srcAddr;
    xferParams.DestAddress                       = uartDrAddr;
    xferParams.SrcWrapProperties.SrcWrapSize     = CDD_DMA_MAX_TRANSFER_SIZE;
    xferParams.SrcWrapProperties.SrcWrapStep     = (sint16)0;
    xferParams.SrcWrapProperties.SrcBegAddress   = srcAddr;
    xferParams.DestWrapProperties.DestWrapSize   = CDD_DMA_MAX_TRANSFER_SIZE;
    xferParams.DestWrapProperties.DestWrapStep   = (sint16)0;
    xferParams.DestWrapProperties.DestBegAddress = uartDrAddr;
    retVal |= Cdd_Dma_SetTransferProperties(UartHwUnitObj->Cdd_Uart_HwUnitCfg->Cdd_Uart_DmaWriteChannelId, xferParams);

    return retVal;
}

FUNC(Std_ReturnType, CDD_UART_CODE)
Cdd_Uart_DmaConfigReadChannel(P2VAR(Cdd_Uart_ObjectType, AUTOMATIC, CDD_UART_APPL_DATA) UartHwUnitObj,
                              uint32 DmaElements)
{
    Cdd_Dma_ChannelParamsType  chParams;
    Cdd_Dma_TransferParamsType xferParams;
    uint32                     uartBaseAddr = UartHwUnitObj->Cdd_Uart_HwUnitCfg->Cdd_Uart_BaseAddr;
    uint32                     uartDrAddr   = uartBaseAddr + UART_O_DR;
    /* Destination address = start of the read buffer + bytes already received by earlier DMA transfers of this read. */
    uint32                     destAddr = (uint32)UartHwUnitObj->Cdd_Uart_ReadTransaction.Cdd_Uart_ReadBuf +
                      UartHwUnitObj->Cdd_Uart_ReadTransaction.Cdd_Uart_CurrReadCount;
    Std_ReturnType retVal = E_OK;

    retVal |= Cdd_Dma_ClearPeripheralEventTrigger(UartHwUnitObj->Cdd_Uart_HwUnitCfg->Cdd_Uart_DmaReadChannelId);

    /* UARTDR is byte-wide */
    chParams.DataSize   = CDD_DMA_CHANNEL_DATASIZE_MODE_8;
    chParams.WrDataSize = CDD_DMA_CHANNEL_WR_DATASIZE_MODE_8;
    /* One-shot disabled: one burst per Read FIFO threshold trigger, needing TransferSize
     * triggers to complete.
     * Continuous disabled: channel stops after TransferSize bursts and must be re-armed by
     * Cdd_Dma_StartChannelTransfer() for the next Cdd_Uart_Read() call. */
    chParams.OneShotMode    = CDD_DMA_ONESHOT_MODE_DISABLED;
    chParams.ContinuousMode = CDD_DMA_CONTINUOUS_MODE_DISABLED;
    /* The RTDMA channel end-of-transfer interrupt is the completion signal: it fires only after all TransferSize
     * bursts have been moved, and reaches this driver through Cdd_Uart_DmaReadChannelCompleteNotify(), which must be
     * configured as the CddDmaChIntNotification of the referenced Cdd_Dma channel. The UART's own DMARXRIS dma_done
     * flag is not used. */
    chParams.ChannelIntEnable         = CDD_DMA_CHANNEL_INTERRUPT_ENABLED;
    chParams.ChIntMode                = CDD_DMA_INT_END_OF_TRANSFER;
    chParams.OverflowIntEnable        = CDD_DMA_OVERFLOW_INTERRUPT_DISABLED;
    chParams.PeripheralEvntTrigEnable = CDD_DMA_PERI_EVT_TRIG_ENABLED;
    chParams.PeripheralEventTrigSrc   = UartHwUnitObj->Cdd_Uart_HwUnitCfg->Cdd_Uart_DmaReadPeriEvtTriggerSrc;
    retVal |= Cdd_Dma_SetChannelProperties(UartHwUnitObj->Cdd_Uart_HwUnitCfg->Cdd_Uart_DmaReadChannelId, chParams);

    /* BurstSize = Cdd_Uart_DmaReadThresholdBytes = bytes available in the Read FIFO when the
     * trigger fires (RTDMA burst asserted once fill level reaches the threshold), i.e. bytes
     * DMA can safely pull in one burst.
     * TransferSize is the RTDMA burst count. DmaElements is a byte count that is an exact
     * multiple of ThresholdBytes, so dividing by BurstSize yields the exact number of bursts
     * needed to move DmaElements bytes in total, with none left over. */
    xferParams.TransferSizeProperties.BurstSize =
        (uint16)UartHwUnitObj->Cdd_Uart_HwUnitCfg->Cdd_Uart_DmaReadThresholdBytes;
    xferParams.TransferSizeProperties.TransferSize =
        DmaElements / (uint32)UartHwUnitObj->Cdd_Uart_HwUnitCfg->Cdd_Uart_DmaReadThresholdBytes;
    /* Src step 0: UARTDR is a single fixed register address.
     * Dest step 1: advances through the read buffer one byte at a time. */
    xferParams.SrcStepSize.SrcBurstStep          = (sint16)0;
    xferParams.SrcStepSize.SrcTransferStep       = (sint16)0;
    xferParams.DestStepSize.DestBurstStep        = (sint16)1;
    xferParams.DestStepSize.DestTransferStep     = (sint16)1;
    xferParams.SrcAddress                        = uartDrAddr;
    xferParams.DestAddress                       = destAddr;
    xferParams.SrcWrapProperties.SrcWrapSize     = CDD_DMA_MAX_TRANSFER_SIZE;
    xferParams.SrcWrapProperties.SrcWrapStep     = (sint16)0;
    xferParams.SrcWrapProperties.SrcBegAddress   = uartDrAddr;
    xferParams.DestWrapProperties.DestWrapSize   = CDD_DMA_MAX_TRANSFER_SIZE;
    xferParams.DestWrapProperties.DestWrapStep   = (sint16)0;
    xferParams.DestWrapProperties.DestBegAddress = destAddr;
    retVal |= Cdd_Dma_SetTransferProperties(UartHwUnitObj->Cdd_Uart_HwUnitCfg->Cdd_Uart_DmaReadChannelId, xferParams);

    return retVal;
}

FUNC(void, CDD_UART_CODE) Cdd_Uart_DmaChannelInit(void)
{
    uint8 idx = 0U;

    for (idx = 0U; idx < CDD_DMA_CHANNEL_COUNT; idx++)
    {
        Cdd_Uart_DmaChBusy[idx] = FALSE;
    }
}

FUNC(Std_ReturnType, CDD_UART_CODE)
Cdd_Uart_DmaChannelAcquire(P2CONST(Cdd_Uart_ObjectType, AUTOMATIC, CDD_UART_APPL_DATA) UartHwUnitObj, boolean IsRead)
{
    Std_ReturnType retVal = E_NOT_OK;
    uint8          chId   = Cdd_Uart_DmaGetChannelId(UartHwUnitObj, IsRead);

    if (FALSE == Cdd_Uart_DmaChBusy[chId])
    {
        /* Check and set in one step: the caller is inside the exclusive area */
        Cdd_Uart_DmaChBusy[chId] = TRUE;
        retVal                   = E_OK;
    }

    return retVal;
}

FUNC(void, CDD_UART_CODE)
Cdd_Uart_DmaChannelRelease(P2CONST(Cdd_Uart_ObjectType, AUTOMATIC, CDD_UART_APPL_DATA) UartHwUnitObj, boolean IsRead)
{
    /* Only called after the channel was acquired, so the direction has a valid DMA channel */
    Cdd_Uart_DmaChBusy[Cdd_Uart_DmaGetChannelId(UartHwUnitObj, IsRead)] = FALSE;
}

FUNC(Std_ReturnType, CDD_UART_CODE)
Cdd_Uart_DmaStartChannelTransfer(P2VAR(Cdd_Uart_ObjectType, AUTOMATIC, CDD_UART_APPL_DATA) UartHwUnitObj,
                                 boolean IsRead, uint32 DmaElements)
{
    uint32         uartBaseAddr = UartHwUnitObj->Cdd_Uart_HwUnitCfg->Cdd_Uart_BaseAddr;
    Std_ReturnType retVal       = E_NOT_OK;

    if (TRUE == IsRead)
    {
        retVal = Cdd_Uart_DmaConfigReadChannel(UartHwUnitObj, DmaElements);

        if (E_OK == retVal)
        {
            /* RTIM/RXIM disabled during the DMA phase; restored once DMA ends or fails
             * to start. Only the error interrupts stay enabled via CDD_UART_DMA_READ_AUX_IM_MASK. */
            HWREG(uartBaseAddr + UART_O_IM) &= ~(UART_IM_RTIM | UART_IM_RXIM);
            HWREG(uartBaseAddr + UART_O_IM) |= CDD_UART_DMA_READ_AUX_IM_MASK;
            /* DMAERR set alongside RXDMAE: this makes the UART hardware itself
             * auto-disable RXDMAE the moment a receive error occurs */
            HWREG(uartBaseAddr + UART_O_DMACTL) |= (UART_DMACTL_RXDMAE | UART_DMACTL_DMAERR);

            /* Set DmaActive before starting the channel: a short transfer can complete before the start call
             * returns, and the completion notification is ignored while DmaActive is FALSE. */
            UartHwUnitObj->Cdd_Uart_ReadTransaction.Cdd_Uart_DmaActive   = TRUE;
            UartHwUnitObj->Cdd_Uart_ReadTransaction.Cdd_Uart_DmaElements = DmaElements;

            retVal = Cdd_Dma_StartChannelTransfer(UartHwUnitObj->Cdd_Uart_HwUnitCfg->Cdd_Uart_DmaReadChannelId);

            if (E_OK != retVal)
            {
                /* DMA failed to start: roll back the DMA phase state and tear down the DMA enables. */
                UartHwUnitObj->Cdd_Uart_ReadTransaction.Cdd_Uart_DmaActive   = FALSE;
                UartHwUnitObj->Cdd_Uart_ReadTransaction.Cdd_Uart_DmaElements = 0U;
                HWREG(uartBaseAddr + UART_O_DMACTL) &= ~(UART_DMACTL_RXDMAE | UART_DMACTL_DMAERR);
            }
        }
    }
    else
    {
        retVal = Cdd_Uart_DmaConfigWriteChannel(UartHwUnitObj, DmaElements);

        if (E_OK == retVal)
        {
            /* TXIM disabled during the DMA phase; restored once DMA ends or fails
             * to start. */
            Cdd_Uart_EnableWriteIntr(UartHwUnitObj, FALSE);
            HWREG(uartBaseAddr + UART_O_DMACTL) |= UART_DMACTL_TXDMAE;

            /* Set DmaActive before starting the channel: a short transfer can complete before the start call
             * returns, and the completion notification is ignored while DmaActive is FALSE. */
            UartHwUnitObj->Cdd_Uart_WriteTransaction.Cdd_Uart_DmaActive   = TRUE;
            UartHwUnitObj->Cdd_Uart_WriteTransaction.Cdd_Uart_DmaElements = DmaElements;

            retVal = Cdd_Dma_StartChannelTransfer(UartHwUnitObj->Cdd_Uart_HwUnitCfg->Cdd_Uart_DmaWriteChannelId);

            if (E_OK != retVal)
            {
                /* Teardown on failure: roll back the DMA phase state */
                UartHwUnitObj->Cdd_Uart_WriteTransaction.Cdd_Uart_DmaActive    = FALSE;
                UartHwUnitObj->Cdd_Uart_WriteTransaction.Cdd_Uart_DmaElements  = 0U;
                HWREG(uartBaseAddr + UART_O_DMACTL)                           &= ~(UART_DMACTL_TXDMAE);
            }
        }
    }

    return retVal;
}

FUNC(void, CDD_UART_CODE)
Cdd_Uart_DmaAbortChannelTransfer(P2VAR(Cdd_Uart_ObjectType, AUTOMATIC, CDD_UART_APPL_DATA) UartHwUnitObj,
                                 boolean IsRead)
{
    uint32 uartBaseAddr = UartHwUnitObj->Cdd_Uart_HwUnitCfg->Cdd_Uart_BaseAddr;

    if (TRUE == IsRead)
    {
        if (TRUE == UartHwUnitObj->Cdd_Uart_ReadTransaction.Cdd_Uart_DmaActive)
        {
            /* The channel may already have finished its last burst on its own: stop it only if it still runs */
            Cdd_Uart_DmaStopIfRunning(UartHwUnitObj->Cdd_Uart_HwUnitCfg->Cdd_Uart_DmaReadChannelId);

            /* Reset the channel after stopping it, clearing any leftover state from the
             * aborted transfer so the next transfer on this channel starts clean. */
            (void)Cdd_Dma_TriggerSoftReset(UartHwUnitObj->Cdd_Uart_HwUnitCfg->Cdd_Uart_DmaReadChannelId);

            HWREG(uartBaseAddr + UART_O_DMACTL) &= ~(UART_DMACTL_RXDMAE | UART_DMACTL_DMAERR);

            UartHwUnitObj->Cdd_Uart_ReadTransaction.Cdd_Uart_DmaActive   = FALSE;
            UartHwUnitObj->Cdd_Uart_ReadTransaction.Cdd_Uart_DmaElements = 0U;

            /* This read held the channel (DmaActive is TRUE exactly while it does): free it */
            Cdd_Uart_DmaChannelRelease(UartHwUnitObj, TRUE);
        }
    }
    else
    {
        if (TRUE == UartHwUnitObj->Cdd_Uart_WriteTransaction.Cdd_Uart_DmaActive)
        {
            /* The channel may already have finished its last burst on its own: stop it only if it still runs */
            Cdd_Uart_DmaStopIfRunning(UartHwUnitObj->Cdd_Uart_HwUnitCfg->Cdd_Uart_DmaWriteChannelId);

            /* Reset the channel after stopping it, clearing any leftover state from the
             * aborted transfer so the next transfer on this channel starts clean. */
            (void)Cdd_Dma_TriggerSoftReset(UartHwUnitObj->Cdd_Uart_HwUnitCfg->Cdd_Uart_DmaWriteChannelId);

            HWREG(uartBaseAddr + UART_O_DMACTL) &= ~(UART_DMACTL_TXDMAE);

            UartHwUnitObj->Cdd_Uart_WriteTransaction.Cdd_Uart_DmaActive   = FALSE;
            UartHwUnitObj->Cdd_Uart_WriteTransaction.Cdd_Uart_DmaElements = 0U;

            /* This write held the channel (DmaActive is TRUE exactly while it does): free it */
            Cdd_Uart_DmaChannelRelease(UartHwUnitObj, FALSE);
        }
    }
}

FUNC(void, CDD_UART_CODE)
Cdd_Uart_DmaReadCompleteHandler(P2VAR(Cdd_Uart_ObjectType, AUTOMATIC, CDD_UART_APPL_DATA) UartHwUnitObj)
{
    uint32                uartBaseAddr = UartHwUnitObj->Cdd_Uart_HwUnitCfg->Cdd_Uart_BaseAddr;
    Cdd_Dma_ChannelStatus dmaStatus;

    /* Disable the RX DMA request; this transfer is complete */
    HWREG(uartBaseAddr + UART_O_DMACTL) &= ~(UART_DMACTL_RXDMAE | UART_DMACTL_DMAERR);

    /* RTDMA channel overflow (a missed burst-request trigger) is non-fatal here: the UART
     * peripheral trigger condition stays asserted until the FIFO condition is met, so no
     * data is lost. Just clear the flag. */
    Cdd_Dma_GetChannelStatus(UartHwUnitObj->Cdd_Uart_HwUnitCfg->Cdd_Uart_DmaReadChannelId, &dmaStatus);
    if (CDD_DMA_OVERFLOW_DETECTED == dmaStatus.OverflowStatus)
    {
        (void)Cdd_Dma_ClearErrorFlag(UartHwUnitObj->Cdd_Uart_HwUnitCfg->Cdd_Uart_DmaReadChannelId);
    }

    /* UART hardware receive errors (BE/FE/OE/PE) are not checked here: the error interrupts stay enabled for the
     * whole DMA phase (CDD_UART_DMA_READ_AUX_IM_MASK) and DMAERR makes the UART stop the RTDMA requests on an error, so
     * Cdd_Uart_ProcessISR() services the error through Cdd_Uart_ErrorInterruptHandler(), which aborts the DMA and
     * notifies the user via the error callback. */

    /* Transfer done: add the DMA bytes to CurrReadCount, but only if they fit in the bytes still left to read.
     * CurrReadCount < ReadCount is checked first so that (ReadCount - CurrReadCount) cannot underflow. */
    if ((UartHwUnitObj->Cdd_Uart_ReadTransaction.Cdd_Uart_CurrReadCount <
         UartHwUnitObj->Cdd_Uart_ReadTransaction.Cdd_Uart_ReadCount) &&
        (UartHwUnitObj->Cdd_Uart_ReadTransaction.Cdd_Uart_DmaElements <=
         (UartHwUnitObj->Cdd_Uart_ReadTransaction.Cdd_Uart_ReadCount -
          UartHwUnitObj->Cdd_Uart_ReadTransaction.Cdd_Uart_CurrReadCount)))
    {
        UartHwUnitObj->Cdd_Uart_ReadTransaction.Cdd_Uart_CurrReadCount +=
            UartHwUnitObj->Cdd_Uart_ReadTransaction.Cdd_Uart_DmaElements;
    }
    UartHwUnitObj->Cdd_Uart_ReadTransaction.Cdd_Uart_DmaActive   = FALSE;
    UartHwUnitObj->Cdd_Uart_ReadTransaction.Cdd_Uart_DmaElements = 0U;

    /* The DMA phase of this read is over: free the Cdd_Dma channel now, before the interrupt-driven remainder is
     * drained and before the completion callback. */
    Cdd_Uart_DmaChannelRelease(UartHwUnitObj, TRUE);

    if (UartHwUnitObj->Cdd_Uart_ReadTransaction.Cdd_Uart_CurrReadCount ==
        UartHwUnitObj->Cdd_Uart_ReadTransaction.Cdd_Uart_ReadCount)
    {
        /* No remainder: transaction complete. */
        Cdd_Uart_ConfigReadTrans(&UartHwUnitObj->Cdd_Uart_ReadTransaction, NULL_PTR, 0U);

        if (NULL_PTR != UartHwUnitObj->Cdd_Uart_HwUnitCfg->Cdd_Uart_ReadCompleteCb)
        {
            UartHwUnitObj->Cdd_Uart_HwUnitCfg->Cdd_Uart_ReadCompleteCb();
        }
    }
    else
    {
        /* Remainder outstanding: restore RTIM/RXIM so the remainder is drained by
         * Cdd_Uart_ReadInterruptHandler via the normal interrupt-driven path.
         * DMA is only used with CDD_UART_MODE_INTERRUPT; the interrupt enable here is intentonal. */
        HWREG(uartBaseAddr + UART_O_IM) |= (UART_IM_RTIM | UART_IM_RXIM);
    }
}

FUNC(void, CDD_UART_CODE)
Cdd_Uart_DmaWriteCompleteHandler(P2VAR(Cdd_Uart_ObjectType, AUTOMATIC, CDD_UART_APPL_DATA) UartHwUnitObj)
{
    uint32 uartBaseAddr = UartHwUnitObj->Cdd_Uart_HwUnitCfg->Cdd_Uart_BaseAddr;

    /* Disable the TX DMA request; this transfer is complete */
    HWREG(uartBaseAddr + UART_O_DMACTL) &= ~(UART_DMACTL_TXDMAE);

    /* Transfer done: add the DMA bytes to CurrWriteCount, but only if they fit in the bytes still left to write.
     * CurrWriteCount < WriteCount is checked first so that (WriteCount - CurrWriteCount) cannot underflow. */
    if ((UartHwUnitObj->Cdd_Uart_WriteTransaction.Cdd_Uart_CurrWriteCount <
         UartHwUnitObj->Cdd_Uart_WriteTransaction.Cdd_Uart_WriteCount) &&
        (UartHwUnitObj->Cdd_Uart_WriteTransaction.Cdd_Uart_DmaElements <=
         (UartHwUnitObj->Cdd_Uart_WriteTransaction.Cdd_Uart_WriteCount -
          UartHwUnitObj->Cdd_Uart_WriteTransaction.Cdd_Uart_CurrWriteCount)))
    {
        UartHwUnitObj->Cdd_Uart_WriteTransaction.Cdd_Uart_CurrWriteCount +=
            UartHwUnitObj->Cdd_Uart_WriteTransaction.Cdd_Uart_DmaElements;
    }
    UartHwUnitObj->Cdd_Uart_WriteTransaction.Cdd_Uart_DmaActive   = FALSE;
    UartHwUnitObj->Cdd_Uart_WriteTransaction.Cdd_Uart_DmaElements = 0U;

    /* The DMA phase of this write is over: free the Cdd_Dma channel now, before the interrupt-driven remainder is
     * pushed and before the completion callback. */
    Cdd_Uart_DmaChannelRelease(UartHwUnitObj, FALSE);

    if (UartHwUnitObj->Cdd_Uart_WriteTransaction.Cdd_Uart_CurrWriteCount ==
        UartHwUnitObj->Cdd_Uart_WriteTransaction.Cdd_Uart_WriteCount)
    {
        /* No remainder: transaction complete */
        Cdd_Uart_ConfigWriteTrans(&UartHwUnitObj->Cdd_Uart_WriteTransaction, NULL_PTR, 0U);

        if (NULL_PTR != UartHwUnitObj->Cdd_Uart_HwUnitCfg->Cdd_Uart_WriteCompleteCb)
        {
            UartHwUnitObj->Cdd_Uart_HwUnitCfg->Cdd_Uart_WriteCompleteCb();
        }
    }
    else
    {
        /* Remainder outstanding: since TX is CPU/software initiated, simply push the
         * remainder via the existing interrupt-driven path and confirm drain under TXIM.
         * DMA is only used with CDD_UART_MODE_INTERRUPT; the interrupt enable here is intentional. */
        Cdd_Uart_PushWriteFifo(UartHwUnitObj);

        /* Only enable the Write interrupt if there is still data to write.
         * Cdd_Uart_PushWriteFifo disables the interrupt when the expected
         * count is reached. */
        if (NULL_PTR != UartHwUnitObj->Cdd_Uart_WriteTransaction.Cdd_Uart_WriteBuf)
        {
            Cdd_Uart_EnableWriteIntr(UartHwUnitObj, TRUE);
        }
    }
}

FUNC(void, CDD_UART_CODE) Cdd_Uart_DmaReadChannelCompleteNotify(VAR(uint8, AUTOMATIC) Channel_Index)
{
    Cdd_Uart_ObjectType *UartHwUnitObj = NULL_PTR;
    uint8                hwUnit        = 0U;

    if (NULL_PTR != Cdd_Uart_ObjPtr)
    {
        /* Locate the HW unit whose Read Cdd_Dma channel raised this notification. The channel can be shared by several
         * HW units, so the one with a Read DMA phase in flight is the one that owns the transfer. */
        for (hwUnit = 0U; hwUnit < CDD_UART_MAX_NUM_HWUNIT; hwUnit++)
        {
            if ((Channel_Index == Cdd_Uart_ObjPtr[hwUnit].Cdd_Uart_HwUnitCfg->Cdd_Uart_DmaReadChannelId) &&
                (TRUE == Cdd_Uart_ObjPtr[hwUnit].Cdd_Uart_ReadTransaction.Cdd_Uart_DmaActive))
            {
                UartHwUnitObj = &Cdd_Uart_ObjPtr[hwUnit];
                Cdd_Uart_DmaReadCompleteHandler(UartHwUnitObj);
                break;
            }
        }
    }
}

FUNC(void, CDD_UART_CODE) Cdd_Uart_DmaWriteChannelCompleteNotify(VAR(uint8, AUTOMATIC) Channel_Index)
{
    Cdd_Uart_ObjectType *UartHwUnitObj = NULL_PTR;
    uint8                hwUnit        = 0U;

    if (NULL_PTR != Cdd_Uart_ObjPtr)
    {
        /* Locate the HW unit whose Write Cdd_Dma channel raised this notification. The channel can be shared by several
         * HW units, so the one with a Write DMA phase in flight is the one that owns the transfer. */
        for (hwUnit = 0U; hwUnit < CDD_UART_MAX_NUM_HWUNIT; hwUnit++)
        {
            if ((Channel_Index == Cdd_Uart_ObjPtr[hwUnit].Cdd_Uart_HwUnitCfg->Cdd_Uart_DmaWriteChannelId) &&
                (TRUE == Cdd_Uart_ObjPtr[hwUnit].Cdd_Uart_WriteTransaction.Cdd_Uart_DmaActive))
            {
                UartHwUnitObj = &Cdd_Uart_ObjPtr[hwUnit];
                Cdd_Uart_DmaWriteCompleteHandler(UartHwUnitObj);
                break;
            }
        }
    }
}
#endif /* (STD_ON == CDD_UART_DMA_SUPPORTED) */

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

#if (STD_ON == CDD_UART_DMA_SUPPORTED)
static FUNC(uint8, CDD_UART_CODE)
    Cdd_Uart_DmaGetChannelId(P2CONST(Cdd_Uart_ObjectType, AUTOMATIC, CDD_UART_APPL_DATA) UartHwUnitObj, boolean IsRead)
{
    uint8 chId = UartHwUnitObj->Cdd_Uart_HwUnitCfg->Cdd_Uart_DmaWriteChannelId;

    if (TRUE == IsRead)
    {
        chId = UartHwUnitObj->Cdd_Uart_HwUnitCfg->Cdd_Uart_DmaReadChannelId;
    }

    return chId;
}

static FUNC(void, CDD_UART_CODE) Cdd_Uart_DmaStopIfRunning(uint8 ChannelId)
{
    Cdd_Dma_ChannelStatus dmaStatus;

    Cdd_Dma_GetChannelStatus(ChannelId, &dmaStatus);

    if (CDD_DMA_CHANNEL_RUNNING == dmaStatus.RunStatus)
    {
        (void)Cdd_Dma_StopChannelTransfer(ChannelId);
    }
}
#endif /* (STD_ON == CDD_UART_DMA_SUPPORTED) */

#define CDD_UART_STOP_SEC_CODE
#include "Cdd_Uart_MemMap.h"

/*********************************************************************************************************************
 *  End of File: Cdd_Uart_Priv.c
 *********************************************************************************************************************/

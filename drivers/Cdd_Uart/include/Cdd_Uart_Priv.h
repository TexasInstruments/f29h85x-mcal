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
 *  File:       Cdd_Uart_Priv.h
 *  Generator:  None
 *
 *  Description:  This file contains data structures and function declarations private to Cdd_Uart
 *
 *********************************************************************************************************************/
#ifndef CDD_UART_PRIV_H
#define CDD_UART_PRIV_H

#ifdef __cplusplus
extern "C" {
#endif

/*********************************************************************************************************************
 * Header Files
 *********************************************************************************************************************/

#include "hw_uart.h"
#include "hw_memmap.h"
#include "hw_types.h"

/*********************************************************************************************************************
 * Version Check (if required)
 *********************************************************************************************************************/

/*********************************************************************************************************************
 * Exported Preprocessor #define Constants
 *********************************************************************************************************************/

/*********************************************************************************************************************
 * Exported Preprocessor #define Macros
 *********************************************************************************************************************/
/*
 * Design: MCAL-38932
 */
/** \brief UART fifo depth */
#define CDD_UART_FIFO_DEPTH (16U)
/** \brief Value written to UART ECR register to clear all error status bits */
#define CDD_UART_ECR_CLEAR_ALL (0xFFU)
/*********************************************************************************************************************
 * Exported Type Declarations
 *********************************************************************************************************************/

/*********************************************************************************************************************
 * Exported Object Declarations
 *********************************************************************************************************************/

/*
 * Design: MCAL-38928
 */
/** \brief Typedef for the Write Transaction */
typedef struct Cdd_Uart_WriteTransactionTag
{
    /**< Write Buffer data pointer */
    const Cdd_Uart_DataBufferType *Cdd_Uart_WriteBuf;
    /**< Number of Words to write */
    uint32                         Cdd_Uart_WriteCount;
    /**< Words written till now */
    uint32                         Cdd_Uart_CurrWriteCount;
#if (STD_ON == CDD_UART_DMA_SUPPORTED)
    /**< Bytes in the DMA transfer currently in flight */
    uint32  Cdd_Uart_DmaElements;
    /**< TRUE from DMA start until the Cdd_Dma channel end-of-transfer notification */
    boolean Cdd_Uart_DmaActive;
#endif /* (STD_ON == CDD_UART_DMA_SUPPORTED) */
} Cdd_Uart_WriteTransactionType;

/*
 * Design: MCAL-38929
 */
/** \brief Typedef for the Read Transaction */
typedef struct Cdd_Uart_ReadTransactionTag
{
    /**< Read Buffer data pointer */
    Cdd_Uart_DataBufferType *Cdd_Uart_ReadBuf;
    /**< Number of Words to read */
    uint32                   Cdd_Uart_ReadCount;
    /**< Words read till now */
    uint32                   Cdd_Uart_CurrReadCount;
#if (STD_ON == CDD_UART_DMA_SUPPORTED)
    /**< Bytes in the DMA arm currently in flight */
    uint32  Cdd_Uart_DmaElements;
    /**< TRUE from DMA start until the Cdd_Dma channel end-of-transfer notification */
    boolean Cdd_Uart_DmaActive;
#endif /* (STD_ON == CDD_UART_DMA_SUPPORTED) */
} Cdd_Uart_ReadTransactionType;

/*
 * Design: MCAL-38930
 */
/**
 *  \brief UART driver object
 */
typedef struct Cdd_Uart_ObjectTag
{
    /**< UART HW unit configuration */
    const Cdd_Uart_CfgType       *Cdd_Uart_HwUnitCfg;
    /**< Write status object */
    Cdd_Uart_WriteTransactionType Cdd_Uart_WriteTransaction;
    /**< Read status object */
    Cdd_Uart_ReadTransactionType  Cdd_Uart_ReadTransaction;
    /**<Uart Error */
    /* RSR Register bit details
     * Bit 0 - FE: Frame Error
     * Bit 1 - PE: Parity Error
     * Bit 2 - BE: Break Error
     * Bit 3 - OE: OverRun Error
     */
    uint8                         Cdd_Uart_Error;
} Cdd_Uart_ObjectType;

/*********************************************************************************************************************
 *  Exported Function Prototypes
 *********************************************************************************************************************/

/** \brief Cdd_Uart_SetObj : Initializes the UART Hardware Unit.
 *
 * This service initialize the CDD_UART driver
 *
 * \pre None.
 * \post None
 * \return None
 * \retval None
 *
 *********************************************************************************************************************/
FUNC(void, CDD_UART_CODE)
Cdd_Uart_SetObj(P2VAR(Cdd_Uart_ObjectType, AUTOMATIC, CDD_UART_APPL_DATA) UartHwUnitObj);

/** \brief Cdd_Uart_HwUnitInit : Initializes the UART Hardware Unit.
 *
 * This service initialize the CDD_UART driver
 *
 * \pre None.
 * \post None
 * \return None
 * \retval None
 *
 *********************************************************************************************************************/
FUNC(void, CDD_UART_CODE)
Cdd_Uart_HwUnitInit(P2VAR(Cdd_Uart_ObjectType, AUTOMATIC, CDD_UART_APPL_DATA) UartHwUnitObj);

/** \brief Cdd_Uart_HwUnitDeinit : DeInitializes the UART Hardware Unit.
 *
 * This service initialize the CDD_UART driver
 *
 * \pre None.
 * \post None
 * \return None
 * \retval None
 *
 *********************************************************************************************************************/
FUNC(void, CDD_UART_CODE)
Cdd_Uart_HwUnitDeinit(P2VAR(Cdd_Uart_ObjectType, AUTOMATIC, CDD_UART_APPL_DATA) UartHwUnitObj);

/** \brief Cdd_Uart_IsWriteBusy : checks the status of the UART Hardware TX Unit.
 *
 * This service checks status of the CDD_UART driver
 *
 * \pre None.
 * \post None
 * \return None
 * \retval None
 *
 *********************************************************************************************************************/
FUNC(Std_ReturnType, CDD_UART_CODE)
Cdd_Uart_IsWriteBusy(P2VAR(Cdd_Uart_ObjectType, AUTOMATIC, CDD_UART_APPL_DATA) UartHwUnitObj);

/** \brief Cdd_Uart_IsReadBusy : checks the status of the UART Hardware RX Unit.
 *
 * This service checks status of the CDD_UART driver
 *
 * \pre None.
 * \post None
 * \return None
 * \retval None
 *
 *********************************************************************************************************************/
FUNC(Std_ReturnType, CDD_UART_CODE)
Cdd_Uart_IsReadBusy(P2VAR(Cdd_Uart_ObjectType, AUTOMATIC, CDD_UART_APPL_DATA) UartHwUnitObj);

/** \brief Cdd_Uart_PrivFlushReadFifo : Flush the read fifo.
 *
 * This service checks status of the CDD_UART driver
 *
 * \pre None.
 * \post None
 * \return None
 * \retval None
 *
 *********************************************************************************************************************/
FUNC(void, CDD_UART_CODE)
Cdd_Uart_PrivFlushReadFifo(P2VAR(Cdd_Uart_ObjectType, AUTOMATIC, CDD_UART_APPL_DATA) UartHwUnitObj);

/** \brief Cdd_Uart_ConfigWriteTrans : Reset the Write transaction structure.
 *
 * This service initialize the CDD_UART driver
 *
 * \pre None.
 * \post None
 * \return None
 * \retval None
 *
 *********************************************************************************************************************/
FUNC(void, CDD_UART_CODE)
Cdd_Uart_ConfigWriteTrans(P2VAR(Cdd_Uart_WriteTransactionType, AUTOMATIC, CDD_UART_APPL_DATA) UartWriteTrans,
                          P2CONST(Cdd_Uart_DataBufferType, AUTOMATIC, CDD_UART_APPL_DATA) SrcBufferPtr, uint32 Count);

/** \brief Cdd_Uart_ConfigReadTrans : Reset the Read transaction structure.
 *
 * This service initialize the CDD_UART driver
 *
 * \pre None.
 * \post None
 * \return None
 * \retval None
 *
 *********************************************************************************************************************/
FUNC(void, CDD_UART_CODE)
Cdd_Uart_ConfigReadTrans(P2VAR(Cdd_Uart_ReadTransactionType, AUTOMATIC, CDD_UART_APPL_DATA) UartReadTrans,
                         P2VAR(Cdd_Uart_DataBufferType, AUTOMATIC, CDD_UART_APPL_DATA) DestBufferPtr, uint32 Count);

/** \brief Cdd_Uart_PushWriteFifo : Pushes the data into FIFO until it is full or data count
 *exhausts.
 *
 * This service initialize the CDD_UART driver
 *
 * \pre Cdd_Uart_Init should be called first before calling this service.
 * \post None
 * \return None
 * \retval None
 *
 *********************************************************************************************************************/
FUNC(void, CDD_UART_CODE)
Cdd_Uart_PushWriteFifo(P2VAR(Cdd_Uart_ObjectType, AUTOMATIC, CDD_UART_APPL_DATA) UartHwUnitObj);

/** \brief Cdd_Uart_PullReadFifo : Pushes the data into FIFO until it is full or data count
 *exhausts.
 *
 * This service initialize the CDD_UART driver
 *
 * \pre Cdd_Uart_Init should be called first before calling this service.
 * \post None
 * \return None
 * \retval None
 *
 *********************************************************************************************************************/
FUNC(void, CDD_UART_CODE)
Cdd_Uart_PullReadFifo(P2VAR(Cdd_Uart_ObjectType, AUTOMATIC, CDD_UART_APPL_DATA) UartHwUnitObj);

/** \brief Cdd_Uart_CheckParam : Check the UART write parameters.
 *
 * This service initialize the CDD_UART driver
 *
 * \pre Cdd_Uart_Init should be called first before calling this service.
 * \post None
 * \return None
 * \retval None
 *
 *********************************************************************************************************************/
FUNC(Std_ReturnType, CDD_UART_CODE)
Cdd_Uart_CheckParam(P2VAR(Cdd_Uart_ObjectType, AUTOMATIC, CDD_UART_APPL_DATA) UartHwUnitObj,
                    P2CONST(Cdd_Uart_DataBufferType, AUTOMATIC, CDD_UART_APPL_DATA) BufferPtr, uint32 Count);

/** \brief Cdd_Uart_EnableWriteIntr : Enable or Disable UART Write interrupt.
 *
 * This service initialize the CDD_UART driver
 *
 * \pre Cdd_Uart_Init should be called first before calling this service.
 * \post None
 * \return None
 * \retval None
 *
 *********************************************************************************************************************/
FUNC(void, CDD_UART_CODE)
Cdd_Uart_EnableWriteIntr(P2VAR(Cdd_Uart_ObjectType, AUTOMATIC, CDD_UART_APPL_DATA) UartHwUnitObj, boolean Enable);

/** \brief Cdd_Uart_EnableReadIntr : Enable or Disable UART Read interrupt.
 *
 * This service initialize the CDD_UART driver
 *
 * \pre Cdd_Uart_Init should be called first before calling this service.
 * \post None
 * \return None
 * \retval None
 *
 *********************************************************************************************************************/
FUNC(void, CDD_UART_CODE)
Cdd_Uart_EnableReadIntr(P2VAR(Cdd_Uart_ObjectType, AUTOMATIC, CDD_UART_APPL_DATA) UartHwUnitObj, boolean Enable);

/** \brief Cdd_Uart_CheckReadErrors : Check for read errors.
 *
 * This service initialize the CDD_UART driver
 *
 * \pre Cdd_Uart_Init should be called first before calling this service.
 * \post None
 * \return None
 * \retval None
 *
 *********************************************************************************************************************/
FUNC(Std_ReturnType, CDD_UART_CODE)
Cdd_Uart_CheckReadErrors(P2VAR(Cdd_Uart_ObjectType, AUTOMATIC, CDD_UART_APPL_DATA) UartHwUnitObj);

/** \brief Cdd_Uart_WriteInterruptHandler : UART Write interrupt handler.
 *
 * This service initialize the CDD_UART driver
 *
 * \pre Cdd_Uart_Init should be called first before calling this service.
 * \post None
 * \return None
 * \retval None
 *
 *********************************************************************************************************************/
FUNC(void, CDD_UART_CODE)
Cdd_Uart_WriteInterruptHandler(P2VAR(Cdd_Uart_ObjectType, AUTOMATIC, CDD_UART_APPL_DATA) UartHwUnitObj);

/** \brief Cdd_Uart_ReadInterruptHandler : UART Read interrupt handler.
 *
 * This service initialize the CDD_UART driver
 *
 * \pre Cdd_Uart_Init should be called first before calling this service.
 * \post None
 * \return None
 * \retval None
 *
 *********************************************************************************************************************/
FUNC(void, CDD_UART_CODE)
Cdd_Uart_ReadInterruptHandler(P2VAR(Cdd_Uart_ObjectType, AUTOMATIC, CDD_UART_APPL_DATA) UartHwUnitObj);

/** \brief Cdd_Uart_ErrorInterruptHandler : UART Error interrupt handler.
 *
 * This service initialize the CDD_UART driver
 *
 * \pre Cdd_Uart_Init should be called first before calling this service.
 * \post None
 * \return None
 * \retval None
 *
 *********************************************************************************************************************/
FUNC(void, CDD_UART_CODE)
Cdd_Uart_ErrorInterruptHandler(P2VAR(Cdd_Uart_ObjectType, AUTOMATIC, CDD_UART_APPL_DATA) UartHwUnitObj);

/** \brief Cdd_Uart_ProcessISR : UART Interrupt handler.
 *
 * This service initialize the CDD_UART driver
 *
 * \pre Cdd_Uart_Init should be called first before calling this service.
 * \post None
 * \return None
 * \retval None
 *
 *********************************************************************************************************************/
FUNC(void, CDD_UART_CODE) Cdd_Uart_ProcessISR(Cdd_Uart_Instance UartInstId);

#if (STD_ON == CDD_UART_DMA_SUPPORTED)
/** \brief Calculates the DMA-eligible bulk portion of Count; the remainder is handled by the interrupt-driven path.
 *
 * \param[in] ThresholdBytes DMA burst-size threshold in bytes.
 * \param[in] Count Total number of data elements (bytes) requested for the transfer
 * \pre None
 * \post None
 * \return uint32
 * \retval Largest multiple of ThresholdBytes that is <= Count
 *         (0 if Count < ThresholdBytes). The remainder is simply Count - DmaElements.
 *
 *********************************************************************************************************************/
FUNC(uint32, CDD_UART_CODE) Cdd_Uart_DmaCalcEligibleBytes(uint8 ThresholdBytes, uint32 Count);

/** \brief Checks that the DMA transfer size is within the supported maximum. The DMA transfer size is
 * DmaEligibleBytes / ThresholdBytes (number of bursts) and must not exceed CDD_DMA_MAX_TRANSFER_SIZE.
 *
 * \param[in] ThresholdBytes DMA burst-size threshold in bytes.
 * \param[in] DmaEligibleBytes DMA-eligible byte count (multiple of ThresholdBytes, as returned by
 *            Cdd_Uart_DmaCalcEligibleBytes()).
 * \pre None
 * \post None
 * \return Std_ReturnType
 * \retval E_OK: the DMA transfer size is within CDD_DMA_MAX_TRANSFER_SIZE
 * \retval E_NOT_OK: the DMA transfer size exceeds CDD_DMA_MAX_TRANSFER_SIZE
 *
 *********************************************************************************************************************/
FUNC(Std_ReturnType, CDD_UART_CODE) Cdd_Uart_DmaCheckTransferSize(uint8 ThresholdBytes, uint32 DmaEligibleBytes);

/** \brief Configures the RTDMA Tx channel properties and transfer properties for a UART DMA bulk write transfer.
 *
 * \param[in] UartHwUnitObj Pointer to UART HW unit object.
 * \param[in] DmaElements Number of bytes to be transferred by RTDMA.
 * \pre None
 * \post None
 * \return Std_ReturnType
 * \retval E_OK: All underlying Cdd_Dma_* configuration calls succeeded
 * \retval E_NOT_OK: At least one underlying Cdd_Dma_* configuration call failed
 *
 *********************************************************************************************************************/
FUNC(Std_ReturnType, CDD_UART_CODE)
Cdd_Uart_DmaConfigWriteChannel(P2VAR(Cdd_Uart_ObjectType, AUTOMATIC, CDD_UART_APPL_DATA) UartHwUnitObj,
                               uint32 DmaElements);

/** \brief Configures the RTDMA Rx channel properties and transfer properties for a UART DMA bulk read transfer.
 *
 * \param[in] UartHwUnitObj Pointer to UART HW unit object.
 * \param[in] DmaElements Number of bytes to be transferred by RTDMA.
 * \pre None
 * \post None
 * \return Std_ReturnType
 * \retval E_OK: All underlying Cdd_Dma_* configuration calls succeeded
 * \retval E_NOT_OK: At least one underlying Cdd_Dma_* configuration call failed
 *
 *********************************************************************************************************************/
FUNC(Std_ReturnType, CDD_UART_CODE)
Cdd_Uart_DmaConfigReadChannel(P2VAR(Cdd_Uart_ObjectType, AUTOMATIC, CDD_UART_APPL_DATA) UartHwUnitObj,
                              uint32 DmaElements);

/** \brief Clears the busy flags of all Cdd_Dma channels.
 *
 * \pre None
 * \post All Cdd_Dma channels are marked free
 * \return None
 * \retval None
 *
 *********************************************************************************************************************/
FUNC(void, CDD_UART_CODE) Cdd_Uart_DmaChannelInit(void);

/** \brief Marks the Cdd_Dma channel of the given direction as busy, if it is free. Must be called before the channel
 * is configured or started; the channel stays busy until Cdd_Uart_DmaChannelRelease().
 *
 * \param[in] UartHwUnitObj Pointer to UART HW unit object.
 * \param[in] IsRead TRUE for RX direction, FALSE for TX direction.
 * \pre Caller is inside the driver exclusive area
 * \post The channel is busy when E_OK is returned.
 * \return Std_ReturnType
 * \retval E_OK: the channel was free and is now busy
 * \retval E_NOT_OK: the channel is already busy
 *
 *********************************************************************************************************************/
FUNC(Std_ReturnType, CDD_UART_CODE)
Cdd_Uart_DmaChannelAcquire(P2CONST(Cdd_Uart_ObjectType, AUTOMATIC, CDD_UART_APPL_DATA) UartHwUnitObj, boolean IsRead);

/** \brief Marks the Cdd_Dma channel used by the given direction of a HW unit as free.
 *
 * \param[in] UartHwUnitObj Pointer to UART HW unit object.
 * \param[in] IsRead TRUE for RX direction, FALSE for TX direction.
 * \pre The caller acquired the channel with Cdd_Uart_DmaChannelAcquire()
 * \post The channel is free
 * \return None
 * \retval None
 *
 *********************************************************************************************************************/
FUNC(void, CDD_UART_CODE)
Cdd_Uart_DmaChannelRelease(P2CONST(Cdd_Uart_ObjectType, AUTOMATIC, CDD_UART_APPL_DATA) UartHwUnitObj, boolean IsRead);

/** \brief Configures the RTDMA channel for the given direction, enables the UART-side DMA request/interrupt
 * enables (UARTDMACTL/UARTIM), then starts the RTDMA channel transfer. On failure the already-configured/started
 * state is torn down; the channel is NOT freed here, the caller does it.
 *
 * \param[in] UartHwUnitObj Pointer to UART HW unit object.
 * \param[in] IsRead TRUE for RX direction, FALSE for TX direction.
 * \param[in] DmaElements Number of bytes to be transferred by RTDMA.
 * \pre None
 * \post Cdd_Uart_DmaActive and Cdd_Uart_DmaElements set in the corresponding transaction object.
 * \return Std_ReturnType
 * \retval E_OK: DMA transfer successfully started
 * \retval E_NOT_OK: DMA transfer could not be started
 *
 *********************************************************************************************************************/
FUNC(Std_ReturnType, CDD_UART_CODE)
Cdd_Uart_DmaStartChannelTransfer(P2VAR(Cdd_Uart_ObjectType, AUTOMATIC, CDD_UART_APPL_DATA) UartHwUnitObj,
                                 boolean IsRead, uint32 DmaElements);

/** \brief Stops and soft resets the Cdd_Dma channel for the given direction and clears
 *Cdd_Uart_DmaActive/Cdd_Uart_DmaElements, if a DMA bulk phase is currently active. No-op otherwise. Prevents the RTDMA
 *channel from running against a transaction that has already been reused. It also marks the channel free, so a cancel
 *or a UART error never leaves the channel busy.
 *
 * \param[in] UartHwUnitObj Pointer to UART HW unit object.
 * \param[in] IsRead TRUE to abort the RX DMA channel, FALSE to abort the TX DMA channel.
 * \pre None
 * \post If Cdd_Uart_DmaActive was TRUE for the given direction: the Cdd_Dma channel is
 *       stopped and soft reset, the UART-side DMA enables are cleared,
 *       Cdd_Uart_DmaActive/Cdd_Uart_DmaElements are cleared in the transaction object and the channel is free.
 * \return None
 * \retval None
 *
 *********************************************************************************************************************/
FUNC(void, CDD_UART_CODE)
Cdd_Uart_DmaAbortChannelTransfer(P2VAR(Cdd_Uart_ObjectType, AUTOMATIC, CDD_UART_APPL_DATA) UartHwUnitObj,
                                 boolean IsRead);

/** \brief Cdd_Uart_DmaReadCompleteHandler : Invoked from Cdd_Uart_DmaReadChannelCompleteNotify() once the RTDMA
 * channel has moved all bursts of the transfer. Disables RXDMAE, clears the RTDMA channel overflow flag (non-fatal),
 * advances CurrReadCount by the DMA element count, clears Cdd_Uart_DmaActive, then falls through to the existing
 * read-interrupt-driven path for any remainder. UART receive errors (BE/FE/OE/PE) are not checked here: they are
 * serviced by Cdd_Uart_ProcessISR() through Cdd_Uart_ErrorInterruptHandler().
 *
 * \param[in] UartHwUnitObj Pointer to UART HW unit object.
 * \pre None
 * \post None
 * \return None
 * \retval None
 *
 *********************************************************************************************************************/
FUNC(void, CDD_UART_CODE)
Cdd_Uart_DmaReadCompleteHandler(P2VAR(Cdd_Uart_ObjectType, AUTOMATIC, CDD_UART_APPL_DATA) UartHwUnitObj);

/** \brief Cdd_Uart_DmaWriteCompleteHandler : Invoked from Cdd_Uart_DmaWriteChannelCompleteNotify() once the RTDMA
 * channel has moved all bursts of the transfer. Disables TXDMAE, advances CurrWriteCount by the DMA element count,
 * clears Cdd_Uart_DmaActive, then pushes any remainder via the existing Cdd_Uart_PushWriteFifo
 * path under TXIM, or completes the transaction and invokes Cdd_Uart_WriteCompleteCb.
 *
 * \param[in] UartHwUnitObj Pointer to UART HW unit object.
 * \pre None
 * \post None
 * \return None
 * \retval None
 *
 *********************************************************************************************************************/
FUNC(void, CDD_UART_CODE)
Cdd_Uart_DmaWriteCompleteHandler(P2VAR(Cdd_Uart_ObjectType, AUTOMATIC, CDD_UART_APPL_DATA) UartHwUnitObj);

#endif /* (STD_ON == CDD_UART_DMA_SUPPORTED) */

/*********************************************************************************************************************
 *  Exported Inline Function Definitions and Function-Like Macros
 *********************************************************************************************************************/

/*********************************************************************************************************************
 *
 *  Mark the end of the C bindings section for C++ compilers.
 *
 *********************************************************************************************************************/

#ifdef __cplusplus
}
#endif
#endif /* CDD_UART_PRIV_H */

/*********************************************************************************************************************
 *  End of File: Cdd_Uart_Priv.h
 *********************************************************************************************************************/

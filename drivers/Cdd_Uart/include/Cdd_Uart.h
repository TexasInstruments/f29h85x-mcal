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
 *  File:       Cdd_Uart
 *  Generator:  None
 *
 *  Description:  This file contains CDD UART driver public API function declarations .
 *********************************************************************************************************************/
#ifndef CDD_UART_H
#define CDD_UART_H

/**
 * \defgroup CDD_UART Cdd Uart
 * @{
 */

#ifdef __cplusplus
extern "C" {
#endif

/*********************************************************************************************************************
 * Header Files
 *********************************************************************************************************************/
#include "Std_Types.h"
#include "Cdd_Uart_Cfg.h"

/*********************************************************************************************************************
 * Version Check (if required)
 *********************************************************************************************************************/

/*********************************************************************************************************************
 * Exported Preprocessor #define Constants
 *********************************************************************************************************************/
/* Defines for CDD_UART Driver version used for compatibility checks.*/
/** \brief Driver Implementation Major Version */
#define CDD_UART_SW_MAJOR_VERSION (3U)
/** \brief Driver Implementation Minor Version */
#define CDD_UART_SW_MINOR_VERSION (3U)
/** \brief Driver Implementation Patch Version */
#define CDD_UART_SW_PATCH_VERSION (0U)

/*  Defines for CDD_UART Driver AUTOSAR version used for compatibility checks. */
/** \brief AUTOSAR Major version specification implemented by CDD_UART Driver*/
#define CDD_UART_AR_RELEASE_MAJOR_VERSION (4U)
/** \brief AUTOSAR Minor version specification implemented by CDD_UART Driver*/
#define CDD_UART_AR_RELEASE_MINOR_VERSION (3U)
/** \brief AUTOSAR Patch version specification implemented by CDD_UART Driver*/
#define CDD_UART_AR_RELEASE_REVISION_VERSION (1U)

/* CDD UART Driver ID Info. */
/** \brief Texas Instruments Vendor ID */
#define CDD_UART_VENDOR_ID ((uint16)44U)
/** \brief CDD UART Driver Module ID */
#define CDD_UART_MODULE_ID ((uint16)255U)
/** \brief CDD UART Instance ID */
#define CDD_UART_INSTANCE_ID ((uint8)0U)

/* Error codes returned by Cdd Uart functions. */
/** \brief API service used without module initialization */
#define CDD_UART_E_UNINIT ((uint8)0x01U)
/** \brief API Cdd_Uart_Init service called while the UART driver has already been initialized */
#define CDD_UART_E_ALREADY_INITIALIZED ((uint8)0x02U)
/** \brief  API service called with invalid parameter value */
#define CDD_UART_E_PARAM_VALUE ((uint8)0x03U)
/** \brief  API service called with invalid data buffer pointer */
#define CDD_UART_E_PARAM_POINTER ((uint8)0x04U)
/** \brief  API service called with invalid hardware index */
#define CDD_UART_E_PARAM_HWINDEX ((uint8)0x05U)
/* \brief API service called when UART is busy*/
#define CDD_UART_E_BUSY ((uint8)0x06U)

/* No Error*/
#define CDD_UART_NO_ERROR ((uint8)0x00U)

/* The Service Id is one of the argument to Det_ReportError function and is used to identify the
 * source of the error. */
/** \brief Cdd_Uart_GetVersionInfo API Service ID */
#define CDD_UART_SID_GET_VERSION_INFO ((uint8)0x00U)
/** \brief Cdd_Uart_Init() API Service ID */
#define CDD_UART_SID_INIT ((uint8)0x01U)
/** \brief Cdd_Uart_DeInit() API Service ID */
#define CDD_UART_SID_DEINIT ((uint8)0x02U)
/** \brief Cdd_Uart_Write() API Service ID */
#define CDD_UART_SID_WRITE ((uint8)0x03U)
/** \brief Cdd_Uart_Read() API Service ID */
#define CDD_UART_SID_READ ((uint8)0x04U)
/** \brief Cdd_Uart_CancelWrite() API Service ID */
#define CDD_UART_SID_CANCEL_WRITE ((uint8)0x05U)
/** \brief Cdd_Uart_CancelRead() API Service ID */
#define CDD_UART_SID_CANCEL_READ ((uint8)0x06U)
/** \brief Cdd_Uart_GetWriteStatus() API Service ID */
#define CDD_UART_SID_GET_WRITE_STATUS ((uint8)0x07U)
/** \brief Cdd_Uart_GetReadStatus() API Service ID */
#define CDD_UART_SID_GET_READ_STATUS ((uint8)0x08U)
/** \brief Cdd_Uart_MainFunction_Write() API Service ID */
#define CDD_UART_SID_MAIN_FUN_WRITE ((uint8)0x09U)
/** \brief Cdd_Uart_Poll_Read() API Service ID */
#define CDD_UART_SID_POLL_READ ((uint8)0x0AU)
/** \brief Cdd_Uart_GetErrorStatus() API Service ID */
#define CDD_UART_SID_ERROR_STATUS ((uint8)0x0BU)
/** \brief Cdd_Uart_FlushReadFIFO() API Service ID */
#define CDD_UART_SID_FLUSH_READ_BUFFER ((uint8)0x0CU)

/*********************************************************************************************************************
 * Exported Preprocessor #define Macros
 *********************************************************************************************************************/

/*********************************************************************************************************************
 * Exported Type Declarations
 *********************************************************************************************************************/
/** \brief Cdd Uart Callback type */
typedef void (*Cdd_Uart_CallbackType)(void);

/** \brief Uart Configuration Instance ID */
typedef enum
{
    /** \brief UARTA Config Instance */
    CDD_UART_INSTANCE_UARTA = 0U,
    /** \brief UARTB Config Instance */
    CDD_UART_INSTANCE_UARTB = 1U,
    /** \brief UARTC Config Instance */
    CDD_UART_INSTANCE_UARTC = 2U,
    /** \brief UARTD Config Instance */
    CDD_UART_INSTANCE_UARTD = 3U,
    /** \brief UARTE Config Instance */
    CDD_UART_INSTANCE_UARTE = 4U,
    /** \brief UARTF Config Instance */
    CDD_UART_INSTANCE_UARTF = 5U
} Cdd_Uart_Instance;

/** \brief UART Word Length */
typedef enum
{
    /** \brief UART Word Length 5 bits */
    CDD_UART_WORD_LENGTH_5 = 0U,
    /** \brief UART Word Length 6 bits */
    CDD_UART_WORD_LENGTH_6 = 1U,
    /** \brief UART Word Length 7 bits */
    CDD_UART_WORD_LENGTH_7 = 2U,
    /** \brief UART Word Length 8 bits */
    CDD_UART_WORD_LENGTH_8 = 3U
} Cdd_Uart_WordLength;

/** \brief UART Stop Bits */
typedef enum
{
    /** \brief UART Stop Bits 1 bit */
    CDD_UART_STOP_BITS_1 = 0U,
    /** \brief UART Stop Bits 2 bits */
    CDD_UART_STOP_BITS_2 = 1U
} Cdd_Uart_StopBits;

/** \brief UART Mode */
typedef enum
{
    /** \brief UART Mode Polling */
    CDD_UART_MODE_POLLING = 0U,
    /** \brief UART Mode Interrupt */
    CDD_UART_MODE_INTERRUPT = 1U
} Cdd_Uart_Mode;

/** \brief UART FIFO Level */
typedef enum
{
    /** \brief UART FIFO Level 1/8 */
    CDD_UART_FIFO_LEVEL_1_8 = 0U,
    /** \brief UART FIFO Level 1/4 */
    CDD_UART_FIFO_LEVEL_1_4 = 1U,
    /** \brief UART FIFO Level 1/2 */
    CDD_UART_FIFO_LEVEL_1_2 = 2U,
    /** \brief UART FIFO Level 3/4 */
    CDD_UART_FIFO_LEVEL_3_4 = 3U,
    /** \brief UART FIFO Level 7/8 */
    CDD_UART_FIFO_LEVEL_7_8 = 4U
} Cdd_Uart_FifoLevel;

/** \brief UART Parity Type */
/**
 * \brief UART Parity Type
 *
 * Each enum value encodes the EPS (bit 2) and SPS (bit 7) field values of the
 * UARTLCRH register directly. This allows the parity configuration to be applied
 * with a single masked write:
 *   LCRH = (LCRH & ~(SPS|EPS)) | UART_LCRH_PEN | (uint32)ParityType
 *
 * Bit layout (UARTLCRH):
 *   bit 7 = SPS (Stick Parity Select)
 *   bit 2 = EPS (Even Parity Select)
 *   bit 1 = PEN (Parity Enable) — always set when parity is enabled, not encoded here
 */
typedef enum
{
    /** \brief Odd parity  (EPS=0, SPS=0) */
    CDD_UART_PARITY_ODD = 0x00U,
    /** \brief Even parity (EPS=1, SPS=0) */
    CDD_UART_PARITY_EVEN = 0x04U,
    /** \brief Stick parity zero (EPS=1, SPS=1): parity bit always transmitted/checked as 0 */
    CDD_UART_PARITY_STICK_ZERO = 0x84U,
    /** \brief Stick parity one  (EPS=0, SPS=1): parity bit always transmitted/checked as 1 */
    CDD_UART_PARITY_STICK_ONE = 0x80U
} Cdd_Uart_ParityType;

/*********************************************************************************************************************
 * Exported Object Declarations
 *********************************************************************************************************************/
/** \brief Typedef for the data buffer elements*/
typedef uint8 Cdd_Uart_DataBufferType;

/*
 * Design: MCAL-38931
 */
/**
 *  CDD UART Config type
 *
 * \brief UART configuration data structure for a channel
 */
typedef struct Cdd_Uart_CfgTag
{
    /**< Uart clock frequency */
    uint32                Cdd_Uart_ClockFreq;
    /**< Uart baud rate */
    uint32                Cdd_Uart_BaudRateCfg;
    /**< Uart word length */
    Cdd_Uart_WordLength   Cdd_Uart_WordLengthCfg;
    /**< Uart stop bits */
    Cdd_Uart_StopBits     Cdd_Uart_StopBitsCfg;
    /**< Uart Write fifo level */
    Cdd_Uart_FifoLevel    Cdd_Uart_WriteFifoLvl;
    /**< Uart Read fifo level */
    Cdd_Uart_FifoLevel    Cdd_Uart_ReadFifoLvl;
    /**< Uart Instance */
    Cdd_Uart_Instance     Cdd_Uart_InstanceId;
    /**< Uart Base Address */
    uint32                Cdd_Uart_BaseAddr;
    /**< Uart hw unit id */
    uint8                 Cdd_Uart_HWUnitId;
    /**< Uart I/o mode polling/interrupt */
    Cdd_Uart_Mode         Cdd_Uart_IoMode;
    /**< Uart Write Enable */
    boolean               Cdd_Uart_WriteEnable;
    /**< Uart Read Enable */
    boolean               Cdd_Uart_ReadEnable;
    /**< Uart fifo enable */
    boolean               Cdd_Uart_FifoEnable;
    /**< Uart parity enable */
    boolean               Cdd_Uart_ParityEnable;
    /**< Uart parity type: ODD, EVEN, STICK_ZERO (SPS=1,EPS=1), or STICK_ONE (SPS=1,EPS=0) */
    Cdd_Uart_ParityType   Cdd_Uart_ParityMode;
    /**< Uart Loopback enable */
    boolean               Cdd_Uart_LoopbackEnable;
    /**< Uart Write Done Callback */
    Cdd_Uart_CallbackType Cdd_Uart_WriteCompleteCb;
    /**< Uart Read Done Callback */
    Cdd_Uart_CallbackType Cdd_Uart_ReadCompleteCb;
    /**< Uart Error Callback */
    Cdd_Uart_CallbackType Cdd_Uart_ErrorCb;
    /**< Uart Highspeed Mode enable */
    boolean               Cdd_Uart_HighSpeedEnable;
#if (STD_ON == CDD_UART_DMA_SUPPORTED)
    /**< Write direction uses Cdd Dma for transfers to the Write FIFO when TRUE, else interrupt-driven */
    boolean                       Cdd_Uart_WriteDmaEnable;
    /**< Read direction uses Cdd Dma for transfers from the Read FIFO when TRUE, else interrupt-driven */
    boolean                       Cdd_Uart_ReadDmaEnable;
    /**< Cdd_Dma Write channel symbolic ID; CDD_UART_DMA_CHANNEL_INVALID when unused */
    uint8                         Cdd_Uart_DmaWriteChannelId;
    /**< Cdd_Dma Read channel symbolic ID; CDD_UART_DMA_CHANNEL_INVALID when unused */
    uint8                         Cdd_Uart_DmaReadChannelId;
    /**< Cdd_Dma peripheral event trigger source for the Write DMA channel */
    Cdd_Dma_PeriEvtTriggerSrcType Cdd_Uart_DmaWritePeriEvtTriggerSrc;
    /**< Cdd_Dma peripheral event trigger source for the Read DMA channel */
    Cdd_Dma_PeriEvtTriggerSrcType Cdd_Uart_DmaReadPeriEvtTriggerSrc;
    /**< DMA Write burst-size threshold in bytes */
    uint8                         Cdd_Uart_DmaWriteThresholdBytes;
    /**< DMA Read burst-size threshold in bytes */
    uint8                         Cdd_Uart_DmaReadThresholdBytes;
#endif /* (STD_ON == CDD_UART_DMA_SUPPORTED) */
} Cdd_Uart_CfgType;

/**
 *   CDD UART Configurations type
 *
 *  \brief UART configuration structure for all channels in use
 */
typedef struct Cdd_Uart_ConfigTag
{
    /* Channel Configurations */
    Cdd_Uart_CfgType Cdd_Uart_HwUnitCfg[CDD_UART_MAX_NUM_HWUNIT];
} Cdd_Uart_ConfigType;

/** \brief Typedef for the Write Status */
typedef struct Cdd_Uart_WriteStatusTag
{
    /**< Words remaining to transfer */
    uint32         Cdd_Uart_RemainingWordsToWrite;
    /**< Busy status */
    Std_ReturnType Cdd_Uart_BusyStatus;
} Cdd_Uart_WriteStatusType;

/** \brief Typedef for the Read Status */
typedef struct Cdd_Uart_ReadStatusTag
{
    /**< Words remaining to read */
    uint32         Cdd_Uart_RemainingWordsToRead;
    /**< Busy status */
    Std_ReturnType Cdd_Uart_BusyStatus;
} Cdd_Uart_ReadStatusType;

/*********************************************************************************************************************
 *  Exported Function Prototypes
 *********************************************************************************************************************/

/** \brief Service to provide the version information of Cdd Uart module
 * \param[inout] VersionInfoPtr is the pointer to CDD UART driver version information
 * \pre This API is available only if CDD_UART_GET_VERSION_INFO_API is STD_ON
 * \post None
 * \return None
 * \retval None
 *
 *********************************************************************************************************************/
#if (STD_ON == CDD_UART_CFG_GET_VERSION_INFO_API)
FUNC(void, CDD_UART_CODE)
Cdd_Uart_GetVersionInfo(P2VAR(Std_VersionInfoType, AUTOMATIC, CDD_UART_APPL_DATA) VersionInfoPtr);
#endif /* CDD_UART_CFG_GET_VERSION_INFO_API */

/** \brief Cdd_Uart_Init : Initializes the CDD_UART module.
 *
 * This service initialize the CDD_UART driver
 * \param[in] ConfigPtr Pointer to CDD_UART driver configuration set
 * \pre None
 * \post None
 * \return None
 * \retval None
 *
 *********************************************************************************************************************/
FUNC(void, CDD_UART_CODE)
Cdd_Uart_Init(P2CONST(Cdd_Uart_ConfigType, AUTOMATIC, CDD_UART_CONFIG_DATA) ConfigPtr);

/** \brief Cdd_Uart_Deinit : De-initializes the CDD_UART module.
 *
 * This service deinitialize the CDD_UART driver
 *
 * \pre Cdd_Uart_Init should be called first, before calling this service.
 * \post None
 * \return None
 * \retval None
 *
 *********************************************************************************************************************/
FUNC(void, CDD_UART_CODE) Cdd_Uart_Deinit(void);

/** \brief Service to transmit data
 *
 * \param[in] HwUnitId number to be used for writing data
 * \param[in] SrcBufferPtr - Pointer to source data buffer
 * \param[in] Count - number of data elements (bytes) to be transmitted from SrcBufferPtr.
 *            If DMA is enabled for the write direction of the HW unit, the maximum Count depends on the
 *            "Write FIFO Trigger Level" configured for the HW unit:
 *            - CDD_UART_FIFO_LEVEL_1_8: 917517
 *            - CDD_UART_FIFO_LEVEL_1_4: 786443
 *            - CDD_UART_FIFO_LEVEL_1_2: 524295
 *            - CDD_UART_FIFO_LEVEL_3_4: 262147
 *            - CDD_UART_FIFO_LEVEL_7_8: 131073
 *            Without DMA there is no such limit.
 * \pre None
 * \post None
 * \return Cdd_Uart_Write request is accepted or not
 * \retval E_OK: Write request has been accepted.
 * \retval E_NOT_OK: Write request has not been accepted.
 *****************************************************************************/
FUNC(Std_ReturnType, CDD_UART_CODE)
Cdd_Uart_Write(uint8 HwUnitId, const Cdd_Uart_DataBufferType* SrcBufferPtr, uint32 Count);

/** \brief Service to reception of data
 *
 * \param[in] HwUnitId number to be used for writing data
 * \param[in] DestBufferPtr - Pointer to dest data buffer
 * \param[in] Count - number of data elements (bytes) to be read into DestBufferPtr.
 *            If DMA is enabled for the read direction of the HW unit, the maximum Count depends on the
 *            "Read FIFO Trigger Level" configured for the HW unit:
 *            - CDD_UART_FIFO_LEVEL_1_8: 131073
 *            - CDD_UART_FIFO_LEVEL_1_4: 262147
 *            - CDD_UART_FIFO_LEVEL_1_2: 524295
 *            - CDD_UART_FIFO_LEVEL_3_4: 786443
 *            - CDD_UART_FIFO_LEVEL_7_8: 917517
 *            Without DMA there is no such limit.
 * \pre None
 * \post None
 * \return Cdd_Uart_Read request is accepted or not
 * \retval E_OK: Read request has been accepted.
 * \retval E_NOT_OK: Read request has not been accepted.
 *****************************************************************************/
FUNC(Std_ReturnType, CDD_UART_CODE)
Cdd_Uart_Read(uint8 HwUnitId, Cdd_Uart_DataBufferType* DestBufferPtr, uint32 Count);

/** \brief Service to cancel the ongoing transmission
 *
 * \param[in] HwUnitId number to be used for cancellation of Write
 * \pre None
 * \post None
 * \return Cdd_Uart_CancelWrite request is accepted or not
 * \retval E_OK: CancelWrite request has been accepted.
 * \retval E_NOT_OK: CancelWrite request has not been accepted.
 *****************************************************************************/
FUNC(Std_ReturnType, CDD_UART_CODE) Cdd_Uart_CancelWrite(uint8 HwUnitId);

/** \brief Service to cancel the ongoing transmission
 *
 * \param[in] HwUnitId number to be used for cancellation of Write
 * \pre None
 * \post None
 * \return Cdd_Uart_CancelRead request is accepted or not
 * \retval E_OK: CancelRead request has been accepted.
 * \retval E_NOT_OK: CancelRead request has not been accepted.
 *****************************************************************************/
FUNC(Std_ReturnType, CDD_UART_CODE) Cdd_Uart_CancelRead(uint8 HwUnitId);

/** \brief Service to get the status of the ongoing transmission
 *
 * \param[in] HwUnitId hw id to be used for status of Write
 * \param[in] WriteStatus pointer to Cdd_Uart_WriteStatusType
 * \pre None
 * \post None
 * \return Cdd_Uart_GetWriteStatus request is accepted or not
 * \retval E_OK: GetWriteStatus request has been accepted.
 * \retval E_NOT_OK: GetWriteStatus request has not been accepted.
 *****************************************************************************/
FUNC(Std_ReturnType, CDD_UART_CODE)
Cdd_Uart_GetWriteStatus(uint8 HwUnitId, Cdd_Uart_WriteStatusType* WriteStatus);

/** \brief Service to get the status of the ongoing transmission
 *
 * \param[in] HwUnitId hw id to be used for status of Read
 * \param[in] ReadStatus pointer to Cdd_Uart_ReadStatusType
 * \pre None
 * \post None
 * \return Cdd_Uart_GetReadStatus request is accepted or not
 * \retval E_OK: GetReadStatus request has been accepted.
 * \retval E_NOT_OK: GetReadStatus request has not been accepted.
 *****************************************************************************/
FUNC(Std_ReturnType, CDD_UART_CODE)
Cdd_Uart_GetReadStatus(uint8 HwUnitId, Cdd_Uart_ReadStatusType* ReadStatus);

/** \brief Service to auto perform the polling of configured UART Write channel
 *
 * \pre None
 * \post None
 * \return None
 * \retval None
 *
 *****************************************************************************/
FUNC(void, CDD_UART_CODE) Cdd_Uart_MainFunction_Write(void);

/** \brief Service to perform the polling of confgured UART Read channel by user
 *
 * \pre None
 * \post None
 * \return None
 * \retval None
 *
 *****************************************************************************/
FUNC(void, CDD_UART_CODE) Cdd_Uart_Poll_Read(void);

/** \brief Service to get the status of the Uart error.
 * User can use this service in the Error callback implementation to fetch the
 * exact Uart Error
 *
 * \param[in] HwUnitId hw id to be used for status of Error
 * \param[in] ErrorStatus pointer to Cdd_Uart_Error type
 * \pre None
 * \post None
 * \return Uart error : PE,OE,BE,FE
 * \retval E_OK: Error status request has been accepted
 * \retval E_NOT_OK: Error status request has not been accepted
 *****************************************************************************/
FUNC(Std_ReturnType, CDD_UART_CODE)
Cdd_Uart_GetErrorStatus(uint8 HwUnitId, uint8* ErrorStatus);

/** \brief Service to flush the read buffer.
 * User can use this service to flush the readbuffer incase of any unread data after any
 * Uart Error
 *
 * \param[in] HwUnitId hw id to be used to flush the read buffer
 * \pre None
 * \post None
 * \return None
 * \retval None
 *****************************************************************************/
FUNC(void, CDD_UART_CODE) Cdd_Uart_FlushReadFIFO(uint8 HwUnitId);

/*********************************************************************************************************************
 *  Exported Inline Function Definitions and Function-Like Macros
 *********************************************************************************************************************/

/* Mark the end of the C bindings section for C++ compilers. */
#ifdef __cplusplus
}
#endif
/**
 * @}
 */
#endif /* CDD_UART_H */
/*********************************************************************************************************************
 *  End of File: Cdd_Uart.h
 *********************************************************************************************************************/

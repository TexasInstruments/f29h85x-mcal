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
 *  File:       Spi_Example_AsyncTransfer_Dma.c
 *  Generator:  None
 *
 *  Description:  This file contains SPI example to transmit data asynchronously using DMA.
 *
 *                1. SPIA and SPIB instances are configured in controller mode with loopback
 *                   enabled, and DMA based data transfer enabled for both jobs.
 *                2. Dma module must be initialized, since the
 *                   SPI driver configures and starts the DMA channels assigned to each DMA
 *                   enabled HW unit as part of job scheduling.
 *                3. Spi_DmaRxChannelCompleteNotify() must be configured as the
 *                   CddDmaChIntNotification callback for the Dma channel assigned as the
 *                   SpiRxDmaChannelRef (RX channel) of each DMA enabled SPI HW unit. The SPI
 *                   driver relies on this notification to detect completion of the DMA based
 *                   receive transfer and advance the job/sequence state machine.
 *                4. DMA interrupts are configured in CAT-2 Interrupt.
 *                5. Init clock using MCU module
 *                6. Init UART pins using PORT module
 *                7. Call Spi_Init() to init SPI Driver
 *                8. Set AsyncMode to Interrupt using Spi_SetAsyncMode()
 *                9. Initialize Internal and External Buffers using Spi_WriteIB()
 *                       and Spi_SetupEB() respectively, sized and typed per each channel's
 *                       configured data width (16 bits) and buffer length.
 *               10. Call Spi_AsyncTransmit() with sequence ID and wait for transmission to
 *                   complete, with the underlying DMA channels performing the actual Tx/Rx data movement.
 *               11. validate Job and sequence results.
 *               12. Validate the receive data with respect to the transmit data.
 *
 * No External connections are Required to run this Example on DUT.
 *
 *
 *********************************************************************************************************************/

/*********************************************************************************************************************
 * Header Files
 *********************************************************************************************************************/

#include "Spi_Example_AsyncTransfer_Dma.h"

/*********************************************************************************************************************
 * Version Check (if required)
 *********************************************************************************************************************/

/*********************************************************************************************************************
 * Local Preprocessor #define Constants
 *********************************************************************************************************************/

/*********************************************************************************************************************
 * Local Preprocessor #define Macros
 *********************************************************************************************************************/
/* SpiChannel_0 (IB) - dataWidth = 16, maxBufLength = 30 words */
#define CHANNEL0_BUFFER_LENGTH 30U
#define CHANNEL0_BUFFER_BYTES  (CHANNEL0_BUFFER_LENGTH * 2U)
/* SpiChannel_1 (IB) - dataWidth = 16, maxBufLength = 2 words */
#define CHANNEL1_BUFFER_LENGTH 2U
#define CHANNEL1_BUFFER_BYTES  (CHANNEL1_BUFFER_LENGTH * 2U)
/* SpiChannel_2 (EB) - dataWidth = 16, maxBufLength = 10 words */
#define CHANNEL2_BUFFER_LENGTH 10U
#define CHANNEL2_BUFFER_BYTES  (CHANNEL2_BUFFER_LENGTH * 2U)
#define READ_WRITE_WAIT_TIME   1000000000U
/*********************************************************************************************************************
 * Local Type Declarations
 *********************************************************************************************************************/

/*********************************************************************************************************************
 * Exported Object Definitions
 *********************************************************************************************************************/

/*********************************************************************************************************************
 * Local Object Definitions
 *********************************************************************************************************************/
#if (STD_ON == SPI_VERSION_INFO_API)
/*  version info variable */
Std_VersionInfoType Spi_VersionInfo;
#endif

Spi_DataBufferType Spi_SrcBuf0[CHANNEL0_BUFFER_BYTES] = {
    0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F,
    0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1A, 0x1B, 0x1C, 0x1D, 0x1E,
    0x1F, 0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27, 0x28, 0x29, 0x2A, 0x2B, 0x2C, 0x2D,
    0x2E, 0x2F, 0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37, 0x38, 0x39, 0x3A, 0x3B, 0x3C};
Spi_DataBufferType Spi_SrcBuf1[CHANNEL1_BUFFER_BYTES] = {0x3D, 0x3E, 0x3F, 0x40};
Spi_DataBufferType Spi_SrcBuf2[CHANNEL2_BUFFER_BYTES] = {0x41, 0x42, 0x43, 0x44, 0x45, 0x46, 0x47, 0x48, 0x49, 0x4A,
                                                         0x4B, 0x4C, 0x4D, 0x4E, 0x4F, 0x50, 0x51, 0x52, 0x53, 0x54};
Spi_DataBufferType Spi_DestBuf0[CHANNEL0_BUFFER_BYTES];
Spi_DataBufferType Spi_DestBuf1[CHANNEL1_BUFFER_BYTES];
Spi_DataBufferType Spi_DestBuf2[CHANNEL2_BUFFER_BYTES];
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
int main(void)
{
    Std_ReturnType asyncTransmitStatus;
    Std_ReturnType returnValue  = E_OK;
    Os_TickType    elapsedCount = (Os_TickType)0U;
    uint32         i;

    /* initialize MCU and PORT in ECuM init */
    EcuM_Init();
    DeviceSupport_Init();

    AppUtils_Init(200000000U);  // Init App utils to enable prints
    AppUtils_Printf("Sample Application - STARTS !!!\n");

    Spi_Init(NULL_PTR);

#if (STD_ON == SPI_VERSION_INFO_API)
    Spi_GetVersionInfo(&Spi_VersionInfo);
    AppUtils_Printf("SPI MCAL Version Info\n");
    AppUtils_Printf("---------------------\n");
    AppUtils_Printf("Vendor ID           : %d\n", Spi_VersionInfo.vendorID);
    AppUtils_Printf("Module ID           : %d\n", Spi_VersionInfo.moduleID);
    AppUtils_Printf("SW Major Version    : %d\n", Spi_VersionInfo.sw_major_version);
    AppUtils_Printf("SW Minor Version    : %d\n", Spi_VersionInfo.sw_minor_version);
    AppUtils_Printf("SW Patch Version    : %d\n", Spi_VersionInfo.sw_patch_version);
#endif

    Spi_SetAsyncMode(SPI_INTERRUPT_MODE);

    /* Initialize source buffers */
    AppUtils_Printf("Writing to internal buffer channel0.\n");
    Spi_WriteIB((Spi_ChannelType)SpiConf_SpiChannel_SpiChannel_0, Spi_SrcBuf0);
    AppUtils_Printf("Writing to internal buffer channel1.\n");
    Spi_WriteIB((Spi_ChannelType)SpiConf_SpiChannel_SpiChannel_1, Spi_SrcBuf1);
    AppUtils_Printf("Writing to external buffer channel2.\n");
    Spi_SetupEB((Spi_ChannelType)SpiConf_SpiChannel_SpiChannel_2, Spi_SrcBuf2, Spi_DestBuf2, CHANNEL2_BUFFER_LENGTH);

    /* Transmit data */
    AppUtils_Printf("Transmitting data in asynchronous mode.\n");
    asyncTransmitStatus = Spi_AsyncTransmit(SpiConf_SpiSequence_SpiSequence_0);
    AppUtils_Printf("AsyncTransmit status is %d\n", asyncTransmitStatus);

#if (STD_ON == SPI_HW_STATUS_API)
    /* get HW unit status */
    AppUtils_Printf("Getting hardware unit status.\n");
    if (SPI_BUSY != Spi_GetHWUnitStatus(SpiConf_SpiExternalDevice_SpiExternalDevice_0_HwUnitId0))
    {
        AppUtils_Printf("Result of Hardware unit is not SPI_BUSY.\n");
    }
#endif
    do
    {
        McalLib_Delay(1U);
        elapsedCount += (Os_TickType)15U;
        if (READ_WRITE_WAIT_TIME <= elapsedCount)
        {
            AppUtils_Printf("Error! Sequence transmission Timeout\n");
            returnValue = E_NOT_OK;
            break;
        }
        else
        {
            /*  Do Nothing */
        }
    } while (Spi_GetSequenceResult(SpiConf_SpiSequence_SpiSequence_0) != SPI_SEQ_OK);
    /* status of the job  and sequence */
    AppUtils_Printf("Getting job status.\n");
    if ((SPI_JOB_FAILED == Spi_GetJobResult(SpiConf_SpiJob_SpiJob_1)))
    {
        AppUtils_Printf("Result of Job_1 is SPI_JOB_FAILED.\n");
        returnValue = E_NOT_OK;
    }

    /* status of the SEQUENCE */
    AppUtils_Printf("Getting sequence status.\n");
    if (SPI_SEQ_OK != Spi_GetSequenceResult(SpiConf_SpiSequence_SpiSequence_0))
    {
        AppUtils_Printf("Result of sequence_1 is not SPI_SEQ_OK.\n");
        returnValue = E_NOT_OK;
    }
    else
    {
        AppUtils_Printf("Result of sequence_1 is SPI_SEQ_OK.\n");
    }

    Spi_ReadIB((Spi_ChannelType)SpiConf_SpiChannel_SpiChannel_0, Spi_DestBuf0);
    for (i = 0; i < CHANNEL0_BUFFER_BYTES; i++)
    {
        if (Spi_DestBuf0[i] != Spi_SrcBuf0[i])
        {
            AppUtils_Printf("Channel-0 Received data didn't match with sent data\n");
            returnValue = E_NOT_OK;
            break;
        }
    }
    Spi_ReadIB((Spi_ChannelType)SpiConf_SpiChannel_SpiChannel_1, Spi_DestBuf1);
    for (i = 0; i < CHANNEL1_BUFFER_BYTES; i++)
    {
        if (Spi_DestBuf1[i] != Spi_SrcBuf1[i])
        {
            AppUtils_Printf("Channel-1 Received data didn't match with sent data\n");
            returnValue = E_NOT_OK;
            break;
        }
    }
    for (i = 0; i < CHANNEL2_BUFFER_BYTES; i++)
    {
        if (Spi_DestBuf2[i] != Spi_SrcBuf2[i])
        {
            AppUtils_Printf("Channel-2 Received data didn't match with sent data\n");
            returnValue = E_NOT_OK;
            break;
        }
    }

    /* deinitialize SPI driver */
    AppUtils_Printf("De-initializing SPI.\n");
    Spi_DeInit();

    if (returnValue == E_OK)
    {
        AppUtils_Printf("Spi_Example_AsyncTransfer_Dma : Sample Application success\n\r");
    }
    else
    {
        AppUtils_Printf("Spi_Example_AsyncTransfer_Dma : Sample Application Failed\n\r");
    }

    return (uint8)returnValue;
}

void sequence0_endNotification(void)
{
    AppUtils_Printf("Called Sequence end notification function\n");
}

void job0_endNotification(void)
{
    AppUtils_Printf("Called Job 0 end notification function\n");
}
/*********************************************************************************************************************
 *  End of File: Spi_Example_AsyncTransfer_Dma.c
 *********************************************************************************************************************/

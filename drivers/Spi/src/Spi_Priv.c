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
 *  File:       Spi_Priv.c
 *  Generator:  None
 *
 *  Description:  This file contains private function definitions for Spi
 *********************************************************************************************************************/

/*********************************************************************************************************************
 * Header Files
 *********************************************************************************************************************/
#include "Spi_Priv.h"
#include "Mcal_Lib_RegAccess.h"
#include "Mcal_Lib.h"
#if (SPI_E_HARDWARE_ERROR != SPI_DEM_NO_EVENT)
#include "Dem.h"
#endif
/*********************************************************************************************************************
 * Version Check (if required)
 *********************************************************************************************************************/

/*********************************************************************************************************************
 * Local Preprocessor #define Constants
 *********************************************************************************************************************/

/*********************************************************************************************************************
 * Local Preprocessor #define Macros
 *********************************************************************************************************************/
/** \brief SPI Limit to consider 8bit or 16bit buffer length */
#define SPI_8BIT_BUFFER_LIMIT ((uint8)9U)
/** \brief SPI Maximum word length supports */
#define SPI_MAX_WORD_LENGTH (16U)
#if (SPI_DMA_SUPPORTED == STD_ON)
/** \brief Disable DMA wrapping for SPI transfers */
#define SPI_DMA_WRAP_SIZE_MAX ((uint32)65535U)
/** \brief Owner value of a free DMA channel in Spi_DmaChOwner[] */
#define SPI_DMA_OWNER_NONE ((uint8)0xFFU)
#endif /* (SPI_DMA_SUPPORTED == STD_ON) */
/*********************************************************************************************************************
 * Local Type Declarations
 *********************************************************************************************************************/
typedef uint8               Spi_Cs_Dio_LevelType;
/*********************************************************************************************************************
 * Exported Object Definitions
 *********************************************************************************************************************/
typedef Spi_ChannelObjType *Spi_ChannelObjPtrType;
/*********************************************************************************************************************
 * Local Object Definitions
 *********************************************************************************************************************/
#define SPI_START_SEC_VAR_NO_INIT_UNSPECIFIED
#include "Spi_MemMap.h"
P2VAR(Spi_DriverObjType, SPI_VAR_NO_INIT, SPI_DATA) Spi_DriverObjPtr;
#if (SPI_DMA_SUPPORTED == STD_ON)
/** \brief Number of DMA sequences currently holding each Cdd_Dma channel, indexed by Cdd_Dma channel ID. A DMA channel
 * can be shared by several HW units, so the reservation is kept per DMA channel and not per HW unit. */
static VAR(uint8, SPI_VAR_NO_INIT) Spi_DmaChRefCnt[CDD_DMA_CHANNEL_COUNT];
/** \brief hwUnitId of the HW unit holding each Cdd_Dma channel, indexed by Cdd_Dma channel ID. SPI_DMA_OWNER_NONE
 * when the channel is free. Also used by the DMA completion notification to locate the HW unit. */
static VAR(uint8, SPI_VAR_NO_INIT) Spi_DmaChOwner[CDD_DMA_CHANNEL_COUNT];
#endif /* (SPI_DMA_SUPPORTED == STD_ON) */
#define SPI_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
#include "Spi_MemMap.h"
/*********************************************************************************************************************
 *  Local Function Prototypes
 *********************************************************************************************************************/
/** \brief function to Check And Set Driver State
 *
 *  function to Check And Set Driver State
 *
 * \param[in] Spi_DrvObj : pointer to Driver object
 * \pre None
 * \post None
 * \return None
 * \retval None
 *
 ********************************************************************************************************************/
static FUNC(void, SPI_CODE) Spi_CheckAndSetDrvState(P2VAR(Spi_DriverObjType, AUTOMATIC, SPI_CODE) Spi_DrvObj);

/** \brief function to Clear All Interrupt Flags
 *
 *  function to Clear All Interrupt Flags
 *
 * \param[in] baseAddr : BaseAddress of HWUnit
 * \pre None
 * \post None
 * \return None
 * \retval None
 *
 ********************************************************************************************************************/
FUNC(void, SPI_CODE) Spi_ClearAllInterruptFlags(VAR(uint32, AUTOMATIC) baseAddr);

/** \brief function to Get Current Channel Object
 *
 *  function to Get Current Channel Object
 *
 * \param[in] chId : Channel Id
 * \pre None
 * \post None
 * \return pointer to channel object
 * \retval Spi_ChannelObjPtrType : pointer to channel object
 *
 ********************************************************************************************************************/
FUNC(Spi_ChannelObjPtrType, SPI_CODE) Spi_GetCurrChannelObj(VAR(Spi_ChannelType, AUTOMATIC) chId);

/** \brief function to Get Queue Jobs
 *
 *  function to add jobs in linked list
 *
 * \param[in] Spi_DrvObj : pointer to Driver object
 * \param[in] seqObj : pointer to Sequence object
 * \pre None
 * \post None
 * \return  returns whether command has been accepted or rejected
 * \retval E_OK : JobObj is added to linked list
 * \retval E_NOT_OK : JobObj is not added to linked list
 *
 ********************************************************************************************************************/
static FUNC(Std_ReturnType, SPI_CODE) Spi_QueueJobs(P2VAR(Spi_DriverObjType, AUTOMATIC, SPI_CODE) Spi_DrvObj,
                                                    P2VAR(Spi_SeqObjType, AUTOMATIC, SPI_CODE) seqObj);

/** \brief function to Start Sequence
 *
 *  function to check whther sequence is in pending status
 *
 * \param[in] Spi_DrvObj : pointer to Driver object
 * \param[in] seqObj : pointer to Sequence object
 * \pre None
 * \post None
 * \return  returns whether command has been accepted or rejected
 * \retval E_OK : when all jobs in seqObj are not in pending
 * \retval E_NOT_OK : when any job in seqObj is in pending
 *
 ********************************************************************************************************************/
static FUNC(Std_ReturnType, SPI_CODE) Spi_StartSeqCheck(P2VAR(Spi_DriverObjType, AUTOMATIC, SPI_CODE) Spi_DrvObj,
                                                        P2CONST(Spi_SeqObjType, AUTOMATIC, SPI_CODE) seqObj);

/** \brief function to Schedule Job
 *
 *  function to Schedule Job
 *
 * \param[in] jobObj : pointer to Job object
 * \pre None
 * \post None
 * \return  None
 * \retval None
 *
 ********************************************************************************************************************/
static FUNC(void, SPI_CODE) Spi_ScheduleJob(P2VAR(Spi_JobObjType, AUTOMATIC, SPI_CODE) jobObj);

/** \brief function to Configure Job
 *
 *  function to Configure Job
 *
 * \param[in] jobObj : pointer to Job object
 * \param[in] hwUnitObj : pointer to HWUnit object
 * \pre None
 * \post None
 * \return  None
 * \retval None
 *
 ********************************************************************************************************************/
static FUNC(void, SPI_CODE) Spi_ConfigJob(P2CONST(Spi_HwUnitObjType, AUTOMATIC, SPI_CODE) hwUnitObj,
                                          P2CONST(Spi_JobObjType, AUTOMATIC, SPI_CODE) jobObj);

/** \brief function to Configure Channel
 *
 *  function to Configure Channel
 *
 * \param[in] chObj : pointer to Channel object
 * \param[in] hwUnitObj : pointer to HWUnit object
 * \pre None
 * \post None
 * \return  None
 * \retval None
 *
 ********************************************************************************************************************/
static FUNC(void, SPI_CODE) Spi_ConfigChannel(P2CONST(Spi_HwUnitObjType, AUTOMATIC, SPI_CODE) hwUnitObj,
                                              P2VAR(Spi_ChannelObjType, AUTOMATIC, SPI_CODE) chObj);

/** \brief function to Start transmission
 *
 *  function to Start transmission
 *
 * \param[in] hwUnitObj : pointer to HWUnit object
 * \param[in] jobObj  : pointer to Job object
 * \param[in] chObj : pointer to Channel object
 * \param[in] isIntrMode : True or False
 * \param[in] isSyncTransmit : TRUE if this dispatch originates from Spi_SyncTransmit(),
 *                              FALSE if it originates from the Asynchronous dispatch path
 * \pre None
 * \post None
 * \return None
 * \retval None
 *
 ********************************************************************************************************************/
static FUNC(void, SPI_CODE)
    Spi_Start(P2CONST(Spi_HwUnitObjType, AUTOMATIC, SPI_CODE) hwUnitObj,
              P2CONST(Spi_JobObjType, AUTOMATIC, SPI_CODE) jobObj, P2VAR(Spi_ChannelObjType, AUTOMATIC, SPI_CODE) chObj,
              VAR(uint32, AUTOMATIC) isIntrMode, VAR(uint32, AUTOMATIC) isSyncTransmit);

/** \brief function to Start transmission of next channel
 *
 *  function to Start transmission of next channel
 *
 * \param[in] hwUnitObj : pointer to HWUnit object
 * \param[in] chObj : pointer to Channel object
 * \param[in] Spi_DrvObj : pointer to Driver object
 * \pre None
 * \post None
 * \return  None
 * \retval None
 *
 ********************************************************************************************************************/
static FUNC(void, SPI_CODE) Spi_StartNextChannel(P2CONST(Spi_HwUnitObjType, AUTOMATIC, SPI_CODE) hwUnitObj,
                                                 P2VAR(Spi_ChannelObjType, AUTOMATIC, SPI_CODE) chObj,
                                                 P2VAR(Spi_DriverObjType, AUTOMATIC, SPI_CODE) Spi_DrvObj);

/** \brief function to reset HWUnit
 *
 *  function to reset HWUnit
 *
 * \param[in] baseAddr : BaseAddress of HWUnit
 * \pre None
 * \post None
 * \return None
 * \retval None
 *
 ********************************************************************************************************************/
static FUNC(void, SPI_CODE) Spi_HwReset(VAR(uint32, AUTOMATIC) baseAddr);

/** \brief function to Clear All Irq Status
 *
 *  function to Clear All Irq Status
 *
 * \param[in] baseAddr : BaseAddress of HWUnit
 * \pre None
 * \post None
 * \return None
 * \retval None
 *
 ********************************************************************************************************************/
static FUNC(void, SPI_CODE) Spi_ClearAllIrqStatus(VAR(uint32, AUTOMATIC) baseAddr);

/** \brief function to Get DataWidth Bit Mask
 *
 *  function to Get DataWidth Bit Mask
 *
 * \param[in] dataWidth : dataWidth
 * \pre None
 * \post None
 * \return  returns datawidth bit mask value
 * \retval unsigned integer of 16 bits
 *
 ********************************************************************************************************************/
static FUNC(uint16, SPI_CODE) Spi_GetDataWidthBitMask(VAR(uint8, AUTOMATIC) dataWidth);

/** \brief function to Schedule All Jobs Synchronous Transmission
 *
 *  function to Schedule All Jobs Synchronous Transmission
 *
 * \param[in] Spi_DrvObj : pointer to Driver object
 * \param[in] seqObj : pointer to sequence object
 * \pre None
 * \post None
 * \return None
 * \retval None
 *
 ********************************************************************************************************************/
static FUNC(void, SPI_CODE) Spi_ScheduleAllJobsSyncTransmit(P2VAR(Spi_DriverObjType, AUTOMATIC, SPI_CODE) Spi_DrvObj,
                                                            P2VAR(Spi_SeqObjType, AUTOMATIC, SPI_CODE) seqObj);

/** \brief function to Transfer Job
 *
 *  function to Transfer Job
 *
 * \param[in] hwUnitObj : pointer to HWUnit object
 * \param[in] jobObj : pointer to Job object
 * \pre None
 * \post None
 * \return return Job status
 * \retval SPI_JOB_OK : The last transmission of the Job has been finished successfully
 *  \retval SPI_JOB_PENDING : The SPI Handler/Driver is performing a SPI Job.
 * \retval SPI_JOB_FAILED : The last transmission of the Job has failed
 * \retval SPI_JOB_QUEUED : An asynchronous transmit Job has been accepted, while
 *                          actual transmission for this Job has not started yet
 *
 *
 ********************************************************************************************************************/
static FUNC(Spi_JobResultType, SPI_CODE) Spi_TransferJob(P2VAR(Spi_HwUnitObjType, AUTOMATIC, SPI_CODE) hwUnitObj,
                                                         P2VAR(Spi_JobObjType, AUTOMATIC, SPI_CODE) jobObj);

/** \brief function to Read from fifo
 *
 *  function to Read from fifo
 *
 * \param[in] chObj : pointer to channel object
 * \param[in] baseAddr : Base Address of HWUnit
 * \param[in] numWordsToRead : number of words to read
 * \param[in] curRxWords : total number of words read
 * \pre None
 * \post None
 * \return None
 * \retval None
 *
 *
 ********************************************************************************************************************/
static FUNC(void, SPI_CODE)
    Spi_ReadFifo(P2VAR(Spi_ChannelObjType, AUTOMATIC, SPI_CODE) chObj, VAR(uint32, AUTOMATIC) baseAddr,
                 VAR(uint32, AUTOMATIC) numWordsToRead, VAR(uint16, AUTOMATIC) curRxWords);

/** \brief function to Write into fifo
 *
 *  function to Write into fifo
 *
 * \param[in] chObj : pointer to channel object
 * \param[in] baseAddr : Base Address of HWUnit
 * \param[in] numWordsToWrite : number of words to write
 * \param[in] curTxWords : total number of words written
 * \pre None
 * \post None
 * \return None
 * \retval None
 *
 *
 ********************************************************************************************************************/
static FUNC(void, SPI_CODE)
    Spi_WriteFifo(P2VAR(Spi_ChannelObjType, AUTOMATIC, SPI_CODE) chObj, VAR(uint32, AUTOMATIC) baseAddr,
                  VAR(uint32, AUTOMATIC) numWordsToWrite, VAR(uint16, AUTOMATIC) curTxWords);

/** \brief function to continue transmission and reception
 *
 *  function to continue transmission and reception
 *
 * \param[in] hwUnitObj : pointer to HWUnit object
 * \param[in] chObj : pointer to Channel object
 * \pre None
 * \post None
 * \return return Job status
 * \retval SPI_JOB_OK : The last transmission of the Job has been finished successfully
 * \retval SPI_JOB_PENDING : The SPI Handler/Driver is performing a SPI Job.
 * \retval SPI_JOB_FAILED :The last transmission of the Job has failed
 * \retval SPI_JOB_QUEUED : An asynchronous transmit Job has been accepted, while
 *                          actual transmission for this Job has not started yet
 *
 *
 ********************************************************************************************************************/
static FUNC(Spi_JobResultType, SPI_CODE) Spi_ContinueTxRx(P2VAR(Spi_HwUnitObjType, AUTOMATIC, SPI_CODE) hwUnitObj,
                                                          P2VAR(Spi_ChannelObjType, AUTOMATIC, SPI_CODE) chObj);

/** \brief function to complete job
 *
 *  function to complete job
 *
 * \param[in] HwUnitObj : pointer to HWUnit object
 * \param[in] JobObj : pointer to job object
 * \param[in] Spi_DrvObj : pointer to Driver object
 * \pre None
 * \post None
 * \return None
 * \retval None
 *
 *
 ********************************************************************************************************************/
static FUNC(void, SPI_CODE) Spi_ProcessJobCompletion(P2VAR(Spi_HwUnitObjType, AUTOMATIC, SPI_CODE) HwUnitObj,
                                                     P2VAR(Spi_JobObjType, AUTOMATIC, SPI_CODE) JobObj,
                                                     P2VAR(Spi_DriverObjType, AUTOMATIC, SPI_CODE) Spi_DrvObj);

/** \brief function to stop job
 *
 *  function to stop job
 *
 * \param[in] hwUnitObj : pointer to HWUnit object
 * \param[out]  jobObj : pointer to job object
 * \pre None
 * \post None
 * \return None
 * \retval None
 *
 *
 ********************************************************************************************************************/
static FUNC(void, SPI_CODE) Spi_StopJob(P2CONST(Spi_HwUnitObjType, AUTOMATIC, SPI_CODE) hwUnitObj,
                                        P2CONST(Spi_JobObjType, AUTOMATIC, SPI_CODE) jobObj);

/** \brief function to continue transmission and reception in non-fifo mode
 *
 *  function to continue transmission and reception in non-fifo mode
 *
 * \param[in] hwUnitObj : pointer to HWUnit object
 * \param[in]  chObj : pointer to channel object
 * \pre None
 * \post None
 * \return return Job status
 * \retval SPI_JOB_OK : The last transmission of the Job has been finished successfully
 * \retval SPI_JOB_PENDING : The SPI Handler/Driver is performing a SPI Job.
 * \retval SPI_JOB_FAILED :The last transmission of the Job has failed
 * \retval SPI_JOB_QUEUED : An asynchronous transmit Job has been accepted, while
 *                          actual transmission for this Job has not started yet
 *
 *
 ********************************************************************************************************************/
static FUNC(Spi_JobResultType, SPI_CODE)
    Spi_ContinueTxRxFifoDisable(P2VAR(Spi_HwUnitObjType, AUTOMATIC, SPI_CODE) hwUnitObj,
                                P2VAR(Spi_ChannelObjType, AUTOMATIC, SPI_CODE) chObj);

/** \brief function to continue transmission and reception in fifo mode
 *
 *  function to continue transmission and reception in fifo mode
 *
 * \param[in] hwUnitObj : pointer to HWUnit object
 * \param[in]  chObj : pointer to channel object
 * \pre None
 * \post None
 * \return return Job status
 * \retval SPI_JOB_OK : The last transmission of the Job has been finished successfully
 * \retval SPI_JOB_PENDING : The SPI Handler/Driver is performing a SPI Job.
 * \retval SPI_JOB_FAILED :The last transmission of the Job has failed
 * \retval SPI_JOB_QUEUED : An asynchronous transmit Job has been accepted, while
 *                          actual transmission for this Job has not started yet
 *
 *
 ********************************************************************************************************************/
static FUNC(Spi_JobResultType, SPI_CODE)
    Spi_ContinueTxRxFifoEnabled(P2VAR(Spi_HwUnitObjType, AUTOMATIC, SPI_CODE) hwUnitObj,
                                P2VAR(Spi_ChannelObjType, AUTOMATIC, SPI_CODE) chObj);

/** \brief function to process receive interrupt(RXINT/INT) in fifo mode
 *
 *  function to process receive interrupt(RXINT/INT) in fifo mode
 *
 * \param[in] hwUnitObj : pointer to HWUnit object
 * \param[in]  chObj : pointer to channel object
 * \param[out]  Spi_DrvObj : pointer to driver object
 * \pre None
 * \post None
 * \return return Job status
 * \retval SPI_JOB_OK : The last transmission of the Job has been finished successfully
 * \retval SPI_JOB_PENDING : The SPI Handler/Driver is performing a SPI Job.
 * \retval SPI_JOB_FAILED :The last transmission of the Job has failed
 * \retval SPI_JOB_QUEUED : An asynchronous transmit Job has been accepted, while
 *                          actual transmission for this Job has not started yet
 *
 *
 ********************************************************************************************************************/
static FUNC(Spi_JobResultType, SPI_CODE)
    Spi_ProcessRxFifoEnable(P2VAR(Spi_HwUnitObjType, AUTOMATIC, SPI_CODE) hwUnitObj,
                            P2VAR(Spi_ChannelObjType, AUTOMATIC, SPI_CODE) chObj,
                            P2VAR(Spi_DriverObjType, AUTOMATIC, SPI_CODE) Spi_DrvObj);

/** \brief function to process receive interrupt(RXINT/INT) in non-fifo mode
 *
 *  function to process receive interrupt(RXINT/INT) in non-fifo mode
 *
 * \param[in] hwUnitObj : pointer to HWUnit object
 * \param[in]  chObj : pointer to channel object
 * \param[out]  Spi_DrvObj : pointer to driver object
 * \pre None
 * \post None
 * \return return Job status
 * \retval SPI_JOB_OK : The last transmission of the Job has been finished successfully
 * \retval SPI_JOB_PENDING : The SPI Handler/Driver is performing a SPI Job.
 * \retval SPI_JOB_FAILED :The last transmission of the Job has failed
 * \retval SPI_JOB_QUEUED : An asynchronous transmit Job has been accepted, while
 *                          actual transmission for this Job has not started yet
 *
 *
 ********************************************************************************************************************/
static FUNC(Spi_JobResultType, SPI_CODE)
    Spi_ProcessRxFifoDisable(P2VAR(Spi_HwUnitObjType, AUTOMATIC, SPI_CODE) hwUnitObj,
                             P2VAR(Spi_ChannelObjType, AUTOMATIC, SPI_CODE) chObj,
                             P2VAR(Spi_DriverObjType, AUTOMATIC, SPI_CODE) Spi_DrvObj);

/** \brief function to complete job
 *
 *  function to complete job
 *
 * \param[in] seqObj : pointer to sequence object
 * \param[out]  Spi_DrvObj : pointer to driver object
 * \pre None
 * \post None
 * \return None
 * \retval None
 *
 *
 ********************************************************************************************************************/
static FUNC(void, SPI_CODE) Spi_PrivProcessJobCompletion(P2VAR(Spi_SeqObjType, AUTOMATIC, SPI_CODE) seqObj,
                                                         P2VAR(Spi_DriverObjType, AUTOMATIC, SPI_CODE) Spi_DrvObj);

/** \brief function to call end notification functions
 *
 *  function to call end notification functions
 *
 * \param[out] seqEndNotification : pointer to seqEndNotification function
 * \param[out]  jobEndNotification : pointer to jobEndNotification function
 * \pre None
 * \post None
 * \return None
 * \retval None
 *
 *
 ********************************************************************************************************************/
static FUNC(void, SPI_CODE)
    Spi_PrivEndNotification(Spi_SeqEndNotifyType seqEndNotification, Spi_JobEndNotifyType jobEndNotification);

/** \brief function to reverse data according to length
 *
 *  function to reverse data according to lengthb
 *
 * \param[in] dataLength : no.of bits to be reversed
 * \param[out]  data : data to be reversed
 * \pre None
 * \post None
 * \return None
 * \retval reversed data
 *
 *
 ********************************************************************************************************************/
static FUNC(uint16, SPI_CODE) Spi_ReverseBits(VAR(uint8, AUTOMATIC) dataLength, VAR(uint32, AUTOMATIC) data);

/** \brief function to Schedule All Jobs Synchronous Transmission
 *
 *  function to Schedule All Jobs Synchronous Transmission
 *
 * \param[in] seqObj : pointer to sequence object
 * \param[out]  jobObj : pointer to job object
 * \pre None
 * \post None
 * \return return Job status
 * \retval SPI_JOB_OK : The last transmission of the Job has been finished successfully
 * \retval SPI_JOB_PENDING : The SPI Handler/Driver is performing a SPI Job.
 * \retval SPI_JOB_FAILED :The last transmission of the Job has failed
 * \retval SPI_JOB_QUEUED : An asynchronous transmit Job has been accepted, while
 *                          actual transmission for this Job has not started yet
 *
 *
 ********************************************************************************************************************/
static FUNC(void, SPI_CODE) Spi_ScheduleAllJobsSyncTransmitPriv(P2VAR(Spi_SeqObjType, AUTOMATIC, SPI_CODE) seqObj,
                                                                P2VAR(Spi_JobObjType, AUTOMATIC, SPI_CODE) jobObj);

/** \brief function to process receive interrupt(RXINT/INT)
 *
 *  function to process receive interrupt(RXINT/INT)
 *
 * \param[in] hwUnitObj : pointer to HWUnit object
 * \param[out]  chObj : pointer to channel object
 * \pre None
 * \post None
 * \return return Job status
 * \retval SPI_JOB_OK : The last transmission of the Job has been finished successfully
 * \retval SPI_JOB_PENDING : The SPI Handler/Driver is performing a SPI Job.
 * \retval SPI_JOB_FAILED :The last transmission of the Job has failed
 * \retval SPI_JOB_QUEUED : An asynchronous transmit Job has been accepted, while
 *                          actual transmission for this Job has not started yet
 *
 *
 ********************************************************************************************************************/
static FUNC(Spi_JobResultType, SPI_CODE) Spi_PrivProcessRx(P2VAR(Spi_HwUnitObjType, AUTOMATIC, SPI_CODE) hwUnitObj,
                                                           P2VAR(Spi_ChannelObjType, AUTOMATIC, SPI_CODE) chObj);

/** \brief function to process receive interrupt(RXINT/INT)
 *
 *  function to process receive interrupt(RXINT/INT)
 *
 * \param[in] hwUnitObj : pointer to HWUnit object
 * \param[out]  jobObj : pointer to job object
 * \pre None
 * \post None
 * \return None
 * \retval None
 *
 *
 ********************************************************************************************************************/
static FUNC(void, SPI_CODE) Spi_ProcessRxJobObj(P2VAR(Spi_HwUnitObjType, AUTOMATIC, SPI_CODE) hwUnitObj,
                                                P2VAR(Spi_JobObjType, AUTOMATIC, SPI_CODE) jobObj);

#if (SPI_DMA_SUPPORTED == STD_ON)
/** \brief function to reserve one DMA channel for a HW unit
 *
 *  Takes one reference of the DMA channel if it is free or already held by the same HW unit.
 *  The caller must be inside the SPI exclusive area.
 *
 * \param[in] chId : Cdd_Dma channel ID
 * \param[in] ownerId : ID of the HW unit requesting the channel
 * \pre None
 * \post On E_OK the reference count of the channel is incremented and the channel is owned by ownerId
 * \return returns whether the channel could be reserved
 * \retval E_OK : channel is reserved
 * \retval E_NOT_OK : channel is held by another HW unit
 *
 ********************************************************************************************************************/
static FUNC(Std_ReturnType, SPI_CODE)
    Spi_DmaChannelTake(VAR(uint8, AUTOMATIC) chId, VAR(Spi_HWUnitType, AUTOMATIC) ownerId);

/** \brief function to drop one reference of a DMA channel
 *
 *  The channel becomes free when its reference count drops to zero. The caller must be inside the SPI exclusive area.
 *
 * \param[in] chId : Cdd_Dma channel ID
 * \pre None
 * \post The reference count of the channel is decremented, unless it was already zero
 * \return None
 * \retval None
 *
 ********************************************************************************************************************/
static FUNC(void, SPI_CODE) Spi_DmaChannelGive(VAR(uint8, AUTOMATIC) chId);

/** \brief function to release the DMA channels of the first jobs of a sequence
 *
 *  Gives back the Tx and Rx DMA channels of the DMA-enabled jobs at index 0 to numJobs - 1 of the sequence. Used to
 *  release the whole sequence, and to roll back a partially reserved sequence. The caller must be inside the SPI
 *  exclusive area.
 *
 * \param[in] drvObj : pointer to Driver object
 * \param[in] seqObj : pointer to sequence object
 * \param[in] numJobs : number of jobs, counted from the first job of the sequence, to release
 * \pre None
 * \post The reference counts of the DMA channels used by those jobs are decremented
 * \return None
 * \retval None
 *
 ********************************************************************************************************************/
static FUNC(void, SPI_CODE)
    Spi_DmaSeqReleaseJobs(P2VAR(Spi_DriverObjType, AUTOMATIC, SPI_CODE) drvObj,
                          P2CONST(Spi_SeqObjType, AUTOMATIC, SPI_CODE) seqObj, VAR(uint32, AUTOMATIC) numJobs);
#endif /* (SPI_DMA_SUPPORTED == STD_ON) */
/*********************************************************************************************************************
 *  Local Inline Function Definitions and Function-Like Macros
 *********************************************************************************************************************/
#define SPI_START_SEC_CODE
#include "Spi_MemMap.h"
/* Design: MCAL-28312 */
LOCAL_INLINE void Spi_FifoWrite8(VAR(uint32, AUTOMATIC) baseAddr, P2VAR(Spi_ChannelObjType, AUTOMATIC, SPI_CODE) chObj,
                                 VAR(uint32, AUTOMATIC) transferLength, VAR(uint16, AUTOMATIC) curTxWords)
{
    VAR(uint16, AUTOMATIC) txData;
    VAR(uint32, AUTOMATIC) i;

    /* Write the data in TX FIFO for 8-bit transfer */
    for (i = curTxWords; i < (curTxWords + transferLength); i++)
    {
        txData = chObj->curTxBufPtr[i];
        if (chObj->chCfg->transferType == SPI_LSB)
        {
            txData = Spi_ReverseBits(chObj->chCfg->dataWidth, txData);
        }
        McalLib_RegWriteRaw16(baseAddr + SPI_O_TXBUF, (txData << (SPI_MAX_WORD_LENGTH - chObj->chCfg->dataWidth)));
    }

    return;
}
/* Design: MCAL-28313 */
LOCAL_INLINE void Spi_FifoWrite16(VAR(uint32, AUTOMATIC) baseAddr, P2VAR(Spi_ChannelObjType, AUTOMATIC, SPI_CODE) chObj,
                                  VAR(uint32, AUTOMATIC) transferLength, VAR(uint16, AUTOMATIC) curTxWords)
{
    VAR(uint16, AUTOMATIC) txData;
    VAR(uint32, AUTOMATIC) i;
    volatile P2CONST(uint16, AUTOMATIC, SPI_CODE) txBuf = (volatile const uint16 *)chObj->curTxBufPtr;

    /* Write the data in TX FIFO for 16-bit transfer */
    for (i = curTxWords; i < (curTxWords + transferLength); i++)
    {
        txData = txBuf[i];
        if (chObj->chCfg->transferType == SPI_LSB)
        {
            txData = Spi_ReverseBits(chObj->chCfg->dataWidth, txData);
        }
        McalLib_RegWriteRaw16(baseAddr + SPI_O_TXBUF, txData << (SPI_MAX_WORD_LENGTH - chObj->chCfg->dataWidth));
    }

    return;
}

/* Design: MCAL-28314 */
LOCAL_INLINE volatile uint8 *Spi_FifoRead8(VAR(uint32, AUTOMATIC) baseAddr,
                                           volatile P2VAR(uint8, AUTOMATIC, SPI_CODE) bufPtr,
                                           VAR(uint32, AUTOMATIC) numWordsToRead,
                                           VAR(uint16, AUTOMATIC) dataWidthBitMask, VAR(uint16, AUTOMATIC) curRxWords)
{
    VAR(uint16, AUTOMATIC) rxData;
    VAR(uint32, AUTOMATIC) i;

    /* Read the data from RX FIFO for 8-bit transfer */
    for (i = curRxWords; i < (curRxWords + numWordsToRead); i++)
    {
        rxData     = McalLib_RegReadRaw16(baseAddr + SPI_O_RXBUF);
        rxData    &= dataWidthBitMask; /* Clear unused bits */
        bufPtr[i]  = (uint8)rxData;
    }

    return (bufPtr);
}
/* Design: MCAL-28315 */
LOCAL_INLINE volatile uint16 *Spi_FifoRead16(VAR(uint32, AUTOMATIC) baseAddr,
                                             volatile P2VAR(uint16, AUTOMATIC, SPI_CODE) bufPtr,
                                             VAR(uint32, AUTOMATIC) numWordsToRead,
                                             VAR(uint16, AUTOMATIC) dataWidthBitMask, VAR(uint16, AUTOMATIC) curRxWords)
{
    VAR(uint16, AUTOMATIC) rxData;
    VAR(uint32, AUTOMATIC) i;

    /* Read the data from RX FIFO for 16-bit transfer */
    for (i = curRxWords; i < (curRxWords + numWordsToRead); i++)
    {
        rxData     = McalLib_RegReadRaw16(baseAddr + SPI_O_RXBUF);
        rxData    &= dataWidthBitMask; /* Clear unused bits */
        bufPtr[i]  = (uint16)rxData;
    }

    return (bufPtr);
}
/* Design: MCAL-28316 */
LOCAL_INLINE FUNC(void, SPI_CODE)
    Spi_FifoWriteDefault(VAR(uint32, AUTOMATIC) baseAddr, VAR(uint32, AUTOMATIC) transferLength,
                         P2VAR(Spi_ChannelObjType, AUTOMATIC, SPI_CODE) chObj)
{
    VAR(uint32, AUTOMATIC) i;
    VAR(uint16, AUTOMATIC) txData;
    /* Write default data to TX FIFO */
    for (i = ((uint32)0U); i < transferLength; i++)
    {
        txData = chObj->chCfg->defaultTxData;
        if (chObj->chCfg->transferType == SPI_LSB)
        {
            txData = Spi_ReverseBits(chObj->chCfg->dataWidth, txData);
        }
        McalLib_RegWriteRaw16(baseAddr + SPI_O_TXBUF, txData << (SPI_MAX_WORD_LENGTH - chObj->chCfg->dataWidth));
    }

    return;
}
/* Design: MCAL-28317 */
LOCAL_INLINE FUNC(void, SPI_CODE)
    Spi_FifoReadDiscard(VAR(uint32, AUTOMATIC) baseAddr, VAR(uint32, AUTOMATIC) transferLength)
{
    VAR(uint32, AUTOMATIC) i;
    volatile VAR(uint16, AUTOMATIC) rxData;

    /* Read the data from RX FIFO and discard it */
    for (i = ((uint32)0U); i < transferLength; i++)
    {
        rxData = McalLib_RegReadRaw16(baseAddr + SPI_O_RXBUF);
        (void)rxData;
    }

    return;
}
/* Design: MCAL-28320 */
LOCAL_INLINE FUNC(void, SPI_CODE) Spi_ClearPIPEINTFlag(VAR(uint32, AUTOMATIC) intNum)
{
    HWREGB((PIPE_BASE) + (PIPE_O_INT_CTL_H(intNum))) = PIPE_INT_CTL_H_FLAG_CLR;
    return;
}
/*********************************************************************************************************************
 *  External Functions Definition
 *********************************************************************************************************************/

/* Design : MCAL-28289 */
FUNC(void, SPI_CODE) Spi_ResetDrvObj(P2VAR(Spi_DriverObjType, AUTOMATIC, SPI_CODE) drvObj)
{
    VAR(uint32, AUTOMATIC) index;
#if ((SPI_CHANNEL_BUFFERS == SPI_IB) || (SPI_CHANNEL_BUFFERS == SPI_IB_EB))
    VAR(uint32, AUTOMATIC) ibIndex;
#endif
    for (index = ((uint32)0U); index < SPI_MAX_CHANNELS; index++)
    {
        drvObj->channelObj[index].txBufPtr       = NULL_PTR;
        drvObj->channelObj[index].rxBufPtr       = NULL_PTR;
        drvObj->channelObj[index].numWordsTxRx   = ((uint16)0U);
        drvObj->channelObj[index].effTxFifoDepth = ((uint16)0U);

        drvObj->channelObj[index].curTxBufPtr      = NULL_PTR;
        drvObj->channelObj[index].curRxBufPtr      = NULL_PTR;
        drvObj->channelObj[index].curTxWords       = ((Spi_NumberOfDataType)0U);
        drvObj->channelObj[index].curRxWords       = ((Spi_NumberOfDataType)0U);
        drvObj->channelObj[index].bufWidth         = ((uint8)SPI_8BIT_BUFFER);
        drvObj->channelObj[index].dataWidthBitMask = ((uint16)0xFFFFU);
#if ((SPI_CHANNEL_BUFFERS == SPI_IB) || (SPI_CHANNEL_BUFFERS == SPI_IB_EB))
        for (ibIndex = ((uint32)0U); ibIndex < SPI_IB_MAX_LENGTH; ibIndex++)
        {
            drvObj->channelObj[index].txIb[ibIndex] = ((uint8)0U);
            drvObj->channelObj[index].rxIb[ibIndex] = ((uint8)0U);
        }
#endif
    }
    for (index = ((uint32)0U); index < SPI_MAX_JOBS; index++)
    {
        drvObj->jobObj[index].jobResult     = SPI_JOB_OK;
        drvObj->jobObj[index].seqObj        = NULL_PTR;
        drvObj->jobObj[index].curChIdx      = ((uint32)0U);
        drvObj->jobObj[index].txFifoTrigLvl = ((uint32)0U);
        drvObj->jobObj[index].rxFifoTrigLvl = ((uint32)0U);
        Spi_UtilsInitNodeObject(&(drvObj->jobObj[index].nodeObj));
        drvObj->jobObj[index].extDevCfg = NULL_PTR;
    }
    for (index = ((uint32)0U); index < SPI_MAX_SEQ; index++)
    {
        drvObj->seqObj[index].seqResult      = SPI_SEQ_OK;
        drvObj->seqObj[index].numJobsPending = ((uint32)0U);
    }
    for (index = ((uint32)0U); index < SPI_MAX_HW_UNIT; index++)
    {
        drvObj->hwUnitObj[index].hwUnitResult = SPI_HW_UNIT_OK;
        drvObj->hwUnitObj[index].curJobObj    = NULL_PTR;
        /* Init current job to invalid job id */
        drvObj->hwUnitObj[index].curConfiguredJobId = SPI_MAX_JOBS;
        drvObj->hwUnitObj[index].hwUnitDemState     = E_OK;
#if (SPI_DMA_SUPPORTED == STD_ON)
        drvObj->hwUnitObj[index].scratchTxWord = ((uint16)0U);
        drvObj->hwUnitObj[index].scratchRxWord = ((uint16)0U);
        drvObj->hwUnitObj[index].dmaActive     = (boolean)FALSE;
#endif /* (SPI_DMA_SUPPORTED == STD_ON) */
    }
#if (SPI_DMA_SUPPORTED == STD_ON)
    /* All DMA channels are free */
    Spi_DmaChannelInit();
#endif /* (SPI_DMA_SUPPORTED == STD_ON) */
    drvObj->isAsyncInProgress = (uint32)FALSE;
    drvObj->maxChannels       = ((uint8)0U);
    drvObj->maxJobs           = ((uint8)0U);
    drvObj->maxSeq            = ((uint8)0U);
    drvObj->maxHwUnit         = ((uint8)0U);
#if ((SPI_SCALABILITY == SPI_LEVEL_0) || (SPI_SCALABILITY == SPI_LEVEL_2))
    drvObj->asyncMode = SPI_POLLING_MODE;
#endif
#if (SPI_SCALABILITY == SPI_LEVEL_1)
    drvObj->asyncMode = SPI_POLLING_MODE;
#endif
    return;
}

/* Design : MCAL-28288 */
FUNC(void, SPI_CODE)
Spi_CopyConfig(P2VAR(Spi_DriverObjType, AUTOMATIC, SPI_CODE) drvObj,
               P2CONST(Spi_ConfigType, AUTOMATIC, SPI_CODE) cfgPtr)
{
    drvObj->maxChannels  = cfgPtr->maxChannels;
    drvObj->maxJobs      = cfgPtr->maxJobs;
    drvObj->maxSeq       = cfgPtr->maxSeq;
    drvObj->maxHwUnit    = cfgPtr->maxHwUnit;
    drvObj->maxExtDevCfg = cfgPtr->maxExtDevCfg;

    Spi_PrivHWUnitCopyConfig(drvObj, cfgPtr);
    Spi_PrivExtDevCopyConfig(drvObj, cfgPtr);
    Spi_PrivJobCopyConfig(drvObj, cfgPtr);
    Spi_PrivSeqCopyConfig(drvObj, cfgPtr);
    Spi_PrivChannelCopyConfig(drvObj, cfgPtr);

    return;
}

/*
 * Design : MCAL-24886, MCAL-24894, MCAL-24916, MCAL-28322
 */

static FUNC(void, SPI_CODE) Spi_CheckAndSetDrvState(P2VAR(Spi_DriverObjType, AUTOMATIC, SPI_CODE) Spi_DrvObj)
{
    VAR(uint32, AUTOMATIC) hwUnitIdx;
    VAR(uint32, AUTOMATIC) isSomeHwBusy;

    /* Since check is done across HW unit, all interrupts
     * are disabled */
    isSomeHwBusy = (uint32)FALSE;

    for (hwUnitIdx = ((uint32)0U); hwUnitIdx < Spi_DrvObj->maxHwUnit; hwUnitIdx++)
    {
        if (Spi_DrvObj->hwUnitObj[hwUnitIdx].hwUnitResult == SPI_HW_UNIT_PENDING)
        {
            isSomeHwBusy = (uint32)TRUE;
            break;
        }
    }
    if ((((uint32)FALSE)) == isSomeHwBusy)
    {
        Spi_DrvObj->isAsyncInProgress = (uint32)FALSE;
        Spi_DrvStatus                 = SPI_IDLE;
    }

    return;
}
/* Design: MCAL-24850 ,MCAL-28290 */
FUNC(void, SPI_CODE)
Spi_HwUnitInit(P2VAR(Spi_DriverObjType, AUTOMATIC, SPI_CODE) drvObj,
               P2VAR(Spi_HwUnitObjType, AUTOMATIC, SPI_CODE) hwUnitObj)
{
    hwUnitObj->baseAddr = hwUnitObj->hwUnitCfg->HwUnitBaseAddr;

    Spi_UtilsInitLinkList(&hwUnitObj->jobList);
    McalLib_RegBitClear16(hwUnitObj->baseAddr + SPI_O_CCR, SPI_CCR_SPISWRESET);

    /*Reset HW unit*/
    McalLib_RegBitClear16(hwUnitObj->baseAddr + SPI_O_FFTX, SPI_FFTX_SPIRST);

    /* set HW in controller mode as per AUTOSAR*/
    McalLib_RegBitSet16(hwUnitObj->baseAddr + SPI_O_CTL, SPI_CTL_CONTROLLER_PERIPHERAL);
    McalLib_RegBitSet16(hwUnitObj->baseAddr + SPI_O_CTL, SPI_CTL_TALK);
    /*Enable/Disable HS mode*/
    if (TRUE == hwUnitObj->hwUnitCfg->hsModeEnable)
    {
        McalLib_RegBitSet16(hwUnitObj->baseAddr + SPI_O_CCR, SPI_CCR_HS_MODE);
    }
    else
    {
        McalLib_RegBitClear16(hwUnitObj->baseAddr + SPI_O_CCR, SPI_CCR_HS_MODE);
    }
    /* Enable/Disable FIFO Enhancements mode */
    if (TRUE == hwUnitObj->hwUnitCfg->fifoModeEnable)
    {
        McalLib_RegBitSet16(hwUnitObj->baseAddr + SPI_O_FFTX, SPI_FFTX_SPIFFENA);
    }
    else
    {
        McalLib_RegBitClear16(hwUnitObj->baseAddr + SPI_O_FFTX, SPI_FFTX_SPIFFENA);
    }

    /* Enable/Disable LoopBack mode */
    if (TRUE == hwUnitObj->hwUnitCfg->loopBackEnable)
    {
        McalLib_RegBitSet16(hwUnitObj->baseAddr + SPI_O_CCR, SPI_CCR_SPILBK);
    }
    else
    {
        McalLib_RegBitClear16(hwUnitObj->baseAddr + SPI_O_CCR, SPI_CCR_SPILBK);
    }

    /* Disable Tx Fifo interrupt. */
    McalLib_RegWriteRaw16((hwUnitObj->baseAddr + SPI_O_FFTX),
                          (McalLib_RegReadRaw16(hwUnitObj->baseAddr + SPI_O_FFTX) & (uint16)(~(SPI_FFTX_TXFFIENA))));
    if (SPI_POLLING_MODE == drvObj->asyncMode)
    {
        Spi_DisableInterrupt(hwUnitObj->baseAddr, hwUnitObj->hwUnitCfg->fifoModeEnable);
    }
    else
    {
        Spi_EnableInterrupt(hwUnitObj->baseAddr, hwUnitObj->hwUnitCfg->fifoModeEnable);
    }

    /* Configure Emulation soft run*/
    McalLib_RegBitSet16(hwUnitObj->baseAddr + SPI_O_PRI, SPI_PRI_SOFT);

    hwUnitObj->hwUnitDemState = E_OK;

    return;
}
/* Design : MCAL-28291 */
FUNC(void, SPI_CODE) Spi_HwUnitDeInit(P2VAR(Spi_HwUnitObjType, AUTOMATIC, SPI_CODE) hwUnitObj)
{
    /* Reset HW instance*/
    Spi_HwReset(hwUnitObj->baseAddr);

    Spi_UtilsDeInitLinkList(&hwUnitObj->jobList);
    return;
}
/* Design: MCAL-28332 */
static FUNC(void, SPI_CODE) Spi_HwReset(VAR(uint32, AUTOMATIC) baseAddr)
{
    McalLib_RegBitClear16(baseAddr + SPI_O_CCR, SPI_CCR_SPISWRESET);
    McalLib_RegBitSet16(baseAddr + SPI_O_CCR, SPI_CCR_SPISWRESET);
    return;
}
/* Design : MCAL-28293 */
FUNC(void, SPI_CODE)
Spi_DisableInterrupt(VAR(uint32, AUTOMATIC) baseAddr, VAR(boolean, AUTOMATIC) isFifoEnabled)
{
    if ((boolean)TRUE == isFifoEnabled)
    {
        McalLib_RegWriteRaw16((baseAddr + SPI_O_FFRX),
                              (McalLib_RegReadRaw16(baseAddr + SPI_O_FFRX) & (uint16)(~(SPI_FFRX_RXFFIENA))));
    }
    else
    {
        /* Disable the specified non-FIFO interrupts. */
        McalLib_RegWriteRaw16((baseAddr + SPI_O_CTL),
                              (McalLib_RegReadRaw16(baseAddr + SPI_O_CTL) & (uint16)(~(SPI_CTL_SPIINTENA))));
        McalLib_RegWriteRaw16((baseAddr + SPI_O_CTL),
                              (McalLib_RegReadRaw16(baseAddr + SPI_O_CTL) & (uint16)(~(SPI_CTL_OVERRUNINTENA))));
    }

    return;
}
/* Design : MCAL-28294 */
FUNC(void, SPI_CODE)
Spi_EnableInterrupt(VAR(uint32, AUTOMATIC) baseAddr, VAR(boolean, AUTOMATIC) isFifoEnabled)
{
    /* Enable the specified non-FIFO interrupts. */
    if ((boolean)TRUE == isFifoEnabled)
    {
        /* Enable the specified FIFO-mode interrupts. */
        McalLib_RegWriteRaw16((baseAddr + SPI_O_FFRX),
                              (McalLib_RegReadRaw16(baseAddr + SPI_O_FFRX) | (uint16)(SPI_FFRX_RXFFIENA)));
    }
    else
    {
        McalLib_RegWriteRaw16((baseAddr + SPI_O_CTL),
                              (McalLib_RegReadRaw16(baseAddr + SPI_O_CTL) | (uint16)(SPI_CTL_SPIINTENA)));
        McalLib_RegWriteRaw16((baseAddr + SPI_O_CTL),
                              (McalLib_RegReadRaw16(baseAddr + SPI_O_CTL) | (uint16)(SPI_CTL_OVERRUNINTENA)));
    }
    return;
};
/* Design: MCAL-28323 */
FUNC(void, SPI_CODE) Spi_ClearAllInterruptFlags(VAR(uint32, AUTOMATIC) baseAddr)
{
    /* Non-FIFO interrupts flags */
    McalLib_RegBitClear16(baseAddr + SPI_O_STS, SPI_STS_INT_FLAG);
    McalLib_RegBitClear16(baseAddr + SPI_O_STS, SPI_STS_OVERRUN_FLAG);

    /* FIFO interrupts flags */
    McalLib_RegBitSet16(baseAddr + SPI_O_FFTX, SPI_FFTX_TXFFINTCLR);
    McalLib_RegBitSet16(baseAddr + SPI_O_FFRX, SPI_FFRX_RXFFINTCLR);
    McalLib_RegBitSet16(baseAddr + SPI_O_FFRX, SPI_FFRX_RXFFOVFCLR);
};

/* Design: MCAL-28334 */
static FUNC(uint16, SPI_CODE) Spi_GetDataWidthBitMask(VAR(uint8, AUTOMATIC) dataWidth)
{
    VAR(uint16, AUTOMATIC) i;
    VAR(uint16, AUTOMATIC) fifoBitMask = 0x0U;
    VAR(uint16, AUTOMATIC) tmpVar      = 0U;

    for (i = ((uint16)0U); i < dataWidth; i++)
    {
        tmpVar       = ((uint16)1U << i);
        fifoBitMask |= tmpVar;
    }

    return fifoBitMask;
};

/* Design : MCAL-28292 */
Spi_HwUnitObjType *Spi_GetHwUnitObj(VAR(Spi_HWUnitType, AUTOMATIC) HWUnit,
                                    P2VAR(Spi_DriverObjType, AUTOMATIC, SPI_CODE) drvObj)
{
    VAR(uint32, AUTOMATIC) hwUnitIdx                        = ((uint32)0U);
    VAR(uint32, AUTOMATIC) hwUnitCfgFound                   = (uint32)FALSE;
    P2VAR(Spi_HwUnitObjType, AUTOMATIC, SPI_CODE) hwUnitObj = NULL_PTR;

    /* HW unit ID may not be the index, so search for matching HW unit */
    for (hwUnitIdx = ((uint32)0U); hwUnitIdx < drvObj->maxHwUnit; hwUnitIdx++)
    {
        if (drvObj->hwUnitObj[hwUnitIdx].hwUnitCfg->hwUnitId == HWUnit)
        {
            hwUnitCfgFound = (uint32)TRUE;
            break; /* Match found */
        }
    }

    if (hwUnitCfgFound != ((uint32)TRUE))
    {
#if (STD_ON == SPI_DEV_ERROR_DETECT)
        (void)Det_ReportError(SPI_MODULE_ID, SPI_INSTANCE_ID, SPI_SID_INIT, SPI_E_PARAM_UNIT);
#endif
    }
    else
    {
        hwUnitObj = &drvObj->hwUnitObj[hwUnitIdx];
    }

    return hwUnitObj;
}
/* Design: MCAL-28324 */
FUNC(Spi_ChannelObjPtrType, SPI_CODE) Spi_GetCurrChannelObj(VAR(Spi_ChannelType, AUTOMATIC) chId)
{
    P2VAR(Spi_ChannelObjType, AUTOMATIC, SPI_CODE) chObj = NULL_PTR;

    chObj = (&(Spi_DriverObjPtr->channelObj[chId]));

    return chObj;
}
/*
 * Design : MCAL-24897,
 * Design : MCAL-28295
 */
FUNC(Std_ReturnType, SPI_CODE)
Spi_StartSeqAsync(P2VAR(Spi_DriverObjType, AUTOMATIC, SPI_CODE) drvObj,
                  P2VAR(Spi_SeqObjType, AUTOMATIC, SPI_CODE) seqObj,
                  P2VAR(boolean, AUTOMATIC, SPI_CODE) dmaChannelBusyOut)
{
    VAR(uint32, AUTOMATIC) index;
    VAR(Std_ReturnType, AUTOMATIC) retVal = (Std_ReturnType)E_NOT_OK;
    P2VAR(Spi_UtilsNode, AUTOMATIC, SPI_CODE) headNodeObj;
    P2VAR(Spi_JobObjType, AUTOMATIC, SPI_CODE) jobObj;
    P2VAR(Spi_HwUnitObjType, AUTOMATIC, SPI_CODE) hwUnitObj;

    SchM_Enter_Spi_SPI_EXCLUSIVE_AREA_0();
#if (SPI_DMA_SUPPORTED == STD_ON)
    /* Check and reserve the DMA channels of the sequence in one step before queuing. Nothing is reserved if any
     * dma channel is held by another HW unit. */
    if ((Std_ReturnType)E_NOT_OK == Spi_DmaSeqAcquire(drvObj, seqObj))
    {
        retVal             = (Std_ReturnType)E_NOT_OK;
        *dmaChannelBusyOut = (boolean)TRUE;
    }

    if ((boolean)FALSE == *dmaChannelBusyOut)
    {
#else  /* (SPI_DMA_SUPPORTED == STD_OFF) */
    /* dmaChannelBusyOut is only written when SPI_DMA_SUPPORTED == STD_ON. Suppress the
     * resulting unused-parameter warning here; the parameter is genuinely used when
     * SPI_DMA_SUPPORTED == STD_ON. */
    (void)dmaChannelBusyOut;
#endif /* (SPI_DMA_SUPPORTED == STD_ON) */
        /* Queue the jobs in this sequence */
        retVal = Spi_QueueJobs(drvObj, seqObj);
        if (((Std_ReturnType)E_NOT_OK) == retVal)
        {
#if (SPI_DMA_SUPPORTED == STD_ON)
            Spi_DmaSeqRelease(drvObj, seqObj);
#endif /* (SPI_DMA_SUPPORTED == STD_ON) */
        }
        if (((Std_ReturnType)E_OK) == retVal)
        {
            /* Check all the hardware queue and consume any pending job if
             * the hardware is free */
            for (index = ((uint32)0U); index < drvObj->maxHwUnit; index++)
            {
                hwUnitObj = &(drvObj->hwUnitObj[index]);
                if ((SPI_HW_UNIT_OK == hwUnitObj->hwUnitResult) && (hwUnitObj->jobList.headNode != NULL_PTR))
                {
                    /* Check if we have any job pending in the queue */
                    headNodeObj = Spi_UtilsGetHeadNode(&hwUnitObj->jobList);
                    /* Some job pending - schedule it */
                    jobObj = (Spi_JobObjType *)headNodeObj->params.data;
                    Spi_UtilsUnLinkNodePri((&(hwUnitObj->jobList)), headNodeObj);
                    hwUnitObj->curJobObj    = jobObj;
                    hwUnitObj->hwUnitResult = SPI_HW_UNIT_PENDING;
                    Spi_ScheduleJob(jobObj);
                }
            }
        }
#if (SPI_DMA_SUPPORTED == STD_ON)
    }
#endif /* (SPI_DMA_SUPPORTED == STD_ON) */
    SchM_Exit_Spi_SPI_EXCLUSIVE_AREA_0();
    return retVal;
}
/*
 * Design : MCAL-24912,MCAL-28325
 */
static FUNC(Std_ReturnType, SPI_CODE) Spi_QueueJobs(P2VAR(Spi_DriverObjType, AUTOMATIC, SPI_CODE) Spi_DrvObj,
                                                    P2VAR(Spi_SeqObjType, AUTOMATIC, SPI_CODE) seqObj)
{
    VAR(uint32, AUTOMATIC) index;
    VAR(uint8, AUTOMATIC) currSeqId;
    VAR(Std_ReturnType, AUTOMATIC) retVal = (Std_ReturnType)E_NOT_OK;
    VAR(Spi_JobType, AUTOMATIC) jobId;
    P2VAR(Spi_JobObjType, AUTOMATIC, SPI_CODE) jobObj;
    P2VAR(Spi_HwUnitObjType, AUTOMATIC, SPI_CODE) hwUnitObj;
    VAR(Spi_UtilsParams, AUTOMATIC) utilsParams;
    /* Check for start sequence error */
    retVal = Spi_StartSeqCheck(Spi_DrvObj, seqObj);
    if (((Std_ReturnType)E_OK) == retVal)
    {
        /* Queue all the jobs to the respective hardware queue */
        for (index = ((uint32)0U); index < seqObj->seqCfg->jobPerSeq; index++)
        {
            jobId  = seqObj->seqCfg->jobList[index];
            jobObj = &(Spi_DrvObj->jobObj[jobId]);

            hwUnitObj = jobObj->hwUnitObj;

            currSeqId = seqObj->seqCfg->seqId;
            /* Queue the job to the hardware queue */
            jobObj->seqObj               = seqObj;
            jobObj->jobResult            = SPI_JOB_QUEUED;
            utilsParams.data             = jobObj;
            utilsParams.priority         = (uint32)jobObj->jobCfg->jobPriority;
            utilsParams.seqId            = seqObj->seqCfg->seqId;
            utilsParams.seqInterruptible = seqObj->seqCfg->seqInterruptible;
            Spi_UtilsLinkNodePri(&hwUnitObj->jobList, &jobObj->nodeObj, &utilsParams, currSeqId);
        }
        /* Set the states */
        seqObj->seqResult             = SPI_SEQ_PENDING;
        seqObj->numJobsPending        = seqObj->seqCfg->jobPerSeq;
        Spi_DrvObj->isAsyncInProgress = (uint32)TRUE;
        Spi_DrvStatus                 = SPI_BUSY;
    }

    return (retVal);
}
/*
 * Design : MCAL-24898, MCAL-28326
 */

static FUNC(Std_ReturnType, SPI_CODE) Spi_StartSeqCheck(P2VAR(Spi_DriverObjType, AUTOMATIC, SPI_CODE) Spi_DrvObj,
                                                        P2CONST(Spi_SeqObjType, AUTOMATIC, SPI_CODE) seqObj)
{
    VAR(uint32, AUTOMATIC) index;
    VAR(Std_ReturnType, AUTOMATIC) retVal = (Std_ReturnType)E_NOT_OK;
    P2VAR(Spi_JobObjType, AUTOMATIC, SPI_CODE) jobObj;
    VAR(Spi_JobType, AUTOMATIC) jobId;

    /* check all jobs if they are allowed to be queued */
    for (index = ((uint32)0U); index < seqObj->seqCfg->jobPerSeq; index++)
    {
        jobId = seqObj->seqCfg->jobList[index];

        jobObj = &(Spi_DrvObj->jobObj[jobId]);
        if ((SPI_JOB_PENDING == jobObj->jobResult) || (SPI_JOB_QUEUED == jobObj->jobResult))
        {
            /* the sequence is rejected due to common used jobs */
            retVal = (Std_ReturnType)E_NOT_OK;
            break;
        }
        else
        {
            retVal = E_OK;
        }
    }

    return (retVal);
}

/* Design: MCAL-28327 */
static FUNC(void, SPI_CODE) Spi_ScheduleJob(P2VAR(Spi_JobObjType, AUTOMATIC, SPI_CODE) jobObj)
{
    VAR(uint32, AUTOMATIC) isIntrMode;
    VAR(Spi_ChannelType, AUTOMATIC) chId;
    P2VAR(Spi_ChannelObjType, AUTOMATIC, SPI_CODE) chObj;
    P2VAR(Spi_HwUnitObjType, AUTOMATIC, SPI_CODE) hwUnitObj;

    hwUnitObj = jobObj->hwUnitObj;
    if (SPI_POLLING_MODE == Spi_DriverObjPtr->asyncMode)
    {
        isIntrMode = (uint32)FALSE;
    }
    else
    {
        isIntrMode = (uint32)TRUE;
    }
    /* Set the states */
    jobObj->jobResult = SPI_JOB_PENDING;
    jobObj->curChIdx  = ((uint32)0U);

    /* Configure the hardware if previously configured job ID is
     * different */
    if (hwUnitObj->curConfiguredJobId != jobObj->jobCfg->jobId)
    {
        Spi_ConfigJob(hwUnitObj, jobObj);
        hwUnitObj->curConfiguredJobId = jobObj->jobCfg->jobId;
    }

    /* Start the first channel */
    chId  = jobObj->jobCfg->channelList[jobObj->curChIdx];
    chObj = (Spi_ChannelObjType *)Spi_GetCurrChannelObj(chId);

    Spi_ConfigChannel(hwUnitObj, chObj);

    /*Start Spi transfer*/
    Spi_Start(hwUnitObj, jobObj, chObj, isIntrMode, (uint32)FALSE);

    return;
}

/*
 * Design : MCAL-24864, MCAL-28329
 */
static FUNC(void, SPI_CODE) Spi_ConfigJob(P2CONST(Spi_HwUnitObjType, AUTOMATIC, SPI_CODE) hwUnitObj,
                                          P2CONST(Spi_JobObjType, AUTOMATIC, SPI_CODE) jobObj)
{
    P2VAR(Spi_ExternalDeviceConfigType, AUTOMATIC, SPI_CODE) extDevCfg;
    extDevCfg = jobObj->extDevCfg;

    /*Update Baud rate as per external device configured*/
    McalLib_RegMFWriteRaw16(hwUnitObj->baseAddr + SPI_O_BRR, SPI_BRR_SPI_BIT_RATE_M, SPI_BRR_SPI_BIT_RATE_S,
                            extDevCfg->clkDivider);

    /*configure clocking schemes*/
    if (SPI_CLK_MODE_0 == extDevCfg->clkMode)
    {
        /*set clock phase and clock polarity to 0*/
        McalLib_RegBitClear16(hwUnitObj->baseAddr + SPI_O_CTL, SPI_CTL_CLK_PHASE);
        McalLib_RegBitClear16(hwUnitObj->baseAddr + SPI_O_CCR, SPI_CCR_CLKPOLARITY);
    }
    else if (SPI_CLK_MODE_1 == extDevCfg->clkMode)
    {
        /*set clock phase to 1 and clock polarity to 0*/
        McalLib_RegBitSet16(hwUnitObj->baseAddr + SPI_O_CTL, SPI_CTL_CLK_PHASE);
        McalLib_RegBitClear16(hwUnitObj->baseAddr + SPI_O_CCR, SPI_CCR_CLKPOLARITY);
    }
    else if (SPI_CLK_MODE_2 == extDevCfg->clkMode)
    {
        /*set clock phase to 0 and clock polarity to 1*/
        McalLib_RegBitClear16(hwUnitObj->baseAddr + SPI_O_CTL, SPI_CTL_CLK_PHASE);
        McalLib_RegBitSet16(hwUnitObj->baseAddr + SPI_O_CCR, SPI_CCR_CLKPOLARITY);
    }
    else
    {
        /*set clock phase to 1and clock polarity to 1*/
        McalLib_RegBitSet16(hwUnitObj->baseAddr + SPI_O_CTL, SPI_CTL_CLK_PHASE);
        McalLib_RegBitSet16(hwUnitObj->baseAddr + SPI_O_CCR, SPI_CCR_CLKPOLARITY);
    }

    /*add word delay if configured*/
    if ((TRUE == hwUnitObj->hwUnitCfg->fifoModeEnable) && (extDevCfg->wordDelay > ((Spi_DataDelayType)0U)))
    {
        McalLib_RegMFWriteRaw16(hwUnitObj->baseAddr + SPI_O_FFCT, SPI_FFCT_TXDLY_M, SPI_FFCT_TXDLY_S,
                                (uint16)extDevCfg->wordDelay);
    }

    return;
}

/* Design: MCAL-28328 */
static FUNC(void, SPI_CODE) Spi_ConfigChannel(P2CONST(Spi_HwUnitObjType, AUTOMATIC, SPI_CODE) hwUnitObj,
                                              P2VAR(Spi_ChannelObjType, AUTOMATIC, SPI_CODE) chObj)
{
    VAR(uint32, AUTOMATIC) baseAddr;
    baseAddr = hwUnitObj->baseAddr;

#if (SPI_CHANNEL_BUFFERS == SPI_IB_EB)
    /* Mixed buffer mode - runtime check required */
    if (((uint8)SPI_EB) == chObj->chCfg->channelBufType)
    {
        chObj->curTxBufPtr = chObj->txBufPtr;
        chObj->curRxBufPtr = chObj->rxBufPtr;
    }
    else if (((uint8)SPI_IB) == chObj->chCfg->channelBufType)
    {
        chObj->curTxBufPtr = (volatile const uint8 *)&chObj->txIb[0U];
        chObj->curRxBufPtr = (volatile uint8 *)&chObj->rxIb[0U];
    }
    /* TI_COVERAGE_GAP_START
     * Gap Type: Branch/Statement
     * Rationale: Default check added as MISRA - required. channelBufType can only be SPI_IB or
     * SPI_EB in valid configurations
     * Effect on this Unit: No impact on functionality, as the uncovered branch is an else
     * statement to do nothing. Its added to fix MISRA violation */
    else
    {
        /* do nothing */
    }
    /* TI_COVERAGE_GAP_STOP */
#elif (SPI_CHANNEL_BUFFERS == SPI_EB)
    /* External buffer mode only - all channels are EB */
    if (((uint8)SPI_EB) == chObj->chCfg->channelBufType)
    {
        chObj->curTxBufPtr = chObj->txBufPtr;
        chObj->curRxBufPtr = chObj->rxBufPtr;
    }
#elif (SPI_CHANNEL_BUFFERS == SPI_IB)
    /* Internal buffer mode only - all channels are IB */
    if (((uint8)SPI_IB) == chObj->chCfg->channelBufType)
    {
        chObj->curTxBufPtr = (volatile const uint8 *)&chObj->txIb[0U];
        chObj->curRxBufPtr = (volatile uint8 *)&chObj->rxIb[0U];
    }
#endif
    /* Reset Transmit and receive words to Zero */
    chObj->curTxWords = ((Spi_NumberOfDataType)0U);
    chObj->curRxWords = ((Spi_NumberOfDataType)0U);

    /* Set word-length in bits */
    McalLib_RegMFWriteRaw16(baseAddr + SPI_O_CCR, SPI_CCR_SPICHAR_M, SPI_CCR_SPICHAR_S,
                            (uint16)chObj->chCfg->dataWidth - 1U);

    return;
}

#if (SPI_DMA_SUPPORTED == STD_ON)
FUNC(Std_ReturnType, SPI_CODE)
Spi_DmaConfigTxChannel(P2VAR(Spi_HwUnitObjType, AUTOMATIC, SPI_CODE) hwUnitObj,
                       P2CONST(Spi_ChannelObjType, AUTOMATIC, SPI_CODE) chObj)
{
    VAR(Cdd_Dma_ChannelParamsType, AUTOMATIC) chParams;
    VAR(Cdd_Dma_TransferParamsType, AUTOMATIC) xferParams;
    VAR(uint32, AUTOMATIC) txBufRegAddr;
    VAR(uint32, AUTOMATIC) txSrcAddr;
    VAR(sint16, AUTOMATIC) srcStep;
    VAR(uint16, AUTOMATIC) burstSizeBytes;
    VAR(uint32, AUTOMATIC) transferSizeWords;
    VAR(Std_ReturnType, AUTOMATIC) retVal = (Std_ReturnType)E_OK;

    retVal |= Cdd_Dma_ClearPeripheralEventTrigger(hwUnitObj->hwUnitCfg->dmaTxChannelId);

    /* DataSize / WrDataSize = 16 bits:RTDMA access to SPI data registers are limited to 16-bit reads and writes. */
    chParams.DataSize   = CDD_DMA_CHANNEL_DATASIZE_MODE_16;
    chParams.WrDataSize = CDD_DMA_CHANNEL_WR_DATASIZE_MODE_16;
    txBufRegAddr        = hwUnitObj->baseAddr + SPI_O_TXBUF;
    /* BurstSize = 2 bytes: DMA is used only in 16-bit mode, so the SPI data register access is 16 bits = 2 bytes.
     * The number of bytes to transfer is configured via TransferSize. */
    burstSizeBytes    = ((uint16)2U);
    transferSizeWords = (uint32)chObj->numWordsTxRx;

    if (NULL_PTR != chObj->curTxBufPtr)
    {
        /* DMA reads consecutive words from the user-provided TX buffer */
        txSrcAddr = (uint32)(chObj->curTxBufPtr);
        srcStep   = ((sint16)2);
    }
    else
    {
        /* NULL TX pointer provided. Load the scratch word with the configured default TX
         * data and have the DMA repeatedly read this single word */
        hwUnitObj->scratchTxWord = (uint16)chObj->chCfg->defaultTxData;
        txSrcAddr                = (uint32)(&hwUnitObj->scratchTxWord);
        srcStep                  = ((sint16)0);
    }

    /* OneShotMode disabled: transfer 2 bytes per trigger, not all at once.
     * The SPI trigger stays active while FIFO level conditions are met. */
    chParams.OneShotMode = CDD_DMA_ONESHOT_MODE_DISABLED;
    /* ContinuousMode disabled: DMA should stop once TransferSize words have been transferred. */
    chParams.ContinuousMode            = CDD_DMA_CONTINUOUS_MODE_DISABLED;
    chParams.ChannelIntEnable          = CDD_DMA_CHANNEL_INTERRUPT_DISABLED;
    chParams.ChIntMode                 = CDD_DMA_INT_END_OF_TRANSFER;
    chParams.OverflowIntEnable         = CDD_DMA_OVERFLOW_INTERRUPT_DISABLED;
    chParams.PeripheralEvntTrigEnable  = CDD_DMA_PERI_EVT_TRIG_ENABLED;
    chParams.PeripheralEventTrigSrc    = hwUnitObj->hwUnitCfg->dmaTxPeriEvtTriggerSrc;
    retVal                            |= Cdd_Dma_SetChannelProperties(hwUnitObj->hwUnitCfg->dmaTxChannelId, chParams);

    xferParams.TransferSizeProperties.BurstSize    = burstSizeBytes;
    xferParams.TransferSizeProperties.TransferSize = transferSizeWords;
    xferParams.SrcStepSize.SrcBurstStep            = srcStep;
    xferParams.SrcStepSize.SrcTransferStep         = srcStep;
    xferParams.DestStepSize.DestBurstStep          = ((sint16)0);
    xferParams.DestStepSize.DestTransferStep       = ((sint16)0);
    xferParams.SrcAddress                          = txSrcAddr;
    xferParams.DestAddress                         = txBufRegAddr;
    xferParams.SrcWrapProperties.SrcWrapSize       = SPI_DMA_WRAP_SIZE_MAX;
    xferParams.SrcWrapProperties.SrcWrapStep       = ((sint16)0);
    xferParams.SrcWrapProperties.SrcBegAddress     = txSrcAddr;
    xferParams.DestWrapProperties.DestWrapSize     = SPI_DMA_WRAP_SIZE_MAX;
    xferParams.DestWrapProperties.DestWrapStep     = ((sint16)0);
    xferParams.DestWrapProperties.DestBegAddress   = txBufRegAddr;
    retVal |= Cdd_Dma_SetTransferProperties(hwUnitObj->hwUnitCfg->dmaTxChannelId, xferParams);

    return retVal;
}

FUNC(Std_ReturnType, SPI_CODE)
Spi_DmaConfigRxChannel(P2VAR(Spi_HwUnitObjType, AUTOMATIC, SPI_CODE) hwUnitObj,
                       P2CONST(Spi_ChannelObjType, AUTOMATIC, SPI_CODE) chObj)
{
    VAR(Cdd_Dma_ChannelParamsType, AUTOMATIC) chParams;
    VAR(Cdd_Dma_TransferParamsType, AUTOMATIC) xferParams;
    VAR(uint32, AUTOMATIC) rxBufRegAddr;
    VAR(uint32, AUTOMATIC) rxDestAddr;
    VAR(sint16, AUTOMATIC) destStep;
    VAR(uint16, AUTOMATIC) burstSizeBytes;
    VAR(uint32, AUTOMATIC) transferSizeWords;
    VAR(Std_ReturnType, AUTOMATIC) retVal = (Std_ReturnType)E_OK;

    retVal |= Cdd_Dma_ClearPeripheralEventTrigger(hwUnitObj->hwUnitCfg->dmaRxChannelId);

    /* DataSize / WrDataSize = 16 bits: RTDMA access to SPI data registers are limited to 16-bit reads and writes. */
    chParams.DataSize   = CDD_DMA_CHANNEL_DATASIZE_MODE_16;
    chParams.WrDataSize = CDD_DMA_CHANNEL_WR_DATASIZE_MODE_16;
    rxBufRegAddr        = hwUnitObj->baseAddr + SPI_O_RXBUF;
    /* BurstSize = 2 bytes: DMA is used only in 16-bit mode, so the SPI data
     * register access is 16 bits = 2 bytes. The number of bytes to transfer is
     * configured via TransferSize. */
    burstSizeBytes    = ((uint16)2U);
    transferSizeWords = (uint32)chObj->numWordsTxRx;

    if (NULL_PTR != chObj->curRxBufPtr)
    {
        /* DMA writes consecutive words into the user-provided RX buffer */
        rxDestAddr = (uint32)(chObj->curRxBufPtr);
        destStep   = ((sint16)2);
    }
    else
    {
        /* NULL RX pointer provided. Have the DMA repeatedly overwrite the scratch word */
        rxDestAddr = (uint32)(&hwUnitObj->scratchRxWord);
        destStep   = ((sint16)0);
    }

    /* OneShotMode disabled: transfer 2 bytes per trigger, not all at once.
     * The SPI trigger stays active while FIFO level conditions are met. */
    chParams.OneShotMode = CDD_DMA_ONESHOT_MODE_DISABLED;
    /* ContinuousMode disabled: DMA should stop once TransferSize words have
     * been transferred. */
    chParams.ContinuousMode            = CDD_DMA_CONTINUOUS_MODE_DISABLED;
    chParams.ChannelIntEnable          = CDD_DMA_CHANNEL_INTERRUPT_ENABLED;
    chParams.ChIntMode                 = CDD_DMA_INT_END_OF_TRANSFER;
    chParams.OverflowIntEnable         = CDD_DMA_OVERFLOW_INTERRUPT_DISABLED;
    chParams.PeripheralEvntTrigEnable  = CDD_DMA_PERI_EVT_TRIG_ENABLED;
    chParams.PeripheralEventTrigSrc    = hwUnitObj->hwUnitCfg->dmaRxPeriEvtTriggerSrc;
    retVal                            |= Cdd_Dma_SetChannelProperties(hwUnitObj->hwUnitCfg->dmaRxChannelId, chParams);

    xferParams.TransferSizeProperties.BurstSize    = burstSizeBytes;
    xferParams.TransferSizeProperties.TransferSize = transferSizeWords;
    xferParams.SrcStepSize.SrcBurstStep            = ((sint16)0);
    xferParams.SrcStepSize.SrcTransferStep         = ((sint16)0);
    xferParams.DestStepSize.DestBurstStep          = destStep;
    xferParams.DestStepSize.DestTransferStep       = destStep;
    xferParams.SrcAddress                          = rxBufRegAddr;
    xferParams.DestAddress                         = rxDestAddr;
    xferParams.SrcWrapProperties.SrcWrapSize       = SPI_DMA_WRAP_SIZE_MAX;
    xferParams.SrcWrapProperties.SrcWrapStep       = ((sint16)0);
    xferParams.SrcWrapProperties.SrcBegAddress     = rxBufRegAddr;
    xferParams.DestWrapProperties.DestWrapSize     = SPI_DMA_WRAP_SIZE_MAX;
    xferParams.DestWrapProperties.DestWrapStep     = ((sint16)0);
    xferParams.DestWrapProperties.DestBegAddress   = rxDestAddr;
    retVal |= Cdd_Dma_SetTransferProperties(hwUnitObj->hwUnitCfg->dmaRxChannelId, xferParams);

    return retVal;
}

FUNC(void, SPI_CODE)
Spi_DmaStartChannelTransfer(P2VAR(Spi_HwUnitObjType, AUTOMATIC, SPI_CODE) hwUnitObj,
                            P2VAR(Spi_ChannelObjType, AUTOMATIC, SPI_CODE) chObj)
{
    VAR(Std_ReturnType, AUTOMATIC) retVal = (Std_ReturnType)E_OK;

    /* Configure both channels first. If either configuration fails, do not
     * attempt to start any channel. */
    retVal |= Spi_DmaConfigRxChannel(hwUnitObj, chObj);
    retVal |= Spi_DmaConfigTxChannel(hwUnitObj, chObj);

    if ((Std_ReturnType)E_OK == retVal)
    {
        /* Set dmaActive before starting the channels: a short transfer can complete before the start call returns,
         * and the completion notification is ignored while dmaActive is FALSE. */
        hwUnitObj->dmaActive = (boolean)TRUE;

        /* Start RX first so the receiver is armed before any data can arrive */
        retVal = Cdd_Dma_StartChannelTransfer(hwUnitObj->hwUnitCfg->dmaRxChannelId);

        if ((Std_ReturnType)E_OK == retVal)
        {
            retVal = Cdd_Dma_StartChannelTransfer(hwUnitObj->hwUnitCfg->dmaTxChannelId);

            if ((Std_ReturnType)E_OK != retVal)
            {
                /* RX channel was successfully armed but TX failed to start.
                 * Stop RX so it is not left waiting for data that will never
                 * arrive, avoiding an asymmetric armed state. */
                (void)Cdd_Dma_StopChannelTransfer(hwUnitObj->hwUnitCfg->dmaRxChannelId);
            }
        }

        if ((Std_ReturnType)E_OK != retVal)
        {
            /* DMA failed to start */
            hwUnitObj->dmaActive = (boolean)FALSE;
        }
    }

    return;
}

FUNC(void, SPI_CODE) Spi_DmaRxChannelCompleteNotify(VAR(uint8, AUTOMATIC) Channel_Index)
{
    P2VAR(Spi_HwUnitObjType, AUTOMATIC, SPI_CODE) hwUnitObj = NULL_PTR;
    P2VAR(Spi_JobObjType, AUTOMATIC, SPI_CODE) jobObj;
    P2VAR(Spi_ChannelObjType, AUTOMATIC, SPI_CODE) chObj;
    VAR(Spi_ChannelType, AUTOMATIC) chId;
    VAR(Spi_HWUnitType, AUTOMATIC) ownerId;
    VAR(uint16, AUTOMATIC) rxFifoStatus;
    VAR(Cdd_Dma_ChannelStatus, AUTOMATIC) rxDmaStatus;
    VAR(Cdd_Dma_ChannelStatus, AUTOMATIC) txDmaStatus;
    VAR(Spi_JobResultType, AUTOMATIC) jobResult = SPI_JOB_OK;

    /* Find the HW unit owning this RX DMA channel. Ignore the notification unless that unit uses the channel as its RX
     * channel and has a DMA phase active (dmaActive). */
    ownerId = Spi_DmaChOwner[Channel_Index];
    /* A free channel has no owner. Skip the lookup, since Spi_GetHwUnitObj() reports a DET error for an unknown
     * HW unit ID. For an owned channel the lookup always succeeds, as the owner ID is a configured HW unit ID. */
    if (SPI_DMA_OWNER_NONE != ownerId)
    {
        hwUnitObj = Spi_GetHwUnitObj(ownerId, Spi_DriverObjPtr);
        if ((NULL_PTR != hwUnitObj) &&
            ((hwUnitObj->hwUnitCfg->dmaRxChannelId != Channel_Index) || ((boolean)TRUE != hwUnitObj->dmaActive)))
        {
            hwUnitObj = NULL_PTR;
        }
    }

    if ((NULL_PTR != hwUnitObj) && (NULL_PTR != hwUnitObj->curJobObj))
    {
        /* The DMA phase of this channel transfer is over */
        hwUnitObj->dmaActive = (boolean)FALSE;

        /* Disable peripheral event triggers for both DMA channels */
        (void)Cdd_Dma_DisablePeripheralEventTrigger(hwUnitObj->hwUnitCfg->dmaRxChannelId);
        (void)Cdd_Dma_DisablePeripheralEventTrigger(hwUnitObj->hwUnitCfg->dmaTxChannelId);

        jobObj = hwUnitObj->curJobObj;
        chId   = jobObj->jobCfg->channelList[jobObj->curChIdx];
        chObj  = (Spi_ChannelObjType *)Spi_GetCurrChannelObj(chId);

        /* Check for an SPI RX FIFO overflow (SPI HW could not keep up with the
         * RTDMA RX channel servicing the FIFO). This condition is a genuine
         * data-loss error, since the FIFO had to discard data that could not
         * be read out in time. */
        rxFifoStatus = McalLib_RegReadRaw16(hwUnitObj->baseAddr + SPI_O_FFRX);
        Cdd_Dma_GetChannelStatus(hwUnitObj->hwUnitCfg->dmaRxChannelId, &rxDmaStatus);
        Cdd_Dma_GetChannelStatus(hwUnitObj->hwUnitCfg->dmaTxChannelId, &txDmaStatus);

        /* A DMA-channel-level overflow does not by itself imply data loss for SPI. The SPI peripheral trigger stays
         * activated as long as the FIFO threshold condition is not met, so it keeps generating triggers; missing one of
         * those redundant trigger pulses is harmless. Such overflows are therefore only cleared here and do not fail
         * the job. */

        if (CDD_DMA_OVERFLOW_DETECTED == rxDmaStatus.OverflowStatus)
        {
            (void)Cdd_Dma_ClearErrorFlag(hwUnitObj->hwUnitCfg->dmaRxChannelId);
        }
        if (CDD_DMA_OVERFLOW_DETECTED == txDmaStatus.OverflowStatus)
        {
            (void)Cdd_Dma_ClearErrorFlag(hwUnitObj->hwUnitCfg->dmaTxChannelId);
        }

        if (SPI_FFRX_RXFFOVF == (rxFifoStatus & SPI_FFRX_RXFFOVF))
        {
            /* Since there is an overrun/overflow of the SPI RX FIFO, data has
             * actually been lost, so mark the job as failed */
            jobResult = SPI_JOB_FAILED;
#if (SPI_E_HARDWARE_ERROR != SPI_DEM_NO_EVENT)
            /* Report HW error to DEM */
            hwUnitObj->hwUnitDemState = (Std_ReturnType)E_NOT_OK;
            Dem_SetEventStatus(SPI_E_HARDWARE_ERROR, DEM_EVENT_STATUS_FAILED);
#endif
            /* Clear the SPI RX FIFO overflow flag */
            McalLib_RegBitSet16(hwUnitObj->baseAddr + SPI_O_FFRX, SPI_FFRX_RXFFOVFCLR);
        }
#if (SPI_E_HARDWARE_ERROR != SPI_DEM_NO_EVENT)
        else
        {
            /* Report HW error passed to DEM */
            if (hwUnitObj->hwUnitDemState == (Std_ReturnType)E_NOT_OK)
            {
                hwUnitObj->hwUnitDemState = (Std_ReturnType)E_OK;
                Dem_SetEventStatus(SPI_E_HARDWARE_ERROR, DEM_EVENT_STATUS_PASSED);
            }
        }
#endif

        if (SPI_JOB_OK == jobResult)
        {
            chObj->curTxWords = chObj->numWordsTxRx;
            chObj->curRxWords = chObj->numWordsTxRx;
        }
        else
        {
            chObj->curTxWords = ((Spi_NumberOfDataType)0U);
            chObj->curRxWords = ((Spi_NumberOfDataType)0U);
        }

        Spi_ProcessChCompletion(hwUnitObj, jobResult, Spi_DriverObjPtr);
    }
    return;
}

FUNC(void, SPI_CODE) Spi_DmaChannelInit(void)
{
    VAR(uint32, AUTOMATIC) idx;

    for (idx = ((uint32)0U); idx < (uint32)CDD_DMA_CHANNEL_COUNT; idx++)
    {
        Spi_DmaChRefCnt[idx] = ((uint8)0U);
        Spi_DmaChOwner[idx]  = SPI_DMA_OWNER_NONE;
    }

    return;
}

static FUNC(Std_ReturnType, SPI_CODE)
    Spi_DmaChannelTake(VAR(uint8, AUTOMATIC) chId, VAR(Spi_HWUnitType, AUTOMATIC) ownerId)
{
    VAR(Std_ReturnType, AUTOMATIC) retVal = (Std_ReturnType)E_NOT_OK;

    if ((((uint8)0U) == Spi_DmaChRefCnt[chId]) || (ownerId == Spi_DmaChOwner[chId]))
    {
        /* Channel is free, or already held by the same HW unit: same-HW-unit sequences are serialized by that
         * unit's own job queue, so they may share the channel by reference count. */
        Spi_DmaChOwner[chId] = ownerId;
        Spi_DmaChRefCnt[chId]++;
        retVal = (Std_ReturnType)E_OK;
    }

    return retVal;
}

static FUNC(void, SPI_CODE) Spi_DmaChannelGive(VAR(uint8, AUTOMATIC) chId)
{
    if (((uint8)0U) < Spi_DmaChRefCnt[chId])
    {
        Spi_DmaChRefCnt[chId]--;
        if (((uint8)0U) == Spi_DmaChRefCnt[chId])
        {
            Spi_DmaChOwner[chId] = SPI_DMA_OWNER_NONE;
        }
    }

    return;
}

static FUNC(void, SPI_CODE)
    Spi_DmaSeqReleaseJobs(P2VAR(Spi_DriverObjType, AUTOMATIC, SPI_CODE) drvObj,
                          P2CONST(Spi_SeqObjType, AUTOMATIC, SPI_CODE) seqObj, VAR(uint32, AUTOMATIC) numJobs)
{
    VAR(uint32, AUTOMATIC) jobIdx;
    P2CONST(Spi_JobObjType, AUTOMATIC, SPI_CODE) jobObj;

    for (jobIdx = ((uint32)0U); jobIdx < numJobs; jobIdx++)
    {
        jobObj = &(drvObj->jobObj[seqObj->seqCfg->jobList[jobIdx]]);

        if ((boolean)TRUE == jobObj->jobCfg->jobDmaEnable)
        {
            Spi_DmaChannelGive(jobObj->hwUnitObj->hwUnitCfg->dmaTxChannelId);
            Spi_DmaChannelGive(jobObj->hwUnitObj->hwUnitCfg->dmaRxChannelId);
        }
    }

    return;
}

FUNC(Std_ReturnType, SPI_CODE)
Spi_DmaSeqAcquire(P2VAR(Spi_DriverObjType, AUTOMATIC, SPI_CODE) drvObj,
                  P2VAR(Spi_SeqObjType, AUTOMATIC, SPI_CODE) seqObj)
{
    VAR(Std_ReturnType, AUTOMATIC) retVal = (Std_ReturnType)E_OK;
    VAR(uint32, AUTOMATIC) jobIdx;
    VAR(Spi_HWUnitType, AUTOMATIC) ownerId;
    P2VAR(Spi_JobObjType, AUTOMATIC, SPI_CODE) jobObj;

    for (jobIdx = ((uint32)0U); jobIdx < seqObj->seqCfg->jobPerSeq; jobIdx++)
    {
        jobObj = &(drvObj->jobObj[seqObj->seqCfg->jobList[jobIdx]]);

        if ((boolean)TRUE == jobObj->jobCfg->jobDmaEnable)
        {
            ownerId = jobObj->hwUnitObj->hwUnitCfg->hwUnitId;

            retVal = Spi_DmaChannelTake(jobObj->hwUnitObj->hwUnitCfg->dmaTxChannelId, ownerId);
            if ((Std_ReturnType)E_OK == retVal)
            {
                retVal = Spi_DmaChannelTake(jobObj->hwUnitObj->hwUnitCfg->dmaRxChannelId, ownerId);
                if ((Std_ReturnType)E_NOT_OK == retVal)
                {
                    /* Rx channel is held by another HW unit: give back the Tx channel taken for this job */
                    Spi_DmaChannelGive(jobObj->hwUnitObj->hwUnitCfg->dmaTxChannelId);
                }
            }

            if ((Std_ReturnType)E_NOT_OK == retVal)
            {
                /* Conflict with another HW unit, undo the reservations of the jobs handled so far. */
                Spi_DmaSeqReleaseJobs(drvObj, seqObj, jobIdx);
                break;
            }
        }
    }

    return retVal;
}

FUNC(void, SPI_CODE)
Spi_DmaSeqRelease(P2VAR(Spi_DriverObjType, AUTOMATIC, SPI_CODE) drvObj,
                  P2VAR(Spi_SeqObjType, AUTOMATIC, SPI_CODE) seqObj)
{
    Spi_DmaSeqReleaseJobs(drvObj, seqObj, seqObj->seqCfg->jobPerSeq);

    return;
}
#endif /* (SPI_DMA_SUPPORTED == STD_ON) */

/* Design : MCAL-24865, MCAL-24862, MCAL-28330 */
static FUNC(void, SPI_CODE)
    Spi_Start(P2CONST(Spi_HwUnitObjType, AUTOMATIC, SPI_CODE) hwUnitObj,
              P2CONST(Spi_JobObjType, AUTOMATIC, SPI_CODE) jobObj, P2VAR(Spi_ChannelObjType, AUTOMATIC, SPI_CODE) chObj,
              VAR(uint32, AUTOMATIC) isIntrMode, VAR(uint32, AUTOMATIC) isSyncTransmit)
{
    VAR(uint32, AUTOMATIC) baseAddr;
    VAR(uint16, AUTOMATIC) txIntrStatus;

#if (SPI_DMA_SUPPORTED == STD_OFF)
    /* isSyncTransmit is only consulted by the DMA-selection branch below, which is compiled
     * out entirely when SPI_DMA_SUPPORTED == STD_OFF. Suppress the resulting unused-parameter
     * warning here; the parameter is genuinely used when SPI_DMA_SUPPORTED == STD_ON. */
    (void)isSyncTransmit;
#endif /* (SPI_DMA_SUPPORTED == STD_OFF) */

    baseAddr = hwUnitObj->baseAddr;

    /*clear all interrupt flags*/
    Spi_ClearAllInterruptFlags(baseAddr);

    /*Reset the SPI transmit and receive channels*/
    McalLib_RegBitClear16(hwUnitObj->baseAddr + SPI_O_FFTX, SPI_FFTX_SPIRST);
    McalLib_RegBitSet16(hwUnitObj->baseAddr + SPI_O_FFTX, SPI_FFTX_SPIRST);

    /*Reset TxFIFO*/
    McalLib_RegBitClear16(hwUnitObj->baseAddr + SPI_O_FFTX, SPI_FFTX_TXFIFO);
    McalLib_RegBitSet16(hwUnitObj->baseAddr + SPI_O_FFTX, SPI_FFTX_TXFIFO);

    /*Reset RxFIFO*/
    McalLib_RegBitClear16(hwUnitObj->baseAddr + SPI_O_FFRX, SPI_FFRX_RXFIFORESET);
    McalLib_RegBitSet16(hwUnitObj->baseAddr + SPI_O_FFRX, SPI_FFRX_RXFIFORESET);

    McalLib_RegBitSet16(hwUnitObj->baseAddr + SPI_O_CCR, SPI_CCR_SPISWRESET);

    if ((chObj->numWordsTxRx > chObj->curTxWords))
    {
#if (STD_ON == SPI_CS_VIA_GPIO)
        /* Enable chip select if it is GPIO*/
        if (CS_VIA_GPIO == jobObj->jobCfg->csSelect)
        {
            /*Set Chip select*/
            Spi_ConfigGpioChipSelect(jobObj, TRUE);
        }
#endif
#if (SPI_DMA_SUPPORTED == STD_ON)
        if ((((uint32)FALSE) == isIntrMode) || ((boolean)TRUE == jobObj->jobCfg->jobDmaEnable))
#else
        if (((uint32)FALSE) == isIntrMode)
#endif /* (SPI_DMA_SUPPORTED == STD_ON) */
        {
            /*Disable interrupts */
            Spi_DisableInterrupt(baseAddr, hwUnitObj->hwUnitCfg->fifoModeEnable);
        }
        else
        {
            Spi_EnableInterrupt(baseAddr, hwUnitObj->hwUnitCfg->fifoModeEnable);
        }

        if ((boolean)TRUE == hwUnitObj->hwUnitCfg->fifoModeEnable)
        {
#if (SPI_DMA_SUPPORTED == STD_ON)
            if (((boolean)TRUE == jobObj->jobCfg->jobDmaEnable) && (((uint32)FALSE) == isSyncTransmit))
            {
                /* SPI peripheral asserts its DMA peripheral-event-trigger whenever at least one TX FIFO slot is
                 * free */
                McalLib_RegMFWriteRaw16(baseAddr + SPI_O_FFTX, SPI_FFTX_TXFFIL_M, SPI_FFTX_TXFFIL_S,
                                        (uint16)SPI_FIFO_DMA_TX_INTERRUPT_LEVEL);

                /* SPI peripheral asserts its DMA peripheral-event-trigger whenever at least one RX FIFO slot is
                 * full */
                McalLib_RegMFWriteRaw16(baseAddr + SPI_O_FFRX, SPI_FFRX_RXFFIL_M, SPI_FFRX_RXFFIL_S,
                                        ((uint16)SPI_FIFO_DMA_RX_INTERRUPT_LEVEL));

                /* Offload TX/RX FIFO register accesses to DMA instead of the software
                 * Spi_PrivProcessTxEvent()/Spi_WriteTxBufferNonFifo() path */
                Spi_DmaStartChannelTransfer((Spi_HwUnitObjType *)hwUnitObj, chObj);
            }
            else
#endif /* (SPI_DMA_SUPPORTED == STD_ON) */
            {
                /* Program the configured TX FIFO interrupt level */
                McalLib_RegMFWriteRaw16(baseAddr + SPI_O_FFTX, SPI_FFTX_TXFFIL_M, SPI_FFTX_TXFFIL_S,
                                        (uint16)SPI_FIFO_TX_INTERRUPT_LEVEL);
                txIntrStatus = McalLib_RegReadRaw16(baseAddr + SPI_O_FFTX);
                if (chObj->numWordsTxRx <= SPI_FIFO_RX_INTERRUPT_LEVEL)
                {
                    McalLib_RegMFWriteRaw16(baseAddr + SPI_O_FFRX, SPI_FFRX_RXFFIL_M, SPI_FFRX_RXFFIL_S,
                                            chObj->numWordsTxRx);
                }
                else
                {
                    McalLib_RegMFWriteRaw16(baseAddr + SPI_O_FFRX, SPI_FFRX_RXFFIL_M, SPI_FFRX_RXFFIL_S,
                                            SPI_FIFO_RX_INTERRUPT_LEVEL);
                }
                /* Transmit next words */
                Spi_PrivProcessTxEvent(baseAddr, chObj, txIntrStatus);
            }
        }
        else
        {
            Spi_WriteTxBufferNonFifo(chObj, baseAddr);
        }
    }
    return;
}
/* Design: MCAL-28331 */
static FUNC(void, SPI_CODE) Spi_StartNextChannel(P2CONST(Spi_HwUnitObjType, AUTOMATIC, SPI_CODE) hwUnitObj,
                                                 P2VAR(Spi_ChannelObjType, AUTOMATIC, SPI_CODE) chObj,
                                                 P2VAR(Spi_DriverObjType, AUTOMATIC, SPI_CODE) Spi_DrvObj)
{
    VAR(uint32, AUTOMATIC) baseAddr;
    VAR(uint16, AUTOMATIC) txIntrStatus;
    baseAddr = hwUnitObj->baseAddr;

    /*clear all interrupt flags*/
    Spi_ClearAllInterruptFlags(baseAddr);

    /*Reset the SPI transmit and receive channels*/
    McalLib_RegBitClear16(hwUnitObj->baseAddr + SPI_O_FFTX, SPI_FFTX_SPIRST);
    McalLib_RegBitSet16(hwUnitObj->baseAddr + SPI_O_FFTX, SPI_FFTX_SPIRST);

    /*Reset TxFIFO*/
    McalLib_RegBitClear16(hwUnitObj->baseAddr + SPI_O_FFTX, SPI_FFTX_TXFIFO);
    McalLib_RegBitSet16(hwUnitObj->baseAddr + SPI_O_FFTX, SPI_FFTX_TXFIFO);

    /* Reset RxFIFO*/
    McalLib_RegBitClear16(hwUnitObj->baseAddr + SPI_O_FFRX, SPI_FFRX_RXFIFORESET);
    McalLib_RegBitSet16(hwUnitObj->baseAddr + SPI_O_FFRX, SPI_FFRX_RXFIFORESET);

    McalLib_RegBitSet16(hwUnitObj->baseAddr + SPI_O_CCR, SPI_CCR_SPISWRESET);

    if ((boolean)TRUE == hwUnitObj->hwUnitCfg->fifoModeEnable)
    {
        if (chObj->numWordsTxRx > chObj->curTxWords)
        {
#if (SPI_DMA_SUPPORTED == STD_ON)
            if ((boolean)TRUE == hwUnitObj->curJobObj->jobCfg->jobDmaEnable)
            {
                /*Disable interrupts */
                Spi_DisableInterrupt(baseAddr, hwUnitObj->hwUnitCfg->fifoModeEnable);
                /* SPI peripheral asserts its DMA peripheral-event-trigger whenever at least one TX FIFO slot is
                 * free */
                McalLib_RegMFWriteRaw16(baseAddr + SPI_O_FFTX, SPI_FFTX_TXFFIL_M, SPI_FFTX_TXFFIL_S,
                                        (uint16)SPI_FIFO_DMA_TX_INTERRUPT_LEVEL);
                /* SPI peripheral asserts its DMA peripheral-event-trigger whenever at least one RX FIFO slot is
                 * full */
                McalLib_RegMFWriteRaw16(baseAddr + SPI_O_FFRX, SPI_FFRX_RXFFIL_M, SPI_FFRX_RXFFIL_S,
                                        ((uint16)SPI_FIFO_DMA_RX_INTERRUPT_LEVEL));

                /* Offload TX/RX FIFO register accesses to DMA instead of the software
                 * Spi_PrivProcessTxEvent()/Spi_WriteTxBufferNonFifo() path */
                Spi_DmaStartChannelTransfer((Spi_HwUnitObjType *)hwUnitObj, chObj);
            }
            else
#endif /* (SPI_DMA_SUPPORTED == STD_ON) */
            {
                /* Program the configured TX FIFO interrupt level */
                McalLib_RegMFWriteRaw16(baseAddr + SPI_O_FFTX, SPI_FFTX_TXFFIL_M, SPI_FFTX_TXFFIL_S,
                                        (uint16)SPI_FIFO_TX_INTERRUPT_LEVEL);

                if (chObj->numWordsTxRx <= SPI_FIFO_RX_INTERRUPT_LEVEL)
                {
                    McalLib_RegMFWriteRaw16(baseAddr + SPI_O_FFRX, SPI_FFRX_RXFFIL_M, SPI_FFRX_RXFFIL_S,
                                            chObj->numWordsTxRx);
                }
                else
                {
                    McalLib_RegMFWriteRaw16(baseAddr + SPI_O_FFRX, SPI_FFRX_RXFFIL_M, SPI_FFRX_RXFFIL_S,
                                            SPI_FIFO_RX_INTERRUPT_LEVEL);
                }

                /*Enable FIFO Interrupt if configured */
                if (SPI_INTERRUPT_MODE == Spi_DrvObj->asyncMode)
                {
                    McalLib_RegBitSet16(baseAddr + SPI_O_FFTX, SPI_FFTX_TXFFIENA);
                }

                txIntrStatus = McalLib_RegReadRaw16(baseAddr + SPI_O_FFTX);
                Spi_PrivProcessTxEvent(baseAddr, chObj, txIntrStatus);
            }
        }
    }
    else
    {
        if (chObj->numWordsTxRx > chObj->curTxWords)
        {
            Spi_WriteTxBufferNonFifo(chObj, baseAddr);
        }
    }
    return;
}

/* Design: MCAL-28335 */
static FUNC(void, SPI_CODE) Spi_ScheduleAllJobsSyncTransmit(P2VAR(Spi_DriverObjType, AUTOMATIC, SPI_CODE) Spi_DrvObj,
                                                            P2VAR(Spi_SeqObjType, AUTOMATIC, SPI_CODE) seqObj)
{
    VAR(uint32, AUTOMATIC) index;
    P2VAR(Spi_JobObjType, AUTOMATIC, SPI_CODE) jobObj;
    VAR(Spi_JobType, AUTOMATIC) jobId;

    /* Set state of all jobs in sequence to queued */
    for (index = ((uint32)0U); index < seqObj->seqCfg->jobPerSeq; index++)
    {
        jobId  = seqObj->seqCfg->jobList[index];
        jobObj = &(Spi_DrvObj->jobObj[jobId]);
        /* Queue the job to the hardware queue */
        jobObj->seqObj = seqObj;
        /* Set the states */
        jobObj->jobResult = SPI_JOB_QUEUED;
    }

    for (index = ((uint32)0U); index < seqObj->seqCfg->jobPerSeq; index++)
    {
        jobId  = seqObj->seqCfg->jobList[index];
        jobObj = &(Spi_DrvObj->jobObj[jobId]);
        /* Queue the job to the hardware queue */
        jobObj->seqObj = seqObj;
        Spi_ScheduleAllJobsSyncTransmitPriv(seqObj, jobObj);
    }

    return;
}
/* Design: MCAL-28336 */
static FUNC(Spi_JobResultType, SPI_CODE) Spi_TransferJob(P2VAR(Spi_HwUnitObjType, AUTOMATIC, SPI_CODE) hwUnitObj,
                                                         P2VAR(Spi_JobObjType, AUTOMATIC, SPI_CODE) jobObj)
{
    VAR(uint32, AUTOMATIC) index;
    VAR(Spi_ChannelType, AUTOMATIC) chId;
    P2VAR(Spi_ChannelObjType, AUTOMATIC, SPI_CODE) chObj;
    VAR(Spi_JobResultType, AUTOMATIC) jobResult = SPI_JOB_PENDING;
    VAR(uint64, AUTOMATIC) startCount           = 0U;
    VAR(uint64, AUTOMATIC) elapsedCount         = 0U;

    /* Configure the hardware if previously configured job ID is
     * different */
    if (hwUnitObj->curConfiguredJobId != jobObj->jobCfg->jobId)
    {
        Spi_ConfigJob(hwUnitObj, jobObj);
        hwUnitObj->curConfiguredJobId = jobObj->jobCfg->jobId;
    }
    /* Transfer all the channels */
    for (index = ((uint32)0U); index < jobObj->jobCfg->channelPerJob; index++)
    {
        chId  = jobObj->jobCfg->channelList[jobObj->curChIdx];
        chObj = (Spi_ChannelObjType *)Spi_GetCurrChannelObj(chId);

        /* Configure and start the channel */
        Spi_ConfigChannel(hwUnitObj, chObj);

        Spi_Start(hwUnitObj, jobObj, chObj, (uint32)FALSE, (uint32)TRUE);

        McalLib_GetCounterValue(&startCount);
        /* Busy loop till channel transfer is completed */
        do
        {
            McalLib_GetElapsedValue(&startCount, &elapsedCount);

            if (SPI_CFG_TIMEOUT_CLOCK_CYCLES <= elapsedCount)
            {
                jobResult = SPI_JOB_FAILED;
                (void)Det_ReportRuntimeError(SPI_MODULE_ID, SPI_INSTANCE_ID, SPI_SID_SYNC_TRANSMIT, SPI_E_SEQ_TIMEOUT);
                break;
            }
            else
            {
                jobResult = Spi_ContinueTxRx(hwUnitObj, chObj);
            }
        } while (SPI_JOB_PENDING == jobResult);
        /* check the job status and continue to next channel */
        if (SPI_JOB_FAILED == jobResult)
        {
            break;
        }
        else
        {
            /* Move to next channel */
            jobObj->curChIdx++;
        }
    }

    return (jobResult);
}
/* Design: MCAL-28337 */
static FUNC(void, SPI_CODE)
    Spi_ReadFifo(P2VAR(Spi_ChannelObjType, AUTOMATIC, SPI_CODE) chObj, VAR(uint32, AUTOMATIC) baseAddr,
                 VAR(uint32, AUTOMATIC) numWordsToRead, VAR(uint16, AUTOMATIC) curRxWords)
{
    if (NULL_PTR != chObj->curRxBufPtr)
    {
        if (SPI_8BIT_BUFFER == chObj->bufWidth)
        {
            chObj->curRxBufPtr =
                Spi_FifoRead8(baseAddr, chObj->curRxBufPtr, numWordsToRead, chObj->dataWidthBitMask, curRxWords);
        }
        else
        {
            chObj->curRxBufPtr = (volatile uint8 *)Spi_FifoRead16(baseAddr, (volatile uint16 *)chObj->curRxBufPtr,
                                                                  numWordsToRead, chObj->dataWidthBitMask, curRxWords);
        }
    }
    else
    {
        /* NULL RX pointer provided. Read and discard data */
        Spi_FifoReadDiscard(baseAddr, numWordsToRead);
    }
    chObj->curRxWords += (Spi_NumberOfDataType)numWordsToRead;

    return;
}
/*
 * Design : MCAL-24871, MCAL-24872, MCAL-24873, MCAL-28338
 */

static FUNC(void, SPI_CODE)
    Spi_WriteFifo(P2VAR(Spi_ChannelObjType, AUTOMATIC, SPI_CODE) chObj, VAR(uint32, AUTOMATIC) baseAddr,
                  VAR(uint32, AUTOMATIC) numWordsToWrite, VAR(uint16, AUTOMATIC) curTxWords)
{
    if (NULL_PTR != chObj->curTxBufPtr)
    {
        if (SPI_8BIT_BUFFER == chObj->bufWidth)
        {
            Spi_FifoWrite8(baseAddr, chObj, numWordsToWrite, curTxWords);
        }
        else
        {
            Spi_FifoWrite16(baseAddr, chObj, numWordsToWrite, curTxWords);
        }
    }
    else
    {
        /* NULL TX pointer provided. Use default data */
        Spi_FifoWriteDefault(baseAddr, numWordsToWrite, chObj);
    }
    chObj->curTxWords += (Spi_NumberOfDataType)numWordsToWrite;

    return;
}
/* Design: MCAL-28318 */
LOCAL_INLINE FUNC(void, SPI_CODE)
    Spi_ReadRxBufferNonFifo(P2VAR(Spi_ChannelObjType, AUTOMATIC, SPI_CODE) chObj, VAR(uint32, AUTOMATIC) baseAddr)
{
    volatile P2VAR(uint8, AUTOMATIC, SPI_CODE) rxBufferPtr8;
    volatile P2VAR(uint16, AUTOMATIC, SPI_CODE) rxBufferPtr16;
    volatile VAR(uint16, AUTOMATIC) rxData;
    if (NULL_PTR != chObj->curRxBufPtr)
    {
        if (SPI_8BIT_BUFFER == chObj->bufWidth)
        {
            rxBufferPtr8                     = (volatile uint8 *)chObj->curRxBufPtr;
            rxData                           = McalLib_RegReadRaw16(baseAddr + SPI_O_RXBUF);
            rxData                          &= chObj->dataWidthBitMask; /* Clear unused bits */
            rxBufferPtr8[chObj->curRxWords]  = (uint8)rxData;
        }
        else
        {
            rxBufferPtr16                     = (volatile uint16 *)chObj->curRxBufPtr;
            rxData                            = McalLib_RegReadRaw16(baseAddr + SPI_O_RXBUF);
            rxData                           &= chObj->dataWidthBitMask; /* Clear unused bits */
            rxBufferPtr16[chObj->curRxWords]  = (uint16)rxData;
        }
    }
    else
    {
        /* Read the data from RX Buffer and discard it */
        rxData = McalLib_RegReadRaw16(baseAddr + SPI_O_RXBUF);
        (void)rxData;
    }
    chObj->curRxWords++;
    return;
}

/* Design: MCAL-28319 */
LOCAL_INLINE FUNC(void, SPI_CODE)
    Spi_WriteTxBufferNonFifo(P2VAR(Spi_ChannelObjType, AUTOMATIC, SPI_CODE) chObj, VAR(uint32, AUTOMATIC) baseAddr)
{
    volatile P2CONST(uint8, AUTOMATIC, SPI_CODE) txBufferPtr8;
    volatile P2CONST(uint16, AUTOMATIC, SPI_CODE) txBufferPtr16;
    VAR(uint16, AUTOMATIC) txData;
    if (NULL_PTR != chObj->curTxBufPtr)
    {
        if (SPI_8BIT_BUFFER == chObj->bufWidth)
        {
            txBufferPtr8 = (volatile const uint8 *)chObj->curTxBufPtr;
            txData       = txBufferPtr8[chObj->curTxWords];
            if (chObj->chCfg->transferType == SPI_LSB)
            {
                txData = Spi_ReverseBits(chObj->chCfg->dataWidth, txData);
            }
            McalLib_RegWriteRaw16(baseAddr + SPI_O_TXBUF, (txData << (SPI_MAX_WORD_LENGTH - chObj->chCfg->dataWidth)));
        }
        else
        {
            txBufferPtr16 = (volatile const uint16 *)chObj->curTxBufPtr;
            txData        = txBufferPtr16[chObj->curTxWords];
            if (chObj->chCfg->transferType == SPI_LSB)
            {
                txData = Spi_ReverseBits(chObj->chCfg->dataWidth, txData);
            }
            McalLib_RegWriteRaw16(baseAddr + SPI_O_TXBUF, (txData << (SPI_MAX_WORD_LENGTH - chObj->chCfg->dataWidth)));
        }
    }
    else
    {
        /* NULL TX pointer provided. Use default data */
        txData = chObj->chCfg->defaultTxData;
        if (chObj->chCfg->transferType == SPI_LSB)
        {
            txData = Spi_ReverseBits(chObj->chCfg->dataWidth, txData);
        }
        McalLib_RegWriteRaw16(baseAddr + SPI_O_TXBUF, txData << (SPI_MAX_WORD_LENGTH - chObj->chCfg->dataWidth));
    }
    chObj->curTxWords++;
    return;
}
/*
 * Design : MCAL-24890, MCAL-24934, MCAL-24862, MCAL-24891, MCAL-24936, MCAL-24935, MCAL-28339
 */
static FUNC(Spi_JobResultType, SPI_CODE) Spi_ContinueTxRx(P2VAR(Spi_HwUnitObjType, AUTOMATIC, SPI_CODE) hwUnitObj,
                                                          P2VAR(Spi_ChannelObjType, AUTOMATIC, SPI_CODE) chObj)
{
    VAR(Spi_JobResultType, AUTOMATIC) jobResult = SPI_JOB_PENDING;

    if ((boolean)TRUE == hwUnitObj->hwUnitCfg->fifoModeEnable)
    {
        jobResult = Spi_ContinueTxRxFifoEnabled(hwUnitObj, chObj);
    }
    else
    {
        jobResult = Spi_ContinueTxRxFifoDisable(hwUnitObj, chObj);
    }
    if ((chObj->numWordsTxRx == chObj->curTxWords) && (chObj->numWordsTxRx == chObj->curRxWords))
    {
        jobResult = SPI_JOB_OK;
    }
    return jobResult;
}
/* Design : MCAL-28296 */
FUNC(Std_ReturnType, SPI_CODE)
Spi_StartSeqSync(P2VAR(Spi_DriverObjType, AUTOMATIC, SPI_CODE) drvObj,
                 P2VAR(Spi_SeqObjType, AUTOMATIC, SPI_CODE) seqObj)
{
    VAR(Std_ReturnType, AUTOMATIC) retVal = ((Std_ReturnType)E_NOT_OK);
    {
        /* Set the states */
        seqObj->seqResult      = SPI_SEQ_PENDING;
        seqObj->numJobsPending = seqObj->seqCfg->jobPerSeq;
        Spi_DrvStatus          = SPI_BUSY;

        /* Schedule all the jobs one after another in case of Sync
         *  transfer */
        Spi_ScheduleAllJobsSyncTransmit(drvObj, seqObj);

        /* check if any job has previously failed or cancelled
         * and hence the sequence result is already set. So
         * don't overwrite the sequence status with OK for the
         * subsequent job */
        if (seqObj->seqResult == SPI_SEQ_PENDING)
        {
            seqObj->seqResult = SPI_SEQ_OK;
        }
        /*
         * Check if all hardware is free so that driver can be
         * put in idle state
         */
        Spi_CheckAndSetDrvState(drvObj);
        retVal = (Std_ReturnType)E_OK;
    }

    return (retVal);
}

/* Design: MCAL-24934, MCAL-24900, MCAL-24862, MCAL-24891, MCAL-24936, MCAL-24935 ,MCAL-28297 */
FUNC(void, SPI_CODE) Spi_ProcessRxEvent(VAR(Spi_HWUnitType, AUTOMATIC) hwUnitId)
{
    P2VAR(Spi_HwUnitObjType, AUTOMATIC, SPI_CODE) hwUnitObj = NULL_PTR;
    P2VAR(Spi_JobObjType, AUTOMATIC, SPI_CODE) jobObj;
    VAR(uint32, AUTOMATIC) baseAddr;

    hwUnitObj = Spi_GetHwUnitObj(hwUnitId, Spi_DriverObjPtr);
    if (NULL_PTR != hwUnitObj)
    {
        baseAddr = hwUnitObj->baseAddr;
        /* Get the current job/sequence */
        jobObj = hwUnitObj->curJobObj;
        if (jobObj == NULL_PTR)
        {
            Spi_ClearAllIrqStatus(baseAddr);
        }
        else
        {
            Spi_ProcessRxJobObj(hwUnitObj, jobObj);
        }
    }
    return;
}

/* Design: MCAL-28298 */
FUNC(void, SPI_CODE)
Spi_ProcessChCompletion(P2VAR(Spi_HwUnitObjType, AUTOMATIC, SPI_CODE) hwUnitObj,
                        VAR(Spi_JobResultType, AUTOMATIC) jobResult,
                        P2VAR(Spi_DriverObjType, AUTOMATIC, SPI_CODE) drvObj)
{
    VAR(Spi_ChannelType, AUTOMATIC) chId;
    P2VAR(Spi_ChannelObjType, AUTOMATIC, SPI_CODE) chObj;
    P2VAR(Spi_SeqObjType, AUTOMATIC, SPI_CODE) seqObj;
    P2VAR(Spi_JobObjType, AUTOMATIC, SPI_CODE) jobObj;
    jobObj = hwUnitObj->curJobObj;
    seqObj = jobObj->seqObj;
    /*check if all the channels transfer is completed */
    jobObj->curChIdx++;
    if (SPI_JOB_FAILED == jobResult)
    {
        jobObj->jobResult = jobResult;
        seqObj->seqResult = SPI_SEQ_FAILED;
    }
    if ((jobObj->curChIdx == jobObj->jobCfg->channelPerJob) || (SPI_JOB_FAILED == jobResult))
    {
        Spi_StopJob(hwUnitObj, jobObj);
        Spi_ProcessJobCompletion(hwUnitObj, jobObj, drvObj);
    }
    else
    {
        chId  = jobObj->jobCfg->channelList[jobObj->curChIdx];
        chObj = (Spi_ChannelObjType *)Spi_GetCurrChannelObj(chId);

        Spi_ConfigChannel(hwUnitObj, chObj);
        Spi_StartNextChannel(hwUnitObj, chObj, drvObj);
    }
    return;
}
/*
 * Design : MCAL-24893,  MCAL-24901, MCAL-24902, MCAL-24903, MCAL-24904, MCAL-25098
 * Design : MCAL-24919 , MCAL-24920, MCAL-25092, MCAL-25099, MCAL-24922 ,MCAL-28340
 */
static FUNC(void, SPI_CODE) Spi_ProcessJobCompletion(P2VAR(Spi_HwUnitObjType, AUTOMATIC, SPI_CODE) HwUnitObj,
                                                     P2VAR(Spi_JobObjType, AUTOMATIC, SPI_CODE) JobObj,
                                                     P2VAR(Spi_DriverObjType, AUTOMATIC, SPI_CODE) Spi_DrvObj)
{
    P2VAR(Spi_UtilsNode, AUTOMATIC, SPI_CODE) headNodeObj;
    P2VAR(Spi_SeqObjType, AUTOMATIC, SPI_CODE) seqObj;
    VAR(Spi_SeqEndNotifyType, AUTOMATIC) seqEndNotification = NULL_PTR;
    VAR(Spi_JobEndNotifyType, AUTOMATIC) jobEndNotification = NULL_PTR;
    P2VAR(Spi_HwUnitObjType, AUTOMATIC, SPI_CODE) hwUnitObj;
    P2VAR(Spi_JobObjType, AUTOMATIC, SPI_CODE) jobObj;

    hwUnitObj = HwUnitObj;
    jobObj    = JobObj;

    seqObj = jobObj->seqObj;

    hwUnitObj->curJobObj = NULL_PTR;
    seqObj->numJobsPending--;
    if (jobObj->jobResult == SPI_JOB_PENDING)
    {
        jobObj->jobResult = SPI_JOB_OK;
    }
    jobEndNotification = jobObj->jobCfg->Spi_JobEndNotification;

    /* If the sequence has failed, cancel the remaining queued jobs first so that numJobsPending reflects them
     * before the sequence completion check below (sequence end notification must be invoked for
     * SPI_SEQ_FAILED as well). */
    if (SPI_SEQ_FAILED == seqObj->seqResult)
    {
        Spi_PrivProcessJobCompletion(seqObj, Spi_DrvObj);
    }

    /* Check if sequence is complete */
    if (0U == seqObj->numJobsPending)
    {
        /* check if any job has previously failed or cancelled
         * and hence the sequence result is already set. So
         * don't overwrite the sequence status with OK for the
         * subsequent job */
        if (seqObj->seqResult == SPI_SEQ_PENDING)
        {
            seqObj->seqResult = SPI_SEQ_OK;
        }
        seqEndNotification = seqObj->seqCfg->Spi_SequenceEndNotification;

#if (SPI_DMA_SUPPORTED == STD_ON)
        /* Release the DMA channel reservations of the completed sequence before invoking the sequence end
         * notification below, so that any new sequence started from within the notification callback sees the DMA
         * channels as free. */
        Spi_DmaSeqRelease(Spi_DrvObj, seqObj);
#endif /* (SPI_DMA_SUPPORTED == STD_ON) */
    }
    /* Check if any new job is pending */
    headNodeObj = Spi_UtilsGetHeadNode(&hwUnitObj->jobList);
    if (headNodeObj != NULL_PTR)
    {
        /* Notify Job/Sequence end before scheduling the next job */
        Spi_PrivEndNotification(seqEndNotification, jobEndNotification);

        Spi_JobObjType *nextJobObj;
        /* Some job pending - schedule it */
        nextJobObj = (Spi_JobObjType *)headNodeObj->params.data;
        Spi_UtilsUnLinkNodePri((&(hwUnitObj->jobList)), headNodeObj);

        hwUnitObj->curJobObj    = nextJobObj;
        hwUnitObj->hwUnitResult = SPI_HW_UNIT_PENDING;
        Spi_ScheduleJob(nextJobObj);
    }
    else
    {
        /* No new job scheduled, hardware is free!! */
        hwUnitObj->hwUnitResult = SPI_HW_UNIT_OK;

        /*
         * Check if all hardware is free so that driver can be
         * put in idle state
         */
        Spi_CheckAndSetDrvState(Spi_DrvObj);

        /* Notify Job/Sequence end after driver/HW idle state is finalized */
        Spi_PrivEndNotification(seqEndNotification, jobEndNotification);
    }

    return;
}

/* Design: MCAL-28341 */
static FUNC(void, SPI_CODE) Spi_StopJob(P2CONST(Spi_HwUnitObjType, AUTOMATIC, SPI_CODE) hwUnitObj,
                                        P2CONST(Spi_JobObjType, AUTOMATIC, SPI_CODE) jobObj)
{
#if (STD_ON == SPI_CS_VIA_GPIO)
    /* UnSet chip select, if GPIO */
    if ((Spi_CsSelection)CS_VIA_GPIO == jobObj->jobCfg->csSelect)
    {
        Spi_ConfigGpioChipSelect(jobObj, FALSE);
    }
#endif
    /* disable all interrupts */
    Spi_DisableInterrupt(hwUnitObj->baseAddr, hwUnitObj->hwUnitCfg->fifoModeEnable);

    return;
}

/*
 * Design : MCAL-24864, MCAL-25158,MCAL-28299
 */
#if (STD_ON == SPI_CS_VIA_GPIO)
FUNC(void, SPI_CODE)
Spi_ConfigGpioChipSelect(P2CONST(Spi_JobObjType, AUTOMATIC, SPI_CODE) jobObj, VAR(boolean, AUTOMATIC) enable)
{
    uint32 gpioCsId = jobObj->jobCfg->csGpioId;
    if (CS_VIA_GPIO == jobObj->jobCfg->csSelect)
    {
        if ((Spi_CsLevelType)STD_LOW == (Spi_CsLevelType)jobObj->extDevCfg->csPolarity)
        {
            if (TRUE == enable)
            {
                Dio_WriteChannel(gpioCsId, STD_LOW);
            }
            else
            {
                Dio_WriteChannel(gpioCsId, STD_HIGH);
            }
        }
        else
        {
            if (TRUE == enable)
            {
                Dio_WriteChannel(gpioCsId, STD_HIGH);
            }
            else
            {
                Dio_WriteChannel(gpioCsId, STD_LOW);
            }
        }
    }
    return;
};
#endif
/* Design: MCAL-25075, MCAL-28301 */
FUNC(void, SPI_CODE)
Spi_CancelSequence(P2VAR(Spi_DriverObjType, AUTOMATIC, SPI_CODE) drvObj,
                   P2VAR(Spi_SeqObjType, AUTOMATIC, SPI_CODE) seqObj)
{
    VAR(uint32, AUTOMATIC) jobIndex;
    VAR(uint32, AUTOMATIC) jobId;
    P2VAR(Spi_JobObjType, AUTOMATIC, SPI_CODE) jobObj;
    P2VAR(Spi_HwUnitObjType, AUTOMATIC, SPI_CODE) hwUnitObj;
    VAR(Spi_SeqEndNotifyType, AUTOMATIC) seqEndNotification = NULL_PTR;
    VAR(Spi_JobEndNotifyType, AUTOMATIC) jobEndNotification = NULL_PTR;
    VAR(uint32, AUTOMATIC) Avoid_nesting_flag               = 0U;

    /* only a pending sequence can be cancelled */
    if (SPI_SEQ_PENDING == seqObj->seqResult)
    {
        SchM_Enter_Spi_SPI_EXCLUSIVE_AREA_0();
        /* Cancel the sequence */
        seqObj->seqResult = SPI_SEQ_CANCELLED;

        /* Check all the jobs in the sequence and remove them if they are not
         * already started. If they are started allow the job to complete
         * in the normal way and do the clean-up in the ISR context */
        for (jobIndex = 0U; jobIndex < seqObj->seqCfg->jobPerSeq; jobIndex++)
        {
            jobId              = (uint32)seqObj->seqCfg->jobList[jobIndex];
            jobObj             = &(drvObj->jobObj[jobId]);
            hwUnitObj          = jobObj->hwUnitObj;
            Avoid_nesting_flag = 0U;
            if ((jobObj->jobResult == SPI_JOB_QUEUED) && (jobObj->seqObj->numJobsPending > 0U))
            {
                /* Job is not active, remove from HW job queue */
                Spi_UtilsUnLinkNodePri(&hwUnitObj->jobList, &jobObj->nodeObj);
                jobObj->seqObj->numJobsPending--;
                jobObj->jobResult  = SPI_JOB_FAILED;
                Avoid_nesting_flag = 1U;
            }
            /* Notify Job end */
            if ((Avoid_nesting_flag == 1U) && (NULL_PTR != jobObj->jobCfg->Spi_JobEndNotification))
            {
                /*Exit exclusive area since, notification cann't be called inside exclusive area*/
                SchM_Exit_Spi_SPI_EXCLUSIVE_AREA_0();
                jobEndNotification = jobObj->jobCfg->Spi_JobEndNotification;
                jobEndNotification();
                SchM_Enter_Spi_SPI_EXCLUSIVE_AREA_0();
            }
        }
#if (SPI_DMA_SUPPORTED == STD_ON)
        /* Release the DMA channel reservations if the sequence was cancelled before any job started. */
        if ((0U == seqObj->numJobsPending))
        {
            Spi_DmaSeqRelease(drvObj, seqObj);
        }
#endif /* (SPI_DMA_SUPPORTED == STD_ON) */
        SchM_Exit_Spi_SPI_EXCLUSIVE_AREA_0();

        /* If all jobs of the sequence are removed, then notify sequence end
         * callback */
        if ((0U == seqObj->numJobsPending) && (NULL_PTR != seqObj->seqCfg->Spi_SequenceEndNotification))
        {
            seqEndNotification = seqObj->seqCfg->Spi_SequenceEndNotification;
            seqEndNotification();
        }
    }

    return;
}

/* Design: MCAL-28333 */
static FUNC(void, SPI_CODE) Spi_ClearAllIrqStatus(VAR(uint32, AUTOMATIC) baseAddr)
{
    /* Clear the specified non-FIFO interrupt sources. */
    McalLib_RegBitClear16(baseAddr + SPI_O_CCR, SPI_CCR_SPISWRESET);
    McalLib_RegBitSet16(baseAddr + SPI_O_CCR, SPI_CCR_SPISWRESET);
    McalLib_RegBitSet16(baseAddr + SPI_O_STS, SPI_STS_OVERRUN_FLAG);

    /* Clear the specified FIFO-mode interrupt sources. */
    McalLib_RegBitSet16(baseAddr + SPI_O_FFTX, SPI_FFTX_TXFFINTCLR);
    McalLib_RegBitSet16(baseAddr + SPI_O_FFRX, SPI_FFRX_RXFFINTCLR);
    McalLib_RegBitSet16(baseAddr + SPI_O_FFRX, SPI_FFRX_RXFFOVFCLR);
}
#if ((SPI_CHANNEL_BUFFERS == SPI_IB) || (SPI_CHANNEL_BUFFERS == SPI_IB_EB))
/* Design: MCAL-28302 */
FUNC(void, SPI_CODE)
Spi_PrivIntlBufWrite8(P2VAR(Spi_ChannelObjType, AUTOMATIC, SPI_CODE) ChObj,
                      P2CONST(Spi_DataBufferType, AUTOMATIC, SPI_CODE) DataBufferPtr)
{
    P2CONST(uint8, AUTOMATIC, SPI_CODE) tempBuf8;
    volatile P2VAR(uint8, AUTOMATIC, SPI_CODE) tempIbPtr8;
    VAR(uint32, AUTOMATIC) index;

    tempIbPtr8 = ((volatile uint8 *)&ChObj->txIb[0U]);
    for (index = ((uint32)0U); index < ChObj->chCfg->maxBufLength; index++)
    {
        if (NULL_PTR != DataBufferPtr)
        {
            tempBuf8  = (const uint8 *)DataBufferPtr;
            tempBuf8 += index;
        }
        else
        {
            tempBuf8 = ((const uint8 *)&ChObj->chCfg->defaultTxData);
        }
        tempIbPtr8[index] = *tempBuf8;
    }
}

/* Design: MCAL-28303 */
FUNC(void, SPI_CODE)
Spi_PrivIntlBufWrite16(P2VAR(Spi_ChannelObjType, AUTOMATIC, SPI_CODE) ChObj,
                       P2CONST(Spi_DataBufferType, AUTOMATIC, SPI_CODE) DataBufferPtr)
{
    P2CONST(uint16, AUTOMATIC, SPI_CODE) tempBuf16;
    volatile P2VAR(uint16, AUTOMATIC, SPI_CODE) tempIbPtr16;
    VAR(uint32, AUTOMATIC) index;

    tempIbPtr16 = ((volatile uint16 *)&ChObj->txIb[0U]);
    for (index = ((uint32)0U); index < ChObj->chCfg->maxBufLength; index++)
    {
        if (NULL_PTR != DataBufferPtr)
        {
            tempBuf16  = (const uint16 *)DataBufferPtr;
            tempBuf16 += index;
        }
        else
        {
            tempBuf16 = ((const uint16 *)&ChObj->chCfg->defaultTxData);
        }
        tempIbPtr16[index] = *tempBuf16;
    }
}
/* Design: MCAL-28304 */
FUNC(void, SPI_CODE)
Spi_PrivReadIB(P2VAR(Spi_ChannelObjType, AUTOMATIC, SPI_CODE) chObj,
               P2CONST(Spi_DataBufferType, AUTOMATIC, SPI_CODE) DataBufferPointer)
{
    P2VAR(uint8, AUTOMATIC, SPI_CODE) tempBuf8;
    volatile P2VAR(uint8, AUTOMATIC, SPI_CODE) tempIbPtr8;
    P2VAR(uint16, AUTOMATIC, SPI_CODE) tempBuf16;
    volatile P2VAR(uint16, AUTOMATIC, SPI_CODE) tempIbPtr16;
    VAR(uint32, AUTOMATIC) index;

    if (SPI_8BIT_BUFFER == chObj->bufWidth)
    {
        tempBuf8   = (uint8 *)DataBufferPointer;
        tempIbPtr8 = ((volatile uint8 *)&chObj->rxIb[0U]);
        for (index = ((uint32)0U); index < chObj->chCfg->maxBufLength; index++)
        {
            tempBuf8[index] = tempIbPtr8[index];
        }
    }
    else
    {
        tempBuf16   = (uint16 *)DataBufferPointer;
        tempIbPtr16 = ((volatile uint16 *)&chObj->rxIb[0U]);
        for (index = ((uint32)0U); index < chObj->chCfg->maxBufLength; index++)
        {
            tempBuf16[index] = tempIbPtr16[index];
        }
    }
}
#endif
/* Design: MCAL-28305 */
FUNC(Spi_StatusType, SPI_CODE)
Spi_PrivGetHWStatus(P2CONST(Spi_HwUnitObjType, AUTOMATIC, SPI_CODE) hwUnitObj)
{
    VAR(Spi_StatusType, AUTOMATIC) hwUnitStatus = SPI_UNINIT;
    if (NULL_PTR != hwUnitObj)
    {
        if (SPI_HW_UNIT_OK == hwUnitObj->hwUnitResult)
        {
            hwUnitStatus = SPI_IDLE;
        }
        else
        {
            hwUnitStatus = SPI_BUSY;
        }
    }
    return hwUnitStatus;
}
/* Design: MCAL-28306 */
FUNC(void, SPI_CODE)
Spi_PrivProcessTxEvent(VAR(uint32, AUTOMATIC) baseAddr, P2VAR(Spi_ChannelObjType, AUTOMATIC, SPI_CODE) chObj,
                       VAR(uint16, AUTOMATIC) txIntrStatus)
{
    VAR(uint32, AUTOMATIC) numWordsToWrite = 0;
    VAR(uint8, AUTOMATIC) txFifoStatus;
    VAR(uint16, AUTOMATIC) availableTxFIFO = 0;
    if (chObj->numWordsTxRx > chObj->curTxWords)
    {
        txFifoStatus = (uint8)((txIntrStatus & SPI_FFTX_TXFFST_M) >> SPI_FFTX_TXFFST_S);

        availableTxFIFO = (uint16)(SPI_FIFO_TX_FIFO_DEPTH - 1U) - txFifoStatus;

        numWordsToWrite = ((uint32)chObj->numWordsTxRx - chObj->curTxWords);
        /* If remaining no of words is greater than available FIFO, Limit words to available size */
        if (numWordsToWrite > availableTxFIFO)
        {
            /* Limit words to available size */
            numWordsToWrite = availableTxFIFO;
        }
        Spi_WriteFifo(chObj, baseAddr, numWordsToWrite, chObj->curTxWords);
    }
    return;
}
/* Design: MCAL-28307 */
FUNC(void, SPI_CODE)
Spi_PrivJobCopyConfig(P2VAR(Spi_DriverObjType, AUTOMATIC, SPI_CODE) drvObj,
                      P2CONST(Spi_ConfigType, AUTOMATIC, SPI_CODE) cfgPtr)
{
    VAR(uint32, AUTOMATIC) index;
    P2VAR(Spi_JobObjType, AUTOMATIC, SPI_CODE) jobObj;
    for (index = ((uint32)0U); index < cfgPtr->maxJobs; index++)
    {
        jobObj         = &drvObj->jobObj[index];
        jobObj->jobCfg = &cfgPtr->jobCfg[index];

        jobObj->hwUnitObj = Spi_GetHwUnitObj(jobObj->jobCfg->hwUnitId, drvObj);
        jobObj->extDevCfg = &drvObj->extDevCfg[jobObj->jobCfg->externalDeviceCfgId];
    }
    return;
}
/* Design: MCAL-28308 */
FUNC(void, SPI_CODE)
Spi_PrivSeqCopyConfig(P2VAR(Spi_DriverObjType, AUTOMATIC, SPI_CODE) drvObj,
                      P2CONST(Spi_ConfigType, AUTOMATIC, SPI_CODE) cfgPtr)
{
    VAR(uint32, AUTOMATIC) index;
    for (index = ((uint32)0U); index < cfgPtr->maxSeq; index++)
    {
        drvObj->seqObj[index].seqCfg = &cfgPtr->seqCfg[index];
    }
    return;
}
/* Design: MCAL-28309 */
FUNC(void, SPI_CODE)
Spi_PrivChannelCopyConfig(P2VAR(Spi_DriverObjType, AUTOMATIC, SPI_CODE) drvObj,
                          P2CONST(Spi_ConfigType, AUTOMATIC, SPI_CODE) cfgPtr)
{
    VAR(uint32, AUTOMATIC) index;
    P2VAR(Spi_ChannelObjType, AUTOMATIC, SPI_CODE) chObj;
    for (index = ((uint32)0U); index < cfgPtr->maxChannels; index++)
    {
        chObj        = &drvObj->channelObj[index];
        chObj->chCfg = &cfgPtr->channelCfg[index];

        if (chObj->chCfg->dataWidth < SPI_8BIT_BUFFER_LIMIT)
        {
            chObj->bufWidth = ((uint8)SPI_8BIT_BUFFER);
        }
        else
        {
            chObj->bufWidth = ((uint8)SPI_16BIT_BUFFER);
        }
        drvObj->channelObj[index].effTxFifoDepth = ((uint16)16U);
        /* Incase of IB, the numWordsTxRx is same as maxBufLength */
        if (((uint8)SPI_IB) == chObj->chCfg->channelBufType)
        {
            chObj->numWordsTxRx = chObj->chCfg->maxBufLength;
        }
        /* Calculate data width mask depending on SPI word size */
        chObj->dataWidthBitMask = Spi_GetDataWidthBitMask((uint8)chObj->chCfg->dataWidth);
    }
    return;
}

/* Design: MCAL-28310 */
FUNC(void, SPI_CODE)
Spi_PrivHWUnitCopyConfig(P2VAR(Spi_DriverObjType, AUTOMATIC, SPI_CODE) drvObj,
                         P2CONST(Spi_ConfigType, AUTOMATIC, SPI_CODE) cfgPtr)
{
    VAR(uint32, AUTOMATIC) index;
    for (index = ((uint32)0U); index < cfgPtr->maxHwUnit; index++)
    {
        drvObj->hwUnitObj[index].hwUnitCfg = &cfgPtr->hwUnitCfg[index];
        /* Init current job to invalid job id */
        drvObj->hwUnitObj[index].curConfiguredJobId = (Spi_JobType)drvObj->maxJobs;
    }
    return;
}

/* Design: MCAL-28311 */
FUNC(void, SPI_CODE)
Spi_PrivExtDevCopyConfig(P2VAR(Spi_DriverObjType, AUTOMATIC, SPI_CODE) drvObj,
                         P2CONST(Spi_ConfigType, AUTOMATIC, SPI_CODE) cfgPtr)
{
    VAR(uint32, AUTOMATIC) index;
    for (index = ((uint32)0U); index < cfgPtr->maxExtDevCfg; index++)
    {
        drvObj->extDevCfg[index].externalDeviceId = cfgPtr->extDevCfg[index].externalDeviceId;
        drvObj->extDevCfg[index].csEnable         = cfgPtr->extDevCfg[index].csEnable;
        drvObj->extDevCfg[index].csPolarity       = cfgPtr->extDevCfg[index].csPolarity;
        drvObj->extDevCfg[index].clkDivider       = cfgPtr->extDevCfg[index].clkDivider;
        drvObj->extDevCfg[index].clkMode          = cfgPtr->extDevCfg[index].clkMode;
        drvObj->extDevCfg[index].wordDelay        = cfgPtr->extDevCfg[index].wordDelay;
    }
    return;
}

/* Design: MCAL-24934, MCAL-24900, MCAL-24936 , MCAL-28342*/
static FUNC(Spi_JobResultType, SPI_CODE)
    Spi_ContinueTxRxFifoDisable(P2VAR(Spi_HwUnitObjType, AUTOMATIC, SPI_CODE) hwUnitObj,
                                P2VAR(Spi_ChannelObjType, AUTOMATIC, SPI_CODE) chObj)
{
    VAR(uint16, AUTOMATIC) intrStatus;
    VAR(Spi_JobResultType, AUTOMATIC) jobResult = SPI_JOB_PENDING;
    VAR(uint32, AUTOMATIC) baseAddr;
    baseAddr = hwUnitObj->baseAddr;

    intrStatus = McalLib_RegReadRaw16(baseAddr + SPI_O_STS);
    if (SPI_STS_OVERRUN_FLAG == (intrStatus & SPI_STS_OVERRUN_FLAG))
    {
        /* since there is an overrun in the trasmission
            mark the job as SPI_JOB_FAILED */
        jobResult = SPI_JOB_FAILED;
#if (SPI_E_HARDWARE_ERROR != SPI_DEM_NO_EVENT)
        /* Report HW error to DEM */
        hwUnitObj->hwUnitDemState = (Std_ReturnType)E_NOT_OK;
        Dem_SetEventStatus(SPI_E_HARDWARE_ERROR, DEM_EVENT_STATUS_FAILED);
#endif
        /* clear OVERRUN_FLAG */
        McalLib_RegBitSet16(baseAddr + SPI_O_STS, SPI_STS_OVERRUN_FLAG);
    }
    else
    {
        if ((intrStatus & SPI_STS_INT_FLAG) == SPI_STS_INT_FLAG)
        {
#if (SPI_E_HARDWARE_ERROR != SPI_DEM_NO_EVENT)
            /* Report HW error passed to DEM */
            if (hwUnitObj->hwUnitDemState == (Std_ReturnType)E_NOT_OK)
            {
                hwUnitObj->hwUnitDemState = (Std_ReturnType)E_OK;
                Dem_SetEventStatus(SPI_E_HARDWARE_ERROR, DEM_EVENT_STATUS_PASSED);
            }
#endif
            /* Read receive buffer*/
            Spi_ReadRxBufferNonFifo(chObj, baseAddr);
            if ((chObj->numWordsTxRx > chObj->curTxWords))
            {
                /* Write into Tx buffer*/
                Spi_WriteTxBufferNonFifo(chObj, baseAddr);
            }
        }
    }
    return jobResult;
}
/* Design: MCAL-24934, MCAL-24900, MCAL-24936, MCAL-28593*/
static FUNC(Spi_JobResultType, SPI_CODE)
    Spi_ContinueTxRxFifoEnabled(P2VAR(Spi_HwUnitObjType, AUTOMATIC, SPI_CODE) hwUnitObj,
                                P2VAR(Spi_ChannelObjType, AUTOMATIC, SPI_CODE) chObj)
{
    VAR(uint32, AUTOMATIC) baseAddr;
    VAR(uint32, AUTOMATIC) numWordsToRead = 0;
    VAR(uint16, AUTOMATIC) rxIntrStatus;
    VAR(uint16, AUTOMATIC) txIntrStatus;
    VAR(uint16, AUTOMATIC) numWordsNextToRead   = 0;
    baseAddr                                    = hwUnitObj->baseAddr;
    VAR(Spi_JobResultType, AUTOMATIC) jobResult = SPI_JOB_PENDING;
    /* Handle RX events */
    /* Get interrupt status */
    txIntrStatus = McalLib_RegReadRaw16(baseAddr + SPI_O_FFTX);
    rxIntrStatus = McalLib_RegReadRaw16(baseAddr + SPI_O_FFRX);
    if ((rxIntrStatus & SPI_FFRX_RXFFOVF) == SPI_FFRX_RXFFOVF)
    {
        /* since there is an overrun in the trasmission
            mark the job as Failed */
        jobResult = SPI_JOB_FAILED;
#if (SPI_E_HARDWARE_ERROR != SPI_DEM_NO_EVENT)
        /* Report HW error to DEM */
        hwUnitObj->hwUnitDemState = (Std_ReturnType)E_NOT_OK;
        Dem_SetEventStatus(SPI_E_HARDWARE_ERROR, DEM_EVENT_STATUS_FAILED);
#endif
        /* clear Rx FF over flow */
        McalLib_RegBitSet16(baseAddr + SPI_O_FFRX, SPI_FFRX_RXFFOVFCLR);
    }
    else if ((rxIntrStatus & SPI_FFRX_RXFFINT) == SPI_FFRX_RXFFINT)
    {
#if (SPI_E_HARDWARE_ERROR != SPI_DEM_NO_EVENT)
        /* Report HW error passed to DEM */
        if (hwUnitObj->hwUnitDemState == (Std_ReturnType)E_NOT_OK)
        {
            hwUnitObj->hwUnitDemState = (Std_ReturnType)E_OK;
            Dem_SetEventStatus(SPI_E_HARDWARE_ERROR, DEM_EVENT_STATUS_PASSED);
        }
#endif
        numWordsToRead = (uint32)McalLib_RegMFReadRaw16(baseAddr + SPI_O_FFRX, SPI_FFRX_RXFFST_M, SPI_FFRX_RXFFST_S);
        Spi_ReadFifo(chObj, baseAddr, numWordsToRead, chObj->curRxWords);
        if ((chObj->numWordsTxRx > chObj->curRxWords) &&
            ((chObj->numWordsTxRx - chObj->curRxWords) < SPI_FIFO_RX_INTERRUPT_LEVEL))
        {
            numWordsNextToRead = ((uint32)chObj->numWordsTxRx - chObj->curRxWords);
            McalLib_RegMFWriteRaw16(baseAddr + SPI_O_FFRX, SPI_FFRX_RXFFIL_M, SPI_FFRX_RXFFIL_S, numWordsNextToRead);
        }
        /*Clear Rx interrupt flag */
        McalLib_RegBitSet16(baseAddr + SPI_O_FFRX, SPI_FFRX_RXFFINTCLR);

        /* Transmit next words */
        Spi_PrivProcessTxEvent(baseAddr, chObj, txIntrStatus);
    }
    else
    {
        /* Do nothing*/
    }

    return jobResult;
}

/* Design: MCAL-24900, MCAL-24891, MCAL-24935, MCAL-28343 */
static FUNC(Spi_JobResultType, SPI_CODE)
    Spi_ProcessRxFifoEnable(P2VAR(Spi_HwUnitObjType, AUTOMATIC, SPI_CODE) hwUnitObj,
                            P2VAR(Spi_ChannelObjType, AUTOMATIC, SPI_CODE) chObj,
                            P2VAR(Spi_DriverObjType, AUTOMATIC, SPI_CODE) Spi_DrvObj)
{
    VAR(uint32, AUTOMATIC) baseAddr;
    VAR(uint32, AUTOMATIC) numWordsToRead;
    VAR(uint32, AUTOMATIC) numWordsNextToRead;
    VAR(uint16, AUTOMATIC) rxIntrStatus;
    VAR(uint16, AUTOMATIC) txIntrStatus;
    VAR(Spi_JobResultType, AUTOMATIC) jobResult = SPI_JOB_PENDING;

    baseAddr     = hwUnitObj->baseAddr;
    txIntrStatus = McalLib_RegReadRaw16(baseAddr + SPI_O_FFTX);
    rxIntrStatus = McalLib_RegReadRaw16(baseAddr + SPI_O_FFRX);

    /*
     * Handle RX events
     */
    if ((rxIntrStatus & SPI_FFRX_RXFFOVF) == SPI_FFRX_RXFFOVF)
    {
        /* since there is an overrun in the trasmission
            mark the job as Failed */
        jobResult = SPI_JOB_FAILED;
#if (SPI_E_HARDWARE_ERROR != SPI_DEM_NO_EVENT)
        /* Report HW error to DEM */
        hwUnitObj->hwUnitDemState = (Std_ReturnType)E_NOT_OK;
        Dem_SetEventStatus(SPI_E_HARDWARE_ERROR, DEM_EVENT_STATUS_FAILED);
#endif
        /* clear Rx FF over flow */
        McalLib_RegBitSet16(baseAddr + SPI_O_FFRX, SPI_FFRX_RXFFOVFCLR);
    }
    else if ((rxIntrStatus & SPI_FFRX_RXFFINT) == SPI_FFRX_RXFFINT)
    {
#if (SPI_E_HARDWARE_ERROR != SPI_DEM_NO_EVENT)
        /* Report HW error passed to DEM */
        if (hwUnitObj->hwUnitDemState == (Std_ReturnType)E_NOT_OK)
        {
            hwUnitObj->hwUnitDemState = (Std_ReturnType)E_OK;
            Dem_SetEventStatus(SPI_E_HARDWARE_ERROR, DEM_EVENT_STATUS_PASSED);
        }
#endif
        numWordsToRead = (uint32)McalLib_RegMFReadRaw16(baseAddr + SPI_O_FFRX, SPI_FFRX_RXFFST_M, SPI_FFRX_RXFFST_S);
        Spi_ReadFifo(chObj, baseAddr, numWordsToRead, chObj->curRxWords);
        if ((chObj->numWordsTxRx > chObj->curRxWords) &&
            ((chObj->numWordsTxRx - chObj->curRxWords) < SPI_FIFO_RX_INTERRUPT_LEVEL))
        {
            numWordsNextToRead = ((uint32)chObj->numWordsTxRx - chObj->curRxWords);
            McalLib_RegMFWriteRaw16(baseAddr + SPI_O_FFRX, SPI_FFRX_RXFFIL_M, SPI_FFRX_RXFFIL_S, numWordsNextToRead);
        }
        /*  Clear Rx interrupt flag */
        McalLib_RegBitSet16(baseAddr + SPI_O_FFRX, SPI_FFRX_RXFFINTCLR);
        if (SPI_INTERRUPT_MODE == Spi_DrvObj->asyncMode)
        {
            /* Add delay for SPI Instance Interrupt (SPI HW erratas) */
            McalLib_Delay(1);
            Spi_ClearPIPEINTFlag(hwUnitObj->hwUnitCfg->RxPIPEVectorID);
            /* Add delay to clear SPI PIPE Interrupt (SPI HW erratas) */
            McalLib_Delay(1);
        }

        /* Transmit next words */
        Spi_PrivProcessTxEvent(baseAddr, chObj, txIntrStatus);
    }
    else
    {
        /* Do nothing*/
    }
    return jobResult;
}

/* Design: MCAL-24934, MCAL-24900, MCAL-24891, MCAL-28344 */
static FUNC(Spi_JobResultType, SPI_CODE)
    Spi_ProcessRxFifoDisable(P2VAR(Spi_HwUnitObjType, AUTOMATIC, SPI_CODE) hwUnitObj,
                             P2VAR(Spi_ChannelObjType, AUTOMATIC, SPI_CODE) chObj,
                             P2VAR(Spi_DriverObjType, AUTOMATIC, SPI_CODE) Spi_DrvObj)
{
    VAR(uint16, AUTOMATIC) intrStatus;
    VAR(Spi_JobResultType, AUTOMATIC) jobResult = SPI_JOB_PENDING;
    VAR(uint32, AUTOMATIC) baseAddr;
    baseAddr = hwUnitObj->baseAddr;

    intrStatus = McalLib_RegReadRaw16(baseAddr + SPI_O_STS);
    if (SPI_STS_OVERRUN_FLAG == (intrStatus & SPI_STS_OVERRUN_FLAG))
    {
        /* since there is an overrun in the trasmission
            mark the job as SPI_JOB_FAILED */
        jobResult = SPI_JOB_FAILED;
#if (SPI_E_HARDWARE_ERROR != SPI_DEM_NO_EVENT)
        /* Report HW error to DEM */
        hwUnitObj->hwUnitDemState = (Std_ReturnType)E_NOT_OK;
        Dem_SetEventStatus(SPI_E_HARDWARE_ERROR, DEM_EVENT_STATUS_FAILED);
#endif
        /* clear OVERRUN_FLAG */
        McalLib_RegBitSet16(baseAddr + SPI_O_STS, SPI_STS_OVERRUN_FLAG);
    }
    else
    {
        if ((intrStatus & SPI_STS_INT_FLAG) == SPI_STS_INT_FLAG)
        {
#if (SPI_E_HARDWARE_ERROR != SPI_DEM_NO_EVENT)
            /* Report HW error passed to DEM */
            if (hwUnitObj->hwUnitDemState == (Std_ReturnType)E_NOT_OK)
            {
                hwUnitObj->hwUnitDemState = (Std_ReturnType)E_OK;
                Dem_SetEventStatus(SPI_E_HARDWARE_ERROR, DEM_EVENT_STATUS_PASSED);
            }
#endif
            /* Read receive buffer*/
            Spi_ReadRxBufferNonFifo(chObj, baseAddr);
            if ((chObj->numWordsTxRx > chObj->curTxWords))
            {
                /* Write into Tx buffer*/
                Spi_WriteTxBufferNonFifo(chObj, baseAddr);
            }
            if (SPI_INTERRUPT_MODE == Spi_DrvObj->asyncMode)
            {
                /* Add delay for SPI Instance Interrupt (SPI HW erratas) */
                McalLib_Delay(1);
                Spi_ClearPIPEINTFlag(hwUnitObj->hwUnitCfg->RxPIPEVectorID);
                /* Add delay to clear SPI PIPE Interrupt (SPI HW erratas) */
                McalLib_Delay(1);
            }
        }
    }
    return jobResult;
}
/* Design : MCAL-24921, MCAL-28345 */
static FUNC(void, SPI_CODE) Spi_PrivProcessJobCompletion(P2VAR(Spi_SeqObjType, AUTOMATIC, SPI_CODE) seqObj,
                                                         P2VAR(Spi_DriverObjType, AUTOMATIC, SPI_CODE) Spi_DrvObj)
{
    VAR(Spi_JobType, AUTOMATIC) jobId;
    VAR(uint32, AUTOMATIC) jobIndex;
    VAR(uint32, AUTOMATIC) Avoid_nesting_flag = 0U;
    P2VAR(Spi_HwUnitObjType, AUTOMATIC, SPI_CODE) hwUnitObj;
    P2VAR(Spi_JobObjType, AUTOMATIC, SPI_CODE) jobObj;
    VAR(Spi_JobEndNotifyType, AUTOMATIC) jobEndNotification = NULL_PTR;

    /* Check all the jobs in the sequence and remove them if they are not
     * already started. If they are started allow the job to complete
     * in the normal way and do the clean-up in the ISR context */

    for (jobIndex = 0U; jobIndex < seqObj->seqCfg->jobPerSeq; jobIndex++)
    {
        jobId              = (uint32)seqObj->seqCfg->jobList[jobIndex];
        jobObj             = &(Spi_DrvObj->jobObj[jobId]);
        hwUnitObj          = jobObj->hwUnitObj;
        Avoid_nesting_flag = 0U;
        if ((jobObj->jobResult == SPI_JOB_QUEUED) && (seqObj->numJobsPending > 0U))
        {
            /* Job is not active, remove from HW job queue */
            Spi_UtilsUnLinkNodePri(&hwUnitObj->jobList, &jobObj->nodeObj);
            seqObj->numJobsPending--;
            jobObj->jobResult  = SPI_JOB_FAILED;
            Avoid_nesting_flag = 1U;
        }
        /* Notify Job end */
        if ((Avoid_nesting_flag == 1U) && (NULL_PTR != jobObj->jobCfg->Spi_JobEndNotification))
        {
            jobEndNotification = jobObj->jobCfg->Spi_JobEndNotification;
            jobEndNotification();
        }
    }
    return;
}
/* Design: MCAL-28321 */
FUNC(void, SPI_CODE)
Spi_PrivInit(P2VAR(Spi_DriverObjType, AUTOMATIC, SPI_CODE) drvObj,
             P2CONST(Spi_ConfigType, AUTOMATIC, SPI_CONFIG_DATA) CfgPtr)
{
    VAR(uint32, AUTOMATIC) index;
#if (STD_ON == SPI_CS_VIA_GPIO)
    VAR(uint32, AUTOMATIC) jobindex;
#endif
    Spi_ResetDrvObj(drvObj);
    Spi_CopyConfig(drvObj, CfgPtr);

    /* Init HW once all config is copied */
    for (index = ((uint8)0U); index < SPI_MAX_HW_UNIT; index++)
    {
        Spi_HwUnitInit(drvObj, &(drvObj->hwUnitObj[index]));
    }
#if (STD_ON == SPI_CS_VIA_GPIO)
    /* Init Gpio Chip Select Pins */
    for (jobindex = ((uint32)0U); jobindex < drvObj->maxJobs; jobindex++)
    {
        /* UnSet chip select, if GPIO */
        if ((Spi_CsSelection)CS_VIA_GPIO == drvObj->jobObj[jobindex].jobCfg->csSelect)
        {
            /* Set initial state of the GPIO CS */
            Spi_ConfigGpioChipSelect(&drvObj->jobObj[jobindex], FALSE);
        }
    }
#endif
    /* Initialize driver status and object */
    Spi_DrvStatus    = SPI_IDLE;
    Spi_DriverObjPtr = drvObj;
}
/* Design: MCAL-28346 */
static FUNC(void, SPI_CODE)
    Spi_PrivEndNotification(Spi_SeqEndNotifyType seqEndNotification, Spi_JobEndNotifyType jobEndNotification)
{
    /* Notify Job end */
    if (NULL_PTR != jobEndNotification)
    {
        jobEndNotification();
    }

    /* Notify Sequence end */
    if (NULL_PTR != seqEndNotification)
    {
        seqEndNotification();
    }
    return;
}
/* Design: MCAL-28347 */
static FUNC(uint16, SPI_CODE) Spi_ReverseBits(VAR(uint8, AUTOMATIC) dataLength, VAR(uint32, AUTOMATIC) data)
{
    VAR(uint32, AUTOMATIC) reversed = 0;
    VAR(uint32, AUTOMATIC) receivedData;
    receivedData = data;
    for (uint8 i = 0; i < dataLength; i++)
    {
        /* Shift reversed result to the left */
        reversed <<= 1;
        /*Extract the LSB of data and set it in reversed*/
        reversed |= (receivedData & (uint32)1);
        /* Shift data to the right */
        receivedData >>= 1;
    }
    return reversed;
}
/* Design: MCAL-28349 */
static FUNC(Spi_JobResultType, SPI_CODE) Spi_PrivProcessRx(P2VAR(Spi_HwUnitObjType, AUTOMATIC, SPI_CODE) hwUnitObj,
                                                           P2VAR(Spi_ChannelObjType, AUTOMATIC, SPI_CODE) chObj)
{
    VAR(Spi_JobResultType, AUTOMATIC) jobResult = SPI_JOB_PENDING;
    if ((boolean)TRUE == hwUnitObj->hwUnitCfg->fifoModeEnable)
    {
        jobResult = Spi_ProcessRxFifoEnable(hwUnitObj, chObj, Spi_DriverObjPtr);
    }
    else
    {
        jobResult = Spi_ProcessRxFifoDisable(hwUnitObj, chObj, Spi_DriverObjPtr);
    }
    if ((chObj->numWordsTxRx - chObj->curRxWords) == (uint16)0U)
    {
        jobResult = SPI_JOB_OK;
    }
    return jobResult;
}
/* Design: MCAL-28348 */
static FUNC(void, SPI_CODE) Spi_ScheduleAllJobsSyncTransmitPriv(P2VAR(Spi_SeqObjType, AUTOMATIC, SPI_CODE) seqObj,
                                                                P2VAR(Spi_JobObjType, AUTOMATIC, SPI_CODE) jobObj)
{
    VAR(Spi_JobResultType, AUTOMATIC) jobResult;
    P2VAR(Spi_HwUnitObjType, AUTOMATIC, SPI_CODE) hwUnitObj;
    if (SPI_SEQ_FAILED != seqObj->seqResult)
    {
        /* Set the states */
        jobObj->jobResult = SPI_JOB_PENDING;
        jobObj->curChIdx  = ((uint32)0U);
        hwUnitObj         = jobObj->hwUnitObj;

        hwUnitObj->curJobObj    = jobObj;
        hwUnitObj->hwUnitResult = SPI_HW_UNIT_PENDING;

        jobResult = Spi_TransferJob((Spi_HwUnitObjType *)hwUnitObj, jobObj);
#if (STD_ON == SPI_CS_VIA_GPIO)
        /*Set Chip select*/
        Spi_ConfigGpioChipSelect(jobObj, FALSE);
#endif
        hwUnitObj->curJobObj    = NULL_PTR;
        hwUnitObj->hwUnitResult = SPI_HW_UNIT_OK;

        seqObj->numJobsPending--;
        jobObj->jobResult = jobResult;

        /* Fail the sequence if job fails */
        if (SPI_JOB_FAILED == jobResult)
        {
            seqObj->seqResult = SPI_SEQ_FAILED;
        }
    }
    else
    {
        /* If one of the Job is failed, Mark remaining jobs as failed */
        jobObj->jobResult = SPI_JOB_FAILED;
        seqObj->numJobsPending--;
    }
}
/* Design: MCAL-28350 */
static FUNC(void, SPI_CODE) Spi_ProcessRxJobObj(P2VAR(Spi_HwUnitObjType, AUTOMATIC, SPI_CODE) hwUnitObj,
                                                P2VAR(Spi_JobObjType, AUTOMATIC, SPI_CODE) jobObj)
{
    VAR(Spi_ChannelType, AUTOMATIC) chId;
    VAR(Spi_JobResultType, AUTOMATIC) jobResult = SPI_JOB_PENDING;
    P2VAR(Spi_ChannelObjType, AUTOMATIC, SPI_CODE) chObj;

    chId  = jobObj->jobCfg->channelList[jobObj->curChIdx];
    chObj = (Spi_ChannelObjType *)Spi_GetCurrChannelObj(chId);

    jobResult = Spi_PrivProcessRx(hwUnitObj, chObj);

    if (SPI_JOB_PENDING != jobResult)
    {
        /*
         * Channel completed or failed!!
         *
         * Caution: Since there is no channel status macro, we are
         * reusing the job status macros. Also this can be
         * directly used to assign to job status
         */
        Spi_ProcessChCompletion(hwUnitObj, jobResult, Spi_DriverObjPtr);
    }
    else
    {
        /* Else Job is still pending. Do nothing, wait for next
         * interrupt */
    }
    return;
}
#define SPI_STOP_SEC_CODE
#include "Spi_MemMap.h"
/*********************************************************************************************************************
 *  Local Functions Definition
 *********************************************************************************************************************/

/*********************************************************************************************************************
 *  End of File: Spi_Priv.c
 *********************************************************************************************************************/

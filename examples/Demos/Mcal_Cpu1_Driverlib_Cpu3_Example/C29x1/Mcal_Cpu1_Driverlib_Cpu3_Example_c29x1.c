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
 *  File:         Mcal_Cpu1_Driverlib_Cpu3_Example_c29x1.c
 *  Generator:    None
 *
 *  Description:  CPU1 MCAL entry point for the Mcal_Cpu1_Driverlib_Cpu3_Example example.
 *
 *  DATA FLOW OVERVIEW (end-to-end):
 *  ---------------------------------------------------------------------------
 *  1. An external PCAN tool sends a CAN frame whose first 4 data bytes encode
 *     a PWM configuration:  period[hi,lo] | dutyCyclePercent[hi,lo]
 *     (each 16-bit value sent big-endian, most significant byte first).
 *
 *  2. CPU1 (this file) runs the MCAN driver via Can_MainFunction_Read_...(),
 *     which populates the Can Rx buffer.
 *
 *  3. When a new (period, dutyCycle) pair is detected, CPU1 relays it to CPU3
 *     over Cdd_Ipc using a 4-byte PDU.
 *
 *  4. CPU3 (Mcal_Cpu1_Driverlib_Cpu3_Example_c29x3.c) receives the IPC message,
 *     decodes period and duty cycle, and applies them to all three ePWM
 *     modules (shadow registers latch at the next period boundary).
 *
 *  5. CPU3 then measures the generated PWM waveform using eCAP (captures rising
 *     and falling edge timestamps) and sends the measured (period,
 *     dutyCyclePercent) back to CPU1 over IPC for verification.
 *
 *  6. CPU1's Rx indication callback (CddIpcRxChannelConfig_2_Rxindication)
 *     compares the echoed values against what was originally sent over CAN and
 *     prints the result.
 *
 *  In short: PCAN -> CAN -> CPU1 -> IPC -> CPU3 -> ePWM -> eCAP -> IPC -> CPU1.
 *********************************************************************************************************************/

/*********************************************************************************************************************
 * Header Files
 *********************************************************************************************************************/
#include "Mcal_Cpu1_Driverlib_Cpu3_Example_c29x1.h"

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
extern uint8 CanIf_Rx_Data[64U];
extern uint8 CanIf_Dlc;

uint8          ipcTxData[4];
uint8          ipcRxData[4];
Std_ReturnType status;

/*********************************************************************************************************************
 *  Local Function Prototypes
 *********************************************************************************************************************/

/*********************************************************************************************************************
 *  Local Inline Function Definitions and Function-Like Macros
 *********************************************************************************************************************/

/*********************************************************************************************************************
 * External Functions Definition
 *********************************************************************************************************************/
/* main function */
int main(void)
{
    uint16      period;
    uint16      dutyCycle;
    uint16      lastPeriod    = 0U;
    uint16      lastDutyCycle = 0xFFFFU;
    PduInfoType ipcPduInfo;

    EcuM_Init();
    DeviceSupport_Init();
    AppUtils_Init(200000000U); /* Init App utils to enable prints */
    AppUtils_Printf("Mcal_Cpu1_Driverlib_Cpu3 : Sample Application - STARTS !!!\n");

    AppUtils_Printf("Mcal_Cpu1_Driverlib_Cpu3 : Can Controller: MCAN A\n\r");

    /* Set Controller Mode for controller 0U */
    status = Can_SetControllerMode(0U, CAN_CS_STARTED);
    if (status != E_OK)
    {
        AppUtils_Printf("Mcal_Cpu1_Driverlib_Cpu3 : Failed to start CAN controller\n\r");
        return status;
    }

    AppUtils_Printf("Mcal_Cpu1_Driverlib_Cpu3 : Synchronizing with remote core CPU3\n\r");
    if (E_OK == Cdd_Ipc_Sync(CddIpcConf_CddIpcRemoteCoreConfig_CddIpcRemoteCoreConfig_0))
    {
        AppUtils_Printf("Mcal_Cpu1_Driverlib_Cpu3 : Synchronized with remote core CPU3\n\r");
    }
    else
    {
        AppUtils_Printf("Mcal_Cpu1_Driverlib_Cpu3 : Synchronization with remote core CPU3 failed\n\r");
    }

    AppUtils_Printf("Mcal_Cpu1_Driverlib_Cpu3 : Send CAN frames from PCAN \n\r");
    AppUtils_Printf("Mcal_Cpu1_Driverlib_Cpu3 : First 4 data bytes are period[hi,lo], dutyCyclePercent[hi,lo]\n\r");

    while (TRUE)
    {
        /* Pump the CAN RX path: this triggers CanIf_RxIndication (in the CanIf
         * stub) whenever a new MCAN frame arrives, filling CanIf_Rx_Data and
         * CanIf_Dlc with the received payload. */
        Can_MainFunction_Read_CanMainFunctionRWPeriods_2();

        /* Processes any inbound IPC messages from CPU3
         * (e.g. the eCAP-verified PWM measurement echoed back for validation). */
        Cdd_Ipc_MainFunction_Read();

        /* If we have at least 4 bytes of CAN data, decode the PWM config:
         *   Byte0 = period high, Byte1 = period low   (big-endian uint16)
         *   Byte2 = dutyCyclePercent high, Byte3 = dutyCyclePercent low
         * Only forward to CPU3 when the values actually changed, to avoid
         * flooding the IPC channel with redundant updates. */
        if (CanIf_Dlc >= 4U)
        {
            period    = ((uint16)CanIf_Rx_Data[0] << 8) | (uint16)CanIf_Rx_Data[1];
            dutyCycle = ((uint16)CanIf_Rx_Data[2] << 8) | (uint16)CanIf_Rx_Data[3];

            if ((period != lastPeriod) || (dutyCycle != lastDutyCycle))
            {
                AppUtils_Printf("Mcal_Cpu1_Driverlib_Cpu3 : CAN received config - period=%d dutyCycle=%d%%\n\r", period,
                                dutyCycle);

                /* Copy the raw 4 CAN bytes into the IPC transmit buffer.
                 * These bytes traverse CPU1 -> CPU3 over Cdd_Ipc, where CPU3
                 * decodes them and applies the period/duty to the ePWM modules. */
                ipcTxData[0]          = CanIf_Rx_Data[0];
                ipcTxData[1]          = CanIf_Rx_Data[1];
                ipcTxData[2]          = CanIf_Rx_Data[2];
                ipcTxData[3]          = CanIf_Rx_Data[3];
                ipcPduInfo.SduDataPtr = ipcTxData;
                ipcPduInfo.SduLength  = 4U;

                if (E_OK == Cdd_Ipc_Transmit(Cdd_IpcConf_CddIpcTxChannelConfig_CddIpcTxChannelConfig_0, &ipcPduInfo))
                {
                    lastPeriod    = period;
                    lastDutyCycle = dutyCycle;
                }
                else
                {
                    AppUtils_Printf("Mcal_Cpu1_Driverlib_Cpu3 : Cdd_Ipc_Transmit to CPU3 failed\n\r");
                    break;
                }
            }
            /* Clear the DLC so we don't re-process the same CAN frame. */
            CanIf_Dlc = 0;
        }
    }
    return E_OK;
}

/*********************************************************************************************************************
 *  Local Functions Definition
 *********************************************************************************************************************/
void CddIpcRxChannelConfig_2_Rxindication(const PduInfoType *PduInfoPtr)
{
    uint16 period;
    uint16 dutyCycle;

    status = E_OK;

    /* CPU3 echoes back the PWM config it measured via eCAP. Copy the 4-byte
     * payload (period[hi,lo] | dutyCyclePercent[hi,lo]) into the local buffer. */
    memcpy(ipcRxData, PduInfoPtr->SduDataPtr, sizeof(ipcRxData));

    /* Decode the big-endian uint16 values from the echoed IPC payload. */
    period    = ((uint16)ipcRxData[0] << 8) | (uint16)ipcRxData[1];
    dutyCycle = ((uint16)ipcRxData[2] << 8) | (uint16)ipcRxData[3];

    /* Compare the echoed values against what we originally sent over CAN.
     * If they differ, CPU3's eCAP measurement didn't match the requested
     * PWM config (e.g. shadow-register latch timing, ePWM misconfig). */
    for (int i = 0; i < 4; i++)
    {
        if (ipcRxData[i] != ipcTxData[i])
        {
            status = E_NOT_OK;
            break;
        }
    }

    if (E_NOT_OK == status)
    {
        AppUtils_Printf("Mcal_Cpu1_Driverlib_Cpu3 : eCAP verified config doesn't match CAN config\n\r");
    }
    else
    {
        AppUtils_Printf("Mcal_Cpu1_Driverlib_Cpu3 : eCAP verified config - period=%d dutyCycle=%d%%\n\r", period,
                        dutyCycle);
    }
}

/*********************************************************************************************************************
 *  End of File: Mcal_Cpu1_Driverlib_Cpu3_Example_c29x1.c
 *********************************************************************************************************************/

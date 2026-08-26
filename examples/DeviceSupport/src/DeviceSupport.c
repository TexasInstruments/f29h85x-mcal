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
 *  File:       DeviceSupport.c
 *  Generator:  None
 *
 *  Description:  DeviceSupport source file
 *********************************************************************************************************************/

/*********************************************************************************************************************
 * Header Files
 *********************************************************************************************************************/
#include "DeviceSupport.h"

/*********************************************************************************************************************
 * Version Check (if required)
 *********************************************************************************************************************/

/*********************************************************************************************************************
 * Local Preprocessor #define Constants
 *********************************************************************************************************************/
#ifdef MULTICORE_ENABLE_CPU3
#ifdef _FLASH
#define CPU3_RESET_VECTOR 0x10401000U
#else
#define CPU3_RESET_VECTOR 0x20118000U
#endif
#endif

//**************************************************************************************************
//
//! Offset between the per-CPU register groups (PR/DR1/DR2/DW/INT) in the Error Aggregator,
//! e.g. ERROR_AGGREGATOR_O_CPU2_xxx - ERROR_AGGREGATOR_O_CPU1_xxx.
//
//**************************************************************************************************
#define DEVICESUPPORT_EA_CPU_REG_OFFSET \
    (ERROR_AGGREGATOR_O_CPU2_PR_HIGHPRIO_ERROR_ADDRESS - ERROR_AGGREGATOR_O_CPU1_PR_HIGHPRIO_ERROR_ADDRESS)

//**************************************************************************************************
//
//! Offset between the per-RTDMA register groups (DR/DW) in the Error Aggregator,
//! e.g. ERROR_AGGREGATOR_O_RTDMA2_xxx - ERROR_AGGREGATOR_O_RTDMA1_xxx.
//
//**************************************************************************************************
#define DEVICESUPPORT_EA_RTDMA_REG_OFFSET \
    (ERROR_AGGREGATOR_O_RTDMA2_DR_HIGHPRIO_ERROR_ADDRESS - ERROR_AGGREGATOR_O_RTDMA1_DR_HIGHPRIO_ERROR_ADDRESS)

/*********************************************************************************************************************
 * Local Preprocessor #define Macros
 *********************************************************************************************************************/

/*********************************************************************************************************************
 * Local Type Declarations
 *********************************************************************************************************************/
//**************************************************************************************************
//
//! Flash FRI IDs - local rename to avoid conflict with SDK flash.h Flash_FRI
//
//**************************************************************************************************
typedef enum
{
    FLS_FLASH_FRI1 = 0,
    FLS_FLASH_FRI2 = 1,
    FLS_FLASH_FRI3 = 2,
    FLS_FLASH_FRI4 = 3
} Fls_Flash_FRI;

//**************************************************************************************************
//
//! Values that can be passed as parameter \e cpu in all the functions
//
//**************************************************************************************************
typedef enum
{
    SSU_CPU1 = 0,
    SSU_CPU2 = 1,
    SSU_CPU3 = 2
} DEVICESUPPORT_SSU_CPUID;

//**************************************************************************************************
//
//! SSU Links
//
//**************************************************************************************************
typedef enum
{
    SSU_LINK0  = 0,
    SSU_LINK1  = 1,
    SSU_LINK2  = 2,
    SSU_LINK3  = 3,
    SSU_LINK4  = 4,
    SSU_LINK5  = 5,
    SSU_LINK6  = 6,
    SSU_LINK7  = 7,
    SSU_LINK8  = 8,
    SSU_LINK9  = 9,
    SSU_LINK10 = 10,
    SSU_LINK11 = 11,
    SSU_LINK12 = 12,
    SSU_LINK13 = 13,
    SSU_LINK14 = 14,
    SSU_LINK15 = 15,
} DEVICESUPPORT_SSU_Link;

//**************************************************************************************************
//
//! Values that can be passed as parameter \e reset in SSU_controlCPUReset()
//! functions
//
//**************************************************************************************************
typedef enum
{
    SSU_CORE_RESET_ACTIVE   = 0xC9,  //! CPU is held in reset
    SSU_CORE_RESET_DEACTIVE = 0x36   //! CPU reset is released (if no HSM) or
                                     //! determined by HSM input
} DEVICESUPPORT_SSU_CoreReset;

/*********************************************************************************************************************
 * Exported Object Definitions
 *********************************************************************************************************************/
#ifdef _FLASH
#if !defined(__CPU2__) && !defined(__CPU3__)
//
//  Dummy certificate section which is updated when actual certificate is generated
//  as part of the post build steps
//
__attribute__((retain, section("cert"))) const uint8 certificate[4096U] = {0U};
#endif
#endif

/*********************************************************************************************************************
 * Local Object Definitions
 *********************************************************************************************************************/

/*********************************************************************************************************************
 *  Local Function Prototypes
 *********************************************************************************************************************/
#ifdef _FLASH
static void Flash_InitModule(uint16 waitstates);
#endif

#ifdef MULTICORE_ENABLE_CPU3

void DeviceSupport_ConfigBootAddress(DEVICESUPPORT_SSU_CPUID cpu, uint32 addr, DEVICESUPPORT_SSU_Link link);

void DeviceSupport_ControlCPUReset(DEVICESUPPORT_SSU_CPUID cpu, DEVICESUPPORT_SSU_CoreReset control);

static inline boolean DeviceSupport_IsCPU3Reset();

#endif

/*********************************************************************************************************************
 *  Local Inline Function Definitions and Function-Like Macros
 *********************************************************************************************************************/
//*****************************************************************************
//
// Delay instruction that allows for register configuration to complete.
//
//*****************************************************************************
#define FLASH_DELAY_CONFIG \
    __asm(" NOP #8");      \
    __asm(" NOP #8");      \
    __asm(" NOP #4");

#ifdef _FLASH
//*****************************************************************************
//
//! Configures FRI
//!
//! \param friID is the Flash_FRI enum associated with the FRI desired for
//! for configuration
//!
//! \param configFlags is the value to be written and should be built with values
//! from the FRI option macros
//!
//!
//! This function allows the user to configure FRI prefetch, data cache,
//! code cache, and data preread flags.
//!
//! \return None.
//
//*****************************************************************************
__attribute__((section(".TI.ramfunc.link2"))) static inline void Flash_ConfigFRI(Fls_Flash_FRI friID,
                                                                                 uint32        configFlags)
{
    //
    // Set the FRI options.
    //
    HWREG(FRI1_BASE + FRI_O_1_INTF_CTRL + (friID * FRI_REG_STEP)) = configFlags;
}

//*****************************************************************************
//
//! Sets the random read wait state amount.
//!
//!
//! \param waitstates is the wait-state value.
//!
//! This function sets the number of wait states for a flash read access. The
//! \e waitstates parameter is a number between 1 and 15. It is \b important
//! to look at your device's datasheet for information about what the required
//! minimum flash wait-state is for your selected SYSCLK frequency.
//!
//! By default the wait state amount is configured to the maximum 15.
//!
//! \return None.
//
//*****************************************************************************
__attribute__((section(".TI.ramfunc.link2"))) static inline void Flash_SetWaitstates(uint16 waitstates)
{
    //
    // waitstates is 4 bits wide.
    //
    if ((waitstates <= 0xFU) && (waitstates >= 0x1U))
    {
        //
        // Write flash read wait-state amount to appropriate register.
        //
        HWREG(FRI1_BASE + FRI_O_FRDCNTL) = (HWREG(FRI1_BASE + FRI_O_FRDCNTL) & ~(uint32)FRI_FRDCNTL_RWAIT_M) |
                                           ((uint32)waitstates << FRI_FRDCNTL_RWAIT_S);
    }
}

//*****************************************************************************
//
//! Initializes the flash config 1 trim registers.
//!
//! \return None.
//!
//!
//*****************************************************************************
static inline void Flash_WriteTrims(uint32 reg_offset, uint32 mask, uint32 shift, uint32 value)
{
    //
    // Set the requested bits to the value.
    //
    HWREG(ANALOGSUBSYS_BASE + reg_offset) &= ~(uint32)mask;

    HWREG(ANALOGSUBSYS_BASE + reg_offset) |= ((uint32)value << shift);
}
#endif
/*********************************************************************************************************************
 *  External Functions Definition
 *********************************************************************************************************************/
#define DEVICESUPPORT_START_SEC_CODE
#include "DeviceSupport_MemMap.h"

void DeviceSupport_Init()
{
    /*Emulate selected device*/
#ifdef BUILD_DEVICE_F29P32X
    DeviceSupport_EmulateDevice(DEVICE_F29P329SM2Q);
#endif
#ifdef BUILD_DEVICE_F29P58X
    DeviceSupport_EmulateDevice(DEVICE_F29P589DU5Q);
#endif
#ifdef _FLASH
    //
    // Call Flash Initialization to setup flash waitstates. This function must
    // reside in RAM.
    //
    Flash_InitModule(DEVICE_FLASH_WAITSTATES);
#endif

#ifdef MULTICORE_ENABLE_CPU3
    //
    // Boot CPU3
    //
    DeviceSupport_ConfigBootAddress(SSU_CPU3, (uint32)CPU3_RESET_VECTOR, SSU_LINK2);
    //
    // Bring CPU3 out of reset. Wait for CPU3 to go out of reset.
    //
    DeviceSupport_ControlCPUReset(SSU_CPU3, SSU_CORE_RESET_DEACTIVE);
    while (DeviceSupport_IsCPU3Reset() == 0x1U)
        ;
#endif
}

//
//  This function does the following...
//  ->  Store CPU1 ESM raw status
//  ->  Store CPU1/2/3, RTDMA1/2 SSU and Ethercat Error Aggregator status
//  ->  Clear CPU1/2/3 ESM status
//  ->  Clear CPU1/2/3, RTDMA1/2 SSU and Ethercat Error Aggregator status
//
void DeviceSupport_ClearEsmEaFlags(DeviceSupport_NmiStatusType* nmiStatus)
{
    uint32 grp;
    uint32 cpuBaseAddr;
    uint32 rtdmaBaseAddr;

    //
    //  Get ESM status for all groups (CPU1 only)
    //
    for (grp = 0U; grp < DEVICESUPPORT_ESM_NUM_GROUPS; grp++)
    {
        nmiStatus->Cpu1EsmSts[grp] = HWREG(ESMCPU1_BASE + ESM_CPU_O_RAW(grp));
    }

    //
    //  Get EA status for all sources
    //
    //
    //  CPU1
    //
    cpuBaseAddr                             = ERRORAGGREGATOR_BASE + (0U * DEVICESUPPORT_EA_CPU_REG_OFFSET);
    nmiStatus->Cpu1EaSts.Pr.HighPriErrAddr  = HWREG(cpuBaseAddr + ERROR_AGGREGATOR_O_CPU1_PR_HIGHPRIO_ERROR_ADDRESS);
    nmiStatus->Cpu1EaSts.Pr.LowPriErrAddr   = HWREG(cpuBaseAddr + ERROR_AGGREGATOR_O_CPU1_PR_LOWPRIO_ERROR_ADDRESS);
    nmiStatus->Cpu1EaSts.Pr.ErrorType       = HWREG(cpuBaseAddr + ERROR_AGGREGATOR_O_CPU1_PR_ERROR_TYPE);
    nmiStatus->Cpu1EaSts.Pr.PcAddr          = HWREG(cpuBaseAddr + ERROR_AGGREGATOR_O_CPU1_PR_PC);
    nmiStatus->Cpu1EaSts.Dr1.HighPriErrAddr = HWREG(cpuBaseAddr + ERROR_AGGREGATOR_O_CPU1_DR1_HIGHPRIO_ERROR_ADDRESS);
    nmiStatus->Cpu1EaSts.Dr1.LowPriErrAddr  = HWREG(cpuBaseAddr + ERROR_AGGREGATOR_O_CPU1_DR1_LOWPRIO_ERROR_ADDRESS);
    nmiStatus->Cpu1EaSts.Dr1.ErrorType      = HWREG(cpuBaseAddr + ERROR_AGGREGATOR_O_CPU1_DR1_ERROR_TYPE);
    nmiStatus->Cpu1EaSts.Dr1.PcAddr         = HWREG(cpuBaseAddr + ERROR_AGGREGATOR_O_CPU1_DR1_PC);
    nmiStatus->Cpu1EaSts.Dr2.HighPriErrAddr = HWREG(cpuBaseAddr + ERROR_AGGREGATOR_O_CPU1_DR2_HIGHPRIO_ERROR_ADDRESS);
    nmiStatus->Cpu1EaSts.Dr2.LowPriErrAddr  = HWREG(cpuBaseAddr + ERROR_AGGREGATOR_O_CPU1_DR2_LOWPRIO_ERROR_ADDRESS);
    nmiStatus->Cpu1EaSts.Dr2.ErrorType      = HWREG(cpuBaseAddr + ERROR_AGGREGATOR_O_CPU1_DR2_ERROR_TYPE);
    nmiStatus->Cpu1EaSts.Dr2.PcAddr         = HWREG(cpuBaseAddr + ERROR_AGGREGATOR_O_CPU1_DR2_PC);
    nmiStatus->Cpu1EaSts.Dw.HighPriErrAddr  = HWREG(cpuBaseAddr + ERROR_AGGREGATOR_O_CPU1_DW_HIGHPRIO_ERROR_ADDRESS);
    nmiStatus->Cpu1EaSts.Dw.LowPriErrAddr   = HWREG(cpuBaseAddr + ERROR_AGGREGATOR_O_CPU1_DW_LOWPRIO_ERROR_ADDRESS);
    nmiStatus->Cpu1EaSts.Dw.ErrorType       = HWREG(cpuBaseAddr + ERROR_AGGREGATOR_O_CPU1_DW_ERROR_TYPE);
    nmiStatus->Cpu1EaSts.Dw.PcAddr          = HWREG(cpuBaseAddr + ERROR_AGGREGATOR_O_CPU1_DW_PC);
    nmiStatus->Cpu1EaSts.Interrupt.HighPriErrAddr =
        HWREG(cpuBaseAddr + ERROR_AGGREGATOR_O_CPU1_INT_HIGHPRIO_ERROR_ADDRESS);
    nmiStatus->Cpu1EaSts.Interrupt.LowPriErrAddr =
        HWREG(cpuBaseAddr + ERROR_AGGREGATOR_O_CPU1_INT_LOWPRIO_ERROR_ADDRESS);
    nmiStatus->Cpu1EaSts.Interrupt.ErrorType = HWREG(cpuBaseAddr + ERROR_AGGREGATOR_O_CPU1_INT_ERROR_TYPE);
    nmiStatus->Cpu1EaSts.Interrupt.PcAddr    = HWREG(cpuBaseAddr + ERROR_AGGREGATOR_O_CPU1_INT_PC);

    //
    //  CPU2
    //
    cpuBaseAddr                             = ERRORAGGREGATOR_BASE + (1U * DEVICESUPPORT_EA_CPU_REG_OFFSET);
    nmiStatus->Cpu2EaSts.Pr.HighPriErrAddr  = HWREG(cpuBaseAddr + ERROR_AGGREGATOR_O_CPU1_PR_HIGHPRIO_ERROR_ADDRESS);
    nmiStatus->Cpu2EaSts.Pr.LowPriErrAddr   = HWREG(cpuBaseAddr + ERROR_AGGREGATOR_O_CPU1_PR_LOWPRIO_ERROR_ADDRESS);
    nmiStatus->Cpu2EaSts.Pr.ErrorType       = HWREG(cpuBaseAddr + ERROR_AGGREGATOR_O_CPU1_PR_ERROR_TYPE);
    nmiStatus->Cpu2EaSts.Pr.PcAddr          = HWREG(cpuBaseAddr + ERROR_AGGREGATOR_O_CPU1_PR_PC);
    nmiStatus->Cpu2EaSts.Dr1.HighPriErrAddr = HWREG(cpuBaseAddr + ERROR_AGGREGATOR_O_CPU1_DR1_HIGHPRIO_ERROR_ADDRESS);
    nmiStatus->Cpu2EaSts.Dr1.LowPriErrAddr  = HWREG(cpuBaseAddr + ERROR_AGGREGATOR_O_CPU1_DR1_LOWPRIO_ERROR_ADDRESS);
    nmiStatus->Cpu2EaSts.Dr1.ErrorType      = HWREG(cpuBaseAddr + ERROR_AGGREGATOR_O_CPU1_DR1_ERROR_TYPE);
    nmiStatus->Cpu2EaSts.Dr1.PcAddr         = HWREG(cpuBaseAddr + ERROR_AGGREGATOR_O_CPU1_DR1_PC);
    nmiStatus->Cpu2EaSts.Dr2.HighPriErrAddr = HWREG(cpuBaseAddr + ERROR_AGGREGATOR_O_CPU1_DR2_HIGHPRIO_ERROR_ADDRESS);
    nmiStatus->Cpu2EaSts.Dr2.LowPriErrAddr  = HWREG(cpuBaseAddr + ERROR_AGGREGATOR_O_CPU1_DR2_LOWPRIO_ERROR_ADDRESS);
    nmiStatus->Cpu2EaSts.Dr2.ErrorType      = HWREG(cpuBaseAddr + ERROR_AGGREGATOR_O_CPU1_DR2_ERROR_TYPE);
    nmiStatus->Cpu2EaSts.Dr2.PcAddr         = HWREG(cpuBaseAddr + ERROR_AGGREGATOR_O_CPU1_DR2_PC);
    nmiStatus->Cpu2EaSts.Dw.HighPriErrAddr  = HWREG(cpuBaseAddr + ERROR_AGGREGATOR_O_CPU1_DW_HIGHPRIO_ERROR_ADDRESS);
    nmiStatus->Cpu2EaSts.Dw.LowPriErrAddr   = HWREG(cpuBaseAddr + ERROR_AGGREGATOR_O_CPU1_DW_LOWPRIO_ERROR_ADDRESS);
    nmiStatus->Cpu2EaSts.Dw.ErrorType       = HWREG(cpuBaseAddr + ERROR_AGGREGATOR_O_CPU1_DW_ERROR_TYPE);
    nmiStatus->Cpu2EaSts.Dw.PcAddr          = HWREG(cpuBaseAddr + ERROR_AGGREGATOR_O_CPU1_DW_PC);
    nmiStatus->Cpu2EaSts.Interrupt.HighPriErrAddr =
        HWREG(cpuBaseAddr + ERROR_AGGREGATOR_O_CPU1_INT_HIGHPRIO_ERROR_ADDRESS);
    nmiStatus->Cpu2EaSts.Interrupt.LowPriErrAddr =
        HWREG(cpuBaseAddr + ERROR_AGGREGATOR_O_CPU1_INT_LOWPRIO_ERROR_ADDRESS);
    nmiStatus->Cpu2EaSts.Interrupt.ErrorType = HWREG(cpuBaseAddr + ERROR_AGGREGATOR_O_CPU1_INT_ERROR_TYPE);
    nmiStatus->Cpu2EaSts.Interrupt.PcAddr    = HWREG(cpuBaseAddr + ERROR_AGGREGATOR_O_CPU1_INT_PC);

    //
    //  CPU3
    //
    cpuBaseAddr                             = ERRORAGGREGATOR_BASE + (2U * DEVICESUPPORT_EA_CPU_REG_OFFSET);
    nmiStatus->Cpu3EaSts.Pr.HighPriErrAddr  = HWREG(cpuBaseAddr + ERROR_AGGREGATOR_O_CPU1_PR_HIGHPRIO_ERROR_ADDRESS);
    nmiStatus->Cpu3EaSts.Pr.LowPriErrAddr   = HWREG(cpuBaseAddr + ERROR_AGGREGATOR_O_CPU1_PR_LOWPRIO_ERROR_ADDRESS);
    nmiStatus->Cpu3EaSts.Pr.ErrorType       = HWREG(cpuBaseAddr + ERROR_AGGREGATOR_O_CPU1_PR_ERROR_TYPE);
    nmiStatus->Cpu3EaSts.Pr.PcAddr          = HWREG(cpuBaseAddr + ERROR_AGGREGATOR_O_CPU1_PR_PC);
    nmiStatus->Cpu3EaSts.Dr1.HighPriErrAddr = HWREG(cpuBaseAddr + ERROR_AGGREGATOR_O_CPU1_DR1_HIGHPRIO_ERROR_ADDRESS);
    nmiStatus->Cpu3EaSts.Dr1.LowPriErrAddr  = HWREG(cpuBaseAddr + ERROR_AGGREGATOR_O_CPU1_DR1_LOWPRIO_ERROR_ADDRESS);
    nmiStatus->Cpu3EaSts.Dr1.ErrorType      = HWREG(cpuBaseAddr + ERROR_AGGREGATOR_O_CPU1_DR1_ERROR_TYPE);
    nmiStatus->Cpu3EaSts.Dr1.PcAddr         = HWREG(cpuBaseAddr + ERROR_AGGREGATOR_O_CPU1_DR1_PC);
    nmiStatus->Cpu3EaSts.Dr2.HighPriErrAddr = HWREG(cpuBaseAddr + ERROR_AGGREGATOR_O_CPU1_DR2_HIGHPRIO_ERROR_ADDRESS);
    nmiStatus->Cpu3EaSts.Dr2.LowPriErrAddr  = HWREG(cpuBaseAddr + ERROR_AGGREGATOR_O_CPU1_DR2_LOWPRIO_ERROR_ADDRESS);
    nmiStatus->Cpu3EaSts.Dr2.ErrorType      = HWREG(cpuBaseAddr + ERROR_AGGREGATOR_O_CPU1_DR2_ERROR_TYPE);
    nmiStatus->Cpu3EaSts.Dr2.PcAddr         = HWREG(cpuBaseAddr + ERROR_AGGREGATOR_O_CPU1_DR2_PC);
    nmiStatus->Cpu3EaSts.Dw.HighPriErrAddr  = HWREG(cpuBaseAddr + ERROR_AGGREGATOR_O_CPU1_DW_HIGHPRIO_ERROR_ADDRESS);
    nmiStatus->Cpu3EaSts.Dw.LowPriErrAddr   = HWREG(cpuBaseAddr + ERROR_AGGREGATOR_O_CPU1_DW_LOWPRIO_ERROR_ADDRESS);
    nmiStatus->Cpu3EaSts.Dw.ErrorType       = HWREG(cpuBaseAddr + ERROR_AGGREGATOR_O_CPU1_DW_ERROR_TYPE);
    nmiStatus->Cpu3EaSts.Dw.PcAddr          = HWREG(cpuBaseAddr + ERROR_AGGREGATOR_O_CPU1_DW_PC);
    nmiStatus->Cpu3EaSts.Interrupt.HighPriErrAddr =
        HWREG(cpuBaseAddr + ERROR_AGGREGATOR_O_CPU1_INT_HIGHPRIO_ERROR_ADDRESS);
    nmiStatus->Cpu3EaSts.Interrupt.LowPriErrAddr =
        HWREG(cpuBaseAddr + ERROR_AGGREGATOR_O_CPU1_INT_LOWPRIO_ERROR_ADDRESS);
    nmiStatus->Cpu3EaSts.Interrupt.ErrorType = HWREG(cpuBaseAddr + ERROR_AGGREGATOR_O_CPU1_INT_ERROR_TYPE);
    nmiStatus->Cpu3EaSts.Interrupt.PcAddr    = HWREG(cpuBaseAddr + ERROR_AGGREGATOR_O_CPU1_INT_PC);

    //
    //  RTDMA1
    //
    rtdmaBaseAddr = ERRORAGGREGATOR_BASE + (0U * DEVICESUPPORT_EA_RTDMA_REG_OFFSET);
    nmiStatus->Rtdma1EaSts.Dr.HighPriErrAddr =
        HWREG(rtdmaBaseAddr + ERROR_AGGREGATOR_O_RTDMA1_DR_HIGHPRIO_ERROR_ADDRESS);
    nmiStatus->Rtdma1EaSts.Dr.LowPriErrAddr = HWREG(rtdmaBaseAddr + ERROR_AGGREGATOR_O_RTDMA1_DR_LOWPRIO_ERROR_ADDRESS);
    nmiStatus->Rtdma1EaSts.Dr.ErrorType     = HWREG(rtdmaBaseAddr + ERROR_AGGREGATOR_O_RTDMA1_DR_ERROR_TYPE);
    nmiStatus->Rtdma1EaSts.Dr.PcAddr        = 0x0U;
    nmiStatus->Rtdma1EaSts.Dw.HighPriErrAddr =
        HWREG(rtdmaBaseAddr + ERROR_AGGREGATOR_O_RTDMA1_DW_HIGHPRIO_ERROR_ADDRESS);
    nmiStatus->Rtdma1EaSts.Dw.LowPriErrAddr = HWREG(rtdmaBaseAddr + ERROR_AGGREGATOR_O_RTDMA1_DW_LOWPRIO_ERROR_ADDRESS);
    nmiStatus->Rtdma1EaSts.Dw.ErrorType     = HWREG(rtdmaBaseAddr + ERROR_AGGREGATOR_O_RTDMA1_DW_ERROR_TYPE);
    nmiStatus->Rtdma1EaSts.Dw.PcAddr        = 0x0U;

    //
    //  RTDMA2
    //
    rtdmaBaseAddr = ERRORAGGREGATOR_BASE + (1U * DEVICESUPPORT_EA_RTDMA_REG_OFFSET);
    nmiStatus->Rtdma2EaSts.Dr.HighPriErrAddr =
        HWREG(rtdmaBaseAddr + ERROR_AGGREGATOR_O_RTDMA1_DR_HIGHPRIO_ERROR_ADDRESS);
    nmiStatus->Rtdma2EaSts.Dr.LowPriErrAddr = HWREG(rtdmaBaseAddr + ERROR_AGGREGATOR_O_RTDMA1_DR_LOWPRIO_ERROR_ADDRESS);
    nmiStatus->Rtdma2EaSts.Dr.ErrorType     = HWREG(rtdmaBaseAddr + ERROR_AGGREGATOR_O_RTDMA1_DR_ERROR_TYPE);
    nmiStatus->Rtdma2EaSts.Dr.PcAddr        = 0x0U;
    nmiStatus->Rtdma2EaSts.Dw.HighPriErrAddr =
        HWREG(rtdmaBaseAddr + ERROR_AGGREGATOR_O_RTDMA1_DW_HIGHPRIO_ERROR_ADDRESS);
    nmiStatus->Rtdma2EaSts.Dw.LowPriErrAddr = HWREG(rtdmaBaseAddr + ERROR_AGGREGATOR_O_RTDMA1_DW_LOWPRIO_ERROR_ADDRESS);
    nmiStatus->Rtdma2EaSts.Dw.ErrorType     = HWREG(rtdmaBaseAddr + ERROR_AGGREGATOR_O_RTDMA1_DW_ERROR_TYPE);
    nmiStatus->Rtdma2EaSts.Dw.PcAddr        = 0x0U;

    //
    //  SSU
    //
    nmiStatus->SsuEaSts.HighPriErrAddr = HWREG(ERRORAGGREGATOR_BASE + ERROR_AGGREGATOR_O_SSU_HIGHPRIO_ERROR_ADDRESS);
    nmiStatus->SsuEaSts.LowPriErrAddr  = 0x0U;
    nmiStatus->SsuEaSts.ErrorType      = HWREG(ERRORAGGREGATOR_BASE + ERROR_AGGREGATOR_O_SSU_ERROR_TYPE);
    nmiStatus->SsuEaSts.PcAddr         = 0x0U;

    //
    //  Ethercat
    //
    nmiStatus->EthercatEaSts.HighPriErrAddr =
        HWREG(ERRORAGGREGATOR_BASE + ERROR_AGGREGATOR_O_ETHERCAT_HIGHPRIO_ERROR_ADDRESS);
    nmiStatus->EthercatEaSts.LowPriErrAddr = 0x0U;
    nmiStatus->EthercatEaSts.ErrorType     = HWREG(ERRORAGGREGATOR_BASE + ERROR_AGGREGATOR_O_ETHERCAT_ERROR_TYPE);
    nmiStatus->EthercatEaSts.PcAddr        = 0x0U;

    //
    //  Clear ESM status for all CPUs
    //  -> Write 1 to status register to clear
    //
    for (grp = 0U; grp < DEVICESUPPORT_ESM_NUM_GROUPS; grp++)
    {
        HWREG(ESMCPU1_BASE + ESM_CPU_O_STS(grp))   = 0xFFFFFFFFU;
        HWREG(ESMCPU2_BASE + ESM_CPU_O_STS(grp))   = 0xFFFFFFFFU;
        HWREG(ESMCPU3_BASE + ESM_CPU_O_STS(grp))   = 0xFFFFFFFFU;
        HWREG(ESMSYSTEM_BASE + ESM_SYS_O_STS(grp)) = 0xFFFFFFFFU;
    }

    //
    //  Clear EA status
    //
    //
    //  CPU
    //
    cpuBaseAddr = ERRORAGGREGATOR_BASE + (0U * DEVICESUPPORT_EA_CPU_REG_OFFSET);
    HWREG(cpuBaseAddr + ERROR_AGGREGATOR_O_CPU1_PR_ERROR_TYPE_CLR)  = 0xFFFFFFFFU;
    HWREG(cpuBaseAddr + ERROR_AGGREGATOR_O_CPU1_DR1_ERROR_TYPE_CLR) = 0xFFFFFFFFU;
    HWREG(cpuBaseAddr + ERROR_AGGREGATOR_O_CPU1_DR2_ERROR_TYPE_CLR) = 0xFFFFFFFFU;
    HWREG(cpuBaseAddr + ERROR_AGGREGATOR_O_CPU1_DW_ERROR_TYPE_CLR)  = 0xFFFFFFFFU;
    HWREG(cpuBaseAddr + ERROR_AGGREGATOR_O_CPU1_INT_ERROR_TYPE_CLR) = 0xFFFFFFFFU;

    cpuBaseAddr = ERRORAGGREGATOR_BASE + (1U * DEVICESUPPORT_EA_CPU_REG_OFFSET);
    HWREG(cpuBaseAddr + ERROR_AGGREGATOR_O_CPU1_PR_ERROR_TYPE_CLR)  = 0xFFFFFFFFU;
    HWREG(cpuBaseAddr + ERROR_AGGREGATOR_O_CPU1_DR1_ERROR_TYPE_CLR) = 0xFFFFFFFFU;
    HWREG(cpuBaseAddr + ERROR_AGGREGATOR_O_CPU1_DR2_ERROR_TYPE_CLR) = 0xFFFFFFFFU;
    HWREG(cpuBaseAddr + ERROR_AGGREGATOR_O_CPU1_DW_ERROR_TYPE_CLR)  = 0xFFFFFFFFU;
    HWREG(cpuBaseAddr + ERROR_AGGREGATOR_O_CPU1_INT_ERROR_TYPE_CLR) = 0xFFFFFFFFU;

    cpuBaseAddr = ERRORAGGREGATOR_BASE + (2U * DEVICESUPPORT_EA_CPU_REG_OFFSET);
    HWREG(cpuBaseAddr + ERROR_AGGREGATOR_O_CPU1_PR_ERROR_TYPE_CLR)  = 0xFFFFFFFFU;
    HWREG(cpuBaseAddr + ERROR_AGGREGATOR_O_CPU1_DR1_ERROR_TYPE_CLR) = 0xFFFFFFFFU;
    HWREG(cpuBaseAddr + ERROR_AGGREGATOR_O_CPU1_DR2_ERROR_TYPE_CLR) = 0xFFFFFFFFU;
    HWREG(cpuBaseAddr + ERROR_AGGREGATOR_O_CPU1_DW_ERROR_TYPE_CLR)  = 0xFFFFFFFFU;
    HWREG(cpuBaseAddr + ERROR_AGGREGATOR_O_CPU1_INT_ERROR_TYPE_CLR) = 0xFFFFFFFFU;

    //
    //  RTDMA
    //
    rtdmaBaseAddr = ERRORAGGREGATOR_BASE + (0U * DEVICESUPPORT_EA_RTDMA_REG_OFFSET);
    HWREG(rtdmaBaseAddr + ERROR_AGGREGATOR_O_RTDMA1_DR_ERROR_TYPE_CLR) = 0xFFFFFFFFU;
    HWREG(rtdmaBaseAddr + ERROR_AGGREGATOR_O_RTDMA1_DW_ERROR_TYPE_CLR) = 0xFFFFFFFFU;

    rtdmaBaseAddr = ERRORAGGREGATOR_BASE + (1U * DEVICESUPPORT_EA_RTDMA_REG_OFFSET);
    HWREG(rtdmaBaseAddr + ERROR_AGGREGATOR_O_RTDMA1_DR_ERROR_TYPE_CLR) = 0xFFFFFFFFU;
    HWREG(rtdmaBaseAddr + ERROR_AGGREGATOR_O_RTDMA1_DW_ERROR_TYPE_CLR) = 0xFFFFFFFFU;

    //
    //  SSU
    //
    HWREG(ERRORAGGREGATOR_BASE + ERROR_AGGREGATOR_O_SSU_ERROR_TYPE_CLR) = 0xFFFFFFFFU;

    //
    //  Ethercat
    //
    HWREG(ERRORAGGREGATOR_BASE + ERROR_AGGREGATOR_O_ETHERCAT_ERROR_TYPE_CLR) = 0xFFFFFFFFU;
}

#define DEVICESUPPORT_STOP_SEC_CODE
#include "DeviceSupport_MemMap.h"

/*********************************************************************************************************************
 *  Local Functions Definition
 *********************************************************************************************************************/
#ifdef _FLASH
__attribute__((section(".TI.ramfunc.link2"))) static void Flash_InitModule(uint16 waitstates)
{
    if ((waitstates <= 0xFU) && (waitstates >= 0x1U))
    {
        //
        // Disable data cache, code cache, prefetch, and data preread before changing wait states
        //
        Flash_ConfigFRI(FLS_FLASH_FRI1, FLASH_DATAPREREAD_DISABLE | FLASH_CODECACHE_DISABLE | FLASH_DATACACHE_DISABLE |
                                            FLASH_PREFETCH_DISABLE);
        Flash_ConfigFRI(FLS_FLASH_FRI2, FLASH_DATAPREREAD_DISABLE | FLASH_CODECACHE_DISABLE | FLASH_DATACACHE_DISABLE |
                                            FLASH_PREFETCH_DISABLE);
        Flash_ConfigFRI(FLS_FLASH_FRI3, FLASH_DATAPREREAD_DISABLE | FLASH_CODECACHE_DISABLE | FLASH_DATACACHE_DISABLE |
                                            FLASH_PREFETCH_DISABLE);
        Flash_ConfigFRI(FLS_FLASH_FRI4, FLASH_DATAPREREAD_DISABLE | FLASH_CODECACHE_DISABLE | FLASH_DATACACHE_DISABLE |
                                            FLASH_PREFETCH_DISABLE);

        //
        // Set waitstates according to frequency.
        //
        Flash_SetWaitstates(waitstates);

        //
        // Configure TRIMCOMMITREAD and TRIMCOMMITOTHER in TRIMCOMMIT register
        //
        Flash_WriteTrims(ASYSCTL_O_FLASHTRIMCOMMIT, ASYSCTL_FLASHTRIMCOMMIT_FLC0TRIMCOMMITREAD, 0,
                         ASYSCTL_FLASHTRIMCOMMIT_FLC0TRIMCOMMITREAD);
        Flash_WriteTrims(ASYSCTL_O_FLASHTRIMCOMMIT, ASYSCTL_FLASHTRIMCOMMIT_FLC0TRIMCOMMITOTHER, 0,
                         ASYSCTL_FLASHTRIMCOMMIT_FLC0TRIMCOMMITOTHER);

        Flash_WriteTrims(ASYSCTL_O_FLASHTRIMCOMMIT, ASYSCTL_FLASHTRIMCOMMIT_FLC1TRIMCOMMITREAD, 0,
                         ASYSCTL_FLASHTRIMCOMMIT_FLC1TRIMCOMMITREAD);
        Flash_WriteTrims(ASYSCTL_O_FLASHTRIMCOMMIT, ASYSCTL_FLASHTRIMCOMMIT_FLC1TRIMCOMMITOTHER, 0,
                         ASYSCTL_FLASHTRIMCOMMIT_FLC1TRIMCOMMITOTHER);

        Flash_WriteTrims(ASYSCTL_O_FLASHTRIMCOMMIT, ASYSCTL_FLASHTRIMCOMMIT_FLC2TRIMCOMMITREAD, 0,
                         ASYSCTL_FLASHTRIMCOMMIT_FLC2TRIMCOMMITREAD);
        Flash_WriteTrims(ASYSCTL_O_FLASHTRIMCOMMIT, ASYSCTL_FLASHTRIMCOMMIT_FLC2TRIMCOMMITOTHER, 0,
                         ASYSCTL_FLASHTRIMCOMMIT_FLC2TRIMCOMMITOTHER);

        //
        // Enable data cache, code cache, prefetch, and data preread to improve performance of code
        // executed from flash.
        //
        Flash_ConfigFRI(FLS_FLASH_FRI1, FLASH_DATAPREREAD_ENABLE | FLASH_CODECACHE_ENABLE | FLASH_DATACACHE_ENABLE |
                                            FLASH_PREFETCH_ENABLE);
        Flash_ConfigFRI(FLS_FLASH_FRI2, FLASH_DATAPREREAD_ENABLE | FLASH_CODECACHE_ENABLE | FLASH_DATACACHE_ENABLE |
                                            FLASH_PREFETCH_ENABLE);
        Flash_ConfigFRI(FLS_FLASH_FRI3, FLASH_DATAPREREAD_ENABLE | FLASH_CODECACHE_ENABLE | FLASH_DATACACHE_ENABLE |
                                            FLASH_PREFETCH_ENABLE);
        Flash_ConfigFRI(FLS_FLASH_FRI4, FLASH_DATAPREREAD_ENABLE | FLASH_CODECACHE_ENABLE | FLASH_DATACACHE_ENABLE |
                                            FLASH_PREFETCH_ENABLE);

        //
        // Force a pipeline flush to ensure that the write to the last register
        // configured occurs before returning.
        //

        FLASH_DELAY_CONFIG;
    }
}
#endif

#ifdef MULTICORE_ENABLE_CPU3

#define DEVICESUPPORT_START_SEC_CODE
#include "DeviceSupport_MemMap.h"

void DeviceSupport_ConfigBootAddress(DEVICESUPPORT_SSU_CPUID cpu, uint32 addr, DEVICESUPPORT_SSU_Link link)
{
    if (cpu == SSU_CPU2)
    {
        HWREG(SSUCPU2CFG_BASE + SSU_O_RST_VECT) = addr;
        HWREG(SSUCPU2CFG_BASE + SSU_O_RST_LINK) = link;
    }
    else if (cpu == SSU_CPU3)
    {
        HWREG(SSUCPU3CFG_BASE + SSU_O_RST_VECT) = (uint32)addr;
        HWREG(SSUCPU3CFG_BASE + SSU_O_RST_LINK) = link;
    }
    else
    {
        //
        // Invalid option
        //
    }
}

void DeviceSupport_ControlCPUReset(DEVICESUPPORT_SSU_CPUID cpu, DEVICESUPPORT_SSU_CoreReset control)
{
    if (cpu == SSU_CPU2)
    {
        HWREG(SSUCPU2CFG_BASE + SSU_O_CPU_RST_CTRL) = control;
    }
    else if (cpu == SSU_CPU3)
    {
        HWREG(SSUCPU3CFG_BASE + SSU_O_CPU_RST_CTRL) = control;
    }
    else
    {
        //
        // Invalid option
        //
    }
}

#define DEVICESUPPORT_STOP_SEC_CODE
#include "DeviceSupport_MemMap.h"

static inline boolean DeviceSupport_IsCPU3Reset()
{
    return ((HWREGH(DEVCFG_BASE + SYSCTL_O_RSTSTAT) & SYSCTL_RSTSTAT_CPU3) == 0U);
}

#endif

#define DEVICESUPPORT_START_SEC_CODE
#include "DeviceSupport_MemMap.h"

void DeviceSupport_EmulateDevice(Device_PartNumber partNumber)
{
    //
    // Update the MCUCNF registers value for different GPNs
    //

    switch (partNumber)
    {
        case DEVICE_F29H859TU8Q:
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF1)  = 0x0U;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF2)  = 0x3FFFFU;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF4)  = 0x3FU;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF7)  = 0x3F0000U;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF10) = 0x3F0U;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF13) = 0x1FU;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF14) = 0xFFFU;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF16) = 0x30000U;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF17) = 0x3FU;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF18) = 0xF000FU;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF19) = 0x3U;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF23) = 0x0U;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF26) = 0xFFFFFFU;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF31) = 0x3FFFFU;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF64) = 0x18U;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF65) = 0xFFFFF33U;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF74) = 0xFFFFU;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF76) = 0xFFFFU;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF78) = 0xFFU;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF79) = 0xFFFFU;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF81) = 0xFFFFU;
            break;
        case DEVICE_F29H859TM8Q:
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF1)  = 0x0U;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF2)  = 0x3FFFFU;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF4)  = 0x3FU;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF7)  = 0x3F0000U;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF10) = 0x3F0U;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF13) = 0x1FU;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF14) = 0xFFFU;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF16) = 0x30000U;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF17) = 0x3FU;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF18) = 0xF000FU;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF19) = 0x3U;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF23) = 0x0U;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF26) = 0xFFFFFFU;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF31) = 0x3FFFFU;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF64) = 0x18U;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF65) = 0xFFFFF33U;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF74) = 0xFFU;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF76) = 0xFFU;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF78) = 0xFFU;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF79) = 0xFFU;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF81) = 0xFFU;
            break;
        case DEVICE_F29H859DU6Q:
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF1)  = 0x0U;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF2)  = 0x3FFFFU;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF4)  = 0x3FU;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF7)  = 0x3F0000U;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF10) = 0x3F0U;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF13) = 0x1FU;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF14) = 0xFFFU;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF16) = 0x30000U;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF17) = 0x3FU;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF18) = 0xF000FU;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF19) = 0x3U;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF23) = 0x0U;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF26) = 0xFFFFFFU;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF31) = 0x3FFFFU;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF64) = 0x10U;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF65) = 0xFFFFF33U;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF74) = 0xFFFFU;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF76) = 0xFFFFU;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF78) = 0xFFU;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF79) = 0xFFFFU;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF81) = 0xFFFFU;
            break;
        case DEVICE_F29P589DU5Q:
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF1)  = 0x0U;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF2)  = 0xFFFU;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF4)  = 0xFU;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF7)  = 0xF0000U;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF10) = 0xF0U;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF13) = 0x1FU;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF14) = 0xFFFU;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF16) = 0x30000U;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF17) = 0xFU;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF18) = 0x70007U;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF19) = 0x3U;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF23) = 0x0U;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF26) = 0xFFFFFFU;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF31) = 0x3FFFFU;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF64) = 0x8U;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF65) = 0xFF33U;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF74) = 0xFFFFU;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF76) = 0xFFFFU;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF78) = 0xFFU;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF79) = 0xFFFFU;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF81) = 0xFFFFU;
            break;
        case DEVICE_F29P589DM5Q:
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF1)  = 0x0U;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF2)  = 0xFFFU;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF4)  = 0xFU;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF7)  = 0xF0000U;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF10) = 0xF0U;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF13) = 0x1FU;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF14) = 0xFFFU;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF16) = 0x30000U;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF17) = 0xFU;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF18) = 0x70007U;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF19) = 0x3U;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF23) = 0x0U;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF26) = 0xFFFFFFU;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF31) = 0x3FFFFU;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF64) = 0x8U;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF65) = 0xFF33U;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF74) = 0xFFFFU;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF76) = 0xFFFFU;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF78) = 0xFFU;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF79) = 0x0U;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF81) = 0x0U;
            break;
        case DEVICE_F29P329SJ1Q:
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF1)  = 0x0U;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF2)  = 0x1FFU;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF4)  = 0xFU;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF7)  = 0x30000U;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF10) = 0x70U;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF13) = 0x7U;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF14) = 0x1U;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF16) = 0x0U;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF17) = 0x0U;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF18) = 0x30003U;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF19) = 0x3U;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF23) = 0x0U;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF26) = 0xFFFFFFU;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF31) = 0x3FFFFU;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF64) = 0x8U;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF65) = 0xFF33U;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF74) = 0xFFU;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF76) = 0xFFU;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF78) = 0xFU;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF79) = 0x0U;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF81) = 0x0U;
            break;
        case DEVICE_F29P329SM1Q:
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF1)  = 0x0U;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF2)  = 0x1FFU;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF4)  = 0xFU;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF7)  = 0x30000U;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF10) = 0x70U;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF13) = 0x7U;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF14) = 0x1U;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF16) = 0x0U;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF17) = 0x0U;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF18) = 0x30003U;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF19) = 0x3U;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF23) = 0x0U;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF26) = 0xFFFFFFU;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF31) = 0x3FFFFU;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF64) = 0x8U;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF65) = 0xFF33U;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF74) = 0xFFFFU;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF76) = 0xFFFFU;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF78) = 0xFU;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF79) = 0x0U;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF81) = 0x0U;
            break;
        case DEVICE_F29P329SM2Q:
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF1)  = 0x0U;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF2)  = 0x1FFU;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF4)  = 0xFU;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF7)  = 0x30000U;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF10) = 0x70U;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF13) = 0xFU;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF14) = 0xFU;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF16) = 0x0U;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF17) = 0x0U;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF18) = 0x30003U;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF19) = 0x3U;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF23) = 0x0U;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF26) = 0xFFFFFFU;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF31) = 0x3FFFFU;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF64) = 0x8U;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF65) = 0xFF33U;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF74) = 0xFFFFU;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF76) = 0xFFFFU;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF78) = 0xFU;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF79) = 0x0U;
            HWREG(DEVCFG_BASE + SYSCTL_O_MCUCNF81) = 0x0U;
            break;
        default:
            break;
    }
}

#define DEVICESUPPORT_STOP_SEC_CODE
#include "DeviceSupport_MemMap.h"

/*********************************************************************************************************************
 *  End of File: DeviceSupport.c
 *********************************************************************************************************************/

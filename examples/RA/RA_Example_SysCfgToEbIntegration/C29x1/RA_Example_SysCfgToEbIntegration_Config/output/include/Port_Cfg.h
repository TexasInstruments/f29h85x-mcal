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
 *  File:       Port_Cfg.h
 *  Project:    C29x MCAL
 *  Module:     Port Driver
 *  Generator:  Elektrobit Tresos
 *
 *  Description:  This file contains generated configuration data
 *                                                                   
 *********************************************************************************************************************/
/* ECUCs and Private Configuration JIRA IDs */
/*
 *Design: MCAL-22324,MCAL-22369,MCAL-22370,MCAL-22371,MCAL-22372,MCAL-22414,MCAL-29443
 */
#ifndef PORT_CFG_H
#define PORT_CFG_H
/**
 * \addtogroup PORT
 * @{
 */
#ifdef __cplusplus
extern "C" {
#endif

#ifndef DOXYGEN_SHOULD_SKIP_THIS 
/*********************************************************************************************************************
 * Header Files
 *********************************************************************************************************************/
#include "hw_asysctl.h"

/*********************************************************************************************************************
 * Version Check (if required)
 *********************************************************************************************************************/

/*********************************************************************************************************************
 * Exported Preprocessor #define Constants
 *********************************************************************************************************************/
/*****************************************************************************
 *
 * \brief Port Driver Configuration SW Version Info.
 *
 *****************************************************************************/
/** \brief Port configuration Major Version. */
#define PORT_CFG_MAJOR_VERSION           (4U)
/** \brief Port configuration Minor Version. */
#define PORT_CFG_MINOR_VERSION           (1U)
/** \brief Port configuration Patch Version. */
#define PORT_CFG_PATCH_VERSION           (0U)


/*****************************************************************************
 *
 * \brief PORT Build Variant.
 *  Build variants.(i.e Pre-compile,Post-build)
 *
 *****************************************************************************/
#define PORT_CFG_PRE_COMPILE_VARIANT         (STD_ON)

/*****************************************************************************
 *
 * \brief Enable/Disable development error detection.
 *
 *****************************************************************************/
#define PORT_CFG_DEV_ERROR_DETECT            (STD_OFF) 

/*****************************************************************************
 *
 * \brief Enable/Disable Port_SetPinDirection().
 *
 *****************************************************************************/
#define PORT_CFG_SET_PIN_DIRECTION_API       (STD_ON) 

/*****************************************************************************
 *
 * \brief Enable/Disable Port_SetPinMode().
 *
 *****************************************************************************/
#define PORT_CFG_SET_PIN_MODE_API            (STD_ON) 

/*****************************************************************************
 *
 * \brief Enable/Disable Port_GetVersionInfo().
 *
 *****************************************************************************/
#define PORT_CFG_GET_VERSION_INFO_API        (STD_OFF) 

/*****************************************************************************
 *
 * \brief Lock All Pins Configuration.
 *
 *****************************************************************************/
#define PORT_CONFIGURATION_LOCK_CRITICAL_REGISTERS        (STD_OFF) 

/*****************************************************************************
 * \brief Pre Compile config macro name.
 ****************************************************************************/
#define PORT_INIT_CONFIG_PC        Port_Config

/*****************************************************************************
 *
 * \brief Symbolic names for the individual port pins - INDEX.
 *
 *****************************************************************************/

#define PortConf_PortPin_myGPIO0      0U			/*~ASR~*/

#define PortConf_PortPin_myGPIO1      1U			/*~ASR~*/

#define PortConf_PortPin_myGPIO2      2U			/*~ASR~*/

#define PortConf_PortPin_myGPIO3      3U			/*~ASR~*/

#define PortConf_PortPin_myGPIO4      4U			/*~ASR~*/

#define PortConf_PortPin_myAIO0      5U			/*~ASR~*/

#define PortConf_PortPin_myAIO1      6U			/*~ASR~*/

#define PortConf_PortPin_myMCAN0_RX      7U			/*~ASR~*/

#define PortConf_PortPin_myMCAN0_TX      8U			/*~ASR~*/

#define PortConf_PortPin_myMCAN1_RX      9U			/*~ASR~*/

#define PortConf_PortPin_myMCAN1_TX      10U			/*~ASR~*/

#define PortConf_PortPin_mySPI0_PICO      11U			/*~ASR~*/

#define PortConf_PortPin_mySPI0_POCI      12U			/*~ASR~*/

#define PortConf_PortPin_mySPI0_CLK      13U			/*~ASR~*/

#define PortConf_PortPin_mySPI0_PTE      14U			/*~ASR~*/

#define PortConf_PortPin_mySPI1_PICO      15U			/*~ASR~*/

#define PortConf_PortPin_mySPI1_POCI      16U			/*~ASR~*/

#define PortConf_PortPin_mySPI1_CLK      17U			/*~ASR~*/

#define PortConf_PortPin_mySPI1_PTE      18U			/*~ASR~*/

#define PortConf_PortPin_myLIN0_RX      19U			/*~ASR~*/

#define PortConf_PortPin_myLIN0_TX      20U			/*~ASR~*/

#define PortConf_PortPin_myLIN1_RX      21U			/*~ASR~*/

#define PortConf_PortPin_myLIN1_TX      22U			/*~ASR~*/

#define PortConf_PortPin_myI2C0_SDA      23U			/*~ASR~*/

#define PortConf_PortPin_myI2C0_SCL      24U			/*~ASR~*/

#define PortConf_PortPin_myI2C1_SDA      25U			/*~ASR~*/

#define PortConf_PortPin_myI2C1_SCL      26U			/*~ASR~*/

#define PortConf_PortPin_myEPWM0_A      27U			/*~ASR~*/

#define PortConf_PortPin_myEPWM0_B      28U			/*~ASR~*/

#define PortConf_PortPin_myEPWM1_A      29U			/*~ASR~*/

#define PortConf_PortPin_myEPWM1_B      30U			/*~ASR~*/

#define PortConf_PortPin_mySENT0_SENT1      31U			/*~ASR~*/

#define PortConf_PortPin_mySENT1_SENT3      32U			/*~ASR~*/

#define PortConf_PortPin_myUART0_TX      33U			/*~ASR~*/

#define PortConf_PortPin_myUART0_RX      34U			/*~ASR~*/

#define PortConf_PortPin_myUART1_TX      35U			/*~ASR~*/

#define PortConf_PortPin_myUART1_RX      36U			/*~ASR~*/

#define PortConf_PortPin_myPMBUS0_ALERT      37U			/*~ASR~*/

#define PortConf_PortPin_myPMBUS0_CTL      38U			/*~ASR~*/

#define PortConf_PortPin_myPMBUS0_SCL      39U			/*~ASR~*/

#define PortConf_PortPin_myPMBUS0_SDA      40U			/*~ASR~*/

#define PortConf_PortPin_mySDFM0_C1      41U			/*~ASR~*/

#define PortConf_PortPin_mySDFM0_D1      42U			/*~ASR~*/

#define PortConf_PortPin_mySDFM0_C2      43U			/*~ASR~*/

#define PortConf_PortPin_mySDFM0_D2      44U			/*~ASR~*/

#define PortConf_PortPin_mySDFM0_C3      45U			/*~ASR~*/

#define PortConf_PortPin_mySDFM0_D3      46U			/*~ASR~*/

#define PortConf_PortPin_mySDFM0_C4      47U			/*~ASR~*/

#define PortConf_PortPin_mySDFM0_D4      48U			/*~ASR~*/

#define PortConf_PortPin_mySDFM1_C1      49U			/*~ASR~*/

#define PortConf_PortPin_mySDFM1_D1      50U			/*~ASR~*/

#define PortConf_PortPin_mySDFM1_C2      51U			/*~ASR~*/

#define PortConf_PortPin_mySDFM1_D2      52U			/*~ASR~*/

#define PortConf_PortPin_mySDFM1_C3      53U			/*~ASR~*/

#define PortConf_PortPin_mySDFM1_D3      54U			/*~ASR~*/

#define PortConf_PortPin_mySDFM1_C4      55U			/*~ASR~*/

#define PortConf_PortPin_mySDFM1_D4      56U			/*~ASR~*/

#define PortConf_PortPin_myFSITX0_D0      57U			/*~ASR~*/

#define PortConf_PortPin_myFSITX0_D1      58U			/*~ASR~*/

#define PortConf_PortPin_myFSITX0_CLK      59U			/*~ASR~*/

#define PortConf_PortPin_myFSIRX1_D0      60U			/*~ASR~*/

#define PortConf_PortPin_myFSIRX1_D1      61U			/*~ASR~*/

#define PortConf_PortPin_myFSIRX1_CLK      62U			/*~ASR~*/

#define PortConf_PortPin_myOUTPUTXBAR0_OUTPUTXBAR1      63U			/*~ASR~*/

#define PortConf_PortPin_myANALOGPinMux0_B13      64U			/*~ASR~*/

#define PortConf_PortPin_myANALOGPinMux0_C10      65U			/*~ASR~*/

#define PortConf_PortPin_myANALOGPinMux0_C11      66U			/*~ASR~*/

#define PortConf_PortPin_myANALOGPinMux0_C13      67U			/*~ASR~*/

#define PortConf_PortPin_myANALOGPinMux0_A12      68U			/*~ASR~*/

#define PortConf_PortPin_myANALOGPinMux0_A13      69U			/*~ASR~*/

#define PortConf_PortPin_myANALOGPinMux0_B12      70U			/*~ASR~*/

#define PortConf_PortPin_myANALOGPinMux0_B16      71U			/*~ASR~*/

#define PortConf_PortPin_myANALOGPinMux0_B17      72U			/*~ASR~*/

#define PortConf_PortPin_myANALOGPinMux0_C4      73U			/*~ASR~*/

#define PortConf_PortPin_myANALOGPinMux0_C5      74U			/*~ASR~*/

#define PortConf_PortPin_myANALOGPinMux0_C12      75U			/*~ASR~*/

#define PortConf_PortPin_myANALOGPinMux0_C16      76U			/*~ASR~*/

#define PortConf_PortPin_myANALOGPinMux0_C17      77U			/*~ASR~*/

#define PortConf_PortPin_myANALOGPinMux0_D10      78U			/*~ASR~*/

#define PortConf_PortPin_myANALOGPinMux0_D11      79U			/*~ASR~*/

#define PortConf_PortPin_myANALOGPinMux0_D12      80U			/*~ASR~*/

#define PortConf_PortPin_myANALOGPinMux0_D13      81U			/*~ASR~*/

#define PortConf_PortPin_myANALOGPinMux0_D16      82U			/*~ASR~*/

#define PortConf_PortPin_myANALOGPinMux0_D17      83U			/*~ASR~*/

#define PortConf_PortPin_myANALOGPinMux0_E10      84U			/*~ASR~*/

#define PortConf_PortPin_myANALOGPinMux0_E11      85U			/*~ASR~*/

#define PortConf_PortPin_myANALOGPinMux0_E12      86U			/*~ASR~*/

#define PortConf_PortPin_myANALOGPinMux0_E13      87U			/*~ASR~*/

#define PortConf_PortPin_myANALOGPinMux0_E16      88U			/*~ASR~*/

#define PortConf_PortPin_myANALOGPinMux0_E17      89U			/*~ASR~*/

#define PortConf_PortPin_myANALOGPinMux0_A8_GPIO226      90U			/*~ASR~*/

#define PortConf_PortPin_myANALOGPinMux0_A9_GPIO227      91U			/*~ASR~*/

#define PortConf_PortPin_myANALOGPinMux0_A10_GPIO228      92U			/*~ASR~*/

#define PortConf_PortPin_myANALOGPinMux0_A11_GPIO229      93U			/*~ASR~*/

#define PortConf_PortPin_myANALOGPinMux0_B8_GPIO232      94U			/*~ASR~*/

#define PortConf_PortPin_myANALOGPinMux0_B9_GPIO233      95U			/*~ASR~*/

#define PortConf_PortPin_myANALOGPinMux0_B10_GPIO234      96U			/*~ASR~*/

#define PortConf_PortPin_myANALOGPinMux0_B11_GPIO235      97U			/*~ASR~*/

#define PortConf_PortPin_myANALOGPinMux0_C6_GPIO236      98U			/*~ASR~*/

#define PortConf_PortPin_myANALOGPinMux0_C7_GPIO237      99U			/*~ASR~*/

#define PortConf_PortPin_myANALOGPinMux0_C8_GPIO238      100U			/*~ASR~*/

#define PortConf_PortPin_myANALOGPinMux0_A14_B14_C14_D14_E14      101U			/*~ASR~*/

#define PortConf_PortPin_myANALOGPinMux0_A15_B15_C15_D15_E15      102U			/*~ASR~*/

#define PortConf_PortPin_myANALOGPinMux0_A0_C24_DACA_OUT      103U			/*~ASR~*/

#define PortConf_PortPin_myANALOGPinMux0_A1_C25      104U			/*~ASR~*/

#define PortConf_PortPin_myANALOGPinMux0_A2_D24      105U			/*~ASR~*/

#define PortConf_PortPin_myANALOGPinMux0_A3_D25      106U			/*~ASR~*/

#define PortConf_PortPin_myANALOGPinMux0_A4_D28      107U			/*~ASR~*/

#define PortConf_PortPin_myANALOGPinMux0_A5_D29      108U			/*~ASR~*/

#define PortConf_PortPin_myANALOGPinMux0_A6_E24_GPIO224      109U			/*~ASR~*/

#define PortConf_PortPin_myANALOGPinMux0_A7_E25_GPIO225      110U			/*~ASR~*/

#define PortConf_PortPin_myANALOGPinMux0_B0_C26_VDAC      111U			/*~ASR~*/

#define PortConf_PortPin_myANALOGPinMux0_B1_C27      112U			/*~ASR~*/

#define PortConf_PortPin_myANALOGPinMux0_B2_D26      113U			/*~ASR~*/

#define PortConf_PortPin_myANALOGPinMux0_B3_D27      114U			/*~ASR~*/

#define PortConf_PortPin_myANALOGPinMux0_B4_D30      115U			/*~ASR~*/

#define PortConf_PortPin_myANALOGPinMux0_B5_D31      116U			/*~ASR~*/

#define PortConf_PortPin_myANALOGPinMux0_B6_E26_GPIO230      117U			/*~ASR~*/

#define PortConf_PortPin_myANALOGPinMux0_B7_E27_GPIO231      118U			/*~ASR~*/

#define PortConf_PortPin_myANALOGPinMux0_C0_E28      119U			/*~ASR~*/

#define PortConf_PortPin_myANALOGPinMux0_C1_E29      120U			/*~ASR~*/

#define PortConf_PortPin_myANALOGPinMux0_C2_E30      121U			/*~ASR~*/

#define PortConf_PortPin_myANALOGPinMux0_C3_E31      122U			/*~ASR~*/

#define PortConf_PortPin_myANALOGPinMux0_D0_B24      123U			/*~ASR~*/

#define PortConf_PortPin_myANALOGPinMux0_D1_B25      124U			/*~ASR~*/

#define PortConf_PortPin_myANALOGPinMux0_D2_B26      125U			/*~ASR~*/

#define PortConf_PortPin_myANALOGPinMux0_D4_B28_GPIO240      126U			/*~ASR~*/

#define PortConf_PortPin_myANALOGPinMux0_D5_B29_GPIO241      127U			/*~ASR~*/

#define PortConf_PortPin_myANALOGPinMux0_D6_B30_GPIO242      128U			/*~ASR~*/

#define PortConf_PortPin_myANALOGPinMux0_D7_B31_GPIO243      129U			/*~ASR~*/

#define PortConf_PortPin_myANALOGPinMux0_D8_C28_GPIO244      130U			/*~ASR~*/

#define PortConf_PortPin_myANALOGPinMux0_D9_C29_GPIO245      131U			/*~ASR~*/

#define PortConf_PortPin_myANALOGPinMux0_E2_A26      132U			/*~ASR~*/

#define PortConf_PortPin_myANALOGPinMux0_E3_A27      133U			/*~ASR~*/

#define PortConf_PortPin_myANALOGPinMux0_E4_A28_GPIO246      134U			/*~ASR~*/

#define PortConf_PortPin_myANALOGPinMux0_E6_A30_GPIO248      135U			/*~ASR~*/

#define PortConf_PortPin_myANALOGPinMux0_E7_A31_GPIO249      136U			/*~ASR~*/

#define PortConf_PortPin_myANALOGPinMux0_E8_C30      137U			/*~ASR~*/

#define PortConf_PortPin_myANALOGPinMux0_E9_C31      138U			/*~ASR~*/

#define PortConf_PortPin_JTAG_TDO      139U			/*~ASR~*/

#define PortConf_PortPin_JTAG_TDI      140U			/*~ASR~*/

/*********************************************************************************************************************
 * Exported Preprocessor #define Macros
 *********************************************************************************************************************/

/** \brief Port Driver Maximum number of modes per pin
 *
 *  Maximum number of runtime changeable port pin modes per pin
 *  This value is calculated based on actual configuration and is
 *  not the maximum number of modes supported by SoC (15)
 */
#define PORT_MAX_MUXMODE (1U)

#endif /* DOXYGEN_SHOULD_SKIP_THIS */
/*********************************************************************************************************************
 * Exported Type Declarations
 *********************************************************************************************************************/
/* Forward declaration of Port configuration structure */
struct Port_ConfigType_s;

/** \brief Enum of Port Pin Pad, Up/Down Type selection. */
/* 
*Design: MCAL-22391   
*/ 
typedef enum
{
    /** \brief Standard pad configuration with pull up disable */
    PORT_PIN_TYPE_STD = 1U,
    /** \brief Enable pull up for the pin */
    PORT_PIN_TYPE_PULLUP = 2U,
    /** \brief Standard pad configuration with pull up enable */
    PORT_PIN_TYPE_STD_PULLUP = 3U,
    /** \brief Open Drain pad configuration with pull up disable */
    PORT_PIN_TYPE_OPEN_DRAIN = 4U,
    /** \brief Open Drain pad configuration with pull up enable */
    PORT_PIN_TYPE_OPEN_DRAIN_PULLUP = 6U,
    /** \brief No pad configuration */
    PORT_PIN_TYPE_NA = 255U
} Port_PinPadConfigType;

/** \brief Values that can be passed to set qualification parameter to initialize MCU module. */
/* 
 *Design: MCAL-22392   
 */ 
typedef enum
{
    /** \brief Synchronization to SYSCLKOUT. */
    PORT_QUAL_SYNC,
    /** \brief Qualified with 3 samples. */
    PORT_QUAL_3SAMPLE,
    /** \brief Qualified with 6 samples. */
    PORT_QUAL_6SAMPLE,
    /** \brief No synchronization. */
    PORT_QUAL_ASYNC,
    /** \brief Invalid synchronization. */
    PORT_QUAL_NA
} Port_PinQualificationMode;

/** \brief Values that can be passed to select master core for MCU module.*/
/* 
 *Design: MCAL-22393   
 */
typedef enum
{
    /** \brief CPU1 selected as master core. */
    PORT_CORE_CPU1,
    /** \brief CPU2 selected as master core. */
    PORT_CORE_CPU2,
    /** \brief CPU3 selected as master core. */
    PORT_CORE_CPU3,
} Port_PinCoreSelect;

/** \brief Values that can be passed to set the mode in which Pin should operate.*/
/* 
 *Design: MCAL-22394   
 */
typedef enum
{
    /** \brief Pin is in digital mode. */
    PORT_ANALOG_DISABLED,
    /** \brief Pin is in analog mode. */
    PORT_ANALOG_ENABLED
} Port_AnalogModeType;

/** \brief Type for Pin Config Flag.
 * Pin config flags
 * Bit 0 - Is Pin configurable?
 * Bit 1 - Does Pin support Analog Mode?
 * Bit 2 - Does Pin operate in AGPIO mode? 
 * Bit 3 - Does Pin operate in AIO mode?
 * Bit 4 - Does Pin operate in GPIO mode? 
 *
 *****************************************************************************/
/* 
 *Design: MCAL-22398   
 */
typedef uint8 Port_PinConfigFlagType;  

/** \brief Controller Specific structure */
/* 
 *Design:   MCAL-22402   
 */
typedef struct
{    
    /** \brief Analog Mode of Pin */
    Port_AnalogModeType Port_AnalogMode;

    /** \brief Mux configuration of pin to be used in Port_Init() */
    uint32 Port_InitialMuxMode;

    /** \brief Type of Push/Pull or Open Drain selection */
    Port_PinPadConfigType Port_PinPadConfig;

    /** \brief Pin Mode for different sync modes. */
    Port_PinQualificationMode Port_PinQualification;

    /** \brief Qualification Period  */
    uint32 Port_PinQualificationPeriod;

    /** \brief Select master core */
    Port_PinCoreSelect Port_CoreSelect;

    /** \brief Pin config flags */
    Port_PinConfigFlagType Port_PinConfigFlags;
    
    /** \brief Enable pin as LPM */
    boolean Port_EnableWakeupPinLPM;

    /** \brief IO buffer drive strength selection for AGPIO pins (IODRVSEL bit).
     *         TRUE = high-drive, FALSE = normal-drive. */
    boolean Port_IOBufferDriveConfig;

    /** \brief IO buffer mode selection for AGPIO pins (IOMODESEL bit).
     *         TRUE = 1.8 V mode, FALSE = 3.3 V mode. */
    boolean Port_IOBufferModeConfig;

    /** \brief Pre-computed ASYSCTL IODRVSEL/IOMODESEL bit mask for this pin.
     *         Set to the matching ASYSCTL_IODRVSEL_GPIOxx constant by EB Tresos;
     *         0 if the pin is not AGPIO-capable. */
    uint32 Port_AGPIOBitMask;

} Port_ControllerSpecificType;

/** \brief ASysCtl global configuration for Port driver.
 *
 * Holds the global ASysCtl settings applied once during Port_Init().
 */
/*
 * Design: MCAL-22345
 */
typedef struct Port_ASysCtlConfigType_s
{
    /** \brief AGPIOFILTER 2-bit filter selection (0–3) applied to all AGPIO pins */
    uint8 Port_AGPIOFilter;

} Port_ASysCtlConfigType;

/*********************************************************************************************************************
 * Exported Object Declarations
 *********************************************************************************************************************/
/*****************************************************************************
 *
 * \brief Post build Port config pointer.
 *
 *****************************************************************************/

extern const struct Port_ConfigType_s Port_Config;


/*********************************************************************************************************************
 *  Exported Function Prototypes
 *********************************************************************************************************************/
 
/*********************************************************************************************************************
 *  Exported Inline Function Definitions and Function-Like Macros
 *********************************************************************************************************************/
 
#ifdef __cplusplus
}
#endif
/**
 * @}
 */
#endif /* PORT_CFG_H */
/*********************************************************************************************************************
 *  End of File: Port_Cfg.h
 *********************************************************************************************************************/

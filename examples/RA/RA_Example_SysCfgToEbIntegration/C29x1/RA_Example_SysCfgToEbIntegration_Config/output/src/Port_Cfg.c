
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
 *  File:       Port_Cfg.c
 *  Project:    C29x MCAL
 *  Module:     Port Driver
 *  Generator:  Elektrobit Tresos
 *
 *  Description:  This file contains generated pre compile configuration data
 *
 *********************************************************************************************************************/
/* ECUCs and Private Configuration JIRA IDs */
/*
 *Design: MCAL-22366,MCAL-22367,MCAL-22368,MCAL-22373,MCAL-22374,MCAL-22375,MCAL-22376,MCAL-22377,
 *Design: MCAL-22378,MCAL-22379,MCAL-22380,MCAL-22381,MCAL-22406,MCAL-22407,MCAL-22410,MCAL-23153,
 *Design: MCAL-23154,MCAL-23155,MCAL-23156,MCAL-23157,MCAL-23158,MCAL-23159,MCAL-23160
 */

 /*
 *Design: MCAL-22408
 */

/*********************************************************************************************************************
 * Header Files
 *********************************************************************************************************************/
#include "Port.h"
 
/*********************************************************************************************************************
 * Version Check (if required)
 *********************************************************************************************************************/
/*****************************************************************************
 *
 * AUTOSAR version information check.
 *
 *****************************************************************************/
#if ((PORT_SW_MAJOR_VERSION != (4U)) || (PORT_SW_MINOR_VERSION != (1U)))
   #error "Version numbers of Port_Cfg.c and Port.h are inconsistent!"
#endif

#if ((PORT_CFG_MAJOR_VERSION != (4U)) || (PORT_CFG_MINOR_VERSION != (1U)))
   #error "Version numbers of Port_Cfg.c and Port_Cfg.h are inconsistent!"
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
#define PORT_START_SEC_CONFIG_DATA
#include "Port_MemMap.h"


static CONST( Port_PinConfigType, PORT_CONFIG_DATA) Port_PortConfigSet_PinConfig[141] =
{
   
   {
    /* .Port_PhysicalPinId = H13U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)62U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_IN,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_DISABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_62_GPIO62,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_SYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(0UL<<1U)
                            |(0UL<<2U)
                            |(0UL<<3U)
                            |(1UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_62_GPIO62
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = C15U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)43U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_IN,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_DISABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_43_GPIO43,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_SYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(0UL<<1U)
                            |(0UL<<2U)
                            |(0UL<<3U)
                            |(1UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_43_GPIO43
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = B14U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)71U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_IN,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_DISABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_71_GPIO71,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_SYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(0UL<<1U)
                            |(0UL<<2U)
                            |(0UL<<3U)
                            |(1UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_71_GPIO71
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = A14U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)72U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_IN,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_DISABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_72_GPIO72,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_SYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU3,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(0UL<<1U)
                            |(0UL<<2U)
                            |(0UL<<3U)
                            |(1UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_72_GPIO72
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = B8U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)23U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_IN,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_DISABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_23_GPIO23,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_SYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU3,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(0UL<<1U)
                            |(0UL<<2U)
                            |(0UL<<3U)
                            |(1UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)ASYSCTL_IODRVSEL_GPIO23
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_23_GPIO23
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = P3U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)202U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_IN,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_DISABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_202_AIO202,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_SYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(1UL<<1U)
                            |(0UL<<2U)
                            |(1UL<<3U)
                            |(0UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_202_AIO202
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = P4U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)203U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_IN,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_DISABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_203_AIO203,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_SYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU3,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(1UL<<1U)
                            |(0UL<<2U)
                            |(1UL<<3U)
                            |(0UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_203_AIO203
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = A6U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)5U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_DISABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_5_MCANC_RX,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_ASYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(0UL<<1U)
                            |(0UL<<2U)
                            |(0UL<<3U)
                            |(1UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_5_GPIO5
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = D6U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)8U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_DISABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_8_MCANC_TX,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_ASYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(0UL<<1U)
                            |(0UL<<2U)
                            |(0UL<<3U)
                            |(1UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_8_GPIO8
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = D11U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)84U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_DISABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_84_MCANF_RX,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_ASYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(0UL<<1U)
                            |(0UL<<2U)
                            |(0UL<<3U)
                            |(1UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_84_GPIO84
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = B7U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)2U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_DISABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_2_MCANF_TX,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_ASYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(0UL<<1U)
                            |(0UL<<2U)
                            |(0UL<<3U)
                            |(1UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_2_GPIO2
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = C1U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)20U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_DISABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_20_SPIC_PICO,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_ASYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(0UL<<1U)
                            |(0UL<<2U)
                            |(0UL<<3U)
                            |(1UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_20_GPIO20
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = B5U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)101U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_DISABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_101_SPIC_POCI,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_ASYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(0UL<<1U)
                            |(0UL<<2U)
                            |(0UL<<3U)
                            |(1UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_101_GPIO101
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = L14U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)52U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_DISABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_52_SPIC_CLK,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_ASYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(0UL<<1U)
                            |(0UL<<2U)
                            |(0UL<<3U)
                            |(1UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_52_GPIO52
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = D16U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)103U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_DISABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_103_SPIC_PTE,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_ASYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(0UL<<1U)
                            |(0UL<<2U)
                            |(0UL<<3U)
                            |(1UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_103_GPIO103
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = B4U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)100U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_DISABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_100_SPIA_PICO,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_ASYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(0UL<<1U)
                            |(0UL<<2U)
                            |(0UL<<3U)
                            |(1UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_100_GPIO100
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = P14U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)33U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_DISABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_33_SPIA_POCI,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_ASYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(0UL<<1U)
                            |(0UL<<2U)
                            |(0UL<<3U)
                            |(1UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_33_GPIO33
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = D1U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)34U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_DISABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_34_SPIA_CLK,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_ASYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(0UL<<1U)
                            |(0UL<<2U)
                            |(0UL<<3U)
                            |(1UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_34_GPIO34
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = B1U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)19U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_DISABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_19_SPIA_PTE,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_ASYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(0UL<<1U)
                            |(0UL<<2U)
                            |(0UL<<3U)
                            |(1UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_19_GPIO19
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = C4U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)15U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_DISABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_15_LINA_RX,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_ASYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(0UL<<1U)
                            |(0UL<<2U)
                            |(0UL<<3U)
                            |(1UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)ASYSCTL_IODRVSEL_GPIO15
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_15_GPIO15
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = B6U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)6U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_DISABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_6_LINA_TX,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_ASYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(0UL<<1U)
                            |(0UL<<2U)
                            |(0UL<<3U)
                            |(1UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_6_GPIO6
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = D8U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)25U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_DISABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_25_LINB_RX,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_ASYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(0UL<<1U)
                            |(0UL<<2U)
                            |(0UL<<3U)
                            |(1UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_25_GPIO25
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = P12U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)239U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_DISABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_239_LINB_TX,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_ASYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(1UL<<1U)
                            |(1UL<<2U)
                            |(0UL<<3U)
                            |(0UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_239_GPIO239
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = P16U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)40U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_DISABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_40_I2CB_SDA,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD_PULLUP,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_ASYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(0UL<<1U)
                            |(0UL<<2U)
                            |(0UL<<3U)
                            |(1UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_40_GPIO40
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = E1U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)35U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_DISABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_35_I2CB_SCL,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD_PULLUP,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_ASYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(0UL<<1U)
                            |(0UL<<2U)
                            |(0UL<<3U)
                            |(1UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_35_GPIO35
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = C16U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)42U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_DISABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_42_I2CA_SDA,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD_PULLUP,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_ASYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(0UL<<1U)
                            |(0UL<<2U)
                            |(0UL<<3U)
                            |(1UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_42_GPIO42
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = F2U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)18U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_DISABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_18_I2CA_SCL,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD_PULLUP,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_ASYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(0UL<<1U)
                            |(0UL<<2U)
                            |(0UL<<3U)
                            |(1UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)ASYSCTL_IODRVSEL_GPIO18
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_18_GPIO18
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = A8U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)0U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_DISABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_0_EPWM1_A,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_SYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(0UL<<1U)
                            |(0UL<<2U)
                            |(0UL<<3U)
                            |(1UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_0_GPIO0
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = A7U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)1U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_DISABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_1_EPWM1_B,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_SYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(0UL<<1U)
                            |(0UL<<2U)
                            |(0UL<<3U)
                            |(1UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_1_GPIO1
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = E16U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)220U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_DISABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_220_EPWM6_A,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_SYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(0UL<<1U)
                            |(0UL<<2U)
                            |(0UL<<3U)
                            |(1UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_220_GPIO220
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = F16U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)221U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_DISABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_221_EPWM6_B,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_SYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(0UL<<1U)
                            |(0UL<<2U)
                            |(0UL<<3U)
                            |(1UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_221_GPIO221
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = K16U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)58U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_DISABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_58_SENT1,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_SYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(0UL<<1U)
                            |(0UL<<2U)
                            |(0UL<<3U)
                            |(1UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_58_GPIO58
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = A9U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)29U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_DISABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_29_SENT3,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_SYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(0UL<<1U)
                            |(0UL<<2U)
                            |(0UL<<3U)
                            |(1UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)ASYSCTL_IODRVSEL_GPIO29
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_29_GPIO29
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = G14U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)44U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_DISABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_44_UARTB_TX,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_ASYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(0UL<<1U)
                            |(0UL<<2U)
                            |(0UL<<3U)
                            |(1UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_44_GPIO44
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = G15U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)45U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_DISABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_45_UARTB_RX,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD_PULLUP,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_ASYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(0UL<<1U)
                            |(0UL<<2U)
                            |(0UL<<3U)
                            |(1UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_45_GPIO45
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = C9U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)27U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_DISABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_27_UARTA_TX,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_ASYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(0UL<<1U)
                            |(0UL<<2U)
                            |(0UL<<3U)
                            |(1UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_27_GPIO27
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = D9U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)28U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_DISABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_28_UARTA_RX,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD_PULLUP,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_ASYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(0UL<<1U)
                            |(0UL<<2U)
                            |(0UL<<3U)
                            |(1UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_28_GPIO28
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = A4U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)11U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_DISABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_11_PMBUSA_ALERT,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD_PULLUP,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_ASYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(0UL<<1U)
                            |(0UL<<2U)
                            |(0UL<<3U)
                            |(1UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_11_GPIO11
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = A3U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)12U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_DISABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_12_PMBUSA_CTL,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD_PULLUP,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_ASYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(0UL<<1U)
                            |(0UL<<2U)
                            |(0UL<<3U)
                            |(1UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_12_GPIO12
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = C5U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)10U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_DISABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_10_PMBUSA_SCL,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD_PULLUP,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_ASYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(0UL<<1U)
                            |(0UL<<2U)
                            |(0UL<<3U)
                            |(1UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)ASYSCTL_IODRVSEL_GPIO10
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_10_GPIO10
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = F1U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)22U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_DISABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_22_PMBUSA_SDA,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD_PULLUP,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_ASYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(0UL<<1U)
                            |(0UL<<2U)
                            |(0UL<<3U)
                            |(1UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)ASYSCTL_IODRVSEL_GPIO22
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_22_GPIO22
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = B2U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)17U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_DISABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_17_SD1_C1,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_SYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(0UL<<1U)
                            |(0UL<<2U)
                            |(0UL<<3U)
                            |(1UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_17_GPIO17
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = D5U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)16U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_DISABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_16_SD1_D1,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_SYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(0UL<<1U)
                            |(0UL<<2U)
                            |(0UL<<3U)
                            |(1UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_16_GPIO16
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = G13U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)66U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_DISABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_66_SD1_C2,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_SYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(0UL<<1U)
                            |(0UL<<2U)
                            |(0UL<<3U)
                            |(1UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_66_GPIO66
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = H16U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)65U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_DISABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_65_SD1_D2,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_SYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(0UL<<1U)
                            |(0UL<<2U)
                            |(0UL<<3U)
                            |(1UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_65_GPIO65
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = F13U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)127U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_DISABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_127_SD1_C3,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_SYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(0UL<<1U)
                            |(0UL<<2U)
                            |(0UL<<3U)
                            |(1UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_127_GPIO127
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = E14U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)38U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_DISABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_38_SD1_D3,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_SYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(0UL<<1U)
                            |(0UL<<2U)
                            |(0UL<<3U)
                            |(1UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_38_GPIO38
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = C14U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)70U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_DISABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_70_SD1_C4,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_SYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(0UL<<1U)
                            |(0UL<<2U)
                            |(0UL<<3U)
                            |(1UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_70_GPIO70
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = R6U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)195U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_DISABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_195_SD1_D4,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_SYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(1UL<<1U)
                            |(0UL<<2U)
                            |(1UL<<3U)
                            |(0UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_195_AIO195
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = M16U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)219U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_DISABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_219_SD2_C1,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_SYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(0UL<<1U)
                            |(0UL<<2U)
                            |(0UL<<3U)
                            |(1UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_219_GPIO219
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = N15U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)41U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_DISABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_41_SD2_D1,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_SYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(0UL<<1U)
                            |(0UL<<2U)
                            |(0UL<<3U)
                            |(1UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_41_GPIO41
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = J16U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)59U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_DISABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_59_SD2_C2,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_SYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(0UL<<1U)
                            |(0UL<<2U)
                            |(0UL<<3U)
                            |(1UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_59_GPIO59
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = B9U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)26U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_DISABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_26_SD2_D2,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_SYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(0UL<<1U)
                            |(0UL<<2U)
                            |(0UL<<3U)
                            |(1UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_26_GPIO26
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = J13U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)61U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_DISABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_61_SD2_C3,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_SYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(0UL<<1U)
                            |(0UL<<2U)
                            |(0UL<<3U)
                            |(1UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_61_GPIO61
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = R11U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)247U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_DISABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_247_SD2_D3,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_SYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(1UL<<1U)
                            |(1UL<<2U)
                            |(0UL<<3U)
                            |(0UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_247_GPIO247
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = J15U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)60U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_DISABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_60_SD2_C4,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_SYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(0UL<<1U)
                            |(0UL<<2U)
                            |(0UL<<3U)
                            |(1UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_60_GPIO60
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = A10U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)30U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_DISABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_30_SD2_D4,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_SYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(0UL<<1U)
                            |(0UL<<2U)
                            |(0UL<<3U)
                            |(1UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_30_GPIO30
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = B10U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)31U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_DISABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_31_FSITXD_D0,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_ASYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(0UL<<1U)
                            |(0UL<<2U)
                            |(0UL<<3U)
                            |(1UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_31_GPIO31
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = H14U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)63U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_DISABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_63_FSITXD_D1,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_ASYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(0UL<<1U)
                            |(0UL<<2U)
                            |(0UL<<3U)
                            |(1UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_63_GPIO63
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = H15U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)64U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_DISABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_64_FSITXD_CLK,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_ASYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(0UL<<1U)
                            |(0UL<<2U)
                            |(0UL<<3U)
                            |(1UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_64_GPIO64
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = C7U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)3U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_DISABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_3_FSIRXA_D0,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_ASYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(0UL<<1U)
                            |(0UL<<2U)
                            |(0UL<<3U)
                            |(1UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_3_GPIO3
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = D7U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)4U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_DISABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_4_FSIRXA_D1,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_ASYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(0UL<<1U)
                            |(0UL<<2U)
                            |(0UL<<3U)
                            |(1UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_4_GPIO4
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = A5U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)9U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_DISABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_9_FSIRXA_CLK,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_ASYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(0UL<<1U)
                            |(0UL<<2U)
                            |(0UL<<3U)
                            |(1UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_9_GPIO9
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = C8U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)24U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_DISABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_24_OUTPUTXBAR1,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_SYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(0UL<<1U)
                            |(0UL<<2U)
                            |(0UL<<3U)
                            |(1UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_24_GPIO24
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = J1U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)177U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_ENABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_MUXMODE_NA,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_SYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(1UL<<1U)
                            |(0UL<<2U)
                            |(1UL<<3U)
                            |(0UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_MUXMODE_NA
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = N8U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)186U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_ENABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_MUXMODE_NA,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_SYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(1UL<<1U)
                            |(0UL<<2U)
                            |(1UL<<3U)
                            |(0UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_MUXMODE_NA
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = P8U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)187U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_ENABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_MUXMODE_NA,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_SYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(1UL<<1U)
                            |(0UL<<2U)
                            |(1UL<<3U)
                            |(0UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_MUXMODE_NA
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = T8U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)189U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_ENABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_MUXMODE_NA,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_SYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(1UL<<1U)
                            |(0UL<<2U)
                            |(1UL<<3U)
                            |(0UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_MUXMODE_NA
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = K2U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)166U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_ENABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_MUXMODE_NA,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_SYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(1UL<<1U)
                            |(0UL<<2U)
                            |(1UL<<3U)
                            |(0UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_MUXMODE_NA
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = K1U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)167U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_ENABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_MUXMODE_NA,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_SYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(1UL<<1U)
                            |(0UL<<2U)
                            |(1UL<<3U)
                            |(0UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_MUXMODE_NA
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = J2U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)176U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_ENABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_MUXMODE_NA,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_SYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(1UL<<1U)
                            |(0UL<<2U)
                            |(1UL<<3U)
                            |(0UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_MUXMODE_NA
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = J4U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)178U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_ENABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_MUXMODE_NA,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_SYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(1UL<<1U)
                            |(0UL<<2U)
                            |(1UL<<3U)
                            |(0UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_MUXMODE_NA
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = J3U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)179U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_ENABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_MUXMODE_NA,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_SYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(1UL<<1U)
                            |(0UL<<2U)
                            |(1UL<<3U)
                            |(0UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_MUXMODE_NA
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = P5U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)184U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_ENABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_MUXMODE_NA,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_SYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(1UL<<1U)
                            |(0UL<<2U)
                            |(1UL<<3U)
                            |(0UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_MUXMODE_NA
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = N5U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)185U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_ENABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_MUXMODE_NA,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_SYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(1UL<<1U)
                            |(0UL<<2U)
                            |(1UL<<3U)
                            |(0UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_MUXMODE_NA
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = R8U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)188U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_ENABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_MUXMODE_NA,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_SYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(1UL<<1U)
                            |(0UL<<2U)
                            |(1UL<<3U)
                            |(0UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_MUXMODE_NA
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = N7U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)190U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_ENABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_MUXMODE_NA,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_SYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(1UL<<1U)
                            |(0UL<<2U)
                            |(1UL<<3U)
                            |(0UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_MUXMODE_NA
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = P7U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)191U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_ENABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_MUXMODE_NA,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_SYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(1UL<<1U)
                            |(0UL<<2U)
                            |(1UL<<3U)
                            |(0UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_MUXMODE_NA
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = N6U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)196U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_ENABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_MUXMODE_NA,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_SYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(1UL<<1U)
                            |(0UL<<2U)
                            |(1UL<<3U)
                            |(0UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_MUXMODE_NA
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = P6U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)197U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_ENABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_MUXMODE_NA,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_SYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(1UL<<1U)
                            |(0UL<<2U)
                            |(1UL<<3U)
                            |(0UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_MUXMODE_NA
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = M7U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)198U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_ENABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_MUXMODE_NA,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_SYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(1UL<<1U)
                            |(0UL<<2U)
                            |(1UL<<3U)
                            |(0UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_MUXMODE_NA
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = M6U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)199U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_ENABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_MUXMODE_NA,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_SYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(1UL<<1U)
                            |(0UL<<2U)
                            |(1UL<<3U)
                            |(0UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_MUXMODE_NA
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = R7U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)200U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_ENABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_MUXMODE_NA,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_SYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(1UL<<1U)
                            |(0UL<<2U)
                            |(1UL<<3U)
                            |(0UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_MUXMODE_NA
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = T7U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)201U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_ENABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_MUXMODE_NA,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_SYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(1UL<<1U)
                            |(0UL<<2U)
                            |(1UL<<3U)
                            |(0UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_MUXMODE_NA
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = R10U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)208U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_ENABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_MUXMODE_NA,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_SYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(1UL<<1U)
                            |(0UL<<2U)
                            |(1UL<<3U)
                            |(0UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_MUXMODE_NA
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = R9U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)209U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_ENABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_MUXMODE_NA,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_SYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(1UL<<1U)
                            |(0UL<<2U)
                            |(1UL<<3U)
                            |(0UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_MUXMODE_NA
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = P9U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)210U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_ENABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_MUXMODE_NA,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_SYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(1UL<<1U)
                            |(0UL<<2U)
                            |(1UL<<3U)
                            |(0UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_MUXMODE_NA
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = N9U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)211U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_ENABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_MUXMODE_NA,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_SYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(1UL<<1U)
                            |(0UL<<2U)
                            |(1UL<<3U)
                            |(0UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_MUXMODE_NA
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = P10U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)212U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_ENABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_MUXMODE_NA,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_SYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(1UL<<1U)
                            |(0UL<<2U)
                            |(1UL<<3U)
                            |(0UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_MUXMODE_NA
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = T11U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)213U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_ENABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_MUXMODE_NA,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_SYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(1UL<<1U)
                            |(0UL<<2U)
                            |(1UL<<3U)
                            |(0UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_MUXMODE_NA
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = H4U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)226U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_ENABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_MUXMODE_NA,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_SYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(1UL<<1U)
                            |(1UL<<2U)
                            |(0UL<<3U)
                            |(0UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_MUXMODE_NA
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = H3U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)227U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_ENABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_MUXMODE_NA,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_SYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(1UL<<1U)
                            |(1UL<<2U)
                            |(0UL<<3U)
                            |(0UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_MUXMODE_NA
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = G3U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)228U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_ENABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_MUXMODE_NA,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_SYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(1UL<<1U)
                            |(1UL<<2U)
                            |(0UL<<3U)
                            |(0UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_MUXMODE_NA
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = G4U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)229U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_ENABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_MUXMODE_NA,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_SYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(1UL<<1U)
                            |(1UL<<2U)
                            |(0UL<<3U)
                            |(0UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_MUXMODE_NA
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = H2U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)232U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_ENABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_MUXMODE_NA,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_SYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(1UL<<1U)
                            |(1UL<<2U)
                            |(0UL<<3U)
                            |(0UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_MUXMODE_NA
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = H1U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)233U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_ENABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_MUXMODE_NA,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_SYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(1UL<<1U)
                            |(1UL<<2U)
                            |(0UL<<3U)
                            |(0UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_MUXMODE_NA
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = G2U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)234U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_ENABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_MUXMODE_NA,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_SYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(1UL<<1U)
                            |(1UL<<2U)
                            |(0UL<<3U)
                            |(0UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_MUXMODE_NA
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = G1U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)235U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_ENABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_MUXMODE_NA,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_SYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(1UL<<1U)
                            |(1UL<<2U)
                            |(0UL<<3U)
                            |(0UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_MUXMODE_NA
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = M8U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)236U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_ENABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_MUXMODE_NA,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_SYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(1UL<<1U)
                            |(1UL<<2U)
                            |(0UL<<3U)
                            |(0UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_MUXMODE_NA
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = M9U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)237U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_ENABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_MUXMODE_NA,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_SYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(1UL<<1U)
                            |(1UL<<2U)
                            |(0UL<<3U)
                            |(0UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_MUXMODE_NA
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = N12U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)238U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_ENABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_MUXMODE_NA,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_SYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(1UL<<1U)
                            |(1UL<<2U)
                            |(0UL<<3U)
                            |(0UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_MUXMODE_NA
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = M3U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)168U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_ENABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_MUXMODE_NA,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_SYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(1UL<<1U)
                            |(0UL<<2U)
                            |(1UL<<3U)
                            |(0UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_MUXMODE_NA
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = M4U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)169U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_ENABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_MUXMODE_NA,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_SYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(1UL<<1U)
                            |(0UL<<2U)
                            |(1UL<<3U)
                            |(0UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_MUXMODE_NA
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = R1U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)160U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_ENABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_MUXMODE_NA,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_SYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(1UL<<1U)
                            |(0UL<<2U)
                            |(1UL<<3U)
                            |(0UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_MUXMODE_NA
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = P1U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)161U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_ENABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_MUXMODE_NA,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_SYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(1UL<<1U)
                            |(0UL<<2U)
                            |(1UL<<3U)
                            |(0UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_MUXMODE_NA
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = M1U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)162U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_ENABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_MUXMODE_NA,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_SYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(1UL<<1U)
                            |(0UL<<2U)
                            |(1UL<<3U)
                            |(0UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_MUXMODE_NA
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = M2U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)163U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_ENABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_MUXMODE_NA,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_SYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(1UL<<1U)
                            |(0UL<<2U)
                            |(1UL<<3U)
                            |(0UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_MUXMODE_NA
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = L2U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)164U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_ENABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_MUXMODE_NA,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_SYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(1UL<<1U)
                            |(0UL<<2U)
                            |(1UL<<3U)
                            |(0UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_MUXMODE_NA
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = L1U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)165U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_ENABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_MUXMODE_NA,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_SYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(1UL<<1U)
                            |(0UL<<2U)
                            |(1UL<<3U)
                            |(0UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_MUXMODE_NA
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = L5U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)224U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_ENABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_MUXMODE_NA,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_SYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(1UL<<1U)
                            |(1UL<<2U)
                            |(0UL<<3U)
                            |(0UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_MUXMODE_NA
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = K5U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)225U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_ENABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_MUXMODE_NA,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_SYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(1UL<<1U)
                            |(1UL<<2U)
                            |(0UL<<3U)
                            |(0UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_MUXMODE_NA
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = P2U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)170U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_ENABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_MUXMODE_NA,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_SYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(1UL<<1U)
                            |(0UL<<2U)
                            |(1UL<<3U)
                            |(0UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_MUXMODE_NA
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = N3U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)171U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_ENABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_MUXMODE_NA,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_SYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(1UL<<1U)
                            |(0UL<<2U)
                            |(1UL<<3U)
                            |(0UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_MUXMODE_NA
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = L4U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)172U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_ENABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_MUXMODE_NA,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_SYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(1UL<<1U)
                            |(0UL<<2U)
                            |(1UL<<3U)
                            |(0UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_MUXMODE_NA
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = L3U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)173U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_ENABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_MUXMODE_NA,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_SYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(1UL<<1U)
                            |(0UL<<2U)
                            |(1UL<<3U)
                            |(0UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_MUXMODE_NA
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = K4U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)174U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_ENABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_MUXMODE_NA,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_SYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(1UL<<1U)
                            |(0UL<<2U)
                            |(1UL<<3U)
                            |(0UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_MUXMODE_NA
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = K3U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)175U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_ENABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_MUXMODE_NA,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_SYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(1UL<<1U)
                            |(0UL<<2U)
                            |(1UL<<3U)
                            |(0UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_MUXMODE_NA
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = J5U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)230U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_ENABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_MUXMODE_NA,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_SYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(1UL<<1U)
                            |(1UL<<2U)
                            |(0UL<<3U)
                            |(0UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_MUXMODE_NA
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = H5U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)231U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_ENABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_MUXMODE_NA,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_SYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(1UL<<1U)
                            |(1UL<<2U)
                            |(0UL<<3U)
                            |(0UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_MUXMODE_NA
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = R2U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)180U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_ENABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_MUXMODE_NA,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_SYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(1UL<<1U)
                            |(0UL<<2U)
                            |(1UL<<3U)
                            |(0UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_MUXMODE_NA
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = T2U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)181U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_ENABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_MUXMODE_NA,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_SYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(1UL<<1U)
                            |(0UL<<2U)
                            |(1UL<<3U)
                            |(0UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_MUXMODE_NA
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = N4U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)182U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_ENABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_MUXMODE_NA,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_SYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(1UL<<1U)
                            |(0UL<<2U)
                            |(1UL<<3U)
                            |(0UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_MUXMODE_NA
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = M5U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)183U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_ENABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_MUXMODE_NA,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_SYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(1UL<<1U)
                            |(0UL<<2U)
                            |(1UL<<3U)
                            |(0UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_MUXMODE_NA
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = R3U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)192U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_ENABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_MUXMODE_NA,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_SYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(1UL<<1U)
                            |(0UL<<2U)
                            |(1UL<<3U)
                            |(0UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_MUXMODE_NA
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = T3U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)193U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_ENABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_MUXMODE_NA,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_SYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(1UL<<1U)
                            |(0UL<<2U)
                            |(1UL<<3U)
                            |(0UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_MUXMODE_NA
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = R5U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)194U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_ENABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_MUXMODE_NA,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_SYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(1UL<<1U)
                            |(0UL<<2U)
                            |(1UL<<3U)
                            |(0UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_MUXMODE_NA
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = N10U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)240U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_ENABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_MUXMODE_NA,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_SYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(1UL<<1U)
                            |(1UL<<2U)
                            |(0UL<<3U)
                            |(0UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_MUXMODE_NA
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = N11U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)241U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_ENABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_MUXMODE_NA,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_SYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(1UL<<1U)
                            |(1UL<<2U)
                            |(0UL<<3U)
                            |(0UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_MUXMODE_NA
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = T12U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)242U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_ENABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_MUXMODE_NA,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_SYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(1UL<<1U)
                            |(1UL<<2U)
                            |(0UL<<3U)
                            |(0UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_MUXMODE_NA
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = R12U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)243U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_ENABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_MUXMODE_NA,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_SYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(1UL<<1U)
                            |(1UL<<2U)
                            |(0UL<<3U)
                            |(0UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_MUXMODE_NA
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = R13U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)244U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_ENABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_MUXMODE_NA,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_SYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(1UL<<1U)
                            |(1UL<<2U)
                            |(0UL<<3U)
                            |(0UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_MUXMODE_NA
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = T13U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)245U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_ENABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_MUXMODE_NA,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_SYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(1UL<<1U)
                            |(1UL<<2U)
                            |(0UL<<3U)
                            |(0UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_MUXMODE_NA
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = T5U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)204U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_ENABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_MUXMODE_NA,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_SYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(1UL<<1U)
                            |(0UL<<2U)
                            |(1UL<<3U)
                            |(0UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_MUXMODE_NA
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = T6U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)205U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_ENABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_MUXMODE_NA,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_SYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(1UL<<1U)
                            |(0UL<<2U)
                            |(1UL<<3U)
                            |(0UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_MUXMODE_NA
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = P11U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)246U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_ENABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_MUXMODE_NA,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_SYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(1UL<<1U)
                            |(1UL<<2U)
                            |(0UL<<3U)
                            |(0UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_MUXMODE_NA
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = P13U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)248U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_ENABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_MUXMODE_NA,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_SYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(1UL<<1U)
                            |(1UL<<2U)
                            |(0UL<<3U)
                            |(0UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_MUXMODE_NA
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = N13U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)249U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_ENABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_MUXMODE_NA,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_SYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(1UL<<1U)
                            |(1UL<<2U)
                            |(0UL<<3U)
                            |(0UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_MUXMODE_NA
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = T10U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)206U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_ENABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_MUXMODE_NA,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_SYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(1UL<<1U)
                            |(0UL<<2U)
                            |(1UL<<3U)
                            |(0UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_MUXMODE_NA
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = T9U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)207U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_ENABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_MUXMODE_NA,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_SYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(1UL<<1U)
                            |(0UL<<2U)
                            |(1UL<<3U)
                            |(0UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_MUXMODE_NA
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = R14U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)223U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_DISABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_223_TDO,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_SYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(0UL<<1U)
                            |(0UL<<2U)
                            |(0UL<<3U)
                            |(1UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_223_GPIO223
        },
    }

   },
   
   {
    /* .Port_PhysicalPinId = T14U,    Physical Pin Number*/
	.Port_PinId = (Port_PinType)222U,
    .Port_PinDirection = (Port_PinDirectionType)PORT_PIN_NA,
    .Port_DirectionChangeable = (boolean) FALSE,
    .Port_ModeChangeable = (boolean) FALSE,
    .Port_PinLevelValue = (Port_PinLevelValueType)PORT_PIN_LEVEL_NA,
    .Port_ControllerSpecific =
    {
        .Port_AnalogMode = (Port_AnalogModeType)PORT_ANALOG_DISABLED,
        .Port_InitialMuxMode = (Port_PinType)PORT_PIN_222_TDI,
        .Port_PinPadConfig = (Port_PinPadConfigType)PORT_PIN_TYPE_STD,
        .Port_PinQualification = (Port_PinQualificationMode)PORT_QUAL_SYNC,
        .Port_PinQualificationPeriod = (uint32)1U,
        .Port_CoreSelect = (Port_PinCoreSelect)PORT_CORE_CPU1,
        .Port_PinConfigFlags = (Port_PinConfigFlagType)((1UL<<0U)
                            |(0UL<<1U)
                            |(0UL<<2U)
                            |(0UL<<3U)
                            |(1UL<<4U)),
        .Port_EnableWakeupPinLPM = (boolean) FALSE,
        .Port_IOBufferDriveConfig = (boolean) FALSE,
        .Port_IOBufferModeConfig = (boolean) FALSE,
        .Port_AGPIOBitMask = (uint32)0U
    },
    .Port_NumPortMuxModes = (uint32)1U,
    .Port_PinMode =
    {
        
        
        [0] = 
        {
        .Port_PinMuxMode = (Port_PinModeType)PORT_PIN_222_GPIO222
        },
    }

   },

};



static CONST(Port_ASysCtlConfigType, PORT_CONFIG_DATA) Port_PortConfigSet_ASysCtlConfig =
{
    .Port_AGPIOFilter = (uint8)0U
};



const struct Port_ConfigType_s Port_Config =
{
    .Port_PinConfig = (const Port_PinConfigType *)&Port_PortConfigSet_PinConfig[0],
    .Port_NumberOfPortPins = (Port_PinType)141U,
    .Port_ASysCtlConfig = &Port_PortConfigSet_ASysCtlConfig
};


/*********************************************************************************************************************
 * Local Object Definitions
 *********************************************************************************************************************/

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
#define PORT_STOP_SEC_CONFIG_DATA
#include "Port_MemMap.h"
/*********************************************************************************************************************
 *  End of File: Port_Cfg.c
 *********************************************************************************************************************/

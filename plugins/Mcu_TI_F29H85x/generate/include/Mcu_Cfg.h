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
 *  File:       Mcu_Cfg.h
 *  Generator:  Elektrobit Tresos
 *
 *  Description:  This file contains generated configuration data                                                     
 *********************************************************************************************************************/
#ifndef MCU_CFG_H
#define MCU_CFG_H

/**
 * \addtogroup MCU
 * @{
 */

#ifdef __cplusplus
extern "C" {
#endif

#ifndef DOXYGEN_SHOULD_SKIP_THIS
/*********************************************************************************************************************
 * Header Files
 *********************************************************************************************************************/

/*********************************************************************************************************************
 * Version Check (if required)
 *********************************************************************************************************************/

/*********************************************************************************************************************
 * Exported Preprocessor #define Constants
 *********************************************************************************************************************/
 
/*********************************************************************************************************************
 * \brief Mcu Driver Configuration SW Version Info.
 *********************************************************************************************************************/
#define MCU_CFG_MAJOR_VERSION               ([!"substring-before($moduleSoftwareVer,'.')"!]U)
#define MCU_CFG_MINOR_VERSION               ([!"substring-before(substring-after($moduleSoftwareVer,'.'),'.')"!]U)
#define MCU_CFG_PATCH_VERSION               ([!"substring-after(substring-after($moduleSoftwareVer,'.'),'.')"!]U)


/*********************************************************************************************************************
 * \brief MCU Build Variant.
 * Build variants.(i.e Precompile, postbuild or linktime)
 *********************************************************************************************************************/
[!SELECT "as:modconf('Mcu')[as:path(node:dtos(.))='/TI_F29H85x/Mcu']"!][!//
/*
 * Design: MCAL-21858
 */

/*
 * Design: MCAL-21784, MCAL-21857
 */
#define MCU_CFG_PRE_COMPILE_VARIANT   [!IF "IMPLEMENTATION_CONFIG_VARIANT = 'VariantPreCompile'"!](STD_ON)[!ELSE!](STD_OFF)[!ENDIF!]


[!IF "IMPLEMENTATION_CONFIG_VARIANT = 'VariantPreCompile'"!]
/* Pre Compile config macro name. */
[!LOOP "McuModuleConfiguration/*"!]
#define MCU_INIT_CONFIG_PC        Mcu_Config_[!"@name"!]
[!ENDLOOP!]
[!ENDIF!]


/* DEM Error Definitions */
/* DEM Error Codes */
/*********************************************************************************************************************
 * \brief Enable/Disable DEM.
 *********************************************************************************************************************/
#define MCU_CFG_DEM_ENABLE    [!IF "node:refexists(McuModuleConfiguration/*/McuDemEventParameterRefs/MCU_E_CLOCK_FAILURE)"!](STD_ON)[!ELSE!](STD_OFF)[!ENDIF!]

/*
 * Design: MCAL-21874, MCAL-21875
 */
[!IF "node:refexists(McuModuleConfiguration/*/McuDemEventParameterRefs/MCU_E_CLOCK_FAILURE)"!]
/** \brief MCU DEM Event Configuration: MCU Clock failed - AUTOSAR ECUC Driver SWS Item - ECUC_Mcu_00188*/
#define MCU_E_CLOCK_FAILURE  (DemConf_DemEventParameter_[!"node:name(node:ref(McuModuleConfiguration/*/McuDemEventParameterRefs/MCU_E_CLOCK_FAILURE))"!])
[!ENDIF!]

/*********************************************************************************************************************
 * \brief Enable/Disable Lock registers mechanism for clock configuration registers.
 *********************************************************************************************************************/
#define MCU_CLOCK_CONFIG_LOCK_CRITICAL_REGISTERS    [!IF "McuGeneralConfiguration/McuClockConfigLockCriticalRegisters = 'true'"!](STD_ON)[!ELSE!](STD_OFF)[!ENDIF!]

/*********************************************************************************************************************
 * \brief Enable/Disable Lock registers mechanism for cpu peripheral configuration registers.
 *********************************************************************************************************************/
#define MCU_CPU_PERIPHERAL_CONFIG_LOCK_CRITICAL_REGISTERS    [!IF "McuGeneralConfiguration/McuCpuPeripheralConfigLockCriticalRegisters = 'true'"!](STD_ON)[!ELSE!](STD_OFF)[!ENDIF!]

/*********************************************************************************************************************
 * \brief Enable/Disable Lock registers mechanism for cpu system registers.
 *********************************************************************************************************************/
#define MCU_CPU_SYSTEM_LOCK_CRITICAL_REGISTERS    [!IF "McuGeneralConfiguration/McuCpuSystemLockCriticalRegisters = 'true'"!](STD_ON)[!ELSE!](STD_OFF)[!ENDIF!]


/*********************************************************************************************************************
 * \brief Enable/Disable Development Error Detection.
 *********************************************************************************************************************/
/*
 * Design: MCAL-21859
 */
#define MCU_CFG_DEV_ERROR_DETECT    [!IF "McuGeneralConfiguration/McuDevErrorDetect = 'true'"!](STD_ON)[!ELSE!](STD_OFF)[!ENDIF!]

/*********************************************************************************************************************
 * \brief Enable/Disable Mcu_CheckRamState().
 *********************************************************************************************************************/
 /*
 * Design: MCAL-21860
 */
#define MCU_CFG_GET_RAM_STATE_API    [!IF "McuGeneralConfiguration/McuGetRamStateApi = 'true'"!](STD_ON)[!ELSE!](STD_OFF)[!ENDIF!]

/*********************************************************************************************************************
 * \brief Enable/Disable Mcu_InitClock().
 *********************************************************************************************************************/
/*
 * Design: MCAL-21861
 */
#define MCU_CFG_INIT_CLOCK_API    [!IF "McuGeneralConfiguration/McuInitClock = 'true'"!](STD_ON)[!ELSE!](STD_OFF)[!ENDIF!]

/*********************************************************************************************************************
 * \brief Enable/Disable PLL support
 *********************************************************************************************************************/
/*
 * Design: MCAL-21862
 */
#define MCU_CFG_NO_PLL    [!IF "McuGeneralConfiguration/McuNoPll = 'true'"!](STD_ON)[!ELSE!](STD_OFF)[!ENDIF!]

/*********************************************************************************************************************
 * \brief Enable/Disable Mcu_PerformReset().
 *********************************************************************************************************************/
/*
 * Design: MCAL-21863
 */
#define MCU_CFG_PERFORM_RESET_API    [!IF "McuGeneralConfiguration/McuPerformResetApi = 'true'"!](STD_ON)[!ELSE!](STD_OFF)[!ENDIF!]

/*********************************************************************************************************************
 * \brief Enable/Disable Mcu_GetVersionInfo().
 *********************************************************************************************************************/
/*
 * Design: MCAL-21864
 */
#define MCU_CFG_GET_VERSION_INFO_API    [!IF "McuGeneralConfiguration/McuVersionInfoApi = 'true'"!](STD_ON)[!ELSE!](STD_OFF)[!ENDIF!]

/**************************************************************************************************************************
 * \brief The following defines shall be used as input parameter for: Mcu_InitClock(), Mcu_InitRamSection(), Mcu_SetMode() .
 **************************************************************************************************************************/

/*********************************************************************************************************************
 * \brief Clock configuration.
 *********************************************************************************************************************/

/*<MCU_CFG_CLOCKUSERCONFIG_LIST>*/
[!LOOP "McuModuleConfiguration/*"!][!LOOP "McuClockSettingConfig/*"!]
#define McuConf_McuClockSettingConfig_[!"@name"!] ([!"McuClockSettingId"!]u) /*~ASR~*/
[!CR!][!ENDLOOP!][!ENDLOOP!]
/*</MCU_CFG_CLOCKUSERCONFIG_LIST>*/

/*********************************************************************************************************************
 * \brief RAM Section configuration
 *********************************************************************************************************************/
/*<MCU_CFG_RAMSECTIONUSERCONFIG_LIST>*/
[!LOOP "McuModuleConfiguration/*"!][!LOOP "McuRamSectorSettingConf/*"!]
#define [!"@name"!] ([!"@index"!]u) /*~ASR~*/
[!CR!][!ENDLOOP!][!ENDLOOP!]
/*</MCU_CFG_RAMSECTIONUSERCONFIG_LIST>*/

/*********************************************************************************************************************
 * \brief POWERMODE Section configuration
 *********************************************************************************************************************/
/*<MCU_CFG_POWERMODEUSERCONFIG_LIST>*/
[!LOOP "McuModuleConfiguration/*"!][!LOOP "McuModeSettingConf/*"!]
#define McuConf_McuModeSettingConf_[!"@name"!] ([!"@index"!]u) /*~ASR~*/
[!CR!][!ENDLOOP!][!ENDLOOP!]
/*</MCU_CFG_POWERMODEUSERCONFIG_LIST>*/

/*********************************************************************************************************************
 * \brief Published information Reset reasons configuration
 *********************************************************************************************************************/
/*<MCU_CFG_RESETREASONUSERCONFIG_LIST>*/

/*
 * Design: MCAL-21883, MCAL-21884, MCAL-21885
 */
[!LOOP "McuPublishedInformation/McuResetReasonConf/*"!]
#define McuConf_McuResetReasonConf_[!"@name"!] ([!"McuResetReason"!]u) /*~ASR~*/
[!CR!][!ENDLOOP!]

#endif /* DOXYGEN_SHOULD_SKIP_THIS */
/*********************************************************************************************************************
 * Exported Preprocessor #define Macros
 *********************************************************************************************************************/

/*********************************************************************************************************************
 * Exported Type Declarations
 *********************************************************************************************************************/
/* Forward declaration of Mcu configuration structure */
struct Mcu_ConfigType_s;

 /** \brief Structure for data pre-setting to be initialized */
typedef struct
{
    /** \brief Section Size */
    uint32                                Mcu_RamSectionBytes;  
    /** \brief RAM section base address */      
    P2VAR(uint8, AUTOMATIC, MCU_APPL_DATA) Mcu_RamSectionBaseAddress; 
    /** \brief RAM Default Value */
    uint8                                 Mcu_RamDefaultValue; 
    /** \brief RAM Section Write Size */      
    uint8                                 Mcu_RamSectionWriteSize;    

} Mcu_RamSectionConfigType;

/*********************************************************************************************************************
 *  \brief Pointer to RamConfig structure
 *********************************************************************************************************************/
/*
 * Design: MCAL-21931
 */
typedef P2CONST (Mcu_RamSectionConfigType, AUTOMATIC, MCU_CONFIG_DATA) Mcu_RamConfigPtrType;


/** \brief Type of the clock sources */
 /*
 * Design: MCAL-21933
 */
typedef enum
{
    /** \brief Internal Oscillator 2  */ 
    MCU_CLKSRC_OSC2      = 0x00,
    /** \brief External XTAL   */ 
    MCU_CLKSRC_XTAL      = 0x01,
    /** \brief External XTAL Single-ended mode  */ 
    MCU_CLKSRC_XTAL_SE   = 0x11,
    /** \brief Internal Oscillator 1  */ 
    MCU_CLKSRC_OSC1      = 0x02,
} Mcu_ClkSourceIdType;


/** \brief The following are clock sources available for Cpu Timer module */
/*
 * Design: MCAL-21940
 */
typedef enum
{
    /** \brief SYSCLK (default on reset)  */ 
    MCU_CPUTIMERCLKSRC_SYSCLK  = 0U,
    /** \brief Internal Oscillator 1  */ 
    MCU_CPUTIMERCLKSRC_INTOSC1 = 1U,
    /** \brief Internal Oscillator 2   */ 
    MCU_CPUTIMERCLKSRC_INTOSC2 = 2U,
    /** \brief External Oscillator (XTAL) */ 
    MCU_CPUTIMERCLKSRC_XTAL    = 3U,
    MCU_CPUTIMERCLKSRC_MAX
} Mcu_CpuTimerClkSrc;


/** \brief The following are clock sources available for MCAN module. */
 /*
 * Design: MCAL-21939
 */
typedef enum
{
    /** \brief SYSCLK (default on reset)  */
    MCU_MCANCLKSRC_PERxSYSCLK = 0U,
    /** \brief SYSCLK (default on reset)  */
    MCU_MCANCLKSRC_AUXCLKIN   = 2U,
    /** \brief Raw PLL Clock  */
    MCU_MCANCLKSRC_PLLRAWCLK  = 3U,
    MCU_MCANCLKSRC_MAX
} Mcu_MCanClkSrc;


/** \brief The following are dividers available for MCAN module. */
typedef enum
{
    /** \brief MCAN clock =  MCAN clock source / 1 */ 
    MCU_MCANCLK_DIV_1  = 0x0,
    /** \brief MCAN clock =  MCAN clock source / 2 */     
    MCU_MCANCLK_DIV_2  = 0x1,
    /** \brief MCAN clock =  MCAN clock source / 3 */      
    MCU_MCANCLK_DIV_3  = 0x2, 
    /** \brief MCAN clock =  MCAN clock source / 4 */    
    MCU_MCANCLK_DIV_4  = 0x3, 
    /** \brief MCAN clock =  MCAN clock source / 5 */    
    MCU_MCANCLK_DIV_5  = 0x4,  
    /** \brief MCAN clock =  MCAN clock source / 6 */   
    MCU_MCANCLK_DIV_6  = 0x5,  
    /** \brief MCAN clock =  MCAN clock source / 7 */  
    MCU_MCANCLK_DIV_7  = 0x6,
    /** \brief MCAN clock =  MCAN clock source / 8 */   
    MCU_MCANCLK_DIV_8  = 0x7, 
    /** \brief MCAN clock =  MCAN clock source / 9 */   
    MCU_MCANCLK_DIV_9  = 0x8,  
    /** \brief MCAN clock =  MCAN clock source / 10 */  
    MCU_MCANCLK_DIV_10 = 0x9,
    /** \brief MCAN clock =  MCAN clock source / 11 */    
    MCU_MCANCLK_DIV_11 = 0xA,   
    /** \brief MCAN clock =  MCAN clock source / 12 */ 
    MCU_MCANCLK_DIV_12 = 0xB,  
    /** \brief MCAN clock =  MCAN clock source / 13 */    
    MCU_MCANCLK_DIV_13 = 0xC, 
    /** \brief MCAN clock =  MCAN clock source / 14 */   
    MCU_MCANCLK_DIV_14 = 0xD,  
    /** \brief MCAN clock =  MCAN clock source / 15 */ 
    MCU_MCANCLK_DIV_15 = 0xE,   
    /** \brief MCAN clock =  MCAN clock source / 16 */  
    MCU_MCANCLK_DIV_16 = 0xF,     
    /** \brief MCAN clock =  MCAN clock source / 17 */  
    MCU_MCANCLK_DIV_17 = 0x10,  
    /** \brief MCAN clock =  MCAN clock source / 18 */
    MCU_MCANCLK_DIV_18 = 0x11,    
    /** \brief MCAN clock =  MCAN clock source / 19 */  
    MCU_MCANCLK_DIV_19 = 0x12,  
    /** \brief MCAN clock =  MCAN clock source / 20 */  
    MCU_MCANCLK_DIV_20 = 0x13   
} Mcu_MCANClkDivider;


/** \brief The following are instances available for MCAN module. */
typedef enum
{
    /** \brief MCAN Instance A */
    MCU_MCAN_A = 0U,
    /** \brief MCAN Instance B */
    MCU_MCAN_B = 1U,
    /** \brief MCAN Instance C */
    MCU_MCAN_C = 2U,
    /** \brief MCAN Instance D */
    MCU_MCAN_D = 3U,
    /** \brief MCAN Instance E */
    MCU_MCAN_E = 4U,
    /** \brief MCAN Instance F */
    MCU_MCAN_F = 5U
} Mcu_MCANInstance;


/** \brief The following are clock sources available for XCLKOUT module. */
typedef enum
{
    /** \brief PLL System Clock post SYSCLKDIV  */
    MCU_XCLKOUTSRC_PLLSYS     = 0U,
    /** \brief CPU1.CLOCK                       */     
    MCU_XCLKOUTSRC_CPU1CLK    = 1U,  
    /** \brief CPU2.CLOCK                       */  
    MCU_XCLKOUTSRC_CPU2CLK    = 2U,   
    /** \brief CPU3.CLOCK                       */ 
    MCU_XCLKOUTSRC_CPU3CLK    = 3U, 
    /** \brief Internal Oscillator 1            */  
    MCU_XCLKOUTSRC_INTOSC1    = 5U,   
    /** \brief Internal Oscillator 2            */ 
    MCU_XCLKOUTSRC_INTOSC2    = 6U, 
    /** \brief External Oscillator              */   
    MCU_XCLKOUTSRC_XTALOSC    = 7U,   
} Mcu_ExternalClockOutClkSrc;


/** \brief The following are dividers available for XCLKOUT. */
typedef enum
{
    /** \brief divided by 1 */
    MCU_XCLKOUT_DIV_1 = 0U, 
    /** \brief divided by 2 */      
    MCU_XCLKOUT_DIV_2 = 1U,
    /** \brief divided by 4 */       
    MCU_XCLKOUT_DIV_4 = 2U,  
    /** \brief divided by 8 */     
    MCU_XCLKOUT_DIV_8 = 3U,       
} Mcu_ExternalClockOutDiv;


/** \brief The following are dividers available for Ethercat clock. */
typedef enum
{
    /** \brief divided by 1 */
    MCU_ECATCLKOUT_DIV_1 = 0U,   
    /** \brief divided by 2 */    
    MCU_ECATCLKOUT_DIV_2 = 1U, 
    /** \brief divided by 3 */      
    MCU_ECATCLKOUT_DIV_3 = 2U,   
    /** \brief divided by 4 */    
    MCU_ECATCLKOUT_DIV_4 = 3U,    
    /** \brief divided by 5 */   
    MCU_ECATCLKOUT_DIV_5 = 4U,       
    /** \brief divided by 6 */
    MCU_ECATCLKOUT_DIV_6 = 5U,   
    /** \brief divided by 7 */    
    MCU_ECATCLKOUT_DIV_7 = 6U,      
    /** \brief divided by 8 */ 
    MCU_ECATCLKOUT_DIV_8 = 7U,       
} Mcu_EthercatClockDiv;


/** \brief The following are values available to set enable/disable for EthcatPhyClock */
typedef enum
{
    /** \brief Enable value 0x100 */
    MCU_ECAT_PHYCLK_ENABLE  = 0x100U, 
    /** \brief Disable value 0 */
    MCU_ECAT_PHYCLK_DISABLE = 0U,
} Mcu_EthercatPhyClk;


/** \brief The following are dividers available for HSM clock. */
typedef enum
{
    /** \brief divided by 1 */
    MCU_HSMCLK_DIV_1  = 0U, 
    /** \brief divided by 2 */      
    MCU_HSMCLK_DIV_2  = 1U,
    /** \brief divided by 4 */       
    MCU_HSMCLK_DIV_4  = 2U,
    /** \brief divided by 8 */       
    MCU_HSMCLK_DIV_8  = 3U, 
    /** \brief divided by 16 */      
    MCU_HSMCLK_DIV_16 = 4U,       
} Mcu_HsmClockDiv;


/** \brief The following are dividers available for EPWM clock. */
typedef enum
{
    /** \brief EPWMCLK = PLLSYSCLK / 1 */
    MCU_EPWMCLK_DIV_1 = 0U, 
    /** \brief EPWMCLK = PLLSYSCLK / 2 */      
    MCU_EPWMCLK_DIV_2 = 1U,       
} Mcu_EPWMClkDivider;


/** \brief The following are dividers available for EMIF clock. */
typedef enum
{
    /** \brief EMIF1CLK = PLLSYSCLK / 1 */
    MCU_EMIFCLK_DIV_1 = 0U,
    /** \brief EMIF1CLK = PLLSYSCLK / 2 */       
    MCU_EMIFCLK_DIV_2 = 1U,
    /** \brief EMIF1CLK = PLLSYSCLK / 4 */       
    MCU_EMIFCLK_DIV_4 = 2U,       
} Mcu_EMIFClkDivider;


/** \brief The following are dividers available for LIN clock. */
typedef enum
{
    /** \brief LINCLK = PLLSYSCLK / 1 */
    MCU_LINCLK_DIV_1 = 0U, 
    /** \brief LINCLK = PLLSYSCLK / 2 */      
    MCU_LINCLK_DIV_2 = 1U,  
    /** \brief LINCLK = PLLSYSCLK / 4 */    
    MCU_LINCLK_DIV_4 = 2U,       
} Mcu_LINClkDivider;


/** \brief The following are instances available for LIN module. */
typedef enum
{
    /** \brief LIN Instance A */
    MCU_LIN_A = 0U,
    /** \brief LIN Instance B */
    MCU_LIN_B = 1U,
} Mcu_LINInstance;


/** \brief Structure for LIN clock register setting */
typedef struct
{
    /** \brief Lin Instance */
    Mcu_LINInstance    Mcu_LinInstance;
    /** \brief Lin Clock divider */
    Mcu_LINClkDivider  Mcu_LinClkDiv;
} Mcu_LinClkConfigType;


/** \brief Structure for EtherCat clock setting */
/*
 * Design: MCAL-23092, MCAL-23093
 */
typedef struct
{
    /** \brief Ethercat clock  divider */
    Mcu_EthercatClockDiv Mcu_EthercatClkDiv; 
    /** \brief Ethercat clock enable/disable */     
    Mcu_EthercatPhyClk   Mcu_EthercatPhyClkEnable; 
} Mcu_EthercatClkConfigType;


/** \brief Structure for MCAN clock register setting */
/*
* Design: MCAL-21936
*/
typedef struct
{
    /** \brief Mcan Instance ID */
    Mcu_MCANInstance    Mcu_MCanInstance;
    /** \brief Mcan Clock Source */
    Mcu_MCanClkSrc      Mcu_MCanClkSource;
    /** \brief Mcan Clock Divider */
    Mcu_MCANClkDivider  Mcu_MCanClkDiv;
} Mcu_MCanClkConfigType;


/** \brief Structure for Cpu Timer clock register setting */
/*
 * Design: MCAL-21937
 */
typedef struct
{
    /** \brief Cputimer2 clock source */
    Mcu_CpuTimerClkSrc Mcu_CpuTimer2ClkSource;
    /** \brief Cputimer2 clock divider */
    uint8              Mcu_CpuTimer2ClkDiv;
} Mcu_CpuTimerClkConfigType;


/** \brief Structure for External Clock Output setting */
/*
 * Design: MCAL-23088, MCAL-23089, MCAL-23090
 */
typedef struct
{
    /** \brief External clock output source */
    Mcu_ExternalClockOutClkSrc Mcu_ExternalClockOutSource;
    /** \brief External clock output divider */ 
    Mcu_ExternalClockOutDiv    Mcu_ExternalClkOutDiv; 
    /** \brief External clock output enable/disable flag */     
    boolean                    Mcu_ExternalClockOut;      
} Mcu_ExternalClkOutConfigType;


/** \brief Structure for peripheral clock register setting */
typedef struct
{
    /** \brief Peripheral Clock Gating Registers */
    uint32 Mcu_PeripheralClk0Reg; 
    /** \brief Peripheral Clock Gating Register - EMIF */  
    uint32 Mcu_PeripheralClk1Reg; 
    /** \brief Peripheral Clock Gating Register - ETPWM */  
    uint32 Mcu_PeripheralClk2Reg;  
    /** \brief Peripheral Clock Gating Register - ECAP */ 
    uint32 Mcu_PeripheralClk3Reg;  
    /** \brief Peripheral Clock Gating Register - EQEP */ 
    uint32 Mcu_PeripheralClk4Reg;   
    /* Reserved */
    /** \brief Peripheral Clock Gating Register - SDFM  */
    uint32 Mcu_PeripheralClk6Reg;  
    /** \brief Peripheral Clock Gating Register - SCI, UART  */ 
    uint32 Mcu_PeripheralClk7Reg; 
    /** \brief Peripheral Clock Gating Register - SPI  */  
    uint32 Mcu_PeripheralClk8Reg; 
    /** \brief Peripheral Clock Gating Register - I2C  */  
    uint32 Mcu_PeripheralClk9Reg;  
    /** \brief Peripheral Clock Gating Register - CAN  */ 
    uint32 Mcu_PeripheralClk10Reg;  
    /* Reserved */
    /* Reserved */
    /** \brief Peripheral Clock Gating Register - ADC  */
    uint32 Mcu_PeripheralClk13Reg;  
    /** \brief Peripheral Clock Gating Register -  CMPSS  */ 
    uint32 Mcu_PeripheralClk14Reg;   
    /* Reserved */
    /** \brief Peripheral Clock Gating Register - Buf_DAC */
    uint32 Mcu_PeripheralClk16Reg;  
    /** \brief Peripheral Clock Gating Register - CLB */ 
    uint32 Mcu_PeripheralClk17Reg;
    /** \brief Peripheral Clock Gating Register - FSI */  
    uint32 Mcu_PeripheralClk18Reg; 
    /** \brief Peripheral Clock Gating Register - LIN */  
    uint32 Mcu_PeripheralClk19Reg;
    /** \brief Peripheral Clock Gating Register - PMBUS */   
    uint32 Mcu_PeripheralClk20Reg;
    /** \brief Peripheral Clock Gating Register - DCC */   
    uint32 Mcu_PeripheralClk21Reg;   
    /* Reserved */
    /** \brief Peripheral Clock Gating Register - EtherCAT */
    uint32 Mcu_PeripheralClk23Reg;   
    /* Reserved */
    /** \brief Peripheral Clock Gating Register -  HRCAL0,1,2 */
    uint32 Mcu_PeripheralClk25Reg;   
    /* Reserved */
    /** \brief Peripheral Clock Gating Register - EPG */
    uint32 Mcu_PeripheralClk27Reg; 
    /** \brief Peripheral Clock Gating Register - ADCCHECKER */  
    uint32 Mcu_PeripheralClk28Reg;  
    /* Reserved */
    /** \brief Peripheral Clock Gating Register - SENT */
    uint32 Mcu_PeripheralClk30Reg;   
    /* Reserved */
    /** \brief Peripheral Clock Gating Register - WADI */
    uint32 Mcu_PeripheralClk32Reg;   
} Mcu_PeripheralClkRegConfigType;

/*********************************************************************************************************************
 *  \brief Pointer to Mcu_PeripheralClkRegConfigType structure
 *********************************************************************************************************************/
 /*
 * Design: MCAL-21935
 */
typedef P2CONST(Mcu_PeripheralClkRegConfigType, AUTOMATIC, MCU_CONFIG_DATA) Mcu_PeripheralClkRegConfigPtrType;


/** \brief Structure for peripheral Reset register setting */
typedef struct
{
    /** \brief Peripheral Reset Registers */
    uint32 Mcu_PeripheralReset0Reg; 
    /** \brief Peripheral Reset Register - EMIF */  
    uint32 Mcu_PeripheralReset1Reg; 
    /** \brief Peripheral Reset Register - ETPWM */  
    uint32 Mcu_PeripheralReset2Reg;  
    /** \brief Peripheral Reset Register - ECAP */ 
    uint32 Mcu_PeripheralReset3Reg;  
    /** \brief Peripheral Reset Register - EQEP */ 
    uint32 Mcu_PeripheralReset4Reg;   
    /* Reserved */
    /** \brief Peripheral Reset Register - SDFM  */
    uint32 Mcu_PeripheralReset6Reg;  
    /** \brief Peripheral Reset Register - SCI, UART  */ 
    uint32 Mcu_PeripheralReset7Reg; 
    /** \brief Peripheral Reset Register - SPI  */  
    uint32 Mcu_PeripheralReset8Reg; 
    /** \brief Peripheral Reset Register - I2C  */  
    uint32 Mcu_PeripheralReset9Reg;  
    /** \brief Peripheral Reset Register - CAN  */ 
    uint32 Mcu_PeripheralReset10Reg;  
    /* Reserved */
    /* Reserved */
    /** \brief Peripheral Reset Register - ADC  */
    uint32 Mcu_PeripheralReset13Reg;  
    /** \brief Peripheral Reset Register -  CMPSS  */ 
    uint32 Mcu_PeripheralReset14Reg;   
    /* Reserved */
    /** \brief Peripheral Reset Register - Buf_DAC */
    uint32 Mcu_PeripheralReset16Reg;  
    /** \brief Peripheral Reset Register - CLB */ 
    uint32 Mcu_PeripheralReset17Reg;
    /** \brief Peripheral Reset Register - FSI */  
    uint32 Mcu_PeripheralReset18Reg; 
    /** \brief Peripheral Reset Register - LIN */  
    uint32 Mcu_PeripheralReset19Reg;
    /** \brief Peripheral Reset Register - PMBUS */   
    uint32 Mcu_PeripheralReset20Reg;
    /** \brief Peripheral Reset Register - DCC */   
    uint32 Mcu_PeripheralReset21Reg;   
    /* Reserved */
    /** \brief Peripheral Reset Register - EtherCAT */
    uint32 Mcu_PeripheralReset23Reg;   
    /* Reserved */
    /** \brief Peripheral Reset Register -  HRCAL0,1,2 */
    uint32 Mcu_PeripheralReset25Reg;   
    /* Reserved */
    /** \brief Peripheral Reset Register - EPG */
    uint32 Mcu_PeripheralReset27Reg; 
    /** \brief Peripheral Reset Register - ADCCHECKER */  
    uint32 Mcu_PeripheralReset28Reg;  
    /* Reserved */
    /** \brief Peripheral Reset Register - SENT */
    uint32 Mcu_PeripheralReset30Reg;   
    /* Reserved */
    /** \brief Peripheral Reset Register - WADI */
    uint32 Mcu_PeripheralReset32Reg;   
} Mcu_PeripheralResetRegConfigType;

/*********************************************************************************************************************
 *  \brief Pointer to Mcu_PeripheralResetRegConfigType structure
 *********************************************************************************************************************/
typedef P2CONST(Mcu_PeripheralResetRegConfigType, AUTOMATIC, MCU_CONFIG_DATA) Mcu_PeripheralResetRegConfigPtrType;


/*********************************************************************************************************************
 *  \brief Pointer to Mcu_MCanClkConfigType structure
 *********************************************************************************************************************/
typedef P2CONST(Mcu_MCanClkConfigType, AUTOMATIC, MCU_CONFIG_DATA) Mcu_MCanClkConfigPtrType;

/*********************************************************************************************************************
 *  \brief Pointer to Mcu_LinClkConfigType structure
 *********************************************************************************************************************/
typedef P2CONST(Mcu_LinClkConfigType, AUTOMATIC, MCU_CONFIG_DATA) Mcu_LinClkConfigPtrType;


/** \brief Structure for device clock setting */
/*
 * Design: MCAL-23087,MCAL-23091,MCAL-23094
 */
typedef struct
{
    /** \brief Clock source Id for the module */
    Mcu_ClkSourceIdType               Mcu_ClockSourceId; 
    /** \brief Peripheral clock configuration pointer */          
    Mcu_PeripheralClkRegConfigPtrType Mcu_PeripheralClkConfigPtr;  
    /** \brief Peripheral reset configuration pointer */          
    Mcu_PeripheralResetRegConfigPtrType Mcu_PeripheralResetConfigPtr; 
    /** \brief MCan instances count */
    uint32                            Mcu_MCanInstancesCount; 
    /** \brief Lin instances count */     
    uint32                            Mcu_LinInstancesCount; 
    /** \brief MCan Clock configuration pointer */      
    Mcu_MCanClkConfigPtrType          Mcu_MCanClkConfig;
    /** \brief Lin Clock configuration pointer */           
    Mcu_LinClkConfigPtrType           Mcu_LinClkConfig;
    /** \brief Cpu Timer Clock config */            
    Mcu_CpuTimerClkConfigType         Mcu_CpuTimerClkConfig;
    /** \brief External Clock Output config */       
    Mcu_ExternalClkOutConfigType      Mcu_ExternalClkOutConfig;
    /** \brief Ethercat clock config */    
    Mcu_EthercatClkConfigType         Mcu_EthercatClkConfig;
    /** \brief Frequency of the external clock source (XTAL) in Hz */       
    uint32                            Mcu_ExternalClkFreq;
    /** \brief System Clock divider. Range is from 1 to 126. */         
    uint8                             Mcu_SysClkDiv; 
    /** \brief HSM Clock divider. Range is from 1 to 16. */              
    Mcu_HsmClockDiv                   Mcu_HsmClkDiv; 
    /** \brief EPWM Clock divider. Range is from 1 to 2 */              
    Mcu_EPWMClkDivider                Mcu_EpwmClkDiv; 
    /** \brief EMIF Clock divider. Range is from 1 to 4 */             
    Mcu_EMIFClkDivider                Mcu_EmifClkDiv;              
    #if(STD_OFF == MCU_CFG_NO_PLL)
    /** \brief Reference Clock Divider value. Range is from 1 to 32. */
    uint8                             Mcu_PllRefDiv; 
    /** \brief Integer multiplier value. Range is from 1 to 127. */              
    uint8                             Mcu_PllIntMult;
    /** \brief Output Clock Divider value. Range is from 1 to 32. */              
    uint8                             Mcu_PllOutDiv;               
    #endif /*MCU_CFG_NO_PLL*/
} Mcu_ClockConfigType;

/*********************************************************************************************************************
 *  \brief Pointer to Clock Config structure
 *********************************************************************************************************************/
/*
 * Design: MCAL-21930
 */
typedef P2CONST(Mcu_ClockConfigType, AUTOMATIC, MCU_CONFIG_DATA) Mcu_ClockConfigPtrType;


/** \brief List of low power modes */
typedef enum
{
    /** \brief MCU Idle mode */
    MCU_IDLE_MODE       =  0U,
    /** \brief MCU Standby mode */          
    MCU_STANDBY_MODE    =  1U,          
    MCU_MODE_MAX
}Mcu_LowPowerModeType;


/** \brief Structure for Mcu low power mode configuration type */
 /*
 * Design: MCAL-21941
 */
typedef struct
{
    /** \brief Low power mode type */
    Mcu_LowPowerModeType Mcu_LowPowerMode;
    /** \brief The number of cycles to qualify an input on waking from STANDBY mode. Range is from 2 to 65. */
    uint16               Mcu_QualPeriod;
    /** \brief Enable/Disable WD to wakeup the device from STANDBY */
    boolean              Mcu_EnableWDWakeup;

} Mcu_ModeConfigType;

/*********************************************************************************************************************
 *  \brief Pointer to ModeConfig structure
 *********************************************************************************************************************/
 /*
 * Design: MCAL-21932
 */
typedef P2CONST(Mcu_ModeConfigType, AUTOMATIC, MCU_CONFIG_DATA) Mcu_ModeConfigPtrType;


/**
 * \brief Single peripheral configuration register entry
 *
 * This structure holds a single peripheral configuration entry containing
 * the register address and the value to write.
 */
typedef struct
{
    /** \brief Register address to write */
    uint32 RegAddr;
    /** \brief Configuration value to write
     *
     * The register value has the following bit layout:
     *   - Bits 31-8: Reserved (0)
     *   - Bit 7: DBGHALTEN - Debug halt enable (1=enabled, 0=disabled)
     *   - Bit 6: STANDBYEN - Standby mode enable (1=enabled, 0=disabled)
     *   - Bits 5-3: CPUSEL - CPU selection (000=CPU1, 001=CPU2, 010=CPU3)
     *   - Bits 2-0: FRAMESEL - Frame selection (000=FRAME0, 001=FRAME1, 010=FRAME2, 011=FRAME3)
     */
    uint32 RegValue;
} Mcu_PeripheralRegEntryType;

/**
 * \brief Peripheral configuration type containing register entries
 *
 * This structure holds the configuration data for peripheral configuration registers.
 */
typedef struct Mcu_PeripheralConfigType_s
{
    /** \brief Pointer to array of peripheral configuration register entries */
    P2CONST(Mcu_PeripheralRegEntryType, AUTOMATIC, MCU_APPL_CONST) PeripheralConfigEntries;
    /** \brief Number of peripheral configuration entries */
    uint32 PeripheralConfigCount;
} Mcu_PeripheralConfigType;

/*********************************************************************************************************************
 * \brief Internal test node selection for the analog test bus (INTERNALTESTCTL.TESTSEL bits [5:0])
 *
 * Values map directly to the TESTSEL hardware field. Use MCU_ASYSCTL_TEST_NODE_NO_CONN (0) to
 * disconnect all test nodes (reset default).
 *********************************************************************************************************************/
typedef enum
{
    MCU_ASYSCTL_TEST_NODE_NO_CONN            = 0U,  /**< No test node connected (reset default) */
    MCU_ASYSCTL_TEST_NODE_VDDCORE            = 1U,  /**< VDDCORE supply rail */
    MCU_ASYSCTL_TEST_NODE_VDDA               = 2U,  /**< VDDA analog supply */
    MCU_ASYSCTL_TEST_NODE_VSSA               = 3U,  /**< VSSA analog ground */
    MCU_ASYSCTL_TEST_NODE_VREFLOA            = 4U,  /**< VREFLO for ADC-A */
    MCU_ASYSCTL_TEST_NODE_VREFLOB            = 5U,  /**< VREFLO for ADC-B */
    MCU_ASYSCTL_TEST_NODE_CDAC1H             = 7U,  /**< CDAC1 high output */
    MCU_ASYSCTL_TEST_NODE_CDAC1L             = 8U,  /**< CDAC1 low output */
    MCU_ASYSCTL_TEST_NODE_CDAC2H             = 9U,  /**< CDAC2 high output */
    MCU_ASYSCTL_TEST_NODE_CDAC2L             = 10U, /**< CDAC2 low output */
    MCU_ASYSCTL_TEST_NODE_CDAC3H             = 11U, /**< CDAC3 high output */
    MCU_ASYSCTL_TEST_NODE_CDAC3L             = 12U, /**< CDAC3 low output */
    MCU_ASYSCTL_TEST_NODE_CDAC4H             = 13U, /**< CDAC4 high output */
    MCU_ASYSCTL_TEST_NODE_CDAC4L             = 14U, /**< CDAC4 low output */
    MCU_ASYSCTL_TEST_NODE_CDAC5H             = 15U, /**< CDAC5 high output */
    MCU_ASYSCTL_TEST_NODE_CDAC5L             = 16U, /**< CDAC5 low output */
    MCU_ASYSCTL_TEST_NODE_CDAC6H             = 17U, /**< CDAC6 high output */
    MCU_ASYSCTL_TEST_NODE_CDAC6L             = 18U, /**< CDAC6 low output */
    MCU_ASYSCTL_TEST_NODE_CDAC7H             = 19U, /**< CDAC7 high output */
    MCU_ASYSCTL_TEST_NODE_CDAC7L             = 20U, /**< CDAC7 low output */
    MCU_ASYSCTL_TEST_NODE_CDAC8H             = 21U, /**< CDAC8 high output */
    MCU_ASYSCTL_TEST_NODE_CDAC8L             = 22U, /**< CDAC8 low output */
    MCU_ASYSCTL_TEST_NODE_CDAC9H             = 23U, /**< CDAC9 high output */
    MCU_ASYSCTL_TEST_NODE_CDAC9L             = 24U, /**< CDAC9 low output */
    MCU_ASYSCTL_TEST_NODE_CDAC10H            = 25U, /**< CDAC10 high output */
    MCU_ASYSCTL_TEST_NODE_CDAC10L            = 26U, /**< CDAC10 low output */
    MCU_ASYSCTL_TEST_NODE_CDAC11H            = 27U, /**< CDAC11 high output */
    MCU_ASYSCTL_TEST_NODE_CDAC11L            = 28U, /**< CDAC11 low output */
    MCU_ASYSCTL_TEST_NODE_ENZ_CALIB_GAIN_3P3 = 29U, /**< Enable calibration gain 3.3V */
    MCU_ASYSCTL_TEST_NODE_MAX                        /**< Sentinel — not a valid node */
} Mcu_ASysCtlTestNodeType;

/*********************************************************************************************************************
 * \brief ASysCtl (Analog System Control) configuration structure
 *
 * Generated by ResourceAllocator plugin. Holds all Mcu-owned ASysCtl
 * init-time register values. Referenced by Mcu_ConfigType.ASysCtlConfig.
 *********************************************************************************************************************/
typedef struct
{
    /** \brief Enable temperature sensor (TSNSCTL.ENABLE) */
    boolean                  TemperatureSensorEnable;
    /** \brief ADC-A/B reference source: INTERNAL=0 / EXTERNAL=1 (ANAREFCTL bit 0, ANAREFABSEL) */
    boolean    AnalogRefABMode;
    /** \brief ADC-A/B internal ref voltage: REFERENCE_3_3V=0 / REFERENCE_2_5V=1 (ANAREFCTL bit 8, ANAREFAB_2P5SEL); ignored when AnalogRefABMode=EXTERNAL */
    boolean    AnalogRefABVoltage;
    /** \brief ADC-C/D/E reference source: INTERNAL=0 / EXTERNAL=1 (ANAREFCTL bit 1, ANAREFCDESEL) */
    boolean    AnalogRefCDEMode;
    /** \brief ADC-C/D/E internal ref voltage: REFERENCE_3_3V=0 / REFERENCE_2_5V=1 (ANAREFCTL bit 9, ANAREFCDE_2P5SEL); ignored when AnalogRefCDEMode=EXTERNAL */
    boolean    AnalogRefCDEVoltage;
    /** \brief Enable VMON mask (VREGCTL.ENMASK bit 15) */
    boolean                  VMONMaskEnable;
    /** \brief Power down internal VREG (VREGCTL.PWRDNVREG bit 0) */
    boolean                  VREGPowerDown;
    /** \brief Disable Brown-Out Reset Level (VMONCTL.BORLVMONDIS bit 8); FALSE=BORL enabled (reset default) */
    boolean                  BORLDisable;
    /** \brief Initial internal test node selection (INTERNALTESTCTL.TESTSEL bits [5:0]) */
    Mcu_ASysCtlTestNodeType  InternalTestNodeSelect;
} Mcu_ASysCtlConfigType;

/*********************************************************************************************************************
 * \brief CMPSS ASysCtl mux select configuration structure
 *
 * Generated by ResourceAllocator plugin. Holds all Mcu-owned CMPSS ASysCtl
 * mux select register values. Referenced by Mcu_ConfigType.CMPSSASysCtlConfig.
 *********************************************************************************************************************/
typedef struct
{
    /** \brief CMPHPMXSEL register value — HP positive mux for CMP1–CMP10 (3 bits each) */
    uint32   CMPHPMuxSelect;
    /** \brief CMPHPMXSEL1 register value — HP positive mux for CMP11–CMP12 (3 bits each) */
    uint32   CMPHPMuxSelect1;
    /** \brief CMPLPMXSEL register value — LP positive mux for CMP1–CMP10 (3 bits each) */
    uint32   CMPLPMuxSelect;
    /** \brief CMPLPMXSEL1 register value — LP positive mux for CMP11–CMP12 (3 bits each) */
    uint32   CMPLPMuxSelect1;
    /** \brief CMPHNMXSEL register value — HN negative mux for CMP1–CMP12 (1 bit each) */
    uint32   CMPHNMuxSelect;
    /** \brief CMPLNMXSEL register value — LN negative mux for CMP1–CMP12 (1 bit each) */
    uint32   CMPLNMuxSelect;
} Mcu_CMPSSASysCtlConfigType;

/*********************************************************************************************************************
 * Exported Object Declarations
 *********************************************************************************************************************/

[!LOOP "McuModuleConfiguration/*"!]
/* MCU Configuration struct declaration */
extern const struct Mcu_ConfigType_s Mcu_Config_[!"@name"!];
[!ENDLOOP!]
[!ENDSELECT!]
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

#endif /* MCU_CFG_H */
/*********************************************************************************************************************
 *  End of File: Mcu_Cfg.h
 *********************************************************************************************************************/

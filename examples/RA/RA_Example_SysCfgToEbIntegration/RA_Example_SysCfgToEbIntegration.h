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
 *  File:       RA_Example_SysCfgToEbIntegration.h
 *  Generator:  None
 *
 *  Description:  Shared header for the ResourceAllocator SysCfg -> EB Tresos integration example
 *  (F29H85x, Q1 variant F29H859TU-Q1).
 *   
 *********************************************************************************************************************/

/**
 *
 *  \details
 *  Compact directory layout of this example:
 *
 *  \verbatim
 *  examples/RA/
 *  |-- RA_Example_SysCfgToEbIntegration/
 *      |-- CMakeLists.txt                                    (umbrella: BUILD_DEVICE/SDK guard, 
 *                                                              add_subdirectory(C29x3/C29x1), custom_target)
 *      |-- RA_Example_SysCfgToEbIntegration.h (this file)
 *      |-- CCS/
 *      |   |-- *_RA.syscfg              (SETUP-mode SysCfg)
 *      |   |-- *_RA_c29x3.syscfg        (CPU3 CONFIGURE-mode SysCfg)
 *      |   +-- *.projectspec            (three CCS <project> entries)
 *      |-- RA_Example_SysCfgToEbIntegration_RA_SysCfg/
 *      |   |-- ResourceAllocatorModuleExport.arxml
 *      |   |-- PortModuleExport.arxml
 *      |   |-- McuModuleExport.arxml
 *      |   +-- resourceAllocation.json
 *      |-- C29x1/
 *      |   |-- CMakeLists.txt                                (own CMake project: drivers, Config sub-lib, 
 *                                                              select_linker_file cpu1, add_executable)
 *      |   |-- RA_Example_SysCfgToEbIntegration.c (CPU1 image)
 *      |   +-- RA_Example_SysCfgToEbIntegration_Config/
 *      |       |-- CMakeLists.txt           (INTERFACE library, MCAL image)
 *      |       |-- config (*.xdm files)     (EB Tresos configuration)
 *      |       +-- output/{include,src,swcd}/  (EB Tresos generated)
 *      +-- C29x3/
 *          |-- CMakeLists.txt                                (own CMake project: Sdk_Driverlib, SysCfg sub-lib, 
 *                                                              select_linker_file cpu3, add_executable)
 *          |-- RA_Example_SysCfgToEbIntegration_RA_c29x3.c (CPU3 img)
 *          +-- RA_Example_SysCfgToEbIntegration_RA_c29x3_SysCfg/
 *              +-- CMakeLists.txt           (INTERFACE library, SDK image;
 *                                             SysCfg CONFIGURE-mode generated sources)
 *
 *  NOTE: C29x1/ and C29x3/ are each their own, self-contained CMake project
 *  (own project() call, own driver/library setup, own executable) rather
 *  than plain subdirectory scopes of the umbrella example. This keeps
 *  select_linker_file()'s add_link_options() call in one CPU's project from
 *  affecting the other CPU's project.
 *  \endverbatim
 */

#ifndef RA_EXAMPLE_SYSCFGTOEBINTEGRATION_H
#define RA_EXAMPLE_SYSCFGTOEBINTEGRATION_H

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
 * Exported Preprocessor #define Macros
 *********************************************************************************************************************/

/*********************************************************************************************************************
 * Exported Type Declarations
 *********************************************************************************************************************/

/*********************************************************************************************************************
 * Exported Object Declarations
 *********************************************************************************************************************/

/*********************************************************************************************************************
 *  Exported Function Prototypes
 *********************************************************************************************************************/

/*********************************************************************************************************************
 *  Exported Inline Function Definitions and Function-Like Macros
 *********************************************************************************************************************/

#endif /* RA_EXAMPLE_SYSCFGTOEBINTEGRATION_H */

/*********************************************************************************************************************
 * End of File: RA_Example_SysCfgToEbIntegration.h
 *********************************************************************************************************************/

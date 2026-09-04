/*
 * Copyright (C) 2026 Texas Instruments Incorporated - http://www.ti.com/
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 *
 *   Redistributions of source code must retain the above copyright
 *   notice, this list of conditions and the following disclaimer.
 *
 *   Redistributions in binary form must reproduce the above copyright
 *   notice, this list of conditions and the following disclaimer in the
 *   documentation and/or other materials provided with the
 *   distribution.
 *
 *   Neither the name of Texas Instruments Incorporated nor the names of
 *   its contributors may be used to endorse or promote products derived
 *   from this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS
 * "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
 * LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR
 * A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT
 * OWNER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL,
 * SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT
 * LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,
 * DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY
 * THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
 * (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
 * OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

/**
 *  \file   RA_Example_SysCfgToEbIntegration.h
 *
 *  \brief  Shared header for the ResourceAllocator SysCfg -> EB Tresos
 *          integration example (F29H85x, Q1 variant F29H859TU-Q1).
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

#endif /* RA_EXAMPLE_SYSCFGTOEBINTEGRATION_H */

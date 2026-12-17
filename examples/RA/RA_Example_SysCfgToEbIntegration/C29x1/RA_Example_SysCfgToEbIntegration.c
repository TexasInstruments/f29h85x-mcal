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
 *  File:       RA_Example_SysCfgToEbIntegration.c
 *  Generator:  None
 *
 *  Description:  Compile-only MCAL example demonstrating the SysCfg Resource 
 *  Allocator (RA) -> EB Tresos integration path end-to-end for the F29H85x Q1 variant
 *  (F29H859TU-Q1 / F29H859TU8QZEX).
 *********************************************************************************************************************/

/**
 *  \details
 *  ============================================================================
 *  Overview
 *  ============================================================================
 *  This example is the reference of how a peripheral allocation authored once
 *  in SysConfig's "Resource Allocator" (SETUP mode) is consumed twice by two
 *  different downstream consumers:
 *
 *    - CPU1 image (this file) - consumes the allocation via **EB Tresos**.
 *      The SETUP-mode exported ARXMLs
 *      (\c ResourceAllocatorModuleExport.arxml, \c PortModuleExport.arxml,
 *      \c McuModuleExport.arxml) are imported into an EB Tresos project which
 *      produces the usual per-module *_Cfg.c/h and *_PBcfg.c/h under
 *      \c output/.
 *
 *    - CPU3 image (see the companion source
 *      RA_Example_SysCfgToEbIntegration_RA_c29x3.c) - consumes
 *      the allocation via **SysConfig CONFIGURE mode**. A CPU3 .syscfg file
 *      is run with the SETUP .syscfg supplied via \c --resourceAllocation.
 *      That generates the CPU3 peripheral sources which the CPU3 target
 *      compiles. NOTE: the CPU3 image is **SDK-based (driverlib), not
 *      MCAL** - it does not call \c EcuM_Init() or \c DeviceSupport_Init(),
 *      and links only \c Sdk_Driverlib.
 *
 *  The example is a *compile-only* smoke test: each \c main() simply invokes
 *  EcuM_Init() + DeviceSupport_Init() and spins in an infinite loop. No
 *  peripheral traffic, no runtime interaction between the two cores. The
 *  intent is to verify that the SETUP -> {EB, SysCfg-CONFIGURE} -> compile
 *  pipeline is wired correctly on both sides.
 *
 *  ============================================================================
 *  Two-persona, two-mode workflow (ASCII flowchart)
 *  ============================================================================
 *  \verbatim
 *
 *      +---------------------------------------------------------+
 *      |   PERSONA A - System integrator (SETUP mode, one-time)  |
 *      |---------------------------------------------------------|
 *      |                                                         |
 *      |    CCS/ *_RA.syscfg                                     |
 *      |          |                                              |
 *      |          |  sysconfig --enableResourceAllocationSetup   |
 *      |          v                                              |
 *      |    ..._RA_SysCfg/                                       |
 *      |      +-- ResourceAllocatorModuleExport.arxml            |
 *      |      +-- PortModuleExport.arxml                         |
 *      |      +-- McuModuleExport.arxml                          |
 *      |      +-- resourceAllocation.json                        |
 *      |                                                         |
 *      +----------------|------------------------|---------------+
 *                       |                        |
 *                       | 3x ARXML               | *_RA.syscfg   
 *                       | import                 | reused as SysCfg input
 *                       v                        v
 *      +-----------------------------+  +-----------------------------+
 *      | PERSONA B1 - CPU1 owner     |  | PERSONA B2 - CPU3 owner     |
 *      | (EB Tresos CONFIGURE)       |  | (SysCfg CONFIGURE mode)     |
 *      |-----------------------------|  |-----------------------------|
 *      | ..._Config/                 |  | ..._RA_c29x3_SysCfg/        |
 *      |   config/ *.xdm             |  |   (generated sources)       |
 *      |     |                       |  |     ^                       |
 *      |     v                       |  |     | sysconfig             |
 *      |   output/include/ *.h       |  |     |   --resourceAllocation|
 *      |   output/src/ *.c           |  |     |   ..._RA.syscfg       |
 *      |   output/swcd/ *.arxml      |  |   ..._RA_c29x3.syscfg       |
 *      +--------------|--------------+  +--------------|--------------+
 *                     |                                |
 *                     v                                v
 *              CPU1 .out (this file)         CPU3 .out (companion .c)
 *                     |                                |
 *                     |     PREBUILD() merges CPU3     |
 *                     +<-------------------------------+
 *                     |     bin into a per-target      |
 *                     |     cpuAppSec3.c source file   |
 *                     v
 *              Signed, merged CPU1 .out
 *              (build/assets/examples/<PROJECT>/)
 *  \endverbatim
 *
 *  ============================================================================
 *  SETUP-mode outputs (committed under
 *  RA_Example_SysCfgToEbIntegration_RA_SysCfg/)
 *  ============================================================================
 *  | Artefact                             | Consumer(s)                        |
 *  |--------------------------------------|------------------------------------|
 *  | ResourceAllocatorModuleExport.arxml  | EB Tresos (CPU1) - RA module import|
 *  | PortModuleExport.arxml               | EB Tresos (CPU1) - Port import     |
 *  | McuModuleExport.arxml                | EB Tresos (CPU1) - Mcu import      |
 *  | resourceAllocation.json              |                                    |
 *
 *  ============================================================================
 *  Directory layout (see the shared header for the full tree)
 *  ============================================================================
 *  \verbatim
 *  RA_Example_SysCfgToEbIntegration/
 *      CMakeLists.txt                                   (umbrella: BUILD_DEVICE/SDK guard + add_subdirectory(C29x3/C29x1) + custom_target)
 *      RA_Example_SysCfgToEbIntegration.h
 *      CCS/                                             (*.projectspec, *.syscfg)
 *      ..._RA_SysCfg/                                   (3 ARXMLs + JSON)
 *      C29x1/
 *          CMakeLists.txt                                (own CMake project for the CPU1 image)
 *          RA_Example_SysCfgToEbIntegration.c (this file)
 *          ..._Config/                                  (EB Tresos: CPU1 side)
 *      C29x3/
 *          CMakeLists.txt                                (own CMake project for the CPU3 image)
 *          RA_Example_SysCfgToEbIntegration_RA_c29x3.c
 *          ..._RA_c29x3_SysCfg/                         (SysCfg CONFIGURE: CPU3 side)
 *  \endverbatim
 *
 *  ============================================================================
 *  Build topology
 *  ============================================================================
 *  Two executables are produced, but only ONE .out ships:
 *
 *   1. The CPU3 target
 *      \c RA_Example_SysCfgToEbIntegration_RA_c29x3
 *      is built first. It links the CPU3 SysCfg CONFIGURE-mode sub-library
 *      (\c ..._RA_c29x3_SysCfg) and the SDK driverlib
 *      (\c Sdk_Driverlib); uses the default CPU3 linker file via
 *      \c select_linker_file("DEFAULT" "cpu3").
 *
 *   2. The CPU1 target
 *      \c RA_Example_SysCfgToEbIntegration_RA_c29x1
 *      is built next. It links the CPU1 EB-Tresos-generated sub-library
 *      (\c ..._Config) and every MCAL/CDD driver in the CPU1 allocation
 *      set; uses the default CPU1 linker file via
 *      \c select_linker_file("DEFAULT" "cpu1").
 *
 *   3. \c PREBUILD(...  \c CPU3_APP_PATH \c $<TARGET_FILE:..._RA_c29x3>) is called
 *      immediately after \c add_executable() for the CPU1 target. This
 *      generates a per-target \c cpuAppSec3.c (added to the CPU1 sources)
 *      whose \c cpu3App[] payload size matches the CPU3 .out image.
 *
 *   4. For FLASH builds only, \c POSTBUILD(... \c CPU3_APP_PATH \c ...) signs
 *      the CPU1 .out and merges the CPU3 image into it, producing the single
 *      final .out under \c build/assets/examples/<PROJECT>/.
 *
 *  ============================================================================
 *  Build instructions
 *  ============================================================================
 *   1. From a configured CMake build directory (RAM or FLASH):
 *          cmake --build . --target RA_Example_SysCfgToEbIntegration_RA_c29x1
 *      This will:
 *        a. First build RA_Example_SysCfgToEbIntegration_RA_c29x3
 *           (transitive dependency via \c add_dependencies, defined in
 *           C29x1/CMakeLists.txt; the C29x3 target is built by
 *           C29x3/CMakeLists.txt, its own self-contained CMake project).
 *        b. Then convert its .out to a raw bin via PREBUILD, generate
 *           cpuAppSec3.c, compile the CPU1 image, and link.
 *        c. For FLASH builds, POSTBUILD signs and merges the CPU3 image into
 *           the CPU1 .out.
 *
 *   2. All EB Tresos and SysCfg CONFIGURE-mode outputs are COMMITTED under
 *      \c C29x1/..._Config/output/ and
 *      \c C29x3/..._RA_c29x3_SysCfg/ respectively. This example builds
 *      standalone with ZERO prior tool runs.
 *
 *  ============================================================================
 *  Compile-only limitations
 *  ============================================================================
 *   - \c main() does not exercise any driver runtime API. No transmissions,
 *     no interrupts, no notifications.
 *   - This example does not validate register-level configuration; it only
 *     validates that the RA -> EB / RA -> SysCfg CONFIGURE toolchain paths
 *     compile end-to-end and produce a linkable image for both CPUs.
 */

/*********************************************************************************************************************
 * Header Files
 *********************************************************************************************************************/
#include "RA_Example_SysCfgToEbIntegration.h"
#include "DeviceSupport.h"
#include "EcuM.h"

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

/*********************************************************************************************************************
 *  Local Function Prototypes
 *********************************************************************************************************************/

/*********************************************************************************************************************
 *  Local Inline Function Definitions and Function-Like Macros
 *********************************************************************************************************************/

/*********************************************************************************************************************
 * External Functions Definition
 *********************************************************************************************************************/
/**
 * \brief CPU1 entry point.
 *
 * Compile-only smoke test - initialise all EB-Tresos-configured MCAL/CDD
 * drivers via EcuM_Init(), do device-support init, then spin.
 */
int main(void)
{
    EcuM_Init();
    DeviceSupport_Init();

    for (;;)
    {
        /* Compile-only example: no runtime work. */
    }
}

/*********************************************************************************************************************
 *  Local Functions Definition
 *********************************************************************************************************************/

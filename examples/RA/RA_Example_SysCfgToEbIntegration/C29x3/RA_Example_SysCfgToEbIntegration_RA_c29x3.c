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
 *  File:       RA_Example_SysCfgToEbIntegration_RA_c29x3.c
 *  Generator:  None
 *
 *  Description:  Compile-only CPU3 image (SDK-based) for the RA SysCfg -> EB Tresos
 *  integration example. Consumes the SETUP-mode peripheral allocation via SysConfig CONFIGURE mode
 *  (generated from the CPU3 .syscfg + resourceAllocation.json).
 *  
 *********************************************************************************************************************/

/**
 *
 *  \details
 *  See the CPU1 companion source
 *  ../C29x1/RA_Example_SysCfgToEbIntegration.c for the full example
 *  README: overview, two-persona / two-mode workflow flowchart, SETUP-mode
 *  outputs table, directory layout, build topology, build instructions,
 *  compile-only limitations and references.
 *
 *  Unlike the CPU1 image (which is a MCAL-driver image linking Mcu, Port,
 *  Dio, ..., initialised via EcuM_Init()), the CPU3 image does
 *  NOT use MCAL. Instead it uses the F29H85x SDK driverlib directly - this is
 *  the sibling of the "SysConfig CONFIGURE mode" persona in the two-persona
 *  workflow: SysConfig generates the CPU3 sources consumed via driverlib.
 *  Therefore no EcuM_Init() and no DeviceSupport_Init() is called here.
 *
 *  This CPU3 image is built as its own executable
 *  (\c RA_Example_SysCfgToEbIntegration_RA_c29x3), from its own
 *  self-contained CMake project, using the default CPU3 linker file
 *  (\c select_linker_file("DEFAULT" "cpu3")). It is merged into the CPU1
 *  .out via the \c PREBUILD / \c POSTBUILD merge pattern.
 */

/*********************************************************************************************************************
 * Header Files
 *********************************************************************************************************************/
#include "RA_Example_SysCfgToEbIntegration.h"
#include "stdint.h"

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
#ifdef _FLASH
#if (!defined(__CPU2__))
    /* Placeholder certificate section, populated by the signing step during
     * post-build. */
    __attribute__((retain, section("cert"))) const uint8_t certificate[4096U] = {0U};
#endif
#endif

/*********************************************************************************************************************
 *  Local Function Prototypes
 *********************************************************************************************************************/

/*********************************************************************************************************************
 *  Local Inline Function Definitions and Function-Like Macros
 *********************************************************************************************************************/

/*********************************************************************************************************************
 * External Functions Definition
 *********************************************************************************************************************/

/*********************************************************************************************************************
 *  Local Functions Definition
 *********************************************************************************************************************/

/**
 * \brief CPU3 entry point.
 *
 * Compile-only smoke test - the CPU3 image is SDK-based; the SysCfg
 * CONFIGURE-mode generated sources are linked in via the
 * ..._RA_c29x3_SysCfg INTERFACE sub-library. This main() only spins.
 */
int main(void)
{
    for (;;)
    {
        /* Compile-only example: no runtime work. */
    }
}

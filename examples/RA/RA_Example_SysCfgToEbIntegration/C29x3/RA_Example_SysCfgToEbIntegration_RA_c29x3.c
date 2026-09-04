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
 *  \file   RA_Example_SysCfgToEbIntegration_RA_c29x3.c
 *
 *  \brief  Compile-only CPU3 image (SDK-based) for the RA SysCfg -> EB Tresos
 *          integration example. Consumes the SETUP-mode peripheral allocation
 *          via SysConfig CONFIGURE mode (generated from the CPU3 .syscfg +
 *          resourceAllocation.json).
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

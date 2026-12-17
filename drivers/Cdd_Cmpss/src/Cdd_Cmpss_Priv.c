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
 *  File:       Cdd_Cmpss_Priv.c
 *  Generator:  None
 *
 *  Description:  Hardware-layer private functions for the CDD CMPSS driver.
 *
 *********************************************************************************************************************/

/*********************************************************************************************************************
 * Header Files
 *********************************************************************************************************************/
#include "Cdd_Cmpss_Priv.h"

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

static FUNC(uint16, CDD_CMPSS_CODE)
    Cdd_Cmpss_Priv_BuildCompCtlSourceBits(P2CONST(Cdd_Cmpss_CompCfgType, AUTOMATIC, CDD_CMPSS_CONST) HighCompCfg,
                                          P2CONST(Cdd_Cmpss_CompCfgType, AUTOMATIC, CDD_CMPSS_CONST) LowCompCfg);

static FUNC(uint16, CDD_CMPSS_CODE)
    Cdd_Cmpss_Priv_BuildCompCtlSideBits(VAR(Cdd_Cmpss_CompSideType, AUTOMATIC) Side,
                                        P2CONST(Cdd_Cmpss_CompCfgType, AUTOMATIC, CDD_CMPSS_CONST) CompCfg);

static FUNC(uint16, CDD_CMPSS_CODE)
    Cdd_Cmpss_Priv_BuildCompCtlRoutingBits(VAR(Cdd_Cmpss_CompSideType, AUTOMATIC) Side,
                                           P2CONST(Cdd_Cmpss_CompOutputCfgType, AUTOMATIC, CDD_CMPSS_CONST) Cfg);

static FUNC(uint16, CDD_CMPSS_CODE)
    Cdd_Cmpss_Priv_BuildDachCtl(P2CONST(Cdd_Cmpss_HwInstanceCfgType, AUTOMATIC, CDD_CMPSS_CONST) InstCfg);

static FUNC(uint16, CDD_CMPSS_CODE)
    Cdd_Cmpss_Priv_BuildDachCtl2(P2CONST(Cdd_Cmpss_HwInstanceCfgType, AUTOMATIC, CDD_CMPSS_CONST) InstCfg);

static FUNC(uint16, CDD_CMPSS_CODE)
    Cdd_Cmpss_Priv_BuildDaclCtl(P2CONST(Cdd_Cmpss_SingleDacCfgType, AUTOMATIC, CDD_CMPSS_CONST) DacCfg,
                                P2CONST(Cdd_Cmpss_SingleBlankCfgType, AUTOMATIC, CDD_CMPSS_CONST) BlankCfg,
                                P2CONST(Cdd_Cmpss_RampCfgType, AUTOMATIC, CDD_CMPSS_CONST) LowRampCfg);

static FUNC(uint16, CDD_CMPSS_CODE)
    Cdd_Cmpss_Priv_BuildDaclCtl2(P2CONST(Cdd_Cmpss_SingleBlankCfgType, AUTOMATIC, CDD_CMPSS_CONST) BlankCfg,
                                 P2CONST(Cdd_Cmpss_RampCfgType, AUTOMATIC, CDD_CMPSS_CONST) LowRampCfg);

static FUNC(uint16, CDD_CMPSS_CODE)
    Cdd_Cmpss_Priv_BuildFilCtl(VAR(Cdd_Cmpss_CompSideType, AUTOMATIC) Side,
                               P2CONST(Cdd_Cmpss_FilterCfgType, AUTOMATIC, CDD_CMPSS_CONST) FilterCfg);

/*********************************************************************************************************************
 *  Local Inline Function Definitions and Function-Like Macros
 *********************************************************************************************************************/

/*********************************************************************************************************************
 *  External Functions Definition
 *********************************************************************************************************************/

#define CDD_CMPSS_START_SEC_CODE
#include "Cdd_Cmpss_MemMap.h"

FUNC(void, CDD_CMPSS_CODE)
Cdd_Cmpss_Priv_WriteCompOutputs(VAR(uint32, AUTOMATIC) BaseAddr, VAR(Cdd_Cmpss_CompSideType, AUTOMATIC) Side,
                                P2CONST(Cdd_Cmpss_CompOutputCfgType, AUTOMATIC, CDD_CMPSS_CONST) Cfg)
{
    uint16 compctl = HWREGH(BaseAddr + CMPSS_O_COMPCTL);

    if (CDD_CMPSS_SIDE_HIGH == Side)
    {
        compctl &= (uint16)(~(CMPSS_COMPCTL_CTRIPHSEL_M | CMPSS_COMPCTL_CTRIPOUTHSEL_M));
    }
    else
    {
        compctl &= (uint16)(~(CMPSS_COMPCTL_CTRIPLSEL_M | CMPSS_COMPCTL_CTRIPOUTLSEL_M));
    }

    compctl |= Cdd_Cmpss_Priv_BuildCompCtlRoutingBits(Side, Cfg);

    HWREGH(BaseAddr + CMPSS_O_COMPCTL) = compctl;
}

FUNC(void, CDD_CMPSS_CODE)
Cdd_Cmpss_Priv_RMWCompSide(VAR(uint32, AUTOMATIC) BaseAddr, VAR(Cdd_Cmpss_CompSideType, AUTOMATIC) Side,
                           P2CONST(Cdd_Cmpss_CompCfgType, AUTOMATIC, CDD_CMPSS_CONST) CompCfg)
{
    uint16 reg_val = HWREGH(BaseAddr + CMPSS_O_COMPCTL);
    uint16 clear_mask;

    if (CDD_CMPSS_SIDE_HIGH == Side)
    {
        clear_mask = (uint16)(CMPSS_COMPCTL_COMPHSOURCE | CMPSS_COMPCTL_COMPHINV | CMPSS_COMPCTL_ASYNCHEN);
    }
    else
    {
        clear_mask = (uint16)(CMPSS_COMPCTL_COMPLSOURCE | CMPSS_COMPCTL_COMPLINV | CMPSS_COMPCTL_ASYNCLEN);
    }

    reg_val &= (uint16)(~clear_mask);

    /* Shared per-side bit builder - also used by Priv_BuildCompCtlSourceBits() so the
     * Source/Invert/AsyncEn bit logic is not duplicated between the two callers. */
    reg_val |= Cdd_Cmpss_Priv_BuildCompCtlSideBits(Side, CompCfg);

    HWREGH(BaseAddr + CMPSS_O_COMPCTL) = reg_val;
}

FUNC(void, CDD_CMPSS_CODE)
Cdd_Cmpss_Priv_WriteHysteresis(VAR(uint32, AUTOMATIC) BaseAddr, VAR(Cdd_Cmpss_HysLevelType, AUTOMATIC) Level)
{
    HWREGH(BaseAddr + CMPSS_O_COMPHYSCTL) = (uint16)((uint16)Level & CMPSS_COMPHYSCTL_COMPHYS_M);
}

FUNC(void, CDD_CMPSS_CODE)
Cdd_Cmpss_Priv_RMWDacCtl(VAR(uint32, AUTOMATIC) BaseAddr, VAR(Cdd_Cmpss_CompSideType, AUTOMATIC) Side,
                         P2CONST(Cdd_Cmpss_SingleDacCfgType, AUTOMATIC, CDD_CMPSS_CONST) DacCfg)
{
    uint16 reg_val;

    if (CDD_CMPSS_SIDE_HIGH == Side)
    {
        reg_val  = HWREGH(BaseAddr + CMPSS_O_COMPDACHCTL);
        reg_val &= (uint16)(~CMPSS_COMPDACHCTL_DACSOURCE);
        if (CDD_CMPSS_DAC_SOURCE_RAMP == DacCfg->DacSource)
        {
            reg_val |= CMPSS_COMPDACHCTL_DACSOURCE;
        }
        HWREGH(BaseAddr + CMPSS_O_COMPDACHCTL) = reg_val;
    }
    else
    {
        reg_val  = HWREGH(BaseAddr + CMPSS_O_COMPDACLCTL);
        reg_val &= (uint16)(~CMPSS_COMPDACLCTL_DACSOURCE);
        if (CDD_CMPSS_DAC_SOURCE_RAMP == DacCfg->DacSource)
        {
            reg_val |= CMPSS_COMPDACLCTL_DACSOURCE;
        }
        HWREGH(BaseAddr + CMPSS_O_COMPDACLCTL) = reg_val;
    }
}

FUNC(void, CDD_CMPSS_CODE)
Cdd_Cmpss_Priv_WriteHighDacRegs(VAR(uint32, AUTOMATIC) BaseAddr,
                                P2CONST(Cdd_Cmpss_HwInstanceCfgType, AUTOMATIC, CDD_CMPSS_CONST) InstCfg)
{
    HWREGH(BaseAddr + CMPSS_O_COMPDACHCTL)  = Cdd_Cmpss_Priv_BuildDachCtl(InstCfg);
    HWREGH(BaseAddr + CMPSS_O_COMPDACHCTL2) = Cdd_Cmpss_Priv_BuildDachCtl2(InstCfg);

    /* --- DACHVALS (High DAC shadow) --- */
    HWREGH(BaseAddr + CMPSS_O_DACHVALS) = (uint16)(InstCfg->HighDacCfg.InitValue & CMPSS_DACHVALS_DACVAL_M);

    /* --- DACHVALS2 (High DAC DE-mode secondary shadow) --- */
    HWREGH(BaseAddr + CMPSS_O_DACHVALS2) = (uint16)(InstCfg->HighDacCfg.InitValueDE & CMPSS_DACHVALS2_DACVAL_M);
}

FUNC(void, CDD_CMPSS_CODE)
Cdd_Cmpss_Priv_WriteLowDacRegs(VAR(uint32, AUTOMATIC) BaseAddr,
                               P2CONST(Cdd_Cmpss_SingleDacCfgType, AUTOMATIC, CDD_CMPSS_CONST) DacCfg,
                               P2CONST(Cdd_Cmpss_SingleBlankCfgType, AUTOMATIC, CDD_CMPSS_CONST) BlankCfg,
                               P2CONST(Cdd_Cmpss_RampCfgType, AUTOMATIC, CDD_CMPSS_CONST) LowRampCfg)
{
    HWREGH(BaseAddr + CMPSS_O_COMPDACLCTL)  = Cdd_Cmpss_Priv_BuildDaclCtl(DacCfg, BlankCfg, LowRampCfg);
    HWREGH(BaseAddr + CMPSS_O_COMPDACLCTL2) = Cdd_Cmpss_Priv_BuildDaclCtl2(BlankCfg, LowRampCfg);

    /* Low DAC shadow registers */
    HWREGH(BaseAddr + CMPSS_O_DACLVALS) = (uint16)(DacCfg->InitValue & CMPSS_DACLVALS_DACVAL_M);

    HWREGH(BaseAddr + CMPSS_O_DACLVALS2) = (uint16)(DacCfg->InitValueDE & CMPSS_DACLVALS2_DACVAL_M);
}

FUNC(void, CDD_CMPSS_CODE)
Cdd_Cmpss_Priv_WriteRampShadow(VAR(uint32, AUTOMATIC) BaseAddr, VAR(Cdd_Cmpss_CompSideType, AUTOMATIC) Side,
                               P2CONST(Cdd_Cmpss_RampShadowParamsType, AUTOMATIC, CDD_CMPSS_CONST) Params)
{
    if (CDD_CMPSS_SIDE_HIGH == Side)
    {
        HWREGH(BaseAddr + CMPSS_O_RAMPHREFS)     = Params->RefVal;
        HWREGH(BaseAddr + CMPSS_O_RAMPHSTEPVALS) = Params->StepVal;
        HWREGH(BaseAddr + CMPSS_O_RAMPHCTLS)     = (uint16)Params->ClkDiv & (uint16)CMPSS_RAMPHCTLS_RAMPCLKDIV_M;
        HWREGH(BaseAddr + CMPSS_O_RAMPHDLYS)     = (uint16)(Params->Delay & CMPSS_RAMPHDLYS_DELAY_M);
    }
    else
    {
        HWREGH(BaseAddr + CMPSS_O_RAMPLREFS)     = Params->RefVal;
        HWREGH(BaseAddr + CMPSS_O_RAMPLSTEPVALS) = Params->StepVal;
        HWREGH(BaseAddr + CMPSS_O_RAMPLCTLS)     = (uint16)Params->ClkDiv & (uint16)CMPSS_RAMPLCTLS_RAMPCLKDIV_M;
        HWREGH(BaseAddr + CMPSS_O_RAMPLDLYS)     = (uint16)(Params->Delay & CMPSS_RAMPLDLYS_DELAY_M);
    }
}

FUNC(void, CDD_CMPSS_CODE)
Cdd_Cmpss_Priv_WriteFilterParams(VAR(uint32, AUTOMATIC) BaseAddr, VAR(Cdd_Cmpss_CompSideType, AUTOMATIC) Side,
                                 P2CONST(Cdd_Cmpss_FilterCfgType, AUTOMATIC, CDD_CMPSS_CONST) FilterCfg)
{
    uint32 filctl_reg;
    uint32 filclkctl_reg;
    uint32 filclkctl2_reg;

    if (CDD_CMPSS_SIDE_HIGH == Side)
    {
        filctl_reg     = CMPSS_O_CTRIPHFILCTL;
        filclkctl_reg  = CMPSS_O_CTRIPHFILCLKCTL;
        filclkctl2_reg = CMPSS_O_CTRIPHFILCLKCTL2;
    }
    else
    {
        filctl_reg     = CMPSS_O_CTRIPLFILCTL;
        filclkctl_reg  = CMPSS_O_CTRIPLFILCLKCTL;
        filclkctl2_reg = CMPSS_O_CTRIPLFILCLKCTL2;
    }

    /* Step 1: Write filter control register (FILTINSEL + SAMPWIN + THRESH, no FILINIT). */
    HWREGH(BaseAddr + filctl_reg) = Cdd_Cmpss_Priv_BuildFilCtl(Side, FilterCfg);

    /* Step 2: Write lower 16 bits of clock prescale */
    HWREGH(BaseAddr + filclkctl_reg) = (uint16)(FilterCfg->ClkPrescale & CDD_CMPSS_CLKPRESCALE_LOWER16_M);

    /* Step 3: Write upper 8 bits of clock prescale */
    HWREGH(BaseAddr + filclkctl2_reg) = (uint16)((FilterCfg->ClkPrescale >> CDD_CMPSS_CLKPRESCALE_UPPER16_SHIFT) &
                                                 CMPSS_CTRIPHFILCLKCTL2_CLKPRESCALEU_M);
}

FUNC(void, CDD_CMPSS_CODE)
Cdd_Cmpss_Priv_TriggerFilterInit(VAR(uint32, AUTOMATIC) BaseAddr, VAR(Cdd_Cmpss_CompSideType, AUTOMATIC) Side)
{
    uint16 filctl;
    uint32 filctl_reg;
    uint16 latch_clr;
    uint16 stsclr;

    if (CDD_CMPSS_SIDE_HIGH == Side)
    {
        filctl_reg = CMPSS_O_CTRIPHFILCTL;
        latch_clr  = (uint16)CMPSS_COMPSTSCLR_HLATCHCLR;
    }
    else
    {
        filctl_reg = CMPSS_O_CTRIPLFILCTL;
        latch_clr  = (uint16)CMPSS_COMPSTSCLR_LLATCHCLR;
    }

    /* Set FILINIT=1 (W1S - initialises FIFO to current comparator input) */
    filctl = HWREGH(BaseAddr + filctl_reg);
    if (CDD_CMPSS_SIDE_HIGH == Side)
    {
        HWREGH(BaseAddr + filctl_reg) = filctl | (uint16)CMPSS_CTRIPHFILCTL_FILINIT;
    }
    else
    {
        HWREGH(BaseAddr + filctl_reg) = filctl | (uint16)CMPSS_CTRIPLFILCTL_FILINIT;
    }

    /* Clear the associated latch (W1S - RMW to preserve HSYNCCLREN/LSYNCCLREN) */
    stsclr                                 = HWREGH(BaseAddr + CMPSS_O_COMPSTSCLR);
    stsclr                                |= latch_clr;
    HWREGH(BaseAddr + CMPSS_O_COMPSTSCLR)  = stsclr;
}

FUNC(Std_ReturnType, CDD_CMPSS_CODE)
Cdd_Cmpss_Priv_ValidateFilterCfg(P2CONST(Cdd_Cmpss_FilterCfgType, AUTOMATIC, CDD_CMPSS_CONST) FilterCfg)
{
    Std_ReturnType ret = E_OK;

    if (FilterCfg->FiltInSel > CDD_CMPSS_FILTER_INPUT_SUPPORTED_MAX)
    {
        ret = E_NOT_OK;
    }
    else if (FilterCfg->SampWin > CDD_CMPSS_FILTER_SAMPWIN_MAX)
    {
        ret = E_NOT_OK;
    }
    else if (FilterCfg->Thresh > CDD_CMPSS_FILTER_THRESH_MAX)
    {
        ret = E_NOT_OK;
    }
    else if (((FilterCfg->Thresh != 0U) || (FilterCfg->SampWin != 0U)) &&
             ((((uint16)FilterCfg->Thresh * CDD_CMPSS_FILTER_THRESH_MULTIPLIER) <= (uint16)FilterCfg->SampWin) ||
              ((uint16)FilterCfg->Thresh > (uint16)FilterCfg->SampWin)))
    {
        /* Not the 0/0 filter bypass: TRM requires SampWin/2 < Thresh <= SampWin (register values) */
        ret = E_NOT_OK;
    }
    else if (FilterCfg->ClkPrescale > CDD_CMPSS_FILTER_CLK_PRESCALE_MAX)
    {
        ret = E_NOT_OK;
    }
    else
    {
        /* All checks passed */
    }

    return ret;
}

FUNC(Std_ReturnType, CDD_CMPSS_CODE)
Cdd_Cmpss_Priv_ValidateRampCfg(P2CONST(Cdd_Cmpss_RampCfgType, AUTOMATIC, CDD_CMPSS_CONST) RampCfg)
{
    Std_ReturnType ret = E_OK;

    /* RampCfg->Source is a device-scoped Cdd_Cmpss_EpwmSourceType enum (generated in Cdd_Cmpss_Cfg.h
     * with exactly one member per EPWM the target device actually has) - like the Dir enum below,
     * it is not numeric-range-checked here; the enum's device-scoped member set is the guarantee. */
    if (RampCfg->Delay > (uint16)CDD_CMPSS_RAMP_DELAY_MAX)
    {
        ret = E_NOT_OK;
    }
    else if (RampCfg->ClkDiv > (uint8)CDD_CMPSS_RAMP_CLKDIV_MAX)
    {
        ret = E_NOT_OK;
    }
    else
    {
        /* All checks passed */
    }

    return ret;
}

FUNC(Std_ReturnType, CDD_CMPSS_CODE)
Cdd_Cmpss_Priv_CheckRampDirInvert(VAR(Cdd_Cmpss_RampDirType, AUTOMATIC) Dir, VAR(boolean, AUTOMATIC) Invert)
{
    Std_ReturnType ret             = E_OK;
    boolean        expected_invert = (CDD_CMPSS_RAMP_DIR_INCREMENT == Dir) ? TRUE : FALSE;

    /* Ramp decrement (RAMPDIR=0) requires COMPXINV=0; ramp increment (RAMPDIR=1) requires
     * COMPXINV=1. This driver enforces this requirement via a DET cross-check. */
    if (expected_invert != Invert)
    {
        ret = E_NOT_OK;
    }

    return ret;
}

FUNC(Std_ReturnType, CDD_CMPSS_CODE)
Cdd_Cmpss_Priv_CheckAsyncEnCtripSel(VAR(boolean, AUTOMATIC) AsyncEn, VAR(Cdd_Cmpss_TripSelType, AUTOMATIC) CtripSel,
                                    VAR(Cdd_Cmpss_TripSelType, AUTOMATIC) CtripoutSel)
{
    Std_ReturnType ret = E_OK;

    /* ASYNCLEN/ASYNCHEN only has an observable effect when CTRIPxSEL or CTRIPOUTxSEL selects the
     * latched digital filter path - otherwise it is a silent hardware no-op. This driver enforces
     * this requirement via a DET cross-check. */
    if ((TRUE == AsyncEn) && (CDD_CMPSS_TRIP_SEL_LATCHED != CtripSel) && (CDD_CMPSS_TRIP_SEL_LATCHED != CtripoutSel))
    {
        ret = E_NOT_OK;
    }

    return ret;
}

FUNC(Std_ReturnType, CDD_CMPSS_CODE)
Cdd_Cmpss_Priv_ValidateDacCfg(P2CONST(Cdd_Cmpss_SingleDacCfgType, AUTOMATIC, CDD_CMPSS_CONST) DacCfg)
{
    Std_ReturnType ret = E_OK;

    if (DacCfg->InitValue > (uint16)CDD_CMPSS_DAC_VALUE_MAX)
    {
        ret = E_NOT_OK;
    }
    else if (DacCfg->InitValueDE > (uint16)CDD_CMPSS_DAC_VALUE_MAX)
    {
        ret = E_NOT_OK;
    }
    else
    {
        /* All checks passed */
    }

    return ret;
}

FUNC(void, CDD_CMPSS_CODE)
Cdd_Cmpss_Priv_InitHwInstance(P2CONST(Cdd_Cmpss_HwInstanceCfgType, AUTOMATIC, CDD_CMPSS_CONST) InstCfg)
{
    uint32                         base = InstCfg->BaseAddress;
    uint16                         compctl;
    Cdd_Cmpss_RampShadowParamsType high_shadow;
    Cdd_Cmpss_RampShadowParamsType low_shadow;
    uint16                         compctl_routing;

    /* Clear COMPDACE (disabled during configuration) and program the comparator source/invert/
     * async-enable bits for both sides in a single COMPCTL read-modify-write. Trip routing bits
     * are left untouched here and are written separately below, after the digital filter has
     * been initialised (see note preceding that write). */
    compctl  = HWREGH(base + CMPSS_O_COMPCTL);
    compctl &= (uint16)(~(CMPSS_COMPCTL_COMPDACE | CMPSS_COMPCTL_COMPHSOURCE | CMPSS_COMPCTL_COMPHINV |
                          CMPSS_COMPCTL_ASYNCHEN | CMPSS_COMPCTL_COMPLSOURCE | CMPSS_COMPCTL_COMPLINV |
                          CMPSS_COMPCTL_ASYNCLEN));
    compctl |= Cdd_Cmpss_Priv_BuildCompCtlSourceBits(&InstCfg->HighCompCfg, &InstCfg->LowCompCfg);
    HWREGH(base + CMPSS_O_COMPCTL) = compctl;

    /* Comparator hysteresis. */
    HWREGH(base + CMPSS_O_COMPHYSCTL) = (uint16)((uint16)InstCfg->HysLevel & CMPSS_COMPHYSCTL_COMPHYS_M);

    /* High and low DAC value/ramp control registers. */
    Cdd_Cmpss_Priv_WriteHighDacRegs(base, InstCfg);

    Cdd_Cmpss_Priv_WriteLowDacRegs(base, &InstCfg->LowDacCfg, &InstCfg->LowBlankCfg, &InstCfg->LowRampCfg);

    /* Ramp generator shadow registers (reference, step, clock divider, delay) for both sides. */
    high_shadow.RefVal  = InstCfg->HighRampCfg.RefVal;
    high_shadow.StepVal = InstCfg->HighRampCfg.StepVal;
    high_shadow.ClkDiv  = InstCfg->HighRampCfg.ClkDiv;
    high_shadow.Delay   = InstCfg->HighRampCfg.Delay;
    Cdd_Cmpss_Priv_WriteRampShadow(base, CDD_CMPSS_SIDE_HIGH, &high_shadow);

    low_shadow.RefVal  = InstCfg->LowRampCfg.RefVal;
    low_shadow.StepVal = InstCfg->LowRampCfg.StepVal;
    low_shadow.ClkDiv  = InstCfg->LowRampCfg.ClkDiv;
    low_shadow.Delay   = InstCfg->LowRampCfg.Delay;
    Cdd_Cmpss_Priv_WriteRampShadow(base, CDD_CMPSS_SIDE_LOW, &low_shadow);

    /* Program the digital filter parameters, then trigger FILINIT so the filter output is valid
     * before its result can be routed to CTRIP/CTRIPOUT below. */
    Cdd_Cmpss_Priv_WriteFilterParams(base, CDD_CMPSS_SIDE_HIGH, &InstCfg->HighFilterCfg);
    Cdd_Cmpss_Priv_TriggerFilterInit(base, CDD_CMPSS_SIDE_HIGH);

    Cdd_Cmpss_Priv_WriteFilterParams(base, CDD_CMPSS_SIDE_LOW, &InstCfg->LowFilterCfg);
    Cdd_Cmpss_Priv_TriggerFilterInit(base, CDD_CMPSS_SIDE_LOW);

    /* Set CTRIP/CTRIPOUT routing for both sides in a single merged COMPCTL RMW. This write must
     * follow the filter initialisation above so that a trip signal derived from an
     * uninitialised filter is never routed. */
    compctl_routing  = HWREGH(base + CMPSS_O_COMPCTL);
    compctl_routing &= (uint16)(~(CMPSS_COMPCTL_CTRIPHSEL_M | CMPSS_COMPCTL_CTRIPOUTHSEL_M | CMPSS_COMPCTL_CTRIPLSEL_M |
                                  CMPSS_COMPCTL_CTRIPOUTLSEL_M));
    compctl_routing |= Cdd_Cmpss_Priv_BuildCompCtlRoutingBits(CDD_CMPSS_SIDE_HIGH, &InstCfg->HighOutputCfg);
    compctl_routing |= Cdd_Cmpss_Priv_BuildCompCtlRoutingBits(CDD_CMPSS_SIDE_LOW, &InstCfg->LowOutputCfg);
    HWREGH(base + CMPSS_O_COMPCTL) = compctl_routing;

    /* Note: COMPDACE is NOT set during Init. User calls SetModuleEnable() explicitly.
     * Note: COMPLOCK is NOT set during Init. User calls ApplyLock() explicitly after Init. */
}

FUNC(void, CDD_CMPSS_CODE)
Cdd_Cmpss_Priv_RMWModuleEnable(VAR(uint32, AUTOMATIC) BaseAddr, VAR(boolean, AUTOMATIC) Enable)
{
    uint16 reg_val = HWREGH(BaseAddr + CMPSS_O_COMPCTL);

    if (TRUE == Enable)
    {
        reg_val |= CMPSS_COMPCTL_COMPDACE;
    }
    else
    {
        reg_val &= (uint16)(~CMPSS_COMPCTL_COMPDACE);
    }

    HWREGH(BaseAddr + CMPSS_O_COMPCTL) = reg_val;
}

FUNC(void, CDD_CMPSS_CODE)
Cdd_Cmpss_Priv_WriteDacShadow(VAR(uint32, AUTOMATIC) BaseAddr, VAR(Cdd_Cmpss_CompSideType, AUTOMATIC) Side,
                              VAR(uint16, AUTOMATIC) Value)
{
    uint32 shadow_reg = (CDD_CMPSS_SIDE_HIGH == Side) ? CMPSS_O_DACHVALS : CMPSS_O_DACLVALS;

    HWREGH(BaseAddr + shadow_reg) = Value & (uint16)CDD_CMPSS_DAC_VALUE_MAX;
}

FUNC(uint16, CDD_CMPSS_CODE)
Cdd_Cmpss_Priv_ReadDacActive(VAR(uint32, AUTOMATIC) BaseAddr, VAR(Cdd_Cmpss_CompSideType, AUTOMATIC) Side)
{
    uint32 active_reg = (CDD_CMPSS_SIDE_HIGH == Side) ? CMPSS_O_DACHVALA : CMPSS_O_DACLVALA;

    return (uint16)(HWREGH(BaseAddr + active_reg) & (uint16)CDD_CMPSS_DAC_VALUE_MAX);
}

FUNC(void, CDD_CMPSS_CODE)
Cdd_Cmpss_Priv_WriteDacShadowDE(VAR(uint32, AUTOMATIC) BaseAddr, VAR(Cdd_Cmpss_CompSideType, AUTOMATIC) Side,
                                VAR(uint16, AUTOMATIC) Value)
{
    uint32 shadow2_reg = (CDD_CMPSS_SIDE_HIGH == Side) ? CMPSS_O_DACHVALS2 : CMPSS_O_DACLVALS2;

    HWREGH(BaseAddr + shadow2_reg) = Value & (uint16)CDD_CMPSS_DAC_VALUE_MAX;
}

FUNC(void, CDD_CMPSS_CODE)
Cdd_Cmpss_Priv_SetLatchClear(VAR(uint32, AUTOMATIC) BaseAddr, VAR(Cdd_Cmpss_CompSideType, AUTOMATIC) Side)
{
    uint16 latch_bit =
        (CDD_CMPSS_SIDE_HIGH == Side) ? (uint16)CMPSS_COMPSTSCLR_HLATCHCLR : (uint16)CMPSS_COMPSTSCLR_LLATCHCLR;
    uint16 reg_val = HWREGH(BaseAddr + CMPSS_O_COMPSTSCLR);

    /* RMW: preserves HSYNCCLREN/LSYNCCLREN; W1S bits read back as 0 */
    HWREGH(BaseAddr + CMPSS_O_COMPSTSCLR) = reg_val | latch_bit;
}

FUNC(void, CDD_CMPSS_CODE)
Cdd_Cmpss_Priv_RMWRampCtl(VAR(uint32, AUTOMATIC) BaseAddr, VAR(Cdd_Cmpss_CompSideType, AUTOMATIC) Side,
                          P2CONST(Cdd_Cmpss_RampCfgType, AUTOMATIC, CDD_CMPSS_CONST) RampCfg)
{
    uint16 dacctl;
    uint16 dacctl2;

    if (CDD_CMPSS_SIDE_HIGH == Side)
    {
        dacctl = HWREGH(BaseAddr + CMPSS_O_COMPDACHCTL);
        dacctl &=
            (uint16)(~(CMPSS_COMPDACHCTL_RAMPSOURCE_M | CMPSS_COMPDACHCTL_RAMPLOADSEL | CMPSS_COMPDACHCTL_RAMPDIR));
        dacctl |=
            (uint16)(((uint16)CDD_CMPSS_EPWM_SOURCE_TO_REGVAL(RampCfg->Source) << CMPSS_COMPDACHCTL_RAMPSOURCE_S) &
                     CMPSS_COMPDACHCTL_RAMPSOURCE_M);
        if (CDD_CMPSS_RAMP_LOAD_FROM_SHADOW == RampCfg->LoadSel)
        {
            dacctl |= CMPSS_COMPDACHCTL_RAMPLOADSEL;
        }
        if (CDD_CMPSS_RAMP_DIR_INCREMENT == RampCfg->Dir)
        {
            dacctl |= CMPSS_COMPDACHCTL_RAMPDIR;
        }
        HWREGH(BaseAddr + CMPSS_O_COMPDACHCTL) = dacctl;

        dacctl2  = HWREGH(BaseAddr + CMPSS_O_COMPDACHCTL2);
        dacctl2 &= (uint16)(~CMPSS_COMPDACHCTL2_RAMPSOURCEUSEL);
        if (TRUE == CDD_CMPSS_EPWM_SOURCE_TO_USEL(RampCfg->Source))
        {
            dacctl2 |= CMPSS_COMPDACHCTL2_RAMPSOURCEUSEL;
        }
        HWREGH(BaseAddr + CMPSS_O_COMPDACHCTL2) = dacctl2;
    }
    else
    {
        dacctl = HWREGH(BaseAddr + CMPSS_O_COMPDACLCTL);
        dacctl &=
            (uint16)(~(CMPSS_COMPDACLCTL_RAMPSOURCE_M | CMPSS_COMPDACLCTL_RAMPLOADSEL | CMPSS_COMPDACLCTL_RAMPDIR));
        dacctl |=
            (uint16)(((uint16)CDD_CMPSS_EPWM_SOURCE_TO_REGVAL(RampCfg->Source) << CMPSS_COMPDACLCTL_RAMPSOURCE_S) &
                     CMPSS_COMPDACLCTL_RAMPSOURCE_M);
        if (CDD_CMPSS_RAMP_LOAD_FROM_SHADOW == RampCfg->LoadSel)
        {
            dacctl |= CMPSS_COMPDACLCTL_RAMPLOADSEL;
        }
        if (CDD_CMPSS_RAMP_DIR_INCREMENT == RampCfg->Dir)
        {
            dacctl |= CMPSS_COMPDACLCTL_RAMPDIR;
        }
        HWREGH(BaseAddr + CMPSS_O_COMPDACLCTL) = dacctl;

        dacctl2  = HWREGH(BaseAddr + CMPSS_O_COMPDACLCTL2);
        dacctl2 &= (uint16)(~CMPSS_COMPDACLCTL2_RAMPSOURCEUSEL);
        if (TRUE == CDD_CMPSS_EPWM_SOURCE_TO_USEL(RampCfg->Source))
        {
            dacctl2 |= CMPSS_COMPDACLCTL2_RAMPSOURCEUSEL;
        }
        HWREGH(BaseAddr + CMPSS_O_COMPDACLCTL2) = dacctl2;
    }
}

FUNC(void, CDD_CMPSS_CODE)
Cdd_Cmpss_Priv_RMWXtrigCfg(VAR(uint32, AUTOMATIC) BaseAddr, VAR(Cdd_Cmpss_XtrigCfgType, AUTOMATIC) XtrigCfg)
{
    uint16 reg_val = HWREGH(BaseAddr + CMPSS_O_COMPDACHCTL2);

    reg_val &= (uint16)(~CMPSS_COMPDACHCTL2_XTRIGCFG_M);
    reg_val |= (uint16)(((uint16)XtrigCfg << CMPSS_COMPDACHCTL2_XTRIGCFG_S) & CMPSS_COMPDACHCTL2_XTRIGCFG_M);
    HWREGH(BaseAddr + CMPSS_O_COMPDACHCTL2) = reg_val;
}

FUNC(void, CDD_CMPSS_CODE)
Cdd_Cmpss_Priv_ReadRampActiveParams(VAR(uint32, AUTOMATIC) BaseAddr, VAR(Cdd_Cmpss_CompSideType, AUTOMATIC) Side,
                                    P2VAR(Cdd_Cmpss_RampActiveParamsType, AUTOMATIC, CDD_CMPSS_APPL_DATA) ParamsPtr)
{
    if (CDD_CMPSS_SIDE_HIGH == Side)
    {
        ParamsPtr->RefVal  = HWREGH(BaseAddr + CMPSS_O_RAMPHREFA);
        ParamsPtr->StepVal = HWREGH(BaseAddr + CMPSS_O_RAMPHSTEPVALA);
        ParamsPtr->Delay   = (uint16)(HWREGH(BaseAddr + CMPSS_O_RAMPHDLYA) & CMPSS_RAMPHDLYA_DELAY_M);
        ParamsPtr->ClkDiv  = (uint8)(HWREGH(BaseAddr + CMPSS_O_RAMPHCTLA) & CMPSS_RAMPHCTLA_RAMPCLKDIV_M);
    }
    else
    {
        ParamsPtr->RefVal  = HWREGH(BaseAddr + CMPSS_O_RAMPLREFA);
        ParamsPtr->StepVal = HWREGH(BaseAddr + CMPSS_O_RAMPLSTEPVALA);
        ParamsPtr->Delay   = (uint16)(HWREGH(BaseAddr + CMPSS_O_RAMPLDLYA) & CMPSS_RAMPLDLYA_DELAY_M);
        ParamsPtr->ClkDiv  = (uint8)(HWREGH(BaseAddr + CMPSS_O_RAMPLCTLA) & CMPSS_RAMPLCTLA_RAMPCLKDIV_M);
    }
}

FUNC(uint16, CDD_CMPSS_CODE)
Cdd_Cmpss_Priv_ReadRampStatus(VAR(uint32, AUTOMATIC) BaseAddr, VAR(Cdd_Cmpss_CompSideType, AUTOMATIC) Side)
{
    uint32 sts_reg = (CDD_CMPSS_SIDE_HIGH == Side) ? CMPSS_O_RAMPHSTS : CMPSS_O_RAMPLSTS;

    return HWREGH(BaseAddr + sts_reg);
}

FUNC(void, CDD_CMPSS_CODE)
Cdd_Cmpss_Priv_RMWFilterInput(VAR(uint32, AUTOMATIC) BaseAddr, VAR(Cdd_Cmpss_CompSideType, AUTOMATIC) Side,
                              VAR(uint8, AUTOMATIC) FilterInput)
{
    uint32 filctl_reg = (CDD_CMPSS_SIDE_HIGH == Side) ? CMPSS_O_CTRIPHFILCTL : CMPSS_O_CTRIPLFILCTL;
    uint16 reg_val    = HWREGH(BaseAddr + filctl_reg);

    if (CDD_CMPSS_SIDE_HIGH == Side)
    {
        reg_val &= (uint16)(~CMPSS_CTRIPHFILCTL_FILTINSEL_M);
        reg_val |= (uint16)(((uint16)FilterInput << CMPSS_CTRIPHFILCTL_FILTINSEL_S) & CMPSS_CTRIPHFILCTL_FILTINSEL_M);
    }
    else
    {
        reg_val &= (uint16)(~CMPSS_CTRIPLFILCTL_FILTINSEL_M);
        reg_val |= (uint16)(((uint16)FilterInput << CMPSS_CTRIPLFILCTL_FILTINSEL_S) & CMPSS_CTRIPLFILCTL_FILTINSEL_M);
    }

    HWREGH(BaseAddr + filctl_reg) = reg_val;
}

FUNC(void, CDD_CMPSS_CODE)
Cdd_Cmpss_Priv_RMWSyncClearEnable(VAR(uint32, AUTOMATIC) BaseAddr, VAR(Cdd_Cmpss_CompSideType, AUTOMATIC) Side,
                                  VAR(boolean, AUTOMATIC) Enable)
{
    uint16 sync_bit =
        (CDD_CMPSS_SIDE_HIGH == Side) ? (uint16)CMPSS_COMPSTSCLR_HSYNCCLREN : (uint16)CMPSS_COMPSTSCLR_LSYNCCLREN;
    uint16 reg_val = HWREGH(BaseAddr + CMPSS_O_COMPSTSCLR);

    if (TRUE == Enable)
    {
        reg_val |= sync_bit;
    }
    else
    {
        reg_val &= (uint16)(~sync_bit);
    }

    /* Safe RMW: W1S bits (HLATCHCLR/LLATCHCLR) read back as 0 - no accidental latch clear */
    HWREGH(BaseAddr + CMPSS_O_COMPSTSCLR) = reg_val;
}

FUNC(void, CDD_CMPSS_CODE)
Cdd_Cmpss_Priv_RMWBlankCfg(VAR(uint32, AUTOMATIC) BaseAddr, VAR(Cdd_Cmpss_CompSideType, AUTOMATIC) Side,
                           VAR(uint8, AUTOMATIC) Source, VAR(boolean, AUTOMATIC) UpperGroup)
{
    uint16 reg_val;
    uint16 reg2_val;

    if (CDD_CMPSS_SIDE_HIGH == Side)
    {
        reg_val  = HWREGH(BaseAddr + CMPSS_O_COMPDACHCTL);
        reg_val &= (uint16)(~CMPSS_COMPDACHCTL_BLANKSOURCE_M);
        reg_val |= (uint16)(((uint16)Source << CMPSS_COMPDACHCTL_BLANKSOURCE_S) & CMPSS_COMPDACHCTL_BLANKSOURCE_M);
        HWREGH(BaseAddr + CMPSS_O_COMPDACHCTL) = reg_val;

        reg2_val  = HWREGH(BaseAddr + CMPSS_O_COMPDACHCTL2);
        reg2_val &= (uint16)(~CMPSS_COMPDACHCTL2_BLANKSOURCEUSEL);
        if (TRUE == UpperGroup)
        {
            reg2_val |= CMPSS_COMPDACHCTL2_BLANKSOURCEUSEL;
        }
        HWREGH(BaseAddr + CMPSS_O_COMPDACHCTL2) = reg2_val;
    }
    else
    {
        reg_val  = HWREGH(BaseAddr + CMPSS_O_COMPDACLCTL);
        reg_val &= (uint16)(~CMPSS_COMPDACLCTL_BLANKSOURCE_M);
        reg_val |= (uint16)(((uint16)Source << CMPSS_COMPDACLCTL_BLANKSOURCE_S) & CMPSS_COMPDACLCTL_BLANKSOURCE_M);
        HWREGH(BaseAddr + CMPSS_O_COMPDACLCTL) = reg_val;

        reg2_val  = HWREGH(BaseAddr + CMPSS_O_COMPDACLCTL2);
        reg2_val &= (uint16)(~CMPSS_COMPDACLCTL2_BLANKSOURCEUSEL);
        if (TRUE == UpperGroup)
        {
            reg2_val |= CMPSS_COMPDACLCTL2_BLANKSOURCEUSEL;
        }
        HWREGH(BaseAddr + CMPSS_O_COMPDACLCTL2) = reg2_val;
    }
}

FUNC(void, CDD_CMPSS_CODE)
Cdd_Cmpss_Priv_RMWBlankEnable(VAR(uint32, AUTOMATIC) BaseAddr, VAR(Cdd_Cmpss_CompSideType, AUTOMATIC) Side,
                              VAR(boolean, AUTOMATIC) Enable)
{
    uint32 dacctl_reg;
    uint16 blanken_bit;
    uint16 reg_val;

    if (CDD_CMPSS_SIDE_HIGH == Side)
    {
        dacctl_reg  = CMPSS_O_COMPDACHCTL;
        blanken_bit = (uint16)CMPSS_COMPDACHCTL_BLANKEN;
    }
    else
    {
        dacctl_reg  = CMPSS_O_COMPDACLCTL;
        blanken_bit = (uint16)CMPSS_COMPDACLCTL_BLANKEN;
    }

    reg_val = HWREGH(BaseAddr + dacctl_reg);

    if (TRUE == Enable)
    {
        reg_val |= blanken_bit;
    }
    else
    {
        reg_val &= (uint16)(~blanken_bit);
    }

    HWREGH(BaseAddr + dacctl_reg) = reg_val;
}

FUNC(void, CDD_CMPSS_CODE)
Cdd_Cmpss_Priv_RMWDeActiveSource(VAR(uint32, AUTOMATIC) BaseAddr, VAR(uint8, AUTOMATIC) Source)
{
    uint16 reg_val = HWREGH(BaseAddr + CMPSS_O_COMPDACHCTL2);

    reg_val &= (uint16)(~CMPSS_COMPDACHCTL2_DEACTIVESEL_M);
    reg_val |= (uint16)(((uint16)Source << CMPSS_COMPDACHCTL2_DEACTIVESEL_S) & CMPSS_COMPDACHCTL2_DEACTIVESEL_M);
    HWREGH(BaseAddr + CMPSS_O_COMPDACHCTL2) = reg_val;
}

FUNC(void, CDD_CMPSS_CODE)
Cdd_Cmpss_Priv_RMWDeModeEnable(VAR(uint32, AUTOMATIC) BaseAddr, VAR(boolean, AUTOMATIC) Enable)
{
    uint16 reg_val = HWREGH(BaseAddr + CMPSS_O_COMPDACHCTL2);

    if (TRUE == Enable)
    {
        reg_val |= CMPSS_COMPDACHCTL2_DEENABLE;
    }
    else
    {
        reg_val &= (uint16)(~CMPSS_COMPDACHCTL2_DEENABLE);
    }

    HWREGH(BaseAddr + CMPSS_O_COMPDACHCTL2) = reg_val;
}

FUNC(void, CDD_CMPSS_CODE)
Cdd_Cmpss_Priv_WriteLock(VAR(uint32, AUTOMATIC) BaseAddr, VAR(uint8, AUTOMATIC) LockMask)
{
    /* A zero LockMask (or, with DET disabled, a mask entirely outside CDD_CMPSS_LOCK_*) resolves
     * to hw_lock == 0 and is a legitimate no-op - skip the register write rather than clearing
     * COMPLOCK. */
    uint16 hw_lock = (uint16)LockMask & (uint16)(CMPSS_COMPLOCK_COMPCTL | CMPSS_COMPLOCK_COMPHYSCTL |
                                                 CMPSS_COMPLOCK_DACCTL | CMPSS_COMPLOCK_CTRIP);

    if (hw_lock != 0U)
    {
        HWREGH(BaseAddr + CMPSS_O_COMPLOCK) = hw_lock;
    }
}

FUNC(void, CDD_CMPSS_CODE) Cdd_Cmpss_Priv_ClearCompCtl(VAR(uint32, AUTOMATIC) BaseAddr)
{
    /* If COMPLOCK.COMPCTL is set, hardware silently ignores this write; this is expected -
     * the lock persists until device reset. */
    HWREGH(BaseAddr + CMPSS_O_COMPCTL) = 0U;
}

FUNC(boolean, CDD_CMPSS_CODE)
Cdd_Cmpss_Priv_ReadCompInvert(VAR(uint32, AUTOMATIC) BaseAddr, VAR(Cdd_Cmpss_CompSideType, AUTOMATIC) Side)
{
    uint16 compctl    = HWREGH(BaseAddr + CMPSS_O_COMPCTL);
    uint16 invert_bit = (CDD_CMPSS_SIDE_HIGH == Side) ? (uint16)CMPSS_COMPCTL_COMPHINV : (uint16)CMPSS_COMPCTL_COMPLINV;

    return ((compctl & invert_bit) != 0U) ? TRUE : FALSE;
}

FUNC(boolean, CDD_CMPSS_CODE)
Cdd_Cmpss_Priv_ReadAsyncEn(VAR(uint32, AUTOMATIC) BaseAddr, VAR(Cdd_Cmpss_CompSideType, AUTOMATIC) Side)
{
    uint16 compctl   = HWREGH(BaseAddr + CMPSS_O_COMPCTL);
    uint16 async_bit = (CDD_CMPSS_SIDE_HIGH == Side) ? (uint16)CMPSS_COMPCTL_ASYNCHEN : (uint16)CMPSS_COMPCTL_ASYNCLEN;

    return ((compctl & async_bit) != 0U) ? TRUE : FALSE;
}

FUNC(Cdd_Cmpss_CompOutputCfgType, CDD_CMPSS_CODE)
Cdd_Cmpss_Priv_ReadCompOutputSel(VAR(uint32, AUTOMATIC) BaseAddr, VAR(Cdd_Cmpss_CompSideType, AUTOMATIC) Side)
{
    uint16                      compctl = HWREGH(BaseAddr + CMPSS_O_COMPCTL);
    Cdd_Cmpss_CompOutputCfgType output_sel;
    uint16                      ctrip_sel;
    uint16                      ctripout_sel;

    if (CDD_CMPSS_SIDE_HIGH == Side)
    {
        ctrip_sel    = (compctl & CMPSS_COMPCTL_CTRIPHSEL_M) >> CMPSS_COMPCTL_CTRIPHSEL_S;
        ctripout_sel = (compctl & CMPSS_COMPCTL_CTRIPOUTHSEL_M) >> CMPSS_COMPCTL_CTRIPOUTHSEL_S;
    }
    else
    {
        ctrip_sel    = (compctl & CMPSS_COMPCTL_CTRIPLSEL_M) >> CMPSS_COMPCTL_CTRIPLSEL_S;
        ctripout_sel = (compctl & CMPSS_COMPCTL_CTRIPOUTLSEL_M) >> CMPSS_COMPCTL_CTRIPOUTLSEL_S;
    }

    output_sel.CtripSel    = (Cdd_Cmpss_TripSelType)ctrip_sel;
    output_sel.CtripoutSel = (Cdd_Cmpss_TripSelType)ctripout_sel;

    return output_sel;
}

FUNC(void, CDD_CMPSS_CODE)
Cdd_Cmpss_Priv_ReadStatus(VAR(uint32, AUTOMATIC) BaseAddr,
                          P2VAR(Cdd_Cmpss_StatusType, AUTOMATIC, CDD_CMPSS_APPL_DATA) StatusPtr)
{
    uint16 compsts = HWREGH(BaseAddr + CMPSS_O_COMPSTS);

    StatusPtr->HighCompStatus  = ((compsts & CMPSS_COMPSTS_COMPHSTS) != 0U) ? TRUE : FALSE;
    StatusPtr->HighLatchStatus = ((compsts & CMPSS_COMPSTS_COMPHLATCH) != 0U) ? TRUE : FALSE;
    StatusPtr->LowCompStatus   = ((compsts & CMPSS_COMPSTS_COMPLSTS) != 0U) ? TRUE : FALSE;
    StatusPtr->LowLatchStatus  = ((compsts & CMPSS_COMPSTS_COMPLLATCH) != 0U) ? TRUE : FALSE;
}

/*********************************************************************************************************************
 *  Local Functions Definition
 *********************************************************************************************************************/

static FUNC(uint16, CDD_CMPSS_CODE)
    Cdd_Cmpss_Priv_BuildDachCtl(P2CONST(Cdd_Cmpss_HwInstanceCfgType, AUTOMATIC, CDD_CMPSS_CONST) InstCfg)
{
    uint16 val = 0U;

    /* DAC source: 0=static shadow, 1=ramp output */
    if (CDD_CMPSS_DAC_SOURCE_RAMP == InstCfg->HighDacCfg.DacSource)
    {
        val |= CMPSS_COMPDACHCTL_DACSOURCE;
    }

    /* Ramp source index (bits [4:1]) */
    val |= (uint16)(((uint16)CDD_CMPSS_EPWM_SOURCE_TO_REGVAL(InstCfg->HighRampCfg.Source)
                     << CMPSS_COMPDACHCTL_RAMPSOURCE_S) &
                    CMPSS_COMPDACHCTL_RAMPSOURCE_M);

    /* DAC voltage reference: 0=VDDA, 1=VDAC_EXT (module-level) */
    if (CDD_CMPSS_DAC_REF_VDAC_EXT == InstCfg->DacRef)
    {
        val |= CMPSS_COMPDACHCTL_SELREF;
    }

    /* Ramp shadow load select: 0=from active reference, 1=from shadow reference */
    if (CDD_CMPSS_RAMP_LOAD_FROM_SHADOW == InstCfg->HighRampCfg.LoadSel)
    {
        val |= CMPSS_COMPDACHCTL_RAMPLOADSEL;
    }

    /* DAC shadow-to-active load trigger: 0=SYSCLK, 1=SYNCPER (module-level) */
    if (CDD_CMPSS_DAC_LOAD_SYNCPER == InstCfg->SwLoadSel)
    {
        val |= CMPSS_COMPDACHCTL_SWLOADSEL;
    }

    /* Blanking source index */
    val |= (uint16)(((uint16)CDD_CMPSS_EPWM_SOURCE_TO_REGVAL(InstCfg->HighBlankCfg.Source)
                     << CMPSS_COMPDACHCTL_BLANKSOURCE_S) &
                    CMPSS_COMPDACHCTL_BLANKSOURCE_M);

    /* Blanking enable */
    if (TRUE == InstCfg->HighBlankCfg.Enable)
    {
        val |= CMPSS_COMPDACHCTL_BLANKEN;
    }

    /* Ramp direction: 0=decrement, 1=increment */
    if (CDD_CMPSS_RAMP_DIR_INCREMENT == InstCfg->HighRampCfg.Dir)
    {
        val |= CMPSS_COMPDACHCTL_RAMPDIR;
    }

    /* Emulation (freesoft) control (module-level) */
    val |= (uint16)(((uint16)InstCfg->FreeSoft << CMPSS_COMPDACHCTL_FREESOFT_S) & CMPSS_COMPDACHCTL_FREESOFT_M);

    return val;
}

static FUNC(uint16, CDD_CMPSS_CODE)
    Cdd_Cmpss_Priv_BuildDachCtl2(P2CONST(Cdd_Cmpss_HwInstanceCfgType, AUTOMATIC, CDD_CMPSS_CONST) InstCfg)
{
    uint16 val = 0U;

    /* Diode Emulation enable */
    if (TRUE == InstCfg->DeModeCfg.Enable)
    {
        val |= CMPSS_COMPDACHCTL2_DEENABLE;
    }

    /* DE active signal select - direct 5-bit field, no upper-group split (unlike ramp/blank) */
    val |= (uint16)(((uint16)InstCfg->DeModeCfg.ActiveSel << CMPSS_COMPDACHCTL2_DEACTIVESEL_S) &
                    CMPSS_COMPDACHCTL2_DEACTIVESEL_M);

    /* Blanking upper group select */
    if (TRUE == CDD_CMPSS_EPWM_SOURCE_TO_USEL(InstCfg->HighBlankCfg.Source))
    {
        val |= CMPSS_COMPDACHCTL2_BLANKSOURCEUSEL;
    }

    /* Ramp source upper group select */
    if (TRUE == CDD_CMPSS_EPWM_SOURCE_TO_USEL(InstCfg->HighRampCfg.Source))
    {
        val |= CMPSS_COMPDACHCTL2_RAMPSOURCEUSEL;
    }

    /* Cross-trigger configuration */
    val |= (uint16)(((uint16)InstCfg->XtrigCfg << CMPSS_COMPDACHCTL2_XTRIGCFG_S) & CMPSS_COMPDACHCTL2_XTRIGCFG_M);

    return val;
}

static FUNC(uint16, CDD_CMPSS_CODE)
    Cdd_Cmpss_Priv_BuildDaclCtl(P2CONST(Cdd_Cmpss_SingleDacCfgType, AUTOMATIC, CDD_CMPSS_CONST) DacCfg,
                                P2CONST(Cdd_Cmpss_SingleBlankCfgType, AUTOMATIC, CDD_CMPSS_CONST) BlankCfg,
                                P2CONST(Cdd_Cmpss_RampCfgType, AUTOMATIC, CDD_CMPSS_CONST) LowRampCfg)
{
    uint16 val = 0U;

    /* DAC source: 0=static shadow, 1=ramp output */
    if (CDD_CMPSS_DAC_SOURCE_RAMP == DacCfg->DacSource)
    {
        val |= CMPSS_COMPDACLCTL_DACSOURCE;
    }

    /* Ramp source index (bits [4:1]) */
    val |= (uint16)(((uint16)CDD_CMPSS_EPWM_SOURCE_TO_REGVAL(LowRampCfg->Source) << CMPSS_COMPDACLCTL_RAMPSOURCE_S) &
                    CMPSS_COMPDACLCTL_RAMPSOURCE_M);

    /* Ramp shadow load select: 0=from active reference, 1=from shadow reference */
    if (CDD_CMPSS_RAMP_LOAD_FROM_SHADOW == LowRampCfg->LoadSel)
    {
        val |= CMPSS_COMPDACLCTL_RAMPLOADSEL;
    }

    /* Blanking source index */
    val |= (uint16)(((uint16)CDD_CMPSS_EPWM_SOURCE_TO_REGVAL(BlankCfg->Source) << CMPSS_COMPDACLCTL_BLANKSOURCE_S) &
                    CMPSS_COMPDACLCTL_BLANKSOURCE_M);

    /* Blanking enable */
    if (TRUE == BlankCfg->Enable)
    {
        val |= CMPSS_COMPDACLCTL_BLANKEN;
    }

    /* Ramp direction: 0=decrement, 1=increment */
    if (CDD_CMPSS_RAMP_DIR_INCREMENT == LowRampCfg->Dir)
    {
        val |= CMPSS_COMPDACLCTL_RAMPDIR;
    }

    return val;
}

static FUNC(uint16, CDD_CMPSS_CODE)
    Cdd_Cmpss_Priv_BuildDaclCtl2(P2CONST(Cdd_Cmpss_SingleBlankCfgType, AUTOMATIC, CDD_CMPSS_CONST) BlankCfg,
                                 P2CONST(Cdd_Cmpss_RampCfgType, AUTOMATIC, CDD_CMPSS_CONST) LowRampCfg)
{
    uint16 val = 0U;

    /* COMPDACLCTL2: blanking and ramp upper group selects only (no DE mode or FREESOFT for Low) */
    if (TRUE == CDD_CMPSS_EPWM_SOURCE_TO_USEL(BlankCfg->Source))
    {
        val |= CMPSS_COMPDACLCTL2_BLANKSOURCEUSEL;
    }

    if (TRUE == CDD_CMPSS_EPWM_SOURCE_TO_USEL(LowRampCfg->Source))
    {
        val |= CMPSS_COMPDACLCTL2_RAMPSOURCEUSEL;
    }

    return val;
}

static FUNC(uint16, CDD_CMPSS_CODE)
    Cdd_Cmpss_Priv_BuildCompCtlSourceBits(P2CONST(Cdd_Cmpss_CompCfgType, AUTOMATIC, CDD_CMPSS_CONST) HighCompCfg,
                                          P2CONST(Cdd_Cmpss_CompCfgType, AUTOMATIC, CDD_CMPSS_CONST) LowCompCfg)
{
    /* Shared per-side bit builder - also used by Priv_RMWCompSide() so the Source/Invert/AsyncEn
     * bit logic is not duplicated between the two callers. */
    return Cdd_Cmpss_Priv_BuildCompCtlSideBits(CDD_CMPSS_SIDE_HIGH, HighCompCfg) |
           Cdd_Cmpss_Priv_BuildCompCtlSideBits(CDD_CMPSS_SIDE_LOW, LowCompCfg);
}

static FUNC(uint16, CDD_CMPSS_CODE)
    Cdd_Cmpss_Priv_BuildCompCtlSideBits(VAR(Cdd_Cmpss_CompSideType, AUTOMATIC) Side,
                                        P2CONST(Cdd_Cmpss_CompCfgType, AUTOMATIC, CDD_CMPSS_CONST) CompCfg)
{
    uint16 val = 0U;
    uint16 source_bit;
    uint16 invert_bit;
    uint16 async_bit;

    if (CDD_CMPSS_SIDE_HIGH == Side)
    {
        source_bit = (uint16)CMPSS_COMPCTL_COMPHSOURCE;
        invert_bit = (uint16)CMPSS_COMPCTL_COMPHINV;
        async_bit  = (uint16)CMPSS_COMPCTL_ASYNCHEN;
    }
    else
    {
        source_bit = (uint16)CMPSS_COMPCTL_COMPLSOURCE;
        invert_bit = (uint16)CMPSS_COMPCTL_COMPLINV;
        async_bit  = (uint16)CMPSS_COMPCTL_ASYNCLEN;
    }

    if (CDD_CMPSS_COMP_SOURCE_PIN == CompCfg->Source)
    {
        val |= source_bit;
    }
    if (TRUE == CompCfg->Invert)
    {
        val |= invert_bit;
    }
    if (TRUE == CompCfg->AsyncEn)
    {
        val |= async_bit;
    }

    return val;
}

static FUNC(uint16, CDD_CMPSS_CODE)
    Cdd_Cmpss_Priv_BuildCompCtlRoutingBits(VAR(Cdd_Cmpss_CompSideType, AUTOMATIC) Side,
                                           P2CONST(Cdd_Cmpss_CompOutputCfgType, AUTOMATIC, CDD_CMPSS_CONST) Cfg)
{
    uint16 val = 0U;

    if (CDD_CMPSS_SIDE_HIGH == Side)
    {
        val |= (uint16)(((uint16)Cfg->CtripSel << CMPSS_COMPCTL_CTRIPHSEL_S) & CMPSS_COMPCTL_CTRIPHSEL_M);
        val |= (uint16)(((uint16)Cfg->CtripoutSel << CMPSS_COMPCTL_CTRIPOUTHSEL_S) & CMPSS_COMPCTL_CTRIPOUTHSEL_M);
    }
    else
    {
        val |= (uint16)(((uint16)Cfg->CtripSel << CMPSS_COMPCTL_CTRIPLSEL_S) & CMPSS_COMPCTL_CTRIPLSEL_M);
        val |= (uint16)(((uint16)Cfg->CtripoutSel << CMPSS_COMPCTL_CTRIPOUTLSEL_S) & CMPSS_COMPCTL_CTRIPOUTLSEL_M);
    }

    return val;
}

static FUNC(uint16, CDD_CMPSS_CODE)
    Cdd_Cmpss_Priv_BuildFilCtl(VAR(Cdd_Cmpss_CompSideType, AUTOMATIC) Side,
                               P2CONST(Cdd_Cmpss_FilterCfgType, AUTOMATIC, CDD_CMPSS_CONST) FilterCfg)
{
    uint16 val = 0U;

    /* FILTINSEL + SAMPWIN + THRESH only - FILINIT is a one-shot write triggered separately by
     * Priv_TriggerFilterInit() and is never part of the static field-building logic. */
    if (CDD_CMPSS_SIDE_HIGH == Side)
    {
        val |=
            (uint16)(((uint16)FilterCfg->FiltInSel << CMPSS_CTRIPHFILCTL_FILTINSEL_S) & CMPSS_CTRIPHFILCTL_FILTINSEL_M);
        val |= (uint16)(((uint16)FilterCfg->SampWin << CMPSS_CTRIPHFILCTL_SAMPWIN_S) & CMPSS_CTRIPHFILCTL_SAMPWIN_M);
        val |= (uint16)(((uint16)FilterCfg->Thresh << CMPSS_CTRIPHFILCTL_THRESH_S) & CMPSS_CTRIPHFILCTL_THRESH_M);
    }
    else
    {
        val |=
            (uint16)(((uint16)FilterCfg->FiltInSel << CMPSS_CTRIPLFILCTL_FILTINSEL_S) & CMPSS_CTRIPLFILCTL_FILTINSEL_M);
        val |= (uint16)(((uint16)FilterCfg->SampWin << CMPSS_CTRIPLFILCTL_SAMPWIN_S) & CMPSS_CTRIPLFILCTL_SAMPWIN_M);
        val |= (uint16)(((uint16)FilterCfg->Thresh << CMPSS_CTRIPLFILCTL_THRESH_S) & CMPSS_CTRIPLFILCTL_THRESH_M);
    }

    return val;
}

#define CDD_CMPSS_STOP_SEC_CODE
#include "Cdd_Cmpss_MemMap.h"

/*********************************************************************************************************************
 *  End of File: Cdd_Cmpss_Priv.c
 *********************************************************************************************************************/

/*******************************************************************************
* File Name:   main.c
*
* Description: CM33 Secure Project for PSE84_all (KIT_PSE84_AI).
* Boots the non-secure CM33 application after BSP initialization.
*
* SPDX-License-Identifier: Apache-2.0
*******************************************************************************/

#include "cy_pdl.h"
#include "cybsp.h"

#define CM33_NS_APP_BOOT_ADDR      (CYMEM_CM33_0_m33_nvm_START + CYBSP_MCUBOOT_HEADER_SIZE)

int main(void)
{
    uint32_t ns_stack;
    cy_cmse_funcptr NonSecure_ResetHandler;
    cy_rslt_t result;

    result = cybsp_init();
    if (CY_RSLT_SUCCESS != result)
    {
        __disable_irq();
        CY_ASSERT(0);
        while (true)
        {
        }
    }

    __enable_irq();

    ns_stack = (uint32_t)(*((uint32_t*)CM33_NS_APP_BOOT_ADDR));
    __TZ_set_MSP_NS(ns_stack);

    NonSecure_ResetHandler = (cy_cmse_funcptr)(*((uint32_t*)(CM33_NS_APP_BOOT_ADDR + 4)));
    NonSecure_ResetHandler();

    for (;;)
    {
    }
}

/* [] END OF FILE */

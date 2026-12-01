/*******************************************************************************
* File Name        : main.c
*
* Description      : CM55 core project for PSE84_all (KIT_PSE84_AI).
* Enters deep sleep; CM33_NS can wake/use it as needed.
*
* SPDX-License-Identifier: Apache-2.0
*******************************************************************************/

#include "cybsp.h"

int main(void)
{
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

    for (;;)
    {
        Cy_SysPm_CpuEnterDeepSleep(CY_SYSPM_WAIT_FOR_INTERRUPT);
    }
}

/* [] END OF FILE */

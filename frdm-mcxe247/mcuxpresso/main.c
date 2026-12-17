/*
 * Copyright 2019 NXP
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include "board.h"
#include "app.h"
#include "fsl_debug_console.h"
#include "mongoose.h"

/*******************************************************************************
 * Variables
 ******************************************************************************/
static volatile uint64_t g_systickCounter;

/*******************************************************************************
 * Code
 ******************************************************************************/
void SysTick_Handler(void)
{
    g_systickCounter++;
}

uint64_t mg_millis(void)
{
    /* A 64-bit load is not atomic on Cortex-M4. Preserve the IRQ state. */
    uint32_t primask = __get_PRIMASK();
    __disable_irq();
    uint64_t ticks = g_systickCounter;
    __set_PRIMASK(primask);
    return ticks;
}

int _write(int fd, char *ptr, int len)
{
    if (fd != 1 && fd != 2)
    {
        errno = EBADF;
        return -1;
    }
    for (int i = 0; i < len; i++)
    {
        DbgConsole_Putchar(ptr[i]);
    }
    return len;
}

static void log_putchar(char c, void *param)
{
    (void) param;
    DbgConsole_Putchar(c);
}

/*!
 * @brief Main function
 */
int main(void)
{
    /* Board pin init */
    BOARD_InitHardware();
    mg_log_set_fn(log_putchar, NULL);
    MG_INFO(("FRDM-MCXE247 dashboard starting"));

    /* Set systick reload value to generate 1ms interrupt */
    if (SysTick_Config(SystemCoreClock / 1000U))
    {
        MG_ERROR(("Failed to configure the 1 ms SysTick"));
        while (1)
        {
        }
    }

    struct mg_mgr mgr;
    mg_mgr_init(&mgr);
    mg_dash_init(&mgr);

    for (;;)
    {
        mg_mgr_poll(&mgr, 1);
        mg_dash_poll(&mgr);
    }
}

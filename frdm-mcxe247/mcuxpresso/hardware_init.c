/*
 * Copyright 2025 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

/*${header:start}*/
#include "pin_mux.h"
#include "board.h"
#include "peripherals.h"
/*${header:end}*/

/*${function:start}*/
void BOARD_InitHardware(void)
{
    /* Allow the Ethernet DMA master to access SRAM. */
    SYSMPU->CESR &= ~SYSMPU_CESR_VLD(1);
    BOARD_InitBootPins();
    BOARD_InitBootClocks();
    BOARD_InitDebugConsole();
    BOARD_InitBootPeripherals();

    CLOCK_EnableClock(kCLOCK_Enet);
    GPIO_PinWrite(BOARD_INITPINS_MII_RMII_PHY_RST_GPIO, BOARD_INITPINS_MII_RMII_PHY_RST_PIN, 0U);
    SDK_DelayAtLeastUs(100000U, CLOCK_GetFreq(kCLOCK_CoreSysClk));
    GPIO_PinWrite(BOARD_INITPINS_MII_RMII_PHY_RST_GPIO, BOARD_INITPINS_MII_RMII_PHY_RST_PIN, 1U);
}
/*${function:end}*/

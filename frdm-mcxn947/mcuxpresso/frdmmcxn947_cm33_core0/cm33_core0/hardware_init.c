/* Copyright 2022 NXP
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include "pin_mux.h"
#include "peripherals.h"
#include "board.h"

void BOARD_InitHardware(void)
{
    BOARD_InitBootPins();
    BOARD_InitBootClocks();
    BOARD_InitBootPeripherals();
    BOARD_InitDebugConsole();

    if (SysTick_Config(SystemCoreClock / 1000U) != 0U)
    {
        for (;;) {}
    }

    /* The PHY supplies the external 50 MHz RMII reference clock. */
    CLOCK_AttachClk(kNONE_to_ENETRMII);
    CLOCK_SetClkDiv(kCLOCK_DivEnetrmiiClk, 0U);
    SYSCON->AHBCLKCTRL2 |= SYSCON_AHBCLKCTRL2_ENET_MASK;
    SYSCON0->PRESETCTRL2 |= SYSCON_PRESETCTRL2_ENET_RST_MASK;
    SYSCON0->PRESETCTRL2 &= ~SYSCON_PRESETCTRL2_ENET_RST_MASK;
    SYSCON0->ENET_PHY_INTF_SEL |= SYSCON_ENET_PHY_INTF_SEL_PHY_SEL_MASK;
    CLOCK_EnableClock(kCLOCK_Enet);
    GPIO_PinWrite(BOARD_INITGPIOPIN_PHY_RST_GPIO, BOARD_INITGPIOPIN_PHY_RST_GPIO_PIN, 0U);
    SDK_DelayAtLeastUs(100000U, CLOCK_GetFreq(kCLOCK_CoreSysClk));
    GPIO_PinWrite(BOARD_INITGPIOPIN_PHY_RST_GPIO, BOARD_INITGPIOPIN_PHY_RST_GPIO_PIN, 1U);
}

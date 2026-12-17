/* Copyright 2021 NXP
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include "pin_mux.h"
#include "peripherals.h"
#include "system_MIMXRT1062.h"
#include "clock_config.h"
#include "board.h"
#include "fsl_iomuxc.h"

void BOARD_InitHardware(void)
{
    DisableIRQ(ENET_IRQn);
    BOARD_ConfigMPU();
    BOARD_InitBootPins();
    BOARD_InitBootClocks();
    BOARD_InitDebugConsole();
    BOARD_InitBootPeripherals();
    SystemCoreClockUpdate();
    if (SysTick_Config(SystemCoreClock / 1000U) != 0U)
    {
        for (;;) {}
    }

    const clock_enet_pll_config_t enetClock = {
        .enableClkOutput = true,
        .loopDivider = 1,
    };
    CLOCK_InitEnetPll(&enetClock);
    IOMUXC_EnableMode(IOMUXC_GPR, kIOMUXC_GPR_ENET1TxClkOutputDir, true);

    /* Config Tools sets the muxing; explicitly set the PHY GPIO directions. */
    CLOCK_EnableClock(kCLOCK_Gpio1);
    const gpio_pin_config_t phyPin = {kGPIO_DigitalOutput, 1U, kGPIO_NoIntmode};
    GPIO_PinInit(GPIO1, 10U, &phyPin);
    GPIO_PinInit(GPIO1, 9U, &phyPin);
    GPIO_PinWrite(GPIO1, 10U, 1U);
    GPIO_PinWrite(GPIO1, 9U, 0U);
    SDK_DelayAtLeastUs(10000U, CLOCK_GetFreq(kCLOCK_CpuClk));
    GPIO_PinWrite(GPIO1, 9U, 1U);
    CLOCK_EnableClock(kCLOCK_Enet);

    /* The Mongoose driver enables RX interrupts after initializing its state. */
    ENET->EIMR = 0U;
    ENET->EIR = ENET->EIR;
    NVIC_ClearPendingIRQ(ENET_IRQn);
    EnableIRQ(ENET_IRQn);
}

/* Same UID-to-MAC mapping used by Mongoose's MCUXpresso i.MX RT support. */
void BOARD_GetMongooseMac(unsigned char *mac)
{
    uint32_t low = OCOTP->CFG0;
    uint32_t high = OCOTP->CFG1;
    mac[0] = 0x02;
    mac[1] = (uint8_t) low;
    mac[2] = (uint8_t) (low >> 10);
    mac[3] = (uint8_t) ((low >> 19) ^ (high >> 19));
    mac[4] = (uint8_t) (high >> 10);
    mac[5] = (uint8_t) high;
}
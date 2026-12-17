/* Copyright 2018-2021 NXP
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include "pin_mux.h"
#include "peripherals.h"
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

    const clock_sys_pll1_config_t sysPll1Config = {
        .pllDiv2En = true,
    };
    CLOCK_InitSysPll1(&sysPll1Config);
    const clock_root_config_t rootCfg = {.mux = 4, .div = 10};
    CLOCK_SetRootClock(kCLOCK_Root_Enet1, &rootCfg);
    IOMUXC_GPR->GPR4 |= IOMUXC_GPR_GPR4_ENET_REF_CLK_DIR_MASK;
    IOMUXC_GPR->GPR28 &= ~IOMUXC_GPR_GPR28_CACHE_ENET_MASK;

    /* Config Tools sets the muxing; explicitly assert PHY reset as an output. */
    const gpio_pin_config_t phyReset = {kGPIO_DigitalOutput, 0U, kGPIO_NoIntmode};
    GPIO_PinInit(GPIO12, 12U, &phyReset);
    SDK_DelayAtLeastUs(10000U, CLOCK_GetFreq(kCLOCK_CpuClk));
    GPIO_PinWrite(GPIO12, 12U, 1U);
    SDK_DelayAtLeastUs(150000U, CLOCK_GetFreq(kCLOCK_CpuClk));
    CLOCK_EnableClock(kCLOCK_Enet);

    /* The Mongoose driver enables RX interrupts after initializing its state. */
    ENET->EIMR = 0U;
    ENET->EIR = ENET->EIR;
    NVIC_ClearPendingIRQ(ENET_IRQn);
    EnableIRQ(ENET_IRQn);
}

/* The SDK silicon-ID helper reads these same two read-only fuse shadow words. */
void BOARD_GetMongooseMac(unsigned char *mac)
{
    uint32_t low = OCOTP->FUSEN[16].FUSE;
    uint32_t high = OCOTP->FUSEN[17].FUSE;
    mac[0] = 0x02;
    mac[1] = (uint8_t) low;
    mac[2] = (uint8_t) (low >> 10);
    mac[3] = (uint8_t) ((low >> 19) ^ (high >> 19));
    mac[4] = (uint8_t) (high >> 10);
    mac[5] = (uint8_t) high;
}
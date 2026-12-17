/* Copyright 2020 NXP
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include "fsl_device_registers.h"
#include "pin_mux.h"
#include "clock_config.h"
#include "peripherals.h"
#include "board.h"
#include "fsl_debug_console.h"
#include "fsl_ocotp.h"
#include <string.h>

void BOARD_InitHardware(void)
{
    BOARD_InitBootPins();
    BOARD_InitBootClocks();
    BOARD_InitDebugConsole();
    BOARD_InitPeripherals();

    if (SysTick_Config(SystemCoreClock / 1000U) != 0U)
    {
        for (;;) {}
    }

    CLOCK_EnableClock(kCLOCK_TddrMciEnetClk);
    RESET_PeripheralReset(kENET_IPG_RST_SHIFT_RSTn);
    RESET_PeripheralReset(kENET_IPG_S_RST_SHIFT_RSTn);
    GPIO_PinWrite(BOARD_INITPINS_PHY_RST_GPIO, BOARD_INITPINS_PHY_RST_PORT, BOARD_INITPINS_PHY_RST_PIN, 0U);
    SDK_DelayAtLeastUs(100000U, CLOCK_GetFreq(kCLOCK_CoreSysClk));
    GPIO_PinWrite(BOARD_INITPINS_PHY_RST_GPIO, BOARD_INITPINS_PHY_RST_PORT, BOARD_INITPINS_PHY_RST_PIN, 1U);
    CLOCK_EnableClock(kCLOCK_EnetIpg);
    CLOCK_EnableClock(kCLOCK_EnetIpgS);
}

/* Use the chip's read-only OTP ID for a stable, locally administered MAC. */
void BOARD_GetMongooseMac(unsigned char *mac)
{
    uint8_t uid[FSL_OCOTP_UID_LENGTH];
    uint32_t len = sizeof(uid);
    if (OCOTP_ReadUniqueID(uid, &len) != kStatus_Success || len != sizeof(uid))
    {
        PRINTF("Failed to read the chip ID for the Ethernet MAC\r\n");
        for (;;) {}
    }
    memset(mac, 0, 6);
    mac[0] = 0x02;
    for (uint32_t i = 0; i < len; i++) mac[1 + i % 5] ^= uid[i];
}
#pragma once

#define MG_ARCH MG_ARCH_ARMGCC
#define MG_ENABLE_TCPIP 1
#define MG_ENABLE_DRIVER_IMXRT11 1
#define MG_IO_SIZE 256
#define MG_ENABLE_CUSTOM_MILLIS 1
#define MG_ENABLE_CUSTOM_MICROS 1
#define MG_OTA MG_OTA_RT1170
#define MG_TCPIP_PHY_ADDR 3
#define MG_DRIVER_MDC_CR 47  // 240 MHz bus / (2 * (47 + 1)) = 2.5 MHz
#define MG_IRAM __attribute__((noinline, section(".data_RAM2")))
#define MG_ETH_RAM __attribute__((section("NonCacheable")))

void BOARD_GetMongooseMac(unsigned char *mac);
#define MG_SET_MAC_ADDRESS(mac) BOARD_GetMongooseMac(mac)
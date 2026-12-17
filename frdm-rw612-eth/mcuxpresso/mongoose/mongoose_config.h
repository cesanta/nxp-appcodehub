#pragma once

#define MG_ARCH MG_ARCH_ARMGCC
#define MG_ENABLE_TCPIP 1
#define MG_ENABLE_DRIVER_RW612 1
#define MG_ENABLE_CUSTOM_MILLIS 1
#define MG_ENABLE_CUSTOM_MICROS 1
#define MG_OTA MG_OTA_RW612
#define MG_IRAM __attribute__((noinline, section(".ramfunc")))

void BOARD_GetMongooseMac(unsigned char *mac);
#define MG_SET_MAC_ADDRESS(mac) BOARD_GetMongooseMac(mac)
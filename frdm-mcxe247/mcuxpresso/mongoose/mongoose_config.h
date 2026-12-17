#pragma once

#include "fsl_device_registers.h"

#define MG_ARCH MG_ARCH_ARMGCC
#define MG_ENABLE_TCPIP 1
#define MG_ENABLE_DRIVER_MCXE 1
#define MG_ENABLE_CUSTOM_MILLIS 1

#define MG_DRIVER_MDC_CR 15  // 80 MHz ENET clock / (2 * (15 + 1)) = 2.5 MHz
#define MG_TCPIP_PHY_ADDR 0

// Derive a stable, locally administered unicast MAC from the device UID.
#define MG_SET_MAC_ADDRESS(mac)                       \
  do {                                                \
    (mac)[0] = 0x02;                                  \
    (mac)[1] = (uint8_t) SIM->UIDH;                    \
    (mac)[2] = (uint8_t) (SIM->UIDL >> 24);             \
    (mac)[3] = (uint8_t) (SIM->UIDL >> 16);             \
    (mac)[4] = (uint8_t) (SIM->UIDL >> 8);              \
    (mac)[5] = (uint8_t) SIM->UIDL;                    \
  } while (0)

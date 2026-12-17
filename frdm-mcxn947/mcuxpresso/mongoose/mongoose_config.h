#pragma once

#define MG_ARCH MG_ARCH_ARMGCC
#define MG_OTA MG_OTA_MCXN
#define MG_ENABLE_TCPIP 1
#define MG_ENABLE_DRIVER_MCXN 1
#define MG_ENABLE_CUSTOM_MILLIS 1
#define MG_ENABLE_CUSTOM_MICROS 1
#define MG_IRAM __attribute__((noinline, section(".ramfunc")))

// The SDK's SILICONID_ReadUniqueID() reads the 16-byte UUID at 0x01100000.
// Fold it into a stable, locally administered unicast MAC address.
#define MG_SET_MAC_ADDRESS(mac)                                          \
  do {                                                                   \
    const volatile uint8_t *uuid_ =                                      \
        (const volatile uint8_t *) (uintptr_t) 0x01100000U;               \
    memset((mac), 0, 6);                                                  \
    (mac)[0] = 0x02;                                                     \
    for (unsigned i_ = 0; i_ < 16; i_++) (mac)[1 + i_ % 5] ^= uuid_[i_]; \
  } while (0)

# Mongoose dashboard for MIMXRT1060-EVKB

Bare-metal MCUXpresso SDK / CMake application for the i.MX RT1062 Cortex-M7.
Mongoose's built-in TCP/IP stack and i.MX RT10xx Ethernet driver serve the full
supplied dashboard from flash: metrics, settings, controls, action buttons,
charts, and live graph updates.

## Build from MCUXpresso for VS Code

1. Open `nxp-appcodehub.code-workspace` from the repository root. It includes
   `mimxrt1060_evkb`. If already open, run **Developer: Reload Window** from the
   command palette after updating the project files.
2. In **MCUXpresso > Projects**, expand `mimxrt1060_evkb`. Its MCU entry should
   identify **evkbmimxrt1060**, **MIMXRT1062xxxxB**, and **core0**.
3. Under **Build Configurations**, right-click **flexspi_nor_debug** and select
   **Set as Default**.
4. Right-click `mimxrt1060_evkb` and select **Build Project**. Select
   **flexspi_nor_release** as default for an optimized build.

Only the two FlexSPI NOR presets are exposed. The folder's standard CMake
build/configure tasks also select `flexspi_nor_debug`.

Each build automatically generates `mongoose_dashboard.elf` and
`mongoose_dashboard.bin` in `flexspi_nor_debug/` or `flexspi_nor_release/`.
The BIN includes the FlexSPI configuration, IVT, and generated DCD. Flash/debug
the ELF with the MCUXpresso debugger. The default launch leaves executable
selection to the extension, so it follows the selected build configuration.

## SDK and toolchain association

This example was validated with MCUXpresso SDK 26.3.0 and Arm GNU 14.2.1.
The active `.vscode/mcuxpresso-tools.json` keeps the SDK's registered installation
path. The extension matches that path against **Imported Repositories**;
using the local `__repo__` junction in this metadata prevents that match.

On another machine, use **Import Project > Folder**, select `mimxrt1060_evkb`,
and associate the installed EVKB-MIMXRT1060 SDK and Arm GNU toolchain. If needed,
use the project's **Configure > Associate Repository** and **Associate Toolchain**
actions. The SDK workspace is the directory containing `mcuxsdk/`.

`mcux_include.json` holds the extension-generated local paths used by the shared
CMake presets. It, the active project metadata, the `__repo__` junction, and
build outputs are ignored by Git. The versioned
`.vscode/mcuxpresso-tools.json.example` is a hardware-metadata reference with
installation-independent environment placeholders, not the active configuration.
No global SDK/toolchain environment variables are needed for the configured
local project.

The presets require CMake 3.27 or newer and Ninja. The Python interpreter found
by CMake needs the SDK's `scripts/requirements-base.txt` packages; MCUXpresso's
configured Python environment can provide them.

Command-line builds from this project directory use the same local setup:

```powershell
cmake --preset flexspi_nor_debug
cmake --build --preset flexspi_nor_debug
cmake --preset flexspi_nor_release
cmake --build --preset flexspi_nor_release
```

## Run

1. Connect the board's debug USB port and open its serial console at 115200 baud,
   8 data bits, no parity, 1 stop bit.
2. Connect Ethernet to a network with a DHCP server and flash the firmware.
3. Read the assigned IPv4 address from the serial logs.
4. Open `http://<board-ip>/` from a browser on the same network.

The dashboard starts with login disabled. If enabled from Settings, the supplied
demo passwords are `admin` and `user`. Settings and control states are held in
RAM; metrics and graphs use the supplied demo data. The existing
`DASHBOARD_CONFIG` hooks in `mongoose/dashboard.c` can connect controls and
graphs to real hardware.

## Application and generated hardware files

The library, `mongoose/dashboard.c`, and packed `mongoose/file_data.c` web assets
come from the previous examples. `main.c` supplies SysTick timekeeping and
routes Mongoose logs to the debug console. Its application loop runs:

```c
struct mg_mgr mgr;
mg_mgr_init(&mgr);
mg_dash_init(&mgr);
for (;;) {
    mg_mgr_poll(&mgr, 1);
    mg_dash_poll(&mgr);
}
```

The generated `mimxrt1060_evkb.mex` files are integrated into:

- `evkbmimxrt1060/clock/clock_config.*`
- `evkbmimxrt1060/dashboard/pin_mux.*`
- `evkbmimxrt1060/evkbmimxrt1060/dcd.*`

The existing empty peripheral initialization is retained in
`evkbmimxrt1060/dashboard/peripherals.*`.

`evkbmimxrt1060/dashboard/hardware_init.c` configures the MPU/caches, generated
pins and clocks, UART, and 1 ms SysTick. It supplies the 50 MHz PHY reference,
initializes the PHY GPIO directions, asserts GPIO1_10 high, pulses GPIO1_9 low
for 10 ms, and enables the Ethernet clock and receive IRQ. The chip's read-only
OCOTP UID supplies a stable locally administered Ethernet MAC address.

`mongoose/mongoose_config.h` selects ARM GCC, the built-in TCP/IP stack,
the i.MX RT10xx Ethernet driver, PHY address 2, the RT1060 OTA backend,
256-byte I/O buffers, and the custom SysTick clocks. No MDC divider override
is needed: the bundled driver's default value of 24 produces 3 MHz MDC from
the generated 150 MHz IPG clock. The KSZ8081 PHY supports up to 10 MHz MDC
([datasheet, table 7-9](https://ww1.microchip.com/downloads/en/DeviceDoc/00002202C.pdf#page=53)).
Both clock APIs use millisecond SysTick resolution, with interrupt-safe 64-bit reads.

CMake reserves 8 KiB for stack and 64 KiB for heap, and defines
`XIP_BOOT_HEADER_ENABLE=1`, `XIP_BOOT_HEADER_DCD_ENABLE=1`, and
`SKIP_SYSCLK_INIT=1` as specified by the integration instructions. The generated
DCD replaces the SDK board's default DCD source.

## Cortex-M7 RAM placement

`linker/MIMXRT1062_flexspi_nor.ld` is a project-local copy of the SDK flash linker
script with two integration changes:

- The `.data_RAM2` OTA routines are collected into `.ram_function` in ITCM.
  The startup RAM-function initialization copies them from flash before main.
- A 32 KiB OCRAM region at `0x202B8000` is reserved for Ethernet descriptors and
  packet buffers. `MG_ETH_RAM` places these in `NonCacheable`, startup zeroes
  them, and MPU region 10 maps the linker-defined region as strongly ordered,
  shareable, non-cacheable, and non-executable. This ensures descriptor stores
  complete before the ENET transmit trigger, addressing the memory-ordering
  condition that caused a transmit stall on RT1170.

This keeps Ethernet DMA storage outside TCM and out of the Cortex-M7 data cache
while retaining the SDK's normal cache configuration elsewhere. CPU accesses
to the DMA pool must be naturally aligned; packet parsing uses copies in ordinary
RAM. The same MPU attributes were verified on RT1170; RT1060 hardware behavior
has not been tested.

The temporary generated `board/` directory is removed after integrating its
files. If Config Tools generates it again, copy the updated files into the
locations above and preserve the application hardware initialization and linker
changes.

## Validation and feature limits

The `flexspi_nor_debug` and `flexspi_nor_release` builds are checked with the
installed SDK/toolchain. Linked-image checks cover the Ethernet and SysTick
handlers, UART logger, DMA-buffer alignment/placement, OTA ITCM placement,
stack/heap sizes, and the generated DCD in the boot image. Project JSON and SDK
association are checked against the installed MCUXpresso extension's parser and
SDK-path matching rules.

Ethernet/DHCP/browser behavior, boot from flash, and flash OTA updates still need
testing on the physical board. HTTP is enabled. HTTPS needs TLS configuration
and a suitable platform random source. File-manager uploads need a writable
filesystem backend; this bare-metal example currently has none. Demo metrics
and volatile settings remain as supplied in `dashboard.c`.
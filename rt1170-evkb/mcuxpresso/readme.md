# Mongoose dashboard for MIMXRT1170-EVKB, CM7

Bare-metal MCUXpresso SDK / CMake application for the RT1176 Cortex-M7.
Mongoose's built-in TCP/IP stack and i.MX RT11xx Ethernet driver serve the full
supplied dashboard: metrics, settings, controls, action buttons, charts,
and live graph updates. The application builds for CM7; no CM4 application
or inter-core messaging is configured.

## Build from MCUXpresso for VS Code

1. Open `nxp-appcodehub.code-workspace` from the repository root. It includes
   `mimxrt1170_evkb`. If already open, run **Developer: Reload Window** from the
   command palette after updating the project files.
2. In **MCUXpresso > Projects**, expand `mimxrt1170_evkb`. Its MCU entry should
   identify **evkbmimxrt1170**, **MIMXRT1176xxxxx**, and **cm7**.
3. Under **Build Configurations**, right-click **flexspi_nor_debug** and select
   **Set as Default**.
4. Right-click `mimxrt1170_evkb` and select **Build Project**. Select
   **flexspi_nor_release** as default for an optimized build.

Only the two CM7 FlexSPI NOR presets are exposed. The folder's standard CMake
build/configure tasks also select `flexspi_nor_debug`.

Each build automatically generates `mongoose_dashboard_cm7.elf` and
`mongoose_dashboard_cm7.bin` in `flexspi_nor_debug/` or `flexspi_nor_release/`.
Flash/debug the ELF with the MCUXpresso debugger. The default launch leaves
executable selection to the extension, so it follows the selected configuration.

The BIN starts at flash address `0x30000000`. It includes padding before the
FlexSPI configuration at `+0x400`, the IVT at `+0x1000`, and the generated DCD.
These offsets are preserved in both the ELF and the complete BIN image.

## SDK and toolchain association

This example was validated with MCUXpresso SDK 26.3.0 and Arm GNU 14.2.1.
The active `.vscode/mcuxpresso-tools.json` keeps the SDK's registered installation
path. The extension matches that path against **Imported Repositories**;
using the local `__repo__` junction in this metadata prevents that match.

On another machine, use **Import Project > Folder**, select `mimxrt1170_evkb`,
and associate the installed EVKB-MIMXRT1170 SDK and Arm GNU toolchain. Choose
**CM7** where a core choice is offered. If needed, use the project's
**Configure > Associate Repository** and **Associate Toolchain** actions.
The SDK workspace is the directory containing `mcuxsdk/`.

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
2. Connect the Ethernet port routed to ENET in the supplied pin configuration
   to a network with a DHCP server, and flash the firmware.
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

The generated `mimxrt1170_evkb.mex` files are integrated into:

- `evkbmimxrt1170_cm7/clock/clock_config.*`
- `evkbmimxrt1170_cm7/dashboard/pin_mux.*`
- `evkbmimxrt1170_cm7/evkbmimxrt1170/dcd.*`

The existing empty peripheral initialization is retained in
`evkbmimxrt1170_cm7/dashboard/peripherals.*`.

`evkbmimxrt1170_cm7/cm7/hardware_init.c` configures the MPU/caches, generated
pins and clocks, UART, and 1 ms SysTick. It sets up SYS PLL1 and the 50 MHz
ENET1 reference clock, selects the reference-clock output direction, applies
the supplied ENET cache workaround, initializes GPIO12_12 as an output,
holds PHY reset low for 10 ms, and waits 150 ms after release. It also enables
the Ethernet clock and receive IRQ. Read-only OCOTP UID shadow words supply
a stable locally administered Ethernet MAC address.

`mongoose/mongoose_config.h` selects ARM GCC, the built-in TCP/IP stack,
the i.MX RT11xx Ethernet driver, PHY address 3, the RT1170 OTA backend,
256-byte I/O buffers, and custom SysTick clocks. The MDC divider is 47 for
the generated 240 MHz bus clock, yielding 2.5 MHz. This adjusts the attachment's
divider for the clock actually generated by this MEX configuration.
Both clock APIs use millisecond resolution, with interrupt-safe 64-bit reads.

CMake reserves 8 KiB for stack and 104 KiB for heap, and defines
`XIP_BOOT_HEADER_ENABLE=1` and `XIP_BOOT_HEADER_DCD_ENABLE=1`. The generated
DCD replaces the SDK board's default DCD source.

## Cortex-M7 RAM and image layout

`linker/MIMXRT1176_cm7_flexspi_nor.ld` is a project-local copy of the SDK flash
linker script with these integration changes:

- `.data_RAM2` OTA routines are collected into `.ram_function` in ITCM.
  Startup copies them from flash before main.
- A 32 KiB OCRAM region at `0x20338000` is reserved for Ethernet descriptors
  and packet buffers. `MG_ETH_RAM` places these in `NonCacheable`, startup
  zeroes them, and MPU region 10 maps the linker-defined region as strongly
  ordered, shareable, non-cacheable, and non-executable. This ensures descriptor
  stores complete before the ENET transmit trigger; non-cacheable Normal memory
  allowed transmission to stall until another frame was submitted.
- The flash-configuration section begins at flash base with `0x400` bytes of
  padding. The actual flash configuration remains at `0x30000400`, while the
  complete BIN retains the image offsets expected by the OTA flash backend.

Ethernet DMA storage is outside CM7 TCM and out of the CPU data cache; the
SDK's normal cache configuration is retained elsewhere. CPU accesses to the
DMA pool must be naturally aligned; packet parsing uses copies in ordinary RAM.
This memory layout is for this CM7-only example and should be revisited before
adding CM4/shared RAM.

The temporary generated `board/` directory is removed after integrating its
files. If Config Tools generates it again, copy the updated files into the
locations above and preserve the application hardware initialization and linker
changes.

## Validation and feature limits

The `flexspi_nor_debug` and `flexspi_nor_release` builds are checked with the
installed SDK/toolchain. Linked-image checks cover CM7 handlers, UART logging,
DMA-buffer alignment/placement, OTA ITCM placement, stack/heap sizes, and the
flash configuration, IVT and generated DCD in the complete BIN. Project JSON
and SDK association are checked against the installed MCUXpresso extension's
parser and SDK-path matching rules.

Ethernet/DHCP/browser behavior, boot from flash, and flash OTA updates still need
testing on the physical board. HTTP is enabled. HTTPS needs TLS configuration
and a suitable platform random source. File-manager uploads need a writable
filesystem backend; this bare-metal example currently has none. Demo metrics
and volatile settings remain as supplied in `dashboard.c`.

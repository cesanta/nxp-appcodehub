# Mongoose dashboard for FRDM-RW612

Bare-metal MCUXpresso SDK / CMake application for the RW612 Cortex-M33.
Mongoose's built-in TCP/IP stack and RW612 Ethernet driver serve the full
supplied dashboard from flash: metrics, settings, controls, action buttons,
charts, and live graph updates. Networking in this example uses Ethernet.

## Build from MCUXpresso for VS Code

1. Open `nxp-appcodehub.code-workspace` from the repository root. This workspace
   includes `frdm_rw612`. If it is already open, run **Developer: Reload Window**
   from the command palette after updating the project files.
2. In **MCUXpresso > Projects**, expand `frdm_rw612`. Its MCU entry should show
   **RW612**, **frdmrw612**, and **cm33**.
3. Under **Build Configurations**, right-click **flash_debug** and choose
   **Set as Default**.
4. Right-click `frdm_rw612` and choose **Build Project**. Use **flash_release**
   as the default configuration when an optimized build is wanted.

The supported presets are `flash_debug` and `flash_release`; both execute from
external flash. The original RAM presets are omitted to avoid selecting the
wrong application layout. The folder's standard CMake build/configure tasks
also select `flash_debug`.

Each build automatically generates `mongoose_dashboard.elf` and
`mongoose_dashboard.bin` in `flash_debug/` or `flash_release/`. Flash/debug the
ELF through MCU-LINK. The default debug launch leaves executable selection to
the extension, so it follows the selected build configuration.

## SDK and toolchain association

This example was validated with MCUXpresso SDK 26.3.0 and Arm GNU 14.2.1.
The active `.vscode/mcuxpresso-tools.json` keeps the SDK's registered installation
path. The extension matches that path against **Imported Repositories**;
using the local `__repo__` junction in this metadata prevents that match.

On another machine, use **Import Project > Folder**, select `frdm_rw612`, and
choose the installed RW612 SDK and Arm GNU toolchain. If necessary, use the
project's **Configure > Associate Repository** and **Associate Toolchain**
actions. The SDK workspace is the directory containing `mcuxsdk/`.

`mcux_include.json` holds the extension-generated local paths used by the shared
CMake presets. It, the active project metadata, the `__repo__` junction, and
build outputs are ignored by Git. The versioned
`.vscode/mcuxpresso-tools.json.example` records the hardware metadata with
installation-independent environment placeholders; it is a reference template,
not the active configuration. No global SDK/toolchain environment variables
are needed for the configured local project.

CMake 3.27 or newer and Ninja are required by the presets. The Python interpreter
selected by CMake must have the SDK's `scripts/requirements-base.txt` packages
installed; MCUXpresso's configured Python environment can provide these.

Command-line builds from this project directory use the same local setup:

```powershell
cmake --preset flash_debug
cmake --build --preset flash_debug
cmake --preset flash_release
cmake --build --preset flash_release
```

## Run

1. Connect the MCU-LINK USB port and open its serial console at 115200 baud,
   8 data bits, no parity, 1 stop bit.
2. Connect Ethernet to a network with a DHCP server and flash the firmware.
3. Read the assigned IPv4 address from the serial logs.
4. Open `http://<board-ip>/` from a browser on the same network.

The supplied dashboard starts with login disabled. If enabled from Settings,
the demo passwords are `admin` and `user`. Settings and control states are
held in RAM; metrics and graphs use the supplied demo data. The existing
`DASHBOARD_CONFIG` hooks in `mongoose/dashboard.c` can connect controls and
graphs to real hardware.

## Application and hardware integration

The library, `mongoose/dashboard.c`, and packed `mongoose/file_data.c` assets
come from the previous examples. The application in `main.c` routes Mongoose logs to the debug console and runs:

```c
struct mg_mgr mgr;
mg_mgr_init(&mgr);
mg_dash_init(&mgr);
for (;;) {
    mg_mgr_poll(&mgr, 1);
    mg_dash_poll(&mgr);
}
```

Generated `FRDM-RW612.mex` files are integrated into:

- `frdmrw612/frdmrw612/clock_config.*`
- `frdmrw612/dashboard/pin_mux.*`
- `frdmrw612/dashboard/peripherals.*`

`frdmrw612/dashboard/hardware_init.c` initializes the generated hardware,
console, and 1 ms SysTick; enables the Ethernet clock, resets the Ethernet IP,
and pulses PHY reset low for 100 ms. A read-only OTP unique-ID query supplies
a stable locally administered Ethernet MAC. Both Mongoose clock APIs use the
millisecond SysTick resolution, with interrupt-safe 64-bit reads.

`mongoose/mongoose_config.h` selects ARM GCC, the built-in TCP/IP stack,
the RW612 Ethernet driver, the RW612 flash OTA backend, and `.ramfunc` placement
for flash routines. CMake reserves 8 KiB for stack and 104 KiB for heap.
`linker/RW612_flash.ld` is a project-local copy of the SDK flash linker script
with `.ramfunc*` included in initialized SRAM; startup copies these routines
from flash into RAM.

The temporary generated `board/` directory is removed after integrating its
files. If Config Tools generates it again, copy the updated files into the
locations above and preserve the application hardware initialization.

## Validation and feature limits

The `flash_debug` and `flash_release` builds are checked with the installed
SDK/toolchain, including the Ethernet interrupt handler and SRAM placement of
OTA flash routines. SDK association and JSON encoding are checked against the
installed MCUXpresso extension's parser and SDK-path matching rules.
Ethernet/DHCP/browser behavior and flash OTA updates still need testing on the
physical board.

HTTP is enabled. HTTPS requires TLS configuration and a suitable platform
random source. File-manager uploads require a writable filesystem backend;
this bare-metal project currently has none. Demo metrics and volatile
settings remain as supplied in `dashboard.c`.
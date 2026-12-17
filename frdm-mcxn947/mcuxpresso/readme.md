# Mongoose dashboard for FRDM-MCXN947

Bare-metal MCUXpresso SDK / CMake application for Cortex-M33 core 0. It uses
Mongoose's built-in TCP/IP stack and MCXN Ethernet driver to serve the full
supplied dashboard from flash: metrics, settings, controls, action buttons,
charts, and live graph updates.

## Build

Install the MCUXpresso SDK for FRDM-MCXN947, its Python build dependencies,
Arm GNU toolchain, CMake 3.27 or newer, and Ninja. This example was validated
with SDK 26.3.0 and Arm GNU 14.2.1.

For MCUXpresso for VS Code:

1. Open `nxp-appcodehub.code-workspace` from the repository root to load both
   board projects, or use **File > Add Folder to Workspace** for this folder.
2. If the project needs setup, choose **Import Project > Folder**, select
   `frdm_mcxn947`, and associate your FRDM-MCXN947 SDK and Arm GNU toolchain.
   Import the existing project in place.
3. In the MCUXpresso **Projects** view, expand `frdm_mcxn947`, set `debug` or
   `release` as the default build configuration, then choose **Build Project**.

The extension generates the machine-local `mcux_include.json` with the selected
SDK and toolchain paths. The shared presets inherit its environment settings.
The local `__repo__` junction points to the associated SDK. The extension metadata
`.vscode/mcuxpresso-tools.json` records the SDK's registered installation path;
using the junction path here prevents SDK association. These local files
are ignored by Git; no global SDK/toolchain environment variables are required.
On another machine, import the project and select that machine's installations.
The versioned `.vscode/mcuxpresso-tools.json.example` records the hardware metadata
without installation-specific paths; the active JSON file is machine-local.

After importing/associating the project, command-line builds also work from
this directory:

```powershell
cmake --preset debug
cmake --build --preset debug
cmake --preset release
cmake --build --preset release
```

Ensure the Python interpreter found by CMake has the SDK's
`scripts/requirements-base.txt` packages installed. MCUXpresso's configured
Python virtual environment can supply these dependencies.

Each build produces `mongoose_dashboard_cm33_core0.elf` and
`mongoose_dashboard_cm33_core0.bin` in `debug/` or `release/`. Flash the ELF
using MCU-LINK or the MCUXpresso debugger.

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

## Application and board integration

`main.c` provides SysTick timekeeping and debug-console output. Its application
logic is:

```c
struct mg_mgr mgr;
mg_mgr_init(&mgr);
mg_dash_init(&mgr);
for (;;) {
    mg_mgr_poll(&mgr, 1);
    mg_dash_poll(&mgr);
}
```

The Mongoose library, full dashboard backend, and packed web assets were copied
from the FRDM-MCXE247 example. `mongoose/mongoose_config.h` selects the MCXN
driver, MCXN flash OTA backend, and `.ramfunc` placement for flash routines.
The device UUID supplies a stable locally administered MAC address.

Generated files from `FRDM-MCXN947.mex` are integrated into:

- `frdmmcxn947_cm33_core0/frdmmcxn947/clock_config.*`
- `frdmmcxn947_cm33_core0/dashboard/pin_mux.*`
- `frdmmcxn947_cm33_core0/dashboard/peripherals.*`

`frdmmcxn947_cm33_core0/cm33_core0/hardware_init.c` starts the configured
150 MHz clock and 1 ms SysTick, configures RMII, enables the Ethernet MAC,
and pulses PHY reset low for 100 ms. CMake reserves 8 KiB for stack and
104 KiB for heap. Both Mongoose clock APIs use the millisecond SysTick
resolution, with interrupt-safe 64-bit reads.

The temporary generated `board/` directory is removed after its files are
integrated. If Config Tools generates it again, copy the updated files into
the locations above and preserve the application hardware initialization.

## Validation and feature limits

Debug and release builds are checked with the installed SDK/toolchain. The
build includes the MCXN flash OTA backend and places its flash routines in
RAM. Ethernet/DHCP/browser behavior and flash OTA updates still need testing
on the physical board.

HTTP is enabled. HTTPS requires TLS configuration and a suitable platform
random source. File-manager uploads require a writable filesystem backend;
this bare-metal project currently has none. Demo metrics and volatile
settings remain as supplied in `dashboard.c`.


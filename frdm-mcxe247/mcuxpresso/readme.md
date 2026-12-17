# Mongoose dashboard for FRDM-MCXE247

Bare-metal MCUXpresso SDK / CMake application using Mongoose's built-in TCP/IP
stack and MCXE Ethernet driver. The full dashboard backend is in
`mongoose/dashboard.c`; `mongoose/file_data.c` contains the embedded web UI.

`main.c` initializes the board, starts the 1 ms SysTick, and runs:

```c
struct mg_mgr mgr;
mg_mgr_init(&mgr);
mg_dash_init(&mgr);
for (;;) {
    mg_mgr_poll(&mgr, 1);
    mg_dash_poll(&mgr);
}
```

The dashboard includes device metrics, settings, controls, action buttons,
charts, and live graph updates. The supplied backend uses demo metrics and
in-memory settings and control states. Hardware bindings can be added using the
existing `DASHBOARD_CONFIG` hooks in `dashboard.c`.

## Build

Use the MCUXpresso VS Code extension, or run these commands from `armgcc/`:

```powershell
cmake --preset debug
cmake --build --preset debug
cmake --preset release
cmake --build --preset release
```

The SDK and compiler locations are configured in `armgcc/mcux_include.json`.
Each build produces `mongoose_dashboard.elf` and `mongoose_dashboard.bin` in
`armgcc/debug/` or `armgcc/release/`. Flash the ELF using MCU-LINK or the
MCUXpresso debugger.

## Run

1. Connect the MCU-LINK USB port and open its serial console at 115200 baud,
   8 data bits, no parity, 1 stop bit.
2. Connect Ethernet to a network with a DHCP server and flash the firmware.
3. Read the assigned IPv4 address from the serial logs.
4. Open `http://<board-ip>/` in a browser on the same network.

The web UI is served from flash. Login is disabled by default, matching the
supplied dashboard. If enabled from Settings, the demo passwords are `admin`
and `user`.

## Platform configuration

`hardware_init.c` uses the generated pin, clock, and peripheral initialization,
disables SYSMPU for Ethernet DMA, initializes the debug console, enables the
Ethernet clock, and pulses PHY reset low for 100 ms.

`mongoose/mongoose_config.h` selects ARM GCC, the built-in TCP/IP stack, the MCXE
driver, PHY address 0, and MDC divider 15 for the configured 80 MHz ENET clock.
The MAC address is derived from the device UID. SysTick supplies a 64-bit uptime
counter with interrupt-safe reads. CMake reserves 8 KiB for stack and 104 KiB for
heap, as specified by the integration instructions.

The generated `clock_config.*`, `pin_mux.*`, and `peripherals.*` remain at the
project root beside `FRDM-MCXE247.mex`. Preserve the platform changes in
`hardware_init.c` when regenerating hardware initialization code.

## Feature limits

This configuration serves the full supplied dashboard over HTTP. The HTTPS
listener is compiled only when TLS is enabled; enabling it also requires a
suitable platform random source. The bare-metal build has no writable
filesystem or flash OTA implementation, so the supplied file-manager and OTA
controls need platform storage/update backends to operate. Settings reset on
reboot and metrics/graphs remain the supplied demo data until hardware hooks
are added.

Debug and release builds have been checked with the installed MCUXpresso SDK
and Arm GNU toolchain. Ethernet/DHCP/browser operation still needs validation
on the physical board.

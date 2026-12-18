# Mongoose dashboard for MIMXRT1170-EVKB

A browser-based dashboard running on the MIMXRT1170-EVKB Cortex-M7, using
Mongoose's built-in TCP/IP stack over Ethernet. The web interface is embedded
in the firmware and provides metrics, live charts, settings, and controls.
Metrics and graphs use demo data; settings and control states reset on reboot.

## Build

Install MCUXpresso for VS Code, the MIMXRT1170-EVKB SDK, and an Arm GNU toolchain.

1. In MCUXpresso, choose **Import Project > Folder** and select
   `mimxrt1170_evkb`. Associate the board SDK and Arm GNU toolchain. Select CM7.
2. In **Projects > Build Configurations**, set `flexspi_nor_debug` as default
   (or `flexspi_nor_release` for an optimized build).
3. Right-click the project and choose **Build Project**.

After import, you can also build from the project folder:

```sh
cmake --preset flexspi_nor_debug
cmake --build --preset flexspi_nor_debug
```

The selected configuration produces `mongoose_dashboard_cm7.elf` and
`mongoose_dashboard_cm7.bin` in `flexspi_nor_debug/` or
`flexspi_nor_release/`.

## Run

1. Connect the board's debug USB port. Open its serial port at **115200 baud,
   8-N-1**.
2. Connect the ENET (10/100) Ethernet port to a router or switch on a network with DHCP.
3. Start a debug session in MCUXpresso to flash the ELF, then press **Continue**
   to run the application.
4. Read the assigned IP address from the serial output and open
   `http://<board-ip>/` in a browser on the same network.

Login is disabled by default. If enabled in Settings, the demo passwords are
`admin` and `user`.

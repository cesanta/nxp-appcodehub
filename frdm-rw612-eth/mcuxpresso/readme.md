# Mongoose dashboard for FRDM-RW612

A browser-based dashboard running on the FRDM-RW612, using
Mongoose's built-in TCP/IP stack over Ethernet. The web interface is embedded
in the firmware and provides metrics, live charts, settings, and controls.
Metrics and graphs use demo data; settings and control states reset on reboot.

## Build

Install MCUXpresso for VS Code, the FRDM-RW612 SDK, and an Arm GNU toolchain.

1. In MCUXpresso, choose **Import Project > Folder** and select
   `frdm_rw612`. Associate the board SDK and Arm GNU toolchain.
2. In **Projects > Build Configurations**, set `flash_debug` as default
   (or `flash_release` for an optimized build).
3. Right-click the project and choose **Build Project**.

After import, you can also build from the project folder:

```sh
cmake --preset flash_debug
cmake --build --preset flash_debug
```

The selected configuration produces `mongoose_dashboard.elf` and
`mongoose_dashboard.bin` in `flash_debug/` or
`flash_release/`.

## Run

1. Connect the board's debug USB port. Open its serial port at **115200 baud,
   8-N-1**.
2. Connect Ethernet to a router or switch on a network with DHCP.
3. Start a debug session in MCUXpresso to flash the ELF, then press **Continue**
   to run the application.
4. Read the assigned IP address from the serial output and open
   `http://<board-ip>/` in a browser on the same network.

Login is disabled by default. If enabled in Settings, the demo passwords are
`admin` and `user`.

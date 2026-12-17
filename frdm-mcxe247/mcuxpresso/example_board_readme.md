# FRDM-MCXE247 dashboard board setup

Required hardware:

- FRDM-MCXE247 board
- USB-C cable connected to the MCU-LINK USB port
- Ethernet cable connected to a network with DHCP
- Computer with a serial terminal and web browser

Flash `armgcc/debug/mongoose_dashboard.elf` or
`armgcc/release/mongoose_dashboard.elf`, then reset or run from the debugger.
Open the MCU-LINK serial port at 115200 baud, 8-N-1. After DHCP assigns an IPv4
address, browse to `http://<board-ip>/` on the same network.

The firmware serves the full embedded Mongoose dashboard. Metrics and graph
signals use the supplied demo data; control states and settings are held in
RAM. See `readme.md` for build commands and platform feature limits.

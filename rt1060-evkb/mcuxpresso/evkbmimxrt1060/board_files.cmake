# Copyright 2026 NXP
# SPDX-License-Identifier: BSD-3-Clause

mcux_add_configuration(
    CC "-DSDK_DEBUGCONSOLE=1"
    CX "-DSDK_DEBUGCONSOLE=1"
)
mcux_add_source(
    SOURCES evkbmimxrt1060/board.c
            evkbmimxrt1060/board.h
            evkbmimxrt1060/dcd.c
            evkbmimxrt1060/dcd.h
            clock/clock_config.c
            clock/clock_config.h
            dashboard/pin_mux.c
            dashboard/pin_mux.h
            dashboard/peripherals.c
            dashboard/peripherals.h
            dashboard/app.h
            dashboard/hardware_init.c
)
mcux_add_include(INCLUDES evkbmimxrt1060 clock dashboard)
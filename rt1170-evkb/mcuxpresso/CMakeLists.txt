# Copyright 2026 NXP
# SPDX-License-Identifier: BSD-3-Clause

cmake_minimum_required(VERSION 3.22.0)

cmake_path(APPEND conf_file_path ${CMAKE_CURRENT_LIST_DIR} ${board}_${core_id} prj.conf)
set(CONF_FILE ${conf_file_path} ${CONF_FILE})
include(${SdkRootDirPath}/cmake/extension/mcux.cmake)

project(mongoose_dashboard LANGUAGES C CXX ASM
    PROJECT_BOARD_PORT_PATH "${CMAKE_CURRENT_LIST_DIR}")

include("${board}_${core_id}/board_files.cmake")
include(${SdkRootDirPath}/CMakeLists.txt)

# Use the Config Tools DCD rather than the SDK board's default DCD.
mcux_project_remove_source(
    BASE_PATH ${SdkRootDirPath}/${board_root}/${board}
    SOURCES dcd.c dcd.h
)

# Keep DMA buffers outside TCM/cache, and copy OTA routines into ITCM.
mcux_remove_armgcc_linker_script(
    TARGETS flexspi_nor_debug flexspi_nor_release
    BASE_PATH ${SdkRootDirPath}
    LINKER ${device_root}/${soc_portfolio}/${soc_series}/${device}/gcc/${CONFIG_MCUX_TOOLCHAIN_LINKER_DEVICE_PREFIX}_flexspi_nor.ld
)
mcux_add_armgcc_linker_script(
    TARGETS flexspi_nor_debug flexspi_nor_release
    BASE_PATH ${CMAKE_CURRENT_LIST_DIR}
    LINKER linker/MIMXRT1176_cm7_flexspi_nor.ld
)

mcux_add_source(
    SOURCES main.c
            mongoose/mongoose.c
            mongoose/dashboard.c
            mongoose/file_data.c
)
mcux_add_include(INCLUDES . mongoose)

target_link_options(${MCUX_SDK_PROJECT_NAME} PRIVATE
    -Wl,--defsym=__stack_size__=0x2000
    -Wl,--defsym=__heap_size__=0x1A000
)
target_compile_definitions(${MCUX_SDK_PROJECT_NAME} PRIVATE
    XIP_BOOT_HEADER_ENABLE=1
    XIP_BOOT_HEADER_DCD_ENABLE=1
    __STARTUP_INITIALIZE_RAMFUNCTION
    __STARTUP_INITIALIZE_NONCACHEDATA
)

mcux_convert_binary(BINARY ${APPLICATION_BINARY_DIR}/${MCUX_SDK_PROJECT_NAME}.bin)
mcux_add_config_mex_path(PATH .)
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

mcux_convert_binary(BINARY ${APPLICATION_BINARY_DIR}/${MCUX_SDK_PROJECT_NAME}.bin)

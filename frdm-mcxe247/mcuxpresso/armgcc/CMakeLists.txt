# CROSS COMPILER SETTING
set(CMAKE_SYSTEM_NAME Generic)
cmake_minimum_required(VERSION 3.13.0)

# THE VERSION NUMBER
SET (MCUXPRESSO_CMAKE_FORMAT_MAJOR_VERSION 2)
SET (MCUXPRESSO_CMAKE_FORMAT_MINOR_VERSION 0)

include(ide_overrides.cmake OPTIONAL)

if(CMAKE_SCRIPT_MODE_FILE)
  message("${MCUXPRESSO_CMAKE_FORMAT_MAJOR_VERSION}")
  return()
endif()


set(CMAKE_EXECUTABLE_LIBRARY_PREFIX)
set(CMAKE_EXECUTABLE_LIBRARY_SUFFIX)

# CURRENT DIRECTORY
set(ProjDirPath ${CMAKE_CURRENT_SOURCE_DIR})

set(EXECUTABLE_OUTPUT_PATH ${ProjDirPath}/${CMAKE_BUILD_TYPE})
set(LIBRARY_OUTPUT_PATH ${ProjDirPath}/${CMAKE_BUILD_TYPE})


# MCUXpresso supplies the selected SDK through the presets or environment.
if(NOT DEFINED SdkRootDirPath OR "${SdkRootDirPath}" STREQUAL "")
    if(DEFINED ENV{SdkRootDirPath} AND NOT "$ENV{SdkRootDirPath}" STREQUAL "")
        file(TO_CMAKE_PATH "$ENV{SdkRootDirPath}" selectedSdkRootDir)
        set(SdkRootDirPath "${selectedSdkRootDir}" CACHE PATH "MCUXpresso SDK root" FORCE)
    else()
        message(FATAL_ERROR
            "No MCXE247 SDK selected. Use MCUXpresso Configure > Associate Repository, "
            "or set SdkRootDirPath to the compatible SDK root.")
    endif()
endif()

if(NOT EXISTS "${SdkRootDirPath}/devices/MCXE247/all_lib_device.cmake")
    message(FATAL_ERROR
        "SdkRootDirPath does not identify a compatible MCXE247 SDK: ${SdkRootDirPath}")
endif()

project(frdm_mcxe247)

enable_language(ASM)

set(MCUX_BUILD_TYPES debug release)

set(MCUX_SDK_PROJECT_NAME mongoose_dashboard.elf)

include(${ProjDirPath}/flags.cmake)

include(${ProjDirPath}/config.cmake)

set(MONGOOSE_SOURCES
    "${ProjDirPath}/../mongoose/mongoose.c"
    "${ProjDirPath}/../mongoose/dashboard.c"
    "${ProjDirPath}/../mongoose/file_data.c"
)

add_executable(${MCUX_SDK_PROJECT_NAME} 
${MONGOOSE_SOURCES}
"${ProjDirPath}/../main.c"
"${ProjDirPath}/../board.h"
"${ProjDirPath}/../board.c"
"${ProjDirPath}/../clock_config.h"
"${ProjDirPath}/../clock_config.c"
"${ProjDirPath}/../pin_mux.c"
"${ProjDirPath}/../pin_mux.h"
"${ProjDirPath}/../hardware_init.c"
"${ProjDirPath}/../peripherals.c"
"${ProjDirPath}/../peripherals.h"
"${ProjDirPath}/../app.h"
"${ProjDirPath}/../ZephyrMap_Gen.h"
"${ProjDirPath}/../mcux_config.h"
)

target_include_directories(${MCUX_SDK_PROJECT_NAME} PRIVATE
    ${ProjDirPath}/..
    ${ProjDirPath}/../mongoose
)

target_link_options(${MCUX_SDK_PROJECT_NAME} PRIVATE
    -Wl,--defsym=__stack_size__=0x2000
    -Wl,--defsym=__heap_size__=0x1A000
)

include(${SdkRootDirPath}/devices/MCXE247/all_lib_device.cmake)

IF(NOT DEFINED TARGET_LINK_SYSTEM_LIBRARIES)  
    SET(TARGET_LINK_SYSTEM_LIBRARIES "-lm -lc -lgcc -lnosys")  
ENDIF()  

TARGET_LINK_LIBRARIES(${MCUX_SDK_PROJECT_NAME} PRIVATE -Wl,--start-group)

target_link_libraries(${MCUX_SDK_PROJECT_NAME} PRIVATE ${TARGET_LINK_SYSTEM_LIBRARIES})

TARGET_LINK_LIBRARIES(${MCUX_SDK_PROJECT_NAME} PRIVATE -Wl,--end-group)

ADD_CUSTOM_COMMAND(TARGET ${MCUX_SDK_PROJECT_NAME} POST_BUILD COMMAND ${CMAKE_OBJCOPY}
-Obinary ${EXECUTABLE_OUTPUT_PATH}/${MCUX_SDK_PROJECT_NAME} ${EXECUTABLE_OUTPUT_PATH}/mongoose_dashboard.bin)

set_target_properties(${MCUX_SDK_PROJECT_NAME} PROPERTIES ADDITIONAL_CLEAN_FILES "output.map;${EXECUTABLE_OUTPUT_PATH}/mongoose_dashboard.bin")

# wrap all libraries with -Wl,--start-group -Wl,--end-group to prevent link order issue
group_link_libraries()


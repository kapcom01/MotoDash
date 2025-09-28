# Generated Cmake Pico project file

cmake_minimum_required(VERSION 3.13)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Initialise pico_sdk from installed location
# (note this can come from environment, CMake cache etc)

# == DO NOT EDIT THE FOLLOWING LINES for the Raspberry Pi Pico VS Code Extension to work ==
if(WIN32)
    set(USERHOME $ENV{USERPROFILE})
else()
    set(USERHOME $ENV{HOME})
endif()
set(sdkVersion 2.2.0)
set(toolchainVersion 14_2_Rel1)
set(picotoolVersion 2.2.0)
set(picoVscode ${USERHOME}/.pico-sdk/cmake/pico-vscode.cmake)
if (EXISTS ${picoVscode})
    include(${picoVscode})
endif()
# ====================================================================================
set(PICO_BOARD pico_w CACHE STRING "Board type")

# Pull in Raspberry Pi Pico SDK (must be before project)
include(pico_sdk_import.cmake)

project(MotoDash C CXX ASM)

# Initialise the Raspberry Pi Pico SDK
pico_sdk_init()


#Waveshare 1.14" LCD library
add_subdirectory(./lib/waveshare/Config)
add_subdirectory(./lib/waveshare/LCD)
add_subdirectory(./lib/waveshare/Fonts)
add_subdirectory(./lib/waveshare/GUI)

include_directories(./lib/waveshare/Config)
include_directories(./lib/waveshare/Fonts)
include_directories(./lib/waveshare/GUI)
include_directories(./lib/waveshare/LCD)


# Add executable. Default name is the project name, version 0.1

add_executable(MotoDash MotoDash.c lcd_test.c)

pico_set_program_name(MotoDash "MotoDash")
pico_set_program_version(MotoDash "0.1")

# Modify the below lines to enable/disable output over UART/USB
pico_enable_stdio_uart(MotoDash 0)
pico_enable_stdio_usb(MotoDash 1)

# Add the standard library to the build
target_link_libraries(MotoDash
        pico_stdlib
        LCD
        GUI
        Fonts
        Config
        hardware_spi
        hardware_i2c
)

# Add the standard include files to the build
target_include_directories(MotoDash PRIVATE
        ${CMAKE_CURRENT_LIST_DIR}
)

# Add any user requested libraries
target_link_libraries(MotoDash 
        pico_cyw43_arch_none
        )

pico_add_extra_outputs(MotoDash)


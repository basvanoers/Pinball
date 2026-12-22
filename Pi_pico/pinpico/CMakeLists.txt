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
set(sdkVersion 2.3.0)
set(toolchainVersion 15_2_Rel1)
set(picotoolVersion 2.3.0)
set(picoVscode ${USERHOME}/.pico-sdk/cmake/pico-vscode.cmake)
if (EXISTS ${picoVscode})
    include(${picoVscode})
endif()
# ====================================================================================
set(PICO_BOARD pico2 CACHE STRING "Board type")

# Pull in Raspberry Pi Pico SDK (must be before project)
include(pico_sdk_import.cmake)

project(pinpico C CXX ASM)

# Initialise the Raspberry Pi Pico SDK
pico_sdk_init()
include(${CMAKE_CURRENT_LIST_DIR}/FreeRTOS-Kernel/portable/ThirdParty/GCC/RP2350_ARM_NTZ/FreeRTOS_Kernel_import.cmake)
# Add executable. Default name is the project name, version 0.1

add_executable(pinpico pinpico.cpp 
usb_descriptors.c)
add_subdirectory(lib/Coil)
add_subdirectory(lib/Switch)
add_subdirectory(lib/LISY)
add_subdirectory(lib/Pinball)
pico_set_program_name(pinpico "pinpico")
pico_set_program_version(pinpico "0.1")

# Modify the below lines to enable/disable output over UART/USB
pico_enable_stdio_uart(pinpico 0)
pico_enable_stdio_usb(pinpico 0)

# Add the standard library to the build
target_link_libraries(pinpico
        pico_stdlib
        Coil
        Switch
        hardware_i2c
        LISY
        Pinball
         pico_stdlib
    pico_unique_id
    tinyusb_device
    tinyusb_board
    pico_multicore
    FreeRTOS-Kernel
    
    FreeRTOS-Kernel-Heap4
)

# Add the standard include files to the build
target_include_directories(pinpico PRIVATE
        ${CMAKE_CURRENT_LIST_DIR}
)

pico_add_extra_outputs(pinpico)


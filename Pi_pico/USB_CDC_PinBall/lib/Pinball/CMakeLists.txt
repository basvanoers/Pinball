add_library(Pinball Pinball.c)

target_link_libraries(Pinball
    pico_stdlib
    hardware_pio
    hardware_adc
    hardware_dma
)
target_include_directories(Pinball PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
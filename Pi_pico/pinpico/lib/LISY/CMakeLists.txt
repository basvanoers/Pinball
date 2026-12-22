add_library(LISY LISY.c)

target_link_libraries(LISY
    pico_stdlib
    hardware_pio
    hardware_adc
    hardware_dma
)
target_include_directories(LISY PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
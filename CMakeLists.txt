cmake_minimum_required(VERSION 3.13)

# Pico SDK Library for SD Card Operations
project(pico_sd_lib VERSION 1.0.0)

# Add library
add_library(pico_sd_lib STATIC
    src/sd_card.c
    src/sd_analyzer.c
    src/partition_display.c
    src/table_formatter.c
)

# Include directories
target_include_directories(pico_sd_lib PUBLIC
    include
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# Link against Pico SDK libraries when available
if(TARGET pico_stdlib)
    target_link_libraries(pico_sd_lib
        pico_stdlib
        hardware_spi
        hardware_gpio
    )
endif()

# Export compile features
target_compile_features(pico_sd_lib PUBLIC c_std_11)

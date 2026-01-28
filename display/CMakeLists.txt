cmake_minimum_required(VERSION 3.12)

set(PICO_BOARD pico2_w)
set(PICO_PLATFORM rp2350)

# Use Pico SDK
include(pico_sdk_import.cmake)

project(e-ink-display C CXX ASM)
set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)

pico_sdk_init()

# Add waveshare_epd library as STATIC
add_library(waveshare_epd STATIC
    epd/DEV_Config.c
    epd/EPD_7in5_V2.c
    epd/GUI_Paint.c
    epd/Fonts/font8.c
    epd/Fonts/font12.c
    epd/Fonts/font12CN.c
    epd/Fonts/font16.c
    epd/Fonts/font20.c
    epd/Fonts/font24.c
    epd/Fonts/font24CN.c
)

# Include the epd folder
target_include_directories(waveshare_epd PUBLIC epd)

# Link pico_stdlib to waveshare_epd
target_link_libraries(waveshare_epd PUBLIC
    pico_stdlib
    hardware_spi
    hardware_gpio
    hardware_pwm

)

# Add executable
add_executable(display
        main.c
        HardwareControl.c
        TCP_Server.c
        Image_Constants.h
)

# Include lwipopts.h
target_include_directories(display PRIVATE ${CMAKE_CURRENT_LIST_DIR})

# Link executable with pico_stdlib and waveshare_epd
target_link_libraries(display PUBLIC pico_stdlib waveshare_epd pico_cyw43_arch_lwip_poll)

# Set static IP
pico_configure_ip4_address(display PRIVATE
        CYW43_DEFAULT_IP_AP_ADDRESS 192.168.4.1
)

# Activate printf via USB
pico_enable_stdio_usb(display 1)
pico_enable_stdio_uart(display 0)
# Extra output files
pico_add_extra_outputs(display)

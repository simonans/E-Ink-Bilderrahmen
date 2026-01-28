#include "HardwareControl.h"

#include <stdio.h>

#include "pico/stdlib.h"

void init_own_gpios() {
    stdio_init_all();

    gpio_init(SERVER_LED);
    gpio_set_dir(SERVER_LED, GPIO_OUT);
    gpio_init(ERROR_LED);
    gpio_set_dir(ERROR_LED, GPIO_OUT);
    gpio_init(BUTTON);
    gpio_set_dir(BUTTON, GPIO_IN);
    //gpio_pull_down(BUTTON);
}

void error_message(char* message) {
    printf("%s\n", message);
    gpio_put(ERROR_LED, true);
}

void reset_error_led() {
    gpio_put(ERROR_LED, false);
}
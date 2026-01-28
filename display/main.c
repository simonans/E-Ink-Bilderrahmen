#include "pico/stdlib.h"
#include "pico/time.h"
#include "pico/cyw43_arch.h"
#include "lwip/tcp.h"

#include "EPD_7in5_V2.h"
#include "GUI_Paint.h"

#include "HardwareControl.h"
#include "TCP_Server.h"
#include "hardware/sync.h"

static volatile bool new_image_requested = false;
static volatile bool start_server = false;
static alarm_id_t alarm_id;
static uint32_t refresh_cycle_ms = 3600000; //24h

void server_session(Image* image);
void new_image(Image* image);

void button_pressed(uint gpio, uint32_t events) {
    if (start_server)
        start_server = false;
    else
        start_server = true;
}

int64_t timer_callback() {
    new_image_requested = true;
    return 0;
}

int main() {
    init_own_gpios();
    DEV_Module_Init();
    EPD_7IN5_V2_Init();
    EPD_7IN5_V2_Clear();

    Image* image = calloc(1, sizeof(Image));
    if (!image) {
        error_message("Could not init image");
        return 1;
    }
    image->new_image = false;


    gpio_set_irq_enabled_with_callback(
            BUTTON,
            GPIO_IRQ_EDGE_RISE,
            true,
            &button_pressed
        );

    alarm_id = add_alarm_in_ms(refresh_cycle_ms, timer_callback, NULL, false);

    while (1) {
        while (!new_image_requested && !start_server) {
            __wfi();
        }

        if (start_server)
            server_session(image);
        if (new_image_requested)
            new_image(image);
    }
}

void server_session(Image* image) {
    TCP_SERVER_T *state = calloc(1, sizeof(TCP_SERVER_T));
    if (!state) {
        error_message("Could not allocate TCP server");
        return; //Error
    }
    state->image = image;

    if (cyw43_arch_init()) {
        error_message("Could not init cyw43_arch_init");
        free(state);
        return; //Error
    }

    const char* name = "Display";
    cyw43_arch_enable_ap_mode(name, NULL, CYW43_AUTH_OPEN);

    if (!tcp_server_open(state, name)) {
        error_message("Could not open TCP server");
        free(state);
        return; //Error
    }

    gpio_put(SERVER_LED, true);

    while (!image->new_image && start_server) { //Normalerweise hier AND, aber button funktioniert noch nicht richtig
        cyw43_arch_poll();
        // you can poll as often as you like, however if you have nothing else to do you can
        // choose to sleep until either a specified time, or cyw43_arch_poll() has work to do:
        cyw43_arch_wait_for_work_until(make_timeout_time_ms(100));
    }
    new_image_requested = image->new_image;
    tcp_server_close(state);
    cyw43_arch_deinit();
    free(state);
    gpio_put(SERVER_LED, false);
    start_server = false;
}


void new_image(Image* image) {
    new_image_requested = false;
    image->new_image = false;
    cancel_alarm(alarm_id);
    if (image->variant == Black_White) {
        EPD_7IN5_V2_Init();
        sleep_ms(1000);
        EPD_7IN5_V2_Display(image->data);
    }
    else {
        EPD_7IN5_V2_Init_4Gray();
        sleep_ms(1000);
        EPD_7IN5_V2_Display_4Gray(image->data);
    }
    //Set new timer alarm
    alarm_id = add_alarm_in_ms(refresh_cycle_ms, timer_callback, NULL, false);
}
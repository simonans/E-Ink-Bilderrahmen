#ifndef HARDWARE_CONTROL_H
#define HARDWARE_CONTROL_H

#define SERVER_LED 2
#define ERROR_LED 3
#define BUTTON 4

void init_own_gpios();

void error_message(char* message);
void reset_error_led();

#endif
#ifndef TCP_SERVER
#define TCP_SERVER

#include "Image_Constants.h"
#include "DEV_Config.h"

#include "stdbool.h"

typedef struct TCP_SERVER_T_ {
    struct tcp_pcb *server_pcb;
    Image* image;
} TCP_SERVER_T;


typedef struct TCP_CONNECT_STATE_T_ {
    struct tcp_pcb *pcb;
    uint64_t send_bytes;
    uint64_t expected_bytes;
    E_Image_Variant image_variant;
    bool first_byte_received;
    Image* image;
} TCP_CONNECT_STATE_T;

bool tcp_server_open(void *arg, const char *ap_name);
void tcp_server_close(TCP_SERVER_T* state);

#endif //TCP_SERVER
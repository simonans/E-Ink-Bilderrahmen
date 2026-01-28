#include "TCP_Server.h"
#include "HardwareControl.h"

#include "pico/cyw43_arch.h"
#include "pico/stdlib.h"
#include "lwip/pbuf.h"
#include "lwip/tcp.h"

#include "Image_Constants.h"

#define TCP_PORT 5000

static err_t tcp_server_accept(void *arg, struct tcp_pcb *client_pcb, err_t err);
static err_t tcp_server_recv(void *arg, struct tcp_pcb *pcb, struct pbuf *p, err_t err);
static err_t tcp_close_client_connection(TCP_CONNECT_STATE_T *con_state, struct tcp_pcb *client_pcb, err_t close_err);

bool tcp_server_open(void *arg, const char *ap_name)
{
    TCP_SERVER_T *state = (TCP_SERVER_T*)arg;

    struct tcp_pcb *pcb = tcp_new_ip_type(IPADDR_TYPE_ANY);
    if (!pcb) {
        error_message("Could not initialize tcp_pcb");
        return false;
    }

    err_t err = tcp_bind(pcb, IP_ANY_TYPE, TCP_PORT);
    if (err) {
        error_message("Could not bind to port");
        return false;
    }

    state->server_pcb = tcp_listen_with_backlog(pcb, 1);
    if (!state->server_pcb) {
        error_message("Could not open listen_with_backlog");
        if (pcb) {
            tcp_close(pcb);
        }
        return false;
    }

    tcp_arg(state->server_pcb, state);
    tcp_accept(state->server_pcb, tcp_server_accept);

    printf("Try connecting to '%s'\n", ap_name);
    return true;
}

void tcp_server_close(TCP_SERVER_T* state) {
    if (state->server_pcb) {
        tcp_arg(state->server_pcb, NULL);
        tcp_close(state->server_pcb);
        state->server_pcb = NULL;
    }
}

static err_t tcp_server_accept(void *arg, struct tcp_pcb *client_pcb, err_t err)
{
    TCP_SERVER_T *state = (TCP_SERVER_T*)arg;
    if (err != ERR_OK || client_pcb == NULL) {
        error_message("Error accepting connection");
        return ERR_VAL;
    }
    printf("New client connection %d : %d\n", client_pcb->remote_ip.addr, client_pcb->remote_port);

    // Create the state for the connection
    TCP_CONNECT_STATE_T *con_state = calloc(1, sizeof(TCP_CONNECT_STATE_T));
    if (!con_state) {
        error_message("Error creating new connection state");
        return ERR_MEM;
    }
    con_state->send_bytes = 0;
    con_state->first_byte_received = false;
    con_state->pcb = client_pcb; // for checking
    con_state->image = state->image;

    // setup connection to client
    tcp_arg(client_pcb, con_state);
    tcp_recv(client_pcb, tcp_server_recv);

    return ERR_OK;
}

static err_t tcp_server_recv(void *arg, struct tcp_pcb *pcb, struct pbuf *p, err_t err) {
    TCP_CONNECT_STATE_T *con_state = (TCP_CONNECT_STATE_T*)arg;
    if (!p) {
        printf("connection closed\n");
        return tcp_close_client_connection(con_state, pcb, ERR_OK);
    }

    int offset = 0;
    if (!con_state->first_byte_received) {
        uint8_t grey_scale;
        pbuf_copy_partial(p, &grey_scale, 1, offset++);
        if (grey_scale)
            con_state->expected_bytes = GREY_SCALE_PIXEL;
        else
            con_state->expected_bytes = BLACK_WHITE_PIXEL;
        con_state->first_byte_received = true;
    }

    if (con_state->send_bytes + p->len > con_state->expected_bytes) {
        con_state->image->new_image = false;
        error_message("Too much bytes sent\n");
        return tcp_close_client_connection(con_state, pcb, ERR_OK);
    }

    con_state->send_bytes += pbuf_copy_partial(
        p,
        con_state->image->data + con_state->send_bytes,
        p->len,
        offset);

    tcp_recved(pcb, p->len);
    pbuf_free(p);

    if (con_state->send_bytes == con_state->expected_bytes) {
        con_state->image->new_image = true;
        if (con_state->expected_bytes == GREY_SCALE_PIXEL)
            con_state->image->variant = Grey_Scale;
        else
            con_state->image->variant = Black_White;
        tcp_arg(pcb, NULL);
        tcp_recv(pcb, NULL);
    }
    return ERR_OK;
}


static err_t tcp_close_client_connection(TCP_CONNECT_STATE_T *con_state, struct tcp_pcb *client_pcb, err_t close_err) {
    if (client_pcb) {
        tcp_arg(client_pcb, NULL);
        tcp_recv(client_pcb, NULL);
        err_t err = tcp_close(client_pcb);
        if (err != ERR_OK) {
            error_message("close failed, calling abort");
            tcp_abort(client_pcb);
            close_err = ERR_ABRT;
        }
        if (con_state) {
            free(con_state);
        }
    }
    return close_err;
}





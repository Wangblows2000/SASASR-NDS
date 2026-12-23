#include <nitro/types.h>
#include <w41/sock.h>

#pragma thumb on

W41Pcb *find_socket(u8 *ip, u8 *tcp);
void dt_syn_LISTEN(u8 *ip, u8 *tcp, W41Pcb *c);
void tcp_send_rst(u8 *ip, u8 *tcp, s32 len);

BOOL find_specific_socket(u8 *ip, u8 *tcp, s32 len) {
    W41Pcb *c = find_socket(ip, tcp);
    if (c != 0) {
        if (c->type == 1) {
            dt_syn_LISTEN(ip, tcp, c);
        } else if (c->type == 3) {
            c->ack--;
            dt_syn_LISTEN(ip, tcp, c);
        } else {
            tcp_send_rst(ip, tcp, len);
        }
        return TRUE;
    }
    return FALSE;
}

#pragma thumb reset

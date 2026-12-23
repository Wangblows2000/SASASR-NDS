#include <nitro/types.h>
#include <w41/sock.h>

#pragma thumb on

u32 OS_GetTick(void);
void send_delayed_acks(void);
void tcp_send_handshake(W41Pcb *c, s32 flags);

void tck_send_ack(W41Pcb *c, s32 mode) {
    if (mode != 2) {
        if (c->f28 == c->rcvnxt && c->wnd == (u16)(c->cap - c->got)) return;
        if (mode != 1) {
            c->retry++;
            if (c->retry < 2 && OS_GetTick() - c->time < 0x1991b) {
                send_delayed_acks();
                return;
            }
        }
    }
    tcp_send_handshake(c, 0x10);
}

#pragma thumb reset

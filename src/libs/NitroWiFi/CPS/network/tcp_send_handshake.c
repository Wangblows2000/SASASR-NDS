#include <nitro/types.h>
#include <w41/sock.h>

#pragma thumb on

typedef struct { u8 pad[4]; void *f4; } UnkStruct_02129724;
extern UnkStruct_02129724 OSi_ThreadInfo;
extern u8 tcpip_thread[];
s32 no_need_inq(u32 ip);
u8 *get_targetip(u32 ip);
void send_arprequest(u8 *e);
void send_tcp(s32 a, s32 b, W41Pcb *c, s32 flags);

void tcp_send_handshake(W41Pcb *c, s32 flags) {
    if (no_need_inq(c->ip) != 0 || OSi_ThreadInfo.f4 != tcpip_thread) {
        send_tcp(0, 0, c, flags);
    } else {
        send_arprequest(get_targetip(c->ip));
    }
}

#pragma thumb reset

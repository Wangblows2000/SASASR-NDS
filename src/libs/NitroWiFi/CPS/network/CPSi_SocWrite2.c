#include <nitro/types.h>
#include <w41/ip.h>
#include <w41/sock.h>

#pragma thumb on

typedef struct { u8 pad[4]; W41Sock *cur; } UnkStruct_02129724;
extern UnkStruct_02129724 OSi_ThreadInfo;
void send_udp(u8 *d, u32 l, W41Pcb *c);
void send_ping(u8 *d, u32 l, W41Pcb *c);
s32 CPSi_SslWrite2(u8 *d1, u32 l1, u8 *d2, u32 l2, W41Pcb *c);
s32 CPSi_TcpWrite2Raw(u8 *d1, u32 l1, u8 *d2, u32 l2, W41Pcb *c);

s32 CPSi_SocWrite2(u8 *d1, u32 l1, u8 *d2, u32 l2) {
    W41Pcb *c = OSi_ThreadInfo.cur->pcb;
    s32 r;
    if (c != 0) {
        if (c->type == 0xa) {
            if (l1 != 0) send_udp(d1, l1, c);
            if (l2 != 0) send_udp(d2, l2, c);
            r = l1 + l2;
        } else if (c->type == 0xb) {
            if (l1 != 0) send_ping(d1, l1, c);
            if (l2 != 0) send_ping(d2, l2, c);
            r = l1 + l2;
        } else if (c->pad9 != 0) {
            r = CPSi_SslWrite2(d1, l1, d2, l2, c);
        } else {
            r = CPSi_TcpWrite2Raw(d1, l1, d2, l2, c);
        }
        if (wfailed.closed == 0) return r;
    }
    return 0;
}

#pragma thumb reset

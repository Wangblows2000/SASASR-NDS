#include <nitro/types.h>
#include <w41/ip.h>
#include <w41/sock.h>

#pragma thumb on

typedef struct { u8 pad[8]; W41Sock *list; } UnkStruct_02129724;
extern UnkStruct_02129724 data_02129724;

W41Pcb *func_020ba39c(u8 *ip, u8 *udp) {
    W41Pcb *c;
    W41Sock *s;
    for (s = data_02129724.list; s != 0; s = s->next) {
        c = s->pcb;
        if (c != 0 && c->owner != 0 && c->type == 1 && c->lport == W41_SWAP16(*(u16 *)(udp + 2)) &&
            (c->rport == 0 || c->rport == W41_SWAP16(*(u16 *)udp))) {
            if (c->ip == 0 || c->ip == W41_IPADDR(ip, 0xc)) return c;
        }
    }
    return 0;
}

#pragma thumb reset

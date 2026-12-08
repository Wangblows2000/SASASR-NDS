#include <nitro/types.h>
#include <w41/ip.h>
#include <w41/sock.h>

#pragma thumb on

extern W41Pcb data_02121ff0;
void func_020d5174(void *dst, s32 v, u32 n);
void func_020ba580(W41Pcb *c, s32 flags);

void func_020ba628(u8 *ip, u8 *tcp, s32 len) {
    W41Pcb *c = &data_02121ff0;
    u8 fl;
    func_020d5174(c, 0, 0xa0);
    c->lport = W41_SWAP16(*(u16 *)(tcp + 2));
    c->rport = W41_SWAP16(*(u16 *)tcp);
    c->ip = W41_IPADDR(ip, 0xc);
    fl = tcp[13];
    if (fl & 0x10) {
        c->ack = W41_IPADDR(tcp, 8);
        func_020ba580(c, 4);
    } else {
        c->ack = 0;
        c->rcvnxt = len + W41_IPADDR(tcp, 4);
        if (fl & 3) c->rcvnxt++;
        func_020ba580(c, 0x14);
    }
}

#pragma thumb reset

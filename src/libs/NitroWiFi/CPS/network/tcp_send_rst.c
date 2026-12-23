#include <nitro/types.h>
#include <w41/ip.h>
#include <w41/sock.h>

#pragma thumb on

extern W41Pcb tmpsoc;
void MI_CpuFill8(void *dst, s32 v, u32 n);
void tcp_send_handshake(W41Pcb *c, s32 flags);

void tcp_send_rst(u8 *ip, u8 *tcp, s32 len) {
    W41Pcb *c = &tmpsoc;
    u8 fl;
    MI_CpuFill8(c, 0, 0xa0);
    c->lport = W41_SWAP16(*(u16 *)(tcp + 2));
    c->rport = W41_SWAP16(*(u16 *)tcp);
    c->ip = W41_IPADDR(ip, 0xc);
    fl = tcp[13];
    if (fl & 0x10) {
        c->ack = W41_IPADDR(tcp, 8);
        tcp_send_handshake(c, 4);
    } else {
        c->ack = 0;
        c->rcvnxt = len + W41_IPADDR(tcp, 4);
        if (fl & 3) c->rcvnxt++;
        tcp_send_handshake(c, 0x14);
    }
}

#pragma thumb reset

#include <nitro/types.h>
#include <w41/ip.h>
#include <w41/sock.h>

#pragma thumb on

u64 OS_GetTick(void);
void parse_mss(u8 *tcp, W41Pcb *c);
void tcp_send_handshake(W41Pcb *c, s32 flags);

void dt_syn_LISTEN(u8 *ip, u8 *tcp, W41Pcb *c) {
    c->type = 3;
    c->iss = (u32)(OS_GetTick() >> 16);
    c->lip = W41_IPADDR(ip, 0x10);
    c->rport = W41_SWAP16(*(u16 *)tcp);
    c->ip = W41_IPADDR(ip, 0xc);
    c->rcvnxt = W41_IPADDR(tcp, 4) + 1;
    parse_mss(tcp, c);
    tcp_send_handshake(c, 0x12);
}

#pragma thumb reset

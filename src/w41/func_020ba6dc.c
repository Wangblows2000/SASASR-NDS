#include <nitro/types.h>
#include <w41/ip.h>
#include <w41/sock.h>

#pragma thumb on

u64 func_020d7dd8(void);
void func_020ba4dc(u8 *tcp, W41Pcb *c);
void func_020ba580(W41Pcb *c, s32 flags);

void func_020ba6dc(u8 *ip, u8 *tcp, W41Pcb *c) {
    c->type = 3;
    c->iss = (u32)(func_020d7dd8() >> 16);
    c->lip = W41_IPADDR(ip, 0x10);
    c->rport = W41_SWAP16(*(u16 *)tcp);
    c->ip = W41_IPADDR(ip, 0xc);
    c->rcvnxt = W41_IPADDR(tcp, 4) + 1;
    func_020ba4dc(tcp, c);
    func_020ba580(c, 0x12);
}

#pragma thumb reset

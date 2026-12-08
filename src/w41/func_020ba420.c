#include <nitro/types.h>
#include <w41/ip.h>
#include <w41/sock.h>

#pragma thumb on

BOOL func_020ba420(u8 *ip, u8 *tcp, W41Pcb *c) {
    BOOL r, d, b, a;
    r = FALSE;
    d = FALSE;
    b = FALSE;
    a = FALSE;
    if (c->type != 0xa && c->type != 0xb) a = TRUE;
    if (a && c->lport == W41_SWAP16(*(u16 *)(tcp + 2))) b = TRUE;
    if (b && c->rport == W41_SWAP16(*(u16 *)tcp)) d = TRUE;
    if (d && c->ip == W41_IPADDR(ip, 0xc)) r = TRUE;
    return r;
}

#pragma thumb reset

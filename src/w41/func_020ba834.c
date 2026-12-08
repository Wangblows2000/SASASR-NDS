#include <nitro/types.h>
#include <w41/ip.h>
#include <w41/sock.h>

#pragma thumb on

W41Pcb *func_020ba49c(u8 *ip, u8 *tcp);
void func_020ba628(u8 *ip, u8 *tcp, s32 len);
void func_020d6df0(void);
void func_020ba4dc(u8 *tcp, W41Pcb *c);
void func_020ba5bc(W41Pcb *c, s32 mode);
void func_020d6da8(u32 t);

void func_020ba834(u8 *ip, u8 *tcp, s32 len) {
    W41Pcb *c = func_020ba49c(ip, tcp);
    if (c == 0 || c->type != 2) {
        func_020ba628(ip, tcp, len);
        return;
    }
    func_020d6df0();
    c->rcvnxt = W41_IPADDR(tcp, 4) + 1;
    c->sndnxt = W41_IPADDR(tcp, 8);
    c->f38 = W41_SWAP16(*(u16 *)(tcp + 0xe));
    func_020ba4dc(tcp, c);
    func_020ba5bc(c, 2);
    c->type = 4;
    if (c->state == 1) {
        c->state = 0;
        func_020d6da8(c->owner);
    }
}

#pragma thumb reset

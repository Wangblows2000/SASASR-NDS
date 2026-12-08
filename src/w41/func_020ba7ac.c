#include <nitro/types.h>
#include <w41/ip.h>
#include <w41/sock.h>

#pragma thumb on

s32 func_020ba2dc(u32 src, u32 dst);
BOOL func_020ba76c(u8 *ip, u8 *tcp, s32 len);
W41Pcb *func_020ba39c(u8 *ip, u8 *tcp);
void func_020ba6dc(u8 *ip, u8 *tcp, W41Pcb *c);
void func_020d6df0(void);

void func_020ba7ac(u8 *ip, u8 *tcp, s32 len) {
    W41Pcb *c;
    if (func_020ba2dc(W41_IPADDR(ip, 0xc), W41_IPADDR(ip, 0x10)) == 0) return;
    if (func_020ba76c(ip, tcp, len)) return;
    c = func_020ba39c(ip, tcp);
    if (c != 0) {
        func_020ba6dc(ip, tcp, c);
        return;
    }
    func_020d6df0();
    c = func_020ba39c(ip, tcp);
    if (c != 0) func_020ba6dc(ip, tcp, c);
}

#pragma thumb reset

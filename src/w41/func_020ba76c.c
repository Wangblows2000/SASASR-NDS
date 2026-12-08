#include <nitro/types.h>
#include <w41/sock.h>

#pragma thumb on

W41Pcb *func_020ba49c(u8 *ip, u8 *tcp);
void func_020ba6dc(u8 *ip, u8 *tcp, W41Pcb *c);
void func_020ba628(u8 *ip, u8 *tcp, s32 len);

BOOL func_020ba76c(u8 *ip, u8 *tcp, s32 len) {
    W41Pcb *c = func_020ba49c(ip, tcp);
    if (c != 0) {
        if (c->type == 1) {
            func_020ba6dc(ip, tcp, c);
        } else if (c->type == 3) {
            c->ack--;
            func_020ba6dc(ip, tcp, c);
        } else {
            func_020ba628(ip, tcp, len);
        }
        return TRUE;
    }
    return FALSE;
}

#pragma thumb reset

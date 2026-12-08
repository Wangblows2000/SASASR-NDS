#include <nitro/types.h>
#include <w41/sock.h>

#pragma thumb on

W41Pcb *func_020ba49c(u8 *ip, u8 *tcp);
s32 func_020d83fc(void);
void func_020d8410(s32 e);
void func_020ba5bc(W41Pcb *c, s32 mode);
void func_020ba61c(W41Pcb *c);
void func_020ba628(u8 *ip, u8 *tcp, s32 len);
void func_020d6da8(u32 t);

void func_020bad58(u8 *ip, u8 *tcp, s32 len) {
    W41Pcb *c = func_020ba49c(ip, tcp);
    s32 en;
    if (c == 0) return;
    en = func_020d83fc();
    switch (c->type) {
    case 7:
        c->rcvnxt++;
        c->type = 9;
        func_020d8410(en);
        func_020ba5bc(c, 2);
        return;
    case 8:
        c->rcvnxt++;
        func_020d8410(en);
        func_020ba5bc(c, 2);
        c->type = 0;
        if (c->state == 2) {
            c->state = 0;
            func_020d6da8(c->owner);
        }
        return;
    case 4:
        c->rcvnxt++;
        c->type = 6;
        func_020d8410(en);
        func_020ba61c(c);
        return;
    default:
        func_020d8410(en);
        func_020ba628(ip, tcp, len);
        return;
    }
}

#pragma thumb reset

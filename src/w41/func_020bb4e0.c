#include <nitro/types.h>
#include <w41/ip.h>
#include <w41/sock.h>

#pragma thumb on

u32 func_020bb3c4(void);
u64 func_020d7dd8(void);
void func_020ba580(W41Pcb *c, s32 flags);
s32 func_020d83fc(void);
void func_020d8410(s32 e);
void func_020d6d2c(void *q);

BOOL func_020bb4e0(W41Pcb *c) {
    u32 iss = func_020bb3c4();
    u32 i;
    s32 en;
    for (i = 0; i < 3; i++) {
        c->ack = iss;
        c->type = 2;
        c->iss = (u32)(func_020d7dd8() >> 16);
        func_020ba580(c, 2);
        en = func_020d83fc();
        if (c->type == 2 && data_02121dd8.ip != 0) {
            c->state = 1;
            func_020d6d2c(0);
        }
        func_020d8410(en);
        if (c->type == 4) return FALSE;
        if (data_02121dd8.ip == 0) break;
    }
    return TRUE;
}

#pragma thumb reset

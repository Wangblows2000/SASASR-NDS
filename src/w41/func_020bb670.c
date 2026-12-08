#include <nitro/types.h>
#include <w41/sock.h>

#pragma thumb on

s32 func_020d83fc(void);
void func_020d8410(s32 e);
void func_020d6d2c(void *q);
void func_020d6df0(void);
void func_020ba5bc(W41Pcb *c, s32 mode);

u8 *func_020bb670(u32 *out, W41Pcb *c) {
    s32 en;
    if (c->type == 4) func_020ba5bc(c, 1);
    if (c->got == 0 && c->type == 4) {
        en = func_020d83fc();
        while (c->got == 0 && c->type == 4) {
            c->state = 2;
            func_020d6d2c(0);
        }
        func_020d8410(en);
    } else {
        func_020d6df0();
    }
    if ((*out = c->got) != 0) return c->buf;
    return 0;
}

#pragma thumb reset

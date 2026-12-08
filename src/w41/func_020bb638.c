#include <nitro/types.h>
#include <w41/sock.h>

#pragma thumb on

s32 func_020d83fc(void);
void func_020d8410(s32 e);
void func_020d6d2c(void *q);

u8 *func_020bb638(u32 *out, W41Pcb *c) {
    s32 en = func_020d83fc();
    u32 n;
    while ((n = c->got) == 0) {
        c->state = 3;
        func_020d6d2c(0);
    }
    func_020d8410(en);
    *out = n;
    return c->buf;
}

#pragma thumb reset

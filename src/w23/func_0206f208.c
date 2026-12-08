#include <nitro/types.h>
#include <w23/ctx_0211bf5c.h>

#pragma thumb on

u8 func_0206f318(u8 v);

void func_0206f208(u8 st) {
    u8 *p = (u8 *)func_0206f1cc(1);
    u8 *o = (u8 *)func_0206f1cc(0x10);
    p[9] = st;
    if (st < 0x10 && st > p[0x16]) {
        p[0x16] = st;
        if (st > 7) {
            p[0x15] = func_0206f318(o[0xd0d]);
            p[0x14] = (o + o[0xd13] * 4)[0x444];
        }
    }
}

#pragma thumb reset

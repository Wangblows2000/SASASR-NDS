/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0205603c();
s32 func_020e378c();
s32 func_0205708c();

s32 func_02058f5c(u8 *p0, s32 p1) {
    if ((s32)p1 == 0) {
        *(u8 *)((u8 *)p0 + 0x4) = 0;
        *(u32 *)((u8 *)p0 + 0x24) = 0;
    } else {
        s32 t0 = func_0205603c(p1);
        *(u32 *)((u8 *)p0 + 0x24) = t0;
        func_020e378c(p1);
        func_0205708c(((u8 *)p0 + 0x4), p1, 0x1f);
    }
    return 0;
}

#pragma thumb reset

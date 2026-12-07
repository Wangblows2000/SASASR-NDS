/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020e7f5c();
s32 func_020c8360();

s32 func_0205a858(u8 *p0) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x34);
    if (t0 == 0) {
        return 1;
    }
    if (*(u32 *)((u8 *)t0 + 0x48) == 0) {
        return 1;
    }
    if (*(u16 *)(t0 + 0x54) == 0) {
        return 1;
    }
    if (*(u32 *)((u8 *)p0 + 0x7c) == 4) {
        s32 t1 = *(u16 *)((u8 *)p0 + 0x6e);
        s32 v2;
        if ((u32)t1 > (u32)0xbb8) {
            v2 = 0;
        } else {
            s32 t3 = func_020e7f5c(t1, 0x18);
            v2 = (0x7f - t3);
        }
        func_020c8360(((u8 *)p0 + 0x820c), 0, v2);
        func_020c8360(((u8 *)p0 + 0x820c), 1, v2);
    }
    return 0;
}

#pragma thumb reset

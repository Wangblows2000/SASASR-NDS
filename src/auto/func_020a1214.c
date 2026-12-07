/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020a0fd8();
s32 func_020a0f78();

s32 func_020a1214(s32 p0) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x160);
    if (t0 == 0) {
        return 0;
    }
    s32 t1 = *(u32 *)((u8 *)t0 + 0xc);
    if (t1 != 0) {
        s32 t2 = func_020a0fd8(p0, t1);
        return t2;
    }
    s32 t3 = func_020a0f78();
    return t3;
}

#pragma thumb reset

/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0205a03c();
s32 func_02058a00();

s32 func_0205a338(u8 *p0) {
    s32 t0 = func_0205a03c(*(u32 *)((u8 *)p0 + 0x68));
    s32 t1 = *(s8 *)((u8 *)p0 + 0x94);
    s32 t2 = (1 << *(s8 *)((u8 *)p0 + 0x94));
    s32 v3 = 1;
    if (t2 != (t0 & (1 << *(s8 *)((u8 *)p0 + 0x94)))) {
        s32 t4 = func_02058a00(p0, t1, t2, v3);
        v3 = t4;
    }
    return v3;
}

#pragma thumb reset

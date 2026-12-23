/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 MI_CpuFill8();

s32 pad_mem(s32 p0, s32 p1, s32 p2, s32 p3) {
    s32 v0 = (s32)p2;
    if ((u32)(s32)p3 < (u32)(s32)p1) {
        MI_CpuFill8(v0, p0, ((s32)p1 - (s32)p3));
        v0 = (v0 + ((s32)p1 - (s32)p3));
    }
    return v0;
}

#pragma thumb reset

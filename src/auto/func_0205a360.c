/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_02058a08();

s32 func_0205a360(u8 *p0) {
    s32 t0 = func_02058a08();
    s32 v1 = t0;
    if (t0 == 0) {
        *(u32 *)((u8 *)p0 + 0x7c) = 2;
        v1 = 0;
    }
    return v1;
}

#pragma thumb reset

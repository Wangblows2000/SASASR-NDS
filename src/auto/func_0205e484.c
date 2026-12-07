/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02118b74[];
s32 func_02058348();

s32 func_0205e484(s32 p0) {
    s32 t0 = *(u32 *)((u8 *)data_02118b74 + 0x4);
    if (t0 == 0) {
        return 0;
    }
    s32 t1 = func_02058348(t0, p0);
    return t1;
}

#pragma thumb reset

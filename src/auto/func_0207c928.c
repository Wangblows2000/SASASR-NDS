/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0207f178();
extern u8 data_020fd4b8[];

s32 func_0207c928(void) {
    s32 t0 = func_0207f178();
    return *(u32 *)((u8 *)data_020fd4b8 + (t0 << 2));
}

#pragma thumb reset

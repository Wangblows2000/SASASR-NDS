/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_02069ba4();
s32 func_02069a64();
extern u8 data_0210b000[];

s32 func_0206b1b0(s32 p0) {
    s32 t0 = func_02069ba4();
    if (t0 != 0) {
        s32 t1 = func_02069a64();
        return t1;
    }
    return *(u32 *)((u8 *)data_0210b000 + ((s32)p0 << 2));
}

#pragma thumb reset

/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020996c0();

void func_02099ed4(s32 p0) {
    s32 t0 = func_020996c0();
    *(u32 *)((u8 *)t0 + 0x678) = p0;
}

#pragma thumb reset

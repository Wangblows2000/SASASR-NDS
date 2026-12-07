/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020996c0();
s32 func_0208f65c();

s32 func_02098ed8(void) {
    s32 t0 = func_020996c0();
    s32 t1 = func_0208f65c(0x989680);
    return ((*(u32 *)((u8 *)t0 + 0x678) + t1) + 0x5f5e100);
}

#pragma thumb reset

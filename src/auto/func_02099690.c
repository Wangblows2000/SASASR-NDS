/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020996c0();

s32 func_02099690(void) {
    s32 t0 = func_020996c0();
    if ((u32)(*(u32 *)((u8 *)t0 + 0x61c) - 0x9) <= (u32)2) {
        return 1;
    }
    return 0;
}

#pragma thumb reset

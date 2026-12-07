/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020996c0();

s32 func_02099ce4(void) {
    s32 t0 = func_020996c0();
    return *(u32 *)((u8 *)t0 + 0x7c4);
}

#pragma thumb reset

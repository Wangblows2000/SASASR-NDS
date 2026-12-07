/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_02075894();

s32 func_020758a8(void) {
    s32 t0 = func_02075894();
    return *(u32 *)((u8 *)t0 + 0x4);
}

#pragma thumb reset

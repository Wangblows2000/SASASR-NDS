/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020d849c();
extern u8 data_02102894[];

s32 func_020d70ec(void) {
    s32 t0 = func_020d849c();
    return *(u32 *)((u8 *)data_02102894 + (t0 << 2));
}

#pragma thumb reset

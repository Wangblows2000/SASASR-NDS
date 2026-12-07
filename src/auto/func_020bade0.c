/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020ba49c();
s32 func_020d6df0();
s32 func_020d6da8();

void func_020bade0(void) {
    s32 t0 = func_020ba49c();
    if (t0 != 0) {
        func_020d6df0();
        *(u8 *)((u8 *)t0 + 0x8) = 0;
        if ((u32)(*(u32 *)((u8 *)t0 + 0x4) - 0x1) <= (u32)1) {
            *(u32 *)((u8 *)t0 + 0x4) = 0;
            func_020d6da8(*(u32 *)t0, 0);
        }
    }
}

#pragma thumb reset

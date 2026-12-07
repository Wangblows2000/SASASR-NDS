/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020d846c();

void func_020d8478(s32 p0) {
    if ((u32)((s32)p0 << 1) > (u32)0x10) {
        func_020d846c((((s32)p0 << 1) - 0x10));
    }
}

#pragma thumb reset

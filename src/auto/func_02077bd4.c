/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020d5174();

void func_02077bd4(s32 p0, s32 p1) {
    func_020d5174(p0, ((u32)((s32)p1 << 0x18) >> 0x18));
}

#pragma thumb reset

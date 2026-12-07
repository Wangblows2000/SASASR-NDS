/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020da4b4();

void func_020daa88(s32 p0) {
    func_020da4b4(0x12, ((u32)((s32)p0 << 0x10) >> 0x10), 0);
}

#pragma thumb reset

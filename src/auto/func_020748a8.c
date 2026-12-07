/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020d5040();

void func_020748a8(s32 p0, s32 p1) {
    func_020d5040(0, ((s32)p0 + ((s32)p1 << 8)), 0x100);
    *(u8 *)(((s32)p0 + ((s32)p1 << 8)) + 0xe7) = 0xff;
}

#pragma thumb reset

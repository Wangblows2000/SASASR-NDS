/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020d5040();

void func_020c1e08(u8 *p0) {
    func_020d5040(0, ((u8 *)p0 + 0x4), 0x18);
    *(u32 *)((u8 *)p0 + 0x4) = 0x1000;
    *(u32 *)((u8 *)p0 + 0x8) = 0x1000;
}

#pragma thumb reset

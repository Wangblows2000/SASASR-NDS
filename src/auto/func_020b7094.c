/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020b7044();

void func_020b7094(s32 p0) {
    func_020b7044(*(u32 *)((u8 *)p0 + 0xa4));
}

#pragma thumb reset

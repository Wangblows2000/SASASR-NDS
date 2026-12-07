/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020b7a00();

void func_020b79f4(u8 *p0) {
    func_020b7a00(*(u32 *)((u8 *)p0 + 0x4));
}

#pragma thumb reset

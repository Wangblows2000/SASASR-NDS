/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020b3830();

void func_020b2d9c(u8 *p0) {
    func_020b3830(0, *(u32 *)p0);
    func_020b3830(0, *(u32 *)((u8 *)p0 + 0x4));
}

#pragma thumb reset

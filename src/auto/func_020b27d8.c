/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020e6b14();

void func_020b27d8(u8 *p0, u8 *p1) {
    func_020e6b14(*(u32 *)p0, *(u32 *)p1);
}

#pragma thumb reset

/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0206c1c0();

void func_0206c678(u8 *p0, s32 p1) {
    func_0206c1c0();
    *(u32 *)((u8 *)p0 + 0x4) = 3;
    *(u32 *)p0 = p1;
}

#pragma thumb reset

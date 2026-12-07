/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0203fe14();

void func_0203fe08(u8 *p0, s32 p1) {
    func_0203fe14(p0, p1, *(u32 *)p0);
}

#pragma thumb reset

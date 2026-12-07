/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020c1e08();

void func_020c1dfc(u8 *p0, s32 p1) {
    *(u32 *)p0 = p1;
    func_020c1e08(p0, p1);
}

#pragma thumb reset

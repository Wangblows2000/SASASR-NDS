/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020abc04();

void func_020abe6c(u8 *p0, s32 p1, s32 p2) {
    s32 t0 = *(u32 *)p0;
    func_020abc04(*(u32 *)p0, p2, 0x100);
    *(u32 *)((u8 *)t0 + 0x5b8) = p1;
}

#pragma thumb reset

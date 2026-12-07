// cc: 2.0/sp2p3 (prebuilt-library cluster; does not match dsi/1.1, docs/research/0003)
/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0206c1c0();
s32 func_0206c198();

void func_0206c600(u8 *p0, u8 *p1, s32 p2) {
    func_0206c1c0();
    s32 t0 = *(u32 *)p1;
    *(u32 *)((u8 *)p0 + 0x4) = p2;
    *(u32 *)p0 = t0;
    func_0206c198(p0);
}

#pragma thumb reset

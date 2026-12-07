// cc: 2.0/sp2p3 (prebuilt-library cluster; does not match dsi/1.1, docs/research/0003)
/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

s32 func_020cb160();
s32 func_020cb444();
s32 func_020cb45c();

s32 func_020603c8(u8 *p0, s32 p1, s32 p2) {
    if (*(u8 *)((u8 *)p0 + 0x10) == 1) {
        func_020cb160(*(u32 *)((u8 *)p0 + 0xc));
        func_020cb444(*(u32 *)((u8 *)p0 + 0xc), *(u32 *)((u8 *)p0 + 0x8), 0);
        *(u8 *)((u8 *)p0 + 0x10) = 0;
    }
    s32 t0 = func_020cb45c(*(u32 *)((u8 *)p0 + 0xc), p1, p2);
    if (t0 == -1) {
        return 0;
    }
    *(u32 *)((u8 *)p0 + 0x8) = (*(u32 *)((u8 *)p0 + 0x8) + (s32)p2);
    return 1;
}

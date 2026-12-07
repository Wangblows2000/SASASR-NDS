/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020c8808();
s32 func_020c93f0();

void func_020c87cc(s32 p0, s32 p1) {
    s32 t0 = ((s32)(*(u32 *)((u8 *)p0 + 0x118) << 0x1e) >> 0x1f);
    if (t0 == 0) {
        func_020c8808(p0, t0, p1);
        return;
    }
    if ((s32)p1 == 0) {
        func_020c8808();
        return;
    }
    func_020c93f0(((u8 *)p0 + 0xf0), 0);
    *(u32 *)((u8 *)p0 + 0x118) = (8 | *(u32 *)((u8 *)p0 + 0x118));
    *(u32 *)((u8 *)p0 + 0x158) = 0;
}

#pragma thumb reset

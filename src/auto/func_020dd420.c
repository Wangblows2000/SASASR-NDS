/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020d022c();
s32 func_020dc4f4();

void func_020dd420(s32 p0, u8 *p1) {
    s32 t0 = func_020d022c(((*(u32 *)((u8 *)p1 + 0x8) - 0x1) & ~*(u32 *)((u8 *)p1 + 0x8)), ~*(u32 *)((u8 *)p1 + 0x8));
    s32 t1 = *(u32 *)p1;
    s32 t2 = *(u32 *)((u8 *)p1 + 0x4);
    *(u32 *)((u8 *)p0 + 0x474) = (*(u32 *)((u8 *)p0 + 0x474) | (1 << (0x20 - t0)));
    func_020dc4f4(((u8 *)p0 + 0x750), (0x20 - t0), t1, t2);
}

#pragma thumb reset

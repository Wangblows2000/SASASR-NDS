/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020dc8b0();

void func_020dd0e0(s32 p0, u8 *p1) {
    s32 t0 = (1 << *(u32 *)p1);
    *(u32 *)((u8 *)p0 + 0x474) = (~(1 << *(u32 *)p1) & *(u32 *)((u8 *)p0 + 0x474));
    func_020dc8b0(((u8 *)p0 + 0x750), t0, 0x750);
}

#pragma thumb reset

/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0209ae60();
s32 func_020e1294();

void func_0209ade0(u8 *p0, s32 p1, s32 p2) {
    s32 t0 = func_0209ae60(p0, p2);
    func_020e1294(t0, p1, *(u32 *)((u8 *)p0 + 0x8));
}

#pragma thumb reset

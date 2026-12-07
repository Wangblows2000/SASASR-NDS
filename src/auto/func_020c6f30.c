/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020d919c();

void func_020c6f30(u8 *p0, s32 p1, s32 p2) {
    s32 t0 = (*(u32 *)((u8 *)p0 + 0x50) - 0x1);
    if ((s32)p1 <= t0) {
        func_020d919c((1 << *(u8 *)(((s32)p0 + (s32)p1) + 0x54)), p2, p2, t0);
    }
}

#pragma thumb reset

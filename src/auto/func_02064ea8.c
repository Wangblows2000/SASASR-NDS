/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02118bec[];
s32 func_02063c1c();
s32 func_02066d74();

void func_02064ea8(s32 p0, s32 p1, s32 p2, s32 p3) {
    s32 t0 = func_02063c1c(data_02118bec);
    if (t0 != 0) {
        if (*(u32 *)((u8 *)*(u32 *)(t0 + 0xd0) + 0x4) == 0x52545854) {
            func_02066d74(t0, p2, p3);
        }
    }
}

#pragma thumb reset

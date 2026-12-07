/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02117860[];
s32 func_020dd5b8();

void func_02048cc4(s32 p0) {
    s32 t0 = *(u32 *)((u8 *)data_02117860 + 0x28);
    if (t0 != 0) {
        func_020dd5b8(t0, p0);
    }
}

#pragma thumb reset

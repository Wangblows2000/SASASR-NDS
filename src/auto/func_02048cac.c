/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02117860[];
s32 func_020dd5ac();

s32 func_02048cac(void) {
    s32 t0 = *(u32 *)((u8 *)data_02117860 + 0x28);
    if (t0 != 0) {
        s32 t1 = func_020dd5ac(t0);
        return t1;
    }
    return 0;
}

#pragma thumb reset

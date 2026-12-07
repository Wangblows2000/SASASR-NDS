/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0211eb40[];

s32 func_02077b00(s32 p0, s32 p1) {
    if ((s32)p1 > 0) {
        s32 t0 = ((s32 (*)())*(u32 *)data_0211eb40)(p1);
        return t0;
    }
    return 0;
}

#pragma thumb reset

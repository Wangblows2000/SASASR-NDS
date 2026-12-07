/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02118bec[];
s32 func_02063c1c();
s32 func_02066f94();

s32 func_02064d90(s32 p0, s32 p1, s32 p2, s32 p3) {
    s32 t0 = func_02063c1c(data_02118bec, p3);
    if (t0 != 0) {
        s32 t1 = *(u32 *)(t0 + 0xe4);
        if (t1 != 0) {
            s32 t2 = func_02066f94(t1, p1, p2);
            return t2;
        }
    }
    return 0;
}

#pragma thumb reset

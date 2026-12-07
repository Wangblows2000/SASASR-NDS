/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02118bec[];
s32 func_0206410c();
s32 func_02066f94();

s32 func_02064dbc(s32 p0, s32 p1, s32 p2, s32 p3) {
    s32 t0 = func_0206410c(data_02118bec, p3);
    if (t0 != 0) {
        s32 t1 = func_02066f94(t0, p1, p2);
        return t1;
    }
    return 0;
}

#pragma thumb reset

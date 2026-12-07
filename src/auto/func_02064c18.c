/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02118bec[];
s32 func_02063c34();
s32 func_02066568();

s32 func_02064c18(s32 p0, s32 p1, s32 p2) {
    s32 t0 = func_02063c34(data_02118bec);
    if (t0 != 0) {
        s32 t1 = func_02066568(t0, p2);
        return t1;
    }
    return 0;
}

#pragma thumb reset

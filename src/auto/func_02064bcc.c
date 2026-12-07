/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02118bec[];
s32 func_02063c1c();
s32 func_02063b04();

s32 func_02064bcc(void) {
    s32 t0 = func_02063c1c(data_02118bec);
    if (t0 != 0) {
        s32 t1 = func_02063b04();
        return t1;
    }
    return 0;
}

#pragma thumb reset

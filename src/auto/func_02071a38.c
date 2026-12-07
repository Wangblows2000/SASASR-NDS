/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0210c0c4[];
extern u8 data_0210c0e0[];
s32 func_020e3870();
extern u8 data_0210c190[];
extern u8 data_0210c1b8[];

s32 func_02071a38(void) {
    s32 t0 = *(u32 *)data_0210c0c4;
    s32 t1 = func_020e3870(*(u32 *)data_0210c0c4, data_0210c0e0);
    if (t1 == 0) {
        return 1;
    }
    s32 t2 = func_020e3870(t0, data_0210c190);
    if (t2 == 0) {
        return 0;
    }
    s32 t3 = func_020e3870(t0, data_0210c1b8);
    if (t3 == 0) {
        return 2;
    }
    return 1;
}

#pragma thumb reset

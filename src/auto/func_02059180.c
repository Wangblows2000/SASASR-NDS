/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_02056db0();
s32 func_02056d8c();
extern u8 data_0210979c[];
s32 func_02057010();
s32 func_02058258();

s32 func_02059180(s32 p0) {
    s32 t0 = func_02056db0();
    s32 v1 = t0;
    if (t0 == 0) {
        s32 t2 = func_02056d8c(p0, 0);
        s32 t3 = func_02057010(data_0210979c, t2);
        if (t3 == 0) {
            func_02058258(*(u32 *)((u8 *)p0 + 0x73c), *(u32 *)((u8 *)p0 + 0x80c));
        }
        v1 = 0;
    }
    return v1;
}

#pragma thumb reset

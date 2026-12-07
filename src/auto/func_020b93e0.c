/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020b93b0();
extern u8 data_02121dd8[];

s32 func_020b93e0(s32 p0) {
    s32 t0 = func_020b93b0();
    s32 v1 = (s32)p0;
    if (t0 == 0) {
        v1 = *(u32 *)((u8 *)data_02121dd8 + 0x2c);
    }
    return v1;
}

#pragma thumb reset

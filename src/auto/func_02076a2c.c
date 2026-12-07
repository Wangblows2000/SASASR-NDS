/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0210d470[];
s32 func_0207835c();

s32 func_02076a2c(s32 p0) {
    if ((s32)p0 == -1) {
        *(u32 *)((u8 *)data_0210d470 + 0x4) = p0;
        return 0;
    }
    s32 t0 = *(u32 *)((u8 *)data_0210d470 + 0x4);
    if (t0 != (s32)p0) {
        *(u32 *)((u8 *)data_0210d470 + 0x4) = p0;
        s32 t1 = func_0207835c(p0, data_0210d470, t0);
        return t1;
    }
    return 0;
}

#pragma thumb reset

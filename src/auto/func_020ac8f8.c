/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02121050[];
s32 func_0209ae60();

s32 func_020ac8f8(s32 p0, s32 p1) {
    s32 v0 = (s32)p0;
    if ((s32)p0 == 0) {
        v0 = *(u32 *)((u8 *)data_02121050 + 0xc);
    }
    if (v0 == 0) {
        return (s32)p1;
    }
    s32 t1 = func_0209ae60(*(u32 *)((u8 *)v0 + 0x1c));
    return *(u32 *)t1;
}

#pragma thumb reset

/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0210b2d0[];
extern u8 data_0210afd4[];
s32 func_02069b60();

s32 func_02069b64(s32 p0, s32 p1) {
    s32 t0 = *(u32 *)((u8 *)data_0210b2d0 + ((s32)p1 << 2));
    if (t0 != 0) {
        s32 t1 = *(u32 *)data_0210afd4;
        s32 t2 = (*(u32 *)data_0210afd4 << 2);
        *(u32 *)((u8 *)data_0210b2d0 + t2) = t0;
        func_02069b60(t0, t1, t2);
        *(u32 *)data_0210afd4 = (*(u32 *)data_0210afd4 + 0x1);
    }
    *(u32 *)((u8 *)data_0210b2d0 + ((s32)p1 << 2)) = p0;
    return (s32)p1;
}

#pragma thumb reset

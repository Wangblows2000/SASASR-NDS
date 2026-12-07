/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_021149ec[];
extern u8 data_021149f0[];
extern u8 data_02104490[];
s32 func_0203b000();

s32 func_02017e30(u8 *p0, s32 p1) {
    u32 t0 = *(u32 *)data_021149ec;
    if ((t0 & 1) == 0) {
        s32 t1 = func_0203b000(data_021149f0, data_02104490);
        *(u32 *)data_021149f0 = t1;
        u32 t2 = *(u32 *)data_021149ec;
        *(u32 *)data_021149ec = (t2 | 1);
    }
    u32 t3 = *(u32 *)data_021149f0;
    *(u32 *)p0 = t3;
    return t3;
}

#pragma thumb reset

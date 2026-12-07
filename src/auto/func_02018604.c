/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02114ce4[];
extern u8 data_02114ce8[];
extern u8 data_021046f8[];
s32 func_0203b000();

void func_02018604(u8 *p0, s32 p1) {
    u32 t0 = *(u32 *)data_02114ce4;
    if ((t0 & 1) == 0) {
        s32 t1 = func_0203b000(data_02114ce8, data_021046f8);
        *(u32 *)data_02114ce8 = t1;
        u32 t2 = *(u32 *)data_02114ce4;
        *(u32 *)data_02114ce4 = (t2 | 1);
    }
    u32 t3 = *(u32 *)data_02114ce8;
    *(u32 *)p0 = t3;
}

#pragma thumb reset

/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02113754[];
s32 func_020d5368();
s32 func_020b5c1c();
extern u8 data_02121dd8[];

void func_020b94b0(s32 p0, s32 p1, s32 p2, s32 p3) {
    func_020d5368(data_02113754, ((u8 *)p0 + 0x6), 6);
    s32 t0 = func_020b5c1c(p0, ((u8 *)p0 + 0x6), ((u8 *)p1 + -0x6), p2, p3);
    s32 v1 = 1;
    if (t0 >= 0) {
        v1 = 0;
    }
    *(u8 *)data_02121dd8 = v1;
}

#pragma thumb reset

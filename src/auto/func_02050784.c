/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_027e018c[];
s32 func_02043154();
s32 func_02041f94();
extern u8 data_02118478[];
s32 func_0204ac08();

void func_02050784(s32 p0, u8 *p1) {
    u32 t0 = *(u32 *)((u8 *)p1 + 0x10);
    s32 v1 = (s32)p1;
    if (t0 > 1) {
        u32 t2 = *(u32 *)((u8 *)p1 + 0xc);
        u32 t3 = *(u32 *)((u8 *)t2 + 0x4);
        v1 = t3;
    } else {
        u32 t4 = *(u32 *)data_027e018c;
        func_02043154(t4, v1);
        s32 t5 = func_02041f94();
        v1 = t5;
    }
    u32 t6 = *(u32 *)data_02118478;
    s32 t7 = func_0204ac08(t6, v1, 1);
    if (t7 != 0) {
        u32 t8 = *(u32 *)((u8 *)p1 + 0xc);
        u8 t9 = *(u8 *)((u8 *)t7 + 0xa);
        u32 t10 = *(u32 *)t8;
        if (t10 == 0) {
            *(u8 *)((u8 *)t7 + 0xa) = (t9 & ~8);
            return;
        }
        *(u8 *)((u8 *)t7 + 0xa) = (8 | t9);
    }
}

#pragma thumb reset

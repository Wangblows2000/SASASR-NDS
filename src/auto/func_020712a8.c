/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0211bf84[];
s32 func_02072610();

void func_020712a8(void) {
    u32 t0 = *(u32 *)((u8 *)data_0211bf84 + 0x4);
    if (t0 != 0) {
        u32 t1 = *(u32 *)((u8 *)t0 + 0x1210);
        u32 t2 = *(u32 *)((u8 *)t0 + 0x1314);
        if (t2 != 0) {
            func_02072610(t2, t0);
        }
        u32 t3 = *(u32 *)((u8 *)data_0211bf84 + 0x4);
        ((s32 (*)())t1)(0, t3, 0);
        *(u32 *)((u8 *)data_0211bf84 + 0x4) = 0;
    }
}

#pragma thumb reset

/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02121b68[];
s32 func_0209b180();
s32 func_0209b150();

void func_020b2828(void) {
    s32 t0 = *(u32 *)((u8 *)data_02121b68 + 0x4);
    if (t0 != 0) {
        s32 t1 = func_0209b180(t0);
        if (t1 == 0) {
            func_0209b150(*(u32 *)((u8 *)data_02121b68 + 0x4));
            *(u32 *)((u8 *)data_02121b68 + 0x4) = 0;
        }
    }
}

#pragma thumb reset

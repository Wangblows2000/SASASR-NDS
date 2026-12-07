/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02126368[];
s32 func_020c6088();
s32 func_020d50a0();

void func_020c6050(void) {
    s32 t0 = *(u32 *)((u8 *)data_02126368 + 0x4);
    if (t0 != 0) {
        func_020c6088(t0);
    }
    s32 t1 = *(u32 *)data_02126368;
    if (t1 != 0) {
        s32 t2 = *(u32 *)t1;
        if (t2 != 0) {
            func_020d50a0((t1 + 0x4), 0x4000400, (t2 << 2));
            *(u32 *)*(u32 *)data_02126368 = 0;
        }
    }
}

#pragma thumb reset

/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0211bf84[];
s32 func_020d6d1c();
s32 func_020d6cf4();

void func_020712e0(void) {
    s32 t0 = *(u32 *)((u8 *)data_0211bf84 + 0x4);
    if (*(u32 *)((u8 *)*(u32 *)((u8 *)data_0211bf84 + 0x4) + 0x1384) != 0) {
        s32 t1 = func_020d6d1c((t0 + 0x1318), t0);
        if (t1 == 0) {
            func_020d6cf4((*(u32 *)((u8 *)data_0211bf84 + 0x4) + 0x1318));
        }
    }
}

#pragma thumb reset

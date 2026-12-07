// cc: 2.0/sp2p3 (prebuilt-library cluster; does not match dsi/1.1, docs/research/0003)
/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020d83fc();
extern u8 data_02121b7c[];
s32 func_020d8410();

s32 func_020b4f60(void) {
    s32 t0 = func_020d83fc();
    s32 t1 = *(u32 *)((u8 *)data_02121b7c + 0x4);
    if (t1 == 0) {
        func_020d8410(t0);
        return 1;
    }
    s32 t2 = *(u8 *)((u8 *)t1 + 0x12de);
    if (t2 != 1) {
        func_020d8410(t0, t2);
        return 1;
    }
    *(u32 *)((u8 *)data_02121b7c + 0x4) = 0;
    func_020d8410(t0, 0);
    return 0;
}

#pragma thumb reset

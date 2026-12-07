// cc: 2.0/sp2p3 (prebuilt-library cluster; does not match dsi/1.1, docs/research/0003)
/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020d83fc();
extern u8 data_0211ecf0[];
s32 func_020b5044();
s32 func_020d8410();
s32 func_02078cd8();

s32 func_02078ea4(void) {
    s32 t0 = func_020d83fc();
    s32 t1 = *(u32 *)((u8 *)data_0211ecf0 + 0x2c);
    if (t1 == 3) {
        s32 t2 = func_020b5044(t1);
        if (t2 != 3) {
            func_020d8410(t0);
            return 0;
        }
        *(u32 *)((u8 *)data_0211ecf0 + 0x2c) = 2;
        func_020d8410(t0, 2);
        return 1;
    }
    s32 t3 = func_02078cd8(t1);
    if (t3 == 1) {
        *(u32 *)((u8 *)data_0211ecf0 + 0x2c) = 2;
        func_020d8410(t0, 2);
        return 1;
    }
    func_020d8410(t0);
    return 0;
}

#pragma thumb reset

// cc: 2.0/sp2p3 (prebuilt-library cluster; does not match dsi/1.1, docs/research/0003)
/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020d83fc();
extern u8 data_0211eca0[];
s32 func_020b527c();
s32 func_020d8410();

s32 func_02078800(void) {
    s32 t0 = func_020d83fc();
    s32 t1 = *(u32 *)((u8 *)data_0211eca0 + 0x18);
    if (t1 == 7) {
        s32 t2 = func_020b527c(t1);
        if (t2 == 3) {
            *(u32 *)((u8 *)data_0211eca0 + 0x18) = 4;
            func_020d8410(t0, 4);
            return 1;
        }
    }
    func_020d8410(t0);
    return 0;
}

#pragma thumb reset

/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020d83fc();
s32 func_020de234();
s32 func_020d8410();
s32 func_020de274();
s32 func_020de564();
s32 func_020d886c();
extern u8 data_0212b748[];

s32 func_020de0cc(void) {
    s32 t0 = func_020d83fc();
    s32 t1 = func_020de234();
    if (t1 != 0) {
        func_020d8410(t0);
        return 3;
    }
    s32 t2 = func_020de274(1, 0);
    s32 v3 = t2;
    if (t2 == 0) {
        func_020de564();
        func_020d886c(0xa, 0);
        *(u32 *)((u8 *)data_0212b748 + 0x4) = 0;
        *(u16 *)data_0212b748 = 0;
        func_020d8410(t0);
        v3 = 0;
    }
    return v3;
}

#pragma thumb reset

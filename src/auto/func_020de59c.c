/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020d83fc();
extern u8 data_0212b748[];
s32 func_020d8410();

s32 func_020de59c(void) {
    s32 t0 = func_020d83fc();
    s32 t1 = *(u32 *)((u8 *)data_0212b748 + 0x4);
    s32 v2 = (s32)data_0212b748;
    s32 v3;
    if (t1 != 0) {
        v2 = 0x150;
        v3 = *(u16 *)((u8 *)t1 + 0x150);
    } else {
        v3 = 0;
    }
    func_020d8410(t0, v2, t1);
    return v3;
}

#pragma thumb reset

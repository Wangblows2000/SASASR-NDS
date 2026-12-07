/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020d83fc();
extern u8 data_02129708[];
s32 func_020d8410();

s32 func_020d6f78(void) {
    s32 t0 = func_020d83fc();
    s32 t1 = *(u32 *)((u8 *)data_02129708 + 0x4);
    s32 v2 = -1;
    s32 v3;
    if ((u32)t1 < (u32)-1) {
        *(u32 *)((u8 *)data_02129708 + 0x4) = (t1 + 0x1);
        v2 = (t1 + 0x1);
        v3 = t1;
    }
    func_020d8410(t0, v2);
    return v3;
}

#pragma thumb reset

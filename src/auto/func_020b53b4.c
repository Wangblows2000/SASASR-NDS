/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020d83fc();
extern u8 data_02121b7c[];
s32 func_020d8410();

s32 func_020b53b4(void) {
    s32 t0 = func_020d83fc();
    s32 t1 = *(u32 *)((u8 *)data_02121b7c + 0x4);
    s32 v2 = (s32)data_02121b7c;
    s32 v3 = 0;
    if (t1 != 0) {
        v2 = 0x12de;
        v3 = *(u8 *)((u8 *)t1 + 0x12de);
    }
    func_020d8410(t0, v2, t1);
    return v3;
}

#pragma thumb reset

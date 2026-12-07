/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020d83fc();
extern u8 data_02121e48[];
s32 func_020bc76c();
s32 func_020d8410();

s32 func_020b85e0(s32 p0) {
    s32 t0 = func_020d83fc();
    s32 t1 = *(u32 *)data_02121e48;
    s32 t2 = *(u32 *)((u8 *)data_02121e48 + 0x4);
    *(u32 *)data_02121e48 = 0;
    *(u32 *)((u8 *)data_02121e48 + 0x4) = 0;
    s32 t3 = func_020bc76c(p0, 0);
    *(u32 *)data_02121e48 = t1;
    *(u32 *)((u8 *)data_02121e48 + 0x4) = t2;
    func_020d8410(t0);
    return t3;
}

#pragma thumb reset

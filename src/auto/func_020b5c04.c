/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020d83fc();
extern u8 data_02121b84[];
s32 func_020d8410();

void func_020b5c04(s32 p0) {
    s32 t0 = func_020d83fc();
    *(u32 *)((u8 *)data_02121b84 + 0x28) = p0;
    func_020d8410(t0, data_02121b84);
}

#pragma thumb reset

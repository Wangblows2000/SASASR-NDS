/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020d83fc();
extern u8 data_02129600[];
s32 func_020d8410();

void func_020d128c(s32 p0) {
    s32 t0 = func_020d83fc();
    s32 t1 = *(u32 *)data_02129600;
    *(u32 *)((u8 *)t1 + 0x14e4) = p0;
    func_020d8410(t0, 0x14e4, t1);
}

#pragma thumb reset

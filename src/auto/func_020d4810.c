/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020d83fc();
s32 func_020d46f4();
extern u8 data_02129664[];
s32 func_020d4724();
s32 func_020d8410();

void func_020d4810(s32 p0) {
    s32 t0 = func_020d83fc();
    s32 t1 = func_020d46f4();
    if (t1 != 0) {
        func_020d4724((*(u32 *)data_02129664 + 0xc4), 0, p0, 0);
    }
    func_020d8410(t0);
}

#pragma thumb reset

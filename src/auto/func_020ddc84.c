/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02113d10[];
s32 func_020cabbc();
s32 func_020cb064();
void func_020ddc5c();
s32 func_020cc334();
s32 func_020cb0d4();

void func_020ddc84(void) {
    s32 t0 = func_020cabbc(data_02113d10, 3);
    func_020cb064();
    func_020cc334(t0, (u32)func_020ddc5c, -1);
    func_020cb0d4(t0);
}

#pragma thumb reset

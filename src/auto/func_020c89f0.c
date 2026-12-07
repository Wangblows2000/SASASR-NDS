/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020d83fc();
extern u8 data_02126e40[];
s32 func_020c0224();
s32 func_020d8410();

void func_020c89f0(s32 p0) {
    s32 t0 = func_020d83fc();
    func_020c0224(data_02126e40, p0);
    func_020d8410(t0);
}

#pragma thumb reset

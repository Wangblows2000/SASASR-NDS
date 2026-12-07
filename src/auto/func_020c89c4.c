/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020d83fc();
extern u8 data_02126e40[];
s32 func_020c02f0();
s32 func_020c02b4();
s32 func_020d8410();

s32 func_020c89c4(void) {
    s32 t0 = func_020d83fc();
    s32 t1 = func_020c02f0(data_02126e40, 0);
    if (t1 != 0) {
        func_020c02b4(data_02126e40, t1);
    }
    func_020d8410(t0);
    return t1;
}

#pragma thumb reset

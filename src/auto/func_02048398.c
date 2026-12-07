/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02117848[];
s32 func_020483ac();

void func_02048398(s32 p0) {
    func_020483ac(*(u32 *)data_02117848, p0);
}

#pragma thumb reset

/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02117848[];
s32 func_020480c0();

void func_02047adc(s32 p0) {
    func_020480c0(*(u32 *)data_02117848, p0);
}

#pragma thumb reset

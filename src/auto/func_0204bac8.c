/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_021187f0[];
void func_0204bab0();
s32 func_020ea574();

void func_0204bac8(void) {
    func_020ea574(data_021187f0, 6, 0x48, (u32)func_0204bab0);
}

#pragma thumb reset

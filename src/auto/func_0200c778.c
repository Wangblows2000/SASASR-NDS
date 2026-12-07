/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02118c0c[];
s32 func_02064ac0();

void func_0200c778(void) {
    func_02064ac0(data_02118c0c, 0xbc254e16, 0x60b1fef3, 0x48ad07d4, 0, 1);
}

#pragma thumb reset

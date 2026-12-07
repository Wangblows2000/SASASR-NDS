/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02118c0c[];
s32 func_02064ac0();

void func_02007690(void) {
    func_02064ac0(data_02118c0c, 0xcf07cd91, 0x3e3460a8, 0xf5fda6b0, 0, 1);
}

#pragma thumb reset

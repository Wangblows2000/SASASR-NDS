/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02118c0c[];
s32 func_02064c18();
s32 func_02064ac0();

void func_020076bc(void) {
    func_02064c18(data_02118c0c, 0xa85c06c6, 0x5ce43b7f);
    func_02064ac0(data_02118c0c, 0xa443f70, 0x3e3460a8, 0xf5fda6b0, 0, 1);
}

#pragma thumb reset

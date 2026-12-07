/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02118c0c[];
s32 func_02064ac0();

void func_020075e0(void) {
    func_02064ac0(data_02118c0c, 0x9bcb8d2b, 0xd5af5591, 0xfbc94a42, 0, 1);
}

#pragma thumb reset

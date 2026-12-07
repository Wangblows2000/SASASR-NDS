/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02118c0c[];
s32 func_02064b28();

void func_02007248(void) {
    func_02064b28(data_02118c0c, 0x5470613e);
}

#pragma thumb reset

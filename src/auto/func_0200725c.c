/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02118c0c[];
s32 func_02064b38();

void func_0200725c(void) {
    func_02064b38(data_02118c0c, 0x5470613e);
}

#pragma thumb reset

/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02118c0c[];
s32 func_02064b84();

void func_0200a040(void) {
    func_02064b84(data_02118c0c, 0x52aca70f, 1);
}

#pragma thumb reset

/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02118c6c[];
s32 func_020674bc();

void func_02068fa8(void) {
    func_020674bc(data_02118c6c);
}

#pragma thumb reset

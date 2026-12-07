/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02118c0c[];
s32 func_02064878();

void func_02065420(void) {
    func_02064878(data_02118c0c);
}

#pragma thumb reset

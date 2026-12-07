/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02118c0c[];
s32 func_020648f8();

void func_02065430(void) {
    func_020648f8(data_02118c0c);
}

#pragma thumb reset

/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02118c6c[];
s32 func_020672ec();

void func_02068f98(void) {
    func_020672ec(data_02118c6c);
}

#pragma thumb reset

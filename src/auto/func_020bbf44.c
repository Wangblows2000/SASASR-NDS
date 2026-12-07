/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02122090[];
s32 func_020d6da8();

void func_020bbf44(void) {
    func_020d6da8(data_02122090);
}

#pragma thumb reset

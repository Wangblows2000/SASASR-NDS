/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02118bec[];
s32 func_02063c1c();

void func_02064be8(void) {
    func_02063c1c(data_02118bec);
}

#pragma thumb reset

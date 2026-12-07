/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02118bec[];
s32 func_02063fac();

void func_02064b38(void) {
    func_02063fac(data_02118bec);
}

#pragma thumb reset

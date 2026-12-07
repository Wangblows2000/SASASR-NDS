/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02114d7c[];
s32 func_0201f96c();

void func_0204db10(void) {
    func_0201f96c(*(u32 *)data_02114d7c);
}

#pragma thumb reset

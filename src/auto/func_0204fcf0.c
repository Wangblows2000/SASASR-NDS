/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02118478[];
s32 func_0204ac28();

void func_0204fcf0(void) {
    func_0204ac28(*(u32 *)data_02118478, 0);
}

#pragma thumb reset

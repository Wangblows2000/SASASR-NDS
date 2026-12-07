/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02118ba8[];
s32 func_0205f060();

void func_0204bbbc(void) {
    func_0205f060(*(u32 *)data_02118ba8);
}

#pragma thumb reset

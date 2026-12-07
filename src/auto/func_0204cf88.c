/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_027e0064[];
s32 func_02015f1c();

void func_0204cf88(void) {
    func_02015f1c(*(u32 *)data_027e0064);
}

#pragma thumb reset

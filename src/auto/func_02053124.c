/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_027e0064[];
s32 func_02015b90();

void func_02053124(void) {
    s32 t0 = func_02015b90(*(u32 *)data_027e0064);
    *(u32 *)*(u32 *)data_027e0064 = t0;
}

#pragma thumb reset

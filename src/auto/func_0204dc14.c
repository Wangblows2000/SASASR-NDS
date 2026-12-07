/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_027e0064[];

void func_0204dc14(void) {
    *(u8 *)((u8 *)*(u32 *)data_027e0064 + 0xbe8) = 0;
}

#pragma thumb reset

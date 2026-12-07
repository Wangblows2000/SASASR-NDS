/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_027e0190[];

void func_020d6350(void) {
    *(u32 *)((u8 *)data_027e0190 + 0x4) = 0;
    *(u32 *)data_027e0190 = 0;
}

#pragma thumb reset

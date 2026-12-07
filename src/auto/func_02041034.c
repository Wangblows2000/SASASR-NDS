/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_027e0000[];

void func_02041034(void) {
    *(u32 *)((u8 *)data_027e0000 + 0x3ff8) = (1 | *(u32 *)((u8 *)data_027e0000 + 0x3ff8));
}

#pragma thumb reset

/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02120d54[];

void func_02099f40(void) {
    *(u32 *)data_02120d54 = 0;
    *(u32 *)((u8 *)data_02120d54 + 0x4) = 0;
}

#pragma thumb reset

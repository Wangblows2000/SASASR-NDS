/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0211511c[];

void func_02039c78(void) {
    *(u32 *)data_0211511c = 0;
}

#pragma thumb reset

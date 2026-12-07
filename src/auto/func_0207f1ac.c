/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0212028c[];

void func_0207f1ac(void) {
    *(u8 *)((u8 *)data_0212028c + 0x1) = 1;
}

#pragma thumb reset

/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0212022c[];

void func_0207c6fc(void) {
    *(u8 *)data_0212022c = 0;
}

#pragma thumb reset

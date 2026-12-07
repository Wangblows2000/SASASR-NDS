/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02114fcc[];

void func_0203b23c(void) {
    *(u8 *)data_02114fcc = 0;
}

#pragma thumb reset

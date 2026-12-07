/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_021202e4[];

void func_02081574(void) {
    *(u8 *)data_021202e4 = 1;
}

#pragma thumb reset

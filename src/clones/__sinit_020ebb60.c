/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02115468[];

void __sinit_020ebb60(void) {
    *(u32 *)data_02115468 = 0;
}

#pragma thumb reset

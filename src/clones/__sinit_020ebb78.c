/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02117600[];

void __sinit_020ebb78(void) {
    *(u32 *)data_02117600 = 0;
}

#pragma thumb reset

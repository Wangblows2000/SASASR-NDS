/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0211546c[];

void __sinit_020ebb6c(void) {
    *(u32 *)data_0211546c = 0;
}

#pragma thumb reset

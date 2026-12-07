/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02118abc[];

void __sinit_020ebd50(void) {
    *(u32 *)data_02118abc = 0;
}

#pragma thumb reset

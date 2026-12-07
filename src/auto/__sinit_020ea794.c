/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02114610[];

void __sinit_020ea794(void) {
    *(u32 *)((u8 *)data_02114610 + 0x4) = 0;
    *(u32 *)((u8 *)data_02114610 + 0x8) = 0;
}

#pragma thumb reset

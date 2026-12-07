/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02120378[];

s32 func_0208a074(void) {
    return *(s8 *)((u8 *)*(u32 *)data_02120378 + 0x1b);
}

#pragma thumb reset

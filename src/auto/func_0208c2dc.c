/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02120388[];

s32 func_0208c2dc(void) {
    return *(u16 *)((u8 *)*(u32 *)data_02120388 + 0x144);
}

#pragma thumb reset

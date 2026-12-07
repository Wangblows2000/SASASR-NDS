/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02120380[];

s32 func_0208b2ec(void) {
    return *(u16 *)(*(u32 *)((u8 *)data_02120380 + 0x4) + 0x52);
}

#pragma thumb reset

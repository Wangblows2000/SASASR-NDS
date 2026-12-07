/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02120454[];

s32 func_020918f8(void) {
    s32 t0 = *(u32 *)((u8 *)data_02120454 + 0x4);
    if (t0 != 0) {
        return *(u32 *)((u8 *)t0 + 0x24);
    }
    return 0;
}

#pragma thumb reset

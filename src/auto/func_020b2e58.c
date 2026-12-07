/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02121b68[];

s32 func_020b2e58(s32 p0) {
    if ((s32)p0 == *(u32 *)((u8 *)data_02121b68 + 0x8)) {
        return 1;
    }
    return 0;
}

#pragma thumb reset

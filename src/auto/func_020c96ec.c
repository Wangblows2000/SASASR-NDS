/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02128940[];

s32 func_020c96ec(void) {
    if ((4 & *(u32 *)((u8 *)data_02128940 + 0x4)) == 0) {
        return 1;
    }
    return 0;
}

#pragma thumb reset

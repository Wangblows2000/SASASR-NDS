/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020d6d1c(u8 *p0) {
    if (*(u32 *)((u8 *)p0 + 0x64) == 2) {
        return 1;
    }
    return 0;
}

#pragma thumb reset

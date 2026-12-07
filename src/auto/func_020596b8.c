/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020596b8(u8 *p0) {
    if (*(u32 *)((u8 *)p0 + 0x34) == 0) {
        return 1;
    }
    *(u8 *)((u8 *)p0 + 0x75) = 0;
    return 0;
}

#pragma thumb reset

/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020b9420(s32 p0) {
    if (((s32)p0 & 0xf0000000) == 0xe0000000) {
        return 1;
    }
    return 0;
}

#pragma thumb reset

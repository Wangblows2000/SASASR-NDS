/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 invert_checksum(s32 p0) {
    s32 v0 = ((s32)p0 ^ 0xffff);
    if (((s32)p0 ^ 0xffff) == 0) {
        v0 = 0xffff;
    }
    return v0;
}

#pragma thumb reset

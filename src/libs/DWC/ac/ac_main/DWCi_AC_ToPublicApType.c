/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCi_AC_ToPublicApType(s32 p0) {
    s32 v0 = (s32)p0;
    if ((u32)(s32)p0 > (u32)2) {
        v0 = ((u32)((v0 - 0x3) << 0x18) >> 0x18);
    }
    return v0;
}

#pragma thumb reset

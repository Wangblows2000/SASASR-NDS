/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 WDSi_ConvertRssi(s32 p0) {
    if ((2 & (s32)p0) != 0) {
        return ((u32)((s32)p0 << 0x16) >> 0x18);
    }
    return ((u32)((((s32)(s32)p0 >> 2) + 0x19) << 0x18) >> 0x18);
}

#pragma thumb reset

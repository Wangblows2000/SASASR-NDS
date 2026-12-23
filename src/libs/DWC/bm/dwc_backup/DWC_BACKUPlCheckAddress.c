/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWC_BACKUPlCheckAddress(u8 *p0) {
    s32 t0 = *(u8 *)p0;
    if (t0 == 0x7f) {
        return 0;
    }
    if ((u32)t0 < (u32)1) {
        return 0;
    }
    if ((u32)t0 <= (u32)0xdf) {
        return 1;
    }
    return 0;
}

#pragma thumb reset

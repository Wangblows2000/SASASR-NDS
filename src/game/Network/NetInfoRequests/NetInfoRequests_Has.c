/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 NetInfoRequests_Has(s32 p0, s32 p1, s32 p2) {
    if ((*(u32 *)((u8 *)p0 + ((s32)p1 << 2)) & (s32)p2) != 0) {
        return 1;
    }
    return 0;
}

#pragma thumb reset

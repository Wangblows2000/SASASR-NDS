/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 SaveData_GetCupRank(s32 p0, s32 p1) {
    if ((s32)p1 < 6) {
        return ((u32)(*(u8 *)((u8 *)p0 + (s32)p1) << 0x15) >> 0x18);
    }
    return 0;
}

#pragma thumb reset

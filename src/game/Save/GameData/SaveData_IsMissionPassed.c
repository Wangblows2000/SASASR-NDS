/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 SaveData_IsMissionPassed(s32 p0, s32 p1) {
    if ((s32)p1 < 0x37) {
        if ((2 & *(u8 *)((u8 *)((s32)p0 + (s32)p1) + 0x6)) != 0) {
            return 1;
        }
        return 0;
    }
    return 0;
}

#pragma thumb reset

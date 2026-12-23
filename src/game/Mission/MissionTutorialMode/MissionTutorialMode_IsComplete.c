/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 MissionTutorialMode_IsComplete(s32 p0) {
    if (*(u32 *)((u8 *)p0 + 0x220) == 8) {
        return 1;
    }
    return 0;
}

#pragma thumb reset

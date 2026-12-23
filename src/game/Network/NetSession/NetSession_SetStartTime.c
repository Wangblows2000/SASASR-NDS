/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void NetSession_SetStartTime(s32 p0, s32 p1) {
    *(u32 *)((u8 *)p0 + 0x408) = p1;
}

#pragma thumb reset

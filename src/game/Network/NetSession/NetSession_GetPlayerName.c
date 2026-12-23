/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 NetSession_GetPlayerName(s32 p0, s32 p1) {
    return ((s32)((u8 *)p0 + 0x70) + ((s32)p1 * 0x18));
}

#pragma thumb reset

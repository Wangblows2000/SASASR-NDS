/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 NetSession_GetPlayerState(s32 p0, s32 p1) {
    return *(u32 *)((u8 *)((s32)p0 + ((s32)p1 << 2)) + 0x3d8);
}

#pragma thumb reset

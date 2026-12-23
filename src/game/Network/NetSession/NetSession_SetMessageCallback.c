/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void NetSession_SetMessageCallback(s32 p0, s32 p1, s32 p2) {
    *(u32 *)((u8 *)p0 + 0x130) = p1;
    *(u32 *)((u8 *)p0 + 0x134) = p2;
}

#pragma thumb reset

/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void NetSession_SetStateCallback(s32 p0, s32 p1, s32 p2) {
    *(u32 *)((u8 *)p0 + 0x138) = p1;
    *(u32 *)((u8 *)p0 + 0x13c) = p2;
}

#pragma thumb reset

/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 NetSession_GetState(s32 p0) {
    return *(u32 *)((u8 *)p0 + 0x3e8);
}

#pragma thumb reset

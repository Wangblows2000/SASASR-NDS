/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void NetSession_ClearTimedMessage(s32 p0) {
    *(u32 *)((u8 *)p0 + 0x40c) = 0;
    *(u32 *)((u8 *)p0 + 0x410) = 0;
}

#pragma thumb reset

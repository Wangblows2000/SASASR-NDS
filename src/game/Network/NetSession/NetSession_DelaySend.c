/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void NetSession_DelaySend(s32 p0, s32 p1) {
    if ((u32)(s32)p1 > (u32)*(u32 *)((u8 *)p0 + 0x43c)) {
        *(u32 *)((u8 *)p0 + 0x43c) = p1;
    }
}

#pragma thumb reset

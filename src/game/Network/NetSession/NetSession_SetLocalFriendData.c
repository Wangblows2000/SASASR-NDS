/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 MI_CpuCopy8();

void NetSession_SetLocalFriendData(s32 p0, s32 p1) {
    MI_CpuCopy8(p1, ((u8 *)p0 + 0x3fc), 0xc);
}

#pragma thumb reset

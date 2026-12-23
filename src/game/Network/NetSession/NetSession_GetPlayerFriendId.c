/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 NetSession_GetPlayerFriendId(s32 p0, s32 p1) {
    if ((u32)(s32)p1 >= (u32)4) {
        return 0;
    }
    return *(u32 *)((u8 *)((s32)p0 + ((s32)p1 << 2)) + 0x100);
}

#pragma thumb reset

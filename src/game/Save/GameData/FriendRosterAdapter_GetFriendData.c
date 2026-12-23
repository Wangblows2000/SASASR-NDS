/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 FriendRosterAdapter_GetFriendData(u8 *p0, s32 p1) {
    return ((*(u32 *)((u8 *)p0 + 0x4) + 0x40) + ((s32)p1 * 0xc));
}

#pragma thumb reset

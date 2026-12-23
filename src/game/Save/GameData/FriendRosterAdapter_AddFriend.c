/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 FriendRoster_AddFriend();

s32 FriendRosterAdapter_AddFriend(u8 *p0) {
    s32 t0 = FriendRoster_AddFriend(*(u32 *)((u8 *)p0 + 0x4));
    if (t0 != 0) {
        return 1;
    }
    return 0;
}

#pragma thumb reset

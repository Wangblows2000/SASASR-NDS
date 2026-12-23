/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gGameData[];
s32 FriendRoster_ResetUserData();

void Script_ResetFriendUserData(void) {
    FriendRoster_ResetUserData((*(u32 *)gGameData + 0x26c), 0x43533350);
}

#pragma thumb reset

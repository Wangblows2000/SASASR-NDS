/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gGameData[];
s32 FriendRoster_IsFriendConfirmed();
s32 ScriptVariant_SetInt();

void ScriptNet_IsFriendConfirmed(s32 p0, u8 *p1) {
    s32 t0 = FriendRoster_IsFriendConfirmed((*(u32 *)gGameData + 0x26c), *(u32 *)*(u32 *)((u8 *)p1 + 0xc));
    ScriptVariant_SetInt(((u8 *)p1 + 0x14), t0);
}

#pragma thumb reset

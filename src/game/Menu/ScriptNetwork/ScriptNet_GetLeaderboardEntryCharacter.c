/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gLeaderboardTimes[];
s32 Leaderboards_GetEntryCharacter();
s32 ScriptVariant_SetInt();

void ScriptNet_GetLeaderboardEntryCharacter(s32 p0, u8 *p1) {
    s32 t0 = Leaderboards_GetEntryCharacter(*(u32 *)((u8 *)gLeaderboardTimes + 0x4), ((u32)(*(u32 *)*(u32 *)((u8 *)p1 + 0xc) << 0x18) >> 0x18));
    ScriptVariant_SetInt(((u8 *)p1 + 0x14), t0);
}

#pragma thumb reset

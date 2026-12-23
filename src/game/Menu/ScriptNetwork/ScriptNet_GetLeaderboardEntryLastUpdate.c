/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gLeaderboardTimes[];
s32 Leaderboards_GetEntryLastUpdate();
s32 ScriptVariant_SetUlong();

void ScriptNet_GetLeaderboardEntryLastUpdate(s32 p0, u8 *p1) {
    s32 t0 = *(u32 *)((u8 *)gLeaderboardTimes + 0x4);
    if (t0 != 0) {
        s32 t1 = Leaderboards_GetEntryLastUpdate(t0, ((u32)(*(u32 *)*(u32 *)((u8 *)p1 + 0xc) << 0x18) >> 0x18));
        ScriptVariant_SetUlong(((u8 *)p1 + 0x14), t1);
    }
}

#pragma thumb reset

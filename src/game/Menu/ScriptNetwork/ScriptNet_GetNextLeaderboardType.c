/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gLeaderboardTimes[];
s32 Leaderboards_GetNextType();
s32 ScriptVariant_SetInt();

void ScriptNet_GetNextLeaderboardType(s32 p0, s32 p1) {
    s32 t0 = *(u32 *)((u8 *)gLeaderboardTimes + 0x4);
    if (t0 != 0) {
        s32 t1 = Leaderboards_GetNextType(t0);
        ScriptVariant_SetInt(((u8 *)p1 + 0x14), t1);
        return;
    }
    ScriptVariant_SetInt(((u8 *)p1 + 0x14), 0);
}

#pragma thumb reset

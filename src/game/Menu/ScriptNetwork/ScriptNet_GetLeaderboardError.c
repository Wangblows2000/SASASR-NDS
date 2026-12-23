/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gLeaderboardTimes[];
s32 ScriptVariant_SetUlong();
s32 ScriptVariant_SetLong();

void ScriptNet_GetLeaderboardError(s32 p0, s32 p1) {
    s32 t0 = *(u32 *)((u8 *)gLeaderboardTimes + 0x4);
    if (t0 != 0) {
        ScriptVariant_SetUlong(((u8 *)p1 + 0x14), *(u32 *)((u8 *)t0 + 0x1348), t0);
        return;
    }
    ScriptVariant_SetLong(((u8 *)p1 + 0x14), 0);
}

#pragma thumb reset

/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gLeaderboardTimes[];
s32 ScriptHeap_Alloc();
s32 _ZnwmPv();
s32 Leaderboards_ctor();
s32 ScriptVariant_SetInt();

void ScriptNet_CreateLeaderboards(s32 p0, s32 p1) {
    if (*(u32 *)((u8 *)gLeaderboardTimes + 0x4) == 0) {
        s32 t0 = ScriptHeap_Alloc(0x134c, 0);
        s32 t1 = _ZnwmPv(0x134c, t0);
        if (t1 != 0) {
            Leaderboards_ctor();
        }
        *(u32 *)((u8 *)gLeaderboardTimes + 0x4) = t0;
        ScriptVariant_SetInt(((u8 *)p1 + 0x14), 1);
        return;
    }
    ScriptVariant_SetInt(((u8 *)p1 + 0x14), 0);
}

#pragma thumb reset

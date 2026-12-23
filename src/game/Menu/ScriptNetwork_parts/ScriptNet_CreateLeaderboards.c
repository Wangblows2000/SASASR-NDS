#include <nitro/types.h>
#include "game/Menu/ScriptNetwork.h"
#include "engine/Script/ScriptHeap.h"
#include "engine/Script/ScriptVm.h"

/* templates.py: lifted from the ROM instruction stream, verified by match.py. */

#pragma thumb on

s32 _ZnwmPv();

void ScriptNet_CreateLeaderboards(s32 p0, s32 p1) {
    if (*(u32 *)((u8 *)gLeaderboardTimes + 0x4) == 0) {
        s32 t0 = ((s32 (*)())ScriptHeap_Alloc)(0x134c, 0);
        s32 t1 = _ZnwmPv(0x134c, t0);
        if (t1 != 0) {
            Leaderboards_ctor((UnkStruct_0204dd98 *)t1);
        }
        *(u32 *)((u8 *)gLeaderboardTimes + 0x4) = t0;
        ScriptVariant_SetInt(((u8 *)p1 + 0x14), 1);
        return;
    }
    ScriptVariant_SetInt(((u8 *)p1 + 0x14), 0);
}

#pragma thumb reset

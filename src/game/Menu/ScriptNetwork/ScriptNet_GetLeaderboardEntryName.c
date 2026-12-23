/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gLeaderboardTimes[];
s32 Leaderboards_GetEntryName();
s32 VMRefString_Create();
s32 ScriptVariant_SetRefString();
extern u8 kScriptNil[];
s32 ScriptVariant_Assign();

void ScriptNet_GetLeaderboardEntryName(s32 p0, u8 *p1) {
    s32 t0 = Leaderboards_GetEntryName(*(u32 *)((u8 *)gLeaderboardTimes + 0x4), ((u32)(*(u32 *)*(u32 *)((u8 *)p1 + 0xc) << 0x18) >> 0x18));
    if (t0 != 0) {
        s32 t1 = *(s8 *)((u8 *)t0 + 0);
        if (t1 != 0) {
            s32 t2 = VMRefString_Create(t0, t1);
            ScriptVariant_SetRefString(((u8 *)p1 + 0x14), t2);
            return;
        }
        ScriptVariant_Assign(((u8 *)p1 + 0x14), kScriptNil);
        return;
    }
    ScriptVariant_Assign(((u8 *)p1 + 0x14), kScriptNil);
}

#pragma thumb reset

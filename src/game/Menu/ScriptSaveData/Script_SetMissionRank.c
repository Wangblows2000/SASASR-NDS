#include <nitro/types.h>

typedef struct {
    s32 idx;
    u32 val;
} UnkRankMsg_020526f0;

typedef struct {
    u8 pad0[0xc];
    UnkRankMsg_020526f0 *fc;
} UnkReq_020526f0;

extern u8 *gGameData;
void SaveData_SetMissionRank(void *save, s32 idx, u32 val);

#pragma thumb on
/* keeps the save address computed before o->fc is loaded */
#pragma opt_common_subs off

void Script_SetMissionRank(void *unused, UnkReq_020526f0 *o)
{
    SaveData_SetMissionRank(gGameData + 0x174, o->fc->idx, (u8)o->fc->val);
}

#pragma opt_common_subs reset
#pragma thumb reset

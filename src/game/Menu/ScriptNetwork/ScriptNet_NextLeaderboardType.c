#include <nitro/types.h>

typedef struct {
    u8 pad0[0x1300];
    s32 f1300;
} UnkObj_02051358;

typedef struct {
    u32 f0;
    UnkObj_02051358 *f4;
} UnkG_02051358;

typedef struct {
    u8 pad0[0x14];
    u8 f14[8];
} UnkReq_02051358;

extern UnkG_02051358 gLeaderboardTimes;
s32 Leaderboards_GetNextType(UnkObj_02051358 *obj);
void ScriptVariant_SetInt(void *out, s32 v);

static inline s32 Update_02051358(UnkObj_02051358 *obj) {
    obj->f1300 = Leaderboards_GetNextType(obj);
    return obj->f1300;
}

#pragma opt_propagation off
#pragma thumb on

void ScriptNet_NextLeaderboardType(void *unused, UnkReq_02051358 *o) {
    UnkObj_02051358 *obj = gLeaderboardTimes.f4;
    if (obj != 0) {
        ScriptVariant_SetInt(o->f14, Update_02051358(obj));
        return;
    }
    ScriptVariant_SetInt(o->f14, 0);
}

#pragma thumb reset
#pragma opt_propagation reset

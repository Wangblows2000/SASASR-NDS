#include <nitro/types.h>
#include "game/Menu/ScriptNetwork.h"
#include "engine/Core/Lookup2Hash.h"
#include "engine/Script/ScriptVm.h"
#include "libs/MSL/common/string.h"

typedef struct UnkG_02051020 UnkG_02051020;

struct UnkG_02051020 {
    u32 f0;
    Leaderboards *f4;
};

#define KEY_02051020 Hash_Lookup2(data_02108484, strlen(data_02108484), 0x04c11db7)

static inline s32 Do_02051020(UnkG_02051020 *g)
{
    u32 k;
    s32 r;
    k = KEY_02051020;
    if (g->f4->errorKey != k)
        return 1;
    r = Leaderboards_UploadPendingTimes(g->f4);
    k = KEY_02051020;
    if (g->f4->errorKey != k)
        return 1;
    return r;
}

#pragma thumb on
void ScriptNet_UploadTimeTrialScores(void *unused, UnkReq_02051020 *o)
{
    UnkG_02051020 *g = (UnkG_02051020 *)&gLeaderboardTimes;
    if (g->f4 == 0) {
        ScriptVariant_SetInt(o->f14, 1);
        return;
    }
    ScriptVariant_SetInt(o->f14, Do_02051020(g));
}
#pragma thumb reset

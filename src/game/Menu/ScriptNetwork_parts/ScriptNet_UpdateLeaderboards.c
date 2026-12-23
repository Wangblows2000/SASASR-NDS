#include <nitro/types.h>
#include "game/Menu/ScriptNetwork.h"
#include "engine/Core/Lookup2Hash.h"
#include "engine/Script/ScriptVm.h"
#include "libs/MSL/common/string.h"

typedef struct UnkG_02050f90 UnkG_02050f90;

struct UnkG_02050f90 {
    u32 f0;
    Leaderboards *f4;
};

#define KEY_02050f90 Hash_Lookup2(data_02108484, strlen(data_02108484), 0x04c11db7)

static inline s32 Do_02050f90(UnkG_02050f90 *g, UnkReq_02050f90 *o)
{
    u32 k;
    s32 r;
    k = KEY_02050f90;
    if (g->f4->errorKey != k)
        return 1;
    r = Leaderboards_Update(g->f4, (u8)o->fc[0]);
    k = KEY_02050f90;
    if (g->f4->errorKey != k)
        return 1;
    return r;
}

#pragma thumb on
void ScriptNet_UpdateLeaderboards(u8 *a, UnkReq_02050f90 *o)
{
    UnkG_02050f90 *g = (UnkG_02050f90 *)&gLeaderboardTimes;
    s32 r;
    if (g->f4 == 0) {
        ScriptVariant_SetInt(o->f14, 1);
        return;
    }
    r = Do_02050f90(g, o);
    if (o->fc[1] != 0 && r == 0)
        *(s32 *)(a + 0x24) = 2;
    ScriptVariant_SetInt(o->f14, r);
}
#pragma thumb reset

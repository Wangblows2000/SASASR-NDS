#include <nitro/types.h>

typedef struct {
    u8 pad0[0x1309];
    u8 f1309;
    u8 pad130a[0x1330 - 0x130a];
    s32 f1330;
} UnkObj_0205110c;

typedef struct {
    u32 f0;
    UnkObj_0205110c *f4;
} UnkG_0205110c;

typedef struct {
    u8 pad0[0x14];
    u8 f14[1];
} UnkReq_0205110c;

extern UnkG_0205110c gLeaderboardTimes;
extern void *data_027e018c;
void *NetManager_GetWfcLink(void *);
BOOL WfcLink_IsRankingReady(void *);
void WfcLink_RequestRankingShutdown(void *);
void ScriptHeap_Free(void *);
void ScriptVariant_SetInt(void *, s32);

#pragma thumb on
void ScriptNet_DestroyLeaderboards(void *unused, UnkReq_0205110c *o)
{
    UnkObj_0205110c *obj = gLeaderboardTimes.f4;
    if (obj != 0) {
        if (NetManager_GetWfcLink(data_027e018c) != 0) {
            if (WfcLink_IsRankingReady(NetManager_GetWfcLink(data_027e018c)))
                WfcLink_RequestRankingShutdown(NetManager_GetWfcLink(data_027e018c));
            obj->f1330 = 2;
        } else {
            obj->f1330 = 0;
        }
        obj->f1309 = 0;
        ScriptHeap_Free(gLeaderboardTimes.f4);
        gLeaderboardTimes.f4 = 0;
        ScriptVariant_SetInt(o->f14, 1);
        return;
    }
    ScriptVariant_SetInt(o->f14, 0);
}
#pragma thumb reset

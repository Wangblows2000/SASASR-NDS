#include <nitro/types.h>

typedef struct {
    u8 pad0[0x1348];
    u32 key;
} UnkObj_02051020;

typedef struct {
    u32 f0;
    UnkObj_02051020 *f4;
} UnkG_02051020;

typedef struct {
    u8 pad0[0xc];
    s32 *fc;
    s32 f10;
    u8 f14[1];
} UnkReq_02051020;

extern UnkG_02051020 gLeaderboardTimes;
extern char data_02108484[];
extern u32 strlen(const char *s);
extern u32 Hash_Lookup2(const char *s, u32 len, u32 poly);
s32 Leaderboards_UploadPendingTimes(UnkObj_02051020 *);
void ScriptVariant_SetInt(void *, s32);

#define KEY_02051020 Hash_Lookup2(data_02108484, strlen(data_02108484), 0x04c11db7)

static inline s32 Do_02051020(UnkG_02051020 *g)
{
    u32 k;
    s32 r;
    k = KEY_02051020;
    if (g->f4->key != k)
        return 1;
    r = Leaderboards_UploadPendingTimes(g->f4);
    k = KEY_02051020;
    if (g->f4->key != k)
        return 1;
    return r;
}

#pragma thumb on
void ScriptNet_UploadTimeTrialScores(void *unused, UnkReq_02051020 *o)
{
    UnkG_02051020 *g = &gLeaderboardTimes;
    if (g->f4 == 0) {
        ScriptVariant_SetInt(o->f14, 1);
        return;
    }
    ScriptVariant_SetInt(o->f14, Do_02051020(g));
}
#pragma thumb reset

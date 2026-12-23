#include <nitro/types.h>

typedef struct {
    u8 pad0[0x1348];
    u32 key;
} UnkObj_02050f90;

typedef struct {
    u32 f0;
    UnkObj_02050f90 *f4;
} UnkG_02050f90;

typedef struct {
    u8 pad0[0xc];
    s32 *fc;
    s32 f10;
    u8 f14[1];
} UnkReq_02050f90;

extern UnkG_02050f90 gLeaderboardTimes;
extern char data_02108484[];
extern u32 strlen(const char *s);
extern u32 Hash_Lookup2(const char *s, u32 len, u32 poly);
s32 Leaderboards_Update(UnkObj_02050f90 *, u8);
void ScriptVariant_SetInt(void *, s32);

#define KEY_02050f90 Hash_Lookup2(data_02108484, strlen(data_02108484), 0x04c11db7)

static inline s32 Do_02050f90(UnkG_02050f90 *g, UnkReq_02050f90 *o)
{
    u32 k;
    s32 r;
    k = KEY_02050f90;
    if (g->f4->key != k)
        return 1;
    r = Leaderboards_Update(g->f4, (u8)o->fc[0]);
    k = KEY_02050f90;
    if (g->f4->key != k)
        return 1;
    return r;
}

#pragma thumb on
void ScriptNet_UpdateLeaderboards(u8 *a, UnkReq_02050f90 *o)
{
    UnkG_02050f90 *g = &gLeaderboardTimes;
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

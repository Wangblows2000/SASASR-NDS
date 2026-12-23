#include <nitro/types.h>
#include <w15/var.h>

typedef struct {
    u8 name[11];
    u8 fb;
    u8 fc;
    u8 padd[0x18 - 0xd];
} UnkRec_02051b28;

typedef struct {
    u8 pad0[4];
    u8 b4;
    u8 b5;
    u8 b6;
    u8 b7;
    u8 b8;
    u8 b9;
    u8 ba;
    u8 bb;
    u8 bc;
    u8 padd[0x5c - 0xd];
    u8 f5c[0xb8 - 0x5c];
    u32 fb8;
    u16 arr1[20];
    u16 arr2[24];
    u16 f114;
    u16 f116;
    u16 f118;
    u16 f11a;
    u8 arr3[6];
    u16 f122;
    u16 f124;
    u16 f126;
    u16 f128;
    u8 pad12a[2];
    u32 f12c;
    u16 f130;
    u16 f132;
    u16 f134;
    u8 pad136[2];
    u32 f138;
    u32 f13c;
    u32 f140;
    u32 f144;
    u32 f148;
} UnkSub_02051b28;

typedef struct {
    u8 pad0[0x10];
    UnkRec_02051b28 rec[11];
    UnkSub_02051b28 sub;
    u8 pad264[0x1484 - 0x264];
    u8 b1484;
} UnkG_02051b28;

typedef struct {
    u8 pad0[0xc];
    u32 *fc;
    s32 f10;
    u8 f14[4];
} UnkReq_02051b28;

typedef struct { s32 p; } UnkVal_02051b28;

extern UnkG_02051b28 *gGameData;

void ScriptValue_AddRef(UnkVal_02051b28, u8);
s32 VMRefString_CreateWithLength(const char *s, u32 n);
void ScriptVariant_SetInt(void *, s32);
void ScriptVariant_SetUlong(void *, u32);
void ScriptVariant_SetFloat(void *, float);
s32 License_GetSegaMiles(UnkRec_02051b28 *);
s32 License_GetRacePoints(UnkRec_02051b28 *);
s32 SaveData_IsRacerOwned(void *, s32);
s32 SaveData_IsTrackOwned(void *, s32);
s32 SaveData_IsMusicOwned(void *, s32);
s32 SaveData_IsMissionUnlocked(void *, s32);
s32 SaveData_IsMissionPlayed(void *, s32);
s32 SaveData_IsMissionPassed(void *, s32);
s32 SaveData_AreAllMissionsPassed(void *);
s32 SaveData_GetMissionRank(void *, s32);
s32 SaveData_GetCupRank(void *, s32);
u32 SaveData_GetTotalStars(void *);
s32 SaveData_IsCupUnlocked(void *, s32);
s32 SaveData_GetPercentUnlocked(void *);
BOOL SaveData_IsChallengeUnlocked(void *, s32);
BOOL SaveData_IsTimeTrialCompleted(void *, u32);

#pragma thumb on
static inline void VarInit(UnkVar_w15 *v, s32 a, u8 b) {
    v->a = a;
    v->b = b;
    ScriptValue_AddRef(*(UnkVal_02051b28 *)&v->a, b);
}

static inline void Push(void *dst, s32 a, s32 b) {
    UnkVar_w15 v;
    v.a = a;
    v.b = b;
    ScriptVariant_Assign(dst, &v);
    ScriptVariant_dtor(&v);
}

#define PUSH(val, type) Push(o->f14, (val), (type)); break;

void Script_GetLicenseValue(void *unused, UnkReq_02051b28 *o)
{
    UnkG_02051b28 *g;
    u32 *fc;
    s32 idx;
    u32 key;
    //P
    fc = o->fc;
    key = fc[0];
    g = gGameData;
    idx = g->b1484;
    //E
    if (o->f10 > 1) {
        idx = fc[1];
    }
    switch (key) {
    case 0x0fd1d122: {
        u8 i;
        u8 *src = g->rec[(u8)idx].name;
        char buf[11] = {0};
        UnkVar_w15 v;
        for (i = 0; i < 10; i++) {
            buf[i] = src[i];
        }
        buf[10] = 0;
        VarInit(&v, VMRefString_CreateWithLength(buf, 11) + 2, 5);
        ScriptVariant_Assign(o->f14, &v);
        ScriptVariant_dtor(&v);
        break;
    }
    case 0xdec43f8c:
        ScriptVariant_SetInt(o->f14, g->rec[(u8)idx].fc);
        break;
    case 0xa8ac4896:
        ScriptVariant_SetInt(o->f14, g->rec[(u8)idx].fb);
        break;
    case 0xb78f91e3: PUSH(License_GetSegaMiles(&g->rec[(u8)idx]), 2)
    case 0xb028e0e6: PUSH(g->sub.b7, 3)
    case 0x7554139a: PUSH(g->sub.b6, 3)
    case 0xca39e798: PUSH(g->sub.b5, 2)
    case 0xafe61cb1: PUSH(g->sub.b4, 2)
    case 0xaeb47617: PUSH(g->sub.b8, 2)
    case 0xb2674a50: PUSH(g->sub.b9, 2)
    case 0xd52be8ab: PUSH(g->sub.ba, 2)
    case 0xaf89a055: PUSH(g->sub.bb, 2)
    case 0x6733e6e2: PUSH(g->sub.bc, 2)
    case 0xd984a039: PUSH(SaveData_IsRacerOwned(g->sub.f5c, idx), 2)
    case 0xafc355ac: PUSH(SaveData_IsTrackOwned(g->sub.f5c, idx), 2)
    case 0x336cf6b9: PUSH(SaveData_IsMusicOwned(g->sub.f5c, idx), 2)
    case 0xc02e99d5: PUSH(SaveData_IsMissionUnlocked(g->sub.f5c, idx), 2)
    case 0xa03ab5b0: PUSH(SaveData_IsMissionPlayed(g->sub.f5c, idx), 2)
    case 0x8e68e78e: PUSH(SaveData_IsMissionPassed(g->sub.f5c, idx), 2)
    case 0xa2b267f6: PUSH(SaveData_AreAllMissionsPassed(g->sub.f5c), 2)
    case 0xe13115d8: PUSH(SaveData_GetMissionRank(g->sub.f5c, idx), 2)
    case 0x02951981: PUSH(SaveData_GetCupRank(g->sub.f5c, idx), 2)
    case 0x28ee4531: PUSH(SaveData_GetTotalStars(g->sub.f5c), 3)
    case 0x09c8d30a: PUSH(SaveData_IsCupUnlocked(g->sub.f5c, idx), 2)
    case 0x03c35d2f: PUSH(License_GetRacePoints(&g->rec[(u8)idx]), 3)
    case 0x3978ef1c:
        ScriptVariant_SetUlong(o->f14, g->sub.fb8);
        break;
    case 0x9868b7a0:
        ScriptVariant_SetUlong(o->f14, License_GetSegaMiles(&g->rec[(u8)idx]));
        break;
    case 0x11468335:
        ScriptVariant_SetInt(o->f14, SaveData_GetPercentUnlocked(g->sub.f5c));
        break;
    case 0x201018f8: {
        u32 n = 0;
        u32 i;
        for (i = 0; i < 50; i++) {
            if (SaveData_IsChallengeUnlocked(gGameData->sub.f5c, i)) {
                n++;
            }
        }
        ScriptVariant_SetUlong(o->f14, n * 100 / 50);
        break;
    }
    case 0x6e7e85a1: {
        u32 n;
        u32 i;
        UnkSub_02051b28 *s;
        s = &g->sub;
        n = 0;
        for (i = 0; i < 6; i++) {
            n += s->arr3[i];
        }
        ScriptVariant_SetUlong(o->f14, n * 100 / 240);
        break;
    }
    case 0x88b24970: {
        u32 n = 0;
        u8 i;
        for (i = 0; i < 24; i++) {
            if (SaveData_IsTimeTrialCompleted(gGameData->sub.f5c, i)) {
                n++;
            }
        }
        ScriptVariant_SetUlong(o->f14, n * 100 / 24);
        break;
    }
    case 0xc65d4b36:
        ScriptVariant_SetUlong(o->f14, SaveData_GetTotalStars(g->sub.f5c) * 100 / 550);
        break;
    case 0x2fb22b37: {
        s32 best = -1;
        UnkSub_02051b28 *s = &g->sub;
        s32 max = 0;
        s32 i;
        for (i = 0; i < 20; i++) {
            if (s->arr1[i] > max) {
                max = g->sub.arr1[i];
                best = i;
            }
        }
        ScriptVariant_SetInt(o->f14, best);
        break;
    }
    case 0x14620e74: {
        s32 best = -1;
        UnkSub_02051b28 *s = &g->sub;
        s32 max = 0;
        s32 i;
        for (i = 0; i < 24; i++) {
            if (s->arr2[i] > max) {
                max = g->sub.arr2[i];
                best = i;
            }
        }
        ScriptVariant_SetInt(o->f14, best);
        break;
    }
    case 0xd67341cc:
        ScriptVariant_SetInt(o->f14, g->sub.f114);
        break;
    case 0x200ae947:
        ScriptVariant_SetInt(o->f14, g->sub.f116);
        break;
    case 0x70fe1297:
        ScriptVariant_SetInt(o->f14, g->sub.f118);
        break;
    case 0x8edc85b1:
        ScriptVariant_SetInt(o->f14, g->sub.f11a);
        break;
    case 0x8c1d9532:
        ScriptVariant_SetInt(o->f14, g->sub.f122);
        break;
    case 0x7e47c53b:
        ScriptVariant_SetInt(o->f14, g->sub.f124);
        break;
    case 0xd551d000:
        ScriptVariant_SetInt(o->f14, g->sub.f126);
        break;
    case 0x86c3bba0:
        ScriptVariant_SetInt(o->f14, g->sub.f128);
        break;
    case 0xc80129c0:
        ScriptVariant_SetUlong(o->f14, g->sub.f12c / 10);
        break;
    case 0x680dc3aa:
        ScriptVariant_SetFloat(o->f14, (float)g->sub.f130 / 60.0f);
        break;
    case 0x7cd894a1:
        ScriptVariant_SetInt(o->f14, 0);
        break;
    case 0x4439b616:
        ScriptVariant_SetFloat(o->f14, (float)g->sub.f132 / 60.0f);
        break;
    case 0x76000977:
        ScriptVariant_SetFloat(o->f14, (float)g->sub.f134 / 60.0f);
        break;
    case 0xa0f235a2:
        ScriptVariant_SetUlong(o->f14, g->sub.f138);
        break;
    case 0xbeb39b61:
        ScriptVariant_SetUlong(o->f14, g->sub.f13c);
        break;
    case 0xa29b2c24:
        ScriptVariant_SetUlong(o->f14, g->sub.f140);
        break;
    case 0x682ef2b1:
        ScriptVariant_SetUlong(o->f14, g->sub.f144);
        break;
    case 0xfa46f766:
        ScriptVariant_SetUlong(o->f14, g->sub.f148);
        break;
    case 0x18976318:
        ScriptVariant_SetInt(o->f14, SaveData_IsChallengeUnlocked(g->sub.f5c, idx));
        break;
    }
}
#pragma thumb reset

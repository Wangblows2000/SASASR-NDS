#include <nitro/types.h>
#include "game/Menu/ScriptSaveData.h"
#include "engine/Graphics/RenderList.h"
#include "engine/Input/Pad.h"
#include "engine/Script/ScriptVm.h"
#include "game/Items/Pickup.h"
#include "game/Menu/ScriptNetwork.h"
#include "game/Menu/ScriptPad.h"
#include "game/Network/NetManager.h"
#include "game/Network/NetSession.h"
#include "game/Network/WfcLink.h"
#include "game/Race/GameMode.h"
#include "game/Save/GameData.h"
#include "game/Save/SaveCard.h"
#include "libs/DWC/base/dwc_account.h"
#include "libs/DWC/friend/dwc_friend.h"
#include "libs/NitroSDK/os/os_ownerInfo.h"

typedef struct H2d44 H2d44;
typedef struct UnkE_020532dc UnkE_020532dc;
typedef struct UnkE_func_02053350 UnkE_func_02053350;
typedef struct UnkE_func_020533c0 UnkE_func_020533c0;
typedef struct UnkElem_02052d44 UnkElem_02052d44;
typedef struct UnkEnt_02052588 UnkEnt_02052588;
typedef struct UnkGElem_w15 UnkGElem_w15;
typedef struct UnkG_02051b28 UnkG_02051b28;
typedef struct UnkG_02052588 UnkG_02052588;
typedef struct UnkG_020532dc UnkG_020532dc;
typedef struct UnkG_020535ec UnkG_020535ec;
typedef struct UnkG_func_02053350 UnkG_func_02053350;
typedef struct UnkG_func_020533c0 UnkG_func_020533c0;
typedef struct UnkG_w15 UnkG_w15;
typedef struct UnkStruct_02052d0c UnkStruct_02052d0c;
typedef struct UnkStruct_02052d44 UnkStruct_02052d44;
typedef struct UnkSub_02051b28 UnkSub_02051b28;
typedef struct UnkVal_02051b28 UnkVal_02051b28;
typedef struct UnkVal_02052be4 UnkVal_02052be4;
typedef struct UnkVal_0205363c UnkVal_0205363c;

struct UnkE_020532dc { u8 b0; u8 b1; u8 b2; u8 b3; };

struct UnkG_020532dc { u8 pad[0x58]; UnkE_020532dc tab[0x18]; };

struct UnkE_func_02053350 { u8 b0; u8 b1; u8 b2; u8 b3; };

struct UnkG_func_02053350 { u8 pad[0x58]; UnkE_func_02053350 tab[0x18]; };

struct UnkE_func_020533c0 { u8 b0; u8 b1; u8 b2; u8 b3; };

struct UnkG_func_020533c0 { u8 pad[0xb8]; UnkE_func_020533c0 tab[0x18]; };

struct UnkVal_0205363c { s32 p; };

struct UnkElem_02052d44 { u8 name[10]; u8 pad[14]; };

struct UnkStruct_02052d44 { u8 pad[0x10]; UnkElem_02052d44 arr[1]; };

struct H2d44 { u32 v; };

struct UnkSub_02051b28 {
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
};

struct UnkG_02051b28 {
    u8 pad0[0x10];
    License rec[11];
    UnkSub_02051b28 sub;
    u8 pad264[0x1484 - 0x264];
    u8 b1484;
};

struct UnkVal_02051b28 { s32 p; };

struct UnkVal_02052be4 { s32 p; };

struct UnkG_020535ec { u8 pad[0x2ac]; DWCFriendData tab[1]; };

struct UnkStruct_02052d0c { u8 pad[0x10]; u8 b10; u8 pad2[7]; };

/* parts of the global state at *gGameData used by the 0205xxxx option menus */
struct UnkGElem_w15 {
    u8 name[10];
    u8 pad[14];
};

struct UnkG_w15 {
    u8 pad0[0x10];
    UnkGElem_w15 arr[(0x1484 - 0x10) / 0x18];
    u8 pad1[0x1484 - 0x10 - ((0x1484 - 0x10) / 0x18) * 0x18];
    u8 sel;  /* 0x1484 */
};

struct UnkEnt_02052588 {
    s8 name[0x18];
};

struct UnkG_02052588 {
    u8 pad0[0x10];
    UnkEnt_02052588 ents[1];
};

/* w14: ARM9 hardware divider access (registers DSREG(0x04000280)..DSREG(0x040002ac)). */

#define W14_DIVCNT   (*(volatile u16 *)DSREG(0x04000280))
#define W14_NUMER32  (*(volatile u32 *)DSREG(0x04000290))
#define W14_NUMER64  (*(volatile u64 *)DSREG(0x04000290))
#define W14_DENOM64  (*(volatile u64 *)DSREG(0x04000298))
s64 dc_div_result(void); /* dreamcast/platform/fxmath.c */
#define W14_RESULT32 ((s32)dc_div_result())
#define W14_RESULT64 ((u64)dc_div_result())
#define W14_REM32    (*(volatile u32 *)DSREG(0x040002a8))
#define W14_DIV_BUSY 0x8000

static inline void HwDivWait_w14(void)
{
    while (W14_DIVCNT & W14_DIV_BUSY) {
    }
}

static inline void HwDiv32_w14(u32 n, u32 d)
{
    W14_DIVCNT = 0;
    W14_NUMER32 = n;
    W14_DENOM64 = d;
}

static inline void HwDiv64_w14(u64 n, u32 d)
{
    W14_DIVCNT = 1;
    W14_NUMER64 = n;
    W14_DENOM64 = d;
}

static inline s32 HwDivResult32_w14(void)
{
    HwDivWait_w14();
    return W14_RESULT32;
}

static inline u64 HwDivResult64_w14(void)
{
    HwDivWait_w14();
    return W14_RESULT64;
}

#pragma thumb on
void ScriptSaveData_FormatFriendKey(u64 v, char *buf)
{
    s32 pos = 15;
    s32 i;
    pos--;
    buf[14] = 0;
    for (i = 0; i < 12; i++) {
        if (v < 0x80000000ULL) {
            HwDiv32_w14((u32)v, 10);
            s32 q = HwDivResult32_w14();
            HwDivWait_w14();
            v = q;
        } else {
            HwDiv64_w14(v, 10);
            v = HwDivResult64_w14();
            HwDivWait_w14();
        }
        buf[--pos] = (char)(W14_REM32 + '0');
        if (pos == 5 || pos == 10)
            buf[--pos] = '-';
    }
}
#pragma thumb reset

/* 8-byte tagged value {data, type}; ScriptVariant_dtor is its destructor,
   ScriptVariant_Assign(dst, src) assigns it into a menu item slot */

#pragma thumb on
static inline void VarInit(ScriptVariant *v, s32 a, u8 b) {
    v->value = a;
    v->type = b;
    ((void (*)(UnkVal_02051b28, u8))ScriptValue_AddRef)(*(UnkVal_02051b28 *)&v->value, b);
}

static inline void Push(void *dst, s32 a, s32 b) {
    ScriptVariant v;
    v.value = a;
    v.type = b;
    ((void (*)(void *, ScriptVariant *))ScriptVariant_Assign)(dst, &v);
    ((void (*)(ScriptVariant *))ScriptVariant_dtor)(&v);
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
    g = (*(UnkG_02051b28 * *)&gGameData);
    idx = g->b1484;
    //E
    if (o->f10 > 1) {
        idx = fc[1];
    }
    switch (key) {
    case 0x0fd1d122: {
        u8 i;
        u8 *src = ((u8 *)&g->rec[(u8)idx].name);
        char buf[11] = {0};
        ScriptVariant v;
        for (i = 0; i < 10; i++) {
            buf[i] = src[i];
        }
        buf[10] = 0;
        VarInit(&v, ((s32 (*)(const char *, u32))VMRefString_CreateWithLength)(buf, 11) + 2, 5);
        ((void (*)(void *, ScriptVariant *))ScriptVariant_Assign)(o->f14, &v);
        ((void (*)(ScriptVariant *))ScriptVariant_dtor)(&v);
        break;
    }
    case 0xdec43f8c:
        ((void (*)(void *, s32))ScriptVariant_SetInt)(o->f14, g->rec[(u8)idx].rank);
        break;
    case 0xa8ac4896:
        ((void (*)(void *, s32))ScriptVariant_SetInt)(o->f14, g->rec[(u8)idx].badge);
        break;
    case 0xb78f91e3: PUSH(((s32 (*)(License *))License_GetSegaMiles)(&g->rec[(u8)idx]), 2)
    case 0xb028e0e6: PUSH(g->sub.b7, 3)
    case 0x7554139a: PUSH(g->sub.b6, 3)
    case 0xca39e798: PUSH(g->sub.b5, 2)
    case 0xafe61cb1: PUSH(g->sub.b4, 2)
    case 0xaeb47617: PUSH(g->sub.b8, 2)
    case 0xb2674a50: PUSH(g->sub.b9, 2)
    case 0xd52be8ab: PUSH(g->sub.ba, 2)
    case 0xaf89a055: PUSH(g->sub.bb, 2)
    case 0x6733e6e2: PUSH(g->sub.bc, 2)
    case 0xd984a039: PUSH(((s32 (*)(void *, s32))SaveData_IsRacerOwned)(g->sub.f5c, idx), 2)
    case 0xafc355ac: PUSH(((s32 (*)(void *, s32))SaveData_IsTrackOwned)(g->sub.f5c, idx), 2)
    case 0x336cf6b9: PUSH(((s32 (*)(void *, s32))SaveData_IsMusicOwned)(g->sub.f5c, idx), 2)
    case 0xc02e99d5: PUSH(SaveData_IsMissionUnlocked(g->sub.f5c, idx), 2)
    case 0xa03ab5b0: PUSH(((s32 (*)(void *, s32))SaveData_IsMissionPlayed)(g->sub.f5c, idx), 2)
    case 0x8e68e78e: PUSH(((s32 (*)(void *, s32))SaveData_IsMissionPassed)(g->sub.f5c, idx), 2)
    case 0xa2b267f6: PUSH(SaveData_AreAllMissionsPassed(g->sub.f5c), 2)
    case 0xe13115d8: PUSH(((s32 (*)(void *, s32))SaveData_GetMissionRank)(g->sub.f5c, idx), 2)
    case 0x02951981: PUSH(((s32 (*)(void *, s32))SaveData_GetCupRank)(g->sub.f5c, idx), 2)
    case 0x28ee4531: PUSH(((u32 (*)(void *))SaveData_GetTotalStars)(g->sub.f5c), 3)
    case 0x09c8d30a: PUSH(SaveData_IsCupUnlocked(g->sub.f5c, idx), 2)
    case 0x03c35d2f: PUSH(((s32 (*)(License *))License_GetRacePoints)(&g->rec[(u8)idx]), 3)
    case 0x3978ef1c:
        ((void (*)(void *, u32))ScriptVariant_SetUlong)(o->f14, g->sub.fb8);
        break;
    case 0x9868b7a0:
        ((void (*)(void *, u32))ScriptVariant_SetUlong)(o->f14, ((s32 (*)(License *))License_GetSegaMiles)(&g->rec[(u8)idx]));
        break;
    case 0x11468335:
        ((void (*)(void *, s32))ScriptVariant_SetInt)(o->f14, SaveData_GetPercentUnlocked(g->sub.f5c));
        break;
    case 0x201018f8: {
        u32 n = 0;
        u32 i;
        for (i = 0; i < 50; i++) {
            if (SaveData_IsChallengeUnlocked((*(UnkG_02051b28 * *)&gGameData)->sub.f5c, i)) {
                n++;
            }
        }
        ((void (*)(void *, u32))ScriptVariant_SetUlong)(o->f14, n * 100 / 50);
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
        ((void (*)(void *, u32))ScriptVariant_SetUlong)(o->f14, n * 100 / 240);
        break;
    }
    case 0x88b24970: {
        u32 n = 0;
        u8 i;
        for (i = 0; i < 24; i++) {
            if (((BOOL (*)(void *, u32))SaveData_IsTimeTrialCompleted)((*(UnkG_02051b28 * *)&gGameData)->sub.f5c, i)) {
                n++;
            }
        }
        ((void (*)(void *, u32))ScriptVariant_SetUlong)(o->f14, n * 100 / 24);
        break;
    }
    case 0xc65d4b36:
        ((void (*)(void *, u32))ScriptVariant_SetUlong)(o->f14, ((u32 (*)(void *))SaveData_GetTotalStars)(g->sub.f5c) * 100 / 550);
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
        ((void (*)(void *, s32))ScriptVariant_SetInt)(o->f14, best);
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
        ((void (*)(void *, s32))ScriptVariant_SetInt)(o->f14, best);
        break;
    }
    case 0xd67341cc:
        ((void (*)(void *, s32))ScriptVariant_SetInt)(o->f14, g->sub.f114);
        break;
    case 0x200ae947:
        ((void (*)(void *, s32))ScriptVariant_SetInt)(o->f14, g->sub.f116);
        break;
    case 0x70fe1297:
        ((void (*)(void *, s32))ScriptVariant_SetInt)(o->f14, g->sub.f118);
        break;
    case 0x8edc85b1:
        ((void (*)(void *, s32))ScriptVariant_SetInt)(o->f14, g->sub.f11a);
        break;
    case 0x8c1d9532:
        ((void (*)(void *, s32))ScriptVariant_SetInt)(o->f14, g->sub.f122);
        break;
    case 0x7e47c53b:
        ((void (*)(void *, s32))ScriptVariant_SetInt)(o->f14, g->sub.f124);
        break;
    case 0xd551d000:
        ((void (*)(void *, s32))ScriptVariant_SetInt)(o->f14, g->sub.f126);
        break;
    case 0x86c3bba0:
        ((void (*)(void *, s32))ScriptVariant_SetInt)(o->f14, g->sub.f128);
        break;
    case 0xc80129c0:
        ((void (*)(void *, u32))ScriptVariant_SetUlong)(o->f14, g->sub.f12c / 10);
        break;
    case 0x680dc3aa:
        ((void (*)(void *, float))ScriptVariant_SetFloat)(o->f14, (float)g->sub.f130 / 60.0f);
        break;
    case 0x7cd894a1:
        ((void (*)(void *, s32))ScriptVariant_SetInt)(o->f14, 0);
        break;
    case 0x4439b616:
        ((void (*)(void *, float))ScriptVariant_SetFloat)(o->f14, (float)g->sub.f132 / 60.0f);
        break;
    case 0x76000977:
        ((void (*)(void *, float))ScriptVariant_SetFloat)(o->f14, (float)g->sub.f134 / 60.0f);
        break;
    case 0xa0f235a2:
        ((void (*)(void *, u32))ScriptVariant_SetUlong)(o->f14, g->sub.f138);
        break;
    case 0xbeb39b61:
        ((void (*)(void *, u32))ScriptVariant_SetUlong)(o->f14, g->sub.f13c);
        break;
    case 0xa29b2c24:
        ((void (*)(void *, u32))ScriptVariant_SetUlong)(o->f14, g->sub.f140);
        break;
    case 0x682ef2b1:
        ((void (*)(void *, u32))ScriptVariant_SetUlong)(o->f14, g->sub.f144);
        break;
    case 0xfa46f766:
        ((void (*)(void *, u32))ScriptVariant_SetUlong)(o->f14, g->sub.f148);
        break;
    case 0x18976318:
        ((void (*)(void *, s32))ScriptVariant_SetInt)(o->f14, SaveData_IsChallengeUnlocked(g->sub.f5c, idx));
        break;
    }
}

void Script_SetLicenseName(void *unused, UnkReq_02052588 *o)
{
    s8 *src;
    u8 i;
    UnkEnt_02052588 *e;
    src = (s8 *)o->fc[0];
    e = &((UnkG_02052588 *)(*(u8 * *)&gGameData))->ents[(*(u8 * *)&gGameData)[0x1484]];
    if (src != 0) {
        for (i = 0; i < 10; i++)
            e->name[i] = src[i];
        NetSession_SetLocalNameFromChars((u8 *)NetManager_GetSession((*(void * *)data_027e018c)), (const u8 *)&((UnkG_02052588 *)(*(u8 * *)&gGameData))->ents[(*(u8 * *)&gGameData)[0x1484]]);
    }
}

void Script_SetLicenseBadge(s32 p0, u8 *p1) {
    *(u8 *)((u8 *)(*(u32 *)((u8 *)&gGameData) + (*(u8 *)((u8 *)*(u32 *)((u8 *)&gGameData) + 0x1484) * 0x18)) + 0x1b) = *(u32 *)*(u32 *)((u8 *)p1 + 0xc);
}

void Script_SetSegaMiles(s32 p0, u8 *p1) {
    License_SetSegaMiles((u8 *)((*(u32 *)((u8 *)&gGameData) + 0x10) + (*(u8 *)((u8 *)*(u32 *)((u8 *)&gGameData) + 0x1484) * 0x18)), *(u32 *)*(u32 *)((u8 *)p1 + 0xc));
}

void Script_SetMissionUnlocked(s32 p0, u8 *p1) {
    ((s32 (*)())SaveData_SetMissionUnlocked)((*(u32 *)((u8 *)&gGameData) + 0x174), *(u32 *)*(u32 *)((u8 *)p1 + 0xc), *(u32 *)((u8 *)&gGameData));
}

void Script_UnlockChallenge(s32 p0, u8 *p1) {
    ((s32 (*)())SaveData_UnlockChallenge)((*(u32 *)((u8 *)&gGameData) + 0x174), *(u32 *)*(u32 *)((u8 *)p1 + 0xc), *(u32 *)((u8 *)&gGameData));
}

void Script_SetRacerOwned(s32 p0, u8 *p1) {
    ((s32 (*)())SaveData_SetRacerOwned)((*(u32 *)((u8 *)&gGameData) + 0x174), *(u32 *)*(u32 *)((u8 *)p1 + 0xc), *(u32 *)((u8 *)&gGameData));
}

void Script_SetTrackOwned(s32 p0, u8 *p1) {
    ((s32 (*)())SaveData_SetTrackOwned)((*(u32 *)((u8 *)&gGameData) + 0x174), *(u32 *)*(u32 *)((u8 *)p1 + 0xc), *(u32 *)((u8 *)&gGameData));
}

void Script_SetMusicOwned(s32 p0, u8 *p1) {
    ((s32 (*)())SaveData_SetMusicOwned)((*(u32 *)((u8 *)&gGameData) + 0x174), *(u32 *)*(u32 *)((u8 *)p1 + 0xc), *(u32 *)((u8 *)&gGameData));
}

void Script_SetMissionPlayed(s32 p0, u8 *p1) {
    ((s32 (*)())SaveData_SetMissionPlayed)((*(u32 *)((u8 *)&gGameData) + 0x174), *(u32 *)*(u32 *)((u8 *)p1 + 0xc), *(u32 *)((u8 *)&gGameData));
}

void Script_SetMissionPassed(s32 p0, u8 *p1) {
    ((s32 (*)())SaveData_SetMissionPassed)((*(u32 *)((u8 *)&gGameData) + 0x174), *(u32 *)*(u32 *)((u8 *)p1 + 0xc), *(u32 *)((u8 *)&gGameData));
}

void Script_unk_020526ec(void) {
}

/* keeps the save address computed before o->fc is loaded */
#pragma opt_common_subs off

void Script_SetMissionRank(void *unused, UnkReq_020526f0 *o)
{
    SaveData_SetMissionRank((SaveData *)((*(u8 * *)&gGameData) + 0x174), o->fc->idx, (u8)o->fc->val);
}

#pragma opt_common_subs reset

void Script_PreviewFxVolume(s32 p0, u8 *p1) {
    *(u8 *)((u8 *)*(u32 *)((u8 *)&gGameData) + 0x11f) = *(u32 *)*(u32 *)((u8 *)p1 + 0xc);
}

void Script_PreviewMusicVolume(s32 p0, u8 *p1) {
    *(u8 *)((u8 *)*(u32 *)((u8 *)&gGameData) + 0x11e) = *(u32 *)*(u32 *)((u8 *)p1 + 0xc);
}

void Script_SetFxVolume(void *unused, UnkReq_02052740 *o)
{
    u8 v = o->fc[0];
    if (v != (*(u8 * *)&gGameData)[0x11f]) {
        (*(u8 * *)&gGameData)[0x11f] = v;
        GameData_SetLicenseDataDirty((*(u8 * *)&gGameData));
    }
}

void Script_SetMusicVolume(void *unused, UnkReq_02052768 *o)
{
    u8 v = o->fc[0];
    if (v != (*(u8 * *)&gGameData)[0x11e]) {
        (*(u8 * *)&gGameData)[0x11e] = v;
        GameData_SetLicenseDataDirty((*(u8 * *)&gGameData));
    }
}

void Script_SetControlMethod(void *unused, UnkReq_02052790 *o)
{
    u8 v = o->fc[0];
    if (v != (*(u8 * *)&gGameData)[0x11d]) {
        (*(u8 * *)&gGameData)[0x11d] = v;
        GameData_SetLicenseDataDirty((*(u8 * *)&gGameData));
    }
}

void Script_SetRumble(s32 p0, u8 *p1) {
    s32 v0 = 1;
    if (*(u32 *)*(u32 *)((u8 *)p1 + 0xc) == 0) {
        v0 = 0;
    }
    s32 t1 = *(u32 *)((u8 *)&gGameData);
    s32 t2 = *(u8 *)((u8 *)*(u32 *)((u8 *)&gGameData) + 0x11c);
    if (v0 != t2) {
        *(u8 *)((u8 *)t1 + 0x11c) = v0;
        ((s32 (*)())GameData_SetLicenseDataDirty)(*(u32 *)((u8 *)&gGameData), ((u8 *)&gGameData), t2, t1);
    }
}

void Script_SetRacerCount(void *unused, UnkReq_020527e4 *o)
{
    u8 v = o->fc[0];
    if (v != (*(u8 * *)&gGameData)[0x120]) {
        (*(u8 * *)&gGameData)[0x120] = v;
        GameData_SetLicenseDataDirty((*(u8 * *)&gGameData));
    }
}

void Script_SetLapCount(void *unused, UnkReq_0205280c *o)
{
    u8 v = o->fc[0];
    if (v != (*(u8 * *)&gGameData)[0x121]) {
        (*(u8 * *)&gGameData)[0x121] = v;
        GameData_SetLicenseDataDirty((*(u8 * *)&gGameData));
    }
}

void Script_SetAiDifficulty(void *unused, UnkReq_02052834 *o)
{
    u8 v = o->fc[0];
    if (v != (*(u8 * *)&gGameData)[0x122]) {
        (*(u8 * *)&gGameData)[0x122] = v;
        GameData_SetLicenseDataDirty((*(u8 * *)&gGameData));
    }
}

void Script_SetPickupsEnabled(s32 p0, u8 *p1) {
    u8 v = **(u32 **)(p1 + 0xc);
    if (v != (*(u8 * *)&gGameData)[0x123]) {
        (*(u8 * *)&gGameData)[0x123] = v;
        GameData_SetLicenseDataDirty((*(u8 * *)&gGameData));
    }
}

void Script_SetTrapsEnabled(s32 p0, u8 *p1) {
    u8 v = **(u32 **)(p1 + 0xc);
    if (v != (*(u8 * *)&gGameData)[0x124]) {
        (*(u8 * *)&gGameData)[0x124] = v;
        GameData_SetLicenseDataDirty((*(u8 * *)&gGameData));
    }
}

static inline License *Ent_020528ac(void) {
    return (License *)((*(u8 * *)&gGameData) + 0x10) + (*(u8 * *)&gGameData)[0x1484];
}

static inline void Give_020528ac(u32 v) {
    License_AddSegaMiles((u8 *)Ent_020528ac(), v);
    License_AddRacePoints(Ent_020528ac(), v);
}

void Script_ApplyCheat(void *unused, UnkReq_020528ac *req) {
    switch (req->vals[0]) {
    case 0:
        GameData_UnlockEverything((GameData *)(*(u8 * *)&gGameData));
        break;
    case 1:
        GameData_UnlockAllMusic((GameData *)(*(u8 * *)&gGameData));
        break;
    case 2:
        GameData_UnlockAllTracks((GameData *)(*(u8 * *)&gGameData));
        break;
    case 3:
        GameData_UnlockAllRacers((*(u8 * *)&gGameData));
        break;
    case 4:
        GameData_UnlockAllMissions((*(u8 * *)&gGameData));
        break;
    case 5:
        GameData_UnlockAllCups((*(u8 * *)&gGameData));
        break;
    case 6:
        GameData_SetCheatSegaMiles((s32)(*(u8 * *)&gGameData));
        break;
    case 7:
        GameData_UnlockAllChallenges((GameData *)(*(u8 * *)&gGameData));
        break;
    case 8:
        gDebugForcedPickup = 0x12;
        break;
    case 9:
        Give_020528ac(0x3a980);
        break;
    case 10:
        Give_020528ac(0x77a10);
        break;
    case 11:
        Give_020528ac(0xf1b30);
        break;
    case 12:
        Give_020528ac(0x1e5d70);
        break;
    case 13:
        Give_020528ac(0x3ce1f0);
        break;
    case 14:
        Give_020528ac(0x79eaf0);
        break;
    }
}

void Script_SetCupUnlocked(s32 p0, u8 *p1) {
    ((s32 (*)())SaveData_SetCupUnlocked)((*(u32 *)((u8 *)&gGameData) + 0x174), *(u32 *)*(u32 *)((u8 *)p1 + 0xc), *(u32 *)((u8 *)&gGameData));
}

#pragma thumb reset

/* menu/option callback argument (2nd param of the 0205xxxx callbacks) */

#pragma thumb on

void Script_SetCupBonusAwarded(s32 p0, UnkStruct_w15arg *p1) {
    s32 v;
    if (p1->mode == 1) {
        SaveData_SetCupBonusAwarded((*(u8 * *)&gGameData) + 0x174, p1->val[0], 1);
        return;
    }
    v = 1;
    if (p1->val[1] == 0) {
        v = 0;
    }
    SaveData_SetCupBonusAwarded((*(u8 * *)&gGameData) + 0x174, (*(volatile s32 **)((u8 *)p1 + 0xc))[0], v);
}

void Script_AddSegaMiles(s32 p0, u8 *p1) {
    License_AddSegaMiles((u8 *)((*(u32 *)((u8 *)&gGameData) + 0x10) + (*(u8 *)((u8 *)*(u32 *)((u8 *)&gGameData) + 0x1484) * 0x18)), *(u32 *)*(u32 *)((u8 *)p1 + 0xc));
}

void Script_AddRacePoints(s32 p0, u8 *p1) {
    ((s32 (*)())License_AddRacePoints)(((*(u32 *)((u8 *)&gGameData) + 0x10) + (0x18 * *(u8 *)((u8 *)*(u32 *)((u8 *)&gGameData) + 0x1484))), *(u32 *)*(u32 *)((u8 *)p1 + 0xc), (0x18 * *(u8 *)((u8 *)*(u32 *)((u8 *)&gGameData) + 0x1484)), (*(u32 *)((u8 *)&gGameData) + 0x10));
    SaveData_UnlockRankChallenges((void *)(*(u32 *)((u8 *)&gGameData) + 0x174), *(u32 *)((u8 *)(*(u32 *)((u8 *)&gGameData) + (0x18 * *(u8 *)((u8 *)*(u32 *)((u8 *)&gGameData) + 0x1484))) + 0x24));
}

void Script_GetNextNewChallenge(s32 p0, s32 p1) {
    s32 t0 = SaveData_GetNextNewChallenge();
    ScriptVariant_SetInt(((u8 *)p1 + 0x14), t0);
}

void Script_SetChallengeNew(void *self, UnkStruct_02052b4c *c)
{
    BOOL v = c->args[1] != 0;
    SaveData_SetChallengeNew((*(s32 **)((u8 *)c + 0xc))[0], v);
}
#pragma thumb reset

/* menu/option callback argument (2nd param of the 0205xxxx callbacks) */

#pragma thumb on

void Script_GetCurrentRankMiles(s32 p0, UnkStruct_w15arg *p1) {
    s32 x;
    s32 i;
    x = p1->val[0];
    for (i = 0; i < 7; i++) {
        if (x < ((s32 (*)(s32))License_GetRankMiles)(i)) {
            s32 j = i - 1;
            if (j < 0) {
                j = 0;
            }
            ScriptVariant_SetInt(p1->f14, ((s32 (*)(s32))License_GetRankMiles)(j));
            return;
        }
    }
    ScriptVariant_SetInt(p1->f14, 0);
}

#pragma thumb reset

/* menu/option callback argument (2nd param of the 0205xxxx callbacks) */

#pragma thumb on

void Script_GetNextRankMiles(s32 p0, UnkStruct_w15arg *p1) {
    s32 x;
    s32 i;
    x = p1->val[0];
    for (i = 0; i < 7; i++) {
        if (x < ((s32 (*)(s32))License_GetRankMiles)(i)) {
            ScriptVariant_SetInt(p1->f14, ((s32 (*)(s32))License_GetRankMiles)(i));
            return;
        }
    }
    ScriptVariant_SetInt(p1->f14, ((s32 (*)(s32))License_GetRankMiles)(6));
}

#pragma thumb reset

/* 8-byte tagged value {data, type}; ScriptVariant_dtor is its destructor,
   ScriptVariant_Assign(dst, src) assigns it into a menu item slot */

#pragma thumb on
static inline void VarInit_Script_GetOwnerInfo(ScriptVariant *v, s32 a, u8 b) {
    v->value = a;
    v->type = b;
    ((void (*)(UnkVal_02052be4, u8))ScriptValue_AddRef)(*(UnkVal_02052be4 *)&v->value, b);
}

void Script_GetOwnerInfo(void *unused, UnkArg_02052be4 *arg)
{
    OSOwnerInfo info;
    u32 key = arg->pkt->f0;
    OS_GetOwnerInfo(&info);
    switch (key) {
    case 0x003f4d34: {
        ScriptVariant v;
        VarInit_Script_GetOwnerInfo(&v, ((s32 (*)(const char *))VMRefString_Create)(data_02108850) + 2, 5);
        ScriptVariant_Assign(arg->f14, (u8 *)&v);
        ScriptVariant_dtor((s32)&v);
        break;
    }
    case 0xe77a2233: {
        char buf[27] = {0};
        ScriptVariant v;
        s32 len = info.commentLength;
        u8 i;
        for (i = 0; i < len; i++) {
            buf[i] = info.comment[i];
        }
        buf[len] = 0;
        VarInit_Script_GetOwnerInfo(&v, (s32)VMRefString_CreateWithLength(buf, len) + 2, 5);
        ScriptVariant_Assign(arg->f14, (u8 *)&v);
        ScriptVariant_dtor((s32)&v);
        break;
    }
    case 0x19632475: {
        ScriptVariant v;
        v.value = info.favoriteColor;
        v.type = 2;
        ScriptVariant_Assign(arg->f14, (u8 *)&v);
        ScriptVariant_dtor((s32)&v);
        break;
    }
    case 0xd0d1dd8f: {
        ScriptVariant v;
        v.value = info.language;
        v.type = 2;
        ScriptVariant_Assign(arg->f14, (u8 *)&v);
        ScriptVariant_dtor((s32)&v);
        break;
    }
    }
}
#pragma thumb reset

/* menu/option callback argument (2nd param of the 0205xxxx callbacks) */

#pragma thumb on

void Script_SetSleepDisabled(s32 p0, UnkStruct_w15arg *p1) {
    (*(u8 * *)&gPad)[0x50] = p1->val[0] ? TRUE : FALSE;
}

#pragma thumb reset

/* menu/option callback argument (2nd param of the 0205xxxx callbacks) */

#pragma thumb on

void Script_IsLicenseUsed(s32 p0, UnkStruct_w15arg *p1) {
    u8 idx = p1->val[0];
    if (((UnkStruct_02052d0c *)gGameData)[idx].b10) {
        ScriptVariant_SetInt(p1->f14, 1);
    } else {
        ScriptVariant_SetInt(p1->f14, 0);
    }
}

#pragma thumb reset

/* menu/option callback argument (2nd param of the 0205xxxx callbacks) */

/* 8-byte tagged value {data, type}; ScriptVariant_dtor is its destructor,
   ScriptVariant_Assign(dst, src) assigns it into a menu item slot */

#pragma thumb on

void Script_GetLicenseName(s32 p0, UnkStruct_w15arg *p1) {
    u8 i;
    u8 *src = (*(UnkStruct_02052d44 * *)&gGameData)->arr[(u8)p1->val[0]].name;
    u8 buf[11] = {0};
    ScriptVariant t;
    s32 a;
    for (i = 0; i < 10; i++) {
        buf[i] = src[i];
    }
    buf[10] = 0;
    a = (s32)(VMRefString_CreateWithLength(buf, 11) + 2);
    (*(H2d44 *)&t.value).v = a;
    t.type = 5;
    ((void (*)(H2d44, s32))ScriptValue_AddRef)((*(H2d44 *)&t.value), 5);
    ScriptVariant_Assign(p1->f14, (u8 *)&t);
    ScriptVariant_dtor((s32)&t);
}

void Script_InitLicense(s32 p0, u8 *p1) {
    GameData_InitLicense((GameData *)*(u32 *)((u8 *)&gGameData), *(u32 *)*(u32 *)((u8 *)p1 + 0xc));
}

void Script_DeleteLicense(s32 p0, u8 *p1) {
    s32 t0 = *(u32 *)*(u32 *)((u8 *)p1 + 0xc);
    if ((u32)t0 < (u32)3) {
        License_Delete((u8 *)(*(u32 *)((u8 *)&gGameData) + 0x10), t0);
    }
}

void Script_GetCurrentLicense(s32 p0, s32 p1) {
    ScriptVariant_SetInt(((u8 *)p1 + 0x14), *(u8 *)((u8 *)*(u32 *)((u8 *)&gGameData) + 0x1484));
}

#pragma thumb reset

/* menu/option callback argument (2nd param of the 0205xxxx callbacks) */

#pragma thumb on

void Script_SetCurrentLicense(s32 p0, UnkStruct_w15arg *p1) {
    UnkG_w15 *g;
    (*(UnkG_w15 * *)&gGameData)->sel = p1->val[0];
    g = (*(UnkG_w15 * *)&gGameData);
    NetSession_SetLocalNameFromChars((u8 *)NetManager_GetSession((*(void * *)data_027e018c)), (const u8 *)&g->arr[g->sel]);
    ScriptVariant_SetInt(p1->f14, 0);
}

void Script_IsLicenseSavePending(s32 p0, s32 p1) {
    s32 t0 = GameData_IsLicenseSavePending(*(u32 *)((u8 *)&gGameData));
    ScriptVariant_SetInt(((u8 *)p1 + 0x14), t0);
}

void Script_IsWfcDataDirty(s32 p0, s32 p1) {
    s32 t0 = GameData_IsWfcDataDirty(*(u32 *)((u8 *)&gGameData));
    ScriptVariant_SetInt(((u8 *)p1 + 0x14), t0);
}

void Script_ClearLicenseSavePending(s32 p0, s32 p1) {
    s32 t0 = ((s32 (*)())GameData_ClearLicenseSavePending)(*(u32 *)((u8 *)&gGameData));
    ScriptVariant_SetInt(((u8 *)p1 + 0x14), t0);
}

void Script_ClearWfcDataDirty(s32 p0, s32 p1) {
    s32 t0 = ((s32 (*)())GameData_ClearWfcDataDirty)(*(u32 *)((u8 *)&gGameData));
    ScriptVariant_SetInt(((u8 *)p1 + 0x14), t0);
}

#pragma thumb reset

/* menu/option callback argument (2nd param of the 0205xxxx callbacks) */

/* 8-byte tagged value {data, type}; ScriptVariant_dtor is its destructor,
   ScriptVariant_Assign(dst, src) assigns it into a menu item slot */

#pragma thumb on

void Script_SaveLicense(s32 p0, UnkStruct_w15arg *p1) {
    if (GameData_SaveLicenses(gGameData)) {
        ScriptVariant t;
        t.value = 1;
        t.type = 2;
        ScriptVariant_Assign(p1->f14, (u8 *)&t);
        ScriptVariant_dtor((s32)&t);
    } else {
        ScriptVariant t;
        t.value = 0;
        t.type = 2;
        ScriptVariant_Assign(p1->f14, (u8 *)&t);
        ScriptVariant_dtor((s32)&t);
    }
}

#pragma thumb reset

/* menu/option callback argument (2nd param of the 0205xxxx callbacks) */

/* 8-byte tagged value {data, type}; ScriptVariant_dtor is its destructor,
   ScriptVariant_Assign(dst, src) assigns it into a menu item slot */

#pragma thumb on

void Script_LoadLicense(s32 p0, UnkStruct_w15arg *p1) {
    if (GameData_LoadLicenses(gGameData)) {
        ScriptVariant t;
        UnkG_w15 *g = (UnkG_w15 *)gGameData;
        NetSession_SetLocalNameFromChars((u8 *)NetManager_GetSession((*(void * *)data_027e018c)), (const u8 *)&g->arr[g->sel]);
        t.value = 1;
        t.type = 2;
        ScriptVariant_Assign(p1->f14, (u8 *)&t);
        ScriptVariant_dtor((s32)&t);
    } else {
        ScriptVariant t;
        t.value = 0;
        t.type = 2;
        ScriptVariant_Assign(p1->f14, (u8 *)&t);
        ScriptVariant_dtor((s32)&t);
    }
}

#pragma thumb reset

/* menu/option callback argument (2nd param of the 0205xxxx callbacks) */

/* 8-byte tagged value {data, type}; ScriptVariant_dtor is its destructor,
   ScriptVariant_Assign(dst, src) assigns it into a menu item slot */

#pragma thumb on

void Script_SaveGameData(s32 p0, UnkStruct_w15arg *p1) {
    if (GameData_SaveLicenseData((UnkStruct_Save *)gGameData)) {
        ScriptVariant t;
        t.value = 1;
        t.type = 2;
        ScriptVariant_Assign(p1->f14, (u8 *)&t);
        ScriptVariant_dtor((s32)&t);
    } else {
        ScriptVariant t;
        t.value = 0;
        t.type = 2;
        ScriptVariant_Assign(p1->f14, (u8 *)&t);
        ScriptVariant_dtor((s32)&t);
    }
}

#pragma thumb reset

/* menu/option callback argument (2nd param of the 0205xxxx callbacks) */

/* 8-byte tagged value {data, type}; ScriptVariant_dtor is its destructor,
   ScriptVariant_Assign(dst, src) assigns it into a menu item slot */

#pragma thumb on

void Script_LoadGameData(s32 p0, UnkStruct_w15arg *p1) {
    if (GameData_LoadLicenseData(gGameData)) {
        ScriptVariant t;
        UnkG_w15 *g = (UnkG_w15 *)gGameData;
        NetSession_SetLocalNameFromChars((u8 *)NetManager_GetSession((*(void * *)data_027e018c)), (const u8 *)&g->arr[g->sel]);
        t.value = 1;
        t.type = 2;
        ScriptVariant_Assign(p1->f14, (u8 *)&t);
        ScriptVariant_dtor((s32)&t);
    } else {
        ScriptVariant t;
        t.value = 0;
        t.type = 2;
        ScriptVariant_Assign(p1->f14, (u8 *)&t);
        ScriptVariant_dtor((s32)&t);
    }
}

#pragma thumb reset

/* menu/option callback argument (2nd param of the 0205xxxx callbacks) */

/* 8-byte tagged value {data, type}; ScriptVariant_dtor is its destructor,
   ScriptVariant_Assign(dst, src) assigns it into a menu item slot */

#pragma thumb on

void Script_UpdateSave(s32 p0, UnkStruct_w15arg *p1) {
    if (SaveCard_UpdateSave(gSaveCard)) {
        ScriptVariant t;
        t.value = 1;
        t.type = 2;
        ScriptVariant_Assign(p1->f14, (u8 *)&t);
        ScriptVariant_dtor((s32)&t);
    } else {
        ScriptVariant t;
        t.value = 0;
        t.type = 2;
        ScriptVariant_Assign(p1->f14, (u8 *)&t);
        ScriptVariant_dtor((s32)&t);
    }
}

#pragma thumb reset

/* menu/option callback argument (2nd param of the 0205xxxx callbacks) */

/* 8-byte tagged value {data, type}; ScriptVariant_dtor is its destructor,
   ScriptVariant_Assign(dst, src) assigns it into a menu item slot */

#pragma thumb on

void Script_UpdateLoad(s32 p0, UnkStruct_w15arg *p1) {
    if (SaveCard_UpdateLoad((UnkStruct_020067c8 *)gSaveCard)) {
        ScriptVariant t;
        t.value = 1;
        t.type = 2;
        ScriptVariant_Assign(p1->f14, (u8 *)&t);
        ScriptVariant_dtor((s32)&t);
    } else {
        ScriptVariant t;
        t.value = 0;
        t.type = 2;
        ScriptVariant_Assign(p1->f14, (u8 *)&t);
        ScriptVariant_dtor((s32)&t);
    }
}

#pragma thumb reset

/* menu/option callback argument (2nd param of the 0205xxxx callbacks) */

/* 8-byte tagged value {data, type}; ScriptVariant_dtor is its destructor,
   ScriptVariant_Assign(dst, src) assigns it into a menu item slot */

#pragma thumb on

void Script_GetSaveResult(s32 p0, UnkStruct_w15arg *p1) {
    ScriptVariant t;
    t.value = *(*(s32 * *)&gGameData);
    t.type = 2;
    ScriptVariant_Assign(p1->f14, (u8 *)&t);
    ScriptVariant_dtor((s32)&t);
}

void Script_FormatSave(void) {
    s32 t0 = GameData_FormatSave((GameData *)*(u32 *)((u8 *)&gGameData));
    *(u32 *)*(u32 *)((u8 *)&gGameData) = t0;
}

#pragma thumb reset

/* menu/option callback argument (2nd param of the 0205xxxx callbacks) */

/* 8-byte tagged value {data, type}; ScriptVariant_dtor is its destructor,
   ScriptVariant_Assign(dst, src) assigns it into a menu item slot */

#pragma thumb on

void Script_HasSaveCardError(s32 p0, UnkStruct_w15arg *p1) {
    if (SaveCard_HasError((s32)gSaveCard)) {
        ScriptVariant t;
        t.value = 1;
        t.type = 2;
        ScriptVariant_Assign(p1->f14, (u8 *)&t);
        ScriptVariant_dtor((s32)&t);
    } else {
        ScriptVariant t;
        t.value = 0;
        t.type = 2;
        ScriptVariant_Assign(p1->f14, (u8 *)&t);
        ScriptVariant_dtor((s32)&t);
    }
}

#pragma thumb reset

/* menu/option callback argument (2nd param of the 0205xxxx callbacks) */

/* 8-byte tagged value {data, type}; ScriptVariant_dtor is its destructor,
   ScriptVariant_Assign(dst, src) assigns it into a menu item slot */

#pragma thumb on

void Script_IsSaveCardCorrupt(s32 p0, UnkStruct_w15arg *p1) {
    if (SaveCard_IsCorrupt((s32)gSaveCard)) {
        ScriptVariant t;
        t.value = 1;
        t.type = 2;
        ScriptVariant_Assign(p1->f14, (u8 *)&t);
        ScriptVariant_dtor((s32)&t);
    } else {
        ScriptVariant t;
        t.value = 0;
        t.type = 2;
        ScriptVariant_Assign(p1->f14, (u8 *)&t);
        ScriptVariant_dtor((s32)&t);
    }
}

#pragma thumb reset

/* menu/option callback argument (2nd param of the 0205xxxx callbacks) */

/* 8-byte tagged value {data, type}; ScriptVariant_dtor is its destructor,
   ScriptVariant_Assign(dst, src) assigns it into a menu item slot */

#pragma thumb on

void Script_IsSaveCardBusy(s32 p0, UnkStruct_w15arg *p1) {
    if (((BOOL (*)(void *))SaveCard_IsBusy)(gSaveCard)) {
        ScriptVariant t;
        t.value = 1;
        t.type = 2;
        ScriptVariant_Assign(p1->f14, (u8 *)&t);
        ScriptVariant_dtor((s32)&t);
    } else {
        ScriptVariant t;
        t.value = 0;
        t.type = 2;
        ScriptVariant_Assign(p1->f14, (u8 *)&t);
        ScriptVariant_dtor((s32)&t);
    }
}

void Script_GetGhostTrack(s32 p0, s32 p1) {
    ScriptVariant_SetInt(((u8 *)p1 + 0x14), *(u8 *)((u8 *)*(u32 *)((u8 *)&gGameData) + 0x1485));
}

void Script_SetGhostTrack(s32 p0, u8 *p1) {
    *(u8 *)((u8 *)*(u32 *)((u8 *)&gGameData) + 0x1485) = *(u32 *)*(u32 *)((u8 *)p1 + 0xc);
    ScriptVariant_SetInt(((u8 *)p1 + 0x14), 0);
}

void Script_ClearBestLap(s32 p0, u8 *p1) {
    s32 t0 = *(u32 *)*(u32 *)((u8 *)p1 + 0xc);
    if (t0 < 0x18) {
        TrackTimes_ClearBestLap((*(u32 *)((u8 *)&gGameData) + 0x58), ((u32)(t0 << 0x18) >> 0x18));
    }
    ScriptVariant_SetInt(((u8 *)p1 + 0x14), 0);
}

void Script_HasBestLap(s32 p0, u8 *p1) {
    s32 t0 = *(u32 *)*(u32 *)((u8 *)p1 + 0xc);
    if (t0 < 0x18) {
        s32 t1 = *(u32 *)((u8 *)&gGameData);
        if (*(u8 *)((*(u32 *)((u8 *)&gGameData) + (t0 << 2)) + 0x5a) != 0) {
            ((s32 (*)())ScriptVariant_SetInt)(((u8 *)p1 + 0x14), 1, t1, t0);
            return;
        }
    }
    ((s32 (*)())ScriptVariant_SetInt)(((u8 *)p1 + 0x14), 0);
}

void Script_unk_020532d8(void) {
}

#pragma thumb reset

/* menu/option callback argument (2nd param of the 0205xxxx callbacks) */

/* 8-byte tagged value {data, type}; ScriptVariant_dtor is its destructor,
   ScriptVariant_Assign(dst, src) assigns it into a menu item slot */

#pragma thumb on

void Script_GetBestLapCharacter(s32 p0, UnkStruct_w15arg *p1) {
    s32 idx = p1->val[0];
    if (idx < 0x18) {
        UnkE_020532dc *e = &(*(UnkG_020532dc * *)&gGameData)->tab[idx];
        if (e->b2) {
            ScriptVariant t;
            t.value = e->b3;
            t.type = 2;
            ScriptVariant_Assign(p1->f14, (u8 *)&t);
            ScriptVariant_dtor((s32)&t);
            return;
        }
    }
    ScriptVariant_SetInt(p1->f14, 0);
}

void Script_GetBestLap(s32 p0, u8 *p1) {
    s32 t0 = TrackTimes_GetBestLap((TrackRecord *)(*(u32 *)((u8 *)&gGameData) + 0x58), ((u32)(*(u32 *)*(u32 *)((u8 *)p1 + 0xc) << 0x18) >> 0x18));
    ScriptVariant_SetInt(((u8 *)p1 + 0x14), t0);
}

#pragma thumb reset

/* menu/option callback argument (2nd param of the 0205xxxx callbacks) */

/* 8-byte tagged value {data, type}; ScriptVariant_dtor is its destructor,
   ScriptVariant_Assign(dst, src) assigns it into a menu item slot */

#pragma thumb on

void Script_GetBestLapLicense(s32 p0, UnkStruct_w15arg *p1) {
    s32 idx = p1->val[0];
    if (idx < 0x18) {
        ScriptVariant t;
        t.value = (*(UnkG_func_02053350 * *)&gGameData)->tab[idx].b2;
        t.type = 2;
        ScriptVariant_Assign(p1->f14, (u8 *)&t);
        ScriptVariant_dtor((s32)&t);
        return;
    }
    ScriptVariant_SetInt(p1->f14, 0);
}

void Script_GetBestTotal(s32 p0, u8 *p1) {
    s32 t0 = TrackTimes_GetBestTotal((TrackTimes *)(*(u32 *)((u8 *)&gGameData) + 0x58), ((u32)(*(u32 *)*(u32 *)((u8 *)p1 + 0xc) << 0x18) >> 0x18));
    ScriptVariant_SetInt(((u8 *)p1 + 0x14), t0);
}

#pragma thumb reset

/* menu/option callback argument (2nd param of the 0205xxxx callbacks) */

/* 8-byte tagged value {data, type}; ScriptVariant_dtor is its destructor,
   ScriptVariant_Assign(dst, src) assigns it into a menu item slot */

#pragma thumb on

void Script_GetBestTotalLicense(s32 p0, UnkStruct_w15arg *p1) {
    s32 idx = p1->val[0];
    if (idx < 0x18) {
        ScriptVariant t;
        t.value = (*(UnkG_func_020533c0 * *)&gGameData)->tab[idx].b2;
        t.type = 2;
        ScriptVariant_Assign(p1->f14, (u8 *)&t);
        ScriptVariant_dtor((s32)&t);
        return;
    }
    ScriptVariant_SetInt(p1->f14, 0);
}

void Script_GetStaffTotal(s32 p0, u8 *p1) {
    s32 t0 = TrackTimes_GetStaffTotal((*(u32 *)((u8 *)&gGameData) + 0x58), ((u32)(*(u32 *)*(u32 *)((u8 *)p1 + 0xc) << 0x18) >> 0x18));
    ScriptVariant_SetInt(((u8 *)p1 + 0x14), t0);
}

#pragma thumb reset

/* menu/option callback argument (2nd param of the 0205xxxx callbacks) */

/* 8-byte tagged value {data, type}; ScriptVariant_dtor is its destructor,
   ScriptVariant_Assign(dst, src) assigns it into a menu item slot */

#pragma thumb on

void Script_SaveGhostData(s32 p0, UnkStruct_w15arg *p1) {
    if (GameData_SaveGhost(gGameData)) {
        ScriptVariant t;
        t.value = 1;
        t.type = 2;
        ScriptVariant_Assign(p1->f14, (u8 *)&t);
        ScriptVariant_dtor((s32)&t);
    } else {
        ScriptVariant t;
        t.value = 0;
        t.type = 2;
        ScriptVariant_Assign(p1->f14, (u8 *)&t);
        ScriptVariant_dtor((s32)&t);
    }
}

#pragma thumb reset

/* menu/option callback argument (2nd param of the 0205xxxx callbacks) */

/* 8-byte tagged value {data, type}; ScriptVariant_dtor is its destructor,
   ScriptVariant_Assign(dst, src) assigns it into a menu item slot */

#pragma thumb on

void Script_LoadGhost(s32 p0, UnkStruct_w15arg *p1) {
    if (GameData_LoadGhost(gGameData)) {
        ScriptVariant t;
        t.value = 1;
        t.type = 2;
        ScriptVariant_Assign(p1->f14, (u8 *)&t);
        ScriptVariant_dtor((s32)&t);
    } else {
        ScriptVariant t;
        t.value = 0;
        t.type = 2;
        ScriptVariant_Assign(p1->f14, (u8 *)&t);
        ScriptVariant_dtor((s32)&t);
    }
}

void Script_AttachFriendRoster(void) {
    DWCFriendData buf;
    u8 *p;
    u8 *g;
    *(u8 **)((*(u8 * *)&gGameData) + 0x148c) = (*(u8 * *)&gGameData) + 0x26c;
    p = (*(u8 * *)&gGameData) + 0x1488;
    *(u8 **)(NetManager_GetSession((*(void * *)data_027e018c)) + 0x468) = p;
    g = (*(u8 * *)&gGameData);
    DWC_CheckUserData((UnkStruct_020751f8 *)(g + 0x26c));
    FriendRoster_UpdateFriendKey((FriendRoster *)((*(u8 * *)&gGameData) + 0x26c));
    DWC_CreateExchangeToken((FriendRoster *)(g + 0x26c), &buf);
    NetSession_SetLocalFriendData(NetManager_GetSession((*(void * *)data_027e018c)), (s32)&buf);
}

#pragma thumb reset

/* 8-byte tagged value {data, type}; ScriptVariant_dtor is its destructor,
   ScriptVariant_Assign(dst, src) assigns it into a menu item slot */

#pragma thumb on

void Script_IsFriendCodeValid(s32 p0, UnkArg_02053538 *p1) {
    s32 i;
    const char *str = p1->val[0];
    u64 total = 0;
    u64 mult = 1;
    s32 pos;
    for (i = 11, pos = 13; i >= 0; i--, pos--) {
        total += mult * (str[pos] - '0');
        mult *= 10;
        if (pos == 10 || pos == 5) pos--;
    }
    if (((BOOL (*)(u8 *, u64))DWC_CheckFriendKey)((*(u8 * *)&gGameData) + 0x26c, total)) {
        ScriptVariant t;
        t.value = 1;
        t.type = 2;
        ScriptVariant_Assign(p1->f14, (u8 *)&t);
        ScriptVariant_dtor((s32)&t);
    } else {
        ScriptVariant f;
        f.value = 0;
        f.type = 2;
        ScriptVariant_Assign(p1->f14, (u8 *)&f);
        ScriptVariant_dtor((s32)&f);
    }
}

#pragma thumb reset

/* menu/option callback argument (2nd param of the 0205xxxx callbacks) */

#pragma thumb on

void Script_IsFriendDataValid(s32 p0, UnkStruct_w15arg *p1) {
    if (p1->mode > 0) {
        if (((BOOL (*)(DWCFriendData *))DWC_IsValidFriendData)(&(*(UnkG_020535ec * *)&gGameData)->tab[p1->val[0]])) {
            ScriptVariant_SetInt(p1->f14, 1);
        } else {
            ScriptVariant_SetInt(p1->f14, 0);
        }
    } else {
        ScriptVariant_SetInt(p1->f14, 0);
    }
}

#pragma thumb reset

/* 8-byte tagged value {data, type}; ScriptVariant_dtor is its destructor,
   ScriptVariant_Assign(dst, src) assigns it into a menu item slot */

#pragma thumb on
static inline void VarInit_Script_GetFriendCode(ScriptVariant *v, s32 a, u8 b) {
    v->value = a;
    v->type = b;
    ((void (*)(UnkVal_0205363c, u8))ScriptValue_AddRef)(*(UnkVal_0205363c *)&v->value, b);
}

static inline void IdToStr(u64 id, char *buf) {
    char *b = buf;
    if (id != 0) {
        ScriptSaveData_FormatFriendKey(id, b);
    } else {
        b[0] = 0;
    }
}

void Script_GetFriendCode(void *unused, UnkArg_0205363c *arg)
{
    if (arg->mode > 0 && arg->pkt->idx < 0x40) {
        u64 id = DWC_GetFriendKey((*(u8 * *)&gGameData) + 0x2ac + arg->pkt->idx * 0xc);
        if (id == 0) {
            id = *(u64 *)((*(u8 * *)&gGameData) + arg->pkt->idx * 0x14 + 0x5cc);
        }
        char buf[0x14] = {0};
        ScriptVariant v;
        IdToStr(id, buf);
        VarInit_Script_GetFriendCode(&v, (s32)(VMRefString_CreateWithLength(buf, 0x10) + 2), 5);
        ScriptVariant_Assign(arg->f14, (u8 *)&v);
        ScriptVariant_dtor((s32)&v);
    } else {
        u64 id = *(u64 *)((*(u8 * *)&gGameData) + 0x5c4);
        char buf[0x10] = {0};
        ScriptVariant v;
        ScriptSaveData_FormatFriendKey(id, buf);
        VarInit_Script_GetFriendCode(&v, (s32)(VMRefString_CreateWithLength(buf, 0x10) + 2), 5);
        ScriptVariant_Assign(arg->f14, (u8 *)&v);
        ScriptVariant_dtor((s32)&v);
    }
}

void Script_AddFriendByCode(s32 p0, UnkArg_0205372c *p1) {
    s32 i;
    const char *str;
    u64 total;
    u64 mult;
    s32 pos;
    DWCFriendData id;
    if (NetManager_GetLinkType((*(void * *)data_027e018c)) != 3 || ((BOOL (*)(void *))WfcLink_CanChangeFriendList)((void *)NetManager_GetWfcLink((*(void * *)data_027e018c)))) {
        str = p1->val[0];
        total = 0;
        mult = 1;
        for (i = 11, pos = 13; i >= 0; i--, pos--) {
            total += mult * (str[pos] - '0');
            mult *= 10;
            if (pos == 10 || pos == 5) pos--;
        }
        ((void (*)(DWCFriendData *, u64))DWC_CreateFriendKeyToken)(&id, total);
        ScriptVariant_SetInt(p1->f14, FriendRoster_AddFriend((FriendRoster *)((*(u8 * *)&gGameData) + 0x26c), &id, 1, 0));
    } else {
        ScriptVariant_SetInt(p1->f14, 3);
    }
}

void Script_DeleteFriend(s32 p0, u8 *p1) {
    s32 t0 = FriendRoster_DeleteFriend((*(u32 *)((u8 *)&gGameData) + 0x26c), *(u32 *)*(u32 *)((u8 *)p1 + 0xc));
    ScriptVariant_SetInt(((u8 *)p1 + 0x14), t0);
}

void Script_ResetFriendUserData(void) {
    ((s32 (*)())FriendRoster_ResetUserData)((*(u32 *)((u8 *)&gGameData) + 0x26c), 0x43533350);
}

void Script_IsFriendRosterFull(s32 p0, s32 p1) {
    s32 t0 = ((s32 (*)())FriendRoster_IsFull)((*(u32 *)((u8 *)&gGameData) + 0x26c), *(u32 *)((u8 *)&gGameData));
    ScriptVariant_SetInt(((u8 *)p1 + 0x14), t0);
}

void Script_GetFriendCount(s32 p0, s32 p1) {
    s32 t0 = ((s32 (*)())FriendRoster_GetCount)((*(u32 *)((u8 *)&gGameData) + 0x26c), *(u32 *)((u8 *)&gGameData));
    ScriptVariant_SetUlong(((u8 *)p1 + 0x14), t0);
}

#pragma thumb reset


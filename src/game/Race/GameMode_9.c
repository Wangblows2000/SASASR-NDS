#include <nitro/types.h>
#include "game/Race/GameMode.h"
#include "engine/Audio/STAudio.h"
#include "engine/Resource/ParamFile.h"
#include "game/HUD/HudWinStars.h"
#include "game/Items/Pickup.h"
#include "game/Race/RacerCounters.h"
#include "game/Save/GameData.h"
#include "libs/NitroSDK/os/os_printf.h"

typedef struct Param_02023614 Param_02023614;
typedef struct Race_02023614 Race_02023614;

struct Race_02023614 {
    u8 pad0[0x3c];
    s32 f3c;
    u32 f40;
    s32 f44;
    s32 f48;
    s32 f4c;
    u8 pad50[0x54 - 0x50];
    s32 f54;
    u8 pad58[0x78 - 0x58];
    s32 f78[(0xb8 - 0x78) / 4];
    s32 fb8;
    u8 padbc[0xc4 - 0xbc];
    s32 fc4;
    s32 fc8;
    s32 fcc[11];
    s32 ff8;
    u8 padfc[0xfe - 0xfc];
    u8 ffe;
    u8 padff[0x108 - 0xff];
    u8 f108;
    u8 pad109;
    u8 f10a;
};

struct Param_02023614 {
    u8 pad0[0x1c];
    const char *f1c;
    u8 pad20[0x28 - 0x20];
    const char *f28;
};

#pragma thumb on

void MissionHitContestMode_DrawDebugText(s32 p0) {
    ((s32 (*)())MissionMode_unk_02021674)(p0, -32, 7);
    ((s32 (*)())MissionMode_unk_02021678)(p0, -32, 8);
    ((s32 (*)())MissionMode_unk_0202167c)(p0, -32, 9);
    ((s32 (*)())MissionMode_DrawDebugTimer)(p0, -32, 0xb);
}

void MissionHitContestMode_FinaliseScore(void) {
}

void MissionHitContestMode_DrawFinishedDebugText(u8 *p0) {
    ((s32 (*)())*(u32 *)((u8 *)*(u32 *)p0 + 0x78))(p0, *(u32 *)((u8 *)*(u32 *)p0 + 0x78));
}

void MissionHitContestMode_OnTrapCreated(s32 p0) {
    *(u32 *)((u8 *)p0 + 0x218) = (*(u32 *)((u8 *)p0 + 0x218) + 0x1);
    *(u32 *)((u8 *)p0 + 0x214) = (*(u32 *)((u8 *)p0 + 0x214) + 0x1);
}

void MissionHitContestMode_OnTrapHitByProtectedRacer(u8 *p0, s32 p1, s32 p2) {
    *(u32 *)((u8 *)p0 + 0x218) = (*(u32 *)((u8 *)p0 + 0x218) - 0x1);
    s32 t0 = *(u32 *)((u8 *)p0 + 0x8);
    if ((s32)p2 == t0) {
        *(u32 *)((u8 *)p0 + 0x21c) = (*(u32 *)((u8 *)p0 + 0x21c) + 0x1);
        ((s32 (*)())RacerCounters_Add)((t0 + 0x7b4), 6, 0xa, 0x218);
        HudWinStars_StartStream(*(u32 *)((u8 *)&gHudWinStars), 0xa, 1);
    }
}

void MissionHitContestMode_OnTrapHitByProjectile(MissionHitContestMode *p, s32 a, u8 *b) {
    p->trapsLeft--;
    if (*(u32 *)(b + 0x50) == (u32)p->base.localRacer) {
        p->trapsHitByLocal++;
        RacerCounters_Add((UnkStruct_02020900 *)((u32)p->base.localRacer + 0x7b4), 6, 10);
        HudWinStars_StartStream((s32)gHudWinStars, 10, 1);
    }
}

void MissionHitContestMode_OnTimeOut(u8 *p0) {
    STAudio_Play((const char *)0xc1489c3f, 0, 0);
    ((s32 (*)())MissionMode_FinishAllRacers)(p0);
    RacerCounters_Set((UnkStruct_020208e0 *)(*(u32 *)((u8 *)p0 + 0x8) + 0x7b4), 6, 0, 1);
}

#pragma thumb reset

/* w13: 64-bit LCG random context (gRandom) and the g-state at gGameData+0xb0c. */

static inline u32 Rand32_w13(Random *c, u32 max) {
    c->x = c->mul * c->x + c->add;
    if (max == 0) {
        return (u32)(c->x >> 32);
    }
    return (u32)(((c->x >> 32) * max) >> 32);
}

#pragma thumb on

static inline BOOL IsA_02023614(s32 t)
{
    BOOL res = FALSE;
    u32 d = t - 9;
    if (d <= 30 && ((1 << d) & 0x41020201)) {
        res = TRUE;
    }
    return res;
}

static inline BOOL IsB_02023614(s32 t)
{
    BOOL res = FALSE;
    u32 d = t - 44;
    if (d <= 10 && ((1 << d) & 0x691)) {
        res = TRUE;
    }
    return res;
}

static inline void Lookup_02023614(KeyValue *keys, KeyValue *vals, u32 k, s32 *dst)
{
    s32 i;
    for (i = 0;; i++) {
        if (keys[i].key == 0 || k == keys[i].key) {
            *dst = vals[i].key;
            return;
        }
    }
}

void RaceSetup_LoadMission(void *p0)
{
    Race_02023614 *r;
    s32 t;
    BOOL ok;
    void *h;
    void *sec;
    char buf[16];
    u32 a24;
    u32 a20;
    u32 a1c;
    s32 a18;
    s32 a14;
    s32 a10;
    s32 a0c;
    u32 a08;
    u32 kind;
    u32 a04;
    s32 i;
    s32 j;
    u32 n;
    u32 mask;
    u32 k;
    u32 v;

    r = (Race_02023614 *)((*(u8 * *)&gGameData) + 0xacc);
    t = r->fcc[0];
    ok = TRUE;
    if (!IsA_02023614(t) && !IsB_02023614(t)) {
        ok = FALSE;
    }
    r->f10a = ok;
    r->ff8 = SaveData_GetMissionRank((s32)((*(u8 * *)&gGameData) + 0x174), t);
    h = ParamFile_FindTableByKey(p0, 0xf09346b6);
    OS_SNPrintf(buf, 0x10, (*(Param_02023614 *)&data_02104fa8).f1c, t + 1);
    sec = ParamTable_FindRow(h, buf);
    a24 = ParamRow_GetUintByKey(sec, 0x8df048f0, 0);
    a20 = ParamRow_GetUintByKey(sec, 0x6fdbbe8e, 0);
    a1c = ParamRow_GetUintByKey(sec, 0xac3cafb3, 0);
    a18 = ParamRow_GetIntByKey(sec, 0xb9e634e1, 5);
    a14 = ParamRow_GetIntByKey(sec, 0x75257f66, 3);
    a10 = ParamRow_GetIntByKey(sec, 0xf97be137, 0);
    a0c = ParamRow_GetIntByKey(sec, 0x912f5679, 0);
    a08 = ParamRow_GetUintByKey(sec, 0x0719a231, 0x80c03ffe);
    kind = ParamRow_GetUintByKey(sec, 0xdb4e6bfc, 0x942f0586);
    a04 = ParamRow_GetUintByKey(sec, 0x14cc8b74, 0xf1440399);
    for (i = 1; i <= 10; i++) {
        OS_SNPrintf(buf, 0x10, (*(Param_02023614 *)&data_02104fa8).f28, i);
        r->fcc[i] = ParamRow_GetInt(sec, buf, 0);
    }
    if (a18 > 5) {
        a18 = 5;
    }
    r->f40 = a18 + 1;
    r->f44 = a14;
    r->f54 = a10 * 60;
    r->fc4 = a0c;
    if (a08 == 0x80c03ffe) {
        r->ffe = 0;
    } else if (a08 == 0x942f0586) {
        r->ffe = 1;
    } else if (a08 == 0x26557ad1) {
        r->ffe = 1;
    }
    if (a04 == 0xf1440399) {
        r->f48 = 0;
    } else if (a04 == 0xd482b029) {
        r->f48 = 1;
    } else if (a04 == 0x95c8e3a9) {
        r->f48 = 2;
    }
    if (kind == 0x2ccac0ed) {
        r->f108 = 1;
        kind = 0xe2e7313c;
    }
    if (kind != 0x942f0586 && kind != 0x80c03ffe) {
        Lookup_02023614(kPickupKeys, data_02105ad0, kind, &r->fc8);
    } else if (kind == 0x80c03ffe) {
        r->f4c = 0;
    } else if (kind == 0x942f0586) {
        r->f4c = 1;
    }
    mask = 0;
    for (i = 0;; i++) {
        if (kCharacterKeys[i].key == 0 || a20 == kCharacterKeys[i].key) {
            n = 1;
            v = data_02105b68[i].key;
            r->f78[0] = v;
            mask |= 1 << v;
            break;
        }
    }
    for (j = 0; j < 5 && n <= r->f40; j++) {
        k = ParamRow_GetUintByKey(sec, kRivalColumnKeys[j], 0xac8f8972);
        if (k == 0xac8f8972) {
            continue;
        }
        for (i = 0; kCharacterKeys[i].key != 0; i++) {
            if (k == kCharacterKeys[i].key) {
                r->f78[n] = kCharacterKeys[i].value;
                mask |= 1 << r->f78[n];
                n++;
                break;
            }
        }
    }
    for (; n <= r->f40; n++) {
        do {
            v = Rand32_w13(&gRandom, 20);
        } while ((1 << v) & mask);
        r->f78[n] = v;
        mask = mask | (1 << r->f78[n]);
    }
    Lookup_02023614(kTrackKeys, data_02105c10, a1c, &r->fb8);
    Lookup_02023614(kMissionModeKeys, data_0210512c, a24, &r->f3c);
}

void NetMode_ctor(u8 *p0) {
    *(u32 *)p0 = (u32)NetMode_vtable;
    *(u32 *)((u8 *)p0 + 0x8) = 0;
}

void NetMode_Init(u8 **p) {
    s32 i;
    for (i = 0; i < *(s32 *)((*(u8 * *)&gGameData) + 0xb0c); i++) {
        p[2] = (u8 *)gRacers[i];
        if (*(s32 *)(p[2] + 0x834) == 0) break;
    }
}
#pragma thumb reset


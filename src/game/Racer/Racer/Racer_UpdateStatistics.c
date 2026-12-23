#include <nitro/types.h>

typedef struct { u8 pad[0x1c]; s32 f1c; } Ent_0202d1fc;
typedef struct { Ent_0202d1fc *ents; } Path_0202d1fc;

typedef struct {
    u8 pad[0x2658];
    Path_0202d1fc *path;
    u8 pad265c[0x2720 - 0x265c];
    s32 total;
} G70_0202d1fc;

typedef struct {
    u8 pad0[0xd0];
    u32 time;                   /* 0xd0 */
    u16 fd4;
    u16 fd6;
    u16 fd8;
} Snd_0202d1fc;

typedef struct {
    u8 pad0[0x174];
    Snd_0202d1fc snd;           /* 0x174 */
    u8 pad250[0xb08 - 0x250];
    s32 fb08;                   /* 0xb08 */
    u8 padb0c[4];
    s32 fb10;                   /* 0xb10 */
} G64_0202d1fc;

typedef struct {
    u8 pad0[0x774];
    s32 n;                      /* 0x774 */
    u8 pad778[0x77c - 0x778];
    s32 f77c;                   /* 0x77c */
} G6c_0202d1fc;

typedef struct {
    u8 pad0[0x34c];
    u8 b34c;
} G7c_0202d1fc;

typedef struct {
    u8 pad0[0x120];
    u8 b120;                    /* 0x120 */
    u8 pad121[3];
    s32 f124;                   /* 0x124 */
    u8 pad128[0x834 - 0x128];
    s32 f834;                   /* 0x834 */
    s32 f838;                   /* 0x838 */
    u8 pad83c[0x85c - 0x83c];
    s32 f85c;                   /* 0x85c */
    u8 pad860[0x8c4 - 0x860];
    s32 f8c4;                   /* 0x8c4 */
    u8 pad8c8[0x9be - 0x8c8];
    u8 b9be;                    /* 0x9be */
    u8 b9bf;                    /* 0x9bf */
    u8 pad9c0[0x9d8 - 0x9c0];
    s32 f9d8;                   /* 0x9d8 */
    u8 pad9dc[0xa5c - 0x9dc];
    s32 fa5c;                   /* 0xa5c */
    u8 pada60[0xac0 - 0xa60];
    s32 fac0;                   /* 0xac0 */
    s32 fac4;                   /* 0xac4 */
    u8 padac8[4];
    u8 bacc;                    /* 0xacc */
    u8 padacd[0xb50 - 0xacd];
    s32 fb50;                   /* 0xb50 */
    u8 padb54[4];
    s32 fb58;                   /* 0xb58 */
    u8 padb5c[0xba0 - 0xb5c];
    s32 fba0;                   /* 0xba0 */
    u8 padba4;
    u8 bba5;                    /* 0xba5 */
} Obj_0202d1fc;

extern G64_0202d1fc *gGameData;
extern G6c_0202d1fc *gRace;
extern G70_0202d1fc *gTrack;
extern Obj_0202d1fc *gRacers[];
extern void *data_027e018c;
extern G7c_0202d1fc *gRaceResults;

void SaveData_UnlockChallenge(void *p, s32 id);
BOOL SaveData_IsChallengeUnlocked(void *p, s32 id);
void SaveData_SetMaxU16(Snd_0202d1fc *p, u16 *q, u16 v);
BOOL NetManager_GetLinkType(void *p);
void *NetManager_GetSession(void *p);
BOOL NetSession_IsPlayerActive(void *p, s32 v);

#pragma thumb on

static inline void UpdA_0202d1fc(Snd_0202d1fc *s, u16 v)
{
    SaveData_SetMaxU16(s, &s->fd4, v);
}

static inline void UpdB_0202d1fc(Snd_0202d1fc *s, u16 v)
{
    SaveData_SetMaxU16(s, &s->fd8, v);
}

static inline void UpdC_0202d1fc(Snd_0202d1fc *s, u16 v)
{
    SaveData_SetMaxU16(s, &s->fd6, v);
}

static inline void AddTime_0202d1fc(Snd_0202d1fc *s, u32 v)
{
    u64 t = s->time + v;
    if (t > 0xffffffffULL) {
        t = 0xffffffff;
    }
    s->time = t;
}

static inline u8 Done_0202d1fc(Obj_0202d1fc *o)
{
    if (o->bba5 != 0) {
        return TRUE;
    }
    if (o->f834 == 2) {
        o->bba5 = NetSession_IsPlayerActive(NetManager_GetSession(data_027e018c), o->fba0) == FALSE;
        return o->bba5;
    }
    return FALSE;
}

static inline s32 Lap_0202d1fc(Obj_0202d1fc *o)
{
    return o->fac4 != 1 ? o->fac0 - 1 : o->fac0;
}

static inline s32 Prog_0202d1fc(Obj_0202d1fc *o)
{
    if (o->fb50 == 0) {
        return gTrack->total;
    }
    return gTrack->path->ents[o->fb50].f1c;
}

void Racer_UpdateStatistics(Obj_0202d1fc *o)
{
    BOOL found;
    s32 my;
    s32 i;

    if (o->f834 != 0) {
        return;
    }
    if (o->f85c >= 600) {
        SaveData_UnlockChallenge(&gGameData->snd, 0x1a);
    }
    UpdA_0202d1fc(&gGameData->snd, o->f85c);
    if (o->b120 == 0) {
        UpdB_0202d1fc(&gGameData->snd, o->f124);
    }
    UpdC_0202d1fc(&gGameData->snd, o->fa5c);
    AddTime_0202d1fc(&gGameData->snd, o->f8c4 >> 12);
    if (o->f838 == 3 && o->fa5c >= 360) {
        SaveData_UnlockChallenge(&gGameData->snd, 0x1b);
    }
    if (Lap_0202d1fc(o) > 0 && o->fb58 == gRace->n) {
        o->b9be = 1;
    }
    if (Lap_0202d1fc(o) >= gGameData->fb10 - 2 && o->fb58 != 1) {
        o->b9bf = 0;
    }
    if (!NetManager_GetLinkType(data_027e018c) || gRaceResults->b34c == 0 || gGameData->fb08 != 12 ||
        gRace->f77c != 2) {
        return;
    }
    found = FALSE;
    if (SaveData_IsChallengeUnlocked(&gGameData->snd, 0x14) == 0) {
        my = Prog_0202d1fc(o);
        for (i = 0; i < gRace->n; i++) {
            Obj_0202d1fc *q = gRacers[i];
            s32 d;
            if (q == o || q->bacc != 0 || Done_0202d1fc(q)) {
                continue;
            }
            {
                s32 lq = Lap_0202d1fc(q);
                d = lq - Lap_0202d1fc(o);
            }
            if (d >= 0) {
                continue;
            }
            s32 pq = Prog_0202d1fc(q);
            if (my - (pq + d * gTrack->total) > gTrack->total) {
                s32 c = ++o->f9d8;
                found = TRUE;
                if (c == 60) {
                    SaveData_UnlockChallenge(&gGameData->snd, 0x14);
                    break;
                }
            }
        }
    }
    if (!found) {
        o->f9d8 = 0;
    }
}

#pragma thumb reset

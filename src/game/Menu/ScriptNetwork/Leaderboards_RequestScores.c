#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 d[12];
} UnkEnt_0204e688;

typedef struct {
    u8 bits[0x40];
    UnkEnt_0204e688 e[64];
} UnkSub_0204e688;

typedef struct {
    u8 pad[0x26c];
    UnkSub_0204e688 sub;
} UnkG_0204e688;

typedef struct {
    u32 type;
    u32 f4;
    u32 time;
    u32 fc;
    u32 ids[64];
} UnkParams_0204e688;

typedef struct {
    u8 pad[0x1300];
    u32 f1300;
    u32 f1304;
    u8 pad1308[0x1c];
    u8 f1324;
    u8 pad1325[3];
    u32 f1328;
    u32 f132c;
    u32 f1330;
    u8 f1334;
    u8 f1335;
    u8 pad1336[0x12];
    u32 f1348;
} UnkStruct_0204e688;

extern char data_021084e4[];
extern char data_02108504[];
extern char data_0210852c[];
extern char data_02108558[];
extern char data_02108584[];
extern UnkG_0204e688 *gGameData;
u32 strlen(const char *s);
u32 Hash_Lookup2(const char *s, u32 len, u32 poly);
BOOL FriendRoster_IsFriendConfirmed(UnkSub_0204e688 *, u32);
BOOL DWC_IsValidFriendData(UnkEnt_0204e688 *);
s32 DWC_GetFriendDataType(UnkEnt_0204e688 *);
u32 DWC_GetGsProfileId(UnkSub_0204e688 *, UnkEnt_0204e688 *);

static inline UnkEnt_0204e688 *Ent_0204e688(UnkSub_0204e688 *s, u32 i) {
    return (UnkEnt_0204e688 *)((u32)s + 0x40) + i;
}
s32 DWC_RnkGetScoreAsync(u32 c, u32 a, u32 b, UnkParams_0204e688 *p);

void Leaderboards_RequestScores(UnkStruct_0204e688 *o, u32 a, u32 b, u32 c, u32 time) {
    UnkParams_0204e688 p;
    UnkG_0204e688 *g;
    s32 n;
    u32 i;
    s32 r;
    u32 idx;

    if (o->f1324 != 0) {
        return;
    }
    switch (c) {
    case 0:
        return;
    case 1:
        if (time > 30) {
            time = 30;
        }
        p.type = 12;
        p.f4 = 0;
        p.time = time;
        p.fc = 0;
        break;
    case 2:
    case 4:
    case 5:
        if (time > 30) {
            time = 30;
        }
        p.type = 12;
        p.f4 = 0;
        p.time = time;
        p.fc = 0;
        break;
    case 3:
        if (time > 30) {
            time = 30;
        }
        p.type = 0x10c;
        p.time = time;
        g = gGameData;
        n = 0;
        p.f4 = 0;
        p.fc = 0;
        for (i = 0; i < 64; i++) {
            if (FriendRoster_IsFriendConfirmed(&g->sub, i) && DWC_IsValidFriendData(Ent_0204e688(&g->sub, i)) && DWC_GetFriendDataType(Ent_0204e688(&g->sub, i)) == 3) {
                p.ids[n] = DWC_GetGsProfileId(&g->sub, Ent_0204e688(&g->sub, i));
                n++;
            }
        }
        if (n == 0) {
            o->f1328 |= 2;
            o->f1330 = 0;
            { u32 *pm = &o->f1304; u32 *pi = &o->f1300; *pm |= 1 << *pi; (*pi)++; }
            o->f1335 = 0;
            return;
        }
        for (; n < 64; n++) {
            p.ids[n] = 0;
        }
        break;
    }
    r = DWC_RnkGetScoreAsync(c, a, b, &p);
    o->f1330 = 5;
    o->f1328 &= ~(1 << o->f1300);
    switch (r) {
    case 1:
        o->f1328 |= 1 << o->f1300;
        o->f1330 = 6;
        o->f1348 = Hash_Lookup2(data_021084e4, strlen(data_021084e4), 0x04c11db7);
        return;
    case 10:
        o->f1328 |= 1 << o->f1300;
        o->f1330 = 6;
        o->f1348 = Hash_Lookup2(data_02108504, strlen(data_02108504), 0x04c11db7);
        return;
    case 2:
        o->f1328 |= 1 << o->f1300;
        o->f1330 = 6;
        o->f1348 = Hash_Lookup2(data_0210852c, strlen(data_0210852c), 0x04c11db7);
        return;
    case 11:
        o->f1328 |= 1 << o->f1300;
        o->f1330 = 6;
        o->f1348 = Hash_Lookup2(data_02108558, strlen(data_02108558), 0x04c11db7);
        return;
    case 12:
        o->f1328 |= 1 << o->f1300;
        o->f1330 = 6;
        o->f1348 = Hash_Lookup2(data_02108584, strlen(data_02108584), 0x04c11db7);
        return;
    case 0:
    default:
        o->f1324 = 1;
        break;
    }
}

#pragma thumb reset

#include <nitro/types.h>
#pragma thumb on
typedef struct { u8 pad[0x1c]; s32 f1c; } UnkEnt_0202b0fc;
typedef struct { UnkEnt_0202b0fc *ents; } UnkPath_0202b0fc;
typedef struct {
    u8 pad[0x2658];
    UnkPath_0202b0fc *path;
    u8 pad265c[0x2720 - 0x265c];
    s32 f2720;
} UnkG_0202b0fc;
typedef struct {
    u8 pad[0x834];
    s32 f834;
    u8 pad838[0x8fc - 0x838];
    s32 f8fc;
    u8 pad900[0xaa8 - 0x900];
    u32 faa8;
    u8 padaac[0xac0 - 0xaac];
    s32 fac0;
    s32 fac4;
    u8 padac8[4];
    u8 bacc;
    u8 padacd;
    u8 bace;
    u8 padacf[0xb50 - 0xacf];
    s32 fb50;
    s32 fb54;
    u8 padb58[0xba0 - 0xb58];
    u32 fba0;
    u8 padba4;
    u8 bba5;
} UnkObj_0202b0fc;
extern void *data_027e018c;
extern UnkG_0202b0fc *gTrack;
void *NetManager_GetSession(void *);
BOOL NetSession_IsPlayerActive(void *, s32);

static inline u8 Done_0202b0fc(UnkObj_0202b0fc *o) {
    if (o->bace != 0) return o->bace;
    if (o->bba5 != 0) return TRUE;
    if (o->f834 == 2) {
        o->bba5 = NetSession_IsPlayerActive(NetManager_GetSession(data_027e018c), o->fba0) == FALSE;
        return *(volatile u8 *)&o->bba5;
    }
    return FALSE;
}

static inline s32 Lap_0202b0fc(UnkObj_0202b0fc *o) {
    return o->fac4 != 1 ? o->fac0 - 1 : o->fac0;
}

static inline s32 Prog_0202b0fc(UnkObj_0202b0fc *o) {
    if (o->fb50 == 0) return gTrack->f2720;
    return gTrack->path->ents[o->fb50].f1c;
}

BOOL Racer_IsAheadOnTrack(UnkObj_0202b0fc *a, UnkObj_0202b0fc *b);

typedef struct { u8 pad[0xb08]; s32 fb08; } UnkG64_0202b0fc;
extern UnkG64_0202b0fc *gGameData;

BOOL Racer_IsAheadOf(UnkObj_0202b0fc *a, UnkObj_0202b0fc *b) {
    u8 fa;
    u8 fb;
    u8 da;
    u8 db;
    switch (gGameData->fb08) {
    case 12:
    case 13:
    case 14:
    case 15:
        break;
    default:
        return Racer_IsAheadOnTrack(a, b);
    }
    da = Done_0202b0fc(a);
    db = Done_0202b0fc(b);
    fa = a->bacc;
    fb = b->bacc;
    if (da && db) {
        switch (gGameData->fb08) {
        case 0: case 1: case 2: case 4: case 5: case 6: case 7: case 8: case 9: case 11: case 12: case 15:
            break;
        case 3:
        case 10:
        case 13:
        case 14:
            if (a->faa8 > b->faa8) return TRUE;
            if (a->faa8 < b->faa8) return FALSE;
            break;
        }
        goto common;
    }
    if (da) return FALSE;
    if (db) return TRUE;
    if (fa && fb) {
        { s32 la = Lap_0202b0fc(a); s32 lb = Lap_0202b0fc(b); if (la > lb) return TRUE; }
        { s32 la = Lap_0202b0fc(a); s32 lb = Lap_0202b0fc(b); if (la < lb) return FALSE; }
        if (a->faa8 < b->faa8) return TRUE;
        if (a->faa8 > b->faa8) return FALSE;
        return a->fba0 > b->fba0;
    }
    if (fa) return TRUE;
    if (fb) return FALSE;
common:
    switch (gGameData->fb08) {
    case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 9: case 11: case 12: case 13: case 15:
        break;
    case 10:
    case 14:
        if (a->f8fc > b->f8fc) return TRUE;
        if (a->f8fc < b->f8fc) return FALSE;
        break;
    }
    { s32 la = Lap_0202b0fc(a); s32 lb = Lap_0202b0fc(b); if (la > lb) return TRUE; }
    { s32 la = Lap_0202b0fc(a); s32 lb = Lap_0202b0fc(b); if (la < lb) return FALSE; }
    if (Prog_0202b0fc(a) > Prog_0202b0fc(b)) return TRUE;
    if (Prog_0202b0fc(a) < Prog_0202b0fc(b)) return FALSE;
    if (a->fb54 > b->fb54) return TRUE;
    if (a->fb54 < b->fb54) return FALSE;
    return a->fba0 > b->fba0;
}

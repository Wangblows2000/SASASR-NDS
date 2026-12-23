#include <nitro/types.h>
#pragma thumb on
typedef struct { u8 pad[0x1c]; s32 f1c; } UnkEnt_0202ae9c;
typedef struct { UnkEnt_0202ae9c *ents; } UnkPath_0202ae9c;
typedef struct {
    u8 pad[0x2658];
    UnkPath_0202ae9c *path;
    u8 pad265c[0x2720 - 0x265c];
    s32 f2720;
} UnkG_0202ae9c;
typedef struct {
    u8 pad[0x834];
    s32 f834;
    u8 pad838[0xaa8 - 0x838];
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
    s32 fba0;
    u8 padba4;
    u8 bba5;
} UnkObj_0202ae9c;
extern void *data_027e018c;
extern UnkG_0202ae9c *gTrack;
void *NetManager_GetSession(void *);
BOOL NetSession_IsPlayerActive(void *, s32);

static inline u8 Done_0202ae9c(UnkObj_0202ae9c *o) {
    if (o->bace != 0) return o->bace;
    if (o->bba5 != 0) return TRUE;
    if (o->f834 == 2) {
        o->bba5 = NetSession_IsPlayerActive(NetManager_GetSession(data_027e018c), o->fba0) == FALSE;
        return o->bba5;
    }
    return FALSE;
}

static inline s32 Lap_0202ae9c(UnkObj_0202ae9c *o) {
    return o->fac4 != 1 ? o->fac0 - 1 : o->fac0;
}

static inline s32 Prog_0202ae9c(UnkObj_0202ae9c *o) {
    if (o->fb50 == 0) return gTrack->f2720;
    return gTrack->path->ents[o->fb50].f1c;
}

BOOL Racer_IsAheadOnTrack(UnkObj_0202ae9c *a, UnkObj_0202ae9c *b) {
    u8 da = Done_0202ae9c(a);
    u8 db = Done_0202ae9c(b);
    if (da && db) {
        if (a->faa8 > b->faa8) return TRUE;
        if (a->faa8 < b->faa8) return FALSE;
        return a > b;
    }
    if (da) return FALSE;
    if (db) return TRUE;
    if (a->bacc && b->bacc) {
        { s32 la = Lap_0202ae9c(a); s32 lb = Lap_0202ae9c(b); if (la > lb) return TRUE; }
        { s32 la = Lap_0202ae9c(a); s32 lb = Lap_0202ae9c(b); if (la < lb) return FALSE; }
        if (a->faa8 < b->faa8) return TRUE;
        if (a->faa8 > b->faa8) return FALSE;
        return a > b;
    }
    if (a->bacc) return TRUE;
    if (b->bacc) return FALSE;
    { s32 la = Lap_0202ae9c(a); s32 lb = Lap_0202ae9c(b); if (la > lb) return TRUE; }
    { s32 la = Lap_0202ae9c(a); s32 lb = Lap_0202ae9c(b); if (la < lb) return FALSE; }
    if (Prog_0202ae9c(a) > Prog_0202ae9c(b)) return TRUE;
    if (Prog_0202ae9c(a) < Prog_0202ae9c(b)) return FALSE;
    if (a->fb54 > b->fb54) return TRUE;
    if (a->fb54 < b->fb54) return FALSE;
    return a > b;
}

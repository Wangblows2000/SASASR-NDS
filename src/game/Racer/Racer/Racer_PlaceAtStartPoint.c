#include <nitro/types.h>

typedef struct { fx32 x, y, z; } Vec_0202dcf4;
typedef struct { fx32 m[9]; } Mtx33_0202dcf4;

typedef struct {
    Vec_0202dcf4 pos;
    fx32 fc;
    u8 pad10[0x28 - 0x10];
} Hit_0202dcf4;

typedef struct {
    u8 pad0[0x24];
    u8 f24;
    u8 pad25[3];
} Ent94_0202dcf4;

typedef struct {
    s32 cur;
    u8 pad4[8];
    Ent94_0202dcf4 *tab;
} G94_0202dcf4;

typedef struct {
    u8 pad0[0x18];
    Vec_0202dcf4 dir;
} Ent24_0202dcf4;

typedef struct {
    u8 pad0[4];
    Vec_0202dcf4 pos;
    Mtx33_0202dcf4 rot;
    u8 pad34[0x69c - 0x34];
    s32 idx;
    u8 pad6a0[0x9dc - 0x6a0];
    Mtx33_0202dcf4 prev;
    u8 pada00[0xa0c - 0xa00];
    Mtx33_0202dcf4 cur;
} Obj_0202dcf4;

extern G94_0202dcf4 *gTrackTable;
typedef struct {
    u8 pad0[0x7d0];
    Vec_0202dcf4 pos[4];
    Ent24_0202dcf4 ent[4];
    u8 f890;
} G6c_0202dcf4;

extern G6c_0202dcf4 *gRace;
extern u8 *gTrack;

BOOL Track_Raycast(u8 *g, const Vec_0202dcf4 *a, const Vec_0202dcf4 *b, s32 f, Hit_0202dcf4 *hit, fx32 r);
s32 FX_Atan2(fx32 y, fx32 x);
s64 FX_CosFx64c(s32 a);
s64 FX_SinFx64c(s32 a);
void MTX_RotY33_(Mtx33_0202dcf4 *m, fx32 s, fx32 c);
void Vehicle_ResetMotion(Obj_0202dcf4 *o);

#pragma thumb on

void Racer_PlaceAtStartPoint(Obj_0202dcf4 *o)
{
    Hit_0202dcf4 hit;
    Vec_0202dcf4 dir;
    Vec_0202dcf4 *v;
    Ent24_0202dcf4 *e;
    fx32 s;
    fx32 ex;
    fx32 ez;
    s32 ang;
    fx32 c;

    if (gTrackTable->tab[gTrackTable->cur].f24 == 0) {
        return;
    }
    if (gRace->f890 == 0) {
        return;
    }
    v = &gRace->pos[o->idx];
    o->pos.x = v->x;
    o->pos.y = v->y;
    o->pos.z = v->z;
    e = &gRace->ent[o->idx];
    {
        Vec_0202dcf4 *d = &e->dir;
        ex = d->x;
        ez = d->z;
    }
        dir.x = 0;
    dir.y = -0xa000;
    dir.z = 0;
    if (Track_Raycast(gTrack, &o->pos, &dir, 1, &hit, 0)) {
        o->pos.x = hit.pos.x;
        o->pos.y = hit.pos.y;
        o->pos.z = hit.pos.z;
    }
    ang = FX_Atan2(ex, ez);
    c = (fx32)(FX_CosFx64c(ang) >> 20);
    s = (fx32)(FX_SinFx64c(ang) >> 20);
    MTX_RotY33_(&o->rot, s, c);
    o->cur = o->rot;
    o->prev = o->cur;
    Vehicle_ResetMotion(o);
}

#pragma thumb reset

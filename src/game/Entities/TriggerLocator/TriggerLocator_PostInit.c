#include <nitro/types.h>

typedef struct { fx32 x, y, z; } Vec_02036458;
typedef struct { fx32 m[9]; } Mtx33_02036458;

typedef struct {
    u8 pad0[0x1a];
    u16 f0 : 5;
    u16 a : 4;
    u16 f9 : 4;
    u16 b : 3;
    u8 pad1c[4];
} Ent_02036458;

typedef struct {
    Ent_02036458 *ents;
} Tab_02036458;

typedef struct {
    u8 pad0[0x2658];
    Tab_02036458 *tab;
} G_02036458;

typedef struct {
    u8 pad0[0x7d0];
    Vec_02036458 pos[4];
    Mtx33_02036458 mtx[4];
    u8 f890;
} H_02036458;

typedef struct {
    u8 pad0[4];
    Vec_02036458 pos;
    Mtx33_02036458 mtx;
    u8 pad34[0x50 - 0x34];
    s32 f50;
} Obj_02036458;

extern G_02036458 *gTrack;
extern H_02036458 *gRace;

int Track_FindNearestPathNode(G_02036458 *g, Vec_02036458 *pos);

#pragma thumb on

int TriggerLocator_PostInit(Obj_02036458 *o)
{
    int i = Track_FindNearestPathNode(gTrack, &o->pos);

    if (o->f50 == 0) {
        gTrack->tab->ents[i].a |= 4;
    } else if (o->f50 == 1) {
        gTrack->tab->ents[i].b = 1;
    } else if (o->f50 == 2) {
        gTrack->tab->ents[i].b = 2;
    } else if (o->f50 == 3) {
        gTrack->tab->ents[i].b = 3;
    } else if (o->f50 == 5) {
        gTrack->tab->ents[i].b = 5;
    } else if (o->f50 == 4) {
        gTrack->tab->ents[i].b = 4;
    } else if (o->f50 == 6) {
        gTrack->tab->ents[i].b = 6;
    } else if (o->f50 == 7) {
        H_02036458 *h = gRace;
        h->pos[0].x = o->pos.x;
        h->pos[0].y = o->pos.y;
        h->pos[0].z = o->pos.z;
        h->mtx[0] = o->mtx;
        h->f890 = 1;
    } else if (o->f50 == 8) {
        H_02036458 *h = gRace;
        h->pos[1].x = o->pos.x;
        h->pos[1].y = o->pos.y;
        h->pos[1].z = o->pos.z;
        h->mtx[1] = o->mtx;
        h->f890 = 1;
    } else if (o->f50 == 9) {
        H_02036458 *h = gRace;
        h->pos[2].x = o->pos.x;
        h->pos[2].y = o->pos.y;
        h->pos[2].z = o->pos.z;
        h->mtx[2] = o->mtx;
        h->f890 = 1;
    } else if (o->f50 == 10) {
        H_02036458 *h = gRace;
        h->pos[3].x = o->pos.x;
        h->pos[3].y = o->pos.y;
        h->pos[3].z = o->pos.z;
        h->mtx[3] = o->mtx;
        h->f890 = 1;
    }
    return 0;
}

#pragma thumb reset

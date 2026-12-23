#include <nitro/types.h>

typedef struct { s32 x, y, z; } Vec_02030dc8;

typedef struct {
    Vec_02030dc8 pos;
    s32 fc;
    u8 f10;
} UnkEnt_02030dc8;

typedef struct {
    u8 pad0[0x26c];
    s32 n;
    s32 f270;
    UnkEnt_02030dc8 tab[1];
} UnkStruct_02030dc8;

extern void *gTrack;

s32 Track_FindNearestPathNode(void *, Vec_02030dc8 *);

#pragma thumb on
static inline void copy_02030dc8(Vec_02030dc8 *d, const Vec_02030dc8 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

void Race_AddCameraPoint(UnkStruct_02030dc8 *o, Vec_02030dc8 *v, BOOL flag)
{
    copy_02030dc8(&o->tab[o->n].pos, v);
    o->tab[o->n].fc = Track_FindNearestPathNode(gTrack, v);
    o->tab[o->n].f10 = flag;
    o->n++;
    if (flag) {
        o->f270++;
    }
}
#pragma thumb reset

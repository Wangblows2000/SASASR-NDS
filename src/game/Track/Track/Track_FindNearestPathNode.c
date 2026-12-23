#include <nitro/types.h>

#define ABS_020339e8(a) ((a) < 0 ? -(a) : (a))
#define MAX_020339e8(a, b) ((a) >= (b) ? (a) : (b))

typedef struct { s32 x, y, z; } Vec_020339e8;

typedef struct {
    Vec_020339e8 pos;
    u8 padc[0x20 - 0xc];
} UnkNode_020339e8;

typedef struct {
    UnkNode_020339e8 *nodes;
    s32 count;
} UnkPath_020339e8;

typedef struct {
    u8 pad0[0x2658];
    UnkPath_020339e8 *path;
} UnkStruct_020339e8;

#pragma thumb on
static inline s32 dist_020339e8(const Vec_020339e8 *a, const Vec_020339e8 *b)
{
    s32 dx = ABS_020339e8(a->x - b->x);
    s32 dy = ABS_020339e8(a->y - b->y);
    s32 dz = ABS_020339e8(a->z - b->z);
    return MAX_020339e8(dx, MAX_020339e8(dy, dz));
}

s32 Track_FindNearestPathNode(UnkStruct_020339e8 *o, Vec_020339e8 *v)
{
    UnkPath_020339e8 *p;
    s32 minv;
    s32 best;
    s32 i;
    s32 d;
    minv = 0x7fffffff;
    best = -1;
    i = 0;
    p = o->path;
    for (; i < p->count; i++) {
        d = dist_020339e8(v, &p->nodes[i].pos);
        if (d < minv) {
            minv = d;
            best = i;
        }
    }
    return best;
}
#pragma thumb reset

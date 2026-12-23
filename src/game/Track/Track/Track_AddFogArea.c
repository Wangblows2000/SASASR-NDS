#include <nitro/types.h>

typedef struct {
    fx32 x, y, z;
} Vec_02033d10;

typedef struct {
    Vec_02033d10 pos;
    u8 padc[0x1a - 0xc];
    u16 seg : 5;
    u16 b5 : 4;
    u16 grp : 4;
    u16 b13 : 3;
    u8 pad1c[4];
} UnkNode_02033d10;

typedef struct {
    UnkNode_02033d10 *nodes;
    s32 count;
} UnkPath_02033d10;

typedef struct {
    u16 f0;
    u8 f2;
    u8 pad3;
    u16 f4;
    u8 pad6[2];
    s32 f8;
    s32 fc;
} UnkEnt_02033d10;

typedef struct {
    u8 pad0[0x160];
    s32 f160;
    u8 pad164[4];
    UnkEnt_02033d10 *f168;
    u8 pad16c[0x2658 - 0x16c];
    UnkPath_02033d10 *path;
} UnkStruct_02033d10;

#define ABS_02033d10(x) ((x) < 0 ? -(x) : (x))
#define MAX_02033d10(a, b) ((a) >= (b) ? (a) : (b))

#pragma thumb on

static inline s32 Dist_02033d10(const Vec_02033d10 *a, const Vec_02033d10 *b) {
    s32 dx = ABS_02033d10(a->x - b->x);
    s32 dy = ABS_02033d10(a->y - b->y);
    s32 dz = ABS_02033d10(a->z - b->z);
    return MAX_02033d10(dx, MAX_02033d10(dy, dz));
}

static inline UnkPath_02033d10 *GetPath_02033d10(UnkStruct_02033d10 *p) {
    return p->path;
}

/* Appends an entry and stores its index in the nearest segment-0 path node. */
void Track_AddFogArea(UnkStruct_02033d10 *p, Vec_02033d10 *pos, u16 a, u8 b, u16 c, s32 d, s32 e) {
    UnkEnt_02033d10 *ent;
    int i; /* int, not s32: changes register allocation */
    s32 minv;
    s32 dist;
    s32 best;
    UnkPath_02033d10 *path;
    s32 n;

    p->f160++;
    ent = &p->f168[p->f160 - 1];
    ent->f0 = a;
    ent->f2 = b;
    ent->f4 = c;
    ent->f8 = d;
    ent->fc = e;
    n = p->f160 - 1;
    minv = 0x7fffffff;
    best = -1;
    i = 0;
    path = GetPath_02033d10(p);
    for (; i < path->count; i++) {
        if (path->nodes[i].seg == 0) {
            dist = Dist_02033d10(pos, &path->nodes[i].pos);
            if (dist < minv) {
                minv = dist;
                best = i;
            }
        }
    }
    path->nodes[best].grp = (u16)n;
}

#pragma thumb reset

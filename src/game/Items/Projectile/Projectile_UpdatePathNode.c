#include <nitro/types.h>

#pragma thumb on

typedef struct { fx32 x, y, z; } UnkVec_0201ec14;

typedef struct {
    UnkVec_0201ec14 pos;
    u8 padc[0x20 - 0xc];
} UnkNode_0201ec14;

typedef struct {
    UnkNode_0201ec14 *nodes;
} UnkList_0201ec14;

typedef struct {
    u8 pad0[0x2658];
    UnkList_0201ec14 *list;
} UnkG70_0201ec14;

typedef struct {
    u8 pad0[4];
    UnkVec_0201ec14 pos;
    u8 pad10[0x9c - 0x10];
    s32 f9c;
} UnkStruct_0201ec14;

extern UnkG70_0201ec14 *gTrack;
s32 Track_GetNextPathNode(UnkG70_0201ec14 *, s32);
s32 Track_GetPrevPathNode(UnkG70_0201ec14 *, s32);
fx32 VEC_DotProduct(UnkVec_0201ec14 *a, UnkVec_0201ec14 *b);

static inline void VSub_0201ec14(const UnkVec_0201ec14 *a, const UnkVec_0201ec14 *b, s32 *r) {
    fx32 z = a->z - b->z;
    fx32 y = a->y - b->y;
    fx32 x = a->x - b->x;
    r[0] = x;
    r[1] = y;
    r[2] = z;
}
#define VSUB_0201ec14(d, a, b) do { UnkVec_0201ec14 t_; VSub_0201ec14(a, b, (s32 *)&t_); (d).x = t_.x; (d).y = t_.y; (d).z = t_.z; } while (0)

void Projectile_UpdatePathNode(UnkStruct_0201ec14 *p) {
    UnkVec_0201ec14 a;
    UnkVec_0201ec14 b;
    s32 cur = p->f9c;
    s32 next = Track_GetNextPathNode(gTrack, cur);
    s32 prev;

    VSUB_0201ec14(a, &p->pos, &gTrack->list->nodes[cur].pos);
    VSUB_0201ec14(b, &gTrack->list->nodes[next].pos, &gTrack->list->nodes[cur].pos);
    if (VEC_DotProduct(&a, &b) > 0) {
        p->f9c = next;
        return;
    }
    prev = Track_GetPrevPathNode(gTrack, cur);
    VSUB_0201ec14(a, &p->pos, &gTrack->list->nodes[prev].pos);
    VSUB_0201ec14(b, &gTrack->list->nodes[(u32)cur].pos, &gTrack->list->nodes[prev].pos);
    if (VEC_DotProduct(&a, &b) < 0) {
        p->f9c = prev;
    }
}

#pragma thumb reset

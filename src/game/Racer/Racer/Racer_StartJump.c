#include <nitro/types.h>

typedef struct { fx32 x, y, z; } Vec_02028bfc;

typedef struct {
    u8 pad0[0x4];
    Vec_02028bfc pos;
    u8 pad10[0xad0 - 0x10];
    s32 fad0;
    Vec_02028bfc fad4;
} UnkStruct_02028bfc;

#pragma thumb on

static inline void VecSub_02028bfc(const Vec_02028bfc *a, const Vec_02028bfc *b, Vec_02028bfc *r)
{
    r->z = a->z - b->z;
    r->y = a->y - b->y;
    r->x = a->x - b->x;
}

static inline void VecAdd_02028bfc(const Vec_02028bfc *a, const Vec_02028bfc *b, Vec_02028bfc *r)
{
    fx32 z = a->z + b->z;
    fx32 y = a->y + b->y;
    fx32 x = a->x + b->x;
    r->x = x;
    r->y = y;
    r->z = z;
}

void Racer_StartJump(UnkStruct_02028bfc *p, const Vec_02028bfc *a, const Vec_02028bfc *b)
{
    fx32 r[3];
    fx32 d[3];
    if (p->fad0 == 0) {
        p->fad0 = 1;
        VecSub_02028bfc(&p->pos, a, (Vec_02028bfc *)d);
        VecAdd_02028bfc(b, (Vec_02028bfc *)d, (Vec_02028bfc *)r);
        p->fad4.x = r[0];
        p->fad4.y = r[1];
        p->fad4.z = r[2];
    }
}

#pragma thumb reset

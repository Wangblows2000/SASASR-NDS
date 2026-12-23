#include <nitro/types.h>

typedef struct { s32 x, y, z; } Vec_02039958;

typedef struct {
    u8 pad0[0x14];
    void **f14;
} UnkStruct_02039958;

void ModelData_GetPackedBounds(void *self, u32 *a, s16 *b, s16 *c, s16 *d, s16 *e, s16 *f, s16 *g);

static inline void VSet(s32 *v, s32 x, s32 y, s32 z)
{
    v[0] = x;
    v[1] = y;
    v[2] = z;
}

static inline void VShl(s32 *r, const s32 *a, u32 n)
{
    VSet(r, a[0] << n, a[1] << n, a[2] << n);
}

static inline void VAdd(Vec_02039958 *a, const Vec_02039958 *b)
{
    a->x += b->x;
    a->y += b->y;
    a->z += b->z;
}

#pragma thumb on
void Model_GetBoundingBox(UnkStruct_02039958 *o, Vec_02039958 *pos, Vec_02039958 *size)
{
    Vec_02039958 t2, t1, t4, t3;
    u32 sh;
    s16 a, b, c, d, e, f;
    ModelData_GetPackedBounds(*o->f14, &sh, &a, &b, &c, &d, &e, &f);
    {
        int s = sh;
        VSet((s32 *)&t1, a, b, c);
        VShl((s32 *)&t2, (s32 *)&t1, s);
        pos->x = t2.x;
        pos->y = t2.y;
        pos->z = t2.z;
        s = sh;
        VSet((s32 *)&t3, d, e, f);
        VShl((s32 *)&t4, (s32 *)&t3, s);
        size->x = t4.x;
        size->y = t4.y;
        size->z = t4.z;
    }
    VAdd(size, pos);
}
#pragma thumb reset

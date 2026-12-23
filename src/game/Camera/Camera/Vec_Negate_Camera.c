#include <nitro/types.h>

typedef struct { s32 x, y, z; } Vec_02011810;

static inline void VecSet(Vec_02011810 *d, s32 x, s32 y, s32 z)
{
    d->x = x;
    d->y = y;
    d->z = z;
}

void Vec_Negate_Camera(Vec_02011810 *d, const Vec_02011810 *s)
{
    VecSet(d, -s->x, -s->y, -s->z);
}

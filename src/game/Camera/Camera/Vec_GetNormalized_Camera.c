#include <nitro/types.h>

typedef struct { s32 x, y, z; } Vec_020117b4;

void VEC_Normalize(const Vec_020117b4 *a, Vec_020117b4 *b);

void Vec_GetNormalized_Camera(Vec_020117b4 *d, const Vec_020117b4 *s)
{
    Vec_020117b4 t;
    t.x = s->x;
    t.y = s->y;
    t.z = s->z;
    VEC_Normalize(&t, &t);
    d->x = t.x;
    d->y = t.y;
    d->z = t.z;
}

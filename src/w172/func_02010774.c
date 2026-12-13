#include <nitro/types.h>

typedef struct { s32 x, y, z; } Vec_02010774;

void func_02010774(Vec_02010774 *d, const Vec_02010774 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

#include <nitro/types.h>

typedef struct { s32 x, y, z; } Vec_0201032c;

void Vec_Assign_Camera(Vec_0201032c *d, const Vec_0201032c *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

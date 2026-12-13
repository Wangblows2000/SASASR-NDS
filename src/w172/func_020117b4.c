#include <nitro/types.h>

typedef struct { s32 x, y, z; } Vec_020117b4;

void func_020cdbe8(const Vec_020117b4 *a, Vec_020117b4 *b);

void func_020117b4(Vec_020117b4 *d, const Vec_020117b4 *s)
{
    Vec_020117b4 t;
    t.x = s->x;
    t.y = s->y;
    t.z = s->z;
    func_020cdbe8(&t, &t);
    d->x = t.x;
    d->y = t.y;
    d->z = t.z;
}

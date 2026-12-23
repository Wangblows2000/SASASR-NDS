#include <nitro/types.h>

typedef struct { s32 x, y, z; } Vec_0202cf00;

typedef struct {
    s32 f0;
    Vec_0202cf00 v;
    s32 state;
} UnkStruct_0202cf00;

#pragma thumb on
static inline void set_0202cf00(Vec_0202cf00 *p, s32 y, s32 z)
{
    p->y = y;
    p->z = z;
}

static inline void copy_0202cf00(Vec_0202cf00 *d, const Vec_0202cf00 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

BOOL Racer_UpdateSoundSource(void *unused, UnkStruct_0202cf00 *s, Vec_0202cf00 *v)
{
    Vec_0202cf00 tmp;
    if (v->z == 0) {
        return FALSE;
    }
    switch (s->state) {
    case 0:
        if (s->v.x != v->x || (u32)(s->v.y >> 12) >= 2000) {
            s->state = 2;
        } else {
            copy_0202cf00(&s->v, v);
        }
        break;
    case 1:
        s->f0 += 300;
        if (s->f0 >= 5000) {
            s->f0 = 5000;
            s->state = 0;
        }
        break;
    case 2:
        s->f0 -= 300;
        if (s->f0 <= 0) {
            s->f0 = 0;
            s->v.x = tmp.x;
            s->v.y = 0x7d0000;
            s->v.z = 0;
            tmp.y = 0x7d0000;
            *(volatile s32 *)&tmp.z = 0;
            if ((u32)(v->y >> 12) < ((u32)0x7d0000 >> 12)) {
                copy_0202cf00(&s->v, v);
                s->state = 1;
            }
            return TRUE;
        }
        break;
    }
    return FALSE;
}
#pragma thumb reset

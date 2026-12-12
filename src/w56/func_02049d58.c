#include <nitro/types.h>
#include "w56/vec.h"

typedef struct {
    u8 pad0[0x30];
    W56Vec vel;
    W56Vec pos;
    W56Vec target;
    W56Vec d;
} UnkStruct_02049d58;

static inline void w56_vcpy(W56Vec *o, const W56Vec *a) {
    o->x = a->x;
    o->y = a->y;
    o->z = a->z;
}

static inline void w56_vset(W56Vec *o, fx32 x, fx32 y, fx32 z) {
    o->x = x;
    o->y = y;
    o->z = z;
}

static inline void w56_vadd(const W56Vec *a, const W56Vec *b, W56Vec *o) {
    fx32 z = a->z + b->z;
    fx32 y = a->y + b->y;
    fx32 x = a->x + b->x;
    o->x = x;
    o->y = y;
    o->z = z;
}

static inline void w56_vsub(const W56Vec *a, const W56Vec *b, W56Vec *o) {
    fx32 z = a->z - b->z;
    fx32 y = a->y - b->y;
    fx32 x = a->x - b->x;
    o->x = x;
    o->y = y;
    o->z = z;
}

#pragma thumb on
void func_02049d58(UnkStruct_02049d58 *o, fx32 y, u32 n) {
    fx32 np[3];
    fx32 dv[3];
    fx32 d2[3];
    fx32 d[3];
    fx32 k;
    W56Vec *pp;
    W56Vec *p = (W56Vec *)np;
    w56_vset((W56Vec *)dv, 0, y, 0);
    pp = &o->pos;
    w56_vadd(pp, (W56Vec *)dv, (W56Vec *)np);
    w56_vsub(p, &o->pos, (W56Vec *)d);
    w56_vcpy(&o->d, (W56Vec *)d);
    if (n != 0) {
        w56_vcpy(&o->target, p);
        w56_vcpy(&o->vel, (W56Vec *)d);
        k = (n > 0) ? (fx32)((float)(n << 12) + 0.5f) : (fx32)((float)(n << 12) - 0.5f);
        o->vel.x = func_020cd8e8(o->vel.x, k);
        o->vel.y = func_020cd8e8(o->vel.y, k);
        o->vel.z = func_020cd8e8(o->vel.z, k);
    } else {
        w56_vsub(&o->target, &o->pos, (W56Vec *)d2);
        w56_vcpy(&o->d, (W56Vec *)d2);
        w56_vcpy(&o->target, p);
        w56_vcpy(&o->pos, &o->target);
        o->vel.x = 0;
        o->vel.y = 0;
        o->vel.z = 0;
    }
}
#pragma thumb reset

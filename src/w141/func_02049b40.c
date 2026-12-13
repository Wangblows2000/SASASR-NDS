#include <nitro/types.h>
#include "w56/vec.h"

typedef struct {
    u8 pad0[0x30];
    W56Vec vel;
    W56Vec cur;
    W56Vec target;
} UnkStruct_02049b40;

static inline void w56_vcpy(W56Vec *o, const W56Vec *a) {
    o->x = a->x;
    o->y = a->y;
    o->z = a->z;
}

static inline void w56_vsub(const W56Vec *a, const W56Vec *b, W56Vec *o) {
    fx32 z = a->z - b->z;
    fx32 y = a->y - b->y;
    fx32 x = a->x - b->x;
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

static inline void w56_vset(W56Vec *o, fx32 x, fx32 y, fx32 z) {
    o->x = x;
    o->y = y;
    o->z = z;
}

static inline fx32 w56_wrap(fx32 a) {
    fx32 r = a % 0x6488;
    if (r > 0x6488 / 2) {
        r = -(0x6488 - r);
    }
    return r;
}

#pragma thumb on
void func_02049b40(UnkStruct_02049b40 *o, fx32 x, fx32 y, fx32 z, u32 n) {
    fx32 v[3];
    fx32 d[3];
    fx32 e[3];
    fx32 k;
    w56_vset((W56Vec *)v, x, y, z);
    if (n != 0) {
        o->target.x = v[0];
        o->target.y = v[1];
        o->target.z = v[2];
        w56_vsub((W56Vec *)v, &o->cur, (W56Vec *)d);
        d[0] = w56_wrap(d[0]);
        d[1] = w56_wrap(d[1]);
        d[2] = w56_wrap(d[2]);
        {
            fx32 z = o->cur.z + d[2];
            fx32 y = o->cur.y + d[1];
            fx32 x = o->cur.x + d[0];
            e[0] = x;
            e[1] = y;
            e[2] = z;
        }
        w56_vcpy(&o->target, (W56Vec *)e);
        o->cur.x = w56_wrap(o->cur.x);
        o->cur.y = w56_wrap(o->cur.y);
        o->cur.z = w56_wrap(o->cur.z);
        w56_vcpy(&o->vel, (W56Vec *)d);
        k = (n > 0) ? (fx32)((float)(n << 12) + 0.5f) : (fx32)((float)(n << 12) - 0.5f);
        o->vel.x = func_020cd8e8(o->vel.x, k);
        o->vel.y = func_020cd8e8(o->vel.y, k);
        o->vel.z = func_020cd8e8(o->vel.z, k);
    } else {
        o->target.x = v[0];
        o->target.y = v[1];
        o->target.z = v[2];
        o->cur.x = v[0];
        o->cur.y = v[1];
        o->cur.z = v[2];
        o->vel.x = 0;
        o->vel.y = 0;
        o->vel.z = 0;
    }
}
#pragma thumb reset

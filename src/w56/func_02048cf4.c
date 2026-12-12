#include <nitro/types.h>
#include "w56/vec.h"

typedef struct {
    s32 count;
    u8 pad4[0x10];
    W56Vec f14;
    u8 pad20[0xc];
    W56Vec step;
    u8 pad38[0x10];
    W56Vec prev;
} UnkStruct_02048cf4;

extern W56Vec data_02107b84;

static inline void w56_vsub(const W56Vec *a, const W56Vec *b, W56Vec *o) {
    fx32 z = a->z - b->z;
    fx32 y = a->y - b->y;
    fx32 x = a->x - b->x;
    o->x = x;
    o->z = z;
    o->y = y;
}

static inline void w56_vcpy(W56Vec *o, const W56Vec *a) {
    o->x = a->x;
    o->y = a->y;
    o->z = a->z;
}

#pragma thumb on
void func_02048cf4(UnkStruct_02048cf4 *o, W56Vec *t, fx32 speed) {
    fx32 d[3];
    fx32 s[3];
    fx32 dist;
    fx32 n;
    s32 r;
    if (speed == 0) {
        w56_vcpy(&o->prev, t);
        w56_vcpy(&o->step, &data_02107b84);
        o->count = 0;
        return;
    }
    w56_vsub(t, &o->prev, (W56Vec *)d);
    dist = func_020cdcfc(t, &o->prev);
    r = 0;
    w56_vcpy(&o->f14, t);
    w56_vcpy(&o->step, &data_02107b84);
    o->count = 0;
    if (dist != 0) {
        n = func_020cd8e8(dist, speed);
        s[0] = func_020cd8e8(d[0], n);
        s[1] = func_020cd8e8(d[1], n);
        s[2] = func_020cd8e8(d[2], n);
        w56_vcpy(&o->step, (W56Vec *)s);
        o->count = n >> 12;
        if ((n & (s32)0xfffff000) > 0) r = 1;
        o->count += r;
        if (o->count == 0) o->count = 1;
    }
}
#pragma thumb reset

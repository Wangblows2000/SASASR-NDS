#ifndef W56_ELEM_H
#define W56_ELEM_H
/* 0xcc-byte element (array of 2 inside the 0x200 object built by func_02048f14). */
#include <nitro/types.h>
#include "w56/vec.h"
#ifdef __cplusplus
extern "C" {
#endif

typedef struct { u32 v; } W56Hash;

typedef struct {
    W56Vec a, b, c, d;
} W56ElemSet;

typedef struct {
    W56ElemSet s0;
    W56ElemSet s1;
    W56Vec f60;
    fx32 m[9];
    W56Vec scale;
    s32 f9c, fa0, fa4;
    u8 *fa8;
    s32 fac, fb0;
    void **fb4;
    W56Hash fb8;
    s32 fbc, fc0;
    u32 *fc4;
    s32 fc8;
} W56Elem;

extern W56Vec data_02107b84;
void func_020cc6a8(fx32 *m);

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

static inline void w56_vsub(const W56Vec *a, const W56Vec *b, W56Vec *o) {
    fx32 z = a->z - b->z;
    fx32 y = a->y - b->y;
    fx32 x = a->x - b->x;
    o->x = x;
    o->y = y;
    o->z = z;
}

static inline void w56_set_init(W56ElemSet *s) {
    w56_vcpy(&s->a, &data_02107b84);
    w56_vcpy(&s->b, &data_02107b84);
    w56_vcpy(&s->c, &data_02107b84);
}

/* d/z: caller-owned fx32[3] temporaries (kept on the stack like the original inline temps) */
static inline void w56_set_reset(W56ElemSet *s, fx32 *d, fx32 *z) {
    w56_vset((W56Vec *)z, 0, 0, 0);
    w56_vsub(&s->c, &s->b, (W56Vec *)d);
    w56_vcpy(&s->d, (W56Vec *)d);
    w56_vcpy(&s->c, (W56Vec *)z);
    w56_vcpy(&s->b, (W56Vec *)z);
    w56_vcpy(&s->a, (W56Vec *)z);
}

#ifdef __cplusplus
}
#endif
#endif

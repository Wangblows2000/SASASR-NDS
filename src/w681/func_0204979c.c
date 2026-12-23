#include <nitro/types.h>
#include "w56/elem.h"

extern void *data_021145c4;
void *func_020383d0(W56Hash h, const char *name, u32 res, W56Hash h2, u8 a, u8 b);
u32 func_0203b000(void *h, const char *s);
u8 *func_02039478(void *res, ...);
void func_020051b0(void *, void *);

static inline W56Hash NoneH_0204979c(void) {
    W56Hash h;
    h.v = -1;
    return h;
}

#pragma thumb on
void func_0204979c(W56Elem *o, W56Hash h, const char *name, W56Hash x) {
    void *res;
    fx32 z[3];
    fx32 one[3];
    fx32 z1[3];
    fx32 z2[3];
    fx32 d1[3];
    fx32 d2[3];
    o->fb8.v = h.v;
    o->fa0 = 5;
    res = func_020383d0(o->fb8, name, 0, NoneH_0204979c(), 0, 0);
    o->fa4 = func_0203b000(&o->fa4, name);
    o->fa8 = func_02039478(res);
    o->fa8[0xe] = 2;
    if (res != 0) {
        func_020051b0(data_021145c4, res);
    }
    o->f9c = x.v;
    w56_vset((W56Vec *)z, 0, 0, 0);
    w56_vcpy(&o->f60, (W56Vec *)z);
    w56_vset((W56Vec *)one, 0x1000, 0x1000, 0x1000);
    w56_vcpy(&o->scale, (W56Vec *)one);
    func_020cc6a8(o->m);
    w56_set_reset(&o->s0, d1, z1);
    w56_set_reset(&o->s1, d2, z2);
}
#pragma thumb reset

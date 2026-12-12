#include <nitro/types.h>
#include "w56/elem.h"

void *func_02038338(u32 size);

#pragma thumb on
W56Elem *func_020494dc(W56Elem *o) {
    fx32 z[3];
    fx32 one[3];
    fx32 z1[3];
    fx32 z2[3];
    fx32 d1[3];
    fx32 d2[3];
    w56_set_init(&o->s0);
    w56_set_init(&o->s1);
    o->f9c = -1;
    o->fa0 = 5;
    o->fa4 = -1;
    o->fa8 = 0;
    o->fac = 0;
    o->fb0 = 4;
    o->fb4 = func_02038338(o->fb0 * 4);
    o->fb8.v = -1;
    o->fbc = 0;
    o->fc0 = 0;
    o->fc4 = 0;
    o->fc8 = -1;
    w56_vset((W56Vec *)z, 0, 0, 0);
    w56_vcpy(&o->f60, (W56Vec *)z);
    w56_vset((W56Vec *)one, 0x1000, 0x1000, 0x1000);
    w56_vcpy(&o->scale, (W56Vec *)one);
    func_020cc6a8(o->m);
    w56_set_reset(&o->s0, d1, z1);
    w56_set_reset(&o->s1, d2, z2);
    return o;
}
#pragma thumb reset

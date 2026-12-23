#include <nitro/types.h>
#include "w56/elem.h"

extern void *gAssetCache;
void *ModelData_Load(W56Hash h, const char *name, u32 res, W56Hash h2, u8 a, u8 b);
u32 NameHash_FromString(void *h, const char *s);
u8 *Model_Create(void *res, ...);
void AssetCache_Release(void *, void *);

static inline W56Hash NoneH_0204979c(void) {
    W56Hash h;
    h.v = -1;
    return h;
}

#pragma thumb on
void FrontEndModel_Load(W56Elem *o, W56Hash h, const char *name, W56Hash x) {
    void *res;
    fx32 z[3];
    fx32 one[3];
    fx32 z1[3];
    fx32 z2[3];
    fx32 d1[3];
    fx32 d2[3];
    o->fb8.v = h.v;
    o->fa0 = 5;
    res = ModelData_Load(o->fb8, name, 0, NoneH_0204979c(), 0, 0);
    o->fa4 = NameHash_FromString(&o->fa4, name);
    o->fa8 = Model_Create(res);
    o->fa8[0xe] = 2;
    if (res != 0) {
        AssetCache_Release(gAssetCache, res);
    }
    o->f9c = x.v;
    w56_vset((W56Vec *)z, 0, 0, 0);
    w56_vcpy(&o->f60, (W56Vec *)z);
    w56_vset((W56Vec *)one, 0x1000, 0x1000, 0x1000);
    w56_vcpy(&o->scale, (W56Vec *)one);
    MTX_Identity33_(o->m);
    w56_set_reset(&o->s0, d1, z1);
    w56_set_reset(&o->s1, d2, z2);
}
#pragma thumb reset

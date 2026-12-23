#include <nitro/types.h>
#pragma thumb on
typedef struct {
    u8 pad[0xa4];
    void *fa4;
    u8 pada8[0x10];
    void *fb8;
    s32 fbc;
    u8 padc0[4];
    void *fc4;
} UnkEnt_0204a04c;
typedef struct { s32 n; s32 cap; void **data; } UnkArrA_0204a04c;
typedef struct { s32 n; s32 cap; UnkEnt_0204a04c **data; } UnkArrB_0204a04c;
typedef struct { UnkArrA_0204a04c a; UnkArrB_0204a04c b; s32 f18; } UnkStruct_0204a04c;
extern void *gResourceManager;
void NNS_G3dResDefaultSetup(void *);
void *ResourceManager_GetResource(void *, void *, void *);
void *NNS_G3dGetTex(void *);
void *NNS_G3dGetMdlSet(void *);
void NNS_G3dBindMdlSet(void *, void *);
void ResourceManager_ReleaseResource(void *, void *, void *);
void TextureSetupQueue_Update(UnkStruct_0204a04c *o) {
    void *h;
    UnkEnt_0204a04c *e;
    void *r;
    s32 i;
    if (o->f18 > 0) {
        NNS_G3dResDefaultSetup(o->a.data[0]);
        h = o->a.data[0];
        e = o->b.data[0];
        if (h == e->fc4) {
            r = ResourceManager_GetResource(gResourceManager, e->fb8, e->fa4);
            h = NNS_G3dGetTex(h);
            NNS_G3dBindMdlSet(NNS_G3dGetMdlSet(r), h);
            ResourceManager_ReleaseResource(gResourceManager, e->fb8, e->fa4);
            e->fbc--;
        }
        o->b.n--;
        for (i = 0; i < o->b.n; i++) {
            o->b.data[i] = o->b.data[i + 1];
        }
        o->a.n--;
        for (i = 0; i < o->a.n; i++) {
            o->a.data[i] = o->a.data[i + 1];
        }
        o->f18--;
    }
}
#pragma thumb reset

#include <nitro/types.h>
#include "game/Menu/TextureSetupQueue.h"
#include "engine/Resource/ResourceManager.h"
#include "game/Racer/Racer.h"
#include "libs/NitroSystem/g3d/kernel.h"
#include "libs/NitroSystem/g3d/res_struct_accessor.h"
#include "libs/NitroSystem/g3d/util.h"

#pragma thumb on
void *_Znam(u32 size);
UnkStruct_0204a024 *TextureSetupQueue_ctor(UnkStruct_0204a024 *o) {
    o->a.n = 0;
    o->a.cap = 6;
    o->a.data = _Znam(o->a.cap * 4);
    o->b.n = 0;
    o->b.cap = 6;
    o->b.data = _Znam(o->b.cap * 4);
    o->f18 = 0;
    return o;
}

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
            r = ((void * (*)(void *, void *, void *))ResourceManager_GetResource)(gResourceManager, e->fb8, e->fa4);
            h = (void *)NNS_G3dGetTex(h);
            NNS_G3dBindMdlSet((UnkMdlSet_020c5e68 *)NNS_G3dGetMdlSet(r), h);
            ((void (*)(void *, void *, void *))ResourceManager_ReleaseResource)(gResourceManager, e->fb8, e->fa4);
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


#include <nitro/types.h>

#pragma thumb on

extern u8 WeatherParticles_vtable[];
extern u8 gAssetCache[];
extern u8 Drawable_vtable[];
extern u8 gRenderList[];

typedef struct {
    void *vt;
    u8 pad4[0x1c];
    void *f20;
} UnkStruct_0203bb24;

void AssetCache_Release(void *, void *);
void RenderList_Remove(void *, void *);

UnkStruct_0203bb24 *WeatherParticles_dtor(UnkStruct_0203bb24 *p) {
    p->vt = WeatherParticles_vtable;
    if (p->f20 != NULL) {
        AssetCache_Release(*(void **)gAssetCache, p->f20);
    }
    p->vt = Drawable_vtable;
    RenderList_Remove(*(void **)gRenderList, p);
    return p;
}

#pragma thumb reset

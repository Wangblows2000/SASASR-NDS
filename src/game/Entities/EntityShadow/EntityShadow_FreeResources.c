#include <nitro/types.h>

#pragma thumb on

typedef struct UnkStruct_021151c8 {
    void *f0;
    u32 f4;
    void *f8;
} UnkStruct_021151c8;

extern UnkStruct_021151c8 sShadowResources;
extern void *gAssetCache;
void AssetCache_Release(void *p, void *q);
void _ZdaPv(void *p);

void EntityShadow_FreeResources(void) {
    if (sShadowResources.f0 != NULL) {
        AssetCache_Release(gAssetCache, sShadowResources.f0);
    }
    if (sShadowResources.f8 != NULL) {
        _ZdaPv(sShadowResources.f8);
        sShadowResources.f8 = NULL;
    }
}

#pragma thumb reset

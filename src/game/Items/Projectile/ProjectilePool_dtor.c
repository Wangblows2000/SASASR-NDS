#include <nitro/types.h>
typedef struct {
    void *units[12];
    void *res[0x15];
} UnkStruct_0201f300;
extern void *gAssetCache;
void AssetCache_Release(void *a, void *b);

#pragma thumb on
UnkStruct_0201f300 *ProjectilePool_dtor(UnkStruct_0201f300 *p) {
    int i;
    for (i = 0; i < 0x15; i++) {
        if (p->res[i] != NULL) {
            AssetCache_Release(gAssetCache, p->res[i]);
        }
    }
    return p;
}
#pragma thumb reset

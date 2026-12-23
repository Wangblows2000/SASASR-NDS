#include <nitro/types.h>

typedef struct {
    s32 f0;
    void *f4;
} UnkEnt_0202e3b8;

typedef struct {
    UnkEnt_0202e3b8 tab[32];
    u8 pad100[0x118 - 0x100];
    u8 f118;
    u8 f119;
} UnkStruct_0202e3b8;

typedef struct {
    s32 f0;
    void **f4;
} UnkGlob_0202e3b8;

extern void *gAssetCache;
extern UnkGlob_0202e3b8 sSharedAnimBuffers;

void RacerAnimator_ReleaseSharedAnims(UnkStruct_0202e3b8 *);
void AssetCache_Release(void *, void *);
void _ZdaPv(void *);

#pragma thumb on
UnkStruct_0202e3b8 *RacerAnimator_dtor(UnkStruct_0202e3b8 *o)
{
    s32 i;
    if (o->f118 != 0) {
        RacerAnimator_ReleaseSharedAnims(o);
    }
    for (i = 0; i < 32; i++) {
        if (o->tab[i].f4 != NULL) {
            AssetCache_Release(gAssetCache, o->tab[i].f4);
        }
    }
    if (o->f119 != 0) {
        for (i = 0; i < 8; i++) {
            _ZdaPv(sSharedAnimBuffers.f4[i]);
        }
        _ZdaPv(sSharedAnimBuffers.f4);
        sSharedAnimBuffers.f4 = NULL;
    }
    return o;
}
#pragma thumb reset

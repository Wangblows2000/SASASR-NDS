#include <nitro/types.h>

#pragma thumb on

extern u8 ASFXProp_vtable[];
extern u8 gAssetCache[];
extern u8 gRenderList[];

typedef struct UnkObj_0203b674 {
    void (**vt)(struct UnkObj_0203b674 *);
} UnkObj_0203b674;

typedef struct {
    void *vt;
    u8 pad4[0x3c];
    UnkObj_0203b674 *f40;
    u8 pad44[0x10];
    void *f54[7];
    void *f70[7];
} UnkStruct_0203b674;

void AssetCache_Release(void *, void *);
void RenderList_RemoveUnchecked(void *, void *);
void Entity_dtorBase(void *);
void _ZdlPv(void *);

UnkStruct_0203b674 *ASFXProp_deletingDtor(UnkStruct_0203b674 *p) {
    int i;
    p->vt = ASFXProp_vtable;
    for (i = 0; i < 7; i++) {
        if (p->f54[i] != NULL) {
            AssetCache_Release(*(void **)gAssetCache, p->f54[i]);
        }
    }
    for (i = 0; i < 7; i++) {
        if (p->f70[i] != NULL) {
            AssetCache_Release(*(void **)gAssetCache, p->f70[i]);
        }
    }
    RenderList_RemoveUnchecked(*(void **)gRenderList, p->f40);
    if (p->f40 != NULL) {
        p->f40->vt[1](p->f40);
    }
    p->f40 = NULL;
    Entity_dtorBase(p);
    _ZdlPv(p);
    return p;
}

#pragma thumb reset

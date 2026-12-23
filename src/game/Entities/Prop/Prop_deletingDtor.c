#include <nitro/types.h>

#pragma thumb on

extern u8 Prop_vtable[];
extern u8 gAssetCache[];
extern u8 gRenderList[];

typedef struct UnkObj_0201f5a4 {
    void (**vt)(struct UnkObj_0201f5a4 *);
} UnkObj_0201f5a4;

typedef struct {
    void *vt;
    u8 pad4[0x3c];
    UnkObj_0201f5a4 *f40;
    u8 pad44[0x18];
    void *f5c;
    void *f60;
} UnkStruct_0201f5a4;

void AssetCache_Release(void *, void *);
void RenderList_RemoveUnchecked(void *, void *);
void Entity_dtorBase(void *);
void _ZdlPv(void *);

UnkStruct_0201f5a4 *Prop_deletingDtor(UnkStruct_0201f5a4 *p) {
    p->vt = Prop_vtable;
    if (p->f5c != NULL) {
        AssetCache_Release(*(void **)gAssetCache, p->f5c);
    }
    if (p->f60 != NULL) {
        AssetCache_Release(*(void **)gAssetCache, p->f60);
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

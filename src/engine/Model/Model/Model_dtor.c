#include <nitro/types.h>

#pragma thumb on

typedef struct UnkStruct_02039888_Ent {
    void *p;
    u32 unk4;
} UnkStruct_02039888_Ent;

typedef struct UnkStruct_02039888 {
    void *vtbl;
    u8 unk4[0xc];
    void *unk10;
    UnkStruct_02039888_Ent *ents;
    u8 unk18[0x4];
    s32 count;
} UnkStruct_02039888;

extern u8 Model_vtable[];
extern u8 Drawable_vtable[];
extern void *gAssetCache;
extern void *gRenderList;
extern void AnimPlayer_dtor(void *p);
extern void _ZdlPv(void *p);
extern void _ZdaPv(void *p);
extern void AssetCache_Release(void *ctx, void *p);
extern void RenderList_Remove(void *ctx, void *p);

UnkStruct_02039888 *Model_dtor(UnkStruct_02039888 *self) {
    void *p;
    s32 i;
    self->vtbl = Model_vtable;
    p = self->unk10;
    if (p != 0) {
        AnimPlayer_dtor(p);
        _ZdlPv(p);
    }
    for (i = 0; i < self->count; i++) {
        if (self->ents[i].p != 0) AssetCache_Release(gAssetCache, self->ents[i].p);
    }
    _ZdaPv(self->ents);
    self->vtbl = Drawable_vtable;
    RenderList_Remove(gRenderList, self);
    return self;
}

#pragma thumb reset

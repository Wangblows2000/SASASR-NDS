#include <nitro/types.h>
#include <w1/handle.h>

#pragma thumb on

typedef struct UnkStruct_func_020031ec {
    void *vtbl;
    u8 unk4[0xc];
    UnkStruct_Handle4 unk10;
    UnkStruct_Handle4 unk14;
    u8 unk18;
} UnkStruct_func_020031ec;

extern u8 ModelAnim_vtable[];
extern u32 gResourceManager;
void ResourceManager_ReleaseResource(u32 ctx, UnkStruct_Handle4 a, UnkStruct_Handle4 b);
void _ZdlPv(void *p);

UnkStruct_func_020031ec *ModelAnim_dtor(UnkStruct_func_020031ec *self) {
    self->vtbl = ModelAnim_vtable;
    if (self->unk18 == 0) {
        ResourceManager_ReleaseResource(gResourceManager, self->unk10, self->unk14);
    }

    return self;
}

#pragma thumb reset

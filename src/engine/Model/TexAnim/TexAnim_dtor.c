#include <nitro/types.h>
#include <w1/handle.h>

#pragma thumb on

typedef struct UnkStruct_func_0200505c {
    void *vtbl;
    u8 unk4[0xc];
    UnkStruct_Handle4 unk10;
    UnkStruct_Handle4 unk14;
} UnkStruct_func_0200505c;

extern u8 TexAnim_vtable[];
extern u32 gResourceManager;
void ResourceManager_ReleaseResource(u32 ctx, UnkStruct_Handle4 a, UnkStruct_Handle4 b);
void _ZdlPv(void *p);

UnkStruct_func_0200505c *TexAnim_dtor(UnkStruct_func_0200505c *self) {
    self->vtbl = TexAnim_vtable;
    ResourceManager_ReleaseResource(gResourceManager, self->unk10, self->unk14);

    return self;
}

#pragma thumb reset

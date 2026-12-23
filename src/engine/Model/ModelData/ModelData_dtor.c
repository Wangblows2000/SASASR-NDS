#include <nitro/types.h>
#include <w1/handle.h>

#pragma thumb on

typedef struct UnkStruct_0203862c {
    void *vtbl;
    u8 unk4[0x20];
    UnkStruct_Handle4 unk24;
    UnkStruct_Handle4 unk28;
} UnkStruct_0203862c;

extern u8 ModelData_vtable[];
extern u32 gResourceManager;
void ResourceManager_ReleaseResource(u32 ctx, UnkStruct_Handle4 a, UnkStruct_Handle4 b);
void _ZdlPv(void *p);

UnkStruct_0203862c *ModelData_dtor(UnkStruct_0203862c *self) {
    self->vtbl = ModelData_vtable;
    ResourceManager_ReleaseResource(gResourceManager, self->unk24, self->unk28);
    return self;
}

#pragma thumb reset

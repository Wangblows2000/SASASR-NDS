#include <nitro/types.h>
#include <w1/handle.h>

#pragma thumb on

typedef struct UnkStruct_02038654 {
    void *vtbl;
    u8 unk4[0x20];
    UnkStruct_Handle4 unk24;
    UnkStruct_Handle4 unk28;
} UnkStruct_02038654;

extern u8 ModelData_vtable[];
extern u32 gResourceManager;
void ResourceManager_ReleaseResource(u32 ctx, UnkStruct_Handle4 a, UnkStruct_Handle4 b);
void _ZdlPv(void *p);

UnkStruct_02038654 *ModelData_deletingDtor(UnkStruct_02038654 *self) {
    self->vtbl = ModelData_vtable;
    ResourceManager_ReleaseResource(gResourceManager, self->unk24, self->unk28);
    _ZdlPv(self);
    return self;
}

#pragma thumb reset

#include <nitro/types.h>
#include <w1/handle.h>

#pragma thumb on

typedef struct UnkStruct_0203a6a8 {
    void *vtbl;
    u8 unk4[0x8];
    s32 unkC;
    u8 unk10[0x8];
    s32 unk18;
    s32 unk1c;
    UnkStruct_Handle4 unk20;
    UnkStruct_Handle4 unk24;
    UnkStruct_Handle4 unk28;
    UnkStruct_Handle4 unk2c;
    u8 unk30;
} UnkStruct_0203a6a8;

extern u8 Texture_vtable[];
extern u32 gResourceManager;
void ResourceManager_ReleaseResource(u32 ctx, UnkStruct_Handle4 a, UnkStruct_Handle4 b);
void _ZdlPv(void *p);

UnkStruct_0203a6a8 *Texture_deletingDtor(UnkStruct_0203a6a8 *self) {
    self->vtbl = Texture_vtable;
    if (self->unk18 != -1) {
        self->unk18 = -1;
        self->unk1c = -1;
    }
    if (self->unk30) {
        ResourceManager_ReleaseResource(gResourceManager, self->unk20, self->unk24);
        if (self->unkC != 7) ResourceManager_ReleaseResource(gResourceManager, self->unk20, self->unk2c);
        if (self->unkC == 5) ResourceManager_ReleaseResource(gResourceManager, self->unk20, self->unk28);
    }
    _ZdlPv(self);
    return self;
}

#pragma thumb reset

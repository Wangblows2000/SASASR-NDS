// cc: dsi/1.1 (does not match 2.0/sp2p3)
#include <nitro/types.h>
#include <w1/handle.h>

#pragma thumb on

typedef struct UnkStruct_02003250_Data {
    u8 unk0[8];
    u32 unk8;
    u8 unkC[1];
} UnkStruct_02003250_Data;

typedef struct UnkStruct_02003250 {
    void *vtbl;
    u8 unk4[8];
    UnkStruct_02003250_Data *unkC;
    UnkStruct_Handle4 unk10;
    UnkStruct_Handle4 unk14;
    u8 unk18[8];
    u8 *unk20;
    u32 unk24;
    u32 *unk28;
    u32 unk2C;
    u32 *unk30;
    u32 unk34;
} UnkStruct_02003250;

extern u32 gResourceManager;
void ResourceManager_ReadResource(u32 ctx, UnkStruct_Handle4 a, UnkStruct_Handle4 b, UnkStruct_02003250_Data *d, u32 c, u32 e);

void ModelAnim_ReadInto(UnkStruct_02003250 *self, UnkStruct_02003250_Data *d, u32 c) {
    ResourceManager_ReadResource(gResourceManager, self->unk10, self->unk14, d, c, 0);
    self->unkC = d;
    self->unk20 = d->unkC + d->unk8 * 0x48;
    self->unk24 = *(u32 *)self->unk20;
    self->unk20 += 4;
    self->unk28 = (u32 *)(((u32)(self->unk20 + self->unk24) + 3) & ~3);
    self->unk2C = *self->unk28;
    self->unk28++;
    self->unk30 = self->unk28 + self->unk2C;
    self->unk34 = *self->unk30;
    self->unk30++;
}

#pragma thumb reset

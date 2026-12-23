#include <nitro/types.h>

#pragma thumb on

typedef struct UnkStruct_02038900_Sub {
    u8 unk0[0xc];
    u32 unkC;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
    s16 unk18;
    s16 unk1a;
} UnkStruct_02038900_Sub;

typedef struct UnkStruct_02038900 {
    u8 unk0[0x20];
    UnkStruct_02038900_Sub *sub;
} UnkStruct_02038900;

void ModelData_GetPackedBounds(UnkStruct_02038900 *self, u32 *a, s16 *b, s16 *c, s16 *d, s16 *e, s16 *f, s16 *g) {
    *a = self->sub->unkC;
    *b = self->sub->unk10;
    *c = self->sub->unk12;
    *d = self->sub->unk14;
    *e = self->sub->unk16;
    *f = self->sub->unk18;
    *g = self->sub->unk1a;
}

#pragma thumb reset

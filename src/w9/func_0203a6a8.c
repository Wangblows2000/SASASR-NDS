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

extern u8 data_02107c18[];
extern u32 data_021145cc;
void func_02005c60(u32 ctx, UnkStruct_Handle4 a, UnkStruct_Handle4 b);
void func_02038344(void *p);

UnkStruct_0203a6a8 *func_0203a6a8(UnkStruct_0203a6a8 *self) {
    self->vtbl = data_02107c18;
    if (self->unk18 != -1) {
        self->unk18 = -1;
        self->unk1c = -1;
    }
    if (self->unk30) {
        func_02005c60(data_021145cc, self->unk20, self->unk24);
        if (self->unkC != 7) func_02005c60(data_021145cc, self->unk20, self->unk2c);
        if (self->unkC == 5) func_02005c60(data_021145cc, self->unk20, self->unk28);
    }
    func_02038344(self);
    return self;
}

#pragma thumb reset

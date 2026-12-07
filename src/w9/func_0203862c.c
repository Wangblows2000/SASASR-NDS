#include <nitro/types.h>
#include <w1/handle.h>

#pragma thumb on

typedef struct UnkStruct_0203862c {
    void *vtbl;
    u8 unk4[0x20];
    UnkStruct_Handle4 unk24;
    UnkStruct_Handle4 unk28;
} UnkStruct_0203862c;

extern u8 data_02107ba4[];
extern u32 data_021145cc;
void func_02005c60(u32 ctx, UnkStruct_Handle4 a, UnkStruct_Handle4 b);
void func_02038344(void *p);

UnkStruct_0203862c *func_0203862c(UnkStruct_0203862c *self) {
    self->vtbl = data_02107ba4;
    func_02005c60(data_021145cc, self->unk24, self->unk28);
    return self;
}

#pragma thumb reset

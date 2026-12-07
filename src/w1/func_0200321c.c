#include <nitro/types.h>
#include <w1/handle.h>

#pragma thumb on

typedef struct UnkStruct_func_0200321c {
    void *vtbl;
    u8 unk4[0xc];
    UnkStruct_Handle4 unk10;
    UnkStruct_Handle4 unk14;
    u8 unk18;
} UnkStruct_func_0200321c;

extern u8 data_021030e8[];
extern u32 data_021145cc;
void func_02005c60(u32 ctx, UnkStruct_Handle4 a, UnkStruct_Handle4 b);
void func_02038344(void *p);

UnkStruct_func_0200321c *func_0200321c(UnkStruct_func_0200321c *self) {
    self->vtbl = data_021030e8;
    if (self->unk18 == 0) {
        func_02005c60(data_021145cc, self->unk10, self->unk14);
    }
    func_02038344(self);
    return self;
}

#pragma thumb reset

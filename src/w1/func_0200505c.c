#include <nitro/types.h>
#include <w1/handle.h>

#pragma thumb on

typedef struct UnkStruct_func_0200505c {
    void *vtbl;
    u8 unk4[0xc];
    UnkStruct_Handle4 unk10;
    UnkStruct_Handle4 unk14;
} UnkStruct_func_0200505c;

extern u8 data_02103138[];
extern u32 data_021145cc;
void func_02005c60(u32 ctx, UnkStruct_Handle4 a, UnkStruct_Handle4 b);
void func_02038344(void *p);

UnkStruct_func_0200505c *func_0200505c(UnkStruct_func_0200505c *self) {
    self->vtbl = data_02103138;
    func_02005c60(data_021145cc, self->unk10, self->unk14);

    return self;
}

#pragma thumb reset

#include <nitro/types.h>

#pragma thumb on

extern u8 data_021082bc[];
extern u32 data_02117848;
void func_020436c4(u32, u32);
void func_02043708(void *);
void func_02043438(void *);
void func_02038344(void *);

typedef struct {
    void *vtbl;
    u8 pad4[4];
    u32 unk8;
    u8 padc[0x3194 - 0xc];
    u8 unk3194[0x31bc - 0x3194];
    u32 unk31bc;
    u32 unk31c0;
    u32 unk31c4;
    u32 unk31c8;
    u32 unk31cc;
} UnkStruct_020470d0;

UnkStruct_020470d0 *func_020470d0(UnkStruct_020470d0 *o) {
    o->vtbl = data_021082bc;
    func_020436c4(o->unk8, o->unk31cc);
    func_020436c4(o->unk8, o->unk31c8);
    func_020436c4(o->unk8, o->unk31c4);
    func_020436c4(o->unk8, o->unk31c0);
    func_020436c4(o->unk8, o->unk31bc);
    data_02117848 = 0;
    func_02043708(o->unk3194);
    func_02043438(o);
    func_02038344(o);
    return o;
}

#pragma thumb reset

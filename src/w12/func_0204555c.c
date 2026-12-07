#include <nitro/types.h>

#pragma thumb on

extern u8 data_02108274[];
extern u32 data_02117844;
void func_020436c4(u32, u32);
void func_02043708(void *);
void func_02043438(void *);
void func_02038344(void *);

typedef struct {
    void *vtbl;
    u8 pad4[4];
    u32 unk8;
    u8 padc[0x3194 - 0xc];
    u8 unk3194[0x31ac - 0x3194];
    u32 unk31ac;
    u32 unk31b0;
    u32 unk31b4;
    u32 unk31b8;
    u8 pad31bc[0x3efc - 0x31bc];
    u32 unk3efc;
} UnkStruct_020454f4;

UnkStruct_020454f4 *func_0204555c(UnkStruct_020454f4 *o) {
    o->vtbl = data_02108274;
    func_020436c4(o->unk8, o->unk3efc);
    func_020436c4(o->unk8, o->unk31b8);
    func_020436c4(o->unk8, o->unk31b4);
    func_020436c4(o->unk8, o->unk31b0);
    func_020436c4(o->unk8, o->unk31ac);
    data_02117844 = 0;
    func_02043708(o->unk3194);
    func_02043438(o);
    func_02038344(o);
    return o;
}

#pragma thumb reset

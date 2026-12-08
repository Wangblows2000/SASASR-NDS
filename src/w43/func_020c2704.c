#include <nitro/types.h>
#include <w43/rnd.h>

#pragma thumb on

typedef struct UnkStruct_020c2704 {
    u8 pad0[0x70];
    u32 unk70;
    u32 unk74;
    u32 unk78;
    u32 unk7c;
    u32 unk80;
    u32 unk84;
    u16 unk88;
    u16 unk8a;
    u32 unk8c;
    u32 unk90;
    u16 unk94;
} UnkStruct_020c2704;

extern u8 data_021258cc[];
extern u8 data_021251cc[];
void func_020d50b8(u32 val, void *dst, u32 size);
void func_020c42a0(UnkStruct_020c2704 *o);

void func_020c2704(UnkStruct_020c2704 *o) {
    int i;
    func_020c42a0(o);
    o->unk80 = 0;
    o->unk84 = 0;
    o->unk88 = 0;
    o->unk8a = 0;
    o->unk8c = 0;
    o->unk90 = 0;
    o->unk70 = 0;
    o->unk74 = 0;
    o->unk78 = 0;
    o->unk7c = 0;
    o->unk94 = 0;
    data_0212513c.idx = 0;
    *(u16 *)&data_02113a38 = 0xfffe;
    for (i = 0; i < 32; i++) {
        func_020d50b8(-1, data_021258cc + i * 32 + 0x10, 0x10);
    }
    data_0212513c.stackTop = 0;
    data_0212513c.count = 0;
    func_020d50b8(0, data_021251cc, 0x100);
    data_0212513c.flag = 0;
}

#pragma thumb reset

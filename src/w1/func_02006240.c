// cc: dsi/1.1 (does not match 2.0/sp2p3)
#include <nitro/types.h>

#pragma thumb on

typedef struct UnkStruct_02006240 {
    u32 unk0;
    u16 unk4;
    u16 unk6;
    u32 unk8;
    u8 unkC[0x201];
    u8 unk20D;
    u8 unk20E;
} UnkStruct_02006240;

u32 func_020c9580(void);
void func_020c9604(u16 a);
void func_020d7dd8(void);

void func_02006240(UnkStruct_02006240 *self) {
    u32 r;
    self->unk20D = 0;
    r = func_020c9580();
    func_020c9604(self->unk4);
    if (r != 0) {
        self->unk20E = 1;
        self->unk8 = r;
    }
    func_020d7dd8();
}

#pragma thumb reset

// cc: dsi/1.1 (does not match 2.0/sp2p3)
#include <nitro/types.h>

#pragma thumb on

typedef struct UnkStruct_02004c2c {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    u32 unkC;
    u32 unk10;
    u32 unk14;
    fx32 unk18;
    u32 unk1C;
    u8 unk20;
    fx32 unk24;
    fx32 unk28;
    u32 unk2C;
    u8 unk30;
    u8 unk31[0x6b];
    u32 unk9C;
    u32 unkA0;
    u32 unkA4;
} UnkStruct_02004c2c;

fx32 func_020ce1a4(fx32 a, fx32 b);
void func_020399f0(u32 a, fx32 *v);

void func_02004c2c(UnkStruct_02004c2c *self, u32 a, u32 b, u32 c) {
    self->unk9C = a;
    self->unkA0 = c;
    self->unkA4 = b;
    if (self->unk20 == 0) {
        self->unk8 = a;
        self->unk10 = 1;
        self->unkC = c;
        self->unk4 = 0;
        self->unk14 = 0;
        self->unk18 = func_020ce1a4(0x800, b);
        self->unk1C = b;
        self->unk20 = 0;
        if (self->unk8 != 0) {
            self->unk28 = 0x1000;
            self->unk2C = self->unk8;
            self->unk30 = 1;
            self->unk24 = 0;
            func_020399f0(self->unk0, &self->unk24);
            self->unk20 = 1;
        }
    }
}

#pragma thumb reset

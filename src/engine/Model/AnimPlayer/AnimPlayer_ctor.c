// cc: dsi/1.1 (does not match 2.0/sp2p3)
#include <nitro/types.h>

#pragma thumb on

typedef struct UnkStruct_02004a8c {
    u32 unk0;
    u8 unk4[0x1c];
    u8 unk20;
    fx32 unk24;
    fx32 unk28;
    fx32 unk2C;
    u8 unk30;
    u8 unk31[0x23];
    fx32 unk54;
    fx32 unk58;
    fx32 unk5C;
    u8 unk60;
    u8 unk61[3];
    u8 unk64;
    u8 unk65[0x23];
    fx32 unk88;
    fx32 unk8C;
    fx32 unk90;
    u8 unk94;
    u8 unk95[3];
    u8 unk98;
    u8 unk99[3];
    u32 unk9C;
} UnkStruct_02004a8c;

extern u8 sByteAngleTableReady;
extern fx32 sByteAngleTable[];
fx32 FX_Mul(fx32 a, fx32 b);

UnkStruct_02004a8c *AnimPlayer_ctor(UnkStruct_02004a8c *self, u32 a) {
    int i;

    self->unk0 = a;
    self->unk24 = 0;
    self->unk28 = 0x1000;
    self->unk2C = 0;
    self->unk30 = 1;
    self->unk54 = 0;
    self->unk58 = 0x1000;
    self->unk5C = 0;
    self->unk60 = 1;
    self->unk64 = 0;
    self->unk88 = 0;
    self->unk8C = 0x1000;
    self->unk90 = 0;
    self->unk94 = 1;
    self->unk98 = 0;
    self->unk9C = 0;
    if (!sByteAngleTableReady) {
        for (i = 0; i < 0x100; i++) {
            sByteAngleTable[i] = FX_Mul(i << 12, 0x65);
        }
        sByteAngleTableReady = 1;
    }
    self->unk20 = 0;
    return self;
}

#pragma thumb reset

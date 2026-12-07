#include <nitro/types.h>

#pragma thumb on

typedef struct UnkStruct_027e009c {
    u32 unk0;
    u32 unk4;
    u8 unk8[0x40];
    u32 unk48;
    u32 unk4c;
    u32 unk50;
} UnkStruct_027e009c;

typedef struct UnkStruct_027e011c {
    u32 unk0;
    u32 unk4;
    u8 unk8[0x24];
    s32 unk2c;
    s32 unk30;
    s32 unk34;
    s32 unk38;
    s32 unk3c;
    s32 unk40;
    s32 unk44;
    s32 unk48;
    s32 unk4c;
    s32 unk50;
    s32 unk54;
    s32 unk58;
    s32 unk5c;
    s32 unk60;
    s32 unk64;
} UnkStruct_027e011c;

extern UnkStruct_027e009c data_027e009c;
extern UnkStruct_027e011c data_027e011c;
extern u8 data_027e00f0[];
extern u8 data_027e00a4[];
extern u8 data_027e0124[];
extern void func_020ccd80(void *p);
extern void func_020cd1a0(void *p);
extern void func_020cc6a8(void *p);

void func_0203932c(void) {
    data_027e009c.unk0 = 0x33101610;
    data_027e009c.unk4 = 0;
    data_027e009c.unk48 = 2;
    data_027e009c.unk50 = 0x1b193217;
    data_027e011c.unk4 = 0x2d8b62d8;
    data_027e009c.unk4c = 0x7fff;
    func_020ccd80(data_027e00f0);
    func_020cd1a0(data_027e00a4);
    data_027e011c.unk2c = 0;
    data_027e011c.unk30 = 0;
    data_027e011c.unk34 = 0;
    func_020cc6a8(data_027e0124);
    data_027e011c.unk38 = 0x1000;
    data_027e011c.unk3c = 0x1000;
    data_027e011c.unk40 = 0x1000;
    data_027e011c.unk4c = 0;
    data_027e011c.unk48 = 0;
    data_027e011c.unk44 = 0;
    data_027e011c.unk58 = 0;
    data_027e011c.unk50 = 0;
    data_027e011c.unk54 = 0x1000;
    data_027e011c.unk60 = 0;
    data_027e011c.unk5c = 0;
    data_027e011c.unk64 = -0x1000;
}

#pragma thumb reset

#include <nitro/types.h>

#pragma thumb on

typedef struct UnkStruct_02039a48 {
    u8 pad0[0x2038];
    s32 unk2038;
    s32 unk203c;
    s32 unk2040;
    s32 unk2044;
    s32 unk2048;
    s32 unk204c;
    s32 unk2050;
    s32 unk2054;
    s32 unk2058;
    s32 unk205c;
    s32 unk2060;
    s32 unk2064;
    s32 unk2068;
    s32 unk206c;
    s32 unk2070;
    s32 unk2074;
    s32 unk2078;
    s32 unk207c;
    s32 unk2080;
    s32 unk2084;
    s32 unk2088;
    s32 unk208c;
    s32 unk2090;
    s32 unk2094;
    s32 unk2098;
    u8 unk209c;
} UnkStruct_02039a48;

typedef struct UnkStruct_027e0098 {
    u8 unk0[0x8];
    s32 unk8;
} UnkStruct_027e0098;

extern UnkStruct_027e0098 *data_027e0098;
extern void func_02039b00(UnkStruct_02039a48 *self, s32 a);

UnkStruct_02039a48 *func_02039a48(UnkStruct_02039a48 *self) {
    self->unk205c = 0;
    self->unk2084 = 0;
    self->unk2088 = 0;
    self->unk209c = 0;
    self->unk2060 = 0;
    self->unk2064 = 0;
    self->unk2068 = 0;
    self->unk2078 = 0;
    self->unk207c = 0x1000;
    self->unk2080 = 0;
    self->unk206c = 0x1000;
    self->unk2070 = 0x1000;
    self->unk2074 = 0x1000;
    self->unk2090 = 0;
    self->unk2094 = 0;
    self->unk2098 = 0;
    self->unk208c = data_027e0098->unk8;
    self->unk2038 = 0;
    self->unk203c = 0;
    self->unk2040 = 0;
    self->unk2044 = 0;
    self->unk2048 = 0;
    self->unk204c = 0x1000;
    self->unk2050 = 0;
    self->unk2054 = 0x1000;
    self->unk2058 = 0;
    func_02039b00(self, 1);
    return self;
}

#pragma thumb reset

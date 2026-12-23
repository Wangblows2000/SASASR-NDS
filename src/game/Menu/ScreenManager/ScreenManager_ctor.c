#include <nitro/types.h>

#pragma thumb on

typedef struct UnkStruct_0203b0ac {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    u8 unkC;
    u8 padD[3];
    s32 unk10;
    u8 language;
    u8 pad15[3];
    u32 unk18;
    u8 unk1c;
    u8 pad1d[3];
    u32 unk20;
} UnkStruct_0203b0ac;

typedef struct UnkStruct_0203b0ac_Owner {
    u8 language;
    u8 rest[0x53];
} UnkStruct_0203b0ac_Owner;

extern void OS_GetOwnerInfo(UnkStruct_0203b0ac_Owner *info);

UnkStruct_0203b0ac *ScreenManager_ctor(UnkStruct_0203b0ac *self) {
    UnkStruct_0203b0ac_Owner info;
    self->unk4 = 0;
    self->unk10 = -1;
    self->language = 1;
    self->unk8 = 0;
    self->unkC = 0;
    self->unk18 = 0;
    self->unk1c = 0;
    self->unk20 = 0;
    self->unk0 = 0;
    OS_GetOwnerInfo(&info);
    self->language = info.language;
    return self;
}

#pragma thumb reset

#include <nitro/types.h>

#pragma thumb on

typedef struct UnkStruct_02107c88 {
    u32 v[8];
} UnkStruct_02107c88;

typedef struct UnkStruct_0203b3e8 {
    u8 unk0[0x14];
    u8 language;
} UnkStruct_0203b3e8;

extern const UnkStruct_02107c88 kLanguageSuffixes;

u32 ScreenManager_GetLanguageSuffix(UnkStruct_0203b3e8 *self) {
    UnkStruct_02107c88 t = kLanguageSuffixes;
    return t.v[self->language];
}

#pragma thumb reset

#include <nitro/types.h>

#pragma thumb on

typedef struct UnkStruct_02107c88 {
    u32 v[8];
} UnkStruct_02107c88;

typedef struct UnkStruct_0203b3e8 {
    u8 unk0[0x14];
    u8 language;
} UnkStruct_0203b3e8;

extern const UnkStruct_02107c88 data_02107c88;

u32 func_0203b3e8(UnkStruct_0203b3e8 *self) {
    UnkStruct_02107c88 t = data_02107c88;
    return t.v[self->language];
}

#pragma thumb reset

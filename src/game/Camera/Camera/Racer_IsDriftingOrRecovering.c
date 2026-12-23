#include <nitro/types.h>

#pragma thumb on

typedef struct UnkStruct_02011748 {
    u8 unk0[0x85a];
    u8 unk85A;
    u8 unk85B[0x61];
    u32 unk8BC;
} UnkStruct_02011748;

typedef struct UnkStruct_02011748_Glob {
    u32 unk0;
    u32 unk4;
} UnkStruct_02011748_Glob;

extern UnkStruct_02011748_Glob data_02103ff4;

BOOL Racer_IsDriftingOrRecovering(UnkStruct_02011748 *s) {
    if (s->unk85A != 0 || data_02103ff4.unk4 != s->unk8BC) {
        return TRUE;
    }
    return FALSE;
}

#pragma thumb reset

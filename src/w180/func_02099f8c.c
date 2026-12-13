#include <nitro/types.h>

#pragma thumb on

typedef struct UnkStruct_02120d54 {
    u32 unk0;
    s32 size;
} UnkStruct_02120d54;

extern UnkStruct_02120d54 data_02120d54;

BOOL func_02099f8c(void) {
    if (data_02120d54.size < 0x6000) {
        return TRUE;
    }
    return FALSE;
}

#pragma thumb reset

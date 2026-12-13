#include <nitro/types.h>

#pragma thumb on

typedef struct { u32 f0; u32 f4; u32 b0 : 4; u32 rest : 28; } UnkStruct_0212028c;
extern UnkStruct_0212028c data_0212028c;

u32 func_0207f184(void) {
    return data_0212028c.b0;
}

#pragma thumb reset

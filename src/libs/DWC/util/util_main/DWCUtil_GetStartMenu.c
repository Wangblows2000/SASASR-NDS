#include <nitro/types.h>

#pragma thumb on

typedef struct { u32 f0; u32 f4; u32 b0 : 4; u32 rest : 28; } UnkStruct_0212028c;
extern UnkStruct_0212028c gDWCUtil;

u32 DWCUtil_GetStartMenu(void) {
    return gDWCUtil.b0;
}

#pragma thumb reset

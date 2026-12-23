#include <nitro/types.h>
#include "w15/arg.h"

#pragma thumb on

extern u8 *gGameData;
typedef struct { u8 pad[0x10]; u8 b10; u8 pad2[7]; } UnkStruct_02052d0c;
void ScriptVariant_SetInt(void *p, s32 v);

void Script_IsLicenseUsed(s32 p0, UnkStruct_w15arg *p1) {
    u8 idx = p1->val[0];
    if (((UnkStruct_02052d0c *)gGameData)[idx].b10) {
        ScriptVariant_SetInt(p1->f14, 1);
    } else {
        ScriptVariant_SetInt(p1->f14, 0);
    }
}

#pragma thumb reset

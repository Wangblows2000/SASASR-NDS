#include <nitro/types.h>
#include "w15/arg.h"

#pragma thumb on

s32 License_GetRankMiles(s32 i);
void ScriptVariant_SetInt(void *p, s32 v);

void Script_GetNextRankMiles(s32 p0, UnkStruct_w15arg *p1) {
    s32 x;
    s32 i;
    x = p1->val[0];
    for (i = 0; i < 7; i++) {
        if (x < License_GetRankMiles(i)) {
            ScriptVariant_SetInt(p1->f14, License_GetRankMiles(i));
            return;
        }
    }
    ScriptVariant_SetInt(p1->f14, License_GetRankMiles(6));
}

#pragma thumb reset

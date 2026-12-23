#include <nitro/types.h>
#include "w15/arg.h"

#pragma thumb on

void ScriptManager_StartByKey(s32 a, s32 b);

void Script_StartScript(s32 p0, UnkStruct_w15arg *p1) {
    if (p1->mode == 1) {
        ScriptManager_StartByKey(p1->val[0], 1);
    } else {
        ScriptManager_StartByKey(p1->val[0], p1->val[1]);
    }
}

#pragma thumb reset

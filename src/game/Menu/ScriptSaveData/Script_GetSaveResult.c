#include <nitro/types.h>
#include "w15/arg.h"
#include "w15/var.h"

#pragma thumb on

extern s32 *gGameData;

void Script_GetSaveResult(s32 p0, UnkStruct_w15arg *p1) {
    UnkVar_w15 t;
    t.a = *gGameData;
    t.b = 2;
    ScriptVariant_Assign(p1->f14, &t);
    ScriptVariant_dtor(&t);
}

#pragma thumb reset

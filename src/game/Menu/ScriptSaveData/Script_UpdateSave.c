#include <nitro/types.h>
#include "w15/arg.h"
#include "w15/var.h"

#pragma thumb on

extern void *gSaveCard;
BOOL SaveCard_UpdateSave(void *p);

void Script_UpdateSave(s32 p0, UnkStruct_w15arg *p1) {
    if (SaveCard_UpdateSave(gSaveCard)) {
        UnkVar_w15 t;
        t.a = 1;
        t.b = 2;
        ScriptVariant_Assign(p1->f14, &t);
        ScriptVariant_dtor(&t);
    } else {
        UnkVar_w15 t;
        t.a = 0;
        t.b = 2;
        ScriptVariant_Assign(p1->f14, &t);
        ScriptVariant_dtor(&t);
    }
}

#pragma thumb reset

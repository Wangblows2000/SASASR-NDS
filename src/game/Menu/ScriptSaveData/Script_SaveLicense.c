#include <nitro/types.h>
#include "w15/arg.h"
#include "w15/var.h"

#pragma thumb on

extern void *gGameData;
BOOL GameData_SaveLicenses(void *p);

void Script_SaveLicense(s32 p0, UnkStruct_w15arg *p1) {
    if (GameData_SaveLicenses(gGameData)) {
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

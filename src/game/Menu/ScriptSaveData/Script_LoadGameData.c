#include <nitro/types.h>
#include "w15/arg.h"
#include "w15/var.h"
#include "w15/g.h"

#pragma thumb on

extern void *data_027e018c;
BOOL GameData_LoadLicenseData(UnkG_w15 *p);
void *NetManager_GetSession(void *p);
void NetSession_SetLocalNameFromChars(void *p, UnkGElem_w15 *e);

void Script_LoadGameData(s32 p0, UnkStruct_w15arg *p1) {
    if (GameData_LoadLicenseData(gGameData)) {
        UnkVar_w15 t;
        UnkG_w15 *g = gGameData;
        NetSession_SetLocalNameFromChars(NetManager_GetSession(data_027e018c), &g->arr[g->sel]);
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

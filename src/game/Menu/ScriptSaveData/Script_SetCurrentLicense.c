#include <nitro/types.h>
#include "w15/arg.h"
#include "w15/g.h"

#pragma thumb on

extern void *data_027e018c;
void *NetManager_GetSession(void *p);
void NetSession_SetLocalNameFromChars(void *p, UnkGElem_w15 *e);
void ScriptVariant_SetInt(void *p, s32 v);

void Script_SetCurrentLicense(s32 p0, UnkStruct_w15arg *p1) {
    UnkG_w15 *g;
    gGameData->sel = p1->val[0];
    g = gGameData;
    NetSession_SetLocalNameFromChars(NetManager_GetSession(data_027e018c), &g->arr[g->sel]);
    ScriptVariant_SetInt(p1->f14, 0);
}

#pragma thumb reset

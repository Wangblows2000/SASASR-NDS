#include <nitro/types.h>
#include "w15/arg.h"
#include "w15/var.h"

#pragma thumb on

extern u8 gUiSceneManager[];
BOOL UiSceneManager_IsAnimFinished(void *p, s32 a);

void Script_IsAnimFinished(s32 p0, UnkStruct_w15arg *p1) {
    UnkVar_w15 t;
    BOOL r = FALSE;
    if (UiSceneManager_IsAnimFinished(gUiSceneManager, p1->val[0])) {
        r = TRUE;
    }
    t.a = r;
    t.b = 3;
    ScriptVariant_Assign(p1->f14, &t);
    ScriptVariant_dtor(&t);
}

#pragma thumb reset

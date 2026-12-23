#include <nitro/types.h>
#include "w15/arg.h"

#pragma thumb on

extern u8 gUiSceneManager[];
void *UiSceneManager_GetString(void *p, s32 a, s32 b);
void *VMRefString_Create(void *s);
void ScriptVariant_SetRefString(void *dst, void *s);

void Script_GetSceneString(s32 p0, UnkStruct_w15arg *p1) {
    void *s = UiSceneManager_GetString(gUiSceneManager, p1->val[0], p1->val[1]);
    if (s != NULL) {
        ScriptVariant_SetRefString(p1->f14, VMRefString_Create(s));
    }
}

#pragma thumb reset

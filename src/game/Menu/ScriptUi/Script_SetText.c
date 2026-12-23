#include <nitro/types.h>
#include "w15/arg.h"

#pragma thumb on

extern u8 gUiSceneManager[];
s32 UiSceneManager_SetText(void *p, s32 a, s32 b);
s32 UiSceneManager_SetTextFromScene(void *p, s32 a, s32 b, s32 c);
void ScriptVariant_SetInt(void *p, s32 v);

void Script_SetText(s32 p0, UnkStruct_w15arg *p1) {
    if (p1->mode == 2) {
        ScriptVariant_SetInt(p1->f14, UiSceneManager_SetText(gUiSceneManager, p1->val[0], p1->val[1]));
    } else if (p1->mode == 3) {
        ScriptVariant_SetInt(p1->f14, UiSceneManager_SetTextFromScene(gUiSceneManager, p1->val[0], p1->val[1], p1->val[2]));
    } else {
        ScriptVariant_SetInt(p1->f14, 0);
    }
}

#pragma thumb reset

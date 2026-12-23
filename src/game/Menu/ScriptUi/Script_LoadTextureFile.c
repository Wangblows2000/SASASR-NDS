#include <nitro/types.h>
#include "w16/arg.h"

#pragma thumb on

extern u8 gUiSceneManager[];
BOOL UiSceneManager_IsTextureLoading(void *p, s32 a);
void UiSceneManager_LoadTextureFile(void *p, s32 a, s32 b, BOOL c);
void ScriptVariant_SetInt(void *p, s32 v);

void Script_LoadTextureFile(UnkObj_w16 *o, UnkArg_w16 *p1) {
    if (!UiSceneManager_IsTextureLoading(gUiSceneManager, p1->val[0])) {
        if (p1->mode == 2) {
            UiSceneManager_LoadTextureFile(gUiSceneManager, p1->val[0], p1->val[1], TRUE);
        } else {
            BOOL b = TRUE;
            s32 *v = p1->val;
            if (v[2] == 0) {
                b = FALSE;
            }
            UiSceneManager_LoadTextureFile(gUiSceneManager, (*(s32 **)((u8 *)p1 + 0xc))[0], v[1], b);
        }
        ScriptVariant_SetInt(p1->f14, 1);
    } else {
        o->state = 2;
        ScriptVariant_SetInt(p1->f14, 0);
    }
}

#pragma thumb reset

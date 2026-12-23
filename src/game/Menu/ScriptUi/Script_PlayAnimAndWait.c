#include <nitro/types.h>
#include "w16/arg.h"

#pragma thumb on

extern u8 gUiSceneManager[];
void UiSceneManager_PlayAnim(void *p, s32 a, s32 b, s32 c, u8 d, BOOL e);
BOOL UiSceneManager_IsAnimFinished(void *p, s32 a);
void ScriptVariant_SetInt(void *p, s32 v);

void Script_PlayAnimAndWait(UnkObj_w16 *o, UnkArg_w16 *p1) {
    if (p1->flag) {
        s32 *v = p1->val;
        if (p1->mode > 4) {
            UiSceneManager_PlayAnim(gUiSceneManager, (*(s32 **)((u8 *)p1 + 0xc))[0], v[1], v[2], v[3], v[4] != 0);
        } else {
            UiSceneManager_PlayAnim(gUiSceneManager, (*(s32 **)((u8 *)p1 + 0xc))[0], v[1], v[2], v[3], TRUE);
        }
        o->state = 2;
        ScriptVariant_SetInt(p1->f14, 0);
    } else if (UiSceneManager_IsAnimFinished(gUiSceneManager, p1->val[0])) {
        ScriptVariant_SetInt(p1->f14, 1);
    } else {
        o->state = 2;
        ScriptVariant_SetInt(p1->f14, 0);
    }
}

#pragma thumb reset

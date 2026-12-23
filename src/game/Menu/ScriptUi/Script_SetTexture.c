#include <nitro/types.h>
#include "w15/arg.h"

#pragma thumb on

extern u8 gUiSceneManager[];
void UiSceneManager_SwapTexture(void *p, s32 a, s32 b, BOOL c);
void UiSceneManager_SetTexture(void *p, s32 a, s32 b);

void Script_SetTexture(s32 p0, UnkStruct_w15arg *p1) {
    if (p1->mode == 2) {
        UiSceneManager_SwapTexture(gUiSceneManager, p1->val[0], p1->val[1], FALSE);
        UiSceneManager_SetTexture(gUiSceneManager, p1->val[0], p1->val[1]);
    } else {
        BOOL b = TRUE;
        s32 *v = p1->val;
        if (v[2] == 0) {
            b = FALSE;
        }
        UiSceneManager_SwapTexture(gUiSceneManager, (*(s32 **)((u8 *)p1 + 0xc))[0], v[1], b);
        UiSceneManager_SetTexture(gUiSceneManager, p1->val[0], p1->val[1]);
    }
}

#pragma thumb reset

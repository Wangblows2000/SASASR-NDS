#include <nitro/types.h>
#include "w15/arg.h"

#pragma thumb on

extern u8 gUiSceneManager[];
void UiSceneManager_PlayAnim(void *p, s32 a, s32 b, s32 c, u8 d, BOOL e);

void Script_PlayAnim(s32 p0, UnkStruct_w15arg *p1) {
    s32 *v = p1->val;
    if (p1->mode > 4) {
        UiSceneManager_PlayAnim(gUiSceneManager, (*(s32 **)((u8 *)p1 + 0xc))[0], v[1], v[2], v[3], v[4] != 0);
    } else {
        UiSceneManager_PlayAnim(gUiSceneManager, (*(s32 **)((u8 *)p1 + 0xc))[0], v[1], v[2], v[3], TRUE);
    }
}

#pragma thumb reset

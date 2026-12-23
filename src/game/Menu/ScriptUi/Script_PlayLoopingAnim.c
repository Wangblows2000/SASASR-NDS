#include <nitro/types.h>
#include "w15/arg.h"

#pragma thumb on

extern u8 gUiSceneManager[];
void UiSceneManager_PlayLoopingAnim(void *p, s32 a, s32 b, s32 c, s32 d, u8 e, s32 f, BOOL g);

void Script_PlayLoopingAnim(s32 p0, UnkStruct_w15arg *p1) {
    s32 *v = p1->val;
    if (p1->mode > 5) {
        UiSceneManager_PlayLoopingAnim(gUiSceneManager, (*(s32 **)((u8 *)p1 + 0xc))[0], v[1], v[2], v[3], v[4], v[5], TRUE);
    } else {
        /* volatile read keeps the two call sequences from being merged */
        UiSceneManager_PlayLoopingAnim(gUiSceneManager, (*(s32 **)((u8 *)p1 + 0xc))[0], v[1], v[2], ((volatile s32 *)v)[3], v[4], -1, TRUE);
    }
}

#pragma thumb reset

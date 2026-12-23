/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gUiObjects[];
s32 UiObjectRegistry_PlayAnim();

void UiSceneManager_JumpToLabel(s32 p0, s32 p1, s32 p2, s32 p3) {
    UiObjectRegistry_PlayAnim(gUiObjects, p1, p2, p2, p2, 0, 1, p3);
}

#pragma thumb reset

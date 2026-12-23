/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gUiObjects[];
s32 UiObjectRegistry_ResumeAnim();

void UiSceneManager_ResumeAnim(void) {
    UiObjectRegistry_ResumeAnim(gUiObjects);
}

#pragma thumb reset

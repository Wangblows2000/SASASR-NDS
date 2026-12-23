/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gUiObjects[];
s32 UiObjectRegistry_IsAnimFinished();

void UiSceneManager_IsAnimFinished(void) {
    UiObjectRegistry_IsAnimFinished(gUiObjects);
}

#pragma thumb reset

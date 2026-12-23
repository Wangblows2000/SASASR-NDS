/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gUiObjects[];
s32 UiObjectRegistry_SetAnimOverrides();

void UiSceneManager_SetAnimOverrides(void) {
    UiObjectRegistry_SetAnimOverrides(gUiObjects);
}

#pragma thumb reset

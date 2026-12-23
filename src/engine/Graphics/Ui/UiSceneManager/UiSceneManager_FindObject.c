/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gUiObjects[];
s32 UiObjectRegistry_Find();

void UiSceneManager_FindObject(void) {
    UiObjectRegistry_Find(gUiObjects);
}

#pragma thumb reset

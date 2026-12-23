/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gUiDevice[];
s32 UiDrawLayer_SetDeferredSort();
extern u8 gDisplaySwapped[];
extern u8 gDisplayState[];

void ScreenManager_EnableUi(void) {
    *(u32 *)gUiDevice = -20480;
    *(u8 *)gDisplaySwapped = 1;
    *(u8 *)gDisplayState = 1;
    UiDrawLayer_SetDeferredSort(1, gDisplayState);
}

#pragma thumb reset

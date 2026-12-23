/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sUiDeferSort[];

void UiDrawLayer_SetDeferredSort(s32 p0) {
    *(u8 *)sUiDeferSort = p0;
}

#pragma thumb reset

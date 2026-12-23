#include <nitro/types.h>

#pragma thumb on

extern u8 gUiNeedsFullSort[];

void UiDrawLayer_RequestFullSort(void) {
    u32 i;
    for (i = 0; i < 2; i++) {
        gUiNeedsFullSort[i] = 1;
    }
}

#pragma thumb reset

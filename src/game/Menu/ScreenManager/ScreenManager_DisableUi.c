/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gDisplayState[];

void ScreenManager_DisableUi(void) {
    *(u8 *)gDisplayState = 0;
}

#pragma thumb reset

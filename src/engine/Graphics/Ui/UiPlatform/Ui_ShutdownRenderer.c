/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 UiRenderer_Shutdown();

void Ui_ShutdownRenderer(void) {
    UiRenderer_Shutdown();
}

#pragma thumb reset

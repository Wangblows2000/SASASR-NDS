/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 UiRenderer_Init();

void Ui_InitRenderer(void) {
    UiRenderer_Init();
}

#pragma thumb reset

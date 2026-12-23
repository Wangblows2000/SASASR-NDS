/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 G3X_SetClearColor();

void Display_SetClearColor(s32 p0, s32 p1) {
    G3X_SetClearColor(p1, 1, 0x7fff, 0x3f, 0);
}

#pragma thumb reset

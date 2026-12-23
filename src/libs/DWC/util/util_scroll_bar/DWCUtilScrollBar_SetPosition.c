/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilScrollBar_PlaceKnob();

void DWCUtilScrollBar_SetPosition(void) {
    DWCUtilScrollBar_PlaceKnob();
}

#pragma thumb reset

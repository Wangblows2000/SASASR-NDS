/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilInput_IsKeyPressed();
s32 DWCUtilSound_StopSe();
s32 DWCUtilButtonBar_Press();

void DWCUtilApSearch_HandleInput(void) {
    s32 t0 = DWCUtilInput_IsKeyPressed(2);
    if (t0 != 0) {
        DWCUtilSound_StopSe();
        DWCUtilButtonBar_Press(0);
    }
}

#pragma thumb reset

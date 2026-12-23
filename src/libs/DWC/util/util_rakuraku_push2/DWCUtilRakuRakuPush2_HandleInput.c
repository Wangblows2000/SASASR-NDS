/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilInput_IsKeyPressed();
s32 DWCUtilButtonBar_Press();
s32 DWCUtilRakuRakuPush2_IsLidClosed();

void DWCUtilRakuRakuPush2_HandleInput(void) {
    s32 t0 = DWCUtilInput_IsKeyPressed(2);
    if (t0 != 0) {
        DWCUtilButtonBar_Press(0);
        return;
    }
    s32 t1 = DWCUtilRakuRakuPush2_IsLidClosed();
    if (t1 != 0) {
        DWCUtilButtonBar_Press(0);
    }
}

#pragma thumb reset

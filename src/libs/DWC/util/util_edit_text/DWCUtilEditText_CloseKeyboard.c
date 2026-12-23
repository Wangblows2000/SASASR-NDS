/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilFade_IsActive();
s32 DWCUtilKeyboard_Close();
s32 DWCUtilSound_PlaySe();
void DWCUtilEditText_WaitKeyboardClosed();
s32 DWCUtil_SetState();

void DWCUtilEditText_CloseKeyboard(void) {
    s32 t0 = DWCUtilFade_IsActive(1);
    if (t0 == 0) {
        DWCUtilKeyboard_Close();
        DWCUtilSound_PlaySe(0x15);
        DWCUtil_SetState((u32)DWCUtilEditText_WaitKeyboardClosed);
    }
}

#pragma thumb reset

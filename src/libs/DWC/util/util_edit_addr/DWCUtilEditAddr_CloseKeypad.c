/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilFade_IsActive();
s32 DWCUtilKeypad_Close();
s32 DWCUtilSound_PlaySe();
void DWCUtilEditAddr_WaitKeypadClosed();
s32 DWCUtil_SetState();

void DWCUtilEditAddr_CloseKeypad(void) {
    s32 t0 = DWCUtilFade_IsActive(1);
    if (t0 == 0) {
        DWCUtilKeypad_Close();
        DWCUtilSound_PlaySe(0x15);
        DWCUtil_SetState((u32)DWCUtilEditAddr_WaitKeypadClosed);
    }
}

#pragma thumb reset

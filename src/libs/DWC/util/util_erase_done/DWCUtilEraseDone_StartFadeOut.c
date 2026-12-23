/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilFade_IsActive();
s32 DWCUtilFade_Start();
void DWCUtilEraseDone_PowerOff();
s32 DWCUtil_SetState();

void DWCUtilEraseDone_StartFadeOut(void) {
    s32 t0 = DWCUtilFade_IsActive(1);
    if (t0 == 0) {
        DWCUtilFade_Start(3, 1, 0x3f, 0x40);
        DWCUtilFade_Start(3, 0, 0x3f, 0x40);
        DWCUtil_SetState((u32)DWCUtilEraseDone_PowerOff);
    }
}

#pragma thumb reset

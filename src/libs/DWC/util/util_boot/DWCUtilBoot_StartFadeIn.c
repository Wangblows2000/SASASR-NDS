/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilFade_Start();
void DWCUtilBoot_WaitFadeIn();
s32 DWCUtil_SetState();

void DWCUtilBoot_StartFadeIn(void) {
    DWCUtilFade_Start(2, 1, 2, 0x14);
    DWCUtilFade_Start(2, 0, 2, 0x14);
    DWCUtil_SetState((u32)DWCUtilBoot_WaitFadeIn);
}

#pragma thumb reset

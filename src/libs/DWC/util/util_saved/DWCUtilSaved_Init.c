/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilSaved_LoadGraphics();
s32 DWCUtilHeadline_ShowConnectionSettings();
s32 DWCUtilConfig_Save();
void DWCUtilSaved_StartFadeIn();
s32 DWCUtil_SetState();

void DWCUtilSaved_Init(void) {
    DWCUtilSaved_LoadGraphics();
    DWCUtilHeadline_ShowConnectionSettings();
    DWCUtilConfig_Save();
    DWCUtil_SetState((u32)DWCUtilSaved_StartFadeIn);
}

#pragma thumb reset

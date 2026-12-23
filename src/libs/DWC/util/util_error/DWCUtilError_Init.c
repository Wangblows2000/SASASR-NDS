/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilError_LoadGraphics();
s32 DWCUtilError_DrawError();
void DWCUtilError_StartFadeIn();
s32 DWCUtil_SetState();

void DWCUtilError_Init(void) {
    DWCUtilError_LoadGraphics();
    DWCUtilError_DrawError();
    DWCUtil_SetState((u32)DWCUtilError_StartFadeIn);
}

#pragma thumb reset

#include <nitro/types.h>

#pragma thumb on

extern u8 sIsAccepted_util_move_warning;
void DWCUtilMoveWarning_LoadGraphics(void);
void DWCUtilHeadline_Show(s32 a);
void DWCUtil_DrawTopMessage(s32 a, s32 b, s32 c);
void DWCUtil_DrawMessage(s32 a);
void DWCUtil_SetState(void (*cb)(void));
void DWCUtilMoveWarning_StartFadeIn(void);

void DWCUtilMoveWarning_Init(void) {
    sIsAccepted_util_move_warning = 0;
    DWCUtilMoveWarning_LoadGraphics();
    DWCUtilHeadline_Show(0x13);
    DWCUtil_DrawTopMessage(0x3c, -1, 0);
    DWCUtil_DrawMessage(0x1b);
    DWCUtil_SetState(DWCUtilMoveWarning_StartFadeIn);
}

#pragma thumb reset

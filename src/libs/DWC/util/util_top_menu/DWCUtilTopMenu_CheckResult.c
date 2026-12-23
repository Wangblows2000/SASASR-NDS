#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilButtonBar_GetPressed(void);
void DWCUtilSound_PlaySe(s32 a);
void DWCUtil_SetState(void (*cb)(void));
void DWCUtilTopMenu_HighlightSelectedItem(void);
void DWCUtilExit_StartFadeOut(void);
void DWCUtilTopMenu_BeginClose(void);

void DWCUtilTopMenu_CheckResult(void) {
    switch (DWCUtilButtonBar_GetPressed()) {
    case 0:
        DWCUtilSound_PlaySe(7);
        DWCUtil_SetState(DWCUtilExit_StartFadeOut);
        break;
    case 1:
        DWCUtilSound_PlaySe(6);
        DWCUtilTopMenu_HighlightSelectedItem();
        DWCUtil_SetState(DWCUtilTopMenu_BeginClose);
        break;
    }
}

#pragma thumb reset

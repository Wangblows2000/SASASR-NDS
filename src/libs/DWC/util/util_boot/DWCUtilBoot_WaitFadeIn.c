#include <nitro/types.h>

#pragma thumb on

BOOL DWCUtilFade_IsActive(s32 a);
s32 DWCUtil_GetStartMenu(void);
void DWCUtil_SetTransition(s32 a, s32 b);
void DWCUtil_SetState(void (*cb)(void));
void DWCUtilTopMenu_Init(void);
void DWCUtilConnection_Init(void);

void DWCUtilBoot_WaitFadeIn(void) {
    if (DWCUtilFade_IsActive(1)) {
        return;
    }
    if (DWCUtilFade_IsActive(0)) {
        return;
    }
    switch (DWCUtil_GetStartMenu()) {
    case 0:
        DWCUtil_SetTransition(0, 1);
        DWCUtil_SetState(DWCUtilTopMenu_Init);
        break;
    case 1:
        DWCUtil_SetTransition(1, 1);
        DWCUtil_SetState(DWCUtilConnection_Init);
        break;
    }
}

#pragma thumb reset

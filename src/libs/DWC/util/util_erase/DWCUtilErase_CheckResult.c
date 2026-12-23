#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilButtonBar_GetPressed(void);
void DWCUtilSound_PlaySe(s32 a);
void DWCUtilMessageBox_Open(s32 a, s32 b, s32 c, s32 d, s32 e);
void DWCUtilButtonBar_DisableInput(void);
void DWCUtil_SetState(void (*cb)(void));
void DWCUtilErase_BeginClose(void);
void DWCUtilErase_WaitMessageResult(void);

void DWCUtilErase_CheckResult(void) {
    switch (DWCUtilButtonBar_GetPressed()) {
    case 0:
        DWCUtilSound_PlaySe(7);
        DWCUtil_SetState(DWCUtilErase_BeginClose);
        break;
    case 1:
        DWCUtilSound_PlaySe(6);
        DWCUtilMessageBox_Open(0x18, 0, 1, -1, 0);
        DWCUtilButtonBar_DisableInput();
        DWCUtil_SetState(DWCUtilErase_WaitMessageResult);
        break;
    }
}

#pragma thumb reset

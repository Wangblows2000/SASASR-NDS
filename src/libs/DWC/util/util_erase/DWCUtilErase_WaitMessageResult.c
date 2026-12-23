#include <nitro/types.h>

#pragma thumb on

extern u8 sIsConfirmed_util_erase;
s32 DWCUtilMessageBox_GetResult(void);
void DWCUtilSound_PlaySe(s32 a);
void DWCUtilMessageBox_Close(void);
void DWCUtil_SetState(void (*cb)(void));
void DWCUtilErase_WaitMessageClosed(void);

void DWCUtilErase_WaitMessageResult(void) {
    switch (DWCUtilMessageBox_GetResult()) {
    case 1:
        DWCUtilSound_PlaySe(0xe);
        sIsConfirmed_util_erase = 1;
        break;
    case 0:
        DWCUtilSound_PlaySe(7);
        break;
    default:
        return;
    }
    DWCUtilMessageBox_Close();
    DWCUtil_SetState(DWCUtilErase_WaitMessageClosed);
}

#pragma thumb reset

#include <nitro/types.h>

#pragma thumb on

extern u8 sGoNext_util_rakuraku_push2;
s32 DWCUtilRakuRakuClient_GetResult(void);
void DWCUtil_SetState(void (*cb)(void));
void DWCUtilRakuRakuClient_SaveSettings(void);
void DWCUtilSound_StopSe(void);
void DWCUtilSound_PlaySe(s32 a);
void DWCUtilMessageBox_Open(s32 a, s32 b, s32 c, s32 d, s32 e);
void DWCUtilButtonBar_DisableInput(void);
void DWCUtilRakuRakuPush2_BeginClose(void);
void DWCUtilRakuRakuPush2_WaitMessageResult(void);

void DWCUtilRakuRakuPush2_CheckProgress(void) {
    switch (DWCUtilRakuRakuClient_GetResult()) {
    case 3:
        sGoNext_util_rakuraku_push2 = 1;
        DWCUtilSound_StopSe();
        DWCUtilRakuRakuClient_SaveSettings();
        DWCUtil_SetState(DWCUtilRakuRakuPush2_BeginClose);
        break;
    case 4:
        sGoNext_util_rakuraku_push2 = 0;
        DWCUtilSound_StopSe();
        DWCUtilSound_PlaySe(9);
        DWCUtilMessageBox_Open(0xd, 1, 1, -1, 0);
        DWCUtilButtonBar_DisableInput();
        DWCUtil_SetState(DWCUtilRakuRakuPush2_WaitMessageResult);
        break;
    case 5:
        sGoNext_util_rakuraku_push2 = 0;
        DWCUtilSound_StopSe();
        DWCUtilSound_PlaySe(0x12);
        DWCUtilMessageBox_Open(0xe, 1, 1, -1, 0);
        DWCUtilButtonBar_DisableInput();
        DWCUtil_SetState(DWCUtilRakuRakuPush2_WaitMessageResult);
        break;
    }
}

#pragma thumb reset

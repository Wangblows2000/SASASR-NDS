#include <nitro/types.h>

#pragma thumb on

extern u8 sGoNext_util_rakuraku_push1;
s32 DWCUtilRakuRakuClient_GetResult(void);
void DWCUtil_SetState(void (*cb)(void));
void DWCUtilSound_StopSe(void);
void DWCUtilSound_PlaySe(s32 a);
void DWCUtilMessageBox_Open(s32 a, s32 b, s32 c, s32 d, s32 e);
void DWCUtilButtonBar_DisableInput(void);
void DWCUtilRakuRakuPush1_BeginClose(void);
void DWCUtilRakuRakuPush1_WaitMessageResult(void);

void DWCUtilRakuRakuPush1_CheckProgress(void) {
    switch (DWCUtilRakuRakuClient_GetResult()) {
    case 2:
        sGoNext_util_rakuraku_push1 = 1;
        DWCUtil_SetState(DWCUtilRakuRakuPush1_BeginClose);
        break;
    case 4:
        sGoNext_util_rakuraku_push1 = 0;
        DWCUtilSound_StopSe();
        DWCUtilSound_PlaySe(9);
        DWCUtilMessageBox_Open(0xd, 1, 1, -1, 0);
        DWCUtilButtonBar_DisableInput();
        DWCUtil_SetState(DWCUtilRakuRakuPush1_WaitMessageResult);
        break;
    }
}

#pragma thumb reset

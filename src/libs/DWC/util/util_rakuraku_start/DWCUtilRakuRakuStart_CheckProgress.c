#include <nitro/types.h>

#pragma thumb on

extern u8 sGoNext_util_rakuraku_start;
s32 DWCUtilRakuRakuClient_GetResult(void);
void DWCUtil_SetState(void (*cb)(void));
void DWCUtilSound_StopSe(void);
void DWCUtilSound_PlaySe(s32 a);
void DWCUtilMessageBox_Open(s32 a, s32 b, s32 c, s32 d, s32 e);
void DWCUtilButtonBar_DisableInput(void);
void DWCUtilRakuRakuStart_BeginClose(void);
void DWCUtilRakuRakuStart_WaitMessageResult(void);

void DWCUtilRakuRakuStart_CheckProgress(void) {
    switch (DWCUtilRakuRakuClient_GetResult()) {
    case 1:
        sGoNext_util_rakuraku_start = 1;
        DWCUtil_SetState(DWCUtilRakuRakuStart_BeginClose);
        break;
    case 4:
        sGoNext_util_rakuraku_start = 0;
        DWCUtilSound_StopSe();
        DWCUtilSound_PlaySe(9);
        DWCUtilMessageBox_Open(0xd, 1, 1, -1, 0);
        DWCUtilButtonBar_DisableInput();
        DWCUtil_SetState(DWCUtilRakuRakuStart_WaitMessageResult);
        break;
    }
}

#pragma thumb reset

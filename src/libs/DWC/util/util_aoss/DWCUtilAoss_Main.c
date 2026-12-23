#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 f0;
    u8 f1;
    u16 f2;
    void *f4;
} UnkStruct_021202ec;

extern UnkStruct_021202ec sWork_util_aoss;
void DWCUtilAoss_HandleInput(void);
void DWCUtilAoss_unk_02081a4c(void);
void DWCUtilAoss_CheckResult(void);
s32 DWCUtilAossClient_Poll(void);
void DWCUtilTask_Delete(s32 a, void *p);
void DWCUtilSound_StopSe(void);
void DWCUtilMessageBox_Open(s32 a, s32 b, s32 c, s32 d, s32 e);
void DWCUtilSound_PlaySe(s32 a);
void DWCUtilButtonBar_DisableInput(void);
void DWCUtil_SetState(void (*cb)(void));
void DWCUtilAoss_WaitAfterSuccess(void);
void DWCUtilAoss_WaitMessageResult(void);

void DWCUtilAoss_Main(void) {
    DWCUtilAoss_HandleInput();
    DWCUtilAoss_unk_02081a4c();
    DWCUtilAoss_CheckResult();
    switch (DWCUtilAossClient_Poll()) {
    case 0:
        break;
    case 1:
        if (sWork_util_aoss.f4 != NULL) {
            sWork_util_aoss.f0 = 1;
            DWCUtilTask_Delete(1, sWork_util_aoss.f4);
            sWork_util_aoss.f4 = NULL;
            DWCUtil_SetState(DWCUtilAoss_WaitAfterSuccess);
        }
        break;
    case 2:
        if (sWork_util_aoss.f4 != NULL) {
            DWCUtilSound_StopSe();
            DWCUtilMessageBox_Open(0xc, 1, 1, -1, 0);
            DWCUtilSound_PlaySe(9);
            DWCUtilButtonBar_DisableInput();
            DWCUtilTask_Delete(1, sWork_util_aoss.f4);
            sWork_util_aoss.f4 = NULL;
            DWCUtil_SetState(DWCUtilAoss_WaitMessageResult);
        }
        break;
    }
}

#pragma thumb reset

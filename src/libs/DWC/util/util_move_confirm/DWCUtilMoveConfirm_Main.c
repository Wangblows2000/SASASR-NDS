#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 f0;
    u8 f1;
} UnkStruct_021202e4;

extern UnkStruct_021202e4 sWork_util_move_confirm;
void DWCUtilMoveConfirm_unk_0208146c(void);
void DWCUtilMoveConfirm_unk_02081470(void);
s32 DWCUtilMessageBox_GetResult(void);
void DWCUtilSound_PlaySe(s32 a);
void DWCUtilChildSender_SetCallback(void (*cb)(void));
void DWCUtilMessageBox_Close(void);
void DWCUtil_SetState(void (*cb)(void));
void DWCUtilMoveConfirm_StartFadeOut(void);

void DWCUtilMoveConfirm_Main(void) {
    s32 n;
    DWCUtilMoveConfirm_unk_0208146c();
    DWCUtilMoveConfirm_unk_02081470();
    switch (DWCUtilMessageBox_GetResult()) {
    case 0:
        sWork_util_move_confirm.f1 = 0;
        n = 7;
        break;
    case 1:
        sWork_util_move_confirm.f1 = 1;
        n = 0xe;
        break;
    default:
        return;
    }
    DWCUtilSound_PlaySe(n);
    DWCUtilChildSender_SetCallback(0);
    DWCUtilMessageBox_Close();
    DWCUtil_SetState(DWCUtilMoveConfirm_StartFadeOut);
}

#pragma thumb reset

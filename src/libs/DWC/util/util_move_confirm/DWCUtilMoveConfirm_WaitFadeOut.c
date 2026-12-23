#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 f0;
    u8 f1;
} UnkStruct_021202e4;

extern UnkStruct_021202e4 sWork_util_move_confirm;
BOOL DWCUtilFade_IsActive(s32 a);
void DWCUtilChildSender_AcceptChild(void);
void DWCUtilChildSender_RequestStop(void);
void DWCUtil_SetState(void (*cb)(void));
void DWCUtilMoveConfirm_Exit(void);

void DWCUtilMoveConfirm_WaitFadeOut(void) {
    if (DWCUtilFade_IsActive(1)) {
        return;
    }
    if (DWCUtilFade_IsActive(0)) {
        return;
    }
    if (sWork_util_move_confirm.f0 == 0 && sWork_util_move_confirm.f1 == 1) {
        DWCUtilChildSender_AcceptChild();
    } else {
        DWCUtilChildSender_RequestStop();
    }
    DWCUtil_SetState(DWCUtilMoveConfirm_Exit);
}

#pragma thumb reset

#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 f0;
    u8 f1;
} UnkStruct_021202e4;

extern UnkStruct_021202e4 sWork_util_move_confirm;
BOOL DWCUtilChildSender_IsStopped(void);
void DWCUtilText_DestroyBgCanvasOfScreen(s32 a);
void DWCUtilGx_HidePlanes(s32 a, s32 b);
void DWCUtil_ClearTopMessage(void);
void DWCUtil_SetTransition(s32 a, s32 b);
void DWCUtil_SetState(void (*cb)(void));
void DWCUtilMoveFailed_Init(void);
void DWCUtilOptMenu_Init(void);
void DWCUtilMoveSend_Init(void);

void DWCUtilMoveConfirm_Exit(void) {
    if ((sWork_util_move_confirm.f0 != 0 || sWork_util_move_confirm.f1 == 0) && !DWCUtilChildSender_IsStopped()) {
        return;
    }
    DWCUtilText_DestroyBgCanvasOfScreen(0);
    DWCUtilGx_HidePlanes(0, 0x15);
    if (sWork_util_move_confirm.f1 == 0) {
        DWCUtil_ClearTopMessage();
        DWCUtilGx_HidePlanes(1, 1);
    }
    DWCUtil_SetTransition(0, 1);
    if (sWork_util_move_confirm.f0 != 0) {
        DWCUtil_SetState(DWCUtilMoveFailed_Init);
    } else if (sWork_util_move_confirm.f1 == 0) {
        DWCUtilGx_HidePlanes(1, 1);
        DWCUtil_SetState(DWCUtilOptMenu_Init);
    } else {
        DWCUtil_SetState(DWCUtilMoveSend_Init);
    }
}

#pragma thumb reset

#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 f0;
    u8 f1;
    u8 pad[2];
    void *f4;
    void *f8;
} UnkStruct_021202c8;

extern UnkStruct_021202c8 sWork_util_opt_menu;
BOOL DWCUtilFade_IsActive(s32 a);
BOOL DWCUtilButtonBar_IsClosed(void);
void DWCUtilOam_Free(void *p);
void DWCUtilCursor_Hide(void);
void DWCUtil_ClearTopMessage(void);
void DWCUtilFile_Unload(void *p);
void DWCUtilGx_HidePlanes(s32 a, s32 b);
void DWCUtil_SetTransition(s32 a, s32 b);
void DWCUtil_SetState(void (*cb)(void));
void DWCUtilTopMenu_Init(void);
void DWCUtilInfo_Init(void);
void DWCUtilErase_Init(void);
void DWCUtilMoveWarning_Init(void);

void DWCUtilOptMenu_WaitFadeOut(void) {
    if (DWCUtilFade_IsActive(1)) {
        return;
    }
    if (DWCUtilFade_IsActive(0)) {
        return;
    }
    if (!DWCUtilButtonBar_IsClosed()) {
        return;
    }
    DWCUtilOam_Free(sWork_util_opt_menu.f8);
    DWCUtilCursor_Hide();
    DWCUtil_ClearTopMessage();
    DWCUtilFile_Unload(sWork_util_opt_menu.f4);
    DWCUtilGx_HidePlanes(1, 1);
    DWCUtilGx_HidePlanes(0, 0x14);
    if (sWork_util_opt_menu.f1 == 0) {
        DWCUtil_SetTransition(0, 0);
        DWCUtil_SetState(DWCUtilTopMenu_Init);
        return;
    }
    switch (sWork_util_opt_menu.f0) {
    case 0:
        DWCUtil_SetTransition(0, 1);
        DWCUtil_SetState(DWCUtilInfo_Init);
        break;
    case 1:
        DWCUtil_SetTransition(0, 1);
        DWCUtil_SetState(DWCUtilErase_Init);
        break;
    case 2:
        DWCUtil_SetTransition(0, 1);
        DWCUtil_SetState(DWCUtilMoveWarning_Init);
        break;
    }
}

#pragma thumb reset

#include <nitro/types.h>

#pragma thumb on

typedef struct {
    s32 v[2];
} UnkTab_020fda30;

typedef struct {
    u8 pad0[0x2a];
    u8 f2a;
} UnkObj_02120300;

extern UnkTab_020fda30 kConfirmMessages_util_edit_text;
extern UnkObj_02120300 *sWork_util_edit_text;
BOOL DWCUtilKeyboard_IsOpen(void);
void DWCUtilMessageBox_Open(s32 a, s32 b, s32 c, s32 d, s32 e);
void DWCUtil_GetSceneArgs(s32 *out, s32 *out2);
void DWCUtil_SetState(void (*cb)(void));
void DWCUtilEditText_Exit(void);
void DWCUtilEditText_WaitMessageResult(void);
void DWCUtilEditText_WaitConfirmResult(void);

void DWCUtilEditText_WaitKeyboardClosed(void) {
    UnkTab_020fda30 tab = kConfirmMessages_util_edit_text;
    s32 mode;
    if (DWCUtilKeyboard_IsOpen()) {
        return;
    }
    if (sWork_util_edit_text->f2a == 0) {
        DWCUtil_SetState(DWCUtilEditText_Exit);
    } else if (sWork_util_edit_text->f2a == 2) {
        DWCUtilMessageBox_Open(6, 3, 1, -1, 0);
        DWCUtil_SetState(DWCUtilEditText_WaitMessageResult);
    } else {
        DWCUtil_GetSceneArgs(NULL, &mode);
        DWCUtilMessageBox_Open(tab.v[mode], 2, 1, -1, 0);
        DWCUtil_SetState(DWCUtilEditText_WaitConfirmResult);
    }
}

#pragma thumb reset

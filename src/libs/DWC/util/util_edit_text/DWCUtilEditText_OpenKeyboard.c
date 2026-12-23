#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x29];
    u8 f29;
} UnkObj_02120300;

extern UnkObj_02120300 *sWork_util_edit_text;
BOOL DWCUtilFade_IsActive(s32 a);
void DWCUtilKeyboard_Open(void);
void DWCUtilSound_PlaySe(s32 a);
void DWCUtilKeyboard_SetEraseEnabled(s32 a);
void DWCUtilKeyboard_SetTypeEnabled(s32 a);
void DWCUtil_SetState(void (*cb)(void));
void DWCUtilEditText_WaitKeyboardOpen(void);

void DWCUtilEditText_OpenKeyboard(void) {
    if (DWCUtilFade_IsActive(1)) {
        return;
    }
    if (DWCUtilFade_IsActive(0)) {
        return;
    }
    DWCUtilKeyboard_Open();
    DWCUtilSound_PlaySe(0x14);
    if (sWork_util_edit_text->f29 == 0) {
        DWCUtilKeyboard_SetEraseEnabled(0);
    }
    if (sWork_util_edit_text->f29 == 0x20) {
        DWCUtilKeyboard_SetTypeEnabled(0);
    }
    DWCUtil_SetState(DWCUtilEditText_WaitKeyboardOpen);
}

#pragma thumb reset

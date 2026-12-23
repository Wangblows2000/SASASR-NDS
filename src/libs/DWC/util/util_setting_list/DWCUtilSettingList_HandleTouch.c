#include <nitro/types.h>

#pragma thumb on

void DWCUtilConfig_GetEdited(void);
s32 DWCUtilSettingList_GetTouchedItem(void);
BOOL DWCUtilSettingList_IsItemEnabled(void);
void DWCUtilSound_PlaySe(s32 a);
void DWCUtilSettingList_SetCursorItem(s32 a);
void DWCUtilSettingList_StartPressTimer(void);
void DWCUtilSettingList_SelectItem(s32 a);

BOOL DWCUtilSettingList_HandleTouch(void) {
    s32 r;
    DWCUtilConfig_GetEdited();
    r = DWCUtilSettingList_GetTouchedItem();
    if (r == 0xe) {
        return FALSE;
    }
    if (!DWCUtilSettingList_IsItemEnabled()) {
        DWCUtilSound_PlaySe(9);
        return TRUE;
    }
    DWCUtilSettingList_SetCursorItem(r);
    switch (r) {
    case 0:
    case 1:
    case 4:
    case 5:
    case 6:
        break;
    case 2:
    case 3:
    case 7:
    case 8:
        DWCUtilSettingList_StartPressTimer();
        break;
    }
    DWCUtilSettingList_SelectItem(r);
    return TRUE;
}

#pragma thumb reset

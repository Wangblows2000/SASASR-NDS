#include <nitro/types.h>
#include <w28/w28.h>

#pragma thumb on

void DWCUtilScrollBar_Disable(void);
void DWCUtilCursor_Hide(void);
void DWCUtilSettingList_DrawList(void);
void DWCUtilSettingList_SetSpritePositions(void);
void DWCUtilScrollBar_SetPosition(s32 a);
void DWCUtilScrollBar_Enable(void);
void DWCUtilSettingList_UpdateCursorItem(void);
void DWCUtilTask_DeleteLater(void *p, void *cb);

void DWCUtilSettingList_ScrollDownTask(void *cb) {
    s32 r;
    DWCUtilScrollBar_Disable();
    DWCUtilCursor_Hide();
    sState_util_setting_list.f4 += 6;
    r = FX_ModS32(*(vu16 *)&sState_util_setting_list.f4, 0x1d);
    if (r >= 6) {
        DWCUtilSettingList_SetSpritePositions();
        return;
    }
    sState_util_setting_list.f4 -= (u16)r;
    DWCUtilSettingList_DrawList();
    DWCUtilScrollBar_SetPosition(sState_util_setting_list.f4 * 0x37 / 0x91);
    DWCUtilScrollBar_Enable();
    DWCUtilSettingList_UpdateCursorItem();
    sState_util_setting_list.f8->f38 = 0;
    DWCUtilTask_DeleteLater(NULL, cb);
}

#pragma thumb reset

#include <nitro/types.h>
#include <w62/w62.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x40];
    u8 f40;
} UnkSub_02084380;

typedef struct {
    u8 pad0[0x8];
    UnkSub_02084380 *f8;
} UnkObj_02084380;

extern UnkObj_02084380 sState_util_setting_list;
extern u8 kItemToRow_util_setting_list[];

BOOL DWCUtilSettingList_IsItemEnabled(s32 a);
void DWCUtilSound_PlaySe(s32 se);
void DWCUtilSettingList_SetAutoIp(s32 a);
void DWCUtilSettingList_SetAutoDns(s32 a);
void DWCUtilSettingList_HighlightButton(void);
BOOL DWCUtilSettingList_AreSettingsValid(void);
void DWCUtilMessageBox_Open(s32 a, s32 b, s32 c, s32 d, s32 e);
void DWCUtilSettingList_WaitMessageResult(void);
s32 DWCUtilSettingList_FindVisibleRow(s32 a);
void DWCUtilSettingList_SetButtonSprite(s32 a, s32 b, s32 c);
void DWCUtilSettingList_SetSpritePositions(void);
void DWCUtilScrollBar_Disable(void);
void DWCUtilSettingList_BeginClose(void);

void DWCUtilSettingList_SelectItem(s32 a) {
    if (DWCUtilSettingList_IsItemEnabled(a) == 0) {
        DWCUtilSound_PlaySe(9);
        return;
    }
    switch (a) {
    case 2:
    case 3:
        DWCUtilSound_PlaySe(6);
        DWCUtilSettingList_SetAutoIp(((a - 2) ^ 1) != 0);
        return;
    case 7:
    case 8:
        DWCUtilSound_PlaySe(6);
        DWCUtilSettingList_SetAutoDns(((a - 7) ^ 1) != 0);
        return;
    }
    sState_util_setting_list.f8->f40 = a;
    if ((u32)(a - 0xb) <= 1) {
        DWCUtilSettingList_HighlightButton();
        if (DWCUtilSettingList_AreSettingsValid() == 0) {
            DWCUtilSound_PlaySe(9);
            DWCUtilMessageBox_Open(6, 1, 1, -1, 0);
            DWCUtil_SetState(DWCUtilSettingList_WaitMessageResult);
            return;
        }
        if (a == 0xb) {
            DWCUtilSound_PlaySe(6);
        } else {
            DWCUtilSound_PlaySe(0xe);
        }
    } else if (a == 0xd) {
        DWCUtilSettingList_HighlightButton();
        DWCUtilSound_PlaySe(7);
    } else {
        DWCUtilSound_PlaySe(6);
        DWCUtilSettingList_SetButtonSprite(0, 1, DWCUtilSettingList_FindVisibleRow(kItemToRow_util_setting_list[a]));
        DWCUtilSettingList_SetSpritePositions();
    }
    DWCUtilScrollBar_Disable();
    DWCUtil_SetState(DWCUtilSettingList_BeginClose);
}

#pragma thumb reset

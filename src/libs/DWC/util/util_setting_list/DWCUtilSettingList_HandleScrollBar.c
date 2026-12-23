#include <nitro/types.h>
#include <w62/w62.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x38];
    void *f38;
    u8 pad3c[0x41 - 0x3c];
    u8 f41;
    u8 pad42[0x45 - 0x42];
    u8 f45;
    u8 f46;
} UnkSub_020844f0;

typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
    u16 f4;
    u8 pad6[2];
    UnkSub_020844f0 *f8;
} UnkObj_020844f0;

extern UnkObj_020844f0 sState_util_setting_list;

s32 DWCUtilScrollBar_GetEvent(void);
s32 DWCUtilScrollBar_GetPosition(void);
void DWCUtilCursor_Hide(void);
void DWCUtilSettingList_DrawList(void);
void DWCUtilSound_PlaySe(s32 se);
s32 FX_ModS32(s32 a, s32 b);
void DWCUtilSettingList_UpdateCursorItem(void);
void DWCUtilSettingList_ScrollUpTask(void);
void DWCUtilSettingList_ScrollDownTask(void);

void DWCUtilSettingList_HandleScrollBar(void) {
    s32 r;

    if (sState_util_setting_list.f8->f38 != NULL) {
        return;
    }
    if (sState_util_setting_list.f8->f41 != 0) {
        sState_util_setting_list.f8->f41--;
    }
    switch (DWCUtilScrollBar_GetEvent()) {
    case 0:
        break;
    case 1:
        sState_util_setting_list.f8->f45 = 1;
        break;
    case 2:
        if (sState_util_setting_list.f8->f41 == 0) {
            DWCUtilCursor_Hide();
            sState_util_setting_list.f4 = DWCUtilScrollBar_GetPosition() * 0x91 / 0x37;
            DWCUtilSettingList_DrawList();
            sState_util_setting_list.f8->f41 = 4;
        }
        break;
    case 3:
        sState_util_setting_list.f8->f45 = 0;
        sState_util_setting_list.f4 = DWCUtilScrollBar_GetPosition() * 0x91 / 0x37;
        DWCUtilSound_PlaySe(0x13);
        DWCUtilSettingList_DrawList();
        r = FX_ModS32(sState_util_setting_list.f4, 0x1d);
        if (r == 0) {
            DWCUtilSettingList_UpdateCursorItem();
        } else if (r < 0x10) {
            sState_util_setting_list.f8->f38 = DWCUtilTask_Add(0, DWCUtilSettingList_ScrollUpTask, 0, 0x78);
        } else {
            sState_util_setting_list.f8->f38 = DWCUtilTask_Add(0, DWCUtilSettingList_ScrollDownTask, 0, 0x78);
        }
        break;
    case 4:
        if (sState_util_setting_list.f4 == 0) {
            if (sState_util_setting_list.f8->f46 == 0) {
                DWCUtilSound_PlaySe(9);
                sState_util_setting_list.f8->f46 = 1;
            }
        } else {
            DWCUtilSound_PlaySe(0x13);
            sState_util_setting_list.f8->f38 = DWCUtilTask_Add(0, DWCUtilSettingList_ScrollUpTask, 0, 0x78);
        }
        break;
    case 6:
        if (sState_util_setting_list.f4 == 0x91) {
            if (sState_util_setting_list.f8->f46 == 0) {
                DWCUtilSound_PlaySe(9);
                sState_util_setting_list.f8->f46 = 1;
            }
        } else {
            DWCUtilSound_PlaySe(0x13);
            sState_util_setting_list.f8->f38 = DWCUtilTask_Add(0, DWCUtilSettingList_ScrollDownTask, 0, 0x78);
        }
        break;
    case 5:
    case 7:
        sState_util_setting_list.f8->f46 = 0;
        break;
    }
}

#pragma thumb reset

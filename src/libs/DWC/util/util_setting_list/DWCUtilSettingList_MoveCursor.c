#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x38];
    void *x38;
    u8 pad3c[6];
    u8 x42;
    u8 pad43[4];
    u8 x47;
} UnkSub_02085248;

typedef struct {
    u8 x0;
    u8 x1;
    u8 x2;
    u8 pad3;
    u16 x4;
    u8 pad6[2];
    UnkSub_02085248 *x8;
} UnkObj_0212030c;

typedef struct {
    u8 pad0[0xf5];
    u8 xf5;
} UnkStruct_0208897c;

extern UnkObj_0212030c sState_util_setting_list;

UnkStruct_0208897c *DWCUtilConfig_GetEdited(void);
void DWCUtilSound_PlaySe(s32 se);
void DWCUtilSettingList_DrawList(void);
void DWCUtilScrollBar_SetPosition(s32 a);
void *DWCUtilTask_Add(s32 a, void (*cb)(void), s32 b, s32 c);
void DWCUtilSettingList_ScrollUpTask(void);
void DWCUtilSettingList_ScrollDownTask(void);
void DWCUtilSettingList_DrawCursor(void);
void DWCUtilSettingList_UpdateCursorItem(void);

void DWCUtilSettingList_MoveCursor(s32 dir) {
    UnkStruct_0208897c *p = DWCUtilConfig_GetEdited();
    s32 ret = 0;
    u8 s = sState_util_setting_list.x0;

    if (s == 8 && p->xf5 == 0 && (dir == 0 || dir == 2)) {
        return;
    }
    switch (s) {
    case 0:
        if (dir == 1) {
            sState_util_setting_list.x0 = 0xb;
        } else if (dir == 3) {
            sState_util_setting_list.x2++;
        } else {
            ret = 2;
        }
        break;
    case 10:
        if (dir == 1) {
            sState_util_setting_list.x2--;
        } else if (dir == 3) {
            sState_util_setting_list.x0 = sState_util_setting_list.x8->x42;
        } else {
            ret = 2;
        }
        break;
    case 11:
        if (dir == 1) {
            if (sState_util_setting_list.x8->x47 == 0) {
                DWCUtilSound_PlaySe(9);
                sState_util_setting_list.x8->x47 = 1;
            }
            return;
        } else if (dir == 3) {
            sState_util_setting_list.x0 = 0;
            sState_util_setting_list.x2 = 0;
            sState_util_setting_list.x4 = 0;
            DWCUtilSettingList_DrawList();
            DWCUtilScrollBar_SetPosition(0);
        } else {
            ret = 2;
        }
        break;
    case 12:
    case 13:
        sState_util_setting_list.x8->x42 = s;
        if (dir == 1) {
            sState_util_setting_list.x0 = 0xa;
            sState_util_setting_list.x2 = 3;
            sState_util_setting_list.x4 = 0x91;
            DWCUtilSettingList_DrawList();
            DWCUtilScrollBar_SetPosition(0x37);
        } else if (dir == 3) {
            if (sState_util_setting_list.x8->x47 == 0) {
                DWCUtilSound_PlaySe(9);
                sState_util_setting_list.x8->x47 = 1;
            }
            return;
        } else if (s == 0xc) {
            sState_util_setting_list.x0 = 0xd;
        } else {
            sState_util_setting_list.x0 = 0xc;
        }
        break;
    default:
        if (dir == 1) {
            if (sState_util_setting_list.x2 != 0) {
                sState_util_setting_list.x2--;
            } else {
                DWCUtilSound_PlaySe(0x13);
                sState_util_setting_list.x8->x38 = DWCUtilTask_Add(0, DWCUtilSettingList_ScrollUpTask, 0, 0x78);
                return;
            }
        } else if (dir == 3) {
            if (sState_util_setting_list.x2 < 3) {
                sState_util_setting_list.x2++;
            } else {
                DWCUtilSound_PlaySe(0x13);
                sState_util_setting_list.x8->x38 = DWCUtilTask_Add(0, DWCUtilSettingList_ScrollDownTask, 0, 0x78);
                return;
            }
        } else {
            ret = 2;
            if (s == 2) {
                sState_util_setting_list.x0 = 3;
            } else if (s == 3) {
                sState_util_setting_list.x0 = 2;
            } else if (s == 7) {
                sState_util_setting_list.x0 = 8;
            } else if (s == 8) {
                sState_util_setting_list.x0 = 7;
            } else {
                break;
            }
            DWCUtilSound_PlaySe(8);
            DWCUtilSettingList_DrawCursor();
        }
        break;
    }
    if (ret != 2) {
        DWCUtilSound_PlaySe(8);
        if (ret == 0) {
            DWCUtilSettingList_UpdateCursorItem();
        }
    }
}

#pragma thumb reset

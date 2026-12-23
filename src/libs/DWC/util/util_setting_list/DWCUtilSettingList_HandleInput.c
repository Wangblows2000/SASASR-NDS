#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x38];
    void *x38;
    u8 pad3c[4];
    u8 x40;
    u8 pad41[4];
    u8 x45;
    u8 pad46;
    u8 x47;
} UnkSub_0208419c;

typedef struct {
    u8 x0;
    u8 pad1[3];
    u16 x4;
    u8 pad6[2];
    UnkSub_0208419c *x8;
} UnkObj_0212030c;

extern UnkObj_0212030c sState_util_setting_list;

BOOL DWCUtilSettingList_HandleTouch(void);
BOOL DWCUtilInput_IsKeyPressed(s32 key);
BOOL DWCUtilInput_IsKeyRepeated(s32 key);
BOOL DWCUtilInput_IsKeyReleased(s32 key);
void DWCUtilSettingList_SelectItem(s32 a);
void DWCUtilSound_PlaySe(s32 se);
void DWCUtil_SetState(void (*fn)(void));
void *DWCUtilTask_Add(s32 a, void (*cb)(void), s32 b, s32 c);
void DWCUtilSettingList_MoveCursor(s32 dir);
void DWCUtilSettingList_BeginClose(void);
void DWCUtilSettingList_ScrollDownTask(void);
void DWCUtilSettingList_ScrollUpTask(void);

void DWCUtilSettingList_HandleInput(void) {
    if (sState_util_setting_list.x8->x38 != NULL || sState_util_setting_list.x8->x45 != 0 || DWCUtilSettingList_HandleTouch()) {
    } else if (DWCUtilInput_IsKeyPressed(1)) {
        DWCUtilSettingList_SelectItem(sState_util_setting_list.x0);
    } else if (DWCUtilInput_IsKeyPressed(2)) {
        DWCUtilSound_PlaySe(7);
        sState_util_setting_list.x8->x40 = 0xd;
        DWCUtil_SetState(DWCUtilSettingList_BeginClose);
    } else if (DWCUtilInput_IsKeyRepeated(0x200)) {
        if (sState_util_setting_list.x4 == 0x91) {
            if (sState_util_setting_list.x8->x47 == 0) {
                DWCUtilSound_PlaySe(9);
                sState_util_setting_list.x8->x47 = 1;
            }
        } else {
            DWCUtilSound_PlaySe(0x13);
            sState_util_setting_list.x8->x38 = DWCUtilTask_Add(0, DWCUtilSettingList_ScrollDownTask, 0, 0x78);
        }
    } else if (DWCUtilInput_IsKeyReleased(0x200)) {
        sState_util_setting_list.x8->x47 = 0;
    } else if (DWCUtilInput_IsKeyRepeated(0x100)) {
        if (sState_util_setting_list.x4 == 0) {
            if (sState_util_setting_list.x8->x47 == 0) {
                DWCUtilSound_PlaySe(9);
                sState_util_setting_list.x8->x47 = 1;
            }
        } else {
            DWCUtilSound_PlaySe(0x13);
            sState_util_setting_list.x8->x38 = DWCUtilTask_Add(0, DWCUtilSettingList_ScrollUpTask, 0, 0x78);
        }
    } else if (DWCUtilInput_IsKeyReleased(0x100)) {
        sState_util_setting_list.x8->x47 = 0;
    } else if (DWCUtilInput_IsKeyRepeated(0x40)) {
        DWCUtilSettingList_MoveCursor(1);
    } else if (DWCUtilInput_IsKeyReleased(0x40)) {
        sState_util_setting_list.x8->x47 = 0;
    } else if (DWCUtilInput_IsKeyRepeated(0x80)) {
        DWCUtilSettingList_MoveCursor(3);
    } else if (DWCUtilInput_IsKeyReleased(0x80)) {
        sState_util_setting_list.x8->x47 = 0;
    } else if (DWCUtilInput_IsKeyRepeated(0x20)) {
        DWCUtilSettingList_MoveCursor(0);
    } else if (DWCUtilInput_IsKeyRepeated(0x10)) {
        DWCUtilSettingList_MoveCursor(2);
    }
}

#pragma thumb reset

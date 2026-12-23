#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x38];
    void *x38;
    u8 pad3c[4];
    u16 x40;
    u8 pad42[0xf];
    u8 x51;
    u8 pad52;
    u8 x53;
    u8 pad54;
    u8 x55;
    u8 pad56;
    u8 x57;
    u8 x58;
} UnkStruct_02082228;

typedef struct {
    u8 x0;
    u8 pad1;
    u16 x2;
    UnkStruct_02082228 *x4;
} UnkStruct_021202f8;

extern UnkStruct_021202f8 sState_util_ap_list;

s32 DWCUtilScrollBar_GetEvent(void);
s32 DWCUtilScrollBar_GetPosition(void);
void DWCUtilButtonBar_DisableInput(void);
void DWCUtilButtonBar_EnableInput(void);
void DWCUtilCursor_Hide(void);
s32 FX_DivS32(s32 a, s32 b);
s32 FX_ModS32(s32 a, s32 b);
void DWCUtilApList_DrawList(void);
void DWCUtilApList_DrawCursor(void);
void DWCUtilSound_PlaySe(s32 se);
void *DWCUtilTask_Add(s32 a, void (*cb)(void), s32 b, s32 c);
void DWCUtilApList_ScrollUpTask(void);
void DWCUtilApList_ScrollDownTask(void);

void DWCUtilApList_HandleScrollBar(void) {
    s32 r;

    if (sState_util_ap_list.x4->x38 != NULL) {
        return;
    }
    if (sState_util_ap_list.x4->x55 != 0) {
        sState_util_ap_list.x4->x55--;
    }
    switch (DWCUtilScrollBar_GetEvent()) {
    case 0:
        break;
    case 1:
        sState_util_ap_list.x4->x57 = 1;
        DWCUtilButtonBar_DisableInput();
        break;
    case 2:
        if (sState_util_ap_list.x4->x55 == 0) {
            DWCUtilCursor_Hide();
            sState_util_ap_list.x2 = FX_DivS32(DWCUtilScrollBar_GetPosition() * sState_util_ap_list.x4->x40, sState_util_ap_list.x4->x53);
            DWCUtilApList_DrawList();
            sState_util_ap_list.x4->x55 = 4;
        }
        break;
    case 3:
        sState_util_ap_list.x4->x57 = 0;
        DWCUtilButtonBar_EnableInput();
        sState_util_ap_list.x2 = FX_DivS32(DWCUtilScrollBar_GetPosition() * sState_util_ap_list.x4->x40, sState_util_ap_list.x4->x53);
        DWCUtilSound_PlaySe(0x13);
        DWCUtilApList_DrawList();
        r = FX_ModS32(sState_util_ap_list.x2, 0x1c);
        if (r == 0) {
            DWCUtilApList_DrawCursor();
        } else if (r < 0xe) {
            sState_util_ap_list.x4->x38 = DWCUtilTask_Add(0, DWCUtilApList_ScrollUpTask, 0, 0x78);
        } else {
            sState_util_ap_list.x4->x38 = DWCUtilTask_Add(0, DWCUtilApList_ScrollDownTask, 0, 0x78);
        }
        break;
    case 4:
        if (sState_util_ap_list.x2 == 0) {
            if (sState_util_ap_list.x4->x58 == 0) {
                DWCUtilSound_PlaySe(9);
                sState_util_ap_list.x4->x58 = 1;
            }
        } else {
            DWCUtilSound_PlaySe(0x13);
            sState_util_ap_list.x4->x38 = DWCUtilTask_Add(0, DWCUtilApList_ScrollUpTask, 0, 0x78);
        }
        break;
    case 6:
        if (sState_util_ap_list.x4->x51 <= 4 || sState_util_ap_list.x2 == sState_util_ap_list.x4->x40) {
            if (sState_util_ap_list.x4->x58 == 0) {
                DWCUtilSound_PlaySe(9);
                sState_util_ap_list.x4->x58 = 1;
            }
        } else {
            DWCUtilSound_PlaySe(0x13);
            sState_util_ap_list.x4->x38 = DWCUtilTask_Add(0, DWCUtilApList_ScrollDownTask, 0, 0x78);
        }
        break;
    case 5:
    case 7:
        sState_util_ap_list.x4->x58 = 0;
        break;
    }
}

#pragma thumb reset

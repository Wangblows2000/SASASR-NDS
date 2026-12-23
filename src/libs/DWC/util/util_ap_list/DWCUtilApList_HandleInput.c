#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x38];
    void *x38;
    u8 pad3c[0x14];
    s8 x50;
    u8 x51;
    u8 pad52[5];
    u8 x57;
    u8 pad58;
    u8 x59;
} UnkStruct_020820b0;

typedef struct {
    u8 x0;
    u8 pad1[3];
    UnkStruct_020820b0 *x4;
} UnkStruct_021202f8;

extern UnkStruct_021202f8 sState_util_ap_list;
extern u8 kDWCUtilScreenRect[];
extern u8 kTouchRects_util_ap_list[5][8];

BOOL DWCUtilInput_IsTouchPressed(void *rect);
BOOL DWCUtilInput_IsTouchReleased(void *rect);
BOOL DWCUtilInput_IsKeyPressed(s32 key);
BOOL DWCUtilInput_IsKeyRepeated(s32 key);
BOOL DWCUtilInput_IsKeyReleased(s32 key);
void DWCUtilButtonBar_Press(s32 a);
void DWCUtilApList_DrawCursor(void);
void DWCUtilSound_PlaySe(s32 se);
void DWCUtilScrollBar_Disable(void);
void DWCUtilApList_StartScrollDown(void);
void DWCUtilApList_StartScrollUp(void);
void DWCUtilApList_MoveCursor(s32 dir);

void DWCUtilApList_HandleInput(void) {
    s32 i;

    if (sState_util_ap_list.x4->x38 != NULL || sState_util_ap_list.x4->x57 != 0) {
        return;
    }
    if (DWCUtilInput_IsTouchPressed(kDWCUtilScreenRect)) {
        sState_util_ap_list.x4->x50 = -1;
        for (i = 0; i < sizeof(kTouchRects_util_ap_list) / sizeof(kTouchRects_util_ap_list[0]); i++) {
            if (DWCUtilInput_IsTouchPressed(kTouchRects_util_ap_list[i])) {
                if (i < 4) {
                    sState_util_ap_list.x4->x50 = i;
                    break;
                }
                DWCUtilButtonBar_Press(1);
                sState_util_ap_list.x0 = i;
                DWCUtilApList_DrawCursor();
                return;
            }
        }
    }
    if (DWCUtilInput_IsTouchReleased(kDWCUtilScreenRect)) {
        for (i = 0; i < 4; i++) {
            if (DWCUtilInput_IsTouchReleased(kTouchRects_util_ap_list[i])) {
                if (sState_util_ap_list.x4->x50 != i) {
                    break;
                }
                if (i >= sState_util_ap_list.x4->x51) {
                    DWCUtilSound_PlaySe(9);
                    break;
                }
                DWCUtilButtonBar_Press(1);
                sState_util_ap_list.x0 = i;
                DWCUtilApList_DrawCursor();
                return;
            }
        }
    }
    if (DWCUtilInput_IsKeyPressed(1)) {
        DWCUtilButtonBar_Press(1);
        DWCUtilScrollBar_Disable();
    } else if (DWCUtilInput_IsKeyPressed(2)) {
        DWCUtilButtonBar_Press(0);
    } else if (DWCUtilInput_IsKeyRepeated(0x200)) {
        DWCUtilApList_StartScrollDown();
    } else if (DWCUtilInput_IsKeyReleased(0x200)) {
        sState_util_ap_list.x4->x59 = 0;
    } else if (DWCUtilInput_IsKeyRepeated(0x100)) {
        DWCUtilApList_StartScrollUp();
    } else if (DWCUtilInput_IsKeyReleased(0x100)) {
        sState_util_ap_list.x4->x59 = 0;
    } else if (DWCUtilInput_IsKeyRepeated(0x40)) {
        DWCUtilApList_MoveCursor(1);
    } else if (DWCUtilInput_IsKeyReleased(0x40)) {
        sState_util_ap_list.x4->x59 = 0;
    } else if (DWCUtilInput_IsKeyRepeated(0x80)) {
        DWCUtilApList_MoveCursor(3);
    } else if (DWCUtilInput_IsKeyReleased(0x80)) {
        sState_util_ap_list.x4->x59 = 0;
    }
}

#pragma thumb reset

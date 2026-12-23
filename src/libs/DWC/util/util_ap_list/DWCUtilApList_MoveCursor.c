#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x38];
    void *x38;
    u8 pad3c[0x15];
    u8 x51;
    u8 pad52[7];
    u8 x59;
} UnkStruct_0208298c;

typedef struct {
    u8 x0;
    u8 pad1;
    u16 x2;
    UnkStruct_0208298c *x4;
} UnkStruct_021202f8;

extern UnkStruct_021202f8 sState_util_ap_list;

void DWCUtilSound_PlaySe(s32 se);
void *DWCUtilTask_Add(int a, void (*fn)(void *), int b, int prio);
void DWCUtilApList_ScrollUpTask(void *task);
void DWCUtilApList_StartScrollDown(void);
void DWCUtilApList_DrawList(void);
void DWCUtilScrollBar_SetPosition(s32 a);
void DWCUtilApList_DrawCursor(void);

void DWCUtilApList_MoveCursor(s32 dir) {
    BOOL ok = TRUE;
    s32 sel = sState_util_ap_list.x0;

    switch (sel) {
    case 0:
        if (dir == 1) {
            if (sState_util_ap_list.x2 == 0) {
                sState_util_ap_list.x0 = 4;
                break;
            }
            DWCUtilSound_PlaySe(0x13);
            sState_util_ap_list.x4->x38 = DWCUtilTask_Add(0, DWCUtilApList_ScrollUpTask, 0, 0x78);
            return;
        }
        if (sState_util_ap_list.x4->x51 > 1) {
            sState_util_ap_list.x0 = sel + 1;
            break;
        }
        ok = FALSE;
        break;
    case 1:
    case 2:
        if (dir == 1) {
            sState_util_ap_list.x0 = sel - 1;
            break;
        }
        if (sState_util_ap_list.x4->x51 > sel + 1) {
            sState_util_ap_list.x0 = sel + 1;
            break;
        }
        ok = FALSE;
        break;
    case 3:
        if (dir == 1) {
            sState_util_ap_list.x0 = sel - 1;
            break;
        }
        DWCUtilApList_StartScrollDown();
        return;
    case 4:
        if (dir == 1) {
            ok = FALSE;
            break;
        }
        sState_util_ap_list.x2 = 0;
        sState_util_ap_list.x0 = 0;
        DWCUtilApList_DrawList();
        DWCUtilScrollBar_SetPosition(0);
        break;
    }
    if (!ok) {
        if (sState_util_ap_list.x4->x59 == 0) {
            DWCUtilSound_PlaySe(9);
            sState_util_ap_list.x4->x59 = 1;
        }
        return;
    }
    DWCUtilSound_PlaySe(8);
    DWCUtilApList_DrawCursor();
}

#pragma thumb reset
